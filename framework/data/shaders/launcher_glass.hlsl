// Glass of what floats over a page: it only sees what lies right below it, far out of focus and mirrored at its edges.
// p0: how much of the brightness and of the colour comes through, grey that is added, width of the blur in pixels; p1: the box, pixels
float bell(float way) { way /= p[0].w; return exp(-.5 * way * way); }
float4 effect(Px i) {
    const float2 size = p[1].zw - p[1].xy, at = i.pos.xy - p[1].xy;
    float4 sum = 0;
    [loop] for (int row = 0; row < 4; row++) {
        float y = (row + .5) / 4 * size.y, share = bell(y - at.y) + bell(y + at.y) + bell(2 * size.y - y - at.y);
        [loop] for (int k = -10; k <= 10; k++) {
            float way = k * .24 * p[0].w, x = 1 - abs(1 - fmod(abs(at.x + way) / size.x, 2));
            sum += backdrop.SampleLevel(linearClamp, (p[1].xy + float2(x * size.x, y)) * screen.zw, 0) * share * bell(way);
        }
    }
    float3 c = sum.rgb / max(sum.a, 1e-4);
    float grey = dot(c, float3(.2126, .7152, .0722));
    return float4(saturate(grey * p[0].x + (c - grey) * p[0].y + p[0].z), 1);
}
