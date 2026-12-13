/* @unit 0c2db2a0-0c2db30c @fill 00 */
extern int vmsfb_server;
extern void buFbrInit(void);
extern int buFbrCreateServer(int);
extern int buFbrCreateFiber(int, int, int, int);
extern int buFbrExecFiberServer(int);
extern int buFbrDestroyServer(int);
extern int buFbrSleepVFiber(void);
extern int buFbrEndFiber(void);

/* manual: Initialize the VMU fiber subsystem and publish its server handle. */
int vmsfb_init(void)
{
    buFbrInit();
    return vmsfb_server = buFbrCreateServer(8);
}

/* manual: Create a fiber on the initialized VMU server. */
int vmsfb_create(int entry, int work, int size)
{
    return buFbrCreateFiber(vmsfb_server, entry, work, size);
}

/* manual: Run the VMU server's pending fibers. */
int vmsfb_exec(void)
{
    return buFbrExecFiberServer(vmsfb_server);
}

/* manual: Destroy the VMU fiber server. */
int vmsfb_exit(void)
{
    return buFbrDestroyServer(vmsfb_server);
}

/* manual: Yield the current VMU fiber. */
int vmsfb_sleep(void)
{
    return buFbrSleepVFiber();
}

/* manual: Finish the current VMU fiber. */
int vmsfb_end(void)
{
    return buFbrEndFiber();
}
