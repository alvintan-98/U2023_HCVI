///////////////////////////////////////////////////////////////////////////
//                                                                       //
//    Confidential and Proprietary.                                      //
//    Copyright 2021- by LTX-Credence, Milpitas, California.             //
//                                                                       //
//    All Rights Reserved Under Copyright Laws Of The United States.     //
//                                                                       //
//    LTX-Credence reserves all rights, title and interest with respect  //
//    to copying, modification or the distribution of such software      //
//    programs and associated documentation.                             //
//                                                                       //
///////////////////////////////////////////////////////////////////////////
//
// Module : VI100_HVAuthzd.cpp
// Purpose: Class declarations for VI100_HVAuthzd enable and disable
//
// History:
//           05/14/2021  -Wayne Wang  -Created
//
///////////////////////////////////////////////////////////////////////////

#include "VI100_HVAuthzd.h"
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

LTXC::DCVAPI::DiagStatus VI100_HVAuthzdEnable::Execute(const utl_IPinML& iPins)
{
    int dcvMode = 0;
    double HVSupplyDelay(100.0e-3);

    DiagSupportLib::GetTaskParameter("DcvMode", dcvMode, 1 /*default*/);
    DiagSupportLib::GetCharParameter("HVSupplyDelay", HVSupplyDelay);

    if (dcvMode == DCV::checker)
        GenericDlog::useRegistry(VI100_ck_Registry);
    else
        GenericDlog::useRegistry(VI100_cal_vrf_Registry);

    GenericDlog::DLogTestTitle("HVAUTHZD Enable");

    VI100_DcvUtil::EnableHvAuthorized(iPins, VI100_DcvUtil::OvrDrive1, HVSupplyDelay);

    for (utl_IPinMLIter iPinItr(iPins.Begin()); !iPinItr.End(); ++iPinItr) {
        // Datalog a pass message to prevent "untested" in the diag summary, and
        // the "uncalibrated" triangle in the SMC+ GUI
        int slot = (*iPinItr).GetBoardSlot();
        GenericDlog::DLogPassMessage(slot, 0, 0, "", "");
    }

    return DCVAPI::DIAGSTATUS_PASS;
}

//-----------------------------------------------------------------------------

LTXC::DCVAPI::DiagStatus VI100_HVAuthzdDisable::Execute(const utl_IPinML& iPins)
{
    int dcvMode = 0;

    DiagSupportLib::GetTaskParameter("DcvMode", dcvMode, 1 /*default*/);

    if (dcvMode == DCV::checker)
        GenericDlog::useRegistry(VI100_ck_Registry);
    else
        GenericDlog::useRegistry(VI100_cal_vrf_Registry);

    GenericDlog::DLogTestTitle("HVAUTHZD Disable");

    VI100_DcvUtil::EnableHvAuthorized(iPins, VI100_DcvUtil::Bypass);

    for (utl_IPinMLIter iPinItr(iPins.Begin()); !iPinItr.End(); ++iPinItr) {
        // Datalog a pass message to prevent "untested" in the diag summary, and
        // the "uncalibrated" triangle in the SMC+ GUI
        int slot = (*iPinItr).GetBoardSlot();
        GenericDlog::DLogPassMessage(slot, 0, 0, "", "");
    }

    return DCVAPI::DIAGSTATUS_PASS;
}

//-----------------------------------------------------------------------------
