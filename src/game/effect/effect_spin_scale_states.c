/* @unit 0c130a4c-0c130d50 @fill 00 */
void object_destroy_and_unlink(void *);
float math_sin_angle16(int);
extern int rand(void);

typedef struct {
    char reserved0[21];
    signed char step;
    char reserved22[14079];
    signed char mode;
} SpinOwner;

typedef struct {
    char reserved0[6];
    unsigned short flags;
    char reserved8[16];
    float scale_x, scale_y, scale_z;
} SpinModel;

typedef struct {
    char reserved0[16];
    SpinOwner *owner;
    signed char phase;
    char reserved21[7];
    short timer, oscillation;
    char reserved32[24];
    unsigned int orbit;
    unsigned int spin;
    float scale_x, scale_y, scale_z;
    char reserved76[120];
    SpinModel *model;
} SpinEffect;

void effect_tick_oscillating_spin(SpinEffect *effect)
{
    switch (effect->phase) {
    case 0:
        effect->spin += 1820;
        effect->scale_y = effect->scale_z = effect->scale_x =
            _builtin_fabsf(
                math_sin_angle16((int)((float)effect->oscillation * 65536.0f / 360.0f))) *
            (1.0f + 1.0f);
        effect->oscillation += 546;
        if (--effect->timer == 0) {
            ++effect->phase;
            return;
        }
        break;
    case 1:
        object_destroy_and_unlink(effect);
        break;
    }
}

extern unsigned int game_frame_counter;

void effect_tick_spin_grow_and_shrink(SpinEffect *effect)
{
    SpinOwner *owner = effect->owner;
    SpinModel *model;
    float step = 0.1f;
    float scale;

    switch (effect->phase) {
    case 0:
        effect->scale_y += step;
        if (effect->scale_y > 1.0f) {
            effect->scale_y = 1.0f;
            ++effect->phase;
        }
        effect->scale_z = effect->scale_x = effect->scale_y;
        effect->oscillation = 0;
        break;
    case 1:
        if (!(game_frame_counter & 1))
            scale = 1.1f;
        else
            scale = 1.0f;
        effect->spin += (int)((float)(rand() % 30) * 65536.0f / 360.0f);
        effect->scale_y = effect->scale_z = effect->scale_x = scale;
        if (--effect->timer > 0 && owner->mode == 26 && owner->step <= 2)
            break;
        model = effect->model;
        model->flags |= 512;
        model->scale_x = model->scale_y = model->scale_z = 1.0f;
        ++effect->phase;
        break;
    case 2:
        model = effect->model;
        if (!((model->scale_x -= step) > 0.0f)) {
            ++effect->phase;
            break;
        }
        model->scale_y = model->scale_z = model->scale_x;
        break;
    case 3:
        object_destroy_and_unlink(effect);
        return;
    }
}

void effect_tick_orbit_and_shrink(SpinEffect *effect)
{
    SpinOwner *owner = effect->owner;
    SpinModel *model;
    effect->orbit +=
        (int)((float)(int)((float)(rand() % 30) * 65536.0f / 360.0f) * 65536.0f / 360.0f);

    switch (effect->phase) {
    case 0:
        if (--effect->timer > 0 && owner->mode == 26 && owner->step <= 2)
            break;
        model = effect->model;
        model->flags |= 512;
        model->scale_x = model->scale_y = model->scale_z = 1.0f;
        ++effect->phase;
        break;
    case 1:
        model = effect->model;
        model->scale_x -= 0.1f;
        if (!(model->scale_x > 0.0f)) {
            ++effect->phase;
            break;
        }
        model->scale_y = model->scale_z = model->scale_x;
        break;
    case 2:
        object_destroy_and_unlink(effect);
        return;
    }
}

void effect_tick_uniform_expansion(SpinEffect *effect)
{
    switch (effect->phase) {
    case 0:
        if (--effect->timer <= 0) {
            ++effect->phase;
            return;
        }
        effect->scale_x = effect->scale_y = effect->scale_z += 0.12f;
        break;
    case 1:
        object_destroy_and_unlink(effect);
        break;
    }
}
