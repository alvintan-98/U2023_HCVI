// -------------------------------------------------------------------------
// TestScape test function file.
// ------------------------------------------------------------------------- 

//  12 May 2011 Armen Kharachtryan
//   Restored resolution parameter to all DVM setups.
//   Moved DVM setups to outside the loops, to avoid hot-switching of ranges.
//   Fixed "missing delay before DVM measurement" bug using 10mS as default

// Date     Revision Label    Engineers Name    Description of Change
// ======   ================  =================  =====================================================================
// 100407   PMOS, OSI         Kasiecki           SPR #101479 - Changed a few test limits in OVI complete, related to 105057
// 121505   PMOS              McFarland          SPR #102066 - Eliminated the open K17 four-wire resistance test.
// 122205   PMOS              McFarland          SPR #105057 - Changed the logic of the checking for using the old resistor values.
// 112205   PMOS              McFarland          SPR #105057 - Added -02 rev AA board.
// 092105   R14.0.LINTEL      McFarland          SPR #103480 - Added *10 delay time for K3, K4, K21 Continuity Test.
// 080405   PMOS              McFarland          SPR #102066 - Increased the 450 ms delay to 650 ms.  Some DVMs are really slow.
// 051705   PMOS              McFarland          SPR #99100  - Changed R21_R23_R24 from 1818K to 18K for >= rev DA boards.
// 031105   PMOS              McFarland          SPR #98168  - Added a 450 ms delay to give newer meters time to complete
//                                               a 4-wire resistance test.

#include "StdAfx.h"             // Ssba Checker includes
#include "DcvPmu.h"
#include "DcvMeter.h"

#define   RELAY_OPEN_LO     -2.5
#define   RELAY_OPEN_HI      2.5
#define   FIVE_VOLT_LO      4.75
#define   FIVE_VOLT_HI      5.25
#define   TEN_MA_LO       9e-3
#define   TEN_MA_HI       11e-3
#define   ZERO_MA_LO        -10e-6
#define   ZERO_MA_HI        100e-6

const double FIVE_MA_LO = 4.0E-03;
const double FIVE_MA_HI = 6.0E-03;

const char    *FRONT_TERM_MSG = "DVM Front Terminals Connected";
const char    *DVM_INIT_FAIL = "DVM Initialization Failed";
const char    *CAL_APP_NAME = "SBA Checker";

#ifdef OLD_DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif


const STEPREG \
K0  = ~(0x0001),   // 0x23 CAL bus relays
K1  = ~(0x0002),   // 0x23
K2  = ~(0x0004),   // 0x23
K3  = ~(0x0008),   // 0x23
K4  = ~(0x0010),   // 0x23
K5  = ~(0x0020),   // 0x23
K6  = ~(0x0040),   // 0x23
K7  = ~(0x0080),   // 0x23
K8  = ~(0x0100),   // 0x23
K9  = ~(0x0200),   // 0x23
K10 = ~(0x0400),   // 0x23
K11 = ~(0x0800),   // 0x23
K12 = ~(0x1000),   // 0x23
K13 = ~(0x2000),   // 0x23
K14 = ~(0x4000),   // 0x23
K15 = (STEPREG)~(0x8000),   // 0x23
K16 = ~(0x0001),      // 0x25 DVM bus relays
K17 = ~(0x0002),      // 0x25
K18 = ~(0x0004),      // 0x25
K19 = ~(0x0008),      // 0x25
K20 = ~(0x0010),      // 0x25
K21 = ~(0x0020),      // 0x25
K22 = ~(0x0040),      // 0x25
K23 = ~(0x0080),      // 0x25
K24 = ~(0x0100),      // 0x25
K25 = ~(0x0200),      // 0x25
K26 = ~(0x0400),      // 0x25
K27 = ~(0x0008),  // 0x24   Measure & Analog bus relays
K28 = ~(0x0004),  // 0x24
K29 = ~(0x0002),  // 0x24
K30 = ~(0x0001),  // 0x24
K31 = ~(0x0800),      // 0x25  DVM bus relays
K32 = ~(0x1000),      // 0x25
K33 = ~(0x2000),      // 0x25
K34 = ~(0x4000),      // 0x25
K35 = (STEPREG)~(0x8000),      // 0x25
ALL_CLOSED = 0x0000,
ALL_OPEN = 0xFFFF;

// 0x23
static void SetCalBusRelays(UINT slot, STEPREG busReg)
{
  sba->WriteRegister(slot,BUS_RELAY_CONTROL,busReg);
}

// 0x24
static void SetMeasureRelays(UINT slot, STEPREG reg)
{
  sba->WriteRegister(slot,MEASURE_RELAY_CONTROL,reg);
}

// 0x25
static void SetDvmAnalogBusRelays(UINT slot, STEPREG dvmReg)
{
  sba->WriteRegister(slot, DVM_RELAY_CONTROL, dvmReg);
}

#if 0
  not used
static void SetAnalogBusMeasureRelays (UINT slot, STEPREG reg)
{
  STEPREG mask = 0x0001;
  int i;
  for (i = 0 ; i < 4 ; i++)
  {
    if (reg & mask)
      sba->SetAnalogBusMeasureRelay(slot, (SBA_ANALOG_MEASURE_RELAY_SET) i, SBA_RELAY_OPEN);
    else
      sba->SetAnalogBusMeasureRelay(slot, (SBA_ANALOG_MEASURE_RELAY_SET) i, SBA_RELAY_CLOSE);
    mask <<= 1;
  }
}
#endif /* 0 - not used */

#if 0
  not used
static void SetBusRelays (UINT slot, STEPREG reg)
{
  STEPREG mask = 0x0001;
  int i;

  if (sba->IsSsba(slot))
  {
    for (i = 0 ; i < 2 ; i++)
    {
      if (reg & mask)
        sba->SetDVMRelay (slot, (SSBA_DVM_RELAY_SET) i, SBA_RELAY_OPEN);
      else
        sba->SetDVMRelay (slot, (SSBA_DVM_RELAY_SET) i, SBA_RELAY_CLOSE);
      mask <<= 1;
    }
    if ((reg & 0x0003) == 0x0003)
    {
      sba->SetDVMRelay (slot, SSBA_RELAY_HF_DVM, SBA_RELAY_OPEN);
      sba->SetDVMRelay (slot, SSBA_RELAY_LF_DVM, SBA_RELAY_OPEN);
    }
    else
    {
      sba->SetDVMRelay (slot, SSBA_RELAY_HF_DVM, SBA_RELAY_CLOSE);
      sba->SetDVMRelay (slot, SSBA_RELAY_LF_DVM, SBA_RELAY_CLOSE);
    }
  }
  else
  {
    for (i = 0 ; i < 2 ; i++)
    {
      if (reg & mask)
        sba->SetDVMRelay (slot, (SBA_DVM_RELAY_SET) i, SBA_RELAY_OPEN);
      else
        sba->SetDVMRelay (slot, (SBA_DVM_RELAY_SET) i, SBA_RELAY_CLOSE);
      mask <<= 1;
    }
  }

  for (i = 0 ; i < 14 ; i++)
  {
    if (reg & mask)
      sba->SetCalBusRelay (slot, (SBA_CAL_RELAY_SET) i, SBA_RELAY_OPEN);
    else
      sba->SetCalBusRelay (slot, (SBA_CAL_RELAY_SET) i, SBA_RELAY_CLOSE);
    mask <<= 1;
  }
}
#endif /* 0 - not used */

// A note about 4-wire resistance measurements, from here: http://www.cirris.com/testing/resistance/fourwire.html  
// Some ohmmeters have four connections; two come from the current source (sometimes called the "force" leads), 
// and two come from the voltmeter (usually called the "sense" leads). With an ohmmeter like this you can do a 
// 4-wire measurement. With four connections you choose where to connect the voltmeter so 
// you are in control over exactly what resistance you want to measure. If you connect the meter 
// directly to your DUT you will measure just the resistance of the DUT.  So one set of meter leads force a known
// current through a circuit and a second set of meter leads measures voltage across the DUT, and the resistance is V/I,
// without having to be concerned with the resistance of PCB traces.

// SPR 164359: Added the resolution parameter, because DcvMeter requires a
// valid value for this.  Too high a resolution will cause a driver error,
// too low will result in lousy measurements.
 
static void MeterMeasureOhm (double *value, BOOL fourWire, DcvMeter::Measure_Range range, double resolution)
{
  char outStr[128];
	bool status=true;

  DcvMeter::Measure_Type mode(DcvMeter::DCVM_RESISTANCE);
	if (fourWire) {
		mode = DcvMeter::DCVM_FOUR_RES;
	}
  status &= g_dcv_meter->set_meter_config(mode, range, DcvMeter::DCVM_FAST_RATE, resolution);
  if (fourWire)
  {
    // This delay was added to fix SPR 98168.  All newer Agilent DVMs need more time for this measurement.  Mark Frieswick and I 
    // didn't want to spend the time to figure out why this is.  
    // The minimum delay was found to be 350 ms, so I'm giving it 450 so we have a little margin.  D. McFarland 3/11/05
    // SPR 102066: The delay was increased from 450 to 650 ms.  Some meters still have problems even at 450.  D. McFarland 8/4/05
    // Need to look into eliminating the delay and checking measurement status to see when the measurement is ready.

		// SPR 148885:  Note that x_DcvMeter caches the settings in the call to
		// set_meter_config, and does not write the settings out to the meter
		// until the call to make_meter_measurement.  Therefore, the delay below
		// is in the wrong place.  The bug is really in x_DcvMeter.  See
		// phx_DcvMeter for a correct implementation.  The work-around is to
		// measure twice, and throw away the first measurement.  The first
		// measurement will force the cached value to be written to the meter, and
		// then the CPU delay will occur in the right place.
		g_dcv_meter->make_meter_measurement(*value, 0.0/*sim_value*/);
		tester->WaitmSec(650);
  }
	status &= g_dcv_meter->make_meter_measurement(*value, 0.0/*sim_value*/);
  if (! status)
  {
    tester->DLogFailMessage(0,0, AUTONUM, "DVM Ohm Measure Error", outStr);
    *value = 0.0;
  }
}



      double R21_R23_R24;                          // Prior to SPR# 99100, this was a const double and was initialized here.
const double R21      = 200000.0;
const double R_TOLERANCE  = 100.0;
const double R200K_TOLERANCE  = 1500.0;

// OTHER_TOLERANCES was added to correct SPR # 98841, where the R_TOLERANCE alone results in occasional false failures.  D. McFarland 
const double OTHER_TOLERANCES = 50.0;              // Other error contributors like the DVM (30 Ohms), PCB traces (??), etc.

static CCV_STATE RelayCheck(UINT ssbaSlot)
{
  char    outStr[128];

  double    prevMeasuredI;
  double    dvmMeasuredI;
  double    continuityI;
  double    dvmMeasuredOhm;
  double    ssbaMeasuredV;
  double    pmuMeasuredI;
  double    quiescentI;
  double    expectedI;
  double    min;
  double    max;
  double    pmuCompNegHiLimit;
  double    pmuCompNegLoLimit;
  double    pmuCompPosHiLimit;
  double    pmuCompPosLoLimit;

  int     meterInitialized;

  UINT    measureTime = 50;

  BOOL    passFlag = TRUE;
  const BOOL    FOUR_WIRE_OHM = TRUE;
  const BOOL    TWO_WIRE_OHM = FALSE;

  enum        PMU_COVERAGE {PMU_NONE, PMU_PARTIAL, PMU_COMPLETE} pmuCoverage;

	tester->DLogTestTitle ("SSBA Relay Tests");

  //SYS_TYPE sysType = GetSysType();

  pmuCoverage = PMU_NONE;
  int oviSlot = OviSlotForCageSlot(ssbaSlot);
  sba->BoardInit(ssbaSlot);

	const DcvPmu::PmuInfo *pmu_info;
	UINT PMU_CHAN1 = 1; // 1 for OVI, 0 for DVI
	UINT PMU_CHAN2 = 2;
	bool SYS_ASLX = false;
	if (g_pmu != NULL)
	{
		if (g_pmu->init(oviSlot) == true)
		{
			pmuCoverage = PMU_PARTIAL;

			pmu_info = g_pmu->get_pmu_info();
			PMU_CHAN1 = pmu_info->first_channel_num;
			PMU_CHAN2 = PMU_CHAN1 + 1;
			SYS_ASLX = (pmu_info->pmu_type == DcvPmu::ASL_DVI) ? true : false;
		}
		else {
			tester->DLogTestMessage(0, "SSBA Relay Test: Failure to Initalize PMU, Attempting Relay Check using DVM exclusively");
		}
	}
	else {
		tester->DLogTestMessage(0, "SSBA Relay Test: PMU not Detected, Attempting Relay Check using DVM exclusively");
	}

  //vvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvv

  // This section was added for SPR #99100.  D. McFarland  5/13/05
  // Get the revision of the SSBA board, and use the appropriate value for R21_R23_R24.
  // For board revision DA and later, series resistors R23 and R24 add up to 20K.  For the earlier boards,
  // these were two 1M ohm series resistors, adding up to 2M.  R23 and R24 are then measured
  // in parallel with R21, which is 200K.  Roger Plante is the ECO author.

  StiFlashHeader eeprom;      // By the way, you'll find class StiFlashHeader in IDrivers/Inventory/FlashHeader.h

  char version[6];            // These are a little larger than they need to be, just to be safe.
  char revision[6];
  char partNumber[10];

  // Read the EEProm contents.  Everything gets loaded into the class eeprom.
  sba->ReadEEPromHeader(ssbaSlot, eeprom);

  // Pull the version and revision out of eeprom.
  sscanf( eeprom.GetBoardVersion(),  "%5s", version );
  sscanf( eeprom.GetBoardRevision(), "%5s", revision);
  sscanf( eeprom.GetPartNumber(),    "%9s", partNumber );

  // Here's a little ugliness: 
  //  "DA" is greater than "CA"  -- Naturally, this is what you would expect.
  //  "ca" is greater than "DA"  -- Yuck, since ASCII "c" == 99, which is greater than ASCII "D", which is 68.
  if ( islower(revision[0]) ) revision[0] = toupper(revision[0]);
  if ( islower(revision[1]) ) revision[1] = toupper(revision[1]);

  // strcmp: 
  //  string1 less than string2,    returns  < 0 
  //  string1 identical to string2, returns == 0 
  //  string1 greater than string2, returns  > 0  

  R21_R23_R24  = 18181.0;                     // Newer boards use the new resistors.
  pmuCompNegHiLimit = -340.0E-6;              // Hence, the limits on one test are also different,
  pmuCompNegLoLimit = -550.0E-6;              //     but the limits were not initially changed to
  pmuCompPosHiLimit = 540.0E-6;               //     reflect this when the DVM is not preset.
  pmuCompPosLoLimit = 340.0E-6;               //     SPR #101479

  // Older boards had the 2M resistor: 

  if ( strcmp( partNumber, "974-0021" ) == 0 )    // SPR # 105057
    if ( strcmp( version, "00" ) == 0 ) 
      if ( strcmp( revision, "DA" ) < 0 )         // Is revision earlier than "DA"?                 // SPR #  99100
        R21_R23_R24  = 181818.0;                  // OLD Rev before DA board   -- 2M  in parallel with 200K == 1818.181K

  if ( strcmp( partNumber, "974-0026" ) == 0 )       // SPR # 105057
    if ( (strcmp( version, "01" ) == 0) || (strcmp( version, "09" ) == 0) ) 
      if ( strcmp( revision, "DA" ) < 0 )         // Is revision earlier than "DA"?                 // SPR #  99100
        R21_R23_R24  = 181818.0;                  // Rev before DA board   -- 2M  in parallel with 200K == 1818.181K

  //^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

  meterInitialized = InitializeMeter();
  char metermsg[128];
  if (meterInitialized != 1)
  {
    if (meterInitialized==-1)
    {
			tester->DLogFailMessage(ssbaSlot,0,AUTONUM,
				FRONT_TERM_MSG, "Please set the DVM to use the rear terminals.");
			g_passFlag = FALSE;
			return CCV_ABORTED;
    }
    if (pmuCoverage == PMU_PARTIAL)
    {
      if(meterInitialized==-1)
        strcat(metermsg," Using PMU exclusively.");
      else
        strcpy(metermsg,"DVM Not Detected, Using PMU exclusively");
      pmuCoverage = PMU_COMPLETE;
    }
    else
    {
			tester->DLogFailMessage(ssbaSlot,0,AUTONUM,
				"Cannot Perform Relay Test", "Neither PMU nor DVM available in system.");
			g_passFlag = FALSE;
			return CCV_ABORTED;
    }
  }
  else
    strcpy(metermsg,"Meter found and initialized");

  passFlag &= tester->DLog(SSBA_AUTONUM, metermsg, meterInitialized, 0, 1, U_INT, NULL, ssbaSlot, 0);

  // NOTE TO SELF: I need to find out about the meter support...
  // if the meter exists, use it for relay checking
  if (meterInitialized == 1)
  {
    // Close path for 4 wire ohm test K0, K1, K16, K17, K18, K19, K21, K22
    // test for 200K || 2M (or 20K), 181818 (or 18181) Ohms +/- (R_TOLERANCE + OTHER_TOLERANCES) Ohms

    SetCalBusRelays(ssbaSlot, (K0 & K1));
    SetDvmAnalogBusRelays(ssbaSlot,(STEPREG) (K16 & K17 & K18 & K19 & K21 & K22));
    tester->WaitmSec(measureTime);
    MeterMeasureOhm(&dvmMeasuredOhm, FOUR_WIRE_OHM, DcvMeter::DCVM_100K_OHM, 0.1);
    min = R21_R23_R24 - (R_TOLERANCE + OTHER_TOLERANCES);
    max = R21_R23_R24 + (R_TOLERANCE + OTHER_TOLERANCES);
		// 20020000
    passFlag &= tester->DLog(SSBA_AUTONUM, "DVM 4-Wire Ohm Test",dvmMeasuredOhm,min,max,U_kOhms, "Closed Relays K0 & K1 & K16 & K17 & K18 & K19 & K21 & K22", ssbaSlot, 0);

    // Open K22, test for 200K || 2M (or 20K), 181818 (or 18181) Ohms +/- (R_TOLERANCE + OTHER_TOLERANCES) Ohms
    SetDvmAnalogBusRelays(ssbaSlot,(K16 & K17 & K18 & K19 & K21));
    tester->WaitmSec(measureTime);
    MeterMeasureOhm(&dvmMeasuredOhm, FOUR_WIRE_OHM, DcvMeter::DCVM_1M_OHM, 10.0);
    MeterMeasureOhm(&dvmMeasuredOhm, FOUR_WIRE_OHM, DcvMeter::DCVM_1M_OHM, 1.0);
    min = R21 - R200K_TOLERANCE;
    max = R21 + R200K_TOLERANCE;
		// 20030000
    passFlag &= tester->DLog(SSBA_AUTONUM, "Relay K22 Open",dvmMeasuredOhm,min,max,U_kOhms, "Closed Relays K0 & K1 & K16 & K17 & K18 & K19 & K21", ssbaSlot, 0);

    // Open K21	test using 4 wire ohm measurement.
    SetCalBusRelays(ssbaSlot, (K0 & K1));
    SetDvmAnalogBusRelays(ssbaSlot,(STEPREG) (K16 & K17 & K18 & K19 & K22));
    tester->WaitmSec(measureTime);
    MeterMeasureOhm(&dvmMeasuredOhm, FOUR_WIRE_OHM, DcvMeter::DCVM_100K_OHM, 0.1);
    min = 19.5e3;
    max = 20.5e3;
    sprintf(outStr,"Relay K21 Open");
    // New TestID as a result of the changed test to a 2 wire test from SPR 170499
    passFlag &= tester->DLog(330000, outStr,dvmMeasuredOhm,min,max,U_kOhms, "Closed Relays K0 & K1 & K16 & K17 & K18 & K19 & K22", ssbaSlot, 0);

    // use 2-wire ohms, test relays K8, K9, K10 & K11
    // start by measuring 0 ohms throu K8 & k10
    SetCalBusRelays(ssbaSlot, K8 & K10);
    SetMeasureRelays(ssbaSlot, ALL_OPEN);
    SetDvmAnalogBusRelays(ssbaSlot, K17 & K18);
    tester->WaitmSec(measureTime);
    MeterMeasureOhm(&dvmMeasuredOhm, TWO_WIRE_OHM, DcvMeter::DCVM_10_OHM, 0.01);
    min = -1.0, max = 10.0;
    sprintf(outStr,"Measure Continuity K17->K8->K10->K18, DVM 2-Wire Ohm, %.2lf",dvmMeasuredOhm);
    // Make sure TestIDs are unchanged as a result of the removed tests from SPR 170499
    passFlag &= tester->DLog(100000, outStr,dvmMeasuredOhm,min,max,U_kOhms, "Closed Relays K8, K10, K17, K18", ssbaSlot, 0); 

    // open K8, measure OVLD
    SetCalBusRelays(ssbaSlot, K10);
    tester->WaitmSec(measureTime);
    MeterMeasureOhm(&dvmMeasuredOhm, TWO_WIRE_OHM, DcvMeter::DCVM_100M_OHM, 1000.0);
    min = 9.0E+37, max = 1.0E+38;
    sprintf(outStr,"Relay K8 Open, DVM 2-Wire Ohm, %.2le",dvmMeasuredOhm);
    passFlag &= tester->DLog(SSBA_AUTONUM, outStr,dvmMeasuredOhm,min,max,U_kOhms, "Closed Relays K10, K17, K18", ssbaSlot, 0);

    // open K10, measure OVLD
    SetCalBusRelays(ssbaSlot, K8);
    tester->WaitmSec(measureTime);
    MeterMeasureOhm(&dvmMeasuredOhm, TWO_WIRE_OHM, DcvMeter::DCVM_100M_OHM, 1000.0);
    min = 9.0E+37, max = 1.0E+38;
    sprintf(outStr,"Relay K10 Open, DVM 2-Wire Ohm, %.2le",dvmMeasuredOhm);
    passFlag &= tester->DLog(SSBA_AUTONUM, outStr,dvmMeasuredOhm,min,max,U_kOhms, "Closed Relays K10, K17, K18", ssbaSlot, 0);

    // form path K8->K1->K11->K9->K0->K17, measure continuity
    SetCalBusRelays(ssbaSlot, (K0 & K1 & K9 & K11));
    SetMeasureRelays(ssbaSlot, ALL_OPEN);
    SetDvmAnalogBusRelays(ssbaSlot, (K17 & K18));
    tester->WaitmSec(measureTime);
    MeterMeasureOhm(&dvmMeasuredOhm, TWO_WIRE_OHM, DcvMeter::DCVM_10_OHM, 0.00001);
    min = -1.0, max = 10.0;
    sprintf(outStr,"Measure Continuity K18->K1->K11->K9->K0->K17, DVM 2-Wire Ohm, %.2lf",dvmMeasuredOhm);
    passFlag &= tester->DLog(SSBA_AUTONUM, outStr,dvmMeasuredOhm,min,max,U_kOhms, "Closed Relays K0, K1, K9, K11, K17, K18", ssbaSlot, 0);

    // open relay K0, measure > 50Mohm
    SetCalBusRelays(ssbaSlot, (K1 & K9 & K11));
    SetMeasureRelays(ssbaSlot, ALL_OPEN);
    SetDvmAnalogBusRelays(ssbaSlot, (K17 & K18));
    tester->WaitmSec(measureTime);
    MeterMeasureOhm(&dvmMeasuredOhm, TWO_WIRE_OHM, DcvMeter::DCVM_100M_OHM, 1000.0);
    min = 50e6, max = 1.0E+38;
    sprintf(outStr,"Relay K0 open, DVM 2-Wire Ohm"); // path K8->K1->K11->K9->(open)->K17
    // New TestID as a result of the changed test to a 2 wire test from SPR 170499
    passFlag &= tester->DLog(290000, outStr,dvmMeasuredOhm,min,max,U_MOhms, "Closed Relays K1, K9, K11, K17, K18", ssbaSlot, 0);
	
    // close relay K1, open relay K1, measure > 50Mohm
    SetCalBusRelays(ssbaSlot, (K0 & K9 & K11));
    SetMeasureRelays(ssbaSlot, ALL_OPEN);
    SetDvmAnalogBusRelays(ssbaSlot, (K17 & K18));
    tester->WaitmSec(measureTime);
    MeterMeasureOhm(&dvmMeasuredOhm, TWO_WIRE_OHM, DcvMeter::DCVM_100M_OHM, 1000.0);
    min = 50e6, max = 1.0E+38;
    sprintf(outStr,"Relay K1 open, DVM 2-Wire Ohm"); // path K8-> (open) ->K11->K9->K0->K17
    // New TestID as a result of the changed test to a 2 wire test from SPR 170499
    passFlag &= tester->DLog(300000, outStr,dvmMeasuredOhm,min,max,U_MOhms, "Closed Relays K0, K9, K11, K17, K18", ssbaSlot, 0);

    // Open K17 test using 2 wire ohm measurement.
    SetCalBusRelays(ssbaSlot, (K0 & K1 & K9 & K11));
    SetMeasureRelays(ssbaSlot, ALL_OPEN);
    SetDvmAnalogBusRelays(ssbaSlot, (K18 & K21));
    tester->WaitmSec(measureTime*10);
    MeterMeasureOhm(&dvmMeasuredOhm, TWO_WIRE_OHM, DcvMeter::DCVM_100M_OHM, 1000.0);
    min = 50e6, max = 1.0E+38;
    sprintf(outStr,"Relay K17 Open, DVM 2-Wire Ohm");
    // New TestID as a result of the changed test to a 2 wire test from SPR 170499
    passFlag &= tester->DLog(310000, outStr,dvmMeasuredOhm,min,max,U_kOhms, "Closed Relays K0 & K1 & K9 & K11 & K18 & K21", ssbaSlot, 0);

    // Open K18	test using 2 wire ohm measurement.
    SetDvmAnalogBusRelays(ssbaSlot, (K17 & K21));
    tester->WaitmSec(measureTime*10);
    MeterMeasureOhm(&dvmMeasuredOhm, TWO_WIRE_OHM, DcvMeter::DCVM_100M_OHM, 1000.0);
    min = 50e6, max = 1.0E+38;
    sprintf(outStr,"Relay K18 Open, DVM 2-Wire Ohm");
    // New TestID as a result of the changed test to a 2 wire test from SPR 170499
    passFlag &= tester->DLog(320000, outStr,dvmMeasuredOhm,min,max,U_kOhms, "Closed Relays K0 & K1 & K9 & K11 & K17 & K21", ssbaSlot, 0);

    // open relay K9, measure OVLD
    SetCalBusRelays(ssbaSlot, (K0 & K1 & K11));
    SetDvmAnalogBusRelays(ssbaSlot, (K17 & K18));
    tester->WaitmSec(measureTime);
    MeterMeasureOhm(&dvmMeasuredOhm, TWO_WIRE_OHM, DcvMeter::DCVM_100M_OHM, 1000.0);
    min = 50e6, max = 1.0E+38;
    sprintf(outStr,"Relay K9 Open, DVM 2-Wire Ohm, %.2le",dvmMeasuredOhm);
    // Make sure TestIDs are unchanged as a result of the removed tests from SPR 170499
    passFlag &= tester->DLog(140000, outStr,dvmMeasuredOhm,min,max,U_kOhms, "Closed Relays K0, K1, K11, K17, K18", ssbaSlot, 0);

    // open relay K11, close K9, measure OVLD
    SetCalBusRelays(ssbaSlot, (K0 & K1 & K9));
    tester->WaitmSec(measureTime);
    MeterMeasureOhm(&dvmMeasuredOhm, TWO_WIRE_OHM, DcvMeter::DCVM_100M_OHM, 1000.0);
    min = 50e6, max = 1.0E+38;
    sprintf(outStr,"Relay K11 Open, DVM 2-Wire Ohm, %.2le",dvmMeasuredOhm);
    passFlag &= tester->DLog(SSBA_AUTONUM, outStr,dvmMeasuredOhm,min,max,U_kOhms, "Closed Relays K0, K1, K9, K17, K18", ssbaSlot, 0);

    // Use DMM in current mode to test continuity through 
    // K12, K13, K14, K15, K27, K28, K29, K30

    // Set up current path through K30->K10->K20->DMM->K17->K14
    g_dcv_meter->set_meter_config(DcvMeter::DCVM_CURRENT_DC, DcvMeter::DCVM_100_MILLI_I, DcvMeter::DCVM_FAST_RATE, 1e-6);
    tester->WaitmSec(10);
    SetCalBusRelays(ssbaSlot, K10 & K14);
    SetMeasureRelays(ssbaSlot, K30);
    SetDvmAnalogBusRelays(ssbaSlot, K17 & K20);
    ssbaMeasuredV=sba->PowerSupplyLevel(ssbaSlot, POWER_SUPPLY_P5V);
    tester->WaitmSec(measureTime);
    sprintf(outStr,"Measure Voltage PS +5V");
    passFlag &= tester->DLog(SSBA_AUTONUM, outStr,ssbaMeasuredV,FIVE_VOLT_LO,FIVE_VOLT_HI,U_V, "", ssbaSlot, 0);
    g_dcv_meter->make_meter_measurement(dvmMeasuredI);
    continuityI = dvmMeasuredI;
    sprintf(outStr,"Measure Continuity K30->K10->K20->DMM->K17->K14, DVM Current Measure");
    passFlag &= tester->DLog(SSBA_AUTONUM, outStr,dvmMeasuredI,FIVE_MA_LO,FIVE_MA_HI,U_mA, "Closed Relays K10, K14, K17, K20, K30", ssbaSlot, 0);

    // open K30, test 0mA flowing
    SetMeasureRelays(ssbaSlot, ALL_OPEN);
    tester->WaitmSec(measureTime);
    g_dcv_meter->make_meter_measurement(dvmMeasuredI);
    sprintf(outStr,"Relay K30 Open, DVM Current Measure");
    passFlag &= tester->DLog(SSBA_AUTONUM, outStr,dvmMeasuredI-continuityI,-FIVE_MA_HI,-FIVE_MA_LO,U_mA, "Closed Relays K10, K14, K20", ssbaSlot, 0);

    // open K20, close K30
    SetMeasureRelays(ssbaSlot, K30);
    SetDvmAnalogBusRelays(ssbaSlot, K14 & K17);
    tester->WaitmSec(measureTime);
    g_dcv_meter->make_meter_measurement(dvmMeasuredI);
    sprintf(outStr,"Relay K20 Open, DVM Current Measure");
    passFlag &= tester->DLog(SSBA_AUTONUM, outStr,dvmMeasuredI-continuityI,-FIVE_MA_HI,-FIVE_MA_LO,U_mA, "Closed Relays K10, K14, K30", ssbaSlot, 0);

    // open K14, close K20
    SetCalBusRelays(ssbaSlot, K10);
    SetDvmAnalogBusRelays(ssbaSlot, K17 & K20);
    tester->WaitmSec(measureTime);
    g_dcv_meter->make_meter_measurement(dvmMeasuredI);
    sprintf(outStr,"Relay K14 Open, DVM Current Measure");
    passFlag &= tester->DLog(SSBA_AUTONUM, outStr,dvmMeasuredI-continuityI,-FIVE_MA_HI,-FIVE_MA_LO,U_mA, "Closed Relays K10, K17, K20, K30", ssbaSlot, 0);

    // Set up current path through K30->K10->K20->DMM->K17->K0->K15 
    SetCalBusRelays(ssbaSlot, K0 & K10 & K15);
    SetMeasureRelays(ssbaSlot, K30);
    SetDvmAnalogBusRelays(ssbaSlot, K17 & K20);
    tester->WaitmSec(measureTime);
    g_dcv_meter->make_meter_measurement(dvmMeasuredI);
    continuityI = dvmMeasuredI;
    sprintf(outStr,"Measure Continuity K30->K10->K20->DMM->K17->K0->K15, DVM Current Measure");
    passFlag &= tester->DLog(SSBA_AUTONUM, outStr,dvmMeasuredI,FIVE_MA_LO,FIVE_MA_HI,U_mA, "Closed Relays K0, K10, K15, K17, K20, K30", ssbaSlot, 0);

    // open K15
    SetCalBusRelays(ssbaSlot, K0 & K10);
    SetDvmAnalogBusRelays(ssbaSlot, K17 & K20);
    tester->WaitmSec(measureTime);
    g_dcv_meter->make_meter_measurement(dvmMeasuredI);
    sprintf(outStr,"Relay K15 Open, DVM Current Measure");
    passFlag &= tester->DLog(SSBA_AUTONUM, outStr,dvmMeasuredI-continuityI,-FIVE_MA_HI,-FIVE_MA_LO,U_mA, "Closed Relays K0, K10, K15, K17, K20, K30", ssbaSlot, 0);

    // Set up current path through K29->K11->K13->K27->K28->K12->K20->K17->K14 
    // Test relays K12, K13, K27, K28, K29
    SetCalBusRelays(ssbaSlot, K11 & K12 & K13 & K14);
    SetMeasureRelays(ssbaSlot, K27 & K28 & K29);
    SetDvmAnalogBusRelays(ssbaSlot, K17 & K20);
    tester->WaitmSec(measureTime);
    g_dcv_meter->make_meter_measurement(dvmMeasuredI);
    continuityI = dvmMeasuredI;
    sprintf(outStr,"Measure Continuity K29->K11->K13->K27->K28->K12->K20->K17->K14, DVM Current Measure");
    passFlag &= tester->DLog(SSBA_AUTONUM, outStr,dvmMeasuredI,FIVE_MA_LO,FIVE_MA_HI,U_mA, "Closed Relays K11 K12 K13 K14 K17 K20 K27 K28 K29", ssbaSlot, 0);

    // Open K29
    SetMeasureRelays(ssbaSlot, K27 & K28);
    tester->WaitmSec(measureTime);
    g_dcv_meter->make_meter_measurement(dvmMeasuredI);
    sprintf(outStr,"Relay K29 Open, DVM Current Measure");
    passFlag &= tester->DLog(SSBA_AUTONUM, outStr,dvmMeasuredI-continuityI,-FIVE_MA_HI,-FIVE_MA_LO,U_mA, "Closed Relays K11 K12 K13 K14 K17 K20 K27 K28", ssbaSlot, 0);

    // Open K28, close K29
    SetMeasureRelays(ssbaSlot, K27 & K29);
    tester->WaitmSec(measureTime);
    g_dcv_meter->make_meter_measurement(dvmMeasuredI);
    sprintf(outStr,"Relay K28 Open, DVM Current Measure");
    passFlag &= tester->DLog(SSBA_AUTONUM, outStr,dvmMeasuredI-continuityI,-FIVE_MA_HI,-FIVE_MA_LO,U_mA, "Closed Relays K11 K12 K13 K14 K17 K20 K27 K29", ssbaSlot, 0);

    // Open K27, close K28
    SetMeasureRelays(ssbaSlot, K28 & K29);
    tester->WaitmSec(measureTime);
    g_dcv_meter->make_meter_measurement(dvmMeasuredI);
    sprintf(outStr,"Relay K27 Open, DVM Current Measure");
    passFlag &= tester->DLog(SSBA_AUTONUM, outStr,dvmMeasuredI-continuityI,-FIVE_MA_HI,-FIVE_MA_LO,U_mA, "Closed Relays K11 K12 K13 K14 K17 K20 K28 K29", ssbaSlot, 0);

    // Open K12, close K27
    SetCalBusRelays(ssbaSlot, K11 & K13 & K14);
    SetMeasureRelays(ssbaSlot, K27 & K28 & K29);
    tester->WaitmSec(measureTime);
    g_dcv_meter->make_meter_measurement(dvmMeasuredI);
    sprintf(outStr,"Relay K12 Open, DVM Current Measure");
    passFlag &= tester->DLog(SSBA_AUTONUM, outStr,dvmMeasuredI-continuityI,-FIVE_MA_HI,-FIVE_MA_LO,U_mA, "Closed Relays K11 K13 K14 K17 K20 K27 K28 K29", ssbaSlot, 0);

    // Open K13, close K12
    SetCalBusRelays(ssbaSlot, K11 & K12 & K14);
    tester->WaitmSec(measureTime);
    g_dcv_meter->make_meter_measurement(dvmMeasuredI);
    sprintf(outStr,"Relay K13 Open, DVM Current Measure");
    passFlag &= tester->DLog(SSBA_AUTONUM, outStr,dvmMeasuredI-continuityI,-FIVE_MA_HI,-FIVE_MA_LO,U_mA, "Closed Relays K11 K12 K14 K17 K20 K27 K28 K29", ssbaSlot, 0);
  }

  // if there is a PMU in the system, perform at least partial coverage
  if ((pmuCoverage >= PMU_PARTIAL) && (SYS_ASLX == false))
  {
    // connect PMU ch1 to CAL bus Force High and Low
    // force 16V, 80 uA through the 200K Ohm resistor
    // close K3, K4 and K21
    // This test requires POKE paddle card with short to ground 
    //   through CAL Sense HI and LO
    // (corresponds to OVI Partial #1)
    const char * PmuPartialTestName = "SSBA_CK PMU Partial Relay Test";
    tester->DLogTestTitle (PmuPartialTestName);

	g_pmu->gate_off(oviSlot, PMU_CHAN1);
	g_pmu->close_local_ground_sense(oviSlot);
	g_pmu->close_relay_cal_bus(oviSlot, PMU_CHAN1);
	g_pmu->force(oviSlot, PMU_CHAN1, 16.0, 16.0, 1.0e-3, 1.0e-3, DcvPmu::ForceVoltage);
	g_pmu->set_measure_mode_current(oviSlot, PMU_CHAN1, 1.0e-3);

    SetCalBusRelays(ssbaSlot, (K3 & K4));
    SetMeasureRelays(ssbaSlot, ALL_OPEN);
    SetDvmAnalogBusRelays(ssbaSlot, K21);
    WaitmSec (measureTime*10);                // SPR #103480  added *10, code was failing in LINTEL
	g_pmu->gate_on(oviSlot, PMU_CHAN1);
    WaitmSec (measureTime*10);                // SPR #103480  added *10, code was failing in LINTEL
	g_pmu->measure(oviSlot, PMU_CHAN1, &pmuMeasuredI);
    prevMeasuredI = pmuMeasuredI;
    passFlag &= tester->DLog(SSBA_AUTONUM, "PMU Partial Test:  K3, K4, K21 Continuity Test",pmuMeasuredI,60.0E-6,100.0E-6,U_uA, "Closed Relay K3, K4, K21", ssbaSlot, 0);

    // open K3
    SetCalBusRelays(ssbaSlot, K4);
    WaitmSec (measureTime);
	g_pmu->measure(oviSlot, PMU_CHAN1, &pmuMeasuredI);
    passFlag &= tester->DLog(SSBA_AUTONUM, "Relay K3 Open",pmuMeasuredI-prevMeasuredI,-100.0E-6,-60.0E-6,U_uA, "Closed Relay K4, K21", ssbaSlot, 0);

    // open K4, close K3
    SetCalBusRelays(ssbaSlot, K3);
    WaitmSec (measureTime);
	g_pmu->measure(oviSlot, PMU_CHAN1, &pmuMeasuredI);
    passFlag &= tester->DLog(SSBA_AUTONUM, "Relay K4 Open",pmuMeasuredI-prevMeasuredI,-100.0E-6,-60.0E-6,U_uA, "Closed Relay K3, K21", ssbaSlot, 0);

    // open K21, close K3
    SetCalBusRelays(ssbaSlot, (K3 & K4));
    SetDvmAnalogBusRelays(ssbaSlot, ALL_OPEN);
    WaitmSec (measureTime);
	g_pmu->measure(oviSlot, PMU_CHAN1, &pmuMeasuredI);
		// 21040000
    passFlag &= tester->DLog(SSBA_AUTONUM, "Relay K21 Open",pmuMeasuredI-prevMeasuredI,-100.0E-6,-60.0E-6,U_uA, "Closed Relay K3, K4", ssbaSlot, 0);
    // Clean up - open all the cal bus relays, all measure and DVM analog bus relays should be open already
    SetCalBusRelays(ssbaSlot, ALL_OPEN);
  }

  if (pmuCoverage == PMU_COMPLETE)
  {
    const char * pmuCompleteTestName = "SSBA_CK PMU Complete Relay Test";
    tester->DLogTestTitle (pmuCompleteTestName);
  }

  // perform remainder of relay tests using PMU
  if ((pmuCoverage == PMU_COMPLETE) && (SYS_ASLX == false))
  {
    // connect PS through to CAL Force HI, measure I with PMU
    // test relays K0, K8, K9, K10, K29, K30  
    // (corresponds to OVI Complete #1)

    // test through PS->K30->K10->K4->PMU
	g_pmu->gate_off(oviSlot, PMU_CHAN1);
	g_pmu->close_local_ground_sense(oviSlot);
	g_pmu->close_relay_cal_bus(oviSlot, PMU_CHAN1);
	g_pmu->force(oviSlot, PMU_CHAN1, 0.0, 1.0, 20.0e-3, 20.0e-3, DcvPmu::ForceVoltage);
    SetCalBusRelays(ssbaSlot, (K4 & K10));
    SetMeasureRelays(ssbaSlot, K30);
    SetDvmAnalogBusRelays(ssbaSlot, ALL_OPEN);
	g_pmu->gate_on(oviSlot, PMU_CHAN1);
    WaitmSec (measureTime);
    ssbaMeasuredV=sba->PowerSupplyLevel(ssbaSlot, POWER_SUPPLY_P5V);
    passFlag &= tester->DLog(SSBA_AUTONUM, "5V Supply, SSBA Measured",ssbaMeasuredV,4.75,5.25,U_V, "", ssbaSlot, 0);
	g_pmu->measure(oviSlot, PMU_CHAN1, &pmuMeasuredI);
    prevMeasuredI = pmuMeasuredI;
    passFlag &= tester->DLog(SSBA_AUTONUM, "PMU Complete:  K30, K10, K4 Continuity Test",pmuMeasuredI,-6.0E-3,-4.0E-3,U_mA, "Closed Relay K4, K10, K30", ssbaSlot, 0);

    // open relay K30
    SetMeasureRelays(ssbaSlot, ALL_OPEN);
    WaitmSec (measureTime);
	g_pmu->measure(oviSlot, PMU_CHAN1, &pmuMeasuredI);
    passFlag &= tester->DLog(SSBA_AUTONUM, "Relay K30 Open",pmuMeasuredI-prevMeasuredI,4.0E-3,6.0E-3,U_mA, "Closed Relay K4, K10", ssbaSlot, 0);

    // open relay K10, close K30
    SetCalBusRelays(ssbaSlot, K4);
    SetMeasureRelays(ssbaSlot, K30);
    WaitmSec (measureTime);
	g_pmu->measure(oviSlot, PMU_CHAN1, &pmuMeasuredI);
    passFlag &= tester->DLog(SSBA_AUTONUM, "Relay K10 Open",pmuMeasuredI-prevMeasuredI,4.0E-3,6.0E-3,U_mA, "Closed Relay K4, K30", ssbaSlot, 0);

    // now test through K29->K9->K0->K10->K4->PMU
    SetCalBusRelays(ssbaSlot, (K0 & K4 & K8 & K9 & K10));
    SetMeasureRelays(ssbaSlot, K29);
    SetDvmAnalogBusRelays(ssbaSlot, ALL_OPEN);
    WaitmSec (measureTime);
	g_pmu->measure(oviSlot, PMU_CHAN1, &pmuMeasuredI);
    prevMeasuredI = pmuMeasuredI;
    passFlag &= tester->DLog(SSBA_AUTONUM, "PMU Complete:  K29, K9, K0, K8, K10, K4 Continuity Test",pmuMeasuredI,-6.0E-3,-4.0E-3,U_mA, "Closed Relay K0, K4, K8, K9, K10", ssbaSlot, 0);

    // open K29
    SetMeasureRelays(ssbaSlot, ALL_OPEN);
    WaitmSec (measureTime);
	g_pmu->measure(oviSlot, PMU_CHAN1, &pmuMeasuredI);
    passFlag &= tester->DLog(SSBA_AUTONUM, "Relay K29 Open",pmuMeasuredI-prevMeasuredI,4.0E-3,6.0E-3,U_mA, "Closed Relay K0, K4, K8, K9, K10", ssbaSlot, 0);

    // open K9, close K29
    SetCalBusRelays(ssbaSlot, (K0 & K4 & K8 & K10));
    SetMeasureRelays(ssbaSlot, K29);
    WaitmSec (measureTime);
	g_pmu->measure(oviSlot, PMU_CHAN1, &pmuMeasuredI);
    passFlag &= tester->DLog(SSBA_AUTONUM, "Relay K9 Open",pmuMeasuredI-prevMeasuredI,4.0E-3,6.0E-3,U_mA, "Closed Relay K0, K4, K8, K10, K29", ssbaSlot, 0);

    // open K0, close K9
    SetCalBusRelays(ssbaSlot, (K4 & K8 & K9 & K10));
    WaitmSec (measureTime);
	g_pmu->measure(oviSlot, PMU_CHAN1, &pmuMeasuredI);
    passFlag &= tester->DLog(SSBA_AUTONUM, "Relay K0 Open",pmuMeasuredI-prevMeasuredI,4.0E-3,6.0E-3,U_mA, "Closed Relay K4, K8, K9, K10, K29", ssbaSlot, 0);

    // open K8, close K0
    SetCalBusRelays(ssbaSlot, (K0 & K4 & K9 & K10));
    WaitmSec (measureTime);
	g_pmu->measure(oviSlot, PMU_CHAN1, &pmuMeasuredI);
    passFlag &= tester->DLog(SSBA_AUTONUM, "Relay K8 Open",pmuMeasuredI-prevMeasuredI,4.0E-3,6.0E-3,U_mA, "Closed Relay K0, K4, K9, K10, K29", ssbaSlot, 0);
  }

  if (pmuCoverage == PMU_COMPLETE)
  {
    // use analog bus line 1, force voltage through path K30->K29->K11->K1->(K21||K22)->K14->GND
    // use analog bus line 3, force voltage to make differential across 1K Ohm resistor == 0.0
    // Corresponds to OVI Complete #2
    // test relays K1, K11, K14, K21, K22, K29, K30

	g_pmu->gate_off(oviSlot, PMU_CHAN1);
	g_pmu->gate_off(oviSlot, PMU_CHAN2);
	g_pmu->close_local_ground_sense(oviSlot);
	g_pmu->open_relay_cal_bus(oviSlot, PMU_CHAN1);
	g_pmu->force(oviSlot, PMU_CHAN1, 0.0, 10.0, 1e-3, 1e-3, DcvPmu::ForceVoltage);
	g_pmu->force(oviSlot, PMU_CHAN2, 0.0, 10.0, 1e-3, 1e-3, DcvPmu::ForceVoltage);
	g_pmu->close_relay_analog_bus_hi(oviSlot, PMU_CHAN1, 1); // force
	g_pmu->close_relay_analog_bus_hi(oviSlot, PMU_CHAN1, 2); // sense
	g_pmu->close_relay_analog_bus_hi(oviSlot, PMU_CHAN2, 3); // force
	g_pmu->close_relay_analog_bus_hi(oviSlot, PMU_CHAN2, 4); // sense
    ssbaMeasuredV=sba->PowerSupplyLevel(ssbaSlot, POWER_SUPPLY_ABI);
 	g_pmu->force(oviSlot, PMU_CHAN1, 8.0, 10.0, 1e-3, 1e-3, DcvPmu::ForceVoltage);
	g_pmu->force(oviSlot, PMU_CHAN2, 8.0, 10.0, 1e-3, 1e-3, DcvPmu::ForceVoltage);
	g_pmu->set_measure_mode_current(oviSlot, PMU_CHAN1, 1e-3);
    SetCalBusRelays(ssbaSlot, ALL_OPEN);
    SetMeasureRelays(ssbaSlot, (K28 & K29 & K30));
    SetDvmAnalogBusRelays(ssbaSlot, ALL_OPEN);
	g_pmu->gate_on(oviSlot, PMU_CHAN1);
	g_pmu->gate_on(oviSlot, PMU_CHAN2);
    WaitmSec (measureTime*5);  // wait 5 times longer for current flow to settle
	g_pmu->measure_average(oviSlot, PMU_CHAN1, 10, 0, &quiescentI);

    expectedI = 8.0/18181.82;                           // SPR101479 - change in resistors noted with SPR105057, was 181818.2 before
    sprintf(outStr,"Quiescent %le",quiescentI);
    passFlag &= tester->DLog(SSBA_AUTONUM,"Quiescent Current Test",quiescentI/expectedI,0.01,0.5,U_NULL,outStr, ssbaSlot, 0);
    ssbaMeasuredV=sba->PowerSupplyLevel(ssbaSlot, POWER_SUPPLY_ABI);
    passFlag &= tester->DLog(SSBA_AUTONUM,"SSBA Measured Voltage Test",ssbaMeasuredV,7.2,8.8,U_V, "", ssbaSlot, 0);

    SetCalBusRelays(ssbaSlot, (K1 & K11 & K14));
    SetDvmAnalogBusRelays(ssbaSlot, (K21 & K22));
	g_pmu->gate_on(oviSlot, PMU_CHAN1);
	g_pmu->gate_on(oviSlot, PMU_CHAN2);
    WaitmSec (measureTime*5);
	g_pmu->measure_average(oviSlot, PMU_CHAN1, 10, 0, &pmuMeasuredI);
	pmuMeasuredI -= quiescentI;
    prevMeasuredI = pmuMeasuredI;
    passFlag &= tester->DLog(SSBA_AUTONUM, "PMU Complete:  K30,K29,K11,K1,(K21||K22),K14 Continuity Test",pmuMeasuredI,pmuCompPosLoLimit,pmuCompPosHiLimit,U_uA, "Closed Relay K0, K1, K8, K9, K11, K14, K21, K22", ssbaSlot, 0);

    // open K1
    SetCalBusRelays(ssbaSlot, (K11 & K14));
    WaitmSec (measureTime*5);
	g_pmu->measure_average(oviSlot, PMU_CHAN1, 10, 0, &pmuMeasuredI);
	pmuMeasuredI -= quiescentI;
    passFlag &= tester->DLog(SSBA_AUTONUM, "Relay K1 Open",pmuMeasuredI-prevMeasuredI,pmuCompNegLoLimit,pmuCompNegHiLimit,U_uA, "Closed Relay K11, K14, K21, K22, K29, K30", ssbaSlot, 0);

    // open K11, close K1
    SetCalBusRelays(ssbaSlot, (K1 & K14));
    WaitmSec (measureTime*5);
	g_pmu->measure_average(oviSlot, PMU_CHAN1, 10, 0, &pmuMeasuredI);
	pmuMeasuredI -= quiescentI;
    passFlag &= tester->DLog(SSBA_AUTONUM, "Relay K11 Open",pmuMeasuredI-prevMeasuredI,pmuCompNegLoLimit,pmuCompNegHiLimit,U_uA, "Closed Relay K1, K14, K21, K22, K29, K30", ssbaSlot, 0);

    // open K14, close K11
    SetCalBusRelays(ssbaSlot, (K1 & K11));
    WaitmSec (measureTime*5);
	g_pmu->measure_average(oviSlot, PMU_CHAN1, 10, 0, &pmuMeasuredI);
	pmuMeasuredI -= quiescentI;
    passFlag &= tester->DLog(SSBA_AUTONUM, "Relay K14 Open",pmuMeasuredI-prevMeasuredI,pmuCompNegLoLimit,pmuCompNegHiLimit,U_uA, "Closed Relay K1, K11, K21, K22, K29, K30", ssbaSlot, 0);

    // open K29, close K14
    SetCalBusRelays(ssbaSlot, (K1 & K11 & K14));
    SetDvmAnalogBusRelays(ssbaSlot, (K21 & K22));
    SetMeasureRelays(ssbaSlot, (K28 & K30));
    WaitmSec (measureTime*5);
	g_pmu->measure_average(oviSlot, PMU_CHAN1, 10, 0, &pmuMeasuredI);
	pmuMeasuredI -= quiescentI;
    passFlag &= tester->DLog(SSBA_AUTONUM, "Relay K29 Open",pmuMeasuredI-prevMeasuredI,pmuCompNegLoLimit,pmuCompNegHiLimit,U_uA, "Closed Relay K1, K11, K14, K21, K22, K30", ssbaSlot, 0);

    // open K30, close K29
    SetMeasureRelays(ssbaSlot, (K28 & K29));
    WaitmSec (measureTime*5);
	g_pmu->measure_average(oviSlot, PMU_CHAN1, 10, 0, &pmuMeasuredI);
	pmuMeasuredI -= quiescentI;
    passFlag &= tester->DLog(SSBA_AUTONUM, "Relay K30 Open",pmuMeasuredI-prevMeasuredI,pmuCompNegLoLimit,pmuCompNegHiLimit,U_uA, "Closed Relay K1, K11, K14, K21, K22, K29", ssbaSlot, 0);

    // open K22, close K30, measure 80uA
    SetDvmAnalogBusRelays(ssbaSlot, K21);
    SetMeasureRelays(ssbaSlot, (K28 & K29 & K30));
    WaitmSec (measureTime*5);
	g_pmu->measure_average(oviSlot, PMU_CHAN1, 10, 0, &pmuMeasuredI);
	pmuMeasuredI -= quiescentI;
    prevMeasuredI = pmuMeasuredI;
    passFlag &= tester->DLog(SSBA_AUTONUM, "Relay K22 Open",pmuMeasuredI,32.0E-6,48.0E-6,U_uA, "Closed Relay K1, K11, K14, K21, K29, K30", ssbaSlot, 0);

    // open K21 & K22
    SetDvmAnalogBusRelays(ssbaSlot, ALL_OPEN);
    WaitmSec (measureTime*5);
	g_pmu->measure_average(oviSlot, PMU_CHAN1, 10, 0, &pmuMeasuredI);
	pmuMeasuredI -= quiescentI;
    passFlag &= tester->DLog(SSBA_AUTONUM, "Relays K21 & K22 Open",pmuMeasuredI-prevMeasuredI,-48.0E-6,-32.0E-6,U_uA, "Closed Relay K1, K11, K14, K29, K30", ssbaSlot, 0);

    // use analog bus line 1, force current through path K8->K0->K15->GND
    // Corresponds to OVI Complete #3
    // test relays K0, K8, K15
	g_pmu->gate_off(oviSlot, PMU_CHAN1);
	g_pmu->gate_off(oviSlot, PMU_CHAN2);
	g_pmu->force(oviSlot, PMU_CHAN1, 1.0, 2.0, 1.0e-3, 1.0e-3, DcvPmu::ForceCurrent);
    SetCalBusRelays(ssbaSlot, (K0 & K8 & K15));
    SetMeasureRelays(ssbaSlot, ALL_OPEN);
    SetDvmAnalogBusRelays(ssbaSlot, ALL_OPEN);
	g_pmu->set_measure_mode_current(oviSlot, PMU_CHAN1, 10e-3);
	g_pmu->gate_on(oviSlot, PMU_CHAN1);
    WaitmSec (measureTime);
	g_pmu->measure(oviSlot, PMU_CHAN1, &pmuMeasuredI);
    prevMeasuredI = pmuMeasuredI;
    passFlag &= tester->DLog(SSBA_AUTONUM, "PMU Complete:  K8,K0,K15 Continuity Test",pmuMeasuredI,900.0E-6,1100.0E-6,U_mA, "Closed Relay K0, K8, K15", ssbaSlot, 0);

    // open K15
    SetCalBusRelays(ssbaSlot, (K0 & K8));
    WaitmSec (measureTime);
	g_pmu->measure(oviSlot, PMU_CHAN1, &pmuMeasuredI);
    passFlag &= tester->DLog(SSBA_AUTONUM, "Relay K15 Open",pmuMeasuredI-prevMeasuredI,-1100.0E-6,-900.0E-6,U_mA, "Closed Relay K0, K8", ssbaSlot, 0);

    // open K0, close K15
    SetCalBusRelays(ssbaSlot, (K8 & K15));
    WaitmSec (measureTime);
	g_pmu->measure(oviSlot, PMU_CHAN1, &pmuMeasuredI);
    passFlag &= tester->DLog(SSBA_AUTONUM, "Relay K0 Open",pmuMeasuredI-prevMeasuredI,-1100.0E-6,-900.0E-6,U_mA, "Closed Relay K8, K15", ssbaSlot, 0);

    // open K8, close K0
    SetCalBusRelays(ssbaSlot, (K0 & K15));
    WaitmSec (measureTime);
	g_pmu->measure(oviSlot, PMU_CHAN1, &pmuMeasuredI);
    passFlag &= tester->DLog(SSBA_AUTONUM, "Relay K8 Open",pmuMeasuredI-prevMeasuredI,-1100.0E-6,-900.0E-6,U_mA, "Closed Relay K0, K15", ssbaSlot, 0);

    // disconnect PMU from analog bus line 1
    // connect PMU to use analog bus line 3
    // corresponds to OVI Complete #4

    // force current through path ANALOG_3->K12->K10->K8->K14->GND
	g_pmu->gate_off(oviSlot, PMU_CHAN1);
	g_pmu->gate_off(oviSlot, PMU_CHAN2);
	g_pmu->open_relay_analog_bus_hi(oviSlot, PMU_CHAN1, 1); // force 
	g_pmu->open_relay_analog_bus_hi(oviSlot, PMU_CHAN1, 2); // sense
	g_pmu->close_relay_analog_bus_hi(oviSlot, PMU_CHAN2, 3); //force
	g_pmu->close_relay_analog_bus_hi(oviSlot, PMU_CHAN2, 4); // sense
	g_pmu->force(oviSlot, PMU_CHAN2, 1.0, 2.0, 1.0e-3, 1.0e-3, DcvPmu::ForceCurrent);
    SetCalBusRelays(ssbaSlot, (K8 & K10 & K12 & K14));
    SetMeasureRelays(ssbaSlot, ALL_OPEN);
    SetDvmAnalogBusRelays(ssbaSlot, ALL_OPEN);
	g_pmu->set_measure_mode_current(oviSlot, PMU_CHAN2, 10.0e-3);
	g_pmu->gate_on(oviSlot, PMU_CHAN2);
    WaitmSec (measureTime);
	g_pmu->measure(oviSlot, PMU_CHAN2, &pmuMeasuredI);
    prevMeasuredI = pmuMeasuredI;
    passFlag &= tester->DLog(SSBA_AUTONUM, "PMU Complete:  K8,K10,K12,K14 Continuity Test",pmuMeasuredI,900.0E-6,1100.0E-6,U_mA, "Closed Relay K8, K10, K12, K14", ssbaSlot, 0);

    // open K12
    SetCalBusRelays(ssbaSlot, (K8 & K10 & K14));
    WaitmSec (measureTime);
	g_pmu->measure(oviSlot, PMU_CHAN2, &pmuMeasuredI);
    passFlag &= tester->DLog(SSBA_AUTONUM, "Relay K12 Open",pmuMeasuredI-prevMeasuredI,-1100.0E-6,-900.0E-6,U_mA, "Closed Relay K8, K10, K14", ssbaSlot, 0);

    // open K10
    SetCalBusRelays(ssbaSlot, (K8 & K12 & K14));
    WaitmSec (measureTime);
	g_pmu->measure(oviSlot, PMU_CHAN2, &pmuMeasuredI);
    passFlag &= tester->DLog(SSBA_AUTONUM, "Relay K10 Open",pmuMeasuredI-prevMeasuredI,-1100.0E-6,-900.0E-6,U_mA, "Closed Relay K8, K12, K14", ssbaSlot, 0);

    // force current through path ANALOG_3->K28->K27->K13->K11->K9->K15->GND
    // tests relays K27, K28, K13, K9
    // corresponds to OVI Complete #5
	g_pmu->gate_off(oviSlot, PMU_CHAN2);
    SetCalBusRelays(ssbaSlot, (K9 & K11 & K13 & K15));
    SetMeasureRelays(ssbaSlot, (K27 & K28));
    SetDvmAnalogBusRelays(ssbaSlot, ALL_OPEN);
	g_pmu->gate_on(oviSlot, PMU_CHAN2);
    WaitmSec (measureTime);
	g_pmu->measure(oviSlot, PMU_CHAN2, &pmuMeasuredI);
    prevMeasuredI = pmuMeasuredI;
    passFlag &= tester->DLog(SSBA_AUTONUM, "PMU Complete:  K28,K27,K13,K11,K9,K15 Continuity Test",pmuMeasuredI,900.0E-6,1100.0E-6,U_mA, "Closed Relay  K9, K11, K13, K15, K27, K28", ssbaSlot, 0);

    // open K27
    SetMeasureRelays(ssbaSlot, (K28));
    WaitmSec (measureTime);
	g_pmu->measure(oviSlot, PMU_CHAN2, &pmuMeasuredI);
    passFlag &= tester->DLog(SSBA_AUTONUM, "Relay K27 Open",pmuMeasuredI-prevMeasuredI,-1100.0E-6,-900.0E-6,U_A, "Closed Relay  K9, K11, K13, K15, K28", ssbaSlot, 0);

    // open K28, close K27
    SetMeasureRelays(ssbaSlot, (K27));
    WaitmSec (measureTime);
	g_pmu->measure(oviSlot, PMU_CHAN2, &pmuMeasuredI);
    passFlag &= tester->DLog(SSBA_AUTONUM, "Relay K28 Open",pmuMeasuredI-prevMeasuredI,-1100.0E-6,-900.0E-6,U_A, "Closed Relay  K9, K11, K13, K15, K27", ssbaSlot, 0);

    // open K13, close K28
    SetMeasureRelays(ssbaSlot, (K27 & K28));
    SetCalBusRelays(ssbaSlot, (K9 & K11 & K15));
    WaitmSec (measureTime);
	g_pmu->measure(oviSlot, PMU_CHAN2, &pmuMeasuredI);
    passFlag &= tester->DLog(SSBA_AUTONUM, "Relay K13 Open",pmuMeasuredI-prevMeasuredI,-1100.0E-6,-900.0E-6,U_A, "Closed Relay  K9, K11, K15, K27, K28", ssbaSlot, 0);

    // open K9, close K13
    SetCalBusRelays(ssbaSlot, (K11 & K13 & K15));
    WaitmSec (measureTime);
	g_pmu->measure(oviSlot, PMU_CHAN2, &pmuMeasuredI);
    passFlag &= tester->DLog(SSBA_AUTONUM, "Relay K9 Open",pmuMeasuredI-prevMeasuredI,-1100.0E-6,-900.0E-6,U_A, "Closed Relay  K11, K13, K15, K27, K28", ssbaSlot, 0);

    // close up PMU and SSBA
	// let's debug one section at a time...
	g_pmu->gate_off(oviSlot, PMU_CHAN1);
	g_pmu->gate_off(oviSlot, PMU_CHAN2);
	g_pmu->open_relay_analog_bus_hi(oviSlot, PMU_CHAN1, 1); // force Ana1
	g_pmu->open_relay_analog_bus_hi(oviSlot, PMU_CHAN1, 2); // sense Ana2
	g_pmu->open_relay_analog_bus_hi(oviSlot, PMU_CHAN2, 3); // force Ana3
	g_pmu->open_relay_analog_bus_hi(oviSlot, PMU_CHAN2, 4); // sense Ana4
	g_pmu->init(oviSlot);
  }
  ovi->BoardInit(oviSlot);
  sba->BoardInit(ssbaSlot);

  g_passFlag &= passFlag;
  return passFlag ? CCV_PASSED : CCV_FAILED;
}


extern "C" TESTAPP_API CCV_STATE Relays() 
{
  UINT slot = GetSlotNumber();
  if (slot)
		return RelayCheck(slot);
	return CCV_NOT_RUN;
}
