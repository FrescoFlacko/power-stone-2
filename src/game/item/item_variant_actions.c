/* @unit 0c0ca7bc-0c0caaf0 @fill 00 -extra=a=400 */
#include "ps2_render.h"
#include "ps2_math.h"
int item_apply_model_and_clear_masks(int, int);
void item_place_and_aim_launch(int);
void actor_remap_variant_animation(int, int);
extern void item_advance_timed_launch(unsigned char *actor);
extern void matrix_extract_translation_vec3(char *, void *);
extern void item_release_slot_and_free(char *);
extern int item_check_floor_drop(char *);
extern void item_dispatch_ballistic_drop(char *);
extern void item_poll_drop_update_gate(char *);
extern void item_dispatch_ground_motion(char *);
extern void item_held_variant_dispatch(char *);
extern void effect_spawn_audible_puff(int, void *, int, float);
extern void item_attach_to_player_slot(char *);
extern void item_finish_ground_contact(char *);
extern void item_recoil_arc_dispatch(char *);
#define B(p, o) (*(signed char *)((char *)(p) + (o)))
#define F(p, o) (*(float *)((char *)(p) + (o)))
#define H(p, o) (*(short *)((char *)(p) + (o)))
#define U(p, o) (*(unsigned char *)((char *)(p) + (o)))


typedef struct {
    char reserved0;
    signed char slot;
    char reserved2[20];
    signed char phase;
    char reserved23[11];
    short countdown;
    char reserved36[16];
    unsigned int angle;
    char reserved56[44];
    Vec3 origin;
    char reserved112[52];
    int animation;
    char reserved168[4];
    char reserved172[12];
    float scale_x, scale_y;
    char reserved192[8];
    ModelPartRgba *primary, *alternate, *effect;
    char reserved212[90];
    unsigned short interaction_mask;
    char reserved304[2];
    signed char accelerate;
    char reserved307[721];
    int stopped;
    char reserved1032[20];
    unsigned char kind;
    signed char action;
} Item;

typedef struct {
    signed char value;
    char reserved[51];
} ItemAnimation;

extern ItemAnimation item_definition_variant_anims[];
extern ItemAnimation item_definition_alt_anims[];
#define variant_animation item_definition_variant_anims
#define variant_behavior item_definition_alt_anims

extern unsigned int game_frame_counter;
extern signed char round_entry_phase;

void item_blend_variant_model_offsets(Item *actor, float blend)
{
    Vec3 offset;
    if (!(game_frame_counter & 2)) {
        actor->primary->active = 1;
        actor->alternate->active = 0;
    } else {
        actor->primary->active = 0;
        actor->alternate->active = 1;
    }
    actor->effect->active = 1;
    offset.x = offset.z = 0.0f;
    offset.y = blend * 25.0f - 25.0f;
    actor->primary->position = offset;
    actor->alternate->position = offset;
    offset.y += 80.0f;
    actor->effect->position = offset;
    actor->effect->rotation.y += 0x5000;
}

void item_init_variant_animation(Item *actor)
{
    actor->animation = 0;
    actor_remap_variant_animation((int)actor, variant_animation[actor->kind].value);
    item_apply_model_and_clear_masks((int)actor, variant_behavior[actor->kind].value);
    actor->interaction_mask = ~(1 << actor->slot);
    item_place_and_aim_launch((int)actor);
    ++actor->phase;
}

void item_tick_variant_spin(Item *actor)
{
    if (actor->stopped) {
        actor->countdown = 0;
        return;
    }
    actor->angle += 0x38e;
    item_advance_timed_launch((unsigned char *)actor);
}

void item_dispatch_variant_phase(Item *actor)
{
    switch (actor->phase) {
    case 0:
        item_init_variant_animation(actor);
        return;
    case 1:
        item_tick_variant_spin(actor);
        return;
    }
}

void item_tick_variant_action(Item *e)
{
    Vec3 pos;
    if (e->action != 0 && e->action != 1) {
        if (round_entry_phase == 2 || (!e->countdown && e->action != 11)) {
            if (--e->countdown <= 0) {
                matrix_extract_translation_vec3((char *)&e->origin, &pos);
                switch (e->kind) {
                case 8:
                    effect_spawn_audible_puff(-1, &pos, 2, 0.3f);
                    break;
                case 9:
                    effect_spawn_audible_puff(-1, &pos, 3, 0.5f);
                    break;
                case 10:
                    effect_spawn_audible_puff(-1, &pos, 4, 1.0f);
                    break;
                }
                e->action = 11;
            }
        }
        if (e->accelerate && e->countdown > 30)
            e->countdown = 10;
        if (e->countdown < 120) {
            e->scale_x = 0.5f;
            e->scale_y = 0.5f;
        }
    }
    switch (e->kind) {
    case 8:
    case 9:
        item_blend_variant_model_offsets(e, (float)e->countdown / 300.0f);
        break;
    case 10:
        item_blend_variant_model_offsets(e, (float)e->countdown / 480.0f);
        break;
    }
    item_check_floor_drop((char *)e);
    switch (e->action) {
    case 0:
        item_dispatch_ballistic_drop((char *)e);
        break;
    case 1:
        item_poll_drop_update_gate((char *)e);
        break;
    case 2:
        item_dispatch_ground_motion((char *)e);
        break;
    case 3:
        item_finish_ground_contact((char *)e);
        break;
    case 4:
        item_attach_to_player_slot((char *)e);
        break;
    case 5:
        item_held_variant_dispatch((char *)e);
        break;
    case 6:
        item_recoil_arc_dispatch((char *)e);
        break;
    case 7:
    case 8:
        item_dispatch_variant_phase(e);
        break;
    case 9:
    case 10:
    case 11:
        item_release_slot_and_free((char *)e);
        break;
    }
}
