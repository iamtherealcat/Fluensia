// The fields of the colour picker. p[0]: colour (rgb); p[1].x: 0 the field of a hue, 1 all hues, 2 opacity over a chequered
// ground, 3 a gradient; p[1].y: size of a cell of that ground in pixels, p[1].z: number of stops, p[2..9]: their colours,
// p[10..11]: their places. Colours are mixed the way the eye sees it (OKLab).
float3 rainbow(float h) { return saturate(abs(frac(h + float3(0, 2, 1) / 3) * 6 - 3) - 1); }
float3 lab(float3 c) {
    c = c <= .04045 ? c / 12.92 : pow(abs(c + .055) / 1.055, 2.4);
    float3 l = pow(max(mul(float3x3(.4122215, .5363325, .0514460, .2119035, .6806995, .1073970, .0883025, .2817188, .6299787), c), 0), 1 / 3.);
    return mul(float3x3(.2104543, .7936178, -.0040720, 1.9779985, -2.4285922, .4505937, .0259040, .7827718, -.8086758), l);
}
float3 colour(float3 l) {
    l = mul(float3x3(1, .3963378, .2158038, 1, -.1055613, -.0638542, 1, -.0894842, -1.2914855), l);
    float3 c = saturate(mul(float3x3(4.0767417, -3.3077116, .2309699, -1.2684380, 2.6097574, -.3413194, -.0041961, -.7034186, 1.7076147), l * l * l));
    return c <= .0031308 ? c * 12.92 : 1.055 * pow(c, 1 / 2.4) - .055;
}
float4 effect(Px i) {
    float2 u = saturate(i.uv);
    float3 c;
    float opacity = 1;
    if (p[1].x < .5) c = colour(lerp(lab(1), lab(p[0].rgb), u.x)) * (1 - u.y - .2 * u.y * (1 - u.y));
    else if (p[1].x < 1.5) {
        float k = floor(u.x * 6) / 6;           // between two of the six pure colours
        c = colour(lerp(lab(rainbow(k)), lab(rainbow(k + 1 / 6.)), (u.x - k) * 6));
    } else if (p[1].x < 2.5) {
        float2 k = floor(i.at / p[1].y);
        c = lerp(frac((k.x + k.y) * .5) > .25 ? .43 : .305, p[0].rgb, u.x);
    } else {
        // between the two nearest stops
        float4 a = float4(p[2].rgb, -1), b = float4(p[2].rgb, 2);
        float2 alpha = p[2].a;
        for (int n = 0; n < int(p[1].z); n++) {
            float at = p[10 + n / 4][n % 4];
            if (at <= u.x && at >= a.w) a = float4(p[2 + n].rgb, at), alpha.x = p[2 + n].a;
            if (at >= u.x && at < b.w) b = float4(p[2 + n].rgb, at), alpha.y = p[2 + n].a;
        }
        if (a.w < 0) a = b, alpha.x = alpha.y;
        if (b.w > 1) b = a, alpha.y = alpha.x;
        float t = b.w > a.w ? (u.x - a.w) / (b.w - a.w) : 0;
        c = colour(lerp(lab(a.rgb), lab(b.rgb), t)), opacity = lerp(alpha.x, alpha.y, t);
    }
    c += (grain(i.pos.xy) - .5) / 255;
    return float4(saturate(c) * opacity, opacity);
}
