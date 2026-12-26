#pragma once
// Views of an FSFile while the ROM file system runs a directory command on it (NitroSDK fs_command).

enum {
    FS_COMMAND_SEEKDIR = 2,
    FS_COMMAND_READDIR = 3
};

enum {
    FS_RESULT_SUCCESS = 0,
    FS_RESULT_INVALID_PARAMETER = 6,
    FS_RESULT_NO_ENTRY = 11
};

enum { FS_FILE_NAME_MAX = 127 };

// A place in a directory's list of entries
typedef union FSDirPos {
    struct {
        void*          arc;
        unsigned short own_id;  // the directory, 0 = the root
        unsigned short index;   // id of the next file
        unsigned int   pos;     // of the next entry in the file name table, 0 = the first
    };
    unsigned int words[3];      // the game copies it as whole words
} FSDirPos;

typedef union FSFileID {
    struct {
        void*        arc;
        unsigned int file_id;
    };
    unsigned int words[2];      // copied as whole words too
} FSFileID;

// What FS_COMMAND_READDIR fills in
typedef struct FSDirEntry {
    union { FSFileID file_id; FSDirPos dir_id; };
    unsigned int is_directory;
    unsigned int name_len;
    char         name[FS_FILE_NAME_MAX + 1];
} FSDirEntry;

typedef struct FSDirCommand {
    unsigned char pad00[0x20];
    FSDirPos     current;           // +0x20  the open directory
    unsigned int parent;            // +0x2c  its parent's id
    union {                         // +0x30  the command's arguments
        struct { FSDirPos pos; } seekdir;
        struct { FSDirEntry* entry; unsigned int skip_name; } readdir;
    };
    // +0x3c  FSi_FindPathCommand's arguments: after the others, which it uses itself
    const char* find_path;
    int         find_directory;     // look for a directory, not a file
    union { FSFileID* file; FSDirPos* dir; } find_result;
} FSDirCommand;

// Opens directory `id` of the file's archive.
#define FSi_SeekDirDirect ((int (*)(FSFile*, unsigned int))func_0201112c)
