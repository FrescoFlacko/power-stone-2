/* @unit 0c0c3ed4-0c0c43c0 @fill 00 -extra=a=400 */
#include "ps2_item_tables.h"
#include "ps2_math.h"
#include "ps2_item.h"
#include "ps2_main_state.h"
#include "ps2_actor.h"
extern float stage_fall_out_y;

void matrix_extract_translation_vec3(void *, Vec3 *);
void item_enter_state(void *, int, int);
extern int item_held_equip_spawn(int id, int a);
typedef struct {
    char pad[40];
    Vec3 center;
    char pad34[0x68 - 52];
    Vec3 *pivot;
    Vec3 position;
    int pitch, yaw, roll;
    Vec3 scale;
} AttachedModel;
typedef struct {
    signed char state, owner, variant;
    char pad[193];
    AttachedModel *parts[16];
} ModelObject;

typedef struct {
    ModelObject model;
    char reserved[0x3938 - sizeof(ModelObject)];
} PlayerObject;
typedef struct {
    signed char kind;
    char reserved[3];
    unsigned int value;
} ItemSlot;
typedef struct {
    char reserved[0x386c];
    ItemSlot slots[4];
} ItemSlots;
typedef ItemInfo ItemKind;
extern GamePlayer player_table[];
#define player_table ((PlayerObject *)player_table) /* this unit's view */
extern const ItemAttachmentPreset item_attachment_presets[];
extern const ItemKind item_definitions[];

#define ATTACH(o, slot, a, player)                                           \
    do {                                                                     \
        (o)->parts[slot]->position.x = (a)->position.x;                      \
        (o)->parts[slot]->position.y = (a)->position.y;                      \
        (o)->parts[slot]->position.z = (a)->position.z;                      \
        (o)->parts[slot]->pitch = (a)->pitch;                                \
        (o)->parts[slot]->yaw = (a)->yaw;                                    \
        (o)->parts[slot]->roll = (a)->roll;                                  \
        (o)->parts[slot]->scale.x = (a)->scale.x;                            \
        (o)->parts[slot]->scale.y = (a)->scale.y;                            \
        (o)->parts[slot]->scale.z = (a)->scale.z;                            \
        (o)->parts[slot]->pivot = &(player)->model.parts[(a)->part]->center; \
    } while (0)
void item_attach_owner_parts(ModelObject *p, int owner, int index);

int item_check_floor_threshold(ObjectHead *object)
{
    Vec3 position;
    position = object->position;
    if (object->attachment)
        matrix_extract_translation_vec3(object->attachment, &position);
    if (position.y < stage_fall_out_y) {
        item_enter_state(object, 11, 0);
        return 1;
    }
    return 0;
}

void item_attach_owner_parts(ModelObject *p, int owner, int index)
{
    const ItemAttachment *part;

    int k = item_attachment_presets[index].kind;
    switch (k) {
    case 0:
    case 1:
        part = item_attachment_presets[index].variants + player_table[owner].model.variant;
        ATTACH(p, 0, part, (&player_table[owner]));
        break;
    case 2:
    case 3:
        part = item_attachment_presets[index].variants + (player_table[owner].model.variant << 1);
        ATTACH(p, 0, part, (&player_table[owner]));
        part = item_attachment_presets[index].variants + (player_table[owner].model.variant << 1);
        do {
            p->parts[1]->position.x = (++part)->position.x;
            p->parts[1]->position.y = part->position.y;
            p->parts[1]->position.z = part->position.z;
            p->parts[1]->pitch = part->pitch;
            p->parts[1]->yaw = part->yaw;
            p->parts[1]->roll = part->roll;
            p->parts[1]->scale.x = part->scale.x;
            p->parts[1]->scale.y = part->scale.y;
            p->parts[1]->scale.z = part->scale.z;
            p->parts[1]->pivot = &player_table[owner].model.parts[part->part]->center;
        } while (0);
        break;
    }
}

void item_slot_dispatch_or_clear(ItemSlots *object, int index, int arg)
{
    if (item_definitions[object->slots[index].kind].kind == 2) {
        item_held_equip_spawn(object->slots[index].kind, arg);
    } else {
        object->slots[index].kind = 0;
        object->slots[index].value = 0;
    }
}
int rand(void);
void item_refresh_player_slots(int player)
{
    ItemSlots *slots = (ItemSlots *)&player_table[player];
    item_slot_dispatch_or_clear(slots, 0, player);
    item_slot_dispatch_or_clear(slots, 1, player);
    item_slot_dispatch_or_clear(slots, 2, player);
    item_slot_dispatch_or_clear(slots, 3, player);
}

typedef struct {
    signed char owner_pad, owner;
    char unused[0x3714 - 2];
    signed char active;
    char unused2[0x3720 - 0x3715];
    signed char disabled;
    char unused3[0x386c - 0x3721];
    ItemSlot slots[4];
} LoadoutPlayer;


extern GameState game_state;
extern signed char data_0c5429cb;
extern const signed char equipment_slot_item_choices[4][8];

void item_apply_saved_loadouts(void)
{
    PlayerObject *cursor, *end, *initial;
    LoadoutPlayer *player;
    ItemSlot *slots;
    GameState *settings;
    int slot, group, member;
    signed char item;
    const signed char *entry;
    int off;

    if (!data_0c5429cb)
        return;
    initial = player_table;
    cursor = initial;
    settings = &game_state;
    end = initial + 4;
    if (0U)
        game_state.selection[0][0] = 0;
    (void)&end;
    if (0U)
        player->slots[0].kind = settings->selection[0][0];
    do {
        player = (LoadoutPlayer *)cursor;
        slots = player->slots;
        slots[0].kind = slots[1].kind = slots[2].kind = slots[3].kind = 0;
        if (player->active && !player->disabled) {
            slot = 0;
            do {
                if (settings->selection[player->owner][slot]) {
                    if (item_definitions[settings->selection[player->owner][slot]].kind == 2) {
                        item = settings->selection[player->owner][slot];
                        group = 0;
                        do {
                            while (0U)
                                player->owner = 0;
                            if (0U)
                                player->slots[0].kind = group + slot;
                            member = 0;
                            off = group * (int)sizeof(ItemSlot);
                            entry = (const signed char *)equipment_slot_item_choices + off;
                            for (; member < 8; ++entry) {
                                if (0U)
                                    item = *entry + member + (int)entry;
                                if ((unsigned char)*entry == (unsigned char)item)
                                    ((ItemSlot *)((char *)player->slots + off))->kind = item;
                                ++member;
                            }
                        } while (++group < 4);
                    }
                }
            } while (++slot < 4);
            item_refresh_player_slots(player->owner);
        }
    } while (++cursor < end);
}

extern unsigned int game_frame_counter;
extern signed char item_variant_loadout_kinds[];

void item_assign_variant_loadout(LoadoutPlayer *player)
{
    switch (game_frame_counter % 5) {
    case 0:
        player->slots[0].kind = 89;
        player->slots[1].kind = 90;
        player->slots[2].kind = 91;
        player->slots[3].kind = 92;
        break;
    case 1:
        player->slots[0].kind = 93;
        player->slots[1].kind = 94;
        player->slots[2].kind = 95;
        player->slots[3].kind = 110;
        break;
    case 2:
    case 3:
    case 4: {
        const signed char *choices;
        player->slots[0].kind = (choices = item_variant_loadout_kinds)[rand() % 6];
        player->slots[1].kind = (choices + (rand() % 4))[6];
        player->slots[2].kind = (choices + (rand() % 4))[12];
        choices += rand() % 4;
        player->slots[3].kind = choices[18];
        break;
    }
    }
    item_refresh_player_slots(player->owner);
}
