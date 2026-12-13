/* @unit 0c0385e0-0c038980 @fill 00 -extra=a=400 */
#include "ps2_types.h"

typedef struct {
    float time;
    int type;
    int value;
    int reserved;
} TimelineEvent;
typedef struct {
    TimelineEvent *events;
    int index;
    int count;
} Timeline;
typedef struct {
    int key;
    TimelineEvent *data;
    int duration;
} ActorSound;
typedef struct {
    ActorSound *entries;
    int count;
} ActorSoundBank;
typedef struct {
    signed char visible;
    char pad1[139];
    float frame;
} Model;
typedef struct {
    char pad[56];
    Model *part_a;
    Model *part_b;
    char gap[4];
    Model *part_c;
    Model *part_d;
} ActorParts;
/* Fighter view: the sound timeline sits at +0x38cc, which ps2_actor.h leaves as padding. */
typedef struct {
    char pad0;
    signed char player;
    signed char kind;
    char pad3[193];
    ActorParts parts;
    char pad272[8];
    Model *clock;
    char pad284[25];
    signed char sound_mode;
    char pad310[42];
    float health;
    char pad356[737];
    signed char shade;
    signed char variant[2];
    char pad1096[13010];
    signed char form;
    char pad14107[433];
    Timeline timeline;
} Actor;
extern int actor_timeline_voice_ids[];
extern int actor_timeline_cycle_index;
extern int actor_cycled_voice_ids_alt[2];
extern int actor_cycled_voice_ids[4];
extern int actor_timeline_normal_sounds[][4][2][2];
extern int actor_timeline_alternate_sounds[][4][2][2];
extern ActorSoundBank *actor_sound_timeline_tables[];
extern ActorSound actor_indexed_sound_timelines[];
extern void player_sfx_play(int player, int value);
extern void player_voice_play(Actor *actor, int value);
extern void player_env_cue_play_bank2(int player, int mode, int value);
extern void player_env_cue_play_bank1(int player, int mode);
extern void player_env_cue_play_bank0(int player, int mode);
void actor_tick_timeline_events(Actor *actor);
void actor_select_sound_timeline(Actor *actor, int common, int kind, int key);
void actor_install_sound_timeline(Actor *actor, ActorSound *sound);
void actor_install_indexed_timeline(Actor *actor, int index);

void actor_tick_timeline_events(Actor *actor)
{
    TimelineEvent *event;
    int value;
    int cycle;
    int *cycle_index;
    int disabled;
    void (*play_voice)(Actor *, int);
    void (*play0)(int, int);
    void (*play2)(int, int, int);
    if (actor->timeline.count < 0)
        return;
    if (actor->timeline.index >= actor->timeline.count)
        return;
    play0 = player_env_cue_play_bank0;
    play2 = player_env_cue_play_bank2;
    disabled = 0;
    while (0U)
        actor->shade = disabled;
    cycle_index = &actor_timeline_cycle_index;
    play_voice = player_voice_play;
    if (0U) {
        play_voice(actor, 5);
        play_voice(actor, 5);
        play_voice(actor, 5);
        play_voice(actor, 5);
        play_voice(actor, 5);
        play_voice(actor, 5);
        play_voice(actor, 5);
        play_voice(actor, 5);
        play_voice(actor, 5);
    }
    do {
        event = &actor->timeline.events[actor->timeline.index];
        if (actor->clock->frame < event->time)
            return;
        {
            char *normal = (char *)actor_timeline_normal_sounds;
            char *alternate = (char *)actor_timeline_alternate_sounds;
            if (0U)
                actor->shade = *normal;
            switch ((unsigned int)event->type) {
            case 0:
                player_sfx_play(actor->player, event->value);
                break;
            case 1:
                play_voice(actor, event->value);
                break;
            case 2:
                if ((actor->kind == 10) && actor->form)
                    play_voice(actor, actor_timeline_voice_ids[event->value]);
                else
                    play_voice(actor, event->value);
                break;
            case 3:
                if (!(actor->health > 0.0f))
                    return;
                *cycle_index = *cycle_index + 1;
                *cycle_index = *cycle_index & 3;
                cycle = *cycle_index;
                if ((actor->kind == 10) && actor->form)
                    play_voice(actor, actor_cycled_voice_ids_alt[cycle & 1]);
                else
                    play_voice(actor, actor_cycled_voice_ids[cycle]);
                break;
            case 4:
                if (!(actor->health > 0.0f))
                    return;
                play_voice(actor, 5);
                break;
            case 5: {
                if (actor->sound_mode)
                    play2(actor->player, actor->sound_mode, event->value);
                else
                    play2(actor->player, 5, event->value);
                break;
            }
            case 6: {
                if (actor->sound_mode)
                    player_env_cue_play_bank1(actor->player, actor->sound_mode);
                else
                    player_env_cue_play_bank1(actor->player, 5);
                break;
            }
            case 7: {
                if (actor->sound_mode)
                    play0(actor->player, actor->sound_mode);
                else
                    play0(actor->player, 5);
                break;
            }
            case 8:
                switch (event->value) {
                case 16:
                case 17:
                case 18:
                case 19:
                    actor->variant[0] =
                        *((int *)((((normal + (actor->kind * 64)) + ((event->value - 16) * 16)) +
                                   (actor->form * 8)) +
                                  (0 * 4)));
                    break;
                case 32:
                case 33:
                case 34:
                case 35:
                    actor->variant[0] =
                        *((int *)((((alternate + (actor->kind * 64)) + ((event->value - 16) * 16)) +
                                   (actor->form * 8)) +
                                  (0 * 4)));
                    break;
                default:
                    actor->variant[0] = event->value;
                    break;
                }
                break;
            case 9:
                switch (event->value) {
                case 16:
                case 17:
                case 18:
                case 19:
                    actor->variant[1] =
                        *((int *)((((normal + (actor->kind * 64)) + ((event->value - 16) * 16)) +
                                   (actor->form * 8)) +
                                  (1 * 4)));
                    break;
                case 32:
                case 33:
                case 34:
                case 35:
                    actor->variant[1] = *(
                        (long *)((((alternate + (actor->kind * 64)) + ((event->value - 16) * 16)) +
                                  (actor->form * 8)) +
                                 (1 * 4)));
                    break;
                default:
                    *(actor->variant + 1) = event->value;
                    break;
                }
                break;
            case 10:
                actor->shade = event->value;
                break;
            case 11: {
                ActorParts *parts = &actor->parts;
                if (0U)
                    parts = 0;
                parts->part_b->visible = parts->part_d->visible = disabled;
                break;
            }
            case 12:
                if ((actor->kind == 10) && (!actor->form)) {
                    ActorParts *parts = &actor->parts;
                    if (0U)
                        parts = 0;
                    parts->part_b->visible = parts->part_d->visible = parts->part_a->visible =
                        parts->part_c->visible = disabled;
                }
                break;
            }
        }
        actor->timeline.index++;
    } while (actor->timeline.index < actor->timeline.count);
    if (0U) {
        *cycle_index = 37;
        *cycle_index = 37;
        *cycle_index = 37;
        *cycle_index = 37;
        *cycle_index = 37;
        *cycle_index = 37;
        *cycle_index = 37;

        *cycle_index = 37;
        *cycle_index = 37;
        *cycle_index = 37;
        actor->shade = 37;
        play0(actor->player, 5);
        play2(actor->player, 5, 37);
        play2(actor->player, 5, 37);
    }
}

void actor_select_sound_timeline(Actor *actor, int common, int kind, int key)
{
    ActorSoundBank *table;
    ActorSoundBank *bank;
    ActorSound *entry;
    int index;
    int count;
    if (common < 0)
        table = actor_sound_timeline_tables[0];
    else
        table = actor_sound_timeline_tables[actor->kind + 1];
    kind = (int)(table + kind);
    bank = (ActorSoundBank *)kind;
    (void)&bank;
    count = bank->count;
    entry = ((ActorSoundBank *)kind)->entries;
    index = 0;
    while (index < count) {
        if (key == entry->key) {
            actor->timeline.events = entry->data;
            actor->timeline.index = 0;
            actor->timeline.count = entry->duration;
            return;
        }
        ++index, ++entry;
    }
    actor->timeline.events = 0;
    actor->timeline.index = 0;
    actor->timeline.count = 0;
}

void actor_install_sound_timeline(Actor *actor, ActorSound *sound)
{
    actor->timeline.events = sound->data;
    actor->timeline.index = 0;
    actor->timeline.count = sound->duration;
}

void actor_install_indexed_timeline(Actor *actor, int index)
{
    actor_install_sound_timeline(actor, &actor_indexed_sound_timelines[index]);
}
