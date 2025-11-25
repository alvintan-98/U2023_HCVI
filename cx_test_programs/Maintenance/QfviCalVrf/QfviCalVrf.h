#pragma once
/*************************************************************************\
* (c) Copyright 2011-2012 Ltx-Credence Inc, unpublished work.
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of Ltx-Credence.  All use, disclosure, and/or
*   reproduction is prohibited unless authorized in writing by an officer
*   of Ltx-Credence.  All Rights Reserved.
\*************************************************************************/

// =========================================================================
// Qfvi Calibration Test Program file
// ========================================================================= 
// 20110526 - SPR 135355 vkurkchi
//    File created
////////////////////////////////////////////////////////////

#include "GOemTester.h"                 // for CCV_STATE

extern BOOL InitializeMeter(void);

extern CCV_STATE QfviCalTests(UINT slot);
extern CCV_STATE QfviCalVrfFinalize(UINT slot);
extern void loadQfviCalTestsParameters(void);
extern bool VerifyForceRelaysResistance				(UINT slot);
extern bool VerifyTransientDetectAC					(UINT slot);
extern bool VerifyTransientDetectVoltageOverrange 	(UINT slot);
extern bool VerifyTransientDetectCurrentOverrange 	(UINT slot);

