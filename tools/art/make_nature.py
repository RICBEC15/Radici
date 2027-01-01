"""Makes the plants, stones and things of the Era 1 opening. Everything is built here from nothing.

    blender --background --factory-startup --python tools/art/make_nature.py -- --out DIR [--only Rock Bush] [--pictures DIR]

One FBX per model, in centimeters, origin on the ground. North is +X, as in the game.
"""

import argparse
import os
import sys

import numpy as np

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from shapes import (UP, Build, at_places, box, capsule, clear_scene, crooked, ellipsoid, export_fbx, fbm, leaves, length, mix, noise, paint,  # noqa: E402
                    picture, rng_for, scale_mesh, scatter_on, smax, smin, smooth, strips, tube, turned, unit)

MODELS = {}

STONE, STONE_DARK, STONE_WARM = (0.50, 0.485, 0.46), (0.27, 0.26, 0.25), (0.56, 0.51, 0.44)
MOSS = (0.31, 0.35, 0.16)
SOIL, MUD, MUD_WET = (0.37, 0.29, 0.21), (0.31, 0.26, 0.20), (0.19, 0.155, 0.12)
BARK, BARK_DARK, WOOD = (0.41, 0.34, 0.27), (0.24, 0.19, 0.15), (0.70, 0.56, 0.38)
STRAW, STRAW_PALE, STRAW_DARK = (0.76, 0.64, 0.37), (0.86, 0.78, 0.55), (0.48, 0.38, 0.20)
GREEN, GREEN_DRY, RUST = (0.33, 0.39, 0.17), (0.50, 0.50, 0.25), (0.55, 0.28, 0.13)
REED, REED_LEAF, PLUME = (0.66, 0.60, 0.36), (0.47, 0.49, 0.24), (0.52, 0.39, 0.30)
HIDE, HIDE_DARK, BONE = (0.52, 0.37, 0.25), (0.31, 0.21, 0.14), (0.85, 0.80, 0.69)


def model(*names):
    def register(make):
        for index, name in enumerate(names):
            MODELS[name] = (make, index)
        return make

    return register


def vary(rng, color, n, light=0.10, hue=0.03):
    """One slightly different color for each of n things."""
    return np.clip(np.asarray(color) * rng.uniform(1 - light, 1 + light, (n, 1)) + rng.normal(0, hue, (n, 3)), 0.02, 1.0)


def turn_to(angle, lean):
    """Directions that lean away from upright by `lean` radians towards `angle`."""
    return np.stack([np.sin(lean) * np.cos(angle), np.sin(lean) * np.sin(angle), np.cos(lean)], -1)


# ---------------------------------------------------------------------------------------------------
# Stone
# ---------------------------------------------------------------------------------------------------
def cut_stone(rng, radii, cuts, soft=0.05, deep=(0.62, 0.95)):
    """An ellipsoid with flat faces broken off it."""
    radii = np.asarray(radii, dtype=float)
    faces = unit(rng.normal(0, 1, (cuts, 3)) * np.array([1, 1, 0.8]))
    reach = length(faces * radii) * rng.uniform(*deep, cuts)
    size = float(radii.mean())

    def field(p):
        d = ellipsoid(p, (0, 0, 0), radii)
        for face, far in zip(faces, reach):
            d = smax(d, p @ face - far, soft * size)
        return d

    return field


def weather(size, seed, rough=0.045):
    def detail(p):
        cracks = 1.0 - np.abs(noise(p, 0.55 * size, seed + 9))
        return size * (rough * fbm(p, 0.8 * size, 4, seed) - 0.55 * rough * smooth(0.93, 1.0, cracks))

    return detail


def stone_paint(seed, moss=0.0, warm=0.3, floor=0.0):
    def color(p, n, open_air):
        c = mix(STONE, STONE_WARM, (0.5 + 0.5 * fbm(p, 0.9, 3, seed))[:, None] * warm * 2)
        c = c * (1.0 + 0.16 * fbm(p, 0.16, 3, seed + 1))[:, None]
        c = paint(c, STONE_DARK, 0.45 * smooth(0.15, 0.6, fbm(p, (0.25, 0.25, 1.1), 3, seed + 2)))  # where rain runs down
        sky = smooth(0.1, 0.8, n[:, 2])
        if moss:
            c = paint(c, MOSS, moss * smooth(0.0, 0.5, fbm(p, 0.4, 3, seed + 5) + sky - 0.3) * smooth(1.6, 0.0, p[:, 2] - floor))
        c = paint(c, np.multiply(SOIL, 0.8), 0.75 * smooth(0.26, 0.0, p[:, 2] - floor + 0.1 * fbm(p, 0.3, 2, seed + 6)))
        return c * (0.34 + 0.66 * open_air)[:, None]

    return color


def lichen(seed, amount, north=False):
    """How much lichen grows here (the alpha of stone). The material turns it into sharp-edged spots."""
    def alpha(p, n):
        where = smooth(-0.35, 0.9, n[:, 0]) if north else 0.30 + 0.70 * smooth(0.0, 0.8, n[:, 2])
        return np.clip(amount * where * (0.65 + 0.9 * fbm(p, 0.7, 3, seed)) * smooth(0.1, 0.5, p[:, 2]), 0, 1)

    return alpha


@model("Rock1", "Rock2", "Rock3", "Rock4")
def rock(rng, index):
    radii = ((1.10, 0.85, 0.95), (0.95, 0.95, 0.72), (1.25, 0.72, 0.80), (0.80, 0.70, 1.05))[index]
    b, seed = Build(), 40 + index * 17
    base = cut_stone(rng, np.asarray(radii) * 1.12, 17, 0.018, (0.60, 0.86))
    lift = np.array([0, 0, radii[2] * 0.58])
    b.solid(lambda p: smax(base(p - lift), -0.22 - p[..., 2], 0.05), (-1.5, -1.5, -0.3), (1.5, 1.5, 2.2), 0.040, 2800,
            stone_paint(seed, 0.5), "Stone", weather(1.0, seed, 0.05), alpha=lichen(seed + 3, 0.75))
    return b


@model("Pebbles")
def pebbles(rng, index):
    b = Build()
    for k in range(16):
        size = rng.uniform(0.02, 0.075) * (1.6 if k < 3 else 1.0)
        base = cut_stone(rng, np.array([1.2, 1.0, 0.7]) * size, 6, 0.3)
        one = Build()
        shade = rng.uniform(0.75, 1.25)
        one.solid(base, -np.full(3, size * 1.4), np.full(3, size * 1.4), size / 6, 60, lambda p, n, o: np.tile(np.multiply(STONE, shade), (len(p), 1)) * (0.5 + 0.5 * o)[:, None], "Stone")
        angle, far = rng.uniform(0, 6.28), 0.75 * rng.uniform() ** 0.5
        b.merge(one, (far * np.cos(angle), far * np.sin(angle), size * 0.25), rng.uniform(0, 360))
    return b


@model("LoneStone")
def lone_stone(rng, index):
    """One stone, taller than you, with lichen on its north side."""
    b = Build()
    faces = unit(np.array([[0.5, 0.25, 1.0], [-0.9, 0.2, 0.55], [0.2, -0.95, 0.42], [0.95, 0.7, 0.05], [-0.7, -0.8, 0.0], [0.8, -0.75, 0.1]]))
    reach = np.array([3.02, 1.95, 1.62, 0.62, 0.55, 0.66])

    def field(p):
        q = turned(p, (0, 0, 0), 12, 4, -5)
        narrow = 1.0 + 0.62 * (np.clip(q[..., 2], 0, 3.4) / 3.4) ** 1.7
        shaped = np.stack([q[..., 0] * narrow, q[..., 1] * narrow, q[..., 2]], -1)
        d = box(shaped, (0, 0, 1.25), (0.60, 0.46, 1.95), 0.16)
        for face, far in zip(faces, reach):
            d = smax(d, q @ face - far, 0.09)
        return d

    def detail(p):
        grooves = np.abs(noise(p + 0.16 * fbm(p, 0.8, 2, 64)[..., None], (0.42, 0.42, 3.4), 61))
        return 0.16 * fbm(p, (0.8, 0.8, 1.6), 5, 60) - 0.075 * smooth(0.16, 0.0, grooves)

    b.solid(field, (-1.05, -1.0, -0.4), (1.05, 1.0, 3.4), 0.034, 7000, stone_paint(63, 0.8, 0.35), "Stone", detail, alpha=lichen(66, 1.1, north=True))
    for k in range(5):
        angle, far = rng.uniform(0, 6.28), rng.uniform(0.75, 1.15)
        size = rng.uniform(0.10, 0.26)
        one = Build()
        one.solid(cut_stone(rng, np.array([1.2, 1.0, 0.75]) * size, 8, 0.15), -np.full(3, size * 1.5), np.full(3, size * 1.5), size / 9, 220, stone_paint(70 + k, floor=-size), "Stone")
        b.merge(one, (far * np.cos(angle), far * np.sin(angle), size * 0.3), rng.uniform(0, 360))
    return b


@model("FlatStone")
def flat_stone(rng, index):
    """Worn smooth by sitting, with shells and husks all around it."""
    b = Build()
    bump = cut_stone(rng, (1.62, 1.22, 0.62), 9, 0.06, (0.80, 0.98))

    def field(p):
        d = smax(bump(p - np.array([0, 0, 0.12])), p[..., 2] - 0.47 - 0.05 * p[..., 0], 0.10)
        worn = ellipsoid(p, (0.15, 0.1, 0.80), (0.95, 0.75, 0.36))
        return smax(smax(d, -worn, 0.12), -0.2 - p[..., 2], 0.05)

    def color(p, n, open_air):
        c = stone_paint(81, 0.5)(p, n, open_air)
        worn = smooth(0.8, 1.0, n[:, 2]) * smooth(1.35, 0.3, length(p[:, :2] * np.array([0.8, 1.05])))
        return paint(c, (0.60, 0.57, 0.52), 0.7 * worn)

    b.solid(field, (-1.9, -1.5, -0.3), (1.9, 1.5, 0.9), 0.036, 4200, color, "Stone", weather(0.9, 80, 0.03), alpha=lichen(82, 0.45))
    for _ in range(26):
        angle, far = rng.uniform(0, 6.28), rng.uniform(1.05, 1.55)
        place = (far * 1.25 * np.cos(angle), far * np.sin(angle), 0.005)
        b.merge(shell(rng, rng.uniform(0.045, 0.075), True), place, rng.uniform(0, 360))
    n = 70
    angle, far = rng.uniform(0, 6.28, n), rng.uniform(1.0, 1.7, n)
    roots = np.stack([far * 1.25 * np.cos(angle), far * np.sin(angle), np.full(n, 0.015)], -1)
    spin = rng.uniform(0, 6.28, n)
    b.blades("Leaf", roots, np.stack([np.cos(spin), np.sin(spin), np.full(n, 0.12)], -1), rng.uniform(0.04, 0.12, n), 0.012, vary(rng, STRAW_DARK, n), vary(rng, STRAW, n), 1, 0.2, alpha=np.zeros(n))
    return b


@model("Ledge")
def ledge(rng, index):
    """Dust under a roof of rock: closed on the south side, open to the north (+X)."""
    b = Build()

    def field(p):
        q = p + np.stack([0 * p[..., 0], 0 * p[..., 0], 0.10 * np.sin(p[..., 1] * 0.9 + 0.5)], -1)
        back = ellipsoid(q, (-4.6, 0.2, 0.6), (2.9, 4.6, 3.1))
        roof = box(turned(q, (-2.1, 0, 2.75), 0, 7, 2), (-2.1, 0.1, 2.75), (2.7, 3.7, 0.52), 0.30)
        north, south = ellipsoid(q, (-1.5, 3.9, 0.7), (1.7, 1.0, 2.3)), ellipsoid(q, (-1.9, -3.8, 0.6), (1.9, 1.1, 2.1))
        d = smin(smin(back, roof, 0.5), smin(north, south, 0.3), 0.45)
        room = ellipsoid(q, (-0.9, 0.0, 0.35), (2.75, 3.05, 1.85))
        d = smax(d, -room, 0.30)
        for face, far in (((0.0, 0.35, 1.0), 3.95), ((-0.45, -0.25, 1.0), 4.55), ((0.75, 0.5, 0.35), 3.2), ((0.6, -0.8, 0.25), 3.9), ((-0.9, 0.35, 0.3), 6.2), ((-0.75, -0.65, 0.2), 5.9)):
            d = smax(d, q @ unit(face) - far, 0.22)
        return smax(d, -0.35 - p[..., 2], 0.05)

    def detail(p):
        layers = np.abs(noise(p + 0.25 * fbm(p, 1.6, 2, 92)[..., None], (4.5, 4.5, 0.42), 91))
        return 0.20 * fbm(p, 1.7, 5, 90) - 0.15 * smooth(0.20, 0.0, layers)

    def color(p, n, open_air):
        c = stone_paint(93, 0.9)(p, n, open_air)
        inside = smooth(0.3, -0.5, n[:, 2]) * smooth(3.4, 1.5, length(p * np.array([1, 1, 0.5])))
        return paint(c, (0.33, 0.27, 0.21), 0.45 * inside)

    b.solid(field, (-7.8, -5.3, -0.45), (1.9, 5.3, 4.3), 0.10, 12000, color, "Stone", detail, tile=2.0, alpha=lichen(94, 0.8))
    for k in range(9):  # broken pieces along the walls
        angle = rng.uniform(1.7, 4.6)
        far = rng.uniform(1.9, 2.5)
        size = rng.uniform(0.07, 0.22)
        one = Build()
        one.solid(cut_stone(rng, np.array([1.2, 1.0, 0.7]) * size, 8, 0.1), -np.full(3, size * 1.5), np.full(3, size * 1.5), size / 9, 160, stone_paint(100 + k, floor=-size), "Stone")
        b.merge(one, (far * np.cos(angle), far * np.sin(angle), size * 0.35), rng.uniform(0, 360))
    return b


# ---------------------------------------------------------------------------------------------------
# Ground cover: seen by the thousand, so very few triangles each
# ---------------------------------------------------------------------------------------------------
def tuft(rng, count, spread, tall, width, low, high, segments=2, droop=(0.5, 1.3), lean=(0.05, 0.5)):
    angle = rng.uniform(0, 6.28, count)
    far = spread * rng.uniform(0, 1, count) ** 0.6
    roots = np.stack([far * np.cos(angle), far * np.sin(angle), np.full(count, -0.02)], -1)
    out = angle + rng.normal(0, 0.7, count)
    return strips(roots, turn_to(out, rng.uniform(*lean, count)), rng.uniform(*tall, count), width * rng.uniform(0.7, 1.2, count), low, high, segments,
                  rng.uniform(*droop, count), lift=0.75)


@model("GrassNear1", "GrassNear2", "GrassNear3")
def grass_near(rng, index):
    b = Build()
    n = (40, 34, 44)[index]
    tall = ((0.14, 0.38), (0.18, 0.50), (0.08, 0.24))[index]
    dry = rng.uniform(0, 1, (n, 1)) ** (0.8 if index == 1 else 1.3)
    high = mix(vary(rng, GREEN_DRY, n), vary(rng, STRAW, n), dry)
    b.blades("Leaf", made=tuft(rng, n, 0.36, tall, 0.013, high * np.array([0.42, 0.42, 0.38]), high, 2))
    if index == 1:  # seed heads
        m = 5
        angle = rng.uniform(0, 6.28, m)
        d = turn_to(angle, rng.uniform(0.05, 0.25, m))
        roots = np.stack([0.2 * np.cos(angle), 0.2 * np.sin(angle), np.zeros(m)], -1)
        tall = rng.uniform(0.45, 0.62, m)
        b.blades("Leaf", roots, d, tall, 0.005, np.tile(STRAW_DARK, (m, 1)), np.tile(STRAW, (m, 1)), 2, 0.25, lift=0.75)
        b.blades("Leaf", roots + d * tall[:, None] * 0.82, d, 0.13, 0.016, np.tile(STRAW, (m, 1)), np.tile(STRAW_PALE, (m, 1)), 2, 0.9, lift=0.75, alpha=np.ones(m))
    return b


@model("GrassFar1", "GrassFar2")
def grass_far(rng, index):
    b = Build()
    n = 20
    dry = rng.uniform(0, 1, (n, 1))
    high = mix(vary(rng, GREEN_DRY, n), vary(rng, STRAW, n), dry)
    b.blades("Leaf", made=tuft(rng, n, 1.0, (0.20, 0.46), 0.060, high * 0.45, high, 1, (0.2, 0.6), (0.1, 0.6)))
    return b


@model("DryGrass")
def dry_grass(rng, index):
    """A tall golden tussock, worth pulling."""
    b = Build()
    n = 190
    high = vary(rng, STRAW_PALE, n, 0.14)
    b.blades("Leaf", made=tuft(rng, n, 0.20, (0.45, 0.98), 0.011, np.array(high) * np.array([0.60, 0.50, 0.38]), high, 4, (0.4, 1.5), (0.02, 0.42)))
    return b


@model("PulledGrass")
def pulled_grass(rng, index):
    """What is left after pulling it."""
    b = Build()
    n = 45
    high = vary(rng, STRAW_DARK, n, 0.14)
    b.blades("Leaf", made=tuft(rng, n, 0.17, (0.04, 0.13), 0.011, high * 0.5, high, 1, (0.0, 0.3), (0.02, 0.5)))
    return b


@model("Heather")
def heather(rng, index):
    b = Build()
    for _ in range(26):
        angle = rng.uniform(0, 6.28)
        path = crooked(rng, (0.05 * np.cos(angle), 0.05 * np.sin(angle), 0), turn_to(angle, rng.uniform(0.2, 1.1)), rng.uniform(0.2, 0.38), 4, 0.18, 0.12)
        b.stem("Wood", path, np.linspace(0.006, 0.002, 5), BARK_DARK, BARK, 3)
        m = 11
        t = rng.uniform(0.35, 1.0, m)
        centers = np.stack([np.interp(t, np.linspace(0, 1, 5), path[:, i]) for i in range(3)], -1)
        b.blades("Leaf", made=leaves(rng, centers, np.tile(unit(path[-1] - path[0]), (m, 1)), rng.uniform(0.03, 0.055, m), vary(rng, RUST if rng.uniform() < 0.4 else GREEN, m)))
    return b


# ---------------------------------------------------------------------------------------------------
# Reeds
# ---------------------------------------------------------------------------------------------------
def reed(b, rng, root, tall, lean, angle, broken=None, leaf_count=4):
    d = turn_to(np.array([angle]), np.array([lean]))[0]
    path = [np.asarray(root, dtype=float)]
    steps = 4
    for k in range(steps):
        d = unit(d + np.array([np.cos(angle), np.sin(angle), 0]) * 0.05)
        path.append(path[-1] + d * tall / steps)
    path = np.array(path)
    if broken:  # snapped: the top hangs from the break
        at = np.array(path[0]) + (path[-1] - path[0]) * broken
        down = unit(np.array([np.cos(angle), np.sin(angle), rng.uniform(-0.75, -0.1)]))
        path = np.array([path[0], at, at + down * tall * (1 - broken) * 0.5, at + down * tall * (1 - broken) * 0.95 - UP * 0.05])
    shade = vary(rng, REED, 1)[0]
    b.stem("Reed", path, np.linspace(0.0095, 0.0045, len(path)), shade * 0.55, shade, 3, alpha=0.8)
    t = np.linspace(0.25, 0.8, leaf_count) + rng.uniform(-0.06, 0.06, leaf_count)
    spots = np.stack([np.interp(t, np.linspace(0, 1, len(path)), path[:, i]) for i in range(3)], -1)
    out = rng.uniform(0, 6.28, leaf_count)
    high = vary(rng, REED_LEAF if rng.uniform() < 0.55 else STRAW, leaf_count)
    b.blades("Reed", spots, turn_to(out, rng.uniform(0.25, 0.6, leaf_count)), rng.uniform(0.38, 0.70, leaf_count), 0.030, high * 0.7, high, 3, rng.uniform(0.9, 2.0, leaf_count), lift=0.5,
             alpha=np.full(leaf_count, 0.85))
    if not broken and rng.uniform() < 0.75:
        m = 7
        high = vary(rng, PLUME, m)
        start = path[-1] - UP * rng.uniform(0.0, 0.16, (m, 1))
        side = np.array([np.cos(angle), np.sin(angle), 0.0])
        b.blades("Reed", start, unit(d + side * 0.5 + rng.normal(0, 0.25, (m, 3))), rng.uniform(0.16, 0.28, m), 0.026, high * 0.8, high * 1.25, 2, 1.3, lift=0.4, alpha=np.ones(m))


@model("Reeds1", "Reeds2", "Reeds3")
def reeds(rng, index):
    b = Build()
    for _ in range((11, 14, 9)[index]):
        angle, far = rng.uniform(0, 6.28), 0.42 * rng.uniform() ** 0.5
        reed(b, rng, (far * np.cos(angle), far * np.sin(angle), -0.05), rng.uniform(1.7, 2.7), rng.uniform(0.0, 0.11), rng.uniform(0, 6.28))
    b.blades("Reed", made=tuft(rng, 12, 0.4, (0.25, 0.6), 0.016, np.multiply(REED_LEAF, 0.5), REED_LEAF, 2))
    return b


@model("ReedsBroken")
def reeds_broken(rng, index):
    """Snapped at the height of your hip: the white part, the sweet part, pulled out and eaten."""
    b = Build()
    for k in range(13):
        angle, far = rng.uniform(0, 6.28), 0.55 * rng.uniform() ** 0.5
        reed(b, rng, (far * np.cos(angle), far * np.sin(angle), -0.05), rng.uniform(1.6, 2.2), rng.uniform(0.02, 0.2), rng.uniform(-0.6, 0.6), rng.uniform(0.34, 0.5) if k < 9 else None)
    for _ in range(8):  # peeled pieces on the ground, pale inside
        start = np.array([rng.uniform(-0.7, 0.7), rng.uniform(-0.6, 0.6), 0.012])
        spin = rng.uniform(0, 6.28)
        b.stem("Reed", np.array([start, start + np.array([np.cos(spin), np.sin(spin), 0.02]) * rng.uniform(0.10, 0.28)]), 0.008, (0.90, 0.88, 0.76), (0.80, 0.78, 0.55), 5)
    return b


@model("ReedRing")
def reed_ring(rng, index):
    """A ring of twisted reed, too small for your hand."""
    b = Build()
    t = np.linspace(0, 2 * np.pi, 49)
    for strand in range(3):
        twist = t * 9 + strand * 2.094
        r = 0.043 + 0.0048 * np.cos(twist)
        path = np.stack([r * np.cos(t), r * np.sin(t), 0.012 + 0.0048 * np.sin(twist)], -1)
        b.stem("Leaf", path, 0.0042, mix(STRAW, REED_LEAF, strand * 0.25), mix(STRAW, REED_LEAF, strand * 0.25), 5)
    for k in range(4):
        spin = 0.5 + 0.16 * k
        start = np.array([0.043 * np.cos(spin), 0.043 * np.sin(spin), 0.014])
        b.stem("Leaf", crooked(rng, start, (np.cos(spin + 0.8), np.sin(spin + 0.8), 0.15), 0.045, 3, 0.1), np.linspace(0.0035, 0.001, 4), STRAW, STRAW_PALE, 4)
    return b


# ---------------------------------------------------------------------------------------------------
# Food
# ---------------------------------------------------------------------------------------------------
def bush(rng, leaf_color, other_color, other):
    """Returns the plant and the places where its fruit hangs."""
    b = Build()
    tips, ways = [], []
    for _ in range(15):
        angle = rng.uniform(0, 6.28)
        lean = rng.uniform(0.15, 1.05)
        path = crooked(rng, (0.07 * np.cos(angle), 0.07 * np.sin(angle), -0.03), turn_to(angle, lean), rng.uniform(0.48, 0.80), 6, 0.16, 0.05)
        b.stem("Wood", path, np.linspace(0.013, 0.004, 7), BARK_DARK, BARK, 5)
        for k in range(2, 7):
            for _ in range(2):
                out = unit(path[k] - path[0] + rng.normal(0, 0.45, 3) + UP * 0.1)
                twig = crooked(rng, path[k], out, rng.uniform(0.10, 0.22), 3, 0.2)
                b.stem("Wood", twig, np.linspace(0.004, 0.0015, 4), BARK, BARK, 3)
                for point in (twig[1], twig[2], twig[3]):
                    tips.append(point)
                    ways.append(out)
    tips, ways = np.array(tips), np.array(ways)
    each = 4
    centers = np.repeat(tips, each, 0) + rng.normal(0, 0.03, (len(tips) * each, 3))
    tint = np.where(rng.uniform(size=(len(centers), 1)) < other, vary(rng, other_color, len(centers), 0.2), vary(rng, leaf_color, len(centers), 0.2))
    inside = smooth(0.15, 0.62, length(centers - np.array([0, 0, 0.3])))
    b.blades("Leaf", made=leaves(rng, centers, np.repeat(ways, each, 0), rng.uniform(0.045, 0.085, len(centers)), tint * (0.45 + 0.55 * inside)[:, None]))
    return b, tips, ways


def round_fruit(b, rng, centers, size, color, slot="Berry"):
    """Little eight-sided balls with a bright side and a dark eye."""
    rings = np.array([[0, 0, 1.0]] + [[np.cos(a), np.sin(a), 0.0] for a in np.arange(6) * np.pi / 3] + [[0, 0, -1.0]])
    faces = [(0, 1 + k, 1 + (k + 1) % 6) for k in range(6)] + [(7, 1 + (k + 1) % 6, 1 + k) for k in range(6)]
    for center in centers:
        s = size * rng.uniform(0.8, 1.2)
        shade = np.asarray(color) * rng.uniform(0.75, 1.25)
        b.add(center + rings * s, faces, mix(shade[None] * 0.7, shade[None], (rings[:, 2:] + 1) / 2), rings, slot, uvs=np.zeros((8, 2)))


def berries(rng, tips, ways, color):
    b = Build()
    outer = np.flatnonzero((length(tips * np.array([1, 1, 0.6])) > 0.30) & (tips[:, 2] > 0.18))
    for k in rng.choice(outer, min(34, len(outer)), replace=False):
        cluster = tips[k] + ways[k] * 0.02 - UP * 0.025 + rng.normal(0, 0.014, (rng.integers(3, 6), 3))
        round_fruit(b, rng, cluster, 0.0115, color)
    return b


DARK_LEAF, PALE_LEAF = ((0.20, 0.29, 0.12), (0.46, 0.16, 0.12), 0.22), ((0.55, 0.53, 0.23), (0.72, 0.55, 0.20), 0.35)


@model("BushDark", "BerriesDark")
def bush_dark(rng, index):
    rng = rng_for("bush dark")  # both models must agree on where the twigs are
    b, tips, ways = bush(rng, *DARK_LEAF)
    return b if index == 0 else berries(rng, tips, ways, (0.19, 0.06, 0.20))


@model("BushPale", "BerriesPale")
def bush_pale(rng, index):
    rng = rng_for("bush pale")
    b, tips, ways = bush(rng, *PALE_LEAF)
    return b if index == 0 else berries(rng, tips, ways, (0.90, 0.87, 0.70))


@model("RootPlant")
def root_plant(rng, index):
    b = Build()
    for _ in range(13):
        angle = rng.uniform(0, 6.28)
        path = crooked(rng, (0.015 * np.cos(angle), 0.015 * np.sin(angle), 0.01), turn_to(angle, rng.uniform(0.35, 1.0)), rng.uniform(0.24, 0.40), 5, 0.06, -0.09)
        b.stem("Leaf", path, np.linspace(0.006, 0.002, 6), (0.52, 0.45, 0.22), GREEN, 4, alpha=0.5)
        m = 22
        t = rng.uniform(0.3, 1.0, m)
        centers = np.stack([np.interp(t, np.linspace(0, 1, 6), path[:, i]) for i in range(3)], -1)
        side = np.cross(unit(path[-1] - path[0]), UP) * np.where(rng.uniform(size=(m, 1)) < 0.5, 1, -1)
        b.blades("Leaf", made=leaves(rng, centers, side + unit(path[-1] - path[0]) * 0.6, rng.uniform(0.035, 0.08, m) * (1.25 - t), vary(rng, GREEN, m, 0.2)))

    def crown(p):
        return smin(ellipsoid(p, (0, 0, 0.0), (0.045, 0.045, 0.05)), ellipsoid(p, (0, 0, -0.06), (0.22, 0.20, 0.085)), 0.05)

    def color(p, n, open_air):
        root = smooth(0.065, 0.045, length(p[:, :2]))
        return mix(np.asarray(SOIL)[None] * (0.8 + 0.3 * fbm(p, 0.05, 3, 120))[:, None], np.array([[0.80, 0.68, 0.50]]), root[:, None])

    b.solid(crown, (-0.26, -0.24, -0.08), (0.26, 0.24, 0.07), 0.010, 500, color, "Earth", lambda p: 0.012 * fbm(p, 0.07, 3, 121))
    return b


@model("DugHole")
def dug_hole(rng, index):
    b = Build()

    def field(p):
        r = length(p[..., :2] * np.array([1.0, 1.15]))
        rim = 0.065 * np.exp(-((r - 0.20) / 0.075) ** 2) - 0.07 * np.exp(-((r / 0.13) ** 2)) + 0.012 * smooth(0.45, 0.2, r)
        return (p[..., 2] - rim) * 0.7

    b.solid(lambda p: smax(field(p), length(p[..., :2]) - 0.42, 0.02), (-0.46, -0.46, -0.12), (0.46, 0.46, 0.13), 0.014, 900,
            lambda p, n, o: np.asarray(MUD_WET)[None] * (1.15 + 0.5 * fbm(p, 0.05, 3, 131) + smooth(0, 0.07, p[:, 2]) * 0.5)[:, None], "Earth", lambda p: 0.022 * fbm(p, 0.07, 3, 130))
    return b


def shell(rng, size, opened=False):
    """A river mussel: two long valves, blue-black outside, pearl inside."""
    b = Build()
    u, v = np.meshgrid(np.linspace(0, 1, 9), np.linspace(0, np.pi, 8), indexing="ij")
    wide = np.sin(np.pi * np.clip(u, 0.02, 0.98)) ** 0.7 * (0.55 - 0.18 * u)
    for side in (1, -1):
        high = np.sin(v) * wide * 0.52
        x, y = (u - 0.5) * 1.55, np.cos(v) * wide
        points = np.stack([x, y, high], -1).reshape(-1, 3) * size
        i, j = np.meshgrid(np.arange(8), np.arange(7), indexing="ij")
        a = (i * 8 + j).ravel()
        faces = np.concatenate([np.stack([a, a + 8, a + 9], -1), np.stack([a, a + 9, a + 1], -1)])
        rings = 0.75 + 0.25 * np.sin(22 * (u + 0.3 * np.cos(v)))
        out = unit(points * np.array([0.5, 1.0, 1.0]) + np.array([0, 0, 0.1 * size]))
        color = np.asarray((0.13, 0.145, 0.20))[None] * rings.reshape(-1, 1) + np.asarray((0.10, 0.07, 0.03))[None] * smooth(0.3, 0.9, u).reshape(-1, 1)
        if opened:  # lying on its back: the pearl shows
            points[:, 2] = size * 0.27 - points[:, 2]
            b.add(points, faces, np.asarray((0.80, 0.80, 0.84))[None] * (0.7 + 0.3 * rings.reshape(-1, 1)), -out * np.array([1, 1, -1]), "Shell")
            b.add(points - np.array([0, 0, 0.002]), faces[:, ::-1], color, out * np.array([1, 1, -1]), "Shell")
            break
        hinge = np.radians(14 if side > 0 else 166)
        turned_points = np.stack([points[:, 0], points[:, 1] * np.cos(hinge) - points[:, 2] * np.sin(hinge), points[:, 1] * np.sin(hinge) + points[:, 2] * np.cos(hinge)], -1)
        turned_out = np.stack([out[:, 0], out[:, 1] * np.cos(hinge) - out[:, 2] * np.sin(hinge), out[:, 1] * np.sin(hinge) + out[:, 2] * np.cos(hinge)], -1)
        b.add(turned_points + np.array([0, 0, size * 0.2]), faces, color, turned_out, "Shell")
    return b


@model("Mussels")
def mussels(rng, index):
    b = Build()
    for k in range(9):
        angle, far = rng.uniform(0, 6.28), 0.24 * rng.uniform() ** 0.5
        b.merge(shell(rng, rng.uniform(0.055, 0.085)), (far * np.cos(angle), far * np.sin(angle), -0.006), rng.uniform(0, 360))
    for k in range(7):
        size = rng.uniform(0.03, 0.07)
        one = Build()
        one.solid(cut_stone(rng, np.array([1.2, 1.0, 0.7]) * size, 6, 0.3), -np.full(3, size * 1.4), np.full(3, size * 1.4), size / 6, 70,
                  lambda p, n, o: np.tile(np.multiply(STONE_DARK, 1.2), (len(p), 1)) * (0.5 + 0.5 * o)[:, None], "Stone")
        angle, far = rng.uniform(0, 6.28), rng.uniform(0.2, 0.42)
        b.merge(one, (far * np.cos(angle), far * np.sin(angle), 0.0), rng.uniform(0, 360))
    return b


# ---------------------------------------------------------------------------------------------------
# Wood
# ---------------------------------------------------------------------------------------------------
def branch(b, rng, start, direction, size, thick, twigs=5, steps=9, wander=0.10, color=BARK, flat=False, sides=6):
    path = crooked(rng, start, direction, size, steps, wander)
    if flat:  # lying down: keep it just above the ground
        path[:, 2] = start[2] + np.abs(path[:, 2] - start[2]) * 0.25
    shade = vary(rng, color, 1, 0.15)[0]
    b.stem("Wood", path, thick * np.linspace(1.0, 0.35, steps + 1) * rng.uniform(0.9, 1.1, steps + 1), shade * 0.85, shade, sides, 0.35)
    for _ in range(twigs):
        k = rng.integers(2, steps + 1)
        out = unit(unit(path[k] - path[k - 1]) * 0.7 + rng.normal(0, 0.6, 3) + UP * 0.15)
        twig = crooked(rng, path[k], out, size * rng.uniform(0.12, 0.30), 4, 0.2)
        if flat:
            twig[:, 2] = np.maximum(twig[:, 2], 0.01)
        b.stem("Wood", twig, thick * np.linspace(0.38, 0.10, 5), shade, shade * 1.1, 4, 0.35)
    return path


@model("Branch1", "Branch2", "Branch3")
def fallen_branch(rng, index):
    b = Build()
    size = (1.55, 1.25, 1.8)[index]
    branch(b, rng, (-size / 2, 0, 0.035), (1, 0.05, 0.02), size, (0.026, 0.032, 0.022)[index], 8, wander=0.13, flat=True)
    branch(b, rng, (-size / 3, 0.15, 0.03), (0.9, 0.45, 0.02), size * 0.6, 0.016, 4, flat=True)
    return b


@model("DiggingStick")
def digging_stick(rng, index):
    """Its point hardened by use, its middle polished by hands."""
    b = Build()
    path = crooked(rng, (-0.55, 0, 0.022), (1, 0, 0), 1.12, 14, 0.035)
    path[:, 2] = 0.022
    t = np.linspace(0, 1, 15)
    radii = np.interp(t, [0, 0.05, 0.5, 0.82, 1.0], [0.015, 0.021, 0.0185, 0.017, 0.003])
    points, faces, normals, along = tube(path, radii, 9)
    c = np.tile(np.asarray(WOOD), (len(points), 1)) * (0.85 + 0.25 * fbm(points, (0.25, 0.02, 0.02), 3, 150))[:, None]
    c = paint(c, (0.50, 0.35, 0.22), 0.6 * np.exp(-((along - 0.35) / 0.13) ** 2))
    c = paint(c, BARK_DARK, smooth(0.80, 0.97, along))
    b.add(points, faces, c, normals, "Wood", tile=0.3)
    return b


@model("Windbreak1", "Windbreak2", "Windbreak3")
def windbreak(rng, index):
    """Three layers of the same wall, 4.4 m along Y: stakes, woven branches, grass pressed in."""
    b = Build()
    if index == 0:
        for k in range(9):
            y = -2.0 + 0.5 * k + rng.uniform(-0.1, 0.1)
            branch(b, rng, (rng.uniform(-0.08, 0.08), y, -0.1), (rng.uniform(-0.24, -0.08), rng.uniform(-0.1, 0.1), 1), rng.uniform(1.25, 1.75), 0.028, 3)
        for z in (0.30, 0.72):
            branch(b, rng, (0.04, -2.2, z), (0, 1, 0.01), 4.3, 0.022, 7, 14, 0.05)
    elif index == 1:
        for k in range(26):
            side = 1 if k % 2 else -1
            z = 0.08 + 1.25 * (k / 26)
            branch(b, rng, (rng.uniform(-0.12, 0.10) - z * 0.12, side * -2.15, z), (rng.uniform(-0.03, 0.03), side, rng.uniform(-0.05, 0.10)), rng.uniform(2.2, 4.2), rng.uniform(0.012, 0.022), 6, 11, 0.07)
    else:
        n = 1500
        y, z = rng.uniform(-2.15, 2.15, n), 1.35 * rng.uniform(0, 1, n) ** 1.2
        roots = np.stack([0.06 - z * 0.13 + rng.normal(0, 0.05, n), y, z], -1)
        out = rng.choice([-1.0, 1.0], n)
        d = np.stack([out * rng.uniform(0.15, 0.7, n), rng.normal(0, 0.5, n), rng.uniform(-0.9, 0.35, n)], -1)
        high = vary(rng, STRAW, n, 0.18)
        b.blades("Leaf", roots, d, rng.uniform(0.18, 0.42, n), 0.014, high * 0.45, high, 2, 0.9, lift=0.3, alpha=np.full(n, 0.12))

        def packed(p):
            lean = p[..., 0] + 0.13 * p[..., 2] - 0.05
            return smax(np.abs(lean) - 0.07, smax(np.abs(p[..., 1]) - 2.1, p[..., 2] - 1.2 - 0.18 * noise(p * np.array([0, 1, 0]), 0.6, 160), 0.1), 0.08)

        b.solid(packed, (-0.5, -2.3, -0.05), (0.4, 2.3, 1.6), 0.05, 1500, lambda p, n, o: np.asarray(STRAW_DARK)[None] * (0.65 + 0.35 * fbm(p, (0.1, 0.05, 0.25), 3, 161))[:, None], "Leaf",
                lambda p: 0.05 * fbm(p, 0.2, 3, 162))
    return b


@model("TreeBare", "TreeLeaves")
def tree(rng, index):
    """Small birches bent by the wind: one bare, one holding its last leaves."""
    b = Build()
    tips, ways = [], []

    def grow(start, direction, size, thick, level):
        steps = 7 if level == 0 else 5
        path = crooked(rng, start, direction, size, steps, (0.07, 0.15, 0.2)[level], (0.03, 0.06, 0.02)[level])
        shade = np.asarray((0.66, 0.63, 0.57) if level == 0 else BARK)
        points, faces, normals, along = tube(path, thick * np.linspace(1, 0.35, steps + 1), (9, 5, 3)[level])
        c = np.tile(shade, (len(points), 1))
        if level == 0:
            c = paint(c, BARK_DARK, 0.9 * smooth(0.28, 0.42, fbm(points, (0.5, 0.5, 0.09), 3, 170 + index)))
            c = paint(c, BARK_DARK, smooth(0.9, 0.0, points[:, 2]))
        b.add(points, faces, c, normals, "Wood", tile=0.6)
        if level == 2:
            tips.extend(path[2:])
            ways.extend([unit(path[-1] - path[0])] * (len(path) - 2))
            return
        for k in range(2, steps + 1):
            for _ in range(2 if level else 3):
                angle = rng.uniform(0, 6.28)
                out = unit(unit(path[k] - path[k - 1]) * 0.6 + np.array([np.cos(angle), np.sin(angle), 0.35]) + np.array([0, 0.25, 0]))
                grow(path[k], out, size * rng.uniform(0.24, 0.42) * (1.15 - 0.5 * k / steps), thick * 0.42 * (1.1 - 0.5 * k / steps), level + 1)

    for stem in range(2 + index):
        angle = rng.uniform(0, 6.28)
        grow((0.16 * np.cos(angle), 0.16 * np.sin(angle), -0.1), turn_to(np.array([angle]), np.array([rng.uniform(0.05, 0.22)]))[0] + np.array([0, 0.12, 0]), rng.uniform(2.9, 4.2), 0.072, 0)
    if index == 1:
        tips, ways = np.array(tips), np.array(ways)
        keep = rng.uniform(size=len(tips)) < 0.75
        centers = np.repeat(tips[keep], 2, 0) + rng.normal(0, 0.05, (keep.sum() * 2, 3))
        tint = mix(vary(rng, (0.76, 0.58, 0.20), len(centers), 0.2), vary(rng, GREEN_DRY, len(centers), 0.2), rng.uniform(0, 1, (len(centers), 1)) ** 2)
        b.blades("Leaf", made=leaves(rng, centers, np.repeat(ways[keep], 2, 0), rng.uniform(0.07, 0.11, len(centers)), tint))
    return b


# ---------------------------------------------------------------------------------------------------
# Mud. Patches fade out at the edge through the alpha; the ground under them must be level.
# ---------------------------------------------------------------------------------------------------
def patch(height, color, half, cell, target, seed, edge=0.72):
    """A piece of ground that is height(x, y) high. Alpha is 1 in the middle and 0 at the rim, where it goes down into the ground: a step there would draw its own shadow all around."""
    b = Build()
    half = np.asarray(half)
    reach = lambda p: length(p[..., :2] / half) + 0.16 * fbm(p * np.array([1, 1, 0]), half.min() * 0.6, 3, seed)
    sunk = lambda p: height(p) * smooth(0.97, 0.62, reach(p))
    xs, ys = np.arange(-half[0], half[0] + cell, cell), np.arange(-half[1], half[1] + cell, cell)
    grid = np.stack(np.meshgrid(xs, ys, indexing="ij"), -1)
    flat = np.concatenate([grid, np.zeros(grid.shape[:2] + (1,))], -1)
    rim = reach(flat)
    points = np.concatenate([grid, sunk(flat)[..., None]], -1)
    i, j = np.meshgrid(np.arange(len(xs) - 1), np.arange(len(ys) - 1), indexing="ij")
    a = (i * len(ys) + j).ravel()
    faces = np.concatenate([np.stack([a, a + len(ys), a + len(ys) + 1], -1), np.stack([a, a + len(ys) + 1, a + 1], -1)])
    from shapes import _decimate
    keep = (rim.ravel()[faces] < 1.02).any(1)
    used = np.unique(faces[keep])
    back = np.zeros(rim.size, dtype=np.int64)
    back[used] = np.arange(len(used))
    points, faces = _decimate(points.reshape(-1, 3)[used], back[faces[keep]], target)
    e = cell * 0.75
    at = points * np.array([1, 1, 0])
    slope = np.stack([sunk(at + [e, 0, 0]) - sunk(at - [e, 0, 0]), sunk(at + [0, e, 0]) - sunk(at - [0, e, 0])], -1) / (2 * e)
    normals = unit(np.stack([-slope[:, 0], -slope[:, 1], np.ones(len(points))], -1))
    up = np.cross(points[faces[:, 1]] - points[faces[:, 0]], points[faces[:, 2]] - points[faces[:, 0]])[:, 2] < 0
    faces[up] = faces[up][:, ::-1]
    # The color goes by how deep a mark is pressed, and not by how far the rim goes down.
    b.add(points, faces, color(np.column_stack([points[:, :2], height(at)]), normals), normals, "Mud", smooth(1.0, edge, reach(points)))
    return b


def mud_paint(seed, wet=0.5, level=0.03):
    def color(p, n):
        c = mix(MUD, MUD_WET, (wet + 0.5 * fbm(p * np.array([1, 1, 0]), 0.7, 3, seed))[:, None].clip(0, 1))
        c = c * (1.0 + 0.10 * fbm(p, 0.05, 2, seed + 1))[:, None]
        c = paint(c, np.multiply(MUD, 1.25), 0.8 * smooth(level + 0.006, level + 0.020, p[:, 2]))
        return paint(c, np.multiply(MUD_WET, 0.55), smooth(level - 0.012, level - 0.030, p[:, 2]))

    return color


@model("MudPatch", "MudPatch2")
def mud_patch(rng, index):
    seed = 200 + index * 7
    lumps = lambda p: 0.030 + 0.040 * fbm(p, 0.55, 4, seed)
    return patch(lumps, mud_paint(seed), (1.25, 1.05), 0.03, 2400, seed)


def foot(p, at, yaw, size, side):
    """How deep a bare foot presses at p: heel, edge, ball and five toes, with mud pushed up around it."""
    c, s = np.cos(yaw), np.sin(yaw)
    x = ((p[..., 0] - at[0]) * c + (p[..., 1] - at[1]) * s) / size
    y = (-(p[..., 0] - at[0]) * s + (p[..., 1] - at[1]) * c) / size * side
    q = np.stack([x, y, np.zeros_like(x)], -1)
    sole = smin(ellipsoid(q, (-0.36, 0.0, 0), (0.135, 0.115, 1)), capsule(q, (-0.3, -0.055, 0), (0.1, -0.075, 0), 0.07), 0.08)
    sole = smin(sole, ellipsoid(q, (0.17, -0.01, 0), (0.15, 0.185, 1)), 0.09)
    for k in range(5):  # y grows towards the big toe
        sole = np.minimum(sole, length(q[..., :2] - np.array([0.405 - 0.030 * (k ** 1.5) * 0.9, 0.125 - 0.068 * k])) - (0.060 if k == 0 else 0.036 - 0.002 * k))
    sole = sole * size
    return -0.042 * (size / 0.25) ** 0.6 * smooth(0.008, -0.016, sole) + 0.014 * np.exp(-(((sole - 0.018) / 0.013) ** 2))


@model("PrintsAdult", "PrintsChild")
def prints(rng, index):
    """Someone walked here, towards +X."""
    size = (0.255, 0.165)[index]
    stride, apart = (0.62, 0.11) if index == 0 else (0.43, 0.07)
    steps = []
    count = 4 if index == 0 else 5
    for k in range(count):
        side = 1 if k % 2 else -1
        steps.append(((k - (count - 1) / 2) * stride + rng.uniform(-0.03, 0.03), -side * apart + rng.uniform(-0.02, 0.02), rng.uniform(-0.12, 0.12) + side * -0.08, side))
    seed = 220 + index

    def height(p):
        z = 0.046 + 0.016 * fbm(p, 0.4, 3, seed)
        for x, y, yaw, side in steps:
            z = z + foot(p, (x, y), yaw, size, side)
        return z

    return patch(height, mud_paint(seed, 0.25, 0.046), (1.30, 0.62), 0.013, 8000, seed, 0.8)


@model("MudFork")
def mud_fork(rng, index):
    """Trampled ground where two trails cross: hooves one way, big round pads the other, and bare toes."""
    marks = []
    for k in range(9):  # deer: two slim halves
        marks.append(("hoof", 0.5 + 0.42 * k, -1.1 - 0.33 * k + 0.13 * (k % 2), -0.65))
    for k in range(7):  # something heavy, claws out
        marks.append(("pad", 0.5 + 0.58 * k, 1.2 + 0.40 * k + 0.24 * (k % 2), 0.6))
    for k in range(10):
        marks.append(("toes", 0.4 + 0.40 * k, 0.05 + 0.12 * (k % 2) + 0.01 * k, 0.02))
    for _ in range(40):
        angle, far = rng.uniform(0, 6.28), 1.5 * rng.uniform() ** 0.5
        marks.append((("hoof", "toes", "hoof")[rng.integers(3)], far * np.cos(angle) - 0.8, far * np.sin(angle), rng.uniform(-3, 3)))

    def height(p):
        z = 0.045 + 0.03 * fbm(p, 0.5, 4, 231)
        for kind, x, y, yaw in marks:
            near = (np.abs(p[..., 0] - x) < 0.3) & (np.abs(p[..., 1] - y) < 0.3)
            if not near.any():
                continue
            q = p[near]
            if kind == "toes":
                z[near] += foot(q, (x, y), yaw, 0.16, 1 if int(x * 10) % 2 else -1)
                continue
            c, s = np.cos(yaw), np.sin(yaw)
            u, v = (q[..., 0] - x) * c + (q[..., 1] - y) * s, -(q[..., 0] - x) * s + (q[..., 1] - y) * c
            flat = np.stack([u, v, 0 * u], -1)
            if kind == "hoof":
                d = np.minimum(ellipsoid(flat, (0, 0.018, 0), (0.042, 0.013, 1)), ellipsoid(flat, (0, -0.018, 0), (0.042, 0.013, 1)))
            else:
                d = ellipsoid(flat, (-0.02, 0, 0), (0.055, 0.07, 1))
                for toe in range(4):
                    a = -0.75 + 0.5 * toe
                    d = np.minimum(d, length(flat[..., :2] - np.array([0.085 * np.cos(a) + 0.005, 0.085 * np.sin(a)])) - 0.026)
                    d = np.minimum(d, length(flat[..., :2] - np.array([0.130 * np.cos(a) + 0.005, 0.125 * np.sin(a)])) - 0.007)
            z[near] += -0.040 * smooth(0.008, -0.014, d) + 0.008 * np.exp(-(((d - 0.016) / 0.012) ** 2))
        return z

    return patch(height, mud_paint(230, 0.35, 0.045), (4.2, 3.9), 0.026, 15000, 230, 0.75)


@model("TrampledGrass")
def trampled_grass(rng, index):
    """Where the hyenas stopped in a line, side by side, as if at a wall: flat grass, and then none of it touched."""
    b = patch(lambda p: 0.014 + 0.02 * fbm(p, 0.5, 3, 241), lambda p, n: mix(SOIL, STRAW_DARK, (0.5 + 0.5 * fbm(p, 0.3, 3, 242))[:, None]), (3.0, 2.3), 0.07, 2200, 240)
    n = 1500
    angle, far = rng.uniform(0, 6.28, n), rng.uniform(0, 1, n) ** 0.5
    roots = np.stack([2.7 * far * np.cos(angle), 2.1 * far * np.sin(angle), np.full(n, 0.02)], -1)
    way = rng.normal(0.25, 0.55, n)
    high = vary(rng, STRAW, n, 0.2)
    b.blades("Leaf", roots, np.stack([np.cos(way), np.sin(way), rng.uniform(0.02, 0.25, n)], -1), rng.uniform(0.14, 0.36, n), 0.013, high * 0.55, high, 2, 0.35, lift=0.85, alpha=np.full(n, 0.05))
    return b


# ---------------------------------------------------------------------------------------------------
# The camp: no fire yet. Hides, brush, stones to sit on, things to work with.
# ---------------------------------------------------------------------------------------------------
@model("HutHide")
def hut_hide(rng, index):
    b = Build()
    poles = 9
    top = np.array([-0.15, 0.05, 1.72])
    for k in range(poles):
        angle = k * 2 * np.pi / poles + rng.uniform(-0.1, 0.1)
        root = np.array([1.55 * np.cos(angle), 1.45 * np.sin(angle), -0.1])
        end = top + np.array([-np.cos(angle), -np.sin(angle), 0]) * 0.20 + UP * rng.uniform(0.05, 0.28)
        line = np.linspace(root, end, 7)
        line[1:-1] += rng.normal(0, 0.015, (5, 3))
        b.stem("Wood", line, np.linspace(0.036, 0.020, 7), BARK, WOOD, 6)

    def cover(p):
        angle = np.arctan2(p[..., 1], p[..., 0])
        r = length(p[..., :2] * np.array([1.0, 1.06]))
        high = np.clip(p[..., 2], 0, 1.85) / 1.70
        wall = 1.62 * np.clip(1 - high, 0, 1) ** 0.72 + 0.18
        sag = 0.055 * np.cos(angle * poles) * (1 - high) * (0.4 + high * 2)
        skin = np.abs(r - wall - sag) * 0.75 - 0.022
        door = np.maximum(np.abs(angle) - 0.20 - 0.14 * (1 - high), p[..., 2] - 0.98)
        return smax(smax(skin, -door * 0.9, 0.06), smax(p[..., 2] - 1.60, 0.03 - p[..., 2] + 0.05 * noise(p, 0.3, 250), 0.02), 0.03)

    def color(p, n, open_air):
        angle = np.arctan2(p[:, 1], p[:, 0])
        patchwork = np.floor((angle + 0.35 * p[:, 2] + 0.15 * noise(p, 0.6, 251)) * 1.45) * 3.7 + np.floor(p[:, 2] * 1.25 + 0.2 * noise(p, 0.5, 252)) * 5.3
        tone = 0.5 + 0.5 * np.sin(patchwork * 12.9)
        c = mix(HIDE, (0.64, 0.50, 0.36), tone[:, None])
        c = paint(c, HIDE_DARK, 0.7 * smooth(0.10, 0.45, fbm(p, 0.5, 3, 253)))
        edge = np.abs((((angle + 0.35 * p[:, 2] + 0.15 * noise(p, 0.6, 251)) * 1.45) % 1.0) - 0.5)
        c = paint(c, HIDE_DARK, 0.8 * smooth(0.455, 0.5, edge))
        return paint(c, SOIL, 0.7 * smooth(0.4, 0.0, p[:, 2])) * (0.45 + 0.55 * open_air)[:, None]

    b.solid(cover, (-2.0, -2.0, -0.05), (2.0, 2.0, 2.05), 0.032, 9000, color, "Hide", lambda p: 0.018 * fbm(p, 0.4, 3, 254))
    for k in range(13):
        angle = 0.5 + k * (2 * np.pi - 1.0) / 12
        size = rng.uniform(0.10, 0.17)
        one = Build()
        one.solid(cut_stone(rng, np.array([1.2, 1.0, 0.8]) * size, 8, 0.15), -np.full(3, size * 1.5), np.full(3, size * 1.5), size / 8, 110, stone_paint(260 + k, floor=-size), "Stone")
        b.merge(one, (1.82 * np.cos(angle), 1.72 * np.sin(angle), size * 0.35), rng.uniform(0, 360))
    return b


@model("HutBrush")
def hut_brush(rng, index):
    """A lean-to: bent branches under a thick coat of grass."""
    b = Build()
    for k in range(6):
        y = -1.25 + 0.5 * k
        arc = np.linspace(0, 1, 9)
        line = np.stack([-1.15 + 2.0 * arc, np.full(9, y) + rng.normal(0, 0.02, 9), 1.55 * np.sin(np.clip(arc * 2.15, 0, 2.15)) ** 0.8], -1)
        line[0, 2] = -0.1
        b.stem("Wood", line, np.linspace(0.032, 0.018, 9), BARK, BARK, 6)
    for z in (0.5, 1.05, 1.45):
        x = -1.0 + 0.45 * z
        branch(b, rng, (x - 0.1, -1.5, z), (0, 1, 0), 3.0, 0.02, 4, 9, 0.04)

    def coat(p):
        arc = np.clip((p[..., 0] + 1.15) / 2.0, 0, 1)
        high = 1.55 * np.sin(np.clip(arc * 2.15, 0, 2.15)) ** 0.8
        slope = np.sqrt(1 + 2.4 * (1 - arc) ** 2)
        d = np.abs(p[..., 2] - high - 0.09) / slope - 0.085
        ends = np.maximum(np.abs(p[..., 1]) - 1.45, p[..., 0] - 0.72)
        return smax(smax(d, ends, 0.08), -p[..., 2], 0.02)

    points, faces, normals = b.solid(coat, (-1.6, -1.65, -0.1), (1.0, 1.65, 1.95), 0.045, 2500, lambda p, n, o: np.asarray(STRAW_DARK)[None] * (0.55 + 0.45 * o)[:, None], "Leaf", lambda p: 0.045 * fbm(p, 0.25, 3, 270))
    n = 2600
    picked, corners = scatter_on(rng, points, faces, n, smooth(-0.2, 0.5, normals[faces].mean(1)[:, 2]) + 0.25)
    at, out = at_places(points, faces, picked, corners), unit(at_places(normals, faces, picked, corners))
    down = unit(np.array([-0.55, 0, -0.9]) - out * (out @ np.array([-0.55, 0, -0.9]))[:, None])
    high = vary(rng, STRAW, n, 0.2) * mix(0.75, 1.1, smooth(0.0, 1.5, at[:, 2]))[:, None]
    b.blades("Leaf", at - out * 0.01, unit(down + out * 0.22 + rng.normal(0, 0.16, (n, 3))), rng.uniform(0.22, 0.46, n), 0.019, high * 0.6, high, 2, 0.25, side=np.cross(down, out), lift=0.25, alpha=np.full(n, 0.08))
    return b


@model("HideFrame")
def hide_frame(rng, index):
    """A skin stretched to dry between four poles."""
    b = Build()
    corners = np.array([[0, -0.75, 0.0], [0.12, 0.75, 0.0], [-0.05, -0.68, 1.75], [0.02, 0.70, 1.72]])
    for a, c, more in ((0, 2, 0.2), (1, 3, 0.2)):
        line = np.linspace(corners[a] - UP * 0.15, corners[c] + UP * more, 6)
        b.stem("Wood", line + rng.normal(0, 0.008, (6, 3)), 0.026, BARK, WOOD, 6)
    for z in (0.28, 1.68):
        b.stem("Wood", np.linspace((0.03, -0.98, z), (0.03, 0.98, z + 0.02), 6), 0.02, WOOD, BARK, 6)

    def edge(y, z):
        angle = np.arctan2((z - 0.98) / 0.60, y / 0.58)
        return 0.86 + 0.10 * np.cos(angle * 4 + 3.14) + 0.05 * np.cos(angle * 9 + 1.0)

    def skin(p):
        y, z = p[..., 1], p[..., 2]
        r = np.sqrt((y / 0.58) ** 2 + ((z - 0.98) / 0.60) ** 2)
        return smax(np.abs(p[..., 0] - 0.03 - 0.03 * np.cos(r * 2)) - 0.009, (r - edge(y, z)) * 0.5, 0.01)

    b.solid(skin, (-0.06, -0.75, 0.25), (0.12, 0.75, 1.72), 0.018, 1600,
            lambda p, n, o: paint(mix(HIDE, (0.70, 0.55, 0.42), (0.5 + 0.5 * fbm(p, 0.3, 3, 280))[:, None]), HIDE_DARK, smooth(0.75, 0.9, np.sqrt((p[:, 1] / 0.58) ** 2 + ((p[:, 2] - 0.98) / 0.6) ** 2))), "Hide")
    for k in range(14):
        angle = k * 2 * np.pi / 14
        r = 0.86 + 0.10 * np.cos(angle * 4 + 3.14) + 0.05 * np.cos(angle * 9 + 1.0)
        start = np.array([0.03, 0.58 * r * np.cos(angle) * 0.97, 0.98 + 0.60 * r * np.sin(angle) * 0.97])
        end = np.array([0.03, np.clip(np.cos(angle) * 1.1, -0.72, 0.72), np.clip(0.98 + np.sin(angle) * 1.0, 0.28, 1.68)])
        b.stem("Hide", np.linspace(start, end, 3), 0.004, HIDE_DARK, HIDE_DARK, 4)
    return b


@model("CampThings")
def camp_things(rng, index):
    """Stones to sit on around a bare place, with shells, bones, a heap of reeds and a bark bowl."""
    b = Build()
    for k in range(7):
        angle = k * 0.9 + rng.uniform(-0.15, 0.15)
        size = rng.uniform(0.19, 0.30)
        one = Build()
        one.solid(cut_stone(rng, np.array([1.25, 1.0, 0.72]) * size, 9, 0.12), -np.full(3, size * 1.5), np.full(3, size * 1.5), size / 11, 320, stone_paint(290 + k, 0.2, floor=-size * 0.5), "Stone")
        b.merge(one, (1.35 * np.cos(angle), 1.35 * np.sin(angle), size * 0.42), rng.uniform(0, 360))
    for k in range(18):
        angle, far = rng.uniform(0, 6.28), rng.uniform(0.2, 1.1)
        b.merge(shell(rng, rng.uniform(0.045, 0.07), True), (far * np.cos(angle), far * np.sin(angle), 0.004), rng.uniform(0, 360))
    for k in range(7):
        angle, far, spin = rng.uniform(0, 6.28), rng.uniform(0.2, 1.0), rng.uniform(0, 6.28)
        half = np.array([np.cos(spin), np.sin(spin), 0]) * rng.uniform(0.07, 0.14)
        at = np.array([far * np.cos(angle), far * np.sin(angle), 0.016])
        b.stem("Bone", np.linspace(at - half, at + half, 7), np.array([0.019, 0.015, 0.009, 0.008, 0.009, 0.015, 0.020]), BONE, np.multiply(BONE, 0.85), 7)
    n = 90
    roots = np.stack([rng.normal(2.0, 0.10, n), rng.uniform(-0.5, 0.0, n), rng.uniform(0.01, 0.16, n)], -1)
    high = vary(rng, REED, n, 0.15)
    b.blades("Leaf", roots, np.stack([rng.normal(0, 0.05, n), np.ones(n), rng.normal(0, 0.03, n)], -1), rng.uniform(0.8, 1.2, n), 0.015, high * 0.8, high, 2, 0.03, lift=0.6, alpha=np.zeros(n))
    return b


@model("Spear")
def spear(rng, index):
    b = Build()
    path = crooked(rng, (0, 0, 0), (0, 0, 1), 1.95, 12, 0.012)
    b.stem("Wood", path, np.interp(np.linspace(0, 1, 13), [0, 0.5, 0.92, 1], [0.011, 0.015, 0.012, 0.002]), WOOD, BARK_DARK, 7)
    return b


@model("Staff")
def staff(rng, index):
    """What Oru leans on: a limb with a fork at the top, shiny where the hand goes."""
    b = Build()
    path = crooked(rng, (0, 0, 0), (0, 0, 1), 1.34, 14, 0.045)
    path[:, :2] -= path[10, :2] * np.linspace(0, 1, 15)[:, None]  # upright where it is held
    t = np.linspace(0, 1, 15)
    points, faces, normals, along = tube(path, np.interp(t, [0, 0.04, 0.5, 1.0], [0.012, 0.018, 0.017, 0.021]), 8)
    c = np.tile(np.multiply(BARK, 1.25), (len(points), 1)) * (0.85 + 0.3 * fbm(points, (0.03, 0.03, 0.3), 3, 170))[:, None]
    c = paint(c, (0.55, 0.38, 0.24), 0.8 * np.exp(-((along - 0.80) / 0.09) ** 2))
    c = paint(c, BARK_DARK, smooth(0.07, 0.0, along))
    b.add(points, faces, c, normals, "Wood", tile=0.3)
    for side in (-1, 1):
        prong = crooked(rng, path[-1] - UP * 0.01, (0.25, side * 0.75, 1), 0.13, 4, 0.08)
        b.stem("Wood", prong, [0.016, 0.014, 0.012, 0.010, 0.006], np.multiply(BARK, 1.1), WOOD, 7, 0.3)
    return b


# ---------------------------------------------------------------------------------------------------
# Birds of the plain: small, brown, hard to see until they move
# ---------------------------------------------------------------------------------------------------
@model("BirdBody")
def bird_body(rng, index):
    b = Build()

    def field(p):
        d = smin(ellipsoid(turned(p, (0, 0, 0.082), pitch=14), (0, 0, 0.082), (0.072, 0.040, 0.042)), ellipsoid(p, (0.060, 0, 0.122), (0.028, 0.024, 0.025)), 0.022)
        d = smin(d, capsule(p, (0.080, 0, 0.121), (0.104, 0, 0.115), 0.0085, 0.0015), 0.006)
        return smin(d, box(turned(p, (-0.075, 0, 0.068), pitch=10), (-0.095, 0, 0.068), (0.045, 0.014, 0.004), 0.003), 0.012)

    def color(p, n, open_air):
        c = np.tile(np.array([0.50, 0.38, 0.25]), (len(p), 1)) * (1 + 0.35 * noise(p, (0.02, 0.008, 0.01), 180))[:, None]
        c = paint(c, (0.74, 0.66, 0.50), smooth(0.082, 0.058, p[:, 2] - 0.35 * np.maximum(p[:, 0], 0)))
        c = paint(c, (0.24, 0.17, 0.12), 0.8 * smooth(0.25, 0.55, noise(p, (0.016, 0.007, 0.02), 181)) * smooth(0.075, 0.095, p[:, 2]))
        c = paint(c, (0.17, 0.14, 0.12), smooth(0.084, 0.088, p[:, 0]))
        for side in (-1, 1):
            c = paint(c, (0.03, 0.025, 0.02), smooth(0.0058, 0.0042, length(p - np.array([0.071, side * 0.0205, 0.127]))))
        return c * (0.45 + 0.55 * open_air)[:, None]

    b.solid(field, (-0.16, -0.06, 0.02), (0.12, 0.06, 0.16), 0.0035, 1500, color, "Fur", tile=0.1)
    for side in (-1, 1):
        leg = np.array([[-0.004, side * 0.014, 0.050], [-0.012, side * 0.016, 0.026], [0.0, side * 0.016, 0.003]])
        b.stem("Fur", leg, [0.0035, 0.0022, 0.0020], (0.48, 0.34, 0.24), None, 4)
        for turn in (-0.45, 0.0, 0.45, np.pi):
            toe = leg[2] + np.array([[0, 0, 0], [np.cos(turn) * 0.018, np.sin(turn) * 0.018, -0.001]])
            b.stem("Fur", toe, [0.0019, 0.0008], (0.42, 0.30, 0.22), None, 3)
    return b


@model("BirdWing")
def bird_wing(rng, index):
    """The left wing, open along +Y, from the shoulder."""
    b = Build()
    n = 15
    t = np.linspace(0, 1, n)
    bone = np.stack([0.012 * np.sin(np.pi * t) - 0.030 * t**2, 0.110 * t, 0.006 * np.sin(np.pi * t)], -1)
    way = np.stack([-np.cos(1.25 * t**1.4), np.sin(1.25 * t**1.4), np.zeros(n)], -1)
    size = 0.052 + 0.045 * smooth(0.3, 1.0, t)
    low, high = np.tile([0.42, 0.31, 0.20], (n, 1)), np.tile([0.20, 0.15, 0.11], (n, 1))
    b.blades("Fur", bone, way, size, 0.019, low, high, 2, 0.02, np.tile([0.0, 0, 1.0], (n, 1)) * 0 + np.stack([way[:, 1], -way[:, 0], np.zeros(n)], -1), 0.55)
    b.blades("Fur", bone + UP * 0.002, way, size * 0.5, 0.019, np.tile([0.55, 0.42, 0.27], (n, 1)), np.tile([0.66, 0.53, 0.36], (n, 1)), 2, 0.02, np.stack([way[:, 1], -way[:, 0], np.zeros(n)], -1), 0.55)
    b.stem("Fur", bone, np.linspace(0.0065, 0.0025, n), (0.50, 0.38, 0.25), None, 5)
    return b


# ---------------------------------------------------------------------------------------------------
# Far away
# ---------------------------------------------------------------------------------------------------
@model("Horizon")
def horizon(rng, index):
    """Low hills all around, from 1.4 to 4 km away: the plain does not end at a line."""
    b = Build()
    turns, rows = 220, 9
    angle = np.arange(turns) * 2 * np.pi / turns
    for ring_index, (start, depth, high) in enumerate(((1400, 500, 38), (2100, 700, 95), (3100, 900, 190))):
        t = np.linspace(0, 1, rows)
        a, s = np.meshgrid(angle, t, indexing="ij")
        r = start + depth * s
        around = np.stack([np.cos(a), np.sin(a), np.full_like(a, ring_index * 3.1)], -1)
        shape = np.clip(0.42 + 0.75 * fbm(around, 0.55, 5, 300 + ring_index), 0, None)
        z = high * shape * np.sin(np.pi * np.clip(s, 0, 1)) ** 0.8 * (1 + 0.25 * fbm(np.stack([a * 9, s * 2, 0 * a], -1), 0.5, 3, 310)) - 2.0
        points = np.stack([r * np.cos(a), r * np.sin(a), z], -1)
        i, j = np.meshgrid(np.arange(turns), np.arange(rows - 1), indexing="ij")
        q = (i * rows + j).ravel()
        w = (((i + 1) % turns) * rows + j).ravel()
        faces = np.concatenate([np.stack([q, q + 1, w + 1], -1), np.stack([q, w + 1, w], -1)])
        flat = points.reshape(-1, 3)
        up = np.cross(flat[faces[:, 1]] - flat[faces[:, 0]], flat[faces[:, 2]] - flat[faces[:, 0]])
        faces[up[:, 2] < 0] = faces[up[:, 2] < 0][:, ::-1]
        normal = np.zeros_like(flat)
        for corner in range(3):
            np.add.at(normal, faces[:, corner], np.where(up[:, 2:] < 0, -up, up))
        c = mix((0.44, 0.40, 0.25), (0.33, 0.34, 0.24), (0.5 + 0.9 * fbm(flat, 260, 4, 320))[:, None].clip(0, 1))
        c = paint(c, (0.45, 0.44, 0.42), smooth(0.93, 0.80, unit(normal)[:, 2]))
        b.add(flat, faces, c, normal, "Ground", tile=40.0)
    return b


# ---------------------------------------------------------------------------------------------------
# Output
# ---------------------------------------------------------------------------------------------------
def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("--out", required=True)
    parser.add_argument("--only", nargs="*", default=[])
    parser.add_argument("--pictures")
    parser.add_argument("--part", default="1/1", help="2/3 makes the second third of the models, to share the work between processes")
    options = parser.parse_args(sys.argv[sys.argv.index("--") + 1:])
    os.makedirs(options.out, exist_ok=True)
    part, parts = (int(number) for number in options.part.split("/"))
    names = [name for name in MODELS if not options.only or any(name.startswith(prefix) for prefix in options.only)][part - 1::parts]
    for name in names:
        clear_scene()
        make, index = MODELS[name]
        build = make(rng_for(name), index)
        thing = build.to_object(name)
        low, high = np.array(thing.bound_box).min(0), np.array(thing.bound_box).max(0)
        print("MODEL %-14s %6d triangles  %s  %s" % (name, build.triangle_count(), "x".join("%.2f" % v for v in high - low), ",".join(build.names)), flush=True)
        if options.pictures:
            os.makedirs(options.pictures, exist_ok=True)
            size = float(np.max(high - low))
            center = (low + high) / 2
            far = size * (1.5 if name != "Horizon" else 0.3)
            picture(os.path.join(options.pictures, name + ".png"), center + np.array([0.85, -0.55, 0.48]) * far, center, (480, 360), 45.0, ground=name != "Horizon")
        scale_mesh(thing, 100.0)
        export_fbx(os.path.join(options.out, name + ".fbx"), [thing])


if __name__ == "__main__":
    main()
