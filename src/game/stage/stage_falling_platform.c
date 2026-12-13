/* @unit 0c0d8f18-0c0d9238 @fill 00 -extra=a=400 */
#include "ps2_math.h"
/* Falling stage platform: activate near the camera height, shake three times on contact, drop and sink away. */
typedef struct Object {
    signed char active, id, kind;
    char pad3[17];
    signed char phase, sub;
    char pad16[6];
    short timer;
    char pad1e[10];
    Vec3 position;
    char pad34[4];
    int heading;
    char pad3c[0x4c - 0x3c];
    Vec3 velocity, acceleration;
    char pad64[0xa8 - 0x64];
    signed char visible, mode;
    char padaa[2];
    short flags;
    char padae[0x12a - 0xae];
    short collide_c, collide_b, collide_a;
} Object;
extern signed char stage_area;
extern Vec3 stage_falling_platform_positions[];
extern int stage_falling_platform_headings[];
extern float stage_floor_height;
extern void object_destroy_and_unlink(Object *);
extern void actor_select_stage_animation(Object *, int);
extern int collision_regions_query_kind_push_y(Object *, int, int);
extern void audio_send_indexed_command_pair(int, Vec3 *);
extern void stage_grid_fragments_spawn(Object *);

void stage_falling_platform_tick(Object *o)
{
    float y, platform_y;
    if (stage_area > 1) {
        object_destroy_and_unlink(o);
        return;
    }
    switch (o->phase) {
    case 0:
        switch (o->sub) {
        case 0:
            o->flags = 0;
            o->mode = 0;
            o->visible = 0;
            o->collide_a = 0;
            o->collide_b = 0;
            o->collide_c = 0;
            actor_select_stage_animation(o, 3);
            o->position = stage_falling_platform_positions[o->kind];
            o->heading = (int)((float)stage_falling_platform_headings[o->kind] * 65536.0f / 360.0f);
            o->sub++;
        case 1:
            break;
        default:
            return;
        }
        platform_y = o->position.y;
        y = stage_floor_height;
        if (platform_y > y - 1000.0f && y + 1000.0f > platform_y) {
            o->flags = 15;
            o->mode = 33;
            o->visible = 1;
            o->collide_a = 4047;
            o->collide_b = 0;
            o->collide_c = 0;
            o->phase++;
            o->sub = 0;
        }
        break;
    case 1:
        switch (o->sub) {
        case 0:
            if (collision_regions_query_kind_push_y(o, 0, 1)) {
                audio_send_indexed_command_pair(65, 0);
                o->velocity.y = -10.0f;
                o->timer = 30;
                o->sub++;
            }
            break;
        case 1:
            o->position.y += o->velocity.y;
            o->velocity.y -= o->velocity.y / 1.3f;
            if (--o->timer == 0) {
                audio_send_indexed_command_pair(65, 0);
                o->velocity.y = -10.0f;
                o->timer = 15;
                o->sub++;
            }
            break;
        case 2:
            o->position.y += o->velocity.y;
            o->velocity.y -= o->velocity.y / 1.3f;
            if (--o->timer == 0) {
                audio_send_indexed_command_pair(65, 0);
                o->velocity.y = -10.0f;
                o->timer = 15;
                o->sub++;
            }
            break;
        case 3:
            o->position.y += o->velocity.y;
            o->velocity.y -= o->velocity.y / 1.3f;
            if (--o->timer == 0) {
                audio_send_indexed_command_pair(65, 0);
                o->velocity.y = 0.0f;
                o->acceleration.y = -1.0f;
                o->timer = 15;
                o->sub++;
            }
            break;
        case 4:
            o->position.y += o->velocity.y;
            o->velocity.y += o->acceleration.y;
            if (--o->timer == 0) {
                stage_grid_fragments_spawn(o);
                o->visible = 0;
                o->collide_a = 4047;
                o->collide_b = 0;
                o->collide_c = 15;
                o->velocity.y = 0.0f;
                o->acceleration.y = -1.0f;
                o->sub++;
            }
            break;
        case 5:
            o->position.y += o->velocity.y;
            o->velocity.y += o->acceleration.y;
            break;
        }
        platform_y = o->position.y;
        y = stage_floor_height;
        if (!(platform_y > y - 1000.0f && y + 1000.0f > platform_y))
            o->phase++;
        break;
    default:
        object_destroy_and_unlink(o);
    }
}
