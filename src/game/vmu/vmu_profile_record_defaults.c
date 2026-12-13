/* @unit 0c02cbcc-0c02cd20 @fill 00 -extra=a=400 */
#include "ps2_vmu_data.h"
#include "ps2_item.h"
typedef unsigned char U8;
typedef ItemInfo Unlock;
extern Unlock item_definitions[144];
extern signed char key_config_default_map[2][7];
extern VmuProfileRecord vmu_profile_records[2];

void vmu_profile_unlock_up_to_level(int player, int level)
{
    register unsigned int *word;
    int bit = 0;
    register Unlock *unlock;
    word = vmu_profile_records[player].words;
    unlock = item_definitions;
    do {
        if (unlock->rank <= level)
            *word |= 1 << bit;
        if (++bit > 31) {
            ++word;
            bit = 0;
        }
        ++unlock;
    } while (unlock <= &item_definitions[143]);
}

void vmu_profile_default_key_map(int player)
{
    int i, j, k;
    for (i = 0; i < 2; i++)
        for (j = 0; j < 7; j++)
            for (k = 0; k < 2; k++)
                vmu_profile_records[player].controls[i].keys[j][k] = key_config_default_map[k][j];
}

void vmu_profile_record_reset(int player)
{
    int i, j;
    vmu_profile_records[player].header[0] = 0;
    vmu_profile_records[player].header[1] = 0;
    vmu_profile_unlock_up_to_level(player, 2);
    vmu_profile_default_key_map(player);
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 4; j++)
            vmu_profile_records[player].controls[i].setting[j] = 0;
        for (j = 0; j < 5; j++)
            vmu_profile_records[player].controls[i].option[j] = 0;
    }
}
