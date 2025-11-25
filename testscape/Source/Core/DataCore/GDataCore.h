//
// Copyright (c) 2000 StepTech Inc.
// All Rights Reserved
//
//---------------------------------------------------------------------------
// Class that holds the the DLL specific - globle datacore stuff.
//---------------------------------------------------------------------------

#ifndef GDataCore_H
#define GDataCore_H

#include "CoreEntry.h"

#define  DATACORE_VERSION 0x00010000    // File version common to all objects.
                                        // Lower 16 bits used internally by objects.
#define MESSAGE_SOCKET_PORT 1234
#define DATALOG_SOCKET_PORT 1235

#define MAXSOFTBINS 32
#define MAX_TEST_SITES 32

#define TP_CONTINUE 0
#define TP_SKIP     1
#define TP_ABORT    2

#define IO_SHARED_MEM_PAGE_SIZE 16*4096
#define DLOG_MEM_PAGES  8
#define TRACE_MEM_PAGES 1
#define OBJECT_SHARED_MEM_SIZE  32*4096
#define NEED_SET_SHARED_MEM_SIZE 4*4096
#define NEED_SET_SHARED_OFFSET OBJECT_SHARED_MEM_SIZE - NEED_SET_SHARED_MEM_SIZE

#define AUTONUM -2

#define DATALOG_FILE_VERSION    3
// Revision history.
// 1 = original.
// 2 = added code type flag and spares.
// 3 = added yield header info for Dlog display.

enum    STI_DLOG_FORMAT
{
    FORMAT_FULL_RECORD = 0,
    FORMAT_READABLE_TEXT,
    FORMAT_EXCEL,
    FORMAT_LIMIT_LIST,
    FORMAT_STDF
};
#define LIMIT_LIST_KEY       0x3F3F3F3f
#define DUT_INFO_TRANS_KEY   0x03030303
#define DUT_RECORD_TRANS_KEY 0x01010101
#define STDF_KEY             0x0A000002
#define STDF_KEY2            0x0A000200

enum TEST_PROGRAM_TYPE
{
    TEST_TYPE_SIMPLE = 0,
    TEST_TYPE_SEQUENCE,
    TEST_TYPE_CALIBRATION,
    TEST_TYPE_CHECKER
};

enum LOGIN_STATE
{
	LOGIN_NOT=0,
	LOGIN_OPERATOR,
	LOGIN_MAINTENANCE,
	LOGIN_ENGINEERING,
	LOGIN_ADMIN
//	LOGIN_SUPER,
};
#define LOGIN_MAX LOGIN_STATE.LOGIN_ADMIN

class DATACORE_API StiGDataCore
{
public:
	StiGDataCore();
	virtual ~StiGDataCore();
    static const HINSTANCE& GetHInst (void);
    static CString LoadCString (UINT);              // Load CString with datacore DLL handle.
    static CString GetHostByName (void);
    static void MakeFileError (const CString&, int, int);
};

#endif
