"""The tools the model scripts are made of. Runs inside Blender, works on numpy arrays.

Everything is in meters, Z up, facing +X, left is +Y. Solid things are distance fields (negative inside)
turned into meshes; leaves, grass, hair and fur are thin strips; stems and branches are tubes.

Vertex colors hold the finished color, sRGB encoded (the material turns it back to linear), and in the
alpha a number the material uses: how much a leaf moves in the wind, how solid the edge of a mud patch is.
"""

import zlib

import bpy
import numpy as np
import openvdb

UP = np.array([0.0, 0.0, 1.0])


def rng_for(name):
    return np.random.default_rng(zlib.crc32(name.encode()))


# ---------------------------------------------------------------------------------------------------
# Small math
# ---------------------------------------------------------------------------------------------------
def length(v):
    return np.sqrt(np.sum(v * v, axis=-1))


def unit(v):
    v = np.asarray(v, dtype=float)
    return v / np.maximum(length(v)[..., None], 1e-9)


def mix(a, b, t):
    return np.asarray(a, dtype=float) + (np.asarray(b, dtype=float) - np.asarray(a, dtype=float)) * t


def smooth(low, high, x):
    t = np.clip((np.asarray(x, dtype=float) - low) / (high - low), 0.0, 1.0)
    return t * t * (3.0 - 2.0 * t)


def smin(a, b, k):
    h = np.maximum(k - np.abs(a - b), 0.0) / max(k, 1e-9)
    return np.minimum(a, b) - h * h * k * 0.25


def smax(a, b, k):
    return -smin(-a, -b, k)


def paint(base, color, amount):
    """Lays a color over others: base (n, 3), color (3), amount (n)."""
    return base + (np.asarray(color, dtype=float) - base) * np.clip(amount, 0.0, 1.0)[:, None]


def _hash(x, y, z, seed):
    h = (x * 374761393 + y * 668265263 + z * 2147483647 + seed * 1274126177) & 0xFFFFFFFF
    h = ((h ^ (h >> 13)) * 1274126177) & 0xFFFFFFFF
    return ((h ^ (h >> 16)) & 0xFFFFFF) / float(0xFFFFFF)


def noise(points, scale, seed=0):
    """Smooth random values in -1..1 that change over `scale` meters (one number or one per axis)."""
    q = np.asarray(points, dtype=float) / np.asarray(scale, dtype=float)
    cell = np.floor(q).astype(np.int64)
    f = q - cell
    f = f * f * f * (f * (f * 6.0 - 15.0) + 10.0)
    total = 0.0
    for i in (0, 1):
        for j in (0, 1):
            for k in (0, 1):
                weight = (f[..., 0] if i else 1 - f[..., 0]) * (f[..., 1] if j else 1 - f[..., 1]) * (f[..., 2] if k else 1 - f[..., 2])
                total = total + weight * _hash(cell[..., 0] + i, cell[..., 1] + j, cell[..., 2] + k, seed)
    return total * 2.0 - 1.0


def fbm(points, scale, octaves=4, seed=0, fade=0.5):
    total, gain, weight = 0.0, 1.0, 0.0
    scale = np.asarray(scale, dtype=float)
    for octave in range(octaves):
        total = total + gain * noise(points, scale, seed + 101 * octave)
        weight += gain
        gain *= fade
        scale = scale * 0.5
    return total / weight


# ---------------------------------------------------------------------------------------------------
# Distance fields: every function takes points (..., 3)
# ---------------------------------------------------------------------------------------------------
def ellipsoid(p, center, radii):
    radii = np.asarray(radii, dtype=float)
    q = (p - np.asarray(center, dtype=float)) / radii
    k0 = length(q)
    k1 = length(q / radii)
    return k0 * (k0 - 1.0) / np.maximum(k1, 1e-9)


def capsule(p, a, b, ra, rb=None):
    """A limb: a rounded stick that is ra thick at a and rb thick at b."""
    rb = ra if rb is None else rb
    a, b = np.asarray(a, dtype=float), np.asarray(b, dtype=float)
    along = b - a
    h = np.clip(np.sum((p - a) * along, axis=-1) / max(np.dot(along, along), 1e-12), 0.0, 1.0)
    return length(p - a - h[..., None] * along) - (ra + (rb - ra) * h)


def box(p, center, half, rounding):
    q = np.abs(p - np.asarray(center, dtype=float)) - (np.asarray(half, dtype=float) - rounding)
    return length(np.maximum(q, 0.0)) + np.minimum(np.max(q, axis=-1), 0.0) - rounding


def turned(p, center, yaw=0.0, pitch=0.0, roll=0.0):
    """Points as seen by something turned by these degrees around a center."""
    cy, sy = np.cos(np.radians(yaw)), np.sin(np.radians(yaw))
    cp, sp = np.cos(np.radians(pitch)), np.sin(np.radians(pitch))
    cr, sr = np.cos(np.radians(roll)), np.sin(np.radians(roll))
    turn = np.array([[cy, -sy, 0], [sy, cy, 0], [0, 0, 1]]) @ np.array([[cp, 0, -sp], [0, 1, 0], [sp, 0, cp]]) @ np.array([[1, 0, 0], [0, cr, -sr], [0, sr, cr]])
    center = np.asarray(center, dtype=float)
    return (p - center) @ turn + center


# ---------------------------------------------------------------------------------------------------
# Meshes under construction
# ---------------------------------------------------------------------------------------------------
def project_uvs(points, triangles, tile):
    a, b, c = (points[triangles[:, i]] for i in range(3))
    facing = np.argmax(np.abs(np.cross(b - a, c - a)), axis=1)
    u_axis, v_axis = np.array([1, 0, 0])[facing], np.array([2, 2, 1])[facing]
    corners = points[triangles]  # (triangles, 3, 3)
    row = np.arange(len(triangles))[:, None]
    column = np.arange(3)[None, :]
    return np.stack([corners[row, column, u_axis[:, None]], corners[row, column, v_axis[:, None]]], -1).reshape(-1, 2) / tile


class Build:
    """Triangles collected piece by piece, each with its material slot."""

    def __init__(self):
        self.points, self.normals, self.colors, self.uvs, self.triangles, self.slots, self.weights = [], [], [], [], [], [], []
        self.count = 0
        self.names = []

    def add(self, points, triangles, colors, normals, slot, alpha=None, uvs=None, weights=None, tile=1.0):
        """uvs: one per point, or nothing to project a texture that repeats every `tile` meters from the
        side each triangle faces (rough materials do not show where the sides meet)."""
        points = np.asarray(points, dtype=float).reshape(-1, 3)
        n = len(points)
        triangles = np.asarray(triangles, dtype=np.int64).reshape(-1, 3)
        if uvs is None:
            uvs = project_uvs(points, triangles, tile)
        elif len(uvs) != len(triangles) * 3 or len(uvs) == n:
            uvs = np.asarray(uvs, dtype=float)[triangles.ravel()]
        colors = np.broadcast_to(np.asarray(colors, dtype=float), (n, 3))
        alpha = np.broadcast_to(np.asarray(0.0 if alpha is None else alpha, dtype=float), (n,))
        if slot not in self.names:
            self.names.append(slot)
        self.points.append(points)
        self.normals.append(unit(np.asarray(normals, dtype=float).reshape(-1, 3)))
        self.colors.append(np.concatenate([np.clip(colors, 0, 1), np.clip(alpha, 0, 1)[:, None]], 1))
        self.uvs.append(np.asarray(uvs, dtype=float))
        self.triangles.append(triangles + self.count)
        self.slots.append(np.full(len(self.triangles[-1]), self.names.index(slot)))
        self.weights.append(weights)
        self.count += n

    def solid(self, field, low, high, cell, target, color, slot, detail=None, tile=1.0, alpha=None):
        """Sculpts a field and paints it: color is a function of points, normals and openness."""
        points, triangles, normals, open_air = sculpt(field, low, high, cell, target, detail)
        self.add(points, triangles, color(points, normals, open_air), normals, slot, alpha(points, normals) if callable(alpha) else alpha, None, None, tile)
        return points, triangles, normals

    def blades(self, slot, *args, **options):
        """Adds strips or leaves made by the functions below."""
        points, triangles, colors, normals, alpha, uvs = options.pop("made") if "made" in options else strips(*args, **options)
        self.add(points, triangles, colors, normals, slot, alpha, uvs)

    def stem(self, slot, path, radii, color_low, color_high=None, sides=6, tile=0.5, alpha=None):
        points, triangles, normals, along = tube(path, radii, sides)
        color_high = color_low if color_high is None else color_high
        self.add(points, triangles, mix(np.asarray(color_low)[None], np.asarray(color_high)[None], along[:, None]), normals, slot,
                 None if alpha is None else alpha * along, None, None, tile)

    def merge(self, other, move=(0, 0, 0), yaw=0.0, scale=1.0):
        c, s = np.cos(np.radians(yaw)), np.sin(np.radians(yaw))
        turn = np.array([[c, s, 0], [-s, c, 0], [0, 0, 1]])
        for points, normals, colors, uvs, triangles, slots, weights in zip(*other.parts()):
            for slot in np.unique(slots):
                chosen = slots == slot
                used = triangles[chosen]
                index = np.unique(used)
                back = np.zeros(index.max() + 1, dtype=np.int64)
                back[index] = np.arange(len(index))
                self.add(points[index] @ turn * scale + np.asarray(move, dtype=float), back[used], colors[index, :3], normals[index] @ turn,
                         other.names[slot], colors[index, 3], uvs.reshape(-1, 3, 2)[chosen].reshape(-1, 2), None if weights is None else weights[index])

    def parts(self):
        first, triangles = 0, []
        for points, tris in zip(self.points, self.triangles):
            triangles.append(tris - first)
            first += len(points)
        return self.points, self.normals, self.colors, self.uvs, triangles, self.slots, self.weights

    def arrays(self):
        return (np.concatenate(self.points), np.concatenate(self.normals), np.concatenate(self.colors),
                np.concatenate(self.uvs), np.concatenate(self.triangles), np.concatenate(self.slots))

    def triangle_count(self):
        return sum(len(t) for t in self.triangles)

    def to_object(self, name):
        points, normals, colors, uvs, triangles, slots = self.arrays()
        mesh = bpy.data.meshes.new(name)
        mesh.vertices.add(len(points))
        mesh.vertices.foreach_set("co", points.astype(np.float32).ravel())
        mesh.loops.add(len(triangles) * 3)
        mesh.loops.foreach_set("vertex_index", triangles.astype(np.int32).ravel())
        mesh.polygons.add(len(triangles))
        mesh.polygons.foreach_set("loop_start", np.arange(0, len(triangles) * 3, 3, dtype=np.int32))
        mesh.polygons.foreach_set("material_index", slots.astype(np.int32))
        for slot in self.names:
            mesh.materials.append(bpy.data.materials.get(slot) or bpy.data.materials.new(slot))
        mesh.update(calc_edges=True)
        layer = mesh.color_attributes.new("Color", "FLOAT_COLOR", "POINT")
        layer.data.foreach_set("color", colors.astype(np.float32).ravel())
        uv = mesh.uv_layers.new(name="UV")
        uv.data.foreach_set("uv", uvs.astype(np.float32).ravel())
        mesh.polygons.foreach_set("use_smooth", np.ones(len(triangles), dtype=bool))
        mesh.normals_split_custom_set_from_vertices(normals.astype(np.float32))
        mesh.validate()
        thing = bpy.data.objects.new(name, mesh)
        bpy.context.scene.collection.objects.link(thing)
        return thing


def _decimate(points, quads, target):
    """Blender's own simplifier, on a mesh that exists only for this."""
    mesh = bpy.data.meshes.new("raw")
    mesh.from_pydata(points.tolist(), [], quads.tolist())
    thing = bpy.data.objects.new("raw", mesh)
    bpy.context.scene.collection.objects.link(thing)
    triangles = len(quads) * 2
    if triangles > target:
        modifier = thing.modifiers.new("fewer", "DECIMATE")
        modifier.ratio = target / triangles
        modifier.use_collapse_triangulate = True
    else:
        thing.modifiers.new("triangles", "TRIANGULATE")
    result = thing.evaluated_get(bpy.context.evaluated_depsgraph_get()).to_mesh()
    out_points = np.zeros(len(result.vertices) * 3, dtype=np.float32)
    result.vertices.foreach_get("co", out_points)
    result.calc_loop_triangles()
    out_triangles = np.zeros(len(result.loop_triangles) * 3, dtype=np.int32)
    result.loop_triangles.foreach_get("vertices", out_triangles)
    bpy.data.objects.remove(thing)
    bpy.data.meshes.remove(mesh)
    return out_points.reshape(-1, 3).astype(float), out_triangles.reshape(-1, 3)


def sculpt(base, low, high, cell, target, detail=None, settle=2):
    """Turns a distance field into a mesh of about `target` triangles. detail(points) pushes the surface out
    (positive) or in; it is costly noise, so on the grid it is only worked out close to the surface.

    Returns points, triangles, normals and how open each point is to the sky and the air around it (0..1)."""
    low, high = np.asarray(low, dtype=float), np.asarray(high, dtype=float)
    axes = [np.arange(low[i], high[i] + cell, cell) for i in range(3)]
    grid_points = np.stack(np.meshgrid(*axes, indexing="ij"), -1)
    values = np.empty(grid_points.shape[:3], dtype=np.float32)
    field = base if detail is None else lambda p: base(p) - detail(p)
    for start in range(0, len(axes[0]), 24):  # in slices, to keep the memory small
        part = grid_points[start:start + 24]
        solid = base(part)
        if detail is not None:
            near = np.abs(solid) < cell * 2.0 + 0.16 * float(np.max(high - low))
            solid[near] -= detail(part[near])
        values[start:start + 24] = solid
    grid = openvdb.FloatGrid(1e3)
    grid.copyFromArray(values)
    points, quads = grid.convertToQuads(0.0)
    points, triangles = _decimate(points.astype(float) * cell + low, quads, target)

    def slope(p, step):
        return np.stack([field(p + e) - field(p - e) for e in np.eye(3) * step], -1) / (2.0 * step)

    for _ in range(settle):
        gradient = slope(points, cell * 0.5)
        size = np.maximum(length(gradient), 0.3)
        points = points - (gradient / size[:, None]) * np.clip(field(points) / size, -cell, cell)[:, None]
    normals = unit(slope(points, cell * 0.6))
    # All faces look outwards, or none does and all get turned. Turning them one by one would open holes where the surface folds.
    a, b, c = (points[triangles[:, i]] for i in range(3))
    if np.sum(np.cross(b - a, c - a) * normals[triangles].mean(1)) < 0:
        triangles = triangles[:, ::-1].copy()
    size = float(np.max(high - low))
    open_air = 1.0
    for step in (0.015, 0.04, 0.09):
        open_air = open_air - 0.33 * np.clip(1.0 - field(points + normals * size * step) / (size * step), 0.0, 1.0)
    return points, triangles, normals, np.clip(open_air, 0.0, 1.0)


def strips(roots, directions, lengths, widths, colors_low, colors_high, segments=3, droop=0.5, side=None, taper=1.0, lift=0.0, curl=None, alpha=None):
    """Many thin blades at once. They start along `directions` and bend towards the ground by `droop`.

    Returns points, triangles, colors, normals, alpha, uvs. lift leans the normals upwards, which makes a
    field of grass take the light like a soft surface and not like a bag of knives."""
    roots = np.asarray(roots, dtype=float)
    n = len(roots)
    spread = lambda value: np.broadcast_to(np.asarray(value, dtype=float), (n,))
    lengths, widths, droop = spread(lengths), spread(widths), spread(droop)
    d = unit(np.broadcast_to(np.asarray(directions, dtype=float), (n, 3)))
    if side is None:
        side = np.cross(d, UP)
        flat = length(side) < 0.15
        angle = _hash(np.arange(n), np.arange(n) * 7, np.zeros(n, dtype=np.int64), 5) * 2 * np.pi
        side = np.where(flat[:, None], np.stack([np.cos(angle), np.sin(angle), np.zeros(n)], -1), side)
    side = unit(np.broadcast_to(np.asarray(side, dtype=float), (n, 3)))
    rows = segments + 1
    points, normals = np.zeros((n, rows, 2, 3)), np.zeros((n, rows, 2, 3))
    p = roots.copy()
    for row in range(rows):
        t = row / segments
        across = unit(side - d * np.sum(side * d, -1)[:, None])
        width = widths * np.maximum((1.0 - t) ** 0.75 * taper + (1.0 - taper), 0.02) * (0.75 + 0.25 * np.sin(np.pi * min(t * 1.6, 1.0)))
        face = unit(np.cross(across, d))
        points[:, row, 0] = p - across * width[:, None] * 0.5
        points[:, row, 1] = p + across * width[:, None] * 0.5
        normals[:, row, :] = unit(face * (1.0 - lift) + UP * lift)[:, None, :]
        d = unit(d + np.array([0, 0, -1.0]) * (droop / segments)[:, None] * (0.6 + t) + (0 if curl is None else curl / segments))
        p = p + d * (lengths / segments)[:, None]
    t = np.linspace(0, 1, rows)[None, :, None, None]
    low = np.broadcast_to(np.asarray(colors_low, dtype=float), (n, 3))[:, None, None, :]
    high = np.broadcast_to(np.asarray(colors_high, dtype=float), (n, 3))[:, None, None, :]
    colors = np.broadcast_to(low + (high - low) * t, (n, rows, 2, 3))
    base = np.arange(n)[:, None, None] * rows * 2 + np.arange(segments)[None, :, None] * 2
    triangles = (base + np.array([0, 1, 3, 0, 3, 2])[None, None, :]).reshape(-1, 3)
    move = np.broadcast_to((t[..., 0] ** 1.6), (n, rows, 2)) if alpha is None else np.broadcast_to(np.asarray(alpha, dtype=float).reshape(-1, 1, 1), (n, rows, 2))
    uvs = np.stack([np.broadcast_to(np.array([0.0, 1.0])[None, None, :], (n, rows, 2)), np.broadcast_to(t[..., 0], (n, rows, 2))], -1)
    return points.reshape(-1, 3), triangles, colors.reshape(-1, 3), normals.reshape(-1, 3), move.reshape(-1), uvs.reshape(-1, 2)


def tube(path, radii, sides=6, closed_end=True):
    """A stem along a path. Returns points, triangles, normals and how far along each point is (0..1)."""
    path = np.asarray(path, dtype=float)
    radii = np.broadcast_to(np.asarray(radii, dtype=float), (len(path),))
    forward = unit(np.gradient(path, axis=0))
    across = np.cross(forward[0], UP if abs(forward[0][2]) < 0.9 else np.array([1.0, 0, 0]))
    rings, normals = [], []
    angle = np.arange(sides) * 2 * np.pi / sides
    for point, d, r in zip(path, forward, radii):
        across = unit(across - d * np.dot(across, d))
        other = np.cross(d, across)
        out = np.cos(angle)[:, None] * across + np.sin(angle)[:, None] * other
        rings.append(point + out * r)
        normals.append(out)
    n = len(path)
    i, j = np.meshgrid(np.arange(n - 1), np.arange(sides), indexing="ij")
    a, b = i * sides + j, i * sides + (j + 1) % sides
    triangles = np.concatenate([np.stack([a, b, b + sides], -1).reshape(-1, 3), np.stack([a, b + sides, a + sides], -1).reshape(-1, 3)])
    points, normals = np.concatenate(rings), np.concatenate(normals)
    along = np.repeat(np.linspace(0, 1, n), sides)
    if closed_end:
        for ring, center, d, flip in ((0, path[0], -forward[0], True), (n - 1, path[-1], forward[-1], False)):
            points = np.concatenate([points, center[None] + d * radii[ring] * 0.3])
            normals = np.concatenate([normals, d[None]])
            along = np.concatenate([along, [float(ring > 0)]])
            a = ring * sides + np.arange(sides)
            b = ring * sides + (np.arange(sides) + 1) % sides
            tip = np.full(sides, len(points) - 1)
            triangles = np.concatenate([triangles, np.stack([b, a, tip] if flip else [a, b, tip], -1)])
    return points, triangles, normals, along


def crooked(rng, start, direction, size, steps, wander, rise=0.0):
    """A path that wanders like wood does."""
    d = unit(direction)
    path = [np.asarray(start, dtype=float)]
    for _ in range(steps):
        d = unit(d + rng.normal(0, wander, 3) + np.array([0, 0, rise]))
        path.append(path[-1] + d * size / steps)
    return np.array(path)


def leaves(rng, centers, outward, size, colors, droop=0.25):
    """Small folded leaves. Returns the same tuple as strips."""
    n = len(centers)
    d = unit(np.asarray(outward) + rng.normal(0, 0.45, (n, 3)) + np.array([0, 0, 0.15]))
    across = unit(np.cross(d, unit(rng.normal(0, 1, (n, 3)) + UP * 1.5)))
    up = np.cross(across, d)
    s = np.broadcast_to(np.asarray(size, dtype=float), (n,))[:, None]
    base, tip = centers, centers + d * s - UP * s * droop
    middle = centers + d * s * 0.48
    left, right = middle + across * s * 0.30 + up * s * 0.10, middle - across * s * 0.30 + up * s * 0.10
    points = np.stack([base, left, tip, right], 1)
    shade = np.stack([colors * 0.75, colors, colors * 1.08, colors * 0.95], 1)
    normals = np.repeat(unit(up * 0.6 + unit(np.asarray(outward)) * 0.6 + UP * 0.4)[:, None], 4, 1)
    triangles = (np.arange(n)[:, None] * 4 + np.array([0, 2, 1, 0, 3, 2])).reshape(-1, 3)
    uvs = np.tile(np.array([[0.5, 0], [0, 0.5], [0.5, 1], [1, 0.5]]), (n, 1))
    return points.reshape(-1, 3), triangles, shade.reshape(-1, 3), normals.reshape(-1, 3), np.tile([0.25, 0.4, 0.55, 0.4], n), uvs


def scatter_on(rng, points, triangles, count, keep=None):
    """Random places on a surface. Returns the triangle and the three corner weights of each."""
    a, b, c = (points[triangles[:, i]] for i in range(3))
    area = length(np.cross(b - a, c - a))
    if keep is not None:
        area = area * keep
    picked = rng.choice(len(triangles), count, p=area / area.sum())
    u, v = rng.uniform(size=count), rng.uniform(size=count)
    over = u + v > 1
    u[over], v[over] = 1 - u[over], 1 - v[over]
    return picked, np.stack([1 - u - v, u, v], -1)


def at_places(values, triangles, picked, corners):
    return np.einsum("ij,ijk->ik", corners, values[triangles[picked]])


# ---------------------------------------------------------------------------------------------------
# Files and pictures
# ---------------------------------------------------------------------------------------------------
def clear_scene():
    for thing in list(bpy.data.objects):
        bpy.data.objects.remove(thing)
    for mesh in list(bpy.data.meshes):
        bpy.data.meshes.remove(mesh)


def export_fbx(path, things, rigged=False):
    """Writes centimeters, as Unreal wants them, so nothing is scaled on import."""
    scene = bpy.context.scene
    scene.unit_settings.system = "METRIC"
    scene.unit_settings.scale_length = 0.01
    bpy.ops.object.select_all(action="DESELECT")
    for thing in things:
        thing.select_set(True)
    bpy.context.view_layer.objects.active = things[0]
    bpy.ops.export_scene.fbx(filepath=path, use_selection=True, object_types={"MESH", "ARMATURE"} if rigged else {"MESH"}, apply_unit_scale=True,
                             mesh_smooth_type="OFF", use_tspace=False, colors_type="LINEAR", prioritize_active_color=True, add_leaf_bones=False,
                             bake_anim=False, path_mode="STRIP", use_mesh_modifiers=not rigged, primary_bone_axis="X", secondary_bone_axis="Y")


def scale_mesh(thing, factor):
    mesh = thing.data
    co = np.zeros(len(mesh.vertices) * 3, dtype=np.float32)
    mesh.vertices.foreach_get("co", co)
    mesh.vertices.foreach_set("co", co * factor)
    mesh.update()


def preview_material(name):
    """Good enough to judge shape and color in a Blender picture; the real materials are made in Unreal."""
    material = bpy.data.materials.get(name) or bpy.data.materials.new(name)
    material.use_backface_culling = False
    material.use_nodes = True
    nodes, links = material.node_tree.nodes, material.node_tree.links
    nodes.clear()
    color = nodes.new("ShaderNodeVertexColor")
    color.layer_name = "Color"
    gamma = nodes.new("ShaderNodeGamma")
    gamma.inputs["Gamma"].default_value = 2.2
    surface = nodes.new("ShaderNodeBsdfPrincipled")
    surface.inputs["Roughness"].default_value = {"Eye": 0.08, "Shell": 0.35, "Water": 0.05, "Skin": 0.55}.get(name, 0.85)
    out = nodes.new("ShaderNodeOutputMaterial")
    links.new(color.outputs["Color"], gamma.inputs["Color"])
    links.new(gamma.outputs["Color"], surface.inputs["Base Color"])
    links.new(surface.outputs["BSDF"], out.inputs["Surface"])


def picture(path, look_from, look_at, size=(1280, 720), lens=50.0, sun=(50.0, -40.0), ground=True):
    """Renders what is in the scene."""
    import mathutils

    scene = bpy.context.scene
    scene.unit_settings.scale_length = 1.0
    for slot in bpy.data.materials:
        preview_material(slot.name)
    made = []
    camera = bpy.data.objects.new("camera", bpy.data.cameras.new("camera"))
    camera.data.lens = lens
    camera.data.clip_end = 20000.0
    camera.location = look_from
    camera.rotation_euler = (mathutils.Vector(look_at) - mathutils.Vector(look_from)).to_track_quat("-Z", "Y").to_euler()
    light = bpy.data.objects.new("sun", bpy.data.lights.new("sun", "SUN"))
    light.data.energy, light.data.angle, light.data.color = 3.2, 0.03, (1.0, 0.93, 0.82)
    light.rotation_euler = (np.radians(90.0 - sun[0]), 0.0, np.radians(sun[1]))
    made += [camera, light]
    if ground:
        mesh = bpy.data.meshes.new("ground")
        mesh.from_pydata([(-400, -400, 0), (400, -400, 0), (400, 400, 0), (-400, 400, 0)], [], [(0, 1, 2, 3)])
        layer = mesh.color_attributes.new("Color", "FLOAT_COLOR", "POINT")
        layer.data.foreach_set("color", np.tile([0.42, 0.36, 0.25, 1.0], 4).astype(np.float32))
        mesh.materials.append(bpy.data.materials.get("Ground") or bpy.data.materials.new("Ground"))
        preview_material("Ground")
        floor = bpy.data.objects.new("ground", mesh)
        made.append(floor)
    for thing in made:
        scene.collection.objects.link(thing)
    world = bpy.data.worlds.get("sky") or bpy.data.worlds.new("sky")
    world.use_nodes = True
    world.node_tree.nodes["Background"].inputs["Color"].default_value = (0.42, 0.52, 0.66, 1.0)
    world.node_tree.nodes["Background"].inputs["Strength"].default_value = 0.55
    scene.world = world
    scene.camera = camera
    scene.render.engine = "BLENDER_EEVEE"
    scene.eevee.taa_render_samples = 24
    scene.view_settings.view_transform = "AgX"
    scene.render.resolution_x, scene.render.resolution_y = size
    scene.render.filepath = path
    bpy.ops.render.render(write_still=True)
    for thing in made:
        bpy.data.objects.remove(thing)
