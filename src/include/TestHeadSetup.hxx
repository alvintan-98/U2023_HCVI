//
// Copyright (C) Trillium A Division of LTX 1995
//               ALL RIGHTS RESERVED
//
// Author: Jeff Danda
// Module: TestHeadSetup.hxx
// Created: May 11, 1995
// Description:
//
//   9-21-99   vas   Provide for diagnostic two headed execution (SPR LTXun06519)

#ifndef TESTHEADSETUP_HXX
#define TESTHEADSETUP_HXX

#ifndef WIN32 //added for porting to ASLX
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#ifndef RTTS_STUBS_H
#endif
#ifndef RTLS_STUBS_H
#endif
#ifndef CONFIG_HXX
#include "tm_globals.hxx"
#include "stdarg.h"
#include "stdio.h"
#endif

#ifndef TESTPROG_TRIL_HXX
#endif
#ifndef TESTPROG_HXX
#endif
#ifndef RUNTIMEDATA_HXX
#endif
#ifndef NEW_FLOW_HXX
#endif
#ifndef TEST_HXX
#endif
#else
//#include <tester_struct.h>
#endif

#ifndef WIN32 //added for porting to ASLX

/* arbitrary offset for second test head TPA test context TPID */
#define DIAG_TPID_OFFSET 50

int32
SetupTestHead( evc_Pgid Pins, int32 TestHead );
boolean
ResetPins( evc_Pgid Pins );

boolean
EVc_LoadboardDscmInstalled(int headnum); //used by Levels_Cal/Ver and PEC_Diags to verify
                                         //the presense of the DSCM and proper loadboard

#endif // WIN32 //added for porting to ASLX


#endif
