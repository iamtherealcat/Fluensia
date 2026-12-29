// The ground of a game card: the poster below a soft strip, the lower half under a dark veil, on it a plate of glass.
// p0: pixels per point, top and height of the poster in the card, grey veil of a card that is not chosen
// p1: the dark veil and how dense it gets; p2: size of the card in points, corner radius of the plate; p3: the plate in points
static const float3 luma = float3(.2126, .7152, .0722);
float3 soft(float2 at, float sigma, float level) {      // the poster once more, larger than the whole card and far out of focus
    const float high = p[2].y * 1.12;
    const float2 size = float2(high * p[2].x / p[0].z, high);
    float3 sum = 0;
    float all = 0;
    [loop] for (int k = 0; k < 40; k++) {
        float r = sqrt((k + .5) / 40) * 2.3, a = k * 2.39996, w = exp(-.5 * r * r);
        sum += tex0.SampleLevel(linearClamp, (at + r * sigma * float2(cos(a), sin(a)) - p[2].xy * .5) / size + .5, level).rgb * w;
        all += w;
    }
    return sum / all * .965 + 9 / 255.;
}
float4 effect(Px i) {
    float2 at = i.at / p[0].x;
    float below = at.y - p[0].y, own = below > p[0].z ? 0 : saturate((below - 1.5) / 19.5);
    float3 c = tex0.Sample(linearClamp, saturate(float2(at.x / p[2].x, below / p[0].z))).rgb;
    if (own < 1) c = lerp(soft(at, 26, 5), c, own);
    c = lerp(c, p[1].rgb, p[1].a * saturate((at.y - 159.5) / 89));
    c = lerp(c, 30 / 255., p[0].w);
    float plate = saturate(.5 - corner(at - p[3].xy, p[3].zw, p[2].z) * p[0].x);
    if (plate > 0) {
        float3 behind = lerp(soft(at, 80, 7), p[1].rgb, p[1].a);
        c = lerp(c, lerp(dot(behind, luma), behind, 1.6) * .35 + float3(24, 24, 22) / 255 * .65, plate);
    }
    return float4(c, 1);
}
