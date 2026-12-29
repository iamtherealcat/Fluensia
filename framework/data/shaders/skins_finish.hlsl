// The surface of a weapon with a skin. p0 to p3: the four colours of the pattern; their fourth values: number of the pattern, its size,
// seed, wear. p4: roughness, metal, length of the weapon in metres, strength of the surroundings; p5: direction and power of the main
// lamp; p6: of the lamp behind; p7: how much a part takes part in the wear, which one it is (0 the main one, 1 the second, 2 metal, 3 rubber), glow, opacity
// tex0: noise, one period per unit: two clouds in red and green, distance to the nearest of many points in blue, to the border
// between them in alpha
static const float tau = 6.2831853;
static float shine = 0;                                         // a bright room seen in polished steel
struct Coat { float3 color; float rough, metal, high; };        // high: millimetres, for the small shadows of engravings

float4 cloud(float2 q) { return tex0.Sample(linearWrap, q); }
float2 bend(float2 q) { return cloud(q).rg - .5; }              // pushes a pattern about
float line_(float d, float half_) { float w = fwidth(d) + 1e-5; return smoothstep(half_ + w, half_ - w, abs(d)); }
float over(float x, float edge) { float w = max(fwidth(x), 1e-4); return smoothstep(edge - w, edge + w, x); }
float2x2 turned(float a) { float s = sin(a), c = cos(a); return float2x2(c, s, -s, c); }

// the cell of many points around a place: distance to its point, to its border, a random number of the cell, a second one;
// mid: the way from the point
float4 cells(float2 q, out float2 mid) {
    float2 home = floor(q), in_ = frac(q), best = 0, id = 0;
    float first = 9, border = 9;
    [loop] for (uint k = 0; k < 9; k++) {
        float2 o = float2(k % 3, k / 3) - 1, d = o + .12 + .76 * hash2(home + o) - in_;
        float l = dot(d, d);
        if (l < first) first = l, best = d, id = home + o;
    }
    [loop] for (uint j = 0; j < 9; j++) {
        float2 o = float2(j % 3, j / 3) - 1, d = o + .12 + .76 * hash2(home + o) - in_;
        if (dot(d - best, d - best) > 1e-4) border = min(border, dot(.5 * (d + best), normalize(d - best)));
    }
    mid = -best;
    return float4(sqrt(first), border, hash(id + 7.3), hash(id + 31.7));
}
// how many of them on the length of a weapon: Web, Flowers, Shards, Comic, Scroll, Beast; and how much they are pushed about
float2 cellsOf(int kind) {
    return kind == 8 ? float2(5.2, 0) : kind == 18 ? float2(7, 0) : kind == 19 ? float2(6.5, 1.2) : kind == 22 ? float2(5, 1.5) : kind == 24 ? float2(8.5, 0) : kind == 31 ? float2(3.1, 0) : 0;
}
// a band of three strands that go around each other: s along it, t across it from -1 to 1; line: their outlines
float braid(float s, float t, out float line_of) {
    float best = 9;
    [unroll] for (int k = 0; k < 3; k++) best = min(best, abs(t - .62 * sin(s + k * tau / 3)));
    line_of = line_(best - .17, .05);
    return over(.17 - best, 0);
}
float3 pick(float n) { return n < .25 ? p[0].rgb : n < .5 ? p[1].rgb : n < .75 ? p[2].rgb : p[3].rgb; }

// uv: 0 at the muzzle to 1 at the end of the weapon, both axes in lengths of the weapon
Coat pattern(int kind, float2 uv, float3 local) {
    float size = p[1].w, seed = p[2].w;
    float3 A = p[0].rgb, B = p[1].rgb, C = p[2].rgb, D = p[3].rgb;
    float2 shift = seed == 1 ? 0 : hash2(float2(seed, 3.7)) * 7, q = uv / size + shift;
    float slide = seed == 1 ? 0 : hash(float2(seed, 9.1)) * .3 - .15;
    Coat o = {A, p[4].x, p[4].y, 0};
    float2 many = cellsOf(kind), mid = 0;
    float4 c = 0;
    [branch] if (many.x > 0) c = cells(q * many.x + bend(q * 1.5) * many.y, mid);
#ifdef ONLY
    kind = ONLY;
#endif
    [branch] switch (kind) {
    case 1: {   // Fade
        float t = saturate(uv.x * 1.05 + (.16 - uv.y) * .8 + slide) * 3;
        o.color = t < 1 ? lerp(A, B, smoothstep(0, 1, t)) : t < 2 ? lerp(B, C, smoothstep(1, 2, t)) : lerp(C, D, smoothstep(2, 3, t));
        break; }
    case 2: {   // Flame: tongues from the muzzle backwards
        float n = cloud(float2(q.x * .55 - q.y * .2, q.y * 2.6)).r, m = cloud(q * float2(1.4, 4.2) + .4).g;
        float t = uv.x + slide - .30 - .95 * saturate(n - .34) - .18 * (m - .5);
        o.color = lerp(lerp(A * 1.12, A, saturate(1 + t * 3.4)), B, smoothstep(-.22, -.03, t));
        o.color = lerp(o.color, lerp(C, D, saturate(t * 3)), over(t, 0));
        o.color = lerp(o.color, B * .55, line_(t - .004, .006));
        break; }
    case 3: {   // Marble
        float2 w = bend(q * .55);
        float n = cloud(q * .8 + w * 1.3).r, m = cloud(q * 1.1 + w * 2.2 + .31).g, l = cloud(q * 1.7 - w * 2.6 + .67).r;
        o.color = lerp(B, A, smoothstep(.36, .6, n));
        o.color = lerp(o.color, D, .9 * smoothstep(.5, .3, m));
        o.color = lerp(o.color, C, smoothstep(.56, .74, l));
        break; }
    case 4: {   // Hardened: heated steel
        float2 w = bend(q * .9);
        float n = cloud(q * 1.5 + w * .9).r, m = cloud(q * 1.9 + w + .5).g;
        o.color = lerp(B, A, smoothstep(.42, .56, n));
        o.color = lerp(o.color, C, .8 * smoothstep(.1, .02, abs(n - .48)));
        o.color = lerp(o.color, D, .85 * smoothstep(.55, .72, m));
        break; }
    case 5: case 6: {   // Camo, Digital
        if (kind == 6) q = floor(q * 74) / 74;
        float soft = kind == 6 ? .0001 : .012;
        float a = cloud(q * 1.7).r, b = cloud(q * 2.1 + .5).g, c = cloud(q * 2.6 + .23).r;
        o.color = lerp(o.color, B, smoothstep(.52 - soft, .52 + soft, a));
        o.color = lerp(o.color, C, smoothstep(.54 - soft, .54 + soft, b));
        o.color = lerp(o.color, D, smoothstep(.56 - soft, .56 + soft, c));
        break; }
    case 7: {   // Mesh: sprayed through a net
        float a = cloud(q * 1.6).r;
        o.color = lerp(A, B, smoothstep(.42, .58, a));
        float2 g = abs(frac(mul(turned(.78), q) * 30) - .5);
        o.color = lerp(o.color, C, .8 * smoothstep(.33, .43, max(g.x, g.y)) * smoothstep(.3, .6, cloud(q * 1.3 + .4).g));
        break; }
    case 8: {   // Web
        float2 g = q * 5.2;
        float strand = line_(c.y, .028), ring = line_(frac(c.x * 5.5 + .06 * sin(18 * (g.x + g.y))) - .5, .07) * step(.08, c.y);
        o.color = lerp(lerp(C, A, smoothstep(0, .32, c.y)), B, max(strand, ring * .85));
        o.high = -.12 * max(strand, ring);
        break; }
    case 9: {   // Tiger
        float s = sin(q.x * 44 + q.y * 16 + (cloud(q * .9).r - .5) * 26) + (cloud(q * 3.2).g - .5) * 1.7;
        o.color = lerp(lerp(A, C, .65 * smoothstep(-.1, -1, s)), B, smoothstep(.18, .3, s));
        break; }
    case 10: {  // Damascus
        float h = cloud(q * .9 + bend(q * 1.4) * .22).r * 34 + q.y * 20;
        float s = .5 + .5 * sin(h * 1.6);
        o.color = lerp(lerp(B, A, smoothstep(.2, .8, s)), C, .7 * smoothstep(.86, 1, s));
        o.high = .02 * s;
        break; }
    case 11: {  // Rust
        float n = cloud(q * 1.8).r * .65 + cloud(q * 6.1).g * .35, m = cloud(q * 3.3 + .3).r;
        float r = smoothstep(.4, .52, n);
        o.color = lerp(B, lerp(A, C, smoothstep(.45, .65, m)), r);
        o.rough = lerp(o.rough, .85, r), o.metal *= 1 - .8 * r, o.high = .05 * m * r;
        break; }
    case 12: {  // Slaughter: zebra lines in a clear red
        float h = cloud(q * 1.1 + bend(q * .8) * .7).r;
        float s = abs(frac(h * 5.5) - .5) * 2;
        o.color = lerp(lerp(B, A, smoothstep(.15, .6, s)), C, smoothstep(.72, .95, s));
        break; }
    case 13: {  // Layers of coloured wood, cut open by the round edges
        float h = (cloud(q * .85 + .12).r - .5) * 30 + q.y * 26 + abs(local.z) * 260;
        float n = frac(h / 5) * 5, k = floor(n), f = frac(n), w = saturate(fwidth(h));
        float3 now = k < 1 ? A : k < 2 ? B : k < 3 ? C : k < 4 ? D : A, next = k < 1 ? B : k < 2 ? C : k < 3 ? D : A;
        o.color = lerp(lerp(now, next, smoothstep(1 - .16 - w, 1, f)), (A + B + C + D) / 4, saturate(w * 1.4 - .5));
        o.color *= .93 + .14 * cloud(q * float2(3, 40)).r;
        break; }
    case 14: {  // Bricks with studs
        float2 g = q * float2(17, 26);
        g.x += .5 * fmod(abs(floor(g.y)), 2) + floor(hash(float2(floor(g.y), 5)) * 3) * .33;
        float2 id = floor(g), f = frac(g);
        float n = hash(id + 3.1);
        o.color = n < .52 ? A : n < .72 ? B : n < .86 ? C : D;
        if (n > .94) o.color = float3(.13, .33, .66);
        float2 e = min(f, 1 - f) * float2(1 / 17., 1 / 26.) * 420;
        float gap = 1 - smoothstep(.25, .9, min(e.x, e.y));
        float2 s = (frac(float2(f.x * 2, f.y)) - .5) * float2(26. / 34, 1);
        float stud = smoothstep(.3, .24, length(s));
        o.color *= (1 - .55 * gap) * (1 + .12 * stud - .12 * smoothstep(.36, .3, length(s)) * (1 - stud));
        o.high = .28 * stud - .3 * gap;
        break; }
    case 15: {  // Scales
        float2 g = q * float2(30, 34);
        float nearest = 9, id = 0;
        [unroll] for (int k = 0; k < 3; k++) {          // the row above lies over the one below
            float row = floor(g.y) + 1 - k, x = g.x + .5 * fmod(abs(row), 2);
            float2 d = float2(frac(x) - .5, g.y - row) * float2(1, .8);
            float l = length(d);
            if (l < .62 && nearest > 8) nearest = l, id = hash(float2(floor(x), row));
        }
        float rim = smoothstep(.36, .6, nearest);
        o.color = lerp(lerp(A, C, .75 * step(.62, id)), D == 0 ? A * .85 : D, step(id, .2) * .7);
        o.color = lerp(o.color * (1.12 - .5 * nearest), B, .85 * rim);
        o.high = -.16 * rim;
        break; }
    case 16: {  // Lore: a dragon lies curled up at the back, knots run along the middle, flames in front; upper faces are pale
        float u = uv.x + slide, y = local.y / p[4].z, lineOf;
        float3 pale = lerp(A, float3(.80, .74, .60), .55), brown = A * float3(.44, .32, .24);
        float back = smoothstep(.74, .88, u);
        o.color = lerp(A * (.86 + .3 * cloud(q * 1.7).r), C, back);
        float2 g = q * float2(74, 12.5);
        float band = step(.5, frac(floor(g.y) * .5 + .25)), strand = braid(g.x, frac(g.y) * 2 - 1, lineOf);
        o.color = lerp(o.color, lerp(A, pale, .5), .6 * strand * band * (1 - back * .5));
        o.color = lerp(o.color, brown, .85 * lineOf * band * (1 - back * .3));
        o.high = .10 * strand * band;
        float2 m = float2(u - .885, y - .010);                       // the curled one
        float r = length(m) * 13, turn_ = frac(atan2(m.y, m.x) / tau + r * 1.25 + .15), body = over(.24 - abs(turn_ - .5), 0) * over(1.02 - r, 0) * step(.16, r);
        float2 s = float2(atan2(m.y, m.x) * r * 7, (turn_ - .5) * 9);
        s.x += .5 * fmod(abs(floor(s.y)), 2);
        o.color = lerp(o.color, lerp(C * 1.08, brown, .55 * smoothstep(.28, .5, length(frac(s) - .5))), body);
        o.color = lerp(o.color, brown * .8, line_(abs(turn_ - .5) - .24, .035) * step(r, 1.04) * step(.14, r));
        float fire = cloud(float2(q.x * 1.9, q.y * 4.6) + bend(q * 2) * .3).g + (.44 - u) * 1.15;
        o.color = lerp(o.color, lerp(B, C, smoothstep(.68, .60, fire)), smoothstep(.56, .60, fire) * step(-.035, y));
        o.color = lerp(o.color, B * .6, smoothstep(.80, .86, fire) * step(-.035, y));
        float embers = smoothstep(.70, .78, cloud(q * 5.2 + .3).g) * step(u, .74);
        o.color = lerp(o.color, float3(.95, .52, .12), embers);
        float3 face = normalize(cross(ddx(local), ddy(local)));
        o.color = lerp(o.color, pale, smoothstep(.62, .82, abs(face.y)) * step(.02, y) * (1 - fire * .3));
        if (p[7].y > 1) o.color = lerp(float3(.10, .09, .085), B, .55 * step(.55, frac(u * 58 + atan2(local.z, local.y - .083) / tau)) * step(u, .24));
        else if (p[4].z > 1 && local.y > .083 && p[7].y > 0) {       // on the rifle with a scope: the tube with its rings, the receiver
            float rim = max(step(.012, local.x), step(local.x, -.290));
            float3 tube = lerp(D * .4, D * .8, smoothstep(.45, .6, cloud(q * 3.1).r));
            tube = lerp(tube, C * .55, step(.90, frac(u * 21)) * step(local.x, -.02));
            o.color = local.y > .116 ? lerp(tube, C, rim) : local.x > -.10 ? lerp(C * .72, brown, .8 * lineOf) : float3(.11, .11, .11);
            o.high = 0;
        }
        break; }
    case 17: {  // Rings
        float a = length(q - float2(.24, .14)), b = length(q - float2(.78, .02));
        float d = min(a, b), n = frac(d * 17);
        o.color = lerp(A, B, over(abs(n - .5) * 2, .5));
        if (dot(C - A, C - A) > 1e-4) o.color = lerp(o.color, C, .6 * step(.8, frac(d * 5.66)));
        break; }
    case 18: {  // Flowers
        float a = atan2(mid.y, mid.x) + c.z * 6, r = length(mid), leaf = .30 + .13 * abs(cos(a * 2.5));
        o.color = lerp(A, D, .8 * smoothstep(.5, .6, cloud(q * 3.4 + .2).r));
        float in_ = step(.25, c.w);
        o.color = lerp(o.color, (c.w > .62 ? B : C) * (.72 + .5 * smoothstep(0, leaf, r)), over(leaf - r, 0) * in_);
        o.color = lerp(o.color, c.w > .62 ? C : B, over(.075 - r, 0) * in_);
        o.color = lerp(o.color, A * .4, line_(r - leaf, .018) * in_);
        break; }
    case 19: {  // Shards
        o.color = pick(c.z) * (.82 + .36 * c.w) * (1 + .22 * smoothstep(.0, .5, c.x));
        o.color = lerp(o.color, C * 1.15, .55 * line_(c.y, .018));
        o.high = .12 * smoothstep(0, .08, c.y);
        break; }
    case 20: {  // Lattice of hexagons
        float2 g = q * 24, r = float2(1, 1.732), a = fmod(abs(g), r) - r * .5, b = fmod(abs(g - r * .5), r) - r * .5;
        float2 f = dot(a, a) < dot(b, b) ? a : b, id = abs(g) - f;
        float2 h = abs(f);
        float edge = .5 - max(dot(h, float2(.5, .866)), h.x), n = hash(round(id * 2) + 1.7), m = cloud(q * 1.2).r;
        o.color = lerp(A, C, step(.74, n) * .8);
        o.color = lerp(o.color, B, smoothstep(.09, .04, edge) * smoothstep(.36, .58, m));
        o.color = lerp(o.color, B, .85 * step(.9, n));
        break; }
    case 21: {  // Race: plates and stripes
        float2 g = float2(q.x + q.y * .55, q.y);
        float n = frac(g.x * 1.9 + .13), k = floor(g.x * 1.9 + .13), low = step(q.y - floor(q.y), .085 + .02 * sin(k * 5));
        o.color = lerp(A, D, step(.72, n) * .9);
        o.color = lerp(o.color, B, step(.30, n) * step(n, .52));
        o.color = lerp(o.color, D, low * step(.4, hash(float2(k, 4))));
        float s = frac(g.x * 7.6 + .1);
        o.color = lerp(o.color, C, line_(n - .57, .013) + line_(n - .27, .007) + step(.9, s) * step(.5, hash(float2(floor(g.x * 7.6 + .1), 2))) * step(.16, frac(q.y * 3.1)));
        float gap = max(line_(n - .72, .004), line_(n - .3, .004));
        o.color *= 1 - .45 * gap;
        o.high = -.2 * gap;
        break; }
    case 22: {  // Comic: flat colours in black outlines
        o.color = c.z < .4 ? A : c.z < .66 ? C : c.z < .86 ? D : B;
        float2 dots = frac(mul(turned(.6), q) * 58) - .5;
        o.color = lerp(o.color, B, .5 * step(length(dots), .3 * smoothstep(.2, .5, c.x)) * step(.45, c.w));
        o.color = lerp(o.color, B, over(.045 + .05 * cloud(q * 4).r - c.y, 0));
        o.color = lerp(o.color, D, line_(c.y - .17, .02) * step(.6, c.w) * .8);
        break; }
    case 23: {  // Skulls
        float2 g = q * 11;
        g.x += .5 * fmod(abs(floor(g.y)), 2);
        float2 id = floor(g), f = mul(turned((hash(id) - .5) * .9), frac(g) - .5) * 1.15;
        float head = length((f - float2(0, .08)) * float2(1, 1.08)) - .3, jaw = max(abs(f.x) - .15, abs(f.y + .24) - .13);
        float bone = over(-min(head, jaw), 0), hole = max(over(.085 - length(float2(abs(f.x) - .125, f.y - .02)), 0), over(.035 - length(f - float2(0, -.1)), 0));
        float gaps = step(f.y, -.24) * step(.6, frac(f.x * 14));
        o.color = lerp(lerp(A, C, .7 * cloud(q * 2.2).r), B * (.75 + .35 * hash(id + 9)), bone * (1 - max(hole, gaps * .8)));
        o.high = .12 * bone - .2 * hole;
        break; }
    case 24: {  // Scroll: engraved leaves
        float r = length(mid), a = atan2(mid.y, mid.x) * (c.z > .5 ? 1 : -1), s = frac(a / tau + 1.55 * log(max(r, .02)) + c.w);
        float curl = smoothstep(.2, .1, abs(s - .5) - .10 * smoothstep(.5, .1, r)) * smoothstep(.03, .1, c.y);
        curl = max(curl, line_(c.y, .022));
        o.color = lerp(A, B, curl);
        o.high = .14 * curl;
        break; }
    case 25: {  // Grooves
        float t = uv.y * 62 / size + .3 * step(.5, frac(uv.x * 3 / size)), g = smoothstep(.55, .7, abs(frac(t) - .5) * 2);
        float window = step(.18, frac(q.x * 2.1)) * step(frac(q.x * 2.1), .86);
        o.color = lerp(A, B, g * window * .85);
        o.color = lerp(o.color, C, .5 * smoothstep(.6, .75, cloud(q * float2(.8, 3)).r) * (1 - g));
        o.high = -.3 * g * window;
        break; }
    case 26: {  // Spine: the ground side of a blade is bare steel, the flat one above it coloured
        float3 face = normalize(cross(ddx(local), ddy(local)));
        float2 g = q * float2(44, 50);
        g.x += .5 * fmod(abs(floor(g.y)), 2);
        float ground = smoothstep(.05, .09, abs(face.y));
        o.color = lerp(B, A, ground);
        o.color = lerp(o.color, C, .5 * over(.22 - length(frac(g) - .5), 0) * (1 - ground) * step(.62, cloud(q * 2).r));
        o.metal *= .35 + .65 * ground;
        break; }
    case 27: {  // Dots of a printed picture
        float t = cloud(q * .9).r;
        float2 g = mul(turned(.5), q) * 40, f = frac(g) - .5;
        o.color = lerp(A, C, smoothstep(.42, .62, t));
        float reach = D.r > 0 ? smoothstep(D.r, D.r - .25, uv.x) : 1;                    // only in front, if the fourth colour says so
        o.color = lerp(o.color, B, over(.46 * smoothstep(.7, .32, t) * reach - length(f), 0) * reach);
        break; }
    case 28: {  // Notes: papers that lie over each other
        o.color = C;
        [loop] for (int k = 0; k < 4; k++) {
            float2 g = mul(turned(k * 1.17 + .35), q) * float2(4.4, 8.8) + k * 3.3, id = floor(g), f = frac(g);
            float2 e = min(f, 1 - f) * float2(2, 1);
            float frame_ = line_(min(e.x, e.y) - .1, .018), face = line_(length((f - .5) * float2(2, 1)) - .2, .02) + step(length((f - float2(.5, .55)) * float2(2, 1)), .1);
            float print = step(.55, frac(f.y * 11)) * step(.18, f.x) * step(f.x, .34) + step(.6, frac(f.y * 11)) * step(.68, f.x) * step(f.x, .84);
            float3 paper = lerp(A, D, hash(id + k)) * (.86 + .14 * cloud(q * 3 + k).r);
            if (hash(id + k * 7.7) > .42) o.color = lerp(paper, B, saturate(frame_ + face + print * .7) * .72) * (1 - .4 * (1 - smoothstep(0, .05, min(e.x, e.y))));
        }
        break; }
    case 29: {  // Lines across, with large fields between them
        float d = q.x * .9 + q.y * 1.5, n = frac(d * 2.3 + .2);
        o.color = lerp(A, D, step(.56, n));
        o.color = lerp(o.color, B, step(.6, frac(d * 27)) * step(.16, n) * step(n, .44));
        o.color = lerp(o.color, C, line_(n - .515, .012));
        break; }
    case 30: {  // Clear: plastic that one can look into
        float2 f = frac(q * float2(5, 6)) - .5;
        float inside = max(smoothstep(.06, .0, abs(f.x + f.y * .4) - .2), smoothstep(.05, 0, abs(f.y) - .12));
        o.color = lerp(A, B, .55 * inside);
        o.color = lerp(o.color, D, .4 * smoothstep(.4, .7, cloud(q * 1.6).r));
        break; }
    case 31: {  // Beast: fur, spots and eyes
        float2 w = bend(q * 1.1);
        float n = cloud(q * 1.4 + w * 1.4).r, m = cloud(q * 1.1 + w * 2 + .4).g;
        float hair = cloud(mul(turned(.7 + 4 * w.x), q) * float2(3, 26)).g;
        o.color = lerp(A, B, smoothstep(.44, .53, n));
        o.color = lerp(o.color, D, smoothstep(.55, .62, m));
        o.color *= .62 + .75 * hair;
        o.color = lerp(o.color, B * .5, line_(n - .485, .018) + line_(m - .585, .014));
        float eye_ = step(.62, c.z);
        o.color = lerp(o.color, C * (1.25 - c.x * 2.2), over(.16 - c.x, 0) * eye_);
        o.color = lerp(o.color, B * .3, max(line_(c.x - .16, .025), over(.055 - c.x, 0)) * eye_);
        o.color = lerp(o.color, C, .8 * smoothstep(.62, .7, cloud(q * 2.6 - w * 2).r));
        break; }
    case 32: {  // Blocks: large plates on the main part, small ones with studs on the second; a dark plate with an emblem at the end
        float y = local.y / p[4].z;
        float3 face = normalize(cross(ddx(local), ddy(local)));
        if (p[7].y > 2) {                                            // the plate at the end of the slide
            float2 m = float2(local.z, local.y - .077) * 1000;
            float r = length(m), star = r * (1 + .32 * cos(atan2(m.y, m.x) * 5));
            o.color = float3(.035, .035, .04);
            if (abs(face.x) > .7 && local.y > .06) o.color = lerp(o.color, float3(.83, .62, .18), max(line_(r - 6.1, .5), over(3.6 - star, 0)));
        } else if (p[7].y < 1) {
            float2 g = float2(uv.x * 7.4 + .15 + slide * 8, (y - .337) * 8.1), f = frac(g);
            uint k = uint(floor(g.x) + 14) % 7;
            float n = hash(floor(g) + 1.7);
            o.color = A * (.94 + .1 * n);
            if (k == 1 || k == 2 || k == 5) o.color = lerp(B, A, k == 5 && f.y < .4 ? 1 : .08);
            if (k == 0 && f.y > .55) o.color = float3(.13, .34, .62);
            if (k == 4 && f.x < .55 && f.y < .72) o.color = C;
            if (k == 6 && f.y > .6) o.color = D;
            float2 e = min(f, 1 - f) / float2(7.4, 8.1) * 420;
            o.color *= 1 - .5 * (1 - smoothstep(.2, .7, min(e.x, e.y)));
        } else {
            float2 g = q * float2(17, 24);
            g.x += .5 * fmod(abs(floor(g.y)), 2);
            float2 id = floor(g), f = frac(g), e = min(f, 1 - f) / float2(17, 24) * 420;
            float n = hash(id + 5.3), gap = 1 - smoothstep(.25, .8, min(e.x, e.y));
            o.color = (n < .80 ? A : n < .88 ? D : n < .96 ? B : float3(.13, .34, .62)) * (.92 + .12 * hash(id + 9));
            float stud = smoothstep(.30, .22, length((frac(float2(f.x * 2, f.y)) - .5) * float2(24. / 34, 1)));
            o.color *= (1 - .4 * gap) * (1 + .1 * stud);
            o.high = .25 * stud - .25 * gap;
        }
        break; }
    case 33: {  // Pearl: bright steel above, mother of pearl below, a guard of the fourth colour
        float t = cloud(q * float2(.9, 2.2)).r, x = local.x, y = local.y;
        if (p[7].y < 1) o.color = lerp(A * .62, A * .86, smoothstep(.3, .7, t)), o.metal = .55, o.rough = .20, shine = 1;
        else {
            float mid_ = smoothstep(-.085, -.030, x + .25 * (t - .5) * .1);
            o.color = lerp(A * .70, lerp(B, C, smoothstep(-.03, .06, y + .04 * (t - .5))), mid_);
            o.color += .025 * sin(float3(0, 2.1, 4.2) + t * 14 + x * 40);
            o.metal = .9 * (1 - mid_), o.rough = lerp(.24, o.rough, mid_);
            if (y < .015 + .22 * (x + .089) && x < -.031) o.color = D;        // the lower side of the guard
        }
        break; }
    case 34: {  // Sport: the second part in the first colour with fine lines across and a dark lower corner
        float x = local.x, y = local.y;
        if (p[7].y < 1) { o.color = B; break; }
        float lines = step(.45, frac((x * 1.1 + y) * 330)) * step(-.052, x) * step(x + .55 * (y - .066), .012) * step(.030, y);
        o.color = lerp(A, B, lines);
        o.color = lerp(o.color, C, over(-(x + .030 - (.036 - y) * .62), 0) * step(y, .036) * step(-.036, x));
        o.color = lerp(o.color, B, step(abs(x + .066 + (y - .05) * .5), .006) * step(.046, y));
        break; }
    case 35: {  // Embers: narrow dark tongues with a glowing border rise on a bright ground; the grip is dark with bright rings
        float y = local.y / p[4].z;
        bool grip = p[7].y > 0 || local.y < .034;
        float n = grip ? cloud(q * float2(2.3, 1.6) + bend(q * 1.7) * .30 + .43).r : cloud(float2(q.x * 5.2 + q.y * 1.6, q.y * 1.3) + bend(q * 3.1) * .14).r;
        float t = n + (grip ? .12 : 1.5 * min(.255 - y, .04) - .16 * smoothstep(-.05, .0, local.x));
        o.color = lerp(A * float3(.97, .92, .6) * (.88 + .2 * n), D, .7 * smoothstep(.42, .49, t));
        o.color = lerp(o.color, B, smoothstep(.465, .49, t));
        o.color = lerp(o.color, C, smoothstep(.525, .60, t));
        break; }
    case 36: {  // Pelt: pale in front, tufts reach into the dark back; the magazine has teeth, sights and trigger the fourth colour
        float u = uv.x + slide, y = local.y / p[4].z, rough_ = cloud(q * float2(2.2, 5) + .2).r;
        float tuft = abs(frac(y * 17 + .3 * rough_) - .5) * 2;
        float3 fur = lerp(A, B, smoothstep(.35, .65, cloud(q * float2(1.1, 2.4) + bend(q * 2) * .3).g) * .8);
        fur *= .93 + .16 * cloud(mul(turned(-.35), q) * float2(4, 30)).g;
        o.color = lerp(fur, C, over(u - .50 - .075 * tuft - .05 * (rough_ - .5), 0));
        if (p[7].y > 0) {
            float s = y * 11 + u * 7, tooth = frac(s) - .5 * abs(frac(u * 46) - .5);
            o.color = lerp(C, A, over(.24 - abs(tooth - .4), 0) * step(u, .28));
        }
        if (local.y > .137 && (local.x < -.262 || (local.x > -.012 && local.x < .022))) o.color = D;
        break; }
    case 37: {  // Patches: torn pieces of four colours with scratches; a plate on the receiver, ribs at the end
        float2 g = mul(turned(-.45), q) * float2(11, 17), way;
        float4 k = cells(g + bend(q * 2.4) * 1.6, way);
        float n = cloud(mul(turned(-.3), q) * float2(3, 22)).r;
        o.color = pick(k.z) * (.50 + .62 * n);
        o.color = lerp(o.color, D * .35, .8 * line_(k.y, .035) + .55 * step(.68, cloud(mul(turned(.5), q) * float2(4, 34) + .3).g));
        float2 at = float2(uv.x - .62, local.y - .070);
        float plate = max(abs(at.x) / .055, abs(at.y) / .017);
        if (p[7].y < 1) {
            o.color = lerp(o.color, float3(.72, .56, .08) * (.7 + .6 * n), over(1 - plate, 0));
            o.color = lerp(o.color, D * .3, line_(plate - 1, .07));
            if (uv.x > .86) o.color = lerp(o.color, C * (.7 + .5 * n), .85 * smoothstep(.35, .6, cloud(float2(uv.x * 7, uv.y * .7)).g));
        }
        break; }
    case 38: {  // Grain: cut wood
        float h = cloud(q * float2(.45, .8) + bend(q * 1.1) * .2).r * 9 + q.y * 5, s = .5 + .5 * sin(h * tau);
        float3 light = p[7].y > 0 ? lerp(A, 1, .4) : A;
        o.color = lerp(B, light, smoothstep(p[7].y > 0 ? .25 : .52, .96, s));
        o.color = lerp(o.color, D, .8 * smoothstep(.66, .73, cloud(q * 2.7 + .4).g) * step(p[7].y, .5));
        o.color = lerp(o.color, C, .5 * smoothstep(.1, 0, s));
        o.high = .04 * s;
        break; }
    case 39: {  // Claws: narrow dark flames along a pistol, denser towards its frame; the strap behind goes from dark to bright
        float h = cloud(float2(q.x * .6, q.y * 1.7) + bend(q * .9) * .3).r * 7 + q.y * 7, s = abs(frac(h) - .5) * 2;
        if (local.y > .046) {
            float share = .36 * smoothstep(-.132, -.105, local.x);
            o.color = lerp(lerp(A, D, .5 * s), B, over(share - s, 0));
        } else if (local.x < -.05) {
            float t = saturate((local.y + .078) / .115);
            s = abs(frac(h * 1.5 + local.x * 60) - .5) * 2;
            o.color = lerp(lerp(D, A, smoothstep(0, .5, t)), B, over(lerp(.30, 1.02, t) - s, 0));
        } else {
            float t = saturate((.036 - local.y) / .068);
            o.color = lerp(lerp(C, A, smoothstep(0, .5, t)), D, smoothstep(.55, 1, t));
        }
        break; }
    default:    // Plain
        o.color = lerp(A, B, .5 * smoothstep(.35, .75, cloud(q * 1.3).r));
        if (dot(C, C) > 0) o.color = lerp(o.color, C, smoothstep(.09, .085, length((uv - float2(.52, .30)) * float2(1, 1.3))));       // an emblem
        break;
    }
    return o;
}

float4 shade(Point i) {
    float3 v = normalize(eye.xyz - i.world), n = normalize(i.normal), dx = ddx(i.world), dy = ddy(i.world);
    if (dot(n, v) < 0) n = normalize(n - 2 * dot(n, v) * v);
    Coat o = pattern(int(p[0].w), i.uv, i.local);
    // wear: first at the edges, then long scratches, at last whole areas; below it is bare steel
    float wear = p[3].w * p[7].x, sharp = length(fwidth(n)) / max(length(fwidth(i.local)), 1e-7) * .0016;
    float rub = cloud(i.uv * float2(2.1, 9)).g * .5 + cloud(i.uv * 5.3 + .2).r * .5, limit = lerp(.86, .43, pow(saturate(wear), .75));
    float bare = smoothstep(limit, limit + .05, rub + .30 * saturate(sharp) * smoothstep(0, .4, wear + .06)) * step(1e-3, wear);
    o.color = lerp(o.color, float3(.40, .40, .41), .85 * bare) * (1 - .16 * wear);
    o.rough = lerp(o.rough, .42, bare) + .1 * wear, o.metal = lerp(o.metal, .9, bare);
    o.rough = clamp(o.rough + .12 * (cloud(i.uv * 7).r - .5), .06, 1);
    // small heights turn the normal
    float h = o.high * .001 * length(dx) / max(length(ddx(i.local)), 1e-9);
    float3 a = cross(dy, n), b = cross(n, dx);
    float det = dot(dx, a);
    n = normalize(abs(det) * n - sign(det) * (ddx(h) * a + ddy(h) * b));

    float3 c = toLinear(o.color);
    float3 sum = lamp(n, v, normalize(p[5].xyz), float3(1, .965, .91) * p[5].w, c, o.rough, o.metal)
               + lamp(n, v, normalize(p[6].xyz), float3(.72, .82, 1) * p[6].w, c, o.rough, o.metal)
               + around(n, v, float3(.62, .66, .72), float3(.20, .21, .23), float3(.055, .05, .05), c, o.rough, o.metal) * p[4].w;
    float up = reflect(-v, n).y;
    sum *= lerp(1, lerp(.62, 1.15, smoothstep(-.35, .5, up)), o.metal);
    sum += shine * float3(.60, .62, .68) * (.06 + .95 * exp(-pow((up + .05) / .24, 2))) * (.75 + .5 * cloud(float2(i.local.x * 3, up * 1.4)).r);        // polished steel shows the dark floor as well
    // the small lamp at the camera keeps the sides from getting black
    sum += c * .10 * saturate(dot(n, v)) + c * p[7].z;
    return float4(toScreen(sum), 1) * p[7].w;
}
