/* @unit 0c0ea80c-0c0eab4c @fill 00 */
#include "ps2_math.h"
typedef struct {
    char pad[100];
    Vec3 link_position;
} Anchor;
typedef struct {
    char pad0[21];
    signed char phase;
    char pad22[0x41c - 22];
    Anchor *anchors[4];
    int object_id;
} StageController;
typedef struct {
    char pad0[20];
    signed char phase, subphase;
    char pad22[5];
    signed char owner;
    short timer, hit_count, shake_timer, shake_phase;
    char pad36[4];
    Vec3 position;
    char pad52[0xa4 - 52];
    Vec3 *link;
    signed char visible;
    char pad169[3];
    short flags;
    char pad174[300 - 174];
    short priority;
    char pad302[4];
    signed char hit;
    char pad307[352 - 307];
    float health;
} Object;
extern StageController stage_control;
extern int common_model_bank;
extern void round_request_push(Object *, Vec3);
extern void audio_send_indexed_command_pair(int, Vec3 *);
extern void stage_spawn_debris_piece(Vec3 *, int);
extern int model_bank_bind_object_parts(Object *, int, int);
extern void object_destroy_and_unlink(Object *);

#define SHAKE_ON_HIT(strength)                                  \
    if (object->hit) {                                          \
        object->hit = 0;                                        \
        ++object->hit_count;                                    \
        object->shake_timer = 30;                               \
        object->shake_phase = 0;                                \
        audio_send_indexed_command_pair(83, &object->position); \
    }                                                           \
    if (object->shake_timer) {                                  \
        --object->shake_timer;                                  \
        if (object->shake_phase == 0)                           \
            object->position.x += (strength);                   \
        else if (object->shake_phase == 2)                      \
            object->position.x -= (strength);                   \
        else if (object->shake_phase == 4)                      \
            object->position.y += (strength);                   \
        else if (object->shake_phase == 6)                      \
            object->position.y -= (strength);                   \
        ++object->shake_phase;                                  \
        object->shake_phase &= 7;                               \
    }

void stage_fountain_damage_tick(Object *object)
{
    switch (object->phase) {
    case 0:
        ++object->phase;
        object->visible = 1;
        object->flags = 1;
        if (object->owner >= 0) {
            object->link = &stage_control.anchors[object->owner]->link_position;
        }
        object->health = 400.0f;
        object->timer = 60;
        object->priority = -17;
        /* fall through */
    case 1:
        round_request_push(object, object->position);
        switch (object->subphase) {
        case 0:
            SHAKE_ON_HIT(2.0f)
            if (object->hit_count >= 3) {
                ++object->subphase;
                model_bank_bind_object_parts(object, 21, common_model_bank);
            }
            break;
        case 1:
            SHAKE_ON_HIT(4.0f)
            if (object->hit_count >= 6) {
                ++object->subphase;
                model_bank_bind_object_parts(object, 54, common_model_bank);
            }
            break;
        case 2:
            SHAKE_ON_HIT(8.0f)
            if (object->hit_count >= 9)
                ++object->subphase;
            break;
        default:
            ++object->phase;
            object->visible = 0;
            stage_spawn_debris_piece(&object->position, 0);
            stage_spawn_debris_piece(&object->position, 1);
            stage_spawn_debris_piece(&object->position, 2);
            stage_spawn_debris_piece(&object->position, 3);
            stage_spawn_debris_piece(&object->position, 4);
            stage_spawn_debris_piece(&object->position, 5);
            stage_spawn_debris_piece(&object->position, 6);
            stage_spawn_debris_piece(&object->position, 7);
            audio_send_indexed_command_pair(66, &object->position);
            break;
        }
        if (stage_control.phase >= 8 && stage_control.phase <= 14)
            object->phase = 99;
        break;
    default:
        stage_control.object_id = 0;
        object_destroy_and_unlink(object);
        break;
    }
}
