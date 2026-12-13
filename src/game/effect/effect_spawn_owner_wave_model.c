/* @unit 0c1362e4-0c1366b0 @fill 00 */
#include "ps2_math.h"
#include "ps2_actor.h"
/* Owner wave model effect: spawn, per-channel wave animation, and the owner-following state tick. */
typedef struct {
    signed char flag;
    char pad1[5];
    short mask;
    void *buf;
    char pad12[120];
    Vec3 scale;
    char area[8];
} Part;
typedef struct {
    int pad0;
    int toggle;
    int angle;
    int cur;
} Wave;
typedef struct Obj Obj;
struct Obj {
    signed char active, id, variant;
    char pad3;
    void (*callback)(Obj *);
    char pad8[8];
    Obj *owner;
    signed char state, pad21, phase;
    char pad23[5];
    short timer;
    char pad30[10];
    Vec3 position;
    Ang3 rotation;
    Vec3 scale;
    char pad76[0xa8 - 76];
    signed char visible;
    unsigned char s169;
    char pad170[2];
    short fade;
    char pad174[0xc4 - 174];
    Part *parts[8];
    char pad228[1052 - 228];
    Wave wave;
    char pad1068[0x3715 - 1068];
    signed char action;
};
typedef struct {
    char pad[0xcc];
    char *model;
    char rest[0x3938 - 0xd0];
} PlayerSlot;
extern GamePlayer player_table[];
#define player_table ((PlayerSlot *)player_table) /* this unit's view */
extern void matrix_extract_origin_thunk(void *, Vec3 *);
extern float math_cos_angle16(int);
extern void object_destroy_and_unlink(Obj *);
typedef struct {
    char pad[268];
    void **anim;
} Res;
extern Res *player_effect_model_banks[];
extern Obj *object_create_with_initializer(int, int, int);
extern int model_bank_bind_part_origin(Part *, int, int, int);
extern void *memcpy(void *, const void *, unsigned long);
extern int mesh_stream_begin_edit(void *, void *);
extern int mesh_stream_next_record(void);
extern int mesh_stream_read_first_vector(Vec3 *);
extern int mesh_stream_write_first_vector(Vec3 *);
extern float math_sin_angle16(int);
void effect_wave_model_follow_tick(Obj *);

void effect_spawn_owner_wave_model(Obj *owner, int variant)
{
    Obj *o;
    Part *p;
    if ((o = object_create_with_initializer(5, 2, 1)) != 0) {
        o->callback = effect_wave_model_follow_tick;
        o->position = owner->position;
        o->id = owner->id;
        o->variant = variant;
        o->rotation = owner->rotation;
        o->scale.x = o->scale.y = o->scale.z = 0.1f;
        o->visible = 1;
        o->fade = 31;
        o->s169 = 33;
        o->owner = owner;
        model_bank_bind_part_origin(o->parts[0], 0, 7, (int)player_effect_model_banks[o->id]);
        p = o->parts[0];
        p->flag = 1;
        p->mask = 31;
        memcpy((void *)((int)(p->area + 4) & ~7), p->buf, 0x698);
        p->buf = (void *)((int)(p->area + 4) & ~7);
        p->scale.x = p->scale.y = p->scale.z = 1.0f;
    }
}

void effect_wave_model_channels_tick(Obj *o)
{
    Wave *w = &o->wave;
    Part *p = o->parts[0];
    Vec3 value;
    w->angle += 3640;
    w->cur = w->angle;
    w->toggle = 0;
    mesh_stream_begin_edit(*player_effect_model_banks[o->id]->anim, p->buf);
    while (!mesh_stream_next_record()) {
        mesh_stream_read_first_vector(&value);
        value.y += 30.0f * math_sin_angle16(w->cur);
        mesh_stream_write_first_vector(&value);
        if (w->toggle)
            w->cur += 10922;
        w->toggle = 1 - w->toggle;
    }
}

void effect_wave_model_follow_tick(Obj *o)
{
    Obj *owner = o->owner;
    o->visible = owner->visible;
    switch (o->state) {
    case 0:
        o->state++;
        switch (o->variant) {
        case 0:
        case 1:
            o->timer = 0;
            break;
        case 2:
            o->timer = 70;
            break;
        case 3:
        case 4:
            o->timer = 600;
            break;
        }
    case 1:
        effect_wave_model_channels_tick(o);
        switch (o->variant) {
        case 0:
        case 1:
            o->rotation = owner->rotation;
            o->position = owner->position;
            o->timer++;
            if (owner->action != 26 || owner->phase >= 2)
                o->state++;
            break;
        case 2:
            o->rotation = owner->rotation;
            matrix_extract_origin_thunk(player_table[owner->id].model + 40, &o->position);
            o->position.y -= 28.0f;
            o->position.x += 30.0f * math_sin_angle16(o->rotation.y + 0x4000);
            o->position.z += 30.0f * math_cos_angle16(o->rotation.y + 0x4000);
            if (--o->timer == 0 || owner->action != 19)
                o->state++;
            break;
        case 3:
            o->rotation = owner->rotation;
            matrix_extract_origin_thunk(player_table[owner->id].model + 40, &o->position);
            o->position.y -= 35.0f;
            if (--o->timer == 0 || owner->action != 20)
                o->state++;
            break;
        case 4:
            o->rotation = owner->rotation;
            matrix_extract_origin_thunk(player_table[owner->id].model + 40, &o->position);
            o->position.y -= 10.0f;
            if (--o->timer == 0 || owner->action != 20)
                o->state++;
            break;
        }
        break;
    default:
        object_destroy_and_unlink(o);
        break;
    }
}
