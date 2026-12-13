/* @unit 0c2b9d90-0c2b9dc0 @fill 00 */
/* Kamui driver startup and shutdown wrappers. */
extern int modem_cmi_construct(int);
extern int modem_serial_controller_construct_void(int);
extern void modem_cmi_destruct(void *);

int modem_dte_static_init(void)
{
    modem_cmi_construct(0x0c8bfffc);
    return modem_serial_controller_construct_void(0x0c8c0058);
}

/* manual: stop the driver using its shared work block. */
void modem_dte_static_fini(void)
{
    modem_cmi_destruct((void *)0x0c8bfffc);
}
