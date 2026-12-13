/* @unit 0c2d693c-0c2d69a4 @fill 00 @shc 5.0r26 */
typedef unsigned char Uint8;
typedef unsigned short Uint16;
struct SegaOptionalInterface {
    void *(*open_db)(void);
    void *reserved_db;
    void (*close_db)(void *db);
    Uint8 *(*open_country_db)(void);
    void *reserved_country;
    void (*close_country_db)(void *db);
};
extern char modem_dspdb_ram_header[];
extern Uint16 modem_dspdb_ram_flex_pcm_version;
extern struct SegaOptionalInterface *modem_dspdb_api_ptr;
extern void *modem_dspdb_handle;
void *modem_dsp_db_init_data_base(void);
void modem_dsp_db_release(void);
unsigned short modem_dsp_db_get_ram_flex(void);
char *modem_dsp_db_getdp_ram_header(void);
void modem_dsp_db_set_api(struct SegaOptionalInterface *api);
void modem_init_dspdb_cc_f(void);

void *modem_dsp_db_init_data_base(void)
{
    if (modem_dspdb_handle == ((void *)0)) {
        modem_dspdb_handle = modem_dspdb_api_ptr->open_db();
        return modem_dspdb_handle;
    }
    return ((void *)0);
}

void modem_dsp_db_release(void)
{
    modem_dspdb_api_ptr->close_db(modem_dspdb_handle);
    modem_dspdb_handle = ((void *)0);
}

unsigned short modem_dsp_db_get_ram_flex(void)
{
    return modem_dspdb_ram_flex_pcm_version;
}

char *modem_dsp_db_getdp_ram_header(void)
{
    return modem_dspdb_ram_header;
}

void modem_dsp_db_set_api(struct SegaOptionalInterface *api)
{
    modem_dspdb_api_ptr = api;
}

void modem_init_dspdb_cc_f(void)
{
    modem_dspdb_handle = ((void *)0);
}
