// Glass over the page itself: the kept picture is blurred once more over many places, and what lies beyond a box is mirrored into it
// p[0]: colour that is mixed in, with its share; p[1]: the box (left, top, right, bottom) in pixels; p[2]: sigma in pixels, saturation
float4 effect(Px i) {
    const int count = 72;
    float2 size = p[1].zw - p[1].xy;
    float3 sum = 0;
    float all = 0;
    [loop] for (int k = 0; k < count; k++) {
        float r = 2.2 * sqrt((k + .5) / count), w = exp(-.5 * r * r);
        float2 at = (i.pos.xy + float2(cos(k * 2.39996), sin(k * 2.39996)) * r * p[2].x - p[1].xy) / size;
        at = p[1].xy + size * (1 - abs(1 - 2 * frac(at * .5)));
        sum += backdrop.SampleLevel(linearClamp, at * screen.zw, 0).rgb * w;
        all += w;
    }
    sum /= all;
    sum = lerp(dot(sum, float3(.2126, .7152, .0722)), sum, p[2].y);
    return float4(lerp(sum, p[0].rgb, p[0].a), 1);
}
