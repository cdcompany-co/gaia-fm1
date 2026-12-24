/* SPDX-License-Identifier: GPL-3.0-only */
/* GAIA - HIGHER CONSCIOUSNESS: Kundalini II | CDCompany
 * Original procedural spiritual illustration. Two traveling pulses illuminate
 * the seven lotuses in sequence. Uses the existing canvas and sine table. */
#ifndef GAIA_KUNDALINI_H
#define GAIA_KUNDALINI_H

#define KU_PINE  RGB(7, 27, 20)
#define KU_LEAF  RGB(39, 81, 48)
#define KU_CLAY  RGB(175, 68, 39)
#define KU_AMBER RGB(244, 164, 49)
#define KU_INK   RGB(26, 23, 39)
#define KU_CREAM RGB(250, 226, 164)

static uint32_t ku_phase;
static int32_t ku_energy;
static uint8_t ku_pulse[2], ku_gap, ku_clock;
static const uint8_t KU_Y[7] = {166, 146, 126, 105, 85, 60, 36};

/* Keep a pulse moving even after the sound has stopped. Never restart
 * an active pulse at the root; each wave gets a chance to reach the crown. */
UI_SMALL static void gaia_kundalini_update(void)
{
    int32_t target = clamp(vs.lvl[4], 0, 1000);
    uint32_t i, hit = 0;
    if (target > ku_energy)
        ku_energy += (target - ku_energy + 3) / 4;
    else
        ku_energy -= (ku_energy - target + 15) / 16;
    ku_phase += 2u + (uint32_t)ku_energy / 180u;
    for (i = 0; i < 4; i++)
        if (vs.flash[i] == 8u) hit = 1;
    if (target > 90 && ku_clock < 30u) ku_clock++;
    if (target < 35) ku_clock = 30;
    if (ku_gap) ku_gap--;
    for (i = 0; i < 2; i++) {
        if (ku_pulse[i]) {
            uint32_t next = ku_pulse[i] + 4u + (uint32_t)ku_energy / 350u;
            ku_pulse[i] = next > 158u ? 0 : (uint8_t)next;
        }
    }
    if (!ku_gap && (hit || (target > 90 && ku_clock >= 30u))) {
        for (i = 0; i < 2; i++)
            if (!ku_pulse[i]) {
                ku_pulse[i] = 1;
                ku_gap = 8;
                ku_clock = 0;
                break;
            }
    }
}

UI_SMALL static int32_t ku_glow(int32_t height)
{
    uint32_t i;
    int32_t light = 0;
    for (i = 0; i < 2; i++) {
        int32_t d;
        if (!ku_pulse[i]) continue;
        d = (int32_t)ku_pulse[i] - height;
        if (d < 0) d = -d * 2;
        d = clamp(256 - d * 11, 0, 256);
        if (d > light) light = d;
    }
    return light;
}

/* A curved, pointed petal from the base to its tip. The same small
 * routine builds mandalas, the real lotus seat, and botanical leaves. */
UI_SMALL static void ku_petal(int32_t x, int32_t y, uint32_t a,
                              int32_t len, int32_t wide, uint16_t fill,
                              uint16_t edge)
{
    int32_t j, px = x, py = y, qx = x, qy = y;
    int32_t dx = icos(a), dy = isin(a);
    int32_t tip = y + dy * len / 32768;
    uint32_t step = 131072u / (uint32_t)len, ph = 0;
    if ((y > tip ? y : tip) + wide + cv_oy < 0 ||
        (y < tip ? y : tip) - wide + cv_oy >= (int32_t)cv_h)
        return;
    for (j = 0; j <= len; j++, ph += step) {
        int32_t d = j;
        int32_t w = isin(j == len ? 512u : ph >> 8) * wide / 32768;
        int32_t cx = x + dx * d / 32768, cy = y + dy * d / 32768;
        int32_t lx = cx - dy * w / 32768, ly = cy + dx * w / 32768;
        int32_t rx = cx + dy * w / 32768, ry = cy - dx * w / 32768;
        /* Fill the gaps between the cross sections, using no pixel buffer. */
        cv_line(lx, ly, rx, ry, fill);
        if (j) {
            cv_line(px, py, lx, ly, edge);
            cv_line(qx, qy, rx, ry, edge);
        }
        px = lx; py = ly; qx = rx; qy = ry;
    }
    cv_line(x, y, x + dx * len / 32768, y + dy * len / 32768, mix565(fill, edge, 145));
}

UI_SMALL static void ku_ring(int32_t x, int32_t y, int32_t r, uint16_t c)
{
    int32_t px = x + r, py = y;
    uint32_t a;
    for (a = 32; a <= 1024u; a += 32u) {
        int32_t nx = x + icos(a) * r / 32768, ny = y + isin(a) * r / 32768;
        cv_line(px, py, nx, ny, c);
        px = nx; py = ny;
    }
}

UI_SMALL static void ku_bloom(int32_t x, int32_t y, int32_t r, uint32_t n,
                              uint16_t c, int32_t glow)
{
    uint32_t j;
    uint16_t edge = mix565(c, KU_CREAM, glow / 2);
    uint16_t fill = mix565(KU_INK, c, 100 + glow / 2);
    for (j = 0; j < n; j++)
        ku_petal(x, y, j * 1024u / n + 768u, r, r / 3 + 1, fill, edge);
    vis_ellipse(x, y, 3, 3, c);
    cv_pset(x, y, mix565(c, KU_CREAM, 90 + glow / 2));
}

UI_SMALL static void gaia_kundalini_draw(void)
{
    static const uint16_t chakra[7] = {
        RGB(220, 51, 36), RGB(238, 116, 41), RGB(244, 194, 49),
        RGB(108, 187, 77), RGB(68, 171, 183), RGB(114, 100, 196),
        RGB(208, 153, 213)
    };
    static const uint8_t petals[7] = {4, 6, 10, 12, 8, 2, 16};
    static const uint8_t torso[10] = {7, 15, 29, 29, 25, 22, 20, 23, 27, 30};
    int32_t x, y, i, j, k;
    int32_t b = isin(ku_phase * 2u) * (2 + ku_energy / 300) / 32768;
    int32_t crown = ku_glow(130), aura = ku_energy / 90 + crown / 45;
    uint16_t gold = mix565(KU_CLAY, KU_AMBER, 125 + ku_energy / 10);
    uint16_t skin = RGB(150, 77, 43), skin_lit = RGB(212, 129, 70);
    uint16_t robe = RGB(129, 49, 36), fold = RGB(71, 32, 35);

    /* Forest twilight with warm, sunlit mist centered on the figure. */
    for (y = -cv_oy; y < -cv_oy + (int32_t)cv_h; y += 4) {
        int32_t d = 128 - (y > 90 ? y - 90 : 90 - y);
        cv_rect(0, y, 240, 4, mix565(KU_PINE, RGB(112, 78, 35), clamp(d, 0, 128)));
    }
    /* Three mountain ridges, mossy foothills and dark foreground. */
    for (x = 0; x < 240; x++) {
        int32_t ridge = 125 + isin((uint32_t)x * 17u) / 2300 +
                              isin((uint32_t)x * 39u) / 5300;
        int32_t hill = 157 + isin((uint32_t)x * 10u + 400u) / 2900;
        int32_t near = 205 + isin((uint32_t)x * 8u) / 4000;
        cv_rect(x, ridge, 1, 240 - ridge, RGB(73, 62, 78));
        cv_rect(x, hill, 1, 240 - hill, RGB(51, 81, 57));
        cv_rect(x, near, 1, 240 - near, KU_PINE);
        if ((x & 7) == 0) cv_pset(x, ridge + 1, RGB(136, 108, 74));
    }
    /* A layered floral mandala behind the figure; petals unfurl on sound. */
    for (i = 0; i < 16; i++) {
        uint32_t a = (uint32_t)i * 64u + (ku_phase >> 3);
        x = 120 + icos(a) * (54 + aura / 3) / 32768;
        y = 108 + isin(a) * (54 + aura / 3) / 32768;
        ku_petal(x, y, a, 37 + aura, 10 + aura / 4,
                 mix565(KU_PINE, KU_CLAY, 80 + aura * 4), gold);
        cv_pset(120 + icos(a + 32u) * (94 + aura) / 32768,
                108 + isin(a + 32u) * (94 + aura) / 32768, KU_AMBER);
    }
    ku_ring(120, 108, 65 + aura / 2, mix565(KU_PINE, KU_AMBER, 130));
    ku_ring(120, 108, 54 + aura / 2, gold);

    /* Forest frame: layered foliage and climbing branches. */
    for (k = -1; k <= 1; k += 2) {
        for (i = 0; i < 5; i++) {
            x = 120 + k * (115 - i * 9);
            y = 166 + (i & 1) * 9;
            cv_line(x, y + 37, x, y - 12, RGB(75, 49, 30));
            ku_petal(x, y + 8, 768u, 33 + (i & 1) * 9, 12,
                     RGB(23, 57, 37), KU_LEAF);
        }
        for (i = 0; i < 6; i++) {
            int32_t sway = isin(ku_phase + (uint32_t)i * 88u) / 8192;
            x = 120 + k * (109 - i * 3) + sway;
            y = 232 - i * 16;
            cv_line(x, y, x - k * 4, y - 19, KU_AMBER);
            ku_petal(x, y, k < 0 ? 912u : 624u, 18, 5,
                     KU_LEAF, RGB(117, 144, 65));
            ku_petal(x, y - 6, k < 0 ? 600u : 936u, 14, 4,
                     RGB(70, 111, 60), RGB(117, 144, 65));
        }
    }
    /* A wide, multi-layered lotus with raised pointed petals. */
    for (k = -1; k <= 1; k += 2)
        for (i = 0; i < 5; i++) {
            uint32_t a = 768u + (uint32_t)(k * (40 + i * 42));
            ku_petal(120, 218, a, 55 + i * 3, 9,
                     mix565(KU_CLAY, RGB(222, 126, 63), i * 30), KU_AMBER);
        }
    for (k = -1; k <= 1; k += 2)
        for (i = 0; i < 4; i++)
            ku_petal(120, 221, 768u + (uint32_t)(k * (85 + i * 43)),
                     37 + i * 9, 8, RGB(154, 55, 42), KU_AMBER);

    /* Sculpted meditating figure, shaded in warm bronze and folded cloth. */
    vis_ellipse(120, 64 - b, 19, 24, KU_INK);
    vis_ellipse(120, 43 - b, 8, 7, KU_INK);
    vis_ellipse(120, 66 - b, 15, 18, skin);
    vis_ellipse(120, 64 - b, 10, 14, skin_lit);
    cv_rect(113, 80 - b, 14, 12, skin);
    for (i = 0; i < 81; i++) {
        int32_t n = i * 144 / 81, p = n >> 4, f = n & 15;
        int32_t w = (torso[p] * (16 - f) + torso[p + 1] * f) / 16;
        y = 87 + i - b;
        cv_rect(120 - w, y, w * 2 + 1, 1, KU_INK);
        cv_rect(122 - w, y, w * 2 - 3, 1, robe);
        cv_rect(120 - w / 2, y, w, 1, mix565(robe, KU_CLAY, 135));
    }
    for (k = -1; k <= 1; k += 2) {
        /* rounded shoulders, elbows and hands resting on knees */
        for (j = -4; j <= 4; j++) {
            cv_line(120 + k * 24 + j, 98 - b, 120 + k * 39 + j, 131, skin);
            cv_line(120 + k * 39 + j, 131, 120 + k * 51 + j, 163, skin_lit);
        }
        vis_ellipse(120 + k * 34, 175, 32, 16, KU_INK);
        vis_ellipse(120 + k * 32, 173, 29, 12, fold);
        vis_ellipse(120 + k * 29, 171, 24, 8, robe);
        vis_ellipse(120 + k * 51, 164, 10, 4, skin_lit);
        for (j = 0; j < 3; j++)
            cv_line(120 + k * (30 + j * 5), 105 - b + j * 9,
                    120 + k * (17 + j * 3), 145 + j * 5, fold);
        cv_line(120 + k * 4, 69 - b, 120 + k * 10, 68 - b, KU_INK);
        cv_pset(120 + k * 11, 67 - b, KU_INK);
    }
    vis_ellipse(120, 184, 27, 9, fold);
    cv_line(97, 184, 143, 180, KU_CLAY);
    cv_line(119, 71 - b, 117, 75 - b, skin);
    cv_line(116, 78 - b, 124, 78 - b, KU_INK);

    /* Two serpents: visible trails, alternating crossings, moving light
     * traveling from the root to the crown independently of volume. */
    for (k = -1; k <= 1; k += 2) {
        uint16_t c = k < 0 ? KU_AMBER : RGB(134, 193, 85);
        int32_t px = 120, py = 166;
        for (i = 0; i <= 130; i += 2) {
            int32_t amp = clamp(i, 0, 17);
            int32_t g = ku_glow(i);
            if (i > 102) amp = 17 - (i - 102) / 3;
            x = 120 + k * isin((uint32_t)i * 24u) * amp / 32768;
            y = 166 - i;
            cv_line(px, py, x, y, mix565(KU_INK, c, 75 + g * 180 / 256));
            if (g > 35) cv_line(px + k, py, x + k, y, mix565(c, KU_CREAM, g / 2));
            px = x; py = y;
        }
        vis_ellipse(px, py, 3, 4, c);
        cv_pset(px + k, py - 1, KU_INK);
    }
    /* Individual chakra lotuses awaken only as the wave reaches them. */
    for (i = 0; i < 7; i++) {
        int32_t cy = KU_Y[i], g = ku_glow(166 - cy);
        int32_t r = 5 + g / 65;
        uint16_t c = mix565(KU_INK, chakra[i], 160 + g * 95 / 256);
        if (i == 5) { /* third-eye lotus, leave the closed eyes readable */
            cy -= b;
            r = 4 + g / 110;
        }
        if (i == 6) {
            cy -= b;
            r += 4;
            ku_ring(120, cy, r + 4 + crown / 50, mix565(KU_PINE, KU_AMBER, 110 + crown / 2));
        }
        ku_bloom(120, cy, r, petals[i], c, g);
    }
    /* Warm drifting motes, not flashes: the forest breathes with the music. */
    for (i = 0; i < 12; i++) {
        x = 8 + (i * 61) % 224;
        y = 230 - (int32_t)((ku_phase / 3u + (uint32_t)i * 29u) % 205u);
        if (x < 65 || x > 175)
            cv_pset(x, y, mix565(KU_PINE, KU_CREAM, 70 + ku_energy / 9));
    }
}

#undef KU_PINE
#undef KU_LEAF
#undef KU_CLAY
#undef KU_AMBER
#undef KU_INK
#undef KU_CREAM
#endif
