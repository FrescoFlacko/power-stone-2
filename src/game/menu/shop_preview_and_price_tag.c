/* @unit 0c1083bc-0c10873c @fill 00 -extra=a=400 */
#include "ps2_math.h"
typedef struct {
    float c[4];
} Color;
typedef struct {
    char pad0[108];
    Vec3 position;
    char pad120[24];
    float velocity;
} Sprite;
typedef struct Obj Obj;
struct Obj {
    char pad0;
    signed char player, index;
    char pad3;
    void (*callback)(Obj *);
    char pad8[8];
    Obj *owner;
    signed char state;
    char pad21[7];
    short timer;
    char pad30[138];
    signed char visible, priority;
    char pad170[2];
    short mask;
    char pad174[2];
    Color color;
    char pad192[4];
    Sprite *parts[1];
};
extern int shop_mix_slot_items[3];
extern int item_list_ids[];
extern int item_stock_counts[];
extern int common_model_bank;
extern Vec3 shop_price_tag_slide_offsets[2];
extern Color shop_price_tag_flash_colors[2];
extern int model_bank_bind_single_part(Sprite *, int, int, int);
extern void object_destroy_and_unlink(Obj *);
extern void interp_vec3_linear(Vec3 *, Vec3 *, Vec3 *, int, int, int);
extern void interp_float4_linear(Color *, Color *, Color *, int, int, int);
extern void ui_object_apply_perspective_scale(Obj *);
extern void item_inventory_add_one(int);
extern void item_inventory_remove_one(int);
extern void vector3_add(Vec3 *, Vec3 *, Vec3 *);
extern void *object_create_with_initializer(int, int, int);
extern void shop_preview_item_icon_tick(Obj *);
void shop_preview_panel_update(register Obj *e);
void *shop_preview_panel_create(void);
int shop_preview_select_item(int item, int slot);
void shop_preview_clear_slot(int slot);
void shop_price_tag_update(Obj *p);
void *shop_price_tag_create(int index);

void shop_preview_panel_update(register Obj *e)
{
    register void *(*alloc)(int, int, int);
    Obj *o;
    Sprite *s;
    switch (e->state) {
    case 0:
        e->state++;
        e->visible = 1;
        e->mask = 31;
        e->priority = 33;
        ui_object_apply_perspective_scale(e);
        model_bank_bind_single_part(e->parts[0], 9, 13, common_model_bank);
        s = e->parts[0];
        s->position.x += 700.0f;
        {
            register int i = 0;
            register signed char no_player = -1;
            register int child_count = 3;
            int limit = child_count;
            s->velocity = -43.75f;
            alloc = object_create_with_initializer;
        init_child : {
            if ((o = alloc(8, 2, 1)) != 0) {
                o->player = no_player;
                o->callback = shop_preview_item_icon_tick;
                o->owner = e;
                o->index = i;
            }
        }
            if (++i < limit)
                goto init_child;
        }
        /* Fall through into the entrance slide. */
    case 1:
        s = e->parts[0];
        s->position.x += s->velocity;
        if (++e->timer >= 16) {
            e->state++;
            e->timer = 0;
        }
        break;
    case 2:
        break;
    case 10:
        e->state++;
        s = e->parts[0];
        s->velocity = 43.75f;
        /* Fall through into the exit slide. */
    case 11:
        s = e->parts[0];
        s->position.x += s->velocity;
        if (++e->timer >= 16)
            e->state = 80;
        break;
    case 80:
        object_destroy_and_unlink(e);
        return;
    default:
        break;
    case 99:
        e->state = 10;
        break;
    }
}

void *shop_preview_panel_create(void)
{
    Obj *o;
    shop_mix_slot_items[0] = -1;
    shop_mix_slot_items[1] = -1;
    shop_mix_slot_items[2] = -1;
    if ((o = object_create_with_initializer(8, 1, 1)) != 0) {
        o->player = -1;
        o->callback = shop_preview_panel_update;
        return o;
    }
    return 0;
}

int shop_preview_select_item(int item, int slot)
{
    if (item_stock_counts[item_list_ids[item]] > 0) {
        shop_mix_slot_items[slot] = item_list_ids[item];
        item_inventory_remove_one(shop_mix_slot_items[slot]);
        return 1;
    }
    return 0;
}

void shop_preview_clear_slot(int slot)
{
    int *id = &shop_mix_slot_items[slot];
    if (*id != -1) {
        item_inventory_add_one(*id);
        *id = -1;
        return;
    }
    return;
}

void shop_price_tag_update(Obj *p)
{
    Vec3 v;
    switch (p->state) {
    case 0:
        ++p->state;
        p->visible = 1;
        p->mask = 0x61f;
        p->priority = 33;
        ui_object_apply_perspective_scale(p);
        model_bank_bind_single_part(p->parts[0], 7, 13, common_model_bank);
        interp_vec3_linear(&v, &shop_price_tag_slide_offsets[1], &shop_price_tag_slide_offsets[0],
                           p->index, 4, 0);
        vector3_add(&p->parts[0]->position, &p->parts[0]->position, &v);
        /* Fall through into the first color transition. */
    case 1:
        if (!(p->timer > 2)) {
            interp_float4_linear(&p->color, &shop_price_tag_flash_colors[1],
                                 &shop_price_tag_flash_colors[0], p->timer, 2, 0);
            p->timer++;
        } else {
            ++p->state;
            p->timer = 0;
            return;
        }
        break;
    case 2:
        if (!(p->timer > 8)) {
            interp_float4_linear(&p->color, &shop_price_tag_flash_colors[0],
                                 &shop_price_tag_flash_colors[1], p->timer, 8, 0);
            p->timer++;
        } else {
            p->state = 99;
        }
        break;
    case 99:
        object_destroy_and_unlink(p);
        break;
    }
}

void *shop_price_tag_create(int index)
{
    Obj *o;
    if ((o = object_create_with_initializer(8, 0, 1)) != 0) {
        o->player = -1;
        o->callback = shop_price_tag_update;
        o->index = index;
        return o;
    }
    return 0;
}
