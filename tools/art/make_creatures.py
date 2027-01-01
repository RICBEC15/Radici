"""Makes the people and the animals of the Era 1 opening: shape, clothes, hair, fur and skeleton.

    blender --background --factory-startup --python tools/art/make_creatures.py -- --out DIR [--only Oru] [--pictures DIR]

The band is always dressed in hides. Children are their own models with a child's proportions; the
Immortal's body builder (character/), which is for adults only, is never used for them.

Bones are named the same for everyone, and everyone stands facing +X with the arms a little away from
the body, so one set of movements (RadiciPuppet.cpp) works for all.
"""

import argparse
import os
import sys

import bpy
import numpy as np

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from shapes import (UP, Build, at_places, box, capsule, clear_scene, ellipsoid, export_fbx, fbm, length, mix, noise, paint,  # noqa: E402
                    picture, rng_for, scatter_on, sculpt, smax, smin, smooth, strips, tube, unit)

HIDE, HIDE_PALE, HIDE_DARK = (0.49, 0.345, 0.23), (0.63, 0.49, 0.35), (0.27, 0.185, 0.125)
CREATURES = {}


def creature(*names):
    def register(make):
        for index, name in enumerate(names):
            CREATURES[name] = (make, index)
        return make

    return register


# ---------------------------------------------------------------------------------------------------
# Skeleton and weights
# ---------------------------------------------------------------------------------------------------
class Rig:
    def __init__(self):
        self.names, self.parents, self.joints, self.tips, self.radii = [], [], [], [], []

    def bone(self, name, parent, joint, tip, radius):
        self.names.append(name)
        self.parents.append(parent)
        self.joints.append(np.asarray(joint, dtype=float))
        self.tips.append(np.asarray(tip, dtype=float))
        self.radii.append(radius)

    def joint(self, name):
        return self.joints[self.names.index(name)]

    def weights(self, points, only=None, soft=0.03, bias=None):
        """How much each bone pulls each point: the nearest bones win, softly. At most four."""
        reach = np.full((len(points), len(self.names)), 1e3)
        for index, name in enumerate(self.names):
            if (only is None and name != "root") or (only is not None and name in only):
                reach[:, index] = capsule(points, self.joints[index], self.tips[index], self.radii[index]) + (bias or {}).get(name, 0.0)
        w = np.exp(-(reach - reach.min(1, keepdims=True)) / soft)
        w[w < np.sort(w, axis=1)[:, -4][:, None]] = 0.0
        w[w < 0.03] = 0.0
        return w / w.sum(1, keepdims=True)


class Figure(Build):
    def __init__(self, rig):
        super().__init__()
        self.rig = rig
        self.factor = []

    def part(self, slot, points, triangles, colors, normals, alpha=None, uvs=None, only=None, soft=0.03, bias=None, tile=0.5):
        self.add(points, triangles, colors, normals, slot, alpha, uvs, self.rig.weights(points, only, soft, bias), tile)

    def carve(self, slot, field, low, high, cell, target, color, detail=None, alpha=None, **skin):
        points, triangles, normals, open_air = sculpt(field, low, high, cell, target, detail)
        self.part(slot, points, triangles, color(points, normals, open_air), normals, None if alpha is None else alpha(points, normals), None, **skin)
        return points, triangles, normals

    def rigged(self, name):
        """The mesh and its skeleton, in centimeters."""
        thing = self.to_object(name)
        mesh = thing.data
        co = np.zeros(len(mesh.vertices) * 3, dtype=np.float32)
        mesh.vertices.foreach_get("co", co)
        mesh.vertices.foreach_set("co", co * 100.0)
        weights = np.concatenate(self.weights)
        for index, bone in enumerate(self.rig.names):
            group = thing.vertex_groups.new(name=bone)
            rows = np.flatnonzero(weights[:, index] > 0)
            steps = np.round(weights[rows, index] * 100).astype(int)
            for step in np.unique(steps):
                if step:
                    group.add(rows[steps == step].tolist(), step / 100.0, "REPLACE")
        frame = bpy.data.armatures.new("Armature")
        skeleton = bpy.data.objects.new("Armature", frame)
        bpy.context.scene.collection.objects.link(skeleton)
        bpy.context.view_layer.objects.active = skeleton
        bpy.ops.object.mode_set(mode="EDIT")
        for bone, parent, joint, tip in zip(self.rig.names, self.rig.parents, self.rig.joints, self.rig.tips):
            made = frame.edit_bones.new(bone)
            made.head, made.tail = joint * 100.0, tip * 100.0
            if parent:
                made.parent = frame.edit_bones[parent]
        bpy.ops.object.mode_set(mode="OBJECT")
        thing.parent = skeleton
        thing.modifiers.new("Armature", "ARMATURE").object = skeleton
        return thing, skeleton


# ---------------------------------------------------------------------------------------------------
# Hair and fur: ribbons that lie on whatever is under them
# ---------------------------------------------------------------------------------------------------
def slope(field, p, step=0.004):
    return np.stack([field(p + e) - field(p - e) for e in np.eye(3) * step], -1) / (2 * step)


def locks(roots, directions, lengths, widths, low, high, field, steps=4, fall=0.5, gap=0.004, spread=0.0, rng=None, lift=0.0, point=0.9, layer=None, free=None):
    """Locks that grow from roots, bend down by `fall` and slide over the field instead of entering it.

    With layer (one thickness per lock) they also lie on it, no farther than that; below the height
    `free` they let go and hang."""
    n = len(roots)
    lengths, widths, fall = (np.broadcast_to(np.asarray(v, dtype=float), (n,)) for v in (lengths, widths, fall))
    p, d = np.array(roots, dtype=float), unit(directions)
    path, outs = [p], [unit(slope(field, p))]
    for k in range(steps):
        wobble = 0 if rng is None else rng.normal(0, spread, (n, 3))
        d = unit(d + np.array([0, 0, -1.0]) * (fall * (0.5 + k) / steps)[:, None] + wobble)
        nxt = p + d * (lengths / steps)[:, None]
        for _ in range(2):
            out = unit(slope(field, nxt))
            away = field(nxt)
            nxt = nxt + out * np.maximum(gap * (1 + k * 0.5) - away, 0.0)[:, None]
            if layer is not None:
                nxt = nxt - out * (np.maximum(away - layer, 0.0) * (0.15 + 0.85 * smooth(free - 0.05, free + 0.01, nxt[:, 2])))[:, None]
        d = unit(nxt - p)
        p = nxt
        path.append(p)
        outs.append(out)
    rows = steps + 1
    points, normals = np.zeros((n, rows, 2, 3)), np.zeros((n, rows, 2, 3))
    for k in range(rows):
        along = unit(path[min(k + 1, steps)] - path[max(k - 1, 0)])
        out = unit(outs[k] - along * np.sum(outs[k] * along, -1)[:, None] + 1e-6)
        across = np.cross(along, out)
        t = k / steps
        width = widths * (1.0 - point * t**1.8) * (0.7 + 0.3 * min(1.0, t * 3))
        points[:, k, 0], points[:, k, 1] = path[k] - across * width[:, None] * 0.5, path[k] + across * width[:, None] * 0.5
        normals[:, k, 0], normals[:, k, 1] = unit(out - across * 0.35 + UP * lift), unit(out + across * 0.35 + UP * lift)
    t = np.linspace(0, 1, rows)[None, :, None, None]
    low = np.broadcast_to(np.asarray(low, dtype=float), (n, 3))[:, None, None, :]
    high = np.broadcast_to(np.asarray(high, dtype=float), (n, 3))[:, None, None, :]
    colors = np.broadcast_to(low + (high - low) * t, (n, rows, 2, 3))
    base = np.arange(n)[:, None, None] * rows * 2 + np.arange(steps)[None, :, None] * 2
    triangles = (base + np.array([0, 1, 3, 0, 3, 2])[None, None, :]).reshape(-1, 3)
    uvs = np.stack([np.broadcast_to(np.array([0.0, 1.0])[None, None, :], (n, rows, 2)), np.broadcast_to(t[..., 0], (n, rows, 2))], -1)
    return points.reshape(-1, 3), triangles, colors.reshape(-1, 3), normals.reshape(-1, 3), uvs.reshape(-1, 2)


def in_front(q, low, high, side, ahead):
    """Is this point (in head units) in front of the face?"""
    return (q[:, 0] > ahead) & (np.abs(q[:, 1]) < side) & (q[:, 2] > low) & (q[:, 2] < high)


def comb_out(made, count, unwanted):
    """Drops the locks that pass through a place where no hair should be."""
    points, triangles, colors, normals, uvs = made
    each = len(points) // count
    keep = ~unwanted(points).reshape(count, each).any(1)
    chosen = np.repeat(keep, each)
    faces = triangles.reshape(count, -1, 3)[keep] - (np.flatnonzero(keep) * each)[:, None, None] + (np.arange(keep.sum()) * each)[:, None, None]
    return points[chosen], faces.reshape(-1, 3), colors[chosen], normals[chosen], uvs[chosen]


def coat(figure, slot, rng, surface, count, keep, comb, size, width, low, high, field, lift=0.35, steps=2, fall=0.25, only=None, soft=0.03, shade=None):
    """Fur: short ribbons all over a mesh, combed along `comb(points, normals)`."""
    points, triangles, normals = surface
    picked, corners = scatter_on(rng, points, triangles, count, None if keep is None else np.clip(keep(points[triangles].mean(1), unit(normals[triangles].mean(1))), 0, None) + 1e-9)
    at, out = at_places(points, triangles, picked, corners), unit(at_places(normals, triangles, picked, corners))
    way = comb(at, out)
    way = unit(way - out * np.sum(way * out, -1)[:, None] + rng.normal(0, 0.18, at.shape))
    light = rng.uniform(0.78, 1.22, (count, 1))
    low, high = (c(at) if callable(c) else np.broadcast_to(np.asarray(c, dtype=float), (count, 3)) for c in (low, high))
    made = locks(at - out * 0.003, unit(way + out * lift), np.asarray(size(at) if callable(size) else size) * rng.uniform(0.7, 1.25, count), width * rng.uniform(0.7, 1.3, count),
                 np.clip(low * light, 0, 1), np.clip(high * light, 0, 1), field, steps, fall, 0.003)
    root_weights = figure.rig.weights(at, only, soft)
    figure.add(made[0], made[1], made[2], made[3], slot, None, made[4], np.repeat(root_weights, (steps + 1) * 2, 0))


# ---------------------------------------------------------------------------------------------------
# People
# ---------------------------------------------------------------------------------------------------
ADULT = dict(ankle=0.045, knee=0.283, hip=0.520, pelvis=0.555, waist=0.620, chest=0.715, neck=0.835, skull=0.875, shoulder=0.815, arm=(0.172, 0.148), hand=0.100, hip_y=0.053, foot=0.150)
CHILD = dict(ankle=0.050, knee=0.268, hip=0.480, pelvis=0.515, waist=0.585, chest=0.680, neck=0.790, skull=0.828, shoulder=0.775, arm=(0.160, 0.136), hand=0.094, hip_y=0.050, foot=0.150)


def skeleton_of(spec):
    h, k = spec["height"], ADULT if not spec.get("child") else CHILD
    rig = Rig()
    broad = spec["broad"]
    rig.bone("root", None, (0, 0, 0), (0, 0, 0.1), 0.01)
    rig.bone("pelvis", "root", (0, 0, k["pelvis"] * h), (0, 0, k["waist"] * h), 0.085 * h)
    rig.bone("spine", "pelvis", (0, 0, k["waist"] * h), (0, 0, k["chest"] * h), 0.080 * h)
    rig.bone("chest", "spine", (0, 0, k["chest"] * h), (-0.005 * h, 0, k["neck"] * h), 0.085 * h)
    rig.bone("neck", "chest", (-0.008 * h, 0, k["neck"] * h), (0.004 * h, 0, k["skull"] * h), 0.034 * h)
    rig.bone("head", "neck", (0.004 * h, 0, k["skull"] * h), (0.004 * h, 0, h), 0.055 * h)
    for side, tag in ((1, "_l"), (-1, "_r")):
        shoulder = np.array([-0.008 * h, side * 0.100 * h * broad, k["shoulder"] * h])
        a1, a2 = np.radians(31), np.radians(25)
        elbow = shoulder + unit((0.03, side * np.sin(a1), -np.cos(a1))) * k["arm"][0] * h
        wrist = elbow + unit((0.15, side * np.sin(a2), -np.cos(a2))) * k["arm"][1] * h
        tip = wrist + unit((0.12, side * np.sin(a2 * 0.9), -np.cos(a2 * 0.9))) * k["hand"] * h
        rig.bone("upperarm" + tag, "chest", shoulder, elbow, 0.026 * h)
        rig.bone("forearm" + tag, "upperarm" + tag, elbow, wrist, 0.021 * h)
        rig.bone("hand" + tag, "forearm" + tag, wrist, tip, 0.018 * h)
        hip = np.array([0, side * k["hip_y"] * h, k["hip"] * h])
        knee = np.array([0.006 * h, side * k["hip_y"] * 0.92 * h, k["knee"] * h])
        ankle = np.array([-0.006 * h, side * k["hip_y"] * 0.90 * h, k["ankle"] * h])
        rig.bone("thigh" + tag, "pelvis", hip, knee, 0.042 * h)
        rig.bone("shin" + tag, "thigh" + tag, knee, ankle, 0.026 * h)
        rig.bone("foot" + tag, "shin" + tag, ankle, ankle + np.array([k["foot"] * 0.72 * h, side * 0.006 * h, -0.030 * h]), 0.016 * h)
    return rig


def head_field(spec, center, s):
    """A face out of simple shapes, in a 23 cm head's centimeters: x forward from the ears, z up from the middle."""
    child, woman, old = spec.get("child", 0.0), spec.get("woman", 0.0), spec.get("old", 0.0)
    man = (1 - woman) * (1 - child)
    place = lambda x, y, z: np.array([x, y, z])
    jaw = 1.0 + 0.10 * man - 0.14 * child - 0.05 * woman

    def field(p):
        q = (p - center) / s
        m = np.stack([q[..., 0], np.abs(q[..., 1]), q[..., 2]], -1)  # both halves of a face at once
        d = ellipsoid(q, place(-1.0, 0, 2.2 + 0.3 * child), (9.5 + 0.3 * child, 7.5 + 0.5 * child, 9.1))
        d = smin(d, ellipsoid(q, place(3.1, 0, -2.9 + 0.5 * child), (5.6, 5.2, 5.5 - 0.5 * child)), 2.4)
        d = smin(d, capsule(m, place(-1.4, 4.4 * jaw, -6.0 + child), place(5.6 - child, 1.6 * jaw, -9.6 + 1.7 * child), 1.75, 1.55), 2.3)
        d = smin(d, ellipsoid(q, place(6.3 - 0.8 * child, 0, -9.5 + 1.7 * child), (2.0, 2.3 * jaw, 1.9)), 1.7)
        d = smin(d, ellipsoid(m, place(4.1, 3.5, -3.4), np.array((2.1, 2.2, 2.3)) * (1 + 0.25 * child - 0.22 * old)), 2.2)
        d = smin(d, ellipsoid(m, place(4.3, 5.0, -1.3), np.array((1.4, 1.6, 1.0)) * (1 + 0.15 * old)), 2.0)
        d = smin(d, ellipsoid(q, place(6.5 - 0.5 * child, 0, 2.9), (1.9 + 0.6 * man, 5.2, 1.25)), 2.4 if child else 1.9)  # brow
        d = smax(d, -ellipsoid(m, place(9.3, 3.25, 0.15), (2.3, 2.15, 1.45)), 1.1)  # eye sockets
        # Nose: short and round on a child.
        long = 1.0 - 0.28 * child
        d = smin(d, capsule(q, place(7.4, 0, 1.0), place(9.9 - 1.2 * child, 0, -3.4 * long), 0.62, 0.90), 0.9)
        d = smin(d, ellipsoid(q, place(9.75 - 1.1 * child, 0, -3.7 * long), np.array((1.05, 1.2, 1.0)) * (1 - 0.12 * child + 0.15 * old)), 0.6)
        d = smin(d, ellipsoid(m, place(8.5 - 0.9 * child, 1.4, -4.1 * long), np.array((0.95, 0.80, 0.70)) * (1 - 0.1 * child)), 0.6)
        d = smax(d, -ellipsoid(m, place(9.0 - 1.0 * child, 0.72, -4.75 * long), (0.55, 0.38, 0.42)), 0.25)  # nostrils
        # Mouth: two lips and the line between them.
        lip = -6.3 + 0.9 * child
        d = smin(d, ellipsoid(q, place(7.7 - 0.7 * child, 0, lip + 0.15), (0.75, 2.2, 0.55)), 0.8)
        d = smin(d, ellipsoid(q, place(7.55 - 0.7 * child, 0, lip - 0.85), (0.85, 1.9, 0.60)), 0.8)
        smile = lip - 0.34 + 0.035 * q[..., 1] ** 2
        d = smax(d, 0.17 - np.sqrt((q[..., 2] - smile) ** 2 + np.maximum(8.0 - 0.7 * child - q[..., 0], 0) ** 2 + np.maximum(np.abs(q[..., 1]) - 2.3, 0) ** 2), 0.16)
        # Eyelids: a shell around the eye, open in the middle.
        eye = place(6.35 - 0.35 * child, 3.2, 0.25)
        lids = length(m - eye) - 1.62 - 0.10 * child
        opening = np.abs(m[..., 2] - 0.20 + 0.10 * (m[..., 1] - 3.2)) - (0.56 + 0.26 * child - 0.14 * old) * np.sqrt(np.clip(1 - ((m[..., 1] - 3.2) / 1.75) ** 2, 0, 1))
        d = smin(d, smax(lids, -opening, 0.18), 0.45)
        # Ears.
        ear = ellipsoid(m, place(-1.2, 7.5 + 0.4 * child, -0.9), (1.8, 0.85, 3.0))
        ear = smax(ear, -ellipsoid(m, place(-0.7, 8.4 + 0.4 * child, -0.5), (1.0, 0.7, 1.9)), 0.3)
        d = smin(d, ear, 0.5)
        if old:  # a few deep lines
            for z, where in ((5.0, 0.8), (6.3, 0.9), (4.0, 0.6)):
                d = smax(d, 0.13 * where - np.sqrt((q[..., 2] - z - 0.15 * np.sin(q[..., 1] * 1.3)) ** 2 + np.maximum(6.0 - q[..., 0], 0) ** 2), 0.3)
            d = smax(d, 0.16 - capsule(m, place(8.3, 1.9, -3.9), place(6.9, 3.3, -7.3), 0.0), 0.35)
        return d * s

    return field


def paint_face(spec, center, s, skin, lips):
    child, old, woman = spec.get("child", 0.0), spec.get("old", 0.0), spec.get("woman", 0.0)
    hair = np.asarray(spec["hair"])

    def color(p, n, open_air):
        q = (p - center) / s
        side = np.abs(q[:, 1])
        c = np.tile(np.asarray(skin), (len(p), 1)) * (1 + 0.05 * fbm(p, 0.02, 3, 400))[:, None]
        red = np.multiply(skin, (1.10, 0.80, 0.74))
        c = paint(c, red, 0.55 * np.exp(-(((side - 4.2) / 1.9) ** 2 + ((q[:, 2] + 3.0) / 1.9) ** 2)) * smooth(2, 5, q[:, 0]))
        c = paint(c, red, 0.55 * np.exp(-(length(q - np.array([9.5, 0, -3.5])) / 1.7) ** 2))
        c = paint(c, red, 0.5 * smooth(6.6, 7.6, side) * smooth(1.5, -0.5, q[:, 0]))
        lip = -6.65 + 0.9 * child
        mouth = smooth(1.0, 0.72, np.sqrt((q[:, 1] / (2.35 + 0.1 * woman)) ** 2 + ((q[:, 2] - lip) / 1.05) ** 2)) * smooth(6.0, 6.8, q[:, 0])
        c = paint(c, lips, 0.85 * mouth)
        c = paint(c, np.multiply(skin, 0.30), 0.9 * mouth * smooth(0.30, 0.05, np.abs(q[:, 2] - lip - 0.02 - 0.035 * q[:, 1] ** 2)))
        t = np.clip((side - 1.0) / 4.3, 0, 1)
        arch = 2.45 + 0.9 * t - 0.95 * t * t + 0.1 * child
        brow = smooth(1.0, 0.45, np.abs(q[:, 2] - arch) / (0.52 - 0.24 * t)) * smooth(0.7, 1.3, side) * smooth(5.6, 4.9, side) * smooth(4.0, 5.0, q[:, 0])
        c = paint(c, hair * 0.9 + 0.1 * np.asarray(skin), (0.85 - 0.25 * child) * brow * (0.75 + 0.5 * noise(p, (0.01, 0.0025, 0.01), 401)))
        rim = np.abs(length(np.stack([q[:, 0], side, q[:, 2]], -1) - np.array([6.35 - 0.35 * child, 3.2, 0.25])) - 1.6)
        c = paint(c, np.multiply(skin, 0.42), 0.75 * smooth(0.25, 0.0, rim) * smooth(1.25, 0.4, np.abs(q[:, 2] - 0.3)) * smooth(6.5, 7.3, q[:, 0]))  # lashes
        if old:
            c = paint(c, np.multiply(skin, 0.70), 0.5 * smooth(0.15, 0.45, np.abs(noise(q, (3.0, 2.2, 0.75), 402))) * smooth(3, 6, q[:, 0]))
        smudge = spec.get("dirt", 0.25) * smooth(0.05, 0.5, fbm(p, 0.07, 4, 403 + int(spec["height"] * 100)))
        c = paint(c, (0.30, 0.235, 0.18), smudge)
        return c * (0.42 + 0.58 * open_air)[:, None]

    return color


def eyeballs(figure, center, s, spec):
    """Two small balls: white, iris, pupil and a speck of light painted on."""
    child = spec.get("child", 0.0)
    rows, turns = 14, 22
    angle = np.concatenate([np.linspace(0, 0.95, 9), np.linspace(1.2, np.pi, rows - 9)])
    spin = np.arange(turns) * 2 * np.pi / turns
    a, b = np.meshgrid(angle, spin, indexing="ij")
    ball = np.stack([np.cos(a), np.sin(a) * np.cos(b), np.sin(a) * np.sin(b)], -1).reshape(-1, 3)
    i, j = np.meshgrid(np.arange(rows - 1), np.arange(turns), indexing="ij")
    p0, p1 = (i * turns + j).ravel(), (i * turns + (j + 1) % turns).ravel()
    faces = np.concatenate([np.stack([p0, p0 + turns, p1 + turns], -1), np.stack([p0, p1 + turns, p1], -1)])
    around = a.ravel()
    iris = np.asarray(spec.get("eyes", (0.30, 0.18, 0.09)))
    c = np.tile(np.array([[0.80, 0.77, 0.72]]), (len(ball), 1))
    c = paint(c, iris, smooth(0.66, 0.60, around))
    c = paint(c, iris * 0.35, smooth(0.50, 0.62, around) * smooth(0.68, 0.64, around))
    c = paint(c, (0.01, 0.01, 0.01), smooth(0.33, 0.27, around))
    for side in (1, -1):
        middle = center + np.array([6.35 - 0.35 * child, side * 3.2, 0.25]) * s
        figure.part("Eye", middle + ball * (1.50 + 0.10 * child) * s, faces, c, ball, np.zeros(len(ball)), np.zeros((len(ball), 2)), only=("head",))


def hand(figure, tag, side, h, skin, spec):
    """Palm, four fingers a little curled, a thumb."""
    rig = figure.rig
    wrist, tip = rig.joint("hand" + tag), rig.tips[rig.names.index("hand" + tag)]
    size = length(tip - wrist)
    ahead = unit(tip - wrist)
    inward = unit(np.array([0.10, -side, 0.0]) - ahead * np.dot(ahead, (0.10, -side, 0.0)))  # where the palm looks
    thumbward = np.cross(inward, ahead) * side
    at = lambda a, t, i: wrist + (ahead * a + thumbward * t + inward * i) * size
    fingers = []
    for k, (reach, t) in enumerate(((0.95, 0.165), (1.02, 0.055), (0.97, -0.055), (0.82, -0.155))):
        fingers.append((at(0.50, t * 1.0, 0.0), at(0.50 + 0.52 * (reach - 0.5), t * 1.12, 0.035), at(reach * 0.97, t * 1.15, 0.13), 0.056 - 0.004 * (k == 3), 0.040))

    def field(p):
        local = np.stack([(p - wrist) @ ahead, (p - wrist) @ thumbward, (p - wrist) @ inward], -1) / size
        d = box(local, (0.29, 0.0, 0.0), (0.27, 0.205, 0.075), 0.072) * size
        d = smin(d, capsule(p, at(-0.10, 0, 0), at(0.15, 0, 0), 0.135 * size, 0.125 * size), 0.06 * size)
        for a, b, c, r0, r1 in fingers:
            d = smin(d, np.minimum(capsule(p, a, b, r0 * size, r0 * 0.92 * size), capsule(p, b, c, r0 * 0.92 * size, r1 * size)), 0.022 * size)
        d = smin(d, np.minimum(capsule(p, at(0.08, 0.13, 0.03), at(0.34, 0.30, 0.10), 0.085 * size, 0.062 * size), capsule(p, at(0.34, 0.30, 0.10), at(0.56, 0.33, 0.14), 0.062 * size, 0.045 * size)), 0.05 * size)
        return d

    middle = wrist + ahead * size * 0.45
    dirt = spec.get("dirt", 0.25)

    def color(p, n, open_air):
        along = (p - wrist) @ ahead / size
        c = np.tile(np.asarray(skin), (len(p), 1)) * (1 + 0.05 * fbm(p, 0.02, 2, 410))[:, None]
        c = paint(c, np.multiply(skin, (1.08, 0.82, 0.76)), 0.45 * smooth(0.75, 1.0, along))
        c = paint(c, (0.27, 0.21, 0.16), dirt * 1.1 * smooth(0.0, 0.5, fbm(p, 0.03, 3, 411)))
        return c * (0.45 + 0.55 * open_air)[:, None]

    figure.carve("Skin", field, middle - size * 0.85, middle + size * 0.85, 0.0032 * h / 1.5, 950, color, only=("forearm" + tag, "hand" + tag), soft=0.012)


def foot(figure, tag, side, h, skin, spec):
    """A bare foot."""
    rig = figure.rig
    ankle = rig.joint("foot" + tag)
    size = 0.152 * h
    at = lambda x, y, z: np.array([ankle[0] + (x - 0.27) * size, ankle[1] + side * y * size, z * size])

    def field(p):
        d = smin(ellipsoid(p, at(0.12, 0.0, 0.14), np.array((0.15, 0.135, 0.15)) * size), ellipsoid(p, at(0.48, 0.01, 0.13), np.array((0.36, 0.155, 0.125)) * size), 0.10 * size)
        d = smin(d, ellipsoid(p, at(0.72, 0.0, 0.085), np.array((0.20, 0.195, 0.085)) * size), 0.08 * size)
        d = smin(d, capsule(p, at(0.26, 0.0, 0.18), ankle + np.array([0, 0, 0.055 * h]), 0.135 * size, 0.0185 * h), 0.10 * size)
        for k in range(5):  # the big toe is on the inside
            y = -0.135 + 0.070 * k
            reach = 0.985 - 0.014 * k**1.7
            d = smin(d, capsule(p, at(reach - 0.20, y * 0.95, 0.075), at(reach - 0.055, y, 0.050), (0.055 if k == 0 else 0.040) * size, (0.055 if k == 0 else 0.036) * size), 0.018 * size)
        return smax(d, 0.004 - p[..., 2], 0.006)

    def color(p, n, open_air):
        c = np.tile(np.asarray(skin), (len(p), 1)) * (1 + 0.05 * fbm(p, 0.02, 2, 420))[:, None]
        mud = smooth(0.075 * h, 0.0, p[:, 2] + 0.03 * h * fbm(p, 0.05, 3, 421)) * (0.55 + spec.get("dirt", 0.25))
        return paint(c, (0.25, 0.20, 0.155), mud) * (0.45 + 0.55 * open_air)[:, None]

    figure.carve("Skin", field, at(-0.1, -0.30 * side, -0.05) * np.array([1, 1, 1]) - np.array([0, 0.25 * size, 0]) * 0 - np.array([0.0, 0.12 * size if side > 0 else 0.72 * size, 0]) + np.array([0, 0.0, 0]),
                 at(1.1, 0, 0) + np.array([0.0, 0.34 * size, 0.0]) + np.array([0, 0, 0.11 * h]), 0.0042 * h / 1.5, 800, color, only=("shin" + tag, "foot" + tag), soft=0.018)


def dress(figure, rng, spec):
    """A hide tunic to the knee, a fur over the shoulders, a cord around the waist, wraps on the shins."""
    rig, h = figure.rig, spec["height"]
    k = ADULT if not spec.get("child") else CHILD
    broad, wide = spec["broad"], spec.get("wide", 1.0)
    z = {name: k[name] * h for name in ("pelvis", "waist", "chest", "neck", "shoulder", "hip", "knee")}
    hem = z["knee"] - spec.get("long", 0.0) * h
    arms = [(rig.joint("upperarm" + tag), rig.tips[rig.names.index("upperarm" + tag)]) for tag in ("_l", "_r")]
    seed = 430 + int(h * 100)

    def tunic(p):
        d = ellipsoid(p, (0, 0, z["chest"] + 0.02 * h), np.array((0.078 * wide, 0.108 * broad, 0.125)) * h)
        d = smin(d, ellipsoid(p, (0.006 * h, 0, z["waist"]), np.array((0.080, 0.095, 0.11)) * h * np.array((wide, wide, 1))), 0.05 * h)
        t = np.clip((z["pelvis"] + 0.03 * h - p[..., 2]) / (z["pelvis"] + 0.03 * h - hem), 0, 1.1)
        rx, ry = (0.086 + 0.034 * t) * h * wide, (0.100 + 0.036 * t) * h * (0.6 + 0.4 * wide)
        angle = np.arctan2(p[..., 1] / ry, p[..., 0] / rx)
        folds = 0.011 * h * t * (np.cos(angle * 8 + seed + 1.5 * noise(p, (1, 1, 0.3), seed)) + 0.5 * np.cos(angle * 13 + 2 * seed))
        skirt = (np.sqrt((p[..., 0] / rx) ** 2 + (p[..., 1] / ry) ** 2) - 1.0) * rx * 0.9 - folds
        uneven = hem + 0.022 * h * noise(np.stack([np.cos(angle), np.sin(angle), 0 * angle], -1), 0.35, seed + 1)
        skirt = smax(smax(skirt, uneven - p[..., 2], 0.012 * h), p[..., 2] - z["pelvis"] - 0.05 * h, 0.04 * h)
        d = smin(d, skirt, 0.045 * h)
        for a, b in arms:
            end = a + (b - a) * spec.get("sleeve", 0.78)
            sleeve = capsule(p, a, end, 0.046 * h, 0.040 * h)
            along = (p - end) @ unit(b - a)
            d = smin(d, smax(sleeve, along - 0.004 * h, 0.010 * h), 0.035 * h)
        return smax(d, -ellipsoid(p, (0.012 * h, 0, z["neck"] + 0.030 * h), (0.052 * h, 0.056 * h, 0.050 * h)), 0.012 * h)

    def hide(p, n, open_air):
        patchy = 0.5 + 0.5 * fbm(p, 0.28, 3, seed + 2)
        c = mix(np.asarray(spec.get("hide", HIDE)), HIDE_PALE, (0.65 * patchy)[:, None])
        c = c * (1 + 0.10 * fbm(p, 0.035, 3, seed + 3))[:, None]
        seam = smooth(0.008, 0.002, np.abs(p[:, 0] - 0.01 + 0.012 * noise(p, 0.15, seed + 4)))  # down the sides
        c = paint(c, HIDE_DARK, 0.75 * seam)
        c = paint(c, HIDE_DARK, 0.65 * smooth(hem + 0.10 * h, hem, p[:, 2] + 0.05 * h * fbm(p, 0.08, 3, seed + 5)))
        c = paint(c, (0.24, 0.19, 0.145), spec.get("dirt", 0.25) * smooth(0.0, 0.5, fbm(p, 0.14, 4, seed + 6)) * smooth(hem + 0.20 * h, hem + 0.04 * h, p[:, 2]))
        return c * (0.46 + 0.54 * open_air)[:, None]

    reach = 0.30 * h
    surface = figure.carve("Hide", tunic, (-0.19 * h, -reach, hem - 0.05 * h), (0.19 * h, reach, z["neck"] + 0.06 * h), 0.0088 * h, 4300, hide, lambda p: 0.0035 * h * fbm(p, 0.05 * h, 3, seed + 7),
                           soft=0.040, bias={"thigh_l": 0.030, "thigh_r": 0.030, "shin_l": 0.25, "shin_r": 0.25, "foot_l": 1, "foot_r": 1, "head": 1, "neck": 0.05, "forearm_l": 0.05, "forearm_r": 0.05, "hand_l": 1, "hand_r": 1})

    # Cord: two turns around the waist that follow the tunic.
    turns = np.linspace(0, 4 * np.pi, 73)
    level = z["waist"] - 0.012 * h + 0.010 * h * np.sin(turns * 0.5) + 0.004 * h * turns / (4 * np.pi)
    d = np.stack([np.cos(turns), np.sin(turns), 0 * turns], -1)
    low, high = np.zeros(len(turns)), np.full(len(turns), 0.3 * h)
    for _ in range(18):
        middle = (low + high) / 2
        inside = tunic(d * middle[:, None] + np.stack([0 * turns, 0 * turns, level], -1)) < 0
        low, high = np.where(inside, middle, low), np.where(inside, high, middle)
    path = d * (low + 0.003 * h)[:, None] + np.stack([0 * turns, 0 * turns, level], -1)
    points, faces, normals, _ = tube(path, 0.0055 * h, 5)
    figure.part("Hide", points, faces, np.tile(np.multiply(HIDE_DARK, 0.9), (len(points), 1)), normals, only=("pelvis", "spine"), soft=0.04)

    # The fur: skin side hidden, hair outside.
    fur_dark, fur_pale = np.asarray(spec.get("fur", (0.30, 0.21, 0.14))), np.asarray(spec.get("fur_tip", (0.56, 0.43, 0.30)))
    drop = spec.get("fur_drop", 0.0)

    def mantle(p):
        d = ellipsoid(p, (-0.006 * h, 0, z["shoulder"] - 0.045 * h), np.array((0.100 * wide, 0.158 * broad, 0.092 + 0.6 * drop)) * h)
        d = smin(d, ellipsoid(p, (-0.045 * h, 0, z["chest"] - 0.01 * h - drop * h), np.array((0.062 * wide, 0.100 * broad, 0.085 + drop)) * h), 0.05 * h)
        d = smax(d, -ellipsoid(p, (0.020 * h, 0, z["neck"] + 0.028 * h), (0.060 * h, 0.060 * h, 0.070 * h)), 0.018 * h)
        return smax(d, smin(p[..., 0] * 0.4 + p[..., 2] * 0 + (z["shoulder"] - 0.115 * h - p[..., 2]), z["shoulder"] - 0.15 * h - drop * h * 1.6 - p[..., 2] + np.maximum(p[..., 0], 0) * 0.9, 0.02 * h), 0.02 * h)

    only = ("chest", "spine", "upperarm_l", "upperarm_r", "neck")
    fur_surface = figure.carve("Hide", mantle, (-0.16 * h, -0.20 * h, z["shoulder"] - 0.27 * h - 1.7 * drop * h), (0.15 * h, 0.20 * h, z["neck"] + 0.05 * h), 0.0085 * h, 1100,
                               lambda p, n, o: np.tile(fur_dark * 0.8, (len(p), 1)) * (0.4 + 0.6 * o)[:, None], only=only, soft=0.035)
    both = lambda p: np.minimum(mantle(p), tunic(p))
    comb = lambda p, n: np.array([0, 0, -1.0]) + 0.5 * unit(p * np.array([1, 1, 0.0]))
    patch = lambda p: mix(fur_pale, np.asarray(spec.get("fur", (0.30, 0.21, 0.14))) * 1.2, smooth(-0.1, 0.35, fbm(p, 0.13 * h, 3, seed + 8))[:, None])
    coat(figure, "Fur", rng, fur_surface, spec.get("fur_count", 2400), None, comb, 0.048 * h, 0.0062 * h, fur_dark, patch, both, 0.40, 2, 0.35, only, 0.035)

    # Frayed edge of the tunic.
    n = 130
    angle = np.linspace(0, 2 * np.pi, n, endpoint=False) + rng.normal(0, 0.02, n)
    low_points = surface[0][surface[0][:, 2] < hem + 0.05 * h]
    roots = []
    for a in angle:
        ray = np.array([np.cos(a), np.sin(a)])
        score = low_points[:, :2] @ ray - 2.5 * np.abs(low_points[:, 0] * -ray[1] + low_points[:, 1] * ray[0]) - 0.8 * (low_points[:, 2] - hem)
        roots.append(low_points[np.argmax(score)])
    roots = np.array(roots)
    out = unit(roots * np.array([1, 1, 0.0]))
    points, faces, colors, normals, _, uvs = strips(roots, np.array([0, 0, -1.0]) + 0.25 * out, rng.uniform(0.025, 0.055, n) * h, 0.011 * h, np.multiply(HIDE_DARK, 1.0), np.multiply(HIDE, 0.75), 2, 0.1, side=np.cross(out, UP), lift=0.0)
    weights = np.repeat(rig.weights(roots, None, 0.040, {"thigh_l": 0.030, "thigh_r": 0.030, "shin_l": 0.25, "shin_r": 0.25, "foot_l": 1, "foot_r": 1}), 6, 0)
    figure.add(points, faces, colors, normals, "Fur", None, uvs, weights)
    return tunic, mantle


def limbs(figure, spec, skin):
    """What shows of arms and legs, and the wraps on the shins."""
    rig, h = figure.rig, spec["height"]
    thin = spec.get("thin", 1.0)

    def skin_color(p, n, open_air):
        c = np.tile(np.asarray(skin), (len(p), 1)) * (1 + 0.06 * fbm(p, 0.04, 3, 440))[:, None]
        c = paint(c, (0.27, 0.21, 0.16), spec.get("dirt", 0.25) * smooth(0.0, 0.5, fbm(p, 0.09, 4, 441)))
        knees = spec.get("muddy_knees", 0.0) * np.exp(-((p[:, 2] - rig.joint("shin_l")[2]) / (0.05 * h)) ** 2)
        return paint(c, (0.24, 0.19, 0.145), knees) * (0.45 + 0.55 * open_air)[:, None]

    for tag, side in (("_l", 1), ("_r", -1)):
        elbow, wrist = rig.joint("forearm" + tag), rig.joint("hand" + tag)
        shoulder = rig.joint("upperarm" + tag)
        start = shoulder + (elbow - shoulder) * 0.55

        def arm(p):
            d = capsule(p, start, elbow, 0.0245 * h * thin, 0.0205 * h * thin)
            d = smin(d, capsule(p, elbow, wrist, 0.0205 * h * thin, 0.0135 * h), 0.010 * h)
            return smin(d, ellipsoid(p, elbow + (wrist - elbow) * 0.27, np.array((0.020, 0.021, 0.042)) * h * thin), 0.014 * h)

        both = np.array([start, elbow, wrist])
        figure.carve("Skin", arm, both.min(0) - 0.035 * h, both.max(0) + 0.035 * h, 0.0062 * h, 420, skin_color, only=("upperarm" + tag, "forearm" + tag, "hand" + tag), soft=0.018)
        hand(figure, tag, side, h, skin, spec)
        hip, knee, ankle = rig.joint("thigh" + tag), rig.joint("shin" + tag), rig.joint("foot" + tag)
        top = hip + (knee - hip) * 0.45

        def leg(p):
            d = capsule(p, top, knee, 0.046 * h * thin, 0.031 * h * thin)
            d = smin(d, capsule(p, knee, ankle, 0.030 * h * thin, 0.0165 * h), 0.016 * h)
            return smin(d, ellipsoid(p, knee + (ankle - knee) * 0.30 + np.array([-0.012 * h, 0, 0]), np.array((0.030, 0.029, 0.062)) * h * thin), 0.016 * h)

        ends = np.array([top, ankle])
        figure.carve("Skin", leg, ends.min(0) - np.array([0.06, 0.06, 0.02]) * h, ends.max(0) + np.array([0.06, 0.06, 0.03]) * h, 0.0075 * h, 520, skin_color, only=("thigh" + tag, "shin" + tag, "foot" + tag), soft=0.020)
        foot(figure, tag, side, h, skin, spec)
        if spec.get("wraps", True):
            low, high = ankle[2] + 0.012 * h, knee[2] - 0.045 * h

            def wrap(p):
                bands = 0.0035 * h * np.abs(np.sin(p[..., 2] / h * 95 + 2.2 * np.arctan2(p[..., 1] - ankle[1], p[..., 0]) / np.pi))
                return smax(leg(p) - 0.0065 * h - bands, np.maximum(low - p[..., 2], p[..., 2] - high - 0.01 * h * noise(p, 0.05, 442)), 0.006 * h)

            figure.carve("Hide", wrap, (-0.07 * h, ankle[1] - 0.065 * h, low - 0.02 * h), (0.07 * h, ankle[1] + 0.065 * h, high + 0.03 * h), 0.0055 * h, 700,
                         lambda p, n, o: mix(HIDE, HIDE_DARK, (0.5 + 0.6 * np.sin(p[:, 2] / h * 190 + 4.4 * np.arctan2(p[:, 1] - ankle[1], p[:, 0]) / np.pi))[:, None].clip(0, 1)) * (0.4 + 0.6 * o)[:, None],
                         only=("thigh" + tag, "shin" + tag, "foot" + tag), soft=0.020)


def person(name, spec):
    rng = rng_for(name)
    h = spec["height"]
    rig = skeleton_of(spec)
    figure = Figure(rig)
    k = ADULT if not spec.get("child") else CHILD
    tall = spec["head"]  # chin to crown, in meters
    s = tall / 23.0
    center = np.array([0.012 * h, 0, h - tall * 0.5])
    skin, lips = spec["skin"], np.multiply(spec["skin"], (0.92, 0.60, 0.55))
    face = head_field(spec, center, s)
    neck_low, neck_high = np.array([-0.014 * h, 0, k["neck"] * h - 0.03 * h]), center + np.array([-2.2, 0, -5.5]) * s
    throat = (0.0315 if spec.get("woman") or spec.get("child") else 0.036) * h

    def head(p):
        d = smin(face(p), capsule(p, neck_low, neck_high, throat * 1.06, throat * 0.96), 0.016 * h)
        return smin(d, ellipsoid(p, (-0.005 * h, 0, k["neck"] * h - 0.045 * h), np.array((0.055, 0.085, 0.040)) * h), 0.025 * h)

    color = paint_face(spec, center, s, skin, lips)
    figure.carve("Skin", head, (-0.10 * h, -0.10 * h, k["neck"] * h - 0.06 * h), (0.10 * h, 0.10 * h, h + 0.01), 0.36 * s, 6500, color, only=("head", "neck", "chest"), soft=0.014)
    eyeballs(figure, center, s, spec)
    tunic, mantle = dress(figure, rng, spec)
    limbs(figure, spec, skin)

    # Hair: a cap so no scalp shows, then locks over it.
    hair, tip = np.asarray(spec["hair"]), np.asarray(spec.get("hair_tip", np.multiply(spec["hair"], 1.6)))
    child = spec.get("child", 0.0)

    def line(p):  # above zero where hair grows
        q = (p - center) / s
        front = q[..., 2] - (5.6 + 0.3 * child - 0.10 * q[..., 1] ** 2 * 0.35)
        back = -(q[..., 0] + 0.6 + 0.10 * np.maximum(q[..., 2] + 2.0, 0)) + 0.30 * np.maximum(q[..., 2] - 2.0, 0)
        ears = ellipsoid(np.stack([q[..., 0], np.abs(q[..., 1]), q[..., 2]], -1), (-0.6, 7.6, -1.0), (2.1, 2.2, 3.1))
        return np.minimum(np.maximum(np.maximum(front, back), -5) + 0.0, np.minimum(ears, q[..., 2] + 7.6 - 0.25 * q[..., 0]))

    skull = lambda p: face(p) - 0.45 * s
    cap = lambda p: smax(skull(p), -line(p) * s * 0.8, 0.5 * s)
    cap_surface = figure.carve("Hair", cap, center - np.array([11.5, 9.8, 9.5]) * s, center + np.array([10.5, 9.8, 12.8]) * s, 0.55 * s, 1500,
                               lambda p, n, o: np.tile(hair * 0.75, (len(p), 1)) * (0.8 + 0.35 * noise(p, (0.006, 0.006, 0.03), 451))[:, None], only=("head",))
    body = lambda p: np.minimum(np.minimum(face(p), capsule(p, neck_low, neck_high, throat * 1.06, throat * 0.96)), np.minimum(tunic(p), mantle(p) - 0.012 * h))
    shield = lambda p: ellipsoid((p - center) / s, (6.5, 0, -4.2 - 0.6 * child), (7.0, 6.3 + 0.3 * child, 8.2 - 0.6 * child)) * s
    over = lambda p: np.minimum(body(p), shield(p))
    count, style = spec.get("locks", 800), spec["style"]
    picked, corners = scatter_on(rng, cap_surface[0], cap_surface[1], count)
    at, out = at_places(cap_surface[0], cap_surface[1], picked, corners), unit(at_places(cap_surface[2], cap_surface[1], picked, corners))
    q = (at - center) / s
    half = np.where(q[:, 1] + rng.normal(0, 0.4, count) > 0, 1.0, -1.0)
    front = smooth(0.0, 5.5, q[:, 0])
    if style == "part":
        way = np.stack([-0.25 - 0.45 * front, half * (0.55 + 0.9 * front), np.full(count, -0.35)], -1)
    elif style == "tied":
        way = unit(np.array([-10.5, 0, 1.0]) - q)
    elif style == "back":
        way = np.stack([np.full(count, -1.0), 0.35 * half * front + 0.10 * q[:, 1] / 7, np.full(count, -0.15)], -1)
    else:  # a child's mop: out from the crown
        way = unit(q - np.array([-3.5, 0, 9.0])) * np.array([1, 1, 0.6])
    way = way + rng.normal(0, spec.get("wild", 0.12), at.shape)
    way = unit(way - out * np.sum(way * out, -1)[:, None]) + out * spec.get("fluff", 0.10)
    size = spec["hair_length"] * rng.uniform(0.70, 1.12, count)
    if style == "mop":
        size = np.where(front > 0.25, np.minimum(size, 0.052 + 0.02 * (1 - front)), size)
    if style == "tied":
        size = np.minimum(size, length(np.array([-9.5, 0, 1.0]) - q) * s)
    shade = rng.uniform(0.72, 1.28, (count, 1))
    made = locks(at, way, size, rng.uniform(0.0065, 0.0130, count) * tall / 0.22, hair * shade * 0.8, tip * shade, over, spec.get("hair_steps", 6), spec.get("fall", 0.9), 0.005, spec.get("wave", 0.05), rng,
                 0.15, 0.75, rng.uniform(0.3, spec.get("thick", 1.6), count) * 0.01, center[2] - 3.5 * s)
    low_end, side_end = ((-2.6, 5.4) if style == "mop" else (-11.0, 6.0))
    made = comb_out(made, count, lambda p: in_front((p - center) / s, low_end, 3.2, side_end, 4.6))
    hang = figure.rig.weights(made[0], ("head", "neck", "chest"), 0.05, {"head": -0.02})
    figure.add(made[0], made[1], made[2], made[3], "Hair", None, made[4], hang)
    if spec.get("bun"):
        knot = center + np.array([-10.2, 0, 1.0]) * s
        ball = lambda p: ellipsoid(p, knot, np.array((3.6, 3.9, 3.9)) * s)
        surface = figure.carve("Hair", ball, knot - 5 * s, knot + 5 * s, 0.5 * s, 260, lambda p, n, o: np.tile(hair * 0.7, (len(p), 1)), only=("head",))
        coat(figure, "Hair", rng, surface, 90, None, lambda p, n: np.cross(p - knot, (1.0, 0.25, 0.3)), 5.0 * s, 1.5 * s, hair, tip, ball, 0.05, 3, 0.0, ("head",))
        ring = np.linspace(0, 2 * np.pi, 17)
        band = knot + np.stack([0 * ring + 2.9, 3.0 * np.cos(ring), 3.0 * np.sin(ring)], -1) * s
        points, faces, normals, _ = tube(band, 0.55 * s, 5)
        figure.part("Hide", points, faces, np.tile([[0.66, 0.58, 0.34]], (len(points), 1)), normals, only=("head",))
    if spec.get("beard"):
        def chin(p):
            q = (p - center) / s
            side = np.abs(q[..., 1])
            zone = np.minimum(np.minimum(-4.9 + 1.5 * np.exp(-((side / 2.6) ** 2)) - q[..., 2] + 0.9 * np.maximum(side - 4.2, 0), q[..., 0] - 0.8), q[..., 2] + 12.5)
            lips_hole = np.sqrt((q[..., 1] / 2.5) ** 2 + ((q[..., 2] + 6.6) / 1.2) ** 2) - 1
            return np.minimum(zone, lips_hole * 1.5)

        jaw = lambda p: smax(face(p) - 0.35 * s, -chin(p) * s * 0.7, 0.4 * s)
        surface = figure.carve("Hair", jaw, center + np.array([-1, -8, -13]) * s, center + np.array([10.5, 8, -2]) * s, 0.5 * s, 700, lambda p, n, o: np.tile(hair * 0.8, (len(p), 1)), only=("head",))
        coat(figure, "Hair", rng, surface, 420, None, lambda p, n: np.array([0.25, 0, -1.0]) + 0.3 * (p - center) * np.array([0, 1, 0]) / s * 0.2, 0.055, 0.011, hair, tip, lambda p: np.minimum(body(p), jaw(p)), 0.55, 3, 0.45, ("head",))
    return figure


PEOPLE = {
    # Oru, who leads the band: old, thin, grey, a long fur. The stoop and the limp are in how she moves.
    "Oru": dict(height=1.55, head=0.215, broad=0.92, wide=0.95, old=1.0, woman=1.0, skin=(0.56, 0.385, 0.285), eyes=(0.27, 0.20, 0.13), hair=(0.50, 0.485, 0.46), hair_tip=(0.74, 0.73, 0.70),
                style="part", hair_length=0.44, locks=900, hair_steps=8, fall=1.5, thick=2.0, long=0.065, thin=0.86, fur=(0.36, 0.33, 0.30), fur_tip=(0.70, 0.66, 0.60), fur_drop=0.075, fur_count=3200, dirt=0.2),
    "Gatherer": dict(height=1.62, head=0.216, broad=0.94, wide=0.95, woman=1.0, skin=(0.60, 0.415, 0.30), eyes=(0.28, 0.17, 0.09), hair=(0.14, 0.09, 0.06), style="tied", hair_length=0.26, locks=700, fluff=0.03, fall=0.05,
                     thick=0.9, wave=0.02, wild=0.05, bun=True, hide=(0.55, 0.40, 0.27), fur=(0.40, 0.27, 0.16), fur_tip=(0.66, 0.50, 0.33), dirt=0.3),
    "Hunter": dict(height=1.72, head=0.232, broad=1.10, wide=1.02, skin=(0.55, 0.37, 0.265), eyes=(0.25, 0.16, 0.09), hair=(0.12, 0.085, 0.06), style="back", hair_length=0.27, locks=900, wild=0.16, fall=1.1, thick=2.4, wave=0.07, beard=True,
                   hide=(0.43, 0.30, 0.20), fur=(0.23, 0.17, 0.12), fur_tip=(0.47, 0.37, 0.27), dirt=0.35),
    # The children of the band, in smocks to the shin.
    "Hollo": dict(height=1.18, head=0.200, broad=0.90, wide=0.96, child=1.0, skin=(0.60, 0.42, 0.305), eyes=(0.26, 0.16, 0.08), hair=(0.17, 0.11, 0.07), style="mop", hair_length=0.105, locks=900, fluff=0.30, wild=0.35, fall=0.7, thick=3.0, wave=0.10,
                  long=0.10, sleeve=0.95, wraps=False, hide=(0.52, 0.385, 0.27), fur=(0.34, 0.24, 0.16), fur_tip=(0.60, 0.46, 0.32), fur_count=2000, dirt=0.55, muddy_knees=0.9),
    "Child": dict(height=1.26, head=0.202, broad=0.90, wide=0.95, child=1.0, skin=(0.62, 0.44, 0.32), eyes=(0.30, 0.19, 0.10), hair=(0.27, 0.17, 0.10), style="mop", hair_length=0.19, locks=900, fluff=0.15, wild=0.20, fall=1.1, thick=2.4, wave=0.07,
                  long=0.10, sleeve=0.95, wraps=False, hide=(0.60, 0.45, 0.31), fur=(0.44, 0.34, 0.25), fur_tip=(0.74, 0.62, 0.47), fur_count=2000, dirt=0.4),
}


@creature(*PEOPLE)
def people(name):
    return person(name, PEOPLE[name])


# ---------------------------------------------------------------------------------------------------
# Hyena
# ---------------------------------------------------------------------------------------------------
@creature("Hyena")
def hyena(name):
    rng = rng_for(name)
    rig = Rig()
    V = lambda x, y, z: np.array([x, y, z])
    rig.bone("root", None, V(0, 0, 0), V(0, 0, 0.1), 0.01)
    rig.bone("pelvis", "root", V(-0.40, 0, 0.60), V(-0.18, 0, 0.64), 0.13)
    rig.bone("spine", "pelvis", V(-0.18, 0, 0.64), V(0.10, 0, 0.70), 0.14)
    rig.bone("chest", "spine", V(0.10, 0, 0.70), V(0.36, 0, 0.78), 0.16)
    rig.bone("neck", "chest", V(0.36, 0, 0.78), V(0.60, 0, 0.92), 0.10)
    rig.bone("head", "neck", V(0.60, 0, 0.92), V(0.90, 0, 0.86), 0.07)
    rig.bone("jaw", "head", V(0.66, 0, 0.84), V(0.86, 0, 0.79), 0.030)
    rig.bone("tail1", "pelvis", V(-0.52, 0, 0.60), V(-0.62, 0, 0.47), 0.03)
    rig.bone("tail2", "tail1", V(-0.62, 0, 0.47), V(-0.65, 0, 0.28), 0.03)
    for side, tag in ((1, "_l"), (-1, "_r")):
        rig.bone("upperarm" + tag, "chest", V(0.30, side * 0.105, 0.64), V(0.24, side * 0.115, 0.43), 0.055)
        rig.bone("forearm" + tag, "upperarm" + tag, V(0.24, side * 0.115, 0.43), V(0.285, side * 0.105, 0.13), 0.032)
        rig.bone("hand" + tag, "forearm" + tag, V(0.285, side * 0.105, 0.13), V(0.345, side * 0.105, 0.03), 0.030)
        rig.bone("thigh" + tag, "pelvis", V(-0.40, side * 0.085, 0.53), V(-0.29, side * 0.110, 0.34), 0.070)
        rig.bone("shin" + tag, "thigh" + tag, V(-0.29, side * 0.110, 0.34), V(-0.455, side * 0.100, 0.17), 0.034)
        rig.bone("foot" + tag, "shin" + tag, V(-0.455, side * 0.100, 0.17), V(-0.395, side * 0.100, 0.03), 0.030)
    figure = Figure(rig)

    def legs(p):
        m = np.stack([p[..., 0], np.abs(p[..., 1]), p[..., 2]], -1)
        d = capsule(m, V(0.30, 0.105, 0.66), V(0.24, 0.115, 0.43), 0.080, 0.046)
        d = smin(d, capsule(m, V(0.24, 0.115, 0.43), V(0.285, 0.105, 0.13), 0.044, 0.027), 0.03)
        d = smin(d, capsule(m, V(0.285, 0.105, 0.13), V(0.315, 0.105, 0.05), 0.029, 0.030), 0.02)
        d = smin(d, capsule(m, V(-0.40, 0.085, 0.55), V(-0.29, 0.110, 0.34), 0.110, 0.055), 0.05)
        d = smin(d, capsule(m, V(-0.29, 0.110, 0.34), V(-0.455, 0.100, 0.17), 0.050, 0.025), 0.03)
        d = smin(d, capsule(m, V(-0.455, 0.100, 0.17), V(-0.420, 0.100, 0.05), 0.026, 0.028), 0.02)
        for x, y in ((0.335, 0.105), (-0.395, 0.100)):
            d = smin(d, ellipsoid(m, V(x, y, 0.032), (0.062, 0.042, 0.034)), 0.02)
            for toe in range(4):
                d = smin(d, ellipsoid(m, V(x + 0.046 - 0.008 * abs(toe - 1.5), y + (toe - 1.5) * 0.021, 0.023), (0.022, 0.013, 0.020)), 0.006)
        return d

    def trunk(p):
        d = ellipsoid(p, V(0.24, 0, 0.66), (0.24, 0.155, 0.205))
        d = smin(d, ellipsoid(p, V(-0.03, 0, 0.60), (0.30, 0.145, 0.165)), 0.10)
        d = smin(d, ellipsoid(p, V(-0.38, 0, 0.565), (0.185, 0.125, 0.155)), 0.10)
        d = smin(d, capsule(p, V(0.34, 0, 0.74), V(0.60, 0, 0.90), 0.135, 0.092), 0.10)
        return d

    def face(p):
        m = np.stack([p[..., 0], np.abs(p[..., 1]), p[..., 2]], -1)
        d = ellipsoid(p, V(0.655, 0, 0.915), (0.115, 0.092, 0.088))
        d = smin(d, capsule(p, V(0.72, 0, 0.895), V(0.885, 0, 0.860), 0.064, 0.041), 0.05)
        d = smin(d, ellipsoid(m, V(0.69, 0.055, 0.875), (0.065, 0.040, 0.050)), 0.03)  # jaw muscles
        d = smin(d, capsule(p, V(0.68, 0, 0.835), V(0.868, 0, 0.812), 0.034, 0.024), 0.022)
        d = smin(d, ellipsoid(p, V(0.915, 0, 0.880), (0.022, 0.027, 0.020)), 0.012)  # nose
        d = smax(d, 0.0045 - np.sqrt((p[..., 2] - 0.838 + 0.10 * (p[..., 0] - 0.80) ** 2) ** 2 + np.maximum(0.745 - p[..., 0], 0) ** 2), 0.006)  # mouth
        d = smax(d, -ellipsoid(m, V(0.772, 0.076, 0.922), (0.020, 0.020, 0.014)), 0.014)
        lids = length(m - V(0.760, 0.0590, 0.921)) - 0.0158
        d = smin(d, smax(lids, 0.0062 - np.abs(m[..., 2] - 0.921 - 0.25 * (0.76 - p[..., 0])), 0.003), 0.008)
        ear = ellipsoid(m, V(0.590, 0.093, 1.005), (0.022, 0.044, 0.058))
        ear = smax(ear, -ellipsoid(m, V(0.612, 0.097, 1.010), (0.022, 0.031, 0.043)), 0.008)
        return smin(d, ear, 0.025)

    def body(p):
        d = smin(smin(trunk(p), legs(p), 0.05), face(p), 0.05)
        return smin(d, capsule(p, V(-0.50, 0, 0.62), V(-0.625, 0, 0.45), 0.042, 0.020), 0.04)

    sand, grey, dark, black = np.array((0.58, 0.465, 0.325)), np.array((0.46, 0.39, 0.31)), np.array((0.215, 0.160, 0.120)), np.array((0.085, 0.070, 0.060))

    def pelt(p):
        """Color of the coat anywhere: pale and spotted on the sides, dark along the back, black on the muzzle and feet."""
        c = mix(sand, grey, (0.5 + 0.6 * fbm(p, 0.25, 3, 500))[:, None].clip(0, 1))
        spots = smooth(0.16, 0.30, noise(p * np.array([1, 1.0, 1]), 0.062, 501) + 0.25 * noise(p, 0.17, 502))
        sides = smooth(0.34, 0.46, p[:, 2]) * smooth(0.62, 0.42, p[:, 0]) + 0.6 * smooth(0.36, 0.22, p[:, 2]) * smooth(0.10, 0.20, p[:, 2])
        c = paint(c, dark, 0.85 * spots * sides)
        back = smooth(0.10, 0.0, np.abs(p[:, 1])) * smooth(0.58, 0.74, p[:, 2] - 0.20 * p[:, 0])
        c = paint(c, dark, 0.55 * back)
        c = paint(c, black, 0.92 * smooth(0.755, 0.845, p[:, 0]))
        c = paint(c, dark, 0.8 * smooth(0.17, 0.05, p[:, 2]))
        return paint(c, dark, 0.7 * smooth(0.985, 1.035, p[:, 2]) * smooth(0.06, 0.10, np.abs(p[:, 1])))

    surface = figure.carve("Skin", body, V(-0.72, -0.24, -0.005), V(0.97, 0.24, 1.09), 0.0095, 10500, lambda p, n, o: pelt(p) * (0.40 + 0.60 * o)[:, None], soft=0.028)
    for side in (1, -1):  # eyes: dark, with the shine of a night animal painted in the alpha
        rows, turns = 7, 10
        a, b = np.meshgrid(np.linspace(0, np.pi, rows), np.arange(turns) * 2 * np.pi / turns, indexing="ij")
        ball = np.stack([np.cos(a), np.sin(a) * np.cos(b), np.sin(a) * np.sin(b)], -1).reshape(-1, 3)
        i, j = np.meshgrid(np.arange(rows - 1), np.arange(turns), indexing="ij")
        p0, p1 = (i * turns + j).ravel(), (i * turns + (j + 1) % turns).ravel()
        faces = np.concatenate([np.stack([p0, p0 + turns, p1 + turns], -1), np.stack([p0, p1 + turns, p1], -1)])
        ahead = unit(V(0.72, side * 0.62, 0.12))
        glow = smooth(0.1, 0.8, ball @ ahead)
        figure.part("Eye", V(0.760, side * 0.0590, 0.921) + ball * 0.0138, faces, mix(black * 0.4, (0.16, 0.10, 0.04), glow[:, None]), ball, glow, np.zeros((len(ball), 2)), only=("head",))

    def comb(p, n):
        along = np.tile(np.array([[-1.0, 0, -0.30]]), (len(p), 1))
        low = smooth(0.50, 0.36, p[:, 2])[:, None]
        along = along * (1 - low) + np.array([[-0.15, 0, -1.0]]) * low
        return along + np.array([0, 0, -0.9]) * smooth(0.0, 0.12, np.abs(p[:, 1]))[:, None] * (1 - low)

    short = lambda p, n: smooth(0.10, 0.20, p[:, 2]) * smooth(0.690, 0.655, p[:, 0]) * (1 - smooth(0.97, 1.0, p[:, 2]))
    tips = lambda p: pelt(p) * 1.12
    roots = lambda p: pelt(p) * 0.72
    coat(figure, "Fur", rng, surface, 4200, short, comb, lambda p: 0.030 + 0.035 * smooth(0.35, 0.60, p[:, 2]), 0.011, roots, tips, body, 0.22, 2, 0.15)
    # The mane stands up along the neck and the back.
    n = 520
    t = rng.uniform(0, 1, n) ** 1.2
    line = np.stack([np.interp(t, [0, 0.3, 0.6, 1], [0.60, 0.36, 0.08, -0.42]), rng.normal(0, 0.020, n), np.full(n, 1.2)], -1)
    low, high = np.full(n, 0.55), np.full(n, 1.15)
    for _ in range(16):
        middle = (low + high) / 2
        inside = body(np.stack([line[:, 0], line[:, 1], middle], -1)) < 0
        low, high = np.where(inside, middle, low), np.where(inside, high, middle)
    line[:, 2] = low - 0.004
    shade = rng.uniform(0.75, 1.25, (n, 1))
    made = locks(line, np.array([-0.75, 0, 0.85]) + rng.normal(0, 0.18, (n, 3)), np.interp(t, [0, 0.35, 1], [0.08, 0.125, 0.06]) * rng.uniform(0.8, 1.2, n), 0.013, dark * shade, mix(dark, sand, 0.35) * shade, body, 3, 0.35)
    figure.add(made[0], made[1], made[2], made[3], "Fur", None, made[4], np.repeat(rig.weights(line, None, 0.03), 8, 0))
    n = 150  # tail
    t = rng.uniform(0, 1, n)
    spine = np.stack([np.interp(t, [0, 0.5, 1], [-0.53, -0.62, -0.645]), rng.normal(0, 0.012, n), np.interp(t, [0, 0.5, 1], [0.59, 0.46, 0.33])], -1)
    shade = rng.uniform(0.7, 1.3, (n, 1))
    out = np.stack([rng.normal(-0.35, 0.4, n), rng.normal(0, 0.45, n), np.full(n, -1.0)], -1)
    far_away = lambda p: length(p - V(5, 0, 0)) - 1.0
    made = locks(spine, out, rng.uniform(0.07, 0.15, n), 0.014, dark * shade, black * 1.5 * shade, far_away, 2, 0.5)
    figure.add(made[0], made[1], made[2], made[3], "Fur", None, made[4], np.repeat(rig.weights(spine, ("tail1", "tail2", "pelvis"), 0.03), 6, 0))
    return figure


# ---------------------------------------------------------------------------------------------------
# Output
# ---------------------------------------------------------------------------------------------------
def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("--out", required=True)
    parser.add_argument("--only", nargs="*", default=[])
    parser.add_argument("--pictures")
    options = parser.parse_args(sys.argv[sys.argv.index("--") + 1:])
    os.makedirs(options.out, exist_ok=True)
    for name, (make, _) in CREATURES.items():
        if options.only and name not in options.only:
            continue
        clear_scene()
        figure = make(name)
        if options.pictures:
            os.makedirs(options.pictures, exist_ok=True)
            thing = figure.to_object(name)
            size = np.array(thing.bound_box).max(0)
            head = figure.rig.joint("head")
            people_shot = name in PEOPLE
            middle = np.array([0, 0, size[2] * 0.5])
            far = size[2] * (2.35 if people_shot else 2.0)
            for view, place in (("front", (1.0, -0.42, 0.10)), ("back", (-0.9, 0.55, 0.22))):
                picture(os.path.join(options.pictures, "%s_%s.png" % (name, view)), middle + np.array(place) * far, middle, (420, 560) if people_shot else (560, 420), 60.0, (35, -55))
            picture(os.path.join(options.pictures, name + "_face.png"), head + np.array([0.75, -0.38, 0.10]) * (1.0 if people_shot else 1.35), head + np.array([0.0 if people_shot else 0.12, 0, 0.07 if people_shot else 0.0]), (560, 560), 75.0, (35, -55))
            clear_scene()
        thing, skeleton = figure.rigged(name)
        print("CREATURE %-10s %6d triangles  %d bones  %s" % (name, figure.triangle_count(), len(figure.rig.names), ",".join(figure.names)), flush=True)
        export_fbx(os.path.join(options.out, name + ".fbx"), [skeleton, thing], rigged=True)


if __name__ == "__main__":
    main()
