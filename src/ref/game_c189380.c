/* The body uses custom assembly conventions internally; its entry arguments
   are the object in r4, vertex data in r5, and a scale in fr4. */
extern int model_spec_draw_alpha(int, int, float);

/* manual: the two-byte prefix supplies scale 1, then enters the assembly body. */
int model_spec_draw_opaque(int object, int vertices)
{
    return model_spec_draw_alpha(object, vertices, 1.0f);
}
