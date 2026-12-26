#ifndef G_02045B74_BLOCK_LISTS_H
#define G_02045B74_BLOCK_LISTS_H
// Names for the small-block placement lists used by the room setup hooks in g_02045b74.cpp.
// Each list is (x, y) tile-coordinate pairs terminated by 0xff (y | 0x80 = upper map layer);
// BlitTileList places a small block (tile 0x136) at each entry relative to the room's origin.

#define BlitTileList                  _Z12BlitTileListPhj

// Five single-block spots along row y = 8, spaced two tiles apart (room 0x0e, data_020f9e68):
// Key_Feedback_02046dd0 places blocks on three of them.
#define gRowBlockSpot0                data_020f9c7c       // (27, 8) = (0x1b, 8)
#define gRowBlockSpot1                data_020f9c85       // (29, 8) = (0x1d, 8)
#define gRowBlockSpot2                data_020f9c82       // (31, 8) = (0x1f, 8)
#define gRowBlockSpot3                data_020f9c88       // (33, 8) = (0x21, 8)
#define gRowBlockSpot4                data_020f9c7f       // (35, 8) = (0x23, 8)

#define RoomSetup_PlaceThreeRowBlocks Key_Feedback_02046dd0

// Single-block spots, named by their (x, y) in hex, that Key_Feedback_02046b48 chooses from.
#define gBlockSpot_19_2f              data_020d4408
#define gBlockSpot_1d_2f              data_020d4405
#define gBlockSpot_16_30              data_020d43f0
#define gBlockSpot_16_34              data_020d43ed
#define gBlockSpot_1b_32              data_020d43e4
#define gBlockSpot_1d_31              data_020d4414
#define gBlockSpot_1a_3b              data_020d43ea
#define gBlockSpot_1a_3b_again        data_020d4402       // the same spot: this choice makes no difference
#define gBlockSpot_19_35              data_020d43f6
#define gBlockSpot_1d_35              data_020d43f3
#define gBlockSpot_15_37              data_020d4411
#define gBlockSpot_19_37              data_020d440e
#define gBlockSpot_1b_39              data_020d43e7
#define gBlockSpot_09_05              data_020d43ff
#define gBlockSpot_0b_05              data_020d440b
#define gBlockSpot_0d_05              data_020d43fc
#define gBlockSpot_0f_05              data_020d43f9

#define RoomSetup_PlaceSevenBlocks    Key_Feedback_02046b48

#endif
