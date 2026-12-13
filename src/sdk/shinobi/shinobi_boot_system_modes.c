/* @unit 0c2b3a98-0c2b3af8 @fill 00 */

#define BOOT_EXIT_MODE (*(unsigned char *)0x8c0080fc)
#define BOOT_EXIT_OVERRIDE (*(unsigned char *)0x8c0080fe)
extern void passport_boot_entry(void);
#define BOOT_IMAGE_SLOT (*(void **)0x8c000064)
#define BOOT_IMAGE ((void *)0x8c008000)
typedef int (*BiosExit)(int);
typedef struct {
    unsigned char reserved[0xe0];
    BiosExit exit;
} BiosVectors;
#define SYSTEM_VECTOR (*(BiosExit *)0x8c0000e0)
#define SYSTEM_VECTORS ((BiosVectors *)0x8c000000)

extern void shinobi_cache_purge_all(void);

void syBtExit(void)
{
    if (BOOT_EXIT_MODE == 1) {
        if (BOOT_EXIT_OVERRIDE == 1) {
            passport_boot_entry();
        } else {
            BOOT_IMAGE_SLOT = BOOT_IMAGE;
            SYSTEM_VECTORS->exit(3);
        }
    } else {
        SYSTEM_VECTOR(1);
    }
}

int shinobi_boot_check_disc(void)
{
    shinobi_cache_purge_all();
    return SYSTEM_VECTOR(2);
}
