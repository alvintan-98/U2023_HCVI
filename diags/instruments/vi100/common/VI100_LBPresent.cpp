/*************************************************************************\
* (c) Copyright 2023-2023, Cohu, Inc.                                     *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in         *
*   writing by Cohu, you have no license to use or exploit this           *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of Cohu, Inc.              *
*   All Rights Reserved.                                                  *
\*************************************************************************/

//////////////////////////////////////////////////////////////////////////
//
// Module: VI100_LBPresent.cpp
//
// Purpose:
// LB Present control 
//
// History:
//
//////////////////////////////////////////////////////////////////////////

#include "VI100_LBPresent.h"
#include "XDB/Phoenix/derived/registers/PHX_VI100.h"
#include "VI100_DiagUtil.h"
#include "VI100_Cal_Vrf_TestID_Registry.h"
#include "../check/VI100_Check_TestID_Registry.h"

#include "UDSDiagSupport.h"   // DiagSupportLib::GetTaskParameter
#include "UnisonDlog.h"
#include "testerbus/manager/ThreadInfo.h"
#include "testerbus/resource/SlotRsrcIter.h"       // for SlotRsrcIter
#include "dev/UTLTesterBusTranslator.h"
#include "/vobs/lc-comp/core/instrument_generic/generic/Instrument.h"

using namespace LTXC;
using namespace DCV;


//------------------------------------------------------------------------
// Support functions/variables
//------------------------------------------------------------------------

LTXC::DCVAPI::DiagStatus VI100_LBPresentBypass::Execute(const utl_IPinML& iPins)
{
    int dcvMode = 0;

    DiagSupportLib::GetTaskParameter("DcvMode", dcvMode, 1 /*default*/);

    if (dcvMode == DCV::checker)
        GenericDlog::useRegistry(VI100_ck_Registry);
    else
        GenericDlog::useRegistry(VI100_cal_vrf_Registry);

    DCV::GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

    VI100_CommonUtil::LbPresentBypass(iPins);

    for (utl_IPinMLIter iPinItr(iPins.Begin()); !iPinItr.End(); ++iPinItr) {
        // Datalog a pass message to prevent "untested" in the diag summary, and
        // the "uncalibrated" triangle in the SMC+ GUI
        int slot = (*iPinItr).GetBoardSlot();
        GenericDlog::DLogPassMessage(slot, 0, 0, "", "");
    }

    return DCVAPI::DIAGSTATUS_PASS;
}

//-----------------------------------------------------------------------------

LTXC::DCVAPI::DiagStatus VI100_LBPresentReset::Execute(const utl_IPinML& iPins)
{
    int dcvMode = 0;

    DiagSupportLib::GetTaskParameter("DcvMode", dcvMode, 1 /*default*/);

    if (dcvMode == DCV::checker)
        GenericDlog::useRegistry(VI100_ck_Registry);
    else
        GenericDlog::useRegistry(VI100_cal_vrf_Registry);

    DCV::GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

    VI100_CommonUtil::LbPresentReset(iPins);

    for (utl_IPinMLIter iPinItr(iPins.Begin()); !iPinItr.End(); ++iPinItr) {
        // Datalog a pass message to prevent "untested" in the diag summary, and
        // the "uncalibrated" triangle in the SMC+ GUI
        int slot = (*iPinItr).GetBoardSlot();
        GenericDlog::DLogPassMessage(slot, 0, 0, "", "");
    }

    return DCVAPI::DIAGSTATUS_PASS;
}

//-----------------------------------------------------------------------------
