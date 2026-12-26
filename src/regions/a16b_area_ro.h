#pragma once
#include "a16b_proto.h"

// The MultiSio work area again, declared const: mwccarm then keeps its accesses apart from those made
// through numeric register addresses, and may order them freely.
namespace multisio_ro {
extern "C" const unsigned char data_0216fb38[];
extern "C" const unsigned short data_02171e3c[];
}
#define SIO_AREA_FIELD(type, member) (*(type*)&multisio_ro::data_0216fb38[offsetof(MultiSioArea, member)])
// The same area as plain bytes: its accesses keep their order with those through numeric addresses.
namespace multisio_bytes {
extern "C" unsigned char data_0216fb38[];
}
#define SIO_AREA_BYTES(type, member) (*(type*)&multisio_bytes::data_0216fb38[offsetof(MultiSioArea, member)])
// The serial registers' RAM copy as a struct; the address of a member is a constant of its own.
struct SioRegsCopy {
    unsigned short recv[4];
    unsigned short cnt;
    unsigned short send;
};
namespace sio_copy {
extern "C" SioRegsCopy data_02171e3c;
}
#define SIO_COPY(member) (*(volatile unsigned short*)&sio_copy::data_02171e3c.member)
#define SIO_REG(index) (*(unsigned short*)&multisio_ro::data_02171e3c[index])
#ifndef offsetof
#define offsetof(type, member) ((unsigned int)&((type*)0)->member)
#endif
