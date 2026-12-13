/* @unit 0c2bd700-0c2bd7dc @fill 00 */
extern int vmsfs_retry_fail_fast;
typedef struct {
    unsigned int pad[12];
    unsigned int progress;
    unsigned int errors;
    unsigned char rest[272];
} Drive;
typedef struct {
    int pad[2];
    int callback;
    int rest[29];
} ProgressInfo;

#define retry_limit (*(int *)0x0c8c21c8)
#define retry_cancelled vmsfs_retry_fail_fast
#define progress_info ((ProgressInfo *)0x0c8c21ec)
extern Drive vmsfs_drives[];
extern int vmsio_get_media_info(int, void *);
extern void vmsfs_c_progress(int, int, unsigned int, unsigned int);

int vmsfs_setretry(int count)
{
    retry_limit = count;
    return count;
}

int vmsfs_mediainfo_retry(int port, void *info)
{
    int remain = retry_limit;
    int status;
    Drive *drive = &vmsfs_drives[port];
    ProgressInfo *p;
    do {
        status = vmsio_get_media_info(port, info);
        if (status == 0)
            break;
        if (retry_cancelled) {
            if (status == -208) return -255;
        }
        drive->errors = drive->errors + 1;
    } while (remain-- != 0 || retry_limit == -1);
    drive = &vmsfs_drives[port];
    p = &progress_info[port];
    vmsfs_c_progress(port, p->callback, drive->progress++, drive->errors);
    switch (status) {
    case 0: return 0;
    case -255: return -255;
    default: return -65536;
    }
}
