/* @unit 0c0f1590-0c0f15e0 @fill 00 */
#include "ps2_object.h"
#include "ps2_stage_props.h"
extern UvScrollStep stage_c_uv_scroll_records[];
int mesh_shift_uv_with_wrap(int, UvScrollStep *);
int stage_c_uv_scroll_prop_tick(ObjectHead *effect)
{
    switch (effect->phase) {
    case 0:
        ++effect->phase;
        effect->visible = 1;
    case 1:
        return mesh_shift_uv_with_wrap(((UvMeshPart *)effect->models[0])->mesh,
                                       &stage_c_uv_scroll_records[effect->kind]);
    }
}
