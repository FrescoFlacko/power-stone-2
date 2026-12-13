/* @unit 0c17e310-0c17e498 @fill 00 -align16 */
#include "ps2_render.h"
#include "ps2_render_display.h"
extern unsigned int *render_list_counters;
extern RenderSharedScratch render_shared_scratch;
extern unsigned int data_0c8a6c6c;
extern unsigned int data_0c8a6c70;
extern int model_draw_packet_mode_word;
extern int model_draw_fill_sign;
extern RenderMaterialControl render_material_control;

/* One-word view of a packet field: SHC loads the store address before the value. */
typedef struct {
    unsigned int word;
} PacketWord;

int kamui_stage_alpha_reference(int reference);
void model_object_draw_polygons(int *object, unsigned int *packet, int mode, int fill);
int matrix_pop_and_reload(int count);
void matrix_compose_saved_context(void);
void matrix_push_saved_view_context(void);
void model_draw_packet_mode_set(int mode);
void model_draw_fill_sign_set(int mode);
void model_draw_object_submit(int *object, int mode);

void model_draw_state_reset(int reference)
{
    kamui_stage_alpha_reference(reference);
    model_draw_packet_mode_set(1);
    model_draw_fill_sign_set(1);
}

void model_draw_alpha_reference_set(int reference)
{
    kamui_stage_alpha_reference(reference);
}

void model_draw_packet_mode_set(int mode)
{
    if (mode != 2) {
        mode = 1;
    }
    model_draw_packet_mode_word = mode << 29;
}

int model_draw_packet_mode_get(void)
{
    return model_draw_packet_mode_word >> 29;
}

void model_draw_fill_sign_set(int mode)
{
    if (mode != -1) {
        mode = 1;
    }
    model_draw_fill_sign = mode;
}

int model_draw_fill_sign_get(void)
{
    return model_draw_fill_sign;
}

void model_draw_world_submit(int *object)
{
    matrix_compose_saved_context();
    model_draw_object_submit(object, 0);
}

void model_draw_world_submit_negated(int *object)
{
    matrix_compose_saved_context();
    model_draw_object_submit(object, -1);
}

void model_draw_view_submit(int *object)
{
    matrix_push_saved_view_context();
    model_draw_object_submit(object, 0);
}

void model_draw_view_submit_negated(int *object)
{
    matrix_push_saved_view_context();
    model_draw_object_submit(object, -1);
}

void model_draw_object_submit(int *object, int mode)
{
    unsigned int texture = object[6];
    if (object[0] >= 0 && texture != 0) {
        unsigned int queue = render_list_counters[1] >> 24;
        *(unsigned int *)0xff000038 = queue;
        *(unsigned int *)0xff00003c = queue;
        ((PacketWord *)&render_shared_scratch)->word =
            ((texture | render_material_control.state) & 0x30000) | 0x818c0000;
        ((PacketWord *)&data_0c8a6c6c)->word = 0;
        ((PacketWord *)&data_0c8a6c70)->word = model_draw_packet_mode_word;
        model_object_draw_polygons(object, (unsigned int *)&render_shared_scratch, mode,
                                   model_draw_fill_sign);
    }
    matrix_pop_and_reload(1);
}
