/* @unit 0c1575d4-0c157790 @fill 00 -extra=a=400 */
#include "ps2_math.h"
#include "ps2_render.h"
#include "ps2_actor.h"
typedef Rgba Color;
typedef float Matrix[16];
typedef ModelPart Model;
typedef struct Obj Obj;
struct Obj {
    signed char active, id, variant;
    char pad3;
    void (*callback)(Obj *);
    char pad8[8];
    Obj *owner;
    signed char phase, subphase;
    char pad22[6];
    short timer, frame, delay, index;
    char pad36[4];
    Vec3 position;
    Ang3 rotation;
    Vec3 scale, velocity, acceleration;
    char pad100[64];
    void *attachment;
    signed char enabled, kind;
    char pad170[2];
    short flags;
    char pad174[2];
    Color color;
    int model_count;
    Model *models[16];
};
typedef struct {
    Obj actor;
    char pad260[0x3938 - 260];
} Player;
typedef struct {
    short flags, timer;
    Color color;
} Preset;
extern GamePlayer player_table[];
#define player_table ((Player *)player_table) /* this unit's view */
extern signed char effect_player_overlay_part_count, effect_player_overlay_nodes[];
extern const Vec3 effect_player_overlay_unit_scale;
extern Preset effect_player_overlay_presets[];
extern int effect_model_bank;
extern Obj *object_create_with_initializer(int, int, int);
extern int model_bank_bind_single_part(Model *, int, int, int);
extern void matrix_copy_or_load(float *, const float *);
extern void object_destroy_and_unlink(Obj *);
void effect_update_player_model_overlay(Obj *);
void effect_spawn_player_model_overlay(signed char player, signed char preset)
{
    Obj *e;
    int i;
    Preset *config;
    if ((e = object_create_with_initializer(5, 0, effect_player_overlay_part_count)) != 0) {
        for (i = 0; i < e->model_count; i++) {
            Model *m = e->models[i];
            model_bank_bind_single_part(m, i, 2, effect_model_bank);
            m->flags = 0;
            m->scale = effect_player_overlay_unit_scale;
            m->anchor = 0;
            matrix_copy_or_load(
                m->transform,
                player_table[player].actor.models[effect_player_overlay_nodes[i]]->transform);
        }
        e->enabled = 1;
        e->flags = (config = &effect_player_overlay_presets[preset])->flags;
        e->kind = player_table[player].actor.kind;
        e->color = config->color;
        e->id = player;
        e->variant = preset;
        e->callback = effect_update_player_model_overlay;
        e->timer = config->timer;
    }
}
void effect_update_player_model_overlay(Obj *e)
{
    switch (e->phase) {
    case 0:
        e->phase++;
    case 1:
        switch (e->variant) {
        case 0:
            e->color.alpha = (float)e->timer / 12.0f;
            e->color.red = e->color.green = e->color.blue = e->color.alpha;
            break;
        default:
            e->color.alpha = (float)e->timer / 31.0f;
        }
        e->timer--;
        if (e->timer == 0)
            e->phase++;
        break;
    case 2:
    case 3:
        object_destroy_and_unlink(e);
        break;
    }
}
