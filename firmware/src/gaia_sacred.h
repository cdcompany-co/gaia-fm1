/* SPDX-License-Identifier: GPL-3.0-only */
/* GAIA - HIGHER CONSCIOUSNESS: Sacred Geometry III | CDCompany
 * Original procedural visionary art. No images, heap, or extra framebuffer.
 * Both canvas strips use the same animation state and global coordinates. */
#ifndef GAIA_SACRED_H
#define GAIA_SACRED_H

static uint32_t sacred_phase;
static int32_t sacred_energy;

#define SG_DARK RGB(28, 2, 18)
#define SG_RED  RGB(187, 16, 34)
#define SG_GOLD RGB(255, 155, 30)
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
    int32_t j, close;
    uint32_t blink = (sacred_phase + (uint32_t)y * 2u) & 511u;
    close = blink < 44u ? (int32_t)blink - 22 : 22;
    if (close < 0) close = -close;
    h = 1 + (h - 1) * close / 22;
    if (h == 1 && w >= 3) {
        cv_line(x - w, y, x + w, y, lid);
        return;
    }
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
    static const uint8_t profile[9] = {4, 21, 29, 28, 26, 24, 19, 13, 2};
    int32_t j, k, w, h, n, f, eye = r / 7;
    uint16_t edge = mix565(SG_DARK, skin, 168);
    uint16_t light = mix565(skin, SG_GOLD, 75 + glow / 4);
    if (!sacred_visible(x, y, r + 2)) return;
    for (j = -r; j < r; j++) {
        n = (j + r) * 128 / (2 * r);
        k = n >> 4;
        f = n & 15;
        f = f * f * (48 - 2 * f) / 256;
        w = (profile[k] * (16 - f) + profile[k + 1] * f) * r / 512;
        cv_rect(x - w, y + j, 2 * w + 1, 1, SG_DARK);
        if (w > 2) cv_rect(x - w + 2, y + j, 2 * w - 3, 1, edge);
        w = w * 7 / 8;
        cv_rect(x - w, y + j, 2 * w + 1, 1, skin);
        h = w * 2 / 3;
        cv_rect(x - h, y + j, 2 * h + 1, 1, mix565(skin, light, 75));
        h = w * (4 + isin((uint32_t)(j + r) * 1024u / (uint32_t)(r * 2)) / 8192) / 16;
        cv_rect(x - h, y + j, 2 * h + 1, 1, light);
    }
    /* Curving cheek and brow contours, mirrored around the central axis. */
    for (k = -1; k <= 1; k += 2) {
        int32_t t, px = 0, py = 0;
        for (t = 0; t <= 12; t++) {
            uint32_t a = 768u + (uint32_t)t * 64u;
            int32_t dx = r / 4 + (icos(a) + 32768) * r / 163840;
            int32_t dy = (t - 6) * r / 11;
            if (t) {
                cv_line(x + k * px, y + py, x + k * dx, y + dy, edge);
                cv_line(x + k * (px + 3), y + py, x + k * (dx + 3), y + dy, light);
            }
            px = dx; py = dy;
        }
        if (detail) {
            for (t = 0; t < 5; t++) {
                uint32_t a = (uint32_t)t * 90u + sacred_phase;
                int32_t dx = r / 3 + isin(a) * r / 196608;
                int32_t dy = -r * 3 / 4 + t * r / 12;
                cv_pset(x + k * dx, y + dy, SG_GOLD);
                cv_pset(x + k * (dx + 2), y + dy + 1, SG_DARK);
            }
        }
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

/* Curved mirrored petal veins, no vertex buffers or recursion. */
UI_SMALL static void sacred_petal(int32_t cx, int32_t cy, int32_t r,
                                 int32_t span, uint32_t a, uint16_t color)
{
    int32_t k, j;
    for (k = -1; k <= 1; k += 2) {
        int32_t px = cx + icos(a) * (r - span) / 32768;
        int32_t py = cy + isin(a) * (r - span) / 32768;
        for (j = 1; j <= 6; j++) {
            int32_t d = r - span + span * j / 3;
            int32_t bend = isin((uint32_t)j * 512u / 6u) * 35 / 32768;
            uint32_t angle = a + (uint32_t)(k * bend);
            int32_t x = cx + icos(angle) * d / 32768;
            int32_t y = cy + isin(angle) * d / 32768;
            cv_line(px, py, x, y, color);
            px = x; py = y;
        }
    }
}

UI_SMALL static void gaia_sacred_draw(void)
{
    static const uint16_t aura[4] = {
        RGB(181, 12, 36), RGB(208, 78, 18), RGB(15, 124, 99), RGB(99, 27, 157)
    };
    uint32_t phase = sacred_phase, hue = (phase >> 10) & 3u;
    uint16_t skin = mix565(aura[hue], aura[(hue + 1u) & 3u], (phase >> 2) & 255u);
    int32_t layer, k, j, x, y, r;
    int32_t breathe = isin(phase * 2u) * (3 + sacred_energy / 160) / 32768;
    int32_t glow = clamp(sacred_energy / 5 + vs.kick / 5, 0, 256);
    int32_t beat = vs.kick / 32;
    uint16_t rim = mix565(skin, SG_GOLD, 135 + glow / 4);
    /* Dark saturated field with a moving wave of warm/cool light. */
    for (y = -cv_oy; y < -cv_oy + (int32_t)cv_h; y += 4) {
        int32_t wave = (isin(phase * 2u + (uint32_t)y * 12u) + 32768) / 512;
        cv_rect(0, y, 240, 4, mix565(SG_DARK, skin, 45 + wave + glow / 4));
    }
    /* Expanding concentric petals, increasingly large at the edges. */
    for (layer = 5; layer >= 0; layer--) {
        int32_t d = 23 + layer * layer * 5 + layer * 6;
        int32_t count = 8 + layer * 2;
        int32_t sz = 4 + layer * 2;
        d += breathe + beat + isin(phase * 2u + (uint32_t)layer * 115u) * 7 / 32768;
        for (j = 0; j < count; j++) {
            uint32_t a = (uint32_t)j * 1024u / (uint32_t)count + 768u;
            int32_t drift = isin(phase + (uint32_t)layer * 113u) * 19 / 32768;
            a += (uint32_t)((layer & 1) ? drift : -drift);
            x = 120 + icos(a) * d / 32768;
            y = 100 + isin(a) * d / 32768;
            /* Conservative radial bound includes the curved petal tips. */
            if (!sacred_visible(x, y, 50 + sz + beat)) continue;
            sacred_petal(120, 100, d, 9 + layer * 3, a,
                         mix565(skin, SG_GOLD, 75 + layer * 22));
            vis_ellipse(x, y, sz + 4, sz + 6, rim);
            sacred_galaxy(x, y, sz, phase * 2u + (uint32_t)j * 83u,
                          SG_DARK, glow);
            if (layer >= 2 && !(j & 1))
                sacred_eye(x + icos(a) * (sz + 8) / 32768,
                           y + isin(a) * (sz + 8) / 32768,
                           sz / 2 + 2, sz / 3 + 1, glow, SG_GOLD);
        }
    }
    /* Recursive echoes move with the pulse, dimming into the surrounding field. */
    for (layer = 2; layer >= 0; layer--) {
        int32_t dist = 59 + layer * 24 + breathe;
        int32_t fade = 75 + layer * 55 + (isin(phase + (uint32_t)layer * 160u) + 32768) / 2048;
        uint16_t echo = mix565(rim, SG_DARK, fade);
        for (k = -1; k <= 1; k += 2)
            sacred_mask(120 + k * dist, 130 - layer * 16 + breathe,
                        39 - layer * 8 + breathe / 2, echo, glow, 0);
    }
    r = 59 + breathe;
    sacred_mask(120, 140, r, skin, glow, 1);
    /* Lower mandala carries the same radial structure as the halo. */
    for (k = 0; k < 8; k++) {
        uint32_t a = (uint32_t)k * 128u + phase;
        x = 120 + icos(a) * (19 + beat) / 32768;
        y = 222 + isin(a) * 12 / 32768;
        sacred_galaxy(x, y, 7, a, rim, glow);
    }
    sacred_eye(120, 222, 13, 6, glow, SG_GOLD);
}

#undef SG_DARK
#undef SG_RED
#undef SG_GOLD
#undef SG_BLUE
#undef SG_CYAN
#undef SG_LITE
#endif
