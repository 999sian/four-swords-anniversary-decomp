/* Original FSi_TranslateCommand selects this table only on fallback status 0x101.
 * Its unsigned command < 13 guard bounds every pointer load; r0 carries the
 * original file pointer and the handler's r0 result is used as a 32-bit status.
 * The final five command slots intentionally share the zero-result handler.
 * FSFile stays opaque: this table introduces no file-layout fields. */
typedef struct FSFile FSFile;
typedef int (*FSCommandHandler)(FSFile*);

extern int FSi_ReadFileCommand(FSFile*);
extern int FSi_WriteFileCommand(FSFile*);
extern int FSi_SeekDirCommand(FSFile*);
extern int FSi_ReadDirCommand(FSFile*);
extern int FSi_FindPathCommand(FSFile*);
extern int FSi_GetPathCommand(FSFile*);
extern int FSi_OpenFileFastCommand(FSFile*);
extern int FSi_OpenFileDirectCommand(FSFile*);
extern int FSi_CloseFileCommand(FSFile*);

FSCommandHandler data_020c90c8[13] = {
    FSi_ReadFileCommand, FSi_WriteFileCommand,
    FSi_SeekDirCommand, FSi_ReadDirCommand,
    FSi_FindPathCommand, FSi_GetPathCommand,
    FSi_OpenFileFastCommand, FSi_OpenFileDirectCommand,
    FSi_CloseFileCommand, FSi_CloseFileCommand,
    FSi_CloseFileCommand, FSi_CloseFileCommand, FSi_CloseFileCommand
};
