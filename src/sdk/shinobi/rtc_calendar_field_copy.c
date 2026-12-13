/* @unit 0c2d68f4-0c2d693c @fill 00 @shc 5.0r28 -extra=a=400 */

typedef struct {
    short year;
    unsigned char month, day, hour, minute, second;
} Date;

typedef struct {
    short year;
    unsigned char month, day, hour, minute, second, weekday;
    int reserved;
} RtcDate;

extern int syRtcGetDate(RtcDate *date);

void rtc_read_calendar_fields(Date *out)
{
    RtcDate date;
    if (syRtcGetDate(&date) == 0) {
        out->year = date.year;
        out->month = date.month;
        out->day = date.day;
        out->hour = date.hour;
        out->minute = date.minute;
        out->second = date.second;
    } else {
        out->year = 0;
        out->month = 0;
        out->day = 0;
        out->hour = 0;
        out->minute = 0;
        out->second = 0;
    }
}
