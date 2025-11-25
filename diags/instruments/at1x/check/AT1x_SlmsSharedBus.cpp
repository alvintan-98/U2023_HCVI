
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
// Module: AT1x_SlmsSharedBus.cpp
//
// Purpose: 
//
// History:
//          01/11/2018 Anthony Thongkham  Rev. 1.0  Created
//
//////////////////////////////////////////////////////////////////////////
#include <math.h>
#include "support_lib/at1x_config_support/cal_data/AT1xCalData.h"
#include "manager/ThreadInfo.h"
#include "UDSDiagSupport.h"   // DiagSupportLib::GetTaskParameter
#include "UnisonDiag.h"
#include "AT1x_SlmsSharedBus.h"
#include "check/AT1x_Check_TestID_Registry.h"
#include "common/AT1x_Cal_Vrf_TestID_Registry.h"    // for AT1x_Cal_Vrf Registry
#include "testerbus/manager/TesterBusIf.h"
#include "UnisonDlog.h"

using namespace LTXC;
using namespace DCVAPI;
using namespace DCV;
using namespace Core;
using namespace LTXC::AT1x;
using namespace LTXC::PHX_AT1x;
using namespace LTXC::PHX_AT1x::SEG1::CHEZ;

AT1x_SlmsSharedBus::AT1x_SlmsSharedBus()
{
  defaultDlogId = 1;
  setAbortDlogId     = defaultDlogId + 10;
  clearAbortDlogId   = setAbortDlogId + 10;
  setStartDlogId     = clearAbortDlogId + 10;
  clearStartDlogId   = setStartDlogId + 10;

  defaultDlogMsg    << DCVAPI::DiagSupportAPI::GetExternalName() << ", Check default abort/start states";
  setAbortDlogStr   = ", Set abort on Seg "; 
  clearAbortDlogStr = ", Clear Abort on Seg ";
  setStartDlogStr   = ", Set Start on Seg ";
  clearStartDlogStr = ", Clear Start on Seg ";
}

bool AT1x_SlmsSharedBus::checkAbortAndStartStates(
  std::map < int, utl_IPinML > & iPinsPerSegMap,
  int expect,
  int dlogId,
  const std::stringstream & dlogMsg)
{
  bool status(true);
  for (int segIdx = 0; segIdx < PHX_AT1x::NUM_SEGMENTS; ++segIdx) {
    utl_IPinML const & iPinsPerSeg(iPinsPerSegMap[segIdx]);
    if (iPinsPerSeg.GetNumPins() == 0)
      continue;
    utl_IPinMLIter pinItr(iPinsPerSeg.Begin());
    int const slot(pinItr->GetBoardSlot());
    int const chan(pinItr->GetBoardChannel());
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::HWContext::ResourcePusher rsrcPush(hwc, iPinsPerSeg.GetFilteredTesterBusResource());
    Core::Register &reg(hwc.getRegister());
    reg.setResource(hwc.getResource());

    int bdSharedBus(reg.read(DBG_BD_SHARED_BUS));
    int abortIn((bdSharedBus & DBG_BD_SHARED_BUS_ABORT_IN) >> DBG_BD_SHARED_BUS_ABORT_IN_OFFSET);
    int startIn((bdSharedBus & DBG_BD_SHARED_BUS_START_IN) >> DBG_BD_SHARED_BUS_START_IN_OFFSET);
    int value(abortIn << 1 | startIn);
    if (TesterBusIf::isSimMode())
      value = expect;

    status &= GenericDlog::DLog(
      /* testID   */ dlogId,
      /* slot     */ slot,
      /* chan     */ chan+1,
      /* value    */ value,
      /* expected */ expect,
      /* loLim    */ expect,
      /* hiLim    */ expect,
      /* scaling  */ DCV::DLOG_SCALE_AUTO,
      /* units    */ DCV::DLOG_UNIT_INT,
      /* comment  */ dlogMsg.str().c_str(),
      /* numDigits*/ DCV::DlogDefaultPrecision,
      /*          */ DCV::STDF_RATIO_LINEAR);
  }
  return status;
}

bool AT1x_SlmsSharedBus::runtest(const utl_IPinML& iPins, DcvMode dcvMode)
{
  bool status(true);
  int const defaultExpect(0);    // abort = 0 and start = 0
  int const setAbortExpect(2);   // abort = 1 and start = 0
  int const clearAbortExpect(0); // abort = 0 and start = 0
  int const setStartExpect(1);   // abort = 0 and start = 1
  int const clearStartExpect(0); // abort = 0 and start = 0

  AT1xDcvUtil *dcvUtil(AT1xDcvUtil::getInstance());

  int verbose(0);

  DiagSupportLib::GetCharParameter("Verbose", verbose);

  if (verbose & SIM_TRACE)
    Core::TesterBusIf().enableLog();

  dcvUtil->disconnectAll(iPins);

  // iterate per cage. S2S aligns the slots within a cage to each others.
  PinGroupFilter filtGrpBy1(iPins, 1 );
  CageIPinMLMap cagePinGrpBy1Map(filtGrpBy1.CagePinMLGroupMap());
  
  CageIPinMLMap::iterator cageItr;
  for (cageItr = cagePinGrpBy1Map.begin(); cageItr!= cagePinGrpBy1Map.end(); cageItr++) {
    int const cageNum((*cageItr).first);
    const utl_IPinML ThisCagePinML =((*cageItr).second); // this contains all the pins for this cage

    // get per slot PinML 
    PinGroupFilter filtPinsPerSlot(ThisCagePinML, 1); // use pin filter to get all pins per slot for testing.

    SlotIPinMLMap slotPinsGrpBySlotMap(filtPinsPerSlot.SlotPinMLGroupMap());
    SlotIPinMLMap::iterator slotItr;

    // Iterate over slots
    for (slotItr = slotPinsGrpBySlotMap.begin(); slotItr!= slotPinsGrpBySlotMap.end(); ++slotItr) {
      utl_IPinML iPinsPerSlot =((*slotItr).second); // this contains all the pins for this slot 
      std::map <int, utl_IPinML> iPinsPerSegMap;
      std::map <int, PinML> pinsPerSegMap;
      dcvUtil->getPinsPerSegMap(iPinsPerSlot, iPinsPerSegMap, pinsPerSegMap);

      // check the default states of AbortIn and StartIn
      status &= checkAbortAndStartStates(
        iPinsPerSegMap,
        defaultExpect,
        defaultDlogId,
        defaultDlogMsg);

      for (int segIdx = 0; segIdx < PHX_AT1x::NUM_SEGMENTS; ++segIdx) {
        utl_IPinML const & iPinsPerSeg(iPinsPerSegMap[segIdx]);
        if (iPinsPerSeg.GetNumPins() == 0)
          continue;
        utl_IPinMLIter pinItr(iPinsPerSeg.Begin());
        int const slot(pinItr->GetBoardSlot());
        int const chan(pinItr->GetBoardChannel());
        Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
        Core::HWContext::ResourcePusher rsrcPush(hwc, iPinsPerSeg.GetFilteredTesterBusResource());
        Core::Register &reg(hwc.getRegister());
          
        // test a Set of AbortOut and verify with AbortIn
        reg.setResource(hwc.getResource());
        reg.write(DBG_BD_SHARED_BUS, DBG_BD_SHARED_BUS_ABORT_OUT_WE | DBG_BD_SHARED_BUS_ABORT_OUT);
        reg.read(DBG_BD_SHARED_BUS); // flush the previous write

        char segIdxStr[80];
        sprintf(segIdxStr, "%d", (segIdx + 1));

        std::stringstream setAbortDlogMsg;
        setAbortDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName()
          << setAbortDlogStr
          << segIdxStr
          << " and check abort/start states";
        status &= checkAbortAndStartStates(
          iPinsPerSegMap,
          setAbortExpect,
          setAbortDlogId + segIdx,
          setAbortDlogMsg);

        // test a Clear of AbortOut and verify with AbortIn
        reg.setResource(hwc.getResource());
        reg.write(DBG_BD_SHARED_BUS, DBG_BD_SHARED_BUS_ABORT_OUT_WE);
        reg.read(DBG_BD_SHARED_BUS); // flush the previous write

        std::stringstream clearAbortDlogMsg;
        clearAbortDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName()
          << clearAbortDlogStr
          << segIdxStr
          << " and check abort/start states";
        status &= checkAbortAndStartStates(
          iPinsPerSegMap,
          clearAbortExpect,
          clearAbortDlogId + segIdx,
          clearAbortDlogMsg);

        // test a Set of StartOut and verify with StartIn
        reg.setResource(hwc.getResource());
        reg.write(DBG_BD_SHARED_BUS, DBG_BD_SHARED_BUS_START_OUT_WE | DBG_BD_SHARED_BUS_START_OUT);
        reg.read(DBG_BD_SHARED_BUS); // flush the previous write

        std::stringstream setStartDlogMsg;
        setStartDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName()
          << setStartDlogStr
          << segIdxStr
          << " and check abort/start states";
        status &= checkAbortAndStartStates(
          iPinsPerSegMap,
          setStartExpect,
          setStartDlogId + segIdx,
          setStartDlogMsg);

        // test a Clear of StartOut and verify with StartIn
        reg.setResource(hwc.getResource());
        reg.write(DBG_BD_SHARED_BUS, DBG_BD_SHARED_BUS_START_OUT_WE);
        reg.read(DBG_BD_SHARED_BUS); // flush the previous write

        std::stringstream clearStartDlogMsg;
        clearStartDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName()
          << clearStartDlogStr
          << segIdxStr
          << " and check abort/start states";
        status &= checkAbortAndStartStates(
          iPinsPerSegMap,
          clearStartExpect,
          clearStartDlogId + segIdx,
          clearStartDlogMsg);
      }
    } // for (slotItr = slotPinGrpBySlotMap.begin
  } // for (cageItr = cagePinGrpBy1Map

  dcvUtil->disconnectAll(iPins);

  if (verbose & SIM_TRACE)
    Core::TesterBusIf().disableLog();

  return status;
}

/* *************************************************************************
     Implementation of class member functions
 *****************************************************************************
******************************************************************************
Execute method for the SLMS Shared Bus Check: 
Check that SLMS share bus signals ABORT and START are working for each FPGA.
1. Check register DBG_BD_SHARED_BUS for each segment that ABORT_IN (bit [5]) and START_IN (bit [2]) are 0.
2. Set ABORT_OUT (bits [4:3]) in segment 1, and check that all segments read a 1 for ABORT_IN.
3. Clear ABORT_OUT in segment 1, and check that all segments read a 0 for ABORT_IN.
4. Repeat steps 2 to 3 for segments 2, 3, and 4.
5. Repeat steps 2 to 4 for START_OUT (bits [1:0]) and START_IN for all 4 segments.

LTXC::DCVAPI::DiagStatus AT1x_SlmsSharedBus::Execute(const utl_IPinML& iPins)
returns DiagStatus
input : full pin list
*******************************************************************************/
LTXC::DCVAPI::DiagStatus AT1x_SlmsSharedBus::Execute(const utl_IPinML& iPins)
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

void AT1x_SlmsSharedBus::TaskCleanup(const utl_IPinML& iPins)
{
  AT1xDcvUtil::getInstance()->disconnectAll(iPins);
}
