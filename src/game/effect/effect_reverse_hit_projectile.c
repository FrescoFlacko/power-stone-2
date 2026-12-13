/* @unit 0c162fd0-0c163144 @fill 00 */
#include "ps2_math.h"
extern char effect_reverse_hit_projectile_def[];
/* Effect objects: two travelling shots that hit, bounce or fade (the second keeps its last
   position to aim along its path), a slower shot that bursts on a reversed hit, an expanding
   puff, a spray spawner and its droplet, a splash spawner, and a two-part colour fade.
   Offsets follow the engine object layout. */
#define B(p, o) (*(signed char *)((char *)(p) + (o)))
#define W(p, o) (*(short *)((char *)(p) + (o)))
#define L(p, o) (*(int *)((char *)(p) + (o)))
#define F(p, o) (*(float *)((char *)(p) + (o)))
#define P(p, o) (*(char **)((char *)(p) + (o)))
extern int effect_model_bank;
extern int object_pool_free_count;
#define RES effect_model_bank
#define ACTIVE object_pool_free_count
#define V(p, o) (*(Vec3 *)((char *)(p) + (o)))

extern void smoke_puff_spawn_rgb_single(void *, float, float, float, float);


extern void effect_spawn_audible_puff(int, void *, int, float);
extern void effect_spawn_silent_puff(int, void *, int, float);

extern void object_destroy_and_unlink(char *);
extern void vector3_add(void *, void *, void *);

extern float vector3_normalize_and_get_length(void *);
extern float vector3_dot_product(void *, void *);
extern void audio_play_default_positioned_effect(int, void *);


/* manual: shot with two flight modes; aims along its velocity, hits (kind 10), bounces off (effect_spawn_audible_puff) or fades after its timer. */


/* manual: shot that remembers its last position (+0x41c) to aim along its path; bursts on a hit or a reversed contact, fades after its timer. */


/* manual: slow shot; bounces off on a hit, bursts (effect_spawn_silent_puff, sound 209) when it meets a reversed contact, fades after its timer. */
void effect_tick_reverse_hit_projectile(char *p)
{
    struct ObjectFields {
        char pad0[1];
        signed char owner;
        char pad2[18];
        signed char state;
        char pad21[7];
        short timer;
        char pad30[10];
        Vec3 position;
        char pad52[24];
        Vec3 velocity;
        char pad88[80];
        signed char enabled;
        char pad169[136];
        signed char hit1;
        signed char hit2;
        char pad307[69];
        Vec3 contact;
        char pad388[640];
        int contact_valid;
    } *o = (void *)p;
    Vec3 d, v;
    float s;
    switch (o->state) {
    case 0:
        ++o->state;
        o->enabled = 1;
    case 1:
        s = 0.5f;
        if (o->hit1 || o->hit2) {
            effect_spawn_audible_puff(o->owner, &o->position, 2, s);
            goto kill;
        }
        if (o->contact_valid) {
            d = o->contact;
            if (vector3_normalize_and_get_length(&d) != 0.0f) {
                v = o->velocity;
                if (vector3_normalize_and_get_length(&v) != 0.0f) {
                    if (vector3_dot_product(&d, &v) < -0.5f) {
                        effect_spawn_silent_puff(o->owner, &o->position, 2, s);
                        audio_play_default_positioned_effect(209, &o->position);
                        goto kill;
                    }
                }
            }
        }
        if (!(o->timer & 2) && ACTIVE > 20)
            smoke_puff_spawn_rgb_single(&o->position, 1.0f, 1.0f, 1.0f, 1.0f);
        if (--o->timer <= 0) {
        kill:
            object_destroy_and_unlink((char *)o);
        } else {
            goto move;
        }
        return;
    }
    return;
move:
    vector3_add(&o->position, &o->position, &o->velocity);
}

/* manual: expanding puff; grows by a fifth of its size per frame, plays a sound by size, shrinks its growth, then fades out. */
/* manual: use typed object fields at the original offsets. */


/* manual: spawns a spray object (handler effect_tick_growing_pulse) at pos with heading angle; k selects kind 1 (with a hit area excluding player pl) or 5. */
/* manual: use typed object fields at the original offsets. */


/* manual: spray droplet; steps its frame every 4 ticks, grows, brightens then dims its colour over 10-tick phases, moves with gravity. */


/* manual: spawns a splash object (handler effect_variant_burst_tick) of kind 0-3 at pos for player pl; kinds 0 and 3 get a hit area, sizes by kind. */


/* manual: two-part fade; both parts take colour and scale curves from the tables at 0x0c2a3068..0x0c2a30b4 over the frame window, then end. */


/* from src/gen_d.c */


int effect_launch_configured_projectile(int, int, int, int);


void effect_spawn_reverse_hit_projectile(int a4, int a5, int a6);


void effect_spawn_reverse_hit_projectile(int owner, int position, int angle)
{
    struct Spawned {
        char pad[4];
        void (*handler)(char *);
        char pad8[20];
        short timer;
    } * object;
    object = (void *)effect_launch_configured_projectile(
        owner, position, angle, ((unsigned int)effect_reverse_hit_projectile_def));
    if (object != 0) {
        object->handler = effect_tick_reverse_hit_projectile;
        object->timer = 120;
    }
}
