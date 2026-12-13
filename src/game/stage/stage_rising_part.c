/* @unit 0c0d6dfc-0c0d6f70 @fill 00 */
#include "ps2_math.h"
#include "ps2_render.h"
/* Rising stage part: set its scales and lifted start, bob toward its home height (faster while the collision
   query holds), scale with the height above home, then retire after a random countdown once the round ends. */
typedef ModelPart Model;
typedef struct Obj {
    signed char active, owner, variant;
    char pad3[0x14 - 3];
    signed char step;
    char pad15[0x1c - 0x15];
    short timer;
    char pad1e[0x28 - 0x1e];
    Vec3 position;
    char pad34[0x40 - 0x34];
    Vec3 scale;
    Vec3 home;
    char pad58[0xa8 - 0x58];
    signed char hidden;
    char pada9[3];
    short kind;
    char padae[0xb4 - 0xae];
    Vec3 draw_scale;
    char padc0[4];
    Model *model;
} Obj;
extern signed char stage_area;
extern int collision_regions_query_kind_push_y(Obj *, int, int);
extern int rand(void);
extern void object_destroy_and_unlink(Obj *);

void stage_rising_part_tick(Obj *p)
{
    switch (p->step) {
    case 0:
        p->hidden = 1;
        p->scale.x = 1.5f;
        p->scale.y = 1.0f;
        p->scale.z = 1.5f;
        p->kind = 0x21f;
        p->model->scale.x = 1.5f;
        p->model->scale.y = 1.0f;
        p->model->scale.z = 1.5f;
        p->draw_scale.z = 1.0f;
        p->draw_scale.y = 1.0f;
        p->draw_scale.x = 1.0f;
        if (p->variant == 0)
            p->position.x += 100.0f;
        p->position.y += 10.0f;
        p->home = p->position;
        p->step++;
    case 1:
        if (collision_regions_query_kind_push_y(p, 0, 1)) {
            if (p->position.y > p->home.y - 300.0f)
                p->position.y -= 0.25f;
            else
                p->position.y = p->home.y - 300.0f;
        } else {
            if (p->position.y < p->home.y)
                p->position.y += 1.0f;
            else
                p->position.y = p->home.y;
        }
        p->draw_scale.x = p->draw_scale.y = p->draw_scale.z =
            (-p->home.y + p->position.y + 300.0f) / 300.0f;
        if (stage_area > 0) {
            p->timer = rand() % 300;
            p->step++;
        }
        break;
    default:
        if (--p->timer == 0)
            object_destroy_and_unlink(p);
        break;
    }
}
