//******************************************************************************
//
//  Module : EEPromTest.cxx
//  Purpose: Source file for EEPromTest
//
// Revision History:
//   20110622 SPR 135749 vkurkchi
//            test_method to testscape refactor
//   20110419 SPR 134812 Armen Khachatryan 
//      Qfvi convert from DiagCriteria to tester->DLog
//******************************************************************************

// IMPORT LIBRARIES ************************************************************
#include "QfviCk.h"
#include "diags/x_series/qfvi/test_methods/QfviDefines.h"
#include "instrument_generic/generic/Instrument.h"
#include "testerbus/manager/InstrumentTable.h"

using namespace LTXC;

extern bool g_sysPhx;

//------------------------------------------------------------------------------
CCV_STATE EEPromTest( UINT slot )
{
  int channel = 0; // channel 0 means "not channel specific"
  StiFlashHeader  eeprom;
  bool overall_result = true;

  bool pass_test;

  char msg[512];

  tester->DLogTestTitle("qfvi_ck: EEProm_Test");

  StiQfvi *qfvi = (StiQfvi*) GetIDriverPointer(TH_SLOT_QFVI);

  // Read the QFVI eeprom
  const char *eeString = "Unable to read QFVI EEPROM";
  if (EVt_CONNECTED_TO_TESTER)
  {
  	if (!g_sysPhx)
  	{
        if (qfvi->ReadEEPromHeader(slot, eeprom) == STISTATUS_OK)
            eeString = eeprom.GetPartNumber();
  	}
  	else
  	{
  		const Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
  		const Core::InstrumentId &instrId(instr->getId());

  		eeprom.SetPartNumber   (instrId.partNum().c_str());
  		eeprom.SetBoardVersion (instrId.variationId().c_str());
  		eeprom.SetBoardRevision(instrId.revisionId().c_str());
  		eeprom.SetSerialNumber (instrId.serialNum().c_str());
        eeString = eeprom.GetPartNumber();
  	}
  }
  else
      eeString = QFVI_PART_NUMBER_STRING;

  if (!g_sysPhx)
	  pass_test = (strcmp(eeString, QFVI_PART_NUMBER_STRING) == 0) || (strcmp(eeString, QFVI2_PART_NUMBER_STRING) == 0);
  else
	  pass_test = (strcmp(eeString, QFVIX_PART_NUMBER_STRING) == 0);

  // The actual EEprom content logs as a comment message (msg)
  snprintf(msg, sizeof(msg), "QFVI board part number: %s", eeString);
  overall_result &= tester->DLog(0, msg, !pass_test,
                                 0, 0, U_INT, "", slot, channel);

  tester->DLogTestMessage(0, "Slot %d QFVI board part number  : %s", slot, eeString);

  if (pass_test)
  {  // "We have the right part number"

     if (EVt_CONNECTED_TO_TESTER) 
         eeString = eeprom.GetBoardVersion();
     else 
         eeString = "00";

    tester->DLogTestMessage(0, "Slot %d QFVI board version      : %s", slot, eeString);

    // These are datalogged for info only (no pass/fail limits).
    if (EVt_CONNECTED_TO_TESTER) 
        eeString = eeprom.GetBoardRevision();
    else 
        eeString = "AA";

    tester->DLogTestMessage(0, "Slot %d QFVI board revision     : %s", slot, eeString);

    if (EVt_CONNECTED_TO_TESTER) 
        eeString = eeprom.GetSerialNumber();
    else 
        eeString = "87654321";

    tester->DLogTestMessage(0, "Slot %d QFVI board serial number: %s", slot, eeString);

  } // end "We have the right part number"

  return overall_result ? CCV_PASSED : CCV_FAILED;
 
} // EEPromTest(Slot)*/

