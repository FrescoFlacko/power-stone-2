/* @unit 0c0359c8-0c037320 @fill 00 -extra=a=400 */
#include "ps2_actor.h"
#include "ps2_stage.h"
#include "ps2_system.h"
typedef unsigned int u32;
typedef unsigned char u8;

typedef struct {
    u32 offset;
    u32 size;
} Chunk;

typedef struct {
    signed char loaded;
    char pad1;
    short bank_id;
    void *texlist;
} TexBank;

typedef struct {
    void *ptr;
    char pad4[56];
} ModelItem;

typedef struct {
    char pad0[24];
    int count;
    ModelItem *items;
} ModelGroup;

typedef struct {
    char pad0[4];
    int entry_count;
    void *entries;
    int group_count;
    ModelGroup groups[1];
} ModelHeader;

typedef struct {
    u32 pad0[2];
    u32 addr;
    u32 padc;
} TexEntry;

typedef struct {
    int char_id[4];
    u32 scratch;
} ResState;


extern char resource_scene_bank_pool[];
extern char resource_anim_bank_pool[];
extern char resource_anim_aux_bank_pool[];
extern int effect_model_bank;
extern int banner_model_bank;
extern int hud_model_bank;
extern int aux_model_bank;
extern int player_model_banks[][2];
extern int player_effect_model_banks[];
extern int common_model_bank;
extern int pause_menu_model_bank;
extern int screen_bar_resource_bank;
extern int menu_model_bank;
extern int menu_backdrop_model_bank;
extern int font_glyph_bank;
extern int resource_bank_loaded[64];
extern u32 common_anim_bank;
extern u32 player_anim_banks[4];
extern u32 player_anim_aux_banks[4];
extern u32 common_anim_aux_bank;
extern CollisionShape *player_collision_shape_banks[4];
extern CollisionShape *stage_collision_shape_bank;
extern CollisionShape *common_collision_shape_bank;

extern ResState resource_load_state;
extern u32 resource_scratch_buffer;
extern Chunk resource_chunk_table[];
extern TexEntry model_texture_entry_scratch[];
extern signed char resource_debug_skip_load_flag[1];
extern signed char game_settings;
extern GamePlayer player_table[4];
extern TexBank ui_texture_bank;

extern const int player_texture_groups[4][2];
extern const int player_effect_texture_groups[4];
extern const int player_archive_asset_ids_lang0[];
extern const int player_archive_asset_ids_default[];
extern const int player_archive_asset_ids_lang3[];
extern const int stage_archive_asset_ids[];

extern void *memcpy(void *, const void *, u32);
extern int gdrom_load_indexed_file_with_retry(void *, int);
extern int vmu_lcd_unpack_packets(void *, u32, int);
extern void cpu_cache_purge_range(u32, int);
extern void texture_set_slot_base(int);
extern void sprite_texture_release_list(void *, int);
extern int material_release_direct(void *);
extern void sprite_texture_load_list(void *, int);
extern int material_load_all_direct(void *, TexEntry *);
extern void sprite_texture_rebind_list(void *);
extern int material_rebind_direct(void *);
extern void anim_relocate_triple_offsets(void *);
extern void anim_relocate_pair_offsets(u32);
extern void collision_debug_apply_null_target(int);
extern void model_bank_relocate(void *);
extern void render_cache_model_handle(void);
extern void player_vertex_records_reset(int);
extern void collision_debug_apply_effect_target(int, int, int);
extern void player_vertex_flag_clear(int);
extern void collision_debug_apply_variant_target(int, int);

extern char resource_high_bank_pool[];
/* An incomplete array here, one object in text_entry_keyboard_and_overlays.c: SHC output needs
 * both (ps2_system.h). */
extern ExtendedRamRegion extended_ram_region_base[];
extern u32 resource_scratch_memory;
extern u32 resource_scratch_data_size;
extern u32 resource_scratch_model_offset;
extern u32 resource_scratch_model_size;
extern u32 resource_scratch_aux_offset;
extern u32 resource_scratch_aux_size;
#define SCRATCH_BUF ((void *)&resource_scratch_memory)

void resource_memory_pools_init(void)
{
    u32 base;
    int i;
    base = (u32)resource_scene_bank_pool;
    base = (base & ~31u) + 32;
    effect_model_bank = base + 0x40000;
    banner_model_bank = base + 0xa0000;
    hud_model_bank = base + 0xc0000;
    aux_model_bank = base + 0xc8000;
    common_model_bank = base;
    pause_menu_model_bank = base + 0x2e0000;
    screen_bar_resource_bank = base + 0x2e5b00;
    menu_model_bank = base + 0x2e7b00;
    menu_backdrop_model_bank = base + 0x2f7b00;
    for (i = 0; i < 4; i++) {
        player_model_banks[i][0] = (u32)((u32 *)base + i * 0x16000) + 0x148000;
        player_model_banks[i][1] = base + 0x174000 + i * 0x58000;
        player_effect_model_banks[i] = base + 0x2a8000 + i * 0xe000;
    }
    font_glyph_bank = player_model_banks[0][0];
    base = (u32)resource_high_bank_pool;
    common_anim_bank = base;
    for (i = 0; i < 4; i++) {
        player_anim_banks[i] = (u32)extended_ram_region_base + i * 0x40000;
    }
    base = (u32)resource_anim_bank_pool;
    base = (base & ~31u) + 32;
    common_anim_aux_bank = base;
    for (i = 0; i < 4; i++) {
        player_anim_aux_banks[i] = base + 0x4000 + i * 0x2000;
    }
    base = (u32)resource_anim_aux_bank_pool;
    base = (base & ~31u) + 32;
    for (i = 0; i < 4; i++) {
        player_collision_shape_banks[i] = (CollisionShape *)((char *)base + i * 0x8000);
    }
    stage_collision_shape_bank = (CollisionShape *)(base + 0x20000);
    common_collision_shape_bank = (CollisionShape *)(base + 0x24000);
}

int resource_chunk_header_size_get(void)
{
    return 512;
}

u32 resource_chunk_size_get(int idx)
{
    Chunk *p = &resource_chunk_table[idx];
    return p->size;
}

int resource_load_asset_to_buffer(int id, void *dst)
{
    int len = gdrom_load_indexed_file_with_retry(dst, id);
    ResState *s = &resource_load_state;
    s->scratch = (u32)dst + len;
    s->scratch = (s->scratch & ~31u) + 32;
    return len;
}

int resource_load_asset_to_scratch_a(int id)
{
    int len = gdrom_load_indexed_file_with_retry(SCRATCH_BUF, id);
    ResState *s = &resource_load_state;
    s->scratch = (u32)&resource_scratch_memory + len;
    s->scratch = (s->scratch & ~31u) + 32;
    return len;
}

int resource_load_asset_to_scratch_b(int id)
{
    int len = gdrom_load_indexed_file_with_retry(SCRATCH_BUF, id);
    ResState *s = &resource_load_state;
    s->scratch = (u32)&resource_scratch_memory + len;
    s->scratch = (s->scratch & ~31u) + 32;
    return len;
}

int resource_load_asset_to_buffer_alt(int id, void *dst)
{
    int len = gdrom_load_indexed_file_with_retry(dst, id);
    ResState *s = &resource_load_state;
    s->scratch = (u32)dst + len;
    s->scratch = (s->scratch & ~31u) + 32;
    return len;
}

u32 resource_unpack_and_flush_scratch(void *src, int len)
{
    int out = vmu_lcd_unpack_packets(src, resource_scratch_buffer, len / 2) * 2;
    cpu_cache_purge_range(resource_scratch_buffer, (out & ~31) + 32);
    return out;
}

int texture_bank_release_if_loaded(TexBank *bank)
{
    if (bank->loaded) {
        texture_set_slot_base(bank->bank_id);
        sprite_texture_release_list(bank->texlist, 0);
        bank->loaded = 0;
    }
    return 0;
}

int model_header_release_group_textures(ModelHeader *hdr, int bank_id)
{
    int sum = 0;
    int i, j;
    texture_set_slot_base(bank_id);
    for (i = 0; i < hdr->group_count; i++) {
        ModelGroup *g = &hdr->groups[i];
        for (j = 0; j < g->count; j++) {
            if (g->items[j].ptr)
                sum += material_release_direct(g->items[j].ptr);
        }
    }
    return sum;
}

int texture_bank_load_if_unloaded(TexBank *bank)
{
    if (!bank->loaded) {
        texture_set_slot_base(bank->bank_id);
        sprite_texture_load_list(bank->texlist, 0);
        bank->loaded = 1;
    }
    return 0;
}

int model_header_bind_group_textures(ModelHeader *hdr, int bank_id, unsigned int vram)
{
    int sum;
    int i, j;
    TexEntry *texture;
    void *entries;
    entries = hdr->entries;
    sum = 0;
    memcpy(model_texture_entry_scratch, entries, hdr->entry_count * 16);
    texture = model_texture_entry_scratch;
    for (i = 0; i < hdr->entry_count; i++) {
        texture[i].addr = (texture[i].addr & 0x3fffffu) + vram;
    }
    texture_set_slot_base(bank_id);
    for (i = 0; i < hdr->group_count; i++) {
        ModelGroup *g = &hdr->groups[i];
        for (j = 0; j < g->count; j++) {
            if (g->items[j].ptr)
                sum += material_load_all_direct(g->items[j].ptr, texture);
        }
    }
    return sum;
}

int texture_bank_rebind_if_loaded(TexBank *bank)
{
    if (bank->loaded) {
        texture_set_slot_base(bank->bank_id);
        sprite_texture_rebind_list(bank->texlist);
    }
    return 0;
}

int model_header_rebind_group_textures(ModelHeader *hdr, int bank_id)
{
    int sum = 0;
    int i, j;
    texture_set_slot_base(bank_id);
    for (i = 0; i < hdr->group_count; i++) {
        ModelGroup *g = &hdr->groups[i];
        for (j = 0; j < g->count; j++) {
            if (g->items[j].ptr)
                sum += material_rebind_direct(g->items[j].ptr);
        }
    }
    return sum;
}

void resource_load_common_anim_banks(void)
{
    void *buf;
    u32 len;
    resource_load_asset_to_buffer(0, (void *)common_anim_bank);
    anim_relocate_triple_offsets((void *)common_anim_bank);
    buf = SCRATCH_BUF;
    len = resource_unpack_and_flush_scratch(buf, resource_load_asset_to_buffer_alt(1, buf));
    memcpy((void *)common_anim_aux_bank, (void *)resource_scratch_buffer, len);
    anim_relocate_pair_offsets(common_anim_aux_bank);
    if (resource_debug_skip_load_flag[0]) {
        collision_debug_apply_null_target(1);
    } else {
        u32 len2 =
            resource_unpack_and_flush_scratch(buf, resource_load_asset_to_buffer_alt(2, buf));
        memcpy((void *)common_collision_shape_bank, (void *)resource_scratch_buffer, len2);
    }
}

void resource_release_primary_model_banks(void)
{
    ModelHeader *m0 = (ModelHeader *)effect_model_bank;
    ModelHeader *m1;
    if (resource_bank_loaded[14]) {
        model_header_release_group_textures(m0, 100);
        resource_bank_loaded[14] = 0;
    }
    m1 = (ModelHeader *)banner_model_bank;
    if (resource_bank_loaded[16]) {
        model_header_release_group_textures(m1, 50);
        resource_bank_loaded[16] = 0;
    }
}

void resource_load_primary_model_banks(void)
{
    ModelHeader *m0;
    ModelHeader *m1;
    resource_load_asset_to_buffer_alt(21, (void *)effect_model_bank);
    m0 = (ModelHeader *)effect_model_bank;
    model_bank_relocate(m0);
    resource_load_asset_to_buffer_alt(22, (void *)banner_model_bank);
    m1 = (ModelHeader *)banner_model_bank;
    model_bank_relocate(m1);
    resource_unpack_and_flush_scratch(SCRATCH_BUF, resource_load_asset_to_scratch_a(23));
    if (!resource_bank_loaded[14]) {
        model_header_bind_group_textures(m0, 100, resource_scratch_buffer);
        resource_bank_loaded[14] = 1;
    }
    if (!resource_bank_loaded[16]) {
        model_header_bind_group_textures(m1, 50, resource_scratch_buffer);
        resource_bank_loaded[16] = 1;
    }
    render_cache_model_handle();
}

void player_resource_release_slot(int player)
{
    int result;
    int i;
    ModelHeader *model;
    resource_load_state.char_id[player] = -1;
    player_vertex_records_reset(player);
    for (i = 0; i < 2; i++) {
        model = (ModelHeader *)player_model_banks[player][i];
        if (resource_bank_loaded[player * 2 + i]) {
            result = model_header_release_group_textures(model, player_texture_groups[player][i]);
            if (result) {
                /* stripped debug/assert block */
            }
            resource_bank_loaded[player * 2 + i] = 0;
        }
    }
    model = (ModelHeader *)player_effect_model_banks[player];
    if (resource_bank_loaded[player + 8]) {
        result = model_header_release_group_textures(model, player_effect_texture_groups[player]);
        if (result) {
            /* stripped debug/assert block */
        }
        resource_bank_loaded[player + 8] = 0;
    }
}

void player_resource_release_all_slots(void)
{
    char i;
    for (i = 0; i < 4; i++)
        player_resource_release_slot(i);
}

void player_archive_unpack_anim_and_motion(int player, int mode, u32 *archive, int chunk)
{
    u32 len;
    len = resource_unpack_and_flush_scratch((u8 *)archive + archive[chunk * 2],
                                            archive[chunk * 2 + 1]);
    memcpy((void *)player_anim_aux_banks[player], (void *)resource_scratch_buffer, len);
    anim_relocate_pair_offsets(player_anim_aux_banks[player]);
    chunk++;
    if (resource_debug_skip_load_flag[0]) {
        collision_debug_apply_effect_target(1, player, mode);
        return;
    }
    len = resource_unpack_and_flush_scratch((u8 *)archive + archive[chunk * 2],
                                            archive[chunk * 2 + 1]);
    memcpy(player_collision_shape_banks[player], (void *)resource_scratch_buffer, len);
}
void player_archive_load_standard_character(int player, int mode, u32 *archive)
{
    int result;
    int i;
    int chunk;
    ModelHeader *model;
    for (i = 0; i < 2; i++) {
        if (!resource_bank_loaded[player * 2 + i]) {
            chunk = i * 2;
            model = (ModelHeader *)player_model_banks[player][i];
            memcpy(model, (u8 *)archive + archive[chunk * 2], archive[chunk * 2 + 1]);
            model_bank_relocate(model);
            chunk++;
            resource_unpack_and_flush_scratch((u8 *)archive + archive[chunk * 2],
                                              archive[chunk * 2 + 1]);
            result = model_header_bind_group_textures(model, player_texture_groups[player][i],
                                                      resource_scratch_buffer);
            if (result) {
                /* stripped debug/assert block */
            }
            resource_bank_loaded[player * 2 + i] = 1;
        }
    }
    chunk = 4;
    if (archive[chunk * 2 + 1] <= 0x40000)
        memcpy((void *)player_anim_banks[player], (u8 *)archive + archive[chunk * 2],
               archive[chunk * 2 + 1]);
    else
        memcpy((void *)player_anim_banks[player], (u8 *)archive + archive[chunk * 2], 0x40000);
    anim_relocate_triple_offsets((void *)player_anim_banks[player]);
    chunk++;
    if (!resource_bank_loaded[player + 8]) {
        model = (ModelHeader *)player_effect_model_banks[player];
        memcpy(model, (u8 *)archive + archive[chunk * 2], archive[chunk * 2 + 1]);
        model_bank_relocate(model);
        chunk++;
        resource_unpack_and_flush_scratch((u8 *)archive + archive[chunk * 2],
                                          archive[chunk * 2 + 1]);
        result = model_header_bind_group_textures(model, player_effect_texture_groups[player],
                                                  resource_scratch_buffer);
        if (result) {
            /* stripped debug/assert block */
        }
        resource_bank_loaded[player + 8] = 1;
    }
    player_archive_unpack_anim_and_motion(player, mode, archive, 7);
}
void player_archive_load_boss_character(int player, int mode, u32 *archive)
{
    int result;
    int chunk;
    int i;
    ModelHeader *model;
    i = 0;
    if (!resource_bank_loaded[player * 2 + i]) {
        chunk = 0;
        model = (ModelHeader *)player_model_banks[player][i];
        memcpy(model, (u8 *)archive + archive[chunk * 2], archive[chunk * 2 + 1]);
        model_bank_relocate(model);
        chunk = 1;
        resource_unpack_and_flush_scratch((u8 *)archive + archive[chunk * 2],
                                          archive[chunk * 2 + 1]);
        result = model_header_bind_group_textures(model, player_texture_groups[player][i],
                                                  resource_scratch_buffer);
        if (result) {
            /* stripped debug/assert block */
        }
        resource_bank_loaded[player * 2 + i] = 1;
    }
    i = 1;
    if (!resource_bank_loaded[player * 2 + i]) {
        chunk = 5;
        model = (ModelHeader *)player_model_banks[player][i];
        memcpy(model, (u8 *)archive + archive[chunk * 2], archive[chunk * 2 + 1]);
        model_bank_relocate(model);
        chunk = 6;
        resource_unpack_and_flush_scratch((u8 *)archive + archive[chunk * 2],
                                          archive[chunk * 2 + 1]);
        result = model_header_bind_group_textures(model, player_texture_groups[player][i],
                                                  resource_scratch_buffer);
        if (result) {
            /* stripped debug/assert block */
        }
        resource_bank_loaded[player * 2 + i] = 1;
    }
    chunk = 4;
    if (archive[chunk * 2 + 1] <= 0x40000)
        memcpy((void *)player_anim_banks[player], (u8 *)archive + archive[chunk * 2],
               archive[chunk * 2 + 1]);
    else
        memcpy((void *)player_anim_banks[player], (u8 *)archive + archive[chunk * 2], 0x40000);
    anim_relocate_triple_offsets((void *)player_anim_banks[player]);
    player_archive_unpack_anim_and_motion(player, mode, archive, 7);
}
void player_archive_load_compact_character(int player, int mode, u32 *archive)
{
    int result;
    int chunk;
    ModelHeader *model;
    if (!resource_bank_loaded[player * 2]) {
        chunk = 0;
        model = (ModelHeader *)player_model_banks[player][0];
        memcpy(model, (u8 *)archive + archive[chunk * 2], archive[chunk * 2 + 1]);
        model_bank_relocate(model);
        chunk = 1;
        resource_unpack_and_flush_scratch((u8 *)archive + archive[chunk * 2],
                                          archive[chunk * 2 + 1]);
        result = model_header_bind_group_textures(model, player_texture_groups[player][0],
                                                  resource_scratch_buffer);
        if (result) {
            /* stripped debug/assert block */
        }
        resource_bank_loaded[player * 2] = 1;
    }
    chunk = 2;
    if (archive[chunk * 2 + 1] <= 0x40000)
        memcpy((void *)player_anim_banks[player], (u8 *)archive + archive[chunk * 2],
               archive[chunk * 2 + 1]);
    else
        memcpy((void *)player_anim_banks[player], (u8 *)archive + archive[chunk * 2], 0x40000);
    anim_relocate_triple_offsets((void *)player_anim_banks[player]);
    player_archive_unpack_anim_and_motion(player, mode, archive, 3);
}
void player_character_archive_load(int player, int load)
{
    int id;
    int asset;
    int mode;
    u32 *archive;
    id = player_table[player].kind;
    player_vertex_flag_clear(player);
    if (resource_load_state.char_id[player] != id)
        player_resource_release_slot(player);
    resource_load_state.char_id[player] = id;
    archive = (u32 *)SCRATCH_BUF;
    if (load) {
        mode = game_settings;
        if (!mode)
            asset = player_archive_asset_ids_lang0[id];
        else if (mode == 3)
            asset = player_archive_asset_ids_lang3[id];
        else
            asset = player_archive_asset_ids_default[id];
        resource_load_asset_to_buffer_alt(asset, archive);
    }
    if (id == 12 || id == 13)
        player_archive_load_boss_character(player, id, archive);
    else if (id == 14)
        player_archive_load_compact_character(player, id, archive);
    else
        player_archive_load_standard_character(player, id, archive);
}
void player_resource_release_slot_char(char player)
{
    player_resource_release_slot(player);
}

void player_resource_release_all_char(void)
{
    char i;
    for (i = 0; i < 4; i++)
        player_resource_release_slot_char(i);
}

void player_character_archive_reload(char player)
{
    player_resource_release_slot(player);
    player_character_archive_load(player, 1);
}

void player_character_archives_sync_all(void)
{
    int order[4];
    int ids[4];
    int i, j;
    int tmp;
    int prev;
    int found;
    for (i = 0; i < 4; i++) {
        order[i] = i;
        if (player_table[i].present) {
            if (player_table[i].kind != resource_load_state.char_id[i])
                ids[i] = player_table[i].kind;
            else
                ids[i] = 255;
        } else
            ids[i] = 255;
    }
    for (i = 0; i < 3; i++) {
        for (j = i; j < 4; j++) {
            if (ids[order[j]] < ids[order[i]]) {
                tmp = order[i];
                order[i] = order[j];
                order[j] = tmp;
            }
        }
    }
    prev = -1;
    for (i = 0; i < 4; i++) {
        if (ids[order[i]] != 255) {
            if (ids[order[i]] == prev)
                player_character_archive_load(order[i], 0);
            else {
                prev = ids[order[i]];
                player_character_archive_load(order[i], 1);
            }
        }
    }
    found = 0;
    for (i = 0; i < 4; i++) {
        if (player_table[i].present) {
            if (player_table[i].kind == 12 || player_table[i].kind == 13)
                found = 1;
        }
    }
    if (found) {
        for (i = 0; i < 4; i++) {
            if (!player_table[i].present)
                player_resource_release_slot_char(i);
        }
    }
}
void resource_release_aux_model_bank(void)
{
    ModelHeader *model = (ModelHeader *)aux_model_bank;
    if (resource_bank_loaded[15]) {
        model_header_release_group_textures(model, 125);
        resource_bank_loaded[15] = 0;
    }
}

void resource_load_aux_model_bank(void)
{
    ModelHeader *model;
    if (!resource_bank_loaded[15]) {
        resource_load_asset_to_buffer_alt(24, (void *)aux_model_bank);
        model = (ModelHeader *)aux_model_bank;
        model_bank_relocate(model);
        resource_unpack_and_flush_scratch(SCRATCH_BUF, resource_load_asset_to_scratch_a(25));
        model_header_bind_group_textures(model, 125, resource_scratch_buffer);
        resource_bank_loaded[15] = 1;
    }
}

void resource_release_stage_model_bank(void)
{
    int result;
    ModelHeader *model = (ModelHeader *)common_model_bank;
    if (resource_bank_loaded[12]) {
        result = model_header_release_group_textures(model, 150);
        if (result) {
            /* stripped debug/assert block */
        }
        resource_bank_loaded[12] = 0;
    }
}

typedef struct {
    int unpack;
    int asset;
    int bank_id;
    int slot;
    u32 *buffer;
} ResBankRec;

extern ResBankRec resource_bank_table[];
extern signed char current_stage;
extern void *memset(void *, int, u32);
extern void cpu_icache_invalidate_all(void);
extern void font_glyph_cache_shutdown(void);
extern void texture_surfaces_rebuild_words(void);
extern void debug_text_update_texture_word(void);
extern void text_bank_release_all(void);

void resource_load_stage_model_bank(int stage)
{
    ModelHeader *model;
    u8 *base;
    int result;
    u32 len;
    if (!resource_bank_loaded[12]) {
        int asset;
        base = (u8 *)&resource_scratch_memory;
        asset = stage_archive_asset_ids[stage];
        resource_load_asset_to_buffer_alt(asset, base);
        model = (ModelHeader *)common_model_bank;
        memcpy(model, base + resource_scratch_memory, resource_scratch_data_size);
        model_bank_relocate(model);
        resource_unpack_and_flush_scratch(base + resource_scratch_model_offset,
                                          resource_scratch_model_size);
        result = model_header_bind_group_textures(model, 150, resource_scratch_buffer);
        if (result) {
            /* stripped debug/assert block */
        }
        resource_bank_loaded[12] = 1;
        if (resource_debug_skip_load_flag[0]) {
            collision_debug_apply_variant_target(1, stage);
        } else {
            len = resource_unpack_and_flush_scratch(base + resource_scratch_aux_offset,
                                                    resource_scratch_aux_size);
            memcpy((void *)stage_collision_shape_bank, (void *)resource_scratch_buffer, len);
        }
    }
}
void resource_release_ui_texture_bank(void)
{
    texture_bank_release_if_loaded(&ui_texture_bank);
}

void resource_load_ui_texture_bank(void)
{
    resource_load_asset_to_scratch_a(36);
    texture_bank_load_if_unloaded(&ui_texture_bank);
}

void resource_release_common_model_bank(void)
{
    ModelHeader *model = (ModelHeader *)hud_model_bank;
    if (resource_bank_loaded[19]) {
        model_header_release_group_textures(model, 30);
        resource_bank_loaded[19] = 0;
    }
}

void resource_load_common_model_bank(void)
{
    ModelHeader *model;
    if (!resource_bank_loaded[19]) {
        model = (ModelHeader *)hud_model_bank;
        resource_load_asset_to_buffer_alt(37, model);
        model_bank_relocate(model);
        resource_unpack_and_flush_scratch(SCRATCH_BUF, resource_load_asset_to_scratch_a(38));
        model_header_bind_group_textures(model, 30, resource_scratch_buffer);
        resource_bank_loaded[19] = 1;
    }
}

void resource_release_font_glyph_bank(void)
{
    font_glyph_cache_shutdown();
    if (resource_bank_loaded[51])
        resource_bank_loaded[51] = 0;
}

void resource_load_font_glyph_bank(void)
{
    if (!resource_bank_loaded[51]) {
        resource_load_asset_to_buffer_alt(39, (void *)font_glyph_bank);
        resource_bank_loaded[51] = 1;
    }
}

void resource_release_ending_asset_bank(void)
{
    if (resource_bank_loaded[54]) {
        resource_bank_loaded[54] = 0;
        cpu_icache_invalidate_all();
    }
}

void resource_load_ending_asset_bank(void)
{
    if (!resource_bank_loaded[54]) {
        memset((void *)player_anim_banks[0], 0, 0x100000);
        resource_load_asset_to_buffer_alt(438, (void *)player_anim_banks[0]);
        resource_bank_loaded[54] = 1;
    }
}

void resource_release_table_bank_slot(int bank_id, int slot, u32 *buffer)
{
    if (resource_bank_loaded[slot]) {
        model_header_release_group_textures((ModelHeader *)*buffer, bank_id);
        resource_bank_loaded[slot] = 0;
    }
}

int resource_load_table_bank_slot(int unpack, int asset, int bank_id, int slot, u32 *buffer)
{
    int result = 0;
    int i;
    u8 *base;
    if (!resource_bank_loaded[slot]) {
        base = (u8 *)&resource_scratch_memory;
        resource_load_asset_to_buffer_alt(asset, base);
        i = 0;
        memcpy((void *)*buffer, base + resource_scratch_memory, resource_scratch_data_size);
        model_bank_relocate((void *)*buffer);
        i++;
        if (unpack) {
            resource_unpack_and_flush_scratch(base + ((u32 *)base)[i * 2],
                                              ((u32 *)base)[i * 2 + 1]);
            result = model_header_bind_group_textures((ModelHeader *)*buffer, bank_id,
                                                      resource_scratch_buffer);
        } else {
            result = model_header_bind_group_textures((ModelHeader *)*buffer, bank_id,
                                                      (u32)(base + ((u32 *)base)[i * 2]));
        }
        resource_bank_loaded[+slot] = 1;
    }
    return result;
}
void resource_release_bank_by_id(int id)
{
    resource_release_table_bank_slot(resource_bank_table[id].bank_id, resource_bank_table[id].slot,
                                     resource_bank_table[id].buffer);
}

void resource_load_bank_by_id(int id)
{
    int result =
        resource_load_table_bank_slot(resource_bank_table[id].unpack, resource_bank_table[id].asset,
                                      resource_bank_table[id].bank_id, resource_bank_table[id].slot,
                                      resource_bank_table[id].buffer);
    if (result > 0) {
        /* stripped debug/assert block */
    }
}

void resource_release_transient_banks(void)
{
    resource_release_bank_by_id(0);
    resource_release_bank_by_id(2);
    resource_release_bank_by_id(12);
    resource_release_bank_by_id(15);
    resource_release_bank_by_id(16);
    resource_release_bank_by_id(17);
    resource_release_bank_by_id(18);
    resource_release_bank_by_id(19);
    resource_release_bank_by_id(20);
    resource_release_bank_by_id(21);
    resource_release_bank_by_id(35);
    resource_release_bank_by_id(36);
    resource_release_bank_by_id(37);
    resource_release_bank_by_id(38);
    resource_release_bank_by_id(39);
    resource_release_bank_by_id(40);
    if (!game_settings) {
        resource_release_bank_by_id(3);
        resource_release_bank_by_id(9);
        resource_release_bank_by_id(13);
        resource_release_bank_by_id(27);
        resource_release_bank_by_id(29);
        resource_release_bank_by_id(33);
    } else {
        resource_release_bank_by_id(4);
        resource_release_bank_by_id(10);
        resource_release_bank_by_id(14);
        resource_release_bank_by_id(34);
        if (game_settings == 1) {
            resource_release_bank_by_id(28);
            resource_release_bank_by_id(30);
        } else {
            resource_release_bank_by_id(42);
            resource_release_bank_by_id(43);
        }
    }
}

void resource_release_menu_scene_banks(void)
{
    int mode;
    resource_release_transient_banks();
    resource_release_bank_by_id(1);
    resource_release_bank_by_id(11);
    mode = game_settings;
    if (!mode)
        resource_release_bank_by_id(5);
    else if (mode == 1)
        resource_release_bank_by_id(6);
    else
        resource_release_bank_by_id(41);
}

void resource_release_transient_banks_alias(void)
{
    resource_release_transient_banks();
}

void resource_release_overlay_banks(void)
{
    resource_release_bank_by_id(22);
    resource_release_bank_by_id(23);
    resource_release_bank_by_id(24);
    resource_release_bank_by_id(25);
    resource_release_bank_by_id(26);
}

void resource_rebind_core_bank_textures(void)
{
    texture_surfaces_rebuild_words();
    debug_text_update_texture_word();
    model_header_rebind_group_textures((ModelHeader *)hud_model_bank, 30);
    model_header_rebind_group_textures((ModelHeader *)pause_menu_model_bank, 700);
    model_header_rebind_group_textures((ModelHeader *)effect_model_bank, 100);
    model_header_rebind_group_textures((ModelHeader *)banner_model_bank, 50);
    model_header_rebind_group_textures((ModelHeader *)aux_model_bank, 125);
    texture_bank_rebind_if_loaded(&ui_texture_bank);
}

void resource_rebind_player_stage_textures(void)
{
    int i, j;
    for (i = 0; i < 4; i++) {
        if (resource_bank_loaded[i + 8])
            model_header_rebind_group_textures((ModelHeader *)player_effect_model_banks[i],
                                               player_effect_texture_groups[i]);
    }
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 2; j++) {
            if (resource_bank_loaded[i * 2 + j])
                model_header_rebind_group_textures((ModelHeader *)player_model_banks[i][j],
                                                   player_texture_groups[i][j]);
        }
    }
    if (resource_bank_loaded[12])
        model_header_rebind_group_textures((ModelHeader *)common_model_bank, 150);
}

void resource_rebind_bank_by_id(int id)
{
    ResBankRec *rec = &resource_bank_table[id];
    if (resource_bank_loaded[rec->slot])
        model_header_rebind_group_textures((ModelHeader *)*rec->buffer, rec->bank_id);
}

void resource_rebind_shop_banks(void)
{
    resource_rebind_bank_by_id(2);
    resource_rebind_bank_by_id(!game_settings ? 9 : 10);
    resource_rebind_bank_by_id(12);
}
void resource_scene_bank_dispatch(unsigned int command)
{
    int mode;
    switch (mode = game_settings, command) {
    case 0:
        player_resource_release_all_char();
        resource_release_stage_model_bank();
        resource_release_aux_model_bank();
        resource_release_primary_model_banks();
        resource_release_menu_scene_banks();
        resource_release_overlay_banks();
        resource_release_ui_texture_bank();
        resource_release_common_model_bank();
        if (!game_settings)
            resource_release_bank_by_id(7);
        else
            resource_release_bank_by_id(8);
        resource_load_common_anim_banks();
        resource_load_common_model_bank();
        resource_load_bank_by_id(!game_settings ? 7 : 8);
        resource_load_ui_texture_bank();
        resource_load_primary_model_banks();
        resource_load_aux_model_bank();
        resource_rebind_core_bank_textures();
        break;
    case 35:
        player_resource_release_all_char();
        resource_release_stage_model_bank();
        resource_release_aux_model_bank();
        resource_release_primary_model_banks();
        resource_release_menu_scene_banks();
        resource_release_overlay_banks();
        resource_release_ui_texture_bank();
        resource_release_common_model_bank();
        resource_release_bank_by_id(39);
        if (!game_settings)
            resource_release_bank_by_id(7);
        else
            resource_release_bank_by_id(8);
        break;
    case 1:
        resource_release_menu_scene_banks();
        player_resource_release_all_char();
        resource_release_stage_model_bank();
        break;
    case 2:
        resource_release_font_glyph_bank();
        text_bank_release_all();
        resource_release_menu_scene_banks();
        resource_release_overlay_banks();
        player_resource_release_all_char();
        resource_release_stage_model_bank();
        resource_rebind_core_bank_textures();
        resource_rebind_player_stage_textures();
        resource_load_bank_by_id(1);
        break;
    case 3:
        text_bank_release_all();
        resource_release_menu_scene_banks();
        resource_release_stage_model_bank();
        player_resource_release_all_char();
        resource_load_bank_by_id(0);
        break;
    case 4:
        resource_release_menu_scene_banks();
        resource_release_overlay_banks();
        resource_release_stage_model_bank();
        resource_rebind_core_bank_textures();
        resource_rebind_player_stage_textures();
        resource_load_bank_by_id(2);
        resource_rebind_core_bank_textures();
        resource_rebind_player_stage_textures();
        resource_rebind_shop_banks();
        break;
    case 5:
        resource_release_ending_asset_bank();
        resource_release_bank_by_id(0);
        resource_release_bank_by_id(1);
        resource_release_bank_by_id(!game_settings ? 3 : 4);
        resource_release_bank_by_id(12);
        player_character_archives_sync_all();
        break;
    case 6:
        resource_release_ending_asset_bank();
        resource_release_menu_scene_banks();
        resource_release_overlay_banks();
        resource_release_stage_model_bank();
        resource_rebind_core_bank_textures();
        resource_rebind_player_stage_textures();
        player_character_archives_sync_all();
        resource_rebind_core_bank_textures();
        resource_rebind_player_stage_textures();
        resource_load_bank_by_id(12);
        break;
    case 7:
        resource_release_menu_scene_banks();
        resource_release_overlay_banks();
        resource_release_stage_model_bank();
        resource_load_stage_model_bank(current_stage);
        break;
    case 8:
        resource_release_font_glyph_bank();
        resource_release_ending_asset_bank();
        resource_release_menu_scene_banks();
        resource_release_overlay_banks();
        resource_release_stage_model_bank();
        resource_rebind_core_bank_textures();
        resource_rebind_player_stage_textures();
        player_character_archives_sync_all();
        resource_rebind_core_bank_textures();
        resource_rebind_player_stage_textures();
        resource_load_stage_model_bank(current_stage);
        break;
    case 10:
        resource_release_menu_scene_banks();
        resource_release_stage_model_bank();
        player_resource_release_all_char();
        resource_load_bank_by_id(17);
        break;
    case 15:
        resource_release_menu_scene_banks();
        resource_release_stage_model_bank();
        player_resource_release_all_char();
        resource_load_bank_by_id(16);
        break;
    case 9:
        resource_release_menu_scene_banks();
        resource_release_stage_model_bank();
        player_resource_release_all_char();
        resource_load_bank_by_id(18);
        break;
    case 12:
        resource_release_menu_scene_banks();
        resource_release_stage_model_bank();
        resource_load_bank_by_id(12);
        break;
    case 13:
        resource_release_menu_scene_banks();
        resource_load_bank_by_id(15);
        break;
    case 14:
        resource_release_menu_scene_banks();
        resource_load_bank_by_id(19);
        break;
    case 17:
        resource_release_overlay_banks();
        if (!game_settings)
            resource_load_bank_by_id(25);
        else
            resource_load_bank_by_id(26);
        break;
    case 16:
        resource_release_overlay_banks();
        if (!game_settings)
            resource_load_bank_by_id(23);
        else
            resource_load_bank_by_id(24);
        return;
    case 19:
        resource_release_font_glyph_bank();
        resource_release_menu_scene_banks();
        resource_release_overlay_banks();
        resource_release_stage_model_bank();
        resource_load_bank_by_id(11);
        if (game_settings == 0)
            resource_load_bank_by_id(27);
        else if (game_settings == 1)
            resource_load_bank_by_id(28);
        else
            resource_load_bank_by_id(42);
        break;
    case 20:
        resource_release_font_glyph_bank();
        text_bank_release_all();
        resource_release_transient_banks_alias();
        resource_release_overlay_banks();
        player_resource_release_all_char();
        resource_release_stage_model_bank();
        resource_load_bank_by_id(1);
        resource_load_bank_by_id(11);
        if (game_settings == 0)
            resource_load_bank_by_id(5);
        else if (game_settings == 1)
            resource_load_bank_by_id(6);
        else
            resource_load_bank_by_id(41);
        break;
    case 25:
        resource_load_bank_by_id(1);
        if (game_settings == 0) {
            resource_release_bank_by_id(5);
            resource_release_bank_by_id(29);
            resource_release_bank_by_id(33);
            resource_load_bank_by_id(13);
        } else if (game_settings == 1) {
            resource_release_bank_by_id(6);
            resource_release_bank_by_id(30);
            resource_release_bank_by_id(34);
            resource_load_bank_by_id(14);
        } else {
            resource_release_bank_by_id(41);
            resource_release_bank_by_id(43);
            resource_release_bank_by_id(34);
            resource_load_bank_by_id(14);
        }
        break;
    case 26:
        if (mode == 0) {
            resource_release_bank_by_id(13);
            resource_release_bank_by_id(29);
            resource_release_bank_by_id(33);
            resource_load_bank_by_id(5);
        } else if (mode == 1) {
            resource_release_bank_by_id(14);
            resource_release_bank_by_id(30);
            resource_release_bank_by_id(34);
            resource_load_bank_by_id(6);
        } else {
            resource_release_bank_by_id(14);
            resource_release_bank_by_id(43);
            resource_release_bank_by_id(34);
            resource_load_bank_by_id(41);
        }
        break;
    case 28:
        resource_release_bank_by_id(1);
        if (!game_settings)
            resource_load_bank_by_id(33);
        else
            resource_load_bank_by_id(34);
        break;
    case 27:
        resource_release_stage_model_bank();
        if (game_settings == 0) {
            resource_release_bank_by_id(3);
            resource_release_bank_by_id(13);
            resource_release_bank_by_id(33);
            resource_release_bank_by_id(5);
            resource_load_bank_by_id(29);
        } else if (game_settings == 1) {
            resource_release_bank_by_id(4);
            resource_release_bank_by_id(14);
            resource_release_bank_by_id(34);
            resource_release_bank_by_id(6);
            resource_load_bank_by_id(30);
        } else {
            resource_release_bank_by_id(4);
            resource_release_bank_by_id(14);
            resource_release_bank_by_id(34);
            resource_release_bank_by_id(41);
            resource_load_bank_by_id(43);
        }
        resource_load_bank_by_id(11);
        break;
    case 21:
        resource_release_ending_asset_bank();
        resource_release_menu_scene_banks();
        player_resource_release_all_char();
        player_character_archive_reload(0);
        if (!game_settings)
            resource_load_bank_by_id(3);
        else
            resource_load_bank_by_id(4);
        break;
    case 22:
        resource_load_bank_by_id(31);
        break;
    case 23:
        resource_load_bank_by_id(32);
        break;
    case 24:
        resource_release_font_glyph_bank();
        resource_release_menu_scene_banks();
        resource_release_overlay_banks();
        resource_release_stage_model_bank();
        if (!game_settings)
            resource_load_bank_by_id(9);
        else
            resource_load_bank_by_id(10);
        break;
    case 18:
        resource_release_menu_scene_banks();
        resource_release_stage_model_bank();
        player_resource_release_all_char();
        resource_load_bank_by_id(20);
        break;
    case 29:
        resource_release_menu_scene_banks();
        resource_release_stage_model_bank();
        player_resource_release_all_char();
        resource_load_bank_by_id(21);
        break;
    case 36:
        resource_release_menu_scene_banks();
        resource_release_stage_model_bank();
        player_resource_release_all_char();
        resource_load_bank_by_id(35);
        break;
    case 30:
        resource_release_ending_asset_bank();
        resource_release_font_glyph_bank();
        player_resource_release_all_char();
        resource_release_stage_model_bank();
        resource_release_bank_by_id(1);
        resource_release_bank_by_id(37);
        resource_release_bank_by_id(38);
        resource_release_bank_by_id(40);
        if (game_settings == 0) {
            resource_release_bank_by_id(5);
            resource_release_bank_by_id(13);
            resource_release_bank_by_id(33);
        } else if (game_settings == 1) {
            resource_release_bank_by_id(6);
            resource_release_bank_by_id(14);
            resource_release_bank_by_id(34);
        } else {
            resource_release_bank_by_id(41);
            resource_release_bank_by_id(14);
            resource_release_bank_by_id(34);
        }
        resource_load_bank_by_id(11);
        resource_load_bank_by_id(36);
        break;
    case 31:
        resource_release_menu_scene_banks();
        resource_release_overlay_banks();
        resource_release_stage_model_bank();
        player_resource_release_all_char();
        resource_load_font_glyph_bank();
        resource_load_ending_asset_bank();
        resource_load_bank_by_id(37);
        break;
    case 32:
        resource_release_menu_scene_banks();
        resource_release_overlay_banks();
        resource_release_stage_model_bank();
        player_resource_release_all_char();
        resource_load_font_glyph_bank();
        resource_load_ending_asset_bank();
        resource_load_bank_by_id(38);
        break;
    case 33:
        resource_release_menu_scene_banks();
        resource_release_overlay_banks();
        resource_release_stage_model_bank();
        player_resource_release_all_char();
        resource_load_font_glyph_bank();
        resource_load_ending_asset_bank();
        resource_load_bank_by_id(40);
        break;
    case 34:
        resource_release_menu_scene_banks();
        resource_release_overlay_banks();
        resource_release_stage_model_bank();
        resource_load_bank_by_id(39);
        break;
    }
}
