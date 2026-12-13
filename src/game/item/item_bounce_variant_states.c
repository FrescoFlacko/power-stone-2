/* @unit 0c0ef0cc-0c0efb30 @fill 00 -extra=a=400 */
#include "ps2_math.h"
#include "ps2_render.h"
#include "ps2_actor.h"
typedef struct CanonActor {
    unsigned char _l3p0[0x15];
    signed char phase; /* +0x15 */
    signed char phase_16; /* +0x16 */
    unsigned char _l3p1[0x5];
    short timer; /* +0x1C */
    short frame; /* +0x1E */
    unsigned char _l3p2[0x8];
    Vec3 position; /* +0x28 */
    unsigned char _l3p3[0x18];
    Vec3 velocity; /* +0x4C */
    Vec3 acceleration; /* +0x58 */
    unsigned char _l3p4[0xC6];
    short angles[3]; /* +0x12A */
} CanonActor;
typedef ModelPart Model;
typedef struct Item {
    signed char active, id, variant;
    char pad3[13];
    struct Item *owner;
    signed char phase, step, sub, movement;
    char pad18[0x1e - 0x18];
    short hop, blink, flap;
    char pad24[0x28 - 0x24];
    Vec3 position;
    int pitch, yaw, roll;
    char pad40[0x4c - 0x40];
    Vec3 velocity;
    char pad58[4];
    float gravity;
    char pad60[0xa8 - 0x60];
    signed char hidden;
    char pada9[0xc4 - 0xa9];
    Model *models[3];
    char padd0[0x12a - 0xd0];
    short glow, glow2;
    char pad12e[0x131 - 0x12e];
    signed char wall_x, wall_z;
    char pad133[0x160 - 0x133];
    float life;
} Item;
typedef struct {
    signed char tag, player, kind, index;
    char pad4[0x14 - 4];
    signed char mode, phase, step;
    char pad17[5];
    short timer;
    char pad1e[0x28 - 0x1e];
    float position[3];
    char pad34[12];
    float scale[3];
    char pad4c[16];
    float acceleration_y;
    char pad60[0xa8 - 0x60];
    signed char visible;
    char padA9[3];
    short flags;
    char padAE[0xc4 - 0xae];
    ModelPartRgba *model;
    ModelPartRgba *part2, *part3;
    char padD0[0x12a - 0xd0];
    short include, exclude;
} PhaseEffect_u1;
extern int collision_body_rising(Item *);
extern void audio_send_indexed_command_pair(int, Vec3 *);
extern GamePlayer player_table[];
extern Vec3 item_bounce_steer_delta;
extern int math_atan2_angle16(float, float);
extern int math_atan_angle16(float);
extern float math_signed_sqrt(float);
extern float vector3_point_distance(Vec3 *, Vec3 *);
extern float math_sin_angle16(int);
extern float math_cos_angle16(int);
extern void item_bounce_gravity_fall(Item *p);
extern void item_bounce_wall_damage(Item *p);
extern void item_bounce_hop_state(Item *p);
extern void item_bounce_blink_state(Item *p);
extern void item_bounce_wing_flap(Item *p);
extern void item_bounce_steer_yaw(Item *o, int divisor);
extern void item_bounce_track_owner_angles(Item *o);
extern void item_bounce_select_player_target(Item *o, int nearest);
extern void item_bounce_track_flight_tick(Item *p);
extern void item_bounce_homing_lifecycle(PhaseEffect_u1 *effect);
extern int rand(void);
extern void item_bounce_steered_drift(Item *p);
extern void item_bounce_wander_step(Item *p);
extern void item_bounce_rise_then_drift(char *e);
extern void item_bounce_wander_lifecycle(PhaseEffect_u1 *p);

void item_bounce_gravity_fall(Item *p)
{
    if (collision_body_rising(p))
        p->velocity.y = 0.0f;
    p->velocity.y += p->gravity;
    p->position.y += p->velocity.y;
}

void item_bounce_wall_damage(Item *p)
{
    if (p->wall_x)
        --p->life;
    if (p->wall_z)
        p->life -= 1.0f + 1.0f;
    if (p->wall_x || p->wall_z) {
        if (!(p->life > 0.0f))
            p->step = 4;
        else
            p->step = 3;
        p->sub = p->wall_x = p->wall_z = 0;
    }
}

void item_bounce_hop_state(Item *p)
{
    switch (p->sub) {
    case 0:
        p->sub++;
        p->hop = 180;
        p->roll = 0;
        p->pitch = 0;
        p->velocity.y = 10.0f;
        p->gravity = -1.0f;
        p->glow = 0;
        p->models[1]->rotation.x = p->models[2]->rotation.x = p->models[1]->rotation.y =
            p->models[2]->rotation.y = 0;
    case 1:
        if (--p->hop <= 0)
            p->sub++;
        break;
    default:
        p->step--;
        p->sub = 0;
        break;
    }
}

void item_bounce_blink_state(Item *p)
{
    switch (p->sub) {
    case 0:
        p->sub++;
        p->blink = 60;
        p->gravity = -1.0f;
        p->glow = 0;
        p->glow2 = 0;
    case 1:
        p->hidden ^= 1;
        if (--p->blink <= 0)
            p->sub++;
        break;
    default:
        p->phase++;
        break;
    }
}

void item_bounce_wing_flap(Item *p)
{
    if (++p->flap > 6) {
        p->flap = 0;
        audio_send_indexed_command_pair(0x55, &p->position);
    }
    p->models[1]->rotation.x = p->flap < 3 ? 0 : 0x2aaa;
    p->models[2]->rotation.x = p->flap < 3 ? 0 : 0x2aaa;
    p->models[1]->rotation.y = p->flap < 3 ? 0 : -0x1555;
    p->models[2]->rotation.y = p->flap < 3 ? 0 : 0x1555;
}

void item_bounce_steer_yaw(Item *o, int divisor)
{
    Vec3 delta;
    int angle;
    delta = item_bounce_steer_delta;
    delta.x = o->owner->position.x - o->position.x;
    delta.z = o->owner->position.z - o->position.z;
    if (delta.z == 0.0f)
        delta.z = 0.00001f;
    angle = math_atan2_angle16(delta.x, delta.z);
    if (angle - o->yaw > 0x8000)
        angle -= 0x10000;
    if (angle - o->yaw < -0x8000)
        angle += 0x10000;
    o->yaw += (angle - o->yaw) / divisor;
}

void item_bounce_track_owner_angles(Item *o)
{
    Vec3 d;
    int angle, step;
    d = o->owner->position;
    d.x = d.x - o->position.x;
    d.y = d.y - o->position.y + 100.0f;
    d.z = d.z - o->position.z;
    if (d.x == 0.0f)
        d.x = 0.000001f;
    angle = math_atan_angle16(-d.z / d.x) & 0xffff;
    if (d.x < 0.0f)
        angle += 0x8000;
    angle = (angle + 0x4000) & 0xffff;
    angle = (angle - o->yaw) & 0xffff;
    if (angle & 0x8000)
        angle |= 0xffff0000;
    if (angle > 0)
        step = 546;
    else
        step = -546;
    o->yaw = (unsigned short)(o->yaw + step);
    angle = math_atan_angle16(-math_signed_sqrt(d.x * d.x + d.z * d.z) / d.y);
    if (d.y < 0.0f)
        angle += 0x8000;
    angle = (angle + 0x4000) & 0xffff;
    angle = -angle;
    angle = (angle - o->pitch) & 0xffff;
    if (angle & 0x8000)
        angle |= 0xffff0000;
    if (angle > 0)
        step = 546;
    else
        step = -546;
    o->pitch = (unsigned short)(o->pitch + step);
}

void item_bounce_select_player_target(Item *o, int nearest)
{
    float best, d;
    int i;
    GamePlayer *pos, *near, *far;
    if (nearest)
        best = 10000.0f;
    else
        best = 0.0f;
    i = 0;
    far = player_table;
    near = player_table;
    pos = player_table;
    do {
        if (player_table[i].present && player_table[i].kind != 13) {
            d = vector3_point_distance(&o->position, &pos->position);
            if (nearest) {
                if (best > d) {
                    best = d;
                    o->owner = (Item *)near;
                }
            } else if (d > best) {
                best = d;
                o->owner = (Item *)far;
            }
        }
        ++i;
        far = far + 1;
        near = near + 1;
        pos = pos + 1;
    } while (i < 4);
}

void item_bounce_track_flight_tick(Item *p)
{
    switch (p->sub) {
    case 0:
        p->sub++;
        p->hop = 60;
        p->glow = 15;
        p->glow2 = -17;
        item_bounce_select_player_target(p, 0);
        item_bounce_track_owner_angles(p);
    case 1:
        if (--p->hop <= 0) {
            p->sub++;
            p->movement = 0;
            p->hop = 60;
            break;
        }
        goto move;
    case 2:
        if (--p->hop <= 0) {
            p->sub--;
            p->movement = 0;
            p->hop = 60;
            break;
        }
        item_bounce_track_owner_angles(p);
    move : {
        float speed = 10.0f;
        p->velocity.x = math_sin_angle16(p->yaw) * math_cos_angle16(p->pitch) * speed;
        p->velocity.z = math_cos_angle16(p->yaw) * math_cos_angle16(p->pitch) * speed;
        p->velocity.y = -(math_sin_angle16(p->pitch) * speed);
        p->position.x += p->velocity.x;
        p->position.z += p->velocity.z;
        p->position.y += p->velocity.y;
        break;
    }
    case 3:
        p->sub++;
        break;
    }
    item_bounce_wing_flap(p);
}

void item_bounce_homing_lifecycle(PhaseEffect_u1 *effect)
{
    switch (effect->phase) {
    case 0:
        ++effect->phase;
        effect->timer = 420;
        effect->acceleration_y = -1.0f;
    case 1:
        switch (effect->step) {
        case 0:
        case 1:
            ++effect->step;
            break;
        default:
            ++effect->phase;
            effect->step = 0;
            effect->include = 15;
            effect->exclude = -17;
        }
        item_bounce_wing_flap((void *)effect);
        break;
    case 2:
        if (--effect->timer <= 0) {
            effect->phase = 99;
            effect->step = 0;
        } else {
            item_bounce_track_flight_tick((void *)effect);
        }
        item_bounce_wall_damage((void *)effect);
        break;
    case 3:
        item_bounce_hop_state((void *)effect);
        item_bounce_wall_damage((void *)effect);
        break;
    default:
        item_bounce_blink_state((void *)effect);
    }
    item_bounce_gravity_fall((void *)effect);
    return;
}

void item_bounce_steered_drift(Item *p)
{
    switch (p->sub) {
    case 0:
        p->sub++;
        item_bounce_select_player_target(p, 0);
        p->glow = 15;
        p->glow2 = -17;
        p->hop = 60;
        p->blink = 0;
    case 1:
        item_bounce_steer_yaw(p, 60);
        if (--p->hop <= 0) {
            p->sub++;
            p->movement = 0;
            p->hop = 60;
        }
        if (p->blink <= 10) {
            p->blink = p->blink + 1;
            goto move;
        }
        goto move;
    case 2:
        if (--p->hop <= 0) {
            p->sub--;
            p->movement = 0;
            p->hop = 60;
            p->velocity.x = p->velocity.z = 0.0f;
        }
        if (p->blink <= 10)
            p->blink = p->blink + 1;
    move:
        p->velocity.x = (float)p->blink * math_sin_angle16(p->yaw);
        p->velocity.z = (float)p->blink * math_cos_angle16(p->yaw);
        p->position.x += p->velocity.x;
        p->position.z += p->velocity.z;
        break;
    default:
        p->sub++;
        break;
    }
    item_bounce_wing_flap(p);
}

void item_bounce_rise_then_drift(char *e)
{
    switch (((((CanonActor *)(e))->phase))) {
    case 0:
        ((((CanonActor *)(e))->phase))++;
        ((((CanonActor *)(e))->timer)) = 420;
        ((((CanonActor *)(e))->acceleration.y)) = -1.0f;
    case 1:
        switch (((((CanonActor *)(e))->phase_16))) {
        case 0:
            ((((CanonActor *)(e))->phase_16))++;
            ((((CanonActor *)(e))->frame)) = 30;
            ((((CanonActor *)(e))->velocity.y)) = 2.0f;
        case 1:
            ((((CanonActor *)(e))->position.y)) += ((((CanonActor *)(e))->velocity.y));
            if (--((((CanonActor *)(e))->frame)) <= 0) {
                ((((CanonActor *)(e))->phase_16))++;
                ((((CanonActor *)(e))->velocity.y)) = 0.0f;
            }
            break;
        default:
            ((((CanonActor *)(e))->phase))++;
            ((((CanonActor *)(e))->phase_16)) = 0;
            ((((CanonActor *)(e))->angles[0])) = 15;
            ((((CanonActor *)(e))->angles[1])) = -17;
            break;
        }
        item_bounce_wing_flap((void *)e);
        return;
    case 2:
        if (--((((CanonActor *)(e))->timer)) <= 0) {
            ((((CanonActor *)(e))->phase)) = 99;
            ((((CanonActor *)(e))->phase_16)) = 0;
        } else
            item_bounce_steered_drift((void *)e);
        item_bounce_wall_damage((void *)e);
        return;
    case 3:
        item_bounce_hop_state((void *)e);
        item_bounce_wall_damage((void *)e);
        break;
    default:
        item_bounce_blink_state((void *)e);
        break;
    }
    item_bounce_gravity_fall((void *)e);
}

void item_bounce_wander_step(Item *p)
{
    int angle, delta;
    switch (p->sub) {
    case 0:
        if (--p->hop <= 0) {
            p->sub++;
            p->blink = p->blink + rand() % 180 - 90;
            p->hop = 30;
        }
        break;
    case 1:
        angle = (int)(((float)p->blink * 65536.0f) / 360.0f);
        if (angle - p->yaw > 32768)
            angle -= 65536;
        if (angle - p->yaw > -32768)
            angle += 65536;
        delta = angle - p->yaw;
        p->yaw += delta / 30;
        if (--p->hop <= 0) {
            p->sub++;
            p->hop = 30;
        }
        break;
    case 2:
        p->position.x += 10.0f * math_sin_angle16(p->yaw);
        p->position.z += 10.0f * math_cos_angle16(p->yaw);
        if (--p->hop <= 0) {
            p->sub = 0;
            p->hop = 10;
        }
        break;
    }
}

void item_bounce_wander_lifecycle(PhaseEffect_u1 *p)
{
    switch (p->phase) {
    case 0:
        ++p->phase;
        p->timer = 420;
        p->acceleration_y = -1.0f;
    case 1:
        ++p->phase;
        p->step = 0;
        p->include = 15;
        p->exclude = -17;
    case 2:
        if (--p->timer <= 0) {
            p->phase = 99;
            p->step = 0;
        } else {
            item_bounce_wander_step((void *)p);
        }
        item_bounce_wall_damage((void *)p);
        break;
    case 3:
        item_bounce_hop_state((void *)p);
        item_bounce_wall_damage((void *)p);
        break;
    default:
        item_bounce_blink_state((void *)p);
        break;
    }
    item_bounce_gravity_fall((void *)p);
}

extern void object_destroy_and_unlink(void *);

typedef struct {
    unsigned char pad00[2];
    signed char kind;
    unsigned char pad03[0x14 - 3];
    signed char phase_14;
    unsigned char pad15[0xa8 - 0x15];
    signed char visible;
    unsigned char padA9[0x160 - 0xa9];
    float health;
} BounceActor;

void item_bounce_dispatch_variant(BounceActor *p)
{
    switch (p->phase_14) {
    case 0:
        p->phase_14++;
        p->visible = 1;
        p->health = 1.0f + 1.0f;
    case 1:
        switch (p->kind) {
        case 0:
        default:
            item_bounce_homing_lifecycle((void *)p);
            break;
        case 1:
            item_bounce_rise_then_drift((void *)p);
            break;
        case 2:
            item_bounce_wander_lifecycle((void *)p);
            break;
        }
        break;
    case 2:
        item_bounce_blink_state((void *)p);
        break;
    default:
        object_destroy_and_unlink(p);
        break;
    }
}
