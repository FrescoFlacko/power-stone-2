/* @unit 0c0eedf4-0c0eef50 @fill 00 -extra=a=400 */
typedef struct {
    char pad[6];
    short mark;
} Child;

typedef struct Obj {
    char pad0[2];
    signed char variant;
    char pad3[13];
    int link;
    signed char state;
    signed char phase;
    char pad22[5];
    signed char kind;
    char pad28[2];
    short timer;
    char pad32[32];
    float a, b, c;
    char pad76[92];
    signed char flag;
    char pad169[3];
    short flags;
    char pad174[6];
    float x, y, z;
    int count;
    int child[4];
} Obj;

extern int stage_anchor_objects[];
void object_destroy_and_unlink(Obj *);

void result_panel_fade_channels(Obj *o)
{
    int span = 60;
    int i;

    switch (o->state) {
    case 0:
        o->state++;
        o->flag = 1;
        o->flags = 1;
        if (o->kind >= 0)
            o->link = stage_anchor_objects[o->kind];
        for (i = 0; i < o->count; i++)
            ((Child *)o->child[i])->mark = 33;
        o->timer = span;
        o->flags |= 512;
        o->z = 1.0f;
        o->y = 1.0f;
        o->x = 1.0f;
        o->c = 1.0f;
        o->b = 1.0f;
        o->a = 1.0f;
        o->phase = o->variant;
        /* fall through */
    case 1:
        if (--o->timer <= 0) {
            o->timer = span;
            o->phase ^= 1;
        }
        switch (o->phase) {
        case 0:
            o->x -= 1.0f / 60.0f;
            o->y -= 1.0f / 60.0f;
            o->z -= 1.0f / 60.0f;
            if (o->x < 0.0f)
                o->x = 0.0f;
            if (o->y < 0.0f)
                o->y = 0.0f;
            if (o->z < 0.0f)
                o->z = 0.0f;
            break;
        default:
            o->x += 1.0f / 60.0f;
            o->y += 1.0f / 60.0f;
            o->z += 1.0f / 60.0f;
            if (o->x > 1.0f)
                o->x = 1.0f;
            if (o->y > 1.0f)
                o->y = 1.0f;
            if (o->z > 1.0f)
                o->z = 1.0f;
            break;
        }
        break;
    default:
        object_destroy_and_unlink(o);
        return;
    }
}
