/* @unit 0c16017c-0c1605f4 @fill 00 -extra=a=400 */
#include "ps2_math.h"
#include "ps2_actor.h"
/* Eight-part column effect that follows its owner: parts 0-2 grow and fade, part 3 brightens,
   parts 4-7 rise and fade by height; it ends after 180 frames or when the owner leaves. */
typedef Ang3 Angles;
typedef struct Model {
    signed char active;
    char pad1[5];
    unsigned short flags;
    char pad8[16];
    Vec3 color;
    char pad36[72];
    Vec3 motion;
    Angles rotation;
    Vec3 scale;
} Model;
typedef struct Effect {
    signed char pad0, player, subtype, pad3;
    void (*update)(struct Effect *);
    char pad8[8];
    GamePlayer *owner;
    char pad20[8];
    short frame, timer, counter, delay;
    char pad36[4];
    Vec3 position;
    char pad52[12];
    Vec3 scale;
    char pad76[92];
    signed char visible, type;
    char pad170[2];
    short kind;
    char pad174[22];
    Model *part[8];
} Effect;
extern int effect_model_bank;
extern GamePlayer player_table[];
extern signed char stage_layout_switching;
extern Vec3 effect_owner_column_colors[];
extern int effect_owner_column_frames[];
extern Effect *object_create_with_initializer(int, int, int);
extern void object_destroy_and_unlink(Effect *);
extern void model_bank_bind_single_part(Model *, int, int, int);

void effect_owner_column_tick(Effect *e)
{
    GamePlayer *o = e->owner;
    Model *m;
    int i;
    int t;
    if (!e->timer)
        e->visible = 1;
    else
        e->timer--;
    for (i = 0; i < 8; i++) {
        m = e->part[i];
        switch (i) {
        case 0:
        case 1:
        case 2:
            t = i * 8;
            if (m->active == 0 || !(e->frame > t))
                break;
            m->scale.x += 0.075f;
            m->scale.y = m->scale.z = m->scale.x;
            if (1.0f > m->scale.x)
                break;
            m->color.x *= 0.7f;
            m->color.y = m->color.z = m->color.x;
            if (0.1f > m->color.x)
                m->active = 0;
            break;
        case 3:
            if (e->frame >= 50)
                break;
            if (!(e->frame > 20))
                break;
            m->scale.y += 0.1f;
            if (!(1.0f > m->scale.y))
                m->scale.y = 1.0f;
            break;
        case 4:
        case 5:
        case 6:
        case 7:
            if (!(e->frame > (i - 4) * 5 + 20))
                break;
            m->motion.y -= 15.0f;
            if (0.3f > m->scale.x)
                m->scale.x += 0.08f;
            m->scale.y = m->scale.x;
            if (1.0f > m->color.x) {
                m->color.x += 0.2f;
                m->color.y = m->color.z = m->color.x;
            }
            if (-(o->owner_scale * 210.0f) > m->motion.y) {
                if (m->color.x > 0.0f) {
                    m->color.x -= 0.3f;
                    if (0.0f > m->color.x)
                        m->color.x = 0.0f;
                    m->color.y = m->color.z = m->color.x;
                }
            }
            if (-(o->owner_scale * 280.0f) > m->motion.y) {
                m->motion.y = 0.0f;
                m->scale.x = m->scale.y = 0.0f;
                m->color.x = m->color.y = m->color.z = 0.0f;
            }
            break;
        }
    }
    e->frame++;
    if (e->frame > 180 || o->phase != 0 || o->action == 23 || stage_layout_switching != 0) {
        object_destroy_and_unlink(e);
        return;
    }
    e->position.x = o->position.x;
    e->position.z = o->position.z;
    e->position.y = o->position.y + o->owner_scale * 280.0f;
}

void effect_owner_column_spawn(GamePlayer *p)
{
    Effect *e;
    Model *m;
    int i;
    if ((e = object_create_with_initializer(5, 0, 8)) != 0) {
        e->player = p->player;
        e->update = effect_owner_column_tick;
        e->owner = p;
        e->visible = 0;
        e->kind = 15;
        e->type = 33;
        e->scale.x = e->scale.y = e->scale.z = 1.0f;
        e->position.x = p->position.x;
        e->position.z = p->position.z;
        e->position.y = p->position.y + p->owner_scale * 280.0f;
        e->frame = 0;
        e->timer = 6;
        for (i = 0; i < 8; i++) {
            m = e->part[i];
            switch (i) {
            case 0:
            case 1:
            case 2:
                model_bank_bind_single_part(m, i, 75, effect_model_bank);
                m->active = 1;
                m->flags = 543;
                m->motion.x = m->motion.z = m->motion.y = 0.0f;
                m->scale.x = m->scale.y = m->scale.z = 0.0f;
                m->color.x = m->color.y = m->color.z = 1.0f;
                break;
            case 3:
                model_bank_bind_single_part(m, 0, 88, effect_model_bank);
                m->active = 1;
                m->flags = 543;
                m->motion.x = m->motion.z = m->motion.y = 0.0f;
                m->scale.x = m->scale.z = 1.0f;
                m->scale.y = 0.0f;
                m->color.x = effect_owner_column_colors[player_table[e->player].team].x;
                m->color.y = effect_owner_column_colors[player_table[e->player].team].y;
                m->color.z = effect_owner_column_colors[player_table[e->player].team].z;
                break;
            case 4:
            case 5:
            case 6:
            case 7:
                model_bank_bind_single_part(
                    m, effect_owner_column_frames[player_table[e->player].team], 18,
                    effect_model_bank);
                m->active = 1;
                m->flags = 543;
                m->motion.x = m->motion.z = m->motion.y = 0.0f;
                m->rotation.x = 0x4000;
                m->scale.y = 0.0f;
                m->scale.x = 0.0f;
                m->scale.z = 1.0f;
                m->color.x = m->color.y = m->color.z = 0.0f;
                break;
            }
        }
    }
}
