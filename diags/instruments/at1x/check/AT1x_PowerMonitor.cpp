///////////////////////////////////////////////////////////////////////////
//                                                                       //
//    Confidential and Proprietary.                                      //
//    Copyright 2017 by LTX-Credence, Milpitas, California.              //
//                                                                       //
//    All Rights Reserved Under Copyright Laws Of The United States.     //
//                                                                       //
//    LTX-Credence reserves all rights, title and interest with respect  //
//    to copying, modification or the distribution of such software      //
//    programs and associated documentation.                             //
//                                                                       //
///////////////////////////////////////////////////////////////////////////
//
// Author : Adel Sawaya
// Module : AT1x_DCV_Lib.cpp
// Created: 10/03/2017
// Description:
//	Instrument-specific portion of the Power Monitor test.
//	Defines a structure which describes how the supplies are connected to the monitor ports,
//	and then calls a common library function to actually do the test.
//
// History:
//           10/03/2017   -asawaya- Created.
//
///////////////////////////////////////////////////////////////////////////


#include "AT1x_Checker.h"
#include "AT1x_Check_TestID_Registry.h"
#include "genericDlog.h"           // for GenericDlog
#include "dev/DcvPowerMonitor.h"
#include "map"
#include "vector"
#include "UDSDiagSupport.h"

#include "testerbus/manager/ThreadInfo.h"
#include "testerbus/resource/SlotRsrcIter.h"       // for SlotRsrcIter
#include "dev/UTLTesterBusTranslator.h"
#include "common/AT1x_DiagUtil.h"

using namespace LTXC;
using namespace DCVAPI;

using namespace DCV;
using namespace Core;
using namespace LTXC::PHX_AT1x;


namespace /*unnamed*/ {

  // AT1x only has one monitor

  // The limit values in this structure are initialized at compile time.
  // The XML limits are filled in during Execute()
  // 
  dcvPwrMonChInfo mon1Channels[] =
  { /*  channel     name   expected      loLim      hiLim  */
    /*  -------     ----   --------      -----      -----  */
    {     0,     "P0V9",     0.887,      0.754,     0.976   },
    {     1,     "P1V5",     1.479,      1.257,     1.627   },
    {     2,     "P2V5",     2.465,      2.095,     2.711   },
    {     3,     "P1V8",     1.775,      1.508,     1.952   },
    {     4,     "P15V",     2.155,      1.832,     2.371   },
    {     5,     "N15V",     2.000,      1.700,     2.200   },
    {     6,     "P3V3",     3.267,      2.777,     3.594   },
    {     7,     "P1V0",     0.990,      0.842,     1.089   },
    {     8,     "HV_MON_On",3.201,      2.721,     3.521   },
    {     9,     "P5V",      4.950,      4.208,     5.446   },
    {    10,     "N3V5",     0.467,      0.397,     0.513   },
    {    11,     "P32V",     2.813,      2.391,     3.094   }
		
  };
  size_t sizeof_mon1 = sizeof(mon1Channels) / sizeof(mon1Channels[0]);

  dcvPwrMonInfo pwrMonInfo = {
    /* partName      */ "MAX16046",
    /* busName       */ "CpiB2",
    /* devAddr       */ 0xA0,
    /* numOfChToTest */ sizeof_mon1,
    /* channels      */ mon1Channels
  };

  //This are modified definitions from above to test HV_MON off
  dcvPwrMonChInfo HVmon1Channel[] =
  { /* channel     name       expected      loLim      hiLim  */
    /* -------     ----       --------      -----      -----  */
    {     8,    "HV_MON_Off",   0.769,      0.653,     0.846   }
  };
  size_t sizeof_HVmon1 = sizeof(HVmon1Channel) / sizeof(HVmon1Channel[0]);

  dcvPwrMonInfo HVpwrMonInfo = {
    /* partName      */ "MAX16046",
    /* busName       */ "CpiB2",
    /* devAddr       */ 0xA0,
    /* numOfChToTest */ sizeof_HVmon1,
    /* channel      */ HVmon1Channel
  };
};

LTXC::DCVAPI::DiagStatus AT1x_PowerMonitorTest::Execute(const utl_IPinML& iPins)
{
  int verbose(0);
  dcvPwrMonChInfo *info;
  size_t           size;
  bool             testPassed;

  DCV::GenericDlog::useRegistry(AT1x_ck_Registry);
    
  DCV::GenericDlog::DLogTestTitle("Power Monitor");
  info = mon1Channels;
  size = sizeof_mon1;

  DiagSupportLib::GetCharParameter("Verbose", verbose);

  if (verbose & SIM_TRACE)
    Core::TesterBusIf().enableLog();

  // Get the limits from the .xml file
  for(unsigned int i = 0; i < size; i++, info++)
  {
    std::string limitName("Limit");
    limitName += info->voltageName;
    bool foundLimit = DiagSupportLib::GetTaskLimits(limitName.c_str(),
    info->voltageExpt, info->volLowLimit, info->volHighLimit,
    info->voltageExpt, info->volLowLimit, info->volHighLimit);
    if (!foundLimit) {
#ifdef DEBUG
      std::cout << "Error in AT1x_PowerMonitorTest: Could not find limit " << '"' << limitName << '"' << " in XML file." << std::endl;
#endif /* DEBUG */
    }
  }

  testPassed = DcvPowerMonitor::doPowerMonitorTest(pwrMonInfo, iPins);
	
  //HV_MON HV supply off test	
  DCV::GenericDlog::DLogTestTitle("Power Monitor: HV_MON Off");
  info = mon1Channels;
  size = sizeof_mon1;

  // Get the limits from the .xml file
  for(unsigned int i = 0; i < size; i++, info++)
  {
    std::string limitName("Limit");
    limitName += info->voltageName;
    bool foundLimit = DiagSupportLib::GetTaskLimits(limitName.c_str(),
    info->voltageExpt, info->volLowLimit, info->volHighLimit,
    info->voltageExpt, info->volLowLimit, info->volHighLimit);
    if (!foundLimit) {
#ifdef DEBUG
      std::cout << "Error in AT1x_PowerMonitorTest: Could not find limit " << '"' << limitName << '"' << " in XML file." << std::endl;
#endif /* DEBUG */
    }
  }

  setHVAuthzd(iPins, false);
  testPassed &= DcvPowerMonitor::doPowerMonitorTest(HVpwrMonInfo, iPins);

  if (verbose & SIM_TRACE)
    Core::TesterBusIf().disableLog();

  return testPassed ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
};

//Enable/Disable High Voltage Supply
void AT1x_PowerMonitorTest::setHVAuthzd(const utl_IPinML& iPins, bool enable)
{
  int selHvAuthzd = 0;
  int seg0 = 0;
  
  double HVSupplyDelay(200.0e-3);
  
  if(enable){
    selHvAuthzd = SEG0::CPIN::SEG0_CTL_HVAUTHZD_OVR_WE | SEG0::CPIN::SEG0_CTL_HVAUTHZD_OVR;
    DiagSupportLib::GetCharParameter("HVSupplyOnDelay", HVSupplyDelay);
  }
  else{
    selHvAuthzd = SEG0::CPIN::SEG0_CTL_HVAUTHZD_OVR_WE;
    DiagSupportLib::GetCharParameter("HVSupplyOffDelay", HVSupplyDelay);
  }

  // Translate utl_IPinML to Core::Resource
  const Core::Resource groupRsrc(iPins.GetFilteredTesterBusResource());
  
  // Define HWContext and register once, before writing to registers.
  Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
  Core::Register &reg(hwc.getRegister());

  // Loop through all selected boards.
  // This iterator selects one pin per board from the pin (resource) list.
  for (Core::SlotRsrcIter sItr(groupRsrc); !sItr.atEnd(); ++sItr) {
    // Push resource into the hardware context for access.
    Core::HWContext::ResourcePusher slotPush(hwc, *sItr);
    Core::Register &reg(hwc.getRegister());
    reg.setResource(hwc.getResource());

    int slot = (*sItr).getSlotId();
    Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
    if (! instr) {
      std::stringstream detail;
      detail << "Slot = " << slot << ", file = " << __FILE__ << ", line = " << __LINE__;
      COSMOS_THROW(Cosmos::RuntimeError,
                     "Core::Instrument object not found", detail.str());
    }  // if instr

    Core::RegisterBus &regBus(instr->getRegisterBusByIndex(seg0));
    reg.setRegisterBus( regBus  );
    reg.write(SEG0::CPIN::SEG0_CTL, selHvAuthzd);
  }  // for sItr
    
  //Delay for changes in HVAUTHZD
  hwc.usDelay().wait(reg.getTag((int)(HVSupplyDelay * 1e6)).get()); // wait 100.0 msec
};

void AT1x_PowerMonitorTest::TaskCleanup(const utl_IPinML& iPins)
{
  setHVAuthzd(iPins, true);
};

