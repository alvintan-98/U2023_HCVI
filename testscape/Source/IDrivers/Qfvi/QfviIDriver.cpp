/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */


#include "math.h"

#include "../IDriversRes.h"
#include "../Sequencer.h"
#include "QfviIDriver.h"
#include "TraceMessage.h"
#include "manager/TesterBusIf.h"

#include <climits>
#include "PhxXAdapterUtils.h"
#include "cosmlib/time/MicroSecDelay.h"
#include "cosmlib/time/CpuTickTime.h"
#include "instrument_generic/generic/Instrument.h"
#include "testerbus/manager/InstrumentTable.h"

using namespace LTXC;

//-----------------------------------------------------------------------------
// Qfvi primitive level function.
// Each function maps to one instrument actions. such as setting a voltage.
//-----------------------------------------------------------------------------

STISTATUS QfviProgramPowerRails (UINT slot, UINT pin, double minRail, double maxRail, QFVI_POWER_RAIL switch_range, QFVI_RANGES forceRange = QFVI_RANGE_AUTO); // internal call to program the rails
STISTATUS QfviCheckProgrammedPowerRails (UINT slot, UINT pin, QFVI_RANGES forceRange = QFVI_RANGE_AUTO); // internal call to reprogram the rails
static void QfviSetContinuousPowerSupplyMode(UINT slot, UINT pin, BOOL enable);
static void ResetTransientDetect(UINT slot); // reset all Transient Detect registers and programming DACs
static STISTATUS DisableTransientDetectLimits(UINT slot, UINT pin);
static STISTATUS EnableTransientDetectLimits (UINT slot, UINT pin);

static int getPairedPin(int pin)
{
	if (pin>3)
		return (pin-4);
	else
		return (pin+4);
}

//Close all the Abus and Cbus relays on the X_adapter board when the system is PHX.
static void OpenAllPhxAdaptorRly (UINT slot)
{
 // Open all Cal bus / analog bus relays
  PhxXAdapterUtils::controlXAdapterCalRelays( slot, false);
  PhxXAdapterUtils::controlXAdapterAbusRelays( slot,
                                               false,
                                               false,
                                               false,
                                               false);
}


static BOOL isQfviXBoard(UINT slot)
{
	BOOL result = FALSE;

    Core::Instrument *instr = Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot);
    if (instr)
	{
        std::string brdPartNum(instr->getId().partNum());
        if ( (brdPartNum.compare("974-1562") == 0)
            || (brdPartNum.compare("979-1562") == 0)
            || (brdPartNum.compare("979-2034") == 0))
		{
			result = TRUE;
		}
		}

	return result;
}


static void TraceDriver (const char * messageText)
{
#ifdef WIN32
    TraceIDriver(messageText, TH_SLOT_QFVI);
#else
	StiTraceForEnvision ( messageText, STITRACE_DRIVER_GENERAL, STITRACE_STATUS_ERROR );
#endif
}

StiQfviBoard* QfviGetTestHeadBoard (UINT slot)
{
    return (StiQfviBoard*) GetTestHeadBoard (slot, TH_SLOT_QFVI);
}
	
static int ValidQfviSlot (UINT slot)
{
    if (! QfviGetTestHeadBoard (slot))
    {
        char message[512];
        sprintf (message, LoadIDriverString (IDS_DRIVER_TRACE21), slot, "Qfvi"); // "The slot specifed (%d) is not an %s board."
        TraceDriver (message);
        slot = INVALIDSLOT;
    }

    return slot;
}

static int ValidQfviPin (int slot, int pin)
{
    if (ValidQfviSlot(slot) == INVALIDSLOT)
        return INVALIDPIN;
    if (pin < 0 || pin >= QfviChannelCount(slot))
    { 
        char message[512];
        sprintf (message, "Invalid channel/pin number specifed (%d) on QFVI driver call." , pin+1); 
        TraceDriver (message);
        return INVALIDPIN;
    }
    return pin;
}

static void ShadowRelay (UINT slot, UINT pin, QFVI_RELAY_SET set, QFVI_RELAY_COMMAND command)
{
    StiQfviBoard* testHeadBoard = QfviGetTestHeadBoard (slot);
    if (testHeadBoard)
         testHeadBoard->ShadowRelay (pin, set, command);
}

 static void ShadowGateControl (UINT slot, UINT pin, QFVI_GATE_SOURCE source, QFVI_GATE_TRIG_MODE mode, SYNCBUS_LINE line)
 {
     StiQfviBoard* testHeadBoard = QfviGetTestHeadBoard (slot);
     if (testHeadBoard)
         testHeadBoard->ShadowGateControl (pin, source, mode, line);
 }

 static void ShadowGateTime (UINT slot, UINT pin, double onTime)
 {
     StiQfviBoard* testHeadBoard = QfviGetTestHeadBoard (slot);
     if (testHeadBoard)
         testHeadBoard->ShadowGateTime (pin, onTime);
 }

 static void ShadowGateOffMode (UINT slot, UINT pin, QFVI_GATEOFF_MODE mode)
 {
     StiQfviBoard* testHeadBoard = QfviGetTestHeadBoard (slot);
     if (testHeadBoard)
         testHeadBoard->ShadowGateOffMode (pin, mode);
 }


static void ShadowConnection (UINT slot, UINT pin, QFVI_CONNECTION_MODE connection, QFVI_SWITCH_MODE switchMode)
{
    StiQfviBoard* testHeadBoard = QfviGetTestHeadBoard (slot);
    if (testHeadBoard)
        testHeadBoard->ShadowConnection (pin, connection, switchMode);
}

static void ShadowAmpMeterComp (UINT slot, UINT pin, BOOL comp)
 {
     StiQfviBoard* testHeadBoard = QfviGetTestHeadBoard (slot);
     if (testHeadBoard)
         testHeadBoard->ShadowAmpMeterComp (pin, comp);
 }

static void ShadowModulation (UINT slot, UINT pin, BOOL comp)
 {
     StiQfviBoard* testHeadBoard = QfviGetTestHeadBoard (slot);
     if (testHeadBoard)
         testHeadBoard->ShadowModulation (pin, comp);
 }

static void ShadowRange (UINT slot, UINT pin, QFVI_RANGES range, QFVI_CHANNEL_MODE mode)
 {
     StiQfviBoard* testHeadBoard = QfviGetTestHeadBoard (slot);
     if (testHeadBoard)
         testHeadBoard->ShadowRange (pin, range, mode);
 }
//
 static void ShadowVClamps (UINT slot, UINT pin, double vClampHi, double vClampLo, QFVI_RANGES vClampRange)
 {
     StiQfviBoard* testHeadBoard = QfviGetTestHeadBoard (slot);
     if (testHeadBoard)
         testHeadBoard->ShadowVClamps (pin, vClampHi, vClampLo, vClampRange);
 }

 static void ShadowIClamps (UINT slot, UINT pin, double iClampHi, double iClampLo, QFVI_RANGES iClampRange)
 {
     StiQfviBoard* testHeadBoard = QfviGetTestHeadBoard (slot);
     if (testHeadBoard)
         testHeadBoard->ShadowIClamps (pin, iClampHi, iClampLo, iClampRange);
 }

// static BOOL IsStateChanged (UINT slot, UINT pin, QFVI_CHANNEL_MODE mode, QFVI_RANGES fRange, double bandWidth, BOOL ampMeterCompensation)
// {
//     BOOL changed = TRUE;
//     StiQfviBoard* testHeadBoard = QfviGetTestHeadBoard (slot);
//     if (testHeadBoard)
//         changed = testHeadBoard->IsStateChanged (pin, mode, fRange, bandWidth, ampMeterCompensation);
//     return changed;
// }
//
 static void ShadowForce (UINT slot, UINT pin, double force)
 {
     StiQfviBoard* testHeadBoard = QfviGetTestHeadBoard (slot);
     if (testHeadBoard)
         testHeadBoard->ShadowForce (pin, force);
 }

static void ShadowMeasure (UINT slot, UINT pin, double measureValue, QFVI_RANGES range, QFVI_CHANNEL_MODE mode, int average)
{
    StiQfviBoard* testHeadBoard = QfviGetTestHeadBoard (slot);
    if (testHeadBoard)
    {
        testHeadBoard->ShadowMeasureSetup(pin, 1, QFVI_INTERNAL, SYNCBUS_LINE_1, 0);  // Turn off
        testHeadBoard->ShadowMeasure (pin, measureValue, range, mode, average);
    }
}

static void ShadowSetMeasure (UINT slot, UINT pin, QFVI_CHANNEL_MODE measureMode, QFVI_RANGES measureRange, BOOL filter)
{
     StiQfviBoard* testHeadBoard = QfviGetTestHeadBoard (slot);
     if (testHeadBoard)
         testHeadBoard->ShadowSetMeasure (pin, measureMode, measureRange, filter);
}

static void ShadowMeasureSetup (UINT slot, UINT pin, int numberSamples, QFVI_MEASURE_MODE mode, SYNCBUS_LINE line, double period)
{
     StiQfviBoard* testHeadBoard = QfviGetTestHeadBoard (slot);
     if (testHeadBoard)
         testHeadBoard->ShadowMeasureSetup (pin, numberSamples, mode, line, period);
}

static void ShadowFifoCount (UINT slot, UINT pin, int numberFifoSamples, int samples, BOOL waitForFifo_en) //SPR160038
{
     StiQfviBoard* testHeadBoard = QfviGetTestHeadBoard (slot);
     if (testHeadBoard)
         testHeadBoard->ShadowFifoCount (pin, numberFifoSamples, samples, waitForFifo_en);
}

static void UpdateRelayGndComm(UINT slot, UINT pin)
{
    StiQfviBoard* testHeadBoard = QfviGetTestHeadBoard (slot);
    if (testHeadBoard)
    {
    	const StiQfviShadow& shadow = testHeadBoard->GetShadow();
    	if ((shadow.GetRelay(pin, QFVI_RELAY_FORCE_H) == QFVI_RELAY_CLOSE) ||
    		(shadow.GetRelay(pin % 4, QFVI_RELAY_FORCE_L) == QFVI_RELAY_CLOSE) ||
    		(shadow.GetRelay(pin, QFVI_RELAY_FORCE_CAL_H) == QFVI_RELAY_CLOSE) ||
    		(shadow.GetRelay(pin % 4, QFVI_RELAY_FORCE_CAL_L) == QFVI_RELAY_CLOSE))
    	{
    		if (shadow.GetRelay(pin % 4, QFVI_RELAY_GND_COMM) != QFVI_RELAY_OPEN)
			{
				// 	open QFVI_RELAY_GND_COMM
				WriteRegister (slot, QFVI_RLY_BASE + (pin % 4), 0x0800);
				ShadowRelay(slot, pin % 4, QFVI_RELAY_GND_COMM, QFVI_RELAY_OPEN);
//	#define	ADD_WAIT
#ifdef	ADD_WAIT
				WaitWithSlotWrite(2500, slot);
#endif
			}
    	}
    	else
    	{
    		if (isQfviXBoard(slot))
			{
    			int prPin = getPairedPin(pin);
    	    	if ((shadow.GetRelay(prPin, QFVI_RELAY_FORCE_H) == QFVI_RELAY_CLOSE) ||
    	    		(shadow.GetRelay(prPin, QFVI_RELAY_FORCE_CAL_H) == QFVI_RELAY_CLOSE))
    	    	{
    	    		if (shadow.GetRelay(pin % 4, QFVI_RELAY_GND_COMM) != QFVI_RELAY_OPEN)
    				{
    					// 	open QFVI_RELAY_GND_COMM
    					WriteRegister (slot, QFVI_RLY_BASE + (pin % 4), 0x0800);
    					ShadowRelay(slot, pin % 4, QFVI_RELAY_GND_COMM, QFVI_RELAY_OPEN);
#ifdef	ADD_WAIT
    					WaitWithSlotWrite(2500, slot);
#endif
    				}
    	    		return;
    	    	}
			}
    		if (shadow.GetRelay(pin%4, QFVI_RELAY_GND_COMM) != QFVI_RELAY_CLOSE)
    		{
    			// 	close QFVI_RELAY_GND_COMM
    			WriteRegister (slot, QFVI_RLY_BASE + (pin % 4), 0x0C00);
    			ShadowRelay(slot, pin % 4, QFVI_RELAY_GND_COMM, QFVI_RELAY_CLOSE);
#ifdef	ADD_WAIT
    			WaitWithSlotWrite(2500, slot);
#endif
#undef	ADD_WAIT
    		}
    	}
    }
}

void QfviSetPowerRailsMode (UINT slot, UINT pin, BOOL automatic)
{
	StiQfviBoard* testHeadBoard = QfviGetTestHeadBoard (slot);
	if (testHeadBoard)
		testHeadBoard->SetPowerRailsMode (pin, automatic);

	BOOL dutyCycleOverride = testHeadBoard->GetShadow().GetDutyCycleModeOverride(pin);
	if (dutyCycleOverride && !automatic) // if duty cycle override was set (continuous mode), we need to disable it
	{
		QfviSetContinuousPowerSupplyMode(slot, pin, FALSE); // pulse mode
//		WriteRegister(slot, QFVI_CSR2_BASE + ((pin%4) * 0x10) + (pin/4)*0x100, 0x3000); // expert mode
	}
	if (isQfviXBoard(slot))
	{
		int prPin = getPairedPin(pin);
		testHeadBoard->SetPowerRailsMode (prPin, automatic);
		BOOL dutyCycleOverride = testHeadBoard->GetShadow().GetDutyCycleModeOverride(prPin);
		if (dutyCycleOverride && !automatic) // if duty cycle override was set (continuous mode), we need to disable it
		{
			QfviSetContinuousPowerSupplyMode(slot, prPin, FALSE); // pulse mode
		}
	}
}

 static StiQfviCalibration* GetCalibration (UINT slot)
{
    StiQfviCalibration* calibration = NULL;
    StiQfviBoard* testHeadBoard = QfviGetTestHeadBoard (slot);
    if (testHeadBoard)
        calibration = testHeadBoard->GetCalibration ();
	else
	{
		QFVI_DEBUG_ASSERT("GetCalibration(): QFVI Calibration is NULL!")
	}
     return calibration;
 }

struct RangeXlate
{
     double maxValue;
	 double fullScaleValue; //used for DAC conversion
	 double fullScaleClampValue; //used for DAC conversion
	 double clampGain; //used for DAC conversion
	 double clampOffset; //used for DAC conversion
     QFVI_RANGES rangeEnum;
     UINT   registerMask;
};

#define RANGELIST_SIZE 12
#define QFVI_FIRST_VOLTAGE_RANGE 7 //0-based

static RangeXlate rangeList [RANGELIST_SIZE] =
 {
     0.000005, 	0.00000563040,	0.0000056364,	1.0225,	0.0000000613,QFVI_RANGE_5UA,          0x0800,
     0.00005, 	0.0000563092, 	0.000056364,	1.0225,	0.000000613,QFVI_RANGE_50UA,          0x0900,
     0.0005, 	0.000563645, 	0.00056364,		1.0225,	0.00000613,	QFVI_RANGE_500UA,         0x0A00,
     0.005, 	0.00569236,		0.005693,		1.0225,	0.0000613,	QFVI_RANGE_5MA,           0x0B00,
     0.05, 		0.0568779,  	0.05693,		1.0225,	0.000613,	QFVI_RANGE_50MA,          0x0C00,
     0.5, 		0.569287,     	0.5693,			1.0225,	0.00613,	QFVI_RANGE_500MA,         0x0D00,
     5.0, 		5.69287,	   	5.693,			1.0225,	0.0613,		QFVI_RANGE_5A,            0x0E00,
     2.5, 		2.56,     		2.5,			1,		0,			QFVI_RANGE_2P5V,          0x0009,
     5.0, 		5.20,     		5.0,			1,		0,			QFVI_RANGE_5V,            0x000a,
     10.0, 		10.502, 	  	10.0,			1,		0,			QFVI_RANGE_10V,           0x000b,
     25.0, 		25.60, 			25.0,  			1,		0,			QFVI_RANGE_25V,           0x000c,
     60.0, 		61.44, 			62.53, 			1.015,	0.456,		QFVI_RANGE_60V,           0x000d
 };

struct MeasureRangeXlate
{
    double maxValue;
	double fullScaleValue; //used for ADC conversion
    QFVI_RANGES rangeEnum;
    UINT   registerMask;
};
//
#define VMEAS_RANGELIST_SIZE  6

static MeasureRangeXlate measureVRangeList [VMEAS_RANGELIST_SIZE] =
{
	 1.0,   1.050,    QFVI_RANGE_1V,    0x00E0, 
     2.5,   2.56,    QFVI_RANGE_2P5V,  0x00F0, 
     5.0,   5.20,    QFVI_RANGE_5V,    0x00B0, 
     10.0, 10.502,    QFVI_RANGE_10V,   0x00A0, 
     25.0, 25.60,    QFVI_RANGE_25V,   0x0090, 
     60.0, 61.44,    QFVI_RANGE_60V,   0x0080
 };

 double QfviGetRangeValue (QFVI_RANGES range)
 {
 	int i;

     for (i = 0 ; i < RANGELIST_SIZE ; i++)
         if (range == rangeList[i].rangeEnum)
             return rangeList[i].maxValue;

	 QFVI_DEBUG_ASSERT("QfviGetRangeValue(): range not found")

     return 0.0;
 }

double QfviGetFullScaleRangeValue (QFVI_RANGES range)
 {
	int i;

	 for (i = 0 ; i < RANGELIST_SIZE ; i++)
		 if (range == rangeList[i].rangeEnum)
			 return rangeList[i].fullScaleValue;

	 QFVI_DEBUG_ASSERT("QfviGetRangeValue(): range not found")

	 return 0.0;
 }

static double QfviGetFullScaleClampValue (QFVI_RANGES range)
 {
	int i;

	 for (i = 0 ; i < RANGELIST_SIZE ; i++)
		 if (range == rangeList[i].rangeEnum)
			 return rangeList[i].fullScaleClampValue;

	 QFVI_DEBUG_ASSERT("QfviGetRangeValue(): range not found")

	 return 0.0;
 }

static double QfviGetClampGainValue (QFVI_RANGES range)
 {
	int i;

	 for (i = 0 ; i < RANGELIST_SIZE ; i++)
		 if (range == rangeList[i].rangeEnum)
			 return rangeList[i].clampGain;

	 QFVI_DEBUG_ASSERT("QfviGetRangeValue(): range not found")

	 return 0.0;
 }

static double QfviGetClampOffsetValue (QFVI_RANGES range)
 {
	int i;

	 for (i = 0 ; i < RANGELIST_SIZE ; i++)
		 if (range == rangeList[i].rangeEnum)
			 return rangeList[i].clampOffset;

	 QFVI_DEBUG_ASSERT("QfviGetRangeValue(): range not found")

	 return 0.0;
 }

double QfviGetMVRangeValue (QFVI_RANGES range)
{
	int i;

   for (i = 0 ; i < VMEAS_RANGELIST_SIZE ; i++)
         if (range == measureVRangeList[i].rangeEnum)
             return measureVRangeList[i].maxValue;
     return 0.0;
}

double QfviGetFullScaleMVRangeValue (QFVI_RANGES range)
{
	int i;

   for (i = 0 ; i < VMEAS_RANGELIST_SIZE ; i++)
         if (range == measureVRangeList[i].rangeEnum)
             return measureVRangeList[i].fullScaleValue;
     return 0.0;
}


QFVI_RANGES QfviFindMVRangeEnum (double range)
{   // Voltage ranges only, QFVI_RANGE_AUTO indicated not found.
 	int i;
     QFVI_RANGES rangeEnum = QFVI_RANGE_AUTO;

     range = fabs(range)*0.999; 
     if (range <= measureVRangeList[0].maxValue)
         rangeEnum = measureVRangeList[0].rangeEnum;
     else
         for (i = 0 ; i < VMEAS_RANGELIST_SIZE ; i++)
             if (range <= measureVRangeList[i].maxValue && range > measureVRangeList[i - 1].maxValue)
                 rangeEnum = measureVRangeList[i].rangeEnum;
     return rangeEnum;
 }


int FindMVRangeIndex (UINT slot, QFVI_RANGES range)
{   // Measure Voltage range.
     if (QfviIsQfvi(slot))
     {
         for (int j = 0 ; j < VMEAS_RANGELIST_SIZE ; j++)
             if (range == measureVRangeList[j].rangeEnum)
                 return j;
         return -1;
     }
     return -1;
 }


 static int FindRangeEnumIndex (QFVI_RANGES range)
 {
 	int i;

     for (i = 0 ; i < RANGELIST_SIZE ; i++)
         if (range == rangeList[i].rangeEnum)
             return i;
	 QFVI_DEBUG_ASSERT("FindRangeEnumIndex(): out of bounds")
     return -1;
 }
//
 QFVI_RANGES QfviFindIRangeEnum (double range)
 {   // Current ranges only, QFVI_RANGE_AUTO indicated not found.
 	int i;
     QFVI_RANGES rangeEnum = QFVI_RANGE_AUTO;
     range = fabs(range)*0.999;
     if (range <= rangeList[0].maxValue)
         rangeEnum = rangeList[0].rangeEnum;
     else
         for (i = 1 ; i < QFVI_FIRST_VOLTAGE_RANGE ; i++)
             if (range <= rangeList[i].maxValue && range > rangeList[i - 1].maxValue)
                 rangeEnum = rangeList[i].rangeEnum;
     return rangeEnum;
 }
//
QFVI_RANGES QfviFindVRangeEnum (double range)
{   // Voltage ranges only, QFVI_RANGE_AUTO indicated not found.
 	int i;
     QFVI_RANGES rangeEnum = QFVI_RANGE_AUTO;

     range = fabs(range)*0.999;
     if (range <= rangeList[QFVI_FIRST_VOLTAGE_RANGE].maxValue)
         rangeEnum = rangeList[QFVI_FIRST_VOLTAGE_RANGE].rangeEnum;
     else
         for (i = QFVI_FIRST_VOLTAGE_RANGE + 1; i < RANGELIST_SIZE ; i++)
             if (range <= rangeList[i].maxValue && range > rangeList[i - 1].maxValue)
                 rangeEnum = rangeList[i].rangeEnum;
     return rangeEnum;
 }

struct RailRangeXlate
{
	 QFVI_POWER_RAIL rail;
     double minV;
	 double minRailV;
	 double maxV;
	 double maxRailV;
};


static RailRangeXlate railVRangeListNormal [QFVI_RAIL_LAST+1] =
{
	QFVI_RAIL_ZERO, -QFVI_MAX_BALANCED_MODE_VOLTAGE, -36.0, QFVI_MAX_BALANCED_MODE_VOLTAGE, 36.0,		// QFVI_RAIL_ZERO
	QFVI_RAIL_NEG, -QFVI_MAX_STACKED_MODE_VOLTAGE, -70.0, 1.0, 11.0,		// QFVI_RAIL_NEGATIVE
	QFVI_RAIL_POS, -1.0, 9.0, QFVI_MAX_STACKED_MODE_VOLTAGE, 70.0,			// QFVI_RAIL_POSITIVE
	QFVI_RAIL_LAST, 0,0,0,0,							// QFVI_RAIL_NO_CHANGE
	QFVI_RAIL_LAST, 0,0,0,0,							// QFVI_RAIL_AUTO
	QFVI_RAIL_LAST, 0,0,0,0							// QFVI_RAIL_LAST
};

static RailRangeXlate railVRangeListContinuous [QFVI_RAIL_LAST+1] =
{
	QFVI_RAIL_ZERO, -QFVI_MAX_BALANCED_MODE_VOLTAGE, -36.0, QFVI_MAX_BALANCED_MODE_VOLTAGE, 36.0,		// QFVI_RAIL_ZERO
	QFVI_RAIL_NEG, -QFVI_MAX_STACKED_MODE_VOLTAGE, -70.0, -9.0, 11.0,		// QFVI_RAIL_NEGATIVE
	QFVI_RAIL_POS,  9.0, 9.0, QFVI_MAX_STACKED_MODE_VOLTAGE, 70.0,			// QFVI_RAIL_POSITIVE
	QFVI_RAIL_LAST, 0,0,0,0,							// QFVI_RAIL_NO_CHANGE
	QFVI_RAIL_LAST, 0,0,0,0,							// QFVI_RAIL_AUTO
	QFVI_RAIL_LAST, 0,0,0,0							// QFVI_RAIL_LAST
};

BOOL QfviIsQfvi (UINT slot)
{
    StiQfviBoard* testHeadBoard = QfviGetTestHeadBoard (slot);
    if (testHeadBoard)
         return TRUE;
     return FALSE;
}


BOOL QfviCheckClamps (double clampHi, double clampLo, double clampRange)
{
     BOOL valid = TRUE;
     double clampDiff = clampHi - clampLo;
     double minimumClampDiff = clampRange * 0.04;
     if (clampDiff < minimumClampDiff)
     {
         char message[512];
         sprintf (message, LoadIDriverString (IDS_OVIDRIVER_TRACE20), clampLo, clampHi, clampRange); //"Clamp values are invalid.  Low clamp (%lf) must be 4 percent below high clamp (%lf) on range (%lf)."
         TraceDriver (message);
         valid = FALSE;
     }
	 clampHi = fabs(clampHi);
	 clampHi -= (clampHi * 0.000001);    // For when constants are not exact.
	 clampLo = fabs(clampLo);
	 clampLo -= (clampLo * 0.000001);    // For when constants are not exact.
     if (clampHi > clampRange || clampLo > clampRange)
     {
         char message[512];
         sprintf (message, LoadIDriverString (IDS_OVIDRIVER_TRACE24), clampLo, clampHi, clampRange); // "Clamp values are invalid.  Low clamp (%lf)  and hi clamp (%lf) must less than clamp range (%lf)."
        TraceDriver (message);
         valid = FALSE;
     }
     return valid;
}


static QFVI_RANGES GetCurrentMeasureRange (UINT slot, UINT pin)
{
//--------------------------------------------------------------------------------
// Get range from the shared memory hardware status data shadow.
// If the hardware status shadow is not set up, then use the register shadow.
//--------------------------------------------------------------------------------
    StiQfviBoard* testHeadBoard = QfviGetTestHeadBoard (slot);
    QFVI_RANGES range = QFVI_RANGE_AUTO;
    if (testHeadBoard)
	{
		const StiQfviShadow& shadow = testHeadBoard->GetShadow();
		if (shadow.GetMode(pin) == QFVI_MODE_CURRENT)
	        range = testHeadBoard->GetShadow().GetRange (pin);
		else if (shadow.GetMode(pin) == QFVI_MODE_VOLTAGE)
			range = testHeadBoard->GetShadow().GetIClampRange (pin);
	}
    else
    {
		QFVI_DEBUG_ASSERT(0);
    }
    return range;
}

static void ForceClamps (UINT slot, UINT pin, double valueP, double valueN, QFVI_RANGES range)
{
	double fullRange = QfviGetFullScaleClampValue(range);
	double unitsPerBit = ( fullRange / (double)0x0FFF);

	double gain = QfviGetClampGainValue (range);
	double offset = QfviGetClampOffsetValue (range);

	valueP = valueP*gain + offset;
	valueN = (-valueN)*gain + offset;

 	if (valueP < 0.0)
 		valueP = 0;
 	if (valueN < 0.0)
 		valueN = 0;

	if (valueP > fullRange) 
		valueP = fullRange;

	if (valueN > fullRange) 
		valueN = fullRange;

	// Negative clamp first

	STEPREG clampValueN = ((STEPREG) (valueN / unitsPerBit)) & 0xfff;
	STEPREG clampValueP = ((STEPREG) (valueP / unitsPerBit)) & 0xfff;
	clampValueP |= 0x8000;

    WriteRegister (slot, QFVI_CDAC_BASE+(pin%4)*0x10 + (pin/4)*0x100, clampValueN);
	WriteRegister (slot, QFVI_CDAC_BASE+(pin%4)*0x10 + (pin/4)*0x100, clampValueP);
 }

// ! This function updates Clamp DAC register with new values for positive and negative clamps
// ! If updateRange is TRUE, then it will also send a pulse to load new data into the hardware.
static void ForceVClamps (UINT slot, UINT pin, double valueP, double valueN, QFVI_RANGES range, BOOL updateRange=TRUE)
{
	ForceClamps (slot, pin, valueP, valueN, range);
	if (updateRange) 
		WriteRegister (slot, QFVI_FMODE_BASE + ((pin%4)*0x10) + (pin/4)*0x100, 0x8000);
}

// ! This function updates Clamp DAC register with new values for positive and negative clamps
// ! If updateRange is TRUE, then it will also program clamps range and will send a pulse to load new data into the hardware.
static void ForceIClamps(UINT slot, UINT pin, double valueP, double valueN, QFVI_RANGES range, BOOL updateRange=TRUE)
{
	ForceClamps (slot, pin, valueP, valueN, range);
	if (updateRange) {
		int rangeIndex = FindRangeEnumIndex(range);
		if (rangeIndex != -1)
		{
			STEPREG rangeReg = rangeList[rangeIndex].registerMask;
			rangeReg |= 0x8000; // load settings 
			WriteRegister (slot, QFVI_FMODE_BASE + ((pin%4)*0x10) + (pin/4)*0x100, rangeReg);
		}
		else
			WriteRegister (slot, QFVI_FMODE_BASE + ((pin%4)*0x10) + (pin/4)*0x100, 0x8000);
	}
}

static void ForceDac(UINT slot, UINT pin, double value, QFVI_RANGES range)
{
     StiQfviCalibration* calibration = GetCalibration(slot);
     if (calibration)
         if (QfviGetTestHeadBoard(slot)->GetCalibrated() == CCV_PASSED)
         {
             double gain   = calibration->GetForceGain(pin, range);
             double offset = calibration->GetForceOffset(pin, range);
             value -= offset;
             value *= gain;
         }

     double unitsPerBit = ((QfviGetFullScaleRangeValue(range) * 2.0) / (double)0xFFFF);
     int dacIntValue = (int) (value / unitsPerBit);
     if (dacIntValue >  32767)
 	{
         dacIntValue =  32767;
 		TraceDriver("Dac value overrange corrected to maximum.");
 	}
     if (dacIntValue < -32768)
 	{
         dacIntValue = -32768;
 		TraceDriver("Dac value underrange corrected to minimum.");
 	}
     STEPREG dacValue = (STEPREG)(dacIntValue + 32768);
     UINT pinAddress = QFVI_FDAC_BASE + ((pin%4) * 0x10) + (pin/4)*0x100;
     WriteRegister (slot, pinAddress, dacValue);
 }

struct QfviBandWidthXlate
{
    double  maxValue;    // Hz
    STEPREG bandWidthValue;
};

#define QFVI_BANDWIDTHLIST_SIZE 8
#define QFVI_BAND_NOCHANGE 0

static QfviBandWidthXlate bandWidthList [QFVI_BANDWIDTHLIST_SIZE] = 
{
      5000.0,   0x0080,
     10000.0,   0x0090,
     20000.0,   0x00A0,
     40000.0,   0x00B0,
     80000.0,   0x00C0,
    160000.0,   0x00D0,
    320000.0,   0x00E0,
    640000.0,   0x00F0
};

static int FindBandWidthIndex (double bandWidth)
{
    for (int i = 1 ; i < QFVI_BANDWIDTHLIST_SIZE ; i++)
        if (bandWidth <= (bandWidthList[i].maxValue*0.99)) // we are rounding down
            return i-1;
    return QFVI_BANDWIDTHLIST_SIZE - 1;
    //return -1;
}

static void ShadowBandWidth (UINT slot, UINT pin, double bandWidth)
{
    StiQfviBoard* testHeadBoard = QfviGetTestHeadBoard (slot);
    if (testHeadBoard)
        testHeadBoard->ShadowBandWidth (pin, bandWidth);
}

static STISTATUS ForceBandWidth(UINT slot, UINT pin, double bandWidth, BOOL apply = TRUE)
{
    if (bandWidth != QFVI_BAND_NOCHANGE)
    {
        STEPREG bandWidthReg = bandWidthList[0].bandWidthValue;
        double  actualBandWidth = bandWidthList[0].maxValue;
        bandWidth = fabs(bandWidth);
        int bandWidthIndex = FindBandWidthIndex(fabs(bandWidth));
        if (bandWidthIndex >= 0)
        {
            bandWidthReg = bandWidthList[bandWidthIndex].bandWidthValue;
            actualBandWidth = bandWidthList[bandWidthIndex].maxValue;
        }
        else
        {
            TraceDriver ("Invalid bandwidth setting.");
            return STISTATUS_ERROR;
        }
		if (apply) 
			bandWidthReg|= 0x8000;
        WriteRegister (slot, QFVI_FMODE_BASE + ((pin%4)*0x10) + (pin/4)*0x100, bandWidthReg);
        ShadowBandWidth (slot, pin, actualBandWidth);
    }
    return STISTATUS_OK;
}
////////////
struct QfviLoopGainXlate
{
    double  maxValue;    // Hz
    STEPREG loopGainValue;
};

#define QFVI_LOOPGAINLIST_SIZE 3
#define QFVI_LOOPGAIN_NOCHANGE (TR_NO_FLOAT)

static QfviLoopGainXlate loopGainList [QFVI_LOOPGAINLIST_SIZE] = 
{
      0.0,   0x8000,
	  2.0,   0xB000,
      4.0,   0xC000
//	  8.0,   0xD000,
//     16.0,   0xE000,
//     32.0,   0xF000
};

static int FindLoopGainIndex (double value)
{
    for (int i = 1 ; i < QFVI_LOOPGAINLIST_SIZE ; i++)
        if (value <= (loopGainList[i].maxValue*0.99)) // we are rounding down
            return i-1;
    //return -1;
	return QFVI_LOOPGAINLIST_SIZE - 1;
}

static void ShadowLoopGain (UINT slot, UINT pin, double gain)
{
    StiQfviBoard* testHeadBoard = QfviGetTestHeadBoard (slot);
    if (testHeadBoard)
        testHeadBoard->ShadowLoopGain (pin, gain);
}

static STISTATUS ForceLoopGain(UINT slot, UINT pin, double loopGain, BOOL apply = TRUE)
{
    if (loopGain != QFVI_LOOPGAIN_NOCHANGE)
    {
        STEPREG loopGainReg = loopGainList[0].loopGainValue;
        double  actualLoopGain = loopGainList[0].maxValue;
        loopGain = fabs(loopGain);
        int loopGainIndex = FindLoopGainIndex(fabs(loopGain));
        if (loopGainIndex >= 0)
        {
            loopGainReg = loopGainList[loopGainIndex].loopGainValue;
            actualLoopGain = loopGainList[loopGainIndex].maxValue;
        }
        else
        {
            TraceDriver ("Invalid proportional gain setting.");
            return STISTATUS_ERROR;
        }

        WriteRegister (slot, QFVI_MMODE_BASE + ((pin%4)*0x10) + (pin/4)*0x100, loopGainReg);
		if (apply) 
			WriteRegister (slot, QFVI_FMODE_BASE + ((pin%4)*0x10) + (pin/4)*0x100, 0x8000);
        ShadowLoopGain (slot, pin, actualLoopGain);
    }
    return STISTATUS_OK;
}

// //////////
STISTATUS QfviReadChannelRegister (UINT slot, UINT reg, STEPREG* data)
{
	ReadRegister(slot, reg, data);
	ReadRegister(slot, reg, data);
	//ReadRegister (slot, 0x92+(pin*4), data);
	return STISTATUS_OK;
}

STISTATUS QfviBoardInit (UINT slot)
{
	int i,j;
    slot = ValidQfviSlot (slot);
	StiQfviBoard* qfviBoard;
	STEPREG data(0);
	STISTATUS status = STISTATUS_OK;

    if (slot != INVALIDSLOT)
    {
		qfviBoard = QfviGetTestHeadBoard(slot);
		UINT qfviPins = QfviChannelCount(slot);

		WriteRegister (slot, QFVI_BRD_CSR, 1); // reset primary FPGA and all CPLDs
		WaitWithSlotWrite(4, slot);

		for (i = 0 ; i < qfviPins ; i++)
		{
			UpdateRelayGndComm(slot, i);
		}
		WaitWithSlotWrite(2500, slot);

		for (i = 0 ; i < qfviPins ; i++)
		{
			if (qfviBoard)
			{
				qfviBoard->ModShadow().ResetChannelState(*(qfviBoard->ModShadow().GetChannelStatePtr(i)));
				qfviBoard->ShadowInterconnectMode(i, "d1i1", i, 0, 0); // switch the channel into independent mode
				qfviBoard->ShadowPowerRails(i,1.,-1., 10., 10.,QFVI_RAIL_ZERO);
			}

			QfviSetPowerRails(slot, i, TR_NO_FLOAT, TR_NO_FLOAT); // to update the shadow
			QfviWaitForRailsReady (slot, i);

			QfviSetVoltage (slot, i, 0.0, QFVI_RANGE_60V, 0, FALSE);
			QfviSetCurrent (slot, i, 0.0, QFVI_RANGE_5A, 0, FALSE);
            QfviSetMeasure(slot, i, QFVI_MODE_VOLTAGE, QFVI_RANGE_60V, TRUE);

			ShadowVClamps (slot, i, 25., -25., QFVI_RANGE_60V);
			ShadowIClamps (slot, i, 0.00000468, -0.00000468, QFVI_RANGE_5UA);

			ShadowConnection(slot, i, QFVI_DISCONNECTED, QFVI_GATE_SWITCH);
            ShadowRange (slot, i, QFVI_RANGE_5A, QFVI_MODE_CURRENT); // to update the shadow
            QfviGateOff (slot, i, QFVI_GATEOFF_LOW_Z); // We can't use QFVI_FAGEOFF_DEFAULT because we need to initialize gate off DAC
            ShadowForce   (slot, i, 0.0);
			for (j = 0 ; j < QFVI_RELAY_LAST ; j++)
				ShadowRelay(slot, i, (QFVI_RELAY_SET)j, QFVI_RELAY_OPEN);
			ShadowRelay(slot, i, QFVI_RELAY_LOCAL_HS, QFVI_RELAY_CLOSE);
			ShadowRelay(slot, i, QFVI_RELAY_LOCAL_LS, QFVI_RELAY_CLOSE);
			ShadowRelay(slot, i%4, QFVI_RELAY_GND_COMM, QFVI_RELAY_CLOSE);

			qfviBoard->ModShadow().SetDutyCycleModeOverride(i, FALSE);

			if (isQfviXBoard(slot) && i < 4)
			{
				WriteRegister (slot, QFVI_RLY_BASE + i, 0x2000);
				ShadowRelay(slot, i, QFVI_RELAY_FORCE_CAL_L, QFVI_RELAY_OPEN);
			}
			else
				QfviSetRelays(slot, i, QFVI_RELAY_CLOSE, QFVI_RELAY_FORCE_CAL_L);
		}
		if (QfviChannelCount(slot) == QFVIX_PINS) // is QFVIx ?
			ResetTransientDetect(slot);	// reset all Transient Detect registers and programming DACs

		if (qfviBoard)
			qfviBoard->ShadowCalBusGroundDisabled(FALSE);
		
		if (!isQfviXBoard(slot))
		{
//  SPR-153696
//			if (qfviBoard->GetInterfaceFPGARev() < 16)
//				QfviSetRelays(slot, 0, QFVI_RELAY_CLOSE, QFVI_RELAY_LOW_GND);
//			else
//			{
		    WriteRegister(slot, QFVI_RLY_CAL_I, 0x400); // delayed closing of QFVI_RELAY_LOW_GND (5ms delay)
			ShadowRelay(slot, 0, QFVI_RELAY_LOW_GND, QFVI_RELAY_CLOSE);
//			}
		}

		if (isQfviXBoard(slot))
			OpenAllPhxAdaptorRly(slot);
	}

	ReadRegister(slot, QFVI_BRD_CSR, &data);

	if ((data & 0x14)!=0x14 && !IsHWEmulating() ) {
		TraceDriver("Qfvi: Power supply check failed - check cable!");
		status = STISTATUS_ERROR;
	}

	return status;
}

BOOL      QfviSyncShadow(UINT slot)
{
     return TRUE;
}
STISTATUS QfviUseCalibrationBus(UINT slot)
{
	StiQfviBoard* board = QfviGetTestHeadBoard (slot);
	if (board) 
	{
		board->ShadowCalBusGroundDisabled(TRUE);
		if (!isQfviXBoard(slot))
		QfviSetRelays(slot, 0, QFVI_RELAY_OPEN, QFVI_RELAY_LOW_GND);		
		for (int i = 0 ; i < 4 ; i++)
			QfviSetRelays(slot, i, QFVI_RELAY_OPEN, QFVI_RELAY_FORCE_CAL_L);
	}
	WaitWithSlotWrite(3000, slot); // just in case
	return STISTATUS_OK;
}

STISTATUS QfviChannelInit (UINT slot, UINT pin)
{
  	STISTATUS status = STISTATUS_OK;
	//UINT i;
    slot = ValidQfviSlot (slot);
    if (slot != INVALIDSLOT)
    {
			StiQfviBoard* qfviBoard = QfviGetTestHeadBoard (slot);
			//if (qfviBoard)
			//	qfviBoard->ShadowInterconnectMode(i, "i1", i, 0, 0); // switch the channel into independent mode
			QfviSetCurrent (slot, pin, 0.0, QFVI_RANGE_5MA, 0, FALSE);
			qfviBoard->ModShadow().SetDutyCycleModeOverride(pin, FALSE);

			QfviSetPowerRails (slot, pin, TR_NO_FLOAT, TR_NO_FLOAT);
            QfviGateOff    (slot, pin, QFVI_GATEOFF_DEFAULT);
            QfviDisconnect (slot, pin);
			if (!isQfviXBoard(slot))
			{
			QfviSetRelays(slot, pin, QFVI_RELAY_OPEN, QFVI_RELAY_METER);
			if (qfviBoard->IsCalBusGroundDisabled())
				QfviSetRelays(slot, pin, QFVI_RELAY_OPEN, QFVI_RELAY_LOW_GND);
			else
			{
//  SPR-153696
//				if (qfviBoard->GetInterfaceFPGARev() < 16)
//					QfviSetRelays(slot, pin, QFVI_RELAY_CLOSE, QFVI_RELAY_LOW_GND);
//				else
//				{
				WriteRegister(slot, QFVI_RLY_CAL_I, 0x400); // delayed closing of QFVI_RELAY_LOW_GND (5ms delay)
				ShadowRelay(slot, pin, QFVI_RELAY_LOW_GND, QFVI_RELAY_CLOSE);
//				}
			}
			}
			QfviSetRelays(slot, pin, QFVI_RELAY_OPEN, QFVI_RELAY_FORCE_CAL_H);
			if (qfviBoard->IsCalBusGroundDisabled())
				QfviSetRelays(slot, pin % 4, QFVI_RELAY_OPEN, QFVI_RELAY_FORCE_CAL_L);
			else
				QfviSetRelays(slot, pin % 4, QFVI_RELAY_CLOSE, QFVI_RELAY_FORCE_CAL_L);
            QfviSetMeasure(slot, pin, QFVI_MODE_VOLTAGE, QFVI_RANGE_60V, TRUE);
    }
    else
        status = STISTATUS_ERROR;
    return status;
}
QFVI_CLAMP_ALARM_STATE QfviClampAlarms(UINT slot, UINT pin)
{
	QFVI_CLAMP_ALARM_STATE alarm = QFVI_CLAMP_ALARM_NONE;
	StiQfviBoard* board = QfviGetTestHeadBoard (slot);
	if (board)
	{

		STEPREG data(0);
		QfviReadChannelRegister(slot, QFVI_CSR1_BASE+((pin%4)*0x10) + (pin/4)*0x100, &data);
		if ((data & 0x4) == 0x4)
			alarm = QFVI_ALARM_NEGATIVE;
		if ((data & 0x2) == 0x2)
			alarm = QFVI_ALARM_POSITIVE;
		if ((data & 0x6) == 0x6) 
			alarm = QFVI_CLAMP_ALARM_BOTH;
		board->ShadowClampAlarms(pin,alarm); 
	}
	return alarm;
}

STISTATUS QfviClearClampAlarms(UINT slot, UINT pin)
{
	StiQfviBoard* board = QfviGetTestHeadBoard (slot);
	if (board)
	{
		board->ShadowClampAlarms(pin,QFVI_CLAMP_ALARM_NONE); 
		WriteRegister(slot, QFVI_CSR1_BASE+((pin%4)*0x10) + (pin/4)*0x100, 0x02);
	}
	return STISTATUS_OK;
}

QFVI_GATE_ALARM_STATE QfviGateAlarms(UINT slot, UINT pin)
{
	StiQfviBoard* board = QfviGetTestHeadBoard (slot);
	QFVI_GATE_ALARM_STATE alarm = QFVI_GATE_ALARM_NONE; 
	if (board)
	{
		STEPREG data(0);
		QfviReadChannelRegister(slot, QFVI_CSR1_BASE+((pin%4)*0x10) + (pin/4)*0x100, &data);
		if ((data & 0x08) == 0x08) 
			alarm = QFVI_GATE_ALARM_BOTH;
		if ((data & 0x10) == 0x10)
			alarm = QFVI_GATE_ALARM_BOTH;
		if ((data & 0x18) == 0x18) 
			alarm = QFVI_GATE_ALARM_BOTH;

		board->ShadowGateAlarms(pin, alarm); 
	}
	return alarm;
}

STISTATUS QfviClearGateAlarms(UINT slot, UINT pin)
{
	StiQfviBoard* board = QfviGetTestHeadBoard (slot);
	if (board)
	{
		board->ShadowGateAlarms(pin,QFVI_GATE_ALARM_NONE); 
		WriteRegister(slot, QFVI_CSR1_BASE+((pin%4)*0x10) + (pin/4)*0x100, 0x08);
	}
	return STISTATUS_OK;
}

// Read Transient Detect alarm flags from instrument
QFVI_TRANSIENT_ALARM_STATE QfviTransientDetectAlarms(UINT slot, UINT pin)
{
	QFVI_TRANSIENT_ALARM_STATE alarm = QFVI_TRANSIENT_ALARM_NONE;
	StiQfviBoard* board = QfviGetTestHeadBoard (slot);
	if (board)
	{

		STEPREG data(0);
		QfviReadChannelRegister(slot, QFVI_THR_CTRL_BASE+(pin*2), &data);
		if ((data & 0x30) == 0x30)
			alarm = QFVI_TRANSIENT_ALARM_BOTH;
		else
		{
			if ((data & 0x10) == 0x10)
				alarm = QFVI_ALARM_TRANSIENT_LOWLIMIT;
			if ((data & 0x20) == 0x20)
				alarm = QFVI_ALARM_TRANSIENT_HIGHLIMIT;
		}
		board->ShadowTransientDetectAlarms(pin,alarm);
	}
	return alarm;
}

// Clear Transient Detect alarm flags in instrument by mask
STISTATUS QfviClearTransientDetectAlarms(UINT slot, UINT pin, QFVI_TRANSIENT_ALARM_STATE mask)
{
	StiQfviBoard* board = QfviGetTestHeadBoard (slot);
	if (board)
	{
		board->ShadowTransientDetectAlarms(pin, QFVI_TRANSIENT_ALARM_NONE, mask);
		if (mask == QFVI_TRANSIENT_ALARM_BOTH)
			WriteRegister(slot, QFVI_THR_CTRL_BASE+(pin*2), 0x30);
		else
		{
			if (mask & QFVI_ALARM_TRANSIENT_LOWLIMIT)
				WriteRegister(slot, QFVI_THR_CTRL_BASE+(pin*2), 0x10);
			if (mask & QFVI_ALARM_TRANSIENT_HIGHLIMIT)
				WriteRegister(slot, QFVI_THR_CTRL_BASE+(pin*2), 0x20);
		}
	}
	return STISTATUS_OK;
}

STISTATUS QfviConnectM	  (UINT*   slots,
                           UINT*   pins,
						   UINT cnt,
						   QFVI_CONNECTION_MODE mode,
						   QFVI_SWITCH_MODE switchMode)
{
	STISTATUS status = STISTATUS_OK;
	BOOL waitNeeded = FALSE;
	BOOL invalidPinFound = FALSE;
	UINT i;

//	#define	SHOW_TIME
#ifdef	SHOW_TIME
    double settlingTime = 0;
	struct timeval startTime;
	struct timeval elapsedTime[ 20 ];
	int	idx = 0;
	gettimeofday( &startTime, NULL );
#endif

	if (mode == QFVI_DISCONNECTED)
		return QfviDisconnectM(slots, pins, cnt);

	BOOL* gatedOn = new BOOL [cnt];
	if (!gatedOn)
		return STISTATUS_ERROR;

	for (i = 0; i < cnt; i++) 
	{
		pins[i] = ValidQfviPin  (slots[i], pins[i]);
		if (pins[i] != INVALIDPIN && mode <= QFVI_VM)
		{
			// Stage 1 Gate off
			gatedOn[i] = QfviIsGatedOn(slots[i], pins[i]);
			if (switchMode == QFVI_GATE_SWITCH && gatedOn[i])
				QfviGateOff(slots[i], pins[i], QFVI_GATEOFF_DEFAULT);

			StiQfviBoard* testHeadBoard = QfviGetTestHeadBoard (slots[i]);
			QFVI_CONNECTION_MODE oldMode = testHeadBoard->GetShadow().GetChannel(pins[i]).m_connection;
            if (oldMode == QFVI_DISCONNECTED)
			{
				waitNeeded = TRUE;
//				if (QfviIsV1Board(slots[i]))
//					longWaitNeeded = TRUE;
//				else
				 if (!testHeadBoard->IsCalBusGroundDisabled() &&
					  (testHeadBoard->GetShadow().GetRelay(pins[i] % 4, QFVI_RELAY_FORCE_CAL_L) == QFVI_RELAY_CLOSE))
					{
						WriteRegister (slots[i], QFVI_RLY_BASE + (pins[i] % 4), 0x2000);
						ShadowRelay(slots[i], pins[i] % 4, QFVI_RELAY_FORCE_CAL_L, QFVI_RELAY_OPEN);
					}
			}
		}
	}

#ifdef	SHOW_TIME
	gettimeofday( &elapsedTime[ idx++ ], NULL );
#endif

//	#define	ADD_WAIT
#ifdef	ADD_WAIT
	if (waitNeeded)
			WaitWithSlotWrite(3000, slots[0]);
#endif

	for (i = 0; i < cnt; i++) 
	{
		pins[i] = ValidQfviPin  (slots[i], pins[i]);
		if (pins[i] != INVALIDPIN && mode <= QFVI_VM)
		{
            // Stage 2 Force relay
			//		if (switchMode == QFVI_GATE_SWITCH && gatedOn)
			// 	 		WaituSec (GetHotSwitchDelay (slot, pin));
			switch (mode)
			{
			case QFVI_LOCAL:
				//	open QFVI_RELAY_LS and QFVI_RELAY_HS
				// close QFVI_RELAY_LOCAL_LS
				WriteRegister (slots[i], QFVI_RLY_BASE+(pins[i]%4) + (pins[i]/4)*0x100, 0x03A0);
				// close QFVI_RELAY_LOCAL_HS
				WriteRegister ( slots[i], QFVI_CSR2_BASE+((pins[i]%4)*0x10 + (pins[i]/4)*0x100), 0x3);
				// close QFVI_RELAY_FORCE_H and QFVI_RELAY_FORCE_L
				// can this write be combined with previous one?
				WriteRegister (slots[i], QFVI_RLY_BASE+(pins[i]%4) + (pins[i]/4)*0x100, 0x0C);
				WriteRegister (slots[i], QFVI_RLY_BASE+(pins[i]%4), 0x03);

				ShadowRelay(slots[i], pins[i], QFVI_RELAY_LS, QFVI_RELAY_OPEN);
				ShadowRelay(slots[i], pins[i], QFVI_RELAY_HS, QFVI_RELAY_OPEN);
				ShadowRelay(slots[i], pins[i], QFVI_RELAY_LOCAL_LS, QFVI_RELAY_CLOSE);
				ShadowRelay(slots[i], pins[i], QFVI_RELAY_LOCAL_HS, QFVI_RELAY_CLOSE);
				ShadowRelay(slots[i], pins[i], QFVI_RELAY_FORCE_H, QFVI_RELAY_CLOSE);
				ShadowRelay(slots[i], pins[i]%4, QFVI_RELAY_FORCE_L, QFVI_RELAY_CLOSE);
			break;
			case QFVI_VM:
				// we don't have vm support in the hardware 
				// so it'll connect remote and force zero current
				QfviGateOff(slots[i], pins[i], QFVI_GATEOFF_HIGH_Z);
				gatedOn[i] = FALSE;
				// no break statement should be here

			case QFVI_REMOTE:
				// open QFVI_RELAY_LOCAL_HS
				WriteRegister ( slots[i], QFVI_CSR2_BASE+((pins[i]%4)*0x10 + (pins[i]/4)*0x100), 0x2);

				//	open QFVI_RELAY_LOCAL_LS 
				// close QFVI_RELAY_LS and QFVI_RELAY_HS
				// close QFVI_RELAY_FORCE_H and QFVI_RELAY_FORCE_L
				WriteRegister (slots[i], QFVI_RLY_BASE+(pins[i]%4) + (pins[i]/4)*0x100, 0x02FC);
				WriteRegister (slots[i], QFVI_RLY_BASE+(pins[i]%4), 0x03);

				ShadowRelay(slots[i], pins[i], QFVI_RELAY_LS, QFVI_RELAY_CLOSE);
				ShadowRelay(slots[i], pins[i], QFVI_RELAY_HS, QFVI_RELAY_CLOSE);
				ShadowRelay(slots[i], pins[i], QFVI_RELAY_LOCAL_LS, QFVI_RELAY_OPEN);
				ShadowRelay(slots[i], pins[i], QFVI_RELAY_LOCAL_HS, QFVI_RELAY_OPEN);
				ShadowRelay(slots[i], pins[i], QFVI_RELAY_FORCE_H, QFVI_RELAY_CLOSE);
				ShadowRelay(slots[i], pins[i]%4, QFVI_RELAY_FORCE_L, QFVI_RELAY_CLOSE);
			break;
			}
		}
		else
			invalidPinFound = TRUE;
	}

#ifdef	SHOW_TIME
	gettimeofday( &elapsedTime[ idx++ ], NULL );
#endif

	if (waitNeeded) // oldMode == QFVI_DISCONNECTED
	{
//		if (longWaitNeeded) // V1 board
//			WaituSec(9000);
//		else
		WaitWithSlotWrite(2000, slots[0]);

		for (i = 0; i < cnt; i++) 
		{
			if (pins[i] != INVALIDPIN && mode <= QFVI_VM)
			{
				// 	open QFVI_RELAY_GND_COMM 
				UpdateRelayGndComm(slots[i], pins[i]);
//				WriteRegister (slots[i], QFVI_RLY_BASE + (pins[i] % 4), 0x0800);
//				ShadowRelay(slots[i], pins[i] % 4, QFVI_RELAY_GND_COMM, QFVI_RELAY_OPEN);
			}
		}
		WaitWithSlotWrite(3000, slots[0]);
		//	WaitWithSlotWrite(2500, slots[0]);
	}

#ifdef	SHOW_TIME
	gettimeofday( &elapsedTime[ idx++ ], NULL );
#endif

	for (i = 0; i < cnt; i++) 
		if (pins[i] != INVALIDPIN && mode <= QFVI_VM)
		{
			ShadowConnection (slots[i], pins[i], mode, switchMode);
			if (switchMode == QFVI_GATE_SWITCH && gatedOn[i] && mode!=QFVI_VM)
				QfviGateOn(slots[i], pins[i]);
		}

#ifdef	SHOW_TIME
	gettimeofday( &elapsedTime[ idx++ ], NULL );
	printf( " QfviConnectM      " ); 
	double	prevTime = 0.0;	
	double	testTime = 0.0;	
	for ( int num = 0; num < idx; num++ )
	{
		testTime = (double)( elapsedTime[ num ].tv_sec - startTime.tv_sec ) 
								+ (double( elapsedTime[ num ].tv_usec - startTime.tv_usec ) * 1e-6); 
		printf( "%3d %9.6f :: ", num + 1, testTime - prevTime ); 
		prevTime = testTime;
	}
	printf( " Total Time %9.6f\n", testTime );
#endif
#undef	SHOW_TIME

	if (invalidPinFound) {
		TraceDriver ("Parameter error in QfviConnectM() function call."); 
		status = STISTATUS_ERROR;
	}
	delete[] gatedOn;
	return status;
}

 STISTATUS QfviConnect         (UINT slot, UINT pin, QFVI_CONNECTION_MODE mode, QFVI_SWITCH_MODE switchMode)
{
	STISTATUS status = STISTATUS_OK;
	if (mode == QFVI_DISCONNECTED)
		return QfviDisconnect(slot, pin);

	pin  = ValidQfviPin  (slot, pin);

	if (pin != INVALIDPIN && mode <= QFVI_VM)
	{
		// Stage 1 Gate off
		BOOL gatedOn = QfviIsGatedOn(slot, pin);
		if (switchMode == QFVI_GATE_SWITCH && gatedOn)
			QfviGateOff(slot, pin, QFVI_GATEOFF_DEFAULT);
		// Stage 2 Force relay
//		if (switchMode == QFVI_GATE_SWITCH && gatedOn)
//			WaituSec (GetHotSwitchDelay (slot, pin));


		StiQfviBoard* qfviBoard;
		switch (mode)
		{
		case QFVI_LOCAL:

			qfviBoard = QfviGetTestHeadBoard (slot);
//			if (!qfviBoard->IsCalBusGroundDisabled() && !QfviIsV1Board(slot))
			if (!qfviBoard->IsCalBusGroundDisabled())
			{
				WriteRegister (slot, QFVI_RLY_BASE + (pin % 4), 0x2000);
				ShadowRelay(slot, pin % 4, QFVI_RELAY_FORCE_CAL_L, QFVI_RELAY_OPEN);
//	#define	ADD_WAIT
#ifdef	ADD_WAIT
				WaitWithSlotWrite(3000, slot);
#endif
			}

			//	open QFVI_RELAY_LS and QFVI_RELAY_HS
			// close QFVI_RELAY_LOCAL_LS
			WriteRegister (slot, QFVI_RLY_BASE+(pin%4) + (pin/4)*0x100, 0x03A0);
			// close QFVI_RELAY_LOCAL_HS
			WriteRegister ( slot, QFVI_CSR2_BASE+((pin%4)*0x10) + (pin/4)*0x100, 0x3);
			// close QFVI_RELAY_FORCE_H and QFVI_RELAY_FORCE_L
			// can this write be combined with previous one?
			WriteRegister (slot, QFVI_RLY_BASE+(pin%4) + (pin/4)*0x100, 0x0C);
			WriteRegister (slot, QFVI_RLY_BASE+(pin%4), 0x03);

			ShadowRelay(slot, pin, QFVI_RELAY_LS, QFVI_RELAY_OPEN);
			ShadowRelay(slot, pin, QFVI_RELAY_HS, QFVI_RELAY_OPEN);
			ShadowRelay(slot, pin, QFVI_RELAY_LOCAL_LS, QFVI_RELAY_CLOSE);
			ShadowRelay(slot, pin, QFVI_RELAY_LOCAL_HS, QFVI_RELAY_CLOSE);
			ShadowRelay(slot, pin, QFVI_RELAY_FORCE_H, QFVI_RELAY_CLOSE);
			ShadowRelay(slot, pin%4, QFVI_RELAY_FORCE_L, QFVI_RELAY_CLOSE);

//			if (QfviIsV1Board(slot))
//				WaituSec(9000);
//			else
#ifdef	ADD_WAIT
			WaitWithSlotWrite(2000, slot);
#endif
			// 	open QFVI_RELAY_GND_COMM and QFVI_RELAY_FORCE_L
			UpdateRelayGndComm(slot, pin);
//			WriteRegister (slot, QFVI_RLY_BASE + (pin % 4), 0x0800);
//			ShadowRelay(slot, pin % 4, QFVI_RELAY_GND_COMM, QFVI_RELAY_OPEN);
			break;

		case QFVI_REMOTE:

			qfviBoard = QfviGetTestHeadBoard (slot);
//			if (!qfviBoard->IsCalBusGroundDisabled() && !QfviIsV1Board(slot))
			if (!qfviBoard->IsCalBusGroundDisabled())
			{
				WriteRegister (slot, QFVI_RLY_BASE + (pin % 4), 0x2000);
				ShadowRelay(slot, pin % 4, QFVI_RELAY_FORCE_CAL_L, QFVI_RELAY_OPEN);
#ifdef	ADD_WAIT
				WaitWithSlotWrite(3000, slot);
#endif
			}

			// open QFVI_RELAY_LOCAL_HS
			WriteRegister ( slot, QFVI_CSR2_BASE+((pin%4)*0x10) + (pin/4)*0x100, 0x2);

			//	open QFVI_RELAY_LOCAL_LS 
			// close QFVI_RELAY_LS and QFVI_RELAY_HS
			// close QFVI_RELAY_FORCE_H and QFVI_RELAY_FORCE_L
			WriteRegister (slot, QFVI_RLY_BASE+(pin%4) + (pin/4)*0x100, 0x02FC);
			WriteRegister (slot, QFVI_RLY_BASE+(pin%4), 0x03);

			ShadowRelay(slot, pin, QFVI_RELAY_LS, QFVI_RELAY_CLOSE);
			ShadowRelay(slot, pin, QFVI_RELAY_HS, QFVI_RELAY_CLOSE);
			ShadowRelay(slot, pin, QFVI_RELAY_LOCAL_LS, QFVI_RELAY_OPEN);
			ShadowRelay(slot, pin, QFVI_RELAY_LOCAL_HS, QFVI_RELAY_OPEN);
			ShadowRelay(slot, pin, QFVI_RELAY_FORCE_H, QFVI_RELAY_CLOSE);
			ShadowRelay(slot, pin%4, QFVI_RELAY_FORCE_L, QFVI_RELAY_CLOSE);

//			if (QfviIsV1Board(slot))
//				WaituSec(9000);
//			else
#ifdef	ADD_WAIT
			WaitWithSlotWrite(2000, slot);
#endif
#undef	ADD_WAIT
			// 	open QFVI_RELAY_GND_COMM and QFVI_RELAY_FORCE_L
			UpdateRelayGndComm(slot, pin);
//			WriteRegister (slot, QFVI_RLY_BASE + (pin % 4), 0x0800);
//			ShadowRelay(slot, pin % 4, QFVI_RELAY_GND_COMM, QFVI_RELAY_OPEN);
			break;

		case QFVI_VM:
			// need to check what to do !!!
			// we don't have vm support in the hardware 
			// so it'll connect remote and force zero current
			QfviGateOff(slot, pin, QFVI_GATEOFF_HIGH_Z);
			QfviConnect(slot,pin, QFVI_REMOTE, QFVI_HOT_SWITCH);
			break;
		}

		ShadowConnection (slot, pin, mode, switchMode);
		if (switchMode == QFVI_GATE_SWITCH && gatedOn && mode!=QFVI_VM)
			QfviGateOn(slot, pin);
	}
	else
	{
		TraceDriver ("Parameter error in QfviConnect() function call."); 
		status = STISTATUS_ERROR;
	}
	return status;
}


STISTATUS QfviConnectModulation(UINT slot, UINT pin)
{
	// ripple input
	ShadowModulation (slot, pin, TRUE);
	BOOL gatedOn = QfviIsGatedOn(slot, pin); 
	if (gatedOn) 
		WriteRegister(slot, QFVI_CSR2_BASE+((pin%4)*0x10) + (pin/4)*0x100, 0xC); // close modulation relay
	
	return STISTATUS_OK;
}

STISTATUS QfviDisconnectM      (UINT* slots, UINT* pins, UINT cnt)
{
	STISTATUS status = STISTATUS_OK;
	BOOL waitNeeded = FALSE;
	BOOL invalidPinFound = FALSE;
	UINT i;

	BOOL* gatedOn = new BOOL [cnt];
	if (!gatedOn)
		return STISTATUS_ERROR;

	for (i = 0; i < cnt; i++) 
	{
		pins[i] = ValidQfviPin  (slots[i], pins[i]);
		if (pins[i] != INVALIDPIN)
		{
			StiQfviBoard* testHeadBoard = QfviGetTestHeadBoard (slots[i]);
			QFVI_SWITCH_MODE switchMode = testHeadBoard->GetShadow().GetSwitchMode (pins[i]);
			if (switchMode == QFVI_SWITCH_MODE_NO_CHANGE) 
				switchMode = QFVI_GATE_SWITCH;
			QFVI_CONNECTION_MODE oldMode = testHeadBoard->GetShadow().GetChannel(pins[i]).m_connection;

            // Stage 1 Gate off
			gatedOn[i] = QfviIsGatedOn(slots[i], pins[i]);
			if (switchMode == QFVI_GATE_SWITCH && gatedOn[i])
				QfviGateOff(slots[i], pins[i], QFVI_GATEOFF_DEFAULT);
			else
				gatedOn[i] =  FALSE;

			if (oldMode != QFVI_DISCONNECTED)
			{
				waitNeeded = TRUE;
//				if (QfviIsV1Board(slots[i]))
//					longWaitNeeded = TRUE;
			}

			// open: RLY_FORCE_CAL_H, RLY_HS, RLY_LS, RLY_FORCE_H, RLY_FORCE_L
			// close: RLY_LOCAL_LS
			WriteRegister (slots[i], QFVI_RLY_BASE + (pins[i]%4) + (pins[i]/4)*0x100, 0x83A8);
			if (!isQfviXBoard(slots[i]) || (testHeadBoard->GetShadow().GetChannel(getPairedPin(pins[i])).m_connection == QFVI_DISCONNECTED))
			{
				WriteRegister (slots[i], QFVI_RLY_BASE+(pins[i]%4), 0x02);
				ShadowRelay(slots[i], pins[i]%4, QFVI_RELAY_FORCE_L, QFVI_RELAY_OPEN);
			}
			// close: RLY_LOCAL_HS
			WriteRegister ( slots[i], QFVI_CSR2_BASE+((pins[i]%4)*0x10 + (pins[i]/4)*0x100), 0x3);
			ShadowRelay(slots[i], pins[i], QFVI_RELAY_FORCE_CAL_H, QFVI_RELAY_OPEN);
			//ShadowRelay(slots[i], pins[i] % 4, QFVI_RELAY_FORCE_CAL_L, QFVI_RELAY_OPEN);
			ShadowRelay(slots[i], pins[i], QFVI_RELAY_FORCE_H, QFVI_RELAY_OPEN);
			ShadowRelay(slots[i], pins[i], QFVI_RELAY_HS, QFVI_RELAY_OPEN);
			ShadowRelay(slots[i], pins[i], QFVI_RELAY_LS, QFVI_RELAY_OPEN);
			ShadowRelay(slots[i], pins[i], QFVI_RELAY_LOCAL_HS, QFVI_RELAY_CLOSE);
			ShadowRelay(slots[i], pins[i], QFVI_RELAY_LOCAL_LS, QFVI_RELAY_CLOSE);
		}
		else
			invalidPinFound = TRUE;
	}

	if (waitNeeded) 
	{
//		if (longWaitNeeded) //V1 board
//			WaituSec(4000);
//		else
#ifdef	ADD_WAIT
		WaitWithSlotWrite(1500, slots[0]);
#endif


//		BOOL oldFirmwarePresent = FALSE;  //  SPR-153696
		
		for (i = 0; i < cnt; i++)
		{
			if (pins[i] != INVALIDPIN)
			{
				if (!isQfviXBoard(slots[i]))
				{
					// close RLY_GND_COMM
					//					WriteRegister (slots[i], QFVI_RLY_BASE+pins[i], 0x0C00);
					//					ShadowRelay(slots[i], pins[i], QFVI_RELAY_GND_COMM, QFVI_RELAY_CLOSE);
					//StiQfviBoard* testHeadBoard = QfviGetTestHeadBoard (slots[i]);

//  SPR-153696
//					if (testHeadBoard->GetInterfaceFPGARev() < 16)
//						oldFirmwarePresent = TRUE;
//					else if (!testHeadBoard->IsCalBusGroundDisabled())
//					{
					WriteRegister (slots[i], QFVI_RLY_FORCE_CAL_L_DLY, 1 << (pins[i] % 4));
					ShadowRelay(slots[i], pins[i] % 4, QFVI_RELAY_FORCE_CAL_L, QFVI_RELAY_CLOSE);
//					}
				}
			}
		}
//  SPR-153696
//		if (oldFirmwarePresent)
//		{
//			WaitWithSlotWrite(1500, slots[0]); // not called on PHX
//			for (i = 0; i < cnt; i++) 
//				if (pins[i] != INVALIDPIN)
//				{
//					StiQfviBoard* testHeadBoard = QfviGetTestHeadBoard (slots[i]);
//					if (!testHeadBoard->IsCalBusGroundDisabled() && testHeadBoard->GetInterfaceFPGARev() < 16) 
//					{
//						WriteRegister (slots[i], QFVI_RLY_BASE + pins[i], 0x3000);
//						ShadowRelay(slots[i], pins[i]%4, QFVI_RELAY_FORCE_CAL_L, QFVI_RELAY_CLOSE);
//					}
//				}
//		}
	}

	for (i = 0; i < cnt; i++) 
		if (pins[i] != INVALIDPIN)
		{
			UpdateRelayGndComm(slots[i], pins[i]);
			ShadowConnection(slots[i], pins[i], QFVI_DISCONNECTED, QFVI_GATE_SWITCH);
			if (gatedOn[i])
				QfviGateOn(slots[i], pins[i]);
		}

	if (invalidPinFound) {
			TraceDriver ("Parameter error in QfviDisconnect() function call."); 
			status = STISTATUS_ERROR;
	}
	delete[] gatedOn;
	return status;
}


IDRIVERS_API STISTATUS QfviDisconnect      (UINT slot, UINT pin)
{

    STISTATUS status = STISTATUS_OK;
    pin  = ValidQfviPin  (slot, pin);

    if (pin != INVALIDPIN)
    {
        // Stage 1 Gate off
        BOOL gatedOn = QfviIsGatedOn(slot, pin);
        QFVI_SWITCH_MODE switchMode = QFVI_GATE_SWITCH;
        StiQfviBoard* testHeadBoard = QfviGetTestHeadBoard (slot);
        if (testHeadBoard)
            switchMode = testHeadBoard->GetShadow().GetSwitchMode (pin);
		if (switchMode == QFVI_SWITCH_MODE_NO_CHANGE) 
			switchMode = QFVI_GATE_SWITCH;
        if (switchMode == QFVI_GATE_SWITCH && gatedOn)
            QfviGateOff(slot, pin, QFVI_GATEOFF_DEFAULT);

		// open: RLY_FORCE_CAL_H,  RLY_HS, RLY_LS, RLY_FORCE_H, RLY_FORCE_L
		// close: RLY_LOCAL_LS
		WriteRegister (slot, QFVI_RLY_BASE+(pin%4) + (pin/4)*0x100, 0x83A8);
		if (!isQfviXBoard(slot) || (testHeadBoard->GetShadow().GetChannel(getPairedPin(pin)).m_connection == QFVI_DISCONNECTED))
		{
			WriteRegister (slot, QFVI_RLY_BASE+(pin%4), 0x02);
			ShadowRelay(slot, pin%4, QFVI_RELAY_FORCE_L, QFVI_RELAY_OPEN);
		}
		// close: RLY_LOCAL_HS
		WriteRegister ( slot, QFVI_CSR2_BASE+((pin%4)*0x10) + (pin/4)*0x100, 0x3);
		ShadowRelay(slot, pin, QFVI_RELAY_FORCE_CAL_H, QFVI_RELAY_OPEN);
		ShadowRelay(slot, pin%4, QFVI_RELAY_FORCE_CAL_L, QFVI_RELAY_OPEN);
		ShadowRelay(slot, pin, QFVI_RELAY_FORCE_H, QFVI_RELAY_OPEN);
		//ShadowRelay(slot, pin, QFVI_RELAY_FORCE_L, QFVI_RELAY_OPEN);
		ShadowRelay(slot, pin, QFVI_RELAY_HS, QFVI_RELAY_OPEN);
		ShadowRelay(slot, pin, QFVI_RELAY_LS, QFVI_RELAY_OPEN);
		ShadowRelay(slot, pin, QFVI_RELAY_LOCAL_HS, QFVI_RELAY_CLOSE);
		ShadowRelay(slot, pin, QFVI_RELAY_LOCAL_LS, QFVI_RELAY_CLOSE);

//		if (QfviIsV1Board(slot))
//            WaituSec(4000);
//		else
//	#define	ADD_WAIT
#ifdef	ADD_WAIT
		WaitWithSlotWrite(1500, slot);
#endif
#undef	ADD_WAIT

		if (!isQfviXBoard(slot) && !testHeadBoard->IsCalBusGroundDisabled())
		{
//  SPR-153696
//			if (testHeadBoard->GetInterfaceFPGARev() < 16)
//			{
//				WaitWithSlotWrite(1500, slot);
//				WriteRegister (slot, QFVI_RLY_BASE + pin, 0x3000);
//			}
//			else
			WriteRegister (slot, QFVI_RLY_FORCE_CAL_L_DLY, 1 << (pin % 4));
			ShadowRelay(slot, pin % 4, QFVI_RELAY_FORCE_CAL_L, QFVI_RELAY_CLOSE);
		}
		UpdateRelayGndComm(slot, pin);

        // disconnect calibration relays
		// do not disconnect per-board connections
		/*
		WriteRegister (slot, QFVI_RLY_CAL_BASE+pin, 0x02AA);

		ShadowRelay(slot, pin, QFVI_RELAY_METER, QFVI_RELAY_OPEN);
		ShadowRelay(slot, pin, QFVI_RELAY_LOW_GND, QFVI_RELAY_OPEN);
		ShadowRelay(slot, pin, QFVI_RELAY_CAL_CURRENT, QFVI_RELAY_OPEN);
		ShadowRelay(slot, pin, QFVI_RELAY_CAL_SENSE, QFVI_RELAY_OPEN);
		ShadowRelay(slot, pin, QFVI_RELAY_OVI_CAL_FORCE, QFVI_RELAY_OPEN);
		*/

        ShadowConnection(slot, pin, QFVI_DISCONNECTED, QFVI_GATE_SWITCH);
        if (switchMode == QFVI_GATE_SWITCH && gatedOn)
            QfviGateOn(slot, pin);
    }
    else
    {
        TraceDriver ("Parameter error in QfviDisconnect() function call.");
        status = STISTATUS_ERROR;
    }
    return status;

}

C_DRIVER_API IDRIVERS_API STISTATUS QfviDisconnectModulation(UINT slot, UINT pin)
{
	// ripple input
	ShadowModulation (slot, pin, FALSE);
/*
	BOOL gatedOn = QfviIsGatedOn(slot, pin); 
	if (gatedOn) 
*/
	WriteRegister(slot, QFVI_CSR2_BASE+((pin%4)*0x10) + (pin/4)*0x100, 0x8); // open modulation relay

	return STISTATUS_OK;
}

#define GATEOFF_RANGE QFVI_RANGE_5MA

C_DRIVER_API IDRIVERS_API STISTATUS QfviGateOff   (UINT slot, UINT pin, QFVI_GATEOFF_MODE mode)
{
 //--------------------------------------------------------------------------------
// Save the existing setup for the chann el, and turn channel off.
//--------------------------------------------------------------------------------
    STISTATUS status = STISTATUS_OK;
    pin  = ValidQfviPin  (slot, pin);
    if (pin != INVALIDPIN)
    {
	    StiQfviBoard* testHeadBoard = QfviGetTestHeadBoard (slot);
		if (testHeadBoard)
	    {
		    if (pin != INVALIDPIN && slot != INVALIDSLOT)
			{
                if (mode != QFVI_GATEOFF_DEFAULT)
                {
                    STEPREG gateDac = 0x8000;
                    StiQfviCalibration* calibration = testHeadBoard->GetCalibration();
                    if (calibration)
                        if (testHeadBoard->GetCalibrated() == CCV_PASSED)
                            if (mode == QFVI_GATEOFF_LOW_Z)
                                gateDac = calibration->GetLowZOffset(pin, GATEOFF_RANGE);
                            else
                                gateDac = calibration->GetHighZOffset(pin, GATEOFF_RANGE);
                    WriteRegister (slot, QFVI_GDAC_BASE + ((pin%4) * 0x10) + (pin/4)*0x100, gateDac);
                    ShadowGateOffMode(slot, pin, mode);
					if (mode == QFVI_GATEOFF_LOW_Z) 
					{
						WriteRegister (slot, QFVI_GATE_OFF_BASE + ((pin%4) * 0x10) + (pin/4)*0x100, 0x8000);
					}
					else
					{
						WriteRegister (slot, QFVI_GATE_OFF_BASE + ((pin%4) * 0x10) + (pin/4)*0x100, 0xC000);
					}
					//ShadowGateDac(slot, pin, gateDac);
                }
		WriteRegister(slot, QFVI_GATE_ON + (pin/4)*0x100, 0x2 << ((pin%4)*2));
                testHeadBoard->SetGated(pin, TRUE);
		/////////////
		QFVI_GATEOFF_MODE gateoffMode = testHeadBoard->GetShadow().GetGateOffMode(pin);
		QFVI_CHANNEL_MODE forceMode = testHeadBoard->GetShadow().GetMode(pin);
		if (gateoffMode == QFVI_GATEOFF_LOW_Z && forceMode == QFVI_MODE_CURRENT) 
		{		
			 double posClamp = testHeadBoard->GetShadow().GetVClampHi(pin);
			 double negClamp = testHeadBoard->GetShadow().GetVClampLo(pin);
			 QFVI_RANGES vRange = testHeadBoard->GetShadow().GetVClampRange(pin);
			 ForceVClamps(slot, pin, posClamp, negClamp, vRange, TRUE);
		}
		if (gateoffMode == QFVI_GATEOFF_HIGH_Z && forceMode == QFVI_MODE_VOLTAGE) 
		{		
			double posClamp = testHeadBoard->GetShadow().GetIClampHi(pin);
			double negClamp = testHeadBoard->GetShadow().GetIClampLo(pin);
			QFVI_RANGES iRange = testHeadBoard->GetShadow().GetIClampLastRange(pin);
			ForceIClamps(slot, pin, posClamp, negClamp, iRange, TRUE);
		}
		/////////////
			}
	        else
		    {
			    TraceDriver (LoadIDriverString (IDS_OVIDRIVER_TRACE8));
				status = STISTATUS_ERROR;
	        }
		}
	    else
		{
			TraceDriver (LoadIDriverString (IDS_OVIDRIVER_TRACE30));
	        status = STISTATUS_ERROR;
		}
	}
    else
    {
        TraceDriver (LoadIDriverString (IDS_OVIDRIVER_TRACE31));
        status = STISTATUS_ERROR;
    }

    return status;
}

C_DRIVER_API IDRIVERS_API STISTATUS QfviGateOn    (UINT slot, UINT pin)
{
    STISTATUS status = STISTATUS_OK;
    pin  = ValidQfviPin  (slot, pin);
    if (pin != INVALIDPIN)
    {
	    StiQfviBoard* testHeadBoard = QfviGetTestHeadBoard (slot);
		if (testHeadBoard)
	    {
		    if (pin != INVALIDPIN && slot != INVALIDSLOT)
			{
				QFVI_CONNECTION_MODE mode = testHeadBoard->GetShadow().GetChannel(pin).m_connection;
				if (mode==QFVI_VM)
					return STISTATUS_OK; // can't gate on in VM mode, we're supposed to force 0A
#if 0
				STEPREG reg = 0;
				QFVI_GATE_SOURCE gate_source;
				gate_source = testHeadBoard->GetShadow().GetGateSource(pin);
				if (gate_source == QFVI_GATE_SOURCE_NO_CHANGE) 
					gate_source = QFVI_CPU;

				if (gate_source!=QFVI_CPU) {
					WriteRegister(slot, QFVI_MEAS_GATE_BASE+(pin%4) + (pin/4)*0x100, 0x40);
					ShadowGateControl(slot, pin, QFVI_CPU, QFVI_EDGE, SYNCBUS_LINE_DISABLED);
				}
#else
				WriteRegister(slot, QFVI_MEAS_GATE_BASE+(pin%4) + (pin/4)*0x100, 0x40);
				ShadowGateControl(slot, pin, QFVI_CPU, QFVI_EDGE, SYNCBUS_LINE_DISABLED);
#endif
				WriteRegister(slot, QFVI_GATE_ON + (pin/4)*0x100, 0x3 << ((pin%4)*2));
                		testHeadBoard->SetGated(pin, FALSE);
		
		/////////////
				QFVI_GATEOFF_MODE gateoffMode = testHeadBoard->GetShadow().GetGateOffMode(pin);
				QFVI_CHANNEL_MODE forceMode = testHeadBoard->GetShadow().GetMode(pin);
				if (gateoffMode == QFVI_GATEOFF_LOW_Z && forceMode == QFVI_MODE_CURRENT) 
				{		
					 double posClamp = testHeadBoard->GetShadow().GetVClampHi(pin);
					 double negClamp = testHeadBoard->GetShadow().GetVClampLo(pin);
					 QFVI_RANGES vRange = testHeadBoard->GetShadow().GetVClampRange(pin);
					 ForceVClamps(slot, pin, posClamp, negClamp, vRange, TRUE);
				}
				if (gateoffMode == QFVI_GATEOFF_HIGH_Z && forceMode == QFVI_MODE_VOLTAGE) 
				{		
					double posClamp = testHeadBoard->GetShadow().GetIClampHi(pin);
					double negClamp = testHeadBoard->GetShadow().GetIClampLo(pin);
					QFVI_RANGES iRange = testHeadBoard->GetShadow().GetIClampLastRange(pin);
					ForceIClamps(slot, pin, posClamp, negClamp, iRange, TRUE);
				}
		/////////////
		    }
			else
	        {
	            TraceDriver (LoadIDriverString (IDS_OVIDRIVER_TRACE8));
		        status = STISTATUS_ERROR;
		    }
	    }
		else
	    {
		    TraceDriver (LoadIDriverString (IDS_OVIDRIVER_TRACE29));
			status = STISTATUS_ERROR;
	    }
	}
    else
    {
        TraceDriver (LoadIDriverString (IDS_OVIDRIVER_TRACE32));
        status = STISTATUS_ERROR;
    }

    return status;
}

BOOL      QfviIsGatedOff(UINT slot, UINT pin)
{
	return !QfviIsGatedOn(slot, pin);
}

BOOL      QfviIsGatedOn (UINT slot, UINT pin)
{
	//read register? - pulse
    BOOL gated = TRUE;
    pin  = ValidQfviPin  (slot, pin);
    if (pin != INVALIDPIN)
	{
	    StiQfviBoard* testHeadBoard = QfviGetTestHeadBoard (slot);
	    if (testHeadBoard)
		    gated = ! testHeadBoard->GetGated (pin);
	}
    return gated;
}

UINT QfviChannelCount(UINT slot)
{
    UINT qfviPins = QFVI_PINS;
    StiQfviBoard* board = QfviGetTestHeadBoard (slot);
    if (board)
	   qfviPins = board->QfviPinsCount();
    return qfviPins;
}

BOOL      QfviIsRangeValid  (UINT slot, QFVI_RANGES range)
{
    BOOL validRange = QfviIsQfvi(slot);
	return validRange;
}

BOOL      QfviIsIRangeValid (UINT slot, QFVI_RANGES range)
{
    BOOL validRange = QfviIsQfvi(slot);
    if (validRange)
        if (range < QFVI_RANGE_5A || range >= QFVI_RANGE_AUTO)
            validRange = FALSE;
    return validRange;
}

BOOL      QfviIsVRangeValid (UINT slot, QFVI_RANGES range)
{
	BOOL validRange = QfviIsQfvi(slot);
	if (validRange)
		if (range >= QFVI_RANGE_1V)
			validRange = FALSE;
	return validRange;
}

BOOL      QfviIsMVRangeValid (UINT slot, QFVI_RANGES range)
{
	BOOL validRange = QfviIsQfvi(slot);
	if (validRange)
		if (range > QFVI_RANGE_1V)
			validRange = FALSE;
	return validRange;
}

BOOL QfviCheckMagnitude (double magnitude, double range)
{
//--------------------------------------------------------------------------------
// Ensure that the value does not exceed the range.
//--------------------------------------------------------------------------------
    BOOL valid = TRUE;
    if ((fabs (magnitude*0.999) > range))
    {
        char message[512];
        sprintf (message, LoadIDriverString (IDS_OVIDRIVER_TRACE25), magnitude, range);
        TraceDriver (message);
        valid = FALSE;
    }
    return valid;
}

//
#define QFVI_AUTO_RAIL_V_TOLERANCE 0.0

STISTATUS QfviSetPowerRailsVoltage(UINT slot, UINT pin, double minRail, double maxRail)
{
	double curMinRail, curMaxRail, newMinRail, newMaxRail;
	QFVI_POWER_RAIL railSwitch;
	int railAutoMode;

	if (minRail > maxRail) 
		return STISTATUS_ERROR;

#if 0
	printf( "\t\t  ###########   QfviSetPowerRailsVoltage ( slot %3d, pin %3d, minRail %8.3f, maxRail %8.3f )\n", slot, pin, minRail, maxRail );
#endif

	StiQfviBoard* testHeadBoard = QfviGetTestHeadBoard (slot);

	RailRangeXlate* railVRangeList = railVRangeListNormal;
	if (testHeadBoard->GetShadow().GetDutyCycleModeOverride(pin) != TR_NO_SHORT 
		&& testHeadBoard->GetShadow().GetDutyCycleModeOverride(pin))
		railVRangeList = railVRangeListContinuous;
	else
	{
		if (isQfviXBoard(slot))
		{
			int prPin = getPairedPin(pin);
			if (testHeadBoard->GetShadow().GetDutyCycleModeOverride(prPin) != TR_NO_SHORT
				&& testHeadBoard->GetShadow().GetDutyCycleModeOverride(pin))
				railVRangeList = railVRangeListContinuous;
		}
	}


	if (testHeadBoard) {
		curMinRail = testHeadBoard->GetShadow().GetPowerRail(pin, FALSE);
		curMaxRail = testHeadBoard->GetShadow().GetPowerRail(pin, TRUE);
		railSwitch = testHeadBoard->GetShadow().GetPowerRailSwitch(pin);
		railAutoMode = testHeadBoard->GetPowerRailsMode(pin);
		if (railAutoMode == TR_NO_SHORT) 
			railAutoMode = FALSE;

		if (curMinRail == TR_NO_FLOAT || curMaxRail == TR_NO_FLOAT)
			return STISTATUS_OK; // no rail change possible - we're in the sequence and don't know the previuos setting

		if (minRail >= curMinRail && maxRail <= curMaxRail && !railAutoMode)
			return STISTATUS_OK; // no rail change required

		if (railSwitch == QFVI_RAIL_LAST) 
			return STISTATUS_OK; // no rail change required - we're in the sequence

		if (minRail < railVRangeList[railSwitch].minV || maxRail > railVRangeList[railSwitch].maxV ) {
			// We can't get the required voltage without switching rail configuration
			if (!railAutoMode) 
				return STISTATUS_ERROR; // can't set this voltage (should we ignore this and just set the clamps in expert mode?)

			int i;
			for (i=0; i < QFVI_RAIL_LAST; i ++ ) 
				if (minRail >= railVRangeList[i].minV && maxRail <= railVRangeList[i].maxV ) 
				{
					railSwitch = railVRangeList[i].rail;
					break;
				}
			if (i == QFVI_RAIL_LAST)
				return STISTATUS_ERROR; // can't set this voltage

			switch (railSwitch) {
			case QFVI_RAIL_ZERO:
				newMinRail = max (minRail - QFVI_AUTO_RAIL_V_TOLERANCE, railVRangeList[railSwitch].minV );
				newMaxRail = min (maxRail + QFVI_AUTO_RAIL_V_TOLERANCE, railVRangeList[railSwitch].maxV );
				break;
			case QFVI_RAIL_NEG:
				newMinRail = max (minRail - QFVI_AUTO_RAIL_V_TOLERANCE, railVRangeList[railSwitch].minV );
				newMaxRail = railVRangeList[railSwitch].maxV;
				break;
			case QFVI_RAIL_POS:
				newMinRail = railVRangeList[railSwitch].minV;
				newMaxRail = min (maxRail + QFVI_AUTO_RAIL_V_TOLERANCE, railVRangeList[railSwitch].maxV );
				break;
			default:
				return STISTATUS_ERROR; // can't set this voltage
			}
		}
		else
		{   if (railAutoMode)
			{
				newMinRail = minRail;
				newMaxRail = maxRail;
			}
			else
			{
				newMinRail = min (minRail, curMinRail);
				newMaxRail = max (maxRail, curMaxRail);
			}
		}
		QFVI_POWER_RAIL switch_rail;
		if (railAutoMode)
			switch_rail = QFVI_RAIL_AUTO;
		else
			switch_rail = QFVI_RAIL_NO_CHANGE;

#if 0
	printf( "\t\t                QfviSetPowerRailsVoltage ( slot %3d, pin %3d, newMinRail %8.3f, newMaxRail %8.3f, switch_rail %3d )\n", 
			slot, pin, newMinRail, newMaxRail, switch_rail );
#endif

		return QfviProgramPowerRails(slot, pin, newMinRail, newMaxRail, switch_rail);
	}
	else
		return STISTATUS_ERROR;
}

static STISTATUS QfviSetVoltageRange(UINT slot, UINT pin, QFVI_RANGES vRange, double bandWidth, BOOL ampMeterCompensation, BOOL load = TRUE)
 {
     STISTATUS status = STISTATUS_OK;
     pin  = ValidQfviPin  (slot, pin);

     if (pin != INVALIDPIN && QfviIsVRangeValid (slot, vRange) /*&& bandWidth <= VMODE_MAX_BANDWIDTH*/)
     {
         int vRangeIndex = FindRangeEnumIndex(vRange);
         if (vRangeIndex >= 0)
         {
			 QfviCheckProgrammedPowerRails(slot,pin, vRange);
             STEPREG rangeReg = 0;
             rangeReg |= rangeList[vRangeIndex].registerMask;
             if (ampMeterCompensation)
                 rangeReg |= 0x3000;
			 else 
				 rangeReg |= 0x2000;
			 if (load) 
				 rangeReg |= 0x8000; // load settings

//             status = ForceBandWidth(slot, pin, bandWidth, FALSE);

             WriteRegister (slot, QFVI_FMODE_BASE + ((pin%4)*0x10) + (pin/4)*0x100, rangeReg);

			 StiQfviBoard* testHeadBoard = QfviGetTestHeadBoard (slot);
			 if (testHeadBoard->GetShadow().GetDutyCycleModeOverride(pin)!=TR_NO_SHORT
				 && testHeadBoard->GetShadow().GetDutyCycleModeOverride(pin) && load )
					WriteRegister(slot, QFVI_CSR2_BASE+((pin%4)*0x10) + (pin/4)*0x100, 0x2000);  // to reenable it

             ShadowRange (slot, pin, vRange, QFVI_MODE_VOLTAGE);
             ShadowAmpMeterComp(slot, pin, ampMeterCompensation);
        }
         else
         {   // Trace range error.
            TraceDriver (LoadIDriverString (IDS_OVIDRIVER_TRACE23));
             status = STISTATUS_ERROR;
         }
	
     }
     else
     {
         TraceDriver (LoadIDriverString (IDS_OVIDRIVER_TRACE6));
         status = STISTATUS_ERROR;
     }
     return status;
 }

 static STISTATUS QfviSetCurrentRange(UINT slot, UINT pin, QFVI_RANGES iRange, double bandWidth, BOOL ampMeterCompensation, BOOL load = TRUE)
 {
     STISTATUS status = STISTATUS_OK;
     pin  = ValidQfviPin  (slot, pin);

     if (pin != INVALIDPIN && QfviIsIRangeValid (slot, iRange))
     {
         int rangeIndex = FindRangeEnumIndex(iRange);
         if (rangeIndex != -1)
         {

			 QfviCheckProgrammedPowerRails(slot,pin, iRange);

             STEPREG rangeReg = rangeList[rangeIndex].registerMask;
			 if (ampMeterCompensation)
				 rangeReg |= 0x3000;
			 else 
				 rangeReg |= 0x2000;

			 if (load) 
				 rangeReg |= 0x8000; // load settings

			 rangeReg |= 0xe; // select force current mode
//             status = ForceBandWidth(slot, pin, bandWidth);
			 WriteRegister (slot, QFVI_FMODE_BASE + ((pin%4)*0x10) + (pin/4)*0x100, rangeReg);
             ShadowRange (slot, pin, iRange, QFVI_MODE_CURRENT);
             ShadowAmpMeterComp(slot, pin, ampMeterCompensation);
//             ReShadowIClamps (slot, pin, rangeList[rangeIndex].rangeEnum);  
         }
         else
         {   // Trace range error.
             TraceDriver (LoadIDriverString (IDS_OVIDRIVER_TRACE23));
             status = STISTATUS_ERROR;
         }
     }
     else
     {
         TraceDriver (LoadIDriverString (IDS_OVIDRIVER_TRACE7));
         status = STISTATUS_ERROR;
     }

     return status;
 }

//////////////////////////////////////
//
//	NOTE : for DCV use only
//
//////////////////////////////////////
//
 //--------------------------------------------------------------------------------
 //! Set the voltage clamps.  There is only one voltage clamp range.
 //--------------------------------------------------------------------------------

 STISTATUS QfviSetVClamps (UINT   slot,
                           UINT   pin,
                           double vClampHi,
                           double vClampLo,
                           QFVI_RANGES vClampRange)
 {
     STISTATUS status = STISTATUS_OK;
     pin  = ValidQfviPin  (slot, pin);
     vClampRange = QFVI_RANGE_60V;  // Override with only real choice.
	 BOOL validClamps = TRUE;

	 StiQfviBoard* testHeadBoard = QfviGetTestHeadBoard (slot);

	 int railAutoMode = testHeadBoard->GetPowerRailsMode(pin);
	 
	 if (railAutoMode == TR_NO_SHORT) 
		railAutoMode = FALSE;


	 if (vClampHi < vClampLo) 
		 validClamps = FALSE;


	 if (pin != INVALIDPIN && testHeadBoard && validClamps)
	 {
		 QFVI_CHANNEL_MODE mode = testHeadBoard->GetShadow().GetMode(pin);
		 if (mode == QFVI_MODE_CURRENT) {
			 if (!railAutoMode || QfviSetPowerRailsVoltage (slot, pin, vClampLo, vClampHi)== STISTATUS_OK)
			 {
				 ForceVClamps(slot, pin, vClampHi, vClampLo, vClampRange);
			 }
			 else{
				 char buffer[512];
				 sprintf(buffer,"Can't set power rails for minV=%f, maxV=%f in QfviSetVClamps() function call", vClampLo, vClampHi);
				 TraceDriver (buffer);
				 status = STISTATUS_ERROR;
			 }
		 }
		 ShadowVClamps (slot, pin, vClampHi, vClampLo, vClampRange);
	 }
     else
     {
         TraceDriver (LoadIDriverString (IDS_OVIDRIVER_TRACE8));
         status = STISTATUS_ERROR;
     }

     return status;
 }

 STISTATUS QfviSetIClamps (UINT   slot,
                           UINT   pin,
                           double iClampHi,
                           double iClampLo,
                           QFVI_RANGES iClampRange)
 {
 //--------------------------------------------------------------------------------
 // Set the clamps  and change range.
 //--------------------------------------------------------------------------------
     STISTATUS status = STISTATUS_OK;
     pin  = ValidQfviPin  (slot, pin);
     BOOL validClamps = TRUE;
     if (iClampRange == QFVI_RANGE_AUTO || iClampRange == QFVI_RANGE_NO_CHANGE)
     {
         iClampRange = QFVI_RANGE_NO_CHANGE;
     }
     else
     {
        validClamps = QfviIsIRangeValid (slot, iClampRange);
        if (validClamps)
            validClamps = QfviCheckMagnitude(iClampHi, QfviGetRangeValue(iClampRange));

        if (validClamps)
            validClamps = QfviCheckMagnitude(iClampLo, QfviGetRangeValue(iClampRange));
     }
     
     if (iClampHi < iClampLo) 
	 validClamps = FALSE;

     
     if (validClamps && pin != INVALIDPIN)
     {
		 if (iClampRange != QFVI_RANGE_NO_CHANGE)
		 {
			 int rangeIndex = FindRangeEnumIndex(iClampRange);
			 if (rangeIndex != -1)
			 {
				 STEPREG rangeReg = rangeList[rangeIndex].registerMask;
				 WriteRegister (slot, QFVI_FMODE_BASE + ((pin%4)*0x10) + (pin/4)*0x100, rangeReg);
			 }
			 else
			 {
				 TraceDriver ("Parameter error in QfviSetIClamps() call");
				 return STISTATUS_ERROR;
			 }
		 }
		 StiQfviBoard* testHeadBoard = QfviGetTestHeadBoard (slot);
		 if (testHeadBoard) {
			 QFVI_CHANNEL_MODE mode = testHeadBoard->GetShadow().GetMode(pin);
			 if (mode == QFVI_MODE_VOLTAGE) 
			 {
				 if (testHeadBoard->GetShadow().GetDutyCycleModeOverride(pin) != TR_NO_SHORT &&
					 testHeadBoard->GetShadow().GetDutyCycleModeOverride(pin))
				 {
					 double force = testHeadBoard->GetShadow().GetForce(pin);
					 if (force > 0.1) 
					 {
						 iClampLo = (iClampLo < -0.75) ? -0.75 : iClampLo;
					 }
					 else 
					 {
						 if ( isQfviXBoard( slot ) )
						 {
							 iClampLo = (iClampLo < -2.5) ? -2.5 : iClampLo;
						 }
						 else
						 {
							 iClampLo = (iClampLo < -1.5) ? -1.5 : iClampLo;
						 }
					 }

					 if (force < -0.1) 
					 {
						 iClampHi = (iClampHi > 0.75)?0.75 : iClampHi;
					 }
					 else
					 {
						 if ( isQfviXBoard( slot ) )
						 {
							 iClampHi = (iClampHi > 2.5) ? 2.5 : iClampHi;
						 }
						 else
						 {
							 iClampHi = (iClampHi > 1.5) ? 1.5 : iClampHi;
						 }
					 }
				 }
#if 0
	printf( "\t\t\t\t                ForceIClamps   ( slot %3d, pin %3d, iClampHi %8.3f, iClampLo %8.3f, iClampRange %3d )\n", 
			slot, pin, iClampHi, iClampLo, iClampRange );
#endif

				 ForceIClamps(slot, pin, iClampHi, iClampLo, iClampRange, TRUE);
			 }
		 }
#if 0
	printf( "\t\t\t\t  ###########   QfviSetIClamps ( slot %3d, pin %3d, iClampHi %8.3f, iClampLo %8.3f, iClampRange %3d )\n", 
			slot, pin, iClampHi, iClampLo, iClampRange );
#endif

	     ShadowIClamps (slot, pin, iClampHi, iClampLo, iClampRange);
     }
     else
     {
         TraceDriver ("Parameter error in QfviSetIClamps() call");
         status = STISTATUS_ERROR;
     }

     return status;
 }
/*
//! Multisite version
 STISTATUS QfviSetVoltageM (UINT*   slots,
									UINT*   pins,
									UINT cnt,
									double* forceVoltage,
									 QFVI_RANGES* vRange,
									 double bandWidth,
									 BOOL ampMeterCompensation)
 {
	 STISTATUS status = STISTATUS_OK;
	 int k, m;

	 int* needUpdate = new int[cnt];
	 UINT* notUniqueSlot = new UINT[cnt];
	 if (!needUpdate) 
		 return STISTATUS_ERROR;
	 
	 if (!notUniqueSlot) 
		 return STISTATUS_ERROR;

	 for (k=0;k<cnt;k++) {
		 notUniqueSlot[k] = 0;
		 for (m=0; m<k;m++) {
			 if (slots[k] == slots[m]) {
				 if (notUniqueSlot[m] == 0) 
					 notUniqueSlot[m] = 0x8000; //first occurence of this slot
				 UINT pin = (1 << pins[k]) | (1 << pins[m]);
				 notUniqueSlot[k] =  notUniqueSlot[k] | pin;
			 }
		 }
	 }


	 for (k=0;k<cnt;k++) {
		 pins[k]  = ValidQfviPin  (slots[k], pins[k]);
		 if (vRange[k] == QFVI_RANGE_AUTO)  // AutoRange
			 vRange[k] = QfviFindVRangeEnum (forceVoltage[k]);

		if (vRange[k] == QFVI_RANGE_AUTO)  // Range not found
			QFVI_DEBUG_ASSERT("QfviSetVoltage(): Autoranging failed")

		needUpdate[k] = QfviCheckMagnitude (forceVoltage[k], vRange[k]);
		needUpdate[k] &= (QfviSetPowerRailsVoltage (slots[k], pins[k], forceVoltage[k], forceVoltage[k])==STISTATUS_OK);
		if (needUpdate[k] && pins[k] != INVALIDPIN) {
			ForceDac(slots[k], pins[k], forceVoltage[k], vRange[k]);
			ShadowForce(slots[k], pins[k], forceVoltage[k]);
			if (!notUniqueSlot[k])
				QfviSetVoltageRange(slots[k], pins[k], vRange[k], bandWidth, ampMeterCompensation); // load changes in the hardware

			StiQfviBoard* testHeadBoard = QfviGetTestHeadBoard (slots[k]);
			if (!testHeadBoard) 
			{
				QFVI_DEBUG_ASSERT("QfviSetVoltage(): QfviBoard pointer is NULL")
				continue;
			}
			QFVI_RANGES currentRange = testHeadBoard->GetShadow().GetRange(pins[k]);
            if (currentRange != vRange[k] && notUniqueSlot[k]) 
				QfviSetVoltageRange(slots[k], pins[k], vRange[k], bandWidth, ampMeterCompensation, FALSE); // do no load changes in the hardware
		}
		else
		{
			if (needUpdate[k]) {
				TraceDriver (LoadIDriverString (IDS_OVIDRIVER_TRACE8));
			}
			else
			{
				char buffer[512];
				 sprintf(buffer,"Can't force %f V (power rails reconfiguration is required) in QfviSetVoltage() function call", forceVoltage[k]);
				 TraceDriver (buffer);
			}

			status = STISTATUS_ERROR;
		}
	 }
	 for (k=0;k<cnt;k++) {
		 if (needUpdate[k] && (notUniqueSlot[k] & 0x8000)) {
			 STEPREG bit;
			 bit = (notUniqueSlot[k] & 0xf) << 12;
			 WriteRegister(slots[k],QFVI_CH_CSR, bit);
		 }
	 }

	 delete[] notUniqueSlot;
	 delete[] needUpdate;
	 return status;
 }
*/
//
 STISTATUS QfviSetVoltage (UINT   slot,
                           UINT   pin,
                           double forceVoltage,
                           QFVI_RANGES vRange,
                           double bandWidth,
                           BOOL ampMeterCompensation,
			   BOOL voltageSupplyMode)
 {
 //--------------------------------------------------------------------------------
 // Set range to the best choice, and then set the force Dac.
 //--------------------------------------------------------------------------------
     STISTATUS status = STISTATUS_OK;
     pin  = ValidQfviPin  (slot, pin);
     if (vRange == QFVI_RANGE_AUTO)  // AutoRange
         vRange = QfviFindVRangeEnum (forceVoltage);

     if (vRange == QFVI_RANGE_AUTO)  // Range not found
     {
	      QFVI_DEBUG_ASSERT("QfviSetVoltage(): Autoranging failed");
     }
     double vRangeValue;
     vRangeValue = QfviGetRangeValue (vRange);
     BOOL validMag = QfviCheckMagnitude (forceVoltage, vRangeValue);

     StiQfviBoard* testHeadBoard = QfviGetTestHeadBoard (slot);
     QFVI_CHANNEL_MODE mode = testHeadBoard->GetShadow().GetMode(pin);
    
     if (mode != QFVI_MODE_VOLTAGE && mode != QFVI_MODE_NO_CHANGE)
	  {
		   ForceLoopGain(slot, pin, 0.0, FALSE);
		   ForceBandWidth(slot, pin, 0.0, FALSE);
	  }

#if 0
	printf( "\t\t  ###########   QfviSetVoltage ( slot %3d, pin %3d, forceVoltage %8.3f, vRangeValue %8.3f, voltageSupplyMode %3d )\n", 
			slot, pin, forceVoltage, vRangeValue, voltageSupplyMode );
#endif

      if (voltageSupplyMode)
      {
        if (IsSeqRecording())
        {
          char buffer[512];
          sprintf(buffer,"Can't use voltage supply mode from inside the sequence in QfviSetVoltage() function call.");
          TraceDriver (buffer);
          return STISTATUS_ERROR;
        }
        if (!testHeadBoard->GetPowerRailsMode(pin)) //rails are not in automatic mode
        {
          char buffer[512];
          sprintf(buffer,"Can't use voltage supply mode while the rails are in the expert mode in QfviSetVoltage() function call for slot %d, pin %d", slot, pin);
          TraceDriver (buffer);
          return STISTATUS_ERROR;
        }
      }

      QfviSetContinuousPowerSupplyMode(slot, pin, voltageSupplyMode);

      validMag &= (QfviSetPowerRailsVoltage (slot, pin, forceVoltage, forceVoltage)==STISTATUS_OK);

     if (validMag && pin != INVALIDPIN /*&& bandWidth <= VMODE_MAX_BANDWIDTH*/)
     {       
         ForceDac(slot, pin, forceVoltage, vRange);
		 ShadowForce(slot, pin, forceVoltage);
		 if (testHeadBoard) {
		         double posClamp = testHeadBoard->GetShadow().GetIClampHi(pin);
			 double negClamp = testHeadBoard->GetShadow().GetIClampLo(pin);
			 QFVI_RANGES iRange = testHeadBoard->GetShadow().GetIClampLastRange(pin);
			 if ((mode != QFVI_MODE_VOLTAGE || voltageSupplyMode) && posClamp!=TR_NO_FLOAT && negClamp!=TR_NO_FLOAT)
			 {
				 ForceIClamps(slot, pin, posClamp, negClamp, iRange, FALSE);
				 ShadowIClamps(slot, pin, posClamp, negClamp, iRange);
			 }
		 }
		 QfviSetVoltageRange(slot, pin, vRange, bandWidth, ampMeterCompensation);
     }
     else
     {
		 if (validMag) {
			 TraceDriver (LoadIDriverString (IDS_OVIDRIVER_TRACE8));
		 }
		 else
		 {
			 char buffer[512];
			  sprintf(buffer,"Can't force %f V (power rails reconfiguration is required) in QfviSetVoltage() function call", forceVoltage);
			  TraceDriver (buffer);
		 }

         status = STISTATUS_ERROR;
     }

     return status;
 }

 STISTATUS QfviSetCurrent (UINT   slot,
                           UINT   pin,
                           double forceCurrent,
                           QFVI_RANGES iRange,
                           double bandWidth,
                           BOOL ampMeterCompensation)
 {
 //--------------------------------------------------------------------------------
 // Set range to the best choice, and then set the force Dac.
 //--------------------------------------------------------------------------------
     STISTATUS status = STISTATUS_OK;
     pin  = ValidQfviPin  (slot, pin);
     if (iRange == QFVI_RANGE_AUTO)  // AutoRange
         iRange = QfviFindIRangeEnum (fabs (forceCurrent));

     if (iRange == QFVI_RANGE_AUTO)  // Range not found
     {
         QFVI_DEBUG_ASSERT("QfviSetCurrent(): Autoranging failed");
     }

     double iRangeValue;
     iRangeValue = QfviGetRangeValue (iRange);
     BOOL validMag    = QfviCheckMagnitude (forceCurrent, iRangeValue);

     QfviSetContinuousPowerSupplyMode(slot, pin, FALSE);

#if 0
	printf( "\t\t  ###########   QfviSetCurrent ( slot %3d, pin %3d, forceCurrent %12.6f, iRangeValue %12.6f, voltageSupplyMode %3d )\n", 
			slot, pin, forceCurrent, iRangeValue, FALSE );
#endif

     if (validMag && pin != INVALIDPIN)
     { 
         ForceDac(slot, pin, forceCurrent, iRange);
         ShadowForce(slot, pin, forceCurrent);
		 StiQfviBoard* testHeadBoard = QfviGetTestHeadBoard (slot);
		 if (testHeadBoard) {
			 double posClamp = testHeadBoard->GetShadow().GetVClampHi(pin);
			 double negClamp = testHeadBoard->GetShadow().GetVClampLo(pin);
			 QFVI_RANGES vRange = testHeadBoard->GetShadow().GetVClampRange(pin);
			 QFVI_CHANNEL_MODE mode = testHeadBoard->GetShadow().GetMode(pin);
			 if (mode != QFVI_MODE_CURRENT && posClamp!=TR_NO_FLOAT && negClamp!=TR_NO_FLOAT) 
				 ForceVClamps(slot, pin, posClamp, negClamp, vRange, FALSE);
		 }
		 QfviSetCurrentRange (slot, pin, iRange, bandWidth, ampMeterCompensation);
     }
     else
     {
		 TraceDriver (LoadIDriverString (IDS_OVIDRIVER_TRACE9));
         status = STISTATUS_ERROR;
     }
     return status;
 }

STISTATUS QfviSetBandWidth (UINT   slot,
                            UINT   pin,
                            double bandWidth,
							double gain)
{
//--------------------------------------------------------------------------------
// Set only bandwidth.
//--------------------------------------------------------------------------------
    STISTATUS status = STISTATUS_OK;
    pin  = ValidQfviPin  (slot, pin);
    if (pin != INVALIDPIN)
    {
	   status = ForceLoopGain(slot, pin, gain, FALSE);
	   if (status == STISTATUS_OK)
		   status = ForceBandWidth(slot, pin, bandWidth, TRUE);
    }
    else
    {
        TraceDriver (LoadIDriverString (IDS_OVIDRIVER_TRACE9));
        status = STISTATUS_ERROR;
    }
    return status;
}

 STISTATUS QfviSetMeasure (UINT   slot,
                           UINT   pin,
                           QFVI_CHANNEL_MODE measureMode,
                           QFVI_RANGES measureRange,
						   BOOL measureFilter)
{
//--------------------------------------------------------------------------------
// Setup the shadow to remember the type for measurement that will be made later.
//--------------------------------------------------------------------------------
    STISTATUS status = STISTATUS_OK;
    pin  = ValidQfviPin  (slot, pin);
     if (pin != INVALIDPIN)
     {
		 STEPREG reg = 0x0;
		 STEPREG reg2 = 0x0;
         if (measureMode == QFVI_MODE_VOLTAGE)
		 {
			 int r = FindMVRangeIndex(slot, measureRange);
             if ( r == -1)
			 {
                 TraceDriver ("QfviSetMeasure: Invalid measure range specifed.");
				 status = STISTATUS_ERROR;
			 }
			 else
			 {
				 reg = measureVRangeList[r].registerMask;
				 reg2 = 0x40;
			}				 
		 }
		 else if (measureMode == QFVI_MODE_CURRENT) 
		 {
			 reg2 = 0x50;
		 }
		 else if (measureMode == QFVI_MODE_POS_RAIL) 
		 {
			 QfviGateOff(slot,pin,QFVI_GATEOFF_LOW_Z);
		 	 reg2 = 0x60;
			 reg = 0xDC;
		}
		 else if (measureMode == QFVI_MODE_NEG_RAIL) 
		 {
			 QfviGateOff(slot,pin,QFVI_GATEOFF_LOW_Z);
		 	 reg2 = 0x60;		 
			 reg = 0xC8;
		}
		 else 
		 {
			 TraceDriver ("QfviSetMeasure: Invalid measure mode specifed.");
			 status = STISTATUS_ERROR;
		 }
		 if (measureFilter) 
			 reg |= 0x2;		//	LOW PASS - filter in (TRUE)
		 else
			 reg |= 0x3;		//	BYPASS - filter out (FALSE)

        ShadowSetMeasure(slot, pin, measureMode, measureRange, measureFilter);
		WriteRegister (slot, QFVI_GATE_OFF_BASE + ((pin%4)*0x10) + (pin/4)*0x100, reg2);
		WriteRegister (slot, QFVI_MMODE_BASE + ((pin%4)*0x10) + (pin/4)*0x100, reg);
     }
     else
     {
         TraceDriver (LoadIDriverString (IDS_OVIDRIVER_TRACE9));
         status = STISTATUS_ERROR;
     }
     return status;
 }
//
// static int LoadFromQueue (UINT slot, STEPREG* results, int samples)
// {
//     int i = 0;
//     StiQfviBoard* testHeadBoard = QfviGetTestHeadBoard (slot);
//     if (testHeadBoard)
//         for (i = 0 ; i < samples && testHeadBoard->GetFifoQueueCount() ; i++)
//             results[i] = testHeadBoard->GetNextFifoValue();
//     return i;
// }
//


//multi channel version
static STISTATUS QfviReadMeasuredData (UINT* slots, UINT* pins, UINT cnt, STEPREG** results, int* samples)
{
	int burstThreshold = 100; // max number of reads for burst to be disabled
	int i;
	UINT k;
	BOOL* measDone = new BOOL [cnt];
	QFVI_MEASURE_MODE measureMode = QFVI_INTERNAL;

	if (!measDone) 
		return STISTATUS_ERROR;

	for (k=0;k<cnt;k++)
	{
	 measDone[k] = FALSE;
 	 for (i=0;i<samples[k];i++) 
		results[k][i] = 0;
	}

    STEPREG readStatus = STISTATUS_OK;
	STEPREG samplesToRead(0);

	// burst can stiil be disabled on some boards therefore we need to account for the worst case scenario
	unsigned int maxTimeout = 8194; //burstThreshold+2;

 	BOOL testHeadPresent = ! IsHWEmulating ();
	if (!testHeadPresent){
		delete[]  measDone;
		return STISTATUS_OK; // simulator
	}

	for (k=0;k<cnt;k++)
	{
		StiQfviBoard* testHeadBoard = QfviGetTestHeadBoard (slots[k]);
		if (!testHeadBoard) 
			continue;
		int setupSamples = testHeadBoard->GetSetupSampleCount(pins[k]);
		if (samples[k] > setupSamples) {
			samples[k] = setupSamples;
			readStatus = STISTATUS_ERROR;
		}

		measureMode = testHeadBoard->GetShadow().GetMeasureSetupMode(pins[k]);
		double period = testHeadBoard->GetShadow().GetMeasurePeriod(pins[k]);
		SYNCBUS_LINE line = testHeadBoard->GetShadow().GetMeasureSyncbusLine(pins[k]);

		// each read shouldn't take more then 5us
		// register read takes not less then 1 us
		maxTimeout = max (maxTimeout, (unsigned int)(samples[k] * ((period / 0.000001) + 5)) + 8194 +2);

		ReadRegister(slots[k], QFVI_FIFO_SMPL_CNT_BASE + (pins[k]%4) + (pins[k]/4)*0x100, &samplesToRead);

		if (samplesToRead < samples[k]) {
			if (measureMode == QFVI_ASYNC_TRIGGER) {
				STEPREG data(0);
				ReadRegister(slots[k], QFVI_SYNC_READ, &data);
				if (!(data & 0x0100 << line)) // trigger was not received
				{
					measDone[k] = TRUE;
					samples[k] = samplesToRead;
				}
			}
			else if (measureMode != QFVI_INTERNAL) 
			{
				measDone[k] = TRUE;
				samples[k] = samplesToRead;
			}
		}
		else
			measDone[k] = TRUE;
	}

	STEPREG* samplesRead = new STEPREG[k];

	if (!samplesRead){
		delete[]  measDone;
		return STISTATUS_ERROR;
	}

	for (k=0;k<cnt;k++) 
		samplesRead[k] = 0;

	BOOL done = FALSE;

	while (!done && (--maxTimeout>0)) {
		done =  TRUE;
		for (k=0;k<cnt;k++) 
		{
			if (measDone[k]) {
//				if ((samples[k]-samplesRead[k]) > burstThreshold && QfviIsBurstEnabled(slots[k]))
				if ((samples[k]-samplesRead[k]) > burstThreshold)
				{
					// lets do a burst read
					WriteRegister (slots[k], QFVI_BST_CNT_BASE+(pins[k]%4) + (pins[k]/4)*0x100, samples[k]-samplesRead[k]);
					ReadBurst(slots[k], QFVI_FIFO_BASE+(pins[k]%4) + (pins[k]/4)*0x100, samples[k]-samplesRead[k], results[k]);
					samplesRead[k]=samples[k];
				}
				else
				{
					if ((samples[k]-samplesRead[k]) > 0) 
					{
						ReadRegister (slots[k], QFVI_FIFO_BASE+(pins[k]%4) + (pins[k]/4)*0x100, &results[k][samplesRead[k]]);
						samplesRead[k]++;
					}
				}
			}
			else
			{
				STEPREG reg(0);
				ReadRegister(slots[k], QFVI_FIFO_SMPL_CNT_BASE + (pins[k]%4) + (pins[k]/4)*0x100, &reg);
				if (BusIsDead (reg))
				{
					STEPREG busReg(0);
					ReadRegister(slots[k], BOARD_ID, &busReg); 
					if (BusIsDead (busReg))
					{
						TraceDriver ("Bus fault detected while reading data FIFO.");
						maxTimeout = 0; // will stop the loop;
					}
				}
				else if (reg >= samples[k]) 
					measDone[k] = TRUE;
			}
			if (samplesRead[k]<samples[k]) 
				done = FALSE;
		}
	}

	// lets deal with the case where trigger measurement is followed by regular measurement but the trigger was never received.
	if (maxTimeout == 0 && measureMode == QFVI_INTERNAL) {
		for (k=0;k<cnt;k++) 
		{
			if (!measDone[k]) {
				ReadRegister(slots[k], QFVI_FIFO_SMPL_CNT_BASE + (pins[k]%4) + (pins[k]/4)*0x100, &samplesToRead);
				samples[k] = samplesToRead;
				while ((samples[k]-samplesRead[k]) > 0) 
				{
					ReadRegister (slots[k], QFVI_FIFO_BASE+(pins[k]%4) + (pins[k]/4)*0x100, &results[k][samplesRead[k]]);
					samplesRead[k]++;
				}
			}
		}
	}

	delete[] samplesRead;
	delete[] measDone;

    return STISTATUS_OK;
}



// single channel version
static STISTATUS QfviReadMeasuredData (UINT slot, UINT pin, STEPREG* results, int& samples)
{
	int burstThreshold = 100; 


//	if (!QfviIsBurstEnabled(slot))
//		burstThreshold = 16384; // effectively disables burst

	int i;
	for (i=0;i<samples;i++) 
		results[i] = 0;

    STEPREG readStatus = STISTATUS_OK;
	STEPREG samplesRead(0);

 	BOOL testHeadPresent = ! IsHWEmulating ();
    StiQfviBoard* testHeadBoard = QfviGetTestHeadBoard (slot);
 	if (testHeadPresent)
	{
		// lets check that we finished the measurements
		if (testHeadBoard)
		{
			int setupSamples = testHeadBoard->GetSetupSampleCount(pin);
			if (samples > setupSamples) {
				samples = setupSamples;
				readStatus = STISTATUS_ERROR;
			}

			QFVI_MEASURE_MODE measureMode = testHeadBoard->GetShadow().GetMeasureSetupMode(pin);
			double period = testHeadBoard->GetShadow().GetMeasurePeriod(pin);
			SYNCBUS_LINE line = testHeadBoard->GetShadow().GetMeasureSyncbusLine(pin);

			BOOL waitForData = FALSE;
			// TODO - needs to be optimized as a part of the debugging
			//ReadRegister(slot, QFVI_MSMPL_SHADOW_BASE + pin, &samplesToRead); 
			ReadRegister(slot, QFVI_FIFO_SMPL_CNT_BASE + (pin%4) + (pin/4)*0x100, &samplesRead);

			if (samplesRead < samples) {
				if (measureMode == QFVI_ASYNC_TRIGGER) {
					STEPREG data(0);
					ReadRegister(slot, QFVI_SYNC_READ, &data);
					if (data & 0x0100 << line)
						waitForData = TRUE; // trigger was received
				}
				if (measureMode == QFVI_INTERNAL) 
					waitForData = TRUE; // trigger was received
			}

			if (waitForData) 
			{			
				// each read shouldn't take more then 5us
				// register read takes not less then 1 us
				unsigned int i = (unsigned int)(samples * ((period / 0.000001) + 5));
				while (samplesRead < samples  && BusNotDead (samplesRead) && (i-- > 0))
					ReadRegister(slot, QFVI_FIFO_SMPL_CNT_BASE + (pin%4) + (pin/4)*0x100, &samplesRead);
				if (BusIsDead (samplesRead))
				{
					STEPREG busReg(0);
					ReadRegister(slot, BOARD_ID, &busReg); 
					if (BusIsDead (busReg))
					{
						TraceDriver ("Bus fault detected while reading data FIFO.");
						return STISTATUS_ERROR;
					}
				}
				if (i == 0 ) {
					TraceDriver ("Bus timeout detected while reading data FIFO.");
					readStatus = STISTATUS_ERROR;
				}
			}
 		}

		if (samples > burstThreshold) 
		{
			// lets do a burst read
			WriteRegister (slot, QFVI_BST_CNT_BASE+(pin%4) + (pin/4)*0x100, samples);
			ReadBurst(slot, QFVI_FIFO_BASE+(pin%4) + (pin/4)*0x100, samples, results);

		}
		else
			for (i=0;i<samples;i++) 
			{
				ReadRegister (slot, QFVI_FIFO_BASE+(pin%4) + (pin/4)*0x100, &results[i]);
			}

		//STEPREG status(0);
		//ReadRegister(slot, QFVI_FIFO_STAT, &status);
	}

//     int setupSamples = samples;
//     if (testHeadBoard)
//         setupSamples = testHeadBoard->GetSetupSampleCount();
//
//     int samplesFromQueue = LoadFromQueue (slot, results, samples);
//     if (samples == samplesFromQueue)
//         return STISTATUS_OK;
//

// 	{	// This will hang when SBI board is present and test head is powered off.
// 	    ReadRegister (slot, QFVI_CONTROL_STATUS, &readStatus);
// 		while (readStatus & 0x0400 && BusNotDead (readStatus))
// 			ReadRegister (slot, QFVI_CONTROL_STATUS, &readStatus);
//         if (BusIsDead (readStatus))
//         {
//             TraceDriver ("Bus fault detected while reading data FIFO.");
//             return STISTATUS_ERROR;
//         }
// 	}
//
// 	if (testHeadPresent)
//         if (GetDiagnosticFlags() & DIAGS_IDRIVER)
//         {
//         // FIFO should be loaded, check
//             ReadRegister (slot, SAMPLE_COUNT, &readStatus);
//             if (samples != readStatus)
//             {
//                 char message[512];
//                 sprintf (message, LoadIDriverString(IDS_OVIDRIVER_TRACES), readStatus, samples);
//                 TraceDriver (message);
//             }
//         }
//
//     // Read the data
//     STEPREG rawData(0);
// 	int i;
//     ClearPipeLine(slot, PP_DATAFIFO);
//     for (i = samplesFromQueue ; i < setupSamples ; i++)
//     {
//         ReadRegister (slot, PP_DATAFIFO, &rawData, FALSE);
//         if (i < samples)
//             results[i] = rawData;
//         else
//         {
//             if (testHeadBoard)
//                 testHeadBoard->SaveFifoValue(rawData);
//         }
//     }
//
// 	if (testHeadPresent)
//         if (GetDiagnosticFlags() & DIAGS_IDRIVER)
//         {   // Check that FIFO had all values.
//             ReadRegister (slot, QFVI_CONTROL_STATUS, &readStatus);
//             if (! (readStatus & 0x2000))
//             {
//                 char message[512];
//                 sprintf (message, LoadIDriverString(IDS_OVIDRIVER_TRACE2), samples);
//                 TraceDriver (message);
//             }
//         }
//
     return STISTATUS_OK;
}

static void MakeSampleError (int samples, int assumed)
{
    char message[256];
    sprintf (message, "Invalid number of samples specified (%d), %d assumed.", samples, assumed);
     TraceDriver (message);
}

static int ValidSamples (int samples)
{
    if (samples < 0)
    {
         MakeSampleError (samples, 0);
         samples = 0;
    }
    if (samples > QFVI_FIFO_SIZE)
    {
         MakeSampleError (samples, QFVI_FIFO_SIZE);
         samples = QFVI_FIFO_SIZE;
    }
     return samples;
 }

 static void MakePeriodError (double period, double assumed)
 {
     char message[256];
     sprintf (message, "Invalid sampling period specified (%lf ms), %lf ms assumed.", period * 1000, assumed * 1000);
     TraceDriver (message);
}

 static double ValidPeriod (int samples, double period)
 {
     if (samples <= 1)
         period = QFVI_SAMPLE_PERIOD_MINIMUM;
     if (period < QFVI_SAMPLE_PERIOD_MINIMUM)
     {
         MakePeriodError (period, QFVI_SAMPLE_PERIOD_MINIMUM);
         period = QFVI_SAMPLE_PERIOD_MINIMUM;
     }
     if (period > QFVI_SAMPLE_PERIOD_MAXIMUM)
     {
         MakePeriodError (period, QFVI_SAMPLE_PERIOD_MAXIMUM);
         period = QFVI_SAMPLE_PERIOD_MAXIMUM;
     }
     return period;
 }

// STISTATUS QfviMeasureIntoFifo(UINT slot)
// {    // Enable mode 1 measure from last setup.
//     STISTATUS status = STISTATUS_OK;
//     slot  = ValidQfviSlot  (slot);
//     if (slot != INVALIDSLOT)
//     {
//         WriteRegister (slot, QFVI_CONTROL_STATUS, 0x0403);
//         if (IsSeqRecording())
//         {
//             SeqIncrementMeasureTag (slot);
//         }
//         else
//         {
//             StiQfviBoard* testHeadBoard = QfviGetTestHeadBoard (slot);
//             if (testHeadBoard)
//                 testHeadBoard->DuplicateMeasureTag();
//         }
//     }
//     else
//         status = STISTATUS_ERROR;
//     return status;
// }
//
 STISTATUS QfviMeasureSetup(UINT slot, UINT pin, QFVI_MEASURE_MODE measureMode,
                            int samples, double period, SYNCBUS_LINE line, BOOL resetFifo)
{
     STISTATUS status = STISTATUS_OK;
     STEPREG modeReg = 0x0;
     STEPREG syncReg = 0x0;
     STEPREG numberFifoSamples = 0x0; //SPR160038

     pin  = ValidQfviPin  (slot, pin);
     if (pin != INVALIDPIN)
     {
//         BOOL startMode1 = TRUE;
//         if (samples == 0)
//             startMode1 = FALSE;
         samples = ValidSamples (samples);
         period  = ValidPeriod  (samples, period);
         StiQfviBoard* testHeadBoard = QfviGetTestHeadBoard (slot);

         if (resetFifo)
			 QfviClearSampleMemory(slot, pin);

         QFVI_CHANNEL_MODE mode = QFVI_MODE_VOLTAGE;
         QFVI_RANGES measureRange = QFVI_RANGE_60V;
         if (testHeadBoard)
         {
             if (samples + testHeadBoard->GetSetupSampleCount(pin) > QFVI_FIFO_SIZE)
             {   // Make sure the total FIFO size has not been exceeded.
                 MakeSampleError(samples, QFVI_FIFO_SIZE - testHeadBoard->GetSetupSampleCount(pin));
                 samples = QFVI_FIFO_SIZE - testHeadBoard->GetSetupSampleCount(pin);
             }
             mode         = testHeadBoard->GetShadow().GetMeasureMode(pin);
             measureRange = testHeadBoard->GetShadow().GetMeasureRange(pin);
			 if (mode == QFVI_MODE_NO_CHANGE) {
				 // If we don't know measure mode lets save the force range 
				 // It may be needed after sequence execution (if the measure mode happened to be QFVI_MODE_CURRENT)
				 
				 if (strcmp(testHeadBoard->GetHs()->channelStatus[pin].m_interconnectMode, "d1i1"))
				 {
				 	// Ganged mode requires measure to be set up inside the sequence (otherwise we don't know how many channels to use for the measurement
					 if (testHeadBoard->GetHs()->channelStatus[pin].m_interconnectChannelNumber == 0)
					 {
					 	// Lets print error message only once
					 	TraceDriver("QfviMeasureSetup: set measure needs to be executed inside the sequence for the ganged channels");				 										 
					 }
					 return STISTATUS_ERROR;				 
				 }
				 
				 measureRange = testHeadBoard->GetShadow().GetRange (pin); 
			 }
         }
         if (mode == QFVI_MODE_CURRENT)
         {
             measureRange = GetCurrentMeasureRange (slot, pin);
         }

         if (IsSeqRecording())
			 SeqMakeMeasureTag (slot, (pin << 20) + (mode << 17) + (measureRange << 12) + samples);
		 else if (testHeadBoard)
             testHeadBoard->AddMeasureTag(pin, mode, measureRange, samples);

		 int aSamples = samples;
         if (aSamples == 0)
             aSamples = 1;
		 WriteRegister(slot, QFVI_MSMPL_BASE + ((pin%4)*0x10) + (pin/4)*0x100, aSamples);
		 if (!IsSeqRecording())
			ReadRegister(slot, QFVI_FIFO_SMPL_CNT_BASE + (pin%4) + (pin/4)*0x100, &numberFifoSamples); //SPR160038

		if (measureMode == QFVI_INTERNAL)
		{
			modeReg |= 0x400;
			if (samples > 1) {
				UINT delay = (UINT) (period / QFVI_SAMPLE_PERIOD_RESOLUTION);
				if (delay > 110) 
					delay -= 110;
				else 
					delay = 0;
				WriteRegister (slot, QFVI_MDLY_BASE + ((pin%4) * 0x10) + (pin/4)*0x100, delay);
			}
		}
		else if (measureMode == QFVI_SYNC)
 		{  
			modeReg|= 0x700;
			//syncReg = (0x0080 + line) << 7;
			syncReg = 0x3 << (line*2);
			WriteRegister( slot, QFVI_SYNC_RCV, syncReg);

			syncReg = (0x0008 + line) << 7;
			WriteRegister(slot, QFVI_MEAS_GATE_BASE+(pin%4) + (pin/4)*0x100, syncReg);
 		} 
		else if (measureMode == QFVI_ASYNC_TRIGGER)
		{
			modeReg|= 0x600;

			syncReg = 0x3 << (line*2);
			WriteRegister( slot, QFVI_SYNC_RCV, syncReg);

			syncReg = (0x0008 + line) << 7;
			WriteRegister(slot, QFVI_MEAS_GATE_BASE+(pin%4) + (pin/4)*0x100, syncReg);
       		UINT delay = (UINT) (period / QFVI_SAMPLE_PERIOD_RESOLUTION);
			if (delay > 110) 
				delay -= 110;
			else 
				delay = 0;
		  	WriteRegister (slot, QFVI_MDLY_BASE + ((pin%4) * 0x10) + (pin/4)*0x100, delay);
		}
		WriteRegister (slot, QFVI_MMODE_BASE + ((pin%4) * 0x10) + (pin/4)*0x100, modeReg);

        if (measureMode == QFVI_INTERNAL)
        {   // Set up the Mode 1 FIFO.
             WriteRegister (slot, QFVI_CH_CSR + (pin/4)*0x100, 0x0100 << (pin%4)); // Enable mode 1 measure.
        }
        ShadowMeasureSetup(slot, pin, samples, measureMode, line, period);
        if (!IsSeqRecording())
          ShadowFifoCount(slot, pin, numberFifoSamples, samples, TRUE); //SPR160038
        else
          ShadowFifoCount(slot, pin, numberFifoSamples, samples, FALSE); //SPR160038
     }
     else
         status = STISTATUS_ERROR;
     return status;
 }
//
// STISTATUS QfviMeasureCurrent(UINT slot, UINT pin, double* results, int samples, double period)
// {
//     QfviSetMeasure(slot, pin, QFVI_MODE_CURRENT, QFVI_RANGE_10V);
//     STISTATUS status = QfviMeasureSetup(slot, pin, 0, QFVI_INTERNAL, samples, period, SYNCBUS_LINE_1, TRUE);
//     if (status == STISTATUS_OK)
//         status = QfviReadMeasured (slot, results, samples);
//     return status;
// }
//
// double    QfviMeasureAverageCurrent(UINT slot, UINT pin, int samples, double period)
// {
//     double result = 0.0;
//     QfviSetMeasure(slot, pin, QFVI_MODE_CURRENT, QFVI_RANGE_10V);
//     STISTATUS status = QfviMeasureSetup(slot, pin, 0, QFVI_INTERNAL, samples, period, SYNCBUS_LINE_1, TRUE);
//     if (status == STISTATUS_OK)
//         result = QfviReadMeasuredAverage (slot, samples);
//     return result;
// }
//
// STISTATUS QfviMeasureVoltage(UINT slot, UINT pin, double* results, QFVI_RANGES measureRange, int samples, double period)
// {
//     QfviSetMeasure(slot, pin, QFVI_MODE_VOLTAGE, measureRange);
//     STISTATUS status = QfviMeasureSetup(slot, pin, 0, QFVI_INTERNAL, samples, period, SYNCBUS_LINE_1, TRUE);
//     if (status == STISTATUS_OK)
//         status = QfviReadMeasured (slot, results, samples);
//     return status;
// }
//
// double    QfviMeasureAverageVoltage(UINT slot, UINT pin, QFVI_RANGES measureRange, int samples, double period)
// {
//     double result = 0.0;
//     QfviSetMeasure(slot, pin, QFVI_MODE_VOLTAGE, measureRange);
//     STISTATUS status = QfviMeasureSetup(slot, pin, 0, QFVI_INTERNAL, samples, period, SYNCBUS_LINE_1, TRUE);
//     if (status == STISTATUS_OK)
//         result = QfviReadMeasuredAverage (slot, samples);
//     return result;
// }
//
// STISTATUS QfviMeasureVMeter(UINT slot, UINT pin, double* results, QFVI_CHANNEL_MODE meterMode, int samples, double period)
// {
//     // check meter mode.
//     QfviSetMeasure(slot, pin, meterMode, QFVI_RANGE_10V);
//     STISTATUS status = QfviMeasureSetup(slot, pin, 0, QFVI_INTERNAL, samples, period, SYNCBUS_LINE_1, TRUE);
//     if (status == STISTATUS_OK)
//         status = QfviReadMeasured (slot, results, samples);
//     return status;
// }
//
// double    QfviMeasureAverageVMeter(UINT slot, UINT pin, QFVI_CHANNEL_MODE meterMode, int samples, double period)
// {
//     double result = 0.0;
//     QfviSetMeasure(slot, pin, meterMode, QFVI_RANGE_10V);
//     STISTATUS status = QfviMeasureSetup(slot, pin, 0, QFVI_INTERNAL, samples, period, SYNCBUS_LINE_1, TRUE);
//     if (status == STISTATUS_OK)
//         result = QfviReadMeasuredAverage (slot, samples);
//     return result;
// }
//
// STISTATUS QfviMeasureDifferential(UINT slot, UINT pinHi, UINT pinLo, double* results, QFVI_RANGES measureRange, int samples, double period)
// {
//     QfviSetMeasure(slot, pinHi, QFVI_MODE_DIFFERENTIAL, measureRange);
//     STISTATUS status = QfviMeasureSetup(slot, pinHi, pinLo, QFVI_INTERNAL, samples, period, SYNCBUS_LINE_1, TRUE);
//     if (status == STISTATUS_OK)
//         status = QfviReadMeasured (slot, results, samples);
//     return status;
// }
//
// double QfviMeasureAverageDifferential(UINT slot, UINT pinHi, UINT pinLo, QFVI_RANGES measureRange, int samples, double period)
// {
//     double result = 0.0;
//     QfviSetMeasure(slot, pinHi, QFVI_MODE_DIFFERENTIAL, measureRange);
//     STISTATUS status = QfviMeasureSetup(slot, pinHi, pinLo, QFVI_INTERNAL, samples, period, SYNCBUS_LINE_1, TRUE);
//     if (status == STISTATUS_OK)
//         result = QfviReadMeasuredAverage (slot, samples);
//     return result;
// }
//
/*
double QfviMeasureRail (UINT slot, UINT pin, QFVI_CHANNEL_MODE meterMode, int samples, double period)
{   // Average
     double result = 0.0;
     QfviSetMeasure(slot, pin, meterMode, QFVI_RANGE_10V);
     STISTATUS status = QfviMeasureSetup(slot, pin, 0, QFVI_INTERNAL, samples, period, SYNCBUS_LINE_1, TRUE);
     if (status == STISTATUS_OK)
         result = QfviReadMeasuredAverage (slot, samples);
     return result;
}
*/
//
// static UINT TagToPin (QFVI_MEASURE_TAG tag)
// {
// //---------------------------------------------------------------------------
// // Measure Tag Format:  XXXDXXXP MMMRRRRR
// // X = spare, P = pin, D = diff pin, M = measure mode, R = measure range.
// //---------------------------------------------------------------------------
//     return (tag & 0x0100) >> 8;
// }
//
// static UINT TagToPinDiff (QFVI_MEASURE_TAG tag)
// {
//     return (tag & 0x1000) >> 12;
// }
//
static QFVI_CHANNEL_MODE TagToMode (QFVI_MEASURE_TAG tag)
{
    return (QFVI_CHANNEL_MODE) ((tag & 0x00E0) >> 5);
}

static QFVI_RANGES TagToRange (QFVI_MEASURE_TAG tag)
{
     return (QFVI_RANGES) (tag & 0x001F);
}

static double ScaleVoltageFifoValue (UINT slot, UINT pin, QFVI_RANGES range, STEPREG fifoValue)
{
    double result = INVALID_FLOAT;
    double gain = 1.0;
    double offset = 0.0;
    StiQfviCalibration* calibration = GetCalibration(slot);
    if (calibration)
        if (QfviGetTestHeadBoard(slot)->GetCalibrated() == CCV_PASSED)
        {
	        gain = calibration->GetMeasureGain(pin, range);
 		    offset = calibration->GetMeasureOffset(pin, range);
        }
    // Scale the data
	double fullScale = QfviGetFullScaleMVRangeValue(range);
    double unitsPerBit = ((fullScale * 2.0) / (double)0xFFFF);
    result = (fifoValue * unitsPerBit) - fullScale;
    result -= offset;
    result *= gain;
     return result;
}

static double ScaleCurrentFifoValue (UINT slot, UINT pin, QFVI_RANGES range, STEPREG fifoValue)
{
    double result = INVALID_FLOAT;
    double gain = 1.0;
    double offset = 0.0;
    StiQfviCalibration* calibration = GetCalibration(slot);
    if (calibration)
        if (QfviGetTestHeadBoard(slot)->GetCalibrated() == CCV_PASSED)
	    {
	        gain = calibration->GetMeasureGain(pin, range);
    		offset = calibration->GetMeasureOffset(pin, range);
	    }
    // Scale the data
	double fullScale = QfviGetFullScaleRangeValue(range);
	double unitsPerBit = ((fullScale * 2.0) / (double)0xFFFF);
	result = (fifoValue * unitsPerBit) - fullScale;

	// the current floats in the other direction
	result = - result;

	result -= offset;
    result *= gain;

	return result;
}

static double ScaleRailFifoValue (UINT slot, UINT pin, STEPREG fifoValue)
{
    double result = INVALID_FLOAT;
    double gain = 1.0;
    double offset = 0.0;
	/*
    StiQfviCalibration* calibration = GetCalibration(slot);
    if (calibration)
        if (QfviGetTestHeadBoard(slot)->GetCalibrated() == CCV_PASSED)
	    {
	        gain = calibration->GetMeasureGain(pin, range);
    		offset = calibration->GetMeasureOffset(pin, range);
	    }
	*/
    // Scale the data
	// Vrail = (CODE*145.36)/65536 - 72.68
	double fullScale = 79.73; // for V2 board
//	if (QfviIsV1Board(slot) && !isQfviXBoard(slot))
//		fullScale = 72.68;
	double unitsPerBit = ((fullScale * 2.0) / (double)0xFFFF);
	result = (fifoValue * unitsPerBit) - fullScale;

	result -= offset;
    result *= gain;

	return result;
}

// static double ScaleVMeterFifoValue (UINT slot, UINT pin, QFVI_CHANNEL_MODE mode, QFVI_RANGES range, STEPREG fifoValue)
// {
//     double result = INVALID_FLOAT;
//     double gain = 1.0;
//     double offset = 0.0;
//     StiQfviCalibration* calibration = GetCalibration(slot);
//     if (calibration)        // Using the
//         if (QfviGetTestHeadBoard(slot)->GetCalibrated() == CCV_PASSED)
// 	    {
// 	        // gain   = calibration->GetMeasureGain  (pin, QFVI_RANGE_10V);
// 		    // offset = calibration->GetMeasureOffset(pin, QFVI_RANGE_10V);
// 			gain   = calibration->GetVMeterGain  (pin, QFVI_RANGE_10V);
// 			offset = calibration->GetVMeterOffset(pin, QFVI_RANGE_10V);
//         }
//
//     // Scale the data
//     double unitsPerBit = ((10.0 * 2.0) / (double)0xFFFF);
//     result = (short) fifoValue * unitsPerBit * (-1.0);
//     result -= offset;
//     result *= gain;
// //    if (mode == QFVI_MODE_VMETER_HS)
// //        result = - result;
//     return result;
// }
//
// static double ScaleRailFifoValue (UINT slot, UINT pin, QFVI_RANGES range, STEPREG fifoValue)
// {
//     // Scale the data
//     double unitsPerBit = ((-141.0 * 2.0) / (double)0xFFFF);
//     double result = (short) fifoValue * unitsPerBit;
//     return result;
// }
//
static double ScaleFifoValue (UINT slot, UINT pin, QFVI_CHANNEL_MODE mode, QFVI_RANGES range, STEPREG fifoValue)
{
    double result = INVALID_FLOAT;
    if (mode == QFVI_MODE_VOLTAGE)
         result = ScaleVoltageFifoValue (slot, pin, range, fifoValue);
    else if (mode == QFVI_MODE_CURRENT)
        result = ScaleCurrentFifoValue (slot, pin, range, fifoValue);
	else if (mode == QFVI_MODE_POS_RAIL)
		result = ScaleRailFifoValue (slot, pin, fifoValue);
	else if (mode == QFVI_MODE_NEG_RAIL)
		result = -ScaleRailFifoValue (slot, pin, fifoValue);
    return result;
}

// multiple channels version
STISTATUS QfviReadMeasuredM        (UINT* slots, UINT* pins, UINT cnt, double** results, int* samples, BOOL faultOnEmpty)
{
	int i;
	UINT k;
	STISTATUS status = STISTATUS_OK;
	int samplesMax = 0;


	for (k=0;k<cnt;k++) {
	 slots[k]  = ValidQfviSlot  (slots[k]);
	 pins[k]  = ValidQfviPin  (slots[k], pins[k]);
	 if (slots[k] != INVALIDSLOT) {
 	  StiQfviBoard* testHeadBoard = QfviGetTestHeadBoard (slots[k]);
	  samples[k] = ValidSamples (samples[k]);
	  if (testHeadBoard && samples[k] == 0)
		 samples[k] = testHeadBoard->GetSetupSampleCount(pins[k]);
	  samplesMax = max (samplesMax, samples[k]);
	 }
	}

	STEPREG** rawResults = (STEPREG**) (new STEPREG* [cnt]);
	if (!rawResults)
		return STISTATUS_ERROR;

	for (k=0;k<cnt;k++) {
		rawResults[k]=new STEPREG [samplesMax];
		if (!rawResults[k]) { 
			delete[] rawResults;
			return STISTATUS_ERROR;
		}
	}

	QfviReadMeasuredData (slots, pins, cnt, rawResults, samples);

	for (k=0;k<cnt;k++) {
		StiQfviBoard* testHeadBoard = QfviGetTestHeadBoard (slots[k]);
		if (testHeadBoard)
                {
		 for (i = 0 ; i < samples[k] ; i++)
		 {
			QFVI_MEASURE_TAG tag = testHeadBoard->GetNextMeasureTag(pins[k]);
			if (tag != QFVI_INVALID_MEASURE_TAG)
			{
				 QFVI_CHANNEL_MODE mode = TagToMode (tag);
				 QFVI_RANGES range = TagToRange (tag);
				 results[k][i] = ScaleFifoValue (slots[k], pins[k], mode, range, rawResults[k][i]);
				 ShadowMeasure(slots[k], pins[k], results[k][i], range, mode, samples[k]);
			 }
			 else
			 {
				 status = STISTATUS_ERROR;
				 TraceDriver ("Qfvi Measure Tag Error. (Reading empty FIFO ?)");
			 }
		  }
                }
		 delete[] rawResults[k];
	 }
	delete[] rawResults;
	return status;
}

STISTATUS QfviReadMeasured(UINT slot, UINT pin, double* results, int& samples, BOOL faultOnEmpty)
{
    int i;
    STISTATUS status = STISTATUS_OK;
    slot  = ValidQfviSlot  (slot);
    pin  = ValidQfviPin  (slot, pin);
	if (slot != INVALIDSLOT)
    {
        StiQfviBoard* testHeadBoard = QfviGetTestHeadBoard (slot);
        samples = ValidSamples (samples);
         if (testHeadBoard && samples == 0)
             samples = testHeadBoard->GetSetupSampleCount(pin);
         STEPREG* rawResults = new STEPREG [samples];
         QfviReadMeasuredData (slot, pin, rawResults, samples);
         if (testHeadBoard)
             for (i = 0 ; i < samples ; i++)
             {
                 QFVI_MEASURE_TAG tag = testHeadBoard->GetNextMeasureTag(pin);
                 if (tag != QFVI_INVALID_MEASURE_TAG)
                 {
                     QFVI_CHANNEL_MODE mode = TagToMode (tag);
                     QFVI_RANGES range = TagToRange (tag);
                     results[i] = ScaleFifoValue (slot, pin, mode, range, rawResults[i]);

                     ShadowMeasure(slot, pin, results[i], range, mode, samples);
                 }
                 else
                 {
                     status = STISTATUS_ERROR;
                     TraceDriver ("Qfvi Measure Tag Error. (Reading empty FIFO ?)");
                 }
             }
         delete[] rawResults;
     }
     return status;
 }

double QfviReadMeasuredAverage(UINT slot, UINT pin, int& samples, BOOL faultOnEmpty)
{
     int i;
     double value = INVALID_FLOAT;
     slot  = ValidQfviSlot  (slot);
     pin  = ValidQfviPin  (slot, pin);
	 if (slot != INVALIDSLOT)
     {
         StiQfviBoard* testHeadBoard = QfviGetTestHeadBoard (slot);
         samples = ValidSamples (samples);
         if (testHeadBoard && samples == 0)
             samples = testHeadBoard->GetSetupSampleCount(pin);
         STEPREG* rawResults = new STEPREG [samples];
         QfviReadMeasuredData (slot,pin,  rawResults, samples);
         if (testHeadBoard)
         {
             QFVI_MEASURE_TAG tag = testHeadBoard->GetNextMeasureTag(pin);
             if (tag != QFVI_INVALID_MEASURE_TAG)
             {
                 QFVI_CHANNEL_MODE mode = TagToMode (tag);
                 QFVI_RANGES range = TagToRange (tag);
// ???????
				 value = 0;
                 for (i = 0 ; i < samples ; i++)
                     //rawSum += (short) rawResults[i];
					value += ScaleFifoValue (slot, pin, mode, range, rawResults[i]);
                 //rawSum /= samples;
                 //value = ScaleFifoValue (slot, pin, mode, range, rawSum);
				 value /= samples;
                 ShadowMeasure(slot, pin, value, range, mode, samples);
                 for (i = 1 ; i < samples ; i++)
                 {
                     QFVI_MEASURE_TAG aTag = testHeadBoard->GetNextMeasureTag(pin);
                     if (tag != aTag)
                         if (aTag == QFVI_INVALID_MEASURE_TAG)
                             TraceDriver ("Qfvi Average Measure Tag Error. (Reading empty FIFO ?)");
                         else
                             TraceDriver ("Qfvi Average Measure Tag Error. (Averaging different measure types ?)");
                 }
             }
             else
             {
                 TraceDriver ("Qfvi First Average Measure Tag Error. (Reading empty FIFO ?)");
             }
         }
         delete[] rawResults;
     }
     return value;
}


STISTATUS  QfviCheckProgrammedPowerRails(UINT slot, UINT pin, QFVI_RANGES forceRange) // internal call to program the rails
{
	StiQfviBoard* testHeadBoard = QfviGetTestHeadBoard (slot);
	if (!testHeadBoard)
		return STISTATUS_ERROR;

    double posRail, negRail;

	posRail = testHeadBoard->GetShadow().GetPowerRail(pin, TRUE);
	negRail = testHeadBoard->GetShadow().GetPowerRail(pin, FALSE);

	return QfviProgramPowerRails(slot,pin, negRail, posRail, QFVI_RAIL_NO_CHANGE, forceRange);
}


STISTATUS QfviProgramPowerRails (UINT slot, UINT pin, double minRail, double maxRail, QFVI_POWER_RAIL switch_range, QFVI_RANGES forceRange) // internal call to program the rails
{
	QFVI_POWER_RAIL railSwitch, lastRailSwitch;
    StiQfviBoard* testHeadBoard = QfviGetTestHeadBoard (slot);
	STEPREG reg, nRailReg, pRailReg;
	double progNegRail, progPosRail;

#if 0
	printf( "\t\t\t  ###########   QfviProgramPowerRails ( slot %3d, pin %3d, minRail %8.3f, maxRail %8.3f, switch_range %3d, forceRange %3d )\n", 
			slot, pin, minRail, maxRail, switch_range, forceRange );
#endif

	double railVoltageShift = 15.0;
	// add extra 2v (1v per rail) if the voltage is higher then railExtraVoltagePoint
	// this doesn't happen in the balanced mode
	double railExtraVoltagePoint = 0.0; // always add extra voltage in unipolar mode
	double railExtraVoltageShift = 2.0; 

	if (isQfviXBoard(slot))
	{
		railVoltageShift = 9.0;
		railExtraVoltageShift = 0.0; 
	}

	RailRangeXlate* railVRangeList = railVRangeListNormal;
	if (testHeadBoard->GetShadow().GetDutyCycleModeOverride(pin) != TR_NO_SHORT 
		&& testHeadBoard->GetShadow().GetDutyCycleModeOverride(pin))
		railVRangeList = railVRangeListContinuous;
	else
	{
		if (isQfviXBoard(slot))
		{
			int prPin = getPairedPin(pin);
			if (testHeadBoard->GetShadow().GetDutyCycleModeOverride(prPin) != TR_NO_SHORT
				&& testHeadBoard->GetShadow().GetDutyCycleModeOverride(prPin))
				railVRangeList = railVRangeListContinuous;
		}
	}

	if (testHeadBoard->GetShadow().GetDutyCycleModeOverride(pin) != TR_NO_SHORT 
		&& testHeadBoard->GetShadow().GetDutyCycleModeOverride(pin)) // continuous mode
	{
		railVoltageShift = 11.0;
		railExtraVoltageShift = 0.0; 
	}
	else
	{
		if (isQfviXBoard(slot))
		{
			int prPin = getPairedPin(pin);
			if (testHeadBoard->GetShadow().GetDutyCycleModeOverride(prPin) != TR_NO_SHORT
				&& testHeadBoard->GetShadow().GetDutyCycleModeOverride(prPin)) // continuous mode
			{
				railVoltageShift = 11.0;
				railExtraVoltageShift = 0.0;
			}
		}
	}

	if (!testHeadBoard)
		return STISTATUS_ERROR;

	BOOL maintainRailSeparation = FALSE;

	QFVI_RANGES tempForceRange = forceRange;
	if (forceRange == QFVI_RANGE_AUTO) 
		forceRange         = testHeadBoard->GetShadow().GetRange(pin);
	if (forceRange >= QFVI_RANGE_50MA && forceRange <= QFVI_RANGE_5UA) // less then 50mA
		maintainRailSeparation = TRUE;
	if (isQfviXBoard(slot) && maintainRailSeparation == TRUE)
	{
		int prPin = getPairedPin(pin);
		if (tempForceRange == QFVI_RANGE_AUTO)
			tempForceRange         = testHeadBoard->GetShadow().GetRange(prPin);
		if (!(tempForceRange >= QFVI_RANGE_50MA && tempForceRange <= QFVI_RANGE_5UA)) // less then 50mA
			maintainRailSeparation = FALSE;
	}

	lastRailSwitch = testHeadBoard->GetShadow().GetPowerRailSwitch(pin);

	double shadowNegRail = testHeadBoard->GetShadow().GetPowerRailDac(pin, FALSE);
	double shadowPosRail = testHeadBoard->GetShadow().GetPowerRailDac(pin, TRUE);
	double shadowMinRail = testHeadBoard->GetShadow().GetPowerRail(pin, FALSE);
	double shadowMaxRail = testHeadBoard->GetShadow().GetPowerRail(pin, TRUE);


	if (minRail == TR_NO_FLOAT || maxRail == TR_NO_FLOAT) 
	{
		if (switch_range < QFVI_RAIL_NO_CHANGE ) 
		{
			if (switch_range == lastRailSwitch) 
				return STISTATUS_OK;	

			minRail = shadowMinRail;
			if (minRail < railVRangeList[switch_range].minV) 
				minRail = railVRangeList[switch_range].minV;
			maxRail = shadowMaxRail;
			if (maxRail > railVRangeList[switch_range].maxV) 
				maxRail = railVRangeList[switch_range].maxV;
		}
		else
			return STISTATUS_ERROR; // rail values can be omitted only for the explicit rail range selection
	}

	if (minRail > maxRail)
		return STISTATUS_ERROR;

	if (lastRailSwitch == QFVI_RAIL_LAST) 
		return STISTATUS_ERROR; //Can't program the rails from inside the sequence (?)


	// rail range is explicitly specified by the user
	if (switch_range < QFVI_RAIL_NO_CHANGE ) 
	{
		railSwitch = switch_range;
		if (minRail < railVRangeList[railSwitch].minV || maxRail > railVRangeList[railSwitch].maxV )
			return STISTATUS_ERROR;
	}
	else
	{
     if (minRail >= railVRangeList[lastRailSwitch].minV && maxRail <= railVRangeList[lastRailSwitch].maxV ) 
		railSwitch = lastRailSwitch; // check that we can change the voltage w/o rail reconfiguration 
 	 else
	 {
		int i;

		for (i=0; i < QFVI_RAIL_LAST; i++ ) 
			if (minRail >= railVRangeList[i].minV && maxRail <= railVRangeList[i].maxV ) 
			{
				railSwitch = railVRangeList[i].rail;
				break;
			}
		if (i == QFVI_RAIL_LAST)
			return STISTATUS_ERROR;
	 }
	}

	if (minRail>0)
		minRail=0;
	if (maxRail<0) 
		maxRail=0;

	switch (railSwitch) {
	case QFVI_RAIL_ZERO:
		reg = 0x20;

		progNegRail=-(minRail-railVoltageShift);
		progPosRail=maxRail+railVoltageShift;

		if (maintainRailSeparation)
		{
			if (progNegRail < 20.0) 
				progNegRail = 20.0;

			if (progPosRail < 20.0) 
				progPosRail = 20.0;
		}


		break;

	case QFVI_RAIL_NEG:
		reg = 0x30;

		progNegRail = -(minRail - railVoltageShift) / 2;
		if ((-minRail) > railExtraVoltagePoint)
			progNegRail += (railExtraVoltageShift) / 2;
		progPosRail = progNegRail;

		break;

	case QFVI_RAIL_POS:
		reg = 0x28;
		progPosRail = (maxRail + railVoltageShift) / 2;
		if (maxRail > railExtraVoltagePoint)
			progPosRail += (railExtraVoltageShift) / 2;

		progNegRail = progPosRail;
		break;
	default:
		return STISTATUS_ERROR;
	}

	// care should be taken not to program rails higher then 37V per Phil P.
	// As a result we shouldn't program more than 36V per rail in bipolar mode and 36.5V per rail in unipolar mode
	
	if (!isQfviXBoard(slot))
	{
		double maxProgRail;
			
		if (railSwitch == QFVI_RAIL_ZERO)
			maxProgRail = 36.0;
		else 
			maxProgRail = 36.5;
		
		if (progPosRail > maxProgRail)
			progPosRail = maxProgRail;
		if (progNegRail > maxProgRail)
		  	progNegRail = maxProgRail; 
	}
	
#if 0
	printf( "\t\t\t                QfviProgramPowerRails ( slot %3d, pin %3d, minRail %8.3f, maxRail %8.3f ) progNegRail %8.3f, progPosRail %8.3f\n", 
			slot, pin, minRail, maxRail, progNegRail, progPosRail );
#endif

	
	if (minRail == shadowMinRail && maxRail == shadowMaxRail && progNegRail == shadowNegRail && progPosRail == shadowPosRail) 
		return STISTATUS_OK; //rails are already programmed, no need to change them

	testHeadBoard->ShadowPowerRails(pin,maxRail,minRail, progPosRail, progNegRail, railSwitch);
	if (isQfviXBoard(slot))
	{
		int prPin = getPairedPin(pin);
		testHeadBoard->ShadowPowerRails(prPin,maxRail,minRail, progPosRail, progNegRail, railSwitch);
	}

	StiQfviCalibration* calibration = GetCalibration(slot);
	if (calibration)
		if (QfviGetTestHeadBoard(slot)->GetCalibrated() == CCV_PASSED)
		{
			double gain   = calibration->GetPowerSupplyGain(pin, QFVI_RAIL_POS);
			double offset = calibration->GetPowerSupplyOffset(pin, QFVI_RAIL_POS);
			progPosRail -= offset;
			progPosRail *= gain;

			gain   = calibration->GetPowerSupplyGain(pin, QFVI_RAIL_NEG);
			offset = calibration->GetPowerSupplyOffset(pin, QFVI_RAIL_NEG);
			progNegRail -= offset;
			progNegRail *= gain;
		}

//	if (QfviIsV1Board(slot) && !isQfviXBoard(slot))
//	{
//		nRailReg = ((STEPREG)(4096*(44.7 - progNegRail) / 37.1));
//		pRailReg = ((STEPREG)(4096*(44.7 - progPosRail) / 37.1));
//	}
//	else
//	{
		nRailReg = ((STEPREG)(4096*(45.9 - progNegRail) / 37.7));
		pRailReg = ((STEPREG)(4096*(45.9 - progPosRail) / 37.7));
//	}

	if ((nRailReg & 0xfff) != nRailReg) 
		nRailReg = 0xfff;
		
	if ((pRailReg & 0xfff) != pRailReg) 
		pRailReg = 0xfff;

	BOOL gateOnReq = FALSE;
	BOOL prGateOnReq = FALSE;

  struct EnergyState {
    Cosmos::CpuTickTime time;
    double energy;

    EnergyState(): energy(0.0) {}
  };
  static EnergyState lastEnergyStates[4]; // 4 channel pairs

  // enery costs, (B for balanced, P for positive, N for negative)
  //   1. ENERGY_BALANCED
  //      B to P
  //      B to N
  //      P to B
  //      N to B
  //   2. ENERGY_POS_NEG
  //      P to N
  //      N to P
  static constexpr double ENERGY_BALANCED(0.128);   // in [J]oules
  static constexpr double ENERGY_POS_NEG(0.328);    // in [J]oules
  static constexpr double ENERGY_COOLING_RATE(3.0); // in [W]atts or [J]oules/[s]econd
  static constexpr double ENERGY_LIMITATION(5.0);   // in J, A maximum amount of energy allowed to be in the Zener(s) at any given time.

  static const bool isDebug(isQfviXBoard(slot) && false /* true */ ); // set true if need debugging outputs
  struct { // debug
    double energyPrev;
    double energyCooling;
    double energyNew;
    double delay;
  } log = {0.0, 0.0, 0.0, 0.0};

	if (lastRailSwitch!=railSwitch)
	{
		if (switch_range != QFVI_RAIL_NO_CHANGE)
		{
			if (QfviIsGatedOn(slot,pin)) {
					QfviGateOff(slot,pin, QFVI_GATEOFF_DEFAULT);
					//lets avoid forcing previous voltage when switching rails
					ForceDac(slot, pin, 0.0, QFVI_RANGE_5V);
					ShadowForce(slot, pin, 0.0);
					QfviSetVoltageRange(slot, pin, QFVI_RANGE_5V, 0, TRUE);
					gateOnReq=TRUE;
			}
			if (isQfviXBoard(slot))
			{
				int prPin = getPairedPin(pin);
				if (QfviIsGatedOn(slot,prPin)) {
						QfviGateOff(slot,prPin, QFVI_GATEOFF_DEFAULT);
						//lets avoid forcing previous voltage when switching rails
						ForceDac(slot, prPin, 0.0, QFVI_RANGE_5V);
						ShadowForce(slot, prPin, 0.0);
						QfviSetVoltageRange(slot, prPin, QFVI_RANGE_5V, 0, TRUE);
						prGateOnReq=TRUE;
				}
			}
			// This is the time required for the instrument to go to 0V - may be less
			// This delay is always happening to catch gate off/change rails situations
			// WaitWithSlotWrite(15000, slot);
			
			QFVI_CHANNEL_MODE mode         = testHeadBoard->GetShadow().GetMeasureMode(pin);
			if (mode != QFVI_MODE_VOLTAGE) 
				WriteRegister (slot, QFVI_GATE_OFF_BASE + ((pin%4)*0x10) + (pin/4)*0x100, 0x40);

			if (mode == QFVI_MODE_POS_RAIL || mode == QFVI_MODE_NEG_RAIL)
				WriteRegister (slot, QFVI_MMODE_BASE + ((pin%4)*0x10) + (pin/4)*0x100, 0x80);

			STEPREG data(0);
			WriteRegister (slot, QFVI_CSR2_BASE + ((pin%4)*0x10) + (pin/4)*0x100, 0x300); // do measurement

			QfviReadChannelRegister (slot, QFVI_CSR2_BASE + ((pin%4)*0x10) + (pin/4)*0x100, &data);
			unsigned int timer = 500000; // 5 sec
			// register read takes not less then 1 us
			while (BusNotDead(data) && (data & 0x0100) && --timer >0)
			{
				WriteRegister (slot, QFVI_CSR2_BASE + ((pin%4)*0x10) + (pin/4)*0x100, 0x200); // clear measurement
				WriteRegister (slot, QFVI_CSR2_BASE + ((pin%4)*0x10) + (pin/4)*0x100, 0x300); // do measurement
				WaitWithSlotWrite(10, slot);
				QfviReadChannelRegister (slot, QFVI_CSR2_BASE + ((pin%4)*0x10) + (pin/4)*0x100, &data);
			}
			if (data & 0x0100)
				TraceDriver ("Qfvi Program power rails timeout.");

			// lets set the measure mode back
			if (mode == QFVI_MODE_CURRENT)
				WriteRegister (slot, QFVI_GATE_OFF_BASE + ((pin%4)*0x10) + (pin/4)*0x100, 0x50);

			if (mode == QFVI_MODE_POS_RAIL)
			{
				WriteRegister (slot, QFVI_GATE_OFF_BASE + ((pin%4)*0x10) + (pin/4)*0x100, 0x60);
				WriteRegister (slot, QFVI_MMODE_BASE + ((pin%4)*0x10) + (pin/4)*0x100, 0xD0);
			}	

			if (mode == QFVI_MODE_NEG_RAIL)
			{
				WriteRegister (slot, QFVI_GATE_OFF_BASE + ((pin%4)*0x10) + (pin/4)*0x100, 0x60);
				WriteRegister (slot, QFVI_MMODE_BASE + ((pin%4)*0x10) + (pin/4)*0x100, 0xC0);
			}	

      { // SPR188025, forced wait for power dissipation to avoid burning diodes
        EnergyState &lastEnergyState(lastEnergyStates[pin % 4]);
        const Cosmos::CpuTickTime &lastSwitchTime(lastEnergyState.time);
        const double lastEnergy(lastEnergyState.energy); // accumulated energy of last rail switching
        const double newEnergy((lastRailSwitch == QFVI_RAIL_ZERO || railSwitch == QFVI_RAIL_ZERO) ? ENERGY_BALANCED : ENERGY_POS_NEG);
        const double dissipatedEnergy = Cosmos::CpuTickTime().time(lastSwitchTime) * ENERGY_COOLING_RATE;

        if (isDebug) {
          log.energyPrev = lastEnergy;
          log.energyCooling = dissipatedEnergy;
          log.energyNew = newEnergy;
        }

        // 1. if time interval from last rail switching to now is long enough to dissipate last energy, we will have a zero last energy.
        // 2. plus expected energy bump of incoming rail switching
        double accumulatedEnergy = ((lastEnergy > dissipatedEnergy) ? (lastEnergy - dissipatedEnergy) : 0.0) + newEnergy;

        // if accumulated energy after rail switching larger than threshold, force wait until it not over threshold to protect diodes from burning
        if (accumulatedEnergy > ENERGY_LIMITATION) {
          // Force a wait here to prevent any overheating Zeners
          const double usDelay((accumulatedEnergy - ENERGY_LIMITATION) / ENERGY_COOLING_RATE * 1.0e6);
          Cosmos::MicroSecDelay::wait(usDelay);
          accumulatedEnergy = ENERGY_LIMITATION;

          if (isDebug) {
            log.delay = usDelay;
          }
        }

        lastEnergyState.energy = accumulatedEnergy;
      }

			WriteRegister(slot, QFVI_RAIL_MISC_BASE+(pin%4), reg);
		}
		else
			return STISTATUS_ERROR;
	}

		reg = 0x1000 | nRailReg;
		WriteRegister(slot, QFVI_RDAC_DATA_BASE+(pin%4), reg);

		reg = 0x8000 | pRailReg;
		WriteRegister(slot, QFVI_RDAC_DATA_BASE+(pin%4), reg);

  // set timestamp for last rail switching
  // since power accumulation only happen on rail switching, no need to update timestamp if rail switching not happen
  if (lastRailSwitch!=railSwitch) {
    if (isDebug) {
      fprintf(stdout, "  energyPrev,%f, energyDissipated,%f, energyNew:%f, usDelay,%f\n",
              log.energyPrev, log.energyCooling, log.energyNew, log.delay);
    }

    lastEnergyStates[pin % 4].time.tag();
  }

		if (gateOnReq) 
			QfviGateOn(slot,pin);
		if (prGateOnReq)
		{
			int prPin = getPairedPin(pin);
			QfviGateOn(slot,prPin);
		}
  
	return STISTATUS_OK;
}


STISTATUS QfviSetPowerRails(UINT slot, UINT pin, double minRail, double maxRail, QFVI_POWER_RAIL switch_mode)
{
	// The rails can be set into auto mode (both min and max are TR_NO_FLOAT)
	// or set explicitly

     STISTATUS status = STISTATUS_OK;
     pin  = ValidQfviPin (slot, pin);
     StiQfviBoard* testHeadBoard = QfviGetTestHeadBoard (slot);

	 if (testHeadBoard) {
	 
      if (pin != INVALIDPIN)
	  {
		 if ((minRail == TR_NO_FLOAT) || (maxRail == TR_NO_FLOAT)) // auto mode
		 {
			QfviSetPowerRailsMode(slot, pin, TRUE);		 
		 }
		 else // manual mode
		 {
			if (testHeadBoard->GetShadow().GetDutyCycleModeOverride(pin) != TR_NO_SHORT
				&& testHeadBoard->GetShadow().GetDutyCycleModeOverride(pin)) 
			{
				TraceDriver ("Can't switch to the expert power rail mode while in voltage supply mode");
				status = STISTATUS_ERROR;
				return status;
			}
			if (isQfviXBoard(slot))
			{
				int prPin = getPairedPin(pin);
				if (testHeadBoard->GetShadow().GetDutyCycleModeOverride(prPin) != TR_NO_SHORT
					&& testHeadBoard->GetShadow().GetDutyCycleModeOverride(prPin))
				{
					TraceDriver ("Can't switch to the expert power rail mode while in voltage supply mode");
					status = STISTATUS_ERROR;
					return status;
				}
			}
			QfviSetPowerRailsMode(slot, pin, FALSE);	 
			status = QfviProgramPowerRails (slot, pin, minRail, maxRail, switch_mode);
		 }
		 ShadowFifoCount(slot, pin, -1, 1, FALSE); //SPR160038
	  }
      else
      {
         TraceDriver (LoadIDriverString (IDS_OVIDRIVER_TRACE10));
         status = STISTATUS_ERROR;
      }
	 }
     return status;
 }
STISTATUS QfviPulseSetup(UINT slot, UINT pin, double gateOnTime,
                          QFVI_GATE_SOURCE source, QFVI_GATE_TRIG_MODE mode, SYNCBUS_LINE line)
{
    STISTATUS status = STISTATUS_OK;
     pin  = ValidQfviPin (slot, pin);
	 ULONG timeCount = (ULONG) (gateOnTime * 33000000.0);    // 33 MHz per tick.

	 if (mode != QFVI_EDGE || source != QFVI_SYNCBUS) {
          TraceIDriver("PulseSetup():  Mode not supported.", TH_SLOT_QFVI);
		  return STISTATUS_ERROR;
	 }

	 if ((pin != INVALIDPIN) && (timeCount < 0x00800000) && (timeCount != 0))
	 {
		ShadowGateTime   (slot, pin, gateOnTime);
		ShadowGateControl(slot, pin, source, mode, line);
		STEPREG timeLo = static_cast<STEPREG>(timeCount & 0x0000ffff);
		STEPREG timeHi = static_cast<STEPREG>(0x80 | ((timeCount & 0x00ff0000) >> 16));
		// If the order of QFVI_GATE_TIME_xx_xx is changed, the translation of
		// BigBusRegisterBus::bigBusInfo2SegBusInfo also need be fixed.
		// The translation is base on following condition
		// 1. Write QFVI_GATE_TIME_LO_x first and then QFVI_GATE_TIME_HI_x
		// 2. Write one channel per time
		WriteRegister (slot, QFVI_GATE_TIME_LO_BASE+(pin%4) + (pin/4)*0x100, timeLo);
		WriteRegister (slot, QFVI_GATE_TIME_HI_BASE+(pin%4) + (pin/4)*0x100, timeHi);

		STEPREG reg = 0; // = 0xAAAA; // disable all other syncbus lines;
		//WriteRegister( slot, QFVI_SYNC_DRV, reg);
		reg |= 0x3 << (line*2);
		WriteRegister( slot, QFVI_SYNC_RCV, reg);

		reg = 0x68 | ((line) & 0x7); // sync bus edge trigger mode
		WriteRegister (slot, QFVI_MEAS_GATE_BASE + (pin%4) + (pin/4)*0x100, reg);
	 }
	 else
    {
        TraceDriver (LoadIDriverString (IDS_OVIDRIVER_TRACE10));
        status = STISTATUS_ERROR;
    }

     return status;
}
/*
double QfviReadDutyCycleCounter(UINT slot, UINT pin)
{
	double result = 1.0;
	if (pin != INVALIDPIN)
	{
		BOOL testHeadPresent = ! IsHWEmulating ();
		StiQfviBoard* board = QfviGetTestHeadBoard (slot);
		if (!board)
			return STISTATUS_ERROR;

		if (testHeadPresent)
		{
			STEPREG reg;
			QfviReadChannelRegister (slot, QFVI_CSR1_BASE+(pin*0x10), &reg);
            if (reg & 0xe0) {
				BOOL railAutoMode = board->GetPowerRailsMode(pin);
				BOOL gatedOn = ! board->GetGated (pin);
				if (!railAutoMode && gatedOn)
					QfviGateOff(slot,pin, QFVI_GATEOFF_DEFAULT);

				while (!BusIsDead(reg) && (reg & 0xe0) && --counter) 
					QfviReadChannelRegister (slot, QFVI_CSR1_BASE+(pin*0x10), &reg);

				if (!railAutoMode && gatedOn)
					QfviGateOn(slot,pin);

				if (counter <= 0) 
					TraceDriver ("Qfvi timed out while waiting for pulse ready.");				
			}

			if (BusIsDead(reg) || counter == 0) 
				return STISTATUS_ERROR;

			QfviClearGateAlarms(slot,pin);
		}
	}
	return result;
}
*/

BOOL QfviIsWaitForFifo (UINT slot, UINT pin) //SPR160038
{
	if (pin != INVALIDPIN) {
		StiQfviBoard* board = QfviGetTestHeadBoard (slot);
		return board->IsWaitForFifo(pin);
	} else {
		return FALSE;
	}
}

STISTATUS QfviWaitForFifoCount (UINT slot, UINT pin, double timeout) //SPR160038
{
	if (pin != INVALIDPIN) {
		BOOL testHeadPresent = ! IsHWEmulating ();
		StiQfviBoard* board = QfviGetTestHeadBoard (slot);
		bool exitWaitLoop = false;
		bool timeOutFlag = false;
		STEPREG currFifoSamples = 0;
		
		if (!board)
			return STISTATUS_ERROR;
			
		if (testHeadPresent) {
			struct timeval tvalue;
			double startTime = 0.0;
			double currTime = 0.0;
			
			if (gettimeofday(&tvalue, NULL) == 0)
				startTime = ((double) tvalue.tv_sec + ((double) tvalue.tv_usec * 1e-6));
			
			int samples = board->GetMeasureSamples(pin);
			int startFifoSamples = board->GetFifoCount(pin);
			if (startFifoSamples == -1) {
				TraceDriver ("Qfvi: can't find preset Fifo count.");
				return STISTATUS_ERROR;
			}
			
			while (!BusIsDead(currFifoSamples) && !exitWaitLoop && !timeOutFlag) {
				ReadRegister (slot, QFVI_FIFO_SMPL_CNT_BASE + (pin%4) + (pin/4)*0x100, &currFifoSamples);
				
				if (currFifoSamples < startFifoSamples)
					exitWaitLoop = !((QFVI_FIFO_SIZE + currFifoSamples - startFifoSamples) < samples);
				else
					exitWaitLoop = !((currFifoSamples - startFifoSamples) < samples);
					
				if (gettimeofday(&tvalue, NULL) == 0) {
					currTime = ((double) tvalue.tv_sec + ((double) tvalue.tv_usec * 1e-6));
					timeOutFlag = ((currTime - startTime) > timeout);
				}
			}
			
			if (timeOutFlag) 
				TraceDriver ("Qfvi timed out while waiting for Fifo count.");
		}
		
		if (BusIsDead(currFifoSamples) || timeOutFlag) 
			return STISTATUS_ERROR;
	}
	return STISTATUS_OK;
}

STISTATUS QfviWaitForPulseReady (UINT slot, UINT pin)
{
	if (pin != INVALIDPIN)
	{
		BOOL testHeadPresent = ! IsHWEmulating ();
		StiQfviBoard* board = QfviGetTestHeadBoard (slot);
		if (!board)
			return STISTATUS_ERROR;

		if (testHeadPresent)
		{
			STEPREG reg, reg2;
			int counter = 250000; // One read takes about 1us
			QfviReadChannelRegister (slot, QFVI_CSR1_BASE+((pin%4)*0x10) + (pin/4)*0x100, &reg);

			QfviReadChannelRegister (slot, QFVI_MISC_BASE+((pin%4)*0x10) + (pin/4)*0x100, &reg2);

			if ((reg & 0xe0) || (reg2 & 0xff)){
				int railAutoMode = board->GetPowerRailsMode(pin);
				// BOOL gatedOn = ! board->GetGated (pin);
				BOOL gatedOn = (reg & 0x20); // get last GateOn status from register
				if (!railAutoMode && gatedOn)
					QfviGateOff(slot,pin, QFVI_GATEOFF_DEFAULT);

				while (!BusIsDead(reg) && ((reg & 0xe0) || (reg2 & 0xff)) && --counter)
				{
					QfviReadChannelRegister (slot, QFVI_CSR1_BASE+((pin%4)*0x10) + (pin/4)*0x100, &reg);
					QfviReadChannelRegister (slot, QFVI_MISC_BASE+((pin%4)*0x10) + (pin/4)*0x100, &reg2);
				}

				if (!railAutoMode && gatedOn)
					QfviGateOn(slot,pin);

				if (counter <= 0) 
					TraceDriver ("Qfvi timed out while waiting for pulse ready.");				
			}

			if (BusIsDead(reg) || counter == 0) 
				return STISTATUS_ERROR;

			QfviClearGateAlarms(slot,pin);
		}
	}
	return STISTATUS_OK;
}

STISTATUS QfviWaitForRailsReady (UINT slot, UINT pin)
{
	if (pin != INVALIDPIN)
	{
		BOOL testHeadPresent = ! IsHWEmulating ();
		StiQfviBoard* board = QfviGetTestHeadBoard (slot);
		if (!board)
			return STISTATUS_ERROR;

		if (testHeadPresent)
		{
			STEPREG reg(0);
			int counter = 500000; // One read takes about 1us
			ReadRegister (slot, QFVI_RAIL_MISC_BASE+(pin%4), &reg);
			while (!BusIsDead(reg) && (reg & 0x8000) && --counter) 
				ReadRegister (slot, QFVI_RAIL_MISC_BASE+(pin%4), &reg);

			if (counter <= 0) 
				TraceDriver ("Qfvi timed out while waiting for the rails.");				

			if (BusIsDead(reg) || counter == 0) 
				return STISTATUS_ERROR;
		}
	}
	return STISTATUS_OK;
}

int 		QfviReadSampleCount(UINT slot, UINT pin)
{
	slot = ValidQfviSlot ( slot);
	pin  = ValidQfviPin  (slot, pin);

	StiQfviBoard* board = QfviGetTestHeadBoard (slot);
	if (!board)
		return STISTATUS_ERROR;


	STEPREG samplesRead = board->GetSetupSampleCount(pin);
	BOOL testHeadPresent = ! IsHWEmulating ();
	if (testHeadPresent)
		ReadRegister(slot, QFVI_FIFO_SMPL_CNT_BASE + (pin%4) + (pin/4)*0x100, &samplesRead);
	return samplesRead;
}


STISTATUS	QfviClearSampleMemory(UINT slot, UINT pin)
{
	slot = ValidQfviSlot ( slot);
	pin  = ValidQfviPin  (slot, pin);

	StiQfviBoard* board = QfviGetTestHeadBoard (slot);
	if (!board)
		return STISTATUS_ERROR;

	board->ResetMeasureTags(pin);
	board->ResetFifoQueue(pin);
	STEPREG reg;

	WriteRegister(slot, QFVI_CSR1_BASE + ((pin%4)*0x10) + (pin/4)*0x100, 0x5000);

	reg = 0x10 << (pin%4);
	WriteRegister(slot, QFVI_CH_CSR + (pin/4)*0x100, reg);

	return STISTATUS_OK;
}

struct RelayXlate
{
     STEPREG reg;
	 STEPREG valOpen;
	 STEPREG valClose;
	 BOOL cpld;
	 BOOL perChannel;
};


static RelayXlate relayMask[QFVI_RELAY_LAST+1] = 
{
	0x05e, 0x0200, 0x0300, FALSE, FALSE, //QFVI_RELAY_LOW_GND = 0,
	0x05e, 0x0008, 0x000c, FALSE, FALSE, //QFVI_RELAY_CAL_SENSE,
	0x05e, 0x0080, 0x00c0, FALSE, FALSE, //QFVI_RELAY_OVI_CAL_FORCE,
	0x05e, 0x0002, 0x0003, FALSE, FALSE, //QFVI_RELAY_METER,
	0x05e, 0x0020, 0x0030, FALSE, FALSE, //QFVI_RELAY_CAL_CURRENT,
	0x05A, 0x0008, 0x000C, FALSE, TRUE, //QFVI_RELAY_FORCE_H,
	0x05A, 0x8000, 0xC000, FALSE, TRUE, //QFVI_RELAY_FORCE_CAL_H,
	0x05A, 0x0002, 0x0003, FALSE, TRUE, //QFVI_RELAY_FORCE_L,
	0x05A, 0x2000, 0x3000, FALSE, TRUE, //QFVI_RELAY_FORCE_CAL_L,
	0x012, 0x0002, 0x0003, TRUE,  TRUE, //QFVI_RELAY_LOCAL_HS,
	0x05A, 0x0200, 0x0300, FALSE, TRUE, //QFVI_RELAY_LOCAL_LS,
	0x05A, 0x0080, 0x00C0, FALSE, TRUE, //QFVI_RELAY_HS,
	0x05A, 0x0020, 0x0030, FALSE, TRUE, //QFVI_RELAY_LS,
	0x05A, 0x0800, 0x0C00, FALSE, TRUE, //QFVI_RELAY_GND_COMM,
	0x01B, 0x0002, 0x0003, TRUE,  TRUE,	// QFVI_ISHARE_1
	0x01B, 0x0008, 0x000C, TRUE,  TRUE,	// QFVI_ISHARE_3
	0x000, 0x0000, 0x0000, FALSE, FALSE //QFVI_RELAY_LAST  
};

STISTATUS QfviSetRelays       (UINT slot, UINT pin, QFVI_RELAY_COMMAND command, QFVI_RELAY_SET setR)
{
	if (isQfviXBoard(slot) && ((setR < QFVI_RELAY_FORCE_H) || (setR > QFVI_RELAY_GND_COMM)))
		return STISTATUS_ERROR;
	slot = ValidQfviSlot ( slot);
	pin  = ValidQfviPin  (slot, pin);
	UINT pinShadow = pin;

	StiQfviBoard* board = QfviGetTestHeadBoard (slot);
	if (!board)
		return STISTATUS_ERROR;

	if (setR >= QFVI_RELAY_LAST) 
		return STISTATUS_ERROR;

	STEPREG reg = relayMask[setR].reg;

	if (relayMask[setR].perChannel) 
	{
		if (relayMask[setR].cpld) 
			reg += (pin%4)*0x10 + (pin/4)*0x100;
		else
		{
			if ((setR == QFVI_RELAY_FORCE_L) || (setR == QFVI_RELAY_FORCE_CAL_L) || (setR == QFVI_RELAY_GND_COMM))
			{
				reg += (pin%4);
				pinShadow = pin%4;
			}
			else
				reg += (pin%4)      + (pin/4)*0x100;
		}
	}

	if (command == QFVI_RELAY_OPEN) 
		WriteRegister(slot, reg, relayMask[setR].valOpen);
	else
		WriteRegister(slot, reg, relayMask[setR].valClose);

	ShadowRelay(slot, pinShadow, setR, command);
	if ((setR == QFVI_RELAY_FORCE_H) ||
		(setR == QFVI_RELAY_FORCE_L) ||
		(setR == QFVI_RELAY_FORCE_CAL_H) ||
		(setR == QFVI_RELAY_FORCE_CAL_L))
	{
		UpdateRelayGndComm(slot, pin);
	}

	return STISTATUS_OK;
}

STISTATUS QfviSetForceGain     (UINT slot, UINT pin, QFVI_RANGES range, double gain)
{
	STISTATUS status = STISTATUS_OK;
	pin  = ValidQfviPin  (slot, pin);

	if (pin != INVALIDPIN)
	{
		StiQfviCalibration* calibration = GetCalibration(slot);
		if (calibration)
			calibration->SetForceGain (pin, range, gain);
	}
	else
	{
		TraceDriver (LoadIDriverString (IDS_OVIDRIVER_TRACE16));
		status = STISTATUS_ERROR;
	}
	return status;
}

STISTATUS QfviSetForceOffset   (UINT slot, UINT pin, QFVI_RANGES range, double offset)
{
	STISTATUS status = STISTATUS_OK;
	pin  = ValidQfviPin  (slot, pin);

	if (pin != INVALIDPIN)
	{
		StiQfviCalibration* calibration = GetCalibration(slot);
		if (calibration)
			calibration->SetForceOffset (pin, range, offset );
	}
	else
	{
		TraceDriver (LoadIDriverString (IDS_OVIDRIVER_TRACE16));
		status = STISTATUS_ERROR;
	}
	return status;
}

STISTATUS QfviSetMeasureGain   (UINT slot, UINT pin, QFVI_RANGES range, double gain)
{
	STISTATUS status = STISTATUS_OK;
	pin  = ValidQfviPin  (slot, pin);

	if (pin != INVALIDPIN)
	{
		StiQfviCalibration* calibration = GetCalibration(slot);
		if (calibration)
			calibration->SetMeasureGain (pin, range, gain);
	}
	else
	{
		TraceDriver (LoadIDriverString (IDS_OVIDRIVER_TRACE16));
		status = STISTATUS_ERROR;
	}
	return status;
}

STISTATUS QfviSetMeasureOffset (UINT slot, UINT pin, QFVI_RANGES range, double offset)
{
	STISTATUS status = STISTATUS_OK;
	pin  = ValidQfviPin  (slot, pin);

	if (pin != INVALIDPIN)
	{
		StiQfviCalibration* calibration = GetCalibration(slot);
		if (calibration)
			calibration->SetMeasureOffset (pin, range, offset);
	}
	else
	{
		TraceDriver (LoadIDriverString (IDS_OVIDRIVER_TRACE16));
		status = STISTATUS_ERROR;
	}
	return status;
}

STISTATUS QfviSetTransientDetectHighGain (UINT slot, UINT pin, QFVI_RANGES range, double gain)
{
	STISTATUS status = STISTATUS_OK;
	pin  = ValidQfviPin  (slot, pin);

	if (pin != INVALIDPIN)
	{
		StiQfviCalibration* calibration = GetCalibration(slot);
		if (calibration)
			calibration->SetTransientDetectHighGain (pin, range, gain);
	}
	else
	{
		TraceDriver (LoadIDriverString (IDS_OVIDRIVER_TRACE16));
		status = STISTATUS_ERROR;
	}
	return status;
}

STISTATUS QfviSetTransientDetectHighOffset (UINT slot, UINT pin, QFVI_RANGES range, double offset)
{
	STISTATUS status = STISTATUS_OK;
	pin  = ValidQfviPin  (slot, pin);

	if (pin != INVALIDPIN)
	{
		StiQfviCalibration* calibration = GetCalibration(slot);
		if (calibration)
			calibration->SetTransientDetectHighOffset (pin, range, offset );
	}
	else
	{
		TraceDriver (LoadIDriverString (IDS_OVIDRIVER_TRACE16));
		status = STISTATUS_ERROR;
	}
	return status;
}

STISTATUS QfviSetTransientDetectLowGain (UINT slot, UINT pin, QFVI_RANGES range, double gain)
{
	STISTATUS status = STISTATUS_OK;
	pin  = ValidQfviPin  (slot, pin);

	if (pin != INVALIDPIN)
	{
		StiQfviCalibration* calibration = GetCalibration(slot);
		if (calibration)
			calibration->SetTransientDetectLowGain (pin, range, gain);
	}
	else
	{
		TraceDriver (LoadIDriverString (IDS_OVIDRIVER_TRACE16));
		status = STISTATUS_ERROR;
	}
	return status;
}

STISTATUS QfviSetTransientDetectLowOffset (UINT slot, UINT pin, QFVI_RANGES range, double offset)
{
	STISTATUS status = STISTATUS_OK;
	pin  = ValidQfviPin  (slot, pin);

	if (pin != INVALIDPIN)
	{
		StiQfviCalibration* calibration = GetCalibration(slot);
		if (calibration)
			calibration->SetTransientDetectLowOffset (pin, range, offset );
	}
	else
	{
		TraceDriver (LoadIDriverString (IDS_OVIDRIVER_TRACE16));
		status = STISTATUS_ERROR;
	}
	return status;
}

STISTATUS QfviSetPowerSupplyGain (UINT slot, UINT pin, QFVI_POWER_RAIL rail, double gain)
{
	STISTATUS status = STISTATUS_OK;
	pin  = ValidQfviPin  (slot, pin);

	if (pin != INVALIDPIN)
	{
		StiQfviCalibration* calibration = GetCalibration(slot);
		if (calibration)
			calibration->SetPowerSupplyGain (pin, rail, gain);
	}
	else
	{
		TraceDriver (LoadIDriverString (IDS_OVIDRIVER_TRACE16));
		status = STISTATUS_ERROR;
	}
	return status;
}

STISTATUS QfviSetPowerSupplyOffset (UINT slot, UINT pin, QFVI_POWER_RAIL rail, double offset)
{
	STISTATUS status = STISTATUS_OK;
	pin  = ValidQfviPin  (slot, pin);

	if (pin != INVALIDPIN)
	{
		StiQfviCalibration* calibration = GetCalibration(slot);
		if (calibration)
			calibration->SetPowerSupplyOffset (pin, rail, offset);
	}
	else
	{
		TraceDriver (LoadIDriverString (IDS_OVIDRIVER_TRACE16));
		status = STISTATUS_ERROR;
	}
	return status;
}

double QfviGetPowerSupplyProgrammedVoltage (UINT slot, UINT pin, QFVI_POWER_RAIL rail)
{
	double result = TR_NO_FLOAT;
	pin  = ValidQfviPin  (slot, pin);

	if (pin != INVALIDPIN)
	{
		StiQfviBoard* testHeadBoard = QfviGetTestHeadBoard (slot);
		if (rail==QFVI_RAIL_POS)
			result = testHeadBoard->GetShadow().GetChannel(pin).m_posRailDac; 
		if (rail==QFVI_RAIL_NEG)
			result = testHeadBoard->GetShadow().GetChannel(pin).m_negRailDac; 
	}
	return result;
}

QFVI_POWER_RAIL QfviGetPowerSupplyProgrammedMode (UINT slot, UINT pin)
{
	QFVI_POWER_RAIL result = QFVI_RAIL_ZERO;
	pin  = ValidQfviPin  (slot, pin);

	if (pin != INVALIDPIN)
	{
		StiQfviBoard* testHeadBoard = QfviGetTestHeadBoard (slot);
		result = testHeadBoard->GetShadow().GetChannel(pin).m_railSwitch; 
	}
	return result;
}

/*
STISTATUS QfviSetLowZOffset (UINT slot, UINT pin, QFVI_RANGES range, STEPREG offset)
{
    STISTATUS status = STISTATUS_OK;
    pin  = ValidPpviPin  (slot, pin);

    if (pin != INVALIDPIN)
    {
        StiPpviCalibration* calibration = GetCalibration(slot);
        if (calibration)
            calibration->SetLowZOffset (pin, range, offset);
    }
    else
    {
        TraceDriver (LoadIDriverString (IDS_OVIDRIVER_TRACE17));
        status = STISTATUS_ERROR;
    }
    return status;
}

STISTATUS PpviSetHighZOffset (UINT slot, UINT pin, PPVI_RANGES range, STEPREG offset)
{
    STISTATUS status = STISTATUS_OK;
    pin  = ValidPpviPin  (slot, pin);

    if (pin != INVALIDPIN)
    {
        StiPpviCalibration* calibration = GetCalibration(slot);
        if (calibration)
            calibration->SetHighZOffset (pin, range, offset);
    }
    else
    {
        TraceDriver (LoadIDriverString (IDS_OVIDRIVER_TRACE17));
        status = STISTATUS_ERROR;
    }
    return status;
}

*/


/////////
// 
/*
static void GoToConnect (UINT slot, UINT pin, const HcoviChannelState& storedState)
{
    const HcoviChannelState& hardwareState = GetChannelHsState(slot, pin);
    if (storedState.connection == HCOVI_DISCONNECTED)
    {   // if the connection and analog connection are different, 
        // then the disconnected on must go first due to shared relays.
        if (storedState.connection != hardwareState.connection)
            HcoviConnect(slot, pin + 1, storedState.connection, HCOVI_GATE_SWITCH);
        if (storedState.analogConnection != hardwareState.analogConnection)
            HcoviConnectAnalog(slot, pin + 1, storedState.analogConnection, HCOVI_GATE_SWITCH);
    }
    else
    {
        if (storedState.analogConnection != hardwareState.analogConnection)
            HcoviConnectAnalog(slot, pin + 1, storedState.analogConnection, HCOVI_GATE_SWITCH);
        if (storedState.connection != hardwareState.connection)
            HcoviConnect(slot, pin + 1, storedState.connection, HCOVI_GATE_SWITCH);
    }
}

static void GoToGate (UINT slot, UINT pin, const HcoviChannelState& storedState)
{
    const HcoviChannelState& hardwareState = GetChannelHsState(slot, pin);
    if (storedState.gated != hardwareState.gated)
        if (storedState.gated)
            HcoviGateOff (slot, pin + 1, FALSE);
        else
            HcoviGateOn  (slot, pin + 1, FALSE);
}

static void GoToRelays (UINT slot, UINT pin, const HcoviChannelState& storedState)
{
    const HcoviChannelState& hardwareState = GetChannelHsState(slot, pin);
    if (storedState.relays[HCOVI_RELAY_FORCE] != hardwareState.relays[HCOVI_RELAY_FORCE])
        HcoviSetRelays(slot, pin + 1, storedState.relays[HCOVI_RELAY_FORCE], HCOVI_RELAY_FORCE);
    if (storedState.relays[HCOVI_RELAY_SENSE] != hardwareState.relays[HCOVI_RELAY_SENSE])
        HcoviSetRelays(slot, pin + 1, storedState.relays[HCOVI_RELAY_SENSE], HCOVI_RELAY_SENSE);
    if (storedState.relays[HCOVI_RELAY_CALIBRATION] != hardwareState.relays[HCOVI_RELAY_CALIBRATION])
        HcoviSetRelays(slot, pin + 1, storedState.relays[HCOVI_RELAY_CALIBRATION], HCOVI_RELAY_CALIBRATION);
    if (storedState.relays[HCOVI_RELAY_CBIT] != hardwareState.relays[HCOVI_RELAY_CBIT])
        HcoviSetCBits(slot, pin + 1, storedState.relays[HCOVI_RELAY_CBIT]);
    if (storedState.localGroundSense != hardwareState.localGroundSense)
        HcoviConnectLocalGroundSense (slot, storedState.localGroundSense);
}

static void GoToForce (UINT slot, UINT pin, const HcoviChannelState& storedState)
{
    const HcoviChannelState& hardwareState = GetChannelHsState(slot, pin);
    if (IsStateChanged(slot, pin, storedState.mode, storedState.range) ||
        storedState.clampLoDacParallel != hardwareState.clampLoDacParallel ||
        storedState.clampHiDacParallel != hardwareState.clampHiDacParallel ||
        storedState.forceDacParallel != hardwareState.forceDacParallel)
        if (storedState.mode == HCOVI_MODE_CURRENT)
            HcoviSetCurrent(slot, pin + 1, storedState.forceDacParallel, storedState.clampHiDacParallel, storedState.clampLoDacParallel, storedState.range);
        else
            HcoviSetVoltage(slot, pin + 1, storedState.forceDacParallel, storedState.clampHiDacParallel, storedState.clampLoDacParallel, storedState.currentMeasureRange, storedState.range);
}

static void GoToCompensation (UINT slot, UINT pin, const HcoviChannelState& storedState)
{
    const HcoviChannelState& hardwareState = GetChannelHsState(slot, pin);
//    if (storedState.compensationCapGain != hardwareState.compensationCapGain ||
//        storedState.compensationCapTime != hardwareState.compensationCapTime)
//        HcoviSetCompensationUser(slot, pin + 1, storedState.compensationCapGain, storedState.compensationCapTime);
    if (storedState.compensationCap != hardwareState.compensationCap)
        HcoviSetCompensationByCapOnly(slot, pin + 1, storedState.compensationCap);
}

static void GoToSetMeasure (UINT slot, UINT pin, const HcoviChannelState& storedState)
{
    const HcoviChannelState& hardwareState = GetChannelHsState(slot, pin);
    if (storedState.measureMode         != hardwareState.measureMode         || 
        storedState.voltageMeasureRange != hardwareState.voltageMeasureRange || 
        storedState.currentMeasureRange != hardwareState.currentMeasureRange) 
    {
        HCOVI_RANGES measureRange = storedState.currentMeasureRange;
        if (storedState.measureMode == HCOVI_MODE_VOLTAGE || storedState.measureMode == HCOVI_MODE_DIFFERENTIAL)
            measureRange = storedState.voltageMeasureRange;
        HcoviSetMeasure (slot, pin + 1, storedState.measureMode, measureRange, FALSE);
    }
}

static void GoToMeasureSetup (UINT slot, UINT pin, const HcoviChannelState& storedState)
{
    const HcoviChannelState& hardwareState = GetChannelHsState(slot, pin);
    if (storedState.measureSetupMode  != hardwareState.measureSetupMode || 
        storedState.measureSamples    != hardwareState.measureSamples   || 
        storedState.measurePeriod     != hardwareState.measurePeriod    || 
        storedState.measureSyncbusLine!= hardwareState.measureSyncbusLine)
    {
        HcoviMeasureSetup (slot, pin + 1, 0, storedState.measureSetupMode, storedState.measureSamples, storedState.measurePeriod, storedState.measureSyncbusLine, TRUE);
    }
}
*/

STISTATUS QfviTestAndUpdateState (UINT slot, UINT pin, QfviChannelState& testState)
{
    STISTATUS status = STISTATUS_OK;
/*
    pin  = ValidHcoviPin  (slot, pin);
    if (pin != INVALIDPIN)
    {
        SuppressRegisterIO (TRUE);
        SetTestState (slot, pin, &testState);
        
        HCOVI_CONNECTION_MODE amode = testState.analogConnection;
        if (testState.connection == HCOVI_DISCONNECTED)
        {   // if the connection and analog connection are different, 
            // then the disconnected on must go first due to shared relays.
            HcoviConnect       (slot, pin + 1, testState.connection, HCOVI_HOT_SWITCH);
            if (pin < 2)
                HcoviConnectAnalog (slot, pin + 1, amode, HCOVI_HOT_SWITCH);
        }
        else
        {
            if (pin < 2)
                HcoviConnectAnalog (slot, pin + 1, amode, HCOVI_HOT_SWITCH);
            HcoviConnect       (slot, pin + 1, testState.connection, HCOVI_HOT_SWITCH);
        }
//        GoToRelays    (slot, pin, storedState);
//        GoToGate      (slot, pin, storedState);
        HcoviGetTestHeadBoard(slot)->ModShadow().SwitchModeIndex(pin);
        HcoviGetTestHeadBoard(slot)->ModShadow().SwitchMeasureModeIndex(pin);
        if (testState.mode == HCOVI_MODE_CURRENT)
            HcoviSetCurrent(slot, pin + 1, testState.forceDacParallel, testState.clampHiDacParallel, testState.clampLoDacParallel, testState.range);
        else
            HcoviSetVoltage(slot, pin + 1, testState.forceDacParallel, testState.clampHiDacParallel, testState.clampLoDacParallel, testState.currentMeasureRange, testState.range);
//        HcoviSetCompensationUser(slot, pin + 1, testState.compensationCapGain, testState.compensationCapTime);
//        HcoviSetCompensationByCapOnly(slot, pin + 1, testState.compensationCap);
//        HCOVI_RANGES measureRange = testState.currentMeasureRange;
//        if (testState.measureMode == HCOVI_MODE_VOLTAGE || testState.measureMode == HCOVI_MODE_DIFFERENTIAL)
//            measureRange = testState.voltageMeasureRange;
//        HcoviSetMeasure (slot, pin + 1, testState.measureMode, measureRange, FALSE);
//        HcoviMeasureSetup (slot, pin + 1, 0, testState.measureSetupMode, testState.measureSamples, testState.measurePeriod, testState.measureSyncbusLine, TRUE);
        SetTestState (slot, pin, NULL);
        SuppressRegisterIO (FALSE);
    }
    else
    {
        TraceDriver (LoadIDriverString (IDS_OVIDRIVER_TRACE19));
        status = STISTATUS_ERROR;
    }
*/
    return status;
}


static STISTATUS QfviSortV(UINT* slots, UINT* pins, UINT cnt,                            
							double* force,
						   QFVI_CHANNEL_MODE* mode,
                           QFVI_RANGES* range,
                           double* bandWidth,
                           BOOL* compensation,
						   BOOL* voltageSupplyMode)
{
	//Given that the size of the array is supposed to be small bubble sort is used for simplicity
	int i,j;
	ASSERT(slots);
	ASSERT(pins);

	for (i=cnt-1;i>=0;i--)
		for (j=1;j<=i;j++) 
		{
			if ((slots[j-1]==slots[j] && pins[j-1]==pins[j])) 
				return STISTATUS_ERROR;

			if (slots[j-1]>slots[j] || (slots[j-1]==slots[j] && pins[j-1]>pins[j])) 
			{
				UINT tmpI;
				double tmpD;
				BOOL tmpB;
				QFVI_RANGES tmpR;
				QFVI_CHANNEL_MODE tmpM;

				tmpI=slots[j-1];
				slots[j-1]=slots[j];
				slots[j]=tmpI;

				tmpI=pins[j-1];
				pins[j-1]=pins[j];
				pins[j]=tmpI;

				if (mode) {
					tmpM=mode[j-1];
					mode[j-1]=mode[j];
					mode[j]=tmpM;
				}
				
				if (force) {
					tmpD=force[j-1];
					force[j-1]=force[j];
					force[j]=tmpD;
				}

				if (bandWidth) {
					tmpD=bandWidth[j-1];
					bandWidth[j-1]=bandWidth[j];
					bandWidth[j]=tmpD;
				}

				if (range) {
					tmpR=range[j-1];
					range[j-1]=range[j];
					range[j]=tmpR;
				}

				if (compensation) {
					tmpB=compensation[j-1];
					compensation[j-1]=compensation[j];
					compensation[j]=tmpB;			
				}

				if (voltageSupplyMode) {
					tmpB=voltageSupplyMode[j-1];
					voltageSupplyMode[j-1]=voltageSupplyMode[j];
					voltageSupplyMode[j]=tmpB;			
				}


			}
		}
	return STISTATUS_OK;
}

static BOOL QfviCurrentSharingRequired (UINT slot, UINT pin)
{
    StiQfviBoard* testHeadBoard = QfviGetTestHeadBoard (slot);
	ASSERT(testHeadBoard);
	const char* connection = testHeadBoard->GetShadow().GetInterconnectMode(pin);
	if (strstr(connection,"p")!=NULL)
		return TRUE;
	else
		return FALSE;
}

static void QfviSetContinuousPowerSupplyMode(UINT slot, UINT pin, BOOL enable)
{
	StiQfviBoard* testHeadBoard = QfviGetTestHeadBoard (slot);
	ASSERT(testHeadBoard);
	BOOL oldStatus = testHeadBoard->GetShadow().GetDutyCycleModeOverride(pin);
	if (enable == oldStatus && !IsSeqRecording()) //for safety we will always update this value while in the sequence
		return;

	testHeadBoard->ModShadow().SetDutyCycleModeOverride(pin, enable);
	if (enable)
	{
		WriteRegister(slot, QFVI_CSR2_BASE+((pin%4)*0x10) + (pin/4)*0x100, 0x2000);
	}
	else
	{
		WriteRegister(slot, QFVI_CSR2_BASE+((pin%4)*0x10) + (pin/4)*0x100, 0x3000);
	}
	return;
}

static UINT iShareArray[8]=
 {
		 0b11111110, // masterChannel 0, slaves 1..7
		 0b00100010, // masterChannel 1, slaves 5
		 0b11001100, // masterChannel 2, slaves 3,6,7
		 0b10001000, // masterChannel 3, slaves 7
		 0b11110000, // masterChannel 4, slaves 5,6,7
		 0b00000000,
		 0b11000000, // masterChannel 6, slaves 7
		 0b00000000
 };

STISTATUS QfviForceM	  (UINT*   slots,
                           UINT*   pins,
						   UINT cnt,
						   QFVI_CHANNEL_MODE* mode,
                           double* force,
                           QFVI_RANGES* range,
                           double* bandWidth,
                           BOOL* ampMeterCompensation,
						   BOOL* voltageSupplyMode,
						   BOOL applyToHardware)
{
 //--------------------------------------------------------------------------------
 // Set range to the best choice, and then set the force Dac.
 //--------------------------------------------------------------------------------
     STISTATUS status = STISTATUS_OK;

	 UINT k;

#if 0
	printf( "\t\t\t  ###########   QfviForceM ( slot %3d, pin %3d, cnt %d, forceVoltage %8.3f, range %8d, %s )\n", 
			slots[ 0 ], pins[ 0 ], cnt, force[ 0 ], range[ 0 ], voltageSupplyMode[ 0 ] ? "CONT" : "PULSED" );
#endif

	 for (k=0;k<cnt;k++) {
		 slots[k] =  ValidQfviSlot(slots[k]);
		 pins[k] = ValidQfviPin(slots[k],pins[k]);

		 if (mode[k]!=QFVI_MODE_VOLTAGE && mode[k]!=QFVI_MODE_CURRENT) {
			 ASSERT(0);
			 return STISTATUS_ERROR;
		 }

#if 0
	printf( "\t\t\t                           ( slot %3d, pin %3d, cnt %d, forceVoltage %8.3f, range %8d, %s )\n", 
			slots[ k ], pins[ k ], cnt, force[ k ], range[ k ], voltageSupplyMode[ k ] ? "CONT" : "PULSED" );
#endif

		 if (range[k] == QFVI_RANGE_AUTO)  // AutoRange
			 if (mode[k]==QFVI_MODE_CURRENT) 
				 range[k] = QfviFindIRangeEnum (fabs(force[k]));
			 else
				 range[k] = QfviFindVRangeEnum (fabs(force[k]));
		 if (range[k] == QFVI_RANGE_AUTO)  // Range not found
		 {
			 QFVI_DEBUG_ASSERT("QfviForce(): Autoranging failed");
		 }
	 }

	 if (STISTATUS_ERROR==QfviSortV(slots,pins,cnt, force, mode, range, bandWidth, ampMeterCompensation, voltageSupplyMode))
		 return STISTATUS_ERROR; //same pin encountered multiple times


	 for (k=0;k<cnt;k++) 
	 {
		 StiQfviBoard* testHeadBoard = QfviGetTestHeadBoard (slots[k]);
		 QFVI_CHANNEL_MODE oldMode = testHeadBoard->GetShadow().GetMode(pins[k]);
		 if (oldMode != mode[k] && oldMode != QFVI_MODE_NO_CHANGE)
		 {
		 	ForceLoopGain(slots[k], pins[k], 0.0, FALSE);
			ForceBandWidth(slots[k], pins[k], 0.0, FALSE);
		 }

		 if (voltageSupplyMode && voltageSupplyMode[k])
		 {
			if (mode[k]!=QFVI_MODE_VOLTAGE) 
			{
			 char buffer[512];
			 sprintf(buffer,"Can't force current in voltage supply mode in QfviSetVoltage() function call for slot %d, pin %d", slots[k], pins[k]);
			 TraceDriver (buffer);
			 status = STISTATUS_ERROR;
			 continue;
			}
			if (IsSeqRecording())
			{
				if (k==0)   // let's print the message only once
				{
					char buffer[512];
					sprintf(buffer,"Can't use voltage supply mode from inside the sequence in QfviSetVoltage() function call.");
					TraceDriver (buffer);
				}
				status = STISTATUS_ERROR;
				continue;
			}
			if (!testHeadBoard->GetPowerRailsMode(pins[k])) //rails are not in automatic mode
			{
				char buffer[512];
				sprintf(buffer,"Can't use voltage supply mode while the rails are in the expert mode in QfviSetVoltage() function call for slot %d, pin %d", slots[k], pins[k]);
				TraceDriver (buffer);
				status = STISTATUS_ERROR;
				continue;
			}
		 }
		 if (voltageSupplyMode)
			 QfviSetContinuousPowerSupplyMode(slots[k], pins[k], voltageSupplyMode[k]);
		 else
			 QfviSetContinuousPowerSupplyMode(slots[k], pins[k], FALSE);

		 if (mode[k]!=QFVI_MODE_VOLTAGE)
			 continue;

     int railAutoMode = testHeadBoard->GetPowerRailsMode(pins[k]);
		 if (railAutoMode == TR_NO_SHORT) 
			 railAutoMode = FALSE;
      
		 if (IsSeqRecording() && railAutoMode) // Sequencer usage with automatic rails mode is not permitted.
		 {
			char buffer[512];
			sprintf(buffer,"Automatic rail voltage setting is not supported when running in sequences. User must explicitly set the rail voltages using VI.SetRailsV (Pins, Vmax, Vmin, RailsMode);, before running the sequence.");
			TraceDriver (buffer);
			status = STISTATUS_ERROR;
		 }
      
		 if (QfviSetPowerRailsVoltage (slots[k], pins[k], force[k], force[k])!=STISTATUS_OK) 
		 {
			char buffer[512];
			sprintf(buffer,"Can't force %f V (power rails reconfiguration is required) in QfviSetVoltage() function call for slot %d, pin %d", force[k], slots[k], pins[k]);
			TraceDriver (buffer);
			status = STISTATUS_ERROR;
		 }
	 }

	 if (status!=STISTATUS_OK) 
		 return status;

	 UINT extraPins;

	 UINT qfviPins = QfviChannelCount(slots[0]);
	 for (k=0;k<cnt;k++) 
	 {
		 double iRangeValue[QFVIX_PINS];
		 BOOL validMag[QFVIX_PINS];
		 BOOL currentSharingChanged[QFVIX_PINS];
		 UINT l;
		 extraPins = 0;
		 while ((k+extraPins+1)<cnt && slots[k]==slots[k+extraPins+1])
			 extraPins++;

		 if (extraPins>qfviPins) //something isn't right, lets do them one-by-one
			 extraPins = 0;

		 for (l=0;l<=extraPins;l++) 
		 {
			 StiQfviBoard* testHeadBoard = QfviGetTestHeadBoard (slots[k+l]);
			 QFVI_CHANNEL_MODE oldMode = testHeadBoard->GetShadow().GetMode(pins[k+l]);

			 iRangeValue[l]=QfviGetRangeValue (range[k+l]);
			 validMag[l]=QfviCheckMagnitude (force[k+l], iRangeValue[l]);
			 if (validMag[l] && pins[k+l] != INVALIDPIN /*&& bandWidth <= VMODE_MAX_BANDWIDTH*/)
			 {      
				 if (QfviCurrentSharingRequired(slots[k+l], pins[k+l])
					 && mode[k+l]!=oldMode) 
				 {
					 // We need to go to 0 volts before enabling or disabling current sharing circuit
					 ForceDac(slots[k+l], pins[k+l], 0.0, range[k+l]);
					 ShadowForce(slots[k+l], pins[k+l], 0.0);
					 QfviSetVoltageRange(slots[k+l], pins[k+l], QFVI_RANGE_2P5V, bandWidth[k+l], ampMeterCompensation[k+l]); // load settings
					 currentSharingChanged[l] = TRUE;
				 }
				 else
				 {
					 ForceDac(slots[k+l], pins[k+l], force[k+l], range[k+l]);
					 ShadowForce(slots[k+l], pins[k+l], force[k+l]);
					 currentSharingChanged[l] = FALSE;
				 }
			 }
			 else
			 {
				 TraceDriver (LoadIDriverString (IDS_OVIDRIVER_TRACE9));
				 status = STISTATUS_ERROR;
			 }
		 }

		 // Now lets enable (or disable current sharing where nessessary
		 for (l=0;l<=extraPins;l++) 
		 {
			 if (currentSharingChanged[l]) 
			 {
				 StiQfviBoard* testHeadBoard = QfviGetTestHeadBoard (slots[k+l]);
				 UINT masterChannel = testHeadBoard->GetShadow().GetIShareMasterChannel(pins[k+l]);
				 if (!isQfviXBoard(slots[k+l]))
				 {
					 if (mode[k+l]==QFVI_MODE_VOLTAGE)
					 { // enable current sharing
						 if (masterChannel==0 && pins[k+l]!=0)
							 QfviSetRelays(slots[k+l],pins[k+l],QFVI_RELAY_CLOSE, QFVI_RELAY_ISHARE_1);
						 if (masterChannel==2 && pins[k+l]==3)
							 QfviSetRelays(slots[k+l],pins[k+l],QFVI_RELAY_CLOSE, QFVI_RELAY_ISHARE_3);
					 }
					 else
					 { // disable current sharing
						 if (masterChannel==0 && pins[k+l]!=0)
							 QfviSetRelays(slots[k+l],pins[k+l],QFVI_RELAY_OPEN, QFVI_RELAY_ISHARE_1);
						 if (masterChannel==2 && pins[k+l]==3)
							 QfviSetRelays(slots[k+l],pins[k+l],QFVI_RELAY_OPEN, QFVI_RELAY_ISHARE_3);
					 }
				 }
				 else
				 {
					 UINT iShare = 0;
					 if ((mode[k+l]==QFVI_MODE_VOLTAGE) && (l > 0)) // enable current sharing only for slave channels
					 { // enable current sharing
						 if ((iShareArray[masterChannel] & (1 << pins[k+l])) != 0)
							 iShare = (0x8 + masterChannel + 1) << (((7 - pins[k+l])%4)*4);

						 if (iShare != 0)
						 {
							 WriteRegister (slots[k+l], QFVI_GATE_OFF_BASE + (pins[k+l]%4)*0x10 + (pins[k+l]/4)*0x100, 0x3);
							 WriteRegister (slots[k+l], QFVI_RLY_I_SHARE_L + (pins[k+l]/4)*0x100, iShare);
						 }
					 }
					 else
					 { // disable current sharing
						 if ((iShareArray[masterChannel] & (1 << pins[k+l])) != 0)
							 iShare = 0x8 << (((7 - pins[k+l])%4)*4);

						 if (iShare != 0)
						 {
							 WriteRegister (slots[k+l], QFVI_GATE_OFF_BASE + (pins[k+l]%4)*0x10 + (pins[k+l]/4)*0x100, 0x2);
							 WriteRegister (slots[k+l], QFVI_RLY_I_SHARE_L + (pins[k+l]/4)*0x100, iShare);
						 }
					 }
				 }
				 ForceDac(slots[k+l], pins[k+l], force[k+l], range[k+l]);
				 ShadowForce(slots[k+l], pins[k+l], force[k+l]);
			 }
		 }

		 for (l=0;l<=extraPins;l++) 
		 {
		   StiQfviBoard* testHeadBoard = QfviGetTestHeadBoard (slots[k+l]);
		   if (testHeadBoard) 
		   {
			if (mode[k+l]==QFVI_MODE_CURRENT) 
			{
			 double posClamp = testHeadBoard->GetShadow().GetVClampHi(pins[k+l]);
			 double negClamp = testHeadBoard->GetShadow().GetVClampLo(pins[k+l]);
			 QFVI_RANGES vRange = testHeadBoard->GetShadow().GetVClampRange(pins[k+l]);
			 QFVI_CHANNEL_MODE oldMode = testHeadBoard->GetShadow().GetMode(pins[k+l]);
			 if ((oldMode != QFVI_MODE_CURRENT || currentSharingChanged[l])&& posClamp!=TR_NO_FLOAT && negClamp!=TR_NO_FLOAT && validMag[l])  
				 ForceVClamps(slots[k+l], pins[k+l], posClamp, negClamp, vRange, FALSE);
			}
			else
			{
				double posClamp = testHeadBoard->GetShadow().GetIClampHi(pins[k+l]);
				double negClamp = testHeadBoard->GetShadow().GetIClampLo(pins[k+l]);

				if (voltageSupplyMode[k+l] && posClamp!=TR_NO_FLOAT && negClamp!=TR_NO_FLOAT) 
				{
					if (force[k+l] > 0.1) 
					{
                        negClamp = (negClamp < -0.75) ? -0.75 : negClamp;
					}
					else
					{
						 if ( isQfviXBoard( slots[k+1] ) )
						 {
							negClamp = (negClamp < -2.5) ? -2.5 : negClamp;
						 }
						 else
						 {
							negClamp = (negClamp < -1.5) ? -1.5 : negClamp;
						 }
					}

					if (force[k+l] < -0.1) 
					{
						posClamp = (posClamp > 0.75) ? 0.75 : posClamp;
					}
					else
					{
						 if ( isQfviXBoard( slots[k+1] ) )
						 {
							posClamp = (posClamp > 2.5) ? 2.5 : posClamp;
						 }
						 else
						 {
							posClamp = (posClamp > 1.5) ? 1.5 : posClamp;
						 }
					}
				}
				QFVI_RANGES iRange = testHeadBoard->GetShadow().GetIClampLastRange(pins[k+l]);
				QFVI_CHANNEL_MODE oldMode = testHeadBoard->GetShadow().GetMode(pins[k+l]);
				if ((oldMode != QFVI_MODE_VOLTAGE || currentSharingChanged[l]||voltageSupplyMode[k+l])&& posClamp!=TR_NO_FLOAT && negClamp!=TR_NO_FLOAT && validMag[l])  
				{
					ForceIClamps(slots[k+l], pins[k+l], posClamp, negClamp, iRange, TRUE);
					ShadowIClamps (slots[k+l], pins[k+l], posClamp, negClamp, iRange);
				}
			}
		   }
		 }

		 if (extraPins==0)
		 {
			 if (mode[k]==QFVI_MODE_CURRENT)
				QfviSetCurrentRange(slots[k], pins[k], range[k], bandWidth[k], ampMeterCompensation[k]); // load settings as well
			else
				QfviSetVoltageRange(slots[k], pins[k], range[k], bandWidth[k], ampMeterCompensation[k]); // load settings as well
		 }
		 else
		 {
			 STEPREG goReg = 0x0;
			 for (l=0;l<=extraPins;l++) 
				 if (validMag[l])
				 {
					 if (mode[k+l]==QFVI_MODE_CURRENT)
						 QfviSetCurrentRange(slots[k+l], pins[k+l], range[k+l], bandWidth[k+l], ampMeterCompensation[k+l], FALSE);
					 else
						 QfviSetVoltageRange(slots[k+l], pins[k+l], range[k+l], bandWidth[k+l], ampMeterCompensation[k+l], FALSE);
					 goReg |= (1 << ((pins[k+l]%4) + 12));
				 }

		//do a dummy register read of the QFVI_FMODE register, which has been written in "QfviSetCurrent/VoltageRange"
		STEPREG rData(0);
			 if (!IsSeqRecording())
		ReadRegister(slots[k], QFVI_FMODE_BASE + ((pins[k]%4)*0x10) + (pins[k]/4)*0x100, &rData);
			 else
				 SeqWait(0.000006); // 6uSec delay
		    if (applyToHardware)
				WriteRegister(slots[k],QFVI_CH_CSR + (pins[k]/4)*0x100 , goReg); // load all 4 channels at once
		 }
		 k+=extraPins;
	}
    return status;
 }



double    QfviReadDutyCycleCredit       	(UINT slot, UINT pin)
{

	STEPREG reg;
	double result;

	if (QfviGateAlarms(slot, pin)!=QFVI_GATE_ALARM_NONE)
		return 0.0;

	QfviReadChannelRegister(slot, QFVI_MISC_BASE+((pin%4)*0x10) + (pin/4)*0x100, &reg);
	reg = reg & 0xff;

	result = 1.0 - ((double)reg / (double)0xC8);
	return result;
}


///////////////////////////////////////////////////////////////////////////////
// Transient Detect section
///////////////////////////////////////////////////////////////////////////////

#define TD_DAC_MAX_VOLTAGE	 		4.096	// Transient Detect DAC maximum exactly voltage (used for DAC conversion)
#define TD_DAC_MIN_VOLTAGE	 	   -4.096	// Transient Detect DAC minimum exactly voltage (used for DAC conversion)
#define TD_DAC_HIGH_DISABLE_CODE 	0x7FFF  // Transient Detect DAC code for disable high limit (for DAC's data twos complement coding)
#define TD_DAC_LOW_DISABLE_CODE		0x8000  // Transient Detect DAC code for disable low limit (for DAC's data twos complement coding)

#define TD_RANGELIST_SIZE 8

#define TD_DELAY_SEND				1.6		// delay after sending the code to Transient Detect DAC [usec]
#define TD_DELAY_POWER_UP			12.0	// delay after power up of Transient Detect DAC [usec]
#define TD_DELAY_UPDATE 			11.0	// delay after update of Transient Detect DAC [usec]

// Transient Detect ranges table entry
struct TransientDetectRangeXlate
{
     double maxValue;				// range maximum value, range is -maxValue ... maxValue
	 double convRangeMinValue; 		// converted range minimum exactly voltage (on the input of comparator, used for DAC conversion)
	 double convRangeMaxValue; 		// converted range maximum exactly voltage (on the input of comparator, used for DAC conversion)
     QFVI_RANGES rangeEnum;			// QFVI range enumeration
};

// Transient Detect ranges table
static TransientDetectRangeXlate TD_rangeList [TD_RANGELIST_SIZE] =
 {
     60.0, 		-2.5927, 	2.5927,		QFVI_RANGE_60V,
     5.0, 		-2.399,		2.399,		QFVI_RANGE_5A,
     0.5, 		-2.399,		2.399,		QFVI_RANGE_500MA,
     0.05, 		-2.401,		2.401,		QFVI_RANGE_50MA,
     0.005, 	-2.399,		2.399,		QFVI_RANGE_5MA,
     0.0005, 	-2.423,		2.423,		QFVI_RANGE_500UA,
     0.00005, 	-2.425,		2.425,		QFVI_RANGE_50UA,
     0.000005, 	-2.425,		2.425,		QFVI_RANGE_5UA
 };

// Find range index in the Transient Detect ranges table
static int TD_FindRangeEnumIndex (QFVI_RANGES range)
{
	int i;

    for (i = 0 ; i < TD_RANGELIST_SIZE ; i++)
        if (range == TD_rangeList[i].rangeEnum)
            return i;
    return -1;
}

// Disable Transient Detect limits  when changing current range
STISTATUS QfviDisableTD  (UINT* slots, UINT* pins, UINT cnt, QFVI_CHANNEL_MODE* mode,
                          double* force, QFVI_RANGES* range, BOOL* tdena)
{
	STISTATUS status = STISTATUS_OK;
	if (!isQfviXBoard(slots[0]))
		return status;

	UINT k;
	// Set range to the best choice
	for (k=0; k < cnt; k++) {
		slots[k] = ValidQfviSlot(slots[k]);
		pins[k]  = ValidQfviPin(slots[k], pins[k]);

		if (mode[k] == QFVI_MODE_CURRENT)
		{
			if (range[k] == QFVI_RANGE_AUTO)  // AutoRange
				range[k] = QfviFindIRangeEnum (fabs(force[k]));
			if (range[k] == QFVI_RANGE_AUTO)  // Range not found
			{
				QFVI_DEBUG_ASSERT("QfviForce(): Autoranging failed");
			}
		}
	}

	for (k=0; k < cnt; k++)	{
		StiQfviBoard* testHeadBoard = QfviGetTestHeadBoard(slots[k]);
		const StiQfviShadow& shadow = testHeadBoard->GetShadow();
		QFVI_RANGES old_range = shadow.GetRange(pins[k]);
		QFVI_TRANSIENT_STATUS limMode = shadow.GetTransientLimMode(pins[k]);
		if ( (mode[k] == QFVI_MODE_CURRENT) &&
			  shadow.GetTransientEnable(pins[k]) &&
			  (old_range != range[k]) )
		{
			if (limMode == QFVI_TRANSIENT_TRIP_HIGH ||
				limMode == QFVI_TRANSIENT_TRIP_LOW  ||
				limMode == QFVI_TRANSIENT_TRIP_BOTH)
			{
				DisableTransientDetectLimits(slots[k], pins[k]);
				tdena[k] = true;
			}
		}
	}
	return status;
}

// Enable Transient Detect limits  after disabling
STISTATUS QfviEnableTD  (UINT* slots, UINT* pins, UINT cnt,
                         QFVI_CHANNEL_MODE* mode,
                         BOOL* tdena)
{
	STISTATUS status = STISTATUS_OK;
	if (!isQfviXBoard(slots[0]))
		return status;

	UINT k;
	for (k=0; k < cnt; k++)
	{
		slots[k] = ValidQfviSlot(slots[k]);
		pins[k]  = ValidQfviPin(slots[k], pins[k]);
		if ( (mode[k] == QFVI_MODE_CURRENT) && tdena[k])
			status = EnableTransientDetectLimits(slots[k], pins[k]);
	}
	return status;
}

// Write Transient Detect DAC code
//=============================================================================================
// if highlimit == true  then set high limit DAC value
// if highlimit == false then set low limit DAC value
// if highlimit == true  and value == TR_NO_FLOAT then set DAC code = TD_DAC_HIGH_DISABLE_CODE
// if highlimit == false and value == TR_NO_FLOAT then set DAC code = TD_DAC_LOW_DISABLE_CODE
//=============================================================================================
static void TransientDetectDac(UINT slot, UINT pin, double value, QFVI_RANGES range, bool highlimit)
{
	int range_i = TD_FindRangeEnumIndex(range);
	double gain = 1.0, offset = 0.0, convValue;
    STEPREG dacValue;

	if (value != TR_NO_FLOAT && range_i >= 0)
	{
		StiQfviCalibration* calibration = GetCalibration(slot);
		if (calibration)
			if (QfviGetTestHeadBoard(slot)->GetCalibrated() == CCV_PASSED)
			{
				if (highlimit)
				{
					gain   = calibration->GetTransientDetectHighGain  (pin, range);
					offset = calibration->GetTransientDetectHighOffset(pin, range);
				}
				else
				{
					gain   = calibration->GetTransientDetectLowGain  (pin, range);
					offset = calibration->GetTransientDetectLowOffset(pin, range);
				}
				value -= offset;
				value *= gain;
			}

		// invert the sign of the value for current range
		if (range_i > 0)
			value = -value;

		convValue = (value + TD_rangeList[range_i].maxValue) * (TD_rangeList[range_i].convRangeMaxValue - TD_rangeList[range_i].convRangeMinValue);
		convValue /= 2 * TD_rangeList[range_i].maxValue;
		convValue += TD_rangeList[range_i].convRangeMinValue;

		int dacIntValue = (int)((convValue - TD_DAC_MIN_VOLTAGE) * (double)0xFFFF / (TD_DAC_MAX_VOLTAGE - TD_DAC_MIN_VOLTAGE));
		if (dacIntValue > 0xFFFF)
			dacIntValue = 0xFFFF;
		if (dacIntValue < 0)
			dacIntValue = 0;
		dacValue = (STEPREG)dacIntValue + (STEPREG)0x8000; // for DAC's data twos complement coding
#if 0
		printf( "\t ################   slot %3d  pin %3d  value %10.6f  convValue %8.3f :: gain %8.3f  offset %10.6f :: dacIntValue %6d < %#08X > :: %08X\n", 
				slot, pin, value, convValue, gain, offset, dacIntValue, dacIntValue, dacValue );
#endif
	}

	else
	{
		if ((highlimit && range_i <= 0) || (!highlimit && range_i > 0))
			dacValue = TD_DAC_HIGH_DISABLE_CODE;
		else
			dacValue = TD_DAC_LOW_DISABLE_CODE;
	}

	WriteRegister (slot, QFVI_TDAC_DATA_BASE + (pin*2), dacValue);
	WaitWithSlotWrite(4, slot);									// wait after sending the code to DAC
}


// Reset all Transient Detect registers and programming DACs
static void ResetTransientDetect(UINT slot)
{
	for (int i = 0; i < QFVIX_PINS; i++)
	{
		WriteRegister (slot, QFVI_TDAC_DATA_BASE + (i*2), 3); 			// write data = 3
		WriteRegister (slot, QFVI_THR_CTRL_BASE + (i*2), 0x1700); 		// select output range bipolar 5 V for A and B DACs (reg = 1, a = 4)
		WaitWithSlotWrite(TD_DELAY_SEND, slot);										// wait after sending the code to DAC
		WriteRegister (slot, QFVI_TDAC_DATA_BASE + (i*2), 4); 			// write data = 4
		WriteRegister (slot, QFVI_THR_CTRL_BASE + (i*2), 0x1E40); 		// set: SDO ena, CLR 0 V, Clamp ena, TSD dis for A and B DACs (reg = 3, a = 1)
		WaitWithSlotWrite(TD_DELAY_SEND, slot);										// wait after sending the code to DAC
		TransientDetectDac(slot, i, TR_NO_FLOAT, QFVI_RANGE_60V, true); // write high limit DAC code - disable high limit
		WriteRegister (slot, QFVI_THR_CTRL_BASE + (i*2), 0x1200); 		// write to DAC-A input register (reg = 0, a = 0)
		WaitWithSlotWrite(TD_DELAY_SEND, slot);										// wait after sending the code to DAC
		TransientDetectDac(slot, i, TR_NO_FLOAT, QFVI_RANGE_60V, false);// write low limit DAC code - disable low limit
		WriteRegister (slot, QFVI_THR_CTRL_BASE + (i*2), 0x1280); 		// write to DAC-B input register (reg = 0, a = 2)
		WaitWithSlotWrite(TD_DELAY_SEND, slot);										// wait after sending the code to DAC
		WriteRegister (slot, QFVI_TDAC_DATA_BASE + (i*2), 5);	 		// write data = 5
		WriteRegister (slot, QFVI_THR_CTRL_BASE + (i*2), 0x1A00); 		// power up for A and B DACs (reg = 2, a = 0)
		WaitWithSlotWrite(TD_DELAY_POWER_UP, slot);									// wait after power up of DAC
		WriteRegister (slot, QFVI_THR_CTRL_BASE + (i*2), 0x2009); 		// update outputs for A and B DACs (LDAC), select check source 0 voltage
		WaitWithSlotWrite(TD_DELAY_UPDATE, slot);										// wait after update of DAC
		WriteRegister (slot, QFVI_THR_CTRL_BASE + (i*2), 0x0030); 		// reset Transient Detect alarms
	}
}

// Disable Transient Detect limits to prevent alarms (for used when changing current range)
static STISTATUS DisableTransientDetectLimits(UINT slot, UINT pin)
{
	StiQfviBoard* testHeadBoard = QfviGetTestHeadBoard(slot);

	TransientDetectDac(slot, pin, TR_NO_FLOAT, QFVI_RANGE_60V, true); 	// write high limit DAC code - disable high limit
	WriteRegister (slot, QFVI_THR_CTRL_BASE + (pin*2), 0x1200); 		// write to DAC-A input register (reg = 0, a = 0)
	WaitWithSlotWrite(TD_DELAY_SEND, slot);								// wait after sending the code to DAC
	TransientDetectDac(slot, pin, TR_NO_FLOAT, QFVI_RANGE_60V, false);	// write low limit DAC code - disable low limit
	WriteRegister (slot, QFVI_THR_CTRL_BASE + (pin*2), 0x1280); 		// write to DAC-B input register (reg = 0, a = 2)
	WaitWithSlotWrite(TD_DELAY_SEND, slot);								// wait after sending the code to DAC
	WriteRegister (slot, QFVI_THR_CTRL_BASE + (pin*2), 0x2000); 		// update outputs for A and B DACs (LDAC)
	WaitWithSlotWrite(TD_DELAY_UPDATE, slot);							// wait after update of DAC

	testHeadBoard->ShadowSetTransientDetectEnable(pin, FALSE); // save Transient Detect state in shadow memory
	return STISTATUS_OK;
}

// Enable Transient Detect limits according to parameters in shadow and current range (for used when changing current range)
static STISTATUS EnableTransientDetectLimits(UINT slot, UINT pin)
{
	STISTATUS status = STISTATUS_OK;

	StiQfviBoard* testHeadBoard = QfviGetTestHeadBoard(slot);
	if (!testHeadBoard)
		return STISTATUS_ERROR;

	const StiQfviShadow& shadow = testHeadBoard->GetShadow();
	QFVI_TRANSIENT_STATUS limMode = shadow.GetTransientLimMode (pin);
	QFVI_RANGES range = GetCurrentMeasureRange(slot, pin);
	double iRangeValue = QfviGetRangeValue (range);
	double highlimit = shadow.GetTransientHighLimit(pin);
	double lowlimit  = shadow.GetTransientLowLimit(pin);

	if (iRangeValue < fabs(highlimit))
	{
		highlimit =  iRangeValue;
		lowlimit  = -iRangeValue;
	}

	if (range < QFVI_RANGE_5A || range > QFVI_RANGE_5UA)
	{
		TraceDriver("The current measure range is unknown.");
		return STISTATUS_ERROR;
	}

	WaitWithSlotWrite(1000, slot); // wait 0.5 ms
	// write Transient Detect high and low limits DACs in hardware
	if (limMode == QFVI_TRANSIENT_TRIP_HIGH || limMode == QFVI_TRANSIENT_TRIP_BOTH)
	{
		TransientDetectDac(slot, pin, highlimit, range, true);  	// write high limit DAC code
		WriteRegister (slot, QFVI_THR_CTRL_BASE + (pin*2), 0x1280); // write to DAC-B input register (reg = 0, a = 2)
	}
	WaitWithSlotWrite(TD_DELAY_SEND, slot);							// wait after sending the code to DAC
	if (limMode == QFVI_TRANSIENT_TRIP_LOW || limMode == QFVI_TRANSIENT_TRIP_BOTH)
	{
		TransientDetectDac(slot, pin, lowlimit, range, false);  	// write low limit DAC code
		WriteRegister (slot, QFVI_THR_CTRL_BASE + (pin*2), 0x1200); // write to DAC-A input register (reg = 0, a = 0)
	}
	WaitWithSlotWrite(TD_DELAY_SEND, slot);							// wait after sending the code to DAC
	WriteRegister (slot, QFVI_THR_CTRL_BASE + (pin*2), 0x2000); 	// update outputs for A and B DACs (LDAC)

	testHeadBoard->ShadowSetTransientDetectEnable(pin, TRUE);		// save Transient Detect state in shadow memory
	return status;
}

// Set Transient Detect and enable
//=================================
STISTATUS QfviSetTransientDetect (UINT slot, UINT pin, QFVI_CHANNEL_MODE VImode, QFVI_TRANSIENT_STATUS limMode,
								  double highlimit, double lowlimit, int channels, UINT mask)
{
	// check boundaries
	double max_value = (VImode == QFVI_MODE_VOLTAGE) ? QFVI_MAX_VOLTAGE + 5 : QFVI_MAX_CURRENT * 1.1; // +10%

#if 0
	printf ( "\t ########## QfviSetTransientDetect :: slot %3d  chan %3d  : VIMode %3d  LimMode %3d :: high %10.6f  low %10.6f :: maxVal %10.6f\n",
						slot, pin, VImode, limMode, highlimit, lowlimit, max_value );
#endif

	if (fabs(highlimit) > max_value || fabs(lowlimit) > max_value || (highlimit <= lowlimit && limMode == QFVI_TRANSIENT_TRIP_BOTH))
		return STISTATUS_ERROR;

	StiQfviBoard* testHeadBoard = QfviGetTestHeadBoard (slot);
    if (!testHeadBoard)
		return STISTATUS_ERROR;

	QFVI_RANGES range, master_range;
	STEPREG control;

	// for all interconnection pins
	for (int chan = pin; mask; mask >>= 1, chan++)
	{
		if (mask & 1)
		{
			control = 0xA; 												// assume voltage check select code
			range 	= QFVI_RANGE_60V;
			if (VImode == QFVI_MODE_CURRENT)
			{
				control = 0xC; // current check select code				//	not voltage after all
				range = GetCurrentMeasureRange (slot, chan);
				if (range < QFVI_RANGE_5A || range > QFVI_RANGE_5UA)
				{
					range = QFVI_RANGE_5A;								//	better than no range
				}
			}

			// check the range
			if (chan == pin)
				master_range = range;
			else
				if (range != master_range)
				{
					TraceDriver ("The current measure range of slave pin don't correspond with master pin.");
					return STISTATUS_ERROR;
				}

#if 0
	printf ( "\t            QfviSetTransientDetect :: slot %3d  chan %3d  : VIMode %3d  LimMode %3d :: high %10.6f  low %10.6f :: maxVal %10.6f  :: range %3d  control %#04X\n",
						slot, pin, VImode, limMode, highlimit, lowlimit, max_value, range, control );
#endif

			//---------------------------------------------------------------------
			// Set Transient Detect in hardware
			//---------------------------------------------------------------------

			WriteRegister (slot, QFVI_THR_CTRL_BASE + (chan*2), control); // select check source
			WaitWithSlotWrite(500, slot); // wait 0.5 ms

			if (limMode == QFVI_TRANSIENT_TRIP_HIGH || limMode == QFVI_TRANSIENT_TRIP_BOTH)
				TransientDetectDac(slot, chan, highlimit, range, true);	// write high limit DAC code
			else
				TransientDetectDac(slot, chan, TR_NO_FLOAT, range, true); // write high limit DAC code - disable high limit
			if (VImode == QFVI_MODE_VOLTAGE)
				WriteRegister (slot, QFVI_THR_CTRL_BASE + (chan*2), 0x1200); // write to DAC-A input register (reg = 0, a = 0)
			else
				WriteRegister (slot, QFVI_THR_CTRL_BASE + (chan*2), 0x1280); // write to DAC-B input register (reg = 0, a = 2)
			WaitWithSlotWrite(TD_DELAY_SEND, slot);									// wait after sending the code to DAC

			if (limMode == QFVI_TRANSIENT_TRIP_LOW || limMode == QFVI_TRANSIENT_TRIP_BOTH)
				TransientDetectDac(slot, chan, lowlimit, range, false); // write low limit DAC code
			else
				TransientDetectDac(slot, chan, TR_NO_FLOAT, range, false); // write low limit DAC code - disable low limit
			if (VImode == QFVI_MODE_VOLTAGE)
				WriteRegister (slot, QFVI_THR_CTRL_BASE + (chan*2), 0x1280); // write to DAC-B input register (reg = 0, a = 2)
			else
				WriteRegister (slot, QFVI_THR_CTRL_BASE + (chan*2), 0x1200); // write to DAC-A input register (reg = 0, a = 0)
			WaitWithSlotWrite(TD_DELAY_SEND, slot);									// wait after sending the code to DAC

			WriteRegister (slot, QFVI_THR_CTRL_BASE + (chan*2), 0x2000); // update outputs for A and B DACs (LDAC)
			WaitWithSlotWrite(TD_DELAY_UPDATE, slot);									// wait after update of DAC

			WriteRegister (slot, QFVI_THR_CTRL_BASE + (chan*2), 0x0030); // reset Transient Detect alarms
			WaitWithSlotWrite(TD_DELAY_UPDATE, slot);									// wait after update of DAC

			testHeadBoard->ShadowSetTransientDetect (chan, VImode, limMode, highlimit, lowlimit, TRUE); // save parameters in shadow memory
			testHeadBoard->ShadowTransientDetectAlarms (chan,QFVI_TRANSIENT_ALARM_NONE); // reset Transient Detect alarms in shadow memory
		}
	}

	return STISTATUS_OK;
}


// Disable Transient Detect
//==========================
STISTATUS QfviDisableTransientDetect (UINT slot, UINT pin, int channels, UINT mask)
{
	StiQfviBoard* testHeadBoard = QfviGetTestHeadBoard (slot);
    if (!testHeadBoard)
		return STISTATUS_ERROR;

	// for all interconnection pins
	for (int chan = pin; mask; mask >>= 1, chan++)
	{
		if (mask & 1)
		{
			//---------------------------------------------------------------------
			// Disable Transient Detect in hardware
			//---------------------------------------------------------------------
			TransientDetectDac(slot, chan, TR_NO_FLOAT, QFVI_RANGE_60V, true); 	// write high limit DAC code - disable high limit
			WriteRegister (slot, QFVI_THR_CTRL_BASE + (chan*2), 0x1200); 		// write to DAC-A input register (reg = 0, a = 0)
			WaitWithSlotWrite(TD_DELAY_SEND, slot);											// wait after sending the code to DAC
			TransientDetectDac(slot, chan, TR_NO_FLOAT, QFVI_RANGE_60V, false);	// write low limit DAC code - disable low limit
			WriteRegister (slot, QFVI_THR_CTRL_BASE + (chan*2), 0x1280); 		// write to DAC-B input register (reg = 0, a = 2)
			WaitWithSlotWrite(TD_DELAY_SEND, slot);											// wait after sending the code to DAC
			WriteRegister (slot, QFVI_THR_CTRL_BASE + (chan*2), 0x2009); 		// update outputs for A and B DACs (LDAC), select check source 0 voltage
			WaitWithSlotWrite(TD_DELAY_UPDATE, slot);											// wait after update of DAC
			WriteRegister (slot, QFVI_THR_CTRL_BASE + (chan*2), 0x0030); 		// reset Transient Detect alarms

			testHeadBoard->ShadowSetTransientDetectEnable (chan, FALSE);			// save Transient Detect state in shadow memory
			testHeadBoard->ShadowTransientDetectAlarms (chan,QFVI_TRANSIENT_ALARM_NONE); // reset Transient Detect alarms in shadow memory
		}
	}

	return STISTATUS_OK;
}

// End of Transient Detect section
