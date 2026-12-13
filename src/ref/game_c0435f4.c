/* Effect tasks and player-selection render objects. */
#define B(p,o) (*(signed char *)((char *)(p)+(o)))
#define U(p,o) (*(unsigned char *)((char *)(p)+(o)))
#define W(p,o) (*(short *)((char *)(p)+(o)))
#define L(p,o) (*(int *)((char *)(p)+(o)))
#define F(p,o) (*(float *)((char *)(p)+(o)))
#define P(p,o) (*(char **)((char *)(p)+(o)))
#define V(p,o) (*(Vec3 *)((char *)(p)+(o)))
typedef struct { float x,y,z; } Vec3;
extern int model_bank_get_part_count(int, int);
extern char *object_create_with_initializer(int, int, int);
extern int model_bank_bind_single_part(char *, int, int, int);
extern int model_bank_bind_object_parts(char *, int, int);
extern void object_destroy_and_unlink(char *);
extern float math_sin_angle16(int);
extern float math_cos_angle16(int);
extern int math_atan_angle16(float);
extern int mesh_stream_begin_edit(char *, char *);
extern int mesh_stream_next_record(void);
extern int mesh_stream_read_first_vector(Vec3 *);
extern int mesh_stream_write_first_vector(Vec3 *);
extern void mesh_shift_uv_with_wrap(char *, char *);
extern void audio_play_player_sound(int, int);
extern int rand(void);
void select_pedestal_wave_update(char *);

/* manual: initialize the rising object, then bob it until the global transition. */
extern void select_pedestal_emblem_update(char *e);

/* manual: create three child tasks and cycle four animation records every eight ticks. */
extern void select_pedestal_controller_update(char *e);

/* manual: selection visibility, entrance/exit timers, and a player-presence pulse. */
/* manual: use typed object fields at the original offsets. */
extern void select_portrait_frame_update(char *e);

/* manual: animate the selected character and its secondary render object through nine phases. */
/* manual: use typed object fields at the original offsets. */
extern void select_portrait_card_update(char *e);

/* manual: allocate a three-part display and choose its last part from the active-player mask. */
extern void select_mode_banner_spawn(int value);

/* manual: cache model vertices, then oscillate their heights using the cached radial coordinates. */

/* manual: map a player slot through its current character id to the selection task. */
static char *selection_target(char *e)
{
    return P(0x0c40dc64,4*B(0x0c532498+14648*B(e,2),2));
}

/* manual: preserve the original order of transform copies and pointer reloads. */
static void copy_selection(char *e, int count)
{
    V(e,40)=V(selection_target(e),40);
    if (count>1) V(e,52)=V(selection_target(e),52);
    if (count>2) V(P(e,196),108)=V(P(selection_target(e),196),108);
    if (count>3) V(P(e,196),120)=V(P(selection_target(e),196),120);
}

/* manual: follow the selected character's transforms and animate its confirmation marker. */
extern void select_portrait_follow_states(char *e);

/* manual: apply directional character-table links and maintain the selection's confirm counters. */
extern void selection_player_pick_cursor_update(int player);
