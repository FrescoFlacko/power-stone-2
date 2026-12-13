/* @unit 0c02cd20-0c02d0b4 @fill 00 -extra=a=400 */
#include "ps2_item.h"
#include "ps2_main_state.h"
typedef signed char S8;
typedef struct {
    S8 primary, secondary;
    char pad2[2];
    unsigned int unlocked[4];
    S8 controls[7][2], styles[4], values[5];
    S8 alt_controls[7][2], alt_styles[4], alt_values[5];
    char pad66[2];
} ConfigSide;
typedef struct {
    S8 a0;
    char pad1;
    S8 a2, a3;
    char pad4[4];
    S8 controls[4][7][2];
    S8 a40, a41, a42, a43, a44, a45;
    char pad46[380];
    S8 primary, secondary;
} GameOptions;
extern ConfigSide vmu_profile_records[2];
extern GameOptions game_save_data;
extern GameState game_state;
extern S8 hidden_character_unlock_level;

typedef struct {
    unsigned short flags;
    signed char bytes[10];
    int initialized;
} ConfigurationDefaults;
extern ConfigurationDefaults configuration_defaults;
extern struct {
    char pad0[5];
    signed char a5, a6;
    char pad7[4];
    signed char ab;
} game_settings;
#define mode primary
void configuration_apply_defaults(void)
{
    if (configuration_defaults.flags == 0xfff) {
        if (game_save_data.mode >= 1)
            configuration_defaults.flags |= 0x8000u;
        if (game_save_data.mode >= 2)
            configuration_defaults.flags |= 0x4000;
    }
    if (configuration_defaults.flags & 0x8000u)
        game_save_data.mode = 1;
    if (configuration_defaults.flags & 0x4000)
        game_save_data.mode = 2;
    game_settings.ab = configuration_defaults.bytes[1];
    game_save_data.a40 = configuration_defaults.bytes[0];
    game_save_data.a3 = configuration_defaults.bytes[2];
    game_settings.a5 = game_save_data.a0 = configuration_defaults.bytes[3];
    game_settings.a6 = game_save_data.a2 = configuration_defaults.bytes[4];
    game_save_data.a41 = configuration_defaults.bytes[5];
    game_save_data.a42 = configuration_defaults.bytes[6];
    game_save_data.a43 = configuration_defaults.bytes[7];
    game_save_data.a44 = configuration_defaults.bytes[8];
    game_save_data.a45 = configuration_defaults.bytes[9];
    return;
}
#undef mode

void configuration_merge_side_settings(int side)
{
    int i, j;
    S8 v;
    v = vmu_profile_records[0].primary;
    if (v < vmu_profile_records[1].primary)
        v = vmu_profile_records[1].primary;
    hidden_character_unlock_level = game_save_data.primary = v;
    v = vmu_profile_records[0].secondary;
    if (v < vmu_profile_records[1].secondary)
        v = vmu_profile_records[1].secondary;
    game_save_data.secondary = v;
    for (i = 0; i < 7; i++) {
        for (j = 0; j < 2; j++) {
            game_save_data.controls[0][i][j] = vmu_profile_records[side].controls[i][j];
            game_save_data.controls[1][i][j] = vmu_profile_records[side].alt_controls[i][j];
            game_save_data.controls[2][i][j] = vmu_profile_records[side == 0].controls[i][j];
            game_save_data.controls[3][i][j] = vmu_profile_records[side == 0].alt_controls[i][j];
        }
    }
    for (i = 0; i < 4; i++) {
        game_state.selection[0][i] = vmu_profile_records[side].styles[i];
        game_state.selection[1][i] = vmu_profile_records[side].alt_styles[i];
        game_state.selection[2][i] = vmu_profile_records[side == 0].styles[i];
        game_state.selection[3][i] = vmu_profile_records[side == 0].alt_styles[i];
    }
    for (i = 0; i < 5; i++) {
        game_state.picks[0][i] = vmu_profile_records[side].values[i];
        game_state.picks[1][i] = vmu_profile_records[side].alt_values[i];
        game_state.picks[2][i] = vmu_profile_records[side == 0].values[i];
        game_state.picks[3][i] = vmu_profile_records[side == 0].alt_values[i];
    }
}

extern const ItemInfo item_definitions[];
extern signed char item_spawn_unlock_table[];
extern void options_menu_reset_gameplay_and_save(void);

void configuration_rebuild_spawn_unlock_table(void)
{
    unsigned int merged[4];
    int i;
    int word_idx;
    int bit;

    for (i = 0; i < 4; i++) {
        merged[i] = vmu_profile_records[0].unlocked[i] | vmu_profile_records[1].unlocked[i];
    }

    for (i = 0, bit = 0, word_idx = 0; i <= 143; i++) {
        if ((item_definitions[i].rank <= game_settings.ab + 2 ||
             (game_save_data.a40 && (merged[word_idx] & (1 << bit)))) &&
            item_definitions[i].model >= 0 && item_definitions[i].category != 7 &&
            item_definitions[i].category != 8) {
            item_spawn_unlock_table[i] = 1;
        } else {
            item_spawn_unlock_table[i] = 0;
        }
        if (++bit > 31) {
            word_idx++;
            bit = 0;
        }
    }
}

void configuration_sync_all_settings(int index)
{
    options_menu_reset_gameplay_and_save();
    configuration_merge_side_settings(index);
    configuration_apply_defaults();
    configuration_rebuild_spawn_unlock_table();
}

void configuration_defaults_reset(void)
{
    ConfigurationDefaults *d = &configuration_defaults;
    d->flags = 0x0fff;
    d->bytes[0] = 0;
    d->bytes[1] = 0;
    d->bytes[2] = 1;
    d->bytes[3] = 3;
    d->bytes[4] = 1;
    d->bytes[5] = 2;
    d->bytes[6] = 1;
    d->bytes[7] = 1;
    d->bytes[8] = 1;
    d->bytes[9] = 0;
    d->initialized = 1;
}
