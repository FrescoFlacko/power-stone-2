/* @unit 0c2bd7dc-0c2bd8b4 @fill 00 */
typedef struct { unsigned int reserved[12]; int directory_entries; } VmsGeometry;
typedef struct {
    unsigned char reserved0[2], mounted, reserved3[5], ready, reserved9[15];
    int search_index;
    VmsGeometry *geometry;
    int reserved32[4], requests, errors;
    char reserved56[272];
} VmsDrive;
extern VmsDrive vmsfs_drives[];

typedef struct { int reserved[2], progress; char trailing[116]; } VmsCallbacks;
#define CALLBACKS vmsfs_workers
extern VmsCallbacks vmsfs_workers[];
#define RETRIES vmsfs_retry_count
extern int vmsfs_retry_count;
extern int vmsfs_retry_fail_fast;
#define FAIL_FAST vmsfs_retry_fail_fast
extern int vmsio_block_read(int, int, void *);
extern void vmsfs_c_progress(int, int, int, int);

int vmsfs_read_retry(int drive, int block, void *buffer)
{
    unsigned int offset;
    VmsDrive *work;
    VmsCallbacks *callbacks;
    int retries = RETRIES;
    int result;
    work = (VmsDrive *)((char *)vmsfs_drives + (offset = drive * sizeof(VmsDrive)));
    do {
        result = vmsio_block_read(drive, block, buffer);
        if (result == 0)
            break;
        if (FAIL_FAST) {
            if (result == -208) return -255;
        }
        work->errors = work->errors + 1;
    } while (retries-- || RETRIES == -1);
    work = &vmsfs_drives[drive];
    callbacks = &CALLBACKS[drive];
    vmsfs_c_progress(drive, callbacks->progress, work->requests++, work->errors);
    switch (result) {
    case 0: return 0;
    case -255:
        return -255;

    default: return -65536;
    }
}
