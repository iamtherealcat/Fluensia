// A turned picture with round corners in a box that holds all of it.
// p0: middle of the picture in the box and its size, pixels; p1: cosine and sine of the turn, corner radius in pixels, brightness
float4 effect(Px i) {
    float2 d = i.at - p[0].xy, at = float2(dot(d, p[1].xy), dot(d, float2(-p[1].y, p[1].x))) + p[0].zw * .5;
    return float4(tex0.Sample(linearClamp, saturate(at / p[0].zw)).rgb * p[1].w, 1) * saturate(.5 - corner(at, p[0].zw, p[1].z));
}
