/* @unit 0c2b82e0-0c2b8420 @fill 00:0009 @poolalign 32 */
typedef unsigned int U32;
#define CHANNEL(v) (((U32)((v) * 255.0f)) & 255u)
#define ARGB(a, r, g, b) ((CHANNEL(a) << 24) | (CHANNEL(r) << 16) | (CHANNEL(g) << 8) | CHANNEL(b))
typedef struct { char reserved[112]; float a0, r0, g0, b0; float a1, r1, g1, b1; U32 words[4]; } KamuiBackground;
extern U32 km_background_packet[];

/* Kamui: copy the background polygon words and pack its two ARGB colours into the background packet. */
int kmSetBackGroundRenderState(KamuiBackground *state)
{
    km_background_packet[0] = state->words[0];
    km_background_packet[1] = state->words[1];
    km_background_packet[2] = state->words[2];
    km_background_packet[3] = state->words[3];
    km_background_packet[4] = ARGB(state->a0, state->r0, state->g0, state->b0);
    km_background_packet[5] = ARGB(state->a1, state->r1, state->g1, state->b1);
    return 0;
}
