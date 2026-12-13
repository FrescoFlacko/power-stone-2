/* @unit 0c037320-0c03733c */
typedef struct {
    char pad[24];
    int value;
    char tail[4];
} Record;
typedef struct {
    char pad[12];
    int count;
    Record entries[1];
} Table;
int model_bank_get_part_count(int index, Table *table)
{
    if (table->count <= index)
        return -1;
    {
        int value = table->entries[index].value;
        return value;
    }
}
