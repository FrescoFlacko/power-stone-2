/* @unit 0c031e6c-0c032788 @fill 00 -extra=a=400 */
#include "ps2_math.h"
#include "ps2_render.h"
#include "ps2_menu.h"
#include "ps2_result.h"
/* Result screen paired-part animations driven by consecutive 28-byte layout tables: spawn one panel object
   per entry, then each panel places its two parts from its entry, fades/slides/tilts them and finishes. */
typedef MenuBanner Layout;
typedef ModelPart Sprite;
typedef ResultPanelObject Panel;
extern Layout
    result_rank_banner_layout[7]; /* ranking rows (animated by ui_slide_banner_red_tick) */
extern Layout result_pair_panel_results[8]; /* results */
#define RESULTS result_pair_panel_results
extern Layout result_pair_panel_awards[4]; /* awards */
#define AWARDS result_pair_panel_awards
extern MenuBanner result_title_banner_layout[]; /* title */
extern int banner_model_bank; /* result sprite bank */
Panel *object_create_with_initializer(int, int, int);
int model_bank_get_part_count(int, int);
int model_bank_bind_object_parts(Panel *, int, int);
int model_bank_bind_single_part(Sprite *, int, int, int);
void object_destroy_and_unlink(Panel *);
void ui_slide_banner_red_tick(Panel *);
void result_row_pair_tick(Panel *);
void result_award_pair_tick(Panel *);

void result_rank_banners_spawn(void)
{
    Panel *p;
    int i, resource;

    for (i = 0; i < 7; i++) {
        resource = result_rank_banner_layout[i].model;
        model_bank_get_part_count(resource, banner_model_bank);
        if ((p = object_create_with_initializer(8, 0, 2)) != 0) {
            model_bank_bind_object_parts(p, resource, banner_model_bank);
            p->update = ui_slide_banner_red_tick;
            p->index = i;
        }
    }
}

void result_row_pair_tick(Panel *p)
{
    Sprite *part;
    switch (p->phase) {
    case 0:
        p->active = 1;
        p->depth = 15;
        p->kind = 33;
        p->timer = 1;
        p->phase++;
        /* fall through */
    case 1:
        switch (p->step) {
        case 0:
            if (!--p->timer) {
                if (p->index < 6) {
                    part = p->part[0];
                    part->active = 0;
                    part->flags = 0x11f;
                    part->position = RESULTS[p->index].position;
                    part->scale = RESULTS[p->index].scale;
                    part = p->part[1];
                    model_bank_bind_single_part(part, 1, RESULTS[p->index].group,
                                                banner_model_bank);
                    part->active = 0;
                    part->flags = 0x31f;
                    part->position = RESULTS[p->index].position;
                    part->scale = RESULTS[p->index].scale;
                    part->red = 0.0f;
                    part->green = 0.0f;
                    part->blue = 1.0f;
                } else {
                    part = p->part[0];
                    part->active = 0;
                    part->flags = 0x11f;
                    part->position = RESULTS[p->index].position;
                    part->scale = RESULTS[p->index].scale;
                    part = p->part[1];
                    model_bank_bind_single_part(part, 1, RESULTS[p->index].group,
                                                banner_model_bank);
                    part->active = 0;
                    part->flags = 0x31f;
                    part->position = RESULTS[p->index].position;
                    part->scale = RESULTS[p->index].scale;
                    part->red = 1.0f;
                    part->green = 0.3f;
                    part->blue = 0.0f;
                }
                p->timer = p->index * 5 + 1;
                p->step++;
            }
            /* fall through */
        case 1:
            if (!--p->timer) {
                p->part[0]->active = 1;
                p->part[1]->active = 1;
                p->part[0]->position.z = 0.0f;
                p->part[1]->position.z = 0.0f;
                p->part[1]->scale.z = 1.0f;
                p->step++;
            }
            break;
        case 2:
            p->part[0]->position.z -= 0.2f;
            p->part[1]->position.z -= 0.2f;
            if (!(p->part[1]->position.z > -5.0f)) {
                p->part[0]->active = 1;
                p->step++;
            }
            break;
        case 3:
            p->part[1]->scale.z -= 0.04f;
            if (p->part[1]->scale.z < 0.0f) {
                p->timer = 60 - p->index * 5;
                p->step++;
            }
            break;
        case 4:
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

void result_rows_spawn(void)
{
    Panel *p;
    int i, resource;

    for (i = 0; i < 8; i++) {
        resource = RESULTS[i].model;
        model_bank_get_part_count(resource, banner_model_bank);
        if ((p = object_create_with_initializer(8, 0, 2)) != 0) {
            model_bank_bind_object_parts(p, resource, banner_model_bank);
            p->update = result_row_pair_tick;
            p->index = i;
        }
    }
}

void result_award_pair_tick(Panel *p)
{
    Sprite *part;
    switch (p->phase) {
    case 0:
        p->active = 1;
        p->depth = 15;
        p->kind = 33;
        p->timer = 1;
        p->phase++;
        /* fall through */
    case 1:
        switch (p->step) {
        case 0:
            if (!--p->timer) {
                part = p->part[0];
                part->active = 0;
                part->flags = 0x11f;
                part->position = AWARDS[p->index].position;
                part->scale = AWARDS[p->index].scale;
                part = p->part[1];
                model_bank_bind_single_part(part, 1, AWARDS[p->index].group, banner_model_bank);
                part->active = 0;
                part->flags = 0x71f;
                part->position = AWARDS[p->index].position;
                part->scale = AWARDS[p->index].scale;
                part->alpha = 1.0f;
                part->red = 1.0f;
                part->green = 0.7f;
                part->blue = 0.0f;
                p->timer = 1;
                p->step++;
            }
            /* fall through */
        case 1:
            if (!--p->timer) {
                p->part[1]->active = 1;
                p->part[1]->scale.z = 0.0f;
                p->step++;
            }
            break;
        case 2:
            p->part[1]->scale.z += 0.05f;
            if (p->part[1]->scale.z > 0.5f) {
                p->part[0]->active = 1;
                p->step++;
            }
            break;
        case 3:
            p->part[1]->scale.z -= 0.05f;
            if (p->part[1]->scale.z < 0.0f) {
                p->part[1]->active = 0;
                p->timer = 60;
                p->step++;
            }
            break;
        case 4:
            if (!--p->timer) {
                p->step++;
            }
            break;
        case 5:
            p->part[1]->alpha -= 0.1f;
            if (p->part[1]->alpha < 0.0f)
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

void result_awards_spawn(void)
{
    Panel *p;
    int i, resource;

    for (i = 0; i < 4; i++) {
        resource = AWARDS[i].model;
        model_bank_get_part_count(resource, banner_model_bank);
        if ((p = object_create_with_initializer(8, 0, 2)) != 0) {
            model_bank_bind_object_parts(p, resource, banner_model_bank);
            p->update = result_award_pair_tick;
            p->index = i;
        }
    }
}

void result_title_pair_tick(Panel *p)
{
    Sprite *part;
    switch (p->phase) {
    case 0:
        p->active = 1;
        p->depth = 15;
        p->kind = 33;
        p->timer = 1;
        p->phase++;
        /* fall through */
    case 1:
        switch (p->step) {
        case 0:
            if (!--p->timer) {
                part = p->part[0];
                part->active = 0;
                part->flags = 0x11f;
                part->position = result_title_banner_layout[p->index].position;
                part->scale = result_title_banner_layout[p->index].scale;
                part = p->part[1];
                model_bank_bind_single_part(part, 1, result_title_banner_layout[p->index].group,
                                            banner_model_bank);
                part->active = 0;
                part->flags = 0x31f;
                part->position = result_title_banner_layout[p->index].position;
                part->scale = result_title_banner_layout[p->index].scale;
                part->red = 1.0f;
                part->green = 0.0f;
                part->blue = 0.0f;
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
            p->part[1]->scale.z -= 0.03f;
            if (!--p->timer) {
                p->part[0]->flags = 0x71f;
                p->part[0]->alpha = 1.0f;
                p->timer = 25;
                p->step++;
            }
            break;
        case 4:
            p->part[0]->green += 0.04f;
            p->part[0]->blue += 0.04f;
            if (!--p->timer) {
                p->timer = 25;
                p->step++;
            }
            break;
        case 5:
            p->part[0]->alpha -= 0.04f;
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
