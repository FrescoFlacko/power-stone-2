/* @unit 0c04ea10-0c04f0c4 @fill 00 -extra=a=400 */
#include "ps2_math.h"
#include "ps2_effect.h"
typedef struct CreditsObject {
    signed char tag, player, kind, variant;
    int callback;
    char pad8[8];
    struct CreditsObject *owner;
    signed char phase, subphase, state, mode;
    char pad18[4];
    short frame, timer, counter, delay;
    char pad24[4];
    EffectVector position;
    int rotation_x, rotation_y, rotation_z;
    EffectVector scale, velocity, acceleration;
    char pad64[68];
    signed char visible;
    unsigned char priority;
    char padAA[2];
    short flags;
    char padAE[2];
    float opacity;
    EffectVector color;
    int part_count;
    struct {
        EffectPart *p[16];
    } parts;
} CreditsObject;

typedef Vec3 GlyphColor;

extern unsigned short credits_glyph_parts[];
extern float credits_glyph_left_width[];
extern float credits_glyph_right_width[];
extern GlyphColor credits_style_colors[];
extern signed char *credits_text_entries[][2];
extern int common_model_bank;
#define common_model_bank ((void *)common_model_bank) /* this unit's view */
extern int banner_model_bank;
#define banner_model_bank ((void *)banner_model_bank) /* this unit's view */
extern int credits_entry_index;

void object_destroy_and_unlink(int);
extern CreditsObject *object_create_with_initializer(int, int, int);
extern int model_bank_bind_object_parts(void *, int, void *);
extern int model_bank_bind_single_part(void *, int, int, void *);
void credits_text_line_tick(int a4);
void credits_spawn_entry(CreditsObject *unused, int index);
void credits_sequence_tick(CreditsObject *o);
void credits_sequence_spawn(void);

void credits_text_line_tick(int object)
{
    switch (((CreditsObject *)object)->phase) {
    case 0:
        ((CreditsObject *)object)->opacity = 0.0f;
        ++((CreditsObject *)object)->phase;
    case 1:
        ((CreditsObject *)object)->position.y += 0.015f;
        ((CreditsObject *)object)->opacity += 0.02f;
        if (((CreditsObject *)object)->opacity > 1.0f)
            ++((CreditsObject *)object)->phase;
        break;
    case 2:
        ((CreditsObject *)object)->position.y += 0.013f;
        if (((CreditsObject *)object)->position.y > 1.25f)
            ++((CreditsObject *)object)->phase;
        break;
    case 3:
        ((CreditsObject *)object)->position.y += 0.015f;
        ((CreditsObject *)object)->opacity -= 0.02f;
        if (((CreditsObject *)object)->opacity < 0.0f)
            ++((CreditsObject *)object)->phase;
        break;
    default:
        object_destroy_and_unlink(object);
        break;
    }
}

void credits_spawn_entry(CreditsObject *unused, int index)
{
    signed char *text;
    signed char code;
    CreditsObject *object;
    EffectPart *glyph;
    int n, first, i;
    float cursor, left, right;

    switch (*credits_text_entries[index][1]) {
    case 127:
        if ((object = object_create_with_initializer(8, 0, 1)) != 0) {
            object->callback = (int)credits_text_line_tick;
            model_bank_bind_object_parts(object, 2, common_model_bank);
            object->visible = 1;
            object->flags = 1055;
            object->priority = 128;
            object->position.x = -1.0f;
            object->position.y = -2.0f;
            object->position.z = -5.0f;
            object->scale.x = 0.0078125f;
            object->scale.y = 0.0078125f;
            object->scale.z = 0.0078125f;
            object->opacity = 0.0f;
            object->parts.p[0]->active = 1;
            object->parts.p[0]->flags = 256;
            object->parts.p[0]->position.x = 0.0f;
            object->parts.p[0]->position.y = 0.0f;
            object->parts.p[0]->position.z = 0.0f;
        }
        break;
    case 126:
        if ((object = object_create_with_initializer(8, 0, 1)) != 0) {
            object->callback = (int)credits_text_line_tick;
            model_bank_bind_object_parts(object, 3, common_model_bank);
            object->visible = 1;
            object->flags = 1055;
            object->priority = 128;
            object->position.x = -0.5f;
            object->position.y = -2.0f;
            object->position.z = -5.0f;
            object->scale.x = 0.0078125f;
            object->scale.y = 0.0078125f;
            object->scale.z = 0.0078125f;
            object->opacity = 0.0f;
            object->parts.p[0]->active = 1;
            object->parts.p[0]->flags = 256;
            object->parts.p[0]->position.x = 0.0f;
            object->parts.p[0]->position.y = 0.0f;
            object->parts.p[0]->position.z = 0.0f;
        }
        break;
    case 125:
        if ((object = object_create_with_initializer(8, 0, 1)) != 0) {
            object->callback = (int)credits_text_line_tick;
            model_bank_bind_object_parts(object, 4, common_model_bank);
            object->visible = 1;
            object->flags = 1055;
            object->priority = 128;
            object->position.x = -0.0f;
            object->position.y = -2.0f;
            object->position.z = -5.0f;
            object->scale.x = 0.0078125f;
            object->scale.y = 0.0078125f;
            object->scale.z = 0.0078125f;
            object->opacity = 0.0f;
            object->parts.p[0]->active = 1;
            object->parts.p[0]->flags = 256;
            object->parts.p[0]->position.x = 0.0f;
            object->parts.p[0]->position.y = 0.0f;
            object->parts.p[0]->position.z = 0.0f;
        }
        break;
    default:

        left = 0.0f;
        right = 0.0f;
        cursor = 0.0f;
        text = credits_text_entries[index][0];
        if (*text == 0)
            break;

        n = 0;
        while (*text++)
            n++;

        text = credits_text_entries[index][0];
        if (n > 10) {
            first = 10;
            n -= 10;
        } else {
            first = n;
            n = 0;
        }

        if ((object = object_create_with_initializer(8, 0, first)) != 0) {
            object->callback = (int)credits_text_line_tick;
            object->visible = 1;
            object->flags = 1055;
            object->priority = 128;
            object->opacity = 0.0f;
            object->position.x = -2.0f;
            object->position.y = -2.0f;
            object->position.z = -5.0f;
            object->scale.x = 0.02f;
            object->scale.y = 0.02f;
            object->scale.z = 0.02f;
            for (i = 0; i < first; i++) {
                glyph = object->parts.p[i];
                code = *text++;
                if (code != ' ')
                    glyph->active = 1;
                else
                    glyph->active = 0;
                if (credits_glyph_left_width[code] + left > credits_glyph_right_width[code] + right)
                    cursor += (credits_glyph_left_width[code] + left) / 2.0f;
                else
                    cursor += (credits_glyph_right_width[code] + right) / 2.0f;
                left = credits_glyph_left_width[code];
                right = credits_glyph_right_width[code];
                model_bank_bind_single_part(glyph, 0, credits_glyph_parts[code], banner_model_bank);
                glyph->flags = 799;
                glyph->position.x = cursor;
                glyph->position.y = 0.0f;
                glyph->position.z = 0.0f;
                glyph->scale.x = 1.0f;
                glyph->scale.y = 1.0f;
                glyph->scale.z = 1.0f;
                glyph->color.value[1] = credits_style_colors[*credits_text_entries[index][1]].x;
                glyph->color.value[2] = credits_style_colors[*credits_text_entries[index][1]].y;
                glyph->color.value[3] = credits_style_colors[*credits_text_entries[index][1]].z;
            }
        }

        if (n != 0) {
            if ((object = object_create_with_initializer(8, 0, n)) != 0) {
                object->callback = (int)credits_text_line_tick;
                object->visible = 1;
                object->flags = 1055;
                object->priority = 128;
                object->opacity = 0.0f;
                object->position.x = -2.0f;
                object->position.y = -2.0f;
                object->position.z = -5.0f;
                object->scale.x = 0.02f;
                object->scale.y = 0.02f;
                object->scale.z = 0.02f;
                for (i = 0; i < n; i++) {
                    glyph = object->parts.p[i];
                    code = *text++;
                    if (code != ' ')
                        glyph->active = 1;
                    else
                        glyph->active = 0;
                    if (credits_glyph_left_width[code] + left >
                        credits_glyph_right_width[code] + right)
                        cursor += (credits_glyph_left_width[code] + left) / 2.0f;
                    else
                        cursor += (credits_glyph_right_width[code] + right) / 2.0f;
                    left = credits_glyph_left_width[code];
                    right = credits_glyph_right_width[code];
                    model_bank_bind_single_part(glyph, 0, credits_glyph_parts[code],
                                                banner_model_bank);
                    glyph->flags = 799;
                    glyph->position.x = cursor;
                    glyph->position.y = 0.0f;
                    glyph->position.z = 0.0f;
                    glyph->scale.x = 1.0f;
                    glyph->scale.y = 1.0f;
                    glyph->scale.z = 1.0f;
                    glyph->color.value[1] = credits_style_colors[*credits_text_entries[index][1]].x;
                    glyph->color.value[2] = credits_style_colors[*credits_text_entries[index][1]].y;
                    glyph->color.value[3] = credits_style_colors[*credits_text_entries[index][1]].z;
                }
            }
        }
        break;
    }
}

void credits_sequence_tick(CreditsObject *o)
{
    switch (o->phase) {
    case 0:
        credits_entry_index = 0;
        o->frame = 1140;
        o->frame = 1;
        o->phase++;
    case 1:
        if (--o->frame == 0)
            o->phase++;
        break;
    case 2:
        switch (o->subphase) {
        case 0:
            o->frame = 15;
            o->subphase++;
            break;
        case 1:
            if (credits_text_entries[credits_entry_index][0] == 0) {
                o->subphase++;
                return;
            }
            if (--o->frame == 0) {
                credits_spawn_entry(o, credits_entry_index++);
                o->subphase = 0;
            }
            break;
        default:
            o->phase++;
            break;
        }
        break;
    default:
        object_destroy_and_unlink((int)o);
        break;
    }
}

void credits_sequence_spawn(void)
{
    CreditsObject *p;
    if ((p = object_create_with_initializer(8, 0, 0)) != 0)
        p->callback = (int)credits_sequence_tick;
}
