/* @unit 0c0dbc28-0c0dbe00 @fill 00 */
#include "ps2_math.h"
extern char stage_round_marker_positions[];
extern char stage_round_marker_angles[];
/* Spawn a stage-2 marker object of a variant; it sits at its table position and angle, appears after a
   delay (1 frame, or 360 for variants 2+), then follows the stage until triggered. */
typedef struct Obj Obj;
struct Obj {
    signed char active, owner, variant;
    char pad3;
    void (*callback)(Obj *);
    char pad8[20 - 8];
    signed char state;
    char pad15[28 - 21];
    short timer;
    char pad1e[0x28 - 0x1e];
    Vec3 position;
    int pitch, heading, spin;
    Vec3 scale;
    char pad4c[0xa8 - 0x4c];
    signed char visible, layer;
    char padaa[2];
    short draw;
    char padae[300 - 0xae];
    short link;
    char pad12e[306 - 302];
    signed char triggered;
};
extern signed char stage_area;
extern int common_model_bank;
extern int model_bank_get_part_count(int, int);
extern Obj *object_create_with_initializer(int, int, int);
extern int model_bank_bind_object_parts(Obj *, int, int);
extern void object_destroy_and_unlink(Obj *);
extern void collision_body_config_set(Obj *, int, int, int, int, int, int, int);
extern void round_request_push(Obj *, Vec3);
extern void stage_spawn_descending_item(Obj *);
#define MARK_POS ((Vec3 *)stage_round_marker_positions)
#define MARK_ANGLE ((int *)stage_round_marker_angles)
void stage_update_round_marker(Obj *o);

void stage_spawn_round_marker(Obj *source, int variant)
{
    Obj *o =
        object_create_with_initializer(2, 0, model_bank_get_part_count(131, common_model_bank));
    if (o) {
        o->callback = stage_update_round_marker;
        o->owner = -1;
        o->variant = variant;
        o->pitch = o->spin = o->heading = 0;
        o->scale.x = o->scale.z = o->scale.y = 1.0f;
        model_bank_bind_object_parts(o, 131, common_model_bank);
        o->draw = 31;
        o->layer = 33;
    }
}

void stage_update_round_marker(Obj *o)
{
    if (stage_area != 2) {
        object_destroy_and_unlink(o);
        return;
    }
    switch (o->state) {
    case 0:
        o->position = MARK_POS[o->variant % 2];
        o->heading = (int)((float)MARK_ANGLE[o->variant % 2] * 65536.0f / 360.0f);
        {
            o->timer = o->variant >= 2 ? 360 : 1;
            goto advance;
        }
    advance:
        o->state++;
    case 1:
        if (--o->timer == 0) {
            o->visible = 1;
            collision_body_config_set(o, 2, 11, 1, 16, 0, 0, -17);
            o->link = -1;
            o->triggered = 0;
            o->state++;
        }
        break;
    case 2:
        round_request_push(o, o->position);
        if (o->triggered) {
            stage_spawn_descending_item(o);
            o->state++;
        }
        break;
    default:
        object_destroy_and_unlink(o);
        break;
    }
}
