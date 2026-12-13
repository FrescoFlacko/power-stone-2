/* @unit 0c03ee04-0c03eee0 @fill 00 */
#include "ps2_math.h"
typedef Vec3 LightVector;

typedef struct {
    signed char active;
    char pad1[3];
    LightVector position;
    char pad16[40];
    float intensity;
    float pad60;
    LightVector color;
} LightProfile;

extern LightProfile stage_light_profiles[8];
extern int render_light_fade_timer;
extern int render_light_fade_duration;
extern float render_light_fade_factor;
#define ACTIVE_FADE_TICKS render_light_fade_timer
#define INITIAL_FADE_TICKS render_light_fade_duration
#define LIGHT_FADE_FACTOR render_light_fade_factor
void render_light_set_intensity(float);
void render_light_set_position_vector(const LightVector *);
void render_color_scale_set_both(float, float, float);
void render_light_set_direction_vector(const LightVector *);

void render_apply_masked_light_profile(int bits)
{
    register unsigned mask = bits;
    LightProfile *base = stage_light_profiles;
    register LightProfile *entry;
    for (entry = base + 7; (unsigned)entry >= (unsigned)base;
         entry = (LightProfile *)((unsigned)entry - sizeof(*entry)), mask <<= 1) {
        register LightProfile *selected = entry;
        if (((unsigned char)mask & 0x80) && selected->active) {
            /* Set the intensity and color around the two position updates. */
            render_light_set_direction_vector(
                (render_light_set_position_vector(
                     (render_light_set_intensity(selected->intensity), &selected->position)),
                 render_color_scale_set_both(selected->color.x, selected->color.y,
                                             selected->color.z),
                 &selected->position));
            return;
        }
    }
    render_color_scale_set_both(1.0f, 1.0f, 1.0f);
}

void render_start_timed_light_fade(int value)
{
    ACTIVE_FADE_TICKS = INITIAL_FADE_TICKS = value;
    LIGHT_FADE_FACTOR = 0.2f;
}

void render_cancel_timed_light_fade(void)
{
    ACTIVE_FADE_TICKS = 0;
}

void render_start_extended_light_fade(void)
{
    ACTIVE_FADE_TICKS = INITIAL_FADE_TICKS = 9999;
    LIGHT_FADE_FACTOR = 0.5f;
}

void render_cancel_extended_light_fade(void)
{
    ACTIVE_FADE_TICKS = 0;
}
