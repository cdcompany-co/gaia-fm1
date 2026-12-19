
/* SPDX-License-Identifier: GPL-3.0-only */
/* GAIA - LIVING EARTH | CDCompany */

#ifndef GAIA_LIVING_H
#define GAIA_LIVING_H

static int32_t gaia_energy = 0;
static uint32_t gaia_phase = 0;

/* Smooth musical activity */
static void gaia_living_update(void)
{
    int32_t target = vs.lvl[4];

    if (song.playing && target < 180)
        target = 180;

    if (target > gaia_energy)
        gaia_energy += (target - gaia_energy + 3) / 4;
    else
        gaia_energy -= (gaia_energy - target + 15) / 16;

    gaia_phase += 3u + (uint32_t)gaia_energy / 160u;
}

/* Organic movement */
static int32_t gaia_sway(uint32_t offset)
{
    int32_t amp = 2 + gaia_energy / 180;
    return isin(gaia_phase + offset) * amp / 32768;
}

/* Leaves */
static void gaia_leaf(int32_t x, int32_t y,
                      int32_t side)
{
    cv_line(x, y, x + side * 6, y - 5,
            RGB(80, 112, 80));

    vis_ellipse(x + side * 5, y - 4,
                4, 2, RGB(135, 169, 107));
}

/* Curling vines */
static void gaia_vine(int32_t x, int32_t side)
{
    int32_t y, px = x, py = 238;

    for (y = 238; y >= 24; y -= 4) {
        int32_t nx = x +
            isin((uint32_t)y * 9u + gaia_phase)
            * (4 + gaia_energy / 220) / 32768;

        cv_line(px, py, nx, y, RGB(80, 112, 80));

        if (y % 24 == 2)
            gaia_leaf(nx, y, side);

        px = nx;
        py = y;
    }
}

/* Mushrooms */
static void gaia_mushroom(int32_t x, int32_t y,
                          uint32_t offset)
{
    int32_t s = gaia_sway(offset);

    cv_line(x, y, x + s, y - 11,
            RGB(241, 223, 181));

    cv_line(x + 1, y, x + s + 1, y - 11,
            RGB(241, 223, 181));

    vis_ellipse(x + s, y - 12, 8, 5,
                RGB(233, 157, 187));

    cv_pset(x + s - 3, y - 13,
            RGB(241, 223, 181));

    cv_pset(x + s + 3, y - 14,
            RGB(241, 223, 181));
}

/* Wildflowers */
static void gaia_flower(int32_t x, int32_t y,
                        uint32_t offset,
                        uint16_t color)
{
    int32_t s = gaia_sway(offset);
    int32_t cx = x + s;
    int32_t cy = y - 20;
    int32_t r = 4 + gaia_energy / 250;
    uint32_t i;

    cv_line(x, y, cx, cy, RGB(80, 112, 80));

    gaia_leaf(x, y - 6, -1);
    gaia_leaf(x, y - 10, 1);

    for (i = 0; i < 5u; i++) {
        uint32_t a = i * 1024u / 5u;

        vis_ellipse(
            cx + icos(a) * r / 32768,
            cy + isin(a) * r / 32768,
            3, 3, color);
    }

    vis_ellipse(cx, cy, 2, 2,
                RGB(245, 198, 92));
}

/* Fireflies */
static void gaia_fireflies(void)
{
    uint32_t i;

    if (gaia_energy < 30)
        return;

    for (i = 0; i < 7u; i++) {
        uint32_t a = gaia_phase + i * 147u;

        int32_t x = 120 +
            icos(a + i * 71u) * 90 / 32768;

        int32_t y = 115 +
            isin(a * 2u + i * 91u) * 85 / 32768;

        int32_t glow = gaia_energy *
            (32768 + isin(a * 3u)) / 256000;

        uint16_t c = mix565(
            RGB(0, 0, 0),
            RGB(245, 198, 92),
            glow);

        vis_ellipse(x, y, 1, 1, c);
    }
}

/* Mushroom spores */
static void gaia_spores(void)
{
    uint32_t i;

    if (gaia_energy < 150)
        return;

    for (i = 0; i < 8u; i++) {
        int32_t age =
            (int32_t)((gaia_phase / 2u + i * 11u) % 80u);

        int32_t x = (i & 1u ? 194 : 46) +
            isin(gaia_phase + i * 128u) * 12 / 32768;

        int32_t y = 210 - age;

        cv_pset(x, y, mix565(
            RGB(241, 223, 181),
            RGB(0, 0, 0),
            age * 3));
    }
}

/* Complete ecosystem */
static void gaia_living_draw(void)
{
    gaia_vine(8, 1);
    gaia_vine(231, -1);

    gaia_mushroom(46, 230, 120);
    gaia_mushroom(194, 230, 420);
    gaia_mushroom(64, 236, 720);

    gaia_flower(26, 218, 0,
                RGB(233, 157, 187));

    gaia_flower(91, 232, 180,
                RGB(169, 155, 213));

    gaia_flower(150, 232, 380,
                RGB(131, 197, 221));

    gaia_flower(215, 218, 640,
                RGB(245, 198, 92));

    gaia_spores();
    gaia_fireflies();
}

#endif
