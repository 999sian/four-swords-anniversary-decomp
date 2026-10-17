/* Screen3_Enter copies four byte sequence selectors and initializes four nodes.
 * Screen3_Update copies three pixel positions and shifts them left 12 for nodes.
 * Its final pair is already Q12 and feeds the signed transition interpolation.
 * Interior labels retain offsets +4/+12/+20/+28 through existing link aliases. */
typedef struct Screen3PixelPosition {
    int x, y;
} Screen3PixelPosition;
typedef struct Screen3FixedPosition {
    int xQ12, yQ12;
} Screen3FixedPosition;
typedef struct Screen3AnimationPositions {
    unsigned char sequenceIds[4];
    Screen3PixelPosition thirdNode;
    Screen3PixelPosition firstNode;
    Screen3PixelPosition secondNode;
    Screen3FixedPosition transitionEndpoint;
} Screen3AnimationPositions;
typedef char Screen3AnimationPositions_size_check[(sizeof(Screen3AnimationPositions)==36)?1:-1];

Screen3AnimationPositions data_020df1c4 = {
    { 9, 8, 11, 10 },
    { 232, 192 },
    { 128, 64 },
    { 128, 128 },
    { -1048576, 0 }
};
