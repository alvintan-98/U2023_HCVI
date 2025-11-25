//******************************************************************************
//
//  Module : QTMP_Tests.cxx
//  Purpose: Source file for QTMP_Tests
//
// History
//   13 May 2011 vkurkchi            SPR 135014
//                                   test_method to testscape conversion.
//   11 Apr 2011 Armen Khachatryan   SPR 133560
//                                   Converted from DiagCriteria to tester->DLog().
//*****************************************************************************


// IMPORT LIBRARIES ************************************************************
#include <sys/utsname.h>               // for uname
#include "QtmuCk.h"
#include "myassert.h"
#include "mtp_endian.hxx"      // for SWAP_2_SHORTS


enum QTMPTests_testID {
   TEST_ID_SLOW_READ         =     0,
   TEST_ID_BURST_READ        = 10000,
   TEST_ID_LOW_READ          = 20000,
   TEST_ID_XTIME             = 30000,
   TEST_ID_SKIP              = 40000
};


// TODO:  test 16 Mbyte.
//#define FXTMU_MEM_SIZE   (1024 * 1024 * 16)     // 32 bit registers. 16777216, 16 MBytes
// Just test 16 Kbyte until we get this test working.   BJW, 2007-11-12
// 32 bit registers. 16777216, 16 MBytes
unsigned int FXTMU_MEM_SIZE   = (1024 * 256);
unsigned int FXTMU_BURST_SIZE = (FXTMU_MEM_SIZE * 1);     // 16 bit registers.
static BOOL burstPassed;
//#define RAMP_SIZE 1024 * 64

// File-global variables that contain copies of TestTool parameters.
static bool g_enable_regular_read     = true;
static bool g_enable_burst_read       = true;
static bool g_enable_unique_data_test = true;
static bool g_enable_toggle_pattern   = true;
static bool g_enable_tmuA_test        = true;
static bool g_enable_tmuB_test        = true;
static int g_FPGA_rev                 = 0;

// Test variables that contain values from xml file.
static bool                             Enable_Burst_Read_Test = true;
static bool                             Enable_Auto_Retrigger_Test = true;
static bool                             Enable_Event_Skip_Test = true;
static int                              Burst_Read_Depth = 1638;
static bool                             Enable_Streaming_TED_Test = true;
static bool                             Enable_Frequency_Muxed_Mode_Test = true;
static bool                             Enable_Regular_Read = true;
static bool                             Enable_Burst_Read = true;
static bool                             Enable_Unique_Data_Test = true;
static bool                             Enable_Toggle_Test = true;
static bool                             Enable_TMUA_Test = true;
static bool                             Enable_TMUB_Test = true;
static int                              FPGA_rev = 114;

// Test variables initialization
void loadQtmpTestsParams(){
    if(tester->GParmExists("Enable_Burst_Read_Test"))
        Enable_Burst_Read_Test = tester->GetGParmBool("Enable_Burst_Read_Test");

    if(tester->GParmExists("Enable_Auto_Retrigger_Test"))
        Enable_Auto_Retrigger_Test = tester->GetGParmBool("Enable_Auto_Retrigger_Test");

    if(tester->GParmExists("Enable_Event_Skip_Test"))
        Enable_Event_Skip_Test = tester->GetGParmBool("Enable_Event_Skip_Test");

    if(tester->GParmExists("Burst_Read_Depth"))
        Burst_Read_Depth = tester->GetGParmInt("Burst_Read_Depth");

    if(tester->GParmExists("Enable_Streaming_TED_Test"))
        Enable_Streaming_TED_Test = tester->GetGParmBool("Enable_Streaming_TED_Test");

    if(tester->GParmExists("Enable_Frequency_Muxed_Mode_Test"))
        Enable_Frequency_Muxed_Mode_Test = tester->GetGParmBool("Enable_Frequency_Muxed_Mode_Test");

    if(tester->GParmExists("Enable_Regular_Read"))
        Enable_Regular_Read = tester->GetGParmBool("Enable_Regular_Read");

    if(tester->GParmExists("Enable_Burst_Read"))
        Enable_Burst_Read = tester->GetGParmBool("Enable_Burst_Read");

    if(tester->GParmExists("Enable_Unique_Data_Test"))
        Enable_Unique_Data_Test = tester->GetGParmBool("Enable_Unique_Data_Test");

    if(tester->GParmExists("Enable_Toggle_Test"))
        Enable_Toggle_Test = tester->GetGParmBool("Enable_Toggle_Test");

    if(tester->GParmExists("Enable_TMUA_Test"))
        Enable_TMUA_Test = tester->GetGParmBool("Enable_TMUA_Test");

    if(tester->GParmExists("Enable_TMUB_Test"))
        Enable_TMUB_Test = tester->GetGParmBool("Enable_TMUB_Test");

    if(tester->GParmExists("FPGA_rev"))
        FPGA_rev = tester->GetGParmInt("FPGA_rev");

    g_enable_regular_read     = Enable_Regular_Read;
    g_enable_burst_read       = Enable_Burst_Read;
    g_enable_unique_data_test = Enable_Unique_Data_Test;
    g_enable_toggle_pattern   = Enable_Toggle_Test;
    g_enable_tmuA_test        = Enable_TMUA_Test;
    g_enable_tmuB_test        = Enable_TMUB_Test;
    g_FPGA_rev                = FPGA_rev;
}

//------------------------------------------------------------------------------
CCV_STATE QtmpTests(unsigned int Slot){
  bool overall_result = true;
  char msg[512];

  // Reading Parameters
  loadQtmpTestsParams();

  // Depth of memory test specified as test tool parameter, in words.
  FXTMU_MEM_SIZE = Burst_Read_Depth ;
  FXTMU_BURST_SIZE = (FXTMU_MEM_SIZE * 1);     // 16 bit registers.
  burstPassed = TRUE;
  // Convert other test tool parameters to file global scope.

  TESTHEAD_SLOT_TYPE this_type = StiIDriver::GetBoardType(Slot);
  tester->DLogTestTitle("qtmu_ck: QTMP Tests");
  if (this_type != TH_SLOT_QTMU)
  {
    snprintf(msg, sizeof(msg), "Slot %d is not a Qtmu", Slot);
    tester->DLog(0, msg, this_type, TH_SLOT_QTMU, TH_SLOT_QTMU, U_INT, "", Slot, TR_NO_INT);
    //This Dlog will fail allways, but it is more informative then DLogFailMessage. It
    //prints this_type and TH_SLOT_QTMU values also.
//    return CCV_ABORTED;
  }
  else
  { // Slot is QTMU
    if (QtmuGoodForBurst (Slot) || (EVt_CONNECTED_TO_TESTER == false)) {

    if (Enable_Burst_Read_Test && (!RESET_PUSHED))
      overall_result &= Qtmuck_BurstReadTest(Slot);

    if (Enable_Auto_Retrigger_Test && (!RESET_PUSHED))
      overall_result &= Qtmuck_AutoRetriggerTest(Slot);

    if (Enable_Event_Skip_Test && (!RESET_PUSHED))
      overall_result &= Qtmuck_EventSkipTest(Slot);

	// SPR 119846:  these 2 tests moved here, because they test QTMP-only
	// features.  Were previously in QTMU_Measurement_Tests.cxx
    if (Enable_Streaming_TED_Test && (!RESET_PUSHED))
      overall_result &= Qtmuck_StreamingTEDTest(Slot);

    if (Enable_Frequency_Muxed_Mode_Test && (!RESET_PUSHED))
      overall_result &= Qtmuck_FrequencyMuxedModeTest(Slot);

    }  // if QtmuGoodForBurst
    else {
      // If the current slot is a QTMU (i.e. not a QTMP), then print a
      // 'skipped' message and dlog a pass, so the slot does not show up as
      // 'untested' in the datalog summary.
      tester->DLogTestMessage(0, "  Skipping QTMP-specific Tests for QTMU in Slot %d ",
         Slot);
      tester->DLog(TEST_ID_SKIP, "QTMP Tests", 0, 0, 0, U_INT, "", Slot, TR_NO_INT);
    }
  } // end Slot is QTMU

  if (RESET_PUSHED) {
     return CCV_NOT_RUN;
  }
  else {
     return overall_result ? CCV_PASSED : CCV_FAILED;
  }

}


#define HOAI  1
#if defined(HOAI)

// TODO:  These constants s/b shared with QTMU_BoardLevel_Tests.cxx
const unsigned int tmu_tumemaddr_offset[QTMU_RIDER_CARDS_PER_BOARD] =
  { TMUA_TUMEMADDR, TMUB_TUMEMADDR };

const unsigned int tmu_tumemdat_offset[QTMU_RIDER_CARDS_PER_BOARD][4] =
  { {TMUA_TUMEMDAT0, TMUA_TUMEMDAT1, TMUA_TUMEMDAT2, TMUA_TUMEMDAT3},
    {TMUB_TUMEMDAT0, TMUB_TUMEMDAT1, TMUB_TUMEMDAT2, TMUB_TUMEMDAT3} };

// selects which type of memory test pattern to use.
enum pattern_e {ALGORITHMIC, ARBITRARY, GWPATTERN};
static pattern_e   g_pattern_select = ALGORITHMIC;

static unsigned int GetDataWordGW(unsigned int addr);
static unsigned int MakeDataWordAlgorithmic(unsigned int sixteenBitCount);

// Array of pointers to the available functions for creating the memory test
// patterns.
typedef unsigned int(*patternFunctionPtr)(unsigned int) ;
static patternFunctionPtr patternFunction[3] = {
   MakeDataWordAlgorithmic,
   0,   // no function defined
   GetDataWordGW };


static BOOL
ValidateDataHead (UINT slot, int tmu, STEPREG * blockData,
      STEPREG startValue, int length)
{
   bool         pass = true;        // pass / fail for a single word read
   bool         passblock = true;   // pass / fail for the entire block
   unsigned int target;
   unsigned int actual;
   char         comment[256];
   //int          failcount = 0;
   int          passcount = 0;

   // One memory word is the same as any other, as far as pass/fail
   // statistics are concerned, so use the same test ID for all.
    unsigned int indx = 0;
   for (int i = 0; i < length; i += 2)
   {
      target = patternFunction[g_pattern_select] ((indx++));

      if ((EVt_CONNECTED_TO_TESTER == false)) {
         // simulation
         actual = target;
      }
      else {
         actual = (blockData[i]) | (blockData[i+1] << 16);
      }

      passblock &= (actual == (STEPREG) target);
      if (passblock == true) {
         passcount ++;
      }
      // Log all fails (subject to the opvar limit), but stop logging passes
      // after we reach a certain theshold.  We don't want to slow things down
      // by logging 16 million passing register values.  The limit resets on
      // each call to ValidateDataHead.
      // Also:  changing the comment text without changing the test ID is a
      // no-no if logging to STDF.  We are using DiagCriteriaInt here, which
      // does not log to STDF, so it should be okay.
      if ((pass == false) || (passcount < 1024))
      {
         snprintf(comment, sizeof(comment), "block word %d", i);
         pass &= tester->DLog(TEST_ID_BURST_READ, comment, static_cast<int>(actual), 
                              static_cast<int>(target),
                              static_cast<int>(target),
                              U_HEX32, "", slot, (tmu*2)+1 /*channel*/);
         // DLog overloaded with int and double params. actual and trigger are unsigned int.
         // To avoid ambiguous function call error static_cast<int> is used.
      }

      if (RESET_PUSHED) {
         return FALSE;
      }
   }

  return passblock;
}

/*static BOOL
ValidateDataTail (UINT slot, int tmu, STEPREG * blockData,
      STEPREG startValue, int start)
{
   BOOL pass = TRUE;
   unsigned int target;
   char         comment[256];
   unsigned int actual;
   int length = MAX_BURST_SAMPLES - start;


   unsigned int indx = 0;
   for (int i = 0; i < length; i += 2) {
      target = patternFunction[g_pattern_select] ((indx++));

      if ((EVt_CONNECTED_TO_TESTER == false)) {
         // simulation
         actual = target;
      }
      else {
         actual = (blockData[i]) | (blockData[i+1] << 16);
      }

      pass &= (blockData[i] == (STEPREG) target);
      // One memory word is the same as any other, as far as pass/fail
      // statistics are concerned, so use the same test ID for all.
      snprintf(comment, sizeof(comment), "block word %d", i);
      pass &= tester->DLog(TEST_ID_BURST_READ, comment, blockData[i], 
                           target, target, U_HEX32, "", slot, (tmu*2)+1);

      if (RESET_PUSHED) {
         return FALSE;
      }

   }

   return pass;
}*/

static bool GW_data_initialized = false;
const unsigned int tumemsz = 65536;
static unsigned int tumem[tumemsz];

// Algorithmic pattern generation using George W's 17K word pattern sequence.
void generate_GW_data ()
{
   unsigned int a = 0xffff;
   unsigned int b = ~a & 0xffff;
   unsigned int c = 0;
   unsigned int data = 0;
   unsigned int e = 0x1;
   unsigned int step = 1;
   const unsigned int memsz = 255;
   char memName[memsz+1];

   // TMP capture memory is arranged as follows, from the CPU perspective:
   //    Addr      Contents
   //    ----      --------
   //       0      st0[0]
   //       1      td0[0]
   //       2      st0[1]
   //       3      td0[1]
   // etc., where "st0" is the array of digital counter values (LSB = 250
   // nsec), td0 is the array of TDC time values (LSB = 87 psec).


   unsigned int tumemaddr = 0;
   for (unsigned int idx2 = 0; idx2 < 17; idx2++)
   {
	  if (RESET_PUSHED)  {
		  break;
	  }
       b = ~a & 0xffff;
       for (unsigned int idx = 0; idx < 8; idx += step)
       {
          for (unsigned int idx1 = 0; idx1 < 16; idx1 += step)
          {
             data = (b << 16) + a;
             strncpy(memName, "td0_only", memsz);
             //printf("address = 0x%08x, data = 0x%08x, %s\n", c, data, memName);
             tumem[tumemaddr++] = data;
             c = c + 1;
          }  // for idx1
          for (unsigned int idx1 = 0; idx1 < 16; idx1 += step)
          {
             data = (a << 16) + b;
             //printf("address = 0x%08x, data = 0x%08x, %s\n", c, data, memName);
             tumem[tumemaddr++] = data;
             c = c + 1;
          }  // for idx1
       }  // for idx
       for (unsigned int idx = 0; idx < 8; idx += step)
       {
          for (unsigned int idx1 = 0; idx1 < 16; idx1 += step)
          {
             data = (b << 16) + a;
             strncpy(memName, "st0_only", memsz);
             //printf("address = 0x%08x, data = 0x%08x, %s\n", c, data, memName);
             tumem[tumemaddr++] = data;
             c = c + 1;
          }  // for idx1
          for (unsigned int idx1 = 0; idx1 < 16; idx1 += step)
          {
             data = (a << 16) + b;
             //printf("address = 0x%08x, data = 0x%08x, %s\n", c, data, memName);
             tumem[tumemaddr++] = data;
             c = c + 1;
          }  // for idx1
       }  // for idx
       for (unsigned int idx = 0; idx < 8; idx += step)
       {
          for (unsigned int idx1 = 0; idx1 < 8; idx1 += step)
          {
             data = (b << 16) + a;
             strncpy(memName, "td0", memsz);
             //printf("address = 0x%08x, data = 0x%08x, %s\n", c, data, memName);
             tumem[tumemaddr++] = data;
             c = c + 1;
             data = (a << 16) + b;
             strncpy(memName, "st0", memsz);
             //printf("address = 0x%08x, data = 0x%08x, %s\n", c, data, memName);
             tumem[tumemaddr++] = data;
             c = c + 1;
          }  // for idx1
          for (unsigned int idx1 = 0; idx1 < 8; idx1 += step)
          {
             data = (a << 16) + b;
             strncpy(memName, "td0", memsz);
             //printf("address = 0x%08x, data = 0x%08x, %s\n", c, data, memName);
             tumem[tumemaddr++] = data;
             c = c + 1;
             data = (b << 16) + a;
             strncpy(memName, "st0", memsz);
             //printf("address = 0x%08x, data = 0x%08x, %s\n", c, data, memName);
             tumem[tumemaddr++] = data;
             c = c + 1;
          }  // for idx1
       }  // for idx
       for (unsigned int idx = 0; idx < 8; idx += step)
       {
          for (unsigned int idx1 = 0; idx1 < 8; idx1 += step)
          {
             data = (a << 16) + a;
             strncpy(memName, "td0_dbl", memsz);
             //printf("address = 0x%08x, data = 0x%08x, %s\n", c, data, memName);
             tumem[tumemaddr++] = data;
             c = c + 1;
             data = (b << 16) + b;
             strncpy(memName, "st0_dbl", memsz);
             //printf("address = 0x%08x, data = 0x%08x, %s\n", c, data, memName);
             tumem[tumemaddr++] = data;
             c = c + 1;
          }  // for idx1
          for (unsigned int idx1 = 0; idx1 < 8; idx1 += step)
          {
             data = (b << 16) + b;
             strncpy(memName, "st0_dbl", memsz);
             //printf("address = 0x%08x, data = 0x%08x, %s\n", c, data, memName);
             tumem[tumemaddr++] = data;
             c = c + 1;
             data = (a << 16) + a;
             strncpy(memName, "td0_dbl", memsz);
             //printf("address = 0x%08x, data = 0x%08x, %s\n", c, data, memName);
             tumem[tumemaddr++] = data;
             c = c + 1;
          }  // for idx1
       }  // for idx
       a = (0xffff ^ e) & 0xffff;
       e = (e << 1) ;
   }  // for idx2

   GW_data_initialized = true;
   //printf("generated %d words of tumem pattern array\n", tumemaddr);

}

static unsigned int
GetDataWordGW (unsigned int addr)
{
   // One-time init of the data pattern.
   if (! GW_data_initialized) {
      generate_GW_data ();
   }

   unsigned int data;
   addr = addr % tumemsz;
   data = tumem[addr];

   // Must swap the data if running Solaris, due to big / little-endian
   // differences.  The driver handles swapping on readback, but we are using
   // low-level writes to load DRAM, so we must handle it ourselves.
   struct utsname uts;
   if ((uname(&uts) >= 0) && (strcmp(uts.sysname, "SunOS") == 0))
   {
      SWAP_2_SHORTS(data);
   }

   return( data );
}


static UINT
MakeDataWordAlgorithmic (UINT sixteenBitCount)
{
  sixteenBitCount *= 2;
  sixteenBitCount &= 0x0000FFFF;
  UINT thirtyTwoBitCounts =
    (0x00010000 * (sixteenBitCount + 1)) + (sixteenBitCount);

    struct utsname uts;
    if ((uname(&uts) >= 0) && (strcmp(uts.sysname, "SunOS") == 0))
    {
	   SWAP_2_SHORTS(thirtyTwoBitCounts);
    }

  return thirtyTwoBitCounts;
}


static void
LoadMemory (UINT slot, unsigned int tmu)
{
  reg_tmu_tumemaddr tumemaddr;
  reg_tmu_tumemdat tumemdat;
  char comment[128];
  unsigned int data;
  unsigned int target = 0;
  //unsigned int word = 0;
  const unsigned int MEM_WIDTH = 4;


  for (unsigned int i = 0; i < FXTMU_MEM_SIZE; i += 4)
    {
      UINT addr;
      addr = i;

	   for (unsigned int word = 0; word < MEM_WIDTH; word++) {
         data = patternFunction[g_pattern_select] ((i) + (word));
         qtmu->SetRegister (slot, tmu_tumemdat_offset[tmu][word], data);
      }

      tumemaddr.field.WP1 = 1;
      tumemaddr.field.cmd = TMU_MEMADDR_WRITE;
      tumemaddr.field.WP3 = 1;
      tumemaddr.field.addr = addr >> 2;
      qtmu->SetRegister (slot, tmu_tumemaddr_offset[tmu], tumemaddr.contents);
    }

	qtmu->WaitWithSlotWrite(1000 * 1, slot);

   if (g_enable_regular_read)
   {
      tester->DLogTestMessage(0, "Readback via ordinary read");
      // Loop to read back memory data from 4 different locations.
      for (unsigned int addr_index = 0; addr_index < FXTMU_MEM_SIZE; addr_index += 4) {

         // Program the Extern mem addr reg to read from the specified EM addr.
         tumemaddr.field.WP1 = 1;
         tumemaddr.field.cmd = TMU_MEMADDR_READ;
         tumemaddr.field.WP3 = 1;
         tumemaddr.field.addr = addr_index >> 2;
         qtmu->SetRegister (slot, tmu_tumemaddr_offset[tmu], tumemaddr.contents);

         // External Memory is 128 bits wide.  Loop over 4 different words at
         // each address.  Read back selected words in external memory by
         // conventional (non-burst) means, to verify the data were written
         // correctly.
         for (unsigned int word = 0; word < MEM_WIDTH; word++) {

            snprintf (comment, sizeof(comment), "addr = 0x%08x word = %d", addr_index, word);
            qtmu->ReadRegister (slot, tmu_tumemdat_offset[tmu][word], &tumemdat.contents);
            target = patternFunction[g_pattern_select] ((addr_index) + (word));
            // simulation
            if ((EVt_CONNECTED_TO_TESTER == false)) {
               tumemdat.field.dat = target;
            }

            // One memory word is the same as any other, as far as pass/fail
            // statistics are concerned, so use the same test ID for all.
            bool wordPassed = tester->DLog(TEST_ID_SLOW_READ, comment, static_cast<int>(tumemdat.field.dat), 
                                           static_cast<int>(target),
                                           static_cast<int>(target),
                                           U_HEX32, "", slot, (tmu*2)+1 /*channel*/);
            // DLog overloaded with int and double params. umemdat.field.dat and target are unsigned int.
            // To avoid ambiguous function call error static_cast<int> is used.
            burstPassed &= wordPassed;

         }   // for word
      }   // for addr
   }   // if (g_enable_regular_read)

}   // end LoadMemory()


static void
ReadFxTmuSize (UINT slot, unsigned int tmu, STEPREG * blockData, int length)
{
  StiDeviceTestObject   StiObj;

  //char comment[64];
  // Needed for old CPU's that can't keep up with memset !?
  StiIDriver::Wait (0.3);                   //Clear Memory... Memset()
  StiObj.GetXTime ();

  // ReadData expects 0 <= tmu <= 3, because the capture memory is shared
  // between two channels on each rider card.  The "tmu" arg passed in to
  // ReadFxTmuSize is 0 or 1 (representing which rider card).  So, we will
  // re-map the rider card number to a TMU channel number here.  This does
  // imply that we are only testing two out of four channels, but there are
  // only two capture memories, so it's okay.
  // Multiply 'length' by 2, because we loaded memory in counts of 32-bit
  // words, but burst read goes by counts of 16-bit words.
  qtmu->ReadData (slot, (tmu*2), length*2, (ULONG *) blockData, true);
  // GetXTime supposedly returns the time value in seconds.
  double x = StiObj.GetXTime ();
  ValidateDataHead (slot, tmu, blockData, 0x0000000, length*2);


   tester->DLogTestMessage(0, "XTime total = %g sec", x);

   // I actually want nanoseconds, since we're using the integer datalogger.
   // 10 million nS = 10 mS
   burstPassed &=
   tester->DLog(TEST_ID_XTIME, "XTime per point (nsec)", static_cast<int>((x / (length))*1000000000), 
                0, 10000000, U_ns, "", slot, (tmu*2)+1 /*channel*/);

}

static int
BurstRead (UINT slot, unsigned int tmu, int maxBurstSize)
{                               // Hss Burst Transfer
  int i;
  // TODO:  remove the "*4", after the crash problem has been resolved.
  STEPREG *blockData = new STEPREG[(FXTMU_BURST_SIZE*4) + 2];

#if 0
  if (maxBurstSize < 1 || maxBurstSize > FXTMU_BURST_SIZE)
    maxBurstSize = FXTMU_BURST_SIZE;

  int burstStep = maxBurstSize / 8;
#endif

  // Loop once, just so we can break on RESET_PUSHED.
  for (i = 0; i <1;  i++)
    {
      // Clear the buffer before executing the burst read.
      memset (blockData, 0, FXTMU_BURST_SIZE * 4 * sizeof (STEPREG));
      {
        tester->DLogTestMessage(0, "Reaback via Burst Read from tmu %d", tmu);
        ReadFxTmuSize (slot, tmu, blockData, FXTMU_BURST_SIZE);
      }
      if (RESET_PUSHED) {
         break;
      }
    }  // for i

  delete [] blockData;
  return 0;
}

// Address definitions for TMUA0, TMUA1
const unsigned int TMUA_CAPADDR_H = 0x0DF;
const unsigned int TMUA_CAPADDR_L = 0x0DE;
const unsigned int TMUA_TUCAPDATA = 0x0E0;         
// Address definitions for TMUB0, TMUB1
const unsigned int TMUB_CAPADDR_H = 0x1DF;
const unsigned int TMUB_CAPADDR_L = 0x1DE;
const unsigned int TMUB_TUCAPDATA = 0x1E0;         

static void
BurstExamON (UINT slot)
{
  unsigned int debug_mode = 0xC1000000;
  qtmu->WriteRegister (slot, QTMU_HIHALF, (debug_mode >> 16));
  qtmu->WriteRegister (slot, 0x0DF, (debug_mode & 0xFFFF));

  // This is misleading.  The next 2 lines should be swapped!  The only reason it
  // works is because HIHALF already has the correct value from the previous
  // huge bus transaction (above).   BJW, 2007-11-13
  qtmu->WriteRegister (slot, 0x1DF, (debug_mode & 0xFFFF));
  qtmu->WriteRegister (slot, QTMU_HIHALF, (0x0));
}

static void
BurstExamOF (UINT slot)
{
  unsigned int no_debug_mode = 0x81000000;
  qtmu->WriteRegister (slot, QTMU_HIHALF, (no_debug_mode >> 16));
  qtmu->WriteRegister (slot, 0x0DF, (no_debug_mode & 0xFFFF));
  qtmu->WriteRegister (slot, 0x1DF, (no_debug_mode & 0xFFFF));
  qtmu->WriteRegister (slot, QTMU_HIHALF, (0x0));
}

static void
SkipEventWaveForm(UINT slot, unsigned int numWavPer,
                  unsigned int numwavPWD, unsigned int PwdNum)
{
   qtmu->WriteRegister(slot, QTMU_MISC_RLYS, 0x4C0);    //high current
   qtmu->WriteRegister(slot, QTMU_WAV_PER, numWavPer);
   qtmu->WriteRegister(slot, QTMU_WAV_PWD, numwavPWD);
   qtmu->WriteRegister(slot, QTMU_PUL_NUM, PwdNum);
   qtmu->WriteRegister(slot, QTMU_SELF_SEL, 0x1);       //self generate
	qtmu->WaitWithSlotWrite(1000 * 150, slot);
   qtmu->WriteRegister(slot, QTMU_WAV_MOD, 0x0);        //limited pulse
   qtmu->WriteRegister(slot, QTMU_WAV_MOD, 0x1);        //limited pulse   
}

/*static void
startContinuousWaveForm(UINT slot, unsigned int numWavPer,
                  unsigned int numwavPWD)
{
   qtmu->WriteRegister(slot, QTMU_WAV_MOD, 0x2);       //Free run mode
   // Low-voltage, low-current self-test output
   qtmu->WriteRegister(slot, QTMU_MISC_RLYS, 0x680);    //low-voltage 
   qtmu->WriteRegister(slot, QTMU_WAV_PER, numWavPer);
   qtmu->WriteRegister(slot, QTMU_WAV_PWD, numwavPWD);
   qtmu->WriteRegister(slot, QTMU_SELF_SEL, 0x1);       //self generate
	qtmu->WaitWithSlotWrite(1000 * 5, slot);
}*/



CCV_STATE
QtmuBurstMemoryTest (UINT slot)
{
  //BOOL success = TRUE;
  CCV_STATE g_testPassed = CCV_PASSED;
  int length = MAX_BURST_SAMPLES - 0;
  int tmu;
  char comment[64];
  snprintf (comment, sizeof(comment), "%d samples", length);
  char msg[512];
  //bool debug = FALSE;
  //bool option = TRUE;
  //bool option_loop = FALSE;
  //bool tmu_present[2];

#if 0

  tmu_present[0] = true;
  tmu_present[1] = true;
#endif

  if (QtmuGoodForBurst (slot) || (EVt_CONNECTED_TO_TESTER == false))
    {
      for (unsigned int test = ALGORITHMIC; test <= GWPATTERN; test++)
      {
         if (test == ARBITRARY) {
            // un-implemented test
            continue;
         }
         if ((test == ALGORITHMIC) && (! g_enable_unique_data_test)) {
            continue;
         }
         if ((test == GWPATTERN) && (! g_enable_toggle_pattern )) {
            continue;
         }
         g_pattern_select = static_cast<pattern_e>(test);

         for (tmu = QTMU_TMUA; tmu < QTMU_RIDER_CARDS_PER_BOARD; tmu++)
           {
             if (tmu_present[tmu])
               {
                 snprintf (msg, sizeof(msg), "Loading Memory (%s)",
                          tmu == QTMU_TMUA ? "TMU A" : "TMU B");
                 tester->DLogTestMessage(0, msg);
                 //-> in this function write to tucapdata to get debug mode
                 LoadMemory (slot, tmu);
                 if (g_enable_burst_read)
                 {
                    BurstExamON (slot);
                    BurstRead (slot, tmu, FXTMU_BURST_SIZE);
                    BurstExamOF (slot);

                    // For troubleshooting
                    BEGIN_DEBUG_LOOP(burstPassed)
                    {
                         BurstExamON (slot);
                         BurstRead (slot, tmu, FXTMU_BURST_SIZE);
                         BurstExamOF (slot);
                    }
                    END_DEBUG_LOOP;
                 }   // if (g_enable_burst_read)
               }
               if (RESET_PUSHED) {
                  g_testPassed = CCV_NOT_RUN;
                  break;
               }
           }  // for tmu

         if (!burstPassed)
         {
             g_testPassed = CCV_FAILED;
         }
         else
         {
             g_testPassed = CCV_PASSED;
         }
      }  // for (test)
    }  // if (QtmuGoodForBurst || (EVt_CONNECTED_TO_TESTER))
  else
    {
      snprintf (msg, sizeof(msg), "Slot %d - UNTESTED", slot);
      tester->DLogTestMessage(0, msg);
      g_testPassed = CCV_NOT_RUN;
    }

  return g_testPassed;
}


////---------------------------------------------------------------------------------------------------------------------
//// QtmuEventSkipTest
//// 1 pulse = 303nS period  FPGA generates 1000 pulses = 303uS 
//   1 pulse = 300nS period  FPGA generates 1000 pulses = 300uS    BJW

//// Event per Sample is 1000
//// EventDelay Test is set in two modes:  
//// EventDelay = 500.0; and EventDelay = 1001 Samples
//// EventDelay = 500.0 should read back 150nS PWD of a waveform.
//// EventDelay = 1001 Event per Sample - 1001 event capture per sample = -1
//// EventDelay = 1001 should read back 0 or time out because the FPGA throw out 1001 samples more than
//// what it has been captured.
////---------------------------------------------------------------------------------------------------------------------
CCV_STATE QtmuEventSkipTest(UINT slot)
{
                              // BJW:  change this #define
   QtmuTEDParameters TEDParameters[QTMU_CHECKER_EVENT_SKIP_MEASUREMENT_MODES];
   QtmuArmParameters ArmParameters;
   int channel;
   unsigned int num_measurements;
   unsigned int MeasurementMode;
   //unsigned int ArmingMode;
   unsigned int i;
   unsigned int wait_time;
   double EdgeTime;
   //double EdgeTimeDiff = 0.0;
   double *measured_value;
   unsigned int *event_count;
   char msg[512];
   const char *meas_msg[QTMU_CHECKER_EVENT_SKIP_MEASUREMENT_MODES] =
       { "Rising  VOH", "Rising  VOL", "Falling VOH", "Falling VOL" };
   char test_description[128];
   bool done;
   bool all_pass = true;
   //bool debug = true;
   //bool option = true;
   //bool option_loop = true;
   // Self-test waveform Period = 300 nsec, PW = 150 nsec.
   // # of Pulses = 1000, so # of TMU events (edges) = 2000.
   unsigned int Period = 9, PulseWidth = 4, NumPulse = 1000;
   // Expected Pulse width
   double CheckPWD = (PulseWidth + 1) * 30.0E-9;   // 150 nsec
   double lowLimit = (CheckPWD - QTMU_CHECKER_PULSE_WIDTH_TOLERANCE);
   double hiLimit  = (CheckPWD + QTMU_CHECKER_PULSE_WIDTH_TOLERANCE);
   CCV_STATE eventSkipPassed = CCV_PASSED;

   if (QtmuGoodForBurst(slot) || (EVt_CONNECTED_TO_TESTER == false)) {
      // Set measurement parameters
      // Rising edge, VOH
      TEDParameters[0].Events = QTMU_CHECKER_EVENT_SKIP_EVENTS;
      TEDParameters[0].TimeFormat = TimeRelative;
      // TEDParameters[0].TimeFormat      = TimeAbsolute;
      TEDParameters[0].StartEdge = RisingEdge;
      TEDParameters[0].Threshold = Voh;
      TEDParameters[0].MuxMode = false;
      TEDParameters[0].SynchronousMode = false;
      // Rising edge, VOL
      TEDParameters[1].Events = QTMU_CHECKER_EVENT_SKIP_EVENTS;
      TEDParameters[1].TimeFormat = TimeRelative;
      TEDParameters[1].StartEdge = RisingEdge;
      TEDParameters[1].Threshold = Vol;
      TEDParameters[1].MuxMode = false;
      TEDParameters[1].SynchronousMode = false;
      // Falling edge, VOH
      TEDParameters[2].Events = QTMU_CHECKER_EVENT_SKIP_EVENTS;
      TEDParameters[2].TimeFormat = TimeRelative;
      TEDParameters[2].StartEdge = FallingEdge;
      TEDParameters[2].Threshold = Voh;
      TEDParameters[2].MuxMode = false;
      TEDParameters[2].SynchronousMode = false;
      // Falling edge, VOL
      TEDParameters[3].Events = QTMU_CHECKER_EVENT_SKIP_EVENTS;
      TEDParameters[3].TimeFormat = TimeRelative;
      TEDParameters[3].StartEdge = FallingEdge;
      TEDParameters[3].Threshold = Vol;
      TEDParameters[3].MuxMode = false;
      TEDParameters[3].SynchronousMode = false;

      // Set the arming mode parameters that we want to test
      // ArmImmediate means CPU Trigger
      ArmParameters.ArmingMode = ArmImmediate;
      ArmParameters.TimeDelay = 0.0;
      ArmParameters.EventDelay = 0;

      // Loop for all signal inputs
      for (channel = QTMU_SIGNAL1_A;
           channel <= QTMU_SIGNAL_INPUTS_PER_BOARD; channel++) {
         // Test only those that passed the connectivity test
         if (DirectPathConnectivity[channel] || ForceAll) {
            snprintf(msg, sizeof(msg), " %s CPU arm",
                    qtmu_channel_names[channel]);

            // Connect path to calbus
            qtmu->ConnectDirectPath(slot, channel, FilterNotSpecified,
                                    QTMU_MIN_DIRECT_PATH_VOLTAGE,
                                    QTMU_MAX_DIRECT_PATH_VOLTAGE);
            qtmu->ConnectCalBusPath(slot, channel);
            StiIDriver::WaitWithSlotWrite(2 * QTMU_RELAY_DELAY, slot);
            // Set signal levels
            qtmu->SetVol(slot, channel, QTMU_CHECKER_TED_VOL);
            qtmu->SetVolHyst(slot, channel, QTMU_CHECKER_DIRECT_HYST);
            qtmu->SetVoh(slot, channel, QTMU_CHECKER_TED_VOH);
            qtmu->SetVohHyst(slot, channel, QTMU_CHECKER_DIRECT_HYST);

            for (MeasurementMode = 0;
                 MeasurementMode < QTMU_CHECKER_EVENT_SKIP_MEASUREMENT_MODES;
                 MeasurementMode++) {
               bool pass = true;
               // Set the measurement mode
               // BJW:  The self-test waveform is generating 1000 periods, the
               // TMU is programmed to capture 1000 events (edges) in TED
               // mode, and the TMU is also programmed to skip the first 500
               // events.  So, the TMU should not run out of incoming events.
               ArmParameters.EventDelay = 500;
               //skip 1001 event  should return 0 value  because 1000 waveform generates

               if (MeasurementMode % 2) {
                  // BJW:  For selected measurement tests, program the TMU to
                  // skip 1001 events (edges).  Since the self-test generator
                  // is programmed to produce exactly 1000 periods, and the
                  // TMU is programmed to capture 1000 events, this will
                  // result in a deficit of one event, which should cause a
                  // TMU timeout.
                  ArmParameters.EventDelay = 1001;
               }
               qtmu->SetArmMode(slot, channel, &ArmParameters);
               qtmu->SetTEDMode(slot, channel,
                                &TEDParameters[MeasurementMode]);
               // Start the measurement
               qtmu->Start(slot, channel);
               // and now start the self-test waveform  
               SkipEventWaveForm(slot, Period, PulseWidth, NumPulse);
               // Wait a while to make sure the measurement has completed
               // BJW:  Scheisse.  This wait_time is using the wrong period.
               // Wait time is in microseconds.  1.25 is a fudge factor.
               wait_time = static_cast<int>(((Period+1) * 30.0E-3 * NumPulse));
               wait_time = static_cast<int>(wait_time * 1.25);
               if (wait_time < (1 << 16) - 1) {
                  StiIDriver::WaitWithSlotWrite(wait_time, slot);
               } else {
					qtmu->WaitWithSlotWrite(1000 * wait_time / 1000, slot);
               }
               // Make sure the measurement has completed
               qtmu->MeasurementStatus(slot, channel, &done);
               EdgeTime = 0.0;
               if ((EVt_CONNECTED_TO_TESTER==false) && (MeasurementMode % 2)) {
                  // simulation
                  done = false;
               }

               if (done) {
                  // Read the measured value and the number of measurements
                  // obtained.
                  // BJW:  The driver allocates these arrays, but the
                  // caller is responsible for deleting them.
                  qtmu->ReadMeasurements(slot, channel,
                                         &num_measurements,
                                         &event_count, &measured_value);
                  if (EVt_CONNECTED_TO_TESTER == false) {
                     // simulation results
                     event_count    = new unsigned int[1];

                     if (MeasurementMode % 2) {
                        // Simulate insufficient events / timeout.
                        num_measurements = 0;
                        event_count[0]    = 0;
                     }
                     else {
                        // Simulate all edges / events captured correctly.
                        num_measurements = 1;
                        measured_value = new double[QTMU_CHECKER_EVENT_SKIP_EVENTS];
                        event_count[0]    = QTMU_CHECKER_EVENT_SKIP_EVENTS;
                        for (i = 1; i < QTMU_CHECKER_EVENT_SKIP_EVENTS; i++) {
                           measured_value[i] = CheckPWD;
                        }
                     }
                  }  // if CONNECTED_TO_TESTER

                  // Test the results if we got the expected number of
                  // measurements.
                  if (num_measurements) {
                     if (event_count[0] == QTMU_CHECKER_EVENT_SKIP_EVENTS) {
                        // Ignore the first event time, which should == 0.
                        for (i = 1; i < QTMU_CHECKER_EVENT_SKIP_EVENTS; i++) {
                           // for (i = 1; i < 50; i++){   // }
                           EdgeTime = measured_value[i];

                           // BJW:  This is suspicious:  we break out of the
                           // for loop on FAIL, but don't set any flag.
                           if (i > 1 && (
                              (EdgeTime < lowLimit) || (EdgeTime > hiLimit)))
                              break;
                        }   // for (i ...)
                     }
                     delete[]measured_value;
                  }
                  delete[]event_count;

                  if (RESET_PUSHED) {
                     eventSkipPassed = CCV_FAILED;
                     break;
                  }

                  snprintf(test_description, sizeof(test_description), "TED %s %s Skip = %d",
                          meas_msg[MeasurementMode], msg,
                          ArmParameters.EventDelay);
                  {
                      int testID = (MeasurementMode+1) * 10000;
                      pass &= tester->DLog(testID, test_description, EdgeTime, 
                                           lowLimit, hiLimit, U_s, "", slot, channel);
                  }
               }   // if done

               if (MeasurementMode % 2) {
                  snprintf(test_description, sizeof(test_description), "TED %s %s Skip = %d",
                          meas_msg[MeasurementMode], msg,
                          ArmParameters.EventDelay);
                  {
                      int testID = (MeasurementMode+1) * 100000;
                      pass &= tester->DLog(testID, test_description, EdgeTime, 
                                           0.0, 0.0, U_s, "", slot, channel);
                  }
               }

               all_pass &= pass;

          //THIS SECTION IS FOR TROUBLE SHOOTING
          BEGIN_DEBUG_LOOP(pass)
          {
               qtmu->SetArmMode(slot, channel, &ArmParameters);
               qtmu->Start(slot, channel);
               SkipEventWaveForm(slot, Period, PulseWidth, NumPulse);
				qtmu->WaitWithSlotWrite(1000 * 1, slot);
          }
          END_DEBUG_LOOP;

            }
            qtmu->StopSelfTestWaveform(slot);
            // Disconnect the path from the calbus
            qtmu->DisconnectPath(slot, channel);
            StiIDriver::WaitWithSlotWrite(QTMU_RELAY_DELAY, slot);
         }   // if DirectPathConnectivity[channel] 
      }    // for channel

      if (all_pass == true) {
          eventSkipPassed = CCV_PASSED;
      }
      else {
          eventSkipPassed = CCV_FAILED;
      }
   }   // if QtmuGoodForBurst(slot)
   else {
      snprintf (msg, sizeof(msg), "Slot %d - UNTESTED", slot);
      tester->DLogTestMessage(0, msg);
      eventSkipPassed = CCV_NOT_RUN;
   }

   return eventSkipPassed;
}


//---------------------------------------------------------------------------
//// QtmuAutoRetriggerTest
//// 1 pulse = 303nS period  FPGA generates 20 pulses = 6000nS 
////            period = 300nS ??  BJW

//// AutoRetrigger Test is set in two modes:  
//// AutoRetrigger = 2; and AutoRetrigger = 8
//            # Samples = 2 or 8 ??   BJW

//// AutoRetrigger = 2 should read back 150nS pulse of a waveform
//// AutoRetrigger = 8 should read back 0 pulse of a waveform or timeout
//// AutoRetrigger = How many trigger pulse can be issue based on this formula
//// Total period wavefrom = 1 period waveform X number of waveform   
////                            300nS           X 20
//// How many trigger can be issue? take 3 completed waveform for 1 trigger
//// Trigger Period                      3 X 300nS  = 900nS
//       BJW: So, I think the TMU is programmed to capture 8 samples, and the
//       self-test generator turns off after 20/3 = 6.7 events.  But, why
//       does one measurement eat up 3 periods of the incoming waveform?? 

//// Number of Trigger  =  Total period waveform / Trigger Period
////                         6000nS / 900nS = 6.7 ~=7  
//// So the Max can issue is 7  
//// Test will get time out if number of sample is 8
//---------------------------------------------------------------------------
CCV_STATE QtmuAutoReTriggerTest(UINT slot)
{
   QtmuPulseWidthParameters
       PulseWidthParameters[QTMU_CHECKER_AUTO_RETRIG_MEASUREMENT_MODES];
   QtmuArmParameters ArmParameters;
   int channel;
   unsigned int num_measurements;
   unsigned int MeasurementMode;
   //unsigned int ArmingMode;
   double pulse_width;
   double pw_min;
   double pw_max;
   double *measured_value;
   unsigned int *event_count;
   char msg[512];
   const char *meas_msg[QTMU_CHECKER_AUTO_RETRIG_MEASUREMENT_MODES] =
       { "Pos VOH-VOH", "Pos VOL-VOL", "Pos VOL-VOH", "Neg VOH-VOH",
      "Neg VOH-VOL", "Neg VOL-VOL"
   };
   char test_description[128];
   bool done;
   bool all_pass = true;
   //bool debug = true;
   //bool option = true;
   //bool option_loop = true;
   // Self-test waveform parameters:
   unsigned int Period = 9, PulseWidth = 4, NumPulse = 20;
   CCV_STATE autoTrigPassed = CCV_PASSED;

   if (QtmuGoodForBurst (slot) || (EVt_CONNECTED_TO_TESTER == false)) {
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

#if UNDEFINED_FUNCTION
      QtmuForceAllTests();
#endif
      // Loop for all signal inputs
      for (channel = QTMU_SIGNAL1_A;
           channel <= QTMU_SIGNAL_INPUTS_PER_BOARD; channel++) {

         if (DirectPathConnectivity[channel] || ForceAll) {

            // Connect path to calbus
            qtmu->ConnectDirectPath(slot, channel, FilterNotSpecified,
                                    QTMU_MIN_DIRECT_PATH_VOLTAGE,
                                    QTMU_MAX_DIRECT_PATH_VOLTAGE);
            qtmu->ConnectCalBusPath(slot, channel);
            StiIDriver::WaitWithSlotWrite(2 * QTMU_RELAY_DELAY, slot);
            // Set signal levels
            qtmu->SetVol(slot, channel, QTMU_CHECKER_PULSE_WIDTH_VOL);
            qtmu->SetVolHyst(slot, channel, QTMU_CHECKER_DIRECT_HYST);
            qtmu->SetVoh(slot, channel, QTMU_CHECKER_PULSE_WIDTH_VOH);
            qtmu->SetVohHyst(slot, channel, QTMU_CHECKER_DIRECT_HYST);

            for (MeasurementMode = 0;
                 MeasurementMode <
                 QTMU_CHECKER_AUTO_RETRIG_MEASUREMENT_MODES;
                 MeasurementMode++) {
               bool pass = true;
               // Set the measurement mode

               snprintf(msg, sizeof(msg), " %s ArmSelf", 
                       qtmu_channel_names[channel]);

               // BJW:  The # Samples relationship appears to be static.  Why
               // can't these assignments be made at the beginning, along with
               // all the other PulseWidthParameters?
               // Also, what's the reason for dividing up the two groups the
               // way we did?
               if (MeasurementMode % 2) {
                  // Pos VOL-VOL , Neg VOH-VOH , Neg VOL-VOL 
                  NumberSamples = 8;
                  for (int sample = 0; sample < 6; sample++)
                     PulseWidthParameters[sample].Samples = NumberSamples;
               } else {
                  // Pos VOH-VOH,  Pos VOL-VOH, Neg VOH-VOL
                  NumberSamples = 2;
                  for (int sample = 0; sample < 6; sample++)
                     PulseWidthParameters[sample].Samples = NumberSamples;
               }
               qtmu->SetPulseWidthMode(slot, channel,
                                    &PulseWidthParameters[MeasurementMode]);

               // BJW:  So, it appears that the arming edge is always OPPOSITE
               // polarity of the start edge.  Correct?
               if (MeasurementMode < 3) {
                  // Pos VOH-VOH, Pos VOL-VOL, Pos VOL-VOH
                  ArmParameters.ArmingParameters.ArmSelfParameters.
                      ArmingEdge = FallingEdge;
                  strcat(msg, " Falling");
               }
               else {
                  // Neg VOH-VOH, Neg VOH-VOL, Neg VOL-VOL
                  ArmParameters.ArmingParameters.ArmSelfParameters.
                      ArmingEdge = RisingEdge;
                  strcat(msg, " Rising ");
               }

               qtmu->SetArmMode(slot, channel, &ArmParameters);

               // Start the measurement
               qtmu->Start(slot, channel);
               // and now start the self-test waveform
               SkipEventWaveForm(slot, Period, PulseWidth, NumPulse);
               StiIDriver::WaitWithSlotWrite(
                  static_cast<int>((QTMU_CHECKER_SELF_TEST_PERIOD * 1.0E6) *
                  NumPulse*1.2), slot);
               // Make sure the measurement has completed
               qtmu->MeasurementStatus(slot, channel, &done);
               if ((EVt_CONNECTED_TO_TESTER==false) && (MeasurementMode % 2)) {
                  // simulation
                  done = false;
               }

               pulse_width = 0.0;
               snprintf(test_description, sizeof(test_description), "PW %s %s N=%d",
                       meas_msg[MeasurementMode], msg, NumberSamples);
               if (done) {
                  qtmu->ReadMeasurements(slot, channel,
                                         &num_measurements,
                                         &event_count, &measured_value);
                  if (EVt_CONNECTED_TO_TESTER == false) {
                     // simulation results
                     event_count    = new unsigned int[1];

                     if (MeasurementMode % 2) {
                        // Simulate insufficient events / timeout.
                        num_measurements = 0;
                        event_count[0]    = 0;
                     }
                     else {
                        // Simulate all edges / events captured correctly.
                        num_measurements = 1;
                        measured_value = new double[PulseWidthParameters[MeasurementMode].Samples];
                        event_count[0]    =
                        PulseWidthParameters[MeasurementMode].Samples;
                        for (unsigned int i = 0; i < PulseWidthParameters[MeasurementMode].Samples; i++) {
                           measured_value[i] = (((PulseWidth+1) * 30.0E-09));
                        }
                     }
                  }  // if CONNECTED_TO_TESTER


                  if (num_measurements) {
                     pulse_width = *measured_value;
                     delete[]measured_value;
                  }
                  // allocated by driver, but deleted by caller??  BJW
                  // Correct!  Confirmed by KRG, 2008-01-14.
                  delete[]event_count;

                  if (RESET_PUSHED) {
                     autoTrigPassed = CCV_FAILED;

                     break;
                  }

                  if (PulseWidthParameters[MeasurementMode].
                      StartEdge == RisingEdge) {
                     pw_min =
                         // BJW -- undefined symbol.
                         QTMU_CHECKER_MIN_POSITIVE_PULSE_WIDTH_RETRIGGER;
                     pw_max =
                         // BJW -- undefined symbol.
                         QTMU_CHECKER_MAX_POSITIVE_PULSE_WIDTH_RETRIGGER;
                  } else {
                     pw_min =
                         // BJW -- undefined symbol.
                         QTMU_CHECKER_MIN_NEGATIVE_PULSE_WIDTH_RETRIGGER;
                     pw_max =
                         // BJW -- undefined symbol.
                         QTMU_CHECKER_MAX_NEGATIVE_PULSE_WIDTH_RETRIGGER;
                  }
                  {
                      int testID = (MeasurementMode+1) * 10000;
                      pass &= tester->DLog(testID, test_description, pulse_width, 
                                           pw_min, pw_max, U_s, "", slot, channel);
                  }
               }  // if done

               if (MeasurementMode % 2) {
                  // Pos VOL-VOL , Neg VOH-VOH , Neg VOL-VOL 
                  // BJW:  Why are we datalogging the measurement again, and
                  // why are the low/high limits set to zero?  Perhaps we are
                  // expecting a timeout here?
                  {
                      int testID((MeasurementMode+1) * 100000);
                      pass &= tester->DLog(testID, test_description, pulse_width, 
                                           0.0, 0.0, U_s, "", slot, channel);
                  }
               }

               all_pass &= pass;
          //THIS SECTION IS FOR TROUBLE SHOOTING
          BEGIN_DEBUG_LOOP(pass)
          {
               qtmu->SetArmMode(slot, channel, &ArmParameters);
               qtmu->Start(slot, channel);
               SkipEventWaveForm(slot, Period, PulseWidth, NumPulse);
               StiIDriver::WaitWithSlotWrite(100, slot);
          }
          END_DEBUG_LOOP;
            }  // for MeasurementMode
         }   // if  DirectPathConnectivity[channel]
         qtmu->StopSelfTestWaveform(slot);
         qtmu->DisconnectPath(slot, channel);
         StiIDriver::WaitWithSlotWrite(QTMU_RELAY_DELAY, slot);
      }   // for channel

      if (all_pass == true) {
         autoTrigPassed = CCV_PASSED;
      }
      else {
         autoTrigPassed = CCV_FAILED;
      }
   }   //   if QtmuGoodForBurst
   else {
      snprintf (msg, sizeof(msg), "Slot %d - UNTESTED", slot);
      tester->DLogTestMessage(0, msg);
      autoTrigPassed = CCV_NOT_RUN;
   }

   return autoTrigPassed;
}


#endif // HOAI


CCV_STATE Qtmuck_BurstReadTest(UINT slot)
{
   // SPR 126602:  Skip the burst read test if TMP firmware rev is less than
   // the specified rev from TestTool.  Rev 114 has the improvement for DDR
   // DRAM timing.  Check the firmware rev for both rider cards.
   if ((QtmuReadRiderFpgaRev(slot, 0) < g_FPGA_rev) ||
       (QtmuReadRiderFpgaRev(slot, 1) < g_FPGA_rev)) {
      return CCV_PASSED;
   }

   tester->DLogTestSubtitle("qtmu_ck: Burst Read Test");
   tester->DLogTestMessage(0, "Testing %d words", FXTMU_MEM_SIZE);

   CCV_STATE status = QtmuBurstMemoryTest(slot);
   return status;
}


CCV_STATE Qtmuck_AutoRetriggerTest(UINT slot)
{
 
   tester->DLogTestSubtitle("qtmu_ck: Auto Retrigger Test");

   CCV_STATE status = QtmuAutoReTriggerTest(slot);
   return status;
}

CCV_STATE Qtmuck_EventSkipTest(UINT slot)
{

   tester->DLogTestSubtitle("qtmu_ck: Event Skip Test");

   CCV_STATE status = QtmuEventSkipTest(slot);
   return status;
}

