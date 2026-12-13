/* @unit 0c057a48-0c057cb4 @fill 00 -extra=a=400 */
#include "ps2_fixed_addr.h"
#include "ps2_menu.h"
extern const char soft_dip_title_text[];
extern const char soft_dip_column_format[];
extern const char soft_dip_flag_format[];
/* Debug flag grid: while enabled, move the 4x12 cursor with the first controller's pressed directions,
   toggle the selected flag, and draw the column headers, the blinking cursor cell and every other flag. */
typedef unsigned short u16;
typedef struct FlagGrid {
    signed char phase, pad1, col, row;
    signed char flags[4][12];
} FlagGrid;
extern FlagGrid debug_soft_dip_grid;
extern int unpaused_frame_counter;
/* debug_pause_active / controller_port_inputs: fixed addresses on the Dreamcast build.
   SHC creates a symbol's colouring node at its first use but these constants' nodes last;
   either symbol reorders the priority ties and swaps the two spill slots of the flag loop. */
extern signed char debug_pause_active;
extern ControllerPadState controller_port_inputs[];
#define ENABLED (*PS2_FIXED_ADDR(signed char *, debug_pause_active, 0x0c478bfc))
#define GRID debug_soft_dip_grid
#define CONTROLLERS PS2_FIXED_ARRAY(ControllerPadState *, controller_port_inputs, 0x0c5426c4)
#define FRAME unpaused_frame_counter
extern const char **soft_dip_row_labels[];
#define LABELS soft_dip_row_labels
#define TITLE (soft_dip_title_text)
#define FMT_COLUMN (soft_dip_column_format)
#define FMT_FLAG (soft_dip_flag_format)
extern void debug_text_set_cursor(int x, int y);
extern void debug_text_set_color(int color);
extern void debug_text_draw_string(const char *text);
extern int debug_text_printf(const char *format, ...);

void debug_soft_dip_grid_tick(void)
{
    int row, col, phase, color;
    signed char one = 1;
    if (!ENABLED)
        return;
    switch (GRID.phase) {
    case 0:
        GRID.phase++;
        ENABLED = one;
    case 1:
        if (CONTROLLERS[0].pressed & 0x2000) {
            if (--GRID.row < 0)
                GRID.row = 11;
        }
        if (CONTROLLERS[0].pressed & 0x1000) {
            if (++GRID.row >= 12)
                GRID.row = 0;
        }
        if (CONTROLLERS[0].pressed & 0x800) {
            if (--GRID.col < 0)
                GRID.col = 3;
        }
        if (CONTROLLERS[0].pressed & 0x400) {
            if (++GRID.col >= 4)
                GRID.col = 0;
        }
        if (CONTROLLERS[0].pressed & 0x200)
            GRID.flags[GRID.col][GRID.row] = one - GRID.flags[GRID.col][GRID.row];
        debug_text_set_cursor(27, 7);
        debug_text_set_color(0xff7fff7f);
        debug_text_draw_string(TITLE);
        debug_text_set_color(0xffff7fff);
        for (col = 0; col < 4; ++col) {
            debug_text_set_cursor(4 + 16 * col, 9);
            debug_text_printf(FMT_COLUMN, col);
        }
        phase = FRAME;
        if (phase & 16)
            color = (unsigned)phase & 15;
        else {
            color = phase & 15;
            color = -color;
            color += 15;
        }
        color <<= 18;
        color |= 0xffc07f00;
        debug_text_set_color(color);
        debug_text_set_cursor(4 + 16 * GRID.col, 11 + GRID.row);
        debug_text_draw_string(LABELS[GRID.col][GRID.row]);
        debug_text_set_cursor(17 + 16 * GRID.col, 11 + GRID.row);
        debug_text_printf(FMT_FLAG, GRID.flags[GRID.col][GRID.row]);
        debug_text_set_color(-1);
        for (col = 0; col < 4; ++col) {
            for (row = 0; row < 12; ++row) {
                if (col == GRID.col && row == GRID.row)
                    continue;
                debug_text_set_cursor(4 + 16 * col, 11 + row);
                debug_text_draw_string(LABELS[col][row]);
                debug_text_set_cursor(17 + 16 * col, 11 + row);
                debug_text_printf(FMT_FLAG, GRID.flags[col][row]);
            }
        }
        break;
    }
}
