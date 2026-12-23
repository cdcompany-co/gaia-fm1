/* SPDX-License-Identifier: GPL-3.0-only */
/* GAIA - HIGHER CONSCIOUSNESS: Kundalini | CDCompany
 * Original procedural meditation artwork; seven chakras and two rising
 * currents share the same audio envelope. No assets or extra framebuffer. */
#ifndef GAIA_KUNDALINI_H
#define GAIA_KUNDALINI_H

#define KU_PINE  RGB(13, 36, 30)
#define KU_LEAF  RGB(48, 87, 60)
#define KU_CLAY  RGB(171, 83, 53)
#define KU_AMBER RGB(222, 164, 73)
#define KU_INK   RGB(35, 32, 61)
#define KU_CREAM RGB(245, 222, 172)

static uint32_t ku_phase;
static int32_t ku_energy;

UI_SMALL static void gaia_kundalini_update(void)
{
    int32_t target = clamp(vs.lvl[4], 0, 1000);
    if (target > ku_energy)
        ku_energy += (target - ku_energy + 3) / 4;
    else
        ku_energy -= (ku_energy - target + 15) / 16;
    ku_phase += 2u + (uint32_t)ku_energy / 220u;
}

/* A closed ring, drawn with the existing sine table. */
UI_SMALL static void ku_ring(int32_t x, int32_t y, int32_t rx, int32_t ry,
                             uint16_t c)
{
    int32_t px = x + rx, py = y;
    uint32_t a;
    for (a = 32; a <= 1024u; a += 32u) {
        int32_t nx = x + icos(a) * rx / 32768;
        int32_t ny = y + isin(a) * ry / 32768;
        cv_line(px, py, nx, ny, c);
        px = nx; py = ny;
    }
}

/* Small mandalas also serve as lotus blossoms. */
UI_SMALL static void ku_bloom(int32_t x, int32_t y, int32_t r,
                              uint32_t n, uint16_t c, int32_t glow)
{
    uint32_t j;
    uint16_t edge = mix565(KU_INK, c, 155);
    for (j = 0; j < n; j++) {
        uint32_t a = j * 1024u / n + 768u;
        int32_t dx = icos(a) * r / 32768;
        int32_t dy = isin(a) * r / 32768;
        vis_ellipse(x + dx, y + dy, r / 2 + 1, r / 2 + 1, edge);
        cv_line(x + dx, y + dy, x + dx * 3 / 2, y + dy * 3 / 2, c);
    }
    vis_ellipse(x, y, r / 2 + 1, r / 2 + 1, c);
    vis_ellipse(x, y, 2, 2, mix565(c, KU_CREAM, 90 + glow / 2));
}

UI_SMALL static void gaia_kundalini_draw(void)
{
    static const uint16_t chakra[7] = {
        RGB(194, 67, 61), RGB(223, 126, 50), RGB(230, 183, 67),
        RGB(110, 174, 108), RGB(96, 157, 177), RGB(110, 99, 180),
        RGB(211, 171, 207)
    };
    int32_t x, y, i, k, b = isin(ku_phase * 2u) * (2 + ku_energy / 350) / 32768;
    int32_t rise = clamp(ku_energy * 112 / 1000 + vs.kick / 20, 0, 112);
    uint16_t robe = RGB(72, 56, 83), skin = RGB(120, 65, 55);
    uint16_t halo = mix565(KU_CLAY, KU_AMBER, 80 + ku_energy / 9);

    /* Forest twilight, a warm halo and a distant terra-cotta horizon. */
    for (y = -cv_oy; y < -cv_oy + (int32_t)cv_h; y += 4) {
        int32_t d = y < 112 ? y : 224 - y;
        uint16_t c = mix565(KU_PINE, KU_LEAF, clamp(d + 30, 0, 150));
        cv_rect(0, y, 240, 4, c);
    }
    for (x = 0; x < 240; x++) {
        int32_t far = 170 + isin((uint32_t)x * 11u) / 4096 +
                            isin((uint32_t)x * 21u) / 8192;
        int32_t near = 196 + isin((uint32_t)x * 7u + 400u) / 4096;
        cv_rect(x, far, 1, 240 - far, RGB(75, 65, 56));
        cv_rect(x, near, 1, 240 - near, RGB(24, 54, 40));
    }
    ku_ring(120, 105, 80 + b, 87 + b, mix565(KU_PINE, halo, 140));
    ku_ring(120, 105, 74 + b, 81 + b, halo);
    ku_ring(120, 105, 68 + b, 75 + b, mix565(KU_PINE, KU_AMBER, 100));
    for (i = 0; i < 24; i++) {
        uint32_t a = (uint32_t)i * 1024u / 24u;
        x = 120 + icos(a) * (84 + b) / 32768;
        y = 105 + isin(a) * (91 + b) / 32768;
        cv_pset(x, y, KU_AMBER);
    }

    /* Botanical framing: leaves sway slowly, without covering the chakras. */
    for (k = -1; k <= 1; k += 2) {
        int32_t px = 120 + k * 108, py = 239;
        for (i = 0; i < 8; i++) {
            x = 120 + k * (106 - i * 3) + isin(ku_phase + (uint32_t)i * 88u) / 8192;
            y = 230 - i * 15;
            cv_line(px, py, x, y, KU_AMBER);
            vis_ellipse(x - k * 5, y - 3, 6, 3, KU_LEAF);
            cv_line(x, y, x - k * 9, y - 5, RGB(130, 149, 86));
            vis_ellipse(x + k * 4, y - 8, 4, 6, RGB(70, 112, 68));
            px = x; py = y;
        }
    }

    /* Lotus seat: mirrored layered petals underneath the folded legs. */
    for (k = -1; k <= 1; k += 2)
        for (i = 3; i >= 0; i--) {
            int32_t j;
            for (j = 0; j <= 20; j++) {
                int32_t w = (j < 10 ? j : 20 - j) * 13 / 10;
                x = 120 + k * (10 + i * 9 + (20 - j) * (i + 1) / 5);
                y = 184 + j - i * 2;
                cv_rect(x - w, y, w * 2 + 1, 1, KU_AMBER);
                if (w > 1) cv_rect(x - w + 1, y, w * 2 - 1, 1, KU_CLAY);
            }
        }
    vis_ellipse(120, 202, 30, 9, KU_CLAY);
    ku_ring(120, 202, 29, 8, KU_AMBER);

    /* Meditating figure: head, neck and shoulders, robe, folded knees, hands.
     * All coordinates are global so the two 120-row strips stay continuous. */
    vis_ellipse(120, 66 - b, 17, 20, KU_INK);
    vis_ellipse(120, 68 - b, 13, 16, skin);
    cv_rect(113, 81 - b, 14, 13, skin);
    for (i = 0; i < 72; i++) {
        int32_t w = i < 14 ? 10 + i * 2 : i < 43 ? 37 - (i - 14) / 2 : 23 + (i - 43) / 3;
        y = 88 + i - b;
        cv_rect(120 - w, y, w * 2 + 1, 1, KU_INK);
        cv_rect(122 - w, y, w * 2 - 3, 1, robe);
    }
    for (k = -1; k <= 1; k += 2) {
        vis_ellipse(120 + k * 30, 171, 31, 14, KU_INK);
        vis_ellipse(120 + k * 30, 170, 28, 10, robe);
        int32_t j;
        for (j = -3; j <= 3; j++) {
            cv_line(120 + k * 29 + j, 99 - b, 120 + k * 47 + j, 146, skin);
            cv_line(120 + k * 47, 146 + j, 120 + k * 17, 159 + j, skin);
        }
        cv_line(120 + k * 26, 100 - b, 120 + k * 41, 144, KU_AMBER);
        cv_line(120 + k * 41, 144, 120 + k * 14, 156, KU_AMBER);
        vis_ellipse(120 + k * 12, 158, 9, 4, skin);
        cv_line(120 + k * 8, 71 - b, 120 + k * 12, 70 - b, KU_INK);
    }
    cv_line(115, 76 - b, 125, 76 - b, KU_CLAY);

    /* Two serpentine currents climb along the spine as musical energy rises.
     * Resting paths are visible; moving points of light travel upward. */
    for (k = -1; k <= 1; k += 2) {
        int32_t px = 120, py = 155;
        uint16_t c = k < 0 ? KU_AMBER : RGB(123, 173, 126);
        for (i = 0; i <= 112; i += 2) {
            int32_t amp = i < 12 ? i : i > 100 ? 112 - i : 12;
            int32_t wave = isin((uint32_t)i * 32u) * amp / 32768;
            int32_t gleam = (isin(ku_phase * 3u + (uint32_t)i * 18u) + 32768) / 512;
            x = 120 + k * wave;
            y = 155 - i;
            cv_line(px, py, x, y, mix565(KU_INK, c, i <= rise ? 140 + gleam : 85));
            if (i <= rise && gleam > 100) cv_pset(x + k, y, KU_CREAM);
            px = x; py = y;
        }
    }
    for (i = 0; i < 7; i++) {
        int32_t cy = 155 - i * 18;
        int32_t active = clamp((rise - i * 18 + 18) * 12, 0, 256);
        int32_t r = 4 + active / 85;
        uint16_t c = mix565(chakra[i], KU_CREAM, active / 3);
        if (i == 6) {
            cy = 43 - b;
            r += 2;
            ku_ring(120, cy, r + 7 + b / 2, r + 7 + b / 2,
                    mix565(KU_INK, c, 100 + active / 2));
        }
        ku_bloom(120, cy, r, i == 6 ? 12u : 6u, c, active);
    }
}

#undef KU_PINE
#undef KU_LEAF
#undef KU_CLAY
#undef KU_AMBER
#undef KU_INK
#undef KU_CREAM
#endif
