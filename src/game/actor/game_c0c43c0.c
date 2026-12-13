/* @unit 0c0c43c0-0c0c4444 @fill 00 */
#include "ps2_object.h"

typedef struct {
    signed char values[28];
} Entry;
extern Entry actor_kind_column_values[];
/* manual: typed table entries and the original kind switch. */
int actor_kind_column_lookup(ObjectHead *o, int index)
{
    switch (o->kind) {
    case 0:
        return actor_kind_column_values[index].values[0];
    case 1:
        return actor_kind_column_values[index].values[1];
    case 2:
        return actor_kind_column_values[index].values[2];
    case 3:
        return actor_kind_column_values[index].values[3];
    case 4:
        return actor_kind_column_values[index].values[4];
    case 5:
        return actor_kind_column_values[index].values[5];
    case 6:
        return actor_kind_column_values[index].values[6];
    case 7:
        return actor_kind_column_values[index].values[7];
    case 8:
        return actor_kind_column_values[index].values[8];
    case 9:
        return actor_kind_column_values[index].values[9];
    case 10:
        return actor_kind_column_values[index].values[10];
    case 11:
        return actor_kind_column_values[index].values[11];
    case 14:
        return actor_kind_column_values[index].values[14];
    case 15:
        return actor_kind_column_values[index].values[15];
    }
    return 0;
}
