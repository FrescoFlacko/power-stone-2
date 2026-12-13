/* @unit 0c18c9ac-0c18c9f8 @fill 00 */
#include "ps2_types.h"
extern char thread_context_tag[];
typedef struct {
    char tag[4];
    u32 saved_registers[15];
    u32 stack_pointer;
    u32 resume_address;
    u32 status;
    u32 saved_link;
} Context;

extern void *memset(void *, int, unsigned int);
extern void *memcpy(void *, const void *, unsigned int);

void thread_context_initialize(Context *context, u32 resume, u32 stack)
{
    memset(context, 0, sizeof(*context));
    memcpy(context, (const void *)thread_context_tag, sizeof(context->tag));
    context->stack_pointer = stack;
    context->resume_address = resume;
    context->status = 0x600000f0;
}
