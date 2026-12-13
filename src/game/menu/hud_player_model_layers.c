/* @unit 0c15597a-0c155b7c @fill 00 -extra=a=400 */
#include "ps2_menu.h"
#include "ps2_select.h"
#include "ps2_math.h"
typedef struct Obj Obj;
struct Obj {
    signed char active, id, variant;
    char pad3;
    union {
        void (*callback)(Obj *);
        struct {
            char pad4[2];
            short flags;
        } model;
    } head;
    char pad8[8];
    Obj *owner;
    signed char phase, subphase;
    char pad16[6];
    short timer, frame, delay, index;
    char pad24[4];
    Vec3 position;
    Ang3 rotation;
    Vec3 scale;
    Vec3 velocity, origin;
    char pad100[8];
    Vec3 model_position, model_rotation, model_scale;
    char pad90[20];
    void *attachment;
    signed char enabled, kind;
    char padaa[2];
    short flags;
    char padae[2];
    float alpha, red, green, blue;
    int model_count;
    UiModel *models[16];
    char pad260[792];
    struct {
        Vec3 target;
        float distance;
    } state;
};


extern Obj *object_create_with_initializer(int, int, int);
extern void hud_tick_health_bar_trails(Obj *);
extern int model_bank_bind_single_part(UiModel *, int, int, int);
extern int hud_model_bank;
typedef PlayerSelectorColumn PlayerSelectorSlot;
extern PlayerSelectorSlot player_table_selector[];
void hud_spawn_player_model_layers(int player, int slot)
{
    Obj *e;
    UiModel *m;
    float base_x, x;
    if ((e = object_create_with_initializer(8, 0, 6)) == 0)
        return;
    e->head.callback = hud_tick_health_bar_trails;
    e->id = slot;
    e->variant = player;
    e->position.x /= 320.0f;
    e->position.y /= 320.0f;
    e->position.z = -2.0f;
    e->scale.x = e->scale.y = 0.0031250000465661287f;
    e->scale.z = 1.5625000182595272e-09f;
    e->flags = 31;
    e->kind = 33;
    m = e->models[0];
    model_bank_bind_single_part(m, player_table_selector[player].selector * 3 + 1, 20,
                                hud_model_bank);
    m->active = 1;
    m->flags = 31;
    m->position.x = (x = (base_x = (float)slot * 159.0f) + -280.0f);
    m->position.y = -181.0f;
    m->position.z = -100000.0f;
    m = e->models[1];
    model_bank_bind_single_part(m, 0, 16, hud_model_bank);
    m->active = 1;
    m->flags = 31;
    m->position.x = x;
    m->position.y = -181.0f;
    m->position.z = -200000.0f;
    m = e->models[2];
    model_bank_bind_single_part(m, 1, 16, hud_model_bank);
    m->active = 1;
    m->flags = 31;
    m->position.x = x;
    m->position.y = -181.0f;
    m->position.z = -300000.0f;
    m = e->models[3];
    model_bank_bind_single_part(m, 12, 16, hud_model_bank);
    m->active = 1;
    m->flags = 31;
    m->position.x = x;
    m->position.y = -181.0f;
    m->position.z = -300000.0f;
    m = e->models[4];
    model_bank_bind_single_part(m, 2, 21, hud_model_bank);
    m->active = 1;
    m->flags = 543;
    m->position.x = x;
    m->position.y = -181.0f;
    m->position.z = 10000.0f;
    m = e->models[5];
    model_bank_bind_single_part(m, 3, 21, hud_model_bank);
    m->active = 1;
    m->flags = 31;
    m->position.x = base_x + -240.0f;
    m->position.y = -192.0f;
    m->position.z = -400000.0f;
}
