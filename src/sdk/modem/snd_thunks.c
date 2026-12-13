/* @unit 0c2d67b4-0c2d67cc */
int modem_scm_main_init(void);
int modem_scm_main_core(void);

int thunk_FUN_0c2ec8ba(void)
{
    return modem_scm_main_init();
}

void modem_osif_close_hook(void)
{
}

int thunk_FUN_0c2ec904(void)
{
    return modem_scm_main_core();
}
