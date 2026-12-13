/* @unit 0c0c4bcc-0c0c4ce4 @fill 00 */
#include "ps2_math.h"
#include "ps2_actor.h"
#include "ps2_item.h"
typedef Ang3s Angles;
extern signed char item_definition_anims[];
extern void item_enter_state(ItemObject *, int, int),
    item_apply_model_and_clear_masks(ItemObject *, int);
extern void effects_spawn_configured_burst(void *, int, int, int);
extern int item_spawn_random_thrown(Vec3 *, int, int), rand(void);
extern void effect_spawn_at_position(int, Vec3 *);

#define B(p, o) (*(signed char *)((char *)(p) + (o)))
#define SB(p, o) B(p, o)
#define U(p, o) (*(unsigned char *)((char *)(p) + (o)))
#define H(p, o) (*(short *)((char *)(p) + (o)))
#define W(p, o) (*(int *)((char *)(p) + (o)))
#define I(p, o) W(p, o)
#define F(p, o) (*(float *)((char *)(p) + (o)))
extern ItemInfo item_definitions[];
typedef struct Player {
    char pad0[20];
    signed char state;
    char pad21[31];
    int pitch, yaw, roll;
    char pad64[14037];
    signed char action;
    char pad14102[11];
    signed char held_kind;
    char pad14114[23];
    signed char subtype;
    char pad14138[50];
    void *held_item;
    char pad14192[456];
} Player;
extern GamePlayer player_table[];
#define player_table ((Player *)player_table) /* this unit's view */

#define DEF(k) (item_definitions + (unsigned char)(k)*52)

extern int item_check_floor_drop(ItemObject *), item_not_held_by_owner(ItemObject *);
extern void *collision_region_find_by_kind(ItemObject *, int);
extern float collision_upper_extent(void *);
extern void item_apply_type_scale(ItemObject *), item_update_owner_attachment(ItemObject *);
void item_finish_ground_contact(ItemObject *p)
{
    Vec3 v;
    void *collision;
    if (item_check_floor_drop(p) == 0) {
        if ((collision = collision_region_find_by_kind(p, 2)) != 0) {
            v.x = p->head.position.x;
            v.z = p->head.position.z;
            v.y = collision_upper_extent(collision);
            effect_spawn_at_position(2, &v);
        }
        item_enter_state(p, 11, p->head.player);
    }
}
void item_attach_to_player_slot(ItemObject *p)
{
    Player *owner = &player_table[p->head.player];
    if (item_check_floor_drop(p) == 0) {
        if (item_not_held_by_owner(p)) {
            item_enter_state(p, 6, p->head.player);
            return;
        }
        item_apply_model_and_clear_masks(p, item_definition_anims[p->item_kind * 52]);
        item_apply_type_scale(p);
        {
            Angles *angles = &p->angles;
            angles->z = angles->y = angles->x = 0;
        }
        item_update_owner_attachment(p);
        item_enter_state(p, 5, p->head.player);
        switch (p->item_kind) {
        case 34:
            p->head.owner = 0;
            break;
        }
        owner->held_item = p;
    }
}
