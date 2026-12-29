// The ground of a skin card. p0, p1: colours of the upper left and the lower right corner; p2: pixels per unit, strength of the
// light, of the watermark; tex0: the watermark, white with its cover as alpha
float4 effect(Px i) {
    float2 at = i.at / p[2].x, size = box.zw / p[2].x;
    float3 c = lerp(p[0].rgb, p[1].rgb, saturate(dot(at, size) / dot(size, size)));
    float light = .3 * smoothstep(0, 1, 1 - length(at - float2(5, 0)) / 120);
    float ring = smoothstep(2.4, -2.4, length(at - float2(155.3, 28)) - 107.3) * smoothstep(-2.4, 2.4, length(at - float2(170.2, 24)) - 82.1);
    ring *= lerp(.105, .145, smoothstep(0, 63, at.y));
    c = lerp(c, 1, light * p[2].y);
    c = lerp(c, 1, ring * p[2].y);
    c = lerp(c, 1, tex0.Sample(linearClamp, i.uv).a * p[2].z);
    return float4(c, 1);
}
