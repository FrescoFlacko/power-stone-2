/* @unit 0c15ef70-0c15f1a4 @fill 00 -extra=a=400 */
typedef struct {
    char pad0[124];
    int angle;
} Part;
typedef struct {
    unsigned char slot;
    char pad1;
    short serial;
    short hp;
} Link;
typedef struct {
    char pad0[168];
    signed char visible;
    char pad169[3];
    unsigned short flags;
    char pad174[2];
    float alpha;
    char pad180[0x3714 - 180];
    signed char present, kind;
    char pad3716[0x389c - 0x3716];
    Link link;
} Owner;
typedef struct {
    char pad0[2];
    signed char slot;
    char pad3[13];
    Owner *owner;
    char pad20[8];
    unsigned short phase;
    short limit;
    char pad32[4];
    short serial;
    char pad38[130];
    signed char visible;
    char pad169[3];
    short flags;
    char pad174[2];
    float alpha;
    char pad180[16];
    Part *parts[8];
} Obj;
extern unsigned int game_frame_counter;
extern void object_destroy_and_unlink(Obj *);
extern float math_sin_angle16(int);

void effect_tick_linked_arms(Obj *o)
{
    Owner *owner;
    Link *link;
    unsigned int a, b;
    int x, k;
    Part *part;
    if ((link = &(owner = o->owner)->link)->slot != o->slot || link->serial != o->serial ||
        !owner->present) {
        object_destroy_and_unlink(o);
        return;
    }
    if (o->owner->flags & 0x400) {
        o->flags |= 0x400;
        o->alpha = o->owner->alpha;
    } else {
        o->flags &= 0xfbff;
        o->alpha = 1.0f;
    }
    if ((o->visible = o->owner->visible) != 0) {
        if (o->owner->link.hp < 60)
            o->visible = game_frame_counter & 1;
    }
    k = o->owner->kind;
    if (k == 5 || k == 1)
        o->phase += 2730;
    else
        o->phase += 1092;
    a = o->phase;
    o->limit = 0x4000;
    b = (unsigned short)o->limit;
    if (a < b) {
        part = o->parts[1];
        part->angle = (int)(math_sin_angle16(a * 2) * 786432.0f / 360.0f);
        part = o->parts[4];
        part->angle = -(int)(math_sin_angle16(a * 2) * 786432.0f / 360.0f);
    } else {
        part = o->parts[1];
        part->angle = (int)(math_sin_angle16(x = (int)((float)(a - b) / 1.5f + 32768.0f)) *
                            2949120.0f / 360.0f);
        part = o->parts[4];
        part->angle = -(int)(math_sin_angle16(x) * 2949120.0f / 360.0f);
    }
    o->limit = -32768;
    b = (unsigned short)o->limit;
    if (a < b) {
        part = o->parts[2];
        part->angle = (int)(math_sin_angle16(a) * 1638400.0f / 360.0f);
        part = o->parts[5];
        part->angle = -(int)(math_sin_angle16(a) * 1638400.0f / 360.0f);
    } else {
        part = o->parts[2];
        part->angle = (int)(math_sin_angle16(a) * 3276800.0f / 360.0f);
        part = o->parts[5];
        part->angle = -(int)(math_sin_angle16(a) * 3276800.0f / 360.0f);
    }
}
