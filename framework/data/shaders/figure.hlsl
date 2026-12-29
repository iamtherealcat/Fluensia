// The surfaces of the figures. p0: colour, roughness; p1: metal, kind (scene/figure.cpp), 0, more: stubble of the skin, folds of the cloth
// in metres, part of the rifle, glow of a plain surface. Or everything in one colour: p0: the colour, how much it covers; p1: -, flat, metal or glow, 1. Rows 2 to 7: the light.
// Places are those of the mesh at rest (metres, y up, z ahead), so a pattern stays on the cloth while the figure moves.
float noise3(float3 v) {
    float f = frac(v.z); f = f * f * (3 - 2 * f);
    float a = noise(v.xy + 37.2 * floor(v.z)), b = noise(v.xy + 37.2 * floor(v.z) + 37.2);
    return lerp(a, b, f);
}
float fbm3(float3 v) { return noise3(v) * .5 + noise3(v * 2.03 + 9.1) * .28 + noise3(v * 4.1 + 3.7) * .22; }
// a surface that is `h` high (metres), as the screen sees it
float3 bump(Point i, float3 n, float h) {
    float3 dx = ddx(i.world), dy = ddy(i.world), a = cross(dy, n), b = cross(n, dx);
    float area = dot(dx, a);
    float3 slope = sign(area) * (ddx(h) * a + ddy(h) * b);
    return normalize(abs(area) * n - slope);
}
// irregular cells: x distance to the edge between them, y a number of the cell, z distance to its middle
float3 cells(float2 v) {
    float2 c = floor(v), f = v - c;
    float near1 = 9, near2 = 9, id = 0;
    [unroll] for (int j = -1; j <= 1; j++) [unroll] for (int k = -1; k <= 1; k++) {
        float2 g = float2(k, j), h = hash2(c + g);
        float d = length(g + .2 + .6 * h - f);
        if (d < near1) near2 = near1, near1 = d, id = hash(c + g + 7);
        else near2 = min(near2, d);
    }
    return float3(near2 - near1, id, near1);
}
float inside(float d, float soft) { return smoothstep(soft, -soft, d); }

// distance to the border of the hexagon a place lies in, in parts of its width
float hexagons(float2 v) {
    float2 r = float2(1, 1.7320508), a = v - r * round(v / r), b = v - r * (floor(v / r) + .5);
    float2 g = abs(dot(a, a) < dot(b, b) ? a : b);
    return .5 - max(g.x, dot(g, float2(.5, .8660254)));
}
// the painted mask: steel plates in golden lines and scales at the temples, below them bone in strokes and pieces, violet on the
// forehead, around the mouth and on the cheeks
float3 shell(float3 q, float3 c) {
    float2 v = float2(atan2(q.x, q.z + .02) * .095, q.y), s = float2(abs(v.x), q.y);
    float wide = noise3(q * 30 + 5), fine = fbm3(q * 120);
    float3 gold = float3(.45, .40, .20), dark = float3(.20, .19, .12), violet = float3(.24, .18, .30), olive = float3(.36, .38, .23), bone = c * float3(1.20, 1.17, 1.08), steel = c * float3(.80, .88, .98);
    // the forehead
    float3 o = steel * (.84 + .32 * wide);
    float seams = min(abs(s.x - .030 - .20 * max(q.y - 1.745, 0)), max(abs(q.y - 1.736 - .35 * (s.x - .030)), .028 - s.x));
    o = lerp(o, gold, inside(seams - .0010, .0010));
    float side = min(s.x - .046 - .10 * (q.y - 1.72), q.y - 1.698 - .25 * (s.x - .05));
    o = lerp(o, lerp(dark, olive * (.9 + .5 * wide), smoothstep(.07, .17, hexagons(v * 132))), inside(-side, .0010));
    // strokes above and between the eyes, pieces on the jaw and the cheeks
    float brow = q.y - 1.6915 - .12 * s.x;
    float fan = s.x - .22 * min(q.y - 1.650, 0);
    float stroke = smoothstep(.02, .20, .5 - abs(frac(fan / .0130 + .5 + .25 * wide) - .5));
    float3 piece = cells(float2(v.x * 1.15, v.y) * 74 + 11);
    float split_ = max(smoothstep(.050, .038, s.x) * smoothstep(1.606, 1.618, q.y), smoothstep(1.672, 1.678, q.y));
    float3 lower = lerp(bone, olive * 1.4, .6 * step(.76, piece.y) * (1 - split_)) * (.84 + .28 * fine);
    lower = lerp(dark, lower, lerp(smoothstep(.0, .24, piece.x), stroke, split_));
    o = lerp(o, lower, inside(max(brow, side), .0010));
    // violet: a bar with two wings, the arch over the mouth, a stripe on every cheek
    float bar = max(s.x - .0125, abs(q.y - 1.7230) - .0290 + .5 * max(s.x - .006, 0));
    float wings = max(abs(s.x - .0135 - .45 * (q.y - 1.768)) - .0100, abs(q.y - 1.7665 - .25 * s.x) - .0100);
    float2 m = float2(s.x, q.y - 1.5930);
    float mouth = max(length(float2(m.x, max(m.y, 0) * 1.2)) - .0240 - .14 * max(-m.y, 0), -.0260 - m.y);
    float hollow = max(abs(s.x - .0470 - .42 * (q.y - 1.5900)) - .0055, abs(q.y - 1.5900) - .0220);
    float mark = min(min(bar, wings), min(mouth, hollow));
    o = lerp(o, gold * (.8 + .5 * wide), inside(mark - .0020, .0010));
    float3 paint = lerp(violet, float3(.42, .25, .33), smoothstep(1.610, 1.570, q.y));
    o = lerp(o, paint * (.75 + .5 * wide), inside(mark, .0010));
    float2 e = s - float2(.034, 1.653);
    e.y -= .30 * e.x;
    float hole = length(e * float2(1, 1.65)) - .0245;
    o = lerp(o, float3(.36, .30, .20), inside(hole - .0026, .0010));
    return lerp(o, float3(.15, .11, .10), inside(hole, .0014));
}
// golden curls on dark satin: the lines of equal height of a hilly ground
float3 ornament(float3 q, float3 c, out float gold) {
    float hills = fbm3(q * float3(15, 15, 11) + 1.5 * noise3(q * 9)), where_ = smoothstep(.40, .54, noise3(q * 11 + 4) + .10 * smoothstep(.15, .28, abs(q.x)));
    float d = abs(frac(hills * 9) - .5), width = fwidth(hills * 9);
    gold = smoothstep(.13 + width, .13 - width, d) * where_;
    return lerp(c * (.8 + .5 * fbm3(q * 40)), float3(.46, .38, .14) * (.7 + .6 * noise3(q * 60)), gold * .85);
}
// large blossoms on a shirt
float3 flowers(float3 q, float3 c) {
    float2 v = (q.xy + float2(0, q.z * .7)) * 15;
    float3 a = cells(v), b = cells(v * 1.4 + 31);
    float petals = .27 + .05 * sin(a.y * 40 + a.z * 30);
    c = lerp(c, float3(.36, .46, .36), inside(b.z - .20, .05) * step(.45, b.y));
    c = lerp(c, float3(.72, .22, .24) * (.8 + .4 * a.y), inside(a.z - petals, .05) * step(.3, a.y));
    return lerp(c, float3(.90, .62, .56), inside(a.z - .08, .04) * step(.3, a.y));
}

// the painted rifle; muzzle towards -x, y up. part: 1 stock, 2 scope and receiver, 3 barrel and steel, 4 rubber
float3 rifle(float3 q, int part, float3 c, inout float rough, inout float metal) {
    if (part == 4 && q.x < -.25 && q.x > -.42 && q.y > .02) part = 1, c *= .8;     // the slots of the stock are painted over
    float n = fbm3(q * float3(36, 36, 18)), fine = fbm3(q * float3(120, 120, 60));
    if (part == 1) {
        float t = (.203 - q.x) / .617;                          // 0 at the butt, 1 at the front end
        float3 tan_ = float3(.82, .73, .58), yellow = float3(.88, .72, .10), cream = float3(.98, .94, .72), orange = float3(.86, .42, .13), red = float3(.72, .19, .09), brown = float3(.56, .30, .19);
        float3 butt = lerp(lerp(yellow, float3(.62, .52, .10), .7 * smoothstep(.46, .66, n)), orange, .35 * smoothstep(.60, .76, noise3(q * 55 + 3)));
        float3 o = lerp(butt, tan_ * (.90 + .2 * fine), max(smoothstep(.045, .050, q.y) * smoothstep(.12, .16, t), smoothstep(.17, .21, t)));
        o = lerp(o, float3(.76, .56, .37) * (.85 + .3 * fine), smoothstep(.44, .48, t));
        o = lerp(o, lerp(brown, red, .7 * smoothstep(.4, .65, n)) * (.8 + .5 * fine), .85 * smoothstep(.52, .57, t) * smoothstep(.26, .50, n + .4 * (t - .5)));
        o = lerp(o, cream, smoothstep(.62, .67, t + .10 * (n - .5)));
        float flame = noise3(float3(q.x * 30 + q.y * 34, q.y * 95, 2));
        o = lerp(o, lerp(yellow * 1.05, orange, smoothstep(.45, .70, flame)), smoothstep(.70, .77, t + .12 * (n - .5)));
        float edge = q.y - .057;                                // the red band along the upper edge with a bright line in it
        o = lerp(o, red * 1.1, smoothstep(.76, .80, t) * smoothstep(-.002, .002, edge));
        o = lerp(o, cream, .8 * smoothstep(.78, .82, t) * smoothstep(.0026, .0012, abs(edge - .001)));
        o = lerp(o, red * (.75 + .6 * fine), smoothstep(.935, .955, t + .05 * (n - .5)));
        return o;
    }
    if (part == 2) {
        if (q.y < .093) return float3(.17, .16, .16);
        float band = noise3(float3(q.x * 95 + q.z * 60, q.y * 40, q.z * 25));
        float3 o = lerp(float3(.42, .41, .25), float3(.17, .17, .10), smoothstep(.45, .62, band));
        float gold = min(abs(q.x + .118), abs(q.x + .046));     // beside the rings
        return lerp(o, float3(.74, .56, .24) * (.7 + .5 * fine), smoothstep(.013, .010, gold));
    }
    metal *= .5;
    if (part == 3 && q.x < -.56) {                              // scales of gold on the front part of the barrel
        float2 v = float2(q.x * 92, atan2(q.z, q.y - .0497) * 1.6);
        v.y += .5 * (floor(v.x) - 2 * floor(v.x * .5));
        float2 f = frac(v) - .5;
        float shape = max(abs(f.x) * 1.05, abs(f.y) * 1.05);
        return lerp(float3(.15, .14, .09), float3(.52, .42, .19) * (.7 + .5 * hash(floor(v))), smoothstep(.46, .30, shape) * smoothstep(-.56, -.62, q.x));
    }
    if (part == 4 && q.x > .16) return float3(.25, .24, .18);
    return c * (part == 3 ? .50 : .95);
}

float4 shade(Point i) {
    float3 n = normalize(i.normal), v = normalize(eye.xyz - i.world), q = i.local, c = p[0].rgb;
    if (dot(n, v) < 0) n = -n;
    float rough = p[0].w, metal = p[1].x, more = p[1].w;
    int kind = int(p[1].y + .5);
    if (p[1].z > 0) {
        float k = saturate(dot(n, normalize(v + float3(-.15, .45, 0)))), edge = 1 - saturate(dot(n, v));
        float3 o = c * lerp(.40, .755, pow(k, .8));             // only so much light that the form can be read
        if (kind == 1) o = lit(i, n, c, .28, 1) * 1.1;
        if (kind == 2) o = c * (.35 + .95 * edge * edge);
        return float4(o, 1) * p[0].w;
    }
    float h = 0;
    if (kind == 1) {                                            // woven cloth
        c *= .92 + .12 * fbm3(q * 34) + .05 * fbm3(q * float3(320, 60, 320));
        h = .0012 * fbm3(q * 45) + more * noise3(q * float3(13, 62, 13) + 3 * noise3(q * 9));
        c *= 1 - 26 * more * smoothstep(.45, .15, noise3(q * float3(13, 62, 13) + 3 * noise3(q * 9)));       // dark between the folds
        rough = lerp(rough, 1, .4);
    } else if (kind == 2) {                                     // suede and leather: worn where it is lifted
        float worn = fbm3(q * 24);
        c *= .84 + .34 * worn;
        if (more > 0) c *= q.x > 0 ? .70 : 1.25;                // the left hand lies in the shadow of the rifle
        c = lerp(c, c * 1.25 + .03, smoothstep(.62, .8, worn) * .5);
        h = .0009 * fbm3(q * 95) + .0014 * fbm3(q * 22);
    } else if (kind == 3) {                                     // fur
        float f = fbm3(q * float3(190, 85, 190));
        c *= .72 + .56 * f;
        h = .0030 * f;
        rough = 1;
    } else if (kind == 4) {                                     // skin: a little redder at nose, cheeks and ears, stubble at the chin
        c *= .96 + .08 * fbm3(q * 60);
        c = lerp(c, c * float3(1.06, .90, .86), smoothstep(.45, .7, fbm3(q * 22 + 3)) * .6);
        float beard = smoothstep(.010, -.008, q.y - lerp(1.640, 1.613, saturate(q.z * 11))) * smoothstep(1.500, 1.535, q.y) * smoothstep(-.012, .020, q.z);
        c = lerp(c, c * float3(.52, .47, .46), beard * more * (.72 + .5 * noise3(q * 700)));
        h = .0002 * fbm3(q * 500);
    } else if (kind == 5) {                                     // hair in strands
        float f = fbm3(q * float3(150, 42, 24) + 1.6 * noise3(q * 26));     // combed to the back
        c *= .60 + .80 * f;
        h = .0011 * f;
    } else if (kind == 6) {                                     // knitted, the ribs run round the arms and the neck
        float turn = (abs(q.x) > .16 ? abs(q.x) - q.y : 1.4 * q.y) * 560;
        float rib = .5 + .5 * sin(turn) * saturate(1.6 - fwidth(turn));     // no pattern where it is finer than the picture
        c *= .82 + .24 * rib * (.6 + .8 * fbm3(q * 70));
        h = .0010 * rib;
        rough = 1;
    } else if (kind == 7) {
        c = more > 0 ? lerp(c, .92, inside(length((float2(abs(q.x), q.y) - float2(.034, 1.652)) * float2(1, 1.7)) - .0125, .002)) : shell(q, c);     // more: the eyes behind it
    } else if (kind == 8) {
        float gold;
        c = ornament(q, c, gold);
        metal = .5 * gold, rough = lerp(rough, .38, gold);
        h = .0010 * fbm3(q * 30);
    } else if (kind == 9) {
        c = flowers(q, c) * (.94 + .12 * fbm3(q * 34));
        h = .0012 * fbm3(q * 45);
    } else if (kind == 10) c = rifle(q, int(more + .5), c, rough, metal);
    if (h > 0) n = bump(i, n, h);
    float3 o = lit(i, n, c, rough, metal);
    return float4(kind ? o : o + c * more, 1);
}
