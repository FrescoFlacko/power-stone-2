/* @unit 0c15d044-0c15d194 @fill 00 */
#include "ps2_math.h"
#include "ps2_actor.h"
typedef struct {
    signed char kind, player;
    char pad2[18];
    signed char state;
    char pad21[7];
    short timer;
    char pad30[10];
    Vec3 position;
    char pad52[24];
    Vec3 velocity;
} Object;
typedef struct {
    char pad0[40];
    Vec3 position;
    char pad52[1020];
    unsigned short flags;
    char pad1074[13027];
    signed char action;
    char pad14102[35];
    signed char phase;
    char pad14138[510];
} Player;
extern GamePlayer player_table[];
#define player_table ((Player *)player_table)
int rand(void);
float math_sin_angle16(int);
float math_cos_angle16(int);
void object_destroy_and_unlink(Object *);
void effect_pair_follow_jitter_tick(Object *effect)
{
    Player *player = &player_table[effect->player];
    int angle;
    float speed;
    switch (effect->state) {
    case 0:
        effect->position = player->position;
        if (player->flags & 0x3c00) {
            angle = (int)((float)((rand() % 36) * 10) * 65536.0f / 360.0f);
            speed = (float)(rand() % 5) + 3.0f;
            effect->velocity.x = math_sin_angle16(angle) * speed;
            effect->velocity.z = math_cos_angle16(angle) * speed;
            effect->timer = 5;
        }
        if (effect->timer) {
            if (--effect->timer == 0) {
                effect->velocity.x = effect->velocity.z = 0.0f;
            }
        }
        effect->position.x += effect->velocity.x;
        effect->position.y += effect->velocity.y;
        effect->position.z += effect->velocity.z;
        if (player->action != 32 || player->phase != 27)
            ++effect->state;
        break;
    case 1:
        object_destroy_and_unlink(effect);
        break;
    }
}
