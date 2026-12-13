/* @unit 0c0d00e4-0c0d0238 @fill 00 -extra=a=400 */
typedef struct Slot {
    unsigned char active;
    signed char kind;
    short value_pad;
    int object;
    short value;
    short tail;
} Slot;

typedef struct Stage {
    char pad0[0x5a0];
    int kinds[30];
    int count;
    int limit;
    char pad1[2];
    signed char queued;
    unsigned char queue[9];
    Slot slots[16];
} Stage;

typedef struct Actor {
    char pad[36];
    short value;
    char mid[0x423 - 38];
    signed char slot;
} Actor;

extern Stage stage_control;
extern int stage_slot_queue_overflow_count;
extern Slot stage_control_item_slots[];

void stage_slot_assign_actor(Actor *object, int index)
{
    Slot *slot = &stage_control.slots[index];
    slot->active = 1;
    slot->kind = stage_control.kinds[stage_control.count];
    slot->object = (int)object;
    slot->value = object->value;
}

void stage_slot_release_and_rotate_kind(int holder, int index)
{
    Slot *slot = &stage_control.slots[index];
    int i;
    for (i = 0; i < stage_control.count; i++) {
        if (stage_control.kinds[i] == slot->kind) {
            int removed;
            int j;
            stage_control.count--;
            removed = stage_control.kinds[stage_control.count];
            stage_control.kinds[stage_control.count] = stage_control.kinds[i];
            stage_control.kinds[i] = removed;
            removed = stage_control.kinds[stage_control.count];
            for (j = stage_control.count; j < stage_control.limit - 1; j++)
                stage_control.kinds[j] = stage_control.kinds[j + 1];
            stage_control.kinds[stage_control.limit - 1] = removed;
            break;
        }
    }
    slot->active = 0;
    slot->kind = -1;
    slot->object = 0;
    slot->value = 0;
}

void stage_slot_transfer_actor(Actor *src, Actor *dst)
{
    if (src->slot != -1) {
        signed char id = src->slot;
        Slot *slot = &stage_control_item_slots[id];
        slot->active = 1;
        slot->object = (int)dst;
        slot->value = dst->value;
        dst->slot = src->slot;
        src->slot = -1;
    } else {
        dst->slot = -1;
    }
}

void stage_slot_enqueue_pending_value(int value)
{
    signed char n = stage_control.queued;
    if (n == 7) {
        stage_slot_queue_overflow_count = stage_slot_queue_overflow_count + 1;
    } else {
        stage_control.queue[n] = value;
        stage_control.queued++;
    }
}
