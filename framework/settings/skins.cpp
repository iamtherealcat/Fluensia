#include "skins.hpp"

namespace fluensia {
const RarityLook rarities[rarityCount]{
    {"Стандартное", hex(0x8E9399), hex(0x363539), hex(0x1C1D1F)},
    {"Ширпотреб", hex(0xB4C2D3), hex(0xAABFDB), hex(0x515860)},
    {"Промышленное", hex(0x649BD9), hex(0x5A97DF), hex(0x2F4A6C)},
    {"Армейское", hex(0x516AFF), hex(0x2F4FFB), hex(0x293371)},
    {"Запрещённое", hex(0x8B47FF), hex(0x752AFD), hex(0x412670)},
    {"Засекреченное", hex(0xD62CEE), hex(0xD618EA), hex(0x5D1566)},
    {"Тайное", hex(0xF24B54), hex(0xF13636), hex(0x672528)},
};
const WearStep wearSteps[5]{
    {"FN", "Прямо с завода", .07f, hex(0x53BC7B)},
    {"MW", "Немного поношенное", .15f, hex(0x7F9358)},
    {"FT", "После полевых испытаний", .38f, hex(0xA8984C)},
    {"WW", "Поношенное", .45f, hex(0xB07A47)},
    {"BS", "Закалённое в боях", 1, hex(0xB1564B)},
};
int StepOf(float wear) {
    for (int i = 0; i < 4; i++) if (wear < wearSteps[i].to) return i;
    return 4;
}
const char* const stickerNames[stickerCount]{"Граффити", "Пирамида", "Рыба", "Мухомор", "Рисунок"};
const char* const charmNames[charmCount]{"Ключ", "Робот", "Кристалл", "Фонарь"};

namespace {
using enum Pattern;
constexpr unsigned frame = 0x75736B;            // the grey frame of a pistol that has no pattern

std::vector<Skin> Glock() {
    return {
        {"AXIA", rMagenta, "Sport & Field Collection", {Sport, {0x35B4E2, 0x15161B, 0x2A2A2E, 0}, 0, 0, 1, .4f, .1f},
            Finish{Pearl, {0xB4B6C0, 0x7C6E94, 0x94709E, 0x118FA2}, 0, 0, 1, .34f, .1f, false, false, 0x118FA2}},
        {"Block-18", rPurple, "Kilowatt Collection", {Blocks, {0xDDD9CF, 0x35363B, 0xC2252B, 0xD2A41C}, 0, 0, 1, .45f, 0, false, false, 1}},
        {"Blue Fissure", rBlue, "Italy Collection", {Marble, {0x3C4390, 0x2A2C66, 0x6A6472, 0x55505E}, 0x6B6270, 0, 1, .45f, .3f}},
        {"Brass", rPurple, "Dust Collection", {Plain, {0x6B5E18, 0x403708, 0, 0}, frame, 0, 1, .28f, .9f}},
        {"Bullet Queen", rRed, "Prisma 2 Collection", {Comic, {0xF0A51C, 0x17171A, 0xC2233C, 0xF0E9DA}, 0, 0, 1, .4f, .05f}},
        {"Bunsen Burner", rBlue, "Winter Offensive Collection", {Flame, {0x36CFE0, 0x15627E, 0x0E1A26, 0x0E1A26}, frame, 0, 1, .3f, .5f}},
        {"Candy Apple", rBlue, "Italy Collection", {Plain, {0xE21E20, 0xA31012, 0, 0}, frame, 0, 1, .3f, .1f}},
        {"Catacombs", rBlue, "Chroma 3 Collection", {Skulls, {0x3B3C3F, 0x84847F, 0x232326, 0}, frame, 0, 1, .5f, .2f}},
        {"Clear Polymer", rBlue, "Snakebite Collection", {Clear, {0xC3CDD6, 0x7D8790, 0x4E3118, 0x9EA9B4}, 0x4A2C17, 0, 1, .25f, .1f, true}},
        {"Coral Bloom", rBlue, "Fever Collection", {Flowers, {0xE97B52, 0xF6B39A, 0xA9323A, 0x3E4A3A}, 0, 0, 1, .5f, .05f}},
        {"Death Rattle", rLight, "Bank Collection", {Camo, {0x5B4B37, 0x3C3125, 0x8B7651, 0x4B3E2E}, 0, 0, 1, .6f, 0}},
        {"Dragon Tattoo", rPurple, "Arms Deal Collection", {Scroll, {0x19191D, 0x3C3C44, 0, 0}, frame, 0, 1, .22f, .6f}},
        {"Fade", rPurple, "Assault Collection", {Fade, {0xA8672A, 0x6A2A4C, 0x3A2E5C, 0x33508C}, frame, 0, 1, .26f, .85f}},
        {"Franklin", rPurple, "Overpass Collection", {Notes, {0xCFCDBE, 0x3E4740, 0x8B9184, 0xE8E6DA}, 0, 0, 1, .5f, 0}},
        {"Fully Tuned", rRed, "Gallery Collection", {Race, {0xF1EFF3, 0x37C3DA, 0xE84E9E, 0x1C1C24}, 0, 0, 1, .32f, .1f}},
        {"Gamma Doppler Emerald", rRed, "Gamma Collection", {Marble, {0x12A24A, 0x0A4F28, 0x3CE07C, 0x063018}, frame, 0, 1, .14f, .5f}},
        {"Gamma Doppler Phase 1", rRed, "Gamma Collection", {Marble, {0x2A5C96, 0x3E2C74, 0x2CA58C, 0x14182E}, frame, 0, 1, .14f, .5f}},
        {"Gamma Doppler Phase 2", rRed, "Gamma Collection", {Marble, {0x169A80, 0x0F5C5C, 0x36D08E, 0x0C2C38}, frame, 0, 1.2f, .14f, .5f}},
        {"Gamma Doppler Phase 3", rRed, "Gamma Collection", {Marble, {0x18909A, 0x0E4A66, 0x2CC0B0, 0x0A2030}, frame, 0, .9f, .14f, .5f}},
        {"Gamma Doppler Phase 4", rRed, "Gamma Collection", {Marble, {0x1C9C6A, 0x126070, 0x5AD078, 0x0B2A2E}, frame, 0, 1.1f, .14f, .5f}},
        {"Ghost Protocol", rRed, "Gallery Collection", {Comic, {0x8FA9B8, 0x202A36, 0xD8E4EA, 0x4E6677}, 0, 0, 1.2f, .4f, .1f}},
        {"Glockingbird", rBlue, "Riptide Collection", {Flowers, {0xD9A43C, 0xF1D58C, 0x3A7C86, 0x2C3B3D}, 0, 0, .9f, .5f, .05f}},
        {"Gold Toof", rMagenta, "Kilowatt Collection", {Comic, {0xD5A62A, 0x1D1A18, 0x8C1F28, 0xF2E3B0}, 0, 0, .9f, .35f, .3f}},
        {"Grinder", rBlue, "Chroma Collection", {Grooves, {0x2F3034, 0x18191B, 0x77797C, 0}, frame, 0, .7f, .3f, .9f}},
        {"High Beam", rLight, "Mirage Collection", {Plain, {0x3F61C9, 0x2A4390, 0, 0}, frame, 0, 1, .3f, .3f}},
        {"Moonrise", rPurple, "Clutch Collection", {Marble, {0x5B4A9A, 0x2B2C66, 0xD88AB0, 0x1B1C3E}, 0, 0, 1.6f, .35f, .2f}},
        {"Neo-Noir", rRed, "Prisma Collection", {Comic, {0xC9BFD6, 0x1D1B2A, 0xE24B8A, 0x4F9FD0}, 0, 0, 1.1f, .4f, .05f}},
        {"Nuclear Garden", rBlue, "Cache Collection", {Skulls, {0x4B5A30, 0xA8B65C, 0x2A3320, 0}, frame, 0, .8f, .5f, .05f}},
        {"Reactor", rPurple, "Cache Collection", {Lattice, {0x23252A, 0xC8A32A, 0x3A3D43, 0}, 0, 0, 1, .4f, .2f}},
        {"Vogue", rMagenta, "Fracture Collection", {Flowers, {0x2C2336, 0xE35F8E, 0xF4D3C0, 0x4B8E8A}, 0, 0, 1.2f, .4f, .05f}},
    };
}
std::vector<Skin> Awp() {
    return {
        {"Acheron", rBlue, "Nuke Collection", {Skulls, {0x46503C, 0xA7AD90, 0x2B3024, 0}, 0, 0, 1.6f, .5f, .1f}},
        {"Arsenic Spill", rPurple, "Radiant Collection", {Marble, {0x3E7A3A, 0x1D3A22, 0xA6D04A, 0x141B14}, 0x232823, 0, 1.6f, .35f, .2f}},
        {"Asiimov", rRed, "Phoenix Collection", {Race, {0xE9E9E6, 0xE0752A, 0x1E1E20, 0xE9E9E6}, 0, 0, 2.2f, .4f, .05f}},
        {"Atheris", rPurple, "Prisma Collection", {Scales, {0x3F7F8A, 0x1D3E48, 0xE0A23A, 0}, 0x1D2A30, 0, 1.3f, .4f, .1f}},
        {"BOOM", rMagenta, "eSports 2013 Collection", {Comic, {0xD9442E, 0x201A1A, 0xF0B43A, 0xF2EBDD}, 0, 0, 2, .4f, .05f}},
        {"Black Nile", rPurple, "Anubis Collection", {Scroll, {0x20222A, 0xB08A3C, 0, 0}, 0x20222A, 0, 1.6f, .35f, .3f}},
        {"CMYK", rPurple, "Gallery Collection", {Race, {0x32B7D6, 0xE0418E, 0xF0D03A, 0x1B1B1E}, 0, 0, 1.8f, .4f, .05f}},
        {"Capillary", rBlue, "Shattered Web Collection", {Lattice, {0x3A3338, 0xB63A40, 0x5A4A50, 0}, 0x2A2629, 0, 1.4f, .45f, .1f}},
        {"Chrome Cannon", rRed, "Kilowatt Collection", {Marble, {0xB9C0CC, 0x5C6472, 0xF2F5FA, 0x2A2E38}, 0, 0xAEB4C0, 1.5f, .12f, 1}},
        {"Chromatic Aberration", rRed, "Dreams & Nightmares Collection", {Comic, {0xD94A6A, 0x1C1C24, 0x3AC0C8, 0xEDE6EA}, 0, 0, 1.8f, .4f, .1f}},
        {"Containment Breach", rRed, "Shattered Web Collection", {Beast, {0x4E7A32, 0x1A2618, 0xB6E24A, 0x7A3A5C}, 0, 0, 1.4f, .4f, .1f}},
        {"Corporate Grey", rBlue, "Vertigo Collection", {Plain, {0x5E6166, 0x44474B, 0, 0}, 0x33353A, 0, 1, .4f, .4f}},
        {"Corticera", rMagenta, "Vanguard Collection", {Scroll, {0x4A5A6A, 0xC0A878, 0, 0}, 0x2C343C, 0, 1.8f, .4f, .2f}},
        {"Crakow!", rMagenta, "Kilowatt Collection", {Comic, {0xE0523A, 0x1F1C1E, 0x4AA0C0, 0xF0E4CC}, 0, 0, 1.6f, .4f, .05f}},
        {"Desert Hydra", rRed, "Mirage 2021 Collection", {Lore, {0xC59A52, 0x6E3A1E, 0xE8CC86, 0x3A5A58}, 0, 0, 1, .4f, .2f}},
        {"Dragon Lore", rRed, "Cobblestone Collection", {Lore, {0x9E7A3C, 0xB53A14, 0x9C8E16, 0x5A5A1E}, 0, 1, 1, .42f, .05f, false, false, 0x26261E}},
        {"Duality", rMagenta, "Revolution Collection", {Beast, {0x2B2224, 0x5C2A26, 0x8C4A3C, 0x171416}, 0x232022, 0, 1.2f, .4f, .1f}},
        {"Electric Hive", rMagenta, "eSports 2013 Collection", {Lattice, {0x3A2530, 0x54303E, 0x2A1C24, 0}, 0x35222C, 0, 1.6f, .55f, .1f}},
        {"Elite Build", rMagenta, "Chroma 2 Collection", {Race, {0x26241F, 0x26241F, 0xC98A2C, 0x1B1A19}, 0x1D1C1B, 0, 1.6f, .4f, .2f}},
        {"Exoskeleton", rPurple, "Broken Fang Collection", {Grooves, {0x15161B, 0x08080A, 0x2A2C34, 0}, 0x15161B, 0, 1.4f, .2f, .3f}},
        {"Exothermic", rPurple, "Radiant Collection", {Marble, {0xB0483A, 0x7A2A26, 0xD07A58, 0x4A1C1C}, 0x9C4034, 0, 1.6f, .45f, .1f}},
        {"Fade", rRed, "Control Collection", {Fade, {0x8C5A2A, 0x7E2E3A, 0x8A2C5A, 0x4A3A86}, 0x1C1B1E, 0, 1, .26f, .7f}},
        {"Fever Dream", rMagenta, "Spectrum Collection", {Flowers, {0x3C3038, 0xD0568E, 0x8AA08C, 0x1F1A20}, 0x2A2428, 0, 1.2f, .4f, .1f}},
        {"Graphite", rMagenta, "Bravo Collection", {Plain, {0x1B1C1F, 0x0D0D0F, 0, 0}, 0x1B1C1F, 0, 1, .2f, .7f}},
        {"Green Energy", rMagenta, "Radiant Collection", {Beast, {0x1E8A4A, 0x0D3A24, 0x5AE88C, 0x0A1C14}, 0x1C6A3C, 0, 1, .3f, .2f}},
        {"Gungnir", rRed, "Norse Collection", {Scroll, {0x1C2438, 0x3A4A72, 0, 0}, 0xD8C89C, 0xCDBE94, 1.6f, .3f, .4f}},
        {"Hyper Beast", rRed, "Falchion Collection", {Beast, {0x5A6E68, 0x26302E, 0xC24A72, 0x46A0A0}, 0, 0, 1.3f, .4f, .1f}},
        {"Ice Coaled", rPurple, "Revolution Collection", {Shards, {0x7E98A8, 0x2A343C, 0xC8DCE6, 0x14181C}, 0x2A343C, 0, 1.6f, .35f, .2f}},
        {"Lightning Strike", rRed, "Arms Deal Collection", {Lattice, {0x4A2E86, 0xC6B2F0, 0x2A1C50, 0}, 0x2E2150, 0, 2.2f, .25f, .5f}},
        {"Man-o'-war", rMagenta, "Chroma Collection", {Plain, {0x35302A, 0x1E1B18, 0, 0}, 0x35302A, 0, 1, .35f, .7f}},
        {"Medusa", rRed, "Gods and Monsters Collection", {Lore, {0x4A7A7E, 0x1E3A40, 0xB8C8A8, 0x7A6A48}, 0, 0, 1.2f, .5f, .1f}},
        {"Neo-Noir", rRed, "Danger Zone Collection", {Comic, {0xC9BFD6, 0x1D1B2A, 0x7A4AC0, 0x4F9FD0}, 0, 0, 2, .4f, .05f}},
        {"Oni Taiji", rRed, "Operation Hydra Collection", {Scroll, {0xD8D0C0, 0x8C2A2A, 0, 0}, 0x2A2628, 0, 2, .4f, .05f}},
        {"PAW", rBlue, "Horizon Collection", {Dots, {0xC07A3C, 0xF0DCC0, 0x6A3E22, 0}, 0x3A2A20, 0, 1.4f, .5f, 0}},
        {"Phobos", rPurple, "Gamma Collection", {Race, {0x5E6A72, 0x3A4248, 0xA6B2B8, 0x23282C}, 0, 0, 1.8f, .35f, .3f}},
        {"Printstream", rRed, "Recoil Collection", {Lines, {0xEDEDF0, 0x16161A, 0xCFCFE0, 0x16161A}, 0, 0, 1.8f, .2f, .3f}},
        {"Redline", rMagenta, "Winter Offensive Collection", {Race, {0x1C1C1F, 0x1C1C1F, 0xC2282C, 0x101012}, 0, 0, 1.8f, .3f, .2f}},
        {"Safari Mesh", rGrey, "Lake Collection", {Mesh, {0x75705A, 0x55513F, 0x3F3C30, 0}, 0, 0, 1.4f, .7f, 0}},
        {"Wildfire", rRed, "Community Collection", {Flame, {0xF0A02C, 0xC8381E, 0x2A1A1A, 0x1A1416}, 0, 0, 1, .35f, .2f}},
        {"Worm God", rBlue, "Chroma 2 Collection", {Grooves, {0x4A4A50, 0x2A2A2E, 0x7C7C84, 0}, 0x35353A, 0, 1.6f, .4f, .4f}},
    };
}
std::vector<Skin> Ump() {
    return {
        {"Arctic Wolf", rPurple, "Clutch Collection", {Pelt, {0x96979A, 0x74767A, 0x3A3E46, 0xB01C28}, 0, 0x6E7074, 1, .42f, .15f}},
        {"Blaze", rBlue, "Dust Collection", {Flame, {0xE88A1E, 0xA83218, 0x1C1A1C, 0x1C1A1C}, 0x1C1A1C, 0, 1, .32f, .3f}},
        {"Bone Pile", rBlue, "Bravo Collection", {Skulls, {0x3A3630, 0xB8AE98, 0x201E1B, 0}, 0x2A2724, 0, 1.2f, .55f, 0}},
        {"Briefing", rBlue, "Glove Collection", {Plain, {0xC8A03A, 0x8A6A1E, 0, 0}, 0x2A2A2C, 0, 1, .45f, .1f}},
        {"Caramel", rGrey, "Dust Collection", {Mesh, {0xB08A56, 0x7A5C36, 0x5A4226, 0}, 0, 0, 1.2f, .6f, 0}},
        {"Carbon Fiber", rLight, "Vertigo Collection", {Lattice, {0x232528, 0x34373B, 0x17181A, 0}, 0x1E1F22, 0, .6f, .3f, .2f}},
        {"Continuum", rBlue, "Revolution Collection", {Rings, {0x2E4A6A, 0x8AB0C8, 0x1C2A3C, 0}, 0x1E2A38, 0, 1.4f, .35f, .2f}},
        {"Corporal", rBlue, "Bravo Collection", {Camo, {0x5C5A40, 0x3A3A2A, 0x7E7A56, 0x2A2A20}, 0x3A3A2A, 0, 1.4f, .6f, 0}},
        {"Crime Scene", rRed, "Community Collection", {Notes, {0xC8B27A, 0x2A2622, 0xB0302A, 0xE8DCB8}, 0, 0, 1.4f, .5f, 0}},
        {"Crimson Foil", rPurple, "Radiant Collection", {Plain, {0x6A1014, 0x3A070A, 0, 0}, 0x6A1014, 0, 1, .22f, .6f}},
        {"Day Lily", rBlue, "Prisma Collection", {Flowers, {0x6E7072, 0xB8B0A0, 0x7A2E26, 0x45484A}, 0x55575A, 0, 1.3f, .5f, .05f}},
        {"Delusion", rBlue, "Riptide Collection", {Marble, {0xA8A04A, 0x5E5A2C, 0xB09CC8, 0x3A3428}, 0x5E5A2C, 0, 1.6f, .45f, .05f}},
        {"Exposure", rPurple, "Glove Collection", {Lattice, {0x14181C, 0x4AC8D8, 0x0C0F12, 0}, 0x14181C, 0, 1.2f, .3f, .1f}},
        {"Facility Dark", rGrey, "Nuke Collection", {Plain, {0x35373B, 0x232528, 0, 0}, 0x2C2D30, 0, 1, .55f, .05f}},
        {"Fade", rMagenta, "Vertigo Collection", {Fade, {0xD8A03A, 0xC2446E, 0x6A3AA0, 0x3A5CB0}, 0x232326, 0, 1, .26f, .75f}},
        {"Fallout Warning", rLight, "Nuke Collection", {Race, {0x4A4A4C, 0x4A4A4C, 0x9C2E28, 0x2A2A2C}, 0x2A2A2C, 0, 1.6f, .5f, .05f}},
        {"Fragment", rBlue, "Fever Collection", {Shards, {0x7A7C7E, 0x4A4C4E, 0x9A4A44, 0x2A2C2E}, 0x3A3C3E, 0, 1.6f, .4f, .1f}},
        {"Full Stop", rBlue, "Mirage 2021 Collection", {Race, {0xC84A22, 0xC84A22, 0x1E1C1C, 0x8A2E16}, 0x1E1C1C, 0, 1.8f, .4f, .05f}},
        {"Gold Bismuth", rPurple, "Norse Collection", {Shards, {0x6A4E22, 0x3A2A12, 0xB08A3A, 0x1E160C}, 0x9A9CA0, 0, 1.1f, .25f, .9f}},
        {"Grand Prix", rPurple, "Chroma 3 Collection", {Race, {0x9A7AC0, 0x9A7AC0, 0xEDEAF2, 0x3A2A56}, 0x3A2A56, 0, 1.8f, .3f, .1f}},
        {"Green Swirl", rGrey, "Safehouse Collection", {Camo, {0x5E6A3C, 0x3E4A2A, 0x8A8F62, 0x2E3A20}, 0x4A5A30, 0, 1.6f, .6f, 0}},
        {"Gunsmoke", rLight, "Dust 2 Collection", {Rust, {0x4A5054, 0x2E3236, 0x7A7E80, 0}, 0x2E3236, 0, 1.4f, .5f, .5f}},
        {"Indigo", rLight, "Mirage Collection", {Plain, {0x3A4676, 0x262E50, 0, 0}, 0x2A2C34, 0, 1, .45f, .1f}},
        {"Mudder", rGrey, "Bank Collection", {Camo, {0x6A5E48, 0x4A4030, 0x857658, 0x38301F}, 0, 0, 1.6f, .7f, 0}},
        {"Moonrise", rPurple, "Prisma 2 Collection", {Marble, {0x5B4A9A, 0x2B2C66, 0xD88AB0, 0x1B1C3E}, 0, 0, 2, .35f, .2f}},
        {"Primal Saber", rRed, "Chroma 3 Collection", {Tiger, {0x7A2E20, 0x1C1716, 0xC8703A, 0}, 0x1C1716, 0, 1.4f, .4f, .1f}},
        {"Riot", rBlue, "Spectrum Collection", {Comic, {0x2E3038, 0x15161A, 0xD04A3A, 0xE0E0E4}, 0, 0, 1.6f, .45f, .05f}},
        {"Wild Child", rRed, "Dreams & Nightmares Collection", {Beast, {0xE0743A, 0x2A1E2E, 0x4AC0B0, 0xF0D060}, 0, 0, 1.4f, .4f, .05f}},
    };
}
std::vector<Skin> Galil() {
    return {
        {"Acid Dart", rLight, "Boreal Collection", {Camo, {0x6E6410, 0xA79A14, 0x3C4427, 0x23231C}, 0, 0x5C5420, .62f, .5f, .05f}},
        {"Akoben", rPurple, "Fracture Collection", {Lattice, {0x7A3A26, 0xE0B05A, 0x3A1C14, 0}, 0x3A1C14, 0, 1.8f, .45f, .05f}},
        {"Amber Fade", rBlue, "Dust 2 Collection", {Fade, {0x8A6A2A, 0xB0803A, 0x4A3A1E, 0x2A2418}, 0x2A2418, 0, 1, .35f, .7f}},
        {"Aqua Terrace", rBlue, "Ancient Collection", {Rings, {0x2E7A8A, 0x1C4A58, 0x7AC0C4, 0}, 0x1C3A44, 0, 1.8f, .4f, .1f}},
        {"Black Sand", rBlue, "Clutch Collection", {Digital, {0x2A2A2C, 0x3E3C3A, 0x1A1A1C, 0x55514A}, 0x232325, 0, 1.6f, .6f, 0}},
        {"Blue Titanium", rBlue, "Arms Deal 3 Collection", {Plain, {0x2E5AA8, 0x1C3A72, 0, 0}, 0x232528, 0, 1, .28f, .85f}},
        {"CAUTION!", rPurple, "Prisma 2 Collection", {Lines, {0xE0B02A, 0x1C1B19, 0xE0B02A, 0x1C1B19}, 0x1C1B19, 0, 2, .45f, .05f}},
        {"Cerberus", rMagenta, "Cache Collection", {Beast, {0x4A4A30, 0x1C1C16, 0xC0B03A, 0x7A2A1E}, 0x23231C, 0, 1.4f, .45f, .1f}},
        {"Chatterbox", rRed, "Phoenix Collection", {Skulls, {0x5A3A2E, 0xE0C8A0, 0x2A1C18, 0}, 0x2A1C18, 0, 1.8f, .45f, .05f}},
        {"Chromatic Aberration", rMagenta, "Danger Zone Collection", {Comic, {0xD94A6A, 0x1C1C24, 0x3AC0C8, 0xEDE6EA}, 0, 0, 1.8f, .4f, .1f}},
        {"Cold Fusion", rBlue, "Horizon Collection", {Race, {0x2E4A6A, 0x6AB0D0, 0xE0862E, 0x1C2430}, 0x1C2430, 0, 1.8f, .4f, .1f}},
        {"Connexion", rPurple, "Broken Fang Collection", {Lattice, {0x2A2E38, 0xD06A3A, 0x6A7484, 0}, 0x1E2028, 0, 1.6f, .4f, .2f}},
        {"Control", rPurple, "Snakebite Collection", {Race, {0x4A4E54, 0xD8D8D4, 0xD0402E, 0x23252A}, 0x23252A, 0, 1.8f, .4f, .1f}},
        {"Crimson Tsunami", rPurple, "Spectrum 2 Collection", {Rings, {0x8A2026, 0x3A0E12, 0xE0C8B0, 0}, 0x2A1214, 0, 1.6f, .4f, .1f}},
        {"Destroyer", rBlue, "Recoil Collection", {Race, {0x5A5E50, 0xC8C0A0, 0xB03A2A, 0x2A2C26}, 0x2A2C26, 0, 1.8f, .5f, .05f}},
        {"Dusk Ruins", rBlue, "Mirage 2021 Collection", {Camo, {0x7A5230, 0x3E2C1C, 0xC05A34, 0x55402A}, 0xC8402E, 0, 1.5f, .55f, 0}},
        {"Eco", rMagenta, "Gamma 2 Collection", {Plain, {0xDCD8CA, 0xB4B0A2, 0, 0}, 0x3FB02A, 0x3A9A26, 1, .4f, 0}},
        {"Firefight", rPurple, "Gamma Collection", {Race, {0x232326, 0xB03A2A, 0xB03A2A, 0x1A1A1D}, 0xB43C2C, 0, 1.6f, .4f, .1f}},
        {"Galigator", rPurple, "Dead Hand Collection", {Patches, {0x4A7C46, 0x98A61C, 0x5E5143, 0x335C40}, 0, 0x5F5E4C, .7f, .45f, .05f}},
        {"Green Apple", rLight, "Sport & Field Collection", {Plain, {0x3FB427, 0x2A8018, 0, 0}, 0x3A3A3E, 0, 1, .4f, .05f}},
        {"Grey Smoke", rGrey, "Radiant Collection", {Plain, {0x3E4046, 0x2C2D32, 0, 0}, 0x313238, 0, 1, .55f, .1f}},
        {"Hunting Blind", rGrey, "Lake Collection", {Tiger, {0x6A4E2E, 0x33261A, 0x8E7148, 0}, 0x5A4228, 0, 1.6f, .65f, 0}},
        {"Kami", rBlue, "Vanguard Collection", {Comic, {0xE6E3DA, 0x232326, 0xB8B4A8, 0xF4F2EA}, 0, 0, 2.4f, .4f, 0}},
        {"Metallic Squeezer", rBlue, "Limited Edition Collection", {Plain, {0x3C4047, 0x26282D, 0, 0}, 0xB8862A, 0, 1, .3f, .7f}},
        {"NV", rLight, "Boreal Collection", {Dots, {0x2E3434, 0x4AE05A, 0x1C2020, 0}, 0x2A2E2E, 0, 1.6f, .5f, .1f}},
        {"O-Ranger", rLight, "Sport & Field Collection", {Plain, {0x5A3320, 0x3A2014, 0, 0}, 0x6A3222, 0, 1, .5f, .05f}},
        {"Orange DDPAT", rPurple, "Dust Collection", {Digital, {0x55524E, 0xD8742A, 0x35332F, 0x8A5A30}, 0, 0, 1.6f, .6f, 0}},
        {"Phoenix Blacklight", rRed, "Community Collection", {Comic, {0x5A3AA0, 0x17152A, 0x3AE0C0, 0xE04AB0}, 0, 0, 1.8f, .35f, .1f}},
        {"Rocket Pop", rBlue, "Glove Collection", {Race, {0xC83A3A, 0xEDEAE4, 0x3A6AC0, 0x2A2A32}, 0x2A2A32, 0, 1.8f, .4f, .05f}},
        {"Sage Spray", rGrey, "Lake Collection", {Mesh, {0x7A806A, 0x565C4A, 0x3E4236, 0}, 0, 0, 1.6f, .7f, 0}},
        {"Sandstorm", rPurple, "Operation Hydra Collection", {Shards, {0x8A6E48, 0x4A3A26, 0xC8A870, 0x2A2218}, 0x3A3024, 0, 1.8f, .45f, .1f}},
        {"Signal", rBlue, "Prisma Collection", {Race, {0x3A4048, 0xE0D03A, 0xE0D03A, 0x1E2126}, 0x1E2126, 0, 1.8f, .45f, .05f}},
        {"Stone Cold", rPurple, "Shadow Collection", {Scales, {0x3E5A78, 0x1C2C40, 0x8AB8D8, 0}, 0x1C2C40, 0, 1.6f, .3f, .4f}},
        {"Sugar Rush", rMagenta, "Spectrum Collection", {Marble, {0xE06A9A, 0x7A3A8A, 0xF2D0A0, 0x3AA0C0}, 0x3A2A4A, 0, 2, .35f, .05f}},
    };
}
std::vector<Skin> Deagle() {
    return {
        {"Blaze", rPurple, "Dust Collection", {Embers, {0xAC5604, 0xA81404, 0x2C0906, 0xB02C04}, 0, 0, 1, .3f, .45f}},
        {"Blue Ply", rBlue, "Prisma 2 Collection", {Grain, {0x6A7890, 0x2E3746, 0x151A23, 0x2456B4}, 0, 0x3A434F, 1, .36f, .15f}},
        {"Bronze Deco", rBlue, "Winter Offensive Collection", {Scroll, {0x4C4128, 0x8C6A26, 0, 0}, 0x5A4418, 0, 1.4f, .34f, .7f}},
        {"Calligraffiti", rBlue, "Revolution Collection", {Scroll, {0x37292A, 0x6E5448, 0, 0}, 0x222126, 0, .7f, .4f, .3f, true}},
        {"Cobalt Disruption", rMagenta, "Chroma 2 Collection", {Shards, {0x10243A, 0x0A1220, 0x2C80AC, 0x14466C}, 0, 0, .8f, .28f, .5f}},
        {"Code Red", rRed, "Horizon Collection", {Race, {0xB0282E, 0x2A2A2E, 0x96969A, 0x2A2A2E}, 0x2B2B2F, 0, 1, .32f, .3f}},
        {"Conspiracy", rMagenta, "Bravo Collection", {Plain, {0x3A3A3E, 0x26262A, 0xB08A2E, 0}, 0x3E3F3C, 0, 1, .4f, .3f}},
        {"Corinthian", rBlue, "Chroma 3 Collection", {Scroll, {0x3A2519, 0x6A4630, 0, 0}, 0, 0, 1, .34f, .5f}},
        {"Crimson Web", rPurple, "Arms Deal Collection", {Web, {0xB2161C, 0x2A0406, 0x7A0C10, 0}, 0, 0, 1, .3f, .3f}},
        {"Directive", rPurple, "Spectrum Collection", {Lines, {0x15161B, 0x4A5864, 0x15161B, 0x2A3038}, 0, 0, 1.3f, .3f, .5f}},
        {"Eastern Enigma", rMagenta, "Gallery Collection", {Tiger, {0xD6DADF, 0x18244A, 0x4A90D8, 0}, 0xDADDE2, 0, 1.2f, .3f, .3f}},
        {"Emerald Jörmungandr", rPurple, "Norse Collection", {Scales, {0x1E5A2A, 0x0A2110, 0x46A048, 0x2E7A34}, 0, 0, .8f, .3f, .5f}},
        {"Fennec Fox", rMagenta, "Mirage 2021 Collection", {Tiger, {0x8A3E1A, 0x2A2420, 0xC8561E, 0}, 0xA2451A, 0, 1, .4f, .2f}},
        {"Firebreathing", rPurple, "Dreams & Nightmares Collection", {Marble, {0xC6BCD6, 0x7E6E92, 0xE8A0C2, 0xA6CCEA}, 0, 0, .9f, .35f, .1f}},
        {"Golden Koi", rRed, "Phoenix Collection", {Scales, {0xBBB4A0, 0x8A836E, 0xE9E3D2, 0}, 0, 0xB0A890, .7f, .24f, .85f}},
        {"Hand Cannon", rPurple, "Cobblestone Collection", {Fade, {0x74803A, 0x1E5A4C, 0x16323A, 0x101A20}, 0x18262A, 0, 1, .28f, .8f}},
        {"Heat Treated", rMagenta, "Radiant Collection", {Hardened, {0x4E4E5A, 0x6C6890, 0x8E98B4, 0x3A3A44}, 0x8E8E90, 0, 1.2f, .22f, .95f}},
        {"Heirloom", rPurple, "Arms Deal 3 Collection", {Scroll, {0x574D60, 0x7C7086, 0, 0}, 0, 0, .8f, .4f, .4f}},
        {"Hypnotic", rMagenta, "Arms Deal Collection", {Rings, {0xBDBCB6, 0x141414, 0xBDBCB6, 0}, 0, 0, 1, .3f, .4f}},
        {"Kumicho Dragon", rMagenta, "Wildfire Collection", {Lore, {0x24343A, 0x9CB0AC, 0x3C5258, 0x9CB0AC}, 0x17191C, 0, .6f, .34f, .3f}},
        {"Light Rail", rPurple, "Prisma Collection", {Grooves, {0x1A1A1E, 0x050506, 0x8A6A20, 0}, 0x17171A, 0xA88228, 1, .24f, .7f}},
        {"Mecha Industries", rMagenta, "Gamma Collection", {Race, {0xD8D8D4, 0x2A2A2E, 0xB03A2E, 0x2A2A2E}, 0x232327, 0, 1, .4f, .2f}},
        {"Meteorite", rBlue, "Spectrum 2 Collection", {Rust, {0x3E3A40, 0x232026, 0x8A5A6A, 0}, 0x232026, 0, 1, .4f, .5f}},
        {"Midnight Storm", rLight, "Rising Sun Collection", {Rings, {0x23284A, 0x5A6A9A, 0x141830, 0}, 0x17171E, 0, .8f, .4f, .2f}},
        {"Naga", rBlue, "Phoenix Collection", {Scales, {0x5A4A2A, 0x2A2214, 0x8A7644, 0}, 0x2A2214, 0, .8f, .4f, .5f}},
        {"Night Heist", rPurple, "Riptide Collection", {Marble, {0x3A5A8A, 0x1A2238, 0xB06AC0, 0x101420}, 0x15181F, 0, 1, .3f, .3f}},
        {"Ocean Drive", rRed, "Riptide Collection", {Comic, {0xE86AA0, 0x23204A, 0x3AC8D8, 0xF6D8A0}, 0, 0, 1, .35f, .1f}},
        {"Oxide Blaze", rBlue, "Fracture Collection", {Rust, {0x7A3A1E, 0x3A2A22, 0xB8642A, 0}, 0x2A2220, 0, 1, .5f, .5f}},
        {"Printstream", rRed, "Fracture Collection", {Lines, {0xEDEDF0, 0x16161A, 0xCFCFE0, 0x16161A}, 0, 0, 1, .2f, .3f}},
        {"Trigger Discipline", rPurple, "Snakebite Collection", {Race, {0x2E3A32, 0xD8C83A, 0xD8C83A, 0x17191A}, 0x17191A, 0, 1, .4f, .1f}},
        {"Urban DDPAT", rLight, "Overpass Collection", {Digital, {0x77797A, 0x4A4C4E, 0x9C9E9E, 0x2E3032}, 0, 0, .9f, .6f, 0}},
    };
}
// The finishes of the knives. A Classic and a Kukri come in fewer of them (with one of their own), a Navaja without the newest
std::vector<Skin> Knife(int count) {
    const std::string box = "Operation Riptide Case";
    constexpr unsigned handle = 0x24252A;
    struct Line { int least; Skin skin; };              // least: 13 in every knife, 25 not in the smallest set, 35 only in the whole one, 0 only in the smallest
    const std::vector<Line> all{
        {35, {"Autotronic", rRed, box, {Spine, {0xA9ADB0, 0xE8141C, 0x9C0E14, 0}, 0x17171A, 0x1C1C20, 1, .34f, .5f}}},
        {35, {"Black Laminate", rRed, box, {Damascus, {0x7A7C80, 0x66686C, 0x8A8C90, 0}, 0x2A2A2E, 0x5E6064, .7f, .36f, .6f, false}}},
        {13, {"Blue Steel", rRed, box, {Hardened, {0x2A3446, 0x1C2434, 0x4A5872, 0x141A26}, 0x262E3E, 0, 1, .28f, .9f}}},
        {13, {"Boreal Forest", rRed, box, {Camo, {0x4A4E34, 0x2E3222, 0x6A5E40, 0x1E2218}, 0, 0, .8f, .6f, .1f}}},
        {35, {"Bright Water", rRed, box, {Camo, {0x3A5A80, 0x22384E, 0x7090A8, 0x16242F}, 0, 0, .8f, .4f, .3f}}},
        {13, {"Case Hardened", rRed, box, {Hardened, {0xB08A3A, 0x3A5AA0, 0x7A5AA0, 0x5A4A2A}, 0x6A5A3E, 0, 1, .22f, .95f}}},
        {13, {"Crimson Web", rRed, box, {Web, {0x8E2A22, 0x1E0A08, 0x5A1410, 0}, handle, 0, .8f, .3f, .4f}}},
        {25, {"Damascus Steel", rRed, box, {Damascus, {0xA6A8AA, 0x6A6C70, 0xC8CACC, 0}, handle, 0, .8f, .26f, .95f}}},
        {25, {"Doppler Black Pearl", rRed, box, {Marble, {0x2E2246, 0x15121E, 0x54407A, 0x0C0A12}, handle, 0, .8f, .1f, .8f}}},
        {25, {"Doppler Phase 1", rRed, box, {Marble, {0x7A2A5A, 0x1C1A2A, 0xC04A7A, 0x120F1A}, handle, 0, .8f, .1f, .8f}}},
        {25, {"Doppler Phase 2", rRed, box, {Marble, {0xB0308A, 0x3A1A5A, 0xE07AC0, 0x1A0E26}, handle, 0, .8f, .1f, .8f}}},
        {25, {"Doppler Phase 3", rRed, box, {Marble, {0x2A6A7A, 0x182A3A, 0x3AA08A, 0x0C121A}, handle, 0, .8f, .1f, .8f}}},
        {25, {"Doppler Phase 4", rRed, box, {Marble, {0x2A4ACC, 0x141C5A, 0x5A8AF0, 0x0A0E26}, handle, 0, .8f, .1f, .8f}}},
        {25, {"Doppler Ruby", rRed, box, {Marble, {0xB0122A, 0x4A0814, 0xE84A5A, 0x1E0408}, handle, 0, .8f, .1f, .8f}}},
        {25, {"Doppler Sapphire", rRed, box, {Marble, {0x1A3AD0, 0x0A1450, 0x4A8AFF, 0x060A24}, handle, 0, .8f, .1f, .8f}}},
        {13, {"Fade", rRed, box, {Fade, {0xE0B23A, 0xD8568A, 0x8A3AB0, 0x4A5AD0}, handle, 0, 1, .16f, .9f}}},
        {13, {"Forest DDPAT", rRed, box, {Digital, {0x5A5A40, 0x3A3E2C, 0x7A7252, 0x26281E}, 0, 0, .8f, .6f, .1f}}},
        {35, {"Freehand", rRed, box, {Scroll, {0x4A3A80, 0xB8A8E0, 0, 0}, handle, 0, .8f, .3f, .5f}}},
        {35, {"Gamma Doppler Emerald", rRed, box, {Marble, {0x12A24A, 0x0A4F28, 0x3CE07C, 0x063018}, handle, 0, .8f, .1f, .8f}}},
        {35, {"Gamma Doppler Phase 1", rRed, box, {Marble, {0x2A8A7A, 0x1E2A3A, 0x5AD0B0, 0x0C1418}, handle, 0, .8f, .1f, .8f}}},
        {35, {"Gamma Doppler Phase 2", rRed, box, {Marble, {0x16A080, 0x0F5C5C, 0x7AE07A, 0x0C2C38}, handle, 0, .8f, .1f, .8f}}},
        {35, {"Gamma Doppler Phase 3", rRed, box, {Marble, {0x18909A, 0x0E4A66, 0x2CC0B0, 0x0A2030}, handle, 0, .8f, .1f, .8f}}},
        {35, {"Gamma Doppler Phase 4", rRed, box, {Marble, {0x1C6A9C, 0x123060, 0x3AB0C0, 0x0B1A2E}, handle, 0, .8f, .1f, .8f}}},
        {35, {"Lore", rRed, box, {Lore, {0xC49A3C, 0x8A5A1E, 0xEAD28A, 0x5A4A22}, 0x3A2E1C, 0, .5f, .3f, .4f}}},
        {25, {"Marble Fade", rRed, box, {Marble, {0xD0342A, 0xE0B03A, 0x2A4AD0, 0x5A1A6A}, handle, 0, 1.1f, .1f, .8f}}},
        {25, {"Night", rRed, box, {Camo, {0x2A2C32, 0x1C1D22, 0x3A3C44, 0x121316}, 0, 0, .8f, .55f, .2f}}},
        {0, {"Night Stripe", rRed, box, {Tiger, {0x2E3038, 0x14151A, 0x23252C, 0}, 0, 0, .8f, .5f, .2f}}},
        {25, {"Rust Coat", rRed, box, {Rust, {0x6A4A34, 0x8E8C88, 0x9A5A2E, 0}, 0x3A302A, 0, .8f, .6f, .6f}}},
        {13, {"Safari Mesh", rRed, box, {Mesh, {0x8A8468, 0x625E48, 0x4A4636, 0}, 0, 0, .8f, .7f, 0}}},
        {13, {"Scorched", rRed, box, {Mesh, {0x4A4842, 0x2E2C28, 0x5E5A52, 0}, 0, 0, .8f, .7f, .1f}}},
        {13, {"Slaughter", rRed, box, {Slaughter, {0xB01E22, 0x5A0A0E, 0xD84A46, 0}, handle, 0, .8f, .16f, .8f}}},
        {13, {"Stained", rRed, box, {Hardened, {0x7A7C80, 0x55575C, 0xA6A8AC, 0x3C3E42}, 0x3A3B3F, 0, 1.2f, .3f, .95f}}},
        {25, {"Tiger Tooth", rRed, box, {Tiger, {0xE0A01E, 0x5A3206, 0xF6C94A, 0}, handle, 0, .8f, .14f, .8f}}},
        {25, {"Ultraviolet", rRed, box, {Plain, {0x3A2A6A, 0x241A44, 0, 0}, 0x1C1A24, 0, 1, .35f, .4f}}},
        {13, {"Urban Masked", rRed, box, {Mesh, {0x9A9C9C, 0x5A5C5E, 0x3A3C3E, 0}, 0, 0, .9f, .6f, .1f}}},
        {13, {"Vanilla", rRed, box, {.bare = true}}},
    };
    std::vector<Skin> out;
    for (const auto& l : all) if (l.least ? l.least <= count : count == 13) out.push_back(l.skin);
    return out;
}
// Skins for the weapons whose page the recording never opens
std::vector<Skin> Some(std::initializer_list<Skin> own, float scale) {
    std::vector<Skin> out(own);
    for (auto& s : out) s.finish.scale *= scale;
    return out;
}
const Finish tigris{Claws, {0xE25A16, 0x1B1412, 0x5A0E0A, 0xF2B02A}, 0x1F2320, 0x24221F, 1, .4f, .1f};
const Finish handBrake{Race, {0x9AA4B4, 0x3E4E78, 0xC8D0DC, 0x23262E}, 0x2C3040, 0x8E96A4, 1.6f, .3f, .5f};
const Finish gold27{Dots, {0x1E1D1C, 0x9A8662, 0x1E1D1C, 0x700000}, 0x716655, 0x2C2A28, .8f, .4f, .3f};
} // namespace

int Collection::Find(std::string_view name) const {
    for (size_t i = 0; i < weapons.size(); i++) if (weapons[i].name == name) return int(i);
    return -1;
}
int Collection::FindSkin(int weapon, std::string_view skin) const {
    if (weapon < 0) return -1;
    const auto& s = weapons[size_t(weapon)].skins;
    for (size_t i = 0; i < s.size(); i++) if (s[i].name == skin) return int(i);
    return -1;
}

Collection::Collection() {
    const auto add = [&](std::string name, const char* model, Kind kind, std::vector<Skin> skins) {
        weapons.push_back({std::move(name), model, kind, 0, std::move(skins)});
        return int(weapons.size()) - 1;
    };
    for (const auto& [name, model, count] : std::initializer_list<std::tuple<const char*, const char*, int>>{
             {"Bayonet", "bayonet", 35}, {"Bowie Knife", "bowie", 35}, {"Butterfly Knife", "butterfly", 35}, {"Classic Knife", "classic", 13},
             {"Falchion Knife", "falchion", 35}, {"Flip Knife", "flip", 35}, {"Gut Knife", "gut", 35}, {"Huntsman Knife", "huntsman", 35},
             {"Karambit", "karambit", 35}, {"Kukri Knife", "kukri", 13}, {"M9 Bayonet", "m9", 35}, {"Navaja Knife", "navaja", 25}})
        knives.push_back(add(name, model, Kind::Knife, Knife(count)));
    const auto pair = [&](const char* name, std::vector<Skin> skins) { gloves.push_back(add(name, "gloves", Kind::Gloves, std::move(skins))); };
    pair("Driver Gloves", {{"Black Tie", rRed, "Broken Fang Collection", {Plain, {0x312722, 0x28282B, 0x87837D, 0x1C1C1E}}},
                            {"Crimson Weave", rRed, "Glove Collection", {Lattice, {0x8E1E24, 0x3A0C10, 0x1E1C1D, 0x5A1216}}},
                            {"Diamondback", rRed, "Glove Collection", {Scales, {0x6A5A3C, 0x3A3222, 0x2A2620, 0x8A764C}}},
                            {"Imperial Plaid", rRed, "Clutch Collection", {Lattice, {0x4A2A5A, 0x8A6AA0, 0x1E1A24, 0x2A1C34}}},
                            {"King Snake", rRed, "Clutch Collection", {Scales, {0xD8D4C8, 0x5A5A5C, 0xE8E6E0, 0x23232A}}},
                            {"Lunar Weave", rRed, "Glove Collection", {Lattice, {0x3A3E5A, 0x7A80A4, 0x1C1D2A, 0x23263A}}},
                            {"Racing Green", rRed, "Clutch Collection", {Plain, {0x1E4A34, 0x12291E, 0x2A2622, 0x0E1C16}}},
                            {"Snow Leopard", rRed, "Broken Fang Collection", {Dots, {0xB8B8B6, 0x3A3A3E, 0xE4E2DC, 0x55565A}}}});
    pair("Sport Gloves", {{"Amphibious", rRed, "Clutch Collection", {Race, {0x2E8AA0, 0xE8E8E4, 0x1C1E22, 0x1A4A5A}}},
                           {"Omega", rRed, "Clutch Collection", {Race, {0xC8A83A, 0x23242A, 0x1C1C20, 0x5A6A9A}}},
                           {"Pandora's Box", rRed, "Glove Collection", {Marble, {0x6A2A8A, 0x23153A, 0x1A1420, 0xB04AC0}}},
                           {"Vice", rRed, "Clutch Collection", {Race, {0xE04A9A, 0x3AC0D8, 0x1C1C24, 0x7A2A6A}}}});
    pair("Specialist Gloves", {{"Crimson Kimono", rRed, "Glove Collection", {Flowers, {0x9A1E24, 0x2A0C10, 0x1E1A1C, 0xD84A4A}}},
                                {"Emerald Web", rRed, "Glove Collection", {Web, {0x1E7A3E, 0x0A2414, 0x1A1E1C, 0x2EA050}}},
                                {"Fade", rRed, "Clutch Collection", {Fade, {0xE0A03A, 0xD04A8A, 0x23222A, 0x5A3AA0}}},
                                {"Marble Fade", rRed, "Broken Fang Collection", {Marble, {0xD0342A, 0x2A4AD0, 0x232228, 0xE0B03A}}}});

    const int glock = add("Glock-18", "glock", Kind::Pistol, Glock());
    const int p250 = add("P250", "p250", Kind::Pistol, Some({
        {"Asiimov", rMagenta, "Fracture Collection", {Race, {0xE9E9E6, 0xE0752A, 0x1E1E20, 0xE9E9E6}, 0, 0, 1, .4f, .05f}},
        {"Bengal Tiger", rPurple, "Fever Collection", {Tiger, {0xC87A2A, 0x2A1A10, 0xE8B05A, 0}, 0x2A1A10, 0, 1, .4f, .1f}},
        {"Cartel", rPurple, "Phoenix Collection", {Scroll, {0x2A2A2E, 0x9A9A96, 0, 0}, 0x1E1E21, 0, 1, .4f, .4f}},
        {"Digital Architect", rBlue, "Riptide Collection", {Digital, {0x3A6A7A, 0x1E2E38, 0x7AC0B8, 0xE06A4A}, 0, 0, 1, .4f, .1f}},
        {"Franklin", rPurple, "Overpass Collection", {Notes, {0xCFCDBE, 0x3E4740, 0x8B9184, 0xE8E6DA}, 0, 0, 1, .5f, 0}},
        {"Hive", rBlue, "Arms Deal 2 Collection", {Lattice, {0xC88A2A, 0x5A3A12, 0xE8B04A, 0}, 0x23211E, 0, 1, .4f, .2f}},
        {"Mehndi", rRed, "Arms Deal 3 Collection", {Scroll, {0xC8A878, 0x6A2E1E, 0, 0}, 0x3A2A20, 0, 1, .4f, .1f}},
        {"Muertos", rMagenta, "Chroma Collection", {Skulls, {0x2A2E3A, 0xE0D8C8, 0xB03A3A, 0}, 0x1E2028, 0, 1, .4f, .1f}},
        {"Sand Dune", rGrey, "Lake Collection", {Plain, {0xA8966A, 0x7E7050, 0, 0}, 0, 0, 1, .7f, 0}},
        {"See Ya Later", rRed, "Spectrum 2 Collection", {Beast, {0x6A9A2A, 0x23301A, 0xE04A8A, 0x3AC0C0}, 0, 0, 1, .35f, .1f}},
        {"Supernova", rPurple, "Breakout Collection", {Marble, {0x3A2A6A, 0x15122A, 0xB05AC0, 0x0E0C18}, 0x17151E, 0, 1, .3f, .3f}},
        {"Visions", rRed, "Recoil Collection", {Comic, {0xE0563A, 0x201A24, 0x4AB0B8, 0xF0DCC0}, 0, 0, 1, .4f, .05f}}}, 1));
    const int tec = add("Tec-9", "tec9", Kind::Pistol, Some({
        {"Avalanche", rMagenta, "Wildfire Collection", {Shards, {0xB8C8D4, 0x3A4A58, 0xE8F0F4, 0x23303A}, 0x23303A, 0, 1, .35f, .2f}},
        {"Bamboozle", rPurple, "Prisma Collection", {Flowers, {0x6A9A4A, 0xC8D88A, 0x2A3A20, 0x8A6A3A}, 0x2A3A20, 0, 1, .5f, 0}},
        {"Brass", rBlue, "Mirage Collection", {Plain, {0x8A7230, 0x5A4818, 0, 0}, 0x23221F, 0, 1, .3f, .9f}},
        {"Decimator", rMagenta, "Spectrum 2 Collection", {Lines, {0x1C1A26, 0xE04A8A, 0x3AC8D8, 0x17151E}, 0, 0, 1, .35f, .1f}},
        {"Fuel Injector", rRed, "Wildfire Collection", {Race, {0xE0AA2A, 0x1C1C1E, 0xB03A2A, 0x1C1C1E}, 0, 0, 1, .4f, .1f}},
        {"Isaac", rBlue, "Breakout Collection", {Lattice, {0x3A4650, 0x8AA8B8, 0x23292E, 0}, 0x23292E, 0, 1, .4f, .3f}},
        {"Nuclear Threat", rPurple, "Nuke Collection", {Skulls, {0x3E4A2A, 0xB8C84A, 0x23281A, 0}, 0x23281A, 0, 1, .5f, .1f}},
        {"Red Quartz", rPurple, "Inferno Collection", {Marble, {0x9A2A2A, 0x4A1216, 0xD87A6A, 0x23090C}, 0x23191A, 0, 1, .3f, .2f}},
        {"Remote Control", rMagenta, "CS20 Collection", {Race, {0xC8402A, 0xE8E4DA, 0x2A2A2E, 0x4A7AB0}, 0x2A2A2E, 0, 1, .45f, 0}}}, 1));
    const int cz = add("CZ75-Auto", "cz75", Kind::Pistol, Some({
        {"Chalice", rPurple, "Cobblestone Collection", {Scroll, {0x6A5226, 0xC8A85A, 0, 0}, 0x2A231A, 0, 1, .3f, .8f}},
        {"Eco", rPurple, "Danger Zone Collection", {Plain, {0xDCD8CA, 0xB4B0A2, 0, 0}, 0x3FB02A, 0x3A9A26, 1, .4f, 0}},
        {"Emerald", rPurple, "Assault Collection", {Plain, {0x12663A, 0x0A3C22, 0, 0}, 0x1C1E1D, 0, 1, .2f, .7f}},
        {"Poison Dart", rBlue, "Bravo Collection", {Dots, {0x2A6A4A, 0xC8D84A, 0x15301F, 0}, 0x15201A, 0, 1, .4f, .1f}},
        {"Red Astor", rMagenta, "Chroma 2 Collection", {Scroll, {0xA82A2A, 0xE8C8A0, 0, 0}, 0x2A1A1A, 0, 1, .4f, .1f}},
        {"Syndicate", rBlue, "Clutch Collection", {Race, {0x4A5260, 0xD0A03A, 0x23272E, 0x6A7484}, 0x23272E, 0, 1, .4f, .2f}},
        {"Tigris", rPurple, "Breakout Collection", tigris},
        {"Victoria", rRed, "Arms Deal 2 Collection", {Scroll, {0x23222A, 0xB8B4C8, 0, 0}, 0x17171C, 0, 1, .3f, .5f}},
        {"Xiangliu", rMagenta, "Dreams & Nightmares Collection", {Scales, {0x2A7A6A, 0x12302A, 0xE0B04A, 0}, 0x17211F, 0, 1, .35f, .2f}},
        {"Yellow Jacket", rRed, "Falchion Collection", {Lines, {0xE0B02A, 0x1C1B19, 0xE0B02A, 0x1C1B19}, 0x1C1B19, 0, 1, .4f, .1f}}}, 1));
    const int deagle = add("Desert Eagle", "deagle", Kind::Pistol, Deagle());
    const int r8 = add("R8 Revolver", "r8", Kind::Pistol, Some({
        {"Amber Fade", rPurple, "Dust 2 Collection", {Fade, {0xD09A3A, 0x9A6A24, 0x4A3414, 0x23190C}, 0x2A2118, 0, 1, .24f, .9f}},
        {"Banana Cannon", rPurple, "Recoil Collection", {Plain, {0xE8C62A, 0xB08E14, 0, 0}, 0x5A3A20, 0, 1, .35f, .05f}},
        {"Bone Forged", rBlue, "Clutch Collection", {Skulls, {0x4A4640, 0xC8BEA8, 0x2A2824, 0}, 0x2A2824, 0, 1, .5f, .2f}},
        {"Crimson Web", rPurple, "Arms Deal Collection", {Web, {0xB2161C, 0x2A0406, 0x7A0C10, 0}, 0x1C1517, 0, 1, .3f, .3f}},
        {"Fade", rRed, "Revolver Case", {Fade, {0xE0B23A, 0xD8568A, 0x8A3AB0, 0x4A5AD0}, 0x23232A, 0, 1, .18f, .9f}},
        {"Llama Cannon", rMagenta, "Spectrum 2 Collection", {Flowers, {0xE8D8C0, 0xE05A6A, 0x4A9AA0, 0x6A3A2A}, 0x6A3A2A, 0, 1, .45f, 0}},
        {"Reboot", rPurple, "Gamma Collection", {Lattice, {0x23252A, 0xE0702A, 0x4A4E56, 0}, 0x1C1D21, 0, 1, .4f, .3f}}}, 1));
    const int duals = add("Dual Berettas", "duals", Kind::Pistol, Some({
        {"Balance", rBlue, "Snakebite Collection", {Marble, {0xD8D4CC, 0x2A2A2C, 0xF0EEE8, 0x4A4A4C}, 0x1E1E20, 0, 1, .3f, .1f}},
        {"Cobra Strike", rMagenta, "Clutch Collection", {Scales, {0x4A6A3A, 0x1E2A18, 0xC8B04A, 0}, 0x1E2A18, 0, 1, .4f, .2f}},
        {"Hemoglobin", rBlue, "Falchion Collection", {Plain, {0x8E1418, 0x55090C, 0, 0}, 0x1C1C1F, 0, 1, .2f, .7f}},
        {"Melondrama", rMagenta, "Dreams & Nightmares Collection", {Lines, {0x3A8A3A, 0xE04A5A, 0x3A8A3A, 0x15301A}, 0, 0, 1, .4f, 0}},
        {"Royal Consorts", rPurple, "Riptide Collection", {Scroll, {0x4A2A6A, 0xC8A85A, 0, 0}, 0x23182E, 0, 1, .35f, .4f}},
        {"Twin Turbo", rRed, "Operation Riptide Collection", {Race, {0xD03A2A, 0xF0EEE8, 0x2A2A2E, 0xE8B02A}, 0x1E1E21, 0, 1, .3f, .1f}}}, 1));
    const int zeus = add("Zeus x27", "zeus", Kind::Pistol, Some({
        {"Dragon Snore", rRed, "Kilowatt Collection", {Lore, {0xB99538, 0xC4511A, 0xEFD98C, 0x4F5626}, 0x23231E, 0, .7f, .4f, .1f}},
        {"Olympus", rPurple, "Kilowatt Collection", {Scroll, {0xE4E2DC, 0xC8A44A, 0, 0}, 0x2A2A2E, 0, 1, .35f, .2f}},
        {"Tosai", rPurple, "Graphic Collection", {Tiger, {0x2A3A5A, 0x10141E, 0x5A8AC0, 0}, 0x17191F, 0, 1, .4f, .1f}}}, 1));

    const int mac = add("MAC-10", "mac10", Kind::Gun, Some({
        {"Disco Tech", rRed, "Prisma 2 Collection", {Marble, {0xE04A9A, 0x3A2A8A, 0x3AC8E0, 0x1A1230}, 0, 0, 1, .2f, .4f}},
        {"Fade", rPurple, "Assault Collection", {Fade, {0xD8A03A, 0xC2446E, 0x6A3AA0, 0x3A5CB0}, 0x232326, 0, 1, .24f, .8f}},
        {"Heat", rPurple, "Phoenix Collection", {Flame, {0xE88A1E, 0xA83218, 0x23201F, 0x23201F}, 0x23201F, 0, 1, .4f, .2f}},
        {"Neon Rider", rRed, "Chroma 2 Collection", {Race, {0x3A2A6A, 0xE04A9A, 0x3AD0E0, 0x15122A}, 0x15122A, 0, 1, .35f, .1f}},
        {"Palm", rBlue, "Dust Collection", {Flowers, {0x4A6A4A, 0x9AB07A, 0x23301F, 0x2A3A2A}, 0x23301F, 0, 1, .55f, 0}},
        {"Stalker", rRed, "Fracture Collection", {Beast, {0x4A5A6A, 0x1C222A, 0xC8A84A, 0x8A3A3A}, 0, 0, 1, .4f, .1f}},
        {"Tatter", rBlue, "Winter Offensive Collection", {Camo, {0x6A4A3A, 0x3A2A23, 0x9A7A5A, 0x2A1E19}, 0x3A2A23, 0, 1, .6f, 0}}}, 1.3f));
    const int mp7 = add("MP7", "mp7", Kind::Gun, Some({
        {"Abyssal Apparition", rRed, "Dreams & Nightmares Collection", {Beast, {0x2A5A7A, 0x121E2C, 0x4AD0C0, 0x6A3A8A}, 0, 0, 1, .35f, .1f}},
        {"Bloodsport", rRed, "Spectrum Collection", {Race, {0xC8262A, 0xEDEAE6, 0x23232A, 0x8A8A90}, 0x23232A, 0, 1, .35f, .1f}},
        {"Fade", rPurple, "Riptide Collection", {Fade, {0xD8A03A, 0xC2446E, 0x6A3AA0, 0x3A5CB0}, 0x232326, 0, 1, .24f, .8f}},
        {"Nemesis", rRed, "Falchion Collection", {Race, {0x3A3E46, 0xE0E0DA, 0xE0702A, 0x1C1E22}, 0x1C1E22, 0, 1, .4f, .2f}},
        {"Ocean Foam", rPurple, "Bravo Collection", {Rings, {0x2A6A9A, 0xD8E8F0, 0x153A5A, 0}, 0x1C2A36, 0, 1, .4f, .1f}},
        {"Skulls", rBlue, "Arms Deal Collection", {Skulls, {0x2A2A2C, 0x8A8A86, 0x17171A, 0}, 0x1C1C1E, 0, 1, .5f, .1f}},
        {"Whiteout", rPurple, "Vertigo Collection", {Plain, {0xDCDCD8, 0xB4B4B0, 0, 0}, 0x2A2A2C, 0, 1, .5f, 0}}}, 1.2f));
    const int mp5 = add("MP5-SD", "mp5", Kind::Gun, Some({
        {"Agent", rPurple, "Broken Fang Collection", {Race, {0x3A4A5A, 0xD8C89A, 0x1E262E, 0x8A3A2A}, 0x1E262E, 0, 1, .4f, .1f}},
        {"Gauss", rBlue, "Danger Zone Collection", {Lines, {0x2A3038, 0x4AC0D8, 0x2A3038, 0x17191E}, 0x17191E, 0, 1, .35f, .3f}},
        {"Liquidation", rBlue, "Riptide Collection", {Marble, {0xC87A3A, 0x3A2A4A, 0xF0C88A, 0x23182E}, 0x23182E, 0, 1, .35f, .1f}},
        {"Phosphor", rMagenta, "Danger Zone Collection", {Lattice, {0x1E2A2A, 0x6AF0A0, 0x101616, 0}, 0x15191A, 0, 1, .35f, .1f}},
        {"Savannah Halftone", rGrey, "Control Collection", {Dots, {0xA8905A, 0x5A4A2A, 0x7A6A42, 0}, 0x5A4A2A, 0, 1, .6f, 0}}}, 1.4f));
    const int ump = add("UMP-45", "ump45", Kind::Gun, Ump());
    const int p90 = add("P90", "p90", Kind::Gun, Some({
        {"Asiimov", rRed, "Breakout Collection", {Race, {0xE9E9E6, 0xE0752A, 0x1E1E20, 0xE9E9E6}, 0, 0, 1, .4f, .05f}},
        {"Blind Spot", rPurple, "Phoenix Collection", {Digital, {0x3A6A9A, 0x1C2A3C, 0x8AC0D8, 0xC8A03A}, 0, 0, 1, .4f, .1f}},
        {"Cold Blooded", rPurple, "Arms Deal 2 Collection", {Scales, {0x3A7A6A, 0x15302A, 0x8AD0B0, 0}, 0x15302A, 0, 1, .3f, .4f}},
        {"Death by Kitty", rRed, "eSports 2013 Collection", {Comic, {0xE84A9A, 0x17151E, 0xF2C8E0, 0xEDEAE6}, 0, 0, 1, .4f, 0}},
        {"Emerald Dragon", rMagenta, "Bravo Collection", {Lore, {0x1E5A32, 0x7AC86A, 0x0E2A18, 0xC8B04A}, 0, 0, 1, .35f, .2f}},
        {"Trigon", rPurple, "Phoenix Collection", {Shards, {0x5A5A4A, 0x2A2A23, 0xD0C04A, 0x1A1A17}, 0x1A1A17, 0, 1, .4f, .1f}},
        {"Storm", rGrey, "Nuke Collection", {Plain, {0x4A5058, 0x33383E, 0, 0}, 0, 0, 1, .55f, .05f}}}, 1.5f));
    const int bizon = add("PP-Bizon", "bizon", Kind::Gun, Some({
        {"Antique", rPurple, "Winter Offensive Collection", {Scroll, {0x6A5230, 0xC8A868, 0, 0}, 0x3A2A1A, 0, 1, .35f, .6f}},
        {"Blue Streak", rPurple, "eSports 2013 Collection", {Tiger, {0x2A5AA8, 0x15233A, 0x7AB0E8, 0}, 0x15233A, 0, 1, .35f, .2f}},
        {"Embargo", rBlue, "Prisma 2 Collection", {Camo, {0x5A5A3E, 0x33342A, 0x8A8258, 0x23241E}, 0x23241E, 0, 1, .6f, 0}},
        {"Fuel Rod", rPurple, "Chroma 3 Collection", {Lines, {0x3A3E3A, 0xD0D03A, 0x3A3E3A, 0x1C1E1C}, 0x1C1E1C, 0, 1, .4f, .2f}},
        {"Judgement of Anubis", rRed, "Shadow Collection", {Lore, {0x3A5A7A, 0xC89A3A, 0x15233A, 0xE0D0A0}, 0, 0, 1, .4f, .1f}},
        {"Osiris", rPurple, "Phoenix Collection", {Lattice, {0x8A5A2A, 0xE0B04A, 0x3A2412, 0}, 0x23180E, 0, 1, .4f, .3f}}}, 1.4f));
    const int mp9 = add("MP9", "mp9", Kind::Gun, Some({
        {"Airlock", rMagenta, "Gamma Collection", {Race, {0xD8D8D8, 0x3A4A7A, 0xE0702A, 0x23252E}, 0x23252E, 0, 1, .4f, .1f}},
        {"Bulldozer", rPurple, "Assault Collection", {Plain, {0xD8A41E, 0xA0780E, 0, 0}, 0x232326, 0, 1, .4f, .05f}},
        {"Hot Rod", rPurple, "Mirage Collection", {Plain, {0xB0161C, 0x6A0A0E, 0, 0}, 0x232326, 0, 1, .14f, .6f}},
        {"Hypnotic", rPurple, "Arms Deal Collection", {Rings, {0xD8D8D4, 0x17171A, 0xD8D8D4, 0}, 0x17171A, 0, 1, .3f, .4f}},
        {"Rose Iron", rPurple, "Winter Offensive Collection", {Flowers, {0x3A3A3E, 0xB04A5A, 0x6A6A70, 0x23232A}, 0x23232A, 0, 1, .35f, .4f}},
        {"Starlight Protector", rRed, "Dreams & Nightmares Collection", {Beast, {0x4A5AC0, 0x1C1C4A, 0xF0C05A, 0xE06AB0}, 0, 0, 1, .35f, .1f}}}, 1));

    const int galil = add("Galil AR", "galil", Kind::Gun, Galil());
    const int usp = add("USP-S", "usp", Kind::Pistol, Some({
        {"27", rBlue, "Clutch Collection", gold27},
        {"Black Lotus", rPurple, "Revolution Collection", {Flowers, {0x1C1C22, 0x7A2A4A, 0x3A3A44, 0x101014}, 0x17171B, 0, 1, .35f, .2f}},
        {"Blueprint", rPurple, "Gamma Collection", {Notes, {0x2A4A8A, 0xC8D8F0, 0x3A5EA8, 0x1E3464}, 0, 0, 1, .4f, .1f}},
        {"Caiman", rMagenta, "Vanguard Collection", {Scales, {0x3A5A32, 0x1A2A18, 0x7A9A4A, 0}, 0x1A2A18, 0, 1, .4f, .1f}},
        {"Cortex", rMagenta, "Spectrum Collection", {Marble, {0xC84A7A, 0x3A1C2E, 0xF08AB0, 0x1E1018}, 0x1E1018, 0, 1, .35f, .1f}},
        {"Flashback", rBlue, "Prisma Collection", {Race, {0x3A4A6A, 0xE0A04A, 0xC84A3A, 0x1C222E}, 0x1C222E, 0, 1, .4f, .1f}},
        {"Guardian", rPurple, "Phoenix Collection", {Race, {0x3A3E46, 0x7A3A8A, 0xC8C8CC, 0x1C1E23}, 0x1C1E23, 0, 1, .35f, .3f}},
        {"Jawbreaker", rPurple, "Kilowatt Collection", {Dots, {0xE0D8D0, 0xE05A7A, 0x5A9AD0, 0}, 0x2A2A30, 0, 1, .4f, 0}},
        {"Kill Confirmed", rRed, "Shadow Collection", {Comic, {0xC82A2A, 0x1C1A1C, 0xE8DCC0, 0x4A4A50}, 0, 0, 1, .4f, .1f}},
        {"Neo-Noir", rRed, "Spectrum Collection", {Comic, {0xC9BFD6, 0x1D1B2A, 0xE24B8A, 0x4F9FD0}, 0, 0, 1, .4f, .05f}},
        {"Orion", rMagenta, "Arms Deal 3 Collection", {Race, {0x23232A, 0xE0A03A, 0xE0A03A, 0x3A5A8A}, 0x17171B, 0, 1, .35f, .2f}},
        {"Printstream", rRed, "Riptide Collection", {Lines, {0xEDEDF0, 0x16161A, 0xCFCFE0, 0x16161A}, 0, 0, 1, .2f, .3f}},
        {"The Traitor", rRed, "Snakebite Collection", {Lore, {0x8A2A2A, 0xE0B05A, 0x3A1214, 0xE8D0A0}, 0, 0, .8f, .4f, .1f}},
        {"Ticket to Hell", rBlue, "Dreams & Nightmares Collection", {Notes, {0xC8402E, 0x23191A, 0xE8C88A, 0xEDE0C8}, 0, 0, 1, .5f, 0}}}, 1.2f));
    const int sg = add("SG 553", "sg553", Kind::Gun, Some({
        {"Aloha", rBlue, "Spectrum Collection", {Flowers, {0xD8C8A0, 0xE05A4A, 0x3A8A8A, 0x6A4A2A}, 0x3A3A36, 0, 1, .55f, 0}},
        {"Cyrex", rPurple, "Breakout Collection", {Race, {0x23232A, 0xC82A2E, 0xE8E8E8, 0x17171B}, 0x17171B, 0, 1, .3f, .2f}},
        {"Integrale", rRed, "Rust Collection", {Race, {0xE8E8E8, 0x2A4AA0, 0xC82A2A, 0x23252E}, 0x23252E, 0, 1, .3f, .1f}},
        {"Pulse", rPurple, "Arms Deal Collection", {Lattice, {0x3A1E5A, 0xC04AE0, 0x1A1028, 0}, 0x1A1028, 0, 1, .35f, .2f}},
        {"Tiger Moth", rMagenta, "Riptide Collection", {Tiger, {0xD08A2A, 0x23190F, 0xF0C86A, 0}, 0x23190F, 0, 1, .4f, .1f}},
        {"Ultraviolet", rPurple, "Vanguard Collection", {Plain, {0x4A3A7A, 0x2E244E, 0, 0}, 0x232228, 0, 1, .4f, .2f}}}, 1.7f));
    const int ak = add("AK-47", "ak", Kind::Gun, Some({
        {"Aquamarine Revenge", rRed, "Falchion Collection", {Beast, {0x2A7A9A, 0x14303E, 0x4AD0C8, 0xC83A3A}, 0, 0, 1, .4f, .1f}},
        {"Asiimov", rRed, "Danger Zone Collection", {Race, {0xE9E9E6, 0xE0752A, 0x1E1E20, 0xE9E9E6}, 0, 0, 1, .4f, .05f}},
        {"Bloodsport", rRed, "Spectrum Collection", {Race, {0xC8262A, 0xEDEAE6, 0x23232A, 0x8A8A90}, 0, 0, 1, .35f, .1f}},
        {"Blue Laminate", rPurple, "Phoenix Collection", {Layers, {0x3A5A9A, 0x8AA8D8, 0x1C2A4A, 0x5A7AB8}, 0x1C1D22, 0, 1, .45f, .05f}},
        {"Case Hardened", rMagenta, "Arms Deal Collection", {Hardened, {0xB08A3A, 0x3A5AA0, 0x7A5AA0, 0x5A4A2A}, 0x23232A, 0, 1.4f, .22f, .95f}},
        {"Fire Serpent", rRed, "Bravo Collection", {Lore, {0x3A6A3A, 0xE0702A, 0x8AB04A, 0x23301C}, 0, 0, 1.4f, .45f, .05f}},
        {"Head Shot", rRed, "Revolution Collection", {Comic, {0xE06A3A, 0x1C1A24, 0x4AC0B0, 0xF0E0B0}, 0, 0, 1.4f, .4f, .1f}},
        {"Neon Rider", rRed, "Horizon Collection", {Race, {0x3A2A6A, 0xE04A9A, 0x3AD0E0, 0x15122A}, 0, 0, 1, .3f, .2f}},
        {"Phantom Disruptor", rMagenta, "Prisma 2 Collection", {Beast, {0x23323A, 0x101518, 0x4AD0C0, 0xE0702A}, 0, 0, 1, .35f, .2f}},
        {"Redline", rMagenta, "Phoenix Collection", {Race, {0x1C1C1F, 0x1C1C1F, 0xC2282C, 0x101012}, 0, 0, 1, .3f, .2f}},
        {"Safari Mesh", rGrey, "Mirage Collection", {Mesh, {0x75705A, 0x55513F, 0x3F3C30, 0}, 0, 0, 1, .7f, 0}},
        {"Vulcan", rRed, "Huntsman Collection", {Race, {0xE8E8E8, 0x2A8AC0, 0x1C1C20, 0x2A8AC0}, 0x1C1C20, 0, 1, .3f, .1f}}}, 1.7f));

    const int ssg = add("SSG 08", "ssg", Kind::Gun, Some({
        {"Big Iron", rMagenta, "Danger Zone Collection", {Race, {0x3A3E46, 0xD8D8DA, 0xC83A2A, 0x1C1E22}, 0x1C1E22, 0, 1, .35f, .3f}},
        {"Blood in the Water", rRed, "Bravo Collection", {Beast, {0x2A6A8A, 0x122A3A, 0xC8D8E0, 0xB02A2A}, 0x122A3A, 0, 1, .4f, .1f}},
        {"Bloodshot", rRed, "Broken Fang Collection", {Marble, {0xA82A2A, 0x3A1014, 0xE0A08A, 0x1E0A0C}, 0x23191A, 0, 1, .4f, .1f}},
        {"Death Strike", rRed, "Control Collection", {Skulls, {0x4A1A5A, 0xD8C8E8, 0x231030, 0}, 0x231030, 0, 1, .4f, .1f}},
        {"Dragonfire", rRed, "Glove Collection", {Lore, {0x7A1E1E, 0xE0A03A, 0x3A1012, 0xE8C86A}, 0x23191A, 0, 1, .4f, .1f}},
        {"Fever Dream", rPurple, "Prisma 2 Collection", {Flowers, {0x3C3038, 0xD0568E, 0x8AA08C, 0x1F1A20}, 0x2A2428, 0, 1, .4f, .1f}},
        {"Hand Brake", rBlue, "St. Marc Collection", handBrake},
        {"Jungle Dashed", rGrey, "Vertigo Collection", {Digital, {0x4A5A3A, 0x2E3A26, 0x6A7A4A, 0x1E261A}, 0, 0, 1, .65f, 0}},
        {"Turbo Peek", rMagenta, "Riptide Collection", {Race, {0xE0C03A, 0x23232A, 0xC83A3A, 0xEDEAE6}, 0x23232A, 0, 1, .3f, .1f}}}, 1.7f));
    const int awp = add("AWP", "awm", Kind::Gun, Awp());
    const int g3 = add("G3SG1", "g3sg1", Kind::Gun, Some({
        {"Black Sand", rBlue, "Clutch Collection", {Digital, {0x2A2A2C, 0x3E3C3A, 0x1A1A1C, 0x55514A}, 0x232325, 0, 1, .6f, 0}},
        {"Flux", rMagenta, "eSports 2014 Collection", {Marble, {0x6A3A9A, 0x1E1430, 0xC88AF0, 0x120C1E}, 0x17131E, 0, 1, .3f, .2f}},
        {"Green Apple", rLight, "Radiant Collection", {Plain, {0x3FB427, 0x2A8018, 0, 0}, 0x3A3A3E, 0, 1, .4f, .05f}},
        {"Orange Crash", rPurple, "Radiant Collection", {Race, {0xD0702A, 0x2A2A2C, 0xE8E0D0, 0x2A2A2C}, 0x2A2A2C, 0, 1, .4f, .1f}},
        {"Scavenger", rMagenta, "Clutch Collection", {Skulls, {0x5A5A4A, 0xC8C0A0, 0x2A2A23, 0}, 0x2A2A23, 0, 1, .5f, .1f}}}, 1.8f));

    const int nova = add("Nova", "nova", Kind::Gun, Some({
        {"Antique", rPurple, "Phoenix Collection", {Scroll, {0x6A4A2A, 0xC8A060, 0, 0}, 0x3A2616, 0, 1, .35f, .5f}},
        {"Bloomstick", rPurple, "Wildfire Collection", {Flowers, {0x3A4A3A, 0xE0A0A8, 0x8A3A4A, 0x23301F}, 0x3A2A20, 0, 1, .5f, 0}},
        {"Hyper Beast", rMagenta, "Gamma Collection", {Beast, {0x5A6E68, 0x26302E, 0xC24A72, 0x46A0A0}, 0, 0, 1, .4f, .1f}},
        {"Sand Dune", rGrey, "Lake Collection", {Plain, {0xA8966A, 0x7E7050, 0, 0}, 0, 0, 1, .7f, 0}},
        {"Toy Soldier", rBlue, "Prisma 2 Collection", {Plain, {0x3E7A32, 0x2A5622, 0, 0}, 0x3E7A32, 0x3E7A32, 1, .35f, 0}}}, 1.7f));
    const int xm = add("XM1014", "xm1014", Kind::Gun, Some({
        {"Entombed", rPurple, "Broken Fang Collection", {Skulls, {0x4A4A40, 0xB8B098, 0x23231E, 0}, 0x23231E, 0, 1, .5f, .1f}},
        {"Incinegator", rMagenta, "Prisma Collection", {Flame, {0xE0862A, 0x9A2A1A, 0x2A3A1E, 0x1C2415}, 0x1C2415, 0, 1, .4f, .1f}},
        {"Seasons", rPurple, "Spectrum Collection", {Flowers, {0x2A4A5A, 0xD8A04A, 0xC85A3A, 0x1A2A33}, 0x1A2A33, 0, 1, .4f, .1f}},
        {"Tranquility", rMagenta, "Bravo Collection", {Marble, {0xB8C8D0, 0x5A7A8A, 0xE8EEF0, 0x3A4A54}, 0x2A343A, 0, 1, .4f, .1f}}}, 1.7f));
    const int sawed = add("Sawed-Off", "sawedoff", Kind::Gun, Some({
        {"Apocalypto", rPurple, "Danger Zone Collection", {Lattice, {0x6A4A2A, 0xD8A84A, 0x2A1E14, 0}, 0x2A1E14, 0, 1, .45f, .2f}},
        {"Kraken", rRed, "Arms Deal 2 Collection", {Beast, {0x3A5A8A, 0x15233A, 0x7AC0D8, 0xE0A04A}, 0, 0, 1, .4f, .1f}},
        {"Wasteland Princess", rMagenta, "Revolver Case", {Comic, {0xC86A3A, 0x23191E, 0x4A9A9A, 0xF0D8B0}, 0, 0, 1, .45f, 0}}}, 1.4f));
    const int m249 = add("M249", "m60", Kind::Gun, Some({
        {"Contrast Spray", rGrey, "Radiant Collection", {Mesh, {0x9A9A96, 0x4A4A4C, 0x2A2A2C, 0}, 0, 0, 1, .65f, 0}},
        {"Nebula Crusader", rPurple, "Gamma Collection", {Marble, {0x4A3A9A, 0x1A1636, 0xC06AD0, 0x0E0C1C}, 0x17151F, 0, 1, .35f, .2f}},
        {"O.S.I.P.R.", rPurple, "Prisma 2 Collection", {Race, {0x3A4A4E, 0xD8C84A, 0x23292C, 0x6A8A8E}, 0x23292C, 0, 1, .4f, .2f}},
        {"System Lock", rPurple, "Chroma Collection", {Lattice, {0x3A3A3E, 0xC83A2A, 0x23232A, 0}, 0x1C1C20, 0, 1, .4f, .3f}}}, 2));
    const int negev = add("Negev", "m60", Kind::Gun, Some({
        {"Bratatat", rPurple, "Arms Deal 2 Collection", {Comic, {0xE0B03A, 0x23232A, 0xC83A2A, 0xEDEAE0}, 0x2A2A2C, 0, 1, .45f, 0}},
        {"Lionfish", rPurple, "Clutch Collection", {Tiger, {0xC84A2A, 0x23130F, 0xE8C8A0, 0}, 0x23130F, 0, 1, .4f, .1f}},
        {"Mjölnir", rRed, "Norse Collection", {Scroll, {0x4A4A52, 0xC8A85A, 0, 0}, 0x23232A, 0, 1, .35f, .6f}},
        {"Power Loader", rPurple, "Shadow Collection", {Race, {0xE0A82A, 0x1C1C1E, 0x8A8A8C, 0x1C1C1E}, 0x1C1C1E, 0, 1, .45f, .1f}}}, 2));

    // the other side
    const int p2000 = add("P2000", "p2000", Kind::Pistol, Some({
        {"Amber Fade", rPurple, "Overpass Collection", {Fade, {0xD09A3A, 0x9A6A24, 0x4A3414, 0x23190C}, 0x2A2118, 0, 1, .24f, .9f}},
        {"Corticera", rMagenta, "Vanguard Collection", {Scroll, {0x4A5A6A, 0xC0A878, 0, 0}, 0x2C343C, 0, 1, .4f, .2f}},
        {"Fire Elemental", rRed, "Huntsman Collection", {Flame, {0xF0A02C, 0xC8381E, 0x3A1A1A, 0x23141A}, 0, 0, 1, .35f, .1f}},
        {"Handgun", rPurple, "Gamma Collection", {Notes, {0xD8D0C0, 0x3A3A3E, 0xB03A3A, 0xEDE8DC}, 0, 0, 1, .5f, 0}},
        {"Ocean Foam", rRed, "Arms Deal Collection", {Rings, {0x2A6A9A, 0xD8E8F0, 0x153A5A, 0}, 0, 0, 1, .4f, .1f}}}, 1));
    const int five = add("Five-SeveN", "fiveseven", Kind::Pistol, Some({
        {"Angry Mob", rRed, "Prisma 2 Collection", {Comic, {0xE0703A, 0x1E1A24, 0x4AB0C0, 0xF0E0C0}, 0, 0, 1, .4f, .05f}},
        {"Case Hardened", rPurple, "Arms Deal Collection", {Hardened, {0xB08A3A, 0x3A5AA0, 0x7A5AA0, 0x5A4A2A}, 0x23232A, 0, 1, .22f, .95f}},
        {"Hyper Beast", rRed, "Spectrum Collection", {Beast, {0x5A6E68, 0x26302E, 0xC24A72, 0x46A0A0}, 0, 0, 1, .4f, .1f}},
        {"Monkey Business", rMagenta, "Falchion Collection", {Flowers, {0xD8A83A, 0x6A8A3A, 0x3A4A23, 0x5A3A1E}, 0x3A2A1A, 0, 1, .5f, 0}},
        {"Orange Peel", rLight, "Mirage Collection", {Camo, {0xC8702A, 0x6A3A1C, 0xE09A5A, 0x3A2214}, 0, 0, 1, .6f, 0}}}, 1));
    const int famas = add("FAMAS", "famas", Kind::Gun, Some({
        {"Afterimage", rMagenta, "Phoenix Collection", {Tiger, {0x4A6A9A, 0x1C2433, 0xC8D8E8, 0}, 0x1C2433, 0, 1, .4f, .1f}},
        {"Commemoration", rRed, "CS20 Collection", {Scroll, {0xC8A03A, 0x6A4A14, 0, 0}, 0x2A2418, 0, 1, .3f, .7f}},
        {"Mecha Industries", rMagenta, "Gamma Collection", {Race, {0xD8D8D4, 0x2A2A2E, 0xB03A2E, 0x2A2A2E}, 0x232327, 0, 1, .4f, .2f}},
        {"Pulse", rPurple, "Arms Deal 3 Collection", {Lattice, {0x3A1E5A, 0xE04AA0, 0x1A1028, 0}, 0x1A1028, 0, 1, .35f, .2f}},
        {"Roll Cage", rRed, "Prisma Collection", {Race, {0xC82A2E, 0x23232A, 0xE8E8E8, 0x23232A}, 0x23232A, 0, 1, .3f, .1f}}}, 1.7f));
    const int m4a4 = add("M4A4", "m4", Kind::Gun, Some({
        {"Asiimov", rRed, "Winter Offensive Collection", {Race, {0xE9E9E6, 0xE0752A, 0x1E1E20, 0xE9E9E6}, 0, 0, 1, .4f, .05f}},
        {"Desolate Space", rRed, "Gamma Collection", {Beast, {0x4A5A6A, 0x1C222A, 0xE0703A, 0x3AA0C0}, 0, 0, 1, .4f, .1f}},
        {"Dragon King", rMagenta, "Chroma Collection", {Lore, {0x23323A, 0xD8A84A, 0x4A6A72, 0xC84A2A}, 0, 0, 1, .4f, .1f}},
        {"In Living Color", rRed, "Snakebite Collection", {Comic, {0xE04A6A, 0x1C1C26, 0x3AC0D0, 0xF0D04A}, 0, 0, 1.4f, .4f, .05f}},
        {"Neo-Noir", rRed, "Clutch Collection", {Comic, {0xC9BFD6, 0x1D1B2A, 0xE24B8A, 0x4F9FD0}, 0, 0, 1.4f, .4f, .05f}},
        {"Temukau", rRed, "Revolution Collection", {Comic, {0x3A3A4A, 0x15151C, 0xE0405A, 0xE8E4EC}, 0, 0, 1.4f, .35f, .1f}},
        {"X-Ray", rRed, "Cache Collection", {Lattice, {0xC83A2A, 0xF0B06A, 0x3A1412, 0}, 0x23191A, 0, 1, .3f, .1f}}}, 1.6f));
    const int m4a1 = add("M4A1-S", "m4long", Kind::Gun, Some({
        {"Atomic Alloy", rMagenta, "Huntsman Collection", {Plain, {0xD0762A, 0x9A5014, 0, 0}, 0xC8B89A, 0, 1, .3f, .6f}},
        {"Cyrex", rRed, "Breakout Collection", {Race, {0x23232A, 0xC82A2E, 0xE8E8E8, 0x17171B}, 0x17171B, 0, 1, .3f, .2f}},
        {"Decimator", rMagenta, "Spectrum Collection", {Lines, {0x1C1A26, 0xE04A8A, 0x3AC8D8, 0x17151E}, 0x17151E, 0, 1, .35f, .1f}},
        {"Hyper Beast", rRed, "Chroma 2 Collection", {Beast, {0x5A6E68, 0x26302E, 0xC24A72, 0x46A0A0}, 0, 0, 1, .4f, .1f}},
        {"Icarus Fell", rPurple, "Gods and Monsters Collection", {Lore, {0x3A5A9A, 0xC8D8F0, 0x1C2A4A, 0x7AA0D8}, 0, 0, 1, .35f, .3f}},
        {"Nitro", rBlue, "Safehouse Collection", {Race, {0xC88A5A, 0xC88A5A, 0x3A2A22, 0x2A211C}, 0x2A211C, 0, 1, .4f, .2f}},
        {"Printstream", rRed, "Broken Fang Collection", {Lines, {0xEDEDF0, 0x16161A, 0xCFCFE0, 0x16161A}, 0, 0, 1, .2f, .3f}}}, 1.6f));
    const int aug = add("AUG", "aug", Kind::Gun, Some({
        {"Akihabara Accept", rRed, "Rising Sun Collection", {Comic, {0xE8A0C0, 0x23202E, 0x4AB0D0, 0xF0EAE8}, 0, 0, 1.4f, .4f, 0}},
        {"Chameleon", rRed, "Vanguard Collection", {Scales, {0x4A8A3A, 0x1E3A1C, 0xD8D04A, 0}, 0x1E2A1C, 0, 1, .4f, .1f}},
        {"Hot Rod", rPurple, "Radiant Collection", {Plain, {0xB0161C, 0x6A0A0E, 0, 0}, 0x232326, 0, 1, .14f, .6f}},
        {"Syd Mead", rMagenta, "Gamma 2 Collection", {Race, {0x4A5A7A, 0xD8A05A, 0xE8E8EA, 0x23293A}, 0x23293A, 0, 1, .35f, .2f}}}, 1.7f));
    const int scar = add("SCAR-20", "scar20", Kind::Gun, Some({
        {"Blueprint", rPurple, "Horizon Collection", {Notes, {0x2A4A8A, 0xC8D8F0, 0x3A5EA8, 0x1E3464}, 0x1E3464, 0, 1, .4f, .1f}},
        {"Bloodsport", rMagenta, "Gamma Collection", {Race, {0xC8262A, 0xEDEAE6, 0x23232A, 0x8A8A90}, 0x23232A, 0, 1, .35f, .1f}},
        {"Cardiac", rMagenta, "Phoenix Collection", {Marble, {0x9A2A3A, 0x3A1018, 0xE06A7A, 0x1E090D}, 0x23171A, 0, 1, .35f, .1f}},
        {"Sand Mesh", rGrey, "Mirage Collection", {Mesh, {0x9A8A64, 0x6A5E42, 0x4A422E, 0}, 0, 0, 1, .7f, 0}}}, 1.8f));
    const int mag = add("MAG-7", "mag7", Kind::Gun, Some({
        {"Bulldozer", rPurple, "Vertigo Collection", {Plain, {0xD8A41E, 0xA0780E, 0, 0}, 0x232326, 0, 1, .4f, .05f}},
        {"Cinquedea", rRed, "Canals Collection", {Scroll, {0xC8A04A, 0x6A4A1C, 0, 0}, 0x2A2016, 0, 1, .3f, .7f}},
        {"Justice", rRed, "Operation Riptide Collection", {Comic, {0xE0B03A, 0x1E1C26, 0xC83A3A, 0xEDE6D8}, 0, 0, 1, .4f, .05f}},
        {"SWAG-7", rPurple, "Clutch Collection", {Marble, {0xE04A9A, 0x3A2A8A, 0x3AC8E0, 0x1A1230}, 0x1A1230, 0, 1, .3f, .2f}}}, 1.5f));

    const std::vector<int> gear{knives[2], gloves[0], -1, zeus};
    groups[0] = {{"Снаряжение", 0, gear}, {"Пистолеты", 1, {glock, p250, tec, cz, deagle, r8, duals}}, {"ПП", 2, {mac, mp7, mp5, ump, p90, bizon}},
                 {"Винтовки", 3, {galil, usp, sg}}, {"Снайперки", 4, {ssg, awp, g3}}, {"Тяжёлое", 5, {nova, xm, sawed, m249, negev}}};
    groups[1] = {{"Снаряжение", 0, gear}, {"Пистолеты", 1, {usp, p2000, p250, five, cz, deagle, r8, duals}}, {"ПП", 2, {mp9, mp7, mp5, ump, p90, bizon}},
                 {"Винтовки", 3, {famas, m4a4, m4a1, aug}}, {"Снайперки", 4, {ssg, awp, scar}}, {"Тяжёлое", 5, {nova, xm, mag, m249, negev}}};

    agents = {{"Mint", rRed, "Персонаж", true}, {"Soldier", rMagenta, "Военный", true}, {"Xbot", rPurple, "Манекен", true}, {"Robot", rBlue, "Робот", true},
              {"Michelle", rMagenta, "Персонаж", true}, {"Miyu", rPurple, "Персонаж", true}, {"FBI", rRed, "Агент CS2", true, true},
              {"'Medium Rare' Crasswater", rRed, "Guerrilla Warfare"}, {"'The Doctor' Romanov", rRed, "Sabre"}, {"Arno The Overgrown", rMagenta, "Guerrilla Warfare"},
              {"Blackwolf", rMagenta, "Sabre"}, {"Bloody Darryl The Strapped", rMagenta, "The Professionals"}, {"Col. Mangos Dabisi", rPurple, "Guerrilla Warfare"}};

    for (int side = 0; side < 2; side++) {
        worn[side].assign(weapons.size(), -1);
        const auto put = [&](int weapon, const char* skin) { worn[side][size_t(weapon)] = FindSkin(weapon, skin); };
        knife[side] = knives[2], glove[side] = gloves[0], agent[side] = 11, figure[side] = 6;
        put(knives[2], "Autotronic"), put(gloves[0], "Black Tie"), put(deagle, "Blue Ply"), put(ssg, "Hand Brake"), put(awp, "Dragon Lore"), put(usp, "27");
        put(cz, "Tigris"), put(glock, "Block-18");
    }
    worn[1][size_t(m4a4)] = FindSkin(m4a4, "Temukau"), worn[1][size_t(mp9)] = FindSkin(mp9, "Starlight Protector");
    (void)ak, (void)m4a1;

    auto& block = Wear({glock, FindSkin(glock, "Block-18")});
    block.stickers = {0, -1, -1, -1, -1};
    auto& lore = Wear({awp, FindSkin(awp, "Dragon Lore")});
    lore.stickers = {1, 2, -1, 3, -1}, lore.wear = .03f, lore.track = 1, lore.count = 1284;
    auto& blaze = Wear({deagle, FindSkin(deagle, "Blaze")});
    blaze.stickers = {1, 3, -1, 4, -1}, blaze.hidden = true;
}
} // namespace fluensia
