
// --------------------------------------------------------------------------------------------------------------------
//  Revision History
//    Date     Author      Description
//   101905   McFarland   New file, adapted from DigHsbChecker
//	 050906	  Allegretto  Massive revision of checker.
//   10/25/07 Modified for BL3
// --------------------------------------------------------------------------------------------------------------------
//
// Objective:  Check Step Bus interface functionality. Test communication with ICs.
// 
// Implementation: Five FPGA test registers have been provided for the purpose of testing
//                 communication with the Step Bus. The Register Test checks these registers
//                 with by writing and then reading back one bit at a time. The driver is
//                 used to set a clock frequency and then the DDS registers are read back to check
//                 that the clock was set correctly. The other registers are checked implicitly
//                 by other tests in the checker. -ja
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

struct REGDEF
{
  UINT name;					// Label representing the register's address
  USHORT read_mask;		// Mask that designates read bits with a predictable init readback state
  USHORT expect_read;	// Expected init state of bits designated with read_mask
  USHORT rw_mask;			// Mask that designates which bits may be written and read-verified
};

UINT reglist[] = 
{ 
  AWGHSB_TEST,
  AWGHSB_DSP_TEST,
  AWGHSB_DSP_TEST + AWGHSB_MEM_ADR_OFFSET,
  AWGHSB_MEM_TEST,
  AWGHSB_MEM_TEST + AWGHSB_MEM_ADR_OFFSET,
  0xFFFFFFFF
};

REGDEF reglistNewFirm[] =
{
  // DIGHSB_BD_ID read_mask expect_read rw_mask 

  { 0x000000c0,        0xFFFF, 0x0000, 0x0000 },
  { AWGHSB_DCM_CLKENA, 0xFFFF, 0x0007, 0x0000 },
  { AWGHSB_DCM_STAT,   0xFFDF, 0x00DF, 0x0000 }, // masked off bit5 dut_site_on. On Phx this is not always on.

  // Tag the end of the array.

  { 0xFFFFFFFF,        0x0000, 0x0000, 0x0000 }
};

extern "C" TESTAPP_API CCV_STATE AWGHSB_RegTest() 
{   
  UINT regname;
  UINT regindex;
  USHORT regData;
  UINT bit;
  USHORT testBit;
  unsigned short readdata;
  char buff[128];
  unsigned short exp_bits, rec_bits;
  double ddsN;
  unsigned64 tuningWord; 
  STEPREG rec_ddsReg, exp_ddsReg;
  BOOL testPassed = TRUE;

  UINT ddsRegName[] =
  {
	  AWGHSB_FR_DDS_DATA1,
	  AWGHSB_FR_DDS_DATA2,
	  AWGHSB_FR_DDS_DATA3,
	  AWGHSB_FR_DDS_DATA4
	};

  if (g_initialized == 0)
    return CCV_NOT_RUN;

  tester->DLogTestTitle("awghsb: Register Test.");

  if (awghsb -> ReadInterfaceFpgaRev(g_slot) == 27)
  {
    tester->DLog(0, "Register Test not applicable", 0,0,0,U_INT, "FPGA version = 27",g_slot,0);
    tester->DLogTestMessage(1, "  Skipping Register Test");
    return CCV_PASSED;
  }

  regindex = 0;

  if (awghsb -> ReadInterfaceFpgaRev(g_slot) <= 40)	// old firmware, equal to or less than 40
  {
    while (reglist[regindex] != 0xFFFFFFFF)
    {        
      regData = 0x0000;
      awghsb -> WriteRegister(g_slot, reglist[regindex], regData);
      WaitWithSlotWrite(1, g_slot);
      awghsb -> ReadRegister(g_slot, reglist[regindex], &readdata);
      sprintf(buff, "Register address = 0x%x", reglist[regindex]);
      testPassed &= tester -> DLog(AWGHSBCK_AUTONUM, buff, readdata, regData,
                                    regData, U_HEX16, "", g_slot, 0);

      for (bit = 0; bit < 16; bit++)
      {
        testBit = (1 << bit);
        awghsb -> WriteRegister(g_slot, reglist[regindex], testBit);
        WaitWithSlotWrite(1, g_slot);
        awghsb -> ReadRegister(g_slot, reglist[regindex], &readdata);
        sprintf(buff, "Register address = 0x%x", reglist[regindex]);
  	    testPassed &= tester -> DLog(AWGHSBCK_AUTONUM, buff, readdata, testBit,
                                      testBit, U_HEX16, "", g_slot, 0);
      } 

      awghsb -> WriteRegister(g_slot, reglist[regindex], 0);
      WaitWithSlotWrite(1, g_slot);
      regindex++;
    }

    awghsb -> SetClock(g_slot, AWGHSB_CLKSEL_DDS, 80000000.0);

    //calculate expected clock divider bits

    exp_bits = (5 | (7 << 3));
    awghsb -> ReadRegister(g_slot, AWGHSB_CLK_DIV, &rec_bits);    
    sprintf(buff, "Sample clock divider register read");
    testPassed &= tester -> DLog(AWGHSBCK_AUTONUM, buff, rec_bits, exp_bits,
                                  exp_bits, U_HEX16, "", g_slot, 0);

    //calculate expected dds frequency
 
    ddsN = ((80000000.0 * 4 / 16) * 1048576) + 0.5;  //same conversion as applied by driver
    tuningWord = (unsigned64) ddsN;

    for (int i = 0; i < 4; i++)
    {
	    exp_ddsReg = (STEPREG) ((tuningWord >> (i * 16)) & 0xffff);
	    awghsb -> ReadRegister(g_slot, ddsRegName[i], &rec_ddsReg);
      sprintf(buff,"DDS register %d read", (i + 1));
	    testPassed &= tester -> DLog(AUTONUM, buff, rec_ddsReg, exp_ddsReg,
                                    exp_ddsReg, U_HEX16, "", g_slot, 0);
    }
  }

  else	// new version of firmware 41 or above
  {
    while (reglistNewFirm[regindex].name != 0xFFFFFFFF)
    {
      regname = reglistNewFirm[regindex].name;
      awghsb -> ReadRegister(g_slot, regname, &readdata);
      readdata &= reglistNewFirm[regindex].read_mask;
      sprintf(buff, "Register address = 0x%x", regname);
      testPassed &= tester -> DLog(AWGHSBCK_AUTONUM, buff, readdata, reglistNewFirm[regindex].expect_read,
                                    reglistNewFirm[regindex].expect_read, U_HEX16, "", g_slot, 0);
      regindex++;
    }
  }

  g_testPassed &= testPassed;
  return testPassed ? CCV_PASSED : CCV_FAILED;
}
