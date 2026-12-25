// The rules of the first two missions of Era 1, First Light (E1-M01) and The Cold Night (E1-M02), without any
// drawing: the page calls step() and shows the state; check.mjs plays them with a bot.
const RadiciGame = ((W) => {
  const { sin, cos, abs, min, max, hypot, atan2, PI } = Math, { clamp, smooth, height, grass, CRAG, SLOTS, MUD, BANK, riverX } = W;
  const CARRY = { branch: 6, straw: 3, stone: 6 }, NEED = { branch: 6, straw: 3 };
  const turnTo = (a, b) => ((b - a + PI * 3) % (PI * 2) + PI * 2) % (PI * 2) - PI;
  const TRACKS = Array.from({ length: 16 }, (_, i) => ({ x: MUD.x + 7 - i * 0.62 + 0.8 * sin(i * 0.4), z: MUD.z + 6 - i * 0.85, side: i % 2 ? 1 : -1 }));

  function create(from) {
    const s = from ? JSON.parse(from) : {
      stage: "wake", hour: 14.2, t: 0, stageT: 0, falls: 0, years: 0, seconds: 0, message: null,
      p: { x: 0, z: 0, y: height(0, 0), yaw: -PI / 2, speed: 0, vy: 0, air: false, crouch: false, warmth: 78, water: 34, food: 46, health: 100, stamina: 100, act: null, hurt: 0 },
      bag: { branch: 0, straw: 0, stone: 0 }, items: W.items.map((i) => ({ ...i })), slots: [0, 0, 0, 0, 0, 0], beds: 0,
      hyenas: [], notice: 0, thrown: [], wind: 0.35, unseen: null, stats: { gathered: 0, thrown: 0, bites: 0, spotted: 0 }, seen: {}, checkpoint: null,
    };
    s.events = [];
    return s;
  }
  const say = (s, kind, data) => s.events.push({ kind, ...data });
  const once = (s, key) => (s.seen[key] ? false : (s.seen[key] = true));
  function stage(s, name) { s.stage = name; s.stageT = 0; say(s, "stage", { name }); }
  function save(s) {
    s.checkpoint = null;
    s.checkpoint = JSON.stringify({ ...s, events: [], thrown: [] });
    say(s, "checkpoint");
  }
  const night = (s) => s.hour > 19.3 || s.hour < 5.6;
  const filled = (s) => s.slots.filter(Boolean).length;
  const inRiver = (x, z) => height(x, z) < -0.05;
  const waterEdge = (x, z) => height(x, z) < 0.32 && abs(x - riverX(z)) < BANK + 8;

  // What the act button would do here: the nearest useful thing, or null.
  function prompt(s) {
    const p = s.p, w = [];
    if (s.stage === "wake" || s.stage === "end" || p.air) return null;
    const home = hypot(p.x - CRAG.x + 2.6, p.z - CRAG.z) < 3.6;
    if (home && s.bag.branch && filled(s) < 6 && s.stage !== "sniff" && s.stage !== "unseen") w.push({ d: 0.2, type: "build", label: "Lean a branch across the mouth", time: 1.1 });
    if (home && s.bag.straw && s.beds < 3) w.push({ d: 0.3, type: "bed", label: "Lay down dry grass", time: 1 });
    for (const i of s.items) {
      if (i.taken) continue;
      const d = hypot(i.x - p.x, i.z - p.z);
      if (d > 1.7) continue;
      if (i.kind === "berries") { if (p.food < 96) w.push({ d, type: "eat", id: i.id, label: "Eat the berries", time: 1.6 }); }
      else if (s.bag[i.kind] < CARRY[i.kind]) w.push({ d, type: "take", id: i.id, label: { branch: "Pick up the branch", straw: "Tear up dry grass", stone: "Pick up the stone" }[i.kind], time: i.kind === "straw" ? 1.1 : 0.6 });
    }
    if (waterEdge(p.x, p.z) && p.water < 97) w.push({ d: 1.5, type: "drink", label: "Drink", time: 1.7 });
    return w.sort((a, b) => a.d - b.d)[0] || null;
  }
  function finish(s, act) {
    const p = s.p, item = act.id === undefined ? null : s.items[act.id];
    if (act.type === "take") { item.taken = true; s.bag[item.kind]++; s.stats.gathered++; say(s, "take", { what: item.kind }); }
    if (act.type === "eat") { item.taken = true; p.food = min(100, p.food + 30); say(s, "eat"); }
    if (act.type === "drink") { p.water = min(100, p.water + 34); s.seen.drank = true; say(s, "drink"); }
    if (act.type === "build") { s.slots[s.slots.indexOf(0)] = 1; s.bag.branch--; say(s, "build"); }
    if (act.type === "bed") { s.beds++; s.bag.straw--; say(s, "bed"); }
  }

  // ---- what the player should do now
  function goal(s) {
    const n = filled(s), have = min(6, n + s.bag.branch), hay = min(3, s.beds + s.bag.straw), at = { x: CRAG.x - 3, z: CRAG.z };
    const inside = W.inHollow(s.p.x, s.p.z);
    switch (s.stage) {
      case "water": return { title: "Find water", lines: [["Drink at the river, west of here", false]], at: { x: riverX(s.p.z) + BANK + 1, z: s.p.z } };
      case "gather": {
        const near = (kind) => s.items.filter((i) => !i.taken && i.kind === kind).sort((a, b) => hypot(a.x - s.p.x, a.z - s.p.z) - hypot(b.x - s.p.x, b.z - s.p.z))[0];
        const lines = [[`Branches ${have} of 6`, have >= 6], [`Dry grass ${hay} of 3`, hay >= 3], ["Find the dry hollow in the eastern rocks", !!s.seen.hollow]];
        if (have >= 6 && hay >= 3 || s.seen.hollow && inside) lines.push([`Close the mouth: ${n} of 6 branches`, n >= 6], [`Make a bed: ${s.beds} of 3`, s.beds >= 3]);
        const next = have < 6 ? near("branch") : hay < 3 ? near("straw") : null;
        return { title: night(s) ? "Night is here. Get under cover" : "Make a shelter before dark", lines, at: next || at };
      }
      case "settle": return { title: "Stay in the hollow", lines: [["Get inside and crouch", inside && s.p.crouch]], at };
      case "gust": {
        const away = s.items.filter((i) => !i.taken && i.blown)[0];
        return { title: "The wind opened a gap", lines: [[`Bring branches back: ${n} of 6`, n >= 6], ["Stay low in the tall grass", s.p.crouch]], at: s.bag.branch || !away ? at : away };
      }
      case "sniff": return { title: "They have your scent", lines: [["Inside, crouched, do not move", inside && s.p.crouch && s.p.speed < 0.3]], at };
      case "unseen": return { title: "Do not move", lines: [], at };
      case "dawn": return { title: "Something left tracks by the river", lines: [["Go and look at the mud", false]], at: { x: TRACKS[7].x, z: TRACKS[7].z } };
      default: return null;
    }
  }

  // ---- the pack
  function pack(s) {
    s.hyenas = Array.from({ length: 4 }, (_, i) => ({ x: CRAG.x - 62 - i * 4, z: CRAG.z + 26 - i * 7, yaw: PI / 2, speed: 0, mood: "roam", t: i * 1.3, tx: 0, tz: 0, n: i, bite: 0 }));
    for (const h of s.hyenas) roam(s, h);
  }
  function roam(s, h) {
    const close = s.stage === "gust" ? 0 : 14, a = W.hash(h.n, Math.floor(s.t * 3), s.falls) * 6.28, r = 6 + 15 * W.hash(h.n + 9, Math.floor(s.t * 3));
    h.tx = CRAG.x - 34 - close + cos(a) * r; h.tz = CRAG.z + 4 + sin(a) * r * 1.5; h.t = 5 + 6 * W.hash(h.n, Math.floor(s.t * 5), 4);
  }
  // How visible the player is, 0 to about 1.6. Tall grass only hides who crouches in it.
  function exposure(s) {
    const p = s.p, low = p.crouch ? 0.5 : 1, cover = p.crouch ? 1 - 0.75 * smooth(0.3, 0.75, grass(p.x, p.z)) : 1 - 0.15 * smooth(0.6, 1, grass(p.x, p.z));
    const moving = p.speed < 0.3 ? 0.6 : p.speed > 3.4 ? 1.6 : 1, wall = W.inHollow(p.x, p.z) ? 1 - 0.14 * filled(s) : 1;
    return low * cover * moving * wall;
  }
  function hunt(s, dt) {
    const p = s.p, seen = exposure(s), inside = W.inHollow(p.x, p.z), closed = filled(s) >= 4;
    let most = 0;
    for (const h of s.hyenas) {
      const dx = p.x - h.x, dz = p.z - h.z, d = hypot(dx, dz), facing = cos(turnTo(h.yaw, atan2(dx, dz)));
      const reach = 27 * seen * (facing > 0.2 ? 1 : 0.45);
      if (h.mood !== "flee" && h.mood !== "gone" && h.mood !== "stare" && d < reach) most = max(most, 1.3 * (1 - d / reach) + (d < 3 ? 1 : 0));
      h.t -= dt; h.bite = max(0, h.bite - dt);
      let want = 0;
      if (h.mood === "roam") { want = 1.5; if (h.t < 0 || hypot(h.tx - h.x, h.tz - h.z) < 1.5) roam(s, h); }
      else if (h.mood === "look") { want = 2.4; if (h.t < 0) h.mood = "roam"; if (hypot(h.tx - h.x, h.tz - h.z) < 1.5) want = 0; }
      else if (h.mood === "hunt") {
        want = 5.7;
        if (inside && closed) { const a = h.n * 0.9 - 1.3; h.tx = CRAG.x - 7.4 - abs(a); h.tz = CRAG.z + a * 2.6; if (hypot(h.tx - h.x, h.tz - h.z) < 1) want = 0; }
        else { h.tx = p.x; h.tz = p.z; if (d < 1.5) want = 0; }
        if (d < 1.6 && !h.bite && !(inside && closed)) { h.bite = 1.7; p.health -= 17; p.hurt = 1; s.stats.bites++; say(s, "bite", { x: h.x, z: h.z }); }
        if (h.t < 0) { h.mood = "roam"; roam(s, h); }
      } else if (h.mood === "sniff") {
        const a = h.n - 1.5; h.tx = CRAG.x - 6.3 - abs(a) * 0.5; h.tz = CRAG.z + a * 1.9 + sin(s.t * 0.5 + h.n * 2) * 0.7; want = 1.7;
        if (hypot(h.tx - h.x, h.tz - h.z) < 0.5) want = 0;
      } else if (h.mood === "stare") { h.tx = CRAG.x + 30; h.tz = CRAG.z + 40; want = 0; h.yaw += turnTo(h.yaw, atan2(h.tx - h.x, h.tz - h.z)) * min(1, dt * 4); }
      else if (h.mood === "flee") { want = 6.6; if (h.t < 0 && s.stage !== "unseen" && s.stage !== "dawn") { h.mood = s.stage === "sniff" ? "sniff" : "roam"; roam(s, h); } if (s.stage === "dawn" && d > 95) h.mood = "gone"; }
      if (h.mood === "gone") continue;
      if (want) {
        let ax = h.tx - h.x, az = h.tz - h.z;
        const l = hypot(ax, az) || 1; ax /= l; az /= l;
        for (const o of s.hyenas) if (o !== h) { const ox = h.x - o.x, oz = h.z - o.z, k = hypot(ox, oz) || 0.1; if (k < 1.6) { ax += (ox / k) * (1.6 - k); az += (oz / k) * (1.6 - k); } }
        h.yaw += clamp(turnTo(h.yaw, atan2(ax, az)), -dt * 5, dt * 5);
      } else if (h.mood === "hunt" || h.mood === "sniff") h.yaw += clamp(turnTo(h.yaw, atan2(dx, dz)), -dt * 3, dt * 3);
      h.speed += (want - h.speed) * min(1, dt * 4);
      let x = h.x + sin(h.yaw) * h.speed * dt, z = h.z + cos(h.yaw) * h.speed * dt;
      if (closed && W.inHollow(x, z)) x = min(x, CRAG.x - 4.6);
      [x, z] = W.collide(x, z, 0.45, 0.8);
      if (height(x, z) > -0.3 || h.mood === "flee") { h.x = x; h.z = z; } else h.t = 0;
    }
    s.notice = clamp(s.notice + (most > 0 ? most * 0.85 : -0.22) * dt);
    if (s.notice >= 1 && s.hyenas.some((h) => ["roam", "look", "sniff"].includes(h.mood))) {
      for (const h of s.hyenas) if (h.mood !== "flee" && h.mood !== "gone") { h.mood = "hunt"; h.t = 13; }
      s.notice = 0.55; s.stats.spotted++; say(s, "spotted");
    }
  }

  function throwStone(s, yaw, pitch) {
    if (!s.bag.stone || s.p.act) return;
    s.bag.stone--; s.stats.thrown++; s.p.threw = s.t;
    const v = 17, up = clamp(pitch, -0.4, 0.8) + 0.16;
    s.thrown.push({ x: s.p.x + sin(yaw) * 0.4, y: s.p.y + (s.p.crouch ? 1 : 1.6), z: s.p.z + cos(yaw) * 0.4, vx: sin(yaw) * cos(up) * v, vy: sin(up) * v, vz: cos(yaw) * cos(up) * v });
    say(s, "throw");
  }
  function fly(s, dt) {
    for (const o of s.thrown) {
      o.vy -= 11 * dt; o.x += o.vx * dt; o.y += o.vy * dt; o.z += o.vz * dt;
      const h = s.hyenas.find((h) => h.mood !== "gone" && hypot(h.x - o.x, h.z - o.z) < 1 && o.y < height(h.x, h.z) + 1.4);
      if (h) { h.mood = "flee"; h.t = 9; h.tx = h.x + (h.x - s.p.x) * 6; h.tz = h.z + (h.z - s.p.z) * 6; o.done = true; s.notice = max(0, s.notice - 0.4); say(s, "hit", { x: h.x, z: h.z }); }
      else if (o.y < height(o.x, o.z) + 0.05) {
        o.done = true; say(s, "land", { x: o.x, z: o.z });
        for (const h of s.hyenas) if ((h.mood === "roam" || h.mood === "look") && hypot(h.x - o.x, h.z - o.z) < 24) { h.mood = "look"; h.t = 8; h.tx = o.x; h.tz = o.z; }
        if (height(o.x, o.z) > 0.2) s.items.push({ id: s.items.length, kind: "stone", x: o.x, z: o.z, y: height(o.x, o.z), turn: 0, taken: false });
      }
    }
    s.thrown = s.thrown.filter((o) => !o.done);
  }

  function gust(s) {
    let n = 0;
    for (const i of [2, 3]) if (s.slots[i]) {
      s.slots[i] = 0; n++;
      const x = CRAG.x - 17 - n * 5, z = CRAG.z + (n === 1 ? -6 : 9);
      s.items.push({ id: s.items.length, kind: "branch", x, z, y: height(x, z), turn: n, taken: false, blown: true });
    }
    s.wind = 1.5; say(s, "gust");
  }

  // ---- the order of things
  function story(s, dt) {
    const p = s.p, inside = W.inHollow(p.x, p.z);
    s.stageT += dt;
    if (s.stage !== "wake" && once(s, "start")) save(s);
    if (inside && once(s, "hollow")) say(s, "line", { text: "Dry stone. No wind. This will do." });
    switch (s.stage) {
      case "water": if (s.seen.drank && p.water > 60) { stage(s, "gather"); save(s); say(s, "line", { text: "The sun is going down in the west. The rocks to the east will still be dry." }); } break;
      case "gather":
        if (s.hour > 18.2 && once(s, "late")) say(s, "line", { text: "The light is going." });
        if (night(s) && once(s, "dark")) { pack(s); say(s, "line", { text: "Night, and no walls. Something laughs in the dark." }); say(s, "whoop"); }
        if (filled(s) >= 6 && s.beds >= 3) { if (!s.hyenas.length) pack(s); s.hour = max(s.hour < 6 ? 24 : s.hour, 19.4) % 24; stage(s, "settle"); say(s, "mission", { id: "E1-M02", title: "The Cold Night" }); save(s); }
        break;
      case "settle":
        if (s.stageT > 9 && once(s, "whoop1")) { say(s, "whoop"); say(s, "line", { text: "Hyenas. More than one." }); }
        if (s.stageT > 28) { gust(s); stage(s, "gust"); say(s, "line", { text: "Two branches gone. The cold comes straight in." }); }
        break;
      case "gust":
        s.wind += (0.6 - s.wind) * dt * 0.2;
        if (filled(s) >= 6 && inside) { stage(s, "sniff"); save(s); for (const h of s.hyenas) if (h.mood !== "flee") h.mood = "sniff"; s.still = 0; say(s, "line", { text: "They followed you. Down. Not a sound." }); say(s, "whoop"); }
        break;
      case "sniff": {
        for (const h of s.hyenas) if (h.mood === "roam" || h.mood === "look") h.mood = "sniff";
        const near = s.hyenas.some((h) => hypot(h.x - CRAG.x, h.z - CRAG.z) < 11), quiet = inside && p.crouch && p.speed < 0.3;
        if (near && quiet) s.still += dt;
        if (s.still > 14) { stage(s, "unseen"); for (const h of s.hyenas) { h.mood = "stare"; h.t = 99; } s.notice = 0; s.wind = 0.02; say(s, "hush"); }
        break;
      }
      case "unseen":
        if (s.stageT > 5 && once(s, "flee")) { for (const h of s.hyenas) { h.mood = "flee"; h.t = 99; h.tx = CRAG.x - 60 - h.n * 14; h.tz = CRAG.z - 170; } say(s, "whine"); say(s, "line", { text: "They are not running from you." }); }
        if (s.stageT > 7) { const k = clamp((s.stageT - 7) / 11); s.unseen = { x: CRAG.x - 11 - 9 * sin(k * PI), z: CRAG.z + 42 - 84 * k, r: 1.8 }; }
        if (s.stageT > 19) { s.unseen = null; s.wind = 0.3; s.hour = 5; stage(s, "dawn"); }
        break;
      case "dawn":
        s.notice = 0;
        s.hour = min(8.5, s.hour + dt * (s.hour < 6.6 ? 0.22 : 0.012));
        if (s.stageT > 7.5 && once(s, "alive")) { save(s); say(s, "line", { text: "Light. You are alive." }); }
        if (hypot(p.x - TRACKS[7].x, p.z - TRACKS[7].z) < 4.5) { stage(s, "end"); say(s, "end"); }
        break;
    }
  }

  function fall(s) {
    const years = 7 + Math.floor(W.hash(s.falls, 77) * 12), falls = s.falls + 1, total = s.years + years, back = s.checkpoint, seconds = s.seconds;
    Object.assign(s, create(back), { falls, years: total, checkpoint: back, seconds });
    s.p.health = 100; s.p.warmth = max(s.p.warmth, 60); s.p.water = max(s.p.water, 40); s.p.food = max(s.p.food, 40); s.p.act = null; s.notice = 0;
    say(s, "fall", { years });
  }

  // input: { x, z: where to walk, in the world, length 0 to 1; run, act, jump: held; look: yaw of the view }
  function step(s, input, dt) {
    const p = s.p;
    s.t += dt;
    if (s.stage === "wake" || s.stage === "end") { p.speed = 0; return; }
    s.seconds += dt;
    if (s.stage === "water" || s.stage === "gather") s.hour = (s.hour + dt * (night(s) ? 0.004 : 0.0118)) % 24;
    else if (s.stage !== "dawn") s.hour = (s.hour + dt * 0.024) % 24;
    if (s.stage !== "dawn" && s.hour > 4 && s.hour < 12) s.hour = 4;

    // moving
    const len = min(1, hypot(input.x, input.z)), depth = -height(p.x, p.z), wade = depth > 0.1 ? clamp(1 - depth * 0.45, 0.35, 1) : 1;
    const tired = p.stamina < 2 ? (s.tired = true) : p.stamina > 25 ? (s.tired = false) : s.tired, run = input.run && !p.crouch && len > 0.6 && !tired;
    const want = p.act || !len ? 0 : len * (p.crouch ? 1.5 : run ? 5.4 : 2.7) * wade * (p.hurt > 0.6 ? 0.6 : 1);
    p.speed += (want - p.speed) * min(1, dt * (want > p.speed ? 6 : 9));
    if (p.speed < 0.02) p.speed = 0;
    if (len > 0.05 && !p.act) p.yaw += clamp(turnTo(p.yaw, atan2(input.x, input.z)), -dt * 11, dt * 11);
    p.stamina = clamp(p.stamina + dt * (run ? -8.5 : p.speed < 0.5 ? 16 : 9), 0, 100);
    let [x, z] = W.collide(p.x + sin(p.yaw) * p.speed * dt, p.z + cos(p.yaw) * p.speed * dt, 0.34, p.crouch ? 0.8 : 1.45);
    const cliff = (a, b) => height(a, b) > 1 && height(a, b) - height(p.x, p.z) > 1.05 * hypot(a - p.x, b - p.z) + 1e-4; // too steep to walk up: slide along it
    if (cliff(x, z)) { if (!cliff(x, p.z)) z = p.z; else if (!cliff(p.x, z)) x = p.x; else { x = p.x; z = p.z; } }
    p.moved = hypot(x - p.x, z - p.z); p.x = x; p.z = z;
    const ground = max(height(x, z), -1.05);
    if (input.jump && !p.air && !p.act && !p.crouch && depth < 0.4) { p.air = true; p.vy = 4.3; say(s, "jump"); }
    if (p.air) { p.vy -= 12 * dt; p.y += p.vy * dt; if (p.y <= ground) { p.y = ground; p.air = false; say(s, "step", { loud: true }); } }
    else p.y += (ground - p.y) * min(1, dt * 14);
    s.stride = (s.stride || 0) + p.moved;
    if (s.stride > (run ? 1.5 : p.crouch ? 0.7 : 0.85) && !p.air) { s.stride = 0; say(s, "step", { wet: depth > 0, soft: p.crouch, dry: grass(x, z) > 0.4 }); }

    // using things: hold the button until the ring closes
    const can = prompt(s);
    if (p.act) {
      if (!input.act || !can || can.type !== p.act.type || can.id !== p.act.id) p.act = null;
      else if ((p.act.t += dt) >= p.act.time) { finish(s, p.act); p.act = null; }
    } else if (input.act && can && p.speed < 3.2) p.act = { ...can, t: 0 };

    // the body: cold, thirst, hunger, wounds
    const dark = night(s), inside = W.inHollow(x, z), wet = depth > 0.45;
    const chill = !dark ? (s.hour > 7 || s.stage === "dawn" ? 0.25 : -0.1) : inside ? -0.62 + 0.115 * filled(s) + 0.07 * s.beds + (p.crouch ? 0.06 : 0) : -0.62 + (p.speed > 3.4 ? 0.2 : 0);
    p.warmth = clamp(p.warmth + dt * (chill - (wet ? (dark ? 2.2 : 0.7) : 0)), 0, 100);
    p.water = clamp(p.water - dt * (run ? 0.11 : 0.05), 0, 100);
    p.food = clamp(p.food - dt * 0.04, 0, 100);
    p.hurt = max(0, p.hurt - dt * 0.7);
    const harm = (p.warmth <= 0 ? 3.5 : 0) + (p.water <= 0 ? 1.2 : 0) + (p.food <= 0 ? 0.5 : 0);
    p.health = clamp(p.health + dt * (harm ? -harm : 0.9), -1, 100);
    if (p.warmth < 25 && once(s, "cold")) say(s, "line", { text: "You cannot feel your hands." });

    if (s.hyenas.length) hunt(s, dt);
    fly(s, dt);
    story(s, dt);
    if (p.health <= 0) fall(s);
  }
  return { create, step, stage, prompt, goal, throwStone, exposure, filled, night, save, inRiver, TRACKS, NEED, CARRY, turnTo };
})(typeof RadiciWorld !== "undefined" ? RadiciWorld : require("./world.js"));
if (typeof module !== "undefined") module.exports = RadiciGame;
