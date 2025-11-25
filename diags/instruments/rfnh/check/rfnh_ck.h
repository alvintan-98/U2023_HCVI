/*************************************************************************\
* (c) Copyright 2002-2012, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/


#pragma once

#include "UnisonDiagnosticDrivers.h"
#include <UnisonDlog.h>
#include <UDSDiagSupport.h>         // for DiagSupportLib
#include "shmem_struct.h"



#include <math.h>          //only using ceil 
#include <PlotWrapper.h>   //used in rfnh_check.cpp for plots
#include "RFNHCheckTestIDRegistry.h"



      
       static TM_RESULT TestStatus;
       static TM_RESULT TestResult;
       void NighthawkChecker(PinML& pins);
       TMResultM CheckFPGA(void);
   
     
