/* @unit 0c07c4b0-0c085eac @fill 00 -extra=a=400 */
#include "ps2_item_tables.h"
#include "ps2_actor_tables.h"
#include "ps2_math.h"
#include "ps2_effect.h"
#include "ps2_render.h"
#include "ps2_actor.h"
#include "ps2_camera.h"
#include "ps2_item.h"
#include "ps2_stage.h"
#include "ps2_menu.h"
typedef struct {
    char pad[0x198];
    int meter;
} MeterState_s1;
typedef Vec3 Vector_s2;
typedef struct Actor_s2 Actor_s2;
struct Actor_s2 {
    char pad0[40];
    Vector_s2 position;
    char pad52[4];
    int heading;
    char pad60[292];
    float speed;
    char pad356[14157 - 356];
    signed char held_count;
    signed char items[3];
    char pad3751[0x3774 - 0x3751];
    Actor_s2 *target;
};
typedef struct Player_s3 Player_s3;
typedef struct {
    char pad0[1052];
    unsigned char kind;
    char pad1053[5];
    signed char owner_mask;
} Item_s3;
typedef struct {
    char visible, reserved[143];
} Part_s3;
typedef struct {
    void *pad0[15];
    char *left;
    void *pad64[2];
    char *right;
} ActorParts_s3;
struct Player_s3 {
    char pad0[1];
    signed char index;
    char pad2[194];
    ActorParts_s3 parts;
    char pad272[80];
    float height;
    char pad356[738];
    signed char part_a, part_b;
    char pad1096[10112];
    Part_s3 row_a[2][5];
    Part_s3 row_b[2][5];
    char pad14088[18];
    signed char row;
    char pad14107[2];
    signed char form;
    char pad14110[3];
    unsigned char state;
    char pad14114[53];
    signed char reaction;
    char pad14168[16];
    Item_s3 *item;
    char pad14188[210];
    short timeout;
    char pad14400[160];
    float offset;
    signed char offset_time;
};
typedef Vec3 Vec3_s4;
typedef struct {
    char pad00[0x28];
    Vec3_s4 position;
    char pad34[0x168 - 0x34];
    float floor_y;
    char pad16c[12];
    Vec3_s4 velocity;
    char pad184[0x3715 - 0x184];
    signed char action;
    char pad3716[0x376c - 0x3716];
    int contact;
    char pad3770[0x37c0 - 0x3770];
    float ledge_y;
    char pad37c4[0x3842 - 0x37c4];
    short ledge[2];
} Actor_s4;
typedef Vec3 Vec3_s5;
typedef struct {
    unsigned char pad0[0x28];
    Vec3_s5 position;
    unsigned char pad34[0x18];
    Vec3_s5 direction;
    unsigned char pad58[0x36c9];
    signed char suppress_check;
} Actor_s5;
typedef struct {
    unsigned int flags;
    Actor_s5 *actor;
} NearbyActor_s5;
#define ABSF_s5(x) ((x) < 0.0f ? -(x) : (x))
typedef Vec3 Vec3_s6;
typedef struct {
    float near_distance, middle_distance, far_distance;
    int near_angle, middle_angle, far_angle;
} TargetRange_s6;
typedef struct {
    char pad0[4];
    unsigned char length, flags;
    char pad6[2];
} AnimFrame_s6;
typedef struct {
    int count;
    AnimFrame_s6 *frames;
} AnimBank_s6;
typedef struct Model_s6 {
    char pad0[0x74 - 0x0];
    short first[1];
    char pad76[0x7e - 0x76];
    signed char bank[1];
    char pad7f[0x80 - 0x7f];
} Model_s6;
typedef struct GameState_s6 {
    char pad0[0x68 - 0x0];
    unsigned int frame;
    char pad6c[0x166 - 0x6c];
    signed char f166;
    char pad167[0x16b - 0x167];
    signed char f16b;
    char pad16c[0x170 - 0x16c];
} GameState_s6;
typedef Vec3 Vec3_s7;
typedef union {
    short angle;
    int heading;
    char pad[760];
} CamEntry_s7;
typedef struct Actor_s7 Actor_s7;
struct Actor_s7 {
    char pad_00[1];
    signed char player_id;
    signed char char_type;
    char pad_03[37];
    Vec3_s7 pos;
    char pad_34[4];
    int heading;
    char pad_3c[248];
    signed char field_134;
    signed char team;
    char pad_136[758];
    unsigned short pad_input;
    unsigned short field_42e;
    unsigned short pad_trig;
    char pad_432[13027];
    signed char state;
    char pad_3716[1];
    signed char next_state;
    signed char next_sub;
    char pad_3719[4];
    signed char ground_type;
    char pad_371e[12];
    signed char target_id;
    char pad_372b[10];
    unsigned char state_timer;
    char pad_3736[17];
    signed char floor_timer;
    signed char evade_flag;
    char pad_3749[23];
    Actor_s7 *target;
    Actor_s7 *sub_target;
    char pad_3768[4];
    int lock_flag;
    char pad_3770[16];
    float target_dist;
    char pad_3784[12];
    float floor_y;
    char pad_3794[32];
    float water_y;
    char pad_37b8[84];
    Vec3_s7 goal_pos;
};
#define FABS_s7(x) ((x) < 0.0f ? -(x) : (x))
#define B_s8(p, o) (*(signed char *)((char *)(p) + (o)))
#define S_s8(p, o) (*(short *)((char *)(p) + (o)))
typedef struct {
    char pad[36];
    short marker;
} SpawnedEffect_s8;
typedef struct {
    char pad[0x38b4];
    signed char kind;
    char unused;
    short marker;
    short time;
    short extra;
} LastSlot_s8;
#define P_s8(p, o) (*(char **)((char *)(p) + (o)))
#define F_s8(p, o) (*(float *)((char *)(p) + (o)))
typedef struct {
    signed char mode;
    char pad1[3];
    signed char busy;
    char pad5[43];
    signed char count, stones[3];
} PickupState_s8;
typedef struct {
    unsigned char id;
    signed char state;
    char pad[6];
    signed char value;
} PickupItem_s8;
typedef Vec3 PickupVector_s8;
typedef struct {
    char pad0;
    signed char id;
    char pad2[0x371e];
    signed char flag;
} ScorePlayer_s8;
typedef struct Collectible_s8 Collectible_s8;
struct Collectible_s8 {
    char prefix[12];
    Collectible_s8 *next;
    char to_status[14];
    short category;
    char status_padding[4];
    short marker;
    char marker_padding[2];
    PickupVector_s8 position;
    char to_matrix[112];
    char *matrix;
    char to_item[884];
    PickupItem_s8 item;
};
typedef struct {
    char prefix;
    signed char player_id;
    char to_position[38];
    PickupVector_s8 position;
    char to_energy[300];
    float energy;
    char to_pickup[0x371d - 0x164];
    PickupState_s8 pickup;
} PickupPlayer_s8;
typedef struct {
    char *ptr;
    char pad[0x3938 - 4];
} PlayerNodeSlot_s8;
typedef struct {
    signed char quiet;
    char pad[0x3938 - 1];
} RespawnSfxSlot_s8;
typedef struct {
    unsigned int frame[5];
} Frame_s9;
typedef struct {
    char pad0;
    signed char player;
    char pad2[302];
    signed char pending;
    unsigned char phase;
    char pad132[2];
    unsigned char animation;
    char pad135;
    unsigned char delay;
    char pad137[733];
    Frame_s9 *frames;
    char pad418[4];
    unsigned char kind;
    char pad41d[7];
    signed char variant;
    char pad425[11];
    unsigned short animation_flags;
    char pad432[13334];
    unsigned int active_flags;
} Actor_s9;
typedef struct {
    signed char bank;
    char pad[14647];
} PlayerBank_s9;
typedef Vec3 Position_s10;
typedef struct {
    unsigned char b[20];
} AnimEntry_s10;
typedef struct Player_s10 {
    char pad0[2];
    signed char kind;
    char pad3[0x14 - 0x3];
    signed char mode;
    char pad15[0x28 - 0x15];
    Position_s10 pos;
    char pad34[0x131 - 0x34];
    unsigned char anim_flag;
    char pad132[0x134 - 0x132];
    unsigned char anim_id;
    char pad135;
    unsigned char anim_frame;
    char pad137[0x160 - 0x137];
    float health;
    char pad164[0x414 - 0x164];
    AnimEntry_s10 *anim;
    char pad418[0x3714 - 0x418];
    signed char active;
    signed char state;
    char pad3716[0x3719 - 0x3716];
    signed char team;
    char pad371a[0x371d - 0x371a];
    signed char hold_kind;
    char pad371e[0x3721 - 0x371e];
    unsigned char action;
    char pad3722[0x374a - 0x3722];
    signed char hidden;
    char pad374b[0x3760 - 0x374b];
    struct Player_s10 *enemy;
    struct Player_s10 *ally;
    char pad3768[0x377c - 0x3768];
    struct Player_s10 *target;
    float enemy_distance;
    float ally_distance;
    char pad3788[0x380c - 0x3788];
    Position_s10 target_pos;
    char pad3818[0x3938 - 0x3818];
} Player_s10;
typedef struct {
    char pad0[0x166];
    signed char forced;
    char pad167[0x16b - 0x167];
    signed char forced_index;
} TargetState_s10;
typedef struct {
    AnimEntry_s10 *def[25];
} AnimTable_s10;
typedef Vec3 Vec3_s11;
typedef struct {
    char pad0[0x8c];
    float frame;
    float blend;
} Model_s11;
typedef struct {
    unsigned short key, frame;
    signed char kind, b5, b6, b7;
} FrameCue_s11;
typedef struct {
    signed char direct;
    unsigned char index;
    signed char player1;
    unsigned char group1, frame1;
    signed char player2;
    unsigned char group2, frame2;
} AnimSlot_s11;
typedef struct {
    char pad0[2];
    signed char player1;
    unsigned char group1, frame1;
    signed char player2;
    unsigned char group2, frame2;
    signed char alt_player1;
    unsigned char alt_group1, alt_frame1;
    signed char alt_player2;
    unsigned char alt_group2, alt_frame2;
} KindAnims_s11;
typedef struct {
    union {
        int heading;
        short angle;
    } u;
    char pad4[0x2f8 - 4];
} PadState_s11;
typedef struct Actor_s11 {
    signed char active, player, kind;
    char pad3[0x28 - 0x3];
    Vec3_s11 position;
    char pad34[0x38 - 0x34];
    int heading;
    char pad3c[0xc4 - 0x3c];
    struct Parts_s11 {
        char pad0[0xfc - 0xc4];
        signed char *flag_fc, *flag_100;
        char pad104[0x108 - 0x104];
        signed char *flag_108, *flag_10c;
        char pad110[0x118 - 0x110];
    } parts;
    Model_s11 *models[2];
    char pad120[0x428 - 0x120];
    unsigned short stick_heading;
    short stick_override;
    unsigned short held_buttons;
    char pad42e[0x430 - 0x42e];
    unsigned short pressed_buttons;
    char pad432[0x445 - 0x432];
    signed char cue_a, cue_b, cue_c;
    char pad448[0x371a - 0x448];
    signed char b371a;
    char pad371b[0x371c - 0x371b];
    signed char b371c;
    char pad371d[0x3721 - 0x371d];
    unsigned char anim_set;
    char pad3722[0x3753 - 0x3722];
    signed char anim_player, anim_player2;
    char pad3755[0x37a0 - 0x3755];
    float rise_accel, rise_speed;
    char pad37a8[0x37b0 - 0x37a8];
    float blend;
    char pad37b4[0x3818 - 0x37b4];
    unsigned short anim_key, anim_key2;
} Actor_s11;
typedef Vec3 Vector_s11;
typedef struct Shape_s11 Shape_s11;
typedef struct {
    signed char active, player, variant;
    char pad3[37];
    Vector_s11 position;
    char pad52[14109 - 52];
    signed char landing;
    char pad14110[4];
    signed char air_frames;
    char pad14115[14244 - 14115];
    float f14244;
    char pad14248[12];
    float ground;
} LandingActor_s11;
typedef struct {
    signed char id;
    char pad1[3];
    unsigned int buttons;
    int lock;
    char padc[4];
} CommandEntry_s11;
typedef struct {
    signed char active, player, kind;
    char pad3[0x28 - 0x3];
    float x, y, z;
    char pad34[0x42c - 0x34];
    unsigned short held;
    char pad42e[0x430 - 0x42e];
    unsigned short pressed;
    char pad432[0x3715 - 0x432];
    signed char action, form;
    char pad3717[0x371c - 0x3717];
    signed char speed_set;
    char pad371d[0x3731 - 0x371d];
    signed char locked, busy, command_set;
    char pad3734[0x3834 - 0x3734];
    unsigned short extra_pressed;
    char pad3836[0x38dd - 0x3836];
    signed char guard_frames;
} MoveActor_s11;
typedef struct {
    signed char first, second;
} CommandPair_s11;
typedef struct {
    char pad[0x430];
    unsigned short flags;
} FlagActor_s12;
typedef struct {
    char pad0[0x430];
    unsigned short held_buttons;
    char pad432[0x371c - 0x432];
    signed char holding;
    char pad371d[0x3731 - 0x371d];
    signed char stance;
    char pad3732[0x375a - 0x3732];
    signed char attack;
} StrikeActor_s13;
#define B_s14(p, o) (*(signed char *)((p) + (o)))
#define S_s14(p, o) (*(short *)((p) + (o)))
#define F_s14(p, o) (*(float *)((p) + (o)))
#define P_s14(p, o) (*(char **)((p) + (o)))
#define B_s15(p, o) (*(signed char *)((char *)(p) + (o)))
#define U_s15(p, o) (*(unsigned char *)((char *)(p) + (o)))
#define S_s15(p, o) (*(short *)((char *)(p) + (o)))
#define W_s15(p, o) (*(unsigned short *)((char *)(p) + (o)))
#define I_s15(p, o) (*(int *)((char *)(p) + (o)))
#define P_s15(p, o) (*(char **)((char *)(p) + (o)))
#define F_s15(p, o) (*(float *)((char *)(p) + (o)))
typedef Vec3 Position_s15;
typedef struct {
    char pad0[2];
    signed char kind;
    char pad3[0x2c - 3];
    float y;
    char pad30[0x168 - 0x30];
    float floor_y;
    char pad16c[0x430 - 0x16c];
    unsigned short held_buttons;
    unsigned short pressed_buttons;
    char pad434[0x3715 - 0x434];
    signed char state, prev_state;
    char pad3717[0x371c - 0x3717];
    signed char holding;
    char pad371d[0x3721 - 0x371d];
    unsigned char held_type;
    char pad3722[0x3731 - 0x3722];
    signed char stance;
    char pad3732[0x3733 - 0x3732];
    signed char command_first;
    char pad3734[0x3738 - 0x3734];
    signed char command_second;
    char pad3739[0x375a - 0x3739];
    signed char attack;
    char pad375b[0x383a - 0x375b];
    short gauge_a, gauge_b;
    char pad383e[0x38de - 0x383e];
    signed char combo;
} AttackActor_s15;
typedef struct {
    char pad0[0x41c];
    unsigned char type;
    signed char hold_mode;
    char pad41e[0x424 - 0x41e];
    signed char variant;
} Item_s15;
typedef struct {
    char pad0[2];
    signed char kind;
    char pad3[0x3717 - 3];
    signed char action, action_sub;
    char pad3719[0x371c - 0x3719];
    signed char holding;
    char pad371d[0x3721 - 0x371d];
    unsigned char held_type;
    char pad3722[0x3768 - 0x3722];
    Item_s15 *held_item;
} PickupActor_s15;
typedef struct Actor_s18 Actor_s18;
struct Actor_s18 {
    char pad0[44];
    float y;
    char pad30[0x3715 - 48];
    signed char kind;
    char pad3716[3];
    signed char team;
    char pad371a[3];
    signed char status;
    char pad371e[0x3764 - 0x371e];
    Actor_s18 *target;
    char pad3768[4];
    Actor_s18 *partner;
    char pad3770[0x3784 - 0x3770];
    float distance;
    char pad3788[0x3938 - 0x3788];
};
typedef struct {
    signed char enabled, query, unused, attack;
    char pad4[4];
} ActorFeature_s18;
typedef Vec3 Vector_s19;
typedef CollisionShapeHeader ShapeHeader_s19;
typedef CollisionSphere Sphere_s19;
typedef CollisionBox Box_s19;
typedef CollisionCylinder Cylinder_s19;
typedef CollisionShape Shape_s19;
typedef struct Actor_s19 {
    signed char active, player;
    char pad2[0x28 - 2];
    Vector_s19 position;
    char pad34[0x160 - 0x34];
    float health;
    char pad164[0x3714 - 0x164];
    signed char in_play;
    signed char form;
    char pad3716[3];
    signed char team;
    char pad371a[3];
    signed char state_371d;
    char pad371e[3];
    signed char blocked_3721;
    char pad3722[8];
    signed char target_player;
    char pad372b[14];
    signed char sub_3739;
    char pad373a[0x381e - 0x373a];
    short timer_381e;
    short timer_3820;
    char pad3822[0x3938 - 0x3822];
} Actor_s19;
typedef struct {
    signed char flag0;
    signed char pad1;
    signed char kind;
    char pad3[5];
} FormInfo_s19;
typedef struct {
    signed char flag;
    char pad[3];
} SubInfo_s19;
#define FABS_DIFF_s19(a, b) (((a) - (b)) < 0.0f ? (-(a) + (b)) : ((a) - (b)))
typedef struct Tgt_s20 {
    char pad0[0x2C];
    float y;
    char pad1[0x41C - 0x30];
    unsigned char kind;
    char pad2[0x424 - 0x41D];
    signed char state;
} Tgt_s20;
typedef struct Obj_s20 {
    signed char type;
    char pad0[0x2C - 1];
    float y;
} Obj_s20;
typedef struct Node_s20 {
    struct Node_s20 *next;
    Obj_s20 *obj;
} Node_s20;
typedef struct Act_s20 {
    char pad0[2];
    signed char phase;
    char pad00[0x2C - 3];
    float y;
    char pad01[0x404 - 0x30];
    Node_s20 *list;
    char pad1[0x371C - 0x408];
    signed char flag;
    char pad2[0x3768 - 0x371D];
    Tgt_s20 *target;
} Act_s20;
#define S8_s21(p, o) (*(signed char *)((char *)(p) + (o)))
#define U8_s21(p, o) (*(unsigned char *)((char *)(p) + (o)))
#define S16_s21(p, o) (*(short *)((char *)(p) + (o)))
#define U16_s21(p, o) (*(unsigned short *)((char *)(p) + (o)))
#define I32_s21(p, o) (*(int *)((char *)(p) + (o)))
#define F32_s21(p, o) (*(float *)((char *)(p) + (o)))
typedef struct {
    char pad0;
    signed char player;
    char pad2[0x38 - 2];
    int heading;
    char pad3c[0x3715 - 0x3c];
    signed char state;
    char pad3716[0x3717 - 0x3716];
    signed char action, action_sub;
} Actor_s21;
typedef struct {
    char pad[0x41c];
    unsigned char id;
} HeldItem_s22;
typedef struct {
    char pad[0x3768];
    HeldItem_s22 *held;
} HoldActor_s22;
typedef ItemInfo ItemDef_s22;
typedef struct {
    char pad0[0x3717];
    signed char action, action_sub;
    char pad3719[0x371d - 0x3719];
    signed char hold_kind;
    char pad371e[0x376c - 0x371e];
    void *carried;
} CarryActor_s23;
#define S8_s24(p, o) (*(signed char *)((char *)(p) + (o)))
#define U8_s24(p, o) (*(unsigned char *)((char *)(p) + (o)))
#define S16_s24(p, o) (*(short *)((char *)(p) + (o)))
#define U16_s24(p, o) (*(unsigned short *)((char *)(p) + (o)))
#define I32_s24(p, o) (*(int *)((char *)(p) + (o)))
#define F32_s24(p, o) (*(float *)((char *)(p) + (o)))
typedef Vec3 Vec3_s24;
typedef struct Actor_s24 {
    char pad0[0x28];
    Vec3_s24 position;
    char pad34[0x168 - 0x34];
    float floor_y;
    char pad16c[0x3717 - 0x16c];
    signed char action_type, action_sub;
    char pad3719[0x371c - 0x3719];
    signed char holding, hold_kind;
    char pad371e[0x3721 - 0x371e];
    signed char airborne;
    char pad3722[0x372a - 0x3722];
    signed char target_index;
    char pad372b[0x3731 - 0x372b];
    signed char stance;
    char pad3732[0x375a - 0x3732];
    signed char hold_state;
    char pad375b[0x3768 - 0x375b];
    int held_item, carried_item, grab_item;
} Actor_s24;
typedef struct {
    char pad[0x90];
    float scale;
} ScaleModel_s25;
typedef struct {
    char pad0[0x118];
    ScaleModel_s25 *models[2];
    char pad1[0x3753 - 0x120];
    signed char state3753;
    char pad3754;
    signed char state3755;
    char pad2[0x37b0 - 0x3756];
    float scale;
    char pad3[0x3818 - 0x37b4];
    short timer3818;
    char pad381a[2];
    short timer381c;
} ScaleActor_s25;
typedef Vec3 Vec3_s26;
typedef struct Actor_s26 {
    signed char active, player, kind;
    char pad3[0x4c - 3];
    Vec3_s26 velocity, acceleration;
    char pad64[0x3717 - 0x64];
    signed char knock, knock_sub;
    char pad3719[0x371c - 0x3719];
    signed char stance_row, power;
    char pad371e[0x372f - 0x371e];
    signed char stance;
    char pad3730[0x37b0 - 0x3730];
    float power_scale;
} Actor_s26;
#define SPEEDS_s26 actor_move_speed_table
#define CANON_DEF_CanonVec3_s27
typedef struct CanonModel_s27 {
    unsigned char _l3p0[0x90];
    Vec3 velocity;
    Vec3 acc;
} CanonModel_s27;
typedef struct CanonActor_s27 {
    signed char tag, player, kind;
    unsigned char pad03[0x1c - 3];
    short timer, frame;
    unsigned short delay, wait;
    unsigned char pad24[0x38 - 0x24];
    int heading;
    unsigned char pad3c[0x4c - 0x3c];
    Vec3 velocity, acceleration;
    unsigned char pad64[0x118 - 0x64];
    CanonModel_s27 *models[2];
    unsigned char pad120[0x135 - 0x120];
    signed char effect;
    unsigned char pad136[0x42a - 0x136];
    unsigned short speed_multiplier;
    unsigned char pad42c[0x3715 - 0x42c];
    signed char action, form;
    unsigned char pad3717[0x371c - 0x3717];
    signed char launch, mode_371d;
    unsigned char pad371e[3];
    unsigned char grab_kind;
    unsigned char pad3722[0x372e - 0x3722];
    signed char flag372e, hang;
    unsigned char pad3730[0x3747 - 0x3730];
    signed char action_3747;
    unsigned char pad3748[0x3753 - 0x3748];
    signed char active_3753;
    unsigned char pad3754[0x3780 - 0x3754];
    float power_meter;
    unsigned char pad3784[0x3790 - 0x3784];
    float travel_speed;
    unsigned char pad3794[0x37a4 - 0x3794];
    float fall_speed;
    unsigned char pad37a8[0x3818 - 0x37a8];
    unsigned short state_3818;
    unsigned char pad381a[0x3850 - 0x381a];
    int launch_heading;
    unsigned char pad3854[0x38ac - 0x3854];
    unsigned char move_38ac;
} CanonActor_s27;
typedef struct {
    float speed;
    unsigned char pad[12];
} KnockbackSpeed_s27;
typedef Vec3 Vec3_s27;
#define SPEEDS_s27 actor_move_speed_table
typedef Vec3 Vec3_s28;
typedef Ang3 Ang3_s28;
typedef struct {
    unsigned char pad0;
    signed char player_id;
    signed char char_id;
    unsigned char pad3[25];
    short timer;
    unsigned char pad1e[4];
    short field_22;
    unsigned char pad24[8];
    float y;
    unsigned char pad30[4];
    Ang3_s28 rotation;
    unsigned char pad40[12];
    Vec3_s28 velocity;
    Vec3_s28 acceleration;
    unsigned char pad64[0xfc];
    float hp;
    unsigned char pad164[0x35b1];
    signed char action;
    unsigned char pad3716[6];
    signed char form;
    signed char mode_371d;
    unsigned char pad371e[3];
    unsigned char grab_kind;
    unsigned char pad3722;
    signed char jump_mode;
    signed char field_3724;
    signed char field_3725;
    signed char field_3726;
    signed char field_3727;
    unsigned char pad3728[4];
    signed char field_372c;
    unsigned char pad372d;
    signed char flag372e;
    unsigned char pad372f;
    signed char stick_quadrant;
    unsigned char pad3731[25];
    signed char field_374a;
    unsigned char pad374b[61];
    float start_y;
    unsigned char pad378c[20];
    float min_ay;
    float max_vy;
    float gravity_scale;
    unsigned char pad37ac[108];
    unsigned short field_3818;
    unsigned char pad381a[20];
    short field_382e;
    unsigned char pad3830[108];
    unsigned char field_389c;
    unsigned char pad389d[5];
    short field_38a2;
    unsigned char pad38a4[56];
    signed char field_38dc;
} PlayerActor_s28;
typedef struct {
    float field_0;
    float vy;
    float gravity;
    float speed;
} TransformJump_s28;
typedef struct {
    int heading;
    unsigned char pad[756];
} CameraSlot_s28;
typedef struct {
    unsigned char pad0[17];
    signed char flags;
    unsigned char pad12[34];
} ItemInfo_s28;
typedef void AnimationPair(PlayerActor_s28 *, int, int, int, int, int, int);
typedef struct {
    unsigned char pad0;
    signed char player_id;
    signed char char_id;
    unsigned char pad3[25];
    short field_1c;
    unsigned char pad1e[4];
    short field_22;
    unsigned char pad24[8];
    float y;
    unsigned char pad30[8];
    int angle;
    unsigned char pad3c[16];
    float vx;
    float vy;
    float vz;
    float ax;
    float ay;
    float az;
    unsigned char pad64[0xfc];
    float hp;
    unsigned char pad164[0x35b1];
    signed char state;
    unsigned char pad3716[6];
    signed char form;
    signed char transform_mode;
    unsigned char pad371e[3];
    signed char held_item;
    unsigned char pad3722;
    signed char jump_mode;
    signed char field_3724;
    signed char field_3725;
    signed char field_3726;
    signed char field_3727;
    unsigned char pad3728[4];
    signed char field_372c;
    unsigned char pad372d;
    signed char field_372e;
    unsigned char pad372f;
    signed char stick_quadrant;
    unsigned char pad3731[25];
    signed char field_374a;
    unsigned char pad374b[61];
    float start_y;
    unsigned char pad378c[20];
    float min_ay;
    float max_vy;
    float gravity_scale;
    unsigned char pad37ac[108];
    unsigned short field_3818;
    unsigned char pad381a[20];
    short field_382e;
    unsigned char pad3830[108];
    unsigned char field_389c;
    unsigned char pad389d[5];
    short field_38a2;
    unsigned char pad38a4[56];
    signed char field_38dc;
} PlayerActor_s29;
typedef struct {
    float field_0;
    float vy;
    float gravity;
    float speed;
} TransformJump_s29;
typedef struct {
    int heading;
    unsigned char pad[756];
} CameraSlot_s29;
typedef struct {
    unsigned char pad0[17];
    unsigned char flags;
    unsigned char pad12[34];
} ItemInfo_s29;
typedef unsigned char Entity_s30;
#define B_s30(e, o) (*(signed char *)((e) + (o)))
#define U8_s30(e, o) (*(unsigned char *)((e) + (o)))
#define S_s30(e, o) (*(short *)((e) + (o)))
#define I_s30(e, o) (*(int *)((e) + (o)))
#define F_s30(e, o) (*(float *)((e) + (o)))
#define P_s30(e, o) (*(Entity_s30 **)((e) + (o)))
#define MODEL_UNIT_s30(e)                    \
    {                                        \
        F_s30(P_s30(e, 0x11c), 0xa0) = 1.0f; \
        F_s30(P_s30(e, 0x11c), 0x9c) = 1.0f; \
        F_s30(P_s30(e, 0x118), 0xa0) = 1.0f; \
        F_s30(P_s30(e, 0x118), 0x9c) = 1.0f; \
        F_s30(P_s30(e, 0x11c), 0x98) = 1.0f; \
        F_s30(P_s30(e, 0x118), 0x98) = 1.0f; \
        F_s30(P_s30(e, 0x11c), 0x94) = 1.0f; \
        F_s30(P_s30(e, 0x118), 0x94) = 1.0f; \
    }
typedef struct {
    char pad0;
    signed char player;
    char pad2[0x22 - 2];
    short s22;
    char pad24[0x2c - 0x24];
    float y;
    char pad30[0x38 - 0x30];
    int heading;
    char pad3c[0x50 - 0x3c];
    float f50;
    char pad54[0x5c - 0x54];
    float f5c;
    char pad60[0x160 - 0x60];
    float power;
    char pad164[0x3715 - 0x164];
    signed char state;
    char pad3716[0x371d - 0x3716];
    signed char hold_kind;
    char pad371e[0x3723 - 0x371e];
    signed char mode, b3724, b3725, b3726, b3727;
    char pad3728[0x372c - 0x3728];
    signed char b372c;
    char pad372d[0x372e - 0x372d];
    signed char b372e;
    char pad372f[0x3730 - 0x372f];
    signed char quadrant;
    char pad3731[0x374a - 0x3731];
    signed char b374a;
    char pad374b[0x3788 - 0x374b];
    float f3788;
    char pad378c[0x37a0 - 0x378c];
    float f37a0, f37a4;
    char pad37a8[0x3818 - 0x37a8];
    unsigned short anim_key;
    char pad381a[0x382e - 0x381a];
    short s382e;
    char pad3830[0x389c - 0x3830];
    unsigned char b389c;
    char pad389d[0x38a2 - 0x389d];
    short s38a2;
    char pad38a4[0x38dc - 0x38a4];
    signed char b38dc;
} Mover_s30;
typedef Vec3 Vec3_s31;
typedef ModelBlend Model_s31;
typedef struct Actor_s31 Actor_s31;
struct Actor_s31 {
    signed char tag, player, kind;
    char pad3[18];
    signed char subphase, phase, b23;
    char pad24[4];
    short timer, w30;
    char pad32[8];
    Vec3_s31 position;
    int pitch, heading, spin;
    char pad64[12];
    Vec3_s31 velocity, acceleration;
    char pad100[180];
    Model_s31 *models[2];
    char pad120[0x160 - 0x120];
    float f160;
    char pad164[4];
    float f168;
    char pad16c[0x3715 - 0x16c];
    signed char b3715;
    char pad3716[0x371d - 0x3716];
    signed char form;
    char pad371e[0x3724 - 0x371e];
    signed char b3724;
    char pad3725[0x372c - 0x3725];
    signed char b372c;
    char pad372d[0x3788 - 0x372d];
    float f3788;
    char pad378c[0x37a0 - 0x378c];
    float f37a0, f37a4;
    char pad37a8[0x37c0 - 0x37a8];
    float f37c0;
};
#define CANON_DEF_CanonAng3_s32
typedef struct CanonActor_s32 {
    unsigned char _l3p0[0x1];
    signed char player;
    signed char kind;
    unsigned char _pad03[0x12];
    signed char phase;
    unsigned char _pad16[6];
    short timer;
    unsigned char _pad1e[0xA];
    float position[3];
    Ang3 rotation;
    unsigned char _pad40[0xd8];
    struct Part_s32 *parts[2];
    unsigned char _pad120[0x35f5];
    signed char action;
    unsigned char _l3p3[0x6];
    signed char launch;
    unsigned char _pad371d[13];
    signed char pickup_kind;
    unsigned char _pad372b[7];
    signed char move;
    signed char kind_3733;
    unsigned char unk_3734;
    unsigned char level_3735;
    unsigned char unk_3736;
    unsigned char limit;
    unsigned char _l3p5[0xF];
    unsigned char action_3747;
    unsigned char _l3p6[0x10];
    unsigned char mode_3758;
    unsigned char _l3p7[0x7];
    struct CanonActor_s32 *target_3760;
    struct CanonActor_s32 *target_3764;
    unsigned char _pad3768[0x18];
    float range;
    unsigned char _l3p9[0xC4];
    int active_flags;
    int turn_accel;
} CanonActor_s32;
typedef struct CanonModel_HitModelTablePrefix_s32 {
    signed char model_ids_0;
    unsigned char _l3p0[0xB];
    unsigned char model_ids_12;
    unsigned char spare[3];
} CanonModel_HitModelTablePrefix_s32;
typedef struct Part_s32 {
    char pad[0x94];
    float scale94, scale98, scale9c, scalea0;
} Part_s32;
typedef struct {
    int angle;
    char pad[756];
} Command_s32;
typedef struct {
    float position[3];
    char pad[0x3938 - 12];
} PlayerPosition_s32;
typedef struct {
    signed char pad0[2], character;
    char pad3[0x374a - 3];
    signed char reaction;
    char pad374b[0x382e - 0x374b];
    short timer;
} c0_ReactionActor_s32;
typedef struct {
    signed char reaction;
    signed char other;
} c0_ReactionEntry_s32;
typedef struct {
    c0_ReactionEntry_s32 entries[5];
} c0_ReactionRow_s32;
typedef struct {
    signed char tag, player;
    char pad2[0x371d - 2];
    signed char hold_flag;
    char pad371e[3];
    unsigned char held_kind;
    char pad3722[12];
    signed char flag372e;
    char pad372f[0x376c - 0x372f];
    void *held_item;
} c3_Actor_s32;
typedef Vec3 Vec3_s33;
typedef struct {
    char pad0[0x24];
    short value;
    char pad26[0x28 - 0x26];
    Vec3_s33 position;
    char pad34[0x41c - 0x34];
    unsigned char type;
} Item_s33;
typedef struct {
    char pad0;
    signed char player;
    char pad2[0x15 - 2];
    signed char b15, b16;
    char pad17[0x28 - 0x17];
    Vec3_s33 position;
    char pad34[0x38 - 0x34];
    int heading;
    char pad3c[0x3715 - 0x3c];
    signed char state;
    char pad3716[0x371d - 0x3716];
    signed char hold_kind;
    char pad371e[0x3721 - 0x371e];
    unsigned char held_type;
    char pad3722[0x372e - 0x3722];
    signed char b372e;
    char pad372f[0x3768 - 0x372f];
    Item_s33 *held;
    Item_s33 *carried;
    char pad3770[0x3832 - 0x3770];
    short held_value;
    char pad3834[0x383a - 0x3834];
    short s383a, s383c;
} Actor_s33;
typedef Vec3 Vec3_s34;
typedef struct {
    char pad[0x90];
    float scale;
} Model_s34;
typedef struct Actor_s34 {
    char pad0;
    signed char player;
    char pad2[0x14 - 0x2];
    signed char b14, b15, b16, b17;
    char pad18[0x28 - 0x18];
    Vec3_s34 position;
    char pad34[0x38 - 0x34];
    int heading;
    char pad3c[0x118 - 0x3c];
    Model_s34 *models[2];
    char pad120[0x160 - 0x120];
    float power;
    char pad164[0x3715 - 0x164];
    signed char state, prev_state, action;
    char pad3718[0x371d - 0x3718];
    signed char hold_kind;
    char pad371e[0x3721 - 0x371e];
    unsigned char held_type;
    char pad3722[0x3728 - 0x3722];
    signed char throw_kind, b3729, target_index;
    char pad372b[0x372c - 0x372b];
    signed char b372c;
    char pad372d[0x3743 - 0x372d];
    signed char b3743;
    char pad3744[0x374a - 0x3744];
    signed char b374a;
    char pad374b[0x3757 - 0x374b];
    signed char b3757;
    char pad3758[0x376c - 0x3758];
    struct Actor_s34 *carried;
    struct Actor_s34 *grabbed;
    char pad3774[0x37f4 - 0x3774];
    float f37f4;
    char pad37f8[0x37fc - 0x37f8];
    float f37fc;
    char pad3800[0x382a - 0x3800];
    short s382a;
    char pad382c[0x382e - 0x382c];
    short s382e;
    char pad3830[0x3840 - 0x3830];
    short s3840;
    char pad3842[0x3938 - 0x3842];
} Actor_s34;
typedef struct {
    signed char quiet;
    char pad[0x3938 - 1];
} RespawnSfxSlot_s34;
typedef Vec3 Vec3_s35;
typedef struct {
    char pad0[0x94];
    float sz, sy;
} Model_s35;
typedef struct {
    char pad0;
    signed char player;
    char pad2[0x1c - 2];
    short frames, s1e, s20, s22;
    char pad24[0x38 - 0x24];
    int heading;
    char pad3c[0x4c - 0x3c];
    Vec3_s35 velocity;
    Vec3_s35 acceleration;
    char pad64[0x118 - 0x64];
    Model_s35 *models[2];
    char pad120[0x3715 - 0x120];
    signed char state;
    char pad3716[0x371d - 0x3716];
    signed char hold_kind;
    char pad371e[0x372d - 0x371e];
    signed char b372d;
    char pad372e[0x372f - 0x372e];
    signed char b372f;
    char pad3730[0x3731 - 0x3730];
    signed char stance;
    char pad3732[0x37b0 - 0x3732];
    float blend;
    char pad37b4[0x3850 - 0x37b4];
    int run_heading;
} Actor_s35;
typedef struct {
    char pad0[28];
    short main_timer, recovery_timer, landed;
    char pad22[10];
    float height;
    char pad30[28];
    float speed_x, speed_y, speed_z;
    float shift_x, shift_y, shift_z;
    char pad64[252];
    float ground_distance;
    char pad164[737];
    signed char airborne;
    char pad446[13007];
    signed char action;
    char pad3716[7];
    signed char ground_phase;
    char pad371e[14];
    signed char alternate_animation;
    char pad372d[29];
    signed char grounded_recheck;
    char pad374b[85];
    float saved_shift;
    char pad37a4[80];
    float floor_x;
    char pad37f8[4];
    float floor_z;
    char pad3800[46];
    short ground_timer;
} Player_s36;
typedef struct RecoveryPart_s37 {
    char pad0[0x94];
    float scale94, scale98, scale9c, scalea0;
} RecoveryPart_s37;
typedef struct RecoveryActor_s37 {
    char pad0[0x1];
    signed char player;
    signed char character;
    char pad3[0x13];
    signed char action_step;
    char pad17[0x5];
    short timer;
    short aux_timer;
    short recovery_mode;
    short frame_index;
    char pad24[0x4];
    float position_x;
    float position_y;
    float position_z;
    char pad34[0x4];
    int heading;
    char pad3c[0x10];
    float velocity_x;
    float velocity_y;
    float velocity_z;
    float acceleration_x;
    float acceleration_y;
    float acceleration_z;
    char pad64[0x40];
    int attachment;
    char pada8[0x70];
    RecoveryPart_s37 *parts[2];
    char pad120[0x40];
    float vertical_delta;
    char pad164[0x35b1];
    signed char action;
    char pad3716[0x7];
    signed char impact_kind;
    char pad371e[0x6];
    signed char contact_flag;
    char pad3725[0x1];
    signed char rebound_flag;
    signed char rebound_count;
    char pad3728[0x3];
    signed char landing_flag;
    signed char spin_flag;
    char pad372d[0x15];
    signed char override_speed;
    char pad3743[0x4];
    signed char jump_type;
    char pad3748[0x2];
    signed char recovery_flag;
    char pad374b[0x25];
    struct RecoveryActor_s37 *partner;
    char pad3774[0x30];
    float additional_velocity;
    char pad37a8[0x14];
    float knockback_speed;
    char pad37c0[0x60];
    short recovery_ticks;
    char pad3822[0xc];
    short impact_ticks;
    char pad3830[0xac];
    signed char recovery_delay;
} RecoveryActor_s37;
typedef CameraHeading Command_s37;
typedef struct {
    RecoveryActor_s37 *actor;
    char pad[0x3938 - 4];
} PlayerSlot_s37;
typedef Vec3 Vec3_s37;
typedef Vec3 Vec3_s38;
typedef struct {
    unsigned char pad[0x94];
    float scale_x, scale_y, scale_z, scale_w;
} ActionModel_s38;
typedef struct {
    unsigned char pad_0[1];
    signed char player;
    signed char kind;
    unsigned char pad_3[25];
    short timer;
    short frame;
    unsigned char pad_20[8];
    Vec3_s38 position;
    unsigned char pad_34[24];
    Vec3_s38 velocity;
    Vec3_s38 acceleration;
    unsigned char pad_64[180];
    ActionModel_s38 *models[2];
    unsigned char pad_120[0x3715 - 0x120];
    signed char action;
    unsigned char pad_6[43];
    signed char pose;
    signed char pose_active;
    unsigned char subtype;
    signed char recovery;
    unsigned char pad_35[1];
    signed char field_3746;
    unsigned char pad_37[73];
    float jump[2];
    unsigned char pad_88[36];
    float stun;
    unsigned char pad_b0[88];
    unsigned short anim;
    unsigned char pad_10a[16];
    short valid;
} Actor_s38;
#define RESET_SCALES_s38(a)                                                          \
    {                                                                                \
        (a)->models[0]->scale_z = (a)->models[0]->scale_w =                          \
            ((a)->models[1]->scale_z = (a)->models[1]->scale_w = 1.0f, 1.0f);        \
        (a)->models[0]->scale_x =                                                    \
            ((a)->models[1]->scale_x =                                               \
                 ((a)->models[0]->scale_y = ((a)->models[1]->scale_y = 1.0f, 1.0f)), \
             1.0f);                                                                  \
    }
typedef Vec3 Vec3_s39;
typedef struct Item_s39 {
    char pad0[40];
    Vec3_s39 position;
    char pad52[0xa4 - 52];
    void *model;
    char pada8[0x41c - 0xa8];
    unsigned char type;
} Item_s39;
typedef struct Actor_s39 Actor_s39;
struct Actor_s39 {
    signed char tag, player, kind;
    char pad3[18];
    signed char subphase, phase, b23;
    char pad24[4];
    short timer;
    char pad30[10];
    Vec3_s39 position;
    int pitch, heading, spin;
    char pad64[12];
    Vec3_s39 velocity, acceleration;
    char pad100[0x3715 - 0x64];
    signed char b3715;
    char pad3716[0x371d - 0x3716];
    signed char form;
    char pad371e[0x3721 - 0x371e];
    signed char b3721;
    char pad3722[0x3743 - 0x3722];
    signed char b3743;
    char pad3744[0x374b - 0x3744];
    signed char b374b;
    char pad374c[0x3757 - 0x374c];
    signed char b3757;
    char pad3758[0x3768 - 0x3758];
    Item_s39 *grab;
    Item_s39 *held;
    char pad3770[0x3790 - 0x3770];
    float f3790;
    char pad3794[0x37c4 - 0x3794];
    Vec3_s39 aim;
    char pad37d0[0x37f4 - 0x37d0];
    float f37f4;
    char pad37f8[4];
    float f37fc;
    char pad3800[0x382a - 0x3800];
    short w382a;
    char pad382c[4];
    short w3830;
};
typedef Vec3 Vec3_s40;
typedef ModelBlend Model_s40;
typedef struct Actor_s40 Actor_s40;
struct Actor_s40 {
    signed char tag, player, kind;
    char pad3[18];
    signed char subphase, phase, b23;
    char pad24[4];
    short timer, w30, w32, w34;
    char pad36[4];
    Vec3_s40 position;
    int pitch, heading, spin;
    char pad64[12];
    Vec3_s40 velocity, acceleration;
    char pad100[180];
    Model_s40 *models[2];
    char pad120[0x3715 - 0x120];
    signed char b3715;
    char pad3716[0x371c - 0x3716];
    signed char b371c;
    char pad371d[0x374a - 0x371d];
    signed char b374a;
    char pad374b[0x3780 - 0x374b];
    float f3780;
    char pad3784[0x3790 - 0x3784];
    float f3790;
    char pad3794[0x382e - 0x3794];
    short w382e;
    char pad3830[0x384c - 0x3830];
    int i384c, i3850;
};
typedef CameraHeading AngleEntry_s40;
#define DIR_TURNS_s40 actor_motion_turn_directions
#define OCTANT_ANIMS_s40 actor_motion_octant_animations
typedef struct Object_s41 Object_s41;
struct Object_s41 {
    char pad0[20];
    signed char state;
    signed char action;
    signed char phase;
    signed char subphase;
    signed char step;
    char pad19[14076];
    signed char mode;
    signed char oldmode;
    signed char limit;
    char pad3718[5];
    signed char flag;
    char pad371e[11];
    signed char kind;
    signed char player;
    char pad372b[31];
    signed char timer1;
    signed char timer2;
    char pad374c[36];
    Object_s41 *other;
    char pad3774[182];
    short timer3;
    char pad382c[2];
    short timer4;
    short timer5;
    char pad3832[262];
};
typedef Vec3 Vec3_s42;
typedef struct {
    int pitch, yaw, roll;
} Angles_s42;
typedef struct {
    signed char tag, player;
    unsigned char pad02[19];
    signed char step;
    unsigned char pad16[6];
    short timer;
    unsigned char pad1e[10];
    Vec3_s42 position;
    Angles_s42 rotation;
    unsigned char pad40[12];
    Vec3_s42 velocity, acceleration;
    unsigned char pad64[0x00a8 - 0x0064];
    signed char visible;
    unsigned char padA9[0x0160 - 0x00a9];
    float health;
    unsigned char pad164[0x042c - 0x0164];
    short input;
    unsigned char pad42e[2];
    short input_430;
    unsigned char pad432[0x3715 - 0x0432];
    signed char action, form, knock, phase_3718;
    unsigned char pad3719[0x372c - 0x3719];
    signed char hold;
    unsigned char pad372d[0x374a - 0x372d];
    signed char frames;
    unsigned char pad374b[0x3756 - 0x374b];
    signed char locked_3756;
    unsigned char pad3757[5];
    unsigned char unk_375c;
    signed char done;
    unsigned char pad375e[0x37a0 - 0x375e];
    float fall_gravity;
    unsigned char pad37a4[0x37dc - 0x37a4];
    Vec3_s42 saved;
    unsigned char pad37e8[0x382e - 0x37e8];
    short hold_382e;
    unsigned char pad3830[0x3840 - 0x3830];
    short revive;
} Actor_s42;
typedef CameraHeading AngleSlot_s42;
typedef struct {
    signed char quiet;
    unsigned char reserved[0x3937];
} RespawnSlot_s42;
typedef struct CanonActor_s43 {
    signed char tag, player, kind;
    unsigned char _pad03[0x14 - 3];
    signed char phase_14;
    signed char phase;
    signed char phase_16;
    signed char phase_17;
    unsigned char _l3p1[0x4];
    short timer;
    unsigned char _l3p2[0x4];
    short index;
    unsigned char _l3p3[0x4];
    Vec3 position;
    Ang3 rotation;
    float scale_x, scale_y, scale_z;
    Vec3 velocity;
    Vec3 acceleration;
    unsigned char _l3p5[0xB4];
    char *models[2];
    unsigned char _l3p6[0x5];
    signed char guarding;
    unsigned char _l3p7[0x3A];
    float health;
    unsigned char _l3p8[0x35B1];
    signed char action;
    signed char form;
    signed char action_next;
    unsigned char _pad3718[2];
    signed char airborne;
    unsigned char _l3p10[0x1];
    signed char launch;
    signed char mode_371d;
    unsigned char _l3p11[0x3];
    unsigned char grab_kind;
    unsigned char _pad3722[0x13];
    unsigned char level_3735;
    unsigned char _pad3736[0xD];
    unsigned char subtype;
    unsigned char _pad3744[5];
    signed char charging;
    signed char frames;
    signed char active;
    unsigned char _pad374c[0xA];
    signed char locked_3756, guard_3757;
    unsigned char _pad3758[2];
    signed char mode_375a;
    unsigned char _pad375b[9];
    struct CanonActor_s43 *target_3764;
    unsigned char _pad3768[0x28];
    float jump[2];
    unsigned char _pad3798[8];
    float fall_gravity;
    unsigned char _pad37a4[0x14];
    float glow;
    unsigned char _pad37bc[8];
    Vec3 point;
    unsigned char _pad37d0[0x5A];
    short valid, field_382c, hold_382e, throw_facing;
    unsigned char _pad3832[0xE];
    short revive;
    unsigned char _pad3842[0xE];
    unsigned int speed;
} CanonActor_s43;
typedef Vec3 Rest53Vec_s43;
typedef unsigned char Entity_s43;
typedef Vec3 Vec3_s43;
typedef struct {
    char pad00[0x3f];
    signed char gate;
    char pad40[4];
    signed char mode;
} RoundWorld_s43;
typedef Vec3 Vec3_s44;
typedef struct Object_s44 {
    char pad0;
    signed char id;
    char pad2[19];
    signed char state;
    char pad22[6];
    short timer;
    char pad30[4];
    short delay;
    char pad36[4];
    Vec3_s44 position;
    char pad52[24];
    Vec3_s44 velocity;
    Vec3_s44 acceleration;
    char pad100[952];
    unsigned char type;
    char pad1053[13048];
    signed char action;
    char pad14102[82];
    struct Object_s44 *target;
    char pad14188[36];
    float speed;
    char pad14228[48];
    Vec3_s44 landing;
} Object_s44;
#define B_s45(a) (*(signed char *)(a))
#define U_s45(a) (*(unsigned char *)(a))
#define H_s45(a) (*(short *)(a))
#define W_s45(a) (*(int *)(a))
#define F_s45(a) (*(float *)(a))
typedef Vec3 Vec3_s45;
#define RESET_SCALES_s45(o)                                           \
    {                                                                 \
        int model0 = W_s45((o) + 0x118), model1 = W_s45((o) + 0x11c); \
        F_s45(model1 + 0xa0) = 1.0f;                                  \
        F_s45(model1 + 0x9c) = 1.0f;                                  \
        F_s45(model0 + 0xa0) = 1.0f;                                  \
        F_s45(model0 + 0x9c) = 1.0f;                                  \
        model0 = W_s45((o) + 0x118);                                  \
        model1 = W_s45((o) + 0x11c);                                  \
        F_s45(model1 + 0x98) = 1.0f;                                  \
        F_s45(model0 + 0x98) = 1.0f;                                  \
        F_s45(model1 + 0x94) = 1.0f;                                  \
        F_s45(model0 + 0x94) = 1.0f;                                  \
    }
typedef struct {
    char pad0[0x28];
    Vec3_s45 position;
    char pad34[0x41c - 0x34];
    unsigned char type;
} HeldItem_s45;
typedef struct {
    char pad0;
    signed char player;
    char pad2[0x1c - 2];
    short frames;
    char pad1e[0x28 - 0x1e];
    Vec3_s45 position;
    char pad34[0x4c - 0x34];
    Vec3_s45 velocity;
    Vec3_s45 acceleration;
    char pad64[0x3715 - 0x64];
    signed char state;
    char pad3716[0x374b - 0x3716];
    signed char towing;
    char pad374c[0x3768 - 0x374c];
    HeldItem_s45 *held;
    char pad376c[0x3790 - 0x376c];
    float tow_speed;
    char pad3794[0x37c4 - 0x3794];
    Vec3_s45 tow_target;
    char pad37d0[0x3830 - 0x37d0];
    short tow_timer;
} TowActor_s45;
typedef Vec3 EffectVector_s46;
typedef EffectColor EffectColor_s46;
typedef EffectPart EffectPart_s46;
typedef EffectObject EffectObject_s46;
typedef ActionActor ActionActor_s46;
typedef Vec3 Vec3_s46;
typedef unsigned char Entity_s46;
typedef ModelBlend Model_s46;
typedef struct Actor_s46 {
    signed char tag, player, kind;
    char pad3[13];
    void *anchor;
    signed char reset20, reset21, reset22, reset23, reset24, reset25;
    char pad1a[2];
    short timer;
    char pad1e[10];
    Vec3_s46 position;
    int pitch, heading, spin;
    char pad40[12];
    Vec3_s46 velocity, acceleration;
    Vec3_s46 scale;
    char pad70[60];
    short draw_flags;
    char padae[2];
    float opacity;
    char padb4[100];
    Model_s46 *models[2];
    char pad120[0x160 - 0x120];
    float floor_offset;
    char pad164[4];
    float floor;
    char pad16c[0x41c - 0x16c];
    unsigned char held_kind, held_state;
    char pad41e[6];
    signed char held_param;
    char pad425[0x3715 - 0x425];
    signed char state3715, previous_state;
    char pad3717[5];
    signed char stance;
    signed char action_mode;
    char pad371e[3];
    unsigned char action;
    char pad3722[2];
    signed char transient3724;
    char pad3725[7];
    signed char choice372c;
    char pad372d[5];
    signed char mode3732, reset3733;
    char pad3734[14];
    signed char reset3742;
    char pad3743[7];
    signed char impact374a, grabbed;
    char pad374c[28];
    struct Actor_s46 *held;
    void *attached;
    char pad3770[4];
    struct Actor_s46 *target;
    struct Actor_s46 *active_target;
    char pad377c[16];
    float base_scale, horizontal_speed;
    char pad3794[44];
    float base_y;
    Vec3_s46 target_pos;
    char pad37d0[12];
    Vec3_s46 pinned_pos;
    char pad37e8[70];
    short countdown382e, partner_mask;
    char pad3832[30];
    short angle3850;
} Actor_s46;
typedef ModelBlend F9_Model_s46;
typedef Vec3 HopVec3_s46;
typedef struct {
    char pad[0x94];
    float s94, s98, s9c, sa0;
} Node_s46;
typedef struct HopActor_s46 HopActor_s46;
struct HopActor_s46 {
    char pad_0[1];
    signed char player;
    char pad_2[19];
    signed char substep;
    signed char phase;
    signed char step;
    char pad_18[4];
    short timer;
    short timer2;
    short field_20;
    short field_22;
    char pad_24[4];
    HopVec3_s46 position;
    char pad_34[4];
    int heading;
    char pad_3c[16];
    HopVec3_s46 velocity;
    HopVec3_s46 acceleration;
    char pad_64[0x118 - 0x64];
    Node_s46 *nodes[2];
    char pad_120[0x131 - 0x120];
    signed char pending;
    char pad_132[0x17c - 0x132];
    float field_17c;
    char pad_180[0x446 - 0x180];
    signed char flag_446;
    signed char flag_447;
    char pad_448[0x3715 - 0x448];
    signed char field_3715;
    char pad_3716[0x371a - 0x3716];
    signed char airborne;
    char pad_371b[0x3728 - 0x371b];
    signed char field_3728;
    char pad_3729;
    signed char field_372a;
    char pad_372b[0x3746 - 0x372b];
    signed char field_3746;
    char pad_3747[0x374b - 0x3747];
    signed char active;
    char pad_374c[0x375a - 0x374c];
    signed char mode_375a;
    char pad_375b_[0x37c0 - 0x375b];
    float field_37c0;
    char pad_37c4[0x380c - 0x37c4];
    HopVec3_s46 goal;
};
typedef Vec3 Vec3_s47;
typedef ModelBlend Model_s47;
typedef struct Player_s47 Player_s47;
typedef struct {
    char pad0[40];
    float x, y, z;
    char pad52[4];
    int rotation_y;
} Anchor_s47;
struct Player_s47 {
    signed char active, id;
    char pad2[18];
    signed char state, phase, sub, b23, b24, b25;
    char pad26[2];
    short timer;
    char pad30[10];
    Vec3_s47 position;
    char pad52[4];
    int rotation_y;
    char pad60[4];
    Vec3_s47 scale;
    Vec3_s47 velocity;
    Vec3_s47 accel;
    char pad100[0x118 - 100];
    Model_s47 *models[2];
    char pad120[0x160 - 0x120];
    float health;
    char pad164[4];
    float health_max;
    char pad16c[0x3715 - 0x16c];
    signed char action, prev_action;
    char pad3717[6];
    signed char mode;
    char pad371e[6];
    signed char b3724;
    char pad3725[7];
    signed char form;
    char pad372d[5];
    signed char style;
    signed char b3733;
    char pad3734[14];
    signed char b3742;
    char pad3743[7];
    signed char gauge0, gauge1;
    char pad374c[0x3768 - 0x374c];
    Anchor_s47 *anchor;
    char pad376c[0x378c - 0x376c];
    float base_scale;
    char pad3790[0x37c0 - 0x3790];
    float health_shown;
    char pad37c4[0x382e - 0x37c4];
    short t382e, t3830;
    char pad3832[0x3850 - 0x3832];
    short facing;
};
typedef Vec3 HopPosition_s47;
typedef struct HopActor_s47 HopActor_s47;
struct HopActor_s47 {
    signed char tag, player;
    char pad2[14];
    char *attachment;
    char pad14[8];
    short timer;
    char pad1e[10];
    HopPosition_s47 position;
    char pad34[4];
    int spin;
    char pad3c[0xac - 0x3c];
    short flags;
    char padae[2];
    float scale;
    char padb4[0x41c - 0xb4];
    unsigned char type, state;
    char pad41e[0x424 - 0x41e];
    signed char variant;
    char pad425[0x3715 - 0x425];
    signed char phase;
    char pad3716[0x374a - 0x3716];
    signed char substate, substep;
    char pad374c[0x3768 - 0x374c];
    HopActor_s47 *target;
    char pad376c[12];
    HopActor_s47 *partner;
    char pad377c[0x37dc - 0x377c];
    HopPosition_s47 saved;
    char pad37e8[0x382e - 0x37e8];
    short counter, aux;
};
typedef Vec3 Vec3_s48;
typedef struct {
    char pad0[0x94];
    float sx, sy, sz, sw;
} Model_s48;
typedef struct Player_s48 Player_s48;
typedef struct {
    signed char type;
    char pad1[39];
    Vec3_s48 pos;
    char pad52[4];
    int rotation_y;
    char pad60[0x41c - 60];
    unsigned char id;
    signed char state;
    char pad41e[6];
    signed char style;
} Anchor_s48;
typedef struct ItemNode_s48 ItemNode_s48;
struct ItemNode_s48 {
    ItemNode_s48 *next;
    Anchor_s48 *item;
};
struct Player_s48 {
    signed char active, id;
    char pad2[18];
    signed char state, phase, sub, b23, b24, b25;
    char pad26[2];
    short timer;
    char pad30[10];
    Vec3_s48 position;
    char pad52[4];
    int rotation_y;
    char pad60[4];
    Vec3_s48 scale;
    Vec3_s48 velocity;
    Vec3_s48 accel;
    char pad100[0x118 - 100];
    Model_s48 *models[2];
    char pad120[0x160 - 0x120];
    float health;
    char pad164[4];
    float health_max;
    char pad16c[0x404 - 0x16c];
    ItemNode_s48 *items;
    char pad408[0x3715 - 0x408];
    signed char action, prev_action;
    char pad3717[6];
    signed char mode;
    char pad371e[6];
    signed char b3724;
    char pad3725[7];
    signed char form;
    char pad372d[5];
    signed char style;
    signed char b3733;
    char pad3734[14];
    signed char b3742;
    char pad3743[7];
    signed char gauge0, gauge1;
    char pad374c[0x3768 - 0x374c];
    Anchor_s48 *anchor;
    char pad376c[0x3778 - 0x376c];
    Anchor_s48 *grabbed;
    char pad377c[0x378c - 0x377c];
    float base_scale;
    char pad3790[0x37c0 - 0x3790];
    float health_shown;
    char pad37c4[0x37dc - 0x37c4];
    Vec3_s48 grab_pos;
    char pad37e8[0x382e - 0x37e8];
    short t382e, t3830;
    char pad3832[0x3850 - 0x3832];
    short facing;
};
typedef Vec3 KbVec3_s48;
typedef ModelBlend KbModel_s48;
typedef struct KbActor_s48 {
    signed char tag, player, kind;
    char pad3[25];
    short timer;
    char pad1e[10];
    KbVec3_s48 position;
    int pitch, heading, spin;
    char pad40[12];
    KbVec3_s48 velocity, acceleration;
    char pad64[180];
    KbModel_s48 *models[2];
    char pad120[0x3715 - 0x120];
    signed char state3715, previous_state;
    char pad3717[5];
    signed char stance;
    char pad371d[4];
    unsigned char action;
    char pad3722[0x376c - 0x3722];
    void *attached;
    char pad3770[4];
    struct KbActor_s48 *target;
} KbActor_s48;
typedef Vec3 HopVec3_s48;
typedef ModelBlend HopModel_s48;
typedef struct HopActor_s48 {
    signed char tag, player, kind;
    char pad3[37];
    HopVec3_s48 position;
    int pitch, heading, spin;
    char pad40[12];
    HopVec3_s48 velocity, acceleration;
    char pad64[180];
    HopModel_s48 *models[2];
    char pad120[0x3715 - 0x120];
    signed char state3715;
} HopActor_s48;
typedef struct {
    char pad0[0x3f];
    signed char demo;
    char pad40[4];
    signed char stage;
} World_s48;
extern signed char item_definition_link_flags[];
extern CameraSlot_s28 player_camera_headings[];
extern union {
    char m0[1];
    GameState_s6 m1;
    TargetState_s10 m2;
    RoundWorld_s43 m3[1];
    World_s48 m4;
} game_state;
extern GamePlayer player_table[];
extern float actor_gauge_drain_rates[][3];
extern float *anim_step_distance_tables[];
extern float stage_fall_out_y;
extern signed char actor_landing_effect_kinds[];
extern signed char actor_heavy_landing_effect_kinds[];
extern PlayerSelectSlot player_selection_slots[];
extern signed char selection_team_rule;
extern const ItemInfo item_definitions[];
extern GameObject *item_object_list_head[];
#define item_object_list_head ((Collectible_s8 **)item_object_list_head) /* this unit's view */
extern PlayerNodeSlot_s8 player_table_node0[];
extern RespawnSfxSlot_s8 actor_respawn_sfx_slots[];
extern char player_table_character[];
#define player_table_character ((PlayerBank_s9 *)player_table_character) /* this unit's view */
extern union {
    Frame_s9 *m0[1];
    AnimTable_s10 m1;
} anim_command_banks;
extern char *anim_command_bank_common[];
extern ItemStyle item_style_definitions[];
extern ItemStylePicks item_style_anim_picks[];
extern char *player_hit_row_tables[];
extern signed char current_stage;
extern FrameCue_s11 actor_frame_cue_table[];
extern signed char item_definition_anim_sets[][52];
extern AnimSlot_s11 *actor_slot_animation_sets[];
extern KindAnims_s11 *actor_kind_slot_animations[];
extern int actor_slot_animation_timelines[];
extern float actor_landing_variant_offsets[];
extern ActorMoveSpeeds actor_move_speed_table[][2];
extern CommandEntry_s11 *actor_command_tables[];
extern CommandPair_s11 *actor_command_pair_tables[];
extern float actor_attack_kind_min_heights[];
extern float actor_attack_held_min_heights[];
extern signed char item_style_team_groups[][10];
extern short item_group_team_masks[];
extern ActorFeature_s18 actor_target_enable_flags[];
extern SubInfo_s19 actor_hit_mode_grab_flags[];
extern TransformJump_s28 actor_jump_mode_table[3];
extern signed char game_mode;
extern signed char boss_battle_kind;
extern AnimBank_s6 *common_anim_bank;
extern unsigned int player_anim_banks[4];
#define player_anim_banks ((AnimBank_s6 **)player_anim_banks) /* this unit's view */
extern char actor_target_search_table[];
extern PlayerPosition_s32 player_table_positions[];
extern char actor_reaction_rows[];
extern const float character_max_stun[];
extern const float player_recovery_launch_params[];
extern PlayerSlot_s37 player_table_node2[];
extern signed char actor_status_ailment_kinds[];
extern const signed char actor_motion_turn_directions[];
extern const unsigned char actor_motion_octant_animations[];
extern signed char player_frame_update_counts[];
extern StageControl stage_control;
extern signed char stage_control_subphase;
extern const short actor_respawn_sector_inputs[];
extern RoundPlayerFlags stage_control_round_player_flags;
extern Rest53Vec_s43 actor_round_transition_target;
extern char actor_round_transition_points[];
extern void (*actor_action_handlers[])(Player_s47 *, int);
void actor_add_score_meter();
void actor_clear_link_state();
int actor_try_acquire_link_target();
void actor_release_held_stones();
void actor_update_form_model_visibility();
void actor_start_reaction_height_offset();
int actor_can_start_owned_item_action();
int actor_check_ledge_grab_state();
int actor_is_stalled_falling();
int actor_is_target_in_facing_cone();
int actor_has_nearby_actor_in_front();
float actor_target_actor_band_distance();
int actor_select_nearest_opponent();
float actor_target_point_band_distance();
int actor_select_nearest_target();
int actor_update_hold_timers();
int actor_consume_lock_release();
void actor_drain_gauge();
int actor_buttons_match_mask(GamePlayer *p, unsigned short mask);
void actor_place_attached_in_front(GamePlayer *p, signed char same_heading, float distance);
int actor_find_tagged_opponent();
int actor_find_tagged_opponent_b();
void actor_counter_38d4_update_thunk();
int actor_tick_press_counter();
void actor_start_recoil_slide();
int actor_recoil_slide_step();
int actor_anim_total_length();
int actor_below_floor_check();
int actor_consume_special_request();
void actor_flash_palette_tick();
int vec_heading_toward();
int actor_heading_to_target();
int actor_heading_to_sub_target();
int actor_heading_to_goal_point();
int actor_pad_direction_octant();
int actor_check_target_dash_direction();
int actor_apply_special_grab_action();
int actor_snap_floor_height_ahead();
void actor_spawn_landing_surface_effect();
void actor_spawn_heavy_landing_effect();
void item_effect_slot_start();
void actor_add_player_score();
int actor_try_pickup_nearby_collectible();
int actor_update_animation_flags();
void actor_select_player_animation(Actor_s9 *actor, unsigned char animation);
void actor_remap_variant_animation(Actor_s9 *actor, unsigned char animation);
void actor_select_default_animation(Actor_s9 *actor, unsigned char animation);
void actor_select_common_animation(Player_s10 *p, unsigned char id);
void actor_select_stage_animation(Player_s10 *p, unsigned char id);
void actor_find_nearest_enemy_and_ally();
void actor_lookup_frame_cue();
void actor_set_animation_pair();
void actor_play_slot_animation(Actor_s11 *p, signed char slot);
int actor_stick_heading();
void actor_rise_step();
int actor_stick_held();
int actor_button_100_pressed();
int actor_stick_direction_quadrant();
void actor_snap_to_ground_shape();
int actor_landing_check();
void actor_stick_ground_move();
signed char actor_command_lookup();
signed char actor_command_available();
int actor_command_pair_select();
int actor_attack_button_kind();
int actor_has_both_action_flags();
int actor_select_held_item_attack();
int actor_set_stance_on_flag80();
int actor_resolve_attack_command();
int actor_try_trigger_held_item_action();
int actor_predicate_always_true();
int actor_check_tagged_opponent_grab();
int actor_find_partner_opponent();
int actor_target_within_attack_range();
int actor_find_nearest_cylinder_opponent();
int actor_check_opponent_grab_range();
int actor_find_nearest_down_target();
int actor_target_above_check();
int actor_target_attackable_check();
int actor_list_find_type9_below();
int actor_try_wall_jump_probe();
int actor_try_stage_anchor_action();
int actor_held_item_is_kind_one();
void actor_start_carried_throw_action();
int actor_dispatch_context_action();
void actor_apply_uniform_model_scale(ScaleActor_s25 *p, float scale);
void actor_set_run_velocity_from_heading();
int actor_enter_knockback_state();
void actor_enter_idle_action();
void actor_apply_run_table_velocity();
void actor_enter_run_action(CanonActor_s27 *e, signed char alternate);
void actor_enter_brake_action();
void actor_enter_dash_start_action();
void actor_enter_jump_squat_action();
void actor_apply_jump_takeoff_velocity();
void actor_apply_vertical_jump_velocity();
void actor_apply_air_jump_velocity();
void actor_apply_elevated_jump_velocity();
void actor_play_jump_variant_animation();
void actor_enter_jump_action();
void actor_enter_land_action(Actor_s31 *p, signed char mode);
void actor_turn_toward_target();
void actor_turn_toward_goal_point();
void actor_select_reaction();
void actor_begin_move_action();
void actor_begin_pickup_turn(CanonActor_s32 *e, signed char mode);
void actor_release_held_item_flagged();
void actor_release_held_item_alternate();
void actor_play_held_item_cue();
void actor_attach_picked_item();
void actor_enter_item_pickup_action(Actor_s33 *p, signed char mode);
void actor_enter_opponent_grab_action(Actor_s34 *p, signed char kind);
void actor_enter_guard_action();
void actor_enter_roll_action();
void player_begin_airborne_action(Player_s36 *player, signed char alternate);
void player_begin_recovery_action(RecoveryActor_s37 *object, signed char variant);
void player_begin_recovery_mode_action(RecoveryActor_s37 *e, signed char mode);
void actor_enter_status_ailment_action(Actor_s38 *actor, signed char status);
int actor_get_held_item_anchor_position();
void actor_grabbed_item_leap_start();
void actor_grabbed_item_state19_enter(Actor_s39 *p, signed char mode);
void actor_release_held_item_reset(Actor_s39 *p, signed char mode);
void actor_start_directional_motion(Actor_s40 *p, signed char dir);
void actor_enter_paired_special_action(Object_s41 *p, signed char mode);
void actor_begin_round_respawn(Actor_s42 *object, signed char variant);
int actor_apply_respawn_mode();
void actor_enter_round_transition_action();
void actor_enter_action_twenty_four();
void actor_enter_transform_action();
void actor_enter_revert_form_action();
void actor_play_knockdown_pose_primary();
void actor_play_knockdown_pose_secondary();
void actor_enter_knockdown_action();
void actor_enter_target_leap_action();
void actor_enter_ledge_hang_action();
void actor_enter_stage_launch_action(Object_s44 *p, signed char mode);
void actor_enter_tow_leap_action();
void actor_enter_mount_leap_action();
void actor_enter_anchor_trio_action();
void actor_enter_stage_switch_action();
ItemNode_s48 *actor_find_interactive_pole_node();
ItemNode_s48 *actor_find_pole_node_by_id(Player_s48 *p, unsigned char id);
int actor_align_position_to_pole(Player_s48 *p, float distance);
void actor_play_pole_swing_animation();
void actor_enter_pole_grab_action(Player_s48 *p, signed char alternate);
void actor_start_knockback_braking();
void actor_start_knockback_slide();
void actor_enter_hazard_trap_action(Player_s48 *p, signed char variant);
void actor_start_backward_hop();
void actor_carried_drop_begin(Player_s48 *p, signed char variant);
void actor_form_pose_begin();
void actor_turnaround_begin();
void actor_set_action(Player_s48 *p, signed char action, signed char arg);
void actor_return_to_neutral();
extern void ADXB_ExecOneAdx(int a4);
extern int ADXF_Open(int a4, int a5);
extern int gdrom_load_indexed_file_with_retry(int a4, int a5, int a6, int a7);
extern int text_entry_insert_substring(int a4, int a5, int a6, int a7);
extern signed char save_profile_get_status_flag(void);
extern int lobby_draw_player_score_label(int a4, int a5);
extern int lobby_update_player_icon_and_name(int a4);
extern int round_is_active_stage_four(void);
extern void selection_player_pick_begin(int a4);
extern int interp_int3_linear(int a4, int a5, int a6, int a7, int a8, int a9);
extern int collision_body_lower_extent_get(void *, void *);
extern int collision_regions_facing_max_top_y(void *, void *, int, int, int);
extern int collision_regions_heading_wall_probe(void *, float, int, int, void *);
extern int actor_launch_check_landing(void *);
extern int actor_launch_check_wall_bounce(void *);
extern int actor_launch_slam_init(int a4);
extern void boss_aim_target_position_update(void *);
extern int item_check_state8_team_mask(void *, void *);
extern void menu_synthesis_backdrop_tick(void *);
extern void menu_synthesis_preview_item_spawn(int a4, int a5, int a6);
extern void hud_spawn_radial_scale_envelope(int a4, int a5);
extern void effect_spawn_waypoint_burst(int, void *, void *);
extern void particle_effect_spawn_by_kind(void *, void *, int);
extern char *effect_owner_tether_chain_spawn(void *);
extern void effect_spawn_heading_projectile_launcher(int a4, int a5, int a6, int a7);
extern void effect_spark_launcher_alt_spawn(int a4, int a5, int a6, int a7);
extern int render_strip_apply_preset(int a4);
extern int matrix_stack_pop_levels(int a4);
extern void vector3_add_in_place(void *, void *);
extern int nlsnd_pack_unload_sync(int a4);
extern int nlsnd_pack_unload_async(int a4);
extern int nlsnd_enqueue_command(int a4);
extern int kamui_zero_memory(int a4, int a5);
extern int mw_rna_dma_slot_alloc(int a4);
extern int kamui_select_interlace_field(int a4, int a5);
extern int SJMEM_IsGetChunk(int a4, int a5, int a6, int a7);
extern void _setsbit(int a4, int a5, int a6);
extern void access_session_read_active_config(int a4, int a5, int a6, int a7, int a8, int a9);
extern void access_tcp_drop(int a4, int a5);
extern int access_tcp_generate_local_port(int a4);
extern int access_tcp_get_sockopt(int a4, int a5, int a6, int a7);
extern int access_tcp_listen(int a4, int a5, int a6);
extern void actor_aim_setup_anim16(int a4);
extern void actor_air_combo_launch_start(void *);
extern void actor_anim52_fall_land_tick(int a4);
extern void actor_attach_angle_dispatch(void *);
extern void actor_attach_angle_fall_tick(void *);
extern int actor_attach_angle_path_tick(int a4);
extern void actor_attach_angle_start(void *);
extern int actor_attach_hold_fall_tick(int a4);
extern void actor_bounce_float_start(int a4);
extern void actor_bounce_launch_tick(int a4);
extern int actor_bounce_reflect_check(void *);
extern void actor_carried_start(int a4);
extern int actor_carried_warp_fall_tick(int a4);
extern void actor_carry_throw_release(void *);
extern void actor_charge_blast_start(int a4);
extern void actor_charge_hop_launch(int a4);
extern void actor_clear_reciprocal_partner();
extern void actor_clear_valid_unless_subtype32(void *);
extern void actor_crouch_launch_tick(int a4);
extern void actor_dispatch_held_item_flurry(void *);
extern void actor_dispatch_held_item_launch(void *);
extern void actor_dispatch_primary_state(int a4);
extern void actor_distance_attachment_spawn(void *);
extern void actor_dive_drop_begin(void *);
extern void actor_end_launch_form(void *);
extern int actor_grab_barrage_dispatch(int a4, int a5, int a6, int a7);
extern int actor_grabbed_release_on_anim_end(int a4);
extern int actor_held_item_can_continue(void *);
extern void actor_held_release_by_flags(int a4);
extern void actor_high_jump_mirror_begin(int a4);
extern void actor_hit_apply_self_by_index(void *, int);
extern void actor_hit_compute_launch_velocity(void *);
extern void actor_hit_launch_partner_by_index(int a4, int a5);
extern int actor_hit_try_tech_recovery(int a4);
extern void actor_hold_start_snap_to_target(int a4);
extern void actor_hold_target_position(void *);
extern void actor_homing_pose33_inhibit_voice(int a4);
extern void actor_homing_volley_finish_tick(int a4);
extern void actor_hop_launch_tick(int a4);
extern void actor_install_indexed_timeline(void *, int);
extern void actor_item_power_throw_ground_tick(int a4);
extern int actor_item_set_down_air_tick(int a4);
extern void actor_item_swing_phase_dispatch(void *);
extern int actor_item_use_finish_tick(int a4);
extern void actor_jump_launch_enter(int a4);
extern void actor_kind_hop_dispatch(void *);
extern void actor_kind_hop_tick(void *);
extern void actor_knockback_bounce_begin(int a4);
extern void actor_landing_enter_snap(void *);
extern void actor_leap23_releap_start(int a4);
extern void actor_pair_reset_hover_scales(int a4);
extern void actor_phase_five_enter(int a4);
extern int actor_play_cycled_sound(void *);
extern void actor_play_group_four_intro(int a4);
extern void actor_pop_launch_dispatch(void *);
extern void actor_release_hold_drop(int a4);
extern void actor_select_sound_timeline(void *, int, int, int);
extern void actor_snap_to_target_anim_begin(int a4);
extern int actor_spawn_rotating_model_effect(int a4, int a5, int a6, int a7);
extern void actor_spin_lift_smoke_puff(int a4);
extern void actor_start_leap_anim16(int a4);
extern void actor_start_pitched_launch(void *);
extern void actor_step_target_angle(int a4, int a5);
extern void actor_stick_velocity_update(int a4, float f4);
extern void actor_substate_dodge_or_action_dispatch(int a4);
extern void actor_subtype_anim_dispatch(void *);
extern void actor_subtype_anim_fall_tick(int a4);
extern void actor_subtype_anim_launch_start(void *);
extern void actor_target_ride_wait(void *);
extern int actor_tick_frame_phase(int a4, int a5, int a6, int a7);
extern void actor_tick_timeline_events(void *);
extern int actor_try_start_dash_mode(int a4);
extern int actor_velocity_heading_angle16(void *);
extern void actor_wait_animation_then_fall(int a4);
extern void adxf_SetCmdHstry(int a4, int a5, int a6, int a7, int a8);
extern int adxsjd_get_wr(int a4, int a5, int a6, int a7);
extern int adxt_check_adx_header(int a4, int a5, int a6);
extern void adxt_start_sj(int a4, int a5);
extern void adxt_stream_play_track(int a4, int a5, int a6, int a7);
extern int ai_find_actor_targeting_self(int a4);
extern void ai_script_steer_cached_heading(int a4);
extern void ai_script_store_target_xz_distance(int a4);
extern void anim_channel_advance_keyframe(int a4, int a5, int a6);
extern void anim_channel_start_animation(void *, int, int, int, int);
extern int anim_channels_update_playback(void *);
extern int audio_play_default_effect(int);
extern void audio_play_default_positioned_effect(int, void *);
extern void audio_schedule_delayed_track(int a4, int a5, int a6, int a7);
extern float camera_max_player_focus_dist(int a4);
extern void camera_script_select_start(int a4);
extern int collision_body_lower_extent_get(void *, void *);
extern int collision_body_region_fetch(void *, void *);
extern int collision_body_rising(void *);
extern int collision_box_sphere_touching(int a4, int a5);
extern void collision_point_transform_by_part(int a4, int a5, int a6);
extern void *collision_region_find_by_kind(void *, int);
extern int collision_regions_heading_wall_probe(void *, float radius, int angle, int limit, void *);
extern int collision_shape_entry_get(int a4, int a5, int a6, int a7);
extern void collision_shape_push_axis_dispatch(int a4, int a5, int a6);
extern float collision_upper_extent(void *);
extern void debug_text_set_list_type(int a4);
extern int deform_model_node_lookup(int a4, int a5, int a6, int a7);
extern void difficulty_rank_player_hit_step_a(void *);
extern void difficulty_rank_player_hit_step_b(void *);
extern int difficulty_rank_player_hit_step_c();
extern void difficulty_rank_player_plus_two(void *);
extern void dual_model_ring_animate_frames(int a4);
extern void effect_action26_limb_child_spawn(int a4, int a5, int a6, int a7, int a8, int a9,
                                             int a10, int a11);
extern void effect_anchor_beam_frame_cycle(int a4);
extern void effect_attachment_wait_gate_open(int a4);
extern void effect_burst_frame_advance(int a4);
extern int effect_center_burst_frame_advance3(int a4);
extern int effect_center_burst_frame_advance4(int a4);
extern void effect_cycle_eight_model_frames(int a4);
extern void effect_cycle_six_model_frames(int a4);
extern void effect_damage_flash_spawn(int a4);
extern void effect_flame_puff_animate(int a4);
extern void effect_launched_beam_check_impact(int a4);
extern int effect_orbit_spawn(int a4, int a5);
extern void effect_owner_column_spawn(void *);
extern char *effect_owner_reach_trail_spawn(void *, int);
extern void effect_parts_swing_step(int a4);
extern void effect_phase_tick_timeout_reset(int a4);
extern void effect_radial_burst_advance_frame(int a4);
extern void effect_spark_launcher_spawn(int a4, int a5, int a6, int a7);
extern void effect_spawn_aimed_model_flare(int a4, int a5, int a6);
extern void effect_spawn_at_position(int, void *);
extern void effect_spawn_gauge_spark_emitter(void *);
extern void effect_spawn_growing_burst(void *, int);
extern void effect_spawn_kind_burst_ring(int, void *);
extern char *effect_spawn_linked_arms(void *, int);
extern int effect_spawn_owner_anchored_model();
extern void effect_spawn_owner_sequence(int a4, int a5);
extern void effect_spawn_player_charge(int a4, int a5);
extern void effect_spawn_player_model_overlay(int, int);
extern void effect_spawn_player_node_position(int, void *);
extern void effect_spawn_player_particle_pair(void *, int);
extern void effect_spawn_pop_shrink(void *, int a5);
extern void effect_spawn_screen_fade_hold(int a4);
extern void effect_spin_ring_spawn(int a4, int a5, int a6, int a7);
extern void effect_stage_player_status_spawn(void *, int);
extern void effect_start_chain_model_links(void *, int);
extern void effect_tick_damage_marker_flash(int a4);
extern int effect_tick_eight_frame_sprite(int a4);
extern void effect_tick_four_frame_ring(int a4);
extern void effect_vector_lerp_xyzw(int a4, int a5, int a6, int a7, int a8, int a9);
extern int equipment_tick_prompt_backdrop(int a4, int a5, int a6, int a7);
extern int gdFsOpenG(int a4, int a5);
extern void geom_ray_intersect_yz(int a4, int a5, int a6, int a7, int a8);
extern void interp_float4_linear(int a4, int a5, int a6, int a7, int a8, int a9);
extern int item204_tick_hit_flash(int a4);
extern void item_apply_explicit_model_timing(int a4, int a5);
extern void item_assign_variant_loadout(void *);
extern void item_bounce_hop_state(int a4);
extern int item_check_player_interaction(void *, int, void *);
extern void item_enter_state(void *, int, int);
extern void item_event_message_then_end_phase(int a4);
extern void item_event_message_then_stage_one(int a4);
extern void item_event_select_unlock_entry(int a4);
extern void item_held_spin_effect_states(int a4);
extern void item_held_wobble_pulse(int a4);
extern void item_hit_variant_recovery_tick(int a4);
extern int item_launch_style_drop(void *, int, float, signed char);
extern int item_query_ground_height(void *, void *);
extern int item_spawn_random_thrown(int a4, int a5, int a6);
extern int item_tick_owner_model_effect(int a4, int a5, int a6, int a7);
extern void item_timed_recoil_initialize(int a4);
extern void item_tracking_shot_dispatch(int a4);
extern void kamui_submit_packed_background(int a4, int a5, int a6, int a7);
extern void kamui_submit_raw_color_triangle(int a4, int a5, int a6, int a7);
extern void kamui_submit_textured_triangle_packet(int a4, int a5, int a6, int a7);
extern int kdSetARControlEx(int a4, int a5, int a6);
extern int kdSetAllStatusRequestEx(int a4, int a5);
extern int kdSetDeviceKillEx(int a4, int a5);
extern int kdSetDeviceRequestEx(int a4, int a5);
extern int kdSetDeviceResetEx(int a4, int a5);
extern int kdSetFT4ControlEx(int a4, int a5, int a6);
extern int kdSetGetConditionEx(int a4, int a5, int a6);
extern int kdSetGetMediaInfoEx(int a4, int a5, int a6, int a7);
extern int kmyBlankScreen(int a4);
extern int kmyDeleteNativeBuffer(int a4, int a5);
extern int kmyGetBGPlaneBase(int a4, int a5);
extern int kmySetPassDepth(int a4, int a5, int a6, int a7);
extern int kmySetupTA(int a4);
extern int kmyUseAnotherList(int a4, int a5);
extern void lobby_update_primary_ready_label(int a4);
extern int maple_decide_presence(int a4);
extern int maple_endpoint_enable_mask(int a4);
extern int math_atan_angle16(float);
extern float math_cos_angle16(int angle);
extern float math_signed_sqrt(float);
extern float math_sin_angle16(int);
extern int matrix_extract_origin_thunk(void *, void *);
extern int matrix_extract_translation_vec3(void *, void *);
extern void menu_banner_object_spawn(int a4);
extern int menu_cursor_player_step_v_clamp(int a4, int a5, int a6);
extern int menu_input_adjust_wrapped_value(int a4, int a5, int a6, int a7, int a8, int a9, int a10);
extern void menu_spawn_screen_object(int a4, int a5, int a6);
extern int menu_spawn_selection_cursor(int a4);
extern int model_bank_update_object_bounds(int a4, int a5, int a6);
extern int model_header_rebind_group_textures(int a4, int a5);
extern int modem_dial_char_allowed(int a4);
extern void modem_dp_start_tone_generator(int a4);
extern void modem_dte_apply_line_config(int a4);
extern void modem_dte_finish_break_rx(int a4);
extern int modem_dte_queue_tx_break(int a4, int a5);
extern void modem_flash_read_profile(int a4, int a5);
extern void modem_format_unsigned_radix(int a4, int a5, int a6, int a7);
extern int modem_link_read_bytes(int a4, int a5);
extern int modem_pacing_tick_output_queue(int a4);
extern int modem_pack_line_status(int a4);
extern void modem_tci_dce_break_rx(int a4);
extern int modem_v25ter_put(int a4);
extern void modem_write_biquad(int a4, int a5, int a6, int a7, int a8, int a9);
extern int motion_vector_state_countdown(int a4, int a5, int a6, int a7);
extern int mpdrv_sdckbenable(int a4);
extern void mwRnaPause(int a4);
extern void mwRnaSetFilter(int a4, int a5, int a6);
extern void mwRnaSetOutVol(int a4, int a5);
extern int net_packet_send_fragments(int a4);
extern int network_channel_open_configured(int a4, int a5, int a6, int a7);
extern void network_lcp_reset(int a4);
extern int network_pp_ipcp_monitor(int a4);
extern int network_pp_lcp_monitor(int a4);
extern void network_profile_command_handle(int a4, int a5, int a6);
extern void nlsnd_sound_set_envelope_level(int a4, int a5);
extern void nlsnd_sound_set_filter_values(int a4, int a5, int a6);
extern void nlsnd_sound_set_pitch(int a4, int a5, int a6);
extern void nlsnd_sound_set_volume(int a4, int a5);
extern void owner_ring_effect_spawn(int a4);
extern int packet_driver_transmit_ppp(int a4, int a5);
extern void player_audio_play_ko_and_voice(int, int);
extern void player_clear_timer_entries(void *);
extern void player_env_cue_play_bank0(signed char, signed char);
extern void player_env_cue_play_bank1(signed char, signed char);
extern void player_env_cue_play_bank3(int, int);
extern void player_hit_apply_row_damage_only(int a4, int a5, int a6);
extern void player_hit_apply_suppressed_damage(void *, int, void *);
extern void player_hit_reenter_command_state(int a4, int a5);
extern void player_link_present_list(int actor, int mode);
extern void player_palette_apply(int);
extern int player_palette_resolve_set(int a4);
extern int player_reload_form_model();
extern void player_request_clear_slot_state(int a4);
extern void player_request_queue_reset(int a4);
extern void player_reset_round_state(void *);
extern void player_restore_display_state(void *);
extern void player_select_action_aim_target(void *);
extern void player_sfx_play(int, int);
extern void player_sfx_play_footstep_variant(int, int);
extern void player_slot_draw_no_challenge(int a4);
extern void player_voice_play(void *, int);
extern int ppp_lcp_code_name(int a4);
extern void pulse_effect_spawn_owner_variant(void *, int);
extern int rand(void);
extern int ranking_panel_human_has_choice(int a4);
extern int render_begin_line_pass(int a4);
extern int render_clip_line_near_plane(int a4, int a5);
extern void render_emit_line_point_quad(int a4, int a5, int a6, float f4);
extern void render_emit_line_quad_middle(int a4, int a5, int a6, int a7, float f4, float f5);
extern void render_emit_line_quad_start_cap(int a4, int a5, int a6, int a7, float f4, float f5);
extern void render_project_world_to_screen(int a4, int a5);
extern int render_spawn_owner_attachment(int a4, int a5, int a6, int a7, int a8, int a9, int a10,
                                         int a11);
extern void result_screen_initials_a_spawn(int a4, int a5);
extern int round_is_active_stage_three(void);
extern int round_mode_is_mode1_sub6(void);
extern int round_timer_tick(int a4);
extern int scene_spawn_group_five_model(int a4);
extern int scene_spawn_group_four_model(int a4);
extern int scene_spawn_group_one_model(int a4);
extern int scene_spawn_group_six_model(int a4);
extern int scene_spawn_group_three_model(int a4);
extern int scene_spawn_group_two_model(int a4);
extern void score_table_record_unique_item(int, int, int);
extern int script_delay_command(int a4);
extern void smoke_puff_spawn_double_player_ring(signed char, void *);
extern void smoke_puff_spawn_player_ring(signed char, void *);
extern void smoke_puff_spawn_white_single(int a4, int a5);
extern void sound_test_refresh_track_count(int a4);
extern char *stage_anchor_trio_assign_states(void *, void *, int);
extern void stage_collision_register_dynamic_shapes(int a4, int a5);
extern void stage_drum_wave_effect(int a4);
extern void stage_event_alloc_indexed_objects(int a4);
extern void stage_item_chase_cue_tick(int a4);
extern void stage_item_chase_dispatch(int a4);
extern void stage_item_hide_and_reset_model(int a4);
extern void stage_item_pattern_animation(int a4, int a5);
extern void stage_item_pose_turn_to_target(int a4);
extern void stage_item_quiet_hide(int a4);
extern void stage_part_wait_180(int a4);
extern void stage_part_wait_300(int a4);
extern void stage_prop_emit_periodic_smoke(int a4);
extern void stage_select_wave_effect(int a4);
extern int stage_six_finale_active(void);
extern int stage_spawn_descending_item(int a4);
extern int stage_spawn_end_state_fade(int a4, int a5);
extern int stage_spawn_object_list(int a4, int a5, int a6);
extern void stage_update_wave_spawn_pair(int a4, int a5);
extern int stream_packet_decode_four_byte(int a4, int a5);
extern int surprise_item_popup_create(int a4, int a5);
extern int syRtcAicaGetCount(int a4);
extern int syRtcGetAndCheckCount(int a4);
extern int syTmrInt1SetEx(int a4, int a5, int a6, int a7);
extern int text_entry_trailing_prohibited_bytes(int a4, int a5);
extern int text_format_is_digit(int a4, int a5);
extern void texture_surface_build_words(int a4);
extern void time_split_hms_digits(int a4, int a5);
extern void vec3_transform_point_with_matrix(void *, void *);
extern float vector3_normalize_and_get_length(void *);
extern void vib_actor_start_custom(void *, int strength, int frequency, int duration);
extern void vib_actor_start_pattern(void *, int);
extern void vib_actor_tick_secondary_port(void *);
extern void vib_players_start_pattern_filtered(int a4);
extern void vmsfs_c_setfname(int a4, int a5, int a6);
extern int vmsfs_find_fat_run(int a4);
extern int vmsfs_name_equal(int a4, int a5);
extern int vmsfs_write_fat_once(int a4);
extern void vmu_player_prefs_load_defaults(int a4);
/* ---- section 1: s00a.c ---- */
#define player_camera_headings (*(char(*)[]) & player_camera_headings)
#define game_state (game_state.m0)
void actor_add_score_meter(kind, amount) int kind;
int amount;
{
    MeterState_s1 *state;

    if (kind < 0)
        return;
    if ((save_profile_get_status_flag() == 0 && kind == 0) ||
        (save_profile_get_status_flag() != 0 && kind == 2)) {
        state = (MeterState_s1 *)game_state;
        state->meter += amount;
        if (state->meter > 0x1869f)
            state->meter = 0x1869f;
    }
}
void actor_clear_link_state(actor) int actor;
{
    *(char *)(actor + 0x3714) = 0;
    *(short *)(actor + 0x3840) = 0;
    player_link_present_list(actor, 0);
}
int actor_try_acquire_link_target(actor)
int actor;
{
    unsigned char flag = *(unsigned char *)(actor + 0x3721);
    int out;

    if (flag) {
        if (!flag)
            goto blocked;
        if (item_definition_link_flags[flag * 52] & 1)
            goto blocked;
    }
    if (*(char *)(actor + 0x371d) != 0 || *(char *)(actor + 0x3726) != 0)
        return 0;
    if (!(*(unsigned short *)(actor + 0x430) & 0x100))
        goto blocked;
    else if (!(*(unsigned short *)(actor + 0x42c) & 0x3c00))
        goto blocked;
    {
        if (collision_regions_heading_wall_probe(
                (void *)actor, 0.0f,
                *(int *)(player_camera_headings + *(signed char *)(actor + 1) * 760) +
                    actor_stick_heading(actor),
                0x4000, (void *)(&out))) {
            *(int *)(actor + 0x3850) = out;
            return 1;
        }
    blocked:
        return 0;
    }
}
#undef player_camera_headings
#undef game_state
/* ---- section 2: s00b.c ---- */
void actor_release_held_stones(player, count, pattern) Actor_s2 *player;
int count;
int pattern;
{
    int remaining, angle, release_angle;

    if (!player->held_count)
        return;
    if (count && player->speed > 0.0f)
        audio_play_default_positioned_effect(17, (void *)(&player->position));

    switch (pattern) {
    case 0:
        if (player->target)
            angle = vec_heading_toward(&player->position, &player->target->position);
        else
            angle = player->heading;
        for (remaining = player->held_count; remaining > 0; remaining--) {
            if (count) {
                count--;
                if (player->held_count == 1) {
                    release_angle =
                        (angle + (int)((float)(rand() % 100 - 50) * 65536.0f / 360.0f)) & 0xffff;
                } else if (player->held_count == 2) {
                    if (player->held_count == remaining)
                        release_angle =
                            (angle + (int)((float)(rand() % 50) * 65536.0f / 360.0f)) & 0xffff;
                    else
                        release_angle =
                            (angle - (int)((float)(rand() % 50) * 65536.0f / 360.0f)) & 0xffff;
                } else {
                    angle += 0x5555;
                    release_angle = angle;
                }
                {
                    item_launch_style_drop((void *)(&player->position), release_angle,
                                           (float)(rand() % 10 * 50) + 800.0f,
                                           player->items[remaining - 1]);
                }
                player->items[remaining - 1] = 0;
                player->held_count--;
            }
        }
        break;
    case 1:
        angle = player->heading;
        for (remaining = player->held_count; remaining > 0; remaining--) {
            if (count) {
                count--;
                item_launch_style_drop((void *)(&player->position), angle, 1000.0f,
                                       player->items[remaining - 1]);
                player->items[remaining - 1] = 0;
                player->held_count--;
                angle += 0x5555;
            }
        }
        break;
    case 2:
        angle = (int)((float)(rand() % 36 * 10) * 65536.0f / 360.0f);
        for (remaining = player->held_count; remaining > 0; remaining--) {
            if (count) {
                count--;
                item_launch_style_drop((void *)(&player->position), angle, 800.0f,
                                       player->items[remaining - 1]);
                player->items[remaining - 1] = 0;
                player->held_count--;
                angle += 0x5555;
            }
        }
        break;
    }
}
/* ---- section 3: s00c.c ---- */
void actor_update_form_model_visibility(player) Player_s3 *player;
{
    ActorParts_s3 *parts;
    int zero;
    signed char visible = 1;
    player->row_a[player->row][player->part_a].visible = visible;
    player->row_b[player->row][player->part_b].visible = visible;
    parts = &player->parts;
    parts->left[0] = parts->right[0] = visible;
    zero = 0;
    switch (player->form) {
    case 6: {
        ActorParts_s3 *form_parts = &player->parts;
        form_parts->left[0] = form_parts->right[0] = zero;
        break;
    }
    }
    switch (player->state) {
    case 41:
    case 42:
        player->row_a[player->row][player->part_a].visible = zero;
        break;
    }
}
void actor_start_reaction_height_offset(player) Player_s3 *player;
{
    player->reaction = -96;
    player->timeout = 600;
    if ((player->offset = player->height + -200.0f) < 0.0f)
        player->offset = 0.0f;
    player->offset_time = 20;
}
int actor_can_start_owned_item_action(player)
Player_s3 *player;
{
    if (!player->state && player->item && player->item->kind == 203 &&
        player->item->owner_mask == (1 << player->index) &&
        !collision_body_rising((void *)(player)) &&
        item_check_player_interaction((void *)(player->item), 5, (void *)(player)))
        return 1;
    return 0;
}
/* ---- section 4: s00d.c ---- */
int actor_check_ledge_grab_state(actor)
Actor_s4 *actor;
{
    if (actor->velocity.y < -0.5f)
        return 1;
    if (!collision_body_rising((void *)(actor)) && actor->action != 38 &&
        actor->ledge_y > actor->floor_y + 10.0f && actor->position.y > actor->ledge_y - 20.0f &&
        actor->ledge_y > actor->position.y) {
        if (math_signed_sqrt(((float)actor->ledge[0] - actor->position.x) *
                                 ((float)actor->ledge[0] - actor->position.x) +
                             ((float)actor->ledge[1] - actor->position.z) *
                                 ((float)actor->ledge[1] - actor->position.z)) <= 30.0f)
            return 2;
    }
    return 0;
}
int actor_is_stalled_falling(actor)
Actor_s4 *actor;
{
    if (!actor->contact && actor->action == 5 && actor->velocity.y < -2.0f && !actor->velocity.x &&
        !actor->velocity.z)
        return 1;
    return 0;
}
/* ---- section 5: s00e.c ---- */
int actor_is_target_in_facing_cone(actor, target)
Actor_s5 *actor;
Actor_s5 *target;
{
    Vec3_s5 delta;
    float val;

    delta.x = target->position.x - actor->position.x;
    delta.z = target->position.z - actor->position.z;
    delta.y = 0.0f;
    vector3_normalize_and_get_length((void *)(&delta));

    val = math_signed_sqrt(actor->direction.x * actor->direction.x +
                           actor->direction.z * actor->direction.z) *
          math_signed_sqrt(delta.x * delta.x + delta.z * delta.z);
    if (val == 0.0f)
        val = 1.0e-7f;

    val = (actor->direction.x * delta.x + actor->direction.z * delta.z) / val;
    return val > math_cos_angle16(0x1c71);
}
int actor_has_nearby_actor_in_front(actor)
Actor_s5 *actor;
{
    float height;
    NearbyActor_s5 *nearby;
    float dist;
    if (actor->suppress_check)
        return 0;
    if ((nearby = (NearbyActor_s5 *)actor_find_interactive_pole_node(actor, 4)) != 0 &&
        collision_body_lower_extent_get((void *)(nearby->actor), (void *)(&height))) {
        dist = ABSF_s5(height - actor->position.y);
        if (dist < 8.0f) {
            if (actor_is_target_in_facing_cone(actor, nearby->actor))
                return 1;
        }
    }
    return 0;
}
/* ---- section 6: s00f.c ---- */
#define game_state (game_state.m1)
float actor_target_actor_band_distance(p, t, range)
GamePlayer *p;
GamePlayer *t;
TargetRange_s6 *range;
{
    int angle;
    float dx, dz, distance;
    int half;
    angle = (unsigned short)(p->heading - vec_heading_toward(&p->position, &t->position));
    if (angle & 0x8000)
        angle |= 0xffff0000;
    distance = math_signed_sqrt((dx = p->position.x - t->position.x) * dx +
                                (dz = p->position.z - t->position.z) * dz);
    if (!(range->middle_distance > distance) && range->far_distance > distance &&
        range->far_angle) {
        half = range->far_angle / 2;
        if (-half <= angle && angle <= half)
            return distance;
    }
    if (!(range->near_distance > distance) && range->middle_distance > distance &&
        range->middle_angle) {
        half = range->middle_angle / 2;
        if (-half <= angle && angle <= half)
            return distance;
    }
    if (range->near_distance > distance && range->near_angle) {
        half = range->near_angle / 2;
        if (-half <= angle && angle <= half)
            return distance;
    }
    return 1000000.0f;
}
int actor_select_nearest_opponent(p, range)
GamePlayer *p;
TargetRange_s6 *range;
{
    int i, selected = 0;
    float best, distance;
    best = 100000.0f;
    for (i = 0; i < 4; i++) {
        if (player_table[i].present && player_table[i].health > 0.0f) {
            if (p != &player_table[i]) {
                if (p->team != player_table[i].team) {
                    if ((distance = actor_target_actor_band_distance(p, &player_table[i], range)) !=
                            0.0f &&
                        best > distance) {
                        best = distance;
                        selected = player_table[i].player + 1;
                    }
                }
            }
        }
    }
    return selected;
}
float actor_target_point_band_distance(p, target, range)
GamePlayer *p;
Vec3_s6 *target;
TargetRange_s6 *range;
{
    int angle;
    float dx, dz, distance;
    int half;
    angle = (unsigned short)(p->heading - vec_heading_toward(&p->position, target));
    if (angle & 0x8000)
        angle |= 0xffff0000;
    distance = math_signed_sqrt((dx = p->position.x - target->x) * dx +
                                (dz = p->position.z - target->z) * dz);
    if (!(range->middle_distance > distance) && range->far_distance > distance &&
        range->far_angle) {
        half = range->far_angle / 2;
        if (-half <= angle && angle <= half)
            return distance;
    }
    if (!(range->near_distance > distance) && range->middle_distance > distance &&
        range->middle_angle) {
        half = range->middle_angle / 2;
        if (-half <= angle && angle <= half)
            return distance;
    }
    if (range->near_distance > distance && range->near_angle) {
        half = range->near_angle / 2;
        if (-half <= angle && angle <= half)
            return distance;
    }
    return 1000000.0f;
}
int actor_select_nearest_target(p, range)
GamePlayer *p;
TargetRange_s6 *range;
{
    int i, selected = 0;
    float best, distance;
    if (boss_battle_kind)
        return p->player + 1;
    best = 100000.0f;
    for (i = 0; i < 5; i++) {
        if (i < 4) {
            GamePlayer *c = &player_table[i];
            if (c->present && c->health > 0.0f) {
                if (p->player != c->player && p->team != c->team) {
                    if ((distance = actor_target_point_band_distance(p, &c->position, range)) !=
                            0.0f &&
                        best > distance) {
                        best = distance;
                        selected = player_table[i].player + 1;
                    }
                }
            }
        } else {
            if ((distance = actor_target_point_band_distance(p, &p->aim, range)) != 0.0f &&
                best > distance) {
                best = distance;
                selected = p->player + 1;
            }
        }
    }
    if (selected && selected != p->player + 1) {
        GamePlayer *chosen = &player_table[selected - 1];
        p->aim = chosen->position;
        p->target_actor = chosen;
    }
    return selected;
}
int actor_update_hold_timers(p)
GamePlayer *p;
{
    if (p->held_buttons & 0x200) {
        if (p->gauge_a < 3600)
            p->gauge_a++;
        if (p->gauge_a == 20)
            player_sfx_play(p->player, 97);
    } else {
        p->gauge_a = 0;
    }
    if (p->held_buttons & 0x80) {
        if (p->gauge_b < 3600)
            p->gauge_b++;
        if (p->gauge_b == 20)
            player_sfx_play(p->player, 97);
    } else {
        p->gauge_b = 0;
    }
    return 0;
}
int actor_consume_lock_release(p)
GamePlayer *p;
{
    if (p->b372e) {
        if (p->locked == 3 || p->locked == 5 || p->locked == 6)
            p->locked = 0;
        p->b372e = 0;
        return 1;
    }
    return 0;
}
void actor_drain_gauge(p, index) GamePlayer *p;
int index;
{
    if (0.0f > (p->power -= actor_gauge_drain_rates[p->kind][index] * 1.0f))
        p->power = 0.0f;
}
int actor_buttons_match_mask(GamePlayer *p, unsigned short mask)
{
    unsigned short held = p->w3836 | p->w3834 | p->pressed_buttons;
    if (held & mask & 0x280)
        return 1;
    return 0;
}
void actor_place_attached_in_front(GamePlayer *p, signed char same_heading, float distance)
{
    if (!same_heading) {
        ((GamePlayer *)p->partner)->position.x =
            p->position.x + distance * math_sin_angle16(p->heading);
        ((GamePlayer *)p->partner)->position.z =
            p->position.z + distance * math_cos_angle16(p->heading);
        ((GamePlayer *)p->partner)->position.y = p->position.y;
        ((GamePlayer *)p->partner)->heading = (unsigned short)(p->heading + 0x8000);
    } else {
        ((GamePlayer *)p->partner)->position.x =
            p->position.x + distance * math_sin_angle16(p->heading);
        ((GamePlayer *)p->partner)->position.z =
            p->position.z + distance * math_cos_angle16(p->heading);
        ((GamePlayer *)p->partner)->position.y = p->position.y;
        ((GamePlayer *)p->partner)->heading = p->heading;
    }
}
int actor_find_tagged_opponent(p)
GamePlayer *p;
{
    int i, slot;
    int action;
    for (i = 0; i < p->tag_count; i++) {
        for (slot = 0; slot < 4; slot++) {
            if (player_table[slot].health > 0.0f) {
                if (p->tags[i] == player_table[slot].serial) {
                    if ((action = player_table[slot].held_kind) != 15 && action != 37 &&
                        action != 63 && !player_table[slot].b3757) {
                        if (!game_state.f166 || slot != game_state.f16b)
                            return player_table[slot].player + 1;
                    }
                }
            }
        }
    }
    return 0;
}
int actor_find_tagged_opponent_b(p)
GamePlayer *p;
{
    int i, slot;
    int action;
    for (i = 0; i < p->tag_count; i++) {
        for (slot = 0; slot < 4; slot++) {
            if (player_table[slot].health > 0.0f) {
                if (p->tags[i] == player_table[slot].serial) {
                    if ((action = player_table[slot].held_kind) != 15 && action != 37 &&
                        action != 63 && !player_table[slot].b3757) {
                        if (!game_state.f166 || slot != game_state.f16b)
                            return player_table[slot].player + 1;
                    }
                }
            }
        }
    }
    return 0;
}
void actor_counter_38d4_update_thunk(p) GamePlayer *p;
{
    actor_tick_timeline_events((void *)(p));
}
int actor_tick_press_counter(p, counter)
GamePlayer *p;
unsigned char *counter;
{
    if ((p->pressed_buttons & 0x3f80) != 0) {
        if (*counter != 0)
            (*counter)--;
    }
    if (p->health)
        p->b3759 = 1;
    return *counter;
}
void actor_start_recoil_slide(p) GamePlayer *p;
{
    if (p->action == 26) {
        p->b3752 = 0;
        return;
    }
    if (p->ptr3774)
        p->h3864 = (p->h3864 - (int)(p->b373d * 737280.0f / 360.0f)) & 0xffff;
    else
        p->h3864 = (p->heading - (int)(p->b373d * 737280.0f / 360.0f)) & 0xffff;
    if (p->flash < 0)
        p->flash = 0;
    p->b3752 = 1;
}
int actor_recoil_slide_step(p)
GamePlayer *p;
{
    float **table;
    if (p->b3752) {
        table = anim_step_distance_tables;
        if (table[p->grab_value][p->b3752 - 1] > 0.0f) {
            p->position.x += 1.0f * (math_sin_angle16(p->h3864) * table[p->grab_value][p->b3752]);
            p->position.z += 1.0f * (math_cos_angle16(p->h3864) * table[p->grab_value][p->b3752]);
            p->b3752++;
            return 1;
        }
        p->b3752 = 0;
    }
    return 0;
}
int actor_anim_total_length(p)
GamePlayer *p;
{
    Model_s6 *model;
    AnimBank_s6 *bank;
    AnimFrame_s6 *frame;
    int sum = 0;
    short i = 0;
    model = ((Model_s6 *)p->model);
    if (model->bank[0] < 0)
        bank = common_anim_bank;
    else
        bank = player_anim_banks[model->bank[0]];
    do {
        frame = &bank->frames[model->first[0] + i];
        sum += frame->length;
        i++;
    } while (!(frame->flags & 0xc0));
    return sum;
}
int actor_below_floor_check(p)
GamePlayer *p;
{
    if (((p->action != 23) && (p->action != 29)) || ((p->action == 23) && (p->subphase == 1))) {
        if (p->position.y < stage_fall_out_y)
            return 1;
    }
    return 0;
}
int actor_consume_special_request(p)
GamePlayer *p;
{
    if (!p->held_item && !p->busy && round_is_active_stage_three() && !p->locked &&
        (p->request & 2)) {
        p->request &= ~2;
        return 1;
    }
    return 0;
}
void actor_flash_palette_tick(p) GamePlayer *p;
{
    if (p->flash_timer || p->flash_3743) {
        switch (p->flash_3743) {
        case 0x20:
            p->palette = 9;
            player_palette_apply(p->player);
            break;
        case 0x40:
            p->palette = 4;
            player_palette_apply(p->player);
            break;
        case 0x60:
            switch ((game_state.frame & 6) >> 1) {
            case 0:
                p->palette = 7;
                break;
            case 1:
                p->palette = p->base_palette;
                break;
            case 2:
                p->palette = 8;
                break;
            case 3:
                p->palette = p->base_palette;
                break;
            }
            player_palette_apply(p->player);
            break;
        case 0x80:
            p->palette = 5;
            player_palette_apply(p->player);
            break;
        case 0xa0:
            p->palette = 6;
            player_palette_apply(p->player);
            break;
        case 0xc0:
            p->palette = p->base_palette;
            if ((game_state.frame % 45) > 30) {
                if (game_state.frame % 3)
                    p->palette = 10;
            }
            player_palette_apply(p->player);
            break;
        }
        if (--p->flash_timer <= 0) {
            p->flash_3743 = 0;
            p->flash_timer = 0;
        }
    } else if (p->palette != p->base_palette) {
        p->palette = p->base_palette;
        player_palette_apply(p->player);
    }
}
int vec_heading_toward(from, to)
Vec3_s6 *from;
Vec3_s6 *to;
{
    float x, z;
    long angle;
    x = to->x - from->x;
    z = to->z - from->z;
    if (x == 0.0f)
        x = 1e-6f;
    angle = math_atan_angle16(-z / x) & 0xffff;
    if (0.0f > x)
        angle += 0x8000;
    angle += 0x4000;
    return (unsigned short)angle;
}
#undef game_state
/* ---- section 7: s01.c ---- */
#define player_camera_headings (*(CamEntry_s7(*)[]) & player_camera_headings)
int actor_heading_to_target(p)
Actor_s7 *p;
{
    float dx, dz;
    long angle;

    if (!p->target)
        return p->heading;
    dx = p->target->pos.x - p->pos.x;
    dz = p->target->pos.z - p->pos.z;
    if (dx == 0.0f)
        dx = 1e-6f;
    angle = math_atan_angle16(-dz / dx) & 0xffff;
    if (0.0f > dx)
        angle += 0x8000;
    angle += 0x4000;
    return (unsigned short)angle;
}
int actor_heading_to_sub_target(p)
Actor_s7 *p;
{
    float dx, dz;
    long angle;

    if (!p->sub_target)
        return p->heading;
    dx = p->sub_target->pos.x - p->pos.x;
    dz = p->sub_target->pos.z - p->pos.z;
    if (dx == 0.0f)
        dx = 1e-6f;
    angle = math_atan_angle16(-dz / dx) & 0xffff;
    if (0.0f > dx)
        angle += 0x8000;
    angle += 0x4000;
    return (unsigned short)angle;
}
int actor_heading_to_goal_point(p)
Actor_s7 *p;
{
    float dx, dz;
    long angle;

    dx = p->goal_pos.x - p->pos.x;
    dz = p->goal_pos.z - p->pos.z;
    if (dx == 0.0f)
        dx = 1e-6f;
    angle = math_atan_angle16(-dz / dx) & 0xffff;
    if (0.0f > dx)
        angle += 0x8000;
    angle += 0x4000;
    return (unsigned short)angle;
}
int actor_pad_direction_octant(p)
Actor_s7 *p;
{
    unsigned int dir = p->pad_input & 0x3c00;

    if (dir == 0x2000)
        return 1;
    else if (dir == 0x2400)
        return 2;
    else if (dir == 0x0400)
        return 3;
    else if (dir == 0x1400)
        return 4;
    else if (dir == 0x1000)
        return 5;
    else if (dir == 0x1800)
        return 6;
    else if (dir == 0x0800)
        return 7;
    else
        return 8;
}
int actor_check_target_dash_direction(p)
Actor_s7 *p;
{
    Actor_s7 *t;
    int state;
    int angle;

    if (p->lock_flag)
        goto out;
    if (p->ground_type)
        goto out;
    if (!p->target)
        goto out;
    if (p->target_dist < 250.0f && FABS_s7(p->pos.y - p->target->pos.y) <= 100.0f) {
        t = p->target;
        state = t->state;
        if (((state == 7 || state == 8) && t->state_timer <= 15 && t->field_134) ||
            (state == 26 && t->state_timer <= 15) || (state == 8 && t->state_timer <= 15)) {
            if (p->pad_trig & 0x0100) {
                p->evade_flag = 1;
                return 12;
            }
            if (p->pad_trig & 0x3c00) {
                p->evade_flag = 1;
                angle = (unsigned short)(player_camera_headings[p->player_id].angle +
                                         actor_stick_heading(p));
                angle = (angle - actor_heading_to_target(p)) & 0xffff;
                if (angle & 0x8000)
                    angle |= 0xffff0000;
                if (p->target->state != 26 && angle >= -3640 && angle <= 3640)
                    return 9;
                if (angle > 0 && angle <= 18204)
                    return 10;
                if (angle < 0 && angle >= -18204)
                    return 11;
                return actor_pad_direction_octant(p);
            }
        }
    }
out:
    return 0;
}
int actor_apply_special_grab_action(p, action)
Actor_s7 *p;
int action;
{
    difficulty_rank_player_hit_step_a((void *)(p));
    switch (action) {
    case 9:
        p->target_id = p->target->player_id;
        p->next_state = 33;
        p->next_sub = 2;
        actor_set_action((void *)(p), 33, 2);
        break;
    case 12:
        p->next_state = 5;
        p->next_sub = 4;
        actor_set_action((void *)(p), 5, 4);
        break;
    default:
        p->next_state = 21;
        p->next_sub = action;
        actor_set_action((void *)(p), 21, action);
        break;
    }
    return 0;
}
int actor_snap_floor_height_ahead(p)
Actor_s7 *p;
{
    int hit;

    p->floor_y = p->pos.y;
    hit = collision_regions_facing_max_top_y((void *)(p), (void *)(&p->floor_y), 0xf0, p->heading,
                                             0x8000);
    if (p->pos.y + 5.0f > p->floor_y) {
        p->pos.y = p->floor_y;
        p->floor_timer = 4;
        return 0;
    }
    if (hit) {
        if (p->pos.y + 60.0f > p->floor_y) {
            if (--p->floor_timer == 0) {
                p->pos.y = p->floor_y;
                p->floor_timer = 4;
            }
        }
        return 0;
    }
    p->floor_timer = 4;
    return 0;
}
void actor_spawn_landing_surface_effect(p) Actor_s7 *p;
{
    Vec3_s7 pos;

    if (p->ground_type != 2) {
        smoke_puff_spawn_player_ring(p->player_id, (void *)(&p->pos));
    } else {
        pos.x = p->pos.x;
        pos.z = p->pos.z;
        pos.y = p->water_y;
        effect_spawn_at_position(actor_landing_effect_kinds[p->char_type], (void *)(&pos));
    }
    if (p->ground_type == 5)
        player_env_cue_play_bank0(p->player_id, p->team);
    else
        player_env_cue_play_bank1(p->player_id, p->team);
}
void actor_spawn_heavy_landing_effect(p) Actor_s7 *p;
{
    Vec3_s7 pos;

    if (p->ground_type != 2) {
        smoke_puff_spawn_double_player_ring(p->player_id, (void *)(&p->pos));
    } else {
        pos.x = p->pos.x;
        pos.z = p->pos.z;
        pos.y = p->water_y;
        effect_spawn_at_position(actor_heavy_landing_effect_kinds[p->char_type], (void *)(&pos));
    }
    player_env_cue_play_bank0(p->player_id, p->team);
}
#undef player_camera_headings
/* ---- section 8: s02.c ---- */
void item_effect_slot_start(player, kind) char *player;
int kind;
{
    SpawnedEffect_s8 *effect;
    switch (kind) {
    case 74:
    case 120:
        if (((*((signed char *)(((char *)player) + 2))) == 14) &&
            (*((signed char *)(((char *)player) + 0x371c))))
            return;
        effect = (SpawnedEffect_s8 *)effect_spawn_linked_arms((void *)(player), kind);
        if (effect != 0) {
            *((signed char *)(((char *)player) + 0x389c)) = kind;
            *((short *)(((char *)player) + 0x389e)) = effect->marker;
            *((short *)(((char *)player) + 0x38a0)) = 900;
            *((short *)(((char *)player) + 0x38a2)) = 0;
        }
        break;
    case 36:
        if (*((signed char *)(((char *)player) + 0x38a4)))
            return;
        effect = (SpawnedEffect_s8 *)effect_owner_tether_chain_spawn((void *)(player));
        if (effect != 0) {
            *((signed char *)(((char *)player) + 0x38a4)) = kind;
            *((short *)(((char *)player) + 0x38a6)) = effect->marker;
            *((short *)(((char *)player) + 0x38a8)) = 600;
            *((short *)(((char *)player) + 0x38aa)) = 0;
        }
        break;
    case 62:
        if (*((signed char *)(((char *)player) + 0x38ac)))
            return;
        effect = (SpawnedEffect_s8 *)effect_owner_reach_trail_spawn((void *)(player), 0);
        if (effect != 0) {
            *((signed char *)(((char *)player) + 0x38ac)) = kind;
            *((short *)(((char *)player) + 0x38ae)) = effect->marker;
            *((short *)(((char *)player) + 0x38b0)) = 600;
            *((short *)(((char *)player) + 0x38b2)) = 0;
        }
        break;
    case 65:
        if (((LastSlot_s8 *)player)->kind != 0)
            return;
        ((LastSlot_s8 *)player)->kind = kind;
        ((LastSlot_s8 *)player)->marker = 0;
        ((LastSlot_s8 *)player)->time = 1080;
        ((LastSlot_s8 *)player)->extra = 780;
        break;
    default:
        break;
    }
}
void actor_add_player_score(player, points) ScorePlayer_s8 *player;
int points;
{
    if (selection_team_rule || player->flag)
        return;
    player_selection_slots[player->id].score += points;
    if (player_selection_slots[player->id].score > 99999999)
        player_selection_slots[player->id].score = 99999999;
}
int actor_try_pickup_nearby_collectible(player)
PickupPlayer_s8 *player;
{
    Collectible_s8 *object;
    Collectible_s8 *nearest;
    float best;
    float distance;
    PickupVector_s8 pos, local, direction;
    float height;
    int type;
    unsigned char id;

    if (player->energy) {
        for (best = 9999.0f, nearest = 0, object = item_object_list_head[0]; object;
             object = object->next) {
            if (!(item_definitions[object->item.id].kind == 3 || object->item.id == 79 ||
                  object->item.id == 80 || object->item.id == 81 || object->item.id == 82 ||
                  object->item.id == 121 || (player->pickup.mode == 4 && object->item.id == 25) ||
                  item_definitions[object->item.id].kind == 4 ||
                  (item_definitions[object->item.id].kind == 6 && object->category != 6) ||
                  item_definitions[object->item.id].kind == 9))
                continue;
            if (object->item.state != 2)
                continue;
            pos.x = object->position.x;
            pos.z = object->position.z;
            if (object->matrix) {
                matrix_extract_translation_vec3((void *)(object->matrix), (void *)(&pos));
                local = object->position;
                vec3_transform_point_with_matrix((void *)(&local), (void *)(object->matrix));
                pos.x += local.x;
                pos.y += local.y;
                pos.z += local.z;
            }
            pos.x -= player->position.x;
            pos.z -= player->position.z;
            distance = _builtin_sqrtf(pos.x * pos.x + pos.z * pos.z);
            if (player->pickup.mode == 4 && object->item.id == 25) {
                if (150.0f > distance)
                    if (100.0f > _builtin_fabsf(object->position.y - player->position.y))
                        if (best > distance) {
                            best = distance;
                            nearest = object;
                        }
            } else if (object->item.id == 198) {
                if (120.0f > distance)
                    if (100.0f > _builtin_fabsf(object->position.y - player->position.y))
                        if (best > distance) {
                            best = distance;
                            nearest = object;
                        }
            } else if (100.0f > distance)
                if (collision_body_lower_extent_get((void *)((char *)object), (void *)(&height)))
                    if (100.0f > _builtin_fabsf(height - player->position.y))
                        if (best > distance) {
                            best = distance;
                            nearest = object;
                        }
        }
        if (nearest) {
            switch (item_definitions[nearest->item.id].kind) {
            case 3:
                switch (nearest->item.id) {
                case 74:
                case 120:
                    item_effect_slot_start((char *)player, nearest->item.id);
                    score_table_record_unique_item(player->player_id, nearest->item.id,
                                                   nearest->marker);
                    item_enter_state((void *)((char *)nearest), 10, player->player_id);
                    player_sfx_play(player->player_id, 81);
                    break;
                case 117:
                    matrix_extract_origin_thunk(
                        (void *)(player_table_node0[player->player_id].ptr + 40),
                        (void *)(&direction));
                    direction.x -= player->position.x;
                    direction.y -= player->position.y;
                    direction.z -= player->position.z;
                    direction.y += 50.0f;
                    effect_spawn_player_node_position(player->player_id, (void *)(&direction));
                    player_sfx_play(player->player_id, 19);
                    item_assign_variant_loadout((void *)((char *)player));
                    score_table_record_unique_item(player->player_id, nearest->item.id,
                                                   nearest->marker);
                    item_enter_state((void *)((char *)nearest), 11, player->player_id);
                    break;
                default:
                    switch (nearest->item.id) {
                    case 16:
                    case 17:
                    case 18:
                    case 83:
                    case 84:
                    case 85:
                    case 86:
                    case 87:
                    case 88:
                    case 104:
                        player->energy += (float)item_definitions[nearest->item.id].life;
                        break;
                    }
                    if (player->energy > 1000.0f)
                        player->energy = 1000.0f;
                    player_sfx_play(player->player_id, 76);
                    score_table_record_unique_item(player->player_id, nearest->item.id,
                                                   nearest->marker);
                    item_enter_state((void *)((char *)nearest), 10, player->player_id);
                    difficulty_rank_player_plus_two((void *)((char *)player));
                    break;
                }
                break;
            case 6:
                item_enter_state((void *)((char *)nearest), 10, player->player_id);
                player_sfx_play(player->player_id, 48);
                switch (nearest->item.value) {
                default:
                    return 1;
                case 0:
                    actor_add_player_score((char *)player, 1000);
                    actor_add_score_meter(player->player_id, 3);
                    break;
                case 1:
                    actor_add_player_score((char *)player, 500);
                    actor_add_score_meter(player->player_id, 2);
                    break;
                case 2:
                    actor_add_player_score((char *)player, 100);
                    actor_add_score_meter(player->player_id, 1);
                    break;
                case 3:
                    actor_add_player_score((char *)player, 2000);
                    actor_add_score_meter(player->player_id, 4);
                    break;
                case 4:
                    actor_add_player_score((char *)player, 3000);
                    actor_add_score_meter(player->player_id, 5);
                    break;
                case 5:
                    actor_add_player_score((char *)player, 5000);
                    actor_add_score_meter(player->player_id, 8);
                    break;
                case 6:
                    actor_add_player_score((char *)player, 8000);
                    actor_add_score_meter(player->player_id, 10);
                    break;
                }
                break;
            case 0:
                if (!player->pickup.busy)
                    if (nearest->item.id == 25) {
                        actor_attach_picked_item((char *)player, (char *)nearest);
                        player_sfx_play(player->player_id, 14);
                    }
                if ((id = nearest->item.id) == 79 || id == 80 || id == 81 || id == 82 ||
                    id == 121) {
                    score_table_record_unique_item(player->player_id, nearest->item.id,
                                                   nearest->marker);
                    item_enter_state((void *)((char *)nearest), 10, player->player_id);
                }
                break;
            case 4:
                if (player->pickup.count < 3) {
                    player->pickup.stones[player->pickup.count] = nearest->item.value;
                    player->pickup.count++;
                    item_enter_state((void *)((char *)nearest), 10, player->player_id);
                    actor_add_score_meter(player->player_id, 5);
                    player_sfx_play(player->player_id, 18);
                    if (player->pickup.count < 3)
                        if (!actor_respawn_sfx_slots[player->player_id].quiet)
                            audio_play_default_effect(147 + player->player_id);
                    effect_spawn_kind_burst_ring(nearest->item.value,
                                                 (void *)((float *)&nearest->position));
                } else
                    return 0;
                break;
            case 9:
                score_table_record_unique_item(player->player_id, nearest->item.id,
                                               nearest->marker);
                player_sfx_play(player->player_id, 81);
                item_enter_state((void *)((char *)nearest), 10, player->player_id);
                break;
            }
            return 1;
        }
    }
    return 0;
}
/* ---- section 9: s03.c ---- */
#define anim_command_banks (anim_command_banks.m0)
int actor_update_animation_flags(actor)
Actor_s9 *actor;
{
    if (actor->pending) {
        actor->pending--;
        actor->active_flags = actor->animation_flags | actor->active_flags;
        return 1;
    }
    actor->active_flags = actor->animation_flags;
    return 0;
}
void actor_select_player_animation(Actor_s9 *actor, unsigned char animation)
{
    actor->animation = animation;
    actor->frames = &anim_command_banks[player_table_character[actor->player].bank][animation];
    actor->delay = 0;
    actor->phase = 0;
}
void actor_remap_variant_animation(Actor_s9 *actor, unsigned char animation)
{
    switch (actor->kind) {
    case 195:
        if (animation == 0)
            animation = item_style_definitions[actor->variant].id[0];
        else
            animation = item_style_definitions[actor->variant].id[1];
        break;
    case 200:
        if (animation == 0)
            animation = item_style_anim_picks[actor->variant].id[0];
        else
            animation = item_style_anim_picks[actor->variant].id[1];
        break;
    }
    actor->animation = animation;
    actor->frames = (Frame_s9 *)anim_command_bank_common[0] + animation;
    actor->delay = 0;
    actor->phase = 0;
}
void actor_select_default_animation(Actor_s9 *actor, unsigned char animation)
{
    actor->animation = animation;
    actor->frames = (Frame_s9 *)anim_command_bank_common[0] + animation;
    actor->delay = 0;
    actor->phase = 0;
}
#undef anim_command_banks
/* ---- section 10: s04.c ---- */
#define game_state (game_state.m2)
#define player_table (*(Player_s10(*)[]) & player_table)
#define anim_command_banks (anim_command_banks.m1)
void actor_select_common_animation(Player_s10 *p, unsigned char id)
{
    p->anim_id = id;
    p->anim = (AnimEntry_s10 *)player_hit_row_tables[0] + id;
    p->anim_frame = 0;
    p->anim_flag = 0;
}
void actor_select_stage_animation(Player_s10 *p, unsigned char id)
{
    p->anim_id = id;
    p->anim = anim_command_banks.def[(int)(current_stage + 16)] + id;
    p->anim_frame = 0;
    p->anim_flag = 0;
}
void actor_find_nearest_enemy_and_ally(p) Player_s10 *p;
{
    float ally, enemy, distance;
    int i;

    if (p->state == 8) {
        if (p->action != 116 && p->action != 102)
            return;
    }
    if (game_state.forced) {
        p->enemy = &player_table[game_state.forced_index];
        p->ally = p;
        p->enemy_distance = p->ally_distance = 100000.0f;
        if (player_table[game_state.forced_index].kind == 12)
            player_select_action_aim_target((void *)(p));
        else
            boss_aim_target_position_update((void *)(p));
        if (p->target)
            return;
    }
    enemy = ally = 100000.0f;
    p->enemy = p;
    for (i = 0; i < 4; i++) {
        if (p != &player_table[i])
            if (player_table[i].active) {
                if (p->team != player_table[i].team) {
                    distance = math_signed_sqrt(
                        (p->pos.x - player_table[i].pos.x) * (p->pos.x - player_table[i].pos.x) +
                        (p->pos.z - player_table[i].pos.z) * (p->pos.z - player_table[i].pos.z));
                    if (enemy > distance) {
                        enemy = distance;
                        p->enemy = &player_table[i];
                        p->enemy_distance = enemy;
                    }
                } else {
                    distance = math_signed_sqrt(
                        (p->pos.x - player_table[i].pos.x) * (p->pos.x - player_table[i].pos.x) +
                        (p->pos.z - player_table[i].pos.z) * (p->pos.z - player_table[i].pos.z));
                    if (ally > distance) {
                        ally = distance;
                        p->ally = &player_table[i];
                        p->ally_distance = ally;
                    }
                }
            }
    }
    p->enemy_distance = p->ally_distance = 100000.0f;
    enemy = ally = 100000.0f;
    for (i = 0; i < 4; i++) {
        if (p != &player_table[i])
            if (player_table[i].active)
                if (player_table[i].mode != 3)
                    if (!player_table[i].hidden) {
                        if (p->team != player_table[i].team) {
                            if (player_table[i].health > 0.0f) {
                                distance = math_signed_sqrt((p->pos.x - player_table[i].pos.x) *
                                                                (p->pos.x - player_table[i].pos.x) +
                                                            (p->pos.z - player_table[i].pos.z) *
                                                                (p->pos.z - player_table[i].pos.z));
                                if (enemy > distance) {
                                    enemy = distance;
                                    p->enemy = &player_table[i];
                                    p->enemy_distance = enemy;
                                }
                            }
                        } else {
                            distance = math_signed_sqrt((p->pos.x - player_table[i].pos.x) *
                                                            (p->pos.x - player_table[i].pos.x) +
                                                        (p->pos.z - player_table[i].pos.z) *
                                                            (p->pos.z - player_table[i].pos.z));
                            if (ally > distance) {
                                ally = distance;
                                p->ally = &player_table[i];
                                p->ally_distance = ally;
                            }
                        }
                    }
    }
    p->target = p->enemy;
    p->target_pos = p->enemy->pos;
}
#undef game_state
#undef player_table
#undef anim_command_banks
/* ---- section 11: s05.c ---- */
#define player_camera_headings (*(PadState_s11(*)[]) & player_camera_headings)
void actor_lookup_frame_cue(p, kind, hi, lo) Actor_s11 *p;
int kind;
int hi;
int lo;
{
    int i;
    for (i = 0; actor_frame_cue_table[i].key != 0x9999; i++) {
        if (actor_frame_cue_table[i].key == (hi << 8) + lo &&
            actor_frame_cue_table[i].kind == (signed char)kind) {
            if (!(actor_frame_cue_table[i].frame > (int)p->models[1]->frame)) {
                p->cue_b = actor_frame_cue_table[i].b6;
                p->cue_c = actor_frame_cue_table[i].b7;
                p->cue_a = actor_frame_cue_table[i].b5;
                return;
            }
        }
    }
    p->cue_b = 0;
    p->cue_c = 0;
    p->cue_a = 0;
}
void actor_set_animation_pair(p, player1, group1, frame1, player2, group2, frame2) Actor_s11 *p;
int player1;
int group1;
int frame1;
int player2;
int group2;
int frame2;
{
    anim_channel_start_animation((void *)(p), 0, player1, group1, frame1);
    anim_channel_start_animation((void *)(p), 1, player2, group2, frame2);
    p->anim_player = player1;
    p->anim_key = (group1 << 8) | (unsigned char)frame1;
    p->anim_player2 = player2;
    p->anim_key2 = (group2 << 8) | (unsigned char)frame2;
    p->models[1]->blend = p->models[0]->blend = p->blend;
    if (p->kind != 12) {
        struct Parts_s11 *q = &p->parts;
        *q->flag_100 = *q->flag_10c = *q->flag_fc = *q->flag_108 = 1;
    }
    actor_select_sound_timeline((void *)(p), player1, group1, frame1);
}
void actor_play_slot_animation(Actor_s11 *p, signed char slot)
{
    signed char set;
    int group1, frame1, player1, player2, group2, frame2;
    if (!p->anim_set)
        set = 0;
    else
        set = item_definition_anim_sets[p->anim_set][0];
    if (!actor_slot_animation_sets[set][slot].direct) {
        if (!(player1 = actor_slot_animation_sets[set][slot].player1))
            player1 = p->player;
        if (!(player2 = actor_slot_animation_sets[set][slot].player2))
            player2 = p->player;
        group1 = actor_slot_animation_sets[set][slot].group1;
        group2 = actor_slot_animation_sets[set][slot].group2;
        frame1 = actor_slot_animation_sets[set][slot].frame1;
        frame2 = actor_slot_animation_sets[set][slot].frame2;
    } else {
        int index = actor_slot_animation_sets[set][slot].index;
        if (!p->b371c) {
            if (!(player1 = actor_kind_slot_animations[index][p->kind].player1))
                player1 = p->player;
            if (!(player2 = actor_kind_slot_animations[index][p->kind].player2))
                player2 = p->player;
            group1 = actor_kind_slot_animations[index][p->kind].group1;
            group2 = actor_kind_slot_animations[index][p->kind].group2;
            frame1 = actor_kind_slot_animations[index][p->kind].frame1;
            frame2 = actor_kind_slot_animations[index][p->kind].frame2;
        } else {
            if (!(player1 = actor_kind_slot_animations[index][p->kind].alt_player1))
                player1 = p->player;
            if (!(player2 = actor_kind_slot_animations[index][p->kind].alt_player2))
                player2 = p->player;
            group1 = actor_kind_slot_animations[index][p->kind].alt_group1;
            group2 = actor_kind_slot_animations[index][p->kind].alt_group2;
            frame1 = actor_kind_slot_animations[index][p->kind].alt_frame1;
            frame2 = actor_kind_slot_animations[index][p->kind].alt_frame2;
        }
    }
    if (p->kind == 10 && !p->b371a && player1 == -1 && group1 == 2 && frame1 == 25) {
        if (slot == 2 && p->anim_player == -1 && p->anim_key == 4) {
            anim_channel_start_animation((void *)(p), 1, player2, group2, frame2);
            p->anim_player2 = player2;
            p->anim_key2 = (group2 << 8) | (unsigned char)frame2;
        } else {
            actor_set_animation_pair(p, -1, 0, 4, player2, group2, frame2);
        }
    } else if (p->kind == 14 && !p->b371a && player1 == -1 && group1 == 2 && frame1 == 25) {
        if (slot == 2 && p->anim_player == -1 && p->anim_key == 4) {
            anim_channel_start_animation((void *)(p), 1, player2, group2, frame2);
            p->anim_player2 = player2;
            p->anim_key2 = (group2 << 8) | (unsigned char)frame2;
        } else {
            int me = p->player;
            actor_set_animation_pair(p, me, 6, 64, player2, group2, frame2);
        }
    } else if (slot == 2 && p->anim_player == -1 && p->anim_key == 537) {
        anim_channel_start_animation((void *)(p), 1, player2, group2, frame2);
        p->anim_player2 = player2;
        p->anim_key2 = (group2 << 8) | (unsigned char)frame2;
    } else {
        actor_set_animation_pair(p, player1, group1, frame1, player2, group2, frame2);
    }
    if (*(int *)((char *)actor_slot_animation_timelines + (set << 2)) != 99) {
        actor_install_indexed_timeline(
            (void *)(p), *(int *)((char *)actor_slot_animation_timelines + (set << 2)));
        return;
    }
    p->cue_b = 0;
    p->cue_c = 0;
    p->cue_a = 0;
}
int actor_stick_heading(p)
Actor_s11 *p;
{
    int heading;
    unsigned int dir = p->held_buttons & 0x3c00;
    if (dir) {
        if (dir == 0x2000)
            heading = 0x8000;
        else if (dir == 0x2400)
            heading = 0x6000;
        else if (dir == 0x0400)
            heading = 0x4000;
        else if (dir == 0x1400)
            heading = 0x2000;
        else if (dir == 0x1000)
            heading = 0;
        else if (dir == 0x1800)
            heading = 0xe000;
        else if (dir == 0x0800)
            heading = 0xc000;
        else
            heading = 0xa000;
        if (p->stick_override)
            heading = p->stick_heading;
    } else {
        heading = -player_camera_headings[p->player].u.heading + p->heading;
    }
    return heading;
}
void actor_rise_step(p) Actor_s11 *p;
{
    p->position.y += p->rise_speed;
    p->rise_speed += p->rise_accel;
}
int actor_stick_held(p)
Actor_s11 *p;
{
    if (p->held_buttons & 0x3c00)
        return 1;
    return 0;
}
int actor_button_100_pressed(p)
Actor_s11 *p;
{
    if (p->pressed_buttons & 0x100)
        return 1;
    return 0;
}
int actor_stick_direction_quadrant(p)
Actor_s11 *p;
{
    int angle;
    if (!actor_stick_held(p))
        return 4;
    angle = (unsigned short)(player_camera_headings[p->player].u.angle + actor_stick_heading(p));
    angle -= p->heading;
    angle = (unsigned short)angle;
    if (angle & 0x8000)
        angle |= 0xffff0000;
    if (angle < 0x2000 && angle > -0x2000)
        return 0;
    else if (angle < -0x2000 && angle > -0x6000)
        return 1;
    else if (angle > 0x2000 && angle < 0x6000)
        return 2;
    else
        return 3;
}
void actor_snap_to_ground_shape(p) LandingActor_s11 *p;
{
    Shape_s11 *s;
    if ((s = collision_region_find_by_kind((void *)(p), 2)) != 0)
        p->position.y = p->ground = collision_upper_extent((void *)(s)) - 1.0f;
}
int actor_landing_check(p, counting, flat)
LandingActor_s11 *p;
int counting;
int flat;
{
    Shape_s11 *s;
    float zero;
    float off;
    int f;
    int c;
    zero = 0.0f;
    c = counting;
    f = flat;
    if ((s = collision_region_find_by_kind((void *)(p), 2)) != 0) {
        p->ground = collision_upper_extent((void *)(s));
        if (p->landing == 2) {
            actor_release_held_item_flagged(p);
            p->air_frames = 0;
            return 2;
        }
        if (!f)
            off = actor_landing_variant_offsets[p->variant];
        else
            off = zero;
        if (p->ground > p->position.y + off) {
            actor_release_held_item_flagged(p);
            p->landing = 2;
            p->air_frames = 0;
            return 2;
        }
    }
    if (collision_body_rising((void *)(p))) {
        p->air_frames = 0;
        p->f14244 = zero;
        return 1;
    } else if (c) {
        if (++p->air_frames < 20)
            return 1;
    }
    return 0;
}
void actor_stick_ground_move(p, mode) MoveActor_s11 *p;
int mode;
{
    int angle;
    if (!actor_stick_held((Actor_s11 *)p))
        return;
    angle = (unsigned short)(player_camera_headings[p->player].u.angle +
                             actor_stick_heading((Actor_s11 *)p));
    switch (mode) {
    case 0:
    case 7:
    case 1:
    case 4:
    default:
        p->x += math_sin_angle16(angle) * actor_move_speed_table[p->kind][p->speed_set].walk;
        goto walk_z;
    case 3:
        p->x += math_sin_angle16(angle) * actor_move_speed_table[p->kind][p->speed_set].run;
        p->z += math_cos_angle16(angle) * actor_move_speed_table[p->kind][p->speed_set].run;
        return;
    case 2:
        p->x += math_sin_angle16(angle) * actor_move_speed_table[p->kind][p->speed_set].walk;
    walk_z:
        p->z += math_cos_angle16(angle) * actor_move_speed_table[p->kind][p->speed_set].walk;
        return;
    case 5:
        return;
    }
}
signed char actor_command_lookup(p, out, pending)
MoveActor_s11 *p;
signed char *out;
signed char *pending;
{
    unsigned int buttons;
    buttons = p->pressed, buttons &= 0x200;
    if ((p->form == 5 || p->form == 6) && (!p->action || p->action == 1) && p->guard_frames &&
        p->guard_frames < 6)
        buttons = 0x200;
    if (buttons & 0x200) {
        if (p->busy == 0 && *pending == 0) {
            CommandEntry_s11 *e = actor_command_tables[p->kind];
            signed char i;
            for (i = 0; e[i].id != 99; i++) {
                if (!e[i].id) {
                    if (!e[i].lock) {
                        if (e[i].buttons & buttons & 0x200) {
                            *out = i;
                            goto found;
                        }
                    }
                }
            }
            return 0;
        }
    found:
        p->locked = 0;
        return 1;
    }
    return 0;
}
signed char actor_command_available(p, i)
MoveActor_s11 *p;
signed char i;
{
    unsigned int buttons = (p->pressed | p->extra_pressed | (p->held & 0x3c00)) & 0x3e00;
    CommandEntry_s11 *e = &actor_command_tables[p->kind][i];
    if (e->id != 99) {
        if (e->lock != 0)
            return 0;
        if (e->buttons & buttons & 0x200) {
            p->locked = 0;
            return 1;
        }
    }
    return 0;
}
int actor_command_pair_select(p)
MoveActor_s11 *p;
{
    CommandPair_s11 *pair = &actor_command_pair_tables[p->kind][p->command_set];
    if (pair->first != 98)
        if (actor_command_available(p, pair->first))
            return pair->first + 1;
    if (pair->second != 98)
        if (actor_command_available(p, pair->second))
            return pair->second + 1;
    return 0;
}
int actor_attack_button_kind(p)
MoveActor_s11 *p;
{
    if ((p->pressed & 0x200) && (p->held & 0x100))
        return 2;
    if ((p->pressed & 0x80) && (p->held & 0x100))
        return 3;
    if (p->pressed & 0x200)
        return 1;
    return 0;
}
#undef player_camera_headings
/* ---- section 12: s06a.c ---- */
int actor_has_both_action_flags(p)
FlagActor_s12 *p;
{
    unsigned short flags;
    if ((flags = p->flags) & 0x80 && flags & 0x200)
        return 1;
    return 0;
}
/* ---- section 13: s06b.c ---- */
int actor_select_held_item_attack(p)
StrikeActor_s13 *p;
{
    int action;
    if (p->holding) {
        if ((action = actor_attack_button_kind(p)) != 0 && action != 1) {
            if (!actor_landing_check(p, 0, 0))
                action += 3;
            p->attack = action - 1;
            if (p->held_buttons & 0x200)
                p->stance = 0;
            else
                p->stance = 2;
            return 1;
        }
    }
    return 0;
}
/* ---- section 14: s06c.c ---- */
int actor_set_stance_on_flag80(p)
char *p;
{
    if (*(unsigned short *)(p + 0x430) & 0x80) {
        B_s14(p, 0x3731) = 2;
        return 1;
    }
    return 0;
}
/* ---- section 15: s06d.c ---- */
int actor_resolve_attack_command(p)
AttackActor_s15 *p;
{
    int action;
    signed char first = 0, second = 0;
    int mask = 0x80;
    p->attack = 99;
    if (p->held_type == 41) {
        if (p->gauge_a > 0 && (p->pressed_buttons & 0x200)) {
            p->stance = 0;
            return 1;
        }
        if (p->gauge_b > 0 && (p->pressed_buttons & mask)) {
            p->stance = 2;
            return 1;
        }
        if (actor_has_both_action_flags(p)) {
            p->stance = 2;
            return 1;
        }
        return 0;
    }
    if (p->holding) {
        if ((action = actor_attack_button_kind(p)) != 0) {
            if (!actor_landing_check(p, 0, 0))
                action += 3;
            p->attack = action - 1;
            p->stance = 0;
            return 1;
        }
        if (!actor_set_stance_on_flag80(p))
            return 0;
        if (actor_landing_check(p, 0, 0))
            p->attack = 0;
        else
            p->attack = 3;
        p->stance = 2;
        return 1;
    } else if ((p->held_buttons & mask) ||
               ((p->prev_state == 5 || p->prev_state == 6) && p->combo && p->combo < 6 &&
                (p->state == 0 || p->state == 1))) {
        p->stance = 2;
        return 1;
    }
    if (p->state == 5) {
        if (p->held_type) {
            if (p->floor_y + actor_attack_held_min_heights[p->held_type] > p->y)
                return 0;
        } else {
            if (p->floor_y + actor_attack_kind_min_heights[p->kind] > p->y)
                return 0;
        }
    }
    if (actor_command_lookup(p, &first, &second)) {
        p->command_first = first;
        p->command_second = second;
        return 1;
    }
    return 0;
}
int actor_try_trigger_held_item_action(p, alternate)
PickupActor_s15 *p;
int alternate;
{
    Item_s15 *item;
    if (collision_body_rising((void *)(p)) == 0)
        return 0;
    {
        if (!alternate) {
            item = p->held_item;
            if (item)
                if (item_check_player_interaction((void *)(item), 0, (void *)(p))) {
                    if (item_definitions[item->type].kind == 1) {
                        switch (item->type) {
                        case 196:
                            p->action = 18;
                            p->action_sub = 0;
                            actor_set_action((void *)(p), 18, 0);
                            return 1;
                        case 72:
                            p->action = 30;
                            p->action_sub = 0;
                            actor_set_action((void *)(p), 30, 0);
                            return 1;
                        case 70:
                            p->action = 30;
                            p->action_sub = 1;
                            actor_set_action((void *)(p), 30, 1);
                            return 1;
                        case 71:
                            p->action = 10;
                            p->action_sub = 0;
                            actor_set_action((void *)(p), 10, 0);
                            return 1;
                        case 199:
                            p->action = 31;
                            p->action_sub = 0;
                            actor_set_action((void *)(p), 31, 0);
                            return 1;
                        case 204:
                            p->action = 42;
                            p->action_sub = 0;
                            actor_set_action((void *)(p), 42, 0);
                            return 1;
                        case 202:
                            p->action = 43;
                            p->action_sub = 0;
                            actor_set_action((void *)(p), 43, 0);
                            return 1;
                        case 205:
                            p->action = 45;
                            p->action_sub = 0;
                            actor_set_action((void *)(p), 45, 0);
                            return 1;
                        }
                    }
                    if (item_definitions[item->type].kind == 2) {
                        p->action = 10;
                        p->action_sub = 0;
                        actor_set_action((void *)(p), 10, 0);
                        return 1;
                    }
                    if (item_definitions[item->type].kind == 0)
                        if (item->hold_mode == 2) {
                            if ((item->type != 195 &&
                                 (item_group_team_masks[item_definitions[item->type].group] &
                                  (1 << p->kind))) ||
                                (item->type == 195 &&
                                 (item_group_team_masks[item_style_team_groups[item->variant][0]] &
                                  (1 << p->kind))) ||
                                (item->type == 195 && p->holding)) {
                                p->action = 10;
                                p->action_sub = 0;
                                actor_set_action((void *)(p), 10, 0);
                            } else {
                                p->action = 10;
                                p->action_sub = 2;
                                actor_set_action((void *)(p), 10, 2);
                            }
                            return 1;
                        }
                }
        } else {
            if (!p->held_type) {
                Item_s15 *held = p->held_item;
                if (held)
                    if (item_check_state8_team_mask((void *)(p), (void *)(held))) {
                        p->action = 10;
                        p->action_sub = 1;
                        actor_set_action((void *)(p), 10, 1);
                        return 1;
                    }
            }
        }
    }
    return 0;
}
/* ---- section 16: s07.c ---- */
int actor_predicate_always_true(void)
{
    return 0x1;
}
/* ---- section 17: s08.c ---- */
#define game_state (game_state.m2)
#define player_table (*(Player_s10(*)[]) & player_table)
int actor_check_tagged_opponent_grab(p)
Player_s10 *p;
{
    int id, index;
    Player_s10 *other;
    if ((id = actor_find_tagged_opponent(p)) != 0) {
        index = id - 1;
        other = &player_table[index];
        if (game_state.forced && index == game_state.forced_index)
            return 0;
        if (other->hold_kind == 2)
            return 0;
        if (actor_target_enable_flags[p->state].enabled &&
            actor_target_enable_flags[other->state].query) {
            if (other->hold_kind == 1)
                return 0;
            if (p->team == other->team)
                return 0;
            return id;
        }
    }
    return 0;
}
#undef game_state
#undef player_table
/* ---- section 18: s09.c ---- */
#define player_table (*(Actor_s18(*)[]) & player_table)
int actor_find_partner_opponent(p)
Actor_s18 *p;
{
    int t;
    Actor_s18 *q, *partner;

    if ((partner = p->partner) != 0) {
        if ((t = actor_find_tagged_opponent(partner)) != 0) {
            q = &player_table[t - 1];
            if (actor_target_enable_flags[p->kind].enabled &&
                actor_target_enable_flags[q->kind].query && q->status != 1) {
                if (p->team != q->team)
                    return t;
            }
        }
    }
    return 0;
}
int actor_target_within_attack_range(p)
Actor_s18 *p;
{
    if (!p->target)
        return 0;
    if (!actor_target_enable_flags[p->kind].enabled)
        return 0;
    if (!(p->target->kind + actor_target_enable_flags)->attack)
        return 0;
    if (p->target->status == 1)
        return 0;
    if (p->distance > 200.0f)
        return 0;
    {
        Actor_s18 *target;
        if (((p->y - (target = p->target)->y < 0.0f) ? -p->y + target->y : p->y - target->y) >
            50.0f)
            return 0;
        return 1;
    }
    return 0;
}
#undef player_table
/* ---- section 19: s10.c ---- */
#define player_table (*(Actor_s19(*)[]) & player_table)
#define actor_target_enable_flags (*(FormInfo_s19(*)[]) & actor_target_enable_flags)
int actor_find_nearest_cylinder_opponent(a, distance, player)
Actor_s19 *a;
float *distance;
int *player;
{
    float best = 99999.0f;
    Shape_s19 shape;
    int i;
    for (i = 0; i < 4; ++i) {
        float d;
        if (a != &player_table[i] && a->team != player_table[i].team) {
            if (player_table[i].in_play) {
                d = math_signed_sqrt((a->position.x - player_table[i].position.x) *
                                         (a->position.x - player_table[i].position.x) +
                                     (a->position.z - player_table[i].position.z) *
                                         (a->position.z - player_table[i].position.z));
                if (collision_body_region_fetch((void *)(a), (void *)(&shape)) &&
                    shape.header.type == 2) {
                    d -= shape.cylinder.radius;
                    if (collision_body_region_fetch((void *)(&player_table[i]), (void *)(&shape)) &&
                        shape.header.type == 2) {
                        d -= shape.cylinder.radius;
                        if (d < best) {
                            best = d;
                            *player = player_table[i].player;
                        }
                    }
                }
            }
        }
    }
    if (best == 99999.0f)
        return 0;
    *distance = best;
    return 1;
}
int actor_check_opponent_grab_range(a)
Actor_s19 *a;
{
    float distance;
    int player;
    Actor_s19 *candidate;
    if (a->blocked_3721)
        return 0;
    if (!actor_find_nearest_cylinder_opponent(a, &distance, &player))
        return 0;
    candidate = &player_table[player];
    if (candidate->state_371d == 1)
        return 0;
    if (a->timer_381e || candidate->timer_3820)
        return 0;
    if (!collision_body_rising((void *)(a))) {
        if (!actor_target_enable_flags[a->form].flag0)
            return 0;
        if (actor_target_enable_flags[candidate->form].kind != 3)
            return 0;
        if (distance > 70.0f)
            return 0;
        if (FABS_DIFF_s19(a->position.y, player_table[player].position.y) > 50.0f)
            return 0;
        a->target_player = candidate->player;
        return 2;
    } else {
        if (!actor_target_enable_flags[a->form].flag0)
            return 0;
        if (actor_target_enable_flags[candidate->form].kind != 1)
            return 0;
        if (candidate->form == 32 && actor_hit_mode_grab_flags[candidate->sub_3739].flag != 1)
            return 0;
        if (distance > 20.0f)
            return 0;
        if (FABS_DIFF_s19(a->position.y, player_table[player].position.y) <= 50.0f) {
            a->target_player = candidate->player;
            return 1;
        }
        return 0;
    }
}
int actor_find_nearest_down_target(a, index)
Actor_s19 *a;
int *index;
{
    Actor_s19 *nearest = 0;
    float distance, d;
    int i;
    if (!(a->health > 1.0f) || a->timer_381e != 0)
        return 0;
    distance = 100000.0f;
    for (i = 0; i < 4; ++i) {
        if (a != &player_table[i]) {
            if (player_table[i].in_play) {
                d = math_signed_sqrt((a->position.x - player_table[i].position.x) *
                                         (a->position.x - player_table[i].position.x) +
                                     (a->position.z - player_table[i].position.z) *
                                         (a->position.z - player_table[i].position.z));
                if (distance > d) {
                    nearest = &player_table[i];
                    distance = d;
                    *index = nearest->player;
                }
            }
        }
    }
    if (!nearest)
        return 0;
    if (!actor_target_enable_flags[a->form].flag0)
        return 0;
    if (actor_target_enable_flags[nearest->form].kind != 2)
        return 0;
    if (nearest->health || distance > 200.0f)
        return 0;
    if (FABS_DIFF_s19(a->position.y, nearest->position.y) > 50.0f)
        return 0;
    return 1;
}
#undef player_table
#undef actor_target_enable_flags
/* ---- section 20: s11.c ---- */
int actor_target_above_check(a4)
int a4;
{
    if (((Act_s20 *)a4)->target != 0) {
        if (((Act_s20 *)a4)->target->kind == 0xC8) {
            if (collision_body_rising((void *)(a4)) == 0 ||
                ((Act_s20 *)a4)->y > ((Act_s20 *)a4)->target->y + 100.0f) {
                if (item_check_player_interaction((void *)((int)((Act_s20 *)a4)->target), 3,
                                                  (void *)(a4)) != 0) {
                    return 1;
                }
            }
        }
    }
    return 0;
}
int actor_target_attackable_check(a4)
int a4;
{
    if (collision_body_rising((void *)(a4)) != 0) {
        if (((Act_s20 *)a4)->target != 0) {
            if (((Act_s20 *)a4)->target->kind == 0xC8) {
                if (item_check_player_interaction((void *)((int)((Act_s20 *)a4)->target), 3,
                                                  (void *)(a4)) != 0) {
                    if (((Act_s20 *)a4)->target->state != 4) {
                        int s = ((Act_s20 *)a4)->phase;
                        if (s != 4 && s != 5 && s != 9 && s != 15) {
                            if (((Act_s20 *)a4)->flag != 0) {
                            }
                        }
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}
int actor_list_find_type9_below(a4)
int a4;
{
    Node_s20 *n;
    for (n = ((Act_s20 *)a4)->list; n != 0; n = n->next) {
        if (n->obj != 0) {
            if (n->obj->type == 9) {
                if (!(n->obj->y < ((Act_s20 *)a4)->y)) {
                    return 1;
                }
            }
        }
    }
    return 0;
}
/* ---- section 21: s12a.c ---- */
#define player_camera_headings (*(CamEntry_s7(*)[]) & player_camera_headings)
int actor_try_wall_jump_probe(p)
Actor_s21 *p;
{
    int angle;
    if (p->state == 1 || p->state == 15) {
        if (!actor_list_find_type9_below(p)) {
            if (collision_regions_heading_wall_probe((void *)(p), 60.0f,
                                                     player_camera_headings[p->player].heading +
                                                         actor_stick_heading(p),
                                                     0x2000, (void *)(&angle))) {
                p->heading = (unsigned short)(angle + 0x8000);
                p->action = 7;
                p->action_sub = 7;
                actor_set_action((void *)(p), 7, 7);
                return 1;
            }
        }
    }
    if (!collision_body_rising((void *)(p)) && actor_stick_held(p)) {
        if (collision_regions_heading_wall_probe((void *)(p), 0.0f,
                                                 player_camera_headings[p->player].heading +
                                                     actor_stick_heading(p),
                                                 0x2000, (void *)(&angle))) {
            p->heading = (unsigned short)(angle + 0x8000);
            p->action = 7;
            p->action_sub = 8;
            actor_set_action((void *)(p), 7, 8);
            return 1;
        }
    }
    return 0;
}
int actor_try_stage_anchor_action(p)
Actor_s21 *p;
{
    int result;
    if (actor_target_above_check(p)) {
        p->action = 35;
        p->action_sub = 0;
        actor_set_action((void *)(p), 35, 0);
        return 1;
    }
    if ((result = actor_check_ledge_grab_state(p)) != 0) {
        p->action = 38;
        p->action_sub = result == 1 ? 0 : 2;
        actor_set_action((void *)(p), 38, result == 1 ? 0 : 2);
        return 1;
    }
    if (actor_can_start_owned_item_action(p)) {
        p->action = 40;
        p->action_sub = 0;
        actor_set_action((void *)(p), 40, 0);
        return 1;
    }
    if (actor_target_attackable_check(p)) {
        p->action = 7;
        p->action_sub = 13;
        actor_set_action((void *)(p), 7, 13);
        return 1;
    }
    return 0;
}
#undef player_camera_headings
/* ---- section 22: s12b.c ---- */
#define item_definitions (*(ItemDef_s22(*)[]) & item_definitions)
int actor_held_item_is_kind_one(p)
HoldActor_s22 *p;
{
    HeldItem_s22 *held;
    if ((held = p->held) != 0)
        if (item_check_player_interaction((void *)(held), 0, (void *)(p)))
            if (item_definitions[held->id].kind == 1)
                return 1;
    return 0;
}
#undef item_definitions
/* ---- section 23: s12c.c ---- */
void actor_start_carried_throw_action(p, variant) CarryActor_s23 *p;
int variant;
{
    if (p->carried) {
        switch (p->hold_kind) {
        case 3:
            p->action = 7;
            p->action_sub = 11;
            actor_set_action((void *)(p), 7, 11);
            return;
        case 5:
            p->action = 7;
            p->action_sub = 10;
            actor_set_action((void *)(p), 7, 10);
            return;
        case 6:
            p->action = 7;
            p->action_sub = 15;
            actor_set_action((void *)(p), 7, 15);
            return;
        default:
            if (variant == 0) {
                p->action = 8;
                p->action_sub = 0;
                actor_set_action((void *)(p), 8, 0);
            } else {
                p->action = 8;
                p->action_sub = 1;
                actor_set_action((void *)(p), 8, 1);
            }
            return;
        }
    }
}
/* ---- section 24: s12d.c ---- */
int actor_dispatch_context_action(p, variant)
Actor_s24 *p;
int variant;
{
    int result, index;
    if (p->holding) {
        if (actor_has_both_action_flags(p) && p->hold_kind != 1) {
            if (p->held_item) {
                if (actor_try_trigger_held_item_action(p, 0))
                    return 1;
            } else if (p->carried_item) {
                actor_release_held_item_flagged(p);
                return 1;
            }
        }
        if (p->hold_state == 1 || p->hold_state == 2 || p->hold_state == 4 || p->hold_state == 5) {
            p->action_type = 26;
            p->action_sub = 0;
            actor_set_action((void *)(p), 26, 0);
            return 1;
        }
    }
    if (p->grab_item && p->hold_kind == 1) {
        p->action_type = 12;
        p->action_sub = 0;
        actor_set_action((void *)(p), 12, 0);
        return 1;
    }
    if (p->stance == 2) {
        if (p->airborne) {
            if (actor_find_nearest_down_target(p, &index)) {
                p->target_index = index;
                p->action_type = 11;
                p->action_sub = 2;
                actor_set_action((void *)(p), 11, 2);
                return 1;
            }
            if (actor_held_item_is_kind_one(p) && actor_try_trigger_held_item_action(p, 0))
                return 1;
            if (actor_try_stage_anchor_action(p))
                return 1;
            if (actor_try_wall_jump_probe(p))
                return 1;
            if (p->held_item && actor_try_trigger_held_item_action(p, 0))
                return 1;
            if (actor_target_within_attack_range(p)) {
                p->action_type = 9;
                p->action_sub = 1;
                actor_set_action((void *)(p), 9, 1);
                return 1;
            }
            if (actor_has_both_action_flags(p)) {
                actor_release_held_item_flagged(p);
                return 1;
            }
            if (item_check_player_interaction((void *)(p->carried_item), 1, (void *)(p))) {
                actor_start_carried_throw_action(p, 1);
                return 1;
            }
            if (!collision_body_rising((void *)(p))) {
                if (p->position.y > p->floor_y + 80.0f) {
                    p->action_type = 7;
                    p->action_sub = 5;
                    actor_set_action((void *)(p), 7, 5);
                    return 1;
                }
                return 0;
            }
        } else {
            if (p->held_item && actor_try_trigger_held_item_action(p, 1))
                return 1;
            result = actor_check_opponent_grab_range(p);
            if (result) {
                if (result == 1) {
                    p->action_type = 9;
                    p->action_sub = 0;
                    actor_set_action((void *)(p), 9, 0);
                } else {
                    p->action_type = 11;
                    p->action_sub = 1;
                    actor_set_action((void *)(p), 11, 1);
                }
                return 1;
            }
            if (actor_find_nearest_down_target(p, &index)) {
                p->target_index = index;
                p->action_type = 11;
                p->action_sub = 2;
                actor_set_action((void *)(p), 11, 2);
                return 1;
            }
            if (actor_held_item_is_kind_one(p) && actor_try_trigger_held_item_action(p, 0))
                return 1;
            if (actor_try_stage_anchor_action(p))
                return 1;
            if (actor_try_wall_jump_probe(p))
                return 1;
            if (p->held_item && actor_try_trigger_held_item_action(p, 0))
                return 1;
            if (actor_target_within_attack_range(p)) {
                p->action_type = 9;
                p->action_sub = 1;
                actor_set_action((void *)(p), 9, 1);
                return 1;
            }
            if (!collision_body_rising((void *)(p))) {
                if (p->position.y > p->floor_y + 80.0f) {
                    p->action_type = 7;
                    p->action_sub = 5;
                    actor_set_action((void *)(p), 7, 5);
                    return 1;
                }
                return 0;
            }
        }
    }
    if (p->stance == 0) {
        if (item_check_player_interaction((void *)(p->carried_item), 1, (void *)(p))) {
            actor_start_carried_throw_action(p, 0);
            return 1;
        }
        if (p->held_item && p->holding == 0 &&
            item_check_player_interaction((void *)(p->held_item), 2, (void *)(p))) {
            p->action_type = 7;
            p->action_sub = 4;
            actor_set_action((void *)(p), 7, 4);
            return 1;
        }
    }
    if (p->holding) {
        p->action_type = 26;
        p->action_sub = 0;
        actor_set_action((void *)(p), 26, 0);
        return 1;
    }
    if (p->stance == 2) {
        p->action_type = 7;
        p->action_sub = 6;
        actor_set_action((void *)(p), 7, 6);
        return 1;
    }
    if (p->stance == 0) {
        p->action_type = 7;
        p->action_sub = variant;
        actor_set_action((void *)(p), 7, variant);
        return 1;
    }
    return 0;
}
/* ---- section 25: s12e.c ---- */
void actor_apply_uniform_model_scale(ScaleActor_s25 *p, float scale)
{
    p->scale = scale;
    p->models[1]->scale = p->models[0]->scale = p->scale;
    p->state3755 = p->state3753;
    p->timer381c = p->timer3818;
}
/* ---- section 26: s13.c ---- */
void actor_set_run_velocity_from_heading(p, angle) Actor_s26 *p;
int angle;
{
    p->acceleration.x = p->acceleration.z = 0.0f;
    if (p->power != 2) {
        if (p->stance != 3) {
            p->velocity.x = math_sin_angle16(angle) * SPEEDS_s26[p->kind][p->stance_row].f04;
            p->velocity.z = math_cos_angle16(angle) * SPEEDS_s26[p->kind][p->stance_row].f04;
        } else {
            p->velocity.x = math_sin_angle16(angle) * SPEEDS_s26[p->kind][p->stance_row].f08;
            p->velocity.z = math_cos_angle16(angle) * SPEEDS_s26[p->kind][p->stance_row].f08;
        }
    } else {
        p->velocity.x = math_sin_angle16(angle) * SPEEDS_s26[p->kind][p->stance_row].f04;
        p->velocity.z = math_cos_angle16(angle) * SPEEDS_s26[p->kind][p->stance_row].f04;
        p->velocity.x +=
            10.0f * ((math_sin_angle16(angle) * SPEEDS_s26[p->kind][p->stance_row].f04) *
                     (p->power_scale + -1.0f) / 10.0f);
        p->velocity.z +=
            10.0f * ((math_cos_angle16(angle) * SPEEDS_s26[p->kind][p->stance_row].f04) *
                     (p->power_scale + -1.0f) / 10.0f);
    }
}
int actor_enter_knockback_state(p)
Actor_s26 *p;
{
    int mode = p->power;

    if (mode == 3 || mode == 5) {
        p->knock = 1;
        p->knock_sub = 0;
        actor_set_action((void *)(p), 1, 0);
    } else if (mode == 6) {
        p->knock = 1;
        p->knock_sub = 0;
        actor_set_action((void *)(p), 1, 0);
    } else {
        p->knock = 1;
        p->knock_sub = 0;
        actor_set_action((void *)(p), 1, 0);
    }
    return 1;
}
/* ---- section 27: s14.c ---- */
#define player_camera_headings (*(unsigned char(*)[]) & player_camera_headings)
#define item_definition_anim_sets (*(signed char(*)[]) & item_definition_anim_sets)
#define actor_jump_mode_table (*(KnockbackSpeed_s27(*)[]) & actor_jump_mode_table)
#ifndef CANON_DEF_CanonVec3_s27
#endif
void actor_enter_idle_action(p) CanonActor_s27 *p;
{
    p->action = 0;
    p->flag372e = 0;
    p->velocity.x = p->velocity.z = p->velocity.y = p->acceleration.x = p->acceleration.z =
        p->acceleration.y = 0.0f;
    player_restore_display_state((void *)(p));
    switch (p->mode_371d) {
    case 2:
        actor_snap_to_ground_shape(p);
        if (p->active_3753 == -1 && p->state_3818 == 2) {
            actor_set_animation_pair(p, -1, 0, 3, -1, 0, 3);
            p->models[0]->velocity.y = p->models[0]->velocity.z = 10.0f;
        } else {
            actor_set_animation_pair(p, -1, 0, 3, -1, 0, 3);
            if (p->form == 0 || p->form == 6) {
                p->models[0]->acc.x = p->models[0]->acc.y =
                    (p->models[1]->acc.x = p->models[1]->acc.y = 1.0f, 1.0f);
                p->models[0]->velocity.y =
                    (p->models[1]->velocity.y =
                         (p->models[0]->velocity.z = (p->models[1]->velocity.z = 1.0f, 1.0f)),
                     1.0f);
            } else {
                p->models[0]->velocity.y = p->models[0]->velocity.z = 10.0f;
            }
        }
        p->models[1]->velocity.y = p->models[1]->velocity.z = 10.0f;
        anim_channels_update_playback((void *)(p));
        break;
    case 3:
        actor_set_animation_pair(p, -1, 3, 155, -1, 3, 155);
        break;
    case 5:
        actor_set_animation_pair(p, -1, 3, 185, -1, 3, 185);
        break;
    case 6:
        actor_set_animation_pair(p, -1, 3, 214, -1, 3, 214);
        break;
    default:
        actor_play_slot_animation((void *)(p), 0);
        return;
    }
}
void actor_apply_run_table_velocity(p) CanonActor_s27 *p;
{
    const KnockbackSpeed_s27 *table = actor_jump_mode_table;
    switch (p->mode_371d) {
    case 3:
        p->travel_speed = table[0].speed;
        break;
    case 5:
        p->travel_speed = table[1].speed;
        break;
    case 6:
        p->travel_speed = table[2].speed;
        break;
    default:
        p->travel_speed = SPEEDS_s27[p->kind][p->launch].speed;
        if (p->power_meter >= 800.0f && p->speed_multiplier) {
            float *speed = &p->travel_speed;
            float v = (float)p->speed_multiplier;
            *speed = (*speed * 0.4f) + ((v /= 128.0f) * *speed * 0.6f);
        }
        break;
    }
    if (p->move_38ac == 62)
        p->travel_speed = p->travel_speed * 0.5f;
    if (game_mode == 4)
        p->travel_speed = p->travel_speed * 1.2f;
    p->velocity.x = math_sin_angle16(p->heading) * p->travel_speed;
    p->velocity.z = math_cos_angle16(p->heading) * p->travel_speed;
    p->acceleration.z = 0.0f;
    p->acceleration.x = 0.0f;
    p->acceleration.y = 0.0f;
    p->velocity.y = 0.0f;
}
void actor_enter_run_action(CanonActor_s27 *e, signed char alternate)
{
    e->action = 1;
    e->flag372e = 0;
    e->action_3747 = 4;
    e->fall_speed = 0.0f;
    e->launch_heading =
        *(int *)(player_camera_headings + (short)e->player * (short)760) + actor_stick_heading(e);
    e->delay = 5;
    switch (e->mode_371d) {
    case 3:
        if (!alternate) {
            e->timer = 8;
            e->frame = 3;
            actor_set_animation_pair(e, -1, 3, 156, -1, 3, 156);
        } else {
            e->timer = 0;
            e->frame = 0;
            actor_set_animation_pair(e, -1, 3, 162, -1, 3, 162);
            e->heading = e->launch_heading;
        }
        player_sfx_play(e->player, 91);
        e->wait = 60;
        break;
    case 5:
        if (!alternate) {
            e->timer = 8;
            e->frame = 1;
            actor_set_animation_pair(e, -1, 3, 190, -1, 3, 190);
        } else {
            e->timer = 0;
            actor_set_animation_pair(e, -1, 3, 191, -1, 3, 191);
            e->heading = e->launch_heading;
        }
        player_sfx_play(e->player, 100);
        e->wait = 60;
        break;
    case 6:
        if (!alternate) {
            e->timer = 8;
            e->frame = 1;
            actor_set_animation_pair(e, -1, 3, 218, -1, 3, 218);
        } else {
            e->timer = 0;
            actor_set_animation_pair(e, -1, 3, 177, -1, 3, 177);
            e->heading = e->launch_heading;
        }
        e->wait = 0;
        player_sfx_play(e->player, 92);
        break;
    default:
        if (!alternate &&
            item_definition_anim_sets[(unsigned short)e->grab_kind * (unsigned short)52] != 12) {
            e->timer = 8;
            e->wait = 16;
            actor_play_slot_animation((void *)(e), 1);
        } else {
            e->timer = 0;
            e->wait = 8;
            actor_play_slot_animation((void *)(e), 2);
            e->heading = e->launch_heading;
        }
        if (e->kind == 11 && e->launch && !e->grab_kind) {
            effect_start_chain_model_links((void *)(e), 15);
            effect_start_chain_model_links((void *)(e), 18);
        }
        break;
    }
    actor_apply_run_table_velocity(e);
}
void actor_enter_brake_action(e) CanonActor_s27 *e;
{
    int kind;
    e->action = 2;
    e->flag372e = 0;
    switch (e->mode_371d) {
    default:
        if (item_definition_anim_sets[(unsigned short)e->grab_kind * (unsigned short)52] == 12) {
            actor_play_slot_animation((void *)(e), 0);
            e->models[0]->velocity.y = e->models[0]->velocity.z = 14.0f;
            e->models[1]->velocity.y = e->models[1]->velocity.z = 14.0f;
            e->timer = 14;
            e->frame = 29;
            return;
        }
        actor_play_slot_animation((void *)(e), 3);
        kind = e->kind;
        if (kind == 2 || kind == 6 || kind == 7) {
            player_env_cue_play_bank3(e->player, e->effect);
        }
        e->timer = 14;
        break;
    case 3:
        actor_set_animation_pair(e, -1, 3, 161, -1, 3, 161);
        e->timer = 14;
        break;
    case 5:
        actor_set_animation_pair(e, -1, 3, 192, -1, 3, 192);
        e->timer = 14;
        break;
    case 6:
        actor_set_animation_pair(e, -1, 3, 219, -1, 3, 219);
        e->timer = 14;
        break;
    }
    e->acceleration.x = -(e->velocity.x / (float)*(short *)((char *)e + 0x1c));
    e->acceleration.z = -(e->velocity.z / (float)*(short *)((char *)e + 0x1c));
    e->velocity.y = e->acceleration.y = 0.0f;
}
void actor_enter_dash_start_action(p) CanonActor_s27 *p;
{
    p->action = 3;
    p->action_3747 = 4;
    p->fall_speed = 0.0f;
    p->timer = 7;
    p->frame = 0;
    p->acceleration.y = 0.0f;
    p->velocity.y = 0.0f;
    p->hang = 99;
    p->launch_heading = *(int *)(player_camera_headings + p->player * 760) + actor_stick_heading(p);
    actor_set_run_velocity_from_heading(p, p->launch_heading);
    actor_play_slot_animation((void *)(p), 4);
}
#undef player_camera_headings
#undef item_definition_anim_sets
#undef actor_jump_mode_table
/* ---- section 28: s15.c ---- */
#define item_definitions (*(ItemInfo_s28(*)[]) & item_definitions)
void actor_enter_jump_squat_action(e) PlayerActor_s28 *e;
{
    e->action = 4;
    e->flag372e = 0;
    e->jump_mode = 0;
    e->timer = 0;
    e->velocity.x = e->velocity.z = e->velocity.y = e->acceleration.x = e->acceleration.z =
        e->acceleration.y = 0.0f;
    switch (e->mode_371d) {
    case 3:
        actor_set_animation_pair(e, -1, 3, 158, -1, 3, 158);
        break;
    case 5:
        actor_set_animation_pair(e, -1, 3, 186, -1, 3, 186);
        break;
    case 6:
        actor_set_animation_pair(e, -1, 3, 215, -1, 3, 215);
        break;
    default:
        actor_play_slot_animation((void *)(e), 5);
        break;
    }
}
void actor_apply_jump_takeoff_velocity(e) PlayerActor_s28 *e;
{
    int angle, mode;

    angle = (int)((unsigned int)player_camera_headings[e->player_id].heading +
                  (unsigned int)actor_stick_heading(e));
    if ((mode = e->mode_371d) == 3 || mode == 5 || mode == 6) {
        switch (e->mode_371d) {
        case 3:
            mode = 0;
            break;
        case 5:
            mode = 1;
            break;
        case 6:
            mode = 2;
            break;
        }
        if (e->stick_quadrant == 4) {
            e->velocity.x = e->velocity.z = e->acceleration.x = e->acceleration.z = 0.0f;
            e->velocity.y = actor_jump_mode_table[mode].vy;
            e->acceleration.y = actor_jump_mode_table[mode].gravity * e->gravity_scale;
        } else {
            e->acceleration.x = e->acceleration.z = 0.0f;
            e->velocity.x = math_sin_angle16(angle) * actor_jump_mode_table[mode].speed;
            e->velocity.z = math_cos_angle16(angle) * actor_jump_mode_table[mode].speed;
            e->velocity.y = actor_jump_mode_table[mode].vy;
            e->acceleration.y = actor_jump_mode_table[mode].gravity * e->gravity_scale;
        }
    } else {
        if (e->stick_quadrant == 4) {
            e->velocity.x = e->velocity.z = e->acceleration.x = e->acceleration.z = 0.0f;
            if (e->grab_kind == 0) {
                e->velocity.y = actor_move_speed_table[e->char_id][e->form].jump_vy;
                e->acceleration.y =
                    actor_move_speed_table[e->char_id][e->form].jump_gravity * e->gravity_scale;
            } else if ((item_definitions[(unsigned char)e->grab_kind].flags & 1) == 0) {
                e->velocity.y = actor_move_speed_table[e->char_id][e->form].light_vy;
                e->acceleration.y =
                    actor_move_speed_table[e->char_id][e->form].light_gravity * e->gravity_scale;
            } else {
                e->velocity.y = actor_move_speed_table[e->char_id][e->form].heavy_vy;
                e->acceleration.y =
                    actor_move_speed_table[e->char_id][e->form].heavy_gravity * e->gravity_scale;
            }
        } else {
            e->acceleration.x = e->acceleration.z = 0.0f;
            e->velocity.x =
                math_sin_angle16(angle) * actor_move_speed_table[e->char_id][e->form].jump_speed;
            e->velocity.z =
                math_cos_angle16(angle) * actor_move_speed_table[e->char_id][e->form].jump_speed;
            if (e->grab_kind == 0) {
                e->velocity.y = actor_move_speed_table[e->char_id][e->form].jump_vy;
                e->acceleration.y =
                    actor_move_speed_table[e->char_id][e->form].jump_gravity * e->gravity_scale;
            } else if ((item_definitions[(unsigned char)e->grab_kind].flags & 1) == 0) {
                e->velocity.y = actor_move_speed_table[e->char_id][e->form].light_vy;
                e->acceleration.y =
                    actor_move_speed_table[e->char_id][e->form].light_gravity * e->gravity_scale;
            } else {
                e->velocity.y = actor_move_speed_table[e->char_id][e->form].heavy_vy;
                e->acceleration.y =
                    actor_move_speed_table[e->char_id][e->form].heavy_gravity * e->gravity_scale;
            }
        }
    }
}
void actor_apply_vertical_jump_velocity(e) PlayerActor_s28 *e;
{
    int mode;

    if ((mode = e->mode_371d) == 3 || mode == 5 || mode == 6) {
        switch (e->mode_371d) {
        case 3:
            mode = 0;
            break;
        case 5:
            mode = 1;
            break;
        case 6:
            mode = 2;
            break;
        }
        if (e->stick_quadrant == 4) {
            e->velocity.x = e->velocity.z = e->acceleration.x = e->acceleration.z = 0.0f;
            e->velocity.y = actor_jump_mode_table[mode].vy;
            e->acceleration.y = actor_jump_mode_table[mode].gravity * e->gravity_scale;
        } else {
            e->acceleration.x = e->acceleration.z = 0.0f;
            e->velocity.x = math_sin_angle16(e->rotation.y) * actor_jump_mode_table[mode].speed;
            e->velocity.z = math_cos_angle16(e->rotation.y) * actor_jump_mode_table[mode].speed;
            e->velocity.y = actor_jump_mode_table[mode].vy;
            e->acceleration.y = actor_jump_mode_table[mode].gravity * e->gravity_scale;
        }
    } else {
        if (e->stick_quadrant == 4) {
            e->velocity.x = e->velocity.z = e->acceleration.x = e->acceleration.z = 0.0f;
            if (e->grab_kind == 0) {
                e->velocity.y = actor_move_speed_table[e->char_id][e->form].jump_vy;
                e->acceleration.y =
                    actor_move_speed_table[e->char_id][e->form].jump_gravity * e->gravity_scale;
            } else if ((item_definitions[(unsigned char)e->grab_kind].flags & 1) == 0) {
                e->velocity.y = actor_move_speed_table[e->char_id][e->form].light_vy;
                e->acceleration.y =
                    actor_move_speed_table[e->char_id][e->form].light_gravity * e->gravity_scale;
            } else {
                e->velocity.y = actor_move_speed_table[e->char_id][e->form].heavy_vy;
                e->acceleration.y =
                    actor_move_speed_table[e->char_id][e->form].heavy_gravity * e->gravity_scale;
            }
        } else {
            e->acceleration.x = e->acceleration.z = 0.0f;
            e->velocity.x = math_sin_angle16(e->rotation.y) *
                            actor_move_speed_table[e->char_id][e->form].jump_speed * 0.4f;
            e->velocity.z = math_cos_angle16(e->rotation.y) *
                            actor_move_speed_table[e->char_id][e->form].jump_speed * 0.4f;
            if (e->grab_kind == 0) {
                e->velocity.y = actor_move_speed_table[e->char_id][e->form].jump_vy;
                e->acceleration.y =
                    actor_move_speed_table[e->char_id][e->form].jump_gravity * e->gravity_scale;
            } else if ((item_definitions[(unsigned char)e->grab_kind].flags & 1) == 0) {
                e->velocity.y = actor_move_speed_table[e->char_id][e->form].light_vy;
                e->acceleration.y =
                    actor_move_speed_table[e->char_id][e->form].light_gravity * e->gravity_scale;
            } else {
                e->velocity.y = actor_move_speed_table[e->char_id][e->form].heavy_vy;
                e->acceleration.y =
                    actor_move_speed_table[e->char_id][e->form].heavy_gravity * e->gravity_scale;
            }
        }
    }
}
void actor_apply_air_jump_velocity(e) PlayerActor_s28 *e;
{

    (void)((unsigned int)player_camera_headings[e->player_id].heading +
           (unsigned int)actor_stick_heading(e));
    if (e->stick_quadrant == 4) {
        e->acceleration.z = 0.0f;
        e->acceleration.x = 0.0f;
        e->velocity.z = 0.0f;
        e->velocity.x = 0.0f;
        e->velocity.y = 20.0f;
        e->acceleration.y = -1.3f;
    } else {
        e->acceleration.z = 0.0f;
        e->acceleration.x = 0.0f;
        e->velocity.y = 25.0f;
        e->acceleration.y = -1.7f;
        {
            float speed = 6.0f;
            e->velocity.x = math_sin_angle16(e->rotation.y) * speed;
            e->velocity.z = math_cos_angle16(e->rotation.y) * speed;
        }
    }
}
#undef item_definitions
/* ---- section 29: s16.c ---- */
#define player_camera_headings (*(CameraSlot_s29(*)[]) & player_camera_headings)
#define item_definitions (*(ItemInfo_s29(*)[]) & item_definitions)
#define actor_jump_mode_table (*(TransformJump_s29(*)[3]) & actor_jump_mode_table)
void actor_apply_elevated_jump_velocity(e) PlayerActor_s29 *e;
{
    int angle;

    e->stick_quadrant = 4;
    e->vy = actor_move_speed_table[e->char_id][e->form].elev_vy;
    e->ay = actor_move_speed_table[e->char_id][e->form].elev_gravity * e->gravity_scale;
    if (actor_stick_held(e)) {
        angle = (unsigned short)(*(short *)&player_camera_headings[e->player_id].heading +
                                 actor_stick_heading(e));
        e->vx = math_sin_angle16(angle) * actor_move_speed_table[e->char_id][e->form].elev_speed;
        e->vz = math_cos_angle16(angle) * actor_move_speed_table[e->char_id][e->form].elev_speed;
    }
    e->y += 20.0f;
    switch (e->char_id) {
    case 0:
    case 6:
        if (e->held_item == 0) {
            actor_set_animation_pair(e, e->player_id, 0, 21, e->player_id, 0, 21);
        } else {
            actor_play_slot_animation((void *)(e), 6);
        }
        break;
    default:
        actor_play_slot_animation((void *)(e), 6);
        break;
    }
}
void actor_play_jump_variant_animation(e, variant) PlayerActor_s29 *e;
int variant;
{
    switch (e->transform_mode) {
    default:
        if (e->held_item || !variant)
            actor_play_slot_animation((void *)(e), 6);
        else
            actor_play_slot_animation((void *)(e), 7);
        break;
    case 3:
        actor_set_animation_pair(e, -1, 3, 159, -1, 3, 159);
        break;
    case 5:
        actor_set_animation_pair(e, -1, 3, 187, -1, 3, 187);
        break;
    case 6:
        actor_set_animation_pair(e, -1, 3, 216, -1, 3, 216);
        break;
    }
}
#undef player_camera_headings
#undef item_definitions
#undef actor_jump_mode_table
/* ---- section 30: s17.c ---- */
#define player_camera_headings (*(CamEntry_s7(*)[]) & player_camera_headings)
void actor_enter_jump_action(e, mode) Mover_s30 *e;
int mode;
{
    e->state = 5;
    e->b372e = 0;
    e->s22 = 0;
    e->mode = mode;
    e->quadrant = actor_stick_direction_quadrant(e);
    e->f3788 = e->y;
    if (e->mode >= 7) {
        if (e->f5c >= e->f37a0)
            e->f5c = e->f37a0;
        if (e->f50 > e->f37a4)
            e->f50 = e->f37a4;
        if (!e->power) {
            if (e->b372c == 0) {
                actor_set_animation_pair(e, -1, 4, 41, -1, 4, 41);
            } else {
                actor_set_animation_pair(e, -1, 4, 50, -1, 4, 50);
            }
        } else if (e->hold_kind == 0) {
            if (e->anim_key != 0x43c)
                actor_play_slot_animation((void *)(e), 9);
        }
        return;
    }
    switch (e->mode) {
    case 4:
        e->b374a = 10;
        e->s382e = 0;
        effect_spawn_player_model_overlay(e->player, 0);
        player_voice_play((void *)(e), 0);
    case 0:
    default:
        actor_play_jump_variant_animation(e, 0);
        actor_apply_jump_takeoff_velocity(e);
        player_sfx_play_footstep_variant(e->player, 0);
        e->b3725 = 0;
        e->b3724 = 0;
        e->b3726 = 0;
        e->b3727 = 0;
        e->b38dc = 0;
        if (e->b389c == 120)
            e->s38a2 = 0;
        break;
    case 2:
        e->heading = player_camera_headings[e->player].heading + actor_stick_heading(e);
        actor_play_jump_variant_animation(e, 1);
        actor_apply_vertical_jump_velocity(e);
        player_sfx_play_footstep_variant(e->player, 0);
        e->b3725 = 0;
        e->b3724 = 0;
        e->b3726 = 0;
        e->b3727 = 0;
        e->b38dc = 0;
        if (e->b389c == 120)
            e->s38a2 = 0;
        break;
    case 6:
        if (actor_stick_held(e)) {
            e->heading =
                (unsigned short)(player_camera_headings[e->player].angle + actor_stick_heading(e));
        }
        actor_set_animation_pair(e, -1, 0, 2, -1, 0, 2);
        actor_apply_air_jump_velocity(e);
        return;
    case 3:
        actor_apply_elevated_jump_velocity(e);
        e->b3724 = 0;
        e->b3726++;
        break;
    }
}
#undef player_camera_headings
/* ---- section 31: s18.c ---- */
void actor_enter_land_action(Actor_s31 *p, signed char mode)
{
    p->b3715 = 6;
    p->f37c0 = p->f168;
    p->f3788 = p->position.y;
    player_restore_display_state((void *)(p));
    switch (mode) {
    case 2:
        goto special;
    default:
        switch (p->form) {
        case 2:
            break;
        case 3:
            actor_set_animation_pair(p, -1, 3, 160, -1, 3, 160);
            break;
        case 5:
            actor_set_animation_pair(p, -1, 3, 188, -1, 3, 188);
            break;
        case 6:
            actor_set_animation_pair(p, -1, 3, 217, -1, 3, 217);
            break;
        default:
            p->velocity.x = p->velocity.z = p->velocity.y = p->acceleration.x = p->acceleration.z =
                p->acceleration.y = 0.0f;
            p->timer = 4;
            p->b3724 = 0;
            if (!p->f160) {
                if (p->b372c == 0)
                    actor_set_animation_pair(p, -1, 4, 42, -1, 4, 42);
                else
                    actor_set_animation_pair(p, -1, 4, 52, -1, 4, 52);
            } else {
                actor_play_slot_animation((void *)(p), 8);
            }
            break;
        }
        if (collision_region_find_by_kind((void *)(p), 2)) {
            actor_spawn_landing_surface_effect(p);
            goto finish;
        }
        p->f37a4 = p->f37a0;
        p->position.y -= 5.0f;
        p->models[0]->blend9c = p->models[0]->blenda0 = p->models[1]->blend9c =
            p->models[1]->blenda0 = 1.0f;
        p->models[0]->blend94 = p->models[1]->blend94 = p->models[0]->blend98 =
            p->models[1]->blend98 = 1.0f;
        anim_channels_update_playback((void *)(p));
        p->subphase = 0;
        actor_spawn_landing_surface_effect(p);
        break;
    }
    return;
special:
    actor_spawn_landing_surface_effect(p);
finish:
    actor_return_to_neutral(p);
}
void actor_turn_toward_target(p, limit) Actor_s31 *p;
int limit;
{
    int target, diff;
    target = actor_heading_to_target(p);
    diff = p->heading - target;
    diff &= 0xffff;
    if (diff & 0x8000)
        diff |= 0xffff0000;
    if (diff >= -limit && diff <= limit) {
        p->heading = target;
        return;
    }
    if (diff > 0)
        p->heading -= limit;
    else
        p->heading += limit;
    p->heading &= 0xffff;
}
void actor_turn_toward_goal_point(p, limit) Actor_s31 *p;
int limit;
{
    int target, diff;
    target = actor_heading_to_goal_point(p);
    diff = p->heading - target;
    diff &= 0xffff;
    if (diff & 0x8000)
        diff |= 0xffff0000;
    if (diff >= -limit && diff <= limit) {
        p->heading = target;
        return;
    }
    if (diff > 0)
        p->heading -= limit;
    else
        p->heading += limit;
    p->heading &= 0xffff;
}
/* ---- section 32: s19.c ---- */
#define player_camera_headings (*(Command_s32(*)[]) & player_camera_headings)
#define actor_command_tables (*(CanonModel_HitModelTablePrefix_s32 * (*)[]) & actor_command_tables)
#ifndef CANON_DEF_CanonAng3_s32
#endif
extern void (*const actor_move_begin_handlers[])(CanonActor_s32 *);
void actor_select_reaction(actor, value) c0_ReactionActor_s32 *actor;
int value;
{
    long column;
    switch ((signed char)value) {
    default:
        return;
    case 12:
        column = 1;
        break;
    case 13:
        column = 0;
        break;
    case 7:
        column = 2;
        break;
    case 8:
        column = 3;
        break;
    case 14:
        column = 4;
        break;
    }
    actor->timer = 0;
    actor->reaction =
        ((c0_ReactionRow_s32 *)actor_reaction_rows)[actor->character].entries[column].reaction;
}
void actor_begin_move_action(e, action) CanonActor_s32 *e;
int action;
{
    int move, delta, result;

    float unused[3];
    e->action = 7;
    e->move = action;
    player_restore_display_state((void *)(e));
    switch (e->move) {
    case 10:
    case 11:
    case 15:
        break;
    default:
        actor_release_held_item_flagged((c3_Actor_s32 *)e);
        break;
    }
    e->active_flags = 0;
    e->unk_3736 = 6;
    e->level_3735 = 1;
    e->unk_3734 = 0;
    e->action_3747 = 4;
    e->mode_3758 = 0;
    e->limit = actor_command_tables[e->kind][e->kind_3733].model_ids_12;
    move = e->move;
    if ((move == 0 || move == 1) && !actor_command_tables[e->kind][e->kind_3733].model_ids_0) {
        delta = (unsigned short)(e->rotation.y - actor_heading_to_target(e));
        if (delta & 0x8000)
            delta |= 0xffff0000;
        if (!e->launch && (delta >= 0x6000 || delta <= -0x6000) && e->range < 300.0f)
            e->move = 3;
    }
    switch (e->move) {
    case 12:
    case 13:
        actor_add_score_meter(e->player, 3);
    case 7:
    case 8:
    case 14:
        actor_select_reaction((c0_ReactionActor_s32 *)e, e->move);
        break;
    case 4:
        actor_add_score_meter(e->player, 1);
        break;
    case 5:
        break;
    case 0:
    case 1:
    case 2:
    case 6:
    default:
        if (actor_stick_held(e)) {
            if (!e->kind_3733) {
                e->rotation.y = player_camera_headings[e->player].angle + actor_stick_heading(e);
                break;
            }
            goto tagged;
        } else if (!e->kind_3733) {
            if (actor_select_nearest_target(
                    e, (void *)((unsigned int)actor_target_search_table + e->kind * 120 + 96)))
                goto face_target;
            break;
        }
    tagged:
        if ((result = actor_find_tagged_opponent(e)) != 0) {
            e->rotation.y =
                vec_heading_toward(e->position, player_table_positions[result - 1].position);
        } else if (actor_select_nearest_target(
                       e, (void *)((unsigned int)actor_target_search_table + e->kind * 120 + 96))) {
        face_target:
            e->rotation.y = actor_heading_to_goal_point(e);
        }
        break;
    case 3:
        e->rotation.y = actor_heading_to_target(e);
        break;
    case 9:
        effect_spawn_waypoint_burst(0, (void *)(e->position), (void *)(e->target_3760->position));
        break;
    case 10:
        actor_air_combo_launch_start((void *)(e));
        return;
    case 11:
        actor_dive_drop_begin((void *)(e));
        return;
    case 15:
        actor_start_pitched_launch((void *)(e));
        return;
    }
    actor_move_begin_handlers[e->kind](e);
}
void actor_begin_pickup_turn(CanonActor_s32 *e, signed char mode)
{
    e->action = 9;
    actor_release_held_item_flagged((c3_Actor_s32 *)e);
    actor_set_animation_pair(e, -1, 5, 34, -1, 5, 34);
    e->parts[0]->scale9c = e->parts[0]->scalea0 = e->parts[1]->scale9c = e->parts[1]->scalea0 =
        1.0f;
    e->parts[0]->scale94 = e->parts[1]->scale94 = e->parts[0]->scale98 = e->parts[1]->scale98 =
        1.0f;
    switch (mode) {
    case 0:
    default:
        e->timer = 10;
        e->turn_accel =
            vec_heading_toward(e->position, player_table_positions[e->pickup_kind].position);
        e->phase = 0;
        break;
    case 1:
        e->timer = 10;
        e->turn_accel = vec_heading_toward(e->position, e->target_3764->position);
        e->phase = 1;
        break;
    }
}
void actor_release_held_item_flagged(p) c3_Actor_s32 *p;
{
    if (p->hold_flag == 1) {
        p->hold_flag = 0;
        p->flag372e = 1;
    }
    switch (p->held_kind) {
    case 192:
    case 196:
    case 199:
    case 204:
        return;
    case 70:
    case 72:
    case 71:
        p->hold_flag = 0;
        break;
    }
    item_enter_state((void *)(p->held_item), 6, p->player);
    p->held_kind = 0;
    p->held_item = 0;
}
void actor_release_held_item_alternate(p) c3_Actor_s32 *p;
{
    switch (p->held_kind) {
    case 192:
    case 196:
    case 199:
    case 204:
        return;
    case 70:
    case 72:
    case 71:
        p->hold_flag = 0;
        break;
    }
    item_enter_state((void *)(p->held_item), 11, p->player);
    p->held_kind = 0;
    p->held_item = 0;
}
void actor_play_held_item_cue(p) c3_Actor_s32 *p;
{
    player_sfx_play(p->player, 81);
    return;
}
#undef player_camera_headings
#undef actor_command_tables
/* ---- section 33: s20a.c ---- */
void actor_attach_picked_item(p, item) Actor_s33 *p;
Item_s33 *item;
{
    switch (item_definitions[item->type].kind) {
    case 0:
    default:
        item_enter_state((void *)(item), 4, p->player);
        p->carried = item;
        p->held_type = item->type;
        p->held_value = item->value;
        p->held = 0;
        actor_add_score_meter(p->player, item_definitions[p->held_type].rank);
        switch (p->held_type) {
        case 70:
            p->hold_kind = 3;
            break;
        case 72:
            p->hold_kind = 5;
            break;
        case 71:
            p->hold_kind = 6;
            break;
        case 195:
            actor_add_score_meter(p->player, 1);
            break;
        }
        p->b372e = 0;
        switch (p->held_type) {
        case 19:
        case 20:
        case 21:
            pulse_effect_spawn_owner_variant((void *)(p->carried), p->held_type - 16);
            break;
        case 56:
        case 57:
        case 58:
            pulse_effect_spawn_owner_variant((void *)(p->carried), p->held_type - 56);
            break;
        case 23:
            pulse_effect_spawn_owner_variant((void *)(p->carried), 6);
            break;
        case 41:
            effect_spawn_gauge_spark_emitter((void *)(p->carried));
            p->s383c = 0;
            p->s383a = 0;
            break;
        }
        break;
    case 2:
        actor_play_held_item_cue(p, item);
        break;
    }
}
void actor_enter_item_pickup_action(Actor_s33 *p, signed char mode)
{
    p->state = 10;
    actor_release_held_item_flagged(p);
    switch (mode) {
    case 0:
        if (!p->held)
            break;
        player_sfx_play(p->player, 14);
        if (!actor_respawn_sfx_slots[p->player].quiet)
            audio_play_default_effect(p->player + 155);
        if (p->held->type != 195 && p->held->type != 197)
            player_voice_play((void *)(p), 14);
        switch (p->held->type) {
        case 71:
            if (!item_check_player_interaction((void *)(p->held), 0, (void *)(p)))
                break;
            score_table_record_unique_item(p->player, p->held->type, p->held->value);
            actor_attach_picked_item(p, p->held);
            actor_set_animation_pair(p, -1, 3, 176, -1, 3, 176);
            return;
        case 201:
            if (!item_check_player_interaction((void *)(p->held), 0, (void *)(p)))
                break;
            actor_attach_picked_item(p, p->held);
            actor_set_animation_pair(p, -1, 3, 14, -1, 3, 14);
            p->b15 = 2;
            p->b16 = 0;
            return;
        default:
            if (item_check_player_interaction((void *)(p->held), 0, (void *)(p))) {
                score_table_record_unique_item(p->player, p->held->type, p->held->value);
                actor_attach_picked_item(p, p->held);
                actor_play_slot_animation((void *)(p), 10);
                return;
            }
            break;
        }
        break;
    case 1:
        if (!p->held)
            break;
        if (!item_check_state8_team_mask((void *)(p), (void *)(p->held)))
            break;
        actor_attach_picked_item(p, p->held);
        if (item_definitions[p->held_type].form == 11) {
            actor_set_animation_pair(p, -1, 2, 23, -1, 2, 23);
        } else {
            actor_set_animation_pair(p, -1, 2, 49, -1, 2, 49);
        }
        player_sfx_play(p->player, 14);
        actor_add_score_meter(p->player, 5);
        difficulty_rank_player_hit_step_b((void *)(p));
        p->b15 = 0;
        return;
    case 2:
        p->heading = vec_heading_toward(&p->position, &p->held->position);
        p->position.x = p->held->position.x - math_sin_angle16(p->heading) * 130.0f;
        p->position.z = p->held->position.z - math_cos_angle16(p->heading) * 130.0f;
        actor_set_animation_pair(p, -1, 2, 44, -1, 2, 44);
        p->b15 = 4;
        return;
    }
    actor_return_to_neutral(p);
}
/* ---- section 34: s20b.c ---- */
#define player_table (*(Actor_s34(*)[]) & player_table)
#define actor_respawn_sfx_slots (*(RespawnSfxSlot_s34(*)[]) & actor_respawn_sfx_slots)
void actor_enter_opponent_grab_action(Actor_s34 *p, signed char kind)
{
    p->state = 11;
    actor_release_held_item_flagged(p);
    p->grabbed = &player_table[p->target_index];
    p->carried = p->grabbed;
    p->held_type = 192;
    p->throw_kind = 0;
    p->f37fc = 0.0f;
    p->f37f4 = 0.0f;
    p->grabbed->b14 = 3;
    p->grabbed->b15 = p->grabbed->b16 = p->grabbed->b17 = 0;
    p->grabbed->grabbed = p;
    p->grabbed->prev_state = p->grabbed->state;
    p->grabbed->state = 34;
    p->grabbed->b3729 = 1;
    p->grabbed->hold_kind = 0;
    p->grabbed->b3743 = 0;
    p->grabbed->s382a = 0;
    p->grabbed->b3757 = 0;
    p->grabbed->f37f4 = p->grabbed->f37fc = 0.0f;
    actor_release_held_item_flagged(p->grabbed);
    p->grabbed->action = 99;
    p->heading = vec_heading_toward(&p->position, &p->grabbed->position);
    player_restore_display_state((void *)(p->grabbed));
    player_sfx_play(p->player, 24);
    {
        int neg1;
        switch (neg1 = -1, kind) {
        case 0:
            actor_set_animation_pair(p, neg1, 5, 25, neg1, 5, 25);
            {
                int diff = (unsigned short)(p->heading - p->grabbed->heading + 0x4000);
                if (diff > 0x8000) {
                    actor_set_animation_pair(p->grabbed, neg1, 5, 27, neg1, 5, 27);
                } else {
                    actor_set_animation_pair(p->grabbed, neg1, 5, 28, neg1, 5, 28);
                }
            }
            p->grabbed->position.x = p->position.x + 120.0f * math_sin_angle16(p->heading);
            p->grabbed->position.z = p->position.z + 120.0f * math_cos_angle16(p->heading);
            p->grabbed->position.y = p->position.y;
            {
                Model_s34 **pm = p->models;
                pm[1]->scale = pm[0]->scale = p->grabbed->models[1]->scale =
                    p->grabbed->models[0]->scale = 2.4f;
            }
            p->grabbed->heading = (unsigned short)(p->heading + 0x8000);
            p->throw_kind = 0;
            p->grabbed->throw_kind = 0;
            p->hold_kind = 1;
            actor_add_score_meter(p->player, 5);
            p->b15 = 0;
            break;
        case 1:
            actor_set_animation_pair(p, neg1, 5, 43, neg1, 5, 43);
            actor_set_animation_pair(p->grabbed, neg1, 5, 44, neg1, 5, 44);
            p->grabbed->position.x = p->position.x;
            p->grabbed->position.z = p->position.z;
            p->grabbed->heading = (unsigned short)(p->heading + 0x8000);
            p->throw_kind = 0;
            p->grabbed->throw_kind = 1;
            p->hold_kind = 1;
            actor_add_score_meter(p->player, 5);
            p->b15 = 1;
            break;
        case 2:
            actor_set_animation_pair(p, neg1, 5, 26, neg1, 5, 26);
            if (p->grabbed->b372c == 0) {
                if ((unsigned short)(p->grabbed->heading - actor_heading_to_sub_target(p) +
                                     0x4000) > 0x8000) {
                    actor_set_animation_pair(p->grabbed, neg1, 5, 31, neg1, 5, 31);
                } else {
                    actor_set_animation_pair(p->grabbed, neg1, 5, 32, neg1, 5, 32);
                }
            } else {
                if ((unsigned short)(p->grabbed->heading - actor_heading_to_sub_target(p) +
                                     0x4000) > 0x8000) {
                    actor_set_animation_pair(p->grabbed, neg1, 5, 30, neg1, 5, 30);
                } else {
                    actor_set_animation_pair(p->grabbed, neg1, 5, 29, neg1, 5, 29);
                }
            }
            p->grabbed->position.x = p->position.x + 120.0f * math_sin_angle16(p->heading);
            p->grabbed->position.z = p->position.z + 120.0f * math_cos_angle16(p->heading);
            p->throw_kind = 0;
            p->grabbed->throw_kind = 2;
            p->grabbed->power = p->power / 3.0f;
            actor_add_score_meter(p->player, (int)(p->grabbed->power / 10.0f));
            p->power = p->power * 0.66666f;
            if (p->grabbed->power < 1.0f)
                p->grabbed->power = 1.0f;
            if (p->power < 1.0f)
                p->power = 1.0f;
            p->grabbed->s3840 = 9999;
            if (!actor_respawn_sfx_slots[p->player].quiet) {
                int sfx = p->player + 183;
                audio_play_default_effect(sfx);
            }
            effect_spawn_player_particle_pair((void *)(p->grabbed), 0);
            p->s382e = 0;
            p->b374a = 1;
            p->grabbed->s382e = 0;
            p->grabbed->b374a = 1;
            p->b15 = 2;
            break;
        }
    }
}
#undef player_table
#undef actor_respawn_sfx_slots
/* ---- section 35: s20c.c ---- */
#define player_camera_headings (*(CamEntry_s7(*)[]) & player_camera_headings)
void actor_enter_guard_action(p) Actor_s35 *p;
{
    p->state = 12;
    p->hold_kind = 1;
    if (actor_stick_held(p)) {
        p->heading = player_camera_headings[p->player].heading + actor_stick_heading(p);
    }
    if (collision_body_rising((void *)(p))) {
        actor_set_animation_pair(p, p->player, 2, 2, p->player, 2, 2);
        p->frames = 14;
    } else {
        actor_set_animation_pair(p, -1, 2, 22, -1, 2, 22);
        p->frames = 11;
    }
    p->b372d = 0;
    if (p->stance == 0)
        p->b372d = 8;
}
void actor_enter_roll_action(p) Actor_s35 *p;
{
    p->state = 13;
    p->hold_kind = 2;
    actor_release_held_item_flagged(p);
    actor_snap_to_ground_shape(p);
    p->frames = 7;
    p->s1e = 0;
    p->s20 = 0;
    p->s22 = 0;
    p->velocity.y = p->acceleration.y = 0.0f;
    p->b372f = 99;
    p->run_heading = player_camera_headings[p->player].heading + actor_stick_heading(p);
    actor_set_run_velocity_from_heading(p, p->run_heading);
    p->blend = 1.0f;
    actor_set_animation_pair(p, -1, 0, 1, -1, 0, 1);
    anim_channels_update_playback((void *)(p));
    p->models[0]->sz = p->models[0]->sy = 10.0f;
    p->models[1]->sz = p->models[1]->sy = 10.0f;
}
#undef player_camera_headings
/* ---- section 36: s21.c ---- */
void player_begin_airborne_action(Player_s36 *player, signed char alternate)
{
    player->action = 14;
    player->main_timer = rand() % 7 + 8;
    player->recovery_timer = 0;
    player->landed = 0;
    player_restore_display_state((void *)(player));
    player->speed_x = player->speed_z = player->shift_x = player->shift_z = 0.0f;
    player->shift_y = player->saved_shift;
    player->speed_y = 0.0f;
    player->floor_x = player->floor_z = 0.0f;
    player->airborne = 1;
    if ((collision_body_rising((void *)(player))) == 0) {
        player->height -= 5.0f;
    }
    {
        int secondary_slot = -1;
        int secondary_track = 4;

        if (player->ground_phase == 2) {
            actor_snap_to_ground_shape(player);
            ++player->landed;
            actor_set_animation_pair(player, -1, 4, 89, secondary_slot, secondary_track, 89);
            if (!(player->ground_distance > 0.0f))
                player->recovery_timer = 120;
            return;
        }


        if ((int)alternate == 0
                ? (actor_set_animation_pair(player, -1, 4, 53, secondary_slot, secondary_track, 53),
                   1)
                : 0) {
            player->alternate_animation = 0;
        } else {
            actor_set_animation_pair(player, -1, 4, 54, secondary_slot, secondary_track, 54);
            player->alternate_animation = 1;
        }
        if (player->ground_distance) {
            player->ground_timer = 0;
            player->grounded_recheck = 1;
        }
    }
}
/* ---- section 37: s22.c ---- */
#define player_camera_headings (*(Command_s37(*)[]) & player_camera_headings)
void player_begin_recovery_action(RecoveryActor_s37 *object, signed char variant)
{
    short zero = 0;
    int slot;
    int track;

    object->action = 15;
    player_restore_display_state((void *)(object));
    object->timer = 30;
    object->aux_timer = zero;
    object->frame_index = zero;
    track = (object->jump_type = 4);
    object->additional_velocity = 0.0f;
    object->impact_ticks = zero;
    object->recovery_flag = 1;
    object->acceleration_y = 0.0f;
    object->acceleration_z = 0.0f;
    object->acceleration_x = 0.0f;
    object->velocity_y = 0.0f;
    object->velocity_z = 0.0f;
    object->velocity_x = 0.0f;
    slot = -1;
    if (object->impact_kind == 2) {
        object->action_step = 2;
        actor_set_animation_pair(object, -1, 4, 90, slot, track, 90);
        return;
    }
    if (object->knockback_speed || object->override_speed) {
        if (object->override_speed)
            object->knockback_speed = character_max_stun[object->character];
        if (actor_stick_held(object) || variant) {
            actor_set_animation_pair(object, -1, 4, 57, slot, track, 57);
            object->heading = actor_heading_to_target(object);
            object->action_step = 1;
            object->timer = 60;
            object->aux_timer = zero;
            object->recovery_mode = track;
            switch (variant) {
            case 0:
                object->heading = (unsigned short)(player_camera_headings[object->player].angle +
                                                   actor_stick_heading(object));
                object->heading &= 0xffff;
                break;
            case 1:
                object->aux_timer = 20;
                break;
            case 2:
                object->aux_timer = 20;
                object->heading = (unsigned short)(object->heading + 0x8000);
                break;
            }
        } else {
            if ((object->spin_flag == 1
                     ? ((void)(object->character == 3 && track),
                        actor_set_animation_pair(object, -1, 4, 56, slot, track, 56), 1)
                     : ((void)(object->character == 3 && track),
                        actor_set_animation_pair(object, -1, 4, 55, slot, track, 55), 0))) {
            }
            object->recovery_mode = 10;
        }
    } else {
        if ((object->spin_flag == 1
                 ? ((void)(object->character == 3 && track),
                    actor_set_animation_pair(object, -1, 4, 56, slot, track, 56), 1)
                 : ((void)(object->character == 3 && track),
                    actor_set_animation_pair(object, -1, 4, 55, slot, track, 55), 0))) {
        }
        object->recovery_mode = zero;
    }
    object->spin_flag = (object->impact_kind, zero);
}
void player_begin_recovery_mode_action(RecoveryActor_s37 *e, signed char mode)
{
    Vec3_s37 v;
    float speed;

    e->action = 16;
    e->override_speed = 0;
    player_restore_display_state((void *)(e));
    e->recovery_mode = mode;
    switch (mode) {
    case 0:
    default:
        actor_play_slot_animation((void *)(e), 0);
        e->parts[0]->scale94 = e->parts[0]->scale98 = 8.0f;
        e->parts[1]->scale94 = e->parts[1]->scale98 = 8.0f;
        e->timer = 8;
        e->aux_timer = 0;
        e->recovery_ticks = 5;
        break;
    case 4:
    case 9:
        actor_set_animation_pair(e, -1, 4, 60, -1, 4, 60);
        e->parts[0]->scale9c = e->parts[0]->scalea0 = e->parts[1]->scale9c = e->parts[1]->scalea0 =
            1.0f;
        e->parts[0]->scale94 = e->parts[1]->scale94 = e->parts[0]->scale98 = e->parts[1]->scale98 =
            1.0f;
        e->recovery_ticks = 5;
        if (actor_stick_held(e)) {
            int angle;
            e->heading = (unsigned short)((angle = player_camera_headings[e->player].angle +
                                                   actor_stick_heading(e)) +
                                          0x8000);
        } else if (mode == 4) {
            v.x = e->position_x - e->velocity_x;
            v.y = e->position_y - e->velocity_y;
            v.z = e->position_z - e->velocity_z;
            e->heading = vec_heading_toward(&e->position_x, &v);
        } else
            e->heading = (unsigned short)(e->heading + 0x8000);
        speed = player_recovery_launch_params[2];
        e->velocity_y = player_recovery_launch_params[0];
        e->acceleration_y = player_recovery_launch_params[1];
        e->velocity_x = -(math_sin_angle16(e->heading) * speed);
        e->velocity_z = -(math_cos_angle16(e->heading) * speed);
        e->rebound_count = e->rebound_flag = e->contact_flag = 0;
        e->timer = 15;
        e->recovery_delay = 10;
        return;
    case 5:
        break;
    case 6:
        if (e->vertical_delta)
            actor_set_animation_pair(e, -1, 0, 10, -1, 0, 10);
        else
            actor_set_animation_pair(e, -1, 0, 11, -1, 0, 11);
        e->timer = 16;
        return;
    case 7:
        break;
    case 8:
        matrix_extract_origin_thunk((void *)(&player_table_node2[e->player].actor->position_x),
                                    (void *)(&e->position_x));
        e->position_y += 40.0f;
        actor_set_animation_pair(e, -1, 4, 60, -1, 4, 60);
        anim_channels_update_playback((void *)(e));
        e->velocity_y = 28.0f;
        e->acceleration_y = -2.0f;
        if (e->partner)
            e->heading = e->partner->heading - 0x4000;
        speed = 9.0f;
        e->velocity_x = -(math_sin_angle16(e->heading) * speed);
        e->velocity_z = -(math_cos_angle16(e->heading) * speed);
        e->acceleration_x = e->acceleration_z = 0.0f;
        e->landing_flag = 0;
        e->attachment = 0;
        return;
    }
}
#undef player_camera_headings
/* ---- section 38: s23.c ---- */
#define character_max_stun (*(float(*)[]) & character_max_stun)
void actor_enter_status_ailment_action(Actor_s38 *actor, signed char status)
{
    actor->action = 17;
    actor->pose = status;
    actor->pose_active = 1;
    actor_release_held_item_flagged(actor);
    actor->velocity.x = actor->velocity.z = actor->velocity.y = actor->acceleration.x =
        actor->acceleration.z = actor->acceleration.y = 0.0f;
    actor->acceleration.y = -2.0f;
    player_voice_play((void *)(actor), 63);
    player_restore_display_state((void *)(actor));
    actor->stun = character_max_stun[actor->kind];
    player_sfx_play(actor->player, 31);
    switch (actor->pose) {
    case 0:
        actor->recovery = 21;
        actor->timer = 180;
        actor_set_animation_pair(actor, -1, 4, 72, -1, 4, 72);
        actor->models[0]->scale_x = actor->models[0]->scale_y = 10.0f;
        actor->models[1]->scale_x = actor->models[1]->scale_y = 10.0f;
        switch (actor_status_ailment_kinds[actor->kind]) {
        case 0:
        case 2:
            effect_owner_reach_trail_spawn((void *)(actor), 2);
            break;
        case 1:
            effect_owner_reach_trail_spawn((void *)(actor), 1);
            break;
        }
        break;
    case 1:
        actor->recovery = 25;
        actor->timer = 200;
        if (actor->anim != 1079) {
            actor_set_animation_pair(actor, -1, 4, 85, -1, 4, 85);
        } else {
            actor_set_animation_pair(actor, -1, 4, 96, -1, 4, 96);
        }
        actor->subtype = 192;
        actor->valid = actor->timer;
        break;
    case 2:
        actor->recovery = 25;
        actor->timer = 180;
        actor->frame = 0;
        actor_set_animation_pair(actor, -1, 4, 86, -1, 4, 86);
        RESET_SCALES_s38(actor);
        break;
    case 3:
        actor_set_animation_pair(actor, -1, 4, 71, -1, 4, 71);
        RESET_SCALES_s38(actor);
        actor->timer = 160;
        actor->recovery = 23;
        effect_stage_player_status_spawn((void *)(actor), 0);
        return;
    case 6:
        actor->timer = 120;
        actor->frame = 0;
        actor->subtype = 128;
        actor->valid = 180;
        actor->field_3746 = 60;
        actor->jump[0] = actor->position.x;
        actor->jump[1] = actor->position.z;
        break;
    case 7:
        actor_set_animation_pair(actor, -1, 4, 87, -1, 4, 87);
        RESET_SCALES_s38(actor);
        break;
    case 4:
        actor->recovery = 21;
        actor->timer = 180;
        actor_set_animation_pair(actor, -1, 4, 72, -1, 4, 72);
        actor->models[0]->scale_x = actor->models[0]->scale_y = 10.0f;
        actor->models[1]->scale_x = actor->models[1]->scale_y = 10.0f;
        effect_owner_reach_trail_spawn((void *)(actor), 1);
        break;
    case 5:
        actor->recovery = 40;
        actor->timer = 200;
        actor->frame = 0;
        actor_set_animation_pair(actor, -1, 4, 86, -1, 4, 86);
        RESET_SCALES_s38(actor);
        particle_effect_spawn_by_kind((void *)(actor), (void *)(&actor->position), 14);
        return;
    }
}
#undef character_max_stun
/* ---- section 39: s24.c ---- */
int actor_get_held_item_anchor_position(p, out)
Actor_s39 *p;
Vec3_s39 *out;
{
    Vec3_s39 pos, offset;
    if (p->held == 0)
        return 0;
    pos.x = p->held->position.x;
    pos.y = p->held->position.y;
    pos.z = p->held->position.z;
    if (((Model_s6 *)p->held->model)) {
        matrix_extract_translation_vec3((void *)(((Model_s6 *)p->held->model)), (void *)(&pos));
        offset = p->held->position;
        vec3_transform_point_with_matrix((void *)(&offset), (void *)(((Model_s6 *)p->held->model)));
        pos.x += offset.x;
        pos.y += offset.y;
        pos.z += offset.z;
        out->x = pos.x;
        out->y = pos.y;
        out->z = pos.z;
        return 1;
    }
    return 0;
}
void actor_grabbed_item_leap_start(p) Actor_s39 *p;
{
    int angle;
    float dx, dz;
    p->b3715 = 18;
    if (!p->grab || p->grab->type != 196) {
        actor_return_to_neutral(p);
        return;
    }
    actor_release_held_item_flagged(p);
    actor_add_score_meter(p->player, 5);
    actor_attach_picked_item(p, p->grab);
    actor_get_held_item_anchor_position(p, &p->aim);
    p->velocity.y = 30.0f;
    p->acceleration.y = -2.5f;
    angle = vec_heading_toward(&p->position, &p->aim);
    p->f3790 = math_signed_sqrt((p->position.x - p->aim.x) * (p->position.x - p->aim.x) +
                                (p->position.z - p->aim.z) * (p->position.z - p->aim.z));
    p->timer = (int)(p->velocity.y / p->acceleration.y * 2.0f);
    p->f3790 = p->f3790 / (float)p->timer;
    p->acceleration.x = p->acceleration.z = 0.0f;
    p->velocity.x = -(math_sin_angle16(angle) * p->f3790);
    p->velocity.z = -(math_cos_angle16(angle) * p->f3790);
    actor_set_animation_pair(p, p->player, 0, 8, p->player, 0, 8);
    p->w3830 = 0;
    p->b374b = 1;
}
void actor_grabbed_item_state19_enter(Actor_s39 *p, signed char mode)
{
    p->b3715 = 19;
    p->b23 = mode;
}
void actor_release_held_item_reset(Actor_s39 *p, signed char mode)
{
    p->b3715 = 20;
    p->b23 = mode;
    p->b3743 = 0;
    p->w382a = 0;
    p->b3757 = 0;
    player_clear_timer_entries((void *)(p));
    p->f37f4 = p->f37fc = 0.0f;
    player_restore_display_state((void *)(p));
    p->b3721 = 0;
    p->held = 0;
    p->form = 0;
}
/* ---- section 40: s25.c ---- */
#define player_camera_headings (*(AngleEntry_s40(*)[]) & player_camera_headings)
void actor_start_directional_motion(Actor_s40 *p, signed char dir)
{
    int angle;
    signed char turn, octant;
    p->b3715 = 21;
    actor_release_held_item_flagged(p);
    actor_add_score_meter(p->player, 5);
    p->heading = actor_heading_to_target(p);
    turn = DIR_TURNS_s40[dir - 1];
    p->b374a = 1;
    p->w382e = 0;
    p->w34 = 0;
    if (dir == 10 || dir == 11) {
        p->timer = 20;
        p->i3850 = actor_heading_to_target(p);
        if (dir == 10)
            p->i384c = 0x4000;
        else
            p->i384c = 0xc000;
        p->f3790 = math_sin_angle16(546) * p->f3780 * 2.0f;
        p->subphase = 1;
        actor_set_animation_pair(p, p->player, 0, 19, p->player, 0, 19);
        p->models[0]->blend9c = p->models[0]->blenda0 = p->models[1]->blend9c =
            p->models[1]->blenda0 = 1.0f;
        p->models[0]->blend94 = p->models[1]->blend94 = p->models[0]->blend98 =
            p->models[1]->blend98 = 1.0f;
    } else {
        p->timer = actor_move_speed_table[p->kind][p->b371c].timer;
        angle = (unsigned short)(player_camera_headings[p->player].angle + turn * 8192);
        p->velocity.x = math_sin_angle16(angle) * actor_move_speed_table[p->kind][p->b371c].f48;
        p->velocity.z = math_cos_angle16(angle) * actor_move_speed_table[p->kind][p->b371c].f48;
        p->acceleration.x = math_sin_angle16(angle) * actor_move_speed_table[p->kind][p->b371c].f4c;
        p->acceleration.z = math_cos_angle16(angle) * actor_move_speed_table[p->kind][p->b371c].f4c;
        p->velocity.y = p->acceleration.y = 0.0f;
        octant = (unsigned short)(p->heading - angle + 0x1000) / 8192;
        actor_set_animation_pair(p, p->player, 0, OCTANT_ANIMS_s40[octant], p->player, 0,
                                 OCTANT_ANIMS_s40[octant]);
        p->models[0]->blend9c = p->models[0]->blenda0 = p->models[1]->blend9c =
            p->models[1]->blenda0 = 1.0f;
        p->models[0]->blend94 = p->models[1]->blend94 = p->models[0]->blend98 =
            p->models[1]->blend98 = 1.0f;
    }
}
#undef player_camera_headings
/* ---- section 41: s26.c ---- */
#define player_table ((Object_s41 *)player_table)
void actor_enter_paired_special_action(Object_s41 *p, signed char mode)
{
    p->mode = 33;
    p->state = 2;
    p->subphase = 0;
    p->phase = 0;
    p->action = 0;
    p->flag = 0;
    p->kind = mode;
    p->other = &player_table[p->player];
    player_restore_display_state((void *)(p));
    p->other->state = 3;
    {
        Object_s41 *other = p->other;
        other->step = 0;
        other->subphase = 0;
        other->phase = 0;
        other->action = 0;
    }
    p->other->other = p;
    p->other->oldmode = p->other->mode;
    p->other->mode = 34;
    p->other->kind = mode;
    p->other->flag = 0;
    p->other->limit = 99;
    player_restore_display_state((void *)(p->other));
    player_frame_update_counts[p->player]++;
    if (p->kind != 3)
        actor_release_held_item_flagged(p);
    actor_release_held_item_flagged(p->other);
    p->timer1 = 2;
    p->timer4 = 0;
    p->other->timer2 = 2;
    p->other->timer5 = 0;
    switch (p->kind) {
    case 0:
        p->other->kind = 0;
        break;
    case 1:
        break;
    case 2:
        p->other->kind = 2;
        break;
    case 3:
        p->other->kind = 3;
        break;
    }
    p->other->timer3 = 0;
}
#undef player_table
/* ---- section 42: s27.c ---- */
#define player_camera_headings (*(AngleSlot_s42(*)[]) & player_camera_headings)
#define actor_respawn_sfx_slots (*(RespawnSlot_s42(*)[]) & actor_respawn_sfx_slots)
#define player_hit_row_tables (*(int(*)) & player_hit_row_tables)
void actor_begin_round_respawn(Actor_s42 *object, signed char variant)
{
    int mode;
    const int *script;

    object->action = 22;
    actor_release_held_item_flagged(object);
    player_reset_round_state((void *)(object));
    object->frames = 60;
    object->hold_382e = 0;
    object->velocity.x = object->velocity.z = object->velocity.y = object->acceleration.x =
        object->acceleration.z = object->acceleration.y = 0.0f;
    if (stage_control.subphase == 8 && current_stage == 0) {
        (object->step) = 4;
        return;
    }
    object->position = stage_control.point[rand() % 4];
    if (round_is_active_stage_four() && !round_mode_is_mode1_sub6() && !(object->health > 0.0f)) {
        object->locked_3756 = 1;
        object->visible = 0;
        object->step = 4;
        return;
    }
    script = &player_hit_row_tables;
    mode = stage_control.subphase;
    if ((mode == 10 || mode == 11) && current_stage == 2) {
        if (object->form != 22) {
            if (object->form != 32) {
                player_hit_apply_suppressed_damage((void *)(object), (object->player),
                                                   (void *)(*script + 260));
            }
        }
        object->locked_3756 = 1;
        object->visible = 0;
        object->step = 4;
        return;
    }
    player_hit_apply_suppressed_damage((void *)(object), (object->player), (void *)(*script + 380));
    switch (variant) {
    case 0:
        if (object->health)
            actor_play_slot_animation((void *)(object), 0);
        else {
            actor_set_animation_pair(object, -1, 4, 53, -1, 4, 53);
            object->hold = 0;
            if (object->revive != 9999) {
                if (object->revive < 240)
                    object->revive = object->revive + 180;
            }
        }
        object->locked_3756 = 1;
        (object->visible) = 0;
        object->timer = 5;
        object->saved = object->position;
        object->done = 1;
        object->position.y += 1000.0f;
        (object->step) = 0;
        break;
    case 1:
        if (object->health)
            actor_play_slot_animation((void *)(object), 9);
        else {
            actor_set_animation_pair(object, -1, 4, 53, -1, 4, 53);
            object->hold = 0;
            if (object->revive != 9999) {
                if (object->revive < 240)
                    object->revive = object->revive + 180;
            }
        }
        object->locked_3756 = 1;
        (object->visible) = 0;
        object->acceleration.y = object->fall_gravity;
        (object->step) = 2;
        break;
    }
    object->unk_375c = 180;
    if (object->form != 22) {
        effect_owner_column_spawn((void *)(object));
        if (!actor_respawn_sfx_slots[object->player].quiet)
            audio_play_default_effect(171 + (object->player));
        player_voice_play((void *)(object), 15);
    }
}
int actor_apply_respawn_mode(e)
Actor_s42 *e;
{
    int sector;
    float z;

    switch (current_stage) {
    case 2:
        if (e->action == 0) {
            if (stage_control_subphase == 6) {
                {
                    signed char *knock;
                    *(knock = &e->knock) = 23;
                }
                e->phase_3718 = 6;
                actor_set_action((void *)(e), 23, 6);
                return 1;
            }
        }
        break;
    case 6:
        if (!stage_six_finale_active())
            break;
        sector = (unsigned short)(0x5000 - player_camera_headings[e->player].angle);
        e->input = actor_respawn_sector_inputs[(sector / 8192) & 7];
        e->rotation.yaw = 0x8000;
        if (e->action != 5) {
            z = e->position.z;
            if (z < 1900.0f && z > 1100.0f)
                e->input_430 |= 0x100;
        }
        break;
    }
    return 0;
}
#undef player_camera_headings
#undef actor_respawn_sfx_slots
#undef player_hit_row_tables
/* ---- section 43: s28.c ---- */
#define game_state (game_state.m3)
#define player_table_node0 (*(unsigned char(*)[]) & player_table_node0)
void actor_enter_round_transition_action(p, mode) CanonActor_s43 *p;
int mode;
{
    Rest53Vec_s43 target;
    int i, count;
    target = actor_round_transition_target;
    (p->subtype) = 0;
    (p->valid) = 0;
    (p->guard_3757) = 0;
    actor_clear_reciprocal_partner(p);
    if ((p->mode_371d) == 1)
        (p->mode_371d) = 0;
    player_restore_display_state((void *)(p));
    switch ((signed char)mode) {
    case 0:
        if (!p->health) {
            actor_set_action((void *)(p), 14, 0);
            return;
        }
        p->action = 23;
        p->phase = mode;
        actor_release_held_item_flagged(p);
        player_reset_round_state((void *)(p));
        if (p->position.x > 0.0f)
            p->rotation.y = 0x4000;
        else
            p->rotation.y = 0xc000;
        (p->jump[0]) = actor_move_speed_table[p->kind][p->launch].speed;
        (p->velocity.x) = math_sin_angle16((p->rotation.y)) * (p->jump[0]);
        (p->velocity.z) = math_cos_angle16((p->rotation.y)) * (p->jump[0]);
        (p->acceleration.z) = 0.0f;
        (p->acceleration.x) = 0.0f;
        (p->acceleration.y) = 0.0f;
        (p->velocity.y) = 0.0f;
        actor_play_slot_animation((void *)(p), 2);
        (p->timer) = 30;
        break;
    case 1:
        p->action = 23;
        p->phase = mode;
        (p->mode_371d) = 0;
        if ((p->grab_kind) == 25) {
            actor_play_slot_animation((void *)(p), 9);
            (p->acceleration.z) = 0.0f;
            (p->acceleration.x) = 0.0f;
            (p->velocity.z) = 0.0f;
            (p->velocity.x) = 0.0f;
            (p->velocity.y) = 0.0f;
            (p->acceleration.y) = -2.0f;
            (p->phase_16) = 0;
        } else {
            if (!p->health)
                actor_set_animation_pair(p, -1, 0, 11, -1, 0, 11);
            else
                actor_set_animation_pair(p, -1, 5, 47, -1, 5, 47);
            (p->acceleration.z) = 0.0f;
            (p->acceleration.x) = 0.0f;
            (p->velocity.z) = 0.0f;
            (p->velocity.x) = 0.0f;
            (p->velocity.y) = 0.0f;
            (p->acceleration.y) = -2.0f;
            (p->phase_16) = 1;
        }
        break;
    case 2:
        p->action = 23;
        p->phase = mode;
        actor_release_held_item_alternate(p);
        player_reset_round_state((void *)(p));
        (p->throw_facing) = 0;
        (p->active) = 1;
        actor_set_animation_pair(p, -1, 2, 43, -1, 2, 43);
        (p->speed) = 0;
        (p->timer) = 180;
        (p->index) = 0;
        break;
    case 3:
        p->action = 23;
        p->phase = mode;
        actor_release_held_item_alternate(p);
        player_reset_round_state((void *)(p));
        (p->throw_facing) = 0;
        (p->active) = 1;
        actor_play_slot_animation((void *)(p), 2);
        (p->rotation.y) = 0x4000;
        (p->position.x) = -700.0f;
        (p->position.y) = 0.0f;
        (p->position.z) = 0.0f;
        (p->velocity.x) = math_sin_angle16((p->rotation.y)) * 9.5f;
        (p->velocity.z) = math_cos_angle16((p->rotation.y)) * 9.5f;
        (p->acceleration.z) = 0.0f;
        (p->acceleration.x) = 0.0f;
        (p->velocity.y) = 0.0f;
        (p->acceleration.y) = p->fall_gravity;
        (p->timer) = 0;
        (p->index) = 0;
        break;
    case 4:
        p->action = 23;
        p->phase = mode;
        player_reset_round_state((void *)(p));
        (p->throw_facing) = 0;
        (p->active) = 1;
        (p->velocity.x) = math_sin_angle16((p->rotation.y)) * 25.0f;
        (p->velocity.z) = math_cos_angle16((p->rotation.y)) * 25.0f;
        (p->acceleration.z) = 0.0f;
        (p->acceleration.x) = 0.0f;
        (p->velocity.y) = 20.0f;
        (p->acceleration.y) = -2.0f;
        actor_set_animation_pair(p, p->player, 0, 11, p->player, 0, 11);
        break;
    case 5:
        p->action = 23;
        p->phase = mode;
        actor_release_held_item_alternate(p);
        player_reset_round_state((void *)(p));
        (p->throw_facing) = 0;
        (p->active) = 1;
        (p->velocity.x) = math_sin_angle16((p->rotation.y)) * 5.0f;
        (p->velocity.z) = math_cos_angle16((p->rotation.y)) * 5.0f;
        (p->acceleration.z) = 0.0f;
        (p->acceleration.x) = 0.0f;
        (p->velocity.y) = 35.0f;
        (p->acceleration.y) = -2.0f;
        actor_set_animation_pair(p, p->player, 0, 11, p->player, 0, 11);
        break;
    case 6:
        if (!p->health) {
            actor_set_action((void *)(p), 14, 0);
            return;
        }
        p->action = 23;
        p->phase = mode;
        actor_release_held_item_flagged(p);
        player_reset_round_state((void *)(p));
        (p->rotation.y) = vec_heading_toward((char *)&p->position, (char *)&target);
        (p->velocity.x) = math_sin_angle16((p->rotation.y)) * 10.0f;
        (p->velocity.z) = math_cos_angle16((p->rotation.y)) * 10.0f;
        (p->acceleration.z) = 0.0f;
        (p->acceleration.x) = 0.0f;
        (p->velocity.y) = 40.0f;
        (p->acceleration.y) = -2.0f;
        actor_set_animation_pair(p, p->player, 0, 11, p->player, 0, 11);
        break;
    case 7:
        p->action = 23;
        p->phase = mode;
        player_reset_round_state((void *)(p));
        (p->timer) = 40;
        break;
    case 8:
        p->action = 23;
        p->phase = mode;
        actor_release_held_item_flagged(p);
        player_reset_round_state((void *)(p));
        actor_play_slot_animation((void *)(p), 2);
        (p->rotation.y) = 0;
        (p->velocity.x) = math_sin_angle16((p->rotation.y)) * 5.0f;
        (p->velocity.z) = math_cos_angle16((p->rotation.y)) * 5.0f;
        (p->velocity.y) = 0.0f;
        (p->timer) = 180;
        break;
    case 9:
        p->action = 23;
        p->phase = mode;
        actor_set_animation_pair(p, -1, 2, 34, -1, 2, 34);
        break;
    case 10:
        p->action = 23;
        p->phase = mode;
        actor_set_animation_pair(p, -1, 2, 20, -1, 2, 20);
        break;
    case 11:
        p->action = 23;
        p->phase = mode;
        actor_release_held_item_alternate(p);
        count = 0;
        for (i = 0; i < p->player; i++)
            if (!(stage_control_round_player_flags.flags & (1 << i)))
                count++;
        *(Rest53Vec_s43 *)((char *)&p->position) =
            *(Rest53Vec_s43 *)(actor_round_transition_points + count * 12);
        (p->position.y) += 2000.0f;
        (p->mode_371d) = 0;
        if (!p->health)
            actor_set_animation_pair(p, -1, 0, 11, -1, 0, 11);
        else
            actor_set_animation_pair(p, -1, 5, 47, -1, 5, 47);
        (p->acceleration.z) = 0.0f;
        (p->acceleration.x) = 0.0f;
        (p->velocity.z) = 0.0f;
        (p->velocity.x) = 0.0f;
        (p->velocity.y) = 0.0f;
        (p->acceleration.y) = -2.0f;
        (p->timer) = 180;
        break;
    case 12:
        p->action = 23;
        p->phase = mode;
        actor_release_held_item_alternate(p);
        player_reset_round_state((void *)(p));
        (p->locked_3756) = 1;
        if ((p->health) > 0.0f)
            actor_set_animation_pair(p, p->player, 0, 11, p->player, 0, 11);
        else
            actor_set_animation_pair(p, -1, 0, 11, -1, 0, 11);
        (p->throw_facing) = 0;
        (p->active) = 10;
        (p->position.x) = 0.0f;
        (p->position.y) = -20000.0f;
        (p->position.z) = -750.0f;
        count = 0;
        for (i = 0; i < p->player; i++)
            if (stage_control_round_player_flags.flags & (1 << i))
                count++;
        *(Rest53Vec_s43 *)((char *)&p->point) =
            *(Rest53Vec_s43 *)(actor_round_transition_points + (3 - count) * 12);
        (p->rotation.y) = vec_heading_toward((char *)&p->position, (char *)&p->point);
        (p->jump[0]) =
            math_signed_sqrt(((p->position.x) - (p->point.x)) * ((p->position.x) - (p->point.x)) +
                             ((p->position.z) - (p->point.z)) * ((p->position.z) - (p->point.z)));
        (p->velocity.x) = math_sin_angle16((p->rotation.y)) * ((p->jump[0]) / 30.0f);
        (p->velocity.z) = math_cos_angle16((p->rotation.y)) * ((p->jump[0]) / 30.0f);
        (p->acceleration.z) = 0.0f;
        (p->acceleration.x) = 0.0f;
        (p->velocity.y) = 10.0f;
        (p->acceleration.y) = -1.5f;
        (p->timer) = 50;
        break;
    case 13:
        p->action = 23;
        p->phase = mode;
        (p->acceleration.y) = 0.0f;
        (p->acceleration.z) = 0.0f;
        (p->acceleration.x) = 0.0f;
        (p->velocity.y) = 0.0f;
        (p->velocity.z) = 0.0f;
        (p->velocity.x) = 0.0f;
        (p->timer) = 60;
        if (!((p->health) > 0.0f)) {
            actor_release_held_item_flagged(p);
            actor_set_animation_pair(p, -1, 0, 11, -1, 0, 11);
            (p->acceleration.y) = -2.0f;
            (p->phase_17) = 1;
            return;
        }
        actor_play_slot_animation((void *)(p), 9);
        (p->phase_17) = 0;
        break;
    case 14:
        p->action = 23;
        break;
    case 15:
        p->action = 23;
        p->phase = mode;
        actor_release_held_item_flagged(p);
        player_reset_round_state((void *)(p));
        (p->throw_facing) = 0;
        (p->active) = 1;
        actor_play_slot_animation((void *)(p), 2);
        (p->rotation.y) = 0x4000;
        (p->velocity.x) = math_sin_angle16((p->rotation.y)) * 9.5f;
        (p->velocity.z) = math_cos_angle16((p->rotation.y)) * 9.5f;
        (p->acceleration.z) = 0.0f;
        (p->acceleration.x) = 0.0f;
        (p->velocity.y) = -0.3f;
        (p->acceleration.y) = 0.0f;
        (p->timer) = 0;
        break;
    case 16:
        p->action = 23;
        p->phase = mode;
        actor_play_slot_animation((void *)(p), 7);
        actor_apply_jump_takeoff_velocity(p);
        (p->timer) = 10;
        break;
    case 17:
        p->action = 23;
        p->phase = mode;
        player_reset_round_state((void *)(p));
        (p->timer) = 40;
        break;
    default:
        break;
    }
    (p->frames) = 60;
    (p->hold_382e) = 0;
}
void actor_enter_action_twenty_four(actor) CanonActor_s43 *actor;
{
    actor->action = 24;
}
void actor_enter_transform_action(e) CanonActor_s43 *e;
{
    Vec3 position;
    (e->action) = 25;
    player_restore_display_state((void *)(e));
    actor_add_score_meter(e->player, 10);
    difficulty_rank_player_hit_step_c(e);
    actor_release_held_item_flagged(e);
    (e->mode_371d) = 0;
    if (e->kind != 14) {
        actor_set_animation_pair(e, e->player, 6, 7, e->player, 6, 7);
    } else {
        actor_set_animation_pair(e, e->player, 6, 50, e->player, 6, 50);
        actor_apply_uniform_model_scale((void *)(e), 2.0f);
    }
    matrix_extract_origin_thunk(
        (void *)(*(Entity_s43 **)((short)e->player * (short)0x3938 + player_table_node0) + 40),
        (void *)(&position));
    position.x -= (e->position.x);
    position.y -= (e->position.y);
    position.z -= (e->position.z);
    position.y += 50.0f;
    effect_spawn_player_node_position(e->player, (void *)(&position));
    player_sfx_play(e->player, 19);
    if (e->kind == 9)
        effect_spawn_owner_anchored_model(e, 0);
    e->timer = 0;
    e->hold_382e = 0;
    (e->frames) = 1;
    if (!game_state[0].gate && game_state[0].mode == 1) {
        (e->airborne) = 1;
        (e->launch) = 1;
        (e->glow) = 100.0f;
        player_reload_form_model(e);
        actor_return_to_neutral(e);
    }
}
void actor_enter_revert_form_action(actor) CanonActor_s43 *actor;
{
    actor->action = 26;
    actor->level_3735 = 0;
    switch (actor->mode_375a) {
    case 1:
    case 2:
    case 4:
    case 5:
        player_sfx_play(actor->player, 35);
        particle_effect_spawn_by_kind((void *)(actor), (void *)(&actor->position), 11);
        particle_effect_spawn_by_kind((void *)(actor), (void *)(&actor->position), 12);
        break;
    }
    actor_release_held_item_flagged(actor);
}
void actor_play_knockdown_pose_primary(actor) CanonActor_s43 *actor;
{
    int kind;
    if (!actor->health) {
        actor_set_animation_pair(actor, -1, 0, 11, -1, 0, 11);
        return;
    }
    kind = actor->kind;
    if (kind == 6 || kind == 7 || kind == 8 || kind == 10)
        actor_set_animation_pair(actor, -1, 0, 6, -1, 0, 6);
    else
        actor_set_animation_pair(actor, -1, 0, 5, -1, 0, 5);
}
void actor_play_knockdown_pose_secondary(actor) CanonActor_s43 *actor;
{
    int kind;
    if (!actor->health) {
        actor_set_animation_pair(actor, -1, 0, 11, -1, 0, 11);
        return;
    }
    if (actor->kind == 4 || actor->kind == 8) {
        actor_set_animation_pair(actor, -1, 0, 1, -1, 0, 1);
        actor->guarding = 9;
        return;
    }
    kind = actor->kind;
    if (kind == 6 || kind == 7 || kind == 8 || kind == 10)
        actor_set_animation_pair(actor, -1, 0, 8, -1, 0, 8);
    else
        actor_set_animation_pair(actor, -1, 0, 7, -1, 0, 7);
}
void actor_enter_knockdown_action(p, mode) CanonActor_s43 *p;
signed char mode;
{
    char *q;
    if (!p->health && (p->action) == 41) {
        actor_clear_link_state(p);
        return;
    }
    (p->action) = 27;
    (p->mode_371d) = 4;
    player_restore_display_state((void *)(p));
    if ((p->grab_kind) != 25)
        actor_release_held_item_flagged(p);
    (p->acceleration.y) = 0.0f;
    (p->acceleration.z) = 0.0f;
    (p->acceleration.x) = 0.0f;
    (p->velocity.y) = 0.0f;
    (p->velocity.z) = 0.0f;
    (p->velocity.x) = 0.0f;
    (p->jump[0]) = 0.0f;
    (p->field_382c) = 0;
    (p->charging) = 1;
    if (!p->health && 9999 != (p->revive))
        (p->revive) = (p->revive) - (p->revive) % 60 + 30;
    if (mode == 0) {
        actor_play_knockdown_pose_secondary((CanonActor_s43 *)p);
        (p->timer) = p->player * 8192;
        (p->phase) = 0;
    } else {
        actor_play_knockdown_pose_primary((CanonActor_s43 *)p);
        ((ModelPartMotion *)(p->models[0]))->velocity.y =
            ((ModelPartMotion *)(p->models[0]))->velocity.z = 20.0f;
        q = (((CanonActor_s43 *)(p))->models[1]);
        (((ModelPartMotion *)(q))->velocity.z) = 20.0f;
        (((ModelPartMotion *)(q))->velocity.y) = 20.0f;
        (p->timer) = 0;
        (p->phase) = 1;
    }
}
void actor_enter_target_leap_action(actor) CanonActor_s43 *actor;
{
    CanonActor_s43 *target;
    float distance;
    if (!actor->target_3764) {
        actor_return_to_neutral(actor);
        return;
    }
    actor->action = 28;
    actor_release_held_item_flagged(actor);
    actor_release_held_item_flagged(actor->target_3764);
    actor_set_animation_pair(actor, -1, 2, 38, -1, 2, 38);
    actor->rotation.y = vec_heading_toward(&actor->position, &actor->target_3764->position);
    actor->phase = 0;
    actor->phase_16 = 0;
    player_voice_play((void *)(actor), 12);
    actor->target_3764->phase_14 = 0;
    target = actor->target_3764;
    target->phase_17 = 0;
    target->phase_16 = 0;
    target = actor->target_3764;
    target->form = target->action;
    actor->target_3764->action = 28;
    actor->target_3764->rotation.y = (unsigned short)(actor->rotation.y + 0x8000);
    distance = 120.0f;
    actor->target_3764->position.x =
        distance * math_sin_angle16(actor->rotation.y) + actor->position.x;
    actor->target_3764->position.z =
        distance * math_cos_angle16(actor->rotation.y) + actor->position.z;
    actor_play_slot_animation((void *)(actor->target_3764), 0);
    actor->target_3764->timer = 0;
    actor->target_3764->scale_y = 0.7f;
    actor->target_3764->action_next = 99;
    actor->target_3764->phase = 1;
    actor->target_3764->phase_16 = 0;
}
#undef game_state
#undef player_table_node0
/* ---- section 44: s29.c ---- */
void actor_enter_ledge_hang_action(p) Object_s44 *p;
{
    p->action = 29;
    actor_play_slot_animation((void *)(p), 2);
    p->delay = 0;
}
void actor_enter_stage_launch_action(Object_s44 *p, signed char mode)
{
    Object_s44 *q;
    int angle;
    p->action = 30;
    q = p->target;
    if (!q || (q->type != 72 && q->type != 70)) {
        actor_return_to_neutral(p);
        return;
    }
    actor_release_held_item_flagged(p);
    p->state = mode;
    p->landing = p->target->position;
    p->velocity.y = 30.0f;
    p->acceleration.y = -2.5f;
    angle = vec_heading_toward(&p->position, &p->landing);
    p->speed = math_signed_sqrt((p->position.x - p->landing.x) * (p->position.x - p->landing.x) +
                                (p->position.z - p->landing.z) * (p->position.z - p->landing.z));
    p->timer = (int)(p->velocity.y / p->acceleration.y * 2.0f);
    p->speed = p->speed / (float)p->timer;
    p->acceleration.x = p->acceleration.z = 0.0f;
    p->velocity.x = -(math_sin_angle16(angle) * p->speed);
    p->velocity.z = -(math_cos_angle16(angle) * p->speed);
    actor_set_animation_pair(p, p->id, 0, 8, p->id, 0, 8);
}
/* ---- section 45: s30a.c ---- */
void actor_enter_tow_leap_action(p) TowActor_s45 *p;
{
    HeldItem_s45 *item;
    int angle;
    p->state = 31;
    item = p->held;
    if (!item || item->type != 199) {
        actor_return_to_neutral(p);
        return;
    }
    actor_release_held_item_flagged(p);
    p->tow_target = p->held->position;
    p->velocity.y = 30.0f;
    p->acceleration.y = -2.5f;
    angle = vec_heading_toward(&p->position, &p->tow_target);
    p->tow_speed =
        math_signed_sqrt((p->position.x - p->tow_target.x) * (p->position.x - p->tow_target.x) +
                         (p->position.z - p->tow_target.z) * (p->position.z - p->tow_target.z));
    p->frames = (p->velocity.y / p->acceleration.y) * 2.0f;
    p->tow_speed = p->tow_speed / p->frames;
    p->acceleration.x = p->acceleration.z = 0.0f;
    p->velocity.x = -(math_sin_angle16(angle) * p->tow_speed);
    p->velocity.z = -(math_cos_angle16(angle) * p->tow_speed);
    actor_set_animation_pair(p, p->player, 0, 8, p->player, 0, 8);
    p->tow_timer = 0;
    p->towing = 1;
    actor_attach_picked_item(p, p->held);
}
/* ---- section 46: s30b.c ---- */
void actor_enter_mount_leap_action(p) Actor_s46 *p;
{
    Actor_s46 *held;
    int angle;
    p->state3715 = 42;
    held = p->held;
    if (!held || held->held_kind != 204) {
        actor_return_to_neutral(p);
        return;
    }
    actor_release_held_item_flagged(p);
    p->target_pos = p->held->position;
    p->velocity.y = 30.0f;
    p->acceleration.y = -2.5f;
    angle = vec_heading_toward(&p->position, &p->target_pos);
    p->horizontal_speed =
        math_signed_sqrt((p->position.x - p->target_pos.x) * (p->position.x - p->target_pos.x) +
                         (p->position.z - p->target_pos.z) * (p->position.z - p->target_pos.z));
    p->timer = (int)(p->velocity.y / p->acceleration.y * 2.0f);
    p->horizontal_speed = p->horizontal_speed / (float)p->timer;
    p->velocity.x = -(math_sin_angle16(angle) * p->horizontal_speed);
    p->velocity.z = -(math_cos_angle16(angle) * p->horizontal_speed);
    p->acceleration.x = p->acceleration.z = 0.0f;
    actor_set_animation_pair(p, p->player, 0, 8, p->player, 0, 8);
    p->partner_mask = 0;
    p->grabbed = 1;
    actor_attach_picked_item(p, p->held);
}
/* ---- section 47: s30c.c ---- */
void actor_enter_anchor_trio_action(actor) HopActor_s47 *actor;
{
    HopActor_s47 *target;
    actor->phase = 43;
    actor_release_held_item_flagged((char *)actor);
    actor_add_score_meter(actor->player, 3);
    target = actor->target;
    if (target != 0)
        if (item_check_player_interaction((void *)((char *)target), 0, (void *)((char *)actor)) !=
            0)
            if (target->type == 202) {
                actor->partner = target;
                actor->position.x = actor->partner->position.x;
                actor->position.z = actor->partner->position.z;
                actor->position.y = actor->partner->position.y - 151.0f;
                actor->timer = 30;
                actor->flags |= 0x400;
                actor->scale = 1.0f;
                actor->attachment = stage_anchor_trio_assign_states((void *)((char *)actor),
                                                                    (void *)((char *)target), 1);
                actor->counter = 0;
                actor->substate = 10;
                return;
            }
    actor_return_to_neutral((Player_s47 *)actor);
}
/* ---- section 48: s31.c ---- */
#define game_state (game_state.m4)
#define actor_action_handlers (*(void (*(*)[])(Player_s48 *, int)) & actor_action_handlers)
void actor_enter_stage_switch_action(p) Player_s48 *p;
{
    Anchor_s48 *item;
    p->action = 45;
    actor_release_held_item_flagged(p);
    actor_add_score_meter(p->id, 3);
    item = p->anchor;
    if (item && item_check_player_interaction((void *)(item), 0, (void *)(p)) && item->id == 0xcd) {
        p->grabbed = item;
        p->grab_pos = p->grabbed->pos;
        p->position.x = p->grab_pos.x;
        p->position.z = p->grab_pos.z + 25.0f;
        p->position.y = p->grab_pos.y;
        p->timer = 30;
        p->rotation_y = 0;
        p->t382e = 0;
        p->t3830 = 0;
        p->gauge0 = 2;
        p->gauge1 = 2;
        item->state = 4;
        actor_set_animation_pair(p, -1, 2, 43, -1, 2, 43);
        return;
    }
    actor_return_to_neutral(p);
}
ItemNode_s48 *actor_find_interactive_pole_node(p, mode)
Player_s48 *p;
int mode;
{
    ItemNode_s48 *node;
    node = p->items;
    while (node) {
        if (node->item)
            if (node->item->type == 9)
                if (item_check_player_interaction((void *)(node->item), mode, (void *)(p)))
                    return node;
        node = node->next;
    }
    return 0;
}
ItemNode_s48 *actor_find_pole_node_by_id(Player_s48 *p, unsigned char id)
{
    ItemNode_s48 *node;
    for (node = p->items; node; node = node->next) {
        if (node->item)
            if (node->item->type == 9)
                if (id == node->item->id)
                    return node;
    }
    return 0;
}
int actor_align_position_to_pole(Player_s48 *p, float distance)
{
    ItemNode_s48 *node;
    if ((node = actor_find_interactive_pole_node(p, 3)) != 0) {
        p->position.x = node->item->pos.x - math_sin_angle16(p->rotation_y) * distance;
        p->position.z = node->item->pos.z - math_cos_angle16(p->rotation_y) * distance;
        return 0;
    }
    return 1;
}
void actor_play_pole_swing_animation(p, direction) Player_s48 *p;
int direction;
{
    if (!p->anchor)
        return;
    if (!item_check_player_interaction((void *)(p->anchor), 3, (void *)(p)))
        return;
    if (!item_style_anim_picks[p->anchor->style].paired) {
        switch (direction) {
        case 0:
        default:
            actor_set_animation_pair(p, -1, 2, 8, -1, 2, 8);
            break;
        case 1:
            actor_set_animation_pair(p, -1, 2, 9, -1, 2, 9);
            break;
        case 2:
            actor_set_animation_pair(p, -1, 2, 10, -1, 2, 10);
            break;
        case 3:
            actor_set_animation_pair(p, -1, 2, 11, -1, 2, 11);
            break;
        }
    } else {
        switch (direction) {
        case 0:
        default:
            actor_set_animation_pair(p, -1, 2, 45, -1, 2, 45);
            break;
        case 1:
            actor_set_animation_pair(p, -1, 2, 46, -1, 2, 46);
            break;
        case 2:
            actor_set_animation_pair(p, -1, 2, 47, -1, 2, 47);
            break;
        case 3:
            actor_set_animation_pair(p, -1, 2, 48, -1, 2, 48);
            break;
        }
    }
}
void actor_enter_pole_grab_action(Player_s48 *p, signed char alternate)
{
    p->action = 35;
    actor_release_held_item_flagged(p);
    p->mode = 0;
    p->b3724 = 0;
    if (p->anchor)
        if (item_check_player_interaction((void *)(p->anchor), 3, (void *)(p))) {
            if (!alternate)
                p->rotation_y = vec_heading_toward(&p->position, &p->anchor->pos);
            p->position.x = p->anchor->pos.x - math_sin_angle16(p->rotation_y) * 10.0f;
            p->position.z = p->anchor->pos.z - math_cos_angle16(p->rotation_y) * 10.0f;
        }
    p->velocity.x = p->velocity.z = p->velocity.y = p->accel.x = p->accel.z = p->accel.y = 0.0f;
    if (!alternate) {
        player_sfx_play(p->id, 14);
        player_voice_play((void *)(p), 0);
        actor_play_pole_swing_animation(p, 0);
        p->sub = 1;
        p->timer = 15;
    } else {
        actor_play_pole_swing_animation(p, 1);
    }
    p->models[0]->sz = p->models[0]->sw = p->models[1]->sz = p->models[1]->sw = 1.0f;
    p->models[0]->sx = p->models[1]->sx = p->models[0]->sy = p->models[1]->sy = 1.0f;
}
void actor_start_knockback_braking(p) KbActor_s48 *p;
{
    p->state3715 = 36;
    if (!collision_body_rising((void *)(p))) {
        if (p->action == 15)
            actor_set_animation_pair(p, -1, 3, 69, -1, 3, 69);
        else
            actor_set_animation_pair(p, -1, 3, 210, -1, 3, 210);
    } else {
        if (p->action == 15)
            actor_set_animation_pair(p, -1, 3, 71, -1, 3, 71);
        else
            actor_set_animation_pair(p, -1, 3, 212, -1, 3, 212);
        p->velocity.y /= 2.0f;
    }
    p->models[0]->blend9c = p->models[0]->blenda0 = p->models[1]->blend9c = p->models[1]->blenda0 =
        1.0f;
    p->models[0]->blend94 = p->models[1]->blend94 = p->models[0]->blend98 = p->models[1]->blend98 =
        1.0f;
    anim_channels_update_playback((void *)(p));
    if (p->previous_state != 36 && p->target)
        p->heading = vec_heading_toward(&p->position, &p->target->position);
    actor_add_score_meter(p->player, 1);
    p->velocity.x = -(math_sin_angle16(p->heading) * 10.0f);
    p->velocity.z = -(math_cos_angle16(p->heading) * 10.0f);
    p->acceleration.x = -p->velocity.x / 15.0f;
    p->acceleration.z = -p->velocity.z / 15.0f;
    p->velocity.y = p->acceleration.y = 0.0f;
    p->timer = 15;
    player_sfx_play(p->player, 68);
    if (((GamePlayer *)p->attached))
        particle_effect_spawn_by_kind((void *)(((GamePlayer *)p->attached)), (void *)(&p->position),
                                      4);
}
void actor_start_knockback_slide(p) KbActor_s48 *p;
{
    KbVec3_s48 v;
    p->state3715 = 37;
    switch (p->kind) {
    case 8:
        if (p->stance) {
            actor_set_animation_pair(p, p->player, 0, 42, p->player, 0, 42);
        } else {
            actor_set_animation_pair(p, p->player, 0, 16, p->player, 0, 16);
        }
        break;
    case 10:
        if (p->stance) {
            actor_set_animation_pair(p, p->player, 0, 36, p->player, 0, 36);
        } else {
            actor_set_animation_pair(p, p->player, 0, 16, p->player, 0, 16);
        }
        break;
    default:
        actor_set_animation_pair(p, p->player, 0, 16, p->player, 0, 16);
        break;
    }
    p->models[0]->blend9c = p->models[0]->blenda0 = p->models[1]->blend9c = p->models[1]->blenda0 =
        1.0f;
    p->models[0]->blend94 = p->models[1]->blend94 = p->models[0]->blend98 = p->models[1]->blend98 =
        1.0f;
    v.x = p->velocity.x;
    v.z = p->velocity.z;
    v.y = 0.0f;
    vector3_normalize_and_get_length((void *)(&v));
    p->velocity.x = v.x;
    p->velocity.z = v.z;
    p->acceleration.x = p->acceleration.y = p->acceleration.z = p->velocity.y = 0.0f;
    if (v.x == 0.0f)
        v.x = 0.000001f;
    p->heading = math_atan_angle16(-v.z / v.x);
    if (v.x < 0.0f)
        p->heading += 0x8000;
    p->heading = (unsigned short)(p->heading + 0x4000);
    player_sfx_play_footstep_variant(p->player, 1);
    if (rand() % 2)
        player_audio_play_ko_and_voice(p->player, 0);
}
void actor_enter_hazard_trap_action(Player_s48 *p, signed char variant)
{
    p->action = 38;
    p->velocity.x = p->velocity.z = p->velocity.y = p->accel.x = p->accel.z = p->accel.y = 0.0f;
    actor_release_held_item_flagged(p);
    switch (variant) {
    case 0:
        actor_set_animation_pair(p, -1, 2, 4, -1, 2, 4);
        player_sfx_play(p->id, 14);
        player_voice_play((void *)(p), 0);
        p->position.y += 1.0f;
        break;
    case 1:
        player_sfx_play(p->id, 14);
        actor_set_animation_pair(p, -1, 2, 5, -1, 2, 5);
        p->position.y += 1.0f;
        p->phase = 1;
        break;
    case 2:
        actor_set_animation_pair(p, -1, 2, 4, -1, 2, 4);
        player_sfx_play(p->id, 14);
        player_voice_play((void *)(p), 0);
        p->position.y = p->health_shown + 3.0f;
        break;
    }
    p->models[0]->sz = p->models[0]->sw = p->models[1]->sz = p->models[1]->sw = 1.0f;
    p->models[0]->sx = p->models[1]->sx = p->models[0]->sy = p->models[1]->sy = 1.0f;
}
void actor_start_backward_hop(p) HopActor_s48 *p;
{
    float floor;
    p->state3715 = 39;
    p->velocity.x = -(math_sin_angle16(p->heading) * 8.0f);
    p->velocity.z = -(math_cos_angle16(p->heading) * 8.0f);
    p->acceleration.x = p->acceleration.z = 0.0f;
    p->velocity.y = 40.0f;
    p->acceleration.y = -2.0f;
    player_audio_play_ko_and_voice(p->player, 0);
    actor_set_animation_pair(p, -1, 2, 7, -1, 2, 7);
    p->models[0]->blend9c = p->models[0]->blenda0 = p->models[1]->blend9c = p->models[1]->blenda0 =
        1.0f;
    p->models[0]->blend94 = p->models[1]->blend94 = p->models[0]->blend98 = p->models[1]->blend98 =
        1.0f;
    anim_channels_update_playback((void *)(p));
    if (item_query_ground_height((void *)(p), (void *)(&floor)))
        p->position.y = floor;
}
void actor_carried_drop_begin(Player_s48 *p, signed char variant)
{
    p->action = 40;
    actor_release_held_item_flagged(p);
    p->mode = 0;
    p->b3724 = 0;
    if (p->anchor) {
        if (item_check_player_interaction((void *)(p->anchor), 5, (void *)(p))) {
            p->position.x = p->anchor->pos.x;
            p->position.z = p->anchor->pos.z;
            p->position.y = p->anchor->pos.y - 200.0f;
            p->rotation_y = p->anchor->rotation_y;
        }
    }
    p->velocity.x =
        (p->velocity.z = (p->velocity.y = (p->accel.x = (p->accel.z = (p->accel.y = 0.0f)))));
    if (!variant) {
        actor_set_animation_pair(p, -1, 2, 4, -1, 2, 4);
        player_sfx_play(p->id, 14);
        player_voice_play((void *)(p), 0);
    } else {
        actor_set_animation_pair(p, -1, 2, 5, -1, 2, 5);
        p->sub = 1;
    }
    p->models[0]->sz = p->models[0]->sw = p->models[1]->sz = p->models[1]->sw = 1.0f;
    p->models[0]->sx = p->models[1]->sx = p->models[0]->sy = p->models[1]->sy = 1.0f;
}
void actor_form_pose_begin(p) Player_s48 *p;
{
    p->action = 41;
    if (p->form == 0)
        actor_set_animation_pair(p, -1, 4, 0x9c, -1, 4, 0x9c);
    else
        actor_set_animation_pair(p, -1, 4, 0x9d, -1, 4, 0x9d);
    p->velocity.x =
        (p->velocity.z = (p->velocity.y = (p->accel.x = (p->accel.z = (p->accel.y = 0.0f)))));
    p->timer = 0;
    p->t382e = 0;
    p->t3830 = 0;
    p->gauge0 = 10;
    p->gauge1 = 10;
}
void actor_turnaround_begin(p) Player_s48 *p;
{
    p->action = 44;
    p->rotation_y = (unsigned short)(p->facing + 0x8000);
    p->velocity.x =
        (p->velocity.z = (p->velocity.y = (p->accel.x = (p->accel.z = (p->accel.y = 0.0f)))));
    actor_set_animation_pair(p, -1, 2, 3, -1, 2, 3);
    p->models[0]->sz = (p->models[0]->sw = (p->models[1]->sz = (p->models[1]->sw = 1.0f)));
    p->models[0]->sx = (p->models[1]->sx = (p->models[0]->sy = (p->models[1]->sy = 1.0f)));
}
void actor_set_action(Player_s48 *p, signed char action, signed char arg)
{
    const char zero = 0;
    p->phase = (p->sub = (p->b23 = (p->b24 = (p->b25 = (p->state = zero)))));
    p->prev_action = p->action;
    if (action != 64)
        (*actor_action_handlers[action])(p, arg);
    else
        actor_return_to_neutral(p);
}
void actor_return_to_neutral(p) Player_s48 *p;
{
    register int mode;
    int query;
    p->phase = (p->sub = (p->b23 = (p->b24 = (p->b25 = (p->state = 0)))));
    p->b3742 = 0;
    p->scale.x = (p->scale.y = (p->scale.z = p->base_scale));
    p->b3733 = 0;
    p->health_shown = p->health_max;
    mode = p->mode;
    if ((mode == 3) || (mode == 5) || (mode == 6)) {
        if (!actor_held_item_can_continue((void *)(p)))
            p->mode = 0;
    }
    player_restore_display_state((void *)(p));
    if ((!game_state.demo) && (game_state.stage == 1)) {
        actor_set_action(p, 27, 0);
        return;
    }
    if ((!(p->health > 0.0f)) && (p->action == 34)) {
        actor_hit_apply_self_by_index((void *)(p), 8);
        return;
    }
    if ((query = actor_landing_check(p, 0, 0)) == 0)
        goto grounded;
    switch (query) {
    default:
        if (actor_stick_held(p)) {
            mode = p->mode;
            if ((mode == 3 && p->action == 7 && p->style == 11) || (mode == 3 && p->action == 6)) {
                actor_set_action(p, 1, 1);
                return;
            }
            break;
        }
        break;
    case 2:
        if (actor_stick_held(p)) {
            actor_set_action(p, 13, 0);
            p->models[0]->sz = p->models[0]->sw = p->models[1]->sz = p->models[1]->sw = 1.0f;
            {
                register Model_s48 *right;
                register Model_s48 *left;
                Model_s48 **base;
                base = p->models, left = base[0], right = base[1];
                left->sx = right->sx = left->sy = right->sy = 1.0f;
            }
            return;
        }
    }
    actor_set_action(p, 0, 0);
    return;
grounded:
    p->accel.x = p->accel.z = 0.0f;
    actor_set_action(p, 5, 7);
}
#undef game_state
#undef actor_action_handlers
