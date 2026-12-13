/* @unit 0c0deb54-0c0df294 @fill 00 -extra=a=400 */
#include "ps2_item.h"
#include "ps2_math.h"
#include "ps2_render.h"
#include "ps2_actor.h"
#include "ps2_camera.h"

typedef ModelPart Part;
typedef struct Item Item;
struct Item {
    signed char active, owner, kind;
    char pad3[17];
    signed char phase;
    signed char state, b22, b23;
    char pad24[4];
    short timer, turn;
    short pad20, timer2;
    char pad24b[4];
    Vec3 position;
    int pitch, heading, spin;
    Vec3 scale;
    Vec3 velocity, acceleration;
    char pad100[0xa4 - 100];
    int f_a4;
    signed char visible;
    char pada9[3];
    short f_ac;
    char padae[0xc4 - 0xae];
    Part *parts[2];
    char padcc[0x12a - 0xcc];
    short masks[3];
    char pad130[1];
    signed char flag_131;
    char pad132[0x160 - 0x132];
    float hp;
    char pad164[0x404 - 0x164];
    int f_404;
    char pad408[0x41c - 0x408];
    unsigned char type;
    signed char mode;
    short pad41e;
    short hp_short;
    char pad422[1];
    signed char f_423;
};
typedef struct {
    char pad0[15];
    unsigned char ret_idx;
    char pad16[52 - 16];
} ItemDef;
typedef struct {
    float x, y, z;
    int heading;
} SpawnPos;
typedef struct {
    char data[20];
} Destination;

extern CameraSlot camera_slots[];
extern GamePlayer player_table[];
extern char *anim_command_bank_common[];
#define anim_command_bank_common ((Destination **)anim_command_bank_common) /* this unit's view */
extern ItemDef item_definitions[];
extern ItemAttr item_definition_variant_anims[];
extern ItemAttr item_definition_anims[];
extern ItemAttr item_definition_alt_anims[];
extern ItemInfo item_definition_entry194[];
extern SpawnPos item_homing_spawn_positions[];
extern signed char stage_area;

extern void actor_remap_variant_animation(Item *, int);
extern int item_apply_model_and_clear_masks(Item *, int);
extern void item_place_and_aim_launch(Item *);
extern void item_enter_state(void *, int, int);
extern int actor_find_tagged_opponent(Item *);
extern int vec_heading_toward(Vec3 *, Vec3 *);
extern float math_sin_angle16(int);
extern float math_cos_angle16(int);
extern void audio_send_indexed_command_pair(int, void *);
extern int item_surface_contact_kind(void *);
extern void item_advance_timed_launch(void *);
extern void player_hit_apply_row_with_command(Item *, signed char, Destination *);
extern void item_spawn_random_thrown(Vec3 *, int, int);
extern void effects_spawn_configured_burst(Vec3 *, int, int, int);
extern void object_destroy_and_unlink(void *);
extern void item_animation_flags_clear(Item *);
extern void item_dispatch_ballistic_drop(Item *);
extern void item_poll_drop_update_gate(Item *);
extern void item_dispatch_ground_motion(Item *);
extern void item_finish_ground_contact(Item *);
extern void item_attach_to_player_slot(Item *);
extern void item_held_variant_dispatch(Item *);
extern void item_recoil_arc_dispatch(Item *);
extern void item_floor_anim_kind_dispatch(Item *);
extern void item_release_slot_and_free(Item *);

void item_homing_init(Item *e);
void item_homing_search_tick(Item *e);
void item_homing_mode_dispatch(Item *e);
void item_return_spin_up_tick(Item *e);
void item_return_pause_tick(Item *e);
void item_return_launch_tick(Item *e);
void item_turn_toward_camera(Item *e);
void item_arc_fall_tick(Item *e);
void item_bounce_squash_tick(Item *e);
void item_wobble_roll_tick(Item *e);
void item_spin_return_dispatch_tick(Item *e);
void item_blink_despawn_tick(Item *e);
void item_return_sequence_dispatch(Item *e);
void item_shatter_despawn_tick(Item *e);
void item_homing_actor_update(Item *e);

void item_homing_init(Item *e)
{
    e->f_a4 = 0;
    item_place_and_aim_launch(e);
    item_apply_model_and_clear_masks(e, item_definition_alt_anims[e->type].animation);
    actor_remap_variant_animation(e, item_definition_variant_anims[e->type].animation);
    e->timer2 = 180;
    e->state++;
}

void item_homing_search_tick(Item *e)
{
    int target;
    if (e->flag_131) {
        e->parts[0]->rotation.z = 0;
        if ((target = actor_find_tagged_opponent(e)) == 0) {
            item_enter_state(e, 10, e->owner);
            return;
        }
        e->owner = target - 1;
        e->heading = vec_heading_toward(&e->position, &player_table[target - 1].position);
        e->spin = 0;
        e->pitch = 0;
        e->position.x = player_table[target - 1].position.x - math_sin_angle16(e->heading) * 100.0f;
        e->position.z = player_table[target - 1].position.z - math_cos_angle16(e->heading) * 100.0f;
        e->masks[0] = 0;
        e->masks[2] = 0;
        e->timer = 6;
        audio_send_indexed_command_pair(46, &e->position);
        item_enter_state(e, 9, e->owner);
        return;
    }
    if (e->f_404) {
        target = item_surface_contact_kind(e);
        e->parts[0]->rotation.z = 0;
        if (target == 1) {
            item_enter_state(e, 2, e->owner);
            return;
        }
        item_enter_state(e, 10, e->owner);
        return;
    }
    e->parts[0]->rotation.z += 1820;
    item_advance_timed_launch(e);
    if (--e->timer2 == 0)
        item_enter_state(e, 11, e->owner);
}

void item_homing_mode_dispatch(Item *e)
{
    switch (e->state) {
    case 0:
        item_homing_init(e);
        break;
    case 1:
        item_homing_search_tick(e);
        break;
    }
}

void item_return_spin_up_tick(Item *e)
{
    e->parts[1]->rotation.y -= 0x105b;
    if (--e->timer == 0) {
        e->timer = 1;
        e->state++;
    }
}

void item_return_pause_tick(Item *e)
{
    if (--e->timer == 0) {
        e->timer = 6;
        ++e->state;
    }
}

void item_return_launch_tick(Item *e)
{
    e->parts[1]->rotation.y += 0xc16;
    if (--e->timer == 0) {
        e->parts[1]->rotation.y = 0;
        e->spin = 0;
        e->pitch = 0;
        item_apply_model_and_clear_masks(e, item_definition_anims[e->type].animation);
        e->velocity.y = -4.0f;
        e->acceleration.y = -0.8f;
        e->timer = 60;
        e->turn = 10;
        e->state++;
    }
}

void item_turn_toward_camera(Item *e)
{
    int diff;
    if (e->turn) {
        diff = (unsigned short)(camera_slots[0].angle - e->heading);
        if (diff & 0x8000)
            diff |= 0xffff0000;
        e->heading = diff / e->turn + e->heading;
        e->turn--;
    }
}

void item_arc_fall_tick(Item *e)
{
    item_turn_toward_camera(e);
    if (--e->timer == 0 || item_surface_contact_kind((char *)e)) {
        e->timer = 0;
        e->masks[2] = 0;
        e->state++;
        return;
    }
    e->position.y += e->velocity.y;
    e->velocity.y += e->acceleration.y;
}

void item_bounce_squash_tick(Item *e)
{
    item_turn_toward_camera(e);
    if (e->timer++ > 8) {
        e->timer = 30;
        e->scale.y = 1.0f;
        e->state++;
        return;
    }
    e->scale.y = math_cos_angle16((int)((float)(e->timer * 45) * 65536.0f / 360.0f)) * 0.4f + 0.6f;
}

void item_wobble_roll_tick(Item *e)
{
    item_turn_toward_camera(e);
    e->parts[0]->rotation.z = (e->timer % 6 > 2) ? 0xe00 : 0xf200;
    if (--e->timer == 0) {
        e->timer = 6;
        e->parts[0]->rotation.z = 0;
        e->heading = camera_slots[0].angle;
        e->state++;
    }
}

void item_spin_return_dispatch_tick(Item *e)
{
    GamePlayer *pl;
    int owner;
    e->parts[1]->rotation.y -= 4187;
    if (--e->timer == 0) {
        pl = &player_table[e->owner];
        if (pl->phase == 1 && pl->subtype == 19) {
            owner = e->owner;
            e->owner = -1;
            player_hit_apply_row_with_command(
                e, owner, &anim_command_bank_common[0][item_definitions[e->type].ret_idx]);
        }
        e->timer = 40;
        e->state++;
    }
}

void item_blink_despawn_tick(Item *e)
{
    e->visible = e->timer & 1;
    if (--e->timer == 0)
        item_enter_state((char *)e, 11, e->owner);
}


void item_return_sequence_dispatch(Item *e)
{
    switch (e->state) {
    case 0:
        item_return_spin_up_tick(e);
        break;
    case 1:
        item_return_pause_tick(e);
        break;
    case 2:
        item_return_launch_tick(e);
        break;
    case 3:
        item_arc_fall_tick(e);
        break;
    case 4:
        item_bounce_squash_tick(e);
        break;
    case 5:
        item_wobble_roll_tick(e);
        break;
    case 6:
        item_spin_return_dispatch_tick(e);
        break;
    case 7:
        item_blink_despawn_tick(e);
        break;
    }
}

void item_shatter_despawn_tick(Item *e)
{
    effects_spawn_configured_burst(&e->position, 2, 0, 1);
    item_enter_state(e, 11, e->owner);
    item_spawn_random_thrown(&e->position, 0, 0);
}

void item_homing_actor_update(Item *e)
{
    if (stage_area) {
        object_destroy_and_unlink(e);
        return;
    }
    switch (e->phase) {
    case 0:
        e->visible = 1;
        e->type = 197;
        item_enter_state(e, 0, e->owner);
        item_apply_model_and_clear_masks(e, item_definition_anims[e->type].animation);
        e->f_ac = 31;
        e->position.x = item_homing_spawn_positions[e->kind].x;
        e->position.y = item_homing_spawn_positions[e->kind].y;
        e->position.z = item_homing_spawn_positions[e->kind].z;
        e->heading = item_homing_spawn_positions[e->kind].heading;
        e->hp_short = e->hp = item_definition_entry194[0].life;
        item_animation_flags_clear(e);
        e->f_423 = -1;
        e->phase++;
    case 1:
        switch (e->mode) {
        case 0:
            item_dispatch_ballistic_drop(e);
            break;
        case 1:
            item_poll_drop_update_gate(e);
            break;
        case 2:
            item_dispatch_ground_motion(e);
            break;
        case 3:
            item_finish_ground_contact(e);
            break;
        case 4:
            item_attach_to_player_slot(e);
            break;
        case 5:
            item_held_variant_dispatch(e);
            break;
        case 6:
            item_recoil_arc_dispatch(e);
            break;
        case 7:
            item_floor_anim_kind_dispatch(e);
            break;
        case 8:
            item_homing_mode_dispatch(e);
            break;
        case 9:
            item_return_sequence_dispatch(e);
            break;
        case 10:
            item_shatter_despawn_tick(e);
            break;
        case 11:
            item_release_slot_and_free(e);
            break;
        }
        break;
    }
}
