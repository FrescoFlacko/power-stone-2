/* @unit 0c0ccfc0-0c0ce60c @fill 00 -extra=a=400 */
#include "ps2_math.h"
#include "ps2_render.h"
#include "ps2_main_state.h"
typedef ModelPart Part;
typedef struct {
    char pad0[2];
    short level;
} Rank;
typedef struct Item Item;
struct Item {
    signed char active, owner, kind;
    char pad3;
    void (*update)(Item *);
    char pad8[13];
    signed char state, b22, b23;
    char pad24;
    unsigned char phase;
    char pad26[2];
    short timer, w30, w32;
    char pad34[6];
    Vec3 position;
    char pad52[4];
    int rot;
    char pad60[4];
    Vec3 scale;
    Vec3 velocity, acceleration;
    char pad100[0xa8 - 100];
    signed char visible, layer;
    char padaa[2];
    short mask;
    char padae[0xc4 - 0xae];
    struct {
        Part *p[6];
    } parts_s;
    char paddc[0x12e - 0xdc];
    short flags;
    char pad130[0x418 - 0x130];
    Rank *rank;
    unsigned char look;
    signed char mode;
    char pad41e[5];
    signed char link;
    signed char count;
    char pad425[3];
    int spin;
};
typedef struct {
    int threshold, budget;
} RewardBudget;
extern GameState game_state;
extern int item_score_popup_values[];
extern Vec3 item_toss_reward_part_offsets[];
extern Vec3 item_toss_reward_alt_part_offsets[];
extern signed char item_definition_anims[];
extern int object_pool_free_count;
extern int effect_model_bank;
extern RewardBudget item_reward_rank_budgets[];
extern signed char item_reward_table[][16];
extern int round_stage_selection_enabled(void);
extern Item *object_create_with_initializer(int, int, int);
extern void model_bank_bind_single_part(Part *, int, int, int);
extern void item_animation_flags_clear(Item *);
extern void item_apply_model_and_clear_masks(Item *, int);
extern void item_enter_state(Item *, signed char, signed char);
extern int round_mode_is_mode1_sub6(void);
extern float math_sin_angle16(int);
extern float math_cos_angle16(int);
extern int rand(void);
extern int round_is_active_stage_three(void);
extern int collision_body_rising(Item *);
extern int collision_region_find_by_kind(Item *, int);
extern void audio_play_default_positioned_effect(int, Vec3 *);
extern int math_atan2_angle16(float, float);
extern int collision_regions_heading_wall_probe(Item *, float, int, int, int *);
extern void vector3_add_in_place(Vec3 *, Vec3 *);
extern void effect_score_digits_spawn(Vec3 *, int);
extern void object_destroy_and_unlink(Item *);
extern int item_check_floor_drop(Item *);

void item_apply_round_flag_bit(Item *e)
{
    if (game_state.boss_kind)
        *(short *)((char *)e + 0x12e) |= 1 << game_state.player;
}

void item_init_toss_physics(Item *e)
{
    int *spin = &e->spin;
    int angle;
    float speed;
    e->visible = 1;
    switch (e->state) {
    case 0:
    default:
        e->acceleration.y = -2.0f;
        e->velocity.y = (float)(rand() % 10) + 35.0f;
        angle = (int)((float)(rand() % 360) * 65536.0f / 360.0f);
        speed = (float)(rand() % 2) + 2.0f;
        e->velocity.x = speed * math_sin_angle16(angle);
        e->velocity.z = speed * math_cos_angle16(angle);
        e->acceleration.x = e->acceleration.z = 0.0f;
        e->timer = 600;
        e->w30 = 6;
        if (round_mode_is_mode1_sub6()) {
            e->w32 = 600;
            e->timer = 1200;
        } else {
            e->w32 = 120;
        }
        *spin = 5461;
        item_enter_state(e, 2, e->owner);
        e->state = 0;
        break;
    case 1:
        e->acceleration.y = -2.0f;
        e->velocity.y = 0.0f;
        e->timer = 9999;
        item_enter_state(e, 2, e->owner);
        e->state = 1;
        break;
    }
}

void item_update_toss_motion(Item *e)
{
    int *spin = &e->spin;
    GameState *round = &game_state;
    unsigned char end;
    int start, angle;
    if (round_is_active_stage_three())
        end = *(signed char *)&round->phase_180 + 226;
    else
        end = *(signed char *)&round->phase_180 + 196;
    if (end < (start = round->phase_180)) {
        if (start < e->phase || end > e->phase) {
            item_enter_state(e, 11, e->owner);
            return;
        }
    } else if (start < e->phase && end > e->phase) {
        item_enter_state(e, 11, e->owner);
        return;
    }
    if (e->timer != 9999 && !--e->timer) {
        item_enter_state(e, 11, e->owner);
        return;
    }
    switch (e->state) {
    case 0:
        if (e->count < 3) {
            e->rot += *spin;
            if (*spin >= 1274)
                *spin -= 21;
            switch (e->b22) {
            case 0:
                if (e->velocity.y < 0.0f && collision_body_rising(e)) {
                    if (collision_region_find_by_kind(e, 2)) {
                        item_enter_state(e, 11, e->owner);
                        return;
                    }
                    e->velocity.y *= -0.7f;
                    if (e->w30 == 6)
                        audio_play_default_positioned_effect(46, &e->position);
                    if (!--e->w30) {
                        e->b22++;
                        return;
                    }
                }
                if (collision_regions_heading_wall_probe(
                        e, 999.0f, math_atan2_angle16(e->velocity.x, e->velocity.z), 0x4000,
                        &angle)) {
                    angle = (angle + 0x2000) & 0xc000;
                    switch (angle) {
                    case 0:
                    case 0x8000:
                        e->velocity.z *= -1.0f;
                        break;
                    case 0x4000:
                    case 0xc000:
                        e->velocity.x *= -1.0f;
                        break;
                    }
                }
                vector3_add_in_place(&e->position, &e->velocity);
                vector3_add_in_place(&e->velocity, &e->acceleration);
                break;
            case 1:
                if (e->w32 < 60)
                    e->visible ^= 1;
                if (collision_body_rising(e)) {
                    if (collision_region_find_by_kind(e, 2)) {
                        item_enter_state(e, 11, e->owner);
                        return;
                    }
                    e->velocity.y = 0.0f;
                }
                e->position.y += e->velocity.y;
                e->velocity.y += e->acceleration.y;
                if (!--e->w32) {
                    e->flags = 0;
                    item_enter_state(e, 11, e->owner);
                    return;
                }
                break;
            }
        } else {
            switch (e->b22) {
            case 0:
                e->rot += 364;
                if (e->velocity.y < 0.0f && collision_body_rising(e)) {
                    if (collision_region_find_by_kind(e, 2)) {
                        item_enter_state(e, 11, e->owner);
                        return;
                    }
                    audio_play_default_positioned_effect(46, &e->position);
                    e->w30 = 0;
                    e->b22++;
                    return;
                }
                if (collision_regions_heading_wall_probe(
                        e, 999.0f, math_atan2_angle16(e->velocity.x, e->velocity.z), 0x4000,
                        &angle)) {
                    angle = (angle + 0x2000) & 0xc000;
                    switch (angle) {
                    case 0:
                    case 0x8000:
                        e->velocity.z *= -1.0f;
                        break;
                    case 0x4000:
                    case 0xc000:
                        e->velocity.x *= -1.0f;
                        break;
                    }
                }
                vector3_add_in_place(&e->position, &e->velocity);
                vector3_add_in_place(&e->velocity, &e->acceleration);
                break;
            case 1:
                if (e->w32 < 60)
                    e->visible ^= 1;
                if (collision_body_rising(e)) {
                    if (collision_region_find_by_kind(e, 2)) {
                        item_enter_state(e, 11, e->owner);
                        return;
                    }
                    e->velocity.y = 0.0f;
                }
                e->position.y += e->velocity.y;
                e->velocity.y += e->acceleration.y;
                if (!--e->w32) {
                    e->flags = 0;
                    item_enter_state(e, 11, e->owner);
                    return;
                }
                break;
            }
        }
        break;
    case 1:
        e->rot += 1024;
        if (collision_body_rising(e)) {
            if (collision_region_find_by_kind(e, 2)) {
                item_enter_state(e, 11, e->owner);
                return;
            }
            e->velocity.y = 0.0f;
        }
        e->position.y += e->velocity.y;
        e->velocity.y += e->acceleration.y;
        break;
    }
}

void item_update_score_popup(Item *e)
{
    e->rot += 0x2000;
    switch (e->state) {
    case 0:
        e->flags = 0;
        e->velocity.y = 30.0f;
        e->acceleration.y = -3.0f;
        effect_score_digits_spawn(&e->position, item_score_popup_values[e->count]);
        e->state++;
    case 1:
        e->position.y += e->velocity.y;
        e->velocity.y += e->acceleration.y;
        if (e->velocity.y < 0.0f) {
            e->timer = 3;
            e->state++;
        }
        break;
    case 2:
        if (!--e->timer)
            item_enter_state(e, 11, e->owner);
        break;
    }
}

void item_destroy_toss_object(Item *e)
{
    object_destroy_and_unlink(e);
}

void item_dispatch_toss_mode(Item *e)
{
    item_check_floor_drop(e);
    switch (e->mode) {
    case 0:
        item_init_toss_physics(e);
        break;
    case 2:
        item_update_toss_motion(e);
        break;
    case 10:
        item_update_score_popup(e);
        break;
    case 11:
        item_destroy_toss_object(e);
        break;
    }
}

Item *item_toss_spawn_reward(int kind, int state, Vec3 *position, int owner)
{
    Item *object;
    Part *part;
    int i, count;
    float scale;
    if (!round_stage_selection_enabled())
        return 0;
    if (object_pool_free_count < 20)
        return 0;
    switch (kind) {
    default:
        if ((object = object_create_with_initializer(9, 0, 1)) != 0) {
            game_state.phase_180++;
            object->phase = game_state.phase_180;
            object->owner = owner;
            object->update = item_dispatch_toss_mode;
            part = object->parts_s.p[0];
            switch (kind) {
            case 0:
            case 1:
            case 2:
                object->mask = 15;
                model_bank_bind_single_part(part, kind, 71, effect_model_bank);
                scale = 1.0f;
                break;
            case 3:
                model_bank_bind_single_part(part, 3, 71, effect_model_bank);
                object->mask = 31;
                scale = 0.75f;
                break;
            case 6:
                model_bank_bind_single_part(part, 4, 71, effect_model_bank);
                object->mask = 31;
                scale = 0.8f;
                break;
            }
            part->active = 1;
            part->flags = 15;
            object->link = -1;
            object->position = *position;
            object->count = kind;
            object->state = state;
            item_animation_flags_clear(object);
            object->visible = 0;
            object->layer = 64;
            object->scale.x = object->scale.y = object->scale.z = scale;
            object->mode = 0;
            object->look = 198;
            break;
        } else {
            goto fail;
        }
    case 4:
    case 5:
        switch (kind) {
        case 4:
            count = 3;
            break;
        default:
            count = 6;
            break;
        }
        if (!(object = object_create_with_initializer(9, 0, count)))
            return (Item *)0;
        game_state.phase_180++;
        object->phase = game_state.phase_180;
        object->owner = owner;
        object->update = item_dispatch_toss_mode;
        object->visible = 0;
        object->mask = 15;
        object->layer = 64;
        object->link = -1;
        object->position = *position;
        object->count = kind;
        object->state = state;
        item_animation_flags_clear(object);
        object->scale.x = object->scale.y = object->scale.z = 1.0f;
        object->mode = 0;
        object->look = 198;
        for (i = 0; i < count; i++) {
            part = object->parts_s.p[i];
            model_bank_bind_single_part(part, 5, 71, effect_model_bank);
            part->active = 1;
            part->flags = 31;
            part->scale.x = part->scale.y = part->scale.z = 0.6f;
            if (kind == 4) {
                part->position.x = item_toss_reward_part_offsets[i].x;
                part->position.y = item_toss_reward_part_offsets[i].y;
                part->position.z = item_toss_reward_part_offsets[i].z;
            } else {
                part->position.x = item_toss_reward_alt_part_offsets[i].x;
                part->position.y = item_toss_reward_alt_part_offsets[i].y;
                part->position.z = item_toss_reward_alt_part_offsets[i].z;
            }
        }
        break;
    }
    item_apply_model_and_clear_masks(object, item_definition_anims[object->look * 52]);
    item_apply_round_flag_bit(object);
    return object;
fail:
    return 0;
}
int item_reward_lookup_rank_budget(Item *object)
{
    int i;
    for (i = 0; item_reward_rank_budgets[i].threshold <= object->rank->level; i++)
        ;
    i--;
    return item_reward_rank_budgets[i].budget;
}

int item_toss_spawn_reward_table(Item *object, int table_index, Vec3 *position)
{
    int remaining, count, i, budget, total;
    total = 0;
    remaining = item_reward_table[table_index][1];
    if (item_reward_table[table_index][2]) {
        for (count = 0; count < item_reward_table[table_index][2]; count++) {
            item_toss_spawn_reward(2, 0, position, object->owner);
            total += 100;
            if (--remaining == 0)
                remaining = 0;
        }
    }
    if (item_reward_table[table_index][3]) {
        for (count = 0; count < item_reward_table[table_index][3]; count++) {
            item_toss_spawn_reward(1, 0, position, object->owner);
            total += 500;
            if (--remaining == 0)
                remaining = 0;
        }
    }
    if (item_reward_table[table_index][4]) {
        for (count = 0; count < item_reward_table[table_index][4]; count++) {
            item_toss_spawn_reward(0, 0, position, object->owner);
            total += 1000;
            if (--remaining == 0)
                remaining = 0;
        }
    }
    if (item_reward_table[table_index][5]) {
        for (count = 0; count < item_reward_table[table_index][5]; count++) {
            item_toss_spawn_reward(3, 0, position, object->owner);
            total += 2000;
            if (--remaining == 0)
                remaining = 0;
        }
    }
    if (item_reward_table[table_index][6]) {
        for (count = 0; count < item_reward_table[table_index][6]; count++) {
            item_toss_spawn_reward(4, 0, position, object->owner);
            total += 3000;
            if (--remaining == 0)
                remaining = 0;
        }
    }
    if (item_reward_table[table_index][7]) {
        for (count = 0; count < item_reward_table[table_index][7]; count++) {
            item_toss_spawn_reward(5, 0, position, object->owner);
            total += 5000;
            if (--remaining == 0)
                remaining = 0;
        }
    }
    if (item_reward_table[table_index][8]) {
        for (count = 0; count < item_reward_table[table_index][8]; count++) {
            item_toss_spawn_reward(6, 0, position, object->owner);
            total += 8000;
            if (--remaining == 0)
                remaining = 0;
        }
    }
    switch (item_reward_table[table_index][0]) {
    case 0:
        count = budget = item_reward_lookup_rank_budget(object);
        if (count > item_reward_table[table_index][9])
            count = item_reward_table[table_index][9];
        for (i = 0; i < count; i++) {
            item_toss_spawn_reward(2, 0, position, object->owner);
            total += 100;
            if (--remaining == 0)
                return total;
            if (--budget == 0)
                return total;
        }
        count = budget;
        if (count > item_reward_table[table_index][10])
            count = item_reward_table[table_index][10];
        for (i = 0; i < count; i++) {
            item_toss_spawn_reward(1, 0, position, object->owner);
            total += 500;
            if (--remaining == 0)
                return total;
            if (--budget == 0)
                return total;
        }
        count = budget;
        if (count > item_reward_table[table_index][11])
            count = item_reward_table[table_index][11];
        for (i = 0; i < count; i++) {
            item_toss_spawn_reward(0, 0, position, object->owner);
            total += 1000;
            if (--remaining == 0)
                return total;
            if (--budget == 0)
                return total;
        }
        count = budget;
        if (count > item_reward_table[table_index][12])
            count = item_reward_table[table_index][12];
        for (i = 0; i < count; i++) {
            item_toss_spawn_reward(3, 0, position, object->owner);
            total += 2000;
            if (--remaining == 0)
                return total;
            if (--budget == 0)
                return total;
        }
        count = budget;
        if (count > item_reward_table[table_index][13])
            count = item_reward_table[table_index][13];
        for (i = 0; i < count; i++) {
            item_toss_spawn_reward(4, 0, position, object->owner);
            total += 3000;
            if (--remaining == 0)
                return total;
            if (--budget == 0)
                return total;
        }
        count = budget;
        if (count > item_reward_table[table_index][14])
            count = item_reward_table[table_index][14];
        for (i = 0; i < count; i++) {
            item_toss_spawn_reward(5, 0, position, object->owner);
            total += 5000;
            if (--remaining == 0)
                return total;
            if (--budget == 0)
                return total;
        }
        count = budget;
        if (count > item_reward_table[table_index][15])
            count = item_reward_table[table_index][15];
        for (i = 0; i < count; i++) {
            item_toss_spawn_reward(6, 0, position, object->owner);
            total += 8000;
            if (--remaining == 0)
                return total;
            if (--budget == 0)
                return total;
        }
        break;
    case 1:
        break;
    case 2:
        if (!remaining)
            return total;
        if (item_reward_table[table_index][9]) {
            count = rand() % (item_reward_table[table_index][9] + 1);
            for (i = 0; i < count; i++) {
                item_toss_spawn_reward(2, 0, position, object->owner);
                total += 100;
                if (--remaining == 0)
                    return total;
            }
        }
        if (!remaining)
            return total;
        if (item_reward_table[table_index][10]) {
            count = rand() % (item_reward_table[table_index][10] + 1);
            for (i = 0; i < count; i++) {
                item_toss_spawn_reward(1, 0, position, object->owner);
                total += 500;
                if (--remaining == 0)
                    return total;
            }
        }
        if (!remaining)
            return total;
        if (item_reward_table[table_index][11]) {
            count = rand() % (item_reward_table[table_index][11] + 1);
            for (i = 0; i < count; i++) {
                item_toss_spawn_reward(0, 0, position, object->owner);
                total += 1000;
                if (--remaining == 0)
                    return total;
            }
        }
        if (!remaining)
            return total;
        if (item_reward_table[table_index][12]) {
            count = rand() % (item_reward_table[table_index][12] + 1);
            for (i = 0; i < count; i++) {
                item_toss_spawn_reward(3, 0, position, object->owner);
                total += 2000;
                if (--remaining == 0)
                    return total;
            }
        }
        if (!remaining)
            return total;
        if (item_reward_table[table_index][13]) {
            count = rand() % (item_reward_table[table_index][13] + 1);
            for (i = 0; i < count; i++) {
                item_toss_spawn_reward(4, 0, position, object->owner);
                total += 3000;
                if (--remaining == 0)
                    return total;
            }
        }
        if (!remaining)
            return total;
        if (item_reward_table[table_index][14]) {
            count = rand() % (item_reward_table[table_index][14] + 1);
            for (i = 0; i < count; i++) {
                item_toss_spawn_reward(5, 0, position, object->owner);
                total += 5000;
                if (--remaining == 0)
                    return total;
            }
        }
        if (!remaining)
            return total;
        if (item_reward_table[table_index][15]) {
            count = rand() % (item_reward_table[table_index][15] + 1);
            for (i = 0; i < count; i++) {
                item_toss_spawn_reward(6, 0, position, object->owner);
                total += 8000;
                if (--remaining == 0)
                    return total;
            }
        }
        break;
    case 3:
        if (!remaining)
            return total;
        if (item_reward_table[table_index][9]) {
            count = rand() % (item_reward_table[table_index][9] + 1);
            for (i = 0; i < count; i++) {
                item_toss_spawn_reward(2, 0, position, object->owner);
                total += 100;
                if (--remaining == 0)
                    return total;
            }
        }
        if (item_reward_table[table_index][10]) {
            count = rand() % (item_reward_table[table_index][10] + 1);
            for (i = 0; i < count; i++) {
                item_toss_spawn_reward(1, 0, position, object->owner);
                total += 500;
                if (--remaining == 0)
                    return total;
            }
        } else {
            for (i = 0; i < remaining; i++) {
                item_toss_spawn_reward(1, 0, position, object->owner);
                total += 500;
            }
            break;
        }
        if (item_reward_table[table_index][11]) {
            count = rand() % (item_reward_table[table_index][11] + 1);
            for (i = 0; i < count; i++) {
                item_toss_spawn_reward(0, 0, position, object->owner);
                total += 1000;
                if (--remaining == 0)
                    return total;
            }
        } else {
            for (i = 0; i < remaining; i++) {
                item_toss_spawn_reward(0, 0, position, object->owner);
                total += 1000;
            }
            break;
        }
        if (item_reward_table[table_index][12]) {
            count = rand() % (item_reward_table[table_index][12] + 1);
            for (i = 0; i < count; i++) {
                item_toss_spawn_reward(3, 0, position, object->owner);
                total += 2000;
                if (--remaining == 0)
                    return total;
            }
        } else {
            for (i = 0; i < remaining; i++) {
                item_toss_spawn_reward(3, 0, position, object->owner);
                total += 2000;
            }
            break;
        }
        if (item_reward_table[table_index][13]) {
            count = rand() % (item_reward_table[table_index][13] + 1);
            for (i = 0; i < count; i++) {
                item_toss_spawn_reward(4, 0, position, object->owner);
                total += 3000;
                if (--remaining == 0)
                    return total;
            }
        } else {
            for (i = 0; i < remaining; i++) {
                item_toss_spawn_reward(4, 0, position, object->owner);
                total += 3000;
            }
            break;
        }
        if (item_reward_table[table_index][14]) {
            count = rand() % (item_reward_table[table_index][14] + 1);
            for (i = 0; i < count; i++) {
                item_toss_spawn_reward(5, 0, position, object->owner);
                total += 5000;
                if (--remaining == 0)
                    return total;
            }
        } else {
            for (i = 0; i < remaining; i++) {
                item_toss_spawn_reward(5, 0, position, object->owner);
                total += 5000;
            }
            break;
        }
        if (item_reward_table[table_index][15]) {
            count = rand() % (item_reward_table[table_index][15] + 1);
            for (i = 0; i < count; i++) {
                item_toss_spawn_reward(6, 0, position, object->owner);
                total += 8000;
                if (--remaining == 0)
                    return total;
            }
        } else {
            for (i = 0; i < remaining; i++) {
                item_toss_spawn_reward(6, 0, position, object->owner);
                total += 8000;
            }
            break;
        }
        break;
    }
    return total;
}
