// Every sound is made here from noise and simple waves; there are no audio files.
const RadiciAudio = (() => {
  let ctx = null, master, windGain, windTone, riverGain, cricketGain, pad, muted = false, noiseBuffer, beat = 0, bird = 4;
  const gain = (v, to) => { const g = ctx.createGain(); g.gain.value = v; g.connect(to || master); return g; };
  const filter = (type, f, q, to) => { const n = ctx.createBiquadFilter(); n.type = type; n.frequency.value = f; n.Q.value = q; n.connect(to); return n; };
  function start() {
    if (ctx) { ctx.resume(); return; }
    ctx = new (window.AudioContext || window.webkitAudioContext)();
    master = ctx.createGain(); master.gain.value = muted ? 0 : 0.8; master.connect(ctx.destination);
    noiseBuffer = ctx.createBuffer(1, ctx.sampleRate * 3, ctx.sampleRate);
    const d = noiseBuffer.getChannelData(0); let b = 0;
    for (let i = 0; i < d.length; i++) { b = b * 0.97 + (Math.random() * 2 - 1) * 0.12; d[i] = b * 1.6 + (Math.random() * 2 - 1) * 0.25; }
    const loop = (to) => { const n = ctx.createBufferSource(); n.buffer = noiseBuffer; n.loop = true; n.connect(to); n.start(0, Math.random() * 2); };
    windGain = gain(0); windTone = filter("bandpass", 380, 0.7, windGain); loop(windTone);
    riverGain = gain(0); loop(filter("bandpass", 1100, 0.5, riverGain)); loop(filter("lowpass", 500, 0.4, riverGain));
    cricketGain = gain(0);
    for (const [f, r] of [[4300, 17], [4750, 13.3], [3900, 21]]) { const o = ctx.createOscillator(), a = gain(0, cricketGain), l = ctx.createOscillator(), k = gain(0.12, a.gain), slow = ctx.createOscillator(), sk = gain(0.1, a.gain); o.frequency.value = f; l.type = "square"; l.frequency.value = r; slow.frequency.value = 0.6 + r / 40; o.connect(a); l.connect(k); slow.connect(sk); o.start(); l.start(); slow.start(); }
    pad = gain(0); // a low bone-flute drone under the scenes
    for (const f of [110, 164.8, 220.7]) { const o = ctx.createOscillator(); o.type = "triangle"; o.frequency.value = f; o.connect(filter("lowpass", 420, 0.6, gain(0.09, pad))); o.start(); }
  }
  function burst(time, tone, volume, type = "bandpass", q = 1, at = 0) {
    if (!ctx) return;
    const t = ctx.currentTime + at, n = ctx.createBufferSource(), g = gain(0);
    n.buffer = noiseBuffer; n.connect(filter(type, tone, q, g));
    g.gain.setValueAtTime(0, t); g.gain.linearRampToValueAtTime(volume, t + 0.008); g.gain.exponentialRampToValueAtTime(0.0008, t + time);
    n.start(t, Math.random() * 2, time + 0.05);
  }
  function note(points, volume, type = "sine", at = 0, wobble = 0) { // points: [seconds, Hz]
    if (!ctx) return;
    const t = ctx.currentTime + at, end = points.at(-1)[0], o = ctx.createOscillator(), g = gain(0, filter("lowpass", 2400, 0.5, master));
    o.type = type; o.frequency.setValueAtTime(points[0][1], t);
    for (const [s, f] of points) o.frequency.linearRampToValueAtTime(f, t + s);
    if (wobble) { const l = ctx.createOscillator(); l.frequency.value = wobble; l.connect(gain(points[0][1] * 0.06, o.frequency)); l.start(t); l.stop(t + end); }
    g.gain.setValueAtTime(0, t); g.gain.linearRampToValueAtTime(volume, t + end * 0.15); g.gain.setValueAtTime(volume, t + end * 0.7); g.gain.linearRampToValueAtTime(0, t + end);
    o.connect(g); o.start(t); o.stop(t + end + 0.05);
  }
  const whoop = (v, at = 0, k = 1) => { note([[0, 260 * k], [0.7, 330 * k], [1.15, 760 * k], [1.35, 420 * k]], v, "sawtooth", at, 24); };
  const giggle = (v, at = 0) => { for (let i = 0; i < 6; i++) note([[0, 520 + 60 * Math.random()], [0.06, 780 + i * 25], [0.12, 500]], v, "sawtooth", at + i * 0.15); };
  const sounds = {
    step: (e) => (e.wet ? burst(0.22, 900, 0.2) : (burst(0.09, e.dry ? 1900 : 420, e.soft ? 0.05 : e.loud ? 0.4 : 0.14), burst(0.07, 160, e.soft ? 0.05 : 0.22, "lowpass"))),
    take: () => { burst(0.12, 1300, 0.22); burst(0.08, 600, 0.2, "bandpass", 3, 0.07); }, build: () => { burst(0.16, 380, 0.5, "bandpass", 4); burst(0.1, 900, 0.25, "bandpass", 3, 0.12); }, bed: () => { burst(0.4, 2400, 0.16); burst(0.35, 2100, 0.12, "bandpass", 1, 0.2); },
    drink: () => { for (const t of [0, 0.18, 0.33]) note([[0, 320], [0.1, 640]], 0.07, "sine", t); burst(0.5, 1200, 0.1); }, eat: () => { for (const t of [0, 0.2, 0.42]) burst(0.08, 800, 0.22, "bandpass", 2, t); },
    throw: () => burst(0.2, 1500, 0.14), land: () => { burst(0.1, 500, 0.35, "bandpass", 3); burst(0.06, 900, 0.2, "bandpass", 3, 0.1); }, hit: () => { burst(0.09, 300, 0.5); note([[0, 900], [0.25, 420]], 0.12, "sawtooth"); },
    whoop: () => { whoop(0.05); whoop(0.035, 2.2, 1.12); giggle(0.02, 4); }, spotted: () => { giggle(0.07); note([[0, 60], [1.6, 48]], 0.5, "triangle"); }, bite: () => { burst(0.18, 260, 0.9); note([[0, 170], [0.3, 90]], 0.25, "sawtooth"); },
    whine: () => { for (let i = 0; i < 5; i++) note([[0, 980 - i * 40], [0.3, 620]], 0.05, "sawtooth", i * 0.33); }, gust: () => burst(2.6, 520, 0.7), hush: () => note([[0, 38], [5, 31], [15, 35]], 0.6, "triangle"),
    checkpoint: () => { note([[0, 440], [1.4, 440]], 0.05); note([[0, 659], [1.6, 659]], 0.04, "sine", 0.18); }, mission: () => { note([[0, 220], [2.6, 220]], 0.1, "triangle"); note([[0, 330], [2.6, 329]], 0.07, "triangle", 0.35); note([[0, 494], [2.4, 494]], 0.05, "sine", 0.8); },
    fall: () => note([[0, 110], [3, 36]], 0.6, "triangle"), end: () => [220, 277, 330, 440].forEach((f, i) => note([[0, f], [4, f]], 0.07, "triangle", i * 0.5)),
  };
  function update(s, dt, info) { // info: { river: metres, night, film }
    if (!ctx) return;
    const t = ctx.currentTime, set = (p, v, k = 0.4) => p.setTargetAtTime(v, t, k), hush = s.stage === "unseen";
    set(windGain.gain, hush ? 0.004 : (0.05 + 0.16 * s.wind) * (0.8 + 0.3 * Math.sin(s.t * 0.7)) * (info.inside ? 0.45 : 1)); set(windTone.frequency, 260 + 260 * s.wind + 70 * Math.sin(s.t * 0.43));
    set(riverGain.gain, 0.34 * Math.exp(-info.river / 13)); set(cricketGain.gain, info.night && !hush && !s.hyenas.some((h) => h.mood === "hunt") ? 0.035 : 0); set(pad.gain, info.film ? 0.5 : hush ? 0.3 : 0.05, 1.5);
    if (s.notice > 0.15 || s.p.health < 35) { beat -= dt; if (beat < 0) { beat = 1.05 - 0.55 * s.notice; note([[0, 62], [0.12, 40]], 0.5, "sine"); note([[0, 55], [0.12, 36]], 0.35, "sine", 0.2); } }
    if (!info.night && !info.film) { bird -= dt; if (bird < 0) { bird = 3 + Math.random() * 9; const f = 2300 + Math.random() * 1500; for (let i = 0, n = 2 + Math.random() * 4; i < n; i++) note([[0, f], [0.05, f * 1.2], [0.1, f * 0.92]], 0.013, "sine", i * 0.15); } }
  }
  return { start, update, play: (kind, e) => ctx && sounds[kind]?.(e || {}), mute(v) { muted = v; if (ctx) master.gain.setTargetAtTime(v ? 0 : 0.8, ctx.currentTime, 0.05); }, pause: () => ctx?.suspend() };
})();
