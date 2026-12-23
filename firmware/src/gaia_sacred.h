/* SPDX-License-Identifier: GPL-3.0-only */
/* GAIA - HIGHER CONSCIOUSNESS: Sacred Geometry | CDCompany
 * An animated hyperspace of recursive portals and geometric beings.
 * No bitmap, heap, or audio-thread work. Draw both 120-row bands using a
 * single animation state; all geometry is in global screen coordinates. */
#ifndef GAIA_SACRED_H
#define GAIA_SACRED_H

static uint32_t sacred_phase;
static int32_t sacred_energy;

static const uint16_t SACRED_COL[8] = {
    RGB(255, 43, 160), RGB(134, 54, 255), RGB(60, 124, 255),
    RGB(35, 245, 236), RGB(109, 255, 58), RGB(255, 212, 42),
    RGB(255, 100, 38), RGB(255, 107, 215)
};

UI_SMALL static void gaia_sacred_update(void)
{
    int32_t target = clamp(vs.lvl[4], 0, 1000);
    if (target > sacred_energy)
        sacred_energy += (target - sacred_energy + 3) / 4;
    else
        sacred_energy -= (sacred_energy - target + 11) / 12;
    sacred_phase += 2u + (uint32_t)sacred_energy / 150u;
}

UI_SMALL static uint16_t sacred_color(uint32_t a, int32_t glow)
{
    uint32_t k = (a >> 7) & 7u;
    uint16_t c = mix565(SACRED_COL[k], SACRED_COL[(k + 1u) & 7u],
                       (int32_t)((a & 127u) * 2u));
    return mix565(RGB(13, 4, 37), c, clamp(glow, 0, 256));
}

/* A twisting twelve-sided portal, corrugated into alternating radii. */
UI_SMALL static void sacred_portal(int32_t cx, int32_t cy, int32_t radius,
                                  uint32_t rot, uint32_t hue, int32_t glow)
{
    uint32_t k;
    int32_t px = 0, py = 0, fx = 0, fy = 0;
    for (k = 0; k < 12u; k++) {
        uint32_t a = rot + k * 1024u / 12u;
        int32_t r = radius + ((k & 1u) ? radius / 5 : -radius / 12);
        int32_t x = cx + icos(a) * r / 32768;
        int32_t y = cy + isin(a) * r / 32768;
        uint16_t col = sacred_color(hue + k * 83u, glow);
        if (k) cv_line(px, py, x, y, col);
        else { fx = x; fy = y; }
        if (!(k & 1u)) {
            int32_t ix = cx + icos(a + 100u) * (radius / 2) / 32768;
            int32_t iy = cy + isin(a + 100u) * (radius / 2) / 32768;
            cv_line(x, y, ix, iy, sacred_color(hue + k * 83u + 190u, glow / 2));
        }
        px = x; py = y;
    }
    cv_line(px, py, fx, fy, sacred_color(hue + 920u, glow));
}

/* A folded eye: angular colored lids, a small elliptical iris, bright pupil. */
UI_SMALL static void sacred_eye(int32_t x, int32_t y, int32_t w, int32_t h,
                               uint32_t hue, int32_t pulse)
{
    uint16_t outer = sacred_color(hue, 220);
    uint16_t inner = sacred_color(hue + 260u, 255);
    cv_line(x - w, y, x - w / 2, y - h, outer);
    cv_line(x - w / 2, y - h, x + w / 2, y - h, outer);
    cv_line(x + w / 2, y - h, x + w, y, outer);
    cv_line(x + w, y, x + w / 2, y + h, inner);
    cv_line(x + w / 2, y + h, x - w / 2, y + h, inner);
    cv_line(x - w / 2, y + h, x - w, y, inner);
    vis_ellipse(x, y, h / 2 + 1, h - 1, inner);
    vis_ellipse(x, y, 1 + pulse / 400, h / 2, RGB(14, 3, 35));
    cv_pset(x - 1, y - 1, RGB(252, 246, 184));
}

/* Geometric masks form from the same angular lattice as the portals.
 * The sign mirrors the two side entities around the central eye. */
UI_SMALL static void sacred_being(int32_t x, int32_t y, int32_t sign,
                                 uint32_t hue, int32_t activity)
{
    int32_t i, flex = isin(sacred_phase * 3u + hue) * (2 + activity / 180) / 32768;
    for (i = 0; i < 3; i++) {
        int32_t w = 29 - i * 7, h = 39 - i * 9;
        uint16_t c = sacred_color(hue + (uint32_t)i * 175u, 238 - i * 30);
        /* Tall faceted crown and chin, with folding cheek planes. */
        cv_line(x, y - h, x + sign * w, y - 13 + flex, c);
        cv_line(x + sign * w, y - 13 + flex, x + sign * (w - 2), y + 13, c);
        cv_line(x + sign * (w - 2), y + 13, x, y + h, c);
        cv_line(x, y + h, x - sign * w, y + 8, c);
        cv_line(x - sign * w, y + 8, x - sign * (w - 6), y - 16 - flex, c);
        cv_line(x - sign * (w - 6), y - 16 - flex, x, y - h, c);
        cv_line(x + sign * w, y - 13 + flex, x, y + h / 2, c);
        cv_line(x - sign * w, y + 8, x, y - h / 2, c);
    }
    sacred_eye(x, y - 5, 16, 6, hue + 250u, activity);
    sacred_eye(x + sign * 12, y + 13, 8, 4, hue + 500u, activity);
    sacred_eye(x - sign * 10, y - 20, 7, 3, hue + 760u, activity);
    for (i = 0; i < 4; i++) {
        int32_t d = 4 + i * 5;
        uint16_t c = sacred_color(hue + (uint32_t)i * 180u, 210);
        cv_line(x, y + 40, x + sign * d, y + 50 + i * 2, c);
        cv_line(x + sign * d, y + 50 + i * 2, x + sign * (d + 16), y + 62, c);
    }
}

UI_SMALL static void gaia_sacred_draw(void)
{
    uint32_t k, j, phase = sacred_phase, hue = phase * 3u;
    int32_t breath = isin(phase * 2u) * (5 + sacred_energy / 90) / 32768;
    int32_t kick = vs.kick / 24;
    /* Distant star lattice: mirrored pixel constellations, never random per band. */
    for (k = 0; k < 20u; k++) {
        uint32_t a = k * 313u + 71u;
        int32_t x = 7 + (int32_t)(a % 110u);
        int32_t y = 9 + (int32_t)((a * 37u) % 108u);
        uint16_t col = sacred_color(hue + a, 100 + (int32_t)(k % 4u) * 35);
        cv_pset(x, y, col); cv_pset(239 - x, y, col);
        cv_pset(x, 239 - y, col); cv_pset(239 - x, 239 - y, col);
        if (!(k % 5u)) {
            cv_line(x - 1, y, x + 1, y, col);
            cv_line(x, y - 1, x, y + 1, col);
        }
    }
    /* Seven levels of twisting hyperspace converge on the central iris. */
    for (j = 0; j < 7u; j++) {
        int32_t r = 110 - (int32_t)j * 14 + breath + kick * (7 - (int32_t)j) / 7;
        uint32_t rot = phase * ((j & 1u) ? 2u : 1u) + j * 93u;
        if (j & 1u) rot = 0u - rot;
        sacred_portal(120, 120, clamp(r, 8, 130), rot,
                      hue + j * 147u, 120 + (int32_t)j * 20);
    }
    /* Four orbiting miniature fractal gates, bent by the individual tracks. */
    for (k = 0; k < 4u; k++) {
        uint32_t a = phase + k * 256u + 128u;
        int32_t r = 82 + breath / 2;
        int32_t x = 120 + icos(a) * r / 32768;
        int32_t y = 120 + isin(a) * r / 32768;
        int32_t sz = 13 + vs.lvl[k] / 85;
        sacred_portal(x, y, sz, 0u - phase * 2u + k * 128u,
                      hue + k * 255u, 170 + vs.flash[k] * 10);
        sacred_portal(x, y, sz / 2, phase * 3u, hue + k * 255u + 300u, 245);
    }
    /* The two masks breathe on either side of a central third eye. */
    sacred_being(49 + breath / 2, 115, -1, hue + 70u, vs.lvl[0]);
    sacred_being(191 - breath / 2, 115, 1, hue + 540u, vs.lvl[1]);
    sacred_portal(120, 120, 37 + breath / 2, phase * 2u, hue + 80u, 250);
    sacred_portal(120, 120, 27 + kick / 2, 0u - phase * 3u, hue + 560u, 245);
    /* Dark eye interior separates it from the moving lattice. */
    vis_ellipse(120, 120, 24, 12, RGB(20, 5, 45));
    sacred_eye(120, 120, 29, 12, hue + 370u, sacred_energy);
    sacred_eye(120, 87, 13, 6, hue + 700u, vs.lvl[2]);
    sacred_eye(120, 153, 10, 4, hue + 115u, vs.lvl[3]);
}
#endif
