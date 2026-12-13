/* @unit 0c2aeaa0-0c2aeb3c @fill 00 */

extern const char passport_root_directory[];
extern const char passport_loader_filename[];
extern void passport_boot_entry(void);
int gdFsChangeDir(const char *);
int gdFsOpen(const char *, void *);
int gdFsGetFileSctSize(int, int *);
int gdFsRead(int, int, void *);
void gdFsClose(int);
void system_services_shutdown(void);
void syBtExit(void);

int LoadLoader(filename, entry)
const char *filename;
void (*entry)(void);
{
    int sectors;
    int result;
    int file;

    result = 0;
    gdFsChangeDir(passport_root_directory);
    file = gdFsOpen(filename, (void *)0);
    if (file != 0) {
        gdFsGetFileSctSize(file, &sectors);
        if (gdFsRead(file, sectors, (void *)entry) != 0)
            result = -1;
        gdFsClose(file);
    } else {
        result = -1;
    }
    system_services_shutdown();
    if (result)
        syBtExit();
    entry();
    return 1;
}

void SwitchToPassport(void)
{
    /* The original caller sets r6, although LoadLoader does not read it. */
    LoadLoader(passport_loader_filename, passport_boot_entry, 1);
}
