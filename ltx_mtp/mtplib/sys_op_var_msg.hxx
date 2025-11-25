//
// Copyright (C) Trillium A Division of LTX 1995 ALL RIGHTS RESERVED
//
// Author: Ravi
// Module: System and Operator Variables
// Created: Apr 06, 1998
// Description:
//	This class maintains a table of System and Operator Variables which
//	which are synchronized with the ones in Cadence.
//

#ifndef SYS_OP_VAR_MSG_HXX
#define SYS_OP_VAR_MSG_HXX

#include <stdarg.h>
#include "include/ltx_std.hxx"
#include "include/symbol_defs.h"
#include "include/tp.h"
#include "include/cmds.h"	 
#include "include/ipc.hxx"
#include "include/sock_ipc.hxx"
#include "include/ipc_msg.hxx"	 


#define EVX_SYNC_TABLE_CADENCE (MTP_CMDS + 0x042 + NO_REPLY_NEEDED)
#define EVX_SYNC_TABLE_EV (MTP_CMDS + 0x046 + NO_REPLY_NEEDED)


#define SYS_OP_VAR_MAX_SIZE 66
#define SYS_OP_VAR_NAME_SIZE 34

typedef VOID (*PrintFun)(const char *format ...);

typedef struct sysOpVarMsgStruct_
{
    LWORD ID;
    LWORD Size;
    BYTE  *Data;
} sysOpVarMsgStruct;

typedef struct sysOpTabMsgStruct_
{
    char Name[SYS_OP_VAR_NAME_SIZE];
    LWORD envID;
    LWORD cadID;
    LWORD Type;
    LWORD Size;
} sysOpTabMsgStruct;


#endif
