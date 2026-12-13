/* @unit 0c153178-0c1535b0 @fill 00 -extra=a=400 */
#include "ps2_math.h"
/* Player HUD objects and their animation state machines. */
#define B(p, o) (*(signed char *)((char *)(p) + (o)))
#define H(p, o) (*(short *)((char *)(p) + (o)))
#define U(p, o) (*(unsigned short *)((char *)(p) + (o)))
#define W(p, o) (*(int *)((char *)(p) + (o)))
#define F(p, o) (*(float *)((char *)(p) + (o)))
#define P(p, o) (*(char **)((char *)(p) + (o)))
extern char *object_create_with_initializer(int, int, int);
extern void object_destroy_and_unlink(char *);
extern int model_bank_bind_single_part(char *, int, int, int);
extern int model_bank_bind_part_origin(char *, int, int, int);
extern int round_stage_selection_enabled(void);
extern float math_sin_angle16(int);
extern float math_cos_angle16(int);
void hud_tick_portrait_name_animation(char *);
void hud_tick_health_bar_trails(char *);
void hud_score_stone_panel_update(char *);

/* manual: initialize a HUD sprite before its caller places it. */
char *init_hud_sprite(char *e, int offset, int index, int group, int flags, int active);

/* manual: move the score label, eight digits and colored panel together. */
void move_score_panel(char *e, float dy);

/* manual: reset the two-stone pulse and its sixty-frame timer. */
void reset_stone_pulse(char *e);

/* manual: set all three sprite scale components. */
void uniform_scale(char *m, float s);

/* manual: initialize a player-linked billboard and its relative position. */
char *init_billboard(char *e, int offset, int index, int active, float dx);

/* manual: select the four player colors for the aura. */
void player_effect_color(char *m, int color);

/* manual: pulse each aura color channel using separate sine calls. */
void pulse_effect_color(char *m, char *e, int color);

/* manual: interpolate a table-driven scale envelope and fade a radial effect. */
typedef struct {
    signed char visible;
} DisplayPart;
typedef struct {
    char pad0[2];
    signed char kind;
    char pad03[17];
    signed char state, phase;
    char pad16[6];
    short timer, limit;
    char pad20[8];
    Vec3 position;
    int pitch, heading, roll;
    Vec3 scale, step;
    char pad58[80];
    signed char visible;
    char pada9[3];
    unsigned short flags;
    char padae[6];
    float red, green, blue;
    char padc0[4];
    DisplayPart *part;
} Envelope;
extern int hud_radial_envelope_frames[2][6];
extern Vec3 hud_radial_envelope_scales[2][6];
extern int hud_radial_envelope_fade_frames[2][2];
void hud_tick_radial_scale_envelope(Envelope *e)
{

    switch (e->state) {
    case 0:
        ++e->state;
        e->visible = 0;
        e->part->visible = 1;
        e->timer = hud_radial_envelope_frames[e->kind][e->phase];
        e->limit = 0;
        e->flags |= 512;
        e->red = 1.0f;
        e->green = 1.0f;
        e->blue = 1.0f;
        e->scale = hud_radial_envelope_scales[e->kind][e->phase];
        e->step.x = e->step.y = e->step.z = 0.0f;
        if (e->kind == 0) {
            e->position.x += math_sin_angle16(e->heading) * 100.0f;
            e->position.z += math_cos_angle16(e->heading) * 100.0f;
        } else {
            e->position.x += math_sin_angle16(e->heading) * 90.0f;
            e->position.z += math_cos_angle16(e->heading) * 90.0f;
        }
        /* fall through */
    case 1:
        if (++e->timer >= hud_radial_envelope_frames[e->kind][e->phase]) {
            ++e->phase;
            e->step.x = (hud_radial_envelope_scales[e->kind][e->phase].x -
                         hud_radial_envelope_scales[e->kind][e->phase - 1].x) /
                        (float)(hud_radial_envelope_frames[e->kind][e->phase] -
                                hud_radial_envelope_frames[e->kind][e->phase - 1]);
            e->step.y = (hud_radial_envelope_scales[e->kind][e->phase].y -
                         hud_radial_envelope_scales[e->kind][e->phase - 1].y) /
                        (float)(hud_radial_envelope_frames[e->kind][e->phase] -
                                hud_radial_envelope_frames[e->kind][e->phase - 1]);
            e->step.z = (hud_radial_envelope_scales[e->kind][e->phase].z -
                         hud_radial_envelope_scales[e->kind][e->phase - 1].z) /
                        (float)(hud_radial_envelope_frames[e->kind][e->phase] -
                                hud_radial_envelope_frames[e->kind][e->phase - 1]);
        }
        e->scale.x += e->step.x;
        e->scale.y += e->step.y;
        e->scale.z += e->step.z;
        if (!(e->scale.x > 0.0f))
            e->scale.x = 0.0f;
        if (!(e->scale.y > 0.0f))
            e->scale.y = 0.0f;
        if (!(e->scale.z > 0.0f))
            e->scale.z = 0.0f;
        if (e->timer >= hud_radial_envelope_fade_frames[e->kind][0]) {
            e->flags |= 512;
            e->red -= !e->kind ? 0.05f : 0.02f;
            e->green -= !e->kind ? 0.05f : 0.02f;
            e->blue -= !e->kind ? 0.05f : 0.02f;
            if (!(e->red > 0.0f)) {
                e->red = 0.0f;
                e->green = 0.0f;
                e->blue = 0.0f;
            }
        }
        switch (e->phase) {
        case 0:
            break;
        case 1:
            e->visible = 1;
        case 2:
        case 3:
            if (e->kind) {
                e->position.x -= math_sin_angle16(e->heading) * 1.0f;
                e->position.z -= math_cos_angle16(e->heading) * 1.0f;
            }
            break;
        default:
            e->visible = 0;
            ++e->state;
            break;
        }
        break;
    default:
        object_destroy_and_unlink((char *)e);
        break;
    }
}

/* manual: rebuild the player aura, respawn countdown and orbiting stone billboards. */
void player_hud_marker_tick(char *e);

/* manual: twelve phases animate the portrait, name and health warning objects. */
void hud_tick_portrait_name_animation(char *e);

/* manual: allocate the five portrait/name HUD sprites and install their updater. */
void hud_spawn_player_portrait_health_bar(int player, int slot);

/* manual: maintain delayed damage/healing trails and the health-change highlight. */
void hud_tick_health_bar_trails(char *e);

/* manual: allocate six health-bar layers, selecting the player's color variant. */
void hud_spawn_player_model_layers(int player, int slot);

/* manual: score digit suppression, stone flashes and the Power Change HUD sequence. */
void hud_score_stone_panel_update(char *e);

/* manual: create the score digits, stone indicators and colored player panel. */
void hud_spawn_player_status_panel(int player, int slot);
