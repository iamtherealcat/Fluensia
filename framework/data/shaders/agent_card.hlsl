// The ground of a small card in the selector of the agents: the light of the large cards (skins_card.hlsl), whose ring is weaker where
// it begins. p0, p1: colours of the upper left and the lower right corner; p2: pixels per unit of a large card
float4 effect(Px i) {
    float2 at = i.at / p[2].x, size = box.zw / p[2].x;
    float3 c = lerp(p[0].rgb, p[1].rgb, saturate(dot(at, size) / dot(size, size)));
    float light = .3 * smoothstep(0, 1, 1 - length(at - float2(5, 0)) / 120);
    float depth = 107.3 - length(at - float2(155.3, 28));      // into the ring
    float ring = smoothstep(-3, 3, depth) * smoothstep(-2.8, 2.8, length(at - float2(170.2, 24)) - 82.1);
    ring *= lerp(.045, .112, max(smoothstep(0, 30, depth), smoothstep(40, 80, at.y)));
    return float4(lerp(lerp(c, 1, light), 1, ring), 1);
}
