/* @unit 0c13e824-0c13e90c @fill 00 -extra=a=400 */
#include "ps2_math.h"
#include "ps2_actor.h"
/* Effect object spawners and their state handlers. Offsets follow the engine object layout. */
#define B(p, o) (*(signed char *)((char *)(p) + (o)))
#define W(p, o) (*(short *)((char *)(p) + (o)))
#define L(p, o) (*(int *)((char *)(p) + (o)))
#define F(p, o) (*(float *)((char *)(p) + (o)))
#define P(p, o) (*(char **)((char *)(p) + (o)))
extern GamePlayer player_table[];
#define PLAYER(i) (player_table + 14648 * (i))
#define TBL(a, i) (*(int *)((a) + 4 * (i)))

extern char *object_create_with_initializer(int, int, int);
extern int model_bank_get_part_count(int, int);
extern int model_bank_bind_part_origin(char *, int, int, int);
extern void collision_body_config_set(char *, int, int, int, int, int, int, int);
extern void actor_select_player_animation(char *, int);
extern void matrix_extract_origin_thunk(void *, void *);
extern void object_destroy_and_unlink(char *);
extern float math_sin_angle16(int);
extern float math_cos_angle16(int);
extern void vector3_add_in_place(void *, void *);
extern void matrix_load_extension_identity(void);
extern void matrix_rotate_xz_by_angle(int);
extern void matrix_transform_point_xyz(void *, void *);
extern void effect_cycle_six_model_frames(char *);
extern void effect_spawn_camera_offset_follower(char *);
extern void effect_homing_scatter_spawn(char *, int);
extern void player_voice_play(char *, int);
extern void actor_track_target_yaw_pitch(char *, Vec3 *, int, float);
extern int rand(void);
extern int player_effect_model_banks[];
void effect_growing_ring_tick(char *);
void effect_rising_homing_update(char *);

/* manual: spawns the growing-ring effect handled by effect_growing_ring_tick at the owner's position. */
void effect_spawn_growing_ring(char *p, char sound);

/* manual: ring effect: launches along the facing angle, grows, then fades out. */
/* manual: keep the ring's scale and fade in locals until their shared stores. */
void effect_growing_ring_tick(char *object);

/* manual: spinning effect that follows its owner, flashes, then fades; ends when the player leaves state 26. */
void effect_owner_rising_glow_tick(char *p);

typedef struct Part {
    char flag;
    char pad1[5];
    short w6;
    char pad8[116];
    int v124;
} Part;
typedef struct Src {
    char pad[56];
    int v56;
} Src;
typedef struct Obj {
    char b0;
    signed char kind;
    signed char dir;
    char p3;
    void (*fn)(char *);
    char pad8[8];
    char *owner;
    char pad20[32];
    Vec3 pos;
    Vec3 scale;
    char pad76[92];
    signed char s168;
    signed char s169;
    char pad170[2];
    short w172;
    char pad174[22];
    Part *parts[2];
} Obj;

/* manual: spawns the two-part spinning effect handled by effect_owner_rising_glow_tick. */
void effect_spawn_spinning_pair(char *p, char dir)
{
    int j;
    Obj *o;
    if (0 != (o = (Obj *)object_create_with_initializer(5, 0, 2))) {
        o->kind = *((signed char *)(((char *)p) + 1));
        o->fn = effect_owner_rising_glow_tick;
        o->dir = dir;
        o->pos = *((Vec3 *)(p + 52));
        o->scale.x = o->scale.y = o->scale.z = 1.0f;
        o->s168 = 0;
        o->w172 = 31;
        o->s169 = 33;
        for (j = 0; j < 2; j++) {
            model_bank_bind_part_origin((char *)o->parts[j], 0, 6,
                                        player_effect_model_banks[o->kind]);
            o->parts[j]->flag = 1;
            o->parts[j]->w6 = 15;
            o->parts[j]->v124 = ((Src *)p)->v56 + j * 0x8000;
        }
        o->owner = p;
    }
}

/* manual: spawns the thrown effect handled by effect_rising_homing_update, placed from per-kind tables. */
void effect_spawn_rising_homing_orb(char *p, int kind);

/* manual: thrown effect: waits, rises, sways, homes on the player, then fades out. */
void effect_rising_homing_update(char *p);

/* manual: spark particle: random speed along the facing angle, moves for 60 frames. */
void effect_scatter_particle_update(char *p);
