#include "../headers/clouds.hpp"

namespace fluensia {
namespace {
constexpr float smallest = .009f;           // puffs below this radius are not drawn
uint8_t Code(float tone) { return uint8_t(1 + std::lround((std::clamp(tone, -.3f, 2.f) + .5f) * 100)); }
float At(std::span<const float> line, float t) {
    const float q = unit(t) * float(line.size() - 1);
    const size_t i = std::min(size_t(q), line.size() - 2);
    return lerp(line[i], line[i + 1], q - float(i));
}
// the outline: a circle with seven round lobes of slightly different size
float Lobe(float angle, float turn) { return .874f + .19f * std::abs(std::cos(3.5f * angle + turn)) * (1 + .22f * std::sin(3 * angle + 5 * turn)); }
} // namespace

void Field::Paint(float width, float height, float size, double seconds, const Weather& weather) {
    w = width, h = height;
    cell = std::max({size, w / mostX, h / mostY});
    fine = std::max({1.5f, std::floor(size / 3), w / mostFineX, h / mostFineY});
    x = int(std::ceil(w / cell - .001f)), y = int(std::ceil(h / cell - .001f));
    fineX = int(std::ceil(w / fine - .001f)), fineY = int(std::ceil(h / fine - .001f));
    tones.assign(size_t(x) * size_t(y) * 4, 0), covers.assign(size_t(fineX) * size_t(fineY) * 4, 0);
    for (size_t s = 0; s < weather.sheets.size(); s++) {
        const Sheet& sheet = weather.sheets[s];
        reach.assign(size_t(x) * size_t(y), 1e9f);
        const float period = sheet.period * h, margin = .13f * h;
        const double way = seconds * double(sheet.speed) * double(h);
        const auto place = [&](const Puff& p, float px) {
            const float py = p.y * h, below = p.y - At(sheet.line, px / w), r = p.r * h * unit(below / sheet.soft), most = r * 1.15f, own = p.tone + sheet.law[0] + sheet.deep * below;
            if (r < smallest * h || px + most < 0 || px - most > w || py - most > h) return;
            // tones at the middle of the cells: inside a puff its own, close to the outline those of the nearest puff
            const int x0 = std::max(0, int((px - most) / cell)), x1 = std::min(x - 1, int((px + most) / cell));
            const int y0 = std::max(0, int((py - most) / cell)), y1 = std::min(y - 1, int((py + most) / cell));
            for (int j = y0; j <= y1; j++)
                for (int i = x0; i <= x1; i++) {
                    const float dx = ((float(i) + .5f) * cell - px) / r, dy = ((float(j) + .5f) * cell - py) / r, d = std::sqrt(dx * dx + dy * dy);
                    float& old = reach[size_t(j) * size_t(x) + size_t(i)];
                    if (d > 1.15f || (d >= 1 && d >= old)) continue;
                    old = std::min(d, 1.f);
                    const float tone = own + sheet.law[1] * dx + sheet.law[2] * dy - sheet.law[3] * std::sqrt(std::max(0.f, 1 - d * d)) + sheet.law[4] * d;
                    tones[(size_t(j) * size_t(x) + size_t(i)) * 4 + s] = Code(tone);
                }
            const int u0 = std::max(0, int((px - most) / fine)), u1 = std::min(fineX - 1, int((px + most) / fine));
            const int v0 = std::max(0, int((py - most) / fine)), v1 = std::min(fineY - 1, int((py + most) / fine));
            for (int j = v0; j <= v1; j++)
                for (int i = u0; i <= u1; i++) {
                    uint8_t& cover = covers[(size_t(j) * size_t(fineX) + size_t(i)) * 4 + s];
                    if (cover) continue;
                    const float dx = ((float(i) + .5f) * fine - px) / r, dy = ((float(j) + .5f) * fine - py) / r, d = dx * dx + dy * dy;
                    if (d < .76f || (d < 1.32f && std::sqrt(d) < Lobe(std::atan2(dy, dx), p.turn))) cover = 255;
                }
        };
        for (const Puff& p : sheet.puffs) {
            float px = float(std::fmod(double(p.x) * double(h) - way + double(margin), double(period)));
            for (px = (px < 0 ? px + period : px) - margin; px < w + margin; px += period) place(p, px);
        }
    }
    for (const Streak& s : weather.streaks) {
        const float half = s.w * h, thick = s.h * h, period = streakPeriod * h;
        float middle = float(std::fmod(double(s.x) * double(h) - seconds * double(streakSpeed) * double(h) + double(half), double(period)));
        for (middle = (middle < 0 ? middle + period : middle) - half; middle - half < w; middle += period) {
            const int x0 = std::max(0, int((middle - half) / cell)), x1 = std::min(x - 1, int((middle + half) / cell));
            const int y0 = std::max(0, int((s.y * h - thick) / cell)), y1 = std::min(y - 1, int((s.y * h + thick) / cell));
            for (int j = y0; j <= y1; j++)
                for (int i = x0; i <= x1; i++) {
                    const float u = ((float(i) + .5f) * cell - middle) / half, v = 1 - u * u - std::abs((float(j) + .5f) * cell - s.y * h) / thick;
                    uint8_t& tone = tones[(size_t(j) * size_t(x) + size_t(i)) * 4 + 3];
                    if (v > 0) tone = std::max(tone, Code(std::min(.45f, .03f + s.tone * v)));
                }
        }
    }
}
} // namespace fluensia
