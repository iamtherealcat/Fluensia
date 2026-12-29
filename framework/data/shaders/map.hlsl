// The ground of a tile on the page Мир: a place in coarse blocks under a dark grid, or sharp when it is chosen.
// The blocks run into each other a little, as those of a picture that was made small first.
// p0: opacity of the coarse picture, how sharp it is, 1 with a picture, opacity of a plain light ground without one
// p1: size of a cell, place of the first line of the grid (x, y), width of a line (pixels); p2: place of the first block (x), dark of a line, light of the blocks
float4 effect(Px i) {
    float cell = p[1].x;
    float2 q = i.at - p[1].yz, d = abs(q - cell * round(q / cell));
    float line_ = saturate(.5 + p[1].w / 2 - min(d.x, d.y)) * p[2].y, sharp = p[0].y;
    if (p[0].z < .5) {                                          // no place: only the grid, which goes away when the tile is chosen
        float a = 1 - (1 - p[0].w) * (1 - line_ * (1 - sharp));
        return float4(p[0].w * (1 - line_ * (1 - sharp)).xxx, a) * p[0].x;
    }
    float2 start = float2(p[2].x, p[1].z), corner_ = floor((i.at - start) / cell) * cell + start;
    float3 c = 0;
    [unroll] for (int y = 0; y < 4; y++) [unroll] for (int x = 0; x < 4; x++)
        c += tex0.SampleLevel(linearClamp, saturate((corner_ + cell * (.5 + (float2(x, y) - 1.5) * .42)) / box.zw), 0).rgb / 16;
    float4 coarse = float4(c * p[2].z * (1 - line_), 1) * p[0].x;
    return lerp(coarse, float4(tex0.Sample(linearClamp, i.uv).rgb, 1), sharp);
}
