#ifndef MSL_STDIO_H
#define MSL_STDIO_H

/* MSL C stdio types, layout recovered from ARM9 code (sizeof(FILE) == 0x4c).
   Bit-fields are allocated LSB-first by mwccarm. Owner: libc slice A. */

typedef unsigned int size_t;
typedef unsigned short wchar_t;
#ifndef NULL
#define NULL 0
#endif
#define EOF (-1)

/* open_mode */
enum { __must_exist, __create_if_necessary, __create_or_truncate };
/* io_mode (bit mask: 1 read, 2 write, 3 read/write, 4 append) */
enum { __read_only = 1, __write_only = 2, __read_write = 3, __append = 4 };
/* buffer_mode */
enum { _IONBF, _IOLBF, _IOFBF }; /* 0,1,2: verified from __fwrite */
/* file_kind */
enum { __closed_file, __disk_file, __console_file, __unavailable_file };
/* orientation */
enum { __unoriented, __char_oriented, __wide_oriented };
/* io_state */
enum { __neutral, __writing, __reading, __rereading };

typedef unsigned int __file_handle;
typedef unsigned int fpos_t;

typedef struct {
    unsigned int open_mode : 2;   /* bits 0-1 */
    unsigned int io_mode : 3;     /* bits 2-4 */
    unsigned int buffer_mode : 2; /* bits 5-6 */
    unsigned int file_kind : 3;   /* bits 7-9 */
    unsigned int file_orientation : 2; /* bits 10-11 */
    unsigned int binary_io : 1;   /* bit 12 */
} __file_modes;

typedef struct {
    unsigned int io_state : 3;    /* bits 0-2 */
    unsigned int free_buffer : 1; /* bit 3 */
    unsigned char eof;            /* +4 (FILE+0xc) */
    unsigned char error;          /* +5 (FILE+0xd) */
} __file_state;

typedef int (*__pos_proc)(__file_handle file, fpos_t* position, int mode, void* ref_con);
typedef int (*__io_proc)(__file_handle file, unsigned char* buff, size_t* count, void* ref_con);
typedef int (*__close_proc)(__file_handle file);

typedef struct _FILE {
    __file_handle handle;         /* 0x00 */
    __file_modes mode;            /* 0x04 */
    __file_state state;           /* 0x08 */
    unsigned char is_dynamically_allocated; /* 0x10 (0x10-0x17 layout NOT verified) */
    unsigned char char_buffer;    /* 0x11 */
    unsigned char char_buffer_overflow; /* 0x12 */
    unsigned char ungetc_area[5]; /* 0x13-0x17 */
    fpos_t position;              /* 0x18 */
    unsigned char* buffer;        /* 0x1c */
    size_t buffer_size;    /* 0x20 */
    unsigned char* buffer_ptr;    /* 0x24 */
    size_t buffer_len;     /* 0x28 */
    size_t buffer_alignment; /* 0x2c (mask) */
    size_t saved_buffer_len; /* 0x30 */
    size_t buffer_pos;     /* 0x34 */
    __pos_proc position_proc;     /* 0x38 */
    __io_proc read_proc;          /* 0x3c */
    __io_proc write_proc;         /* 0x40 */
    __close_proc close_proc;      /* 0x44 */
    void* ref_con;                /* 0x48 */
} FILE;

/* stdin/stdout/stderr = 3 consecutive FILEs at 0x020df5dc */
extern FILE __files[3];
#define stdin  (&__files[0])
#define stdout (&__files[1])
#define stderr (&__files[2])

int fwide(FILE* file, int mode);          /* 0x020083d0 */
int fflush(FILE* file);                   /* 0x02005a38 */
void __prep_buffer(FILE* file);           /* 0x020056ec */
int __flush_buffer(FILE* file, size_t* bytes_flushed); /* 0x02005714 */
void* memchr(const void* s, int c, size_t n);   /* 0x02005df4 */
void* __memrchr(const void* s, int c, size_t n); /* 0x02005e20 */
void* memcpy(void* d, const void* s, size_t n); /* 0x02005dc0 */
void* memset(void* d, int c, size_t n);   /* 0x02005de0 */
int memcmp(const void* a, const void* b, size_t n); /* 0x02005e4c */

/* Bounded output buffer handed to the printf engines as their `ref`.  The layout is
   fixed by the two put-callbacks (0x02007f14 narrow, 0x0200a2e4 wide): +0 buffer,
   +4 capacity in elements, +8 elements written. */
typedef struct {
    void* buf;    /* 0x00 */
    size_t cap;   /* 0x04 */
    size_t len;   /* 0x08 */
} __mem_state;

int __flush_all(void);                    /* 0x0200563c */

#endif
