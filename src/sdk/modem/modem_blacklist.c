/* @unit 0c2cf974-0c2d0c0c @fill 00 @shc 5.0r26 -extra=a=400 */
/* Katana modem.lib bl.c, the dial blacklist: an older revision of SA2's sdk/modem/bl.c that keeps its own
 * day/hour/minute/second clock, ticked from a 1 s timer, in place of targetGetRealTimeClock */
typedef unsigned char Uint8;
typedef unsigned short Uint16;
typedef unsigned long Uint32;

#define ENTRY_COUNT 40
#define DIGITS 40
#define ENTRY_UNUSED '*'
#define ENTRY_DELAY 'D'
#define ENTRY_BAR 'B'
/* DELAY_MODE and BAR_MODE each restrict nothing at OFF. GLOBAL counts failed
 * calls over every number, and PER_NUMBER for each number in entries */
#define OFF 0
#define GLOBAL 1
#define PER_NUMBER 2
#define OPTIONS (cur_cnt->blacklist_options)
#define DELAY_MODE (OPTIONS & 3)
#define BAR_MODE ((OPTIONS & 0x0c) >> 2)
#define TIME_AT_FAILURE 0x10
#define RECORD_FAILURE_TIMES 0x20
#define KEEP_AT_LIMIT 0x40
#define SILENT_DELAY 0x80
#define EXPIRE_FROM_FIRST 0x100
#define DELAY_FROM_FIRST 0x200
#define SECONDS_PER_MINUTE 60
#define SECONDS_PER_HOUR 3600
#define SECONDS_PER_DAY 86400
#define MINUTES_PER_DAY 1440

#define BL_ALLOWED 1
#define BL_DELAYED 2
#define BL_BARRED 3
#define BL_SHOW_ENTRIES 0
#define BL_SHOW_TIME 1
#define BL_SHOW_CLEAR 'K'
#define AT_ERROR 2

/* the blacklist's clock and its differences: a time of day and a count of days */
struct bl_time {
    char day, hour, minute, second;
};
struct dial_entry {
    char state;
    /* text holds a number's digits and the ':' that ends them. failures
     * shares text[DIGITS] */
    union {
        char text[DIGITS + 1];
        struct {
            char digits[DIGITS];
            Uint8 failures;
        } record;
    } number;
    struct bl_time last, first;
};
struct call_count {
    struct bl_time time;
    char count;
};
/* the country's blacklist settings */
struct country_st {
    Uint8 pad[0x90];
    Uint16 blacklist_options;
    Uint16 delay_after_failures;
    Uint16 delay_seconds;
    Uint16 bar_after_failures;
    Uint16 bar_after_minutes;
    Uint16 expire_after_minutes;
    Uint16 count_failure_events;
    Uint16 reserved_failure_events;
    Uint16 clear_number_events;
    Uint16 clear_all_events;
};

extern struct dial_entry modem_dial_entries[ENTRY_COUNT];
extern struct bl_time modem_bl_now, modem_bl_diff, modem_bl_remaining, modem_bl_elapsed;
extern struct call_count modem_bl_calls;
extern Uint8 modem_bl_current;
extern char modem_bl_days, modem_bl_hours, modem_bl_minutes, modem_bl_seconds, modem_dump_value;
extern Uint8 modem_bl_dial_number[DIGITS + 1];
extern Uint32 modem_maintain_reset_timer;
extern Uint8 modem_sreg_3;
extern struct country_st *modem_current_country;
extern Uint8 modem_status_saved_byte;
#define entries modem_dial_entries
/* now is the clock. diff is subtract_time's result. remaining is a delay's rest, and its day also
 * stands in for diff's in the minute counts below */
#define now modem_bl_now
#define diff modem_bl_diff
#define remaining modem_bl_remaining
#define elapsed modem_bl_elapsed
#define calls modem_bl_calls
#define current modem_bl_current
#define days modem_bl_days
#define hours modem_bl_hours
#define minutes modem_bl_minutes
#define seconds modem_bl_seconds
#define display_byte modem_dump_value
#define dial_number modem_bl_dial_number
#define bl_timer modem_maintain_reset_timer
#define S3_THEN modem_sreg_3
#define cur_cnt modem_current_country
#define at_com_result modem_status_saved_byte

extern char modem_timer_expired(Uint32 deadline);
extern void modem_send_cr_lf(void);
extern void modem_send_message(const char *text);
extern void modem_message_byte_to_dte(Uint8 value);
extern void modem_format_unsigned_radix(Uint32 value, Uint8 base, Uint8 width, char *text);
#define timer_expired modem_timer_expired
#define send_cr_lf modem_send_cr_lf
#define send_message modem_send_message
#define message_byte_to_dte modem_message_byte_to_dte
#define convert_value_to_ascii modem_format_unsigned_radix

/* the texts, each spelled with the zeros of its slot in the image */
extern char modem_bl_text_delayed[];
extern char modem_bl_text_colon[];
extern char modem_bl_text_two_spaces[];
extern char modem_bl_text_space[];
#define TEXT_DELAYED modem_bl_text_delayed
#define TEXT_COLON modem_bl_text_colon
#define TEXT_TWO_SPACES modem_bl_text_two_spaces
#define TEXT_SPACE modem_bl_text_space

void modem_blacklist_print_delay(void);
void modem_blacklist_reset(void);
Uint8 modem_blacklist_check_number(Uint8 *number);
void modem_blacklist_handle_event(Uint8 event);
void modem_blacklist_show_status(Uint8 which);
Uint16 modem_blacklist_get_buffer(Uint8 **buffer);
void modem_blacklist_get_clock(struct bl_time **clock);
void modem_blacklist_reset_clock(void);
void modem_blacklist_tick_clock(void);
void modem_blacklist_subtract_time(struct bl_time later, struct bl_time earlier);
void modem_blacklist_clear_all(void);
void modem_blacklist_clear_current(void);
void modem_blacklist_discard_unused(void);
char modem_blacklist_find_number(Uint8 *number, Uint8 *index);
void modem_blacklist_add_number(Uint8 *number, Uint8 *index);
char modem_blacklist_is_barred(Uint8 *number);
char modem_blacklist_is_delayed(Uint8 *number);
char modem_blacklist_calls_expired(void);
char modem_blacklist_entry_expired(Uint8 index);
void modem_blacklist_count_failure(void);
void modem_dump_dial_entries(void);
char modem_dial_char_allowed(Uint8 value);
#define BL_Dial_Delay modem_blacklist_print_delay
#define BL_Reset modem_blacklist_reset
#define BL_Checking modem_blacklist_check_number
#define BL_Condition modem_blacklist_handle_event
#define BL_show_struct modem_blacklist_show_status
#define BL_GetBlackListBuffer modem_blacklist_get_buffer
#define BL_GetClock modem_blacklist_get_clock
#define reset_clock modem_blacklist_reset_clock
#define tick_clock modem_blacklist_tick_clock
#define subtract_time modem_blacklist_subtract_time
#define reset_all modem_blacklist_clear_all
#define reset_current modem_blacklist_clear_current
#define discard_unused modem_blacklist_discard_unused
#define find_number modem_blacklist_find_number
#define add_number modem_blacklist_add_number
#define is_barred modem_blacklist_is_barred
#define is_delayed modem_blacklist_is_delayed
#define calls_expired modem_blacklist_calls_expired
#define entry_expired modem_blacklist_entry_expired
#define count_failure modem_blacklist_count_failure
#define display_entries modem_dump_dial_entries
#define dial_digit modem_dial_char_allowed

/* a time copied a field at a time, through pointers to both */
#pragma inline(copy_time, bl_trace_time_pair)
static void bl_trace_time_pair(struct bl_time *later, struct bl_time *earlier)
{
}

static struct bl_time *copy_time(struct bl_time *dst, struct bl_time *src)
{
    dst->day = src->day;
    dst->hour = src->hour;
    dst->minute = src->minute;
    dst->second = src->second;
    return dst;
}

/* @hack spelling: SEND_DECIMAL's and SEND_TIME's statements bare, where a
 * do-while (0) around each would do */
#define SEND_DECIMAL(value, width, text)                                       \
    convert_value_to_ascii((value), 10, (width), (text));                      \
    send_message(text)
#define SEND_TIME(h, m, s, text)                                               \
    SEND_DECIMAL(h, 2, text);                                                  \
    send_message(TEXT_COLON);                                                  \
    SEND_DECIMAL(m, 2, text);                                                  \
    send_message(TEXT_COLON);                                                  \
    SEND_DECIMAL(s, 2, text)

/* advance the clock a second for each second of bl_timer that has passed */
void modem_blacklist_update_clock(void)
{
    while (timer_expired(bl_timer)) {
        tick_clock();
        bl_timer += 100;
    }
}

void modem_blacklist_print_delay(void)
{
    char text[8];
    if (!(OPTIONS & SILENT_DELAY)) {
        send_cr_lf();
        send_message(TEXT_DELAYED);
        SEND_TIME(remaining.hour, remaining.minute, remaining.second, text);
        send_cr_lf();
    }
}

void modem_blacklist_reset(void)
{
    reset_clock();
    reset_all();
}

Uint8 modem_blacklist_check_number(unsigned char *number)
{
    Uint8 read;
    Uint8 saved;

    read = 0;
    saved = 0;
    /* @hack spelling: S3_THEN on the comparison's left, where number[read]
     * first would do */
    while (S3_THEN != number[read] && saved < DIGITS) {
        if (dial_digit(number[read])) {
            dial_number[saved++] = number[read];
        }
        read++;
    }
    dial_number[saved] = 0;
    if (is_barred(dial_number)) {
        return BL_BARRED;
    }
    if (is_delayed(dial_number)) {
        return BL_DELAYED;
    }
    if (!(OPTIONS & TIME_AT_FAILURE)) {
        { struct bl_time *copy_from = &now; struct bl_time *copy_to = &calls.time; copy_to->day = copy_from->day; copy_to->hour = copy_from->hour; copy_to->minute = copy_from->minute; copy_to->second = copy_from->second; }
    }
    if ((DELAY_MODE == PER_NUMBER || BAR_MODE == PER_NUMBER) &&
        !(OPTIONS & RECORD_FAILURE_TIMES)) {
        copy_time(&(entries[current].last), &(now));
    }
    return BL_ALLOWED;
}

void modem_blacklist_handle_event(unsigned char event)
{
    if (cur_cnt->count_failure_events & event) {
        count_failure();
    }
    if (cur_cnt->reserved_failure_events & event) {
        reset_clock();
    }
    if (cur_cnt->clear_number_events & event) {
        reset_current();
    }
    if (event & cur_cnt->clear_all_events) {
        reset_all();
    }
    if (!event) {
        discard_unused();
    }
}

void modem_blacklist_show_status(unsigned char which)
{
    char text[8];
    if (which == BL_SHOW_ENTRIES) {
        display_entries();
    } else if (which == BL_SHOW_TIME) {
        send_cr_lf();
        SEND_DECIMAL(days, 3, text);
        send_message(TEXT_TWO_SPACES);
        SEND_TIME(hours, minutes, seconds, text);
        send_cr_lf();
    } else if (which == BL_SHOW_CLEAR) {
        reset_all();
    } else {
        at_com_result = AT_ERROR;
    }
}

Uint16 modem_blacklist_get_buffer(Uint8 **buffer)
{
    *buffer = (Uint8 *)entries;
    return sizeof(entries);
}

void modem_blacklist_get_clock(struct bl_time **clock)
{
    *clock = &now;
}

void modem_blacklist_reset_clock(void)
{
    now.second = 0;
    now.minute = 0;
    now.hour = 0;
    now.day = 0;
}

/* a second more on the clock, and the display's copy of it */
void modem_blacklist_tick_clock(void)
{
    now.second++;
    if (now.second >= 60) {
        now.second = 0;
        now.minute++;
        if (now.minute >= 60) {
            now.minute = 0;
            now.hour++;
            if (now.hour >= 24) {
                now.hour = 0;
                now.day++;
            }
        }
    }
    seconds = now.second;
    minutes = now.minute;
    hours = now.hour;
    days = now.day;
}

/* diff = later - earlier, each field borrowing from the next */
void modem_blacklist_subtract_time(struct bl_time later, struct bl_time earlier)
{
    bl_trace_time_pair(&later, &earlier);
    if ((diff.second = later.second - earlier.second) < 0) {
        diff.second += 60;
        diff.minute = -1;
    } else {
        diff.minute = 0;
    }
    if ((diff.minute = diff.minute + later.minute - earlier.minute) < 0) {
        diff.minute += 60;
        diff.hour = -1;
    } else {
        diff.hour = 0;
    }
    if ((diff.hour = diff.hour + later.hour - earlier.hour) < 0) {
        diff.hour += 24;
        diff.day = -1;
    } else {
        diff.day = 0;
    }
    diff.day = diff.day + later.day - earlier.day;
}

void modem_blacklist_clear_all(void)
{
    char i;
    char digit;
    calls.count = 0;
    calls.time.second = 0;
    calls.time.minute = 0;
    calls.time.hour = 0;
    calls.time.day = 0;
    current = 0;
    for (i = 0; i < ENTRY_COUNT; i++) {
        entries[i].state = ENTRY_UNUSED;
        digit = 0;
        do {
            entries[i].number.text[digit] = ' ';
        } while (++digit < DIGITS);
        entries[i].number.record.failures = 0;
        entries[i].last.day = 0;
        entries[i].last.hour = 0;
        entries[i].last.minute = 0;
        entries[i].last.second = 0;
        entries[i].first.day = 0;
        entries[i].first.hour = 0;
        entries[i].first.minute = 0;
        entries[i].first.second = 0;
    }
}

void modem_blacklist_clear_current(void)
{
    char digit;
    calls.count = 0;
    entries[current].state = ENTRY_UNUSED;
    for (digit = 0; digit < DIGITS; digit++) {
        entries[current].number.text[digit] = ' ';
    }
    entries[current].number.record.failures = 0;
    entries[current].last.day = 0;
    entries[current].last.hour = 0;
    entries[current].last.minute = 0;
    entries[current].last.second = 0;
    entries[current].first.day = 0;
    entries[current].first.hour = 0;
    entries[current].first.minute = 0;
    entries[current].first.second = 0;
}

void modem_blacklist_discard_unused(void)
{
    char digit;
    if (!entries[current].number.record.failures) {
        entries[current].state = ENTRY_UNUSED;
        for (digit = 0; digit < DIGITS; digit++) {
            entries[current].number.text[digit] = ' ';
        }
        entries[current].number.record.failures = 0;
        entries[current].last.day = 0;
        entries[current].last.hour = 0;
        entries[current].last.minute = 0;
        entries[current].last.second = 0;
        entries[current].first.day = 0;
        entries[current].first.hour = 0;
        entries[current].first.minute = 0;
        entries[current].first.second = 0;
    }
}

char modem_blacklist_find_number(unsigned char *number, unsigned char *index)
{
    Uint8 entry;
    Uint8 stored;
    Uint8 digits;
    Uint8 i;
    for (entry = 0; entry < ENTRY_COUNT; entry++) {
        if (entries[entry].state == ENTRY_BAR ||
            entries[entry].state == ENTRY_DELAY) {
            stored = 0;
            digits = 0;
            while (entries[entry].number.text[stored] != ':' &&
                   stored < DIGITS) {
                stored++;
            }
            while (dial_digit(number[digits]) && digits < DIGITS) {
                digits++;
            }
            if (stored == digits && stored < DIGITS) {
                for (i = 0; entries[entry].number.text[i] != ':' &&
                            entries[entry].number.text[i] == number[i];
                     i++) {
                }
                if (entries[entry].number.text[i] == ':') {
                    *index = entry;
                    return 1;
                }
            }
        }
    }
    return 0;
}

void modem_blacklist_add_number(unsigned char *number, unsigned char *index)
{
    Uint8 entry;
    Uint8 i;
    for (entry = 0; entry < ENTRY_COUNT; entry++) {
        if (entries[entry].state != ENTRY_BAR &&
            entries[entry].state != ENTRY_DELAY) {
            entries[entry].state = ENTRY_DELAY;
            for (i = 0; dial_digit(number[i]) && i < DIGITS; i++) {
                entries[entry].number.text[i] = number[i];
            }
            entries[entry].number.text[i] = ':';
            entries[entry].number.record.failures = 0;
            copy_time(&(entries[entry].last), &(now));

            copy_time(&(entries[entry].first), &(now));

            *index = entry;
            break;
        }
    }
}


char modem_blacklist_is_barred(unsigned char *number)
{
    struct bl_time at;
    struct bl_time then;
    Uint32 age;
    switch (BAR_MODE) {
    case OFF:
        return 0;
    case GLOBAL:
        if (calls_expired()) {
            calls.count = 0;
            reset_all();
        }
        if (calls.count >= cur_cnt->bar_after_failures) {
            return 1;
        }
        return 0;
    case PER_NUMBER:
        if (find_number(number, &current)) {
            if (entry_expired(current)) {
                entries[current].number.record.failures = 0;
                copy_time(&(entries[current].first), &(now));
                entries[current].state = ENTRY_DELAY;
            }
            if (entries[current].state == ENTRY_BAR) {
                return 1;
            } else if (entries[current].number.record.failures >=
                       cur_cnt->bar_after_failures) {
                entries[current].state = ENTRY_BAR;
                return 1;
            } else {
                {
                    struct bl_time *pa = &at;
                    struct bl_time *pt = &then;
                    copy_time(&(*pt), &(entries[current].first));
                    copy_time(&(*pa), &(now));
                    subtract_time(*pa, *pt);
                }
                age = diff.hour * 60 + diff.minute + remaining.day * MINUTES_PER_DAY;
                if (age >= cur_cnt->bar_after_minutes &&
                    cur_cnt->bar_after_minutes > 0) {
                    entries[current].state = ENTRY_BAR;
                    return 1;
                }
            }
        } else {
            add_number(number, &current);
        }
        break;
    }
    return 0;
}

char modem_blacklist_is_delayed(unsigned char *number)
{
    char delayed = 0;
    struct bl_time at;
    struct bl_time then;
    Uint32 age;
    switch (DELAY_MODE) {
    case OFF:
        break;
    case GLOBAL:
        if (calls_expired()) {
            calls.count = 0;
        }
        if (calls.count >= cur_cnt->delay_after_failures) {
            {
                struct bl_time *pt;
                struct bl_time *pa;
                pt = copy_time(&then, &(calls.time));
                copy_time(pa = &at, &(now));
                subtract_time(*pa, *pt);
            }
            age = diff.minute * SECONDS_PER_MINUTE + diff.second +
                  diff.hour * SECONDS_PER_HOUR + diff.day * SECONDS_PER_DAY;
            if (age < cur_cnt->delay_seconds) {
                delayed = 1;
            }
        }
        break;
    case PER_NUMBER:
        if (find_number(number, &current)) {
            if (entry_expired(current)) {
                entries[current].number.record.failures = 0;
                copy_time(&(entries[current].first), &(now));
            } else if (entries[current].number.record.failures >=
                       cur_cnt->delay_after_failures) {
                if (OPTIONS & DELAY_FROM_FIRST) {
                    {
                        struct bl_time *pt = &then;
                        struct bl_time *pa;
                        copy_time(pt, &(entries[current].first));
                        pa = copy_time(&at, &(now));
                        subtract_time(*pa, *pt);
                    }
                } else {
                    {
                        struct bl_time *pt = &then;
                        struct bl_time *pa;
                        copy_time(pt, &(entries[current].last));
                        copy_time(pa = &at, &(now));
                        subtract_time(*pa, *pt);
                    }
                }
                age = diff.minute * SECONDS_PER_MINUTE + diff.second +
                      diff.hour * SECONDS_PER_HOUR + remaining.day * SECONDS_PER_DAY;
                if (age < cur_cnt->delay_seconds) {
                    delayed = 1;
                }
            }
        } else {
            add_number(number, &current);
        }
        break;
    }
    if (delayed == 1) {
        remaining.day = 0;
        remaining.hour = 0;
        remaining.minute = cur_cnt->delay_seconds / SECONDS_PER_MINUTE;
        remaining.second = cur_cnt->delay_seconds - remaining.minute * SECONDS_PER_MINUTE;
        copy_time(&(elapsed), &(diff));
        {
            struct bl_time *pt;
            struct bl_time *pa;
            copy_time(pt = &then, &(elapsed));
            pa = &at;
            copy_time(pa, &(remaining));
            subtract_time(*pa, *pt);
        }
        copy_time(&(remaining), &(diff));
    }
    return delayed;
}

char modem_blacklist_calls_expired(void)
{
    struct bl_time at;
    struct bl_time then;
    struct bl_time *pa = &at;
    struct bl_time *pt = &then;
    Uint32 age;
    copy_time(pt, &calls.time);
    copy_time(pa, &now);
    subtract_time(*pa, *pt);
    age = diff.hour * 60 + diff.minute + remaining.day * MINUTES_PER_DAY;
    if ((OPTIONS & KEEP_AT_LIMIT) &&
        calls.count >= cur_cnt->bar_after_failures) {
        return 0;
    }
    if (age >= cur_cnt->expire_after_minutes && cur_cnt->expire_after_minutes) {
        return 1;
    }
    return 0;
}


char modem_blacklist_entry_expired(unsigned char index)
{
    struct bl_time at;
    struct bl_time then;
    Uint32 age;
    if (entries[index].state == ENTRY_BAR ||
        entries[index].state == ENTRY_DELAY) {
        if (OPTIONS & EXPIRE_FROM_FIRST) {
            struct bl_time *pt = &then;
            struct bl_time *pa;
            copy_time(pt, &(entries[current].first));
            copy_time(pa = &at, &(now));
            subtract_time(*pa, *pt);
        } else {
            struct bl_time *pt = &then;
            struct bl_time *pa;
            copy_time(pt, &(entries[current].last));
            copy_time(pa = &at, &(now));
            subtract_time(*pa, *pt);
        }
        age = diff.hour * 60 + diff.minute + remaining.day * MINUTES_PER_DAY;
        if (age >= cur_cnt->expire_after_minutes &&
            cur_cnt->expire_after_minutes && !(OPTIONS & KEEP_AT_LIMIT)) {
            return 1;
        }
        return 0;
    }
    {
        struct bl_time *pa;
        struct bl_time *pt;
        pt = copy_time(&then, &(entries[index].first));
        pa = copy_time(&at, &(now));
        subtract_time(*pa, *pt);
    }
    age = diff.hour * 60 + diff.minute + remaining.day * MINUTES_PER_DAY;
    if (age >= cur_cnt->expire_after_minutes && cur_cnt->expire_after_minutes) {
        return 1;
    }
    return 0;
}


void modem_blacklist_count_failure(void)
{
    calls.count++;
    if (OPTIONS & TIME_AT_FAILURE) {
        copy_time(&(calls.time), &(now));
    }
    if (DELAY_MODE == PER_NUMBER || BAR_MODE == PER_NUMBER) {
        entries[current].number.record.failures++;
        if (OPTIONS & RECORD_FAILURE_TIMES) {
            copy_time(&(entries[current].last), &(now));
        }
    }
}

void modem_dump_dial_entries(void)
{
    char i;
    char digit;
    char text[12];
    struct dial_entry *entry;
    for (i = 0; i < ENTRY_COUNT / 2; i++) {
        display_byte = i;
        send_cr_lf();
        SEND_DECIMAL(display_byte, 2, text);
        send_message(TEXT_TWO_SPACES);
        display_byte = entries[(int)i].state;
        message_byte_to_dte(display_byte);
        send_message(TEXT_SPACE);
        digit = 0;
        do {
            display_byte = entries[(int)i].number.text[(int)digit];
            message_byte_to_dte(display_byte);
        } while (++digit < DIGITS);
        send_message(TEXT_SPACE);
        entry = &entries[(int)i];
        display_byte = entry->number.record.failures;
        SEND_DECIMAL(display_byte, 2, text);
        send_message(TEXT_SPACE);
        display_byte = entry->last.hour;
        SEND_DECIMAL(display_byte, 2, text);
        send_message(TEXT_COLON);
        display_byte = entry->last.minute;
        SEND_DECIMAL(display_byte, 2, text);
        send_message(TEXT_COLON);
        display_byte = entry->last.second;
        SEND_DECIMAL(display_byte, 2, text);
        send_message(TEXT_TWO_SPACES);
        display_byte = entry->first.hour;
        SEND_DECIMAL(display_byte, 2, text);
        send_message(TEXT_COLON);
        display_byte = entry->first.minute;
        SEND_DECIMAL(display_byte, 2, text);
        send_message(TEXT_COLON);
        display_byte = entry->first.second;
        SEND_DECIMAL(display_byte, 2, text);
        send_message(TEXT_TWO_SPACES);
        SEND_DECIMAL(calls.count, 2, text);
    }
}

char modem_dial_char_allowed(unsigned char value)
{
    if ((value >= '0' && value <= '9') || value == 'A' || value == 'B' ||
        value == 'C' || value == 'D' || value == '#' || value == '*') {
        return 1;
    }
    return 0;
}
