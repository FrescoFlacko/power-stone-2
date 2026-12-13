/* @unit 0c2e3040-0c2e31d4 @fill 0009 -extra=a=800 */

typedef struct { unsigned short flags; char reserved[74]; } VqEntry;
typedef struct {
    char pad00[12];
    unsigned int vq_count;
    char pad10[56];
    VqEntry *vq_entries;
} TextureWork;
extern TextureWork kmytex_fb_work;

typedef unsigned int U32;
typedef struct {
    U32 block_bytes, block_count, used, spare, groups;
} VqProfile;

int kmytex_GetSmallVQprofile(VqProfile *profile, int kind);

int kmytex_GetSmallVQprofile(VqProfile *profile, int kind)
{
    U32 base_count=128, maximum_groups=2048; register U32 block_size=4096;
    switch (kind) {
    case 1: profile->block_bytes=block_size; profile->block_count=base_count; profile->used=32; profile->spare=3984; break;
    case 2: profile->block_bytes=8192; profile->block_count=base_count; profile->used=32; profile->spare=4000; break;
    case 3: profile->block_bytes=12288; profile->block_count=base_count; profile->used=64; profile->spare=4032; break;
    case 4: profile->block_bytes=16384; profile->block_count=base_count; profile->used=96; profile->spare=4064; break;
    case 5: profile->block_bytes=20480; profile->block_count=256; profile->used=256; *(U32 *)((char *)profile + 12)=block_size; break;
    case 6: profile->block_bytes=24576; profile->block_count=512; profile->used=352; profile->spare=3936; break;
    case 7: profile->block_bytes=28672; profile->block_count=1024; profile->used=1024; profile->spare=block_size; break;
    case 8:
        profile->block_bytes=32768;
        profile->block_count=maximum_groups;
        profile->used=1376;
        profile->spare=3424;
        goto profile_ready;
    default: return 0;
    profile_ready:
        break;
    }
    profile->groups = maximum_groups / profile->block_count;
    return 1;
}

void kmytex_VQFreeEntry(VqEntry *entry)
{
    unsigned int mask=0xfffe, i;
    unsigned int stride=sizeof(VqEntry);
    if ((i=0) < kmytex_fb_work.vq_count) do {
        if ((VqEntry *)((char *)kmytex_fb_work.vq_entries + i * stride) == entry)
            ((VqEntry *)((char *)kmytex_fb_work.vq_entries+i*stride))->flags &= mask;
        i++;
    } while (i < kmytex_fb_work.vq_count);
}
