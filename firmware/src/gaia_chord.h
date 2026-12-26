/* SPDX-License-Identifier: GPL-3.0-only */
/* GAIA Chord Lab: exact pitch-class recognition, independent of synthesis.
 * Prefer the generator's root if known, then the bass, then other roots.
 * A nonmatching cluster is not guessed. */
#ifndef GAIA_CHORD_H
#define GAIA_CHORD_H
#include <stdint.h>

#define CL_UNKNOWN 255u
#define CL_B(n) (1u << (n))
typedef struct {
    uint16_t mask;
    uint8_t bass, hint;
} cl_notes_t;
typedef struct {
    uint8_t root;
    const char *quality;
} cl_match_t;

static void cl_add(cl_notes_t *v, uint32_t n)
{
    if (n >= 128u) return;
    v->mask |= (uint16_t)CL_B(n % 12u);
    if (n < v->bass) v->bass = (uint8_t)n;
}

static cl_match_t cl_recognize(cl_notes_t v)
{
    static const struct { uint16_t mask; const char *name; } types[] = {
        {CL_B(0), ""},
        {CL_B(0)|CL_B(7), "5"},
        {CL_B(0)|CL_B(4)|CL_B(7), "MAJ"},
        {CL_B(0)|CL_B(3)|CL_B(7), "MIN"},
        {CL_B(0)|CL_B(3)|CL_B(6), "DIM"},
        {CL_B(0)|CL_B(4)|CL_B(8), "AUG"},
        {CL_B(0)|CL_B(2)|CL_B(7), "SUS2"},
        {CL_B(0)|CL_B(5)|CL_B(7), "SUS4"},
        {CL_B(0)|CL_B(4)|CL_B(7)|CL_B(9), "6"},
        {CL_B(0)|CL_B(3)|CL_B(7)|CL_B(9), "MIN6"},
        {CL_B(0)|CL_B(4)|CL_B(7)|CL_B(10), "7"},
        {CL_B(0)|CL_B(4)|CL_B(7)|CL_B(11), "MAJ7"},
        {CL_B(0)|CL_B(3)|CL_B(7)|CL_B(10), "MIN7"},
        {CL_B(0)|CL_B(3)|CL_B(7)|CL_B(11), "MINMAJ7"},
        {CL_B(0)|CL_B(3)|CL_B(6)|CL_B(10), "M7B5"},
        {CL_B(0)|CL_B(3)|CL_B(6)|CL_B(9), "DIM7"},
        {CL_B(0)|CL_B(4)|CL_B(8)|CL_B(10), "7#5"},
        {CL_B(0)|CL_B(5)|CL_B(7)|CL_B(10), "7SUS4"},
        {CL_B(0)|CL_B(2)|CL_B(4)|CL_B(7), "ADD9"},
        {CL_B(0)|CL_B(2)|CL_B(3)|CL_B(7), "MINADD9"},
        {CL_B(0)|CL_B(2)|CL_B(4)|CL_B(7)|CL_B(10), "9"},
        {CL_B(0)|CL_B(2)|CL_B(3)|CL_B(7)|CL_B(10), "MIN9"},
        {CL_B(0)|CL_B(2)|CL_B(4)|CL_B(7)|CL_B(11), "MAJ9"},
        /* The existing four-note ninth voicings omit the fifth. */
        {CL_B(0)|CL_B(2)|CL_B(4)|CL_B(10), "9 NO5"},
        {CL_B(0)|CL_B(2)|CL_B(3)|CL_B(10), "MIN9 NO5"},
        {CL_B(0)|CL_B(2)|CL_B(4)|CL_B(11), "MAJ9 NO5"},
        {CL_B(0)|CL_B(2)|CL_B(3)|CL_B(11), "MINMAJ9 NO5"}
    };
    cl_match_t out = {CL_UNKNOWN, ""};
    uint32_t i, j, r, rel;
    if (!v.mask || v.bass >= 128u) return out;
    for (i = 0; i < 14u; i++) {
        r = i == 0u ? v.hint : i == 1u ? v.bass % 12u : i - 2u;
        if (r >= 12u || !(v.mask & CL_B(r))) continue;
        if (i >= 2u && (r == v.hint || r == v.bass % 12u)) continue;
        rel = ((v.mask >> r) | ((uint32_t)v.mask << (12u - r))) & 4095u;
        for (j = 0; j < sizeof types / sizeof types[0]; j++)
            if (rel == types[j].mask) {
                out.root = (uint8_t)r;
                out.quality = types[j].name;
                return out;
            }
    }
    return out;
}
#undef CL_B
#endif
