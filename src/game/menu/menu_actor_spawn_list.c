/* @unit 0c119ba4-0c119c18 @fill 00 -extra=a=400 */
typedef struct MenuBlob {
    int list_id;
    signed char variant;
} MenuBlob;
typedef struct MenuActor {
    char pad0;
    signed char owner;
    char pad2[2];
    void (*update)(int);
    char pad8[0x414];
    MenuBlob menu;
} MenuActor;

extern MenuActor *object_create_with_initializer(int, int, int);
extern void inventory_menu_refresh_selection(int);

extern int inventory_category_mask;
extern int item_list_cursor;
extern int item_list_prev_cursor;
extern int item_list_view_row;

int menu_actor_spawn_list(int list_id, int variant)
{
    MenuActor *actor;

    inventory_category_mask = list_id;
    item_list_cursor = 0;
    item_list_prev_cursor = 0;
    item_list_view_row = 0;
    if ((actor = object_create_with_initializer(5, 0, 0)) != 0) {
        MenuBlob *menu = &actor->menu;
        actor->owner = -1;
        actor->update = inventory_menu_refresh_selection;
        menu->list_id = list_id;
        menu->variant = variant;
        return (int)actor;
    }
    return 0;
}
