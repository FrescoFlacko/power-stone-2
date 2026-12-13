/* @unit 0c0dfb68-0c0dffcc @fill 00:EE -extra=a=400 */
#include "ps2_math.h"
#include "ps2_main_state.h"
#include "ps2_stage.h"
#include "ps2_actor.h"
typedef Vec3i Int3;
typedef struct Model {
    char pad0[6];
    short flags;
    char pad8[104];
    float height;
    char pad116[4];
    Int3 rotation;
} Model;
typedef struct SelectMasks {
    short available, reserved, selected;
} SelectMasks;
typedef struct StageObject {
    char pad0[20];
    signed char state, substate, first_player, second_player;
    char pad24[4];
    short timer, selected_count;
    char pad32[8];
    Vec3 position;
    Int3 rotation;
    char pad64[104];
    signed char active;
    char pad169[3];
    short mask;
    char pad174[18];
    int count;
    Model *model[1];
    char pad200[98];
    SelectMasks sel;
} StageObject;
extern GamePlayer player_table[];
extern StageControl stage_control;
extern GameState game_state;
extern signed char stage_area;
extern StageObject *stage_anchor_objects[];
extern void object_destroy_and_unlink(StageObject *);
extern int rand(void);
extern void actor_select_stage_animation(StageObject *, int);
extern void actor_build_axis_flags(void *, void *);
extern void audio_send_indexed_command_pair(int, void *);
extern void vib_players_start_pattern(int);

int stage_lift_pick_riders(StageObject *o)
{
    int order[4], i, j, a, t, k, bit;
    GamePlayer *p;
    SelectMasks *m;
    Vec3 position;
    for (i = 0; i < 4; i++)
        order[i] = i;
    for (i = 0; i < 10; i++) {
        a = rand() % 4;
        j = rand() % 4;
        t = order[a];
        order[a] = order[j];
        order[j] = t;
    }
    for (i = 0; i < 3; i++) {
        for (j = i + 1; j < 4; j++) {
            if (player_table[order[j]].locked == 1 && player_table[order[i]].locked != 1) {
                t = order[j];
                order[j] = order[i];
                order[i] = t;
            }
            if (player_table[order[j]].action != 34 && player_table[order[i]].action == 34) {
                t = order[j];
                order[j] = order[i];
                order[i] = t;
            }
        }
    }
    for (k = 0; k < 4; k++) {
        p = &player_table[order[k]];
        if (!(p->health > 0.0f))
            continue;
        position = p->position;
        if (!(p->locked == 1 && position.z < -640.0f) && !(position.z < -650.0f))
            continue;
        if (o->selected_count == 0) {
            o->first_player = order[k];
            stage_control.index = 1 << order[k];
            o->selected_count = 1;
            o->sel.selected = 1 << order[k];
            if (game_state.flag) {
                m = &o->sel;
                m->available = ~m->selected & 15;
                return 1;
            }
        } else if (o->selected_count == 1 && o->first_player != order[k]) {
            o->second_player = order[k];
            stage_control.index |= 1 << order[k];
            o->selected_count = 2;
            o->sel.selected |= 1 << order[k];
            m = &o->sel;
            m->available = ~m->selected & 15;
            if (p->locked == 1 && ((GamePlayer *)p->partner)) {
                stage_control.index |= 1 << ((GamePlayer *)p->partner)->player;
                bit = 1 << ((GamePlayer *)p->partner)->player;
                o->sel.selected |= bit;
                m = &o->sel;
                m->available = ~m->selected & 15;
            }
            return 1;
        }
    }
    return 0;
}

void stage_lift_platform_tick(register StageObject *o)
{
    int i;
    Model *m;
    if (stage_area != 1) {
        object_destroy_and_unlink(o);
        return;
    }
    switch (o->state) {
    case 0:
        o->state++;
        o->active = 1;
        o->substate = 0;
        o->first_player = o->second_player = -1;
        o->selected_count = 0;
        o->position.y -= 750.0f;
        o->sel.selected = 0;
        actor_select_stage_animation(o, 9);
        actor_build_axis_flags(&o->mask, &o->rotation);
        for (i = 0; i < o->count; i++) {
            m = o->model[i];
            actor_build_axis_flags(&m->flags, &m->rotation);
        }
    case 1:
        switch (o->substate) {
        case 0:
            if (!(stage_anchor_objects[0]->position.x < 3600.0f)) {
                o->substate++;
                o->timer = 90;
                audio_send_indexed_command_pair(70, &o->position);
            }
            break;
        case 1:
            o->model[0]->height += 8.333333f;
            o->timer--;
            if (o->timer <= 0)
                o->substate++;
            if (stage_lift_pick_riders(o)) {
                o->substate = 3;
                o->timer = (short)(((float)(90 - o->timer) / 90.0f) * 10.0f);
                audio_send_indexed_command_pair(71, &o->position);
                vib_players_start_pattern(15);
            }
            break;
        case 2:
            if (stage_lift_pick_riders(o)) {
                o->substate = 3;
                o->timer = 10;
                audio_send_indexed_command_pair(71, &o->position);
                vib_players_start_pattern(15);
            }
            break;
        case 3:
            o->model[0]->height -= 75.0f;
            o->timer--;
            if (o->timer <= 0)
                o->substate++;
            break;
        }
        break;
    }
}
