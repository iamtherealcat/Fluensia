// The sky with its pixel clouds. tex0: tones of the cells (far, dark, near, streaks), tex1: outlines on the finer raster.
// p0: corner of the part that is shown, units of the sky per pixel, height of the sky; p1: cell, fine cell, 1 / size of tex1
// p2: veil over the picture (colour, strength); p3 to p5: sky from the top to the bottom
// p6: lightest dots, p7: lit side, p8: body, p9: shade, p10: dark side of the clouds, p11: streaks
struct Step { float3 ground, dot; float side; };

// share of the square from a to b that a centred square covers; its area is 1 / scale
float cover(float2 a, float2 b, float2 middle, float reach, float scale) {
    float2 o = max(min(b, middle + reach) - max(a, middle - reach), 0);
    return o.x * o.y * scale;
}
Step bright(float v) {
    Step s;
    s.ground = v < 1 ? p[7].rgb : p[8].rgb;
    s.dot = v < 0 ? p[6].rgb : v < 1 ? p[8].rgb : p[9].rgb;
    s.side = v < -.12 ? .25 : v < .15 ? 0 : v < 1 ? v : v - 1;
    return s;
}
Step dark(float v, float3 sky) {
    Step s;
    s.ground = v < 1 ? p[9].rgb : sky;
    s.dot = p[10].rgb;
    s.side = v < .15 ? 0 : v < 1 ? .8 * v : .88 * (2 - v);       // the darkest dots never close the cell
    return s;
}
float4 effect(Px i) {
    float unit = p[0].z, cell = p[1].x, fine = p[1].y, area = 1 / (unit * unit);
    float2 at = p[0].xy + i.at * unit, a = at - unit * .5, b = at + unit * .5;
    // the outlines: a linear sample at the right place is the exact average over the pixel
    float2 edge = floor(b / fine), share = saturate((b / fine - edge) * fine / unit);
    float4 mask = tex1.SampleLevel(linearClamp, (edge - .5 + share) * p[1].zw, 0);
    float3 sum = 0;
    int2 from = floor(a / cell), to = floor(b / cell);
    for (int y = from.y; y <= to.y; y++)
        for (int x = from.x; x <= to.x; x++) {
            float2 middle = (float2(x, y) + .5) * cell;
            float weight = cover(a, b, middle, cell * .5, area);
            float4 v = (tex0.Load(int3(max(x, 0), max(y, 0), 0)) * 255 - 1) / 100 - .5;
            float down = saturate((middle.y / p[0].w - .1) / .8);
            float3 sky = down < .5 ? lerp(p[3].rgb, p[4].rgb, down * 2) : lerp(p[4].rgb, p[5].rgb, down * 2 - 1);
            float3 c = lerp(sky, p[11].rgb, cover(a, b, middle, max(v.w, 0) * cell * .5, area) / max(weight, 1e-4));
            Step s = bright(v.x);
            c = lerp(c, lerp(s.ground, s.dot, cover(a, b, middle, s.side * cell * .5, area) / max(weight, 1e-4)), mask.x);
            s = dark(v.y, sky);
            c = lerp(c, lerp(s.ground, s.dot, cover(a, b, middle, s.side * cell * .5, area) / max(weight, 1e-4)), mask.y);
            s = bright(v.z);
            c = lerp(c, lerp(s.ground, s.dot, cover(a, b, middle, s.side * cell * .5, area) / max(weight, 1e-4)), mask.z);
            sum += c * weight;
        }
    return float4(lerp(sum, p[2].rgb, p[2].a), 1);
}
