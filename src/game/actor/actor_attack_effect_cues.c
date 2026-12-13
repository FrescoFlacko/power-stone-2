/* @unit 0c0a2e68-0c0a3056 @fill 00 */
#include "ps2_actor_cues.h"

/* Move sound cues by move id: the swing sound and the voice line each move plays. */

extern void player_sfx_play_on_model_level(ActorCueView *, int, int);
extern void player_voice_play_on_model_level(ActorCueView *, int, int);

void actor_attach_move_effect_cues(ActorCueView *p)
{
    if (p->cue_mute == -1)
        return;
    switch (p->motion) {
    case 0x100:
        player_sfx_play_on_model_level(p, 5, 7);
        break;
    case 0x101:
        player_sfx_play_on_model_level(p, 9, 8);
        break;
    case 0x102:
        player_sfx_play_on_model_level(p, 8, 9);
        break;
    case 0x103:
        player_sfx_play_on_model_level(p, 13, 10);
        break;
    case 0x10a:
        player_sfx_play_on_model_level(p, 5, 7);
        break;
    case 0x10b:
        player_sfx_play_on_model_level(p, 5, 10);
        break;
    case 0x109:
        player_sfx_play_on_model_level(p, 5, 9);
        break;
    case 0x108:
        player_sfx_play_on_model_level(p, 5, 9);
        break;
    case 0x104:
        player_sfx_play_on_model_level(p, 5, 7);
        break;
    case 0x105:
        player_sfx_play_on_model_level(p, 9, 8);
        break;
    case 0x107:
        player_sfx_play_on_model_level(p, 11, 9);
        break;
    case 0x106:
        player_sfx_play_on_model_level(p, 12, 10);
        break;
    case 0x606:
        player_sfx_play_on_model_level(p, 11, 7);
        player_sfx_play_on_model_level(p, 37, 7);
        player_sfx_play_on_model_level(p, 62, 7);
        break;
    }
    switch (p->motion) {
    case 0x100:
        player_voice_play_on_model_level(p, 10, 0);
        break;
    case 0x101:
        player_voice_play_on_model_level(p, 10, 1);
        break;
    case 0x102:
        player_voice_play_on_model_level(p, 8, 2);
        break;
    case 0x103:
        player_voice_play_on_model_level(p, 14, 2);
        break;
    case 0x104:
        player_voice_play_on_model_level(p, 10, 0);
        break;
    case 0x105:
        player_voice_play_on_model_level(p, 10, 1);
        break;
    case 0x107:
        player_voice_play_on_model_level(p, 12, 2);
        break;
    case 0x106:
        player_voice_play_on_model_level(p, 10, 2);
        break;
    case 0x10a:
        player_voice_play_on_model_level(p, 10, 0);
        break;
    case 0x10b:
        player_voice_play_on_model_level(p, 10, 2);
        break;
    case 0x109:
        player_voice_play_on_model_level(p, 10, 2);
        break;
    case 0x108:
        player_voice_play_on_model_level(p, 10, 2);
        break;
    case 0x600:
        player_voice_play_on_model_level(p, 0, 19);
        player_voice_play_on_model_level(p, 10, 52);
        player_voice_play_on_model_level(p, 64, 52);
        break;
    case 0x601:
        player_voice_play_on_model_level(p, 0, 28);
        break;
    case 0x602:
        player_voice_play_on_model_level(p, 0, 19);
        break;
    }
}
