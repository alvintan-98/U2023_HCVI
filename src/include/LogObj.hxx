//
// Copyright (C) Trillium A Division of LTX 1995
//               ALL RIGHTS RESERVED
//
// Author: Jeff Danda
// Module: LogObj.hxx
// Created: Feb 22, 1995
// Description:
//
// 07/29/97 -jmd- Removed rtls_stubs include file, added tm_globals.hxx


#ifndef LOGOBJ_HXX
#define LOGOBJ_HXX

#ifndef TM_GLOBALS_HXX
#include <tm_globals.hxx>
#endif

#ifndef RTTS_STUBS_H
#include <rtts_stubs.h>
#endif

#ifndef MEMOBJ_HXX
#include <MemObj.hxx>
#endif

#ifndef DIAGDATALOG_HXX
#include <DiagDatalog.hxx>
#endif

class LogObj : public MemObj {

  public:
    LogObj( reg_names PtrReg, reg_names ReadReg, int32 RdMask, int32 LogSize, DiagDatalog *DLog = NULL );
    LogObj( reg_names PtrReg, reg_names ReadReg, int32 LogSize, DiagDatalog *DLog = NULL );
};


#endif
