/* @unit 0c2e3320-0c2e3394 @fill 00 @poolalign 32 */

typedef struct {
    unsigned int index, x, y, columns, rows, outside;
} KamuiTile;

extern unsigned char gd_callback_state[];
#define LIMIT(offset) (*(unsigned int *)(gd_callback_state + (offset)))

void kamui_tile_set_reversed_coordinates(KamuiTile *tile)
{
    unsigned int y;
    tile->x = tile->columns - tile->index / tile->rows - 1;
    y = (tile->y = tile->index % tile->rows);
    if (y > LIMIT(0x950) || y < LIMIT(0x948) ||
        tile->x > LIMIT(0x94c) || tile->x < LIMIT(0x944))
        tile->outside = 1;
}
