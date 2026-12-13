/* @unit 0c14f2ec-0c14f6a0 @fill 00 */
#include "ps2_math.h"
#include "ps2_actor.h"
#define B(p, o) (*(signed char *)((char *)(p) + (o)))
#define F(p, o) (*(float *)((char *)(p) + (o)))
#define P(p, o) (*(char **)((char *)(p) + (o)))
extern GamePlayer player_table[];
#define player_table ((char *)player_table) /* this unit's view */
extern unsigned int game_frame_counter;
#define PLAYER(n) (&player_table[(short)14648 * (signed char)(n)])
typedef Vec3 Vector;
extern void matrix_extract_translation_vec3(void *, void *);
extern void vec3_transform_point_with_matrix(Vector *, void *);
extern void object_destroy_and_unlink(char *);
typedef struct Marker {
    signed char active, id;
    char pad2[2];
    void (*tick)(struct Marker *);
    char pad8[12];
    signed char phase;
    char pad21[19];
    Vector position;
    char pad52[12];
    Vector scale;
    char pad76[88];
    void *transform;
    signed char visible, kind;
    char pad170[2];
    short mask;
    char pad174[22];
    void *first_part;
} Marker;
void effect_target_marker_tick(Marker *obj)
{
    Marker *target;
    Marker *player;
    register char *bank;
    int slot;
    float scale;
    Vector position;
    Vector offset;
    switch (obj->phase) {
    case 0:
        obj->visible = 0;
        bank = player_table;
        player = (Marker *)&bank[(short)14648 * obj->id];
        if (!F(player, 352) || !B(player, 14100))
            return;
        player = (Marker *)&bank[(short)14648 * obj->id];
        if (!(target = (Marker *)P(player, 14184)))
            return;
        if (player->phase)
            return;
        if (B(target, 1053) != 2)
            return;
        slot = game_frame_counter % 40 / 10;
        switch (*(unsigned char *)((char *)target + 1052)) {
        case 202:
            obj->visible = 1;
            obj->position.x = target->position.x;
            obj->position.y = target->position.y + (float)((obj->id + slot) % 4) * 0.1f + -140.0f;
            obj->position.z = target->position.z;
            break;
        case 205:
            obj->visible = 1;
            obj->position.x = target->position.x;
            obj->position.y = target->position.y + (float)((obj->id + slot) % 4) * 0.1f + 10.0f;
            obj->position.z = target->position.z;
            break;
        case 196:
            obj->visible = 1;
            position = target->position;
            if (target->transform) {
                matrix_extract_translation_vec3(target->transform, &position);
                offset = target->position;
                vec3_transform_point_with_matrix(&offset, target->transform);
                position.x += offset.x;
                position.y += offset.y;
                position.z += offset.z;
            }
            obj->position.x = position.x;
            obj->position.y = position.y + (float)((obj->id + slot) % 4) * 0.1f + 10.0f;
            obj->position.z = position.z;
            break;
        case 203:
            if (B(&bank[(short)14648 * obj->id], 14101) != 40) {
                obj->visible = 1;
                obj->position.x = target->position.x;
                obj->position.y =
                    target->position.y + (float)((obj->id + slot) % 4) * 0.1f + -20.0f;
                obj->position.z = target->position.z;
            }
            break;
        default:
            obj->visible = 1;
            obj->position.x = target->position.x;
            obj->position.y = F(target, 360) + (float)((obj->id + slot) % 4) * 0.1f + 10.0f;
            obj->position.z = target->position.z;
            break;
        }
        if (*(unsigned char *)((char *)target + 1052) == 196 && B(target, 3) == 3) {
            scale = 5.0f;
            obj->scale.x = scale;
            obj->scale.y = scale;
            obj->scale.z = scale;
            obj->position.y -= 80.0f;
        } else {
            scale = 1.0f + 1.0f;
            obj->scale.x = scale;
            obj->scale.y = scale;
            obj->scale.z = scale;
        }
        break;
    case 1:
        object_destroy_and_unlink((char *)obj);
        break;
    }
}

extern int model_bank_get_part_count(int, int);
extern int model_bank_bind_single_part(void *, int, int, int);
extern void *object_create_with_initializer(int, int, int);
extern int effect_model_bank;
extern signed char effect_target_marker_frames[];
void effect_target_marker_spawn(signed char index)
{
    Marker *marker;
    char *player;
    signed char id = index;
    register int status;
    (void)&id;
    status = model_bank_get_part_count(1, effect_model_bank);
    if (status < 0)
        return;
    if ((marker = object_create_with_initializer(5, 0, 1)) == 0)
        return;
    {
        int resource = effect_model_bank;
        player = player_table + (short)14648 * id;
        model_bank_bind_single_part(marker->first_part,
                                    effect_target_marker_frames[*(signed char *)(player + 14105)],
                                    1, resource);
    }
    marker->id = id;
    marker->tick = effect_target_marker_tick;
    marker->mask = 31;
    marker->kind = 33;
    marker->scale.x = marker->scale.y = marker->scale.z = 1.0f + 1.0f;
    marker->position.x = *(float *)(player + 40);
    marker->position.y = *(float *)(player + 44);
    marker->position.z = *(float *)(player + 48);
    marker->visible = 0;
}
