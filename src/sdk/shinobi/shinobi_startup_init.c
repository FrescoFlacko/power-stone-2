/* @unit 0c2ae900-0c2aeaa0 @fill 00 */
extern volatile char *shinobi_banner_string;
extern int shinobi_root_library_ptr;
extern int *sbinit_bss_start;
extern int *sbinit_bss_end;
extern char *sbinit_data_ram_start;
extern char *sbinit_data_rom_start;
extern char *sbinit_data_ram_end;
extern char *sbinit_bss2_start;
extern char *sbinit_bss2_end;
extern char *sbinit_data2_ram_start;
extern char *sbinit_data2_rom_start;
extern char *sbinit_data2_ram_end;
typedef void (*Func)(void);
extern Func *sbinit_init_table_start;
extern Func *sbinit_init_table_end;
extern Func *sbinit_init2_table_start;
extern Func *sbinit_init2_table_end;
extern Func *sbinit_exit_table_start;
extern Func *sbinit_exit_table_end;
extern Func *sbinit_exit2_table_start;
extern Func *sbinit_exit2_table_end;
int ov_lib_register_list(int);
int ov_lib_unregister_list(int);
void system_main_frame_loop(void);
void sbinit_library_entry(void);
void sbinit_library_exit(void);
void sbinit_initialize_sections(void);

void sbinit_program_start(void)
{
    int *p;
    (void)*shinobi_banner_string;
    for (p = (int *)0x8c00c000; p < (int *)0x8c00f400; p++)
        *p = 0x41474553;
    sbinit_initialize_sections();
    sbinit_library_entry();
    system_main_frame_loop();
    sbinit_library_exit();
}

void sbinit_library_entry(void)
{
    ov_lib_register_list(shinobi_root_library_ptr);
}

void sbinit_library_exit(void)
{
    ov_lib_unregister_list(shinobi_root_library_ptr);
}

void sbinit_initialize_sections(void)
{
    int *p;
    char *d, *s;
    for (p = sbinit_bss_start; p < sbinit_bss_end; p++)
        *p = 0;
    for (d = sbinit_data_ram_start, s = sbinit_data_rom_start; d < sbinit_data_ram_end; d++)
        *d = *s++;
    for (d = sbinit_bss2_start; d < sbinit_bss2_end; d++)
        *d = 0;
    for (d = sbinit_data2_ram_start, s = sbinit_data2_rom_start; d < sbinit_data2_ram_end; d++, s++)
        *d = *s;
}

void sbinit_call_init_tables(void)
{
    volatile Func *p;
    for (p = sbinit_init_table_start; p < sbinit_init_table_end; p++)
        if (*p != 0 && *p != (Func)-1)
            (*p)();
    for (p = sbinit_init2_table_start; p < sbinit_init2_table_end; p++)
        if (*p != 0 && *p != (Func)-1)
            (*p)();
}

void sbinit_call_exit_tables(void)
{
    volatile Func *p;
    for (p = sbinit_exit_table_start; p < sbinit_exit_table_end; p++)
        if (*p != 0 && *p != (Func)-1)
            (*p)();
    for (p = sbinit_exit2_table_start; p < sbinit_exit2_table_end; p++)
        if (*p != 0 && *p != (Func)-1)
            (*p)();
}
