/* @unit 0c0e6c60-0c0e6dd8 @fill EE -extra=a=400 */

typedef struct {
    int duration;
    float x, y, tilt, z;
    int yaw;
} Frame;

typedef struct {
    const Frame *frames;
    int count;
} Motion;

typedef struct {
    char pad[0x6c];
    float twist;
    char pad70[12];
    int heading;
} Part;

typedef struct {
    char pad[0x34];
    int heading;
} Parent;

typedef struct {
    char pad00[2];
    signed char motion;
    char pad03[0xd];
    Parent *parent;
    signed char phase;
    char pad15[7];
    short frame, timer;
    char pad20[0x10];
    float z;
    char pad34[0x10];
    float x;
    char pad48[0x60];
    char visible;
    char pada9[7];
    float y;
    char padb4[0x10];
    Part *parts[2];
} Actor;

extern const Motion motion_keyframe_motions[];
#define MOTIONS motion_keyframe_motions

extern float math_cos_angle16(int);
extern void object_destroy_and_unlink(Actor *);

void motion_keyframe_interpolate(Actor *actor)
{
    const Frame *previous = MOTIONS[actor->motion].frames;
    short frame = actor->frame;
    const Frame *current;
    current = &previous[frame];
    previous = &previous[frame - 1];
    {
        float ratio = (float)actor->timer / (float)current->duration;
        float z = (current->z - previous->z) * ratio;
        z = previous->z + z;
        actor->z = z * math_cos_angle16(actor->parent->heading);
        {
            float x = (current->x - previous->x) * ratio;
            actor->x = x + previous->x;
        }
        actor->y = previous->y + (current->y - previous->y) * ratio;
        {
            float tilt = (current->tilt - previous->tilt) * ratio;
            actor->parts[0]->twist = previous->tilt + tilt;
        }
        {
            Part **parts;
            parts = actor->parts;
            parts[1]->twist = -parts[0]->twist;
        }
        {
            int yaw = (int)((float)(current->yaw - previous->yaw) * ratio);
            actor->parts[1]->heading = previous->yaw + yaw;
        }
        {
            Part **parts;
            parts = actor->parts;
            parts[0]->heading = -parts[1]->heading;
        }
    }
}

void motion_keyframe_update(Actor *actor)
{
    short reset = 0;
    switch (actor->phase) {
    case 0:
        actor->phase++;
        actor->visible = 1;
        actor->frame = reset;
        actor->timer = reset;
    case 1: {
        const Motion *table = MOTIONS;
        actor->timer++;
        if (actor->timer >= table[actor->motion].frames[actor->frame].duration) {
            actor->frame++;
            actor->timer = reset;
            table += actor->motion;
            if (actor->frame >= table->count) {
                object_destroy_and_unlink(actor);
                return;
            }
        }
        motion_keyframe_interpolate(actor);
        break;
    }
    }
}
