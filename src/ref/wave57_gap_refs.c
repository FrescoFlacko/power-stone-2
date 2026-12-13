/* Behavior references for recovered game and SDK routines. */

typedef struct {
    unsigned char prefix[0x128];
    unsigned short attack;
    unsigned short defense;
    unsigned short target_mask;
} CollisionMasks;

typedef struct {
    unsigned char prefix[16];
    unsigned short first_flags;
    unsigned short reserved;
    unsigned short second_flags;
    unsigned char suffix[18];
} InputSlot;

typedef struct {
    signed char register_offset;
    signed char shift;
    unsigned short mask;
} PriorityField;

#define INPUT_SLOTS ((const InputSlot *)0x0c5426c4)
#define RESULTS_COUNTERS ((unsigned char *)0x0c541f3c)
#define DISPLAY_STATE ((unsigned int *)0x0c83cd8c)
#define DISPLAY_MODE (*(const unsigned int *)0x0c83cf94)
#define DISPLAY_PHASE (*(unsigned int *)0x0c83cf8c)
#define PRIORITY_FIELDS ((const PriorityField *)0x0c2a61a0)
#define RENDER_MODE_CALLBACK (*(unsigned int *)0x0c2a6230)
#define OCRAM_COUNT (*(volatile unsigned int *)0x0c8c0870)
#define OCRAM_SLOTS ((volatile unsigned short *)0x0c8c0874)
#define MODEM_STATUS (*(volatile unsigned char *)0x0c8d6793)
#define MODEM_PENDING (*(unsigned char *)0x0c8d67f2)

extern void camera_broadcast_local_preset(const void *settings, const void *records);
extern void effect_triple_puff_spawn(void *effect, int model_index);
extern void render_palette_upload(int index, const void *model);
extern int kamui_change_latency_model(void);
extern void kamui_display_param_store(unsigned int unused, unsigned int value);
extern void buExecServer(void);
extern int buUnmount(int drive);
extern void adx_subsystem_init(void);
extern unsigned int syTmrDiffCount(unsigned int start, unsigned int end);
extern signed char modem_dp_set_tone_detector(unsigned short frequency);
extern void modem_cmd_resp_to_host(unsigned char state);

extern void camera_apply_actor_preset_a(const unsigned char *source);

extern void camera_apply_actor_preset_b(const unsigned char *source);

extern int free_play_bump_play_counters(void);

extern int controller_debug_test_input_chord(unsigned int slot);

extern int collision_body_masks_match(const CollisionMasks *attacker, const CollisionMasks *target);

extern void effect_triple_puff_spawn_thunk(void *effect, int model_index);

extern int collision_debug_confirm_button(void);

extern void render_palette_upload_entry(int index, const void *model);

extern void render_disable_display_output(void);

extern void kamui_display_param_store_wrap(unsigned int unused, unsigned int value);

extern int sys_interrupt_get_priority(int index, unsigned int *priority);

extern void render_select_mode_callback(unsigned int mode);

extern void vmu_backup_server_entry(void);

extern int vmu_backup_unmount_disk(int drive);

extern void adx_subsystem_init_alias(void);

extern int adxt_get_pause_buffer_limit(void);

void shinobi_cache_alloc_cache_ram(unsigned int *base, unsigned int count)
{
    unsigned int slot = OCRAM_COUNT;

    while (slot < OCRAM_COUNT + count && slot < 8) {
        OCRAM_SLOTS[slot] = (unsigned short)(slot << 10);
        ++slot;
    }
    if (slot != 8) {
        *base = 0x7c000000u | (OCRAM_COUNT << 10);
        OCRAM_COUNT += count;
    }
}

void shinobi_cache_free_cache_ram(unsigned int address)
{
    volatile unsigned short *slot = OCRAM_SLOTS + OCRAM_COUNT;
    unsigned int offset = (address & 0x1fffu) >> 10;

    for (; slot > OCRAM_SLOTS; --slot) {
        if (*slot == offset)
            --OCRAM_COUNT;
    }
}

extern unsigned int shinobi_sy_tmr_gen_diff_count(unsigned int start, unsigned int end);

extern void modem_dp_set_call_progress_detector(void);

extern void modem_cmd_loop_test(void);
