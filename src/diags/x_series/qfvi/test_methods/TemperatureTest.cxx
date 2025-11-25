//******************************************************************************
//
//  Module : TemperatureTest.cxx
//  Purpose: Source file for TemperatureTest
//
// Revision History:
//   20110622 SPR 135749 vkurkchi
//            test_method to testscape refactor
//   20110419 SPR 134812 Armen Khachatryan 
//      Qfvi convert from DiagCriteria to tester->DLog
//******************************************************************************

// IMPORT LIBRARIES ************************************************************
#include "QfviCk.h"
//#include "instrument_generic/generic/Instrument.h"
//#include "testerbus/manager/TesterBusIf.h"
//#include "testerbus/manager/InstrumentTable.h"

#include "instrument_generic/generic/Instrument.h"
#include "instrument_generic/generic/InstrumentBusSM.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/ThreadInfo.h"

using namespace LTXC;

extern bool g_sysPhx;

//------------------------------------------------------------------------------
CCV_STATE TemperatureTest( UINT slot )
{
  int channel = 0; // 0 = not channel-specific
  char msg[512];

  double tgt_temperature = (QFVI_CHECKER_MIN_TEMPERATURE +
                            QFVI_CHECKER_MAX_TEMPERATURE)/2.0;
  double temperature = 999.0;
  double temperature1 = 999.0;
  bool result = true;

  tester->DLogTestTitle("qfvi_ck: Temperature_Test");

  StiQfvi *qfvi = (StiQfvi*) GetIDriverPointer(TH_SLOT_QFVI);

  snprintf(msg, sizeof(msg), "QFVI Board temperature");

  if (EVt_CONNECTED_TO_TESTER)
  {
	  if (!g_sysPhx)
	  {
		  temperature = qfvi->ReadTemperature(slot);
	  }
	  else
	  {
		  LTXC::Core::HWContext &hwc(LTXC::Core::TesterBusIf().getThreadInfo().getHWContext());
		  std::ostringstream slotName;
		  // Compose slot # as a string, to identify the resource (board) we want to
		  // talk to via the TesterBus library.
		  slotName << "Slot" << slot ;
		  const LTXC::Core::Resource       rsrc(slotName.str());
		  LTXC::Core::HWContext::ResourcePusher pusher(hwc, rsrc);
		  LTXC::Core::InstrumentBase *iBase(rsrc.currInstrumentBase());
		  if (!iBase) {
			  std::cerr << "Can't get InstrumentBase, file " <<
			  __FILE__ << ", line " << __LINE__ << std::endl;
			  result = false;
		  }

		  LTXC::Core::Instrument &instr(iBase->getInstrument());

		  bool sensor = false;   // true = sensor 1 (hot), false = sensor 0 (cold)
		  LTXC::Core::InstrumentBusSM &bus = instr.getBus();
		  temperature = bus.getTemp(hwc, sensor);
		  sensor = true; // sensor 1
		  temperature1 = bus.getTemp(hwc, sensor);
	  }
  }
  else
  {
	  temperature = tgt_temperature;
	  temperature1 = tgt_temperature;
  }

  if (!g_sysPhx)
  {
	  result &= tester->DLog(0, msg, temperature,
			  TR_NO_FLOAT,		// Single sided limit.
			  QFVI_CHECKER_MAX_TEMPERATURE,
			  U_deg_C, "", slot, channel);
  }
  else
  {
	  snprintf(msg, sizeof(msg), "QFVI Board output sensor temperature");
	  result &= tester->DLog(0, msg, temperature,
			  TR_NO_FLOAT,		// Single sided limit.
			  QFVI_CHECKER_MAX_TEMPERATURE,
			  U_deg_C, "", slot, channel);
	  snprintf(msg, sizeof(msg), "QFVI Board input sensor temperature");
	  result &= tester->DLog(0, msg, temperature1,
			  TR_NO_FLOAT,		// Single sided limit.
			  QFVI_CHECKER_MAX_TEMPERATURE,
			  U_deg_C, "", slot, channel);
  }

  return result ? CCV_PASSED : CCV_FAILED;
 
} // TemperatureTest(Slot)*/

