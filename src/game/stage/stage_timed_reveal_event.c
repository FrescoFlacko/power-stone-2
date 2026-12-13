/* @unit 0c0ede50-0c0ee318 @fill 00 -extra=a=400 */
#include "ps2_math.h"
#include "ps2_actor.h"
#define B(p, o) (*(signed char *)((char *)(p) + (o)))
#define H(p, o) (*(short *)((char *)(p) + (o)))
#define W(p, o) (*(int *)((char *)(p) + (o)))
#define F(p, o) (*(float *)((char *)(p) + (o)))
#define P(p, o) (*(char **)((char *)(p) + (o)))
#define BYTE(p, o) (*(signed char *)((char *)(p) + (o)))
#define HALF(p, o) (*(short *)((char *)(p) + (o)))
#define WORD(p, o) (*(int *)((char *)(p) + (o)))
#define REAL(p, o) (*(float *)((char *)(p) + (o)))
#define PTR(p, o) (*(char **)((char *)(p) + (o)))
typedef struct {
    char pad[120];
    int frame_x, frame_y, phase_offset;
} Node;
typedef struct {
    char pad[16];
    void *source;
    signed char state, secondary, tertiary, pad23[4], source_id;
    short timer, frame, pulse;
    char pad34[6];
    float position[3];
    char pad52[112];
    int source_value;
    signed char visible;
    char pad169[3];
    unsigned short flags;
    char pad174[6];
    float x_scale, y_scale, z_scale;
    int node_count;
    Node *nodes[25];
    char pad296[2];
    short reset_flags;
    char pad300[5], flag305, pad306[4], flag310;
} Object;
typedef struct {
    int x, y, unused;
} FramePair;
extern FramePair stage_tertiary_event_poses[][6];
extern int stage_timed_reveal_phase_offsets[];
extern char stage_debris_arc_puff_color[];
extern int rand(void);
extern float math_cos_angle16(int), math_sin_angle16(int);
extern void smoke_puff_spawn_rgb_with_accel(Vec3 *, Vec3 *, Vec3 *, void *, float, int);
extern GamePlayer player_table[4];
extern float math_sin_angle16(int);
extern void audio_send_indexed_command_pair(int, void *);
void actor_begin_tertiary_phase(Object *p);
void stage_spawn_random_debris_arc(void);
int actor_can_target_non_invulnerable(GamePlayer *actor);
void stage_tertiary_event_tick(Object *e);
void stage_timed_reveal_tick(Object *e);

void actor_begin_tertiary_phase(Object *p)
{
    switch (p->tertiary) {
    case 0:
        p->tertiary++;
        break;
    }
}
void stage_spawn_random_debris_arc(void)
{
    int angle;
    float radius;
    Vec3 position, velocity, acceleration;
    angle = (int)(((float)(rand() % 90) * 65536.0f) / 360.0f) + 8192;
    radius = 100.0f + (float)(rand() % 12) * 100.0f;
    position.x = -500.0f + radius * math_sin_angle16(angle);
    position.z = 40.0f + radius * math_cos_angle16(angle);
    position.y = 8100.0f;
    velocity.x = math_sin_angle16(angle) * 10.0f;
    velocity.z = math_cos_angle16(angle) * 10.0f;
    velocity.y = 0.0f;
    acceleration.x = math_sin_angle16(angle) * 1.0f;
    acceleration.z = math_cos_angle16(angle) * 1.0f;
    acceleration.y = 0.0f;
    smoke_puff_spawn_rgb_with_accel(&position, &velocity, &acceleration,
                                    (void *)stage_debris_arc_puff_color, 2.0f, 60);
}
int actor_can_target_non_invulnerable(GamePlayer *actor)
{
    int action = actor->action;
    if (action == 11 || (action == 34 && ((GamePlayer *)actor->partner) &&
                         ((GamePlayer *)actor->partner)->action == 11))
        return 0;
    return 1;
}
void stage_tertiary_event_tick(Object *e)
{
    int i;
    FramePair(*poses)[6] = stage_tertiary_event_poses;
    void audio_send_indexed_command_pair(int, void *);

    switch (e->tertiary) {
    case 0:
        e->tertiary++;
        e->timer = 300;
        e->frame = 0;
        e->pulse = 0;
        /* fall through */
    case 1:
        if (--e->timer == 0)
            e->tertiary++;
        if (--e->pulse <= 0) {
            e->pulse = 60;
            audio_send_indexed_command_pair(87, e->position);
        }
        for (i = 0; i < e->node_count; ++i) {
            Node *node = e->nodes[i];
            FramePair *frames = poses[i];
            node->frame_x = frames[e->frame % 6].x;
            node->frame_y = frames[e->frame % 6].y;
        }
        if (e->frame % 10 == 0) {
            i = 4;
            do {
                stage_spawn_random_debris_arc();
            } while (--i != 0);
        }
        for (i = 0; i < 4; ++i) {
            if (actor_can_target_non_invulnerable(&player_table[i]))
                player_table[i].position.x += 7.0f;
        }
        e->frame++;
        break;
    default:
        e->reset_flags = 0;
        e->flag305 = 0;
        e->flag310 = 0;
        for (i = 0; i < e->node_count; ++i) {
            Node *node = e->nodes[i];
            FramePair *frames = poses[i];
            node->frame_x = frames[0].x;
            node->frame_y = frames[0].y;
        }
        e->secondary = 0;
        e->tertiary = 0;
        break;
    }
    e->x_scale = e->y_scale = e->z_scale = 1.0f;
}

typedef struct {
    char pad[100];
    char matrix[64];
} LinkedRoot;
typedef struct {
    char pad[0x41c];
    LinkedRoot *roots[36];
} StageController;
extern StageController stage_control;
typedef struct {
    char pad[21];
    signed char phase;
} PhaseSource;
void stage_timed_reveal_tick(Object *e)
{
    int i;
    switch (e->state) {
    case 0: {
        switch (e->secondary) {
        case 0:
            e->secondary++;
            e->visible = 1;
            if (e->source_id >= 0) {
                e->source_value = (int)stage_control.roots[35]->matrix;
                e->source = stage_control.roots[35];
            }
            for (i = 0; i < e->node_count; ++i) {
                Node *node = e->nodes[i];
                node->phase_offset = stage_timed_reveal_phase_offsets[i];
            }
            e->flags |= 512;
            e->x_scale = e->y_scale = e->z_scale = 0.0f;
            e->timer = 840;
            /* fall through */
        case 1:
            if (--e->timer <= 0) {
                e->secondary++;
                e->timer = 60;
            }
            break;
        case 2:
            if (--e->timer <= 0) {
                e->secondary++;
                e->timer = 60;
            }
            e->z_scale += 0.01666666753590107f;
            if (!(1.0f > e->z_scale))
                e->z_scale = 1.0f;
            e->x_scale = e->y_scale = e->z_scale;
            for (i = 0; i < e->node_count; ++i) {
                Node *node = e->nodes[i];
                node->phase_offset -= stage_timed_reveal_phase_offsets[i] / 60;
            }
            break;
        default:
            e->state++;
            e->secondary = 0;
            e->timer = 360;
            break;
        }
        break;
    }
    case 1:
        switch (e->secondary) {
        case 1:
            stage_tertiary_event_tick(e);
            break;
        case 0:
        default:
            actor_begin_tertiary_phase(e);
            switch (((const PhaseSource *)e->source)->phase) {
            case 4:
            case 5:
            case 6:
            case 8:
            case 9:
            case 99:
                break;
            case 7:
                e->secondary = 1;
                e->tertiary = 0;
                break;
            }
            break;
        }
        break;
    }
}
