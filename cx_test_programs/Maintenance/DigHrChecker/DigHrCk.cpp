//--------------------------------------------------------------------------------------------------------------------- 
// DigHrCk.cpp 
//--------------------------------------------------------------------------------------------------------------------- 
// 2007-11-19 wabbott   Final message tidy-up pass.
// 2007-10-25 wabbott   Define connected to tester true, for check-in.
// 2007-10-02 wabbott	spr 116371 - OSI, unconditional logging, use the TestCriteria wrapped methods.
// 2007-06-06 djt	SPR 113811 - removed sync mode of sync bus test 
// 2006-06-30 jea	SPR 108743 - changed wait after setting PLL to 20ms 
// 2004-10-18 jvf   SPR 92892 - fixed PLL code 
// 2004-05-07 jvf   SPR 85856 - removed fpga revision check 
// 2004-04-12 SLM   SPR 80492 - Added support for multiple cages in CXe system.  
//                              Updated to use Test Sequence capability.  
//                              Temporarilly bypass DUT I/O test for CXe until Universal Loadboard arrives.  
// 2004-03-09 jvf   SPR 83798 - removed check for ovi calibration // 2003-09-18 jvf   SPR 70935 - porting from Cadence 
//--------------------------------------------------------------------------------------------------------------------- 
//--------------------------------------------------------------------------------------------------------------------- 
// INCLUDES 
//--------------------------------------------------------------------------------------------------------------------- 
#include "StdAfx.h"

#ifndef   EVt_CONNECTED_TO_TESTER
#define   EVt_CONNECTED_TO_TESTER  ( !tester->IsEmulating())
#endif /* EVt_CONNECTED_TO_TESTER */

#define DEFAULT_STRING_SIZE 128

unsigned int PMU_CHAN1;
unsigned int PMU_CHAN2;

//---------------------------------------------------------------------------------------------------------------------
// GLOBAL
//---------------------------------------------------------------------------------------------------------------------

//---------------------------------------------------------------------------------------------------------------------
// DigHrCk
//---------------------------------------------------------------------------------------------------------------------
bool DigHrCk (unsigned int slot)
{
  unsigned int    sbaSlot;

  bool            passTest=true;
  SYS_TYPE        thisSystem;
  char            comment[DEFAULT_STRING_SIZE];
  
  // initial log
  tester->DLogTestTitle ("DigHr Init Checker");

  sbaSlot = SbaSlotForCageSlot(slot);

  // initialize pmu
  const DcvPmu::PmuInfo *pmu_info;
  if (g_pmu != NULL)
  {
	  if (g_pmu->init(slot) == false)
	  {	
		  tester->DLogTestMessage(0,"DIGHR Checker: Failure to Initalize PMU");
		  return false;
	  }
	  pmu_info = g_pmu->get_pmu_info();
	  PMU_CHAN1 = pmu_info->first_channel_num;
	  PMU_CHAN2 = PMU_CHAN1 + 1;
  }
  else
  {	
	  tester->DLogTestMessage(0,"DIGHR Checker: PMU not Detected");
	  return false;
  }	
  
  g_pmu->close_local_ground_sense(slot);
  
  // initialize sba:
  sba->BoardInit(sbaSlot);

  // initialize dighr, check it.

  dighr->BoardInit(slot,true);
  passTest &= tester->DLog(10000, "DigHr Init", true, true, true, U_BOOL, "", slot, 0);

  // This delay is needed to make StepBus2 work after dighr->BoardInit().
  // Should not be necessary, but it's been here a long time.
  WaitmSec(10);

  thisSystem = GetSysType();
  if (SYS_POKY == thisSystem)
  {
    // inform test tech that POKE/Y system was detected and PADL card should be installed
    sprintf( comment, "DigHr_Ck Slot %d   POKY System Identified, Ensure DIGHR Extender Board Is Installed", slot);
    tester->DLogTestMessage(1,comment);
  }

  return passTest;

} // end DigHrCk()


//---------------------------------------------------------------------------------------------------------------------
// DigHrTemperatureTest
//---------------------------------------------------------------------------------------------------------------------
#define MIN_TEMP  1.0
#define MAX_TEMP  100.0

bool DigHrTemperatureTest(unsigned int slot)
{
  double temperature;
  bool   passTest = true;

  tester->DLogTestTitle ("DigHr Temperature");

  // read temperature
  temperature = dighr->ReadTemperature(slot);

  passTest &= tester->DLog(-10000, "", temperature, MIN_TEMP, MAX_TEMP, U_deg_C, "DigHr Temperature", slot, 0);
  return passTest;
}


//---------------------------------------------------------------------------------------------------------------------
// DigHrPllTest
//---------------------------------------------------------------------------------------------------------------------
bool DigHrPllTest(unsigned int slot)
{
  // local variables
  unsigned short  reg;     //  1 2 3 4 5 6 7 8 9   1 2 3 4 5 6 7 8 9   1 2 3 4 5 6 7 8 9   1 2 3 4 5 6 7 8 9   
  short          pll[75] = { 0,0,2,0,2,0,2,0,2,0,2,0,2,1,3,0,2,0,2,0,2,0,2,0,2,1,3,1,3,0,4,0,0,2,0,2,0,2,0,2,
                             0,2,0,2,0,2,0,2,0,2,0,2,0,2,0,2,0,2,0,2,1,3,0,2,1,3,0,2,0,2,0,2,0,4,0};  // 0..74
                          //                                                  66-^ ^-67 
  short           i;
  bool            passTest = true;
  char            lockedComment[DEFAULT_STRING_SIZE];
  char            unlockedComment[DEFAULT_STRING_SIZE];

  // initial log
  tester->DLogTestTitle ("DigHr PLL");
                                                                                
  sprintf(lockedComment, "expect locked: %d == DSPHR_PLL_LOCK_DETECT", DSPHR_PLL_LOCK_DETECT );

  // check PLL lock (should be locked)
  dighr->ReadRegister(slot, DSPHR_PLL_CNFG, &reg);

  passTest &= tester->DLog(-10000, " DigHR", reg, DSPHR_PLL_LOCK_DETECT, DSPHR_PLL_LOCK_DETECT, U_HEX16, lockedComment, slot, 0);


  // config bad PLL [ set so it can't lock? ]
  pll[66] = 1;
  pll[67] = 3;
  for (i = 0 ; i < 75 ; i++)
    {
    dighr->WriteRegister(slot, DSPHR_PLL_CNFG, pll[i]);
    }
  sba->WaitmSec(20);
  
  sprintf(unlockedComment, "expect unlocked, (0x%x != 0x%x), !DSPHR_PLL_LOCK_DETECT", reg, DSPHR_PLL_LOCK_DETECT );

  // check PLL lock (should not be locked)
  dighr->ReadRegister(slot, DSPHR_PLL_CNFG, &reg);

  passTest &= tester->DLog(-10000, " DigHR", (reg == DSPHR_PLL_LOCK_DETECT), FALSE, FALSE, U_INT, unlockedComment, slot, 0);


  // config good PLL [ return to initial value so it can lock... ]
  pll[66] = 0;
  pll[67] = 2;
  for (i = 0 ; i < 75 ; i++)
    dighr->WriteRegister (slot, DSPHR_PLL_CNFG, pll[i]);
  sba->WaitmSec(20);

  // check PLL lock (should be locked again)
  dighr->ReadRegister(slot, DSPHR_PLL_CNFG, &reg);

  passTest &= tester->DLog(-10000, " DigHR", reg, DSPHR_PLL_LOCK_DETECT, DSPHR_PLL_LOCK_DETECT, U_HEX16, lockedComment, slot, 0);

  // re-init
  dighr->BoardInit(slot,false);

  return passTest;
}


//---------------------------------------------------------------------------------------------------------------------
// DigHrRegistersTest
//---------------------------------------------------------------------------------------------------------------------
bool DigHrRegistersTest(unsigned int slot)
{
  // local variables
  unsigned short reg, i, j;
  bool           passTest = true;
  char           comment[DEFAULT_STRING_SIZE];

  // This table contains two test values for each register, of which the first, or second, MAY be 0, but need not be.
  // Whatever the results of writing these values to the registers is, the board is reset at the end.
  // I suspect 0x080..0x143 and 0x0C0..0x1C3, are the same registers for two different channels, which could be logged as such,
  // in the future. wabbott 10-18-07

  // registers table
  struct REG
  {
    unsigned short address;
    unsigned short value[2];
  } regs[] = { {0x0002, {0x0006, 0x0000}},
               {0x0008, {0x0001, 0x0001}},
               {0x0009, {0x00FF, 0x0000}},
               {0x000A, {0x000C, 0x0000}},
               {0x000C, {0x000F, 0x000A}},
               {0x0046, {0x0010, 0x003F}},
               {0x0047, {0x0000, 0x000F}},
               {0x0048, {0x0000, 0x007F}},
               {0x0080, {0x000F, 0x0000}}, {0x00C0, {0x000F, 0x0000}},
               {0x0081, {0x0007, 0x0001}}, {0x00C1, {0x0007, 0x0001}},
               {0x0082, {0x5A5A, 0x0000}}, {0x00C2, {0x5A5A, 0x0000}},
               {0x0083, {0x0005, 0x0000}}, {0x00C3, {0x0005, 0x0000}},
               {0x0084, {0x5A5A, 0x0000}}, {0x00C4, {0x5A5A, 0x0000}},
               {0x0085, {0x0003, 0x0000}}, {0x00C5, {0x0003, 0x0000}},
               {0x0086, {0x00FF, 0x0000}}, {0x00C6, {0x00FF, 0x0000}},
               {0x0101, {0x07F6, 0x0000}}, {0x0181, {0x07F6, 0x0000}},
               {0x0102, {0x5A5A, 0x0000}}, {0x0182, {0x5A5A, 0x0000}},
               {0x0103, {0x0002, 0x0000}}, {0x0183, {0x0002, 0x0000}},
               {0x0104, {0x5A5A, 0x0000}}, {0x0184, {0x5A5A, 0x0000}},
               {0x0105, {0x0002, 0x0000}}, {0x0185, {0x0002, 0x0000}},
               {0x0142, {0x5A5A, 0x8000}}, {0x01C2, {0x5A5A, 0x8000}},
               {0x0143, {0x2046, 0x0000}}, {0x01C3, {0x2046, 0x0000}}  };


  // initial log
  tester->DLogTestTitle ("DigHr Registers");

  // check registers
  for (i = 0 ; i < (sizeof(regs) / sizeof(REG)) ; i++)
  {
    for (j = 0 ; j < 2 ; j++)
    {
      // write register
      dighr->WriteRegister(slot, regs[i].address, regs[i].value[j]);

      // read register
      dighr->ReadRegister(slot, regs[i].address, &reg);

      // check register

      sprintf( comment, "  Register 0x%04X", regs[i].address );
      passTest &= tester->DLog(-10000, " DigHR", reg, regs[i].value[j],  regs[i].value[j] , U_HEX16, comment, slot, 0);                                                                                  
    } // for j = 0
  } // for i = 0
  
  // reset the board
  dighr->BoardInit(slot, false);

  return passTest;
}


//---------------------------------------------------------------------------------------------------------------------
// DigHrDataBusTest
//---------------------------------------------------------------------------------------------------------------------
#define NUM_BUSES 5

struct BUS
{
  unsigned short address;
  char           name[20];
  unsigned short value;
  unsigned int   logChannel;
  unsigned int   logBase;
};

bool DigHrDataBusTest(unsigned int slot)
{
  // local variables
  unsigned short  reg, busNum, bitNum, testVal;
  bool            passTest = true;
  BUS             bus[NUM_BUSES]  = { {0x000C, "Bus Interface"    , 0x000A, 0, 0},
                                      {0x0082, "WFMC Channel 1"   , 0x0000, 1, 1},
                                      {0x00C2, "WFMC Channel 2"   , 0x0000, 2, 1},
                                      {0x0143, "Relays Channel 1" , 0x1406, 1, 2},
                                      {0x01C3, "Relays Channel 2" , 0x1406, 2, 2} };
  char            comment[DEFAULT_STRING_SIZE];
  unsigned int    channel;

  // initial log
  tester->DLogTestTitle ("DigHr Data Bus");

  // check registers
  for (busNum = 0 ; busNum < NUM_BUSES ; busNum++)
  {
    channel = bus[busNum].logChannel; // channel 0 is for board-wide stuff. 1-n are specific channels.

    for (bitNum = 0; bitNum < 16; bitNum++)
    {
      testVal = 1 << bitNum;
      // write register
      dighr->WriteRegister(slot, bus[busNum].address, testVal);

      // read register
      dighr->ReadRegister(slot, bus[busNum].address, &reg);

      // check register
      sprintf( comment, "  %s Data Bus, bit %d",  bus[busNum].name, bitNum );
      passTest &= tester->DLog( (((bus[busNum].logBase * 16) + bitNum + 1) * 10000), " DigHR", reg, testVal, testVal , U_HEX16, comment, slot, channel); 
      // + 1 makes the first test = *0001000
      
    } // for bitNum...
    // write default value
    dighr->WriteRegister(slot, bus[busNum].address, bus[busNum].value);
  } // for busNum....

  // reset the board
  dighr->BoardInit(slot, false);

  return passTest;
}


//---------------------------------------------------------------------------------------------------------------------
// DigHrMemoryTest
//---------------------------------------------------------------------------------------------------------------------
bool DigHrMemoryTest(unsigned int slot)
{
  // local variables
  unsigned short  reg;
  short           pin;
  signed int            n, errors = 0; 
  bool            passTest = true;
  char            comment[DEFAULT_STRING_SIZE];
  signed int        failsThisTime;
  int             linesPrintedThisTime;
 
#define MAX_MEM_FAIL_TO_DISPLAY  10

  // initial log
  tester->DLogTestTitle ("DigHr Memory");
                                                                                
  // check memory
  for (pin = 1 ; pin <= DIGHR_CHANS_PER_SLOT ; pin++)
  {
    sprintf( comment, "  bus read after autoinc. write, data = address" );

    failsThisTime = 0; // reset for each pin...
    linesPrintedThisTime = 0;

    // write memory (with auto increment)
    dighr->WriteRegister(slot, DSPHR_CLK_SEL(pin), 0x0000);
    dighr->WriteRegister(slot, DSPHR_DMA_CTRL(pin), 0x0003);
    dighr->WriteRegister(slot, DSPHR_DMA_ADDR_L(pin), 0x0000);
    dighr->WriteRegister(slot, DSPHR_DMA_ADDR_H(pin), 0x0000);

    for (n = 0 ; n < DIGHR_MEM_SIZE ; n++)
      dighr->WriteRegister(slot, DSPHR_DMA_DATA_L(pin), (unsigned short)n);

    dighr->WriteRegister(slot, DSPHR_DMA_CTRL(pin), 0x0000);
    dighr->WriteRegister(slot, DSPHR_CLK_SEL(pin), pin);

    // read and check memory
    dighr->WriteRegister(slot, DSPHR_CLK_SEL(pin), 0x0000);
    dighr->WriteRegister(slot, DSPHR_DMA_CTRL(pin), 0x0003);
    dighr->WriteRegister(slot, DSPHR_DMA_ADDR_L(pin), 0x0000);
    dighr->WriteRegister(slot, DSPHR_DMA_ADDR_H(pin), 0x0000);
    dighr->ClearPipeLine(slot, DSPHR_DMA_DATA_L(pin));

    for (n = 0 ; n < DIGHR_MEM_SIZE ; n++)
    {
      dighr->ReadRegister(slot, DSPHR_DMA_DATA_L(pin), &reg, FALSE);

      if ((unsigned short)reg != (unsigned short)n) // can't let logging do this as we limit logging in memory tests
      {
        failsThisTime++;   // all failures count toward the total...
      } // if reg !=...

      if ((failsThisTime <= MAX_MEM_FAIL_TO_DISPLAY)  && (linesPrintedThisTime <=  MAX_MEM_FAIL_TO_DISPLAY))
      {                                                 // if we haven't worn out our welcome...
        linesPrintedThisTime++;
        passTest &= tester->DLog( ((failsThisTime? failsThisTime: 1)  * 10000), " DigHR", reg, (unsigned short)n, (unsigned short)n, U_HEX16, 
                           comment, slot, pin);  // note '((failsThisTime? failsThisTime : 1) * 10000)' is not AUTOINC!
      } // if failsThisTime...                      the ': 1' means "00010000" is the first value if passing OR failing.
    } // for n...
    errors += failsThisTime; // sum for all channels...

    sprintf( comment, "  Total Errors for channel %d", pin );
    passTest &= tester->DLog( ((MAX_MEM_FAIL_TO_DISPLAY * 100) * 10000), " DigHR", failsThisTime, 0, 0, U_INT, comment, slot, pin);  
                 // note  ((MAX_MEM_FAIL_TO_DISPLAY * 100) * 10000) is NOT an Auto-incrementing test number.


    dighr->WriteRegister(slot, DSPHR_DMA_CTRL(pin), 0x0000);
    dighr->WriteRegister(slot, DSPHR_CLK_SEL(pin), pin);

  } // for pin = 1...

  // reset board
  dighr->BoardInit(slot, false);

  // log result

  sprintf( comment, "  Memory Errors, this board" );
  passTest &= tester->DLog( ((MAX_MEM_FAIL_TO_DISPLAY * 200) * 10000), " DigHR", errors, 0, 0, U_INT, comment, slot, 0);  // chan = 0 is board-wide. 
               // note  ((MAX_MEM_FAIL_TO_DISPLAY * 200) * 10000) is test number above logged values AND per-channel summaries.                                                                                                             
  return passTest;
}


//---------------------------------------------------------------------------------------------------------------------
// DigHrSyncBusTest
//---------------------------------------------------------------------------------------------------------------------
#define POINTS          2
#define VOLTAGE         1.0
#define VOLTAGE_ERROR   0.1
#define MIN_LIMIT       (VOLTAGE-VOLTAGE_ERROR)
#define MAX_LIMIT       (VOLTAGE+VOLTAGE_ERROR)




// only one pair of ANALOG will be connected at a time depending if CHAN1 is used or CHAN2 is used.
void connectAna(unsigned int slot, bool Chan1Con){
	if (Chan1Con){
		g_pmu->open_relay_analog_bus_hi(slot, PMU_CHAN2, 3 );  //force
		g_pmu->close_relay_analog_bus_hi(slot, PMU_CHAN1, 1 );  //force
	}
	else {
		g_pmu->open_relay_analog_bus_hi(slot, PMU_CHAN1, 1 );  //force
		g_pmu->close_relay_analog_bus_hi(slot, PMU_CHAN2, 3 );  //force
	}    
}

bool DigHrSyncBusTest(unsigned int slot)
{
  // local variables
  short pin, i;
  float data[POINTS];
  bool  passTest = true;
  unsigned int  sbaSlot; 

  char  comment[DEFAULT_STRING_SIZE];
  int   dLogIncrement;

  // initial log
  tester->DLogTestTitle ("DigHr Sync Bus");
  
  // get SBA and OVI slots
  sbaSlot = SbaSlotForCageSlot(slot);

  // check syncbus for every channel
  for (pin = 1 ; pin <= DIGHR_CHANS_PER_SLOT ; pin++)
  {
    // clear dighr memory
    dighr->WriteRegister(slot, DSPHR_CLK_SEL(pin), 0x0000);
    dighr->WriteRegister(slot, DSPHR_DMA_CTRL(pin), 0x0003);
    dighr->WriteRegister(slot, DSPHR_DMA_ADDR_L(pin), 0x0000);
    dighr->WriteRegister(slot, DSPHR_DMA_ADDR_H(pin), 0x0000);
    dighr->WriteRegister(slot, DSPHR_DMA_DATA_H(pin), 0x0000);
    for (i = 0 ; i < POINTS ; i++)
    {
      dighr->WriteRegister(slot, DSPHR_DMA_DATA_L(pin), 0x0000);
      dighr->WriteRegister(slot, DSPHR_DMA_DATA_L(pin), 0x0000);
    }
    dighr->WriteRegister(slot, DSPHR_DMA_CTRL(pin), 0x0000);
    dighr->WriteRegister(slot, DSPHR_CLK_SEL(pin), (unsigned short)pin);

    // setup pmu
	g_pmu->force(slot,(1 == pin) ? PMU_CHAN1 : PMU_CHAN2,VOLTAGE,2,0.01,0.05,DcvPmu::ForceVoltage);
	g_pmu->set_measure_mode_current(slot,(1 == pin) ? PMU_CHAN1 : PMU_CHAN2,0.05);
	connectAna( slot, pin==1? true : false);
    g_pmu->gate_on(slot,(1 == pin) ? PMU_CHAN1 : PMU_CHAN2);

    // Connect Digitizer Channel to Analog Bus
    dighr->Connect(slot, pin, DIGHR_ANA_SINGLE_ENDED_POS);

    dLogIncrement = 10000; // start each sequence at the test base test number + 1 test...

    // check syncbus
    for (i = 0; i < 8; i++)
    {
      if (i>0)
      {
        dLogIncrement = -10000; // second and subsequent tests will go hand in glove...
      }
      // setup sba
      sba->SyncBusMasterEnable(sbaSlot, (SYNCBUS_LINE)(SYNCBUS_LINE_1+i));

      dighr->SetClock(slot, pin == 1 ? DSPHR_DDS_A : DSPHR_DDS_B, 500e3);
      dighr->SelectClock(slot, pin, pin == 1 ? DSPHR_CLOCK_A : DSPHR_CLOCK_B);

      // start measure
      sba->WaitmSec(10);
      dighr->Start(slot, pin, POINTS, (DSPHR_TRIGGERSRC)(DSPHR_TRIGGER_SYNC_1+i));    

      // trigger measure, wait and disable trigger

      sba->SyncBusCPUTrigger(sbaSlot, (SYNCBUS_LINE)(SYNCBUS_LINE_1+i));
      sba->WaitmSec(1);

      // read data
      dighr->ReadWaveform(slot, pin, POINTS, data);

      // check measure
      sprintf( comment, "  SyncBus Line %d", i+1 );
      passTest &= tester->DLog(dLogIncrement, " DigHR", data[POINTS-1], MIN_LIMIT, MAX_LIMIT , U_V, comment, slot, pin); 

      //sba->SyncBusMasterDisable(sbaSlot, (SYNCBUS_LINE)(SYNCBUS_LINE_1+i));
    } // for i ...

    // Disconnect Digitizer Channel from Analog Bus
    dighr->Disconnect(slot, pin);
 
    // initialize pmu
	if (g_pmu != NULL)
	{
		if (g_pmu->init(slot) == false)
		{	
			tester->DLogTestMessage(0,"DIGHR DigHrSyncBusTest: Failure to Initalize PMU");
			return false;
		}	
	}
	else
	{	
		tester->DLogTestMessage(0,"DIGHR DigHrSyncBusTest: PMU not Detected");
		return false;
	}	

  } // for pin ...

  // reset board
  dighr->BoardInit(slot,false);

  return passTest;
}


//---------------------------------------------------------------------------------------------------------------------
// DigHrRelaysTest
//---------------------------------------------------------------------------------------------------------------------
#define NUM_FILTERS     4
#define NUM_RANGES      5
#define NUM_CONNECTIONS 3
#define OFFSET          3.0

bool DigHrRelaysTest(unsigned int slot)
{
  // local variables
  short                 pin, filter, range;
  double                voltage;
  float					data[1];
  bool                  passTest = true;
  const char*                 filterName[NUM_FILTERS]       = { "Bypass", 
                                                          "Anti-Alias", 
                                                          "Noise Reduction",
                                                          "Notch"};
  DIGHR_FILTERTYPE      filterMap[NUM_FILTERS]        = { DIGHR_FILTER_LP_BYPASS_BR_BYPASS,
                                                          DIGHR_FILTER_LP_ANTIALIAS_BR_BYPASS,
                                                          DIGHR_FILTER_LP_NOISE_BR_BYPASS,
                                                          DIGHR_FILTER_LP_BYPASS_BR_NOTCH};

  char                  comment[DEFAULT_STRING_SIZE];
  
  // initial log
  tester->DLogTestTitle ("DigHr Relays");

  // check relays for both channels
  for (pin = 1 ; pin <= DIGHR_CHANS_PER_SLOT ; pin++)
  {
    // setup dighr
    dighr->SetClock(slot, pin == 1 ? DSPHR_DDS_A : DSPHR_DDS_B, 100e3);
    dighr->SelectClock(slot, pin, pin == 1 ? DSPHR_CLOCK_A : DSPHR_CLOCK_B);
    dighr->Disconnect(slot, pin);

    // check filter relays
    dighr->SetRange(slot, pin, OFFSET * 2.0);
    for (filter = 0 ; filter < NUM_FILTERS ; filter++)
    {
      voltage = OFFSET / (filter <= 2 ? 1.0 : 32.0);
      dighr->SetFilter(slot, pin, filterMap[filter]);
      dighr->SetOffset(slot, pin, (float)(voltage));
      sba->WaitmSec(5);
      dighr->Start (slot, pin, 1, DSPHR_TRIGGER_CPU);
      dighr->ReadWaveform(slot, pin, 1, data, 1.0);

      sprintf( comment, "  Relay Filter %s", filterName[filter] );
      passTest &= tester->DLog( (filter + 1) * 10000, " DigHR", data[0], (voltage * 0.9), (voltage * 1.1) , U_V, comment, slot, pin); 

    } // for filter = 0...

    // check gain relays
    dighr->SetFilter(slot, pin, DIGHR_FILTER_LP_BYPASS_BR_BYPASS);
    for (range = 0 ; range < NUM_RANGES ; range++)
    {
      voltage = OFFSET / (double)(1 << range);
      dighr->SetOffset(slot, pin, (float)(voltage));
      dighr->SetRange(slot, pin, (float)(voltage * 2.0));
      sba->WaitmSec(5);
      dighr->Start (slot, pin, 1, DSPHR_TRIGGER_CPU);
      dighr->ReadWaveform(slot, pin, 1, data, 1.0);

      sprintf( comment, "  Relay Range %f", voltage * 2.0 );
      passTest &= tester->DLog( (range + NUM_FILTERS + 1) * 10000, " DigHR", data[0], (voltage * 0.9), (voltage * 1.1) , U_V, comment, slot, pin); 

    } // for range = 0 
  } // for pin ...
  
  // reset board
  dighr->BoardInit(slot, false);

  return passTest;
}

