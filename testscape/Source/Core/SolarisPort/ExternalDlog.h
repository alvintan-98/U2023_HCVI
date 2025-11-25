//
// Copyright (C) LTX 2005
//               ALL RIGHTS RESERVED
//
// Author: Paul Tomashevskyi
// Module: ExternalDlog.h
// Created: Jul 5, 2005
// Description: Set of external hookups to cx datalogging
//
#ifndef   EXTERNALDLOG_H
#define   EXTERNALDLOG_H

#include "DCVDatalog.h"             // For DCV_DATALOG_DLL
#include <diagDlogFuncs.hxx>        // For DCV_DLOG1_FUNC, etc

#ifndef DRIVER_API
#define DRIVER_API extern "C"
#endif


typedef void (*EXTM_WRITE_DLOG) (double val, double hiVal, double loVal,
                                       const char * pUnits, const char * pInstrument, const char * pComment,
                                       unsigned int pTestID);

typedef void (*EXTM_WRITE_DLOG) (double val, double hiVal, double loVal,
                                       const char * pUnits, const char * pInstrument, const char * pComment,
                                       unsigned int pTestID);

typedef void (*EXTM_READ_WRITE) (char *);

extern "C" EXTM_WRITE_DLOG wrapper_write_dlog;
extern "C" EXTM_READ_WRITE wrapper_write_to_tester;
extern "C" EXTM_READ_WRITE wrapper_read_from_tester;
extern "C" EXTM_READ_WRITE wrapper_write_to_gui; /* 111930 add error routing to gdt */
extern "C" EXTM_READ_WRITE wrapper_write_to_utl_report_error; // 122919

// These are the switchable pointers changed by SetDcvDlogPntrs()
extern DCV_DLOG1_FUNC            *dcv_DlogFunc1;
extern DCV_DLOG2_FUNC            *dcv_DlogFunc2;
extern DCV_DLOG3_FUNC            *dcv_DlogFunc3;
extern DCV_DLOG_TITLE_FUNC       *dcv_DlogTitleFunc;
extern DCV_DLOG_TITLE_FUNC       *dcv_DlogSubtitleFunc;
extern DCV_DLOG_SETCHANS_FUNC    *dcv_DLogSetChansFunc;
extern DCV_DLOG_MESSAGE_FUNC     *dcv_DLogMessageFunc;
extern DCV_DLOG_INFO_FUNC        *dcv_DLogInfoFunc;
extern DCV_DLOG_FAIL_FUNC        *dcv_DLogFailFunc;
extern DCV_DLOG_PASS_FUNC        *dcv_DLogPassFunc; // SPR_166491

typedef void (SETDCVDLOGFUNC)(
  DCV_DLOG1_FUNC             *func1,
  DCV_DLOG2_FUNC             *func2,
  DCV_DLOG3_FUNC             *func3,
  DCV_DLOG_TITLE_FUNC        *titleFunc, 
  DCV_DLOG_TITLE_FUNC        *subtitleFunc,
  DCV_DLOG_MESSAGE_FUNC      *messageFunc,
  DCV_DLOG_INFO_FUNC         *infoFunc,
  DCV_DLOG_FAIL_FUNC         *failFunc,
  DCV_DLOG_PASS_FUNC         *passFunc,
  DCV_DLOG_SETCHANS_FUNC     *setchansFunc);

// This is the prototype for function SetDcvDlog()
DRIVER_API SETDCVDLOGFUNC SetDcvDlog;

DRIVER_API void SetExtmWriteDlog(EXTM_WRITE_DLOG func);
DRIVER_API void SetExtmWriteToTester(EXTM_READ_WRITE func);
DRIVER_API void SetExtmReadFromTester(EXTM_READ_WRITE func);
DRIVER_API void SetExtmWriteToGui(EXTM_READ_WRITE func); /* 111930 add error routing to gdt */
DRIVER_API void SetExtmWriteToUtlReportError(EXTM_READ_WRITE func); // 122919

DRIVER_API void cx_write_to_tester(char *);
DRIVER_API void cx_read_from_tester(char *);

#endif /* EXTERNALDLOG_H */
