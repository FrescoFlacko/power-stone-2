/* @unit 0c0e6e78-0c0e72e4 @fill 00 */
#include "ps2_math.h"
/* Controller-linked launcher: wait for its controller's armed mask, spawn an item and carry it while rising,
   drop it at the top, then on the part's step 3 launch, fall, settle and sink back to its start. */
typedef struct Child {
    char pad0[6];
    short flags;
    char pad8[0x78 - 8];
    char axes[0x10];
} Child;
typedef struct Item {
    char pad0[0x24];
    short serial;
    char pad26[2];
    Vec3 position;
    char pad34[0x64 - 0x34];
    char sound[0xa4 - 0x64];
    void *holder;
    char pada8[0x12e - 0xa8];
    short facing;
    char pad130[0x41c - 0x130];
    unsigned char kind;
} Item;
typedef struct Link {
    short serial;
} Link;
typedef struct Obj {
    signed char active, owner_id, variant;
    char pad3[0x10 - 3];
    Item *item;
    signed char phase, step, pad16, mode, mask, pad19, pad1a, slot;
    short timer;
    char pad1e[0x28 - 0x1e];
    Vec3 position;
    char axes[0x4c - 0x34];
    Vec3 velocity;
    char pad58[0x64 - 0x58];
    char sound[0xa4 - 0x64];
    void *holder;
    signed char hidden;
    char pada9[3];
    short flags;
    char padae[0xc0 - 0xae];
    int count;
    Child *children[2];
    char padcc[0x41c - 0xcc];
    Link link;
} Obj;
typedef struct World {
    char pad0[0x41c];
    struct {
        Obj *controllers[35];
        Obj *parts[4];
    } objs;
} World;
typedef struct ItemInfo {
    signed char sound;
    char pad[51];
} ItemInfo;
extern World stage_control;
extern ItemInfo item_definition_alt_anims[];
extern Vec3 stage_item_launcher_positions[4];
extern Vec3 stage_item_launcher_zero_velocity;
typedef struct Anim {
    int w[3];
} Anim;
extern Anim stage_item_launcher_collision_configs[2];
extern char stage_item_launcher_spawn_point[];
extern char stage_item_launcher_item_odds[];
extern void actor_build_axis_flags(void *, void *);
extern void collision_body_config_copy(Obj *, void *);
extern void object_destroy_and_unlink(Obj *);
extern void matrix_extract_translation_vec3(void *, Vec3 *);
extern void item_enter_state(Item *, int, int);
extern int item_apply_model_and_clear_masks(Item *, int);
extern void stage_carried_piece_spawn(Obj *);
extern int rand(void);
extern Item *item204_spawn(int, int, void *);
extern Item *item_spawn_select_and_create(int, int, int, void *, int, void *);
extern void audio_send_indexed_command_pair(int, Vec3 *);

void stage_item_launcher_tick(Obj *p)
{
    Link *l = &p->link;
    int i;
    Vec3 point;
    switch (p->phase) {
    case 0:
        p->phase++;
        p->hidden = 1;
        p->position = stage_item_launcher_positions[p->variant];
        if (p->slot >= 0)
            p->holder = stage_control.objs.controllers[p->slot]->sound;
        collision_body_config_copy(p, &stage_item_launcher_collision_configs[1]);
        actor_build_axis_flags(&p->flags, p->axes);
        for (i = 0; i < p->count; i++)
            actor_build_axis_flags(&p->children[i]->flags, p->children[i]->axes);
    case 1:
        if (!stage_control.objs.controllers[p->slot]) {
            if (p->item) {
                matrix_extract_translation_vec3(p->item->sound, &p->item->position);
                p->item->holder = 0;
                item_enter_state(p->item, 2, 0);
                item_apply_model_and_clear_masks(p->item,
                                                 item_definition_alt_anims[p->item->kind].sound);
                p->item = 0;
            }
            object_destroy_and_unlink(p);
            break;
        }
        switch (p->step) {
        case 0:
            if (stage_control.objs.controllers[p->slot]->mode == 1) {
                if ((p->variant + 1) & stage_control.objs.controllers[p->slot]->mask) {
                    p->step++;
                    p->item = 0;
                    p->velocity = stage_item_launcher_zero_velocity;
                    stage_carried_piece_spawn(p);
                    switch (rand() % 3) {
                    case 0:
                        p->item = item204_spawn(0, 3, stage_item_launcher_spawn_point);
                        break;
                    default:
                        p->item =
                            item_spawn_select_and_create(0, 3, 1, stage_item_launcher_spawn_point,
                                                         -1, stage_item_launcher_item_odds);
                        break;
                    }
                    if (p->item) {
                        p->item->holder = p->sound;
                        p->item->facing = 0;
                        l->serial = p->item->serial;
                    }
                }
            }
            break;
        case 1:
            p->position.y += 10.5f;
            if (!(60.0f > p->position.y)) {
                p->position.y = 60.0f;
                p->velocity = stage_item_launcher_zero_velocity;
                p->step++;
                if (p->item) {
                    if (l->serial == p->item->serial) {
                        matrix_extract_translation_vec3(p->item->sound, &p->item->position);
                        p->item->holder = 0;
                        item_enter_state(p->item, 2, 0);
                        item_apply_model_and_clear_masks(
                            p->item, item_definition_alt_anims[p->item->kind].sound);
                        p->item = 0;
                    }
                }
            } else {
                if (p->item) {
                    if (l->serial == p->item->serial) {
                        p->item->holder = p->sound;
                        p->item->facing = 0;
                    } else
                        p->item = 0;
                }
            }
            break;
        case 2:
            if (stage_control.objs.controllers[p->variant + 35]->step != 3)
                break;
            p->step++;
            p->velocity = stage_item_launcher_zero_velocity;
            p->timer = 39;
            matrix_extract_translation_vec3(p->sound, &point);
            audio_send_indexed_command_pair(73, &point);
            break;
        case 3:
            p->velocity.z += 2.103878974914551f;
            p->position.z += p->velocity.z;
            if (--p->timer <= 0) {
                p->velocity.z = -26.666666f;
                p->timer = 60;
                p->step++;
                collision_body_config_copy(p, &stage_item_launcher_collision_configs[0]);
            }
            break;
        case 4:
            p->position.z += p->velocity.z;
            if (--p->timer <= 0) {
                p->position.z = stage_item_launcher_positions[p->variant].z;
                p->step++;
                collision_body_config_copy(p, &stage_item_launcher_collision_configs[1]);
            }
            break;
        case 5:
            p->position.y -= 5.25f;
            if (!(p->position.y > -150.0f)) {
                p->position = stage_item_launcher_positions[p->variant];
                p->step = 0;
            }
            break;
        }
        break;
    }
}
