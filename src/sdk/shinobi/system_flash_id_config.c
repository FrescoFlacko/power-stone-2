/* @unit 0c2c2070-0c2c20d8 @fill 00 */
extern int kb_cfg_ini_sub(void);
extern int shinobi_bt_flash_read(int offset, unsigned char *destination, int size);
extern int shinobi_cache_ocwb(unsigned char *source, int size);

int kbCfgIni(void)
{
    int status;
    unsigned char reply[2];
    unsigned char *id;

    status = kb_cfg_ini_sub();
    id = reply;
    if (shinobi_bt_flash_read(0x1a05e, id, 2) == 0) {
        if (id[0] != 255 || id[1] != 255) {
            unsigned char *saved_id = (unsigned char *)0x8c000070;
            *saved_id++ = id[0];
            *saved_id = id[1];
            shinobi_cache_ocwb((unsigned char *)0x8c000070, 2);
        }
    }
    return status;
}
