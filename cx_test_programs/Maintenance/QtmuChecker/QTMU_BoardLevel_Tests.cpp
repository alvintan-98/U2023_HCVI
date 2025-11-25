//******************************************************************************
//
//  Module : QTMU_BoardLevel_Tests.cxx
//  Purpose: Source file for QTMU_BoardLevel_Tests
//
//******************************************************************************

// Notes:
// 1) All code in this file assumes QTMU_TMUA==0 and QTMU_TMUB==1.
//
// History
//   11 May 2011 vkurkchi     SPR 135014
//                            test_method to testscape conversion.
//   7 Apr 2011 Armen Khacha. SPR 133560
//                            Converted from DiagCriteria to tester->DLog().
//   07 May 07 Sean Frost     Converting to slot and channel datalogging
//                            from pin
//   16 Oct 06 Lew Mullen     Inherited work from Carlos Heil
//                            Converted from dcv_DLog to DiagCriteria
//******************************************************************************

#include "QtmuCk.h"
#include "Source/IDrivers/Qtmu/QtmuDefines.h"
#include "LbSupport.h"                    // For LbLogHeader()
//#include "SYSTEMDiag.h"
#include "instrument_generic/generic/Instrument.h"
#include "instrument_generic/generic/InstrumentBusSM.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/ThreadInfo.h"
#include "testerbus/manager/InstrumentTable.h"

using namespace LTXC;

const char *qtmu_filter_names[] = { "100 KHz",
                              "1 MHz  ",
                              "10 MHz ",
							  "Filter Open",
							  "Direct" };

const char *tmu_name[QTMU_RIDER_CARDS_PER_BOARD] =
  {"TMU A", "TMU B"};

const char *qtmu_comparator_names[] = { "VOL", "VOH" };

const unsigned int tmu_tumemaddr_offset[QTMU_RIDER_CARDS_PER_BOARD] =
  { TMUA_TUMEMADDR, TMUB_TUMEMADDR };

const unsigned int tmu_tumemdat_offset[QTMU_RIDER_CARDS_PER_BOARD][4] =
  { {TMUA_TUMEMDAT0, TMUA_TUMEMDAT1, TMUA_TUMEMDAT2, TMUA_TUMEMDAT3},
    {TMUB_TUMEMDAT0, TMUB_TUMEMDAT1, TMUB_TUMEMDAT2, TMUB_TUMEMDAT3} };

// File-global variables that contain copies of TestTool parameters.
static  bool isQtmu;
static  bool isQtmp;
// Test variables that contain values from xml file.
static bool  Enable_EEPROM_Test = true;
static bool  Enable_ID_Test = true;
static bool  Enable_Data_Bus_Test = true;
static bool  Enable_Temperature_Test = true;
static bool  Enable_Memory_Test = false;

// Test variables initialization
void loadBoardLevelTestsParams(){
    if(tester->GParmExists("Enable_EEPROM_Test"))
        Enable_EEPROM_Test = tester->GetGParmBool("Enable_EEPROM_Test");

    if(tester->GParmExists("Enable_ID_Test"))
        Enable_ID_Test = tester->GetGParmBool("Enable_ID_Test");

    if(tester->GParmExists("Enable_Data_Bus_Test"))
        Enable_Data_Bus_Test = tester->GetGParmBool("Enable_Data_Bus_Test");

    if(tester->GParmExists("Enable_Temperature_Test"))
        Enable_Temperature_Test = tester->GetGParmBool("Enable_Temperature_Test");

    if(tester->GParmExists("Enable_Memory_Test"))
        Enable_Memory_Test = tester->GetGParmBool("Enable_Memory_Test");
}

//------------------------------------------------------------------------------
// CCV_STATE QtmuBoardLevelTests(UINT Slot)
//---------------------------------------------------------------------
CCV_STATE QtmuBoardLevelTests(UINT Slot){
  tester->DLogTestTitle("qtmu_ck: BoardLevel_Tests");
  bool configuration_pass = true;
  bool test_pass;
  bool post_config_pass = true;
  loadBoardLevelTestsParams();

  // Initialize both to false, until we check the board part number.
  isQtmu = false;
  isQtmp = false;

  TESTHEAD_SLOT_TYPE this_type = StiIDriver::GetBoardType(Slot);
  if (this_type != TH_SLOT_QTMU)
  {
    tester->DLogFailMessage(Slot, 0, 1000, "Board failure", "Board is not a Qtmu");
//    return CCV_ABORTED;
  }
  else if (!RESET_PUSHED)
  { // Slot is QTMU

	test_pass = Qtmuck_EEPROMTest(Slot);
	if (Enable_EEPROM_Test)
		configuration_pass &= test_pass;

	if (Enable_ID_Test)
	{
		test_pass = Qtmuck_IDTest(Slot);
		configuration_pass &= test_pass;
	}

    if (configuration_pass)
    {
      if (Enable_Data_Bus_Test && (!RESET_PUSHED))
        post_config_pass &= Qtmuck_DataBusTest(Slot);

      if (Enable_Temperature_Test && (!RESET_PUSHED))
        post_config_pass &= Qtmuck_TemperatureTest(Slot);

      if (Enable_Memory_Test && (!RESET_PUSHED))
        post_config_pass &= Qtmuck_MemoryTest(Slot);

    } // end if (configuration_pass)

  } // end Slot is QTMU

  if (!configuration_pass)
  {
    tester->DLogFailMessage(Slot, 0, 1000, "Board configuration is insufficient to run this checker","");
//    return CCV_ABORTED;
  } // end if (!configuration_pass)

  if (RESET_PUSHED) {
     return CCV_NOT_RUN;
  }
  else {
     // Note: Should accumulate the return values from the above function calls
     return post_config_pass ? CCV_PASSED : CCV_FAILED;
  }

}


//---------------------------------------------------------------------
// Qtmuck_EEPROMTest
//---------------------------------------------------------------------
bool Qtmuck_EEPROMTest(int slot)
{
  reg_qtmu_bdctrl qtmu_bdctl;
  bool pass_overall = true;
  bool pass_test;

  //There is no need of GetIDriverPointer call, because qtmu, ovi, sba,... are 
  //global variables, initialized in TestExecApi's LoadBoardDriver(slot, driver) function
  //Qtmu *qtmu = (Qtmu*) GetIDriverPointer(TH_SLOT_QTMU);
  STISTATUS qtmuRet;

  tester->DLogTestSubtitle("qtmu_ck: EEPROM test");

  // Assume the rider cards are missing until successfully reading the EEprom
  tmu_present[QTMU_TMUA] = false;
  tmu_present[QTMU_TMUB] = false;

  // Read the QTMU eeprom

  StiFlashHeader board_eeprom;
  STISTATUS readStatus;
  if ( !EVt_CONNECTED_TO_TESTER) {
    readStatus = STISTATUS_OK;
    char versBuff[32];
    sprintf(versBuff, "%02d", QTMP_BOARD_MIN_VERSION);
    board_eeprom.SetPartNumber   (QTMP_PART_NUMBER_STRING);
    board_eeprom.SetBoardVersion (versBuff);
    board_eeprom.SetBoardRevision(QTMU_BOARD_MIN_REVISION_FOR_QTMU_DASH01);
    board_eeprom.SetSerialNumber ("12345678");
  }
  else
  {
	  if (!g_sysPhx)
	  {
		  readStatus = qtmu->ReadEEPromHeader(slot, board_eeprom);
	  }
	  else
	  {
		  const Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
		  const Core::InstrumentId &instrId(instr->getId());

		  board_eeprom.SetPartNumber   (instrId.partNum().c_str());
		  board_eeprom.SetBoardVersion (instrId.variationId().c_str());
		  board_eeprom.SetBoardRevision(instrId.revisionId().c_str());
		  board_eeprom.SetSerialNumber (instrId.serialNum().c_str());
		  readStatus = STISTATUS_OK;
	  }
  }

  const char *BoardPartNumberString;
  if (readStatus == STISTATUS_OK) {
    BoardPartNumberString = board_eeprom.GetPartNumber();
  } else {
    BoardPartNumberString = "Unable to read QTMU EEPROM";
  }

  pass_test = true;
  if (strcmp(BoardPartNumberString, QTMU_PART_NUMBER_STRING) == 0) {
     isQtmu = true;
  }
  else if (strcmp(BoardPartNumberString, QTMP_PART_NUMBER_STRING) == 0) {
     isQtmp = true;
  }
  else if (strcmp(BoardPartNumberString, QTMPX_PART_NUMBER_STRING) == 0) {
     isQtmp = true;
  }
  else {
     pass_test = false;
  }

  char msg[512];

  if (!pass_test)
  {
	  if (!g_sysPhx)
	  {
		  sprintf(msg, "Board=%s, expected=%s or %s",
				  BoardPartNumberString, QTMU_PART_NUMBER_STRING, QTMP_PART_NUMBER_STRING);
	  }
	  else
	  {
		  sprintf(msg, "Board=%s, expected=%s",
				  BoardPartNumberString, QTMPX_PART_NUMBER_STRING);
	  }
    tester->DLogFailMessage(slot, 0, 1000, "Qtmu Part number fail", msg);
    pass_overall = false;
  }
  else
  {  // "We have the right part number"

    int tmu;

    const char *BoardVersionString  = board_eeprom.GetBoardVersion();
    const char *BoardRevisionString = board_eeprom.GetBoardRevision();
    int BoardVersion  = atoi(BoardVersionString);
    int BoardRevision = 256 * BoardRevisionString[0] + BoardRevisionString[1];

    LbLogHeader(slot, (isQtmu ? "Qtmu" : "Qtmp"), board_eeprom);

    // Now check if we have the TMU cards we are supposed to have
    qtmu_bdctl.contents = 0;
    qtmuRet = qtmu->ReadRegister(slot, QTMU_BDCTRL, &qtmu_bdctl.contents);
    QtmuDcv_CheckDriverReturnValue("qtmu->ReadRegister", qtmuRet, slot);

    // Check if the rider cards are present
    if (EVt_CONNECTED_TO_TESTER) {
      tmu_present[QTMU_TMUA] = ((qtmu_bdctl.field.BD_PRESENT & 1) == 1);
      tmu_present[QTMU_TMUB] = ((qtmu_bdctl.field.BD_PRESENT & 2) == 2);
    } else {
      tmu_present[QTMU_TMUA] = true;
      tmu_present[QTMU_TMUB] = true;
    }

    const unsigned int tmu_eeprom_offset[QTMU_RIDER_CARDS_PER_BOARD] =
      { TMUA_TUBDEEPRM, TMUB_TUBDEEPRM };

    UINT tmu_version[2];
    char TmuPartNumberString[2][32];
    const char *TmuSimulatedSerialNum[2] = { "11111111", "22222222" };

    for (tmu = QTMU_TMUA; tmu <= QTMU_TMUB; tmu++)
    {
      if (!tmu_present[tmu])
        continue; // Skip the rest of the tests for the missing rider

      ////////////////////////////////////////////////////////////////
      // Get the TMU Part Number, Version, Revision, and Serial Number

        unsigned int reg_offset = tmu_eeprom_offset[tmu];
      StiFlashHeader rider_eeprom[2];
      STISTATUS readOK;
      if (!EVt_CONNECTED_TO_TESTER)
      {
        pass_test = true;
        char versionBuff[32];
        sprintf(versionBuff, "%02d", TMU_BOARD_MIN_VERSION);
        if (isQtmu) {
          rider_eeprom[tmu].SetPartNumber (TMU_PART_NUMBER_STRING);
        } else if (isQtmp) {
          rider_eeprom[tmu].SetPartNumber (TMP_PART_NUMBER_STRING);
        }
        rider_eeprom[tmu].SetBoardVersion (versionBuff);
        rider_eeprom[tmu].SetBoardRevision("AA");
        rider_eeprom[tmu].SetSerialNumber (TmuSimulatedSerialNum[tmu]);
      }
      else
      {
    	  if (!g_sysPhx)
    	  {
    		  readOK = qtmu->ReadEEPromHeader(slot, rider_eeprom[tmu], reg_offset);
    		  pass_test = (readOK == STISTATUS_OK);
    	  }
    	  else
    	  {
    		  const Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
    		  const Core::InstrumentModule &mod(instr->getModule((tmu == QTMU_TMUA) ? "TmuA" : "TmuB"));
    		  const Core::InstrumentId &modId(mod.getId());

    		  rider_eeprom[tmu].SetPartNumber   (modId.partNum().c_str());
    		  rider_eeprom[tmu].SetBoardVersion (modId.variationId().c_str());
    		  rider_eeprom[tmu].SetBoardRevision(modId.revisionId().c_str());
    		  rider_eeprom[tmu].SetSerialNumber (modId.serialNum().c_str());
    		  readOK = STISTATUS_OK;
    		  pass_test = true;
    	  }
      }

      if (pass_test) {
        char riderBuff[32];
        sprintf(riderBuff, "%s rider", tmu_name[tmu]);
        LbLogHeader(slot, riderBuff, rider_eeprom[tmu]);
      }
      else {
        tester->DLogFailMessage(slot, 0, 1000, tmu_name[tmu], "Unable to read EEPROM");
      }

      tmu_version[tmu] = atoi(rider_eeprom[tmu].GetBoardVersion());
      strncpy(TmuPartNumberString[tmu], rider_eeprom[tmu].GetPartNumber(), 31);

    } // end for (tmu)


    ///////////////////////////////////////////////////////////////////
    // Datalog only the items which can fail
    ///////////////////////////////////////////////////////////////////

    // Board Version

    sprintf(msg, "%s version: %s",
      (isQtmu ? "Qtmu" : "Qtmp"), BoardVersionString);

    int minVer = 0;
    int maxVer = 255;
    if (isQtmu) {
        minVer = QTMU_BOARD_MIN_VERSION;
        maxVer = QTMU_BOARD_MAX_VERSION;
    }
    else if (isQtmp) {
        minVer = QTMP_BOARD_MIN_VERSION;
        maxVer = QTMP_BOARD_MAX_VERSION;
    }

    tester->DLog(0, msg, BoardVersion, minVer, maxVer, U_INT, "", slot, TR_NO_INT);// Version can fail

    // Board Revision

    int t_min = 256 * 'A' + 'A'; // Min revision for -02 and later Qtmu
                                 // And also for Qtmp, at least for now.
    int t_max = 256 * 'Z' + 'Z';
    if ((BoardVersion == 1) && (isQtmu))
    {
      t_min = 256 * QTMU_BOARD_MIN_REVISION_FOR_QTMU_DASH01[0]
                  + QTMU_BOARD_MIN_REVISION_FOR_QTMU_DASH01[1];
    }

    sprintf(msg, "%s revision: %s",
      (isQtmu ? "Qtmu" : "Qtmp"), BoardRevisionString);

    // Board Revision can fail
    tester->DLog(AUTONUM, msg, BoardRevision, t_min, t_max, U_INT, "", slot, TR_NO_INT);

    for (tmu = QTMU_TMUA; tmu <= QTMU_TMUB; tmu++)
    {

      int testID = 10000*(tmu+1);

      if (!tmu_present[tmu])
      {
        sprintf(msg, "%s rider card: %s", tmu_name[tmu],
          tmu_present[tmu] ? "present" : "missing");
        tester->DLogFailMessage(slot, 2*tmu + 1, testID, "", msg);
        tester->DLogFailMessage(slot, 2*tmu + 2, testID, "", msg);
        continue; // Skip the rest of the tests for the missing card
      }

      ////////////////////////////////////////////////////////////////
      // Check the Tmu Part Number

      {
        char *p, *q;
        sprintf(msg, "%s part number: %s",
          tmu_name[tmu], TmuPartNumberString[tmu]);

        q = p = TmuPartNumberString[tmu];
        do {
          if (isdigit(*p = *q))
            p++;
        } while (*q++);
        int TmuPartNumber = atoi(TmuPartNumberString[tmu]);

        char ExpectedTmuPartNumberString[32];
        ExpectedTmuPartNumberString[31] = '\0';
        if (isQtmu) {
           strncpy(ExpectedTmuPartNumberString,
             TMU_PART_NUMBER_STRING, 31);
        }
        else if (isQtmp) {
           strncpy(ExpectedTmuPartNumberString,
             TMP_PART_NUMBER_STRING, 31);
        }
        else {
           strncpy(ExpectedTmuPartNumberString,
             "000-0000", 31);
        }

        q = p = ExpectedTmuPartNumberString;
        do {
          if (isdigit(*p = *q))
            p++;
        } while (*q++);
        int ExpectedTmuPartNumber =
          atoi(ExpectedTmuPartNumberString);

        // TMU PartNumber can fail
        tester->DLog(testID, msg, TmuPartNumber, ExpectedTmuPartNumber, ExpectedTmuPartNumber, U_INT, "", slot, TR_NO_INT);
      }

      ////////////////////////////////////////////////////////////////
      // Check the Tmu Version

      {
        sprintf(msg, "%s version: %d",
          tmu_name[tmu], tmu_version[tmu]);

        pass_overall &= tester->DLog(AUTONUM, msg, tmu_version[tmu], TMU_BOARD_MIN_VERSION, TMU_BOARD_MAX_VERSION, U_INT, "", slot, TR_NO_INT); // Can fail
      }

    } // end if (tmu_present[tmu])

  } // end "We have the right part number"

  // If a valid TMU rider card is not present consider its inputs to be not present also
  if (!tmu_present[QTMU_TMUA])
    DisqualifyTMU(QTMU_TMUA);

  if (!tmu_present[QTMU_TMUB])
    DisqualifyTMU(QTMU_TMUB);

  return pass_overall;

} // end Qtmuck_EEPROMTest()


//---------------------------------------------------------------------
// Qtmuck_IDTest
//---------------------------------------------------------------------
bool Qtmuck_IDTest(unsigned int slot)
{
  const unsigned int tmu_tubdid_offset[QTMU_RIDER_CARDS_PER_BOARD] =
    { TMUA_TUBDID, TMUB_TUBDID };
  const unsigned int tmu_turev_offset[QTMU_RIDER_CARDS_PER_BOARD] =
    { TMUA_TUREV, TMUB_TUREV };

  reg_qtmu_bdid  qtmu_bdid;
  reg_tmu_tubdid tmu_tubdid[2];
  reg_tmu_turev  tmu_turev[2];
  unsigned int  tmu;
  bool pass_overall = true;
  bool pass_test;

  //There is no need of GetIDriverPointer call, because qtmu, ovi, sba,... are 
  //global variables, initialized in TestExecApi's LoadBoardDriver(slot, driver) function
  //Qtmu *qtmu = (Qtmu*) GetIDriverPointer(TH_SLOT_QTMU);
  STISTATUS qtmuRet;

  tester->DLogTestSubtitle("qtmu_ck: ID test");

  ////////////////////////////////////////////////////////////////////
  // Check the Board ID
  ////////////////////////////////////////////////////////////////////

  qtmu_bdid.contents = 0;
  if (EVt_CONNECTED_TO_TESTER)
  {
	  qtmuRet = qtmu->ReadRegister(slot, QTMU_BDID, &qtmu_bdid.contents);
	  QtmuDcv_CheckDriverReturnValue("qtmu->ReadRegister", qtmuRet, slot);
  }
  else
	  qtmu_bdid.field.PART_NUM = QTMU_BOARD_ID;

#if 0
  if (qtmu_bdid.field.PART_NUM == QTMU_BOARD_ID) {
     isQtmu = true;
  }
  else if (qtmu_bdid.field.PART_NUM == QTMP_BOARD_ID) {
     isQtmp = true;
  }
#endif
  bool pass_id_test = (isQtmu || isQtmp);
  bool pass_fpga_test = pass_id_test;
  UINT fpga_revision = 0;

  if (pass_id_test) // Passed the board ID test
  {
    /////////////////////////////////////////////////////////////////
    // Check the QTMU FPGA revision
    /////////////////////////////////////////////////////////////////

    reg_qtmu_tmrev qtmu_tmrev;
    qtmu_tmrev.contents = 0;
    if (EVt_CONNECTED_TO_TESTER)
    {
    	qtmuRet = qtmu->ReadRegister(slot, QTMU_TMREV, &qtmu_tmrev.contents);
    	QtmuDcv_CheckDriverReturnValue("qtmu->ReadRegister", qtmuRet, slot);
    }
    else if (g_sysPhx)
    {
    	qtmu_tmrev.field.Minor_Revision = QTMPX_FPGA_MIN_REVISION;
    }
    else if (isQtmu)
    {
    	qtmu_tmrev.field.Minor_Revision = QTMU_FPGA_MIN_REVISION;
    }
    else // if (isQtmp)
    {
    	qtmu_tmrev.field.Minor_Revision = QTMP_FPGA_MIN_REVISION;
    }

    fpga_revision = qtmu_tmrev.field.Minor_Revision;
    tester->DLogTestMessage(0, "  Slot %d %s  FPGA revision : %d", slot,
      (isQtmu ? "Qtmu" : "Qtmp"), fpga_revision);

    if (g_sysPhx) {
       pass_fpga_test &= (fpga_revision >= QTMPX_FPGA_MIN_REVISION);
       pass_fpga_test &= (fpga_revision <= QTMPX_FPGA_MAX_REVISION);
    }
    else if (isQtmu) {
       pass_fpga_test &= (fpga_revision >= QTMU_FPGA_MIN_REVISION);
       pass_fpga_test &= (fpga_revision <= QTMU_FPGA_MAX_REVISION);
    }
    else // if (isQtmp)
	{
       pass_fpga_test &= (fpga_revision >= QTMP_FPGA_MIN_REVISION);
       pass_fpga_test &= (fpga_revision <= QTMP_FPGA_MAX_REVISION);
    }

  } // end Passed the board ID test

  if (pass_fpga_test) // Passed the board FPGA and ID tests
  {

    ////////////////////////////////////////////////////////////////
    // Get the TMU rider ID
    // Get and print the FPGA version
    ////////////////////////////////////////////////////////////////

    for (tmu = QTMU_TMUA; tmu <= QTMU_TMUB; tmu++)
    {
      pass_test = tmu_present[tmu];
      pass_overall &= pass_test;
      if (!tmu_present[tmu])
      {
        continue;
      }

      tmu_tubdid[tmu].contents = 0;
      if (EVt_CONNECTED_TO_TESTER)
      {
        qtmuRet = qtmu->ReadRegister(
          slot, tmu_tubdid_offset[tmu], &tmu_tubdid[tmu].contents);
        QtmuDcv_CheckDriverReturnValue("qtmu->ReadRegister", qtmuRet, slot);
      }
      else
        tmu_tubdid[tmu].field.PART_NUM = TMU_BOARD_ID;

      pass_test = (tmu_tubdid[tmu].field.PART_NUM == TMU_BOARD_ID);
      if (pass_test)
      {
        ///////////////////////////////////////////////////////////
        // Get the TMU FPGA revision
        ///////////////////////////////////////////////////////////

        tmu_turev[tmu].contents = 0;
        if (EVt_CONNECTED_TO_TESTER)
        {
          qtmuRet = qtmu->ReadRegister(slot, tmu_turev_offset[tmu], &tmu_turev[tmu].contents);
          QtmuDcv_CheckDriverReturnValue("qtmu->ReadRegister", qtmuRet, slot);
        }
        else if (isQtmp) {
          tmu_turev[tmu].field.WW_Revision = TMP_FPGA_MIN_REVISION;
        }
        else {   // assume isQtmu
          tmu_turev[tmu].field.WW_Revision = TMU_FPGA_MIN_REVISION;
        }

        tester->DLogTestMessage(0, "  Slot %d %s FPGA revision : %d",
          slot, tmu_name[tmu], tmu_turev[tmu].field.WW_Revision);
      }

    } // end for (tmu)

  } // end Passed the board FPGA and ID tests

  ///////////////////////////////////////////////////////////////////
  // Datalog everything now
  ///////////////////////////////////////////////////////////////////

  char msg[512];
  if (pass_id_test) // Passed the board ID test
  {

    /////////////////////////////////////////////////////////////////
    // Datalog the QTMU board ID
    /////////////////////////////////////////////////////////////////

	int brdId = QTMU_BOARD_ID;
//	if (g_sysPhx)
//		brdId = QTMPX_BOARD_ID;
//	else if (isQtmp)
//		brdId = QTMP_BOARD_ID;
    sprintf(msg, "%s board ID", (isQtmu ? "Qtmu" : "Qtmp"));
    pass_test = tester->DLog(0, msg, qtmu_bdid.field.PART_NUM,
                             brdId,
                             brdId,
                             U_INT, "", slot, TR_NO_INT);
    pass_overall &= pass_test;

    /////////////////////////////////////////////////////////////////
    // Datalog the QTMU FPGA revision
    /////////////////////////////////////////////////////////////////

    int minRev = 0;
    int maxRev = 255;
    if (isQtmu == true) {
       minRev = QTMU_FPGA_MIN_REVISION;
       maxRev = QTMU_FPGA_MAX_REVISION;
    }
    else if (isQtmp == true)
    {
    	if (!g_sysPhx)
    	{
    		minRev = QTMP_FPGA_MIN_REVISION;
    		maxRev = QTMP_FPGA_MAX_REVISION;
    	}
    	else
    	{
    		minRev = QTMPX_FPGA_MIN_REVISION;
    		maxRev = QTMPX_FPGA_MAX_REVISION;
    	}
    }

    sprintf(msg, "%s board FPGA revision", (isQtmu ? "Qtmu" : "Qtmp"));
    pass_test = tester->DLog(AUTONUM, msg, fpga_revision, minRev, maxRev, U_INT, "", slot, TR_NO_INT);
    pass_overall &= pass_test;

  } // end // Passed the board ID test

  if (pass_fpga_test) // Passed the board FPGA and ID tests
  {

    for (tmu = QTMU_TMUA; tmu <= QTMU_TMUB; tmu++)
    {
      int testID = 10000*(tmu+1);

      pass_test = tmu_present[tmu];
      pass_overall &= pass_test;
      if (!tmu_present[tmu])
      {
        sprintf(msg, "%s ID tests: skipped", tmu_name[tmu]);
        tester->DLog(testID, msg, 0, 0, 0, U_INT, "", slot, TR_NO_INT);
        continue;
      }

      /////////////////////////////////////////////////////////////////
      // Datalog the TMU rider ID
      /////////////////////////////////////////////////////////////////

      sprintf(msg, "%s board ID", tmu_name[tmu]);
      pass_test = tester->DLog(testID, msg, tmu_tubdid[tmu].field.PART_NUM,
                               TMU_BOARD_ID,
                               TMU_BOARD_ID,
                               U_INT, "", slot, TR_NO_INT);
      pass_overall &= pass_test;

      if (pass_test)
      {
        ///////////////////////////////////////////////////////////
        // Daltalog the TMU FPGA revision
        ///////////////////////////////////////////////////////////

        sprintf(msg, "%s FPGA revision", tmu_name[tmu]);

        int minRev = 0;
        int maxRev = 255;
        if (isQtmu) {
           minRev = TMU_FPGA_MIN_REVISION;
           maxRev = TMU_FPGA_MAX_REVISION;
        }
        else if (isQtmp) {
           minRev = TMP_FPGA_MIN_REVISION;
           maxRev = TMP_FPGA_MAX_REVISION;
        }

        pass_test = tester->DLog(AUTONUM, msg, tmu_turev[tmu].field.WW_Revision, minRev, maxRev, U_INT, "", slot, TR_NO_INT);
        pass_overall &= pass_test;
      }

      if (!pass_test)
      {
        // We've got a TMU that we don't know about ...
        // Don't bother doing any further tests on that TMU.
        tmu_present[tmu] = false;
      }

    } // end for (tmu)

  } // end Passed the board FPGA and ID tests
  else
  {
    // We have a QTMU board we don't know about. Mark both TMUs as not present, since we don't know
    // what we are talking to.
    tmu_present[QTMU_TMUA] = false;
    tmu_present[QTMU_TMUB] = false;
  }


  if (!pass_overall)
  {
    // At least one of the ID tests failed, mark the channels associated with the
    // failing boards as not available
    if (!tmu_present[QTMU_TMUA]) {
      DisqualifyTMU(QTMU_TMUA);
    }

    if (!tmu_present[QTMU_TMUB]) {
      DisqualifyTMU(QTMU_TMUB);
    }
  }

  return pass_overall;

} // end Qtmuck_IDTest()

//---------------------------------------------------------------------
// Qtmuck_DataBusTest
//---------------------------------------------------------------------
bool Qtmuck_DataBusTest(unsigned int slot)
{
  const unsigned int tmu_tutest_offset[QTMU_RIDER_CARDS_PER_BOARD] =
    { TMUA_TUTEST, TMUB_TUTEST };

  unsigned int  write_data;
  unsigned int  num_iterations;
  unsigned int  reg_offset;
  unsigned int  tmu;
  unsigned int  loop_number;
  char msg[128];
  bool pass_overall = true;
  bool pass_test;
  bool pass_tmu;
  bool pass_pattern;
  int testID;

  //There is no need of GetIDriverPointer call, because qtmu, ovi, sba,... are 
  //global variables, initialized in TestExecApi's LoadBoardDriver(slot, driver) function
  //Qtmu *qtmu = (Qtmu*) GetIDriverPointer(TH_SLOT_QTMU);
  STISTATUS qtmuRet;

  tester->DLogTestSubtitle("qtmu_ck: Data bus test");
  // First test QTMU interface

  const int QTMU_NUM_BITPATTERNS = 3;
  const char *bitPattern_name[QTMU_NUM_BITPATTERNS] = {
     "Databus sliding 1 test",
     "Databus sliding 0 test",
     "Databus checkered pattern"
  };

  const int  qtmu_Pattern_loops[QTMU_NUM_BITPATTERNS] = { 16, 16, 2 };
  const int tmuAB_Pattern_loops[QTMU_NUM_BITPATTERNS] = { 32, 32, 2 };

  pass_test = TRUE;
  reg_offset = QTMU_TEST;
  int bitPattern = 0;
  for (bitPattern = 0; bitPattern < QTMU_NUM_BITPATTERNS; bitPattern++)
  {
    testID = 1000*bitPattern;

    reg_qtmu_test write_qtmu_test;
    reg_qtmu_test read_qtmu_test;
    int num_bit_loops = qtmu_Pattern_loops[bitPattern];

    num_iterations = QTMU_CHECKER_DATA_BUS_TEST_ITERATIONS;
    switch (bitPattern)
    {
      case 0: // Sliding 1 test
      case 1: // Sliding 0 test
        break;
      case 2: // Checkered pattern
        num_iterations *= 2; // Cover both 0101 and 1010
        break;
    }

    pass_pattern = true;
    for (loop_number = 0; loop_number < num_iterations; loop_number++)
    {
      for (int bit_loop = 0; bit_loop < num_bit_loops; bit_loop++)
      {
        switch (bitPattern)
        {
          case 0: // Sliding 1 test
            write_data = 1 << bit_loop;
            break;
          case 1: // Sliding 0 test
            write_data = ~(1 << bit_loop);
            break;
          case 2: // Checkered pattern
            write_data = (bit_loop & 1) ? 0xAAAAAAAA : 0x55555555;
            break;
        }

        write_qtmu_test.contents = write_data;
        qtmuRet = qtmu->SetRegister(slot, reg_offset, write_qtmu_test.contents);
        QtmuDcv_CheckDriverReturnValue("qtmu->SetRegister", qtmuRet, slot);

        read_qtmu_test.contents = 0;
        if (EVt_CONNECTED_TO_TESTER)
        {
          qtmuRet = qtmu->ReadRegister(slot, reg_offset, &read_qtmu_test.contents);
          QtmuDcv_CheckDriverReturnValue("qtmu->ReadRegister", qtmuRet, slot);
        }
        else
          read_qtmu_test.contents = write_data;

        // Force 2 failures to test the datalog logic:
        // if (loop_number == 3) read_qtmu_test.contents = 0;
        // if (loop_number == 5) read_qtmu_test.contents = 0xffffffff;

        if (write_qtmu_test.contents != read_qtmu_test.contents)
        {
          // This datalogs failures:
          pass_pattern = FALSE;
          sprintf(msg, "%s %s: failed loop %d of %d",
            (isQtmu ? "Qtmu" : "Qtmp"),
			bitPattern_name[bitPattern], loop_number+1, num_iterations);
          tester->DLog(testID, msg, read_qtmu_test.contents,
                       write_qtmu_test.contents,
                       write_qtmu_test.contents,
                       U_HEX32, "", slot, TR_NO_INT);
        }

      } // end for (bit_loop)

    } // end for (loop_number = 0)

    pass_test &= pass_pattern;

    if (loop_number == 0)
      sprintf(msg, "%s %s: skipped",
        (isQtmu ? "Qtmu" : "Qtmp"), bitPattern_name[bitPattern]);
    else if (pass_pattern)
      sprintf(msg, "%s %s: passed %d loops",
        (isQtmu ? "Qtmu" : "Qtmp"), bitPattern_name[bitPattern], loop_number);
    else
      continue; // to next bitPattern

    // This datalogs passes and skips (failures are logged above):
    tester->DLog(testID, msg, read_qtmu_test.contents,
                 write_qtmu_test.contents,
                 write_qtmu_test.contents,
                 U_HEX32, "", slot, TR_NO_INT);
  } // end for (bitPattern)

  pass_overall &= pass_test;

  // Skip the TMU A/B tests if board interface failed
  if (!pass_test) {
    DisqualifyTMU(QTMU_TMUA); // Sets tmu_present[] = false
    DisqualifyTMU(QTMU_TMUB);
  }

  // Now test the interfaces for all present TMU rider cards

  for (tmu = QTMU_TMUA; tmu <= QTMU_TMUB; tmu++)
  {
    reg_offset = tmu_tutest_offset[tmu];

    pass_tmu = tmu_present[tmu];
    // establish passing datalog condition for skipped TMU's
    reg_tmu_tutest write_tmu_tutest; write_tmu_tutest.contents = 0;
    reg_tmu_tutest  read_tmu_tutest;  read_tmu_tutest.contents = 0;

    for (bitPattern = 0; bitPattern < QTMU_NUM_BITPATTERNS; bitPattern++)
    {
      testID = 1000*bitPattern + 10000*(tmu+1);

      int num_bit_loops = tmuAB_Pattern_loops[bitPattern];

      num_iterations = QTMU_CHECKER_DATA_BUS_TEST_ITERATIONS;
      switch (bitPattern)
      {
        case 0: // Sliding 1 test
        case 1: // Sliding 0 test
          break;
        case 2: // Checkered pattern
          num_iterations *= 2; // Cover both 0101 and 1010
          break;
      }

      pass_pattern = pass_tmu;
      for (loop_number = 0; tmu_present[tmu] && (loop_number < num_iterations); loop_number++)
      {

        for (int bit_loop = 0; bit_loop < num_bit_loops; bit_loop++)
        {
          switch (bitPattern)
          {
            case 0: // Sliding 1 test
              write_data = 1 << bit_loop;
              break;
            case 1: // Sliding 0 test
              write_data = ~(1 << bit_loop);
              break;
            case 2: // Checkered pattern
              write_data = (bit_loop & 1) ? 0xAAAAAAAA : 0x55555555;
              break;
          }
          write_tmu_tutest.contents = write_data;
          qtmuRet = qtmu->SetRegister(slot, reg_offset, write_tmu_tutest.contents);
          QtmuDcv_CheckDriverReturnValue("qtmu->SetRegister", qtmuRet, slot);

          read_tmu_tutest.contents = 0;
          if (EVt_CONNECTED_TO_TESTER)
          {
            qtmuRet = qtmu->ReadRegister(slot, reg_offset, &read_tmu_tutest.contents);
            QtmuDcv_CheckDriverReturnValue("qtmu->ReadRegister", qtmuRet, slot);
          }
          else
            read_tmu_tutest.contents = write_data;

          // Force 2 failures to test the datalog logic:
          // if (loop_number == 3) read_tmu_tutest.contents = 0;
          // if (loop_number == 5) read_tmu_tutest.contents = 0xffffffff;

          if (write_tmu_tutest.contents != read_tmu_tutest.contents)
          {
            // This datalogs failures:
            pass_pattern = FALSE;
            sprintf(msg, "%s %s: failed loop %d of %d",
              tmu_name[tmu], bitPattern_name[bitPattern], loop_number+1, num_iterations);
            tester->DLog(testID, msg, static_cast<int>(read_tmu_tutest.contents),
                         static_cast<int>(write_tmu_tutest.contents),
                         static_cast<int>(write_tmu_tutest.contents),
                         U_HEX32, "", slot, TR_NO_INT);
            // DLog overloaded with int and double params. reg_tmu_tutest.contents is unsigned long.
            // To avoid ambiguous function call error static_cast<int> is used.
          }

        } // end for (bit_loop)
      } // end for (loop_number = 0)

      pass_tmu &= pass_pattern;

      if (loop_number == 0)
        sprintf(msg, "%s %s: skipped",
          tmu_name[tmu], bitPattern_name[bitPattern]);
      else if (pass_pattern)
        sprintf(msg, "%s %s: passed %d loops",
          tmu_name[tmu], bitPattern_name[bitPattern], loop_number);
      else
        continue; // to next bitPattern

      // This datalogs passes and skips (failures are logged above):
      tester->DLog(testID, msg, static_cast<int>(read_tmu_tutest.contents),
                   static_cast<int>(write_tmu_tutest.contents),
                   static_cast<int>(write_tmu_tutest.contents),
                   U_HEX32, "", slot, TR_NO_INT);
      // DLog overloaded with int and double params. reg_tmu_tutest.contents is unsigned long.
      // To avoid ambiguous function call error static_cast<int> is used.
    } // end for (bitPattern)

    pass_overall &= pass_tmu;

    if (!pass_tmu)
      DisqualifyTMU(tmu);

  } // end for (tmu)

  reg_tmu_tutest write_thiss_tmu;
  reg_tmu_tutest write_other_tmu;
  reg_tmu_tutest read_thiss_tmu;
  reg_tmu_tutest read_other_tmu;
  int thiss_tmu = QTMU_TMUA;
  int other_tmu;
  int passed_loops;

  pass_test = (tmu_present[QTMU_TMUA] && tmu_present[QTMU_TMUB]);
  for (loop_number = 0, passed_loops = 0;
       tmu_present[QTMU_TMUA] &&
       tmu_present[QTMU_TMUB] &&
       loop_number < num_iterations;)
  {
    loop_number++;
    other_tmu = (thiss_tmu + 1) % QTMU_RIDER_CARDS_PER_BOARD;

    write_thiss_tmu.contents = (loop_number << 16) | loop_number;
    write_other_tmu.contents = ~write_thiss_tmu.contents;
    qtmuRet = qtmu->SetRegister(
      slot, tmu_tutest_offset[thiss_tmu], write_thiss_tmu.contents);
    QtmuDcv_CheckDriverReturnValue("qtmu->SetRegister", qtmuRet, slot);
    qtmuRet = qtmu->SetRegister(
      slot, tmu_tutest_offset[other_tmu], write_other_tmu.contents);
    QtmuDcv_CheckDriverReturnValue("qtmu->SetRegister", qtmuRet, slot);

    read_thiss_tmu.contents = 0;
    read_other_tmu.contents = 0;
    if (EVt_CONNECTED_TO_TESTER) {
      qtmuRet = qtmu->ReadRegister(slot,
        tmu_tutest_offset[thiss_tmu], &read_thiss_tmu.contents);
      QtmuDcv_CheckDriverReturnValue("qtmu->ReadRegister", qtmuRet, slot);
      qtmuRet = qtmu->ReadRegister(slot,
        tmu_tutest_offset[other_tmu], &read_other_tmu.contents);
      QtmuDcv_CheckDriverReturnValue("qtmu->ReadRegister", qtmuRet, slot);
    }
    else {
      read_thiss_tmu.contents = write_thiss_tmu.contents;
      read_other_tmu.contents = write_other_tmu.contents;
    }

    // Force 2 failures to test the datalog logic:
    // if (loop_number == 3) read_thiss_tmu.contents += 3;
    // if (loop_number == 5) read_other_tmu.contents += 5;

    bool pass_loop = true;
    if (read_thiss_tmu.contents != write_thiss_tmu.contents)
      pass_loop = false;
    if (read_other_tmu.contents != write_other_tmu.contents)
      pass_loop = false;

    if (pass_loop)
    {
      passed_loops++;
    }
    else // (!pass_loop)
    {
      bitPattern = QTMU_NUM_BITPATTERNS;

      // TMU A data at failure (passes are not logged)
      testID = 1000*bitPattern + 10000*(thiss_tmu+1);

      sprintf(msg, "%s data", tmu_name[thiss_tmu]);
      tester->DLog(testID, msg, static_cast<int>(read_thiss_tmu.contents),
                   static_cast<int>(write_thiss_tmu.contents),
                   static_cast<int>(write_thiss_tmu.contents),
                   U_HEX32, "", slot, TR_NO_INT);
      // DLog overloaded with int and double params. reg_tmu_tutest.contents is unsigned long.
      // To avoid ambiguous function call error static_cast<int> is used.

      // TMU B data at failure
      testID = 1000*bitPattern + 10000*(other_tmu+1);

      sprintf(msg, "%s data", tmu_name[other_tmu]);
      tester->DLog(testID, msg, static_cast<int>(read_other_tmu.contents),
                   static_cast<int>(write_other_tmu.contents),
                   static_cast<int>(write_other_tmu.contents),
                   U_HEX32, "", slot, TR_NO_INT);
      // DLog overloaded with int and double params. reg_tmu_tutest.contents is unsigned long.
      // To avoid ambiguous function call error static_cast<int> is used.

      // TMU A vs B addressing fails (passes logged below)
      sprintf(msg, "TMU A vs B addressing: fail loop %d of %d",
        loop_number, num_iterations);

      // Logs the failing loop number (1..N)
      testID = 1000*bitPattern + 10000*(3);
      tester->DLog(testID, msg, loop_number, 0, 0, U_INT, "", slot, TR_NO_INT);
    }

    pass_test &= pass_loop;
    thiss_tmu = other_tmu;

  } // for (loop_number)

  pass_overall &= pass_test;

  // TMU A+B addressing
  if (loop_number == 0)
  {
    sprintf(msg, "TMU A vs B addressing: skipped, TMU A/B failed");
    num_iterations = 0; // Let datalog pass; cause of skip was also logged (and failed)
  }
  else
  {
    if (pass_test)
      sprintf(msg, "TMU A vs B addressing: passed %d loops", loop_number);
    else
      sprintf(msg, "TMU A vs B addressing: passed %d loops out of %d",
        passed_loops, num_iterations);
  }
  // Logs the total # of passing loops
  pass_overall &= tester->DLog(testID, msg, passed_loops,
                               num_iterations,
                               num_iterations,
                               U_INT, "", slot, TR_NO_INT);

  return pass_overall;

} // end Qtmuck_DataBusTest()


//---------------------------------------------------------------------
// Qtmuck_TemperatureTest
//---------------------------------------------------------------------
bool Qtmuck_TemperatureTest(unsigned int slot)
{
  double tgt_temperature = (QTMU_CHECKER_MIN_TEMPERATURE +
                            QTMU_CHECKER_MAX_TEMPERATURE)/2.0;
  double temperature = 999.0;
  double temperature1 = 999.0;
  unsigned int  reg_offset;
  unsigned int  tmu;
  char msg[128];
  int testID = 0;

  const unsigned int tmu_eeprom_offset[QTMU_RIDER_CARDS_PER_BOARD] =
    { TMUA_TUBDEEPRM, TMUB_TUBDEEPRM };
  bool pass_overall = true;

  //There is no need of GetIDriverPointer call, because qtmu, ovi, sba,... are 
  //global variables, initialized in TestExecApi's LoadBoardDriver(slot, driver) function
  //Qtmu *qtmu = (Qtmu*) GetIDriverPointer(TH_SLOT_QTMU);

  tester->DLogTestSubtitle("qtmu_ck: Temperature test");

  double minTemper = QTMU_CHECKER_MIN_TEMPERATURE;
  double maxTemper = QTMU_CHECKER_MAX_TEMPERATURE;

  if (EVt_CONNECTED_TO_TESTER)
  {
	  if (!g_sysPhx)
	  {
		  temperature = qtmu->ReadTemperature(slot);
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
			   pass_overall = false;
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
	  sprintf(msg, "%s board temperature", (isQtmu ? "Qtmu" : "Qtmp"));
	  tester->DLog(testID, msg, temperature, minTemper, maxTemper, U_deg_C, "", slot, TR_NO_INT);
	  testID += 1000;
  }
  else
  {
	  sprintf(msg, "Qtmp board output temperature sensor");
	  tester->DLog(testID, msg, temperature, minTemper, maxTemper, U_deg_C, "", slot, TR_NO_INT);
	  testID += 1000;

	  sprintf(msg, "Qtmp board input temperature sensor");
	  tester->DLog(testID, msg, temperature1, minTemper, maxTemper, U_deg_C, "", slot, TR_NO_INT);
	  testID += 1000;
  }

  for (tmu = QTMU_TMUA; tmu <= QTMU_TMUB; tmu++)
  {
	  reg_offset = tmu_eeprom_offset[tmu];

	  if (!tmu_present[tmu]) {
		  sprintf(msg, "%s temperature: skipped", tmu_name[tmu]);
		  temperature = 0.0;
		  testID = 10000*(tmu+1);
		  minTemper = 0.0;
		  maxTemper = 0.0;
	  }
	  else
	  {
		  sprintf(msg, "%s temperature", tmu_name[tmu]);
		  if (EVt_CONNECTED_TO_TESTER)
			  temperature = qtmu->ReadTemperature(slot, 1, reg_offset);
		  minTemper = QTMU_CHECKER_MIN_TEMPERATURE;
		  maxTemper = QTMU_CHECKER_MAX_TEMPERATURE;
	  }
	  pass_overall &= tester->DLog(testID, msg, temperature,
			  minTemper,
			  maxTemper,
			  U_deg_C, "", slot, TR_NO_INT);
	  testID += 1000;

  } // end for (tmu)

  return pass_overall;

} // end Qtmuck_TemperatureTest()


void Qtmuck_MemoryWrite(UINT slot, UINT tmu, UINT addrDiv4, ULONG data[4])
{
  // Print the write data:
  // printf("W: %08x %08x %08x %08x %08x\n",
  //   addrDiv4, data[0], data[1], data[2], data[3]);

  //There is no need of GetIDriverPointer call, because qtmu, ovi, sba,... are 
  //global variables, initialized in TestExecApi's LoadBoardDriver(slot, driver) function
  //Qtmu *qtmu = (Qtmu*) GetIDriverPointer(TH_SLOT_QTMU);
  STISTATUS qtmuRet;

  qtmuRet = qtmu->SetRegister(slot, tmu_tumemdat_offset[tmu][0], data[0]);
  QtmuDcv_CheckDriverReturnValue("qtmu->ReadRegister", qtmuRet, slot);
  qtmuRet = qtmu->SetRegister(slot, tmu_tumemdat_offset[tmu][1], data[1]);
  QtmuDcv_CheckDriverReturnValue("qtmu->ReadRegister", qtmuRet, slot);
  qtmuRet = qtmu->SetRegister(slot, tmu_tumemdat_offset[tmu][2], data[2]);
  QtmuDcv_CheckDriverReturnValue("qtmu->ReadRegister", qtmuRet, slot);
  qtmuRet = qtmu->SetRegister(slot, tmu_tumemdat_offset[tmu][3], data[3]);
  QtmuDcv_CheckDriverReturnValue("qtmu->ReadRegister", qtmuRet, slot);
  
  reg_tmu_tumemaddr tumemaddr;
  tumemaddr.contents = 0;
  tumemaddr.field.WP1  = 1;
  tumemaddr.field.cmd  = TMU_MEMADDR_WRITE;
  tumemaddr.field.WP3  = 1;
  tumemaddr.field.addr = addrDiv4;
  qtmuRet = qtmu->SetRegister(slot, tmu_tumemaddr_offset[tmu], tumemaddr.contents);
  QtmuDcv_CheckDriverReturnValue("qtmu->ReadRegister", qtmuRet, slot);

} // end Qtmuck_MemoryWrite()


void Qtmuck_MemoryRead(UINT slot, UINT tmu, UINT addrDiv4, UINT (&p_data)[4])
{
  reg_tmu_tumemaddr tumemaddr;
  tumemaddr.contents   = 0;
  tumemaddr.field.WP1  = 1;
  tumemaddr.field.cmd  = TMU_MEMADDR_READ;
  tumemaddr.field.WP3  = 1;
  tumemaddr.field.addr = addrDiv4;

  //There is no need of GetIDriverPointer call, because qtmu, ovi, sba,... are 
  //global variables, initialized in TestExecApi's LoadBoardDriver(slot, driver) function
  //Qtmu *qtmu = (Qtmu*) GetIDriverPointer(TH_SLOT_QTMU);
  STISTATUS qtmuRet;

  qtmuRet = qtmu->SetRegister(slot, tmu_tumemaddr_offset[tmu], tumemaddr.contents);
  QtmuDcv_CheckDriverReturnValue("qtmu->SetRegister", qtmuRet, slot);

  reg_tmu_tumemdat tumemdat;
  tumemdat.contents = 0;
  for (int i = 0; i < 4; i++)
  {
    qtmuRet = qtmu->ReadRegister(slot, tmu_tumemdat_offset[tmu][i], &tumemdat.contents);
    QtmuDcv_CheckDriverReturnValue("qtmu->ReadRegister", qtmuRet, slot);
    p_data[i] = tumemdat.field.dat;
  }

  // Print the actual data:
  // printf("R: %08x %08x %08x %08x %08x\n",
  //   addrDiv4, p_data[0], p_data[1], p_data[2], p_data[3]);

} // end Qtmuck_MemoryRead()


bool Qtmuck_MemoryCompare(
  int &testID, 
  UINT slot, UINT tmu, UINT addrDiv4, UINT expectData[4])
{
  UINT actualData[4];
  Qtmuck_MemoryRead(slot, tmu, addrDiv4, actualData);
  bool pass_test = true;

  // Print the expect data:
  // printf("E: %08x %08x %08x %08x %08x\n",
  //   addrDiv4, expectData[0], expectData[1], expectData[2], expectData[3]);

  for (int i = 0; i < 4; i++)
  {
    char msg[128];
    UINT addr = 4*addrDiv4 + i;
    sprintf(msg, "%s Memory addr 0x%08x (%d)",
      tmu_name[tmu], addr, addr);
    pass_test &= tester->DLog(testID, msg, static_cast<int>(actualData[i]),
                              static_cast<int>(expectData[i]),
                              static_cast<int>(expectData[i]),
                              U_HEX32, "", slot, TR_NO_INT);
    // DLog overloaded with int and double params. actualData[i] is unsigned int.
    // To avoid ambiguous function call error static_cast<int> is used.
    testID += 1000;
  }

  return pass_test;

} // end Qtmuck_MemoryCompare()


//---------------------------------------------------------------------
// Qtmuck_MemoryTest
//---------------------------------------------------------------------
bool Qtmuck_MemoryTest(unsigned int  slot)
{
  unsigned int  tmu;
  bool pass_overall = true;
  bool pass_test = true;
  char msg[128];
  int testID;
  tester->DLogTestSubtitle("qtmu_ck: Memory test");

  bool skip_tmu[2] = { false, false };
  const char *skip_msg_fmt = "%s";

  for (tmu = QTMU_TMUA; tmu <= QTMU_TMUB; tmu++)
  {
    if (!tmu_present[tmu]) {
      skip_tmu[tmu] = true;
      skip_msg_fmt = "%s External memory test skipped (%s not present)";
    }
    else if (!EVt_CONNECTED_TO_TESTER)
    {
      skip_tmu[tmu] = true;
      skip_msg_fmt = "%s External memory test skipped (simulation)";
    }

  } // end for (tmu)

  UINT addr_div4;
  UINT last_div4 = QTMU_CHECKER_MEMORY_SIZE/4 - 1;
  UINT walk_bit;

  ////////////////////////////////////////////////////////////////////
  // First  pattern; walk a 1 across the address,
  //                 walk a 1 across the data
  ////////////////////////////////////////////////////////////////////

  int pattern = 1;
  for (tmu = QTMU_TMUA; tmu <= QTMU_TMUB; tmu++)
  { // pattern 1 write loop

    if (!skip_tmu[tmu])
    {
      walk_bit = 0;
      while ((!RESET_PUSHED) &&
             (walk_bit < last_div4))
      {
        // Walk a "1" in the (address/4) field starting at 0 (0, 1, 2, 4, 8 ...)
        addr_div4 = walk_bit;

        if (walk_bit == 0)
          walk_bit = 1;
        else
          walk_bit = walk_bit << 1;

        // Walk a "1" in the data field starting at 1 (1, 2, 4, 8, 16 ...)
        ULONG expectData[4];
        expectData[0] = walk_bit;
        expectData[1] = walk_bit <<  1;
        expectData[2] = walk_bit <<  9;
        expectData[3] = walk_bit << 10;
        Qtmuck_MemoryWrite(slot, tmu, addr_div4, expectData);

      } // end for (addr_div4)
    } // end if (!skip_tmu[tmu])

  } // end for (tmu) ... pattern 1 write loop


  for (tmu = QTMU_TMUA; tmu <= QTMU_TMUB; tmu++)
  { // pattern 1 read loop

    pass_test = true;

    testID = 100000*pattern + 10000*(tmu+1);
    tester->DLogTestMessage(0, "%s Walking 1 pattern",
      tmu_name[tmu]);

    if (skip_tmu[tmu])
    {
      sprintf(msg, skip_msg_fmt, tmu_name[tmu], tmu_name[tmu]);
      tester->DLog(testID, msg, false, 0, 0, U_INT, "", slot, TR_NO_INT);
    }
    else
    {
      walk_bit = 0;
      while ((!RESET_PUSHED) &&
             (walk_bit < last_div4))
      {
        // Walk a "1" in the (address/4) field starting at 0 (0, 1, 2, 4, 8 ...)
        addr_div4 = walk_bit;

        if (walk_bit == 0)
          walk_bit = 1;
        else
          walk_bit = walk_bit << 1;

        UINT expectData[4];
        expectData[0] = walk_bit;
        expectData[1] = walk_bit <<  1;
        expectData[2] = walk_bit <<  9;
        expectData[3] = walk_bit << 10;

        pass_test &= Qtmuck_MemoryCompare(testID, slot, tmu, addr_div4, expectData);

      } // end for (addr_div4)

    } // end if (!skip_tmu[tmu])

    pass_overall &= pass_test;

  } // end for (tmu) ... pattern 1 read loop

  ////////////////////////////////////////////////////////////////////
  // Second pattern; walk a 1 across the address,
  //                 walk a 0 across the data
  ////////////////////////////////////////////////////////////////////

  pattern = 2;
  for (tmu = QTMU_TMUA; tmu <= QTMU_TMUB; tmu++)
  { // pattern 2 write loop

    if (!skip_tmu[tmu])
    {
      walk_bit = 0;
      while ((!RESET_PUSHED) &&
             (walk_bit < last_div4))
      {
        // Walk a "1" in the (address/4) field starting at 0 (0, 1, 2, 4, 8 ...)
        addr_div4 = walk_bit;

        if (walk_bit == 0)
          walk_bit = 1;
        else
          walk_bit = walk_bit << 1;

        // Walk a "0" in the data field starting at top address - 1
        // 0xfffe, 0xfffd, 0xfffb, 0xfff7, 0xffef ...
        ULONG expectData[4];
        expectData[0] = 0xffffffff ^ (walk_bit      );
        expectData[1] = 0xffffffff ^ (walk_bit <<  1);
        expectData[2] = 0xffffffff ^ (walk_bit <<  9);
        expectData[3] = 0xffffffff ^ (walk_bit << 10);
        Qtmuck_MemoryWrite(slot, tmu, addr_div4, expectData);

      } // end for (addr_div4)
    } // end if (!skip_tmu[tmu])

  } // end for (tmu) .. pattern 2 write loop


  for (tmu = QTMU_TMUA; tmu <= QTMU_TMUB; tmu++)
  { // pattern 2 read loop

    pass_test = true;

    testID = 100000*pattern + 10000*(tmu+1);
    tester->DLogTestMessage(0, "%s Walking 0 pattern",
      tmu_name[tmu]);

    if (skip_tmu[tmu])
    {
      sprintf(msg, skip_msg_fmt, tmu_name[tmu], tmu_name[tmu]);
      tester->DLog(testID, msg, false, 0, 0, U_INT, "", slot, TR_NO_INT);
    }
    else
    {
      walk_bit = 0;
      while ((!RESET_PUSHED) &&
             (walk_bit < last_div4))
      {
        // Walk a "1" in the (address/4) field starting at 0 (0, 1, 2, 4, 8 ...)
        addr_div4 = walk_bit;

        if (walk_bit == 0)
          walk_bit = 1;
        else
          walk_bit = walk_bit << 1;

        // Walk a "0" in the data field starting at all 1's
        // 0xfffffffe, 0xfffffffd ... 0xdfffffff, 0x7fffffff
        UINT expectData[4];
        expectData[0] = 0xffffffff ^ (walk_bit      );
        expectData[1] = 0xffffffff ^ (walk_bit <<  1);
        expectData[2] = 0xffffffff ^ (walk_bit <<  9);
        expectData[3] = 0xffffffff ^ (walk_bit << 10);

        pass_test &= Qtmuck_MemoryCompare(testID, slot, tmu, addr_div4, expectData);

      } // end for (addr_div4)

    } // end if (!skip_tmu[tmu])

    pass_overall &= pass_test;

  } // end for (tmu) ... pattern 2 read loop


  return pass_overall;

} // end Qtmuck_MemoryTest()

