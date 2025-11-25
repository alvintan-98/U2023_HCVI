#pragma once
/*************************************************************************\
* (c) Copyright 2019-2022, Cohu Inc.                                      *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in writing *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.                                     *
*   All Rights Reserved.                                                  *
\*************************************************************************/
// UT helpers for VI100
// Based on /vobs/idrivers/support_lib/wdsp_dig/wdspUnitTestDebug.h
#include "unit_test/UnitTestDebug.h"

using namespace LTXC::UT_DEBUG;


namespace {

#ifdef UNUSED_CODE //Only used in viVi100UT.h Causing unused errors in 3 other files.
    void setExtendedValidation(bool value) 
    {
        static UTL_DRIVER_MANAGER *dvrMgr(UTL_DRIVER_MANAGER::GetDriverManager());
        dvrMgr->SetExtendedValidation(value);
        EV_CURTP->SetExtendedValidationMode(value);
    }
#endif
}
