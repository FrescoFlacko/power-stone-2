/* @unit 0c0c7a9c-0c0c7f4c @fill 00 @poolalign 8 -extra=a=400 */
#include "ps2_math.h"
#include "ps2_actor.h"
#include "ps2_item.h"
extern void effect_spawn_owner_aura_pulse(void *, int);
extern void player_sfx_play(int, int);
extern float math_sin_angle16(int);
extern float math_cos_angle16(int);
extern void effect_spawn_heading_projectile_launcher(int, float *, void *, int);


extern int item_animation_type_two_complete(void *);
extern int item_owner_grip_lost(void *);
extern int item_apply_model_and_clear_masks(void *, int);
extern void item_enter_state(void *, int, int);
extern void actor_remap_variant_animation(void *, int);
extern void particle_effect_spawn_by_kind(void *, float *, int);
extern int item_surface_contact_kind(void *);
extern int actor_find_tagged_opponent(void *);

/* manual: starts item 62/63 effects and schedules the five repeated item-63 emissions. */
void item_burst_fire_states(void *p);

/* manual: selects the item animation and follows owner state 7 until the action ends. */
extern void effect_spawn_spinning_projectile(int, Vec3 *, void *, int);
extern void effect_tracking_orb_launch(int, Vec3 *, void *);
typedef struct Item Item;
struct Item {
    signed char active, owner, kind;
    char pad3[18];
    signed char state, sub, b23, b24, b25;
    char pad26[2];
    short timer;
    char pad30[38];
    float rise;
    char pad72[298 - 72];
    short masks[3];
    unsigned char pad130, flag131;
    char pad132[0x41c - 0x132];
    unsigned char type;
    char pad41d[2];
    signed char variant;
    short life;
};
typedef struct {
    char pad0[23];
    signed char mark23;
    char pad24[10];
    short gate;
    char pad36[4];
    Vec3 position;
    int pitch, heading;
    char pad60[0x134 - 60];
    signed char mode;
    char pad135[0x414 - 0x135];
    void *frames;
    char pad418[0x3715 - 0x418];
    signed char action;
    char pad3716[0x376c - 0x3716];
    Item *held;
    char pad3770[0x378c - 0x3770];
    float scale;
    char pad3790[0x3818 - 0x3790];
    unsigned short motion;
    char pad381a[0x3938 - 0x381a];
} Player;
extern GamePlayer player_table[];
#define player_table ((Player *)player_table) /* this unit's view */
extern ItemInfo item_definitions[];
extern ItemAttr item_definition_alt_anims[];

/* Owner is the signed byte at +1. State is +21 and the nested byte is +22.
   The short at +28 counts the rise. The player pointer is stored at +0x376C. */
void item_held_rise_tick(Item *e)
{
    Player *pl = &player_table[e->owner];
    ItemInfo *table;
    if (item_owner_grip_lost(e)) {
        item_enter_state(e, 6, e->owner);
        return;
    }
    switch (e->state) {
    case 0:
        if (!pl->gate)
            break;
        e->state++;
    case 1:
        e->timer = 0;
        item_apply_model_and_clear_masks(e, item_definition_alt_anims[e->type].animation);
        table = item_definitions;
        actor_remap_variant_animation(e, (!e->variant) ? table[e->type].remap
                                                       : table[e->type].remap_alt);
        item_animation_type_two_complete(e);
        e->state++;
        e->sub = 0;
    case 2:
        switch (e->sub) {
        case 0:
            e->rise += 0.06f;
            if (e->rise > 0.66f)
                e->rise = 0.66f;
            if ((++e->timer) >= 15) {
                if (e->flag131) {
                    if (!e->variant)
                        e->timer = 22;
                    else
                        e->timer = 30;
                } else
                    e->timer = 0;
                e->masks[0] = 0;
                e->sub++;
            }
            break;
        case 1:
            if (((--e->timer) <= 0) || (pl->mark23 >= 2))
                e->sub++;
            break;
        case 2:
            e->rise -= 0.18f;
            if (e->rise < 0.33f) {
                e->rise = 0.33f;
                e->sub++;
            }
            break;
        default:
            if (pl->action != 8) {
                item_enter_state(e, 5, e->owner);
                return;
            }
        }
    }
    pl->held = e;
}

void item_follow_owner_pose(Item *p)
{
    Player *pl = &player_table[p->owner];
    ItemInfo *table = item_definitions;
    ItemInfo *remaps;
    signed char mode;
    p->life = table[p->type].life;
    switch (p->state) {
    case 0:
        mode = pl->mode;
        if (!mode || mode == 1)
            break;
        item_apply_model_and_clear_masks(p, table[p->type].sound);
        remaps = table;
        if (0U) {
            remaps = (ItemInfo *)p;
            table[p->type].life = p->life;
            pl->held = p;
        }
        actor_remap_variant_animation(p, !p->variant ? remaps[p->type].remap
                                                     : remaps[p->type].remap_alt);
        p->state++;
        break;
    case 1:
        if (!pl->frames)
            item_enter_state(p, 5, p->owner);
        break;
    }
    if (pl->action != 7)
        item_enter_state(p, 5, p->owner);
    else
        pl->held = p;
}

void item_fire_owner_projectile(Item *p)
{
    Player *pl = &player_table[p->owner];
    Vec3 pos;
    float (*sine)(int);
    float (*cosine)(int);
    float reach, high, low;
    if (item_owner_grip_lost(p)) {
        item_enter_state(p, 6, p->owner);
        return;
    }
    if (0U)
        pl->motion = 796;
    high = 129.0f;
    low = 122.0f;
    cosine = math_cos_angle16;
    sine = math_sin_angle16;
    switch (p->type) {
    case 41:
        pos = pl->position;
        reach = 119.0f;
        if (pl->motion == 796) {
            pos.x += (sine(pl->heading) * pl->scale) * reach;
            pos.y += pl->scale * low;
        } else {
            pos.x += (sine(pl->heading) * pl->scale) * reach;
            pos.y += pl->scale * high;
        }
        pos.z += (cosine(pl->heading) * pl->scale) * reach;
        effect_spawn_spinning_projectile(p->owner, &pos, &pl->pitch, p->variant);
        player_sfx_play(p->owner, 99);
        break;
    case 42:
        pos = pl->position;
        if (pl->motion == 796) {
            reach = 155.0f;
            pos.x += (sine(pl->heading) * pl->scale) * reach;
            pos.y += pl->scale * low;
        } else {
            reach = 159.0f;
            pos.x += (sine(pl->heading) * pl->scale) * reach;
            pos.y += pl->scale * high;
        }
        pos.z += (cosine(pl->heading) * pl->scale) * reach;
        effect_tracking_orb_launch(p->owner, &pos, &pl->pitch);
        player_sfx_play(p->owner, 105);
        break;
    }
    item_animation_type_two_complete(p);
    item_enter_state(p, 5, p->owner);
    pl->held = p;
}
