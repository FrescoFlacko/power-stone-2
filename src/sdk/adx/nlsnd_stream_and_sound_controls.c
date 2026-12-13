/* @unit 0c2dc594-0c2dcc4a @fill 00 */
/* Declarations from src/sdk_c2c2992.c. */
typedef unsigned char U8;
extern void nlsnd_stream_init_header(void *);
extern void nlsnd_stream_start_channel(int);
typedef struct { int reserved; void *buffer; } PortStream;
typedef struct {
    void *vtable;
    U8 used, configured;
    short port;
    int channels, mode, volume, pan, active;
    PortStream *sound;
    int sample_word, reserved36, sample_size;
    int dma0[2], dma1[2];
    int f60, stereo_pan[2], f72, f76, f80, f84;
    short f88, f90;
    int f92;
    signed char last_configured;
    char reserved_after[3];
    int header_size;
} SoundPort;

typedef struct {
    int reserved;
    void *handle;
} StreamHandle;

typedef struct {
    char reserved00[5];
    char ready;
    short sample_id;
    char reserved08[8];
    int mode, rate, kind;
    StreamHandle *stream;
    char reserved20[28];
    int volume;
    int pan[2];
    int quartet, quartet_level;
    int pitch, fraction;
    short filter_a, filter_b;
    int envelope;
    int reserved60;
    int header_size;
} Sound;

extern const signed char nlsnd_sample_rate_shift_table[];
extern const char mwsnd_err_header_info[];
extern void nlsnd_header_set_packed_bits(void *, int, int);
extern int sound_stream_get_channel_rate(int);
extern int sound_stream_get_channel_bits(int);
extern void format_selector_set_mode_byte(void *, int);
extern void nlsnd_stream_set_channel_volume(void *, int, int);
extern void nlsnd_stream_set_subchannel_volume(int, int, int);
extern int nlsnd_header_query_field(unsigned char *, int, short);
extern void sound_sample_set_channel_pan(void *, int, int);
extern void nlsnd_stream_set_subchannel_pan(int, int, int);
extern void format_selector_write_mode_quartet(void *, int, int);
extern void nlsnd_stream_set_effect_params(int, int, int);
extern void nlsnd_stream_set_channel_filter(int, int);
extern void nlsnd_stream_set_channel_resonance(int, int);
extern void nlsnd_stream_set_channel_lfo(int, int, int);
extern void nlsnd_header_fill_channel_flags(void *, int);
extern int nlsndStreamGetHdInfo(int, int *);
extern void middleware_mw_rna_err_call_func(const char *, ...);
extern void *memcpy(void *, const void *, unsigned int);
extern void sound_stream_set_channel_header(int, void *);

void nlsnd_sound_set_sample_rate(void *, int);
void nlsnd_sound_set_format_mode(void *, int);
void nlsnd_sound_set_volume(void *, int);
void nlsnd_sound_set_pan(void *, int, int);
void nlsnd_sound_set_extended_parameter(void *, int, int, int);
void nlsnd_stream_set_selector_mode(void *, int);
void nlsnd_stream_stop_channel(short);
int sound_stream_get_channel_word(short, short, int *);
void sound_format_set_selector_bits(void *, short);
int sound_stream_get_play_position(short);

/* From src/sdk_c2c2992.c. */
void nlsnd_stream_start_playback(SoundPort *port)
{
    int delay;
    void *object;
    if ((object = port, port->configured) == 0) {
        nlsnd_stream_init_header(port->sound->buffer);
        nlsnd_sound_set_sample_rate(object, port->pan);
        nlsnd_sound_set_format_mode(object, port->volume);
        nlsnd_stream_set_selector_mode(object, port->mode);
        nlsnd_sound_set_volume(object, port->f60);
        nlsnd_sound_set_pan(object, 0, port->stereo_pan[0]);
        nlsnd_sound_set_pan(object, 1, port->stereo_pan[1]);
        nlsnd_sound_set_extended_parameter(object, 0, port->f72, port->f76);
        nlsnd_sound_set_extended_parameter(object, 1, port->f80, port->f84);
        nlsnd_sound_set_extended_parameter(object, 3, port->f88, port->f90);
        nlsnd_sound_set_extended_parameter(object, 2, port->f92, 0);
    }
    for (delay = 10000; --delay != 0;) {}
    sound_stream_set_channel_header(port->port, port->sound->buffer);
    nlsnd_stream_start_channel(port->port);
    port->active = 1;
}

/* From src/gen_d.c. */
void nlsnd_stream_stop_playback(SoundPort *port)
{
    nlsnd_stream_stop_channel(port->port);
    port->last_configured = port->configured;
    port->configured = 0;
    port->active = 0;
}


/* From src/gen_cg.c. */
int nlsnd_stream_query_sample_span(SoundPort *port)
{
    int size;
    port->sample_word = sound_stream_get_channel_word(port->port, 0, &size);
    port->sample_size = size;
    return (size / port->volume) << 3;
}


/* From src/gen_de.c. */
void nlsnd_stream_set_selector_mode(void *object, int value)
{
    SoundPort *port = object;
    int mode = value;
    port->mode = (value = mode);
    sound_format_set_selector_bits(port->sound->buffer, value);
}


/* From src/gen_db.c. */
int nlsnd_stream_get_play_position(SoundPort *port) { return sound_stream_get_play_position(port->port); }


void nlsnd_sound_set_sample_rate(void *object, int rate)
{
    Sound *s = object;
    int shift;
    int frequency;
    int fraction;

    shift = nlsnd_sample_rate_shift_table[44100 / (rate + 1)];
    frequency = 44100 >> shift;
    fraction = ((rate - frequency) << 10) / frequency;
    nlsnd_header_set_packed_bits(s->stream->handle, -shift & 15, fraction & 1023);
    s->rate = rate;
}

void nlsnd_sound_refresh_rate(void *object)
{
    Sound *s = object;
    s->rate = sound_stream_get_channel_rate(s->sample_id);
}

void nlsnd_sound_set_format_mode(void *object, int mode)
{
    Sound *s = object;
    format_selector_set_mode_byte(s->stream->handle, mode);
    s->mode = mode;
}

void nlsnd_sound_refresh_mode(void *object)
{
    Sound *s = object;
    s->mode = sound_stream_get_channel_bits(s->sample_id);
}

void nlsnd_sound_set_volume(void *object, int value)
{
    Sound *s = object;
    int volume;
    int step;

    s->volume = value;
    if (value <= -959) volume = 0;
    else if (value >= 0) volume = 127;
    else {
        step = (value * 255 - 128) / -959;
        volume = 127 - step * 2;
        if (volume > 127) volume = 127;
        else if (volume < 0) volume = 0;
    }
    if (s->kind == 0) {
        nlsnd_stream_set_channel_volume(s->stream->handle, 0, volume);
        nlsnd_stream_set_channel_volume(s->stream->handle, 1, volume);
    } else {
        nlsnd_stream_set_subchannel_volume(s->sample_id, 0, volume);
        nlsnd_stream_set_subchannel_volume(s->sample_id, 1, volume);
    }
}

/* Private call domain: the six ROM callers supply requests 5 through 10. */
int nlsnd_sound_query_param(Sound *s, int request, int value)
{
    Sound *sound = s;
    int argument = value;
    return nlsnd_header_query_field(sound->stream->handle, request, argument);
}

int nlsnd_sound_get_volume(void *object)
{
    Sound *s = object;
    int value;

    value = nlsnd_sound_query_param(s, 5, 0);
    if (value <= 0) value = -959;
    else if (value >= 127) value = 0;
    else {
        int distance = 127;
        distance -= value;
        value = (128 - (distance / 2) * 959) / 255;
    }
    s->volume = value;
    return value;
}

void nlsnd_sound_set_pan(void *object, int channel, int pan)
{
    register Sound *s;
    register int encoded;
    int ch = channel;
    s = object;

    s->pan[ch] = pan;
    if (pan < 0) encoded = 16 | -pan;
    else encoded = pan;
    if (s->kind == 0) sound_sample_set_channel_pan(s->stream->handle, ch, encoded);
    else nlsnd_stream_set_subchannel_pan(s->sample_id, ch, encoded);
}

int nlsnd_sound_get_pan(void *object, int channel)
{
    Sound *s = object;
    s->pan[channel] = nlsnd_sound_query_param(s, 6, channel);
    return s->pan[channel];
}

void nlsnd_sound_set_quartet_level(void *object, int value, int level)
{
    int v = value;
    Sound *s = object;
    int encoded;

    s->quartet = v;
    s->quartet_level = level;
    if (level < -42) encoded = 0;
    else if (level >= 0) encoded = 15;
    else encoded = level / 3 + 15;
    if (s->kind == 0) format_selector_write_mode_quartet(s->stream->handle, v, encoded);
    else nlsnd_stream_set_effect_params(s->sample_id, v, encoded);
}

void nlsnd_sound_get_quartet_level(void *object, int *value, int *level)
{
    Sound *s = object;
    int quartet;
    int encoded;

    quartet = nlsnd_sound_query_param(s, 7, 0);
    encoded = nlsnd_sound_query_param(s, 8, 0);
    if (encoded <= 0) *level = -45;
    else if (encoded >= 15) *level = 0;
    else *level = (encoded - 15) * 3;
    s->quartet = *value = quartet;
    s->quartet_level = *level;
}

void nlsnd_sound_set_pitch(void *object, int pitch, int fraction)
{
    register Sound *s = object;
    int p;
    int f;
    if (63 <= pitch) pitch = 63;
    if (pitch <= -64) pitch = -64;
    s->pitch = pitch;
    p = pitch;
    if (fraction >= 99) fraction = 99;
    if (fraction <= -99) fraction = -99;
    s->fraction = fraction;
    f = fraction * 64 / 100;
    nlsnd_stream_set_channel_filter(s->sample_id, p);
    nlsnd_stream_set_channel_resonance(s->sample_id, f);
}

void mwlSbGetPitch(Sound *s, int *notes, int *cents) { *notes = s->pitch; *cents = s->fraction; }

void nlsnd_sound_set_filter_values(void *object, int a, int b)
{
    int y = b;
    int x = a;
    Sound *s = object;
    s->filter_a = x;
    s->filter_b = y;
        if (!(x > 0)) x = 0;
    else { int high = 127; if (x >= high) x = high; }
    if (!(y > 0)) y = 0;
    else if (y >= 31) y = 31;
    nlsnd_stream_set_channel_lfo(s->sample_id, x, y);
}


void nlsnd_sound_get_filter_values(void *object, int *a, int *b)
{
    Sound *s = object;
    s->filter_a = nlsnd_sound_query_param(s, 9, 0);
    s->filter_b = nlsnd_sound_query_param(s, 10, 0);
    *a = s->filter_a;
    *b = s->filter_b;
}

void nlsnd_sound_set_envelope_level(void *object, int level)
{
    Sound *s = object;
    int encoded;

    s->envelope = level;
    if (level < -42) encoded = 0;
    else if (level >= 0) encoded = 15;
    else encoded = level / 3 + 15;
    if (s->kind == 0) nlsnd_header_fill_channel_flags(s->stream->handle, encoded);
}

int nlsnd_sound_get_envelope_level(Sound *s)
{
    return s->envelope;
}

void nlsnd_sound_load_stream_header(void *object, int id)
{
    Sound *s = object;
    int size;
    int header;

    if (id == 0) {
        s->ready = 0;
        return;
    }
    header = nlsndStreamGetHdInfo(id, &size);
    if (header == 0) middleware_mw_rna_err_call_func(mwsnd_err_header_info);
    memcpy(s->stream->handle, (void *)header, size);
    sound_stream_set_channel_header(s->sample_id, s->stream->handle);
    s->header_size = size;
    s->ready = 1;
}

int nlsnd_sound_get_header_size(Sound *s)
{
    return s->header_size;
}

void nlsnd_sound_set_extended_parameter(void *s, int kind, int a, int b)
{
    if (kind == 0) nlsnd_sound_set_quartet_level(s, a, b);
    else if (kind == 1) nlsnd_sound_set_pitch(s, a, b);
    else if (kind == 2) nlsnd_sound_set_envelope_level(s, a);
    else if (kind == 3) nlsnd_sound_set_filter_values(s, a, b);
    else if (kind == 4) nlsnd_sound_load_stream_header(s, a);
}

void nlsnd_sound_get_extended_parameter(Sound *s, int kind, int *first, int *second)
{
    if (kind == 0) {
        nlsnd_sound_get_quartet_level(s, first, second);
        return;
    } else if (kind == 1) {
        mwlSbGetPitch(s, first, second);
        return;
    } else if (kind == 2) {
        *first = nlsnd_sound_get_envelope_level(s);
        *second = 0;
        return;
    } else if (kind == 3) {
        nlsnd_sound_get_filter_values(s, first, second);
        return;
    } else if (kind == 4) {
        *first = nlsnd_sound_get_header_size(s);
    } else {
        *first = 0;
    }
    *second = 0;
}
