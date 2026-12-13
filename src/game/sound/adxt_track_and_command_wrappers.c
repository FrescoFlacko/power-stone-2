/* @unit 0c059c10-0c059d30 @fill 00 -extra=a=400 */
extern int adxt_track_grid[][3];
extern int adxt_track_index_map[];
extern unsigned char scene_state_mode1[];
typedef struct {
    int a, b, c, d, e;
} Entry20;
extern Entry20 adxt_track_entries[];
extern int adxt_track_entry_options[];
extern int adxt_track_entry_streams[];
void adxt_play_indexed_secondary_track(int);
void audio_schedule_delayed_track(int, int, int *, int);
void adxt_play_nonzero_track(int, int, int, int);
void adxt_stop_active_stream(int);
void audio_play_banked_sound(int, int);

void adxt_play_default_track(void)
{
    adxt_play_indexed_secondary_track(0);
}

void adxt_play_track_from_grid(int row, int column)
{
    if (adxt_track_grid[row][column] >= 0 && *(unsigned char *)&scene_state_mode1 != 1)
        adxt_play_indexed_secondary_track(adxt_track_grid[row][column]);
}

void adxt_play_track_from_index(int index)
{
    adxt_play_indexed_secondary_track(adxt_track_index_map[index]);
}

void audio_queue_single_word_command(int value, int arg)
{
    int word = value;
    audio_schedule_delayed_track(1, arg, &word, 1);
}

void adxt_play_track_from_entry(int index, int arg)
{
    adxt_play_nonzero_track(adxt_track_entries[index].d, adxt_track_entries[index].b,
                            adxt_track_entries[index].e, arg);
}

int adxt_get_entry_option(int index)
{
    return adxt_track_entry_options[index * 5];
}

int adxt_get_entry_channel(int index)
{
    return adxt_track_entry_streams[index * 5];
}

void audio_queue_two_word_command(int first, int second, int command)
{
    int words[2];
    words[0] = first;
    words[1] = second;
    audio_schedule_delayed_track(0, command, words, 2);
}

void adxt_stop_entry_channel(int index)
{
    adxt_stop_active_stream(adxt_track_entry_streams[index * 5]);
}

void audio_send_indexed_command_pair(int a, int b)
{
    audio_play_banked_sound(a, b);
}
