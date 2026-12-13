/* @unit 0c12212c-0c1224ec @fill 00 */
#include "ps2_math.h"
#include "ps2_main_state.h"
#include "ps2_actor.h"
typedef struct {
    signed char pulse, flicker;
} Blink;
typedef struct {
    signed char active, owner;
    char pad2[18];
    signed char phase;
    char pad21[7];
    short timer, frame, age;
    char pad34[6];
    Vec3 position;
    int pitch, yaw;
    char pad60[16];
    Vec3 velocity;
    char pad88[108];
    ModelPartRgba *models[2];
    char pad204[101];
    signed char hit;
    char pad306[722];
    int impact;
    char pad1032[20];
    Blink blink;
} Shot;
typedef struct {
    char pad0[14348];
    Vec3 aim;
    char pad14360[288];
} Player;
extern GamePlayer player_table[];
#define player_table ((Player *)player_table) /* this unit's view */
extern GameState game_state;

float math_sin_angle16(int);
float math_cos_angle16(int);
float math_signed_sqrt(float);
int math_atan_angle16(float);
void smoke_puff_spawn_colored_single(int, Vec3 *);
void audio_play_default_positioned_effect(int, Vec3 *);
void effect_spawn_model_frame_cycle(Shot *, Vec3 *, float, int);
void object_destroy_and_unlink(Shot *);

void actor_goal_leap_projectile_tick(Shot *shot)
{
    Player *p = &player_table[shot->owner];
    Blink *b = &shot->blink;
    Vec3 aim;
    int a, age;
    float speed;
    if (b->pulse) {
        shot->models[1]->scale.x += 0.2f;
        shot->models[1]->scale.y += 0.2f;
        shot->models[1]->scale.z += 0.1f;
        b->pulse--;
    } else if (b->flicker++ & 1) {
        shot->models[1]->scale.x = 0.7f;
        shot->models[1]->scale.y = 0.7f;
        shot->models[1]->scale.z = 1.2f;
    } else {
        shot->models[1]->scale.x = 1.3f;
        shot->models[1]->scale.y = 1.3f;
        shot->models[1]->scale.z = 0.8f;
    }
    shot->models[0]->rotation.z = (unsigned short)(shot->models[0]->rotation.z + 910);
    if (game_state.frame % 6 == 0)
        smoke_puff_spawn_colored_single(shot->owner, &shot->position);
    switch (shot->phase) {
    case 0:
    case 1:
        age = shot->age;
        if (age >= 7 && age < 40) {
            aim = p->aim;
            aim.y += 100.0f;
            aim.x = aim.x - shot->position.x;
            aim.y = aim.y - shot->position.y;
            aim.z = aim.z - shot->position.z;
            if (aim.x == 0.0f)
                aim.x = 0.000001f;
            a = math_atan_angle16(-aim.z / aim.x) & 0xffff;
            if (aim.x < 0.0f)
                a += 0x8000;
            a = (unsigned short)(a + 0x4000);
            a = (unsigned short)(a - shot->yaw);
            if (a & 0x8000)
                a |= 0xffff0000;
            if (a > 0)
                a = 546;
            else
                a = -546;
            shot->yaw = (unsigned short)(shot->yaw + a);
            a = math_atan_angle16(-math_signed_sqrt(aim.x * aim.x + aim.z * aim.z) / aim.y);
            if (aim.y < 0.0f)
                a += 0x8000;
            a = (unsigned short)(a + 0x4000);
            a = -a;
            a = (unsigned short)(a - shot->pitch);
            if (a & 0x8000)
                a |= 0xffff0000;
            if (a > 0)
                a = 546;
            else
                a = -546;
            shot->pitch = (unsigned short)(shot->pitch + a);
        }
        shot->age++;
        speed = 20.0f;
        shot->frame++;
        shot->velocity.x = math_sin_angle16(shot->yaw) * math_cos_angle16(shot->pitch) * speed;
        shot->velocity.z = math_cos_angle16(shot->yaw) * math_cos_angle16(shot->pitch) * speed;
        shot->velocity.y = -(math_sin_angle16(shot->pitch) * speed);
        shot->position.x += shot->velocity.x;
        shot->position.z += shot->velocity.z;
        shot->position.y += shot->velocity.y;
        if (--shot->timer == 0 || shot->hit || shot->impact) {
            audio_play_default_positioned_effect(208, &shot->position);
            shot->timer = 10;
            shot->phase = 4;
        }
        break;
    case 2:
    case 3:
        shot->position.x += shot->velocity.x;
        shot->position.y += shot->velocity.y;
        shot->position.z += shot->velocity.z;
        if (--shot->timer == 0 || shot->hit || shot->impact) {
            audio_play_default_positioned_effect(208, &shot->position);
            shot->timer = 5;
            shot->phase = 4;
        }
        break;
    case 4:
        effect_spawn_model_frame_cycle(shot, &shot->position, 2.0f, 0);
        shot->phase++;
        break;
    case 5:
        object_destroy_and_unlink(shot);
        break;
    }
}
