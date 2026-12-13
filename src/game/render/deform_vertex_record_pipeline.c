/* @unit 0c039824-0c03a584 @fill 00 -extra=a=400 */
#include "ps2_math.h"
#include "ps2_effect.h"
#include "ps2_actor.h"

typedef struct {
    signed char mesh_type, mesh_index, distance_mode, filter;
    Vec3 origin;
    float limit, blue, alpha, red, green;
    short *neighbors, *order;
    int count;
    Vec3 *points;
    int *map;
    Vec3 *scratch;
    float *distances, *neighbor_distances;
    int *enabled;
} DeformationRecord;

extern void vector3_subtract(Vec3 *, const Vec3 *, const Vec3 *);
extern float vector3_length(const Vec3 *);

int deform_test_vertical_depth_bounds(float *position)
{
    if (position[1] < 23.0f && position[2] > -7.0f)
        return -1;
    return 0;
}

void deform_find_closer_radius_neighbors(DeformationRecord *record)
{
    short i, j;
    Vec3 offset;
    float limit = 99999.0f;
    for (i = 0; i < record->count; ++i) {
        float closest = limit;
        for (j = 0; j < record->count; ++j) {
            if (i != j && record->distances[i] > record->distances[j]) {
                Vec3 *points = record->points;
                float length;
                vector3_subtract(&offset, &points[j],
                                 (Vec3 *)((unsigned int)points + i * sizeof(*points)));
                length = vector3_length(&offset);
                if (closest > length) {
                    record->neighbors[i] = j;
                    record->neighbor_distances[i] = length;
                    closest = length;
                }
            }
        }
    }
}

int deform_extract_flagged_model_vertices(Vec3 *vertices, int *indices, int *model)
{
    int written = 0;
    int *base = model;
    model += 6;
    while (*model) {
        int i, count;
        if (*model < 0)
            model += 20;
        if (*model++ & 16)
            count = *model++;
        else
            count = *model++ * 3;
        for (i = 0; i < count; i++) {
            if (*model & 1) {
                indices[written] = model - base;
                vertices[written] = *(Vec3 *)model;
                written++;
                model += 8;
            } else {
                model += 2;
            }
        }
    }
    return written;
}

typedef char NodeBytes[144];
typedef struct {
    char header[36];
    NodeBytes primary[2][30];
    NodeBytes secondary[2][5];
    NodeBytes tertiary[2][5];
    NodeBytes quaternary[2][5];
} DeformBanks;

char *deform_model_node_lookup(char *object, int bank, int type, int index)
{
    register DeformBanks *base = (DeformBanks *)(object + 0x444);
    unsigned int offset = (unsigned int)index * sizeof(NodeBytes);
    switch (type) {
    case 0:
        return ((char **)(object + 0xc4))[index];
    case 1:
        return (char *)((unsigned int)&base->primary +
                        (unsigned int)bank * sizeof(base->primary[0]) + offset);
    case 2:
        return (char *)((unsigned int)&base->secondary +
                        (unsigned int)bank * sizeof(base->secondary[0]) + offset);
    case 3:
        return (char *)((unsigned int)&base->tertiary +
                        (unsigned int)bank * sizeof(base->tertiary[0]) + offset);
    case 4:
        return (char *)((unsigned int)&base->quaternary +
                        (unsigned int)bank * sizeof(base->quaternary[0]) + offset);
    default:
        return 0;
    }
}

/* The mesh and position are the CanonModel node fields. */
typedef struct {
    char pad00[8];
    int *mesh;
    char pad0c[96];
    Vec3 position;
} DeformNode;

extern void vec3_scale_components(Vec3 *, float, float, float);

typedef Rgba CanonRgba;
typedef struct {
    signed char mesh_type, mesh_index, distance_mode, filter;
    Vec3 origin;
    float limit;
    CanonRgba color;
} DeformInput;
typedef EffectObject CanonActor;

extern DeformInput *deform_input_tables[][2];

extern int deform_kind_count;
extern signed char deform_player_vertex_counts[][2];
extern DeformationRecord *deform_player_records[][2];
extern int deform_record_count;
extern DeformationRecord deform_records[];
extern Vec3 deform_vertex_points[];
extern int deform_vertex_record_count;
extern int deform_vertex_maps[];
extern Vec3 deform_vertex_scratch[];
extern short deform_vertex_neighbors[];
extern short deform_vertex_order[];
extern float deform_vertex_distances[];
extern float deform_neighbor_distances[];
extern int deform_vertex_enabled[];
extern int (*const deform_vertex_filters[])(Vec3 *, float, float);

void deform_collect_vertex_records(CanonActor *object)
{
    DeformInput *input;
    DeformNode *node;
    DeformationRecord *record;
    int bank, count, i, j;
    Vec3 point, origin;

    if (object->kind >= deform_kind_count)
        return;
    for (bank = 0; bank < 2; bank++) {
        input = deform_input_tables[object->kind][bank];
        if (!input) {
            deform_player_vertex_counts[object->player][bank] = 0;
            continue;
        }
        deform_player_records[object->player][bank] = &deform_records[deform_record_count];
        count = 0;
        while (input->mesh_type >= 0) {
            if (deform_record_count >= 40)
                break;
            node = (DeformNode *)deform_model_node_lookup((char *)object, bank, input->mesh_type,
                                                          input->mesh_index);
            if (!node || !node->mesh) {
                ++input;
                continue;
            }
            record = &deform_records[deform_record_count];
            record->points = &deform_vertex_points[deform_vertex_record_count];
            record->map = &deform_vertex_maps[deform_vertex_record_count];
            record->scratch = &deform_vertex_scratch[deform_vertex_record_count];
            record->neighbors = &deform_vertex_neighbors[deform_vertex_record_count];
            record->order = &deform_vertex_order[deform_vertex_record_count];
            record->distances = &deform_vertex_distances[deform_vertex_record_count];
            record->neighbor_distances = &deform_neighbor_distances[deform_vertex_record_count];
            record->enabled = &deform_vertex_enabled[deform_vertex_record_count];
            record->mesh_type = input->mesh_type;
            record->mesh_index = input->mesh_index;
            record->distance_mode = input->distance_mode;
            record->filter = input->filter;
            record->origin = input->origin;
            record->limit = input->limit;
            record->alpha = input->color.alpha;
            record->red = input->color.red;
            record->green = input->color.green;
            record->blue = input->color.blue;
            record->count =
                deform_extract_flagged_model_vertices(record->points, record->map, node->mesh);
            for (i = 0; i < record->count; i++) {
                if (deform_vertex_record_count >= 896) {
                    record->count = i;
                    break;
                }
                point = deform_vertex_points[deform_vertex_record_count];
                switch (record->distance_mode) {
                case 0:
                    deform_neighbor_distances[deform_vertex_record_count] =
                        deform_vertex_distances[deform_vertex_record_count] =
                            vector3_length(&point);
                    break;
                case 1:
                    origin = node->position;
                    vec3_scale_components(&origin, -1.0f, -1.0f, -1.0f);
                    vector3_subtract(&point, &point, &origin);
                    deform_neighbor_distances[deform_vertex_record_count] =
                        deform_vertex_distances[deform_vertex_record_count] =
                            vector3_length(&point);
                    break;
                case 2:
                    origin = record->origin;
                    vector3_subtract(&point, &point, &origin);
                    deform_neighbor_distances[deform_vertex_record_count] =
                        deform_vertex_distances[deform_vertex_record_count] =
                            vector3_length(&point);
                    break;
                }
                deform_vertex_neighbors[deform_vertex_record_count] = -1;
                record->order[i] = i;
                deform_vertex_record_count++;
            }
            deform_find_closer_radius_neighbors(record);
            for (i = 0; i < record->count - 1; i++) {
                for (j = i + 1; j < record->count; j++) {
                    if (record->distances[record->order[i]] > record->distances[record->order[j]]) {
                        short saved = record->order[i];
                        record->order[i] = record->order[j];
                        record->order[j] = saved;
                    }
                }
            }
            for (i = 0; i < record->count; i++) {
                if (deform_vertex_filters[record->filter](&record->points[i], record->distances[i],
                                                          record->limit) < 0)
                    record->enabled[i] = 0;
                else
                    record->enabled[i] = 1;
            }
            ++input;
            deform_record_count++;
            count++;
        }
        deform_player_vertex_counts[object->player][bank] = count;
    }
}


typedef struct {
    float *source;
    char pad04[56];
} Mesh;

typedef struct {
    char pad00[24];
    int count;
    Mesh *meshes;
} Node;

typedef struct {
    char pad00[16];
    Node nodes[1];
} Model;

typedef struct {
    char pad00;
    signed char player;
    signed char stage;
    char pad03[14103];
    signed char bank;
} Object;

extern int player_model_banks[][2];
#define player_model_banks ((Model * (*)[2]) player_model_banks) /* this unit's view */
extern int deform_player_restore_flags[];

void player_model_restore_vertices(Object *object)
{
    DeformationRecord *records = deform_player_records[object->player][object->bank];
    int count = deform_player_vertex_counts[object->player][object->bank];
    int i, j, index;
    DeformationRecord *record;
    Node *node;
    float *source;

    if (object->stage >= deform_kind_count)
        return;
    for (i = 0; i < count; i++) {
        record = &records[i];
        node = &player_model_banks[object->player][object->bank]->nodes[record->mesh_type];
        if (record->mesh_index >= node->count)
            return;
        source = node->meshes[record->mesh_index].source;
        if (source) {
            for (j = 0; j < record->count; j++) {
                index = record->order[j];
                *(Vec3 *)(source + record->map[index]) = record->points[index];
            }
        }
    }
    deform_player_vertex_counts[object->player][object->bank] = 0;
}

void player_vertex_flag_clear(int index)
{
    deform_player_restore_flags[index] = 0;
}

void player_vertex_records_reset(int index)
{
    int i;

    deform_player_restore_flags[index] = 0;
    for (i = 0; i < 2; i++)
        deform_player_vertex_counts[index][i] = 0;
}


typedef struct {
    char pad00[8];
    int *vertices;
    char pad0c[28];
    float bank[16];
    float *matrix;
} DeformMeshNode;

extern GamePlayer player_table[];
extern signed char scene_state_pause_a;
extern signed char scene_state_pause_b;
extern unsigned int game_frame_counter;
extern void matrix_select_stack(int);
extern float matrix_invert_lu_in_place(int);
extern void vector3_add(Vec3 *, Vec3 *, Vec3 *);
extern void matrix_transform_point_xyz(Vec3 *, Vec3 *);
extern void matrix_extract_translation_vec3(float *, Vec3 *);
extern void matrix_load_scalar_bank(void *);
extern float math_sin_angle16(int);

void deform_restore_player_models(void)
{
    int i, bank;
    GamePlayer *actor;

    for (i = 0; i < 4; i++) {
        actor = &player_table[i];
        if (deform_player_restore_flags[i]) {
            for (bank = 0; bank < 2; bank++) {
                actor->form = bank;
                player_model_restore_vertices((Object *)actor);
            }
            actor->form = 0;
        }
    }
}

void deform_reset_player_records(void)
{
    int i;

    for (i = 0; i < 4; i++)
        deform_player_restore_flags[i] = 1;
    deform_restore_player_models();
    for (i = 0; i < 4; i++)
        deform_player_restore_flags[i] = 0;
    deform_vertex_record_count = 0;
    deform_record_count = 0;
}

void deform_collect_player_records(void)
{
    int i;
    GamePlayer *actor;

    deform_restore_player_models();
    deform_vertex_record_count = 0;
    deform_record_count = 0;
    for (i = 0; i < 4; i++) {
        actor = &player_table[i];
        if (!actor->present)
            continue;
        deform_collect_vertex_records((CanonActor *)actor);
        deform_player_restore_flags[i] = 1;
    }
}

void deform_apply_record(DeformationRecord *record, DeformMeshNode *node);

void deform_update_player(GamePlayer *actor)
{
    DeformationRecord *records = deform_player_records[actor->player][actor->form];
    int count = deform_player_vertex_counts[actor->player][actor->form];
    int i;
    DeformationRecord *record;
    DeformMeshNode *node;

    if (actor->visible && actor->kind < deform_kind_count) {
        if (!actor->deform_paused || !scene_state_pause_a || !scene_state_pause_b) {
            matrix_select_stack(1);
            for (i = 0; i < count; i++) {
                record = &records[i];
                node = (DeformMeshNode *)deform_model_node_lookup(
                    (char *)actor, actor->form, record->mesh_type, record->mesh_index);
                if (!node->vertices)
                    continue;
                deform_apply_record(record, node);
            }
        }
    }
}

void deform_transform_record_points(DeformationRecord *record, int *vertices)
{
    short *order = record->order;
    int *enabled = record->enabled;
    int count = record->count;
    int *map = record->map;
    Vec3 *points = record->points;
    Vec3 *scratch = record->scratch;
    Vec3 point;
    int i, index;
    Vec3 *vertex;

    for (i = 0; i < count; i++) {
        index = *order;
        order++;
        if (!enabled[index])
            continue;
        matrix_transform_point_xyz(&points[index], &point);
        vertex = (Vec3 *)&vertices[map[index]];
        vector3_subtract(vertex, &point, &scratch[index]);
    }
}

void deform_wave_record_points(DeformationRecord *record, int *vertices)
{
    short *order = record->order;
    int *enabled = record->enabled;
    int count = record->count;
    int *map = record->map;
    Vec3 *scratch = record->scratch;
    float *distances = record->distances;
    float amplitude = record->green;
    float frequency = record->alpha;
    float vertical = record->red;
    float minimum = record->blue;
    int phase = game_frame_counter * 1024;
    int i, index, angle;
    float distance, scale, yscale, clamped;
    Vec3 *vertex, *position;

    for (i = 0; i < count; i++) {
        index = *order;
        order = order + 1;
        if (!enabled[index])
            continue;
        {
            angle = phase;
            distance = distances[index];
            angle += (int)(distance * 1000.0f);
            if (distance != 0.0f) {
                distance *= frequency;
                scale = 2.0f / distance;
            } else
                scale = 1.0f;
            if (scale > 1.0f)
                scale = 1.0f;
            else if (minimum > scale)
                scale = minimum;
            yscale = scale;
            if ((yscale *= vertical) > 1.0f)
                yscale = 1.0f;
            else if (minimum > yscale) {
                clamped = minimum;
                yscale = clamped;
            }
            vertex = (Vec3 *)&vertices[map[index]];
            vec3_scale_components(vertex, scale, yscale, scale);
            position = &scratch[index];
            vector3_add(position, position, vertex);
            position->x += amplitude * math_sin_angle16(angle);
            position->y += amplitude * math_sin_angle16(angle * 2);
            position->z += amplitude * math_sin_angle16(angle * 3);
            matrix_transform_point_xyz(position, vertex);
        }
    }
}

void deform_chain_record_points(DeformationRecord *record, int *vertices, DeformMeshNode *node)
{
    int mode = record->distance_mode;
    int *enabled = record->enabled;
    short *order = record->order;
    int count = record->count;
    int *map = record->map;
    short *parents = record->neighbors;
    float *lengths = record->neighbor_distances;
    Vec3 *scratch = record->scratch;
    Vec3 delta, anchor;
    int i, index;
    short parent;
    Vec3 *vertex, *other;
    float scale;

    switch (mode) {
    case 1:
        matrix_extract_translation_vec3(node->matrix, &delta);
        matrix_transform_point_xyz(&delta, &anchor);
        break;
    case 2:
        anchor = record->origin;
        break;
    }
    matrix_load_scalar_bank(node->bank);
    if (mode == 0) {
        for (i = 0; i < count; i++) {
            index = *order;
            order++;
            if (!enabled[index])
                continue;
            {
                vertex = (Vec3 *)&vertices[map[index]];
                other = (Vec3 *)&vertices[map[parent = parents[index]]];
                if (parent < 0)
                    delta = *vertex;
                else
                    vector3_subtract(&delta, vertex, other);
                scale = vector3_length(&delta);
                if (scale == 0.0f)
                    scale = 0.000001f;
                scale = lengths[index] / scale;
                vec3_scale_components(&delta, scale, scale, scale);
                if (parents[index] < 0)
                    *vertex = delta;
                else
                    vector3_add(vertex, other, &delta);
                matrix_transform_point_xyz(vertex, &scratch[index]);
                *(int *)vertex |= 1;
            }
        }
    } else {
        for (i = 0; i < count; i++) {
            index = *order;
            order++;
            if (!enabled[index])
                continue;
            {
                vertex = (Vec3 *)&vertices[map[index]];
                other = (Vec3 *)&vertices[map[parent = parents[index]]];
                if (parent < 0)
                    vector3_subtract(&delta, vertex, &anchor);
                else
                    vector3_subtract(&delta, vertex, other);
                scale = vector3_length(&delta);
                if (scale == 0.0f)
                    scale = 0.000001f;
                scale = lengths[index] / scale;
                vec3_scale_components(&delta, scale, scale, scale);
                if (parents[index] < 0)
                    vector3_add(vertex, &anchor, &delta);
                else
                    vector3_add(vertex, other, &delta);
                matrix_transform_point_xyz(vertex, &scratch[index]);
                *(int *)vertex |= 1;
            }
        }
    }
}

void deform_apply_record(DeformationRecord *record, DeformMeshNode *node)
{
    int *vertices = node->vertices;

    matrix_load_scalar_bank(node->bank);
    deform_transform_record_points(record, vertices);
    matrix_invert_lu_in_place(0);
    deform_wave_record_points(record, vertices);
    deform_chain_record_points(record, vertices, node);
}
