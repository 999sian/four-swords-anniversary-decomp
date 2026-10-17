/* The original func_02059694 loop consumes exactly twelve XY records.
 * Both fields use LDRH, are added to unsigned origin-coordinate halfwords,
 * and contribute to the original shift/OR cell-index calculation.
 * The origin selector and origin-record storage remain outside this table. */
typedef struct ActorCellCoordinateOffset {
    unsigned short x;
    unsigned short y;
} ActorCellCoordinateOffset;
typedef char ActorCellCoordinateOffsetIs4Bytes[
    sizeof(ActorCellCoordinateOffset) == 4 ? 1 : -1];
typedef char ActorCellCoordinateFieldIs2Bytes[
    sizeof(unsigned short) == 2 ? 1 : -1];

ActorCellCoordinateOffset data_020d8918[12] = {
    {88, 104}, {88, 152}, {136, 104}, {136, 152},
    {184, 104}, {184, 152}, {248, 104}, {248, 152},
    {296, 104}, {296, 152}, {344, 104}, {344, 152}
};
