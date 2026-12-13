/* @unit 0c1564b0-0c156a24 @fill 00 -extra=a=400 */
#include "ps2_item.h"
#include "ps2_actor.h"
#include "ps2_select.h"
typedef struct Model {
    signed char active;
    char pad01[5];
    short flags;
    char pad08[16];
    float alpha, red, green;
    char pad24[72];
    float x, y, z;
    char pad78[12];
    float length;
} Model;

typedef struct Hud {
    signed char list, id, player;
    char pad03;
    void (*update)(struct Hud *);
    char pad08[12];
    signed char state;
    char pad15[7];
    short timer;
    char pad1e[10];
    float x, y, z;
    char pad34[12];
    float sx, sy, sz;
    char pad4c[92];
    signed char visible, layer;
    char padaa[2];
    short flags;
    char padae[22];
    Model *model[18];
} Hud;

extern Hud *object_create_with_initializer(int, int, int);
extern int model_bank_bind_single_part(Model *, int, int, int);
extern void hud_score_stone_panel_update(Hud *);
extern int hud_model_bank;
extern void object_destroy_and_unlink(Hud *);

extern PlayerSelectorColumn player_table_selector[];
void hud_spawn_player_status_panel(int player, int slot)
{
    Hud *e;
    Model *m;
    int *texture_bank;
    int (*setup_sprite)(Model *, int, int, int);
    float x, foreground_depth;
    float bright, mid, off;
    if (!(e = object_create_with_initializer(8, 0, 18)))
        return;
    {
        e->update = hud_score_stone_panel_update;
        e->id = -1;
        e->player = (signed char)player;
        e->x /= 320.0f;
        e->y = e->y / 320.0f;
        e->z = -2.0f;
        e->sx = e->sy = 0.003125f;
        e->sz = 1.5625e-9f;
        e->flags = 31;
        e->layer = 33;
        setup_sprite = model_bank_bind_single_part;
        texture_bank = &hud_model_bank;
        m = e->model[0];
        setup_sprite(m, 0, 17, *texture_bank);
        m->active = 0;
        m->flags = 31;
        x = ((float)slot) * 159.0f;
        m->x = x - 175.0f;
        m->y = -156.0f;
        m = e->model[1];
        setup_sprite(m, 3, 16, *texture_bank);
        m->active = 1;
        m->flags = 31;
        m->x = x - 235.0f;
        m->y = -210.0f;
        foreground_depth = 10000.0f;
        m->z = foreground_depth;
        m = e->model[2], setup_sprite(m, 4, 16, *texture_bank), m->active = 1, m->flags = 31;
        m->x = x - 211.0f;
        m->y = -210.0f;
        m->z = foreground_depth;
        m = e->model[3], setup_sprite(m, 5, 16, *texture_bank), m->active = 1, m->flags = 31;
        m->x = x - 187.0f;
        m->y = -210.0f;
        m->z = foreground_depth;
        m = e->model[4], setup_sprite(m, 0, 21, *texture_bank), m->active = 1, m->flags = 31;
        m->x = x - 211.0f;
        m->y = -210.0f;
        m->z = 20000.0f;
        m = e->model[5], setup_sprite(m, 1, 21, *texture_bank), m->active = 1, m->flags = 31;
        m->x = x - 246.0f;
        m->y = -210.0f;
        m->z = -20000.0f;
        m = e->model[6], setup_sprite(m, 1, 17, *texture_bank), m->active = 0, m->flags = 31;
        m->x = x - 239.0f;
        m->y = -156.0f;
        m = e->model[7], setup_sprite(m, 1, 17, *texture_bank), m->active = 0, m->flags = 31;
        m->x = x - 231.0f;
        m->y = -156.0f;
        m = e->model[8], setup_sprite(m, 1, 17, *texture_bank), m->active = 0, m->flags = 31;
        m->x = x - 223.0f;
        m->y = -156.0f;
        m = e->model[9], setup_sprite(m, 1, 17, *texture_bank), m->active = 0, m->flags = 31;
        m->x = x - 215.0f;
        m->y = -156.0f;
        m = e->model[10], setup_sprite(m, 1, 17, *texture_bank), m->active = 0, m->flags = 31;
        m->x = x - 207.0f;
        m->y = -156.0f;
        m = e->model[11], setup_sprite(m, 1, 17, *texture_bank), m->active = 0, m->flags = 31;
        m->x = x - 199.0f;
        m->y = -156.0f;
        m = e->model[12], setup_sprite(m, 1, 17, *texture_bank), m->active = 0, m->flags = 31;
        m->x = x - 191.0f;
        m->y = -156.0f;
        m = e->model[13], setup_sprite(m, 1, 17, *texture_bank), m->active = 0, m->flags = 31;
        m->x = x - 183.0f;
        m->y = -156.0f;
        m = e->model[14], setup_sprite(m, 5, 21, *texture_bank), m->active = 0, m->flags = 31;
        m->x = x - 235.0f;
        m->y = -210.0f;
        m = e->model[15], setup_sprite(m, 5, 21, *texture_bank), m->active = 0, m->flags = 31;
        m->x = x - 211.0f;
        m->y = -210.0f;
        m = e->model[16], setup_sprite(m, 4, 21, *texture_bank), m->active = 0, m->flags = 543;
        m->x = x - 215.0f;
        m->y = -210.0f;
        m = e->model[17];
        setup_sprite(m, 2, 16, *texture_bank), m->active = 1, m->flags = 543;
        m->x = x - 211.0f;
        m->y = -210.0f;
        m->z = -10000.0f;
        bright = 0.8f;
        mid = 0.25f;
        off = 0.0f;
        switch (player_table_selector[player].selector) {
        case 0:
            m->alpha = bright;
            m->red = off;
            m->green = 0.05f;
            break;
        case 1:
            m->alpha = 1.0f;
            m->red = bright;
            m->green = off;
            break;
        case 2:
            m->alpha = off;
            m->red = mid;
            m->green = 0.9f;
            break;
        case 3:
            m->alpha = off;
            m->red = 0.5f;
            m->green = mid;
            break;
        }
        if (0U)
            m->flags = *texture_bank;
    }
}

typedef struct {
    char pad000[0x41c];
    signed char enabled;
    char pad41d[3];
    short value;
} MeterStatus;


extern GamePlayer player_table[];
extern ItemLifeColumn item_definition_values[];

void hud_slot_count_meter_update(Hud *o)
{
    GamePlayer *player;
    switch (o->state) {
    case 0:
        o->timer = 160 + o->player * 10;
        ++o->state;
        break;
    case 1:
        if (--o->timer != 0)
            return;
        o->model[0]->active = 0;
        o->model[1]->active = 0;
        o->visible = 1;
        o->model[1]->flags = 1;
        ++o->state;
        break;
    case 2:
        o->model[0]->active = 0;
        o->model[1]->active = 0;
        if (0U) {
            player_table[0].held_kind = 1;
            player_table[0].held_kind = 1;
        }
        player = player_table;
        if (((MeterStatus *)player[o->player].held_item)) {
            if (((MeterStatus *)(player += o->player)->held_item)->enabled) {
                o->model[0]->active = 1;
                o->model[1]->active = 1;
                o->model[0]->length =
                    (float)((MeterStatus *)player_table[o->player].held_item)->value /
                    (float)item_definition_values[player_table[o->player].held_kind].life;
            }
        }
        break;
    default:
        object_destroy_and_unlink(o);
        break;
    }
}
