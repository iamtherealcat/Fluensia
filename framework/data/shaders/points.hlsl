// round points in a square grid. p0: their colour, p1: step of the grid, radius, place of the first one
float4 effect(Px i) {
    float2 q = i.at - p[1].z;
    float d = length(q - p[1].x * round(q / p[1].x));
    return float4(p[0].rgb, 1) * p[0].a * saturate(p[1].y + .5 - d);
}
