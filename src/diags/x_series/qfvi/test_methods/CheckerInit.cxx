//******************************************************************************
//
//  Module : CheckerInit.cxx
//  Purpose: Source file for CheckerInit
//
// Revision History:
//   20110707 - SPR 136087 vkurkchi
//      ovi->g_pmu and meterMan->g_dcv_meter conversion
//   20110622 SPR 135749 vkurkchi
//      test_method to testscape refactor
//   20110419 SPR 134812 Armen Khachatryan 
//      Qfvi convert from DiagCriteria to tester->DLog
//******************************************************************************

// IMPORT LIBRARIES ************************************************************
#include "QfviCk.h"
#include "LbSupport.h"
#include "instrument_generic/generic/Instrument.h"
#include "testerbus/manager/InstrumentTable.h"

using namespace LTXC;

#define SETTESTID(point, range, isNegative) \
  setTestID(200000*(range) + 10000*(point) + 2000*(isNegative))

extern bool g_sysPhx;

//------------------------------------------------------------------------------
CCV_STATE CheckerInit( UINT Slot )
{
  int channel = 0; // 0 == "not channel-specific"
  bool DUT_SITE_POWER = true;
  int  meterInitialized = 1; // Default for simulation
  bool FactoryTest;
  bool BenchTest;
  bool FactoryCalNominal;
  bool overall_result = true;

  char msg[512];

  FactoryTest = Get_FactoryTestMode();
  BenchTest = Get_FactoryBenchTestMode();
  FactoryCalNominal = Get_FactoryCalNominal();

  tester->DLogTestTitle("qfvi_ck: Init"); // Must match registry

  StiQfvi *qfvi = (StiQfvi*) GetIDriverPointer(TH_SLOT_QFVI);
  DcvLoadboardInterface::Initialize();
  
  StiFlashHeader eeprom;
  if (EVt_CONNECTED_TO_TESTER) {
	if (!g_sysPhx)
	{
		qfvi->ReadEEPromHeader(Slot, eeprom);
	}
	else
	{
		const Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(Slot));
		const Core::InstrumentId &instrId(instr->getId());

		eeprom.SetPartNumber   (instrId.partNum().c_str());
		eeprom.SetBoardVersion (instrId.variationId().c_str());
		eeprom.SetBoardRevision(instrId.revisionId().c_str());
		eeprom.SetSerialNumber (instrId.serialNum().c_str());
	}
  }
  LbLogHeader(Slot, "QFVI", eeprom);

  // Initialize the board
  qfvi-> BoardInit(Slot);
  qfvi-> UseCalibrationBus(Slot);  
	qfvi->WaitWithSlotWrite(1000 * RAIL_TIME, Slot);

	Get_OptoolModVars();

  // Load nominal calibration factors
  StiQfviBoard *qfviBoard = (StiQfviBoard *) qfvi->GetBoard(Slot);
  if (qfviBoard)
  {
        if (FactoryTest && BenchTest && (!FactoryCalNominal))
        {
            snprintf(msg, sizeof(msg), "Init QFVI Board and load Cal Factors");
      qfviBoard->SetCalibrated(g_calState[Slot]);
        }
       else
        {
           snprintf(msg, sizeof(msg), "Init QFVI Board and load Nominal Cal Factors");
      qfviBoard->SetCalibrated(CCV_NOT_RUN);
        }

       overall_result &= tester->DLog(0, msg, FactoryCalNominal,
                                      FactoryCalNominal,
                                      FactoryCalNominal,
                                      U_INT, "", Slot, channel);

    }


  /*  Check for System DUT Power */

    if (EVt_CONNECTED_TO_TESTER)
    {
    	if (!g_sysPhx)
    	{
    		if (sba->IsDutSiteOff())
    			DUT_SITE_POWER = false;
    	}
    }

    if (DUT_SITE_POWER)
        snprintf(msg, sizeof(msg), "DUT Site Power is ON");
    else
        snprintf(msg, sizeof(msg), "DUT Site Power is OFF Checker requires Dut Power");

    overall_result &= tester->DLog(1, msg, DUT_SITE_POWER,
                                   true, true, U_INT, "", Slot, channel);


    /*  Check for System DVM Present and set to measure from the Rear terminals */

    if (FactoryTest && BenchTest)
        {

            if (EVt_CONNECTED_TO_TESTER)
                meterInitialized = InitializeDcvMeter();

            if (meterInitialized == -1)
                snprintf(msg, sizeof(msg), "DVM Front Terminals Connected should be Rear");
            else
                snprintf(msg, sizeof(msg), "Digital Volt Meter Present");

            overall_result &= tester->DLog(1000, msg, meterInitialized,
                                           1, 1, U_INT, "", Slot, channel);

        }
 
        return overall_result ? CCV_PASSED : CCV_FAILED;

} // CheckerInit(Slot)*/

