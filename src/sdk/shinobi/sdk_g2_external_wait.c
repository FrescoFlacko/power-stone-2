/* @unit 0c2d95f0-0c2d962c @fill 00 */
typedef struct {
    int reserved[67];
    volatile int external_wait_count;
    volatile int fifo_wait_count;
} G2Work;
extern G2Work *g2_work;
extern int shinobi_g2_fifo_is_empty(volatile int *);

/* The status may change while the shared wait counter is updated. */
int shinobi_g2_fifo_wait_empty(void)
{
    volatile int state;
    do {
        do {
            shinobi_g2_fifo_is_empty(&state);
        } while (state != 1);
        g2_work->external_wait_count++;
    } while (state != 1);
    return 0;
}
