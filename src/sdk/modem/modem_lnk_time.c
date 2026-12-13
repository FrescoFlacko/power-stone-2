/* @unit 0c2f2a44-0c2f2da4 @fill 00 @shc 5.0r26 */
extern const char modem_lnk_month_jan[];
extern const char modem_lnk_month_feb[];
extern const char modem_lnk_month_mar[];
extern const char modem_lnk_month_apr[];
extern const char modem_lnk_month_may[];
extern const char modem_lnk_month_jun[];
extern const char modem_lnk_month_jul[];
extern const char modem_lnk_month_aug[];
extern const char modem_lnk_month_sep[];
extern const char modem_lnk_month_oct[];
extern const char modem_lnk_month_nov[];
extern const char modem_lnk_month_dec[];
extern const char modem_lnk_version_format[];
extern const char modem_compiled_time_text[];
typedef unsigned char Uint8;
extern int runtime_sprintf(char *s, const char *format, ...);
typedef unsigned long size_t;
extern void *memset(void *s, int c, size_t n);
extern char *strncpy(char *s1, const char *s2, size_t n);
extern int strncmp(const char *s1, const char *s2, size_t n);
extern void modem_send_message(const char *text);
extern void modem_send_cr_lf(void);
extern const char modem_compiled_date[];
void modem_lnk_time_display_compiled_time(void);
void modem_compiled_time(unsigned char *destination);
void modem_display_time(unsigned char *text);

void modem_lnk_time_display_compiled_time(void)
{
    Uint8 text[32];
    char day[3];
    char year[5];
    Uint8 month;
    do { memset(day, 0, sizeof(day)); memset(year, 0, sizeof(year)); strncpy(day, modem_compiled_date + 4, 2); strncpy(year, modem_compiled_date + 7, 4); if ((Uint8)(day)[0] == ' ') { (day)[0] = '0'; } (year)[0]++; if ((strncmp(modem_compiled_date, (modem_lnk_month_jan), 3) == 0)) { (month) = 1; } else if ((strncmp(modem_compiled_date, (modem_lnk_month_feb), 3) == 0)) { (month) = 2; } else if ((strncmp(modem_compiled_date, (modem_lnk_month_mar), 3) == 0)) { (month) = 3; } else if ((strncmp(modem_compiled_date, (modem_lnk_month_apr), 3) == 0)) { (month) = 4; } else if ((strncmp(modem_compiled_date, (modem_lnk_month_may), 3) == 0)) { (month) = 5; } else if ((strncmp(modem_compiled_date, (modem_lnk_month_jun), 3) == 0)) { (month) = 6; } else if ((strncmp(modem_compiled_date, (modem_lnk_month_jul), 3) == 0)) { (month) = 7; } else if ((strncmp(modem_compiled_date, (modem_lnk_month_aug), 3) == 0)) { (month) = 8; } else if ((strncmp(modem_compiled_date, (modem_lnk_month_sep), 3) == 0)) { (month) = 9; } else if ((strncmp(modem_compiled_date, (modem_lnk_month_oct), 3) == 0)) { (month) = 10; } else if ((strncmp(modem_compiled_date, (modem_lnk_month_nov), 3) == 0)) { (month) = 11; } else if ((strncmp(modem_compiled_date, (modem_lnk_month_dec), 3) == 0)) { (month) = 12; } runtime_sprintf((char *)(text), modem_lnk_version_format, year, month, day, modem_compiled_time_text[0], modem_compiled_time_text[1], modem_compiled_time_text[3], modem_compiled_time_text[4], modem_compiled_time_text[6], modem_compiled_time_text[7]); } while (0);
    modem_send_cr_lf();
    modem_send_message((char *)text);
    modem_send_cr_lf();
}

void modem_compiled_time(unsigned char *destination)
{
    Uint8 text[32];
    char day[3];
    char year[5];
    Uint8 month;
    do { memset(day, 0, sizeof(day)); memset(year, 0, sizeof(year)); strncpy(day, modem_compiled_date + 4, 2); strncpy(year, modem_compiled_date + 7, 4); if ((Uint8)(day)[0] == ' ') { (day)[0] = '0'; } (year)[0]++; if ((strncmp(modem_compiled_date, (modem_lnk_month_jan), 3) == 0)) { (month) = 1; } else if ((strncmp(modem_compiled_date, (modem_lnk_month_feb), 3) == 0)) { (month) = 2; } else if ((strncmp(modem_compiled_date, (modem_lnk_month_mar), 3) == 0)) { (month) = 3; } else if ((strncmp(modem_compiled_date, (modem_lnk_month_apr), 3) == 0)) { (month) = 4; } else if ((strncmp(modem_compiled_date, (modem_lnk_month_may), 3) == 0)) { (month) = 5; } else if ((strncmp(modem_compiled_date, (modem_lnk_month_jun), 3) == 0)) { (month) = 6; } else if ((strncmp(modem_compiled_date, (modem_lnk_month_jul), 3) == 0)) { (month) = 7; } else if ((strncmp(modem_compiled_date, (modem_lnk_month_aug), 3) == 0)) { (month) = 8; } else if ((strncmp(modem_compiled_date, (modem_lnk_month_sep), 3) == 0)) { (month) = 9; } else if ((strncmp(modem_compiled_date, (modem_lnk_month_oct), 3) == 0)) { (month) = 10; } else if ((strncmp(modem_compiled_date, (modem_lnk_month_nov), 3) == 0)) { (month) = 11; } else if ((strncmp(modem_compiled_date, (modem_lnk_month_dec), 3) == 0)) { (month) = 12; } runtime_sprintf((char *)(text), modem_lnk_version_format, year, month, day, modem_compiled_time_text[0], modem_compiled_time_text[1], modem_compiled_time_text[3], modem_compiled_time_text[4], modem_compiled_time_text[6], modem_compiled_time_text[7]); } while (0);
    _builtin_strcpy((char *)destination, (char *)text);
}

void modem_display_time(unsigned char *text)
{
    modem_send_cr_lf();
    modem_send_message((char *)text);
    modem_send_cr_lf();
}
