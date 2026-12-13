/* @unit 0c16166c-0c161830 @fill 00 */
/* Straight-line functions with calls and guards (batch gen_au): generated from the code and checked by tests. Calls are
   to the game or library function at the address, with the arguments in r4-r7 and fr4-fr11 as set. */
int anim_channels_update_playback(int);
int object_destroy_and_unlink(int);
void round_victory_place_fighters(int, int);
void matrix_extract_translation_vec3(int, int);
void player_link_present_list(void);
void actor_set_action(int, int, int);
void actor_return_to_neutral(int);
void actor_set_mirrored_anim_pair(int, int, int, int);
void stage_spawn_twin_shards(int, int);
void effects_spawn_configured_burst(int, int, int, int);
void effect_growing_puff_emitter_spawn(int);
void effect_puff_burst_scatter_spawn(int);
extern void round_gameover_place_losers(void);
void actor_pose_anim6_play_once(int a4);
void effect_puff_sequence_tick(int a4);
int effect_stage_player_status_update(int a4);

extern void round_gameover_place_losers(void);

void actor_pose_anim6_play_once(int a4);

/* manual: share the timer update after the initialization call. */
void effect_puff_sequence_tick(int a4);

extern signed char current_stage;
extern int common_model_bank;

int effect_stage_player_status_update(int a4)
{
    struct EffectPosition {
        char pad_0[40];
        float position[3];
        char pad_34[48];
        float target[3];
    };
    struct Player {
        char pad_0[0x3715];
        signed char state;
        char pad_3716[0x102];
        unsigned short action;
        char pad_381a[0x11e];
    };
    extern struct Player player_table[];
    struct Player *player = &player_table[*((signed char *)(a4 + 1))];
    if (player->state != 17 || player->action != 0x447) {
        switch (current_stage) {
        case 1:
            matrix_extract_translation_vec3((int)((struct EffectPosition *)a4)->target,
                                            (int)((struct EffectPosition *)a4)->position);
            stage_spawn_twin_shards(a4, 0x30);
            break;
        case 6:
            matrix_extract_translation_vec3((int)((struct EffectPosition *)a4)->target,
                                            (int)((struct EffectPosition *)a4)->position);
            effects_spawn_configured_burst((int)((struct EffectPosition *)a4)->position, 0xE,
                                           0xFFFFFFFF, 0x2);
            break;
        }
        return object_destroy_and_unlink(a4);
    }
    return 0x3818;
}

/* from src/game_c15e64a.c */
#define B(a) (*(signed char *)(a))
#define UB(a) (*(unsigned char *)(a))
#define H(a) (*(short *)(a))
#define W(a) (*(unsigned int *)(a))
#define F(a) (*(float *)(a))
#define V(a) (*(Vec3 *)(a))
#define V4(a) (*(Vec4 *)(a))
#define ANG(d) (((int)((float)(d)*65536.0f / 360.0f + 0.5f)) & 0xffff)
extern void pulse_effect_set_variant_timer(int, int, int);
typedef struct {
    float x, y, z;
} Vec3;
typedef struct {
    float v[4];
} Vec4;
int object_create_with_initializer(int, int, int);
int model_bank_get_part_count(int, int);
int model_bank_bind_object_parts(int, int, int);
int model_bank_bind_single_part(int, int, int, int);
int model_bank_bind_part_origin(int, int, int, int);
int pulse_effect_advance_variant_timer(int, int, int, int);
void interp_vec3_linear(int, int, int, int, int, int);
void interp_float4_linear(int, int, int, int, int, int);
void vec3_transform_point_by_matrix(int, int, int);
void player_sfx_play(int, int);
void effect_spawn_scattered_frame_puff(int);
void effect_spawn_gauge_spark(int, int, int);
int effect_player_ground_marker_tick(int);
int math_atan2_angle16(float, float);
float math_cos_angle16(int);
float math_sin_angle16(int);
int rand(void);
void effect_player_particle_emitter_tick(int obj);
void pulse_effect_interpolate_pose(int obj, int idx);
void effect_gauge_tier_burst_tick(int obj);
void effect_gauge_spark_emitter_tick(int obj);
void effect_player_particle_emitter_tick(int obj);
void effect_spawn_player_particle_pair(int owner, int kind);
void effect_marker_update(int obj);
void effect_tick_owner_charge_gauge(int obj);
void effect_stage_player_status_spawn(int src, int sub)
{
    struct PlayerLink {
        unsigned int object;
        char pad[0x3934];
    };
    struct ObjectFields {
        char pad_0[1];
        signed char field_1;
        signed char field_2;
        char pad_3[1];
        unsigned int field_4;
        char pad_8[32];
        float field_28;
        float field_2c;
        float field_30;
        int field_34;
        int field_38;
        int field_3c;
        float field_40;
        float field_44;
        float field_48;
        char pad_4c[88];
        unsigned int field_a4;
        signed char field_a8;
        signed char field_a9;
        char pad_aa[2];
        short field_ac;
        char pad_ae[22];
        unsigned int field_c4;
    };
    extern struct PlayerLink player_table_node4[];
    int id;
    int obj;
    int e;
    switch (current_stage) {
    case 1:
        id = 150;
        break;
    case 6:
        id = 25;
        break;
    default:
        return;
    }
    obj = model_bank_get_part_count(id, common_model_bank);
    if (obj < 0)
        return;
    if ((obj = object_create_with_initializer(5, 0, 1)) == 0)
        return;
    ((struct ObjectFields *)obj)->field_1 = *((signed char *)(src + 1));
    ((struct ObjectFields *)obj)->field_2 = sub;
    ((struct ObjectFields *)obj)->field_4 = (int)effect_stage_player_status_update;
    ((struct ObjectFields *)obj)->field_a8 = 1;
    ((struct ObjectFields *)obj)->field_ac = 31;
    ((struct ObjectFields *)obj)->field_a9 = 33;
    ((struct ObjectFields *)obj)->field_48 = 1.0f;
    ((struct ObjectFields *)obj)->field_44 = 1.0f;
    ((struct ObjectFields *)obj)->field_40 = 1.0f;
    ((struct ObjectFields *)obj)->field_28 = 0.0f;
    switch (current_stage) {
    case 1:
        ((struct ObjectFields *)obj)->field_2c = 55.0f;
        ((struct ObjectFields *)obj)->field_44 = 0.7f;
        break;
    case 6:
        ((struct ObjectFields *)obj)->field_2c = 45.0f;
        break;
    }
    ((struct ObjectFields *)obj)->field_30 = 0.0f;
    ((struct ObjectFields *)obj)->field_34 = ((struct ObjectFields *)obj)->field_38 = 0;
    ((struct ObjectFields *)obj)->field_3c = 0x8000;
    ((struct ObjectFields *)obj)->field_a4 =
        player_table_node4[((struct ObjectFields *)src)->field_1].object + 40;
    e = ((struct ObjectFields *)obj)->field_c4;
    model_bank_bind_single_part(e, 0, id, common_model_bank);
    *((signed char *)e) = 1;
    *((short *)(e + 6)) = 15;
    *((float *)(e + 140)) = 1.0f;
    *((float *)(e + 136)) = 1.0f;
    *((float *)(e + 132)) = 1.0f;
}
