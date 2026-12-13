/* @unit 0c11eae8-0c11eca4 @fill 00 -extra=a=400 */
#include "ps2_item.h"
extern int item_catalog_flags[], item_status_flags[];
typedef ItemInfo Item;
extern Item item_definitions[];

void item_catalog_reveal_by_book(int choice)
{
    int i = 0, type = -1;
    switch (choice) {
    case 173:
        type = 0;
        break;
    case 174:
        type = 1;
        break;
    case 175:
        type = 2;
        break;
    case 176:
        type = 3;
        break;
    case 177:
        type = 4;
        break;
    case 178:
        type = 5;
        break;
    case 179:
        type = 6;
        break;
    case 180:
        type = 7;
        break;
    case 181:
        type = 8;
        break;
    }
    if (type == -1)
        return;
    if (type >= 0 && type <= 4) {
        for (; i <= 120; i++)
            if (item_definitions[i + 1].rank == type + 1)
                item_status_flags[i] |= 0x4000;
    } else if (type == 5) {
        for (i = 0; i <= 120; i++) {
            if (item_definitions[i + 1].rank == 6)
                item_status_flags[i] |= 0x4000;
            if (item_definitions[i + 1].rank == 7)
                item_status_flags[i] |= 0x4000;
            /* stripped debug/assert: adds one zero-code SHCGEN tree in loop 5 so #52's span (8) > flags' (7) */
            (void)0;
        }
    } else if (type == 6) {
        for (i = 0;; i++) {
            if (item_catalog_flags[i] == -1)
                break;
            if (item_catalog_flags[i] == 4)
                item_status_flags[i] |= 0x4000;
        }
    } else if (type == 7) {
        for (i = 0;; i++) {
            if (item_catalog_flags[i] == -1)
                break;
            if (item_catalog_flags[i] == 2)
                item_status_flags[i] |= 0x4000;
        }
    } else if (type == 8) {
        for (i = 0;; i++) {
            if (item_catalog_flags[i] == -1)
                break;
            if (item_catalog_flags[i] == 16)
                item_status_flags[i] |= 0x4000;
        }
    }
}
