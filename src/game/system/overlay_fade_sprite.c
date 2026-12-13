/* @unit 0c04f20c-0c04f358 @fill 00 */
typedef struct FadeEffect {
    char pad0;
    signed char variant;
    char pad2[2];
    void (*tick)(struct FadeEffect *);
    char pad8[12];
    signed char phase;
    char pad15[7];
    short timer;
    char pad1e[10];
    float x, y, z;
    char pad34[12];
    float scale_x, scale_y, scale_z;
    char pad4c[92];
    signed char active;
    signed char color;
    char padaa[2];
    unsigned short flags;
    char padae[2];
    float opacity;
} FadeEffect;
extern int common_model_bank;
extern int model_bank_get_part_count(int, int);
extern FadeEffect *object_create_with_initializer(int, int, int);
extern int model_bank_bind_object_parts(FadeEffect *, int, int);
extern void object_destroy_and_unlink(FadeEffect *);

void overlay_fade_sprite_tick(FadeEffect *effect)
{
    switch (effect->phase) {
    case 0:
        effect->active = 1;
        effect->opacity = 0.0f;
        effect->timer = 180;
        ++effect->phase;
    case 1:
        if (--effect->timer == 0) {
            effect->timer = 20;
            ++effect->phase;
        }
        break;
    case 2:
        effect->opacity += 0.05f;
        if (--effect->timer == 0) {
            effect->timer = 120;
            ++effect->phase;
        }
        break;
    case 3:
        if (--effect->timer == 0) {
            effect->timer = 20;
            ++effect->phase;
        }
        break;
    case 4:
        effect->opacity -= 0.05f;
        if (--effect->timer == 0) {
            effect->timer = 60;
            ++effect->phase;
        }
        break;
    default:
        object_destroy_and_unlink(effect);
        break;
    }
}
void overlay_fade_sprite_spawn(void)
{
    FadeEffect *effect;
    int resource = model_bank_get_part_count(0, common_model_bank);
    if ((effect = object_create_with_initializer(8, 0, resource)) != 0) {
        effect->tick = overlay_fade_sprite_tick;
        effect->variant = -1;
        model_bank_bind_object_parts(effect, 0, common_model_bank);
        effect->x /= 64.0f;
        effect->y /= 64.0f;
        effect->z = -10.0f;
        effect->scale_x = effect->scale_y = 0.015625f;
        effect->scale_z = 1.56249996e-07f;
        effect->flags = 0x41f;
        effect->color = 33;
        effect->x -= 0.15625f;
    }
}
