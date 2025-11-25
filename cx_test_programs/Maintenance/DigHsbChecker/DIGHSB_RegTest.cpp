// --------------------------------------------------------------------------------------------------------------------
//  Revision History
//    Date     Author      Description
//   031004   McFarland   New file, adapted from DigHsChecker.
//   092006   Kasiecki    Test different registers, remove relay control registers from test
//   040907   Tam		  Add switch for new version of firmware
// --------------------------------------------------------------------------------------------------------------------
// Objective:  Ensure the functionality of every register on the board, whether its read only or read/write.
// 
// Implementation: This test writes and read-verifies every register in the board, unless writing to the register creates an 
// unsafe hardware condition.  
//
// In the case of read only registers, no write is performed and the readback is compared with an expected value.  A mask 
// is used to designate which bits will have a predictable read value.
//
// In the case of write and read registers, a write is performed followed by a readback and comparison with the written data.  
// A mask designates which bits are to be written and read-verified.
// 
// In the case of write only registers no testing is done.  These registers are tested indirectly by the checker's test suite.
//
// ALTHOUGH THIS CODE RUNS WELL, THE REGLIST TABLE NEEDS TO BE UPDATED WITH AN ACCURATE REGISTER MAP, SOMETHING THAT HAS BEEN
// IMPOSSIBLE TO OBTAIN TO DATE, AND NOT WORTH CONTINUING TO FIGHT OVER WITH TOM UNTIL THINGS SETTLE DOWN.
//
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

struct  REGDEF
{
  UINT    name;             // Label representing the register's address
  UINT    read_mask;        // Mask that designates read bits with a predictable init readback state
  UINT    expect_read;      // Expected init state of bits designated with read_mask
  UINT    rw_mask;          // Mask that designates which bits may be written and read-verified
};

//  15  14  13  12  11  10   9   8   7   6   5   4   3   2   1   0
//   R   R   R   R   R   R   R   R   R   X   X   X   X   X   X   X
//  |              |               |               |

REGDEF  reglist[] = 
{
  // DIGHSB_BD_ID                                       read_mask     expect_read       rw_mask 
  { DIGHSB_TEST                                     ,     0xFFFF,        0x0000,        0xFFFF },

  { DIGHSB_DSP_TEST                                 ,     0xFFFF,        0x0000,        0xFFFF },
  { DIGHSB_MEM_TEST                                 ,     0xFFFF,        0x0000,        0xFFFF },

  { DIGHSB_DSP_TEST       + DIGHSB_DSP_ADR_OFFSET   ,     0xFFFF,        0x0000,        0xFFFF },
  { DIGHSB_MEM_TEST       + DIGHSB_DSP_ADR_OFFSET   ,     0xFFFF,        0x0000,        0xFFFF },

  { 0xFFFF                                          ,     0x0000,        0x0000,        0x0000 },     // Tag the end of the array.

  { DIGHSB_BD_IRQEN                                 ,     0x0000,        0x0000,        0x0000 },
  { DIGHSB_BD_IRQ                                   ,     0x0000,        0x0000,        0x0000 },
  { DIGHSB_BD_BCNT_H                                ,     0x0000,        0x0000,        0x0000 },
  { DIGHSB_BD_BCNT_L                                ,     0x0000,        0x0000,        0x0000 },
  { DIGHSB_CTRL                                     ,     0x0000,        0x0000,        0x0000 },

  { 0xFFFF                                          ,     0x0000,        0x0000,        0x0000 }     // Tag the end of the array.
};

REGDEF  reglistNewFirm[] = 
{
  // DIGHSB_BD_ID                                       read_mask     expect_read       rw_mask 
  { DIGHSB_CPLD_STAT                                ,     0xFFFF,        0x0000,        0x0000 },

  { DIGHSB_DCM_CLKENA                               ,     0xFFFF,        0x0007,        0x0000 },
  { DIGHSB_DCM_STAT                                 ,     0xFFDF,        0x00DF,        0x0000 },// masked off bit5 dut_site_on. On Phx this is not always on

  { 0xFFFF                                          ,     0x0000,        0x0000,        0x0000 },     // Tag the end of the array.
};

//----------------------------------------------------------------------------------------------------
//
// DIGHSB_RegTest -- One function to test all registers.  
//
//  PLEASE NOTE: THIS IS A CONTEXT-SENSITIVE TEST!!!!!!!!!!!!!!!!!  That is, this test is designed to be 
//  run right after the DIGHSB_Init test, particularly in the read test where this test expects to see 
//  initialized states in each bit checked.  More specifically, this test checks that after initialization,
//  each initialized bit should have an expected state when read.
//
//----------------------------------------------------------------------------------------------------
extern "C" TESTAPP_API CCV_STATE DIGHSB_RegTest() 
{   // Test all reigsters, as much as possible.
  UINT            regindex=0;
  UINT            regname,   writemask;
  UINT            thisWrite;

  UINT            expected, received;
  UINT            filtered_read;
  UINT            bit, test_this_bit;
  unsigned short  readdata;
  unsigned short  regcontents;
  int             num_fails = 0;
  char		  buff[128];

  BOOL            testPassed = TRUE;

  UINT            slot = GetSlotNumber();
  if (!g_initialized)
    return CCV_NOT_RUN;

  tester->DLogTestTitle("DIGHSB Register Test");

  int rev = dighsb->ReadInterfaceFpgaRev(slot);
  if (rev == 29)
  {
    tester->DLogTestMessage(1, "  Skipping Register Test: Not supported in FPGA revision 29");
    return CCV_PASSED;
  }

  dighsb->BoardInit(slot);
  WaitWithSlotWrite(20000, slot);

  if (dighsb->ReadInterfaceFpgaRev(slot) <40) //old firmware below 40
  {
	while ( reglist[regindex].name != 0xFFFF )
	{        
		// Load up some temporary variables just for convenience and clarity since they get referenced a number of times.
		regname   = reglist[regindex].name;
		writemask = reglist[regindex].rw_mask;

		// First the read test.  Check the power up init states.
		dighsb->ReadRegister( slot, regname, &regcontents );

		// Take out those bits that are not designated by the mask.
		filtered_read = regcontents & reglist[regindex].read_mask;

		if ( filtered_read != reglist[regindex].expect_read )
		{
			// Fail, but continue testing.
			sprintf (buff, "Register ADDRESS = 0x%.4X Init Read", regname );
			bool testPassed = tester->DLog(DIGHSBCK_AUTONUM, buff, (int)filtered_read,
				(int)reglist[regindex].expect_read, (int)reglist[regindex].expect_read,
				U_HEX16, NULL, slot, 0);
			if (!testPassed) {
				num_fails++;
			}
		}

		// Now for the write test.
		// We will individually test each bit set in rw_mask and ensure that there's no crosstalk.
		// With individual bit treatment, we will be able to report explicitly which bits are giving trouble.

		// regcontents is the reference state for this register.  This read is redundant with the read done above, but this just seems more fresh.
		dighsb->ReadRegister( slot, regname, &regcontents );          // Get the state of the reg, so we can watch each bit change individually.

		// Clear out any bits other than the ones designated by the mask.  This will ensure that we don't set any of the 
		// bits that should be left untouched.  After all, there are some bits that we dare not fiddle with, even though we can read them back.
		regcontents &= writemask;

		// Sequence through each bit, toggling it individually and checking the whole register to ensure that it changes and
		// that no other bits are affected.
		for ( bit = 0; bit < 16; bit++ )
		{
			// Check the mask to see if this is a bit that we should test.
			test_this_bit = writemask & (1 << bit);

			if ( test_this_bit )
			{
				// clear "THIS" bit in the register:
				thisWrite = regcontents&~test_this_bit;
				dighsb->WriteRegister( slot, regname, thisWrite );
				WaitWithSlotWrite(1, slot);

				// let's see what happened:
				dighsb->ReadRegister( slot, regname, &readdata );

				// Is the proper bit cleared, and all the rest the same as before?
				expected = regcontents&~test_this_bit;
				received = readdata&writemask;
				if ( expected != received )
				{
					sprintf (buff,"Register ADDRESS = 0x%.4X RW Bit %d Clear", regname, bit);
					tester->DLog(DIGHSBCK_AUTONUM, buff, (int)received, (int)expected, (int)expected, U_INT, NULL, slot, 0);
					num_fails++;
				}

				// set "THIS" bit in the register:
				thisWrite = regcontents|test_this_bit;
				dighsb->WriteRegister( slot, regname, thisWrite );
				WaitWithSlotWrite(1, slot);

				// let's see what happened:
				dighsb->ReadRegister( slot, regname, &readdata );

				// Is the proper bit set, and all the rest the same as before?
				expected = regcontents|test_this_bit;
				received = readdata&writemask;
				if ( expected != received )
				{
					sprintf (buff, "Register ADDRESS = 0x%.4X RW Bit %d Set", regname, bit);
					tester->DLog(DIGHSBCK_AUTONUM, buff, (int)expected, (int)received, (int)received, U_INT, NULL, slot, 0);
					num_fails++;
				}
			} // if ( test_this_bit )
		} // for ( bit = 0...

		// Restore the register to it's original state:
		dighsb->WriteRegister( slot, regname, regcontents );
		WaitWithSlotWrite(1, slot);

		testPassed &= tester->DLog(DIGHSBCK_AUTONUM, "Fail count", num_fails, 0, 0, U_INT, "", slot, 0);
		if (num_fails > 20) {
			tester->DLogFailMessage(slot,0,DIGHSBCK_AUTONUM, "Too many fails", "Aborting");
			break;
		}

		regindex++;
	} // while (reglist)
  }//endif old firmware

  else //new version of firmware 40 or above  
  {
    while (reglistNewFirm[regindex].name != 0xFFFF)
    {
      // Load up some temporary variables just for convenience and clarity
      regname   = reglistNewFirm[regindex].name;

      // let's see what happened:
      dighsb->ReadRegister( slot, regname, &readdata );
      readdata &= reglistNewFirm[regindex].read_mask;
      sprintf (buff,"Register ADDRESS = 0x%.4X READ", regname);
      testPassed &= tester->DLog(DIGHSBCK_AUTONUM, buff, readdata, reglistNewFirm[regindex].expect_read, reglistNewFirm[regindex].expect_read, U_HEX16, NULL, slot, 0);

      regindex++;
    }
  }
  g_testPassed &= testPassed;
  return testPassed ? CCV_PASSED : CCV_FAILED;
}
