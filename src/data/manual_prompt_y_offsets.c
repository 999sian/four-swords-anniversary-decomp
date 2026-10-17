/* func_020c83dc adds the selected value to the middle prompt sprite's Y.
 * Original initialization resets its counter to zero. Each call selects
 * counter / 15, then stores (counter + 1) % 30: two fifteen-call phases. */
unsigned int data_020df200[2] = { 19, 21 };
