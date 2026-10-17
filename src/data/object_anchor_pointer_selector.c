/* Original Obj_st22 selects one of 16 record pointers using the low
 * two bits of object bytes +0x2a and +0x29, then stores it at the
 * related object's +0x48. Target-record payloads receive no byte credit.
 */
extern unsigned char data_020d2e7c[];
extern unsigned char data_020d2e14[];
extern unsigned char data_020d2e8c[];
extern unsigned char data_020d2e84[];
extern unsigned char data_020d2e44[];
extern unsigned char data_020d2e6c[];
extern unsigned char data_020d2e54[];
extern unsigned char data_020d2e5c[];
extern unsigned char data_020d2e1c[];
extern unsigned char data_020d2e74[];
extern unsigned char data_020d2e24[];
extern unsigned char data_020d2e94[];
extern unsigned char data_020d2e4c[];
extern unsigned char data_020d2e34[];
extern unsigned char data_020d2e2c[];
extern unsigned char data_020d2e04[];

void *data_020d310c[16] = {
    data_020d2e7c,
    data_020d2e14,
    data_020d2e8c,
    data_020d2e84,
    data_020d2e44,
    data_020d2e6c,
    data_020d2e54,
    data_020d2e5c,
    data_020d2e1c,
    data_020d2e74,
    data_020d2e24,
    data_020d2e94,
    data_020d2e4c,
    data_020d2e34,
    data_020d2e2c,
    data_020d2e04,
};
