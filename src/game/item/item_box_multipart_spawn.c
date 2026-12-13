/* @unit 0c0cc8b0-0c0ccfc0 @fill 00 -extra=a=400 */
#include "ps2_math.h"
#include "ps2_actor.h"
#include "ps2_item.h"
#include "ps2_camera.h"
typedef Ang3s Angles;

typedef struct Part {
    signed char active;
    char pad1[5];
    short model;
    char pad8[16];
    Vec3 color;
    char pad36[4];
    Vec3 position;
    char pad52[52];
    Vec3 *parent;
    Vec3 offset;
    char pad120[4];
    int spin;
    char pad128[4];
    Vec3 scale;
} Part;

typedef struct {
    unsigned char kind;
    signed char count, delay;
    char pad3;
    short timer;
} ItemExtra;

typedef struct Item Item;
struct Item {
    signed char active, player, variant;
    char pad3;
    void (*update)(Item *);
    char pad8[18];
    signed char held;
    signed char action;
    char pad28[12];
    Vec3 position;
    int pitch, yaw, roll;
    char pad64[104];
    signed char visible, mode;
    signed char glow, shadow;
    short flags;
    char pad174[22];
    Part *models[16];
    char pad260[38];
    Angles angles;
    char pad304[48];
    float lift;
    char pad356[696];
    unsigned char kind;
    signed char kind_flags;
    short pad1054;
    short health;
    char pad1058[2];
    signed char particle_count;
    char pad1061[3];
    ItemExtra extra;
};

typedef struct {
    char reserved[18];
    signed char model;
    char pad19[7];
    short health;
    char tail[24];
} ItemKind;

typedef struct {
    char pad[748];
    int heading;
    char tail[760 - 752];
} Camera;

extern ItemInfo item_definitions[];
#define item_definitions ((ItemKind *)item_definitions) /* this unit's view */
extern int effect_model_bank;
extern Vec3 item_box_multipart_offsets[];
extern Vec3 item_box_skin_colors[];
extern GamePlayer player_table[];
extern CameraSlot camera_slots[];
#define camera_slots ((Camera *)camera_slots) /* this unit's view */

extern int model_bank_get_part_count(int, int);
extern Item *object_create_with_initializer(int, int, int);
extern int model_bank_bind_object_parts(Item *, int, int);
extern int model_bank_bind_part_origin(Part *, int, int, int);
extern void item_apply_type_scale(Item *);
extern int item_apply_model_and_clear_masks(Item *, int);
extern void item_animation_flags_clear(Item *);
extern void item_assign_slot(Item *, int);
extern void audio_play_default_effect(int);
extern void item_dispatch_spawn_phase(Item *);

Item *item_box_multipart_spawn(int kind, int variant, int flags, int multipart, Vec3 *position,
                               int slot, int owner)
{
    Item *e;
    Part *part;
    ItemExtra *extra;
    int count, n, i, first, second;

    if (!multipart) {
        count = model_bank_get_part_count(10, effect_model_bank);
        if (count < 0)
            return 0;
        if ((e = object_create_with_initializer(9, 0, count)) == 0)
            return 0;
        model_bank_bind_object_parts(e, 10, effect_model_bank);
        e->player = owner;
        e->update = item_dispatch_spawn_phase;
        e->flags = 15;
        e->mode = 64;
        e->visible = 1;
        item_apply_type_scale(e);
        e->kind_flags = 0;
        e->kind = 194;
        e->particle_count = variant;
        e->action = flags;
        e->variant = multipart;
        e->held = 0;
        if (e->variant == 0) {
            int m = item_definitions[e->kind].model;
            item_apply_model_and_clear_masks(e, m);
        } else
            item_apply_model_and_clear_masks(e, 69);
        e->angles.y = e->angles.z = 0;
        e->health = item_definitions[194].health;
        {
            Item *ep = e;
            item_animation_flags_clear(ep);
        }
        {
            Vec3 *pos = position;
            e->position = *pos;
        }
        for (i = 0; i < count; i++) {
            if (i != 4)
                e->models[i]->offset = item_box_multipart_offsets[i];
        }
        e->yaw = (unsigned short)(camera_slots[0].heading + 0x8000);
        extra = &e->extra;
        extra->kind = kind;
        extra->timer = 300;
        item_assign_slot(e, slot);
        return e;
    } else {
        n = model_bank_get_part_count(70, effect_model_bank);
        if (n < 0)
            return 0;
        n = n + 2;
        if ((e = object_create_with_initializer(9, 0, n)) != 0) {
            model_bank_bind_object_parts(e, 70, effect_model_bank);
            e->player = owner;
            e->update = item_dispatch_spawn_phase;
            e->flags = 15;
            e->mode = 64;
            e->visible = 1;
            item_apply_type_scale(e);
            e->kind_flags = 0;
            e->kind = 194;
            e->particle_count = variant;
            e->action = flags;
            e->variant = multipart;
            e->held = 0;
            e->glow = 1;
            e->shadow = 1;
            e->lift = 60.0f;
            if (e->variant == 0)
                item_apply_model_and_clear_masks(e, item_definitions[e->kind].model);
            else
                item_apply_model_and_clear_masks(e, 69);
            e->angles.y = e->angles.z = 0;
            e->health = item_definitions[194].health;
            item_animation_flags_clear(e);
            e->position = *position;
            e->yaw = camera_slots[0].heading;
            extra = &e->extra;
            extra->kind = kind;
            extra->timer = 1200;
            extra->count = 0;
            extra->delay = 0;
            item_assign_slot(e, slot);
            if (e->held == 0) {
                part = e->models[2];
                part->active = 1;
                part->model = 33;
                part->offset.x = -45.0f;
                part->offset.z = 0.0f;
                part->offset.y = 130.0f;

                part = e->models[3];
                model_bank_bind_part_origin(part, e->player, 72, effect_model_bank);
                part->active = 1;
                part->model = 561;
                part->color.x = item_box_skin_colors[player_table[e->player].team].x;
                part->color.y = item_box_skin_colors[player_table[e->player].team].y;
                part->color.z = item_box_skin_colors[player_table[e->player].team].z;
                part->scale.x = part->scale.y = part->scale.z = 0.28f;
                part->offset.x = part->offset.y = 0.0f;
                part->offset.z = 1.0f;
                part->parent = &e->models[2]->position;

                part = e->models[4];
                model_bank_bind_part_origin(part, 5, 72, effect_model_bank);
                part->active = 1;
                part->model = 561;
                part->color.x = item_box_skin_colors[player_table[e->player].team].x;
                part->color.y = item_box_skin_colors[player_table[e->player].team].y;
                part->color.z = item_box_skin_colors[player_table[e->player].team].z;
                part->scale.x = part->scale.y = part->scale.z = 0.28f;
                part->offset.x = part->offset.y = 0.0f;
                part->offset.z = 1.0f;
                part->parent = &e->models[2]->position;
            } else {
                switch (e->player) {
                case 0:
                case 1:
                    first = 0;
                    second = 1;
                    break;
                case 2:
                case 3:
                    first = 2;
                    second = 3;
                    break;
                }
                part = e->models[2];
                part->active = 1;
                part->model = 33;
                part->offset.x = -45.0f;
                part->offset.z = 0.0f;
                part->offset.y = 130.0f;

                part = e->models[3];
                model_bank_bind_part_origin(part, 2, 70, effect_model_bank);
                part->active = 1;
                part->model = 37;
                part->offset.x = 90.0f;
                part->offset.y = part->offset.z = 0.0f;
                part->spin = 0x8000;
                part->parent = &e->models[2]->position;

                part = e->models[4];
                model_bank_bind_part_origin(part, first, 72, effect_model_bank);
                part->active = 1;
                part->model = 561;
                part->color.x = item_box_skin_colors[player_table[first].team].x;
                part->color.y = item_box_skin_colors[player_table[first].team].y;
                part->color.z = item_box_skin_colors[player_table[first].team].z;
                part->scale.x = part->scale.y = part->scale.z = 0.28f;
                part->offset.x = part->offset.y = 0.0f;
                part->offset.z = 1.0f;
                part->parent = &e->models[2]->position;

                part = e->models[5];
                model_bank_bind_part_origin(part, 5, 72, effect_model_bank);
                part->active = 1;
                part->model = 561;
                part->color.x = item_box_skin_colors[player_table[first].team].x;
                part->color.y = item_box_skin_colors[player_table[first].team].y;
                part->color.z = item_box_skin_colors[player_table[first].team].z;
                part->scale.x = part->scale.y = part->scale.z = 0.28f;
                part->offset.x = part->offset.y = 0.0f;
                part->offset.z = 1.0f;
                part->parent = &e->models[2]->position;

                part = e->models[6];
                model_bank_bind_part_origin(part, second, 72, effect_model_bank);
                part->active = 1;
                part->model = 561;
                part->color.x = item_box_skin_colors[player_table[second].team].x;
                part->color.y = item_box_skin_colors[player_table[second].team].y;
                part->color.z = item_box_skin_colors[player_table[second].team].z;
                part->scale.x = part->scale.y = part->scale.z = 0.28f;
                part->offset.x = part->offset.y = 0.0f;
                part->offset.z = 1.0f;
                part->parent = &e->models[3]->position;

                part = e->models[7];
                model_bank_bind_part_origin(part, 5, 72, effect_model_bank);
                part->active = 1;
                part->model = 561;
                part->color.x = item_box_skin_colors[player_table[second].team].x;
                part->color.y = item_box_skin_colors[player_table[second].team].y;
                part->color.z = item_box_skin_colors[player_table[second].team].z;
                part->scale.x = part->scale.y = part->scale.z = 0.28f;
                part->offset.x = part->offset.y = 0.0f;
                part->offset.z = 1.0f;
                part->parent = &e->models[3]->position;
            }
            audio_play_default_effect(142);
            return e;
        }
    }
    return 0;
}
