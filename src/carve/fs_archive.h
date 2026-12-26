#ifndef FS_ARCHIVE_H
#define FS_ARCHIVE_H

// NitroSDK / TWLSDK file system archive queue flags, command codes, and result codes
// (used by src/carve/g_0200ee64.cpp).

// Bit flags of FSArchive::state.
enum FSArchiveFlag {
    FS_ARCHIVE_FLAG_REGISTER   = 0x01,  // registered in the global archive list
    FS_ARCHIVE_FLAG_LOADED     = 0x02,  // mounted / loaded
    FS_ARCHIVE_FLAG_SUSPEND    = 0x08,  // suspended; no queued commands may start
    FS_ARCHIVE_FLAG_RUNNING    = 0x10,  // activated; archive is executing queued commands
    FS_ARCHIVE_FLAG_CANCELING  = 0x20,  // one or more queued commands were marked for cancel
    FS_ARCHIVE_FLAG_SUSPENDING = 0x40,  // suspend requested; waiting for active command to finish
    FS_ARCHIVE_FLAG_UNLOADING  = 0x80   // unloading; reject new commands as canceled
};

// Bit flags of FSFile::stat.
enum FSFileStatus {
    FS_FILE_STATUS_BUSY      = 0x01,  // command is queued or executing
    FS_FILE_STATUS_CANCEL    = 0x02,  // cancellation requested
    FS_FILE_STATUS_SYNC      = 0x04,  // caller is waiting synchronously on the command
    FS_FILE_STATUS_OPERATING = 0x40   // command is currently executing
};

// Command indices into FSArchive::dev_procs.
enum FSArchiveCommand {
    FS_COMMAND_ACTIVATE = 9,
    FS_COMMAND_IDLE     = 10,
    FS_COMMAND_SUSPEND  = 11,
    FS_COMMAND_RESUME   = 12,
    FS_COMMAND_MOUNT    = 17,
    FS_COMMAND_UNMOUNT  = 18
};

// Result codes returned by FS commands and stored in FSFile::error / FSArchive::result.
enum FSArchiveResult {
    FS_RESULT_SUCCESS           = 0,
    FS_RESULT_BUSY              = 2,
    FS_RESULT_CANCELED          = 3,
    FS_RESULT_UNSUPPORTED       = 4,
    FS_RESULT_ERROR             = 5,
    FS_RESULT_INVALID_PARAMETER = 6,
    FS_RESULT_PROC_ASYNC        = 0x100
};

// NitroSDK names for functions whose identifiers are already declared elsewhere in the tree.
#define OS_DisableInterrupts       func_02019704
#define OS_RestoreInterrupts       R1h_EnableIrq
#define FSi_ReleaseCommand         func_0200ef6c
#define FSi_InvokeArchiveInterface func_0200f068

#endif
