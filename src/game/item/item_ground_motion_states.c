/* @unit 0c0c480c-0c0c4bcc @fill 00 -extra=a=400 */
#include "ps2_math.h"
typedef Ang3 Rotation;
typedef Ang3s Angles;

typedef struct {
    char pad0[112];
    float tilt;
    char pad116[4];
    int yaw, roll;
} ItemPart;

typedef struct {
    signed char active, player;
    char pad2[19];
    signed char phase;
    char pad22[6];
    short timer;
    char pad30[10];
    Vec3 position;
    Rotation rotation;
    Vec3 scale, velocity, acceleration;
    char pad100[64];
    void *anchor;
    signed char visible;
    char pad169[27];
    ItemPart *parts[16];
    char pad260[38];
    Angles angles;
    char pad304[2];
    signed char contact;
    char pad307[1052 - 307];
    unsigned char kind;
    char pad1053[9];
    short ground_time;
} Item;

typedef struct {
    char pad0[63];
    signed char paused;
    char pad64[4];
    signed char mode;
    char pad69[35];
    union {
        unsigned int ticks;
        unsigned char bytes[4];
    } time;
} ItemWorld;

extern ItemWorld game_state;
extern signed char item_definition_anims[];
extern void item_apply_type_scale(Item *);
extern int item_apply_model_and_clear_masks(Item *, int);
extern void item_enter_state(Item *, int, int);
extern int item_surface_contact_kind(Item *);
extern int item_check_floor_drop(Item *);
extern void effect_spawn_scattered_frame_puff(Vec3 *);
extern float math_sin_angle16(int);
extern int rand(void);

int item_tick_hidden_spawn_delay(Item *item, Vec3 *position, int yaw)
{
    switch (item->phase) {
    case 0: {
        item->phase++;
        item->timer = 300;
        item->visible = 0;
        item->position = *position;
        item->rotation.y = yaw;
        item->rotation.x = item->rotation.z = 0;
        item->scale.x = item->scale.y = item->scale.z = 0.0f;
        item->anchor = 0;
        {
            Angles *angles = &item->angles;
            angles->x = angles->y = angles->z = 0;
        }
    }
    case 1:
        if (--item->timer <= 0) {
            item_enter_state(item, 0, item->player);
            return 1;
        }
        break;
    }
    return 0;
}

void item_begin_ground_motion(Item *item)
{
    item->velocity.x = item->velocity.z = item->velocity.y = item->acceleration.x =
        item->acceleration.z = item->acceleration.y = 0.0f;
    item_apply_type_scale(item);
    item->velocity.y = 0.0f;
    item->acceleration.y = -2.0f;
    item_apply_model_and_clear_masks(item, item_definition_anims[item->kind * 52]);
    item->phase++;
}

void item_tick_ground_motion(Item *item)
{
    int status;
    if ((status = item_surface_contact_kind(item)) != 0) {
        if (status == 2) {
            item_enter_state(item, 3, item->player);
            return;
        }
        item->velocity.y = 0.0f;
        item->acceleration.y = -2.0f;
    }
    item->position.y += item->velocity.y;
    item->velocity.y += item->acceleration.y;

    switch (item->kind) {
    case 195:
        goto check_contact;
    case 194:
    case 197:
    case 201:
    case 76:
    case 77:
    case 78:
        break;
    default:
        if (!game_state.paused && game_state.mode == 1) {
            item->parts[0]->yaw += 910;
            item->parts[0]->roll += 182;
        } else {
            item->parts[0]->tilt =
                math_sin_angle16((int)((float)(game_state.time.ticks * 6u) * 65536.0f / 360.0f)) *
                7.0f;
            item->parts[0]->roll += 182;
            if (game_state.time.ticks % 60u == (unsigned int)(rand() % 10))
                effect_spawn_scattered_frame_puff(&item->position);
        }
        break;
    }
    switch (item->kind) {
    case 195:
    check_contact:
        if (item->contact)
            item_enter_state(item, 10, item->player);
        break;
    case 76:
        item->parts[0]->tilt =
            math_sin_angle16((int)((float)(game_state.time.ticks * 6u) * 65536.0f / 360.0f)) * 4.0f;
        item->parts[0]->roll += 910;
        break;
    }
    switch (item->kind) {
    default:
        if (!game_state.paused) {
            switch (game_state.mode) {
            case 1:
                return;
            }
        }
        if (item->kind < 192) {
            if (++item->ground_time >= 600)
                item_enter_state(item, 11, item->player);
            if (item->ground_time > 480)
                item->visible = (unsigned char)game_state.time.ticks & 1;
        }
        break;
    case 54:
        if (++item->ground_time >= 1200)
            item_enter_state(item, 9, item->player);
        break;
    }
}

void item_dispatch_ground_motion(Item *item)
{
    if (item_check_floor_drop(item) == 0) {
        switch (item->phase) {
        case 0:
            item_begin_ground_motion(item);
            break;
        case 1:
            item_tick_ground_motion(item);
            break;
        }
    }
}
