/* func_020a2634 guards the UTF16 opcode below 20 before this lookup.
 * func_020a2978 decodes these operand shapes; the codes are not counts. */
enum MessageOperandKind {
    MESSAGE_NO_OPERAND = 0,
    MESSAGE_SCALAR_U16 = 1,
    MESSAGE_TEXT_CURSOR = 2,
    MESSAGE_SCALAR_AND_TWO_TEXT_CURSORS = 3
};

unsigned int data_020de674[20] = {
    MESSAGE_NO_OPERAND,                  /* opcode 0 */
    MESSAGE_NO_OPERAND,                  /* opcode 1 */
    MESSAGE_SCALAR_U16,                  /* opcode 2 */
    MESSAGE_SCALAR_U16,                  /* opcode 3 */
    MESSAGE_NO_OPERAND,                  /* opcode 4 */
    MESSAGE_SCALAR_U16,                  /* opcode 5 */
    MESSAGE_NO_OPERAND,                  /* opcode 6 */
    MESSAGE_SCALAR_U16,                  /* opcode 7 */
    MESSAGE_SCALAR_U16,                  /* opcode 8 */
    MESSAGE_SCALAR_U16,                  /* opcode 9 */
    MESSAGE_SCALAR_U16,                  /* opcode 10 */
    MESSAGE_SCALAR_U16,                  /* opcode 11 */
    MESSAGE_SCALAR_U16,                  /* opcode 12 */
    MESSAGE_SCALAR_AND_TWO_TEXT_CURSORS,  /* opcode 13 */
    MESSAGE_NO_OPERAND,                  /* opcode 14 */
    MESSAGE_NO_OPERAND,                  /* opcode 15 */
    MESSAGE_SCALAR_U16,                  /* opcode 16 */
    MESSAGE_SCALAR_U16,                  /* opcode 17 */
    MESSAGE_TEXT_CURSOR,                 /* opcode 18 */
    MESSAGE_NO_OPERAND                   /* opcode 19 */
};
