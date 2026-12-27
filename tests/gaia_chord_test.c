/* SPDX-License-Identifier: GPL-3.0-only */
#define UI_PAGES_HARNESS_ONLY
#include "ui_pages_test.c"

static void recognition_test(void)
{
    static const struct { uint16_t mask; const char *quality; } cases[] = {
        {145, "MAJ"}, {137, "MIN"}, {1161, "MIN7"},
        {2193, "MAJ7"}, {1045, "9 NO5"}, {73, "DIM"}
    };
    uint32_t root, k, i;
    for (root = 0; root < 12u; root++)
        for (k = 0; k < sizeof cases / sizeof cases[0]; k++) {
            cl_notes_t n = {0, CL_UNKNOWN, (uint8_t)root};
            cl_match_t m;
            for (i = 0; i < 12u; i++)
                if (cases[k].mask & (1u << i)) cl_add(&n, 48u + root + i + (i < 4u ? 12u : 0u));
            m = cl_recognize(n);
            assert(m.root == root && !strcmp(m.quality, cases[k].quality));
        }
    {
        cl_notes_t n = {0, CL_UNKNOWN, CL_UNKNOWN};
        cl_add(&n, 60); cl_add(&n, 61); cl_add(&n, 62);
        assert(cl_recognize(n).root == CL_UNKNOWN);
    }
}

static void performance_test(track_t *t)
{
    uint8_t notes[4];
    uint32_t type, n, i;
    t->p[P_ROOT] = 0;
    t->p[P_VLEAD] = 0;
    for (type = 6; type <= (uint32_t)CHORD_MAX; type++) {
        t->p[P_CHORD] = (int16_t)type;
        n = chord_notes(t, 60, notes);
        assert(n >= 3u && n <= 4u && notes[0] == 60u);
        for (i = 0; i < n; i++)
            assert(notes[i] == 60 + CHORD_FIXED[type - 6][i]);
        n = chord_notes(t, 126, notes);
        assert(n >= 1u && n <= 4u && notes[n - 1] <= 127u);
    }
    t->p[P_CHORD] = 6; /* fixed major */
    assert(chord_play_notes(t, 60, CM_MINOR, notes) == 3 && notes[1] == 63);
    assert(chord_play_notes(t, 60, CM_INV, notes) == 3 && notes[0] == 64);
    assert(chord_play_notes(t, 60, 2u * CM_INV, notes) == 3 && notes[0] == 67);
    assert(chord_play_notes(t, 60, CM_SEVEN | CM_NINE, notes) == 4 && notes[3] == 74);
    /* Page 2 KNOB 4 turns lock on/off. A locked modifier persists across release;
     * tapping it again clears it. Other tracks retain their own setting. */
    for (i = 0; i < NPAGES && !(PAGES[i].graph == GR_SCALE && PAGES[i].id[0] == P_TRANS); i++);
    assert(i < NPAGES);
    ui.page = (uint8_t)i;
    edit_param(3, 1);
    assert(chord_lock[0]);
    chord_lock_press(0, CM_MINOR);
    assert(chord_mods(0) == CM_MINOR && !chord_mods(1));
    assert(chord_play_notes(t, 60, chord_mods(0), notes) == 3 && notes[1] == 63);
    chord_lock_press(0, CM_MINOR);
    assert(!chord_mods(0));
    chord_lock_press(0, CM_INV);
    assert(chord_mods(0) == CM_INV);
    chord_lock_press(0, CM_INV);
    assert(chord_mods(0) == 2u * CM_INV);
    chord_lock_press(0, CM_INV);
    assert(!chord_mods(0));
    chord_lock_press(0, CM_NINE);
    ui.force = 1; draw_columns(); draw_graph(); ppm("gaia-chord-lock");
    edit_param(3, -1);
    assert(!chord_lock[0] && !chord_mods(0));
    t->p[P_CHORD] = 0;
}

int main(int argc, char **argv)
{
    cl_match_t m;
    uint32_t i, before;
    track_t *t = &trk[0];
    outdir = argc > 1 ? argv[1] : "build/host-quick";
    recognition_test();
    panel = PANEL_DEFAULT;
    layers_init();
    palette_set(0);
    host_tracks_init();
    song.sel = 0;
    t->p[P_AMODE] = 0;
    t->p[P_CHORD] = 0;
    ui.home = 0;
    for (i = 0; i < NPAGES && PAGES[i].graph != GR_SCALE; i++);
    assert(i < NPAGES);
    ui.page = (uint8_t)i;
    before = graph_signature();
    assert(cl_source == CL_NONE);
    live_set(t, 64, 1); live_set(t, 67, 1); live_set(t, 72, 1);
    assert(graph_signature() != before && cl_source == CL_LIVE);
    m = cl_recognize(cl_view);
    assert(m.root == 0 && !strcmp(m.quality, "MAJ") && cl_view.bass == 64);
    ui.force = 1; draw_graph(); ppm("gaia-chord-inversion");
    live_set(t, 64, 0); graph_signature();
    live_set(t, 67, 0); live_set(t, 72, 0); graph_signature();
    assert(cl_source == CL_LAST && cl_view.mask == ((1u<<0)|(1u<<4)|(1u<<7)));
    live_set(t, 62, 1); live_set(t, 65, 1); live_set(t, 69, 1); live_set(t, 72, 1);
    graph_signature(); m = cl_recognize(cl_view);
    assert(m.root == 2 && !strcmp(m.quality, "MIN7"));
    live_set(t, 62, 0); live_set(t, 65, 0); live_set(t, 69, 0); live_set(t, 72, 0);
    graph_signature();
    t->p[P_AMODE] = 1; t->nheld = 3;
    t->held[0] = 60; t->held[1] = 64; t->held[2] = 67;
    graph_signature(); assert(cl_source == CL_ARP && cl_view.bass == 60);
    t->p[P_AMODE] = 0; t->nheld = 0;
    song.playing = 1; t->seq_n = 3;
    t->seq_notes[0] = 65; t->seq_notes[1] = 69; t->seq_notes[2] = 72;
    graph_signature(); m = cl_recognize(cl_view);
    assert(cl_source == CL_SEQ && m.root == 5 && !strcmp(m.quality, "MAJ"));
    ui.force = 1; draw_graph(); ppm("gaia-chord-sequence");
    song.playing = 0; t->seq_n = 0;
    performance_test(t);
    printf("GAIA chord UI: recognition, fixed qualities, inversion and modifier lock passed\n");
    return 0;
}
