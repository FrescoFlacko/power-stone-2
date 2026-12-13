/* @unit 0c0379f4-0c0385e0 @fill 00 -extra=a=400 */
#include "ps2_math.h"
#include "ps2_actor.h"

typedef struct {
    int entry;
    unsigned char elapsed;
    unsigned char flags;
    unsigned char pad[2];
} AnimationKey;

typedef struct {
    short base;
    unsigned char flag;
    unsigned char pad;
} AnimEntry;

typedef struct {
    AnimEntry *entries;
    AnimationKey *keys;
    short *frames;
} AnimDef;

typedef struct {
    unsigned char pad0[0x68];
    short *keys[3];
    short base[2];
    short frame[2];
    unsigned char field_7c[2];
    signed char bank[2];
    unsigned char animation[2];
    unsigned char variant[2];
    unsigned char flags;
    unsigned char pad85[3];
    float vertical_scale;
    float elapsed;
    float speed;
    float remaining;
    float total_remaining;
    float field_9c;
    float field_a0;
    unsigned short event_base;
    unsigned char event_index;
    unsigned char pad_a7;
    float event_time;
} AnimChannel;

typedef struct {
    signed char field_0;
    unsigned char field_1;
    unsigned char field_2;
    unsigned char pad_3;
} AnimEvent;

typedef struct {
    unsigned short *event_offsets;
    AnimEvent *events;
} AnimAux;

typedef struct {
    signed char kind;
    signed char slot;
    unsigned char pad2[0x112];
    int channel_count;
    AnimChannel *channels[3];
    unsigned char pad124;
    signed char field_125;
    unsigned char pad126[0x0b];
    unsigned char field_131;
    unsigned char pad132[2];
    unsigned char field_134;
    unsigned char pad135;
    unsigned char field_136;
    unsigned char pad137[0x2dd];
    void *field_414;
} AnimObject;

typedef struct {
    unsigned char data[20];
} HitboxEntry;


extern HitboxEntry *anim_command_banks[25];
extern char player_table_character[];
#define player_table_character ((signed char *)player_table_character) /* this unit's view */
extern AnimDef *common_anim_bank;
extern unsigned int player_anim_banks[4];
#define player_anim_banks ((AnimDef **)player_anim_banks) /* this unit's view */
extern unsigned int player_anim_aux_banks[4];
extern unsigned int common_anim_aux_bank;

void anim_channel_advance_keyframe(AnimDef *definition, AnimChannel *channel, AnimationKey *key)
{
    channel->keys[2] = channel->keys[1];
    channel->keys[1] = channel->keys[0];
    channel->keys[0] = &definition->frames[key->entry * 3];
    channel->flags = key->flags;
    channel->remaining += (float)key->elapsed;
    channel->total_remaining = channel->remaining;
}

void anim_channel_apply_event(AnimObject *object, AnimChannel *channel, AnimEvent *ev)
{
    object->field_125 = ev->field_0;
    if (ev->field_1 != 0) {
        if (ev->field_1 == 0xff) {
            object->field_414 = 0;
            object->field_134 = 0;
        } else {
            if (object->kind == 0) {
                object->field_414 =
                    &anim_command_banks[player_table_character[object->slot * 0x3938]][ev->field_1];
            } else {
                object->field_414 = &anim_command_banks[24][ev->field_1];
            }
            object->field_136 = 0;
            object->field_131 = 0;
            object->field_134 = ev->field_1;
        }
    }
    channel->event_time = (float)ev->field_2;
}

void anim_channel_start_animation(AnimObject *object, int index, int bank, int animation,
                                  int variant)
{
    AnimChannel *channel = object->channels[index];
    AnimDef *definition;
    AnimAux *aux;

    if (bank < 0) {
        definition = common_anim_bank;
        aux = (AnimAux *)common_anim_aux_bank;
    } else {
        definition = player_anim_banks[bank];
        aux = (AnimAux *)player_anim_aux_banks[bank];
    }
    channel->bank[1] = channel->bank[0];
    channel->field_7c[1] = channel->field_7c[0];
    channel->animation[1] = channel->animation[0];
    channel->variant[1] = channel->variant[0];
    channel->base[1] = channel->base[0];
    channel->frame[1] = channel->frame[0];
    channel->bank[0] = bank;
    channel->animation[0] = animation;
    channel->variant[0] = variant;
    channel->field_7c[0] = definition->entries[animation * 256 + variant].flag;
    channel->base[0] = definition->entries[animation * 256 + variant].base;
    channel->frame[0] = 0;
    channel->remaining = 0.0f;
    channel->total_remaining = 0.0f;
    channel->field_a0 = 4.0f;
    channel->field_9c = 0.0f;
    channel->elapsed = 0.0f;
    channel->speed = 1.0f;
    channel->event_base = aux->event_offsets[animation * 256 + variant];
    channel->event_index = 0;
    anim_channel_apply_event(object, channel, &aux->events[channel->event_base]);
    anim_channel_advance_keyframe(definition, channel,
                                  &definition->keys[channel->base[0] + channel->frame[0]]);
    channel->frame[0]++;
}

int anim_channels_update_playback(AnimObject *object)
{
    int index;
    int flags = 0;
    int i;
    int frame;
    int idx;
    AnimationKey *keys;
    AnimChannel *channel;
    AnimDef *definition;
    AnimAux *aux;
    AnimationKey *next;
    AnimationKey *previous;
    float step;
    float left;

    for (index = 0; index < object->channel_count; index++) {
        channel = object->channels[index];
        if (channel->bank[0] < 0) {
            definition = common_anim_bank;
            aux = (AnimAux *)common_anim_aux_bank;
        } else {
            definition = player_anim_banks[channel->bank[0]];
            aux = (AnimAux *)player_anim_aux_banks[channel->bank[0]];
        }
        left = channel->speed;
        do {
            if (left > 1.0f) {
                step = 1.0f;
            } else {
                step = left;
            }
            left -= 1.0f;
            keys = definition->keys;
            idx = channel->base[0] + channel->frame[0];
            channel->elapsed += step;
            channel->remaining -= step;
            next = &keys[idx];
            previous = &keys[idx - 1];
            if (channel->remaining <= 0.0f) {
                if (next->flags & 128) {
                    channel->base[1] = channel->base[0];
                    channel->frame[1] = channel->frame[0];
                    channel->frame[0] = next->entry;
                    keys = definition->keys;
                    next = &keys[channel->base[0] + channel->frame[0]];
                    channel->elapsed = -channel->remaining;
                    anim_channel_advance_keyframe(definition, channel, next);
                    for (i = 0; i < channel->frame[0]; i++) {
                        channel->elapsed += (float)definition->keys[channel->base[0] + i].elapsed;
                    }
                    frame = (int)channel->elapsed;
                    channel->event_index = 0;
                    while (aux->events[channel->event_base + channel->event_index].field_2 + 1 <
                           frame) {
                        channel->event_index++;
                    }
                    channel->event_time =
                        (float)aux->events[channel->event_base + channel->event_index].field_2 +
                        1.0f;
                    channel->frame[0]++;
                    channel->flags |= 128;
                    flags |= 128;
                } else if (channel->frame[0] != 0 && (previous->flags & 64)) {
                    channel->base[1] = channel->base[0];
                    channel->frame[1] = channel->frame[0];
                    channel->keys[2] = channel->keys[1];
                    channel->keys[1] = channel->keys[0];
                    channel->remaining += step;
                    channel->elapsed -= step;
                    channel->flags |= 64;
                    flags |= 64;
                } else if (channel->frame[0] == 0 && (next->flags & 64)) {
                    anim_channel_advance_keyframe(definition, channel, next);
                    channel->base[1] = channel->base[0];
                    channel->frame[1] = channel->frame[0];
                    channel->remaining += step;
                    channel->elapsed -= step;
                    channel->flags |= 64;
                    flags |= 64;
                } else {
                    anim_channel_advance_keyframe(definition, channel, next);
                    channel->base[1] = channel->base[0];
                    channel->frame[1] = channel->frame[0];
                    channel->frame[0]++;
                    if (channel->flags & 64) {
                        channel->flags &= 191;
                    }
                }
            }
            if (channel->elapsed > channel->event_time) {
                channel->event_index++;
                anim_channel_apply_event(object, channel,
                                         &aux->events[channel->event_base + channel->event_index]);
            }
        } while (left > 0.0f);
    }
    return flags;
}

void anim_stream_read_euler_angles(int *rotation, short **stream)
{
    rotation[0] = (int)((float)*((*stream)++) * 65536.0f / 182.044449f / 360.0f) & 0xffff;
    rotation[1] = (int)((float)*((*stream)++) * 65536.0f / 182.044449f / 360.0f) & 0xffff;
    rotation[2] = (int)((float)*((*stream)++) * 65536.0f / 182.044449f / 360.0f) & 0xffff;
}

typedef Vec3i IVec3;

typedef struct {
    Vec3 position;
    IVec3 rotation;
    Vec3 scale;
    unsigned char pad24[0x64];
    float vertical_scale;
} AnimPose;

typedef struct {
    unsigned char pad0[2];
    signed char channel;
    unsigned char pad3[105];
    Vec3 position;
    IVec3 rotation;
    Vec3 scale;
} AnimNode;

typedef struct {
    unsigned char pad0[12];
    void *next;
    unsigned char pad10[176];
    int node_count;
    AnimNode *nodes[20];
    int channel_count;
    AnimChannel *channels[3];
} AnimPoseObject;

extern void vec3_angle16_shortest_delta(IVec3 *, const IVec3 *, const IVec3 *);
extern void vec3_int_add(IVec3 *, const IVec3 *, const IVec3 *);
extern void vector3_add(Vec3 *, const Vec3 *, const Vec3 *);

void anim_stream_read_position(Vec3 *position, short **stream)
{
    position->x = (float)*((*stream)++) / 16.0f;
    position->y = (float)*((*stream)++) / 16.0f;
    position->z = (float)*((*stream)++) / 16.0f;
}

void anim_stream_read_scale(Vec3 *scale, short **stream)
{
    scale->x = (float)*((*stream)++) / 1024.0f;
    scale->y = (float)*((*stream)++) / 1024.0f;
    scale->z = (float)*((*stream)++) / 1024.0f;
}

void anim_rotation_blend_delta(IVec3 *rotation, const IVec3 *first, const IVec3 *second,
                               float weight)
{
    vec3_angle16_shortest_delta(rotation, first, second);
    rotation->x = (int)((float)rotation->x * weight);
    rotation->y = (int)((float)rotation->y * weight);
    rotation->z = (int)((float)rotation->z * weight);
}

void anim_vec3_weighted_delta(int a4, int a5, int a6, float f4)
{
    *(float *)((a4 + 0x0)) = (((*(float *)((a6 + 0x0))) - (*(float *)((a5 + 0x0)))) * f4);
    *(float *)((a4 + 0x4)) = (((*(float *)((a6 + 0x4))) - (*(float *)((a5 + 0x4)))) * f4);
    *(float *)((a4 + 0x8)) = (((*(float *)((a6 + 0x8))) - (*(float *)((a5 + 0x8)))) * f4);
}

void anim_pose_blend_channels(AnimPoseObject *object)
{
    int index, child, i;
    AnimChannel *channel;
    AnimPose *pose;
    AnimDef *definition;
    AnimNode *node;
    AnimNode **list;
    short *previous, *current;
    float weight;
    Vec3 b, a;
    IVec3 d, c;

    for (index = 0; index < object->channel_count; index++) {
        channel = object->channels[index];
        pose = (AnimPose *)channel;
        if (channel->bank[0] < 0)
            definition = common_anim_bank;
        else
            definition = player_anim_banks[channel->bank[0]];

        if (!channel->field_7c[0]) {
            weight = channel->total_remaining;
            if (!(weight > 0.0f))
                weight = channel->speed;
            weight = (channel->total_remaining - channel->remaining) / weight;
            previous = channel->keys[0];
            previous += 3;
            current = channel->keys[1];
            current += 3;
            if (!index) {
                anim_stream_read_position(&b, &previous);
                anim_stream_read_position(&a, &current);
                b.y *= pose->vertical_scale;
                a.y *= pose->vertical_scale;
                anim_vec3_weighted_delta((int)&pose->position, (int)&a, (int)&b, weight);
                vector3_add(&pose->position, &pose->position, &a);
                anim_stream_read_euler_angles(&d.x, &previous);
                anim_stream_read_euler_angles(&c.x, &current);
                anim_rotation_blend_delta(&pose->rotation, &d, &c, weight);
                vec3_int_add(&pose->rotation, &pose->rotation, &c);
            } else {
                previous += 6;
                current += 6;
            }
            for (child = 0; child < object->node_count; child++) {
                if (index == object->nodes[child]->channel) {
                    anim_stream_read_euler_angles(&d.x, &previous);
                    anim_stream_read_euler_angles(&c.x, &current);
                    anim_rotation_blend_delta(&object->nodes[child]->rotation, &d, &c, weight);
                    vec3_int_add(&object->nodes[child]->rotation, &object->nodes[child]->rotation,
                                 &c);
                } else {
                    previous += 3;
                    current += 3;
                }
            }
        } else {
            weight = channel->total_remaining;
            if (!(weight > 0.0f))
                weight = channel->speed;
            weight = (channel->total_remaining - channel->remaining) / weight;
            previous = channel->keys[0];
            previous += 9;
            current = channel->keys[1];
            current += 9;
            anim_stream_read_position(&b, &previous);
            anim_stream_read_position(&a, &current);
            b.y *= pose->vertical_scale;
            a.y *= pose->vertical_scale;
            anim_vec3_weighted_delta((int)&pose->position, (int)&a, (int)&b, weight);
            vector3_add(&pose->position, &pose->position, &a);
            anim_stream_read_euler_angles(&d.x, &previous);
            anim_stream_read_euler_angles(&c.x, &current);
            anim_rotation_blend_delta(&pose->rotation, &d, &c, weight);
            vec3_int_add(&pose->rotation, &pose->rotation, &c);
            anim_stream_read_scale(&b, &previous);
            anim_stream_read_scale(&a, &current);
            anim_vec3_weighted_delta((int)&pose->scale, (int)&a, (int)&b, weight);
            vector3_add(&pose->scale, &pose->scale, &a);
            list = object->nodes;
            for (i = 0; i < object->node_count; i++) {
                node = *list;
                list++;
                anim_stream_read_position(&b, &previous);
                anim_stream_read_position(&a, &current);
                anim_vec3_weighted_delta((int)&node->position, (int)&a, (int)&b, weight);
                vector3_add(&node->position, &node->position, &a);
                anim_stream_read_euler_angles(&d.x, &previous);
                anim_stream_read_euler_angles(&c.x, &current);
                anim_rotation_blend_delta(&node->rotation, &d, &c, weight);
                vec3_int_add(&node->rotation, &node->rotation, &c);
                anim_stream_read_scale(&b, &previous);
                anim_stream_read_scale(&a, &current);
                anim_vec3_weighted_delta((int)&node->scale, (int)&a, (int)&b, weight);
                vector3_add(&node->scale, &node->scale, &a);
            }
        }
    }
}

typedef struct {
    unsigned char pad0[0x28];
    Vec3 position;
    int pad34;
    int heading;
    int pad3c;
    float scale;
    float vertical_scale;
    unsigned char pad48[0xd0];
    AnimChannel *channels[3];
} AnimActor;

extern void vector3_subtract(Vec3 *, Vec3 *, Vec3 *);
extern float math_sin_angle16(int);
extern float math_cos_angle16(int);
extern AnimPoseObject *object_list_heads[];
extern GamePlayer player_table[4];

void anim_apply_root_motion_delta(AnimActor *actor)
{
    AnimChannel *channel;
    short *stream;
    Vec3 a;
    Vec3 b;
    Vec3 delta;
    float weight;
    float s;
    float c;

    channel = actor->channels[0];
    weight = channel->total_remaining;
    if (!(weight > 0.0f))
        weight = channel->speed;
    weight = (channel->total_remaining - channel->remaining + channel->speed) / weight;
    stream = channel->keys[0];
    anim_stream_read_position(&a, &stream);
    stream = channel->keys[1];
    anim_stream_read_position(&b, &stream);
    anim_vec3_weighted_delta((int)&delta, (int)&b, (int)&a, weight);
    weight = channel->total_remaining;
    if (!(weight > 0.0f))
        weight = channel->speed;
    weight = (channel->total_remaining - channel->remaining) / weight;
    stream = channel->keys[0];
    anim_stream_read_position(&a, &stream);
    stream = channel->keys[1];
    anim_stream_read_position(&b, &stream);
    anim_vec3_weighted_delta((int)&a, (int)&b, (int)&a, weight);
    vector3_subtract(&a, &delta, &a);
    s = math_sin_angle16(actor->heading) * actor->scale;
    c = math_cos_angle16(actor->heading) * actor->scale;
    actor->position.x += a.x * c + a.z * s;
    actor->position.y += a.y;
    actor->position.z += -(a.x * s) + a.z * c;
}

float anim_sample_channel0_root_height(AnimActor *actor)
{
    AnimChannel *channel;
    short *stream;
    Vec3 v;

    channel = actor->channels[0];
    stream = channel->keys[0];
    stream += 6;
    anim_stream_read_position(&v, &stream);
    v.y *= channel->vertical_scale * actor->vertical_scale;
    return v.y;
}

float anim_channel_sum_keyframe_time(AnimObject *object, int index)
{
    AnimChannel *channel;
    AnimDef *definition;
    AnimationKey *key;
    float total;
    int i;

    channel = object->channels[index];
    total = 0.0f;
    if (channel->bank[0] < 0)
        definition = common_anim_bank;
    else
        definition = player_anim_banks[channel->bank[0]];
    i = 0;
    do {
        key = &definition->keys[channel->base[0] + channel->frame[0] + i];
        total += (float)key->elapsed;
        i++;
    } while (channel->frame[0] != 0 && (key->flags & 0x40));
    return total;
}

void anim_blend_object_list_poses(int list)
{
    AnimPoseObject *object;

    for (object = object_list_heads[list]; object; object = object->next)
        anim_pose_blend_channels(object);
}

void anim_blend_active_player_poses(void)
{
    int i;

    for (i = 0; i < 4; i++) {
        if (player_table[i].present)
            anim_pose_blend_channels((AnimPoseObject *)&player_table[i]);
    }
}

void anim_relocate_triple_offsets(int a4)
{
    *(unsigned int *)((a4 + 0x0)) = ((*(int *)((a4 + 0x0))) + a4);
    *(unsigned int *)((a4 + 0x4)) = ((*(int *)((a4 + 0x4))) + a4);
    *(unsigned int *)((a4 + 0x8)) = ((*(int *)((a4 + 0x8))) + a4);
}

void anim_relocate_pair_offsets(int a4)
{
    *(unsigned int *)((a4 + 0x0)) = ((*(int *)((a4 + 0x0))) + a4 + 8);
    *(unsigned int *)((a4 + 0x4)) = ((*(int *)((a4 + 0x4))) + a4 + 8);
}
