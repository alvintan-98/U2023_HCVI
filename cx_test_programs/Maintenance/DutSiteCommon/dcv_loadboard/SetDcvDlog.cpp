//
// Copyright (c) 2010 LTX-Credence Inc.
// All Rights Reserved
//
#include "UilbDutSiteChecker.h" // DutSiteCommon includes

#ifndef WIN32
#include "ExternalDlog.h"
#endif

#ifndef WIN32
static BOOL localDcvDlog = FALSE;
#endif

void setDcvDlogPntrs(DiagRegistry *testID_Registry)
{
#ifndef WIN32
	// No need to switch pointers in Windows
    SetDcvDlog (dcv_DLog, dcv_DLog, dcv_DLog, dcv_DLog_displayTestTitle, dcv_DLog_displaySubTitle, dcv_DLog_displayMessage, dcv_DLog_displayInfo, dcv_DLog_failMessage,
                                    dcv_DLog_passMessage, dcv_DLog_setChansPerSlot); // SPR_166491
    localDcvDlog = TRUE;
#endif
	dcv_DLog_useRegistry(testID_Registry); // both WIN32 and Envision use the registry
}


