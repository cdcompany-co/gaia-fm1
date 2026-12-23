/* SPDX-License-Identifier: GPL-3.0-only */
/* GAIA - HIGHER CONSCIOUSNESS: Sacred Geometry II | CDCompany
 * Original procedural visionary art. No images, heap, or extra framebuffer.
 * Both canvas strips use the same animation state and global coordinates. */
#ifndef GAIA_SACRED_H
#define GAIA_SACRED_H

static uint32_t sacred_phase;
static int32_t sacred_energy;

#define SG_DARK RGB(49, 5, 24)
#define SG_RED  RGB(204, 29, 35)
#define SG_GOLD RGB(255, 174, 48)
#define SG_BLUE RGB(25, 48, 132)
#define SG_CYAN RGB(86, 194, 255)
#define SG_LITE RGB(255, 233, 177)

UI_SMALL static void gaia_sacred_update(void)
{
    int32_t target = clamp(vs.lvl[4], 0, 1000);
    if (target > sacred_energy)
        sacred_energy += (target - sacred_energy + 3) / 4;
    else
        sacred_energy -= (sacred_energy - target + 11) / 12;
    sacred_phase += 2u + (uint32_t)sacred_energy / 180u;
}

/* Cull complete motifs outside the current strip before doing any raster work. */
UI_SMALL static int sacred_visible(int32_t x, int32_t y, int32_t r)
{
    y += cv_oy;
    return x + r >= 0 && x - r < 240 && y + r >= 0 && y - r < (int32_t)cv_h;
}

/* Filled almond, with contrasting iris and slit pupil. All sizes are small. */
UI_SMALL static void sacred_eye(int32_t x, int32_t y, int32_t w, int32_t h,
                               int32_t pulse, uint16_t lid)
{
    int32_t j;
    if (h < 2 || w < 3 || !sacred_visible(x, y, w + 2)) return;
    for (j = -h; j <= h; j++) {
        int32_t d = j < 0 ? -j : j;
        int32_t a = w - w * d * d / (h * h);
        cv_rect(x - a, y + j, a * 2 + 1, 1, lid);
        if (a > 2 && d < h - 1)
            cv_rect(x - a + 2, y + j, a * 2 - 3, 1, SG_LITE);
    }
    vis_ellipse(x, y, h - 1, h - 1, SG_BLUE);
    vis_ellipse(x, y, h / 2, h - 1, mix565(RGB(24, 165, 108), SG_CYAN, pulse));
    cv_rect(x, y - h / 2, 1 + h / 4, h + 1, SG_DARK);
    cv_pset(x - 1, y - h / 2, SG_LITE);
}

/* A tiny galaxy: solid blue core and a rotating spiral of luminous beads.
 * Each motif is reused at several scales to imply an endless lattice. */
UI_SMALL static void sacred_galaxy(int32_t x, int32_t y, int32_t r, uint32_t a,
                                  uint16_t rim, int32_t glow)
{
    int32_t i, px = 0, py = 0;
    uint16_t c = mix565(SG_CYAN, SG_LITE, glow);
    if (r < 3 || !sacred_visible(x, y, r + 2)) return;
    vis_ellipse(x, y, r, r, rim);
    vis_ellipse(x, y, r - 2, r - 2,
                mix565(SG_BLUE, RGB(12, 125, 155), (isin(a) + 32768) / 512));
    for (i = 1; i <= 12; i++) {
        int32_t d = (r - 2) * i / 12;
        uint32_t p = a + (uint32_t)i * 96u;
        int32_t dx = icos(p) * d / 32768, dy = isin(p) * d / 32768;
        cv_line(x + px, y + py, x + dx, y + dy, c);
        cv_line(x - px, y - py, x - dx, y - dy, SG_CYAN);
        px = dx; py = dy;
    }
    cv_pset(x, y, SG_LITE);
}

/* A sculpted mask, composed of horizontal filled facets rather than wireframes.
 * Same silhouette is reused in the distant beings. r is the half-height. */
UI_SMALL static void sacred_mask(int32_t x, int32_t y, int32_t r,
                                uint16_t skin, int32_t glow, int32_t detail)
{
    static const uint8_t profile[9] = {5, 22, 27, 25, 24, 23, 17, 12, 3};
    int32_t j, k, w, h, n, eye = r / 7;
    uint16_t edge = mix565(SG_DARK, skin, 168);
    uint16_t light = mix565(skin, SG_GOLD, 75 + glow / 4);
    if (!sacred_visible(x, y, r + 2)) return;
    for (j = -r; j < r; j++) {
        n = (j + r) * 128 / (2 * r);
        k = n >> 4;
        w = (profile[k] * (16 - (n & 15)) + profile[k + 1] * (n & 15)) * r / 512;
        cv_rect(x - w, y + j, 2 * w + 1, 1, SG_DARK);
        if (w > 2) cv_rect(x - w + 2, y + j, 2 * w - 3, 1, edge);
        w = w * 3 / 4;
        cv_rect(x - w, y + j, 2 * w + 1, 1, skin);
        h = w * (4 + isin((uint32_t)(j + r) * 1024u / (uint32_t)(r * 2)) / 8192) / 16;
        cv_rect(x - h, y + j, 2 * h + 1, 1, light);
    }
    /* Curving cheek and brow contours, mirrored around the central axis. */
    for (k = -1; k <= 1; k += 2) {
        cv_line(x + k * r / 7, y - r / 3, x + k * r / 2, y - r / 2, SG_DARK);
        cv_line(x + k * r / 2, y - r / 2, x + k * r * 2 / 3, y - r / 3, SG_GOLD);
        cv_line(x + k * r * 2 / 3, y + r / 9, x + k * r / 2, y + r / 3, SG_GOLD);
        cv_line(x + k * r / 2, y + r / 3, x + k * r / 5, y + r / 2, SG_DARK);
        sacred_eye(x + k * r / 3, y - r / 5, r / 4, eye, glow, SG_DARK);
        if (detail) {
            sacred_eye(x + k * r / 2, y + r / 6, r / 9, r / 18, glow, SG_GOLD);
            sacred_galaxy(x + k * r / 3, y + r / 3, r / 10,
                          sacred_phase * 2u, SG_DARK, glow);
        }
    }
    /* A third eye and a narrow illuminated nose ridge. */
    sacred_eye(x, y - r * 2 / 3, r / 4, eye, glow, SG_GOLD);
    cv_line(x, y - r / 8, x - r / 9, y + r / 4, SG_DARK);
    cv_line(x, y - r / 8, x + r / 9, y + r / 4, SG_GOLD);
    cv_line(x - r / 9, y + r / 4, x + r / 9, y + r / 4, SG_DARK);
    h = r / 2;
    vis_ellipse(x, y + h, r / 5, r / 12, SG_DARK);
    cv_line(x - r / 6, y + h, x + r / 6, y + h, SG_GOLD);
    if (detail) sacred_eye(x, y + r * 3 / 4, r / 10, r / 18, glow, SG_DARK);
}

UI_SMALL static void gaia_sacred_draw(void)
{
    uint32_t phase = sacred_phase;
    int32_t row, col, x, y, r, k;
    int32_t breathe = isin(phase * 2u) * (2 + sacred_energy / 180) / 32768;
    int32_t glow = clamp(sacred_energy / 5 + vs.kick / 5, 0, 256);
    int32_t beat = vs.kick / 32;
    /* Warm rolling bands; a subtle gold wave travels through the crimson field. */
    for (y = -cv_oy; y < -cv_oy + (int32_t)cv_h; y += 4) {
        int32_t wave = (isin(phase * 2u + (uint32_t)y * 15u) + 32768) / 512;
        cv_rect(0, y, 240, 4, mix565(SG_DARK, SG_RED, 100 + wave + glow / 4));
    }
    /* Staggered lattice, mirrored left/right. A crown of repeating galaxies
     * fills the screen, with a slow travelling wave and track-onset highlights. */
    for (row = 0; row < 10; row++) {
        y = 6 + row * 25;
        for (col = 0; col < 5; col++) {
            int32_t d = col * 24 + ((row & 1) ? 12 : 0);
            uint32_t a = phase * 2u + (uint32_t)(row * 67 + col * 113);
            int32_t lift = isin(a) * (2 + beat / 2) / 32768;
            int32_t flare = (vs.flash[(row + col) & 3] * 12) + glow / 3;
            uint16_t rim = mix565(SG_RED, SG_GOLD, 55 + flare / 2 + (isin(a) + 32768) / 1024);
            r = 8 + (isin(a + 256u) + 32768) / 32768 + beat / 3;
            for (k = -1; k <= 1; k += 2) {
                if (!d && k > 0) continue;
                x = 120 + k * d;
                sacred_galaxy(x, y + lift, r, k < 0 ? a : 0u - a, rim, glow);
                sacred_eye(x + k * 11, y + 12, 5, 3, glow, rim);
            }
        }
    }
    /* Echoes recede into the lattice. The central being stays stationary in
     * composition; musical activity changes its breathing, not its position. */
    for (k = -1; k <= 1; k += 2) {
        sacred_mask(120 + k * 91, 115, 30 + breathe / 2, RGB(225, 107, 30), glow, 0);
        sacred_mask(120 + k * 65, 133, 40 + breathe / 2, RGB(241, 78, 32), glow, 0);
    }
    /* Radiant crown, layered above the head: overlapping organic petals. */
    for (k = 0; k < 11; k++) {
        uint32_t a = 540u + (uint32_t)k * 47u;
        int32_t d = 73 + breathe;
        x = 120 + icos(a) * d / 32768;
        y = 104 + isin(a) * d / 32768;
        if (sacred_visible(x, y, 18)) {
            vis_ellipse(x, y, 12, 17, SG_DARK);
            vis_ellipse(x, y, 10, 15, SG_GOLD);
            sacred_galaxy(x, y, 8 + beat / 4, phase * 3u + (uint32_t)k * 57u, SG_RED, glow);
        }
    }
    sacred_mask(120, 143, 57 + breathe, SG_RED, glow, 1);
    /* Lower mandala / throat, echoing the third eye. */
    for (k = 0; k < 8; k++) {
        uint32_t a = (uint32_t)k * 128u + phase;
        x = 120 + icos(a) * (19 + beat) / 32768;
        y = 224 + isin(a) * 12 / 32768;
        sacred_galaxy(x, y, 7, a, SG_GOLD, glow);
    }
    sacred_eye(120, 224, 13, 6, glow, SG_GOLD);
}

#undef SG_DARK
#undef SG_RED
#undef SG_GOLD
#undef SG_BLUE
#undef SG_CYAN
#undef SG_LITE
#endif
