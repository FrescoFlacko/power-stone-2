/* @unit 0c066cd8-0c0678a4 @fill 00 -extra=a=400 */
#include "ps2_math.h"
#include "ps2_main_state.h"
typedef struct {
    char visible;
    char pad1;
    signed char palette;
    char pad3[3];
    short fade;
    char pad8[104 - 8];
    char *anchor;
} PlayerPart;

typedef struct {
    char pad0[36];
    char anchor[0x64 - 36];
    short fade;
    char pad66[0x88 - 0x66];
    float alpha;
} PlayerEffect;

typedef struct {
    char visible;
    char pad1[5];
    short fade;
    char pad8[0x90 - 8];
} PlayerBlock;

typedef struct {
    char pad0;
    signed char flag1, flag2, flag3;
    int count0[2];
    int count1[2];
    int count2[2];
    int count3[2];
    PlayerBlock group0[2][30];
    PlayerBlock group1[2][5];
    PlayerBlock group2[2][5];
    PlayerBlock group3[2][5];
} PlayerBlockBanks;

typedef struct Player {
    char pad0;
    signed char index;
    signed char character;
    char pad3[5];
    struct Player *prev;
    struct Player *next;
    char pad10[4];
    signed char mode;
    char pad15[0x24 - 0x15];
    short tag;
    char pad26[0x34 - 0x26];
    int w34;
    int pad38;
    int w3c;
    float scale_x;
    float scale_y;
    float scale_z;
    char pad4c[0xa8 - 0x4c];
    signed char active, group;
    char padaa[2];
    unsigned short flags;
    char padae[0xc0 - 0xae];
    int part_count;
    PlayerPart *parts[20];
    int effect_count;
    PlayerEffect *effects[3];
    signed char hittable, guarding, stunned;
    char pad127;
    short own_mask;
    short hit_masks[3];
    char pad130[0x404 - 0x130];
    unsigned int hold;
    char pad408[0x444 - 0x408];
    PlayerBlockBanks banks;
    char pad3708[0x3714 - 0x3708];
    signed char present;
    char pad3715[0x371a - 0x3715];
    signed char form;
    char pad371b[0x371e - 0x371b];
    signed char palette_frame;
    signed char base_palette_frame;
    char pad3720[0x3749 - 0x3720];
    signed char guard[3];
    char pad374c[0x3756 - 0x374c];
    signed char f3756;
    char pad3757[0x378c - 0x3757];
    float model_scale;
    char pad3790[0x37b0 - 0x3790];
    float f37b0;
    char pad37b4[0x382a - 0x37b4];
    short f382a;
    char pad382c[0x386c - 0x382c];
    struct {
        signed char active;
        char pad1[3];
        int value;
    } slots[6];
    struct {
        signed char active;
        char pad1;
        short a, b, c;
    } timers[6];
    char pad38cc[0x3938 - 0x38cc];
} Player;

extern signed char player_model_part_palettes[];
extern float player_form_effect_alphas[][2];
extern float player_form_model_scales[][2];

#define PLAYER_I(p, o) (*(int *)((char *)(p) + (o)))

void player_model_display_init(Player *p)
{
    int i, bank;
    PlayerBlockBanks *b = &p->banks;

    for (i = 0; i < p->part_count; i++) {
        p->parts[i]->visible = 1;
        p->parts[i]->fade = 15;
    }
    for (bank = 0; bank < 2; bank++) {
        for (i = 0; i < b->count0[bank]; i++) {
            b->group0[bank][i].visible = 1;
            b->group0[bank][i].fade = 15;
        }
        for (i = 0; i < b->count1[bank]; i++) {
            b->group1[bank][i].visible = 1;
            b->group1[bank][i].fade = 15;
        }
        for (i = 0; i < b->count2[bank]; i++) {
            b->group2[bank][i].visible = 1;
            b->group2[bank][i].fade = 15;
        }
        for (i = 0; i < b->count3[bank]; i++) {
            b->group3[bank][i].visible = 1;
            b->group3[bank][i].fade = 15;
        }
    }
    for (i = 0; i < p->effect_count; i++) {
        p->effects[i]->fade = 15;
        p->effects[i]->alpha = 1.0f;
    }
    for (i = 0; i < p->part_count; i++) {
        p->parts[i]->palette = player_model_part_palettes[i];
    }
    for (i = 0; i < p->effect_count; i++) {
        p->effects[i]->alpha = player_form_effect_alphas[p->character][p->form];
    }
    p->model_scale = p->scale_x = p->scale_y = p->scale_z =
        player_form_model_scales[p->character][p->form];
    if (p->character == 9) {
        PLAYER_I(p, 0x1650) = 0;
    }
}

typedef struct {
    int w[36];
} Blk;
typedef struct {
    int pad0[5];
    int f14;
    int pad1;
    int f1c;
    char pad[0x2784 - 0x20];
    Blk a[2][5];
    Blk b[4];
} Ent;

void player_reorder_block_copies(char *a4)
{
    Ent *p = (Ent *)(a4 + 0x444);
    p->a[0][3] = p->a[0][1];
    p->a[0][0] = p->a[0][2];
    p->a[0][1] = p->a[0][2];
    p->b[3] = p->b[2];
    p->b[2] = p->b[0];
    p->b[0] = p->b[1];
    p->f14 = 4;
    p->f1c = 4;
}

void player_copy_block_tail_slots(char *a4)
{
    Ent *p = (Ent *)(a4 + 0x444);
    p->a[0][3] = p->a[0][2];
    p->b[3] = p->b[2];
    p->f14 = 4;
    p->f1c = 4;
}

#define B(p, o) (*(signed char *)((char *)(p) + (o)))
#define UB(p, o) (*(unsigned char *)((char *)(p) + (o)))
#define S(p, o) (*(short *)((char *)(p) + (o)))
#define US(p, o) (*(unsigned short *)((char *)(p) + (o)))
#define I(p, o) (*(int *)((char *)(p) + (o)))
#define F(p, o) (*(float *)((char *)(p) + (o)))
#define P(p, o) (*(char **)((char *)(p) + (o)))

extern Player player_table[];
extern int player_model_banks[][2];
extern char player_model_banks_b[];
extern SceneState scene_state;
extern signed char player_init_bank0_clear_slots[];
extern signed char player_init_bank1_clear_slots[];
extern signed char player_init_bank0_clear_count;
extern signed char player_init_bank1_clear_count;
extern const float character_max_stun[];
extern void rec_table_entry_set_floats(int, int, float, float, float, float);
extern int model_bank_bind_object_parts(Player *, int, int);
extern int model_channels_bind_from_bank(Player *, int, int);
extern void render_reset_joint_progress(Player *);
extern void stage_light_apply_player_preset(int, int);
extern void anim_channel_start_animation(Player *, int, int, int, int);
extern void effect_spawn_player_overhead_model_pair(Player *);
extern void effect_target_marker_spawn(int);
extern void actor_set_action(Player *, int, int);
extern void player_action_state_init(Player *);
extern void boss_actor_initialize_meters(Player *);
extern void effect_spawn_three_part_attachment(Player *);
void player_palette_apply(signed char a4);
void player_reset_round_state(Player *p);
void player_clear_slot_entries(Player *p);
void player_clear_timer_entries(Player *p);

void player_init_slot(int number)
{
    signed char slot = number;
    int n;
    Player *p = &player_table[slot];
    int i;
    p->index = number;
    B(p, 0x372b) = 0;
    p->form = 0;
    rec_table_entry_set_floats(0, 0, 1.0f, 0.1f, 2.0f, 0.1f);
    model_bank_bind_object_parts(p, 0, player_model_banks[slot][p->form]);
    model_channels_bind_from_bank(p, 0, player_model_banks[slot][0]);
    if (p->character != 14 && p->character != 12 && p->character != 13)
        model_channels_bind_from_bank(p, 1, *(int *)&player_model_banks_b[slot * 8]);
    if (scene_state.state != 4 || scene_state.stage != 6) {
        if (p->character == 14)
            player_reorder_block_copies((char *)p);
        else if (p->character == 15)
            player_copy_block_tail_slots((char *)p);
    }
    if (scene_state.country_code == 3 && p->character == 1) {
        for (i = 0; i < player_init_bank0_clear_count; i++) {
            I(&p->banks.group0[0][player_init_bank0_clear_slots[i]], 8) = 0;
            I(&p->banks.group0[0][player_init_bank0_clear_slots[i]], 12) = 0;
            I(&p->banks.group0[0][player_init_bank0_clear_slots[i]], 16) = 0;
        }
        for (i = 0; i < player_init_bank1_clear_count; i++) {
            I(&p->banks.group0[1][player_init_bank1_clear_slots[i]], 8) = 0;
            I(&p->banks.group0[1][player_init_bank1_clear_slots[i]], 12) = 0;
            I(&p->banks.group0[1][player_init_bank1_clear_slots[i]], 16) = 0;
        }
    }
    B(p, 0xa8) = 1;
    S(p, 0xac) = 31;
    F(p, 0xb0) = 1.0f;
    player_model_display_init(p);
    n = slot;
    switch (n) {
    case 0:
        p->group = 34;
        p->tag = 1;
        break;
    case 1:
        p->group = 36;
        p->tag = 2;
        break;
    case 2:
        p->group = 40;
        p->tag = 3;
        break;
    case 3:
        p->group = 48;
        p->tag = 4;
        break;
    }
    player_palette_apply(slot);
    if (p->character != 12 && p->character != 13) {
        p->parts[1]->anchor = p->effects[1]->anchor;
        render_reset_joint_progress(p);
    }
    stage_light_apply_player_preset(n, 0);
    anim_channel_start_animation(p, 0, n, 0, 0);
    anim_channel_start_animation(p, 1, n, 0, 0);
    F(p, 0x168) = 0.0f;
    p->hold = 0;
    B(p, 0x133) = 0;
    B(p, 0x135) = 0;
}

void player_reload_form_model(Player *p)
{
    Vec3 position, rotation;
    int i;
    if (p->character == 14)
        return;
    position = *(Vec3 *)((char *)p + 40);
    rotation = *(Vec3 *)((char *)p + 52);
    model_bank_bind_object_parts(p, 0, player_model_banks[B(p, 1)][p->form]);
    *(Vec3 *)((char *)p + 40) = position;
    *(Vec3 *)((char *)p + 52) = rotation;
    for (i = 0; i < p->effect_count; i++)
        p->effects[i]->alpha = player_form_effect_alphas[p->character][p->form];
    p->model_scale = p->scale_x = p->scale_y = p->scale_z =
        player_form_model_scales[p->character][p->form];
    if (p->character == 1 && p->form)
        p->flags |= 0x800;
    else
        p->flags &= 0xf7ff;
    player_palette_apply(B(p, 1));
    render_reset_joint_progress(p);
    if (p->character == 7 && p->form)
        effect_spawn_player_overhead_model_pair(p);
    stage_light_apply_player_preset(B(p, 1), 0);
}


void player_clear_slot_entries(Player *p)
{
    unsigned int i;
    for (i = 0; i < 6; i++) {
        p->slots[i].active = 0;
        p->slots[i].value = 0;
    }
}

void player_clear_timer_entries(Player *p)
{
    unsigned int i;
    for (i = 0; i < 6; i++) {
        p->timers[i].active = 0;
        p->timers[i].a = p->timers[i].b = p->timers[i].c = 0;
    }
}

void player_reset_round_state(Player *p)
{
    B(p, 0x372b) = 0;
    F(p, 0x37b0) = 1.0f;
    B(p, 0x3756) = 0;
    p->guard[0] = p->guard[1] = p->guard[2] = 0;
    B(p, 0x3743) = 0;
    S(p, 0x382a) = 0;
    B(p, 0x371e) = B(p, 0x371f);
    player_palette_apply(B(p, 1));
    S(p, 0x3820) = 0;
    S(p, 0x381e) = 0;
    F(p, 0x37bc) = character_max_stun[p->character];
    S(p, 0x3838) = 0;
    B(p, 0x3742) = 0;
    player_clear_timer_entries(p);
    B(p, 0x3721) = 0;
    I(p, 0x376c) = 0;
    B(p, 0x3757) = 0;
    S(p, 0x383e) = 0;
    B(p, 0x3752) = 0;
    F(p, 0x37f4) = 0.0f;
    F(p, 0x37fc) = 0.0f;
    B(p, 0x371d) = 0;
    B(p, 0x375c) = 0;
    B(p, 0x375d) = 0;
    B(p, 0x38df) = 0;
    B(p, 0x38de) = 0;
    B(p, 0x38dd) = 0;
}

void player_round_start_reset(int number)
{
    Player *p = &player_table[(signed char)number];
    p->mode = 0;
    F(p, 0x37a8) = 1.0f;
    F(p, 0x37a0) = -2.0f;
    if (p->form) {
        p->form = 0;
        model_bank_bind_object_parts(p, 0, player_model_banks[B(p, 1)][p->form]);
    }
    B(p, 0x371c) = 0;
    S(p, 0x3840) = 9999;
    B(p, 0x371e) = number;
    B(p, 0x371f) = number;
    F(p, 40) = F(p, 44) = F(p, 48) = 0.0f;
    F(p, 0x17c) = 1.0f;
    p->hittable = 1;
    p->guarding = 0;
    p->stunned = 0;
    p->own_mask = 1 << (signed char)number;
    p->hit_masks[0] = p->hit_masks[1] = p->hit_masks[2] = ~p->own_mask;
    F(p, 0x160) = 1000.0f;
    effect_target_marker_spawn(number);
    B(p, 0x374d) = 0;
    B(p, 0x374e) = 0;
    B(p, 0x374f) = 0;
    B(p, 0x3750) = 0;
    player_reset_round_state(p);
    player_clear_slot_entries(p);
    switch (p->character) {
    case 12:
        player_action_state_init(p);
        break;
    case 13:
        boss_actor_initialize_meters(p);
        break;
    case 14:
        B(p, 0x38e5) = 0;
        if (scene_state.state != 4 || scene_state.stage != 6)
            effect_spawn_three_part_attachment(p);
        actor_set_action(p, 0, 0);
        break;
    case 15:
        actor_set_action(p, 0, 0);
        break;
    default:
        actor_set_action(p, 0, 0);
        break;
    }
}

extern unsigned short *player_palette_tables[][2][11];
extern void render_palette_store_entries(int, int, int);

int player_palette_resolve_set(int a4)
{
    int palette = *(signed char *)(a4 + 2);
    switch (scene_state.country_code) {
    case 0:
        break;
    case 1:
    case 4:
    case 2:
    case 5:
    case 6:
        switch (*(signed char *)(a4 + 2)) {
        case 6:
            palette = 17;
            break;
        case 7:
            palette = 18;
            break;
        }
        break;
    case 3:
        switch (*(signed char *)(a4 + 2)) {
        case 1:
            palette = 16;
            break;
        case 6:
            palette = 17;
            break;
        case 7:
            palette = 18;
            break;
        }
        break;
    }
    return palette;
}

typedef struct {
    signed char unknown;
    signed char index;
    signed char character;
    signed char reserved[0x371A - 3];
    signed char variant;
    signed char reserved2[3];
    signed char frame;
    signed char tail[0x3938 - 0x371F];
} PlayerPalette;
typedef struct {
    int frames[11];
} PaletteVariant;
typedef struct {
    PaletteVariant variants[2];
} PaletteSet;

void player_palette_apply(signed char a4)
{
    PlayerPalette *player =
        (PlayerPalette *)((char *)player_table +
                          (short)(signed char)a4 * (short)sizeof(PlayerPalette));
    int palette = player_palette_resolve_set((int)player);
    render_palette_store_entries(player->index << 8,
                                 ((PaletteSet *)player_palette_tables)[palette]
                                     .variants[player->variant]
                                     .frames[player->frame],
                                 256);
}

typedef struct {
    int pad0[3];
    int a, b, c;
} EffectMotion;

void player_restore_display_state(Player *p)
{
    if (!p->f382a)
        p->palette_frame = p->base_palette_frame;
    player_palette_apply(p->index);
    p->active = 1;
    p->f3756 = 0;
    p->f37b0 = 1.0f;
    p->w3c = 0;
    p->w34 = 0;
    {
        EffectMotion *m = (EffectMotion *)p->effects[1];
        m->c = 0;
        m->b = 0;
        m->a = 0;
    }
    p->banks.flag2 = 0;
    p->banks.flag3 = 0;
    p->banks.flag1 = 0;
    player_model_display_init(p);
}

extern Player *object_list_heads[];
#define OBJECT_LIST_PLAYERS object_list_heads[0]

void player_link_present_list(void)
{
    int i, j;
    for (i = 0; i < 4; i++) {
        player_table[i].prev = player_table[i].next = 0;
    }
    OBJECT_LIST_PLAYERS = 0;
    for (i = 0; i < 4; i++) {
        if (player_table[i].present) {
            if (OBJECT_LIST_PLAYERS == 0)
                OBJECT_LIST_PLAYERS = &player_table[i];
            for (j = i + 1; j < 4; j++) {
                if (player_table[j].present) {
                    player_table[i].next = &player_table[j];
                    player_table[j].prev = &player_table[i];
                    break;
                }
            }
        }
    }
}

void player_set_present_mask(int mask)
{
    int i;
    for (i = 0; i < 4; i++) {
        Player *p = &player_table[i];
        p->present = (mask & (1 << i)) ? 1 : 0;
    }
    player_link_present_list();
}

extern void deform_collect_player_records(void);

void player_init_present_slots(void)
{
    int i;
    for (i = 0; i < 4; i++) {
        if (player_table[i].present) {
            player_init_slot(i);
            player_round_start_reset(i);
        }
    }
    deform_collect_player_records();
}
