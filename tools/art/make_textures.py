#!/usr/bin/env python3
"""Makes the surfaces of the Era 1 opening: every texture repeats without a seam and comes from numbers only.

    python tools/art/make_textures.py --out DIR [--only T_Stone]

T_*_M  red: light and dark spots, 0.5 = leave the color as it is; green: roughness; blue: a mask
T_*_N  normal map (DirectX, as Unreal wants it)
T_Litter  the ground of the plain in color, seen from above
"""

import argparse
import concurrent.futures
import os
import zlib

import numpy as np
from PIL import Image, ImageDraw

TEXTURES = {}


def texture(make):
    TEXTURES[make.__name__] = make
    return make


def waves(rng, size, low, high, stretch=(1.0, 1.0), slope=1.0):
    """Noise made of waves between low and high per tile, so it repeats. Mean 0, spread 1."""
    fx, fy = np.meshgrid(np.fft.fftfreq(size) * size * stretch[0], np.fft.rfftfreq(size) * size * stretch[1], indexing="ij")
    f = np.sqrt(fx**2 + fy**2)
    f[0, 0] = 1
    gain = f**-slope / (1 + (low / f) ** 6) / (1 + (f / high) ** 6)
    gain[0, 0] = 0
    x = np.fft.irfft2(np.fft.rfft2(rng.standard_normal((size, size))) * gain, (size, size))
    return x / x.std()


def cells(rng, size, count, stretch=1.0):
    """Distance to the nearest and the second nearest of `count` scattered points, on a repeating tile."""
    places = rng.uniform(0, 1, (count, 2))
    near, second = np.full((size, size), 9.0), np.full((size, size), 9.0)
    which = np.zeros((size, size), dtype=int)
    axis = (np.arange(size) + 0.5) / size
    for index, (x, y) in enumerate(places):
        dx, dy = np.abs(axis - x), np.abs(axis - y)
        d = np.sqrt(np.minimum(dx, 1 - dx)[:, None] ** 2 + (np.minimum(dy, 1 - dy)[None, :] * stretch) ** 2)
        closer = d < near
        second = np.where(closer, near, np.minimum(second, d))
        which[closer] = index
        near = np.minimum(near, d)
    return near * np.sqrt(count), second * np.sqrt(count), which


def step(low, high, x):
    t = np.clip((x - low) / (high - low), 0, 1)
    return t * t * (3 - 2 * t)


def normal_map(height, strength):
    """height in the same unit as a pixel."""
    dx = (np.roll(height, -1, 1) - np.roll(height, 1, 1)) * 0.5 * strength
    dy = (np.roll(height, -1, 0) - np.roll(height, 1, 0)) * 0.5 * strength
    n = np.stack([-dx, -dy, np.ones_like(height)], -1)
    return n / np.sqrt((n**2).sum(-1, keepdims=True)) * 0.5 + 0.5


def pack(light, rough, mask):
    return np.stack([light, rough, mask], -1)


@texture
def T_Stone(rng, size=1024):
    grain = waves(rng, size, 90, 500, slope=0.3)
    lumps = waves(rng, size, 4, 90, slope=1.3)
    near, second, which = cells(rng, size, 26)
    crack = step(0.10, 0.0, second - near + 0.06 * waves(rng, size, 8, 120)) * step(-0.4, 0.8, waves(rng, size, 2, 8))
    pits = step(1.5, 2.4, waves(rng, size, 40, 160, slope=0.5))
    light = 0.5 + 0.055 * grain + 0.065 * lumps - 0.24 * crack - 0.15 * pits + 0.10 * (rng.uniform(-0.5, 0.5, 26)[which])
    height = 2.2 * lumps + 0.8 * grain - 7.0 * crack - 3.5 * pits
    blobs, _, _ = cells(rng, size, 130)
    lichen = 1.0 - np.clip(blobs * 0.75 + 0.22 * waves(rng, size, 10, 200, slope=0.8), 0, 1)
    return {"_M": pack(light, 0.80 + 0.05 * grain, lichen), "_N": normal_map(height, 0.55)}


@texture
def T_Soil(rng, size=1024):
    """Bare earth and mud: crumbs, small stones, cracks."""
    crumbs = waves(rng, size, 30, 260, slope=0.7)
    lumps = waves(rng, size, 3, 30, slope=1.2)
    near, _, which = cells(rng, size, 420)
    stones = step(0.34, 0.22, near) * (rng.uniform(0, 1, 420)[which] < 0.16)
    light = 0.5 + 0.07 * crumbs + 0.07 * lumps + 0.16 * stones
    height = 2.5 * lumps + 1.6 * crumbs + 6.0 * stones * (1 - near**2)
    wet = step(0.2, 1.4, -lumps - 0.35 * crumbs)
    return {"_M": pack(light, 0.88 - 0.25 * stones, wet), "_N": normal_map(height, 0.5)}


@texture
def T_Hide(rng, size=512):
    """Scraped skin: soft creases, pores, scratches."""
    near, second, _ = cells(rng, size, 340, 1.0)
    creases = step(0.20, 0.0, second - near)
    soft = waves(rng, size, 2, 14, slope=1.0)
    pores = waves(rng, size, 60, 220, slope=0.2)
    scratch = step(1.6, 2.8, waves(rng, size, 6, 240, (7.0, 0.8), 0.4))
    worn = creases * step(-0.3, 1.2, waves(rng, size, 2, 9))
    light = 0.5 + 0.07 * soft + 0.045 * pores - 0.05 * worn + 0.10 * scratch
    return {"_M": pack(light, 0.80 + 0.05 * soft, worn), "_N": normal_map(1.3 * soft + 0.6 * pores - 1.1 * worn - 1.0 * scratch, 0.55)}


@texture
def T_Wood(rng, size=512):
    """Bark and dry wood: fibers along the second axis, splits, small knots."""
    fibers = waves(rng, size, 10, 200, (0.13, 1.0), 0.5).T
    rings = waves(rng, size, 3, 30, (0.25, 1.0), 1.0).T
    splits = step(1.5, 2.3, waves(rng, size, 5, 80, (0.10, 1.0), 0.8).T)
    light = 0.5 + 0.075 * fibers + 0.06 * rings - 0.26 * splits
    return {"_M": pack(light, 0.84 + 0.04 * fibers, splits), "_N": normal_map(1.5 * fibers + 1.5 * rings - 5.0 * splits, 0.45)}


@texture
def T_Water(rng, size=512):
    """Small waves crossing each other."""
    ripples = waves(rng, size, 3, 26, (1.0, 1.7), 1.6)
    small = waves(rng, size, 20, 70, slope=1.0)
    return {"_N": normal_map(3.0 * ripples + 0.45 * small, 0.5)}


@texture
def T_Litter(rng, size=1024):
    """The floor of the plain: earth, moss, and thousands of fallen blades, darkest at the bottom. 2.4 m a side."""
    big = 2
    canvas = size * big
    earth = np.array([78, 64, 47.0]) + np.array([26, 21, 14.0]) * waves(rng, size, 3, 120)[..., None] * 0.5
    moss = step(0.3, 1.5, waves(rng, size, 2, 30))[..., None]
    earth = earth * (1 - 0.55 * moss) + np.array([70, 76, 36.0]) * 0.55 * moss
    color = Image.fromarray(np.clip(earth, 0, 255).astype(np.uint8)).resize((canvas, canvas), Image.BICUBIC)
    height = Image.new("L", (canvas, canvas), 30)
    draw, draw_height = ImageDraw.Draw(color), ImageDraw.Draw(height)
    straw, green, dark = np.array([196, 168, 108.0]), np.array([118, 120, 62.0]), np.array([92, 72, 42.0])
    layers = 9500
    for index in range(layers):
        depth = index / layers
        x, y = rng.uniform(0, canvas, 2)
        angle = rng.uniform(0, 2 * np.pi)
        size_px = rng.uniform(0.02, 0.075) * canvas
        bend = rng.normal(0, 0.5)
        kind = rng.uniform()
        base = straw if kind < 0.55 else green if kind < 0.85 else dark
        tone = base * (0.42 + 0.58 * depth) * rng.uniform(0.75, 1.15)
        t = np.linspace(0, 1, 5)
        px, py = x + np.cos(angle + bend * t) * size_px * t, y + np.sin(angle + bend * t) * size_px * t
        width = int(rng.integers(2, 5))
        for ox in (0, -canvas if px.max() > canvas else canvas if px.min() < 0 else None):
            for oy in (0, -canvas if py.max() > canvas else canvas if py.min() < 0 else None):
                if ox is None or oy is None:
                    continue
                line = [(a + ox, b + oy) for a, b in zip(px, py)]
                draw.line(line, fill=tuple(int(v) for v in np.clip(tone, 0, 255)), width=width)
                draw_height.line(line, fill=int(50 + 200 * depth), width=width)
    color = np.asarray(color.resize((size, size), Image.LANCZOS)) / 255.0
    height = np.asarray(height.resize((size, size), Image.LANCZOS)) / 255.0
    return {"": color, "_N": normal_map(height * 9.0, 0.5)}


@texture
def T_Patches(rng, size=512):
    """Large soft patches, to vary the plain so that it never looks like a repeated tile."""
    return {"_M": pack(0.5 + 0.16 * waves(rng, size, 2, 24, slope=1.3), 0.5 + 0.16 * waves(rng, size, 2, 40, slope=1.1), 0.5 + 0.16 * waves(rng, size, 4, 90, slope=1.0))}


@texture
def T_Clouds(rng, size=1024):
    """Red: thin high cloud, combed by the wind. Green: small broken cloud."""
    high = waves(rng, size, 2, 120, (1.0, 3.2), 1.55) + 0.5 * waves(rng, size, 2, 8, slope=1.0)
    low = waves(rng, size, 3, 160, (1.0, 1.35), 1.75)
    return {"_M": pack(step(-0.2, 2.4, high), step(0.25, 1.9, low), step(-1, 1, waves(rng, size, 8, 200, slope=1.2)))}


@texture
def T_Stars(rng, size=2048):
    """The half sphere above, flattened: the middle of the picture is straight up."""
    sky = np.zeros((size, size, 3))
    count = 5200
    z = rng.uniform(0, 1, count)
    turn = rng.uniform(0, 2 * np.pi, count)
    # A brighter river of stars across the sky.
    extra = 5200
    along, off = rng.uniform(0, np.pi, extra), rng.normal(0, 0.13, extra)
    river = np.stack([np.cos(along), np.sin(along) * np.cos(0.9) - off * np.sin(0.9), np.sin(along) * np.sin(0.9) + off * np.cos(0.9)], -1)
    river /= np.sqrt((river**2).sum(1, keepdims=True))
    flat = np.sqrt(1 - z**2)
    everything = np.concatenate([np.stack([flat * np.cos(turn), flat * np.sin(turn), z], -1), river[river[:, 2] > 0]])
    bright = np.concatenate([rng.pareto(1.7, count) * 0.10 + 0.05, rng.pareto(2.6, int((river[:, 2] > 0).sum())) * 0.05 + 0.03])
    warm = rng.uniform(0, 1, len(everything))
    u = (everything[:, 0] / (1 + everything[:, 2]) * 0.5 + 0.5) * (size - 1)
    v = (everything[:, 1] / (1 + everything[:, 2]) * 0.5 + 0.5) * (size - 1)
    for x, y, b, w in zip(u, v, np.minimum(bright, 2.2), warm):
        color = np.array([0.75, 0.86, 1.0]) * (1 - w) + np.array([1.0, 0.88, 0.72]) * w
        r = 0.62 + 0.45 * min(b, 1.5)
        x0, y0 = int(x), int(y)
        for i in range(max(x0 - 3, 0), min(x0 + 4, size)):
            for j in range(max(y0 - 3, 0), min(y0 + 4, size)):
                sky[j, i] += color * b * np.exp(-((i - x) ** 2 + (j - y) ** 2) / (2 * r * r))
    axis = (np.arange(size) + 0.5) / size * 2 - 1
    px, py = np.meshgrid(axis, axis)
    r2 = px**2 + py**2
    direction = np.stack([2 * px, 2 * py, 1 - r2], -1) / (1 + r2)[..., None]
    band = np.abs(direction @ np.array([0, -np.sin(0.9), np.cos(0.9)]))
    dust = 0.75 + 0.35 * waves(rng, size, 3, 90, slope=1.4)
    glow = np.exp(-((band / 0.17) ** 2)) * np.clip(dust, 0, 2) * 0.045
    sky += glow[..., None] * np.array([0.80, 0.86, 1.0])
    return {"": np.clip(sky, 0, 1) ** (1 / 2.2)}


def make_one(job):
    name, folder = job
    made = TEXTURES[name](np.random.default_rng(zlib.crc32(name.encode())))
    for ending, pixels in made.items():
        Image.fromarray((np.clip(pixels, 0, 1) * 255 + 0.5).astype(np.uint8)).save(os.path.join(folder, name + ending + ".png"))
    return name, {ending: pixels.shape for ending, pixels in made.items()}


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("--out", required=True)
    parser.add_argument("--only", nargs="*", default=[])
    options = parser.parse_args()
    os.makedirs(options.out, exist_ok=True)
    names = [name for name in TEXTURES if not options.only or name in options.only]
    with concurrent.futures.ProcessPoolExecutor(max_workers=4) as pool:
        for name, parts in pool.map(make_one, [(name, options.out) for name in names]):
            print(name, parts, flush=True)


if __name__ == "__main__":
    main()
