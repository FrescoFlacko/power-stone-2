/* @unit 0c0ddde8-0c0de19c @fill 00 -extra=a=400 */
#include "ps2_math.h"
#include "ps2_main_state.h"
#include "ps2_stage.h"
typedef struct {
    char pad0[20];
    signed char state, phase, choice;
    char pad23[5];
    short timer;
    char pad30[2];
    short pressed;
    char pad34[6];
    Vec3 position;
    int tilt;
    int angle;
    int speed;
    char pad64[104];
    signed char visible;
    char pad169[3];
    short mask;
} Obj;
extern GameState game_state;
extern StageControl stage_control;
extern int stage_hazard_spinner_stop_angles[];
extern signed char stage_hazard_spinner_choices[];
extern int stage_hazard_spinner_choice_count;
extern signed char stage_hazard_spinner_column_kinds[];
extern Vec3 stage_hazard_spinner_column_points[];
extern int stage_hazard_spinner_patterns[][4];
extern int stage_hazard_spinner_pattern_count;
extern Vec3 stage_hazard_spinner_debris_points[];
extern int stage_hazard_spinner_debris_delays[];
extern int stage_hazard_spinner_column_pairs[][2];
extern int stage_hazard_spinner_pair_count;
extern void audio_send_indexed_command_pair(int, Vec3 *);
extern void object_destroy_and_unlink(Obj *);
extern float math_cos_angle16(int);
extern int round_is_active_stage_three(void);
extern void effect_spawn_debris_burst_emitter(Vec3 *, int);
extern void rising_stage_hazard_column_spawn(Vec3 *, int, int);
extern void stage_spawn_slot_offset_effect(Vec3 *, int);
extern int rand(void);

void stage_hazard_spinner_sound(Obj *o)
{
    if (o->pressed) {
        if (0x2000 & o->angle)
            o->pressed = 0;
    } else {
        if (!(0x2000 & o->angle)) {
            audio_send_indexed_command_pair(76, &o->position);
            o->pressed = 1;
        }
    }
}

void stage_hazard_spinner_tick(Obj *o)
{
    int i;
    int index;
    int *pattern;
    if (game_state.position_set) {
        audio_send_indexed_command_pair(77, &o->position);
        object_destroy_and_unlink(o);
        return;
    }
    switch (o->state) {
    case 0:
        o->state++;
        o->visible = 1;
        o->timer = 300;
        o->mask = 7;
    case 1:
        if (!round_is_active_stage_three())
            return;
        o->tilt = (int)(math_cos_angle16(o->angle * 16) * 182.0f);
        if (0U) {
            i = rand();
            i = rand();
        }
        switch (o->phase) {
        case 0:
            if ((--o->timer) <= 0) {
                o->phase++;
                o->speed = 0;
                o->pressed = 0;
            }
            break;
        case 1:
            stage_hazard_spinner_sound(o);
            o->speed += 9;
            o->angle += o->speed;
            if (o->speed >= 455) {
                o->phase++;
                o->timer = 60;
            }
            break;
        case 2:
            stage_hazard_spinner_sound(o);
            o->angle += o->speed;
            if ((--o->timer) > 0)
                return;
            o->phase++;
            if ((stage_control.subphase == 3) && (stage_control.timer <= 0))
                o->choice = 4;
            else
                o->choice =
                    stage_hazard_spinner_choices[rand() % stage_hazard_spinner_choice_count];
            o->angle &= 0xffff;
            o->angle -= 0x20000;
            break;
        case 3:
            stage_hazard_spinner_sound(o);
            o->angle += o->speed;
            if (o->angle > (stage_hazard_spinner_stop_angles[o->choice] - 11150)) {
                o->angle = stage_hazard_spinner_stop_angles[o->choice] - 11150;
                o->phase++;
            }
            break;
        case 4:
            stage_hazard_spinner_sound(o);
            o->speed -= 9;
            o->angle += o->speed;
            if (o->speed > 0)
                return;
            o->timer = 60;
            audio_send_indexed_command_pair(87, &o->position);
            o->phase++;
            break;
        case 5:
            if ((--o->timer) <= 0)
                o->phase++;
            break;
        case 6:
            switch (o->choice) {
            case 2: {
                int *cursor;
                int *delays;
                int count, j;
                index = rand() % stage_hazard_spinner_pair_count;
                j = 0;
                count = 2;
                cursor = stage_hazard_spinner_column_pairs[index];
                delays = stage_hazard_spinner_debris_delays;
                if (0U)
                    o->choice = index;

                for (; j < count; ++j) {
                    index = *cursor++;
                    if (index >= 0)
                        effect_spawn_debris_burst_emitter(
                            &stage_hazard_spinner_debris_points[index], delays[index]);
                    continue;
                }
                while (0U) {
                    o->angle = count;
                }
                if (0U)
                    o->angle = 0;
                break;
            }
            case 1:
                index = rand();
                index %= stage_hazard_spinner_pattern_count;
                for (i = 0, pattern = stage_hazard_spinner_patterns[index]; i < 4; i++) {
                    index = pattern[i];
                    if (index >= 0)
                        rising_stage_hazard_column_spawn(&stage_hazard_spinner_column_points[index],
                                                         stage_hazard_spinner_column_kinds[index],
                                                         i);
                }
                break;
            case 3: {
                int row;
                row = rand();
                if (0U)
                    o->timer = row;
                row %= stage_hazard_spinner_pattern_count;
                for (i = 0; i < 4; i++) {
                    index = stage_hazard_spinner_patterns[row][i];
                    if (index >= 0)
                        stage_spawn_slot_offset_effect(&stage_hazard_spinner_column_points[index],
                                                       i);
                }
                break;
            }
            case 4:
                goto finish;
            default:
                return;
            }
            o->phase = 0;
            o->timer = 180;
            return;
        finish:
            if (0U)
                o->phase = 2;
            o->phase = 7;
            break;
        case 7:
            break;
        }
    }
}
