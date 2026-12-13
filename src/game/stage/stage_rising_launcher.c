/* @unit 0c0e5b60-0c0e5fb0 @fill 00 -extra=a=400 */
#include "ps2_math.h"
#include "ps2_stage.h"
/* Rising launcher part: hop up, settle with a decaying wobble, launch skyward to its per-variant ceiling,
   then drop back beside its owner, steering toward it until it hits the floor or a wall. */
typedef struct Child {
    char pad0[6];
    short flags;
    char pad8[0x78 - 8];
    char axes[0x88 - 0x78];
    float alpha;
} Child;
typedef struct Link {
    short serial;
} Link;
typedef struct Obj {
    signed char active, owner_id, variant;
    char pad3[0x10 - 3];
    struct Obj *owner;
    signed char phase, step;
    char pad16[0x1c - 0x16];
    short timer;
    char pad1e[0x24 - 0x1e];
    short serial;
    char pad26[2];
    Vec3 position;
    int heading;
    char pad38[0x4c - 0x38];
    Vec3 velocity;
    char pad58[4];
    float rate;
    char pad60[0x64 - 0x60];
    char sound[0xa4 - 0x64];
    int contact;
    signed char hidden;
    char pada9[3];
    short kind;
    char padae[0xc0 - 0xae];
    int count;
    Child *children[2];
    char padcc[0x126 - 0xcc];
    signed char landed;
    char pad127[0x12a - 0x127];
    short glow;
    char pad12c[0x131 - 0x12c];
    signed char wall_x, wall_z;
    char pad133[0x136 - 0x133];
    signed char glow_step;
    char pad137[0x41c - 0x137];
    Link link;
} Obj;
extern StageControl stage_control;
#define ROUND_ACTIVE (stage_control.controllers[16])
extern void actor_build_axis_flags(void *, void *);
extern void object_destroy_and_unlink(Obj *);
extern float math_cos_angle16(int);
extern float math_sin_angle16(int);
extern void audio_send_indexed_command_pair(int, Vec3 *);
extern void matrix_extract_translation_vec3(void *, Vec3 *);
extern void actor_select_stage_animation(Obj *, int);
extern float vector3_normalize_and_get_length(Vec3 *);
extern void vec3_scale_components(Vec3 *, float, float, float);
extern int collision_region_find_by_kind(Obj *, int);
extern void effect_spawn_at_position(int, Vec3 *);
extern int collision_body_rising(Obj *);
extern void effect_puff_sequence_spawn_raised(Vec3 *);
extern void audio_play_flat_effect(int);

void stage_rising_launcher_tick(Obj *p)
{
    Link *l = &p->link;
    int i;
    Child *c;
    Vec3 dir;
    switch (p->phase) {
    case 0:
        p->phase++;
        p->step = 0;
        p->hidden = 1;
        p->timer = 20;
        p->kind = 3;
        for (i = 0; i < p->count; i++) {
            actor_build_axis_flags(&p->children[i]->flags, p->children[i]->axes);
        }
    case 1:
        switch (p->step) {
        case 0:
            if (!ROUND_ACTIVE) {
                object_destroy_and_unlink(p);
                break;
            }
            p->position.y += 5.0f;
            if (--p->timer <= 0) {
                p->timer = 20;
                p->rate = p->position.y;
                p->step++;
            }
            break;
        case 1:
            if (!ROUND_ACTIVE) {
                object_destroy_and_unlink(p);
                break;
            }
            p->position.y =
                p->rate + 10.0f * ((float)p->timer / 20.0f * math_sin_angle16(p->timer << 13));
            if (--p->timer <= 0) {
                p->timer = 20;
                p->step++;
            }
            break;
        case 2:
            if (!ROUND_ACTIVE) {
                object_destroy_and_unlink(p);
                break;
            }
            if (--p->timer <= 0) {
                audio_send_indexed_command_pair(68, &p->position);
                p->velocity.y = 10.0f;
                p->rate = 0.3f;
                p->children[1]->flags = 31;
                matrix_extract_translation_vec3(p->sound, &p->position);
                p->contact = 0;
                p->glow = 15;
                p->glow_step = 0;
                p->step++;
            }
            break;
        case 3:
            p->velocity.y += p->rate;
            p->position.y += p->velocity.y;
            if (p->position.y > 200.0f * p->variant + 3000.0f) {
                p->position.y = 200.0f * p->variant + 3000.0f;
                p->step++;
            }
            p->timer++;
            p->children[1]->alpha = 0.5f + 0.5f * (p->timer & 1);
            break;
        case 4:
            if (l->serial == p->owner->serial) {
                if (p->owner->step > 1) {
                    p->step++;
                    p->velocity.x = p->velocity.y = p->velocity.z = 0.0f;
                    p->rate = -0.3f;
                    p->position.z =
                        p->owner->position.z + 150.0f * math_cos_angle16(p->variant * 18204);
                    p->position.x =
                        p->owner->position.x + 150.0f * math_sin_angle16(p->variant * 18204);
                    p->heading = 0x8000;
                    p->landed = 0;
                    actor_select_stage_animation(p, 3);
                    p->glow = 15;
                    p->glow_step = 0;
                }
            } else
                object_destroy_and_unlink(p);
            break;
        case 5:
            p->timer++;
            p->children[1]->alpha = 0.5f + 0.5f * (p->timer & 1);
            p->velocity.y += p->rate;
            if (!(p->velocity.y > -30.0f))
                p->velocity.y = -30.0f;
            p->position.y += p->velocity.y;
            if (p->owner) {
                if (l->serial != p->owner->serial)
                    p->owner = 0;
                else {
                    dir.x = p->owner->position.x - p->position.x;
                    dir.z = p->owner->position.z - p->position.z;
                    dir.y = 0.0f;
                    vector3_normalize_and_get_length(&dir);
                    vec3_scale_components(&dir, 1.0f, 1.0f, 1.0f);
                    p->velocity.x = dir.x;
                    p->velocity.z = dir.z;
                    p->position.x += p->velocity.x;
                    p->position.z += p->velocity.z;
                }
            }
            if (collision_region_find_by_kind(p, 2)) {
                effect_spawn_at_position(4, &p->position);
                object_destroy_and_unlink(p);
                break;
            }
            if (p->wall_x || p->wall_z || collision_body_rising(p)) {
                effect_puff_sequence_spawn_raised(&p->position);
                if (p->variant & 1)
                    audio_play_flat_effect(209);
                else
                    audio_play_flat_effect(208);
                object_destroy_and_unlink(p);
            }
            break;
        }
        break;
    }
}
