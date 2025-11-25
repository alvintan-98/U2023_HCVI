//
// Copyright (c) 2010 LTX-Credence Inc.
// All Rights Reserved
//
#ifndef   _INCLUDED_SETDCVDLOG_H_
#define   _INCLUDED_SETDCVDLOG_H_

#ifndef WIN32
#include "include/ltx_std.h"     //For BOOL
#endif

#include "diagRegistryClass.hxx" //For DiagRegistry

void setDcvDlogPntrs(DiagRegistry *privateRegistry = NULL);

#endif /* _INCLUDED_SETDCVDLOG_H_ */

