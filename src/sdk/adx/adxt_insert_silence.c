/* @unit 0c2b4c44-0c2b4d44 -goptimize */
typedef struct { void *data; int size; } Chunk;
typedef struct {
    void *pad[6];
    void (*get)(void *, int, int, Chunk *);
    void (*unget)(void *, int, Chunk *);
    void (*put)(void *, int, Chunk *);
} SjOps;

extern void *memset(void *dest, int value, unsigned int size);
extern void SJ_SplitChunk(Chunk *source, int size, Chunk *head, Chunk *tail);

int adxt_insert_silence(void *player, int channels, int samples)
{
    void *sj = *(void **)((char *)player + 20);
    Chunk chunk, rest;
    int quot = samples / 32;
    int frame = channels * 18;
    int wanted = quot * frame;
    int bytes;
    int total = 0;

    (*(SjOps **)sj)->get(sj, 0, wanted, &chunk);
    bytes = (chunk.size / frame) * frame;
    memset(chunk.data, 0, bytes);
    SJ_SplitChunk(&chunk, bytes, &chunk, &rest);
    (*(SjOps **)sj)->put(sj, 1, &chunk);
    (*(SjOps **)sj)->unget(sj, 0, &rest);
    wanted -= bytes;
    total += bytes;
    (*(SjOps **)sj)->get(sj, 0, wanted, &chunk);
    bytes = (chunk.size / frame) * frame;
    memset(chunk.data, 0, bytes);
    SJ_SplitChunk(&chunk, bytes, &chunk, &rest);
    (*(SjOps **)sj)->put(sj, 1, &chunk);
    (*(SjOps **)sj)->unget(sj, 0, &rest);
    total += bytes;
    return (total / frame) * 32;
}
