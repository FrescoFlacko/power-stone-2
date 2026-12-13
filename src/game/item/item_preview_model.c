/* @unit 0c118810-0c118ee4 @fill 00 -extra=a=400 */
#include "ps2_math.h"
#include "ps2_item.h"
#include "ps2_main_state.h"

typedef struct Model {
    signed char visible;
    char pad1[5];
    short flags;
    char pad8[28];
    float size;
    Vec3 origin;
    char pad34[52];
    Vec3 *parent;
    Vec3 position;
    Ang3 rotation;
} Model;

typedef struct {
    Model *parts[20];
} PartList;

typedef struct Preview Preview;
struct Preview {
    char pad0;
    signed char kind;
    char pad2[2];
    void (*update)(Preview *);
    char pad8[12];
    signed char phase;
    char pad15[19];
    Vec3 position;
    Vec3 angles;
    Vec3 scale;
    Vec3 extra;
    char pad58[0x50];
    signed char visible;
    signed char priority;
    char padaa[2];
    short flags;
    char padae[22];
    PartList part_list;
};

typedef ItemInfo ItemDefinition;


extern ItemDefinition item_definitions[];
extern Vec3 item_preview_offsets[];
extern Vec3 item_preview_model_scales[];
extern int aux_model_bank;
extern int common_model_bank;
extern int item_preview_visible;
extern int menu_ring_editor_active;
extern SceneState scene_state;

extern void vector3_add(Vec3 *, Vec3 *, Vec3 *);
extern void model_bank_bind_object_parts(Preview *, int, int);
extern int model_bank_get_part_count(int, int);
extern void model_bank_bind_single_part(Model *, int, int, int);
extern void ui_object_apply_perspective_scale(Preview *);
extern int mode_menu_find_pad_pressed(int);
extern void object_destroy_and_unlink(Preview *);
extern Preview *object_create_with_initializer(int, int, int);

void item_preview_model_tick(Preview *preview);

void item_preview_model_configure(Preview *preview, int item)
{
    Vec3 scale;
    Vec3 position;
    Vec3 extra;
    Vec3 angles;
    Vec3
        unused_frame; /* @unused-frame 12 bytes: ROM untouched stack frame (0 reads/writes); plain C without it differs by 73 words */
    Model *part;
    float largest;
    int count;
    int i;
    unsigned int u;

    position = preview->position;
    vector3_add(&position, &position, &item_preview_offsets[item]);
    angles = preview->angles;
    extra = preview->extra;
    for (;;) {
        if (item == 7) {
            model_bank_bind_object_parts(preview, 9, aux_model_bank);
            model_bank_get_part_count(item, aux_model_bank);
            count = item_definitions[10].parts;
            break;
        }
        if (item == 8) {
            model_bank_bind_object_parts(preview, 9, aux_model_bank);
            model_bank_get_part_count(item, aux_model_bank);
            count = item_definitions[10].parts;
            break;
        }
        if (item == 35) {
            model_bank_bind_object_parts(preview, item, aux_model_bank);
            count = model_bank_get_part_count(item, aux_model_bank);
            break;
        }
        if (item == 73) {
            part = preview->part_list.parts[0];
            model_bank_bind_single_part(part, 0, item, aux_model_bank);
            part->visible = 1;
            part->flags = 15;
            part->rotation.y = -30.0f * 65536.0f / 360.0f;
            part->position.x = 0.0f;
            part->position.y = 35.0f;
            part->position.z = 0.0f;
            part->rotation.x = 0;
            part->rotation.y = 0;
            part->rotation.z = 0;
            part = preview->part_list.parts[1];
            model_bank_bind_single_part(part, 1, item, aux_model_bank);
            part->visible = 1;
            part->flags = 15;
            part->parent = &preview->part_list.parts[0]->origin;
            part = preview->part_list.parts[2];
            model_bank_bind_single_part(part, 2, item, aux_model_bank);
            part->visible = 1;
            part->flags = 15;
            part->parent = &preview->part_list.parts[1]->origin;
            part = preview->part_list.parts[3];
            model_bank_bind_single_part(part, 0, item, aux_model_bank);
            part->visible = 1;
            part->flags = 15;
            part->rotation.y = +30.0f * 65536.0f / 360.0f;
            part->position.x = 0.0f;
            part->position.y = 35.0f;
            part->position.z = 0.0f;
            part->rotation.x = 0;
            part->rotation.y = 0x8000;
            part->rotation.z = 0;
            part = preview->part_list.parts[4];
            model_bank_bind_single_part(part, 1, item, aux_model_bank);
            part->visible = 1;
            part->flags = 15;
            part->parent = &preview->part_list.parts[3]->origin;
            part = preview->part_list.parts[5];
            model_bank_bind_single_part(part, 2, item, aux_model_bank);
            part->visible = 1;
            part->flags = 15;
            part->parent = &preview->part_list.parts[4]->origin;
            count = 6;
            break;
        }
        if (item == 75) {
            model_bank_bind_single_part(preview->part_list.parts[0], 0, item, aux_model_bank);
            count = 1;
            break;
        }
        if (item == 101) {
            model_bank_bind_single_part(preview->part_list.parts[0], 0, item, aux_model_bank);
            model_bank_bind_single_part(preview->part_list.parts[1], 1, item, aux_model_bank);
            count = 2;
            break;
        }
        if (item == 106) {
            model_bank_bind_object_parts(preview, item, aux_model_bank);
            count = model_bank_get_part_count(item, aux_model_bank);
            break;
        }
        if (item == 119) {
            part = preview->part_list.parts[0];
            model_bank_bind_single_part(part, 0, item, aux_model_bank);
            part->visible = 1;
            part->flags = 15;
            part->rotation.y = -30.0f * 65536.0f / 360.0f;
            part->position.x = 0.0f;
            part->position.y = 35.0f;
            part->position.z = 0.0f;
            part->rotation.x = 0;
            part->rotation.y = 0;
            part->rotation.z = 0;
            part = preview->part_list.parts[1];
            model_bank_bind_single_part(part, 1, item, aux_model_bank);
            part->visible = 1;
            part->flags = 15;
            part->parent = &preview->part_list.parts[0]->origin;
            part = preview->part_list.parts[2];
            model_bank_bind_single_part(part, 2, item, aux_model_bank);
            part->visible = 1;
            part->flags = 15;
            part->parent = &preview->part_list.parts[1]->origin;
            part = preview->part_list.parts[3];
            model_bank_bind_single_part(part, 0, item, aux_model_bank);
            part->visible = 1;
            part->flags = 15;
            part->rotation.y = +30.0f * 65536.0f / 360.0f;
            part->position.x = 0.0f;
            part->position.y = 35.0f;
            part->position.z = 0.0f;
            part->rotation.x = 0;
            part->rotation.y = 0x8000;
            part->rotation.z = 0;
            part = preview->part_list.parts[4];
            model_bank_bind_single_part(part, 1, item, aux_model_bank);
            part->visible = 1;
            part->flags = 15;
            part->parent = &preview->part_list.parts[3]->origin;
            part = preview->part_list.parts[5];
            model_bank_bind_single_part(part, 2, item, aux_model_bank);
            part->visible = 1;
            part->flags = 15;
            part->parent = &preview->part_list.parts[4]->origin;
            count = 6;
            break;
        }
        if (item <= 119) {
            model_bank_bind_object_parts(preview, item, aux_model_bank);
            preview->flags = 15;
            model_bank_get_part_count(item, aux_model_bank);
            count = item_definitions[item + 1].parts;
            break;
        }
        if (item == 120) {
            model_bank_bind_object_parts(preview, 81, aux_model_bank);
            model_bank_get_part_count(item, aux_model_bank);
            count = item_definitions[82].parts;
            break;
        }
        if (item == 144) {
            model_bank_bind_single_part(preview->part_list.parts[0], 9, 17, common_model_bank);
            count = 1;
            break;
        }
        if (item == 145) {
            model_bank_bind_single_part(preview->part_list.parts[0], 10, 17, common_model_bank);
            count = 1;
            break;
        }
        if (item >= 128 && item <= 143) {
            model_bank_bind_single_part(preview->part_list.parts[0], item - 128, 16,
                                        common_model_bank);
            count = 1;
            break;
        }
        if (item >= 146 && item <= 149) {
            model_bank_bind_single_part(preview->part_list.parts[0], item - 130, 16,
                                        common_model_bank);
            count = 1;
            break;
        }
        if (item >= 150 && item <= 158) {
            model_bank_bind_single_part(preview->part_list.parts[0], item - 150, 17,
                                        common_model_bank);
            count = 1;
            break;
        } else {
            count = 0;
            item = 0;
            break;
        }
    }
    preview->visible = 1;
    preview->flags = 31;
    preview->priority = 33;
    preview->position = position;
    preview->angles = angles;
    preview->extra = extra;
    preview->scale.x *= item_preview_model_scales[item].x;
    preview->scale.y *= item_preview_model_scales[item].y;
    preview->scale.z *= item_preview_model_scales[item].z;
    scale = preview->scale;
    if (scale.x > scale.y) {
        if (scale.x > scale.z)
            largest = scale.x;
        else
            largest = scale.z;
    } else {
        if (scale.y > scale.z)
            largest = scale.y;
        else
            largest = scale.z;
    }
    for (i = 0; i < count; i++) {
        preview->part_list.parts[i]->visible = 1;
        preview->part_list.parts[i]->flags = 0x100f;
        preview->part_list.parts[i]->size = largest;
    }
    for (u = count; u < 20; u++)
        preview->part_list.parts[u]->visible = 0;
}

void item_preview_model_tick(Preview *preview)
{
    switch (preview->phase) {
    case 0:
        preview->phase++;
        preview->visible = 0;
        preview->flags = 31;
        preview->priority = 33;
        ui_object_apply_perspective_scale(preview);
    case 1:
        if (mode_menu_find_pad_pressed(0x200)) {
            preview->visible = 1 - preview->visible;
            item_preview_visible = 1 - item_preview_visible;
        }
        if (scene_state.page == 1)
            model_bank_bind_single_part(preview->part_list.parts[0], 13, 13, common_model_bank);
        if (scene_state.page == 2) {
            switch (scene_state.style) {
            case 0:
                model_bank_bind_single_part(preview->part_list.parts[0], 13, 13, common_model_bank);
                break;
            case 1:
                model_bank_bind_single_part(preview->part_list.parts[0], 13, 13, common_model_bank);
                break;
            case 2:
                if (menu_ring_editor_active == 1)
                    model_bank_bind_single_part(preview->part_list.parts[0], 7, 9,
                                                common_model_bank);
                else
                    model_bank_bind_single_part(preview->part_list.parts[0], 13, 13,
                                                common_model_bank);
                break;
            case 3:
                model_bank_bind_single_part(preview->part_list.parts[0], 14, 4, common_model_bank);
                break;
            case 4:
                model_bank_bind_single_part(preview->part_list.parts[0], 5, 12, common_model_bank);
                break;
            }
        }
        break;
    case 99:
        item_preview_visible = 0;
        object_destroy_and_unlink(preview);
        break;
    }
    if (scene_state.style == 5) {
        preview->visible = 0;
        item_preview_visible = 0;
    }
}

Preview *item_preview_model_spawn(void)
{
    Preview *preview;

    if ((preview = object_create_with_initializer(8, 0, 20)) != 0) {
        preview->kind = -1;
        preview->update = item_preview_model_tick;
        return preview;
    }
    return 0;
}
