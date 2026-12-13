/* @unit 0c155b7c-0c1564b0 @fill 00 -extra=a=400 */
#include "ps2_menu.h"
#include "ps2_actor.h"
#include "ps2_main_state.h"
/* Player HUD score/stone panel: the eight score digits (leading zeros hidden), the panel's drop-in, the
   held-stone indicators with their flashing and pulsing highlights, and the Power Change sequence. */
typedef struct Hud {
    char pad00;
    signed char column; /* 0x01 */
    signed char player; /* 0x02 */
    char pad03[20 - 3];
    signed char phase; /* 0x14 */
    char pad15[28 - 21];
    short timer; /* 0x1c */
    short pulse; /* 0x1e: 1 brightening, 0 dimming */
    char pad20[168 - 32];
    signed char active; /* 0xa8 */
    char pada9[196 - 169];
    HudSprite *part
        [18]; /* 0xc4: panel, stones 1-3, flash, gauge, digits 6-13, stone flashes 14-16, label 17 */
} Hud;
typedef GamePlayer Player;
extern Player player_table[4];
extern int hud_model_bank; /* sprite bank */
extern unsigned int game_frame_counter; /* frame counter */
extern PlayerSelectSlot player_selection_slots[4];
extern GameState game_state;
void object_destroy_and_unlink(Hud *);
int model_bank_bind_part_origin(HudSprite *, int, int, int);
int round_stage_selection_enabled(void);

void hud_score_stone_panel_update(Hud *e)
{
    HudSprite *m;
    int d, visible;
    enum {
        SHOW_ONES_PLACE = 1
    };
    if (e->phase > 2) {
        if (!player_table[e->player].busy) {
            if (round_stage_selection_enabled() && !game_state.score_hidden) {
                visible = 0;
                d = player_selection_slots[e->player].score / 10000000 % 10;
                if (d || visible) {
                    m = e->part[6];
                    visible = 1;
                    model_bank_bind_part_origin(m, d + 1, 17, hud_model_bank);
                    m->visible = visible;
                }
                d = player_selection_slots[e->player].score / 1000000 % 10;
                if (d || visible) {
                    m = e->part[7];
                    visible = 1;
                    model_bank_bind_part_origin(m, d + 1, 17, hud_model_bank);
                    m->visible = visible;
                }
                d = player_selection_slots[e->player].score / 100000 % 10;
                if (d || visible) {
                    m = e->part[8];
                    visible = 1;
                    model_bank_bind_part_origin(m, d + 1, 17, hud_model_bank);
                    m->visible = visible;
                }
                d = player_selection_slots[e->player].score / 10000 % 10;
                if (d || visible) {
                    m = e->part[9];
                    visible = 1;
                    model_bank_bind_part_origin(m, d + 1, 17, hud_model_bank);
                    m->visible = visible;
                }
                d = player_selection_slots[e->player].score / 1000 % 10;
                if (d || visible) {
                    m = e->part[10];
                    visible = 1;
                    model_bank_bind_part_origin(m, d + 1, 17, hud_model_bank);
                    m->visible = visible;
                }
                d = player_selection_slots[e->player].score / 100 % 10;
                if (d || visible) {
                    m = e->part[11];
                    visible = 1;
                    model_bank_bind_part_origin(m, d + 1, 17, hud_model_bank);
                    m->visible = visible;
                }
                d = player_selection_slots[e->player].score / 10 % 10;
                if (d || visible) {
                    m = e->part[12];
                    visible = 1;
                    model_bank_bind_part_origin(m, d + 1, 17, hud_model_bank);
                    m->visible = visible;
                }
                d = player_selection_slots[e->player].score % 10;
                if (d || SHOW_ONES_PLACE) {
                    m = e->part[13];
                    model_bank_bind_part_origin(m, d + 1, 17, hud_model_bank);
                    m->visible = 1;
                    m = e->part[0];
                    m->visible = 1;
                }
            }
        }
    }
    switch (e->phase) {
    case 0:
        e->part[0]->y -= 50.0f;
        e->part[1]->visible = 0;
        e->part[2]->visible = 0;
        e->part[3]->visible = 0;
        e->part[4]->visible = 0;
        e->part[5]->visible = 0;
        e->part[6]->y -= 50.0f;
        e->part[7]->y -= 50.0f;
        e->part[8]->y -= 50.0f;
        e->part[9]->y -= 50.0f;
        e->part[10]->y -= 50.0f;
        e->part[11]->y -= 50.0f;
        e->part[12]->y -= 50.0f;
        e->part[13]->y -= 50.0f;
        e->part[17]->y -= 50.0f;
        e->timer = e->player * 10 + 160;
        ++e->phase;
        break;
    case 1:
        if (--e->timer == 0) {
            e->active = 1;
            e->timer = 10;
            ++e->phase;
        }
        break;
    case 2:
        e->part[0]->y += 5.0f;
        e->part[6]->y += 5.0f;
        e->part[7]->y += 5.0f;
        e->part[8]->y += 5.0f;
        e->part[9]->y += 5.0f;
        e->part[10]->y += 5.0f;
        e->part[11]->y += 5.0f;
        e->part[12]->y += 5.0f;
        e->part[13]->y += 5.0f;
        e->part[17]->y += 5.0f;
        if (--e->timer == 0) {
            m = e->part[16];
            m->visible = 0;
            m->sx = 0.5f;
            m->sy = 0.5f;
            m->r = 0.0f;
            m->g = 0.0f;
            m->b = 0.0f;
            e->timer = 60;
            e->pulse = 1;
            e->part[0]->layer = 1;
            e->part[6]->layer = 1;
            e->part[7]->layer = 1;
            e->part[8]->layer = 1;
            e->part[9]->layer = 1;
            e->part[10]->layer = 1;
            e->part[11]->layer = 1;
            e->part[12]->layer = 1;
            e->part[13]->layer = 1;
            ++e->phase;
        }
        break;
    case 3:
        if (player_table[e->player].stones > 0) {
            m = e->part[1];
            model_bank_bind_part_origin(m, player_table[e->player].stone[0] + 3, 16,
                                        hud_model_bank);
            m->visible = 1;
            m = e->part[14];
            if (game_frame_counter & 1)
                m->visible = 1;
            else
                m->visible = 0;
            if (game_frame_counter & 2) {
                m->sx = 1.0f;
                m->sy = 1.0f;
            } else {
                m->sx = 0.7f;
                m->sy = 0.7f;
            }
            m->angle += 1638;
        } else {
            m = e->part[1];
            m->visible = 0;
            m = e->part[14];
            m->visible = 0;
        }
        if (player_table[e->player].stones > 1) {
            m = e->part[2];
            model_bank_bind_part_origin(m, player_table[e->player].stone[1] + 3, 16,
                                        hud_model_bank);
            m->visible = 1;
            m = e->part[15];
            if ((game_frame_counter & 1U) != 0U)
                m->visible = 1;
            else
                m->visible = 0;
            if (game_frame_counter & 2) {
                m->sx = 1.0f;
                m->sy = 1.0f;
            } else {
                m->sx = 0.7f;
                m->sy = 0.7f;
            }
            m->angle += 1638;
        } else {
            m = e->part[2];
            m->visible = 0;
            m = e->part[15];
            m->visible = 0;
        }
        if (player_table[e->player].stones == 2) {
            if (e->pulse) {
                m = e->part[16];
                m->visible = 1;
                m->sx += 0.003333333181f;
                m->sy += 0.003333333181f;
                m->r += 0.01666666754f;
                m->g += 0.01666666754f;
                m->b += 0.01666666754f;
                if (--e->timer == 0) {
                    e->timer = 60;
                    e->pulse = 0;
                }
            } else {
                m = e->part[16];
                m->visible = 1;
                m->sx -= 0.003333333181f;
                m->sy -= 0.003333333181f;
                m->r -= 0.01666666754f;
                m->g -= 0.01666666754f;
                m->b -= 0.01666666754f;
                if (--e->timer == 0) {
                    e->timer = 60;
                    e->pulse = 1;
                }
            }
        } else {
            m = e->part[16];
            m->visible = 0;
        }
        if (player_table[e->player].stones > 2) {
            m = e->part[3];
            model_bank_bind_part_origin(m, player_table[e->player].stone[2] + 3, 16,
                                        hud_model_bank);
            m->visible = 1;
        } else {
            m = e->part[3];
            m->visible = 0;
        }
        if (player_table[e->player].stones > 2) {
            m = e->part[14];
            m->visible = 0;
            m = e->part[15];
            m->visible = 0;
            m = e->part[16];
            m->visible = 0;
            m->r = 1.0f;
            m->g = 1.0f;
            m->b = 1.0f;
            e->timer = 12;
            ++e->phase;
        }
        break;
    case 4:
        e->part[1]->x += 1.0f;
        e->part[3]->x -= 1.0f;
        if (--e->timer == 0) {
            m = e->part[4];
            m->visible = 1;
            m->sx = 0.0f;
            m->sy = 0.0f;
            e->timer = 12;
            ++e->phase;
        }
        break;
    case 5:
        e->part[1]->x += 1.0f;
        e->part[3]->x -= 1.0f;
        e->part[4]->sx += 0.05f;
        e->part[4]->sy += 0.05f;
        e->part[4]->angle += 1664;
        if (--e->timer == 0) {
            e->part[1]->visible = 0;
            e->part[2]->visible = 0;
            e->part[3]->visible = 0;
            e->part[1]->x -= 24.0f;
            e->part[3]->x += 24.0f;
            e->timer = 12;
            ++e->phase;
        }
        break;
    case 6:
        e->part[4]->sx += 0.05f;
        e->part[4]->sy += 0.05f;
        e->part[4]->angle += 1664;
        if (--e->timer == 0) {
            e->part[4]->visible = 0;
            e->part[5]->visible = 1;
            ++e->phase;
        }
        break;
    case 7:
        m = e->part[16];
        m->visible = 1;
        if (game_frame_counter & 1) {
            m->sx = 1.0f;
            m->sy = 1.0f;
        } else {
            m->sx = 0.8f;
            m->sy = 0.8f;
        }
        e->part[5]->sx = player_table[e->player].power / 100.0f;
        if (!player_table[e->player].power_change) {
            m = e->part[16];
            m->visible = 0;
            m->sx = 0.5f;
            m->sy = 0.5f;
            m->r = 0.0f;
            m->g = 0.0f;
            m->b = 0.0f;
            e->timer = 60;
            e->pulse = 1;
            e->phase = 3;
        }
        break;
    default:
        object_destroy_and_unlink(e);
        break;
    }
}
