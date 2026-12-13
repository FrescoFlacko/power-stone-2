/* @unit 0c16d1ec-0c16d304 @fill EE */
#include "ps2_math.h"
extern char effect_oppose_direction_def[];
typedef struct {
    signed char tag, player;
    char pad2[18];
    signed char phase;
    char pad15[7];
    short timer;
    char pad1e[10];
    Vec3 position;
    char pad34[24];
    Vec3 velocity;
    char pad58[80];
    signed char visible;
    char pada9[136];
    signed char hit_a, hit_b;
    char pad133[69];
    Vec3 direction;
    char pad184[640];
    int check_direction;
} DirectionEffect;
float vector3_normalize_and_get_length(Vec3 *);
float vector3_dot_product(Vec3 *, Vec3 *);
void player_sfx_play(int, int);
void object_destroy_and_unlink(DirectionEffect *);
void vector3_add(Vec3 *, Vec3 *, Vec3 *);
int effect_launch_configured_projectile(int, int, int, int);

void effect_oppose_direction_tick(DirectionEffect *effect)
{
    Vec3 direction, velocity;
    switch (effect->phase) {
    case 0:
        ++effect->phase;
        effect->visible = 1;
    case 1:
        if (effect->hit_a || effect->hit_b)
            goto kill;
        else if (effect->check_direction) {
            direction = effect->direction;
            if (vector3_normalize_and_get_length(&direction) != 0.0f) {
                velocity = effect->velocity;
                if (vector3_normalize_and_get_length(&velocity) != 0.0f &&
                    vector3_dot_product(&direction, &velocity) < -0.5f) {
                    player_sfx_play(effect->player, 75);
                    goto kill;
                }
            }
        }
        if (--effect->timer <= 0) {
        kill:
            object_destroy_and_unlink(effect);
            return;
        }
        vector3_add(&effect->position, &effect->position, &effect->velocity);
        break;
    case 2:
    default:
        break;
    }
}

void effect_oppose_direction_spawn(int owner, int position, int angle)
{
    struct Spawned {
        char pad[4];
        void (*callback)(DirectionEffect *);
        char pad8[20];
        short timer;
    } * e;
    e = (void *)effect_launch_configured_projectile(owner, position, angle,
                                                    ((unsigned int)effect_oppose_direction_def));
    if (e) {
        e->callback = effect_oppose_direction_tick;
        e->timer = 120;
    }
}
