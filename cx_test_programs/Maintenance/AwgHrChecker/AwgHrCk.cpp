//---------------------------------------------------------------------------------------------------------------------
// AwgHrCk.cpp
//---------------------------------------------------------------------------------------------------------------------
// 2011-09-28 dshahnaz	SPR 137563  -  Disconnecting OVI from ground.	
// 2006-06-30 jea	SPR 108743	 -	Changed wait to 20ms after setting PLL
// 2004-10-18 jvf   SPR 92892 - fixed PLL code
// 2004-02-05 slm   SPR 80492 - Adding SBA, OVI support for multiple cage systems, CXe.
// 2004-03-09 jvf   SPR 83798 - removed check for ovi calibration
// 2003-12-16 jvf   SPR 80512 - provided support for both FPGA revisions
// 2003-09-18 jvf   SPR 70935 - porting from Cadence
//---------------------------------------------------------------------------------------------------------------------



//---------------------------------------------------------------------------------------------------------------------
// INCLUDES
//---------------------------------------------------------------------------------------------------------------------

#include "StdAfx.h"


//---------------------------------------------------------------------------------------------------------------------
// GLOBAL DEFINITIONS
//---------------------------------------------------------------------------------------------------------------------
// SPR 126896 - deleted obfuscation caused by struct CHECKER_TESTS
// SPR 126896 - Decision to skip Memory and SyncBus was not working, (also applied to subsequent slots)

unsigned short g_actual_fpga_rev[3]; // Element[0] is not used


//---------------------------------------------------------------------------------------------------------------------
// AwgHrCk
//---------------------------------------------------------------------------------------------------------------------
bool AwgHrCk (UINT slot)
{
  StiFlashHeader  awghrHeader;
  StiAwgHRBoard   *awghrBoard;
  bool            testPassed = true;
  UINT            sbaSlot;
  SYS_TYPE        thisSystem;
  char            slotStr[128];
  bool            pmuCalState = false;

  // initial log
  tester->DLogTestTitle("AwgHR Initialize Checker");

  // change DLOG mode to immediate for in-house testing ???
  if (tester->GetGParmBool (FACTORY_TEST_MODE))
    tester->DLogMode(DLOG_MODE_IMMEDIATE);

  
  sbaSlot = SbaSlotForCageSlot(slot);
  
  if (sbaSlot == 0)
  {
    tester->DLogFailMessage(0,0,0, "Initialization failed", "SBA not found");
    return false;
  }
  // initialize pmu
  if (g_pmu != NULL)
  {
	if (g_pmu->init(slot) == false)
	{	
		tester->DLogTestMessage(0,"AwgHR Checker: Failure to Initalize PMU");
		return false;
	}
	PMU_CHAN1 = VI_CHAN1;
  }	
  else
  {	
	tester->DLogTestMessage(0,"AwgHR Checker: PMU not Detected");
	return false;
  }	
  
  g_pmu->close_local_ground_sense(slot);
	  

  // check to see if the PMU is calibrated - PMU is used for many measurements in this checker
  pmuCalState = g_pmu->is_pmu_calibrated(slot);
  if(!pmuCalState)
  {
	sprintf (slotStr, "PMU is not calibrated");
	tester->DLogFailMessage(slot, 0, 0, slotStr, "");
    if((pmuCalState == false) && (!tester->IsEmulating()))
	  testPassed = false;
  }

  // initialize sba
  sba->BoardInit (sbaSlot);

  // initialize awghr
  awghrBoard = (StiAwgHRBoard *)awghr->GetBoard(slot);
  if (!awghrBoard || (awghr->BoardInit (slot, true) != STISTATUS_OK))
  {
    tester->DLogFailMessage(slot,0,0,"AwgHR Driver","Hardware Initialization Failure");
    testPassed = false;
  }
  WaitmSec(10); // This delay is needed to make StepBus2 work.  Should not be necessary.

	// initial dlog with EEPROM information
  if ((awghr->ReadEEPromHeader(slot, awghrHeader) == STISTATUS_OK)|| (tester->IsEmulating())) {
		LbLogHeader(slot, "AwgHR", awghrHeader);
	}
	else {
		tester->DLogFailMessage(slot, 0, AWGHRCK_AUTONUM,
		    "AwgHR Checker", "Could not read AwgHR Eeprom");
		testPassed = false;
	}

	g_pmu->open_local_ground_sense(slot);//SPR:137563
	
	thisSystem = GetSysType();
	if (thisSystem == SYS_POKY)
	{
		// inform test tech that POKE system was detected and PADL card should be installed
		tester->DLogTestMessage(1,"AwgHR Checker: POKY System Identified, Ensure AwgHR Extender Board Is Installed");
	}

	tester->DLog(AWGHRCK_AUTONUM,"AwgHR Checker initialization",testPassed,true,true,U_INT,NULL,slot,0);
	return testPassed;
}


//---------------------------------------------------------------------------------------------------------------------
// AwgHrFpgaRevisionTest
//---------------------------------------------------------------------------------------------------------------------
#define DSPHR_FPGA_REV      2
#define AWGHR_FPGA_REV      17
#define AWGHR_FPGA_REV_BAD  16

bool AwgHrFpgaRevisionTest(UINT slot)
{
  // local variables
  unsigned short  reg, rev, pin;
  bool            testPassed = true;

  // initial log
  tester->DLogTestTitle("AwgHR FPGA Revision");

  // read BUS Interface FPGA revision
  rev = awghr->ReadInterfaceFpgaRev(slot);

  // check revision
  testPassed &= tester->DLog(AWGHRCK_AUTONUM,"BIF FPGA revision",rev,DSPHR_FPGA_REV,DSPHR_FPGA_REV,U_INT,NULL, slot, 0);

  // check WFMC FPGA revision
  for (pin = 1 ; pin <= AWGHR_CHANS_PER_SLOT ; pin++)
  {
    // read WFMC FPGA revision
    awghr->ReadRegister(slot, AWGHR_VER(pin), &reg);
    rev = reg & 0x00FF;
    g_actual_fpga_rev[pin] = rev;

    // SPR 126896 - Test should not fail for Rev 16 FPGA (used on 974-0239-00-02)
    testPassed &= tester->DLog(abs(2*AWGHRCK_AUTONUM), "WFMC FPGA revision",rev, AWGHR_FPGA_REV_BAD, TR_NO_INT, U_INT, "", slot, pin);
    // SPR 126896 - Version check was setting tests[5..6].test = -1; but no code was using that field
	}

	return testPassed;

} // end AwgHrFpgaRevisionTest()


//---------------------------------------------------------------------------------------------------------------------
// AwgHrTemperatureTest
//---------------------------------------------------------------------------------------------------------------------
#define MIN_TEMP  1.0
#define MAX_TEMP  100.0

bool AwgHrTemperatureTest(UINT slot)
{
  // local variables
  double  temperature;
  bool    testPassed = true;

  // initial log
  tester->DLogTestTitle("AwgHR Temperature");

  // read temperature
  temperature = awghr->ReadTemperature(slot);

  // check temperature
  testPassed &= tester->DLog(AWGHRCK_AUTONUM, "Temperature reading", temperature, MIN_TEMP, MAX_TEMP, U_deg_C, NULL, slot, 0);

  return testPassed;
}


//---------------------------------------------------------------------------------------------------------------------
// AwgHrPllTest
//---------------------------------------------------------------------------------------------------------------------
bool AwgHrPllTest(UINT slot)
{
  // local variables
  unsigned short  reg;
  short           pll[75] = { 0,0,2,0,2,0,2,0,2,0,2,0,2,1,3,0,2,0,2,0,2,0,2,0,2,1,3,1,3,0,4,0,0,2,0,2,0,2,
                              0,2,0,2,0,2,0,2,0,2,0,2,0,2,0,2,0,2,0,2,0,2,1,3,0,2,1,3,0,2,0,2,0,2,0,4,0};
  short           i;
  bool            testPassed = true;

  // initial log
  tester->DLogTestTitle("AwgHR PLL");

  // check PLL lock (should be locked)
  awghr->ReadRegister(slot, DSPHR_PLL_CNFG, &reg);
  testPassed &= tester->DLog(0,"PLL lock test: should be locked", reg, DSPHR_PLL_LOCK_DETECT, DSPHR_PLL_LOCK_DETECT, U_INT, NULL, slot, 0);

  // config bad PLL
  pll[66] = 1;
  pll[67] = 3;
  for (i = 0 ; i < 75 ; i++)
    awghr->WriteRegister(slot, DSPHR_PLL_CNFG, pll[i]);
  sba->WaitmSec(20);

  // check PLL lock (should not be locked)
  awghr->ReadRegister(slot, DSPHR_PLL_CNFG, &reg);
  BOOL locked = (reg == DSPHR_PLL_LOCK_DETECT);
  testPassed &= tester->DLog(abs(AUTONUM),"PLL lock test: should not be locked", locked, FALSE, FALSE, U_INT, NULL, slot, 0);

  // config good PLL
  pll[66] = 0;
  pll[67] = 2;
  for (i = 0 ; i < 75 ; i++)
    awghr->WriteRegister (slot, DSPHR_PLL_CNFG, pll[i]);
  sba->WaitmSec(20);

  // check PLL lock (should be locked)
  awghr->ReadRegister(slot, DSPHR_PLL_CNFG, &reg);
  testPassed &= tester->DLog(0,"PLL lock test: should be locked", reg, DSPHR_PLL_LOCK_DETECT, DSPHR_PLL_LOCK_DETECT, U_INT, NULL, slot, 0);

  // reset board
  awghr->BoardInit(slot,false);

  return testPassed;
}


//---------------------------------------------------------------------------------------------------------------------
// AwgHrRegistersTest
//---------------------------------------------------------------------------------------------------------------------
#define NUM_REGISTERS 48

struct REG
{
  unsigned short address;
  unsigned short value[2];
};

bool AwgHrRegistersTest(UINT slot)
{
  // local variables
  unsigned short  reg, i, j;
  bool            testPassed = true;
  REG             regs[NUM_REGISTERS] = { {0x0002, {0x0006, 0x0000}},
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
                                          {0x0106, {0x0002, 0x0000}}, {0x0186, {0x0002, 0x0000}},
                                          {0x0109, {0x0002, 0x0000}}, {0x0189, {0x0002, 0x0000}},
                                          {0x010A, {0x0002, 0x0000}}, {0x018A, {0x0002, 0x0000}},
                                          {0x010B, {0x0002, 0x0000}}, {0x018B, {0x0002, 0x0000}},
                                          {0x0142, {0x5A5A, 0x8000}}, {0x01C2, {0x5A5A, 0x8000}},
                                          {0x0143, {0x841E, 0x3086}}, {0x01C3, {0x841E, 0x3086}},
                                          {0x0144, {0x5A5A, 0x8000}}, {0x01C4, {0x5A5A, 0x8000}},
                                          {0x0145, {0x5A5A, 0x0000}}, {0x01C5, {0x5A5A, 0x0000}}};

  char			  slotStr[64];

  // initial log
  tester->DLogTestTitle("AwgHR Registers");

  // check registers
  for (i = 0 ; i < NUM_REGISTERS ; i++)
  {
    for (j = 0 ; j < 2 ; j++)
    {
      // write register
      awghr->WriteRegister(slot, regs[i].address, regs[i].value[j]);

      // read register
      awghr->ReadRegister(slot, regs[i].address, &reg);

      // check register
      sprintf(slotStr,"Register %04X",regs[i].address);
      testPassed &= tester->DLog(AUTONUM,slotStr,reg,regs[i].value[j],regs[i].value[j],U_HEX16,NULL, slot, 0);
    }
  }

  // reset board
  awghr->BoardInit(slot,false);

  return testPassed;
}


//---------------------------------------------------------------------------------------------------------------------
// AwgHrDataBusTest
//---------------------------------------------------------------------------------------------------------------------
#define NUM_BUSES 5

struct BUS
{
  unsigned short address;
  char           name[20];
  unsigned int   channel;
  unsigned short value;
};

bool AwgHrDataBusTest(UINT slot)
{
  // local variables
  unsigned short  i, j;
  bool            testPassed = true;
  BUS             bus[NUM_BUSES]  = { {0x000C, "Bus Interface"    , 0, 0x000A},
                                      {0x0082, "WFMC Channel 1"   , 1, 0x0000},
                                      {0x00C2, "WFMC Channel 2"   , 2, 0x0000},
                                      {0x0143, "Relays Channel 1" , 1, 0x1406},
                                      {0x01C3, "Relays Channel 2" , 2, 0x1406}};

  char            slotStr[64];

  // initial log
  tester->DLogTestTitle("AwgHR Data Bus");

  // check registers
  for (i = 0 ; i < NUM_BUSES ; i++)
  {
    for (j = 0 ; j < 16 ; j++)
    {
      // write register
      unsigned short wrVal = (1 << j);
      unsigned short rdVal;
      awghr->WriteRegister(slot, bus[i].address, wrVal);

      // read register
      awghr->ReadRegister(slot, bus[i].address, &rdVal);

      // check register
      sprintf(slotStr, "%s Data Bus", bus[i].name);
      testPassed &= tester->DLog(AUTONUM,slotStr,rdVal,wrVal,wrVal,U_HEX16,NULL,slot,bus[i].channel);
    }
    // write default value
    awghr->WriteRegister(slot, bus[i].address, bus[i].value);
  }

  // reset board
  awghr->BoardInit(slot,false);

  return testPassed;
}


//---------------------------------------------------------------------------------------------------------------------
// AwgHrMemoryTest
//---------------------------------------------------------------------------------------------------------------------
bool AwgHrMemoryTest(UINT slot)
{
  // local variables
  USHORT          reg;
  short           pin;
  unsigned int   n;
  bool            testPassed = true;

	// initial log
  tester->DLogTestTitle("AwgHR Memory");

  // check memory
  for (pin = 1 ; pin <= AWGHR_CHANS_PER_SLOT ; pin++)
  {
    // SPR 126896 - Version check was missing
    if (g_actual_fpga_rev[pin] <= AWGHR_FPGA_REV_BAD) {
      tester->DLogTestMessage(0, "Found FPGA version %d on channel %d - Skipping Memory test", pin, g_actual_fpga_rev[pin]);
      continue;
    }

    // write memory (with auto increment)
    awghr->WriteRegister(slot, DSPHR_CLK_SEL(pin), 0x0000);
    awghr->WriteRegister(slot, DSPHR_DMA_CTRL(pin), 0x0003);
    awghr->WriteRegister(slot, DSPHR_DMA_ADDR_L(pin), 0x0000);
    awghr->WriteRegister(slot, DSPHR_DMA_ADDR_H(pin), 0x0000);
    for (n = 0 ; n < AWGHR_MEM_SIZE ; n++)
      awghr->WriteRegister(slot, DSPHR_DMA_DATA_L(pin), (USHORT)n);

    // read and check memory
    awghr->WriteRegister(slot, DSPHR_DMA_ADDR_L(pin), 0x0000);
    awghr->WriteRegister(slot, DSPHR_DMA_ADDR_H(pin), 0x0000);
    awghr->ClearPipeLine(slot, DSPHR_DMA_DATA_L(pin));

    int failCount = 0;
    for (n = 0 ; n < AWGHR_MEM_SIZE ; n++)
    {
      awghr->ReadRegister(slot, DSPHR_DMA_DATA_L(pin), &reg, FALSE);
      if (reg != (USHORT)n)
      {
        if (failCount < 10)
        {
          failCount++;
          tester->DLog(0, "AwgHR Memory test", reg, (int)n, (int)n, U_HEX16, "Fail", slot, pin);
        }
      }
    }
	int passCount = n - failCount;
    testPassed &= tester->DLog((failCount == 0) ? abs(AWGHRCK_AUTONUM) : AWGHRCK_AUTONUM, "", 
		passCount, n, n, U_INT, "Passing addresses", slot, pin);
    awghr->WriteRegister(slot, DSPHR_DMA_CTRL(pin), 0x0000);
    awghr->WriteRegister(slot, DSPHR_CLK_SEL(pin), pin == 1 ? DSPHR_CLOCK_A : DSPHR_CLOCK_B);
  }

  // reset board
  awghr->BoardInit(slot,false);

  return testPassed;
}


//---------------------------------------------------------------------------------------------------------------------
// AwgHrSyncBusTest
//---------------------------------------------------------------------------------------------------------------------
bool AwgHrSyncBusTest(UINT slot)
{
  // local variables
  SYNCBUS_LINE    sbaLine, mrk1Line, mrk2Line;
  short           pin, mode, i;
  unsigned short  mrk[]   = {0,0,0,1,2,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0};
  double          data[]  = {0.0,0.0,0.0,0.0,0.0,0.0,0.0,0.0,0.0,0.0,0.0,0.0,0.0,0.0,0.0,0.0,0.0,0.0,0.0,0.0};
  short           mrk2[]  = {7,8,5,6,3,4,1,2};
  bool            testPassed = true;
  UINT            sbaSlot;
  char            slotStr[64];
  unsigned short  reg;

  // initial log
  tester->DLogTestTitle("AwgHR SyncBus");

  // init data
  for (i = 0 ; i < 20 ; i++) data[i] = 4.0;

  // get sba slot
  sbaSlot = SbaSlotForCageSlot(slot);

  // for both awghr channels
  for (pin = 1 ; pin <= AWGHR_CHANS_PER_SLOT ; pin++)
  {
    // SPR 126896 - Version check was missing
    if (g_actual_fpga_rev[pin] <= AWGHR_FPGA_REV_BAD) {
      tester->DLogTestMessage(0, "Found FPGA version %d on channel %d - Skipping SyncBus test", pin, g_actual_fpga_rev[pin]);
      continue;
    }

    // load awghr waveform/markers
    awghr->LoadWaveform(slot, pin, "wave", sizeof(data) / sizeof(double), data);
    awghr->LoadMarker(slot, pin, DSPHR_MARKER_BOTH, const_cast<char *> ("wave"), sizeof(mrk) / sizeof(short), mrk);

    // for sync and async modes
    for (mode = 1 ; mode <= 2 ; mode++)
    {
      // for each sync line
      for (i = 0; i < 8; i++)
      {
        // define lines
        sbaLine = (SYNCBUS_LINE)(SYNCBUS_LINE_1+i);
        mrk1Line = (SYNCBUS_LINE)(SYNCBUS_LINE_8-i);
        mrk2Line = (SYNCBUS_LINE)(SYNCBUS_LINE_1+mrk2[i]-1);

        // setup awghr
        awghr->BoardInit(slot);
        awghr->SetDCOutput(slot, pin, 0.0);
        awghr->SetClock(slot, DSPHR_DDS_A, 50e3*(double)(i+1));
        awghr->SelectClock(slot, pin, mode == 1 ? (DSPHR_CLOCKSELECT)(DSPHR_CLOCK_SYNC_1+i) : DSPHR_CLOCK_A);
        awghr->ConnectMarker(slot, pin, DSPHR_MARKER_1, mrk1Line);
        awghr->ConnectMarker(slot, pin, DSPHR_MARKER_2, mrk2Line);

        // setup sba
        sba->BoardInit(sbaSlot);
        sba->SyncBusMasterEnable(sbaSlot, sbaLine);
        sba->SyncBusMasterDisable(sbaSlot, mrk1Line);
        sba->SyncBusSlaveEnable(sbaSlot, mrk1Line);
        sba->SyncBusMasterDisable(sbaSlot, mrk2Line);
        sba->SyncBusSlaveEnable(sbaSlot, mrk2Line);

        // reset trigger detect
        sba->ResetSyncBusTriggerDetect(sbaSlot, mrk1Line);
        sba->ResetSyncBusTriggerDetect(sbaSlot, mrk2Line);

        if (sba->IsSsba(sbaSlot))
        {  // have to connect cage syncBus to drive system syncBus
          sba->SsbiSysSyncBusMasterDisable (sbaSlot, mrk1Line);	
          sba->SsbiSysSyncBusSlaveEnable (sbaSlot, mrk1Line);	
          sba->SsbiSysSyncBusMasterDisable (sbaSlot, mrk2Line);	
          sba->SsbiSysSyncBusSlaveEnable (sbaSlot, mrk2Line);	
          sba->SsbiSysSyncBusMasterEnable (sbaSlot, sbaLine);	
          sba->SysSyncBusMasterEnable  (sbaSlot, mrk1Line, mrk1Line); 
          sba->SysSyncBusMasterEnable  (sbaSlot, mrk2Line, mrk2Line); 
          sba->SysSyncBusSlaveEnable  (sbaSlot, sbaLine); 
        }

        //sba->WaitmSec(5);
        tester->WaitmSec(50);

        // start awghr
        awghr->Start(slot, pin, (char*)"wave", (DSPHR_TRIGGERSRC)(DSPHR_TRIGGER_SYNC_1+i));    
	// July 12, 2007, Chuck Brooks, SPR 114983, The following read (the result of which is ignored) is intended to flush the previous commands 
	//   through the serial communications bus to assure that the following delay statement executes after the above Start statement has reached 
	//   the instrument.
	awghr->ReadRegister(slot, AWGHR_VER(pin), &reg);
	// July 12, 2007, Chuck Brooks, SPR 114983, The following delay assures that the instrument has fully implemented the Start statement before
	//   the execution of the SyncBusCPUTrigger statement
	tester->WaitmSec(1);

	// trigger
        sba->SyncBusCPUTrigger(sbaSlot, sbaLine);

        // stop awghr
        // sba->WaitmSec(1);
        tester->WaitmSec(50);
        awghr->Stop(slot, pin);

        sprintf(slotStr, "SyncBus %ssync line %d", (mode == 1) ? "" : "a", i+1);
        // check trigger
        BOOL mrk1 = sba->IsSyncBusTriggered(sbaSlot, mrk1Line);
        BOOL mrk2 = sba->IsSyncBusTriggered(sbaSlot, mrk2Line);
        testPassed &= tester->DLog((i == 0) ? abs(AWGHRCK_AUTONUM) : AWGHRCK_AUTONUM, slotStr, mrk1, TRUE, TRUE, U_INT, "detecting marker 1", slot, pin);
        testPassed &= tester->DLog(AUTONUM, slotStr, mrk2, TRUE, TRUE, U_INT, "detecting marker 2", slot, pin);
      }
    }
  }

  //reset boards
  awghr->BoardInit(slot,false);
  sba->BoardInit(sbaSlot);

  return testPassed;
}


//---------------------------------------------------------------------------------------------------------------------
// AwgHrRelaysTest
//---------------------------------------------------------------------------------------------------------------------
#define NUM_FILTERS     3
#define NUM_RANGES      5
#define NUM_CONNECTIONS 3
#define LEVEL           4.0

bool AwgHrRelaysTest(UINT slot)
{
  // local variables
  short                 pin, i;
  double                result;
  double                level[1]                      = {LEVEL};
  bool                  testPassed = true;
  const char*                 filterName[NUM_FILTERS]       = { "Bypass", 
                                                          "Reconstruction", 
                                                          "Noise Reduction"};
  AWGHR_FILTERTYPE      filterMap[NUM_FILTERS]        = { AWGHR_FILTER_BYPASS,
                                                          AWGHR_FILTER_RECONSTRUCTION,
                                                          AWGHR_FILTER_NOISE_REDUCTION};
  char                  slotStr[64];	
  // initial log
  tester->DLogTestTitle("AwgHR Relays");

  // setup pmu
	const DcvPmu::PmuInfo *pmu_info;
  if (g_pmu != NULL)
  {
	  if (g_pmu->init(slot) == false)
	  {	
		  tester->DLogTestMessage(0,"AwgHR AwgHrRelaysTest: Failure to Initalize PMU");
		  return false;
	  }	
	  pmu_info = g_pmu->get_pmu_info();
	  PMU_CHAN1 = pmu_info->first_channel_num;
  }
  else
  {	
	  tester->DLogTestMessage(0,"AwgHR AwgHrRelaysTest: PMU not Detected");
	  return false;
  }	
  
  g_pmu->close_relay_cal_bus(slot,PMU_CHAN1);
  g_pmu->force(slot,PMU_CHAN1,5.0,5.0,0.001,0.005,DcvPmu::ForceCurrent);
  g_pmu->set_measure_mode_voltage(slot,PMU_CHAN1,5.0);
  g_pmu->gate_on(slot, PMU_CHAN1);
  // TODO: no API finction to implement this yet
  //ovi->MeasureSetup(slot, PMU_CHAN1, VI_MODE_VOLTAGE, VI_INTERNAL, 1, SAMPLE_PERIOD_MINIMUM, SYNCBUS_LINE_1)  
  g_pmu->close_local_ground_sense(slot);
  
  // setup awghr
  awghr->SetClock(slot, DSPHR_DDS_A, 100e3);

  // check relays for both channels
  for (pin = 1 ; pin <= AWGHR_CHANS_PER_SLOT ; pin++)
  {
    // setup awghr
    level[0] = LEVEL;
    awghr->LoadWaveform(slot, pin, "wave", 1, level);
    awghr->SelectClock(slot, pin, DSPHR_CLOCK_A);
    awghr->Connect(slot, pin, AWGHR_CAL_SINGLE_ENDED_POS_LOC);

    // check filter relays
    for (i = 0 ; i < NUM_FILTERS ; i++)
    {
      // set awghr filter
      awghr->SetFilter(slot, pin, filterMap[i]);
      awghr->Start(slot, pin, (char*)"wave");
      sba->WaitmSec(5);

      // measure with pmu
	  g_pmu->measure(slot, PMU_CHAN1, &result);
      sprintf(slotStr,"Relay Filter %s", filterName[i]);
      testPassed &= tester->DLog((i == 0) ? abs(AWGHRCK_AUTONUM) : AWGHRCK_AUTONUM, slotStr, result, (LEVEL * 0.9), (LEVEL * 1.1), U_V, NULL, slot, pin);

      // stop awghr
      awghr->Stop(slot, pin);
    }

    // check gain relays
    awghr->SetFilter(slot, pin, AWGHR_FILTER_BYPASS);
    for (i = 0 ; i < NUM_RANGES ; i++)
    {
      // set awghr range
      level[0] = LEVEL / (double)(1 << i); 
      awghr->LoadWaveform(slot, pin, "wave", 1, level);
      awghr->Start(slot, pin, "wave");
      //awghr->SetDCOutput(slot, pin, level);
      sba->WaitmSec(5);

      // measure with pmu
	  g_pmu->measure(slot, PMU_CHAN1, &result);
      sprintf(slotStr,"Relay Range %.3f", (6.0/(double)(1<<i)));
      testPassed &= tester->DLog(AWGHRCK_AUTONUM, slotStr, result, (level[0] * 0.9), (level[0] * 1.1), U_V, NULL, slot, pin);

      // stop awghr
      awghr->Stop(slot, pin);
    }

    // disconnect awghr
    awghr->Disconnect(slot, pin);
  }

  // reset boards
  g_pmu->init(slot);
  awghr->BoardInit(slot,false);
  g_pmu->open_local_ground_sense(slot);//SPR:137563

  return testPassed;
}

