/* @unit 0c0f6454-0c0f6b1c @fill 00 */
#include "ps2_math.h"
#include "ps2_render.h"
#include "ps2_actor.h"
/* Multipart effect scale, color and rotation phases. */
typedef struct {
    char pad0[0x14];
    signed char state, phase;
    char pad16[0x28 - 0x16];
    Vec3 position;
    int angle[3];
    char pad40[8];
    float speed;
    char pad4c[0xa8 - 0x4c];
    signed char active, padA9, flagAA, flagAB;
    char padAC[0xc4 - 0xac];
    ModelPart *parts[6];
    char padDC[0x12e - 0xdc];
    short flags;
} Effect;
void audio_play_flat_effect(int);
int collision_regions_player_bitmask(Effect *, int);
extern GamePlayer player_table[];
void actor_set_action(GamePlayer *, int, int);
typedef Ang3 Rot;
void effect_spawn_paired_flash(int, Vec3 *, Rot *, Rot *, int, float);
void object_destroy_and_unlink(Effect *);

void effect_multipart_flash_update(Effect *o)
{
    int i, mask;
    ModelPart *p;
    Rot rot;
    Vec3 pos;

    switch (o->state) {
    case 0:
        switch (o->phase) {
        case 0:
            o->phase++;
            o->active = 1;
            o->parts[3]->active = 1;
            p = o->parts[3];
            p->scale.y = p->scale.z = 0.0f;
            p->scale.x = 0.0f;
            audio_play_flat_effect(201);
        case 1:
            o->parts[3]->scale.z += 0.05f;
            p = o->parts[3];
            p->scale.x = p->scale.y = p->scale.z;
            if (!(1.0f > o->parts[3]->scale.z)) {
                o->phase++;
                o->parts[3]->flags |= 512;
                p = o->parts[3];
                p->blue = 1.0f;
                p->green = 1.0f;
                p->red = 1.0f;
                o->parts[0]->active = 1;
                p = o->parts[0];
                p->scale.x = p->scale.y = p->scale.z = 0.0f;
                o->parts[1]->active = 1;
                p = o->parts[1];
                p->scale.z = 0.0f;
                p->scale.x = p->scale.y = 0.0f;
                o->parts[2]->active = 1;
                p = o->parts[2];
                p->scale.z = 0.0f;
                p->scale.x = p->scale.y = 0.0f;
            }
            o->parts[3]->rotation.z += 364;
            break;
        case 2:
            if (o->parts[3]->active) {
                o->parts[3]->blue -= 0.05f;
                if (!(o->parts[3]->blue > 0.0f)) {
                    o->parts[3]->blue = 0.0f;
                    o->parts[3]->active = 0;
                }
                p = o->parts[3];
                p->red = p->green = p->blue;
                o->parts[3]->scale.z += 0.05f;
                p = o->parts[3];
                p->scale.x = p->scale.y = p->scale.z;
            }
            o->parts[2]->scale.z += 0.05f;
            if (!(1.0f > o->parts[2]->scale.z)) {
                o->parts[2]->scale.z = 1.0f;
                o->phase++;
                o->parts[2]->flags |= 512;
                o->parts[2]->red = o->parts[2]->green = o->parts[2]->blue = 1.0f;
                o->parts[4]->active = 1;
                o->parts[4]->flags |= 1024;
                o->parts[4]->alpha = 0.0f;
            }
            o->parts[0]->scale.x = o->parts[0]->scale.y = o->parts[0]->scale.z =
                o->parts[1]->scale.x = o->parts[1]->scale.y = o->parts[1]->scale.z =
                    o->parts[2]->scale.x = o->parts[2]->scale.y = o->parts[2]->scale.z;
            o->parts[3]->rotation.z += 364;
            o->parts[0]->rotation.z += 364;
            o->parts[2]->rotation.z += 364;
            o->parts[1]->rotation.z -= 364;
            break;
        case 3:
            o->parts[4]->alpha += 0.06f;
            if (!(1.0f > o->parts[4]->alpha))
                o->parts[4]->alpha = 1.0f;
            o->parts[2]->blue -= 0.05f;
            if (!(o->parts[2]->blue > 0.0f)) {
                o->parts[2]->active = 0;
                o->parts[2]->blue = 0.0f;
                o->state++;
                o->phase = 0;
                o->flags = o->flags | 15;
                rot.y = o->angle[1];
                rot.z = 0;
                rot.x = 0;
                pos = o->position;
                pos.y += 200.0f;
                effect_spawn_paired_flash(0, &pos, &rot, &rot, -1, 0.5f);
            }
            p = o->parts[2];
            p->red = p->green = p->blue;
            o->parts[0]->rotation.z += 364;
            o->parts[1]->rotation.z -= 364;
            o->parts[2]->rotation.z += 364;
            break;
        }
        break;
    case 1:
        mask = collision_regions_player_bitmask(o, 0);
        if (mask) {
            o->state++;
            o->phase = 0;
            for (i = 0; i < 4; i++) {
                if (mask & (1 << i)) {
                    if (player_table[i].action != 23)
                        actor_set_action(&player_table[i], 23, 7);
                }
            }
        }
        o->parts[0]->rotation.z += 364;
        o->parts[1]->rotation.z -= 364;
        break;
    case 2:
        mask = collision_regions_player_bitmask(o, 0);
        if (mask) {
            for (i = 0; i < 4; i++) {
                if (mask & (1 << i)) {
                    if (player_table[i].action != 23) {
                        actor_set_action(&player_table[i], 23, 7);
                        audio_play_flat_effect(203);
                    }
                }
            }
        }
        switch (o->phase) {
        case 0:
            o->phase++;
            o->parts[2]->active = 1;
            o->parts[2]->scale.x = o->parts[2]->scale.y = o->parts[2]->scale.z = 1.0f;
            o->parts[2]->red = o->parts[2]->green = o->parts[2]->blue = 0.0f;
            o->parts[5]->active = 1;
            o->parts[5]->scale.x = o->parts[5]->scale.y = o->parts[5]->scale.z = 1.05f;
            o->parts[5]->flags |= 512;
            o->parts[5]->red = o->parts[5]->green = o->parts[5]->blue = 0.0f;
            audio_play_flat_effect(203);
            break;
        default:
            o->parts[2]->blue += 0.05f;
            if (!(1.0f > o->parts[2]->blue))
                o->parts[2]->blue = 1.0f;
            p = o->parts[2];
            p->red = p->green = p->blue;
            o->parts[5]->blue += 0.06f;
            p = o->parts[5];
            p->red = p->green = p->blue;
            break;
        }
        o->parts[0]->rotation.z += 1456;
        o->parts[1]->rotation.z -= 1456;
        o->parts[2]->rotation.z = o->parts[0]->rotation.z;
        break;
    case 3:
        switch (o->phase) {
        case 0:
            o->phase++;
            o->flags = 0;
            o->flagAB = o->flagAA = 0;
        case 1:
            o->parts[2]->scale.z -= 0.05f;
            if (!(o->parts[2]->scale.z > 0.0f)) {
                o->phase++;
                o->speed = 0.0f;
                o->parts[3]->active = 1;
                o->parts[3]->scale.x = o->parts[3]->scale.y = o->parts[3]->scale.z = 1.0f;
                p = o->parts[3];
                p->green = p->blue = 0.0f;
                p->red = 0.0f;
                o->parts[0]->active = o->parts[1]->active = o->parts[2]->active = 0;
                o->parts[4]->active = 0;
            }
            o->parts[4]->scale.x = o->parts[4]->scale.y = o->parts[4]->scale.z =
                o->parts[0]->scale.x = o->parts[0]->scale.y = o->parts[0]->scale.z =
                    o->parts[1]->scale.x = o->parts[1]->scale.y = o->parts[1]->scale.z =
                        o->parts[2]->scale.x = o->parts[2]->scale.y = o->parts[2]->scale.z;
            break;
        case 2:
            o->parts[3]->blue += 0.05f;
            p = o->parts[3];
            p->red = p->green = p->blue;
            if (!(1.0f > o->parts[3]->blue))
                o->phase++;
            o->parts[3]->rotation.z += 364;
            break;
        case 3:
            o->parts[3]->scale.z -= 0.05f;
            p = o->parts[3];
            p->scale.x = p->scale.y = p->scale.z;
            if (!(o->parts[3]->scale.z > 0.0f))
                o->phase++;
            o->parts[3]->rotation.z += 1456;
            break;
        default:
            o->state++;
            break;
        }
        o->parts[0]->rotation.z += 1456;
        o->parts[1]->rotation.z -= 1456;
        o->parts[2]->rotation.z = o->parts[0]->rotation.z;
        break;
    default:
        object_destroy_and_unlink(o);
    }
}
