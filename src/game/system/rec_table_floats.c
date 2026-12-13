/* @unit 0c0579cc-0c057a48 @fill EE */
extern int rec_table_c40fa9c_value;

typedef struct {
    int pad0;
    int pad4;
    float x8;
    float xc;
    float x10;
    float x14;
    float x18;
} Rec28;

typedef struct {
    Rec28 *recs;
    int pad;
} RecTable;

extern RecTable rec_table_rows[];

float rec_table_entry_get_float_18(int a4, int a5)
{
    return rec_table_rows[a4].recs[a5].x18;
}

void rec_table_entry_set_float_18(int a4, int a5, float f4)
{
    rec_table_rows[a4].recs[a5].x18 = f4;
}

void rec_table_entry_set_floats(int a4, int a5, float f4, float f5, float f6, float f7)
{
    rec_table_rows[a4].recs[a5].x8 = rec_table_rows[a4].recs[a5].x18 = f4;
    rec_table_rows[a4].recs[a5].x10 = f5;
    rec_table_rows[a4].recs[a5].x14 = f6;
    rec_table_rows[a4].recs[a5].xc = f7;
}

int rec_table_get_c40fa9c(void)
{
    return rec_table_c40fa9c_value;
}

void rec_table_stub_noop(void)
{
}
