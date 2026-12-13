/* @unit 0c2e1a60-0c2e1a74 @fill 00 */
typedef struct RenderEntry RenderEntry;
struct RenderEntry {
    int reserved;
    RenderEntry *next;
    int reserved2;
    volatile int status;
};

typedef struct {
    int reserved;
    RenderEntry *head;
} RenderDriver;

int sdk_driver_scan_status_list(RenderDriver *driver)
{
    RenderEntry *entry;
    if ((entry = driver->head) == 0)
        return 0;

    do {
        if (entry->status)
            continue;
    } while ((entry = entry->next) != 0);
    return 0;
}
