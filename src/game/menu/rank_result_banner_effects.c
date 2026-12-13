/* @unit 0c01bd78-0c01c2e0 @fill 00 -extra=a=400 */
#include "ps2_effect.h"

typedef Vec2 LogoVelocity;

extern const LogoVelocity rank_result_logo_velocities[];
extern const short result_rank_icon_glyphs[][2];
extern signed char rank_result_banner_state;
extern char rank_result_up_text[];
extern char rank_result_down_text[];

extern float math_cos_angle16(int angle);
extern float math_sin_angle16(int angle);
extern void menu_sprite_release(char *object);
extern void audio_play_player_sound(int bank, int sound);
extern void font_text_set_palette(int color);
extern void font_text_set_uniform_scale(float scale);
extern void font_text_queue_append_string(float x, float y, float z, char *text);
void rank_result_logo_effect_tick(EffectObject *logo);
extern EffectObject *menu_sprite_spawn_with_callback(int id, void (*callback)(EffectObject *));

void rank_result_logo_effect_tick(EffectObject *logo)
{
    switch (logo->phase) {
    case 0:
        ++logo->phase;
        logo->position.z = 5.0f;
        logo->velocity.x = rank_result_logo_velocities[logo->kind].x;
        logo->velocity.y = rank_result_logo_velocities[logo->kind].y;
        logo->flags |= 0x410;
        logo->scale.x = 25.0f;
        logo->scale.y = 25.0f;
        logo->scale.z = 1.0f;
        logo->opacity = 0.5f;
        logo->velocity.z = 0.1f;
        logo->frame = 16;
        logo->timer = 5;
    case 1:
        --logo->frame;
        logo->scale.x = 23.0f * math_sin_angle16(logo->frame << 10) + 2.0f;
        logo->scale.y = 23.0f * math_sin_angle16(logo->frame << 10) + 2.0f;
        logo->position.x = logo->velocity.x * logo->scale.x + -10.0f;
        logo->position.y = logo->velocity.y * logo->scale.y + -0.0f;
        if (logo->frame)
            return;
        if (--logo->timer) {
            logo->frame = 16;
            logo->opacity += logo->velocity.z;
            return;
        }
        ++logo->phase;
        logo->timer = 0;
        logo->scale.x = logo->scale.y = 2.0f;
        logo->scale.z = 1.0f;
        logo->opacity = 1.0f;
        logo->position.x = logo->velocity.x * logo->scale.x + -10.0f;
        logo->position.y = logo->velocity.y * logo->scale.y + -0.0f;
    case 2:
        if (rank_result_banner_state == 2) {
            ++logo->phase;
            logo->frame = 16;
        }
        --logo->timer;
        logo->scale.x = 0.1f * math_sin_angle16(logo->timer << 10) + 2.0f;
        logo->scale.y = 0.1f * math_sin_angle16(logo->timer << 10) + 2.0f;
        logo->position.x = logo->velocity.x * logo->scale.x + -10.0f;
        logo->position.y = logo->velocity.y * logo->scale.y + -0.0f;
        return;
    case 3:
        --logo->frame;
        logo->scale.x = -math_cos_angle16(logo->frame << 10) + 1.0f;
        logo->scale.y = -math_cos_angle16(logo->frame << 10) + 1.0f;
        logo->position.x = logo->velocity.x * logo->scale.x + -10.0f;
        logo->position.y = logo->velocity.y * logo->scale.y + -0.0f;
        if (logo->frame != 0)
            return;
        ++logo->phase;
        logo->scale.x = logo->scale.y = 0.0f;
        logo->visible = 0;
    case 4:
        menu_sprite_release((char *)logo);
        return;
    }
}

void rank_result_panel_effect_tick(EffectObject *e)
{
    EffectObject *label;
    switch (e->phase) {
    case 0:
        ++e->phase;
        e->frame = 16;
        e->flags |= 0x410;
        e->scale.y = 0.0f;
        e->scale.x = 0.0f;
        e->scale.z = 1.0f;
        e->opacity = 0.9f;
    case 1:
        e->frame--;
        e->scale.x = math_cos_angle16(e->frame * 1024);
        e->scale.y = math_cos_angle16(e->frame * 1024);
        if (e->frame == 0) {
            ++e->phase;
            e->scale.y = 1.0f;
            e->scale.x = 1.0f;
            e->frame = 16;
        }
        break;
    case 2:
        if (--e->frame)
            break;
        ++e->phase;
        label = menu_sprite_spawn_with_callback(result_rank_icon_glyphs[e->delay][0],
                                                rank_result_logo_effect_tick);
        label->kind = 0;
        if (result_rank_icon_glyphs[e->delay][1]) {
            label = menu_sprite_spawn_with_callback(result_rank_icon_glyphs[e->delay][1],
                                                    rank_result_logo_effect_tick);
            label->kind = result_rank_icon_glyphs[e->delay][1] == 41 ? 1 : 2;
        }
        e->frame = 80;
    case 3:
        if (--e->frame)
            break;
        ++e->phase;
        if (e->counter < e->delay)
            audio_play_player_sound(0, 36);
        else
            audio_play_player_sound(0, 37);
    case 4:
        if (rank_result_banner_state == 2) {
            ++e->phase;
            e->frame = 16;
        }
        e->timer++;
        e->opacity = 0.9f + 0.05f * math_sin_angle16(e->timer * 1024);
        {
            float y = 108.0f, z = 637.0f;
            if (e->timer & 1) {
                if (e->counter < e->delay) {
                    font_text_set_uniform_scale(2.0f);
                    font_text_set_palette(7);
                    font_text_queue_append_string(152.0f, y, z, rank_result_up_text);
                } else {
                    font_text_set_uniform_scale(2.0f);
                    font_text_set_palette(7);
                    font_text_queue_append_string(176.0f, y, z, rank_result_down_text);
                }
            } else {
                if (e->counter < e->delay) {
                    font_text_set_uniform_scale(2.0f);
                    font_text_set_palette(1);
                    font_text_queue_append_string(152.0f, y, z, rank_result_up_text);
                } else {
                    font_text_set_uniform_scale(2.0f);
                    font_text_set_palette(4);
                    font_text_queue_append_string(176.0f, y, z, rank_result_down_text);
                }
            }
        }
        font_text_set_uniform_scale(1.0f);
        break;
    case 5:
        e->frame--;
        e->scale.x = -math_cos_angle16(e->frame * 1024) + 1.0f;
        e->scale.y = -math_cos_angle16(e->frame * 1024) + 1.0f;
        if (e->frame)
            break;
        ++e->phase;
        e->scale.y = 0.0f;
        e->scale.x = 0.0f;
        e->visible = 0;
    case 6:
        menu_sprite_release((char *)e);
        break;
    }
}
