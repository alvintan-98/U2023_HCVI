
// --------------------------------------------------------------------------------------------------------------------
//  Revision History
//    Date     Author      Description
//  031004   McFarland   New file, adapted from DigHsChecker.
//  10/19/07 D. Tourigny Modified for BL3
// --------------------------------------------------------------------------------------------------------------------
// Objective:  Every FPGA in the HSB board has a revision info section that can be read by the CPU.
//             Ensure that the revision levels programmed into all on-board FPGAs reconcile with expectations.
// 
// Implementation: The AWGHSB board has one FPGA, consisting of two major sections: Bus Interface (BIF) and Waveform 
//                 Memory Controller (WFMC).  The revision of the FPGA is read as an unsigned integer and compared
//                 with min and max values.
// 
// Also included on the HSB board is a CPLD (Complex Programmable Logic Device).  This device provides much of the
// general digital logic required.  The revision of the wireware in here is checked as well.
//
// -------------------------------------------------------------------------
// TestScape test function file.
// ------------------------------------------------------------------------- 

#include "TestExecApi.h"
#include "AwgHsbChecker.h"

#ifdef OLD_DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

extern "C" TESTAPP_API CCV_STATE AWGHSB_FpgaRevTest() 
{
  char FPGA_Name[80];
  int fpgaRev, cpld1Rev, cpld2Rev;
  const char *boardVersion;
  int index;
  int fpga_lower_version;
  const char *board_number_string;
  bool testPassed = true;
  StiFlashHeader hsbHeader;  // 3/19/08 Chuck Brooks SPR 118851 add support for SWG.

  struct board_fpga
  {
    const char *board_number;
    int fpga_number;
  };
   
  struct board_fpga bf[] =
  {
    { "00",  25 },
    { "01",  25 },
    { "02",  25 },
    { "03",  41 },
    { "END", 41 }
  };


if (g_initialized == 0)
    return CCV_NOT_RUN;

  tester->DLogTestTitle("awghsb: FPGA Revision Test.");

  awghsb -> FPGARev(g_slot, 0, FPGA_Name, &fpgaRev);
  awghsb -> FPGARev(g_slot, 1, FPGA_Name, &cpld1Rev);
  awghsb -> FPGARev(g_slot, 2, FPGA_Name, &cpld2Rev);

  boardVersion = g_board->GetEEProm().GetBoardVersion();

  // board version

  // 3/19/08 Chuck Brooks SPR 118851 Modify the bf array if the instrument is an SWG.
  awghsb -> ReadEEPromHeader(g_slot, hsbHeader);
  const char *partNum = hsbHeader.GetPartNumber();
  if (!strcmp(partNum, "974-1157"))
  {
	  bf[0].board_number = "00";
	  bf[0].fpga_number = 41;
	  bf[1].board_number = "END";
	  bf[1].fpga_number = 41;
  }

  // 3/20/08 Chuck Brooks SPR 118851 Note, this code checks the compatibility between the board rev and the fpga rev.
  //  New board revs not explicitly described in the bf array will be checked to the requirement of the highest board rev described.
  index = 0;
  do 
  {
	board_number_string = bf[index].board_number;
	fpga_lower_version = bf[index].fpga_number;
    if (strcmp(boardVersion, bf[index].board_number) == 0)
    {
      break;
    }
    index++;
  } while (strcmp(board_number_string, "END") != 0); //End loop when board_number_string is "END"

  // fpga version
  testPassed &= tester -> DLog(AWGHSBCK_AUTONUM, "FPGA version", fpgaRev,
                                fpga_lower_version, 99, U_INT, "", g_slot, 0);

  // cpld versions
  testPassed &= tester -> DLog(AWGHSBCK_AUTONUM, "CPLD1 version", cpld1Rev, 13, 13, U_HEX16, "", g_slot, 0);
  testPassed &= tester -> DLog(AWGHSBCK_AUTONUM, "CPLD2 version", cpld2Rev, 13, 13, U_HEX16, "", g_slot, 0);

  g_testPassed &= testPassed;
  return testPassed ? CCV_PASSED : CCV_FAILED;
}
