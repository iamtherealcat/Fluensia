// A sticker on the side of a weapon: the surface of the weapon is drawn once more over itself, only where the sticker lies.
// Row 0: its middle (x, y in the weapon), half of its side, opacity; rows 5 and 6 the lamps. texture 0: the picture, premultiplied
float4 shade(Point i) {
    float3 face = normalize(cross(ddx(i.local), ddy(i.local)));
    float2 q = (i.local.xy - p[0].xy) / p[0].z;
    if (i.local.z < 0) q.x = -q.x;                              // it can be read on both sides
    clip(1 - max(abs(q.x), abs(q.y)));
    clip(abs(face.z) - .55);
    float4 c = tex0.Sample(linearClamp, q * float2(.5, -.5) + .5);
    float3 v = normalize(eye.xyz - i.world), n = normalize(i.normal);
    if (dot(n, v) < 0) n = -n;
    float3 color = toLinear(c.rgb / max(c.a, 1e-3));
    float3 sum = lamp(n, v, normalize(p[5].xyz), float3(1, .965, .91) * p[5].w, color, .34, 0) + lamp(n, v, normalize(p[6].xyz), float3(.72, .82, 1) * p[6].w, color, .34, 0)
               + around(n, v, float3(.62, .66, .72), float3(.20, .21, .23), float3(.055, .05, .05), color, .34, 0) + color * .10 * saturate(dot(n, v));
    return float4(toScreen(sum), 1) * c.a * p[0].w;
}
