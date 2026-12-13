/* @unit 0c2e2380-0c2e23c0 @fill 00 @poolalign 32 */
typedef struct Entry { void (*fn)(void); int value; } Entry;
typedef struct Table { int count; void (*initial)(void); Entry entries[16]; } Table;
extern Table table_driver_end;

int kamui_reset_driver_end_entry(int event)
{
    Table *table = &table_driver_end;

    if (0U) table->count = 1;
    table->entries[event].fn = table->initial;
    table->entries[event].value = 0;

    return 0;
}
