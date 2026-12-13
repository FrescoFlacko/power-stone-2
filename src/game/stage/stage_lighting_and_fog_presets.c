/* @unit 0c03e5f4-0c03ec14 @fill 00 -extra=a=400 */
#include "ps2_effect.h"
#include "ps2_math.h"
#include "ps2_main_state.h"
#include "ps2_actor.h"

extern void *memset(void *, int, unsigned int);
extern float vector3_normalize_and_get_length(void *);
extern void render_light_set_direction_vector(void *);
extern void render_clear_fog_table(void);
extern void render_set_fog_color(int color);
extern void render_set_fog_density_word(int density);
extern void render_upload_fog_table(float *table);

typedef struct {
    unsigned char enabled, mode;
    char pad2[2];
    Vec3 direction, source;
    EffectColor color;
    float weight, scale;
    int pad52;
    float distance;
    char pad60[16];
} FogStage;

typedef struct {
    float distance;
    char reserved[72];
} FogDistances;
typedef struct {
    int mode;
    Vec3 direction;
    EffectColor *color;
} FogPreset;


extern float fog_ramp_table[129];
extern FogStage stage_light_profiles[];
extern FogDistances stage_light_slot_distances[];
extern float stage_light_default_distances[];
extern int render_light_fade_duration;
extern int render_light_fade_timer;
extern FogPreset stage_fog_presets[];
extern GameState game_state;
extern FogPreset stage_player_light_default_preset[];
extern FogPreset stage_player_light_presets[];
extern GamePlayer player_table[];
extern signed char stage_player_light_preset_ids[];
extern signed char stage_player_fog_preset_indices[][3];
extern signed char stage_fog_preset_indices[][3];
extern float stage_player_light_distances[];
extern float stage_light_layout_distances[][3];
extern signed char stage_indexed_fog_preset_ids[];
extern float stage_indexed_light_distances[];

void stage_light_set_slot_distance(int index, float distance)
{
    stage_light_slot_distances[index].distance = distance;
}

void stage_light_slots_reset_defaults(void)
{
    int i;
    memset(stage_light_profiles, 0, 8 * sizeof(*stage_light_profiles));
    render_light_fade_timer = render_light_fade_duration = 0;
    for (i = 0; i < 8; i++)
        stage_light_set_slot_distance(i, stage_light_default_distances[i]);
}

void stage_light_slots_reset_thunk(void)
{
    stage_light_slots_reset_defaults();
}

void *stage_light_configure_slot(int index, int mode, Vec3 *direction, EffectColor *color,
                                 float scale)
{
    FogStage *stage = &stage_light_profiles[index];
    float weight;

    stage->enabled = 1;
    stage->mode = mode;
    stage->scale = scale;
    stage->color = *color;
    weight = 1.0f;
    stage->direction.x = -(direction->x * weight);
    stage->direction.y = -(direction->y * weight);
    stage->direction.z = -(direction->z * weight);
    vector3_normalize_and_get_length(&stage->direction);
    stage->source = stage->direction;
    stage->weight = weight;
    return stage;
}

void stage_light_apply_player_preset(int player, int override)
{
    int p = player;
    FogPreset *preset;
    int id = stage_player_light_preset_ids[player_table[p].kind * 2 + (player_table[p].form & 1)];
    if (id < 0) {
        if (override)
            preset = stage_player_light_default_preset;
        else
            preset = &stage_fog_presets[stage_player_fog_preset_indices[game_state.stage]
                                                                       [game_state.position_set]];
    } else {
        preset = &stage_player_light_presets[id];
    }
    stage_light_configure_slot(p + 1, preset->mode, &preset->direction, preset->color, 1.0f);
    stage_light_set_slot_distance(p + 1U, stage_player_light_distances[player_table[p].form & 1]);
}

void stage_light_apply_all_players(int override)
{
    int i;
    for (i = 0; i < 4; ++i)
        stage_light_apply_player_preset(i, override);
}

void stage_light_apply_stage_preset(void)
{
    FogPreset *preset =
        &stage_fog_presets[stage_fog_preset_indices[game_state.stage][game_state.position_set]];
    Vec3 direction;

    stage_light_configure_slot(0, preset->mode, &preset->direction, preset->color, 1.0f);
    stage_light_set_slot_distance(
        0, stage_light_layout_distances[game_state.stage][game_state.position_set]);
    direction = preset->direction;
    vector3_normalize_and_get_length(&direction);
    render_light_set_direction_vector(&direction);
    stage_light_configure_slot(6, preset->mode, &preset->direction, preset->color, 1.0f);
}

void stage_light_apply_indexed_preset(int index)
{
    FogPreset *preset = &stage_fog_presets[stage_indexed_fog_preset_ids[index]];
    Vec3 direction;

    stage_light_configure_slot(0, preset->mode, &preset->direction, preset->color, 1.0f);
    stage_light_set_slot_distance(0, stage_indexed_light_distances[index]);
    stage_light_configure_slot(7, preset->mode, &preset->direction, preset->color, 1.0f);
    direction = preset->direction;
    vector3_normalize_and_get_length(&direction);
    render_light_set_direction_vector(&direction);
    stage_light_configure_slot(6, preset->mode, &preset->direction, preset->color, 1.0f);
}

void stage_fog_table_clear_and_disable(void)
{
    int i;
    for (i = 0; i < 129; ++i)
        fog_ramp_table[i] = 0.0f;
    render_upload_fog_table(fog_ramp_table);
    render_set_fog_color(0x101010);
    render_set_fog_density_word(0xff09);
    render_clear_fog_table();
}
extern void render_set_fog_color(int color);
extern int render_set_fog_density_float(float distance);
extern float math_signed_sqrt(float value);
extern void render_upload_fog_table(float *table);

typedef Vec3 EffectOffset;

typedef struct {
    short endpoint;
    int server;
    short port;
    unsigned char count;
    short length;
    void *data;
} SendPacket;


typedef struct {
    volatile int status;
    int peer;
    int reserved;
    int address;
    short port;
    short length;
} AcceptResult;


typedef struct {
    volatile int status;
    int result;
} SendResult;

extern float fog_ramp_table[129];
extern int sound_primary_voice_banks[];
extern int sound_alternate_voice_banks[];
extern EffectOffset boss_hand_orb_offsets[];
extern unsigned char dns_resolver_endpoints[];
extern AcceptResult net_channel_accept_results[];
extern SendResult net_channel_send_status[];

extern void render_upload_fog_table(float *table);
extern void render_set_fog_color(int color);
extern void render_set_fog_density_word(int density);
extern void render_clear_fog_table(void);
extern int render_set_fog_density_float(float distance);
extern float math_signed_sqrt(float value);
extern void sound_load_voice_and_stage_banks(int *resources, int bank, int a, int b, int c, int d);
extern void effect_spawn_targeting_orb(char *parent, char *frame, EffectOffset *from, char *to,
                                       int kind);
extern int net_service_send_batch(SendPacket *packet);
extern int access_tcp_accept(int endpoint, int mode, int value);
extern int access_tcp_accept_now(int peer);
extern void sync_restore_counter_value(void);
extern void sync_sleep_one_frame(void);
extern void sync_save_counter_value(void);
extern void access_os_set_vptr_external(void *descriptor, void *data);
extern int channel_append_block(int endpoint, void *descriptor, short length, int mode,
                                signed char push);

void fog_fill_linear_ramp(int color, float distance, float depth)
{
    float scale;
    int col;
    int count;
    register int i;

    col = color;
    scale = distance / 16384.0f;
    count = 128 - (int)math_signed_sqrt(depth / scale);
    count &= 127;
    for (i = 0; i < count; ++i)
        fog_ramp_table[i] = 1.0f - (float)i / (float)count;
    for (i = count; i < 129; ++i)
        fog_ramp_table[i] = 0.0f;
    render_upload_fog_table(fog_ramp_table);
    render_set_fog_color(col);
    render_set_fog_density_float(distance);
}

typedef struct {
    float near, far;
    int color;
} FogRange;
extern EffectColor stage_light_scene_mode_color;
extern Vec3 stage_light_directions[];
extern FogRange stage_fog_layout_ranges[][3];
extern FogRange stage_scene_mode_fog_ranges[];

void stage_light_fog_apply_scene_mode(mode, variant) char mode;
char variant;
{
    FogRange *entry;
    EffectColor *position;
    FogRange *fog;
    float *distance;

    stage_light_slots_reset_defaults();
    stage_light_configure_slot(7, 1, stage_light_directions, &stage_light_scene_mode_color, 1.0f);
    distance = stage_light_default_distances;
    fog = stage_scene_mode_fog_ranges;
    position = &stage_light_scene_mode_color;
    switch (mode) {
    case 1:
        stage_light_configure_slot(0, 1, stage_light_directions, position, 1.0f);
        stage_light_set_slot_distance(0, *distance);
        stage_light_apply_all_players(1);
        entry = &fog[3];
        goto fill;
    case 2:
        stage_light_apply_stage_preset();
        stage_light_apply_all_players(0);
        entry = &stage_fog_layout_ranges[game_state.stage][game_state.position_set];
        if (!(entry->near < 0.0f))
            goto fill;
    clear:
        stage_fog_table_clear_and_disable();
        return;
    case 3:
        stage_light_configure_slot(0, 1, &stage_light_directions[1], position, 1.0f);
        stage_light_set_slot_distance(0, *distance);
        break;
    case 4:
        stage_light_configure_slot(0, 1, &stage_light_directions[1], position, 1.0f);
        stage_light_set_slot_distance(0, *distance);
        stage_light_apply_all_players(1);
        entry = &fog[4];
        goto fill;
    case 5:
        stage_light_apply_indexed_preset(variant);
        entry = &fog[variant];
        goto fill;
    case 6:
        stage_light_configure_slot(0, 1, &stage_light_directions[1], position, 1.0f);
        stage_light_set_slot_distance(0, *distance);
        stage_light_configure_slot(7, 1, &stage_light_directions[1], position, 1.0f);
        entry = &fog[5];
        goto fill;
    case 13:
        stage_light_configure_slot(0, 1, &stage_light_directions[1], position, 1.0f);
        stage_light_set_slot_distance(0, *distance);
        stage_light_configure_slot(7, 1, &stage_light_directions[1], position, 1.0f);
        entry = &fog[10];
        goto fill;
    case 7:
        stage_light_apply_indexed_preset(variant + 3);
        entry = &fog[6];
        goto fill;
    case 8:
        stage_light_configure_slot(0, 1, &stage_light_directions[1], position, 1.0f);
        stage_light_set_slot_distance(0, *distance);
        stage_light_configure_slot(7, 1, &stage_light_directions[1], position, 1.0f);
        entry = &fog[9];
        goto fill;
    case 9:
        stage_light_apply_indexed_preset(2);
        entry = &fog[7];
        goto fill;
    case 10:
        stage_light_apply_indexed_preset(5);
        entry = &fog[8];
    fill : {
        int c = entry->color;
        fog_fill_linear_ramp(c, entry->near, entry->far);
    }
        return;
    case 11:
        stage_light_apply_indexed_preset(6);
        break;
    default:
        stage_light_configure_slot(0, 1, stage_light_directions, position, 1.0f);
        stage_light_set_slot_distance(0, *distance);
        break;
    }
    stage_light_apply_all_players(1);
    stage_fog_table_clear_and_disable();
}
