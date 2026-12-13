/*
 * ps2_lobby.h - modem link, lobby and network menu layouts shared by
 * several units under src/game/net and src/game/menu (Phase 6).
 *
 * C89 / SHC 5.x safe, types only (externs stay in the .c files). The
 * older network types (NetMenuTimers, NetLobbyRoom, NetTextBuffer,
 * NetReceiveBuffer) are in include/ps2_net.h.
 *
 *   ModemSerialStatus  modem_serial_status (0x0c305434): the 12-byte
 *                      serial line configuration/status block read by
 *                      serial_line_read_config_status() and passed by
 *                      value to serial_line_apply_config(); +0x0a is also
 *                      named modem_serial_status7 (0x0c30543e).
 *   NetLobbyRoomView   data_0c309e0c[] = net_lobby_rooms + 2 (0x0c309e0a):
 *                      the room list read from each entry's status byte,
 *                      0x86 bytes per entry like NetLobbyRoom (ps2_net.h);
 *                      +0x00 = NetLobbyRoom.status, +0x02 = .value,
 *                      +0x04 = .name.
 *   MenuCurrencyPanel  *menu_currency_panel: the money transfer screen's
 *                      state (menu_currency_transfer_screen.c), 16 bytes;
 *                      game_c0140e0.c reads state and selection.
 *   NetLobbyRoundInfo  net_lobby_round_info: the round count exchanged
 *                      with the peer, sent and received a byte at a time.
 *
 * Signedness is part of the match: keep each byte's type as declared.
 */
#ifndef PS2_LOBBY_H
#define PS2_LOBBY_H

/* Serial line configuration/status, 12 bytes. */
typedef struct ModemSerialStatus {
    unsigned char b0; /* +0x00 */
    unsigned char b1; /* +0x01 */
    unsigned char b2; /* +0x02 */
    unsigned char b3; /* +0x03 */
    unsigned char b4; /* +0x04 */
    unsigned char b5; /* +0x05 */
    unsigned char b6; /* +0x06 */
    unsigned char b7; /* +0x07 */
    unsigned char b8; /* +0x08 */
    unsigned char b9; /* +0x09 */
    unsigned char b10; /* +0x0a link status (modem_serial_status7) */
    unsigned char b11; /* +0x0b */
} ModemSerialStatus;

/* Lobby room entry seen from its status byte, 0x86 bytes. */
typedef struct NetLobbyRoomView {
    signed char active; /* +0x00 also: enabled (NetLobbyRoom.status) */
    char pad1;
    short value; /* +0x02 */
    char name[130]; /* +0x04 */
} NetLobbyRoomView;

/* Cursor object of the money transfer screen (partial object view). */
typedef struct MenuCurrencyCursor {
    char pad0[3];
    signed char flag3; /* +0x03 */
    char pad4[23];
    signed char flag27; /* +0x1b */
    char pad28[6];
    short val34; /* +0x22 */
} MenuCurrencyCursor;

/* Money transfer screen state, 16 bytes. */
typedef struct MenuCurrencyPanel {
    unsigned char state; /* +0x00 */
    unsigned char selection; /* +0x01 also: choice */
    char pad2[2];
    signed char fade_timer; /* +0x04 */
    char pad5[3];
    MenuCurrencyCursor *cursor_object; /* +0x08 */
    int result; /* +0x0c */
} MenuCurrencyPanel;

/* Round count, 2 bytes, also read as its two bytes. */
typedef union NetLobbyRoundInfo {
    short rounds; /* +0x00 */
    signed char bytes[2]; /* +0x00 */
} NetLobbyRoundInfo;

#endif /* PS2_LOBBY_H */
