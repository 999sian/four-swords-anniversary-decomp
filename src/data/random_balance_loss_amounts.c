/* func_0207e220 samples Rand32() & 7, so all eight byte slots belong
 * to this lookup. The selected amount is passed to func_020503d0;
 * that routine checks the player's balance, selects an amount-specific
 * spawned effect, then passes the negative amount to Msg_ShakeHp.
 * Msg_ShakeHp applies the signed delta to the per-player balance.
 * Repeated values preserve the original selector multiplicities. */
#define gRandomBalanceLossAmounts data_02117ba0
unsigned char gRandomBalanceLossAmounts[8] = { 5, 5, 20, 50, 20, 5, 1, 5 };
