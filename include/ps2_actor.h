/*
 * ps2_actor.h - fighter (player actor) layout.
 *
 * C89 / SHC 5.x safe, types only. A fighter is a task object
 * (EffectObject, include/ps2_effect.h) extended to 0x3938 bytes; the four
 * fighters live in the array at 0x0c532498 (stride 0x3938).
 *
 * ActionActor is kept field-for-field identical to include/action_fields_w4.h (now a wrapper of this header)
 * (a prefix view, 0x3834 bytes) so a unit can switch headers without code
 * changes.
 *
 * GamePlayer (Phase 4) is the canonical type of the fighter array: every
 * unit that declares it with a layout-compatible view uses this type. It is
 * the majority layout of the 158 unit views: at each offset the member most views
 * declare, named by the most views, the other names listed after "also".
 * The +0x000..+0x117 head uses the ObjectHead names (ps2_object.h) wherever
 * the member has the ObjectHead member's size; the views keep the head flat
 * (`p->position`, `p->heading`), so GamePlayer does too.
 *
 * All byte fields are `signed char` in every view that reads them.
 */
#ifndef PS2_ACTOR_H
#define PS2_ACTOR_H

#include "ps2_effect.h"
#include "ps2_render.h"

/* Prefix view used by the action/throw handlers (0x3834 bytes). */
typedef struct ActionActor {
    EffectObject object; /* +0x0000 */
    char pad104[0x118 - 0x104];
    EffectPart *limb[2]; /* +0x0118 */
    char pad120[0x12e - 0x120];
    short mask; /* +0x012e */
    char pad130[0x168 - 0x130];
    float ground; /* +0x0168 */
    char pad16c[0x445 - 0x16c];
    signed char release[3]; /* +0x0445 */
    char pad448[0x3728 - 0x448];
    signed char carry_state; /* +0x3728 */
    char pad3729[0x374b - 0x3729];
    signed char grabbed; /* +0x374b */
    char pad374c[0x3770 - 0x374c];
    struct ActionActor *partner; /* +0x3770 */
    char pad3774[0x3780 - 0x3774];
    float distance; /* +0x3780 */
    char pad3784[0x3790 - 0x3784];
    float horizontal_speed; /* +0x3790 */
    char pad3794[0x3810 - 0x3794];
    float target_y; /* +0x3810 */
    char pad3814[0x3830 - 0x3814];
    short partner_mask; /* +0x3830 */
} ActionActor;

/* Full fighter, 0x3938 bytes (canonical, majority of the unit views). */
typedef struct GamePlayer {
    signed char
        active; /* +0x0000 also: tag, object.active, actor.active, object, model.state, ... */
    signed char player; /* +0x0001 also: id, index, group, object.id, slot, ... */
    signed char kind; /* +0x0002 also: character, state, char_id, object.variant, subtype, ... */
    signed char variant; /* +0x0003 also: actor.slot */
    void
        *update; /* +0x0004 also: object.update, callback, actor.tick, actor.callback, obj.update */
    void *prev; /* +0x0008 also: obj.prev */
    void *next; /* +0x000c also: obj.next */
    void *owner; /* +0x0010 also: object.owner, actor.owner, obj.pair */
    signed char phase; /* +0x0014 also: state, object.state, actor.phase, down, r0 */
    signed char
        subphase; /* +0x0015 also: phase, stage, object.phase, actor.subphase, action_phase, ... */
    signed char step; /* +0x0016 also: action_flag, motion_state, sub, stance, tall, ... */
    signed char state; /* +0x0017 also: phase, hits, level */
    char pad0018[0x001c - 0x0018];
    short timer; /* +0x001c also: object.timer, actor.timer, count, timer0, action */
    short frame; /* +0x001e also: object.frame, attacker, countdown, delay, hit_frames, ... */
    short delay; /* +0x0020 also: object.delay, reset, actor.delay */
    short index; /* +0x0022 also: object.index, gate, cue_timer, actor.index, ready */
    short serial; /* +0x0024 also: tag, obj.serial */
    signed char linked; /* +0x0026 */
    char pad0027[0x0028 - 0x0027];
    Vec3 position; /* +0x0028 also: position.x, position.y(+4), position.z(+8), pos, x, ... */
    int pitch; /* +0x0034 also: rotation, rotation.x, object.rotation.x, actor.pitch, actor.rotation, ... */
    int heading; /* +0x0038 also: rotation.y, angle, object.rotation.y, yaw, actor.heading, ... */
    int spin; /* +0x003c also: rotation.z, object.rotation.z, roll, actor.roll, angles.z */
    Vec3 scale; /* +0x0040 also: scale_y(+4), scale_z(+8), scale_x, object.scale, scale.x, ... */
    Vec3
        velocity; /* +0x004c also: vy(+4), object.velocity, velocity.x, actor.velocity, speed_x, ... */
    Vec3
        acceleration; /* +0x0058 also: accel.x, actor.acceleration, accel, accel.y(+4), gravity(+4), ... */
    float matrix[16]; /* +0x0064 */
    int attachment; /* +0x00a4 also: count, counter, actor.model_count, actor.attachment, matrix_override */
    signed char
        visible; /* +0x00a8 also: active, object.enabled, actor.enabled, enabled, state, ... */
    signed char mode; /* +0x00a9 also: priority, object.kind, type, group, actor.layer, ... */
    signed char solid; /* +0x00aa also: draw.kind */
    signed char layer; /* +0x00ab also: draw.scale_choice */
    short
        flags; /* +0x00ac also: object.flags, kind, actor.render_flags, actor.flags, draw_flags, ... */
    char pad00ae[0x00b0 - 0x00ae];
    float alpha; /* +0x00b0 also: actor.color.alpha */
    float red; /* +0x00b4 also: actor.color.x, draw.x */
    float green; /* +0x00b8 also: actor.color.y, actor.color.green, draw.y */
    float blue; /* +0x00bc also: actor.color.z, actor.color.blue, draw.z */
    int model_count; /* +0x00c0 also: part_count, actor.model_count, channel_count, draw.entry_count, obj.nchild */
    void *models[16]; /* +0x00c4 also: parts, object.models, bones, model, body, ... */
    char pad0104[0x010c - 0x0104];
    signed char *part_a; /* +0x010c also: right_hand, outline */
    char pad0110[0x0114 - 0x0110];
    int link_count; /* +0x0114 also: effect_count, uses_model, obj.nlink */
    ModelPart *model; /* +0x0118 also: models, primary, body, limb, effects, ... */
    void *anim2; /* +0x011c */
    char pad0120[0x0124 - 0x0120];
    signed char hittable; /* +0x0124 */
    signed char guarding; /* +0x0125 */
    signed char stunned; /* +0x0126 */
    char pad0127[0x0128 - 0x0127];
    short own_mask; /* +0x0128 also: include */
    short exclude[2]; /* +0x012a also: hit_masks */
    short mask; /* +0x012e also: complement */
    signed char flash; /* +0x0130 */
    signed char hit; /* +0x0131 also: can_retarget, release */
    signed char event; /* +0x0132 */
    char pad0133[0x0134 - 0x0133];
    signed char held; /* +0x0134 also: grabbing, anim_step */
    signed char effect; /* +0x0135 also: grab_kind, team */
    signed char tag_count; /* +0x0136 */
    char pad0137[0x0138 - 0x0137];
    short tags[8]; /* +0x0138 */
    char pad0148[0x0160 - 0x0148];
    float health; /* +0x0160 also: vitality, height, reserve, hp, power, ... */
    char pad0164[0x0168 - 0x0164];
    float
        height; /* +0x0168 also: ground_y, object.height, ground, height_limit, actor.height, ... */
    char pad016c[0x017c - 0x016c];
    float height_gate; /* +0x017c */
    char pad0180[0x0404 - 0x0180];
    unsigned int hold; /* +0x0404 */
    char pad0408[0x0414 - 0x0408];
    void *frames; /* +0x0414 */
    char pad0418[0x041c - 0x0418];
    float last_height; /* +0x041c also: input.id */
    signed char port_mode; /* +0x0420 also: input.form */
    signed char vib_flag0; /* +0x0421 also: input.b5 */
    signed char vib_flag1; /* +0x0422 also: input.b6 */
    char pad0423[0x042a - 0x0423];
    short h0e; /* +0x042a */
    unsigned short held_buttons; /* +0x042c also: held, input.masks */
    char pad042e[0x0430 - 0x042e];
    unsigned short pressed_buttons; /* +0x0430 also: buttons */
    char pad0432[0x0445 - 0x0432];
    signed char
        flag1; /* +0x0445 also: release, banks.flag1, attachment_table.first_selector, option */
    signed char
        landing_cue; /* +0x0446 also: banks.flag2, left_part, attachment_table.second_selector */
    signed char flag3; /* +0x0447 also: banks.flag3, right_part, attachment_table.third_selector */
    int count0[2]; /* +0x0448 also: banks.count0, attachment_table.counts, bank.count */
    int count1[2]; /* +0x0450 also: banks.count1, bank.nsel1, limit0 */
    int count2[2]; /* +0x0458 also: banks.count2, bank.nsel2, limit1 */
    int count3[2]; /* +0x0460 also: banks.count3, bank.nsel3, limit2 */
    char pad0468[0x046e - 0x0468];
    short flags_46e; /* +0x046e also: base_visual.flags */
    char pad0470[0x0480 - 0x0470];
    float alpha_480; /* +0x0480 also: base_visual.alpha */
    float height_484; /* +0x0484 also: base_visual.height */
    float width; /* +0x0488 also: base_visual.width */
    char pad048c[0x3708 - 0x048c];
    float world_translation[3]; /* +0x3708 */
    signed char present; /* +0x3714 also: active, alive, visible, in_play, ready, ... */
    signed char action; /* +0x3715 also: state, object.action, form, status, pose, ... */
    signed char action_old; /* +0x3716 also: prev */
    char pad3717[0x3719 - 0x3717];
    signed char team; /* +0x3719 also: costume, palette, character, skin, color */
    signed char form; /* +0x371a also: bank, dashing, airborne, costume, which, ... */
    char pad371b[0x371c - 0x371b];
    signed char power_change; /* +0x371c also: launch, locked, stance_variant, boosted */
    signed char locked; /* +0x371d also: posture, stance */
    signed char palette; /* +0x371e also: palette_frame, slot_flag, slot */
    signed char base_palette; /* +0x371f also: base_palette_frame */
    signed char busy; /* +0x3720 also: hidden, grab_state, state, cpu, handicap, ... */
    unsigned char
        held_kind; /* +0x3721 also: held_type, action, grab_state, held_item, grab_kind, ... */
    char pad3722[0x3723 - 0x3722];
    signed char exit_mode; /* +0x3723 */
    char pad3724[0x3727 - 0x3724];
    signed char jump_phase; /* +0x3727 */
    signed char carry_state; /* +0x3728 also: request */
    char pad3729[0x372a - 0x3729];
    signed char target; /* +0x372a */
    signed char attached; /* +0x372b */
    char pad372c[0x372e - 0x372c];
    signed char b372e; /* +0x372e */
    char pad372f[0x3731 - 0x372f];
    signed char motion_guard; /* +0x3731 */
    signed char move; /* +0x3732 also: phase, sub */
    char pad3733[0x3739 - 0x3733];
    signed char subtype; /* +0x3739 also: action, throw_kind, substate */
    char pad373a[0x373d - 0x373a];
    signed char b373d; /* +0x373d */
    signed char grab_value; /* +0x373e */
    char pad373f[0x3740 - 0x373f];
    signed char team_bit; /* +0x3740 */
    char pad3741[0x3743 - 0x3741];
    unsigned char flash_3743; /* +0x3743 also: flash, attached */
    char pad3744[0x374b - 0x3744];
    signed char grabbed; /* +0x374b */
    signed char request; /* +0x374c also: actions */
    signed char stones; /* +0x374d also: character */
    signed char stone[3]; /* +0x374e also: stone_a, stone_b(+1) */
    char pad3751[0x3752 - 0x3751];
    signed char b3752; /* +0x3752 */
    char pad3753[0x3756 - 0x3753];
    signed char f3756; /* +0x3756 */
    signed char b3757; /* +0x3757 */
    char pad3758[0x3759 - 0x3758];
    signed char b3759; /* +0x3759 */
    signed char mode_value; /* +0x375a */
    signed char deform_paused; /* +0x375b */
    signed char suppress; /* +0x375c */
    signed char out; /* +0x375d also: out_flag */
    char pad375e[0x3760 - 0x375e];
    signed char *target_3760; /* +0x3760 also: target, owner, model */
    char pad3764[0x376c - 0x3764];
    void *held_item; /* +0x376c also: held, holder, meter */
    struct GamePlayer *partner; /* +0x3770 also: attached */
    void *ptr3774; /* +0x3774 */
    char pad3778[0x377c - 0x3778];
    void *target_actor; /* +0x377c */
    float distance; /* +0x3780 also: range */
    char pad3784[0x378c - 0x3784];
    float owner_scale; /* +0x378c also: scale, model_scale, height, size, distance */
    float horizontal_speed; /* +0x3790 */
    char pad3794[0x37a0 - 0x3794];
    float jump_speed; /* +0x37a0 */
    float rise_speed; /* +0x37a4 */
    char pad37a8[0x37b0 - 0x37a8];
    float f37b0; /* +0x37b0 */
    char pad37b4[0x37b8 - 0x37b4];
    float power; /* +0x37b8 */
    char pad37bc[0x37c4 - 0x37bc];
    Vec3 point; /* +0x37c4 */
    char pad37d0[0x37e8 - 0x37d0];
    float attachment_translation[3]; /* +0x37e8 */
    char pad37f4[0x380c - 0x37f4];
    Vec3 aim; /* +0x380c also: target, target_pos, goal, target_y(+4), target.x, ... */
    unsigned short motion; /* +0x3818 also: anim, anim_frame */
    char pad381a[0x382a - 0x381a];
    short flash_timer; /* +0x382a */
    char pad382c[0x3830 - 0x382c];
    short partner_mask; /* +0x3830 */
    short held_serial; /* +0x3832 */
    short w3834; /* +0x3834 */
    short w3836; /* +0x3836 */
    char pad3838[0x383a - 0x3838];
    short gauge_a; /* +0x383a also: hold_a, span_a */
    short gauge_b; /* +0x383c also: hold_b, span_b */
    char pad383e[0x3840 - 0x383e];
    short countdown; /* +0x3840 */
    char pad3842[0x3850 - 0x3842];
    int full; /* +0x3850 also: steer.full, steer.half, turn */
    char pad3854[0x3858 - 0x3854];
    int attachment_rotation[3]; /* +0x3858 */
    int h3864; /* +0x3864 */
    char pad3868[0x389c - 0x3868];
    unsigned char special; /* +0x389c also: timers */
    char pad389d[0x38dd - 0x389d];
    signed char counters[3]; /* +0x38dd */
    char pad38e0[0x38e6 - 0x38e0];
    short attachment_38e6; /* +0x38e6 also: attachment */
    char pad38e8[0x392d - 0x38e8];
    signed char dir; /* +0x392d also: logic.dir */
    short dist; /* +0x392e also: logic.dist */
    char pad3930[0x3938 - 0x3930];
} GamePlayer;

/* A fighter block as raw bytes, 0x3938 bytes (player_table[] stride). */
typedef struct FighterBlock {
    char bytes[0x3938];
} FighterBlock;

/*
 * CPU-player script record, 0x264 bytes (ai_player_records[], one per
 * player): the AI script interpreter's state byte, script position,
 * command timer, side and target.
 */
typedef struct AiPlayerRecord {
    unsigned char state; /* +0x000 phase */
    char pad001[0x008 - 0x001];
    int script; /* +0x008 script position (resume) */
    char pad00c[0x018 - 0x00c];
    unsigned short duration; /* +0x018 timer */
    char pad01a[0x026 - 0x01a];
    short side; /* +0x026 */
    char pad028[0x048 - 0x028];
    int heading; /* +0x048 also: heading.full, heading.low */
    char pad04c[0x06c - 0x04c];
    float tx; /* +0x06c target x */
    float y; /* +0x070 */
    float tz; /* +0x074 target z */
    void *target; /* +0x078 */
    char pad07c[0x264 - 0x07c];
} AiPlayerRecord;

/* One GamePlayer field read across player_table (stride 0x3938): such a symbol is the field's
   address in player_table[0], so element i is the field of player i. */
typedef struct PlayerActionColumn {
    signed char action; /* +0x00 (GamePlayer +0x3715) */
    char rest[0x3938 - 1];
} PlayerActionColumn;

typedef struct PlayerMotionColumn {
    unsigned short motion; /* +0x00 (GamePlayer +0x3818) */
    char rest[0x3938 - 2];
} PlayerMotionColumn;

typedef struct PlayerMatrixColumn {
    char data[0x3938]; /* +0x00 a transform matrix (GamePlayer +0x9a0) */
} PlayerMatrixColumn;

#endif /* PS2_ACTOR_H */
