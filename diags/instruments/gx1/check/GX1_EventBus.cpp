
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
// Module: GX1_EventBus.cpp
//
// Purpose: 
//
// History:
//          02/07/2018 Anthony Thongkham  Rev. 1.0  Created
//
//////////////////////////////////////////////////////////////////////////
#include <math.h>
#include "utl_PinML.h"               // for utl_IPinML
#include "dev/PinGroupFilter.h"
#include "UDSDiagSupport.h"   // DiagSupportLib::GetTaskParameter
#include "GX1_EventBus.h"
#include "check/GX1_Check_TestID_Registry.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/resource/RsrcItemIter.h"
#include "testerbus/manager/ThreadInfo.h"
#include "XDB/Phoenix/derived/registers/PHX_GX1.h"  // GX1 register defs
#include "UnisonDlog.h"
#include "EventBusTest.h"

using namespace LTXC;
using namespace DCVAPI;
using namespace DCV;
using namespace Core;
using namespace LTXC::PHX_GX1;

GX1_EventBus::GX1_EventBus()
{
}

bool GX1_EventBus::runtest(const utl_IPinML& iPins)
{
  bool status(true);

  int verbose(0);

  DiagSupportLib::GetCharParameter("Verbose", verbose);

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
    // from CPIQ to GX1 segment 1 FPGA
    //------------------------------
    trigReg.srcName       = "CPIQ";
    trigReg.srcSegNum     = 0;
    trigReg.srcAddr       = PHX_GX1::SEG0::CPIN::EV1DBG;
    trigReg.srcXdatOffset = PHX_GX1::SEG0::CPIN::EV1DBG_XDAT_OFFSET;
    trigReg.srcFrcWe      = PHX_GX1::SEG0::CPIN::EV1DBG_FRC_WE;
    trigReg.srcFrc        = PHX_GX1::SEG0::CPIN::EV1DBG_FRC;

    trigReg.desName       = "Segment-1-FPGA";
    trigReg.desSegNum     = 1;
    trigReg.desAddr       = PHX_GX1::SEG1::CPIN::EVRDBG;
    trigReg.desXdatOffset = PHX_GX1::SEG1::CPIN::EVRDBG_XDAT_OFFSET;

    status &= EventBusTest::DoTriggerTest(slot, reg, trigReg);

    //------------------------------
    // from GX1 segment 1 FPGA to the CPIQ
    //------------------------------
    trigReg.srcName       = "Segment-1-FPGA";
    trigReg.srcSegNum     = 1;
    trigReg.srcAddr       = PHX_GX1::SEG1::CPIN::EVRDBG;
    trigReg.srcXdatOffset = PHX_GX1::SEG1::CPIN::EVRDBG_XDAT_OFFSET;
    trigReg.srcFrcWe      = PHX_GX1::SEG1::CPIN::EVRDBG_FRC_WE;
    trigReg.srcFrc        = PHX_GX1::SEG1::CPIN::EVRDBG_FRC;

    trigReg.desName       = "CPIQ";
    trigReg.desSegNum     = 0;
    trigReg.desAddr       = PHX_GX1::SEG0::CPIN::EV1DBG;
    trigReg.desXdatOffset = PHX_GX1::SEG0::CPIN::EV1DBG_XDAT_OFFSET;

    status &= EventBusTest::DoTriggerTest(slot, reg, trigReg);

    //------------------------------
    // from CPIQ to GX1 segment 2 FPGA
    //------------------------------
    trigReg.srcName       = "CPIQ";
    trigReg.srcSegNum     = 0;
    trigReg.srcAddr       = PHX_GX1::SEG0::CPIN::EV2DBG;
    trigReg.srcXdatOffset = PHX_GX1::SEG0::CPIN::EV2DBG_XDAT_OFFSET;
    trigReg.srcFrcWe      = PHX_GX1::SEG0::CPIN::EV2DBG_FRC_WE;
    trigReg.srcFrc        = PHX_GX1::SEG0::CPIN::EV2DBG_FRC;

    trigReg.desName       = "Segment-2-FPGA";
    trigReg.desSegNum     = 2;
    trigReg.desAddr       = PHX_GX1::SEG2::CPIN::EVRDBG;
    trigReg.desXdatOffset = PHX_GX1::SEG2::CPIN::EVRDBG_XDAT_OFFSET;

    status &= EventBusTest::DoTriggerTest(slot, reg, trigReg);

    //------------------------------
    // from GX1 segment 2 FPGA to the CPIQ
    //------------------------------
    trigReg.srcName       = "Segment-2-FPGA";
    trigReg.srcSegNum     = 2;
    trigReg.srcAddr       = PHX_GX1::SEG2::CPIN::EVRDBG;
    trigReg.srcXdatOffset = PHX_GX1::SEG2::CPIN::EVRDBG_XDAT_OFFSET;
    trigReg.srcFrcWe      = PHX_GX1::SEG2::CPIN::EVRDBG_FRC_WE;
    trigReg.srcFrc        = PHX_GX1::SEG2::CPIN::EVRDBG_FRC;

    trigReg.desName       = "CPIQ";
    trigReg.desSegNum     = 0;
    trigReg.desAddr       = PHX_GX1::SEG0::CPIN::EV2DBG;
    trigReg.desXdatOffset = PHX_GX1::SEG0::CPIN::EV2DBG_XDAT_OFFSET;

    status &= EventBusTest::DoTriggerTest(slot, reg, trigReg);

    //------------------------------
    // from CPIQ to GX1 segment 3 FPGA
    //------------------------------
    trigReg.srcName       = "CPIQ";
    trigReg.srcSegNum     = 0;
    trigReg.srcAddr       = PHX_GX1::SEG0::CPIN4::EV3DBG;
    trigReg.srcXdatOffset = PHX_GX1::SEG0::CPIN4::EV3DBG_XDAT_OFFSET;
    trigReg.srcFrcWe      = PHX_GX1::SEG0::CPIN4::EV3DBG_FRC_WE;
    trigReg.srcFrc        = PHX_GX1::SEG0::CPIN4::EV3DBG_FRC;

    trigReg.desName       = "Segment-3-FPGA";
    trigReg.desSegNum     = 3;
    trigReg.desAddr       = PHX_GX1::SEG3::CPIN::EVRDBG;
    trigReg.desXdatOffset = PHX_GX1::SEG3::CPIN::EVRDBG_XDAT_OFFSET;

    status &= EventBusTest::DoTriggerTest(slot, reg, trigReg);

    //------------------------------
    // from GX1 segment 3 FPGA to the CPIQ
    //------------------------------
    trigReg.srcName       = "Segment-3-FPGA";
    trigReg.srcSegNum     = 3;
    trigReg.srcAddr       = PHX_GX1::SEG3::CPIN::EVRDBG;
    trigReg.srcXdatOffset = PHX_GX1::SEG3::CPIN::EVRDBG_XDAT_OFFSET;
    trigReg.srcFrcWe      = PHX_GX1::SEG3::CPIN::EVRDBG_FRC_WE;
    trigReg.srcFrc        = PHX_GX1::SEG3::CPIN::EVRDBG_FRC;

    trigReg.desName       = "CPIQ";
    trigReg.desSegNum     = 0;
    trigReg.desAddr       = PHX_GX1::SEG0::CPIN4::EV3DBG;
    trigReg.desXdatOffset = PHX_GX1::SEG0::CPIN4::EV3DBG_XDAT_OFFSET;

    status &= EventBusTest::DoTriggerTest(slot, reg, trigReg);
  }

  return status;
}

/* *************************************************************************
     Implementation of class member functions
 *****************************************************************************
******************************************************************************
Event Bus checker:
Check CPIQ FPGA and GX1 FPGA event bus communication.
1. To send data from CPIQ to GX1 segment 1 FPGA, write to CPIQ register EV1DBG.
   Set FRC bit to force data, and write to XDAT bits to set the content.
2. Read GX1 segment 1 FPGA register EVRDBG XDAT bits to check if the data reached
   the GX1 FPGA.
3. Undo force at CPIQ FPGA EV1DBG register.
4. To send data from GX1 segment 1 FPGA to the CPIQ FPGA, write to GX1
   segment 1 FPGA register EVRDBG.  Set FRC bit to force data, and write to XDAT
   bits to set the content.
5. Read CPIQ FPGA register EV1DBG XDAT bits to check if the data reached the CPIQ FPGA.
6. Undo force at segment 1 GX1 FPGA EVRDBG register.
7. Repeat steps 1 to 6 for segment 2, 3, and 4 FPGAs. For segment 2, use register
   EV2DBG in CPIO and EVRDBG in segment 2 GX1 FPGA. For segment 3, use register
   EV3DBG in CPIO and EVRDBG in segment 3 GX1 FPGA.

LTXC::DCVAPI::DiagStatus GX1_EventBus::Execute(const utl_IPinML& iPins)
returns DiagStatus
input : full pin list
*******************************************************************************/
LTXC::DCVAPI::DiagStatus GX1_EventBus::Execute(const utl_IPinML& iPins)
{
  GenericDlog::useRegistry(GX1_ck_Registry);

  GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

  runtest(iPins);   // pass the full pin list
	
  // Return status does not really matter:  the DCV datalogger controls the
  // status displayed in the diag summary, and stored in the PDB.
  return DCVAPI::DIAGSTATUS_PASS;
}

void GX1_EventBus::TaskCleanup(const utl_IPinML& iPins)
{
}
