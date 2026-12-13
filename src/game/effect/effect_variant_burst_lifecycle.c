/* @unit 0c163670-0c163a70 @fill 00 -extra=a=400 */
#include "ps2_math.h"
#include "ps2_render.h"
/* @unit 0c163670-0c1638b4 @fill 00 -extra=a=400 */
typedef ModelPart Model;
typedef struct {
    signed char count, frame;
} Work;
typedef struct Obj Obj;
struct Obj {
    signed char active, id, variant;
    char pad3;
    void (*callback)(Obj *);
    char pad8[19];
    signed char b27;
    short timer, delay, handle, w34;
    char pad36[4];
    Vec3 position;
    Vec3 rotation;
    Vec3 scale;
    Vec3 velocity;
    Vec3 accel;
    char pad100[68];
    signed char visible, s169;
    char pad170[2];
    short fade;
    char pad174[22];
    Model *parts[25];
    char pad296[2];
    short masks[2];
    char pad302[750];
    Work work;
};
extern int effect_model_bank;
typedef struct {
    signed char pad[14];
    signed char a;
    signed char b;
} AnimTbl;
extern const AnimTbl effect_variant_burst_anims[];
extern const Vec3 effect_variant_burst_zero_velocity, effect_variant_burst_zero_rotation,
    effect_variant_burst_gravity;
extern int model_bank_get_part_count(int, int);
extern void *object_create_with_initializer(int, int, int);
extern int model_bank_bind_part_origin(Model *, int, int, int);
extern void actor_select_default_animation(Obj *, int);
extern void collision_body_config_set(Obj *, signed char, signed char, signed char, short, short,
                                      short, short);
extern int rand(void);
void effect_variant_burst_tick(Obj *);

void effect_frame_cycle_init(Obj *o, signed char count, signed char frame)
{
    Work *w = &o->work;
    w->count = count;
    w->frame = frame;
}

int effect_frame_cycle_step(Obj *o, signed char count, signed char first, signed char last)
{
    Work *w = &o->work;
    if ((--w->count) <= 0) {
        w->count = count;
        if ((++w->frame) > last)
            w->frame = first;
        return 1;
    }
    return 0;
}

void effect_variant_burst_spawn(Vec3 *pos, signed char kind, int player)
{
    Obj *o;
    Model *m;
    int h;
    int k;
    h = model_bank_get_part_count(24, effect_model_bank);
    if (h < 0)
        return;
    if ((o = object_create_with_initializer(1, 0, 1)) == 0)
        return;
    model_bank_bind_part_origin(o->parts[0], 0, 24, effect_model_bank);
    o->id = player;
    o->visible = 1;
    o->fade = 63;
    o->s169 = 33;
    o->timer = 0;
    o->delay = rand() % 8;
    o->handle = h;
    o->w34 = 0;
    o->callback = effect_variant_burst_tick;
    o->variant = kind;
    effect_frame_cycle_init(o, 2, 0);
    k = kind;
    switch (k) {
    case 0:
    case 3:
        collision_body_config_set(o, 3, 60, 0, 256, ~(1 << player), 0, 496);
        actor_select_default_animation(o, effect_variant_burst_anims[0].a);
        o->b27 = 0;
        if (k != 3) {
            actor_select_default_animation(o, effect_variant_burst_anims[0].b);
            o->masks[0] = 0;
            o->b27 = 15;
        }
    }
    o->masks[1] = 0;
    o->position = *pos;
    o->rotation = effect_variant_burst_zero_rotation;
    o->velocity = effect_variant_burst_zero_velocity;
    o->accel = effect_variant_burst_gravity;
    o->scale.x = (o->scale.y = (o->scale.z = 0.1f));
    m = o->parts[0];
    m->active = 1;
    m->flags = 561;
    m->red = 1.0f;
    m->green = 1.0f;
    m->blue = 1.0f;
    switch (kind) {
    case 0:
        m->scale.x = 0.75f;
        m->scale.y = 1.0f;
        break;
    case 1:
    case 2:
        m->scale.x = 0.5f;
        m->scale.y = 0.5f;
        break;
    case 3:
        m->scale.x = 1.0f;
        m->scale.y = 1.5f;
        break;
    }
}

/* from src/game_c1495c0.c */
#define B(p, o) (*(signed char *)((char *)(p) + (o)))
#define U(p, o) (*(unsigned char *)((char *)(p) + (o)))
#define H(p, o) (*(short *)((char *)(p) + (o)))
#define W(p, o) (*(int *)((char *)(p) + (o)))
#define F(p, o) (*(float *)((char *)(p) + (o)))
#define P(p, o) (*(char **)((char *)(p) + (o)))
typedef Ang3 VectorWords;
typedef struct {
    unsigned int color;
} FogColor;
typedef struct {
    int value;
} RenderWord;
extern void item_enter_state(char *, int, int);
extern float math_sin_angle16(int);
extern int model_bank_bind_object_parts(char *, int, int);
extern void effect_tick_boss_linked_fade_model(char *);
extern void object_destroy_and_unlink(char *);
extern int collision_body_rising(char *);
extern void vector3_add_in_place(char *, char *);
extern void player_sfx_play(int, int);
extern void player_resource_release_slot_char(int);
extern void player_character_archive_reload(int);
extern void player_init_slot(int);
extern void deform_collect_player_records(void);
extern void anim_channel_start_animation(char *, int, int, int, int);
extern int debug_effect_preview_spawn(int, int);
extern int anim_channels_update_playback(char *);
extern void anim_apply_root_motion_delta(char *);
extern void actor_counter_38d4_update_thunk(char *);
extern void debug_player_editor_update(int);
extern void debug_sound_test_initialize_state(void);
extern void debug_sound_test_tick(void);
extern int kmSetFogVertexColor(FogColor);
extern int kamui_stage_render_register_pair(RenderWord, RenderWord);
extern float *matrix_store_paired_bank(char *);
extern void matrix_compose_packed_columns(char *);
extern void matrix_load_packed_bank(char *);
extern void effect_set_mode_timer(char *obj, int mode, int duration);
extern void item_bobbing_enter_state_two(char *obj);
extern void item_bobbing_update_model(char *obj);
extern void effect_update_player_model_overlay(char *obj);
void pulse_effect_set_variant_timer(char *obj, int kind, int variant);
void effect_variant_burst_tick(Obj *effect)
{
    Work *work = &effect->work;
    if (effect->b27 && (--effect->b27) == 0) {
        effect->masks[0] = ~(1 << effect->id);
    }
    if (effect_frame_cycle_step(effect, 2, 0, 7))
        model_bank_bind_part_origin(effect->parts[0], work->frame, 24, effect_model_bank);
    if (collision_body_rising((char *)effect)) {
        effect->velocity = effect_variant_burst_zero_velocity;
        effect->masks[0] &= ~(1 << effect->id);
    }
    vector3_add_in_place((char *)&effect->position, (char *)&effect->velocity);
    vector3_add_in_place((char *)&effect->velocity, (char *)&effect->accel);
    switch (effect->pad8[12]) {
    case 0:
        ++effect->timer;
        if (effect->timer == 5 && effect->variant != 0)
            player_sfx_play(effect->id, 74);
        if (effect->pad302[3] == 0) {
            float z;
            if (!((z = effect->scale.z += 0.1f) < 1.0f))
                effect->scale.z = 1.0f;
            effect->scale.x = effect->scale.y = effect->scale.z;
            if (effect->timer < 180)
                break;
        }
        effect->masks[0] = 0;
        ++effect->pad8[12];
        effect->timer = 0;
        goto growth_complete;
    case 1:
        effect->parts[0]->scale.x /= 1.01f;
        effect->parts[0]->scale.y /= 1.2f;
        effect->parts[0]->red /= 1.5f;
        effect->parts[0]->green /= 1.5f;
        effect->parts[0]->blue /= 1.5f;
        if (++effect->timer >= 19)
            ++effect->pad8[12];
        break;
    default:
        object_destroy_and_unlink((char *)effect);
        break;
    growth_complete:
        return;
    }
}
