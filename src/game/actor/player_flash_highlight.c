/* @unit 0c1446d8-0c144924 @fill 00 */
#include "ps2_math.h"
#include "ps2_actor.h"
extern char player_flash_tracker_body_config[];
typedef Vec3 Vector;
typedef struct {
    char pad0[6];
    unsigned short flags;
    char pad8[16];
    Vector scale;
    char pad36[4];
    Vector position;
} Model;
typedef struct Obj Obj;
struct Obj {
    signed char active, id;
    char pad2[2];
    void (*callback)(Obj *);
    char pad8[8];
    Obj *owner;
    signed char state;
    char pad21[17];
    signed char linked;
    char pad39;
    Vector position;
    int pitch, heading;
    char pad60[4];
    Vector scale;
    char pad76[164 - 76];
    int counter;
    char pad168;
    signed char priority;
    char pad170[2];
    short flags;
    char pad174[22];
    Model *parts[8];
    char pad228[296 - 228];
    short include, exclude[2], complement;
    signed char flash;
    char pad305;
    signed char event;
    char pad307[352 - 307];
    float height;
    char pad356[1052 - 356];
    float last_height;
    char pad1056[14100 - 1056];
    signed char ready;
    char pad14101[14648 - 14101];
};
extern GamePlayer player_table[];
#define player_table ((Obj *)player_table) /* this unit's view */
extern int player_check_active_slot_status(void);
extern float player_apply_scaled_action_damage(Obj *, int, float);
extern void player_init_health_for_stage_tier(Obj *, int);
extern Obj *object_create_with_initializer(int, int, int);
extern void collision_body_config_copy(Obj *, void *);
extern void matrix_extract_translation_vec3(Vector *, Vector *);
extern void vec3_transform_point_with_matrix(Vector *, Vector *);
extern int math_atan2_angle16(float, float);
extern float math_signed_sqrt(float);

void player_model_highlight(Obj *o, int on)
{
    Model *m = player_table[o->id].parts[0];
    if (on) {
        m->flags |= 512;
        m->scale.x = 1.0f;
        m->scale.y = m->scale.z = 0.3f;
    } else {
        m->flags &= ~512;
    }
}

void player_flash_countdown_tick(Obj *o)
{
    float *last = &o->last_height;
    if (o->event) {
        o->event = 0;
        if (player_check_active_slot_status())
            o->flash = 0;
        else
            o->flash = 10;
        player_apply_scaled_action_damage(o, 3, *last - o->height);
        player_init_health_for_stage_tier(o, 3);
        *last = o->height;
    }
    if (o->flash > 0) {
        player_model_highlight(o, 1);
        o->flash--;
    } else
        player_model_highlight(o, 0);
}

void player_flash_tracker_tick(Obj *e);

void player_flash_tracker_create(Obj *owner)
{
    Obj *e;
    if ((e = object_create_with_initializer(2, 0, 0)) != 0) {
        e->callback = player_flash_tracker_tick;
        e->id = owner->id;
        e->flags = 15;
        e->priority = 0;
        e->owner = owner;
        e->scale.x = e->scale.y = e->scale.z = 1.0f;
        collision_body_config_copy(e, (void *)player_flash_tracker_body_config);
        e->include = 1 << e->id;
        e->exclude[0] = ~(1 << e->id) & e->exclude[0];
        e->exclude[1] = ~(1 << e->id) & e->exclude[1];
        e->complement = ~(1 << e->id);
        player_init_health_for_stage_tier(e, 3);
        {
            float *last = &e->last_height;
            *last = e->height;
        }
    }
}

void player_flash_tracker_tick(Obj *e)
{
    Vector dir;
    Vector *src;
    switch (e->state) {
    case 0:
        if (!e->owner->ready)
            break;
        e->state++;
        e->linked = 1;
        e->counter = 0;
    case 1:
        player_flash_countdown_tick(e);
        src = &e->owner->parts[0]->position;
        matrix_extract_translation_vec3(src, &e->position);
        dir.x = dir.y = 0.0f;
        dir.z = 1.0f;
        vec3_transform_point_with_matrix(&dir, src);
        e->heading = math_atan2_angle16(dir.x, dir.z);
        e->pitch = math_atan2_angle16(-dir.y, math_signed_sqrt(dir.x * dir.x + dir.z * dir.z));
        break;
    }
}
