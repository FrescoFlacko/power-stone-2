/* @unit 0c1480bc-0c148494 @fill 00 */
#include "ps2_math.h"
#include "ps2_object.h"
typedef struct {
    signed char tag, player;
    char pad2[0x128 - 2];
    short include, exclude[2], complement;
} VariantMask;
extern char effect_player_variant_collision_configs[];
void collision_body_config_copy(VariantMask *, const void *);
void effect_set_player_variant_masks(VariantMask *effect, int index)
{
    short *exclude;
    int player;
    collision_body_config_copy(
        effect, (const void *)(effect_player_variant_collision_configs + index * 12));
    effect->include = 1 << (player = effect->player);
    exclude = effect->exclude;
    exclude[0] = ~(1 << effect->player) & exclude[0];
    exclude = &effect->exclude[1];
    *exclude = ~(1 << effect->player) & *exclude;
    effect->complement = ~(1 << effect->player);
}

typedef struct {
    char pad[6];
    short flags;
    char pad08[16];
    float alpha, height, width;
    char pad24[0x90 - 0x24];
} Visual;

void visual_set_overlay_enabled(Visual *visual, int enabled)
{
    if (enabled) {
        visual->flags |= 0x200;
        visual->alpha = 1.0f;
        visual->height = visual->width = 0.3f;
    } else {
        visual->flags &= 0xfdff;
    }
}

typedef struct {
    char pad000[0x468];
    Visual base_visual;
    char pad4f8[0x2628 - 0x4f8];
    Visual overlay[2];
    char pad2748[0x3938 - 0x2748];
} PlayerVisuals;

extern PlayerVisuals player_table[];

void effect_toggle_player_overlays(int address, int visible)
{
    visual_set_overlay_enabled(player_table[*(signed char *)(address + 1)].overlay, visible);
    visual_set_overlay_enabled(player_table[*(signed char *)(address + 1)].overlay + 1, visible);
    visual_set_overlay_enabled(&player_table[*(signed char *)(address + 1)].base_visual, visible);
}

void player_init_health_for_stage_tier(int, int);
int player_check_active_slot_status(void);
float player_apply_scaled_action_damage(int, int, float);
typedef struct {
    char tag;
    signed char player;
    char pad02[0x130 - 2];
    signed char countdown;
    char pad131;
    signed char reset;
    char pad133[0x160 - 0x133];
    float height;
    char pad164[0x41c - 0x164];
    float previous_height;
} Effect;

void effect_update_overlay_countdown(Effect *effect)
{
    float *previous_height = &effect->previous_height;
    if (effect->reset) {
        effect->reset = 0;
        if (player_check_active_slot_status())
            effect->countdown = 0;
        else
            effect->countdown = 10;
        player_apply_scaled_action_damage((int)effect, 4, *previous_height - effect->height);
        player_init_health_for_stage_tier((int)effect, 4);
        *previous_height = effect->height;
    }
    if (effect->countdown > 0) {
        effect_toggle_player_overlays((int)effect, 1);
        effect->countdown--;
    } else {
        effect_toggle_player_overlays((int)effect, 0);
    }
}

typedef ObjectHead OverlayTransform;

typedef struct {
    char pad0000[0x14];
    signed char phase, pad15, action;
    char pad0017[0xd4 - 0x17];
    OverlayTransform *anchor;
    char pad00d8[0x2694 - 0xd8];
    Vec3 position;
    int pitch, yaw;
    char pad26a8[0x3714 - 0x26a8];
    signed char active, character;
    char pad3716[0x371d - 0x3716];
    signed char blocked;
    char pad371e[0x3728 - 0x371e];
    signed char finished, pad3729, target;
    char pad372b[0x3732 - 0x372b];
    signed char engaged;
    char pad3733[0x3938 - 0x3733];
} OverlayPlayer;

typedef struct OverlayEvent {
    signed char tag, player;
    char pad02[2];
    void (*tick)(struct OverlayEvent *);
    char pad08[8];
    OverlayPlayer *source;
    signed char phase, stage;
    char pad16[38 - 22];
    signed char visible;
    char pad27;
    Vec3 position;
    int pitch, yaw;
    char pad3c[4];
    float scale_x, scale_y, scale_z;
    char pad4c[0xa4 - 0x4c];
    Vec3 *anchor_pos;
    signed char pad_a8, priority;
    char pad_aa[2];
    short setting;
    char pad_ae[0x131 - 0xae];
    signed char trigger;
    char pad132[0x160 - 0x132];
    float height;
    char pad164[0x41c - 0x164];
    float previous_height;
} OverlayEvent;

extern signed char overlay_target_character_flags[];
typedef struct {
    OverlayTransform *anchor;
    char reserved[0x3938 - sizeof(OverlayTransform *)];
} OverlayAnchorSlot;
extern OverlayAnchorSlot player_table_node0[];
extern int actor_find_tagged_opponent(int);
extern int actor_find_tagged_opponent_b(int);
extern OverlayEvent *object_create_with_initializer(int, int, int);
extern void actor_select_player_animation(OverlayEvent *, int);
extern void player_enter_action_substate(OverlayPlayer *, int, int);
extern void matrix_extract_origin_thunk(Vec3 *, Vec3 *);
extern void effect_particle_burst_at_transform(Vec3 *, int *, int, int);
extern void player_sfx_play_mapped(int, int);
void effect_tick_player_overlay_controller(OverlayEvent *);

int effect_find_eligible_overlay_target(int effect)
{
    int id;
    if ((id = actor_find_tagged_opponent(effect)) != 0) {
        OverlayPlayer *player = &((OverlayPlayer *)player_table)[id - 1];
        if (overlay_target_character_flags[player->character * 8] && player->blocked != 1)
            return id;
    }
    return 0;
}

void effect_spawn_player_overlay_controller(OverlayPlayer *source)
{
    OverlayEvent *effect;
    if ((effect = object_create_with_initializer(2, 0, 0)) != 0) {
        effect->tick = effect_tick_player_overlay_controller;
        effect->player = ((OverlayEvent *)source)->player;
        effect->setting = 15;
        effect->priority = 0;
        effect->source = source;
        effect->scale_x = effect->scale_y = effect->scale_z = 1.0f;
        actor_select_player_animation(effect, 5);
        effect_set_player_variant_masks((VariantMask *)effect, 0);
        player_init_health_for_stage_tier((int)effect, 4);
        {
            float *saved = &effect->previous_height;
            *saved = effect->height;
        }
    }
}

int effect_overlay_owner_has_trigger_action(OverlayPlayer *player)
{
    if (player->phase == 0 && player->character == 7 && player->engaged == 1 && player->action == 4)
        return 1;
    return 0;
}

void effect_tick_player_overlay_controller(OverlayEvent *effect)
{
    OverlayPlayer *owner = &((OverlayPlayer *)player_table)[effect->player];
    int selected;
    signed char clear;
    /* The selected target byte and index share the frame with the extracted origin. */
    struct {
        signed char target;
        int index;
        Vec3 position;
    } hit;

    switch ((clear = 0, effect->phase)) {
    case 0:
        if (!effect->source->active)
            return;
        effect->position = (effect->phase++, effect->stage = clear, effect->visible = 1,
                            effect->anchor_pos = &owner->anchor->position, owner->position);
        /* fall through */
    case 1:
        effect_update_overlay_countdown((Effect *)effect);
        effect->pitch = owner->pitch;
        effect->yaw = owner->yaw;
        switch (effect->stage) {
        case 0:
            if (effect_overlay_owner_has_trigger_action(owner)) {
                effect_set_player_variant_masks((VariantMask *)effect, 2);
                effect->stage = 1;
            }
            break;
        case 1:
            if (!effect_overlay_owner_has_trigger_action(owner))
                goto reset_overlay;
            {
                if (!effect->trigger || !actor_find_tagged_opponent_b((int)effect))
                    return;
                effect->trigger = clear;
                if (!(selected = effect_find_eligible_overlay_target((int)effect)))
                    return;
                owner->target = (hit.target = selected - 1);
                owner->finished = clear;
                player_enter_action_substate(owner, 33, 0);
                matrix_extract_origin_thunk(
                    &player_table_node0[hit.index = selected - 1].anchor->position,
                    (Vec3 *)((char *)&hit + 8));
                effect_particle_burst_at_transform((Vec3 *)((char *)&hit + 8),
                                                   (int *)((char *)owner + 52), hit.target, 2);
                player_sfx_play_mapped(hit.index, 0);
            }
        reset_overlay:
            effect_set_player_variant_masks((VariantMask *)effect, 0);
            effect->stage = clear;
            break;
        }
        break;
    }
}
