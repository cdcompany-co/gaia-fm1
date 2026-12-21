/* SPDX-License-Identifier: GPL-3.0-only */
/* Compact 240 x 240 song-order editor. All changes and flash saves require
 * stopped transport. The four existing project slots are sections A..D. */
static uint8_t song_cursor, song_store_armed, song_load_armed;
static uint32_t song_store_t;   /* when REC or OCT+ asked for its confirmation (ms) */
UI_SMALL static int on_song_page(void) { return !ui.home && cur_page()->scope == SC_SONG; }
UI_SMALL static void song_sane(void)                         /* a bad chain (blank / damaged settings): defaults */
{
    uint32_t i, ok = arrangement.count >= 1u && arrangement.count <= ARR_STEPS;
    for (i = 0; ok && i < arrangement.count; i++)
        ok = arrangement.entry[i].scene < ARR_SCENES && arrangement.entry[i].bars >= 1u && arrangement.entry[i].bars <= 64u;
    if (!ok)
        arr_defaults(&arrangement);
    if (song_cursor >= arrangement.count)
        song_cursor = (uint8_t)(arrangement.count - 1u);
}

/* SONG: the chain of sections (A..D in the track colours), bars of each, where the song is */
UI_SMALL static void te_disc(int32_t cx, int32_t cy, int32_t r, uint16_t c);
/* GAIA - BHUMI: The Journey V1 */
UI_SMALL static void song_screen_draw(void)
{
    song_sane();

    uint32_t i, j;
    uint32_t start = song_cursor > 3u
        ? song_cursor - 3u : 0u;

    static uint32_t previous;

    const uint16_t *SC = TE_COL;

    uint32_t phase = fm1_ms / 40u;
    uint32_t total = 0, elapsed = 0;

    int32_t energy =
        clamp((int32_t)gaia_audio_energy, 0, 1023);

    char b[30];

    /* Overall journey progression */
    for (i = 0; i < arrangement.count; i++) {
        total += arrangement.entry[i].bars;

        if (i < arrangement_clock.index)
            elapsed += arrangement.entry[i].bars;
    }

    if (arrangement_clock.running)
        elapsed += arrangement_clock.bar;
    else
        elapsed = 0;

    int32_t progress = total
        ? clamp((int32_t)(elapsed * 100u / total), 0, 100)
        : 0;

    uint32_t sig =
        song_cursor +
        17u * arrangement_enabled +
        37u * song.playing +
        71u * arrangement_clock.index +
        127u * arrangement_clock.bar +
        257u * arrangement.count +
        509u * song.g[G_BPM];

    for (i = 0; i < arrangement.count; i++)
        sig = sig * 31u +
            arrangement.entry[i].scene +
            7u * arrangement.entry[i].bars;

    for (i = 0; i < ARR_SCENES; i++)
        sig = sig * 3u + (uint32_t)project_used(i);

    /* Animated environment */
    sig = sig * 31u + fm1_ms / 80u;

    if (!ui.force && !ui.msg_t && sig == previous)
        return;

    previous = ui.msg_t ? ~sig : sig;

    uint16_t cream = RGB(245, 225, 185);
    uint16_t earth = RGB(90, 65, 45);
    uint16_t trail = RGB(235, 185, 110);

    /* Sunrise, daylight and sunset */
    int32_t sr, sg, sb;

    if (progress < 50) {
        sr = 235 - progress * 3;
        sg = 115 + progress;
        sb = 145 + progress * 2;
    } else {
        sr = 85 + (progress - 50) * 3;
        sg = 165 - (progress - 50) * 2;
        sb = 245 - (progress - 50) * 2;
    }

    /* Header */
    cv_begin(240, 40, RGB(22, 32, 27));

    cv_text(4, 2, &FONT_S, "THE JOURNEY", cream);

    cv_text(5, 22, &FONT_S,
        arrangement_enabled ? "song mode" : "loop mode",
        arrangement_enabled ? SC[3] : TE_G3);

    fmt_int(b, song.g[G_BPM]);

    cv_text(236 - text_w(&FONT_S, b) - 28,
        4, &FONT_S, b, cream);

    cv_text(212, 4, &FONT_S, "bpm", TE_G3);

    cv_text(
        236 - text_w(&FONT_S,
            song.playing ? "playing" : "stopped"),
        22, &FONT_S,
        song.playing ? "playing" : "stopped",
        song.playing ? SC[1] : TE_G3);

    /* Overall journey progress */
    cv_rect(0, 37, 240, 3, RGB(65, 85, 55));

    cv_rect(0, 37, progress * 240 / 100,
        3, RGB(255, 195, 65));

    cv_blit(0, 0);

    /* Landscape drawn in five safe canvas bands */
    for (i = 0; i < 5u; i++) {

        uint32_t pos = start + i;
        int32_t x, y;

        cv_begin(240, 26, C_BLACK);

        /* Continuous colorful sky */
        for (y = 0; y < 26; y++) {
            int32_t gy = (int32_t)i * 26 + y;

            cv_rect(0, y, 240, 1,
                RGB(clamp(sr + gy / 5, 0, 255),
                    clamp(sg + gy / 4, 0, 255),
                    clamp(sb - gy / 3, 0, 255)));
        }

        /* Sun travels across the landscape */
        {
            int32_t sx = 20 + progress * 2;
            int32_t sy = 27 -
                SINE[(progress * 512u / 100u)
                    & 1023u] / 4096;

            int32_t ly = sy - (int32_t)i * 26;

            int32_t r = 10 + energy / 400;

            for (y = 0; y < 26; y++) {
                for (x = sx - r; x <= sx + r; x++) {
                    int32_t dx = x - sx;
                    int32_t dy = y - ly;

                    if (dx * dx + dy * dy <= r * r)
                        cv_pset(x, y, RGB(255, 220, 95));
                }
            }
        }

        /* Layered mountains and green hills */
        for (x = 0; x < 240; x++) {

            int32_t far = 48 +
                SINE[(x * 11u) & 1023u] / 2048 +
                SINE[(x * 27u) & 1023u] / 4096;

            int32_t mid = 78 +
                SINE[(x * 8u + 200u)
                    & 1023u] / 2730;

            int32_t near = 105 +
                SINE[(x * 6u + 400u)
                    & 1023u] / 4096;

            int32_t offset = (int32_t)i * 26;

            if (far - offset < 26)
                cv_line(x, clamp(far - offset, 0, 25),
                    x, 25, RGB(145, 95, 180));

            if (mid - offset < 26)
                cv_line(x, clamp(mid - offset, 0, 25),
                    x, 25, RGB(55, 155, 120));

            if (near - offset < 26)
                cv_line(x, clamp(near - offset, 0, 25),
                    x, 25, RGB(105, 180, 65));
        }

        /* Winding trail */
        for (y = 0; y < 26; y++) {

            int32_t gy = (int32_t)i * 26 + y;

            int32_t px = 32 +
                SINE[(gy * 17u) & 1023u] / 4096;

            cv_rect(px - 3, y, 7, 1, earth);
            cv_rect(px - 1, y, 3, 1, trail);
        }

        /* Flowers growing beside the trail */
        for (j = 0; j < 3u; j++) {

            int32_t fx = 7 + (int32_t)j * 17;
            int32_t fy = 22 - (int32_t)(j * 7u % 10u);

            int32_t sway =
                SINE[(phase * 4u + j * 220u + i * 80u)
                    & 1023u]
                * (1 + energy / 350) / 32768;

            uint16_t col = SC[(i + j) & 3u];

            cv_line(fx, fy, fx + sway, fy - 5,
                RGB(55, 125, 55));

            fx += sway;
            fy -= 5;

            cv_pset(fx - 1, fy, col);
            cv_pset(fx + 1, fy, col);
            cv_pset(fx, fy - 1, col);
            cv_pset(fx, fy + 1, col);
            cv_pset(fx, fy, RGB(255, 220, 75));
        }

        if (pos < arrangement.count) {

            const arr_entry_t *e =
                &arrangement.entry[pos];

            int selected = pos == song_cursor;
            int used = project_used(e->scene);

            int active = arrangement_clock.running &&
                arrangement_clock.index == pos;

            uint16_t sc = SC[e->scene & 3u];

            int32_t marker = 32 +
                SINE[(((int32_t)i * 26 + 13) * 17u)
                    & 1023u] / 4096;

            /* Destination marker */
            if (active) {
                int32_t glow = 10 + energy / 350;

                te_disc(marker, 13, glow,
                    RGB(255, 195, 65));
            }

            te_disc(marker, 13, 9, cream);
            te_disc(marker, 13, 7,
                used ? sc : earth);

            b[0] = (char)('A' + e->scene);
            b[1] = 0;

            cv_text(marker - text_w(&FONT_S, b) / 2,
                5, &FONT_S, b,
                used ? C_BLACK : cream);

            /* Readable arrangement information */
            cv_rect(58, 2, 178, 22,
                RGB(25, 42, 32));

            if (selected) {
                cv_rect(58, 2, 178, 1, cream);
                cv_rect(58, 23, 178, 1, cream);
                cv_rect(58, 2, 1, 22, cream);
                cv_rect(235, 2, 1, 22, cream);
            }

            fmt_int(b, (int32_t)pos + 1);

            cv_text(64, 5, &FONT_S, b,
                selected ? cream : TE_G3);

            fmt_int(b, e->bars);

            str_cpy(b + str_len(b),
                e->bars == 1 ? " bar" : " bars", 8);

            cv_text(87, 5, &FONT_S,
                used ? b : "empty",
                selected ? cream : TE_G3);

            int32_t w = 4 + e->bars * 66 / 64;

            cv_rect(150, 10, 70, 6,
                RGB(55, 70, 50));

            cv_rect(150, 10, w, 6,
                used ? sc : TE_G1);

            if (active) {

                int32_t pw = clamp(
                    (int32_t)(arrangement_clock.bar + 1u)
                        * w / e->bars, 0, w);

                cv_rect(150, 19, pw, 2, cream);

                te_disc(229, 13, 3,
                    RGB(255, 225, 95));
            }
        }

        cv_blit(0, 42 + 26u * i);
    }

    /* Footer: original controls preserved */
    cv_begin(240, 68, RGB(22, 32, 27));

    if (ui.msg_t) {

        cv_rect(0, 4, 240, 30, cream);

        cv_text(
            (240 - text_w(&FONT_S, ui.msg)) / 2,
            11, &FONT_S, ui.msg, C_BLACK);

    } else {

        static const char *const L[4] = {
            "entry", "section", "bars", "length"
        };

        for (i = 0; i < 4u; i++) {

            cv_rect((int32_t)i * 60 + 4,
                6, 52, 3, SC[i]);

            cv_text(
                (int32_t)i * 60 + 30 -
                    text_w(&FONT_S, L[i]) / 2,
                12, &FONT_S, L[i], cream);
        }
    }

    cv_text(4, 34, &FONT_S,
        "rec: store   save: chain", cream);

    cv_text(4, 50, &FONT_S,
        "oct-: loop/song  oct+ x2: load", TE_G3);

    cv_blit(0, 172);
}

UI_SMALL static void song_screen_input(uint32_t pressed, uint32_t home)
{
    uint32_t k, b;
    int32_t steps;
    song_sane();
    if (home == 1u) { go_home(); return; }       /* BT_TAP */
    for (k = 0; k < NB; k++) {
        if (!((pressed >> panel.btn[k]) & 1u)) continue;
        b = k;
        if ((b == B_PLAY || b == B_REC) && ft_owns_press())
            continue;                            /* (they close a free take: seq.c) */
        if (b == B_PLAY) {
            if (!song.playing && arrangement_enabled && !arr_valid(&arrangement, arrangement_ready())) {
                ui_message("EMPTY SECTION: REC");
            } else transport_req = song.playing ? 2 : 1;
        } else if (b == B_SEQ) {
            open_family(FAM_SEQ);
        } else if (b == B_SAVE || b == B_REC || b == B_OCTDN || b == B_OCTUP) {
            uint32_t scene = arrangement.entry[song_cursor].scene;
            if (song.playing || transport_req) { ui_message("STOP FIRST"); continue; }
            if (b == B_SAVE) {
                arrangement_save();
                song_store_armed = 0;
            } else if (b == B_OCTDN) {
                arrangement_enabled ^= 1u;
                ui_message(arrangement_enabled ? "SONG MODE" : "LOOP MODE");
            } else if (b == B_OCTUP) {                   /* load: a second press within 3 s (unsaved work goes) */
                if (song_load_armed && fm1_ms - song_store_t <= 3000u) {
                    song_load_armed = 0;
                    project_load(scene);
                } else {
                    song_load_armed = 1;
                    song_store_armed = 0;
                    song_store_t = fm1_ms;
                    ui_message("OCT+ AGAIN: LOAD");
                }
            } else if (project_used(scene) &&
                       (!song_store_armed || fm1_ms - song_store_t > 3000u)) {
                song_store_armed = 1;
                song_store_t = fm1_ms;
                ui_message("REC AGAIN: REPLACE");
            } else {
                project_save(scene);
                settings_save();
                song_store_armed = 0;
            }
        }
    }
    for (k = 0; k < 4u; k++) {
        steps = panel_enc(EN_K1 + k);
        if (!steps) continue;
        song_store_armed = 0;
        song_load_armed = 0;
        if (k == 0) {
            song_cursor = (uint8_t)clamp(song_cursor + steps, 0, arrangement.count - 1);
            continue;
        }
        if (song.playing || transport_req) { ui_message("STOP FIRST"); continue; }
        if (k == 1) arrangement.entry[song_cursor].scene = (uint8_t)clamp(arrangement.entry[song_cursor].scene + steps, 0, 3);
        if (k == 2) arrangement.entry[song_cursor].bars = (uint8_t)clamp(arrangement.entry[song_cursor].bars + steps, 1, 64);
        if (k == 3) {
            arrangement.count = (uint8_t)clamp(arrangement.count + steps, 1, ARR_STEPS);
            if (song_cursor >= arrangement.count) song_cursor = arrangement.count - 1;
        }
    }
    /* Unused encoders have no hidden action on this screen. */
    panel_enc(EN_SELECT); panel_enc(EN_ALGO); panel_enc(EN_PRESET);
}
