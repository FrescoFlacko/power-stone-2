/*
 * ps2_render_model.h - model-part pools and model bank records shared by
 * the src/game/render pool and model bank units.
 *
 * C89 / SHC 5.x safe, types only (externs stay in the .c files). Phase 6
 * (p6-render-system): one type per duplicated unit-local layout.
 *
 *   address       global                          type
 *   0x0c409280    part_pool_c_parts[80]           PooledModelPart
 *   0x0c40bf80    model_part_pool_free_list[80]   PooledModelPart *
 *                 part_pool_a/b/d free lists      PooledModelPart *
 *                 subpart_pool_a/b_parts          PooledSubpart
 */
#ifndef PS2_RENDER_MODEL_H
#define PS2_RENDER_MODEL_H

#include "ps2_math.h"

/*
 * Pooled model part (0x90 bytes, the ModelPart of ps2_render.h seen by the
 * part pools): part_pool_c_parts[] and the parts that model_part_pool_free_list
 * (0x0c40bf80) stacks. The pool code resets kind/frames/scale/pos from the
 * part_pool_template_* constants and tags the owning pool at +0x01.
 */
typedef struct PooledModelPart {
    signed char kind; /* +0x00 ModelPart.active */
    signed char
        pool; /* +0x01 1: 168-byte pool, 2: 2108-byte pool, 3: model part pool; also: owner */
    char pad02[4];
    short frames; /* +0x06 ModelPart.flags; also: color */
    char pad08[0x24 - 0x08];
    float scale; /* +0x24 */
    char pad28[0x84 - 0x28];
    Vec3 pos; /* +0x84 ModelPart.scale; also: defaults */
} PooledModelPart;

/*
 * Object that takes pooled model parts (display_part_pool_manager.c,
 * display_part_pool_d.c): the child count at +0xc0 (ModelPart owners'
 * model_count), the child table at +0xc4 and the link count after it.
 */
typedef struct PartPoolOwner {
    char pad0[0xc0];
    int nchild; /* +0xc0 */
    struct {
        PooledModelPart *child[(0x114 - 0xc4) / 4];
    } tbl; /* +0xc4 */
    int nlink; /* +0x114 */
} PartPoolOwner;

/*
 * Pooled model subpart (0xac bytes; subpart_pool_a_parts[32],
 * subpart_pool_b_parts[8]): reset from subpart_pool_template_vector and
 * subpart_pool_template_flags.
 */
typedef struct PooledSubpart {
    unsigned char pad0[0x18];
    Vec3 defaults; /* +0x18 */
    unsigned char pad24[0x40];
    unsigned short flags; /* +0x64 */
    unsigned char pad66[0x46];
} PooledSubpart;

/* Model that takes pooled subparts: count at +0x114, the table after it. */
typedef struct SubpartPoolOwner {
    unsigned char pad0[0x114];
    int count; /* +0x114 */
    struct {
        PooledSubpart *slots[32];
    } parts; /* +0x118 */
} SubpartPoolOwner;

/*
 * Three words of a model bank record. The loader relocates a (a file
 * offset) to a pointer; the binders copy all three into a model part.
 */
typedef struct ModelBankWords {
    int a, b, c;
} ModelBankWords;

/* Parent link of a model bank record (8 bytes). */
typedef struct ModelBankLink {
    int flag; /* +0x00 */
    int index; /* +0x04 */
} ModelBankLink;

/* One part record of a model bank entry (60 bytes). */
typedef struct ModelBankRecord {
    ModelBankWords pos; /* +0x00 */
    ModelBankLink connection; /* +0x0c */
    int gap[4];
    ModelBankWords from36; /* +0x24 */
    ModelBankWords from48; /* +0x30 */
} ModelBankRecord;

/* Model bank entry (32 bytes): one model with count part records. */
typedef struct ModelBankEntry {
    ModelBankWords head; /* +0x00 */
    ModelBankWords next; /* +0x0c */
    int count; /* +0x18 */
    ModelBankRecord *records; /* +0x1c */
} ModelBankEntry;

#endif /* PS2_RENDER_MODEL_H */
