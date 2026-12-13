/* @unit 0c0d5ce8-0c0d5f44 @fill 00 -extra=a=400 */
#include "ps2_stage_props.h"
#include "ps2_math.h"
/* Stage machinery controller: set up part axes, drive the model, scatter sparks and fire timed burst volleys. */
typedef Vec3i Int3;
typedef struct {
    char data[12];
} Motion;
typedef struct Model {
    char pad0[6];
    short flags;
    int handle;
    char padc[108];
    Int3 rotation;
} Model;
typedef struct Object {
    signed char active, id, kind;
    char pad3[17];
    signed char phase, sub;
    char pad16[6];
    short timer, volleys;
    char pad20[20];
    Int3 rotation;
    char pad40[0xa8 - 0x40];
    signed char visible;
    char pada9[3];
    short flags;
    char padae[18];
    int count;
    Model *parts[16];
} Object;
extern Motion stage_volley_launcher_push_motions[];
extern UvScrollStep stage_volley_launcher_uv_scrolls[];
extern char stage_volley_item_spawn_point[];
typedef struct {
    signed char weight, volleys;
} VolleyPick;
extern VolleyPick stage_volley_picks[4];
extern signed char game_mode;
extern void actor_build_axis_flags(short *, Int3 *);
extern void collision_regions_push_movable_others(Object *, Motion *);
extern void mesh_shift_uv_with_wrap(int, UvScrollStep *);
extern void smoke_puff_spawn_rgb_single(Vec3 *, float, float, float, float);
extern int round_is_active_stage_three(void);
extern int item_spawn_by_type(int, int, int, char *, int);
extern void item_spawn_random_thrown(char *, int, int);
extern int rand(void);

void stage_volley_launcher_update(Object *o)
{
    int i;
    Model *part;
    int choice;
    Vec3 position;
    switch (o->phase) {
    default:
        return;
    case 0:
        o->phase++;
        o->sub = 0;
        o->visible = 1;
        o->timer = 0;
        actor_build_axis_flags(&o->flags, &o->rotation);
        for (i = 0; i < o->count; i = i + 1) {
            part = o->parts[i];
            actor_build_axis_flags(&part->flags, &part->rotation);
        }
    case 1:
        break;
    }
    collision_regions_push_movable_others(o, &stage_volley_launcher_push_motions[o->kind]);
    mesh_shift_uv_with_wrap(o->parts[0]->handle, &stage_volley_launcher_uv_scrolls[o->kind]);
    switch (o->kind) {
    case 0:
        o->timer++;
        if (o->timer & 1)
            return;
        position.y = -110.0f;
        position.z = -1170.0f;
        position.x = 740.0f + (220.0f * (((float)(rand() % 16)) / 16.0f));
        smoke_puff_spawn_rgb_single(&position, 1.0f, 1.0f, 1.0f, 2.0f);
        break;
    default:
        if (!round_is_active_stage_three())
            return;
        if (game_mode != 2) {
            o->timer++;
            if (o->timer > 330) {
                item_spawn_by_type(10, 0, 4, stage_volley_item_spawn_point, -1);
                o->timer = 0;
            }
        } else {
            switch (o->sub) {
            case 0:
                if (++o->timer > 420) {
                    choice = rand() % 32;
                    i = 0;
                    while (i < 4) {
                        if (choice < stage_volley_picks[i].weight) {
                            o->volleys = stage_volley_picks[i].volleys;
                            o->sub += 1;
                            return;
                        } else {
                            choice -= stage_volley_picks[i].weight;
                            i++;
                        }
                    }
                }
                break;
            case 1:
                item_spawn_random_thrown(stage_volley_item_spawn_point, 1, 0);
                o->timer = 0;
                if ((--o->volleys) <= 0)
                    o->sub = 0;
                else
                    o->sub++;
                break;
            default:
                o->timer++;
                if (o->timer > 15)
                    o->sub = 1;
            }
        }
    }
}
