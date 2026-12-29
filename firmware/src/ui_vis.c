
/* SPDX-License-Identifier: GPL-3.0-only */
/* GAIA - Visual Mode | CDCompany */
/* Derived from the SLOOP visualizer system. */

#define VIS_N GAIA_VIS_COUNT

static const char *const VIS_NAME[VIS_N] = {
    "LIVING EARTH", "SACRED GEOMETRY", "KUNDALINI", "TAROT"
};

/* Shared musical activity */
static struct {
    int16_t lvl[5];
    uint8_t flash[4], kick;
} vs;

static int vis_shown(void)
{
    return vis_on && !ui.home && !ui.menu &&
           cur_page()->scope == SC_TRK;
}

static uint32_t ta_since;

static void vis_open(void)
{
    if (vis_style >= VIS_N) vis_style = 0;
    vis_on = 1;
    ta_since = fm1_ms;
    vis_name_t = 30;
    ui.force = 1;
}

/* Shared animation mathematics */
static int32_t isin(uint32_t a)
{
    return SINE[a & 1023u];
}

static int32_t icos(uint32_t a)
{
    return SINE[(a + 256u) & 1023u];
}

/* Color interpolation */
static uint16_t mix565(uint16_t a, uint16_t b,
                       int32_t k)
{
    int32_t r = (a >> 11) +
        ((((b >> 11) - (a >> 11)) * k) >> 8);

    int32_t g = ((a >> 5) & 63) +
        (((((b >> 5) & 63) -
        ((a >> 5) & 63)) * k) >> 8);

    int32_t bl = (a & 31) +
        ((((b & 31) - (a & 31)) * k) >> 8);

    return (uint16_t)(r << 11 | g << 5 | bl);
}

/* Convert audio peaks to activity levels */
static int32_t vis_lvl(int32_t a)
{
    int32_t lg = 0, v;

    if (a < 0)
        a = -a;

    if (a < 16)
        return 0;

    while ((a >> lg) > 1)
        lg++;

    v = lg * 8 + (((a << 3) >> lg) & 7);

    return clamp((v - 56) * 1000 / 64,
                 0, 1000);
}

/* Filled ellipse */
static void vis_ellipse(int32_t cx, int32_t cy,
                        int32_t rx, int32_t ry,
                        uint16_t c)
{
    int32_t y;

    if (rx < 1 || ry < 1)
        return;

    for (y = -ry; y <= ry; y++) {
        int32_t w = 0;

        while (w <= rx &&
               (w * w) * (ry * ry) +
               (y * y) * (rx * rx) <=
               (rx * rx) * (ry * ry))
            w++;

        if (w)
            cv_rect(cx - w + 1, cy + y,
                    2 * w - 1, 1, c);
    }
}

/* Musical activity analysis */
static void vis_update(void)
{
    uint32_t i, w, hit;
    int32_t pk[4], mpk = 0;

    w = scope_w;

    for (i = 0; i < SCOPE_N; i++) {
        int32_t s =
            scope_buf[(w + i) & (SCOPE_N - 1u)];

        if (s < 0)
            s = -s;

        if (s > mpk)
            mpk = s;
    }

    fm1_irq_off();

    for (i = 0; i < NPART; i++) {
        pk[i] = trk[i].peak;
        trk[i].peak = 0;
    }

    pk[3] = drums.peak;
    drums.peak = 0;

    hit = vis_hit;
    vis_hit = 0;

    if (vis_kick_hit) {
        vis_kick_hit = 0;
        vs.kick = 255;
    }

    fm1_irq_on();

    for (i = 0; i < 4u; i++) {
        int32_t v =
            trk_level(i) && !trk[i].p[P_MUTE]
            ? vis_lvl(pk[i]) : 0;

        vs.lvl[i] = (int16_t)v;

        if ((hit >> i) & 1u)
            vs.flash[i] = 8;
        else if (vs.flash[i])
            vs.flash[i]--;
    }

    vs.lvl[4] = (int16_t)vis_lvl(mpk);

    vs.kick = (uint8_t)(
        vs.kick > 20 ? vs.kick - 20 : 0);
}

#include "gaia_living.h"
#include "gaia_sacred.h"
#include "gaia_kundalini.h"
#include "gaia_tarot.h"

/* GAIA - HIGHER CONSCIOUSNESS, the full-screen visualizer collection */
static void vis_draw(void)
{
    uint32_t pass;

    if (!vis_shown_last || ui.force) {
        vis_shown_last = 1;
        lcd_fill(0, 0, 240, 240, C_BLACK);
    } else if (ui.frame & 1u) {
        return;
    }

    vis_update();
    if (vis_style == 3u) gaia_tarot_update();
    else if (vis_style == 2u) gaia_kundalini_update();
    else if (vis_style == 1u) gaia_sacred_update();
    else gaia_living_update();

    for (pass = 0; pass < 2u; pass++) {
        cv_begin(240, 120, vis_style == 1u ? RGB(9, 3, 22) : C_BLACK);
        cv_oy = -(int32_t)(pass * 120u);

        if (vis_style == 3u) gaia_tarot_draw();
        else if (vis_style == 2u) gaia_kundalini_draw();
        else if (vis_style == 1u) gaia_sacred_draw();
        else gaia_living_draw();

        if (!pass && (vis_name_t || ui.msg_t)) {
            const char *s = ui.msg_t
                ? ui.msg : VIS_NAME[vis_style];

            cv_rect(0, 0, 240, 20, C_BLACK);

            cv_text(
                120 - text_w(&FONT_S, s) / 2,
                2, &FONT_S, s, C_WHITE);

            if (!ui.msg_t) {
                char b[12];
                fmt_int(b, vis_style + 1);
                str_cpy(b + str_len(b), "/", 2);
                fmt_int(b + str_len(b), VIS_N);
                cv_text(4, 2, &FONT_S, b, C_DIM);
            }
        }

        cv_oy = 0;
        cv_blit(0, pass * 120u);
    }

    if (vis_name_t)
        vis_name_t--;
}

/* SELECT cycles in either direction; the standard settings word keeps the style. */
static void vis_select(int32_t s)
{
    int32_t next = (int32_t)vis_style + s % (int32_t)VIS_N;
    if (next < 0) next += VIS_N;
    vis_style = (uint8_t)(next % (int32_t)VIS_N);
    if (vis_style == 3u) ta_since = fm1_ms;
    vis_name_t = 30;
    ui.force = 1;
}
