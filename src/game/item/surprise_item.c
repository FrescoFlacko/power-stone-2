/* @unit 0c0efea4-0c0f0934 @fill 00 -extra=a=400 */
#include "ps2_math.h"
#include "ps2_render.h"
#include "ps2_item.h"
typedef ModelPart Model;
typedef struct {
    unsigned char active;
    signed char moving;
    short timer;
    short life;
} Wander;
typedef struct Item Item;
struct Item {
    signed char active, id, variant;
    char pad3;
    void (*update)(Item *);
    char pad8[12];
    signed char phase, step, stage, substep;
    char pad24[8];
    short timer, count;
    char pad36[4];
    Vec3 position;
    char pad52[4];
    int angle;
    char pad60[4];
    Vec3 scale;
    char pad76[4];
    float speed;
    char pad84[8];
    float gravity;
    char pad96[72];
    unsigned char visible;
    signed char kind169;
    signed char b170, b171;
    short flags;
    char pad174[6];
    Vec3 extent;
    char pad192[4];
    Model *models[4];
    char pad212[82];
    signed char b294;
    char pad295[57];
    float frame;
    char pad356[696];
    unsigned char kind;
    signed char mode;
    char pad1054[2];
    short animation;
    signed char b1058, b1059;
    signed char b1060;
    char pad1061[3];
    Wander wander;
};
typedef ItemInfo ItemDefinition;
typedef struct {
    Vec3 position;
    int angle;
} Spot;
extern ItemDefinition item_definitions[];
extern Spot surprise_item_spots[];
extern signed char stage_control_subphase;
extern int common_model_bank;
#define common_model_bank ((void *)common_model_bank) /* this unit's view */
extern int collision_body_rising(Item *);
extern void audio_send_indexed_command_pair(int, Vec3 *);
extern void effect_spawn_position_variant(Vec3 *, int);
extern void item_enter_state(Item *, signed char, signed char);
extern float math_sin_angle16(int);
extern float math_cos_angle16(int);
extern int rand(void);
extern int item_apply_model_and_clear_masks(Item *, int);
extern void object_destroy_and_unlink(Item *);
extern void item_dispatch_ballistic_drop(Item *), item_dispatch_ground_motion(Item *);
extern void item_finish_ground_contact(Item *), item_attach_to_player_slot(Item *);
extern void item_held_variant_dispatch(Item *), item_recoil_arc_dispatch(Item *);
extern void item_floor_anim_kind_dispatch(Item *), item_floor_kind_dispatch(Item *),
    item_release_slot_and_free(Item *);
extern int item_spawn_random_thrown(Vec3 *, signed char, signed char);
extern int model_bank_get_part_count(int, void *);
extern Item *object_create_with_initializer(int, int, int);
extern int model_bank_bind_object_parts(Item *, int, void *);
extern int model_bank_bind_part_origin(Model *, int, int, void *);
void *surprise_item_popup_create(Vec3 *position, int variant);

void surprise_item_apply_gravity(Item *e)
{
    if (collision_body_rising(e)) {
        if (e->speed <= 0.0f)
            e->speed = 0.0f;
    }
    e->speed += e->gravity;
    e->position.y += e->speed;
}

void surprise_item_open_sequence_tick(Item *e)
{
    int i;
    switch (e->step) {
    case 0:
        e->step++;
        e->stage = 0;
        e->flags = 31;
        e->scale.x = e->scale.y = e->scale.z = 1.0f;
        for (i = 0; i < 4; i++) {
            e->models[i]->flags = 31;
            e->models[i]->scale.x = e->models[i]->scale.y = e->models[i]->scale.z = 1.0f;
        }
    case 1:
        switch (e->stage) {
        case 0:
            e->stage++;
            e->substep = 0;
            e->timer = 30;
            e->count = 0;
            audio_send_indexed_command_pair(84, &e->position);
        case 1:
            if (!e->timer) {
                e->stage++;
                e->substep = 0;
            } else {
                e->timer--;
                if (e->count == 0)
                    e->position.x += 4.0f;
                else if (e->count == 2)
                    e->position.x -= 4.0f;
                else if (e->count == 4)
                    e->position.z += 4.0f;
                else if (e->count == 6)
                    e->position.z -= 4.0f;
                e->count++;
                e->count &= 7;
            }
            break;
        case 2:
            switch (e->substep) {
            case 0:
                if (e->scale.y > 0.5f)
                    e->scale.y -= 0.1f;
                else {
                    e->substep++;
                    e->scale.y = 0.5f;
                    e->speed = 20.0f;
                }
                break;
            case 1:
                if (e->scale.y < 1.2f)
                    e->scale.y += 0.1f;
                if (e->speed <= 0.0f) {
                    e->speed = 0.0f;
                    e->substep++;
                }
                break;
            case 2:
                if (e->scale.y > 1.0f)
                    e->scale.y -= 0.01f;
                else
                    e->scale.y = 1.0f;
                if (collision_body_rising(e)) {
                    e->stage++;
                    e->substep = 0;
                }
                break;
            }
            break;
        case 3:
            switch (e->substep) {
            case 0:
                e->substep++;
                e->count = 10;
            }
            if (!e->count)
                e->visible ^= 1;
            else
                e->count--;
            e->models[1]->rotation.x -= 3640;
            e->models[2]->rotation.x -= 3640;
            e->models[3]->rotation.x -= 3640;
            e->models[1]->position.x += math_sin_angle16(e->angle + 0x5555) * 10.0f;
            e->models[1]->position.z += math_cos_angle16(e->angle + 0x5555) * 10.0f;
            e->models[1]->position.y += 0.05f;
            e->models[2]->position.x += math_sin_angle16(e->angle) * 10.0f;
            e->models[2]->position.z += math_cos_angle16(e->angle) * 10.0f;
            e->models[2]->position.y += 0.05f;
            e->models[3]->position.x += math_sin_angle16(e->angle + 0xaaaa) * 10.0f;
            e->models[3]->position.z += math_cos_angle16(e->angle + 0xaaaa) * 10.0f;
            e->models[3]->position.y += 0.05f;
            if (e->models[0]->scale.y >= 0.0f)
                e->models[0]->scale.y -= 0.1f;
            else {
                e->stage++;
                e->substep = 0;
                e->models[0]->scale.y = 0.0f;
                e->visible = 0;
            }
            break;
        default:
            break;
        case 4:
            effect_spawn_position_variant(&e->position, rand() % 3);
            item_enter_state(e, 11, e->id);
            break;
        }
        surprise_item_apply_gravity(e);
        break;
    }
}

int surprise_item_wander_tick_life(Item *e)
{
    Wander *w = &e->wander;
    if (w->life != -1)
        w->life--;
    if (w->life == 0)
        return 1;
    return 0;
}

void surprise_item_wander_jitter(Item *e)
{
    Wander *w = &e->wander;
    if (w->moving) {
        if (--w->timer <= 0) {
            w->moving ^= 1;
            w->timer = rand() % 60 + 60;
        }
        switch (w->timer & 7) {
        case 0:
            e->position.x += 2.0f;
            break;
        case 2:
            e->position.x -= 2.0f;
            break;
        case 4:
            e->position.z += 2.0f;
            break;
        case 6:
            e->position.z -= 2.0f;
            break;
        }
    } else {
        if (--w->timer <= 0) {
            w->moving ^= 1;
            w->timer = rand() % 10 + 5;
        }
    }
}

void surprise_item_task_tick(Item *e)
{
    Wander *w = &e->wander;
    switch (e->phase) {
    case 0:
        e->phase++;
        e->visible = 1;
        e->kind = 195;
        e->b1060 = 10;
        item_enter_state(e, 0, e->id);
        item_apply_model_and_clear_masks(e, item_definitions[e->kind].anim);
        e->animation = item_definitions[e->kind].life;
        e->frame = item_definitions[e->kind].life;
        e->b1058 = 0;
        e->b1059 = -1;
        if (e->variant >= 16) {
            e->position = surprise_item_spots[e->variant & 15].position;
            e->angle = surprise_item_spots[e->variant & 15].angle;
        }
        e->b294 = 0;
        e->b170 = 1;
        e->b171 = 4;
        if (stage_control_subphase >= 14) {
            object_destroy_and_unlink(e);
            return;
        }
        if (rand() % 2)
            w->life = (rand() % 10) * 60 + 480;
        else
            w->life = (rand() % 5) * 60 + 480;
        w->active = 0;
    case 1:
        switch (e->mode) {
        case 0:
            item_dispatch_ballistic_drop(e);
            break;
        case 1:
            surprise_item_open_sequence_tick(e);
            break;
        case 2:
            item_dispatch_ground_motion(e);
            surprise_item_wander_jitter(e);
            if (surprise_item_wander_tick_life(e))
                item_enter_state(e, 1, e->id);
            break;
        case 3:
            item_finish_ground_contact(e);
            break;
        case 4:
            item_attach_to_player_slot(e);
            break;
        case 5:
            item_held_variant_dispatch(e);
            break;
        case 6:
            item_recoil_arc_dispatch(e);
            break;
        case 7:
            item_floor_anim_kind_dispatch(e);
            break;
        case 8:
            item_floor_kind_dispatch(e);
            if (e->mode == 10)
                w->active = 1;
            break;
        case 9:
        case 10:
            surprise_item_popup_create(&e->position, 0);
            item_enter_state(e, 11, e->id);
            item_spawn_random_thrown(&e->position, 0, 0);
            audio_send_indexed_command_pair(49, &e->position);
            if (w->active && rand() % 2)
                effect_spawn_position_variant(&e->position, rand() % 3);
            break;
        case 11:
            item_release_slot_and_free(e);
            break;
        }
        break;
    default:
        object_destroy_and_unlink(e);
        break;
    }
}

void *surprise_item_create(Vec3 *position, int variant)
{
    Item *e;
    if ((e = object_create_with_initializer(
             9, 0, model_bank_get_part_count(145, common_model_bank))) != 0) {
        model_bank_bind_object_parts(e, 145, common_model_bank);
        e->update = surprise_item_task_tick;
        e->id = -1;
        e->flags = 15;
        e->kind169 = 33;
        e->variant = variant;
        e->position = *position;
    }
    return e;
}

void surprise_item_popup_animate_frame(Item *e)
{
    if (--e->timer < 0) {
        e->timer = 4;
        if (++e->count > 2)
            e->count = 0;
        model_bank_bind_part_origin(e->models[0], e->count, 195, common_model_bank);
    }
}

void surprise_item_popup_tick(Item *e)
{
    switch (e->phase) {
    case 0:
        e->phase++;
        e->step = 0;
        e->visible = 1;
    case 1:
        switch (e->step) {
        case 0:
            e->scale.y = e->scale.x += 0.1f;
            if (e->scale.x > 1.0f) {
                e->scale.x = 1.0f;
                e->scale.z = 1.0f;
                e->step++;
                e->flags |= 0x200;
                e->extent.x = e->extent.y = e->extent.z = 1.0f;
            }
            break;
        case 1:
            e->scale.y += 0.005f;
            e->position.y--;
            e->extent.z -= 0.05f;
            if (e->extent.z <= 0.0f) {
                e->extent.z = 0.0f;
                e->phase++;
            }
            e->extent.x = e->extent.y = e->extent.z;
            break;
        }
        surprise_item_popup_animate_frame(e);
        break;
    default:
        object_destroy_and_unlink(e);
        break;
    }
}

void *surprise_item_popup_create(Vec3 *position, int variant)
{
    Item *e;
    if ((e = object_create_with_initializer(5, 0, 1)) != 0) {
        e->update = surprise_item_popup_tick;
        e->id = -1;
        e->flags = 49;
        e->kind169 = 33;
        e->variant = variant;
        e->position = *position;
        e->position.y += 100.0f;
        e->scale.z = 1.0f;
        e->scale.x = e->scale.y = 0.1f;
        model_bank_bind_part_origin(e->models[0], 0, 195, common_model_bank);
        e->models[0]->active = 1;
        e->models[0]->flags = 15;
        e->models[0]->scale = e->scale;
    }
    return e;
}
