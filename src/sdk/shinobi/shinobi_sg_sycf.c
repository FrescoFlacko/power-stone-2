/* @unit 0c2b3850-0c2b3a98 @fill 00 */
typedef unsigned char Uint8;
typedef signed char Sint8;
typedef int Sint32;
typedef Sint32 Bool;
extern Sint32 kbCfgIni(Sint32 permit);
extern Sint8 *kb_cfg_get_id(void);
extern Sint32 syBtCfgSet(Sint32 permit, void *work);
typedef unsigned long size_t;
extern void *memcpy(void *s1, const void *s2, size_t n);
extern void *sy_cfg_work;
int syCfgInit(void *work);
int syCfgExit(void);
int syCfgSetSoundMode(int mode);
int syCfgGetSoundMode(int *mode);
int syCfgGetCountryCode(int *country);
int shinobi_language_of_digit(int digit);
int syCfgGetLanguage(int *language);
int syCfgGetDefaultLanguage(int *language);
int syCfgGetBroadcastType(int *broadcast);
int syCfgGetIndividualID(signed char *id);
signed char *syCfgGetIDAddress(void);
int syCfgIIDCheckSum(const signed char *record);

int syCfgInit(void *work)
{
    if (work == ((void *)0)) {
        return (-1);
    }
    sy_cfg_work = work;
    return 0;
}

int syCfgExit(void)
{
    sy_cfg_work = ((void *)0);
    return 0;
}

int syCfgSetSoundMode(int mode)
{
    Sint32 result;
    if (sy_cfg_work == ((void *)0)) {
        return (-1);
    }
    if (mode != 0 && mode != 1) {
        return (-1);
    }
    (*(volatile char *)0x8c00007e) = mode;
    result = syBtCfgSet(0x02, sy_cfg_work);
    if (result == (-1)) {
        return (-1);
    }
    return 0;
}

int syCfgGetSoundMode(int *mode)
{
    Sint32 result;
    char setting;
    if (mode == ((void *)0)) {
        return (-1);
    }
    *mode = 0;
    if (sy_cfg_work == ((void *)0)) {
        return (-1);
    }
    result = syBtCfgSet(0x00, sy_cfg_work);
    if (result == (-1)) {
        return (-1);
    }
    setting = (*(volatile char *)0x8c00007e);
    if (setting == 0) {
        *mode = 0;
    } else if (setting == 1) {
        *mode = 1;
    } else {
        return (-1);
    }
    return 0;
}

int syCfgGetCountryCode(int *country)
{
    Sint8 *record;
    if (country == ((void *)0)) {
        return (-1);
    }
    *country = 0x30;
    record = syCfgGetIDAddress();
    if (record == ((void *)0)) {
        return (-1);
    }
    *country = record[10];
    return 0;
}

int shinobi_language_of_digit(int digit)
{
    return digit - 0x30;
}

int syCfgGetLanguage(int *language)
{
    Sint32 result;
    char setting;
    Sint32 digit;
    if (language == ((void *)0)) {
        return (-1);
    }
    *language = 0;
    if (sy_cfg_work == ((void *)0)) {
        return (-1);
    }
    result = syBtCfgSet(0x00, sy_cfg_work);
    if (result == (-1)) {
        return (-1);
    }
    setting = (*(volatile char *)0x8c00007d);
    if (setting == (-1)) {
        syCfgGetDefaultLanguage(&digit);
        if (digit == (-1)) {
            *language = 1;
        } else {
            *language = shinobi_language_of_digit(digit);
        }
    } else {
        *language = setting;
    }
    return 0;
}

int syCfgGetDefaultLanguage(int *language)
{
    Sint8 *record;
    if (language == ((void *)0)) {
        return (-1);
    }
    *language = 0;
    record = syCfgGetIDAddress();
    if (record == ((void *)0)) {
        return (-1);
    }
    *language = record[11];
    return 0;
}

int syCfgGetBroadcastType(int *broadcast)
{
    Sint8 *record;
    if (broadcast == ((void *)0)) {
        return (-1);
    }
    *broadcast = 0x30;
    record = syCfgGetIDAddress();
    if (record == ((void *)0)) {
        return (-1);
    }
    *broadcast = record[12];
    return 0;
}

int syCfgGetIndividualID(signed char *id)
{
    Sint8 *record;
    Sint8 *src;
    Sint32 result;
    if (id == ((void *)0)) {
        return 0;
    }
    kbCfgIni(0x00);
    src = kb_cfg_get_id();
    record = src;
    src += 2;
    memcpy(id, src, 6);
    if (syCfgIIDCheckSum(record)) {
        result = 1;
    } else {
        result = 2;
    }
    return result;
}

signed char *syCfgGetIDAddress(void)
{
    Sint32 result;
    result = kbCfgIni(0x00);
    if (result != 0) {
        return ((void *)0);
    }
    return kb_cfg_get_id();
}

int syCfgIIDCheckSum(const signed char *record)
{
    Uint8 check_not;
    Uint8 check_sum;
    Uint8 sum;
    Sint32 total;
    Sint32 i;
    check_not = record[0];
    check_sum = record[1];
    total = 0;
    for (i = 0; i < 6; i++) {
        total = total + (Uint8)(*(record + 2 + i));
    }
    total &= 0xff;
    sum = total;
    if (sum == check_sum && (~sum & 0xff) == check_not) {
        return (1);
    }
    return (0);
}
