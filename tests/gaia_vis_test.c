/* SPDX-License-Identifier: GPL-3.0-only */
/* Higher Consciousness: exercise the real framebuffer and settings path. */
#define UI_PAGES_HARNESS_ONLY
#include "ui_pages_test.c"

static uint32_t screen_hash(void)
{
    uint32_t i, h = 2166136261u;
    for (i = 0; i < 240u * 240u; i++) h = (h ^ screen[i]) * 16777619u;
    return h;
}

int main(int argc, char **argv)
{
    uint32_t i, first, before, after, lit, distinct = 0;
    static uint8_t seen[65536];
    outdir = argc > 1 ? argv[1] : "build/host-quick";
    panel = PANEL_DEFAULT;
    layers_init();
    palette_set(0);
    host_tracks_init();
    vis_open();
    vis_name_t = 0;
    vis_style = 0;
    ui.force = 1;
    vis_draw();
    first = screen_hash();
    ppm("gaia-living-earth");
    vis_select(1);
    assert(vis_style == 1u);
    assert(((lights_word() >> 17) & 15u) == 1u);
    lights_from_word(lights_word());
    assert(vis_style == 1u);
    vis_name_t = 0;
    vis_draw();
    before = screen_hash();
    assert(before != first);
    ppm("gaia-sacred-idle");
    /* A simulated live musical peak, track pulse and kick. */
    for (i = 0; i < SCOPE_N; i++) scope_buf[i] = 12000;
    for (i = 0; i < 12u; i++) {
        trk[0].peak = 14000; trk[1].peak = 9000; drums.peak = 11000;
        vis_kick_hit = 1; vis_hit = 15;
        ui.force = 1; vis_draw();
    }
    after = screen_hash();
    assert(after != before && sacred_energy > 0 && cv_oy == 0);
    for (i = 0, lit = 0; i < 240u * 240u; i++) {
        if (screen[i] != swap16(RGB(9, 3, 22))) lit++;
        if (!seen[screen[i]]) { seen[screen[i]] = 1; distinct++; }
    }
    assert(lit > 2000 && distinct > 32);
    ppm("gaia-sacred-playing");
    vis_select(1); assert(vis_style == 2u);
    assert(((lights_word() >> 17) & 15u) == 2u);
    lights_from_word(lights_word());
    assert(vis_style == 2u);
    memset(scope_buf, 0, sizeof scope_buf);
    vs.kick = 0;
    vis_name_t = 0;
    ui.force = 1; vis_draw();
    before = screen_hash();
    assert(before != after);
    ppm("gaia-kundalini-idle");
    for (i = 0; i < SCOPE_N; i++) scope_buf[i] = 12000;
    for (i = 0; i < 12u; i++) {
        vis_kick_hit = 1; vis_hit = 15;
        ui.force = 1; vis_draw();
    }
    assert(screen_hash() != before && ku_energy > 0 && cv_oy == 0);
    memset(seen, 0, sizeof seen);
    for (i = 0, distinct = 0; i < 240u * 240u; i++)
        if (!seen[screen[i]]) { seen[screen[i]] = 1; distinct++; }
    assert(distinct > 32);
    ppm("gaia-kundalini-playing");
    /* A single note must awaken the chakras sequentially, even on release. */
    ku_energy = 0; ku_pulse[0] = ku_pulse[1] = 0;
    ku_gap = ku_clock = 0;
    memset(&vs, 0, sizeof vs);
    vs.lvl[4] = 800; vs.flash[0] = 8;
    gaia_kundalini_update();
    assert(ku_pulse[0] == 1 && ku_glow(0) > 200 && ku_glow(130) == 0);
    vs.flash[0] = 0;
    for (i = 0; i < 11u; i++) gaia_kundalini_update();
    assert(ku_glow(60) > 90);
    vs.lvl[4] = 0;
    { uint32_t reached = 0;
      for (i = 0; i < 65u; i++) {
          gaia_kundalini_update();
          if (ku_glow(130) > 180) reached = 1;
      }
      assert(reached && !ku_pulse[0] && !ku_pulse[1]);
    }
    printf("Kundalini: traveling pulse, release, settings, %u colours PASS\n", distinct);
    vis_select(1); assert(vis_style == 0);
    vis_select(-1); assert(vis_style == VIS_N - 1u);
    lights_from_word((lights_word() & ~(15u << 17)) | (15u << 17));
    assert(vis_style == 0u);
    printf("Higher Consciousness: switching, settings, motion, %u drawn pixels, %u colours PASS\n", lit, distinct);
    return 0;
}
