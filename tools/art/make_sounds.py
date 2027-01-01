#!/usr/bin/env python3
"""Makes every sound of the Era 1 opening from nothing: no recordings, no samples, only numpy.

    python tools/art/make_sounds.py --out Radici/Saved/Art/Sounds [--only step_ hyena_] [--sheet sheet.png]

Each sound is a function below, seeded by its own name, so a sound can be changed without touching the
others and the result is the same on every machine. Loops are built in the frequency domain, where a
buffer has no beginning and no end, so they repeat without a click.

--sheet draws the spectrograms of everything, to check the sounds without listening to them one by one.
"""

import argparse
import concurrent.futures
import os
import sys
import wave
import zlib

import numpy as np

SR = 44100
TAU = 2.0 * np.pi
SOUNDS = {}


def sound(*names, peak=-3.0, loop=False):
    """Registers a function as one or more sounds. A name ending in # makes numbered variants."""

    def register(make):
        for name in names:
            base, _, count = name.partition("#")
            if not count:
                SOUNDS[base] = (make, 0, peak, loop)
            else:
                for index in range(int(count)):
                    SOUNDS["%s%d" % (base, index + 1)] = (make, index, peak, loop)
        return make

    return register


# ---------------------------------------------------------------------------------------------------
# Building blocks
# ---------------------------------------------------------------------------------------------------
def samples(seconds):
    return int(round(seconds * SR))


def clock(n):
    return np.arange(n) / SR


def shape(x, gain):
    """Filters a buffer that wraps around: gain(frequency) is the curve to apply."""
    spectrum = np.fft.rfft(x)
    return np.fft.irfft(spectrum * gain(np.fft.rfftfreq(len(x), 1.0 / SR)), len(x))


def band(low, high, steep=2):
    def gain(f):
        f = np.maximum(f, 1e-3)
        return 1.0 / np.sqrt((1.0 + (low / f) ** (2 * steep)) * (1.0 + (f / high) ** (2 * steep)))

    return gain


def noise(rng, n, low, high, steep=2):
    x = shape(rng.standard_normal(n), band(low, high, steep))
    return x / (np.std(x) + 1e-12)


def swell(rng, n, slowest, fastest, low=0.0, high=1.0, sharp=1.0):
    """A slow random movement between low and high that joins up with itself at the end."""
    t = np.arange(n) / n
    x = sum(rng.uniform(0.5, 1.0) * np.sin(TAU * (c * t + rng.uniform())) for c in range(slowest, fastest + 1))
    x = (x - x.min()) / (x.max() - x.min())
    return low + (high - low) * x**sharp


def strike(n, attack, decay, start=0.0):
    t = clock(n) - start
    rise = np.clip(t / max(attack, 1e-4), 0.0, 1.0)
    return np.where(t >= 0.0, rise * np.exp(-np.maximum(t - attack, 0.0) / decay), 0.0)


def curve(n, points, smooth=True):
    """A line through (second, value) points."""
    times, values = zip(*points)
    x = np.interp(clock(n), times, values)
    if smooth:
        width = max(3, int(0.012 * SR))
        padded = np.concatenate([np.full(width, x[0]), x, np.full(width, x[-1])])
        x = np.convolve(padded, np.ones(width) / width, "same")[width:-width]
    return x


def add(into, x, at, gain=1.0, wrap=False):
    """Mixes x into a buffer from sample `at`. With wrap the tail comes back in at the start."""
    at = int(at)
    if wrap:
        index = (at + np.arange(len(x))) % len(into)
        np.add.at(into, index, (x * gain).astype(into.dtype))
        return
    end = min(len(into), at + len(x))
    if end > at >= 0:
        into[at:end] += x[: end - at] * gain


def pan(x, side):
    """Mono to stereo, -1 left to 1 right, with the tiny delay that tells the ear where it is."""
    angle = (side + 1.0) * np.pi / 4.0
    delay = int(abs(side) * 0.0005 * SR)
    left, right = x * np.cos(angle), x * np.sin(angle)
    if side > 0:
        left = np.roll(left, delay)
    else:
        right = np.roll(right, delay)
    return np.stack([left, right], 1)


def ring(rng, n, modes, decay, scatter=0.04):
    """Something hard that is hit: a few pure tones dying away at different speeds."""
    t = clock(n)
    out = np.zeros(n)
    for index, mode in enumerate(modes):
        f = mode * (1.0 + rng.uniform(-scatter, scatter))
        out += np.sin(TAU * f * t + rng.uniform(0, TAU)) * np.exp(-t / (decay / (1.0 + 0.6 * index))) / (1.0 + 0.5 * index)
    return out


def grains(rng, n, count, start, end, low, high, size=(0.002, 0.012), power=2.0):
    """Many tiny clicks and scrapes: dry grass, soil, leaves."""
    out = np.zeros(n)
    for _ in range(count):
        length = samples(rng.uniform(*size))
        f = low * (high / low) ** rng.uniform()
        t = clock(length)
        grain = np.sin(TAU * f * t + rng.uniform(0, TAU)) * rng.standard_normal(length) * np.hanning(length)
        add(out, grain, samples(rng.uniform(start, end)), rng.uniform() ** power)
    return out


def bubble(rng, f, length, rise=0.35):
    t = clock(samples(length))
    sweep = f * (1.0 + rise * t / length)
    return np.sin(TAU * np.cumsum(sweep) / SR) * np.exp(-t / (length * 0.28)) * np.clip(t / 0.0012, 0, 1)


def room(x, seconds, mix, dark=2600.0, seed=7):
    """Open-air echo: a tail of noise, darker and wider than the sound."""
    rng = np.random.default_rng(seed)
    n = samples(seconds)
    if x.ndim == 1:
        x = np.stack([x, x], 1)
    total = len(x) + n
    size = 1 << int(np.ceil(np.log2(total)))
    out = np.zeros((total, 2))
    for side in (0, 1):
        tail = rng.standard_normal(n) * np.exp(-clock(n) / (seconds * 0.22)) * np.clip(clock(n) / 0.02, 0, 1)
        tail = shape(tail, band(120.0, dark))
        tail /= np.sqrt(np.sum(tail**2)) + 1e-12
        wet = np.fft.irfft(np.fft.rfft(x[:, side], size) * np.fft.rfft(tail, size), size)[:total]
        out[:, side] = wet * mix
        out[: len(x), side] += x[:, side] * (1.0 - 0.5 * mix)
    return out


def fold(x, n):
    """Folds the tail of a loop back onto its start."""
    out = x[:n].copy()
    rest = x[n:]
    while len(rest):
        out[: min(n, len(rest))] += rest[:n]
        rest = rest[n:]
    return out


def far(x, dark=1800.0):
    return shape(x, band(140.0, dark, 1))


# Vowels as (frequency, width, loudness) of the throat's resonances.
VOWELS = {
    "m": ((270, 90, 1.0), (1050, 250, 0.05), (2200, 300, 0.02)),
    "u": ((330, 90, 1.0), (760, 120, 0.25), (2300, 250, 0.03)),
    "o": ((470, 100, 1.0), (830, 120, 0.45), (2500, 250, 0.05)),
    "a": ((780, 130, 1.0), (1250, 160, 0.60), (2700, 260, 0.16)),
    "e": ((520, 110, 1.0), (1850, 200, 0.35), (2600, 260, 0.18)),
}


def voice(rng, pitch, loud, vowels, breath=0.06, vibrato=0.006, size=1.0, rough=0.0, tilt=1.25):
    """A voice without words. pitch and loud are curves, vowels is a list of (second, name)."""
    n = len(pitch)
    t = clock(n)
    wander = shape(rng.standard_normal(n), band(0.5, 5.0, 1))
    wander /= np.std(wander) + 1e-12
    f0 = pitch * (1.0 + vibrato * np.sin(TAU * 5.3 * t + rng.uniform(0, TAU)) + 0.005 * wander)
    phase = TAU * np.cumsum(f0) / SR
    if rough > 0.0:
        loud = loud * (1.0 - rough * (0.5 + 0.5 * np.sin(phase * 0.5)))
    tracks = [np.interp(t, [v[0] for v in vowels], [VOWELS[v[1]][i][j] for v in vowels]) for i in range(3) for j in range(3)]

    def throat(f):
        total = np.zeros_like(f)
        for i in range(3):
            center, width, gain = tracks[3 * i] * size, tracks[3 * i + 1] * size, tracks[3 * i + 2]
            total += gain / (1.0 + ((f - center) / width) ** 2)
        return total

    out = np.zeros(n)
    top = int(min(60, 9000.0 / max(np.min(pitch), 60.0)))
    for k in range(1, top + 1):
        f = f0 * k
        out += np.where(f < 9500.0, throat(f), 0.0) * np.sin(phase * k) / k**tilt
    air = np.zeros(n)
    for center in (600.0, 1400.0, 2800.0, 5200.0):
        air += noise(rng, n, center * 0.7, center * 1.4, 1) * throat(np.full(n, center)) * 0.5
    air += noise(rng, n, 2500.0, 8000.0, 1) * 0.10
    return (out + breath * air) * loud


def flute(rng, f, length, loud=1.0, slide=0.0):
    """A bone flute: nearly a pure tone, a breath across the edge, a late vibrato."""
    n = samples(length)
    t = clock(n)
    shake = 0.007 * np.clip((t - 0.35) / 0.6, 0, 1) * np.sin(TAU * 4.7 * t + rng.uniform(0, TAU))
    pitch = f * (1.0 + shake - 0.03 * np.exp(-t / 0.035) + slide * np.clip(t / length, 0, 1))
    phase = TAU * np.cumsum(pitch) / SR
    body = np.sin(phase) + 0.20 * np.sin(2 * phase) + 0.09 * np.sin(3 * phase) + 0.02 * np.sin(4 * phase)
    air = noise(rng, n, f * 0.8, f * 3.2, 1) * (0.05 + 0.30 * np.exp(-t / 0.05))
    shade = np.clip(t / 0.06, 0, 1) * np.clip((length - t) / min(0.25, length * 0.4), 0, 1)
    return (body + air) * shade * loud


def drum(rng, f=78.0, decay=0.42, skin=0.25):
    n = samples(1.6)
    t = clock(n)
    sweep = f * (1.0 + 0.7 * np.exp(-t / 0.03))
    tone = np.sin(TAU * np.cumsum(sweep) / SR) * np.exp(-t / decay)
    return (tone + skin * noise(rng, n, 180, 1300, 1) * np.exp(-t / 0.035)) * np.clip(t / 0.002, 0, 1)


# ---------------------------------------------------------------------------------------------------
# The world: loops
# ---------------------------------------------------------------------------------------------------
def wind(rng, seconds, layers, whistles=()):
    n = samples(seconds)
    out = np.zeros((n, 2))
    for low, high, gain, slowest, fastest, sharp in layers:
        move = swell(rng, n, slowest, fastest, 0.18, 1.0, sharp)
        for side in (0, 1):
            out[:, side] += noise(rng, n, low, high) * np.roll(move, side * samples(0.35)) * gain
    for f, gain in whistles:
        move = swell(rng, n, 1, 5, 0.0, 1.0, 3.0)
        side = rng.uniform(-0.6, 0.6)
        out += pan(noise(rng, n, f * 0.96, f * 1.05, 4) * move * gain, side)
    return out


@sound("amb_wind_day", peak=-8.0, loop=True)
def _(rng, index):
    return wind(rng, 22.0, [(50, 210, 0.9, 1, 4, 1.2), (210, 620, 0.55, 1, 7, 1.6), (620, 1900, 0.22, 2, 9, 1.8), (1900, 6500, 0.07, 3, 14, 2.2)])


@sound("amb_wind_night", peak=-8.0, loop=True)
def _(rng, index):
    return wind(rng, 22.0, [(40, 160, 1.1, 1, 3, 1.3), (160, 520, 0.75, 1, 6, 2.0), (520, 1500, 0.20, 2, 8, 2.4), (2400, 7000, 0.04, 3, 15, 2.5)],
                [(410, 0.16), (545, 0.12), (730, 0.07)])


@sound("amb_reeds", peak=-8.0, loop=True)
def _(rng, index):
    n = samples(14.0)
    out = np.zeros((n, 2))
    gusts = swell(rng, n, 2, 8, 0.10, 1.0, 1.6)
    for side in (0, 1):
        out[:, side] = noise(rng, n, 1700, 7000, 1) * np.roll(gusts, side * samples(0.2)) * 0.5
        out[:, side] += noise(rng, n, 500, 1500) * np.roll(gusts, side * samples(0.25)) * 0.22
    for _ in range(330):  # stems knocking on stems
        at = rng.integers(n)
        if rng.uniform() < gusts[at]:
            click = ring(rng, samples(0.03), [rng.uniform(900, 2600), rng.uniform(2800, 5200)], 0.006)
            stereo = pan(click, rng.uniform(-0.9, 0.9)) * rng.uniform(0.1, 0.9)
            add(out[:, 0], stereo[:, 0], at, wrap=True)
            add(out[:, 1], stereo[:, 1], at, wrap=True)
    return out


@sound("amb_water", peak=-6.0, loop=True)
def _(rng, index):
    n = samples(12.0)
    out = noise(rng, n, 350, 1500, 1) * swell(rng, n, 8, 34, 0.5, 1.0) * 0.22
    out += noise(rng, n, 2200, 7000, 1) * swell(rng, n, 10, 50, 0.3, 1.0) * 0.07
    for _ in range(1500):
        f = 380.0 * (3600.0 / 380.0) ** rng.beta(1.6, 2.2)
        add(out, bubble(rng, f, rng.uniform(0.012, 0.07)), rng.integers(n), rng.uniform() ** 2.5 * (900.0 / f) ** 0.35, wrap=True)
    return out


def cricket(rng, n, f, rate, pulses):
    t = clock(samples(0.018))
    tick = np.sin(TAU * f * t) * np.hanning(len(t))
    song = np.zeros(n)
    at = 0.0
    while at < n / SR - 1.0:
        for k in range(pulses):
            add(song, tick, samples(at + k * 0.028), 0.6 + 0.4 * np.sin(np.pi * (k + 1) / (pulses + 1)))
        at += 1.0 / rate * rng.uniform(0.9, 1.15)
    return song


@sound("amb_crickets", peak=-12.0, loop=True)
def _(rng, index):
    n = samples(16.0)
    out = np.zeros((n, 2))
    for f, rate, pulses, side, gain in ((4150, 1.3, 3, -0.7, 0.9), (4480, 1.05, 4, 0.6, 0.6), (3900, 0.8, 3, 0.1, 0.35), (4700, 1.6, 2, -0.2, 0.2)):
        out += pan(cricket(rng, n, f, rate, pulses) * swell(rng, n, 1, 3, 0.2, 1.0), side) * gain
    return fold(room(out, 0.9, 0.35, 5000.0), n)


def chirp(rng, notes):
    """A bird's phrase: (start Hz, end Hz, length, gap after)."""
    parts = []
    for start, end, length, gap in notes:
        n = samples(length)
        t = clock(n)
        sweep = start + (end - start) * (t / length) ** 0.8
        tone = np.sin(TAU * np.cumsum(sweep) / SR + 1.6 * np.sin(TAU * 31.0 * t))
        parts += [tone * np.sin(np.pi * np.clip(t / length, 0, 1)) ** 0.7, np.zeros(samples(gap))]
    return np.concatenate(parts)


@sound("amb_birds", peak=-10.0, loop=True)
def _(rng, index):
    n = samples(30.0)
    out = np.zeros((n, 2))
    lark = lambda: chirp(rng, [(rng.uniform(2600, 4200), rng.uniform(2800, 5200), rng.uniform(0.04, 0.09), rng.uniform(0.015, 0.05)) for _ in range(rng.integers(9, 22))])
    plover = lambda: chirp(rng, [(1900, 2500, 0.22, 0.10), (2400, 1900, 0.30, 0.0)])
    crow = lambda: voice(rng, curve(samples(0.34), [(0, 520), (0.1, 610), (0.34, 470)]), strike(samples(0.34), 0.03, 0.2), [(0, "a")], 0.7, 0.0, 1.5, 0.6)
    for make, count, gain in ((lark, 9, 0.30), (plover, 6, 0.45), (crow, 4, 0.5)):
        for _ in range(count):
            song = make()
            song = far(np.concatenate([song, np.zeros(samples(0.05))]), 5200.0) * gain * rng.uniform(0.25, 1.0)
            stereo = pan(song, rng.uniform(-0.9, 0.9))
            at = rng.integers(n)
            add(out[:, 0], stereo[:, 0], at, wrap=True)
            add(out[:, 1], stereo[:, 1], at, wrap=True)
    return fold(room(out, 1.8, 0.55, 4200.0), n)


@sound("amb_band", peak=-9.0, loop=True)
def _(rng, index):
    """People a little way off: hums, clicks of the tongue, half-laughs. No words, they have none yet."""
    n = samples(18.0)
    out = np.zeros((n, 2))
    for _ in range(17):
        low = rng.uniform() < 0.5
        f = rng.uniform(105, 150) if low else rng.uniform(190, 270)
        length = rng.uniform(0.3, 0.9)
        m = samples(length)
        pitch = curve(m, [(0, f), (length * 0.4, f * rng.uniform(1.05, 1.3)), (length, f * rng.uniform(0.8, 0.95))])
        names = rng.choice(["m", "o", "u", "a", "e"], 2)
        line = voice(rng, pitch, np.sin(np.pi * np.linspace(0, 1, m)) ** 0.8, [(0, names[0]), (length, names[1])], 0.10, size=1.0 if low else 1.15)
        stereo = pan(far(line, 1500.0) * rng.uniform(0.3, 1.0), rng.uniform(-0.6, 0.6))
        at = rng.integers(n)
        add(out[:, 0], stereo[:, 0], at, wrap=True)
        add(out[:, 1], stereo[:, 1], at, wrap=True)
    for _ in range(12):
        click = ring(rng, samples(0.05), [1150, 2500], 0.007) * 0.5
        at = rng.integers(n)
        for k in range(rng.integers(1, 4)):
            add(out[:, rng.integers(2)], click, at + k * samples(rng.uniform(0.11, 0.16)), wrap=True)
    return fold(room(out, 1.2, 0.5, 1900.0), n)


@sound("amb_shiver", peak=-9.0, loop=True)
def _(rng, index):
    """Breath through closed teeth, for when the cold gets close."""
    n = samples(6.0)
    t = np.arange(n) / SR
    breath = np.clip(np.sin(TAU * t / 2.0), 0, 1) ** 0.8 + 0.6 * np.clip(-np.sin(TAU * t / 2.0), 0, 1) ** 1.3
    shake = 0.6 + 0.4 * np.sin(TAU * 11.0 * t + 1.5 * np.sin(TAU * t))
    return (noise(rng, n, 900, 3800, 1) + 0.5 * noise(rng, n, 300, 900)) * breath * shake


@sound("amb_heart", peak=-4.0, loop=True)
def _(rng, index):
    n = samples(4.0)
    out = np.zeros(n)
    for beat in range(4):
        for at, gain, f in ((0.0, 1.0, 54.0), (0.23, 0.7, 62.0)):
            add(out, drum(rng, f, 0.075, 0.05), samples(beat + at), gain, wrap=True)
    return out


# ---------------------------------------------------------------------------------------------------
# The body: steps, breath, hands
# ---------------------------------------------------------------------------------------------------
def step(rng, thud, rustle, crunch, low=1500, high=7000, length=0.42):
    n = samples(length)
    t = clock(n)
    heel, toe = 0.012, rng.uniform(0.10, 0.14)
    out = np.sin(TAU * np.cumsum(rng.uniform(62, 78) * (1 + 0.8 * np.exp(-t / 0.018))) / SR) * strike(n, 0.004, 0.045, heel) * thud
    press = strike(n, 0.018, 0.05, heel) + 0.75 * strike(n, 0.03, 0.065, toe)
    out += noise(rng, n, low, high, 1) * press * rustle
    out += grains(rng, n, int(crunch * 70), heel, toe + 0.14, low * 0.7, high * 0.9) * 0.55 * min(crunch, 1.0)
    return out


@sound("step_grass_#4", peak=-7.0)
def _(rng, index):
    return step(rng, 0.55, 0.26, 1.0)


@sound("step_earth_#4", peak=-7.0)
def _(rng, index):
    return step(rng, 0.9, 0.12, 0.6, 700, 3800)


@sound("step_mud_#4", peak=-6.0)
def _(rng, index):
    n = samples(0.55)
    out = step(rng, 0.8, 0.10, 0.1, 250, 1100, 0.55)
    suck = noise(rng, n, 380, 1300, 1) * strike(n, 0.07, 0.05, rng.uniform(0.20, 0.27)) * 0.45
    for _ in range(9):
        add(out, bubble(rng, rng.uniform(260, 900), rng.uniform(0.02, 0.05), 0.9), samples(rng.uniform(0.05, 0.36)), rng.uniform(0.1, 0.5))
    return out + suck


@sound("step_water_#3", peak=-6.0)
def _(rng, index):
    n = samples(0.8)
    out = step(rng, 0.5, 0.35, 0.0, 500, 5000, 0.8)
    for _ in range(38):
        add(out, bubble(rng, rng.uniform(450, 2600), rng.uniform(0.015, 0.06)), samples(rng.uniform(0.03, 0.5) ** 1.2), rng.uniform() ** 2 * 0.7)
    return out


@sound("body_rustle_#3", peak=-10.0)
def _(rng, index):
    """Hide against hide: crouching, kneeling, reaching."""
    n = samples(0.6)
    move = strike(n, 0.06, 0.09, 0.02) + 0.7 * strike(n, 0.05, 0.10, rng.uniform(0.2, 0.3))
    return noise(rng, n, 280, 2400, 1) * move + grains(rng, n, 50, 0.02, 0.42, 900, 4200) * 0.35


@sound("breath_slow", peak=-9.0)
def _(rng, index):
    n = samples(4.6)
    draw = curve(n, [(0, 0), (0.7, 0.75), (1.5, 0.15), (1.8, 0), (4.6, 0)])
    out = curve(n, [(0, 0), (1.95, 0), (2.5, 0.9), (3.7, 0.25), (4.5, 0), (4.6, 0)])
    return noise(rng, n, 1100, 4200, 1) * draw * 0.5 + noise(rng, n, 380, 1900, 1) * out


@sound("breath_effort", peak=-7.0)
def _(rng, index):
    n = samples(1.5)
    grunt = voice(rng, curve(n, [(0, 118), (0.25, 138), (0.8, 104), (1.5, 96)]), strike(n, 0.05, 0.28, 0.25), [(0, "u"), (0.6, "m")], 0.5, 0.0)
    return grunt * 1.2 + noise(rng, n, 600, 3200, 1) * (strike(n, 0.14, 0.05, 0.02) * 0.5 + strike(n, 0.10, 0.25, 0.75) * 0.7)


@sound("hand_soil", peak=-8.0)
def _(rng, index):
    n = samples(1.6)
    press = swell(rng, n, 1, 5, 0.1, 1.0) * np.sin(np.pi * np.linspace(0, 1, n))
    return noise(rng, n, 220, 1400, 1) * press * 0.5 + grains(rng, n, 190, 0.1, 1.45, 500, 3600) * 0.7


@sound("take_berry_#3", peak=-8.0)
def _(rng, index):
    n = samples(0.5)
    out = grains(rng, n, 45, 0.0, 0.3, 1500, 6500) * 0.4 + noise(rng, n, 1800, 7000, 1) * strike(n, 0.04, 0.08) * 0.14
    add(out, bubble(rng, rng.uniform(480, 760), 0.03, 0.8), samples(0.12), 0.9)
    return out


@sound("take_branch_#3", peak=-4.0)
def _(rng, index):
    n = samples(0.7)
    out = np.zeros(n)
    at = 0.03
    for k in range(rng.integers(3, 6)):
        add(out, ring(rng, samples(0.12), [720, 1180, 1950, 3100, 4600], 0.011, 0.15), samples(at), 1.0 if k == 1 else rng.uniform(0.2, 0.6))
        at += rng.uniform(0.006, 0.035)
    out += noise(rng, n, 1300, 9000, 1) * strike(n, 0.001, 0.016, 0.04) * 0.9
    out += np.sin(TAU * 165 * clock(n)) * strike(n, 0.002, 0.03, 0.04) * 0.5
    return out + grains(rng, n, 30, 0.1, 0.5, 900, 4500) * 0.18


@sound("take_grass_#3", peak=-7.0)
def _(rng, index):
    n = samples(0.75)
    tear = curve(n, [(0, 0), (0.16, 0.35), (0.34, 1.0), (0.42, 0.25), (0.75, 0)])
    return noise(rng, n, 1900, 8500, 1) * tear * 0.5 + grains(rng, n, 170, 0.05, 0.48, 1700, 7500) * 0.75


@sound("take_root_#2", peak=-6.0)
def _(rng, index):
    n = samples(1.1)
    out = noise(rng, n, 180, 1100, 1) * curve(n, [(0, 0), (0.3, 0.5), (0.62, 1.0), (0.7, 0.2), (1.1, 0)]) * 0.5
    out += grains(rng, n, 150, 0.05, 0.9, 350, 2600) * 0.8
    add(out, ring(rng, samples(0.2), [210, 480, 900], 0.02, 0.1), samples(0.64), 0.8)
    return out


@sound("take_mussel_#2", peak=-5.0)
def _(rng, index):
    n = samples(0.6)
    out = np.zeros(n)
    for at, gain in ((0.03, 0.7), (0.03 + rng.uniform(0.07, 0.11), 1.0), (0.27, 0.35)):
        add(out, ring(rng, samples(0.08), [2250, 3580, 5200, 7100], 0.007, 0.08), samples(at), gain)
    for _ in range(10):
        add(out, bubble(rng, rng.uniform(700, 2400), 0.03), samples(rng.uniform(0.0, 0.4)), rng.uniform(0.05, 0.3))
    return out


@sound("take_stick", peak=-5.0)
def _(rng, index):
    n = samples(0.6)
    out = np.zeros(n)
    add(out, ring(rng, samples(0.25), [340, 860, 1490, 2380], 0.035), samples(0.05), 0.8)
    add(out, ring(rng, samples(0.25), [360, 910, 1530, 2450], 0.030), samples(0.21), 0.5)
    return out + grains(rng, n, 45, 0.0, 0.4, 600, 3000) * 0.3


@sound("take_small", peak=-10.0)
def _(rng, index):
    n = samples(0.5)
    return grains(rng, n, 60, 0.02, 0.32, 1500, 6000) * 0.7 + noise(rng, n, 1500, 5000, 1) * strike(n, 0.05, 0.08, 0.03) * 0.15


@sound("drink", peak=-6.0)
def _(rng, index):
    n = samples(2.6)
    out = np.zeros(n)
    for _ in range(150):
        add(out, bubble(rng, rng.uniform(420, 2400), rng.uniform(0.015, 0.07)), samples(abs(rng.normal(0.35, 0.28))), rng.uniform() ** 2 * 0.6)
    for at in (1.25, 1.95):
        m = samples(0.24)
        gulp = voice(rng, curve(m, [(0, 150), (0.08, 92), (0.24, 125)]), strike(m, 0.03, 0.05), [(0, "u")], 0.25, 0.0)
        add(out, gulp, samples(at), 0.9)
        add(out, bubble(rng, 300, 0.07, 1.4), samples(at + 0.03), 0.7)
    return out


@sound("place_stone_#2", peak=-7.0)
def _(rng, index):
    n = samples(0.5)
    out = ring(rng, n, [880, 1720, 2650, 4200], 0.018, 0.06) * strike(n, 0.0008, 0.2, 0.02)
    return out + np.sin(TAU * 130 * clock(n)) * strike(n, 0.002, 0.03, 0.02) + grains(rng, n, 30, 0.02, 0.3, 900, 4000) * 0.3


@sound("build_wall_#3", peak=-5.0)
def _(rng, index):
    """Branches pushed between branches: wood on wood, a creak, leaves settling."""
    n = samples(1.3)
    out = grains(rng, n, 150, 0.05, 1.1, 1200, 6500) * 0.45
    for at in (0.05, rng.uniform(0.3, 0.45), rng.uniform(0.65, 0.8)):
        add(out, ring(rng, samples(0.3), [290, 640, 1210, 2050], 0.03, 0.12), samples(at), rng.uniform(0.5, 1.0))
    m = samples(0.5)
    creak = np.sign(np.sin(TAU * np.cumsum(curve(m, [(0, 38), (0.5, rng.uniform(55, 80))])) / SR))
    creak = shape(np.diff(creak, prepend=0.0), band(450, 1900)) * np.sin(np.pi * np.linspace(0, 1, m))
    add(out, creak, samples(0.5), 1.6)
    return out


@sound("close_hollow", peak=-4.0)
def _(rng, index):
    n = samples(2.4)
    out = np.zeros(n)
    for k in range(6):
        add(out, ring(rng, samples(0.3), [240, 560, 1050, 1900], 0.035, 0.15), samples(0.1 + k * 0.26 + rng.uniform(0, 0.08)), rng.uniform(0.4, 1.0))
    return out + grains(rng, n, 420, 0.05, 2.1, 1100, 6500) * 0.5


# ---------------------------------------------------------------------------------------------------
# Animals
# ---------------------------------------------------------------------------------------------------
def hyena(rng, points, loud, vowels, breath=0.15, rough=0.25, size=0.9):
    n = samples(points[-1][0])
    return voice(rng, curve(n, points), curve(n, loud), vowels, breath, 0.004, size, rough, 0.95)


@sound("hyena_whoop_#3", peak=-4.0)
def _(rng, index):
    base = rng.uniform(230, 290)
    calls = []
    for k in range(rng.integers(2, 4)):
        top = base * rng.uniform(2.6, 3.3)
        length = rng.uniform(0.85, 1.15)
        calls.append(hyena(rng, [(0, base), (length * 0.45, base * 1.08), (length * 0.93, top), (length, top * 0.8)],
                           [(0, 0), (0.08, 0.55), (length * 0.85, 1.0), (length, 0)], [(0, "u"), (length, "o")]))
        calls.append(np.zeros(samples(rng.uniform(0.25, 0.5))))
    return room(far(np.concatenate(calls), 2600.0), 2.2, 0.75, 1700.0)


@sound("hyena_giggle_#2", peak=-4.0)
def _(rng, index):
    parts = []
    for k in range(rng.integers(8, 12)):
        f = rng.uniform(560, 820)
        length = rng.uniform(0.07, 0.12)
        parts.append(hyena(rng, [(0, f * 0.85), (length * 0.4, f * 1.25), (length, f * 0.8)], [(0, 0), (length * 0.3, 1), (length, 0)], [(0, "e")], 0.3, 0.45) * rng.uniform(0.5, 1.0))
        parts.append(np.zeros(samples(rng.uniform(0.02, 0.07))))
    return room(far(np.concatenate(parts), 3600.0), 1.6, 0.5, 2200.0)


@sound("hyena_growl_#2", peak=-4.0)
def _(rng, index):
    f = rng.uniform(62, 78)
    x = hyena(rng, [(0, f), (0.6, f * 1.18), (1.9, f * 0.85)], [(0, 0), (0.25, 0.9), (1.2, 1.0), (1.9, 0)], [(0, "o"), (1.0, "a"), (1.9, "u")], 0.5, 0.75, 0.75)
    return x * (0.75 + 0.25 * np.sin(TAU * 23.0 * clock(len(x))))


@sound("hyena_yelp_#2", peak=-4.0)
def _(rng, index):
    parts = []
    for k in range(3):
        f = rng.uniform(820, 1000) * (1 - 0.08 * k)
        parts += [hyena(rng, [(0, f), (0.06, f * 1.25), (0.24, f * 0.55)], [(0, 0), (0.03, 1), (0.24, 0)], [(0, "a"), (0.24, "e")], 0.2, 0.2), np.zeros(samples(rng.uniform(0.06, 0.16)))]
    return room(far(np.concatenate(parts), 4200.0), 1.8, 0.45, 2300.0)


@sound("hyena_bite", peak=-3.0)
def _(rng, index):
    n = samples(1.0)
    out = np.zeros(n)
    add(out, hyena(rng, [(0, 120), (0.15, 190), (0.6, 80)], [(0, 0), (0.05, 1), (0.6, 0)], [(0, "a")], 0.8, 0.7, 0.8), 0)
    add(out, ring(rng, samples(0.06), [1300, 2700, 4300], 0.006), samples(0.12), 0.8)
    add(out, drum(rng, 60, 0.12, 0.3), samples(0.13), 1.2)
    return out


@sound("birds_take_off", peak=-7.0)
def _(rng, index):
    n = samples(2.6)
    out = np.zeros(n)
    for _ in range(6):
        at, rate = rng.uniform(0, 0.5), rng.uniform(9, 13)
        for k in range(14):
            m = samples(0.07)
            add(out, noise(rng, m, 300, 2600, 1) * np.hanning(m), samples(at + k / rate), rng.uniform(0.3, 0.8) * np.exp(-k / 7.0))
    return room(out, 0.8, 0.25, 4000.0)


@sound("bird_feed_#2", peak=-10.0)
def _(rng, index):
    notes = [(rng.uniform(3000, 4200), rng.uniform(3400, 5000), rng.uniform(0.03, 0.06), rng.uniform(0.03, 0.12)) for _ in range(5)]
    return room(chirp(rng, notes), 0.6, 0.25, 6000.0)


# ---------------------------------------------------------------------------------------------------
# People. Hums, laughs, barks and calls: nobody has words yet.
# ---------------------------------------------------------------------------------------------------
@sound("voice_hollo_hum", peak=-8.0, loop=True)
def _(rng, index):
    """The boy in the reeds hums to keep the dark away. Small, close, slightly out of tune."""
    notes = [(392, 0.9), (440, 0.55), (392, 0.55), (330, 1.2), (0, 0.5), (349, 0.6), (392, 0.6), (330, 0.55), (294, 1.5), (0, 1.3)]
    n = samples(sum(length for _, length in notes))
    points, loud, at = [], [(0.0, 0.0)], 0.0
    for f, length in notes:
        if f:
            f *= rng.uniform(0.985, 1.012)
            points += [(at + 0.07, f), (at + length - 0.04, f * 0.995)]
            loud += [(at + 0.10, 0.9), (at + length * 0.6, 0.75), (at + length - 0.03, 0.35)]
        else:
            loud += [(at + 0.10, 0.0), (at + length - 0.02, 0.0)]
        at += length
    loud.append((at, 0.0))
    return voice(rng, curve(n, points), curve(n, loud), [(0, "m")], 0.05, 0.010, 1.25, 0.0, 1.5)


@sound("voice_hollo_small_#2", peak=-9.0)
def _(rng, index):
    length = 0.7
    pitch = curve(samples(length), [(0, 340), (0.2, 430 if index else 380), (length, 300)])
    return voice(rng, pitch, strike(len(pitch), 0.08, 0.22), [(0, "m"), (0.3, "e" if index else "u"), (length, "m")], 0.12, 0.01, 1.25, 0.0, 1.4)


@sound("voice_hollo_sniff", peak=-10.0)
def _(rng, index):
    n = samples(0.9)
    return noise(rng, n, 1500, 6000, 1) * (strike(n, 0.10, 0.03, 0.05) + 0.8 * strike(n, 0.08, 0.03, 0.36))


@sound("voice_child_laugh_#2", peak=-7.0)
def _(rng, index):
    parts = []
    for k in range(5):
        f = (520 - 22 * k) * rng.uniform(0.95, 1.05)
        parts += [voice(rng, curve(samples(0.13), [(0, f * 0.9), (0.04, f * 1.1), (0.13, f * 0.85)]), strike(samples(0.13), 0.02, 0.05), [(0, "e"), (0.13, "a")], 0.35, 0.0, 1.25, 0.0, 1.3), np.zeros(samples(rng.uniform(0.03, 0.07)))]
    return room(np.concatenate(parts), 0.9, 0.3, 3500.0)


@sound("voice_woman_bark", peak=-4.0)
def _(rng, index):
    n = samples(0.34)
    x = voice(rng, curve(n, [(0, 300), (0.05, 400), (0.34, 250)]), strike(n, 0.012, 0.09), [(0, "a"), (0.3, "o")], 0.35, 0.0, 1.12, 0.2, 0.95)
    return room(x, 1.6, 0.4, 2400.0)


@sound("voice_oru_#3", peak=-8.0)
def _(rng, index):
    """Oru: an old woman's low hum. She says everything with it: wait, good, come."""
    shapes = ([(0, 176), (0.25, 190), (0.9, 150)], [(0, 168), (0.3, 168), (0.6, 226)], [(0, 196), (0.5, 160), (1.1, 142)])
    points = shapes[index]
    n = samples(points[-1][0])
    return voice(rng, curve(n, points), np.sin(np.pi * np.linspace(0, 1, n)) ** 0.6, [(0, "m"), (points[-1][0] * 0.5, "o"), (points[-1][0], "m")], 0.16, 0.008, 1.05, 0.12, 1.3)


@sound("voice_man_#2", peak=-8.0)
def _(rng, index):
    n = samples(0.55)
    return voice(rng, curve(n, [(0, 112), (0.15, 136 if index else 124), (0.55, 92)]), strike(n, 0.05, 0.18), [(0, "u" if index else "o"), (0.55, "m")], 0.2, 0.0, 0.95, 0.15, 1.2)


@sound("voice_band_call_#2", peak=-6.0)
def _(rng, index):
    """Dusk, far away: they are calling a child home."""
    parts = []
    for f in ((262, 330, 247) if index == 0 else (220, 277, 208)):
        length = 0.9 if f != 330 and f != 277 else 1.5
        n = samples(length)
        parts.append(voice(rng, curve(n, [(0, f * 0.94), (0.15, f), (length * 0.8, f * 1.01), (length, f * 0.86)]), np.sin(np.pi * np.linspace(0, 1, n)) ** 0.5, [(0, "u"), (length * 0.3, "o"), (length, "o")], 0.14, 0.012, 1.1, 0.0, 1.1))
    return room(far(np.concatenate(parts), 1700.0), 2.8, 0.85, 1400.0)


# ---------------------------------------------------------------------------------------------------
# Things that happen, and the little music there is: bone flute, hide drum, a held voice
# ---------------------------------------------------------------------------------------------------
@sound("gust", peak=-3.0)
def _(rng, index):
    """The gust that breaks the wall in the second mission."""
    n = samples(5.0)
    push = curve(n, [(0, 0), (1.3, 0.55), (1.9, 1.0), (2.5, 0.8), (3.4, 0.35), (5.0, 0)])
    out = np.zeros((n, 2))
    for side in (0, 1):
        out[:, side] = (noise(rng, n, 60, 420) + 0.5 * noise(rng, n, 420, 1900) * push + 0.2 * noise(rng, n, 1900, 7000) * push**2) * push
    crash = np.zeros(n)
    for k in range(9):
        add(crash, ring(rng, samples(0.3), [260, 600, 1150, 2100], 0.03, 0.2), samples(1.85 + abs(rng.normal(0, 0.28))), rng.uniform(0.6, 1.6))
    return out + pan(crash + grains(rng, n, 300, 1.7, 3.0, 1000, 6000) * 1.2, 0.1)


@sound("watcher", peak=-6.0)
def _(rng, index):
    """Something is there. The wind stops; two tones too low and too steady to be an animal."""
    n = samples(8.0)
    t = clock(n)
    shade = np.sin(np.pi * np.clip(t / 8.0, 0, 1)) ** 1.5
    low = np.sin(TAU * 41.2 * t) + 0.8 * np.sin(TAU * 43.1 * t) + 0.35 * np.sin(TAU * 82.9 * t + 2 * np.sin(TAU * 0.13 * t))
    high = np.sin(TAU * (1244.0 + 3.0 * np.sin(TAU * 0.21 * t)) * t / 1.0) * 0.018 * np.sin(np.pi * np.clip(t / 8.0, 0, 1)) ** 4
    return room((low * 0.5 + high) * shade, 3.0, 0.5, 900.0)


D4, F4, G4, A4, C5, D5, F5, G5, A5 = 293.7, 349.2, 392.0, 440.0, 523.3, 587.3, 698.5, 784.0, 880.0


def tune(rng, notes, tail=2.5, drone=()):
    """Notes are (start, pitch, length, loudness)."""
    n = samples(max(start + length for start, _, length, _ in notes) + 0.3)
    dry = np.zeros(n)
    for start, f, length, loud in notes:
        add(dry, flute(rng, f, length, loud), samples(start))
    wet = room(dry, tail, 0.55, 3200.0)
    for f, loud in drone:
        hold = voice(rng, np.full(n, f), np.sin(np.pi * np.linspace(0, 1, n)) ** 0.8 * loud, [(0, "u"), (n / SR * 0.5, "o"), (n / SR, "u")], 0.05, 0.004, 1.0, 0.0, 1.5)
        held = room(hold, tail, 0.5, 1500.0)
        wet[: len(held)] += held[: len(wet)]
    return wet


@sound("ui_goal", peak=-12.0)
def _(rng, index):
    return tune(rng, [(0.0, A4, 0.32, 0.8), (0.20, D5, 0.75, 0.9)], 1.6)


@sound("ui_checkpoint", peak=-12.0)
def _(rng, index):
    x = tune(rng, [(0.05, D4, 0.9, 0.5), (0.05, A4, 1.1, 0.35)], 1.8)
    beat = drum(rng, 88, 0.22, 0.2)
    x[: len(beat)] += beat[: len(x), None] * 0.9
    return x


@sound("ui_choice", peak=-10.0)
def _(rng, index):
    return ring(rng, samples(0.35), [620, 1400, 2300], 0.03)


@sound("ui_setback", peak=-5.0)
def _(rng, index):
    n = samples(4.0)
    out = np.zeros(n)
    add(out, drum(rng, 52, 0.7, 0.2), 0, 1.3)
    add(out, drum(rng, 47, 0.7, 0.2), samples(0.75), 0.9)
    add(out, flute(rng, D4, 2.4, 0.22, -0.06), samples(0.3))
    add(out, flute(rng, D4 * 1.059, 2.2, 0.16, -0.08), samples(0.45))
    return room(out, 2.5, 0.5, 1300.0)


@sound("mus_done", peak=-7.0)
def _(rng, index):
    return tune(rng, [(0.0, A4, 0.9, 0.7), (0.85, D5, 1.1, 0.9), (1.9, C5, 0.55, 0.7), (2.4, A4, 1.0, 0.8), (3.5, G4, 0.6, 0.7), (4.05, A4, 2.4, 0.9)], 3.0, [(146.8, 0.55), (220.0, 0.30)])


@sound("mus_waking", peak=-9.0)
def _(rng, index):
    """Under the opening film: almost nothing for a minute, then the flute asks a question."""
    notes = [(30.0, D4, 3.4, 0.35), (41.0, A4, 2.6, 0.45), (43.8, G4, 3.0, 0.45), (55.0, D5, 2.2, 0.6), (57.0, C5, 1.2, 0.55), (58.2, A4, 3.4, 0.6),
             (68.0, A4, 1.4, 0.6), (69.3, D5, 2.0, 0.75), (71.4, F5, 1.4, 0.75), (72.8, G5, 3.6, 0.8), (78.5, F5, 1.1, 0.7), (79.6, D5, 1.4, 0.7), (81.0, A4, 4.2, 0.75)]
    x = tune(rng, notes, 3.4, [(73.4, 0.40), (146.8, 0.32), (220.0, 0.12)])
    n = len(x)
    air = np.stack([noise(rng, n, 90, 300), noise(rng, n, 90, 300)], 1) * 0.05 * swell(rng, n, 2, 7)[:, None]
    fade = np.clip(clock(n) / 8.0, 0, 1) * np.clip((n / SR - clock(n)) / 6.0, 0, 1)
    return (x + air) * fade[:, None]


@sound("mus_hunted", peak=-8.0, loop=True)
def _(rng, index):
    """While the hyenas look for you: a slow drum that is almost a heart, and one string of air."""
    n = samples(16.0)
    out = np.zeros(n)
    for beat in range(8):
        add(out, drum(rng, 56, 0.45, 0.06), samples(beat * 2.0), 1.0, wrap=True)
        if beat % 2:
            add(out, drum(rng, 62, 0.30, 0.05), samples(beat * 2.0 + 0.42), 0.6, wrap=True)
    t = clock(n)
    out += np.sin(TAU * 73.0 * t) * swell(rng, n, 1, 3, 0.05, 0.28)
    out += noise(rng, n, 285, 302, 4) * swell(rng, n, 1, 4, 0.0, 0.16, 2.0)
    return fold(room(out, 2.0, 0.35, 900.0), n)


# ---------------------------------------------------------------------------------------------------
# Output
# ---------------------------------------------------------------------------------------------------
def render(name):
    make, index, peak, loop = SOUNDS[name]
    rng = np.random.default_rng(zlib.crc32(name.encode()))
    x = np.asarray(make(rng, index), dtype=np.float64)
    x = x - x.mean(axis=0)
    if x.ndim == 2 and name.startswith(("hyena_", "voice_", "bird")):
        x = x.mean(axis=1)  # these come from a place in the world, and the game does the left and right
    if not loop:
        # Short fades so nothing starts or stops with a click; trailing silence is cut.
        level = np.abs(x).max(axis=1) if x.ndim == 2 else np.abs(x)
        last = len(x) - np.argmax(level[::-1] > level.max() * 0.0008)
        x = x[: max(last, samples(0.05))]
        for count, flip in ((samples(0.0015), False), (min(samples(0.03), len(x) // 4), True)):
            ramp = np.linspace(0, 1, count)
            ramp = ramp if x.ndim == 1 else ramp[:, None]
            if flip:
                x[-count:] *= ramp[::-1]
            else:
                x[:count] *= ramp
    return x * (10.0 ** (peak / 20.0) / (np.abs(x).max() + 1e-12)), loop


def save(path, x):
    dither = np.random.default_rng(1).uniform(-0.5, 0.5, x.shape)
    data = np.clip(np.round(x * 32767.0 + dither), -32768, 32767).astype("<i2")
    with wave.open(path, "wb") as out:
        out.setnchannels(1 if x.ndim == 1 else x.shape[1])
        out.setsampwidth(2)
        out.setframerate(SR)
        out.writeframes(data.tobytes())


def check(name, x, loop):
    """What can be checked without ears. Returns the problems found."""
    problems = []
    if not np.isfinite(x).all():
        problems.append("not finite")
    if np.abs(x).max() > 1.0:
        problems.append("clips")
    if np.sqrt(np.mean(x**2)) < 0.002:
        problems.append("nearly silent")
    if loop:
        mono = x if x.ndim == 1 else x[:, 0]
        seam = abs(mono[0] - mono[-1])
        usual = np.percentile(np.abs(np.diff(mono)), 99.9)
        if seam > usual * 1.5:
            problems.append("click at the loop point (%.4f, usual %.4f)" % (seam, usual))
    return problems


def draw_sheet(path, made):
    import matplotlib

    matplotlib.use("Agg")
    import matplotlib.pyplot as plt

    columns = 8
    rows = -(-len(made) // columns)
    figure, axes = plt.subplots(rows, columns, figsize=(columns * 2.5, rows * 1.7))
    for axis in np.ravel(axes):
        axis.axis("off")
    for axis, (name, x) in zip(np.ravel(axes), made):
        mono = x if x.ndim == 1 else x.mean(axis=1)
        axis.specgram(mono + 1e-9, NFFT=1024, Fs=SR, noverlap=512, cmap="magma", vmin=-120, vmax=-30)
        axis.set_ylim(0, 9000)
        axis.set_title("%s  %.1fs" % (name, len(x) / SR), fontsize=7)
    figure.tight_layout()
    figure.savefig(path, dpi=80)


def make_one(job):
    name, folder = job
    x, loop = render(name)
    save(os.path.join(folder, name + ".wav"), x)
    return x, loop, check(name, x, loop)


def report(name, x, loop, problems):
    print("%-24s %5.1f s  %s%s  rms %5.1f dB  %s" % (name, len(x) / SR, "stereo" if x.ndim == 2 else "mono  ", " loop" if loop else "     ",
                                                      20 * np.log10(np.sqrt(np.mean(x**2)) + 1e-12), "; ".join(problems) or "ok"), flush=True)


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("--out", required=True)
    parser.add_argument("--only", nargs="*", default=[], help="name prefixes")
    parser.add_argument("--sheet")
    parser.add_argument("--jobs", type=int, default=4, help="how many sounds to make at the same time")
    options = parser.parse_args()
    os.makedirs(options.out, exist_ok=True)
    made, bad = [], 0
    names = [name for name in SOUNDS if not options.only or any(name.startswith(prefix) for prefix in options.only)]
    with concurrent.futures.ProcessPoolExecutor(max_workers=options.jobs) as pool:
        results = pool.map(make_one, [(name, options.out) for name in names])
        for name, (x, loop, problems) in zip(names, results):
            bad += bool(problems)
            made.append((name, x))
            report(name, x, loop, problems)
    if options.sheet:
        draw_sheet(options.sheet, made)
    print("%d sounds, %d with problems" % (len(made), bad))
    return 1 if bad else 0


if __name__ == "__main__":
    sys.exit(main())
