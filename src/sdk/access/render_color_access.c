/* @unit 0c18cb48-0c18cb78 */
typedef struct { unsigned char bytes[4]; } Color4;
extern Color4 serial_g2_status;
extern unsigned char serial_g2_line[];
extern unsigned int serial_g2_event_mask;
void serial_ddal_set_modem_status(int value)
{
    serial_g2_status = *(Color4 *)value;
}
int serial_ddal_get_line_config(void)
{
    return (int)serial_g2_line;
}
void serial_ddal_set_event_mask(int value)
{
    serial_g2_event_mask = *(int *)value;
}
