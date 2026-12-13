/* @unit 0c120e24-0c120f18 @fill 00 -extra=a=400 */

typedef struct {
    int w[3];
} Vec3;

struct Part {
    char pad0[6];
    short flags; /* 0x06 */
    char pad8[16];
    float x; /* 0x18 = 24 */
    float y; /* 0x1C = 28 */
    float z; /* 0x20 = 32 */
};

struct Object {
    char pad0;
    signed char unk1; /* 0x01 */
    char pad2[2];
    void (*callback)(void *); /* 0x04 */
    char pad8[12];
    signed char state; /* 0x14 = 20 */
    char pad15[19];
    Vec3 vec; /* 0x28 = 40 */
    char pad34[116];
    unsigned char unk_a8; /* 0xA8 = 168 */
    unsigned char unk_a9; /* 0xA9 = 169 */
    char pad_aa[2];
    unsigned short unk_ac; /* 0xAC = 172 */
    char pad_ae[22];
    struct Part *part; /* 0xC4 = 196 */
};

extern int common_model_bank;

extern struct Object *object_create_with_initializer(int, int, int);
extern int model_bank_bind_single_part(int, int, int, int);

void effect_part_fade_in_update(struct Object *p)
{
    switch (p->state) {
    case 0:
        ++p->state;
        p->part->flags |= 512;
        p->part->x = p->part->y = p->part->z = 0.0f;
    case 1:
        p->part->z += 0.01f;
        if (!(1.0f > p->part->z)) {
            p->part->z = 1.0f;
            ++p->state;
        }
        p->part->x = p->part->y = p->part->z;
        break;
    }
}

void effect_part_fade_in_spawn(int a4, int a5)
{
    struct Object *t0;

    if ((t0 = object_create_with_initializer(5, 0, 1)) != 0) {
        model_bank_bind_single_part((int)t0->part, 0, 160, common_model_bank);
        t0->unk_a8 = 1;
        t0->unk_ac = 15;
        t0->unk_a9 = 128;
        t0->unk1 = -1;
        t0->callback = (void (*)(void *))effect_part_fade_in_update;
        t0->vec = *(Vec3 *)a5;
    }
}
