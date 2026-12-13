/*
 * ps2_net.h - network menu and lobby layouts (src/game/net and the menus
 * that drive the modem/LAN screens).
 *
 * C89 / SHC 5.x safe, types only (externs stay in the .c files).
 *
 *   NetMenuTimers  net_menu_timers (0x0c30ef64): the network menus' state
 *                  bytes and the frame timer they count down; 20 local
 *                  views read it (timer/frame/ticks/countdown at +0x08).
 *   NetLobbyRoom   net_lobby_rooms[]: one lobby room entry, 0x86 bytes
 *                  (id, status, value and the room name).
 *
 * Keep each view's accessed signedness when adopting: the state bytes are
 * `signed char` in every view that compares them.
 */
#ifndef PS2_NET_H
#define PS2_NET_H

/* Network menu state, 10 bytes. */
typedef struct NetMenuTimers {
    signed char mode; /* +0x00 also: h.v, h.words, words */
    signed char sub; /* +0x01 kind */
    signed char page; /* +0x02 step */
    signed char field3; /* +0x03 flag3 */
    signed char field4; /* +0x04 flag4 */
    signed char field5; /* +0x05 flag5 */
    signed char hole[2]; /* +0x06 */
    short timer; /* +0x08 frame, frames, ticks, countdown */
} NetMenuTimers;

/* One lobby room entry, 0x86 bytes. */
typedef struct NetLobbyRoom {
    short id; /* +0x00 */
    signed char status; /* +0x02 flag, kind */
    char pad3;
    short value; /* +0x04 */
    char name[128]; /* +0x06 */
} NetLobbyRoom;

/*
 * 256-byte text buffer at 0x0c3098e3 with two users (Phase 4 union: each
 * role is a member, every unit names the one it uses). 256 bytes.
 */
typedef union NetTextBuffer {
    char dial_number
        [256]; /* +0x00 modem: copy of the user's dial string, then strcat into the dial command */
    signed char
        lobby_text[256]; /* +0x00 lobby: received text payload (cmd 103 type 3), NUL-terminated */
    unsigned char bytes[256]; /* +0x00 raw bytes (lobby name cursor) */
} NetTextBuffer;

/*
 * 256-byte lobby receive buffer at 0x0c30aa34: payload bytes read from the
 * socket one at a time (room list, profile record; a 68-byte profile record
 * is copied out of it by the save flow). 256 bytes.
 */
typedef union NetReceiveBuffer {
    unsigned char bytes[256]; /* +0x00 raw payload bytes */
    signed char payload[256]; /* +0x00 payload read as signed bytes */
    char text[256]; /* +0x00 payload read as text */
} NetReceiveBuffer;

#endif /* PS2_NET_H */
