/* @unit 0c2b93c0-0c2b9560 @fill 0009:00 */
typedef unsigned int U32;
typedef struct { U32 word[4]; } KmStripHead;
typedef struct { float x, y, z; } KmPoint;
typedef struct {
    U32 control;
    KmPoint point[3];
    U32 reserved[3];
    U32 uv[3];
} KmBackgroundSource;
typedef struct {
    float x, y, z;
    U32 uv;
    U32 reserved;
    U32 base_color;
    U32 offset_color;
} KmBackgroundVertex;
typedef struct {
    U32 head[4];
    KmBackgroundVertex vertex[3];
} KmBackgroundPacket;

extern U32 km_background_packet[];
extern int kamui_pack_background_polygon(KmBackgroundPacket *packet);

void kamui_background_sprite_plane(KmStripHead *head, KmBackgroundSource *source1, KmBackgroundSource *source2, KmBackgroundSource *source3)
{
    KmBackgroundPacket packet;
    KmBackgroundSource *source[3];

    source[0] = source1;
    source[1] = source2;
    source[2] = source3;
    packet.head[0] = head->word[0];
    packet.head[1] = head->word[1];
    packet.head[2] = head->word[2];
    packet.head[3] = head->word[3];
    packet.vertex[0].x = source[0]->point[0].x;
    packet.vertex[0].y = source[0]->point[0].y;
    packet.vertex[0].z = source[0]->point[0].z;
    packet.vertex[0].base_color = km_background_packet[4];
    packet.vertex[0].offset_color = km_background_packet[5];
    packet.vertex[1].x = source[0]->point[1].x;
    packet.vertex[1].y = source[0]->point[1].y;
    packet.vertex[1].z = source[0]->point[1].z;
    packet.vertex[1].base_color = km_background_packet[4];
    packet.vertex[1].offset_color = km_background_packet[5];
    packet.vertex[2].x = source[0]->point[2].x;
    packet.vertex[2].y = source[0]->point[2].y;
    packet.vertex[2].z = source[0]->point[2].z;
    packet.vertex[2].base_color = km_background_packet[4];
    packet.vertex[2].offset_color = km_background_packet[5];
    kamui_pack_background_polygon(&packet);
}

void kamui_background_sprite_uv_plane(KmStripHead *head, KmBackgroundSource *source1, KmBackgroundSource *source2, KmBackgroundSource *source3)
{
    KmBackgroundPacket packet;
    KmBackgroundSource *source[3];

    source[0] = source1;
    source[1] = source2;
    source[2] = source3;
    packet.head[0] = head->word[0];
    packet.head[1] = head->word[1];
    packet.head[2] = head->word[2];
    packet.head[3] = head->word[3];
    packet.vertex[0].x = source[0]->point[0].x;
    packet.vertex[0].y = source[0]->point[0].y;
    packet.vertex[0].z = source[0]->point[0].z;
    packet.vertex[0].uv = source[0]->uv[0];
    packet.vertex[0].base_color = km_background_packet[4];
    packet.vertex[0].offset_color = km_background_packet[5];
    packet.vertex[1].x = source[0]->point[1].x;
    packet.vertex[1].y = source[0]->point[1].y;
    packet.vertex[1].z = source[0]->point[1].z;
    packet.vertex[1].uv = source[0]->uv[1];
    packet.vertex[1].base_color = km_background_packet[4];
    packet.vertex[1].offset_color = km_background_packet[5];
    packet.vertex[2].x = source[0]->point[2].x;
    packet.vertex[2].y = source[0]->point[2].y;
    packet.vertex[2].z = source[0]->point[2].z;
    packet.vertex[2].uv = source[0]->uv[2];
    packet.vertex[2].base_color = km_background_packet[4];
    packet.vertex[2].offset_color = km_background_packet[5];
    kamui_pack_background_polygon(&packet);
}

int kamui_background_type_unsupported(void)
{
    return 0x78;
}
