/* @unit 0c18e064-0c18e146 @fill 00 */
typedef struct {
    int state;
    int token;
    int payload;
    char rest[1548 - 12];
} RingSlot;

typedef struct {
    int unused;
    int producer;
    int consumer;
    RingSlot slot[4];
} Queue;

void request_ring_init(Queue *p)
{
    int i;

    p->producer = 0;
    p->consumer = 0;
    for (i = 0; i < 4; i++) {
        RingSlot *s = &p->slot[i];
        s->state = 0;
        s->token = -1;
        s->payload = 0;
    }
}

void request_ring_push(Queue *p, int payload, int token)
{
    int i = p->producer & 3;

    p->slot[i].state = 1;
    p->slot[i].token = token;
    p->slot[i].payload = payload;
    p->producer++;
}

void request_ring_pop(Queue *p)
{
    int i = p->consumer & 3;

    p->slot[i].state = 0;
    p->slot[i].token = -1;
    p->slot[i].payload = 0;
    p->consumer++;
}

int request_ring_has_space(Queue *p)
{
    if ((p->consumer & 3) == ((p->producer + 1) & 3)) return 0;
    return 1;
}

int request_ring_is_empty(Queue *p)
{
    if ((p->consumer & 3) == (p->producer & 3)) return 1;
    return 0;
}

void *request_ring_producer_slot(Queue *p)
{
    return &p->slot[p->producer & 3];
}

void *request_ring_consumer_slot(Queue *p)
{
    return &p->slot[p->consumer & 3];
}
