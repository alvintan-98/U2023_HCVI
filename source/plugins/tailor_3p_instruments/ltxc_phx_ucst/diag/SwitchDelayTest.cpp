
/*************************************************************************\
 * (c) Copyright 2022, Cohu, Inc.                                          *
 *   This computer program includes Confidential, Proprietary Information  *
 *   and is a trade secret of Cohu.  Unless otherwise agreed to in         *
 *   writing by Cohu, you have no license to use or exploit this           *
 *   program, and all use, disclosure, and/or reproduction is prohibited   *
 *   unless authorized in writing by an officer of Cohu, Inc.              *
 *   All Rights Reserved.                                                  *
 \*************************************************************************/

//////////////////////////////////////////////////////////////////////////
//
// Module : SwitchDelayTest.cpp
// Purpose: Uses GX1 Pattern to test time for GX1 switch to turn off
// History: 04/04/2022  Rev. 1.0  Created
//
//////////////////////////////////////////////////////////////////////////

#include "SwitchDelayTest.h"   // class definition (must be first #include)
#include "include/Ucst.h"         // UCST adrivers
#include "PHX_UCST.h"
#include "UnisonDlog.h"       // for UnisonDlog::  the latest logging interface in /vobs/diags 
#include "UDSDiagSupport.h"   // for DiagSupportLib::GetTaskParameter and DiagSupportLib::GetTaskLimits
#include "UcstDiagUtil.h"
#include "core/testerbus/manager/TesterBusIf.h"      // TesterBusIf
#include "core/testerbus/manager/ThreadInfo.h"
#include "core/testerbus/resource/SlotRsrcIter.h"
#include "core/testerbus/resource/SegmentRsrcIter.h"
#include "core/testerbus/resource/RsrcItemIter.h"
#include "support_lib/gx_digital/diag/pattern_loader/GX1DiagPatternLoader.h"
#include "XDB/Phoenix/derived/registers/PHX_GX1.h"
#include "dcvFindLib.h"
#include <cmath> // for rint

using namespace LTXC;
using namespace DCV; // for DLOG
using namespace DCVAPI;
using namespace PHX_GX1; 
using namespace LTXC::PHX_UCST::SEG1::UCST_B;
using namespace LTXC::PHX_GX1::SEG1::STG;

//------------------------------------------------------------------------
// private namespace support functions/variables
//------------------------------------------------------------------------
namespace {  // START of namespace for private variables 

#define invalidMeasure -NAN

} // END of namespace for private variables and support functions

//*****************************************************************************
// mode : 0 = HV ; 1 = HS ; 3 = SS
//*****************************************************************************
void SwitchDelayTest::useCalMode(const utl_IPinML &ipins, int mode)
{
  const Core::Resource rsrc(ipins.GetFilteredTesterBusResource());

  // Define HWContext and register once, before writing to registers.
  Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
  Core::Register &reg(hwc.getRegister());

  // Loop through all selected PPMU's.
  for (Core::SegmentRsrcIter segItr(rsrc); !segItr.atEnd(); ++segItr)
  {
    // Push resource into the hardware context for access.
    Core::HWContext::ResourcePusher pushit(hwc, *segItr);
    reg.setResource(hwc.getResource());

    reg.write(DRVR_MODE,  DRVR_MODE_LEV_WE        | (mode << DRVR_MODE_LEV_OFFSET));
  }
}

LTXC::DCVAPI::DiagStatus SwitchDelayTest::Execute(const utl_IPinML& iPins)
{
  using namespace LTXC::PHX_GX1::SEG1; // StgPat FPGA registers.

  bool dLogPassed(true);
  // true == PASS;  false == FAIL; accumulate this with &=
  
  UnisonDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName()); 

  bool isSim = LTXC::Core::TesterBusIf().isSimMode();

  // Get UCST variation number
  Core::Resource ucstRsrc(iPins.GetFilteredTesterBusResource());
  const int varNum = std::stoi(ucstRsrc.getFirstResourceItem().getInstrInfo().getId().variationId());

  bool runForBelowVar10 = false;
  DiagSupportLib::GetCharParameter("RunForBelowVariation10", runForBelowVar10);

  // Only run for UCST variation number > 10, unless if char param is set
  if (!runForBelowVar10 && !isSim) {
    if (varNum < 10) {
      std::cout << "Switch Delay Chk is not run for UCST Versions below 10" << std::endl;
      return DIAGSTATUS_NO_STATUS;
    }
  }

  struct TriggerPinTest {
    std::string trigPinStr;
    int testId;
    int trigPinChan;
    int pinRelativeToSeg;
  };

  TriggerPinTest triggerPinTest[] {
    //          trigPinStr, testId, trigPinChan, pinRelativeToSeg
    {  "Trigger First Pin", 101000,           0,                0 },
    {   "Trigger Last Pin", 102000,         191,               63 },
  };

  int numTests = sizeof(triggerPinTest)/sizeof(triggerPinTest[0]);

  // Get GX1 pins
  int assocPgid = DCVAPI::DiagSupportAPI::GetAssociatedPgid();
  UTL::PinML allGx1Pins = UTL_GetPinMLFromPgid(assocPgid);
  utl_IPinML gx1Ipins = UTL_GetInternalPinML(allGx1Pins);
  gx1Ipins.SetFilter(DCVAPI::DiagSupportAPI::GetTaskAssociatedHWAttr());
  allGx1Pins = UTL_GetPinMLFromPgid(gx1Ipins.GetPgid());

  const Core::Resource rsrc(gx1Ipins.GetFilteredTesterBusResource());
  Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext()); 
  Core::Register &reg(hwc.getRegister());
  Core::HWContext::ResourcePusher myPush(hwc, rsrc);
  reg.setResource(hwc.getResource());

  //Toggle the driver so that it really updates and not just use saved caches.
  DIGITAL.SetInstrumentMode(allGx1Pins, "GX1:PWRMODE:HISPEED");
  DIGITAL.SetInstrumentMode(allGx1Pins, "GX1:PWRMODE:HIVOLTAGE");

  int numSamples = 1;
  double dVih = 4.5;
  double dVil = 0.0; 
  double dVoh = 4.0;
  double dVol = 3.0;

  DIGITAL.SetVih(allGx1Pins, dVih); // Set Vih to 4.5V
  DIGITAL.SetVil(allGx1Pins, dVil); // Set Vil to 0.0V
  DIGITAL.SetVref(allGx1Pins, 1.0);

  // Setup for TMU measurements
  UCST.Initialize();
  UCST.SetHvLevel(12.0); // Set UCST HV to 12V
  SwitchDelayTest::useCalMode(gx1Ipins, 0); // Use GX HV mode
  VI.ForceV(allGx1Pins, 0.0); // Force 0.0V on GX
  DIGITAL.SetVoh(allGx1Pins, dVoh); // set comparator Voh to 4.0V
  DIGITAL.SetVol(allGx1Pins, dVol); // set comparator Vol to 3.0V
  
  // Set the pin drivers so that the I/O is under pattern control.
  DIGITAL.SetLoadMode(allGx1Pins, DIGITAL_LD_MODE_RLOAD);
  DIGITAL.Connect(allGx1Pins, DIGITAL_DCL_TO_DUT); 
  DIGITAL.SetDriveMode(allGx1Pins, DIGITAL_DRV_MODE_LOW); 

  TMU.Connect(allGx1Pins, TMU_DIGITAL_TO_DUT);
  DIGITAL.SetDriveState(allGx1Pins, DIGITAL_DRV_STATE_LOW); 

  // Get the test limits from the .xml file.
  double Exp_SwitchOff, Lo_SwitchOff, Hi_SwitchOff;
  DiagSupportLib::GetTaskLimits("SwitchOffLimit",
                                             Exp_SwitchOff, Lo_SwitchOff, Hi_SwitchOff, 0.0, 0.0, 0.0);
  double Exp_TrigPin, Lo_TrigPin, Hi_TrigPin;
  DiagSupportLib::GetTaskLimits("TrigPinLimit",
                                             Exp_TrigPin, Lo_TrigPin, Hi_TrigPin, 0.0, 0.0, 0.0);

  // Load the pattern(s) on all the GX1 boards.
  std::string fileName = GetPatternFilePath("ucst","GX1_SwitchDelayPat.xml");
  GX1DiagPatternLoader *loader(GX1DiagPatternLoader::instance());
 
  //Making sure that any pattern is stopped *and* unloaded..." << std::endl;
  loader->stop(hwc);
  loader->unloadPatterns(hwc);
  
  loader->load(fileName.c_str(), hwc); // load per instrument

  std::ostringstream logMsgOff;
  logMsgOff << "HV On, GX1 Switch Off Time";
  std::ostringstream logMsgTrigPin;
  logMsgTrigPin << "HV Gate Trigger Pin Time";

  // Iterate through UCST
  const Core::Resource allPinsRsrc(iPins.GetFilteredTesterBusResource());
  for(Core::SlotRsrcIter ucstItr(allPinsRsrc); !ucstItr.atEnd(); ++ucstItr) {
    int slotUcst(ucstItr.getSlotId());
    int cageUcst(slotUcst/FIRST_THCTL_SLOT);

    // Save original register values to be restored later
    reg.setResource(*ucstItr);
    int stSwOffDlyRead = reg.read(ST_SW_OFF_DLY);
    reg.write(ST_SW_OFF_DLY, 0);
    hwc.usDelay().wait(reg.getTag(200).get()); // wait 200 us

    // Iterate through the subtests
    for (int i = 0; i < numTests; ++i) {
      GenericDlog::DLogSubtitle((triggerPinTest[i].trigPinStr).c_str());

      // Do Switch Delay measurements
      for (Core::SlotRsrcIter slotItr(rsrc); !slotItr.atEnd(); ++slotItr) { // loop on all GX slots
        int const slot = slotItr.getSlotId();
        int const cage(slot/FIRST_THCTL_SLOT);
        if (cage != cageUcst)
          continue;

        // Set RLOAD_VAL to 4.2k Ohm mode
        for (Core::SegmentRsrcIter segItr(*slotItr); !segItr.atEnd(); ++segItr) { // loop on all seg per slot
          reg.setResource(*segItr);
          reg.write(RLOAD_VAL, 12); // put in 4.2k Ohm mode
        }
        hwc.usDelay().wait(reg.getTag(200).get()); // wait 200 us

        UTL::PinML allGx1InSlotPinML;
        for (Core::RsrcItemIter rItr(*slotItr); !rItr.atEnd(); ++rItr){
          utl_PinSRec const & pinRec = utl_PinSRec::Lookup(rItr.getResourceItem());
          int pgid = pinRec.GetPgid();
          allGx1InSlotPinML += UTL_GetPinMLFromPgid(pgid);
        }

        int trigPinCh = triggerPinTest[i].trigPinChan;
        std::string const hvPinStr = "Slot" + std::to_string(slot) + "_DP_" + std::to_string(trigPinCh);
        UTL::PinM const &trigPinM = hvPinStr.c_str();

        Core::HWContext::ResourcePusher pushit(hwc, *slotItr);
        int numPins = allGx1InSlotPinML.GetNumPins();

        DIGITAL.SetDriveMode(allGx1InSlotPinML, DIGITAL_DRV_MODE_PATTERN);
        UCST.SetHvMode(allGx1InSlotPinML);
        UCST.ConnectTrigger(trigPinM);

        TMU.Initialize(allGx1InSlotPinML);
        TMU.SetInvalidMeasureValue(allGx1InSlotPinML, invalidMeasure);
        TMU.SetTimeout(0.005); // 5ms timeout when TMU cannot read
        TMU.SetTrigger(allGx1InSlotPinML, allGx1InSlotPinML, TMU_TRIGGER_ON_PIN);
        TMU.SetPulseWidthMeasure(allGx1InSlotPinML, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_CMP_HIGH, numSamples);

        TMU.Start(allGx1InSlotPinML);
        hwc.usDelay().wait(reg.getTag(1000).get()); // wait 1 ms

        std::ostringstream patName;
        patName << "SwitchDelay_" << (i+1);
        GX1DiagPatternLoader::instance()->start(patName.str().c_str(), hwc, 0.025, true/*isSendTrigger*/, true/*disableUnregisterEvent*/);

        FloatM1D result(numPins, 0.0);
        TMU.ReadMeasureAverage(allGx1InSlotPinML, result, 0.0);

        FloatS1D resultVal = result[SITE_1];

        for (Core::RsrcItemIter rItr(*slotItr); !rItr.atEnd(); ++rItr){
          int chNum   = rItr.getInstrRelativeId();
          int testID = triggerPinTest[i].testId;
          bool testTrigPin = false;

          FloatS measuredVal = resultVal[chNum];

          if((chNum%64) == triggerPinTest[i].pinRelativeToSeg) {
            testTrigPin = true;
            testID = triggerPinTest[i].testId + 500;
            if (LTXC::Core::TesterBusIf().isSimMode())
              measuredVal = Exp_TrigPin;
          }
          else {
            if (LTXC::Core::TesterBusIf().isSimMode())
              measuredVal = Exp_SwitchOff;
          }

          if (!testTrigPin) {
            dLogPassed &= GenericDlog::DLog(
                                           testID, slot, chNum, measuredVal,
                                           Exp_SwitchOff, Lo_SwitchOff, Hi_SwitchOff,
                                           DLOG_SCALE_AUTO, DLOG_UNIT_SEC,
                                           logMsgOff.str().c_str());
          }
          else {
            dLogPassed &= GenericDlog::DLog(
                                           testID, slot, chNum, measuredVal,
                                           Exp_TrigPin, Lo_TrigPin, Hi_TrigPin,
                                           DLOG_SCALE_AUTO, DLOG_UNIT_SEC,
                                           logMsgTrigPin.str().c_str());
          }
          UCST.DisconnectTrigger();
        }

        UCST.DisableHvMode(allGx1InSlotPinML);
        DIGITAL.SetDriveMode(allGx1InSlotPinML, DIGITAL_DRV_MODE_LOW); //turnoff the pins. Keeps the Dut from noise
        GX1DiagPatternLoader::instance()->stop(hwc); // Unregister Events
      }
    }

    // Set RLOAD_VAL back to default
    for (Core::SlotRsrcIter slotItr(rsrc); !slotItr.atEnd(); ++slotItr) { // loop on all GX slots
      for (Core::SegmentRsrcIter segItr(*slotItr); !segItr.atEnd(); ++segItr) { // loop on all seg per slot
        reg.setResource(*segItr);
        reg.write(RLOAD_VAL, 0); // put back in 100 Ohm mode
      }
      hwc.usDelay().wait(reg.getTag(200).get()); // wait 200 us
    }

    // Restore ST_SW_OFF_DLY to original value
    reg.setResource(*ucstItr);
    reg.write(ST_SW_OFF_DLY, stSwOffDlyRead);

    // Datalog UCST for status
    if (dLogPassed)
      GenericDlog::DLogPassMessage(slotUcst, 0, 0, "", "");
    else
      GenericDlog::DLogFailMessage(slotUcst, 0, 0, "", "");
  }

  DIGITAL.Disconnect(allGx1Pins, DIGITAL_DCL_TO_DUT); 
  UCST.SetHvLevel(0.0); // Set UCST HV to 0.0V
  DIGITAL.SetLoadMode(allGx1Pins, DIGITAL_LD_MODE_OFF);
  TMU.Disconnect(allGx1Pins);
  
  return DIAGSTATUS_PASS;
}

void SwitchDelayTest::TaskCleanup(const utl_IPinML& iPins)
{
  // Get GX1 pins
  int assocPgid = DCVAPI::DiagSupportAPI::GetAssociatedPgid();
  UTL::PinML allGx1Pins = UTL_GetPinMLFromPgid(assocPgid);
  utl_IPinML gx1Ipins = UTL_GetInternalPinML(allGx1Pins);
  gx1Ipins.SetFilter(DCVAPI::DiagSupportAPI::GetTaskAssociatedHWAttr());
  allGx1Pins = UTL_GetPinMLFromPgid(gx1Ipins.GetPgid());
   
  //Restore the PWR mode. Toggle the driver so that it really updates and not just use saved caches.
  DIGITAL.SetInstrumentMode(allGx1Pins, "GX1:PWRMODE:HIVOLTAGE");
  DIGITAL.SetInstrumentMode(allGx1Pins, "GX1:PWRMODE:HISPEED");

  const Core::Resource rsrc(gx1Ipins.GetFilteredTesterBusResource());
  // Get the resources for the PinML.
  Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext()); 
  Core::HWContext::ResourcePusher myPush(hwc, rsrc);

  GX1DiagPatternLoader::instance()->stop(hwc);// Unregister Events
}
