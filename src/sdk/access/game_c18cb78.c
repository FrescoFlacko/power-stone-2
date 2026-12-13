/* @unit 0c18cb78-0c18cbc8 */
extern unsigned int serial_modem_optional_api[6];
extern char modem_dsp_database_image[], modem_country_database_image[];
int serial_modem_open_dsp_database(void);
void serial_modem_close_dsp_database(void);
int serial_modem_open_country_database(void);
void serial_modem_close_country_database(void);
void *serial_build_modem_optional_api(void)
{
    unsigned int *table = serial_modem_optional_api;
    table[0] = (unsigned int)serial_modem_open_dsp_database;
    table[1] = 0;
    table[2] = (unsigned int)serial_modem_close_dsp_database;
    table[3] = (unsigned int)serial_modem_open_country_database;
    table[4] = 0;
    table[5] = (unsigned int)serial_modem_close_country_database;
    return table;
}
void serial_service_close_hook(void) {}
int serial_modem_open_dsp_database(void) { return (int)modem_dsp_database_image; }
void serial_modem_close_dsp_database(void) {}
int serial_modem_open_country_database(void) { return (int)modem_country_database_image; }
void serial_modem_close_country_database(void) {}
