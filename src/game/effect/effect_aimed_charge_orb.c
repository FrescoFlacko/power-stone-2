/* @unit 0c12a3b8-0c12ae74 @fill 00 -extra=a=400 */
#include "ps2_render.h"
typedef struct Effect Effect;
typedef ModelPart Model;
struct Effect {
    char pad00[4];
    void (*update)(Effect *);
    char pad08[4];
    Effect *next;
    Effect *owner;
    signed char phase;
    char pad15[7];
    short timer, frame, delay, index;
    char pad24[4];
    Vec3 position;
    Ang3 rotation;
    Vec3 scale, velocity;
    char pad58[0x50];
    signed char visible;
    char pada9[0x1b];
    Model *models[16];
    char pad104[0x26];
    short hit[3];
    char pad130;
    signed char hit_131;
    char pad132[0x3715 - 0x132];
    signed char action;
    char pad3716[0x380c - 0x3716];
    Vec3 target;
};

extern void object_destroy_and_unlink(Effect *);
extern void player_voice_play(Effect *, int);
extern int collision_region_list_has_entries(Effect *);
extern signed char actor_find_tagged_opponent_b(Effect *);
extern void actor_select_player_animation(Effect *, int);
extern void effect_orbit_spark_ring_spawn(Effect *, unsigned char);
extern float math_signed_sqrt(float);
extern int math_atan_angle16(float);
extern float math_cos_angle16(int);
extern float math_sin_angle16(int);
extern int rand(void);
extern float effect_aimed_charge_orb_growth[], effect_aimed_charge_orb_speeds[],
    effect_aimed_charge_orb_velocities[];
extern Effect *object_list_head1[];

void effect_tick_aimed_charge_orb(Effect *obj)
{
    Effect *node;
    Vec3 target;
    float dx, dy, dz;
    int angle;
    unsigned short count;
    unsigned short a16;
    switch (obj->phase) {
    case 0:
        obj->timer = 30;
        ++obj->phase;
    case 1:
        if (obj->owner->action != 26) {
            obj->phase = 8;
            break;
        }
        if (--obj->timer == 0) {
            obj->visible = 1;
            actor_select_player_animation(obj, 99);
            player_voice_play(obj->owner, 33);
            effect_orbit_spark_ring_spawn(obj, 1);
            effect_orbit_spark_ring_spawn(obj, 2);
            effect_orbit_spark_ring_spawn(obj, 3);
            effect_orbit_spark_ring_spawn(obj, 1);
            effect_orbit_spark_ring_spawn(obj, 2);
            effect_orbit_spark_ring_spawn(obj, 3);
            obj->timer = 240;
            obj->frame = 80;
            obj->delay = 0;
            ++obj->phase;
        }
        break;
    case 2:
        if (obj->owner->action != 26) {
            obj->phase = 6;
            break;
        }
        obj->position = obj->owner->position;
        obj->position.y += 225.0f + 1000.0f * obj->scale.y;
        target = obj->owner->target;
        target.y += 0.0f + obj->scale.y * 1000.0f / 2.0f;
        dx = target.x - obj->position.x;
        dy = target.y - obj->position.y;
        dz = target.z - obj->position.z;
        if (dx == 0.0f)
            dx = 0.000001f;
        if (dy == 0.0f)
            dy = 0.000001f;
        if (dz == 0.0f)
            dz = 0.000001f;
        angle = math_atan_angle16(-dz / dx);
        if (dx < 0.0f)
            angle += 32768;
        obj->rotation.y = (unsigned short)(angle + 16384);
        angle = math_atan_angle16(-math_signed_sqrt(dx * dx + dz * dz) / dy);
        if (dy < 0.0f)
            angle += 32768;
        a16 = angle + 16384;
        angle = -a16;
        obj->rotation.x = angle;
        obj->rotation.x += 182U;
        obj->scale.x += (effect_aimed_charge_orb_growth)[obj->index] / 2000.0f / 80.0f;
        obj->scale.y += (effect_aimed_charge_orb_growth)[obj->index] / 2000.0f / 80.0f;
        obj->scale.z += (effect_aimed_charge_orb_growth)[obj->index] / 2000.0f / 80.0f;
        obj->models[1]->scale.x = (obj->scale.x + (float)(rand() % 100) / 1000.0f) - 0.05f;
        obj->models[1]->scale.y = (obj->scale.y + (float)(rand() % 100) / 1000.0f) - 0.05f;
        obj->models[1]->scale.z = (obj->scale.z + (float)(rand() % 100) / 1000.0f) - 0.05f;
        obj->models[1]->rotation.z += (int)((float)(rand() % 17) * 65536.0f / 360.0f);
        if (--obj->frame != 0)
            break;
        obj->velocity.x = effect_aimed_charge_orb_speeds[obj->index] *
                          math_sin_angle16(-obj->rotation.x + 81920) *
                          math_cos_angle16(-obj->rotation.y + 81920);
        obj->velocity.y =
            effect_aimed_charge_orb_speeds[obj->index] * math_cos_angle16(-obj->rotation.x + 81920);
        obj->velocity.z = effect_aimed_charge_orb_speeds[obj->index] *
                          math_sin_angle16(-obj->rotation.x + 81920) *
                          math_sin_angle16(-obj->rotation.y + 81920);
        if (!collision_region_list_has_entries(obj))
            obj->frame = 1;
        else
            obj->frame = 0;
        obj->hit_131 = 0;
        ++obj->phase;
        break;
    case 3:
        obj->models[0]->rotation.x += 182;
        obj->models[1]->scale.x = (obj->scale.x + (float)(rand() % 100) / 1000.0f) - 0.05f;
        obj->models[1]->scale.y = (obj->scale.y + (float)(rand() % 100) / 1000.0f) - 0.05f;
        obj->models[1]->scale.z = (obj->scale.z + (float)(rand() % 100) / 1000.0f) - 0.05f;
        obj->models[1]->rotation.z += (int)((float)(rand() % 17) * 65536.0f / 360.0f);
        obj->position.x += obj->velocity.x;
        obj->position.y -= obj->velocity.y;
        obj->position.z += obj->velocity.z;
        if (obj->hit_131) {
            obj->hit_131 = 0;
            obj->velocity.x = effect_aimed_charge_orb_velocities[obj->index] *
                              math_sin_angle16(-obj->rotation.x + 81920) *
                              math_cos_angle16(-obj->rotation.y + 81920);
            obj->velocity.y = effect_aimed_charge_orb_velocities[obj->index] *
                              math_cos_angle16(-obj->rotation.x + 81920);
            obj->velocity.z = effect_aimed_charge_orb_velocities[obj->index] *
                              math_sin_angle16(-obj->rotation.x + 81920) *
                              math_sin_angle16(-obj->rotation.y + 81920);
            if (actor_find_tagged_opponent_b(obj))
                obj->delay = obj->delay + 1;
        }
        if (obj->timer % 8 == 0) {
            if (obj->delay < 14) {
                obj->velocity.x = effect_aimed_charge_orb_speeds[obj->index] *
                                  math_sin_angle16(-obj->rotation.x + 81920) *
                                  math_cos_angle16(-obj->rotation.y + 81920);
                obj->velocity.y = effect_aimed_charge_orb_speeds[obj->index] *
                                  math_cos_angle16(-obj->rotation.x + 81920);
                obj->velocity.z = effect_aimed_charge_orb_speeds[obj->index] *
                                  math_sin_angle16(-obj->rotation.x + 81920) *
                                  math_sin_angle16(-obj->rotation.y + 81920);
                if (obj->timer % 16 == 0)
                    actor_select_player_animation(obj, 99);
                else
                    actor_select_player_animation(obj, 100);
            } else
                actor_select_player_animation(obj, 101);
        }
        if (!collision_region_list_has_entries(obj))
            obj->frame = 1;
        if (obj->delay == 14 || --obj->timer == 0 ||
            (collision_region_list_has_entries(obj) && obj->frame)) {
            obj->timer = 60;
            ++obj->phase;
        }
        break;
    case 4:
        obj->rotation.x = obj->rotation.x + 182;
        obj->scale.x = obj->scale.y = (obj->scale.z += (float)(rand() % 100) / 1000.0f - 0.051f);
        obj->models[1]->scale.x = obj->scale.x;
        obj->models[1]->scale.y = obj->scale.y;
        obj->models[1]->scale.z = obj->scale.z;
        obj->models[1]->rotation.z += (int)((float)(rand() % 17) * 65536.0f / 360.0f);
        obj->scale.z -= 0.01f;
        obj->scale.x = obj->scale.y = obj->scale.z;
        obj->models[0]->scale.x = (float)(rand() % 100) / 1000.0f - 0.05f;
        obj->models[0]->scale.y = (float)(rand() % 100) / 1000.0f - 0.05f;
        obj->models[0]->scale.z = (float)(rand() % 100) / 1000.0f - 0.05f;
        obj->models[1]->scale.x = (obj->scale.x + (float)(rand() % 100) / 1000.0f) - 0.05f;
        obj->models[1]->scale.y = (obj->scale.y + (float)(rand() % 100) / 1000.0f) - 0.05f;
        obj->models[1]->scale.z = (obj->scale.z + (float)(rand() % 100) / 1000.0f) - 0.05f;
        obj->models[1]->rotation.z += (int)((float)(rand() % 17) * 65536.0f / 360.0f);
        if ((obj->timer = obj->timer - 1) == 0 || obj->scale.x < 0.1f) {
            obj->models[1]->active = 0;
            obj->hit[0] = 0;
            obj->hit[1] = 0;
            obj->hit[2] = 0;
            obj->timer = 15;
            ++obj->phase;
        }
        break;
    case 5:
        obj->scale.x += 0.2f;
        obj->scale.y += 0.2f;
        obj->scale.z += 0.2f;
        obj->models[1]->scale.x = obj->scale.x;
        obj->models[1]->scale.y = obj->scale.y;
        obj->models[1]->scale.z = obj->scale.z;
        obj->models[1]->rotation.z += (int)((float)(rand() % 17) * 65536.0f / 360.0f);
        obj->hit[0] = 0;
        obj->hit[1] = 0;
        obj->hit[2] = 0;
        if (--obj->timer == 0) {
            ++obj->phase;
            ++obj->phase;
            ++obj->phase;
        }
        break;
    case 6:
        obj->rotation.x = obj->rotation.x + 182;
        obj->scale.z -= 0.005f;
        obj->scale.x = obj->scale.y = obj->scale.z;
        obj->models[1]->scale.x = (obj->scale.x + (float)(rand() % 100) / 1000.0f) - 0.05f;
        obj->models[1]->scale.y = (obj->scale.y + (float)(rand() % 100) / 1000.0f) - 0.05f;
        obj->models[1]->scale.z = (obj->scale.z + (float)(rand() % 100) / 1000.0f) - 0.05f;
        obj->models[1]->rotation.z += (int)((float)(rand() % 17) * 65536.0f / 360.0f);
        if (obj->scale.x < 0.0f) {
            obj->models[0]->active = 0;
            obj->models[1]->active = 0;
            obj->hit[0] = 0;
            obj->hit[1] = 0;
            obj->hit[2] = 0;
            obj->timer = 90;
            ++obj->phase;
        }
        break;
    case 7:
        if ((obj->timer = obj->timer - 1) == 0)
            ++obj->phase;
        break;
    case 8: {
        Effect *next;
        count = 0;
        for (node = object_list_head1[0]; node; node = next) {
            next = node->next;
            if (node->update == effect_tick_aimed_charge_orb)
                count = count + 1;
        }
    }
        if (count == 1)
            player_voice_play(obj->owner, 34);
        object_destroy_and_unlink(obj);
        break;
    }
}
