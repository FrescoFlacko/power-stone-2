/* @unit 0c12db58-0c12df3c @fill 00 -extra=a=400 */
#include "ps2_math.h"
extern char effect_pose_attachment_parts[];
#define B(p, o) (*(signed char *)((char *)(p) + (o)))
#define W(p, o) (*(short *)((char *)(p) + (o)))
#define L(p, o) (*(int *)((char *)(p) + (o)))
#define P(p, o) (*(char **)((char *)(p) + (o)))
typedef struct Attachment Attachment;
typedef struct {
    signed char active;
    char pad1[5];
    short mask;
    char pad8[12];
    float opacity;
    Vec3 channels;
} AttachmentModel;
typedef struct {
    AttachmentModel *first, *second;
} ModelPair;
struct Attachment {
    signed char active, id;
    char pad2[2];
    void (*update)(Attachment *);
    char pad8[8];
    Attachment *owner;
    signed char phase, variant;
    char pad22[6];
    short timer, frame;
    char pad32[8];
    Vec3 position;
    int pitch, yaw, roll;
    Vec3 scale;
    char pad76[88];
    Vec3 *anchor;
    signed char visible, priority;
    char pad170[2];
    short mask;
    char pad174[22];
    ModelPair models;
    char pad204[0x3715 - 204];
    signed char pose;
};
extern void object_destroy_and_unlink(char *);
extern void *object_create_with_initializer(int, int, int);
extern int model_bank_bind_single_part(char *, int, int, int);
extern char actor_update_animation_flags(void *);

void effect_tick_pose_attachment(Attachment *p);

void effect_spawn_pose_attachment(char *parent, signed char kind)
{
    typedef struct {
        int type, model;
        short mask;
    } PartEntry;
    enum {
        PARTS_OFFSET = 0xC4
    };
    typedef struct {
        signed char active, id;
        char pad[PARTS_OFFSET - 2];
        char *part[16];
    } VisualParts;
    extern int player_effect_model_banks[];
    char *p, *q;
    PartEntry *table;
    unsigned int i;
    int offset;
    if ((p = object_create_with_initializer(5, 0, 2)) == 0)
        return;
    /* Start the byte cursor at the first part in the model area. */
    offset = (table = (PartEntry *)effect_pose_attachment_parts, i = 0,
              (char *)((VisualParts *)p)->part - (p + PARTS_OFFSET));
    do {
        q = *(char **)((char *)((VisualParts *)p)->part + offset);
        model_bank_bind_single_part(q, table->type, table->model,
                                    player_effect_model_banks[((VisualParts *)parent)->id]);
        ++i;
        W(q, 6) = table->mask;
        ++table;
        offset = offset + 4;
    } while (i < 2);
    B(p, 168) = 1;
    W(p, 172) = 31;
    B(p, 169) = 33;
    L(p, 4) = (int)effect_tick_pose_attachment;
    ((VisualParts *)p)->id = ((VisualParts *)parent)->id;
    P(p, 16) = parent;
    ((Attachment *)p)->position.x = ((Attachment *)p)->position.y = ((Attachment *)p)->position.z =
        0.0f;
    ((Attachment *)p)->yaw = ((Attachment *)p)->roll = 0;
    switch (kind) {
    case 0:
        ((Attachment *)p)->scale.x = ((Attachment *)p)->scale.y = ((Attachment *)p)->scale.z = 0.7f;
        {
            ((Attachment *)p)->anchor = &((Attachment *)P(parent, 228))->position;
        }
        ((Attachment *)p)->pitch += 16384;
        ((Attachment *)p)->position.x -= 10.0f;
        break;
    case 1:
        ((Attachment *)p)->scale.x = ((Attachment *)p)->scale.y = ((Attachment *)p)->scale.z = 0.0f;
        {
            ((Attachment *)p)->anchor = &((Attachment *)P(parent, 244))->position;
        }
        ((Attachment *)p)->pitch += 16384;
        ((Attachment *)p)->position.x += 0.0f;
        break;
    case 2:
        ((Attachment *)p)->scale.x = ((Attachment *)p)->scale.y = ((Attachment *)p)->scale.z = 0.0f;
        {
            ((Attachment *)p)->anchor = &((Attachment *)P(parent, 204))->position;
        }
        ((Attachment *)p)->pitch -= 16384;
        ((Attachment *)p)->yaw += 16384;
        ((Attachment *)p)->position.z += 20.0f;
        break;
    }
    ((Attachment *)p)->models.first->opacity = 0.0f;
    q = (char *)((Attachment *)p)->models.second;
    ((AttachmentModel *)q)->channels.x = ((AttachmentModel *)q)->channels.y =
        ((AttachmentModel *)q)->channels.z = 0.0f;
    ((Attachment *)p)->phase = 0;
    ((Attachment *)p)->variant = kind;
    ((Attachment *)p)->timer = 80;
    ((Attachment *)p)->frame = 0;
}

void effect_tick_pose_attachment(Attachment *p)
{
    if (p->owner->pose != 26)
        p->phase = -1;
    switch (p->phase) {
    case 0:
        if (actor_update_animation_flags(p->owner))
            return;
        switch (p->variant) {
        case 0:
            if (!(1.0f > (p->models.second->channels.x = (float)p->frame / 10.0f)))
                p->models.second->channels.x = 1.0f;
            {
                ModelPair *models = &p->models;
                AttachmentModel *second = models->second;
                models->first->opacity = second->channels.y = second->channels.z =
                    second->channels.x;
            }
            break;
        case 1:
            if (1.0f > p->scale.x) {
                p->scale.x += 0.05f;
                p->scale.y += 0.05f;
                p->scale.z += 0.05f;
            } else {
                p->scale.x = p->scale.y = p->scale.z = 1.0f;
            }
            if (!(1.0f > (p->models.second->channels.x = (float)p->frame / 10.0f)))
                p->models.second->channels.x = 1.0f;
            {
                ModelPair *models = &p->models;
                AttachmentModel *second = models->second;
                models->first->opacity = second->channels.y = second->channels.z =
                    second->channels.x;
            }
            break;
        case 2:
            if (1.0f > p->scale.x) {
                p->scale.x += 0.05f;
                p->scale.y += 0.05f;
                p->scale.z += 0.05f;
            } else {
                p->scale.x = p->scale.y = p->scale.z = 1.0f;
            }
            if (!(1.0f > (p->models.second->channels.x = (float)p->frame / 10.0f)))
                p->models.second->channels.x = 1.0f;
            {
                ModelPair *models = &p->models;
                AttachmentModel *second = models->second;
                models->first->opacity = second->channels.y = second->channels.z =
                    second->channels.x;
            }
            break;
        default:
            goto check_timer;
        }
        p->frame++;
    check_timer:
        if (--p->timer == 0) {
            p->frame = 20;
            ++p->phase;
            p->variant = 0;
        }
        break;
    case 1:
        if (actor_update_animation_flags(p->owner))
            return;
        switch (p->variant) {
        case 0:
            --p->frame;
            if (!((p->models.second->channels.x = (float)p->frame / 20.0f) > 0.0f)) {
                p->models.second->channels.x = 0.0f;
                p->frame = 30;
                ++p->variant;
            }
            p->models.second->channels.y = p->models.second->channels.z =
                p->models.second->channels.x;
            break;
        case 1:
            --p->frame;
            if (!((p->models.first->opacity = (float)p->frame / 30.0f) > 0.0f)) {
                p->models.first->opacity = 0.0f;
                ++p->phase;
            }
            break;
        }
        break;
    default:
        object_destroy_and_unlink((char *)p);
    }
}
