// A pane of glass over the sky: the blurred picture behind it, more colourful and darker.
// tex0: the blurred pictures; p0: the one of this pane (left, top, right, bottom)
// p1: how much of the brightness and of the colour comes through, grey that is added, share of the solid ground
// p2: veil over the glass (colour, strength), p3: the solid ground, p4: radius of the left corners when only these are round
float4 effect(Px i) {
    float3 c = tex0.SampleLevel(linearClamp, lerp(p[0].xy, p[0].zw, saturate(i.uv)), 0).rgb;
    float y = dot(c, float3(.2126, .7152, .0722));
    c = saturate(y * p[1].x + (c - y) * p[1].y + p[1].z);
    c = lerp(c, p[2].rgb, p[2].a);
    float inside = p[4].x == 0 ? 1 : saturate(.5 - corner(i.at, float2(box.z + 4 * abs(p[4].x), box.w), p[4].x));
    return float4(lerp(c, p[3].rgb, p[1].w), 1) * inside;
}
