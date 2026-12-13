/* @unit 0c0baec4-0c0bb15c */
#include "ps2_render.h"
extern void actor_set_animation_pair(char *, int, int, int, int, int, int);
extern unsigned char anim_channels_update_playback(char *);
extern void matrix_extract_translation_vec3(char *, char *);
extern void vec3_transform_point_with_matrix(char *, char *);
extern void actor_spawn_heavy_landing_effect(char *);
extern void player_env_cue_play_bank0(int, int);
extern void camera_slot_start_shake(int, int, int, int, int, int);
extern void actor_return_to_neutral(char *);

typedef ModelBlend Animation;

typedef struct {
    char pad[40];
    char matrix[64];
} Anchor;
typedef struct AttachmentActor AttachmentActor;
struct AttachmentActor {
    signed char kind, player;
    char reserved2[18];
    signed char state, substate;
    char reserved22[18];
    float x, y, z;
    int reserved52, rotation;
    char reserved60[104];
    char *attachment;
    char reserved168[60];
    Anchor *anchor;
    char reserved232[48];
    Animation *models[2];
    char reserved288[0x135 - 0x120];
    signed char sound;
    char reserved310[42];
    float ground;
    char reserved356[0x3728 - 0x164];
    signed char turn_flag;
    char reserved3729[2];
    signed char attached;
    char reserved372c[0x3770 - 0x372c];
    AttachmentActor *target;
    char reserved3774[0x37e8 - 0x3774];
    float speed_x, speed_y, speed_z;
    char reserved37f4[0x3858 - 0x37f4];
    int roll, yaw, pitch;
};


/* Animate an attached actor, follow its parent, and release with effects. */
void actor_attachment_followup_tick(AttachmentActor *obj)
{
    if (obj->target->state == 2) {
        switch (obj->substate) {
        case 0:
            if ((int)obj->target->models[0]->frame >= 10) {
                actor_set_animation_pair((char *)obj, -1, 4, 93, -1, 4, 93);
                obj->models[0]->blend9c = obj->models[0]->blenda0 = obj->models[1]->blend9c =
                    obj->models[1]->blenda0 = 1.0f;
                obj->models[0]->blend94 = obj->models[1]->blend94 = obj->models[0]->blend98 =
                    obj->models[1]->blend98 = 1.0f;
                ++obj->substate;
            }
            break;
        case 1:
            obj->attached = 1;
            obj->attachment = obj->target->anchor->matrix;
            obj->speed_x = 22.0f;
            obj->speed_y = -10.0f;
            obj->speed_z = 0.0f;
            obj->roll = 0xc00;
            obj->yaw = 0x4000;
            obj->pitch = 0x4000;
            if (obj->ground)
                anim_channels_update_playback((char *)obj);
            obj->x = obj->target->x;
            obj->y = obj->target->y;
            obj->z = obj->target->z;
            obj->rotation = obj->target->rotation;
            break;
        case 2: {
            obj->attachment = obj->target->anchor->matrix;
            matrix_extract_translation_vec3(obj->attachment, (char *)&obj->x);
            vec3_transform_point_with_matrix((char *)&obj->speed_x, obj->attachment);
            obj->x += obj->speed_x;
            obj->y += obj->speed_y;
            obj->z += obj->speed_z;
            obj->attachment = 0;
            actor_spawn_heavy_landing_effect((char *)obj);
            player_env_cue_play_bank0(obj->player, obj->sound);
            camera_slot_start_shake(3, 1, 20, 10, 20, 0);
            return;
        }
        }
    } else {
        actor_return_to_neutral((char *)obj);
        return;
    }
    obj->target->target = obj;
}

void actor_attachment_turn_dispatch(AttachmentActor *actor)
{
    switch (actor->turn_flag) {
    case 0:
    default:
        actor_attachment_followup_tick(actor);
        break;
    }
}

void actor_attachment_animation_finish(AttachmentActor *obj)
{
    switch (obj->substate) {
    case 0:
        actor_set_animation_pair((char *)obj, obj->player, 6, 0, obj->player, 6, 0);
        obj->models[0]->blend9c = obj->models[0]->blenda0 = obj->models[1]->blend9c =
            obj->models[1]->blenda0 = 1.0f;
        obj->models[0]->blend94 = obj->models[1]->blend94 = obj->models[0]->blend98 =
            obj->models[1]->blend98 = 1.0f;
        ++obj->substate;
        break;
    case 1:
        if (anim_channels_update_playback((char *)obj))
            actor_return_to_neutral((char *)obj);
        break;
    }
}
