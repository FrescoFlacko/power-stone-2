/* @unit 0c0e48b8-0c0e4ce8 @fill 00 -extra=a=400 */
#include "ps2_math.h"
typedef struct {
    char pad0[6];
    short flags;
    char pad8[112];
    int rotation[3];
} StagePart;
typedef struct {
    char pad0[1];
    signed char player, kind;
    char pad3[17];
    signed char phase, subphase;
    char pad22[6];
    short timer;
    char pad30[10];
    Vec3 position;
    int rotation[3];
    char pad64[24];
    Vec3 origin;
    char pad100[68];
    signed char visible;
    char pad169[3];
    short axis;
    char pad174[18];
    int part_count;
    StagePart *parts[25];
    short impulse_x, impulse_y, impulse_z, impulse_w;
    signed char trigger, contact, reverse;
    char pad307[45];
    float opacity;
} StageProp;

extern StageProp stage_control;
extern int stage_prop_slide_item_kinds[3];
extern float stage_prop_slide_opacity;

void actor_build_axis_flags(short *, int *);
void stage_item_pool_add_kind_range(int, int);
void stage_item_pool_remove_kind_range(int, int);
float math_cos_angle16(int);
void effect_spawn_debris_burst(Vec3 *, int);
void audio_send_indexed_command_pair(int, Vec3 *);
void vib_players_start_pattern(int);
void object_destroy_and_unlink(StageProp *);

void stage_prop_slide_respawn_update(StageProp *p)
{
    int i;
    int n;
    int k;
    int *t;

    switch (p->phase) {
    case 0:
        p->phase++;
        p->visible = 0;
        p->origin = p->position;
        p->position.x += 1300.0f;
        if (stage_control.subphase >= 21) {
            p->subphase = 4;
            p->visible = 1;
            p->opacity = stage_prop_slide_opacity;
            return;
        }
        actor_build_axis_flags(&p->axis, p->rotation);
        for (i = 0; i < p->part_count; i++) {
            actor_build_axis_flags(&p->parts[i]->flags, p->parts[i]->rotation);
        }
    case 1:
        switch (p->subphase) {
        case 0:
            if (stage_control.subphase == 18) {
                p->subphase++;
                p->visible = 1;
                p->position.z -= -((float)stage_control.timer * 5.0f);
                p->impulse_x = 64;
                p->impulse_y = 0;
                p->impulse_z = 0;
                p->impulse_w = -17;
            }
            break;
        case 1:
            p->position.z += -5.0f;
            if (stage_control.subphase == 19) {
                p->subphase++;
                p->timer = 0;
            }
            break;
        case 2:
            p->position.z += -5.0f;
            p->position.y = p->origin.y + math_cos_angle16(p->timer << 13) * 8.0f;
            p->timer++;
            if (stage_control.subphase == 20) {
                p->subphase++;
                p->timer = 32;
            }
            if (p->kind >= 32) {
                if (p->timer > (p->kind - 32) * 90) {


                    effect_spawn_debris_burst(&p->position, 1);
                    audio_send_indexed_command_pair(64, &p->position);
                    vib_players_start_pattern(16);
                    object_destroy_and_unlink(p);
                }
            }
            break;
        case 3:
            p->position.y =
                p->origin.y + math_cos_angle16(p->timer << 13) * ((float)p->timer / 4.0f);
            p->timer--;
            if (p->timer <= 0) {
                p->subphase++;
                p->position.y = p->origin.y;
                p->impulse_z = 1344;
                p->opacity = stage_prop_slide_opacity;
                for (n = 0, k = 6, t = stage_prop_slide_item_kinds; n < 3U;
                     n++, k = k + 1, t = t + 1) {
                    if (p->kind != *t)
                        continue;
                    stage_item_pool_add_kind_range(k, k);
                }
            }
            break;
        case 4:
            if (p->opacity <= 0.0f) {
                effect_spawn_debris_burst(&p->position, 0);
                audio_send_indexed_command_pair(44, &p->position);
                p->impulse_z = 0;
                p->impulse_w = 0;
                p->visible = 0;
                p->phase = 2;
                p->subphase = 0;
                n = 0U;
                for (k = 6, t = stage_prop_slide_item_kinds; n < 3U; n++, k = k + 1, t = t + 1) {
                    if (p->kind != *t)
                        continue;
                    stage_item_pool_remove_kind_range(k, k);
                }
            }
            break;
        }
        break;
    case 2:
        switch (p->subphase) {
        case 0:
            p->timer = 300;
            p->subphase++;
        case 1:
            if (--p->timer > 0)
                break;
            p->visible = 1;
            p->opacity = stage_prop_slide_opacity;
            if (p->kind < 10) {
                p->position.y = p->origin.y - 500.0f;
                p->timer = 120;
            } else {
                p->position.y = p->origin.y - 1000.0f;
                p->timer = 240;
            }
            p->impulse_w = -17;
            p->subphase++;
            break;
        case 2:
            if (p->kind < 10)
                p->position.y += 500.0f / 120.0f;
            else
                p->position.y += 1000.0f / 240.0f;
            if (--p->timer > 0)
                break;
            p->position.y = p->origin.y;
            p->impulse_z = 1344;
            p->reverse = 0;
            p->contact = 0;
            p->phase = 1;
            p->subphase = 4;
            for (n = 0, k = 6, t = stage_prop_slide_item_kinds; n < 3U; n++, k = k + 1, t = t + 1) {
                if (p->kind != *t)
                    continue;
                stage_item_pool_add_kind_range(k, k);
            }
            break;
        }
        break;
    }
}
