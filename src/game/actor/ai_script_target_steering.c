/* @unit 0c0bb70c-0c0c1784 @fill 00 -extra=a=400 */
#include "ps2_item.h"
#include "ps2_object.h"
#include "ps2_item_tables.h"
#include "ps2_math.h"
#include "ps2_camera.h"
#include "ps2_main_state.h"
#include "ps2_actor.h"
/* Section-local types carry a _sN suffix; calls across sections use K&R declarations. */
int actor_get_cached_target_heading();
int actor_heading_direction_mask();
int actor_predict_target_heading();
extern signed char actor_variant_hit_window_open();
void ai_decide_reaction();
void *ai_find_actor_targeting_self();
void *ai_find_nearest_active_actor();
void ai_run_script();
void ai_substate_clear();
int ai_target_entity_planar_distance();
extern float collision_upper_extent();
extern int math_atan_angle16(float);
extern float math_signed_sqrt(float);
extern void *memset();
int player_airborne_opponent_mask();
extern int rand();
/* ---- section 1: 00_actor_target_heading.c ---- */
extern short ai_heading_direction_masks[];
typedef struct {
    signed char kind;
    char reserved1[3];
    void (*callback)(void);
    char reserved8[32];
    float x, y, z;
    char reserved52[24];
    float speed_x;
    char reserved80[4];
    float speed_z;
    char reserved88[80];
    signed char visible;
    char reserved169[0x3714 - 169];
    signed char active;
} Target_s1;

typedef struct {
    char reserved[108];
    float x, y, z;
    Target_s1 *target;
    char tail[488];
} TargetRecord_s1;

typedef CameraHeading HeadingRecord_s1;

extern unsigned char ai_current_player;
extern TargetRecord_s1 ai_player_records[];
extern HeadingRecord_s1 player_camera_headings[];

#define CURRENT_RECORD_s1 ai_player_records[(unsigned short)ai_current_player]

int actor_heading_direction_mask(angle)
int angle;
{
    angle =
        (unsigned short)(angle - player_camera_headings[(unsigned short)ai_current_player].angle +
                         0xd000);
    angle /= 8192;
    angle &= 7;
    return (ai_heading_direction_masks)[(unsigned char)angle];
}

int actor_predict_target_heading(self)
Target_s1 *self;
{
    float dx, dz;
    int angle;

    if (CURRENT_RECORD_s1.target) {
        if (CURRENT_RECORD_s1.target->kind == 0) {
            if (CURRENT_RECORD_s1.target->active) {
                if (math_signed_sqrt((CURRENT_RECORD_s1.target->x - self->x) *
                                         (CURRENT_RECORD_s1.target->x - self->x) +
                                     (CURRENT_RECORD_s1.target->z - self->z) *
                                         (CURRENT_RECORD_s1.target->z - self->z)) > 300.0f) {
                    CURRENT_RECORD_s1.x =
                        CURRENT_RECORD_s1.target->x + 10.0f * CURRENT_RECORD_s1.target->speed_x;
                    CURRENT_RECORD_s1.y = CURRENT_RECORD_s1.target->y;
                    CURRENT_RECORD_s1.z =
                        CURRENT_RECORD_s1.target->z + 10.0f * CURRENT_RECORD_s1.target->speed_z;
                } else {
                    CURRENT_RECORD_s1.x = CURRENT_RECORD_s1.target->x;
                    CURRENT_RECORD_s1.y = CURRENT_RECORD_s1.target->y;
                    CURRENT_RECORD_s1.z = CURRENT_RECORD_s1.target->z;
                }
            }
        } else if (CURRENT_RECORD_s1.target->callback && CURRENT_RECORD_s1.target->visible) {
            CURRENT_RECORD_s1.x = CURRENT_RECORD_s1.target->x;
            CURRENT_RECORD_s1.y = CURRENT_RECORD_s1.target->y;
            CURRENT_RECORD_s1.z = CURRENT_RECORD_s1.target->z;
        }
    }

    {
        TargetRecord_s1 *record = &CURRENT_RECORD_s1;
        dx = record->x - self->x;
        dz = record->z - self->z;
    }
    if (dx == 0.0f)
        dx = 0.000001f;
    angle = math_atan_angle16(-dz / dx);
    if (dx < 0.0f)
        angle += 0x8000;
    angle += 0x4000;
    return (unsigned short)angle;
}

int actor_get_cached_target_heading(self)
Target_s1 *self;
{
    TargetRecord_s1 *record = &CURRENT_RECORD_s1;
    float dx = record->x - self->x;
    float dz = record->z - self->z;
    int angle;
    if (dx == 0.0f)
        dx = 0.000001f;
    angle = math_atan_angle16(-dz / dx);
    if (dx < 0.0f)
        angle += 0x8000;
    angle += 0x4000;
    return (unsigned short)angle;
}
/* ---- section 2: 01_ai_target_distance_and_bearing.c ---- */
typedef struct {
    signed char kind, side, size;
    char pad3[37];
    float x, y, z;
    char pad34[4];
    int heading;
} Entity_s2;


extern AiPlayerRecord ai_player_records_s1[];

extern const short ai_target_size_radii[];

int ai_target_entity_planar_distance(entity)
Entity_s2 *entity;
{
    Entity_s2 *target = ai_player_records_s1[ai_current_player].target;
    float tx = target->x, tz = target->z;
    float ex = entity->x, ez = entity->z;
    float dx = tx - ex, dz = tz - ez;
    int distance = (int)math_signed_sqrt(dx * dx + dz * dz);
    if (!target->kind)
        distance -= ai_target_size_radii[target->size];
    return distance;
}
int ai_target_point_planar_distance(Entity_s2 *entity)
{
    AiPlayerRecord *record = &ai_player_records_s1[ai_current_player];
    float tx = record->tx;
    register float tz = record->tz;
    register float ex = entity->x;
    register float ez = entity->z;
    register float dx;
    register float dz;
    int distance;
    dx = tx;
    dx = dx - ex;
    dz = tz;
    dz = dz - ez;
    distance = (int)math_signed_sqrt(dx * dx + dz * dz);
    return distance;
}

int ai_target_relative_heading(Entity_s2 *entity)
{
    unsigned char index = ai_current_player;
    AiPlayerRecord *record = &ai_player_records_s1[index];
    AiPlayerRecord *at = record;
    Entity_s2 *target = at->target;
    float dx = target->x - entity->x;
    float dz = target->z - entity->z;
    int angle;
    if (dx == 0.0f)
        dx = 0.000001f;
    angle = math_atan_angle16(-dz / dx);
    if (dx < 0.0f)
        angle += 0x8000;
    angle += 0x5000;
    angle -= entity->heading;
    angle += 0x1000;
    return (unsigned short)angle;
}
/* ---- section 3: 02_ai_actor_target_lookup.c ---- */
typedef Vec3 Vec3_s3;
typedef struct Actor_s3 Actor_s3;
struct Actor_s3 {
    char pad00[0x28];
    Vec3_s3 position;
    char pad34[0x134 - 0x34];
    signed char held;
    char pad135[0x160 - 0x135];
    float health;
    char pad164[0x3714 - 0x164];
    signed char active;
    char pad3715[0x3760 - 0x3715];
    Actor_s3 *target;
    char pad3764[0x3938 - 0x3764];
};
extern GamePlayer player_table[];
#define player_table ((Actor_s3 *)player_table) /* this unit's view */

void *ai_find_actor_targeting_self(actor)
Actor_s3 *actor;
{
    int i;
    Actor_s3 *found = 0;
    for (i = 0; i < 4; i++) {
        Actor_s3 *other = &player_table[i];
        if (other != actor && other->active && other->health > 0.0f && other->held &&
            other->target == actor)
            found = other;
    }
    return found;
}
void *ai_find_nearest_active_actor(actor)
Actor_s3 *actor;
{
    int i;
    Actor_s3 *found = 0;
    unsigned short best = 10000;
    for (i = 0; i < 4; i++) {
        Actor_s3 *other = &player_table[i];
        if (other != actor) {
            if (other->active) {
                if (other->health > 0.0f) {
                    float ox = other->position.x, oz = other->position.z;
                    float ax = actor->position.x, az = actor->position.z;
                    float dx = ox - ax, dz = oz - az;
                    if (best > (unsigned short)math_signed_sqrt(dx * dx + dz * dz)) {
                        best = (unsigned short)math_signed_sqrt(dx * dx + dz * dz);
                        found = other;
                    }
                }
            }
        }
    }
    return found;
}
/* ---- section 4: 03_ai_decision_and_round_requests.c ---- */
typedef Vec3 Vec3_s4;

/* Player_s4-table queries, the round request queue, and the per-player AI_s4 decision state. */
typedef struct Node_s4 {
    struct Node_s4 *next;
    ItemObject *owner;
    void *shape;
} Node_s4;
typedef struct Player_s4 {
    signed char tag, index, kind;
    char pad3[0x28 - 3];
    float x, y, z;
    char pad34[0x38 - 0x34];
    int heading;
    char pad3c[0x125 - 0x3c];
    signed char hit;
    char pad126[0x160 - 0x126];
    float health;
    char pad164[0x168 - 0x164];
    float floor_y;
    char pad16c[0x178 - 0x16c];
    float dir_x;
    char pad17c[0x180 - 0x17c];
    float dir_z;
    char pad184[0x404 - 0x184];
    Node_s4 *nodes;
    char pad408[0x42c - 0x408];
    unsigned short pad_next;
    unsigned short pad_buttons;
    unsigned short pad_pressed;
    unsigned short pad_released;
    char pad434[0x3714 - 0x434];
    signed char active, action;
    char pad3716[0x371a - 0x3716];
    signed char airborne;
    char pad371b[0x3720 - 0x371b];
    signed char targeted;
    signed char carrying;
    char pad3722[0x375e - 0x3722];
    signed char on_ledge;
    char pad375f[0x3768 - 0x375f];
    ItemObject *link;
    void *partner;
    char pad3770[0x3938 - 0x3770];
} Player_s4;
typedef struct AiContext_s4 {
    unsigned char state;
    signed char b1, b2, b3;
    unsigned char b4;
    signed char round_phase;
    char pad06[2];
    unsigned short *script;
    short h12;
    char pad0e[2];
    unsigned short h16;
    short h18;
    unsigned short h20;
    char pad16[0x20 - 0x16];
    signed char b32, b33;
    unsigned short link_kind;
    char pad24[0x28 - 0x24];
    unsigned short choice;
    char pad2a[2];
    ItemObject *link;
    char pad30[0x34 - 0x30];
    unsigned short h52;
    short hit_window_seen;
    short grab_seen;
    short guard_seen;
    char pad3c[2];
    unsigned short last_hit;
    unsigned short last_airborne;
    unsigned short last_mask;
    unsigned short last_action;
    unsigned short last_round;
    char pad48[0x4c - 0x48];
    float target_x, target_y, target_z;
    float prev_x, prev_y, prev_z;
    unsigned short idle;
    char pad66[2];
    Player_s4 *nearest;
    float x, y, z;
    void *player;
    unsigned short h124, h126, h128;
    char pad82[2];
    Vec3_s4 saved_pos[20];
    void *saved_player[20];
    unsigned short *saved_script[20];
    unsigned short saved_prio[20];
    unsigned short saved_mask[20];
} AiContext_s4;
extern Player_s4 player_table_s3[4];
extern AiContext_s4 ai_player_records_s3[4];

extern unsigned char ai_current_kind;
extern char player_camera_headings_s3[];

unsigned short player_nearest_opponent_distance(Player_s4 *self)
{
    Player_s4 *p;
    int i;
    unsigned short best = 10000;
    float dz, dx, px, pz, sx, sz;

    for (i = 0; i < 4; i++) {
        p = &player_table_s3[i];
        if (p != self) {
            if (p->active) {
                if (p->health > 0.0f) {
                    px = p->x;
                    pz = p->z;
                    sx = self->x;
                    sz = self->z;
                    dx = px - sx;
                    dz = pz - sz;
                    if (best > (unsigned short)math_signed_sqrt(dx * dx + dz * dz))
                        best = math_signed_sqrt(dx * dx + dz * dz);
                }
            }
        }
    }
    return best;
}

int player_camera_target_distance(Player_s4 *self)
{
    float dz, dx, tx, tz, sx, sz;
    int dist;

    tx = ai_player_records_s3[ai_current_player].target_x;
    tz = ai_player_records_s3[ai_current_player].target_z;
    sx = self->x;
    sz = self->z;
    dx = tx - sx;
    dz = tz - sz;
    dist = math_signed_sqrt(dx * dx + dz * dz);
    return dist;
}

void *player_get_partner(Player_s4 *p)
{
    return p->partner;
}

ItemObject *player_get_active_link(Player_s4 *p)
{
    if (p->link) {
        if (p->link->item_kind != 194)
            return p->link;
    }
    return 0;
}

int player_zero_query_callback_a(void)
{
    return 0;
}

int player_zero_query_callback_b(void)
{
    return 0;
}

int player_zero_query_callback_c(void)
{
    return 0;
}

int player_zero_query_callback_d(void)
{
    return 0;
}

int player_highest_collision_top(Player_s4 *p, float *top, short mask)
{
    float unused_frame
        [8]; /* @unused-frame 32 bytes: ROM untouched stack frame (0 reads/writes); plain C without it differs by 2 words */
    Node_s4 *n;
    void *shape;
    int hit;
    int found;
    float h;

    n = p->nodes;
    found = 0;
    for (; n; n = n->next) {
        shape = n->shape;
        hit = 0;
        if (mask & 16) {
            if ((n->owner && n->owner->mask & mask) || !n->owner)
                hit = 1;
        } else {
            if (n->owner && n->owner->mask & mask)
                hit = 1;
        }
        if (hit) {
            h = collision_upper_extent(shape);
            if (h > *top) {
                found = 1;
                *top = h;
            }
        }
    }
    return found;
}

int player_pad_direction_angle(Player_s4 *p)
{
    int angle;
    int direction = p->pad_buttons & 0x3c00;

    if (direction) {
        if (direction == 0x2000)
            angle = 0x8000;
        else if (direction == 0x2400)
            angle = 0x6000;
        else if (direction == 0x0400)
            angle = 0x4000;
        else if (direction == 0x1400)
            angle = 0x2000;
        else if (direction == 0x1000)
            angle = 0;
        else if (direction == 0x1800)
            angle = 0xe000;
        else if (direction == 0x0800)
            angle = 0xc000;
        else
            angle = 0xa000;
    } else {
        angle = -*(int *)(player_camera_headings_s3 + p->index * 760) + p->heading;
    }
    return angle;
}

void camera_place_behind_player(Player_s4 *p)
{
    ai_player_records_s3[ai_current_player].x = p->x - p->dir_x * 10.0f;
    ai_player_records_s3[ai_current_player].y = p->y;
    ai_player_records_s3[ai_current_player].z = p->z - p->dir_z * 10.0f;
}

int player_airborne_opponent_mask(self)
Player_s4 *self;
{
    Player_s4 *p;
    int i;
    int mask = 0;

    for (i = 0; i < 4; i++) {
        p = &player_table_s3[i];
        if (p != self && p->active && p->health > 0.0f && p->airborne)
            mask |= 1 << i;
    }
    return mask;
}

Player_s4 *player_find_opponent_in_action(Player_s4 *self)
{
    Player_s4 *p;
    int i;
    Player_s4 *found = 0;

    for (i = 0; i < 4; i++) {
        p = &player_table_s3[i];
        if (p != self && p->active && p->health > 0.0f && p->action == 14)
            found = p;
    }
    return found;
}

#define RECORDS_s4 ai_player_records_s3
#define CURRENT_s4 ai_current_player
#define PLAYERS_s4 player_table_s3
#define QUEUE_MAX_s4 32
extern int ai_target_count_s4;
extern void *ai_target_objects_s4[];
extern Vec3_s4 ai_target_points_s4[];
#define QUEUE_COUNT_s4 ai_target_count_s4
#define QUEUE_WHO_s4 ai_target_objects_s4
#define QUEUE_AT_s4 ai_target_points_s4


void round_request_push(void *who, Vec3_s4 at)
{
    int n;
    if ((n = QUEUE_COUNT_s4) < QUEUE_MAX_s4) {
        QUEUE_WHO_s4[n] = who;
        QUEUE_AT_s4[QUEUE_COUNT_s4] = at;
        QUEUE_COUNT_s4++;
    }
}

void round_records_reset(void)
{
    for (CURRENT_s4 = 0; CURRENT_s4 < 4; CURRENT_s4++) {
        memset(&RECORDS_s4[CURRENT_s4], 0, sizeof(AiContext_s4));
        RECORDS_s4[CURRENT_s4].script = 0;
        RECORDS_s4[CURRENT_s4].h12 = 0;
        RECORDS_s4[CURRENT_s4].h16 = 600;
        RECORDS_s4[CURRENT_s4].h124 = 0;
        RECORDS_s4[CURRENT_s4].h18 = 0;
        RECORDS_s4[CURRENT_s4].state = 0;
        RECORDS_s4[CURRENT_s4].b1 = 0;
        RECORDS_s4[CURRENT_s4].b2 = 0;
        RECORDS_s4[CURRENT_s4].b3 = 0;
        RECORDS_s4[CURRENT_s4].b32 = 0;
        RECORDS_s4[CURRENT_s4].b33 = 0;
        RECORDS_s4[CURRENT_s4].b4 = 0;
        RECORDS_s4[CURRENT_s4].h52 = 0;
        RECORDS_s4[CURRENT_s4].h126 = 1;
        RECORDS_s4[CURRENT_s4].h128 = 1;
        RECORDS_s4[CURRENT_s4].player = &PLAYERS_s4[CURRENT_s4];
    }
    QUEUE_COUNT_s4 = 0;
}


extern GameState game_state;
extern short *ai_script_cursor;
extern short ai_script_step_done;
extern const unsigned short ai_close_range_chances[], ai_counter_targeting_chances[],
    ai_hit_window_chances[], ai_grab_react_chances[];
extern const unsigned char *const ai_reaction_choice_tables[];
extern unsigned char **const *const ai_ground_choice_tables[],
    **const *const ai_anti_air_choice_tables[], **const *const ai_airborne_choice_tables[];
extern unsigned short *const *const *const ai_ground_script_tables[],
    *const *const *const ai_anti_air_script_tables[],
        *const *const *const ai_airborne_script_tables[];
extern void (*const ai_script_opcode_handlers[])(Player_s4 *);

#define AI_s4 ai_player_records_s3[ai_current_player]
#define WORLD_s4 game_state


void ai_player_tick(Player_s4 *actor)
{
    actor->pad_buttons = actor->pad_next;
    actor->pad_next = 0;
    ai_current_player = actor->index;
    ai_current_kind = actor->kind;
    ai_decide_reaction(actor);
    ai_run_script(actor);
    actor->pad_pressed = actor->pad_next & ~actor->pad_buttons;
    actor->pad_released = ~actor->pad_next & actor->pad_buttons;
}

void round_request_queue_clear(void)
{
    QUEUE_COUNT_s4 = 0;
}

void ai_context_push(void)
{
    AI_s4.saved_script[AI_s4.h124] = AI_s4.script;
    AI_s4.saved_player[AI_s4.h124] = AI_s4.player;
    AI_s4.saved_pos[AI_s4.h124].x = AI_s4.x;
    AI_s4.saved_pos[AI_s4.h124].y = AI_s4.y;
    AI_s4.saved_pos[AI_s4.h124].z = AI_s4.z;
    AI_s4.saved_mask[AI_s4.h124] = AI_s4.h128;
    AI_s4.saved_prio[AI_s4.h124] = AI_s4.h126;
    AI_s4.h124++;
}

void round_request_empty_hook(void)
{
}

void ai_substate_clear(void)
{
    AI_s4.state = 0;
    AI_s4.b1 = 0;
    AI_s4.b2 = 0;
    AI_s4.b3 = 0;
}

void ai_pick_weighted_script(Player_s4 *actor, unsigned char category, unsigned char kind)
{
    unsigned char **const *table;
    unsigned short *const *const *scripts;
    unsigned char *p;
    unsigned char n, i, j;
    unsigned char choice;

    if (!actor->airborne) {
        if (!player_airborne_opponent_mask(actor))
            table = ai_ground_choice_tables[ai_current_kind];
        else
            table = ai_anti_air_choice_tables[ai_current_kind];
    } else
        table = ai_airborne_choice_tables[ai_current_kind];
    {
        unsigned char *const *row = table[category];
        p = row[kind];
    }
    n = *p++;
    for (i = 0; i < n; i++) {
        if (p[i] > WORLD_s4.rank[0]) {
            p += n;
            break;
        }
    }
    for (j = 0; j < i; j++) {
        n = *p++;
        p += n;
    }
    kind = *p++;
    choice = p[(short)(rand() % kind)];
    AI_s4.choice = choice;
    if (!actor->airborne) {
        if (!player_airborne_opponent_mask(actor))
            scripts = ai_ground_script_tables[ai_current_kind];
        else
            scripts = ai_anti_air_script_tables[ai_current_kind];
    } else
        scripts = ai_airborne_script_tables[ai_current_kind];
    {
        unsigned short *const *row = scripts[category];
        AI_s4.script = row[choice];
    }
}

#define AI_RESET_s4()    \
    {                    \
        AI_s4.h16 = 600; \
        AI_s4.h52 = 0;   \
        AI_s4.h128 = 1;  \
    }
#define AI_CAN_s4(bit) ((AI_s4.h128 & (bit)) && AI_s4.h126 < (bit))
#define AI_GROUNDED_s4(s) ((s) == 0 || (s) == 3 || (s) == 1 || (s) == 5 || (s) == 13)

void ai_decide_reaction(Player_s4 *actor)
{
    Player_s4 *target;
    float height;
    const unsigned char *table;
    int state;

    if (AI_s4.last_round != WORLD_s4.phase) {
        AI_s4.last_round = WORLD_s4.phase;
        AI_RESET_s4();
    }
    if (AI_s4.round_phase != WORLD_s4.position_set) {
        AI_s4.round_phase = WORLD_s4.position_set;
        AI_RESET_s4();
    }
    if (AI_s4.last_airborne != actor->airborne) {
        AI_s4.last_airborne = actor->airborne;
        AI_RESET_s4();
    }
    if (AI_s4.last_mask != player_airborne_opponent_mask(actor)) {
        AI_s4.last_mask = player_airborne_opponent_mask(actor);
        AI_RESET_s4();
    }
    if (AI_s4.last_action != actor->action) {
        AI_s4.last_action = actor->action;
        if (actor->action == 32)
            AI_RESET_s4();
    }
    if (--AI_s4.h16 == 0)
        AI_RESET_s4();
    if ((float)(unsigned short)player_camera_target_distance(actor) < 5.0f) {
        int state = actor->action;
        if (state == 3 || state == 1 || state == 5 || state == 13)
            AI_s4.idle++;
        else
            AI_s4.idle = 0;
    } else
        AI_s4.idle = 0;
    AI_s4.prev_x = AI_s4.target_x;
    AI_s4.prev_z = AI_s4.target_z;
    AI_s4.target_x = actor->x;
    AI_s4.target_z = actor->z;

    if (AI_CAN_s4(0x1000)) {
        state = actor->action;
        if (state == 35 || state == 38 || state == 40) {
            ai_context_push();
            AI_s4.h52 = 1;
            AI_s4.h126 = 0x1000;
            AI_s4.b4 = 48;
            round_request_empty_hook();
            ai_substate_clear();
            ai_pick_weighted_script(actor, 13, 0);
            return;
        }
        AI_s4.guard_seen = 0;
    }
    if (AI_CAN_s4(0x800)) {
        if (actor_variant_hit_window_open(actor)) {
            if (!AI_s4.hit_window_seen) {
                if (rand() % 100 < ai_hit_window_chances[WORLD_s4.rank[0]]) {
                    ai_context_push();
                    AI_s4.h52 = 1;
                    AI_s4.h126 = 0x800;
                    AI_s4.b4 = 16;
                    round_request_empty_hook();
                    ai_substate_clear();
                    ai_pick_weighted_script(actor, 11, 0);
                    return;
                }
            }
            AI_s4.hit_window_seen = 1;
        } else
            AI_s4.hit_window_seen = 0;
        if (actor->action == 34) {
            if (!AI_s4.grab_seen) {
                if (rand() % 100 < ai_grab_react_chances[WORLD_s4.rank[0]]) {
                    ai_context_push();
                    AI_s4.h52 = 1;
                    AI_s4.h126 = 0x800;
                    AI_s4.b4 = 16;
                    round_request_empty_hook();
                    ai_substate_clear();
                    ai_pick_weighted_script(actor, 11, 0);
                    return;
                }
            }
            AI_s4.grab_seen = 1;
        } else
            AI_s4.grab_seen = 0;
    }
    if (AI_CAN_s4(0x400)) {
        state = actor->action;
        if (AI_GROUNDED_s4(state)) {
            height = actor->y;
            if (player_highest_collision_top(actor, &height, 16)) {
                float y = actor->y;
                if (height > y && y + 500.0f > height) {
                    ai_context_push();
                    AI_s4.h52 = 1;
                    AI_s4.h126 = 0x400;
                    AI_s4.b4 = 0;
                    round_request_empty_hook();
                    ai_substate_clear();
                    ai_pick_weighted_script(actor, 10, 0);
                    return;
                }
            }
        }
        state = actor->action;
        if (AI_GROUNDED_s4(state) && actor->on_ledge) {
            ai_context_push();
            AI_s4.h52 = 1;
            AI_s4.h126 = 0x400;
            AI_s4.b4 = 0;
            round_request_empty_hook();
            ai_substate_clear();
            ai_pick_weighted_script(actor, 10, 0);
            return;
        }
        state = actor->action;
        if (AI_GROUNDED_s4(state)) {
            if (WORLD_s4.stage == 2 && WORLD_s4.position_set == 1 &&
                actor->y > actor->floor_y + 500.0f) {
                ai_context_push();
                AI_s4.h52 = 1;
                AI_s4.h126 = 0x400;
                AI_s4.b4 = 0;
                round_request_empty_hook();
                ai_substate_clear();
                ai_pick_weighted_script(actor, 10, 0);
                return;
            }
        }
    }
    if (AI_CAN_s4(0x200)) {
        state = actor->action;
        if (state == 14 || state == 15) {
            ai_context_push();
            AI_s4.h52 = 1;
            AI_s4.h126 = 0x200;
            AI_s4.b4 = 144;
            ai_substate_clear();
            ai_pick_weighted_script(actor, 12, 0);
            return;
        }
        if (actor->action == 17) {
            ai_context_push();
            AI_s4.h52 = 1;
            AI_s4.h126 = 0x200;
            AI_s4.b4 = 145;
            ai_substate_clear();
            ai_pick_weighted_script(actor, 12, 1);
            return;
        }
    }
    if (AI_CAN_s4(0x40)) {
        if (AI_s4.idle > 60) {
            state = actor->action;
            if (AI_GROUNDED_s4(state)) {
                ai_context_push();
                AI_s4.idle = 0;
                AI_s4.h52 = 1;
                AI_s4.h126 = 0x40;
                AI_s4.b4 = 96;
                ai_substate_clear();
                ai_pick_weighted_script(actor, 6, 0);
                return;
            }
        }
    }
    if (AI_CAN_s4(0x20)) {
        if ((target = player_find_opponent_in_action(actor)) != 0) {
            ai_context_push();
            AI_s4.h52 = 1;
            AI_s4.h126 = 0x20;
            AI_s4.b4 = 64;
            AI_s4.player = target;
            AI_s4.x = target->x;
            AI_s4.y = target->y;
            AI_s4.z = target->z;
            ai_substate_clear();
            ai_pick_weighted_script(actor, 14, 0);
            return;
        }
    }
    if (AI_CAN_s4(0x10)) {
        if ((target = ai_find_actor_targeting_self(actor)) != 0) {
            if (AI_s4.last_hit != target->hit) {
                AI_s4.last_hit = target->hit;
                if (rand() % 100 < ai_counter_targeting_chances[WORLD_s4.rank[0]]) {
                    ai_context_push();
                    AI_s4.h52 = 1;
                    AI_s4.h126 = 0x10;
                    AI_s4.b4 = 80;
                    AI_s4.player = target;
                    AI_s4.x = target->x;
                    AI_s4.y = target->y;
                    AI_s4.z = target->z;
                    ai_substate_clear();
                    table = ai_reaction_choice_tables[target->kind];
                    ai_pick_weighted_script(actor, 5, table[(unsigned char)target->hit]);
                    return;
                }
            }
        }
    }
    if (AI_CAN_s4(8)) {
        if (player_nearest_opponent_distance(actor) < 200) {
            if (rand() % 100 < ai_close_range_chances[WORLD_s4.rank[0]]) {
                target = ai_find_nearest_active_actor(actor);
                if (AI_s4.nearest != target) {
                    AI_s4.nearest = target;
                    if (target) {
                        if (AI_s4.player == target || !target->targeted) {
                            ai_context_push();
                            AI_s4.h52 = 1;
                            AI_s4.h126 = 8;
                            AI_s4.b4 = 64;
                            AI_s4.player = target;
                            AI_s4.x = target->x;
                            AI_s4.y = target->y;
                            AI_s4.z = target->z;
                            ai_substate_clear();
                            ai_pick_weighted_script(actor, 4, 0);
                            return;
                        }
                    }
                }
            }
        } else
            AI_s4.nearest = 0;
    }
    if (AI_CAN_s4(2)) {
        ItemObject *link;
        if (!player_get_partner(actor)) {
            link = player_get_active_link(actor);
            if (AI_s4.link != link) {
                AI_s4.link = link;
                if (link) {
                    ai_context_push();
                    AI_s4.h52 = 1;
                    AI_s4.h126 = 2;
                    AI_s4.b4 = 49;
                    AI_s4.player = link;
                    AI_s4.x = link->head.position.x;
                    AI_s4.y = link->head.position.y;
                    AI_s4.z = link->head.position.z;
                    AI_s4.link_kind = link->item_kind;
                    ai_substate_clear();
                    ai_pick_weighted_script(actor, 3, 0);
                    return;
                }
            }
        } else {
            link = player_get_active_link(actor);
            if (AI_s4.link != link) {
                AI_s4.link = link;
                if (link) {
                    ai_context_push();
                    AI_s4.h52 = 1;
                    AI_s4.h126 = 2;
                    AI_s4.b4 = 49;
                    AI_s4.player = link;
                    AI_s4.x = link->head.position.x;
                    AI_s4.y = link->head.position.y;
                    AI_s4.z = link->head.position.z;
                    AI_s4.link_kind = link->item_kind;
                    ai_substate_clear();
                    ai_pick_weighted_script(actor, 3, 1);
                    return;
                }
            }
        }
    }
    if (!AI_s4.h52) {
        if (WORLD_s4.stage == 2 && WORLD_s4.position_set == 1) {
            ai_context_push();
            AI_s4.h52 = 1;
            AI_s4.h126 = 1;
            AI_s4.h128 = 0xfffe;
            AI_s4.b4 = 32;
            AI_s4.h16 = 600;
            AI_s4.h124 = 0;
            ai_substate_clear();
            ai_pick_weighted_script(actor, 2, 0);
            if (!actor->carrying)
                AI_s4.h128 |= 2;
            else
                AI_s4.h128 &= 0xfffd;
            AI_s4.h20 = 0;
        }
        if (WORLD_s4.stage == 1 && WORLD_s4.position_set == 1) {
            ai_context_push();
            AI_s4.h52 = 1;
            AI_s4.h126 = 1;
            AI_s4.h128 = 0xfffe;
            AI_s4.b4 = 32;
            AI_s4.h16 = 600;
            AI_s4.h124 = 0;
            ai_substate_clear();
            ai_pick_weighted_script(actor, 2, 1);
            if (!actor->carrying)
                AI_s4.h128 |= 2;
            else
                AI_s4.h128 &= 0xfffd;
            AI_s4.h20 = 0;
        }
        if (!WORLD_s4.stage && WORLD_s4.position_set == 1) {
            ai_context_push();
            AI_s4.h52 = 1;
            AI_s4.h126 = 1;
            AI_s4.h128 = 0xfffe;
            AI_s4.b4 = 32;
            AI_s4.h16 = 600;
            AI_s4.h124 = 0;
            ai_substate_clear();
            ai_pick_weighted_script(actor, 2, 2);
            if (!actor->carrying)
                AI_s4.h128 |= 2;
            else
                AI_s4.h128 &= 0xfffd;
            AI_s4.h20 = 0;
        }
    }
    if (!AI_s4.h52) {
        AI_s4.h52 = 1;
        AI_s4.h126 = 1;
        AI_s4.h128 = 0xfffe;
        AI_s4.b4 = 16;
        AI_s4.h16 = 600;
        AI_s4.h124 = 0;
        ai_substate_clear();
        ai_pick_weighted_script(actor, 1, 0);
        if (!actor->carrying)
            AI_s4.h128 |= 2;
        else
            AI_s4.h128 &= 0xfffd;
        AI_s4.h20 = 0;
    }
}

void ai_run_script(Player_s4 *actor)
{
    ai_script_cursor = (short *)AI_s4.script;
    ai_script_step_done = 1;
    while (ai_script_step_done) {
        ai_script_cursor = (short *)AI_s4.script;
        ai_script_opcode_handlers[(unsigned short)*ai_script_cursor++](actor);
    }
}
/* ---- section 5: 04_script_cursor_and_branch_handlers.c ---- */
typedef Vec3 Vec3_s5;


typedef struct {
    char pad0[8];
    short *script; /* 0x08 */
    char padC[6];
    unsigned short nest; /* 0x12 */
    char pad14[12];
    signed char flag20; /* 0x20 */
    signed char flag21; /* 0x21 */
    short value22; /* 0x22 */
    char pad24[4];
    short saved_op; /* 0x28 */
    char pad2a[10];
    short at34; /* 0x34 */
    char pad36[0x6c - 0x36];
    Vec3_s5 pos; /* 0x6c */
    int field78; /* 0x78 */
    unsigned short depth; /* 0x7c */
    short field7e; /* 0x7e */
    short flags80; /* 0x80 */
    char pad82[2];
    Vec3_s5 pos_stack[20]; /* 0x84 */
    int val_stack[20]; /* 0x174 */
    short *pc_stack[20]; /* 0x1c4 */
    short f7e_stack[20]; /* 0x214 */
    short f80_stack[20]; /* 0x23c */
} ScriptSlot_s5;

extern ScriptSlot_s5 ai_player_records_s4[];


extern short *ai_script_cursor_s4;

extern unsigned char ai_script_opcode_lengths[];
extern short ***ai_ground_script_tables_s4[];
extern short ***ai_airborne_script_tables_s4[];
extern short ***ai_anti_air_script_tables_s4[];

#define CUR_s5 ai_player_records_s4[ai_current_player]

void script_skip_nested_branch(void)
{
    unsigned short op;
    unsigned short step;
    unsigned short level = CUR_s5.nest + 1;
    while (level != CUR_s5.nest) {
        op = *ai_script_cursor_s4;
        if (op == 12)
            level--;
        if (op == 13) {
            level--;
            if (level != CUR_s5.nest)
                level++;
        }
        if (op == 6)
            level++;
        if (op == 7)
            level++;
        if (op == 10)
            level++;
        if (op == 11)
            level++;
        if (op == 8)
            level++;
        if (op == 9)
            level++;
        step = ai_script_opcode_lengths[op];
        ai_script_cursor_s4 += step;
    }
}

void script_reset_branch_state(void)
{
    CUR_s5.at34 = 0;
    CUR_s5.field7e = 1;
    CUR_s5.flags80 = 1;
    ai_substate_clear();
    ai_script_step_done = 0;
}

void actor_script_jump_table_entry(GamePlayer *actor)
{
    short ***table;
    CUR_s5.saved_op = *ai_script_cursor_s4;
    if (!actor->form) {
        if (!player_airborne_opponent_mask(actor))
            table = ai_ground_script_tables_s4[ai_current_kind];
        else
            table = ai_anti_air_script_tables_s4[ai_current_kind];
    } else {
        table = ai_airborne_script_tables_s4[ai_current_kind];
    }
    {
        short **entries = *table;
        CUR_s5.script = entries[(unsigned short)*ai_script_cursor_s4++];
    }
    ai_script_cursor_s4 = CUR_s5.script;
    ai_substate_clear();
    ai_script_step_done = 1;
}

void actor_script_call_table_entry(GamePlayer *actor)
{
    short ***table;
    CUR_s5.saved_op = *ai_script_cursor_s4;
    if (!actor->form) {
        if (!player_airborne_opponent_mask(actor))
            table = ai_ground_script_tables_s4[ai_current_kind];
        else
            table = ai_anti_air_script_tables_s4[ai_current_kind];
    } else {
        table = ai_airborne_script_tables_s4[ai_current_kind];
    }
    {
        short **entries = *table;
        CUR_s5.script = entries[(unsigned short)*ai_script_cursor_s4++];
    }
    CUR_s5.pc_stack[CUR_s5.depth] = ai_script_cursor_s4;
    CUR_s5.val_stack[CUR_s5.depth] = CUR_s5.field78;
    CUR_s5.pos_stack[CUR_s5.depth].x = CUR_s5.pos.x;
    CUR_s5.pos_stack[CUR_s5.depth].y = CUR_s5.pos.y;
    CUR_s5.pos_stack[CUR_s5.depth].z = CUR_s5.pos.z;
    CUR_s5.f80_stack[CUR_s5.depth] = CUR_s5.flags80;
    CUR_s5.f7e_stack[CUR_s5.depth] = CUR_s5.field7e;
    CUR_s5.depth++;
    ai_script_cursor_s4 = CUR_s5.script;
    ai_substate_clear();
    ai_script_step_done = 1;
}

void script_return_from_table_call(void)
{
    if (CUR_s5.depth == 0)
        return;
    CUR_s5.depth--;
    CUR_s5.field7e = CUR_s5.f7e_stack[CUR_s5.depth];
    CUR_s5.flags80 = CUR_s5.f80_stack[CUR_s5.depth];
    CUR_s5.pos.x = CUR_s5.pos_stack[CUR_s5.depth].x;
    CUR_s5.pos.y = CUR_s5.pos_stack[CUR_s5.depth].y;
    CUR_s5.pos.z = CUR_s5.pos_stack[CUR_s5.depth].z;
    CUR_s5.field78 = CUR_s5.val_stack[CUR_s5.depth];
    ai_script_cursor_s4 = CUR_s5.pc_stack[CUR_s5.depth];
    CUR_s5.script = ai_script_cursor_s4;
    ai_substate_clear();
    ai_script_step_done = 1;
}

void script_branch_on_value_at_most(void)
{
    if (CUR_s5.value22 <= *ai_script_cursor_s4++)
        script_skip_nested_branch();
    CUR_s5.script = ai_script_cursor_s4;
    ai_substate_clear();
    ai_script_step_done = 1;
}

void script_branch_on_value_at_least(void)
{
    if (CUR_s5.value22 >= *ai_script_cursor_s4++)
        script_skip_nested_branch();
    CUR_s5.script = ai_script_cursor_s4;
    ai_substate_clear();
    ai_script_step_done = 1;
}

void script_branch_on_value_not_equal(void)
{
    if (CUR_s5.value22 != *ai_script_cursor_s4++)
        script_skip_nested_branch();
    CUR_s5.script = ai_script_cursor_s4;
    ai_substate_clear();
    ai_script_step_done = 1;
}

void script_branch_on_value_equal(void)
{
    if (CUR_s5.value22 == *ai_script_cursor_s4++)
        script_skip_nested_branch();
    CUR_s5.script = ai_script_cursor_s4;
    ai_substate_clear();
    ai_script_step_done = 1;
}

void script_branch_on_value_zero(void)
{
    if (CUR_s5.value22 == 0)
        script_skip_nested_branch();
    CUR_s5.script = ai_script_cursor_s4;
    ai_substate_clear();
    ai_script_step_done = 1;
}

void script_branch_on_value_nonzero(void)
{
    if (CUR_s5.value22 != 0)
        script_skip_nested_branch();
    CUR_s5.script = ai_script_cursor_s4;
    ai_substate_clear();
    ai_script_step_done = 1;
}

void script_branch_on_flag20_clear(void)
{
    if (CUR_s5.flag20 == 0)
        script_skip_nested_branch();
    CUR_s5.script = ai_script_cursor_s4;
    ai_substate_clear();
    ai_script_step_done = 1;
}

void script_branch_on_flag20_set(void)
{
    if (CUR_s5.flag20 != 0)
        script_skip_nested_branch();
    CUR_s5.script = ai_script_cursor_s4;
    ai_substate_clear();
    ai_script_step_done = 1;
}

void script_branch_on_flag21_clear(void)
{
    if (CUR_s5.flag21 == 0)
        script_skip_nested_branch();
    CUR_s5.script = ai_script_cursor_s4;
    ai_substate_clear();
    ai_script_step_done = 1;
}

void script_branch_on_flag21_set(void)
{
    if (CUR_s5.flag21 != 0)
        script_skip_nested_branch();
    CUR_s5.script = ai_script_cursor_s4;
    ai_substate_clear();
    ai_script_step_done = 1;
}

void script_skip_then_commit_cursor(void)
{
    script_skip_nested_branch();
    if (0U) {
        short *delay = &ai_script_step_done;
        *delay = !*delay;
    } else {
        CUR_s5.script = ai_script_cursor_s4;
    }
    ai_substate_clear();
    ai_script_step_done = 1;
}

void script_commit_cursor_and_yield(void)
{
    CUR_s5.script = ai_script_cursor_s4;
    ai_substate_clear();
    ai_script_step_done = 1;
}

void script_or_flags_and_yield(void)
{
    CUR_s5.flags80 |= *ai_script_cursor_s4++;
    CUR_s5.script = ai_script_cursor_s4;
    ai_substate_clear();
    ai_script_step_done = 1;
}
/* ---- section 6: 05_ai_script_record_updates.c ---- */
typedef struct Rec_s6 {
    char pad0[8];
    int script;
    char pad12[4];
    short at16;
    char pad18[2];
    short at20;
    char pad22[10];
    unsigned char at32;
    unsigned char at33;
    short at34;
    char pad36[28];
    unsigned char at64;
    char pad65[128 - 65];
    unsigned short flags;
    char pad130[612 - 130];
} Rec_s6;
typedef struct Actor_s6 {
    char pad0[0x371a];
    signed char f371a;
    char pad371b[0x374d - 0x371b];
    signed char f374d;
    char pad374e[0x3824 - 0x374e];
    short f3824;
} Actor_s6;
extern Rec_s6 ai_player_records_s5[];

extern int ai_script_cursor_s5;


void ai_script_clear_record_flags(void)
{
    ai_player_records_s5[ai_current_player].flags &=
        ~*(unsigned short *)((ai_script_cursor_s5 += 2) - 2);
    ai_player_records_s5[ai_current_player].script = ai_script_cursor_s5;
    ai_substate_clear();
    ai_script_step_done = 1;
}

void ai_script_resume_with_saved_cursor(void)
{
    ai_script_step_done = 1;
    ai_substate_clear();
    ai_player_records_s5[ai_current_player].script = ai_script_cursor_s5;
}

void ai_script_load_record_value(void)
{
    ai_player_records_s5[ai_current_player].at20 = *(short *)((ai_script_cursor_s5 += 2) - 2);
    ai_script_step_done = 1;
    ai_substate_clear();
    ai_player_records_s5[ai_current_player].script = ai_script_cursor_s5;
}

void ai_script_copy_record_value(void)
{
    ai_player_records_s5[ai_current_player].at34 = ai_player_records_s5[ai_current_player].at20;
    ai_script_step_done = 1;
    ai_substate_clear();
    ai_player_records_s5[ai_current_player].script = ai_script_cursor_s5;
}

void ai_script_clear_record_value(void)
{
    ai_player_records_s5[ai_current_player].at20 = 0;
    ai_script_step_done = 1;
    ai_substate_clear();
    ai_player_records_s5[ai_current_player].script = ai_script_cursor_s5;
}

void ai_script_set_record_marker(void)
{
    ai_player_records_s5[ai_current_player].at32 = 1;
}

void ai_script_clear_record_marker(void)
{
    ai_player_records_s5[ai_current_player].at32 = 0;
}

void ai_script_set_record_flag33(void)
{
    ai_player_records_s5[ai_current_player].at33 = 1;
}

void ai_script_clear_record_flag33(void)
{
    ai_player_records_s5[ai_current_player].at33 = 0;
}

void ai_script_read_record_param16(void)
{
    ai_player_records_s5[ai_current_player].at16 = *(short *)((ai_script_cursor_s5 += 2) - 2);
    ai_player_records_s5[ai_current_player].script = ai_script_cursor_s5;
    ai_substate_clear();
    ai_script_step_done = 1;
}

void ai_script_store_actor_transform_state(Actor_s6 *actor)
{
    ai_player_records_s5[ai_current_player].at34 = actor->f371a;
}

void ai_script_store_actor_query_result(Actor_s6 *actor)
{
    ai_player_records_s5[ai_current_player].at34 = player_airborne_opponent_mask(actor);
}

void ai_script_store_actor_counter3824(Actor_s6 *actor)
{
    ai_player_records_s5[ai_current_player].at34 = actor->f3824;
}

void ai_script_store_flag374d_yield(Actor_s6 *actor)
{
    ai_player_records_s5[ai_current_player].at34 = actor->f374d;
    ai_player_records_s5[ai_current_player].script = ai_script_cursor_s5;
    ai_substate_clear();
    ai_script_step_done = 1;
}
/* ---- section 7: 06_ai_script_actor_metrics.c ---- */
typedef struct Nested_s7 {
    char pad0[0x374d];
    signed char f374d;
    char pad1[0x3824 - 0x374e];
    short f3824;
} Nested_s7;

typedef struct Actor_s7 {
    char pad0[40];
    float x;
    float y;
    float z;
    char pad1[0x3715 - 52];
    signed char f3715;
    char pad2[0x3721 - 0x3716];
    unsigned char f3721;
    char pad3[0x3760 - 0x3722];
    Nested_s7 *nested;
} Actor_s7;

typedef struct Rec_s7 {
    char pad0[8];
    int script;
    char pad12[22];
    short at34;
    char pad36[120 - 36];
    Actor_s7 *at120;
    char rest[612 - 124];
} Rec_s7;


extern Rec_s7 ai_player_records_s6[];

extern int ai_script_cursor_s6;

extern ItemLaunchClassColumn item_definition_launch_classes[];

void ai_script_store_origin_distance(Actor_s7 *actor)
{
    ai_player_records_s6[ai_current_player].at34 =
        (int)math_signed_sqrt(actor->x * actor->x + actor->z * actor->z);
}

void ai_script_nop_metric_stub(void)
{
}

void ai_script_store_char_id_a(Actor_s7 *actor)
{
    ai_player_records_s6[ai_current_player].at34 = actor->f3721;
    ai_player_records_s6[ai_current_player].script = ai_script_cursor_s6;
    ai_substate_clear();
    ai_script_step_done = 1;
}

void ai_script_store_char_id_b(Actor_s7 *actor)
{
    ai_player_records_s6[ai_current_player].at34 = actor->f3721;
    ai_player_records_s6[ai_current_player].script = ai_script_cursor_s6;
    ai_substate_clear();
    ai_script_step_done = 1;
}

void ai_script_store_char_table_attr(Actor_s7 *actor)
{
    ai_player_records_s6[ai_current_player].at34 =
        item_definition_launch_classes[actor->f3721].launch_class;
    ai_player_records_s6[ai_current_player].script = ai_script_cursor_s6;
    ai_substate_clear();
    ai_script_step_done = 1;
}

void ai_script_store_actor_state_byte(Actor_s7 *actor)
{
    ai_player_records_s6[ai_current_player].at34 = actor->f3715;
    ai_player_records_s6[ai_current_player].script = ai_script_cursor_s6;
    ai_substate_clear();
    ai_script_step_done = 1;
}

void ai_script_store_nested_metric_word(Actor_s7 *actor)
{
    ai_player_records_s6[ai_current_player].at34 = actor->nested->f3824;
}

void ai_script_store_nested_status_byte(Actor_s7 *actor)
{
    ai_player_records_s6[ai_current_player].at34 = actor->nested->f374d;
}

void ai_script_store_target_xz_distance(Actor_s7 *actor)
{
    ai_player_records_s6[ai_current_player].at34 =
        (int)math_signed_sqrt((ai_player_records_s6[ai_current_player].at120->x - actor->x) *
                                  (ai_player_records_s6[ai_current_player].at120->x - actor->x) +
                              (ai_player_records_s6[ai_current_player].at120->z - actor->z) *
                                  (ai_player_records_s6[ai_current_player].at120->z - actor->z));
    ai_script_step_done = 1;
    ai_substate_clear();
    ai_player_records_s6[ai_current_player].script = ai_script_cursor_s6;
}

void ai_script_store_target_dy(Actor_s7 *actor)
{
    Rec_s7 *record = &ai_player_records_s6[ai_current_player];
    record->at34 = (int)(record->at120->y - actor->y);
    ai_player_records_s6[ai_current_player].script = ai_script_cursor_s6;
    ai_substate_clear();
    ai_script_step_done = 1;
}

void ai_script_store_actor_dy(Actor_s7 *actor)
{
    unsigned char *idx;
    Rec_s7 *record;
    idx = &ai_current_player;
    record = &ai_player_records_s6[*idx];
    record->at34 = (int)(actor->y - record->at120->y);
    ai_player_records_s6[*idx].script = ai_script_cursor_s6;
    ai_substate_clear();
    ai_script_step_done = 1;
}
/* ---- section 8: 07_ai_script_accumulator_ops.c ---- */
typedef struct Rec_s8 {
    char pad0[8];
    int script;
    char pad12[22];
    short at34;
    char pad36[28];
    unsigned char at64;
    unsigned char at65;
    short at66;
    char pad68[612 - 68];
} Rec_s8;

typedef struct {
    char pad0[0x35];
    signed char field_35;
    char pad36[2];
    short field_38[1];
    char pad3a[4];
    signed char field_3e;
} GameState_s8;

struct Nested_s8 {
    char pad[0x3715];
    signed char value;
};
typedef struct {
    char pad[0x3760];
    struct Nested_s8 *target;
} ActorRef_s8;

extern Rec_s8 ai_player_records_s7[];

extern int ai_script_cursor_s7;

extern GameState_s8 game_state_s7;

void ai_script_op_load_target_byte(ActorRef_s8 *actor)
{
    ai_player_records_s7[ai_current_player].at34 = actor->target->value;
    ai_script_step_done = 1;
    ai_substate_clear();
    ai_player_records_s7[ai_current_player].script = ai_script_cursor_s7;
}

void ai_script_op_load_state_3e(void)
{
    ai_player_records_s7[ai_current_player].at34 = game_state_s7.field_3e;
    ai_player_records_s7[ai_current_player].script = ai_script_cursor_s7;
    ai_substate_clear();
    ai_script_step_done = 1;
}

void ai_script_op_load_state_35(void)
{
    ai_player_records_s7[ai_current_player].at34 = game_state_s7.field_35;
}

void ai_script_op_load_state_38(void)
{
    ai_player_records_s7[ai_current_player].at34 = game_state_s7.field_38[0];
}

void ai_script_op_random_mod_imm16(void)
{
    ai_player_records_s7[ai_current_player].at34 =
        rand() % (unsigned short)*(short *)((ai_script_cursor_s7 += 2) - 2);
    ai_player_records_s7[ai_current_player].script = ai_script_cursor_s7;
    ai_substate_clear();
    ai_script_step_done = 1;
}

void ai_script_op_clear_at34_a(void)
{
    ai_player_records_s7[ai_current_player].at34 = 0;
}

void ai_script_op_clear_at34_b(void)
{
    ai_player_records_s7[ai_current_player].at34 = 0;
}
/* ---- section 9: 08_match_0c0be4c2.c ---- */
typedef Vec3 Vec_s9;
typedef struct Obj_s9 {
    char pad0[1];
    signed char player; /* 0x01 */
    char pad2[10];
    struct Obj_s9 *next; /* 0x0c */
    char pad10[0x28 - 0x10];
    Vec_s9 pos; /* 0x28 */
    char pad34[0x41c - 0x34];
    unsigned char kind; /* 0x41c */
    signed char state; /* 0x41d */
} Obj_s9;
typedef struct {
    char pad0[8];
    int script; /* 0x08 */
    char padc[0x22 - 0xc];
    unsigned short found; /* 0x22 */
    char pad24[0x6c - 0x24];
    Vec_s9 pos; /* 0x6c */
    Obj_s9 *target; /* 0x78 */
    char pad7c[612 - 0x7c];
} Record_s9;
extern Record_s9 ai_player_records_s8[];


extern int ai_script_cursor_s8;
extern signed char stage_area;
#define stage_area ((unsigned char *)&stage_area) /* this unit's view */
extern Obj_s9 *ai_target_objects[32];
extern Vec_s9 ai_target_points[32];
extern unsigned short ai_target_count;
#define TARGET_IDS_s9 ai_target_objects
#define TARGET_POINTS_s9 ai_target_points
#define TARGET_COUNT_s9 ai_target_count
extern GameObject *item_object_list_head[];
#define item_object_list_head ((Obj_s9 **)item_object_list_head) /* this unit's view */
#define OBJECTS_s9 item_object_list_head[0]

void ai_script_load_difficulty_flag(void)
{
    ai_player_records_s8[ai_current_player].found = stage_area[6];
    ai_player_records_s8[ai_current_player].script = ai_script_cursor_s8;
    ai_substate_clear();
    ai_script_step_done = 1;
}

void ai_script_target_select_noop(void)
{
}

void ai_script_pick_near_target_point(Obj_s9 *a)
{
    float dist[32];
    Vec_s9 point;
    unsigned short n = TARGET_COUNT_s9;
    unsigned short k, i, j;
    float d;
    Obj_s9 *t;
    unsigned short found;

    for (k = 0; k < n; k++) {
        dist[k] = math_signed_sqrt(
            (TARGET_POINTS_s9[k].x - a->pos.x) * (TARGET_POINTS_s9[k].x - a->pos.x) +
            (TARGET_POINTS_s9[k].z - a->pos.z) * (TARGET_POINTS_s9[k].z - a->pos.z));
    }
    for (i = 0; i < n; i++) {
        for (j = i; j < n; j++) {
            if (dist[j] < dist[i]) {
                d = dist[j];
                dist[j] = dist[i];
                dist[i] = d;
                point = TARGET_POINTS_s9[j];
                TARGET_POINTS_s9[j] = TARGET_POINTS_s9[i];
                TARGET_POINTS_s9[i] = point;
                t = TARGET_IDS_s9[j];
                TARGET_IDS_s9[j] = TARGET_IDS_s9[i];
                TARGET_IDS_s9[i] = t;
            }
        }
    }
    if (n) {
        point = TARGET_POINTS_s9[rand() % n * (rand() % n) / n];
        t = TARGET_IDS_s9[rand() % n * (rand() % n) / n];
        found = 1;
    } else {
        point = ai_player_records_s8[ai_current_player].target->pos;
        t = ai_player_records_s8[ai_current_player].target;
        found = 0;
    }
    ai_player_records_s8[ai_current_player].target = t;
    ai_player_records_s8[ai_current_player].pos.x = point.x;
    ai_player_records_s8[ai_current_player].pos.y = point.y;
    ai_player_records_s8[ai_current_player].pos.z = point.z;
    ai_player_records_s8[ai_current_player].found = found;
    ai_player_records_s8[ai_current_player].script = ai_script_cursor_s8;
    ai_substate_clear();
    ai_script_step_done = 1;
}

void ai_script_pick_free_item_target(Obj_s9 *a)
{
    float dist[32];
    Obj_s9 *items[32];
    unsigned short n = 0;
    unsigned short k, i, j;
    float d;
    Obj_s9 *o, *next, *t;
    unsigned short found;

    o = OBJECTS_s9;
    for (; o; o = next) {
        next = o->next;
        if (o->kind == 194 && o->player == -1 && o->state == 2) {
            if (100000.0f > (o->pos.y - a->pos.y) * (o->pos.y - a->pos.y)) {
                items[n] = o;
                n++;
            }
        }
    }
    for (k = 0; k < n; k++) {
        dist[k] = math_signed_sqrt((items[k]->pos.x - a->pos.x) * (items[k]->pos.x - a->pos.x) +
                                   (items[k]->pos.z - a->pos.z) * (items[k]->pos.z - a->pos.z));
    }
    for (i = 0; i < n; i++) {
        for (j = i; j < n; j++) {
            if (dist[j] < dist[i]) {
                d = dist[j];
                dist[j] = dist[i];
                dist[i] = d;
                t = items[j];
                items[j] = items[i];
                items[i] = t;
            }
        }
    }
    if (n) {
        t = items[rand() % n * (rand() % n) / n];
        found = 1;
    } else {
        t = ai_player_records_s8[ai_current_player].target;
        found = 0;
    }
    ai_player_records_s8[ai_current_player].target = t;
    ai_player_records_s8[ai_current_player].pos.x = t->pos.x;
    ai_player_records_s8[ai_current_player].pos.y = t->pos.y;
    ai_player_records_s8[ai_current_player].pos.z = t->pos.z;
    ai_player_records_s8[ai_current_player].found = found;
    ai_player_records_s8[ai_current_player].script = ai_script_cursor_s8;
    ai_substate_clear();
    ai_script_step_done = 1;
}

void ai_script_pick_kind193_target(Obj_s9 *a)
{
    float dist[7];
    Obj_s9 *items[7];
    unsigned short n = 0;
    unsigned short k, i, j;
    float d;
    Obj_s9 *o, *next, *t;
    unsigned short found;

    o = OBJECTS_s9;
    for (; o; o = next) {
        next = o->next;
        if (o->kind == 193 && o->state == 2) {
            if (100000.0f > (o->pos.y - a->pos.y) * (o->pos.y - a->pos.y)) {
                items[n] = o;
                n++;
            }
        }
    }
    for (k = 0; k < n; k++) {
        dist[k] = math_signed_sqrt((items[k]->pos.x - a->pos.x) * (items[k]->pos.x - a->pos.x) +
                                   (items[k]->pos.z - a->pos.z) * (items[k]->pos.z - a->pos.z));
    }
    for (i = 0; i < n; i++) {
        for (j = i; j < n; j++) {
            if (dist[j] < dist[i]) {
                d = dist[j];
                dist[j] = dist[i];
                dist[i] = d;
                t = items[j];
                items[j] = items[i];
                items[i] = t;
            }
        }
    }
    if (n) {
        t = items[rand() % n * (rand() % n) / n];
        found = 1;
    } else {
        t = ai_player_records_s8[ai_current_player].target;
        found = 0;
    }
    ai_player_records_s8[ai_current_player].target = t;
    ai_player_records_s8[ai_current_player].pos.x = t->pos.x;
    ai_player_records_s8[ai_current_player].pos.y = t->pos.y;
    ai_player_records_s8[ai_current_player].pos.z = t->pos.z;
    ai_player_records_s8[ai_current_player].found = found;
    ai_player_records_s8[ai_current_player].script = ai_script_cursor_s8;
    ai_substate_clear();
    ai_script_step_done = 1;
}
/* ---- section 10: 09_ai_target_selection_commands.c ---- */
typedef Vec3 Vec_s10;
typedef struct Actor_s10 Actor_s10;
struct Actor_s10 {
    char pad0[2];
    signed char mode; /* 0x02 */
    char pad3[0x0c - 0x03];
    Actor_s10 *next; /* 0x0c */
    char pad10[0x28 - 0x10];
    Vec_s10 pos; /* 0x28 */
    char pad34[0x160 - 0x34];
    float health; /* 0x160 */
    char pad164[0x41c - 0x164];
    unsigned char kind; /* 0x41c */
    signed char state; /* 0x41d */
    char pad41e[0x3714 - 0x41e];
    signed char active; /* 0x3714 */
    char pad3715[0x3719 - 0x3715];
    signed char team; /* 0x3719 */
    char pad371a[0x3720 - 0x371a];
    signed char partner; /* 0x3720 */
    char pad3721[0x377c - 0x3721];
    Actor_s10 *focus; /* 0x377c */
    char pad3780[0x380c - 0x3780];
    Vec_s10 focus_pos; /* 0x380c */
    char pad3818[0x3938 - 0x3818];
};
typedef struct {
    char pad0[8];
    int script; /* 0x08 */
    char padc[0x22 - 0xc];
    unsigned short found; /* 0x22 */
    char pad24[0x6c - 0x24];
    Vec_s10 pos; /* 0x6c */
    Actor_s10 *target; /* 0x78 */
    char pad7c[612 - 0x7c];
} Record_s10;
extern Record_s10 ai_player_records_s9[];


extern int ai_script_cursor_s9;
extern Actor_s10 *item_object_list_head_s9[];
extern Actor_s10 player_table_s9[4];
extern signed char selection_team_rule;
extern signed char game_mode;
#define CUR_s10 ai_player_records_s9[ai_current_player]
#define PLAYERS_s10 player_table_s9

void ai_select_nearby_item_target(Actor_s10 *a)
{
    float dist[128];
    Actor_s10 *items[128];
    unsigned short n = 0;
    unsigned short k, i, j;
    float d;
    Actor_s10 *o, *next, *t;
    unsigned short found;

    o = item_object_list_head_s9[0];
    for (; o; o = next) {
        next = o->next;
        if (o->kind != 194 && o->kind != 193 && o->state == 2) {
            if (100000.0f > (o->pos.y - a->pos.y) * (o->pos.y - a->pos.y)) {
                items[n] = o;
                n++;
            }
        }
    }
    for (k = 0; k < n; k++) {
        dist[k] = math_signed_sqrt((items[k]->pos.x - a->pos.x) * (items[k]->pos.x - a->pos.x) +
                                   (items[k]->pos.z - a->pos.z) * (items[k]->pos.z - a->pos.z));
    }
    for (i = 0; i < n; i++) {
        for (j = i; j < n; j++) {
            if (dist[j] < dist[i]) {
                d = dist[j];
                dist[j] = dist[i];
                dist[i] = d;
                t = items[j];
                items[j] = items[i];
                items[i] = t;
            }
        }
    }
    if (n) {
        t = items[rand() % n * (rand() % n) / n];
        found = 1;
    } else {
        t = CUR_s10.target;
        found = 0;
    }
    CUR_s10.target = t;
    CUR_s10.pos.x = t->pos.x;
    CUR_s10.pos.y = t->pos.y;
    CUR_s10.pos.z = t->pos.z;
    CUR_s10.found = found;
    CUR_s10.script = ai_script_cursor_s9;
    ai_substate_clear();
    ai_script_step_done = 1;
}

void ai_select_opponent_player_target(Actor_s10 *self)
{
    int i;
    int count;
    Actor_s10 *selected;
    int choice;
    int slot;

    count = 0;
    for (i = 0; i < 4; i++) {
        if (PLAYERS_s10[i].active && PLAYERS_s10[i].health > 0.0f) {
            count++;
            selected = &PLAYERS_s10[i];
        }
    }
    if (count == 1) {
        CUR_s10.target = selected;
        CUR_s10.pos = selected->pos;
        CUR_s10.found = 0;
        CUR_s10.script = ai_script_cursor_s9;
        ai_substate_clear();
        ai_script_step_done = 1;
        return;
    }
    count = 0;
    for (i = 0; i < 4; i++) {
        if (PLAYERS_s10[i].active && PLAYERS_s10[i].health > 0.0f) {
            if (PLAYERS_s10[i].mode == 12 || PLAYERS_s10[i].mode == 13) {
                count = 1;
            }
        }
    }
    if (count == 1) {
        CUR_s10.target = self->focus;
        CUR_s10.pos = self->focus_pos;
        CUR_s10.found = 1;
        CUR_s10.script = ai_script_cursor_s9;
        ai_substate_clear();
        ai_script_step_done = 1;
        return;
    }
    count = 0;
    for (i = 0; i < 4; i++) {
        if (PLAYERS_s10[i].active && PLAYERS_s10[i].health > 0.0f) {
            count++;
            if (self != &PLAYERS_s10[i]) {
                selected = &PLAYERS_s10[i];
            }
        }
    }
    if (count == 2) {
        CUR_s10.target = selected;
        CUR_s10.pos = selected->pos;
        CUR_s10.found = 1;
        CUR_s10.script = ai_script_cursor_s9;
        ai_substate_clear();
        ai_script_step_done = 1;
        return;
    }
    count = 0;
    for (i = 0; i < 4; i++) {
        if (PLAYERS_s10[i].active && PLAYERS_s10[i].health > 0.0f && PLAYERS_s10[i].partner) {
            count++;
        }
    }
    if (count == 1) {
        count = 0;
        for (i = 0; i < 4; i++) {
            if (PLAYERS_s10[i].active && PLAYERS_s10[i].health > 0.0f && !PLAYERS_s10[i].partner) {
                count++;
            }
        }
        if (count) {
            choice = rand() % count;
            count = 0;
            for (i = 0; i < 4; i++) {
                if (PLAYERS_s10[i].active && PLAYERS_s10[i].health > 0.0f &&
                    !PLAYERS_s10[i].partner) {
                    if (count == choice) {
                        selected = &PLAYERS_s10[i];
                    }
                    count++;
                }
            }
            CUR_s10.target = selected;
            CUR_s10.pos = selected->pos;
            CUR_s10.found = 1;
            CUR_s10.script = ai_script_cursor_s9;
            ai_substate_clear();
            ai_script_step_done = 1;
            return;
        }
    }
    count = 0;
    for (i = 0; i < 4; i++) {
        if (PLAYERS_s10[i].active && PLAYERS_s10[i].health > 0.0f && PLAYERS_s10[i].partner) {
            count++;
        }
    }
    if (count == 2 && !selection_team_rule) {
        count = 0;
        for (i = 0; i < 4; i++) {
            if (PLAYERS_s10[i].active && PLAYERS_s10[i].health > 0.0f && !PLAYERS_s10[i].partner) {
                count++;
            }
        }
        if (count) {
            choice = rand() % count;
            count = 0;
            for (i = 0; i < 4; i++) {
                if (PLAYERS_s10[i].active && PLAYERS_s10[i].health > 0.0f &&
                    !PLAYERS_s10[i].partner) {
                    if (count == choice) {
                        selected = &PLAYERS_s10[i];
                    }
                    count++;
                }
            }
            CUR_s10.target = selected;
            CUR_s10.pos = selected->pos;
            CUR_s10.found = 1;
            CUR_s10.script = ai_script_cursor_s9;
            ai_substate_clear();
            ai_script_step_done = 1;
            return;
        }
    }
    if (game_mode == 0) {
        count = 0;
        for (i = 0; i < 4; i++) {
            if (PLAYERS_s10[i].health > 0.0f) {
                count++;
            }
        }
        switch (ai_current_player) {
        case 0:
            if (count == 4) {
                slot = 2;
            } else if (count == 3) {
                if (PLAYERS_s10[1].health > 0.0f) {
                    if (PLAYERS_s10[2].health > 0.0f) {
                        if (!PLAYERS_s10[2].partner)
                            slot = 2;
                        else if (PLAYERS_s10[1].partner)
                            slot = 2;
                        else
                            slot = 1;
                    } else {
                        if (!PLAYERS_s10[3].partner)
                            slot = 3;
                        else if (PLAYERS_s10[1].partner)
                            slot = 3;
                        else
                            slot = 1;
                    }
                } else {
                    if (!PLAYERS_s10[2].partner)
                        slot = 2;
                    else if (PLAYERS_s10[3].partner)
                        slot = 2;
                    else
                        slot = 3;
                }
            } else if (count == 2) {
                if (PLAYERS_s10[1].health > 0.0f)
                    slot = 1;
                else if (PLAYERS_s10[2].health > 0.0f)
                    slot = 2;
                else
                    slot = 3;
            } else {
                slot = 0;
            }
            break;
        case 1:
            if (count == 4) {
                slot = 3;
            } else if (count == 3) {
                if (PLAYERS_s10[0].health > 0.0f) {
                    if (PLAYERS_s10[3].health > 0.0f) {
                        if (!PLAYERS_s10[3].partner)
                            slot = 3;
                        else if (PLAYERS_s10[0].partner)
                            slot = 3;
                        else
                            slot = 0;
                    } else {
                        if (!PLAYERS_s10[2].partner)
                            slot = 2;
                        else if (PLAYERS_s10[0].partner)
                            slot = 2;
                        else
                            slot = 0;
                    }
                } else {
                    if (!PLAYERS_s10[3].partner)
                        slot = 3;
                    else if (PLAYERS_s10[2].partner)
                        slot = 3;
                    else
                        slot = 2;
                }
            } else if (count == 2) {
                if (PLAYERS_s10[0].health > 0.0f)
                    slot = 0;
                else if (PLAYERS_s10[3].health > 0.0f)
                    slot = 3;
                else
                    slot = 2;
            } else {
                slot = 1;
            }
            break;
        case 2:
            if (count == 4) {
                slot = 0;
            } else if (count == 3) {
                if (PLAYERS_s10[3].health > 0.0f) {
                    if (PLAYERS_s10[0].health > 0.0f) {
                        if (!PLAYERS_s10[0].partner)
                            slot = 0;
                        else if (PLAYERS_s10[3].partner)
                            slot = 0;
                        else
                            slot = 3;
                    } else {
                        if (!PLAYERS_s10[1].partner)
                            slot = 1;
                        else if (PLAYERS_s10[3].partner)
                            slot = 1;
                        else
                            slot = 3;
                    }
                } else {
                    if (!PLAYERS_s10[0].partner)
                        slot = 0;
                    else if (PLAYERS_s10[1].partner)
                        slot = 0;
                    else
                        slot = 1;
                }
            } else if (count == 2) {
                if (PLAYERS_s10[3].health > 0.0f)
                    slot = 3;
                else if (PLAYERS_s10[0].health > 0.0f)
                    slot = 0;
                else
                    slot = 1;
            } else {
                slot = 2;
            }
            break;
        case 3:
            if (count == 4) {
                slot = 1;
            } else if (count == 3) {
                if (PLAYERS_s10[2].health > 0.0f) {
                    if (PLAYERS_s10[1].health > 0.0f) {
                        if (!PLAYERS_s10[1].partner)
                            slot = 1;
                        else if (PLAYERS_s10[2].partner)
                            slot = 1;
                        else
                            slot = 2;
                    } else {
                        if (!PLAYERS_s10[0].partner)
                            slot = 0;
                        else if (PLAYERS_s10[2].partner)
                            slot = 0;
                        else
                            slot = 2;
                    }
                } else {
                    if (!PLAYERS_s10[1].partner)
                        slot = 1;
                    else if (PLAYERS_s10[0].partner)
                        slot = 1;
                    else
                        slot = 0;
                }
            } else if (count == 2) {
                if (PLAYERS_s10[2].health > 0.0f)
                    slot = 2;
                else if (PLAYERS_s10[1].health > 0.0f)
                    slot = 1;
                else
                    slot = 0;
            } else {
                slot = 3;
            }
            break;
        }
    } else {
        count = 0;
        for (i = 0; i < 4; i++) {
            if (PLAYERS_s10[i].active && PLAYERS_s10[i].health > 0.0f &&
                PLAYERS_s10[i].team != self->team) {
                count++;
            }
        }
        if (count) {
            choice = rand() % count;
            count = 0;
            for (i = 0; i < 4; i++) {
                if (PLAYERS_s10[i].active && PLAYERS_s10[i].health > 0.0f &&
                    PLAYERS_s10[i].team != self->team) {
                    if (count == choice) {
                        selected = &PLAYERS_s10[i];
                    }
                    count++;
                }
            }
            CUR_s10.target = selected;
            CUR_s10.pos = selected->pos;
            CUR_s10.found = 1;
            CUR_s10.script = ai_script_cursor_s9;
            ai_substate_clear();
            ai_script_step_done = 1;
            return;
        } else {
            count = 0;
            for (i = 0; i < 4; i++) {
                if (PLAYERS_s10[i].active && PLAYERS_s10[i].health > 0.0f &&
                    PLAYERS_s10[i].team == self->team) {
                    count++;
                }
            }
            if (count) {
                choice = rand() % count;
                count = 0;
                for (i = 0; i < 4; i++) {
                    if (PLAYERS_s10[i].active && PLAYERS_s10[i].health > 0.0f &&
                        PLAYERS_s10[i].team == self->team) {
                        if (count == choice) {
                            selected = &PLAYERS_s10[i];
                        }
                        count++;
                    }
                }
                CUR_s10.target = selected;
                CUR_s10.pos = selected->pos;
                CUR_s10.found = 1;
                CUR_s10.script = ai_script_cursor_s9;
                ai_substate_clear();
                ai_script_step_done = 1;
                return;
            }
            slot = ai_current_player;
        }
    }
    CUR_s10.target = &PLAYERS_s10[slot];
    CUR_s10.pos.x = PLAYERS_s10[slot].pos.x;
    CUR_s10.pos.y = PLAYERS_s10[slot].pos.y;
    CUR_s10.pos.z = PLAYERS_s10[slot].pos.z;
    CUR_s10.found = 1;
    CUR_s10.script = ai_script_cursor_s9;
    ai_substate_clear();
    ai_script_step_done = 1;
}

void ai_select_downed_teammate_target(Actor_s10 *self)
{
    int i;
    int count = 0;
    int choice;
    Actor_s10 *selected;
    for (i = 0; i < 4; i++) {
        if (!PLAYERS_s10[i].active)
            continue;
        if (PLAYERS_s10[i].health == 0.0f) {
            if (PLAYERS_s10[i].team == self->team)
                count++;
        }
    }
    if (count) {
        choice = rand() % count;
        for (count = 0, i = 0; i < 4; i++) {
            if (!PLAYERS_s10[i].active)
                continue;
            if (PLAYERS_s10[i].health == 0.0f) {
                if (PLAYERS_s10[i].team == self->team) {
                    if (count == choice)
                        selected = &PLAYERS_s10[i];
                    count++;
                }
            }
        }
        CUR_s10.target = selected;
        CUR_s10.pos = selected->pos;
        CUR_s10.found = 1;
        CUR_s10.script = ai_script_cursor_s9;
        ai_substate_clear();
        ai_script_step_done = 1;
    } else {
        CUR_s10.found = 0;
        CUR_s10.script = ai_script_cursor_s9;
        ai_substate_clear();
        ai_script_step_done = 1;
    }
}
/* ---- section 11: 10_game_c0bfd48.c ---- */
typedef struct {
    char pad0[8];
    int cursor;
    char pad12[96];
    float x, y, z;
    char pad120[492];
} Script_s11;
extern Script_s11 ai_player_records_s10[];


extern int ai_script_cursor_s10;

/* manual: random planar script offset, followed by shared activation. */
void ai_script_random_offset_resume(void)
{
    ai_player_records_s10[ai_current_player].x = (short)(-500.0f + 10.0f * (rand() % 100));
    ai_player_records_s10[ai_current_player].y = 0.0f;
    ai_player_records_s10[ai_current_player].z = (short)(-500.0f + 10.0f * (rand() % 100));
    ai_player_records_s10[ai_current_player].cursor = ai_script_cursor_s10;
    ai_substate_clear();
    ai_script_step_done = 1;
}

/* manual: zero the script offset and activate its current cursor. */
void ai_script_zero_offset_resume(void)
{
    ai_player_records_s10[ai_current_player].x = 0.0f;
    ai_player_records_s10[ai_current_player].y = 0.0f;
    ai_player_records_s10[ai_current_player].z = 0.0f;
    ai_player_records_s10[ai_current_player].cursor = ai_script_cursor_s10;
    ai_substate_clear();
    ai_script_step_done = 1;
}
/* ---- section 12: 11_game_c0bfe78.c ---- */
typedef struct {
    char pad0[8];
    int cursor;
    char pad12[96];
    float x, y, z;
    char pad120[492];
} Script_s12;
extern Script_s12 ai_player_records_s11[];


extern int ai_script_cursor_s11;
/* manual: choose the camera destination by the object's planar position and height. */
void ai_script_pick_corner_waypoint(ObjectPosition *o)
{
    if (o->position.y < 400.0f) {
        if (o->position.x > -o->position.z - 100.0f) {
            ai_player_records_s11[ai_current_player].x = o->position.x;
            ai_player_records_s11[ai_current_player].y = 0.0f;
            ai_player_records_s11[ai_current_player].z = 300.0f;
        } else {
            ai_player_records_s11[ai_current_player].x = -550.0f;
            ai_player_records_s11[ai_current_player].y = 0.0f;
            ai_player_records_s11[ai_current_player].z = o->position.z;
        }
    } else {
        if (o->position.x > -o->position.z - 100.0f) {
            ai_player_records_s11[ai_current_player].x = o->position.x;
            ai_player_records_s11[ai_current_player].y = 0.0f;
            ai_player_records_s11[ai_current_player].z = -100.0f;
        } else {
            ai_player_records_s11[ai_current_player].x = 50.0f;
            ai_player_records_s11[ai_current_player].y = 0.0f;
            ai_player_records_s11[ai_current_player].z = o->position.z;
        }
    }
    ai_player_records_s11[ai_current_player].cursor = ai_script_cursor_s11;
    ai_substate_clear();
    ai_script_step_done = 1;
}
/* ---- section 13: 12_ai_script_range_steer_commands.c ---- */
typedef Vec3 Vec3_s13;
typedef struct {
    char pad0[63];
    signed char stage;
    char pad40[4];
    signed char area;
} Stage_s13;
extern Stage_s13 game_state_s12;
extern Vec3_s13 *ai_stage_waypoint_tables[];
#define STAGE_s13 game_state_s12
typedef struct Actor_s13 {
    signed char list;
    char pad1[3];
    void (*update)(struct Actor_s13 *);
    char pad8[40 - 8];
    float x;
    float y;
    float z;
    char pad34[4];
    int angle;
    char pad3c[0xa8 - 0x3c];
    signed char ready;
    char pada9[1068 - 0xa9];
    unsigned short input;
    char pad42e[0x3714 - 0x42e];
    signed char active;
} Actor_s13;
typedef struct {
    unsigned char state;
    char pad1[7];
    short *script;
    char padc[12];
    unsigned short timer;
    char pad1a[12];
    short side;
    char pad28[32];
    union {
        int full;
        short low;
    } heading;
    char pad4c[32];
    float tx;
    float ty;
    float tz;
    Actor_s13 *target;
    char pad7c[612 - 124];
} Record_s13;
extern Record_s13 ai_player_records_s12[];


extern short *ai_script_cursor_s12;
#define RECORD_s13 ai_player_records_s12[(unsigned short)ai_current_player]
#define DONE_s13 ai_script_step_done


void ai_script_select_stage_waypoint(Actor_s13 *o)
{
    if (STAGE_s13.stage == 1 && STAGE_s13.area == 1 && o->y < 3000.0f) {
        RECORD_s13.tx = 900.0f;
        RECORD_s13.ty = 3300.0f;
        RECORD_s13.tz = (rand() % 160 - 80) * 10.0f;
    } else {
        Vec3_s13 *row = ai_stage_waypoint_tables[STAGE_s13.stage];
        int a = STAGE_s13.area;
        RECORD_s13.tx = row[a].x;
        RECORD_s13.ty = row[a].y;
        RECORD_s13.tz = row[a].z;
    }
    DONE_s13 = 1;
    ai_substate_clear();
    RECORD_s13.script = ai_script_cursor_s12;
}

void ai_script_step_target_range_band(Actor_s13 *o)
{
    register int angle = actor_predict_target_heading(o);
    register Record_s13 *tab = ai_player_records_s12;
    short away, side, toward;
    int x;
    if ((unsigned short)(angle - tab[ai_current_player].heading.low + 0x1000) < 0x2000)
        angle = tab[ai_current_player].heading.full;
    else
        tab[ai_current_player].heading.full = angle;
    toward = actor_heading_direction_mask(angle);
    away = actor_heading_direction_mask(angle + 0x8000);
    side = *ai_script_cursor_s12++;
    x = ai_target_entity_planar_distance(o);
    switch (tab[ai_current_player].state) {
    case 0:
        DONE_s13 = 0;
        tab[ai_current_player].state++;
    case 1: {
        short sx = (short)x;
        DONE_s13 = 0;
        if (side < sx - 20) {
            o->input |= toward;
            return;
        }
        if (side > sx + 20) {
            o->input |= away;
            return;
        }
    }
        tab[ai_current_player].state++;
        goto out;
    case 2:
        DONE_s13 = 1;
        ai_substate_clear();
        tab[ai_current_player].script = ai_script_cursor_s12;
        break;
    }
out:;
}

void ai_script_step_approach_to_height(Actor_s13 *o)
{
    short depth = *ai_script_cursor_s12++;
    int angle = actor_get_cached_target_heading(o);
    short toward, away;
    int x;
    if ((unsigned short)(angle - RECORD_s13.heading.low + 0x1000) < 0x2000)
        angle = RECORD_s13.heading.full;
    else
        RECORD_s13.heading.full = angle;
    toward = actor_heading_direction_mask(angle);
    away = actor_heading_direction_mask(angle + 0x8000);
    x = ai_target_entity_planar_distance(o);
    switch (RECORD_s13.state) {
    case 0:
        DONE_s13 = 0;
        RECORD_s13.state++;
    case 1:
        DONE_s13 = 0;
        if ((short)x - 10 > 0)
            o->input |= toward;
        if ((short)x + 10 < 0)
            o->input |= away;
        if (o->y >= depth) {
            RECORD_s13.state++;
        }
        return;
    case 2:
        DONE_s13 = 1;
        ai_substate_clear();
        RECORD_s13.script = ai_script_cursor_s12;
        break;
    }
}

void ai_script_step_timed_heading_move(Actor_s13 *o)
{
    short duration = *ai_script_cursor_s12++;
    int angle = actor_predict_target_heading(o);
    short toward, away;
    if ((unsigned short)(angle - RECORD_s13.heading.low + 0x1000) < 0x2000)
        angle = RECORD_s13.heading.full;
    else
        RECORD_s13.heading.full = angle;
    toward = actor_heading_direction_mask(angle);
    away = actor_heading_direction_mask(angle + 0x8000);
    switch (RECORD_s13.state) {
    case 0:
        DONE_s13 = 0;
        if (!duration)
            duration = 1;
        if (duration > 0) {
            RECORD_s13.timer = duration;
            RECORD_s13.side = 1;
        } else {
            RECORD_s13.timer = -duration;
            RECORD_s13.side = 0;
        }
        RECORD_s13.state++;
    case 1:
        DONE_s13 = 0;
        if (RECORD_s13.side)
            o->input |= toward;
        else
            o->input |= away;
        if (--RECORD_s13.timer == 0)
            RECORD_s13.state++;
        break;
    case 2:
        DONE_s13 = 1;
        ai_substate_clear();
        RECORD_s13.script = ai_script_cursor_s12;
        break;
    }
}
/* ---- section 14: 13_ai_script_movement_commands.c ---- */
typedef struct Actor_s14 Actor_s14;
struct Actor_s14 {
    signed char active;
    char pad01[3];
    void *handler;
    char pad08[0xa0];
    signed char visible;
    char pada9[0x42c - 0xa9];
    unsigned short input, held_input;
    char pad430[0x3714 - 0x430];
    signed char ready;
    char pad3715[0x377c - 0x3715];
    Actor_s14 *held_target;
};

typedef struct {
    unsigned char phase;
    char pad01[7];
    short *resume;
    char pad0c[12];
    unsigned short timer;
    char pad1a[12];
    short forward;
    char pad28[32];
    union {
        int full;
        short low;
    } heading;
    char pad4c[44];
    Actor_s14 *target;
    char pad7c[0x264 - 0x7c];
} CommandSlot_s14;

extern CommandSlot_s14 ai_player_records_s13[];

extern short *ai_script_cursor_s13;


#define SLOT_s14 (ai_player_records_s13[(unsigned short)ai_current_player])

void ai_script_step_approach_distance(Actor_s14 *actor)
{
    int heading = actor_predict_target_heading(actor);
    int direction;
    if ((unsigned short)(heading - SLOT_s14.heading.low + 0x1000) < 0x2000)
        heading = SLOT_s14.heading.full;
    else
        SLOT_s14.heading.full = heading;
    direction = actor_heading_direction_mask(
        (int)((float)(*ai_script_cursor_s13++) * 65536.0f / 360.0f) + heading);
    switch (SLOT_s14.phase) {
    case 0:
        ai_script_step_done = 0;
        SLOT_s14.timer = 1;
        SLOT_s14.phase++;
        break;
    case 1:
        ai_script_step_done = 0;
        if (--SLOT_s14.timer == 0)
            SLOT_s14.phase++;
        break;
    case 2:
        ai_script_step_done = 0;
        actor->input |= direction;
        SLOT_s14.phase++;
        break;
    case 3:
        ai_script_step_done = 0;
        SLOT_s14.phase++;
        break;
    case 4:
        ai_script_step_done = 0;
        actor->input |= direction;
        SLOT_s14.phase++;
        /* fall through */
    case 5:
        ai_script_step_done = 1;
        ai_substate_clear();
        SLOT_s14.resume = ai_script_cursor_s13;
        return;
    default:
        return;
    }
}

void ai_script_step_hold_distance(Actor_s14 *actor)
{
    int heading = actor_predict_target_heading(actor);
    int forward, backward;
    short distance, command;
    if ((unsigned short)(heading - SLOT_s14.heading.low + 4096) < 8192)
        heading = SLOT_s14.heading.full;
    else
        SLOT_s14.heading.full = heading;
    forward = actor_heading_direction_mask(heading);
    backward = actor_heading_direction_mask(heading + 32768);
    command = *ai_script_cursor_s13++;
    distance = ai_target_entity_planar_distance(actor);
    if (!SLOT_s14.target)
        goto finish;
    if (SLOT_s14.target->active == 0) {
        if (!SLOT_s14.target->ready)
            goto finish;
    } else {
        if (!SLOT_s14.target->handler || !SLOT_s14.target->visible)
            goto finish;
    }
    switch (SLOT_s14.phase) {
    case 0:
        ai_script_step_done = 0;
        if (command < distance - 20) {
            actor->input |= forward;
            return;
        }
        if (command > distance + 20) {
            actor->input |= backward;
            return;
        }
        if (command < distance - 10)
            actor->input |= forward;
        if (command > distance + 10)
            actor->input |= backward;
        SLOT_s14.phase++;
        break;
    case 1:
    finish:
        ai_script_step_done = 1;
        ai_substate_clear();
        SLOT_s14.resume = ai_script_cursor_s13;
        break;
    }
}

void ai_script_step_chase_held_target(Actor_s14 *actor)
{
    int heading = actor_predict_target_heading(actor);
    int direction;
    if ((unsigned short)(heading - SLOT_s14.heading.low + 4096) < 8192)
        heading = SLOT_s14.heading.full;
    else
        SLOT_s14.heading.full = heading;
    direction = actor_heading_direction_mask(heading);
    if (!SLOT_s14.target)
        goto finish;
    if (SLOT_s14.target->active == 0) {
        if (!SLOT_s14.target->ready)
            goto finish;
    } else {
        if (!SLOT_s14.target->handler || !SLOT_s14.target->visible)
            goto finish;
    }
    switch (SLOT_s14.phase) {
    case 0:
        ai_script_step_done = 0;
        actor->input |= direction;
        if (SLOT_s14.target != actor->held_target)
            break;
        SLOT_s14.phase++;
        break;
    case 1:
    finish:
        ai_script_step_done = 1;
        ai_substate_clear();
        SLOT_s14.resume = ai_script_cursor_s13;
        break;
    }
}

void ai_script_step_face_target_heading(Actor_s14 *actor)
{
    int mask = actor_heading_direction_mask(actor_get_cached_target_heading(actor));
    switch (SLOT_s14.phase) {
    case 0:
        ai_script_step_done = 0;
        SLOT_s14.timer = 5;
        SLOT_s14.phase++;
        /* fall through */
    case 1:
        ai_script_step_done = 0;
        actor->input |= mask;
        if (--SLOT_s14.timer == 0)
            SLOT_s14.phase++;
        break;
    case 2:
        ai_script_step_done = 0;
        actor->input |= mask | 0x80;
        SLOT_s14.phase++;
        break;
    case 3:
        ai_script_step_done = 1;
        ai_substate_clear();
        SLOT_s14.resume = ai_script_cursor_s13;
        break;
    }
}

void ai_script_step_timed_strafe_move(Actor_s14 *actor)
{
    short duration = *ai_script_cursor_s13++;
    short *flag;
    int angle = actor_get_cached_target_heading(actor);
    unsigned short first = actor_heading_direction_mask(angle);
    unsigned short second = actor_heading_direction_mask(angle + 0x8000);
    flag = &ai_script_step_done;
    switch (SLOT_s14.phase) {
    case 0:
        *flag = 0;
        if (!duration)
            duration = 1;
        if (duration > 0) {
            SLOT_s14.timer = duration;
            SLOT_s14.forward = 1;
        } else {
            SLOT_s14.timer = -duration;
            SLOT_s14.forward = 0;
        }
        SLOT_s14.phase++;
        /* fall through */
    case 1:
        *flag = 0;
        if (SLOT_s14.forward)
            actor->input |= first + 0x100;
        else
            actor->input |= second + 0x100;
        if (--SLOT_s14.timer == 0)
            SLOT_s14.phase++;
        break;
    case 2:
        *flag = 0;
        ai_substate_clear();
        SLOT_s14.resume = ai_script_cursor_s13;
        break;
    }
}

void ai_script_step_wait_timer(Actor_s14 *actor)
{
    short buttons = *ai_script_cursor_s13++;
    switch (SLOT_s14.phase) {
    case 0:
        ai_script_step_done = 0;
        if (actor->held_input & (unsigned short)buttons)
            break;
        SLOT_s14.phase++;
        /* fall through */
    case 1:
        ai_script_step_done = 0;
        actor->input |= buttons;
        SLOT_s14.phase++;
        break;
    case 2:
        ai_script_step_done = 1;
        ai_substate_clear();
        SLOT_s14.resume = ai_script_cursor_s13;
        break;
    }
}
/* ---- section 15: 14_ai_script_heading_gate.c ---- */
typedef struct {
    char pad[0x42c];
    unsigned short mask;
    unsigned short gate;
} Actor_s15;
extern AiPlayerRecord ai_player_records_s14[];


extern short *ai_script_cursor_s14;
extern char ai_player_saved_script_cursors[];

void ai_script_step_heading_gate(Actor_s15 *actor)
{
    AiPlayerRecord *table = ai_player_records_s14;
    unsigned char *idx = &ai_current_player;
    int mask;
    int script;

    mask = actor_heading_direction_mask(actor_predict_target_heading(actor));
    script = *ai_script_cursor_s14++;
    switch (table[*idx].state) {
    case 0:
        ai_script_step_done = 0;
        if ((actor->gate & (unsigned short)script) != 0) {
            actor->mask |= mask;
            break;
        }
        table[*idx].state++;
    case 1:
        ai_script_step_done = 0;
        actor->mask |= mask;
        table[*idx].state++;
        break;
    case 2:
        ai_script_step_done = 0;
        actor->mask |= mask;
        table[*idx].state++;
        break;
    case 3:
        ai_script_step_done = 0;
        actor->mask |= (mask | script);
        table[*idx].state++;
        break;
    case 4:
        ai_script_step_done = 1;
        ai_substate_clear();
        table[*idx].script = (int)ai_script_cursor_s14;
        break;
    }
}

void ai_script_save_cursor_if_active(Actor_s15 *actor)
{
    if (*(char *)((char *)actor + 0x3715) == 0) {
        *(int *)(ai_player_saved_script_cursors + ai_current_player * 612) =
            (int)ai_script_cursor_s14;
        ai_substate_clear();
        ai_script_step_done = 1;
    } else {
        ai_script_step_done = 0;
    }
}
/* ---- section 16: 15_match_0c0c0d7e.c ---- */
typedef struct Fighter_s16 {
    char pad[0x3715];
    signed char action;
    char pad3716[0x3735 - 0x3716];
    unsigned char level;
    char pad3736;
    signed char limit;
    char pad3738[0x3760 - 0x3738];
    struct Fighter_s16 *opponent;
} Fighter_s16;
extern AiPlayerRecord ai_player_records_s15[];


extern int ai_script_cursor_s15;

void ai_script_check_ready_action(Fighter_s16 *p)
{
    if (p->action == 0 || p->action == 3 || p->action == 1 || p->action == 5 || p->action == 13 ||
        p->action == 27) {
        ai_script_step_done = 1;
        ai_substate_clear();
        ai_player_records_s15[ai_current_player].script = ai_script_cursor_s15;
    } else {
        ai_script_step_done = 0;
    }
}

void ai_script_condition_noop(void)
{
}

void ai_script_check_level_over_limit(Fighter_s16 *p)
{
    if (p->level > p->limit) {
        ai_script_step_done = 1;
        ai_substate_clear();
        ai_player_records_s15[ai_current_player].script = ai_script_cursor_s15;
    } else {
        ai_script_step_done = 0;
    }
}

void ai_script_check_opponent_free(Fighter_s16 *p)
{
    if (p->opponent->action != 32 && p->opponent->action != 16 && p->opponent->action != 14 &&
        p->opponent->action != 15) {
        ai_player_records_s15[ai_current_player].script = ai_script_cursor_s15;
        ai_substate_clear();
        ai_script_step_done = 1;
    } else {
        ai_script_step_done = 0;
    }
}
/* ---- section 17: 16_match_0c0c0e84.c ---- */
typedef struct Actor_s17 {
    char pad[0x2c];
    float y;
    char pad30[0x50 - 0x30];
    float rise;
} Actor_s17;
typedef struct {
    unsigned char state;
    char pad1[7];
    int script;
    char padc[10];
    unsigned short wait;
    char pad18[0x78 - 0x18];
    Actor_s17 *target;
    char pad7c[612 - 0x7c];
} Record_s17;
extern Record_s17 ai_player_records_s16[];


extern int ai_script_cursor_s16;

void ai_script_check_above_target(Actor_s17 *o)
{
    Record_s17 *r = &ai_player_records_s16[ai_current_player];
    if ((short)(o->y - r->target->y) > 0 || o->rise < 1.0f) {
        r->script = ai_script_cursor_s16;
        ai_substate_clear();
        ai_script_step_done = 1;
    } else {
        ai_script_step_done = 0;
    }
}

void ai_script_wait_noop(void)
{
}

void ai_script_wait_frames(void)
{
    short wait = *(short *)((ai_script_cursor_s16 += 2) - 2);
    switch (ai_player_records_s16[ai_current_player].state) {
    case 0:
        ai_script_step_done = 0;
        ai_player_records_s16[ai_current_player].wait = wait;
        ai_player_records_s16[ai_current_player].state++;
    case 1:
        ai_script_step_done = 0;
        if (--ai_player_records_s16[ai_current_player].wait == 0)
            ai_player_records_s16[ai_current_player].state++;
        break;
    case 2:
        ai_script_step_done = 1;
        ai_substate_clear();
        ai_player_records_s16[ai_current_player].script = ai_script_cursor_s16;
        break;
    }
}
/* ---- section 18: 17_best.c ---- */
typedef struct {
    char pad[1068];
    short input;
    char pad42e[0x3715 - 0x42e];
    signed char kind;
} Object_s18;
extern AiPlayerRecord ai_player_records_s17[];


extern int ai_script_cursor_s17;
extern unsigned int game_frame_counter;

void ai_script_step_orbit_distance(Object_s18 *o)
{
    short target, distance;
    int angle, lower, upper;
    target = *(short *)((ai_script_cursor_s17 += 2) - 2);
    distance = ai_target_entity_planar_distance(o);
    switch (ai_player_records_s17[ai_current_player].state) {
    case 0:
        ai_script_step_done = 0;
        ai_player_records_s17[ai_current_player].side = rand() % 2;
        ai_player_records_s17[ai_current_player].state++;
    case 1:
        ai_script_step_done = 0;
        angle = actor_predict_target_heading(o);
        if (ai_player_records_s17[ai_current_player].side) {
            actor_heading_direction_mask(angle + 0x4000);
            upper = actor_heading_direction_mask(angle + 0x5555);
            lower = actor_heading_direction_mask(angle + 0x2aaa);
        } else {
            actor_heading_direction_mask(angle + 0xc000);
            upper = actor_heading_direction_mask(angle + 0xaaaa);
            lower = actor_heading_direction_mask(angle + 0xd555);
        }
        if (target < distance - 10) {
            o->input |= lower;
            return;
        }
        if (target > distance + 10) {
            o->input |= upper;
            return;
        }
        ai_player_records_s17[ai_current_player].state++;
        break;
    case 2:
        ai_script_step_done = 1;
        ai_substate_clear();
        ai_player_records_s17[ai_current_player].script = ai_script_cursor_s17;
        break;
    }
}

void ai_script_step_quadrant_orbit(Object_s18 *o)
{
    short target, distance;
    int angle, lower, upper;
    target = *(short *)((ai_script_cursor_s17 += 2) - 2);
    distance = ai_target_entity_planar_distance(o);
    switch (ai_player_records_s17[ai_current_player].state) {
    case 0:
        ai_script_step_done = 0;
        ai_player_records_s17[ai_current_player].state++;
    case 1:
        ai_script_step_done = 0;
        angle = actor_predict_target_heading(o);
        ai_player_records_s17[ai_current_player].side = (short)(game_frame_counter % 80) / 20;
        switch (ai_player_records_s17[ai_current_player].side) {
        case 0:
            lower = actor_heading_direction_mask(angle);
            upper = actor_heading_direction_mask(angle + 0x8000);
            break;
        case 1:
            lower = actor_heading_direction_mask(angle + 0x4000);
            upper = actor_heading_direction_mask(angle + 0xc000);
            break;
        case 2:
            lower = actor_heading_direction_mask(angle);
            upper = actor_heading_direction_mask(angle + 0x8000);
            break;
        case 3:
            lower = actor_heading_direction_mask(angle - 0x4000);
            upper = actor_heading_direction_mask(angle + 0x4000);
            break;
        }
        if (target < distance - 10) {
            o->input |= lower;
            return;
        }
        if (target > distance + 10) {
            o->input |= upper;
            return;
        }
        ai_player_records_s17[ai_current_player].state++;
        break;
    case 2:
        ai_script_step_done = 1;
        ai_substate_clear();
        ai_player_records_s17[ai_current_player].script = ai_script_cursor_s17;
        break;
    }
}

void ai_script_step_flank_distance(Object_s18 *o)
{
    short target, distance;
    int angle, lower, upper;
    target = *(short *)((ai_script_cursor_s17 += 2) - 2);
    distance = ai_target_entity_planar_distance(o);
    switch (ai_player_records_s17[ai_current_player].state) {
    case 0:
        ai_script_step_done = 0;
        ai_player_records_s17[ai_current_player].side = rand() % 2;
        ai_player_records_s17[ai_current_player].duration = 1;
        if (o->kind == 21) {
            ai_player_records_s17[ai_current_player].state = 4;
            break;
        }
        ai_player_records_s17[ai_current_player].state++;
        break;
    case 1:
        ai_script_step_done = 0;
        if (--ai_player_records_s17[ai_current_player].duration != 0)
            break;
        ai_player_records_s17[ai_current_player].state++;
        break;
    case 2:
        ai_script_step_done = 0;
        angle = actor_predict_target_heading(o);
        if (ai_player_records_s17[ai_current_player].side) {
            upper = actor_heading_direction_mask(angle + 0x6000);
            lower = actor_heading_direction_mask(angle + 0x2000);
        } else {
            upper = actor_heading_direction_mask(angle + 0xa000);
            lower = actor_heading_direction_mask(angle + 0xe000);
        }
        if (target < distance - 10)
            o->input |= lower;
        if (target > distance + 10)
            o->input |= upper;
        ai_player_records_s17[ai_current_player].state++;
        break;
    case 3:
        ai_script_step_done = 0;
        ai_player_records_s17[ai_current_player].state++;
        break;
    case 4:
        ai_script_step_done = 0;
        angle = actor_predict_target_heading(o);
        if (ai_player_records_s17[ai_current_player].side) {
            upper = actor_heading_direction_mask(angle + 0x6000);
            lower = actor_heading_direction_mask(angle + 0x2000);
        } else {
            upper = actor_heading_direction_mask(angle + 0xa000);
            lower = actor_heading_direction_mask(angle + 0xe000);
        }
        if (target < distance - 10) {
            o->input |= lower;
            return;
        }
        if (target > distance + 10) {
            o->input |= upper;
            return;
        }
        lower = actor_heading_direction_mask(angle);
        o->input |= lower;
        ai_player_records_s17[ai_current_player].state++;
        break;
    case 5:
        ai_script_step_done = 1;
        ai_substate_clear();
        ai_player_records_s17[ai_current_player].script = ai_script_cursor_s17;
        break;
    }
}

void ai_script_step_quadrant_flank(Object_s18 *o)
{
    short target, distance;
    int angle, lower, upper;
    target = *(short *)((ai_script_cursor_s17 += 2) - 2);
    distance = ai_target_entity_planar_distance(o);
    switch (ai_player_records_s17[ai_current_player].state) {
    case 0:
        ai_script_step_done = 0;
        ai_player_records_s17[ai_current_player].duration = 1;
        if (o->kind == 21) {
            ai_player_records_s17[ai_current_player].state = 4;
            break;
        }
        ai_player_records_s17[ai_current_player].state++;
        break;
    case 1:
        ai_script_step_done = 0;
        if (--ai_player_records_s17[ai_current_player].duration != 0)
            break;
        ai_player_records_s17[ai_current_player].state++;
        break;
    case 2:
        ai_script_step_done = 0;
        angle = actor_predict_target_heading(o);
        ai_player_records_s17[ai_current_player].side = (short)(game_frame_counter % 80) / 20;
        switch (ai_player_records_s17[ai_current_player].side) {
        case 0:
            lower = actor_heading_direction_mask(angle);
            upper = actor_heading_direction_mask(angle + 0x8000);
            break;
        case 1:
            lower = actor_heading_direction_mask(angle + 0x2000);
            upper = actor_heading_direction_mask(angle + 0xa000);
            break;
        case 2:
            lower = actor_heading_direction_mask(angle);
            upper = actor_heading_direction_mask(angle + 0x8000);
            break;
        case 3:
            lower = actor_heading_direction_mask(angle - 0x2000);
            upper = actor_heading_direction_mask(angle + 0x6000);
            break;
        }
        if (target < distance - 10)
            o->input |= lower;
        if (target > distance + 10)
            o->input |= upper;
        ai_player_records_s17[ai_current_player].state++;
        break;
    case 3:
        ai_script_step_done = 0;
        ai_player_records_s17[ai_current_player].state++;
        break;
    case 4:
        ai_script_step_done = 0;
        angle = actor_predict_target_heading(o);
        ai_player_records_s17[ai_current_player].side = (short)(game_frame_counter % 80) / 20;
        switch (ai_player_records_s17[ai_current_player].side) {
        case 0:
            lower = actor_heading_direction_mask(angle);
            upper = actor_heading_direction_mask(angle + 0x8000);
            break;
        case 1:
            lower = actor_heading_direction_mask(angle + 0x2000);
            upper = actor_heading_direction_mask(angle + 0xa000);
            break;
        case 2:
            lower = actor_heading_direction_mask(angle);
            upper = actor_heading_direction_mask(angle + 0x8000);
            break;
        case 3:
            lower = actor_heading_direction_mask(angle - 0x2000);
            upper = actor_heading_direction_mask(angle + 0x6000);
            break;
        }
        if (target < distance - 10) {
            o->input |= lower;
            return;
        }
        if (target > distance + 10) {
            o->input |= upper;
            return;
        }
        lower = actor_heading_direction_mask(angle);
        o->input |= lower;
        ai_player_records_s17[ai_current_player].state++;
        break;
    case 5:
        ai_script_step_done = 1;
        ai_substate_clear();
        ai_player_records_s17[ai_current_player].script = ai_script_cursor_s17;
        break;
    }
}
