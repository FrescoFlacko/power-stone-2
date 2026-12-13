/* @unit 0c0e0548-0c0e0c78 @fill 00 -extra=a=400 */
#include "ps2_math.h"
#include "ps2_render.h"
#include "ps2_actor.h"
/* Spring launcher: set a state, catch a player standing on it, the open/bounce/close pad cycle that
   launches a player in its jump state, the idle wobble that waits for a player, and the cooldown wobble. */
typedef ModelPart Model;
typedef struct Obj {
    signed char active, player;
    char pad2[0x14 - 2];
    signed char phase, state, sub;
    char pad17[0x1c - 0x17];
    short timer;
    char pad1e[0x28 - 0x1e];
    Vec3 position;
    char pad34[0xa8 - 0x34];
    signed char solid;
    char pada9[0xc4 - 0xa9];
    Model *models[2];
    char padcc[0x12a - 0xcc];
    short hitmask;
    char pad12c[0x131 - 0x12c];
    signed char touched;
    char pad132[0x136 - 0x132];
    signed char hit_owner;
} Obj;
extern GamePlayer player_table[];
typedef struct DefinitionTable {
    char *def[23];
} DefinitionTable; /* 16 per-character, 7 per-stage object definitions */
extern DefinitionTable anim_command_banks;
extern signed char current_stage;
extern void stage_object_set_state(Obj *, int);
extern unsigned int actor_find_tagged_opponent(Obj *);
extern void player_hit_apply_row_with_command(Obj *, int, char *);
extern void player_sfx_play_mapped(int, int);
extern float math_cos_angle16(int);
extern void audio_send_indexed_command_pair(int, Vec3 *);
extern void stage_converging_spark_spawn(Vec3 *);
extern void effect_beam_gate_spawn(void);
extern void object_destroy_and_unlink(Obj *);
extern void actor_select_stage_animation(Obj *, int);
extern int round_is_active_stage_three(void);
extern signed char stage_area;
extern Obj *stage_spring_launcher_controllers[];
void stage_spring_set_state(Obj *p, int state);

void stage_spring_set_state(Obj *p, int state)
{
    stage_object_set_state(p, state);
    p->sub = 0;
}

int stage_spring_catch_player(Obj *p)
{
    unsigned int n;
    if (p->touched) {
        p->models[0]->rotation.z = 0;
        if ((n = actor_find_tagged_opponent(p)) != 0) {
            n--;
            p->player = n;
            player_hit_apply_row_with_command(
                p, n, anim_command_banks.def[(int)(current_stage + 16)] + 0xc8);
            return 1;
        }
        return 0;
    }
    return 0;
}

void stage_spring_pad_cycle(Obj *p)
{
    switch (p->sub) {
    case 0:
        p->models[1]->rotation.x += 218;
        if (p->models[1]->rotation.x >= 3276) {
            p->models[1]->rotation.x = 3276;
            p->sub++;
        }
        break;
    case 1:
        p->models[1]->rotation.x -= 218;
        if (p->models[1]->rotation.x <= 0) {
            p->models[1]->rotation.x = 0;
            p->models[1]->flags = 31;
            p->models[1]->scale.x = p->models[1]->scale.y = p->models[1]->scale.z = 1.0f;
            player_sfx_play_mapped(p->player, 10);
            p->sub++;
        }
        break;
    case 2:
        p->models[1]->scale.y += 0.1f;
        if (!(1.5f > p->models[1]->scale.y)) {
            p->sub++;
            p->models[1]->scale.y = 1.5f;
        }
        break;
    case 3:
        p->models[1]->scale.y -= 0.05f;
        if (!(p->models[1]->scale.y > 1.0f)) {
            p->sub++;
            p->models[1]->scale.y = 1.0f;
            p->models[1]->flags = 15;
            player_sfx_play_mapped(p->player, 10);
        }
        break;
    case 4:
        p->models[1]->rotation.x += 218;
        if (p->models[1]->rotation.x >= 3276) {
            p->models[1]->rotation.x = 3276;
            p->sub++;
            if (player_table[p->player].phase == 1 && player_table[p->player].subtype == 24) {
                player_table[p->player].position.z += 400.0f;
                player_hit_apply_row_with_command(
                    p, p->player, anim_command_banks.def[(int)(current_stage + 16)] + 220);
            }
        }
        break;
    case 5:
        p->models[1]->rotation.x -= 218;
        if (p->models[1]->rotation.x <= 0) {
            p->models[1]->rotation.x = 0;
            stage_spring_set_state(p, 0);
            p->timer = 180;
        }
        break;
    }
}

void stage_spring_idle_wobble(Obj *p)
{
    switch (p->sub) {
    case 0:
        p->models[1]->rotation.x += 109;
        if (p->models[1]->rotation.x >= 3276) {
            p->models[1]->rotation.x = 3276;
            p->sub++;
            p->timer = 60;
            p->hitmask = -1;
            p->player = -1;
            p->hit_owner = 0;
            p->touched = 0;
        }
        break;
    case 1:
        p->models[1]->rotation.x = (int)(3276.0f + 364.0f * math_cos_angle16(p->timer << 13));
        p->timer--;
        if (stage_spring_catch_player(p))
            stage_spring_set_state(p, 1);
        else if (p->timer > 0)
            break;
        else
            p->sub++;
        p->touched = 0;
        p->hitmask = 0;
        break;
    case 2:
        p->models[1]->rotation.x -= 109;
        if (p->models[1]->rotation.x <= 0) {
            p->models[1]->rotation.x = 0;
            stage_spring_set_state(p, 0);
            p->timer = 120;
        }
        break;
    }
}

void stage_spring_cooldown_wobble(Obj *p)
{
    switch (p->sub) {
    case 0:
        p->touched = 0;
        p->hitmask = 0;
        p->timer = 20;
        p->sub++;
    case 1:
        p->timer--;
        if (p->timer <= 0)
            p->sub++;
        break;
    case 2:
        p->models[1]->rotation.x += 109;
        if (p->models[1]->rotation.x >= 3276) {
            p->models[1]->rotation.x = 3276;
            p->sub++;
            p->timer = 60;
        }
        break;
    case 3:
        p->models[1]->rotation.x = (int)(3276.0f + 364.0f * math_cos_angle16(p->timer << 13));
        p->timer--;
        if (p->timer <= 0) {
            p->sub++;
            p->touched = 0;
            p->hitmask = 0;
        }
        break;
    case 4:
        p->models[1]->rotation.x -= 109;
        if (p->models[1]->rotation.x <= 0) {
            p->models[1]->rotation.x = 0;
            stage_spring_set_state(p, 0);
            p->timer = 120;
        }
        break;
    }
}

void stage_spring_power_launch(Obj *p)
{
    switch (p->sub) {
    case 0:
        p->sub++;
        p->touched = 0;
        p->hitmask = 0;
        audio_send_indexed_command_pair(82, &p->position);
    case 1:
        p->models[1]->rotation.x += 327;
        p->timer--;
        if (!(p->timer & 1))
            stage_converging_spark_spawn(&p->position);
        if (p->models[1]->rotation.x >= 3276) {
            p->models[1]->rotation.x = 3276;
            p->sub++;
            p->timer = 60;
        }
        break;
    case 2:
        p->models[1]->rotation.x = (int)(3276.0f + math_cos_angle16(p->timer << 15) * 182.0f);
        p->timer--;
        if (!(p->timer & 1))
            stage_converging_spark_spawn(&p->position);
        if (p->timer <= 0) {
            p->sub++;
            p->timer = 60;
            p->models[1]->rotation.x = 3276;
            effect_beam_gate_spawn();
        }
        break;
    case 3:
        p->timer--;
        if (p->timer <= 0)
            p->sub++;
        break;
    case 4:
        p->models[1]->rotation.x -= 109;
        if (p->models[1]->rotation.x <= 0) {
            p->models[1]->rotation.x = 0;
            stage_spring_set_state(p, 0);
            p->timer = 180;
        }
        break;
    }
}

void stage_spring_launcher_tick(Obj *p)
{
    if (stage_area != 2) {
        object_destroy_and_unlink(p);
        return;
    }
    switch (p->phase) {
    case 0:
        p->phase++;
        p->solid = 1;
        p->models[1]->rotation.x = 0;
        p->timer = 180;
        stage_spring_set_state(p, 6);
        actor_select_stage_animation(p, 7);
    case 1:
        if (!round_is_active_stage_three())
            break;
        switch (p->state) {
        case 0:
            switch (p->sub) {
            case 0:
                p->sub++;
                p->touched = 0;
                p->hitmask = 0;
            case 1:
                if (stage_spring_launcher_controllers[0]->state == 7) {
                    stage_spring_set_state(p, 5);
                    p->touched = 0;
                    p->hitmask = 0;
                } else if (--p->timer <= 0) {
                    stage_spring_set_state(p, 3);
                    audio_send_indexed_command_pair(86, &p->position);
                }
                break;
            }
            break;
        case 1:
            stage_spring_pad_cycle(p);
            break;
        case 2:
            break;
        case 3:
            stage_spring_idle_wobble(p);
            break;
        case 4:
            break;
        case 5:
            stage_spring_power_launch(p);
            break;
        case 6:
            stage_spring_cooldown_wobble(p);
            break;
        }
        break;
    }
}
