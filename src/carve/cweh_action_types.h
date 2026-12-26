#ifndef CWEH_ACTION_TYPES_H
#define CWEH_ACTION_TYPES_H

// An action of a C++ exception table: a byte with the type (and flags), then its operands as varints.
// The cleanup dispatcher uses the callback and operand types from cweh_actions.h.
enum CwehActionType {
    CWEH_END_OF_LIST          = 0,
    CWEH_BRANCH               = 1,    // go on at an offset from this action
    CWEH_DESTROY_LOCAL        = 2,
    CWEH_DESTROY_LOCAL_COND   = 3,
    CWEH_DESTROY_LOCAL_PTR    = 4,
    CWEH_DESTROY_LOCAL_ARRAY  = 5,
    CWEH_DESTROY_BASE         = 6,
    CWEH_DESTROY_MEMBER       = 7,
    CWEH_DESTROY_MEMBER_COND  = 8,
    CWEH_DESTROY_MEMBER_ARRAY = 9,
    CWEH_DELETE_PTR           = 10,
    CWEH_DELETE_PTR_COND      = 11,
    CWEH_CATCH                = 12,
    CWEH_ACTIVE_CATCH         = 13,   // inside a catch block
    CWEH_TERMINATE            = 14,
    CWEH_SPECIFICATION        = 15,   // the types a function may throw
    CWEH_DESTROY_VLA          = 16,
    CWEH_DESTROY_MEMBER_PAIR  = 17,
    CWEH_DESTROY_SIZED_ARRAY  = 18,
    CWEH_DESTROY_PARTIAL_ARRAY = 19
};

enum {
    CWEH_TYPE_MASK  = 0x1f,
    CWEH_LAST       = 0x80,           // flag: the frame has no more actions
    CWEH_NO_ACTION  = 0xff,           // returned when there is no frame left, or the type is bad
    CWEH_CODE_ADDR  = 4               // bytes of the callback address after the operands
};

#define __cweh_ReadSignedVarInt            func_0200b1c8
#define __cweh_ReadUnsignedVarInt          func_0200b24c
#define __cweh_FindFunctionExceptionInfo   func_0200b334
#define __cweh_RestoreCalleeSavedRegs      func_0200c93c
#define __cweh_ParseFrameHeader            func_0200c998
#define __cweh_CurrentActionType           func_0200b43c
#define __cweh_NextAction                  func_0200b458
#define __cweh_IsTypeInList                func_0200c09c   // (thrown type, specification)
#define __cweh_EnterUnexpectedHandler      func_0200c11c
#define __cweh_Terminate                   func_0200c55c
#define __cweh_TypeMatches                 func_0200c594   // (thrown type, caught type, out: offset of the base class)

#endif
