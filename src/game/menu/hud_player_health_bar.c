/* @unit 0c155104-0c15597a @fill 00 -extra=a=400 */
#include "ps2_menu.h"
#include "ps2_actor.h"
/* GamePlayer HUD: allocate a player's portrait, name and health-bar sprites, and animate the health bar
   (delayed damage/healing trails and the change highlight) from the player's health. */
typedef struct Hud {
    char pad00;
    signed char column; /* 0x01 */
    signed char player; /* 0x02 */
    char pad03;
    void (*update)(struct Hud *); /* 0x04 */
    char pad08[20 - 8];
    signed char phase; /* 0x14 */
    char pad15[28 - 21];
    short timer; /* 0x1c */
    char pad1e[34 - 30];
    short slot; /* 0x22 */
    char pad24[40 - 36];
    float x, y, z; /* 0x28 */
    char pad34[64 - 52];
    float sx, sy, sz; /* 0x40 */
    char pad4c[168 - 76];
    signed char active; /* 0xa8 */
    signed char kind; /* 0xa9 */
    short layer; /* 0xaa */
    short depth; /* 0xac */
    char padae[196 - 174];
    HudSprite *part[6]; /* 0xc4 */
} Hud;
extern GamePlayer player_table[4];
extern int hud_model_bank; /* sprite bank */
extern int game_frame_counter; /* frame counter */
extern unsigned char game_country_code;
#define SECOND_COSTUME game_country_code
extern float hud_health_change_delay[4]; /* change delay */
extern float hud_health_last_seen[4]; /* health last seen */
extern float hud_health_trailing[4]; /* trailing (shown) health */
extern float hud_health_before_change[4]; /* health before the change */
extern float hud_health_front_bar[4]; /* front bar */
extern float hud_health_back_bar[4]; /* back bar */
extern float hud_health_bar[4]; /* bar */
Hud *object_create_with_initializer(int, int, int);
void object_destroy_and_unlink(Hud *);
int model_bank_bind_single_part(HudSprite *, int, int, int);
void hud_tick_portrait_name_animation(Hud *);

void hud_spawn_player_portrait_health_bar(int player, int slot)
{
    Hud *e;
    HudSprite *m;
    GamePlayer *p;
    float x, x2;
    int index;
    if ((e = object_create_with_initializer(8, 0, 5)) == 0)
        return;
    e->update = hud_tick_portrait_name_animation;
    e->column = -1;
    e->player = player;
    e->slot = slot;
    e->x /= 320.0f;
    e->y /= 320.0f;
    e->z = -2.0f;
    e->sx = e->sy = 0.003125f;
    e->sz = 1.5625e-9f;
    e->depth = 31;
    e->kind = 33;
    m = e->part[0];
    model_bank_bind_single_part(m, (p = &player_table[player])->team * 3, 20, hud_model_bank);
    m->visible = 1;
    m->layer = 31;
    m->x = x = (float)slot * 159.0f - 280.0f;
    m->y = -192.0f;
    m = e->part[1];
    model_bank_bind_single_part(m, p->kind, 19, hud_model_bank);
    m->visible = 1;
    m->layer = 31;
    m->x = x;
    m->y = -192.0f;
    m->z = 10000.0f;
    m = e->part[2];
    index = p->kind;
    if (SECOND_COSTUME && !index)
        index = 16;
    model_bank_bind_single_part(m, index, 18, hud_model_bank);
    m->visible = 1;
    m->layer = 31;
    m->x = x2 = (float)slot * 159.0f - 280.0f;
    m->y = -217.0f;
    m->z = 10000.0f;
    m = e->part[3];
    model_bank_bind_single_part(m, player * 3 + 2, 20, hud_model_bank);
    m->visible = 1;
    m->layer = 31;
    m->x = (float)slot * 159.0f - 296.0f;
    m->y = -170.0f;
    m->z = 10000.0f;
    m = e->part[4];
    model_bank_bind_single_part(m, 6, 21, hud_model_bank);
    m->visible = 1;
    m->layer = 31;
    m->x = x2;
    m->y = -192.0f;
    m->z = 40000.0f;
    if (0U) {
        m->x = (float)slot * 159.0f - 280.0f + p->health;
    }
}

/* manual: maintain delayed damage/healing trails and the health-change highlight. */
void hud_tick_health_bar_trails(Hud *e)
{
    switch (e->phase) {
    case 0:
        e->part[0]->sx = 0.0f;
        e->part[1]->sx = 0.0f;
        e->part[2]->sx = 0.0f;
        e->part[3]->sx = 0.0f;
        e->part[4]->r = 0.0f;
        e->part[4]->g = 0.0f;
        e->part[4]->b = 0.0f;
        e->timer = 60;
        ++e->phase;
        break;
    case 1:
        if (--e->timer == 0) {
            e->active = 1;
            e->timer = 100;
            ++e->phase;
        }
        break;
    case 2:
        e->part[0]->sx += 0.01f;
        e->part[1]->sx += 0.01f;
        e->part[2]->sx += 0.01f;
        e->part[3]->sx += 0.01f;
        if (--e->timer == 0) {
            e->part[0]->sx = 1.0f;
            e->part[1]->sx = 1.0f;
            e->part[2]->sx = 1.0f;
            e->part[3]->sx = 1.0f;
            hud_health_change_delay[e->player] = 0.0f;
            hud_health_last_seen[e->player] = player_table[e->player].health;
            hud_health_trailing[e->player] = player_table[e->player].health;
            hud_health_before_change[e->player] = player_table[e->player].health;
            hud_health_front_bar[e->player] = player_table[e->player].health;
            hud_health_back_bar[e->player] = player_table[e->player].health;
            hud_health_bar[e->player] = player_table[e->player].health;
            e->part[0]->layer = 1;
            ++e->phase;
        }
        break;
    case 3:
        if (hud_health_last_seen[e->player] != player_table[e->player].health) {
            hud_health_change_delay[e->player] = 60.0f;
            if (hud_health_last_seen[e->player] > player_table[e->player].health) {
                hud_health_before_change[e->player] = hud_health_last_seen[e->player];
                hud_health_trailing[e->player] = hud_health_last_seen[e->player];
                hud_health_last_seen[e->player] = player_table[e->player].health;
                hud_health_front_bar[e->player] = hud_health_last_seen[e->player];
                hud_health_back_bar[e->player] = hud_health_trailing[e->player];
                hud_health_bar[e->player] = hud_health_last_seen[e->player];
            }
            if (hud_health_last_seen[e->player] < player_table[e->player].health) {
                hud_health_before_change[e->player] = hud_health_last_seen[e->player];
                hud_health_trailing[e->player] = hud_health_last_seen[e->player];
                hud_health_last_seen[e->player] = player_table[e->player].health;
                hud_health_front_bar[e->player] = hud_health_trailing[e->player];
                hud_health_back_bar[e->player] = hud_health_trailing[e->player];
                hud_health_bar[e->player] = hud_health_last_seen[e->player];
            }
        }
        if (hud_health_change_delay[e->player] > 0.0f)
            hud_health_change_delay[e->player]--;
        else if (hud_health_trailing[e->player] != hud_health_last_seen[e->player]) {
            if (hud_health_last_seen[e->player] < hud_health_before_change[e->player]) {
                if (hud_health_trailing[e->player] < hud_health_last_seen[e->player] + 3.0f)
                    hud_health_trailing[e->player] = hud_health_last_seen[e->player];
                else
                    hud_health_trailing[e->player] -= 3.0f;
                hud_health_back_bar[e->player] = hud_health_trailing[e->player];
            }
            if (hud_health_last_seen[e->player] > hud_health_before_change[e->player]) {
                if (hud_health_trailing[e->player] > hud_health_last_seen[e->player] - 3.0f)
                    hud_health_trailing[e->player] = hud_health_last_seen[e->player];
                else
                    hud_health_trailing[e->player] += 3.0f;
                hud_health_front_bar[e->player] = hud_health_trailing[e->player];
            }
        }
        if (hud_health_trailing[e->player] != hud_health_last_seen[e->player]) {
            if (hud_health_last_seen[e->player] < hud_health_before_change[e->player]) {
                if (e->part[4]->r > 0.0f) {
                    e->part[4]->r -= 0.1f;
                    e->part[4]->g -= 0.1f;
                    e->part[4]->b -= 0.1f;
                    if (e->part[4]->r < 0.0f) {
                        e->part[4]->r = 0.0f;
                        e->part[4]->g = 0.0f;
                        e->part[4]->b = 0.0f;
                    }
                }
            }
            if (hud_health_last_seen[e->player] > hud_health_before_change[e->player]) {
                if (e->part[4]->r < 1.0f) {
                    e->part[4]->r += 0.1f;
                    e->part[4]->g += 0.1f;
                    e->part[4]->b += 0.1f;
                    if (e->part[4]->r > 1.0f) {
                        e->part[4]->r = 1.0f;
                        e->part[4]->g = 1.0f;
                        e->part[4]->b = 1.0f;
                    }
                }
            }
        } else if (e->part[4]->r > 0.0f) {
            e->part[4]->r -= 0.1f;
            e->part[4]->g -= 0.1f;
            e->part[4]->b -= 0.1f;
            if (e->part[4]->r < 0.0f) {
                e->part[4]->r = 0.0f;
                e->part[4]->g = 0.0f;
                e->part[4]->b = 0.0f;
            }
        }
        if (e->part[4]->r == 0.0f) {
            e->part[4]->visible = 0;
            e->part[5]->visible = 0;
        } else {
            e->part[4]->visible = 1;
            e->part[5]->visible = 1;
        }
        e->part[1]->sx = hud_health_front_bar[e->player] / 1000.0f * 71.0f / 100.0f + 0.29f;
        e->part[2]->sx = hud_health_back_bar[e->player] / 1000.0f * 71.0f / 100.0f + 0.29f;
        e->part[3]->sx = hud_health_bar[e->player] / 1000.0f * 71.0f / 100.0f + 0.29f;
        e->part[4]->x =
            (float)e->column * 159.0f + hud_health_front_bar[e->player] / 1000.0f * 70.0f - 249.0f;
        e->part[4]->angle += 546;
        if (((unsigned int)game_frame_counter & 1U) != 0) {
            e->part[5]->sx = 1.0f;
            e->part[5]->sy = 1.0f;
        } else {
            e->part[5]->sx = 0.8f;
            e->part[5]->sy = 0.8f;
        }
        break;
    default:
        object_destroy_and_unlink(e);
        break;
    }
}
