/* @unit 0c0c3a60-0c0c3ed4 @fill 00 -extra=a=400 */
#include "ps2_math.h"
#include "ps2_render.h"
#include "ps2_item.h"
#include "ps2_actor.h"

void matrix_extract_translation_vec3(int, void *);
void item_enter_state(int, int, int);
typedef Vec3 VecCopy;
extern GamePlayer player_table[];
#define player_table ((char *)player_table) /* this unit's view */
#define copy12(dst, src) (*(VecCopy *)(dst) = *(const VecCopy *)(src))
void item_apply_anchor_preset(int a4, int a5);
void item_attach_main_hand_pose(int a4);
void item_update_owner_attachment(void *p);
int item_check_floor_drop(int a4);

extern const char item_anchor_presets[];
void item_apply_anchor_preset(int a4, int a5)
{
    typedef struct {
        signed char anchor;
        char pad[3];
        float x, y, z;
        int pitch, yaw, roll;
    } ItemAnchor;
    char *owner =
        (char *)((unsigned int)player_table + (short)*(signed char *)(a4 + 1) * (short)0x3938);
    const ItemAnchor *anchor = &((const ItemAnchor *)item_anchor_presets)[a5];
    *(float *)(a4 + 40) = anchor->x;
    *(float *)(a4 + 44) = anchor->y;
    *(float *)(a4 + 48) = anchor->z;
    *(int *)(a4 + 52) = anchor->pitch;
    *(int *)(a4 + 56) = anchor->yaw;
    *(int *)(a4 + 60) = anchor->roll;
    *(char **)(a4 + 164) = ((char **)(owner + 196))[anchor->anchor] + 40;
}

typedef ModelPart MPart;
void item_attach_main_hand_pose(int a4)
{
    struct {
        char pad_0[1];
        signed char field_1;
        char pad_2[38];
        float field_28;
        float field_2c;
        float field_30;
        unsigned int field_34;
        unsigned int field_38;
        unsigned int field_3c;
        char pad_40[100];
        unsigned int field_a4;
    } *fields = (void *)a4;
    char *owner = player_table + (short)0x3938 * fields->field_1;
    fields->field_28 = (1.0f + 1.0f);
    fields->field_2c = -22.0f;
    fields->field_30 = 17.0f;
    fields->field_34 = 0x4600;
    fields->field_38 = 0x0;
    fields->field_3c = 0x2100;
    fields->field_a4 = (unsigned int)&(*(MPart **)(owner + 0xf4))->transform[0];
}

typedef struct {
    signed char active;
    char pad1[103];
    int parent_position;
    VecCopy offset;
    int pitch, yaw, roll;
} ItemPart;
typedef struct {
    char pad0;
    signed char owner;
    char pad2[38];
    VecCopy offset;
    int pitch, yaw, roll;
    char pad64[100];
    int parent_position;
    char pad168[28];
    ItemPart *part[2];
    char pad204[848];
    unsigned char kind;
    signed char variant;
    char pad1054[6];
    signed char form;
} Item;
typedef ItemInfo ItemConfig;
extern const VecCopy item_owner_attach_base_position;
extern const Vec3i item_owner_attach_base_rotation;
extern signed char item_style_anchor_presets[][10];
extern ItemConfig item_definitions[];
extern char player_table_positions[];
#define PLAYERBYTE(o, n) (*(signed char *)((o) + (n)))
#define PLAYERPTR(o, n) (*(int *)((o) + (n)))
#define ANIM(o) (*(unsigned short *)((o) + 0x3818))
#define CONFIG(p) (&item_definitions[(p)->kind])

typedef ModelBlend Animation;
typedef struct {
    char pad0[244];
    MPart *main_model;
    char pad248[8];
    MPart *right_model;
    char pad260[8];
    MPart *left_model;
    char pad272[8];
    Animation *animation;
    char pad284[13817];
    signed char action;
    char pad14102[61];
    signed char animation_override;
    char pad14164[196];
    unsigned short motion;
} PlayerState;

void item_update_owner_attachment(void *arg)
{
    Item *p = arg;
    PlayerState *owner = (PlayerState *)(player_table + (short)14648 * p->owner);
    VecCopy base_position;
    Vec3i base_rotation;
    ItemPart *part;
    VecCopy *base_position_cursor = &base_position;
    const ItemConfig *config;
    int anim;

    *base_position_cursor = item_owner_attach_base_position;
    base_rotation = item_owner_attach_base_rotation;
    switch ((config = item_definitions, p->kind)) {
    case 195:
        item_apply_anchor_preset((int)p, item_style_anchor_presets[p->form][0]);
        return;
    case 71:
        part = p->part[0];
        part->active = 1;
        part->offset.x = 0.0f;
        part->offset.y = -9.0f;
        part->offset.z = 10.0f;
        part->pitch = 0x800;
        part->roll = 0;
        part->yaw = 0;
        part->parent_position = (int)&owner->right_model->transform[0];
        part = p->part[1];
        part->active = 1;
        part->offset.x = 0.0f;
        part->offset.y = -9.0f;
        part->offset.z = 10.0f;
        part->pitch = 0x800;
        part->roll = 0;
        part->yaw = 0;
        part->parent_position = (int)&owner->left_model->transform[0];
        p->offset = *(VecCopy *)(player_table_positions + (short)14648 * p->owner);
        p->pitch = p->yaw = p->roll = 0;
        if (0U)
            part->offset.z = 10.0f;
        return;
    case 63:
        if (owner->action == 36) {
            p->offset.x = -2.0f;
            p->offset.y = -22.0f;
            p->offset.z = 0.0f;
            p->pitch = 0x4000;
            p->yaw = 0xc000;
            p->roll = 0;
            p->parent_position = (int)&owner->main_model->transform[0];
            return;
        }
        if (owner->animation_override == -1) {
            anim = owner->motion;
            if (anim == 0 || anim == 897) {
                p->offset.x = -20.0f;
                p->offset.y = -2.0f;
                p->offset.z = -2.0f;
                p->pitch = 0xce00;
                p->yaw = 0xa200;
                p->roll = 0x3100;
                goto parent;
            }
        }
        break;
    case 37:
        if (owner->animation_override == -1) {
            anim = owner->motion;
            if (anim == 537 || (anim == 833 ? 1 : 0) || anim == 834 || anim == 835) {
                p->offset.x = 17.0f;
                p->offset.y = -22.0f;
                p->offset.z = 0.0f;
                p->pitch = 0x4000;
                p->yaw = 0x4000;
                p->roll = 0;
                goto parent;
            }
        }
        break;
    case 67:
        if (owner->animation_override == -1 && owner->motion == 942) {
            Animation *animation;
            float frame;
            (void)&animation;
            frame = (animation = owner->animation)->frame;
            if (!(frame < 6.0f) && frame < 40.0f)
                goto hand_anchor;
        }
        if (owner->animation_override == -1 && owner->motion == 943) {
            Animation *animation;
            float frame;
            (void)&animation;
            frame = (animation = owner->animation)->frame;
            if (!(frame < 6.0f) && frame < 39.0f) {
            hand_anchor:
                item_attach_main_hand_pose((int)p);
                return;
            }
        }
        break;
    }
    p->offset.x = config[p->kind].offset.x;
    p->offset.y = config[p->kind].offset.y;
    p->offset.z = config[p->kind].offset.z;
    p->pitch = config[p->kind].rotation.x;
    p->yaw = config[p->kind].rotation.y;
    p->roll = config[p->kind].rotation.z;
parent:
    p->parent_position =
        (int)&((MPart **)((char *)owner + 0xc4))[config[p->kind].anchor]->transform[0];
    part = p->part[0];
    part->offset = *base_position_cursor;
    *(Vec3i *)&part->pitch = base_rotation;
}

extern signed char stage_layout_switching[];
int item_check_floor_drop(int a4)
{
    int kind;
    VecCopy position;
    if (*(signed char *)0xC542237 != 1) {
        kind = *(signed char *)(a4 + 0x41d);
        if (kind == 4 || kind == 5)
            goto cannot_take;
    }
    position = *(VecCopy *)(a4 + 0x28);
    if (*(int *)(a4 + 0xa4) != 0)
        matrix_extract_translation_vec3(((int *)(a4))[41], &position);
    if (!(position.y < *(float *)0xC541098)) {
        if (*(signed char *)(a4 + 0x41d) == 11)
            goto cannot_take;
        if (stage_layout_switching[0] == 0)
            goto cannot_take;
        if (0U)
            goto cannot_take;
    }
    item_enter_state(a4, 11, 0);
    return 1;
cannot_take:
    return 0;
}
