/* Ent_Update decrements the byte timer, masks it with3 and reads a signed
 * byte to add to the signed Y-coordinate halfword at entity+0x36. The mask
 * proves all four phases independently of the timer producer. */
enum { Y_STEP_DECREASE = -1, Y_STEP_INCREASE = 1 };
signed char data_020cfd50[4] = {
    Y_STEP_DECREASE, Y_STEP_INCREASE, Y_STEP_INCREASE, Y_STEP_DECREASE
};
