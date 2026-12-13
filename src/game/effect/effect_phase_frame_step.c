/* @unit 0c152e84-0c152f08 @fill 00 -extra=a=400 */
extern int effect_model_bank;
extern int model_bank_bind_single_part(int, int, int, int);
extern void object_destroy_and_unlink(int);

typedef struct {
    char pad00[20];
    signed char phase;
    char pad15[7];
    short timer;
    short frame;
    char pad20[136];
    unsigned char active;
    char pada9[27];
    int part;
} FrameEffect;

void effect_phase_frame_step(int actor)
{
    FrameEffect *p = (FrameEffect *)actor;
    switch (p->phase) {
    case 0:
        if (--p->timer == 0) {
            if (++p->frame >= 4) {
                p->phase++;
                p->active = 0;
                break;
            }
            p->timer = 4;
            model_bank_bind_single_part(p->part, p->frame, 23, effect_model_bank);
        }
        break;
    case 1:
        p->phase++;
        break;
    case 2:
        object_destroy_and_unlink((int)p);
        break;
    }
}
