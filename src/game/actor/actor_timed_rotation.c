/* @unit 0c0da4fc-0c0da598 @fill EE */
#include "ps2_object.h"
#include "ps2_math.h"
#include "ps2_render.h"
typedef Vec3i Int3;
typedef ModelPart Model;

extern signed char stage_area;
extern void object_destroy_and_unlink(ObjectHead *);
extern int stage_slot_is_claimed(int);
extern void audio_send_indexed_command_pair(int, void *);
extern void stage_slot_release_claim(int);

void actor_tick_timed_rotation(ObjectHead *e)
{
    if (stage_area != 2) {
        object_destroy_and_unlink(e);
        return;
    }
    switch (e->phase) {
    case 0:
        e->visible = 1;
        ++e->phase;
    case 1:
        if (stage_slot_is_claimed(e->kind)) {
            audio_send_indexed_command_pair(67, 0);
            e->timer = 32;
            ++e->phase;
        }
        break;
    case 2:
        e->rotation.y += 1024;
        if (--e->timer == 0) {
            stage_slot_release_claim(e->kind);
            e->phase = 1;
        }
    }
}
