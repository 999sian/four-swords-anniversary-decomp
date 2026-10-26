#pragma once
struct A16bStatusBits { unsigned short unused:6; unsigned short ready:1; unsigned short upper:9; };
struct A16bSnapshot { unsigned short pad[4]; A16bStatusBits status; unsigned short command; };
struct A16bSharedPage { unsigned char pad[0xff8]; volatile unsigned int flags; };
struct A16bShared { unsigned char pad[0x3000]; A16bSharedPage page; };
static inline void A16bRequestInterrupt(volatile unsigned short* ime, A16bShared* shared)
{
    (void)*ime;
    *ime = 0;
    shared->page.flags |= 0x80;
    (void)*ime;
    *ime = 1;
}
static inline unsigned int A16bReadReady(volatile unsigned short* snapshot)
{
    return (unsigned int)snapshot[4] << 25;
}
