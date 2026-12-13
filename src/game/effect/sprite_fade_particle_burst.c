/* @unit 0c16e9cc-0c16eea8 @fill 00 */
#include "ps2_math.h"
typedef struct {
    signed char enabled;
    char pad[5];
    short flags;
    char pad08[0x10];
    float red, green, blue;
    char pad24[0x4c];
    float opacity;
    char pad74[0x10];
    float scale_x, scale_y, scale_z;
} SpritePart;

typedef Vec3 SpriteVector;

typedef struct SpriteEffect SpriteEffect;
struct SpriteEffect {
    char pad_00;
    signed char player;
    char pad_02[2];
    void (*update)(void *);
    char pad_08[12];
    signed char state;
    char pad_15[7];
    short frame, delay, timer;
    char pad_22[6];
    SpriteVector position;
    int roll, yaw, pitch;
    float scale_x, scale_y, scale_z;
    SpriteVector velocity, acceleration;
    char pad_64[68];
    signed char enabled, blend_mode;
    char pad_aa[2];
    short flags;
    char pad_ae[6];
    float color_x, color_y, color_z;
    char pad_c0[4];
    SpritePart *part;
    char pad_c8[0x12a - 0xc8];
    short mask;
};

extern int model_bank_bind_single_part(SpritePart *, int, int, int);
extern int effect_model_bank;

void sprite_fade_particle_advance_frame(SpriteEffect *object)
{
    SpritePart *part;
    if (--object->delay <= 0) {
        object->delay = 3;
        object->frame = (object->frame + 1) & 7;
        part = object->part;
        model_bank_bind_single_part(part, object->frame, 24, effect_model_bank);
        part->enabled = 1;
        part->flags = 49;
        object->scale_x = object->scale_y = object->scale_z = 1.0f;
    }
}

extern void vector3_add_in_place(void *destination, void *source);
void sprite_fade_particle_update(void *address)
{
    extern int collision_body_rising(void *object);
    extern void object_destroy_and_unlink(void *);
    SpriteEffect *object = (SpriteEffect *)address;
    sprite_fade_particle_advance_frame(object);
    switch (object->state) {
    case 0:
        if (--object->timer <= 0) {
            object->timer = 40;
            object->state++;
        }
        if (collision_body_rising(object))
            object->velocity.y = 0.0f;
        vector3_add_in_place(&object->position, &object->velocity);
        vector3_add_in_place(&object->velocity, &object->acceleration);
        break;
    case 1:
        if (--object->timer <= 0) {
            object->timer = 10;
            object->flags |= 0x200;
            object->color_x = object->color_y = object->color_z = 1.0f;
            object->mask = 0;
            object->state++;
        }
        break;
    case 2:
        object->scale_y = object->scale_z = (object->scale_x *= 0.9f);
        object->color_x *= 0.8f;
        object->color_y = object->color_z = object->color_x;
        if (--object->timer <= 0)
            object_destroy_and_unlink(object);
        break;
    }
}


extern void *object_create_with_initializer(int, int, int);
extern int rand(void);
extern float math_sin_angle16(int);
extern float math_cos_angle16(int);
extern int item_apply_model_and_clear_masks(SpriteEffect *, int);
extern void actor_select_default_animation(SpriteEffect *, int);
extern void player_sfx_play(int, int);
extern int collision_body_rising(void *);
extern void object_destroy_and_unlink(void *);

void sprite_fade_particle_spawn_radial(SpriteEffect *parent, int angle)
{
    SpriteEffect *e;
    float speed;
    if ((e = object_create_with_initializer(1, 0, 1)) != 0) {
        e->player = parent->player;
        e->update = sprite_fade_particle_update;
        e->position = parent->position;
        e->enabled = 1;
        e->flags = 15;
        e->blend_mode = 33;
        e->roll = e->pitch = 0;
        e->yaw = angle;
        e->scale_x = e->scale_y = e->scale_z = 1.0f;
        speed = (float)((rand() % 60) / 100) + 0.6f;
        e->velocity.x = math_sin_angle16(e->yaw) * speed;
        e->velocity.z = math_cos_angle16(e->yaw) * speed;
        e->acceleration.y = -2.0f;
        e->frame = (rand() % 100) % 7;
        e->delay = 0;
        e->timer = 100;
        sprite_fade_particle_advance_frame(e);
        item_apply_model_and_clear_masks(e, 71);
        actor_select_default_animation(e, 165);
        player_sfx_play(e->player, 74);
    }
}

void sprite_burst_flash_update(void *address)
{
    SpriteEffect *e = address;
    SpritePart *part;
    float base;
    switch (e->state) {
    case 0:
        part = e->part;
        base = 0.4f;
        part->scale_y =
            3.0f * math_sin_angle16((int)((float)(180 / e->frame) * 65536.0f / 360.0f)) + base;
        part->opacity = part->scale_y / base * 60.0f;
        if (--e->frame <= 0)
            ++e->state;
        break;
    case 1:
        object_destroy_and_unlink(e);
        break;
    }
}

void sprite_burst_flash_spawn(SpriteEffect *parent)
{
    SpritePart *part;
    SpriteEffect *e;
    if ((e = object_create_with_initializer(1, 0, 1)) != 0) {
        e->player = parent->player;
        e->update = sprite_burst_flash_update;
        e->position.x = parent->position.x;
        e->position.z = parent->position.z;
        e->position.y = parent->position.y + 70.0f;
        e->enabled = 1;
        e->flags = 15;
        e->blend_mode = 33;
        e->roll = e->yaw = e->pitch = 0;
        e->scale_x = e->scale_y = e->scale_z = 1.0f;
        e->frame = 30;
        part = e->part;
        model_bank_bind_single_part(part, 1, 84, effect_model_bank);
        part->enabled = 1;
        part->flags = 543;
        part->scale_x = part->scale_y = part->scale_z = 0.4f;
        part->red = part->green = part->blue = 1.0f;
    }
}

void sprite_burst_impact_update(SpriteEffect *e)
{
    switch (e->state) {
    case 0:
        if (--e->frame <= 0) {
            player_sfx_play(e->player, 90);
            e->enabled = 1;
            ++e->state;
        }
        break;
    case 1:
        e->position.y -= 50.0f;
        if (collision_body_rising(e)) {
            sprite_burst_flash_spawn(e);
            sprite_fade_particle_spawn_radial(e, e->yaw);
            sprite_fade_particle_spawn_radial(e, e->yaw + 0x5555);
            e->flags |= 0x200;
            e->color_x = e->color_y = e->color_z = 1.0f;
            e->frame = 12;
            ++e->state;
        }
        break;
    case 2:
        e->color_x *= 0.9f;
        e->color_y = e->color_z = e->color_x;
        if (--e->frame <= 0)
            ++e->state;
        break;
    case 3:
        object_destroy_and_unlink(e);
        break;
    }
}
