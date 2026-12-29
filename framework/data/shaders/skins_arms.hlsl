// The arms of the preview on the page Скины: driver gloves, bare forearms, bangles and a watch.
// Rows: 0 colour and roughness; 1 metal, what it is (0 skin, 1 dark leather, 2 light leather, 3 cuff, 4 metal, 5 dial, 6 sleeve), the
// pattern of the gloves + 1 (0: they have their own colours), its size; 2 to 4 the colours of the gloves: back, pattern, palm; 5 and 6 the lamps.
// uv: x (towards the thumb) and y (towards the fingers) of the left hand in units of 100 mm. texture 0: the noise of the skins
float2 cloud(float2 at) { return tex0.Sample(linearWrap, at).rg; }

// the back of a glove with the pattern of its skin (config/skins.hpp), simpler than on a weapon
float3 dyed(int pattern, float2 at, float size) {
    float3 a = p[2].rgb, b = p[3].rgb;
    float2 q = at / size;
    float n = cloud(q * .011).r, m = cloud(q * .017 + .4).g;
    if (pattern == 0) return a;
    if (pattern == 1) return lerp(a, b, smoothstep(-20, 90, at.y));                                                             // Fade
    if (pattern == 7 || pattern == 20) {                                                                                        // Mesh, Lattice
        float2 g = abs(frac(float2(q.x + q.y, q.x - q.y) / 11) - .5);
        return lerp(a, b, smoothstep(.36, .44, max(g.x, g.y)));
    }
    if (pattern == 8) { float2 g = abs(frac(float2(q.x + 9 * n, q.y + 9 * m) / 15) - .5); return lerp(a, b, smoothstep(.45, .485, max(g.x, g.y))); }      // Web
    if (pattern == 9 || pattern == 29) return lerp(a, b, smoothstep(.1, .3, sin(q.y * .55 + 14 * (n - .5) + q.x * .12)));       // Tiger, Lines
    if (pattern == 15 || pattern == 18 || pattern == 27) {                                                                      // Scales, Flowers, Dots
        float2 g = q / 9; g.x += .5 * fmod(floor(g.y) + 100, 2);
        return lerp(a, b, smoothstep(.40, .32, length(frac(g) - .5)) * step(.25, m));
    }
    if (pattern == 21) return lerp(a, b, step(.62, frac((at.x * .8 + at.y) / 58 + .15)));                                       // Race
    return lerp(a, b, smoothstep(.46, .56, n));                                                                                 // in patches
}

float4 shade(Point i) {
    float3 v = normalize(eye.xyz - i.world), n = normalize(i.normal), dx = ddx(i.world), dy = ddy(i.world);
    if (dot(n, v) < 0) n = normalize(n - 2 * dot(n, v) * v);
    float3 color = p[0].rgb;
    float rough = p[0].w, high = 0;                 // high: millimetres
    float2 at = i.uv * 100, grain = cloud(i.local.xy * 21 + i.local.z * 13), small = cloud(i.local.zy * 74 + i.local.x * 47);
    int kind = int(p[1].y), dye = int(p[1].z);
    if (kind == 1) {
        // the field of pressed scales between the wrist and the knuckles: rows of blunt lozenges with grooves between them
        float2 q = float2(at.x + .16 * at.y + 1, at.y - .10 * at.x - 38);
        float field = saturate((23 - abs(q.x)) / 1.5) * saturate((22 - abs(q.y) - .12 * abs(q.x)) / 1.5);
        float2 cell = q / float2(7.6, 5.6);
        cell.x += .5 * fmod(floor(cell.y) + 100, 2);
        float2 f = abs(frac(cell) - .5) * float2(7.6, 5.6);
        float groove = 1 - smoothstep(.25, 1.1, min(3.8 - f.x, 2.8 - f.y));
        color = dye ? dyed(dye - 1, at, p[1].w) : color * float3(.62, .56, .54);
        color = lerp(color, float3(.155, .155, .17), .72 * groove * field);
        color *= 1 - .10 * field;
        high -= .5 * groove * field;
        color *= .86 + .28 * grain.r;
        high += .07 * small.g;
    } else if (kind == 2) {
        color = (dye ? p[4].rgb : color * float3(.80, .80, .79)) * (.90 + .20 * grain.g);
        high += .09 * small.g + .12 * grain.r;
    } else if (kind == 0) {
        color = lerp(color, float3(.56, .405, .285), .88) * (.95 + .10 * grain.r);
        color = lerp(color, color * float3(1.03, .90, .85), .35 * smoothstep(.45, .8, grain.g));
        high += .05 * small.r;
    } else if (kind == 6) {
        color = lerp(color, float3(.17, .19, .24), .5) * (.8 + .4 * grain.r);
        high += .05 * step(.5, frac((i.local.x + i.local.y) * 900));
    } else if (kind == 4) {
        color *= float3(.80, .78, .80), rough += .10 * (grain.r - .5);
    }
    float h = high * .001 * length(dx) / max(length(ddx(i.local)), 1e-9);
    float3 a = cross(dy, n), b = cross(n, dx);
    float det = dot(dx, a);
    n = normalize(abs(det) * n - sign(det) * (ddx(h) * a + ddy(h) * b));

    float3 c = toLinear(color), key = normalize(p[5].xyz), back = normalize(p[6].xyz);
    float metal = p[1].x;
    float3 sum = lamp(n, v, key, float3(1, .965, .91) * p[5].w, c, rough, metal) + lamp(n, v, back, float3(.72, .82, 1) * p[6].w, c, rough, metal)
               + around(n, v, float3(.62, .66, .72), float3(.20, .21, .23), float3(.055, .05, .05), c, rough, metal);
    if (kind == 4) sum *= lerp(.26, 1.15, smoothstep(-.1, .75, reflect(-v, n).y));      // polished: the dark floor is seen in it as well
    // light goes a little way into skin and comes out red at the border of the shadow; cloth and leather catch it at their rims
    if (kind == 0) sum += c * float3(.20, .08, .04) * saturate(.55 - abs(dot(n, key) - .05)) * p[5].w;
    if (kind == 1 || kind == 2 || kind == 6) sum += c * .30 * pow(1 - saturate(dot(n, v)), 3);
    sum += c * .10 * saturate(dot(n, v));
    return float4(toScreen(sum), 1);
}
