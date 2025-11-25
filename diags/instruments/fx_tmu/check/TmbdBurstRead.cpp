////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//          Confidential and Proprietary.  Copyright 2006 by LTX,                 //
//                         San Jose, California.                                  //
//  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                         All Rights Reserved.                                   //
//                                                                                //
//    LTX reserves all rights, title and interest with respect to copying,        //
//    modification or the distribution of such software programs and associated   //
//    documentation.                                                              //
//                                                                                //
////////////////////////////////////////////////////////////////////////////////////
//
// Module:  TmbdBurstRead.cxx
//
// Purpose: TestMethod file for TMBDFX checker
//
// History:
//
//
////////////////////////////////////////////////////////////////////////////////////

#include <sys/utsname.h>               // for uname
#include "TmbdBurstRead.hxx"
#include "include/etic/EVe_TestPins.hxx"
#include "include/etic/EVe_VoltagePs.hxx"
#include "include/etic/EVe_WriteFloat.hxx"
#include "include/gpib.hxx"
#include "include/etic/EVe_VXControl.hxx"
#include "include/hp34401a.hxx"
#include "include/etic/EVe_WriteInt.hxx"
#include "include/etic/EVe_VoltageAdc.hxx"
#include "include/etic/EVe_VoltageCalibrator.hxx"
#include "include/etic/EVe_VoltagePmu.hxx"
#include "include/hp3458a.hxx"
#include "include/etic/BaseEtic.hxx"
#include "include/etic/EVe_TestPinType.hxx"
#include "TmbdBurstRead.mid"

#include "tmuDatalog.h"
#include "sampleData.h"
#include "InitTester.h"               // For GetIDriverPointer()

using namespace DCV;
using namespace XS_DIAGS;

//----------------------------------------------------------

#define STREAMING_TEST_PARAMETERS \
  /* name          minLimit    target       maxLimit   period   pulse */ \
  { "",            380.0E-9,   420.0E-9,    460.0E-9, (  1200/30)-1, (  420/30)-1 }, \
  { "",          36020.0E-9, 39020.0E-9,  42020.0E-9, (120000/30)-1, (40020/30)-1 }, \
  { "",           3620.0E-9,  3920.0E-9,   4220.0E-9, ( 12000/30)-1, ( 4020/30)-1 }, \
  { "",            360.0E-9,   410.0E-9,    460.0E-9, (  1200/30)-1, (  420/30)-1 }

///////////////////////////////////////////////////////////////////////
//

class TmbdBurstReadTest
  : public TmbdFunctionTest
{
  public:

  ////////////////////////////
  // Constructor

  // The burst read test doesn't need most of these parameters, but since we
  // derive from class TmbdFunctionTest, we must supply them to the xtor.
  TmbdBurstReadTest(
      MSD_TMU_PATH              tmuPath,
      bool                      muxMode,
      t_testParameters          testParams[4],
      MSD_TMU_EDGE              startEdge,
      double                    vol,
      double                    volHyst,
      double                    voh,
      double                    vohHyst,
      double                    vtrig,
      double                    vtrigHyst
  ) : TmbdFunctionTest(
        /* desc          */ "Burst Read",
        /* units         */ ' ',
        /* tmuPath       */ tmuPath,
        /* testRange     */ MSD_TMU_TEST_HIGH_CURRENT,
        /* muxMode       */ muxMode,
        /* testParams[4] */ testParams,
        /* startEdge     */ startEdge,
        /* vol           */ vol,
        /* volHyst       */ volHyst,
        /* voh           */ voh,
        /* vohHyst       */ vohHyst,
        /* vtrig         */ vtrig,
        /* vtrigHyst     */ vtrigHyst
      )
  {
    m_CAPTURED_EVENTS = 0;
    m_ArmType = MSD_TMU_ARM_ON_STOP;
	m_prescaler = 0;
  }; // end Constructor

  virtual bool TestPin();


}; // end class TmbdBurstReadTest


// selects which type of memory test pattern to use.
enum pattern_e {ALGORITHMIC, ARBITRARY, GWPATTERN};
static pattern_e   g_pattern_select = ALGORITHMIC;
static bool        g_enable_regular_read = false;
static bool        g_enable_burst_read   = false;

const unsigned int FXTMP_RIDER_CARDS_PER_BOARD = 1;
const unsigned int tmu_tumemdat_offset[FXTMP_RIDER_CARDS_PER_BOARD][4] =
  { {TUMEMDAT0, TUMEMDAT1, TUMEMDAT2, TUMEMDAT3}
     };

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
	  if (tr_sp->reset_flag != EVs_RUN_MODE)  {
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


// Algorithmic pattern generation; generates (semi) unique patterns where data
// is a function of address.
static unsigned int
MakeDataWordAlgorithmic (unsigned int sixteenBitCount)
{
  sixteenBitCount &= 0x0000FFFF;
  unsigned int thirtyTwoBitCount =
    (0x00010000 * (sixteenBitCount + 1)) + (sixteenBitCount);

	// Must swap the data if running Solaris, due to big / little-endian
	// differences.  The driver handles swapping on readback, but we are using
	// low-level writes to load DRAM, so we must handle it ourselves.
    struct utsname uts;
    if ((uname(&uts) >= 0) && (strcmp(uts.sysname, "SunOS") == 0))
    {
	   SWAP_2_SHORTS(thirtyTwoBitCount);
    }

  return thirtyTwoBitCount;
}

// Arbitrary pattern generation from patterns specified in an array.
// In this case, the input arg is used to index into the array.
// The patterns are defined in sampleData.h.
static unsigned int
MakeDataWordArbitrary (unsigned int sixteenBitCount)
{
  sixteenBitCount &= 0x0000FFFF;
  unsigned int thirtyTwoBitCount =
    pattern2[(sixteenBitCount/2) % NUM_PATTERN2] ;

	// Must swap the data if running Solaris, due to big / little-endian
	// differences.  The driver handles swapping on readback, but we are using
	// low-level writes to load DRAM, so we must handle it ourselves.
    struct utsname uts;
    if ((uname(&uts) >= 0) && (strcmp(uts.sysname, "SunOS") == 0))
    {
	   SWAP_2_SHORTS(thirtyTwoBitCount);
    }

  return thirtyTwoBitCount;
}

// Array of pointers to the available functions for creating the memory test
// patterns.
typedef unsigned int(*patternFunctionPtr)(unsigned int) ;
#if 1
  static patternFunctionPtr patternFunction[3] = { MakeDataWordAlgorithmic,
	  MakeDataWordArbitrary, GetDataWordGW };
#else
  //static patternFunctionPtr patternFunction = MakeDataWordAlgorithmic;
  //static patternFunctionPtr patternFunction = MakeDataWordArbitrary;
  static patternFunctionPtr patternFunction = GetDataWordGW;
#endif

  // Just test 16 Kbyte until we get this test working.
  // 32 bit registers. 16777216, 16 MBytes
static unsigned int  g_mem_depth   = (1024 * 128);    // 1K bytes = 1024

static bool
LoadMemory (UINT slot, unsigned int tmu, DiagCriteriaInt *Logger)
{
  reg_tmu_tumemaddr tumemaddr;
  char comment[128];
  unsigned int data;
  const unsigned int rider = 0;  // only 1 rider card for FXTMP
  const int cage = slot/32;
  int32 fmt128 = cage*128;
  int32 errval, *errptr = &errval;
  const unsigned int MEM_WIDTH = 4;

  //unsigned int write_address;

  Logger->dlog_printf("Writing 0x%x 32-bit words to memory\n", g_mem_depth);
  for (int i = 0; i < g_mem_depth; i += 4)
    {
	  if (tr_sp->reset_flag != EVs_RUN_MODE)  {
		  break;
	  }

	  // Set up for a burst write of four 32-bit words to the DRAM.
      unsigned int addr;
      addr = i;
	  for (unsigned int word = 0; word < MEM_WIDTH; word++) {
		  data = patternFunction[g_pattern_select] (i  + (word));
		  tr_write_int(tmu_tumemdat_offset[rider][word], ~fmt128, data, 0);
	  }   // for word

      tumemaddr.field.WP1 = 1;
      tumemaddr.field.cmd = TMU_MEMADDR_WRITE;
      tumemaddr.field.WP3 = 1;
      tumemaddr.field.addr = addr >> 2;
      //write_address = tumemaddr.field.addr;
	   tr_write_int(TUMEMADDR , ~fmt128, tumemaddr.contents, 0);
    }   // for i


   return(true);

}


static bool
ReadMemory (UINT slot, unsigned int tmu, DiagCriteriaInt *Logger)
{
  reg_tmu_tumemaddr tumemaddr;
  reg_tmu_tumemdat tumemdat;
  char comment[128];
  unsigned int data;
  unsigned int target = 0;
  const unsigned int rider = 0;  // only 1 rider card for FXTMP
  const int cage = slot/32;
  int32 fmt128 = cage*128;
  int32 errval, *errptr = &errval;
  const unsigned int MEM_WIDTH = 4;
  // Just test 16 Kbyte until we get this test working.
  // 32 bit registers. 16777216, 16 MBytes
  bool readPassed = true;


  StiIDriver::WaitmSec (1);                 // Bus turnaround after write.

   Logger->dlog_printf("Readback via ordinary read \n");
   unsigned int bitsInError = 0;
   unsigned int numFails = 0;


   // Loop to read back memory data from 4 different locations.
   for (unsigned int addr = 0; addr < g_mem_depth; addr += 4)
   {

	  if (tr_sp->reset_flag != EVs_RUN_MODE)  {
		  readPassed = false;
		  break;
	  }

      // Program the Extern mem addr reg to read from the specified EM addr.
      tumemaddr.field.WP1 = 1;
      tumemaddr.field.cmd = TMU_MEMADDR_READ;
      tumemaddr.field.WP3 = 1;
      tumemaddr.field.addr = addr >> 2;
	  tr_write_int(TUMEMADDR , ~fmt128, tumemaddr.contents, 0);

	  // External Memory is (logical) 128 bits wide.  Loop over 4 different
	  // words at each address.  Read back selected words in external memory
	  // by conventional (non-burst) means, to verify the data were written
	  // correctly.
      for (unsigned int word = 0; word < MEM_WIDTH; word++)
	  {

		 // Since we are datalogging integers, it's okay to have comment text
		 // that changes with each measurement.  It would NOT be okay with
		 // DlogCriteriaFlt, because varying comment text messes up Galaxy
		 // Examinator.
         sprintf (comment, "addr = 0x%08x ", ((addr*1)+(word)));
		 tumemdat.contents = tr_read_int(TPA_0, tmu_tumemdat_offset[rider][word], ~fmt128, errptr);
		 target = patternFunction[g_pattern_select] ((addr) + (word));
         // simulation
         if ((EVt_CONNECTED_TO_TESTER == false)) {
            tumemdat.contents = target;
         }

         {
         Logger->set(HexFormat);
         Logger->setLower(target);
         Logger->setUpper(target);
         Logger->setTarget(target);
         // One memory word is the same as any other, as far as pass/fail
         // statistics are concerned, so use the same test ID for all.
         Logger->setTestID(40000);
         readPassed &= Logger->between(DCV::SlotChannel{static_cast<int>(slot),
               static_cast<int>((tmu*2)+1)} /*channel*/, tumemdat.contents,
               comment);
         }

         bitsInError |= (target ^ tumemdat.contents);

         BreakInTest::create()->now("Loop tumemdat");
         if (target != tumemdat.contents) {
           BreakOnFail::create()->now("Loop tumemdat");
           numFails++;
         }

      }   // for word
   }   // for addr

   if (bitsInError != 0) {
      Logger->printf("Accumulated bits in error = 0x%08x, Num words failed = %d\n",
         bitsInError, numFails);
   }

   return(readPassed);

}  // end ReadMemory


// This class is used for the burst read buffer, to make sure that the memory
// always gets deleted when it goes out of scope.
class BurstMem {
private:
   unsigned int *m_data;
   unsigned int m_size;
public:
   BurstMem(unsigned int size)  {
	   m_size = size;
	   m_data = new unsigned int[size];
   };
   ~BurstMem() { delete [] m_data; };
   unsigned int *dataPtr() { return m_data; };
};

// Readback the DRAM contents using burst read.
static bool
ReadMemoryBurst (UINT slot, unsigned int tmu, DiagCriteriaInt *Logger)
{
	unsigned int target;
	char comment[256];
	const unsigned int NUM_READBACK = g_mem_depth;
	bool readPassed = true;
   const int cage = slot/32;
   int32 fmt128 = cage*128;
   int32 errval, *errptr = &errval;

	unsigned int startAddress  = 0;
	unsigned int eventsToBurst = NUM_READBACK * 2 ;
	//unsigned int *data         = new unsigned int[eventsToBurst + 1];
	BurstMem  data(eventsToBurst + 1);

	if (data.dataPtr() == 0) {
	   printf("memory allocation error\n");
	   return false;
	}

   // SPR 126838:  Read back a single word, to make sure the write pipeline
   // has emptied before the burst read begins.  Because this test loops
   // through each slot and TMU sequentially, this approach works.  If
   // parallel testing of multiple TMU's were used, this synchronizing read
   // would need to be applied to all crates tested.  Thanks to Henk Zentmann
   // for pointing this out.
   tr_read_int(TPA_0, TUTEST, ~fmt128, errptr);

	if (EVt_CONNECTED_TO_TESTER) {
	  // 2 words for ST0 and TD0, times 2 16 bit words on the rider card
	  // bus.

	  // This pointer is needed to access TMBD functions
	  StiTmbdfx* tmbdfx = (StiTmbdfx*)GetIDriverPointer(TH_SLOT_TMBDFX);
	  STISTATUS stat = tmbdfx->ReadTMUDiagData(slot,
		  startAddress, eventsToBurst, data.dataPtr());
	}

	Logger->dlog_printf("Readback via burst read, %d words (0x%08x) \n", NUM_READBACK, NUM_READBACK );
   unsigned int bitsInError = 0;
   unsigned int numFails = 0;
	for (int kk=0; kk<NUM_READBACK ; kk += 1)
	{
	   if (tr_sp->reset_flag != EVs_RUN_MODE)  {
		  readPassed = false;
		  break;
	   }

	   // Since we are datalogging integers, it's okay to have comment text
	   // that changes with each measurement.  It would NOT be okay with
	   // DlogCriteriaFlt, because varying comment text messes up Galaxy
	   // Examinator.
	   snprintf (comment, sizeof(comment), "addr = 0x%08x", kk );
	   //target = kk | ((kk+1) << 16);
	   target = patternFunction[g_pattern_select] ( kk );
	   // simulation
	   if ((EVt_CONNECTED_TO_TESTER == false)) {
		  data.dataPtr()[kk] = target;
	   }

	   Logger->set(HexFormat);
	   Logger->setLower(target);
	   Logger->setUpper(target);
	   Logger->setTarget(target);
	   // One memory word is the same as any other, as far as pass/fail
	   // statistics are concerned, so use the same test ID for all.
	   Logger->setTestID(50000);
	   readPassed &= Logger->between(DCV::SlotChannel{static_cast<int>(slot),
			 static_cast<int>((tmu*2)+1)} /*channel*/, data.dataPtr()[kk],
			 comment);

      bitsInError |= (target ^ data.dataPtr()[kk]);

	   BreakInTest::create()->now("Loop kk");
	   if (target != data.dataPtr()[kk]) {
		  BreakOnFail::create()->now("Loop kk");
        numFails++;
	   }
	 }  // for kk

    if (bitsInError != 0) {
      Logger->printf("Accumulated bits in error = 0x%08x, Num words failed = %d\n",
         bitsInError, numFails);
    }

	 EVt_delay(0.0001,"readback",__FILE__,__LINE__);

	 //delete [] data;
	 return readPassed;

}   // end ReadMemoryBurst


///////////////////////////////////////////////////////////

bool TmbdBurstReadTest::TestPin()
{
  int status = 0;

  unsigned int      slot = GETTMUSLOT(m_pin);
  DiagCriteriaInt   Logger;
  bool memTest = true;

  if ((g_enable_regular_read) || (g_enable_burst_read)) {
	  memTest &= LoadMemory (slot, 0 /*rider*/, &Logger);
	  if (tr_sp->reset_flag != EVs_RUN_MODE)  {
		 return false;
	  }
  }

  if (g_enable_regular_read) {
	  memTest &= ReadMemory (slot, 0 /*rider*/, &Logger);
	  if (tr_sp->reset_flag != EVs_RUN_MODE)  {
		 return false;
	  }
  }
  if (g_enable_burst_read) {
	  memTest &= ReadMemoryBurst (slot, 0 /*rider*/, &Logger);
	  if (tr_sp->reset_flag != EVs_RUN_MODE)  {
		 return false;
	  }
  }

  return(memTest);


} // end TmbdBurstReadTest::TestPin()


///////////////////////////////////////////////////////////



///////////////////////////////////////////////////////////

//------------------------------------------------------------------------------
tm_rslt TmbdBurstRead::Execute( void )
{


  EV_Pgid         pin;
  const EV_Pgid   pin_list = Test_pins;
  evPinIterator   pinLoop(pin_list);
  pinLoop.Start();

  // SPR 126602:  Skip burst read test if the necessary firmware rev is not
  // installed.  TMP firmware rev 114 improves the DDR DRAM timing.
  for (pin = pinLoop.Next(); !pinLoop.Done(); pin = pinLoop.Next())
  {
    unsigned int      slot = GETTMUSLOT(pin);
    StiTmbdfx* tmbdfx = (StiTmbdfx*)GetIDriverPointer(TH_SLOT_TMBDFX);  //this pointer is needed to access TMBD functions        
    StiTmbdfxBoard* board = tmbdfx->GetBoard(slot);
    if (board->GetTmuFPGARev() < FPGA_rev) {
      return NO_TEST;
    }
  }// for pin

  DiagCriteriaFlt Logger;
  Logger.displayTestTitle("tmu_ck: Burst Read Test");

  t_testParameters testParams[4] = { STREAMING_TEST_PARAMETERS };

  g_mem_depth           = Memory_Depth;
  g_enable_regular_read = Enable_RegularRead_Test;
  g_enable_burst_read   = Enable_BurstRead_Test;

  {
	if (Enable_Unique_Data_test)
    {
      TmbdBurstReadTest TestDirect(
        /* tmuPath    */ MSD_TMU_DIRECT_PATH,
        /* muxMode    */ false,
        /* testParams */ testParams,
        /* startEdge  */ MSD_TMU_RISING_EDGE,
        /* vol        */ TMBD_DIRECT_VOL,
        /* volHyst    */ TMBD_DIRECT_VOL_HYST,
        /* voh        */ TMBD_DIRECT_VOH,
        /* vohHyst    */ TMBD_DIRECT_VOH_HYST,
        /* vtrig      */ TMBD_TRIG_DIRECT_VOLT,
        /* vtrigHyst  */ TMBD_TRIG_DIRECT_HYST);

	  Logger.displaySubTitle("Subtest:  Unique Data Pattern");
	  g_pattern_select = ALGORITHMIC;
      TestDirect.TestPinGroup(Test_pins);
    }

	if (Enable_Toggle_Pattern)
	{
      TmbdBurstReadTest TestDirect(
        /* tmuPath    */ MSD_TMU_DIRECT_PATH,
        /* muxMode    */ false,
        /* testParams */ testParams,
        /* startEdge  */ MSD_TMU_RISING_EDGE,
        /* vol        */ TMBD_DIRECT_VOL,
        /* volHyst    */ TMBD_DIRECT_VOL_HYST,
        /* voh        */ TMBD_DIRECT_VOH,
        /* vohHyst    */ TMBD_DIRECT_VOH_HYST,
        /* vtrig      */ TMBD_TRIG_DIRECT_VOLT,
        /* vtrigHyst  */ TMBD_TRIG_DIRECT_HYST);

	  Logger.displaySubTitle("Subtest:  Databus Toggle Pattern");
	  g_pattern_select = GWPATTERN;
      TestDirect.TestPinGroup(Test_pins);
    }
  }

  Logger.displayTestSummary();
  return Logger.getTestResult();

} // TmbdBurstRead::Execute */

//------------------------------------------------------------------------------
void TmbdBurstRead::MakeReady( EVt_MethodStages  )
{
} // TmbdBurstRead::MakeReady */

//------------------------------------------------------------------------------
void TmbdBurstRead::StartUp( void )
{
} // TmbdBurstRead::StartUp */

//------------------------------------------------------------------------------
boolean TmbdBurstRead::ParamCheck( void )
{
   return(( boolean )TRUE );  // default return; need to be replaced by programmer
} // TmbdBurstRead::ParamCheck */

//------------------------------------------------------------------------------
evm_ReturnValue TmbdBurstRead::RTParamCheck( boolean &result )
{
   result = (( boolean )TRUE );  // default result; need to be replaced by programmer
   return ( 0 );  // default return; need to be replaced by programmer
} // TmbdBurstRead::RTParamCheck */

//------------------------------------------------------------------------------
void TmbdBurstRead::Reset( void )
{
   // Make sure correct bus is enabled
   tr_write_int(TMBUSENB, ~0, 0x2, 0);
} // TmbdBurstRead::Reset */

//------------------------------------------------------------------------------
void TmbdBurstRead::Release( void )
{
} // TmbdBurstRead::Release */

//------------------------------------------------------------------------------
void TmbdBurstRead::Help( void )
{
} // TmbdBurstRead::Help */

//------------------------------------------------------------------------------
void TmbdBurstRead::ProgramLoad( void )
{
} // TmbdBurstRead::ProgramLoad */

//------------------------------------------------------------------------------
void TmbdBurstRead::ProgramUnLoad( void )
{
} // TmbdBurstRead::ProgramUnLoad */

//------------------------------------------------------------------------------
void TmbdBurstRead::ProcessStart( void )
{
} // TmbdBurstRead::ProcessStart */

//------------------------------------------------------------------------------
void TmbdBurstRead::ProcessEnd( void )
{
} // TmbdBurstRead::ProcessEnd */

//------------------------------------------------------------------------------
void TmbdBurstRead::ResetRecover( void )
{
} // TmbdBurstRead::ResetRecover */

//------------------------------------------------------------------------------
const char* TmbdBurstRead::CompileDate( void )
{
   return( __DATE__ " " __TIME__ );
} // TmbdBurstRead::CompileDate */


