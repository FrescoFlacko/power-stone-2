/* @unit 0c12b034-0c12b51c @fill 00 -extra=a=400 */
#include "ps2_math.h"
#include "ps2_render.h"
extern void object_destroy_and_unlink(char *);
extern float math_cos_angle16(int);
extern float math_sin_angle16(int);
typedef Ang3 Rotation;
extern int rand(void);
extern float math_signed_sqrt(float);
extern int math_atan_angle16(float);
extern void player_voice_play(char *, int);
typedef Vec3 Vector;
typedef struct PlayerEntry {
    char pad00[16];
    struct PlayerEntry *aim_target;
    char pad14[20];
    Vector pos;
    char pad34[0x380c - 0x34];
    Vector position;
} PlayerEntry;

typedef ModelPart ProjectilePart;

typedef struct {
    char pad0[16];
    PlayerEntry *owner;
    signed char phase;
    char pad15[7];
    short timer;
    char pad1e[10];
    Vector position;
    Rotation rotation;
    Vector scale;
    Vector velocity;
    char pad58[108];
    ProjectilePart *parts[2];
    char padcc[94];
    short collision_kind;
    char pad12c[728];
    int collision;
} Projectile;


/* Lofted projectile tick: aimed launch, retarget toward the owner, collision timeout and two-part fade-out. */
void effect_tick_lofted_projectile(Projectile *p)
{
    PlayerEntry *owner;
    ProjectilePart *part;
    Vector target;
    float dx, dy, dz, speed;
    int angle;
    switch (p->phase) {
    case 0:
        owner = p->owner;
        {
            PlayerEntry *aim_target = owner->aim_target;
            dx = aim_target->pos.x - owner->pos.x;
            dy = aim_target->pos.y - owner->pos.y;
            dz = aim_target->pos.z - owner->pos.z;
            if (dx == 0.0f)
                dx = 0.000001f;
            if (dy == 0.0f)
                dy = 0.000001f;
            if (dz == 0.0f)
                dz = 0.000001f;
        }
        p->rotation.x = -16384;
        p->rotation.y += (int)((float)(rand() % 10 + rand() % 10 - 10) * 65536.0f / 360.0f);
        speed = (float)(rand() % 20 + 60);
        p->velocity.x = (speed * math_sin_angle16(-p->rotation.x + 0x14000)) *
                        math_cos_angle16(-p->rotation.y + 0x14000);
        p->velocity.y = speed * math_cos_angle16(-p->rotation.x + 0x14000);
        p->velocity.z = (speed * math_sin_angle16(-p->rotation.x + 0x14000)) *
                        math_sin_angle16(-p->rotation.y + 0x14000);
        player_voice_play((char *)p->owner, 36);
        p->timer = 20;
        ++p->phase;
    case 1:
        p->position.x += p->velocity.x;
        p->position.y -= p->velocity.y;
        p->position.z += p->velocity.z;
        if (--p->timer == 0) {
            p->timer = 1;
            p->phase = p->phase + 1;
        }
        break;
    case 2:
        if (--p->timer == 0) {
            target = p->owner->position;
            target.y += 200.0f;
            dx = target.x - p->position.x;
            dy = target.y - p->position.y;
            dz = target.z - p->position.z;
            if (dx == 0.0f)
                dx = 0.000001f;
            if (dy == 0.0f)
                dy = 0.000001f;
            if (dz == 0.0f)
                dz = 0.000001f;
            angle = math_atan_angle16(-math_signed_sqrt(dx * dx + dz * dz) / dy);
            if (dy < 0.0f)
                angle += 0x8000;
            angle += (int)((float)(rand() % 10 + rand() % 10 + 80) * 65536.0f / 360.0f);
            {
                int pitch = (unsigned short)angle;
                p->rotation.x = -pitch;
            }
            dz = -dz;
            angle = math_atan_angle16(dz / dx);
            if (dx < 0.0f)
                angle += 0x8000;
            angle += (int)((float)(rand() % 10 + rand() % 10 + 80) * 65536.0f / 360.0f);
            {
                int yaw = (unsigned short)angle;
                p->rotation.y = yaw;
            }
            p->rotation.z = (int)(float)(rand() % 360);
            speed = (float)(rand() % 20 + 60);
            p->velocity.x = (speed * math_sin_angle16(-p->rotation.x + 0x14000)) *
                            math_cos_angle16(-p->rotation.y + 0x14000);
            p->velocity.y = speed * math_cos_angle16(-p->rotation.x + 0x14000);
            p->velocity.z = (speed * math_sin_angle16(-p->rotation.x + 0x14000)) *
                            math_sin_angle16(-p->rotation.y + 0x14000);
            p->timer = 20;
            p->phase = p->phase + 1;
        }
        break;
    case 3:
        p->position.x += p->velocity.x;
        p->position.y -= p->velocity.y;
        p->position.z += p->velocity.z;
        if (--p->timer == 0) {
            p->timer = 60;
            p->phase = 4;
        }
        break;
    case 4:
        if (--p->timer == 0)
            p->phase = 7;
        if (p->collision) {
            p->timer = 60;
            p->phase = 5;
        }
        p->position.x += p->velocity.x;
        p->position.y -= p->velocity.y;
        p->position.z += p->velocity.z;
        break;
    case 5:
        if (--p->timer != 0)
            return;
        p->collision_kind = 0;
        p->parts[0]->flags = 543;
        p->parts[1]->flags = 543;
        part = p->parts[0];
        part->alpha = part->red = part->green = part->blue = 1.0f;
        part = p->parts[1];
        part->alpha = part->red = part->green = part->blue = 1.0f;
        p->timer = 20;
        p->phase = 6;
        break;
    case 6:
        p->parts[0]->alpha = p->parts[0]->red = p->parts[0]->green = (p->parts[0]->blue -= 0.05f);
        p->parts[1]->alpha = p->parts[1]->red = p->parts[1]->green = (p->parts[1]->blue -= 0.05f);
        if (--p->timer == 0)
            p->phase = 7;
        break;
    case 7:
        object_destroy_and_unlink((char *)p);
        break;
    }
}
