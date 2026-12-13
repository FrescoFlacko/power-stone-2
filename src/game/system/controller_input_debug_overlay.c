/* @unit 0c05e110-0c05e51c @fill 00 -extra=a=400 */
#include "ps2_main_state.h"
#include "ps2_menu.h"
extern const char controller_debug_type_format[];
extern const char controller_debug_switch_format[];
extern const char controller_debug_angle_format[];
extern const char controller_debug_number_format[];
extern signed char controller_debug_boot_phase;
extern void debug_text_set_color(int color);
extern void debug_text_set_char_size(int width, int height);
extern void debug_text_set_cursor(int x, int y);
extern int debug_text_printf(const char *format, ...);
extern const char debug_text_history_format[];
extern int debug_text_history_head;
extern char debug_text_history_visible;
extern char debug_text_history_lines[40][256];


typedef signed char s8;
typedef unsigned short u16;
typedef struct {
    unsigned char prefix[16];
    unsigned short first_flags;
    unsigned short reserved;
    unsigned short second_flags;
    unsigned char suffix[18];
} InputSlot;
extern const InputSlot request_settings[];
#define B(p, o) (*(signed char *)((char *)(p) + (o)))
#define S(p, o) (*(short *)((char *)(p) + (o)))
#define W(p, o) (*(int *)((char *)(p) + (o)))
#define BYTE(p, n) (*(s8 *)((char *)(p) + (n)))
#define UWORD(p, n) (*(u16 *)((char *)(p) + (n)))
extern void *memset(void *dest, int value, unsigned int size);
extern void audio_play_next_player_voice(void);
extern void audio_tick_fades_and_requests(void);
void debug_text_history_draw(void);


int controller_debug_test_input_chord(unsigned int slot)
{
    return (request_settings[slot].first_flags & 8u) != 0 &&
           (request_settings[slot].second_flags & 64u) != 0;
}


typedef CreditBoard DebugWork;

typedef struct {
    int prefix[4];
    unsigned short buttons, previous, more_buttons, previous_more;
    int suffix[4];
} DebugPad;

extern SceneState scene_state;
extern DebugWork credit_board;
extern MenuPad player_pad_inputs[];
#define player_pad_inputs ((DebugPad *)player_pad_inputs) /* this unit's view */

void controller_debug_update_snapshots(void)
{
    DebugPad *pads = player_pad_inputs;
    register SceneState *state = &scene_state;
    int zero = 0;
    unsigned int offset;

    switch (controller_debug_boot_phase) {
    case 0: {
        DebugPad *p3, *p2, *p1, *p0;
        ++controller_debug_boot_phase;
        p0 = (DebugPad *)(unsigned int)&pads->prefix[0];
        p1 = pads + 1;
        p2 = pads + 2;
        p3 = pads + 3;
        if (0U) {
            p1 = p1 + (p1 != p0) + (p3 == p0);
        }
        p3->buttons = p3->previous = p3->more_buttons = p3->previous_more = zero;
        p2->buttons = p2->previous = p2->more_buttons = p2->previous_more = zero;
        p1->buttons = p1->previous = p1->more_buttons = p1->previous_more = zero;
        p0->buttons = p0->previous = p0->more_buttons = p0->previous_more = zero;
        memset(&credit_board, 0, sizeof(DebugWork));
        state->pending_154 = zero;
        state->saved = zero;
        state->mode = zero;
    }
        /* fall through */
    case 1:
        if (!state->blocked) {
            DebugWork *work = &credit_board;
            work->voice_previous = work->voice_pressed;
            if (work->voice_pressed) {
                work->voice_pressed = zero;
                audio_play_next_player_voice();
            }
        }
        audio_tick_fades_and_requests();
        if (!state->saved && !state->flag) {
            const char *src_base;
            char *dst_base = (char *)pads;
            ++state->frame_count;
            offset = zero;
            src_base = (const char *)request_settings;
            do {
                *(DebugPad *)&dst_base[offset] = *(const DebugPad *)&src_base[offset];
            } while ((offset += 40) < 160);
        }
        break;
    }
    debug_text_history_draw();
}


extern const char controller_debug_type_format[];
extern const char controller_debug_switch_format[];
extern const char controller_debug_angle_format[];
extern const char controller_debug_number_format[];
/* Controller debug view: print a controller record's connection byte, held and raw button words, then one
   0/1 cell per button at its pad-diagram position; and the four-controller refresh. */
typedef struct Controller {
    char pad0[4];
    signed char connected;
    char pad5[12 - 5];
    u16 raw;
    char pade[2];
    u16 held;
    char pad12[40 - 18];
} Controller;
extern void debug_text_set_cursor(int, int);
extern int debug_text_printf(const char *, ...);

extern ControllerPadState controller_port_inputs[];
#define controller_port_inputs ((Controller *)controller_port_inputs) /* this unit's view */
void controller_debug_draw_port(signed char player)
{
    register void (*position)(int, int) = debug_text_set_cursor;
    int x = player * 10;
    int on;
    position(x + 41, 53);
    debug_text_printf(controller_debug_type_format, (int)controller_port_inputs[player].connected);
    position(x + 41, 54);
    debug_text_printf(controller_debug_switch_format, (int)controller_port_inputs[player].held);
    position(x + 41, 55);
    debug_text_printf(controller_debug_angle_format, (int)controller_port_inputs[player].raw);
    position(x + 41, 56);
    on = (controller_port_inputs[player].held & 0x2000) ? (1) : (0);
    debug_text_printf(controller_debug_number_format, on);
    position(x + 41, 58);
    on = (controller_port_inputs[player].held & 0x1000) ? (1) : (0);
    debug_text_printf(controller_debug_number_format, on);
    position(x + 40, 57);
    on = (controller_port_inputs[player].held & 0x800) ? (1) : (0);
    debug_text_printf(controller_debug_number_format, on);
    position(x + 42, 57);
    on = (controller_port_inputs[player].held & 0x400) ? (1) : (0);
    debug_text_printf(controller_debug_number_format, on);
    position(x + 44, 56);
    on = (controller_port_inputs[player].held & 0x8000) ? (1) : (0);
    debug_text_printf(controller_debug_number_format, on);
    position(x + 45, 57);
    on = (controller_port_inputs[player].held & 0x200) ? (1) : (0);
    debug_text_printf(controller_debug_number_format, on);
    position(x + 45, 58);
    on = (controller_port_inputs[player].held & 0x100) ? (1) : (0);
    debug_text_printf(controller_debug_number_format, on);
    position(x + 46, 57);
    on = (controller_port_inputs[player].held & 0x80) ? (1) : (0);
    debug_text_printf(controller_debug_number_format, on);
    position(x + 46, 58);
    on = (controller_port_inputs[player].held & 0x40) ? (1) : (0);
    debug_text_printf(controller_debug_number_format, on);
    position(x + 47, 57);
    on = (controller_port_inputs[player].held & 8) ? (1) : (0);
    debug_text_printf(controller_debug_number_format, on);
    position(x + 47, 58);
    on = (controller_port_inputs[player].held & 4) ? (1) : (0);
    debug_text_printf(controller_debug_number_format, on);
    position(x + 48, 57);
    on = (controller_port_inputs[player].held & 2) ? (1) : (0);
    debug_text_printf(controller_debug_number_format, on);
    position(x + 48, 58);
    on = (controller_port_inputs[player].held & 1) ? (1) : (0);
    debug_text_printf(controller_debug_number_format, on);
}

void controller_debug_draw_all_ports(void)
{
    controller_debug_draw_port(0);
    controller_debug_draw_port(1);
    controller_debug_draw_port(2);
    controller_debug_draw_port(3);
}

extern void debug_text_set_color(int color);
extern void debug_text_set_char_size(int width, int height);
extern void debug_text_set_cursor(int x, int y);
extern int debug_text_printf(const char *format, ...);
extern const char debug_text_history_format[];
extern int debug_text_history_head;
extern char debug_text_history_visible;
extern char debug_text_history_lines[40][256];

void debug_text_history_draw(void)
{
    int index = debug_text_history_head;

    debug_text_set_color(-1);
    debug_text_set_char_size(8, 8);
    if (debug_text_history_visible) {
        int line;
        for (line = 40; line > 0; --line) {
            --index;
            if (index < 0)
                index = 39;
            debug_text_set_cursor(40, line);
            debug_text_printf(debug_text_history_format, debug_text_history_lines[index]);
        }
    }
}
