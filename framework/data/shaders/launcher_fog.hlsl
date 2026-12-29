// Dark glass: the blurred page below, or a blurred picture, darker and more colourful.
// p0: how much of the brightness and of the colour comes through, grey that is added, 1: the picture in tex0
// p1: the part of the picture; without a picture the part of the page (pixels) that is taken, zero: all of it
// p2: colour that is added
float4 effect(Px i) {
    float4 b = p[0].w > 0 ? tex0.SampleLevel(linearClamp, lerp(p[1].xy, p[1].zw, i.uv), 0) : backdrop.SampleLevel(linearClamp, (p[1].z > 0 ? clamp(i.pos.xy, p[1].xy, p[1].zw) : i.pos.xy) * screen.zw, 0);
    float3 c = b.rgb / max(b.a, .05);           // at the edge of the window nothing is mixed in from outside
    float grey = dot(c, float3(.2126, .7152, .0722));
    return float4(saturate(grey * (p[0].x - p[0].y) + c * p[0].y + p[0].z + p[2].rgb), 1);
}
