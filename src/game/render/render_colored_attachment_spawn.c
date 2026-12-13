/* @unit 0c158dc8-0c158ed4 @fill 00 */
#include "ps2_render_display.h"
#include "ps2_math.h"
#include "ps2_actor.h"
typedef struct Part {
    char pad0[40];
    Vec3 position;
    char pad34[130 - 52];
    unsigned char tag;
    char pad83[13];
} Part;
typedef struct Player {
    char pad0[196];
    Part *parts[21];
    Part *primary;
    char pad11c[1128 - 284];
    Part group_a[2][30], group_b[2][5], group_c[2][5], group_d[2][5];
    char pad3708[18];
    signed char bank;
    char tail[14648 - 14107];
} Player;
typedef struct Effect {
    char pad0[4];
    void (*update)(struct Effect *);
    char pad8[24];
    short tag;
} Effect;
typedef RenderAttachmentColor Color;
typedef struct {
    char pad0[1132];
    void **model;
} Resources;
extern GamePlayer player_table[];
#define player_table ((Player *)player_table) /* this unit's view */
extern int effect_model_bank;
#define effect_model_bank ((Resources *)effect_model_bank) /* this unit's view */
extern Color render_attachment_colors[], render_model_attachment_color;
extern Effect *render_effect_allocate(signed char, Vec3 *, void *, Color *, short, signed char,
                                      Vec3 *, Vec3 *);
extern void render_update_attachment_trail(Effect *), render_update_tagged_attachment(Effect *);
void render_spawn_colored_attachment_effect(signed char player, signed char type, signed char slot,
                                            signed char color, short flags, signed char mode,
                                            Vec3 *position, Vec3 *velocity)
{
    Player *owner = &player_table[player];
    int bank = owner->bank;
    Vec3 *part;
    Effect *effect;
    void *model = *effect_model_bank->model;
    switch (type) {
    case 0:
        part = &owner->parts[slot]->position;
        break;
    case 1:
        part = &owner->group_a[bank][slot].position;
        break;
    case 2:
        part = &owner->group_b[bank][slot].position;
        break;
    case 3:
        part = &owner->group_c[bank][slot].position;
        break;
    case 4:
        part = &owner->group_d[bank][slot].position;
        break;
    default:
        return;
    }
    effect = render_effect_allocate(player, part, model, &render_attachment_colors[color], flags,
                                    mode, position, velocity);
    if (effect) {
        effect->tag = owner->primary->tag;
        effect->update = render_update_attachment_trail;
    }
}
