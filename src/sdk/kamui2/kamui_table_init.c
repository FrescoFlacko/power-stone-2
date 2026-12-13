/* @unit 0c2c8c84-0c2c8d40 @fill 00 @poolalign 32 */
typedef struct Entry {
    void (*fn)(void);
    int value;
} Entry;
typedef struct Table {
    int count;
    void (*initial)(void);
    Entry entries[16];
} Table;
typedef struct Stream {
    int reserved[2];
    Table *table;
    int other[2];
    void (*clear)(struct Stream *);
} Stream;
extern void kamui_callback_default_noop(void);
extern void (* volatile table_driver_init)(Stream *);
extern int (* volatile driver_add)(void *, void *, void *);
extern char driver_object[], table_driver[], table_driver_end[];

/* manual: reset all sixteen entries to the table's initial callback. */
void kamui_callback_table_reset(Stream *stream)
{
    Table *table = stream->table;
    unsigned int i;
    for (i = 0; i < 16; i++) {
        table->entries[i].fn = table->initial;
        table->entries[i].value = 0;
    }
}

/* manual: install the reset operation and initialize the table. */
void kamui_callback_table_init(Stream *stream)
{
    Table *table;
    unsigned int i;
    stream->clear = kamui_callback_table_reset;
    table = stream->table;
    table->count = 16;
    table->initial = kamui_callback_default_noop;
    for (i = 0; i < 16; i++) {
        table->entries[i].fn = table->initial;
        table->entries[i].value = 0;
    }
}

/* manual: publish the table initializer before registering the driver. */
int kamui_initialize_callback(void)
{
    table_driver_init = kamui_callback_table_init;
    return driver_add(driver_object, table_driver, table_driver_end);
}
