// The grid of small squares of the switches and sliders, every square in the middle of its cell.
// p[0]: colour; p[1]: cell in pixels, columns, rows, left edge of the first column in pixels; p[2].x: 0 a size for every column,
// 1 for every cell, 2 a slider. p[3..]: these sizes as parts of a cell.
// Slider: p[2].y size of the squares as part of a cell, p[2].z where the filled part ends in pixels, p[2].w column of the light;
// p[3]: opacity at rest, filled, added by the light; p[4]: width of the light in columns, columns between two lights
float cover(float d, float h) { return saturate(min(d + .5, h) - max(d - .5, -h)); }       // of a pixel at d by a line from -h to h
float4 effect(Px i) {
    float cell = p[1].x, sum = 0;
    float2 g = float2(i.at.x - p[1].w, i.at.y - (box.w - cell * p[1].z) * .5) / cell - .5, first = floor(g);
    for (int k = 0; k < 4; k++) {
        float2 n = first + float2(k & 1, k >> 1), d = (g - n) * cell;
        if (n.x < 0 || n.y < 0 || n.x >= p[1].y || n.y >= p[1].z) continue;
        float size = p[2].y, a = 1;
        if (p[2].x < 1.5) {
            int at = int(n.x + (p[2].x > .5 ? n.y * p[1].y : 0));
            size = p[3 + at / 4][at % 4];
        } else {
            float away = n.x - p[2].w;
            away -= p[4].y * round(away / p[4].y);
            // a square that the thumb cuts is part of both
            float lit = p[3].y + p[3].z * smoothstep(0, 1, 1 - abs(away) / p[4].x);
            a = i.at.x < p[2].z ? lit : p[3].x;
        }
        float h = size * cell * .5;
        sum += cover(d.x, h) * cover(d.y, h) * a;
    }
    float a = saturate(sum) * p[0].a;
    return float4(p[0].rgb * a, a);
}
