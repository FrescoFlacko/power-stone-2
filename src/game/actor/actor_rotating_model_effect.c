/* @unit 0c1415e0-0c1416f8 @fill 00 */
#include "ps2_math.h"
typedef Vec3 Vec;
typedef struct Part {
    char pad00[40];
    Vec position;
    char pad34[52];
    Vec *origin;
    Vec offset;
    int angle;
} Part;
typedef struct Object {
    char pad00;
    signed char player;
    char pad02[2];
    void (*tick)(struct Object *);
    char pad08[8];
    struct Object *owner;
    signed char phase;
    char pad15[7];
    short duration;
    short owner_phase;
    char pad20[20];
    int speed;
    char pad38[112];
    char visible;
    unsigned char render_flags;
    char padaa[2];
    short render_mode;
    char padae[22];
    Part *parts[1];
    char padc8[0x3715 - 0xc8];
    signed char motion_phase;
} Object;
typedef struct PartStyle {
    int model;
    int bank;
} PartStyle;
typedef struct PlayerResources {
    int bank;
    int other;
} PlayerResources;

extern Object *object_create_with_initializer(int, int, int);
extern int model_bank_bind_single_part(Part *, int, int, int);
extern void object_destroy_and_unlink(Object *);
extern PlayerResources player_model_banks[];
extern const PartStyle actor_rotating_model_styles[];
extern const int actor_rotating_model_origin_parts[];
extern const Vec actor_rotating_model_offset;

void actor_tick_rotating_model_effect(Object *);

void actor_spawn_rotating_model_effect(Object *owner, int style, int duration, int speed)
{
    Object *effect;
    Part *part;

    if ((effect = object_create_with_initializer(5, 0, 1)) != 0) {
        part = effect->parts[0];
        model_bank_bind_single_part(part, actor_rotating_model_styles[style].model,
                                    actor_rotating_model_styles[style].bank,
                                    player_model_banks[owner->player].bank);
        part->origin = &owner->parts[actor_rotating_model_origin_parts[style]]->position;
        part->offset = actor_rotating_model_offset;
        effect->visible = 1;
        effect->render_mode = 0x4001;
        effect->render_flags = owner->render_flags;
        effect->player = owner->player;
        effect->tick = actor_tick_rotating_model_effect;
        effect->owner = owner;
        effect->duration = duration;
        effect->speed = speed;
        effect->owner_phase = owner->motion_phase;
    }
}

void actor_tick_rotating_model_effect(Object *effect)
{
    Part *part = effect->parts[0];
    if (effect->owner->motion_phase != effect->owner_phase)
        goto retire;

    switch (effect->phase) {
    case 0:
        effect->phase++;
        /* fall through */
    case 1:
        part->angle += effect->speed;
        if (--effect->duration <= 0) {
        retire:
            object_destroy_and_unlink(effect);
        }
        break;
    }
}
