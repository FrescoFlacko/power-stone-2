/* @unit 0c137f0c-0c137f74 @fill 00 */
#include "ps2_object.h"

extern ObjectHead *object_create_with_initializer(int, int, int);
extern void effect_action26_orbit_update(ObjectHead *);
extern void actor_select_player_animation(ObjectHead *, int);
extern void collision_body_config_set(ObjectHead *, int, int, int, int, int, int, int);

void spawn_actor_spin_effect(signed char player)
{
    ObjectHead *effect;
    short wide;

    if ((effect = object_create_with_initializer(1, 0, 3)) == 0)
        return;
    effect->player = player;
    effect->update = effect_action26_orbit_update;
    actor_select_player_animation(effect, 48);
    wide = 240;
    collision_body_config_set(effect, 1, 55, 0, wide + 16, ~(1 << effect->player), 0, wide);
}
