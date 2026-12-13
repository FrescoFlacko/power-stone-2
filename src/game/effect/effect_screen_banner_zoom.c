/* @unit 0c15f4bc-0c15f6ec @fill 00 -extra=a=400 */
#include "ps2_math.h"
#include "ps2_render.h"
typedef ModelPart Model;
typedef struct Obj Obj;
struct Obj {
    signed char active, id, variant;
    char pad3;
    void (*callback)(Obj *);
    char pad8[8];
    Obj *owner;
    signed char phase, subphase;
    char pad16[6];
    short timer, frame, delay, index;
    char pad24[4];
    Vec3 position;
    Ang3 rotation;
    Vec3 scale;
    Vec3 velocity, accel;
    char pad64[0xa8 - 0x64];
    signed char enabled, kind;
    char padaa[2];
    short flags;
    char padae[2];
    Rgba colour;
    int model_count;
    struct {
        Model *models[16];
    } sub;
};
typedef struct {
    int sprite;
    Vec3 position;
} ScreenEntry;
extern ScreenEntry effect_screen_banner_entries[];
#define screen_entries effect_screen_banner_entries
extern const Vec3 effect_screen_banner_scale;
#define screen_scale effect_screen_banner_scale
extern int screen_bar_resource_bank;
extern Obj *object_create_with_initializer(int, int, int);
extern int model_bank_bind_single_part(Model *, int, int, int);
extern void object_destroy_and_unlink(Obj *);

void effect_screen_banner_zoom_tick(Obj *e)
{
    int i;
    Model *m;
    switch (e->phase) {
    case 0:
        e->phase++;
        e->subphase = 0;
        e->enabled = 1;
        e->timer = 50;
        for (i = 1; i <= 6; i++) {
            m = e->sub.models[i];
            m->scale.x = m->scale.y = (float)i * 0.5f;
            m->scale.z = 1.0f;
        }
    case 1:
        switch (e->subphase) {
        case 0:
            for (i = 1; i <= 6; i++) {
                m = e->sub.models[i];
                m->scale.x -= 0.06f;
                if (m->scale.x <= 4.0f && m->scale.x >= 1.0f) {
                    m->active = 1;
                    m->scale.y = m->scale.x;
                } else {
                    m->active = 0;
                }
            }
            m = e->sub.models[0];
            if ((m->alpha += 0.02f) > 1.0f)
                m->alpha = 1.0f;
            if (--e->timer > 0) {
                break;
            }
            e->timer = 40;
            e->sub.models[0]->active = 1;
            for (i = 1; i <= 6; i++) {
                e->sub.models[i]->active = 0;
            }
            e->subphase++;
            break;
        case 1:
            if (--e->timer > 0) {
                break;
            }
            e->timer = 20;
            e->subphase++;
            break;
        case 2:
            m = e->sub.models[0];
            m->alpha -= 0.05f;
            if (m->alpha <= 0.0f) {
                object_destroy_and_unlink(e);
                return;
            }
            break;
        }
        break;
    }
}

void effect_screen_banner_zoom_spawn(int index)
{
    int sprite;
    int i;
    Obj *o;
    Model *m, *primary;
    sprite = screen_entries[index].sprite;
    if ((o = object_create_with_initializer(8, 0, 7)) != 0) {
        m = primary = o->sub.models[0];
        model_bank_bind_single_part(primary, 0, sprite, screen_bar_resource_bank);
        m->flags |= 0x400;
        m->alpha = 1.0f;
        for (i = 1; i <= 6; i++) {
            m = o->sub.models[i];
            model_bank_bind_single_part(m, 1, sprite, screen_bar_resource_bank);
            m->flags = 31;
        }
        o->flags = 31;
        o->kind = 33;
        o->id = -1;
        o->callback = effect_screen_banner_zoom_tick;
        o->position = screen_entries[index].position;
        o->scale = screen_scale;
    }
}
