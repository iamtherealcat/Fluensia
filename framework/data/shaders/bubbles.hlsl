// Round bubbles that drift through a filled bar. Near its front they swell and fade away.
// p[0]: colour, p[1]: place of bubble 0, its number, seconds; every length is a part of the height of the bar
float4 effect(Px i) {
    const float gap = 2.4, size = .2;
    float2 at = i.at / box.w;
    float k = round((at.x - p[1].x) / gap), n = k + p[1].y;
    float2 c = float2(p[1].x + k * gap, .5 + .117 * sin(2.2 * p[1].z + 1.71 * n));
    float whole = saturate((box.z / box.w - c.x - .37) / 1.3);
    float r = size * (1 + .19 * sin(2.65 * n)) * (2.6 - 1.6 * whole);
    float a = saturate(.5 + (r - length(at - c)) * box.w) * whole * p[0].a;
    return float4(p[0].rgb * a, a);
}
