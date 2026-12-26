#pragma once
struct Allocation { unsigned short start, end; };
struct Arena { unsigned short count; struct Allocation entries[1]; };
extern unsigned char data_0213cfa0[];
extern unsigned char data_0213a7a0[];
