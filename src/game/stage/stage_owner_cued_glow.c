/* @unit 0c0e60b0-0c0e648c @fill 00 -extra=a=400 */
#include "ps2_math.h"
#include "ps2_actor.h"
/* Owner-cued glow: wait for the owner to leave its early steps, then circle its two child glows while
   shrinking and pulsing (tracking the nearest player), blink, and retire. */
typedef struct Child {
    char pad0[6];
    short flags;
    char pad8[0x6c - 8];
    Vec3 offset;
    char axes[0x10];
} Child;
typedef struct Link {
    short serial;
} Link;
typedef struct Obj {
    char pad0[0x10];
    struct Obj *owner;
    signed char phase, step;
    char pad16[0x1c - 0x16];
    short timer, counter;
    char pad20[4];
    short serial;
    char pad26[2];
    Vec3 position;
    char axes[0x40 - 0x34];
    Vec3 scale;
    char pad4c[0xa8 - 0x4c];
    signed char hidden;
    char pada9[3];
    short flags;
    char padae[0xb8 - 0xae];
    float glow_a, glow_b;
    int count;
    Child *children[2];
    char padcc[0x41c - 0xcc];
    Link link;
} Obj;
extern GamePlayer player_table[4];
extern float vector3_length(Vec3 *);
extern void vec3_scale_components(Vec3 *, float, float, float);
extern void vector3_add(Vec3 *, Vec3 *, Vec3 *);
extern void actor_build_axis_flags(void *, void *);
extern float math_cos_angle16(int);
extern float math_sin_angle16(int);
extern void audio_send_indexed_command_pair(int, Vec3 *);
extern void object_destroy_and_unlink(Obj *);

void stage_glow_drift_to_nearest_player(Obj *p)
{
    int i, best;
    float d, nearest;
    Vec3 delta, step;
    nearest = 99999.0f;
    for (i = 0; i < 4; i++) {
        if (!player_table[i].present)
            continue;
        delta.x = player_table[i].position.x - p->position.x;
        delta.z = player_table[i].position.z - p->position.z;
        delta.y = 0.0f;
        d = vector3_length(&delta);
        if (nearest > d) {
            nearest = d;
            step = delta;
            best = i;
        }
    }
    nearest = 4.0f / nearest;
    vec3_scale_components(&step, nearest, nearest, nearest);
    vector3_add(&p->position, &p->position, &step);
    p->position.y = player_table[best].position.y;
}

void stage_glow_owner_cued_tick(Obj *p)
{
    Link *l = &p->link;
    int i;
    Child *c;
    float t, value;
    short n;
    switch (p->phase) {
    case 0:
        p->phase++;
        p->step = 0;
        p->hidden = 0;
        p->position.y = 1000.0f;
        p->counter = 0;
        actor_build_axis_flags(&p->flags, p->axes);
        p->flags |= 0x200;
        for (i = 0; i < p->count; i++) {
            actor_build_axis_flags(&p->children[i]->flags, p->children[i]->axes);
        }
    case 1:
        switch (p->step) {
        case 0:
            if (l->serial != p->owner->serial) {
                p->hidden = 1;
                p->step++;
                p->timer = 240;
            } else if (p->owner->step >= 3) {
                p->hidden = 1;
                p->step++;
                p->timer = 240;
            }
            break;
        case 1:
            stage_glow_drift_to_nearest_player(p);
            c = p->children[0];
            c->offset.y = 30.0f;
            p->counter++;
            c->offset.z = (float)p->timer * math_cos_angle16(p->counter << 10);
            c->offset.x = (float)p->timer * math_sin_angle16(p->counter << 10);
            c = p->children[1];
            c->offset.y = p->children[0]->offset.y;
            c->offset.z = -p->children[0]->offset.z;
            c->offset.x = -p->children[0]->offset.x;
            t = (float)p->timer / 240.0f / 2.0f;
            p->scale.y = p->scale.z = p->scale.x =
                1.0f - (t + t * math_cos_angle16(p->timer << 14)) * 0.5f;
            p->glow_a = t + t * math_cos_angle16(p->timer << 14);
            if (p->glow_a > 1.0f)
                p->glow_a = 1.0f;
            if (p->glow_a < 0.0f)
                p->glow_a = 0.0f;
            p->glow_b = t * math_sin_angle16(p->timer << 14) + t;
            if (p->glow_b > 1.0f)
                p->glow_b = 1.0f;
            if (p->glow_b < 0.0f)
                p->glow_b = 0.0f;
            p->timer--;
            if (p->timer == 0) {
                p->timer = 120;
                p->step++;
                p->hidden = 0;
                p->scale.y = p->scale.z = p->scale.x = 1.5f;
                audio_send_indexed_command_pair(74, &p->position);
            }
            break;
        case 2:
            stage_glow_drift_to_nearest_player(p);
            p->timer--;
            if (p->timer & 4)
                p->hidden = 1 - p->hidden;
            if (p->timer == 0) {
                p->timer = 60;
                p->step++;
                p->hidden = 0;
            }
            break;
        case 3:
            p->timer--;
            if (p->timer & 4)
                p->hidden = 1 - p->hidden;
            if (p->timer == 0) {
                p->timer = 10;
                p->step++;
                p->hidden = 0;
            }
            break;
        case 4:
            p->timer--;
            if (p->timer == 0)
                object_destroy_and_unlink(p);
            break;
        }
        break;
    }
}
