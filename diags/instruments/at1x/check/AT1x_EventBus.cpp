
/*************************************************************************
* (c) Copyright 2018-2019, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
*************************************************************************/
//////////////////////////////////////////////////////////////////////////
//
// Module: AT1x_EventBus.cpp
//
// Purpose: 
//
// History:
//          01/18/2018 Anthony Thongkham  Rev. 1.0  Created
//
//////////////////////////////////////////////////////////////////////////
#include <math.h>
#include "support_lib/at1x_config_support/cal_data/AT1xCalData.h"
#include "manager/ThreadInfo.h"
#include "UDSDiagSupport.h"   // DiagSupportLib::GetTaskParameter
#include "AT1x_EventBus.h"
#include "check/AT1x_Check_TestID_Registry.h"
#include "common/AT1x_Cal_Vrf_TestID_Registry.h"    // for AT1x_Cal_Vrf Registry
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/resource/RsrcItemIter.h"
#include "UnisonDlog.h"
#include "EventBusTest.h"

using namespace LTXC;
using namespace DCVAPI;
using namespace DCV;
using namespace Core;
using namespace LTXC::AT1x;
using namespace LTXC::PHX_AT1x;
using namespace LTXC::PHX_AT1x::SEG1::CHEZ;

AT1x_EventBus::AT1x_EventBus()
{
}

bool AT1x_EventBus::runtest(const utl_IPinML& iPins, DcvMode dcvMode)
{
  bool status(true);

  int verbose(0);

  DiagSupportLib::GetCharParameter("Verbose", verbose);

  if (verbose & SIM_TRACE)
    Core::TesterBusIf().enableLog();

  int  slot=0;
  DCV::TriggerReg_t trigReg;

  // Filter pins by group
  PinGroupFilter filtGrpBy0(iPins, 0);
  utl_IPinML pinGrpBy0(filtGrpBy0.PinMLGroup());

  // Get pin resource
  HWContext &hwc(TesterBusIf().getThreadInfo().getHWContext());
  Register &reg(hwc.getRegister());
  Resource rsrcBy0(pinGrpBy0.GetFilteredTesterBusResource());

  //loop on all resources (regFmt=0).
  for(RsrcItemIter rItr(rsrcBy0); !rItr.atEnd(); ++rItr) {
    slot = rItr.getSlotId();

    // push resource into the context.
    HWContext::ResourcePusher pushit(hwc,*rItr );
    reg.setResource(hwc.getResource());

    //------------------------------
    // from CPIQ to AT1x segment 1 FPGA
    //------------------------------
    trigReg.srcName       = "CPIQ";
    trigReg.srcSegNum     = 0;
    trigReg.srcAddr       = PHX_AT1x::SEG0::CPIN::EV1DBG;
    trigReg.srcXdatOffset = PHX_AT1x::SEG0::CPIN::EV1DBG_XDAT_OFFSET;
    trigReg.srcFrcWe      = PHX_AT1x::SEG0::CPIN::EV1DBG_FRC_WE;
    trigReg.srcFrc        = PHX_AT1x::SEG0::CPIN::EV1DBG_FRC;

    trigReg.desName       = "Segment-1-FPGA";
    trigReg.desSegNum     = 1;
    trigReg.desAddr       = PHX_AT1x::SEG1::CPIN::EVRDBG;
    trigReg.desXdatOffset = PHX_AT1x::SEG1::CPIN::EVRDBG_XDAT_OFFSET;

    status &= EventBusTest::DoTriggerTest(slot, reg, trigReg);

    //------------------------------
    // from AT1x segment 1 FPGA to the CPIQ
    //------------------------------
    trigReg.srcName       = "Segment-1-FPGA";
    trigReg.srcSegNum     = 1;
    trigReg.srcAddr       = PHX_AT1x::SEG1::CPIN::EVRDBG;
    trigReg.srcXdatOffset = PHX_AT1x::SEG1::CPIN::EVRDBG_XDAT_OFFSET;
    trigReg.srcFrcWe      = PHX_AT1x::SEG1::CPIN::EVRDBG_FRC_WE;
    trigReg.srcFrc        = PHX_AT1x::SEG1::CPIN::EVRDBG_FRC;

    trigReg.desName       = "CPIQ";
    trigReg.desSegNum     = 0;
    trigReg.desAddr       = PHX_AT1x::SEG0::CPIN::EV1DBG;
    trigReg.desXdatOffset = PHX_AT1x::SEG0::CPIN::EV1DBG_XDAT_OFFSET;

    status &= EventBusTest::DoTriggerTest(slot, reg, trigReg);

    //------------------------------
    // from CPIQ to AT1x segment 2 FPGA
    //------------------------------
    trigReg.srcName       = "CPIQ";
    trigReg.srcSegNum     = 0;
    trigReg.srcAddr       = PHX_AT1x::SEG0::CPIN::EV2DBG;
    trigReg.srcXdatOffset = PHX_AT1x::SEG0::CPIN::EV2DBG_XDAT_OFFSET;
    trigReg.srcFrcWe      = PHX_AT1x::SEG0::CPIN::EV2DBG_FRC_WE;
    trigReg.srcFrc        = PHX_AT1x::SEG0::CPIN::EV2DBG_FRC;

    trigReg.desName       = "Segment-2-FPGA";
    trigReg.desSegNum     = 2;
    trigReg.desAddr       = PHX_AT1x::SEG2::CPIN::EVRDBG;
    trigReg.desXdatOffset = PHX_AT1x::SEG2::CPIN::EVRDBG_XDAT_OFFSET;

    status &= EventBusTest::DoTriggerTest(slot, reg, trigReg);

    //------------------------------
    // from AT1x segment 2 FPGA to the CPIQ
    //------------------------------
    trigReg.srcName       = "Segment-2-FPGA";
    trigReg.srcSegNum     = 2;
    trigReg.srcAddr       = PHX_AT1x::SEG2::CPIN::EVRDBG;
    trigReg.srcXdatOffset = PHX_AT1x::SEG2::CPIN::EVRDBG_XDAT_OFFSET;
    trigReg.srcFrcWe      = PHX_AT1x::SEG2::CPIN::EVRDBG_FRC_WE;
    trigReg.srcFrc        = PHX_AT1x::SEG2::CPIN::EVRDBG_FRC;

    trigReg.desName       = "CPIQ";
    trigReg.desSegNum     = 0;
    trigReg.desAddr       = PHX_AT1x::SEG0::CPIN::EV2DBG;
    trigReg.desXdatOffset = PHX_AT1x::SEG0::CPIN::EV2DBG_XDAT_OFFSET;

    status &= EventBusTest::DoTriggerTest(slot, reg, trigReg);

    //------------------------------
    // from CPIQ to AT1x segment 3 FPGA
    //------------------------------
    trigReg.srcName       = "CPIQ";
    trigReg.srcSegNum     = 0;
    trigReg.srcAddr       = PHX_AT1x::SEG0::CPIN4::EV3DBG;
    trigReg.srcXdatOffset = PHX_AT1x::SEG0::CPIN4::EV3DBG_XDAT_OFFSET;
    trigReg.srcFrcWe      = PHX_AT1x::SEG0::CPIN4::EV3DBG_FRC_WE;
    trigReg.srcFrc        = PHX_AT1x::SEG0::CPIN4::EV3DBG_FRC;

    trigReg.desName       = "Segment-3-FPGA";
    trigReg.desSegNum     = 3;
    trigReg.desAddr       = PHX_AT1x::SEG3::CPIN::EVRDBG;
    trigReg.desXdatOffset = PHX_AT1x::SEG3::CPIN::EVRDBG_XDAT_OFFSET;

    status &= EventBusTest::DoTriggerTest(slot, reg, trigReg);

    //------------------------------
    // from AT1x segment 3 FPGA to the CPIQ
    //------------------------------
    trigReg.srcName       = "Segment-3-FPGA";
    trigReg.srcSegNum     = 3;
    trigReg.srcAddr       = PHX_AT1x::SEG3::CPIN::EVRDBG;
    trigReg.srcXdatOffset = PHX_AT1x::SEG3::CPIN::EVRDBG_XDAT_OFFSET;
    trigReg.srcFrcWe      = PHX_AT1x::SEG3::CPIN::EVRDBG_FRC_WE;
    trigReg.srcFrc        = PHX_AT1x::SEG3::CPIN::EVRDBG_FRC;

    trigReg.desName       = "CPIQ";
    trigReg.desSegNum     = 0;
    trigReg.desAddr       = PHX_AT1x::SEG0::CPIN4::EV3DBG;
    trigReg.desXdatOffset = PHX_AT1x::SEG0::CPIN4::EV3DBG_XDAT_OFFSET;

    status &= EventBusTest::DoTriggerTest(slot, reg, trigReg);

    //------------------------------
    // from CPIQ to AT1x segment 4 FPGA
    //------------------------------
    trigReg.srcName       = "CPIQ";
    trigReg.srcSegNum     = 0;
    trigReg.srcAddr       = PHX_AT1x::SEG0::CPIN4::EV4DBG;
    trigReg.srcXdatOffset = PHX_AT1x::SEG0::CPIN4::EV4DBG_XDAT_OFFSET;
    trigReg.srcFrcWe      = PHX_AT1x::SEG0::CPIN4::EV4DBG_FRC_WE;
    trigReg.srcFrc        = PHX_AT1x::SEG0::CPIN4::EV4DBG_FRC;

    trigReg.desName       = "Segment-4-FPGA";
    trigReg.desSegNum     = 4;
    trigReg.desAddr       = PHX_AT1x::SEG4::CPIN::EVRDBG;
    trigReg.desXdatOffset = PHX_AT1x::SEG4::CPIN::EVRDBG_XDAT_OFFSET;

    status &= EventBusTest::DoTriggerTest(slot, reg, trigReg);

    //------------------------------
    // from AT1x segment 4 FPGA to the CPIQ
    //------------------------------
    trigReg.srcName       = "Segment-4-FPGA";
    trigReg.srcSegNum     = 4;
    trigReg.srcAddr       = PHX_AT1x::SEG4::CPIN::EVRDBG;
    trigReg.srcXdatOffset = PHX_AT1x::SEG4::CPIN::EVRDBG_XDAT_OFFSET;
    trigReg.srcFrcWe      = PHX_AT1x::SEG4::CPIN::EVRDBG_FRC_WE;
    trigReg.srcFrc        = PHX_AT1x::SEG4::CPIN::EVRDBG_FRC;

    trigReg.desName       = "CPIQ";
    trigReg.desSegNum     = 0;
    trigReg.desAddr       = PHX_AT1x::SEG0::CPIN4::EV4DBG;
    trigReg.desXdatOffset = PHX_AT1x::SEG0::CPIN4::EV4DBG_XDAT_OFFSET;

    status &= EventBusTest::DoTriggerTest(slot, reg, trigReg);
  }

  if (verbose & SIM_TRACE)
    Core::TesterBusIf().disableLog();

  return status;
}

/* *************************************************************************
     Implementation of class member functions
 *****************************************************************************
******************************************************************************
Event Bus checker:
Check CPIQ FPGA and AT1x FPGA event bus communication.
1. To send data from CPIQ to AT1x segment 1 FPGA, write to CPIQ register EV1DBG.
   Set FRC bit to force data, and write to XDAT bits to set the content.
2. Read AT1x segment 1 FPGA register EVRDBG XDAT bits to check if the data reached
   the AT1x FPGA.
3. Undo force at CPIQ FPGA EV1DBG register.
4. To send data from AT1x segment 1 FPGA to the CPIQ FPGA, write to AT1x
   segment 1 FPGA register EVRDBG.  Set FRC bit to force data, and write to XDAT
   bits to set the content.
5. Read CPIQ FPGA register EV1DBG XDAT bits to check if the data reached the CPIQ FPGA.
6. Undo force at segment 1 AT1x FPGA EVRDBG register.
7. Repeat steps 1 to 6 for segment 2, 3, and 4 FPGAs. For segment 2, use register
   EV2DBG in CPIO and EVRDBG in segment 2 AT1x FPGA. For segment 3, use register
   EV3DBG in CPIO and EVRDBG in segment 3 AT1x FPGA.  Similarly for segment 4.

LTXC::DCVAPI::DiagStatus AT1x_EventBus::Execute(const utl_IPinML& iPins)
returns DiagStatus
input : full pin list
*******************************************************************************/
LTXC::DCVAPI::DiagStatus AT1x_EventBus::Execute(const utl_IPinML& iPins)
{
  int dcvModeInt(0);
  DiagSupportLib::GetTaskParameter("DcvMode", dcvModeInt, 0 /*default*/);
  DcvMode dcvMode((DcvMode)dcvModeInt);
  GenericDlog::useRegistry(AT1x_ck_Registry);

  GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

  runtest(iPins, dcvMode);   // pass the full pin list
	
  // Return status does not really matter:  the DCV datalogger controls the
  // status displayed in the diag summary, and stored in the PDB.
  return DCVAPI::DIAGSTATUS_PASS;
}

void AT1x_EventBus::TaskCleanup(const utl_IPinML& iPins)
{
  AT1xDcvUtil::getInstance()->disconnectAll(iPins);
}
