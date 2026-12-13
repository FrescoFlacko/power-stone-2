/* @unit 0c2e32a0-0c2e3314 @fill 00 @poolalign 32 */

typedef struct {
    unsigned int position, column, row, stride, state, out_of_range;
} GdPosition;

typedef struct {
    unsigned char reserved[0x944];
    unsigned int min_column, min_row, max_column, max_row;
} GdBounds;

#define GD_BOUNDS (*(GdBounds *)0x0c8be7a8)

void gd_update_position_bounds(GdPosition *entry)
{
    unsigned int row;
    entry->column = entry->position % entry->stride;
    row = entry->row = entry->position / entry->stride;
    if (row > GD_BOUNDS.max_row || row < GD_BOUNDS.min_row ||
        entry->column > GD_BOUNDS.max_column || entry->column < GD_BOUNDS.min_column)
        entry->out_of_range = 1;
}
