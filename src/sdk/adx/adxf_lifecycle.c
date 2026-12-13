/* @unit 0c2c4a7c-0c2c4b14 @fill 00 */
extern int memset(int, int, int);
extern int adxf_work_count;
extern int adxf_status;
extern unsigned char adxf_file_work[768];
extern unsigned char adxf_io_work[1024];
extern unsigned char adxf_transfer_work[4096];
extern unsigned char adxf_work_tail[32];

int ADXF_Init(void)
{
    memset((int)adxf_file_work, 0, 0x300);
    memset((int)adxf_io_work, 0, 0x400);
    memset((int)adxf_transfer_work, 255, 0x1000);
    memset((int)adxf_work_tail, 0, 32);
    adxf_work_count = 0;
    adxf_status = 0;
    return (int)&adxf_status;
}
int ADXF_Finish(void)
{
    adxf_status = 0;
    adxf_work_count = 0;
    memset((int)adxf_work_tail, 0, 32);
    memset((int)adxf_transfer_work, 255, 0x1000);
    memset((int)adxf_io_work, 0, 0x400);
    return memset((int)adxf_file_work, 0, 0x300);
}
