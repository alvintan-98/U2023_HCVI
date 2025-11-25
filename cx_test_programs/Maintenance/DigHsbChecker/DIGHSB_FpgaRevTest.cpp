// --------------------------------------------------------------------------------------------------------------------
//  Revision History
//    Date     Author      Description
//   031004   McFarland   New file, adapted from DigHsChecker.
// --------------------------------------------------------------------------------------------------------------------
// Objective:  Every FPGA in the HSB board has a revision info section that can be read by the CPU.  Ensure that the 
// revision levels programmed into all on-board FPGAs reconcile with expectations.
// 
// Implementation: The digHSB board has one FPGA, consisting of two major sections: Bus Interface (BIF) and Waveform 
// Memory Controller (WFMC).  The revision of the FPGA is read as an unsigned integer and compared with min and max values.
// 
// Also included on the HSB board is a CPLD (Complex Programmable Logic Device).  This device provides much of the general 
// digital logic required.  The revision of the wireware in here is checked as well.
// -------------------------------------------------------------------------
// TestScape test function file.
// ------------------------------------------------------------------------- 

#include "TestExecApi.h"
#include "DigHsbChecker.h"

#ifdef OLD_DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

extern "C" TESTAPP_API CCV_STATE DIGHSB_FpgaRevTest() 
{   // Check the Revision of the FPGA to ensure functionality
  UINT    testPassed = 1;
  UINT    validVersionCheck;

  unsigned short fpgaRev;
  int cpld1Rev;
  int cpld2Rev;

  char    FPGAName[32];
  const char *version;
  int     Revision;
  const char*   FPGATestName = "DIGHSB FPGA Rev Test";

  UINT    slot = GetSlotNumber();
  if (!g_initialized)
    return CCV_NOT_RUN;

  tester->DLogTestTitle(FPGATestName);
  UINT validFpgaVersions[]  = { 0x15, 0x19, 0x19 };
  int  validCpldVersion     = 14;

  // FPGARev (UINT slot, UINT FPGA, char* name, int* rev)

  dighsb->FPGARev ( slot, 0, FPGAName, &Revision );
  dighsb->FPGARev ( slot, 1, FPGAName, &cpld1Rev );
  dighsb->FPGARev ( slot, 2, FPGAName, &cpld2Rev );

  //  dighsb->ReadRegister( slot, 0x8F, &cpld1Rev );
  //  dighsb->ReadRegister( slot, 0xAF, &cpld2Rev );

  StiTestHeadBoard* board = dighsb->GetBoard(slot);
  if(board)
  {
    version = board->GetEEProm().GetBoardVersion();
    fpgaRev = board->GetInterfaceFPGARev();
  }
  else
  {
    tester->DLogFailMessage(slot,0,DIGHSBCK_AUTONUM,
      "DIGHSB FPGA Rev Test", "DIGHSB Board Not Found");
    return CCV_FAILED;
  }

    if( !strcmp(version,"00") )
    {
      validVersionCheck = validFpgaVersions[0];
    }
    else if( !strcmp(version,"01") )
    {
      validVersionCheck = validFpgaVersions[0];
    }
    else if( !strcmp(version,"02") )
    {
      validVersionCheck = validFpgaVersions[1];
    }
    else if( !strcmp(version,"03") )
    {
      validVersionCheck = validFpgaVersions[2];
    }
    else
    {
      tester->DLogFailMessage(slot,0,DIGHSBCK_AUTONUM, "DIGHSB Version Not Supported", version);
	  g_testPassed = false;
	  return CCV_FAILED;
    }

  testPassed &= tester->DLog(DIGHSBCK_AUTONUM, "DIGHSB Firmware", fpgaRev, validVersionCheck, TR_NO_INT, U_INT, NULL, slot, 0);

  testPassed &= tester->DLog(DIGHSBCK_AUTONUM, "CPLD1 Revision", cpld1Rev, 
    validCpldVersion, validCpldVersion, U_INT, NULL, slot, 0);

  testPassed &= tester->DLog(DIGHSBCK_AUTONUM, "CPLD2 Revision", cpld2Rev, 
    validCpldVersion, validCpldVersion, U_INT, NULL, slot, 0);

  g_testPassed &= testPassed;
  return testPassed ? CCV_PASSED : CCV_FAILED;
}


