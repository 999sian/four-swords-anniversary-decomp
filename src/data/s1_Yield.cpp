// rom: 0x0208ca28 taskYield
extern "C" void OS_YieldThread();   // 0x02017b84
extern "C" void taskYield() { OS_YieldThread(); }
