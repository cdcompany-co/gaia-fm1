/* SPDX-License-Identifier: GPL-3.0-only */
/* GAIA - HIGHER CONSCIOUSNESS: Tarot | CDCompany
 * Original procedural illustrations; shared sine, ellipse and lotus primitives.
 * Card selection and animation are session-only; no project format changes. */
#ifndef GAIA_TAROT_H
#define GAIA_TAROT_H

#define TA_INK RGB(15, 15, 37)
#define TA_GOLD RGB(216, 158, 69)
#define TA_CREAM RGB(251, 227, 171)
#define TA_CLAY RGB(178, 69, 41)
#define TA_LEAF RGB(94, 145, 70)
#define TA_SKIN RGB(213, 143, 91)
#define TA_WATER RGB(67, 143, 169)
#define TA_N 3

static uint8_t ta_card, ta_auto;
static uint32_t ta_phase;
static int32_t ta_energy;

UI_SMALL static void gaia_tarot_select(int32_t s)
{
    int32_t n = (int32_t)ta_card + s % TA_N;
    ta_card = (uint8_t)((n + TA_N) % TA_N);
    ta_auto = 0;
    ta_since = fm1_ms;
}

UI_SMALL static void gaia_tarot_auto(int32_t s)
{
    ta_auto = s > 0;
    ta_since = fm1_ms;
}

UI_SMALL static void gaia_tarot_update(void)
{
    int32_t t = clamp(vs.lvl[4], 0, 1000);
    if (t > ta_energy) ta_energy += (t - ta_energy + 3) / 4;
    else ta_energy -= (ta_energy - t + 15) / 16;
    ta_phase += 3u + (uint32_t)ta_energy / 180u;
    if (ta_auto && fm1_ms - ta_since >= 14000u) {
        ta_card = (uint8_t)((ta_card + 1u) % TA_N);
        ta_since = fm1_ms;
    }
}

UI_SMALL static void ta_star(int32_t x, int32_t y, int32_t r, uint16_t col)
{
    uint32_t a;
    int32_t i;
    for (i = -r / 2; i <= r / 2; i++) {
        int32_t w = (r / 2 - (i < 0 ? -i : i)) / 2;
        cv_rect(x - w, y + i, 2 * w + 1, 1, col);
    }
    for (a = 0; a < 1024u; a += 128u) {
        int32_t l = (a & 128u) ? r / 2 : r;
        cv_line(x, y, x + icos(a) * l / 32768, y + isin(a) * l / 32768, col);
    }
    vis_ellipse(x, y, 2, 2, TA_CREAM);
}

UI_SMALL static void ta_arm(int32_t x, int32_t y, int32_t ex, int32_t ey,
                            int32_t hx, int32_t hy)
{
    int32_t k;
    for (k = -2; k <= 2; k++) {
        cv_line(x + k, y, ex + k, ey, TA_SKIN);
        cv_line(ex + k, ey, hx + k, hy, TA_SKIN);
    }
    vis_ellipse(hx, hy, 3, 3, TA_CREAM);
}

/* Graceful two-tone robes, head and hair. Same body with two distinct poses. */
UI_SMALL static void ta_figure(int32_t x, int32_t y, int32_t dance)
{
    int32_t i, w, dx;
    uint16_t robe = dance ? RGB(165, 75, 100) : RGB(105, 110, 170);
    vis_ellipse(x, y + 6, 14, 18, RGB(69, 34, 44));
    vis_ellipse(x + 1, y, 10, 8, RGB(97, 48, 38));
    vis_ellipse(x, y + 6, 9, 12, TA_SKIN);
    cv_rect(x - 3, y + 15, 7, 10, TA_SKIN);
    cv_line(x - 6, y + 6, x - 2, y + 7, TA_INK);
    cv_line(x + 2, y + 7, x + 6, y + 6, TA_INK);
    cv_pset(x, y + 11, TA_CLAY);
    cv_pset(x, y + 1, TA_GOLD);
    for (i = 0; i < 49; i++) {
        w = i < 10 ? 9 + i / 2 : i < 23 ? 14 - (i - 10) / 2 : 8 + (i - 23) / 2;
        dx = dance ? isin((uint32_t)i * 10u) / 4096 : -i / 4;
        cv_rect(x + dx - w, y + 22 + i, 2 * w + 1, 1, TA_INK);
        cv_rect(x + dx - w + 1, y + 22 + i, 2 * w - 1, 1, robe);
        cv_rect(x + dx - w / 2, y + 22 + i, w / 2 + 1, 1, mix565(robe, TA_CREAM, 92));
    }
    if (dance) {
        ta_arm(x - 12, y + 27, x - 29, y + 14, x - 39, y - 1);
        ta_arm(x + 12, y + 27, x + 30, y + 12, x + 39, y - 3);
        ta_arm(x + 6, y + 68, x + 12, y + 86, x - 5, y + 91);
        ta_arm(x - 4, y + 68, x - 15, y + 83, x - 22, y + 97);
    } else {
        ta_arm(x - 12, y + 27, x - 29, y + 44, x - 36, y + 50);
        ta_arm(x + 12, y + 27, x + 26, y + 44, x + 38, y + 50);
        vis_ellipse(x - 15, y + 68, 25, 9, robe);
        vis_ellipse(x + 10, y + 68, 14, 8, TA_SKIN);
    }
}

UI_SMALL static void ta_flower(int32_t x, int32_t y, int32_t r)
{
    uint32_t a;
    cv_line(x, y, x - 3, 195, TA_LEAF);
    ku_petal(x - 1, y + 12, 100u, 13, 4, TA_LEAF, TA_GOLD);
    for (a = 0; a < 1024u; a += 128u)
        vis_ellipse(x + icos(a) * r / 32768, y + isin(a) * r / 32768, 4, 4, TA_GOLD);
    vis_ellipse(x, y, r - 1, r - 1, RGB(107, 48, 32));
    cv_pset(x, y, TA_CREAM);
}

UI_SMALL static void gaia_tarot_draw(void)
{
    static const char *const names[TA_N] = {"THE STAR", "THE WORLD", "THE SUN"};
    static const char *const nums[TA_N] = {"XVII", "XXI", "XIX"};
    static const uint16_t sky[TA_N] = {RGB(33, 39, 88), RGB(23, 65, 48), RGB(193, 79, 35)};
    int32_t i, x, y, k, r, b = isin(ta_phase * 2u) * (2 + ta_energy / 350) / 32768;
    uint16_t bg = sky[ta_card], light = mix565(TA_GOLD, TA_CREAM, 80 + ta_energy / 7);

    /* Gold-edged, full-size card. Both canvas bands use world coordinates. */
    for (y = 22; y < 202; y += 4) {
        int32_t g = 160 - (y > 95 ? y - 95 : 95 - y);
        cv_rect(15, y, 210, 4, mix565(TA_INK, bg, clamp(g + 65, 0, 256)));
    }
    for (i = 0; i < 24; i++) {
        x = 23 + (i * 67) % 194; y = 27 + (i * 43) % 132;
        cv_pset(x, y, mix565(bg, TA_CREAM, 90 + (isin(ta_phase + i * 83u) + 32768) / 1024 + ta_energy / 12));
    }
    if (ta_card == 0) {
        /* Eight stars, a reflective lake, and the two streams of water. */
        ta_star(120, 57, 22 + ta_energy / 200, light);
        for (i = 0; i < 7; i++) {
            uint32_t a = 512u + i * 1024u / 7u;
            ta_star(120 + icos(a) * 81 / 32768, 61 + isin(a) * 27 / 32768, 5 + (i & 1), light);
        }
        for (x = 16; x < 224; x++) {
            y = 134 + isin(x * 17u) / 2800 + isin(x * 43u) / 7000;
            cv_rect(x, y, 1, 201 - y, RGB(41, 60, 76));
            y = 153 + isin(x * 9u + 300u) / 3300;
            cv_rect(x, y, 1, 201 - y, RGB(31, 81, 79));
        }
        for (i = 0; i < 12; i++) {
            x = 23 + (i * 37) % 180;
            y = 164 + (i * 11) % 35;
            cv_line(x, y, x + 8 + (isin(ta_phase + i * 97u) + 32768) / 4096, y, TA_WATER);
        }
        ta_figure(120, 93 + b, 0);
        for (k = -1; k <= 1; k += 2) {
            x = 120 + k * 38; y = 144 + b;
            vis_ellipse(x, y, 10, 7, TA_CLAY);
            cv_line(x + k * 4, y + 3, x + k * 12, y + 6, TA_GOLD);
            for (i = 0; i < 35; i += 3) {
                int32_t d = k * (i / 3 + 10);
                cv_line(x + d, y + 5 + i, x + d + k * 2, y + 7 + i,
                    mix565(TA_WATER, TA_CREAM, 80 + ta_energy / 7));
            }
        }
    } else if (ta_card == 1) {
        /* The World: living oval wreath, orbiting lights, floating dancer. */
        for (i = 0; i < 20; i++) {
            uint32_t a = i * 1024u / 20u, next = (i + 1) * 1024u / 20u;
            cv_line(120 + icos(a) * 68 / 32768, 113 + isin(a) * 78 / 32768,
                    120 + icos(next) * 68 / 32768, 113 + isin(next) * 78 / 32768, TA_LEAF);
        }
        for (i = 0; i < 20; i++) {
            uint32_t a = i * 1024u / 20u;
            x = 120 + icos(a) * 68 / 32768;
            y = 113 + isin(a) * 78 / 32768;
            ku_petal(x, y, a + 170u, 23, 7, RGB(49, 104, 48), TA_LEAF);
            if (!(i & 1)) vis_ellipse(x, y, 4 + ta_energy / 350, 4, light);
        }
        for (i = 0; i < 4; i++) {
            uint32_t a = ta_phase + i * 256u;
            x = 120 + icos(a) * 56 / 32768;
            y = 112 + isin(a) * 67 / 32768;
            ta_star(x, y, 5, light);
        }
        ku_ring(120, 105, 44 + ta_energy / 170, mix565(bg, TA_GOLD, 130));
        ta_figure(120, 61 + b, 1);
        cv_line(75, 166, 94, 176, TA_CLAY);
        cv_line(94, 176, 139, 169, TA_CLAY);
        cv_line(139, 169, 166, 151, TA_GOLD);
    } else {
        /* The Sun: Flower Child third eye, soft radiance and sunflower field. */
        r = 37 + ta_energy / 160;
        for (i = 0; i < 16; i++) {
            uint32_t a = i * 64u;
            x = 120 + icos(a) * (r + 3) / 32768;
            y = 88 + isin(a) * (r + 3) / 32768;
            ku_petal(x, y, a + (uint32_t)b, 15 + (i & 1) * 7, 5, TA_GOLD, light);
        }
        vis_ellipse(120, 88, r + 2, r + 2, TA_CLAY);
        vis_ellipse(120, 88, r, r, TA_GOLD);
        vis_ellipse(120, 86, r - 5, r - 5, RGB(248, 192, 81));
        for (k = -1; k <= 1; k += 2) {
            vis_ellipse(120 + 15 * k, 89, 7, 4, TA_CREAM);
            vis_ellipse(120 + 15 * k, 89, 3, 4, TA_INK);
        }
        vis_ellipse(120, 70, 11, 5, TA_CREAM);
        vis_ellipse(120, 70, 4, 5, RGB(60, 100, 84));
        cv_line(119, 90, 116, 97, TA_CLAY);
        cv_line(116, 97, 122, 98, TA_CLAY);
        cv_line(107, 104, 114, 110, TA_INK);
        cv_line(114, 110, 126, 110, TA_INK);
        cv_line(126, 110, 133, 104, TA_INK);
        for (x = 16; x < 224; x++) {
            y = 150 + isin(x * 10u) / 3100;
            cv_rect(x, y, 1, 201 - y, RGB(103, 112, 49));
            y = 177 + isin(x * 14u + 300u) / 6000;
            cv_rect(x, y, 1, 201 - y, RGB(46, 80, 37));
        }
        for (i = 0; i < 7; i++)
            ta_flower(32 + i * 29 + isin(ta_phase + i * 105u) / 8192,
                      167 + (i & 1) * 13, 6 + ta_energy / 350);
    }
    /* Mask the illustration at the border and leave room for the labels. */
    cv_rect(0, 0, 15, 240, TA_INK);
    cv_rect(225, 0, 15, 240, TA_INK);
    cv_rect(15, 0, 210, 22, TA_INK);
    cv_rect(15, 202, 210, 38, TA_INK);
    cv_rect(12, 20, 216, 1, TA_GOLD);
    cv_rect(12, 202, 216, 1, TA_GOLD);
    cv_rect(12, 20, 1, 183, TA_GOLD);
    cv_rect(227, 20, 1, 183, TA_GOLD);
    for (k = -1; k <= 1; k += 2) {
        x = 120 + k * 99;
        ta_star(x, 30, 5, TA_GOLD);
        ta_star(x, 193, 5, TA_GOLD);
    }
    cv_text(120 - text_w(&FONT_S, nums[ta_card]) / 2, 2, &FONT_S, nums[ta_card], light);
    cv_text(120 - text_w(&FONT_S, names[ta_card]) / 2, 207, &FONT_S, names[ta_card], TA_CREAM);
    cv_text(4, 223, &FONT_S, "K1 CARD", TA_GOLD);
    cv_text(236 - text_w(&FONT_S, "K2 AUTO"), 223, &FONT_S, "K2 AUTO", ta_auto ? TA_LEAF : TA_GOLD);
}
#undef TA_INK
#undef TA_GOLD
#undef TA_CREAM
#undef TA_CLAY
#undef TA_LEAF
#undef TA_SKIN
#undef TA_WATER
#endif
