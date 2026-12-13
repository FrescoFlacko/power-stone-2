/* @unit 0c04f0c4-0c04f20c @fill 00 */
typedef struct {
    char pad0[6];
    unsigned short flags;
    char pad8[28];
    float scale;
    char pad28[88];
    int yaw;
} Model;
typedef struct Effect Effect;
struct Effect {
    char pad0;
    signed char kind;
    signed char variant;
    char pad3;
    void (*tick)(Effect *);
    char pad8[12];
    signed char phase;
    char pad15[27];
    float height;
    char pad34[12];
    float scale_x, scale_y, scale_z;
    char pad4c[92];
    unsigned char active, alpha;
    char padaa[2];
    unsigned short flags;
    char padae[22];
    Model *model;
};
extern int common_model_bank;
extern int model_bank_get_part_count(int, int);
extern Effect *object_create_with_initializer(int, int, int);
extern int model_bank_bind_object_parts(Effect *, int, int);
extern void object_destroy_and_unlink(Effect *);

void effect_tick_rising_spinner(Effect *effect)
{
    switch (effect->phase) {
    case 0:
        effect->active = 1;
        ++effect->phase;
        /* fall through */
    case 1:
        effect->height += 80.0f;
        switch (effect->variant & 3) {
        case 0:
            effect->model->yaw += 364;
            break;
        case 1:
            effect->model->yaw -= 364;
            break;
        case 2:
            effect->model->yaw -= 364;
            break;
        case 3:
            effect->model->yaw += 364;
            break;
        }
        break;
    default:
        object_destroy_and_unlink(effect);
        break;
    }
}

void effect_spawn_rising_spinner(int variant, int resource)
{
    Effect *effect;
    if ((effect = object_create_with_initializer(
             5, 0, model_bank_get_part_count(resource, common_model_bank))) != 0) {
        effect->tick = effect_tick_rising_spinner;
        effect->kind = -1;
        effect->variant = variant;
        model_bank_bind_object_parts(effect, resource, common_model_bank);
        effect->flags = 31;
        effect->alpha = 33;
        effect->scale_x = 1.5f;
        effect->scale_y = 1.5f;
        effect->scale_z = 1.0f;
        effect->model->flags = 0x100f;
        effect->model->scale = 1.5f;
        effect->height = (float)(variant & 254) * 800.0f / 2.0f + -38400.0f;
    }
}
