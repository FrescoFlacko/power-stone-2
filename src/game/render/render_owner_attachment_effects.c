/* @unit 0c15b478-0c15b5b4 @fill 00 */
#include "ps2_render_display.h"
typedef struct Effect {
    char pad0[4];
    void (*update)(struct Effect *);
    char pad8[8];
    struct Effect *owner;
    char pad14[3];
    signed char state;
    char pad18[12];
    unsigned short generation;
    char pad26[1014];
    union {
        unsigned int owner_generation;
        struct {
            signed char revision, variant;
        } fields;
    } attachment;
} Effect;

typedef RenderAttachmentColor Color;
extern Color render_owner_attachment_color, render_owner_attachment_colors[];
extern Effect *render_effect_allocate(signed char, void *, void *, Color *, short, signed char,
                                      void *, void *);
extern void object_destroy_and_unlink(Effect *), render_tick_attachment_trail_mesh(Effect *);
void render_tick_owner_attachment(Effect *);
void render_tick_filtered_owner_attachment(Effect *);

void render_spawn_owner_attachment(signed char player, void *anchor, Effect *owner, void *model,
                                   short flags, signed char mode, void *position, void *velocity)
{
    Effect *effect = render_effect_allocate(player, anchor, model, &render_owner_attachment_color,
                                            flags, mode, position, velocity);
    if (effect) {
        effect->update = render_tick_owner_attachment;
        effect->owner = owner;
        effect->attachment.owner_generation = owner->generation;
    }
}

void render_tick_owner_attachment(Effect *effect)
{
    if (effect->owner->generation != effect->attachment.owner_generation) {
        object_destroy_and_unlink(effect);
        return;
    }
    switch (effect->state) {
    case 0:
        effect->state++;
        break;
    case 1:
        render_tick_attachment_trail_mesh(effect);
        break;
    }
}

void render_spawn_colored_owner_attachment(signed char player, void *anchor, Effect *owner,
                                           void *model, short flags, signed char mode,
                                           void *position, void *velocity, int color)
{
    Effect *effect =
        render_effect_allocate(player, anchor, model, &render_owner_attachment_colors[color], flags,
                               mode, position, velocity);
    if (effect) {
        effect->update = render_tick_filtered_owner_attachment;
        effect->owner = owner;
        effect->attachment.owner_generation = owner->generation;
    }
}

void render_tick_filtered_owner_attachment(Effect *effect)
{
    Effect *owner = effect->owner;
    if (owner->generation != effect->attachment.owner_generation ||
        (owner->attachment.fields.variant != 5 && owner->attachment.fields.variant != 7)) {
        object_destroy_and_unlink(effect);
        return;
    }
    switch (effect->state) {
    case 0:
        effect->state++;
        break;
    case 1:
        render_tick_attachment_trail_mesh(effect);
        break;
    }
}
