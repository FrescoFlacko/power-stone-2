/* @unit 0c2ba1ac-0c2ba2f8 @fill 00 */
extern unsigned char gdrom_driver_table[];
extern int gdrom_gdc_get_drive_status(void);
extern int gdrom_gdc_check_dma_transfer(void);
extern int gdrom_gdc_request_command(int command, int *arguments);
extern void gdrom_gdc_exec_server(void);
extern void gdrom_gdc_reset(void);

int gdrom_check_drive_status(void)
{
    int status;
    status = gdrom_gdc_get_drive_status();
    if (status == 1) {
        status = 0;
        return status;
    }
    return 1;
}

void gdrom_poll_dma_transfer(void)
{
    int status = gdrom_gdc_check_dma_transfer();
    (void)status;
}

void gdrom_request_command_20(int first, int second, int third)
{
    int args[4];
    args[0] = first;
    args[1] = second;
    args[2] = third;
    args[3] = 0;
    gdrom_gdc_request_command(20, args);
}

void gdrom_request_command_21(int first, int second, int third)
{
    int args[4];
    args[0] = first;
    args[1] = second;
    args[2] = third;
    args[3] = 0;
    gdrom_gdc_request_command(21, args);
}

void gdrom_request_command_22(void)
{
    int status = gdrom_gdc_request_command(22, 0);
    (void)status;
}

void gdrom_request_command_23(int first)
{
    int args[2];
    args[0] = first;
    args[1] = 0;
    gdrom_gdc_request_command(23, args);
}

void gdrom_request_command_19(int first, int second)
{
    int args[2];
    args[0] = first;
    args[1] = second;
    gdrom_gdc_request_command(19, args);
}

void gdrom_request_command_34(int first, int second, int third)
{
    int args[4];
    args[0] = first;
    args[1] = second;
    args[2] = third;
    args[3] = 0;
    gdrom_gdc_request_command(34, args);
}

int gdrom_run_command_server(void)
{
    gdrom_gdc_exec_server();
    return 1;
}

void gdrom_reset_drive(void)
{
    gdrom_gdc_reset();
}

void gdrom_request_command_36(int first, int second, int third, int fourth)
{
    int args[4];
    args[0] = first;
    args[1] = second;
    args[2] = third;
    args[3] = fourth;
    gdrom_gdc_request_command(36, args);
}

void gdrom_request_command_40(int first)
{
    int args[2];
    args[0] = first;
    args[1] = 0;
    gdrom_gdc_request_command(40, args);
}

unsigned char *gdrom_get_driver_table(void)
{
    return gdrom_driver_table;
}
