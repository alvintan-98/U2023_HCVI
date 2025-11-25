/*
 * Copyright (c) 2001 StepTech Inc.
 * All Rights Reserved
 */

#include "TestExecApi.h"
#include "UnisonDiag.h"

/*
Test Technique to test Relays on SBA. JC 8/7/01

This will exercise all relays except:
K2: SENSEL_CAL, 
K5: SENSEH_CAL,
K6: GUARD_CAL,
K7: GUARD to GND.


!Stuck relays on FORCEH_CAL: OVI 2 CH2 to FORCEH_CAL force +100 mA, put in local mode.   Measure for clamp hi.
!K0, K4, K14: Measure V on External meter
!K1, K4, K14: Measure I on External meter
!K17: Measure V on SBA.

!K10, K19: Measure V on External meter
!K18: Measure V on OVI CH1 (sense line only or both)

!K16, K17: Force V on OVI 2 CH2. Measure V on SBA.

!K8,K3: Force V on ANALOG_1 with OVI 2 CH1 (single ended).
!     Measure I on OVI.

     Close K3 and KDAB1 on OVI 2. Measure V on External meter.

K11, K13: Force V with OVI 2 CH1 (Kelvin), close K18,K19.
     Close K11, K13. Measure V on SBA.

     Close K9, K15. Measure V on SBA.



ANALOG_1, ANALOG_2: Measure 3.3V on SBA. 
     FORCE 0 volts on OVI 2 CH1 (Kelvin). Measure 3.3mA on OVI 2 CH1.

ANALOG_3, ANALOG_4: 
     FORCE 5.0 volts on OVI 2 CH2 (Kelvin). Measure 5 volts on SBA.

*/

// macro defines and constants


// DVM_ and ABUS_ relays are active low (don't forget ~ when setting)
// bus relays
#define K0		0x0001 // DVM_MEAS_V
#define K1		0x0002 // DVM_MEAS_I		
#define K2		0x0004 // DVM_LS_2_CAL_SL	
#define K3		0x0008 // DVM_LF_2_CAL_FL	
#define	K4		0x0010 // DVM_HF_2_CAL_FH 
#define K5		0x0020 // DVM_HS_2_CAL_SH 
#define K6		0x0040 // DVM_GD_2_CAL_GD 
#define K7		0x0080 // DVM_GD_2_GND	
#define K8		0x0100 // DVM_LF_2_A1		
#define K9		0x0200 // DVM_LS_2_A2		
#define K10		0x0400 // DVM_HF_2_A1		
#define K11		0x0800 // DVM_HS_2_A2		
#define K12		0x1000 // DVM_HF_2_A3		
#define K13		0x2000 // DVM_HS_2_A4		
#define K14		0x4000 // DVM_LF_2_GND	
#define K15		0x8000 // DVM_LS_2_GND	

// measure relays
#define K16		0x0008	// ABUS1_2_TP	
#define K17		0x0004	// ABUS2_2_MEASOUT 
#define K18		0x0002	// ABUS3_2_MEASIN
#define K19		0x0001	// ABUS4_2_MEASIN 

#define DVM_ALL_RELAYS	0xFFFF	 
#define ABUS_ALL_RELAYS 0x000F

#define DWELL_TIME	1

// test voltage levels
#define OVI_VSET		8.0
#define OVI_VMIN		7.2
#define OVI_VMAX		8.8
#define OVI_ICLAMP		40E-3
#define OVI_HI_I_SET	100E-3
#define OVI_HI_I_MIN	90E-3
#define OVI_HI_I_MAX	110E-3
#define V3_3_I_MEAS_MAX	-2.7E-3
#define V3_3_I_MEAS_MIN	-3.9E-3
#define V3_3_MIN		3.0
#define V3_3_MAX		3.6


// global variables
int g_meterInitialized = 0;
UTL::PinM meterPin;

//#include <math.h>

#include "CheckMeter.h"
#include <Multipliers.h>       // For mA, uA, etc.  Should be last #include

// local functions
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

static void InitializeMeter (void)
{
	meterPin = PinML("ALL_DMM34401A")[0];
	if (meterPin.Valid())
	{
		DMMDIAG.Initialize(meterPin);
        if (DMMDIAG.UsingRearTerminals(meterPin, false)) // check the rear terminal input mode
        	g_meterInitialized = 1;
        else
        	g_meterInitialized = -1;
	}
	else
		g_meterInitialized = 0;

}

static int HP_Measure_V (double *value, unsigned int samples)
{
	double sample;
	if (samples < 1)
		samples = 1;

	DMMDIAG.SetVoltageConfig(meterPin,100,0.001);

	*value = 0.0;
	for(UINT i=0;i<samples;i++)
	{
		sample = DMMDIAG.Measure(meterPin, 0.0);
		*value += sample;
	}
	*value /= (double) samples;

	return g_meterInitialized;
}


static int HP_Measure_I (double *value, unsigned int samples)
{
	double sample;
	if (samples < 1)
		samples = 1;

	DMMDIAG.SetCurrentConfig(meterPin,1.0,0.0001);

	*value = 0.0;
	for(UINT i=0;i<samples;i++)
	{
		sample = DMMDIAG.Measure(meterPin, 0.0);
		*value += sample;
	}
	*value /= (double) samples;

	return g_meterInitialized;
}

// Agilent 34401 Message ready bit from status register
const char MSG_READY_BIT = 0x10;
const UINT MAX_ITERATIONS = 60;

// exported function(s)
CCV_STATE CheckMeter (UINT sbaSlot)
{
	double oviVolt;
	double busVolt;
	double busCurrent;

	STEPREG reg;
	BOOL passFlag = TRUE;

	tester->DLogTestMessage(1, "");
	tester->DLogTestTitle("Initialize Meter Check");

	// initialize both boards
	UINT      oviSlot   = OviSlotForCageSlot (sbaSlot);
	STISTATUS oviStatus = ovi->BoardInit (oviSlot);
	sba->BoardInit(sbaSlot);

	// initialize meter (sets g_meterInitialized)
	InitializeMeter();

	ovi->ConnectLocalGroundSense(oviSlot, VI_RELAY_CLOSE);

	// test for initialization failures
	// application needs initialized meter and OVI to function properly
	passFlag &= tester->DLog(AUTONUM, "DVM Initialization",
		g_meterInitialized, 1, 1, U_INT, NULL, sbaSlot, 0);

	if ( !passFlag)
	{
		if (g_meterInitialized == -1) {
			tester->DLogTestMessage(1, "Check DVM Front Terminal switch");
		}
		tester->DLogTestMessage(1, "DVM Initialization failed; aborting");
		return CCV_ABORTED;
	}

	passFlag &= tester->DLog(AUTONUM, "Ovi Initialization",
		oviStatus, STISTATUS_OK, STISTATUS_OK, U_INT, NULL, sbaSlot, 0);

	if ( !passFlag)
	{
		tester->DLogTestMessage(1, "Ovi Initialization failed (Ovi slot %d); aborting", oviSlot);
		return CCV_ABORTED;
	}

	tester->DLogTestTitle("Meter Checker");
	tester->DLogTestMessage(0, "  Meter Checker: Using SBA in Slot %d, OVI in Slot %d",sbaSlot,oviSlot);

	if (sbaSlot == 1)
	{
		tester->DLogTestMessage(0, "DVM Selftest");

		std::string calString;
		std::string response;
		int selfTestPassed = 0;
		double simval = 0;
		double timeOut = DMMDIAG.getTimeout(meterPin, simval);
		const char *strCmd = "*TST?";
		DMMDIAG.setTimeout(meterPin, 30);
		DMMDIAG.WriteString(meterPin, strCmd);
		response = DMMDIAG.ReadString(meterPin, "");
		if(response.c_str()[1] == '0')
		  selfTestPassed = 1;
		DMMDIAG.setTimeout(meterPin, timeOut);
        
		passFlag &= tester->DLog(AUTONUM, "DVM Selftest",
					 selfTestPassed, TRUE, TRUE, U_BOOL, NULL, sbaSlot, 0);
        
		strCmd = "CAL:STR?";
		DMMDIAG.WriteString(meterPin, strCmd);
		calString = DMMDIAG.ReadString(meterPin, "");
		calString.erase(std::remove(calString.begin(), calString.end(), '"'), calString.end());
		tester->DLogTestMessage(1, "  DVM Calibration Date: %s", calString.c_str());
		tester->DLogTestMessage(1, "");

	}

	tester->DLogTestMessage(0, "SBA Tests");

	// first test ANALOG_1, ANALOG_2, ANALOG_3 and ANALOG_4 input bits to Analog Multiplexer
	// ANALOG_1, ANALOG_2:  Measure 3.3V on SBA
	SetBusRelays(sbaSlot, DVM_ALL_RELAYS);
	SetAnalogBusMeasureRelays(sbaSlot, ~(K18 | K19));
	ovi->WaitmSec(DWELL_TIME);
	busVolt = sba->PowerSupplyLevel(sbaSlot, POWER_SUPPLY_3P3V);
	passFlag &= tester->DLog(AUTONUM,"SBA Measure 3.3V Supply",
		busVolt,V3_3_MIN,V3_3_MAX,U_V,"All Relays Open", sbaSlot, 0);

	// Force 0.0V on OVI CH1 (Kelvin).  Measure 3.3mA on OVI CH1
	ovi->ConnectAnalog(oviSlot,1,OVI_REMOTE);
	ovi->SetVoltage(oviSlot,1,0.0 V, OVI_ICLAMP,-OVI_ICLAMP);
	ovi->GateOn(oviSlot,1);
	WaitmSec(DWELL_TIME);
	busCurrent = ovi->MeasureCurrent(oviSlot,1);
	passFlag &= tester->DLog(AUTONUM,"Analog 1 & 2 to Measure Out",
		busCurrent,V3_3_I_MEAS_MIN,V3_3_I_MEAS_MAX,U_mA,"OVI Measure -3.3mA, K18, K19", sbaSlot, 0);

	ovi->GateOff(oviSlot,1);
	ovi->Disconnect(oviSlot,1);

	ovi->ConnectAnalog(oviSlot,2,OVI_REMOTE);
	ovi->SetVoltage(oviSlot,2,OVI_VSET,OVI_ICLAMP,-OVI_ICLAMP);
	SetAnalogBusMeasureRelays(sbaSlot, ~(K16 | K17));
	ovi->GateOn(oviSlot,2);
	WaitmSec(DWELL_TIME);
	busVolt = sba->PowerSupplyLevel(sbaSlot, POWER_SUPPLY_ABI);
	passFlag &= tester->DLog(AUTONUM,"OVI 8V Kelvin to Analog 3 & 4 ",
		busVolt,OVI_VMIN,OVI_VMAX,U_V,"SBA Measure ~8V; K16, K17", sbaSlot, 0);

	ovi->GateOff(oviSlot,2);
	ovi->Disconnect(oviSlot,2);
	
	// Stuck relays on FORCEH_CAL: OVI 2 CH2 to FORCEH_CAL force +100 mA, put in local mode.   Measure for clamp hi.
	// test for stuck relays on FORCEH_CAL
	// open all relays on SBA
	SetBusRelays(sbaSlot, DVM_ALL_RELAYS);
	SetAnalogBusMeasureRelays(sbaSlot, ABUS_ALL_RELAYS);

	// set OVI 2 CH2 to FORCEH_CAL force +100mA.
	ovi->ConnectAnalog(oviSlot,2,OVI_LOCAL);
	ovi->SetRelays(oviSlot,2,OVI_RELAY_CLOSE,OVI_RELAY_CALIBRATION);
	ovi->SetCurrent(oviSlot,2,OVI_HI_I_SET,OVI_VSET,-OVI_VSET);
	ovi->GateOn(oviSlot,2);

	// measure clamp hi on OVI.
	// premise being that no current draw will beget hi voltage clamp
	WaitmSec(DWELL_TIME);
	oviVolt=ovi->MeasureVoltage(oviSlot,2);
	oviVolt = fabs(oviVolt);
	passFlag &= tester->DLog(AUTONUM,"OVI 8V,100mA; Measure Clamp Voltage",
		oviVolt,OVI_VMIN,OVI_VMAX,U_V,"All SBA Relays Open", sbaSlot, 0);

	// now take a snapshot DMM voltage measurement
	// realistically this should be 0.0V +- 500mV, 
	// if there were a stuck relay the voltage from the OVI would leak through
	HP_Measure_V(&busVolt,5);
	passFlag &= tester->DLog(AUTONUM,"Disconnected DMM Voltage Measure",
		busVolt,-0.5,0.5,U_V,"All SBA Relays Open", sbaSlot, 0);

	HP_Measure_I(&busCurrent,1);
	passFlag &= tester->DLog(AUTONUM,"Disconnected DMM Current Measure",
		busCurrent,-0.001,0.001,U_mA,"All SBA Relays Open", sbaSlot, 0);

	// K0, K4, K14: Measure V on External meter
	// force and measure a voltage on FORCEH_CAL with FORCEL_CAL connected to ground
	ovi->GateOff(oviSlot,2);
	SetBusRelays(sbaSlot, ~(K0 | K4 | K14));
	ovi->GateOn(oviSlot,2);
	WaitmSec(DWELL_TIME);
	HP_Measure_V(&busVolt,1);
	passFlag &= tester->DLog(AUTONUM,"Connected DMM Voltage Measure",
		busVolt,OVI_VMIN,OVI_VMAX,U_V,"K0,K4,K14", sbaSlot, 0);
	ovi->GateOff(oviSlot,2);

	// K1, K4, K14: Measure I on External meter
	// force and measure a current on FORCEH_CAL with FORCEL_CAL connected to ground
	SetBusRelays(sbaSlot, ~(K1 | K4 | K14));
	ovi->GateOn(oviSlot,2);
	WaitmSec(DWELL_TIME);
	HP_Measure_I(&busCurrent,1);
	passFlag &= tester->DLog(AUTONUM,"Connected DMM Current Measure",
		busCurrent,OVI_HI_I_MIN,OVI_HI_I_MAX,U_mA,"K1,K4,K14", sbaSlot, 0);

	// K17: Measure V on SBA.
	ovi->GateOff(oviSlot,2);
	ovi->SetRelays(oviSlot,2,OVI_RELAY_OPEN,OVI_RELAY_CALIBRATION);
	ovi->ConnectAnalogBus(oviSlot,2,OVI_RELAY_CLOSE,OVI_RELAY_FORCE);
	SetBusRelays(sbaSlot, DVM_ALL_RELAYS);
	// select the MEASURE_IN pin on MUX_11
	SetAnalogBusMeasureRelays(sbaSlot, ~K17);
	sba->WriteRegister(sbaSlot, 0x0009, 0x0006);
	ovi->GateOn(oviSlot,2);
	WaitmSec(DWELL_TIME);
	busVolt = sba->PowerSupplyLevel(sbaSlot, POWER_SUPPLY_ABI);
	passFlag &= tester->DLog(AUTONUM,"OVI 8V S.E. to SBA ADC",
		busVolt,OVI_VMIN,OVI_VMAX,U_V,"K17", sbaSlot, 0);
	ovi->GateOff(oviSlot,2);

	// K10, K19: Measure V on External meter
	SetBusRelays(sbaSlot, ~(K0 | K10 | K14));
	SetAnalogBusMeasureRelays(sbaSlot, ~(K17 | K19));
	ovi->GateOn(oviSlot,2);
	WaitmSec(DWELL_TIME);
	HP_Measure_V(&busVolt,1);
	passFlag &= tester->DLog(AUTONUM,"OVI 8V S.E. to SBA ADC, DMM Measure",
		busVolt,OVI_VMIN,OVI_VMAX,U_V,"K10, K19", sbaSlot, 0);
	ovi->GateOff(oviSlot,2);

	// K18: Measure V on OVI CH1
	ovi->ConnectAnalog(oviSlot,1,OVI_REMOTE);
	ovi->SetCurrent(oviSlot,1,0.0,OVI_VSET,-OVI_VSET);
	SetAnalogBusMeasureRelays(sbaSlot, ~(K17 | K18 | K19));
	ovi->GateOn(oviSlot,1);
	ovi->GateOn(oviSlot,2);
	WaitmSec(DWELL_TIME);
	busVolt = ovi->MeasureVoltage(oviSlot,1);
	passFlag &= tester->DLog(AUTONUM,"OVI 8V S.E. to SBA ADC, OVI CH1 Measure",
		busVolt,OVI_VMIN,OVI_VMAX,U_V,"K18", sbaSlot, 0);
	ovi->GateOff(oviSlot,1);
	ovi->GateOff(oviSlot,2);

	// disconnect OVI channel 1 
	ovi->Disconnect(oviSlot,1);
	ovi->Disconnect(oviSlot,2);

	// K16, K17: Force V on OVI 2 CH2. Measure V on SBA.
	// connect OVI CH2 in VM with FORCE and SENSE connected to A3 & A4
	ovi->ConnectAnalog(oviSlot,2,OVI_REMOTE);
	// open analog switch closed by connect action
	ovi->ReadRegister(oviSlot,0x0051,&reg);
	ovi->WriteRegister(oviSlot,0x0051,(reg | 0x0400));
	SetBusRelays(sbaSlot, DVM_ALL_RELAYS);
	SetAnalogBusMeasureRelays(sbaSlot, ~(K16 | K17));
	ovi->SetVoltage(oviSlot,2,OVI_VSET,OVI_ICLAMP,-OVI_ICLAMP);
	ovi->GateOn(oviSlot,2);
	WaitmSec(DWELL_TIME);
	busVolt = sba->PowerSupplyLevel(sbaSlot, POWER_SUPPLY_ABI);
	passFlag &= tester->DLog(AUTONUM,"OVI 8V Kelvin to Analog 3&4, SBA ADC",
		busVolt,OVI_VMIN,OVI_VMAX,U_V,"K16, K17", sbaSlot, 0);
	ovi->GateOff(oviSlot,2);

	// keep settings from K16 & K17 above and connect in DVM
	// this tests K12 for open
	SetBusRelays(sbaSlot, ~(K0| K12 | K14));
	ovi->GateOn(oviSlot,2);
	WaitmSec(DWELL_TIME);
	HP_Measure_V(&busVolt,1);
	passFlag &= tester->DLog(AUTONUM,"OVI 8V Kelvin to Analog 3&4, DMM Measure",
		busVolt,OVI_VMIN,OVI_VMAX,U_V,"K12", sbaSlot, 0);
	ovi->GateOff(oviSlot,2);
	
	// K8,K3: Force V on FORCEH_CAL with OVI 2 CH3. 
    // Force V on ANALOG_1 with OVI 2 CH1 (single ended).
    // Measure V on External meter.

	ovi->Disconnect(oviSlot,2);
	// connect analog force and local
	ovi->ConnectAnalog(oviSlot,1,OVI_LOCAL);
	ovi->SetVoltage(oviSlot,1,OVI_VSET,OVI_ICLAMP/2.0,-OVI_ICLAMP/2.0);
	SetBusRelays(sbaSlot, DVM_ALL_RELAYS);

	// open path to ground on OVI
	ovi->ReadRegister(oviSlot,0x4A,&reg);
	reg |= 0x100;
	ovi->WriteRegister(oviSlot,0x4A,reg);

	ovi->GateOn(oviSlot,1);
	WaitmSec(DWELL_TIME);
	// measure for current flow through "open" circuit (K8 or K3 might be stuck closed)
	busCurrent = ovi->MeasureCurrent(oviSlot,1);
	passFlag &= tester->DLog(AUTONUM,"OVI 8V,20mA to Analog 1, K3 & K8 Open",
		busCurrent,-0.005,0.005,U_mA,"K3, K8", sbaSlot, 0);

	SetBusRelays(sbaSlot, ~(K8));
	WaitmSec(DWELL_TIME);
	// measure for current flow through "open" circuit (K3 might be stuck closed)
	busCurrent = ovi->MeasureCurrent(oviSlot,1);
	passFlag &= tester->DLog(AUTONUM,"OVI 8V,20mA to Analog 1, K3 closed",
		busCurrent,-0.005,0.005,U_mA,"K8", sbaSlot, 0);

	SetBusRelays(sbaSlot, ~(K8 | K3));
	WaitmSec(DWELL_TIME);
	// measure for current flow through closed path on SBA, open on bus
	busCurrent = ovi->MeasureCurrent(oviSlot,1);
	passFlag &= tester->DLog(AUTONUM,"OVI 8V,20mA to Analog 1, K3 & K8 closed",
		busCurrent,-0.005,0.005,U_mA,"K3", sbaSlot, 0);

	// close relay to ground on OVI
	ovi->ReadRegister(oviSlot,0x4A,&reg);
	reg &= ~0x100;
	ovi->WriteRegister(oviSlot,0x4A,reg);
	WaitmSec(DWELL_TIME);
	busCurrent = ovi->MeasureCurrent(oviSlot,1);
	passFlag &= tester->DLog(AUTONUM,"OVI 8V,20mA to Analog 1, K3, K8, OVI GND",
		busCurrent,0.015,0.025,U_mA,"K12", sbaSlot, 0);

	ovi->GateOff(oviSlot,1);
	reg |= 0x100;
	ovi->WriteRegister(oviSlot, 0x4A, reg);
	ovi->Disconnect(oviSlot,1); 
	SetBusRelays(sbaSlot, DVM_ALL_RELAYS);
	SetAnalogBusMeasureRelays(sbaSlot, ABUS_ALL_RELAYS);

	// K11, K13: Force V with OVI 2 CH1 (Kelvin), close K18,K19 and K16.
	//   this sets up to measure V forced by OVI at SBA ADC
	//  Close K11, K13. Measure V on SBA.
	//  Close K9, K15. Measure V on SBA.
	//   this forces MEASURE_IN to 0.0 v
	ovi->ConnectAnalog(oviSlot,1,OVI_REMOTE);
	ovi->SetVoltage(oviSlot,1,OVI_VSET,OVI_ICLAMP,-OVI_ICLAMP);


	SetAnalogBusMeasureRelays(sbaSlot, ~(K16 | K18 | K19));
	SetBusRelays(sbaSlot, ~(K11 | K13));
	ovi->GateOn(oviSlot,1);
	WaitmSec(DWELL_TIME);
	busVolt = sba->PowerSupplyLevel(sbaSlot, POWER_SUPPLY_ABI);
	passFlag &= tester->DLog(AUTONUM,"OVI 8V to A1 & A2, SBA ADC",
		busVolt,OVI_VMIN,OVI_VMAX,U_V,"K11 & K13", sbaSlot, 0);

	// provide path to ground via K9 & K15
	SetBusRelays(sbaSlot, (STEPREG)~(K9 | K11 | K13 | K15));
	WaitmSec(DWELL_TIME);
	busVolt = sba->PowerSupplyLevel(sbaSlot, POWER_SUPPLY_ABI);
	passFlag &= tester->DLog(AUTONUM,"OVI 8V to A1 & A2, MEAS_IN to GND, SBA ADC,",
		busVolt,-0.1,+0.1,U_V,"K11, K13, K15", sbaSlot, 0);

	ovi->GateOff(oviSlot,1);
	ovi->Disconnect(oviSlot,1);
	ovi->ConnectLocalGroundSense(oviSlot, VI_RELAY_OPEN);

	// disconnect all relays on SBA card
	SetBusRelays(sbaSlot, DVM_ALL_RELAYS);
	SetAnalogBusMeasureRelays(sbaSlot, ABUS_ALL_RELAYS);

	return passFlag ? CCV_PASSED : CCV_FAILED;
}

