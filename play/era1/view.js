// Draws the valley, the Immortal and the pack with three.js. It only reads the state of game.js.
function RadiciView(THREE, W, G, canvas, quality) {
  const { sin, cos, abs, min, max, hypot, atan2, PI, floor } = Math, { clamp, lerp, smooth, noise, fbm, height, CRAG } = W;
  const V3 = THREE.Vector3, rnd = W.random(9), Q = { low: { grass: 4500, shadow: 768, scale: 0.55, near: 24, skip: 3 }, medium: { grass: 9000, shadow: 1024, scale: 0.75, near: 34, skip: 2 }, high: { grass: 19000, shadow: 2048, scale: 1, near: 48, skip: 1 } };
  let q = Q[quality] || Q.medium;
  const renderer = new THREE.WebGLRenderer({ canvas, antialias: quality === "high", powerPreference: "high-performance" });
  renderer.shadowMap.enabled = true; renderer.shadowMap.type = quality === "high" ? THREE.PCFSoftShadowMap : THREE.PCFShadowMap;
  renderer.toneMapping = THREE.ACESFilmicToneMapping;
  const scene = new THREE.Scene(), camera = new THREE.PerspectiveCamera(58, 1, 0.1, 6000);
  scene.fog = new THREE.FogExp2(0x9fb0b8, 0.006);
  const sun = new THREE.DirectionalLight(0xffffff, 3), sky = new THREE.HemisphereLight(0xffffff, 0x443322, 1);
  sun.castShadow = true; sun.shadow.mapSize.set(q.shadow, q.shadow);
  Object.assign(sun.shadow.camera, { left: -30, right: 30, top: 30, bottom: -30, near: 1, far: 190 }); sun.shadow.bias = -0.0008; sun.shadow.normalBias = 0.06;
  scene.add(sun, sun.target, sky);
  const time = { value: 0 }, wind = { value: 0.4 }, grain = { value: new THREE.DataTexture(Uint8Array.from({ length: 128 * 128 }, () => rnd() * 256), 128, 128, THREE.RedFormat) }; // one texture read instead of four sums
  Object.assign(grain.value, { wrapS: THREE.RepeatWrapping, wrapT: THREE.RepeatWrapping, magFilter: THREE.LinearFilter, minFilter: THREE.LinearFilter, needsUpdate: true });
  const NOISE = `
float h21(vec2 p){p=fract(p*vec2(123.34,456.21));p+=dot(p,p+45.32);return fract(p.x*p.y);}
uniform sampler2D uNoise;float n2(vec2 p){vec2 i=floor(p),f=p-i;return textureLod(uNoise,(i+f*f*(3.-2.*f)+.5)/128.,0.).r;}
float f2(vec2 p){return n2(p)*.5+n2(p*2.1+7.)*.27+n2(p*4.3+3.)*.15+n2(p*9.1)*.08;}`;
  const col = (r, g, b) => new THREE.Color(r, g, b);
  function geometry(positions, indices, colors, normals) {
    const g = new THREE.BufferGeometry();
    g.setAttribute("position", new THREE.BufferAttribute(new Float32Array(positions), 3));
    if (colors) g.setAttribute("color", new THREE.BufferAttribute(new Float32Array(colors), 3));
    if (indices) g.setIndex(new THREE.BufferAttribute(new Uint32Array(indices), 1));
    if (normals) g.setAttribute("normal", new THREE.BufferAttribute(new Float32Array(normals), 3)); else g.computeVertexNormals();
    return g;
  }
  // A lit material whose color is broken up by noise in the world, so nothing looks like plastic.
  function stuff(options, detail, extra = {}) {
    const m = new THREE.MeshLambertMaterial({ vertexColors: true, ...options });
    m.onBeforeCompile = (s) => {
      Object.assign(s.uniforms, { uTime: time, uWind: wind, uNoise: grain }, extra.uniforms);
      s.vertexShader = s.vertexShader.replace("#include <common>", `#include <common>\nvarying vec3 wp,op;uniform float uTime,uWind;${extra.head || ""}`)
        .replace("#include <begin_vertex>", `#include <begin_vertex>\nop=position;${extra.vertex || ""}`)
        .replace("#include <project_vertex>", `#include <project_vertex>\n{vec4 w4=vec4(transformed,1.);\n#ifdef USE_INSTANCING\nw4=instanceMatrix*w4;\n#endif\nwp=(modelMatrix*w4).xyz;}`);
      s.fragmentShader = s.fragmentShader.replace("#include <common>", `#include <common>\nvarying vec3 wp,op;${NOISE}`)
        .replace("#include <color_fragment>", `#include <color_fragment>\n${detail || ""}`);
    };
    m.customProgramCacheKey = () => (detail || "") + (extra.vertex || "");
    return m;
  }
  const matrix = (o, sx = o.size, sy = sx, sz = sx) => new THREE.Matrix4().compose(new V3(o.x, o.y, o.z), new THREE.Quaternion().setFromEuler(new THREE.Euler(o.tip || 0, o.turn || 0, 0)), new V3(sx, sy, sz));
  function many(geo, mat, list, shadow = true, tint) {
    const m = new THREE.InstancedMesh(geo, mat, max(1, list.length));
    m.count = list.length;
    list.forEach((o, i) => { m.setMatrixAt(i, matrix(o)); if (tint) m.setColorAt(i, tint(o)); });
    m.castShadow = m.receiveShadow = shadow; m.frustumCulled = false;
    scene.add(m);
    return m;
  }

  // ---- ground
  {
    const pos = [], colors = [], idx = [], N = W.N;
    for (let j = 0; j < N; j++) for (let i = 0; i < N; i++) {
      const x = i * W.STEP - W.HALF, z = j * W.STEP - W.HALF, h = W.heights[j * N + i], s = W.slope(x, z), g = W.tall[j * N + i];
      pos.push(x, h, z);
      const c = col(0.2, 0.15, 0.075).lerp(col(0.24, 0.175, 0.062), clamp(g)).lerp(col(0.1, 0.105, 0.035), 0.75 * smooth(0.45, 0.7, noise(x * 0.03 + 9, z * 0.03)));
      c.lerp(col(0.4, 0.36, 0.29), smooth(0.7, 1.15, s)).lerp(col(0.085, 0.066, 0.045), smooth(0.75, 0.1, h)).lerp(col(0.05, 0.05, 0.04), smooth(0, -0.8, h));
      c.lerp(col(0.15, 0.125, 0.095), 1 - smooth(6, 12, hypot(x - CRAG.x - 1, z - CRAG.z)));
      c.lerp(col(0.25, 0.18, 0.115), 0.9 * (1 - smooth(W.MUD.r * 0.75, W.MUD.r * 1.25, hypot(x - W.MUD.x, (z - W.MUD.z) * 0.7))) * smooth(-0.1, 0.15, h));
      colors.push(c.r, c.g, c.b);
      if (i < N - 1 && j < N - 1) { const o = j * N + i; idx.push(o, o + N, o + 1, o + 1, o + N, o + N + 1); }
    }
    const whole = geometry(pos, idx, colors), soil = stuff({}, `
      {float a=f2(wp.xz*.35),b=n2(wp.xz*3.1),c=n2(wp.xz*13.);diffuseColor.rgb*=.62+.5*a+.25*b+.2*c;
      float steep=smoothstep(.8,.62,normalize(cross(dFdx(wp),dFdy(wp))).y);if(steep>0.){float u=wp.x+wp.z,bed=n2(vec2(u*.05,wp.y*.9))*.6+n2(vec2(u*.12+7.,wp.y*2.6))*.4,stain=f2(vec2(u*.35,wp.y*.06)); // limestone: beds, dark ledges, stains that run down
       diffuseColor.rgb*=mix(1.,(.45+.95*bed)*(.55+.75*stain),steep);diffuseColor.rgb=mix(diffuseColor.rgb,vec3(.07,.085,.03),steep*.75*smoothstep(.62,.74,f2(wp.xz*.12+wp.y*.1)));}
      float wet=smoothstep(.5,.05,wp.y);diffuseColor.rgb*=1.-.35*wet;diffuseColor.rgb=mix(diffuseColor.rgb,vec3(.13,.12,.105)*(.6+.8*c),smoothstep(.62,.8,n2(wp.xz*11.+4.))*smoothstep(1.2,.5,wp.y)*smoothstep(.36,.5,wp.y+step(30.,length(wp.xz-vec2(${W.MUD.x.toFixed(1)},${W.MUD.z.toFixed(1)})))*9.)*.6);}`);
    // in tiles, so that the ones out of view are not drawn
    for (let tj = 0; tj < 10; tj++) for (let ti = 0; ti < 10; ti++) {
      const g = new THREE.BufferGeometry(), size = (N - 1) / 10, part = [];
      for (const k of ["position", "normal", "color"]) g.setAttribute(k, whole.getAttribute(k));
      for (let j = tj * size; j < (tj + 1) * size; j++) for (let i = ti * size; i < (ti + 1) * size; i++) for (let e = 0; e < 6; e++) part.push(idx[(j * (N - 1) + i) * 6 + e]);
      g.setIndex(part);
      const x = (ti + 0.5) * size * W.STEP - W.HALF, z = (tj + 0.5) * size * W.STEP - W.HALF; let lo = 1e9, hi = -1e9;
      for (const k of part) { const y = pos[k * 3 + 1]; lo = min(lo, y); hi = max(hi, y); }
      g.boundingSphere = new THREE.Sphere(new V3(x, (lo + hi) / 2, z), hypot(size * W.STEP * 0.72, (hi - lo) / 2));
      const m = new THREE.Mesh(g, soil); m.receiveShadow = true; scene.add(m);
    }
  }
  // ---- the real hills beyond the map, to three kilometres, already faded by distance
  const far = { value: col(0.6, 0.7, 0.75) }, farLight = { value: col(1, 1, 1) }, haze = { value: 0.002 };
  {
    const { half, n, heights: H } = W.FAR, step = (2 * half) / (n - 1), pos = [], idx = [], inside = (x, z) => max(abs(x), abs(z)) < W.HALF - 1;
    for (let j = 0; j < n; j++) for (let i = 0; i < n; i++) { const x = i * step - half, z = j * step - half; pos.push(x, H[j * n + i] - clamp((W.HALF - max(abs(x), abs(z))) * 0.1, 0, 5), z); }
    for (let j = 0; j < n - 1; j++) for (let i = 0; i < n - 1; i++) {
      const x = i * step - half, z = j * step - half, o = j * n + i;
      if (inside(x, z) && inside(x + step, z + step)) continue;
      idx.push(o, o + n, o + 1, o + 1, o + n, o + n + 1);
    }
    scene.add(new THREE.Mesh(geometry(pos, idx), new THREE.ShaderMaterial({ uniforms: { uFar: far, uSun: farLight, uDir: { value: sun.position }, uFog: haze, uNoise: grain },
      vertexShader: "varying vec3 P,N;void main(){P=position;N=normal;gl_Position=projectionMatrix*modelViewMatrix*vec4(position,1.);}",
      fragmentShader: `varying vec3 P,N;uniform vec3 uFar,uSun,uDir;uniform float uFog;${NOISE}
void main(){vec3 n=normalize(N);float a=f2(P.xz*.012),b=f2(P.xz*.05+9.),d=distance(P,cameraPosition),steep=smoothstep(.86,.7,n.y);
vec3 c=mix(vec3(.21,.165,.07),vec3(.13,.125,.045),b);c=mix(c,vec3(.03,.045,.022)*(.6+.9*n2(P.xz*.14)),smoothstep(.44,.6,a+.16*(b-.5))*smoothstep(1.5,7.,P.y)*.9);
c=mix(c,vec3(.4,.36,.29)*(.5+.8*n2(vec2((P.x+P.z)*.03,P.y*.5))),steep);c*=uSun*(.3+.8*max(dot(n,normalize(uDir)),0.));
c=mix(c,uFar*.85,smoothstep(1.4,.5,P.y));
gl_FragColor=vec4(mix(uFar,c,.8*exp(-d*uFog*.17)),1.);
#include <tonemapping_fragment>
#include <colorspace_fragment>
}` })));
  }
  // ---- the sky: sun, moon, stars, slow clouds
  const skyU = { uNoise: grain, uTop: { value: col(0, 0, 0) }, uLow: far, uSunC: { value: col(1, 1, 1) }, uSunD: { value: new V3() }, uMoonD: { value: new V3(-0.45, 0.62, -0.36).normalize() }, uNight: { value: 0 }, uTime: time };
  const dome = new THREE.Mesh(new THREE.SphereGeometry(5000, 32, 20), new THREE.ShaderMaterial({ side: THREE.BackSide, depthWrite: false, uniforms: skyU,
    vertexShader: "varying vec3 D;void main(){D=position;gl_Position=projectionMatrix*modelViewMatrix*vec4(position,1.);}",
    fragmentShader: `varying vec3 D;uniform vec3 uTop,uLow,uSunC,uSunD,uMoonD;uniform float uNight,uTime;${NOISE}
void main(){vec3 d=normalize(D);float up=max(d.y,0.);vec3 c=mix(uLow,uTop,pow(smoothstep(-.02,.75,d.y),.55));
float s=max(dot(d,uSunD),0.);c+=uSunC*(pow(s,6.)*.12+pow(s,60.)*.3+smoothstep(.9994,.9997,s)*14.)*(1.-uNight);
vec2 uv=d.xz/(d.y+.12);float cl=f2(uv*.9+uTime*.004),cloud=smoothstep(.5,.78,cl)*smoothstep(.02,.22,d.y);
if(uNight>.01){vec3 sp=d*130.,g=floor(sp);float st=h21(g.xy+g.z*7.3),tw=.65+.35*sin(uTime*2.+st*900.);vec3 off=fract(sp)-.5-.25*vec3(sin(st*4e3),cos(st*7e3),sin(st*9e3));c+=step(.988,st)*smoothstep(.17,.02,length(off))*(.3+1.9*fract(st*5e3))*tw*uNight*smoothstep(0.,.3,up)*vec3(.85,.92,1.)*(1.-cloud);
 c+=vec3(.3,.34,.5)*uNight*.05*smoothstep(.35,.0,abs(dot(d,normalize(vec3(.5,.3,-.8)))))*f2(uv*3.);
 float m=dot(d,uMoonD);c+=vec3(.75,.85,1.)*uNight*(smoothstep(.99935,.9995,m)*(1.6-.7*f2(d.xy*70.))+pow(max(m,0.),180.)*.18+pow(max(m,0.),18.)*.035);}
vec3 lit=mix(uLow*1.05,uSunC*.55+uLow*.5,.35+.5*pow(s,3.));c=mix(c,mix(lit,uLow*.62,smoothstep(.62,.95,cl)),cloud*.72*(1.-.75*uNight));
gl_FragColor=vec4(c,1.);
#include <tonemapping_fragment>
#include <colorspace_fragment>
}` }));
  dome.renderOrder = 5; dome.frustumCulled = false; scene.add(dome);

  // ---- heights for the shaders: ground, height of the grass
  const data = new Float32Array(W.N * W.N * 4);
  for (let i = 0; i < W.N * W.N; i++) { data[i * 4] = W.heights[i]; data[i * 4 + 1] = W.tall[i]; }
  const map = new THREE.DataTexture(data, W.N, W.N, THREE.RGBAFormat, THREE.FloatType); map.needsUpdate = true;
  const GROUND = `uniform highp sampler2D uMap;vec2 ground(vec2 p){vec2 u=clamp((p+${W.HALF.toFixed(2)})/${W.STEP.toFixed(3)},0.,${W.N - 2}.),f=fract(u);ivec2 i=ivec2(u);
return mix(mix(texelFetch(uMap,i,0).xy,texelFetch(uMap,i+ivec2(1,0),0).xy,f.x),mix(texelFetch(uMap,i+ivec2(0,1),0).xy,texelFetch(uMap,i+ivec2(1,1),0).xy,f.x),f.y);}`;

  // ---- water
  const water = { uNoise: grain, uMap: { value: map }, uTime: time, uTop: skyU.uTop, uLow: far, uSunC: skyU.uSunC, uSunD: skyU.uSunD, uMoonD: skyU.uMoonD, uNight: skyU.uNight };
  {
    const pos = [], idx = [], n = 110;
    for (let j = 0; j <= n; j++) { const z = -W.HALF + (j / n) * 2 * W.HALF; for (const o of [-W.BANK - 11, W.BANK + 11 + 24 * (1 - smooth(8, 26, abs(z - W.MUD.z)))]) pos.push(W.riverX(z) + o, 0, z); if (j < n) idx.push(j * 2, j * 2 + 2, j * 2 + 1, j * 2 + 1, j * 2 + 2, j * 2 + 3); }
    const m = new THREE.Mesh(geometry(pos, idx), new THREE.ShaderMaterial({ transparent: true, depthWrite: false, side: THREE.DoubleSide, uniforms: water, vertexShader: "varying vec3 P;void main(){P=position;gl_Position=projectionMatrix*modelViewMatrix*vec4(position,1.);}",
      fragmentShader: `varying vec3 P;uniform vec3 uTop,uLow,uSunC,uSunD,uMoonD;uniform float uTime,uNight;${GROUND}${NOISE}
void main(){float depth=-ground(P.xz).x;if(depth<0.)discard;vec3 v=normalize(cameraPosition-P);float dist=length(cameraPosition-P);vec2 a=P.xz*vec2(1.6,.8)+vec2(0.,uTime*.8);
vec2 g=vec2(n2(a+.1)-n2(a-vec2(.1,-.1)),n2(a.yx*1.3+4.)-n2(a.yx*1.3+4.2))+.5*vec2(n2(a*3.1)-n2(a*3.1+.2),n2(a*2.7+9.)-n2(a*2.7+9.2));
vec3 n=normalize(vec3(g.x*1.1,1.+dist*.03,g.y*1.1)),r=reflect(-v,n);r.y=abs(r.y);float f=.04+.96*pow(1.-max(dot(n,v),0.),4.);
vec3 s=mix(uLow,uTop,pow(smoothstep(0.,.7,r.y),.6)),deep=mix(vec3(.05,.075,.06),vec3(.012,.03,.034),smoothstep(0.,1.4,depth))*(uLow*1.4+.02);
vec3 c=mix(deep,s,clamp(f,0.,1.));c+=uSunC*pow(max(dot(r,uSunD),0.),240.)*7.*(1.-uNight)+vec3(.6,.75,1.)*pow(max(dot(r,uMoonD),0.),160.)*1.6*uNight;
float foam=smoothstep(.07,.0,depth+.06*n2(P.xz*4.+uTime*.5)-.03)*.3;c+=foam*uLow*.7;
gl_FragColor=vec4(mix(c,uLow,1.-exp(-pow(dist*.0025,2.))),clamp(smoothstep(0.,.5,depth)*.55+.4*f+.32,0.,.97)*smoothstep(0.,.06,depth));
#include <tonemapping_fragment>
#include <colorspace_fragment>
}` }));
    m.frustumCulled = false; m.renderOrder = 6; scene.add(m);
  }

  // ---- grass: one patch of tufts that follows the view; each tuft finds its own ground, height and wind
  const PATCH = 50, grassU = { uMap: { value: map }, uAt: { value: new THREE.Vector2() }, uPush: { value: [0, 1, 2, 3, 4, 5].map(() => new THREE.Vector4(0, 0, 0, 0)) } };
  let grass;
  function sow() {
    if (grass) { scene.remove(grass); grass.geometry.dispose(); }
    const pos = [], idx = [], colors = [];
    for (let b = 0; b < 6; b++) {
      const a = b * 2.4, r = 0.05 + 0.12 * rnd(), x = cos(a) * r, z = sin(a) * r, w = 0.011 + 0.008 * rnd(), out = 0.12 + 0.3 * rnd(), h = 0.6 + 0.4 * rnd(), wx = -sin(a) * w, wz = cos(a) * w, o = pos.length / 3, t = 0.85 + 0.3 * rnd();
      pos.push(x - wx, 0, z - wz, x + wx, 0, z + wz, x - wx * 0.8 + cos(a) * out * 0.35, h * 0.55, z - wz * 0.8 + sin(a) * out * 0.35, x + wx * 0.8 + cos(a) * out * 0.35, h * 0.55, z + wz * 0.8 + sin(a) * out * 0.35, x + cos(a) * out, h, z + sin(a) * out);
      idx.push(o, o + 1, o + 2, o + 1, o + 3, o + 2, o + 2, o + 3, o + 4);
      for (const k of [0.32, 0.32, 0.8, 0.8, 1.25]) colors.push(k * t, k * t, k * t);
    }
    const g = new THREE.InstancedBufferGeometry(), base = geometry(pos, idx, colors);
    for (const n of ["position", "normal", "color"]) g.setAttribute(n, base.getAttribute(n));
    g.setIndex(base.index); g.instanceCount = q.grass;
    const spot = new Float32Array(q.grass * 4);
    for (let i = 0; i < q.grass; i++) spot.set([rnd() * PATCH, rnd() * PATCH, rnd(), rnd()], i * 4);
    g.setAttribute("spot", new THREE.InstancedBufferAttribute(spot, 4));
    grass = new THREE.Mesh(g, stuff({ side: THREE.DoubleSide }, `diffuseColor.rgb*=mix(vec3(.4,.29,.105),vec3(.17,.17,.055),smoothstep(.45,.72,n2(wp.xz*.09+3.))*.85)*(.75+.5*n2(wp.xz*1.7));`, { uniforms: grassU, head: `attribute vec4 spot;uniform vec2 uAt;uniform vec4 uPush[6];${GROUND}${NOISE}`, vertex: `
{vec2 b=mod(spot.xy-uAt+${PATCH / 2}.,${PATCH}.)-${PATCH / 2}.+uAt;vec2 g=ground(b);float edge=1.-smoothstep(${(PATCH * 0.36).toFixed(1)},${(PATCH * 0.5).toFixed(1)},length(b-uAt)),tall=g.y*(.55+.65*spot.z)*edge;
float a=spot.w*6.283,k=position.y;vec2 l=mat2(cos(a),-sin(a),sin(a),cos(a))*position.xz*(.8+tall);
float gu=n2(b*.07-vec2(uTime*.5*(1.+uWind),0.))*.8+.2*sin(uTime*2.6+b.x*.7+spot.z*4.);l+=vec2(.75,.28)*gu*uWind*k*k*(.35+tall*.75);float down=1.;
for(int i=0;i<6;i++){vec2 d=b-uPush[i].xy;float f=(1.-smoothstep(uPush[i].z*.3,uPush[i].z,length(d)))*uPush[i].w;l+=normalize(d+.001)*f*k*.6;down-=f*.55;}
transformed=vec3(b.x+l.x,g.x-.04+k*tall*max(down,.15),b.y+l.y);if(tall<.09)transformed=vec3(0.,-50.,0.);}` }));
    grass.material.onBeforeCompile = ((was) => (s) => { was(s); s.vertexShader = s.vertexShader.replace("#include <beginnormal_vertex>", "vec3 objectNormal=normalize(vec3(normal.x*.25,1.,normal.z*.25));")
      ; s.fragmentShader = s.fragmentShader.replace("#include <normal_fragment_begin>", "vec3 normal=normalize(vNormal),nonPerturbedNormal=normal;float faceDirection=1.;"); })(grass.material.onBeforeCompile);
    grass.frustumCulled = false; grass.receiveShadow = true; scene.add(grass);
  }
  sow();

  // ---- shapes made of parts
  function builder() {
    const pos = [], idx = [], colors = [], nrm = [];
    const at = (p, n, c) => { pos.push(...p); nrm.push(...n); colors.push(...c); return pos.length / 3 - 1; };
    return { pos, idx, colors, nrm, at, done: () => geometry(pos, idx, colors, nrm),
      limb(a, b, ra, rb, c, sides = 5, c2 = c) { // a tapered stick
        const d = new V3(...b).sub(new V3(...a)).normalize(), u = new V3(0, abs(d.y) > 0.9 ? 0 : 1, abs(d.y) > 0.9 ? 1 : 0).cross(d).normalize(), v = d.clone().cross(u), o = pos.length / 3;
        for (let i = 0; i < sides; i++) { const t = (i / sides) * 2 * PI, n = u.clone().multiplyScalar(cos(t)).addScaledVector(v, sin(t)); at([a[0] + n.x * ra, a[1] + n.y * ra, a[2] + n.z * ra], n.toArray(), c); at([b[0] + n.x * rb, b[1] + n.y * rb, b[2] + n.z * rb], n.toArray(), c2); }
        for (let i = 0; i < sides; i++) { const p = o + i * 2, r = o + ((i + 1) % sides) * 2; idx.push(p, r, p + 1, r, r + 1, p + 1); }
      } };
  }
  const bark = `{float b=n2(vec2(atan(op.z,op.x)*5.,op.y*2.2))*.6+n2(vec2(atan(op.z,op.x)*13.,op.y*7.))*.4;diffuseColor.rgb*=.55+.9*b;}`;
  function pine(seed, plain) { // plain: for trees far away
    const r = W.random(seed), b = builder(), H = 8.5 + r() * 2.5, lean = (r() - 0.5) * 0.5, trunk = [0.13, 0.082, 0.055];
    b.limb([0, -0.4, 0], [lean * 0.4, H * 0.5, 0], 0.24, 0.15, trunk, 7); b.limb([lean * 0.4, H * 0.5, 0], [lean, H, 0], 0.15, 0.02, trunk, 6);
    const cuts = plain ? 2 : 3;
    for (let k = 0, y = 1.5 + r(); y < H; y += (plain ? 0.85 : 0.44) + 0.25 * r(), k++) {
      const s = 1 - y / H, reach = (0.35 + 2.5 * s ** 0.75) * (0.75 + 0.4 * r()), n = plain ? 5 : 5 + floor(r() * 2);
      for (let i = 0; i < n; i++) {
        const a = k * 1.3 + (i / n) * 2 * PI + r() * 0.5, dx = cos(a), dz = sin(a), long = reach * (0.7 + 0.45 * r()), cx = lean * (y / H), fall = 0.22 + 0.28 * r(), g = 0.7 + 0.6 * r();
        // a bough: a ridge with needles hanging on both sides, ragged at the edge
        let last = null;
        for (let j = 0; j <= cuts; j++) {
          const t = j / cuts, d = long * t, w = (0.12 + 0.42 * long * 0.45 * sin(PI * min(1, t * 0.8 + 0.18))) * (j === cuts ? 0.05 : 0.75 + 0.5 * r()), yy = y + 0.12 * d - fall * d * t, light = (0.55 + 0.6 * t) * g;
          const c = [0.034 * light, 0.062 * light, 0.026 * light], n1 = [dx * 0.45 * t, 0.85, dz * 0.45 * t], row = [
            b.at([cx + dx * d, yy + 0.05, dz * d], n1, c.map((v) => v * 1.15)), b.at([cx + dx * d - dz * w, yy - w * 0.42, dz * d + dx * w], [n1[0] - dz * 0.5, 0.6, n1[2] + dx * 0.5], c), b.at([cx + dx * d + dz * w, yy - w * 0.42, dz * d - dx * w], [n1[0] + dz * 0.5, 0.6, n1[2] - dx * 0.5], c)];
          if (last) b.idx.push(last[0], last[1], row[0], last[1], row[1], row[0], last[0], row[0], last[2], last[2], row[0], row[2]);
          last = row;
        }
      }
    }
    return b.done();
  }
  function deadTree(seed) {
    const r = W.random(seed), b = builder();
    (function grow(p, d, len, w, depth) {
      const e = [p[0] + d[0] * len, p[1] + d[1] * len, p[2] + d[2] * len], c = [0.17, 0.145, 0.12];
      b.limb(p, e, w, w * 0.68, c, depth > 2 ? 7 : 4);
      if (!depth) return;
      for (let i = 0, n = depth > 3 ? 2 : 2 + floor(r() * 2); i < n; i++) { const v = new V3(d[0] + (r() - 0.5) * 1.5, d[1] + (r() - 0.35) * 0.9, d[2] + (r() - 0.5) * 1.5).normalize(); grow(e, v.toArray(), len * (0.62 + 0.25 * r()), w * 0.62, depth - 1); }
    })([0, -0.3, 0], [0.08, 1, 0.05], 2.1, 0.3, 4);
    return b.done();
  }
  const leafy = stuff({ side: THREE.DoubleSide }, `diffuseColor.rgb*=.7+.6*n2(wp.xz*7.+wp.y*5.);`, { vertex: `transformed.xz+=position.y*position.y*.0022*uWind*vec2(sin(uTime*1.3+instanceMatrix[3].x),cos(uTime*1.1+instanceMatrix[3].z));transformed.y+=.04*uWind*sin(uTime*2.3+position.x*2.+position.z*3.)*min(length(position.xz),2.);` });
  leafy.onBeforeCompile = ((was) => (s) => { was(s); s.fragmentShader = s.fragmentShader.replace("#include <normal_fragment_begin>", "vec3 normal=normalize(vNormal),nonPerturbedNormal=normal;float faceDirection=1.;"); })(leafy.onBeforeCompile);
  const wood = stuff({}, bark), living = W.trees.filter((t) => !t.dead);
  // Trees nearby are full and throw shadows; the others are plainer. The two lists change as you walk.
  const groves = [0, 1, 2].map((kind) => { const list = living.filter((t) => t.kind === kind), tint = (o) => col(0.8 + 0.45 * o.tint, 0.85 + 0.25 * o.tint, 0.8), near = many(pine(30 + kind), leafy, list, true, tint), far = many(pine(30 + kind, true), leafy, list, true, tint); far.castShadow = false; return { list, near, far, tint }; });
  let sorted = null;
  function sortTrees(x, z) {
    if (sorted && hypot(sorted[0] - x, sorted[1] - z) < 5) return;
    sorted = [x, z];
    for (const g of groves) {
      let a = 0, b = 0;
      for (const t of g.list) { const m = hypot(t.x - x, t.z - z) < q.near ? g.near : g.far, i = m === g.near ? a++ : b++; m.setMatrixAt(i, matrix(t)); m.setColorAt(i, g.tint(t)); }
      g.near.count = a; g.far.count = b;
      for (const m of [g.near, g.far]) { m.instanceMatrix.needsUpdate = true; m.instanceColor.needsUpdate = true; }
    }
  }
  W.trees.filter((t) => t.dead).forEach((t) => many(deadTree(50 + t.kind), wood, [t]));
  const ROCK = `{vec3 p=wp;float a=f2(p.xz*.8+p.y*.5),b=n2(vec2(p.x+p.z,p.y*3.)*1.4),c=(n2(p.xy*8.)+n2(p.zy*8.+5.))*.5;diffuseColor.rgb*=.5+.6*a+.3*b+.25*c;
float up=normalize(cross(dFdx(wp),dFdy(wp))).y;float li=smoothstep(.55,.75,f2(p.xz*1.3+p.y))*smoothstep(.1,.7,abs(up));diffuseColor.rgb=mix(diffuseColor.rgb,vec3(.16,.155,.06)*(.6+.7*c),li*.7);}`, stone = stuff({}, ROCK);
  function boulder(seed, cell = 0.17) {
    const m = W.surface((x, y, z) => hypot(x / 1.05, y / 0.72, z / 0.85) - 1 + (0.5 - noise(x * 1.3 + seed, y * 1.5 + 9, z * 1.3 + 5)) * 0.75 + (0.5 - noise(x * 3.4 + seed, y * 3.4, z * 3.4 + 2)) * 0.18, [-1.6, -1.2, -1.5], [1.6, 1.4, 1.5], cell);
    return geometry(m.positions, m.indices, Array.from(m.positions, (_, i) => [0.23, 0.215, 0.195][i % 3]));
  }
  for (const kind of [0, 1, 2]) many(boulder(20 + kind * 9), stone, W.rocks.filter((r) => r.kind === kind));
  { // the crag with the hollow
    const m = W.surface(W.crag, [CRAG.x - 7, CRAG.y - 1.4, CRAG.z - 13], [CRAG.x + 12.5, CRAG.y + 9.6, CRAG.z + 13], 0.4);
    const mesh = new THREE.Mesh(geometry(m.positions, m.indices, Array.from(m.positions, (_, i) => [0.27, 0.235, 0.195][i % 3])), stone);
    mesh.castShadow = mesh.receiveShadow = true; scene.add(mesh);
  }
  { // reeds, berry bushes
    const b = builder();
    for (let i = 0; i < 16; i++) { const a = rnd() * 6.28, r = rnd() * 0.45, x = cos(a) * r, z = sin(a) * r, h = 1 + rnd() * 0.9, l = 0.1 + rnd() * 0.2; b.limb([x, -0.3, z], [x + cos(a) * l, h, z + sin(a) * l], 0.014, 0.006, [0.1, 0.105, 0.035], 3, [0.24, 0.2, 0.08]); if (i % 3 === 0) b.limb([x + cos(a) * l * 0.9, h * 0.9, z + sin(a) * l * 0.9], [x + cos(a) * l * 1.05, h * 1.08, z + sin(a) * l * 1.05], 0.021, 0.017, [0.085, 0.045, 0.02], 5); }
    many(b.done(), stuff({ side: THREE.DoubleSide }, "", { vertex: "transformed.x+=.09*uWind*position.y*position.y*sin(uTime*1.9+instanceMatrix[3].z*.8);transformed*=smoothstep(1.6,3.2,distance(instanceMatrix[3].xz,cameraPosition.xz));" }), W.reeds, false);
  }
  const bushes = W.items.filter((i) => i.kind === "berries").map((i) => ({ ...i, size: 1 }));
  { // leaves as small folded diamonds on a dome, berries between them
    const b = builder(), fruit = builder();
    for (let i = 0; i < 190; i++) {
      const a = rnd() * 6.28, k = rnd(), r = 0.62 * Math.sqrt(1 - k * k * 0.85) * (0.75 + 0.3 * rnd()), p = new V3(cos(a) * r, 0.08 + k * 0.62, sin(a) * r), n = new V3(p.x, 0.35 + k, p.z).normalize(), u = new V3(rnd() - 0.5, rnd() - 0.5, rnd() - 0.5).cross(n).normalize().multiplyScalar(0.085), v = u.clone().cross(n).multiplyScalar(0.55), g = 0.6 + 0.7 * rnd();
      const c = rnd() < 0.2 ? [0.2 * g, 0.075 * g, 0.03 * g] : [0.05 * g, 0.075 * g, 0.026 * g], q = [p.clone().add(u), p.clone().add(v), p.clone().sub(u), p.clone().sub(v)].map((x) => b.at(x.toArray(), n.toArray(), c));
      b.idx.push(q[0], q[1], q[2], q[0], q[2], q[3]);
      if (i % 4 === 0) { const s = p.addScaledVector(n, 0.03).toArray(); fruit.limb([s[0], s[1] - 0.022, s[2]], [s[0], s[1] + 0.022, s[2]], 0.028, 0.02, [0.42, 0.02, 0.03], 5); }
    }
    many(b.done(), leafy, bushes);
    var berries = many(fruit.done(), stuff({}, ""), bushes, false);
  }

  // ---- things on the ground
  const stick = (seed) => { const r = W.random(seed), b = builder(), c = [0.15, 0.105, 0.07]; let p = [-0.95, 0.06, 0]; for (let i = 0; i < 4; i++) { const e = [p[0] + 0.48, 0.05 + r() * 0.1, p[2] + (r() - 0.5) * 0.2]; b.limb(p, e, 0.045 - i * 0.008, 0.038 - i * 0.008, c, 6); if (i) for (let k = 0; k < 3; k++) { // side twigs, each with a few finer ones
      const m = p.map((v, j) => v + (e[j] - v) * r()), a = r() * 6.28, l = 0.28 + r() * 0.3, t = [m[0] + l * 0.8, m[1] + sin(a) * l * 0.55 + 0.02, m[2] + cos(a) * l * 0.75];
      b.limb(m, t, 0.017, 0.007, c, 4);
      for (let f = 0; f < 3; f++) { const q = m.map((v, j) => v + (t[j] - v) * (0.35 + 0.3 * f)), u = r() * 6.28; b.limb(q, [q[0] + 0.16 + r() * 0.12, q[1] + sin(u) * 0.13, q[2] + cos(u) * 0.13], 0.007, 0.003, c, 3); }
    } p = e; } return b.done(); };
  const sheaf = (() => { const b = builder(); for (let i = 0; i < 46; i++) { const a = rnd() * 6.28, r = rnd() * 0.16, l = 0.12 + rnd() * 0.32; b.limb([cos(a) * r, 0, sin(a) * r], [cos(a) * (r + l), 0.55 + rnd() * 0.45, sin(a) * (r + l)], 0.009, 0.004, [0.3, 0.2, 0.07], 3, [0.62, 0.45, 0.18]); } return b.done(); })();
  const mats = { plain: stuff({}, ""), two: stuff({ side: THREE.DoubleSide }, "") };
  const heap = (geo, mat, n) => { const m = new THREE.InstancedMesh(geo, mat, n); m.castShadow = m.receiveShadow = true; m.frustumCulled = false; m.count = 0; scene.add(m); return m; };
  const loose = { branch: heap(stick(4), wood, 60), straw: heap(sheaf, mats.two, 20), stone: heap(boulder(77, 0.3), stone, 80) };
  const wall = heap(stick(8), wood, 6), beds = heap((() => { const b = builder(); for (let i = 0; i < 90; i++) { const a = rnd() * 6.28, r = rnd() * 0.75, t = rnd() * 6.28, h = 0.03 + rnd() * 0.12; b.limb([cos(a) * r, h, sin(a) * r * 0.7], [cos(a) * r + cos(t) * 0.4, h + rnd() * 0.06, sin(a) * r * 0.7 + sin(t) * 0.4], 0.01, 0.005, [0.42, 0.3, 0.11], 3, [0.6, 0.45, 0.19]); } return b.done(); })(), mats.two, 3), flying = heap(loose.stone.geometry, stone, 8);
  { // small footprints in the mud
    const c = document.createElement("canvas"), x = c.getContext("2d"); c.width = 64; c.height = 128;
    x.shadowColor = "#e8c9a0"; x.shadowBlur = 5; x.shadowOffsetX = 2; x.shadowOffsetY = 3; x.fillStyle = "#1c120a";
    for (let pass = 0; pass < 2; pass++, x.shadowColor = "transparent") for (const [a, b, r, l] of [[32, 98, 13, 17], [34, 60, 16, 20], [27, 78, 9, 24], [18, 32, 7, 7], [31, 29, 5, 5], [41, 32, 4.5, 4.5], [49, 38, 4, 4], [55, 46, 3.5, 3.5]]) { x.beginPath(); x.ellipse(a, b, r, l, 0, 0, 7); x.fill(); } // heel, ball, outer edge, toes
    const m = new THREE.MeshLambertMaterial({ map: new THREE.CanvasTexture(c), transparent: true, depthWrite: false, polygonOffset: true, polygonOffsetFactor: -4 }), geo = new THREE.PlaneGeometry(0.17, 0.3).rotateX(-PI / 2);
    G.TRACKS.forEach((t, i) => { const n = G.TRACKS[min(i + 1, 15)], l = G.TRACKS[max(i - 1, 0)], a = atan2(n.x - l.x, n.z - l.z), f = new THREE.Mesh(geo, m); f.position.set(t.x + cos(a) * 0.11 * t.side, height(t.x, t.z) + 0.02, t.z - sin(a) * 0.11 * t.side); f.rotation.y = a + PI; f.scale.x = t.side; m.side = THREE.DoubleSide; scene.add(f); });
  }

  // ---- bodies that bend: each point follows the bones it is close to, measured in thicknesses of the limb
  function rig(geo, bones, material, tweak) {
    const p = geo.getAttribute("position"), si = new Uint16Array(p.count * 4), sw = new Float32Array(p.count * 4), w = new Float32Array(bones.length);
    for (let i = 0; i < p.count; i++) {
      const x = p.getX(i), y = p.getY(i), z = p.getZ(i);
      let best = 1e9;
      bones.forEach((b, k) => {
        const [ax, ay, az] = b.at, dx = b.to[0] - ax, dy = b.to[1] - ay, dz = b.to[2] - az, t = clamp(((x - ax) * dx + (y - ay) * dy + (z - az) * dz) / (dx * dx + dy * dy + dz * dz));
        w[k] = hypot(x - ax - dx * t, y - ay - dy * t, z - az - dz * t) / b.r + (b.side ? max(0, -x * b.side + 0.01) * 60 : 0);
        best = min(best, w[k]);
      });
      for (let k = 0; k < w.length; k++) w[k] = Math.exp(-7 * (w[k] - best));
      tweak?.(w, x, y, z, i);
      const top = Array.from(w.keys()).sort((a, b) => w[b] - w[a]).slice(0, 4), sum = top.reduce((s, k) => s + w[k], 0);
      top.forEach((k, n) => { si[i * 4 + n] = k; sw[i * 4 + n] = w[k] / sum; });
    }
    geo.setAttribute("skinIndex", new THREE.BufferAttribute(si, 4)); geo.setAttribute("skinWeight", new THREE.BufferAttribute(sw, 4));
    return () => {
      const made = bones.map((b) => { const o = new THREE.Bone(); o.name = b.name; return o; }), by = {};
      bones.forEach((b, k) => { by[b.name] = made[k]; const up = bones.find((x) => x.name === b.up); made[k].position.set(...b.at.map((v, i) => v - (up ? up.at[i] : 0))); if (up) made[bones.indexOf(up)].add(made[k]); });
      const mesh = new THREE.SkinnedMesh(geo, material), root = new THREE.Group();
      mesh.add(made[0]); mesh.bind(new THREE.Skeleton(made)); mesh.castShadow = mesh.receiveShadow = true; mesh.frustumCulled = false;
      root.add(mesh); root.rotation.order = "YXZ"; scene.add(root);
      return { root, mesh, bone: by, rest: Object.fromEntries(bones.map((b) => [b.name, b])), now: {} };
    };
  }
  // Turns joints toward the asked angles smoothly. want: { bone: [x, y, z] }
  function bend(r, want, k) { for (const n in r.bone) { const a = want[n] || [0, 0, 0], b = r.bone[n].rotation; b.x += (a[0] - b.x) * k; b.y += ((a[1] || 0) - b.y) * k; b.z += ((a[2] || 0) - b.z) * k; } }

  // ---- the Immortal, from the character editor
  let hero = null;
  function setHero(made, colors, f) { // made: RadiciBody.assemble(); f: its figure, for the joints. The body is in cm, x forward, z up.
    const count = made.sections.reduce((s, x) => s + x.positions.length / 3, 0), pos = new Float32Array(count * 3), nrm = new Float32Array(count * 3), color = new Float32Array(count * 3), kind = new Float32Array(count), idx = [];
    let v = 0;
    for (const s of made.sections) {
      const first = v;
      for (let i = 0; i < s.positions.length; i += 3, v++) {
        pos.set([s.positions[i + 1] / 100, s.positions[i + 2] / 100, s.positions[i] / 100], v * 3); nrm.set([s.normals[i + 1], s.normals[i + 2], s.normals[i]], v * 3);
        const c = colors[s.classes[i / 3]] || colors[s.surface], l = 0.45 + 0.55 * s.light[i / 3];
        color.set([c[0] * l, c[1] * l, c[2] * l], v * 3); kind[v] = s.surface;
      }
      for (const i of s.indices) idx.push(first + i);
    }
    const geo = geometry(pos, idx, color, nrm), S = f.S / 100, hip = f.hipHalf / 100, sh = f.shoulder / 100, crotch = f.crotch / 100, torso = f.torso / 100, at = (t) => crotch + torso * t, deg = PI / 180;
    geo.setAttribute("kind", new THREE.BufferAttribute(kind, 1));
    const bones = [{ name: "hips", at: [0, crotch + 0.05 * S, 0], to: [0, at(0.3), 0], r: 0.13 * S / 1.8 }, { name: "spine", up: "hips", at: [0, at(0.36), 0], to: [0, at(0.6), 0], r: 0.13 * S / 1.8 }, { name: "chest", up: "spine", at: [0, at(0.62), 0], to: [0, at(0.96), 0], r: 0.15 * S / 1.8 },
      { name: "head", up: "chest", at: [0, at(1.06), -0.01], to: [0, S * 0.95, 0.01], r: 0.09 * S / 1.8 }];
    for (const [n, side] of [["L", 1], ["R", -1]]) {
      const joint = [side * (sh - 0.02 * S), at(0.93), -0.01 * S], dir = (z, a, len, from) => { const d = [side * sin(a * deg), -cos(a * deg), z], l = hypot(...d); return from.map((c, i) => c + (d[i] / l) * len); };
      const elbow = dir(0.06, 27, S * 0.186, joint), wrist = dir(0.16, 21, S * 0.146, elbow), tip = dir(0.1, 18, S * 0.1, wrist), thigh = [side * hip * 0.5, crotch + 0.045 * S, 0], knee = [side * hip * 0.42, crotch * 0.605, 0.006 * S], ankle = [side * hip * 0.4, 0.045 * S, -0.004 * S];
      bones.push({ name: "arm" + n, up: "chest", at: joint, to: elbow, r: 0.045, side }, { name: "fore" + n, up: "arm" + n, at: elbow, to: wrist, r: 0.036, side }, { name: "hand" + n, up: "fore" + n, at: wrist, to: tip, r: 0.036, side },
        { name: "leg" + n, up: "hips", at: thigh, to: knee, r: 0.085, side }, { name: "shin" + n, up: "leg" + n, at: knee, to: ankle, r: 0.055, side }, { name: "foot" + n, up: "shin" + n, at: ankle, to: [ankle[0], 0.02, 0.1 * S], r: 0.045, side });
    }
    const I = Object.fromEntries(bones.map((b, i) => [b.name, i])), neck = at(1.06);
    const make = rig(geo, bones, stuff({}, `{float g=(n2(op.xy*55.)+n2(op.zy*55.+3.))*.5,h=n2(vec2(atan(op.x,op.z)*22.,op.y*24.));if(kk>1.5&&kk<2.5)diffuseColor.rgb*=.45+1.1*h;else if(kk>6.5)diffuseColor.rgb*=.6+.7*g;else diffuseColor.rgb*=.95+.1*g;}`.replaceAll("kk", "vKind"), { head: "attribute float kind;varying float vKind;", vertex: "vKind=kind;" }), (w, x, y, z, i) => {
      if (kind[i] === 4 || kind[i] === 5 || kind[i] === 6 || kind[i] === 1 || kind[i] === 11 || (y > neck + 0.05)) { w.fill(0); w[I.head] = 1; }
      else if (kind[i] === 2) { const k = smooth(neck - 0.08, neck + 0.05, y); w.fill(0); w[I.head] = k + 0.001; w[I.chest] = 1 - k; }
      else if ((kind[i] === 7 || kind[i] === 8) && y < crotch + 0.06 * S && y > 0.3 * S && ["arm", "fore", "hand"].every((b) => w[I[b + "L"]] + w[I[b + "R"]] < 0.4)) { // the hem of a tunic, never a sleeve
         const k = smooth(-0.05, 0.05, x), d = 0.35 + 0.5 * smooth(crotch + 0.05 * S, crotch - 0.12 * S, y); w.fill(0); w[I.hips] = 1 - d; w[I.legL] = d * k; w[I.legR] = d * (1 - k); }
    });
    const old = hero;
    hero = make();
    const m = hero.mesh.material, was = m.onBeforeCompile;
    m.onBeforeCompile = (s) => { was(s); s.fragmentShader = s.fragmentShader.replace("varying vec3 wp,op;", "varying vec3 wp,op;varying float vKind;"); };
    hero.leg = [bones[I.legL].at[1] - bones[I.shinL].at[1], bones[I.shinL].at[1] - bones[I.footL].at[1], bones[I.footL].at[1]];
    hero.hipY = bones[I.legL].at[1]; hero.S = S;
    if (old) { scene.remove(old.root); old.mesh.geometry.dispose(); }
  }
  let stride = 0, lowered = 0;
  function poseHero(s, dt) {
    const p = s.p, r = hero, run = smooth(3.2, 5, p.speed), go = smooth(0.05, 1.2, p.speed), T = s.t;
    stride += p.speed * dt * (p.crouch ? 3.4 : lerp(2.75, 1.95, run));
    const A = go * (p.crouch ? 0.42 : lerp(0.5, 0.92, run)), want = {}, act = p.act?.type, busy = act ? min(1, p.act.t * 4) : 0, low = act && act !== "build" ? 1 : 0, c = p.crouch ? 1 : low * busy, reach = act ? 0.5 + 0.5 * sin(p.act.t * 7) : 0, breath = sin(T * 1.7) * 0.02;
    const legs = [];
    for (const [n, side] of [["L", 1], ["R", -1]]) {
      const ph = stride + (side > 0 ? 0 : PI), hip = lerp(A * sin(ph) + 0.1 * run, 1.25 + 0.55 * A * sin(ph) - (side < 0 && c && !go ? 0.55 : 0), c), knee = lerp(0.06 + go * max(0, cos(ph)) * lerp(0.85, 1.55, run) + 0.25 * run, 1.85 + 0.3 * A * cos(ph) + (side < 0 && c && !go ? 0.35 : 0), c);
      want["leg" + n] = [p.air ? -0.7 : -hip, 0, side * 0.04 * c]; want["shin" + n] = [p.air ? 1.1 : knee]; want["foot" + n] = [clamp((hip - knee) * (c ? 0.95 : 0.55), -0.9, 0.6)];
      legs.push(r.leg[0] * cos(hip) + r.leg[1] * cos(hip - knee) + r.leg[2]);
      want["arm" + n] = [A * 0.75 * sin(ph) * (1 - c * 0.5) + 0.05 - 0.75 * c, 0, -side * (0.3 - 0.12 * run)]; want["fore" + n] = [-0.22 - go * 0.15 - 1.15 * run - 0.75 * c]; want["hand" + n] = [0, 0, side * 0.1];
    }
    const lean = 0.06 * go + 0.2 * run + 0.42 * c;
    want.hips = [lean * 0.45, sin(stride) * 0.09 * go]; want.spine = [lean * 0.35 + breath]; want.chest = [lean * 0.3 + breath, -sin(stride) * 0.16 * go]; want.head = [-lean * 0.75, clamp(s.lookSide || 0, -0.7, 0.7) * (1 - go * 0.5)];
    if (act) for (const n of ["L", "R"]) { want["arm" + n][0] = lerp(want["arm" + n][0], act === "build" ? -2.1 : act === "eat" && n === "R" ? -0.9 : -1.15, busy); want["fore" + n][0] = lerp(want["fore" + n][0], act === "eat" && n === "R" ? -1.2 - 0.9 * reach : act === "drink" ? -0.6 - 1.2 * reach : -0.35 - 0.4 * reach, busy); }
    if (p.threw && T - p.threw < 0.55) { const k = (T - p.threw) / 0.55; want.armR = [k < 0.3 ? -2.9 : -1.1, 0, 0.2]; want.foreR = [k < 0.3 ? -1.3 : -0.1]; want.chest[1] = k < 0.3 ? -0.5 : 0.45; }
    if (G.night(s) && !go && !act) for (const n of ["L", "R"]) { const side = n === "L" ? 1 : -1; want["arm" + n] = [-0.55 - 0.5 * c, 0, -side * 0.45]; want["fore" + n] = [-1.75 + 0.03 * sin(T * 21), 0, -side * 0.7]; } // holding themself against the cold
    bend(r, want, min(1, dt * (p.threw && T - p.threw < 0.55 ? 24 : 13)));
    lowered += (max(...legs) - (r.leg[0] + r.leg[1] + r.leg[2]) - lowered) * min(1, dt * 14);
    r.root.position.set(p.x, p.y + lowered - 0.01, p.z); r.root.rotation.y = p.yaw;
  }

  // ---- the hyenas
  const HB = (() => {
    const legs = [];
    for (const [n, side] of [["L", 1], ["R", -1]]) for (const [f, z, y, r] of [["F", 0.33, 0.66, 0.075], ["B", -0.42, 0.56, 0.085]]) legs.push({ name: `up${f}${n}`, up: "body", at: [side * 0.1, y, z], to: [side * 0.105, y * 0.52, z + (f === "F" ? -0.05 : 0.06)], r, side }, { name: `low${f}${n}`, up: `up${f}${n}`, at: [side * 0.105, y * 0.52, z + (f === "F" ? -0.05 : 0.06)], to: [side * 0.105, 0.03, z + (f === "F" ? 0.02 : -0.03)], r: 0.045, side });
    return [{ name: "body", at: [0, 0.62, -0.05], to: [0, 0.68, 0.3], r: 0.17 }, { name: "rump", up: "body", at: [0, 0.6, -0.12], to: [0, 0.56, -0.45], r: 0.16 }, { name: "neck", up: "body", at: [0, 0.76, 0.4], to: [0, 0.9, 0.62], r: 0.12 }, { name: "head", up: "neck", at: [0, 0.92, 0.66], to: [0, 0.88, 0.92], r: 0.1 }, { name: "tail", up: "rump", at: [0, 0.6, -0.55], to: [0, 0.36, -0.7], r: 0.05 }, ...legs];
  })();
  const newHyena = (() => {
    const cap = (x, y, z, a, b, ra, rb) => { const d = b.map((v, i) => v - a[i]), t = clamp(((x - a[0]) * d[0] + (y - a[1]) * d[1] + (z - a[2]) * d[2]) / (d[0] ** 2 + d[1] ** 2 + d[2] ** 2)); return hypot(x - a[0] - d[0] * t, y - a[1] - d[1] * t, z - a[2] - d[2] * t) - ra - (rb - ra) * t; };
    const join = (a, b, k) => { const h = clamp(0.5 + (b - a) / (2 * k)); return b + (a - b) * h - k * h * (1 - h); };
    const field = (sx, y, z) => {
      const x = abs(sx);
      let d = cap(x * 1.12, y, z, [0, 0.59, -0.36], [0, 0.68, 0.28], 0.165, 0.2);
      d = join(d, cap(x, y, z, [0, 0.74, 0.32], [0, 0.93, 0.66], 0.145, 0.095), 0.08);
      d = join(d, cap(x, y, z, [0, 0.93, 0.68], [0, 0.875, 0.92], 0.098, 0.055), 0.04);
      d = join(d, cap(x, y, z, [0.075, 1.0, 0.65], [0.1, 1.085, 0.63], 0.042, 0.03), 0.02);
      d = join(d, cap(x * 2.2, y, z, [0, 0.9, 0.3], [0, 1.02, 0.52], 0.05, 0.05), 0.05);
      d = join(d, cap(x, y, z, [0, 0.6, -0.52], [0, 0.34, -0.68], 0.032, 0.045), 0.04);
      for (const b of HB) if (b.side > 0) d = join(d, cap(x, y, z, b.at, b.to, b.r * (b.name[0] === "u" ? 1.05 : 0.9), b.name[0] === "u" ? 0.048 : 0.032), 0.035);
      for (const [z0, k] of [[0.36, 1], [-0.44, 1]]) d = join(d, cap(x, y, z, [0.105, 0.03, z0], [0.105, 0.025, z0 + 0.07], 0.036, 0.03), 0.02);
      return d + (0.5 - noise(sx * 16 + 40, y * 16, z * 9 + 40)) * 0.02;
    };
    const m = W.surface(field, [-0.36, -0.06, -0.82], [0.36, 1.2, 1.04], 0.034), colors = [], p = m.positions;
    for (let i = 0; i < p.length; i += 3) {
      const [x, y, z] = [p[i], p[i + 1], p[i + 2]], c = col(0.3, 0.215, 0.13).lerp(col(0.16, 0.12, 0.08), smooth(0.45, 0.85, y) * 0.35);
      const spot = smooth(0.62, 0.7, noise(x * 11 + 9, y * 11, z * 11 + 20)) * smooth(0.22, 0.4, y) * smooth(0.62, 0.45, z);
      c.lerp(col(0.055, 0.038, 0.026), max(spot * 0.85, smooth(0.36, 0.12, y) * 0.75, smooth(0.8, 0.9, z), y > 1.03 ? 0.8 : 0, smooth(0.42, 0.34, y) * smooth(-0.56, -0.6, z)));
      if (abs(x) < 0.05 && y > 0.82 && z > -0.2 && z < 0.6) c.lerp(col(0.1, 0.07, 0.045), 0.6);
      colors.push(c.r, c.g, c.b);
    }
    return rig(geometry(p, m.indices, colors), HB, stuff({}, "diffuseColor.rgb*=.6+.8*n2(vec2(op.x+op.z*1.4,op.y*2.)*42.);"));
  })();
  const shine = new THREE.MeshBasicMaterial({ color: 0xffffff, fog: false }), hyenas = Array.from({ length: 4 }, () => {
    const h = newHyena();
    h.eyes = [1, -1].map((s) => { const e = new THREE.Mesh(new THREE.SphereGeometry(0.014, 8, 6), shine.clone()); e.position.set(s * 0.062, 0.045, 0.115); h.bone.head.add(e); return e; });
    h.phase = rnd() * 6; h.root.visible = false;
    return h;
  });
  function poseHyenas(s, dt, eye) {
    hyenas.forEach((h, i) => {
      const o = s.hyenas[i];
      h.root.visible = !!o && o.mood !== "gone";
      if (!h.root.visible) return;
      const run = smooth(3, 5.5, o.speed), go = smooth(0.05, 0.8, o.speed), want = {};
      h.phase += o.speed * dt * lerp(4.2, 2.5, run);
      for (const [n, k] of [["FL", 0], ["BR", lerp(0.4, 2.6, run)], ["FR", lerp(PI, 0.7, run)], ["BL", lerp(PI + 0.4, 3.3, run)]]) {
        const a = h.phase + k, swing = go * lerp(0.36, 0.8, run) * sin(a), lift = go * max(0, cos(a)) * lerp(0.6, 1.2, run), front = n[0] === "F" ? 1 : -1;
        want["up" + n] = [-swing - (front < 0 ? lift * 0.4 : 0)]; want["low" + n] = [front > 0 ? lift : lift * 0.7];
      }
      const down = o.mood === "sniff" ? 0.75 + 0.15 * sin(s.t * 3 + i) : o.mood === "roam" ? 0.35 + 0.3 * sin(s.t * 0.7 + i * 2) : o.mood === "stare" ? -0.35 : 0.1;
      want.body = [0.05 * sin(h.phase * 2) * run]; want.neck = [down, o.mood === "sniff" ? 0.3 * sin(s.t * 1.3 + i) : 0]; want.head = [-down * 0.3]; want.tail = [o.mood === "flee" ? -0.5 : o.mood === "hunt" ? 1.5 : 0.2 * sin(s.t * 3), 0]; want.rump = [o.mood === "flee" ? 0.15 : 0];
      bend(h, want, min(1, dt * 12));
      const y = height(o.x, o.z), ahead = height(o.x + sin(o.yaw) * 0.4, o.z + cos(o.yaw) * 0.4), back = height(o.x - sin(o.yaw) * 0.4, o.z - cos(o.yaw) * 0.4);
      h.root.position.set(o.x, max(y, -0.35) + abs(sin(h.phase)) * 0.05 * run, o.z); h.root.rotation.y = o.yaw; h.root.rotation.x = -Math.atan((ahead - back) / 0.8); h.root.scale.setScalar(1.08 + 0.05 * i);
      const f = max(0, sin(o.yaw) * (eye.x - o.x) + cos(o.yaw) * (eye.z - o.z)) / (hypot(eye.x - o.x, eye.z - o.z) || 1), glow = skyU.uNight.value * smooth(0.25, 0.8, f);
      for (const e of h.eyes) { e.material.color.setRGB(0.01 + 1.5 * glow, 0.01 + 1.7 * glow, 0.01 + 0.7 * glow); e.scale.setScalar(1 + glow * clamp(hypot(eye.x - o.x, eye.z - o.z) / 16, 0, 1.8)); }
    });
  }

  // ---- light through the day. hour: sky above, horizon, light, strength, sky light, ground light, fog, exposure
  const DAY = [
    [0, [.006, .011, .03], [.02, .032, .06], [.42, .56, .9], .85, [.1, .14, .26], [.03, .035, .05], .0085, 1.35], [4.8, [.007, .013, .035], [.024, .038, .068], [.42, .56, .9], .85, [.1, .14, .26], [.03, .035, .05], .0095, 1.35],
    [5.7, [.05, .09, .2], [.3, .22, .24], [.8, .5, .4], .5, [.3, .32, .45], [.1, .08, .08], .013, 1.2], [6.5, [.12, .22, .42], [.62, .44, .37], [1, .58, .3], 2.6, [.5, .5, .6], [.2, .14, .1], .0085, 1.05], [8.5, [.12, .27, .55], [.6, .68, .72], [1, .86, .66], 3.6, [.6, .68, .8], [.24, .18, .11], .0065, 1],
    [14, [.1, .25, .56], [.5, .63, .74], [1, .93, .8], 4, [.6, .7, .85], [.26, .2, .12], .0045, 1], [17, [.12, .24, .5], [.72, .62, .5], [1, .76, .46], 3.8, [.6, .62, .72], [.26, .18, .1], .0055, 1], [18.6, [.1, .15, .34], [.72, .39, .24], [1, .47, .18], 3, [.45, .42, .55], [.2, .12, .08], .0055, 1.05],
    [19.5, [.03, .05, .14], [.3, .16, .16], [.7, .35, .3], .5, [.2, .22, .36], [.07, .06, .07], .008, 1.2], [20.6, [.006, .011, .03], [.02, .032, .06], [.42, .56, .9], .85, [.1, .14, .26], [.03, .035, .05], .0085, 1.35], [24, [.006, .011, .03], [.02, .032, .06], [.42, .56, .9], .85, [.1, .14, .26], [.03, .035, .05], .0085, 1.35]];
  function lightUp(hour, p, move) {
    let i = 0;
    while (i < DAY.length - 2 && DAY[i + 1][0] < hour) i++;
    const a = DAY[i], b = DAY[i + 1], t = clamp((hour - a[0]) / (b[0] - a[0])), mix = (n) => a[n].map((v, k) => lerp(v, b[n][k], t)), dark = hour < 5.7 || hour > 19.5;
    skyU.uTop.value.setRGB(...mix(1)); far.value.setRGB(...mix(2)); scene.fog.color.copy(far.value); scene.fog.density = lerp(a[7], b[7], t) * 0.45; haze.value = scene.fog.density; skyU.uSunC.value.setRGB(...mix(3));
    sun.color.setRGB(...mix(3)); sun.intensity = lerp(a[4], b[4], t); sky.color.setRGB(...mix(5)); sky.groundColor.setRGB(...mix(6)); sky.intensity = 2.1;
    farLight.value.copy(sun.color).multiplyScalar(sun.intensity * 0.32).add(sky.color); renderer.toneMappingExposure = lerp(a[8], b[8], t);
    skyU.uNight.value = max(1 - smooth(4.9, 5.9, hour), smooth(19.2, 20.4, hour));
    const angle = ((hour - 6) / 13) * PI; skyU.uSunD.value.set(cos(angle), sin(angle) * 0.75, 0.42).normalize();
    const d = dark ? skyU.uMoonD.value : skyU.uSunD.value.clone().setY(max(skyU.uSunD.value.y, 0.09)).normalize(), snap = 60 / q.shadow;
    if (!move) return;
    sun.target.position.set(Math.round(p.x / snap) * snap, p.y, Math.round(p.z / snap) * snap); sun.position.copy(sun.target.position).addScaledVector(d, 90);
  }

  // ---- the camera: behind the shoulder, in the eyes, or held by a film
  const eye = new V3(0, 2, 5), aim = new V3(); let dist = 3.1, headY = 1.5;
  function look(s, view, dt) {
    const p = s.p, tall = hero ? hero.S * 0.94 : 1.6, want = p.y + (p.crouch ? tall * 0.62 : tall);
    headY += (want - headY) * min(1, dt * 10); if (abs(want - headY) > 3) headY = want;
    const f = new V3(sin(view.yaw) * cos(view.pitch), sin(view.pitch), cos(view.yaw) * cos(view.pitch));
    if (view.film) { const m = view.film; eye.set(...m.eye); aim.set(...m.at); }
    else if (view.first) { eye.set(p.x + sin(p.yaw) * 0.1, headY + 0.02 * sin(stride * 2) * smooth(0, 2, p.speed), p.z + cos(p.yaw) * 0.1); aim.copy(eye).add(f); }
    else {
      const shoulder = 0.42, base = new V3(p.x - cos(view.yaw) * 0.05, headY + 0.08, p.z + sin(view.yaw) * 0.05), full = p.crouch ? 2.6 : 3.3, side = new V3(-cos(view.yaw), 0, sin(view.yaw)), at = new V3();
      let ok = full;
      for (let d = 0.3; d <= full; d += 0.15) { at.copy(base).addScaledVector(f, -d).addScaledVector(side, shoulder * d / full); if (at.y < height(at.x, at.z) + 0.22 || at.y < 0.2 || (hypot(at.x - CRAG.x, at.z - CRAG.z) < 18 && W.crag(at.x, at.y, at.z) < 0.24)) { ok = d - 0.15; break; } }
      dist = ok < dist ? ok : dist + (ok - dist) * min(1, dt * 4);
      eye.copy(base).addScaledVector(f, -dist).addScaledVector(side, shoulder * dist / full); aim.copy(eye).add(f);
    }
    camera.position.copy(eye); camera.up.set(view.film?.roll || 0, 1, 0); camera.lookAt(aim);
    const fov = view.film?.fov || (s.p.speed > 4 ? 63 : 58);
    if (abs(camera.fov - fov) > 0.05) { camera.fov += (fov - camera.fov) * min(1, dt * 4); camera.updateProjectionMatrix(); }
    if (hero) hero.root.visible = !view.first && !view.film?.hide && (view.film || dist > 0.55);
  }

  function resize(w, h) { renderer.setPixelRatio(min(devicePixelRatio || 1, 1.5) * q.scale); renderer.setSize(w, h, false); camera.aspect = w / h; camera.updateProjectionMatrix(); }
  function setQuality(name) { q = Q[name] || Q.medium; sun.shadow.mapSize.set(q.shadow, q.shadow); sun.shadow.map?.dispose(); sun.shadow.map = null; turn = 0; sorted = null; sow(); }
  const flat = new THREE.Object3D(); let turn = 0;
  function draw(s, view, dt) {
    time.value += dt; wind.value += (s.wind * (s.unseen ? 0.3 : 1) - wind.value) * min(1, dt * 1.5);
    look(s, view, dt); lightUp(view.hour ?? s.hour, s.p, turn % q.skip === 0);
    if (hero) poseHero(s, dt);
    poseHyenas(s, dt, eye);
    sortTrees(eye.x, eye.z);
    const ahead = new V3(); camera.getWorldDirection(ahead); const l = hypot(ahead.x, ahead.z) || 1, reach = PATCH * 0.36;
    grassU.uAt.value.set(eye.x + (ahead.x / l) * reach, eye.z + (ahead.z / l) * reach);
    const push = grassU.uPush.value; push[0].set(s.p.x, s.p.z, 0.75, 0.9);
    hyenas.forEach((h, i) => push[i + 1].set(h.root.position.x, h.root.position.z, 0.8, h.root.visible ? 0.8 : 0));
    push[5].set(s.unseen?.x || 0, s.unseen?.z || 0, s.unseen?.r || 1, s.unseen ? 1.6 : 0);
    const n = { branch: 0, straw: 0, stone: 0 }; let b = 0;
    for (const i of s.items) {
      if (i.kind === "berries") { berries.setMatrixAt(b++, matrix({ ...i, size: i.taken ? 0.001 : 1 })); continue; }
      if (i.taken || n[i.kind] >= loose[i.kind].instanceMatrix.count) continue;
      loose[i.kind].setMatrixAt(n[i.kind]++, matrix({ ...i, y: i.y + (i.kind === "stone" ? 0.03 : 0.02) }, i.kind === "stone" ? 0.1 : 1));
    }
    berries.instanceMatrix.needsUpdate = true;
    for (const k in n) { loose[k].count = n[k]; loose[k].instanceMatrix.needsUpdate = true; }
    let w = 0;
    s.slots.forEach((on, i) => { if (!on) return; const o = W.SLOTS[i]; flat.position.set(o.x - 0.35, CRAG.y + 1.02, o.z); flat.rotation.set(0.16 * sin(i * 3), 0.3 * sin(i * 5), 1.2 + 0.1 * sin(i * 7)); flat.scale.set(1.3 + 0.12 * sin(i * 4), 1.6, 1.6); flat.updateMatrix(); flat.matrix.multiply(new THREE.Matrix4().makeRotationX(i * 1.9)); wall.setMatrixAt(w++, flat.matrix); });
    wall.count = w; wall.instanceMatrix.needsUpdate = true;
    for (let i = 0; i < s.beds; i++) beds.setMatrixAt(i, matrix({ x: CRAG.x - 0.6 + i * 0.7, y: height(CRAG.x, CRAG.z) + 0.02 + i * 0.03, z: CRAG.z - 0.5 + 0.5 * (i % 2), turn: i * 1.3, size: 1.1 }));
    beds.count = s.beds; beds.instanceMatrix.needsUpdate = true;
    s.thrown.slice(0, 8).forEach((o, i) => flying.setMatrixAt(i, matrix({ ...o, turn: s.t * 9, size: 0.08 }))); flying.count = min(8, s.thrown.length); flying.instanceMatrix.needsUpdate = true;
    renderer.shadowMap.autoUpdate = false; renderer.shadowMap.needsUpdate = turn++ % q.skip === 0;
    renderer.render(scene, camera);
  }
  return { draw, resize, setHero, setQuality, camera, renderer, get ready() { return !!hero; } };
}
