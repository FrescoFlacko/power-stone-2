/* @unit 0c1612a4-0c1614c8 @fill 00 -extra=a=400 */
#include "ps2_math.h"
typedef struct Owner {
    char pad0[28];
    short timer;
    char pad30[4];
    short charge;
    short gauge;
    char pad38[2];
    Vec3 position;
    char pad52[48];
    char transform[64];
    void *model;
    char pada8[0x41d - 0xa8];
    signed char form;
} Owner;
typedef struct Obj Obj;
struct Obj {
    signed char active, id, variant;
    char pad3;
    void (*callback)(Obj *);
    char pad8[8];
    Owner *owner;
    signed char phase, subphase;
    char pad22[6];
    short timer, frame;
    char pad32[8];
    Vec3 position;
    char pad52[0xa8 - 52];
    signed char visible;
    char pada9[0xc4 - 0xa9];
    void *parts[1];
};
extern int charge_gauge_frame_ids[];
extern int banner_model_bank;
extern int model_bank_bind_part_origin(void *, int, int, int);
extern void player_sfx_play(int, int);
extern void matrix_extract_translation_vec3(void *, Vec3 *);
extern void object_destroy_and_unlink(Obj *);

void effect_tick_owner_charge_gauge(Obj *e)
{
    int frame;
    int form;
    signed char show;
    switch (e->phase) {
    case 0:
        e->visible = 0;
        if (e->timer != e->owner->gauge) {
            e->phase++;
            break;
        }
        switch ((show = 1, e->variant)) {
        case 0:
            if (e->owner->charge >= 600)
                break;
            if ((form = e->owner->form) != 2 && form != 4 && form != 5)
                break;
            e->visible = show;
            frame = e->owner->charge / 60;
            {
                void *part = e->parts[0];
                model_bank_bind_part_origin(part, 0, charge_gauge_frame_ids[frame],
                                            banner_model_bank);
            }
            if (frame != e->frame) {
                e->frame = frame;
                player_sfx_play(e->id, 37);
            }
            matrix_extract_translation_vec3(e->owner->transform, &e->position);
            e->position.y += 100.0f;
            break;
        case 1:
            if (e->owner->charge >= 600)
                break;
            if (e->owner->form != 9)
                break;
            e->visible = show;
            frame = e->owner->timer / 60;
            {
                void *part = e->parts[0];
                model_bank_bind_part_origin(part, 0, charge_gauge_frame_ids[frame],
                                            banner_model_bank);
            }
            if (frame != e->frame) {
                e->frame = frame;
                player_sfx_play(e->id, 37);
            }
            matrix_extract_translation_vec3(e->owner->model, &e->position);
            e->position.y += 60.0f;
            return;
        case 2:
            if (e->owner->form == 9)
                goto check_timer;
            break;
        check_timer:
            if (e->owner->timer < 120) {
                frame = (120 - e->owner->timer) / 40;
                e->visible = show;
                {
                    void *part = e->parts[0];
                    model_bank_bind_part_origin(part, 0, charge_gauge_frame_ids[frame],
                                                banner_model_bank);
                }
                if (frame != e->frame) {
                    e->frame = frame;
                    player_sfx_play(e->id, 37);
                }
                e->position = e->owner->position;
                e->position.y += 100.0f;
            }
            break;
        }
        break;
    case 1:
        object_destroy_and_unlink(e);
        break;
    }
}
