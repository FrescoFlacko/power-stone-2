/* @unit 0c0f4f28-0c0f5264 @fill 00 -extra=a=400 */
#include "ps2_math.h"
/* Dropping stage block: wait its per-variant delay, slam down raising a line of dust and shaking the screen,
   then when the round passes its variant, rattle and rise out of the stage. */
typedef struct Model {
    char pad0[0x28];
    Vec3 position;
    char pad34[0x6c - 0x34];
    Vec3 offset;
} Model;
typedef struct Obj {
    signed char active, owner, variant;
    char pad3[0x14 - 3];
    signed char phase, step, sub;
    char pad17[0x1c - 0x17];
    short timer, rattle;
    char pad20[0x28 - 0x20];
    Vec3 position;
    char pad34[0xa8 - 0x34];
    signed char hidden;
    char pada9[0xc4 - 0xa9];
    Model *models[1];
} Obj;
extern Vec3 stage_drop_block_positions[];
extern short stage_drop_block_timers[];
extern signed char stage_control_mode;
extern void matrix_extract_translation_vec3(Vec3 *, Vec3 *);
extern void smoke_puff_spawn_rgb_with_vel(Vec3 *, Vec3 *, float, float, float, float);
extern void audio_send_indexed_command_pair(int, Vec3 *);
extern void camera_all_slots_start_shake(int, int, int, int, int);
extern void vib_players_start_pattern_ungated(int);
extern void object_destroy_and_unlink(Obj *);
void stage_drop_block_dust(Obj *p)
{
    Vec3 pos, vel, origin;
    int i;
    matrix_extract_translation_vec3(&p->models[0]->position, &origin);
    for (i = 0; i < 1110; i += 111) {
        pos = origin;
        pos.x += (float)i + -500.0f;
        vel.x = vel.z = 0.0f;
        vel.y = 1.0f;
        smoke_puff_spawn_rgb_with_vel(&pos, &vel, 0.63f, 0.58f, 0.44f, 3.0f);
    }
}

void stage_drop_block_tick(Obj *p)
{
    switch (p->phase) {
    case 0:
        p->phase++;
        p->hidden = 1;
        p->position = stage_drop_block_positions[p->variant];
        p->timer = stage_drop_block_timers[p->variant];
    case 1:
        switch (p->step) {
        case 0:
            if (--p->timer <= 0) {
                p->step++;
                p->sub = 0;
            }
            break;
        case 1:
            p->position.y -= 100.0f;
            if (!(p->position.y > stage_drop_block_positions[p->variant].y - 1000.0f)) {
                p->position.y = stage_drop_block_positions[p->variant].y - 1000.0f;
                p->step++;
                audio_send_indexed_command_pair(76, &p->position);
                camera_all_slots_start_shake(2, 30, 256, 30, 0);
                vib_players_start_pattern_ungated(21);
                stage_drop_block_dust(p);
            }
            break;
        case 2:
            if (stage_control_mode > p->variant) {
                p->step++;
                p->sub = 0;
            }
            break;
        case 3:
            switch (p->sub) {
            case 0:
                p->sub++;
                p->rattle = 120;
                audio_send_indexed_command_pair(75, &p->position);
                break;
            case 1:
                if (p->rattle & 2)
                    p->models[0]->offset.x += 0.5f;
                else
                    p->models[0]->offset.x -= 0.5f;
                if (p->rattle & 4)
                    p->models[0]->offset.z += 0.5f;
                else
                    p->models[0]->offset.z -= 0.5f;
                if (--p->rattle <= 0) {
                    p->sub++;
                    p->rattle = 0;
                    p->models[0]->offset.x = p->models[0]->offset.z = 0.0f;
                }
                p->position.y += 2.5f;
                break;
            case 2:
                p->rattle++;
                if (p->rattle & 2)
                    p->models[0]->offset.x += 0.5f;
                else
                    p->models[0]->offset.x -= 0.5f;
                if (p->rattle & 4)
                    p->models[0]->offset.z += 0.5f;
                else
                    p->models[0]->offset.z -= 0.5f;
                p->position.y += 5.0f;
                if (p->position.y > 5000.0f) {
                    p->step++;
                    p->models[0]->offset.x = p->models[0]->offset.z = 0.0f;
                }
                break;
            }
            break;
        default:
            p->phase++;
            p->step = 0;
            break;
        }
        break;
    default:
        object_destroy_and_unlink(p);
        break;
    }
}
