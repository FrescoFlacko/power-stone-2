/* @unit 0c08e1a0-0c08e560 @fill 00 */
typedef struct Actor Actor;
struct Actor {
    char pad_0[1];
    signed char player; /* 0x01 */
    char pad_2[0x20 - 2];
    short counter; /* 0x20 */
    char pad_22[0x4c - 0x22];
    float f4c, f50, f54, f58, f5c, f60;
    char pad_64[0x446 - 0x64];
    signed char flag_446; /* 0x446 */
    signed char flag_447; /* 0x447 */
    char pad_448[0x371a - 0x448];
    signed char airborne; /* 0x371a */
    char pad_371b[0x3733 - 0x371b];
    signed char move; /* 0x3733 */
};
typedef struct {
    int anim_a, anim_b, kind, frame, size;
} MoveEffect;
typedef struct {
    char pad[0x8c];
    int *value;
} Resource;
extern MoveEffect actor_move_effects[];
extern Resource *player_effect_model_banks[];
typedef struct {
    char c[12];
} EffectDef;
extern char game_effect_0c1c5f68[];
#define game_effect_0c1c5f68 (*(EffectDef *)&game_effect_0c1c5f68) /* this unit's view */
extern char game_effect_0c1c5f74[];
#define game_effect_0c1c5f74 (*(EffectDef *)&game_effect_0c1c5f74) /* this unit's view */
extern char game_effect_0c1c5f80[];
#define game_effect_0c1c5f80 (*(EffectDef *)&game_effect_0c1c5f80) /* this unit's view */
extern char game_effect_0c1c5f8c[];
#define game_effect_0c1c5f8c (*(EffectDef *)&game_effect_0c1c5f8c) /* this unit's view */
extern char game_effect_0c1c5fc8[];
#define game_effect_0c1c5fc8 (*(EffectDef *)&game_effect_0c1c5fc8) /* this unit's view */
extern char game_effect_0c1c5fd4[];
#define game_effect_0c1c5fd4 (*(EffectDef *)&game_effect_0c1c5fd4) /* this unit's view */
extern char game_effect_0c1c5fe0[];
#define game_effect_0c1c5fe0 (*(EffectDef *)&game_effect_0c1c5fe0) /* this unit's view */
extern char game_effect_0c1c5fec[];
#define game_effect_0c1c5fec (*(EffectDef *)&game_effect_0c1c5fec) /* this unit's view */
extern EffectDef actor_move_effect_attach_origin, actor_move_effect_attach_offset;
extern unsigned char anim_channels_update_playback(Actor *);
extern void anim_apply_root_motion_delta(Actor *);
extern int actor_snap_floor_height_ahead(Actor *);
extern void actor_integrate_fall_height(Actor *);
extern void actor_set_animation_pair(Actor *, int, int, int, int, int, int);
extern void actor_return_to_neutral(Actor *);
extern void render_spawn_colored_attachment_effect(signed char, signed char, signed char,
                                                   signed char, int, signed char, EffectDef *,
                                                   EffectDef *);
extern void render_spawn_model_attachment_effect(signed char, signed char, signed char, int, int,
                                                 signed char, EffectDef *, EffectDef *);

void actor_move_cue_apply_flags(Actor *p, signed char *src, int frame, short *count)
{
    if (*src == (short)frame) {
        src++;
        p->flag_446 = *src;
        src++;
        p->flag_447 = *src;
        (*count)++;
    }
}

void actor_move_effect_noop(void)
{
}

void actor_move_effect_start(Actor *p)
{
    MoveEffect *e = &actor_move_effects[p->move];
    actor_set_animation_pair(p, p->player, e->anim_a, e->anim_b, p->player, e->anim_a, e->anim_b);
    p->counter = 0;
    p->f4c = p->f50 = p->f54 = p->f58 = p->f5c = p->f60 = 0.0f;
}

void actor_move_effect_tick(Actor *p)
{
    MoveEffect *e = &actor_move_effects[p->move];
    if (e->kind >= 0) {
        if (++p->counter == e->frame) {
            switch (e->kind) {
            case 0:
                if (!p->airborne)
                    render_spawn_colored_attachment_effect(p->player, 1, 5, 1, e->size, 82,
                                                           &game_effect_0c1c5f68,
                                                           &game_effect_0c1c5f74);
                else
                    render_spawn_model_attachment_effect(
                        p->player, 1, 5, *player_effect_model_banks[p->player]->value, e->size, 82,
                        &game_effect_0c1c5f80, &game_effect_0c1c5f8c);
                break;
            case 1:
                if (!p->airborne)
                    render_spawn_colored_attachment_effect(p->player, 1, 10, 1, e->size, 66,
                                                           &game_effect_0c1c5fc8,
                                                           &game_effect_0c1c5fd4);
                else
                    render_spawn_model_attachment_effect(
                        p->player, 1, 7, *player_effect_model_banks[p->player]->value, e->size, 66,
                        &game_effect_0c1c5fe0, &game_effect_0c1c5fec);
                break;
            case 2:
                if (!p->airborne)
                    render_spawn_colored_attachment_effect(p->player, 0, 14, 5, e->size, 83,
                                                           &actor_move_effect_attach_origin,
                                                           &actor_move_effect_attach_offset);
                else
                    render_spawn_colored_attachment_effect(p->player, 0, 14, 6, e->size, 83,
                                                           &actor_move_effect_attach_origin,
                                                           &actor_move_effect_attach_offset);
                break;
            case 3:
                if (!p->airborne)
                    render_spawn_colored_attachment_effect(p->player, 0, 17, 5, e->size, 83,
                                                           &actor_move_effect_attach_origin,
                                                           &actor_move_effect_attach_offset);
                else
                    render_spawn_colored_attachment_effect(p->player, 0, 17, 6, e->size, 83,
                                                           &actor_move_effect_attach_origin,
                                                           &actor_move_effect_attach_offset);
                break;
            case 4:
                if (!p->airborne)
                    render_spawn_colored_attachment_effect(p->player, 1, 5, 1, e->size, 66,
                                                           &game_effect_0c1c5f68,
                                                           &game_effect_0c1c5f74);
                else
                    render_spawn_model_attachment_effect(
                        p->player, 1, 5, *player_effect_model_banks[p->player]->value, e->size, 66,
                        &game_effect_0c1c5f80, &game_effect_0c1c5f8c);
                break;
            default:
                if (!p->airborne)
                    render_spawn_colored_attachment_effect(p->player, 1, 5, 1, e->size, 82,
                                                           &game_effect_0c1c5f68,
                                                           &game_effect_0c1c5f74);
                else
                    render_spawn_model_attachment_effect(
                        p->player, 1, 5, *player_effect_model_banks[p->player]->value, e->size, 82,
                        &game_effect_0c1c5f80, &game_effect_0c1c5f8c);
                if (!p->airborne)
                    render_spawn_colored_attachment_effect(p->player, 1, 10, 1, e->size, 66,
                                                           &game_effect_0c1c5fc8,
                                                           &game_effect_0c1c5fd4);
                else
                    render_spawn_model_attachment_effect(
                        p->player, 1, 7, *player_effect_model_banks[p->player]->value, e->size, 66,
                        &game_effect_0c1c5fe0, &game_effect_0c1c5fec);
                break;
            }
        }
    }
    if (anim_channels_update_playback(p)) {
        actor_return_to_neutral(p);
        return;
    }
    anim_apply_root_motion_delta(p);
    actor_snap_floor_height_ahead(p);
    actor_integrate_fall_height(p);
}
