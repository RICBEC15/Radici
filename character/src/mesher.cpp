#include "mesher.hpp"

#include <algorithm>
#include <cmath>
#include <numeric>
#include <unordered_map>

namespace radici::character::mesher {

namespace {

constexpr int kCells = 8;               // cells per block edge
constexpr int kCorners = kCells + 1;    // corner samples per block edge
constexpr float kSkipFactor = 1.75f;    // how far (in block half-diagonals) a block center may be from the surface

struct Block {
    bool active = false;
    std::vector<uint16_t> order;        // the shapes that can matter inside this block
    std::vector<float> d;               // kCorners^3 corner distances
    std::vector<int32_t> cell_vertex;   // kCells^3, local vertex index or -1
    std::vector<Vec3> pos;
    std::vector<Vec3> nrm;
    std::vector<uint8_t> cls;           // surface of each vertex
    uint32_t base = 0;                  // first global vertex index
    std::vector<uint32_t> tris;
    int missing = 0;
};

inline int corner_slot(int i, int j, int k) { return (k * kCorners + j) * kCorners + i; }
inline int cell_slot(int i, int j, int k) { return (k * kCells + j) * kCells + i; }

struct Grid {
    std::vector<float> lines[3];  // where the grid's planes are along x, y and z
    int bx = 0;
    int by = 0;
    int bz = 0;
    int block_slot(int i, int j, int k) const { return (k * by + j) * bx + i; }
    Vec3 corner(int gx, int gy, int gz) const { return {lines[0][size_t(gx)], lines[1][size_t(gy)], lines[2][size_t(gz)]}; }
};

// The planes along one axis: enough of them to pass `hi` and to fill whole blocks.
std::vector<float> planes(const Input& input, int axis, float lo, float hi) {
    std::vector<float> at;
    for (int i = 0; i < 65536; ++i) {
        const float here = input.spacing && i > 0 ? at.back() + std::max(0.05f, input.spacing(axis, at.back())) : lo + float(i) * std::max(0.05f, input.cell);
        at.push_back(here);
        if (i > 0 && i % kCells == 0 && here >= hi) break;
    }
    return at;
}

void run_parallel(const ParallelFor& parallel_for, int count, const std::function<void(int)>& body) {
    if (parallel_for) {
        parallel_for(count, body);
    } else {
        for (int i = 0; i < count; ++i) body(i);
    }
}

// Distance and gradient by four samples on a tetrahedron (Inigo Quilez's trick).
float field_gradient(const Input& input, const Block& block, Vec3 p, float eps, Vec3& gradient) {
    static const Vec3 kTetra[4] = {{1.0f, -1.0f, -1.0f}, {-1.0f, -1.0f, 1.0f}, {-1.0f, 1.0f, -1.0f}, {1.0f, 1.0f, 1.0f}};
    Vec3 sum{};
    float mean = 0.0f;
    for (const Vec3& dir : kTetra) {
        const float v = sdf::evaluate(input.prims, block.order.data(), block.order.size(), p + dir * eps).d;
        sum = sum + dir * v;
        mean += v;
    }
    gradient = sum * (1.0f / (4.0f * eps));
    return mean * 0.25f;
}

void build_block(const Input& input, const Grid& grid, int slot, Block& block) {
    const int bk = slot / (grid.bx * grid.by);
    const int bj = (slot / grid.bx) % grid.by;
    const int bi = slot % grid.bx;
    const Vec3 origin = grid.corner(bi * kCells, bj * kCells, bk * kCells);
    const Vec3 size = grid.corner((bi + 1) * kCells, (bj + 1) * kCells, (bk + 1) * kCells) - origin;
    const Vec3 center = origin + size * 0.5f;
    const float half_diag = 0.5f * length(size);
    const float cell = std::max(size.x, std::max(size.y, size.z)) / float(kCells);  // the widest spacing in here

    // Keep only the shapes close enough to change the field near the surface inside this block.
    // A shape also matters when it is within reach of a later smooth blend, so the reach grows with
    // the largest blend radius among the shapes kept, until nothing new is added.
    const float slack = 2.0f * cell + 0.5f;
    std::vector<float> min_dist(input.prim_count);
    for (size_t i = 0; i < input.prim_count; ++i) {
        const sdf::Prim& prim = input.prims[i];
        min_dist[i] = length(center - prim.bound_center) - prim.bound_radius - half_diag;
    }
    float reach = 0.0f;
    for (int pass = 0; pass < 8; ++pass) {
        block.order.clear();
        float widest = 0.0f;
        for (size_t i = 0; i < input.prim_count; ++i) {
            const sdf::Prim& prim = input.prims[i];
            if (min_dist[i] < 1.25f * prim.blend + reach + slack) {
                block.order.push_back(static_cast<uint16_t>(i));
                widest = std::max(widest, prim.blend);
            }
        }
        if (widest <= reach) break;
        reach = widest;
    }
    if (block.order.empty()) return;

    if (input.skip_far_blocks) {
        const float at_center = sdf::evaluate(input.prims, block.order.data(), block.order.size(), center).d;
        if (std::fabs(at_center) > kSkipFactor * half_diag + cell) {
            block.order.clear();
            return;
        }
    }

    block.d.resize(size_t(kCorners) * kCorners * kCorners);
    bool any_inside = false;
    bool any_outside = false;
    for (int k = 0; k < kCorners; ++k) {
        for (int j = 0; j < kCorners; ++j) {
            for (int i = 0; i < kCorners; ++i) {
                const Vec3 p = grid.corner(bi * kCells + i, bj * kCells + j, bk * kCells + k);
                const float v = sdf::evaluate(input.prims, block.order.data(), block.order.size(), p).d;
                block.d[size_t(corner_slot(i, j, k))] = v;
                if (v < 0.0f) any_inside = true;
                else any_outside = true;
            }
        }
    }
    if (!any_inside || !any_outside) {
        block.d.clear();
        block.order.clear();
        return;
    }

    block.active = true;
    block.cell_vertex.assign(size_t(kCells) * kCells * kCells, -1);
    static const int kEdges[12][2] = {{0, 1}, {2, 3}, {4, 5}, {6, 7}, {0, 2}, {1, 3},
                                      {4, 6}, {5, 7}, {0, 4}, {1, 5}, {2, 6}, {3, 7}};
    const float eps = std::max(0.02f, std::min(size.x, std::min(size.y, size.z)) / float(kCells) * 0.1f);
    for (int k = 0; k < kCells; ++k) {
        for (int j = 0; j < kCells; ++j) {
            for (int i = 0; i < kCells; ++i) {
                float corner[8];
                int mask = 0;
                for (int c = 0; c < 8; ++c) {
                    corner[c] = block.d[size_t(corner_slot(i + (c & 1), j + ((c >> 1) & 1), k + ((c >> 2) & 1)))];
                    if (corner[c] < 0.0f) mask |= 1 << c;
                }
                if (mask == 0 || mask == 255) continue;
                Vec3 sum{};
                int crossings = 0;
                for (const auto& edge : kEdges) {
                    const float da = corner[edge[0]];
                    const float db = corner[edge[1]];
                    if ((da < 0.0f) == (db < 0.0f)) continue;
                    const float t = da / (da - db);
                    const Vec3 pa{float(edge[0] & 1), float((edge[0] >> 1) & 1), float((edge[0] >> 2) & 1)};
                    const Vec3 pb{float(edge[1] & 1), float((edge[1] >> 1) & 1), float((edge[1] >> 2) & 1)};
                    sum = sum + lerp3(pa, pb, t);
                    ++crossings;
                }
                const Vec3 local = sum * (1.0f / float(crossings));
                const Vec3 cell_origin = grid.corner(bi * kCells + i, bj * kCells + j, bk * kCells + k);
                const Vec3 cell_size = grid.corner(bi * kCells + i + 1, bj * kCells + j + 1, bk * kCells + k + 1) - cell_origin;
                const float widest_step = std::max(cell_size.x, std::max(cell_size.y, cell_size.z));
                Vec3 p = cell_origin + mul(local, cell_size);

                // One Newton step onto the true surface, kept inside the cell's neighborhood.
                Vec3 g{};
                const float v = field_gradient(input, block, p, eps, g);
                const float g2 = dot(g, g);
                if (g2 > 1e-8f) {
                    Vec3 step = g * (v / g2);
                    const float step_len = length(step);
                    if (step_len > widest_step) step = step * (widest_step / step_len);
                    p = p - step;
                    field_gradient(input, block, p, eps, g);
                }
                block.cell_vertex[size_t(cell_slot(i, j, k))] = static_cast<int32_t>(block.pos.size());
                block.pos.push_back(p);
                block.nrm.push_back(normalized(g));
                const sdf::Sample sample = sdf::evaluate(input.prims, block.order.data(), block.order.size(), p);
                block.cls.push_back(input.classify ? input.classify(sample, p) : sample.surface);
            }
        }
    }
}

// Global vertex index of a cell, or -1.
int64_t vertex_of(const Grid& grid, const std::vector<Block>& blocks, int gx, int gy, int gz) {
    if (gx < 0 || gy < 0 || gz < 0) return -1;
    const int bi = gx / kCells;
    const int bj = gy / kCells;
    const int bk = gz / kCells;
    if (bi >= grid.bx || bj >= grid.by || bk >= grid.bz) return -1;
    const Block& block = blocks[size_t(grid.block_slot(bi, bj, bk))];
    if (!block.active) return -1;
    const int32_t local = block.cell_vertex[size_t(cell_slot(gx - bi * kCells, gy - bj * kCells, gz - bk * kCells))];
    return local < 0 ? -1 : int64_t(block.base) + local;
}

void build_quads(const Grid& grid, const std::vector<Block>& blocks, int slot, Block& block) {
    if (!block.active) return;
    const int bk = slot / (grid.bx * grid.by);
    const int bj = (slot / grid.bx) % grid.by;
    const int bi = slot % grid.bx;

    for (int k = 0; k < kCells; ++k) {
        for (int j = 0; j < kCells; ++j) {
            for (int i = 0; i < kCells; ++i) {
                const float d0 = block.d[size_t(corner_slot(i, j, k))];
                for (int axis = 0; axis < 3; ++axis) {
                    const int ni = i + (axis == 0);
                    const int nj = j + (axis == 1);
                    const int nk = k + (axis == 2);
                    const float d1 = block.d[size_t(corner_slot(ni, nj, nk))];
                    if ((d0 < 0.0f) == (d1 < 0.0f)) continue;
                    const int gx = bi * kCells + i;
                    const int gy = bj * kCells + j;
                    const int gz = bk * kCells + k;
                    // The four cells around this edge, in an order whose normal is +axis.
                    int64_t quad[4];
                    if (axis == 0) {
                        quad[0] = vertex_of(grid, blocks, gx, gy - 1, gz - 1);
                        quad[1] = vertex_of(grid, blocks, gx, gy, gz - 1);
                        quad[2] = vertex_of(grid, blocks, gx, gy, gz);
                        quad[3] = vertex_of(grid, blocks, gx, gy - 1, gz);
                    } else if (axis == 1) {
                        quad[0] = vertex_of(grid, blocks, gx - 1, gy, gz - 1);
                        quad[1] = vertex_of(grid, blocks, gx - 1, gy, gz);
                        quad[2] = vertex_of(grid, blocks, gx, gy, gz);
                        quad[3] = vertex_of(grid, blocks, gx, gy, gz - 1);
                    } else {
                        quad[0] = vertex_of(grid, blocks, gx - 1, gy - 1, gz);
                        quad[1] = vertex_of(grid, blocks, gx, gy - 1, gz);
                        quad[2] = vertex_of(grid, blocks, gx, gy, gz);
                        quad[3] = vertex_of(grid, blocks, gx - 1, gy, gz);
                    }
                    if (quad[0] < 0 || quad[1] < 0 || quad[2] < 0 || quad[3] < 0) {
                        ++block.missing;
                        continue;
                    }
                    // Inside at the start of the edge means the outside is towards +axis.
                    if (!(d0 < 0.0f)) {
                        std::swap(quad[1], quad[3]);
                    }
                    // Two triangles for now; run() later splits each quad along its shorter diagonal.
                    const uint32_t q0 = uint32_t(quad[0]);
                    const uint32_t q1 = uint32_t(quad[1]);
                    const uint32_t q2 = uint32_t(quad[2]);
                    const uint32_t q3 = uint32_t(quad[3]);
                    block.tris.insert(block.tris.end(), {q0, q1, q2, q0, q2, q3});
                }
            }
        }
    }
}

// Where two surfaces meet (hairline, lips, clothing), triangles whose corners disagree are split at
// their edge midpoints, twice, so the color border steps in quarter cells instead of whole cells.
// An edge is split only when its two ends differ, and both triangles that share it see the same
// ends, so they split it at the same new vertex and the mesh stays closed. The shape is unchanged.
void refine_boundaries(const Input& input, Output& out, std::vector<uint8_t>& vertex_class) {
    constexpr int kLevels = 2;
    std::vector<uint16_t> all(input.prim_count);
    std::iota(all.begin(), all.end(), uint16_t(0));
    const auto class_at = [&](Vec3 p) -> uint8_t {
        const sdf::Sample sample = sdf::evaluate(input.prims, all.data(), all.size(), p);
        return input.classify ? input.classify(sample, p) : sample.surface;
    };
    for (int level = 0; level < kLevels; ++level) {
        std::unordered_map<uint64_t, uint32_t> midpoints;
        const auto split = [&](uint32_t a, uint32_t b) -> int64_t {
            if (vertex_class[a] == vertex_class[b]) return -1;
            const uint64_t key = (uint64_t(std::min(a, b)) << 32) | std::max(a, b);
            const auto found = midpoints.find(key);
            if (found != midpoints.end()) return found->second;
            const uint32_t made = uint32_t(out.positions.size());
            const Vec3 p = (out.positions[a] + out.positions[b]) * 0.5f;
            out.positions.push_back(p);
            out.normals.push_back(normalized(out.normals[a] + out.normals[b]));
            vertex_class.push_back(class_at(p));
            midpoints.emplace(key, made);
            return made;
        };
        std::vector<uint32_t> next;
        next.reserve(out.indices.size() + out.indices.size() / 8);
        for (size_t t = 0; t + 3 <= out.indices.size(); t += 3) {
            uint32_t v[3] = {out.indices[t], out.indices[t + 1], out.indices[t + 2]};
            if (vertex_class[v[0]] == vertex_class[v[1]] && vertex_class[v[1]] == vertex_class[v[2]]) {
                next.insert(next.end(), {v[0], v[1], v[2]});
                continue;
            }
            int64_t m[3] = {split(v[0], v[1]), split(v[1], v[2]), split(v[2], v[0])};
            const int count = (m[0] >= 0) + (m[1] >= 0) + (m[2] >= 0);
            // Rotate so the pattern is canonical: one split on edge 0, or the unsplit edge at 2.
            int r = 0;
            if (count == 1) r = m[0] >= 0 ? 0 : (m[1] >= 0 ? 1 : 2);
            if (count == 2) r = (m[0] < 0 ? 0 : (m[1] < 0 ? 1 : 2)) + 1;
            r %= 3;
            const uint32_t a = v[r % 3], b = v[(r + 1) % 3], c = v[(r + 2) % 3];
            const int64_t mab = m[r % 3], mbc = m[(r + 1) % 3], mca = m[(r + 2) % 3];
            if (count == 1) {
                const uint32_t mid = uint32_t(mab);
                next.insert(next.end(), {a, mid, c, mid, b, c});
            } else if (count == 2) {
                const uint32_t m1 = uint32_t(mab), m2 = uint32_t(mbc);
                next.insert(next.end(), {m1, b, m2, a, m1, m2, a, m2, c});
            } else if (count == 3) {
                const uint32_t m1 = uint32_t(mab), m2 = uint32_t(mbc), m3 = uint32_t(mca);
                next.insert(next.end(), {a, m1, m3, m1, b, m2, m3, m2, c, m1, m2, m3});
            } else {
                next.insert(next.end(), {a, b, c});
            }
        }
        out.indices.swap(next);
    }

    out.tri_surface.resize(out.indices.size() / 3);
    for (size_t t = 0; t < out.tri_surface.size(); ++t) {
        const uint32_t a = out.indices[t * 3], b = out.indices[t * 3 + 1], c = out.indices[t * 3 + 2];
        const uint8_t ca = vertex_class[a], cb = vertex_class[b], cc = vertex_class[c];
        if (ca == cb || ca == cc) out.tri_surface[t] = ca;
        else if (cb == cc) out.tri_surface[t] = cb;
        else out.tri_surface[t] = class_at((out.positions[a] + out.positions[b] + out.positions[c]) * (1.0f / 3.0f));
    }
}

}  // namespace

Output run(const Input& input) {
    Output out;
    Grid grid;
    grid.lines[0] = planes(input, 0, input.lo.x, input.hi.x);
    grid.lines[1] = planes(input, 1, input.lo.y, input.hi.y);
    grid.lines[2] = planes(input, 2, input.lo.z, input.hi.z);
    grid.bx = int(grid.lines[0].size()) / kCells;
    grid.by = int(grid.lines[1].size()) / kCells;
    grid.bz = int(grid.lines[2].size()) / kCells;
    const int count = grid.bx * grid.by * grid.bz;
    std::vector<Block> blocks(static_cast<size_t>(count));
    out.blocks_total = count;

    run_parallel(input.parallel_for, count, [&](int slot) { build_block(input, grid, slot, blocks[size_t(slot)]); });

    uint32_t total = 0;
    for (Block& block : blocks) {
        if (!block.active) continue;
        block.base = total;
        total += uint32_t(block.pos.size());
        ++out.blocks_active;
    }

    run_parallel(input.parallel_for, count,
                 [&](int slot) { build_quads(grid, blocks, slot, blocks[size_t(slot)]); });

    out.positions.reserve(total);
    out.normals.reserve(total);
    std::vector<uint8_t> vertex_class;
    vertex_class.reserve(total);
    size_t index_total = 0;
    for (const Block& block : blocks) index_total += block.tris.size();
    out.indices.reserve(index_total);
    for (const Block& block : blocks) {
        if (!block.active) continue;
        out.positions.insert(out.positions.end(), block.pos.begin(), block.pos.end());
        out.normals.insert(out.normals.end(), block.nrm.begin(), block.nrm.end());
        vertex_class.insert(vertex_class.end(), block.cls.begin(), block.cls.end());
        out.indices.insert(out.indices.end(), block.tris.begin(), block.tris.end());
        out.missing_neighbors += block.missing;
    }

    // Split each quad along its shorter diagonal now that every vertex position is known.
    for (size_t q = 0; q + 6 <= out.indices.size(); q += 6) {
        const uint32_t a = out.indices[q];
        const uint32_t b = out.indices[q + 1];
        const uint32_t c = out.indices[q + 2];
        const uint32_t d = out.indices[q + 5];
        const Vec3 ac = out.positions[c] - out.positions[a];
        const Vec3 bd = out.positions[d] - out.positions[b];
        if (dot(bd, bd) < dot(ac, ac)) {
            out.indices[q] = a;
            out.indices[q + 1] = b;
            out.indices[q + 2] = d;
            out.indices[q + 3] = b;
            out.indices[q + 4] = c;
            out.indices[q + 5] = d;
        }
    }

    refine_boundaries(input, out, vertex_class);
    return out;
}

}  // namespace radici::character::mesher
