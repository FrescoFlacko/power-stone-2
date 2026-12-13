/* @unit 0c0e8190-0c0e83a4 @fill 00 -extra=a=400 */
#include "ps2_math.h"
/* Owner-carried stage piece: ride the owner's anchor, fall when the owner drops, and hand the piece to a player that catches it. */
typedef struct {
    char data[12];
} Motion;
typedef struct Object Object;
struct Object {
    signed char active, id;
    char pad2[2];
    void (*update)(Object *);
    char pad8[8];
    Object *owner;
    signed char phase, sub;
    char pad16[6];
    short timer;
    char pad1e[6];
    short serial;
    char pad26[2];
    Vec3 position;
    char pad34[12];
    Vec3 scale;
    Vec3 velocity;
    char pad58[0x64 - 0x58];
    float anchor[1];
    char pad68[0xa8 - 0x68];
    signed char visible;
    char pada9[3];
    short flags;
    char padae[0x12a - 0xae];
    short collide;
    char pad12c[2];
    unsigned short players;
    char pad130[1];
    signed char hit;
    char pad132[0x41c - 0x132];
    struct {
        short owner;
    } serials;
};
extern Motion stage_carried_piece_release_collision_config[];
extern Motion stage_carried_piece_collision_config[];
extern Vec3 stage_carried_piece_zero_velocity;
extern struct {
    char *definitions[23];
} anim_command_banks;
extern signed char current_stage;
extern Object *object_create_with_initializer(int, int, int);
extern void object_destroy_and_unlink(Object *);
extern void collision_body_config_copy(Object *, Motion *);
extern void matrix_extract_translation_vec3(float *, Vec3 *);
extern void actor_select_stage_animation(Object *, int);
extern void vector3_add_in_place(Vec3 *, Vec3 *);
extern int actor_find_tagged_opponent(Object *);
extern void player_hit_apply_row_with_command(Object *, int, char *);

void stage_carried_piece_tick(Object *o)
{
    int hit;
    short *owner_serial = &o->serials.owner;
    if (*owner_serial != o->owner->serial) {
        object_destroy_and_unlink(o);
        return;
    }
    switch (o->phase) {
    case 0:
        o->phase++;
        o->sub = 0;
        o->visible = 0;
        collision_body_config_copy(o, stage_carried_piece_collision_config);
        o->flags = 1;
    case 1:
        switch (o->sub) {
        case 0:
            matrix_extract_translation_vec3(o->owner->anchor, &o->position);
            if (o->owner->sub < 3)
                return;
            o->sub++;
            collision_body_config_copy(o, stage_carried_piece_release_collision_config);
        case 1:
            if (!(o->owner->velocity.z < 0.0f)) {
                matrix_extract_translation_vec3(o->owner->anchor, &o->position);
                o->velocity = o->owner->velocity;
                return;
            }
            o->sub++;
            o->timer = 60;
            actor_select_stage_animation(o, 8);
            o->collide = -1;
        case 2:
            vector3_add_in_place(&o->position, &o->velocity);
            if (o->hit) {
                if ((hit = actor_find_tagged_opponent(o)) != 0) {
                    o->id = --hit;
                    player_hit_apply_row_with_command(
                        o, hit, anim_command_banks.definitions[(int)(current_stage + 16)] + 100);
                    o->sub++;
                    o->timer = 60;
                    o->players &= ~(1 << hit);
                    return;
                } else
                    break;
            } else
                break;
        default:
            vector3_add_in_place(&o->position, &o->velocity);
            break;
        }
        if (--o->timer <= 0)
            object_destroy_and_unlink(o);
        break;
    }
}

void stage_carried_piece_spawn(Object *owner)
{
    Object *e;
    short *serial;
    e = object_create_with_initializer(2, 0, 0);
    if (!e)
        return;
    {
        e->id = -1;
        e->update = stage_carried_piece_tick;
        e->scale.x = e->scale.y = e->scale.z = 1.0f;
        e->position = owner->position;
        e->velocity = stage_carried_piece_zero_velocity;
        e->owner = owner;
        e->flags = 15;
        serial = (short *)&e->serials;
        *serial = owner->serial;
        collision_body_config_copy(e, stage_carried_piece_collision_config);
    }
}
