/* SPDX-License-Identifier: GPL-3.0-only */
/* Standalone song screen tests omit ui_studio.c. Mirror its filled-circle
 * primitive using the real canvas, not a no-op, so previews still draw. */
static void te_disc(int32_t cx, int32_t cy, int32_t r, uint16_t c)
{
    int32_t y, x;
    for (y = -r; y <= r; y++)
        for (x = -r; x <= r; x++)
            if (x * x + y * y <= r * r + r)
                cv_pset(cx + x, cy + y, c);
}
