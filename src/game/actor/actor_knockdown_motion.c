/* @unit 0c0ab4b4-0c0ab85c @fill 00 */
#include "ps2_object.h"
#include "ps2_render.h"
#include "ps2_camera.h"
/* Knock-down: start the knock-down animation and push back, fly and land into a bounce or a slide, slide to a stop
   and stand up; actor_knockdown_phase_dispatch dispatches the phase. */
#define B(p, o) (*(signed char *)((char *)(p) + (o)))
#define S(p, o) (*(short *)((char *)(p) + (o)))
#define US(p, o) (*(unsigned short *)((char *)(p) + (o)))
#define I(p, o) (*(int *)((char *)(p) + (o)))
#define F(p, o) (*(float *)((char *)(p) + (o)))
#define P(p, o) (*(char **)((char *)(p) + (o)))

#define PARTNER(e) P(e, 0x3770)
extern float stage_fall_out_y;
extern unsigned int game_frame_counter;
extern char player_table_node12[];
extern CameraHeading player_camera_headings[];
#define GROUND_Y stage_fall_out_y
#define FRAME_COUNT game_frame_counter
#define PLAYER_OBJ(n) (*(char **)(player_table_node12 + (n)*0x3938))
#define PLAYER_ANGLE(n) (*(int *)(player_camera_headings + (n)*760))

#define RESET_NODES(e)                           \
    {                                            \
        char *a = P(e, 0x11c), *b = P(e, 0x118); \
        F(a, 0xa0) = 1.0f;                       \
        F(a, 0x9c) = 1.0f;                       \
        F(b, 0xa0) = 1.0f;                       \
        F(b, 0x9c) = 1.0f;                       \
        a = P(e, 0x11c);                         \
        b = P(e, 0x118);                         \
        F(a, 0x98) = 1.0f;                       \
        F(b, 0x98) = 1.0f;                       \
        F(a, 0x94) = 1.0f;                       \
        F(b, 0x94) = 1.0f;                       \
    }

/* Both nodes' 0x98/0x94 scale to v (0x118 first). */
#define SET_SCALE(e, v)             \
    {                               \
        F(P(e, 0x118), 0x98) = (v); \
        F(P(e, 0x118), 0x94) = (v); \
        F(P(e, 0x11c), 0x98) = (v); \
        F(P(e, 0x11c), 0x94) = (v); \
    }

extern void smoke_puff_spawn_colored_single(int, char *);
extern void effect_anchor_beam_spawn(char *, int);
extern int actor_snap_floor_height_ahead(char *);
extern void vector3_add_in_place(char *, char *);
extern unsigned char anim_channels_update_playback(char *);
extern int actor_landing_check(char *, int, int);
extern void actor_set_animation_pair(char *, int, int, int, int, int, int);

extern void actor_turn_toward_goal_point(char *, int);
extern void actor_push_along_heading(char *, int, float);
extern void actor_return_to_neutral(char *);
extern float math_sin_angle16(int);
extern float math_cos_angle16(int);

struct actor_models {
    char pad[0x118];
    ModelBlend *model[2];
};
/* The state-machine caller treats this routine as a procedure. */
void actor_model_phase_init(char *a4)
{
    int t12;
    if (anim_channels_update_playback(a4) != 0) {
        float u13;
        actor_set_animation_pair(a4, *((signed char *)(a4 + 0x1)), 0x2, 0x8,
                                 *((signed char *)(a4 + 0x1)), 0x2, 0x8);
        ((struct actor_models *)a4)->model[0]->blend9c =
            (((struct actor_models *)a4)->model[0]->blenda0 =
                 (((struct actor_models *)a4)->model[1]->blend9c =
                      (((struct actor_models *)a4)->model[1]->blenda0 = 1.0f)));
        ((struct actor_models *)a4)->model[0]->blend94 =
            (((struct actor_models *)a4)->model[1]->blend94 =
                 (((struct actor_models *)a4)->model[0]->blend98 =
                      (((struct actor_models *)a4)->model[1]->blend98 = 1.0f)));
        *((unsigned char *)(a4 + 0x446)) = 0x1;
        *((unsigned char *)(a4 + 0x447)) = 0x1;
        *((unsigned int *)(a4 + 0x38)) = (unsigned short)((*((int *)(a4 + 0x38))) + 0x8000);
        actor_turn_toward_goal_point(a4, 0x4000);
        if ((*((signed char *)(a4 + 0x2))) != 4) {
            t12 = 0x2C;
            u13 = 30.0f;
        } else {
            t12 = 0x54;
            u13 = 15.0f;
        }
        actor_push_along_heading(a4, t12, u13);
        ((ObjectHead *)a4)->velocity.y = 0.0f;
        ((ObjectHead *)a4)->acceleration.y = 0.0f;
        *((unsigned char *)(a4 + 0x3747)) = 0x4;
        ((ObjectHead *)a4)->subphase++;
    }
}

struct node_pair {
    ModelBlend *node0, *node1;
};
struct actor {
    char pad0;
    signed char player;
    char pad2[0x13];
    signed char phase;
    char pad16[6];
    short timer, duration;
    char pad20[8];
    Vec3 position;
    int pitch, heading, spin;
    char pad40[12];
    Vec3 velocity, acceleration;
    char pad64[0xb4];
    struct node_pair nodes;
};

void actor_update_knockdown_motion(char *e)
{
    struct actor *a = (struct actor *)e;
    if (!(FRAME_COUNT & 3))
        smoke_puff_spawn_colored_single(a->player, (char *)&a->position);
    actor_snap_floor_height_ahead((char *)a);
    vector3_add_in_place((char *)&a->position, (char *)&a->velocity);
    vector3_add_in_place((char *)&a->velocity, (char *)&a->acceleration);
    if (!(anim_channels_update_playback((char *)a) || --a->timer == 0))
        return;
    if (actor_landing_check((char *)a, 0, 0)) {
        actor_set_animation_pair((char *)a, a->player, 2, 9, a->player, 2, 9);
        {
            float scale = 5.0f;
            ModelBlend *n = a->nodes.node0;
            n->blend98 = scale;
            n->blend94 = scale;
            n = a->nodes.node1;
            n->blend98 = scale;
            n->blend94 = scale;
        }
        a->velocity.x *= 0.5f;
        a->velocity.z *= 0.5f;
        ++a->phase;
    } else {
        register ModelBlend *n1;
        struct node_pair *nodes, *more_nodes;
        actor_set_animation_pair((char *)a, a->player, 2, 9, a->player, 2, 9);
        nodes = &a->nodes;
        a->timer = 120;
        a->duration = 20;
        a->acceleration.x = -(a->velocity.x / 20.0f);
        a->acceleration.z = -(a->velocity.z / 20.0f);
        a->velocity.y = -3.5f;
        a->acceleration.y = -2.0f;
        n1 = nodes->node1;
        nodes->node0->blend9c = nodes->node0->blenda0 = n1->blend9c = n1->blenda0 = 1.0f;
        more_nodes = &a->nodes;
        {
            ModelBlend *left = more_nodes->node0;
            left->blend94 = more_nodes->node1->blend94 = left->blend98 =
                more_nodes->node1->blend98 = 1.0f;
        }
        a->phase = 3;
    }
}

void actor_knockdown_bounce_tick(char *e)
{
    vector3_add_in_place(e + 0x28, e + 0x4c);
    if (anim_channels_update_playback(e))
        actor_return_to_neutral(e);
}

void actor_knockdown_slide_tick(struct actor *a)
{

    if (actor_landing_check((char *)a, 0, 0) || --a->timer == 0) {
        float scale;

        actor_set_animation_pair((char *)a, a->player, 2, 16, a->player, 2, 16);
        scale = 5.0f;
        {
            ModelBlend *n = a->nodes.node0;
            n->blend98 = scale;
            n->blend94 = scale;
            n = a->nodes.node1;
            n->blend98 = scale;
            n->blend94 = scale;
        }
        a->velocity.y = 0.0f;
        a->velocity.x = math_sin_angle16(a->heading) * scale;
        a->velocity.z = math_cos_angle16(a->heading) * scale;
        a->phase = 2;
        return;
    }
    if (a->duration) {
        --a->duration;
    } else {
        a->acceleration.z = 0.0f;
        a->acceleration.x = 0.0f;
        a->velocity.z = 0.0f;
        a->velocity.x = 0.0f;
    }
    vector3_add_in_place((char *)&a->position, (char *)&a->velocity);
    vector3_add_in_place((char *)&a->velocity, (char *)&a->acceleration);
    anim_channels_update_playback((char *)a);
}

void actor_knockdown_phase_dispatch(char *e)
{
    switch (((struct actor *)e)->phase) {
    case 0:
        actor_model_phase_init(e);
        break;
    case 1:
        actor_update_knockdown_motion(e);
        break;
    case 2:
        actor_knockdown_bounce_tick(e);
        break;
    case 3:
        actor_knockdown_slide_tick((struct actor *)e);
        break;
    }
}
