/* @unit 0c141cbc-0c142168 @fill 00 */
#include "ps2_effect.h"
#include "ps2_math.h"
#include "ps2_render.h"

typedef struct {
    int index;
    int resource;
    int link;
    short flags;
    short pad;
} PartDef;
typedef struct Model {
    char pad0[6];
    unsigned short flags;
    char pad8[12];
    EffectColor color;
    char pad24[4];
    Vec3 position;
    char pad34[0x68 - 0x34];
    Vec3 *anchor;
    char pad6c[132 - 0x6c];
    Vec3 scale;
} Model;
typedef ModelPart Part;
typedef struct {
    Part *model;
    char pad4[14648 - 4];
} PlayerModelSlot;
typedef struct Object Object;
struct Object {
    signed char active, id, kind;
    char pad3;
    void (*update)(void *);
    char pad8[8];
    Object *owner;
    char pad14[8];
    short timer;
    char pad1e[0x40 - 0x1e];
    Vec3 scale;
    char pad4c[0x64 - 0x4c];
    Vec3 anchor_position;
    char pad70[0xa4 - 0x70];
    Vec3 *anchor;
    signed char visible, mode;
    char padaa[2];
    short flags;
    char padae[22];
    Model *parts[6];
};
extern int player_effect_model_banks[];
extern void *object_create_with_initializer(int, int, int);
extern int model_bank_bind_single_part(Model *, int, int, int);
typedef struct Effect Effect;
struct Effect {
    char pad0;
    signed char player;
    char pad2[14];
    Effect *owner;
    signed char phase, subphase;
    char pad22[2];
    signed char state;
    char pad25[3];
    short timer, span, tick;
    char pad34[6];
    Vec3 position;
    char pad52[12];
    Vec3 scale;
    char pad76[24];
    float frame[16];
    char pad164[4];
    signed char visible;
    char pad169[3];
    short flags;
    char pad174[22];
    Part *parts[6];
};
extern PlayerModelSlot player_table_node0[];
extern void object_destroy_and_unlink(Effect *);
extern void matrix_extract_origin_thunk(float *, Vec3 *);
extern void player_voice_play_at(Effect *, int, void *);
extern void effect_start_chain_attachment_links(Effect *, float *);
extern void effect_spawn_spinning_panels(Effect *, float *);
void effect_tick_launch_panel_sequence(void *context);

extern PartDef effect_launch_panel_part_defs[];
extern EffectColor effect_launch_panel_part4_colors[];
extern EffectColor effect_launch_panel_part1_colors[];
extern EffectColor effect_launch_panel_colors[];

void effect_spawn_launch_panel_sequence(Object *p, int time)
{
    Object *o;
    Model *q;
    unsigned int i;
    if ((o = object_create_with_initializer(5, 0, 6)) == 0)
        return;
    for (i = 0; i < 6; i++) {
        q = o->parts[i];
        {
            int resource_set = player_effect_model_banks[p->id];
            model_bank_bind_single_part(q, effect_launch_panel_part_defs[i].index,
                                        effect_launch_panel_part_defs[i].resource, resource_set);
        }
        q->flags = effect_launch_panel_part_defs[i].flags;
        if (q->flags == 31) {
            q->scale.z = 0.0f;
            q->scale.y = 0.0f;
            q->scale.x = 0.0f;
        }
        if (effect_launch_panel_part_defs[i].link < 0)
            q->anchor = 0;
        else
            q->anchor = &o->parts[effect_launch_panel_part_defs[i].link]->position;
    }
    o->parts[1]->color = effect_launch_panel_part1_colors[p->id];
    o->parts[2]->color = effect_launch_panel_colors[0];
    o->parts[4]->color = effect_launch_panel_part4_colors[p->id];
    o->parts[5]->color = effect_launch_panel_colors[0];
    o->flags = 15;
    o->mode = p->mode;
    o->update = effect_tick_launch_panel_sequence;
    o->id = p->id;
    o->kind = p->kind;
    o->anchor = &p->anchor_position;
    o->timer = time;
    o->owner = p;
    o->scale.z = 0.0f;
    o->scale.y = 0.0f;
    o->scale.x = 0.0f;
}

void effect_tick_launch_panel_sequence(void *context)
{
    Effect *effect = context;
    Vec3 position;
    float one = 1.0f;
    effect->parts[1]->rotation.x += 4551;
    effect->parts[2]->rotation.x += 4551;
    effect->parts[3]->rotation.x += 4551;
    effect->parts[4]->rotation.x += 3640;
    switch (effect->phase) {
    case 0:
        ++effect->phase;
        effect->subphase = 0;
        effect->visible = 1;
        /* fall through */
    case 1:
        if (!effect->owner->state) {
            player_voice_play_at(effect, 38, 0);
            object_destroy_and_unlink(effect);
            return;
        }
        switch (effect->subphase) {
        case 0:
            effect->span = effect->timer / 4;
            effect->tick = 0;
            effect->parts[0]->scale.y = effect->parts[0]->scale.z = one;
            ++effect->subphase;
            /* fall through */
        case 1: {
            Part *part;
            ++effect->tick;
            part = effect->parts[0];
            part->scale.x = (float)effect->tick / (float)(effect->span - 1) * one;
            matrix_extract_origin_thunk(player_table_node0[effect->player].model->transform,
                                        &position);
            effect->position.y = position.y - effect->owner->position.y + 30.0f;
            if (effect->tick >= effect->span) {
                part->scale.x = one;
                effect->span = effect->timer / 4 * 2;
                effect->tick = 0;
                ++effect->subphase;
            }
            break;
        }
        case 2:
            ++effect->timer;
            if (effect->timer >= effect->span) {
                effect_spawn_spinning_panels(effect, effect->frame);
                effect->parts[2]->scale.x = effect->parts[2]->scale.y = one;
                effect->parts[3]->scale.x = effect->parts[3]->scale.y = one;
                effect->parts[5]->scale.x = effect->parts[5]->scale.y = one;
                effect->span = effect->timer / 4;
                effect->tick = 0;
                ++effect->subphase;
            }
            break;
        case 3:
            ++effect->tick;
            effect->parts[2]->scale.z = (float)effect->tick / (float)(effect->span - 1) * one;
            effect->parts[3]->scale.z = (float)effect->tick / (float)(effect->span - 1) * one;
            effect->parts[5]->scale.z = (float)effect->tick / (float)(effect->span - 1) * one;
            matrix_extract_origin_thunk(player_table_node0[effect->player].model->transform,
                                        &position);
            effect->position.y = position.y - effect->owner->position.y + 30.0f;
            if (effect->tick >= effect->span) {
                effect->parts[2]->scale.x = one;
                effect->parts[3]->scale.x = one;
                effect_spawn_spinning_panels(effect, effect->frame);
                effect->span = effect->timer / 4;
                effect->tick = 0;
                ++effect->subphase;
            }
            break;
        default:
            ++effect->tick;
            if (!(effect->tick & 15)) {
                effect_start_chain_attachment_links(effect->owner, effect->parts[2]->transform);
                effect_start_chain_attachment_links(effect->owner, effect->parts[3]->transform);
            }
            if (effect->owner->state == 2) {
                ++effect->phase;
                effect->timer = effect->span = 10;
                player_voice_play_at(effect, 38, 0);
                effect->flags = 31;
                effect->scale.x = effect->scale.y = effect->scale.z = one;
            }
            break;
        }
        return;
    case 2: {
        effect->scale.y = effect->scale.z = effect->scale.x =
            (float)effect->timer / (float)effect->span * one;
        if (--effect->timer <= 0)
            object_destroy_and_unlink(effect);
        return;
    }
    default:
        return;
    }
}
