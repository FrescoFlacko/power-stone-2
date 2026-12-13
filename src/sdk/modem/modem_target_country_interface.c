/* @unit 0c2d673c-0c2d67b4 @fill 00 @shc 5.0r26 -extra=a=400 */
/* Katana modem target.c country database interface. Both result
 * objects are opaque to this unit, which only passes their addresses. */
typedef struct {
    void (*reserved[3])(void);
    unsigned char *(*read)(int, unsigned char **, unsigned char **);
} ModemConfigOps;

extern ModemConfigOps *modem_config_ops;
extern unsigned char modem_target_active_limits[];
extern unsigned char modem_target_active_country[];

extern void modem_country_db_get_data(unsigned char, unsigned char *, unsigned char *, unsigned char *);

#define MODEM_ID_REGISTER (*(signed char *)0xa0600000)

int modem_target_read_country_straps(void)
{
    int bits = MODEM_ID_REGISTER;
    bits &= 15;
    return bits;
}

int modem_target_read_daa_strap(void)
{
    int bits = MODEM_ID_REGISTER;
    bits &= 16;
    return bits;
}

void modem_target_get_country_info(int country, unsigned char **region, unsigned char **defaults)
{
    struct {
        unsigned char **region;
        unsigned char **defaults;
        signed char country;
        unsigned char *default_config;
    } volatile request;
    unsigned char *source;

    request.country = country;
    request.region = region;
    request.defaults = defaults;
    source = modem_config_ops->read(country, region, defaults);
    modem_country_db_get_data(request.country, source, modem_target_active_country,
                request.default_config = modem_target_active_limits);
    *request.region = modem_target_active_country;
    *request.defaults = request.default_config;
}

void modem_target_set_optional_api(ModemConfigOps *ops)
{
    modem_config_ops = ops;
}

void modem_target_init_optional_api(void)
{
    modem_config_ops = 0;
}
