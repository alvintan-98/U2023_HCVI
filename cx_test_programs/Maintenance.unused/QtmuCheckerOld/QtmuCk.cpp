//---------------------------------------------------------------------------------------------------------------------
// QtmuCk.cpp
//---------------------------------------------------------------------------------------------------------------------
// Revision History:
// 2006-09-06 Rev 1
// 2006-05-10 cheil & HoaiVo Created.
// 2007-04-17 Version 1.0.0  
// 2007-04-17 Version 1.0.1 modified hysteresis trigger 
// 2007-04-9 Version 1.1.0 modified for eco 
// 2009-04-10 Version 1.1.1 modified 25vaccompensation and highvoltageleakage
// 2009-04-15 Version 1.1.2 modified all limits to match with qtmu_ck
// 2009-03-16 Stop using tester->setFailed(), it does not do what its name says,
//            and it messes up the datalogger.
//---------------------------------------------------------------------------------------------------------------------


//------------------------------------------------------------------
// INCLUDES
//---------------------------------------------------------------------------------------------------------------------
#include "StdAfx.h"
#include <math.h>
#include <limits.h>

#include "TestExecApi.h"
#include "LbSupport.h"

#include "QtmuCk.h"
#include "QtmuCkGlobal.h"

#include "Qtmu/QtmuBoard.h"
#include "Qtmu/QtmuIDriver.h"

#include "Chicklet.h"
#include "Multipliers.h"        // For ns

//---------------------------------------------------------------------------------------------------------------------
// DEFINES
//---------------------------------------------------------------------------------------------------------------------
#define APPLICATION   "QTMU Checker"



//---------------------------------------------------------------------------------------------------------------------
// CALLS
//---------------------------------------------------------------------------------------------------------------------
//---------------------------------------------------------------------------------------------------------------------
// ShowTraceMessage
//---------------------------------------------------------------------------------------------------------------------
void ShowTraceMessage(const char *format, ...)
{
   // local variables
   va_list args;
   char str[1000];

   // prepare string
   va_start(args, format);
   vsprintf(str, format, args);
   va_end(args);

   // show message
   TraceMessage(str, MESSAGE_TYPE_INFO);

   // log message
   tester->DLogTestMessage(0, str);
}


//---------------------------------------------------------------------------------------------------------------------
// QtmuCk
//Version 1.0.3 Work for R15.3.1 and up
//---------------------------------------------------------------------------------------------------------------------
bool QtmuCk(UINT slot)
{
   QtmuBoard *qtmuBoard;
   StiViBoard *oviBoard;
   unsigned int sbaSlot;
   unsigned int oviSlot;
   bool passTest = true;
   unsigned int tmu;
   unsigned int channel;
   eQtmuPath path;
   eQtmuFilter filter;

   tester->DLogTestMessage(0, "QTMU/QTMP Software Version 1.1.2");
   // initial log
   tester->DLog(1, "QTMU Checker Initialization ", TRUE, TRUE, TRUE,
                U_BOOL, "", slot, 0);

   // change DLOG mode to immediate for in-house testing ???
   if (tester->GetGParmBool(FACTORY_TEST_MODE))
      tester->DLogMode(DLOG_MODE_IMMEDIATE);

   // initialize ovi
   sbaSlot = SbaSlotForCageSlot(slot);
   oviSlot = OviSlotForCageSlot(slot);
   oviBoard = (StiViBoard *) ovi->GetBoard(oviSlot);
   if (!oviBoard || ovi->BoardInit(oviSlot) != STISTATUS_OK) {
      tester->DLogTestMessage(1, "Ovi Driver, Hardware Initialization Failure");
      passTest = false;
   }
   // initialize sba
   sba->BoardInit(sbaSlot);

   // initialize qtmu
   qtmuBoard = (QtmuBoard *) qtmu->GetBoard(slot);

   if (!qtmuBoard || qtmu->BoardInit(slot) != STISTATUS_OK) {
      tester->DLogTestMessage(1, "Qtmu Driver, Hardware Initialization Failure");
      passTest = false;
   }
   WaitmSec(10);                // This delay is needed to make StepBus2 work.  Should not be necessary.

   for (tmu = QTMU_TMUA; tmu < QTMU_RIDER_CARDS_PER_BOARD; tmu++)
      tmu_present[tmu] = true;

   for (channel = QTMU_SIGNAL1_A; channel <= QTMU_TRIGGER4; channel++) {
      DirectPathConnectivity[channel] = true;
      for (path = IndirectPath; path <= BufferedPath_100V; path++) {
         for (filter = Filter100KHz; filter <= Filter10MHz; filter++) {
            FilteredPathConnectivity[channel][path][filter] = true;
         }
      }
   }

   return passTest;
}


//---------------------------------------------------------------------------------------------------------------------
// QtmuForceAllTests
//---------------------------------------------------------------------------------------------------------------------
bool QtmuForceAllTests()
{
   ForceAll = true;
   return true;
}

//---------------------------------------------------------------------------------------------------------------------
// QtmuEEPROMTest
//---------------------------------------------------------------------------------------------------------------------
bool QtmuEEPROMTest(UINT slot)
{
   StiFlashHeader eeprom;
   char msg[512];
   reg_qtmu_bdctrl qtmu_bdctl;
   BOOL pass = TRUE;
   bool glopass = true;
   BOOL passB = TRUE;
   BOOL passA = TRUE;
   qtmu_bdctl.contents = 0;
#define TMP_PART_NUMBER_STRING     "956-1108"
#define QTMP_PART_NUMBER_STRING     "974-1111"
   // initial log
   tester->
       DLogTestMessage
       (0, "QTMU ID EEprom Read Test ... QTMU connected to slot %d", slot);

   // Read the QTMU eeprom
   pass = (qtmu->ReadEEPromHeader(slot, eeprom) == STISTATUS_OK);
   bool isQtmu = pass
       && !strcmp(eeprom.GetPartNumber(), QTMU_PART_NUMBER_STRING);
   bool isQtmp = pass
       && !strcmp(eeprom.GetPartNumber(), QTMP_PART_NUMBER_STRING);
   pass = isQtmu || isQtmp;
   if (isQtmu)
      LbLogHeader(slot, "QTMU", eeprom);
   else if (isQtmp)
      LbLogHeader(slot, "QTMP", eeprom);
   else {
      glopass = false;
      sprintf(msg, "Could not read QTMU/QTMP eeprom");
      tester->DLogFailMessage(slot, 0, AUTONUM, msg,
                              "Skipping EEprom test");
   }

   if (glopass) {
      // Now check if we have the TMU cards we are supposed to have
      qtmu->ReadRegister(slot, QTMU_BDCTRL, &qtmu_bdctl.contents);
      // First check if TMU A is present
      tmu_present[QTMU_TMUA] = (qtmu_bdctl.field.BD_PRESENT & 6) != 0;
      passA = tester->DLog(QTMU_CHECKER_EEPROM_TEST_NUMBER + 10,
                           "TMU A rider card present ",
                           tmu_present[QTMU_TMUA], true, true, U_BOOL, "",
                           slot, 0);

      if (passA) {
         // We have something in the TMU-A connector... Try to read its EEPROM
         passA =
             (qtmu->ReadEEPromHeader(slot, eeprom, TMUA_TUBDEEPRM) ==
              STISTATUS_OK);
         passA = ((!strcmp(eeprom.GetPartNumber(), TMU_PART_NUMBER_STRING))
                  ||
                  (!strcmp
                   (eeprom.GetPartNumber(), TMP_PART_NUMBER_STRING)));
         if (!passA) {
            glopass = false;
            sprintf(msg, "Part Number Mismatch");
            tester->DLogFailMessage(slot, 0, AUTONUM, "TMU A", msg);
         }
         tester->
             DLogTestMessage
             (1, "TMU A part number          %s - %s     Revision %s",
              eeprom.GetPartNumber(), eeprom.GetBoardVersion(),
              eeprom.GetBoardRevision());
         tester->DLogTestMessage(1, "TMU A serial number        %s ",
                                 eeprom.GetSerialNumber());
      }
      // Now check if TMU B is present
      tmu_present[QTMU_TMUB] = (qtmu_bdctl.field.BD_PRESENT & 2) != 0;
      passB = tester->DLog(QTMU_CHECKER_EEPROM_TEST_NUMBER + 20,
                           "TMU B rider card present ",
                           tmu_present[QTMU_TMUB], true, true, U_BOOL, "",
                           slot, 0);

      if (passB) {
         // We have something in the TMU-B connector... Try to read its EEPROM
         passB =
             (qtmu->ReadEEPromHeader(slot, eeprom, TMUB_TUBDEEPRM) ==
              STISTATUS_OK);
         passB = ((!strcmp(eeprom.GetPartNumber(), TMU_PART_NUMBER_STRING))
                  ||
                  (!strcmp
                   (eeprom.GetPartNumber(), TMP_PART_NUMBER_STRING)));
         if (!passB) {
            glopass = false;
            sprintf(msg, "Part Number Mismatch");
            tester->DLogFailMessage(slot, 0, AUTONUM, "TMU B", msg);
         }
         tester->
             DLogTestMessage
             (1, "TMU B part number         %s - %s     Revision %s",
              eeprom.GetPartNumber(), eeprom.GetBoardVersion(),
              eeprom.GetBoardRevision());
         tester->DLogTestMessage(1, "TMU B serial number       %s ",
                                 eeprom.GetSerialNumber());
      }
   }
   // If a valid TMU rider card is not present consider its inputs to be not present also
   if (!tmu_present[QTMU_TMUA]) {
      DisqualifyTMU(QTMU_TMUA);
   }

   if (!tmu_present[QTMU_TMUB]) {
      DisqualifyTMU(QTMU_TMUB);
   }

   pass = (tmu_present[QTMU_TMUA] && tmu_present[QTMU_TMUB] && glopass);

   // log result
   const char *testName = QTMU_CHECKER_EEPROM_TEST_NAME;
   if (!pass) {
      tester->DLogFailMessage(slot, 0, AUTONUM, testName, "FAILED");
   } else {
      tester->DLogTestMessage(0, "Slot %d - %s PASSED", slot, testName);
   }

   return pass ? true : false;
}


//---------------------------------------------------------------------------------------------------------------------
// QtmuIDTest
//---------------------------------------------------------------------------------------------------------------------
bool QtmuIDTest(UINT slot)
{
   reg_qtmu_bdid qtmu_bdid;
   reg_qtmu_tmrev qtmu_tmrev;
   reg_tmu_tubdid tmu_tubdid;
   reg_tmu_turev tmu_turev;
   BOOL pass_test = TRUE;
   BOOL pass_overall = TRUE;

   // initial log
   tester->DLog(QTMU_CHECKER_ID_TEST_NUMBER, QTMU_CHECKER_ID_TEST_NAME,
                TRUE, TRUE, TRUE, U_BOOL, "", slot, 0);

   qtmu->ReadRegister(slot, QTMU_BDID, &qtmu_bdid.contents);
   pass_test &= tester->DLog(QTMU_CHECKER_ID_TEST_NUMBER + 1,
                             "QTMU board ID ", qtmu_bdid.field.PART_NUM,
                             QTMU_BOARD_ID, QTMU_BOARD_ID, U_INT, "", slot,
                             0);
   pass_overall &= pass_test;

   if (pass_test) {
      // Check the QTMU FPGA revision
      qtmu->ReadRegister(slot, QTMU_TMREV, &qtmu_tmrev.contents);
      pass_test &= tester->DLog(QTMU_CHECKER_ID_TEST_NUMBER + 2,
                                "QTMU FPGA revision ",
                                qtmu_tmrev.field.Minor_Revision,
                                QTMU_FPGA_MIN_REVISION,
                                QTMU_FPGA_MAX_REVISION, U_INT, "", slot,
                                0);
      pass_overall &= pass_test;
   }

   if (pass_overall) {
      if (tmu_present[QTMU_TMUA]) {
         // TMU A is present. Check if it is the right id
         qtmu->ReadRegister(slot, TMUA_TUBDID, &tmu_tubdid.contents);
         pass_test &= tester->DLog(QTMU_CHECKER_ID_TEST_NUMBER + 11,
                                   "TMU A board ID ",
                                   tmu_tubdid.field.PART_NUM, TMU_BOARD_ID,
                                   TMU_BOARD_ID, U_INT, "", slot, 0);
         pass_overall &= pass_test;

         if (pass_test) {
            // Verify that we have a valid FPGA version
            qtmu->ReadRegister(slot, TMUA_TUREV, &tmu_turev.contents);
            pass_test &= tester->DLog(QTMU_CHECKER_ID_TEST_NUMBER + 12,
                                      "TMU A FPGA revision ",
                                      tmu_turev.field.WW_Revision,
                                      TMU_FPGA_MIN_REVISION,
                                      TMU_FPGA_MAX_REVISION, U_INT, "",
                                      slot, 0);
            pass_overall &= pass_test;
         }
         if (!pass_test) {
            // We've got a TMU that we don't know about it... Don't bother doing any further tests on that TMU.
            tmu_present[QTMU_TMUA] = FALSE;
         }
      }

      if (tmu_present[QTMU_TMUB]) {
         // TMU B is present. Check if it is the right id
         qtmu->ReadRegister(slot, TMUB_TUBDID, &tmu_tubdid.contents);
         pass_test &= tester->DLog(QTMU_CHECKER_ID_TEST_NUMBER + 21,
                                   "TMU B board ID ",
                                   tmu_tubdid.field.PART_NUM, TMU_BOARD_ID,
                                   TMU_BOARD_ID, U_INT, "", slot, 0);
         pass_overall &= pass_test;

         if (pass_test) {
            // Verify that we have a valid FPGA version
            qtmu->ReadRegister(slot, TMUB_TUREV, &tmu_turev.contents);
            pass_test &= tester->DLog(QTMU_CHECKER_ID_TEST_NUMBER + 22,
                                      "TMU B FPGA revision ",
                                      tmu_turev.field.WW_Revision,
                                      TMU_FPGA_MIN_REVISION,
                                      TMU_FPGA_MAX_REVISION, U_INT, "",
                                      slot, 0);

            pass_overall &= pass_test;
         }

         if (!pass_test) {
            // We've got a TMU that we don't know about it... Don't bother doing any further tests on that TMU.
            tmu_present[QTMU_TMUB] = FALSE;
         }
      }
   } else {
      // We have a QTMU board we don't know about. Mark both TMUs as not present, since we don't know
      // what we are talking to.
      tmu_present[QTMU_TMUA] = FALSE;
      tmu_present[QTMU_TMUB] = FALSE;
   }


   if (!pass_overall) {
      // In case some of the ID tests failed, mark the channels associated with the 
      // failing boards as not available
      if (!tmu_present[QTMU_TMUA]) {
         DisqualifyTMU(QTMU_TMUA);
      }

      if (!tmu_present[QTMU_TMUB]) {
         DisqualifyTMU(QTMU_TMUB);
      }
   }
   // log result
   const char *testName = QTMU_CHECKER_ID_TEST_NAME;
   if (!pass_overall) {
      tester->DLogFailMessage(slot, 0, AUTONUM, testName, "FAILED");
   } else {
      tester->DLogTestMessage(0, "Slot %d - %s PASSED", slot, testName);
   }

   return pass_overall ? true : false;
}

//---------------------------------------------------------------------------------------------------------------------
// QtmuDataBusTest
// Checking out QTMU Data Bus
// Checking out TMUA Data Bus
// Checking out TMUB Data Bus
//---------------------------------------------------------------------------------------------------------------------
bool QtmuDataBusTest(UINT slot)
{
   reg_tmu_tutest write_tmu_tutest;
   reg_tmu_tutest read_tmu_tutest;
   reg_qtmu_test write_qtmu_test;
   reg_qtmu_test read_qtmu_test;
   char *tmu_name[QTMU_RIDER_CARDS_PER_BOARD] = { "TMU A", "TMU B" };
   unsigned int tmu_tutest_offset[QTMU_RIDER_CARDS_PER_BOARD] =
       { TMUA_TUTEST, TMUB_TUTEST };
   unsigned long count, loopdata;
   unsigned int tmu;
   unsigned int bit_shift;
   unsigned int i;
   char msg[1028];
   BOOL pass_test = TRUE;
   BOOL pass_tmu = TRUE;
   BOOL pass_overall = TRUE;
   BOOL board_option = TRUE;
   BOOL Write_loop = TRUE;
   BOOL debug = TRUE;
   BOOL option = TRUE;
   BOOL option_loop = TRUE;

   // initial log
   tester->DLog(QTMU_CHECKER_DATA_BUS_TEST_NUMBER,
                QTMU_CHECKER_DATA_BUS_TEST_NAME, TRUE, TRUE, TRUE, U_BOOL,
                "", slot, 0);

   // First test QTMU interface

   // Sliding 1 test

   for (i = 0; pass_test && (i < QTMU_CHECKER_DATA_BUS_TEST_ITERATIONS);
        i++) {
      for (bit_shift = 0; bit_shift < 16; bit_shift++) {
         write_qtmu_test.contents = 1 << bit_shift;
         qtmu->SetRegister(slot, QTMU_TEST, write_qtmu_test.contents);
         qtmu->ReadRegister(slot, QTMU_TEST, &read_qtmu_test.contents);

         if (write_qtmu_test.contents != read_qtmu_test.contents) {
            pass_test = FALSE;
            sprintf(msg,
                    "Expected     0x%x           Actual      0x%x           FAILED",
                    write_qtmu_test.contents, read_qtmu_test.contents);
            tester->DLogFailMessage(slot, 0, AUTONUM, "QTMU DataBus", msg);
         }
      }
   }

   if (pass_test) {
      tester->DLogTestMessage(0, "Sliding 1  QTMU %s             Passed ",
                              QTMU_CHECKER_DATA_BUS_TEST_NAME);
   } else {
      pass_overall = FALSE;
      tester->DLogTestMessage(0, "Sliding 1  QTMU %s             Failed ",
                              QTMU_CHECKER_DATA_BUS_TEST_NAME);
   }




   // QTMU Sliding 0 test
   pass_test = TRUE;
   for (i = 0; pass_test && (i < QTMU_CHECKER_DATA_BUS_TEST_ITERATIONS);
        i++) {
      for (bit_shift = 0; bit_shift < 16; bit_shift++) {
         write_qtmu_test.contents = 0xFFFFFFFF & (~(1 << bit_shift));
         qtmu->SetRegister(slot, QTMU_TEST, write_qtmu_test.contents);
         qtmu->ReadRegister(slot, QTMU_TEST, &read_qtmu_test.contents);
         if (write_qtmu_test.contents != read_qtmu_test.contents) {
            pass_test = FALSE;
            sprintf(msg,
                    "Expected     0x%x           Actual      0x%x           FAILED",
                    write_qtmu_test.contents, read_qtmu_test.contents);
            tester->DLogFailMessage(slot, 0, AUTONUM, "QTMU DataBus", msg);
         }
      }
   }
   if (pass_test) {
      tester->DLogTestMessage(0, "Sliding 0 test QTMU %s        Passed ",
                              QTMU_CHECKER_DATA_BUS_TEST_NAME);
   } else {
      pass_overall = FALSE;
      tester->DLogTestMessage(0, "Sliding 0 test QTMU %s        Failed ",
                              QTMU_CHECKER_DATA_BUS_TEST_NAME);
   }

   pass_overall &= pass_test;

//*********************************************
//THIS SECTION IS FOR TROUBLE SHOOTING
//option (1) ^ Pass (1) = 0
//option (0) ^ Pass (0) = 0
//Debug = by default = False

   debug = tester->GetParmBool("DEBUG_LOOP");
   option = tester->GetParmBool("TEST_OPTION");
   board_option = tester->GetParmBool("BOARD_TYPE");
   Write_loop = tester->GetParmBool("WRITE_READ");
   option_loop = option ^ pass_overall;
   if (!option_loop && !board_option) {
      qtmu->SetRegister(slot, QTMU_TEST, (unsigned long) 0xFFFFFFFF);
      while (debug) {
         if (Write_loop) {
            qtmu->SetRegister(slot, QTMU_TEST, (unsigned long) 0xFFFFFFFF);
            WaitmSec(5);
         } else {
            qtmu->ReadRegister(slot, QTMU_TEST, &loopdata);
            WaitmSec(5);
         }
      }
   }
   // log result
   const char *testName = QTMU_CHECKER_DATA_BUS_TEST_NAME " All Tests";
   if (!pass_overall) {
      tester->DLogFailMessage(slot, 0, AUTONUM, testName, "FAILED");
   } else {
      tester->DLogTestMessage(0, "Slot %d - %s PASSED", slot, testName);
   }

// Test TMU Data Bus 
   tester->DLogTestMessage(0, "TMU %s                 ",
                           QTMU_CHECKER_DATA_BUS_TEST_NAME);
   // Only test TMU interfaces if QTMU interface passed the test
   if (pass_overall) {
      // TMU Sliding 1 test
      //   pass_test = TRUE;
      for (tmu = QTMU_TMUA; tmu < QTMU_RIDER_CARDS_PER_BOARD; tmu++) {
         pass_test = TRUE;
         if (tmu_present[tmu]) {
            for (i = 0;
                 pass_test && (i < QTMU_CHECKER_DATA_BUS_TEST_ITERATIONS);
                 i++) {
               for (bit_shift = 0; bit_shift < 32; bit_shift++) {
                  write_tmu_tutest.contents = 1 << bit_shift;
                  //if(tmu_tutest_offset[1] != 0x0152 )
                  //      tmu_tutest_offset[1] = 0x0152;
                  qtmu->SetRegister(slot, tmu_tutest_offset[tmu],
                                    write_tmu_tutest.contents);

                  qtmu->SetDebugFlag(true);
                  qtmu->ReadRegister(slot, tmu_tutest_offset[tmu],
                                     &read_tmu_tutest.contents);
                  qtmu->SetDebugFlag(false);
                  if (write_tmu_tutest.contents !=
                      read_tmu_tutest.contents) {
                     pass_test = FALSE;

                     sprintf(msg,
                             "Expected     0x%lx           Actual      0x%lx           FAILED",
                             write_tmu_tutest.contents,
                             read_tmu_tutest.contents);
                     tester->DLogFailMessage(slot, 0, AUTONUM,
                                             "TMU A DataBus", msg);
                  }
               }
            }

            // log result
            const char *testName =
                QTMU_CHECKER_DATA_BUS_TEST_NAME " Sliding 1";
            if (!pass_test) {
               tester->DLogFailMessage(slot, 0, AUTONUM, testName,
                                       "FAILED");
            } else {
               tester->DLogTestMessage(0, "Slot %d - %s PASSED", slot,
                                       testName);
            }

            //pass_overall &= pass_test;
            //if (pass_test) 
            pass_tmu &= pass_test;

            // TMU Sliding 0 test
            pass_test = TRUE;
            for (i = 0;
                 pass_test && (i < QTMU_CHECKER_DATA_BUS_TEST_ITERATIONS);
                 i++) {
               for (bit_shift = 0; bit_shift < 32; bit_shift++) {
                  write_tmu_tutest.contents =
                      0xFFFFFFFF & (~(1 << bit_shift));
                  qtmu->SetRegister(slot, tmu_tutest_offset[tmu],
                                    write_tmu_tutest.contents);
                  qtmu->ReadRegister(slot, tmu_tutest_offset[tmu],
                                     &read_tmu_tutest.contents);
                  if (write_tmu_tutest.contents !=
                      read_tmu_tutest.contents) {
                     pass_test = FALSE;
                     sprintf(msg,
                             "Expected     0x%lx           Actual      0x%lx           FAILED",
                             write_tmu_tutest.contents,
                             read_tmu_tutest.contents);
                     tester->DLogFailMessage(slot, 0, AUTONUM,
                                             "TMU A DataBus", msg);
                  }
               }
            }

            // log result
            testName = QTMU_CHECKER_DATA_BUS_TEST_NAME " Sliding 0";
            if (!pass_test) {
               pass_overall = FALSE;
               tester->DLogFailMessage(slot, 0, AUTONUM, testName,
                                       "FAILED");
            } else {
               tester->DLogTestMessage(0, "Slot %d - %s PASSED", slot,
                                       testName);
            }

            pass_tmu &= pass_test;

//*********************************************
//THIS SECTION IS FOR TROUBLE SHOOTING
//option (1) ^ Pass (1) = 0
//option (0) ^ Pass (0) = 0
//Debug = by default = False

            debug = tester->GetParmBool("DEBUG_LOOP");
            option = tester->GetParmBool("TEST_OPTION");
            board_option = tester->GetParmBool("BOARD_TYPE");
            Write_loop = tester->GetParmBool("WRITE_READ");
            option_loop = option ^ pass_overall;
            if (!option_loop && board_option) {
               qtmu->SetRegister(slot, tmu_tutest_offset[tmu],
                                 (unsigned long) 0xFFFFFFFF);
               while (debug) {
                  if (Write_loop) {
                     qtmu->SetRegister(slot, tmu_tutest_offset[tmu],
                                       (unsigned long) 0xFFFFFFFF);
                     WaitmSec(5);
                  } else {
                     qtmu->ReadRegister(slot, tmu_tutest_offset[tmu],
                                        &loopdata);
                     WaitmSec(5);
                     pass_tmu &=
                         tester->DLog(AUTONUM, "", loopdata,
                                      (int) 0xFFFFFFFF, (int) 0xFFFFFFFF,
                                      U_HEX32, "", slot, 0);
                  }
               }
            }

            if (!pass_tmu) {
               DisqualifyTMU(tmu);
               pass_tmu = true;
            }
         }
      }

      pass_test = TRUE;
      if (tmu_present[QTMU_TMUA] && tmu_present[QTMU_TMUB]) {
         tmu = 0;
         count = 0;
         for (i = 0;
              pass_test && (i < QTMU_CHECKER_DATA_BUS_TEST_ITERATIONS);
              i++) {
            count++;
            write_tmu_tutest.contents = (count << 16) | count;
            qtmu->SetRegister(slot, tmu_tutest_offset[tmu % 2],
                              write_tmu_tutest.contents);
            count++;
            write_tmu_tutest.contents = (count << 16) | count;
            qtmu->SetRegister(slot, tmu_tutest_offset[(tmu + 1) % 2],
                              write_tmu_tutest.contents);

            qtmu->ReadRegister(slot, tmu_tutest_offset[tmu % 2],
                               &read_tmu_tutest.contents);

            if (read_tmu_tutest.contents !=
                (((count - 1) << 16) | (count - 1))) {
               pass_test = FALSE;

               sprintf(msg,
                       "Expected     0x%lx           Actual      0x%lx           FAILED",
                       write_tmu_tutest.contents,
                       read_tmu_tutest.contents);
               tester->DLogFailMessage(slot, 0, AUTONUM,
                                       "QTMU_TEST register", msg);
            } else {
               qtmu->ReadRegister(slot, tmu_tutest_offset[(tmu + 1) % 2],
                                  &read_tmu_tutest.contents);
               if (read_tmu_tutest.contents != (((count) << 16) | (count))) {
                  pass_test = FALSE;

                  sprintf(msg,
                          "Expected     0x%lx           Actual      0x%lx           FAILED",
                          write_tmu_tutest.contents,
                          read_tmu_tutest.contents);
                  tester->DLogFailMessage(slot, 0, AUTONUM,
                                          "QTMU_TEST register", msg);
               }
            }
            tmu++;
         }
         /*tester->DLog(QTMU_CHECKER_DATA_BUS_TEST_NUMBER+30, 
            "TMU addressing ", pass_test, true, true, U_BOOL, "",slot,0); */
         if (pass_test && (tmu_tutest_offset[tmu % 2] = 1)) {
            tester->DLogTestMessage(0, "Addressing %s %s        Passed",
                                    QTMU_CHECKER_DATA_BUS_TEST_NAME,
                                    tmu_name[tmu % 2]);
         }
         if (pass_test && (tmu_tutest_offset[(tmu + 1) % 2] = 2)) {
            tester->DLogTestMessage(0, "Addressing %s %s        Passed",
                                    QTMU_CHECKER_DATA_BUS_TEST_NAME,
                                    tmu_name[(tmu + 1) % 2]);
         }

         else {
            const char *testName =
                QTMU_CHECKER_DATA_BUS_TEST_NAME " Addressing";
            tester->DLogFailMessage(slot, 0, AUTONUM, testName,
                                    tmu_name[tmu % 2]);
         }

         pass_overall &= pass_test;
      }

   } else {
      DisqualifyTMU(QTMU_TMUA);
      DisqualifyTMU(QTMU_TMUB);
   }

   // log result
   testName = QTMU_CHECKER_DATA_BUS_TEST_NAME " QTMU & TMU Rider";
   if (!pass_overall) {
      tester->DLogFailMessage(slot, 0, AUTONUM, testName, "FAILED");
   } else {
      tester->DLogTestMessage(0, "Slot %d - %s PASSED", slot, testName);
   }

   return pass_overall ? true : false;

}


//---------------------------------------------------------------------------------------------------------------------
// QtmuTemperatureTest
//---------------------------------------------------------------------------------------------------------------------
bool QtmuTemperatureTest(UINT slot)
{
   double temperature;
   BOOL pass = TRUE;

   // initial log
   tester->DLog(QTMU_CHECKER_TEMPERATURE_TEST_NUMBER,
                QTMU_CHECKER_TEMPERATURE_TEST_NAME, TRUE, TRUE, TRUE,
                U_BOOL, "", slot, 0);

   temperature = qtmu->ReadTemperature(slot);

   pass &=
       tester->DLog(QTMU_CHECKER_TEMPERATURE_TEST_NUMBER + 1,
                    "QTMU temperature ", temperature,
                    QTMU_CHECKER_MIN_TEMPERATURE,
                    QTMU_CHECKER_MAX_TEMPERATURE, U_deg_C, "", slot, 0);

   temperature = qtmu->ReadTemperature(slot, 1, TMUA_TUBDEEPRM);

   pass &= tester->DLog(QTMU_CHECKER_TEMPERATURE_TEST_NUMBER + 2,
                        "TMU A temperature ", temperature,
                        TMU_CHECKER_MIN_TEMPERATURE,
                        TMU_CHECKER_MAX_TEMPERATURE, U_deg_C, "", slot, 0);


   temperature = qtmu->ReadTemperature(slot, 1, TMUB_TUBDEEPRM);

   pass &= tester->DLog(QTMU_CHECKER_TEMPERATURE_TEST_NUMBER + 3,
                        "TMU B temperature ", temperature,
                        TMU_CHECKER_MIN_TEMPERATURE,
                        TMU_CHECKER_MAX_TEMPERATURE, U_deg_C, "", slot, 0);

   // log result
   char *testName = QTMU_CHECKER_TEMPERATURE_TEST_NAME;
   if (!pass) {
      tester->DLogFailMessage(slot, 0, AUTONUM, testName, "FAILED");
   } else {
      tester->DLogTestMessage(0, "Slot %d - %s PASSED", slot, testName);
   }
   return pass ? true : false;
}

//---------------------------------------------------------------------------------------------------------------------
// QtmuDirectPathInputImpedanceTest

// Measure relay resistance for all channels
// Ovi forcing +-2V and mesuring all voltages

//---------------------------------------------------------------------------------------------------------------------
//
bool QtmuDirectPathInputImpedanceTest(UINT slot)
{
   unsigned int oviSlot;
   unsigned int channel;
   double ipos = 0.0;
   double ineg = 0.0;
   double impedance = 0.0;
   char msg[512];
   BOOL pass = TRUE;

   // initial log
   tester->DLog(QTMU_CHECKER_DIRECT_IMPEDANCE_TEST_NUMBER,
                QTMU_CHECKER_DIRECT_IMPEDANCE_TEST_NAME, TRUE, TRUE, TRUE,
                U_BOOL, "", slot, 0);

   oviSlot = OviSlotForCageSlot(slot);

   // LEAVE THIS HERE FOR NOW, BUT TAKEIT OUT LATER!!!!!!!!!!!!!
   qtmu->SetRegister(slot, QTMU_MISC_RLYS, (unsigned short int) 0x0020);
   qtmu->WaituSec(QTMU_RELAY_DELAY);

   // Connect the QTMU calbus to the backplane
   qtmu->ConnectCalbusToBackplane(slot);

   // Connect OVI channel to backplane
   ovi->SetRelays(oviSlot, QTMU_CHECKER_OVI_CHANNEL, OVI_RELAY_CLOSE,
                  OVI_RELAY_CALIBRATION);
   ovi->ConnectLocalGroundSense(oviSlot, VI_RELAY_CLOSE);
   WaitmSec(QTMU_CHECKER_OVI_RELAY_DELAY);

   QtmuForceAllTests();         // ForceAll = true Total = 12 channels if there are 2 rider boards
   for (channel = QTMU_SIGNAL1_A; channel <= QTMU_TOTAL_INPUTS_PER_BOARD;
        channel++) {
      // Only perform this test on channels that (so far) have connectivity
      if (DirectPathConnectivity[channel] || ForceAll) {
         sprintf(msg, "%s", qtmu_channel_names[channel]);
         // Connect the channel's direct path to the calbus
         qtmu->ConnectDirectPath(slot, channel, FilterNotSpecified,
                                 QTMU_MIN_DIRECT_PATH_VOLTAGE,
                                 QTMU_MAX_DIRECT_PATH_VOLTAGE);
         // Connect the channel's Calbus to the direct path
         qtmu->ConnectCalBusPath(slot, channel);
         qtmu->WaituSec(2 * QTMU_RELAY_DELAY);

         // Force a positive test voltage (2V) over the selected direct path
         ovi->SetVoltage(oviSlot, QTMU_CHECKER_OVI_CHANNEL,
                         QTMU_CHECKER_DIRECT_IMPEDANCE_TEST_VOLTAGE,
                         QTMU_CHECKER_DIRECT_IMPEDANCE_CURRENT_CLAMP,
                         -QTMU_CHECKER_DIRECT_IMPEDANCE_CURRENT_CLAMP,
                         VI_RANGE_1A, VI_RANGE_16V);
         // Gate OVI on
         ovi->GateOn(oviSlot, QTMU_CHECKER_OVI_CHANNEL);
         WaitmSec(QTMU_CHECKER_OVI_SET_VOLTAGE_DELAY);

         // First Attemp ->Measure the positive current
         ipos = 0.0;
         ipos = ovi->MeasureCurrent(oviSlot, QTMU_CHECKER_OVI_CHANNEL);

         // Force a negative test voltage (-2V) over the selected direct path
         ovi->SetVoltage(oviSlot, QTMU_CHECKER_OVI_CHANNEL,
                         -QTMU_CHECKER_DIRECT_IMPEDANCE_TEST_VOLTAGE,
                         QTMU_CHECKER_DIRECT_IMPEDANCE_CURRENT_CLAMP,
                         -QTMU_CHECKER_DIRECT_IMPEDANCE_CURRENT_CLAMP,
                         VI_RANGE_1A, VI_RANGE_16V);
         WaitmSec(QTMU_CHECKER_OVI_SET_VOLTAGE_DELAY);

         //Second attemp -> Measure the negative current
         ineg = 0.0;
         ineg = ovi->MeasureCurrent(oviSlot, QTMU_CHECKER_OVI_CHANNEL);

         // Calculate the impedance
         impedance = 0.0;
         impedance =
             2 * QTMU_CHECKER_DIRECT_IMPEDANCE_TEST_VOLTAGE / (ipos -
                                                               ineg);

         pass &=
             tester->DLog(QTMU_CHECKER_DIRECT_IMPEDANCE_TEST_NUMBER +
                          (channel * 10), "Direct path input impedance ",
                          impedance, QTMU_CHECKER_MIN_DIRECT_IMPEDANCE,
                          QTMU_CHECKER_MAX_DIRECT_IMPEDANCE, U_Ohms, msg,
                          slot, channel);



//*********************************************
//THIS SECTION IS FOR TROUBLE SHOOTING

         if (!pass) {
            pass = false;       // Set a Breakpoint here for troubleshooting
         }
//*********************************************


         // Gate OVI off
         ovi->GateOff(oviSlot, QTMU_CHECKER_OVI_CHANNEL);
         WaitmSec(QTMU_CHECKER_OVI_RELAY_DELAY);

         // Disconnect the QTMU channel from the calbus
         qtmu->DisconnectPath(slot, channel);
         qtmu->WaituSec(QTMU_RELAY_DELAY);
      }

   }

   // Disconnect OVI from backplane
   ovi->SetRelays(oviSlot, QTMU_CHECKER_OVI_CHANNEL, OVI_RELAY_OPEN,
                  OVI_RELAY_CALIBRATION);
   ovi->ConnectLocalGroundSense(oviSlot, VI_RELAY_OPEN);
   WaitmSec(QTMU_CHECKER_OVI_RELAY_DELAY);


   // Disconnect the QTMU from the backplane
   qtmu->DisconnectCalbusFromBackplane(slot);
   WaitmSec(QTMU_CHECKER_OVI_RELAY_DELAY);

   // log result
   const char *testName = QTMU_CHECKER_DIRECT_IMPEDANCE_TEST_NAME;
   if (!pass) {
      tester->DLogFailMessage(slot, 0, AUTONUM, testName, "FAILED");
   } else {
      tester->DLogTestMessage(0, "Slot %d - %s PASSED", slot, testName);
   }

   return pass ? true : false;
}




//---------------------------------------------------------------------------------------------------------------------
// QtmuIndirectPathInputImpedanceTest
//Measure relay resistance for all channels
//Ovi forcing +-2V and mesuring all voltages
//---------------------------------------------------------------------------------------------------------------------

bool QtmuIndirectPathInputImpedanceTest(UINT slot)
{
   eQtmuFilter filter;
   unsigned int oviSlot;
   unsigned int channel;
   double ipos = 0.0;
   double ineg = 0.0;
   double impedance = 0.0;
   char msg[512];
   BOOL pass = TRUE;

   // initial log
   tester->DLog(QTMU_CHECKER_INDIRECT_IMPEDANCE_TEST_NUMBER,
                QTMU_CHECKER_INDIRECT_IMPEDANCE_TEST_NAME, TRUE, TRUE,
                TRUE, U_BOOL, "", slot, 0);

   oviSlot = OviSlotForCageSlot(slot);

   // LEAVE THIS HERE FOR NOW, BUT TAKEIT OUT LATER!!!!!!!!!!!!!
   qtmu->SetRegister(slot, QTMU_MISC_RLYS, (unsigned short int) 0x0020);
   qtmu->WaituSec(QTMU_RELAY_DELAY);

   // Connect the QTMU calbus to the backplane
   qtmu->ConnectCalbusToBackplane(slot);

   // Connect OVI channel to backplane
   ovi->SetRelays(oviSlot, QTMU_CHECKER_OVI_CHANNEL, OVI_RELAY_CLOSE,
                  OVI_RELAY_CALIBRATION);
   ovi->ConnectLocalGroundSense(oviSlot, VI_RELAY_CLOSE);
   WaitmSec(QTMU_CHECKER_OVI_RELAY_DELAY);

   QtmuForceAllTests();
   for (channel = QTMU_SIGNAL1_A; channel <= QTMU_TOTAL_INPUTS_PER_BOARD;
        channel++) {
      for (filter = Filter100KHz; filter <= Filter10MHz; filter++) {
         // Only perform this test on channels that (so far) have connectivity
         if (FilteredPathConnectivity[channel][IndirectPath][filter]
             || ForceAll) {
            sprintf(msg, "%s - %s", qtmu_channel_names[channel],
                    qtmu_filter_names[filter]);

            // Connect the QTMU channel indirect path to the calbus
            qtmu->ConnectDirectPath(slot, channel, filter,
                                    QTMU_MIN_DIRECT_PATH_VOLTAGE,
                                    QTMU_MAX_DIRECT_PATH_VOLTAGE);
            // Connect the QTMU channel's Calbus to the indirect path 
            qtmu->ConnectCalBusPath(slot, channel);
            qtmu->WaituSec(2 * QTMU_RELAY_DELAY);

            // Force a positive test voltage (2V) over the selected indirect path
            ovi->SetVoltage(oviSlot, QTMU_CHECKER_OVI_CHANNEL,
                            QTMU_CHECKER_INDIRECT_IMPEDANCE_TEST_VOLTAGE,
                            QTMU_CHECKER_INDIRECT_IMPEDANCE_CURRENT_CLAMP,
                            -QTMU_CHECKER_INDIRECT_IMPEDANCE_CURRENT_CLAMP,
                            VI_RANGE_1A, VI_RANGE_16V);
            // Gate OVI on
            ovi->GateOn(oviSlot, QTMU_CHECKER_OVI_CHANNEL);
            WaitmSec(QTMU_CHECKER_OVI_SET_VOLTAGE_DELAY);

            // First attemp -> Measure the positive current
            ipos = 0.0;
            ipos = ovi->MeasureCurrent(oviSlot, QTMU_CHECKER_OVI_CHANNEL);

            // Force a negative test voltage (-2V) over the selected indirect path
            ovi->SetVoltage(oviSlot, QTMU_CHECKER_OVI_CHANNEL,
                            -QTMU_CHECKER_INDIRECT_IMPEDANCE_TEST_VOLTAGE,
                            QTMU_CHECKER_INDIRECT_IMPEDANCE_CURRENT_CLAMP,
                            -QTMU_CHECKER_INDIRECT_IMPEDANCE_CURRENT_CLAMP,
                            VI_RANGE_1A, VI_RANGE_16V);
            WaitmSec(QTMU_CHECKER_OVI_SET_VOLTAGE_DELAY);

            // Second attemp -> Measure the negative current
            ineg = 0.0;
            ineg = ovi->MeasureCurrent(oviSlot, QTMU_CHECKER_OVI_CHANNEL);

            // Calculate the impedance
            impedance = 0.0;
            impedance =
                2 * QTMU_CHECKER_INDIRECT_IMPEDANCE_TEST_VOLTAGE / (ipos -
                                                                    ineg);

            pass &=
                tester->DLog(QTMU_CHECKER_INDIRECT_IMPEDANCE_TEST_NUMBER +
                             (channel * 10) + (filter + 1),
                             "Indirect path input impedance ", impedance,
                             QTMU_CHECKER_MIN_INDIRECT_IMPEDANCE,
                             QTMU_CHECKER_MAX_INDIRECT_IMPEDANCE, U_Ohms,
                             msg, slot, channel);



//*********************************************
//THIS SECTION IS FOR TROUBLE SHOOTING

            if (!pass) {
               pass = false;    // Set a Breakpoint here for troubleshooting
            }
//*********************************************


            // Gate OVI off
            ovi->GateOff(oviSlot, QTMU_CHECKER_OVI_CHANNEL);
            WaitmSec(QTMU_CHECKER_OVI_RELAY_DELAY);

            // Disconnect the QTMU channel from the calbus
            qtmu->DisconnectPath(slot, channel);
            qtmu->WaituSec(QTMU_RELAY_DELAY);
         }
      }
   }

   // Disconnect OVI from backplane
   ovi->SetRelays(oviSlot, QTMU_CHECKER_OVI_CHANNEL, OVI_RELAY_OPEN,
                  OVI_RELAY_CALIBRATION);
   ovi->ConnectLocalGroundSense(oviSlot, VI_RELAY_OPEN);
   WaitmSec(QTMU_CHECKER_OVI_RELAY_DELAY);


   // Disconnect the QTMU calbus from the backplane
   qtmu->DisconnectCalbusFromBackplane(slot);
   WaitmSec(QTMU_CHECKER_OVI_RELAY_DELAY);

   // log result
   const char *testName = QTMU_CHECKER_INDIRECT_IMPEDANCE_TEST_NAME;
   if (!pass) {
      tester->DLogFailMessage(slot, 0, AUTONUM, testName, "FAILED");
   } else {
      tester->DLogTestMessage(0, "Slot %d - %s PASSED", slot, testName);
   }

   return pass ? true : false;
}



//---------------------------------------------------------------------------------------------------------------------
// QtmuBufferedPath25VInputImpedanceTest
// Measure relay resistance for all channels
// Ovi forcing +-15V and mesuring all voltages
//---------------------------------------------------------------------------------------------------------------------


bool QtmuBufferedPath25VInputImpedanceTest(UINT slot)
{
   eQtmuFilter filter;
   unsigned int oviSlot;
   unsigned int channel;
   double ipos = 0.0;
   double ineg = 0.0;
   double impedance = 0.0;
   char msg[512];
   BOOL pass = TRUE;

   // initial log
   tester->DLog(QTMU_CHECKER_BUFFERED_25V_IMPEDANCE_TEST_NUMBER,
                QTMU_CHECKER_BUFFERED_25V_IMPEDANCE_TEST_NAME, TRUE, TRUE,
                TRUE, U_BOOL, "", slot, 0);

   oviSlot = OviSlotForCageSlot(slot);

   // LEAVE THIS HERE FOR NOW, BUT TAKEIT OUT LATER!!!!!!!!!!!!!
   qtmu->SetRegister(slot, QTMU_MISC_RLYS, (unsigned short int) 0x0020);
   qtmu->WaituSec(QTMU_RELAY_DELAY);

   // Connect the QTMU calbus to the backplane
   qtmu->ConnectCalbusToBackplane(slot);

   // Connect OVI channel to backplane
   ovi->SetRelays(oviSlot, QTMU_CHECKER_OVI_CHANNEL, OVI_RELAY_CLOSE,
                  OVI_RELAY_CALIBRATION);
   ovi->ConnectLocalGroundSense(oviSlot, VI_RELAY_CLOSE);
   WaitmSec(QTMU_CHECKER_OVI_RELAY_DELAY);

   QtmuForceAllTests();
   for (channel = QTMU_SIGNAL1_A; channel <= QTMU_TOTAL_INPUTS_PER_BOARD;
        channel++) {
      // We only need to test with a single filter
      for (filter = Filter100KHz; filter <= Filter100KHz; filter++) {
         // Only perform this test on channels that (so far) have connectivity
         if (FilteredPathConnectivity[channel][BufferedPath_25V][filter]
             || ForceAll) {
            sprintf(msg, "%s - %s", qtmu_channel_names[channel],
                    qtmu_filter_names[filter]);

            // Connect the QTMU channel 25V buffered path to the calbus
            qtmu->ConnectBufferedPath(slot, channel, filter,
                                      QTMU_MIN_BUFFERED_PATH_25V_VOLTAGE,
                                      QTMU_MAX_BUFFERED_PATH_25V_VOLTAGE);
            //Set the QTMU channel Wiper to 0
            qtmu->SetCalpot(slot, channel, wiperA, 0);
            // Connect the QTMU channel calbus to 25V buffered path
            qtmu->ConnectCalBusPath(slot, channel);
            qtmu->WaituSec(2 * QTMU_RELAY_DELAY);

            // Force a positive test voltage (15V) over the selected buffered path
            ovi->SetVoltage(oviSlot, QTMU_CHECKER_OVI_CHANNEL,
                            QTMU_CHECKER_BUFFERED_25V_IMPEDANCE_TEST_VOLTAGE,
                            QTMU_CHECKER_BUFFERED_25V_IMPEDANCE_CURRENT_CLAMP,
                            -QTMU_CHECKER_BUFFERED_25V_IMPEDANCE_CURRENT_CLAMP,
                            VI_RANGE_50UA, VI_RANGE_16V);
            // Gate OVI on
            ovi->GateOn(oviSlot, QTMU_CHECKER_OVI_CHANNEL);
            WaitmSec(QTMU_CHECKER_OVI_SET_VOLTAGE_DELAY);

            // First attemp -> Measure the positive current
            ipos = 0.0;
            ipos = ovi->MeasureCurrent(oviSlot, QTMU_CHECKER_OVI_CHANNEL);

            // Force a negative test voltage (-15V) over the selected buffered path
            ovi->SetVoltage(oviSlot, QTMU_CHECKER_OVI_CHANNEL,
                            -QTMU_CHECKER_BUFFERED_25V_IMPEDANCE_TEST_VOLTAGE,
                            QTMU_CHECKER_BUFFERED_25V_IMPEDANCE_CURRENT_CLAMP,
                            -QTMU_CHECKER_BUFFERED_25V_IMPEDANCE_CURRENT_CLAMP,
                            VI_RANGE_50UA, VI_RANGE_16V);
            WaitmSec(QTMU_CHECKER_OVI_SET_VOLTAGE_DELAY);

            // Second attemp -> Measure the negative current
            ineg = 0.0;
            ineg = ovi->MeasureCurrent(oviSlot, QTMU_CHECKER_OVI_CHANNEL);

            // Calculate the impedance
            impedance = 0.0;
            impedance =
                2 * QTMU_CHECKER_BUFFERED_25V_IMPEDANCE_TEST_VOLTAGE /
                (ipos - ineg);

            pass &=
                tester->
                DLog(QTMU_CHECKER_BUFFERED_25V_IMPEDANCE_TEST_NUMBER +
                     (channel * 10) + (filter + 1),
                     "Buffered path (-5V/+25V) input impedance ",
                     impedance, QTMU_CHECKER_MIN_BUFFERED_25V_IMPEDANCE,
                     QTMU_CHECKER_MAX_BUFFERED_25V_IMPEDANCE, U_MOhms, msg,
                     slot, channel);


//*********************************************
//THIS SECTION IS FOR TROUBLE SHOOTING

            if (!pass) {
               pass = false;    // Set a Breakpoint here for troubleshooting
            }
//*********************************************


            // Gate OVI off
            ovi->GateOff(oviSlot, QTMU_CHECKER_OVI_CHANNEL);
            WaitmSec(QTMU_CHECKER_OVI_RELAY_DELAY);

            qtmu->SetCalpot(slot, channel, wiperA, 0);
            // Disconnect the QTMU channel from the calbus
            qtmu->DisconnectPath(slot, channel);
            qtmu->WaituSec(QTMU_RELAY_DELAY);
         }
      }
   }

   // Disconnect OVI from backplane
   ovi->SetRelays(oviSlot, QTMU_CHECKER_OVI_CHANNEL, OVI_RELAY_OPEN,
                  OVI_RELAY_CALIBRATION);
   ovi->ConnectLocalGroundSense(oviSlot, VI_RELAY_OPEN);
   WaitmSec(QTMU_CHECKER_OVI_RELAY_DELAY);
   // Disconnect the QTMU calbus from the backplane
   qtmu->DisconnectCalbusFromBackplane(slot);
   WaitmSec(QTMU_CHECKER_OVI_RELAY_DELAY);

   // log result
   const char *testName = QTMU_CHECKER_BUFFERED_25V_IMPEDANCE_TEST_NAME;
   if (!pass) {
      tester->DLogFailMessage(slot, 0, AUTONUM, testName, "FAILED");
   } else {
      tester->DLogTestMessage(0, "Slot %d - %s PASSED", slot, testName);
   }

   return pass ? true : false;
}


//---------------------------------------------------------------------------------------------------------------------
// QtmuBufferedPath100VInputImpedanceTest
// Measure relay resistance for all channels
// Ovi forcing +-15V and mesuring all voltages 

//---------------------------------------------------------------------------------------------------------------------

bool QtmuBufferedPath100VInputImpedanceTest(UINT slot)
{
   eQtmuFilter filter;
   unsigned int oviSlot;
   unsigned int channel;
   double ipos = 0.0;
   double ineg = 0.0;
   double impedance = 0.0;
   char msg[512];
   BOOL pass = TRUE;

   // initial log
   tester->DLog(QTMU_CHECKER_BUFFERED_100V_IMPEDANCE_TEST_NUMBER,
                QTMU_CHECKER_BUFFERED_100V_IMPEDANCE_TEST_NAME, TRUE, TRUE,
                TRUE, U_BOOL, "", slot, 0);

   oviSlot = OviSlotForCageSlot(slot);

   // LEAVE THIS HERE FOR NOW, BUT TAKEIT OUT LATER!!!!!!!!!!!!!
   qtmu->SetRegister(slot, QTMU_MISC_RLYS, (unsigned short int) 0x0020);
   qtmu->WaituSec(QTMU_RELAY_DELAY);

   // Connect the QTMU calbus to the backplane
   qtmu->ConnectCalbusToBackplane(slot);

   // Connect OVI channel to backplane
   ovi->SetRelays(oviSlot, QTMU_CHECKER_OVI_CHANNEL, OVI_RELAY_CLOSE,
                  OVI_RELAY_CALIBRATION);
   ovi->ConnectLocalGroundSense(oviSlot, VI_RELAY_CLOSE);
   WaitmSec(QTMU_CHECKER_OVI_RELAY_DELAY);

   QtmuForceAllTests();
   for (channel = QTMU_SIGNAL1_A; channel <= QTMU_TOTAL_INPUTS_PER_BOARD;
        channel++) {
      // We only need to test with a single filter using Filter = 100KHz
      for (filter = Filter100KHz; filter <= Filter100KHz; filter++) {
         // Only perform this test on channels that (so far) have connectivity
         if (FilteredPathConnectivity[channel][BufferedPath_100V][filter]
             || ForceAll) {
            sprintf(msg, "%s - %s", qtmu_channel_names[channel],
                    qtmu_filter_names[filter]);
            // Connect the QTMU channel 100V buffered path to the calbus
            qtmu->ConnectBufferedPath(slot, channel, filter,
                                      QTMU_MIN_BUFFERED_PATH_100V_VOLTAGE,
                                      QTMU_MAX_BUFFERED_PATH_100V_VOLTAGE);
            //Set wiper to 0
            qtmu->SetCalpot(slot, channel, wiperB, 0);
            // Connect the QTMU channel calbus to 100V buffered path
            qtmu->ConnectCalBusPath(slot, channel);
            qtmu->WaituSec(2 * QTMU_RELAY_DELAY);

            // Force a +15V positive test voltage over the selected buffered path
            ovi->SetVoltage(oviSlot, QTMU_CHECKER_OVI_CHANNEL,
                            QTMU_CHECKER_BUFFERED_100V_IMPEDANCE_TEST_VOLTAGE,
                            QTMU_CHECKER_BUFFERED_100V_IMPEDANCE_CURRENT_CLAMP,
                            -QTMU_CHECKER_BUFFERED_100V_IMPEDANCE_CURRENT_CLAMP,
                            VI_RANGE_50UA, VI_RANGE_16V);
            // Gate OVI on
            ovi->GateOn(oviSlot, QTMU_CHECKER_OVI_CHANNEL);
            WaitmSec(QTMU_CHECKER_OVI_SET_VOLTAGE_DELAY);

            // First attemp -> Measure the positive current
            ipos = 0.0;
            ipos = ovi->MeasureCurrent(oviSlot, QTMU_CHECKER_OVI_CHANNEL);

            // Force a negative test voltage over the selected buffered path
            ovi->SetVoltage(oviSlot, QTMU_CHECKER_OVI_CHANNEL,
                            -QTMU_CHECKER_BUFFERED_100V_IMPEDANCE_TEST_VOLTAGE,
                            QTMU_CHECKER_BUFFERED_100V_IMPEDANCE_CURRENT_CLAMP,
                            -QTMU_CHECKER_BUFFERED_100V_IMPEDANCE_CURRENT_CLAMP,
                            VI_RANGE_50UA, VI_RANGE_16V);
            WaitmSec(QTMU_CHECKER_OVI_SET_VOLTAGE_DELAY);

            // Second attemp -> Measure the negative current
            ineg = 0.0;
            ineg = ovi->MeasureCurrent(oviSlot, QTMU_CHECKER_OVI_CHANNEL);

            // Calculate the impedance
            impedance = 0.0;
            impedance =
                2 * QTMU_CHECKER_BUFFERED_100V_IMPEDANCE_TEST_VOLTAGE /
                (ipos - ineg);

            pass &=
                tester->
                DLog(QTMU_CHECKER_BUFFERED_100V_IMPEDANCE_TEST_NUMBER +
                     (channel * 10) + (filter + 1),
                     "Buffered path (-15V/+100V) input impedance",
                     impedance, QTMU_CHECKER_MIN_BUFFERED_100V_IMPEDANCE,
                     QTMU_CHECKER_MAX_BUFFERED_100V_IMPEDANCE, U_MOhms,
                     msg, slot, channel);

//*********************************************
//THIS SECTION IS FOR TROUBLE SHOOTING

            if (!pass) {
               pass = false;    // Set a Breakpoint here for troubleshooting
            }
//*********************************************
            // Gate OVI off
            ovi->GateOff(oviSlot, QTMU_CHECKER_OVI_CHANNEL);
            WaitmSec(QTMU_CHECKER_OVI_RELAY_DELAY);

            qtmu->SetCalpot(slot, channel, wiperB, 0);
            // Disconnect the QTMU channel from the calbus
            qtmu->DisconnectPath(slot, channel);
            qtmu->WaituSec(QTMU_RELAY_DELAY);
         }
      }
   }

   // Disconnect OVI from backplane
   ovi->SetRelays(oviSlot, QTMU_CHECKER_OVI_CHANNEL, OVI_RELAY_OPEN,
                  OVI_RELAY_CALIBRATION);
   ovi->ConnectLocalGroundSense(oviSlot, VI_RELAY_OPEN);
   WaitmSec(QTMU_CHECKER_OVI_RELAY_DELAY);


   // Disconnect the QTMU calbus from the backplane
   qtmu->DisconnectCalbusFromBackplane(slot);
   WaitmSec(QTMU_CHECKER_OVI_RELAY_DELAY);

   // log result
   const char *testName = QTMU_CHECKER_BUFFERED_100V_IMPEDANCE_TEST_NAME;
   if (!pass) {
      tester->DLogFailMessage(slot, 0, AUTONUM, testName, "FAILED");
   } else {
      tester->DLogTestMessage(0, "Slot %d - %s PASSED", slot, testName);
   }

   return pass ? true : false;
}


bool QtmuDutPathOpenCircuitTest(UINT slot)
{
   unsigned int oviSlot;
   unsigned int channel;
   char msg[512];
   BOOL pass = TRUE;

   // initial log
   tester->DLog(QTMU_CHECKER_DUT_OPEN_CIRCUIT_TEST_NUMBER,
                QTMU_CHECKER_DUT_OPEN_CIRCUIT_TEST_NAME, TRUE, TRUE, TRUE,
                U_BOOL, "", slot, 0);

   Chicklet Lb_Ilbtm(0);
   Lb_Ilbtm.WritePort(IO_BIT_0, OFF);   // Turn On Load Board LED
   Lb_Ilbtm.WritePort(IO_BIT_7, OFF);   // Connect SSBA Analog Relays

   Chicklet Ilbtm(8);
   Ilbtm.WritePort(IO_BIT_0, OFF);      // Turn On Chicklet LED
   Ilbtm.WritePort(IO_BIT_6, OFF);      // Disable u1 on chicklet
   WaitmSec(10);

   oviSlot = OviSlotForCageSlot(slot);

   // LEAVE THIS HERE FOR NOW, BUT TAKEIT OUT LATER!!!!!!!!!!!!!
   qtmu->SetRegister(slot, QTMU_MISC_RLYS, (unsigned short int) 0x0020);
   qtmu->WaituSec(QTMU_RELAY_DELAY);
   ovi->ConnectAnalog(oviSlot, 2, VI_REMOTE);

   ovi->ConnectLocalGroundSense(oviSlot, VI_RELAY_CLOSE);
   sba->SetAnalogBusRelay(1, SBA_RELAY_DUT_ANALOGOUT3, SBA_RELAY_CLOSE);
   sba->SetAnalogBusRelay(1, SBA_RELAY_DUT_ANALOGOUT4, SBA_RELAY_CLOSE);
   WaitmSec(QTMU_CHECKER_OVI_RELAY_DELAY);

   QtmuForceAllTests();         // ForceAll = true Total = 12 channels if there are 2 rider boards
   for (channel = QTMU_SIGNAL1_A; channel <= QTMU_TOTAL_INPUTS_PER_BOARD;
        channel++) {
      // Only perform this test on channels that (so far) have connectivity
      if (DirectPathConnectivity[channel] || ForceAll) {
         sprintf(msg, "%s", qtmu_channel_names[channel]);
         // Connect the channel's direct path to the calbus
         Ilbtm.WritePort(IO_BIT_6, OFF);        // Disable u1 on chicklet
         qtmu->ConnectDirectPath(slot, channel, FilterNotSpecified,
                                 QTMU_MIN_DIRECT_PATH_VOLTAGE,
                                 QTMU_MAX_DIRECT_PATH_VOLTAGE);
         qtmu->WaituSec(2 * QTMU_RELAY_DELAY);
         qtmu->ConnectDutPath(slot, channel);
         // Force a positive test voltage (2V) over the selected direct path
         ovi->SetCurrent(oviSlot, 2,
                         QTMU_CHECKER_DIRECT_OPEN_CIRCUIT_TEST_CURRENT,
                         QTMU_CHECKER_DIRECT_OPEN_CIRCUIT_VOLTAGE_CLAMP,
                         -QTMU_CHECKER_DIRECT_OPEN_CIRCUIT_VOLTAGE_CLAMP,
                         VI_RANGE_5UA, VI_RANGE_16V);
         // Gate OVI on
         ovi->GateOn(oviSlot, 2);
         WaitmSec(QTMU_CHECKER_OVI_SET_VOLTAGE_DELAY);

         // First Attemp ->Measure the positive current
         double termination_voltage = 0.0;
         termination_voltage = ovi->MeasureVoltage(oviSlot, 2);
         Ilbtm.WritePort(IO_BIT_6, OFF);        // Disable u1 on chicklet
         // Calculate the impedance

         pass &=
             tester->DLog(QTMU_CHECKER_DUT_OPEN_CIRCUIT_TEST_NUMBER +
                          (channel * 10),
                          "Open circuit termination voltage (offset voltage) ",
                          termination_voltage,
                          QTMU_CHECKER_MIN_DIRECT_OPEN_CIRCUIT_VOLTAGE,
                          QTMU_CHECKER_MAX_DIRECT_OPEN_CIRCUIT_VOLTAGE,
                          U_mV, msg, slot, channel);



//*********************************************
//THIS SECTION IS FOR TROUBLE SHOOTING

         if (!pass) {
            pass = false;       // Set a Breakpoint here for troubleshooting
         }
//*********************************************


         // Gate OVI off
         ovi->GateOff(oviSlot, 2);
         WaitmSec(QTMU_CHECKER_OVI_RELAY_DELAY);

         // Disconnect the QTMU channel from the calbus
         qtmu->DisconnectPath(slot, channel);
         qtmu->WaituSec(QTMU_RELAY_DELAY);
      }

   }

   // Disconnect OVI from backplane
   ovi->SetRelays(oviSlot, 2, OVI_RELAY_OPEN, OVI_RELAY_CALIBRATION);
   ovi->ConnectLocalGroundSense(oviSlot, VI_RELAY_OPEN);
   WaitmSec(QTMU_CHECKER_OVI_RELAY_DELAY);
   sba->SetAnalogBusRelay(1, SBA_RELAY_DUT_ANALOGOUT3, SBA_RELAY_OPEN);
   sba->SetAnalogBusRelay(1, SBA_RELAY_DUT_ANALOGOUT4, SBA_RELAY_OPEN);

   // Disconnect the QTMU from the backplane
   qtmu->DisconnectCalbusFromBackplane(slot);
   WaitmSec(QTMU_CHECKER_OVI_RELAY_DELAY);

   Ilbtm.WritePort(0xFF);       // All chicklet signals on (disabled)
   Lb_Ilbtm.WritePort(0xFF);    // All loadboard signals on (disabled)

   // log result
   const char *testName = QTMU_CHECKER_DUT_OPEN_CIRCUIT_TEST_NAME;
   if (!pass) {
      tester->DLogFailMessage(slot, 0, AUTONUM, testName, "FAILED");
   } else {
      tester->DLogTestMessage(0, "Slot %d - %s PASSED", slot, testName);
   }

   return pass ? true : false;
}


bool QtmuDutImpedanceTest(UINT slot)
{
   unsigned int oviSlot;
   unsigned int channel;
   double ipos = 0.0;
   double impedance = 0.0;
   char msg[512];
   BOOL pass = TRUE;

   // initial log
   tester->DLog(QTMU_CHECKER_DUT_IMPEDANCE_TEST_NUMBER,
                QTMU_CHECKER_DUT_IMPEDANCE_TEST_NAME, TRUE, TRUE, TRUE,
                U_BOOL, "", slot, 0);

   Chicklet Lb_Ilbtm(0);
   Lb_Ilbtm.WritePort(IO_BIT_0, OFF);   // Turn On Load Board LED
   Lb_Ilbtm.WritePort(IO_BIT_7, OFF);   // Connect SSBA Analog Relays

   Chicklet Ilbtm(8);
   Ilbtm.WritePort(IO_BIT_0, OFF);      // Turn On Chicklet LED
   Ilbtm.WritePort(IO_BIT_6, OFF);      // Disable u1 on chicklet
   WaitmSec(10);

   oviSlot = OviSlotForCageSlot(slot);

   // LEAVE THIS HERE FOR NOW, BUT TAKEIT OUT LATER!!!!!!!!!!!!!
   qtmu->SetRegister(slot, QTMU_MISC_RLYS, (unsigned short int) 0x0020);
   qtmu->WaituSec(QTMU_RELAY_DELAY);
   ovi->ConnectAnalog(oviSlot, 2, VI_REMOTE);

   ovi->ConnectLocalGroundSense(oviSlot, VI_RELAY_CLOSE);
   sba->SetAnalogBusRelay(1, SBA_RELAY_DUT_ANALOGOUT3, SBA_RELAY_CLOSE);
   sba->SetAnalogBusRelay(1, SBA_RELAY_DUT_ANALOGOUT4, SBA_RELAY_CLOSE);
   WaitmSec(QTMU_CHECKER_OVI_RELAY_DELAY);

   QtmuForceAllTests();         // ForceAll = true Total = 12 channels if there are 2 rider boards
   for (channel = QTMU_SIGNAL1_A; channel <= QTMU_TOTAL_INPUTS_PER_BOARD;
        channel++) {
      // Only perform this test on channels that (so far) have connectivity
      if (DirectPathConnectivity[channel] || ForceAll) {
         sprintf(msg, "%s", qtmu_channel_names[channel]);
         // Connect the channel's direct path to the calbus
         Ilbtm.WritePort(IO_BIT_6, OFF);        // Disable u1 on chicklet
         qtmu->ConnectDirectPath(slot, channel, FilterNotSpecified,
                                 QTMU_MIN_DIRECT_PATH_VOLTAGE,
                                 QTMU_MAX_DIRECT_PATH_VOLTAGE);
         qtmu->WaituSec(2 * QTMU_RELAY_DELAY);
         qtmu->ConnectDutPath(slot, channel);
         // Force a positive test voltage (2V) over the selected direct path
         ovi->SetVoltage(oviSlot, 2,
                         QTMU_CHECKER_DIRECT_IMPEDANCE_TEST_VOLTAGE,
                         QTMU_CHECKER_DIRECT_IMPEDANCE_CURRENT_CLAMP,
                         -QTMU_CHECKER_DIRECT_IMPEDANCE_CURRENT_CLAMP,
                         VI_RANGE_1A, VI_RANGE_16V);
         // Gate OVI on
         ovi->GateOn(oviSlot, 2);
         WaitmSec(QTMU_CHECKER_OVI_SET_VOLTAGE_DELAY);

         // First Attemp ->Measure the positive current
         ipos = 0.0;
         ipos = ovi->MeasureCurrent(oviSlot, 2);
         Ilbtm.WritePort(IO_BIT_6, OFF);        // Disable u1 on chicklet
         // Calculate the impedance
         impedance = 0.0;

         impedance = QTMU_CHECKER_DIRECT_IMPEDANCE_TEST_VOLTAGE / (ipos);
         pass &=
             tester->DLog(QTMU_CHECKER_DUT_IMPEDANCE_TEST_NUMBER +
                          (channel * 10), "DUT path input impedance ",
                          impedance, QTMU_CHECKER_MIN_DUT_DIRECT_IMPEDANCE,
                          QTMU_CHECKER_MAX_DUT_DIRECT_IMPEDANCE, U_Ohms,
                          msg, slot, channel);



//*********************************************
//THIS SECTION IS FOR TROUBLE SHOOTING

         if (!pass) {
            pass = false;       // Set a Breakpoint here for troubleshooting
         }
//*********************************************


         // Gate OVI off
         ovi->GateOff(oviSlot, 2);
         WaitmSec(QTMU_CHECKER_OVI_RELAY_DELAY);

         // Disconnect the QTMU channel from the calbus
         qtmu->DisconnectPath(slot, channel);
         qtmu->WaituSec(QTMU_RELAY_DELAY);
      }

   }

   // Disconnect OVI from backplane
   ovi->SetRelays(oviSlot, 2, OVI_RELAY_OPEN, OVI_RELAY_CALIBRATION);
   ovi->ConnectLocalGroundSense(oviSlot, VI_RELAY_OPEN);
   WaitmSec(QTMU_CHECKER_OVI_RELAY_DELAY);
   sba->SetAnalogBusRelay(1, SBA_RELAY_DUT_ANALOGOUT3, SBA_RELAY_OPEN);
   sba->SetAnalogBusRelay(1, SBA_RELAY_DUT_ANALOGOUT4, SBA_RELAY_OPEN);

   // Disconnect the QTMU from the backplane
   qtmu->DisconnectCalbusFromBackplane(slot);
   WaitmSec(QTMU_CHECKER_OVI_RELAY_DELAY);

   Ilbtm.WritePort(0xFF);       // All chicklet signals on (disabled)
   Lb_Ilbtm.WritePort(0xFF);    // All loadboard signals on (disabled)

   // log result
   const char *testName = QTMU_CHECKER_DUT_IMPEDANCE_TEST_NAME;
   if (!pass) {
      tester->DLogFailMessage(slot, 0, AUTONUM, testName, "FAILED");
   } else {
      tester->DLogTestMessage(0, "Slot %d - %s PASSED", slot, testName);
   }

   return pass ? true : false;
}

//---------------------------------------------------------------------------------------------------------------------
// QtmuDirectPathOpenCircuitTest
// Measure offset voltage for all channels at Direct Path.
// Connecting all relays under test channel
// Ovi forcing 0V then measuring all offset voltages. 
//---------------------------------------------------------------------------------------------------------------------

/*Measure offset voltage for all channels at Direct Path.  
Ovi forcing 0V then measuring all offset voltages.*/

bool QtmuDirectPathOpenCircuitTest(UINT slot)
{
   unsigned int oviSlot;
   unsigned int channel;
   double termination_voltage = 0.0;
   char msg[512];
   BOOL pass = TRUE;

   // initial log
   tester->DLog(QTMU_CHECKER_DIRECT_OPEN_CIRCUIT_TEST_NUMBER,
                QTMU_CHECKER_DIRECT_OPEN_CIRCUIT_TEST_NAME, TRUE, TRUE,
                TRUE, U_BOOL, "", slot, 0);

   oviSlot = OviSlotForCageSlot(slot);

   // LEAVE THIS HERE FOR NOW, BUT TAKEIT OUT LATER!!!!!!!!!!!!!
   qtmu->SetRegister(slot, QTMU_MISC_RLYS, (unsigned short int) 0x0020);
   qtmu->WaituSec(QTMU_RELAY_DELAY);

   // Connect the QTMU calbus to the backplane
   qtmu->ConnectCalbusToBackplane(slot);

   // Connect OVI channel to backplane
   ovi->SetRelays(oviSlot, QTMU_CHECKER_OVI_CHANNEL, OVI_RELAY_CLOSE,
                  OVI_RELAY_CALIBRATION);
   ovi->ConnectLocalGroundSense(oviSlot, VI_RELAY_CLOSE);
   WaitmSec(QTMU_CHECKER_OVI_RELAY_DELAY);

   QtmuForceAllTests();
   for (channel = QTMU_SIGNAL1_A; channel <= QTMU_TOTAL_INPUTS_PER_BOARD;
        channel++) {
      // Only perform this test on channels that (so far) have connectivity
      if (DirectPathConnectivity[channel] || ForceAll) {
         sprintf(msg, "%s", qtmu_channel_names[channel]);

         // Connect the channel's direct path to the calbus
         qtmu->ConnectDirectPath(slot, channel, FilterNotSpecified,
                                 QTMU_MIN_DIRECT_PATH_VOLTAGE,
                                 QTMU_MAX_DIRECT_PATH_VOLTAGE);
         // Connect the channel's calbus to the direct path
         qtmu->ConnectCalBusPath(slot, channel);
         qtmu->WaituSec(2 * QTMU_RELAY_DELAY);

         ovi->SetCurrent(oviSlot, QTMU_CHECKER_OVI_CHANNEL,
                         QTMU_CHECKER_DIRECT_OPEN_CIRCUIT_TEST_CURRENT,
                         QTMU_CHECKER_DIRECT_OPEN_CIRCUIT_VOLTAGE_CLAMP,
                         -QTMU_CHECKER_DIRECT_OPEN_CIRCUIT_VOLTAGE_CLAMP,
                         VI_RANGE_5UA, VI_RANGE_16V);
         // Gate OVI on
         ovi->GateOn(oviSlot, QTMU_CHECKER_OVI_CHANNEL);
         WaitmSec(QTMU_CHECKER_OVI_SET_VOLTAGE_DELAY);

         // Measure the termination voltage
         termination_voltage = 0.0;
         termination_voltage =
             ovi->MeasureVoltage(oviSlot, QTMU_CHECKER_OVI_CHANNEL);

         pass &=
             tester->DLog(QTMU_CHECKER_DIRECT_OPEN_CIRCUIT_TEST_NUMBER +
                          (channel * 10),
                          "Open circuit termination voltage (offset voltage) ",
                          termination_voltage,
                          QTMU_CHECKER_MIN_DIRECT_OPEN_CIRCUIT_VOLTAGE,
                          QTMU_CHECKER_MAX_DIRECT_OPEN_CIRCUIT_VOLTAGE,
                          U_mV, msg, slot, channel);


//*********************************************
//THIS SECTION IS FOR TROUBLE SHOOTING

         if (!pass) {
            pass = false;       // Set a Breakpoint here for troubleshooting
         }
//*********************************************


         // Gate OVI off
         ovi->GateOff(oviSlot, QTMU_CHECKER_OVI_CHANNEL);
         WaitmSec(QTMU_CHECKER_OVI_RELAY_DELAY);

         // Disconnect the QTMU channel from the calbus
         qtmu->DisconnectPath(slot, channel);
         qtmu->WaituSec(QTMU_RELAY_DELAY);
      }

   }

   // Disconnect OVI from backplane
   ovi->SetRelays(oviSlot, QTMU_CHECKER_OVI_CHANNEL, OVI_RELAY_OPEN,
                  OVI_RELAY_CALIBRATION);
   ovi->ConnectLocalGroundSense(oviSlot, VI_RELAY_OPEN);
   WaitmSec(QTMU_CHECKER_OVI_RELAY_DELAY);


   // Disconnect the QTMU from the backplane
   qtmu->DisconnectCalbusFromBackplane(slot);
   WaitmSec(QTMU_CHECKER_OVI_RELAY_DELAY);

   // log result
   const char *testName = QTMU_CHECKER_DIRECT_OPEN_CIRCUIT_TEST_NAME;
   if (!pass) {
      tester->DLogFailMessage(slot, 0, AUTONUM, testName, "FAILED");
   } else {
      tester->DLogTestMessage(0, "Slot %d - %s PASSED", slot, testName);
   }

   return pass ? true : false;
}




//---------------------------------------------------------------------------------------------------------------------
// QtmuIndirectPathOpenCircuitTest
// Measure offset voltage for all channels at Indirect Path.  
// Ovi forcing 0V then measuring all offset voltages.
//---------------------------------------------------------------------------------------------------------------------


bool QtmuIndirectPathOpenCircuitTest(UINT slot)
{
   eQtmuFilter filter;
   unsigned int oviSlot;
   unsigned int channel;
   double termination_voltage = 0.0;
   char msg[512];
   BOOL pass = TRUE;

   // initial log
   tester->DLog(QTMU_CHECKER_INDIRECT_OPEN_CIRCUIT_TEST_NUMBER,
                QTMU_CHECKER_INDIRECT_OPEN_CIRCUIT_TEST_NAME, TRUE, TRUE,
                TRUE, U_BOOL, "", slot, 0);

   oviSlot = OviSlotForCageSlot(slot);

   // LEAVE THIS HERE FOR NOW, BUT TAKEIT OUT LATER!!!!!!!!!!!!!
   qtmu->SetRegister(slot, QTMU_MISC_RLYS, (unsigned short int) 0x0020);
   qtmu->WaituSec(QTMU_RELAY_DELAY);

   // Connect the QTMU calbus to the backplane
   qtmu->ConnectCalbusToBackplane(slot);

   // Connect OVI channel to backplane
   ovi->SetRelays(oviSlot, QTMU_CHECKER_OVI_CHANNEL, OVI_RELAY_CLOSE,
                  OVI_RELAY_CALIBRATION);
   ovi->ConnectLocalGroundSense(oviSlot, VI_RELAY_CLOSE);
   WaitmSec(QTMU_CHECKER_OVI_RELAY_DELAY);

   QtmuForceAllTests();
   for (channel = QTMU_SIGNAL1_A; channel <= QTMU_TOTAL_INPUTS_PER_BOARD;
        channel++) {
      for (filter = Filter100KHz; filter <= Filter10MHz; filter++) {
         // Only perform this test on channels that (so far) have connectivity
         if (FilteredPathConnectivity[channel][IndirectPath][filter]
             || ForceAll) {
            sprintf(msg, "%s - %s", qtmu_channel_names[channel],
                    qtmu_filter_names[filter]);

            // Connect the QTMU channel indirect path to the calbus
            qtmu->ConnectDirectPath(slot, channel, filter,
                                    QTMU_MIN_DIRECT_PATH_VOLTAGE,
                                    QTMU_MAX_DIRECT_PATH_VOLTAGE);
            // Connect the QTMU channel's calbus to indirect path 
            qtmu->ConnectCalBusPath(slot, channel);
            qtmu->WaituSec(2 * QTMU_RELAY_DELAY);

            //ovi forcing 0V
            ovi->SetCurrent(oviSlot, QTMU_CHECKER_OVI_CHANNEL,
                            QTMU_CHECKER_INDIRECT_OPEN_CIRCUIT_TEST_CURRENT,
                            QTMU_CHECKER_INDIRECT_OPEN_CIRCUIT_VOLTAGE_CLAMP,
                            -QTMU_CHECKER_INDIRECT_OPEN_CIRCUIT_VOLTAGE_CLAMP,
                            VI_RANGE_5UA, VI_RANGE_16V);
            // Gate OVI on
            ovi->GateOn(oviSlot, QTMU_CHECKER_OVI_CHANNEL);
            WaitmSec(QTMU_CHECKER_OVI_SET_VOLTAGE_DELAY);

            // Measure the termination voltage
            termination_voltage = 0.0;
            termination_voltage =
                ovi->MeasureVoltage(oviSlot, QTMU_CHECKER_OVI_CHANNEL);

            pass &=
                tester->
                DLog(QTMU_CHECKER_INDIRECT_OPEN_CIRCUIT_TEST_NUMBER +
                     (channel * 10) + (filter + 1),
                     "Open circuit termination voltage (offset voltage)",
                     termination_voltage,
                     QTMU_CHECKER_MIN_INDIRECT_OPEN_CIRCUIT_VOLTAGE,
                     QTMU_CHECKER_MAX_INDIRECT_OPEN_CIRCUIT_VOLTAGE, U_mV,
                     msg, slot, channel);


//*********************************************
//THIS SECTION IS FOR TROUBLE SHOOTING

            if (!pass) {
               pass = false;    // Set a Breakpoint here for troubleshooting
            }
//*********************************************


            // Gate OVI off
            ovi->GateOff(oviSlot, QTMU_CHECKER_OVI_CHANNEL);
            WaitmSec(QTMU_CHECKER_OVI_RELAY_DELAY);

            // Disconnect the QTMU channel from the calbus
            qtmu->DisconnectPath(slot, channel);
            qtmu->WaituSec(QTMU_RELAY_DELAY);
         }
      }
   }

   // Disconnect OVI from backplane
   ovi->SetRelays(oviSlot, QTMU_CHECKER_OVI_CHANNEL, OVI_RELAY_OPEN,
                  OVI_RELAY_CALIBRATION);
   ovi->ConnectLocalGroundSense(oviSlot, VI_RELAY_OPEN);
   WaitmSec(QTMU_CHECKER_OVI_RELAY_DELAY);


   // Disconnect the QTMU calbus from the backplane
   qtmu->DisconnectCalbusFromBackplane(slot);
   WaitmSec(QTMU_CHECKER_OVI_RELAY_DELAY);

   // log result
   const char *testName = QTMU_CHECKER_INDIRECT_OPEN_CIRCUIT_TEST_NAME;
   if (!pass) {
      tester->DLogFailMessage(slot, 0, AUTONUM, testName, "FAILED");
   } else {
      tester->DLogTestMessage(0, "Slot %d - %s PASSED", slot, testName);
   }

   return pass ? true : false;
}



//---------------------------------------------------------------------------------------------------------------------
// QtmuBufferedPath25VOpenCircuitTest
// Measure offset voltage for all channels at BufferedPath25V Path.  
// Connect all relays of channel under test
// Ovi forcing 0V then measuring all offset voltages. 

//---------------------------------------------------------------------------------------------------------------------


bool QtmuBufferedPath25VOpenCircuitTest(UINT slot)
{
   eQtmuFilter filter;
   unsigned int oviSlot;
   unsigned int channel;
   double termination_voltage = 0.0;
   char msg[512];
   BOOL pass = TRUE;

   // initial log
   tester->DLog(QTMU_CHECKER_BUFFERED_25V_OPEN_CIRCUIT_TEST_NUMBER,
                QTMU_CHECKER_BUFFERED_25V_OPEN_CIRCUIT_TEST_NAME, TRUE,
                TRUE, TRUE, U_BOOL, "", slot, 0);

   oviSlot = OviSlotForCageSlot(slot);

   // LEAVE THIS HERE FOR NOW, BUT TAKEIT OUT LATER!!!!!!!!!!!!!
   qtmu->SetRegister(slot, QTMU_MISC_RLYS, (unsigned short int) 0x0020);
   qtmu->WaituSec(QTMU_RELAY_DELAY);

   // Connect the QTMU calbus to the backplane
   qtmu->ConnectCalbusToBackplane(slot);

   // Connect OVI channel to backplane
   ovi->SetRelays(oviSlot, QTMU_CHECKER_OVI_CHANNEL, OVI_RELAY_CLOSE,
                  OVI_RELAY_CALIBRATION);
   ovi->ConnectLocalGroundSense(oviSlot, VI_RELAY_CLOSE);
   WaitmSec(QTMU_CHECKER_OVI_RELAY_DELAY);

   QtmuForceAllTests();
   for (channel = QTMU_SIGNAL1_A; channel <= QTMU_TOTAL_INPUTS_PER_BOARD;
        channel++) {
      for (filter = Filter100KHz; filter <= Filter10MHz; filter++) {
         // Only perform this test on channels that (so far) have connectivity
         if (FilteredPathConnectivity[channel][BufferedPath_25V][filter]
             || ForceAll) {
            sprintf(msg, "%s - %s", qtmu_channel_names[channel],
                    qtmu_filter_names[filter]);

            // Connect the QTMU channel 25V path to the calbus
            qtmu->ConnectBufferedPath(slot, channel, filter,
                                      QTMU_MIN_BUFFERED_PATH_25V_VOLTAGE,
                                      QTMU_MAX_BUFFERED_PATH_25V_VOLTAGE);
            //Set Wiper to 0
            qtmu->SetCalpot(slot, channel, wiperA, 0);
            // Connect the QTMU channel's calbus to 25V path
            qtmu->ConnectCalBusPath(slot, channel);
            qtmu->WaituSec(2 * QTMU_RELAY_DELAY);

            // OVI forcing 0V
            ovi->SetCurrent(oviSlot, QTMU_CHECKER_OVI_CHANNEL,
                            QTMU_CHECKER_BUFFERED_25V_OPEN_CIRCUIT_TEST_CURRENT,
                            QTMU_CHECKER_BUFFERED_25V_OPEN_CIRCUIT_VOLTAGE_CLAMP,
                            -QTMU_CHECKER_BUFFERED_25V_OPEN_CIRCUIT_VOLTAGE_CLAMP,
                            VI_RANGE_5UA, VI_RANGE_16V);
            // Gate OVI on
            ovi->GateOn(oviSlot, QTMU_CHECKER_OVI_CHANNEL);
            WaitmSec(QTMU_CHECKER_OVI_SET_VOLTAGE_DELAY);

            // Measure the termination voltage
            termination_voltage = 0.0;
            termination_voltage =
                ovi->MeasureVoltage(oviSlot, QTMU_CHECKER_OVI_CHANNEL);

            pass &=
                tester->
                DLog(QTMU_CHECKER_BUFFERED_25V_OPEN_CIRCUIT_TEST_NUMBER +
                     (channel * 10) + (filter + 1),
                     "Open circuit termination voltage (offset voltage)",
                     termination_voltage,
                     QTMU_CHECKER_MIN_BUFFERED_25V_OPEN_CIRCUIT_VOLTAGE,
                     QTMU_CHECKER_MAX_BUFFERED_25V_OPEN_CIRCUIT_VOLTAGE,
                     U_mV, msg, slot, channel);


//*********************************************
//THIS SECTION IS FOR TROUBLE SHOOTING

            if (!pass) {
               pass = false;    // Set a Breakpoint here for troubleshooting
            }
//*********************************************

            // Gate OVI off
            ovi->GateOff(oviSlot, QTMU_CHECKER_OVI_CHANNEL);
            WaitmSec(QTMU_CHECKER_OVI_RELAY_DELAY);

            // Disconnect the QTMU channel from the calbus
            qtmu->DisconnectPath(slot, channel);
            qtmu->WaituSec(QTMU_RELAY_DELAY);
         }
      }
   }


   // Disconnect OVI from backplane
   ovi->SetRelays(oviSlot, QTMU_CHECKER_OVI_CHANNEL, OVI_RELAY_OPEN,
                  OVI_RELAY_CALIBRATION);
   ovi->ConnectLocalGroundSense(oviSlot, VI_RELAY_OPEN);
   WaitmSec(QTMU_CHECKER_OVI_RELAY_DELAY);


   // Disconnect the QTMU calbus from the backplane
   qtmu->DisconnectCalbusFromBackplane(slot);
   WaitmSec(QTMU_CHECKER_OVI_RELAY_DELAY);

   // log result
   const char *testName = QTMU_CHECKER_BUFFERED_25V_OPEN_CIRCUIT_TEST_NAME;
   if (!pass) {
      tester->DLogFailMessage(slot, 0, AUTONUM, testName, "FAILED");
   } else {
      tester->DLogTestMessage(0, "Slot %d - %s PASSED", slot, testName);
   }

   return pass ? true : false;
}




//---------------------------------------------------------------------------------------------------------------------
// QtmuBufferedPath25VOpenCircuitWiperTest
//Measure offset voltage for all channels at BufferedPath25V Path.  
//Test 1 = Set Wiper to 0  = 0ohm
//Ovi forcing 0V then measuring all offset voltages.
//Test 2 = Set Wiper to 255 = 20kohm
//---------------------------------------------------------------------------------------------------------------------


bool QtmuBufferedPath25VOpenCircuitWiperTest(UINT slot)
{
   eQtmuFilter filter;
   unsigned int oviSlot;
   unsigned int channel;
   double termination_voltage = 0.0;
   char msg[512];
   BOOL pass = TRUE;
   BOOL pass_overall = TRUE;
   int wiper[2] = { 0, 255 };
   // initial log
   tester->DLog(QTMU_CHECKER_BUFFERED_25V_OPEN_CIRCUIT_WIPER_TEST_NUMBER,
                QTMU_CHECKER_BUFFERED_25V_OPEN_CIRCUIT_WIPER_TEST_NAME,
                TRUE, TRUE, TRUE, U_BOOL, "", slot, 0);

   oviSlot = OviSlotForCageSlot(slot);

   // LEAVE THIS HERE FOR NOW, BUT TAKEIT OUT LATER!!!!!!!!!!!!!
   qtmu->SetRegister(slot, QTMU_MISC_RLYS, (unsigned short int) 0x0020);
   qtmu->WaituSec(QTMU_RELAY_DELAY);

   // Connect the QTMU calbus to the backplane
   qtmu->ConnectCalbusToBackplane(slot);

   // Connect OVI channel to backplane
   ovi->SetRelays(oviSlot, QTMU_CHECKER_OVI_CHANNEL, OVI_RELAY_CLOSE,
                  OVI_RELAY_CALIBRATION);
   ovi->ConnectLocalGroundSense(oviSlot, VI_RELAY_CLOSE);
   WaitmSec(QTMU_CHECKER_OVI_RELAY_DELAY);

   QtmuForceAllTests();

//*********************************************************
// TESTING WIPER AT 0 = 0 ohm & 20K ohm
//*********************************************************
   for (int i = 0; i <= 1; i++) //wiper selection from 0 to 20k
   {
      for (channel = QTMU_SIGNAL1_A;
           channel <= QTMU_TOTAL_INPUTS_PER_BOARD; channel++) {
         for (filter = Filter100KHz; filter <= Filter100KHz; filter++) {
            // Only perform this test on channels that (so far) have connectivity
            if (FilteredPathConnectivity[channel][BufferedPath_25V][filter]
                || ForceAll) {
               sprintf(msg, "%s - %s", qtmu_channel_names[channel],
                       qtmu_filter_names[filter]);
               // Connect the QTMU channel 25V path to the calbus
               qtmu->ConnectBufferedPath(slot, channel, filter,
                                         QTMU_MIN_BUFFERED_PATH_25V_VOLTAGE,
                                         QTMU_MAX_BUFFERED_PATH_25V_VOLTAGE);
               //Connect calbus to 25V buffered path       
               qtmu->ConnectCalBusPath(slot, channel);
               // Set Calbus to 0
               qtmu->SetCalpot(slot, channel, wiperA,
                               (unsigned char) wiper[i]);
               qtmu->WaituSec(2 * QTMU_RELAY_DELAY);

               // OVI forcing 0V
               ovi->SetCurrent(oviSlot, QTMU_CHECKER_OVI_CHANNEL,
                               QTMU_CHECKER_BUFFERED_25V_OPEN_CIRCUIT_TEST_CURRENT,
                               QTMU_CHECKER_BUFFERED_25V_OPEN_CIRCUIT_VOLTAGE_CLAMP,
                               -QTMU_CHECKER_BUFFERED_25V_OPEN_CIRCUIT_VOLTAGE_CLAMP,
                               VI_RANGE_5UA, VI_RANGE_16V);
               // Gate OVI on
               ovi->GateOn(oviSlot, QTMU_CHECKER_OVI_CHANNEL);
               WaitmSec(QTMU_CHECKER_OVI_SET_VOLTAGE_DELAY);

               // Measure the termination voltage
               termination_voltage = 0.0;
               termination_voltage =
                   ovi->MeasureVoltage(oviSlot, QTMU_CHECKER_OVI_CHANNEL);

               if (i == 0)

                  pass &=
                      tester->
                      DLog
                      (QTMU_CHECKER_BUFFERED_25V_OPEN_CIRCUIT_WIPER_TEST_NUMBER
                       + (channel * 10) + (filter + 1),
                       "Open circuit-> WIPER at 0 termination voltage (offset voltage)",
                       termination_voltage,
                       QTMU_CHECKER_MIN_BUFFERED_25V_OPEN_CIRCUIT_VOLTAGE_WIPER_0,
                       QTMU_CHECKER_MAX_BUFFERED_25V_OPEN_CIRCUIT_VOLTAGE_WIPER_0,
                       U_mV, msg, slot, channel);

               else
                  pass &=
                      tester->
                      DLog
                      (QTMU_CHECKER_BUFFERED_25V_OPEN_CIRCUIT_WIPER_TEST_NUMBER
                       + (channel * 10) + (filter + 1),
                       "Open circuit-> WIPER at 255 termination voltage (offset voltage)",
                       termination_voltage,
                       QTMU_CHECKER_MIN_BUFFERED_25V_OPEN_CIRCUIT_VOLTAGE_WIPER_255,
                       QTMU_CHECKER_MAX_BUFFERED_25V_OPEN_CIRCUIT_VOLTAGE_WIPER_255,
                       U_mV, msg, slot, channel);

               pass_overall &= pass;
//*********************************************
//THIS SECTION IS FOR TROUBLE SHOOTING

               if (!pass) {
                  pass = false; // Set a Breakpoint here for troubleshooting
               }
//*********************************************

               // Gate OVI off
               ovi->GateOff(oviSlot, QTMU_CHECKER_OVI_CHANNEL);
               WaitmSec(QTMU_CHECKER_OVI_RELAY_DELAY);
               // Disconnect the QTMU channel from the calbus
               qtmu->DisconnectPath(slot, channel);
               WaitmSec(QTMU_CHECKER_OVI_RELAY_DELAY);
               qtmu->SetCalpot(slot, channel, wiperA, 0);
               WaitmSec(QTMU_CHECKER_OVI_RELAY_DELAY);
            }
         }
      }

   }
   // Disconnect OVI from backplane
   ovi->SetRelays(oviSlot, QTMU_CHECKER_OVI_CHANNEL, OVI_RELAY_OPEN,
                  OVI_RELAY_CALIBRATION);
   ovi->ConnectLocalGroundSense(oviSlot, VI_RELAY_OPEN);
   WaitmSec(QTMU_CHECKER_OVI_RELAY_DELAY);


   // Disconnect the QTMU calbus from the backplane
   qtmu->DisconnectCalbusFromBackplane(slot);
   WaitmSec(QTMU_CHECKER_OVI_RELAY_DELAY);

   // log result
   const char *testName =
       QTMU_CHECKER_BUFFERED_25V_OPEN_CIRCUIT_WIPER_TEST_NAME;
   if (!pass_overall) {
      tester->DLogFailMessage(slot, 0, AUTONUM, testName, "FAILED");
   } else {
      tester->DLogTestMessage(0, "Slot %d - %s PASSED", slot, testName);
   }

   return pass_overall ? true : false;
}




//---------------------------------------------------------------------------------------------------------------------
// QtmuBufferedPath100VOpenCircuitTest
//---------------------------------------------------------------------------------------------------------------------
bool QtmuBufferedPath100VOpenCircuitTest(UINT slot)
{
   eQtmuFilter filter;
   unsigned int oviSlot;
   unsigned int channel;
   double termination_voltage = 0.0;
   char msg[512];
   BOOL pass = TRUE;

   // initial log
   tester->DLog(QTMU_CHECKER_BUFFERED_100V_OPEN_CIRCUIT_TEST_NUMBER,
                QTMU_CHECKER_BUFFERED_100V_OPEN_CIRCUIT_TEST_NAME, TRUE,
                TRUE, TRUE, U_BOOL, "", slot, 0);

   oviSlot = OviSlotForCageSlot(slot);

   // LEAVE THIS HERE FOR NOW, BUT TAKEIT OUT LATER!!!!!!!!!!!!!
   qtmu->SetRegister(slot, QTMU_MISC_RLYS, (unsigned short int) 0x0020);
   qtmu->WaituSec(QTMU_RELAY_DELAY);

   // Connect the QTMU calbus to the backplane
   qtmu->ConnectCalbusToBackplane(slot);

   // Connect OVI channel to backplane
   ovi->SetRelays(oviSlot, QTMU_CHECKER_OVI_CHANNEL, OVI_RELAY_CLOSE,
                  OVI_RELAY_CALIBRATION);
   ovi->ConnectLocalGroundSense(oviSlot, VI_RELAY_CLOSE);
   WaitmSec(QTMU_CHECKER_OVI_RELAY_DELAY);

   QtmuForceAllTests();
   for (channel = QTMU_SIGNAL1_A; channel <= QTMU_TOTAL_INPUTS_PER_BOARD;
        channel++) {
      for (filter = Filter100KHz; filter <= Filter10MHz; filter++) {
         // Only perform this test on channels that (so far) have connectivity
         if (FilteredPathConnectivity[channel][BufferedPath_100V][filter]
             || ForceAll) {
            sprintf(msg, "%s - %s", qtmu_channel_names[channel],
                    qtmu_filter_names[filter]);

            // Connect the QTMU channel 100V path to the calbus
            qtmu->ConnectBufferedPath(slot, channel, filter,
                                      QTMU_MIN_BUFFERED_PATH_100V_VOLTAGE,
                                      QTMU_MAX_BUFFERED_PATH_100V_VOLTAGE);
            // Set Wiper to 0
            qtmu->SetCalpot(slot, channel, wiperB, 0);
            // Connect channel's calbus to 100V path
            qtmu->ConnectCalBusPath(slot, channel);
            qtmu->WaituSec(2 * QTMU_RELAY_DELAY);

            // OVI forcing 0V
            ovi->SetCurrent(oviSlot, QTMU_CHECKER_OVI_CHANNEL,
                            QTMU_CHECKER_BUFFERED_100V_OPEN_CIRCUIT_TEST_CURRENT,
                            QTMU_CHECKER_BUFFERED_100V_OPEN_CIRCUIT_VOLTAGE_CLAMP,
                            -QTMU_CHECKER_BUFFERED_100V_OPEN_CIRCUIT_VOLTAGE_CLAMP,
                            VI_RANGE_5UA, VI_RANGE_16V);
            // Gate OVI on
            ovi->GateOn(oviSlot, QTMU_CHECKER_OVI_CHANNEL);
            WaitmSec(QTMU_CHECKER_OVI_SET_VOLTAGE_DELAY);

            // Measure the termination voltage
            termination_voltage = 0.0;
            termination_voltage =
                ovi->MeasureVoltage(oviSlot, QTMU_CHECKER_OVI_CHANNEL);

            pass &=
                tester->
                DLog(QTMU_CHECKER_BUFFERED_100V_OPEN_CIRCUIT_TEST_NUMBER +
                     (channel * 10) + (filter + 1),
                     "Open circuit termination voltage (offset voltage) ",
                     termination_voltage,
                     QTMU_CHECKER_MIN_BUFFERED_100V_OPEN_CIRCUIT_VOLTAGE,
                     QTMU_CHECKER_MAX_BUFFERED_100V_OPEN_CIRCUIT_VOLTAGE,
                     U_mV, msg, slot, channel);


//*********************************************
//THIS SECTION IS FOR TROUBLE SHOOTING

            if (!pass) {
               pass = false;    // Set a Breakpoint here for troubleshooting
            }
//*********************************************

            // Gate OVI off
            ovi->GateOff(oviSlot, QTMU_CHECKER_OVI_CHANNEL);
            WaitmSec(QTMU_CHECKER_OVI_RELAY_DELAY);

            // Disconnect the QTMU channel from the calbus
            qtmu->SetCalpot(slot, channel, wiperB, 0);
            qtmu->DisconnectPath(slot, channel);
            qtmu->WaituSec(QTMU_RELAY_DELAY);
         }
      }
   }

   // Disconnect OVI from backplane
   ovi->SetRelays(oviSlot, QTMU_CHECKER_OVI_CHANNEL, OVI_RELAY_OPEN,
                  OVI_RELAY_CALIBRATION);
   ovi->ConnectLocalGroundSense(oviSlot, VI_RELAY_OPEN);
   WaitmSec(QTMU_CHECKER_OVI_RELAY_DELAY);


   // Disconnect the QTMU calbus from the backplane
   qtmu->DisconnectCalbusFromBackplane(slot);
   WaitmSec(QTMU_CHECKER_OVI_RELAY_DELAY);

   // log result
   const char *testName =
       QTMU_CHECKER_BUFFERED_100V_OPEN_CIRCUIT_TEST_NAME;
   if (!pass) {
      tester->DLogFailMessage(slot, 0, AUTONUM, testName, "FAILED");
   } else {
      tester->DLogTestMessage(0, "Slot %d - %s PASSED", slot, testName);
   }

   return pass ? true : false;
}



//---------------------------------------------------------------------------------------------------------------------
// QtmuBufferedPath100VOpenCircuitWiperTest
//Measure offset voltage for all channels at BufferedPath100V Path.  
//Test 1 = Set Wiper to 0  = 0ohm
//Ovi forcing 0V then measuring all offset voltages.
//Test 2 = Set Wiper to 255 = 20kohm
//---------------------------------------------------------------------------------------------------------------------
bool QtmuBufferedPath100VOpenCircuitWiperTest(UINT slot)
{
   eQtmuFilter filter;
   unsigned int oviSlot;
   unsigned int channel;
   double termination_voltage = 0.0;
   char msg[512];
   BOOL pass = TRUE;
   int wiper[2] = { 0, 255 };
   BOOL pass_overall = TRUE;
   // initial log
   tester->DLog(QTMU_CHECKER_BUFFERED_100V_OPEN_CIRCUIT_WIPER_TEST_NUMBER,
                QTMU_CHECKER_BUFFERED_100V_OPEN_CIRCUIT_WIPER_TEST_NAME,
                TRUE, TRUE, TRUE, U_BOOL, "", slot, 0);

   oviSlot = OviSlotForCageSlot(slot);

   // LEAVE THIS HERE FOR NOW, BUT TAKEIT OUT LATER!!!!!!!!!!!!!
   qtmu->SetRegister(slot, QTMU_MISC_RLYS, (unsigned short int) 0x0020);
   qtmu->WaituSec(QTMU_RELAY_DELAY);

   // Connect the QTMU calbus to the backplane
   qtmu->ConnectCalbusToBackplane(slot);

   // Connect OVI channel to backplane
   ovi->SetRelays(oviSlot, QTMU_CHECKER_OVI_CHANNEL, OVI_RELAY_CLOSE,
                  OVI_RELAY_CALIBRATION);
   ovi->ConnectLocalGroundSense(oviSlot, VI_RELAY_CLOSE);
   WaitmSec(QTMU_CHECKER_OVI_RELAY_DELAY);

   QtmuForceAllTests();

//*********************************************************
// TESTING WIPER AT 0 = 0 & 20k ohm
//*********************************************************

   for (int i = 0; i <= 1; i++) {
      for (channel = QTMU_SIGNAL1_A;
           channel <= QTMU_TOTAL_INPUTS_PER_BOARD; channel++) {
         for (filter = Filter100KHz; filter <= Filter100KHz; filter++) {
            // Only perform this test on channels that (so far) have connectivity
            if (FilteredPathConnectivity[channel][BufferedPath_100V]
                [filter] || ForceAll) {
               sprintf(msg, "%s - %s", qtmu_channel_names[channel],
                       qtmu_filter_names[filter]);

               // Connect the QTMU channel indirect path to the calbus
               qtmu->ConnectBufferedPath(slot, channel, filter,
                                         QTMU_MIN_BUFFERED_PATH_100V_VOLTAGE,
                                         QTMU_MAX_BUFFERED_PATH_100V_VOLTAGE);
               // Connect the QTMU channel's calbus to 100V path
               qtmu->ConnectCalBusPath(slot, channel);
               // Set Wiper = 0 = 0hom
               qtmu->SetCalpot(slot, channel, wiperB,
                               (unsigned char) wiper[i]);
               qtmu->WaituSec(2 * QTMU_RELAY_DELAY);

               //OVI forcing 0V
               ovi->SetCurrent(oviSlot, QTMU_CHECKER_OVI_CHANNEL,
                               QTMU_CHECKER_BUFFERED_100V_OPEN_CIRCUIT_TEST_CURRENT,
                               QTMU_CHECKER_BUFFERED_100V_OPEN_CIRCUIT_VOLTAGE_CLAMP,
                               -QTMU_CHECKER_BUFFERED_100V_OPEN_CIRCUIT_VOLTAGE_CLAMP,
                               VI_RANGE_5UA, VI_RANGE_16V);
               // Gate OVI on
               ovi->GateOn(oviSlot, QTMU_CHECKER_OVI_CHANNEL);
               WaitmSec(QTMU_CHECKER_OVI_SET_VOLTAGE_DELAY);

               // Measure the termination voltage
               termination_voltage = 0.0;
               termination_voltage =
                   ovi->MeasureVoltage(oviSlot, QTMU_CHECKER_OVI_CHANNEL);

               if (i == 0)
                  pass &=
                      tester->
                      DLog
                      (QTMU_CHECKER_BUFFERED_100V_OPEN_CIRCUIT_WIPER_TEST_NUMBER
                       + (channel * 10) + (filter + 1),
                       "Open circuit-> WIPER at 0 termination voltage (offset voltage) ",
                       termination_voltage,
                       QTMU_CHECKER_MIN_BUFFERED_100V_OPEN_CIRCUIT_VOLTAGE_WIPER_0,
                       QTMU_CHECKER_MAX_BUFFERED_100V_OPEN_CIRCUIT_VOLTAGE_WIPER_0,
                       U_mV, msg, slot, channel);

               else
                  pass &=
                      tester->
                      DLog
                      (QTMU_CHECKER_BUFFERED_100V_OPEN_CIRCUIT_WIPER_TEST_NUMBER
                       + (channel * 10) + (filter + 1),
                       "Open circuit-> WIPER at 255 termination voltage (offset voltage) ",
                       termination_voltage,
                       QTMU_CHECKER_MIN_BUFFERED_100V_OPEN_CIRCUIT_VOLTAGE_WIPER_255,
                       QTMU_CHECKER_MAX_BUFFERED_100V_OPEN_CIRCUIT_VOLTAGE_WIPER_255,
                       U_mV, msg, slot, channel);

               pass_overall &= pass;
//*********************************************
//THIS SECTION IS FOR TROUBLE SHOOTING

               if (!pass) {
                  pass = false; // Set a Breakpoint here for troubleshooting
               }
//*********************************************

               // Gate OVI off
               ovi->GateOff(oviSlot, QTMU_CHECKER_OVI_CHANNEL);
               WaitmSec(QTMU_CHECKER_OVI_RELAY_DELAY);
               qtmu->DisconnectPath(slot, channel);
               qtmu->SetCalpot(slot, channel, wiperB, 0);
               qtmu->WaituSec(QTMU_RELAY_DELAY);


            }
         }
      }

   }

   // Disconnect OVI from backplane
   ovi->SetRelays(oviSlot, QTMU_CHECKER_OVI_CHANNEL, OVI_RELAY_OPEN,
                  OVI_RELAY_CALIBRATION);
   ovi->ConnectLocalGroundSense(oviSlot, VI_RELAY_OPEN);
   WaitmSec(QTMU_CHECKER_OVI_RELAY_DELAY);


   // Disconnect the QTMU calbus from the backplane
   qtmu->DisconnectCalbusFromBackplane(slot);
   WaitmSec(QTMU_CHECKER_OVI_RELAY_DELAY);

   // log result
   const char *testName =
       QTMU_CHECKER_BUFFERED_100V_OPEN_CIRCUIT_WIPER_TEST_NAME;
   if (!pass_overall) {
      tester->DLogFailMessage(slot, 0, AUTONUM, testName, "FAILED");
   } else {
      tester->DLogTestMessage(0, "Slot %d - %s PASSED", slot, testName);
   }

   return pass_overall ? true : false;
}




//---------------------------------------------------------------------------------------------------------------------
// QtmuDirectPathProtectionClampTest
//---------------------------------------------------------------------------------------------------------------------
bool QtmuDirectPathProtectionClampTest(UINT slot)
{
   unsigned int oviSlot;
   unsigned int channel;
   double protection_voltage = 0.0;
   char msg[512];
   BOOL pass = TRUE;

   // initial log
   tester->DLog(QTMU_CHECKER_DIRECT_PROTECTION_CLAMP_TEST_NUMBER,
                QTMU_CHECKER_DIRECT_PROTECTION_CLAMP_TEST_NAME, TRUE, TRUE,
                TRUE, U_BOOL, "", slot, 0);

   oviSlot = OviSlotForCageSlot(slot);

   // LEAVE THIS HERE FOR NOW, BUT TAKEIT OUT LATER!!!!!!!!!!!!!
   qtmu->SetRegister(slot, QTMU_MISC_RLYS, (unsigned short int) 0x0020);
   qtmu->WaituSec(QTMU_RELAY_DELAY);

   // Connect the QTMU calbus to the backplane
   qtmu->ConnectCalbusToBackplane(slot);

   // Connect OVI channel to backplane
   ovi->SetRelays(oviSlot, QTMU_CHECKER_OVI_CHANNEL, OVI_RELAY_CLOSE,
                  OVI_RELAY_CALIBRATION);
   ovi->ConnectLocalGroundSense(oviSlot, VI_RELAY_CLOSE);
   WaitmSec(QTMU_CHECKER_OVI_RELAY_DELAY);

   QtmuForceAllTests();
   for (channel = QTMU_SIGNAL1_A; channel <= QTMU_TOTAL_INPUTS_PER_BOARD;
        channel++) {
      // Only perform this test on channels that (so far) have connectivity
      if (DirectPathConnectivity[channel] || ForceAll) {
         sprintf(msg, "%s", qtmu_channel_names[channel]);
         // Connect the channel's direct path to the calbus
         qtmu->ConnectDirectPath(slot, channel, FilterNotSpecified,
                                 QTMU_MIN_DIRECT_PATH_VOLTAGE,
                                 QTMU_MAX_DIRECT_PATH_VOLTAGE);
         qtmu->ConnectCalBusPath(slot, channel);
         qtmu->WaituSec(2 * QTMU_RELAY_DELAY);

         ovi->SetCurrent(oviSlot, QTMU_CHECKER_OVI_CHANNEL,
                         QTMU_CHECKER_DIRECT_PROTECTION_CLAMP_TEST_CURRENT,
                         QTMU_CHECKER_DIRECT_PROTECTION_CLAMP_VOLTAGE_CLAMP,
                         -QTMU_CHECKER_DIRECT_PROTECTION_CLAMP_VOLTAGE_CLAMP,
                         VI_RANGE_1A, VI_RANGE_16V);
         // Gate OVI on
         ovi->GateOn(oviSlot, QTMU_CHECKER_OVI_CHANNEL);
         WaitmSec(QTMU_CHECKER_OVI_SET_VOLTAGE_DELAY);

         // Measure voltage
         protection_voltage = 0.0;
         protection_voltage =
             ovi->MeasureVoltage(oviSlot, QTMU_CHECKER_OVI_CHANNEL);

         pass &=
             tester->
             DLog(QTMU_CHECKER_DIRECT_PROTECTION_CLAMP_TEST_NUMBER +
                  (channel * 10), "Protection clamp voltage (vpos)",
                  protection_voltage,
                  QTMU_CHECKER_MIN_DIRECT_PROTECTION_CLAMP_VOLTAGE,
                  QTMU_CHECKER_MAX_DIRECT_PROTECTION_CLAMP_VOLTAGE, U_mV,
                  msg, slot, channel);


         ovi->SetCurrent(oviSlot, QTMU_CHECKER_OVI_CHANNEL,
                         -QTMU_CHECKER_DIRECT_PROTECTION_CLAMP_TEST_CURRENT,
                         QTMU_CHECKER_DIRECT_PROTECTION_CLAMP_VOLTAGE_CLAMP,
                         -QTMU_CHECKER_DIRECT_PROTECTION_CLAMP_VOLTAGE_CLAMP,
                         VI_RANGE_1A, VI_RANGE_16V);


         WaitmSec(QTMU_CHECKER_OVI_SET_VOLTAGE_DELAY);

         // Measure voltage
         protection_voltage = 0.0;
         protection_voltage =
             ovi->MeasureVoltage(oviSlot, QTMU_CHECKER_OVI_CHANNEL);

         pass &=
             tester->
             DLog(QTMU_CHECKER_DIRECT_PROTECTION_CLAMP_TEST_NUMBER +
                  (channel * 10) + 1, "Protection clamp voltage (vneg)",
                  protection_voltage,
                  QTMU_CHECKER_MIN_DIRECT_PROTECTION_CLAMP_VOLTAGE_NEG,
                  QTMU_CHECKER_MAX_DIRECT_PROTECTION_CLAMP_VOLTAGE_NEG,
                  U_mV, msg, slot, channel);

//*********************************************
//THIS SECTION IS FOR TROUBLE SHOOTING

         if (!pass) {
            pass = false;       // Set a Breakpoint here for troubleshooting
         }
//*********************************************

         // Gate OVI off
         ovi->GateOff(oviSlot, QTMU_CHECKER_OVI_CHANNEL);
         WaitmSec(QTMU_CHECKER_OVI_RELAY_DELAY);
         // Disconnect the QTMU channel from the calbus
         qtmu->DisconnectPath(slot, channel);
         qtmu->WaituSec(QTMU_RELAY_DELAY);
      }
   }

   // Disconnect OVI from backplane
   ovi->SetRelays(oviSlot, QTMU_CHECKER_OVI_CHANNEL, OVI_RELAY_OPEN,
                  OVI_RELAY_CALIBRATION);
   ovi->ConnectLocalGroundSense(oviSlot, VI_RELAY_OPEN);
   WaitmSec(QTMU_CHECKER_OVI_RELAY_DELAY);


   // Disconnect the QTMU from the backplane
   qtmu->DisconnectCalbusFromBackplane(slot);
   qtmu->WaituSec(QTMU_RELAY_DELAY);

   // log result
   const char *testName = QTMU_CHECKER_DIRECT_PROTECTION_CLAMP_TEST_NAME;
   if (!pass) {
      tester->DLogFailMessage(slot, 0, AUTONUM, testName, "FAILED");
   } else {
      tester->DLogTestMessage(0, "Slot %d - %s PASSED", slot, testName);
   }

   return pass ? true : false;
}


//---------------------------------------------------------------------------------------------------------------------
// QtmuIndirectPathProtectionClampTest
//---------------------------------------------------------------------------------------------------------------------
bool QtmuIndirectPathProtectionClampTest(UINT slot)
{
   unsigned int oviSlot;
   unsigned int channel;
   double protection_voltage;
   char msg[512];
   BOOL pass = TRUE;

   // initial log
   tester->DLog(QTMU_CHECKER_INDIRECT_PROTECTION_CLAMP_TEST_NUMBER,
                QTMU_CHECKER_INDIRECT_PROTECTION_CLAMP_TEST_NAME, TRUE,
                TRUE, TRUE, U_BOOL, "", slot, 0);

   oviSlot = OviSlotForCageSlot(slot);

   // LEAVE THIS HERE FOR NOW, BUT TAKEIT OUT LATER!!!!!!!!!!!!!
   qtmu->SetRegister(slot, QTMU_MISC_RLYS, (unsigned short int) 0x0020);
   qtmu->WaituSec(100 * QTMU_RELAY_DELAY);

   // Connect the QTMU calbus to the backplane
   qtmu->ConnectCalbusToBackplane(slot);

   // Connect OVI channel to backplane
   ovi->SetRelays(oviSlot, QTMU_CHECKER_OVI_CHANNEL, OVI_RELAY_CLOSE,
                  OVI_RELAY_CALIBRATION);
   ovi->ConnectLocalGroundSense(oviSlot, VI_RELAY_CLOSE);
   WaitmSec(QTMU_CHECKER_OVI_RELAY_DELAY);


   QtmuForceAllTests();
   for (channel = QTMU_SIGNAL1_A; channel <= QTMU_TOTAL_INPUTS_PER_BOARD;
        channel++) {
      // Only perform this test on channels that (so far) have connectivity
      if (FilteredPathConnectivity[channel][IndirectPath][Filter100KHz]
          || ForceAll) {
         sprintf(msg, "%s - %s", qtmu_channel_names[channel],
                 qtmu_filter_names[Filter100KHz]);
         // Connect the channel's direct path to the calbus
         qtmu->ConnectDirectPath(slot, channel, Filter100KHz,
                                 QTMU_MIN_DIRECT_PATH_VOLTAGE,
                                 QTMU_MAX_DIRECT_PATH_VOLTAGE);
         qtmu->ConnectCalBusPath(slot, channel);
         WaitmSec(10);
         protection_voltage = 0.0;
         ovi->SetVoltage(oviSlot, QTMU_CHECKER_OVI_CHANNEL,
                         QTMU_CHECKER_INDIRECT_PROTECTION_CLAMP_TEST_VOLTAGE,
                         QTMU_CHECKER_DIRECT_IMPEDANCE_CURRENT_CLAMP,
                         -QTMU_CHECKER_DIRECT_IMPEDANCE_CURRENT_CLAMP,
                         VI_RANGE_1A, VI_RANGE_16V);


         WaitmSec(QTMU_CHECKER_OVI_SET_VOLTAGE_DELAY);
         // Gate OVI on
         ovi->GateOn(oviSlot, QTMU_CHECKER_OVI_CHANNEL);
         WaitmSec(QTMU_CHECKER_OVI_SET_VOLTAGE_DELAY);

         // Measure voltage
         protection_voltage =
             ovi->MeasureCurrent(oviSlot, QTMU_CHECKER_OVI_CHANNEL);

         double clamp_current = 0.0;
         //      clamp_current = (protection_voltage - (4.5/49.9));
         clamp_current = (protection_voltage - (4.2 / 49.9));

         pass &=
             tester->
             DLog(QTMU_CHECKER_INDIRECT_PROTECTION_CLAMP_TEST_NUMBER +
                  (channel * 10), "Protection clamp Current (ipos)",
                  clamp_current,
                  QTMU_CHECKER_MIN_INDIRECT_PROTECTION_CLAMP_CURRENT,
                  QTMU_CHECKER_MAX_INDIRECT_PROTECTION_CLAMP_CURRENT, U_mA,
                  msg, slot, channel);

         ovi->SetVoltage(oviSlot, QTMU_CHECKER_OVI_CHANNEL,
                         -QTMU_CHECKER_INDIRECT_PROTECTION_CLAMP_TEST_VOLTAGE,
                         QTMU_CHECKER_DIRECT_IMPEDANCE_CURRENT_CLAMP,
                         -QTMU_CHECKER_DIRECT_IMPEDANCE_CURRENT_CLAMP,
                         VI_RANGE_1A, VI_RANGE_16V);



         WaitmSec(QTMU_CHECKER_OVI_SET_VOLTAGE_DELAY);
         WaitmSec(10);
         clamp_current = 0.0;
         protection_voltage = 0.0;
         // Measure voltage
         protection_voltage =
             ovi->MeasureCurrent(oviSlot, QTMU_CHECKER_OVI_CHANNEL);
         // clamp_current = (protection_voltage - (-4.5/49.9));
         clamp_current = (protection_voltage - (-4.2 / 49.9));
         pass &=
             tester->
             DLog(QTMU_CHECKER_INDIRECT_PROTECTION_CLAMP_TEST_NUMBER +
                  (channel * 10) + 1, "Protection clamp voltage (ineg)",
                  clamp_current,
                  QTMU_CHECKER_MIN_INDIRECT_PROTECTION_CLAMP_CURRENT_NEG,
                  QTMU_CHECKER_MAX_INDIRECT_PROTECTION_CLAMP_CURRENT_NEG,
                  U_mA, msg, slot, channel);

// }
//*********************************************
//THIS SECTION IS FOR TROUBLE SHOOTING

         if (!pass) {
            pass = false;       // Set a Breakpoint here for troubleshooting
         }
//*********************************************

         // Gate OVI off
         ovi->GateOff(oviSlot, QTMU_CHECKER_OVI_CHANNEL);
         WaitmSec(QTMU_CHECKER_OVI_RELAY_DELAY);

         // Disconnect the QTMU channel from the calbus
         qtmu->DisconnectPath(slot, channel);
         WaitmSec(QTMU_CHECKER_OVI_RELAY_DELAY);
      }
   }

   // Disconnect OVI from backplane
   ovi->SetRelays(oviSlot, QTMU_CHECKER_OVI_CHANNEL, OVI_RELAY_OPEN,
                  OVI_RELAY_CALIBRATION);
   ovi->ConnectLocalGroundSense(oviSlot, VI_RELAY_OPEN);
   WaitmSec(QTMU_CHECKER_OVI_RELAY_DELAY);


   // Disconnect the QTMU from the backplane
   qtmu->DisconnectCalbusFromBackplane(slot);
   WaitmSec(QTMU_CHECKER_OVI_RELAY_DELAY);

   // log result
   const char *testName = QTMU_CHECKER_INDIRECT_PROTECTION_CLAMP_TEST_NAME;
   if (!pass) {
      tester->DLogFailMessage(slot, 0, AUTONUM, testName, "FAILED");
   } else {
      tester->DLogTestMessage(0, "Slot %d - %s PASSED", slot, testName);
   }

   return pass ? true : false;
}




//---------------------------------------------------------------------------------------------------------------------
// QtmuDirectPathConnectivityTest
// Using Stop circuit for TED mode
//---------------------------------------------------------------------------------------------------------------------
bool QtmuDirectPathConnectivityTest(UINT slot)
{
   unsigned int channel;
   unsigned int num_measurements;
   double measured_period;
   double *measured_value;
   char msg[512];
   bool done;
   BOOL all_pass = TRUE;
   BOOL debug = TRUE;
   BOOL option = TRUE;
   BOOL option_loop = TRUE;

   // initial log
   tester->DLog(QTMU_CHECKER_DIRECT_PATH_CONNECTIVITY_TEST_NUMBER,
                QTMU_CHECKER_DIRECT_PATH_CONNECTIVITY_TEST_NAME, TRUE,
                TRUE, TRUE, U_BOOL, "", slot, 0);

   // Test the direct path signal input for all channels
   QtmuForceAllTests();

   for (channel = QTMU_SIGNAL1_A; channel <= QTMU_SIGNAL_INPUTS_PER_BOARD;
        channel++) {
      // Only perform this test on channels that (so far) have connectivity
      if (DirectPathConnectivity[channel] || ForceAll) {
         sprintf(msg, "%s", qtmu_channel_names[channel]);

         // Connect the channel's direct path
         qtmu->ConnectDirectPath(slot, channel, FilterNotSpecified,
                                 QTMU_MIN_DIRECT_PATH_VOLTAGE,
                                 QTMU_MAX_DIRECT_PATH_VOLTAGE);
         qtmu->WaituSec(2 * QTMU_RELAY_DELAY);
         // Try to make a period measurement before connecting to the calbus...
         SelfTestPeriodMeasurement(slot, channel, &done, &num_measurements,
                                   &measured_value);
         StopSelfTestWaveform(slot);
         // We expect the measurement *not* to be completed
         DirectPathConnectivity[channel] &=
             tester->
             DLog(QTMU_CHECKER_DIRECT_PATH_CONNECTIVITY_TEST_NUMBER +
                  (channel * 100), "Path disconnection    ", !done, true,
                  true, U_BOOL, msg, slot, channel);

         BOOL pass = TRUE;
         // Now connect to the calbus and verify we can make a measurement
         qtmu->ConnectCalBusPath(slot, channel);
         qtmu->WaituSec(2 * QTMU_RELAY_DELAY);

         SelfTestPeriodMeasurement(slot, channel, &done, &num_measurements,
                                   &measured_value);

         // We expect the measurement to be done by now
         measured_period = 0.0;
         if (done) {
            // We expect a single measurement being returned
            if (num_measurements) {
               if (num_measurements == 1) {
                  measured_period = *measured_value;
               }
               delete[]measured_value;
            }
         }

         pass &=
             tester->
             DLog(QTMU_CHECKER_DIRECT_PATH_CONNECTIVITY_TEST_NUMBER +
                  (channel * 100) + 1,
                  "TED Measured period (CPU Arm)      ", measured_period,
                  QTMU_CHECKER_MIN_TEST_PERIOD,
                  QTMU_CHECKER_MAX_TEST_PERIOD, U_us, msg, slot, channel);
         all_pass &= pass;
//*********************************************
//THIS SECTION IS FOR TROUBLE SHOOTING
//option (1) ^ Pass (1) = 0
//option (0) ^ Pass (0) = 0
//Debug = by default = False

         debug = tester->GetParmBool("DEBUG_LOOP");
         option = tester->GetParmBool("TEST_OPTION");
         option_loop = option ^ pass;
         if (!option_loop) {
            while (debug) {
               //  Make a period measurement to verify connectivity
               SelfTestPeriodMeasurement(slot, channel, &done,
                                         &num_measurements,
                                         &measured_value);

            }
         }
//*********************************************

         StopSelfTestWaveform(slot);
         qtmu->DisconnectPath(slot, channel);
         qtmu->WaituSec(QTMU_RELAY_DELAY);
      }
      //  pass &= DirectPathConnectivity[channel];
   }

   // log result
   const char *testName =
       QTMU_CHECKER_DIRECT_PATH_CONNECTIVITY_TEST_NAME " (TED->Stop ACAM)";
   if (!all_pass) {
      tester->DLogFailMessage(slot, 0, AUTONUM, testName, "FAILED");
   } else {
      tester->DLogTestMessage(0, "Slot %d - %s PASSED", slot, testName);
   }

   return all_pass ? true : false;
}


//---------------------------------------------------------------------------------------------------------------------
// QtmuIndirectPathConnectivityTest
//---------------------------------------------------------------------------------------------------------------------
bool QtmuIndirectPathConnectivityTest(UINT slot)
{
   eQtmuFilter filter;
   unsigned int channel;
   unsigned int num_measurements;
   double measured_period = 0.0;
   double *measured_value;
   char msg[512];
   bool done;
   BOOL all_pass = TRUE;
   BOOL debug = TRUE;
   BOOL option = TRUE;
   BOOL option_loop = TRUE;

   // initial log
   tester->DLog(QTMU_CHECKER_INDIRECT_PATH_CONNECTIVITY_TEST_NUMBER,
                QTMU_CHECKER_INDIRECT_PATH_CONNECTIVITY_TEST_NAME, TRUE,
                TRUE, TRUE, U_BOOL, "", slot, 0);

   // Test the "indirect" path signal inputs for all channels
   QtmuForceAllTests();

   for (channel = QTMU_SIGNAL1_A; channel <= QTMU_SIGNAL_INPUTS_PER_BOARD;
        channel++) {
      for (filter = Filter100KHz; filter <= Filter10MHz; filter++) {
         // Only perform this test on channels that (so far) have connectivity
         if (FilteredPathConnectivity[channel][IndirectPath][filter]
             || ForceAll) {
            sprintf(msg, "%s - %s", qtmu_channel_names[channel],
                    qtmu_filter_names[filter]);

            // Connect the channel's direct path 
            qtmu->ConnectDirectPath(slot, channel, filter,
                                    QTMU_MIN_DIRECT_PATH_VOLTAGE,
                                    QTMU_MAX_DIRECT_PATH_VOLTAGE);
            qtmu->WaituSec(2 * QTMU_RELAY_DELAY);
            // Try to make a period measurement before connecting to the calbus...
            // We should get a timeout
            SelfTestPeriodMeasurement(slot, channel, &done,
                                      &num_measurements, &measured_value);
            StopSelfTestWaveform(slot);
            // We expect the measurement *not* to be completed
            FilteredPathConnectivity[channel][IndirectPath][filter] &=
                tester->
                DLog(QTMU_CHECKER_INDIRECT_PATH_CONNECTIVITY_TEST_NUMBER +
                     (channel * 100) + (filter + 1) * 10,
                     "Path disconnection   ", !done, true, true, U_BOOL,
                     msg, slot, channel);
            BOOL pass = TRUE;
            // Now connect to the calbus and verify we can make a measurement
            qtmu->ConnectCalBusPath(slot, channel);
            qtmu->WaituSec(2 * QTMU_RELAY_DELAY);
            // Make a period measurement to verify connectivity
            SelfTestPeriodMeasurement(slot, channel, &done,
                                      &num_measurements, &measured_value);

            // We expect the measurement to be done by now
            measured_period = 0.0;
            if (done) {
               // We expect a single measurement being returned
               if (num_measurements) {
                  if (num_measurements == 1) {
                     measured_period = *measured_value;
                  }
                  delete[]measured_value;
               }
            }


            pass &=
                tester->
                DLog(QTMU_CHECKER_INDIRECT_PATH_CONNECTIVITY_TEST_NUMBER +
                     (channel * 100) + (filter + 1) * 10 + 1,
                     "Measured period (CPU Arm)      ", measured_period,
                     QTMU_CHECKER_MIN_TEST_PERIOD,
                     QTMU_CHECKER_MAX_TEST_PERIOD, U_us, msg, slot,
                     channel);
            all_pass &= pass;

//*********************************************
//THIS SECTION IS FOR TROUBLE SHOOTING
//option (1) ^ Pass (1) = 0
//option (0) ^ Pass (0) = 0
//Debug = by default = False
            BOOL filter100khz = TRUE;
            BOOL filter1mhz = TRUE;
            BOOL filter10mhz = TRUE;
            BOOL filter100 = TRUE;
            BOOL filter1 = TRUE;
            BOOL filter10 = TRUE;
            BOOL filter_option = TRUE;
            debug = tester->GetParmBool("DEBUG_LOOP");
            option = tester->GetParmBool("TEST_OPTION");
            filter100khz = tester->GetParmBool("100KHZ");
            filter100 = (filter100khz && (filter == Filter100KHz));
            filter1mhz = tester->GetParmBool("1MHZ");
            filter1 = (filter1mhz && (filter == Filter1MHz));
            filter10mhz = tester->GetParmBool("10MHZ");
            filter10 = (filter10mhz && (filter == Filter10MHz));
            filter_option = (filter100 || filter1 || filter10);
            option_loop = option ^ pass;
            if (!option_loop) {
               while (debug && filter_option) {
                  //  Make a period measurement to verify connectivity
                  SelfTestPeriodMeasurement(slot, channel, &done,
                                            &num_measurements,
                                            &measured_value);

               }
            }
//*********************************************

            StopSelfTestWaveform(slot);
            qtmu->DisconnectPath(slot, channel);
            qtmu->WaituSec(QTMU_RELAY_DELAY);

            //      pass &= FilteredPathConnectivity[channel][IndirectPath][filter];
         }
      }
   }

   // log result
   const char *testName =
       QTMU_CHECKER_INDIRECT_PATH_CONNECTIVITY_TEST_NAME
       " (TED->Stop ACAM)";
   if (!all_pass) {
      tester->DLogFailMessage(slot, 0, AUTONUM, testName, "FAILED");
   } else {
      tester->DLogTestMessage(0, "Slot %d - %s PASSED", slot, testName);
   }

   return all_pass ? true : false;
}




//---------------------------------------------------------------------------------------------------------------------
// QtmuBufferedPath25VConnectivityTest
//---------------------------------------------------------------------------------------------------------------------
bool QtmuBufferedPath25VConnectivityTest(UINT slot)
{
   eQtmuFilter filter;
   unsigned int channel;
   unsigned int num_measurements;
   double measured_period = 0.0;
   double *measured_value;
   char msg[512];
   bool done;
   BOOL all_pass = TRUE;
   BOOL debug = TRUE;
   BOOL option = TRUE;
   BOOL option_loop = TRUE;

   // initial log
   tester->DLog(QTMU_CHECKER_BUFFERED_PATH_25V_CONNECTIVITY_TEST_NUMBER,
                QTMU_CHECKER_BUFFERED_PATH_25V_CONNECTIVITY_TEST_NAME,
                TRUE, TRUE, TRUE, U_BOOL, "", slot, 0);

   // Test the -5.0V/+25.0V buffered path signal input for all channels
   QtmuForceAllTests();
   for (channel = QTMU_SIGNAL1_A; channel <= QTMU_SIGNAL_INPUTS_PER_BOARD;
        channel++) {
      for (filter = Filter100KHz; filter <= Filter10MHz; filter++) {



         // Only perform this test on channels that (so far) have connectivity
         if (FilteredPathConnectivity[channel][BufferedPath_25V][filter]
             || ForceAll) {
            sprintf(msg, "%s - %s", qtmu_channel_names[channel],
                    qtmu_filter_names[filter]);

            // Connect the channel's buffered path
            qtmu->ConnectBufferedPath(slot, channel, filter,
                                      QTMU_MIN_BUFFERED_PATH_25V_VOLTAGE,
                                      QTMU_MAX_BUFFERED_PATH_25V_VOLTAGE);
            //Set Calbus to 0
            qtmu->SetCalpot(slot, channel, wiperA, 169);

            qtmu->WaituSec(2 * QTMU_RELAY_DELAY);
            // Try to make a period measurement before connecting to the calbus...
            // We should get a timeout

            SelfTestPeriodMeasurement25Volt(slot, channel, &done,
                                            &num_measurements,
                                            &measured_value);
            StopSelfTestWaveform(slot);
            // We expect the measurement *not* to be completed
            FilteredPathConnectivity[channel][BufferedPath_25V][filter] &=
                tester->
                DLog
                (QTMU_CHECKER_BUFFERED_PATH_25V_CONNECTIVITY_TEST_NUMBER +
                 (channel * 100) + (filter + 1) * 10,
                 "Path disconnection    ", !done, true, true, U_BOOL, msg,
                 slot, channel);
            BOOL pass = TRUE;
            // Now connect to the calbus and verify we can make a measurement
            qtmu->ConnectCalBusPath(slot, channel);
            qtmu->WaituSec(2 * QTMU_RELAY_DELAY);

            // Make a period measurement to verify connectivity
            SelfTestPeriodMeasurement25Volt(slot, channel, &done,
                                            &num_measurements,
                                            &measured_value);

            // We expect the measurement to be done by now
            measured_period = 0.0;
            if (done) {
               // We expect a single measurement being returned
               if (num_measurements) {
                  if (num_measurements == 1) {
                     measured_period = *measured_value;
                  }

                  if (measured_value) {
                     delete[]measured_value;
                     measured_value = NULL;
                  }


               }
            }

            pass &=
                tester->
                DLog
                (QTMU_CHECKER_BUFFERED_PATH_25V_CONNECTIVITY_TEST_NUMBER +
                 (channel * 100) + (filter + 1) * 10 + 1,
                 "Measured period (CPU Arm)      ", measured_period,
                 QTMU_CHECKER_MIN_TEST_PERIOD,
                 QTMU_CHECKER_MAX_TEST_PERIOD, U_us, msg, slot, channel);
            all_pass &= pass;

//*********************************************
//THIS SECTION IS FOR TROUBLE SHOOTING
//option (1) ^ Pass (1) = 0
//option (0) ^ Pass (0) = 0
//Debug = by default = False
            BOOL filter100khz = TRUE;
            BOOL filter1mhz = TRUE;
            BOOL filter10mhz = TRUE;
            BOOL filter100 = TRUE;
            BOOL filter1 = TRUE;
            BOOL filter10 = TRUE;
            BOOL filter_option = TRUE;
            debug = tester->GetParmBool("DEBUG_LOOP");
            option = tester->GetParmBool("TEST_OPTION");
            filter100khz = tester->GetParmBool("100KHZ");
            filter100 = (filter100khz && (filter == Filter100KHz));
            filter1mhz = tester->GetParmBool("1MHZ");
            filter1 = (filter1mhz && (filter == Filter1MHz));
            filter10mhz = tester->GetParmBool("10MHZ");
            filter10 = (filter10mhz && (filter == Filter10MHz));
            filter_option = (filter100 || filter1 || filter10);
            option_loop = option ^ pass;
            if (!option_loop) {
               while (debug && filter_option) {
                  //  Make a period measurement to verify connectivity
                  SelfTestPeriodMeasurement25Volt(slot, channel, &done,
                                                  &num_measurements,
                                                  &measured_value);
               }
            }
//*********************************************

            StopSelfTestWaveform(slot);
            qtmu->DisconnectPath(slot, channel);
            qtmu->SetCalpot(slot, channel, wiperA, 0);
            qtmu->WaituSec(QTMU_RELAY_DELAY);
         }
      }
   }

   // log result
   const char *testName =
       QTMU_CHECKER_BUFFERED_PATH_25V_CONNECTIVITY_TEST_NAME
       " (TED->Stop ACAM)";
   if (!all_pass) {
      tester->DLogFailMessage(slot, 0, AUTONUM, testName, "FAILED");
   } else {
      tester->DLogTestMessage(0, "Slot %d - %s PASSED", slot, testName);
   }

   return all_pass ? true : false;
}

//---------------------------------------------------------------------------------------------------------------------
// QtmuBufferedPath100VConnectivityTest
//---------------------------------------------------------------------------------------------------------------------
bool QtmuBufferedPath100VConnectivityTest(UINT slot)
{
   eQtmuFilter filter;
   unsigned int channel;
   unsigned int num_measurements;
   double measured_period = 0.0;
   double *measured_value;
   char msg[512];
   bool done;
   BOOL all_pass = TRUE;
   BOOL debug = TRUE;
   BOOL option = TRUE;
   BOOL option_loop = TRUE;


   // initial log
   tester->DLog(QTMU_CHECKER_BUFFERED_PATH_100V_CONNECTIVITY_TEST_NUMBER,
                QTMU_CHECKER_BUFFERED_PATH_100V_CONNECTIVITY_TEST_NAME,
                TRUE, TRUE, TRUE, U_BOOL, "", slot, 0);

   // Test the -15.0V/+100.0V buffered path signal inputs for all channels
   QtmuForceAllTests();
   for (channel = QTMU_SIGNAL1_A; channel <= QTMU_SIGNAL_INPUTS_PER_BOARD;
        channel++) {
      for (filter = Filter100KHz; filter <= Filter10MHz; filter++) {
         // Only perform this test on channels that (so far) have connectivity
         if (FilteredPathConnectivity[channel][BufferedPath_100V][filter]
             || ForceAll) {
            sprintf(msg, "%s - %s", qtmu_channel_names[channel],
                    qtmu_filter_names[filter]);
            // Connect the channel's buffered path 
            qtmu->ConnectBufferedPath(slot, channel, filter,
                                      QTMU_MIN_BUFFERED_PATH_100V_VOLTAGE,
                                      QTMU_MAX_BUFFERED_PATH_100V_VOLTAGE);
            qtmu->SetCalpot(slot, channel, wiperB, 173);
            qtmu->WaituSec(2 * QTMU_RELAY_DELAY);
            // Try to make a period measurement before connecting to the calbus...
            // We should get a timeout
            SelfTestPeriodMeasurement100Volt(slot, channel, &done,
                                             &num_measurements,
                                             &measured_value);
            StopSelfTestWaveform(slot);
            // We expect the measurement *not* to be completed
            FilteredPathConnectivity[channel][BufferedPath_100V][filter] &=
                tester->DLog(AUTONUM, "Measurement timeout   ", !done,
                             true, true, U_BOOL, msg, slot, channel);

            BOOL pass = TRUE;
            // Now connect to the calbus and verify we can make a measurement
            qtmu->ConnectCalBusPath(slot, channel);
            qtmu->WaituSec(2 * QTMU_RELAY_DELAY);
            // Make a period measurement to verify connectivity

            SelfTestPeriodMeasurement100Volt(slot, channel, &done,
                                             &num_measurements,
                                             &measured_value);

            // We expect the measurement to be done by now
            //      FilteredPathConnectivity[channel][BufferedPath_100V][filter] &= tester->DLog(AUTONUM, "Measurement complete  ", done, true, true, U_BOOL, msg, slot, channel);   
            measured_period = 0.0;
            if (done) {
               // We expect a single measurement being returned
               if (num_measurements) {
                  if (num_measurements == 1) {
                     measured_period = *measured_value;
                  }
                  if (measured_value) {
                     delete[]measured_value;
                     measured_value = NULL;
                  }
               }
            }

            pass &=
                tester->DLog(AUTONUM, "Measured period (CPU Arm)       ",
                             measured_period, QTMU_CHECKER_MIN_TEST_PERIOD,
                             QTMU_CHECKER_MAX_TEST_PERIOD, U_us, msg, slot,
                             channel);


            all_pass &= pass;

//*********************************************
//THIS SECTION IS FOR TROUBLE SHOOTING
//option (1) ^ Pass (1) = 0
//option (0) ^ Pass (0) = 0
//Debug = by default = False
            BOOL filter100khz = TRUE;
            BOOL filter1mhz = TRUE;
            BOOL filter10mhz = TRUE;
            BOOL filter100 = TRUE;
            BOOL filter1 = TRUE;
            BOOL filter10 = TRUE;
            BOOL filter_option = TRUE;
            debug = tester->GetParmBool("DEBUG_LOOP");
            option = tester->GetParmBool("TEST_OPTION");
            filter100khz = tester->GetParmBool("100KHZ");
            filter100 = (filter100khz && (filter == Filter100KHz));
            filter1mhz = tester->GetParmBool("1MHZ");
            filter1 = (filter1mhz && (filter == Filter1MHz));
            filter10mhz = tester->GetParmBool("10MHZ");
            filter10 = (filter10mhz && (filter == Filter10MHz));
            filter_option = (filter100 || filter1 || filter10);
            option_loop = option ^ pass;
            if (!option_loop) {
               while (debug && filter_option) {
                  //  Make a period measurement to verify connectivity
                  SelfTestPeriodMeasurement100Volt(slot, channel, &done,
                                                   &num_measurements,
                                                   &measured_value);
               }
            }
//*********************************************

            //  pass &=  FilteredPathConnectivity[channel][BufferedPath_100V][filter];
            StopSelfTestWaveform(slot);
            qtmu->DisconnectPath(slot, channel);
            qtmu->SetCalpot(slot, channel, wiperB, 0);
            qtmu->WaituSec(QTMU_RELAY_DELAY);
         }
      }
   }

//      qtmu->SetCalpot(slot, channel, wiperB, 128);  //set potential resistor to default value

   // log result
   const char *testName =
       QTMU_CHECKER_BUFFERED_PATH_100V_CONNECTIVITY_TEST_NAME
       " (TED->Stop ACAM)";
   if (!all_pass) {
      tester->DLogFailMessage(slot, 0, AUTONUM, testName, "FAILED");
   } else {
      tester->DLogTestMessage(0, "Slot %d - %s PASSED", slot, testName);
   }

   return all_pass ? true : false;
}




//---------------------------------------------------------------------------------------------------------------------
// QtmuLowVoltDirectPathConnectivityTest
//---------------------------------------------------------------------------------------------------------------------
bool QtmuBufferedPath25VConnectivityLowVoltTest(UINT slot)
{
   eQtmuFilter filter;
   unsigned int channel;
   unsigned int num_measurements;
   double measured_period = 0.0;
   double *measured_value;
   char msg[512];
   bool done;
   BOOL all_pass = TRUE;
   BOOL debug = TRUE;
   BOOL option = TRUE;
   BOOL option_loop = TRUE;

   // initial log
   tester->
       DLog
       (QTMU_CHECKER_BUFFERED_PATH_25V_CONNECTIVITY_LOW_VOLT_TEST_NUMBER,
        QTMU_CHECKER_BUFFERED_PATH_25V_CONNECTIVITY_LOW_VOLT_TEST_NAME,
        TRUE, TRUE, TRUE, U_BOOL, "", slot, 0);
   // Test the -5.0V/+25.0V buffered path signal input for all channels
   QtmuForceAllTests();
   for (channel = QTMU_SIGNAL1_A; channel <= QTMU_SIGNAL_INPUTS_PER_BOARD;
        channel++) {
      for (filter = Filter100KHz; filter <= Filter10MHz; filter++) {


         // Only perform this test on channels that (so far) have connectivity
         if (FilteredPathConnectivity[channel][BufferedPath_25V][filter]
             || ForceAll) {

            sprintf(msg, "%s - %s", qtmu_channel_names[channel],
                    qtmu_filter_names[filter]);

            // Connect the channel's buffered path
            qtmu->ConnectBufferedPath(slot, channel, filter,
                                      QTMU_MIN_BUFFERED_PATH_25V_VOLTAGE,
                                      QTMU_MAX_BUFFERED_PATH_25V_VOLTAGE);
            qtmu->SetCalpot(slot, channel, wiperA, 169);

            qtmu->WaituSec(2 * QTMU_RELAY_DELAY);
            // Try to make a period measurement before connecting to the calbus...
            // We should get a timeout

            SelfTestPeriodMeasurementLowVolt(slot, channel, &done,
                                             &num_measurements,
                                             &measured_value);
            StopSelfTestWaveform(slot);
            //   We expect the measurement *not* to be completed

            FilteredPathConnectivity[channel][BufferedPath_25V][filter] &=
                tester->
                DLog
                (QTMU_CHECKER_BUFFERED_PATH_25V_CONNECTIVITY_TEST_NUMBER +
                 (channel * 100) + (filter + 1) * 10,
                 "Path disconnection    ", !done, true, true, U_BOOL, msg,
                 slot, channel);
            BOOL pass = TRUE;
            // Now connect to the calbus and verify we can make a measurement
            qtmu->ConnectCalBusPath(slot, channel);
            qtmu->WaituSec(2 * QTMU_RELAY_DELAY);

            // Make a period measurement to verify connectivity
            SelfTestPeriodMeasurementLowVolt(slot, channel, &done,
                                             &num_measurements,
                                             &measured_value);

            // We expect the measurement to be done by now
            measured_period = 0.0;
            if (done) {
               // We expect a single measurement being returned
               if (num_measurements) {
                  if (num_measurements == 1) {
                     measured_period = *measured_value;
                  }
                  if (measured_value) {
                     delete[]measured_value;
                     measured_value = NULL;
                  }
               }
            }

            pass &=
                tester->
                DLog
                (QTMU_CHECKER_BUFFERED_PATH_25V_CONNECTIVITY_LOW_VOLT_TEST_NUMBER
                 + (channel * 100) + (filter + 1) * 10 + 1,
                 "Measured period (CPU Arm)      ", measured_period,
                 QTMU_CHECKER_MIN_TEST_PERIOD,
                 QTMU_CHECKER_MAX_TEST_PERIOD, U_us, msg, slot, channel);
            all_pass &= pass;

//*********************************************
//THIS SECTION IS FOR TROUBLE SHOOTING
//option (1) ^ Pass (1) = 0
//option (0) ^ Pass (0) = 0
//Debug = by default = False
            BOOL filter100khz = TRUE;
            BOOL filter1mhz = TRUE;
            BOOL filter10mhz = TRUE;
            BOOL filter100 = TRUE;
            BOOL filter1 = TRUE;
            BOOL filter10 = TRUE;
            BOOL filter_option = TRUE;
            debug = tester->GetParmBool("DEBUG_LOOP");
            option = tester->GetParmBool("TEST_OPTION");
            filter100khz = tester->GetParmBool("100KHZ");
            filter100 = (filter100khz && (filter == Filter100KHz));
            filter1mhz = tester->GetParmBool("1MHZ");
            filter1 = (filter1mhz && (filter == Filter1MHz));
            filter10mhz = tester->GetParmBool("10MHZ");
            filter10 = (filter10mhz && (filter == Filter10MHz));
            filter_option = (filter100 || filter1 || filter10);
            option_loop = option ^ pass;
            if (!option_loop) {
               while (debug && filter_option) {
                  //  Make a period measurement to verify connectivity
                  SelfTestPeriodMeasurementLowVolt(slot, channel, &done,
                                                   &num_measurements,
                                                   &measured_value);
               }
            }
//*********************************************

            StopSelfTestWaveform(slot);
            qtmu->DisconnectPath(slot, channel);
            qtmu->SetCalpot(slot, channel, wiperA, 0);
            qtmu->WaituSec(QTMU_RELAY_DELAY);
         }
      }
   }

   // log result
   const char *testName =
       QTMU_CHECKER_BUFFERED_PATH_25V_CONNECTIVITY_LOW_VOLT_TEST_NAME
       " (TED->Stop ACAM)";
   if (!all_pass) {
      tester->DLogFailMessage(slot, 0, AUTONUM, testName, "FAILED");
   } else {
      tester->DLogTestMessage(0, "Slot %d - %s PASSED", slot, testName);
   }

   return all_pass ? true : false;
}



//---------------------------------------------------------------------------------------------------------------------
// QtmuDirectTriggerConnectivityTest
//---------------------------------------------------------------------------------------------------------------------
bool QtmuDirectTriggerConnectivityTest(UINT slot)
{
   eQtmuPath path;
   eQtmuFilter filter;
   unsigned int channel;
   unsigned int trigger;
   unsigned int num_measurements;
   double measured_period;
   double *measured_value;
   char msg[512];
   bool done;
   BOOL all_pass = TRUE;
   BOOL debug = TRUE;
   BOOL option = TRUE;
   BOOL option_loop = TRUE;



   // initial log
   tester->DLog(QTMU_CHECKER_DIRECT_TRIGGER_CONNECTIVITY_TEST_NUMBER,
                QTMU_CHECKER_DIRECT_TRIGGER_CONNECTIVITY_TEST_NAME, TRUE,
                TRUE, TRUE, U_BOOL, "", slot, 0);

   QtmuForceAllTests();
   // Test the trigger direct path connection for all channels
   for (trigger = QTMU_TRIGGER1; trigger <= QTMU_TRIGGER4; trigger++) {
      // Only perform this test on channels that (so far) have connectivity
      if (DirectPathConnectivity[trigger] || ForceAll) {
         BOOL pass = TRUE;
         if (FindSignalInputForTrigger(trigger, &channel, &path, &filter)) {
            sprintf(msg, "%s", qtmu_channel_names[trigger]);

            // Connect the available signal input to the calbus
            switch (path) {
            case DirectPath:
            case IndirectPath:
               qtmu->ConnectDirectPath(slot, channel, filter,
                                       QTMU_MIN_DIRECT_PATH_VOLTAGE,
                                       QTMU_MAX_DIRECT_PATH_VOLTAGE);
               break;
            case BufferedPath_25V:
               qtmu->ConnectBufferedPath(slot, channel, filter,
                                         QTMU_MIN_BUFFERED_PATH_25V_VOLTAGE,
                                         QTMU_MAX_BUFFERED_PATH_25V_VOLTAGE);
               break;
            case BufferedPath_100V:
            default:
               qtmu->ConnectBufferedPath(slot, channel, filter,
                                         QTMU_MIN_BUFFERED_PATH_100V_VOLTAGE,
                                         QTMU_MAX_BUFFERED_PATH_100V_VOLTAGE);
               break;
            }
            qtmu->ConnectCalBusPath(slot, channel);

            qtmu->ConnectDirectPath(slot, trigger, FilterNotSpecified,
                                    QTMU_MIN_DIRECT_PATH_VOLTAGE,
                                    QTMU_MAX_DIRECT_PATH_VOLTAGE);
            qtmu->WaituSec(2 * QTMU_RELAY_DELAY);
            // Try to make a period measurement before connecting to the calbus...
            // We should get a timeout
            SelfTestPeriodMeasurement(slot, channel, &done,
                                      &num_measurements, &measured_value,
                                      trigger,
                                      QTMU_MAX_DIRECT_PATH_VOLTAGE / 2.0);
            StopSelfTestWaveform(slot);
            // We expect the measurement *not* to be completed
            DirectPathConnectivity[trigger] &=
                tester->
                DLog(QTMU_CHECKER_DIRECT_TRIGGER_CONNECTIVITY_TEST_NUMBER +
                     ((trigger - QTMU_TRIGGER1 + 1) * 100),
                     "Path disconnection    ", !done, true, true, U_BOOL,
                     msg, slot, channel);

            // Now connect to the calbus and verify we can make a measurement
            qtmu->ConnectCalBusPath(slot, trigger);
            qtmu->WaituSec(2 * QTMU_RELAY_DELAY);
            // Make a period measurement to verify connectivity
            SelfTestPeriodMeasurement(slot, channel, &done,
                                      &num_measurements, &measured_value,
                                      trigger,
                                      QTMU_MAX_DIRECT_PATH_VOLTAGE / 2.0);

            // We expect the measurement to be done by now
            measured_period = 0.0;
            if (done) {
               // We expect a single measurement being returned
               if (num_measurements) {
                  if (num_measurements == 1) {
                     measured_period = *measured_value;
                  }
                  if (measured_value) {
                     delete[]measured_value;
                     measured_value = NULL;
                  }
               }
            }

            DirectPathConnectivity[trigger] &=
                tester->
                DLog(QTMU_CHECKER_DIRECT_TRIGGER_CONNECTIVITY_TEST_NUMBER +
                     ((trigger - QTMU_TRIGGER1 + 1) * 100) + 1,
                     "Measured period (DUT Arm)       ", measured_period,
                     QTMU_CHECKER_MIN_TEST_PERIOD,
                     QTMU_CHECKER_MAX_TEST_PERIOD, U_us, msg, slot,
                     channel);

         } else {
            // There is no associated start/stop path that passed connectivity
            // We can't test the trigger path, so assume it has no connectivity either
            DirectPathConnectivity[trigger] = false;
         }
         pass &= DirectPathConnectivity[trigger];

         all_pass &= pass;
//*********************************************
//THIS SECTION IS FOR TROUBLE SHOOTING
//option (1) ^ Pass (1) = 0
//option (0) ^ Pass (0) = 0
//Debug = by default = False

         debug = tester->GetParmBool("DEBUG_LOOP");
         option = tester->GetParmBool("TEST_OPTION");
         option_loop = option ^ pass;
         if (!option_loop) {
            while (debug) {
               //  Make a period measurement to verify connectivity
               SelfTestPeriodMeasurement(slot, channel, &done,
                                         &num_measurements,
                                         &measured_value, trigger,
                                         QTMU_MAX_DIRECT_PATH_VOLTAGE /
                                         2.0);

            }
         }
//*********************************************

         StopSelfTestWaveform(slot);
         qtmu->DisconnectPath(slot, channel);
         qtmu->DisconnectPath(slot, trigger);
         qtmu->WaituSec(QTMU_RELAY_DELAY);
      }
   }

   // log result
   const char *testName =
       QTMU_CHECKER_DIRECT_TRIGGER_CONNECTIVITY_TEST_NAME
       " (TED->Stop ACAM)";
   if (!all_pass) {
      tester->DLogFailMessage(slot, 0, AUTONUM, testName, "FAILED");
   } else {
      tester->DLogTestMessage(0, "Slot %d - %s PASSED", slot, testName);
   }

   return all_pass ? true : false;
}




//---------------------------------------------------------------------------------------------------------------------
// QtmuIndirectTriggerConnectivityTest
//---------------------------------------------------------------------------------------------------------------------
bool QtmuIndirectTriggerConnectivityTest(UINT slot)
{
   eQtmuPath path;
   eQtmuFilter filter;
   unsigned int channel;
   unsigned int trigger;
   unsigned int test_number;
   unsigned int num_measurements;
   double measured_period;
   double *measured_value;
   char msg[512];
   bool done;
   BOOL all_pass = TRUE;
   BOOL debug = TRUE;
   BOOL option = TRUE;
   BOOL option_loop = TRUE;


   // initial log
   tester->DLog(QTMU_CHECKER_INDIRECT_TRIGGER_CONNECTIVITY_TEST_NUMBER,
                QTMU_CHECKER_INDIRECT_TRIGGER_CONNECTIVITY_TEST_NAME, TRUE,
                TRUE, TRUE, U_BOOL, "", slot, 0);

   // Test the trigger indirect path connection for all channels
   QtmuForceAllTests();
   for (trigger = QTMU_TRIGGER1; trigger <= QTMU_TRIGGER4; trigger++) {
      BOOL pass = TRUE;
      if (FindSignalInputForTrigger(trigger, &channel, &path, &filter)) {

         // Connect the available signal input to the calbus
         switch (path) {
         case DirectPath:
         case IndirectPath:
            qtmu->ConnectDirectPath(slot, channel, filter,
                                    QTMU_MIN_DIRECT_PATH_VOLTAGE,
                                    QTMU_MAX_DIRECT_PATH_VOLTAGE);
            break;
         case BufferedPath_25V:
            qtmu->ConnectBufferedPath(slot, channel, filter,
                                      QTMU_MIN_BUFFERED_PATH_25V_VOLTAGE,
                                      QTMU_MAX_BUFFERED_PATH_25V_VOLTAGE);
            break;
         case BufferedPath_100V:
         default:
            qtmu->ConnectBufferedPath(slot, channel, filter,
                                      QTMU_MIN_BUFFERED_PATH_100V_VOLTAGE,
                                      QTMU_MAX_BUFFERED_PATH_100V_VOLTAGE);
            break;
         }
         qtmu->ConnectCalBusPath(slot, channel);
         qtmu->WaituSec(2 * QTMU_RELAY_DELAY);
         for (filter = Filter100KHz; filter <= Filter10MHz; filter++) {
            // Only perform this test on channels that (so far) have connectivity
            if (FilteredPathConnectivity[trigger][IndirectPath][filter]
                || ForceAll) {
               sprintf(msg, "%s - %s", qtmu_channel_names[trigger],
                       qtmu_filter_names[filter]);

               qtmu->ConnectDirectPath(slot, trigger, filter,
                                       QTMU_MIN_DIRECT_PATH_VOLTAGE,
                                       QTMU_MAX_DIRECT_PATH_VOLTAGE);
               qtmu->WaituSec(2 * QTMU_RELAY_DELAY);
               // Try to make a period measurement before connecting to the calbus...
               // We should get a timeout
               SelfTestPeriodMeasurement(slot, channel, &done,
                                         &num_measurements,
                                         &measured_value, trigger,
                                         QTMU_MAX_DIRECT_PATH_VOLTAGE /
                                         2.0);
               StopSelfTestWaveform(slot);
               // We expect the measurement *not* to be completed
               test_number =
                   QTMU_CHECKER_INDIRECT_TRIGGER_CONNECTIVITY_TEST_NUMBER +
                   ((trigger - QTMU_TRIGGER1 + 1) * 100) +
                   ((filter + 1) * 10);
               FilteredPathConnectivity[trigger][IndirectPath][filter] &=
                   tester->DLog(test_number, "Path disconnection    ",
                                !done, true, true, U_BOOL, msg, slot,
                                channel);

               // Now connect to the calbus and verify we can make a measurement
               qtmu->ConnectCalBusPath(slot, trigger);
               qtmu->WaituSec(2 * QTMU_RELAY_DELAY);
               // Make a period measurement to verify connectivity
               SelfTestPeriodMeasurement(slot, channel, &done,
                                         &num_measurements,
                                         &measured_value, trigger,
                                         QTMU_MAX_DIRECT_PATH_VOLTAGE /
                                         2.0);

               // We expect the measurement to be done by now
               measured_period = 0.0;
               if (done) {
                  // We expect a single measurement being returned
                  if (num_measurements) {
                     if (num_measurements == 1) {
                        measured_period = *measured_value;
                     }
                     if (measured_value) {
                        delete[]measured_value;
                        measured_value = NULL;
                     }
                  }
               }

               test_number =
                   QTMU_CHECKER_INDIRECT_TRIGGER_CONNECTIVITY_TEST_NUMBER +
                   ((trigger - QTMU_TRIGGER1 + 1) * 100) +
                   ((filter + 1) * 10) + 1;
               FilteredPathConnectivity[trigger][IndirectPath][filter] &=
                   tester->DLog(test_number,
                                "Measured period (DUT Arm)      ",
                                measured_period,
                                QTMU_CHECKER_MIN_TEST_PERIOD,
                                QTMU_CHECKER_MAX_TEST_PERIOD, U_us, msg,
                                slot, channel);


               pass &=
                   FilteredPathConnectivity[trigger][IndirectPath][filter];


               all_pass &= pass;

//*********************************************
//THIS SECTION IS FOR TROUBLE SHOOTING
//option (1) ^ Pass (1) = 0
//option (0) ^ Pass (0) = 0
//Debug = by default = False
               BOOL filter100khz = TRUE;
               BOOL filter1mhz = TRUE;
               BOOL filter10mhz = TRUE;
               BOOL filter100 = TRUE;
               BOOL filter1 = TRUE;
               BOOL filter10 = TRUE;
               BOOL filter_option = TRUE;
               debug = tester->GetParmBool("DEBUG_LOOP");
               option = tester->GetParmBool("TEST_OPTION");
               filter100khz = tester->GetParmBool("100KHZ");
               filter100 = (filter100khz && (filter == Filter100KHz));
               filter1mhz = tester->GetParmBool("1MHZ");
               filter1 = (filter1mhz && (filter == Filter1MHz));
               filter10mhz = tester->GetParmBool("10MHZ");
               filter10 = (filter10mhz && (filter == Filter10MHz));
               filter_option = (filter100 || filter1 || filter10);
               option_loop = option ^ pass;
               if (!option_loop) {
                  while (debug && filter_option) {
                     //  Make a period measurement to verify connectivity
                     SelfTestPeriodMeasurement(slot, channel, &done,
                                               &num_measurements,
                                               &measured_value, trigger,
                                               QTMU_MAX_DIRECT_PATH_VOLTAGE
                                               / 2.0);
                  }
               }
//*********************************************

               StopSelfTestWaveform(slot);
               qtmu->DisconnectPath(slot, trigger);
               qtmu->WaituSec(QTMU_RELAY_DELAY);


            }
         }
         qtmu->DisconnectPath(slot, channel);
         qtmu->WaituSec(QTMU_RELAY_DELAY);
      } else {
         // There is no associated start/stop path that passed connectivity
         // We can't test the trigger path, so assume it has no connectivity either
         for (filter = Filter100KHz; filter <= Filter10MHz; filter++) {
            FilteredPathConnectivity[trigger][IndirectPath][filter] =
                false;
         }
         pass = false;
      }
   }

   // log result
   const char *testName =
       QTMU_CHECKER_INDIRECT_TRIGGER_CONNECTIVITY_TEST_NAME
       " (TED->Stop ACAM)";
   if (!all_pass) {
      tester->DLogFailMessage(slot, 0, AUTONUM, testName, "FAILED");
   } else {
      tester->DLogTestMessage(0, "Slot %d - %s PASSED", slot, testName);
   }

   return all_pass ? true : false;
}



//---------------------------------------------------------------------------------------------------------------------
// QtmuBuffered25VTriggerConnectivityTest
//---------------------------------------------------------------------------------------------------------------------
bool QtmuBuffered25VTriggerConnectivityTest(UINT slot)
{
   eQtmuPath path;
   eQtmuFilter filter;
   unsigned int channel;
   unsigned int trigger;
   unsigned int test_number;
   unsigned int num_measurements;
   double measured_period;
   double *measured_value;
   char msg[512];
   bool done;
   BOOL all_pass = TRUE;
   BOOL debug = TRUE;
   BOOL option = TRUE;
   BOOL option_loop = TRUE;


   // initial log
   tester->DLog(QTMU_CHECKER_BUFFERED_25V_TRIGGER_CONNECTIVITY_TEST_NUMBER,
                QTMU_CHECKER_BUFFERED_25V_TRIGGER_CONNECTIVITY_TEST_NAME,
                TRUE, TRUE, TRUE, U_BOOL, "", slot, 0);
   QtmuForceAllTests();
   // Test the trigger buffered path (-5.0V/+25.0V) connection for all channels
   for (trigger = QTMU_TRIGGER1; trigger <= QTMU_TRIGGER4; trigger++) {
      BOOL pass = TRUE;
      if (FindSignalInputForTrigger(trigger, &channel, &path, &filter)) {
         path = BufferedPath_25V;
         filter = Filter10MHz;
         // Connect the available signal input to the calbus
         switch (path) {
         case DirectPath:
         case IndirectPath:
            qtmu->ConnectDirectPath(slot, channel, filter,
                                    QTMU_MIN_DIRECT_PATH_VOLTAGE,
                                    QTMU_MAX_DIRECT_PATH_VOLTAGE);
            break;
         case BufferedPath_25V:
            qtmu->ConnectBufferedPath(slot, channel, filter,
                                      QTMU_MIN_BUFFERED_PATH_25V_VOLTAGE,
                                      QTMU_MAX_BUFFERED_PATH_25V_VOLTAGE);
            break;
         case BufferedPath_100V:
         default:
            qtmu->ConnectBufferedPath(slot, channel, filter,
                                      QTMU_MIN_BUFFERED_PATH_100V_VOLTAGE,
                                      QTMU_MAX_BUFFERED_PATH_100V_VOLTAGE);
            break;
         }

         qtmu->ConnectCalBusPath(slot, channel);
         qtmu->SetCalpot(slot, channel, wiperA, 169);
         qtmu->WaituSec(2 * QTMU_RELAY_DELAY);
         for (filter = Filter100KHz; filter <= Filter10MHz; filter++) {
            // Only perform this test on channels that (so far) have connectivity
            if (FilteredPathConnectivity[trigger][BufferedPath_25V][filter]
                || ForceAll) {
               sprintf(msg, "%s - %s", qtmu_channel_names[trigger],
                       qtmu_filter_names[filter]);

               qtmu->ConnectBufferedPath(slot, trigger, filter,
                                         QTMU_MIN_BUFFERED_PATH_25V_VOLTAGE,
                                         QTMU_MAX_BUFFERED_PATH_25V_VOLTAGE);
               qtmu->SetCalpot(slot, trigger, wiperA, 169);
               qtmu->WaituSec(2 * QTMU_RELAY_DELAY);
               // Try to make a period measurement before connecting to the calbus...
               // We should get a timeout
               SelfTestPeriodMeasurement25Volt(slot, channel, &done,
                                               &num_measurements,
                                               &measured_value, trigger,
                                               QTMU_MAX_DIRECT_PATH_VOLTAGE
                                               / 2.0);
               StopSelfTestWaveform(slot);
               // We expect the measurement *not* to be completed
               test_number =
                   QTMU_CHECKER_BUFFERED_25V_TRIGGER_CONNECTIVITY_TEST_NUMBER
                   + ((trigger - QTMU_TRIGGER1 + 1) * 100) +
                   ((filter + 1) * 10);
               FilteredPathConnectivity[trigger][BufferedPath_25V][filter]
                   &=
                   tester->DLog(test_number, "Path disconnection    ",
                                !done, true, true, U_BOOL, msg, slot, 0);

               // Now connect to the calbus and verify we can make a measurement
               qtmu->ConnectCalBusPath(slot, trigger);
               qtmu->WaituSec(2 * QTMU_RELAY_DELAY);
               // Make a period measurement to verify connectivity
               SelfTestPeriodMeasurement25Volt(slot, channel, &done,
                                               &num_measurements,
                                               &measured_value, trigger,
                                               QTMU_MAX_DIRECT_PATH_VOLTAGE
                                               / 2.0);

               measured_period = 0.0;
               // We expect the measurement to be done by now
               if (done) {
                  // We expect a single measurement being returned
                  if (num_measurements) {
                     if (num_measurements == 1) {
                        measured_period = *measured_value;
                     }
                     if (measured_value) {
                        delete[]measured_value;
                        measured_value = NULL;
                     }
                  }
               }

               test_number =
                   QTMU_CHECKER_BUFFERED_25V_TRIGGER_CONNECTIVITY_TEST_NUMBER
                   + ((trigger - QTMU_TRIGGER1 + 1) * 100) +
                   ((filter + 1) * 10) + 1;
               FilteredPathConnectivity[trigger][BufferedPath_25V][filter]
                   &=
                   tester->DLog(test_number,
                                "Measured period (DUT Arm)      ",
                                measured_period,
                                QTMU_CHECKER_MIN_TEST_PERIOD,
                                QTMU_CHECKER_MAX_TEST_PERIOD, U_us, msg,
                                slot, channel);

               pass &=
                   FilteredPathConnectivity[trigger][BufferedPath_25V]
                   [filter];

               all_pass &= pass;

//*********************************************
//THIS SECTION IS FOR TROUBLE SHOOTING
//option (1) ^ Pass (1) = 0
//option (0) ^ Pass (0) = 0
//Debug = by default = False
               BOOL filter100khz = TRUE;
               BOOL filter1mhz = TRUE;
               BOOL filter10mhz = TRUE;
               BOOL filter100 = TRUE;
               BOOL filter1 = TRUE;
               BOOL filter10 = TRUE;
               BOOL filter_option = TRUE;
               debug = tester->GetParmBool("DEBUG_LOOP");
               option = tester->GetParmBool("TEST_OPTION");
               filter100khz = tester->GetParmBool("100KHZ");
               filter100 = (filter100khz && (filter == Filter100KHz));
               filter1mhz = tester->GetParmBool("1MHZ");
               filter1 = (filter1mhz && (filter == Filter1MHz));
               filter10mhz = tester->GetParmBool("10MHZ");
               filter10 = (filter10mhz && (filter == Filter10MHz));
               filter_option = (filter100 || filter1 || filter10);
               option_loop = option ^ pass;
               if (!option_loop) {
                  while (debug && filter_option) {
                     //  Make a period measurement to verify connectivity
                     SelfTestPeriodMeasurement25Volt(slot, channel, &done,
                                                     &num_measurements,
                                                     &measured_value,
                                                     trigger,
                                                     QTMU_MAX_DIRECT_PATH_VOLTAGE
                                                     / 2.0);
                  }
               }
//*********************************************         
               StopSelfTestWaveform(slot);
               qtmu->DisconnectPath(slot, trigger);
               qtmu->SetCalpot(slot, trigger, wiperA, 0);
               qtmu->WaituSec(QTMU_RELAY_DELAY);
            }
         }
         qtmu->DisconnectPath(slot, channel);
         qtmu->SetCalpot(slot, channel, wiperA, 0);
         qtmu->WaituSec(QTMU_RELAY_DELAY);
      } else {
         // There is no associated start/stop path that passed connectivity
         // We can't test the trigger path, so assume it has no connectivity either
         for (filter = Filter100KHz; filter <= Filter10MHz; filter++) {
            FilteredPathConnectivity[trigger][BufferedPath_25V][filter] =
                false;
         }
         pass = false;
      }
   }

   // log result
   const char *testName =
       QTMU_CHECKER_BUFFERED_25V_TRIGGER_CONNECTIVITY_TEST_NAME
       " (TED->Stop ACAM)";
   if (!all_pass) {
      tester->DLogFailMessage(slot, 0, AUTONUM, testName, "FAILED");
   } else {
      tester->DLogTestMessage(0, "Slot %d - %s PASSED", slot, testName);
   }

   return all_pass ? true : false;
}

//---------------------------------------------------------------------------------------------------------------------
// QtmuBuffered100VTriggerConnectivityTest
//---------------------------------------------------------------------------------------------------------------------
bool QtmuBuffered100VTriggerConnectivityTest(UINT slot)
{
   eQtmuPath path;
   eQtmuFilter filter;
   unsigned int channel;
   unsigned int trigger;
   unsigned int test_number;
   unsigned int num_measurements;
   double measured_period;
   double *measured_value;
   char msg[512];
   bool done;
   BOOL all_pass = TRUE;
   BOOL debug = TRUE;
   BOOL option = TRUE;
   BOOL option_loop = TRUE;

   // initial log
   tester->
       DLog(QTMU_CHECKER_BUFFERED_100V_TRIGGER_CONNECTIVITY_TEST_NUMBER,
            QTMU_CHECKER_BUFFERED_100V_TRIGGER_CONNECTIVITY_TEST_NAME,
            TRUE, TRUE, TRUE, U_BOOL, "", slot, 0);
   QtmuForceAllTests();
   // Test the trigger indirect path connection for all channels
   for (trigger = QTMU_TRIGGER1; trigger <= QTMU_TRIGGER4; trigger++) {
      BOOL pass = TRUE;
      if (FindSignalInputForTrigger(trigger, &channel, &path, &filter)) {
         path = BufferedPath_100V;
         filter = Filter10MHz;
         // Connect the available signal input to the calbus
         switch (path) {
         case DirectPath:
         case IndirectPath:
            qtmu->ConnectDirectPath(slot, channel, filter,
                                    QTMU_MIN_DIRECT_PATH_VOLTAGE,
                                    QTMU_MAX_DIRECT_PATH_VOLTAGE);
            break;
         case BufferedPath_25V:
            qtmu->ConnectBufferedPath(slot, channel, filter,
                                      QTMU_MIN_BUFFERED_PATH_25V_VOLTAGE,
                                      QTMU_MAX_BUFFERED_PATH_25V_VOLTAGE);
            break;
         case BufferedPath_100V:
         default:
            qtmu->ConnectBufferedPath(slot, channel, filter,
                                      QTMU_MIN_BUFFERED_PATH_100V_VOLTAGE,
                                      QTMU_MAX_BUFFERED_PATH_100V_VOLTAGE);
            break;
         }
         qtmu->ConnectCalBusPath(slot, channel);
         qtmu->SetCalpot(slot, channel, wiperB, 173);
         qtmu->WaituSec(2 * QTMU_RELAY_DELAY);

         for (filter = Filter100KHz; filter <= Filter10MHz; filter++) {
            // Only perform this test on channels that (so far) have connectivity
            if (FilteredPathConnectivity[trigger][BufferedPath_100V]
                [filter] || ForceAll) {
               sprintf(msg, "%s - %s", qtmu_channel_names[trigger],
                       qtmu_filter_names[filter]);

               qtmu->ConnectBufferedPath(slot, trigger, filter,
                                         QTMU_MIN_BUFFERED_PATH_100V_VOLTAGE,
                                         QTMU_MAX_BUFFERED_PATH_100V_VOLTAGE);
               qtmu->SetCalpot(slot, trigger, wiperB, 173);
               qtmu->WaituSec(2 * QTMU_RELAY_DELAY);
               // Try to make a period measurement before connecting to the calbus...
               // We should get a timeout
               SelfTestPeriodMeasurement100Volt(slot, channel, &done,
                                                &num_measurements,
                                                &measured_value, trigger,
                                                QTMU_MAX_DIRECT_PATH_VOLTAGE
                                                / 2.0);
               StopSelfTestWaveform(slot);
               // We expect the measurement *not* to be completed
               test_number =
                   QTMU_CHECKER_BUFFERED_100V_TRIGGER_CONNECTIVITY_TEST_NUMBER
                   + ((trigger - QTMU_TRIGGER1 + 1) * 100) +
                   ((filter + 1) * 10);
               FilteredPathConnectivity[trigger][BufferedPath_100V][filter]
                   &=
                   tester->DLog(test_number, "Path disconnection    ",
                                !done, true, true, U_BOOL, msg, slot,
                                channel);

               // Now connect to the calbus and verify we can make a measurement
               qtmu->ConnectCalBusPath(slot, trigger);
               qtmu->WaituSec(2 * QTMU_RELAY_DELAY);
               // Make a period measurement to verify connectivity
               SelfTestPeriodMeasurement100Volt(slot, channel, &done,
                                                &num_measurements,
                                                &measured_value, trigger,
                                                QTMU_MAX_DIRECT_PATH_VOLTAGE
                                                / 2.0);

               measured_period = 0.0;
               // We expect the measurement to be done by now
               if (done) {
                  if (num_measurements) {
                     if (num_measurements == 1) {
                        measured_period = *measured_value;
                     }
                     if (measured_value) {
                        delete[]measured_value;
                        measured_value = NULL;
                     }
                  }
               }

               test_number =
                   QTMU_CHECKER_BUFFERED_100V_TRIGGER_CONNECTIVITY_TEST_NUMBER
                   + ((trigger - QTMU_TRIGGER1 + 1) * 100) +
                   ((filter + 1) * 10) + 1;
               FilteredPathConnectivity[trigger][BufferedPath_100V][filter]
                   &=
                   tester->DLog(test_number,
                                "Measured period (DUT Arm)      ",
                                measured_period,
                                QTMU_CHECKER_MIN_TEST_PERIOD,
                                QTMU_CHECKER_MAX_TEST_PERIOD, U_us, msg,
                                slot, channel);

               pass &=
                   FilteredPathConnectivity[trigger][BufferedPath_100V]
                   [filter];

               all_pass &= pass;

//*********************************************
//THIS SECTION IS FOR TROUBLE SHOOTING
//option (1) ^ Pass (1) = 0
//option (0) ^ Pass (0) = 0
//Debug = by default = False
               BOOL filter100khz = TRUE;
               BOOL filter1mhz = TRUE;
               BOOL filter10mhz = TRUE;
               BOOL filter100 = TRUE;
               BOOL filter1 = TRUE;
               BOOL filter10 = TRUE;
               BOOL filter_option = TRUE;
               debug = tester->GetParmBool("DEBUG_LOOP");
               option = tester->GetParmBool("TEST_OPTION");
               filter100khz = tester->GetParmBool("100KHZ");
               filter100 = (filter100khz && (filter == Filter100KHz));
               filter1mhz = tester->GetParmBool("1MHZ");
               filter1 = (filter1mhz && (filter == Filter1MHz));
               filter10mhz = tester->GetParmBool("10MHZ");
               filter10 = (filter10mhz && (filter == Filter10MHz));
               filter_option = (filter100 || filter1 || filter10);
               option_loop = option ^ pass;
               if (!option_loop) {
                  while (debug && filter_option) {
                     //  Make a period measurement to verify connectivity
                     SelfTestPeriodMeasurement100Volt(slot, channel, &done,
                                                      &num_measurements,
                                                      &measured_value,
                                                      trigger,
                                                      QTMU_MAX_DIRECT_PATH_VOLTAGE
                                                      / 2.0);
                  }
               }
//*********************************************         
               StopSelfTestWaveform(slot);
               qtmu->DisconnectPath(slot, trigger);
               qtmu->SetCalpot(slot, trigger, wiperB, 0);
               qtmu->WaituSec(QTMU_RELAY_DELAY);
            }
         }
         qtmu->DisconnectPath(slot, channel);
         qtmu->SetCalpot(slot, channel, wiperB, 0);
         qtmu->WaituSec(QTMU_RELAY_DELAY);
      } else {
         // There is no associated start/stop path that passed connectivity
         // We can't test the trigger path, so assume it has no connectivity either
         for (filter = Filter100KHz; filter <= Filter10MHz; filter++) {
            FilteredPathConnectivity[trigger][BufferedPath_100V][filter] =
                false;
         }
         pass = false;
      }
   }

   // log result
   const char *testName =
       QTMU_CHECKER_BUFFERED_100V_TRIGGER_CONNECTIVITY_TEST_NAME
       " (TED->Stop ACAM)";
   if (!all_pass) {
      tester->DLogFailMessage(slot, 0, AUTONUM, testName, "FAILED");
   } else {
      tester->DLogTestMessage(0, "Slot %d - %s PASSED", slot, testName);
   }

   return all_pass ? true : false;
}


//---------------------------------------------------------------------------------------------------------------------
// QtmuBuffered25VTriggerConnectivityTestLowVolt
//---------------------------------------------------------------------------------------------------------------------
bool QtmuBuffered25VTriggerConnectivityLowVoltTest(UINT slot)
{
   eQtmuPath path;
   eQtmuFilter filter;
   unsigned int channel;
   unsigned int trigger;
   unsigned int test_number;
   unsigned int num_measurements;
   double measured_period;
   double *measured_value;
   char msg[512];
   bool done;
   BOOL all_pass = TRUE;
   BOOL debug = TRUE;
   BOOL option = TRUE;
   BOOL option_loop = TRUE;


   // initial log
   tester->
       DLog
       (QTMU_CHECKER_BUFFERED_25V_TRIGGER_CONNECTIVITY_LOW_VOLT_TEST_NUMBER,
        QTMU_CHECKER_BUFFERED_25V_TRIGGER_CONNECTIVITY_LOW_VOLT_TEST_NAME,
        TRUE, TRUE, TRUE, U_BOOL, "", slot, 0);
   QtmuForceAllTests();
   // Test the trigger buffered path (-5.0V/+25.0V) connection for all channels
   for (trigger = QTMU_TRIGGER1; trigger <= QTMU_TRIGGER4; trigger++) {
      BOOL pass = TRUE;
      if (FindSignalInputForTrigger(trigger, &channel, &path, &filter)) {
         // Connect the available signal input to the calbus

         path = BufferedPath_25V;
         filter = Filter10MHz;
         switch (path) {
         case DirectPath:
         case IndirectPath:
            qtmu->ConnectDirectPath(slot, channel, filter,
                                    QTMU_MIN_DIRECT_PATH_VOLTAGE,
                                    QTMU_MAX_DIRECT_PATH_VOLTAGE);
            break;
         case BufferedPath_25V:
            qtmu->ConnectBufferedPath(slot, channel, filter,
                                      QTMU_MIN_BUFFERED_PATH_25V_VOLTAGE,
                                      QTMU_MAX_BUFFERED_PATH_25V_VOLTAGE);
            break;
         case BufferedPath_100V:
         default:
            qtmu->ConnectBufferedPath(slot, channel, filter,
                                      QTMU_MIN_BUFFERED_PATH_100V_VOLTAGE,
                                      QTMU_MAX_BUFFERED_PATH_100V_VOLTAGE);
            break;
         }
         qtmu->ConnectCalBusPath(slot, channel);
         qtmu->SetCalpot(slot, channel, wiperA, 169);
         qtmu->WaituSec(2 * QTMU_RELAY_DELAY);

         for (filter = Filter100KHz; filter <= Filter10MHz; filter++) {
            // Only perform this test on channels that (so far) have connectivity
            if (FilteredPathConnectivity[trigger][BufferedPath_25V][filter]
                || ForceAll) {
               sprintf(msg, "%s - %s", qtmu_channel_names[trigger],
                       qtmu_filter_names[filter]);

               qtmu->ConnectBufferedPath(slot, trigger, filter,
                                         QTMU_MIN_BUFFERED_PATH_25V_VOLTAGE,
                                         QTMU_MAX_BUFFERED_PATH_25V_VOLTAGE);
               qtmu->SetCalpot(slot, trigger, wiperA, 169);
               qtmu->WaituSec(2 * QTMU_RELAY_DELAY);
               // Try to make a period measurement before connecting to the calbus...
               // We should get a timeout
               SelfTestPeriodMeasurementLowVolt(slot, channel, &done,
                                                &num_measurements,
                                                &measured_value, trigger,
                                                QTMU_MAX_DIRECT_PATH_VOLTAGE
                                                / 2.0);
               StopSelfTestWaveform(slot);
               // We expect the measurement *not* to be completed
               test_number =
                   QTMU_CHECKER_BUFFERED_25V_TRIGGER_CONNECTIVITY_LOW_VOLT_TEST_NUMBER
                   + ((trigger - QTMU_TRIGGER1 + 1) * 100) +
                   ((filter + 1) * 10);
               FilteredPathConnectivity[trigger][BufferedPath_25V][filter]
                   &=
                   tester->DLog(test_number, "Path disconnection    ",
                                !done, true, true, U_BOOL, msg, slot,
                                channel);

               // Now connect to the calbus and verify we can make a measurement
               qtmu->ConnectCalBusPath(slot, trigger);
               qtmu->WaituSec(2 * QTMU_RELAY_DELAY);
               // Make a period measurement to verify connectivity
               SelfTestPeriodMeasurementLowVolt(slot, channel, &done,
                                                &num_measurements,
                                                &measured_value, trigger,
                                                QTMU_MAX_DIRECT_PATH_VOLTAGE
                                                / 2.0);

               measured_period = 0.0;
               // We expect the measurement to be done by now
               if (done) {
                  // We expect a single measurement being returned
                  if (num_measurements) {
                     if (num_measurements == 1) {
                        measured_period = *measured_value;
                     }
                     if (measured_value) {
                        delete[]measured_value;
                        measured_value = NULL;
                     }
                  }
               }

               test_number =
                   QTMU_CHECKER_BUFFERED_25V_TRIGGER_CONNECTIVITY_LOW_VOLT_TEST_NUMBER
                   + ((trigger - QTMU_TRIGGER1 + 1) * 100) +
                   ((filter + 1) * 10) + 1;
               FilteredPathConnectivity[trigger][BufferedPath_25V][filter]
                   &=
                   tester->DLog(test_number,
                                "Measured period (DUT Arm)      ",
                                measured_period,
                                QTMU_CHECKER_MIN_TEST_PERIOD,
                                QTMU_CHECKER_MAX_TEST_PERIOD, U_us, msg,
                                slot, channel);

               pass &=
                   FilteredPathConnectivity[trigger][BufferedPath_25V]
                   [filter];


               all_pass &= pass;

//*********************************************
//THIS SECTION IS FOR TROUBLE SHOOTING
//option (1) ^ Pass (1) = 0
//option (0) ^ Pass (0) = 0
//Debug = by default = False
               BOOL filter100khz = TRUE;
               BOOL filter1mhz = TRUE;
               BOOL filter10mhz = TRUE;
               BOOL filter100 = TRUE;
               BOOL filter1 = TRUE;
               BOOL filter10 = TRUE;
               BOOL filter_option = TRUE;
               debug = tester->GetParmBool("DEBUG_LOOP");
               option = tester->GetParmBool("TEST_OPTION");
               filter100khz = tester->GetParmBool("100KHZ");
               filter100 = (filter100khz && (filter == Filter100KHz));
               filter1mhz = tester->GetParmBool("1MHZ");
               filter1 = (filter1mhz && (filter == Filter1MHz));
               filter10mhz = tester->GetParmBool("10MHZ");
               filter10 = (filter10mhz && (filter == Filter10MHz));
               filter_option = (filter100 || filter1 || filter10);
               option_loop = option ^ pass;
               if (!option_loop) {
                  while (debug && filter_option) {
                     //  Make a period measurement to verify connectivity
                     SelfTestPeriodMeasurementLowVolt(slot, channel, &done,
                                                      &num_measurements,
                                                      &measured_value,
                                                      trigger,
                                                      QTMU_MAX_DIRECT_PATH_VOLTAGE
                                                      / 2.0);
                  }
               }
//*********************************************         
               StopSelfTestWaveform(slot);
               qtmu->DisconnectPath(slot, trigger);
               qtmu->SetCalpot(slot, trigger, wiperA, 0);
               qtmu->WaituSec(QTMU_RELAY_DELAY);
            }
         }
         qtmu->DisconnectPath(slot, channel);
         qtmu->SetCalpot(slot, channel, wiperA, 0);
         qtmu->WaituSec(QTMU_RELAY_DELAY);
      } else {
         // There is no associated start/stop path that passed connectivity
         // We can't test the trigger path, so assume it has no connectivity either
         for (filter = Filter100KHz; filter <= Filter10MHz; filter++) {
            FilteredPathConnectivity[trigger][BufferedPath_25V][filter] =
                false;
         }
         pass = false;
      }
   }

   // log result
   const char *testName =
       QTMU_CHECKER_BUFFERED_25V_TRIGGER_CONNECTIVITY_LOW_VOLT_TEST_NAME
       " (TED->Stop ACAM)";
   if (!all_pass) {
      tester->DLogFailMessage(slot, 0, AUTONUM, testName, "FAILED");
   } else {
      tester->DLogTestMessage(0, "Slot %d - %s PASSED", slot, testName);
   }

   return all_pass ? true : false;
}




//---------------------------------------------------------------------------------------------------------------------
// QtmuDUTANALOGIndirectPathConnectivityTest
//---------------------------------------------------------------------------------------------------------------------
bool QtmuDUTANALOGIndirectPathConnectivityTest(UINT slot)
{
   eQtmuFilter filter;
   unsigned int channel;
   unsigned int num_measurements;
   double measured_period = 0.0;
   double *measured_value;
   char msg[512];
   bool done;
   BOOL all_pass = TRUE;
   BOOL debug = TRUE;
   BOOL option = TRUE;
   BOOL option_loop = TRUE;
   // initial log
   tester->
       DLog(QTMU_CHECKER_DUT_ANALOG_INDIRECT_PATH_CONNECTIVITY_TEST_NUMBER,
            QTMU_CHECKER_DUT_ANALOG_INDIRECT_PATH_CONNECTIVITY_TEST_NAME,
            TRUE, TRUE, TRUE, U_BOOL, "", slot, 0);

   // Test the "indirect" path signal inputs for all channels
   qtmu->SetRegister(slot, QTMU_MISC_RLYS, (unsigned short int) 0x430); //close Du_test_con relay

   QtmuForceAllTests();
   for (channel = QTMU_SIGNAL1_A; channel <= QTMU_SIGNAL_INPUTS_PER_BOARD;
        channel++) {
      for (filter = Filter100KHz; filter <= Filter10MHz; filter++) {
         // Only perform this test on channels that (so far) have connectivity
         if (FilteredPathConnectivity[channel][IndirectPath][filter]
             || ForceAll) {
            sprintf(msg, "%s - %s", qtmu_channel_names[channel],
                    qtmu_filter_names[filter]);

            // Connect the channel's direct path 
            qtmu->ConnectDirectPath(slot, channel, filter,
                                    QTMU_MIN_DIRECT_PATH_VOLTAGE,
                                    QTMU_MAX_DIRECT_PATH_VOLTAGE);
            qtmu->WaituSec(2 * QTMU_RELAY_DELAY);
            // Try to make a period measurement before connecting to the calbus...
            // We should get a timeout
            DutSelfTestPeriodMeasurement(slot, channel, &done,
                                         &num_measurements,
                                         &measured_value);
            StopSelfTestWaveform(slot);
            // We expect the measurement *not* to be completed
            FilteredPathConnectivity[channel][IndirectPath][filter] &=
                tester->
                DLog(QTMU_CHECKER_INDIRECT_PATH_CONNECTIVITY_TEST_NUMBER +
                     (channel * 100) + (filter + 1) * 10,
                     "Path disconnection   ", !done, true, true, U_BOOL,
                     msg, slot, channel);

            BOOL pass = TRUE;
            // Now connect to the Dut calbus and verify we can make a measurement    
            qtmu->ConnectDutPath(slot, channel);
            qtmu->WaituSec(2 * QTMU_RELAY_DELAY);
            // Make a period measurement to verify connectivity
            DutSelfTestPeriodMeasurement(slot, channel, &done,
                                         &num_measurements,
                                         &measured_value);

            // We expect the measurement to be done by now
            measured_period = 0.0;
            if (done) {
               // We expect a single measurement being returned
               if (num_measurements) {
                  if (num_measurements == 1) {
                     measured_period = *measured_value;
                  }
                  if (measured_value) {
                     delete[]measured_value;
                     measured_value = NULL;
                  }
               }
            }


            pass &=
                tester->
                DLog
                (QTMU_CHECKER_DUT_ANALOG_INDIRECT_PATH_CONNECTIVITY_TEST_NUMBER
                 + (channel * 100) + (filter + 1) * 10 + 1,
                 "Measured period (CPU Arm)      ", measured_period,
                 QTMU_CHECKER_MIN_TEST_PERIOD,
                 QTMU_CHECKER_MAX_TEST_PERIOD, U_us, msg, slot, channel);
            all_pass &= pass;

//*********************************************
//THIS SECTION IS FOR TROUBLE SHOOTING
//option (1) ^ Pass (1) = 0
//option (0) ^ Pass (0) = 0
//Debug = by default = False
            BOOL filter100khz = TRUE;
            BOOL filter1mhz = TRUE;
            BOOL filter10mhz = TRUE;
            BOOL filter100 = TRUE;
            BOOL filter1 = TRUE;
            BOOL filter10 = TRUE;
            BOOL filter_option = TRUE;
            debug = tester->GetParmBool("DEBUG_LOOP");
            option = tester->GetParmBool("TEST_OPTION");
            filter100khz = tester->GetParmBool("100KHZ");
            filter100 = (filter100khz && (filter == Filter100KHz));
            filter1mhz = tester->GetParmBool("1MHZ");
            filter1 = (filter1mhz && (filter == Filter1MHz));
            filter10mhz = tester->GetParmBool("10MHZ");
            filter10 = (filter10mhz && (filter == Filter10MHz));
            filter_option = (filter100 || filter1 || filter10);
            option_loop = option ^ pass;
            if (!option_loop) {
               while (debug && filter_option) {
                  //  Make a period measurement to verify connectivity
                  DutSelfTestPeriodMeasurement(slot, channel, &done,
                                               &num_measurements,
                                               &measured_value);
               }
            }
//*********************************************
            StopSelfTestWaveform(slot);
            qtmu->DisconnectPath(slot, channel);
            qtmu->WaituSec(QTMU_RELAY_DELAY);

         }
      }
   }

   qtmu->SetRegister(slot, QTMU_MISC_RLYS, (unsigned short int) 0x420);

   // log result
   const char *testName =
       QTMU_CHECKER_DUT_ANALOG_INDIRECT_PATH_CONNECTIVITY_TEST_NAME
       " (TED->Stop ACAM)";
   if (!all_pass) {
      tester->DLogFailMessage(slot, 0, AUTONUM, testName, "FAILED");
   } else {
      tester->DLogTestMessage(0, "Slot %d - %s PASSED", slot, testName);
   }

   return all_pass ? true : false;
}


//---------------------------------------------------------------------------------------------------------------------
// QtmuDUTANALOGDirectTriggerConnectivityTest
//---------------------------------------------------------------------------------------------------------------------
bool QtmuDUTANALOGDirectTriggerConnectivityTest(UINT slot)
{
   eQtmuPath path;
   eQtmuFilter filter;
   unsigned int channel;
   unsigned int trigger;
   unsigned int num_measurements;
   double measured_period;
   double *measured_value;
   char msg[512];
   bool done;
   BOOL all_pass = TRUE;
   BOOL debug = TRUE;
   BOOL option = TRUE;
   BOOL option_loop = TRUE;


   // initial log
   tester->DLog(QTMU_CHECKER_DIRECT_TRIGGER_CONNECTIVITY_TEST_NUMBER,
                QTMU_CHECKER_DIRECT_TRIGGER_CONNECTIVITY_TEST_NAME, TRUE,
                TRUE, TRUE, U_BOOL, "", slot, 0);

   QtmuForceAllTests();
   qtmu->SetRegister(slot, QTMU_MISC_RLYS, (unsigned short int) 0x430); //close Du_test_con relay
   // Test the trigger direct path connection for all channels
   for (trigger = QTMU_TRIGGER1; trigger <= QTMU_TRIGGER4; trigger++) {
      BOOL pass = TRUE;
      // Only perform this test on channels that (so far) have connectivity
      if (DirectPathConnectivity[trigger] || ForceAll) {

         // Check if we can find a signal input associated with this trigger path
         // that has passed connectivity so far
         if (FindSignalInputForTrigger(trigger, &channel, &path, &filter)) {
            sprintf(msg, "%s", qtmu_channel_names[trigger]);

            // Connect the available signal input to the calbus
            switch (path) {
            case DirectPath:
            case IndirectPath:
               qtmu->ConnectDirectPath(slot, channel, filter,
                                       QTMU_MIN_DIRECT_PATH_VOLTAGE,
                                       QTMU_MAX_DIRECT_PATH_VOLTAGE);
               break;
            case BufferedPath_25V:
               qtmu->ConnectBufferedPath(slot, channel, filter,
                                         QTMU_MIN_BUFFERED_PATH_25V_VOLTAGE,
                                         QTMU_MAX_BUFFERED_PATH_25V_VOLTAGE);
               break;
            case BufferedPath_100V:
            default:
               qtmu->ConnectBufferedPath(slot, channel, filter,
                                         QTMU_MIN_BUFFERED_PATH_100V_VOLTAGE,
                                         QTMU_MAX_BUFFERED_PATH_100V_VOLTAGE);
               break;
            }
            //     qtmu->ConnectCalBusPath(slot, channel);
            qtmu->ConnectDutPath(slot, channel);        //connect dut path start/stop
            qtmu->ConnectDirectPath(slot, trigger, FilterNotSpecified,
                                    QTMU_MIN_DIRECT_PATH_VOLTAGE,
                                    QTMU_MAX_DIRECT_PATH_VOLTAGE);
            qtmu->WaituSec(2 * QTMU_RELAY_DELAY);
            // Try to make a period measurement before connecting to the calbus...
            // We should get a timeout
            DutSelfTestPeriodMeasurement(slot, channel, &done,
                                         &num_measurements,
                                         &measured_value, trigger,
                                         QTMU_MAX_DIRECT_PATH_VOLTAGE /
                                         2.0);
            StopSelfTestWaveform(slot);
            // We expect the measurement *not* to be completed
            DirectPathConnectivity[trigger] &=
                tester->
                DLog(QTMU_CHECKER_DIRECT_TRIGGER_CONNECTIVITY_TEST_NUMBER +
                     ((trigger - QTMU_TRIGGER1 + 1) * 100),
                     "Path disconnection    ", !done, true, true, U_BOOL,
                     msg, slot, channel);

            // Now connect to the calbus and verify we can make a measurement
            qtmu->ConnectDutPath(slot, trigger);        //connect trigger dut path relay
            qtmu->WaituSec(2 * QTMU_RELAY_DELAY);
            // Make a period measurement to verify connectivity
            DutSelfTestPeriodMeasurement(slot, channel, &done,
                                         &num_measurements,
                                         &measured_value, trigger,
                                         QTMU_MAX_DIRECT_PATH_VOLTAGE /
                                         2.0);
            // We expect the measurement to be done by now
            measured_period = 0.0;
            if (done) {
               // We expect a single measurement being returned
               if (num_measurements) {
                  if (num_measurements == 1) {
                     measured_period = *measured_value;
                  }
                  if (measured_value) {
                     delete[]measured_value;
                     measured_value = NULL;
                  }
               }
            }

            DirectPathConnectivity[trigger] &=
                tester->
                DLog(QTMU_CHECKER_DIRECT_TRIGGER_CONNECTIVITY_TEST_NUMBER +
                     ((trigger - QTMU_TRIGGER1 + 1) * 100) + 1,
                     "Measured period (DUT Arm)      ", measured_period,
                     QTMU_CHECKER_MIN_TEST_PERIOD,
                     QTMU_CHECKER_MAX_TEST_PERIOD, U_us, msg, slot,
                     channel);

         } else {
            // There is no associated start/stop path that passed connectivity
            // We can't test the trigger path, so assume it has no connectivity either
            DirectPathConnectivity[trigger] = false;
         }
         pass &= DirectPathConnectivity[trigger];


         all_pass &= pass;
//*********************************************
//THIS SECTION IS FOR TROUBLE SHOOTING
//option (1) ^ Pass (1) = 0
//option (0) ^ Pass (0) = 0
//Debug = by default = False

         debug = tester->GetParmBool("DEBUG_LOOP");
         option = tester->GetParmBool("TEST_OPTION");
         option_loop = option ^ pass;
         if (!option_loop) {
            while (debug) {
               //  Make a period measurement to verify connectivity
               DutSelfTestPeriodMeasurement(slot, channel, &done,
                                            &num_measurements,
                                            &measured_value, trigger,
                                            QTMU_MAX_DIRECT_PATH_VOLTAGE /
                                            2.0);

            }
         }
//*********************************************

         StopSelfTestWaveform(slot);
         qtmu->DisconnectPath(slot, channel);
         qtmu->DisconnectPath(slot, trigger);
         qtmu->WaituSec(QTMU_RELAY_DELAY);

      }
   }

   qtmu->SetRegister(slot, QTMU_MISC_RLYS, (unsigned short int) 0x420);
   qtmu->WaituSec(QTMU_RELAY_DELAY);

   // log result
   const char *testName =
       QTMU_CHECKER_DUTANALOG_DIRECT_TRIGGER_CONNECTIVITY_TEST_NAME
       " (TED->Stop ACAM)";
   if (!all_pass) {
      tester->DLogFailMessage(slot, 0, AUTONUM, testName, "FAILED");
   } else {
      tester->DLogTestMessage(0, "Slot %d - %s PASSED", slot, testName);
   }

   return all_pass ? true : false;
}






//---------------------------------------------------------------------------------------------------------------------
// QtmuFilterPerformanceTest 
// 7/18/06 Limits changed
//---------------------------------------------------------------------------------------------------------------------
bool QtmuFilterPerformanceTest(UINT slot)
{
   QtmuRiseParameters RiseParameters;
   QtmuArmParameters ArmParameters;
   eQtmuFilter filter;
   unsigned int channel;
   unsigned int num_measurements;
   double filtered_rise_time;
   unsigned long *event_count = NULL;
   double *measured_value;
   char msg[512];
   bool done;
   BOOL all_pass = TRUE;
   BOOL debug = TRUE;
   BOOL option = TRUE;
   BOOL option_loop = TRUE;

   // initial log
   tester->DLog(QTMU_CHECKER_FILTER_PERFORMANCE_TEST_NUMBER,
                QTMU_CHECKER_FILTER_PERFORMANCE_TEST_NAME, TRUE, TRUE,
                TRUE, U_BOOL, "", slot, 0);

   ArmParameters.ArmingMode = ArmImmediate;
   ArmParameters.TimeDelay = 0.0;
   ArmParameters.EventDelay = 0;

   RiseParameters.Samples = 1;
   QtmuForceAllTests();
   // Use "indirect" path signal inputs for all channels
   for (channel = QTMU_SIGNAL1_A; channel <= QTMU_SIGNAL_INPUTS_PER_BOARD;
        channel++) {
      // Set signal levels

      qtmu->SetVol(slot, channel, QTMU_CHECKER_FILTER_PERFORMANCE_VOL);
      qtmu->SetVolHyst(slot, channel, QTMU_CHECKER_VOL_HYST);
      qtmu->SetVoh(slot, channel, QTMU_CHECKER_FILTER_PERFORMANCE_VOH);
      qtmu->SetVohHyst(slot, channel, QTMU_CHECKER_VOH_HYST);

      // Set the measurement mode
      qtmu->SetRiseMode(slot, channel, &RiseParameters);
      qtmu->SetArmMode(slot, channel, &ArmParameters);

      for (filter = Filter100KHz; filter <= Filter10MHz; filter++) {
         // Only perform this test on channels that (so far) have connectivity
         if (FilteredPathConnectivity[channel][IndirectPath][filter]
             || ForceAll) {
            sprintf(msg, "%s - %s  (IndirectPath)",
                    qtmu_channel_names[channel],
                    qtmu_filter_names[filter]);

            BOOL pass = TRUE;
            // Connect the channel's indirect path 
            qtmu->ConnectDirectPath(slot, channel, filter,
                                    QTMU_MIN_DIRECT_PATH_VOLTAGE,
                                    QTMU_MAX_DIRECT_PATH_VOLTAGE);
            // Connect the channel to the calbus
            qtmu->ConnectCalBusPath(slot, channel);
            qtmu->WaituSec(2 * QTMU_RELAY_DELAY);
            qtmu->Start(slot, channel);
            // and now start the self-test waveform
            StartSelfTestWaveform(slot, QTMU_CHECKER_SELF_TEST_PERIOD);
            // Wait a while to make sure the measurement has completed
            qtmu->WaituSec(int (QTMU_CHECKER_SELF_TEST_PERIOD * 1.0E6) *
                           20);

            qtmu->MeasurementStatus(slot, channel, &done);
            pass &= (done ? TRUE : FALSE);

            filtered_rise_time = 0.0;
            if (done) {
               // Read the measured value and the number of measurements obtained
               qtmu->ReadMeasurements(slot, channel, &num_measurements,
                                      &event_count, &measured_value);

               if (num_measurements == 1) {
                  filtered_rise_time = *measured_value;
               }
               if (measured_value) {
                  delete[]measured_value;
                  measured_value = NULL;
               }
               if (event_count) {
                  delete[]event_count;
                  event_count = NULL;
               }
            }

            pass &=
                tester->DLog(QTMU_CHECKER_FILTER_PERFORMANCE_TEST_NUMBER +
                             (channel * 100) + (filter + 1),
                             "Rise time (CPU Arm)", filtered_rise_time,
                             FilterPerformanceMinRiseTime[filter],
                             FilterPerformanceMaxRiseTime[filter], U_ns,
                             msg, slot, channel);


            all_pass &= pass;

//*********************************************
//THIS SECTION IS FOR TROUBLE SHOOTING
//option (1) ^ Pass (1) = 0
//option (0) ^ Pass (0) = 0
//Debug = by default = False
            BOOL filter100khz = TRUE;
            BOOL filter1mhz = TRUE;
            BOOL filter10mhz = TRUE;
            BOOL filter100 = TRUE;
            BOOL filter1 = TRUE;
            BOOL filter10 = TRUE;
            BOOL filter_option = TRUE;
            debug = tester->GetParmBool("DEBUG_LOOP");
            option = tester->GetParmBool("TEST_OPTION");
            filter100khz = tester->GetParmBool("100KHZ");
            filter100 = (filter100khz && (filter == Filter100KHz));
            filter1mhz = tester->GetParmBool("1MHZ");
            filter1 = (filter1mhz && (filter == Filter1MHz));
            filter10mhz = tester->GetParmBool("10MHZ");
            filter10 = (filter10mhz && (filter == Filter10MHz));
            filter_option = (filter100 || filter1 || filter10);
            option_loop = option ^ pass;
            if (!option_loop) {
               while (debug && filter_option) {
                  //  Make a period measurement to verify connectivity
                  StartSelfTestWaveform(slot,
                                        QTMU_CHECKER_SELF_TEST_PERIOD);
               }
            }
//*********************************************

            StopSelfTestWaveform(slot);
            qtmu->DisconnectPath(slot, channel);
            qtmu->WaituSec(QTMU_RELAY_DELAY);
         }
      }
   }

   // log result
   const char *testName =
       QTMU_CHECKER_FILTER_PERFORMANCE_TEST_NAME
       " (TED->Stop & Start ACAMs)";
   if (!all_pass) {
      tester->DLogFailMessage(slot, 0, AUTONUM, testName, "FAILED");
   } else {
      tester->DLogTestMessage(0, "Slot %d - %s PASSED", slot, testName);
   }

   return all_pass ? true : false;
}



//---------------------------------------------------------------------------------------------------------------------
//QtmuRiseTimeTest
//---------------------------------------------------------------------------------------------------------------------
bool QtmuRiseTimeTest(UINT slot)
{
   QtmuRiseParameters RiseParameters;
   QtmuArmParameters ArmParameters[QTMU_CHECKER_RISE_TIME_ARMING_MODES];
   char *arm_msg[QTMU_CHECKER_RISE_TIME_ARMING_MODES] =
       { "CPU Arm", "VOH Arm", "VOL Arm" };
   eQtmuPath path;
   eQtmuFilter filter;
   unsigned int channel;
   unsigned int num_measurements;
   unsigned int ArmingMode;
   unsigned int i;
   double *measured_value;
   unsigned long *event_count = NULL;
   double *rise_time;
   char rise_msg[32];
   char msg[512];
   bool done;
   BOOL all_pass = TRUE;
   BOOL debug = TRUE;
   BOOL option = TRUE;
   BOOL option_loop = TRUE;


   // initial dlog
   tester->DLog(QTMU_CHECKER_RISE_TIME_TEST_NUMBER,
                QTMU_CHECKER_RISE_TIME_TEST_NAME, TRUE, TRUE, TRUE, U_BOOL,
                "", slot, 0);

   // Set measurement parameters
   RiseParameters.Samples = QTMU_CHECKER_RISE_TIME_SAMPLES;

   rise_time = new double[QTMU_CHECKER_RISE_TIME_SAMPLES];

   // Set the arming mode parameters that we want to test
   // CPU trigger
   ArmParameters[0].ArmingMode = ArmImmediate;
   ArmParameters[0].TimeDelay = 0.0;
   ArmParameters[0].EventDelay = 0;
   // Self arm on VOH
   ArmParameters[1].ArmingMode = ArmSelf;
   //ArmParameters[1].ArmingParameters.ArmSelfParameters.ArmingThreshold = Voh;
   ArmParameters[1].TimeDelay = 0.0;
   ArmParameters[1].EventDelay = 0;
   // Self arm on VOL
   ArmParameters[2].ArmingMode = ArmSelf;
   //ArmParameters[2].ArmingParameters.ArmSelfParameters.ArmingThreshold = Vol;
   ArmParameters[2].TimeDelay = 0.0;
   ArmParameters[2].EventDelay = 0;

   QtmuForceAllTests();
   // Loop for all signal inputs
   for (channel = QTMU_SIGNAL1_A; channel <= QTMU_SIGNAL_INPUTS_PER_BOARD;
        channel++) {
      // Test only those that passed the connectivity test
      if (DirectPathConnectivity[channel] || ForceAll) {
         sprintf(msg, "%s (Direct path)", qtmu_channel_names[channel]);

         // Connect path to calbus
         qtmu->ConnectDirectPath(slot, channel, FilterNotSpecified,
                                 QTMU_MIN_DIRECT_PATH_VOLTAGE,
                                 QTMU_MAX_DIRECT_PATH_VOLTAGE);
         qtmu->ConnectCalBusPath(slot, channel);
         qtmu->WaituSec(2 * QTMU_RELAY_DELAY);
         // Set signal levels
         qtmu->SetVol(slot, channel, QTMU_CHECKER_RISE_TIME_VOL);
         qtmu->SetVolHyst(slot, channel, QTMU_CHECKER_VOL_HYST);
         qtmu->SetVoh(slot, channel, QTMU_CHECKER_RISE_TIME_VOH);
         qtmu->SetVohHyst(slot, channel, QTMU_CHECKER_VOH_HYST);

         // Set the measurement mode
         qtmu->SetRiseMode(slot, channel, &RiseParameters);

         // Test every arming mode we want
         for (ArmingMode = 0;
              ArmingMode < QTMU_CHECKER_RISE_TIME_ARMING_MODES;
              ArmingMode++) {
            BOOL pass = TRUE;
            for (i = 0; i < QTMU_CHECKER_RISE_TIME_SAMPLES; i++)
               rise_time[i] = 0.0;
            sprintf(rise_msg, "Rise time (%s)", arm_msg[ArmingMode]);
            //sprintf(rise_msg, "Rise time (%s)", arm_msg[0]);
            qtmu->SetArmMode(slot, channel, &ArmParameters[ArmingMode]);
            //qtmu->SetArmMode (slot, channel, &ArmParameters[0]);
            // Start the measurement
            qtmu->Start(slot, channel);
            qtmu->WaituSec(QTMU_RELAY_DELAY);

            StartSelfTestWaveform(slot, QTMU_CHECKER_SELF_TEST_PERIOD);
            // Wait a while to make sure the measurement has completed
            qtmu->
                WaituSec(int
                         ((QTMU_CHECKER_SELF_TEST_PERIOD * 1.0E6) *
                          QTMU_CHECKER_RISE_TIME_SAMPLES * 25));

            // Make sure the measurement has completed
            qtmu->MeasurementStatus(slot, channel, &done);
            pass &= (done ? TRUE : FALSE);

            if (done) {

               // Read the measured value and the number of measurements obtained
               qtmu->ReadMeasurements(slot, channel, &num_measurements,
                                      &event_count, &measured_value);

               if (num_measurements == QTMU_CHECKER_RISE_TIME_SAMPLES) {
                  for (i = 0; i < num_measurements; i++) {
                     rise_time[i] = measured_value[i];
                  }
               }
               if (measured_value) {
                  delete[]measured_value;
                  measured_value = NULL;
               }
               if (event_count) {
                  delete[]event_count;
                  event_count = NULL;
               }
            }

            for (i = 0; i < QTMU_CHECKER_RISE_TIME_SAMPLES; i++) {
               // Test the results if we got the expeceted number of measurements
               pass &=
                   tester->DLog(QTMU_CHECKER_RISE_TIME_TEST_NUMBER +
                                (channel * 100) +
                                (ArmingMode *
                                 QTMU_CHECKER_RISE_TIME_ARMING_MODES) +
                                (i + 1), rise_msg, rise_time[i],
                                QTMU_CHECKER_MIN_RISE_TIME_DIRECT,
                                QTMU_CHECKER_MAX_RISE_TIME_DIRECT, U_ns,
                                msg, slot, channel);


               all_pass &= pass;

//*********************************************
//THIS SECTION IS FOR TROUBLE SHOOTING
//option (1) ^ Pass (1) = 0
//option (0) ^ Pass (0) = 0
//Debug = by default = False

               BOOL direct_path = TRUE;
               debug = tester->GetParmBool("DEBUG_LOOP");
               option = tester->GetParmBool("TEST_OPTION");
               direct_path = tester->GetParmBool("DIRECT_PATH");
               option_loop = option ^ pass;
               if (!option_loop) {
                  while (debug && direct_path) {
                     qtmu->SetArmMode(slot, channel,
                                      &ArmParameters[ArmingMode]);
                     qtmu->Start(slot, channel);
                     StartSelfTestWaveform(slot,
                                           QTMU_CHECKER_SELF_TEST_PERIOD);
                  }
               }
//*********************************************

            }

         }
         // Disconnect the path from the calbus
         StopSelfTestWaveform(slot);
         qtmu->DisconnectPath(slot, channel);
         qtmu->WaituSec(QTMU_RELAY_DELAY);
      }
   }


//  for (path = IndirectPath; path <= BufferedPath_100V; path++) {
   for (path = IndirectPath; path <= IndirectPath; path++) {
      for (filter = Filter100KHz; filter <= Filter10MHz; filter++) {
         // Loop for all signal inputs
         for (channel = QTMU_SIGNAL1_A;
              channel <= QTMU_SIGNAL_INPUTS_PER_BOARD; channel++) {

            // Test only those that passed the connectivity test
            if (FilteredPathConnectivity[channel][path][filter]
                || ForceAll) {
               sprintf(msg, "%s (%s path, %s)",
                       qtmu_channel_names[channel], qtmu_path_names[path],
                       qtmu_filter_names[filter]);

               // Connect path to calbus
               switch (path) {
               case IndirectPath:
                  qtmu->ConnectDirectPath(slot, channel, filter,
                                          QTMU_MIN_DIRECT_PATH_VOLTAGE,
                                          QTMU_MAX_DIRECT_PATH_VOLTAGE);
                  break;
               case BufferedPath_25V:
                  qtmu->ConnectBufferedPath(slot, channel, filter,
                                            QTMU_MIN_BUFFERED_PATH_25V_VOLTAGE,
                                            QTMU_MAX_BUFFERED_PATH_25V_VOLTAGE);
                  break;
               case BufferedPath_100V:
               default:
                  qtmu->ConnectBufferedPath(slot, channel, filter,
                                            QTMU_MIN_BUFFERED_PATH_100V_VOLTAGE,
                                            QTMU_MAX_BUFFERED_PATH_100V_VOLTAGE);
                  break;
               }

               qtmu->ConnectCalBusPath(slot, channel);
               qtmu->WaituSec(2 * QTMU_RELAY_DELAY);
               // Set signal levels
               qtmu->SetVol(slot, channel, QTMU_CHECKER_RISE_TIME_VOL);
               qtmu->SetVolHyst(slot, channel, QTMU_CHECKER_VOL_HYST);
               qtmu->SetVoh(slot, channel, QTMU_CHECKER_RISE_TIME_VOH);
               qtmu->SetVohHyst(slot, channel, QTMU_CHECKER_VOH_HYST);

               qtmu->SetRiseMode(slot, channel, &RiseParameters);
               // Test every arming mode we want
               for (ArmingMode = 0;
                    ArmingMode < QTMU_CHECKER_RISE_TIME_ARMING_MODES;
                    ArmingMode++) {
                  BOOL pass = TRUE;
                  for (i = 0; i < QTMU_CHECKER_RISE_TIME_SAMPLES; i++)
                     rise_time[i] = 0.0;
                  sprintf(rise_msg, "Rise time (%s)", arm_msg[ArmingMode]);

                  qtmu->SetArmMode(slot, channel,
                                   &ArmParameters[ArmingMode]);
                  // Start the measurement
                  qtmu->Start(slot, channel);
                  qtmu->WaituSec(QTMU_RELAY_DELAY);
                  // and now start the self-test waveform
                  StartSelfTestWaveform(slot,
                                        QTMU_CHECKER_SELF_TEST_PERIOD);
                  // Wait a while to make sure the measurement has completed
                  qtmu->
                      WaituSec(int
                               ((QTMU_CHECKER_SELF_TEST_PERIOD * 1.0E6) *
                                QTMU_CHECKER_RISE_TIME_SAMPLES * 25));

                  // Make sure the measurement has completed
                  qtmu->MeasurementStatus(slot, channel, &done);
                  pass &= (done ? TRUE : FALSE);

                  if (done) {
                     // Read the measured value and the number of measurements obtained
                     qtmu->ReadMeasurements(slot, channel,
                                            &num_measurements,
                                            &event_count, &measured_value);

                     // Test the results if we got the expected number of measurements
                     if (num_measurements ==
                         QTMU_CHECKER_RISE_TIME_SAMPLES) {
                        for (i = 0; i < num_measurements; i++) {
                           rise_time[i] = measured_value[i];
                        }
                     }

                     if (measured_value) {
                        delete[]measured_value;
                        measured_value = NULL;
                     }

                     if (event_count) {
                        delete[]event_count;
                        event_count = NULL;
                     }
                  }
                  for (i = 0; i < QTMU_CHECKER_RISE_TIME_SAMPLES; i++) {
                     pass &=
                         tester->DLog(QTMU_CHECKER_RISE_TIME_TEST_NUMBER +
                                      (path * 1000) + (channel * 100) +
                                      ((filter + 1) * 10) +
                                      (ArmingMode *
                                       QTMU_CHECKER_RISE_TIME_ARMING_MODES)
                                      + (i + 1), rise_msg, rise_time[i],
                                      FilteredMinRiseTime[path -
                                                          1][filter],
                                      FilteredMaxRiseTime[path -
                                                          1][filter], U_ns,
                                      msg, slot, channel);

                     all_pass &= pass;


//*********************************************
//THIS SECTION IS FOR TROUBLE SHOOTING
//option (1) ^ Pass (1) = 0
//option (0) ^ Pass (0) = 0
//Debug = by default = False
                     BOOL filter100khz = TRUE;
                     BOOL filter1mhz = TRUE;
                     BOOL filter10mhz = TRUE;
                     BOOL filter100 = TRUE;
                     BOOL filter1 = TRUE;
                     BOOL filter10 = TRUE;
                     BOOL filter_option = TRUE;
                     BOOL indirect_path = TRUE;
                     debug = tester->GetParmBool("DEBUG_LOOP");
                     option = tester->GetParmBool("TEST_OPTION");
                     filter100khz = tester->GetParmBool("100KHZ");
                     filter100 = (filter100khz
                                  && (filter == Filter100KHz));
                     filter1mhz = tester->GetParmBool("1MHZ");
                     filter1 = (filter1mhz && (filter == Filter1MHz));
                     filter10mhz = tester->GetParmBool("10MHZ");
                     filter10 = (filter10mhz && (filter == Filter10MHz));
                     filter_option = (filter100 || filter1 || filter10);
                     indirect_path = tester->GetParmBool("IN_DIRECT_PATH");
                     option_loop = option ^ pass;
                     if (!option_loop) {
                        while (debug && filter_option && indirect_path) {
                           qtmu->SetArmMode(slot, channel,
                                            &ArmParameters[ArmingMode]);
                           qtmu->Start(slot, channel);
                           StartSelfTestWaveform(slot,
                                                 QTMU_CHECKER_SELF_TEST_PERIOD);
                        }
                     }
//*********************************************                 

                  }
               }
               // Disconnect the path from the calbus
               StopSelfTestWaveform(slot);
               qtmu->DisconnectPath(slot, channel);
               qtmu->WaituSec(QTMU_RELAY_DELAY);
            }
         }
      }
   }

//
//   for (path = BufferedPath_25V; path <= BufferedPath_25V; path++) {
//  for (filter = Filter100KHz; filter <= Filter10MHz; filter++) {
//      path = BufferedPath_25V;
//        // Loop for all signal inputs
//      for (channel = QTMU_SIGNAL1_A; channel <=  QTMU_SIGNAL_INPUTS_PER_BOARD; channel++) {
//        // Test only those that passed the connectivity test
//        if (FilteredPathConnectivity[channel][path][filter] || ForceAll) {
//          sprintf(msg, "%s (%s path, %s)", qtmu_channel_names[channel], qtmu_path_names[path], qtmu_filter_names[filter]);
//
//          // Connect path to calbus
//          switch (path) {
//          case IndirectPath:
//            qtmu->ConnectDirectPath(slot, channel, filter, QTMU_MIN_DIRECT_PATH_VOLTAGE, QTMU_MAX_DIRECT_PATH_VOLTAGE);
//            break;
//          case BufferedPath_25V:
//            qtmu->ConnectBufferedPath(slot, channel, filter, QTMU_MIN_BUFFERED_PATH_25V_VOLTAGE, QTMU_MAX_BUFFERED_PATH_25V_VOLTAGE);
//            break;
//          case BufferedPath_100V:
//          ddefault:
//            qtmu->ConnectBufferedPath(slot, channel, filter, QTMU_MIN_BUFFERED_PATH_100V_VOLTAGE, QTMU_MAX_BUFFERED_PATH_100V_VOLTAGE);
//            break;
//          }
//
//          qtmu->ConnectCalBusPath(slot, channel);
//                qtmu->SetCalpot(slot, channel, wiperA, 169); 
//                qtmu->WaituSec(2*QTMU_RELAY_DELAY);
//          // Set signal levels
//                qtmu->SetVol     (slot, channel, 2.5);
//          qtmu->SetVolHyst (slot, channel, QTMU_CHECKER_VOL_HYST);
//          qtmu->SetVoh     (slot, channel, 12.5);
//          qtmu->SetVohHyst (slot, channel, QTMU_CHECKER_VOH_HYST);            
//          // Set the measurement mode
//          qtmu->SetRiseMode(slot, channel, &RiseParameters);
//
//          // Test every arming mode we want
//          for (ArmingMode = 0; ArmingMode < QTMU_CHECKER_RISE_TIME_ARMING_MODES; ArmingMode++) {
//                      BOOL pass = TRUE;
//            for (i = 0; i < QTMU_CHECKER_RISE_TIME_SAMPLES; i++)
//              rise_time[i] = 0.0;
//            sprintf(rise_msg, "Rise time (%s)", arm_msg[ArmingMode]);
//
//            qtmu->SetArmMode (slot, channel, &ArmParameters[ArmingMode]);
//              
//            // Start the measurement
//            qtmu->Start(slot, channel);
//            // and now start the self-test waveform
//            StartSelfTestWaveformHighVolt(slot, QTMU_CHECKER_SELF_TEST_PERIOD);
//                      
//            // Wait a while to make sure the measurement has completed
//            qtmu->WaituSec(int((QTMU_CHECKER_SELF_TEST_PERIOD*1.0E6)*QTMU_CHECKER_RISE_TIME_SAMPLES*25));
//            
//            // Make sure the measurement has completed
//            qtmu->MeasurementStatus(slot, channel, &done);
//        //    pass &= (done ? TRUE : FALSE); 
//
//            if (done) {
//              // Read the measured value and the number of measurements obtained
//              qtmu->ReadMeasurements(slot, channel, &num_measurements, &event_count, &measured_value);
//
//              // Test the results if we got the expected number of measurements
//              if (num_measurements == QTMU_CHECKER_RISE_TIME_SAMPLES) {               
//                for (i = 0;  i < num_measurements; i++) {
//                  rise_time[i] = measured_value[i];
//                }
//              }
//
   /*   if (measured_value) {
      delete[] measured_value;
      measured_value = NULL;
      }

      if(event_count) {
      delete[] event_count;
      event_count = NULL;
      } */
//            }
//            for (i = 0; i < QTMU_CHECKER_RISE_TIME_SAMPLES; i++) {
//              pass &= tester->DLog(QTMU_CHECKER_RISE_TIME_TEST_NUMBER+(path*1000)+(channel*100)+((filter+1)*10)+(ArmingMode*QTMU_CHECKER_RISE_TIME_ARMING_MODES)+(i+1),
//                                   rise_msg, rise_time[i], FilteredMinRiseTime[path-1][filter], FilteredMaxRiseTime[path-1][filter], U_ns, msg, slot,channel);
//            
//      
//all_pass &=pass;                                           
//
////*********************************************
////THIS SECTION IS FOR TROUBLE SHOOTING
////option (1) ^ Pass (1) = 0
////option (0) ^ Pass (0) = 0
////Debug = by default = False
//BOOL filter100khz  = TRUE;
//BOOL filter1mhz    = TRUE;
//BOOL filter10mhz   = TRUE;
//BOOL filter100     = TRUE;
//BOOL filter1       = TRUE;
//BOOL filter10      = TRUE;
//BOOL filter_option = TRUE;
//debug = tester->GetParmBool("DEBUG_LOOP"); 
//option = tester->GetParmBool("TEST_OPTION");
//filter100khz = tester->GetParmBool("100KHZ");
//filter100 = (filter100khz && (filter == Filter100KHz));
//filter1mhz = tester->GetParmBool("1MHZ");
//filter1 = (filter1mhz && (filter == Filter1MHz));
//filter10mhz = tester->GetParmBool("10MHZ");
//filter10 = (filter10mhz && (filter == Filter10MHz));
//filter_option = (filter100 || filter1  || filter10);
//path_25v = tester->GetParmBool("BUFFERED_PATH_25V");
//option_loop = option ^ pass;
//if (!option_loop)
//{
//              while (debug && filter_option && path_25v)
//              {
//                      qtmu->SetArmMode (slot, channel, &ArmParameters[ArmingMode]);
//                      qtmu->Start(slot, channel);                     
//                      StartSelfTestWaveform(slot, QTMU_CHECKER_SELF_TEST_PERIOD);
//              }
//}  
//
////*********************************************                       
//                                      
//                      }
//          }
//          // Disconnect the path from the calbus
//          StopSelfTestWaveform(slot);
//                qtmu->SetCalpot(slot, channel, wiperA, 0); 
//                qtmu->DisconnectPath(slot, channel);
//                qtmu->WaituSec(QTMU_RELAY_DELAY);
//        }
//      }
//    }
// }
//
//
//
//
//for (path = BufferedPath_100V; path <= BufferedPath_100V; path++) {
//  for (filter = Filter100KHz; filter <= Filter10MHz; filter++) {
//      path = BufferedPath_100V;
//        // Loop for all signal inputs
//      for (channel = QTMU_SIGNAL1_A; channel <=  QTMU_SIGNAL_INPUTS_PER_BOARD; channel++) {
//        // Test only those that passed the connectivity test
//        if (FilteredPathConnectivity[channel][path][filter] || ForceAll) {
//          sprintf(msg, "%s (%s path, %s)", qtmu_channel_names[channel], qtmu_path_names[path], qtmu_filter_names[filter]);
//
//          // Connect path to calbus
//          switch (path) {
//          case IndirectPath:
//            qtmu->ConnectDirectPath(slot, channel, filter, QTMU_MIN_DIRECT_PATH_VOLTAGE, QTMU_MAX_DIRECT_PATH_VOLTAGE);
//            break;
//          case BufferedPath_25V:
//            qtmu->ConnectBufferedPath(slot, channel, filter, QTMU_MIN_BUFFERED_PATH_25V_VOLTAGE, QTMU_MAX_BUFFERED_PATH_25V_VOLTAGE);
//            break;
//          case BufferedPath_100V:
//          default:
//            qtmu->ConnectBufferedPath(slot, channel, filter, QTMU_MIN_BUFFERED_PATH_100V_VOLTAGE, QTMU_MAX_BUFFERED_PATH_100V_VOLTAGE);
//            break;
//          }
//
//          qtmu->ConnectCalBusPath(slot, channel);
//               qtmu->SetCalpot(slot, channel, wiperB, 173);
//               qtmu->WaituSec(2*QTMU_RELAY_DELAY);
//
//                qtmu->SetVol     (slot, channel, 5.0);
//          qtmu->SetVolHyst (slot, channel, QTMU_CHECKER_VOL_HYST);
//          qtmu->SetVoh     (slot, channel, 10.0);
//          qtmu->SetVohHyst (slot, channel, QTMU_CHECKER_VOH_HYST);
//        
//          // Set the measurement mode
//          qtmu->SetRiseMode(slot, channel, &RiseParameters);
//
//          // Test every arming mode we want
//          for (ArmingMode = 0; ArmingMode < QTMU_CHECKER_RISE_TIME_ARMING_MODES; ArmingMode++) {
//                      BOOL pass = TRUE;
//            for (i = 0; i < QTMU_CHECKER_RISE_TIME_SAMPLES; i++)
//              rise_time[i] = 0.0;
//            sprintf(rise_msg, "Rise time (%s)", arm_msg[ArmingMode]);
//
//            qtmu->SetArmMode (slot, channel, &ArmParameters[ArmingMode]);
//                      
//            // Start the measurement
//            qtmu->Start(slot, channel);
//            // and now start the self-test waveform
//            StartSelfTestWaveformHighVolt(slot, QTMU_CHECKER_SELF_TEST_PERIOD);
//            // Wait a while to make sure the measurement has completed
//            qtmu->WaituSec(int((QTMU_CHECKER_SELF_TEST_PERIOD*1.0E6)*QTMU_CHECKER_RISE_TIME_SAMPLES*25));
//            
//            // Make sure the measurement has completed
//            qtmu->MeasurementStatus(slot, channel, &done);
//            pass &= (done ? TRUE : FALSE); 
//
//            if (done) {
//              // Read the measured value and the number of measurements obtained
//              qtmu->ReadMeasurements(slot, channel, &num_measurements, &event_count, &measured_value);
//
//              // Test the results if we got the expected number of measurements
//              if (num_measurements == QTMU_CHECKER_RISE_TIME_SAMPLES) {               
//                for (i = 0;  i < num_measurements; i++) {
//                  rise_time[i] = measured_value[i];
//                }
//              }
//
   //       if (measured_value) {
   //         delete[] measured_value;
   //measured_value = NULL;
   //           }
   //                             
   // if(event_count) {
   //  delete[] event_count;
   //      event_count = NULL;
   // }
//            }
//            for (i = 0; i < QTMU_CHECKER_RISE_TIME_SAMPLES; i++) {
//              pass &= tester->DLog(QTMU_CHECKER_RISE_TIME_TEST_NUMBER+(path*1000)+(channel*100)+((filter+1)*10)+(ArmingMode*QTMU_CHECKER_RISE_TIME_ARMING_MODES)+(i+1),
//                                   rise_msg, rise_time[i], FilteredMinRiseTime[path-1][filter], FilteredMaxRiseTime[path-1][filter], U_ns, msg, slot,channel);
//            
//              
//all_pass &=pass; 
//
////*********************************************
////THIS SECTION IS FOR TROUBLE SHOOTING
////option (1) ^ Pass (1) = 0
////option (0) ^ Pass (0) = 0
////Debug = by default = False
//BOOL filter100khz  = TRUE;
//BOOL filter1mhz    = TRUE;
//BOOL filter10mhz   = TRUE;
//BOOL filter100     = TRUE;
//BOOL filter1       = TRUE;
//BOOL filter10      = TRUE;
//BOOL filter_option = TRUE;
//debug = tester->GetParmBool("DEBUG_LOOP"); 
//option = tester->GetParmBool("TEST_OPTION");
//filter100khz = tester->GetParmBool("100KHZ");
//filter100 = (filter100khz && (filter == Filter100KHz));
//filter1mhz = tester->GetParmBool("1MHZ");
//filter1 = (filter1mhz && (filter == Filter1MHz));
//filter10mhz = tester->GetParmBool("10MHZ");
//filter10 = (filter10mhz && (filter == Filter10MHz));
//filter_option = (filter100 || filter1  || filter10);
//path_100v = tester->GetParmBool("BUFFERED_PATH_100V");
//option_loop = option ^ pass;
//if (!option_loop)
//{
//              while (debug && filter_option && path_100v)
//              {
//                      qtmu->SetArmMode (slot, channel, &ArmParameters[ArmingMode]);
//                      qtmu->Start(slot, channel);                     
//                      StartSelfTestWaveform(slot, QTMU_CHECKER_SELF_TEST_PERIOD);
//              }
//}  
//
////*********************************************               
//                                      
//                      }
//          }
//          // Disconnect the path from the calbus
//          StopSelfTestWaveform(slot);
//                qtmu->SetCalpot(slot, channel, wiperB, 0);
//                qtmu->DisconnectPath(slot, channel);   
//                qtmu->WaituSec(QTMU_RELAY_DELAY);
//        }
//      }
//    }
// }
//

   delete[]rise_time;

   // log result
   const char *testName =
       QTMU_CHECKER_RISE_TIME_TEST_NAME " (TED->Stop & Start ACAMs)";
   if (!all_pass) {
      tester->DLogFailMessage(slot, 0, AUTONUM, testName, "FAILED");
   } else {
      tester->DLogTestMessage(0, "Slot %d - %s PASSED", slot, testName);
   }

   return all_pass ? true : false;
}

//---------------------------------------------------------------------------------------------------------------------
//QtmuFallTimeTest
//---------------------------------------------------------------------------------------------------------------------
bool QtmuFallTimeTest(UINT slot)
{
   QtmuFallParameters FallParameters;
   QtmuArmParameters ArmParameters;
   unsigned int channel;
   unsigned int num_measurements;
//  unsigned int ArmingMode;
   double *measured_value;
   unsigned long *event_count = NULL;
   double fall_time;
   char msg[512];
   bool done;
   BOOL all_pass = TRUE;
   BOOL debug = TRUE;
   BOOL option = TRUE;
   BOOL option_loop = TRUE;


   // initial dlog
   tester->DLog(QTMU_CHECKER_FALL_TIME_TEST_NUMBER,
                QTMU_CHECKER_FALL_TIME_TEST_NAME, TRUE, TRUE, TRUE, U_BOOL,
                "", slot, 0);

   // Set measurement parameters
   FallParameters.Samples = 1;

   // Set the arming mode parameters that we want to test
   // CPU trigger
   ArmParameters.ArmingMode = ArmImmediate;
   ArmParameters.TimeDelay = 0.0;
   ArmParameters.EventDelay = 0;

   QtmuForceAllTests();
   // Loop for all signal inputs
   for (channel = QTMU_SIGNAL1_A; channel <= QTMU_SIGNAL_INPUTS_PER_BOARD;
        channel++) {
      // Test only those that passed the connectivity test
      if (DirectPathConnectivity[channel] || ForceAll) {
         sprintf(msg, "%s (Direct path)", qtmu_channel_names[channel]);
         BOOL pass = TRUE;
         // Connect path to calbus
         qtmu->ConnectDirectPath(slot, channel, FilterNotSpecified,
                                 QTMU_MIN_DIRECT_PATH_VOLTAGE,
                                 QTMU_MAX_DIRECT_PATH_VOLTAGE);
         qtmu->ConnectCalBusPath(slot, channel);
         qtmu->WaituSec(2 * QTMU_RELAY_DELAY);

         qtmu->SetVol(slot, channel, QTMU_CHECKER_FALL_TIME_VOL);
         qtmu->SetVolHyst(slot, channel, QTMU_CHECKER_VOL_HYST);
         qtmu->SetVoh(slot, channel, QTMU_CHECKER_FALL_TIME_VOH);
         qtmu->SetVohHyst(slot, channel, QTMU_CHECKER_VOH_HYST);

         // Set the measurement mode
         qtmu->SetFallMode(slot, channel, &FallParameters);
         // Test every arming mode we want
         qtmu->SetArmMode(slot, channel, &ArmParameters);
         // Start the measurement
         qtmu->Start(slot, channel);
         // and now start the self-test waveform
         StartSelfTestWaveform(slot, QTMU_CHECKER_SELF_TEST_PERIOD);
         // Wait a while to make sure the measurement has completed
         qtmu->WaituSec(int (QTMU_CHECKER_SELF_TEST_PERIOD * 1.0E6) * 25);

         // Make sure the measurement has completed
         qtmu->MeasurementStatus(slot, channel, &done);

         fall_time = 0.0;

         if (done) {
            // Read the measured value and the number of measurements obtained
            qtmu->ReadMeasurements(slot, channel, &num_measurements,
                                   &event_count, &measured_value);

            // Test the results if we got the expected number of measurements
            if (num_measurements) {
               if (num_measurements == 1) {
                  fall_time = *measured_value;
               }
            }
            if (measured_value) {
               delete[]measured_value;
               measured_value = NULL;
            }

            if (event_count) {
               delete[]event_count;
               event_count = NULL;
            }
         }

         pass &=
             tester->DLog(QTMU_CHECKER_FALL_TIME_TEST_NUMBER +
                          (channel * 100), "Fall time (CPU Arm)",
                          fall_time, QTMU_CHECKER_MIN_FALL_TIME,
                          QTMU_CHECKER_MAX_FALL_TIME, U_ns, msg, slot,
                          channel);


         all_pass &= pass;
//*********************************************
//THIS SECTION IS FOR TROUBLE SHOOTING
//option (1) ^ Pass (1) = 0
//option (0) ^ Pass (0) = 0
//Debug = by default = False

         debug = tester->GetParmBool("DEBUG_LOOP");
         option = tester->GetParmBool("TEST_OPTION");
         option_loop = option ^ pass;
         if (!option_loop) {
            while (debug) {
               qtmu->SetArmMode(slot, channel, &ArmParameters);
               qtmu->Start(slot, channel);
               StartSelfTestWaveform(slot, QTMU_CHECKER_SELF_TEST_PERIOD);
            }
         }
//*********************************************                   

         StopSelfTestWaveform(slot);
         // Disconnect the path from the calbus
         qtmu->DisconnectPath(slot, channel);
         qtmu->WaituSec(QTMU_RELAY_DELAY);
      }
   }

   // log result
   const char *testName =
       QTMU_CHECKER_FALL_TIME_TEST_NAME " (TED->Stop & Start ACAMs)";
   if (!all_pass) {
      tester->DLogFailMessage(slot, 0, AUTONUM, testName, "FAILED");
   } else {
      tester->DLogTestMessage(0, "Slot %d - %s PASSED", slot, testName);
   }

   return all_pass ? true : false;

}

//---------------------------------------------------------------------------------------------------------------------
// QtmuPulseWidthTest
//---------------------------------------------------------------------------------------------------------------------
bool QtmuPulseWidthTest(UINT slot)
{
   QtmuPulseWidthParameters
       PulseWidthParameters[QTMU_CHECKER_PULSE_WIDTH_MEASUREMENT_MODES];
   QtmuArmParameters ArmParameters;
   unsigned int channel;
   unsigned int num_measurements;
   unsigned int MeasurementMode;
//  unsigned int ArmingMode;
   double pulse_width;
   double pw_min;
   double pw_max;
   double *measured_value;
   unsigned long *event_count = NULL;
   char msg[512];
   char *meas_msg[QTMU_CHECKER_PULSE_WIDTH_MEASUREMENT_MODES] =
       { "Pos VOH-VOH", "Pos VOL-VOL", "Pos VOL-VOH", "Neg VOH-VOH",
"Neg VOH-VOL", "Neg VOL-VOL" };
   char test_description[128];
   bool done;
   BOOL all_pass = TRUE;
   BOOL debug = TRUE;
   BOOL option = TRUE;
   BOOL option_loop = TRUE;

   // initial dlog
   tester->DLog(QTMU_CHECKER_PULSE_WIDTH_TEST_NUMBER,
                QTMU_CHECKER_PULSE_WIDTH_TEST_NAME, TRUE, TRUE, TRUE,
                U_BOOL, "", slot, 0);

   // Set measurement parameters
   // Rising edge - VOH to VOH
   PulseWidthParameters[0].StartEdge = RisingEdge;
   PulseWidthParameters[0].StartThreshold = Voh;
   PulseWidthParameters[0].StopThreshold = Voh;
   PulseWidthParameters[0].Samples = 1;
   // Rising edge - VOL to VOL
   PulseWidthParameters[1].StartEdge = RisingEdge;
   PulseWidthParameters[1].StartThreshold = Vol;
   PulseWidthParameters[1].StopThreshold = Vol;
   PulseWidthParameters[1].Samples = 1;
   // Rising edge - VOL to VOH
   PulseWidthParameters[2].StartEdge = RisingEdge;
   PulseWidthParameters[2].StartThreshold = Vol;
   PulseWidthParameters[2].StopThreshold = Voh;
   PulseWidthParameters[2].Samples = 1;
   // Falling edge - VOH to VOH
   PulseWidthParameters[3].StartEdge = FallingEdge;
   PulseWidthParameters[3].StartThreshold = Voh;
   PulseWidthParameters[3].StopThreshold = Voh;
   PulseWidthParameters[3].Samples = 1;
   // Falling edge - VOH to VOL
   PulseWidthParameters[4].StartEdge = FallingEdge;
   PulseWidthParameters[4].StartThreshold = Voh;
   PulseWidthParameters[4].StopThreshold = Vol;
   PulseWidthParameters[4].Samples = 1;
   // Falling edge - VOL to VOL
   PulseWidthParameters[5].StartEdge = FallingEdge;
   PulseWidthParameters[5].StartThreshold = Vol;
   PulseWidthParameters[5].StopThreshold = Vol;
   PulseWidthParameters[5].Samples = 1;

   // We don't do these below because they give negative time... 
   // (difficult to deal in terms of getting limits in place the "right way")
   // Rising edge  - VOH to VOL
   // Falling edge - VOL to VOH

   // Set the arming mode parameters that we want to test
   // We don't do CPU trigger because it will give negative time
   // Self arm on VOH
   ArmParameters.ArmingMode = ArmSelf;
//  ArmParameters.ArmingParameters.ArmSelfParameters.ArmingThreshold = Voh;
   ArmParameters.TimeDelay = 0.0;
   ArmParameters.EventDelay = 0;

   QtmuForceAllTests();
   // Loop for all signal inputs
   for (channel = QTMU_SIGNAL1_A; channel <= QTMU_SIGNAL_INPUTS_PER_BOARD;
        channel++) {
      // Test only those that passed the connectivity test
      if (DirectPathConnectivity[channel] || ForceAll) {
         sprintf(msg, "%s (Direct path, ArmSelf)",
                 qtmu_channel_names[channel]);

         // Connect path to calbus
         qtmu->ConnectDirectPath(slot, channel, FilterNotSpecified,
                                 QTMU_MIN_DIRECT_PATH_VOLTAGE,
                                 QTMU_MAX_DIRECT_PATH_VOLTAGE);
         qtmu->ConnectCalBusPath(slot, channel);
         qtmu->WaituSec(2 * QTMU_RELAY_DELAY);
         // Set signal levels
         qtmu->SetVol(slot, channel, QTMU_CHECKER_PULSE_WIDTH_VOL);
         qtmu->SetVolHyst(slot, channel, QTMU_CHECKER_VOL_HYST);
         qtmu->SetVoh(slot, channel, QTMU_CHECKER_PULSE_WIDTH_VOH);
         qtmu->SetVohHyst(slot, channel, QTMU_CHECKER_VOH_HYST);

         for (MeasurementMode = 0;
              MeasurementMode < QTMU_CHECKER_PULSE_WIDTH_MEASUREMENT_MODES;
              MeasurementMode++) {
            BOOL pass = TRUE;
            // Set the measurement mode
            qtmu->SetPulseWidthMode(slot, channel,
                                    &PulseWidthParameters
                                    [MeasurementMode]);
            if (MeasurementMode < 3)
               ArmParameters.ArmingParameters.ArmSelfParameters.
                   ArmingEdge = FallingEdge;
            else
               ArmParameters.ArmingParameters.ArmSelfParameters.
                   ArmingEdge = RisingEdge;

            qtmu->SetArmMode(slot, channel, &ArmParameters);

            // Start the measurement
            qtmu->Start(slot, channel);
            // and now start the self-test waveform
            StartSelfTestWaveform(slot, QTMU_CHECKER_SELF_TEST_PERIOD,
                                  QTMU_CHECKER_SELF_TEST_PERIOD / 3.0);
            // Wait a while to make sure the measurement has completed
            qtmu->WaituSec(int (QTMU_CHECKER_SELF_TEST_PERIOD * 1.0E6) *
                           25);

            // Make sure the measurement has completed
            qtmu->MeasurementStatus(slot, channel, &done);

            pulse_width = 0.0;

            if (done) {
               // Read the measured value and the number of measurements obtained
               qtmu->ReadMeasurements(slot, channel, &num_measurements,
                                      &event_count, &measured_value);

               // Test the results if we got the expected number of measurements
               if (num_measurements) {
                  if (num_measurements == 1) {
                     pulse_width = *measured_value;
                  }
               }
               if (measured_value) {
                  delete[]measured_value;
                  measured_value = NULL;
               }

               if (event_count) {
                  delete[]event_count;
                  event_count = NULL;
               }
            }

            sprintf(test_description, "Pulse width %s ",
                    meas_msg[MeasurementMode]);
            if (PulseWidthParameters[MeasurementMode].StartEdge ==
                RisingEdge) {
               pw_min = QTMU_CHECKER_MIN_POSITIVE_PULSE_WIDTH;
               pw_max = QTMU_CHECKER_MAX_POSITIVE_PULSE_WIDTH;
            } else {
               pw_min = QTMU_CHECKER_MIN_NEGATIVE_PULSE_WIDTH;
               pw_max = QTMU_CHECKER_MAX_NEGATIVE_PULSE_WIDTH;
            }
            pass &=
                tester->DLog(QTMU_CHECKER_PULSE_WIDTH_TEST_NUMBER +
                             (channel * 100) + (MeasurementMode + 1),
                             test_description, pulse_width, pw_min, pw_max,
                             U_us, msg, slot, channel);

            all_pass &= pass;
//*********************************************
//THIS SECTION IS FOR TROUBLE SHOOTING
//option (1) ^ Pass (1) = 0
//option (0) ^ Pass (0) = 0
//Debug = by default = False

            debug = tester->GetParmBool("DEBUG_LOOP");
            option = tester->GetParmBool("TEST_OPTION");
            option_loop = option ^ pass;
            if (!option_loop) {
               while (debug) {
                  qtmu->SetArmMode(slot, channel, &ArmParameters);
                  qtmu->Start(slot, channel);
                  StartSelfTestWaveform(slot,
                                        QTMU_CHECKER_SELF_TEST_PERIOD,
                                        QTMU_CHECKER_SELF_TEST_PERIOD /
                                        3.0);
               }
            }
//********************************************* 


         }
         StopSelfTestWaveform(slot);
         // Disconnect the path from the calbus
         qtmu->DisconnectPath(slot, channel);
         qtmu->WaituSec(QTMU_RELAY_DELAY);
      }
   }

   // log result
   const char *testName =
       QTMU_CHECKER_PULSE_WIDTH_TEST_NAME " (TED->Stop & Start ACAMs)";
   if (!all_pass) {
      tester->DLogFailMessage(slot, 0, AUTONUM, testName, "FAILED");
   } else {
      tester->DLogTestMessage(0, "Slot %d - %s PASSED", slot, testName);
   }

   return all_pass ? true : false;
}

//---------------------------------------------------------------------------------------------------------------------
// QtmuDelayTest
//---------------------------------------------------------------------------------------------------------------------
bool QtmuDelayTest(UINT slot)
{
   QtmuDelayParameters
       DelayParameters[QTMU_CHECKER_DELAY_MEASUREMENT_MODES];
   QtmuArmParameters ArmParameters;
   unsigned int channel;
   unsigned int ReferenceChannel;
   unsigned int num_measurements;
   unsigned int MeasurementMode;
//  unsigned int ArmingMode;
   double delay;
   double delay_min;
   double delay_max;
   double *measured_value;
   unsigned long *event_count = NULL;
   char msg[512];
   char *meas_msg[QTMU_CHECKER_DELAY_MEASUREMENT_MODES] =
       { "Rise-Fall VOH-VOH", "Rise-Fall VOH-VOL", "Rise-Fall VOL-VOH",
"Rise-Fall VOL-VOL",
      "Fall-Rise VOH-VOH", "Fall-Rise VOH-VOL", "Fall-Rise VOL-VOH",
          "Fall-Rise VOL-VOL"
   };
   char test_description[128];
   bool done;
   BOOL all_pass = TRUE;
   BOOL debug = TRUE;
   BOOL option = TRUE;
   BOOL option_loop = TRUE;


   // initial dlog
   tester->DLog(QTMU_CHECKER_DELAY_TEST_NUMBER,
                QTMU_CHECKER_DELAY_TEST_NAME, TRUE, TRUE, TRUE, U_BOOL, "",
                slot, 0);

   // Set arm parameters
   ArmParameters.ArmingMode = ArmSelf;
   // ArmParameters.ArmingMode =ArmImmediate;
   //ArmParameters.ArmingParameters.ArmSelfParameters.ArmingThreshold = Vol;

   ArmParameters.TimeDelay = 0.0;
   ArmParameters.EventDelay = 0;

   // Set measurement parameters
   // Rising edge to Rising Edge - VOH to VOH
   DelayParameters[0].StartEdge = RisingEdge;
   DelayParameters[0].StartThreshold = Voh;
   DelayParameters[0].StopEdge = FallingEdge;
   DelayParameters[0].StopThreshold = Voh;
   DelayParameters[0].Samples = 1;
   // Rising edge to Rising Edge - VOH to VOL
   DelayParameters[1].StartEdge = RisingEdge;
   DelayParameters[1].StartThreshold = Voh;
   DelayParameters[1].StopEdge = FallingEdge;
   DelayParameters[1].StopThreshold = Vol;
   DelayParameters[1].Samples = 1;
   // Rising edge to Rising Edge - VOL to VOH
   DelayParameters[2].StartEdge = RisingEdge;
   DelayParameters[2].StartThreshold = Vol;
   DelayParameters[2].StopEdge = FallingEdge;
   DelayParameters[2].StopThreshold = Voh;
   DelayParameters[2].Samples = 1;
   // Rising edge to Rising Edge - VOL to VOL
   DelayParameters[3].StartEdge = RisingEdge;
   DelayParameters[3].StartThreshold = Vol;
   DelayParameters[3].StopEdge = FallingEdge;
   DelayParameters[3].StopThreshold = Vol;
   DelayParameters[3].Samples = 1;
   // Falling edge to Falling Edge - VOH to VOH
   DelayParameters[4].StartEdge = FallingEdge;
   DelayParameters[4].StartThreshold = Voh;
   DelayParameters[4].StopEdge = RisingEdge;
   DelayParameters[4].StopThreshold = Voh;
   DelayParameters[4].Samples = 1;
   // Falling edge to Falling Edge - VOH to VOL
   DelayParameters[5].StartEdge = FallingEdge;
   DelayParameters[5].StartThreshold = Voh;
   DelayParameters[5].StopEdge = RisingEdge;
   DelayParameters[5].StopThreshold = Vol;
   DelayParameters[5].Samples = 1;
   // Falling edge to Falling Edge - VOL to VOH
   DelayParameters[6].StartEdge = FallingEdge;
   DelayParameters[6].StartThreshold = Vol;
   DelayParameters[6].StopEdge = RisingEdge;
   DelayParameters[6].StopThreshold = Voh;
   DelayParameters[6].Samples = 1;
   // Falling edge to Falling Edge - VOL to VOL
   DelayParameters[7].StartEdge = FallingEdge;
   DelayParameters[7].StartThreshold = Vol;
   DelayParameters[7].StopEdge = RisingEdge;
   DelayParameters[7].StopThreshold = Vol;
   DelayParameters[7].Samples = 1;


   QtmuForceAllTests();
   // Loop for all signal inputs
   for (channel = QTMU_SIGNAL1_A; channel <= QTMU_SIGNAL_INPUTS_PER_BOARD;
        channel++) {
      // Test only those that passed the connectivity test
      if (DirectPathConnectivity[channel] || ForceAll) {
         sprintf(msg, "%s (Direct path, ArmSelf)",
                 qtmu_channel_names[channel]);

         // Connect path to calbus
         qtmu->ConnectDirectPath(slot, channel, FilterNotSpecified,
                                 QTMU_MIN_DIRECT_PATH_VOLTAGE,
                                 QTMU_MAX_DIRECT_PATH_VOLTAGE);

         if (channel % 2)
            ReferenceChannel = channel + 1;
         else
            ReferenceChannel = channel - 1;
         qtmu->ConnectDirectPath(slot, ReferenceChannel,
                                 FilterNotSpecified,
                                 QTMU_MIN_DIRECT_PATH_VOLTAGE,
                                 QTMU_MAX_DIRECT_PATH_VOLTAGE);

         qtmu->ConnectCalBusPath(slot, channel);
         qtmu->ConnectCalBusPath(slot, ReferenceChannel);
         qtmu->WaituSec(2 * QTMU_RELAY_DELAY);
         // Set signal levels
         qtmu->SetVol(slot, channel, QTMU_CHECKER_DELAY_VOL);
         qtmu->SetVolHyst(slot, channel, QTMU_CHECKER_VOL_HYST);
         qtmu->SetVoh(slot, channel, QTMU_CHECKER_DELAY_VOH);
         qtmu->SetVohHyst(slot, channel, QTMU_CHECKER_VOH_HYST);
         qtmu->SetVol(slot, ReferenceChannel, QTMU_CHECKER_DELAY_VOL);
         qtmu->SetVolHyst(slot, ReferenceChannel, QTMU_CHECKER_VOL_HYST);
         qtmu->SetVoh(slot, ReferenceChannel, QTMU_CHECKER_DELAY_VOH);
         qtmu->SetVohHyst(slot, ReferenceChannel, QTMU_CHECKER_VOH_HYST);

         for (MeasurementMode = 0;
              MeasurementMode < QTMU_CHECKER_DELAY_MEASUREMENT_MODES;
              MeasurementMode++) {
            BOOL pass = TRUE;
            // Set the measurement mode


            DelayParameters[MeasurementMode].ReferenceChannel =
                ReferenceChannel;

            qtmu->SetDelayMode(slot, channel,
                               &DelayParameters[MeasurementMode]);

            if (MeasurementMode < 4)
               ArmParameters.ArmingParameters.ArmSelfParameters.
                   ArmingEdge = FallingEdge;
            else
               ArmParameters.ArmingParameters.ArmSelfParameters.
                   ArmingEdge = RisingEdge;

            qtmu->SetArmMode(slot, channel, &ArmParameters);

            // Start the measurement
            qtmu->Start(slot, channel);
            // and now start the self-test waveform
            StartSelfTestWaveform(slot, QTMU_CHECKER_SELF_TEST_PERIOD,
                                  QTMU_CHECKER_SELF_TEST_PERIOD / 3.0);
            // Wait a while to make sure the measurement has completed

            qtmu->WaituSec(int (QTMU_CHECKER_SELF_TEST_PERIOD * 1.0E6) *
                           25);

            // Make sure the measurement has completed
            qtmu->MeasurementStatus(slot, channel, &done);

            delay = 0.0;

            if (done) {
               // Read the measured value and the number of measurements obtained
               qtmu->ReadMeasurements(slot, channel, &num_measurements,
                                      &event_count, &measured_value);

               // Test the results if we got the expected number of measurements
               if (num_measurements) {
                  if (num_measurements == 1) {
                     delay = *measured_value;
                  }
               }
               if (measured_value) {
                  delete[]measured_value;
                  measured_value = NULL;
               }

               if (event_count) {
                  delete[]event_count;
                  event_count = NULL;
               }
            }

            sprintf(test_description, "Delay %s ",
                    meas_msg[MeasurementMode]);
            if (DelayParameters[MeasurementMode].StartEdge == RisingEdge) {
               delay_min =
                   ((QTMU_CHECKER_SELF_TEST_PERIOD / 3.0) *
                    (1.0 - QTMU_CHECKER_DELAY_TOLERANCE) - 0.4E-6);
               delay_max =
                   ((QTMU_CHECKER_SELF_TEST_PERIOD / 3.0) *
                    (1.0 + QTMU_CHECKER_DELAY_TOLERANCE) + 0.4E-6);
            } else {
               delay_min =
                   ((2.0 * QTMU_CHECKER_SELF_TEST_PERIOD / 3.0) *
                    (1.0 - QTMU_CHECKER_DELAY_TOLERANCE));
               delay_max =
                   ((2.0 * QTMU_CHECKER_SELF_TEST_PERIOD / 3.0) *
                    (1.0 + QTMU_CHECKER_DELAY_TOLERANCE));
            }
            pass &=
                tester->DLog(QTMU_CHECKER_DELAY_TEST_NUMBER +
                             (channel * 100) + (MeasurementMode + 1),
                             test_description, delay, delay_min, delay_max,
                             U_us, msg, slot, channel);


            all_pass &= pass;
//*********************************************
//THIS SECTION IS FOR TROUBLE SHOOTING
//option (1) ^ Pass (1) = 0
//option (0) ^ Pass (0) = 0
//Debug = by default = False

            debug = tester->GetParmBool("DEBUG_LOOP");
            option = tester->GetParmBool("TEST_OPTION");
            option_loop = option ^ pass;
            if (!option_loop) {
               while (debug) {
                  qtmu->SetArmMode(slot, channel, &ArmParameters);
                  qtmu->Start(slot, channel);
                  StartSelfTestWaveform(slot,
                                        QTMU_CHECKER_SELF_TEST_PERIOD,
                                        QTMU_CHECKER_SELF_TEST_PERIOD /
                                        3.0);
               }
            }
//*********************************************           


         }
         StopSelfTestWaveform(slot);
         // Disconnect the path from the calbus
         qtmu->DisconnectPath(slot, channel);
         qtmu->DisconnectPath(slot, ReferenceChannel);
         qtmu->WaituSec(QTMU_RELAY_DELAY);
      }
   }

   // log result
   const char *testName =
       QTMU_CHECKER_DELAY_TEST_NAME " (TED->Stop & Start ACAMs)";
   if (!all_pass) {
      tester->DLogFailMessage(slot, 0, AUTONUM, testName, "FAILED");
   } else {
      tester->DLogTestMessage(0, "Slot %d - %s PASSED", slot, testName);
   }

   return all_pass ? true : false;
}

//---------------------------------------------------------------------------------------------------------------------
// QtmuFrequencyTest
//---------------------------------------------------------------------------------------------------------------------
bool QtmuFrequencyTest(UINT slot)
{
   QtmuFrequencyParameters
       FrequencyParameters[QTMU_CHECKER_FREQUENCY_MEASUREMENT_MODES];
   QtmuArmParameters ArmParameters;
   unsigned int channel;
   unsigned int num_measurements;
   unsigned int MeasurementMode;
   unsigned long wait_time;
   double frequency;
   double *measured_value;
   unsigned long *event_count = NULL;
   char msg[512];
   char *meas_msg[QTMU_CHECKER_FREQUENCY_MEASUREMENT_MODES] =
       { "Rising  VOH", "Rising  VOL", "Falling VOH", "Falling VOL" };
   char test_description[128];
   bool done;
   BOOL all_pass = TRUE;
   BOOL debug = TRUE;
   BOOL option = TRUE;
   BOOL option_loop = TRUE;

   // initial dlog
   tester->DLog(QTMU_CHECKER_FREQUENCY_TEST_NUMBER,
                QTMU_CHECKER_FREQUENCY_TEST_NAME, TRUE, TRUE, TRUE, U_BOOL,
                "", slot, 0);

   // Set measurement parameters
   // Rising edge, VOH, large number of periods per sample
   FrequencyParameters[0].StartEdge = RisingEdge;
   FrequencyParameters[0].StartThreshold = Voh;
   FrequencyParameters[0].MuxMode = false;
   FrequencyParameters[0].EventsPerSample =
       QTMU_CHECKER_FREQUENCY_EVENTS_PER_SAMPLE;
   FrequencyParameters[0].Samples = 1;
   // Rising edge, VOL, large number of periods per sample
   FrequencyParameters[1].StartEdge = RisingEdge;
   FrequencyParameters[1].StartThreshold = Vol;
   FrequencyParameters[1].MuxMode = false;
   FrequencyParameters[1].EventsPerSample =
       QTMU_CHECKER_FREQUENCY_EVENTS_PER_SAMPLE;
   FrequencyParameters[1].Samples = 1;
   // Falling edge, VOH, large number of periods per sample
   FrequencyParameters[2].StartEdge = FallingEdge;
   FrequencyParameters[2].StartThreshold = Voh;
   FrequencyParameters[2].MuxMode = false;
   FrequencyParameters[2].EventsPerSample =
       QTMU_CHECKER_FREQUENCY_EVENTS_PER_SAMPLE;
   FrequencyParameters[2].Samples = 1;
   // Falling edge, VOL, large number of periods per sample
   FrequencyParameters[3].StartEdge = FallingEdge;
   FrequencyParameters[3].StartThreshold = Vol;
   FrequencyParameters[3].MuxMode = false;
   FrequencyParameters[3].EventsPerSample =
       QTMU_CHECKER_FREQUENCY_EVENTS_PER_SAMPLE;
   FrequencyParameters[3].Samples = 1;

   // Set the arming mode parameters that we want to test
   // CPU Trigger
   ArmParameters.ArmingMode = ArmImmediate;
   ArmParameters.TimeDelay = 0.0;
   ArmParameters.EventDelay = 0;

   QtmuForceAllTests();
   // Loop for all signal inputs
   for (channel = QTMU_SIGNAL1_A; channel <= QTMU_SIGNAL_INPUTS_PER_BOARD;
        channel++) {
      // Test only those that passed the connectivity test
      if (DirectPathConnectivity[channel] || ForceAll) {
         sprintf(msg, "%s (Direct path, CPU Arm)",
                 qtmu_channel_names[channel]);
         // Connect path to calbus
         qtmu->ConnectDirectPath(slot, channel, FilterNotSpecified,
                                 QTMU_MIN_DIRECT_PATH_VOLTAGE,
                                 QTMU_MAX_DIRECT_PATH_VOLTAGE);
         qtmu->ConnectCalBusPath(slot, channel);
         qtmu->WaituSec(2 * QTMU_RELAY_DELAY);
         // Set signal levels
         qtmu->SetVol(slot, channel, QTMU_CHECKER_FREQUENCY_VOL);
         qtmu->SetVolHyst(slot, channel, QTMU_CHECKER_VOL_HYST);
         qtmu->SetVoh(slot, channel, QTMU_CHECKER_FREQUENCY_VOH);
         qtmu->SetVohHyst(slot, channel, QTMU_CHECKER_VOH_HYST);

         qtmu->SetArmMode(slot, channel, &ArmParameters);

         for (MeasurementMode = 0;
              MeasurementMode < QTMU_CHECKER_FREQUENCY_MEASUREMENT_MODES;
              MeasurementMode++) {
            BOOL pass = TRUE;
            StopSelfTestWaveform(slot);
            qtmu->WaituSec(QTMU_RELAY_DELAY);

            // Set the measurement mode
            qtmu->SetFrequencyMode(slot, channel,
                                   &FrequencyParameters[MeasurementMode]);

            // Start the measurement
            qtmu->Start(slot, channel);
            // and now start the self-test waveform
            StartSelfTestWaveform(slot, QTMU_CHECKER_FAST_SELF_TEST_PERIOD,
                                  QTMU_CHECKER_FAST_SELF_TEST_PERIOD /
                                  3.0);
            // Wait a while to make sure the measurement has completed

            wait_time =
                int ((QTMU_CHECKER_FAST_SELF_TEST_PERIOD * 1.0E6 *
                      FrequencyParameters[MeasurementMode].
                      EventsPerSample) * 25);
            wait_time += wait_time / 10;
            if (wait_time < (1 << 16) - 1) {
               qtmu->WaituSec(wait_time);
            } else {
               WaitmSec(wait_time / 1000);
            }

            // Make sure the measurement has completed
            qtmu->MeasurementStatus(slot, channel, &done);

            frequency = 0.0;

            if (done) {
               // Read the measured value and the number of measurements obtained
               qtmu->ReadMeasurements(slot, channel, &num_measurements,
                                      &event_count, &measured_value);

               // Test the results if we got the expected number of measurements
               if (num_measurements) {
                  if (num_measurements == 1) {
                     frequency = *measured_value;
                  }

               }
               if (measured_value) {
                  delete[]measured_value;
                  measured_value = NULL;
               }

               if (event_count) {
                  delete[]event_count;
                  event_count = NULL;
               }
            }
            sprintf(test_description, "Frequency %s ",
                    meas_msg[MeasurementMode]);
            pass &=
                tester->DLog(QTMU_CHECKER_FREQUENCY_TEST_NUMBER +
                             (channel * 100 + 1) + MeasurementMode,
                             test_description, frequency,
                             QTMU_CHECKER_MIN_FREQUENCY,
                             QTMU_CHECKER_MAX_FREQUENCY, U_MHz, msg, slot,
                             channel);

            all_pass &= pass;
//*********************************************
//THIS SECTION IS FOR TROUBLE SHOOTING
//option (1) ^ Pass (1) = 0
//option (0) ^ Pass (0) = 0
//Debug = by default = False

            debug = tester->GetParmBool("DEBUG_LOOP");
            option = tester->GetParmBool("TEST_OPTION");
            option_loop = option ^ pass;
            if (!option_loop) {
               while (debug) {
                  qtmu->Start(slot, channel);
                  //  Make a period measurement to verify connectivity
                  StartSelfTestWaveform(slot,
                                        QTMU_CHECKER_FAST_SELF_TEST_PERIOD,
                                        QTMU_CHECKER_FAST_SELF_TEST_PERIOD
                                        / 3.0);
               }
            }
//*********************************************   

         }
         StopSelfTestWaveform(slot);
         // Disconnect the path from the calbus
         qtmu->DisconnectPath(slot, channel);
         qtmu->WaituSec(QTMU_RELAY_DELAY);
      }
   }

   // log result
   const char *testName =
       QTMU_CHECKER_FREQUENCY_TEST_NAME " (TED->Stop ACAM)";
   if (!all_pass) {
      tester->DLogFailMessage(slot, 0, AUTONUM, testName, "FAILED");
   } else {
      tester->DLogTestMessage(0, "Slot %d - %s PASSED", slot, testName);
   }

   return all_pass ? true : false;
}

//---------------------------------------------------------------------------------------------------------------------
// QtmuPeriodTest
//---------------------------------------------------------------------------------------------------------------------
bool QtmuPeriodTest(UINT slot)
{
   QtmuPeriodParameters
       PeriodParameters[QTMU_CHECKER_PERIOD_MEASUREMENT_MODES];
   QtmuArmParameters ArmParameters;
   unsigned int channel;
   unsigned int num_measurements;
   unsigned int MeasurementMode;
   unsigned long wait_time;
   double period;
   double *measured_value;
   unsigned long *event_count = NULL;
   char msg[512];
   char *meas_msg[QTMU_CHECKER_PERIOD_MEASUREMENT_MODES] =
       { "Rising  VOH", "Rising  VOL", "Falling VOH", "Falling VOL" };
   char test_description[128];
   bool done;
   BOOL all_pass = TRUE;
   BOOL debug = TRUE;
   BOOL option = TRUE;
   BOOL option_loop = TRUE;

   // initial dlog
   tester->DLog(QTMU_CHECKER_PERIOD_TEST_NUMBER,
                QTMU_CHECKER_PERIOD_TEST_NAME, TRUE, TRUE, TRUE, U_BOOL,
                "", slot, 0);

   // Set measurement parameters
   // Rising edge, VOH, large number of periods per sample
   PeriodParameters[0].StartEdge = RisingEdge;
   PeriodParameters[0].StartThreshold = Voh;
   PeriodParameters[0].MuxMode = false;
   PeriodParameters[0].EventsPerSample =
       QTMU_CHECKER_PERIOD_EVENTS_PER_SAMPLE;
   PeriodParameters[0].Samples = 1;
   // Rising edge, VOL, large number of periods per sample
   PeriodParameters[1].StartEdge = RisingEdge;
   PeriodParameters[1].StartThreshold = Vol;
   PeriodParameters[1].MuxMode = false;
   PeriodParameters[1].EventsPerSample =
       QTMU_CHECKER_PERIOD_EVENTS_PER_SAMPLE;
   PeriodParameters[1].Samples = 1;
   // Falling edge, VOH, large number of periods per sample
   PeriodParameters[2].StartEdge = FallingEdge;
   PeriodParameters[2].StartThreshold = Voh;
   PeriodParameters[2].MuxMode = false;
   PeriodParameters[2].EventsPerSample =
       QTMU_CHECKER_PERIOD_EVENTS_PER_SAMPLE;
   PeriodParameters[2].Samples = 1;
   // Falling edge, VOL, large number of periods per sample
   PeriodParameters[3].StartEdge = FallingEdge;
   PeriodParameters[3].StartThreshold = Vol;
   PeriodParameters[3].MuxMode = false;
   PeriodParameters[3].EventsPerSample =
       QTMU_CHECKER_PERIOD_EVENTS_PER_SAMPLE;
   PeriodParameters[3].Samples = 1;

   // Set the arming mode parameters that we want to test
   // CPU Trigger
   ArmParameters.ArmingMode = ArmImmediate;
   ArmParameters.TimeDelay = 0.0;
   ArmParameters.EventDelay = 0;

   QtmuForceAllTests();
   // Loop for all signal inputs
   for (channel = QTMU_SIGNAL1_A; channel <= QTMU_SIGNAL_INPUTS_PER_BOARD;
        channel++) {
      // Test only those that passed the connectivity test
      if (DirectPathConnectivity[channel] || ForceAll) {
         sprintf(msg, "%s (Direct path, CPU Arm)",
                 qtmu_channel_names[channel]);

         // Connect path to calbus
         qtmu->ConnectDirectPath(slot, channel, FilterNotSpecified,
                                 QTMU_MIN_DIRECT_PATH_VOLTAGE,
                                 QTMU_MAX_DIRECT_PATH_VOLTAGE);
         qtmu->ConnectCalBusPath(slot, channel);
         qtmu->WaituSec(2 * QTMU_RELAY_DELAY);
         // Set signal levels
         qtmu->SetVol(slot, channel, QTMU_CHECKER_PERIOD_VOL);
         qtmu->SetVolHyst(slot, channel, QTMU_CHECKER_VOL_HYST);
         qtmu->SetVoh(slot, channel, QTMU_CHECKER_PERIOD_VOH);
         qtmu->SetVohHyst(slot, channel, QTMU_CHECKER_VOH_HYST);

         qtmu->SetArmMode(slot, channel, &ArmParameters);

         for (MeasurementMode = 0;
              MeasurementMode < QTMU_CHECKER_PERIOD_MEASUREMENT_MODES;
              MeasurementMode++) {
            BOOL pass = TRUE;
            StopSelfTestWaveform(slot);
            qtmu->WaituSec(QTMU_RELAY_DELAY);

            // Set the measurement mode
            qtmu->SetPeriodMode(slot, channel,
                                &PeriodParameters[MeasurementMode]);

            // Start the measurement
            qtmu->Start(slot, channel);
            // and now start the self-test waveform
            StartSelfTestWaveform(slot, QTMU_CHECKER_FAST_SELF_TEST_PERIOD,
                                  QTMU_CHECKER_FAST_SELF_TEST_PERIOD /
                                  3.0);
            // Wait a while to make sure the measurement has completed
            wait_time =
                int ((QTMU_CHECKER_FAST_SELF_TEST_PERIOD * 1.0E6 *
                      PeriodParameters[MeasurementMode].EventsPerSample) *
                     25);
            wait_time += wait_time / 10;
            if (wait_time < (1 << 16) - 1) {
               qtmu->WaituSec(wait_time);
            } else {
               WaitmSec(wait_time / 1000);
            }

            // Make sure the measurement has completed
            qtmu->MeasurementStatus(slot, channel, &done);

            period = 0.0;

            if (done) {
               // Read the measured value and the number of measurements obtained
               qtmu->ReadMeasurements(slot, channel, &num_measurements,
                                      &event_count, &measured_value);

               // Test the results if we got the expected number of measurements
               if (num_measurements) {
                  if (num_measurements == 1) {
                     period = *measured_value;
                  }

               }
               if (measured_value) {
                  delete[]measured_value;
                  measured_value = NULL;
               }

               if (event_count) {
                  delete[]event_count;
                  event_count = NULL;
               }
            }
            sprintf(test_description, "Period %s ",
                    meas_msg[MeasurementMode]);
            pass &=
                tester->DLog(QTMU_CHECKER_PERIOD_TEST_NUMBER +
                             (channel * 100 + 1) + MeasurementMode,
                             test_description, period,
                             QTMU_CHECKER_MIN_PERIOD,
                             QTMU_CHECKER_MAX_PERIOD, U_ns, msg, slot,
                             channel);


            all_pass &= pass;
//*********************************************
//THIS SECTION IS FOR TROUBLE SHOOTING
//option (1) ^ Pass (1) = 0
//option (0) ^ Pass (0) = 0
//Debug = by default = False

            debug = tester->GetParmBool("DEBUG_LOOP");
            option = tester->GetParmBool("TEST_OPTION");
            option_loop = option ^ pass;
            if (!option_loop) {
               while (debug) {
                  qtmu->SetPeriodMode(slot, channel,
                                      &PeriodParameters[MeasurementMode]);
                  qtmu->Start(slot, channel);
                  //  Make a period measurement to verify connectivite
                  StartSelfTestWaveform(slot,
                                        QTMU_CHECKER_FAST_SELF_TEST_PERIOD,
                                        QTMU_CHECKER_FAST_SELF_TEST_PERIOD
                                        / 3.0);
               }
            }
//*********************************************   

         }
         StopSelfTestWaveform(slot);
         // Disconnect the path from the calbus
         qtmu->DisconnectPath(slot, channel);
         qtmu->WaituSec(QTMU_RELAY_DELAY);
      }
   }

   // log result
   const char *testName =
       QTMU_CHECKER_PERIOD_TEST_NAME " (TED->Stop ACAM)";
   if (!all_pass) {
      tester->DLogFailMessage(slot, 0, AUTONUM, testName, "FAILED");
   } else {
      tester->DLogTestMessage(0, "Slot %d - %s PASSED", slot, testName);
   }

   return all_pass ? true : false;
}

////---------------------------------------------------------------------------------------------------------------------
//// QtmuDutyCycleTest
////---------------------------------------------------------------------------------------------------------------------
bool QtmuDutyCycleTest(UINT slot)
{
   QtmuDutyCycleParameters
       DutyCycleParameters[QTMU_CHECKER_DUTY_CYCLE_MEASUREMENT_MODES];
   QtmuArmParameters ArmParameters;
   unsigned int channel;
   unsigned int num_measurements = 1;
   unsigned int MeasurementMode;
   unsigned long wait_time;
   double duty_cycle;
   double duty_cycle_min;
   double duty_cycle_max;
   double *measured_value;
   unsigned long *event_count = NULL;
   char msg[512];
   char *meas_msg[QTMU_CHECKER_DUTY_CYCLE_MEASUREMENT_MODES] =
       { "Rising  VOH", "Rising  VOL", "Falling VOH", "Falling VOL" };
   char test_description[128];
   bool done;
   BOOL all_pass = TRUE;
   BOOL debug = TRUE;
   BOOL option = TRUE;
   BOOL option_loop = TRUE;

   // initial dlog
   tester->DLog(QTMU_CHECKER_DUTY_CYCLE_TEST_NUMBER,
                QTMU_CHECKER_DUTY_CYCLE_TEST_NAME, TRUE, TRUE, TRUE,
                U_BOOL, "", slot, 0);

   // Set measurement parameters
   // Rising edge, VOH, large number of periods per sample
   DutyCycleParameters[0].StartEdge = RisingEdge;
   DutyCycleParameters[0].StartThreshold = Voh;
   DutyCycleParameters[0].MuxMode = false;
   DutyCycleParameters[0].EventsPerSample =
       QTMU_CHECKER_DUTY_CYCLE_EVENTS_PER_SAMPLE;
   DutyCycleParameters[0].Samples = 1;
   // Rising edge, VOL, large number of periods per sample
   DutyCycleParameters[1].StartEdge = RisingEdge;
   DutyCycleParameters[1].StartThreshold = Vol;
   DutyCycleParameters[1].MuxMode = false;
   DutyCycleParameters[1].EventsPerSample =
       QTMU_CHECKER_DUTY_CYCLE_EVENTS_PER_SAMPLE;
   DutyCycleParameters[1].Samples = 1;
   // Falling edge, VOH, large number of periods per sample
   DutyCycleParameters[2].StartEdge = FallingEdge;
   DutyCycleParameters[2].StartThreshold = Voh;
   DutyCycleParameters[2].MuxMode = false;
   DutyCycleParameters[2].EventsPerSample =
       QTMU_CHECKER_DUTY_CYCLE_EVENTS_PER_SAMPLE;
   DutyCycleParameters[2].Samples = 1;
   // Falling edge, VOL, large number of periods per sample
   DutyCycleParameters[3].StartEdge = FallingEdge;
   DutyCycleParameters[3].StartThreshold = Vol;
   DutyCycleParameters[3].MuxMode = false;
   DutyCycleParameters[3].EventsPerSample =
       QTMU_CHECKER_DUTY_CYCLE_EVENTS_PER_SAMPLE;
   DutyCycleParameters[3].Samples = 1;

   // Set the arming mode parameters that we want to test
   // CPU Trigger
   ArmParameters.ArmingMode = ArmImmediate;
   ArmParameters.TimeDelay = 0.0;
   ArmParameters.EventDelay = 0;

   QtmuForceAllTests();

   // Loop for all signal inputs
   for (channel = QTMU_SIGNAL1_A; channel <= QTMU_SIGNAL_INPUTS_PER_BOARD;
        channel++) {
      // Test only those that passed the connectivity test

      if (DirectPathConnectivity[channel] || ForceAll) {
         sprintf(msg, "%s (Direct path, CPU Arm)",
                 qtmu_channel_names[channel]);

         // Connect path to calbus
         qtmu->ConnectDirectPath(slot, channel, FilterNotSpecified,
                                 QTMU_MIN_DIRECT_PATH_VOLTAGE,
                                 QTMU_MAX_DIRECT_PATH_VOLTAGE);
         qtmu->ConnectCalBusPath(slot, channel);
         qtmu->WaituSec(2 * QTMU_RELAY_DELAY);
         // Set signal levels
         qtmu->SetVol(slot, channel, QTMU_CHECKER_DUTY_CYCLE_VOL);
         qtmu->SetVolHyst(slot, channel, QTMU_CHECKER_VOL_HYST);
         qtmu->SetVoh(slot, channel, QTMU_CHECKER_DUTY_CYCLE_VOH);
         qtmu->SetVohHyst(slot, channel, QTMU_CHECKER_VOH_HYST);

         qtmu->SetArmMode(slot, channel, &ArmParameters);

         for (MeasurementMode = 0;
              MeasurementMode < QTMU_CHECKER_DUTY_CYCLE_MEASUREMENT_MODES;
              MeasurementMode++) {

            BOOL pass = TRUE;
            StopSelfTestWaveform(slot);
            qtmu->WaituSec(QTMU_RELAY_DELAY);
            // Set the measurement mode

            qtmu->SetDutyCycleMode(slot, channel,
                                   &DutyCycleParameters[MeasurementMode]);
            // Start the measurement
            qtmu->Start(slot, channel);
            WaitmSec(50);
            // and now start the self-test waveform
            StartSelfTestWaveform(slot, QTMU_CHECKER_SELF_TEST_PERIOD,
                                  QTMU_CHECKER_SELF_TEST_PERIOD / 3.0);

            //  StartSelfTestWaveform(slot, QTMU_CHECKER_SELF_TEST_PERIOD/96, (QTMU_CHECKER_SELF_TEST_PERIOD/96)/3.0);

            wait_time =
                int ((QTMU_CHECKER_SELF_TEST_PERIOD * 1.0E6 *
                      DutyCycleParameters[MeasurementMode].
                      EventsPerSample) * 25);
            wait_time += wait_time / 10;
            if (wait_time < (1 << 16) - 1) {
               qtmu->WaituSec(wait_time);
            } else {
               WaitmSec(wait_time / 10000);

            }

            // Make sure the measurement has completed
            qtmu->MeasurementStatus(slot, channel, &done);

            duty_cycle = 0.0;

            if (done) {
               // Read the measured value and the number of measurements obtained
               // qtmu->SetDebugFlag(1);
               qtmu->ReadMeasurements(slot, channel, &num_measurements,
                                      &event_count, &measured_value);
               //qtmu->SetDebugFlag(0);
               // Test the results if we got the expected number of measurements
               if (num_measurements) {
                  //if (num_measurements == 1) {
                  duty_cycle = *measured_value;
                  //}

               }
               if (measured_value) {
                  delete[]measured_value;
                  measured_value = NULL;
               }

               if (event_count) {
                  delete[]event_count;
                  event_count = NULL;
               }
            }
            if (DutyCycleParameters[MeasurementMode].StartEdge ==
                RisingEdge) {
               duty_cycle_min = QTMU_CHECKER_MIN_POSITIVE_DUTY_CYCLE;
               duty_cycle_max = QTMU_CHECKER_MAX_POSITIVE_DUTY_CYCLE;
            } else {
               duty_cycle_min = QTMU_CHECKER_MIN_NEGATIVE_DUTY_CYCLE;
               duty_cycle_max = QTMU_CHECKER_MAX_NEGATIVE_DUTY_CYCLE;
            }
            sprintf(test_description, "Duty cycle %s ",
                    meas_msg[MeasurementMode]);
            pass &=
                tester->DLog(QTMU_CHECKER_DUTY_CYCLE_TEST_NUMBER +
                             (channel * 100 + 1) + MeasurementMode,
                             test_description, duty_cycle,
                             duty_cycle_min * 100., duty_cycle_max * 100.,
                             U_PERCENT, msg, slot, channel);

            all_pass &= pass;
//*********************************************
//THIS SECTION IS FOR TROUBLE SHOOTING
//option (1) ^ Pass (1) = 0
//option (0) ^ Pass (0) = 0
//Debug = by default = False

            debug = tester->GetParmBool("DEBUG_LOOP");
            option = tester->GetParmBool("TEST_OPTION");
            option_loop = option ^ pass;
            if (!option_loop) {
               while (debug) {
                  qtmu->SetDutyCycleMode(slot, channel,
                                         &DutyCycleParameters
                                         [MeasurementMode]);
                  qtmu->Start(slot, channel);
                  //  Make a period measurement to verify connectivite
                  StartSelfTestWaveform(slot,
                                        QTMU_CHECKER_SELF_TEST_PERIOD,
                                        QTMU_CHECKER_SELF_TEST_PERIOD /
                                        3.0);
               }
            }
//*********************************************           


         }
         StopSelfTestWaveform(slot);
         // Disconnect the path from the calbus
         qtmu->DisconnectPath(slot, channel);
         qtmu->WaituSec(QTMU_RELAY_DELAY);
      }
   }

   // log result
   const char *testName =
       QTMU_CHECKER_DUTY_CYCLE_TEST_NAME " (TED->Stop ACAM)";
   if (!all_pass) {
      tester->DLogFailMessage(slot, 0, AUTONUM, testName, "FAILED");
   } else {
      tester->DLogTestMessage(0, "Slot %d - %s PASSED", slot, testName);
   }

   return all_pass ? true : false;
}

//---------------------------------------------------------------------------------------------------------------------
// QtmuFrequencyMuxedModeTest
//---------------------------------------------------------------------------------------------------------------------
bool QtmuFrequencyMuxedModeTest(UINT slot)
{
   QtmuFrequencyParameters
       FrequencyParameters
       [QTMU_CHECKER_FREQUENCY_MUXED_MODE_MEASUREMENT_MODES];
   QtmuArmParameters ArmParameters;
   unsigned int channel;
   unsigned int num_measurements;
   unsigned int MeasurementMode;
   unsigned long wait_time;
   double frequency;
   double *measured_value;
   unsigned long *event_count = NULL;
   char msg[512];
   char *meas_msg[QTMU_CHECKER_FREQUENCY_MUXED_MODE_MEASUREMENT_MODES] =
       { "Rising  VOH", "Rising  VOL" };
   char test_description[128];
   bool done;
   BOOL all_pass = TRUE;
   BOOL debug = TRUE;
   BOOL option = TRUE;
   BOOL option_loop = TRUE;

   tester->DLog(QTMU_CHECKER_FREQUENCY_MUXED_MODE_TEST_NUMBER,
                QTMU_CHECKER_FREQUENCY_MUXED_MODE_TEST_NAME, TRUE, TRUE,
                TRUE, U_BOOL, "", slot, 0);

   // Set measurement parameters
   // Rising edge, VOH, large number of periods per sample
   FrequencyParameters[0].StartEdge = RisingEdge;
   FrequencyParameters[0].StartThreshold = Voh;
   FrequencyParameters[0].MuxMode = true;
   FrequencyParameters[0].EventsPerSample =
       QTMU_CHECKER_FREQUENCY_MUXED_MODE_EVENTS_PER_SAMPLE;
   FrequencyParameters[0].Samples = 1;
   // Rising edge, VOL, large number of periods per sample
   FrequencyParameters[1].StartEdge = RisingEdge;
   FrequencyParameters[1].StartThreshold = Vol;
   FrequencyParameters[1].MuxMode = true;
   FrequencyParameters[1].EventsPerSample =
       QTMU_CHECKER_FREQUENCY_MUXED_MODE_EVENTS_PER_SAMPLE;
   FrequencyParameters[1].Samples = 1;


   ArmParameters.ArmingMode = ArmImmediate;
   ArmParameters.TimeDelay = 0.0;
   ArmParameters.EventDelay = 0;

   QtmuForceAllTests();
   // Loop for all signal inputs
   for (channel = QTMU_SIGNAL1_A; channel <= QTMU_SIGNAL_INPUTS_PER_BOARD;
        channel++) {
      // Test only those that passed the connectivity test
      if (DirectPathConnectivity[channel] || ForceAll) {
         sprintf(msg, "%s (Direct path, CPU Arm)",
                 qtmu_channel_names[channel]);

         // Connect path to calbus
         qtmu->ConnectDirectPath(slot, channel, FilterNotSpecified,
                                 QTMU_MIN_DIRECT_PATH_VOLTAGE,
                                 QTMU_MAX_DIRECT_PATH_VOLTAGE);
         qtmu->ConnectCalBusPath(slot, channel);
         qtmu->WaituSec(2 * QTMU_RELAY_DELAY);
         // Set signal levels
         qtmu->SetVol(slot, channel,
                      QTMU_CHECKER_FREQUENCY_MUXED_MODE_VOL);
         qtmu->SetVolHyst(slot, channel, QTMU_CHECKER_VOL_HYST);
         qtmu->SetVoh(slot, channel,
                      QTMU_CHECKER_FREQUENCY_MUXED_MODE_VOH);
         qtmu->SetVohHyst(slot, channel, QTMU_CHECKER_VOH_HYST);
         qtmu->SetArmMode(slot, channel, &ArmParameters);

         for (MeasurementMode = 0;
              MeasurementMode <
              QTMU_CHECKER_FREQUENCY_MUXED_MODE_MEASUREMENT_MODES;
              MeasurementMode++) {
            BOOL pass = TRUE;
            StopSelfTestWaveform(slot);
            qtmu->WaituSec(QTMU_RELAY_DELAY);
            // Set the measurement mode
            qtmu->SetFrequencyMode(slot, channel,
                                   &FrequencyParameters[MeasurementMode]);

            // Start the measurement
            qtmu->Start(slot, channel);
            // and now start the self-test waveform
            StartSelfTestWaveform(slot, QTMU_CHECKER_MUXED_MODE_PERIOD);
            // Wait a while to make sure the measurement has completed
            wait_time =
                int ((QTMU_CHECKER_MUXED_MODE_PERIOD * 1.0E6 *
                      FrequencyParameters[MeasurementMode].
                      EventsPerSample) * 25);
            wait_time += wait_time / 10;
            if (wait_time < (1 << 16) - 1) {
               qtmu->WaituSec(wait_time);
            } else {
               WaitmSec(wait_time / 1000);
            }

            // Make sure the measurement has completed
            qtmu->MeasurementStatus(slot, channel, &done);
            frequency = 0.0;

            if (done) {
               //qtmu->SetDebugFlag(1);
               // Read the measured value and the number of measurements obtained
               qtmu->ReadMeasurements(slot, channel, &num_measurements,
                                      &event_count, &measured_value);
               // qtmu->SetDebugFlag(0);
               // Test the results if we got the expected number of measurements       
               if (num_measurements) {
                  if (num_measurements == 1) {
                     frequency = *measured_value;
                  }

               }

               if (measured_value) {
                  delete[]measured_value;
                  measured_value = NULL;
               }

               if (event_count) {
                  delete[]event_count;
                  event_count = NULL;
               }
            }

            if (frequency < QTMU_CHECKER_MIN_FREQUENCY_MUXED_MODE
                || frequency > QTMU_CHECKER_MAX_FREQUENCY_MUXED_MODE) {

               qtmu->ReadMeasurements(slot, channel, &num_measurements,
                                      &event_count, &measured_value);

               frequency = *measured_value;
               if (measured_value) {
                  delete[]measured_value;
                  measured_value = NULL;
               }

               if (event_count) {
                  delete[]event_count;
                  event_count = NULL;
               }
            }
            sprintf(test_description, "Frequency %s ",
                    meas_msg[MeasurementMode]);


            pass &=
                tester->
                DLog(QTMU_CHECKER_FREQUENCY_MUXED_MODE_TEST_NUMBER +
                     (channel * 100 + 1) + MeasurementMode,
                     test_description, frequency,
                     QTMU_CHECKER_MIN_FREQUENCY_MUXED_MODE,
                     QTMU_CHECKER_MAX_FREQUENCY_MUXED_MODE, U_MHz, msg,
                     slot, channel);


            all_pass &= pass;
//*********************************************
//THIS SECTION IS FOR TROUBLE SHOOTING
//option (1) ^ Pass (1) = 0
//option (0) ^ Pass (0) = 0
//Debug = by default = False

            debug = tester->GetParmBool("DEBUG_LOOP");
            option = tester->GetParmBool("TEST_OPTION");
            option_loop = option ^ pass;
            if (!option_loop) {
               while (debug) {
                  qtmu->SetFrequencyMode(slot, channel,
                                         &FrequencyParameters
                                         [MeasurementMode]);
                  qtmu->Start(slot, channel);
                  //  Make a period measurement to verify connectivite
                  StartSelfTestWaveform(slot,
                                        QTMU_CHECKER_MUXED_MODE_PERIOD);
               }
            }
//*********************************************   


         }
         StopSelfTestWaveform(slot);
         // Disconnect the path from the calbus
         qtmu->DisconnectPath(slot, channel);
         qtmu->WaituSec(QTMU_RELAY_DELAY);
      }
      // skip paths that do not have muxed mode
      if (!(channel % 2)) {
         channel += 2;
      }
   }

   // log result
   const char *testName =
       QTMU_CHECKER_FREQUENCY_MUXED_MODE_TEST_NAME " (TED->Stop ACAM)";
   if (!all_pass) {
      tester->DLogFailMessage(slot, 0, AUTONUM, testName, "FAILED");
   } else {
      tester->DLogTestMessage(0, "Slot %d - %s PASSED", slot, testName);
   }

   return all_pass ? true : false;
}


//---------------------------------------------------------------------------------------------------------------------
// QtmuPeriodMuxedModeTest
//---------------------------------------------------------------------------------------------------------------------
bool QtmuPeriodMuxedModeTest(UINT slot)
{
   QtmuPeriodParameters
       PeriodParameters[QTMU_CHECKER_PERIOD_MUXED_MODE_MEASUREMENT_MODES];
   QtmuArmParameters ArmParameters;
   unsigned int channel;
   unsigned int num_measurements;
   unsigned int MeasurementMode;
   unsigned long wait_time;
   double period;
   double *measured_value;
   unsigned long *event_count = NULL;
   char msg[512];
   char *meas_msg[QTMU_CHECKER_PERIOD_MUXED_MODE_MEASUREMENT_MODES] =
       { "Rising  VOH", "Rising  VOL" };
   char test_description[128];
   bool done;
   BOOL all_pass = TRUE;
   BOOL debug = TRUE;
   BOOL option = TRUE;
   BOOL option_loop = TRUE;

   // initial dlog
   tester->DLog(QTMU_CHECKER_PERIOD_MUXED_MODE_TEST_NUMBER,
                QTMU_CHECKER_PERIOD_MUXED_MODE_TEST_NAME, TRUE, TRUE, TRUE,
                U_BOOL, "", slot, 0);

   // Set measurement parameters
   // Rising edge, VOH, large number of periods per sample
   PeriodParameters[0].StartEdge = RisingEdge;
   PeriodParameters[0].StartThreshold = Voh;
   PeriodParameters[0].MuxMode = true;
   PeriodParameters[0].EventsPerSample =
       QTMU_CHECKER_PERIOD_MUXED_MODE_EVENTS_PER_SAMPLE;
   PeriodParameters[0].Samples = 1;
   // Rising edge, VOL, large number of periods per sample
   PeriodParameters[1].StartEdge = RisingEdge;
   PeriodParameters[1].StartThreshold = Vol;
   PeriodParameters[1].MuxMode = true;
   PeriodParameters[1].EventsPerSample =
       QTMU_CHECKER_PERIOD_MUXED_MODE_EVENTS_PER_SAMPLE;
   PeriodParameters[1].Samples = 1;

   ArmParameters.ArmingMode = ArmImmediate;
   ArmParameters.TimeDelay = 0.0;
   ArmParameters.EventDelay = 0;

   QtmuForceAllTests();
   // Loop for all signal inputs
   for (channel = QTMU_SIGNAL1_A; channel <= QTMU_SIGNAL_INPUTS_PER_BOARD;
        channel++) {
      // Test only those that passed the connectivity test
      if (DirectPathConnectivity[channel] || ForceAll) {
         sprintf(msg, "%s (Direct path, CPU Arm)",
                 qtmu_channel_names[channel]);

         // Connect path to calbus
         qtmu->ConnectDirectPath(slot, channel, FilterNotSpecified,
                                 QTMU_MIN_DIRECT_PATH_VOLTAGE,
                                 QTMU_MAX_DIRECT_PATH_VOLTAGE);
         qtmu->ConnectCalBusPath(slot, channel);
         qtmu->WaituSec(2 * QTMU_RELAY_DELAY);
         // Set signal levels
         qtmu->SetVol(slot, channel, QTMU_CHECKER_PERIOD_MUXED_MODE_VOL);
         qtmu->SetVolHyst(slot, channel, QTMU_CHECKER_VOL_HYST);
         qtmu->SetVoh(slot, channel, QTMU_CHECKER_PERIOD_MUXED_MODE_VOH);
         qtmu->SetVohHyst(slot, channel, QTMU_CHECKER_VOH_HYST);

         qtmu->SetArmMode(slot, channel, &ArmParameters);

         for (MeasurementMode = 0;
              MeasurementMode <
              QTMU_CHECKER_PERIOD_MUXED_MODE_MEASUREMENT_MODES;
              MeasurementMode++) {
            BOOL pass = TRUE;
            StopSelfTestWaveform(slot);
            qtmu->WaituSec(QTMU_RELAY_DELAY);
            // Set the measurement mode
            qtmu->SetPeriodMode(slot, channel,
                                &PeriodParameters[MeasurementMode]);

            // Start the measurement
            qtmu->Start(slot, channel);
            // and now start the self-test waveform
            StartSelfTestWaveform(slot, QTMU_CHECKER_MUXED_MODE_PERIOD);
            // Wait a while to make sure the measurement has completed
            wait_time =
                int ((QTMU_CHECKER_MUXED_MODE_PERIOD * 1.0E6 *
                      PeriodParameters[MeasurementMode].EventsPerSample) *
                     25);
            wait_time += wait_time / 10;
            if (wait_time < (1 << 16) - 1) {
               qtmu->WaituSec(wait_time);
            } else {
               WaitmSec(wait_time / 1000);
            }

            // Make sure the measurement has completed
            qtmu->MeasurementStatus(slot, channel, &done);

            period = 0.0;

            if (done) {
               // Read the measured value and the number of measurements obtained
               qtmu->ReadMeasurements(slot, channel, &num_measurements,
                                      &event_count, &measured_value);

               // Test the results if we got the expected number of measurements
               if (num_measurements) {
                  if (num_measurements == 1) {
                     period = *measured_value;
                  }

               }
               if (measured_value) {
                  delete[]measured_value;
                  measured_value = NULL;
               }

               if (event_count) {
                  delete[]event_count;
                  event_count = NULL;
               }
            }
            sprintf(test_description, "Period %s ",
                    meas_msg[MeasurementMode]);
            pass &=
                tester->DLog(QTMU_CHECKER_PERIOD_MUXED_MODE_TEST_NUMBER +
                             (channel * 100 + 1) + MeasurementMode,
                             test_description, period,
                             QTMU_CHECKER_MIN_PERIOD_MUXED_MODE,
                             QTMU_CHECKER_MAX_PERIOD_MUXED_MODE, U_ns, msg,
                             slot, channel);


            all_pass &= pass;
//*********************************************
//THIS SECTION IS FOR TROUBLE SHOOTING
//option (1) ^ Pass (1) = 0
//option (0) ^ Pass (0) = 0
//Debug = by default = False

            debug = tester->GetParmBool("DEBUG_LOOP");
            option = tester->GetParmBool("TEST_OPTION");
            option_loop = option ^ pass;
            if (!option_loop) {
               while (debug) {
                  qtmu->SetPeriodMode(slot, channel,
                                      &PeriodParameters[MeasurementMode]);
                  qtmu->Start(slot, channel);
                  //  Make a period measurement to verify connectivite
                  StartSelfTestWaveform(slot,
                                        QTMU_CHECKER_MUXED_MODE_PERIOD);
               }
            }
//*********************************************     

         }
         StopSelfTestWaveform(slot);
         // Disconnect the path from the calbus
         qtmu->DisconnectPath(slot, channel);
         qtmu->WaituSec(QTMU_RELAY_DELAY);
      }
      // skip paths that do not have muxed mode
      if (!(channel % 2)) {
         channel += 2;
      }
   }

   // log result
   const char *testName = QTMU_CHECKER_PERIOD_MUXED_MODE_TEST_NAME;
   if (!all_pass) {
      tester->DLogFailMessage(slot, 0, AUTONUM, testName, "FAILED");
   } else {
      tester->DLogTestMessage(0, "Slot %d - %s PASSED", slot, testName);
   }

   return all_pass ? true : false;
}

//---------------------------------------------------------------------------------------------------------------------
 //QtmuDutyCycleMuxedModeTest
//---------------------------------------------------------------------------------------------------------------------
bool QtmuDutyCycleMuxedModeTest(UINT slot)
{
   QtmuDutyCycleParameters
       DutyCycleParameters
       [QTMU_CHECKER_DUTY_CYCLE_MUXED_MODE_MEASUREMENT_MODES];
//      QtmuTEDParameters TEDParameters[QTMU_CHECKER_TED_MUXED_MODE_MEASUREMENT_MODES];
   QtmuArmParameters ArmParameters;
   // QtmuArmTriggerParameters trig;
   unsigned int channel;
   unsigned int num_measurements;
   unsigned int MeasurementMode;
   unsigned long wait_time;
   double duty_cycle;
   double duty_cycle_min;
   double duty_cycle_max;
   double *measured_value;
   unsigned long *event_count = NULL;
   char msg[512];
   char *meas_msg[QTMU_CHECKER_DUTY_CYCLE_MUXED_MODE_MEASUREMENT_MODES] =
       { "Rising  VOH",
"Rising  VOL" /*, "Falling VOH", "Falling VOL" */  };
   char test_description[128];
   bool done;
   BOOL all_pass = TRUE;
   BOOL debug = TRUE;
   BOOL option = TRUE;
   BOOL option_loop = TRUE;

   // initial dlog
   tester->DLog(QTMU_CHECKER_DUTY_CYCLE_MUXED_MODE_TEST_NUMBER,
                QTMU_CHECKER_DUTY_CYCLE_MUXED_MODE_TEST_NAME, TRUE, TRUE,
                TRUE, U_BOOL, "", slot, 0);

   // Set measurement parameters
   // Rising edge, VOH, large number of periods per sample
   DutyCycleParameters[0].StartEdge = RisingEdge;
   DutyCycleParameters[0].StartThreshold = Voh;
   DutyCycleParameters[0].MuxMode = true;
   DutyCycleParameters[0].EventsPerSample =
       QTMU_CHECKER_DUTY_CYCLE_MUXED_MODE_EVENTS_PER_SAMPLE;
   DutyCycleParameters[0].Samples = 1;
   // Rising edge, VOL, large number of periods per sample
   DutyCycleParameters[1].StartEdge = RisingEdge;
   DutyCycleParameters[1].StartThreshold = Vol;
   DutyCycleParameters[1].MuxMode = true;
   DutyCycleParameters[1].EventsPerSample =
       QTMU_CHECKER_DUTY_CYCLE_MUXED_MODE_EVENTS_PER_SAMPLE;
   DutyCycleParameters[1].Samples = 1;
   // Falling edge, VOH, large number of periods per sample
   /*DutyCycleParameters[2].StartEdge       = FallingEdge;
      DutyCycleParameters[2].StartThreshold  = Voh;
      DutyCycleParameters[2].MuxMode         = true;
      DutyCycleParameters[2].EventsPerSample = QTMU_CHECKER_DUTY_CYCLE_MUXED_MODE_EVENTS_PER_SAMPLE;
      DutyCycleParameters[2].Samples         = 1; */
   //// Falling edge, VOL, large number of periods per sample
   //DutyCycleParameters[3].StartEdge       = FallingEdge;
   //DutyCycleParameters[3].StartThreshold  = Vol;
   //DutyCycleParameters[3].MuxMode         = true;
   //DutyCycleParameters[3].EventsPerSample = QTMU_CHECKER_DUTY_CYCLE_MUXED_MODE_EVENTS_PER_SAMPLE;
   //DutyCycleParameters[3].Samples         = 1;

   // Set the arming mode parameters that we want to test
   // CPU Trigger
   ArmParameters.ArmingMode = ArmImmediate;
   ArmParameters.TimeDelay = 0.0;
   ArmParameters.EventDelay = 0;

   QtmuForceAllTests();

   // Loop for all signal inputs
   for (channel = QTMU_SIGNAL1_A; channel <= QTMU_SIGNAL_INPUTS_PER_BOARD;
        channel++) {
      // Test only those that passed the connectivity test
      if (DirectPathConnectivity[channel] || ForceAll) {
         sprintf(msg, "%s (Direct path, CPU Arm)",
                 qtmu_channel_names[channel]);

         // Connect path to calbus
         qtmu->ConnectDirectPath(slot, channel, FilterNotSpecified,
                                 QTMU_MIN_DIRECT_PATH_VOLTAGE,
                                 QTMU_MAX_DIRECT_PATH_VOLTAGE);
         qtmu->ConnectCalBusPath(slot, channel);
         qtmu->WaituSec(2 * QTMU_RELAY_DELAY);
         // Set signal levels

         qtmu->SetVol(slot, channel,
                      QTMU_CHECKER_DUTY_CYCLE_MUXED_MODE_VOL);
         qtmu->SetVolHyst(slot, channel, QTMU_CHECKER_VOL_HYST);
         qtmu->SetVoh(slot, channel,
                      QTMU_CHECKER_DUTY_CYCLE_MUXED_MODE_VOH);
         qtmu->SetVohHyst(slot, channel, QTMU_CHECKER_VOH_HYST);

         qtmu->SetArmMode(slot, channel, &ArmParameters);

         for (MeasurementMode = 0;
              MeasurementMode <
              QTMU_CHECKER_DUTY_CYCLE_MUXED_MODE_MEASUREMENT_MODES;
              MeasurementMode++) {
            BOOL pass = TRUE;

            StopSelfTestWaveform(slot);
            WaitmSec(QTMU_RELAY_DELAY);
            // Set the measurement mode
            qtmu->SetDutyCycleMode(slot, channel,
                                   &DutyCycleParameters[MeasurementMode]);

            // Start the measurement    
            qtmu->Start(slot, channel);
            // and now start the self-test waveform
            StartSelfTestWaveform(slot,
                                  QTMU_CHECKER_MUXED_MODE_PERIOD * 9.0,
                                  QTMU_CHECKER_MUXED_MODE_PERIOD * 3.0);
            // Wait a while to make sure the measurement has completed
            wait_time =
                int ((QTMU_CHECKER_MUXED_MODE_PERIOD * 3 * 1.0E6 *
                      DutyCycleParameters[MeasurementMode].
                      EventsPerSample) * 25);
            wait_time += wait_time / 10;
            if (wait_time < (1 << 16) - 1) {
               qtmu->WaituSec(wait_time);

            } else {
               WaitmSec(wait_time / 1000);
            }
            // Make sure the measurement has completed
            qtmu->MeasurementStatus(slot, channel, &done);
            duty_cycle = 0.0;

            if (done) {
               qtmu->ReadMeasurements(slot, channel, &num_measurements,
                                      &event_count, &measured_value);
               // qtmu->SetDebugFlag(0);
               // Test the results if we got the expected number of measurements
               if (num_measurements) {
                  if (num_measurements == 1) {
                     duty_cycle = *measured_value;
                  }

               }
               if (measured_value) {
                  delete[]measured_value;
                  measured_value = NULL;
               }

               if (event_count) {
                  delete[]event_count;
                  event_count = NULL;
               }
            }

            if (DutyCycleParameters[MeasurementMode].StartEdge ==
                RisingEdge) {
               duty_cycle_min =
                   QTMU_CHECKER_MIN_POSITIVE_DUTY_CYCLE_MUXED_MODE;
               duty_cycle_max =
                   QTMU_CHECKER_MAX_POSITIVE_DUTY_CYCLE_MUXED_MODE;
            } else {
               duty_cycle_min =
                   QTMU_CHECKER_MIN_NEGATIVE_DUTY_CYCLE_MUXED_MODE;
               duty_cycle_max =
                   QTMU_CHECKER_MAX_NEGATIVE_DUTY_CYCLE_MUXED_MODE;
            }

            sprintf(test_description, "Duty cycle %s ",
                    meas_msg[MeasurementMode]);
            pass &=
                tester->
                DLog(QTMU_CHECKER_DUTY_CYCLE_MUXED_MODE_TEST_NUMBER +
                     (channel * 100 + 1) + MeasurementMode,
                     test_description, duty_cycle, duty_cycle_min * 100.,
                     duty_cycle_max * 100., U_PERCENT, msg, slot, channel);

            all_pass &= pass;
//*********************************************
//THIS SECTION IS FOR TROUBLE SHOOTING
//option (1) ^ Pass (1) = 0
//option (0) ^ Pass (0) = 0
//Debug = by default = False

            debug = tester->GetParmBool("DEBUG_LOOP");
            option = tester->GetParmBool("TEST_OPTION");
            option_loop = option ^ pass;
            if (!option_loop) {
               while (debug) {
                  qtmu->SetDutyCycleMode(slot, channel,
                                         &DutyCycleParameters
                                         [MeasurementMode]);
                  qtmu->Start(slot, channel);
                  //  Make a period measurement to verify connectivite
                  StartSelfTestWaveform(slot,
                                        QTMU_CHECKER_MUXED_MODE_PERIOD);
               }
            }
//*********************************************           
         }
         StopSelfTestWaveform(slot);
         // Disconnect the path from the calbus
         qtmu->DisconnectPath(slot, channel);
         qtmu->WaituSec(QTMU_RELAY_DELAY);
      }
      // skip paths that do not have muxed mode
      if (!(channel % 2)) {
         channel += 2;
      }
   }

   // log result
   const char *testName = QTMU_CHECKER_DUTY_CYCLE_MUXED_MODE_TEST_NAME;
   if (!all_pass) {
      tester->DLogFailMessage(slot, 0, AUTONUM, testName, "FAILED");
   } else {
      tester->DLogTestMessage(0, "Slot %d - %s PASSED", slot, testName);
   }

   return all_pass ? true : false;
}

//---------------------------------------------------------------------------------------------------------------------
// QtmuStreamingTEMuxedModeDTest
//---------------------------------------------------------------------------------------------------------------------
bool QtmuStreamingTEDMuxedModeTest(UINT slot)
{

   QtmuTEDParameters
       TEDParameters[QTMU_CHECKER_TED_MUXED_MODE_MEASUREMENT_MODES];
   QtmuArmParameters ArmParameters;
   unsigned int channel;
   unsigned int num_measurements;
   unsigned int MeasurementMode;
   unsigned int i;
   unsigned int chan_mod;
   unsigned long wait_time;
   double EdgeTime;
   double *measured_value;
   unsigned long *event_count = NULL;
   char msg[512];
   char *meas_msg[QTMU_CHECKER_TED_MUXED_MODE_MEASUREMENT_MODES] =
       { "Rising  VOH",
"Rising  VOL" /*, "Falling VOH", "Falling VOL" */  };
   char test_description[128];
   bool done;
   BOOL all_pass = TRUE;
   BOOL debug = TRUE;
   BOOL option = TRUE;
   BOOL option_loop = TRUE;

   // initial dlog
   tester->DLog(QTMU_CHECKER_TED_MUXED_MODE_TEST_NUMBER,
                QTMU_CHECKER_TED_MUXED_MODE_TEST_NAME, TRUE, TRUE, TRUE,
                U_BOOL, "", slot, 0);

   // Set measurement parameters
   // Rising edge, VOH
   TEDParameters[0].Events = QTMU_CHECKER_TED_MUXED_MODE_EVENTS;
   TEDParameters[0].TimeFormat = TimeRelative;
   // TEDParameters[0].TimeFormat       = TimeAbsolute;
   TEDParameters[0].StartEdge = RisingEdge;
   TEDParameters[0].Threshold = Voh;
   TEDParameters[0].MuxMode = true;
   TEDParameters[0].SynchronousMode = false;
   // Rising edge, VOL
   TEDParameters[1].Events = QTMU_CHECKER_TED_MUXED_MODE_EVENTS;
   TEDParameters[1].TimeFormat = TimeRelative;
   TEDParameters[1].StartEdge = RisingEdge;
   TEDParameters[1].Threshold = Vol;
   TEDParameters[1].MuxMode = true;
   TEDParameters[1].SynchronousMode = false;


   // Set the arming mode parameters that we want to test
   // CPU Trigger
//  ArmParameters.ArmingMode = ArmImmediate; 
   ArmParameters.ArmingMode = ArmSelf;
   ArmParameters.TimeDelay = 0.0;
   ArmParameters.EventDelay = 0;

   // Loop for all signal inputs
   QtmuForceAllTests();
   for (channel = QTMU_SIGNAL1_A; channel <= QTMU_SIGNAL_INPUTS_PER_BOARD;
        channel++) {
      // Test only those that passed the connectivity test
      if (DirectPathConnectivity[channel] || ForceAll) {
         sprintf(msg, "%s (Direct path, CPU Arm)",
                 qtmu_channel_names[channel]);

         // Connect path to calbus
         qtmu->ConnectDirectPath(slot, channel, FilterNotSpecified,
                                 QTMU_MIN_DIRECT_PATH_VOLTAGE,
                                 QTMU_MAX_DIRECT_PATH_VOLTAGE);
         qtmu->WaituSec(2 * QTMU_RELAY_DELAY);
         qtmu->ConnectCalBusPath(slot, channel);
         qtmu->WaituSec(2 * QTMU_RELAY_DELAY);
         // Set signal levels
         qtmu->SetVol(slot, channel, QTMU_CHECKER_TED_MUXED_MODE_VOL);
         qtmu->SetVolHyst(slot, channel, QTMU_CHECKER_VOL_HYST);
         qtmu->SetVoh(slot, channel, QTMU_CHECKER_TED_MUXED_MODE_VOH);
         qtmu->SetVohHyst(slot, channel, QTMU_CHECKER_VOH_HYST);

         qtmu->SetArmMode(slot, channel, &ArmParameters);

         for (MeasurementMode = 0;
              MeasurementMode <
              QTMU_CHECKER_TED_MUXED_MODE_MEASUREMENT_MODES;
              MeasurementMode++) {
            BOOL pass = TRUE;
            StopSelfTestWaveform(slot);
            qtmu->WaituSec(2 * QTMU_RELAY_DELAY);
            // Set the measurement mode
            qtmu->SetTEDMode(slot, channel,
                             &TEDParameters[MeasurementMode]);
            qtmu->Start(slot, channel);
            // and now start the self-test waveform
            StartSelfTestWaveform(slot, QTMU_CHECKER_SELF_TEST_PERIOD);
            //      StartSelfTestWaveform(slot, 1.E-6);
            wait_time =
                int ((QTMU_CHECKER_SELF_TEST_PERIOD * 1.0E6 *
                      TEDParameters[MeasurementMode].Events) * 50);
            //  wait_time = int((1.E-6*1.0E6*TEDParameters[MeasurementMode].Events)*100);
            wait_time += wait_time / 10;
            if (wait_time < (1 << 16) - 1) {
               qtmu->WaituSec(wait_time);
            } else {
               WaitmSec(wait_time / 1000);
            }
            //      Wait(1);
            // Make sure the measurement has completed
            qtmu->MeasurementStatus(slot, channel, &done);

            EdgeTime = 0.0;
            if (done) {
               qtmu->ReadMeasurements(slot, channel, &num_measurements,
                                      &event_count, &measured_value);
               tester->DLog(1111, "event count ", event_count[0],
                            QTMU_CHECKER_TED_MUXED_MODE_EVENTS,
                            QTMU_CHECKER_TED_MUXED_MODE_EVENTS, U_HEX32,
                            "", slot, channel);
               int numbcount = 0;
               // Test the results if we got the expected number of measurements
               if (num_measurements && event_count) {
                  if (event_count[0] == QTMU_CHECKER_TED_MUXED_MODE_EVENTS) {
                     for (i = 1; i < QTMU_CHECKER_TED_MUXED_MODE_EVENTS;
                          i++) {
                        EdgeTime = measured_value[i];
                        if (numbcount < 6)
                           tester->DLog(2222, "measurement  ", EdgeTime,
                                        5.70e-6, 6.30e-6, U_us, "", slot,
                                        channel);
                        numbcount++;

                        //      if ( (EdgeTime < (QTMU_CHECKER_MIN_TED_MUXED_MODE_TIME - 6.7E-6)) || (EdgeTime > (QTMU_CHECKER_MAX_TED_MUXED_MODE_TIME + 5.7E-6)))

                        if ((EdgeTime < 5.0e-6) || (EdgeTime > 7.0e-6)) {
                           tester->DLog(2222, "measurement ", EdgeTime,
                                        5.70e-6, 6.30e-6, U_us, "", slot,
                                        channel);
                           tester->
                               DLogTestMessage
                               (1, "Event count at  %d is FAILED", i);
                           break;
                        }

                        /*if ( (EdgeTime < 0.40e-6) || (EdgeTime > 0.60e-6))
                           {
                           tester->DLog(2222, "measurement ",  EdgeTime   , 0.40e-6, 0.60e-6, U_us, "",slot,channel);
                           tester->DLogTestMessage(1, "Event count at  %d is FAILED", i);
                           break;
                           } */


                     }
                  }

               }
               if (measured_value) {
                  delete[]measured_value;
                  measured_value = NULL;
               }

               if (event_count) {
                  delete[]event_count;
                  event_count = NULL;
               }
            }
            sprintf(test_description, "Edge time %s ",
                    meas_msg[MeasurementMode]);
            pass &=
                tester->DLog(QTMU_CHECKER_TED_MUXED_MODE_TEST_NUMBER +
                             (channel * 100 + 1) + MeasurementMode,
                             test_description, EdgeTime,
                             QTMU_CHECKER_MIN_TED_MUXED_MODE_TIME - 0.7E-6,
                             QTMU_CHECKER_MAX_TED_MUXED_MODE_TIME + 0.7E-6,
                             U_us, msg, slot, channel);

//pass &= tester->DLog(QTMU_CHECKER_TED_MUXED_MODE_TEST_NUMBER+(channel*100+1)+MeasurementMode, test_description, EdgeTime, 
//                             0.40e-6, 0.60e-6, U_us, msg, slot,channel);

            all_pass &= pass;
//*********************************************
//THIS SECTION IS FOR TROUBLE SHOOTING
//option (1) ^ Pass (1) = 0
//option (0) ^ Pass (0) = 0
//Debug = by default = False

            debug = tester->GetParmBool("DEBUG_LOOP");
            option = tester->GetParmBool("TEST_OPTION");
            option_loop = option ^ pass;
            if (!option_loop) {
               while (debug) {
                  qtmu->SetTEDMode(slot, channel,
                                   &TEDParameters[MeasurementMode]);
                  qtmu->Start(slot, channel);
                  //  Make a period measurement to verify connectivite
                  StartSelfTestWaveform(slot,
                                        QTMU_CHECKER_SELF_TEST_PERIOD);
               }
            }
//*********************************************           
         }
         StopSelfTestWaveform(slot);
         qtmu->WaituSec(2 * QTMU_RELAY_DELAY);
         // Disconnect the path from the calbus
         qtmu->DisconnectPath(slot, channel);
         qtmu->WaituSec(4 * QTMU_RELAY_DELAY);
      }
      // skip paths that do not have muxed mode
      chan_mod = (channel + 1) % 4;
      if ((chan_mod == 0) || (chan_mod == 3))
         channel += 2;
   }

   // log result
   const char *testName = QTMU_CHECKER_TED_MUXED_MODE_TEST_NAME;
   if (!all_pass) {
      tester->DLogFailMessage(slot, 0, AUTONUM, testName, "FAILED");
   } else {
      tester->DLogTestMessage(0, "Slot %d - %s PASSED", slot, testName);
   }

   return all_pass ? true : false;
}

//---------------------------------------------------------------------------------------------------------------------
// QtmuStartECLDelayTest
//---------------------------------------------------------------------------------------------------------------------
bool QtmuStartECLDelayTest(UINT slot)
{
   QtmuPulseWidthParameters PulseWidthParameters;
   QtmuArmParameters ArmParameters;
   double pw_no_delay;
   double pw_with_delay;
   double ecl_delay;
   unsigned int channel;
   unsigned int num_measurements;
   double *measured_value;
   unsigned long *event_count = NULL;
   char msg[512];
   bool done;
   BOOL all_pass = TRUE;
   BOOL debug = TRUE;
   BOOL option = TRUE;
   BOOL option_loop = TRUE;

   // initial log
   tester->DLog(QTMU_CHECKER_START_ECL_DELAY_TEST_NUMBER,
                QTMU_CHECKER_START_ECL_DELAY_TEST_NAME, TRUE, TRUE, TRUE,
                U_BOOL, "", slot, 0);

   // Set measurement parameters
   // Rising edge - VOH to VOH
   PulseWidthParameters.StartEdge = RisingEdge;
   PulseWidthParameters.StartThreshold = Voh;
   PulseWidthParameters.StopThreshold = Voh;
   PulseWidthParameters.Samples = 1;

   // Self arm on VOH
   ArmParameters.ArmingMode = ArmImmediate;
   ArmParameters.TimeDelay = 0.0;
   ArmParameters.EventDelay = 0;

   QtmuForceAllTests();
   // Loop for all signal inputs
   for (channel = QTMU_SIGNAL1_A; channel <= QTMU_SIGNAL_INPUTS_PER_BOARD;
        channel += 2) {
      // Test only those that passed the connectivity test
      if (DirectPathConnectivity[channel] || ForceAll) {
         sprintf(msg, "%s (Direct path, CPU Arm)",
                 qtmu_channel_names[channel]);
         BOOL pass = TRUE;
         // Connect path to calbus
         qtmu->ConnectDirectPath(slot, channel, FilterNotSpecified,
                                 QTMU_MIN_DIRECT_PATH_VOLTAGE,
                                 QTMU_MAX_DIRECT_PATH_VOLTAGE);
         qtmu->ConnectCalBusPath(slot, channel);
         qtmu->WaituSec(2 * QTMU_RELAY_DELAY);
         // Set signal levels
         qtmu->SetVol(slot, channel, QTMU_CHECKER_START_ECL_DELAY_VOL);
         qtmu->SetVolHyst(slot, channel, QTMU_CHECKER_VOL_HYST);
         qtmu->SetVoh(slot, channel, QTMU_CHECKER_START_ECL_DELAY_VOH);
         qtmu->SetVohHyst(slot, channel, QTMU_CHECKER_VOH_HYST);

         // Set the measurement mode
         qtmu->SetPulseWidthMode(slot, channel, &PulseWidthParameters);

         qtmu->SetArmMode(slot, channel, &ArmParameters);

         qtmu->SetStopECLDelay(slot, channel, 0);
         qtmu->SetStartECLDelay(slot, channel, 0);
         qtmu->WaituSec(QTMU_RELAY_DELAY);
         // Start the measurement
         qtmu->Start(slot, channel);
         // and now start the self-test waveform
         StartSelfTestWaveform(slot, QTMU_CHECKER_SELF_TEST_PERIOD);
         // Wait a while to make sure the measurement has completed
         qtmu->WaituSec(int (QTMU_CHECKER_SELF_TEST_PERIOD * 1.0E6) * 25);
         // Stop the self test waveform
         StopSelfTestWaveform(slot);
         // Make sure the measurement has completed
         qtmu->MeasurementStatus(slot, channel, &done);

         pw_no_delay = 0.0;

         if (done) {
            // Read the measured value and the number of measurements obtained
            qtmu->ReadMeasurements(slot, channel, &num_measurements,
                                   &event_count, &measured_value);

            // Test the results if we got the expected number of measurements
            if (num_measurements) {
               if (num_measurements == 1) {
                  pw_no_delay = *measured_value;
               }

            }
            if (measured_value) {
               delete[]measured_value;
               measured_value = NULL;
            }

            if (event_count) {
               delete[]event_count;
               event_count = NULL;
            }
         }

         qtmu->SetStartECLDelay(slot, channel,
                                QTMU_CHECKER_START_ECL_DELAY_TIME);
         qtmu->WaituSec(QTMU_RELAY_DELAY);
         // Start the measurement
         qtmu->Start(slot, channel);
         // and now start the self-test waveform
         StartSelfTestWaveform(slot, QTMU_CHECKER_SELF_TEST_PERIOD);
         // Wait a while to make sure the measurement has completed
         qtmu->WaituSec(int (QTMU_CHECKER_SELF_TEST_PERIOD * 1.0E6 * 25));

         // Make sure the measurement has completed
         qtmu->MeasurementStatus(slot, channel, &done);

         pw_with_delay = 0.0;

         if (done) {
            // Read the measured value and the number of measurements obtained
            qtmu->ReadMeasurements(slot, channel, &num_measurements,
                                   &event_count, &measured_value);

            // Test the results if we got the expected number of measurements
            if (num_measurements) {
               if (num_measurements == 1) {
                  pw_with_delay = *measured_value;
               }

            }
            if (measured_value) {
               delete[]measured_value;
               measured_value = NULL;
            }

            if (event_count) {
               delete[]event_count;
               event_count = NULL;
            }
         }
         //   qtmu->SetStartECLDelay(slot, channel, 0);
         ecl_delay = pw_no_delay - pw_with_delay;

         pass &=
             tester->DLog(QTMU_CHECKER_START_ECL_DELAY_TEST_NUMBER +
                          (channel * 100), "Start ECL delay ", ecl_delay,
                          QTMU_CHECKER_MIN_START_ECL_DELAY,
                          QTMU_CHECKER_MAX_START_ECL_DELAY, U_ns, msg,
                          slot, channel);

         all_pass &= pass;
//*********************************************
//THIS SECTION IS FOR TROUBLE SHOOTING
//option (1) ^ Pass (1) = 0
//option (0) ^ Pass (0) = 0
//Debug = by default = False

         debug = tester->GetParmBool("DEBUG_LOOP");
         option = tester->GetParmBool("TEST_OPTION");
         option_loop = option ^ pass;
         if (!option_loop) {
            while (debug) {
               qtmu->Start(slot, channel);
               //  Make a period measurement to verify connectivite
               StartSelfTestWaveform(slot, QTMU_CHECKER_SELF_TEST_PERIOD);
            }
         }
//*********************************************     

         qtmu->SetStartECLDelay(slot, channel, 0);
         StopSelfTestWaveform(slot);
         // Disconnect the path from the calbus
         qtmu->DisconnectPath(slot, channel);
         qtmu->WaituSec(QTMU_RELAY_DELAY);
      }
   }

   // log result
   const char *testName = QTMU_CHECKER_START_ECL_DELAY_TEST_NAME;
   if (!all_pass) {
      tester->DLogFailMessage(slot, 0, AUTONUM, testName, "FAILED");
   } else {
      tester->DLogTestMessage(0, "Slot %d - %s PASSED", slot, testName);
   }

   return all_pass ? true : false;
}

//---------------------------------------------------------------------------------------------------------------------
// QtmuStopECLDelayTest
//---------------------------------------------------------------------------------------------------------------------
bool QtmuStopECLDelayTest(UINT slot)
{
   QtmuPulseWidthParameters PulseWidthParameters;
   QtmuArmParameters ArmParameters;
   double pw_no_delay;
   double pw_with_delay;
   double ecl_delay;
   unsigned int channel;
   unsigned int num_measurements;
   double *measured_value;
   unsigned long *event_count = NULL;
   char msg[512];
   bool done;
   BOOL all_pass = TRUE;
   BOOL debug = TRUE;
   BOOL option = TRUE;
   BOOL option_loop = TRUE;

   // initial log
   tester->DLog(QTMU_CHECKER_STOP_ECL_DELAY_TEST_NUMBER,
                QTMU_CHECKER_STOP_ECL_DELAY_TEST_NAME, TRUE, TRUE, TRUE,
                U_BOOL, "", slot, 0);

   // Set measurement parameters
   // Rising edge - VOH to VOH
   PulseWidthParameters.StartEdge = RisingEdge;
   PulseWidthParameters.StartThreshold = Voh;
   PulseWidthParameters.StopThreshold = Voh;
   PulseWidthParameters.Samples = 1;

   // Self arm on VOH
   ArmParameters.ArmingMode = ArmImmediate;
   ArmParameters.TimeDelay = 0.0;
   ArmParameters.EventDelay = 0;

   QtmuForceAllTests();
   // Loop for all signal inputs
   for (channel = QTMU_SIGNAL1_B; channel <= QTMU_SIGNAL_INPUTS_PER_BOARD;
        channel += 2) {
      // Test only those that passed the connectivity test
      if (DirectPathConnectivity[channel] || ForceAll) {
         sprintf(msg, "%s (Direct path, CPU Arm)",
                 qtmu_channel_names[channel]);
         BOOL pass = TRUE;
         // Connect path to calbus
         qtmu->ConnectDirectPath(slot, channel, FilterNotSpecified,
                                 QTMU_MIN_DIRECT_PATH_VOLTAGE,
                                 QTMU_MAX_DIRECT_PATH_VOLTAGE);
         qtmu->ConnectCalBusPath(slot, channel);
         qtmu->WaituSec(2 * QTMU_RELAY_DELAY);
         // Set signal levels
         qtmu->SetVol(slot, channel, QTMU_CHECKER_STOP_ECL_DELAY_VOL);
         qtmu->SetVolHyst(slot, channel, QTMU_CHECKER_VOL_HYST);
         qtmu->SetVoh(slot, channel, QTMU_CHECKER_STOP_ECL_DELAY_VOH);
         qtmu->SetVohHyst(slot, channel, QTMU_CHECKER_VOH_HYST);

         // Set the measurement mode
         qtmu->SetPulseWidthMode(slot, channel, &PulseWidthParameters);

         qtmu->SetArmMode(slot, channel, &ArmParameters);
         qtmu->SetStartECLDelay(slot, channel, 0);
         qtmu->SetStopECLDelay(slot, channel, 0);
         qtmu->WaituSec(QTMU_RELAY_DELAY);
         // Start the measurement
         qtmu->Start(slot, channel);
         // and now start the self-test waveform
         StartSelfTestWaveform(slot, QTMU_CHECKER_SELF_TEST_PERIOD);
         // Wait a while to make sure the measurement has completed
         qtmu->WaituSec(int (QTMU_CHECKER_SELF_TEST_PERIOD * 1.0E6 * 25));
         // Stop the self test waveform
         StopSelfTestWaveform(slot);
         // Make sure the measurement has completed
         qtmu->MeasurementStatus(slot, channel, &done);

         pw_no_delay = 0.0;

         if (done) {
            // Read the measured value and the number of measurements obtained
            qtmu->ReadMeasurements(slot, channel, &num_measurements,
                                   &event_count, &measured_value);

            // Test the results if we got the expected number of measurements
            if (num_measurements) {
               if (num_measurements == 1) {
                  pw_no_delay = *measured_value;
               }

            }
            if (measured_value) {
               delete[]measured_value;
               measured_value = NULL;
            }

            if (event_count) {
               delete[]event_count;
               event_count = NULL;
            }
         }

         qtmu->SetStopECLDelay(slot, channel,
                               QTMU_CHECKER_STOP_ECL_DELAY_TIME);
         // Start the measurement
         qtmu->Start(slot, channel);
         // and now start the self-test waveform
         StartSelfTestWaveform(slot, QTMU_CHECKER_SELF_TEST_PERIOD);
         // Wait a while to make sure the measurement has completed
         qtmu->WaituSec(int (QTMU_CHECKER_SELF_TEST_PERIOD * 1.0E6 * 10));

         // Make sure the measurement has completed
         qtmu->MeasurementStatus(slot, channel, &done);

         pw_with_delay = 0.0;

         if (done) {
            // Read the measured value and the number of measurements obtained
            qtmu->ReadMeasurements(slot, channel, &num_measurements,
                                   &event_count, &measured_value);

            // Test the results if we got the expected number of measurements
            if (num_measurements) {
               if (num_measurements == 1) {
                  pw_with_delay = *measured_value;
               }

            }
            if (measured_value) {
               delete[]measured_value;
               measured_value = NULL;
            }

            if (event_count) {
               delete[]event_count;
               event_count = NULL;
            }
         }
         // qtmu->SetStopECLDelay(slot, channel, 0);
         ecl_delay = pw_with_delay - pw_no_delay;

         pass &=
             tester->DLog(QTMU_CHECKER_STOP_ECL_DELAY_TEST_NUMBER +
                          (channel * 100), "Stop ECL delay ", ecl_delay,
                          QTMU_CHECKER_MIN_STOP_ECL_DELAY,
                          QTMU_CHECKER_MAX_STOP_ECL_DELAY, U_ns, msg, slot,
                          channel);


         all_pass &= pass;
//*********************************************
//THIS SECTION IS FOR TROUBLE SHOOTING
//option (1) ^ Pass (1) = 0
//option (0) ^ Pass (0) = 0
//Debug = by default = False

         debug = tester->GetParmBool("DEBUG_LOOP");
         option = tester->GetParmBool("TEST_OPTION");
         option_loop = option ^ pass;
         if (!option_loop) {
            while (debug) {
               qtmu->Start(slot, channel);
               //  Make a period measurement to verify connectivite
               StartSelfTestWaveform(slot, QTMU_CHECKER_SELF_TEST_PERIOD);
            }
         }
//*********************************************    
         qtmu->SetStopECLDelay(slot, channel, 0);
         StopSelfTestWaveform(slot);
         // Disconnect the path from the calbus
         qtmu->DisconnectPath(slot, channel);
         qtmu->WaituSec(QTMU_RELAY_DELAY);
      }
   }

   // log result
   const char *testName = QTMU_CHECKER_STOP_ECL_DELAY_TEST_NAME;
   if (!all_pass) {
      tester->DLogFailMessage(slot, 0, AUTONUM, testName, "FAILED");
   } else {
      tester->DLogTestMessage(0, "Slot %d - %s PASSED", slot, testName);
   }

   return all_pass ? true : false;
}


//---------------------------------------------------------------------------------------------------------------------
// UTILITY FUNCTIONS
//---------------------------------------------------------------------------------------------------------------------
void DisqualifyTMU(unsigned int tmu)
{
   eQtmuFilter filter;
   eQtmuPath path;
   unsigned int channel;
   unsigned int start_channel;
   unsigned int end_channel;
   unsigned int trigger;
   unsigned int start_trigger;
   unsigned int end_trigger;

   if (tmu == QTMU_TMUA) {
      start_channel = QTMU_SIGNAL1_A;
      end_channel = QTMU_SIGNAL2_B;
      start_trigger = QTMU_TRIGGER1;
      end_trigger = QTMU_TRIGGER2;
   } else {
      start_channel = QTMU_SIGNAL3_A;
      end_channel = QTMU_SIGNAL4_B;
      start_trigger = QTMU_TRIGGER3;
      end_trigger = QTMU_TRIGGER4;
   }

   for (channel = start_channel; channel <= end_channel; channel++) {
      DirectPathConnectivity[channel] = false;
      for (path = IndirectPath; path <= BufferedPath_100V; path++) {
         for (filter = Filter100KHz; filter <= Filter10MHz; filter++) {
            FilteredPathConnectivity[channel][path][filter] = false;
         }
      }
   }

   for (trigger = start_trigger; trigger <= end_trigger; trigger++) {
      DirectPathConnectivity[trigger] = false;
      for (path = IndirectPath; path <= BufferedPath_100V; path++) {
         for (filter = Filter100KHz; filter <= Filter10MHz; filter++) {
            FilteredPathConnectivity[trigger][path][filter] = false;
         }
      }
   }

   tmu_present[tmu] = false;
}

bool ConnectAvailableChannels(unsigned int slot, eQtmuPath path,
                              eQtmuFilter filter)
{

   unsigned int channel;
   bool ConnectionAvailable = false;

   if (path == DirectPath) {
      for (channel = QTMU_SIGNAL1_A;
           channel <= QTMU_SIGNAL_INPUTS_PER_BOARD; channel++) {
         if (DirectPathConnectivity[channel]) {
            qtmu->ConnectDirectPath(slot, channel, FilterNotSpecified,
                                    QTMU_MIN_DIRECT_PATH_VOLTAGE,
                                    QTMU_MAX_DIRECT_PATH_VOLTAGE);
            ConnectionAvailable = true;
         }
      }
   } else {
      for (channel = QTMU_SIGNAL1_A;
           channel <= QTMU_SIGNAL_INPUTS_PER_BOARD; channel++) {
         if (FilteredPathConnectivity[channel][path][filter]) {
            switch (path) {
            case IndirectPath:
               qtmu->ConnectDirectPath(slot, channel, filter,
                                       QTMU_MIN_DIRECT_PATH_VOLTAGE,
                                       QTMU_MAX_DIRECT_PATH_VOLTAGE);
               break;
            case BufferedPath_25V:
               qtmu->ConnectBufferedPath(slot, channel, filter,
                                         QTMU_MIN_BUFFERED_PATH_25V_VOLTAGE,
                                         QTMU_MAX_BUFFERED_PATH_25V_VOLTAGE);
               break;
            case BufferedPath_100V:
            default:
               qtmu->ConnectBufferedPath(slot, channel, filter,
                                         QTMU_MIN_BUFFERED_PATH_100V_VOLTAGE,
                                         QTMU_MAX_BUFFERED_PATH_100V_VOLTAGE);
               break;
            }
            ConnectionAvailable = true;
         }
      }
   }

   return ConnectionAvailable;

}


bool FindSignalInputForTrigger(unsigned int trigger, unsigned int *signal,
                               eQtmuPath * path, eQtmuFilter * filter)
{
   eQtmuPath Path;
   eQtmuFilter Filter;
   // Find the first signal input associated with the desired trigger
   *signal = (trigger - QTMU_SIGNAL_INPUTS_PER_BOARD) * 2 - 1;

   // Search all signal inputs associated with this trigger
   for (; *signal <= (trigger - QTMU_SIGNAL_INPUTS_PER_BOARD) * 2;
        *signal++) {
      // Check if the direct input connection is ok
      if (DirectPathConnectivity[*signal]) {
         *path = DirectPath;
         *filter = FilterNotSpecified;
         return true;
      } else {
         // No direct connection availble...
         // Search for a filtered connection
         for (Path = IndirectPath; Path <= BufferedPath_100V; Path++) {
            for (Filter = Filter100KHz; Filter <= Filter10MHz; Filter++) {
               if (FilteredPathConnectivity[*signal][Path][Filter]) {
                  *path = Path;
                  *filter = Filter;
                  return true;
               }
            }
         }
      }
   }

   // No luck. All connections associated with this trigger have no connectivity
   return false;
}


void SelfTestPeriodMeasurement(UINT slot, UINT channel, bool * done,
                               unsigned int *num_measurements,
                               double **measured_value,
                               unsigned int trigger, double vtrig)
{
   QtmuArmParameters ArmParameters;
   QtmuPeriodParameters PeriodParameters;
   unsigned long *event_count = NULL;

   // Set up arming mode for this test measurement
   if (trigger) {
      ArmParameters.ArmingMode = ArmTriggerPath;
      ArmParameters.ArmingParameters.ArmTriggerParameters.TriggerChannel =
          trigger;
      ArmParameters.ArmingParameters.ArmTriggerParameters.ArmingEdge =
          RisingEdge;
      //   ArmParameters.ArmingParameters.ArmTriggerParameters.ArmWindowMode  = ArmWindowNotSelected;    
   } else {
      ArmParameters.ArmingMode = ArmImmediate;
   }

   ArmParameters.TimeDelay = 0.0;
   ArmParameters.EventDelay = 0;

   // Set up measurement parameters
   PeriodParameters.StartEdge = RisingEdge;
   PeriodParameters.StartThreshold = Voh;
   PeriodParameters.MuxMode = false;
   //PeriodParameters.EventsPerSample = 1;
   PeriodParameters.EventsPerSample = 1000;
   PeriodParameters.Samples = 1;

   // Set up the measurement
   qtmu->SetArmMode(slot, channel, &ArmParameters);
   if (trigger) {
      qtmu->SetVtrig(slot, trigger, vtrig);
      qtmu->SetTrigHyst(slot, trigger, QTMU_CHECKER_VTRIG_HYST);
   }

   qtmu->SetVoh(slot, channel, QTMU_MAX_DIRECT_PATH_VOLTAGE / 2.0);
   qtmu->SetVohHyst(slot, channel, QTMU_CHECKER_VOH_HYST);
   qtmu->SetVol(slot, channel, -QTMU_MAX_DIRECT_PATH_VOLTAGE / 2.0);
   qtmu->SetVolHyst(slot, channel, QTMU_CHECKER_VOH_HYST);
   qtmu->SetPeriodMode(slot, channel, &PeriodParameters);
   qtmu->Start(slot, channel);
   StartSelfTestWaveform(slot, QTMU_CHECKER_SELF_TEST_PERIOD);
   // Wait enough time for the measurement to complete
   qtmu->
       WaituSec(int
                (QTMU_CHECKER_SELF_TEST_PERIOD * 1.0E6 *
                 PeriodParameters.EventsPerSample) * 25);

   // Check if the measurement has finished
   qtmu->MeasurementStatus(slot, channel, done);
   if (done) {
      // Read the measured value and the number of measurements obtained
      qtmu->SetDebugFlag(true);
      qtmu->ReadMeasurements(slot, channel, num_measurements, &event_count,
                             measured_value);
      qtmu->SetDebugFlag(false);

      if (event_count) {
         delete[]event_count;
         event_count = NULL;
      }
   }
   // Stop the self-test waveform
//  StopSelfTestWaveform(slot);
}

void DutSelfTestPeriodMeasurement(UINT slot, UINT channel, bool * done,
                                  unsigned int *num_measurements,
                                  double **measured_value,
                                  unsigned int trigger, double vtrig)
{
   QtmuArmParameters ArmParameters;
   QtmuPeriodParameters PeriodParameters;
   unsigned long *event_count = NULL;

   // Set up arming mode for this test measurement
   if (trigger) {
      ArmParameters.ArmingMode = ArmTriggerPath;
      ArmParameters.ArmingParameters.ArmTriggerParameters.TriggerChannel =
          trigger;
      ArmParameters.ArmingParameters.ArmTriggerParameters.ArmingEdge =
          RisingEdge;
      //   ArmParameters.ArmingParameters.ArmTriggerParameters.ArmWindowMode  = ArmWindowNotSelected;    
   } else {
      ArmParameters.ArmingMode = ArmImmediate;
   }

   ArmParameters.TimeDelay = 0.0;
   ArmParameters.EventDelay = 0;

   // Set up measurement parameters
   PeriodParameters.StartEdge = RisingEdge;
   PeriodParameters.StartThreshold = Voh;
   PeriodParameters.MuxMode = false;
   PeriodParameters.EventsPerSample = 1000;
   PeriodParameters.Samples = 1;

   // Set up the measurement
   qtmu->SetArmMode(slot, channel, &ArmParameters);
   if (trigger) {
      qtmu->SetVtrig(slot, trigger, QTMU_MAX_DIRECT_PATH_VOLTAGE / 5);
      qtmu->SetTrigHyst(slot, trigger, QTMU_CHECKER_VTRIG_HYST);
   }

   qtmu->SetVoh(slot, channel, QTMU_MAX_DIRECT_PATH_VOLTAGE / 5);
   qtmu->SetVohHyst(slot, channel, QTMU_CHECKER_VOH_HYST);
   qtmu->SetVol(slot, channel, 20.0);
   qtmu->SetVolHyst(slot, channel, QTMU_CHECKER_VOH_HYST);
   qtmu->SetPeriodMode(slot, channel, &PeriodParameters);
   qtmu->Start(slot, channel);


   // Start the self-test waveform
   StartSelfTestWaveform(slot, QTMU_CHECKER_SELF_TEST_PERIOD);
   // Wait enough time for the measurement to complete
   qtmu->
       WaituSec(int
                (QTMU_CHECKER_SELF_TEST_PERIOD * 1.0E6 *
                 PeriodParameters.EventsPerSample) * 25);

   // Check if the measurement has finished
   qtmu->MeasurementStatus(slot, channel, done);
   if (done) {
      // Read the measured value and the number of measurements obtained
      qtmu->ReadMeasurements(slot, channel, num_measurements, &event_count,
                             measured_value);

      if (event_count) {
         delete[]event_count;
         event_count = NULL;
      }
   }
   // Stop the self-test waveform
//  StopSelfTestWaveform(slot);
}


void StopSelfTestWaveform(UINT slot)
{
   qtmu->StopSelfTestWaveform(slot);
}

void StartSelfTestWaveform(UINT slot, double Period, double PulseWidth,
                           unsigned int NumberOfPulses)
{
   QtmuSelfTestWaveformParameters Waveform;

   Waveform.Source = SelfTestPulse;
   Waveform.DC_Mode = SelfTestHighCurrent;
   Waveform.Period = Period;
   Waveform.PulseWidth = PulseWidth;
   Waveform.NumberOfPulses = NumberOfPulses;

   qtmu->StartSelfTestWaveform(slot, &Waveform);
   // qtmu->SetRegister(slot, QTMU_MISC_RLYS, (unsigned short int) 0x4c0);
}

void StartBusSelfTestWaveform(UINT slot, double Period, double PulseWidth,
                              unsigned int NumberOfPulses)
{
   QtmuSelfTestWaveformParameters Waveform;

   Waveform.Source = SelfTestPulse;
   Waveform.DC_Mode = SelfTestHighCurrent;
   Waveform.Period = Period;
   Waveform.PulseWidth = PulseWidth;
   Waveform.NumberOfPulses = NumberOfPulses;

   qtmu->StartSelfTestWaveform(slot, &Waveform);
   qtmu->SetRegister(slot, 0x47, (unsigned short int) 0x39);    //C1_STRIGGER ON
   qtmu->SetRegister(slot, 0x46, (unsigned short int) 0xe79);   //C1_START&STOP ON 
   // qtmu->SetRegister(slot, 0x47, (unsigned short int) 0x39);  //C1_STRIGGER ON
   //  qtmu->SetRegister(slot, 0x46, (unsigned short int) 0xe40); //C1_START&STOP ON

   //  qtmu->SetRegister(slot, 0x46, (unsigned short int) 0x39); //C1_START&STOP ON 
   // qtmu->WaituSec(.004);
   //qtmu->SetRegister(slot, 0x46, (unsigned short int) 0xe40); //C1_START&STOP ON
}

void StartSelfTestWaveform(UINT slot, double Period)
{
   StartSelfTestWaveform(slot, Period, Period / 2.0);
}

void StartBusSelfTestWaveform(UINT slot, double Period)
{
   StartBusSelfTestWaveform(slot, Period, Period / 2.0);
}

//*****************************

void SelfTestPeriodMeasurement25Volt(UINT slot, UINT channel, bool * done,
                                     unsigned int *num_measurements,
                                     double **measured_value,
                                     unsigned int trigger, double vtrig)
{
   QtmuArmParameters ArmParameters;
   QtmuPeriodParameters PeriodParameters;
   unsigned long *event_count = NULL;

   // Set up arming mode for this test measurement
   if (trigger) {
      ArmParameters.ArmingMode = ArmTriggerPath;
      ArmParameters.ArmingParameters.ArmTriggerParameters.TriggerChannel =
          trigger;
      ArmParameters.ArmingParameters.ArmTriggerParameters.ArmingEdge =
          RisingEdge;
      //   ArmParameters.ArmingParameters.ArmTriggerParameters.ArmWindowMode  = ArmWindowNotSelected;    
   } else {
      ArmParameters.ArmingMode = ArmImmediate;
   }

   ArmParameters.TimeDelay = 0.0;
   ArmParameters.EventDelay = 0;

   // Set up measurement parameters
   PeriodParameters.StartEdge = RisingEdge;
   PeriodParameters.StartThreshold = Voh;
   PeriodParameters.MuxMode = false;
   PeriodParameters.EventsPerSample = 1000;
   PeriodParameters.Samples = 1;

   // Set up the measurement
   qtmu->SetArmMode(slot, channel, &ArmParameters);
   if (trigger) {
      qtmu->SetVtrig(slot, trigger, 7.5);
      qtmu->SetTrigHyst(slot, trigger, QTMU_CHECKER_VTRIG_HYST);
   }
   qtmu->SetVoh(slot, channel, 10.5);
   qtmu->SetVohHyst(slot, channel, 0.2);
   qtmu->SetVol(slot, channel, 2.5);    //24.5
   qtmu->SetVolHyst(slot, channel, 0.2);
   qtmu->SetPeriodMode(slot, channel, &PeriodParameters);
   qtmu->Start(slot, channel);

   // Start the self-test waveform
   StartSelfTestWaveformHighVolt(slot, QTMU_CHECKER_SELF_TEST_PERIOD);

   // Wait enough time for the measurement to complete
   qtmu->
       WaituSec(int
                (QTMU_CHECKER_SELF_TEST_PERIOD * 1.0E6 *
                 PeriodParameters.EventsPerSample) * 25);

   // Check if the measurement has finished
   qtmu->MeasurementStatus(slot, channel, done);
   if (done) {
      // Read the measured value and the number of measurements obtained
      qtmu->ReadMeasurements(slot, channel, num_measurements, &event_count,
                             measured_value);


      if (event_count) {
         delete[]event_count;
         event_count = NULL;
      }
   }
}

//****************************


void SelfTestPeriodMeasurement100Volt(UINT slot, UINT channel, bool * done,
                                      unsigned int *num_measurements,
                                      double **measured_value,
                                      unsigned int trigger, double vtrig)
{
   QtmuArmParameters ArmParameters;
   QtmuPeriodParameters PeriodParameters;
   unsigned long *event_count = NULL;

   // Set up arming mode for this test measurement
   if (trigger) {
      ArmParameters.ArmingMode = ArmTriggerPath;
      ArmParameters.ArmingParameters.ArmTriggerParameters.TriggerChannel =
          trigger;
      ArmParameters.ArmingParameters.ArmTriggerParameters.ArmingEdge =
          RisingEdge;
      //   ArmParameters.ArmingParameters.ArmTriggerParameters.ArmWindowMode  = ArmWindowNotSelected;    
   } else {
      ArmParameters.ArmingMode = ArmImmediate;
   }

   ArmParameters.TimeDelay = 0.0;
   ArmParameters.EventDelay = 0;

   // Set up measurement parameters
   PeriodParameters.StartEdge = RisingEdge;
   PeriodParameters.StartThreshold = Voh;
   PeriodParameters.MuxMode = false;
   PeriodParameters.EventsPerSample = 1000;
   PeriodParameters.Samples = 1;

   // Set up the measurement
   qtmu->SetArmMode(slot, channel, &ArmParameters);
   if (trigger) {
      qtmu->SetVtrig(slot, trigger, 7.5);
      qtmu->SetTrigHyst(slot, trigger, QTMU_CHECKER_VTRIG_HYST);
   }

   qtmu->SetVol(slot, channel, 5.0);
   qtmu->SetVohHyst(slot, channel, 0.5);
   qtmu->SetVoh(slot, channel, 10.0);
   qtmu->SetVolHyst(slot, channel, 0.5);
   qtmu->SetPeriodMode(slot, channel, &PeriodParameters);
   qtmu->Start(slot, channel);

   // Start the self-test waveform
   StartSelfTestWaveformHighVolt(slot, QTMU_CHECKER_SELF_TEST_PERIOD);
   // Wait enough time for the measurement to complete
   qtmu->
       WaituSec(int
                (QTMU_CHECKER_SELF_TEST_PERIOD * 1.0E6 *
                 PeriodParameters.EventsPerSample) * 25);

   // Check if the measurement has finished
   qtmu->MeasurementStatus(slot, channel, done);
   if (done) {
      // Read the measured value and the number of measurements obtained
      qtmu->ReadMeasurements(slot, channel, num_measurements, &event_count,
                             measured_value);

      if (event_count) {
         delete[]event_count;
         event_count = NULL;
      }
   }
   // Stop the self-test waveform
//  StopSelfTestWaveform(slot);
}

void StartSelfTestWaveformHighVolt(UINT slot, double Period,
                                   double PulseWidth,
                                   unsigned int NumberOfPulses)
{
   QtmuSelfTestWaveformParameters Waveform;

   Waveform.Source = SelfTestPulse;
   Waveform.DC_Mode = SelfTestHighVoltage;
   Waveform.Period = Period;
   Waveform.PulseWidth = PulseWidth;
   Waveform.NumberOfPulses = NumberOfPulses;

   qtmu->StartSelfTestWaveform(slot, &Waveform);
   // qtmu->SetRegister(slot, QTMU_MISC_RLYS, (unsigned short int) 0x4c0);
}

void StartSelfTestWaveformHighVolt(UINT slot, double Period)
{
   StartSelfTestWaveformHighVolt(slot, Period, Period / 2.0);
}


//****************************


void SelfTestPeriodMeasurementLowVolt(UINT slot, UINT channel, bool * done,
                                      unsigned int *num_measurements,
                                      double **measured_value,
                                      unsigned int trigger, double vtrig)
{
   QtmuArmParameters ArmParameters;
   QtmuPeriodParameters PeriodParameters;
   unsigned long *event_count = NULL;

   // Set up arming mode for this test measurement
   if (trigger) {
      ArmParameters.ArmingMode = ArmTriggerPath;
      ArmParameters.ArmingParameters.ArmTriggerParameters.TriggerChannel =
          trigger;
      ArmParameters.ArmingParameters.ArmTriggerParameters.ArmingEdge =
          RisingEdge;
//    ArmParameters.ArmingParameters.ArmTriggerParameters.ArmWindowMode  = ArmWindowNotSelected;    
   } else {
      ArmParameters.ArmingMode = ArmImmediate;
   }

   ArmParameters.TimeDelay = 0.0;
   ArmParameters.EventDelay = 0;

   // Set up measurement parameters
   PeriodParameters.StartEdge = RisingEdge;
   PeriodParameters.StartThreshold = Voh;
   PeriodParameters.MuxMode = false;
   PeriodParameters.EventsPerSample = 1000;
   PeriodParameters.Samples = 1;

   // Set up the measurement
   qtmu->SetArmMode(slot, channel, &ArmParameters);
   if (trigger) {
      qtmu->SetVtrig(slot, trigger, 2.5);
      qtmu->SetTrigHyst(slot, trigger, QTMU_CHECKER_VTRIG_HYST);
   }

   qtmu->SetVoh(slot, channel, 3.5);
   qtmu->SetVohHyst(slot, channel, QTMU_CHECKER_VOH_HYST);
   qtmu->SetVol(slot, channel, 1.5);
   qtmu->SetVolHyst(slot, channel, QTMU_CHECKER_VOH_HYST);
   qtmu->SetPeriodMode(slot, channel, &PeriodParameters);
   qtmu->Start(slot, channel);

   // Start the self-test waveform
   StartSelfTestWaveformLowVolt(slot, QTMU_CHECKER_SELF_TEST_PERIOD);


   // Wait enough time for the measurement to complete
   qtmu->
       WaituSec(int
                ((QTMU_CHECKER_SELF_TEST_PERIOD * 1.0E6 *
                  PeriodParameters.EventsPerSample) * 25));

   // Check if the measurement has finished
   qtmu->MeasurementStatus(slot, channel, done);
   if (done) {
      // Read the measured value and the number of measurements obtained
      qtmu->ReadMeasurements(slot, channel, num_measurements, &event_count,
                             measured_value);


      if (event_count) {
         delete[]event_count;
         event_count = NULL;
      }
   }
}

void StartSelfTestWaveformLowVolt(UINT slot, double Period,
                                  double PulseWidth,
                                  unsigned int NumberOfPulses)
{
   QtmuSelfTestWaveformParameters Waveform;

   Waveform.Source = SelfTestPulse;
   Waveform.DC_Mode = SelfTestLowVoltage;
   Waveform.Period = Period;
   Waveform.PulseWidth = PulseWidth;
   Waveform.NumberOfPulses = NumberOfPulses;

   qtmu->StartSelfTestWaveform(slot, &Waveform);
   // qtmu->SetRegister(slot, QTMU_MISC_RLYS, (unsigned short int) 0x4c0);
}

void StartSelfTestWaveformLowVolt(UINT slot, double Period)
{
   StartSelfTestWaveformLowVolt(slot, Period, Period / 2.0);
}

void BusSelfTestWaveformSwitchSelect(UINT slot, UINT channel)
{
   if (channel <= 2)
   {
      QtmuSetRegister(slot, 0x67, (unsigned short int) 0x90);   //tuch0ctrl  close start, stop 
      qtmu->SetRegister(slot, 0x11, (unsigned short int) 0xaa); //tmu bus trigger mux ON      
   }                            //trigger included
   else if (channel <= 4) {
      QtmuSetRegister(slot, 0x67, (unsigned short int) 0x9b4);  //tuch0ctrl open start, stop & trigger muxs
      QtmuSetRegister(slot, 0x7a, (unsigned short int) 0x90);   //tuch4ctr close start, stop
//                      qtmu->SetRegister(slot, 0x11, (unsigned short int) 0xaa); //tmu bus trigger mux OFF QTMU BUS TRG SEL
   } else if (channel <= 6) {
      QtmuSetRegister(slot, 0x7a, (unsigned short int) 0x9b4);  //tuch4ctr open start, stop, & trigger muxs
      QtmuSetRegister(slot, 0x167, (unsigned short int) 0x90);
//                      qtmu->SetRegister(slot, 0x11, (unsigned short int) 0xaa); //tmu bus trigger mux OFF
   } else if (channel <= 8) {
      QtmuSetRegister(slot, 0x167, (unsigned short int) 0x9b4); //90
      QtmuSetRegister(slot, 0x17a, (unsigned short int) 0x890);
//                      qtmu->SetRegister(slot, 0x11, (unsigned short int) 0xaa); //tmu bus trigger mux OFF
   }                            //trigger included

}


void BusSelfTestWaveformSelect(UINT slot, UINT channel)
{
   if (channel <= 2)
   {
      QtmuSetRegister(slot, 0x67, (unsigned short int) 0x890);  //tuch0ctrl  close start, stop, & trigger muxs 
      qtmu->SetRegister(slot, 0x11, (unsigned short int) 0xaf); //tmu bus trigger mux ON      
   }                            //trigger included
   else if (channel <= 4) {
      QtmuSetRegister(slot, 0x67, (unsigned short int) 0x9b4);  //tuch0ctrl open start, stop & trigger muxs
      QtmuSetRegister(slot, 0x7a, (unsigned short int) 0x890);  //tuch4ctr close start, stop, & trigger muxs
      qtmu->SetRegister(slot, 0x11, (unsigned short int) 0xaf); //tmu bus trigger mux ON QTMU BUS TRG SEL
   } else if (channel <= 6) {
      QtmuSetRegister(slot, 0x7a, (unsigned short int) 0x9b4);  //tuch4ctr open start, stop, & trigger muxs
      QtmuSetRegister(slot, 0x167, (unsigned short int) 0x890);
      qtmu->SetRegister(slot, 0x11, (unsigned short int) 0xfa); //tmu bus trigger mux ON
   } else if (channel <= 8) {
      QtmuSetRegister(slot, 0x167, (unsigned short int) 0x9b4); //90
      QtmuSetRegister(slot, 0x17a, (unsigned short int) 0x890);
      qtmu->SetRegister(slot, 0x11, (unsigned short int) 0xfa); //tmu bus trigger mux ON
   }                            //trigger included

}



// //---------------------------------------------------------------------------------------------------------------------
//// QtmuBusFrequencyTest
////---------------------------------------------------------------------------------------------------------------------
bool QtmuBusFrequencyTest(UINT slot)
{
   QtmuFrequencyParameters
       FrequencyParameters[QTMU_CHECKER_FREQUENCY_MEASUREMENT_MODES];
   QtmuArmParameters ArmParameters;
   StiFlashHeader eeprom;
   unsigned int channel;
   unsigned int num_measurements;
   unsigned int MeasurementMode;
   unsigned long wait_time;
   double frequency;
   double *measured_value;
   unsigned long *event_count = NULL;
   char msg[512];
   char *meas_msg[QTMU_CHECKER_FREQUENCY_MEASUREMENT_MODES] =
       { "Rising  VOH", "Rising  VOL", "Falling VOH", "Falling VOL" };
   char test_description[128];
   bool done;
   BOOL all_pass = TRUE;
   BOOL debug = TRUE;
   BOOL option = TRUE;
   BOOL option_loop = TRUE;
   bool tmubustest = true;
#define QTMP_PART_NUMBER_STRING     "974-1111"

   tmubustest = (qtmu->ReadEEPromHeader(slot, eeprom) == STISTATUS_OK);
   if (tmubustest)
      tmubustest =
          !strcmp(eeprom.GetPartNumber(), QTMP_PART_NUMBER_STRING);

   if (tmubustest) {
      // initial dlog
      tester->DLog(QTMU_CHECKER_BUS_FREQUENCY_TEST_NUMBER,
                   QTMU_CHECKER_BUS_FREQUENCY_TEST_NAME, TRUE, TRUE, TRUE,
                   U_BOOL, "", slot, 0);

      // Set measurement parameters
      // Rising edge, VOH, large number of periods per sample
      FrequencyParameters[0].StartEdge = RisingEdge;
      FrequencyParameters[0].StartThreshold = Voh;
      FrequencyParameters[0].MuxMode = false;
      FrequencyParameters[0].EventsPerSample =
          QTMU_CHECKER_FREQUENCY_EVENTS_PER_SAMPLE;
      FrequencyParameters[0].Samples = 1;
      // Rising edge, VOL, large number of periods per sample
      FrequencyParameters[1].StartEdge = RisingEdge;
      FrequencyParameters[1].StartThreshold = Vol;
      FrequencyParameters[1].MuxMode = false;
      FrequencyParameters[1].EventsPerSample =
          QTMU_CHECKER_FREQUENCY_EVENTS_PER_SAMPLE;
      FrequencyParameters[1].Samples = 1;
      // Falling edge, VOH, large number of periods per sample
      FrequencyParameters[2].StartEdge = FallingEdge;
      FrequencyParameters[2].StartThreshold = Voh;
      FrequencyParameters[2].MuxMode = false;
      FrequencyParameters[2].EventsPerSample =
          QTMU_CHECKER_FREQUENCY_EVENTS_PER_SAMPLE;
      FrequencyParameters[2].Samples = 1;
      // Falling edge, VOL, large number of periods per sample
      FrequencyParameters[3].StartEdge = FallingEdge;
      FrequencyParameters[3].StartThreshold = Vol;
      FrequencyParameters[3].MuxMode = false;
      FrequencyParameters[3].EventsPerSample =
          QTMU_CHECKER_FREQUENCY_EVENTS_PER_SAMPLE;
      FrequencyParameters[3].Samples = 1;

      // Set the arming mode parameters that we want to test
      // CPU Trigger
      ArmParameters.ArmingMode = ArmNotSelected;
      // ArmParameters.ArmingParameters.ArmSelfParameters.ArmingThreshold = Voh;
      ArmParameters.TimeDelay = 0.0;
      ArmParameters.EventDelay = 0;

      QtmuForceAllTests();
      //// Loop for all signal inputs
      for (channel = QTMU_SIGNAL1_A;
           channel <= QTMU_SIGNAL_INPUTS_PER_BOARD; channel++) {
         // Test only those that passed the connectivity test
         if (DirectPathConnectivity[channel] || ForceAll) {
            sprintf(msg, "%s (ArmNotSelected)",
                    qtmu_channel_names[channel]);

            // Connect path to calbus
            qtmu->ConnectDirectPath(slot, channel, FilterNotSpecified,
                                    QTMU_MIN_DIRECT_PATH_VOLTAGE,
                                    QTMU_MAX_DIRECT_PATH_VOLTAGE);
            qtmu->WaituSec(2 * QTMU_RELAY_DELAY);

            qtmu->SetVol(slot, channel, QTMU_CHECKER_FREQUENCY_VOL);
            qtmu->SetVolHyst(slot, channel, QTMU_CHECKER_VOL_HYST);
            qtmu->SetVoh(slot, channel, QTMU_CHECKER_FREQUENCY_VOH);
            qtmu->SetVohHyst(slot, channel, QTMU_CHECKER_VOH_HYST);

            qtmu->SetArmMode(slot, channel, &ArmParameters);
            for (MeasurementMode = 0;
                 MeasurementMode <
                 QTMU_CHECKER_FREQUENCY_MEASUREMENT_MODES;
                 MeasurementMode++) {
               BOOL pass = TRUE;
               // Set the measurement mode
               qtmu->SetFrequencyMode(slot, channel,
                                      &FrequencyParameters
                                      [MeasurementMode]);
               //    if(MeasurementMode < 3)

               // Start the measurement
               qtmu->Start(slot, channel);
               BusSelfTestWaveformSelect(slot, channel);
               WaitmSec(20);
               // and now start the self-test waveform
               StartBusSelfTestWaveform(slot,
                                        QTMU_CHECKER_MUXED_MODE_PERIOD);
               wait_time =
                   int ((QTMU_CHECKER_FAST_SELF_TEST_PERIOD * 1.0E6 *
                         FrequencyParameters[MeasurementMode].
                         EventsPerSample) * 25);
               wait_time += wait_time / 10;
               if (wait_time < (1 << 16) - 1) {
                  qtmu->WaituSec(wait_time);
               } else {
                  WaitmSec(wait_time / 1000);
               }

               // Make sure the measurement has completed
               qtmu->MeasurementStatus(slot, channel, &done);
               frequency = 0.0;
               if (done) {
                  // Read the measured value and the number of measurements obtained
                  qtmu->ReadMeasurements(slot, channel, &num_measurements,
                                         &event_count, &measured_value);
                  // Test the results if we got the expected number of measurements
                  if (num_measurements) {
                     if (num_measurements == 1) {
                        frequency = *measured_value;
                     }
                     delete[]measured_value;
                  }
                  if (event_count)
                     delete[]event_count;
               }
               sprintf(test_description, "Frequency %s ",
                       meas_msg[MeasurementMode]);
               pass &=
                   tester->DLog(QTMU_CHECKER_BUS_FREQUENCY_TEST_NUMBER +
                                (channel * 100 + 1) + MeasurementMode,
                                test_description, frequency,
                                QTMU_CHECKER_MIN_FREQUENCY,
                                QTMU_CHECKER_MAX_FREQUENCY, U_MHz, msg,
                                slot, channel);

               all_pass &= pass;
//*********************************************
//THIS SECTION IS FOR TROUBLE SHOOTING
//option (1) ^ Pass (1) = 0
//option (0) ^ Pass (0) = 0
//Debug = by default = False

               debug = tester->GetParmBool("DEBUG_LOOP");
               option = tester->GetParmBool("TEST_OPTION");
               option_loop = option ^ pass;
               if (!option_loop) {
                  while (debug) {
                     qtmu->Start(slot, channel);
                     BusSelfTestWaveformSelect(slot, channel);
                     WaitmSec(20);
                     //  Make a period measurement to verify connectivity
                     StartBusSelfTestWaveform(slot,
                                              QTMU_CHECKER_MUXED_MODE_PERIOD);
                  }
               }
//*********************************************   

            }
            StopSelfTestWaveform(slot);
            // Disconnect the path from the calbus
            qtmu->DisconnectPath(slot, channel);
            qtmu->WaituSec(QTMU_RELAY_DELAY);
         }
      }

      // log result
      const char *testName =
          QTMU_CHECKER_BUS_FREQUENCY_TEST_NAME
          " TMU Bus Using Self Trigger (TED->Stop ACAM)";
      if (!all_pass) {
         tester->DLogFailMessage(slot, 0, AUTONUM, testName, "FAILED");
      } else {
         tester->DLogTestMessage(0, "Slot %d - %s PASSED", slot, testName);
      }

   } else {;
   };

   return all_pass ? true : false;
}


////---------------------------------------------------------------------------------------------------------------------
//// QtmuBusPeriodTest
////---------------------------------------------------------------------------------------------------------------------
bool QtmuBusPeriodTest(UINT slot)
{
   QtmuPeriodParameters
       PeriodParameters[QTMU_CHECKER_PERIOD_MEASUREMENT_MODES];
   QtmuArmParameters ArmParameters;
   StiFlashHeader eeprom;
   unsigned int channel;
   unsigned int num_measurements;
   unsigned int MeasurementMode;
   unsigned long wait_time;
   double period;
   double *measured_value;
   unsigned long *event_count = NULL;
   char msg[512];
   char *meas_msg[QTMU_CHECKER_PERIOD_MEASUREMENT_MODES] =
       { "Rising  VOH", "Rising  VOL", "Falling VOH", "Falling VOL" };
   char test_description[128];
   bool done;
   BOOL all_pass = TRUE;
   BOOL debug = TRUE;
   BOOL option = TRUE;
   BOOL option_loop = TRUE;
   bool tmubustest = true;
#define QTMP_PART_NUMBER_STRING     "974-1111"

   tmubustest = (qtmu->ReadEEPromHeader(slot, eeprom) == STISTATUS_OK);
   if (tmubustest)
      tmubustest =
          !strcmp(eeprom.GetPartNumber(), QTMP_PART_NUMBER_STRING);

   if (tmubustest) {
      // initial dlog
      tester->DLog(QTMU_CHECKER_BUS_PERIOD_TEST_NUMBER,
                   QTMU_CHECKER_BUS_PERIOD_TEST_NAME, TRUE, TRUE, TRUE,
                   U_BOOL, "", slot, 0);

      // Set measurement parameters
      // Rising edge, VOH, large number of periods per sample
      PeriodParameters[0].StartEdge = RisingEdge;
      PeriodParameters[0].StartThreshold = Voh;
      PeriodParameters[0].MuxMode = false;
      PeriodParameters[0].EventsPerSample =
          QTMU_CHECKER_PERIOD_EVENTS_PER_SAMPLE;
      PeriodParameters[0].Samples = 1;
      // Rising edge, VOL, large number of periods per sample
      PeriodParameters[1].StartEdge = RisingEdge;
      PeriodParameters[1].StartThreshold = Vol;
      PeriodParameters[1].MuxMode = false;
      PeriodParameters[1].EventsPerSample =
          QTMU_CHECKER_PERIOD_EVENTS_PER_SAMPLE;
      PeriodParameters[1].Samples = 1;
      // Falling edge, VOH, large number of periods per sample
      PeriodParameters[2].StartEdge = FallingEdge;
      PeriodParameters[2].StartThreshold = Voh;
      PeriodParameters[2].MuxMode = false;
      PeriodParameters[2].EventsPerSample =
          QTMU_CHECKER_PERIOD_EVENTS_PER_SAMPLE;
      PeriodParameters[2].Samples = 1;
      // Falling edge, VOL, large number of periods per sample
      PeriodParameters[3].StartEdge = FallingEdge;
      PeriodParameters[3].StartThreshold = Vol;
      PeriodParameters[3].MuxMode = false;
      PeriodParameters[3].EventsPerSample =
          QTMU_CHECKER_PERIOD_EVENTS_PER_SAMPLE;
      PeriodParameters[3].Samples = 1;

      // Set the arming mode parameters that we want to test
      // CPU Trigger
      ArmParameters.ArmingMode = ArmNotSelected;
      // ArmParameters.ArmingParameters.ArmSelfParameters.ArmingThreshold = Voh;
      ArmParameters.TimeDelay = 0.0;
      ArmParameters.EventDelay = 0;

      QtmuForceAllTests();
      // Loop for all signal inputs
      for (channel = QTMU_SIGNAL1_A;
           channel <= QTMU_SIGNAL_INPUTS_PER_BOARD; channel++) {
         // Test only those that passed the connectivity test
         if (DirectPathConnectivity[channel] || ForceAll) {
            sprintf(msg, "%s (ArmNotSelected)",
                    qtmu_channel_names[channel]);

            // Connect path to calbus
            qtmu->ConnectDirectPath(slot, channel, FilterNotSpecified,
                                    QTMU_MIN_DIRECT_PATH_VOLTAGE,
                                    QTMU_MAX_DIRECT_PATH_VOLTAGE);
            qtmu->WaituSec(2 * QTMU_RELAY_DELAY);
            // Set signal levels
            qtmu->SetVol(slot, channel, QTMU_CHECKER_PERIOD_VOL);
            qtmu->SetVolHyst(slot, channel, QTMU_CHECKER_VOL_HYST);
            qtmu->SetVoh(slot, channel, QTMU_CHECKER_PERIOD_VOH);
            qtmu->SetVohHyst(slot, channel, QTMU_CHECKER_VOH_HYST);
            qtmu->SetArmMode(slot, channel, &ArmParameters);

            for (MeasurementMode = 0;
                 MeasurementMode < QTMU_CHECKER_PERIOD_MEASUREMENT_MODES;
                 MeasurementMode++) {
               BOOL pass = TRUE;
               // Set the measurement mode
               qtmu->SetPeriodMode(slot, channel,
                                   &PeriodParameters[MeasurementMode]);
               // Start the measurement
               qtmu->Start(slot, channel);
               BusSelfTestWaveformSelect(slot, channel);
               WaitmSec(20);
               // and now start the self-test waveform
               StartBusSelfTestWaveform(slot,
                                        QTMU_CHECKER_MUXED_MODE_PERIOD);
               // Wait a while to make sure the measurement has completed
               wait_time =
                   int ((QTMU_CHECKER_FAST_SELF_TEST_PERIOD * 1.0E6 *
                         PeriodParameters[MeasurementMode].
                         EventsPerSample) * 25);
               wait_time += wait_time / 10;
               if (wait_time < (1 << 16) - 1) {
                  qtmu->WaituSec(wait_time);
               } else {
                  WaitmSec(wait_time / 1000);
               }

               // Make sure the measurement has completed
               qtmu->MeasurementStatus(slot, channel, &done);
               period = 0.0;

               if (done) {
                  // Read the measured value and the number of measurements obtained
                  qtmu->ReadMeasurements(slot, channel, &num_measurements,
                                         &event_count, &measured_value);

                  // Test the results if we got the expected number of measurements
                  if (num_measurements) {
                     if (num_measurements == 1) {
                        period = *measured_value;
                     }
                     delete[]measured_value;
                  }
                  if (event_count)
                     delete[]event_count;
               }
               sprintf(test_description, "Period %s ",
                       meas_msg[MeasurementMode]);
               pass &=
                   tester->DLog(QTMU_CHECKER_BUS_PERIOD_TEST_NUMBER +
                                (channel * 100 + 1) + MeasurementMode,
                                test_description, period,
                                QTMU_CHECKER_MIN_PERIOD,
                                QTMU_CHECKER_MAX_PERIOD, U_ns, msg, slot,
                                channel);


               all_pass &= pass;
//*********************************************
//THIS SECTION IS FOR TROUBLE SHOOTING
//option (1) ^ Pass (1) = 0
//option (0) ^ Pass (0) = 0
//Debug = by default = False

               debug = tester->GetParmBool("DEBUG_LOOP");
               option = tester->GetParmBool("TEST_OPTION");
               option_loop = option ^ pass;
               if (!option_loop) {
                  while (debug) {
                     qtmu->SetPeriodMode(slot, channel,
                                         &PeriodParameters
                                         [MeasurementMode]);
                     // Start the measurement
                     qtmu->Start(slot, channel);
                     BusSelfTestWaveformSelect(slot, channel);
                     WaitmSec(20);
                     StartBusSelfTestWaveform(slot,
                                              QTMU_CHECKER_MUXED_MODE_PERIOD);
                  }
               }
//*********************************************   

            }
            StopSelfTestWaveform(slot);
            // Disconnect the path from the calbus
            qtmu->DisconnectPath(slot, channel);
            qtmu->WaituSec(QTMU_RELAY_DELAY);
         }
      }

      // log result
      const char *testName =
          QTMU_CHECKER_BUS_PERIOD_TEST_NAME
          " TMU Bus Using Self Trigger (TED->Stop ACAM)";
      if (!all_pass) {
         tester->DLogFailMessage(slot, 0, AUTONUM, testName, "FAILED");
      } else {
         tester->DLogTestMessage(0, "Slot %d - %s PASSED", slot, testName);
      }

   } else {;
   }
   return all_pass ? true : false;
}


////---------------------------------------------------------------------------------------------------------------------
//// QtmuBusDutyCycleTest
////---------------------------------------------------------------------------------------------------------------------
bool QtmuBusDutyCycleTest(UINT slot)
{
   QtmuDutyCycleParameters
       DutyCycleParameters[QTMU_CHECKER_DUTY_CYCLE_MEASUREMENT_MODES];
   QtmuArmParameters ArmParameters;
   StiFlashHeader eeprom;
   unsigned int channel;
   unsigned int num_measurements;
   unsigned int MeasurementMode;
   unsigned long wait_time;
   double duty_cycle;
   double duty_cycle_min;
   double duty_cycle_max;
   double *measured_value;
   unsigned long *event_count = NULL;
   char msg[512];
   char *meas_msg[QTMU_CHECKER_DUTY_CYCLE_MEASUREMENT_MODES] =
       { "Rising  VOH", "Rising  VOL", "Falling VOH", "Falling VOL" };
   char test_description[128];
   bool done;
   BOOL all_pass = TRUE;
   BOOL debug = TRUE;
   BOOL option = TRUE;
   BOOL option_loop = TRUE;
   bool tmubustest = true;
#define QTMP_PART_NUMBER_STRING     "974-1111"

   tmubustest = (qtmu->ReadEEPromHeader(slot, eeprom) == STISTATUS_OK);
   if (tmubustest)
      tmubustest =
          !strcmp(eeprom.GetPartNumber(), QTMP_PART_NUMBER_STRING);

   if (tmubustest) {
      tester->DLog(QTMU_CHECKER_BUS_DUTY_CYCLE_TEST_NUMBER,
                   QTMU_CHECKER_BUS_DUTY_CYCLE_TEST_NAME, TRUE, TRUE, TRUE,
                   U_BOOL, "", slot, 0);
      // Rising edge, VOH, large number of periods per sample
      DutyCycleParameters[0].StartEdge = RisingEdge;
      DutyCycleParameters[0].StartThreshold = Voh;
      DutyCycleParameters[0].MuxMode = false;
      DutyCycleParameters[0].EventsPerSample =
          QTMU_CHECKER_DUTY_CYCLE_EVENTS_PER_SAMPLE;
      DutyCycleParameters[0].Samples = 1;
      // Rising edge, VOL, large number of periods per sample
      DutyCycleParameters[1].StartEdge = RisingEdge;
      DutyCycleParameters[1].StartThreshold = Vol;
      DutyCycleParameters[1].MuxMode = false;
      DutyCycleParameters[1].EventsPerSample =
          QTMU_CHECKER_DUTY_CYCLE_EVENTS_PER_SAMPLE;
      DutyCycleParameters[1].Samples = 1;
      // Falling edge, VOH, large number of periods per sample
      DutyCycleParameters[2].StartEdge = FallingEdge;
      DutyCycleParameters[2].StartThreshold = Voh;
      DutyCycleParameters[2].MuxMode = false;
      DutyCycleParameters[2].EventsPerSample =
          QTMU_CHECKER_DUTY_CYCLE_EVENTS_PER_SAMPLE;
      DutyCycleParameters[2].Samples = 1;
      // Falling edge, VOL, large number of periods per sample
      DutyCycleParameters[3].StartEdge = FallingEdge;
      DutyCycleParameters[3].StartThreshold = Vol;
      DutyCycleParameters[3].MuxMode = false;
      DutyCycleParameters[3].EventsPerSample =
          QTMU_CHECKER_DUTY_CYCLE_EVENTS_PER_SAMPLE;
      DutyCycleParameters[3].Samples = 1;

      // Set the arming mode parameters that we want to test
      // CPU Trigger
      ArmParameters.ArmingMode = ArmNotSelected;
//  ArmParameters.ArmingParameters.ArmSelfParameters.ArmingThreshold = Voh;
      ArmParameters.TimeDelay = 0.0;
      ArmParameters.EventDelay = 0;

      QtmuForceAllTests();
      // Loop for all signal inputs
      for (channel = QTMU_SIGNAL1_A;
           channel <= QTMU_SIGNAL_INPUTS_PER_BOARD; channel++) {
         // Test only those that passed the connectivity test
         if (DirectPathConnectivity[channel] || ForceAll) {
            sprintf(msg, "%s (ArmNotSelected)",
                    qtmu_channel_names[channel]);

            // Connect path to calbus
            qtmu->ConnectDirectPath(slot, channel, FilterNotSpecified,
                                    QTMU_MIN_DIRECT_PATH_VOLTAGE,
                                    QTMU_MAX_DIRECT_PATH_VOLTAGE);
            qtmu->WaituSec(2 * QTMU_RELAY_DELAY);
            // Set signal levels
            qtmu->SetVol(slot, channel, QTMU_CHECKER_DUTY_CYCLE_VOL);
            qtmu->SetVolHyst(slot, channel, QTMU_CHECKER_VOL_HYST);
            qtmu->SetVoh(slot, channel, QTMU_CHECKER_DUTY_CYCLE_VOH);
            qtmu->SetVohHyst(slot, channel, QTMU_CHECKER_VOH_HYST);
            qtmu->SetArmMode(slot, channel, &ArmParameters);

            for (MeasurementMode = 0;
                 MeasurementMode <
                 QTMU_CHECKER_DUTY_CYCLE_MEASUREMENT_MODES;
                 MeasurementMode++) {
               BOOL pass = TRUE;
               // Set the measurement mode
               qtmu->SetDutyCycleMode(slot, channel,
                                      &DutyCycleParameters
                                      [MeasurementMode]);

               // Start the measurement
               qtmu->Start(slot, channel);
               BusSelfTestWaveformSelect(slot, channel);
               WaitmSec(20);
               // and now start the self-test waveform
               StartBusSelfTestWaveform(slot,
                                        QTMU_CHECKER_MUXED_MODE_PERIOD);
               //      StartBusSelfTestWaveform(slot, QTMU_CHECKER_SELF_TEST_PERIOD);

               // Wait a while to make sure the measurement has completed
               wait_time =
                   int ((QTMU_CHECKER_SELF_TEST_PERIOD * 1.0E6 *
                         DutyCycleParameters[MeasurementMode].
                         EventsPerSample) * 25);
               wait_time += wait_time / 10;
               if (wait_time < (1 << 16) - 1) {
                  qtmu->WaituSec(wait_time);
               } else {
                  WaitmSec(wait_time / 10000);
               }
               // Make sure the measurement has completed
               qtmu->MeasurementStatus(slot, channel, &done);
               duty_cycle = 0.0;

               if (done) {
                  // Read the measured value and the number of measurements obtained
                  qtmu->ReadMeasurements(slot, channel, &num_measurements,
                                         &event_count, &measured_value);

                  // Test the results if we got the expected number of measurements
                  if (num_measurements) {
                     if (num_measurements == 1) {
                        duty_cycle = *measured_value;
                     }
                     delete[]measured_value;
                  }
                  if (event_count)
                     delete[]event_count;
               }
               if (DutyCycleParameters[MeasurementMode].StartEdge ==
                   RisingEdge) {
                  duty_cycle_min =
                      QTMU_CHECKER_MIN_POSITIVE_DUTY_CYCLE_BUS;
                  duty_cycle_max =
                      QTMU_CHECKER_MAX_POSITIVE_DUTY_CYCLE_BUS;
               } else {
                  duty_cycle_min =
                      QTMU_CHECKER_MIN_NEGATIVE_DUTY_CYCLE_BUS;
                  duty_cycle_max =
                      QTMU_CHECKER_MAX_NEGATIVE_DUTY_CYCLE_BUS;
               }
               sprintf(test_description, "Duty cycle %s ",
                       meas_msg[MeasurementMode]);
               pass &=
                   tester->DLog(QTMU_CHECKER_BUS_DUTY_CYCLE_TEST_NUMBER +
                                (channel * 100 + 1) + MeasurementMode,
                                test_description, duty_cycle,
                                duty_cycle_min * 100.,
                                duty_cycle_max * 100., U_PERCENT, msg,
                                slot, channel);


               all_pass &= pass;
//*********************************************
//THIS SECTION IS FOR TROUBLE SHOOTING
//option (1) ^ Pass (1) = 0
//option (0) ^ Pass (0) = 0
//Debug = by default = False

               debug = tester->GetParmBool("DEBUG_LOOP");
               option = tester->GetParmBool("TEST_OPTION");
               option_loop = option ^ pass;
               if (!option_loop) {
                  while (debug) {
                     qtmu->SetDutyCycleMode(slot, channel,
                                            &DutyCycleParameters
                                            [MeasurementMode]);
                     // Start the measurement
                     qtmu->Start(slot, channel);
                     BusSelfTestWaveformSelect(slot, channel);
                     WaitmSec(20);
                     //  Make a period measurement to verify connectivite
                     StartBusSelfTestWaveform(slot,
                                              QTMU_CHECKER_MUXED_MODE_PERIOD);
                  }
               }
//*********************************************           


            }
            StopSelfTestWaveform(slot);
            // Disconnect the path from the calbus
            qtmu->DisconnectPath(slot, channel);
            qtmu->WaituSec(QTMU_RELAY_DELAY);
         }
      }

      // log result
      const char *testName =
          QTMU_CHECKER_BUS_DUTY_CYCLE_TEST_NAME
          " TMU Bus Using Self Trigger (TED->Stop ACAM)";
      if (!all_pass) {
         tester->DLogFailMessage(slot, 0, AUTONUM, testName, "FAILED");
      } else {
         tester->DLogTestMessage(0, "Slot %d - %s PASSED", slot, testName);
      }

   } else {;
   }
   return all_pass ? true : false;
}




////---------------------------------------------------------------------------------------------------------------------
////QtmuBusRiseTimeTest
////---------------------------------------------------------------------------------------------------------------------
bool QtmuBusRiseTimeTest(UINT slot)
{
   QtmuRiseParameters RiseParameters;
   StiFlashHeader eeprom;
   QtmuArmParameters ArmParameters[QTMU_CHECKER_RISE_TIME_ARMING_MODES];
//char *arm_msg[QTMU_CHECKER_RISE_TIME_ARMING_MODES] = { "CPU Arm", "VOH Arm", "VOL Arm" };
   // QtmuArmParameters ArmParameters;
   unsigned int channel;
   unsigned int num_measurements;
   unsigned int ArmingMode;
   unsigned int i;
   double *measured_value;
   unsigned long *event_count = NULL;
   double *rise_time;
   char rise_msg[32];
   char msg[512];
   bool done;
   BOOL all_pass = TRUE;
   BOOL debug = TRUE;
   BOOL option = TRUE;
   BOOL option_loop = TRUE;
   bool tmubustest = true;
#define QTMP_PART_NUMBER_STRING     "974-1111"

   tmubustest = (qtmu->ReadEEPromHeader(slot, eeprom) == STISTATUS_OK);
   if (tmubustest)
      tmubustest =
          !strcmp(eeprom.GetPartNumber(), QTMP_PART_NUMBER_STRING);

   if (tmubustest) {
      // initial dlog
      tester->DLog(QTMU_CHECKER_BUS_RISE_TIME_TEST_NUMBER,
                   QTMU_CHECKER_BUS_RISE_TIME_TEST_NAME, TRUE, TRUE, TRUE,
                   U_BOOL, "", slot, 0);
      // Set measurement parameters
      RiseParameters.Samples = QTMU_CHECKER_RISE_TIME_SAMPLES;
      rise_time = new double[QTMU_CHECKER_RISE_TIME_SAMPLES];
      // CPU trigger
// ArmParameters[0].ArmingMode = ArmImmediate;
      ArmParameters[0].ArmingMode = ArmNotSelected;
      ArmParameters[0].TimeDelay = 0.0;
      ArmParameters[0].EventDelay = 0;

      QtmuForceAllTests();
      // Loop for all signal inputs
      for (channel = QTMU_SIGNAL1_A;
           channel <= QTMU_SIGNAL_INPUTS_PER_BOARD; channel++) {
         // Test only those that passed the connectivity test
         if (DirectPathConnectivity[channel] || ForceAll) {
            sprintf(msg, "%s ", qtmu_channel_names[channel]);

            // Connect path to calbus
            qtmu->ConnectDirectPath(slot, channel, FilterNotSpecified,
                                    QTMU_MIN_DIRECT_PATH_VOLTAGE,
                                    QTMU_MAX_DIRECT_PATH_VOLTAGE);
            qtmu->WaituSec(2 * QTMU_RELAY_DELAY);
            //// Set signal levels
            qtmu->SetVol(slot, channel, QTMU_CHECKER_RISE_TIME_VOL);
            qtmu->SetVolHyst(slot, channel, QTMU_CHECKER_VOL_HYST);
            qtmu->SetVoh(slot, channel, QTMU_CHECKER_RISE_TIME_VOH);
            qtmu->SetVohHyst(slot, channel, QTMU_CHECKER_VOH_HYST);
            // Set the measurement mode
            qtmu->SetRiseMode(slot, channel, &RiseParameters);
            // Test every arming mode we want
            for (ArmingMode = 0; ArmingMode < 1; ArmingMode++) {
               BOOL pass = TRUE;
               for (i = 0; i < QTMU_CHECKER_RISE_TIME_SAMPLES; i++)
                  rise_time[i] = 0.0;
               //  sprintf(rise_msg, "Rise time (%s)", arm_msg[ArmingMode]);
               sprintf(rise_msg, "Rise time (TMU Arm)");
               qtmu->SetArmMode(slot, channel, &ArmParameters[ArmingMode]);
               // Start the measurement
               qtmu->Start(slot, channel);
               BusSelfTestWaveformSelect(slot, channel);
               //BusSelfTestWaveformSwitchSelect( slot, channel);
               qtmu->SetStopECLDelay(slot, channel, 4);
               WaitmSec(20);
               // and now start the self-test waveform
               StartBusSelfTestWaveform(slot,
                                        QTMU_CHECKER_MUXED_MODE_PERIOD);
               // Wait a while to make sure the measurement has completed
               qtmu->WaituSec(int (QTMU_CHECKER_SELF_TEST_PERIOD * 1.0E6) *
                              25);
               // Make sure the measurement has completed
               qtmu->MeasurementStatus(slot, channel, &done);
               pass &= (done ? TRUE : FALSE);

               if (done) {
                  // Read the measured value and the number of measurements obtained
                  qtmu->ReadMeasurements(slot, channel, &num_measurements,
                                         &event_count, &measured_value);

                  if (num_measurements == QTMU_CHECKER_RISE_TIME_SAMPLES) {
                     for (i = 0; i < num_measurements; i++) {
                        rise_time[i] = measured_value[i];
                     }
                  }
                  if (num_measurements) {
                     delete[]measured_value;
                  }
                  if (event_count)
                     delete[]event_count;
               }

               for (i = 0; i < QTMU_CHECKER_RISE_TIME_SAMPLES; i++) {
                  // Test the results if we got the expeceted number of measurements
                  pass &=
                      tester->DLog(QTMU_CHECKER_BUS_RISE_TIME_TEST_NUMBER +
                                   (channel * 100) +
                                   (ArmingMode *
                                    QTMU_CHECKER_RISE_TIME_ARMING_MODES) +
                                   (i + 1), rise_msg, rise_time[i],
                                   QTMU_CHECKER_MIN_RISE_TIME_DIRECT_BUS,
                                   QTMU_CHECKER_MAX_RISE_TIME_DIRECT_BUS,
                                   U_ns, msg, slot, channel);


                  all_pass &= pass;
//*********************************************
//THIS SECTION IS FOR TROUBLE SHOOTING
//option (1) ^ Pass (1) = 0
//option (0) ^ Pass (0) = 0
//Debug = by default = False

                  debug = tester->GetParmBool("DEBUG_LOOP");
                  option = tester->GetParmBool("TEST_OPTION");
                  option_loop = option ^ pass;
                  if (!option_loop) {
                     while (debug) {
                        qtmu->SetArmMode(slot, channel,
                                         &ArmParameters[ArmingMode]);
                        qtmu->Start(slot, channel);
                        BusSelfTestWaveformSelect(slot, channel);
                        WaitmSec(20);
                        StartBusSelfTestWaveform(slot,
                                                 QTMU_CHECKER_MUXED_MODE_PERIOD);
                     }
                  }
//*********************************************

               }

            }
            qtmu->SetStopECLDelay(slot, channel, 0);
            // Disconnect the path from the calbus
            StopSelfTestWaveform(slot);
            qtmu->DisconnectPath(slot, channel);
            qtmu->WaituSec(2 * QTMU_RELAY_DELAY);
         }
      }

      delete[]rise_time;

      // log result
      const char *testName =
          QTMU_CHECKER_BUS_RISE_TIME_TEST_NAME
          " TMU BUS (TED->Stop & Start ACAMs)";
      if (!all_pass) {
         tester->DLogFailMessage(slot, 0, AUTONUM, testName, "FAILED");
      } else {
         tester->DLogTestMessage(0, "Slot %d - %s PASSED", slot, testName);
      }

   } else {;
   }

   return all_pass ? true : false;
}



//-----------------------------------------------------------------------------------    
// SYNCBUS CLOCK & TRIGGER TEST
// Tests Syncbus clock signals at backplane LVDS transceivers by forcing Syncbus
// clock and trigger signal from FPGA and performing read-back via FPGA
// Trigger and Clock will be either logic High or Low
// -----------------------------------------------------------------------------------
bool QtmuSyncBusTest(UINT slot)
{
   char msg[512];
   BOOL pass = TRUE;
   BOOL pass_overall = TRUE;
   unsigned short write_en;
   unsigned short read_value;
   unsigned short expected_0 = 0x0000;
   unsigned short expected_1;

   // initial log
   tester->DLog(QTMU_CHECKER_SYNC_BUS_NUMBER, QTMU_CHECKER_SYNC_BUS_NAME,
                TRUE, TRUE, TRUE, U_BOOL, "", slot, 0);
   qtmu->SyncBusInit();
   //disable all synclk & sync trigger from backplance
   qtmu->SetRegister(slot, QTMU_SYNC_BUS_EN, (unsigned short) 0x0000);

   tester->DLogTestMessage(0, "Qtmu SyncBus CLOCK Test Started");

   for (int k = 0; k <= 7; k++) // line counter
   {
      if (k == 0)               // syncbus line 1
      {
         write_en = 0x0101;
         expected_1 = 0x0101;
      }
      if (k == 1)               // syncbus line 2
      {
         write_en = 0x0202;
         expected_1 = 0x0202;
      }
      if (k == 2)               // syncbus line 3
      {
         write_en = 0x0404;
         expected_1 = 0x0404;
      }
      if (k == 3) {
         write_en = 0x0808;
         expected_1 = 0x0808;
      }
      if (k == 4) {
         write_en = 0x1010;
         expected_1 = 0x1010;
      }
      if (k == 5) {
         write_en = 0x2020;
         expected_1 = 0x2020;
      }
      if (k == 6) {
         write_en = 0x4040;
         expected_1 = 0x4040;
      }
      if (k == 7)               // syncbus line 8
      {
         write_en = 0x8080;
         expected_1 = 0x8080;
      }
      //Test Sync Bus Trigger & Clock at logic LOW
      qtmu->SetRegister(slot, QTMU_SYNC_BUS_EN, write_en);
      //Turn OFF T3_FPGA_Sync_Clk & T3_FPGA_Sync_Trig
      qtmu->SetRegister(slot, QTMU_SYNC_TEST, (unsigned short) 0x0);
      qtmu->ReadRegister(slot, QTMU_SYNC_READ, &read_value);

      if ((expected_0 & read_value) != expected_0) {
         pass = false;
         sprintf(msg,
                 "QTMU Syn Bus Line %d    Expected  0x%.4X   Actual 0x%.4X ",
                 k + 1, expected_0, read_value);
         tester->DLogFailMessage(slot, 0, AUTONUM, "Sync Bus", msg);

//*********************************************
//THIS SECTION IS FOR TROUBLE SHOOTING

         pass = false;          // Set a Breakpoint here for troubleshooting

      }
//********************************************                                          
      pass_overall &= pass;

      //Test Sync Bus Trigger & Clock at logic High
      //Turn ON T3_FPGA_Sync_Clk & T3_FPGA_Sync_Trig
      qtmu->SetRegister(slot, QTMU_SYNC_TEST, (unsigned short) 0x101);
      qtmu->ReadRegister(slot, QTMU_SYNC_READ, &read_value);
      if (( /*expected_1 & */ read_value) != expected_1)
      {
         pass = false;
         sprintf(msg,
                 "QTMU Syn Bus Line %d    Expected  0x%.4X   Actual 0x%.4X ",
                 k + 1, expected_1, read_value);
         tester->DLogFailMessage(slot, 0, AUTONUM, "Sync Bus", msg);

//*********************************************
//THIS SECTION IS FOR TROUBLE SHOOTING

         pass = false;          // Set a Breakpoint here for troubleshooting

//*********************************************                 
      }

      pass_overall &= pass;

      //Turn OFF T3_FPGA_Sync_Clk & T3_FPGA_Sync_Trig
      qtmu->SetRegister(slot, QTMU_SYNC_TEST, (unsigned short) 0x000);
      //disable all synclk & sync trigger from backplance
      qtmu->SetRegister(slot, QTMU_SYNC_BUS_EN, (unsigned short) 0x0000);

   }


   // log result
   const char *testName = QTMU_CHECKER_SYNC_BUS_NAME " QTMU Sync Bus";
   if (!pass_overall) {
      tester->DLogFailMessage(slot, 0, AUTONUM, testName, "FAILED");
   } else {
      tester->DLogTestMessage(0, "Slot %d - %s PASSED", slot, testName);
   }

   return pass_overall ? true : false;
}




//---------------------------------------------------------------------------------------------------------------------
// QtmuStreamingTEDTest
// Adding 15% limit for this test
//---------------------------------------------------------------------------------------------------------------------
bool QtmuStreamingTEDTest(UINT slot)
{
   QtmuTEDParameters TEDParameters[QTMU_CHECKER_TED_MEASUREMENT_MODES];
   QtmuArmParameters ArmParameters;
   unsigned int channel;
   unsigned int num_measurements;
   unsigned int MeasurementMode;
   unsigned int i;
   unsigned long wait_time;
   double EdgeTime;
   double *measured_value;
   unsigned long *event_count = NULL;
   char msg[512];
   char *meas_msg[QTMU_CHECKER_TED_MEASUREMENT_MODES] =
       { "Rising  VOH", "Rising  VOL", "Falling VOH", "Falling VOL" };
   char test_description[128];
   bool done;
   BOOL all_pass = TRUE;
   BOOL debug = TRUE;
   BOOL option = TRUE;
   BOOL option_loop = TRUE;

   // initial dlog
   tester->DLog(QTMU_CHECKER_TED_TEST_NUMBER, QTMU_CHECKER_TED_TEST_NAME,
                TRUE, TRUE, TRUE, U_BOOL, "", slot, 0);

   // Set measurement parameters
   // Rising edge, VOH
   TEDParameters[0].Events = QTMU_CHECKER_TED_EVENTS;
   TEDParameters[0].TimeFormat = TimeRelative;
   // TEDParameters[0].TimeFormat      = TimeAbsolute;
   TEDParameters[0].StartEdge = RisingEdge;
   TEDParameters[0].Threshold = Voh;
   TEDParameters[0].MuxMode = false;
   TEDParameters[0].SynchronousMode = false;
   // Rising edge, VOL
   TEDParameters[1].Events = QTMU_CHECKER_TED_EVENTS;
   TEDParameters[1].TimeFormat = TimeRelative;
   TEDParameters[1].StartEdge = RisingEdge;
   TEDParameters[1].Threshold = Vol;
   TEDParameters[1].MuxMode = false;
   TEDParameters[1].SynchronousMode = false;
   // Falling edge, VOH
   TEDParameters[2].Events = QTMU_CHECKER_TED_EVENTS;
   TEDParameters[2].TimeFormat = TimeRelative;
   TEDParameters[2].StartEdge = FallingEdge;
   TEDParameters[2].Threshold = Voh;
   TEDParameters[2].MuxMode = false;
   TEDParameters[2].SynchronousMode = false;
   // Falling edge, VOL
   TEDParameters[3].Events = QTMU_CHECKER_TED_EVENTS;
   TEDParameters[3].TimeFormat = TimeRelative;
   TEDParameters[3].StartEdge = FallingEdge;
   TEDParameters[3].Threshold = Vol;
   TEDParameters[3].MuxMode = false;
   TEDParameters[3].SynchronousMode = false;

   // Set the arming mode parameters that we want to test
   // CPU Trigger
   ArmParameters.ArmingMode = ArmImmediate;
//  ArmParameters.ArmingMode = ArmSelf;
   ArmParameters.TimeDelay = 0.0;
   ArmParameters.EventDelay = 0;
   QtmuForceAllTests();
   // Loop for all signal inputs
   for (channel = QTMU_SIGNAL1_A; channel <= QTMU_SIGNAL_INPUTS_PER_BOARD;
        channel++) {
      // Test only those that passed the connectivity test
      if (DirectPathConnectivity[channel] || ForceAll) {
         sprintf(msg, "%s (Direct path, CPU Arm)",
                 qtmu_channel_names[channel]);

         // Connect path to calbus
         qtmu->ConnectDirectPath(slot, channel, FilterNotSpecified,
                                 QTMU_MIN_DIRECT_PATH_VOLTAGE,
                                 QTMU_MAX_DIRECT_PATH_VOLTAGE);
         qtmu->WaituSec(2 * QTMU_RELAY_DELAY);
         qtmu->ConnectCalBusPath(slot, channel);
         qtmu->WaituSec(2 * QTMU_RELAY_DELAY);
         // Set signal levels
         qtmu->SetVol(slot, channel, QTMU_CHECKER_TED_VOL);
         qtmu->SetVolHyst(slot, channel, QTMU_CHECKER_VOL_HYST);
         qtmu->SetVoh(slot, channel, QTMU_CHECKER_TED_VOH);
         qtmu->SetVohHyst(slot, channel, QTMU_CHECKER_VOH_HYST);

         qtmu->SetArmMode(slot, channel, &ArmParameters);

         for (MeasurementMode = 0;
              MeasurementMode < QTMU_CHECKER_TED_MEASUREMENT_MODES;
              MeasurementMode++) {
            BOOL pass = TRUE;
            StopSelfTestWaveform(slot);
            WaitmSec(5);
            // Set the measurement mode
            qtmu->SetTEDMode(slot, channel,
                             &TEDParameters[MeasurementMode]);
            // Start the measurement
            qtmu->Start(slot, channel);
            // and now start the self-test waveform
            StartSelfTestWaveform(slot, QTMU_CHECKER_SELF_TEST_PERIOD);
            // Wait a while to make sure the measurement has completed
            wait_time =
                int ((QTMU_CHECKER_SELF_TEST_PERIOD * 1.0E6 *
                      TEDParameters[MeasurementMode].Events / 2.0) * 25);
            wait_time += wait_time / 10;
            if (wait_time < (1 << 16) - 1) {
               qtmu->WaituSec(wait_time);
            } else {
               WaitmSec(wait_time / 1000);
            }
            // Make sure the measurement has completed
            qtmu->MeasurementStatus(slot, channel, &done);
            EdgeTime = 0.0;

            if (done) {
               // Read the measured value and the number of measurements obtained
               qtmu->ReadMeasurements(slot, channel, &num_measurements,
                                      &event_count, &measured_value);

               // Test the results if we got the expected number of measurements
               if (num_measurements) {
                  if (event_count[0] == QTMU_CHECKER_TED_EVENTS) {
                     for (i = 1; i < QTMU_CHECKER_TED_EVENTS; i++) {
                        //      for (i = 1; i < 50; i++){
                        EdgeTime = measured_value[i];

                        if ((i > 1)
                            &&
                            ((EdgeTime <
                              QTMU_CHECKER_MIN_TED_TIME - 0.6E-6)
                             || (EdgeTime >
                                 QTMU_CHECKER_MAX_TED_TIME + 0.6E-6)))
                           break;
                     }
                  }
                  delete[]measured_value;
               }
               if (event_count)
                  delete[]event_count;
            }
            sprintf(test_description, "Edge time %s ",
                    meas_msg[MeasurementMode]);
            pass &=
                tester->DLog(QTMU_CHECKER_TED_TEST_NUMBER +
                             (channel * 100 + 1) + MeasurementMode,
                             test_description, EdgeTime,
                             QTMU_CHECKER_MIN_TED_TIME,
                             QTMU_CHECKER_MAX_TED_TIME, U_us, msg, slot,
                             channel);

            all_pass &= pass;
//*********************************************
//THIS SECTION IS FOR TROUBLE SHOOTING
//option (1) ^ Pass (1) = 0
//option (0) ^ Pass (0) = 0
//Debug = by default = False

            debug = tester->GetParmBool("DEBUG_LOOP");
            option = tester->GetParmBool("TEST_OPTION");
            option_loop = option ^ pass;
            if (!option_loop) {
               while (debug) {
                  qtmu->SetArmMode(slot, channel, &ArmParameters);
                  qtmu->Start(slot, channel);
                  StartSelfTestWaveform(slot,
                                        QTMU_CHECKER_SELF_TEST_PERIOD);
               }
            }
//*********************************************   

         }
         StopSelfTestWaveform(slot);
         // Disconnect the path from the calbus
         qtmu->DisconnectPath(slot, channel);
         qtmu->WaituSec(QTMU_RELAY_DELAY);
      }
   }

   // log result
   const char *testName = QTMU_CHECKER_TED_TEST_NAME;
   if (!all_pass) {
      tester->DLogFailMessage(slot, 0, AUTONUM, testName, "FAILED");
   } else {
      tester->DLogTestMessage(0, "Slot %d - %s PASSED", slot, testName);
   }

   return all_pass ? true : false;
}


bool QtmuFrequencyCoarseTriggerDelayInFPGATest(UINT slot)
{
   QtmuFrequencyParameters
       FrequencyParameters[QTMU_CHECKER_FREQUENCY_MEASUREMENT_MODES];
   QtmuArmParameters ArmParameters;
   StiFlashHeader eeprom;
   bool board_detectA = true;
   bool board_detectB = true;
   bool board_detect_first = true;
   bool board_detect_second = true;
   bool board_detect = true;
   unsigned int channel;
   unsigned int num_measurements;
   unsigned int MeasurementMode;
   unsigned long wait_time;
   double frequency;
   double *measured_value;
   unsigned long *event_count = NULL;
   char msg[512];
   char *meas_msg[QTMU_CHECKER_FREQUENCY_MEASUREMENT_MODES] =
       { "Rising  VOH", "Rising  VOL", "Falling VOH", "Falling VOL" };
   char test_description[128];
   bool done;
   BOOL all_pass = TRUE;
   BOOL debug = TRUE;
   BOOL option = TRUE;
   BOOL option_loop = TRUE;

   board_detectA =
       (qtmu->ReadEEPromHeader(slot, eeprom, TMUA_TUBDEEPRM) ==
        STISTATUS_OK);
   board_detectA =
       (!strcmp(eeprom.GetPartNumber(), TMU_PART_NUMBER_STRING));
   board_detect_first &= board_detectA;
   board_detectA = (!strcmp(eeprom.GetBoardVersion(), "00"));
   board_detect_first &= board_detectA;
   if (board_detect_first) {
      tester->DLogTestMessage(0, "TMU A part number  %s - %s ",
                              eeprom.GetPartNumber(),
                              eeprom.GetBoardVersion());
   }

   board_detectB =
       (qtmu->ReadEEPromHeader(slot, eeprom, TMUB_TUBDEEPRM) ==
        STISTATUS_OK);
   board_detectB =
       (!strcmp(eeprom.GetPartNumber(), TMU_PART_NUMBER_STRING));
   board_detect_second &= board_detectB;
   board_detectB = (!strcmp(eeprom.GetBoardVersion(), "00"));
   board_detect_second &= board_detectB;
   if (board_detect_second) {
      tester->DLogTestMessage(0, "TMU B part number  %s - %s ",
                              eeprom.GetPartNumber(),
                              eeprom.GetBoardVersion());
   }

   board_detect = board_detect_first || board_detect_second;
   if (board_detect) {
      tester->
          DLogTestMessage
          (0, "TMUA OR TMUB Board Version <01: Skip FrequencyCoarseTriggerDelay Test ");
   }


   if (!board_detect) {
      tester->DLog(QTMU_CHEKCKER_COARSE_TRIGGER_DELAY_IN_FPGA_TEST_NUMBER,
                   QTMU_CHEKCKER_COARSE_TRIGGER_DELAY_IN_FPGA_TEST_NAME,
                   TRUE, TRUE, TRUE, U_BOOL, "", slot, 0);

      // Set measurement parameters
      // Rising edge, VOH, large number of periods per sample
      FrequencyParameters[0].StartEdge = RisingEdge;
      FrequencyParameters[0].StartThreshold = Voh;
      FrequencyParameters[0].MuxMode = false;
      FrequencyParameters[0].EventsPerSample =
          QTMU_CHECKER_FREQUENCY_EVENTS_PER_SAMPLE;
      FrequencyParameters[0].Samples = 1;
      // Rising edge, VOL, large number of periods per sample
      FrequencyParameters[1].StartEdge = RisingEdge;
      FrequencyParameters[1].StartThreshold = Vol;
      FrequencyParameters[1].MuxMode = false;
      FrequencyParameters[1].EventsPerSample =
          QTMU_CHECKER_FREQUENCY_EVENTS_PER_SAMPLE;
      FrequencyParameters[1].Samples = 1;
      // Falling edge, VOH, large number of periods per sample
      FrequencyParameters[2].StartEdge = FallingEdge;
      FrequencyParameters[2].StartThreshold = Voh;
      FrequencyParameters[2].MuxMode = false;
      FrequencyParameters[2].EventsPerSample =
          QTMU_CHECKER_FREQUENCY_EVENTS_PER_SAMPLE;
      FrequencyParameters[2].Samples = 1;
      // Falling edge, VOL, large number of periods per sample
      FrequencyParameters[3].StartEdge = FallingEdge;
      FrequencyParameters[3].StartThreshold = Vol;
      FrequencyParameters[3].MuxMode = false;
      FrequencyParameters[3].EventsPerSample =
          QTMU_CHECKER_FREQUENCY_EVENTS_PER_SAMPLE;
      FrequencyParameters[3].Samples = 1;

      // Set the arming mode parameters that we want to test
      // CPU Trigger
      ArmParameters.ArmingMode = ArmImmediate;
      ArmParameters.TimeDelay = 0.0005; //.5mS
      ArmParameters.EventDelay = 10;    //Skip 10 event

      QtmuForceAllTests();
      // Loop for all signal inputs
      for (channel = QTMU_SIGNAL1_A;
           channel <= QTMU_SIGNAL_INPUTS_PER_BOARD; channel++) {
         // Test only those that passed the connectivity test
         if (DirectPathConnectivity[channel] || ForceAll) {
            sprintf(msg, "%s (Direct path, CPU Arm)",
                    qtmu_channel_names[channel]);

            // Connect path to calbus
            qtmu->ConnectDirectPath(slot, channel, FilterNotSpecified,
                                    QTMU_MIN_DIRECT_PATH_VOLTAGE,
                                    QTMU_MAX_DIRECT_PATH_VOLTAGE);
            qtmu->ConnectCalBusPath(slot, channel);
            qtmu->WaituSec(2 * QTMU_RELAY_DELAY);
            // Set signal levels
            qtmu->SetVol(slot, channel, QTMU_CHECKER_FREQUENCY_VOL);
            qtmu->SetVolHyst(slot, channel, QTMU_CHECKER_VOL_HYST);
            qtmu->SetVoh(slot, channel, QTMU_CHECKER_FREQUENCY_VOH);
            qtmu->SetVohHyst(slot, channel, QTMU_CHECKER_VOH_HYST);

            qtmu->SetArmMode(slot, channel, &ArmParameters);

            for (MeasurementMode = 0;
                 MeasurementMode <
                 QTMU_CHECKER_FREQUENCY_MEASUREMENT_MODES;
                 MeasurementMode++) {
               BOOL pass = TRUE;
               // Set the measurement mode
               qtmu->SetFrequencyMode(slot, channel,
                                      &FrequencyParameters
                                      [MeasurementMode]);

               // Start the measurement
               qtmu->Start(slot, channel);
               // and now start the self-test waveform
               StartSelfTestWaveform(slot,
                                     QTMU_CHECKER_FAST_SELF_TEST_PERIOD,
                                     QTMU_CHECKER_FAST_SELF_TEST_PERIOD /
                                     3.0);
               // Wait a while to make sure the measurement has completed
               wait_time =
                   int ((QTMU_CHECKER_FAST_SELF_TEST_PERIOD * 1.0E6 *
                         FrequencyParameters[MeasurementMode].
                         EventsPerSample) * 25);
               wait_time += wait_time / 10;
               if (wait_time < (1 << 16) - 1) {
                  qtmu->WaituSec(wait_time);
               } else {
                  WaitmSec(wait_time / 1000);
               }

               // Make sure the measurement has completed
               qtmu->MeasurementStatus(slot, channel, &done);

               frequency = 0.0;

               if (done) {


                  // Read the measured value and the number of measurements obtained
                  qtmu->ReadMeasurements(slot, channel, &num_measurements,
                                         &event_count, &measured_value);

                  // Test the results if we got the expected number of measurements
                  if (num_measurements) {
                     if (num_measurements == 1) {
                        frequency = *measured_value;
                     }

                  }
                  if (measured_value) {
                     delete[]measured_value;
                     measured_value = NULL;
                  }

                  if (event_count) {
                     delete[]event_count;
                     event_count = NULL;
                  }
               }
               sprintf(test_description, "Frequency %s ",
                       meas_msg[MeasurementMode]);
               pass &=
                   tester->
                   DLog
                   (QTMU_CHEKCKER_COARSE_TRIGGER_DELAY_IN_FPGA_TEST_NUMBER
                    + (channel * 100 + 1) + MeasurementMode,
                    test_description, frequency,
                    QTMU_CHECKER_MIN_FREQUENCY, QTMU_CHECKER_MAX_FREQUENCY,
                    U_MHz, msg, slot, channel);

               all_pass &= pass;
//*********************************************
//THIS SECTION IS FOR TROUBLE SHOOTING
//option (1) ^ Pass (1) = 0
//option (0) ^ Pass (0) = 0
//Debug = by default = False
               debug = tester->GetParmBool("DEBUG_LOOP");
               option = tester->GetParmBool("TEST_OPTION");
               option_loop = option ^ pass;
               if (!option_loop) {
                  while (debug) {
                     qtmu->SetArmMode(slot, channel, &ArmParameters);
                     qtmu->Start(slot, channel);
                     //  Make a period measurement to verify connectivity
                     StartSelfTestWaveform(slot,
                                           QTMU_CHECKER_FAST_SELF_TEST_PERIOD,
                                           QTMU_CHECKER_FAST_SELF_TEST_PERIOD
                                           / 3.0);
                  }
               }
//*********************************************   

            }
            StopSelfTestWaveform(slot);
            // Disconnect the path from the calbus
            qtmu->DisconnectPath(slot, channel);
            qtmu->WaituSec(QTMU_RELAY_DELAY);
         }
      }

      // log result
      const char *testName =
          QTMU_CHEKCKER_COARSE_TRIGGER_DELAY_IN_FPGA_TEST_NAME
          " (TED->Stop ACAM)";
      if (!all_pass) {
         tester->DLogFailMessage(slot, 0, AUTONUM, testName, "FAILED");
      } else {
         tester->DLogTestMessage(0, "Slot %d - %s PASSED", slot, testName);
      }

   }
   return all_pass ? true : false;
}



bool QtmuMemoryTest(UINT slot)
{
   reg_tmu_tumemaddr tumemaddr;
   reg_tmu_tumemdat tumemdat;
   reg_tmu_turev tmu_turev;
   unsigned int tmu;
   unsigned int i;
   unsigned long addr;
   unsigned long data;
   unsigned long expected_data;
   BOOL pass_overall = TRUE;
   char msg[128];
   BOOL debug = TRUE;
   BOOL option = TRUE;
   BOOL option_loop = TRUE;
   BOOL pass_test = TRUE;
   unsigned long TMUA_rev, TMUB_rev;
   // initial log
   tester->DLog(QTMU_CHECKER_MEMORY_TEST_NUMBER,
                QTMU_CHECKER_MEMORY_TEST_NAME, TRUE, TRUE, TRUE, U_BOOL,
                "", slot, 0);

   qtmu->ReadRegister(slot, TMUA_TUREV, &tmu_turev.contents);
   TMUA_rev = tmu_turev.contents;
   qtmu->ReadRegister(slot, TMUB_TUREV, &tmu_turev.contents);
   TMUB_rev = tmu_turev.contents;
   if (TMUA_rev < 100 || TMUB_rev < 100) {

      tester->
          DLogTestMessage
          (1, "TMUA FPGA REV = %d           TMUB FPGA REV = %d  ", TMUA_rev,
           TMUB_rev);
      tester->
          DLogTestMessage
          (0, "TMUA OR TMUB Board FPGA REV < 100: Skip QtmuMemoryTest  ");
   } else {

      for (tmu = QTMU_TMUA; tmu < QTMU_RIDER_CARDS_PER_BOARD; tmu++) {
         if (tmu_present[tmu]) {
            for (addr = QTMU_CHECKER_START_MEMORY_ADDRESS;
                 addr < 1048576 + QTMU_CHECKER_START_MEMORY_ADDRESS;
                 addr += 4)
               //   for (addr = QTMU_CHECKER_START_MEMORY_ADDRESS; addr < 16777216+QTMU_CHECKER_START_MEMORY_ADDRESS; addr += 4)
            {
               data = addr + 1;
               for (i = 0; i < 4; i++) {
                  qtmu->SetRegister(slot, tmu_tumemdat_offset[tmu][i],
                                    data + i);
               }

               tumemaddr.field.WP1 = 1;
               tumemaddr.field.cmd = TMU_MEMADDR_WRITE;
               tumemaddr.field.WP3 = 1;
               tumemaddr.field.addr = (addr >> 2);
               qtmu->SetRegister(slot, tmu_tumemaddr_offset[tmu],
                                 tumemaddr.contents);
            }
         }
      }

      for (tmu = QTMU_TMUA; tmu < QTMU_RIDER_CARDS_PER_BOARD; tmu++) {
         if (tmu_present[tmu]) {
            sprintf(msg, "External memory test (%s) ",
                    tmu == QTMU_TMUA ? "TMU A" : "TMU B");
            pass_test = TRUE;

            for (addr = QTMU_CHECKER_START_MEMORY_ADDRESS;
                 addr <
                 1048576 +
                 QTMU_CHECKER_START_MEMORY_ADDRESS /* && pass_test */ ;
                 addr += 4)
               // for (addr = QTMU_CHECKER_START_MEMORY_ADDRESS; addr < 16777216+QTMU_CHECKER_START_MEMORY_ADDRESS /* && pass_test*/; addr += 4) 

            {
               tumemaddr.field.WP1 = 1;
               tumemaddr.field.cmd = TMU_MEMADDR_READ;
               tumemaddr.field.WP3 = 1;
               tumemaddr.field.addr = (addr >> 2);
               qtmu->SetRegister(slot, tmu_tumemaddr_offset[tmu],
                                 (tumemaddr.contents & 0x31fffffc));

               for (i = 0; i < 4; i++) {
                  qtmu->ReadRegister(slot, tmu_tumemdat_offset[tmu][i],
                                     &tumemdat.contents);

                  expected_data = addr + 1 + i;

                  if (tumemdat.field.dat != expected_data) {
                     pass_test =
                         tester->DLog(QTMU_CHECKER_MEMORY_TEST_NUMBER +
                                      (tmu + 1), msg,
                                      (int) tumemdat.field.dat,
                                      (int) expected_data,
                                      (int) expected_data, U_HEX32, "",
                                      slot, 0);

                     //      break;
                  }
               }
               if (!pass_test) {
                  tester->
                      DLogTestMessage
                      (1, "Slot %d  %s at Address Location 0x%lx", slot,
                       tmu == QTMU_TMUA ? "TMU A" : "TMU B",
                       (tumemaddr.contents & 0xFFFFFC));
                  break;
               }
            }
         }

         else {
            sprintf(msg,
                    "External memory test for %s skipped because TMU is not present ",
                    tmu == QTMU_TMUA ? "TMU A" : "TMU B");
            pass_test =
                tester->DLog(QTMU_CHECKER_MEMORY_TEST_NUMBER + (tmu + 1),
                             msg, false, true, true, U_BOOL, "", slot, 0);
         }

//*********************************************
//THIS SECTION IS FOR TROUBLE SHOOTING
//option (1) ^ Pass (1) = 0
//option (0) ^ Pass (0) = 0
//Debug = by default = False

         debug = tester->GetParmBool("DEBUG_LOOP");
         option = tester->GetParmBool("TEST_OPTION");
         option_loop = option ^ pass_test;
         if (!option_loop) {
            while (debug) {
               for (addr = QTMU_CHECKER_START_MEMORY_ADDRESS;
                    addr <
                    1048576 +
                    QTMU_CHECKER_START_MEMORY_ADDRESS /*&& pass_test */ ;
                    addr += 4)
               {
                  tumemaddr.field.WP1 = 1;
                  tumemaddr.field.cmd = TMU_MEMADDR_READ;
                  tumemaddr.field.WP3 = 1;
                  tumemaddr.field.addr = (addr >> 2);
                  qtmu->SetRegister(slot, tmu_tumemaddr_offset[tmu],
                                    tumemaddr.contents);

                  for (i = 0; i < 4; i++) {
                     qtmu->ReadRegister(slot, tmu_tumemdat_offset[tmu][i],
                                        &tumemdat.contents);
                     expected_data = addr + 1 + i;

                     if (tumemdat.field.dat != expected_data) {
                        sprintf(msg, "External memory test (%s) ",
                                tmu == QTMU_TMUA ? "TMU A" : "TMU B");
                        pass_test =
                            tester->DLog(QTMU_CHECKER_MEMORY_TEST_NUMBER +
                                         (tmu + 1), msg,
                                         (int) tumemdat.field.dat,
                                         (int) expected_data,
                                         (int) expected_data, U_HEX32, "",
                                         slot, 0);
                        // break;
                     }
                  }

               }

            }
         }
         pass_overall &= pass_test;
      }

      // log result
      const char *testName = QTMU_CHECKER_MEMORY_TEST_NAME;
      if (!pass_overall) {
         tester->DLogFailMessage(slot, 0, AUTONUM, testName, "FAILED");
      } else {
         tester->DLogTestMessage(0, "Slot %d - %s PASSED", slot, testName);
      }

   }
   return pass_overall ? true : false;
}



bool QtmuLEDTest(UINT slot)
{
   char msg[512];
   BOOL pass = TRUE;
   BOOL pass_overall = TRUE;
   unsigned short read_value;
   unsigned short expected_1 = 0x55;
   unsigned short expected_2 = 0x0;
   BOOL debug = TRUE;
   BOOL option = TRUE;
   BOOL option_loop = TRUE;

   // initial log
   tester->DLog(QTMU_CHECKER_LED_NUMBER, QTMU_CHECKER_LED_NAME, TRUE, TRUE,
                TRUE, U_BOOL, "", slot, 0);

   //disable all LED 
   qtmu->SetRegister(slot, TMUA_TULED, (unsigned short) 0xAA);
   qtmu->SetRegister(slot, TMUB_TULED, (unsigned short) 0xAA);
   WaitmSec(20);
   //Write and Check LED
   for (int s = 0; s < 1; s++) {
      tester->DLogTestMessage(1, "TMUA LEDs in Slot %d ON       ", slot);
      qtmu->SetRegister(slot, TMUA_TULED, (unsigned short) 0xFF);
      qtmu->ReadRegister(slot, TMUA_TULED, &read_value);
      StiIDriver::Wait(2.0);
      if ((0xFF & read_value) != expected_1) {
         pass = false;
         sprintf(msg, "Slot %d           Failed       ", slot);
         tester->DLogFailMessage(slot, 0, AUTONUM, "TMUA LEDs", msg);
      }

      tester->DLogTestMessage(1, "TMUA LEDs in Slot %d OFF       ", slot);
      qtmu->SetRegister(slot, TMUA_TULED, (unsigned short) 0xAA);
      qtmu->ReadRegister(slot, TMUA_TULED, &read_value);
      StiIDriver::Wait(2.0);

      if ((0xFF & read_value) != expected_2) {
         pass = false;
         sprintf(msg, "Slot %d           Failed       ", slot);
         tester->DLogFailMessage(slot, 0, AUTONUM, "TMUA LEDs", msg);
      }
   }
   pass_overall &= pass;

   //Write and Check LED
   for (int s = 0; s < 1; s++) {
      tester->DLogTestMessage(1, "TMUB LEDs in Slot %d ON       ", slot);
      qtmu->SetRegister(slot, TMUB_TULED, (unsigned short) 0xFF);
      qtmu->ReadRegister(slot, TMUB_TULED, &read_value);
      StiIDriver::Wait(2.0);
      if ((0xFF & read_value) != expected_1) {
         pass = false;
         sprintf(msg, "Slot %d           Failed       ", slot);
         tester->DLogFailMessage(slot, 0, AUTONUM, "TMUB LEDs", msg);
      }

      tester->DLogTestMessage(1, "TMUB LEDs in Slot %d OFF       ", slot);
      qtmu->SetRegister(slot, TMUB_TULED, (unsigned short) 0xAA);
      qtmu->ReadRegister(slot, TMUB_TULED, &read_value);
      StiIDriver::Wait(2.0);

      if ((0xFF & read_value) != expected_2) {
         pass = false;
         sprintf(msg, "Slot %d           Failed       ", slot);
         tester->DLogFailMessage(slot, 0, AUTONUM, "TMUB LEDs", msg);
      }
   }
   pass_overall &= pass;
   //disable all LED 
   qtmu->SetRegister(slot, TMUA_TULED, (unsigned short) 0xAA);
   qtmu->SetRegister(slot, TMUB_TULED, (unsigned short) 0xAA);

//*********************************************
//THIS SECTION IS FOR TROUBLE SHOOTING
//option (1) ^ Pass (1) = 0
//option (0) ^ Pass (0) = 0
//Debug = by default = False
   debug = tester->GetParmBool("DEBUG_LOOP");
   option = tester->GetParmBool("TEST_OPTION");
   option_loop = option ^ pass_overall;
   if (!option_loop) {
      while (debug) {
         qtmu->SetRegister(slot, TMUA_TULED, (unsigned short) 0xFF);
         StiIDriver::Wait(1);
         qtmu->SetRegister(slot, TMUA_TULED, (unsigned short) 0xAA);
         StiIDriver::Wait(1);
         qtmu->SetRegister(slot, TMUB_TULED, (unsigned short) 0xFF);
         StiIDriver::Wait(1);
         qtmu->SetRegister(slot, TMUB_TULED, (unsigned short) 0xAA);
         StiIDriver::Wait(1);
      }
   }
   // log result
   const char *testName = QTMU_CHECKER_LED_NAME " TMU LED";
   if (!pass_overall) {
      tester->DLogFailMessage(slot, 0, AUTONUM, testName, "FAILED");
   } else {
      tester->DLogTestMessage(0, "Slot %d - %s PASSED", slot, testName);
   }

   return pass_overall ? true : false;
}



bool QtmuPLLTest(UINT slot)
{
   QtmuFallParameters FallParameters;
   QtmuArmParameters ArmParameters;
   unsigned int channel;
   char msg[512];
   bool done;
   BOOL all_pass = TRUE;
   unsigned short Read_en, read_value, compare_read;
   unsigned short expected_1 = 0x000;
   // initial dlog
   tester->DLog(QTMU_CHECKER_PLL_TEST_NUMBER, QTMU_CHECKER_PLL_TEST_NAME,
                TRUE, TRUE, TRUE, U_BOOL, "", slot, 0);

   // Set measurement parameters
   FallParameters.Samples = 1;

   // Set the arming mode parameters that we want to test
   // CPU trigger
   ArmParameters.ArmingMode = ArmImmediate;
   ArmParameters.TimeDelay = 0.0;
   ArmParameters.EventDelay = 0;

   QtmuForceAllTests();
   // Loop for all signal inputs
   for (channel = QTMU_SIGNAL1_A; channel <= QTMU_SIGNAL_INPUTS_PER_BOARD;
        channel++) {
      // Test only those that passed the connectivity test
      if (DirectPathConnectivity[channel] || ForceAll) {
         sprintf(msg, "%s (Direct path)", qtmu_channel_names[channel]);
         // Connect path to calbus
         qtmu->ConnectDirectPath(slot, channel, FilterNotSpecified,
                                 QTMU_MIN_DIRECT_PATH_VOLTAGE,
                                 QTMU_MAX_DIRECT_PATH_VOLTAGE);
         qtmu->ConnectCalBusPath(slot, channel);
         qtmu->WaituSec(2 * QTMU_RELAY_DELAY);

         qtmu->SetVol(slot, channel, QTMU_CHECKER_FALL_TIME_VOL);
         qtmu->SetVolHyst(slot, channel, QTMU_CHECKER_VOL_HYST);
         qtmu->SetVoh(slot, channel, QTMU_CHECKER_FALL_TIME_VOH);
         qtmu->SetVohHyst(slot, channel, QTMU_CHECKER_VOH_HYST);

         // Set the measurement mode
         qtmu->SetFallMode(slot, channel, &FallParameters);
         // Test every arming mode we want
         qtmu->SetArmMode(slot, channel, &ArmParameters);
         // Start the measurement
         qtmu->Start(slot, channel);
         // and now start the self-test waveform
         StartSelfTestWaveform(slot, QTMU_CHECKER_SELF_TEST_PERIOD);
         //// Wait a while to make sure the measurement has completed
         qtmu->WaituSec(int (QTMU_CHECKER_SELF_TEST_PERIOD * 1.0E6) * 25);

         qtmu->MeasurementStatus(slot, channel, &done);
         StiIDriver::Wait(1);   //Pll to lock
         StopSelfTestWaveform(slot);
         // Disconnect the path from the calbus
         qtmu->DisconnectPath(slot, channel);
         qtmu->WaituSec(QTMU_RELAY_DELAY);
      }
   }
   StiIDriver::Wait(1);         //Pll to lock
   for (int k = 0; k <= 7; k++) {
      if (k == 0)               //LED 2
      {
         Read_en = 0xA3;
      }
      if (k == 1)               //LED 3
      {
         Read_en = 0xB3;
      }
      if (k == 2)               //LED 4
      {
         Read_en = 0xC3;
      }
      if (k == 3)               //LED 5
      {
         Read_en = 0xD3;
      }
      if (k == 4)               //LED 5
      {
         Read_en = 0x1A3;
      }
      if (k == 5)               //LED 5
      {
         Read_en = 0x1B3;
      }
      if (k == 6)               //LED 5
      {
         Read_en = 0x1C3;
      }
      if (k == 7)               //LED 5
      {
         Read_en = 0x1D3;
      }

      qtmu->ReadRegister(slot, Read_en, &read_value);

      compare_read = 0x400 & read_value;
      if (compare_read != expected_1)
      {
         all_pass = false;
         sprintf(msg, "K%d    Expected  0x%.4X   Actual 0x%.4X ", k,
                 expected_1, compare_read);
         tester->DLogFailMessage(slot, 0, AUTONUM, "TMU PLL Not Locked",
                                 msg);
      }

   }


   if (!all_pass) {
      tester->
          DLogTestMessage
          (0, "TMUA K0 = U22 TMUA; K1 = U35; K2 = U59; K3 = U71");
      tester->
          DLogTestMessage
          (0, "TMUB K4 = U22 TMUA; K5 = U35; K6 = U59; K7 = U71");
   }
   // log result
   const char *testName =
       QTMU_CHECKER_PLL_TEST_NAME " (TED->Stop & Start ACAMs)";
   if (!all_pass) {
      tester->DLogFailMessage(slot, 0, AUTONUM, testName, "FAILED");
   } else {
      tester->DLogTestMessage(0, "Slot %d - %s PASSED", slot, testName);
   }

   return all_pass ? true : false;
}


bool QtmuDutDirectPathOpenCircuitTest(UINT slot)
{
   unsigned int oviSlot;
   double termination_voltage = 0.0;
   char msg[512];
   BOOL pass = TRUE;

   // initial log
   tester->DLog(QTMU_CHECKER_DUT_DIRECT_OPEN_CIRCUIT_TEST_NUMBER,
                QTMU_CHECKER_DUT_DIRECT_OPEN_CIRCUIT_TEST_NAME, TRUE, TRUE,
                TRUE, U_BOOL, "", slot, 0);

   oviSlot = OviSlotForCageSlot(slot);

   // LEAVE THIS HERE FOR NOW, BUT TAKEIT OUT LATER!!!!!!!!!!!!!
   qtmu->SetRegister(slot, QTMU_MISC_RLYS, (unsigned short int) 0x0430);
   qtmu->WaituSec(QTMU_RELAY_DELAY);

   // Connect the QTMU calbus to the backplane
   qtmu->ConnectCalbusToBackplane(slot);

   // Connect OVI channel to backplane
   ovi->SetRelays(oviSlot, QTMU_CHECKER_OVI_CHANNEL, OVI_RELAY_CLOSE,
                  OVI_RELAY_CALIBRATION);
   ovi->ConnectLocalGroundSense(oviSlot, VI_RELAY_CLOSE);
   WaitmSec(QTMU_CHECKER_OVI_RELAY_DELAY);

   QtmuForceAllTests();
   UINT Offset_channel;

   qtmu->SetRegister(slot, 0x45, (unsigned short int) 0x0);     //selftest low
   for (Offset_channel = 0x14; Offset_channel < 0x20; Offset_channel++) {
      if (Offset_channel == 0x14)
         sprintf(msg, "Start Channel 1");
      if (Offset_channel == 0x15)
         sprintf(msg, "Stop Channel 1");
      if (Offset_channel == 0x16)
         sprintf(msg, "Trigger Channel 1");

      if (Offset_channel == 0x17)
         sprintf(msg, "Start Channel 2");
      if (Offset_channel == 0x18)
         sprintf(msg, "Stop Channel 2");
      if (Offset_channel == 0x19)
         sprintf(msg, "Trigger Channel 2");

      if (Offset_channel == 0x1A)
         sprintf(msg, "Start Channel 3");
      if (Offset_channel == 0x1B)
         sprintf(msg, "Stop Channel 3");
      if (Offset_channel == 0x1C)
         sprintf(msg, "Trigger Channel 3");

      if (Offset_channel == 0x1D)
         sprintf(msg, "Start Channel 4");
      if (Offset_channel == 0x1E)
         sprintf(msg, "Stop Channel 4");
      if (Offset_channel == 0x1F)
         sprintf(msg, "Trigger Channel 4");

      qtmu->SetRegister(slot, Offset_channel, (unsigned short int) 0x500);      //close k1a and 2a to all channel
      qtmu->WaituSec(2 * QTMU_RELAY_DELAY);
      ovi->SetCurrent(oviSlot, QTMU_CHECKER_OVI_CHANNEL,
                      QTMU_CHECKER_DIRECT_OPEN_CIRCUIT_TEST_CURRENT,
                      QTMU_CHECKER_DIRECT_OPEN_CIRCUIT_VOLTAGE_CLAMP,
                      -QTMU_CHECKER_DIRECT_OPEN_CIRCUIT_VOLTAGE_CLAMP,
                      VI_RANGE_5UA, VI_RANGE_16V);
      // Gate OVI on
      ovi->GateOn(oviSlot, QTMU_CHECKER_OVI_CHANNEL);
      WaitmSec(QTMU_CHECKER_OVI_SET_VOLTAGE_DELAY);
      // Measure the termination voltage
      termination_voltage = 0.0;
      termination_voltage =
          ovi->MeasureVoltage(oviSlot, QTMU_CHECKER_OVI_CHANNEL);
      pass &=
          tester->DLog(QTMU_CHECKER_DIRECT_OPEN_CIRCUIT_TEST_NUMBER +
                       (Offset_channel * 100),
                       "Open circuit termination voltage (offset voltage) ",
                       termination_voltage,
                       QTMU_CHECKER_MIN_DIRECT_OPEN_CIRCUIT_VOLTAGE,
                       QTMU_CHECKER_MAX_DIRECT_OPEN_CIRCUIT_VOLTAGE, U_mV,
                       msg, slot, Offset_channel);

//*********************************************
//THIS SECTION IS FOR TROUBLE SHOOTING

      if (!pass) {
         pass = false;          // Set a Breakpoint here for troubleshooting
      }
//*********************************************

      // Gate OVI off
      ovi->GateOff(oviSlot, QTMU_CHECKER_OVI_CHANNEL);
      WaitmSec(QTMU_CHECKER_OVI_RELAY_DELAY);
      qtmu->WaituSec(QTMU_RELAY_DELAY);
      qtmu->SetRegister(slot, Offset_channel, (unsigned short int) 0x400);
   }



   //  }

   //}

   // Disconnect OVI from backplane
   ovi->SetRelays(oviSlot, QTMU_CHECKER_OVI_CHANNEL, OVI_RELAY_OPEN,
                  OVI_RELAY_CALIBRATION);
   ovi->ConnectLocalGroundSense(oviSlot, VI_RELAY_OPEN);
   WaitmSec(QTMU_CHECKER_OVI_RELAY_DELAY);


   // Disconnect the QTMU from the backplane
   qtmu->DisconnectCalbusFromBackplane(slot);
   WaitmSec(QTMU_CHECKER_OVI_RELAY_DELAY);
   qtmu->SetRegister(slot, QTMU_MISC_RLYS, (unsigned short int) 0x420);

   // log result
   const char *testName = QTMU_CHECKER_DUT_DIRECT_OPEN_CIRCUIT_TEST_NAME;
   if (!pass) {
      tester->DLogFailMessage(slot, 0, AUTONUM, testName, "FAILED");
   } else {
      tester->DLogTestMessage(0, "Slot %d - %s PASSED", slot, testName);
   }

   return pass ? true : false;
}


bool QtmuDUTDirectPathInputImpedanceTest(UINT slot)
{
   unsigned int oviSlot;
   double ipos = 0.0;
   double impedance = 0.0;
   char msg[512];
   BOOL pass = TRUE;

   // initial log
   tester->DLog(QTMU_CHECKER_DUT_DIRECT_IMPEDANCE_TEST_NUMBER,
                QTMU_CHECKER_DUT_DIRECT_IMPEDANCE_TEST_NAME, TRUE, TRUE,
                TRUE, U_BOOL, "", slot, 0);

   oviSlot = OviSlotForCageSlot(slot);

   // LEAVE THIS HERE FOR NOW, BUT TAKEIT OUT LATER!!!!!!!!!!!!!
   qtmu->SetRegister(slot, QTMU_MISC_RLYS, (unsigned short int) 0x0430);
   qtmu->WaituSec(QTMU_RELAY_DELAY);

   // Connect the QTMU calbus to the backplane
   qtmu->ConnectCalbusToBackplane(slot);

   // Connect OVI channel to backplane
   ovi->SetRelays(oviSlot, QTMU_CHECKER_OVI_CHANNEL, OVI_RELAY_CLOSE,
                  OVI_RELAY_CALIBRATION);
   ovi->ConnectLocalGroundSense(oviSlot, VI_RELAY_CLOSE);
   WaitmSec(QTMU_CHECKER_OVI_RELAY_DELAY);

   QtmuForceAllTests();         // ForceAll = true Total = 12 channels if there are 2 rider boards
   UINT Offset_channel;

   qtmu->SetRegister(slot, 0x45, (unsigned short int) 0x3);
   for (Offset_channel = 0x14; Offset_channel < 0x20; Offset_channel++) {
      if (Offset_channel == 0x14)
         sprintf(msg, "Start Channel 1");
      if (Offset_channel == 0x15)
         sprintf(msg, "Stop Channel 1");
      if (Offset_channel == 0x16)
         sprintf(msg, "Trigger Channel 1");

      if (Offset_channel == 0x17)
         sprintf(msg, "Start Channel 2");
      if (Offset_channel == 0x18)
         sprintf(msg, "Stop Channel 2");
      if (Offset_channel == 0x19)
         sprintf(msg, "Trigger Channel 2");

      if (Offset_channel == 0x1A)
         sprintf(msg, "Start Channel 3");
      if (Offset_channel == 0x1B)
         sprintf(msg, "Stop Channel 3");
      if (Offset_channel == 0x1C)
         sprintf(msg, "Trigger Channel 3");

      if (Offset_channel == 0x1D)
         sprintf(msg, "Start Channel 4");
      if (Offset_channel == 0x1E)
         sprintf(msg, "Stop Channel 4");
      if (Offset_channel == 0x1F)
         sprintf(msg, "Trigger Channel 4");

      // Force a positive test voltage (2V) over the selected direct path
      qtmu->SetRegister(slot, Offset_channel, (unsigned short int) 0x500);      //close k1a and 2a to all channel
      qtmu->WaituSec(2 * QTMU_RELAY_DELAY);
      ovi->SetVoltage(oviSlot, QTMU_CHECKER_OVI_CHANNEL, 0.0,
                      QTMU_CHECKER_DIRECT_IMPEDANCE_CURRENT_CLAMP,
                      -QTMU_CHECKER_DIRECT_IMPEDANCE_CURRENT_CLAMP,
                      VI_RANGE_1A, VI_RANGE_16V);
      qtmu->WaituSec(2 * QTMU_RELAY_DELAY);
      // Gate OVI on
      ovi->GateOn(oviSlot, QTMU_CHECKER_OVI_CHANNEL);
      WaitmSec(QTMU_CHECKER_OVI_SET_VOLTAGE_DELAY);

      // First Attemp ->Measure the positive current
      ipos = 0.0;
      ipos = ovi->MeasureCurrent(oviSlot, QTMU_CHECKER_OVI_CHANNEL);
      // Calculate the impedance
      impedance = 0.0;
      impedance = 2.5 / abs(ipos);
      qtmu->WaituSec(2 * QTMU_RELAY_DELAY);
      pass &=
          tester->DLog(QTMU_CHECKER_DIRECT_IMPEDANCE_TEST_NUMBER +
                       (Offset_channel * 10),
                       "Direct path input impedance ", impedance,
                       QTMU_CHECKER_MIN_DUT_DIRECT_IMPEDANCE,
                       QTMU_CHECKER_MAX_DUT_DIRECT_IMPEDANCE, U_Ohms, msg,
                       slot, Offset_channel);

//*********************************************
//THIS SECTION IS FOR TROUBLE SHOOTING

      if (!pass) {
         pass = false;          // Set a Breakpoint here for troubleshooting
      }
//*********************************************

      // Gate OVI off
      ovi->GateOff(oviSlot, QTMU_CHECKER_OVI_CHANNEL);
      WaitmSec(QTMU_CHECKER_OVI_RELAY_DELAY);
      qtmu->SetRegister(slot, Offset_channel, (unsigned short int) 0x400);      //close k1a and 2a to all channel
      qtmu->WaituSec(QTMU_RELAY_DELAY);

   }

   // }

   // Disconnect OVI from backplane
   ovi->SetRelays(oviSlot, QTMU_CHECKER_OVI_CHANNEL, OVI_RELAY_OPEN,
                  OVI_RELAY_CALIBRATION);
   ovi->ConnectLocalGroundSense(oviSlot, VI_RELAY_OPEN);
   WaitmSec(QTMU_CHECKER_OVI_RELAY_DELAY);


   // Disconnect the QTMU from the backplane
   qtmu->DisconnectCalbusFromBackplane(slot);
   WaitmSec(QTMU_CHECKER_OVI_RELAY_DELAY);
   qtmu->SetRegister(slot, QTMU_MISC_RLYS, (unsigned short int) 0x420);

   // log result
   const char *testName = QTMU_CHECKER_DUT_DIRECT_IMPEDANCE_TEST_NAME;
   if (!pass) {
      tester->DLogFailMessage(slot, 0, AUTONUM, testName, "FAILED");
   } else {
      tester->DLogTestMessage(0, "Slot %d - %s PASSED", slot, testName);
   }

   return pass ? true : false;
}


static void SkipEventWaveForm(UINT slot, unsigned int numWavPer,
                              unsigned int numwavPWD, unsigned int PwdNum)
{
   qtmu->WriteRegister(slot, QTMU_MISC_RLYS, 0x4C0);    //high current
   qtmu->WriteRegister(slot, QTMU_WAV_PER, numWavPer);
   qtmu->WriteRegister(slot, QTMU_WAV_PWD, numwavPWD);
   qtmu->WriteRegister(slot, QTMU_PUL_NUM, PwdNum);
   qtmu->WriteRegister(slot, QTMU_SELF_SEL, 0x1);       //self generate
   WaitmSec(150);
   qtmu->WriteRegister(slot, QTMU_WAV_MOD, 0x0);        //limited pulse
   qtmu->WriteRegister(slot, QTMU_WAV_MOD, 0x1);        //limited pulse 
}


////---------------------------------------------------------------------------------------------------------------------
//// QtmuEventSkipTest
//// 1 pulse = 303nS period  FPGA generates 1000 pulses = 303uS 
//// Event capture is 1000 so FPGA must generate 500 pulses and above 

//// EventDelay Test is set in two modes:  
//// skip = 999.0 waveforms; and skip = 1001 Samples
//// skip = 999.0 should read back 150nS PWD of a waveform.
//// skip = 1000 pulses - 1001 event capture per sample = -1
//// skip = 1001 should read back 0 or time out because the FPGA throw out 1001 samples more than
//// what has been generated.
////____----____----____----_____----_____
////    skip 1  2       500      measure here
////---------------------------------------------------------------------------------------------------------------------
bool QtmuEventSkipTest(UINT slot)
{
   QtmuTEDParameters TEDParameters[QTMU_CHECKER_TED_MEASUREMENT_MODES];
   QtmuArmParameters ArmParameters;
   unsigned int channel;
   unsigned int num_measurements = 0;
   unsigned int MeasurementMode;
   unsigned int i;
   unsigned long wait_time;
   double EdgeTime;
   double *measured_value = NULL;
   unsigned long *event_count = NULL;
   char msg[512];
//  char msg2[512];
   char *meas_msg[QTMU_CHECKER_TED_MEASUREMENT_MODES] =
       { "Rising  VOH", "Rising  VOL", "Falling VOH", "Falling VOL" };
   char test_description[128];
   bool done;
   BOOL all_pass = TRUE;
   BOOL debug = TRUE;
   BOOL option = TRUE;
   BOOL option_loop = TRUE;
   unsigned int Period = 9, PulseWidth = 4, NumPulse = 1000;
   double CheckPWD = 0.0;

   if (QtmuGoodForBurst(slot)) {
      QtmuForceAllTests();
      tester->DLog(QTMU_CHECKER_EVENTSKIP_TEST_NUMBER,
                   QTMU_CHECKER_EVENTSKIP_TEST_NAME, TRUE, TRUE, TRUE,
                   U_BOOL, "", slot, 0);
      // Set measurement parameters
      // Rising edge, VOH
      TEDParameters[0].Events = QTMU_CHECKER_TED_EVENTS;
      TEDParameters[0].TimeFormat = TimeRelative;
      //TEDParameters[0].TimeFormat      = TimeAbsolute;
      TEDParameters[0].StartEdge = RisingEdge;
      TEDParameters[0].Threshold = Voh;
      TEDParameters[0].MuxMode = false;
      TEDParameters[0].SynchronousMode = false;
      // Rising edge, VOL
      TEDParameters[1].Events = QTMU_CHECKER_TED_EVENTS;
      TEDParameters[1].TimeFormat = TimeRelative;
      //TEDParameters[1].TimeFormat      = TimeAbsolute;
      TEDParameters[1].StartEdge = RisingEdge;
      TEDParameters[1].Threshold = Vol;
      TEDParameters[1].MuxMode = false;
      TEDParameters[1].SynchronousMode = false;
      // Falling edge, VOH
      TEDParameters[2].Events = QTMU_CHECKER_TED_EVENTS;
      TEDParameters[2].TimeFormat = TimeRelative;
      //TEDParameters[2].TimeFormat      = TimeAbsolute;
      TEDParameters[2].StartEdge = FallingEdge;
      TEDParameters[2].Threshold = Voh;
      TEDParameters[2].MuxMode = false;
      TEDParameters[2].SynchronousMode = false;
      // Falling edge, VOL
      TEDParameters[3].Events = QTMU_CHECKER_TED_EVENTS;
      TEDParameters[3].TimeFormat = TimeRelative;
      //TEDParameters[3].TimeFormat      = TimeAbsolute;
      TEDParameters[3].StartEdge = FallingEdge;
      TEDParameters[3].Threshold = Vol;
      TEDParameters[3].MuxMode = false;
      TEDParameters[3].SynchronousMode = false;

      // Set the arming mode parameters that we want to test
      // CPU Trigger
      ArmParameters.ArmingMode = ArmImmediate;
      ArmParameters.TimeDelay = 0.0;
      ArmParameters.EventDelay = 0;
      QtmuForceAllTests();

      CheckPWD = (PulseWidth + 1) * 30.0E-9;
      // Loop for all signal inputs
      for (channel = QTMU_SIGNAL1_A; channel <= QTMU_SIGNAL4_B; channel++) {
         // Test only those that passed the connectivity test
         if (DirectPathConnectivity[channel] || ForceAll) {
            sprintf(msg, "%s (Direct path, CPU Arm)",
                    qtmu_channel_names[channel]);

            // Connect path to calbus
            qtmu->ConnectDirectPath(slot, channel, FilterNotSpecified,
                                    QTMU_MIN_DIRECT_PATH_VOLTAGE,
                                    QTMU_MAX_DIRECT_PATH_VOLTAGE);
            qtmu->WaituSec(2 * QTMU_RELAY_DELAY);
            qtmu->ConnectCalBusPath(slot, channel);
            qtmu->WaituSec(2 * QTMU_RELAY_DELAY);
            // Set signal levels
            qtmu->SetVol(slot, channel, QTMU_CHECKER_TED_VOL);
            qtmu->SetVolHyst(slot, channel, QTMU_CHECKER_VOL_HYST);
            qtmu->SetVoh(slot, channel, QTMU_CHECKER_TED_VOH);
            qtmu->SetVohHyst(slot, channel, QTMU_CHECKER_VOH_HYST);

            //   qtmu->SetArmMode(slot, channel, &ArmParameters);

            for (MeasurementMode = 0;
                 MeasurementMode < QTMU_CHECKER_TED_MEASUREMENT_MODES;
                 MeasurementMode++) {
               BOOL pass_mode = TRUE;
               // Set the measurement mode
               ArmParameters.EventDelay = 999;
               //skip 1001 event  should return 0 value  because 1000 waveform generates
               if (MeasurementMode % 2) {
                  ArmParameters.EventDelay = 1001;
               }
               qtmu->SetArmMode(slot, channel, &ArmParameters);
               qtmu->SetTEDMode(slot, channel,
                                &TEDParameters[MeasurementMode]);
               // Start the measurement
               qtmu->Start(slot, channel);
               // and now start the self-test waveform  
               // Wait a while to make sure the measurement has completed
               SkipEventWaveForm(slot, Period, PulseWidth, NumPulse);
               wait_time =
                   int ((QTMU_CHECKER_SELF_TEST_PERIOD * 1.0E6 *
                         TEDParameters[MeasurementMode].Events / 2.0) *
                        25);
               wait_time += wait_time / 10;
               if (wait_time < (1 << 16) - 1) {
                  qtmu->WaituSec(wait_time);
               } else {
                  WaitmSec(wait_time / 1000);
               }
               // Make sure the measurement has completed
               qtmu->MeasurementStatus(slot, channel, &done);
               EdgeTime = 0.0;

               if ((MeasurementMode % 2) && !done) {
                  sprintf(test_description, "Edge time %s ",
                          meas_msg[MeasurementMode]);
                  pass_mode &=
                      tester->DLog(QTMU_CHECKER_EVENTSKIP_TEST_NUMBER +
                                   (channel * 100 + 1) + MeasurementMode,
                                   test_description, EdgeTime, 0.0, 0.0,
                                   U_ns, msg, slot, channel);
               } else {
                  //double *measured_value = NULL;
                  //unsigned long *event_count = NULL;
                  if (done)
                     qtmu->ReadMeasurements(slot, channel,
                                            &num_measurements,
                                            &event_count, &measured_value);

                  if (num_measurements && event_count) {
                     if (event_count[0] == QTMU_CHECKER_TED_EVENTS) {
                        for (i = 1; i < QTMU_CHECKER_TED_EVENTS; i++) {
                           //      for (i = 1; i < 50; i++){
                           EdgeTime = measured_value[i];

                           if ((i > 1)
                               && ((EdgeTime < CheckPWD - 7.5E-9)
                                   || (EdgeTime > CheckPWD + 7.5E-9)))
                              break;
                        }
                     }
                     if (measured_value) {
                        delete[]measured_value;
                        measured_value = NULL;
                     }

                  }
                  if (event_count) {
                     delete[]event_count;
                     event_count = NULL;
                  }
                  sprintf(test_description, "Edge time %s ",
                          meas_msg[MeasurementMode]);
                  pass_mode &=
                      tester->DLog(QTMU_CHECKER_EVENTSKIP_TEST_NUMBER +
                                   (channel * 100 + 1) + MeasurementMode,
                                   test_description, EdgeTime,
                                   (CheckPWD - 7.5E-9),
                                   (CheckPWD + 7.5E-9), U_ns, msg, slot,
                                   channel);
               }

               if (!pass_mode) {
                  all_pass = FALSE;
               }
//*********************************************
//THIS SECTION IS FOR TROUBLE SHOOTING
//option (1) ^ Pass (1) = 0
//option (0) ^ Pass (0) = 0
//Debug = by default = False

               debug = tester->GetParmBool("DEBUG_LOOP");
               option = tester->GetParmBool("TEST_OPTION");
               option_loop = option ^ pass_mode;
               if (!option_loop) {
                  while (debug) {
                     qtmu->SetArmMode(slot, channel, &ArmParameters);
                     qtmu->Start(slot, channel);
                     SkipEventWaveForm(slot, Period, PulseWidth, NumPulse);
                  }
               }
//*********************************************   

            }
            StopSelfTestWaveform(slot);
            // Disconnect the path from the calbus
            qtmu->DisconnectPath(slot, channel);
            qtmu->WaituSec(QTMU_RELAY_DELAY);
         }
      }
   }
   // log result
   const char *testName = QTMU_CHECKER_EVENTSKIP_TEST_NAME;
   if (!all_pass) {
      tester->DLogFailMessage(slot, 0, AUTONUM, testName, "FAILED");
   } else {
      tester->DLogTestMessage(0, "Slot %d - %s PASSED", slot, testName);
   }

   return all_pass ? true : false;
}


////---------------------------------------------------------------------------------------------------------------------
//// QtmuDelayArmTest
//// 1 pulse = 303nS period  FPGA generates 1000 pulses = 303uS 
//// Event per Sample is 900
//// So 1000 pulses - 900 captures = 100 pulses to play with
//// DelayArm Test is set in two modes:  
//// TimeDelay = 29.0uS; and TimeDelay = 30.0uS
//// TimeDelay = 29.0uS should read back 50% dutycycle of a waveform
//// TimeDelay = 96 pulse x 303nS = 29uS
//// TimeDelay = 100 pulse x 303nS per pulse = 30uS
//// TimeDelay = 30.0us should read back 0 or time out because the ArmTrigger arrive after
//// 100 pulses has been issued.  Not enough pulse (should be 901 pulses) for data read back correctly
////
////---------------------------------------------------------------------------------------------------------------------
bool QtmuDelayArmTest(UINT slot)
{
   QtmuDutyCycleParameters
       DutyCycleParameters[QTMU_CHECKER_DUTY_CYCLE_MEASUREMENT_MODES];
   QtmuArmParameters ArmParameters;
   StiFlashHeader eeprom;
   bool board_detectA = true;
   bool board_detectB = true;
   bool board_detect_first = true;
   bool board_detect_second = true;
   bool board_detect = true;
   unsigned int channel;
   unsigned int num_measurements;
   unsigned int MeasurementMode;
   unsigned long wait_time;
   double duty_cycle;
   double duty_cycle_min;
   double duty_cycle_max;
   double *measured_value;
   unsigned long *event_count = NULL;
   char msg[512];
   char *meas_msg[QTMU_CHECKER_DUTY_CYCLE_MEASUREMENT_MODES] =
       { "Rising  VOH", "Rising  VOL", "Falling VOH", "Falling VOL" };
   char test_description[128];
   bool done;
   BOOL all_pass = TRUE;
   BOOL debug = TRUE;
   BOOL option = TRUE;
   BOOL option_loop = TRUE;
   unsigned int Period = 9, PulseWidth = 4, NumPulse = 1000;
   // initial dlog

   board_detectA =
       (qtmu->ReadEEPromHeader(slot, eeprom, TMUA_TUBDEEPRM) ==
        STISTATUS_OK);
   board_detectA =
       (!strcmp(eeprom.GetPartNumber(), TMU_PART_NUMBER_STRING));
   board_detect_first &= board_detectA;
   board_detectA = (!strcmp(eeprom.GetBoardVersion(), "00"));
   board_detect_first &= board_detectA;
   if (board_detect_first) {
      tester->DLogTestMessage(1, "TMU A part number  %s - %s ",
                              eeprom.GetPartNumber(),
                              eeprom.GetBoardVersion());
   }

   board_detectB =
       (qtmu->ReadEEPromHeader(slot, eeprom, TMUB_TUBDEEPRM) ==
        STISTATUS_OK);
   board_detectB =
       (!strcmp(eeprom.GetPartNumber(), TMU_PART_NUMBER_STRING));
   board_detect_second &= board_detectB;
   board_detectB = (!strcmp(eeprom.GetBoardVersion(), "00"));
   board_detect_second &= board_detectB;
   if (board_detect_second) {
      tester->DLogTestMessage(1, "TMU B part number  %s - %s ",
                              eeprom.GetPartNumber(),
                              eeprom.GetBoardVersion());
   }

   board_detect = board_detect_first || board_detect_second;
   if (board_detect) {
      tester->
          DLogTestMessage
          (0, "TMUA OR TMUB Board Version <01: Skip FrequencyCoarseTriggerDelay Test ");
   }


   if (QtmuGoodForBurst(slot) && !board_detect) {
      tester->DLog(QTMU_CHECKER_DELAYARM_TEST_NUMBER,
                   QTMU_CHECKER_DELAYARM_TEST_NAME, TRUE, TRUE, TRUE,
                   U_BOOL, "", slot, 0);

      // Set measurement parameters
      // Rising edge, VOH, large number of periods per sample
      DutyCycleParameters[0].StartEdge = RisingEdge;
      DutyCycleParameters[0].StartThreshold = Voh;
      DutyCycleParameters[0].MuxMode = false;
      DutyCycleParameters[0].EventsPerSample =
          QTMU_CHECKER_DUTY_CYCLE_EVENTS_PER_SAMPLE;
      DutyCycleParameters[0].Samples = 1;
      // Rising edge, VOL, large number of periods per sample
      DutyCycleParameters[1].StartEdge = RisingEdge;
      DutyCycleParameters[1].StartThreshold = Vol;
      DutyCycleParameters[1].MuxMode = false;
      DutyCycleParameters[1].EventsPerSample =
          QTMU_CHECKER_DUTY_CYCLE_EVENTS_PER_SAMPLE;
      DutyCycleParameters[1].Samples = 1;
      // Falling edge, VOH, large number of periods per sample
      DutyCycleParameters[2].StartEdge = FallingEdge;
      DutyCycleParameters[2].StartThreshold = Voh;
      DutyCycleParameters[2].MuxMode = false;
      DutyCycleParameters[2].EventsPerSample =
          QTMU_CHECKER_DUTY_CYCLE_EVENTS_PER_SAMPLE;
      DutyCycleParameters[2].Samples = 1;
      // Falling edge, VOL, large number of periods per sample
      DutyCycleParameters[3].StartEdge = FallingEdge;
      DutyCycleParameters[3].StartThreshold = Vol;
      DutyCycleParameters[3].MuxMode = false;
      DutyCycleParameters[3].EventsPerSample =
          QTMU_CHECKER_DUTY_CYCLE_EVENTS_PER_SAMPLE;
      DutyCycleParameters[3].Samples = 1;

      // Set the arming mode parameters that we want to test
      // CPU Trigger
      ArmParameters.ArmingMode = ArmSelf;
      ArmParameters.TimeDelay = 0.0;
      ArmParameters.EventDelay = 0;

      QtmuForceAllTests();

      // Loop for all signal inputs
      for (channel = QTMU_SIGNAL1_A;
           channel <= QTMU_SIGNAL_INPUTS_PER_BOARD; channel++) {
         // Test only those that passed the connectivity test

         if (DirectPathConnectivity[channel] || ForceAll) {
            sprintf(msg, "%s (Direct path, CPU Arm)",
                    qtmu_channel_names[channel]);

            // Connect path to calbus
            qtmu->ConnectDirectPath(slot, channel, FilterNotSpecified,
                                    QTMU_MIN_DIRECT_PATH_VOLTAGE,
                                    QTMU_MAX_DIRECT_PATH_VOLTAGE);
            qtmu->ConnectCalBusPath(slot, channel);
            qtmu->WaituSec(2 * QTMU_RELAY_DELAY);
            // Set signal levels
            qtmu->SetVol(slot, channel, QTMU_CHECKER_DUTY_CYCLE_VOL);
            qtmu->SetVolHyst(slot, channel, QTMU_CHECKER_VOL_HYST);
            qtmu->SetVoh(slot, channel, QTMU_CHECKER_DUTY_CYCLE_VOH);
            qtmu->SetVohHyst(slot, channel, QTMU_CHECKER_VOH_HYST);

            for (MeasurementMode = 0;
                 MeasurementMode <
                 QTMU_CHECKER_DUTY_CYCLE_MEASUREMENT_MODES;
                 MeasurementMode++) {
               BOOL pass_mode = TRUE;
               ArmParameters.TimeDelay = 29.0E-6;
               if (MeasurementMode % 2)
                  ArmParameters.TimeDelay = 35.0E-6;

               StopSelfTestWaveform(slot);
               qtmu->WaituSec(QTMU_RELAY_DELAY);
               // Set the measurement mode
               qtmu->SetArmMode(slot, channel, &ArmParameters);
               qtmu->SetDutyCycleMode(slot, channel,
                                      &DutyCycleParameters
                                      [MeasurementMode]);
               // Start the measurement
               qtmu->Start(slot, channel);
               SkipEventWaveForm(slot, Period, PulseWidth, NumPulse);
               wait_time =
                   int ((QTMU_CHECKER_SELF_TEST_PERIOD * 1.0E6 *
                         DutyCycleParameters[MeasurementMode].
                         EventsPerSample) * 25);
               wait_time += wait_time / 10;
               if (wait_time < (1 << 16) - 1) {
                  qtmu->WaituSec(wait_time);
               } else {
                  WaitmSec(wait_time / 10000);
               }
               qtmu->MeasurementStatus(slot, channel, &done);
               duty_cycle = 0.0;

               if ((MeasurementMode % 2) && !done) {
                  sprintf(test_description, "Duty cycle %s ",
                          meas_msg[MeasurementMode]);
                  pass_mode &=
                      tester->DLog(QTMU_CHECKER_DELAYARM_TEST_NUMBER +
                                   (channel * 100 + 1) + MeasurementMode,
                                   test_description, duty_cycle, 0., 0.,
                                   U_PERCENT, msg, slot, channel);

               }

               else {
                  qtmu->ReadMeasurements(slot, channel, &num_measurements,
                                         &event_count, &measured_value);
                  if (num_measurements) {
                     if (num_measurements == 1) {
                        duty_cycle = *measured_value;
                     }

                  }
                  if (measured_value) {
                     delete[]measured_value;
                     measured_value = NULL;
                  }
                  if (event_count) {
                     delete[]event_count;
                     event_count = NULL;
                  }

                  if (DutyCycleParameters[MeasurementMode].StartEdge ==
                      RisingEdge) {
                     duty_cycle_min =
                         QTMU_CHECKER_MIN_POSITIVE_DUTY_CYCLE_DELAY;
                     duty_cycle_max =
                         QTMU_CHECKER_MAX_POSITIVE_DUTY_CYCLE_DELAY;
                  } else {
                     duty_cycle_min =
                         QTMU_CHECKER_MIN_NEGATIVE_DUTY_CYCLE_DELAY;
                     duty_cycle_max =
                         QTMU_CHECKER_MAX_NEGATIVE_DUTY_CYCLE_DELAY;
                  }
                  sprintf(test_description, "Duty cycle %s ",
                          meas_msg[MeasurementMode]);
                  pass_mode &=
                      tester->DLog(QTMU_CHECKER_DELAYARM_TEST_NUMBER +
                                   (channel * 100 + 1) + MeasurementMode,
                                   test_description, duty_cycle,
                                   duty_cycle_min * 100.,
                                   duty_cycle_max * 100., U_PERCENT, msg,
                                   slot, channel);
               }


               if (!pass_mode) {
                  all_pass = FALSE;
               }

               debug = tester->GetParmBool("DEBUG_LOOP");
               option = tester->GetParmBool("TEST_OPTION");
               option_loop = option ^ pass_mode;
               if (!option_loop) {
                  while (debug) {
                     qtmu->SetDutyCycleMode(slot, channel,
                                            &DutyCycleParameters
                                            [MeasurementMode]);
                     qtmu->Start(slot, channel);
                     SkipEventWaveForm(slot, Period, PulseWidth, NumPulse);
                  }
               }
            }

            StopSelfTestWaveform(slot);
            // Disconnect the path from the calbus
            qtmu->DisconnectPath(slot, channel);
            qtmu->WaituSec(QTMU_RELAY_DELAY);
         }
      }

      // log result
      const char *testName =
          QTMU_CHECKER_DELAYARM_TEST_NAME " (TED->Stop ACAM)";
      if (!all_pass) {
         tester->DLogFailMessage(slot, 0, AUTONUM, testName, "FAILED");
      } else {
         tester->DLogTestMessage(0, "Slot %d - %s PASSED", slot, testName);
      }

   }
   return all_pass ? true : false;
}


//---------------------------------------------------------------------------------------------------------------------
//// QtmuAutoRetriggerTest
//// 1 pulse = 303nS period  FPGA generates 20 pulses = 6000nS 
//// AutoRetrigger Test is set in two modes:  
//// AutoRetrigger = 2; and AutoRetrigger = 8
//// AutoRetrigger = 2 should read back 150nS pulse of a waveform
//// AutoRetrigger = 8 should read back 0 pulse of a waveform or timeout
//// AutoRetrigger = How many trigger pulse can be issue based on this formular
//// Total period wavefrom = 1 period waveform X number of waveform   
////                            300nS           X 20
//// How many trigger can be issue? take 3 completed waveform for 1 trigger
//// Trigger Period                      3 X 300nS  = 900nS
//// Number of Trigger  =  Total period waveform / Trigger Period
////                         6000nS / 900nS = 6.7 ~=7  
//// So the Max can issue is 7  
//// Test will get time out if number of sample is 8
//---------------------------------------------------------------------------------------------------------------------
bool QtmuAutoReTriggerTest(UINT slot)
{
   QtmuPulseWidthParameters
       PulseWidthParameters[QTMU_CHECKER_PULSE_WIDTH_MEASUREMENT_MODES];
   QtmuArmParameters ArmParameters;
   unsigned int channel;
   unsigned int num_measurements;
   unsigned int MeasurementMode;
   double pulse_width;
   double pw_min;
   double pw_max;
   double *measured_value;
   unsigned long *event_count = NULL;
   char msg[512];
   char *meas_msg[QTMU_CHECKER_PULSE_WIDTH_MEASUREMENT_MODES] =
       { "Pos VOH-VOH", "Pos VOL-VOL", "Pos VOL-VOH", "Neg VOH-VOH",
"Neg VOH-VOL", "Neg VOL-VOL" };
   char test_description[128];
   bool done;
   BOOL all_pass = TRUE;
   BOOL debug = TRUE;
   BOOL option = TRUE;
   BOOL option_loop = TRUE;
   unsigned int Period = 9, PulseWidth = 4, NumPulse = 20;      // NumPulse = 20;

   if (QtmuGoodForBurst(slot)) {
      // initial dlog
      tester->DLog(QTMU_CHECKER_AUTO_RETRIGGER_TEST_NUMBER,
                   QTMU_CHECKER_AUTO_RETRIGGER_TEST_NAME, TRUE, TRUE, TRUE,
                   U_BOOL, "", slot, 0);
      int NumberSamples = 1;
      // Set measurement parameters
      // Rising edge - VOH to VOH
      PulseWidthParameters[0].StartEdge = RisingEdge;
      PulseWidthParameters[0].StartThreshold = Voh;
      PulseWidthParameters[0].StopThreshold = Voh;
      PulseWidthParameters[0].Samples = NumberSamples;

      // Rising edge - VOL to VOL
      PulseWidthParameters[1].StartEdge = RisingEdge;
      PulseWidthParameters[1].StartThreshold = Vol;
      PulseWidthParameters[1].StopThreshold = Vol;
      PulseWidthParameters[1].Samples = NumberSamples;
      // Rising edge - VOL to VOH
      PulseWidthParameters[2].StartEdge = RisingEdge;
      PulseWidthParameters[2].StartThreshold = Vol;
      PulseWidthParameters[2].StopThreshold = Voh;
      PulseWidthParameters[2].Samples = NumberSamples;
      // Falling edge - VOH to VOH
      PulseWidthParameters[3].StartEdge = FallingEdge;
      PulseWidthParameters[3].StartThreshold = Voh;
      PulseWidthParameters[3].StopThreshold = Voh;
      PulseWidthParameters[3].Samples = NumberSamples;
      // Falling edge - VOH to VOL
      PulseWidthParameters[4].StartEdge = FallingEdge;
      PulseWidthParameters[4].StartThreshold = Voh;
      PulseWidthParameters[4].StopThreshold = Vol;
      PulseWidthParameters[4].Samples = NumberSamples;
      // Falling edge - VOL to VOL
      PulseWidthParameters[5].StartEdge = FallingEdge;
      PulseWidthParameters[5].StartThreshold = Vol;
      PulseWidthParameters[5].StopThreshold = Vol;
      PulseWidthParameters[5].Samples = NumberSamples;
      // measured_value = new double[katieSamples];

      ArmParameters.ArmingMode = ArmSelf;
      ArmParameters.TimeDelay = 0.0;
      ArmParameters.EventDelay = 0;

      QtmuForceAllTests();
      // Loop for all signal inputs
      for (channel = QTMU_SIGNAL1_A;
           channel <= QTMU_SIGNAL_INPUTS_PER_BOARD; channel++) {

         if (DirectPathConnectivity[channel] || ForceAll) {
            sprintf(msg, "%s (Direct path, ArmSelf)",
                    qtmu_channel_names[channel]);

            // Connect path to calbus
            qtmu->ConnectDirectPath(slot, channel, FilterNotSpecified,
                                    QTMU_MIN_DIRECT_PATH_VOLTAGE,
                                    QTMU_MAX_DIRECT_PATH_VOLTAGE);
            qtmu->ConnectCalBusPath(slot, channel);
            qtmu->WaituSec(2 * QTMU_RELAY_DELAY);
            // Set signal levels
            qtmu->SetVol(slot, channel, QTMU_CHECKER_PULSE_WIDTH_VOL);
            qtmu->SetVolHyst(slot, channel, QTMU_CHECKER_VOL_HYST);
            qtmu->SetVoh(slot, channel, QTMU_CHECKER_PULSE_WIDTH_VOH);
            qtmu->SetVohHyst(slot, channel, QTMU_CHECKER_VOH_HYST);

            for (MeasurementMode = 0;
                 MeasurementMode <
                 QTMU_CHECKER_PULSE_WIDTH_MEASUREMENT_MODES;
                 MeasurementMode++) {
               BOOL pass = TRUE;
               // Set the measurement mode
               if (MeasurementMode % 2) {
                  NumberSamples = 8;
                  //NumberSamples = 10;
                  for (int sample = 0; sample < 6; sample++)
                     PulseWidthParameters[sample].Samples = NumberSamples;
               } else {
                  NumberSamples = 7;
                  for (int sample = 0; sample < 6; sample++)
                     PulseWidthParameters[sample].Samples = NumberSamples;
               }
               qtmu->SetPulseWidthMode(slot, channel,
                                       &PulseWidthParameters
                                       [MeasurementMode]);
               if (MeasurementMode < 3)
                  ArmParameters.ArmingParameters.ArmSelfParameters.
                      ArmingEdge = FallingEdge;
               else
                  ArmParameters.ArmingParameters.ArmSelfParameters.
                      ArmingEdge = RisingEdge;

               qtmu->SetArmMode(slot, channel, &ArmParameters);

               // Start the measurement
               qtmu->Start(slot, channel);
               // and now start the self-test waveform
               SkipEventWaveForm(slot, Period, PulseWidth, NumPulse);
               qtmu->WaituSec(int (QTMU_CHECKER_SELF_TEST_PERIOD * 1.0E6) *
                              25);
               // Make sure the measurement has completed
               qtmu->MeasurementStatus(slot, channel, &done);
               pulse_width = 0.0;

               if ((MeasurementMode % 2) && !done) {
                  /*qtmu->ReadMeasurements(slot, channel, &num_measurements, &event_count, &measured_value);
                     if (num_measurements) 
                     {
                     pulse_width = *measured_value;
                     if(measured_value){
                     delete[] measured_value;
                     measured_value = NULL;
                     }
                     }
                     if(event_count){
                     delete[] event_count;
                     event_count = NULL;
                     } */
                  pass &=
                      tester->
                      DLog(QTMU_CHECKER_AUTO_RETRIGGER_TEST_NUMBER +
                           (channel * 100) + (MeasurementMode + 1),
                           test_description, pulse_width, 0.0, 0.0, U_us,
                           msg, slot, channel);
               }

               else {
                  qtmu->ReadMeasurements(slot, channel, &num_measurements,
                                         &event_count, &measured_value);
                  if (num_measurements) {
                     pulse_width = *measured_value;
                     if (measured_value) {
                        delete[]measured_value;
                        measured_value = NULL;
                     }
                  }
                  if (event_count) {
                     delete[]event_count;
                     event_count = NULL;
                  }

                  sprintf(test_description, "Pulse width %s ",
                          meas_msg[MeasurementMode]);
                  if (PulseWidthParameters[MeasurementMode].StartEdge ==
                      RisingEdge) {
                     pw_min =
                         QTMU_CHECKER_MIN_POSITIVE_PULSE_WIDTH_RETRIGGER;
                     pw_max =
                         QTMU_CHECKER_MAX_POSITIVE_PULSE_WIDTH_RETRIGGER;
                  } else {
                     pw_min =
                         QTMU_CHECKER_MIN_NEGATIVE_PULSE_WIDTH_RETRIGGER;
                     pw_max =
                         QTMU_CHECKER_MAX_NEGATIVE_PULSE_WIDTH_RETRIGGER;
                  }
                  pass &=
                      tester->
                      DLog(QTMU_CHECKER_AUTO_RETRIGGER_TEST_NUMBER +
                           (channel * 100) + (MeasurementMode + 1),
                           test_description, pulse_width, pw_min, pw_max,
                           U_us, msg, slot, channel);
               }


               if (!pass) {
                  all_pass = false;
               }
//*********************************************
//THIS SECTION IS FOR TROUBLE SHOOTING
//option (1) ^ Pass (1) = 0
//option (0) ^ Pass (0) = 0
//Debug = by default = False

               debug = tester->GetParmBool("DEBUG_LOOP");
               option = tester->GetParmBool("TEST_OPTION");
               option_loop = option ^ pass;
               if (!option_loop) {
                  while (debug) {
                     qtmu->SetArmMode(slot, channel, &ArmParameters);
                     qtmu->Start(slot, channel);
                     SkipEventWaveForm(slot, Period, PulseWidth, NumPulse);
                  }
               }
//*********************************************   
            }
         }
         StopSelfTestWaveform(slot);
         qtmu->DisconnectPath(slot, channel);
         qtmu->WaituSec(QTMU_RELAY_DELAY);
      }

      // log result
      const char *testName =
          QTMU_CHECKER_AUTO_RETRIGGER_TEST_NAME
          " (TED->Stop & Start ACAMs)";
      if (!all_pass) {
         tester->DLogFailMessage(slot, 0, AUTONUM, testName, "FAILED");
      } else {
         tester->DLogTestMessage(0, "Slot %d - %s PASSED", slot, testName);
      }

   }
   return all_pass ? true : false;
}






static bool QtmuGoodMemory(UINT slot)
{
   reg_tmu_turev tmu_turev;
   unsigned long TMUA_rev, TMUB_rev;
   bool Idcheck = true;
   BOOL debugON = false;

   qtmu->ReadRegister(slot, TMUA_TUREV, &tmu_turev.contents);
   TMUA_rev = tmu_turev.contents;
   qtmu->ReadRegister(slot, TMUB_TUREV, &tmu_turev.contents);
   TMUB_rev = tmu_turev.contents;
   debugON = tester->GetParmBool("DEBUG_ON");

   if ((TMUA_rev < 100 || TMUB_rev < 100) || !debugON)
      Idcheck = false;

   return Idcheck;
}

//Debug Address Bit
//Location              address line            Binary                  
//      0-3                                                             0000                            
//      4-7                                     2                       0010                    
//      5-8                                     2,3                     0011
// Take any loction and divide by 4  then convert to binary number. Count from line 2
//

bool QtmuMemoryDebugTest(UINT slot)
{
   reg_tmu_tumemaddr tumemaddr;
   reg_tmu_tumemdat tumemdat;
   unsigned int tmu;
   unsigned int i;
   unsigned long expected_data;
   BOOL pass_overall = TRUE;
   char msg[128];
   BOOL pass_test = TRUE;
   unsigned long addrtest;
   unsigned long datatest;
   BOOL tmuacheck = TRUE;
   BOOL tmubcheck = TRUE;
   BOOL writeloop = TRUE;
   BOOL readloop = TRUE;

   if (QtmuGoodMemory(slot)) {
      // initial log
      tester->DLog(QTMU_CHECKER_DEBUG_MEMORY_TEST_NUMBER,
                   QTMU_CHECKER_DEBUG_MEMORY_TEST_NAME, TRUE, TRUE, TRUE,
                   U_BOOL, "", slot, 0);
      addrtest = tester->GetParmInt("ADDRESS_LOCATION");
      datatest = tester->GetParmInt("DATA_PATTERN");
      tmuacheck = tester->GetParmBool("TMUA");
      tmubcheck = tester->GetParmBool("TMUB");

      if (tmuacheck)
         tmu = QTMU_TMUA;
      if (tmubcheck)
         tmu = QTMU_TMUB;

      writeloop = tester->GetParmBool("WRITE_LOOP");

      tester->DLogTestMessage(0, "Looping External Memory (%s) ",
                              tmu == QTMU_TMUA ? "TMU A" : "TMU B");

      while (writeloop) {
         WaitmSec(100);
         for (i = 0; i < 4; i++) {
            qtmu->SetRegister(slot, tmu_tumemdat_offset[tmu][i], datatest);
            tumemaddr.field.WP1 = 1;
            tumemaddr.field.cmd = TMU_MEMADDR_WRITE;
            tumemaddr.field.WP3 = 1;
            tumemaddr.field.addr = (addrtest >> 2);
            qtmu->SetRegister(slot, tmu_tumemaddr_offset[tmu],
                              tumemaddr.contents);
         }
      }
      readloop = tester->GetParmBool("READ_LOOP");
      while (readloop) {
         WaitmSec(100);
         addrtest = tester->GetParmInt("ADDRESS_LOCATION");
         tumemaddr.field.WP1 = 1;
         tumemaddr.field.cmd = TMU_MEMADDR_READ;
         tumemaddr.field.WP3 = 1;
         tumemaddr.field.addr = (addrtest >> 2);
         qtmu->SetRegister(slot, tmu_tumemaddr_offset[tmu],
                           (tumemaddr.contents & 0x31fffffc));

         for (i = 0; i < 4; i++) {
            qtmu->ReadRegister(slot, tmu_tumemdat_offset[tmu][i],
                               &tumemdat.contents);
            expected_data = datatest;
            if (tumemdat.field.dat != expected_data) {
               pass_test =
                   tester->DLog(QTMU_CHECKER_DEBUG_MEMORY_TEST_NUMBER +
                                (tmu + 1), msg, (int) tumemdat.field.dat,
                                (int) expected_data, (int) expected_data,
                                U_HEX32, "", slot, 0);
               pass_overall = FALSE;
            }
         }
      }


   }
   return pass_overall ? true : false;
}


//---------------------------------------------------------------------------------------------------------------------
// QtmuFilterPerformanceTest 
// 7/18/06 Limits changed
//---------------------------------------------------------------------------------------------------------------------
bool QtmuVerifyFilterPerformanceTest(UINT slot)
{
   QtmuRiseParameters RiseParameters;
   QtmuArmParameters ArmParameters;
   eQtmuFilter filter;
   unsigned int channel;
   unsigned int num_measurements;
   double filtered_rise_time;
   unsigned long *event_count = NULL;
   double *measured_value;
   char msg[512];
   bool done;
   BOOL all_pass = TRUE;
   BOOL debug = TRUE;
   BOOL option = TRUE;
   BOOL option_loop = TRUE;
   double voltageH[3] = { 2.0, 2.0, 1.0 };
   unsigned int Period = 0, NumPulse = 1;
   unsigned int PulseWidthSelect100kFilter[3] = { 3333, 333, 33 };      //10KHZ , 100KHZ, 1MHZ pulse
   unsigned int PulseWidthSelect1MFilter[3] = { 333, 33, 3 };   //100K, 1M, 10M
   unsigned int PulseWidthSelect10MFilter[3] = { 33, 3, 0 };    //1M, 10M, 33M
   double Filter100KHighLimit[3] = { 4130.0E-9, 4130.0E-9, 0.0 };
   double Filter100KLowLimit[3] = { 2130.0E-9, 2130.0E-9, 0.0 };
   double Filter1MHighLimit[3] = { 440.0E-9, 440.0E-9, 0.0 };
   double Filter1MLowLimit[3] = { 240.0E-9, 240.0E-9, 0.0 };
   double Filter10MHighLimit[3] = { 49.0E-9, 49.0E-9, 25.0E-9 };
   double Filter10MLowLimit[3] = { 29.0E-9, 29.0E-9, 5.0E-9 };


   // initial log
   tester->DLog(QTMU_CHECKER_VERIFY_FILTER_PERFORMANCE_TEST_NUMBER,
                QTMU_CHECKER_FILTER_PERFORMANCE_TEST_NAME, TRUE, TRUE,
                TRUE, U_BOOL, "", slot, 0);

   ArmParameters.ArmingMode = ArmImmediate;
   ArmParameters.TimeDelay = 0.0;
   ArmParameters.EventDelay = 0;

   RiseParameters.Samples = 1;
   QtmuForceAllTests();
   // Use "indirect" path signal inputs for all channels
   for (channel = QTMU_SIGNAL1_A; channel <= QTMU_SIGNAL_INPUTS_PER_BOARD;
        channel++) {
      // Set signal levels        
      qtmu->SetRiseMode(slot, channel, &RiseParameters);
      qtmu->SetArmMode(slot, channel, &ArmParameters);

      for (filter = Filter100KHz; filter <= Filter100KHz; filter++) {
         // Only perform this test on channels that (so far) have connectivity
         if (FilteredPathConnectivity[channel][IndirectPath][filter]
             || ForceAll) {
            sprintf(msg, "%s - %s  (IndirectPath)",
                    qtmu_channel_names[channel],
                    qtmu_filter_names[filter]);
            int n = 0;
            for (int w = 0; w < 3; w++) {
               StopSelfTestWaveform(slot);
               qtmu->DisconnectPath(slot, channel);
               qtmu->WaituSec(2 * QTMU_RELAY_DELAY);
               qtmu->SetVol(slot, channel, 250.0E-3);
               qtmu->SetVolHyst(slot, channel, 50.0E-3);
               qtmu->SetVoh(slot, channel, voltageH[w]);
               qtmu->SetVohHyst(slot, channel, 50.0E-3);

               BOOL pass = TRUE;
               // Connect the channel's indirect path 
               qtmu->ConnectDirectPath(slot, channel, filter,
                                       QTMU_MIN_DIRECT_PATH_VOLTAGE,
                                       QTMU_MAX_DIRECT_PATH_VOLTAGE);
               qtmu->WaituSec(2 * QTMU_RELAY_DELAY);
               // Connect the channel to the calbus
               qtmu->ConnectCalBusPath(slot, channel);
               qtmu->WaituSec(2 * QTMU_RELAY_DELAY);

               qtmu->Start(slot, channel);
               SkipEventWaveForm(slot, Period,
                                 PulseWidthSelect100kFilter[w], NumPulse);
               qtmu->WaituSec(int (QTMU_CHECKER_SELF_TEST_PERIOD * 1.0E6) *
                              20);

               qtmu->MeasurementStatus(slot, channel, &done);

               filtered_rise_time = 0.0;
               if (done) {
                  // Read the measured value and the number of measurements obtained
                  qtmu->ReadMeasurements(slot, channel, &num_measurements,
                                         &event_count, &measured_value);

                  if (num_measurements == 1) {
                     filtered_rise_time = *measured_value;
                  }
                  if (num_measurements) {
                     delete[]measured_value;
                     measured_value = NULL;
                  }
                  if (event_count) {
                     delete[]event_count;
                     event_count = NULL;
                  }
               }

               pass &=
                   tester->
                   DLog(QTMU_CHECKER_VERIFY_FILTER_PERFORMANCE_TEST_NUMBER
                        + (channel * 100) + (filter + 1 + n),
                        "Rise time (CPU Arm)", filtered_rise_time,
                        Filter100KLowLimit[w], Filter100KHighLimit[w],
                        U_ns, msg, slot, channel);

               ++n;
               if (!pass) {
                  all_pass = false;
               }
//*********************************************
//THIS SECTION IS FOR TROUBLE SHOOTING
//option (1) ^ Pass (1) = 0
//option (0) ^ Pass (0) = 0
//Debug = by default = False
               BOOL filter100khz = TRUE;
               BOOL filter1mhz = TRUE;
               BOOL filter10mhz = TRUE;
               BOOL filter100 = TRUE;
               BOOL filter1 = TRUE;
               BOOL filter10 = TRUE;
               BOOL filter_option = TRUE;
               debug = tester->GetParmBool("DEBUG_LOOP");
               option = tester->GetParmBool("TEST_OPTION");
               filter100khz = tester->GetParmBool("100KHZ");
               filter100 = (filter100khz && (filter == Filter100KHz));
               filter1mhz = tester->GetParmBool("1MHZ");
               filter1 = (filter1mhz && (filter == Filter1MHz));
               filter10mhz = tester->GetParmBool("10MHZ");
               filter10 = (filter10mhz && (filter == Filter10MHz));
               filter_option = (filter100 || filter1 || filter10);
               option_loop = option ^ pass;
               if (!option_loop) {
                  while (debug && filter_option) {
                     //  Make a period measurement to verify connectivity
                     SkipEventWaveForm(slot, Period,
                                       PulseWidthSelect100kFilter[w],
                                       NumPulse);
                  }
               }
//*********************************************

            }
            StopSelfTestWaveform(slot);
            qtmu->DisconnectPath(slot, channel);
            qtmu->WaituSec(QTMU_RELAY_DELAY);

         }
      }

      for (filter = Filter1MHz; filter <= Filter1MHz; filter++) {
         // Only perform this test on channels that (so far) have connectivity
         if (FilteredPathConnectivity[channel][IndirectPath][filter]
             || ForceAll) {
            sprintf(msg, "%s - %s  (IndirectPath)",
                    qtmu_channel_names[channel],
                    qtmu_filter_names[filter]);
            int n = 2;
            for (int w = 0; w < 3; w++) {
               StopSelfTestWaveform(slot);
               qtmu->DisconnectPath(slot, channel);
               qtmu->WaituSec(QTMU_RELAY_DELAY);
               qtmu->SetVol(slot, channel, 250.0E-3);
               qtmu->SetVolHyst(slot, channel, QTMU_CHECKER_VOL_HYST);
               qtmu->SetVoh(slot, channel, voltageH[w]);
               qtmu->SetVohHyst(slot, channel, QTMU_CHECKER_VOH_HYST);

               BOOL pass = TRUE;
               // Connect the channel's indirect path 
               qtmu->ConnectDirectPath(slot, channel, filter,
                                       QTMU_MIN_DIRECT_PATH_VOLTAGE,
                                       QTMU_MAX_DIRECT_PATH_VOLTAGE);
               // Connect the channel to the calbus
               qtmu->ConnectCalBusPath(slot, channel);
               qtmu->WaituSec(2 * QTMU_RELAY_DELAY);
               qtmu->Start(slot, channel);
               SkipEventWaveForm(slot, Period, PulseWidthSelect1MFilter[w],
                                 NumPulse);
               qtmu->WaituSec(int (QTMU_CHECKER_SELF_TEST_PERIOD * 1.0E6) *
                              20);

               qtmu->MeasurementStatus(slot, channel, &done);

               filtered_rise_time = 0.0;
               if (done) {
                  // Read the measured value and the number of measurements obtained
                  qtmu->ReadMeasurements(slot, channel, &num_measurements,
                                         &event_count, &measured_value);

                  if (num_measurements == 1) {
                     filtered_rise_time = *measured_value;
                  }
                  if (measured_value) {
                     delete[]measured_value;
                     measured_value = NULL;
                  }
                  if (event_count)
                     delete[]event_count;
               }

               pass &=
                   tester->
                   DLog(QTMU_CHECKER_VERIFY_FILTER_PERFORMANCE_TEST_NUMBER
                        + (channel * 100) + (filter + 1 + n),
                        "Rise time (CPU Arm)", filtered_rise_time,
                        Filter1MLowLimit[w], Filter1MHighLimit[w], U_ns,
                        msg, slot, channel);

               ++n;
               if (!pass) {
                  all_pass = false;
               }
               //*********************************************
//THIS SECTION IS FOR TROUBLE SHOOTING
//option (1) ^ Pass (1) = 0
//option (0) ^ Pass (0) = 0
//Debug = by default = False
               BOOL filter100khz = TRUE;
               BOOL filter1mhz = TRUE;
               BOOL filter10mhz = TRUE;
               BOOL filter100 = TRUE;
               BOOL filter1 = TRUE;
               BOOL filter10 = TRUE;
               BOOL filter_option = TRUE;
               debug = tester->GetParmBool("DEBUG_LOOP");
               option = tester->GetParmBool("TEST_OPTION");
               filter100khz = tester->GetParmBool("100KHZ");
               filter100 = (filter100khz && (filter == Filter100KHz));
               filter1mhz = tester->GetParmBool("1MHZ");
               filter1 = (filter1mhz && (filter == Filter1MHz));
               filter10mhz = tester->GetParmBool("10MHZ");
               filter10 = (filter10mhz && (filter == Filter10MHz));
               filter_option = (filter100 || filter1 || filter10);
               option_loop = option ^ pass;
               if (!option_loop) {
                  while (debug && filter_option) {
                     //  Make a period measurement to verify connectivity
                     SkipEventWaveForm(slot, Period,
                                       PulseWidthSelect1MFilter[w],
                                       NumPulse);
                  }
               }
//*********************************************

            }
            StopSelfTestWaveform(slot);
            qtmu->DisconnectPath(slot, channel);
            qtmu->WaituSec(QTMU_RELAY_DELAY);

         }
      }


      for (filter = Filter10MHz; filter <= Filter10MHz; filter++) {
         // Only perform this test on channels that (so far) have connectivity
         if (FilteredPathConnectivity[channel][IndirectPath][filter]
             || ForceAll) {
            sprintf(msg, "%s - %s  (IndirectPath)",
                    qtmu_channel_names[channel],
                    qtmu_filter_names[filter]);
            int n = 4;
            for (int w = 0; w < 3; w++) {
               StopSelfTestWaveform(slot);
               qtmu->DisconnectPath(slot, channel);
               qtmu->WaituSec(2 * QTMU_RELAY_DELAY);
               qtmu->SetVol(slot, channel, 250.0E-3);
               qtmu->SetVolHyst(slot, channel, QTMU_CHECKER_VOL_HYST);
               qtmu->SetVoh(slot, channel, voltageH[w]);
               qtmu->SetVohHyst(slot, channel, QTMU_CHECKER_VOH_HYST);

               BOOL pass = TRUE;
               // Connect the channel's indirect path 
               qtmu->ConnectDirectPath(slot, channel, filter,
                                       QTMU_MIN_DIRECT_PATH_VOLTAGE,
                                       QTMU_MAX_DIRECT_PATH_VOLTAGE);
               qtmu->WaituSec(QTMU_RELAY_DELAY);
               // Connect the channel to the calbus
               qtmu->ConnectCalBusPath(slot, channel);
               qtmu->WaituSec(QTMU_RELAY_DELAY);
               qtmu->Start(slot, channel);
               // and now start the self-test waveform
               //   StartSelfTestWaveform(slot, 12.0E-6);
               // Wait a while to make sure the measurement has completed
               SkipEventWaveForm(slot, Period,
                                 PulseWidthSelect10MFilter[w], NumPulse);
               qtmu->WaituSec(int (QTMU_CHECKER_SELF_TEST_PERIOD * 1.0E6) *
                              20);
               qtmu->MeasurementStatus(slot, channel, &done);

               filtered_rise_time = 0.0;
               if (done) {
                  // Read the measured value and the number of measurements obtained
                  qtmu->ReadMeasurements(slot, channel, &num_measurements,
                                         &event_count, &measured_value);

                  if (num_measurements == 1) {
                     filtered_rise_time = *measured_value;
                  }
                  if (num_measurements) {
                     delete[]measured_value;
                  }
                  if (event_count)
                     delete[]event_count;
               }

               pass &=
                   tester->
                   DLog(QTMU_CHECKER_VERIFY_FILTER_PERFORMANCE_TEST_NUMBER
                        + (channel * 100) + (filter + 1 + n),
                        "Rise time (CPU Arm)", filtered_rise_time,
                        Filter10MLowLimit[w], Filter10MHighLimit[w], U_ns,
                        msg, slot, channel);

               ++n;
               if (!pass) {
                  all_pass = false;
               }
//*********************************************
//THIS SECTION IS FOR TROUBLE SHOOTING
//option (1) ^ Pass (1) = 0
//option (0) ^ Pass (0) = 0
//Debug = by default = False
               BOOL filter100khz = TRUE;
               BOOL filter1mhz = TRUE;
               BOOL filter10mhz = TRUE;
               BOOL filter100 = TRUE;
               BOOL filter1 = TRUE;
               BOOL filter10 = TRUE;
               BOOL filter_option = TRUE;
               debug = tester->GetParmBool("DEBUG_LOOP");
               option = tester->GetParmBool("TEST_OPTION");
               filter100khz = tester->GetParmBool("100KHZ");
               filter100 = (filter100khz && (filter == Filter100KHz));
               filter1mhz = tester->GetParmBool("1MHZ");
               filter1 = (filter1mhz && (filter == Filter1MHz));
               filter10mhz = tester->GetParmBool("10MHZ");
               filter10 = (filter10mhz && (filter == Filter10MHz));
               filter_option = (filter100 || filter1 || filter10);
               option_loop = option ^ pass;
               if (!option_loop) {
                  while (debug && filter_option) {
                     //  Make a period measurement to verify connectivity
                     SkipEventWaveForm(slot, Period,
                                       PulseWidthSelect10MFilter[w],
                                       NumPulse);
                  }
               }
//*********************************************

            }
            StopSelfTestWaveform(slot);
            qtmu->DisconnectPath(slot, channel);
            qtmu->WaituSec(QTMU_RELAY_DELAY);

         }
      }
   }

   // log result
   const char *testName =
       QTMU_CHECKER_FILTER_PERFORMANCE_TEST_NAME
       " (TED->Stop & Start ACAMs)";
   if (!all_pass) {
      tester->DLogFailMessage(slot, 0, AUTONUM, testName, "FAILED");
   } else {
      tester->DLogTestMessage(0, "Slot %d - %s PASSED", slot, testName);
   }

   return all_pass ? true : false;
}




//---------------------------------------------------------------------------------------------------------------------
// QtmuHysteresisTest 
// 7/18/06 Limits changed
//---------------------------------------------------------------------------------------------------------------------
bool QtmuHysteresisTest(UINT slot)
{
   QtmuRiseParameters RiseParameters;
   QtmuArmParameters ArmParameters;
   eQtmuFilter filter;
   unsigned int channel;
   unsigned int num_measurements;
   double filtered_rise_time;
   unsigned long *event_count = NULL;
   double *measured_value;
   char msg[512];
   bool done;
   BOOL all_pass = TRUE;
   BOOL debug = TRUE;
   BOOL option = TRUE;
   BOOL option_loop = TRUE;

   // initial log
   tester->DLog(QTMU_CHECKER_HYSTERESIS_TEST_NUMBER,
                QTMU_CHECKER_HYSTERESIS_TEST_NAME, TRUE, TRUE, TRUE,
                U_BOOL, "", slot, 0);

   ArmParameters.ArmingMode = ArmImmediate;
   ArmParameters.TimeDelay = 0.0;
   ArmParameters.EventDelay = 0;

   RiseParameters.Samples = 1;
   QtmuForceAllTests();
   // Use "indirect" path signal inputs for all channels
   for (channel = QTMU_SIGNAL1_A; channel <= QTMU_SIGNAL_INPUTS_PER_BOARD;
        channel++) {
      // Set the measurement mode
      qtmu->SetRiseMode(slot, channel, &RiseParameters);
      qtmu->SetArmMode(slot, channel, &ArmParameters);

      for (filter = Filter100KHz; filter <= Filter100KHz; filter++) {
         // Only perform this test on channels that (so far) have connectivity
         if (FilteredPathConnectivity[channel][IndirectPath][filter]
             || ForceAll) {
            sprintf(msg, "%s - %s  (IndirectPath VOL)",
                    qtmu_channel_names[channel],
                    qtmu_filter_names[filter]);

            BOOL pass = TRUE;
            // Connect the channel's indirect path 
            qtmu->ConnectDirectPath(slot, channel, filter,
                                    QTMU_MIN_DIRECT_PATH_VOLTAGE,
                                    QTMU_MAX_DIRECT_PATH_VOLTAGE);
            // Connect the channel to the calbus
            qtmu->ConnectCalBusPath(slot, channel);
            qtmu->WaituSec(2 * QTMU_RELAY_DELAY);
            //    StartSelfTestWaveform(slot, QTMU_CHECKER_SELF_TEST_PERIOD);
            double voltset = 0.7;
            double voltsetb = 0.5;
            double a = 0.0;
            const int arrr = 11;
            double filterarry[arrr];
            int i = 0;
            while (a < 0.108) {
               StopSelfTestWaveform(slot);
               WaitmSec(10);
               qtmu->SetVol(slot, channel, voltsetb);
               qtmu->SetVolHyst(slot, channel, a);
               qtmu->SetVoh(slot, channel, voltset);
               qtmu->SetVohHyst(slot, channel, 0.0);

               qtmu->Start(slot, channel);
               StartSelfTestWaveform(slot, QTMU_CHECKER_SELF_TEST_PERIOD);
               qtmu->WaituSec(int (QTMU_CHECKER_SELF_TEST_PERIOD * 1.0E6) *
                              20);
               qtmu->MeasurementStatus(slot, channel, &done);
               filtered_rise_time = 0.0;
               if (done) {
                  // Read the measured value and the number of measurements obtained
                  qtmu->ReadMeasurements(slot, channel, &num_measurements,
                                         &event_count, &measured_value);

                  if (num_measurements == 1) {
                     filtered_rise_time = *measured_value;
                  }
                  if (num_measurements) {
                     delete[]measured_value;
                  }
                  if (event_count)
                     delete[]event_count;
               }
//pass &= tester->DLog(QTMU_CHECKER_FILTER_PERFORMANCE_TEST_NUMBER+(channel*100)+(filter+1),
//                                       "Rise time (CPU Arm)" , filtered_rise_time, FilterPerformanceMinRiseTime[filter], FilterPerformanceMaxRiseTime[filter], U_ns, msg, slot,channel);

               filterarry[i] = filtered_rise_time;
               i++;
               a += 0.01;


            }



//pass &= tester->DLog(QTMU_CHECKER_FILTER_PERFORMANCE_TEST_NUMBER+(channel*100)+(filter+1),
//                             "Rise sum1 Rise time (CPU Arm)" , sum1, FilterPerformanceMinRiseTime[filter], FilterPerformanceMaxRiseTime[filter], U_ns, msg, slot,channel);

            double minimum = filterarry[0];

            // Compare the members
            for (int c = 0; c < arrr; ++c) {
               if (filterarry[c] < minimum)
                  minimum = filterarry[c];
            }

            double maximum = filterarry[0];
            for (int d = 0; d < arrr; ++d) {
               if (filterarry[d] > maximum)
                  maximum = filterarry[d];
            }
            double hysteresis = 0.0;
            hysteresis = (maximum - minimum);
            abs(hysteresis);

//      pass &= tester->DLog(QTMU_CHECKER_FILTER_PERFORMANCE_TEST_NUMBER+(channel*100)+(filter+1),
//                             "hyste Rise time (CPU Arm)" , hysteresis, 0.0, 9.0E-9, U_ns, msg, slot,channel);

            double slew1 = 0.0, check1 = 0.0;
            double pointfirst = 0.0;
            double pointlast = 0.0;
            pointfirst = filterarry[0];
            pointlast = filterarry[10];
            slew1 = (a - 0.01) / (pointlast - pointfirst);      //due to negative slope
            check1 = abs(slew1 * 1E-6);

            //If the hysteresis does not work, the gap from first run to last run does not change
            //much.. So if it does not change much  the check1 should be some where 50 or higher..
            pass &=
                tester->DLog(QTMU_CHECKER_HYSTERESIS_TEST_NUMBER +
                             (channel * 100) + (filter + 1),
                             "Hysteresis(CPU Arm)", check1, 0.2, 5.0,
                             U_NULL, msg, slot, channel);

            double aa = 0.0;
            const int arrrr = 11;
            double filterarryy[arrrr];
            int ii = 0;
            while (aa < 0.108) {
               StopSelfTestWaveform(slot);
               WaitmSec(10);
               qtmu->SetVol(slot, channel, voltsetb);
               qtmu->SetVolHyst(slot, channel, 0.0);
               qtmu->SetVoh(slot, channel, voltset);
               qtmu->SetVohHyst(slot, channel, aa);

               sprintf(msg, "%s - %s  (IndirectPath VOH)",
                       qtmu_channel_names[channel],
                       qtmu_filter_names[filter]);

               qtmu->Start(slot, channel);
               StartSelfTestWaveform(slot, QTMU_CHECKER_SELF_TEST_PERIOD);
               qtmu->WaituSec(int (QTMU_CHECKER_SELF_TEST_PERIOD * 1.0E6) *
                              20);
               qtmu->MeasurementStatus(slot, channel, &done);
               filtered_rise_time = 0.0;
               if (done) {
                  // Read the measured value and the number of measurements obtained
                  qtmu->ReadMeasurements(slot, channel, &num_measurements,
                                         &event_count, &measured_value);

                  if (num_measurements == 1) {
                     filtered_rise_time = *measured_value;
                  }
                  if (num_measurements) {
                     delete[]measured_value;
                  }
                  if (event_count)
                     delete[]event_count;
               }
//pass &= tester->DLog(QTMU_CHECKER_FILTER_PERFORMANCE_TEST_NUMBER+(channel*100)+(filter+1),
               //                            " Rise time (CPU Arm)" , filtered_rise_time, FilterPerformanceMinRiseTime[filter], FilterPerformanceMaxRiseTime[filter], U_ns, msg, slot,channel);

               filterarryy[ii] = filtered_rise_time;
               ii++;
               aa += 0.01;
            }


//pass &= tester->DLog(QTMU_CHECKER_FILTER_PERFORMANCE_TEST_NUMBER+(channel*100)+(filter+1),
//                             "Fall Sum2 Rise time (CPU Arm)" , sum2, FilterPerformanceMinRiseTime[filter], FilterPerformanceMaxRiseTime[filter], U_ns, msg, slot,channel);

            double minimumm = filterarryy[0];

            // Compare the members
            for (int c = 0; c < arrrr; ++c) {
               if (filterarryy[c] < minimumm)
                  minimumm = filterarryy[c];
            }

            double maximumm = filterarryy[0];
            for (int d = 0; d < arrrr; ++d) {
               if (filterarryy[d] > maximumm)
                  maximumm = filterarryy[d];
            }
            double hysteresiss = 0.0;
            hysteresiss = (maximumm - minimumm);
            abs(hysteresiss);

//      pass &= tester->DLog(QTMU_CHECKER_FILTER_PERFORMANCE_TEST_NUMBER+(channel*100)+(filter+1),
            //                            "hyster Rise time (CPU Arm)" , hysteresiss, 0.0, 9.0E-9, U_ns, msg, slot,channel);

            double slew2 = 0.0, check2 = 0.0;
            double pointfirst1 = 0.0;
            double pointlast1 = 0.0;
            pointfirst1 = filterarryy[0];
            pointlast1 = filterarryy[10];
            slew2 = (aa - 0.01) / (pointlast1 - pointfirst1);   //due to positive slope
            check2 = abs(slew2 * 1E-6);
            pass &=
                tester->DLog(QTMU_CHECKER_HYSTERESIS_TEST_NUMBER +
                             (channel * 100) + (filter + 1),
                             "Hysteresis (CPU Arm)", check2, 0.0, 5.0,
                             U_NULL, msg, slot, channel);

            double Hysvolt = 0.0;
            BOOL VOH_Select = TRUE;
            BOOL VOL_Select = TRUE;
            if (!pass) {
               all_pass = FALSE;
            }
//*********************************************
//THIS SECTION IS FOR TROUBLE SHOOTING
//option (1) ^ Pass (1) = 0
//option (0) ^ Pass (0) = 0
//Debug = by default = False

            debug = tester->GetParmBool("DEBUG_LOOP");
            option = tester->GetParmBool("TEST_OPTION");
            Hysvolt = tester->GetParmFloat("Hystere");
            VOH_Select = tester->GetParmBool("VOH_HYSTERESIS");
            VOL_Select = tester->GetParmBool("VOL_HYSTERESIS");
            option_loop = option ^ pass;
            if (!option_loop) {
               if (debug) {
                  tester->
                      DLogTestMessage
                      (1, " Looping channel - %s - %s  (IndirectPath VOH & VOL)",
                       qtmu_channel_names[channel],
                       qtmu_filter_names[filter]);
               }
               while (debug) {
                  if (VOH_Select) {
                     qtmu->SetVol(slot, channel, 1.0);
                     qtmu->SetVolHyst(slot, channel, 0.0);
                     qtmu->SetVoh(slot, channel, 1.0);
                     qtmu->SetVohHyst(slot, channel, Hysvolt);
                     qtmu->Start(slot, channel);
                     WaitmSec(100);
                  }
                  if (VOL_Select) {
                     qtmu->SetVol(slot, channel, 1.0);
                     qtmu->SetVolHyst(slot, channel, Hysvolt);
                     qtmu->SetVoh(slot, channel, 1.0);
                     qtmu->SetVohHyst(slot, channel, 0.0);
                     qtmu->Start(slot, channel);
                     WaitmSec(100);
                  }
               }
            }
//*********************************************

            StopSelfTestWaveform(slot);
            qtmu->DisconnectPath(slot, channel);
            qtmu->WaituSec(QTMU_RELAY_DELAY);
         }
      }
   }

   // log result
   const char *testName =
       QTMU_CHECKER_HYSTERESIS_TEST_NAME " (TED->Stop & Start ACAMs)";
   if (!all_pass) {
      tester->DLogFailMessage(slot, 0, AUTONUM, testName, "FAILED");
   } else {
      tester->DLogTestMessage(0, "Slot %d - %s PASSED", slot, testName);
   }

   return all_pass ? true : false;
}

//---------------------------------------------------------------------------------------------------------------------
// QtmuIndirectTriggerConnectivityTest
//---------------------------------------------------------------------------------------------------------------------
bool QtmuTriggerHysteresisTest(UINT slot)
{
   eQtmuPath path;
   eQtmuFilter filter;
   unsigned int channel;
   unsigned int trigger;
   unsigned int num_measurements;
   double *measured_value;
   char msg[512];
   bool done;
   BOOL all_pass = TRUE;
   BOOL debug = TRUE;
   BOOL option = TRUE;
   BOOL option_loop = TRUE;
   double filtered_rise_time;
   unsigned long *event_count = NULL;

   QtmuRiseParameters RiseParameters;

   QtmuArmParameters ArmParameters;
   ArmParameters.ArmingMode = ArmTriggerPath;
   ArmParameters.TimeDelay = 0.0;
   ArmParameters.EventDelay = 0;

   RiseParameters.Samples = 1;
   // initial log
   tester->DLog(QTMU_CHECKER_TRIGGER_HYSTERESIS_TEST_NUMBER,
                QTMU_CHECKER_TRIGGER_HYSTERESIS_TEST_NAME, TRUE, TRUE,
                TRUE, U_BOOL, "", slot, 0);
   QtmuForceAllTests();
   for (trigger = QTMU_TRIGGER1; trigger <= QTMU_TRIGGER4; trigger++) {
      BOOL pass = TRUE;
      if (FindSignalInputForTrigger(trigger, &channel, &path, &filter)) {

         // Connect the available signal input to the calbus
         switch (path) {
         case DirectPath:
         case IndirectPath:
            qtmu->ConnectDirectPath(slot, channel, filter,
                                    QTMU_MIN_DIRECT_PATH_VOLTAGE,
                                    QTMU_MAX_DIRECT_PATH_VOLTAGE);
            break;
         case BufferedPath_25V:
            qtmu->ConnectBufferedPath(slot, channel, filter,
                                      QTMU_MIN_BUFFERED_PATH_25V_VOLTAGE,
                                      QTMU_MAX_BUFFERED_PATH_25V_VOLTAGE);
            break;
         case BufferedPath_100V:
         default:
            qtmu->ConnectBufferedPath(slot, channel, filter,
                                      QTMU_MIN_BUFFERED_PATH_100V_VOLTAGE,
                                      QTMU_MAX_BUFFERED_PATH_100V_VOLTAGE);
            break;
         }
         qtmu->ConnectCalBusPath(slot, channel);
         qtmu->WaituSec(2 * QTMU_RELAY_DELAY);
         for (filter = Filter100KHz; filter <= Filter100KHz; filter++) {
            // Only perform this test on channels that (so far) have connectivity
            if (FilteredPathConnectivity[trigger][IndirectPath][filter]
                || ForceAll) {
               sprintf(msg, "%s - %s", qtmu_channel_names[trigger],
                       qtmu_filter_names[filter]);

               qtmu->ConnectDirectPath(slot, trigger, filter,
                                       QTMU_MIN_DIRECT_PATH_VOLTAGE,
                                       QTMU_MAX_DIRECT_PATH_VOLTAGE);
               qtmu->WaituSec(2 * QTMU_RELAY_DELAY);
               // Now connect to the calbus and verify we can make a measurement
               qtmu->ConnectCalBusPath(slot, trigger);
               qtmu->WaituSec(2 * QTMU_RELAY_DELAY);

               ArmParameters.ArmingParameters.ArmTriggerParameters.
                   TriggerChannel = trigger;
               ArmParameters.ArmingParameters.ArmTriggerParameters.
                   ArmingEdge = RisingEdge;
               qtmu->SetRiseMode(slot, channel, &RiseParameters);
               qtmu->SetArmMode(slot, channel, &ArmParameters);

               double voltset = 0.50;
               double a = 0.0;
               const int arrr = 2;
               double filterarry[arrr];
               int i = 0;

               qtmu->SetVol(slot, channel, QTMU_CHECKER_FREQUENCY_VOL);
               qtmu->SetVolHyst(slot, channel, QTMU_CHECKER_VOL_HYST);
               qtmu->SetVoh(slot, channel, QTMU_CHECKER_FREQUENCY_VOH);
               qtmu->SetVohHyst(slot, channel, QTMU_CHECKER_VOH_HYST);


               while (a < 0.108) {
                  qtmu->SetVtrig(slot, trigger, voltset);
                  qtmu->SetTrigHyst(slot, trigger, a);
                  qtmu->Start(slot, channel);

                  StartSelfTestWaveform(slot,
                                        QTMU_CHECKER_SELF_TEST_PERIOD);
                  qtmu->
                      WaituSec(int (QTMU_CHECKER_SELF_TEST_PERIOD * 1.0E6)
                               * 20);
                  qtmu->MeasurementStatus(slot, channel, &done);

                  filtered_rise_time = 0.0;
                  if (done) {
                     // Read the measured value and the number of measurements obtained
                     qtmu->ReadMeasurements(slot, channel,
                                            &num_measurements,
                                            &event_count, &measured_value);

                     if (num_measurements == 1) {
                        filtered_rise_time = *measured_value;
                     }
                     if (num_measurements) {
                        delete[]measured_value;
                     }
                     if (event_count)
                        delete[]event_count;
                  }
//              pass &= tester->DLog(QTMU_CHECKER_FILTER_PERFORMANCE_TEST_NUMBER+(channel*100)+(filter+1),
                  //                            "Hysteresis RiseTime" , filtered_rise_time, FilterPerformanceMinRiseTime[filter], FilterPerformanceMaxRiseTime[filter], U_ns, msg, slot,channel);

                  filterarry[i] = filtered_rise_time;
                  i++;
                  a += 0.1;
               }

               double pointfirst1 = 0.0;
               double pointlast1 = 0.0;
               bool check1 = false, check2 = false, finalcheck = false;
               pointfirst1 = filterarry[0];
               pointlast1 = filterarry[1];

               if (pointfirst1 > 1.0E-9)
                  check1 = true;
               if (pointlast1 > 1.0E-9)
                  check2 = true;
               finalcheck = check1 && check2;
               pass &=
                   tester->
                   DLog(QTMU_CHECKER_TRIGGER_HYSTERESIS_TEST_NUMBER +
                        (channel * 100) + (filter + 1),
                        "Hysteresis RiseTime", finalcheck, true, true,
                        U_BOOL, msg, slot, channel);

               double Hysvolt = 0.0;
               if (!pass) {
                  all_pass = false;
               }
//*********************************************

               debug = tester->GetParmBool("DEBUG_LOOP");
               option = tester->GetParmBool("TEST_OPTION");
               Hysvolt = tester->GetParmFloat("Hystere");
               option_loop = option ^ pass;
               if (!option_loop) {
                  if (debug) {
                     tester->
                         DLogTestMessage
                         (1, " Looping channel - %s - %s  (IndirectPath VOH & VOL)",
                          qtmu_channel_names[trigger],
                          qtmu_filter_names[filter]);
                  }
                  while (debug) {

                     qtmu->SetVtrig(slot, trigger, 0.05);
                     qtmu->SetTrigHyst(slot, trigger, Hysvolt);
                     qtmu->Start(slot, channel);
                     WaitmSec(100);
                  }
               }
//*********************************************

               StopSelfTestWaveform(slot);
               qtmu->DisconnectPath(slot, trigger);
               qtmu->WaituSec(QTMU_RELAY_DELAY);


            }
         }
         qtmu->DisconnectPath(slot, channel);
         qtmu->WaituSec(QTMU_RELAY_DELAY);
      } else {
         // There is no associated start/stop path that passed connectivity
         // We can't test the trigger path, so assume it has no connectivity either
         for (filter = Filter100KHz; filter <= Filter10MHz; filter++) {
            FilteredPathConnectivity[trigger][IndirectPath][filter] =
                false;
         }
         pass = false;
      }
   }

   // log result
   const char *testName =
       QTMU_CHECKER_TRIGGER_HYSTERESIS_TEST_NAME " (TED->Stop ACAM)";
   if (!all_pass) {
      tester->DLogFailMessage(slot, 0, AUTONUM, testName, "FAILED");
   } else {
      tester->DLogTestMessage(0, "Slot %d - %s PASSED", slot, testName);
   }

   return all_pass ? true : false;
}





//---------------------------------------------------------------------------------------------------------------------
// QtmuHysteresisTest 
// 7/18/06 Limits changed
//---------------------------------------------------------------------------------------------------------------------
bool QtmuLevelShiftingTest(UINT slot)
{
   QtmuRiseParameters RiseParameters;
   QtmuArmParameters ArmParameters;
   eQtmuFilter filter;
   unsigned int channel;
   unsigned int num_measurements;
   double filtered_rise_time;
   unsigned long *event_count = NULL;
   double *measured_value;
   char msg[512];
   bool done;
   BOOL all_pass = TRUE;
   BOOL debug = TRUE;
   BOOL option = TRUE;
   BOOL option_loop = TRUE;
   // initial log
   tester->DLog(QTMU_CHECKER_LEVEL_SHIFTING_TEST_NUMBER,
                QTMU_CHECKER_LEVEL_SHIFTING_TEST_NAME, TRUE, TRUE, TRUE,
                U_BOOL, "", slot, 0);

   ArmParameters.ArmingMode = ArmImmediate;
   ArmParameters.TimeDelay = 0.0;
   ArmParameters.EventDelay = 0;

   RiseParameters.Samples = 1;
   QtmuForceAllTests();
   // Use "indirect" path signal inputs for all channels
   for (channel = QTMU_SIGNAL1_A; channel <= QTMU_SIGNAL_INPUTS_PER_BOARD;
        channel++) {
      // Set the measurement mode
      qtmu->SetRiseMode(slot, channel, &RiseParameters);
      qtmu->SetArmMode(slot, channel, &ArmParameters);

      for (filter = Filter100KHz; filter <= Filter100KHz; filter++) {
         // Only perform this test on channels that (so far) have connectivity
         if (FilteredPathConnectivity[channel][IndirectPath][filter]
             || ForceAll) {
            sprintf(msg, "%s - %s  (IndirectPath VOL)",
                    qtmu_channel_names[channel],
                    qtmu_filter_names[filter]);

            BOOL pass = TRUE;
            // Connect the channel's indirect path 
            qtmu->ConnectDirectPath(slot, channel, filter,
                                    QTMU_MIN_DIRECT_PATH_VOLTAGE,
                                    QTMU_MAX_DIRECT_PATH_VOLTAGE);
            // Connect the channel to the calbus
            qtmu->ConnectCalBusPath(slot, channel);
            qtmu->WaituSec(2 * QTMU_RELAY_DELAY);
            //    StartSelfTestWaveform(slot, QTMU_CHECKER_SELF_TEST_PERIOD);
            double voltset = 0.1;
            double voltsetb = 0.1;
            double a = 0.5;
            const int arrr = 8;
            double filterarry[arrr];
            int i = 0;
            while (a < 1.25) {
               StopSelfTestWaveform(slot);
               WaitmSec(10);
               qtmu->SetVol(slot, channel, a);
               qtmu->SetVolHyst(slot, channel, voltsetb);
               qtmu->SetVoh(slot, channel, 1.25);
               qtmu->SetVohHyst(slot, channel, voltset);

               qtmu->Start(slot, channel);
               StartSelfTestWaveform(slot, QTMU_CHECKER_SELF_TEST_PERIOD);
               qtmu->WaituSec(int (QTMU_CHECKER_SELF_TEST_PERIOD * 1.0E6) *
                              20);
               qtmu->MeasurementStatus(slot, channel, &done);
               filtered_rise_time = 0.0;
               if (done) {
                  // Read the measured value and the number of measurements obtained
                  qtmu->ReadMeasurements(slot, channel, &num_measurements,
                                         &event_count, &measured_value);

                  if (num_measurements == 1) {
                     filtered_rise_time = *measured_value;
                  }
                  if (num_measurements) {
                     delete[]measured_value;
                  }
                  if (event_count)
                     delete[]event_count;
               }
//pass &= tester->DLog(QTMU_CHECKER_FILTER_PERFORMANCE_TEST_NUMBER+(channel*100)+(filter+1),
//                                       "Rise time (CPU Arm)" , filtered_rise_time, FilterPerformanceMinRiseTime[filter], FilterPerformanceMaxRiseTime[filter], U_ns, msg, slot,channel);

               filterarry[i] = filtered_rise_time;
               i++;
               a += 0.1;
            }

            double minimum = filterarry[0];

            // Compare the members
            for (int c = 0; c < arrr; ++c) {
               if (filterarry[c] < minimum)
                  minimum = filterarry[c];
            }

            double maximum = filterarry[0];
            for (int d = 0; d < arrr; ++d) {
               if (filterarry[d] > maximum)
                  maximum = filterarry[d];
            }
            double hysteresis = 0.0;
            hysteresis = (maximum - minimum);
            abs(hysteresis);

            double slew1 = 0.0, check1 = 0.0;
            double pointfirst = 0.0;
            double pointlast = 0.0;
            pointfirst = filterarry[0];
            pointlast = filterarry[7];
            slew1 = (a - 0.5) / (pointlast - pointfirst);       //due to negative slope
            check1 = abs(slew1 * 1E-6);

            //If the hysteresis does not work, the gap from first run to last run does not change
            //much.. So if it does not change much  the check1 should be some where 50 or higher..
            pass &=
                tester->DLog(QTMU_CHECKER_LEVEL_SHIFTING_TEST_NUMBER +
                             (channel * 100) + (filter + 1),
                             "Hysteresis(CPU Arm)", check1, 0.09, 3.5,
                             U_NULL, msg, slot, channel);

            double aa = 1.25;
            const int arrrr = 14;
            double filterarryy[arrrr];
            int ii = 0;
            while (aa < 2.25) {
               StopSelfTestWaveform(slot);
               WaitmSec(10);
               qtmu->SetVol(slot, channel, 1.20);
               qtmu->SetVolHyst(slot, channel, voltsetb);
               qtmu->SetVoh(slot, channel, aa);
               qtmu->SetVohHyst(slot, channel, voltset);

               sprintf(msg, "%s - %s  (IndirectPath VOH)",
                       qtmu_channel_names[channel],
                       qtmu_filter_names[filter]);
               qtmu->Start(slot, channel);
               StartSelfTestWaveform(slot, QTMU_CHECKER_SELF_TEST_PERIOD);
               qtmu->WaituSec(int (QTMU_CHECKER_SELF_TEST_PERIOD * 1.0E6) *
                              20);
               qtmu->MeasurementStatus(slot, channel, &done);
               filtered_rise_time = 0.0;
               if (done) {
                  // Read the measured value and the number of measurements obtained
                  qtmu->ReadMeasurements(slot, channel, &num_measurements,
                                         &event_count, &measured_value);

                  if (num_measurements == 1) {
                     filtered_rise_time = *measured_value;
                  }
                  if (num_measurements) {
                     delete[]measured_value;
                  }
                  if (event_count)
                     delete[]event_count;
               }
               filterarryy[ii] = filtered_rise_time;
               ii++;
               aa += 0.1;
            }

            double minimumm = filterarryy[0];

            // Compare the members
            for (int c = 0; c < arrrr; ++c) {
               if (filterarryy[c] < minimumm)
                  minimumm = filterarryy[c];
            }

            double maximumm = filterarryy[0];
            for (int d = 0; d < arrrr; ++d) {
               if (filterarryy[d] > maximumm)
                  maximumm = filterarryy[d];
            }
            double hysteresiss = 0.0;
            hysteresiss = (maximumm - minimumm);
            abs(hysteresiss);

//      pass &= tester->DLog(QTMU_CHECKER_FILTER_PERFORMANCE_TEST_NUMBER+(channel*100)+(filter+1),
            //                            "hyster Rise time (CPU Arm)" , hysteresiss, 0.0, 9.0E-9, U_ns, msg, slot,channel);

            double slew2 = 0.0, check2 = 0.0;
            double pointfirst1 = 0.0;
            double pointlast1 = 0.0;
            pointfirst1 = filterarryy[0];
            pointlast1 = filterarryy[8];
            slew2 = (aa - 1.25) / (pointlast1 - pointfirst1);   //due to positive slope
            check2 = abs(slew2 * 1E-6);
            pass &=
                tester->DLog(QTMU_CHECKER_LEVEL_SHIFTING_TEST_NUMBER +
                             (channel * 100) + (filter + 1),
                             "Hysteresis (CPU Arm)", check2, 0.09, 3.5,
                             U_NULL, msg, slot, channel);

            double VOH_Set = 0.0;
            BOOL VOH_Select = TRUE;
            BOOL VOL_Select = TRUE;
            if (!pass) {
               all_pass = false;
            }
//*********************************************
//THIS SECTION IS FOR TROUBLE SHOOTING
//option (1) ^ Pass (1) = 0
//option (0) ^ Pass (0) = 0
//Debug = by default = False

            debug = tester->GetParmBool("DEBUG_LOOP");
            option = tester->GetParmBool("TEST_OPTION");
            VOH_Set = tester->GetParmFloat("Volt_Set");
            VOH_Select = tester->GetParmBool("VOH_OPTION");
            VOL_Select = tester->GetParmBool("VOL_OPTION");
            option_loop = option ^ pass;
            if (!option_loop) {
               if (debug) {
                  tester->
                      DLogTestMessage
                      (1, " Looping channel - %s - %s  (IndirectPath VOH & VOL)",
                       qtmu_channel_names[channel],
                       qtmu_filter_names[filter]);
               }
               while (debug) {
                  if (VOH_Select) {
                     qtmu->SetVol(slot, channel, 0.5);
                     qtmu->SetVolHyst(slot, channel, voltsetb);
                     qtmu->SetVoh(slot, channel, VOH_Set);
                     qtmu->SetVohHyst(slot, channel, voltsetb);
                     qtmu->Start(slot, channel);
                     WaitmSec(100);
                  }
                  if (VOL_Select) {
                     qtmu->SetVol(slot, channel, VOH_Set);
                     qtmu->SetVolHyst(slot, channel, voltsetb);
                     qtmu->SetVoh(slot, channel, 1.5);
                     qtmu->SetVohHyst(slot, channel, voltsetb);
                     qtmu->Start(slot, channel);
                     WaitmSec(100);
                  }
               }
            }
//*********************************************

            StopSelfTestWaveform(slot);
            qtmu->DisconnectPath(slot, channel);
            qtmu->WaituSec(QTMU_RELAY_DELAY);
         }
      }
   }

   // log result
   const char *testName =
       QTMU_CHECKER_LEVEL_SHIFTING_TEST_NAME " (TED->Stop & Start ACAMs)";
   if (!all_pass) {
      tester->DLogFailMessage(slot, 0, AUTONUM, testName, "FAILED");
   } else {
      tester->DLogTestMessage(0, "Slot %d - %s PASSED", slot, testName);
   }

   return all_pass ? true : false;
}





//---------------------------------------------------------------------------------------------------------------------
// QtmuHysteresisTest 
// 7/18/06 Limits changed
//---------------------------------------------------------------------------------------------------------------------
bool QtmuComparatorTest(UINT slot)
{
   QtmuRiseParameters RiseParameters;
   QtmuArmParameters ArmParameters;
   eQtmuFilter filter;
   unsigned int channel;
   char msg[512];
   BOOL all_pass = TRUE;
   BOOL debug = TRUE;
   BOOL option = TRUE;
   BOOL option_loop = TRUE;
   unsigned short read_A, exp_statA;
   unsigned int oviSlot;
   // initial log
   tester->DLog(QTMU_CHECKER_COMPARATOR_TEST_NUMBER,
                QTMU_CHECKER_COMPARATOR_TEST_NAME, TRUE, TRUE, TRUE,
                U_BOOL, "", slot, 0);

   ArmParameters.ArmingMode = ArmImmediate;
   ArmParameters.TimeDelay = 0.0;
   ArmParameters.EventDelay = 0;

   RiseParameters.Samples = 1;
   QtmuForceAllTests();

   oviSlot = OviSlotForCageSlot(slot);

   // LEAVE THIS HERE FOR NOW, BUT TAKEIT OUT LATER!!!!!!!!!!!!!
   qtmu->SetRegister(slot, QTMU_MISC_RLYS, (unsigned short int) 0x0020);
   qtmu->WaituSec(QTMU_RELAY_DELAY);

   // Connect the QTMU calbus to the backplane
   qtmu->ConnectCalbusToBackplane(slot);

   // Connect OVI channel to backplane
   ovi->SetRelays(oviSlot, QTMU_CHECKER_OVI_CHANNEL, OVI_RELAY_CLOSE,
                  OVI_RELAY_CALIBRATION);
   ovi->ConnectLocalGroundSense(oviSlot, VI_RELAY_CLOSE);
   WaitmSec(QTMU_CHECKER_OVI_RELAY_DELAY);



   // Use "indirect" path signal inputs for all channels
   for (channel = QTMU_SIGNAL1_A; channel <= QTMU_SIGNAL_INPUTS_PER_BOARD;
        channel++) {
      // Set the measurement mode
      qtmu->SetRiseMode(slot, channel, &RiseParameters);
      qtmu->SetArmMode(slot, channel, &ArmParameters);

      for (filter = Filter100KHz; filter <= Filter100KHz; filter++) {
         // Only perform this test on channels that (so far) have connectivity
         if (FilteredPathConnectivity[channel][IndirectPath][filter]
             || ForceAll) {
            sprintf(msg, "%s - %s  (IndirectPath VOL)",
                    qtmu_channel_names[channel],
                    qtmu_filter_names[filter]);

            BOOL pass = TRUE;
            // Connect the channel's indirect path 
            qtmu->ConnectDirectPath(slot, channel, filter,
                                    QTMU_MIN_DIRECT_PATH_VOLTAGE,
                                    QTMU_MAX_DIRECT_PATH_VOLTAGE);
            // Connect the channel to the calbus
            qtmu->ConnectCalBusPath(slot, channel);
            qtmu->WaituSec(2 * QTMU_RELAY_DELAY);
            //  StartSelfTestWaveform(slot, QTMU_CHECKER_SELF_TEST_PERIOD);

            // Force a positive test voltage (2V) over the selected indirect path
            ovi->SetVoltage(oviSlot, QTMU_CHECKER_OVI_CHANNEL,
                            QTMU_CHECKER_INDIRECT_IMPEDANCE_TEST_VOLTAGE,
                            QTMU_CHECKER_INDIRECT_IMPEDANCE_CURRENT_CLAMP,
                            -QTMU_CHECKER_INDIRECT_IMPEDANCE_CURRENT_CLAMP,
                            VI_RANGE_1A, VI_RANGE_16V);
            // Gate OVI on
            ovi->GateOn(oviSlot, QTMU_CHECKER_OVI_CHANNEL);
            WaitmSec(QTMU_CHECKER_OVI_SET_VOLTAGE_DELAY);


            unsigned int register_check[4] =
                { TMUA_TUCH0STAT, TMUA_TUCH1STAT, TMUB_TUCH0STAT,
TMUB_TUCH1STAT };
            unsigned int write_reg;
            switch (channel) {
            case 1:
            case 2:
               write_reg = register_check[0];
               break;
            case 3:
            case 4:
               write_reg = register_check[1];
               break;
            case 5:
            case 6:
               write_reg = register_check[2];
               break;
            case 7:
            case 8:
               write_reg = register_check[3];
               break;
            }


            double voltset = 0.1;
            double voltsetb = 0.1;
            int i = 0;
            double aa = 1.0;
            const int arrrr = 8;
            unsigned short filterarryy[arrrr];
            while (aa < 2.50) {
               qtmu->SetVol(slot, channel, aa);
               qtmu->SetVolHyst(slot, channel, voltset);
               qtmu->SetVoh(slot, channel, aa);
               qtmu->SetVohHyst(slot, channel, voltset);
               sprintf(msg, "%s - %s  (IndirectPath VOH & VOL)",
                       qtmu_channel_names[channel],
                       qtmu_filter_names[filter]);
               qtmu->Start(slot, channel);
               WaitmSec(10);

               qtmu->ReadRegister(slot, write_reg, &read_A);
               exp_statA = (0x070 & read_A);
               //  tester->DLogTestMessage(0, "0x%x", exp_statA );
               filterarryy[i] = exp_statA;
               i++;
               aa += 0.2;
            }

            unsigned short pointfirst1, pointlast1;
            pointfirst1 = (unsigned short) filterarryy[0];
            pointlast1 = (unsigned short) filterarryy[7];

            if ((pointfirst1 & 0x60) != 0x60) {
               pass &=
                   tester->DLog(QTMU_CHECKER_COMPARATOR_TEST_NUMBER +
                                (channel * 100) + (filter + 1),
                                "Comparator Shifting High", pointfirst1,
                                0x60, 0x60, U_HEX32, msg, slot, channel);

            }
            if ((pointlast1 & 0x60) != 0x0) {
               pass &=
                   tester->DLog(QTMU_CHECKER_COMPARATOR_TEST_NUMBER +
                                (channel * 100) + (filter + 1),
                                "Comparator Shifting Low", pointlast1, 0x0,
                                0x0, U_HEX32, msg, slot, channel);
            }
//      pass &= tester->DLog(QTMU_CHECKER_FILTER_PERFORMANCE_TEST_NUMBER+(channel*100)+(filter+1),
//                             "hyster Rise time (CPU Arm)" , 0, 0.0, 9.0E-9, U_ns, msg, slot,channel);

            double VOH_Set = 0.0;
            BOOL VOH_Select = TRUE;
            BOOL VOL_SELECT = TRUE;
            if (!pass) {
               all_pass = false;
            }
//*********************************************
//THIS SECTION IS FOR TROUBLE SHOOTING
//option (1) ^ Pass (1) = 0
//option (0) ^ Pass (0) = 0
//Debug = by default = False

            debug = tester->GetParmBool("DEBUG_LOOP");
            option = tester->GetParmBool("TEST_OPTION");
            VOH_Set = tester->GetParmFloat("Volt_Set");
            option_loop = option ^ pass;
            if (!option_loop) {
               if (debug) {
                  tester->
                      DLogTestMessage
                      (1, " Looping channel - %s - %s  (IndirectPath VOH & VOL)",
                       qtmu_channel_names[channel],
                       qtmu_filter_names[filter]);
               }
               while (debug) {
                  qtmu->SetVol(slot, channel, VOH_Set);
                  qtmu->SetVolHyst(slot, channel, voltsetb);
                  qtmu->SetVoh(slot, channel, VOH_Set);
                  qtmu->SetVohHyst(slot, channel, voltsetb);
                  qtmu->Start(slot, channel);
                  WaitmSec(100);
               }
            }
//*********************************************
            // Gate OVI off
            ovi->GateOff(oviSlot, QTMU_CHECKER_OVI_CHANNEL);
            WaitmSec(QTMU_CHECKER_OVI_RELAY_DELAY);

            StopSelfTestWaveform(slot);
            qtmu->DisconnectPath(slot, channel);
            qtmu->WaituSec(QTMU_RELAY_DELAY);
         }
      }
   }
   ovi->SetRelays(oviSlot, QTMU_CHECKER_OVI_CHANNEL, OVI_RELAY_OPEN,
                  OVI_RELAY_CALIBRATION);
   ovi->ConnectLocalGroundSense(oviSlot, VI_RELAY_OPEN);
   WaitmSec(QTMU_CHECKER_OVI_RELAY_DELAY);


   // Disconnect the QTMU calbus from the backplane
   qtmu->DisconnectCalbusFromBackplane(slot);
   WaitmSec(QTMU_CHECKER_OVI_RELAY_DELAY);

   // log result
   const char *testName = QTMU_CHECKER_COMPARATOR_TEST_NAME;
   if (!all_pass) {
      tester->DLogFailMessage(slot, 0, AUTONUM, testName, "FAILED");
   } else {
      tester->DLogTestMessage(0, "Slot %d - %s PASSED", slot, testName);
   }

   return all_pass ? true : false;
}


//---------------------------------------------------------------------------------------------------------------------
// QtmuIndirectTriggerConnectivityTest
//---------------------------------------------------------------------------------------------------------------------
bool QtmuTriggerComparatorTest(UINT slot)
{
   eQtmuPath path;
   eQtmuFilter filter;
   unsigned int channel;
   unsigned int trigger;
   char msg[512];
   BOOL all_pass = TRUE;
   BOOL debug = TRUE;
   BOOL option = TRUE;
   BOOL option_loop = TRUE;
   unsigned int oviSlot;
   unsigned short read_A, exp_statA;

   QtmuRiseParameters RiseParameters;

   QtmuArmParameters ArmParameters;
   ArmParameters.ArmingMode = ArmTriggerPath;
   ArmParameters.TimeDelay = 0.0;
   ArmParameters.EventDelay = 0;

   RiseParameters.Samples = 1;

   oviSlot = OviSlotForCageSlot(slot);

   // LEAVE THIS HERE FOR NOW, BUT TAKEIT OUT LATER!!!!!!!!!!!!!
   qtmu->SetRegister(slot, QTMU_MISC_RLYS, (unsigned short int) 0x0020);
   qtmu->WaituSec(QTMU_RELAY_DELAY);

   // Connect the QTMU calbus to the backplane
   qtmu->ConnectCalbusToBackplane(slot);

   // Connect OVI channel to backplane
   ovi->SetRelays(oviSlot, QTMU_CHECKER_OVI_CHANNEL, OVI_RELAY_CLOSE,
                  OVI_RELAY_CALIBRATION);
   ovi->ConnectLocalGroundSense(oviSlot, VI_RELAY_CLOSE);
   WaitmSec(QTMU_CHECKER_OVI_RELAY_DELAY);

   // initial log
   tester->DLog(QTMU_CHECKER_TRIGGER_COMPARATOR_TEST_NUMBER,
                QTMU_CHECKER_TRIGGER_COMPARATOR_TEST_NAME, TRUE, TRUE,
                TRUE, U_BOOL, "", slot, 0);
   QtmuForceAllTests();
   for (trigger = QTMU_TRIGGER1; trigger <= QTMU_TRIGGER4; trigger++) {
      BOOL pass = TRUE;
      if (FindSignalInputForTrigger(trigger, &channel, &path, &filter)) {

         // Connect the available signal input to the calbus
         switch (path) {
         case DirectPath:
         case IndirectPath:
            qtmu->ConnectDirectPath(slot, channel, filter,
                                    QTMU_MIN_DIRECT_PATH_VOLTAGE,
                                    QTMU_MAX_DIRECT_PATH_VOLTAGE);
            break;
         case BufferedPath_25V:
            qtmu->ConnectBufferedPath(slot, channel, filter,
                                      QTMU_MIN_BUFFERED_PATH_25V_VOLTAGE,
                                      QTMU_MAX_BUFFERED_PATH_25V_VOLTAGE);
            break;
         case BufferedPath_100V:
         default:
            qtmu->ConnectBufferedPath(slot, channel, filter,
                                      QTMU_MIN_BUFFERED_PATH_100V_VOLTAGE,
                                      QTMU_MAX_BUFFERED_PATH_100V_VOLTAGE);
            break;
         }
         qtmu->ConnectCalBusPath(slot, channel);
         qtmu->WaituSec(2 * QTMU_RELAY_DELAY);
         for (filter = Filter100KHz; filter <= Filter100KHz; filter++) {
            // Only perform this test on channels that (so far) have connectivity
            if (FilteredPathConnectivity[trigger][IndirectPath][filter]
                || ForceAll) {
               sprintf(msg, "%s - %s", qtmu_channel_names[trigger],
                       qtmu_filter_names[filter]);

               qtmu->ConnectDirectPath(slot, trigger, filter,
                                       QTMU_MIN_DIRECT_PATH_VOLTAGE,
                                       QTMU_MAX_DIRECT_PATH_VOLTAGE);
               qtmu->WaituSec(2 * QTMU_RELAY_DELAY);
               // Now connect to the calbus and verify we can make a measurement
               qtmu->ConnectCalBusPath(slot, trigger);
               qtmu->WaituSec(2 * QTMU_RELAY_DELAY);

               ArmParameters.ArmingParameters.ArmTriggerParameters.
                   TriggerChannel = trigger;
               ArmParameters.ArmingParameters.ArmTriggerParameters.
                   ArmingEdge = RisingEdge;
               qtmu->SetRiseMode(slot, channel, &RiseParameters);
               qtmu->SetArmMode(slot, channel, &ArmParameters);
               // Force a positive test voltage (2V) over the selected indirect path
               ovi->SetVoltage(oviSlot, QTMU_CHECKER_OVI_CHANNEL,
                               QTMU_CHECKER_INDIRECT_IMPEDANCE_TEST_VOLTAGE,
                               QTMU_CHECKER_INDIRECT_IMPEDANCE_CURRENT_CLAMP,
                               -QTMU_CHECKER_INDIRECT_IMPEDANCE_CURRENT_CLAMP,
                               VI_RANGE_1A, VI_RANGE_16V);
               // Gate OVI on
               ovi->GateOn(oviSlot, QTMU_CHECKER_OVI_CHANNEL);
               WaitmSec(QTMU_CHECKER_OVI_SET_VOLTAGE_DELAY);

               unsigned int register_check[4] =
                   { TMUA_TUCH0STAT, TMUA_TUCH1STAT, TMUB_TUCH0STAT,
TMUB_TUCH1STAT };
               unsigned int write_reg;
               switch (trigger) {
               case 9:
                  write_reg = register_check[0];
                  break;
               case 10:
                  write_reg = register_check[1];
                  break;
               case 11:
                  write_reg = register_check[2];
                  break;
               case 12:
                  write_reg = register_check[3];
                  break;
               }
               double voltset = 0.10;
               double a = 1.0;
               const int arrr = 8;
               unsigned short filterarry[arrr];
               int i = 0;

               while (a < 2.5) {
                  qtmu->SetVtrig(slot, trigger, a);
                  qtmu->SetTrigHyst(slot, trigger, voltset);
                  qtmu->Start(slot, channel);
                  WaitmSec(50);

                  qtmu->ReadRegister(slot, write_reg, &read_A);
                  exp_statA = (0x070 & read_A);
                  //      tester->DLogTestMessage(0, "0x%x", exp_statA );
                  filterarry[i] = exp_statA;
                  i++;

                  a += 0.2;
               }

               unsigned short pointfirst1, pointlast1;
               pointfirst1 = (unsigned short) filterarry[0];
               pointlast1 = (unsigned short) filterarry[7];

               if ((pointfirst1 & 0x10) != 0x10) {
                  pass &=
                      tester->
                      DLog(QTMU_CHECKER_TRIGGER_COMPARATOR_TEST_NUMBER +
                           (channel * 100) + (filter + 1),
                           "Trigger Comparator Shifting High", pointfirst1,
                           0x10, 0x10, U_HEX32, msg, slot, 0);

               }
               if ((pointlast1 & 0x10) != 0x0) {
                  pass &=
                      tester->
                      DLog(QTMU_CHECKER_TRIGGER_COMPARATOR_TEST_NUMBER +
                           (channel * 100) + (filter + 1),
                           "Trigger Comparator Shifting Low", pointlast1,
                           0x0, 0x0, U_HEX32, msg, slot, 0);
               }

               double Hysvolt = 0.0;
               BOOL VOH_Select = TRUE;
               BOOL VOL_SELECT = TRUE;
               if (!pass) {
                  all_pass = false;
               }
//*********************************************

               debug = tester->GetParmBool("DEBUG_LOOP");
               option = tester->GetParmBool("TEST_OPTION");
               Hysvolt = tester->GetParmFloat("Volt_Set");
               option_loop = option ^ pass;
               if (!option_loop) {
                  if (debug) {
                     tester->
                         DLogTestMessage
                         (1, " Looping channel - %s - %s  (IndirectPath VOH & VOL)",
                          qtmu_channel_names[trigger],
                          qtmu_filter_names[filter]);
                  }
                  while (debug) {

                     qtmu->SetVtrig(slot, trigger, 0.05);
                     qtmu->SetTrigHyst(slot, trigger, Hysvolt);
                     qtmu->Start(slot, channel);
                     WaitmSec(100);
                  }
               }
//*********************************************
               // Gate OVI off
               ovi->GateOff(oviSlot, QTMU_CHECKER_OVI_CHANNEL);
               WaitmSec(QTMU_CHECKER_OVI_RELAY_DELAY);

               // Disconnect the QTMU channel from the calbus
               qtmu->DisconnectPath(slot, channel);
               qtmu->WaituSec(QTMU_RELAY_DELAY);

               //      StopSelfTestWaveform(slot);
               qtmu->DisconnectPath(slot, trigger);
               qtmu->WaituSec(QTMU_RELAY_DELAY);


            }
         }
         qtmu->DisconnectPath(slot, channel);
         qtmu->WaituSec(QTMU_RELAY_DELAY);
      } else {
         // There is no associated start/stop path that passed connectivity
         // We can't test the trigger path, so assume it has no connectivity either
         for (filter = Filter100KHz; filter <= Filter10MHz; filter++) {
            FilteredPathConnectivity[trigger][IndirectPath][filter] =
                false;
         }
         all_pass = false;
      }
   }

// Disconnect OVI from backplane
   ovi->SetRelays(oviSlot, QTMU_CHECKER_OVI_CHANNEL, OVI_RELAY_OPEN,
                  OVI_RELAY_CALIBRATION);
   ovi->ConnectLocalGroundSense(oviSlot, VI_RELAY_OPEN);
   WaitmSec(QTMU_CHECKER_OVI_RELAY_DELAY);


   // Disconnect the QTMU calbus from the backplane
   qtmu->DisconnectCalbusFromBackplane(slot);
   WaitmSec(QTMU_CHECKER_OVI_RELAY_DELAY);

   // log result
   const char *testName =
       QTMU_CHECKER_TRIGGER_COMPARATOR_TEST_NAME " (TED->Stop ACAM)";
   if (!all_pass) {
      tester->DLogFailMessage(slot, 0, AUTONUM, testName, "FAILED");
   } else {
      tester->DLogTestMessage(0, "Slot %d - %s PASSED", slot, testName);
   }

   return all_pass ? true : false;
}






static STEPREG blockData[FXTMU_BURST_SIZE + 2];
static BOOL burstPassed = TRUE;


static BOOL ValidateDataHead(STEPREG * blockData, STEPREG startValue,
                             int length)
{
   char comment[128];
   BOOL pass = TRUE;
   int count = 0;
   for (int i = 0; i < length; i++) {
      pass &= (blockData[i] == (STEPREG) ((startValue + i) & 0xFFFF));
      if (!pass && count <= 3) {
         sprintf(comment, "None");
         tester->DLog(AUTONUM, "Memory Read", blockData[i],
                      ((startValue + i) & 0xFFFF),
                      ((startValue + i) & 0xFFFF), U_HEX32, comment,
                      /*slot */ 0, /*channel */ 0);
         count++;
      }
   }


   return pass;
}

#if 0
NOT USED
    static BOOL ValidateDataTail(STEPREG * blockData, STEPREG startValue,
                                 int start)
{
   BOOL pass = TRUE;
   int length = MAX_BURST_SAMPLES - start;

   for (int i = 0; i < length; i++)
      pass &=
          (blockData[i] ==
           (STEPREG) ((startValue + i + start * 2) & 0xFFFF));

   return pass;
}
#endif                          /* 0 - NOT USED */

static UINT MakeDataWord(UINT sixteenBitCount)
{
   sixteenBitCount &= 0x0000FFFF;
   UINT thirtyTwoBitCounts =
       (0x00010000 * (sixteenBitCount + 1)) + (sixteenBitCount);

   return thirtyTwoBitCounts;
}


static void LoadMemory(UINT slot, unsigned int tmu)
{
#define FXTMU_MEM_8M (1024 * 1024 * 8)

   reg_tmu_tumemaddr tumemaddr;
   reg_tmu_tumemdat tumemdat;
   char comment[128];
   UINT addr;
   unsigned long data;

   for (int i = 0; i < FXTMU_MEM_SIZE; i += 4)
      //      for (int i = 0 ; i < FXTMU_MEM_8M ; i+=4)
   {
      addr = i;
      data = MakeDataWord(i * 2);
      qtmu->SetRegister(slot, tmu_tumemdat_offset[tmu][0], data);
      data = MakeDataWord(i * 2 + 2);
      qtmu->SetRegister(slot, tmu_tumemdat_offset[tmu][1], data);
      data = MakeDataWord(i * 2 + 4);
      qtmu->SetRegister(slot, tmu_tumemdat_offset[tmu][2], data);
      data = MakeDataWord(i * 2 + 6);
      qtmu->SetRegister(slot, tmu_tumemdat_offset[tmu][3], data);

      tumemaddr.field.WP1 = 1;
      tumemaddr.field.cmd = TMU_MEMADDR_WRITE;
      tumemaddr.field.WP3 = 1;
      tumemaddr.field.addr = addr >> 2;
      qtmu->SetRegister(slot, tmu_tumemaddr_offset[tmu],
                        tumemaddr.contents);
   }

   WaitmSec(1);                 // Bus turnaround.
   addr = 0;
   tumemaddr.field.WP1 = 1;
   tumemaddr.field.cmd = TMU_MEMADDR_READ;
   tumemaddr.field.WP3 = 1;
   tumemaddr.field.addr = addr;
   qtmu->SetRegister(slot, tmu_tumemaddr_offset[tmu], tumemaddr.contents);

   sprintf(comment, "addr = %d (0x%08x)", addr, addr);
   qtmu->ReadRegister(slot, tmu_tumemdat_offset[tmu][0],
                      &tumemdat.contents);
   burstPassed &=
       tester->DLog(AUTONUM, "Memory Load", tumemdat.field.dat, 0x00010000,
                    0x00010000, U_HEX32, comment, slot, 0);
   qtmu->ReadRegister(slot, tmu_tumemdat_offset[tmu][1],
                      &tumemdat.contents);
   burstPassed &=
       tester->DLog(AUTONUM, "Memory Load", tumemdat.field.dat, 0x00030002,
                    0x00030002, U_HEX32, "", slot, 0);
   qtmu->ReadRegister(slot, tmu_tumemdat_offset[tmu][2],
                      &tumemdat.contents);
   burstPassed &=
       tester->DLog(AUTONUM, "Memory Load", tumemdat.field.dat, 0x00050004,
                    0x00050004, U_HEX32, "", slot, 0);
   qtmu->ReadRegister(slot, tmu_tumemdat_offset[tmu][3],
                      &tumemdat.contents);
   burstPassed &=
       tester->DLog(AUTONUM, "Memory Load", tumemdat.field.dat, 0x00070006,
                    0x00070006, U_HEX32, "", slot, 0);


   addr = ((FXTMU_MEM_SIZE / 256) - 1);
   //addr = ((FXTMU_MEM_8M / 256) - 1);
   tumemaddr.field.WP1 = 1;
   tumemaddr.field.cmd = TMU_MEMADDR_READ;
   tumemaddr.field.WP3 = 1;
   tumemaddr.field.addr = addr;
   qtmu->SetRegister(slot, tmu_tumemaddr_offset[tmu], tumemaddr.contents);

   sprintf(comment, "addr = %d (0x%08x)", addr, addr);
   qtmu->ReadRegister(slot, tmu_tumemdat_offset[tmu][0],
                      &tumemdat.contents);
   burstPassed &=
       tester->DLog(AUTONUM, "Memory Load", tumemdat.field.dat,
                    (~0x00060007), (~0x00060007), U_HEX32, comment, slot,
                    0);
   qtmu->ReadRegister(slot, tmu_tumemdat_offset[tmu][1],
                      &tumemdat.contents);
   burstPassed &=
       tester->DLog(AUTONUM, "Memory Load", tumemdat.field.dat,
                    (~0x00040005), (~0x00040005), U_HEX32, "", slot, 0);
   qtmu->ReadRegister(slot, tmu_tumemdat_offset[tmu][2],
                      &tumemdat.contents);
   burstPassed &=
       tester->DLog(AUTONUM, "Memory Load", tumemdat.field.dat,
                    (~0x00020003), (~0x00020003), U_HEX32, "", slot, 0);
   qtmu->ReadRegister(slot, tmu_tumemdat_offset[tmu][3],
                      &tumemdat.contents);
   burstPassed &=
       tester->DLog(AUTONUM, "Memory Load", tumemdat.field.dat,
                    (~0x00000001), (~0x00000001), U_HEX32, "", slot, 0);

   addr = (FXTMU_MEM_SIZE / 256);
   // addr = (FXTMU_MEM_8M/256);
   tumemaddr.field.WP1 = 1;
   tumemaddr.field.cmd = TMU_MEMADDR_READ;
   tumemaddr.field.WP3 = 1;
   tumemaddr.field.addr = addr;
   qtmu->SetRegister(slot, tmu_tumemaddr_offset[tmu], tumemaddr.contents);

   sprintf(comment, "addr = %d (0x%08x)", addr, addr);
   qtmu->ReadRegister(slot, tmu_tumemdat_offset[tmu][0],
                      &tumemdat.contents);
   burstPassed &=
       tester->DLog(AUTONUM, "Memory Load", tumemdat.field.dat, 0x00010000,
                    0x00010000, U_HEX32, comment, slot, 0);
   qtmu->ReadRegister(slot, tmu_tumemdat_offset[tmu][1],
                      &tumemdat.contents);
   burstPassed &=
       tester->DLog(AUTONUM, "Memory Load", tumemdat.field.dat, 0x00030002,
                    0x00030002, U_HEX32, "", slot, 0);
   qtmu->ReadRegister(slot, tmu_tumemdat_offset[tmu][2],
                      &tumemdat.contents);
   burstPassed &=
       tester->DLog(AUTONUM, "Memory Load", tumemdat.field.dat, 0x00050004,
                    0x00050004, U_HEX32, "", slot, 0);
   qtmu->ReadRegister(slot, tmu_tumemdat_offset[tmu][3],
                      &tumemdat.contents);
   burstPassed &=
       tester->DLog(AUTONUM, "Memory Load", tumemdat.field.dat, 0x00070006,
                    0x00070006, U_HEX32, "", slot, 0);

   addr = (FXTMU_MEM_SIZE - 1);
//      addr = (FXTMU_MEM_8M -1);
   tumemaddr.field.WP1 = 1;
   tumemaddr.field.cmd = TMU_MEMADDR_READ;
   tumemaddr.field.WP3 = 1;
   tumemaddr.field.addr = addr;
   qtmu->SetRegister(slot, tmu_tumemaddr_offset[tmu], tumemaddr.contents);

   sprintf(comment, "addr = %d (0x%08x)", addr, addr);
   qtmu->ReadRegister(slot, tmu_tumemdat_offset[tmu][0],
                      &tumemdat.contents);
   burstPassed &=
       tester->DLog(AUTONUM, "Memory Load", tumemdat.field.dat,
                    (~0x00060007), (~0x00060007), U_HEX32, comment, slot,
                    0);
   qtmu->ReadRegister(slot, tmu_tumemdat_offset[tmu][1],
                      &tumemdat.contents);
   burstPassed &=
       tester->DLog(AUTONUM, "Memory Load", tumemdat.field.dat,
                    (~0x00040005), (~0x00040005), U_HEX32, "", slot, 0);
   qtmu->ReadRegister(slot, tmu_tumemdat_offset[tmu][2],
                      &tumemdat.contents);
   burstPassed &=
       tester->DLog(AUTONUM, "Memory Load", tumemdat.field.dat,
                    (~0x00020003), (~0x00020003), U_HEX32, "", slot, 0);
   qtmu->ReadRegister(slot, tmu_tumemdat_offset[tmu][3],
                      &tumemdat.contents);
   burstPassed &=
       tester->DLog(AUTONUM, "Memory Load", tumemdat.field.dat,
                    (~0x00000001), (~0x00000001), U_HEX32, "", slot, 0);
}

static void BurstExamON(UINT slot)
{
   unsigned long debug_mode = 0xC1000000;
   qtmu->WriteRegister(slot, QTMU_HIHALF, (STEPREG) (debug_mode >> 16));
   qtmu->WriteRegister(slot, 0x0DF, (STEPREG) (debug_mode & 0xFFFF));
   qtmu->WriteRegister(slot, 0x1DF, (STEPREG) (debug_mode & 0xFFFF));
   qtmu->WriteRegister(slot, QTMU_HIHALF, (0x0));
}

static void BurstExamOFF(UINT slot)
{
   unsigned long no_debug_mode = 0x81000000;
   qtmu->WriteRegister(slot, QTMU_HIHALF, (STEPREG) (no_debug_mode >> 16));
   qtmu->WriteRegister(slot, 0x0DF, (STEPREG) (no_debug_mode & 0xFFFF));
   qtmu->WriteRegister(slot, 0x1DF, (STEPREG) (no_debug_mode & 0xFFFF));
   qtmu->WriteRegister(slot, QTMU_HIHALF, (0x0));
}

static void ReadFxTmuSize(UINT slot, unsigned int tmu, STEPREG * blockData,
                          int length)
{
   char comment[64];
   bool diag_mode = true;
   sprintf(comment, "%d samples", length);
   BOOL testPassed = FALSE;
   BurstExamON(slot);
   WaitmSec(300);               //Clear Memory... Memset()
   unsigned int write_data = length / 8;
   GetXTime();
   //in order to read the full 16meg per TMU we need to put it into mux mode.
   //or we need to change the tmu_chan parameter for this ReadData function
   qtmu->ReadData(slot, tmu, write_data, (ULONG *) blockData, diag_mode);
   double x = GetXTime();
   BurstExamOFF(slot);
   testPassed = ValidateDataHead(blockData, 0x0000000, write_data);

   testPassed &= tester->DLog (AUTONUM, "FxTmu low Read",  testPassed, true,  true,          U_BOOL, comment, slot, 0);
   testPassed &= tester->DLog (AUTONUM, "XTime total",     x,          20e-9, INVALID_FLOAT, U_ms,   comment, slot, 0);
   testPassed &= tester->DLog (AUTONUM, "XTime per point", x / length, 20e-9, INVALID_FLOAT, U_ns,   comment, slot, 0);
   burstPassed &= testPassed;
}

static int BurstRead(UINT slot, unsigned int tmu, int maxBurstSize)
{                               // Hss Burst Transfer
   int i;
   if (maxBurstSize < 1 || maxBurstSize > FXTMU_BURST_SIZE)
      maxBurstSize = FXTMU_BURST_SIZE;

   int burstStep = maxBurstSize / 8;

   //for (i = burstStep / 16 ; i <= burstStep / 2 ; i += burstStep / 16)
   //  for (i = burstStep / 4 ; i <= burstStep / 2 ; i += burstStep / 4)
   for (i = burstStep / 8; i <= burstStep / 4; i += burstStep / 8) {
      //memset (blockData, 0, FXTMU_BURST_SIZE * sizeof (STEPREG));
      for (int a = 0; a < FXTMU_BURST_SIZE; a++)
         blockData[a] = 0;
      WaitmSec(50);
      for (int b = 0; b < FXTMU_BURST_SIZE; b++)
         blockData[b] = 0;

      if (i <= FXTMU_BURST_SIZE)
         ReadFxTmuSize(slot, tmu, blockData, i);
   }


   //up to 16M memory
   //      for (i = (burstStep * 2) ; i <= maxBurstSize ; i += (burstStep * 2))
   for (i = (burstStep / 2); i <= maxBurstSize / 2; i += (burstStep / 2)) {
      //memset (blockData, 0, FXTMU_BURST_SIZE * sizeof (STEPREG));
      for (int a = 0; a < FXTMU_BURST_SIZE; a++)
         blockData[a] = 0;
      WaitmSec(50);
      for (int b = 0; b < FXTMU_BURST_SIZE; b++)
         blockData[b] = 0;
      WaitmSec(50);

      if (i <= FXTMU_BURST_SIZE)
         ReadFxTmuSize(slot, tmu, blockData, i / 2);
      //ReadFxTmuSize(slot, tmu, blockData, i / 2);
   }

   return 0;
}


bool QtmuBurstMemoryTest(UINT slot)
{
   BOOL g_testPassed = TRUE;
   int length = MAX_BURST_SAMPLES - 0;
   unsigned int tmu;
   char comment[64];
   sprintf(comment, "%d samples", length);
   BOOL debug = TRUE;
   BOOL option = TRUE;
   BOOL option_loop = TRUE;
   unsigned int tmu_select = 0;
   unsigned int tmu_select1 = 1;

   if (QtmuGoodForBurst(slot)) {
      tester->DLog(QTMU_CHECKER_BURST_MEMORY_TEST_NUMBER,
                   QTMU_CHECKER_BURST_MEMORY_TEST_NAME, TRUE, TRUE, TRUE,
                   U_BOOL, "", slot, 0);

      for (tmu = QTMU_TMUA; tmu < 4; tmu++) {
         if (tmu == 0) {
            tester->DLogTestMessage(0, "Loading External Memory (%s) ",
                                    "TMU A");
            LoadMemory(slot, tmu_select);
         }

         if (tmu == 2) {
            tester->DLogTestMessage(0, "Loading External Memory (%s) ",
                                    "TMU B");
            LoadMemory(slot, tmu_select1);
         }
         tester->DLogTestMessage(0, "Checking Burst Read Memory channel %d ",
                                 tmu + 1);
         //LoadMemory(slot, tmu); 
         BurstRead(slot, tmu, FXTMU_BURST_SIZE);
         debug = tester->GetParmBool("DEBUG_LOOP");
         option = tester->GetParmBool("TEST_OPTION");
         option_loop = option ^ burstPassed;
         if (!option_loop) {
            while (debug) {
               BurstRead(slot, tmu, FXTMU_BURST_SIZE);
            }
         }
      }

      g_testPassed &= burstPassed;

      // log result
      const char *testName = QTMU_CHECKER_BURST_MEMORY_TEST_NAME;
      if (!burstPassed) {
         tester->DLogFailMessage(slot, 0, AUTONUM, testName, "FAILED");
      } else {
         tester->DLogTestMessage(0, "Slot %d - %s PASSED", slot, testName);
      }

   } else {
      const char *testName = QTMU_CHECKER_BURST_MEMORY_TEST_NAME;
      tester->DLogTestMessage(0, "Slot %d - %s SKIPPED", slot, testName);
   }

   return g_testPassed ? true : false;
}






//This Test is to check out capacitor for AC compensate test 
//Basic test is to check out the lowpass filter responses due to RC circuit at C4 and C5
//The comparator circuit will swithing the voltage from 23V to 29V
//At 29V will measure 0 pulse width
bool Qtmu25VACCompensationTest(UINT slot)
{
   QtmuPulseWidthParameters
       PulseWidthParameters[QTMU_CHECKER_PULSE_WIDTH_MEASUREMENT_MODES];
   QtmuArmParameters ArmParameters;
   unsigned int channel;
   unsigned int num_measurements;
   unsigned int MeasurementMode;
//  unsigned int ArmingMode;
   eQtmuPath path;
   eQtmuFilter filter;
   double pulse_width;
   double pw_min;
   double pw_max;
   double *measured_value;
   unsigned long *event_count = NULL;
   char msg[512];
   char *meas_msg[QTMU_CHECKER_PULSE_WIDTH_MEASUREMENT_MODES] =
       { "Pos VOH-VOH", "Pos VOL-VOL", "Pos VOL-VOH", "Neg VOH-VOH",
"Neg VOH-VOL", "Neg VOL-VOL" };
   char test_description[128];
   bool done;
   BOOL all_pass = TRUE;
   BOOL debug = TRUE;
   BOOL option = TRUE;
   BOOL option_loop = TRUE;
   int wiper[1] = { 0 };
   // initial dlog
   tester->DLog(QTMU_CHECKER_25V_ACCOMPENSATION_TEST_NUMBER,
                QTMU_CHECKER_25V_ACCOMPENSATION_TEST_NAME, TRUE, TRUE,
                TRUE, U_BOOL, "", slot, 0);

   // Set measurement parameters
   // Rising edge - VOH to VOH
   PulseWidthParameters[0].StartEdge = RisingEdge;
   PulseWidthParameters[0].StartThreshold = Vol;
   PulseWidthParameters[0].StopThreshold = Voh;
   PulseWidthParameters[0].Samples = 1;
   // Rising edge - VOL to VOL

//  PulseWidthParameters[1].StartEdge      = RisingEdge;
//  PulseWidthParameters[1].StartThreshold = Vol;
//  PulseWidthParameters[1].StopThreshold  = Voh;
//  PulseWidthParameters[1].Samples        = 1;

   // Set the arming mode parameters that we want to test
   // We don't do CPU trigger because it will give negative time
   // Self arm on VOH
   ArmParameters.ArmingMode = ArmImmediate;
//  ArmParameters.ArmingParameters.ArmSelfParameters.ArmingThreshold = Voh;
   ArmParameters.TimeDelay = 0.0;
   ArmParameters.EventDelay = 0;

   QtmuForceAllTests();

   for (filter = Filter1MHz; filter <= Filter1MHz; filter++) {  //filer1
      path = BufferedPath_25V;
      // Loop for all signal inputs
      for (channel = QTMU_SIGNAL1_A; channel <= QTMU_SIGNAL_INPUTS_PER_BOARD; channel++) {      //channel1
         // Test only those that passed the connectivity test
         if (FilteredPathConnectivity[channel][BufferedPath_25V][filter] || ForceAll) { //path 1
            sprintf(msg, "%s (%s path, %s)", qtmu_channel_names[channel],
                    qtmu_path_names[path], qtmu_filter_names[filter]);

            // Connect path to calbus
            switch (path) {     //done
            case IndirectPath:
               qtmu->ConnectDirectPath(slot, channel, filter,
                                       QTMU_MIN_DIRECT_PATH_VOLTAGE,
                                       QTMU_MAX_DIRECT_PATH_VOLTAGE);
               break;
            case BufferedPath_25V:
               qtmu->ConnectBufferedPath(slot, channel, filter,
                                         QTMU_MIN_BUFFERED_PATH_25V_VOLTAGE,
                                         QTMU_MAX_BUFFERED_PATH_25V_VOLTAGE);
               break;
            case BufferedPath_100V:
               qtmu->ConnectBufferedPath(slot, channel, filter,
                                         QTMU_MIN_BUFFERED_PATH_100V_VOLTAGE,
                                         QTMU_MAX_BUFFERED_PATH_100V_VOLTAGE);
               break;
            }                   //done
            qtmu->WaituSec(2 * QTMU_RELAY_DELAY);
            // Connect path to calbus
            qtmu->ConnectCalBusPath(slot, channel);
            qtmu->SetCalpot(slot, channel, wiperA, (unsigned char) 0);
            qtmu->WaituSec(2 * QTMU_RELAY_DELAY);

            //      StartSelfTestWaveformHighVolt(slot, 200.0E-6 );
            // Wait a while to make sure the measurement has completed
            //                       qtmu->WaituSec(int(200.0E-6*1.0E6)*25);
            BOOL pass = TRUE;
            BOOL checkc1notinstall = FALSE;
            BOOL checkc1notinstalls = FALSE;
            BOOL checkc2notinstall = FALSE;
            BOOL checkc2notinstalls = FALSE;
            BOOL checkc1_2_install = FALSE;
            BOOL checkc1_2_installs = FALSE;
            BOOL c1_c4 = TRUE;
            BOOL c1 = TRUE;
            BOOL c4 = TRUE;
            BOOL c5 = TRUE;
            int count = 0;
            const int p = 2;
            double pulsearray[p];
            double vohset = 16.0;
            while (vohset < 20) {       //while
               qtmu->SetVol(slot, channel, 15.0);
               qtmu->SetVolHyst(slot, channel, 0.2);
               qtmu->SetVoh(slot, channel, vohset);
               qtmu->SetVohHyst(slot, channel, 0.2);

               MeasurementMode = 0;
               qtmu->SetPulseWidthMode(slot, channel,
                                       &PulseWidthParameters
                                       [MeasurementMode]);
               ArmParameters.ArmingParameters.ArmSelfParameters.
                   ArmingEdge = RisingEdge;

               qtmu->SetArmMode(slot, channel, &ArmParameters);
               qtmu->Start(slot, channel);

               StartSelfTestWaveformHighVolt(slot, 200.0E-6);
               // Wait a while to make sure the measurement has completed
               qtmu->WaituSec(int (200.0E-6 * 1.0E6) * 25);
               // Make sure the measurement has completed
               qtmu->MeasurementStatus(slot, channel, &done);

               pulse_width = 0.0;

               if (done)        //done1
               {                //done
                  qtmu->ReadMeasurements(slot, channel, &num_measurements,
                                         &event_count, &measured_value);

                  // Test the results if we got the expected number of measurements
                  if (num_measurements) {
                     if (num_measurements == 1) {
                        pulse_width = *measured_value;
                     }
                  }
                  if (measured_value) {
                     delete[]measured_value;
                     measured_value = NULL;
                  }

                  if (event_count) {
                     delete[]event_count;
                     event_count = NULL;
                  }
               }                //done
               if (!done && (vohset == 16.0))
                  checkc1notinstall = TRUE;
               if (!done && (vohset == 19.0))
                  checkc1notinstalls = TRUE;

               if (done && (vohset == 16.0))
                  checkc2notinstall = TRUE;
               if (done && (vohset == 19.0))
                  checkc2notinstalls = TRUE;

               if (done && (vohset == 16.0))
                  checkc1_2_install = TRUE;
               if (!done && (vohset == 19.0))
                  checkc1_2_installs = TRUE;

               pulsearray[count] = pulse_width;
               count++;
               vohset += 3.0;
            }                   //while
            pw_min = QTMU_CHECKER_MIN_ACCOMPENSATION_VOH;
            pw_max = QTMU_CHECKER_MAX_ACCOMPENSATION_VOH;
            c1 = checkc1notinstall ^ checkc1notinstalls;
            c4 = checkc2notinstall ^ checkc2notinstalls;
            c5 = c1 || c4;

            if (!c5) {

               sprintf(test_description,
                       "Pulse width C4 OR C8 ins not installed %s ",
                       meas_msg[MeasurementMode]);

               pass &=
                   tester->
                   DLog(QTMU_CHECKER_25V_ACCOMPENSATION_TEST_NUMBER +
                        (channel * 100) + (MeasurementMode + 1),
                        test_description, pulsearray[0], 1.0E-6, 1.0E-6,
                        U_us, msg, slot, channel);
            }


            c1_c4 = checkc1_2_install ^ checkc1_2_installs;
            if (!c1_c4) {

               sprintf(test_description, "Pulse width %s ",
                       meas_msg[MeasurementMode]);

               pass &=
                   tester->
                   DLog(QTMU_CHECKER_25V_ACCOMPENSATION_TEST_NUMBER +
                        (channel * 100) + (MeasurementMode + 1),
                        test_description, pulsearray[0], pw_min, pw_max,
                        U_us, msg, slot, channel);
            }

            if (!pass) {
               tester->SetFailed();
            }                   //done 1
            all_pass &= pass;


            //       } //meas mode 1
            StopSelfTestWaveform(slot);
            // Disconnect the path from the calbus
            qtmu->DisconnectPath(slot, channel);
            qtmu->WaituSec(QTMU_RELAY_DELAY);
         }                      //patrh1
      }                         //channel 1
   }                            //filter 1
   // log result
   const char *testName =
       QTMU_CHECKER_25V_ACCOMPENSATION_TEST_NAME
       "(TED->Stop & Start ACAMs)";
   if (!all_pass) {
      tester->DLogFailMessage(slot, 0, AUTONUM, testName, "FAILED");
   } else {
      tester->DLogTestMessage(0, "Slot %d - %s", slot, testName);
   }

   return all_pass ? true : false;
}



//This Test is to check out capacitor for AC compensate test 
//Basic test is to check out the lowpass filter responses due to RC circuit at C4 and C5
//The comparator circuit will swithing the voltage from 23V to 29V
//At 29V will measure 0 pulse width

bool Qtmu100VACCompensationTest(UINT slot)
{
   QtmuPulseWidthParameters
       PulseWidthParameters[QTMU_CHECKER_PULSE_WIDTH_MEASUREMENT_MODES];
   QtmuArmParameters ArmParameters;
   unsigned int channel;
   unsigned int num_measurements;
   unsigned int MeasurementMode;
//  unsigned int ArmingMode;
   eQtmuPath path;
   eQtmuFilter filter;
   double pulse_width;
   double pw_min;
   double pw_max;
   double *measured_value;
   unsigned long *event_count = NULL;
   char msg[512];
   char *meas_msg[QTMU_CHECKER_PULSE_WIDTH_MEASUREMENT_MODES] =
       { "Pos VOH-VOH", "Pos VOL-VOL", "Pos VOL-VOH", "Neg VOH-VOH",
"Neg VOH-VOL", "Neg VOL-VOL" };
   char test_description[128];
   bool done;
   BOOL all_pass = TRUE;
   BOOL debug = TRUE;
   BOOL option = TRUE;
   BOOL option_loop = TRUE;
   int wiper[1] = { 0 };
   // initial dlog
   tester->DLog(QTMU_CHECKER_100V_ACCOMPENSATION_TEST_NUMBER,
                QTMU_CHECKER_100V_ACCOMPENSATION_TEST_NAME, TRUE, TRUE,
                TRUE, U_BOOL, "", slot, 0);

   // Set measurement parameters
   // Rising edge - VOH to VOH
   PulseWidthParameters[0].StartEdge = RisingEdge;
   PulseWidthParameters[0].StartThreshold = Vol;
   PulseWidthParameters[0].StopThreshold = Voh;
   PulseWidthParameters[0].Samples = 1;
   // Rising edge - VOL to VOL

//  PulseWidthParameters[1].StartEdge      = RisingEdge;
//  PulseWidthParameters[1].StartThreshold = Vol;
//  PulseWidthParameters[1].StopThreshold  = Voh;
//  PulseWidthParameters[1].Samples        = 1;

   // Set the arming mode parameters that we want to test
   // We don't do CPU trigger because it will give negative time
   // Self arm on VOH
   ArmParameters.ArmingMode = ArmImmediate;
//  ArmParameters.ArmingParameters.ArmSelfParameters.ArmingThreshold = Voh;
   ArmParameters.TimeDelay = 0.0;
   ArmParameters.EventDelay = 0;

   QtmuForceAllTests();

   for (filter = Filter1MHz; filter <= Filter1MHz; filter++) {  //filer1
      path = BufferedPath_100V;
      // Loop for all signal inputs
      for (channel = QTMU_SIGNAL1_A; channel <= QTMU_SIGNAL_INPUTS_PER_BOARD; channel++) {      //channel1
         // Test only those that passed the connectivity test
         if (FilteredPathConnectivity[channel][BufferedPath_100V][filter] || ForceAll) {        //path 1
            sprintf(msg, "%s (%s path, %s)", qtmu_channel_names[channel],
                    qtmu_path_names[path], qtmu_filter_names[filter]);

            // Connect path to calbus
            switch (path) {     //done
            case IndirectPath:
               qtmu->ConnectDirectPath(slot, channel, filter,
                                       QTMU_MIN_DIRECT_PATH_VOLTAGE,
                                       QTMU_MAX_DIRECT_PATH_VOLTAGE);
               break;
            case BufferedPath_25V:
               qtmu->ConnectBufferedPath(slot, channel, filter,
                                         QTMU_MIN_BUFFERED_PATH_25V_VOLTAGE,
                                         QTMU_MAX_BUFFERED_PATH_25V_VOLTAGE);
               break;
            case BufferedPath_100V:
               qtmu->ConnectBufferedPath(slot, channel, filter,
                                         QTMU_MIN_BUFFERED_PATH_100V_VOLTAGE,
                                         QTMU_MAX_BUFFERED_PATH_100V_VOLTAGE);
               break;
            }                   //done
            qtmu->WaituSec(2 * QTMU_RELAY_DELAY);
            // Connect path to calbus
            qtmu->ConnectCalBusPath(slot, channel);
            qtmu->SetCalpot(slot, channel, wiperB, (unsigned char) 0);
            qtmu->WaituSec(2 * QTMU_RELAY_DELAY);

            //      StartSelfTestWaveformHighVolt(slot, 200.0E-6 );
            // Wait a while to make sure the measurement has completed
            //                       qtmu->WaituSec(int(200.0E-6*1.0E6)*25);
            BOOL pass = TRUE;
            BOOL checkc1notinstall = FALSE;
            BOOL checkc1notinstalls = FALSE;
            BOOL checkc2notinstall = FALSE;
            BOOL checkc2notinstalls = FALSE;
            BOOL checkc1_2_install = FALSE;
            BOOL checkc1_2_installs = FALSE;
            BOOL c1_c4 = TRUE;
            BOOL c1 = TRUE;
            BOOL c4 = TRUE;
            BOOL c5 = TRUE;
            int count = 0;
            const int p = 2;
            double pulsearray[p];
            double vohset = 23.0;
            while (vohset < 30) {       //while
               qtmu->SetVol(slot, channel, 22.0);
               qtmu->SetVolHyst(slot, channel, 0.2);
               qtmu->SetVoh(slot, channel, vohset);
               qtmu->SetVohHyst(slot, channel, 0.2);

               MeasurementMode = 0;
               qtmu->SetPulseWidthMode(slot, channel,
                                       &PulseWidthParameters
                                       [MeasurementMode]);
               ArmParameters.ArmingParameters.ArmSelfParameters.
                   ArmingEdge = RisingEdge;

               qtmu->SetArmMode(slot, channel, &ArmParameters);
               qtmu->Start(slot, channel);

               StartSelfTestWaveformHighVolt(slot, 200.0E-6);
               // Wait a while to make sure the measurement has completed
               qtmu->WaituSec(int (200.0E-6 * 1.0E6) * 25);
               // Make sure the measurement has completed
               qtmu->MeasurementStatus(slot, channel, &done);

               pulse_width = 0.0;

               if (done)        //done1
               {                //done
                  qtmu->ReadMeasurements(slot, channel, &num_measurements,
                                         &event_count, &measured_value);

                  // Test the results if we got the expected number of measurements
                  if (num_measurements) {
                     if (num_measurements == 1) {
                        pulse_width = *measured_value;
                     }
                  }
                  if (measured_value) {
                     delete[]measured_value;
                     measured_value = NULL;
                  }

                  if (event_count) {
                     delete[]event_count;
                     event_count = NULL;
                  }
               }                //done
               if (!done && (vohset == 23.0))
                  checkc1notinstall = TRUE;
               if (!done && (vohset == 29.0))
                  checkc1notinstalls = TRUE;

               if (done && (vohset == 23.0))
                  checkc2notinstall = TRUE;
               if (done && (vohset == 29.0))
                  checkc2notinstalls = TRUE;

               if (done && (vohset == 23.0))
                  checkc1_2_install = TRUE;
               if (!done && (vohset == 29.0))
                  checkc1_2_installs = TRUE;

               pulsearray[count] = pulse_width;
               count++;
               vohset += 6.0;
            }                   //while
            pw_min = QTMU_CHECKER_MIN_ACCOMPENSATION_100_VOH;
            pw_max = QTMU_CHECKER_MAX_ACCOMPENSATION_100_VOH;
            c1 = checkc1notinstall ^ checkc1notinstalls;
            c4 = checkc2notinstall ^ checkc2notinstalls;
            c5 = c1 || c4;

            if (!c5) {

               sprintf(test_description,
                       "Pulse width C4 OR C8 ins not installed %s ",
                       meas_msg[MeasurementMode]);

               pass &=
                   tester->
                   DLog(QTMU_CHECKER_100V_ACCOMPENSATION_TEST_NUMBER +
                        (channel * 100) + (MeasurementMode + 1),
                        test_description, pulsearray[0], 1.0E-6, 1.0E-6,
                        U_us, msg, slot, channel);
            }


            c1_c4 = checkc1_2_install ^ checkc1_2_installs;
            if (!c1_c4) {

               sprintf(test_description, "Pulse width %s ",
                       meas_msg[MeasurementMode]);

               pass &=
                   tester->
                   DLog(QTMU_CHECKER_100V_ACCOMPENSATION_TEST_NUMBER +
                        (channel * 100) + (MeasurementMode + 1),
                        test_description, pulsearray[0], pw_min, pw_max,
                        U_us, msg, slot, channel);
            }

            if (!pass) {
               tester->SetFailed();
            }                   //done 1
            all_pass &= pass;


            //       } //meas mode 1
            StopSelfTestWaveform(slot);
            // Disconnect the path from the calbus
            qtmu->DisconnectPath(slot, channel);
            qtmu->WaituSec(QTMU_RELAY_DELAY);
         }                      //patrh1
      }                         //channel 1
   }                            //filter 1
   // log result
   const char *testName =
       QTMU_CHECKER_100V_ACCOMPENSATION_TEST_NAME
       "(TED->Stop & Start ACAMs)";
   if (!all_pass) {
      tester->DLogFailMessage(slot, 0, AUTONUM, testName, "FAILED");
   } else {
      tester->DLogTestMessage(0, "Slot %d - %s", slot, testName);
   }

   return all_pass ? true : false;
}


//Can using a same method on 25vaccomensation test for trigger test... because
// trigger signal must be larger than signal
/*
bool Qtmu25VTriggerACCompensationTest(UINT slot)
{
  QtmuPulseWidthParameters PulseWidthParameters[QTMU_CHECKER_PULSE_WIDTH_MEASUREMENT_MODES];
  QtmuArmParameters  ArmParameters;
  unsigned int channel;
  unsigned int trigger;
  unsigned int num_measurements;
  unsigned int MeasurementMode;
//  unsigned int ArmingMode;
  eQtmuPath   path;
   eQtmuFilter filter;
  double pulse_width;
  double pw_min;
  double pw_max;
  double *measured_value;
  unsigned long *event_count = NULL;
  char msg[512];
  char *meas_msg[QTMU_CHECKER_PULSE_WIDTH_MEASUREMENT_MODES] = { "Pos VOH-VOH", "Pos VOL-VOL", "Pos VOL-VOH", "Neg VOH-VOH", "Neg VOH-VOL", "Neg VOL-VOL" };
  char test_description[128];
  bool done;
  BOOL all_pass = TRUE;
  BOOL debug = TRUE;
  BOOL option = TRUE;
  BOOL option_loop = TRUE;
 int wiper [1] = {0};
  // initial dlog
  tester->DLog(QTMU_CHECKER_25V_TRIGGER_ACCOMPENSATION_TEST_NUMBER, QTMU_CHECKER_25V_TRIGGER_ACCOMPENSATION_TEST_NAME, TRUE, TRUE, TRUE, U_BOOL, "",slot,0

  // Set measurement parameters
  // Rising edge - VOH to VOH
  PulseWidthParameters[0].StartEdge      = RisingEdge;
  PulseWidthParameters[0].StartThreshold = Vol;
  PulseWidthParameters[0].StopThreshold  = Voh;
  PulseWidthParameters[0].Samples        = 1;
  // Rising edge - VOL to VOL
 
//  PulseWidthParameters[1].StartEdge      = RisingEdge;
//  PulseWidthParameters[1].StartThreshold = Vol;
//  PulseWidthParameters[1].StopThreshold  = Voh;
//  PulseWidthParameters[1].Samples        = 1;

  // Set the arming mode parameters that we want to test
  // We don't do CPU trigger because it will give negative time
  // Self arm on VOH
  
  
  QtmuForceAllTests();
 
		//	for (channel = QTMU_SIGNAL1_A; channel <=  QTMU_SIGNAL_INPUTS_PER_BOARD; channel++) 
		for (trigger = QTMU_TRIGGER1; trigger <= QTMU_TRIGGER4; trigger++)
			{ //channel1
        // Test only those that passed the connectivity test
			//	if (FilteredPathConnectivity[channel][BufferedPath_25V][filter] || ForceAll)
				if (FindSignalInputForTrigger(trigger, &channel, &path, &filter))
				{ //path 1
					path = BufferedPath_25V;
					filter = Filter10MHz;
					sprintf(msg, "%s (%s path, %s)", qtmu_channel_names[channel], qtmu_path_names[path], qtmu_filter_names[filter]);

          // Connect path to calbus
				switch (path) { //done
				case IndirectPath:
				qtmu->ConnectDirectPath(slot, channel, filter, QTMU_MIN_DIRECT_PATH_VOLTAGE, QTMU_MAX_DIRECT_PATH_VOLTAGE);
				break;
				case BufferedPath_25V:
				qtmu->ConnectBufferedPath(slot, channel, filter, QTMU_MIN_BUFFERED_PATH_25V_VOLTAGE, QTMU_MAX_BUFFERED_PATH_25V_VOLTAGE);
				break;
				case BufferedPath_100V:
				qtmu->ConnectBufferedPath(slot, channel, filter, QTMU_MIN_BUFFERED_PATH_100V_VOLTAGE, QTMU_MAX_BUFFERED_PATH_100V_VOLTAGE);
				break;
							 } //done
				qtmu->WaituSec(2*QTMU_RELAY_DELAY);
      // Connect path to calbus
				qtmu->ConnectCalBusPath(slot, channel);
				qtmu->SetCalpot(slot, channel, wiperA, (unsigned char) 0); 
				qtmu->WaituSec(2*QTMU_RELAY_DELAY);
          
			for (filter = Filter1MHz; filter <= Filter1MHz; filter++) 
			{
        // Only perform this test on channels that (so far) have connectivity
				if (FilteredPathConnectivity[trigger][BufferedPath_25V][filter] || ForceAll) 
				{
				sprintf(msg, "%s - %s", qtmu_channel_names[trigger], qtmu_filter_names[filter]);

				qtmu->ConnectBufferedPath(slot, trigger, filter, QTMU_MIN_BUFFERED_PATH_25V_VOLTAGE, QTMU_MAX_BUFFERED_PATH_25V_VOLTAGE);
				qtmu->WaituSec(2*QTMU_RELAY_DELAY);
				qtmu->SetCalpot(slot, trigger, wiperA, 0);
				qtmu->WaituSec(2*QTMU_RELAY_DELAY);
				qtmu->ConnectCalBusPath(slot, trigger); 
				qtmu->WaituSec(2*QTMU_RELAY_DELAY);
			//	StartSelfTestWaveformHighVolt(slot, 200.0E-6 );
					// Wait a while to make sure the measurement has completed
			//	qtmu->WaituSec(int(200.0E-6*1.0E6)*25);
				
				  ArmParameters.ArmingMode = ArmTriggerPath;
    ArmParameters.ArmingParameters.ArmTriggerParameters.TriggerChannel = trigger;
    ArmParameters.ArmingParameters.ArmTriggerParameters.ArmingEdge     = RisingEdge;
  
//  ArmParameters.ArmingMode = ArmSelf;
//  ArmParameters.ArmingParameters.ArmSelfParameters.ArmingThreshold = Voh;
  ArmParameters.TimeDelay  = 0.0;
  ArmParameters.EventDelay = 0;
				
				BOOL pass = TRUE;
				BOOL checkc1notinstall = FALSE;
				BOOL checkc1notinstalls = FALSE;
				BOOL checkc2notinstall = FALSE;
				BOOL checkc2notinstalls = FALSE;
				BOOL checkc1_2_install = FALSE;
				BOOL checkc1_2_installs = FALSE;
				BOOL c1_c4 = TRUE;
				BOOL c1 = TRUE;
				BOOL c4 = TRUE;
				BOOL c5 = TRUE;
				int count =0;
				const int p = 2;
				double pulsearray[p];
				double vtrig = 16.0;
					qtmu->SetVol     (slot, channel, 15.0);
					qtmu->SetVolHyst (slot, channel, 0.2);
					qtmu->SetVoh     (slot, channel, 16.0);
					qtmu->SetVohHyst (slot, channel, 0.2);	
				while (vtrig < 18)
				{  //whil	
					qtmu->SetVtrig   (slot, trigger, vtrig);
					qtmu->SetTrigHyst(slot, trigger, 0.2);

					MeasurementMode = 0;
					qtmu->SetPulseWidthMode(slot, channel, &PulseWidthParameters[MeasurementMode]);
			
					//	ArmParameters.ArmingParameters.ArmSelfParameters.ArmingEdge = RisingEdge;

					qtmu->SetArmMode (slot, channel, &ArmParameters);
					qtmu->Start(slot, channel);
					
					StartSelfTestWaveformHighVolt(slot, 200.0E-6 );
					// Wait a while to make sure the measurement has completed
					 qtmu->WaituSec(int(200.0E-6*1.0E6)*25);
					qtmu->WaitmSec(50);
					// Make sure the measurement has completed
					qtmu->MeasurementStatus    (slot, channel, &done);

					pulse_width = 0.0;
					
					if (done) //done1
					{  //done
					 qtmu->ReadMeasurements(slot, channel, &num_measurements, &event_count, &measured_value);

						// Test the results if we got the expected number of measurements
						if (num_measurements) 
						{
							if (num_measurements == 1) 
							{
								pulse_width = *measured_value;
							}
						}
						if (measured_value) 
						{
							delete[] measured_value;
							measured_value = NULL;
						}
              		  
						if(event_count) 
						{
							delete[] event_count;
							event_count = NULL;
						}
					}  //done
					if (!done && (vtrig == 14.0))  
						checkc1notinstall = TRUE;
					if (!done && (vtrig == 19.0))  
						checkc1notinstalls = TRUE;
					
					if (done && (vtrig == 14.0))
						checkc2notinstall = TRUE;
					if (done && (vtrig == 19.0))  
						checkc2notinstalls = TRUE;

					if (done && (vtrig == 14.0))
						checkc1_2_install = TRUE;
					if (!done && (vtrig == 19.0))  
						checkc1_2_installs = TRUE;
					
					pulsearray[count] = pulse_width;
					count++;
					vtrig += 2.0;
				}//while
				pw_min = QTMU_CHECKER_MIN_ACCOMPENSATION_VOH;
				pw_max = QTMU_CHECKER_MAX_ACCOMPENSATION_VOH;
				c1 =   checkc1notinstall ^ checkc1notinstalls;
				c4 =   checkc2notinstall ^ checkc2notinstalls;
				c5 = c1 || c4;
				
			if (!c5) 
			{
			
				sprintf(test_description, "Pulse width C4 OR C8 ins not installed %s ", meas_msg[MeasurementMode]);

				pass &= tester->DLog(QTMU_CHECKER_25V_ACCOMPENSATION_TEST_NUMBER+(channel*100)+(MeasurementMode+1), test_description, pulsearray[0], 
                             1.0E-6, 1.0E-6, U_us, msg,slot,channel
				}


			c1_c4 = checkc1_2_install ^ checkc1_2_installs;
			if (!c1_c4)
				{
			
				sprintf(test_description, "Pulse width %s ", meas_msg[MeasurementMode]);

				pass &= tester->DLog(QTMU_CHECKER_25V_ACCOMPENSATION_TEST_NUMBER+(channel*100)+(MeasurementMode+1), test_description, pulsearray[0], 
                             pw_min, pw_max, U_us, msg,slot,channel
				}
        
					if (!pass){tester->SetFailed();
				} //done 1
				pass &=  FilteredPathConnectivity[trigger][BufferedPath_25V][filter];
					all_pass &=pass;                                           
				}
				}
	  
		//	 } //meas mode 1
		StopSelfTestWaveform(slot);
		qtmu->WaituSec(QTMU_RELAY_DELAY);
		qtmu->DisconnectPath(slot, trigger);
		qtmu->WaituSec(QTMU_RELAY_DELAY);
		qtmu->DisconnectPath(slot, channel);
      // Disconnect the path from the calbus
		qtmu->DisconnectPath(slot, channel);
		qtmu->WaituSec(QTMU_RELAY_DELAY);
					}//patrh1
				}	//channel 1
			
  // log result
  const char *testName = QTMU_CHECKER_25V_ACCOMPENSATION_TEST_NAME "(TED->Stop & Start ACAMs)";
  if (!all_pass) {
	tester->DLogFailMessage(slot,0, AUTONUM, testName, "FAILED");
  }
  else {
    tester->DLogTestMessage(0, "Slot %d - %s", slot, testName);
  }

  return all_pass ? true : false;
}

*/



//---------------------------------------------------------------------------------------------------------------------
// QtmuDirectPathOpenCircuitTest
// Measure offset voltage for all channels at Direct Path.
// Connecting all relays under test channel
// Ovi forcing 0V then measuring all offset voltages. 
//---------------------------------------------------------------------------------------------------------------------

/*Measure offset voltage for all channels at Direct Path.  
Ovi forcing 0V then measuring all offset voltages.*/

bool QtmuSelfTestHighVoltLeakageCircuitTest(UINT slot)
{
   unsigned int oviSlot;
   unsigned int channel;
   double termination_voltage = 0.0;
   char msg[512];
   BOOL pass = TRUE;

   // initial log
   tester->DLog(QTMU_CHECKER_SELFTEST_HIGHVOLT_LEAK_TEST_NUMBER,
                QTMU_CHECKER_SELFTEST_HIGHVOLT_LEAK_TEST_NAME, TRUE, TRUE,
                TRUE, U_BOOL, "", slot, 0);

   oviSlot = OviSlotForCageSlot(slot);

   // LEAVE THIS HERE FOR NOW, BUT TAKEIT OUT LATER!!!!!!!!!!!!!
   qtmu->SetRegister(slot, QTMU_MISC_RLYS, (unsigned short int) 0x0020);
   qtmu->WaituSec(QTMU_RELAY_DELAY);

   // Connect the QTMU calbus to the backplane
   qtmu->ConnectCalbusToBackplane(slot);

   // Connect OVI channel to backplane
   ovi->SetRelays(oviSlot, QTMU_CHECKER_OVI_CHANNEL, OVI_RELAY_CLOSE,
                  OVI_RELAY_CALIBRATION);
   ovi->ConnectLocalGroundSense(oviSlot, VI_RELAY_CLOSE);
   WaitmSec(QTMU_CHECKER_OVI_RELAY_DELAY);

   QtmuForceAllTests();
   //hvo for (channel = QTMU_SIGNAL1_A; channel <= QTMU_TOTAL_INPUTS_PER_BOARD; channel++)
   for (channel = QTMU_SIGNAL1_A; channel <= QTMU_SIGNAL1_A; channel++) {
      // Only perform this test on channels that (so far) have connectivity
      if (DirectPathConnectivity[channel] || ForceAll) {
         sprintf(msg, "%s", qtmu_channel_names[channel]);

         //turn off Wave form

         qtmu->SetRegister(slot, QTMU_SELF_SEL, (unsigned short int) 0x0);
         //close high selftest voltage relay
         qtmu->SetRegister(slot, QTMU_MISC_RLYS,
                           (unsigned short int) 0x0780);
         qtmu->WaituSec(QTMU_RELAY_DELAY);
         ovi->SetCurrent(oviSlot, QTMU_CHECKER_OVI_CHANNEL,
                         QTMU_CHECKER_DIRECT_OPEN_CIRCUIT_TEST_CURRENT,
                         500.0E-3, -500.0E-3, VI_RANGE_5UA, VI_RANGE_16V);

         // Gate OVI on
         ovi->GateOn(oviSlot, QTMU_CHECKER_OVI_CHANNEL);
         WaitmSec(QTMU_CHECKER_OVI_SET_VOLTAGE_DELAY);

         // Measure the termination voltage
         termination_voltage = 0.0;
         termination_voltage =
             ovi->MeasureVoltage(oviSlot, QTMU_CHECKER_OVI_CHANNEL);

         pass &=
             tester->DLog(QTMU_CHECKER_SELFTEST_HIGHVOLT_LEAK_TEST_NUMBER +
                          (channel * 10),
                          "High Voltage Leak (offset voltage) ",
                          termination_voltage,
                          QTMU_CHECKER_MIN_SELFTEST_LEAKAGE_CIRCUIT_VOLTAGE,
                          QTMU_CHECKER_MAX_SELFTEST_LEAKAGE_CIRCUIT_VOLTAGE,
                          U_mV, msg, slot, channel);


//*********************************************
//THIS SECTION IS FOR TROUBLE SHOOTING

         if (!pass) {
            //Set a Breakpoint at -> tester->SetFailed 
            tester->SetFailed();
         }
//*********************************************


         // Gate OVI off
         ovi->GateOff(oviSlot, QTMU_CHECKER_OVI_CHANNEL);
         WaitmSec(QTMU_CHECKER_OVI_RELAY_DELAY);
      }

   }

   // Disconnect OVI from backplane
   ovi->SetRelays(oviSlot, QTMU_CHECKER_OVI_CHANNEL, OVI_RELAY_OPEN,
                  OVI_RELAY_CALIBRATION);
   ovi->ConnectLocalGroundSense(oviSlot, VI_RELAY_OPEN);
   WaitmSec(QTMU_CHECKER_OVI_RELAY_DELAY);
   StopSelfTestWaveform(slot);
   qtmu->WaituSec(QTMU_RELAY_DELAY);

   // Disconnect the QTMU from the backplane
   qtmu->DisconnectCalbusFromBackplane(slot);
   WaitmSec(QTMU_CHECKER_OVI_RELAY_DELAY);

   // log result
   const char *testName = QTMU_CHECKER_SELFTEST_HIGHVOLT_LEAK_TEST_NAME;
   if (!pass) {
      tester->DLogFailMessage(slot, 0, AUTONUM, testName, "FAILED");
   } else {
      tester->DLogTestMessage(0, "Slot %d - %s", slot, testName);
   }

   return pass ? true : false;
}



/*Measure offset voltage for selftest circuit   
Ovi forcing 0V then measuring all offset voltages.*/

bool QtmuSelfTestHighCurrentLeakageCircuitTest(UINT slot)
{
   unsigned int oviSlot;
   unsigned int channel;
   double termination_voltage = 0.0;
   char msg[512];
   BOOL pass = TRUE;

   // initial log
   tester->DLog(QTMU_CHECKER_SELFTEST_HIGHCURRENT_LEAK_TEST_NUMBER,
                QTMU_CHECKER_SELFTEST_HIGHCURRENT_LEAK_TEST_NAME, TRUE,
                TRUE, TRUE, U_BOOL, "", slot, 0);

   oviSlot = OviSlotForCageSlot(slot);

   // LEAVE THIS HERE FOR NOW, BUT TAKEIT OUT LATER!!!!!!!!!!!!!
   qtmu->SetRegister(slot, QTMU_MISC_RLYS, (unsigned short int) 0x0020);
   qtmu->WaituSec(QTMU_RELAY_DELAY);

   // Connect the QTMU calbus to the backplane
   qtmu->ConnectCalbusToBackplane(slot);

   // Connect OVI channel to backplane
   ovi->SetRelays(oviSlot, QTMU_CHECKER_OVI_CHANNEL, OVI_RELAY_CLOSE,
                  OVI_RELAY_CALIBRATION);
   ovi->ConnectLocalGroundSense(oviSlot, VI_RELAY_CLOSE);
   WaitmSec(QTMU_CHECKER_OVI_RELAY_DELAY);

   QtmuForceAllTests();

   for (channel = QTMU_SIGNAL1_A; channel <= QTMU_SIGNAL1_A; channel++) {
      // Only perform this test on channels that (so far) have connectivity
      if (DirectPathConnectivity[channel] || ForceAll) {
         sprintf(msg, "%s", qtmu_channel_names[channel]);

         //turn off Wave form
         qtmu->SetRegister(slot, QTMU_SELF_SEL, (unsigned short int) 0x0);
         //close high selftest voltage relay
         qtmu->SetRegister(slot, QTMU_MISC_RLYS,
                           (unsigned short int) 0x04C0);
         qtmu->WaituSec(QTMU_RELAY_DELAY);
         ovi->SetCurrent(oviSlot, QTMU_CHECKER_OVI_CHANNEL,
                         QTMU_CHECKER_DIRECT_OPEN_CIRCUIT_TEST_CURRENT,
                         500.0E-3, -500.0E-3, VI_RANGE_5UA, VI_RANGE_16V);
         // Gate OVI on
         ovi->GateOn(oviSlot, QTMU_CHECKER_OVI_CHANNEL);
         WaitmSec(QTMU_CHECKER_OVI_SET_VOLTAGE_DELAY);

         // Measure the termination voltage
         termination_voltage = 0.0;
         termination_voltage =
             ovi->MeasureVoltage(oviSlot, QTMU_CHECKER_OVI_CHANNEL);

         pass &=
             tester->
             DLog(QTMU_CHECKER_SELFTEST_HIGHCURRENT_LEAK_TEST_NUMBER +
                  (channel * 10), "High current(offset voltage) ",
                  termination_voltage,
                  QTMU_CHECKER_MIN_SELFTEST_LEAKAGE_CIRCUIT_VOLTAGE,
                  QTMU_CHECKER_MAX_SELFTEST_LEAKAGE_CIRCUIT_VOLTAGE, U_mV,
                  msg, slot, channel);


//*********************************************
//THIS SECTION IS FOR TROUBLE SHOOTING

         if (!pass) {
            //Set a Breakpoint at -> tester->SetFailed 
            tester->SetFailed();
         }
//*********************************************


         // Gate OVI off
         ovi->GateOff(oviSlot, QTMU_CHECKER_OVI_CHANNEL);
         WaitmSec(QTMU_CHECKER_OVI_RELAY_DELAY);
      }

   }

   // Disconnect OVI from backplane
   ovi->SetRelays(oviSlot, QTMU_CHECKER_OVI_CHANNEL, OVI_RELAY_OPEN,
                  OVI_RELAY_CALIBRATION);
   ovi->ConnectLocalGroundSense(oviSlot, VI_RELAY_OPEN);
   WaitmSec(QTMU_CHECKER_OVI_RELAY_DELAY);
   StopSelfTestWaveform(slot);
   qtmu->WaituSec(QTMU_RELAY_DELAY);

   // Disconnect the QTMU from the backplane
   qtmu->DisconnectCalbusFromBackplane(slot);
   WaitmSec(QTMU_CHECKER_OVI_RELAY_DELAY);

   // log result
   const char *testName = QTMU_CHECKER_SELFTEST_HIGHCURRENT_LEAK_TEST_NAME;
   if (!pass) {
      tester->DLogFailMessage(slot, 0, AUTONUM, testName, "FAILED");
   } else {
      tester->DLogTestMessage(0, "Slot %d - %s", slot, testName);
   }

   return pass ? true : false;
}



/*Measure offset voltage for selftest circuit   
Ovi forcing 0V then measuring all offset voltages.*/

bool QtmuSelfTestHighCurrentCircuitTest(UINT slot)
{
   unsigned int oviSlot;
   unsigned int channel;
   double termination_voltage = 0.0;
   char msg[512];
   BOOL pass = TRUE;

   // initial log
   tester->DLog(QTMU_CHECKER_SELFTEST_HIGHCURRENT_TEST_NUMBER,
                QTMU_CHECKER_SELFTEST_HIGHCURRENT_TEST_NAME, TRUE, TRUE,
                TRUE, U_BOOL, "", slot, 0);

   oviSlot = OviSlotForCageSlot(slot);

   // LEAVE THIS HERE FOR NOW, BUT TAKEIT OUT LATER!!!!!!!!!!!!!
   qtmu->SetRegister(slot, QTMU_MISC_RLYS, (unsigned short int) 0x0020);
   qtmu->WaituSec(QTMU_RELAY_DELAY);

   // Connect the QTMU calbus to the backplane
   qtmu->ConnectCalbusToBackplane(slot);

   // Connect OVI channel to backplane
   ovi->SetRelays(oviSlot, QTMU_CHECKER_OVI_CHANNEL, OVI_RELAY_CLOSE,
                  OVI_RELAY_CALIBRATION);
   ovi->ConnectLocalGroundSense(oviSlot, VI_RELAY_CLOSE);
   WaitmSec(QTMU_CHECKER_OVI_RELAY_DELAY);

   QtmuForceAllTests();

   for (channel = QTMU_SIGNAL1_A; channel <= QTMU_SIGNAL1_A; channel++) {
      // Only perform this test on channels that (so far) have connectivity
      if (DirectPathConnectivity[channel] || ForceAll) {
         sprintf(msg, "%s", qtmu_channel_names[channel]);

         //turn off Wave formQTMU_SELF_SEL
         qtmu->SetRegister(slot, QTMU_MISC_RLYS,
                           (unsigned short int) 0x04C0);
         qtmu->WaituSec(QTMU_RELAY_DELAY);
         qtmu->SetRegister(slot, QTMU_SELF_SEL, (unsigned short int) 0x3);
         qtmu->WaituSec(QTMU_RELAY_DELAY);
         ovi->SetCurrent(oviSlot, QTMU_CHECKER_OVI_CHANNEL,
                         QTMU_CHECKER_DIRECT_OPEN_CIRCUIT_TEST_CURRENT,
                         15.0, -15.0, VI_RANGE_5UA, VI_RANGE_16V);
         // Gate OVI on
         ovi->GateOn(oviSlot, QTMU_CHECKER_OVI_CHANNEL);
         WaitmSec(QTMU_CHECKER_OVI_SET_VOLTAGE_DELAY);

         // Measure the termination voltage
         termination_voltage = 0.0;
         termination_voltage =
             ovi->MeasureVoltage(oviSlot, QTMU_CHECKER_OVI_CHANNEL);

         pass &=
             tester->DLog(QTMU_CHECKER_SELFTEST_HIGHCURRENT_TEST_NUMBER +
                          (channel * 10), "High Current Buffer ",
                          termination_voltage,
                          QTMU_CHECKER_MIN_SELFTEST_HIGHCURRENT_CIRCUIT_VOLTAGE,
                          QTMU_CHECKER_MAX_SELFTEST_HIGHCURRENT_CIRCUIT_VOLTAGE,
                          U_V, msg, slot, channel);


//*********************************************
//THIS SECTION IS FOR TROUBLE SHOOTING

         if (!pass) {
            //Set a Breakpoint at -> tester->SetFailed 
            tester->SetFailed();
         }
//*********************************************


         // Gate OVI off
         ovi->GateOff(oviSlot, QTMU_CHECKER_OVI_CHANNEL);
         WaitmSec(QTMU_CHECKER_OVI_RELAY_DELAY);
      }

   }

   StopSelfTestWaveform(slot);
   qtmu->WaituSec(QTMU_RELAY_DELAY);
   // Disconnect OVI from backplane
   ovi->SetRelays(oviSlot, QTMU_CHECKER_OVI_CHANNEL, OVI_RELAY_OPEN,
                  OVI_RELAY_CALIBRATION);
   ovi->ConnectLocalGroundSense(oviSlot, VI_RELAY_OPEN);
   WaitmSec(QTMU_CHECKER_OVI_RELAY_DELAY);
   // Disconnect the QTMU from the backplane
   qtmu->DisconnectCalbusFromBackplane(slot);
   WaitmSec(QTMU_CHECKER_OVI_RELAY_DELAY);
   qtmu->SetRegister(slot, QTMU_SELF_SEL, (unsigned short int) 0x0);
   // log result
   const char *testName = QTMU_CHECKER_SELFTEST_HIGHCURRENT_TEST_NAME;
   if (!pass) {
      tester->DLogFailMessage(slot, 0, AUTONUM, testName, "FAILED");
   } else {
      tester->DLogTestMessage(0, "Slot %d - %s", slot, testName);
   }

   return pass ? true : false;
}


bool QtmuSelfTestHighVoltCircuitTest(UINT slot)
{
   unsigned int oviSlot;
   unsigned int channel;
   double termination_voltage = 0.0;
   char msg[512];
   BOOL pass = TRUE;

   // initial log
   tester->DLog(QTMU_CHECKER_SELFTEST_HIGHVOLT_TEST_NUMBER,
                QTMU_CHECKER_SELFTEST_HIGHVOLT_TEST_NAME, TRUE, TRUE, TRUE,
                U_BOOL, "", slot, 0);

   oviSlot = OviSlotForCageSlot(slot);

   // LEAVE THIS HERE FOR NOW, BUT TAKEIT OUT LATER!!!!!!!!!!!!!
   qtmu->SetRegister(slot, QTMU_MISC_RLYS, (unsigned short int) 0x0020);
   qtmu->WaituSec(QTMU_RELAY_DELAY);

   // Connect the QTMU calbus to the backplane
   qtmu->ConnectCalbusToBackplane(slot);

   // Connect OVI channel to backplane
   ovi->SetRelays(oviSlot, QTMU_CHECKER_OVI_CHANNEL, OVI_RELAY_CLOSE,
                  OVI_RELAY_CALIBRATION);
   ovi->ConnectLocalGroundSense(oviSlot, VI_RELAY_CLOSE);
   WaitmSec(QTMU_CHECKER_OVI_RELAY_DELAY);

   QtmuForceAllTests();

   for (channel = QTMU_SIGNAL1_A; channel <= QTMU_SIGNAL1_A; channel++) {
      // Only perform this test on channels that (so far) have connectivity
      if (DirectPathConnectivity[channel] || ForceAll) {
         sprintf(msg, "%s", qtmu_channel_names[channel]);

         //close high selftest voltage relay
         qtmu->SetRegister(slot, QTMU_MISC_RLYS,
                           (unsigned short int) 0x0780);
         qtmu->WaituSec(QTMU_RELAY_DELAY);
         qtmu->SetRegister(slot, QTMU_SELF_SEL, (unsigned short int) 0x3);
         qtmu->WaitmSec(10);
         ovi->SetCurrent(oviSlot, QTMU_CHECKER_OVI_CHANNEL,
                         QTMU_CHECKER_DIRECT_OPEN_CIRCUIT_TEST_CURRENT,
                         16.0E-3, -16.0E-3, VI_RANGE_50MA, VI_RANGE_16V);
         // Gate OVI on
         ovi->GateOn(oviSlot, QTMU_CHECKER_OVI_CHANNEL);
         WaitmSec(QTMU_CHECKER_OVI_SET_VOLTAGE_DELAY);

         // Measure the termination voltage
         termination_voltage = 0.0;
         termination_voltage =
             ovi->MeasureVoltage(oviSlot, QTMU_CHECKER_OVI_CHANNEL);

         pass &=
             tester->DLog(QTMU_CHECKER_SELFTEST_HIGHVOLT_TEST_NUMBER +
                          (channel * 10), "SelfTest Circuit",
                          termination_voltage,
                          QTMU_CHECKER_MIN_SELFTEST_HIGHVOLT_CIRCUIT_VOLTAGE,
                          QTMU_CHECKER_MAX_SELFTEST_HIGHVOLT_CIRCUIT_VOLTAGE,
                          U_V, msg, slot, channel);

         if (!pass)
            tester->SetFailed();

         qtmu->SetRegister(slot, QTMU_SELF_SEL, (unsigned short int) 0x0);
         // Gate OVI off
         ovi->GateOff(oviSlot, QTMU_CHECKER_OVI_CHANNEL);
         WaitmSec(QTMU_CHECKER_OVI_RELAY_DELAY);
         qtmu->SetRegister(slot, QTMU_MISC_RLYS,
                           (unsigned short int) 0x0680);
         qtmu->WaituSec(QTMU_RELAY_DELAY);
         qtmu->SetRegister(slot, QTMU_SELF_SEL, (unsigned short int) 0x3);
         qtmu->WaituSec(QTMU_RELAY_DELAY);
         ovi->SetCurrent(oviSlot, QTMU_CHECKER_OVI_CHANNEL,
                         QTMU_CHECKER_DIRECT_OPEN_CIRCUIT_TEST_CURRENT,
                         16.0E-3, -16.0E-3, VI_RANGE_50MA, VI_RANGE_16V);
         // Gate OVI on
         ovi->GateOn(oviSlot, QTMU_CHECKER_OVI_CHANNEL);
         WaitmSec(QTMU_CHECKER_OVI_SET_VOLTAGE_DELAY);

         termination_voltage = 0.0;
         termination_voltage =
             ovi->MeasureVoltage(oviSlot, QTMU_CHECKER_OVI_CHANNEL);

         pass &=
             tester->DLog(QTMU_CHECKER_SELFTEST_HIGHVOLT_TEST_NUMBER +
                          (channel * 10), "SelfTest Circuit",
                          termination_voltage,
                          QTMU_CHECKER_MIN_SELFTEST_LOWVOLT_CIRCUIT_VOLTAGE,
                          QTMU_CHECKER_MAX_SELFTEST_LOWVOLT_CIRCUIT_VOLTAGE,
                          U_V, msg, slot, channel);


//*********************************************
//THIS SECTION IS FOR TROUBLE SHOOTING

         if (!pass) {
            //Set a Breakpoint at -> tester->SetFailed 
            tester->SetFailed();
         }
//*********************************************


         // Gate OVI off
         ovi->GateOff(oviSlot, QTMU_CHECKER_OVI_CHANNEL);
         WaitmSec(QTMU_CHECKER_OVI_RELAY_DELAY);
      }

   }
   StopSelfTestWaveform(slot);
   qtmu->WaituSec(QTMU_RELAY_DELAY);
   // Disconnect OVI from backplane
   ovi->SetRelays(oviSlot, QTMU_CHECKER_OVI_CHANNEL, OVI_RELAY_OPEN,
                  OVI_RELAY_CALIBRATION);
   ovi->ConnectLocalGroundSense(oviSlot, VI_RELAY_OPEN);
   WaitmSec(QTMU_CHECKER_OVI_RELAY_DELAY);
   qtmu->SetRegister(slot, QTMU_SELF_SEL, (unsigned short int) 0x0);

   // Disconnect the QTMU from the backplane
   qtmu->DisconnectCalbusFromBackplane(slot);
   WaitmSec(QTMU_CHECKER_OVI_RELAY_DELAY);

   // log result
   const char *testName = QTMU_CHECKER_SELFTEST_HIGHVOLT_TEST_NAME;
   if (!pass) {
      tester->DLogFailMessage(slot, 0, AUTONUM, testName, "FAILED");
   } else {
      tester->DLogTestMessage(0, "Slot %d - %s", slot, testName);
   }

   return pass ? true : false;
}
