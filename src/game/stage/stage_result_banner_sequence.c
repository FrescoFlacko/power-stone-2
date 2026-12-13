/* @unit 0c0f7b60-0c0f7f08 @fill 00 -extra=a=400 */
#include "ps2_main_state.h"
/* Result-sequence fade and spinning ending banner. */
struct BannerObject;
union BannerModel;
extern const int stage_banner_part_ids[];
#define stage_banner_part_ids ((const char *)stage_banner_part_ids) /* this unit's view */
extern int common_model_bank;
extern unsigned char scene_state_mode7[];

extern struct BannerObject *object_create_with_initializer(int kind, int index, int parts);
extern int model_bank_bind_single_part(union BannerModel *, int, int, int);
extern int model_bank_bind_object_parts(struct BannerObject *, int, int);
extern int model_bank_get_part_count(int, int);
extern void object_destroy_and_unlink(struct BannerObject *);
extern void mesh_shift_uv_with_wrap(int, const void *);
extern void stage_banner_scale_fade_tick(struct BannerObject *);

enum {
    BANNER_MODEL_YAW_WORD = 32
};

union BannerModel {
    struct {
        char reserved00[6];
        unsigned short flags;
        int texture;
        char reserved0c[116];
        int yaw;
        float scale_x;
        float scale_y;
    } fields;
    unsigned int words[35];
};

struct BannerObject {
    char tag;
    signed char active, variant;
    char reserved03;
    void (*update)(struct BannerObject *);
    char reserved08[12];
    signed char started;
    char reserved15[7];
    short timer;
    char reserved1e[26];
    int yaw;
    char reserved3c[108];
    unsigned char mode, alpha;
    char reservedaa[2];
    unsigned short color;
    char reservedae[22];
    union BannerModel *model;
};

void stage_result_banner_fade_spawn(int variant, int timer)
{
    struct BannerObject *banner;
    union BannerModel *model;

    if ((banner = object_create_with_initializer(5, 0, 1)) == 0)
        return;
    {
        model = banner->model;
        model_bank_bind_single_part(model, 0, 6, common_model_bank);
        model->fields.flags = 0x21f;
        model->fields.scale_x = model->fields.scale_y = 1.0f + 1.0f;
        banner->mode = 1;
        banner->color = 15;
        banner->alpha = 128;
        banner->active = -1;
        banner->variant = variant;
        banner->update = stage_banner_scale_fade_tick;
        banner->timer = timer;
    }
}

void stage_ending_banner_spin_tick(struct BannerObject *banner)
{
    switch (banner->started) {
    case 0:
        ++banner->started;
        banner->yaw -= 0x38e;
    }

    banner->model->words[BANNER_MODEL_YAW_WORD] += 91;
    mesh_shift_uv_with_wrap(banner->model->fields.texture, stage_banner_part_ids + 8);
    if (scene_state_mode7[0] >= 14)
        object_destroy_and_unlink(banner);
}

void stage_ending_banner_spin_spawn(void)
{
    struct BannerObject *banner;
    int parts = model_bank_get_part_count(13, common_model_bank);
    if ((banner = object_create_with_initializer(5, 0, parts)) == 0)
        return;
    model_bank_bind_object_parts(banner, 13, common_model_bank);
    banner->mode = 1;
    banner->color = 15;
    banner->alpha = 128;
    banner->active = -1;
    banner->update = stage_ending_banner_spin_tick;
}

typedef struct {
    char reserved00[20];
    signed char started, phase, pulse;
    char reserved17[5];
    short intensity, duration;
    char reserved20[2];
    short deadline;
    char reserved24[132];
    signed char active;
    char reserveda9[3];
    short flags;
    char reservedae[2];
    float opacity;
} ResultFadeSequence;
extern ScreenRenderState screen_render_state;
extern short scene_state_fade_deadline[];
extern void result_panel_spawn_kind_blink(int);
extern unsigned char stage_banner_scene_state;

void stage_result_palette_fade_tick(ResultFadeSequence *p)
{
    int v;
    float component;
    switch (p->started) {
    case 0:
        p->started++;
        p->phase = 0;
        p->pulse = 2;
        p->intensity = 255;
        p->duration = 60;
        p->deadline = scene_state_fade_deadline[0];
        break;
    }
    {
        const unsigned int alpha = 0xff000000;
        switch (p->phase) {
        case 0:
            if (--p->deadline <= 20) {
                p->flags |= 0x400;
                p->opacity = 1.0f;
                screen_render_state.color[0] = screen_render_state.color[1] =
                    screen_render_state.color[2] = alpha;
                p->phase++;
                return;
            }
            switch (p->pulse) {
            case 0:
                p->intensity--;
                if (p->intensity >= 0)
                    return;
                if (p->deadline <= 68)
                    return;
                p->intensity = 32;
                p->pulse = 1;
                stage_result_banner_fade_spawn(1, p->intensity);
                screen_render_state.color[0] = screen_render_state.color[1] =
                    screen_render_state.color[2] = 0xffffffff;
                result_panel_spawn_kind_blink(0);
                result_panel_spawn_kind_blink(1);
                return;
            case 1:
                p->intensity--;
                if (p->intensity >= 0)
                    return;
                p->intensity = 255;
                p->pulse = 2;
                return;
            case 2:
                v = p->intensity;
                screen_render_state.color[0] = (v << 16) | (v << 8) | v | alpha;
                screen_render_state.color[1] = screen_render_state.color[2] =
                    screen_render_state.color[0];
                p->intensity -= 16;
                if (p->intensity >= 0)
                    return;
                p->intensity = p->duration;
                p->duration = p->duration / 2;
                if (p->duration < 10)
                    p->duration = 90;
                p->pulse = 0;
                screen_render_state.color[0] = screen_render_state.color[1] =
                    screen_render_state.color[2] = alpha;
                return;
            }
            return;
        case 1:
            v = (screen_render_state.color[1] & 0xff0000) >> 16;
            component = v;
            v = (int)(component + 1.65749991f) & 0xff;
            screen_render_state.color[0] = alpha | (v << 16);

            {
                int green = (int)((screen_render_state.color[1] & 0xff00) >> 8);
                component = green;
                component += 2.19300008f;
                green = ((int)component & 0xff) << 8;
                screen_render_state.color[0] |= green;
            }

            {
                int blue = (int)(screen_render_state.color[1] & 0xff);
                component = blue;
                blue = (int)(component + 2.58824992f) & 0xff;
                screen_render_state.color[0] |= blue;
            }
            screen_render_state.color[1] = screen_render_state.color[2] =
                screen_render_state.color[0];
            p->opacity -= 0.05f;
            if (!(p->opacity > 0.0f)) {
                p->opacity = 0.0f;
                p->active = 0;
                screen_render_state.color[0] = screen_render_state.color[1] =
                    screen_render_state.color[2] = 0xff212b33;
                p->phase++;
            }
            return;
        case 2:
            if (stage_banner_scene_state > 16)
                object_destroy_and_unlink((struct BannerObject *)p);
            return;
        }
    }
}
