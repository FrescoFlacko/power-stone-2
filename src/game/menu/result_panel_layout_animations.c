/* @unit 0c0313e0-0c031a94 @fill 00 -extra=a=400 */
#include "ps2_math.h"
#include "ps2_render.h"
#include "ps2_menu.h"
#include "ps2_result.h"
/* Result screen: spawn the static panel parts listed in a 28-byte layout table, and two table-driven
   paired-part animations (seven captions and two banners): place both parts from the entry, open, fade
   and slide them, then finish. */
typedef MenuBanner Layout;
typedef ModelPart Sprite;
typedef ResultPanelObject Panel;
extern Layout result_panel_static_parts[11]; /* static panel parts */
extern Layout result_panel_captions[7]; /* captions */
extern Layout result_panel_banners[2]; /* banners */
#define STATIC_PARTS result_panel_static_parts
#define CAPTIONS result_panel_captions
#define BANNERS result_panel_banners
extern int banner_model_bank; /* result sprite bank */
Panel *object_create_with_initializer(int, int, int);
int model_bank_get_part_count(int, int);
int model_bank_bind_object_parts(Panel *, int, int);
int model_bank_bind_single_part(Sprite *, int, int, int);
void object_destroy_and_unlink(Panel *);
void actor_tick_phase_timer(Panel *);
void result_tick_caption_pair(Panel *);
void result_tick_panel_banner_pair(Panel *);

void result_spawn_static_panels(void)
{
    int i;
    Panel *p;
    Panel *created;
    int n, parts;

    for (i = 0; i < 11; i++) {
        n = STATIC_PARTS[i].group / 2;
        parts = model_bank_get_part_count(n, banner_model_bank);
        if (parts < 0)
            return;
        if ((created = object_create_with_initializer(8, 0, parts)) != 0) {
            p = created;
            model_bank_bind_object_parts(p, n, banner_model_bank);
            p->update = actor_tick_phase_timer;
            p->depth = 31;
            p->kind = 33;
            p->index = 0;
            p->sx = p->sy = p->sz = 0.05f;
            p->position = STATIC_PARTS[i].position;
        }
    }
}

void result_tick_caption_pair(Panel *p)
{
    Sprite *o, *o2;
    Layout *tbl;
    float step;
    switch (p->phase) {
    case 0:
        p->active = 1;
        p->depth = 15;
        p->kind = 33;
        p->timer = 1;
        p->phase++;
    case 1:
        step = 0.04f;
        switch (p->step) {
        case 0:
            if (!--p->timer) {
                tbl = CAPTIONS;
                o = p->part[0];
                o->active = 0;
                o->flags = 287;
                o->position = tbl[p->index].position;
                o->scale = tbl[p->index].scale;
                o2 = p->part[1];
                model_bank_bind_single_part(o2, 1, tbl[p->index].group, banner_model_bank);
                o2->active = 0;
                o2->flags = 799;
                o2->position = tbl[p->index].position;
                o2->scale = tbl[p->index].scale;
                o2->red = 1.0f;
                o2->green = 0.0f;
                o2->blue = 0.0f;
                p->timer = 1;
                p->step++;
            }
            break;
        case 1:
            if (!--p->timer) {
                p->part[0]->active = 1;
                p->part[1]->active = 1;
                p->part[0]->position.z = 0.0f;
                p->part[1]->position.z = 0.0f;
                p->part[1]->scale.z = 0.3f;
                p->timer = 25;
                p->step++;
            }
            break;
        case 2:
            p->part[0]->position.z -= 0.2f;
            p->part[1]->position.z -= 0.2f;
            if (!--p->timer) {
                p->part[0]->active = 1;
                p->timer = 10;
                p->step++;
            }
            break;
        case 3:
            p->part[1]->scale.z -= 0.3f / 10;
            if (!--p->timer) {
                p->part[0]->flags = 1823;
                p->part[0]->alpha = 1.0f;
                p->timer = 25;
                p->step++;
            }
            break;
        case 4:
            p->part[0]->green += step;
            p->part[0]->blue += step;
            if (!--p->timer) {
                p->timer = 25;
                p->step++;
            }
            break;
        case 5:
            p->part[0]->alpha -= step;
            if (!--p->timer)
                p->phase++;
            break;
        default:
            break;
        }
        break;
    default:
        object_destroy_and_unlink(p);
    }
}

void result_spawn_caption_pairs(void)
{
    Panel *p;
    int i, resource;

    for (i = 0; i < 7; i++) {
        resource = CAPTIONS[i].model;
        model_bank_get_part_count(resource, banner_model_bank);
        if ((p = object_create_with_initializer(8, 0, 2)) != 0) {
            model_bank_bind_object_parts(p, resource, banner_model_bank);
            p->update = result_tick_caption_pair;
            p->index = i;
        }
    }
}


void result_tick_panel_banner_pair(Panel *p)
{
    Sprite *o, *o2;
    Layout *tbl;
    switch (p->phase) {
    case 0:
        p->active = 1;
        p->depth = 15;
        p->kind = 33;
        p->timer = 1;
        p->phase++;
    case 1:
        switch (p->step) {
        case 0:
            if (--p->timer)
                return;
            tbl = BANNERS;
            o = p->part[0];
            o->active = 0;
            o->flags = 287;
            o->position = tbl[p->index].position;
            o->scale = tbl[p->index].scale;
            o2 = p->part[1];
            model_bank_bind_single_part(o2, 0, tbl[p->index].group, banner_model_bank);
            o2->active = 0;
            o2->flags = 799;
            o2->position = tbl[p->index].position;
            o2->scale = tbl[p->index].scale;
            o2->red = 0.1f;
            o2->green = 0.1f;
            o2->blue = 0.1f;
            p->timer = p->index * 10 + 1;
            p->step++;
            return;
        case 1:
            if (--p->timer)
                return;
            p->part[0]->active = 1;
            p->part[1]->active = 0;
            p->part[0]->position.z = 0.1f;
            p->part[1]->position.z = 0.0f;
            p->part[1]->scale.z = 1.0f;
            p->step++;
            return;
        case 2:
            p->part[0]->position.z -= 0.2f;
            p->part[1]->position.z -= 0.2f;
            if (p->part[1]->position.z > -5.0f)
                return;
            p->timer = 11 - p->index * 10;
            p->step++;
            return;
        case 3:
            if (--p->timer)
                return;
            p->part[1]->active = 1;
            p->timer = 5;
            p->step++;
            return;
        case 4:
            p->part[0]->position.x -= 0.01f;
            p->part[0]->position.y += 0.01f;
            p->part[1]->position.x += 0.01f;
            p->part[1]->position.y -= 0.01f;
            if (--p->timer)
                return;
            p->timer = 70;
            p->step++;
            return;
        case 5:
            if (--p->timer)
                return;
            p->phase++;
            return;
        }
        break;
    default:
        object_destroy_and_unlink(p);
    }
}

void result_spawn_panel_banner_pairs(void)
{
    Panel *p;
    int i, resource;

    for (i = 0; i < 2; i++) {
        resource = BANNERS[i].model;
        model_bank_get_part_count(resource, banner_model_bank);
        if ((p = object_create_with_initializer(8, 0, 2)) != 0) {
            model_bank_bind_object_parts(p, resource, banner_model_bank);
            p->update = result_tick_panel_banner_pair;
            p->index = i;
        }
    }
}
