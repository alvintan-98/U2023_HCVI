/*
 * Copyright (c) 2000-2002 StepTech Inc.
 * All Rights Reserved
 */

//---------------------------------------------------------------------------
// Qfvi api level for StepTech OEM system.
// 
// This modules essential function is to lookup and translate PinMap
// entries into a multisite list of slot/pin combinations.
//
// PinMaps are specified by name (const char *).
// A straight pass through call is also provided.
//---------------------------------------------------------------------------

#include "../IDriversRes.h"
#include "Qfvi.h"
#include "QfviIDriver.h"
#include "../Sequencer.h" // for IsSeqRecording()
#include <math.h>               // for fabs()
#include <sstream>

//static const int QFVI_MAX_INTERCONNECTED_CHANNELS = 4;
static const int QFVI_MAX_INTERCONNECTED_CHANNELS = 8;

static const int INTERCONNECTED_CHANNELS = 128 * QFVI_MAX_INTERCONNECTED_CHANNELS;

 UINT slots[INTERCONNECTED_CHANNELS];
 UINT pins [INTERCONNECTED_CHANNELS];

int StiQfvi::TranslateSlot (UINT slot)
{
    if (! QfviGetTestHeadBoard (slot))
    {
#ifndef WIN32
		char message[512];
        sprintf (message, LoadIDriverString (IDS_DRIVER_TRACE21), slot, "QFVI, FPVIx or FPVI");
        TraceDriver (message);
#endif
        slot = INVALIDSLOT;
    }
    return slot;
}

int StiQfvi::TranslatePin (int slot, int pin)
{
    if (TranslateSlot(slot) == INVALIDSLOT)
        return INVALIDPIN;
    
    if (pin < 1 || pin > QfviChannelCount(slot))
    {
#ifndef WIN32
        char message[512];
        sprintf (message, LoadIDriverString (IDS_OVIDRIVER_TRACE5), pin);
        TraceDriver (message);
#endif
        return INVALIDPIN;
    }
    return pin-1;
}

double StiQfvi::GetRangeFromEnum(QFVI_RANGES in)
{
	return QfviGetRangeValue(in);
}
// ========================================================================= 
// Utilities
STISTATUS StiQfvi::FPGARev (UINT slot, UINT FPGA, char *name, int *rev)
{

	*name = '\0';
	*rev = -1;
	if (FPGA==0)
		return StiIDriver::FPGARev(slot, FPGA, name, rev);
	
	if (FPGA < 5)
	{
		sprintf(name, "CPLD Chan %d", FPGA);	
	    	return StiQfvi::CPLDRev (slot, FPGA, *rev);
	}
	return STISTATUS_ERROR;
}

STISTATUS StiQfvi::CPLDRev (UINT slot, UINT pin, int& rev)
{
	slot = TranslateSlot(slot);
	pin = TranslatePin(slot,pin);

	if (slot==INVALIDSLOT || pin==INVALIDPIN)
		return STISTATUS_ERROR;
		
	STEPREG reg;
	QfviReadChannelRegister(slot, QFVI_REV_BASE + (pin*0x10), &reg);
	rev = reg;
	return STISTATUS_OK;
}

double    StiQfvi::RangeMaximum (QFVI_RANGES in) 
{
	return QfviGetRangeValue(in);
}

QFVI_RANGES StiQfvi::GetCurrentRange (UINT slot, UINT pin, double in) 
{
    return ::QfviFindIRangeEnum(in);
}

QFVI_RANGES StiQfvi::GetVoltageRange (UINT slot, UINT pin, double in) 
{
   return ::QfviFindVRangeEnum(in);
}

QFVI_RANGES StiQfvi::GetMeasureVoltageRange (UINT slot, UINT pin, double in) 
{
	return ::QfviFindMVRangeEnum(in);
}

// Required base class overrides.

STISTATUS StiQfvi::BoardInit (UINT slot)
{
	slot = TranslateSlot(slot);
	if (slot==INVALIDSLOT)
		return STISTATUS_ERROR;


    STISTATUS status = QfviBoardInit(slot);
    UINT qfviPins = QfviChannelCount(slot);
	for (int i = 0; i < qfviPins; i++)
		UpdateGDTInterconnectShadowP0(slot, i);
    return status;
}

BOOL StiQfvi::SyncShadow (UINT slot)
{

	BOOL done = FALSE;
    if (! IsSeqRecording() && ! IsSeqRunning()) 
	{
        double boardTemperature;
		if (!IsEmulating())
			boardTemperature = ReadTemperature(slot, 1, 1);
		else
			boardTemperature = 0.0;

	    UINT qfviPins = QfviChannelCount(slot);
		for (int i = 1 ; i <= qfviPins ; i++)
		{
			QfviChannelState& hardwareState = ModChannelHsStateP0(slot, TranslatePin(slot, i));
			//ClearClampAlarms(slot, i);
			//ClearGateAlarms(slot, i);

			ClampAlarms(slot, i);
			GateAlarms(slot, i);
			UpdateGDTInterconnectShadowP0(slot, TranslatePin(slot, i));
			hardwareState.m_boardTemperature = boardTemperature;
			if (!IsEmulating())
				hardwareState.m_fifoCount = ReadSampleCount(slot, i);
		}
		QfviSyncShadow (slot);
		done = TRUE;
	}
    return done;
}
BOOL StiQfvi::IsQfvi (UINT slot)
{
    if (slot < OEM_TOTAL_SLOTS)
        if (QfviGetTestHeadBoard(slot))
            return TRUE; 
    return FALSE;
}

BOOL StiQfvi::IsThis (UINT slot)
{
    return IsQfvi(slot);
}

StiQfviBoard* StiQfvi::GetBoard (UINT slot)
{
    return QfviGetTestHeadBoard (slot);
}
double    StiQfvi::ReadDutyCycleCredit       	(UINT slot, UINT pin)
{
	slot = TranslateSlot(slot);
	pin = TranslatePin(slot,pin);

	if (slot==INVALIDSLOT || pin==INVALIDPIN)
		return 0.0;

	double result = 1.0;
    double r;

	const char* connection = GetInterconnectModeP0(slot,pin);
#if 0
//	int channels = GetNumberOfInterconnectChannels(connection);
//	int firstChannel = pin - GetInterconnectChannelNumberP0(slot, pin);
//
//	if (firstChannel != pin)
#endif
    if (pin != GetMasterChannelP0(slot, pin))
	{
		TraceDriver ("Qfvi: ReadDutyCycleCredit : Supplied channel is not a master channel for a ganged configuration");
		return 0.0;
	}

#if 0
//	for (int i=0;i<channels;i++)
//	{
//		r = QfviReadDutyCycleCredit(slot, firs tChannel + i);
//		result = (result < r)?result:r;
//	}
#endif

    UINT mask = (GetInterconnectChannelMaskP0(connection, pin) >> pin);
	for (int chan = pin; mask; mask >>= 1, chan++)
	{
		if (mask & 1)
		{
			r = QfviReadDutyCycleCredit(slot, chan);
			result = (result < r)?result:r;
		}
	}

	return result;
}

QFVI_CLAMP_ALARM_STATE StiQfvi::ClampAlarms  (UINT slot, UINT pin)
{
	slot = TranslateSlot(slot);
	pin = TranslatePin(slot,pin);

	if (slot==INVALIDSLOT || pin==INVALIDPIN)
		return QFVI_CLAMP_ALARM_NONE;

	QFVI_CLAMP_ALARM_STATE state = QFVI_CLAMP_ALARM_NONE;
	QFVI_CLAMP_ALARM_STATE chanState;

	const char* connection = GetInterconnectModeP0(slot,pin);
#if 0
//	int channels = GetNumberOfInterconnectChannels(connection);
//	int firstChannel = pin - GetInterconnectChannelNumberP0(slot, pin);
//
//	if (firstChannel != pin)
#endif
    if (pin != GetMasterChannelP0(slot, pin))
	{
		TraceDriver ("Qfvi: ClampAlarms : Supplied channel is not a master channel for a ganged configuration");
		return QFVI_CLAMP_ALARM_NONE;
	}

#if 0
//	for (int i=0;i<channels;i++) {
//		chanState = QfviClampAlarms(slot, firstChannel + i);
//		if (state == QFVI_CLAMP_ALARM_NONE)
//			state = chanState;
//		else if ((state == QFVI_ALARM_POSITIVE && chanState == QFVI_ALARM_NEGATIVE) ||
//				 (chanState == QFVI_ALARM_POSITIVE && state == QFVI_ALARM_NEGATIVE) ||
//				 (chanState == QFVI_CLAMP_ALARM_BOTH))
//			state = QFVI_CLAMP_ALARM_BOTH;
//	}
#endif

    UINT mask = (GetInterconnectChannelMaskP0(connection, pin) >> pin);
	for (int chan = pin; mask; mask >>= 1, chan++)
	{
		if (mask & 1)
		{
			chanState = QfviClampAlarms(slot, chan);
			if (state == QFVI_CLAMP_ALARM_NONE)
				state = chanState;
			else if ((state == QFVI_ALARM_POSITIVE && chanState == QFVI_ALARM_NEGATIVE) ||
					 (chanState == QFVI_ALARM_POSITIVE && state == QFVI_ALARM_NEGATIVE) ||
					 (chanState == QFVI_CLAMP_ALARM_BOTH))
				state = QFVI_CLAMP_ALARM_BOTH;
		}
	}
	return state;
}

STISTATUS StiQfvi::ClearClampAlarms          (UINT slot, UINT pin)
{
	slot = TranslateSlot(slot);
	pin = TranslatePin(slot,pin);
	
	if (slot==INVALIDSLOT || pin==INVALIDPIN)
		return STISTATUS_ERROR;
	
	STISTATUS status = STISTATUS_OK;

	const char* connection = GetInterconnectModeP0(slot,pin);
#if 0
//	int channels = GetNumberOfInterconnectChannels(connection);
//	int firstChannel = pin - GetInterconnectChannelNumberP0(slot, pin);
//
//	if (firstChannel != pin)
#endif
    if (pin != GetMasterChannelP0(slot, pin))
	{
		TraceDriver ("Qfvi: ClearClampAlarms : Supplied channel is not a master channel for a ganged configuration");
		return STISTATUS_ERROR;
	}

#if 0
//	for (int i=0;i<channels;i++)
//	{
//		STISTATUS t = QfviClearClampAlarms(slot, firstChannel + i);
//		status=max(status, t);
//	}
#endif

    UINT mask = (GetInterconnectChannelMaskP0(connection, pin) >> pin);
	for (int chan = pin; mask; mask >>= 1, chan++)
	{
		if (mask & 1)
		{
			STISTATUS t = QfviClearClampAlarms(slot, chan);
			status=max(status, t);
		}
	}
	return status;
}

QFVI_GATE_ALARM_STATE StiQfvi::GateAlarms  (UINT slot, UINT pin)
{
	slot = TranslateSlot(slot);
	pin = TranslatePin(slot,pin);

	if (slot==INVALIDSLOT || pin==INVALIDPIN)
		return QFVI_GATE_ALARM_NONE;

	QFVI_GATE_ALARM_STATE state = QFVI_GATE_ALARM_NONE;
	QFVI_GATE_ALARM_STATE chanState;

	const char* connection = GetInterconnectModeP0(slot,pin);
#if 0
//	int channels = GetNumberOfInterconnectChannels(connection);
//	int firstChannel = pin - GetInterconnectChannelNumberP0(slot, pin);
//
//	if (firstChannel != pin)
#endif
    if (pin != GetMasterChannelP0(slot, pin))
	{
		TraceDriver ("Qfvi: GateAlarms : Supplied channel is not a master channel for a ganged configuration");
		return QFVI_GATE_ALARM_NONE;
	}

#if 0
//	for (int i=0;i<channels;i++) {
//		chanState = QfviGateAlarms(slot, firstChannel + i);
//		if (state == QFVI_GATE_ALARM_NONE)
//			state = chanState;
//		else if ((state == QFVI_ALARM_GATE && chanState == QFVI_ALARM_DUTY) ||
//				 (chanState == QFVI_ALARM_GATE && state == QFVI_ALARM_DUTY) ||
//				 (chanState == QFVI_GATE_ALARM_BOTH))
//			state = QFVI_GATE_ALARM_BOTH;
//	}
#endif

    UINT mask = (GetInterconnectChannelMaskP0(connection, pin) >> pin);
	for (int chan = pin; mask; mask >>= 1, chan++)
	{
		if (mask & 1)
		{
			chanState = QfviGateAlarms(slot, chan);
			if (state == QFVI_GATE_ALARM_NONE)
				state = chanState;
			else if ((state == QFVI_ALARM_GATE && chanState == QFVI_ALARM_DUTY) ||
					 (chanState == QFVI_ALARM_GATE && state == QFVI_ALARM_DUTY) ||
					 (chanState == QFVI_GATE_ALARM_BOTH))
				state = QFVI_GATE_ALARM_BOTH;
		}
	}
	return state;
}

STISTATUS StiQfvi::ClearGateAlarms          (UINT slot, UINT pin)
{
	slot = TranslateSlot(slot);
	pin = TranslatePin(slot,pin);

	if (slot==INVALIDSLOT || pin==INVALIDPIN)
		return STISTATUS_ERROR;
	
	STISTATUS status = STISTATUS_OK;

	const char* connection = GetInterconnectModeP0(slot,pin);
#if 0
//	int channels = GetNumberOfInterconnectChannels(connection);
//	int firstChannel = pin - GetInterconnectChannelNumberP0(slot, pin);
//
//	if (firstChannel != pin)
#endif
    if (pin != GetMasterChannelP0(slot, pin))
	{
		TraceDriver ("Qfvi: ClearGateAlarms : Supplied channel is not a master channel for a ganged configuration");
		return STISTATUS_ERROR;
	}

#if 0
//	for (int i=0;i<channels;i++)
//	{
//		STISTATUS t = QfviClearGateAlarms(slot, firstChannel + i);
//		status=max(status, t);
//	}
#endif

    UINT mask = (GetInterconnectChannelMaskP0(connection, pin) >> pin);
	for (int chan = pin; mask; mask >>= 1, chan++)
	{
		if (mask & 1)
		{
			STISTATUS t = QfviClearGateAlarms(slot, chan);
			status=max(status, t);
		}
	}
	return status;
}

// Read Transient Detect alarm flags from instrument
QFVI_TRANSIENT_ALARM_STATE StiQfvi::TransientDetectAlarms (UINT slot, UINT pin)
{
	slot = TranslateSlot(slot);
	pin = TranslatePin(slot,pin);

	// check slot, pin and QFVI type (must be QFVIx)
	if (slot == INVALIDSLOT || pin == INVALIDPIN || QfviChannelCount(slot) != QFVIX_PINS)
		return QFVI_TRANSIENT_ALARM_NONE;

	QFVI_TRANSIENT_ALARM_STATE state = QFVI_TRANSIENT_ALARM_NONE;
	QFVI_TRANSIENT_ALARM_STATE chanState;
	const char* connection = GetInterconnectModeP0(slot,pin);

	if (pin != GetMasterChannelP0(slot, pin))
	{
		TraceDriver ("Qfvi: TransientDetectAlarms : Supplied channel is not a master channel for a ganged configuration");
		return QFVI_TRANSIENT_ALARM_NONE;
	}

    UINT mask = (GetTDInterconnectChannelMaskP0(connection, slot, pin) >> pin);
	for (int chan = pin; mask; mask >>= 1, chan++)
	{
		if (mask & 1)
		{
			chanState = QfviTransientDetectAlarms(slot, chan);
			if (state == QFVI_TRANSIENT_ALARM_NONE)
				state = chanState;
			else if ((state == QFVI_ALARM_TRANSIENT_HIGHLIMIT && chanState == QFVI_ALARM_TRANSIENT_LOWLIMIT) ||
					(chanState == QFVI_ALARM_TRANSIENT_HIGHLIMIT && state == QFVI_ALARM_TRANSIENT_LOWLIMIT) ||
					(chanState == QFVI_TRANSIENT_ALARM_BOTH))
				state = QFVI_TRANSIENT_ALARM_BOTH;
		}
	}

	return state;
}

// Clear Transient Detect alarm flags in instrument by mask
STISTATUS StiQfvi::ClearTransientDetectAlarms (UINT slot, UINT pin, QFVI_TRANSIENT_ALARM_STATE mask)
{
	slot = TranslateSlot(slot);
	pin = TranslatePin(slot,pin);

	// check slot, pin and QFVI type (must be QFVIx)
	if (slot == INVALIDSLOT || pin == INVALIDPIN || QfviChannelCount(slot) != QFVIX_PINS)
		return STISTATUS_ERROR;

	STISTATUS status = STISTATUS_OK;
	const char* connection = GetInterconnectModeP0(slot,pin);

	if (pin != GetMasterChannelP0(slot, pin))
	{
		TraceDriver ("Qfvi: ClearTransientDetectAlarms : Supplied channel is not a master channel for a ganged configuration");
		return STISTATUS_ERROR;
	}

    UINT pmask = (GetInterconnectChannelMaskP0(connection, pin) >> pin);
	for (int chan = pin; pmask; pmask >>= 1, chan++)
	{
		if (pmask & 1)
		{
			STISTATUS t = QfviClearTransientDetectAlarms(slot, chan, mask);
			status = max(status, t);
		}
	}
	return status;
}

STISTATUS StiQfvi::Connect (UINT slot, UINT pin, QFVI_CONNECTION_MODE mode, QFVI_SWITCH_MODE gate)
{
	slot = TranslateSlot(slot);
	pin = TranslatePin(slot,pin);
	
	if (slot==INVALIDSLOT || pin==INVALIDPIN)
		return STISTATUS_ERROR;
	
	STISTATUS status = STISTATUS_OK;

	UINT *slots = (UINT*) malloc (sizeof(UINT) * QFVI_MAX_INTERCONNECTED_CHANNELS);
	UINT *pins = (UINT*) malloc (sizeof(UINT)  * QFVI_MAX_INTERCONNECTED_CHANNELS);

	const char* connection = GetInterconnectModeP0(slot,pin);
	int channels = GetNumberOfInterconnectChannels(connection);
#if 0
//	int firstChannel = pin - GetInterconnectChannelNumberP0(slot, pin);
//
//	if (firstChannel != pin)
#endif
    if (pin != GetMasterChannelP0(slot, pin))
	{
		TraceDriver ("Qfvi: Connect : Supplied channel is not a master channel for a ganged configuration");
		if (slots) free(slots);
		if (pins)  free(pins);
		return STISTATUS_ERROR;
	}

#if 0
//	for (int i=0;i<channels;i++)
//	{
//		slots[i] = slot;
//		pins[i] = firstChannel + i;
//
//	}

#endif
    UINT mask = (GetInterconnectChannelMaskP0(connection, pin) >> pin);
    int i=0;
	for (int chan = pin; mask; mask >>= 1, i++, chan++)
	{
		if (mask & 1)
		{
			slots[i] = slot;
			pins[i] = chan;
		}
	}

	status = QfviConnectM(slots, pins, channels, mode, gate);
	free(slots);
	free(pins);
	return status;
}


STISTATUS StiQfvi::ConnectM (const unsigned short * chan, const unsigned short cnt, QFVI_CONNECTION_MODE mode, QFVI_SWITCH_MODE gate, const unsigned short * slot)
{
	STISTATUS sts = STISTATUS_OK;

//	#define	SHOW_TIME
#ifdef	SHOW_TIME
    double settlingTime = 0;
	struct timeval startTime;
	struct timeval elapsedTime[ 20 ];
	int	idx = 0;
	gettimeofday( &startTime, NULL );
#endif

	int extraChannels = 0;
	// We'll allocate QFVI_MAX_INTERCONNECTED_CHANNELS times more memory for slots and pins structures
	// Given that cnt will usually be in the range of 10 this will not be a problem
	// but will prevent the need to reallocate structures in the case of working in interconnected mode

	int i;

	for (i=0;i<cnt;i++)
	{
		if (slot == NULL)
		{
		  slots[i]=TranslateSlot(GetSlotFromPin(chan[i],TH_SLOT_QFVI));
		  pins[i]=TranslatePin(slots[i],GetChanFromPin(chan[i],TH_SLOT_QFVI));
		  if (slots[i]==INVALIDSLOT || pins[i]==INVALIDPIN)
			{
				return STISTATUS_ERROR;
			}
		}
		else
		{
		  slots[i] = slot[i];
		  pins[i]  = chan[i]-1;
		}

#if 0
//		if (slots[i]==INVALIDSLOT || pins[i]==INVALIDPIN)
//		{
//			free(slots);
//			free(pins);
//			return STISTATUS_ERROR;
//		}
#endif


		const char* connection = GetInterconnectModeP0(slots[i],pins[i]);
		int channels = GetNumberOfInterconnectChannels(connection);
		if (channels >1)
		{
#if 0
//			int firstChannel = pins[i] - GetInterconnectChannelNumberP0(slots[i], pins[i]);
//
//			if (firstChannel != pins[i])
#endif
		    if (pins[i] != GetMasterChannelP0(slots[i], pins[i]))
			{
				TraceDriver ("Qfvi: ConnectM : Supplied channel is not a master channel for a ganged configuration");
				return STISTATUS_ERROR;
			}

#if 0
//			for (int j=0;j<channels;j++)
//				if (firstChannel + j != pins[i])
//				{
//					slots[cnt+extraChannels]=slots[i];
//					pins[cnt+extraChannels]=firstChannel+j;
//					extraChannels++;
//				}
#endif

		    UINT mask = (GetInterconnectChannelMaskP0(connection, pins[i]) >> (pins[i] + 1));
			for (int chan = (pins[i] + 1); mask; mask >>= 1, chan++)
			{
				if (mask & 1)
				{
					slots[cnt+extraChannels]=slots[i];
					pins[cnt+extraChannels]=chan;
					extraChannels++;
				}
			}

		}
	}
#ifdef	SHOW_TIME
	gettimeofday( &elapsedTime[ idx++ ], NULL );
#endif
	sts = QfviConnectM (slots, pins, cnt+extraChannels, mode, gate);

#ifdef	SHOW_TIME
	gettimeofday( &elapsedTime[ idx++ ], NULL );
	printf( " StiQfvi::ConnectM " );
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

	return sts;
}

STISTATUS StiQfvi::ConnectModulation         (UINT slot, UINT pin)
{
	slot = TranslateSlot(slot);
	pin = TranslatePin(slot,pin);

	if (slot==INVALIDSLOT || pin==INVALIDPIN)
		return STISTATUS_ERROR;

	STISTATUS status = STISTATUS_OK;

	const char* connection = GetInterconnectModeP0(slot,pin);
//	int channels = GetNumberOfInterconnectChannels(connection);
//	int firstChannel = pin - GetInterconnectChannelNumberP0(slot, pin);
//
//	if (firstChannel != pin)
    if (pin != GetMasterChannelP0(slot, pin))
	{
		TraceDriver ("Qfvi: ConnectModulation : Supplied channel is not a master channel for a ganged configuration");
		return STISTATUS_ERROR;
	}

//	for (int i=0;i<channels;i++)
//	{
//		STISTATUS t = QfviConnectModulation(slot,firstChannel+i);
//		status=max(status, t);
//	}

    UINT mask = (GetInterconnectChannelMaskP0(connection, pin) >> pin);
	for (int chan = pin; mask; mask >>= 1, chan++)
	{
		if (mask & 1)
		{
			STISTATUS t = QfviConnectModulation(slot, chan);
			status=max(status, t);
		}
	}

	return status;
}

STISTATUS StiQfvi::Disconnect                (UINT slot, UINT pin)
{
	return Connect(slot,pin,QFVI_DISCONNECTED);
}

STISTATUS StiQfvi::DisconnectModulation      (UINT slot, UINT pin)
{
	slot = TranslateSlot(slot);
	pin = TranslatePin(slot,pin);

	if (slot==INVALIDSLOT || pin==INVALIDPIN)
		return STISTATUS_ERROR;

	STISTATUS status = STISTATUS_OK;

	const char* connection = GetInterconnectModeP0(slot,pin);
//	int channels = GetNumberOfInterconnectChannels(connection);
//	int firstChannel = pin - GetInterconnectChannelNumberP0(slot, pin);
//
//	if (firstChannel != pin)
    if (pin != GetMasterChannelP0(slot, pin))
	{
		TraceDriver ("Qfvi: DisconnectModulation : Supplied channel is not a master channel for a ganged configuration");
		return STISTATUS_ERROR;
	}

//	for (int i=0;i<channels;i++)
//	{
//		STISTATUS t = QfviDisconnectModulation(slot,firstChannel+i);
//		status=max(status, t);
//	}

    UINT mask = (GetInterconnectChannelMaskP0(connection, pin) >> pin);
	for (int chan = pin; mask; mask >>= 1, chan++)
	{
		if (mask & 1)
		{
			STISTATUS t = QfviDisconnectModulation(slot, chan);
			status=max(status, t);
		}
	}

	return status;
}


STISTATUS StiQfvi::GateOff                   (UINT slot, UINT pin, QFVI_GATEOFF_MODE mode)
{
	slot = TranslateSlot(slot);
	pin = TranslatePin(slot,pin);

	if (slot==INVALIDSLOT || pin==INVALIDPIN)
		return STISTATUS_ERROR;

	STISTATUS status = STISTATUS_OK;

	const char* connection = GetInterconnectModeP0(slot,pin);
//	int channels = GetNumberOfInterconnectChannels(connection);
//	int firstChannel = pin - GetInterconnectChannelNumberP0(slot, pin);
//
//
//	if (firstChannel != pin)
    if (pin != GetMasterChannelP0(slot, pin))
	{
		TraceDriver ("Qfvi: GateOff : Supplied channel is not a master channel for a ganged configuration");
		return STISTATUS_ERROR;
	}

//	for (int i=0;i<channels;i++)
//	{
//		STISTATUS t = QfviGateOff(slot, firstChannel+i, mode);
//		status=max(status, t);
//		UpdateGDTInterconnectShadowP0(slot, firstChannel+i);
//	}

    UINT mask = (GetInterconnectChannelMaskP0(connection, pin) >> pin);
	for (int chan = pin; mask; mask >>= 1, chan++)
	{
		if (mask & 1)
		{
			STISTATUS t = QfviGateOff(slot, chan, mode);
			status=max(status, t);
			UpdateGDTInterconnectShadowP0(slot, chan);
		}
	}

	return status;
}

STISTATUS StiQfvi::GateOn                    (UINT slot, UINT pin)
{
	slot = TranslateSlot(slot);
	pin = TranslatePin(slot,pin);

	if (slot==INVALIDSLOT || pin==INVALIDPIN)
		return STISTATUS_ERROR;

	STISTATUS status = STISTATUS_OK;

	const char* connection = GetInterconnectModeP0(slot,pin);
//	int channels = GetNumberOfInterconnectChannels(connection);
//	int firstChannel = pin - GetInterconnectChannelNumberP0(slot, pin);
//
//	if (firstChannel != pin)
    if (pin != GetMasterChannelP0(slot, pin))
	{
		TraceDriver ("Qfvi: GateOn : Supplied channel is not a master channel for a ganged configuration");
		return STISTATUS_ERROR;
	}

//	for (int i=0;i<channels;i++)
//	{
//		STISTATUS t = QfviGateOn(slot, firstChannel+i);
//		status=max(status, t);
//		UpdateGDTInterconnectShadowP0(slot, firstChannel+i);
//	}

    UINT mask = (GetInterconnectChannelMaskP0(connection, pin) >> pin);
	for (int chan = pin; mask; mask >>= 1, chan++)
	{
		if (mask & 1)
		{
			STISTATUS t = QfviGateOn(slot, chan);
			status=max(status, t);
			UpdateGDTInterconnectShadowP0(slot, chan);
		}
	}

	return status;
}

BOOL      StiQfvi::IsGatedOff                (UINT slot, UINT pin)
{
	slot = TranslateSlot(slot);
	pin = TranslatePin(slot,pin);

	return QfviIsGatedOff(slot, pin);
}

BOOL      StiQfvi::IsGatedOn                 (UINT slot, UINT pin)
{
	slot = TranslateSlot(slot);
	pin = TranslatePin(slot,pin);

	return QfviIsGatedOn(slot, pin);
}


STISTATUS StiQfvi::SetMeasure                (UINT slot, UINT pin, QFVI_CHANNEL_MODE measureMode, float measureRange, BOOL measFilter)
{

	slot = TranslateSlot(slot);
	pin = TranslatePin(slot,pin);

	if (slot==INVALIDSLOT || pin==INVALIDPIN)
		return STISTATUS_ERROR;

	STISTATUS status = STISTATUS_OK;

	const char* connection = GetInterconnectModeP0(slot,pin);
	int channels = GetNumberOfInterconnectChannels(connection);

//	if (firstChannel != pin)
    if (pin != GetMasterChannelP0(slot, pin))
	{
		TraceDriver ("Qfvi: SetMeasure : Supplied channel is not a master channel for a ganged configuration");
		return STISTATUS_ERROR;
	}

    UINT mask = (GetInterconnectChannelMaskP0(connection, pin) >> pin);
    if (measureMode == QFVI_MODE_VOLTAGE) 
	{
		QFVI_RANGES range;
		double measureMultiplier = 0;
		int i=0;
		int chan = pin;
		UINT mask1 = mask;
		for (int chan = pin; mask1; mask1 >>= 1, i++, chan++)
		{
			if (mask1 & 1)
			{
				measureMultiplier += GetChannelMeasureMultiplierP0(chan, connection, measureMode, i % channels);
			}
		}
//		for (i=0;i<channels;i++)
//			measureMultiplier += GetChannelMeasureMultiplierP0(pin, connection, measureMode, i);
		
		for (mask1=mask, chan=pin, i=0; mask1; mask1 >>= 1, i++, chan++)
		{
			if (mask1 & 1)
			{
				double multiplier = GetChannelMeasureMultiplierP0(chan, connection, measureMode, i % channels);
				if (multiplier!=0)
				{
					// pin is no longer 0-based!
					range = GetMeasureVoltageRange(slot, chan+1, measureRange/measureMultiplier);
					{
						STISTATUS t = QfviSetMeasure(slot, chan, measureMode, range, measFilter);
						status=max(status, t);
					}
				}
				UpdateGDTInterconnectShadowP0(slot, chan);
			}
		}
	}
	else
	{
		int chan = pin;
		UINT mask1 = mask;
		for (mask1=mask, chan=pin; mask1; mask1 >>= 1, chan++)
		{
			if (mask1 & 1)
			{
				STISTATUS t = QfviSetMeasure(slot, chan, measureMode, QFVI_RANGE_AUTO, measFilter);
				status=max(status, t);
				UpdateGDTInterconnectShadowP0(slot, chan);
			}
		}
	}

	return status;
}


double    StiQfvi::MeasureAverage (UINT slot, UINT pin, int samples, double period)
{
	// Interconnected channels loop will be done in called functions
	if (MeasureSetup (slot, pin, QFVI_INTERNAL, samples, period, SYNCBUS_LINE_1) == STISTATUS_OK)
		return ReadMeasuredAverage(slot,pin,samples);
	else return 0.0;
}

STISTATUS StiQfvi::Measure        (UINT slot, UINT pin, double* results, int samples, double period)
{
	// Interconnected channels loop will be done in called functions
	if (MeasureSetup (slot, pin, QFVI_INTERNAL, samples, period, SYNCBUS_LINE_1) == STISTATUS_OK)
        return ReadMeasured(slot,pin,results,samples);
	else return STISTATUS_ERROR;
}


double    StiQfvi::Measure        (UINT slot, UINT pin)
{
	// Interconnected channels loop will be done in called functions
	double result;
	if (MeasureSetup (slot, pin, QFVI_INTERNAL, 1, 0, SYNCBUS_LINE_1) == STISTATUS_OK)
		ReadMeasured(slot,pin,&result,1);
	else return STISTATUS_ERROR;

	return result;
}
STISTATUS StiQfvi::MeasureSetup              (UINT slot, UINT pin, QFVI_MEASURE_MODE measureMode, int samples, double period, SYNCBUS_LINE line, BOOL resetFifo)
{
	slot = TranslateSlot(slot);
	pin = TranslatePin(slot,pin);

	if (slot==INVALIDSLOT || pin==INVALIDPIN)
		return STISTATUS_ERROR;

	STISTATUS status = STISTATUS_OK;

	const char* connection = GetInterconnectModeP0(slot,pin);
	int channels = GetNumberOfInterconnectChannels(connection);
//	int firstChannel = pin - GetInterconnectChannelNumberP0(slot, pin);


//	if (firstChannel != pin)
    if (pin != GetMasterChannelP0(slot, pin))
	{
		TraceDriver ("Qfvi: MeasureSetup : Supplied channel is not a master channel for a ganged configuration");
		return STISTATUS_ERROR;
	}

	int i=0;
	int chan = pin;
    UINT mask = (GetInterconnectChannelMaskP0(connection, pin) >> pin);
	for (chan = pin, i=0; mask; mask >>= 1, i++, chan++)
	{
		if (mask & 1)
		{
			StiQfviBoard* testHeadBoard = QfviGetTestHeadBoard (slot);
			QFVI_CHANNEL_MODE measMode = testHeadBoard->GetShadow().GetChannel(chan).m_measureMode;
			double multiplier = GetChannelMeasureMultiplierP0(chan, connection, measMode, i % channels);
			if (multiplier!=0)
			{
				STISTATUS t = QfviMeasureSetup (slot, chan, measureMode, samples, period, line, resetFifo);
				status=max(status, t);
			}
			UpdateGDTInterconnectShadowP0(slot, chan);
		}
	}
//	for (int i=0;i<channels;i++)
//	{
//		StiQfviBoard* testHeadBoard = QfviGetTestHeadBoard (slot);
//		QFVI_CHANNEL_MODE measMode = testHeadBoard->GetShadow().GetChannel(firstChannel+i).m_measureMode;
//		double multiplier = GetChannelMeasureMultiplierP0(pin, connection, measMode, i);
//		if (multiplier!=0)
//		{
//			STISTATUS t = QfviMeasureSetup (slot, firstChannel+i, measureMode, samples, period, line, resetFifo);
//			status=max(status, t);
//		}
//		UpdateGDTInterconnectShadowP0(slot, firstChannel+i);
//	}
	return status;
}

STISTATUS StiQfvi::ReadMeasured              (UINT slot, UINT pin, double* results, int samples)
{
	slot = TranslateSlot(slot);
	pin = TranslatePin(slot,pin);
 
 	if (slot==INVALIDSLOT || pin==INVALIDPIN)
		return STISTATUS_ERROR;

	const char* connection = GetInterconnectModeP0(slot, pin);
	int channels = GetNumberOfInterconnectChannels(connection);
	if (channels >1) 
		return STISTATUS_ERROR; // this function doesn't support interconnect

	STISTATUS status = QfviReadMeasured(slot, pin, results, samples);
	UpdateGDTInterconnectShadowP0(slot, pin);
	return status;
}
// added 
STISTATUS StiQfvi::ReadMeasuredM     (UINT *slot, UINT *pin, const unsigned short cnt, double** results, int* samples)
{
	// Note that this procedure will use shadowed data to get the measure mode (which is needed for interconnect)
	// So if we're reading measurements that were done in different modes - this will fails if any interconnected channels are in play
	STISTATUS sts = STISTATUS_OK;
	int extraChannels = 0;
	// We'll allocate MAX_INTERCONNECTED_CHANNELS times more memory for slots and pins structures
	// Given that cnt will usually be in the range of 10 this will not be a problem
	// but will prevent the need to reallocate structures in the case of working in interconnected mode
	UINT *slots = (UINT*) malloc (sizeof(UINT) * cnt * QFVI_MAX_INTERCONNECTED_CHANNELS);
	UINT *pins = (UINT*) malloc (sizeof(UINT) * cnt * QFVI_MAX_INTERCONNECTED_CHANNELS);
	double** tmpResults = (double**)malloc (sizeof (double*) * cnt * QFVI_MAX_INTERCONNECTED_CHANNELS);
	int* tmpSamples = (int*)malloc (sizeof(int)* cnt * QFVI_MAX_INTERCONNECTED_CHANNELS);

	int i;

	if (slots == NULL || pins == NULL)
	{ 
		if(slots) free(slots);
		if(pins)  free(pins);
		if(tmpResults) free(tmpResults);
		if(tmpSamples) free(tmpSamples);
		return STISTATUS_ERROR;
	}

	if (results == NULL) 
	{
		if(slots) free(slots);
		if(pins)  free(pins);
		if(tmpResults) free(tmpResults);
		if(tmpSamples) free(tmpSamples);
		return STISTATUS_ERROR;
	}

	memset (slots, 0, sizeof (UINT) * cnt);
	memset (pins, 0, sizeof (UINT) * cnt);

	for (i=0;i<cnt;i++) 
	{
		slots[i]=TranslateSlot(slot[i]);
		pins[i]=TranslatePin(slots[i],pin[i]);
		tmpResults[i]=results[i];
		tmpSamples[i]=samples[i];

		if (results[i] == NULL || slots[i]==INVALIDSLOT || pins[i]==INVALIDPIN)  
		{
			free(slots);
			free(pins);
			for (int k=0;k<extraChannels;k++)
				 free(tmpResults[cnt+k]);
			free(tmpResults);
			free(tmpSamples);
			return STISTATUS_ERROR;
		}

		const char* connection = GetInterconnectModeP0(slots[i],pins[i]);
		int channels = GetNumberOfInterconnectChannels(connection);
		if (channels >1) 
		{
//			int firstChannel = pins[i] - GetInterconnectChannelNumberP0(slots[i], pins[i]);
//            if (firstChannel != pins[i])
		    if (pins[i] != GetMasterChannelP0(slots[i], pins[i]))
			{
				free(slots);
				free(pins);
				for (int k=0;k<extraChannels;k++)
					free(tmpResults[cnt+k]);
				free(tmpResults);
				free(tmpSamples);

				TraceDriver ("Qfvi: ReadMeasuredM : Supplied channel is not a master channel for a ganged configuration");
				return STISTATUS_ERROR;
			}


			StiQfviBoard* testHeadBoard = QfviGetTestHeadBoard (slots[i]);
			QFVI_CHANNEL_MODE measMode = testHeadBoard->GetShadow().GetChannel(pins[i]).m_measureMode;

			int j=0;
			int chan = pins[i];
		    UINT mask = (GetInterconnectChannelMaskP0(connection, pins[i]) >> pins[i]);
			for (chan = pins[i], j=0; mask; mask >>= 1, j++, chan++)
			{
				if (mask & 1)
				{
					if (chan != pins[i] && GetChannelMeasureMultiplierP0(pins[i],connection,measMode, j % channels)!=0) {
						slots[cnt+extraChannels]=slots[i];
						pins[cnt+extraChannels]=chan;
						tmpSamples[cnt+extraChannels]=samples[i];
						tmpResults[cnt+extraChannels]=(double *) malloc (sizeof (double) * samples[i]);
						if (tmpResults[cnt+extraChannels] == NULL) { // bail out!
							free(slots);
							free(pins);
							for (int k=0;k<extraChannels;k++)
								 free(tmpResults[cnt+k]);
							free(tmpResults);
							free(tmpSamples);
							return STISTATUS_ERROR;
						}
						extraChannels++;
					}
				}
			}
//			for (int j=0;j<channels;j++)
//				if (firstChannel + j != pins[i] && GetChannelMeasureMultiplierP0(pins[i],connection,measMode,j)!=0) {
//					slots[cnt+extraChannels]=slots[i];
//					pins[cnt+extraChannels]=firstChannel+j;
//					tmpSamples[cnt+extraChannels]=samples[i];
//					tmpResults[cnt+extraChannels]=(double *) malloc (sizeof (double) * samples[i]);
//					if (tmpResults[cnt+extraChannels] == NULL) { // bail out!
//						free(slots);
//						free(pins);
//						for (int k=0;k<extraChannels;k++)
//							 free(tmpResults[cnt+k]);
//						free(tmpResults);
//						free(tmpSamples);
//						return STISTATUS_ERROR;
//					}
//					extraChannels++;
//				}
		}
	}

	if (extraChannels==0) 
		sts = QfviReadMeasuredM(slots, pins, cnt, results, samples);
	else
		sts = QfviReadMeasuredM(slots, pins, cnt+extraChannels, tmpResults, tmpSamples);

	if (extraChannels > 0) // interconnected mode was in play
	{
		int extraChannelsProcessed = 0;
		for (i=0;i<cnt;i++) 
		{
			const char* connection = GetInterconnectModeP0(slots[i],pins[i]);
			int channels = GetNumberOfInterconnectChannels(connection);
			if (channels >1) 
			{
//				int firstChannel = pins[i] - GetInterconnectChannelNumberP0(slots[i], pins[i]);
				StiQfviBoard* testHeadBoard = QfviGetTestHeadBoard (slots[i]);
				QFVI_CHANNEL_MODE measMode = testHeadBoard->GetShadow().GetChannel(pins[i]).m_lastMeasureMode;
				double multiplier;
				// We need to use multiplier on the real channel first
				if ((multiplier=GetChannelMeasureMultiplierP0(pins[i],connection,measMode,GetInterconnectChannelNumberP0(slots[i],pins[i])))!=1.0)
					for (int sampleNum=0;sampleNum<tmpSamples[i];sampleNum++) 
                        tmpResults[i][sampleNum]*=multiplier;

				int j=0;
				int chan = pins[i];
			    UINT mask = (GetInterconnectChannelMaskP0(connection, pins[i]) >> pins[i]);
				for (chan = pins[i], j=0; mask; mask >>= 1, j++, chan++)
				{
					if (mask & 1)
					{
						if ((multiplier=GetChannelMeasureMultiplierP0(pins[i],connection,measMode,j % channels))==0 || (chan == pins[i]))
							continue;
						for (int sampleNum=0;sampleNum<samples[i];sampleNum++)
						{
							// if for some reason hardware read more data on one interconnected channel
							// lets select the smallest amound read
							if (sampleNum>=tmpSamples[cnt+extraChannelsProcessed])
								tmpSamples[i] = tmpSamples[cnt+extraChannelsProcessed];
							else
								tmpResults[i][sampleNum]+=tmpResults[cnt+extraChannelsProcessed][sampleNum]*multiplier;
						}
						free(tmpResults[cnt+extraChannelsProcessed]);
						extraChannelsProcessed++;
					}
				}
//				for (int j=0;j<channels;j++)
//				{
//					if ((multiplier=GetChannelMeasureMultiplierP0(pins[i],connection,measMode,j))==0 || ((firstChannel + j) == pins[i]))
//						continue;
//					for (int sampleNum=0;sampleNum<samples[i];sampleNum++)
//					{
//						// if for some reason hardware read more data on one interconnected channel
//						// lets select the smallest amound read
//						if (sampleNum>=tmpSamples[cnt+extraChannelsProcessed])
//							tmpSamples[i] = tmpSamples[cnt+extraChannelsProcessed];
//						else
//							tmpResults[i][sampleNum]+=tmpResults[cnt+extraChannelsProcessed][sampleNum]*multiplier;
//					}
//					free(tmpResults[cnt+extraChannelsProcessed]);
//					extraChannelsProcessed++;
//				}
                                // Lets update the result in the shadow as well
                                if (samples[i] > 0)
                                    testHeadBoard->UpdateShadowMeasureValue(GetMasterChannelP0(slots[i], pins[i]), tmpResults[i][samples[i]-1]);
        
			}
			samples[i]=tmpSamples[i];
		}
	}

	for (i=0;i<cnt;i++) 
		UpdateGDTInterconnectShadowP0(slots[i], pins[i]);

	free(slots);
	free(pins);
	free(tmpResults);
	free(tmpSamples);
	return sts;
}

double    StiQfvi::ReadMeasuredAverage       (UINT slot, UINT pin, int samples)
{
	slot = TranslateSlot(slot);
	pin = TranslatePin(slot,pin);
	double result = 0.0;

	if (slot==INVALIDSLOT || pin==INVALIDPIN)
		return STISTATUS_ERROR;

	const char* connection = GetInterconnectModeP0(slot, pin);
	int channels = GetNumberOfInterconnectChannels(connection);
	if (channels >1) 
	{

//		int firstChannel = pin - GetInterconnectChannelNumberP0(slot, pin);
//		if (firstChannel != pin)
	    if (pin != GetMasterChannelP0(slot, pin))
		{
			TraceDriver ("Qfvi: ReadMeasuredAverage : Supplied channel is not a master channel for a ganged configuration");
			return STISTATUS_ERROR;
		}

		StiQfviBoard* testHeadBoard = QfviGetTestHeadBoard (slot);
		QFVI_CHANNEL_MODE measMode = testHeadBoard->GetShadow().GetChannel(pin).m_measureMode;

	    UINT mask = (GetInterconnectChannelMaskP0(connection, pin) >> pin);
	    int j=0;
		for (int chan = pin; mask; mask >>= 1, chan++, j++)
		{
			if (mask & 1)
			{
				if (GetChannelMeasureMultiplierP0(pin,connection,measMode,j % channels)!=0)
					result += QfviReadMeasuredAverage(slot, chan, samples) * GetChannelMeasureMultiplierP0(pin,connection,measMode,j % channels);

	                testHeadBoard->UpdateShadowMeasureValue(GetMasterChannelP0(slot, pin), result);
			}
		}
//		for (int j=0;j<channels;j++)
//			if (GetChannelMeasureMultiplierP0(pin,connection,measMode,j)!=0)
//				result += QfviReadMeasuredAverage(slot, pin+j, samples) * GetChannelMeasureMultiplierP0(pin,connection,measMode,j);
//
//                testHeadBoard->UpdateShadowMeasureValue(firstChannel, result);
	}
	else
		result = QfviReadMeasuredAverage(slot, pin, samples);

	UpdateGDTInterconnectShadowP0(slot, pin);
	return result;
}

STISTATUS StiQfvi::SetCurrent                (UINT slot, UINT pin, double forceCurrent,
                                         double range,
                                         BOOL ampMeterCompensation)
{

#if 0
	printf( "\t\t  ###########   StiQfvi::SetCurrent ( slot %3d, pin %3d, forceCurrent %12.6f, range %12.6f )\n", 
			slot, pin, forceCurrent, range );
#endif

	return SetForceM(&slot, &pin, 1, QFVI_MODE_CURRENT, &forceCurrent, &range, &ampMeterCompensation);
}

STISTATUS StiQfvi::SetIClamps                (UINT slot, UINT pin,
                                         double iClampHi, double iClampLo,
                                         double clampRange)
{
	QFVI_RANGES range;
	slot = TranslateSlot(slot);
	pin = TranslatePin(slot,pin);
	
	if (slot==INVALIDSLOT || pin==INVALIDPIN)
		return STISTATUS_ERROR;
	
#if 0
	printf( "\t\t\t ############ StiQfvi::SetIClamps( slot %3d, pin %3d, clampHi %8.3f, clampsLo %8.3f, clampRange %8.3f\n",
			slot, pin, iClampHi, iClampLo, clampRange );
#endif

	STISTATUS status = STISTATUS_OK;
	double chanClampHi, chanClampLo, chanClampRange;

	const char* connection = GetInterconnectModeP0(slot,pin);
	int channels = GetNumberOfInterconnectChannels(connection);
//	int firstChannel = pin - GetInterconnectChannelNumberP0(slot, pin);

//	if (firstChannel != pin)
    if (pin != GetMasterChannelP0(slot, pin))
	{
		TraceDriver ("Qfvi: SetIClamps : Supplied channel is not a master channel for a ganged configuration");
		return STISTATUS_ERROR;
	}

	QfviChannelMultiplier multiplier;
	double clampMultiplier;

    UINT mask = (GetInterconnectChannelMaskP0(connection, pin) >> pin);
    int i=0;

#if 0
	printf( "\t\t              StiQfvi::SetIClamps :: conn '%s' numChan %3d, mask %08X\n", connection, channels, mask );
#endif

	for (int chan = pin; mask; mask >>= 1, chan++, i++)
	{
		if (mask & 1)
		{
			multiplier=GetChannelForceMultiplierP0(pin,connection,QFVI_MODE_VOLTAGE,i % channels);
			clampMultiplier = GetChannelClampsMultiplier(connection, QFVI_MODE_VOLTAGE, i % channels); // current clamps in force voltage mode



	                // We shouldn't touch Iclamps of the slave channels in FI mode for voltage stacking
	               	QfviChannelState& slaveHardwareState = ModChannelHsStateP0(slot, chan);
	                QFVI_CHANNEL_MODE slaveMode = slaveHardwareState.m_mode;
	             	QfviChannelState& masterHardwareState = ModChannelHsStateP0(slot, pin);
	                QFVI_CHANNEL_MODE masterMode = masterHardwareState.m_mode;

	                if (masterMode == QFVI_MODE_CURRENT && slaveMode == QFVI_MODE_VOLTAGE)
	                    continue;


	        // SPR 141393: In any case we should call QfviSetIClamps method to update the Shadow
	//		if (multiplier.mode == QFVI_MODE_VOLTAGE)
	//		{
				clampMultiplier = GetChannelClampsMultiplier(connection, QFVI_MODE_VOLTAGE, i % channels); // current clamps in force voltage mode

				chanClampRange=clampRange*clampMultiplier;
				chanClampHi =iClampHi*clampMultiplier;
				chanClampLo =iClampLo*clampMultiplier;

#if 0
	printf( "\t\t                                 ( mult %8.3f, clampmult %8.3f, clampHi %8.3f, clampsLo %8.3f, clampRange %8.3f\n",
			multiplier.multiplier, clampMultiplier, chanClampHi, chanClampLo, chanClampRange );
#endif

				// Not 0-based pin!
				range = GetCurrentRange(slot, chan + 1, chanClampRange);
				if (range == QFVI_RANGE_AUTO)
					return STISTATUS_ERROR;

				if (clampMultiplier!=0)
				{
					STISTATUS t = QfviSetIClamps(slot, chan, chanClampHi, chanClampLo, range);
					status=max(status, t);
				}
	//		}

			UpdateGDTInterconnectShadowP0(slot, chan);
		}
	}
#if 0
	printf( "\n" );
#endif
#if 0
//	for (int i=0;i<channels;i++)
//	{
//		multiplier=GetChannelForceMultiplierP0(pin,connection,QFVI_MODE_VOLTAGE,i);
//		clampMultiplier = GetChannelClampsMultiplier(connection, QFVI_MODE_VOLTAGE, i); // current clamps in force voltage mode
//
//
//
//                // We shouldn't touch Iclamps of the slave channels in FI mode for voltage stacking
//               	QfviChannelState& slaveHardwareState = ModChannelHsStateP0(slot, pin + i);
//                QFVI_CHANNEL_MODE slaveMode = slaveHardwareState.m_mode;
//             	QfviChannelState& masterHardwareState = ModChannelHsStateP0(slot, pin);
//                QFVI_CHANNEL_MODE masterMode = masterHardwareState.m_mode;
//
//                if (masterMode == QFVI_MODE_CURRENT && slaveMode == QFVI_MODE_VOLTAGE)
//                    continue;
//
//
//        // SPR 141393: In any case we should call QfviSetIClamps method to update the Shadow
////		if (multiplier.mode == QFVI_MODE_VOLTAGE)
////		{
//			clampMultiplier = GetChannelClampsMultiplier(connection, QFVI_MODE_VOLTAGE, i); // current clamps in force voltage mode
//
//			chanClampRange=clampRange*clampMultiplier;
//			chanClampHi =iClampHi*clampMultiplier;
//			chanClampLo =iClampLo*clampMultiplier;
//			// Not 0-based pin!
//			range = GetCurrentRange(slot, firstChannel + i + 1, chanClampRange);
//			if (range == QFVI_RANGE_AUTO)
//				return STISTATUS_ERROR;
//
//			if (clampMultiplier!=0)
//			{
//				STISTATUS t = QfviSetIClamps(slot, firstChannel+i, chanClampHi, chanClampLo, range);
//				status=max(status, t);
//			}
////		}
//
//		UpdateGDTInterconnectShadowP0(slot, firstChannel+i);
//	}
#endif
	return status;
}
STISTATUS StiQfvi::SetPowerRails             (UINT slot, UINT pin, double minRail, double maxRail, QFVI_POWER_RAIL switch_mode)
{
	double chanMinRail, chanMaxRail;
	slot = TranslateSlot(slot);
	pin = TranslatePin(slot,pin);
	
	if (slot==INVALIDSLOT || pin==INVALIDPIN)
		return STISTATUS_ERROR;
	
	STISTATUS status = STISTATUS_OK;
    
	const char* connection = GetInterconnectModeP0(slot,pin);
	int channels = GetNumberOfInterconnectChannels(connection);
//	int firstChannel = pin - GetInterconnectChannelNumberP0(slot, pin);

//	if (firstChannel != pin)
    if (pin != GetMasterChannelP0(slot, pin))
	{
		TraceDriver ("Qfvi: SetPowerRails : Supplied channel is not a master channel for a ganged configuration");
		return STISTATUS_ERROR;
	}

	QfviChannelMultiplier multiplier;

    UINT mask = (GetInterconnectChannelMaskP0(connection, pin) >> pin);

#if 0
	printf( "\t\t\t  #####   StiQfvi::SetPowerRails ( sl %3d, pin %3d, min %8.3f, max %8.3f, mode %d ) : conn %s num Chans %3d  mask %08x\n",
			slot, pin, minRail, maxRail, switch_mode, connection, channels, mask );
#endif

    int i=0;
	for (int chan = pin; mask; mask >>= 1, chan++, i++)
	{
		if (mask & 1)
		{
			multiplier=GetChannelForceMultiplierP0(pin,connection,QFVI_MODE_VOLTAGE,i % channels);
			if (minRail!=TR_NO_FLOAT)
				chanMinRail=minRail*multiplier.multiplier;
			else
				chanMinRail=minRail;
			if (maxRail!=TR_NO_FLOAT)
				chanMaxRail=maxRail*multiplier.multiplier;
			else
				chanMaxRail=maxRail;
			if (multiplier.multiplier!=0)
			{
				STISTATUS t = QfviSetPowerRails(slot, chan,chanMinRail,chanMaxRail, switch_mode);
				status=max(status, t);
			}
			UpdateGDTInterconnectShadowP0(slot, chan);
		}
	}
#if 0
//	for (int i=0;i<channels;i++)
//	{
//		multiplier=GetChannelForceMultiplierP0(pin,connection,QFVI_MODE_VOLTAGE,i);
//		if (minRail!=TR_NO_FLOAT)
//			chanMinRail=minRail*multiplier.multiplier;
//		else
//			chanMinRail=minRail;
//		if (maxRail!=TR_NO_FLOAT)
//			chanMaxRail=maxRail*multiplier.multiplier;
//		else
//			chanMaxRail=maxRail;
//		if (multiplier.multiplier!=0)
//		{
//			STISTATUS t = QfviSetPowerRails(slot, firstChannel+i,chanMinRail,chanMaxRail, switch_mode);
//			status=max(status, t);
//		}
//		UpdateGDTInterconnectShadowP0(slot, firstChannel+i);
//	}
#endif
	return status;
}

STISTATUS StiQfvi::SetPowerRailsMode  (UINT slot, UINT pin, BOOL automatic )
{
	slot = TranslateSlot(slot);
	pin = TranslatePin(slot,pin);
	if (slot==INVALIDSLOT || pin==INVALIDPIN)
		return STISTATUS_ERROR;
	
	QfviSetPowerRailsMode( slot, pin, automatic );
	return STISTATUS_OK;
}

    
STISTATUS StiQfvi::SetVClamps                (UINT slot, UINT pin,
                                         double vClampHi, double vClampLo,
                                         double clampRange)
{
	QFVI_RANGES range;
	slot = TranslateSlot(slot);
	pin = TranslatePin(slot,pin);
	
	if (slot==INVALIDSLOT || pin==INVALIDPIN)
		return STISTATUS_ERROR;
	
	STISTATUS status = STISTATUS_OK;
	double chanClampHi, chanClampLo, chanClampRange;

	const char* connection = GetInterconnectModeP0(slot,pin);
	int channels = GetNumberOfInterconnectChannels(connection);
//	int firstChannel = pin - GetInterconnectChannelNumberP0(slot, pin);

//	if (firstChannel != pin)
    if (pin != GetMasterChannelP0(slot, pin))
	{
		TraceDriver ("Qfvi: SetVClamps : Supplied channel is not a master channel for a ganged configuration");
		return STISTATUS_ERROR;
	}

	QfviChannelMultiplier multiplier;
	double clampMultiplier;

    UINT mask = (GetInterconnectChannelMaskP0(connection, pin) >> pin);
    int i=0;
	for (int chan = pin; mask; mask >>= 1, chan++, i++)
	{
		if (mask & 1)
		{
			multiplier=GetChannelForceMultiplierP0(pin,connection,QFVI_MODE_CURRENT,i % channels);
			clampMultiplier = GetChannelClampsMultiplier(connection, QFVI_MODE_CURRENT, i % channels); // current clamps in force voltage mode

			chanClampRange=clampRange*clampMultiplier;
			chanClampHi =vClampHi*clampMultiplier;
			chanClampLo =vClampLo*clampMultiplier;
			// SPR 141393
			bool correctVClamps = false;
			if( -QFVI_MAX_STACKED_MODE_VOLTAGE <= chanClampLo && chanClampHi <= QFVI_CAL_RAIL_VOLTAGE_MIN )
				correctVClamps = true;
			else if( -QFVI_MAX_BALANCED_MODE_VOLTAGE <= chanClampLo && chanClampHi <= QFVI_MAX_BALANCED_MODE_VOLTAGE )
				correctVClamps = true;
			else if( -QFVI_CAL_RAIL_VOLTAGE_MIN <= chanClampLo && chanClampHi <= QFVI_MAX_STACKED_MODE_VOLTAGE )
				correctVClamps = true;
			if ( !correctVClamps )
			{
				TraceDriver ("Qfvi: VClamps don't match any VRails region");
				return STISTATUS_ERROR;
			}

			// Not 0-based pin!
			range = GetVoltageRange(slot, chan + 1, chanClampRange);
			if (range == QFVI_RANGE_AUTO)
				return STISTATUS_ERROR;

			if (clampMultiplier!=0)
			{
				STISTATUS t = QfviSetVClamps(slot, chan, chanClampHi, chanClampLo, range);
				status=max(status, t);
			}

			if (multiplier.mode == QFVI_MODE_CURRENT)
			{
				// SPR 141393: In any case we should call QfviSetVClamps method to update the Shadow
			}
			else
			{
				// It seems that we need to do that ONLY if the master channel is currently forcing current
				// Otherwise valid current clamps will be overwritten
				//
				range = QFVI_RANGE_AUTO;
				chanClampLo = -5; //A
				chanClampHi =  5; //A
				STISTATUS t = QfviSetIClamps(slot, chan, chanClampHi, chanClampLo, range);
				status=max(status, t);
			}

			UpdateGDTInterconnectShadowP0(slot, chan);
		}
	}
#if 0
//	for (int i=0;i<channels;i++)
//	{
//		multiplier=GetChannelForceMultiplierP0(pin,connection,QFVI_MODE_CURRENT,i);
//		clampMultiplier = GetChannelClampsMultiplier(connection, QFVI_MODE_CURRENT, i); // current clamps in force voltage mode
//
//		chanClampRange=clampRange*clampMultiplier;
//		chanClampHi =vClampHi*clampMultiplier;
//		chanClampLo =vClampLo*clampMultiplier;
//		// SPR 141393
//		bool correctVClamps = false;
//		if( -QFVI_MAX_STACKED_MODE_VOLTAGE <= chanClampLo && chanClampHi <= QFVI_CAL_RAIL_VOLTAGE_MIN )
//			correctVClamps = true;
//		else if( -QFVI_MAX_BALANCED_MODE_VOLTAGE <= chanClampLo && chanClampHi <= QFVI_MAX_BALANCED_MODE_VOLTAGE )
//			correctVClamps = true;
//		else if( -QFVI_CAL_RAIL_VOLTAGE_MIN <= chanClampLo && chanClampHi <= QFVI_MAX_STACKED_MODE_VOLTAGE )
//			correctVClamps = true;
//		if ( !correctVClamps )
//		{
//			TraceDriver ("Qfvi: VClamps don't match any VRails region");
//			return STISTATUS_ERROR;
//		}
//
//		// Not 0-based pin!
//		range = GetVoltageRange(slot, firstChannel + i + 1, chanClampRange);
//		if (range == QFVI_RANGE_AUTO)
//			return STISTATUS_ERROR;
//
//		if (clampMultiplier!=0)
//		{
//			STISTATUS t = QfviSetVClamps(slot, firstChannel+i, chanClampHi, chanClampLo, range);
//			status=max(status, t);
//		}
//
//		if (multiplier.mode == QFVI_MODE_CURRENT)
//		{
//			// SPR 141393: In any case we should call QfviSetVClamps method to update the Shadow
//		}
//		else
//		{
//			// It seems that we need to do that ONLY if the master channel is currently forcing current
//			// Otherwise valid current clamps will be overwritten
//			//
//			range = QFVI_RANGE_AUTO;
//			chanClampLo = -5; //A
//			chanClampHi =  5; //A
//			STISTATUS t = QfviSetIClamps(slot, firstChannel+i, chanClampHi, chanClampLo, range);
//			status=max(status, t);
//		}
//
//		UpdateGDTInterconnectShadowP0(slot, firstChannel+i);
//	}
#endif
	return status;
}


STISTATUS StiQfvi::SetRelays                 (UINT slot, UINT pin, QFVI_RELAY_COMMAND command, QFVI_RELAY_SET relays)
{
	slot = TranslateSlot(slot);
	pin = TranslatePin(slot,pin);
	
	if (slot==INVALIDSLOT || pin==INVALIDPIN)
		return STISTATUS_ERROR;
	
	STISTATUS status = STISTATUS_OK;
	const char* connection = GetInterconnectModeP0(slot,pin);
//	int channels = GetNumberOfInterconnectChannels(connection);
//	int firstChannel = pin - GetInterconnectChannelNumberP0(slot, pin);

//	if (firstChannel != pin)
    if (pin != GetMasterChannelP0(slot, pin))
	{
		TraceDriver ("Qfvi: SetRelays : Supplied channel is not a master channel for a ganged configuration");
		return STISTATUS_ERROR;
	}

    UINT mask = (GetInterconnectChannelMaskP0(connection, pin) >> pin);
	for (int chan = pin; mask; mask >>= 1, chan++)
	{
		if (mask & 1)
		{
			status = max (status, QfviSetRelays (slot, chan, command, relays));
		}
	}
//	for (int i=0;i<channels;i++)
//		status = max (status, QfviSetRelays (slot, firstChannel + i, command, relays));

	return status;
}

STISTATUS StiQfvi::SetVoltage            (UINT slot, UINT pin, double forceVoltage,
                                         double range,
                                         BOOL ampMeterCompensation,
					 BOOL voltageSupplyMode)
{
#if 0
	printf( "\t\t  ###########   StiQfvi::SetVoltage( slot %3d, pin %3d, forceVoltage %8.3f, range %8.3f, %s )\n", 
			slot, pin, forceVoltage, range, voltageSupplyMode ? "CONT" : "PULSED" );
#endif

	return SetForceM(&slot, &pin, 1, QFVI_MODE_VOLTAGE, &forceVoltage, &range, &ampMeterCompensation, &voltageSupplyMode);
}

STISTATUS StiQfvi::PulseSetup                (UINT slot, UINT pin, double gateOnTime,
                                         QFVI_GATE_SOURCE source, QFVI_GATE_TRIG_MODE mode,
                                         SYNCBUS_LINE line)
{
	slot = TranslateSlot(slot);
	pin = TranslatePin(slot,pin);

	if (slot==INVALIDSLOT || pin==INVALIDPIN)
		return STISTATUS_ERROR;

	STISTATUS status = STISTATUS_OK;
	const char* connection = GetInterconnectModeP0(slot,pin);
//	int channels = GetNumberOfInterconnectChannels(connection);
//	int firstChannel = pin - GetInterconnectChannelNumberP0(slot, pin);
//
//	if (firstChannel != pin)
    if (pin != GetMasterChannelP0(slot, pin))
	{
		TraceDriver ("Qfvi: PulseSetup : Supplied channel is not a master channel for a ganged configuration");
		return STISTATUS_ERROR;
	}

    UINT mask = (GetInterconnectChannelMaskP0(connection, pin) >> pin);
	for (int chan = pin; mask; mask >>= 1, chan++)
	{
		if (mask & 1)
		{
			STISTATUS t = QfviPulseSetup(slot,chan,gateOnTime,source,mode,line);
			status=max(status, t);
		}
	}
//	for (int i=0;i<channels;i++)
//	{
//		STISTATUS t = QfviPulseSetup(slot,firstChannel+i,gateOnTime,source,mode,line);
//		status=max(status, t);
//	}
	return status;
}

STISTATUS StiQfvi::WaitForPulseReady         (UINT slot, UINT pin)
{
	slot = TranslateSlot(slot);
	pin = TranslatePin(slot,pin);
	
	if (slot==INVALIDSLOT || pin==INVALIDPIN)
		return STISTATUS_ERROR;
	
	STISTATUS status = STISTATUS_OK;
	const char* connection = GetInterconnectModeP0(slot,pin);
//	int channels = GetNumberOfInterconnectChannels(connection);
//	int firstChannel = pin - GetInterconnectChannelNumberP0(slot, pin);

//	if (firstChannel != pin)
    if (pin != GetMasterChannelP0(slot, pin))
	{
		TraceDriver ("Qfvi: WaitForPulseReady : Supplied channel is not a master channel for a ganged configuration");
		return STISTATUS_ERROR;
	}

    UINT mask = (GetInterconnectChannelMaskP0(connection, pin) >> pin);
	for (int chan = pin; mask; mask >>= 1, chan++)
	{
		if (mask & 1)
		{
			STISTATUS t = QfviWaitForPulseReady(slot, chan);
			status=max(status, t);
		}
	}
//	for (int i=0;i<channels;i++)
//	{
//		STISTATUS t = QfviWaitForPulseReady(slot, firstChannel+i);
//		status=max(status, t);
//	}
	return status;
}


STISTATUS StiQfvi::WaitForPulseReadyPinGrp (std::map<int, std::map<int, QfviWFCState> > &slot_channel_map)
{
    // This method is an optimized method to expire the credit/charge/pulse wait-delay of the QFVI. It is optimized in comparison to QfviWaitForPulseReady()
    // method. That method, listed above, operates on one-channel-at-a-time. This optimized method receives all the slots and channels from the calling driver
    // (qfvi.cpp) and breaks down the operation in stages: 
    //    1) expand the slot-channel-map to include channels that are ganged with the pins that were passed in
    //    2) determine the channels that need recharge
    //    3) gate-off the channels that need recharge
    //    4) wait-for recharge for all the slots and channels
    //    5) gate the channels back on.
    //
    // The time-out status of the requested pins (slots & channels) is returned via the QfviWFCState field within the provided channel-map structure.
    // Note: The slot_channel_map uses one based channel count. There are various service calls that expect zero based channel counts.

    STISTATUS ret = STISTATUS_OK;

    if (IsHWEmulating()) {
        for (std::map<int, std::map<int, QfviWFCState> >::iterator slot_itr = slot_channel_map.begin(); slot_itr != slot_channel_map.end(); ++slot_itr)
            for (std::map<int, QfviWFCState>::iterator pin_itr = slot_itr -> second.begin(); pin_itr != slot_itr -> second.end(); ++pin_itr)
                pin_itr -> second.InitFlags();
        return ret;
    }

    // Stage 1 : Expand slot-channel-map to include ganged channels
    // ------------------------------------------------------------
    std::map<int, std::map<int, QfviWFCState> > tmp(slot_channel_map);
    for (std::map<int, std::map<int, QfviWFCState> >::iterator slot_itr = tmp.begin(); slot_itr != tmp.end(); ++slot_itr) {
        int slot = slot_itr -> first;
        StiQfviBoard* board = QfviGetTestHeadBoard (slot);
        if (board) {
            for (std::map<int, QfviWFCState>::iterator pin_itr = slot_itr -> second.begin(); pin_itr != slot_itr -> second.end(); ++pin_itr) {
                int pin = (pin_itr -> first) - 1; // pin is zero-based; support methods expect zero-based pin values
                if (pin != GetMasterChannelP0(slot, pin)) {
                    std::ostringstream buffer;
                    buffer << "Unable to execute WaitForCharge for slot: " << slot << " channel: " << pin << " the supplied channel is not a master channel for ganged a configurations (instrument: Qfvi/Fpvi).";
                    TraceDriver (buffer.str().c_str());
                    return STISTATUS_ERROR;
                }

                const char* connection = GetInterconnectModeP0(slot,pin);
                UINT mask = (GetInterconnectChannelMaskP0(connection, pin) >> pin);
                for (int chan = pin; mask; mask >>= 1, chan++) {
                    if ((chan != pin) && (mask & 1)) {
                        slot_channel_map[slot][chan+1] = QfviWFCState();        // add ganged channel to slot-channe-map structure
                        slot_channel_map[slot][chan+1].SetMasterChannel(pin+1); // add which master channel is controlling this ganged channel
                    }
                }
            }
        }
    }

    // Stage 2 : Identify the channels that need re-charge
    // ---------------------------------------------------
    STEPREG reg, reg2;
    bool some_channels_require_recharge = false;
    for (std::map<int, std::map<int, QfviWFCState> >::iterator slot_itr = slot_channel_map.begin(); slot_itr != slot_channel_map.end(); ++slot_itr) {
        int slot = slot_itr -> first;
        for (std::map<int, QfviWFCState>::iterator pin_itr = slot_itr -> second.begin(); pin_itr != slot_itr -> second.end(); ++pin_itr) {
            pin_itr -> second.InitFlags();
            int pin = (pin_itr -> first) - 1;
            QfviReadChannelRegister (slot, QFVI_MISC_BASE+((pin%4)*0x10) + (pin/4)*0x100, &reg2);
            if (reg2 & 0xff) {
                pin_itr -> second.SetFlags(QFVI_WFC_REQS_RECHARGE | QFVI_WFC_REQS_CLEAR);
                some_channels_require_recharge = true;
            }
        }
    }

    // Return early; no channels need recharge
    if (some_channels_require_recharge == false)
        return ret;

    // Identify the channels that need to be gated-off
    for (std::map<int, std::map<int, QfviWFCState> >::iterator slot_itr = slot_channel_map.begin(); slot_itr != slot_channel_map.end(); ++slot_itr) {
        int slot = slot_itr -> first;
        StiQfviBoard* board = QfviGetTestHeadBoard (slot);
        for (std::map<int, QfviWFCState>::iterator pin_itr = slot_itr -> second.begin(); pin_itr != slot_itr -> second.end(); ++pin_itr) {
            int pin = (pin_itr -> first) - 1;
            if ((board) && (board->GetPowerRailsMode(pin))) {
                pin_itr -> second.SetFlags(QFVI_WFC_AUTO_RAILS | QFVI_WFC_REQS_CLEAR);
                continue;  // don't gate off channels that are using auto-rails (behavior carried forward from non-optimized QfviWaitForPulseReady driver)
            }
            QfviReadChannelRegister (slot, QFVI_CSR1_BASE+((pin%4)*0x10) + (pin/4)*0x100, &reg);
            if (reg & 0x20) {
                pin_itr -> second.SetFlags(QFVI_WFC_REQS_GATE_OFF | QFVI_WFC_REQS_CLEAR);
            }
        }
    }

    // Stage 3 : Set channels that need re-charge to gate-off
    // ------------------------------------------------------
    for (std::map<int, std::map<int, QfviWFCState> >::iterator slot_itr = slot_channel_map.begin(); slot_itr != slot_channel_map.end(); ++slot_itr) {
        int slot = slot_itr -> first;
        for (std::map<int, QfviWFCState>::iterator pin_itr = slot_itr -> second.begin(); pin_itr != slot_itr -> second.end(); ++pin_itr) {
            if (pin_itr -> second.AnyFlagSet(QFVI_WFC_REQS_GATE_OFF)) {
                int pin = (pin_itr -> first) - 1;
                QfviGateOff (slot, pin, QFVI_GATEOFF_DEFAULT);
            }
        }
    }

    // Stage 4 : Wait for the identified channels to re-charge
    // -------------------------------------------------------
    for (std::map<int, std::map<int, QfviWFCState> >::iterator slot_itr = slot_channel_map.begin(); slot_itr != slot_channel_map.end(); ++slot_itr) {
        int slot = slot_itr -> first;
        for (std::map<int, QfviWFCState>::iterator pin_itr = slot_itr -> second.begin(); pin_itr != slot_itr -> second.end(); ++pin_itr) {
            int pin = (pin_itr -> first) - 1;
            if (pin_itr -> second.AnyFlagSet(QFVI_WFC_REQS_RECHARGE | QFVI_WFC_REQS_GATE_OFF | QFVI_WFC_AUTO_RAILS)) {
                QfviReadChannelRegister (slot, QFVI_CSR1_BASE+((pin%4)*0x10) + (pin/4)*0x100, &reg);
                QfviReadChannelRegister (slot, QFVI_MISC_BASE+((pin%4)*0x10) + (pin/4)*0x100, &reg2);
                int counter = 250000;
                while (!BusIsDead(reg) && ((reg & 0xe0) || (reg2 & 0xff)) && --counter) {
                    QfviReadChannelRegister (slot, QFVI_CSR1_BASE+((pin%4)*0x10) + (pin/4)*0x100, &reg);
                    QfviReadChannelRegister (slot, QFVI_MISC_BASE+((pin%4)*0x10) + (pin/4)*0x100, &reg2);
                }

                if (counter > 0) {
                    pin_itr -> second.ClearFlags(QFVI_WFC_REQS_RECHARGE);    // channel did succeed, no timout, clear the need to recharge bit
                }
                else {
                    pin_itr -> second.SetFlags(QFVI_WFC_TIMED_OUT);         // channel did not succeed; set the time-out bit
                }
            }
        }
    }

    // Stage 5 : GateOn the channels that were re-charged, and set the return status for each channel via the "flag" field of the std::map
    // -----------------------------------------------------------------------------------------------------------------------------------
    for (std::map<int, std::map<int, QfviWFCState> >::iterator slot_itr = slot_channel_map.begin(); slot_itr != slot_channel_map.end(); ++slot_itr) {
        int slot = slot_itr -> first;
        for (std::map<int, QfviWFCState>::iterator pin_itr = slot_itr -> second.begin(); pin_itr != slot_itr -> second.end(); ++pin_itr) {
            int pin = (pin_itr -> first) - 1;
            if (pin_itr -> second.AnyFlagSet(QFVI_WFC_REQS_GATE_OFF))
                QfviGateOn (slot, pin);

            if (pin_itr -> second.AnyFlagSet(QFVI_WFC_REQS_CLEAR))
                QfviClearGateAlarms (slot, pin);

            if ((pin_itr -> second.GetMasterChannel() >= 1) && (pin_itr -> second.AnyFlagSet(QFVI_WFC_TIMED_OUT)))
                slot_channel_map[slot][pin_itr -> second.GetMasterChannel()].SetFlags(QFVI_WFC_TIMED_OUT); // transfer the time-out of the ganged channels to the master channel

            pin_itr -> second.ClearFlags (QFVI_WFC_STAGES); // remove the staging flags from the return value
        }
    }

    return ret;
}


#ifdef		ORIGINAL_IMPLEMENTATION
STISTATUS StiQfvi::WaitForRailsReady         (UINT slot, UINT pin)
{
	slot = TranslateSlot(slot);
	pin = TranslatePin(slot,pin);
	STISTATUS status = STISTATUS_OK;
	const char* connection = GetInterconnectModeP0(slot,pin);
	int channels = GetNumberOfInterconnectChannels(connection);
	int firstChannel = pin - GetInterconnectChannelNumberP0(slot, pin);

	for (int i=0;i<channels;i++) 
	{
		STISTATUS t = QfviWaitForPulseReady(slot, firstChannel+i);
		status=max(status, t);
	}
	return status;
}
#endif

STISTATUS StiQfvi::WaitForRailsReady         (UINT slot, UINT pin)
{
	slot = TranslateSlot(slot);
	pin = TranslatePin(slot,pin);
	
	if (slot==INVALIDSLOT || pin==INVALIDPIN)
		return STISTATUS_ERROR;
	
	STISTATUS status = STISTATUS_OK;
	const char* connection = GetInterconnectModeP0(slot,pin);
//	int channels = GetNumberOfInterconnectChannels(connection);
//	int firstChannel = pin - GetInterconnectChannelNumberP0(slot, pin);

//	if (firstChannel != pin)
    if (pin != GetMasterChannelP0(slot, pin))
	{
		TraceDriver ("Qfvi: WaitForRailsReady : Supplied channel is not a master channel for a ganged configuration");
		return STISTATUS_ERROR;
	}

    UINT mask = (GetInterconnectChannelMaskP0(connection, pin) >> pin);
	for (int chan = pin; mask; mask >>= 1, chan++)
	{
		if (mask & 1)
		{
			STISTATUS t = QfviWaitForRailsReady(slot, chan);
			status=max(status, t);
		}
	}
//	for (int i=0;i<channels;i++)
//	{
//		STISTATUS t = QfviWaitForPulseReady(slot, firstChannel+i);
//		status=max(status, t);
//	}
	return status;
}

BOOL StiQfvi::IsWaitForFifo (UINT slot, UINT pin) //SPR160038
{
	slot = TranslateSlot(slot);
	pin = TranslatePin(slot,pin);

	return QfviIsWaitForFifo(slot, pin);
}

STISTATUS StiQfvi::WaitForFifoCount (UINT slot, UINT pin, double timeout) //SPR160038
{
	slot = TranslateSlot(slot);
	pin = TranslatePin(slot,pin);
	
	if (slot==INVALIDSLOT || pin==INVALIDPIN)
		return STISTATUS_ERROR;
	
	STISTATUS status = STISTATUS_OK;
	const char* connection = GetInterconnectModeP0(slot,pin);
	int channels = GetNumberOfInterconnectChannels(connection);

	int i=0;
	int chan = pin;
    UINT mask = (GetInterconnectChannelMaskP0(connection, pin) >> pin);
	for (chan = pin, i=0; mask; mask >>= 1, i++, chan++)
	{
		if (mask & 1)
		{
			StiQfviBoard* testHeadBoard = QfviGetTestHeadBoard (slot);
			QFVI_CHANNEL_MODE measMode = testHeadBoard->GetShadow().GetChannel(chan).m_measureMode;
			double multiplier = GetChannelMeasureMultiplierP0(chan, connection, measMode, i % channels);
			if (multiplier!=0)
			{
				STISTATUS t = QfviWaitForFifoCount(slot, chan, timeout);
				status=max(status, t);
			}
		}
	}
	return status;
}

STISTATUS StiQfvi::ConnectLocalGroundSense (UINT slot, QFVI_RELAY_COMMAND command)
{

	return STISTATUS_OK;
}

///////////////////////////////////////////////////////////////////////////////
// Transient Detect section
///////////////////////////////////////////////////////////////////////////////

// Set Transient Detect and enable
STISTATUS StiQfvi::SetTransientDetect (UINT slot, UINT pin, QFVI_CHANNEL_MODE VImode, QFVI_TRANSIENT_STATUS limMode,
									   double highlimit, double lowlimit)
{
	slot = TranslateSlot(slot);
	pin = TranslatePin(slot, pin);

	// check arguments
	if (slot == INVALIDSLOT || pin == INVALIDPIN)
		return STISTATUS_ERROR;

	if (QfviChannelCount(slot) != QFVIX_PINS) // isn't QFVIx ?
	{
		TraceDriver ("Qfvi: Isn't QFVIx, Transient Detect not supported for this type of QFVI");
		return STISTATUS_ERROR;
	}

	if (VImode != QFVI_MODE_VOLTAGE && VImode != QFVI_MODE_CURRENT)
		return STISTATUS_ERROR;

	if (limMode != QFVI_TRANSIENT_TRIP_HIGH && limMode != QFVI_TRANSIENT_TRIP_LOW &&
	    limMode != QFVI_TRANSIENT_TRIP_BOTH)
		return STISTATUS_ERROR;

	const char* connection = GetInterconnectModeP0(slot, pin);
	int channels = GetNumberOfInterconnectChannels(connection);

	if (pin != GetMasterChannelP0(slot, pin))
	{
		TraceDriver ("Qfvi: SetTransientDetect : Supplied channel is not a master channel for a ganged configuration");
		return STISTATUS_ERROR;
	}

	if (channels < 1 || channels > QFVIX_PINS || (pin + channels) > QFVIX_PINS)
	{
		TraceDriver ("Qfvi: Number of interconnect channels is wrong");
		return STISTATUS_ERROR;
	}

	double multiplier = (GetChannelTransientDetectMultiplierP0(pin, connection, VImode, 0)).multiplier;
	if (multiplier == 0.0)
	{
		TraceDriver ("Qfvi: Voltage or current multiplier for a ganged configuration is 0.0");
		return STISTATUS_ERROR;
	}

	UINT mask = (GetInterconnectChannelMaskP0(connection, pin) >> pin);
	return QfviSetTransientDetect(slot, pin, VImode, limMode, (highlimit * multiplier), (lowlimit * multiplier), channels, mask);
}


// Disable Transient Detect
STISTATUS StiQfvi::DisableTransientDetect (UINT slot, UINT pin)
{
	slot = TranslateSlot(slot);
	pin = TranslatePin(slot, pin);

	// check arguments
	if (slot == INVALIDSLOT || pin == INVALIDPIN)
		return STISTATUS_ERROR;

	if (QfviChannelCount(slot) != QFVIX_PINS) // isn't QFVIx ?
	{
		TraceDriver ("Qfvi: Isn't QFVIx, Transient Detect not supported for this type of QFVI");
		return STISTATUS_ERROR;
	}

	const char* connection = GetInterconnectModeP0(slot, pin);
	int channels = GetNumberOfInterconnectChannels(connection);

	if (pin != GetMasterChannelP0(slot, pin))
	{
		TraceDriver ("Qfvi: DisableTransientDetect : Supplied channel is not a master channel for a ganged configuration");
		return STISTATUS_ERROR;
	}

	if (channels < 1 || channels > QFVIX_PINS || (pin + channels) > QFVIX_PINS)
	{
		TraceDriver ("Qfvi: Number of interconnect channels is wrong");
		return STISTATUS_ERROR;
	}

	UINT mask = (GetInterconnectChannelMaskP0(connection, pin) >> pin);
	return QfviDisableTransientDetect(slot, pin, channels, mask);
}

// End of Transient Detect section


STISTATUS StiQfvi::UseCalibrationBus (UINT slot)
{
	slot = TranslateSlot(slot);
	if (slot==INVALIDSLOT)
		return STISTATUS_ERROR;
	
	return QfviUseCalibrationBus(slot);
}

C_DRIVER_API IDRIVERS_API STISTATUS QfviSetForceGain     (UINT slot, UINT pin, QFVI_RANGES range, double gain);
C_DRIVER_API IDRIVERS_API STISTATUS QfviSetForceOffset   (UINT slot, UINT pin, QFVI_RANGES range, double offset);
C_DRIVER_API IDRIVERS_API STISTATUS QfviSetMeasureGain   (UINT slot, UINT pin, QFVI_RANGES range, double gain);
C_DRIVER_API IDRIVERS_API STISTATUS QfviSetMeasureOffset (UINT slot, UINT pin, QFVI_RANGES range, double offset);
C_DRIVER_API IDRIVERS_API STISTATUS QfviSetTransientHighDetectGain  (UINT slot, UINT pin, QFVI_RANGES range, double gain);
C_DRIVER_API IDRIVERS_API STISTATUS QfviSetTransientHighDetectOffset(UINT slot, UINT pin, QFVI_RANGES range, double offset);
C_DRIVER_API IDRIVERS_API STISTATUS QfviSetTransientLowDetectGain    (UINT slot, UINT pin, QFVI_RANGES range, double gain);
C_DRIVER_API IDRIVERS_API STISTATUS QfviSetTransientLowDetectOffset  (UINT slot, UINT pin, QFVI_RANGES range, double offset);


STISTATUS StiQfvi::SetForceGain     (UINT slot, UINT pin, QFVI_RANGES range, double gain)
{
	slot = TranslateSlot(slot);
	pin = TranslatePin(slot,pin);

	if (slot==INVALIDSLOT || pin==INVALIDPIN)
		return STISTATUS_ERROR;

	const char* connection = GetInterconnectModeP0(slot,pin);
	int channels = GetNumberOfInterconnectChannels(connection);
	if (channels>1) 
		return STISTATUS_ERROR;
	else
		return QfviSetForceGain     (slot, pin, range, gain);
}

STISTATUS StiQfvi::SetForceOffset   (UINT slot, UINT pin, QFVI_RANGES range, double offset)
{
	slot = TranslateSlot(slot);
	pin = TranslatePin(slot,pin);

	if (slot==INVALIDSLOT || pin==INVALIDPIN)
		return STISTATUS_ERROR;

	const char* connection = GetInterconnectModeP0(slot,pin);
	int channels = GetNumberOfInterconnectChannels(connection);
	if (channels>1) 
		return STISTATUS_ERROR;
	else
		return QfviSetForceOffset (slot, pin, range, offset);
}

STISTATUS StiQfvi::SetMeasureGain   (UINT slot, UINT pin, QFVI_RANGES range, double gain)  
{
	slot = TranslateSlot(slot);
	pin = TranslatePin(slot,pin);

	if (slot==INVALIDSLOT || pin==INVALIDPIN)
		return STISTATUS_ERROR;

	const char* connection = GetInterconnectModeP0(slot,pin);
	int channels = GetNumberOfInterconnectChannels(connection);
	if (channels>1) 
		return STISTATUS_ERROR;
	else
		return QfviSetMeasureGain (slot, pin, range, gain);
}

STISTATUS StiQfvi::SetMeasureOffset (UINT slot, UINT pin, QFVI_RANGES range, double offset)
{
	slot = TranslateSlot(slot);
	pin = TranslatePin(slot,pin);

	if (slot==INVALIDSLOT || pin==INVALIDPIN)
		return STISTATUS_ERROR;

	const char* connection = GetInterconnectModeP0(slot,pin);
	int channels = GetNumberOfInterconnectChannels(connection);
	if (channels>1) 
		return STISTATUS_ERROR;
	else
		return QfviSetMeasureOffset (slot, pin, range, offset);
}

STISTATUS StiQfvi::SetTransientDetectHighGain (UINT slot, UINT pin, QFVI_RANGES range, double gain)
{
	slot = TranslateSlot(slot);
	pin = TranslatePin(slot,pin);

	if (slot==INVALIDSLOT || pin==INVALIDPIN)
		return STISTATUS_ERROR;

	const char* connection = GetInterconnectModeP0(slot,pin);
	int channels = GetNumberOfInterconnectChannels(connection);
	if (channels>1)
		return STISTATUS_ERROR;
	else
		return QfviSetTransientDetectHighGain     (slot, pin, range, gain);
}

STISTATUS StiQfvi::SetTransientDetectHighOffset (UINT slot, UINT pin, QFVI_RANGES range, double offset)
{
	slot = TranslateSlot(slot);
	pin = TranslatePin(slot,pin);

	if (slot==INVALIDSLOT || pin==INVALIDPIN)
		return STISTATUS_ERROR;

	const char* connection = GetInterconnectModeP0(slot,pin);
	int channels = GetNumberOfInterconnectChannels(connection);
	if (channels>1)
		return STISTATUS_ERROR;
	else
		return QfviSetTransientDetectHighOffset (slot, pin, range, offset);
}

STISTATUS StiQfvi::SetTransientDetectLowGain (UINT slot, UINT pin, QFVI_RANGES range, double gain)
{
	slot = TranslateSlot(slot);
	pin = TranslatePin(slot,pin);

	if (slot==INVALIDSLOT || pin==INVALIDPIN)
		return STISTATUS_ERROR;

	const char* connection = GetInterconnectModeP0(slot,pin);
	int channels = GetNumberOfInterconnectChannels(connection);
	if (channels>1)
		return STISTATUS_ERROR;
	else
		return QfviSetTransientDetectLowGain     (slot, pin, range, gain);
}

STISTATUS StiQfvi::SetTransientDetectLowOffset (UINT slot, UINT pin, QFVI_RANGES range, double offset)
{
	slot = TranslateSlot(slot);
	pin = TranslatePin(slot,pin);

	if (slot==INVALIDSLOT || pin==INVALIDPIN)
		return STISTATUS_ERROR;

	const char* connection = GetInterconnectModeP0(slot,pin);
	int channels = GetNumberOfInterconnectChannels(connection);
	if (channels>1)
		return STISTATUS_ERROR;
	else
		return QfviSetTransientDetectLowOffset (slot, pin, range, offset);
}

STISTATUS StiQfvi::SetPowerSupplyGain (UINT slot, UINT pin, QFVI_POWER_RAIL rail, double gain)
{
	slot = TranslateSlot(slot);
	pin = TranslatePin(slot,pin);

	if (slot==INVALIDSLOT || pin==INVALIDPIN)
		return STISTATUS_ERROR;

	const char* connection = GetInterconnectModeP0(slot,pin);
	int channels = GetNumberOfInterconnectChannels(connection);
	if (channels>1) 
		return STISTATUS_ERROR;
	else
		return QfviSetPowerSupplyGain (slot, pin, rail, gain);
}

STISTATUS StiQfvi::SetPowerSupplyOffset (UINT slot, UINT pin, QFVI_POWER_RAIL rail, double offset)
{
	slot = TranslateSlot(slot);
	pin = TranslatePin(slot,pin);

	if (slot==INVALIDSLOT || pin==INVALIDPIN)
		return STISTATUS_ERROR;

	const char* connection = GetInterconnectModeP0(slot,pin);
	int channels = GetNumberOfInterconnectChannels(connection);
	if (channels>1) 
		return STISTATUS_ERROR;
	else
		return QfviSetPowerSupplyOffset (slot, pin, rail, offset);
}

double StiQfvi::GetPowerSupplyProgrammedVoltage (UINT slot, UINT pin, QFVI_POWER_RAIL rail)
{
	slot = TranslateSlot(slot);
	pin = TranslatePin(slot,pin);

	if (slot==INVALIDSLOT || pin==INVALIDPIN)
		return 0.0;

	const char* connection = GetInterconnectModeP0(slot,pin);
	int channels = GetNumberOfInterconnectChannels(connection);
	if (channels>1) 
		return TR_NO_FLOAT;
	else
		return QfviGetPowerSupplyProgrammedVoltage (slot, pin, rail);
}

QFVI_POWER_RAIL StiQfvi::GetPowerSupplyProgrammedMode (UINT slot, UINT pin)
{
	slot = TranslateSlot(slot);
	pin = TranslatePin(slot,pin);

	if (slot==INVALIDSLOT || pin==INVALIDPIN)
		return QFVI_RAIL_ZERO;

	const char* connection = GetInterconnectModeP0(slot,pin);
	int channels = GetNumberOfInterconnectChannels(connection);
	if (channels>1) 
		return QFVI_RAIL_ZERO;
	else
		return QfviGetPowerSupplyProgrammedMode (slot, pin);
}


/*
STISTATUS StiQfvi::SetLowZOffset    (UINT slot, UINT pin, double range, STEPREG offset)
{
	return STISTATUS_OK;
}

STISTATUS StiQfvi::SetHighZOffset   (UINT slot, UINT pin, double range, STEPREG offset)
{
	return STISTATUS_OK;
}
*/

STISTATUS StiQfvi::SetBandWidth	   (UINT slot, UINT pin, double bandWidth, double gain)
{
	slot = TranslateSlot(slot);
	pin = TranslatePin(slot,pin);

	if (slot==INVALIDSLOT || pin==INVALIDPIN)
		return STISTATUS_ERROR;

	STISTATUS status = STISTATUS_OK;
	const char* connection = GetInterconnectModeP0(slot,pin);
//	int channels = GetNumberOfInterconnectChannels(connection);
//	int firstChannel = pin - GetInterconnectChannelNumberP0(slot, pin);
//	if (firstChannel != pin)
    if (pin != GetMasterChannelP0(slot, pin))
	{
		TraceDriver ("Qfvi: SetBandWidth : Supplied channel is not a master channel for a ganged configuration");
		return STISTATUS_ERROR;
	}
    UINT mask = (GetInterconnectChannelMaskP0(connection, pin) >> pin);
	for (int chan = pin; mask; mask >>= 1, chan++)
	{
		if (mask & 1)
		{
			STISTATUS t = QfviSetBandWidth(slot,chan,bandWidth, gain);
			status=max(status, t);
		}
	}
//	for (int i=0;i<channels;i++)
//	{
//		STISTATUS t = QfviSetBandWidth(slot,firstChannel+i,bandWidth, gain);
//		status=max(status, t);
//	}

	return status;
}

STISTATUS StiQfvi::SetCompensation  (UINT slot, UINT pin, double capLoad)
{
	return STISTATUS_OK;
}

STISTATUS StiQfvi::SetCompensationParams  (UINT slot, UINT pin, double range, double gain, double timeconstant)
{
	return STISTATUS_OK;
}

int    	  StiQfvi::ReadSampleCount       	(UINT slot, UINT pin)
{
	slot = TranslateSlot(slot);
	pin = TranslatePin(slot,pin);


	if (slot==INVALIDSLOT || pin==INVALIDPIN)
		return 0;

	int count=32767;
	const char* connection = GetInterconnectModeP0(slot,pin);
	int channels = GetNumberOfInterconnectChannels(connection);
//	int firstChannel = pin - GetInterconnectChannelNumberP0(slot, pin);
//	if (firstChannel != pin)
    if (pin != GetMasterChannelP0(slot, pin))
	{
		TraceDriver ("Qfvi: SetCompensationParams : Supplied channel is not a master channel for a ganged configuration");
		return 0;
	}

	StiQfviBoard* testHeadBoard = QfviGetTestHeadBoard (slot);
	QFVI_CHANNEL_MODE measMode = testHeadBoard->GetShadow().GetChannel(pin).m_measureMode;

    UINT mask = (GetInterconnectChannelMaskP0(connection, pin) >> pin);
    int i=0;
	for (int chan = pin; mask; mask >>= 1, chan++, i++)
	{
		if (mask & 1)
		{
	   		if (GetChannelMeasureMultiplierP0 (pin,connection, measMode, i % channels) != 0.0)
				count=min(count,QfviReadSampleCount(slot, chan));
		}
	}
//	for (int i=0;i<channels;i++)
//   		if (GetChannelMeasureMultiplierP0 (pin,connection, measMode, i) != 0.0)
//			count=min(count,QfviReadSampleCount(slot, firstChannel+i));

	return count;
}

STISTATUS StiQfvi::ClearSampleMemory			(UINT slot, UINT pin)
{                 
	slot = TranslateSlot(slot);
	pin = TranslatePin(slot,pin);


	if (slot==INVALIDSLOT || pin==INVALIDPIN)
		return STISTATUS_ERROR;

	STISTATUS status = STISTATUS_OK;
	const char* connection = GetInterconnectModeP0(slot,pin);
//	int channels = GetNumberOfInterconnectChannels(connection);
//	int firstChannel = pin - GetInterconnectChannelNumberP0(slot, pin);
//	if (firstChannel != pin)
    if (pin != GetMasterChannelP0(slot, pin))
	{
		TraceDriver ("Qfvi: ClearSampleMemory : Supplied channel is not a master channel for a ganged configuration");
		return STISTATUS_ERROR;
	}

    UINT mask = (GetInterconnectChannelMaskP0(connection, pin) >> pin);
    int i=0;
	for (int chan = pin; mask; mask >>= 1, chan++, i++)
	{
		if (mask & 1)
		{
			STISTATUS t = QfviClearSampleMemory(slot, chan);
			status=max(status, t);
		}
	}
//	for (int i=0;i<channels;i++)
//	{
//		STISTATUS t = QfviClearSampleMemory(slot, firstChannel+i);
//		status=max(status, t);
//	}
	return status;
}

////////////////////
// Interconnect mode functions
///////////////////
STISTATUS StiQfvi::SetInterconnectMode  (UINT slot, UINT pin, double vmax, double imax, bool continuous )
{
	char mode[80];

	double  maxCurrent  = QFVI_MAX_CURRENT;
	if ( continuous )
	{
		if ( IsQfvi( slot ) )
		{
			maxCurrent  = 2.5;
		}
		else
		{
			maxCurrent  = 1.5;
		}
	}
	double  maxCurrent2 = maxCurrent * 2;
	double  maxCurrent3 = maxCurrent * 3;
	double  maxCurrent4 = maxCurrent * 4;

	if (imax >= 0)
	{
		if (vmax >= 0 && vmax <= 60)
		{
			if (imax >=0 && imax <= maxCurrent)
				strcpy(mode,"d1i1");  // independent
			else
				if (maxCurrent < imax && imax <= maxCurrent2)
					strcpy(mode, "d1p2i1"); // 1P2
				else
					if (maxCurrent2 < imax && imax <= maxCurrent3)
						strcpy(mode,"d1p3i1"); // 1P2P3
					else
						if (maxCurrent3 < imax && imax <= maxCurrent4)
							strcpy(mode,"d1p4i1"); // 1P2P3P4
						else
							// imax outside of range
							return STISTATUS_ERROR;
		}
		else if (vmax > 60 && vmax <= 120)
		{
			if (imax >=0 && imax <= maxCurrent)
				strcpy(mode, "d1s2i1"); // 1S2
			else if (maxCurrent < imax && imax <= maxCurrent2)
				strcpy(mode, "d1s2p2i1"); // 1P2S3P4
			else
				// vmax outside of range
				return STISTATUS_ERROR;
		}
		else if (vmax > 120 && vmax <= 180)
		{
			if (imax >=0 && imax <= maxCurrent)
				strcpy(mode, "d1s3i1"); // 1S4
			else
				// vmax outside of range
				return STISTATUS_ERROR;
		}
		else if (vmax > 180 && vmax <= 240)
		{
			if (imax >=0 && imax <= maxCurrent)
				strcpy(mode, "d1s4i1"); // 1S4
			else
				// vmax outside of range
				return STISTATUS_ERROR;
		}
		else
			// vmax outside of range
			return STISTATUS_ERROR;
	}
	else
	{
		imax = fabs(imax);
		if (vmax >= 0 && vmax <= 60)
		{
			if (imax >=0 && imax <= maxCurrent)
				strcpy(mode,"d2i1");  // independent
			else
				if (maxCurrent < imax && imax <= maxCurrent2)
					strcpy(mode, "d2p2i1"); // 1P2
				else
					if (maxCurrent2 < imax && imax <= maxCurrent3)
						strcpy(mode,"d2p3i1"); // 1P2P3
					else
						if (maxCurrent3 < imax && imax <= maxCurrent4)
							strcpy(mode,"d2p4i1"); // 1P2P3P4
						else
							// imax outside of range
							return STISTATUS_ERROR;
		}
		else if (vmax > 60 && vmax <= 120)
		{
			if (imax >=0 && imax <= maxCurrent)
				strcpy(mode, "d2s2i1"); // 1S2
			else if (maxCurrent < imax && imax <= maxCurrent2)
				strcpy(mode, "d2s2p2i1"); // 1P2S3P4
			else
				// vmax outside of range
				return STISTATUS_ERROR;
		}
		else if (vmax > 120 && vmax <= 180)
		{
			if (imax >=0 && imax <= maxCurrent)
				strcpy(mode, "d2s3i1"); // 1S4
			else
				// vmax outside of range
				return STISTATUS_ERROR;
		}
		else if (vmax > 180 && vmax <= 240)
		{
			if (imax >=0 && imax <= maxCurrent)
				strcpy(mode, "d2s4i1"); // 1S4
			else
				// vmax outside of range
				return STISTATUS_ERROR;
		}
		else
			// vmax outside of range
			return STISTATUS_ERROR;
	}
	slot = TranslateSlot(slot);
	pin = TranslatePin(slot,pin);

	if (slot==INVALIDSLOT || pin==INVALIDPIN) 
		return STISTATUS_ERROR;

	// any change in interconnect mode requires board reinitialization to a known state
	// this will also switch the board into independent mode
	STISTATUS status = STISTATUS_OK;//BoardInit(slot);	
	// 
	if (status==STISTATUS_OK)
	{
		status = SetInterconnectModeP0(slot, pin, mode); 
	}

#if 0
		printf( "\t\t\t          StiQfvi::SetInterconnectMode( slot %3d, chan %3d, vmax %8.3f, imax %8.3f, cont = %d ) :: mode '%8s'\n", 
					slot, pin, vmax, imax, continuous, mode );
#endif
	UpdateGDTInterconnectShadowP0(slot, pin);
	return status;
}

#if 0
QfviChannelMultiplier StiQfvi::GetChannelForceMultiplier (const char* connection, QFVI_CHANNEL_MODE mode, int channel)
{
	char conn[40];
	QfviChannelMultiplier result;
	result.mode = mode;
	result.multiplier = 1.0;
	result.range = 0; // range 0 - multiply user range by result.multiplier, otherwise change user range to the range supplied

	if (!strcmp(connection,"i1"))
		return result;

	if (strlen(connection)==4)
	{
		ASSERT(connection[3]!='1');
		if (connection[0]=='p')
		{ //current sharing
			if (mode==QFVI_MODE_VOLTAGE)
				return result; // All channels are forcing the same voltage;
			else if (mode==QFVI_MODE_CURRENT)
			{
				// input range will be changed in the user code based on multiplier
				result.multiplier = 1.0/GetNumberOfInterconnectChannels(connection);
				return result;
			}
			else // will use only master channel
			{
				if (channel!=0)
					result.multiplier=0;
				return result;
			}
		}
		else if (connection[0]=='s')
		{	// voltage stacking
			if (mode==QFVI_MODE_VOLTAGE)
			{
				result.multiplier = 1.0/GetNumberOfInterconnectChannels(connection);
				return result;
			}
			else if (mode==QFVI_MODE_CURRENT)
			{
				if (channel==0) {
					return result;
				}
				else {
					// All slave channel will force 0 volts on 2.5 volt range
					result.multiplier = 0;
					result.mode = QFVI_MODE_VOLTAGE;
					result.range = 2.5;
					return result;
				}
			}
			else // will use only master channel
			{
				if (channel!=0)
					result.multiplier=0;
				return result;
			}
		}
		else
		{
			result.multiplier = 0;
			return result;
		}
	}
	else if (strlen(connection) == 6)
	{
		// s2p2i1 not supported
		strncpy(conn, connection, 2);
		conn[2] = 'i';
		conn[3] = '1';
		conn[4] = '\0';

		int c=atoi(connection+3);
		if (c != 0)
		{
			QfviChannelMultiplier tempMulti;

			tempMulti = GetChannelForceMultiplier(conn, mode, channel / c);
			strncpy(conn, connection+2, 2);
			conn[4] = '\0';
			result = GetChannelForceMultiplier(conn, tempMulti.mode, channel % c);
			result.multiplier *= tempMulti.multiplier;
			if (tempMulti.range != 0)
				if (result.range == 0)
					result.range = tempMulti.range * result.multiplier;
		}
		return result;
	}
	else
		// s2p2i1 not supported
	{
		result.multiplier = 0;
		return result;
	}
}

double  StiQfvi::GetChannelClampsMultiplier (const char* connection, QFVI_CHANNEL_MODE mode, int interconnectChannel)
//! Voltage clamps for current mode, current clamps for voltage mode
{
	char conn[40];
	if (!strcmp(connection,"i1"))
		return 1.0;
	if (strlen(connection)==4)
	{
		ASSERT(connection[3]!='1');
		if (connection[0]=='p')
		{ //current sharing
			if (mode==QFVI_MODE_VOLTAGE) {
					return 1.0/GetNumberOfInterconnectChannels(connection);
			}
			else if (mode==QFVI_MODE_CURRENT)
				return 1.0; //GetNumberOfInterconnectChannels(connection);
			else // use only one channel for all other measurements
					return 1.0;
		}
		else if (connection[0]=='s')
		{	// voltage stacking
			if (mode==QFVI_MODE_VOLTAGE) {
				return 1.0;
			}
			else if (mode==QFVI_MODE_CURRENT)
				return 1.0 / GetNumberOfInterconnectChannels(connection);
			else // use only one channel for all other measurements
					return 1.0;
		}
		else
			return 1.0; // Don't know what to do
	}
	else if (strlen(connection) == 6)
	{
		// s2p2i1 not supported
		strncpy(conn, connection, 2);
		conn[2] = 'i';
		conn[3] = '1';
		conn[4] = '\0';

		int c=atoi(connection+3);
		if (c != 0)
		{
			double tempClamp, result;

			tempClamp = GetChannelClampsMultiplier(conn, mode, interconnectChannel / c);
			strncpy(conn, connection+2, 2);
			conn[4] = '\0';
			result = GetChannelClampsMultiplier(conn, mode, interconnectChannel % c);
			result *= tempClamp;
			return result;
		}
		return 1.0; // Don't know what to do
	}
	else
		return 1.0; // Don't know what to do
}

double  StiQfvi::GetChannelMeasureMultiplier (const char* connection, QFVI_CHANNEL_MODE mode, int interconnectChannel)
//! the software will add measured results and multiply each result to measurement multiplier
{
	char conn[40];
	if (!strcmp(connection,"i1"))
		return 1.0;

	if (strlen(connection)==4)
	{
		ASSERT(connection[3]!='1');
		if (connection[0]=='p')
		{ //current sharing
			if (mode==QFVI_MODE_VOLTAGE) {
				if (interconnectChannel==0)
					return 1.0;
				else
					return 0.0;
			}
			else if (mode==QFVI_MODE_CURRENT)
				return 1.0; //GetNumberOfInterconnectChannels(connection);
			else // use only one channel for all other measurements
				if (interconnectChannel==0)
					return 1.0;
				else
					return 0.0;
		}
		else if (connection[0]=='s')
		{	// voltage stacking
			if (mode==QFVI_MODE_CURRENT) {
				if (interconnectChannel==0)
					return 1.0;
				else
					return 0.0;
			}
			else if (mode==QFVI_MODE_VOLTAGE)
				return 1.0; //GetNumberOfInterconnectChannels(connection);
			else // use only one channel for all other measurements
				if (interconnectChannel==0)
					return 1.0;
				else
					return 0.0;
		}
		else
			return 0.0; // error
	}
	else if (strlen(connection) == 6)
	{
		// s2p2i1 not supported
		strncpy(conn, connection, 2);
		conn[2] = 'i';
		conn[3] = '1';
		conn[4] = '\0';

		int c=atoi(connection+3);
		if (c != 0)
		{
			double tempMulti, result;

			tempMulti = GetChannelMeasureMultiplier(conn, mode, interconnectChannel / c);
			strncpy(conn, connection+2, 2);
			conn[4] = '\0';
			result = GetChannelMeasureMultiplier(conn, mode, interconnectChannel % c);
			result *= tempMulti;
			return result;
		}
	}

	return 0.0; // Don't know what to do
}
#endif

QfviChannelMultiplier StiQfvi::GetChannelForceMultiplierP0 (UINT pin, const char* connection, QFVI_CHANNEL_MODE mode, int channel)
{
	char conn[40];
	QfviChannelMultiplier result;
	result.mode = mode;
	result.multiplier = 1.0;
	result.range = 0; // range 0 - multiply user range by result.multiplier, otherwise change user range to the range supplied

#if 0
		printf( "\t\t\t          StiQfvi::GetChannelForceMultiplierP0( pin %3d, conn '%s', mode %d, channel = %d )\n", 
					pin, connection, mode, channel );
#endif

	if (!strcmp(connection,"d1i1"))
		return result;
	if (!strcmp(connection,"d2i1"))
	{
		if (mode==QFVI_MODE_VOLTAGE)
			return result; // All channels are forcing the same voltage;
		else if (mode==QFVI_MODE_CURRENT)
		{
			// input range will be changed in the user code based on multiplier
			result.multiplier = 0.5;
			return result;
		}
		else // will use only master channel
		{
			if (pin >= 4)
				result.multiplier=0;
			return result;
		}
	}

	if (strlen(connection)==6)
	{
		ASSERT(connection[5]!='1');
		if (connection[2]=='p')
		{ //current sharing
			if (mode==QFVI_MODE_VOLTAGE) 
				return result; // All channels are forcing the same voltage;
			else if (mode==QFVI_MODE_CURRENT) 
			{
				// input range will be changed in the user code based on multiplier
				if (connection[1]=='1')
					result.multiplier = 1.0/GetNumberOfInterconnectChannels(connection);
				else if (connection[1]=='2')
					result.multiplier = 0.5/GetNumberOfInterconnectChannels(connection);
				return result;
			}
			else // will use only master channel
			{
				if (channel != 0)
					result.multiplier=0;
				else if (connection[1] == '2' && pin >= 4)
					result.multiplier=0;
				return result;
			}				
		}
		else if (connection[2]=='s')
		{	// voltage stacking
			if (mode==QFVI_MODE_VOLTAGE)
			{
				result.multiplier = 1.0/GetNumberOfInterconnectChannels(connection);
				return result;
			}
			else if (mode==QFVI_MODE_CURRENT) 
			{	
				if (channel==0) {
					if (connection[1]=='2')
						result.multiplier=0.5;
					return result;
				}
				else {
					// All slave channel will force 0 volts on 2.5 volt range
					result.multiplier = 0;
					result.mode = QFVI_MODE_VOLTAGE;
					result.range = 2.5;
					return result;
				}			
			}
			else // will use only master channel
			{
				if (channel != 0)
					result.multiplier=0;
				else if (connection[1] == '2' && pin >= 4)
					result.multiplier=0;
				return result;
			}				
		}
		else
		{
			result.multiplier = 0;
			return result;
		}
	}
	else if (strlen(connection) == 8)
	{
		// s2p2i1 not supported
		strncpy(conn, connection, 4);
		conn[4] = 'i';
		conn[5] = '1';
		conn[6] = '\0';

		int c=atoi(connection+5);
		if (c != 0)
		{
			QfviChannelMultiplier tempMulti;

			tempMulti = GetChannelForceMultiplierP0(pin,conn, mode, channel / c);
			strncpy(conn+2, connection+4, 2);
			conn[6] = '\0';
			result = GetChannelForceMultiplierP0(pin,conn, tempMulti.mode, channel % c);
			result.multiplier *= tempMulti.multiplier;
			if (tempMulti.range != 0)
				if (result.range == 0)
					result.range = tempMulti.range * result.multiplier;
		}
		return result;
	}
	else
		// s2p2i1 not supported
	{
		result.multiplier = 0;
		return result;
	}
}

double  StiQfvi::GetChannelClampsMultiplier (const char* connection, QFVI_CHANNEL_MODE mode, int interconnectChannel)
//! Voltage clamps for current mode, current clamps for voltage mode
{
	char conn[40];

	if (!strcmp(connection,"d1i1"))
		return 1.0;

	if (!strcmp(connection,"d2i1"))
	{
		if (mode==QFVI_MODE_VOLTAGE)
				return 0.5;
		else
			return 1.0;
	}

	if (strlen(connection)==6)
	{
		ASSERT(connection[5] != '1');
		int d=atoi(connection+1);
		if (connection[2]=='p')
		{ //current sharing
			if (mode==QFVI_MODE_VOLTAGE)
				return 1.0/GetNumberOfInterconnectChannels(connection)/d;
			else if (mode==QFVI_MODE_CURRENT) 
				return 1.0; //GetNumberOfInterconnectChannels(connection); 
			else // use only one channel for all other measurements
				return 1.0;
		}
		else if (connection[2]=='s')
		{	// voltage stacking
			if (mode==QFVI_MODE_VOLTAGE)
				return 1.0/d;
			else if (mode==QFVI_MODE_CURRENT) 
				return 1.0 / GetNumberOfInterconnectChannels(connection); 
			else // use only one channel for all other measurements
				return 1.0;
		}
		else
			return 1.0; // Don't know what to do
	}
	else if (strlen(connection) == 8)
	{
		// s2p2i1 not supported
		strncpy(conn, connection, 4);
		conn[4] = 'i';
		conn[5] = '1';
		conn[6] = '\0';

		int c=atoi(connection+5);
		if (c != 0)
		{
			double tempClamp, result;

			tempClamp = GetChannelClampsMultiplier(conn, mode, interconnectChannel / c);
			strncpy(conn+2, connection+4, 2);
			conn[6] = '\0';
			result = GetChannelClampsMultiplier(conn, mode, interconnectChannel % c);
			result *= tempClamp;
			return result;
		}
		return 1.0; // Don't know what to do
	}	
	else
		return 1.0; // Don't know what to do
}

double  StiQfvi::GetChannelMeasureMultiplierP0 (UINT pin, const char* connection, QFVI_CHANNEL_MODE mode, int interconnectChannel)
//! the software will add measured results and multiply each result to measurement multiplier
{
	char conn[40];
	if (!strcmp(connection,"d1i1"))
		return 1.0;
	if (!strcmp(connection,"d2i1"))
	{
		if (mode==QFVI_MODE_CURRENT)
			return 1.0;
		else
		{
			if (pin >= 4)
				return 0.0;
			else
				return 1.0;
		}
	}

	if (strlen(connection)==6)
	{
		ASSERT(connection[5]!='1');
		if (connection[2]=='p')
		{ //current sharing
			if (mode==QFVI_MODE_CURRENT)
				return 1.0; //GetNumberOfInterconnectChannels(connection); 
			else // use only one channel for all other measurements
			{
				if (interconnectChannel != 0)
					return 0.0;
				else if (connection[1] == '2' && pin >= 4)
					return 0.0;
				return 1.0;
			}
		}
		else if (connection[2]=='s')
		{	// voltage stacking
			if (mode==QFVI_MODE_CURRENT) {
				if (interconnectChannel==0) 
					return 1.0;
				else
					return 0.0;
			}
			else if (mode==QFVI_MODE_VOLTAGE) 
				return 1.0; //GetNumberOfInterconnectChannels(connection); 
			else // use only one channel for all other measurements
				if (interconnectChannel==0) 
					return 1.0;
				else
					return 0.0;
		}
		else
			return 0.0; // error
	}
	else if (strlen(connection) == 8)
	{
		// s2p2i1 not supported
		strncpy(conn, connection, 4);
		conn[4] = 'i';
		conn[5] = '1';
		conn[6] = '\0';

		int c=atoi(connection+5);
		if (c != 0)
		{
			double tempMulti, result;

			tempMulti = GetChannelMeasureMultiplierP0(pin, conn, mode, interconnectChannel / c);
			strncpy(conn+2, connection+4, 2);
			conn[6] = '\0';
			result = GetChannelMeasureMultiplierP0(pin, conn, mode, interconnectChannel % c);
			result *= tempMulti;
			return result;
		}
	}	

	return 0.0; // Don't know what to do
}

QfviChannelMultiplier StiQfvi::GetChannelTransientDetectMultiplierP0 (UINT pin, const char* connection, QFVI_CHANNEL_MODE mode, int channel)
{
	char conn[40];
	QfviChannelMultiplier result;
	result.mode = mode;
	result.multiplier = 1.0;
	result.range = 0; // range 0 - multiply user range by result.multiplier, otherwise change user range to the range supplied

#if 0
		printf( "\t\t\t          StiQfvi::GetChannelForceMultiplierP0( pin %3d, conn '%s', mode %d, channel = %d )\n",
					pin, connection, mode, channel );
#endif

	if (!strcmp(connection,"d1i1"))
		return result;
	if (!strcmp(connection,"d2i1"))
	{
		if (mode==QFVI_MODE_VOLTAGE)
			return result; // All channels are forcing the same voltage;
		else if (mode==QFVI_MODE_CURRENT)
		{
			// input range will be changed in the user code based on multiplier
			result.multiplier = 0.5;
			return result;
		}
		else // will use only master channel
		{
			if (pin >= 4)
				result.multiplier=0;
			return result;
		}
	}

	if (strlen(connection)==6)
	{
		ASSERT(connection[5]!='1');
		if (connection[2]=='p')
		{ //current sharing
			if (mode==QFVI_MODE_VOLTAGE)
				return result; // All channels are forcing the same voltage;
			else if (mode==QFVI_MODE_CURRENT)
			{
				// input range will be changed in the user code based on multiplier
				if (connection[1]=='1')
					result.multiplier = 1.0/GetNumberOfInterconnectChannels(connection);
				else if (connection[1]=='2')
					result.multiplier = 0.5/GetNumberOfInterconnectChannels(connection);
				return result;
			}
			else // will use only master channel
			{
				if (channel != 0)
					result.multiplier=0;
				else if (connection[1] == '2' && pin >= 4)
					result.multiplier=0;
				return result;
			}
		}
		else if (connection[2]=='s')
		{	// voltage stacking
			if (mode==QFVI_MODE_VOLTAGE)
			{
				result.multiplier = 1.0/GetNumberOfInterconnectChannels(connection);
				return result;
			}
			else if (mode==QFVI_MODE_CURRENT)
			{
				if (connection[1]=='2')
					result.multiplier=0.5;
				return result;
			}
			else // will use only master channel
			{
				if (channel != 0)
					result.multiplier=0;
				else if (connection[1] == '2' && pin >= 4)
					result.multiplier=0;
				return result;
			}
		}
		else
		{
			result.multiplier = 0;
			return result;
		}
	}
	else if (strlen(connection) == 8)
	{
		// s2p2i1 not supported
		strncpy(conn, connection, 4);
		conn[4] = 'i';
		conn[5] = '1';
		conn[6] = '\0';

		int c=atoi(connection+5);
		if (c != 0)
		{
			QfviChannelMultiplier tempMulti;

			tempMulti = GetChannelTransientDetectMultiplierP0(pin,conn, mode, channel / c);
			strncpy(conn+2, connection+4, 2);
			conn[6] = '\0';
			result = GetChannelTransientDetectMultiplierP0(pin,conn, tempMulti.mode, channel % c);
			result.multiplier *= tempMulti.multiplier;
			if (tempMulti.range != 0)
				if (result.range == 0)
					result.range = tempMulti.range * result.multiplier;
		}
		return result;
	}
	else
		// s2p2i1 not supported
	{
		result.multiplier = 0;
		return result;
	}
}

UINT StiQfvi::GetNumberOfInterconnectChannels(const char* connection) //!returns the number on channels in the connection
{
	int numChannels =1;
	int c;
	ASSERT(connection);
	for (UINT i=3;i<=strlen(connection);i+=2) {
		c=atoi(connection+i);
		numChannels*=c;
	}
	ASSERT(numChannels!=0);
	return numChannels;
}

const char * StiQfvi::GetInterconnectModeP0 (UINT slot, UINT pin)
{
	QfviHardwareStatus *hs = NULL;
	StiQfviBoard       *board = NULL; 

	board = GetBoard(slot);
	ASSERT(board);
	hs = board->GetHs();
	ASSERT(hs);
	return hs->channelStatus[pin].m_interconnectMode;
}

STISTATUS StiQfvi::SetInterconnectModeP0  (UINT slot, UINT pin, const char* mode)
{
	QfviHardwareStatus *hs = NULL;
	StiQfviBoard       *board = NULL; 

	//
	// const char* indMode = "i1";

	board = GetBoard(slot);
	if (board && mode)
	{
		hs = board->GetHs();
		if(hs && strlen(mode)<40)
		{
			if (!strcmp(mode, "d1i1"))
			{
				const char* oldConnection = GetInterconnectModeP0(slot,pin);
				int master = GetMasterChannelP0(slot,pin);
				int numChannels =  GetNumberOfInterconnectChannels(oldConnection);
				bool isOldMode_d2 = false;
				if (master == -1) // not initialized
				{
					master = pin;
					numChannels = 1;
				}
				else
				{
					if (strlen(oldConnection) >= 4)
						isOldMode_d2 = (oldConnection[1] == '2');
				}
				for (int chan = master; chan < master+numChannels;chan++)
					board->ShadowInterconnectMode(chan, mode, chan, 0, 0);

				if (isOldMode_d2 && master < 4)
					for (int chan = master+4; chan < master+numChannels+4;chan++)
						board->ShadowInterconnectMode(chan, mode, chan, 0, 0);

				return STISTATUS_OK;
			}
			else if (!strcmp(mode, "d2i1") && (pin < 4))
			{
				const char* oldConnection = GetInterconnectModeP0(slot,pin);
				int master = GetMasterChannelP0(slot,pin);
				int numChannels =  GetNumberOfInterconnectChannels(oldConnection);
				bool isOldMode_d2 = false;
				if (master == -1) // not initialized
				{
					master = pin;
					numChannels = 1;
				}
				else
				{
					if (strlen(oldConnection) >= 4)
						isOldMode_d2 = (oldConnection[1] == '2');
				}
				for (int chan = master; chan < master+numChannels;chan++)
					board->ShadowInterconnectMode(chan, mode, chan, 0, 0);

				if (isOldMode_d2 && master < 4)
					for (int chan = master+4; chan < master+numChannels+4;chan++)
						board->ShadowInterconnectMode(chan, mode, chan, 0, 0);
				board->ShadowInterconnectMode(pin+4, mode, pin, pin, 0);

				return STISTATUS_OK;
			}
			else if (strlen(mode)==6 || strlen(mode)==8) {
//				char connType = mode[0];
				int numChannels = GetNumberOfInterconnectChannels(mode);

				if (mode[1] == '2' && pin % numChannels)
					return STISTATUS_ERROR; // this channel can't be master
				if (mode[1] == '1' && (pin % 4) % numChannels)
					return STISTATUS_ERROR; // this channel can't be master

				UINT newMask = GetInterconnectChannelMaskP0(mode, pin);
				UINT oldMask = 0;
				UINT chan = pin;
				for (UINT mask = newMask >> pin;  mask; mask = mask >> 1, chan++)
				{
					if (mask & 1)
					{
						const char* oldConnection = GetInterconnectModeP0(slot, chan);
						oldMask |= GetInterconnectChannelMaskP0(oldConnection, chan);
					}
				}

				board->ShadowInterconnectMode(pin, mode, pin, pin, 0);
				for (int i=1;i<numChannels;i++) 
					board->ShadowInterconnectMode(pin+i, mode, pin, pin, i);
				if (mode[1] == '2' && pin < 4)
					for (int i=0;i<numChannels;i++)
						board->ShadowInterconnectMode(pin+i+4, mode, pin, pin, i);

				// remaining channels become independent
				oldMask &= (~newMask & 0xff);
				for (chan = 0; oldMask; oldMask = oldMask >> 1)
				{
					if (oldMask & 1)
						board->ShadowInterconnectMode(chan, "d1i1", chan, 0, 0);
				}
				return STISTATUS_OK;
			}
			else
				return STISTATUS_ERROR; // not implemented
		}
    }
	return STISTATUS_ERROR;
}

UINT StiQfvi::GetMasterChannelP0(UINT slot, UINT pin)
{
	const char* connection = GetInterconnectModeP0(slot,pin);
	UINT firstChannel = pin - GetInterconnectChannelNumberP0(slot, pin);

#if 0
	printf( "\t\t\t  #####   StiQfvi::GetMasterChannelP0( sl %3d, pin %3d ) : first Chan %3d  :: conn '%8s'\n",
			slot, pin, firstChannel, connection );
#endif

	if (connection[1] == '1')
		return firstChannel;
	else
		return (firstChannel % 4);
//	QfviHardwareStatus *hs = NULL;
//	StiQfviBoard       *board = NULL;
//
//	board = GetBoard(slot);
//	if (board)
//	{
//		hs = board->GetHs();
//		if(hs)
//			return hs->channelStatus[pin].m_masterChannel;
//	}
//	return 0;
}

UINT StiQfvi::GetInterconnectChannelNumberP0(UINT slot, UINT pin)
{
	QfviHardwareStatus *hs = NULL;
	StiQfviBoard       *board = NULL; 

	board = GetBoard(slot);
	if (board)
	{
		hs = board->GetHs();
		if(hs)
			return hs->channelStatus[pin].m_interconnectChannelNumber;
	}
	return 0;
}

// returns 8-bit mask represented interconnected channels for the given connection,
// or 1 << pin for illegal connection
UINT StiQfvi::GetInterconnectChannelMaskP0(const char* connection, UINT pin)
{
	UINT mask = 1 << pin;
	if (strlen(connection) < 40)
	{
		if (!strcmp(connection, "d1i1"))
			mask = 1 << pin;
		else if (!strcmp(connection, "d1p2i1") || !strcmp(connection, "d1s2i1"))
			mask = 3 << ((pin/2)*2);
		else if (!strcmp(connection, "d1p3i1") || !strcmp(connection, "d1s3i1"))
			mask = 7 << ((pin/4)*4);
		else if (!strcmp(connection, "d1p4i1") || !strcmp(connection, "d1s4i1") || !strcmp(connection, "d1s2p2i1"))
			mask = 0xf << ((pin/4)*4);
		else if (!strcmp(connection, "d2i1"))
			mask = 0x11 << (pin % 4);
		else if (!strcmp(connection, "d2p2i1") || !strcmp(connection, "d2s2i1"))
			mask = 0x33 << (((pin%4)/2)*2);
		else if (!strcmp(connection, "d2p3i1") || !strcmp(connection, "d2s3i1"))
			mask = 0x77;
		else if (!strcmp(connection, "d2p4i1") || !strcmp(connection, "d2s4i1") || !strcmp(connection, "d2s2p2i1"))
			mask = 0xff;
	}
	return mask;
}

// returns 8-bit mask represented interconnected channels for the given connection,
// or 1 << pin for illegal connection
UINT StiQfvi::GetTDInterconnectChannelMaskP0(const char* connection, UINT slot, UINT pin)
{
	UINT mask = 1 << pin;
	StiQfviBoard* testHeadBoard = QfviGetTestHeadBoard (slot);
	QFVI_CHANNEL_MODE transientVIMode = testHeadBoard->GetShadow().GetChannel(pin).m_TransientVImode;
	if (strlen(connection) < 40)
	{
		if (!strcmp(connection, "d1i1"))
			mask = 1 << pin;
		else if ((transientVIMode == QFVI_MODE_CURRENT) && (!strcmp(connection, "d1s2i1") || !strcmp(connection, "d1s3i1") || !strcmp(connection, "d1s4i1")))
			mask = 1 << pin;
		else if (!strcmp(connection, "d1p2i1") || !strcmp(connection, "d1s2i1"))
			mask = 3 << ((pin/2)*2);
		else if (!strcmp(connection, "d1p3i1") || !strcmp(connection, "d1s3i1"))
			mask = 7 << ((pin/4)*4);
		else if (!strcmp(connection, "d1p4i1") || !strcmp(connection, "d1s4i1") || !strcmp(connection, "d1s2p2i1"))
			mask = 0xf << ((pin/4)*4);
		else if (!strcmp(connection, "d2i1"))
			mask = 0x11 << (pin % 4);
		else if (!strcmp(connection, "d2p2i1") || !strcmp(connection, "d2s2i1"))
			mask = 0x33 << (((pin%4)/2)*2);
		else if (!strcmp(connection, "d2p3i1") || !strcmp(connection, "d2s3i1"))
			mask = 0x77;
		else if (!strcmp(connection, "d2p4i1") || !strcmp(connection, "d2s4i1") || !strcmp(connection, "d2s2p2i1"))
			mask = 0xff;
	}
	return mask;
}

/////////////
// 
// 
/////


STISTATUS StiQfvi::SetForceM     (UINT * inputSlots, UINT * inputPins, const unsigned short cnt,
                                  QFVI_CHANNEL_MODE channelMode, double* forceCurrent, double* iRange,
										 BOOL* ampMeterCompensation, BOOL* voltageSupplyMode)
// ampMeterCompensation can be NULL
{
	STISTATUS status = STISTATUS_OK;
	int extraChannels = 0;

	if (channelMode != QFVI_MODE_VOLTAGE && channelMode != QFVI_MODE_CURRENT) 
		return STISTATUS_ERROR;

#if 0
	printf( "\t\t  ###########   StiQfvi::SetForceM ( slot %3d, pin %3d, cnt %d, forceVoltage %8.3f, range %8.3f, %s )\n", 
			inputSlots[ 0 ], inputPins[ 0 ], cnt, forceCurrent[ 0 ], iRange[ 0 ], 
			(voltageSupplyMode == NULL)  ? "PULSED" : voltageSupplyMode[ 0 ] ? "CONT" : "PULSED" );
#endif

	// We'll allocate QFVI_MAX_INTERCONNECTED_CHANNELS times more memory for slots and pins structures
	// Given that cnt will usually be in the range of 10 this will not be a problem
	// but will prevent the need to reallocate structures in the case of working in interconnected mode
	UINT *slots = (UINT*) malloc (sizeof(UINT) * cnt * QFVI_MAX_INTERCONNECTED_CHANNELS);
	UINT *pins = (UINT*) malloc (sizeof(UINT) * cnt * QFVI_MAX_INTERCONNECTED_CHANNELS);
	QFVI_CHANNEL_MODE *mode = (QFVI_CHANNEL_MODE*) malloc (sizeof(QFVI_CHANNEL_MODE) * cnt * QFVI_MAX_INTERCONNECTED_CHANNELS);
	QFVI_RANGES* range = (QFVI_RANGES*) malloc (sizeof(QFVI_RANGES) * cnt * QFVI_MAX_INTERCONNECTED_CHANNELS);
	BOOL* compensation = (BOOL*) malloc (sizeof(BOOL) * cnt * QFVI_MAX_INTERCONNECTED_CHANNELS);
	BOOL* supplyMode = (BOOL*) malloc (sizeof(BOOL) * cnt * QFVI_MAX_INTERCONNECTED_CHANNELS);
	double* bandWidth = (double*) malloc (sizeof(double) * cnt * QFVI_MAX_INTERCONNECTED_CHANNELS);
	double* force = (double*) malloc (sizeof(double) * cnt * QFVI_MAX_INTERCONNECTED_CHANNELS);
	BOOL* tdena = (BOOL*) malloc (sizeof(BOOL) * cnt * QFVI_MAX_INTERCONNECTED_CHANNELS);

	if (slots == NULL || pins == NULL || mode == NULL || range == NULL || bandWidth == NULL || compensation == NULL || force == NULL || supplyMode == NULL || tdena == NULL)
	{
		if(slots)        free(slots);
		if(pins)         free(pins);
		if(compensation) free(compensation);
		if(mode)         free(mode);
		if(force)        free(force);
		if(supplyMode)   free(supplyMode); 
		if(range)        free(range);
		if(bandWidth)    free(bandWidth);
		return STISTATUS_ERROR;
	}
	memset (slots, 0, sizeof (UINT) * cnt * QFVI_MAX_INTERCONNECTED_CHANNELS);
	memset (pins, 0, sizeof (UINT) * cnt * QFVI_MAX_INTERCONNECTED_CHANNELS);
	memset (tdena, 0, sizeof (BOOL) * cnt * QFVI_MAX_INTERCONNECTED_CHANNELS);

	int i;

	for (i=0;i<cnt;i++) 
	{
		slots[i]=TranslateSlot(inputSlots[i]);
		pins[i]=TranslatePin(inputSlots[i], inputPins[i]);

		if (slots[i]==INVALIDSLOT || pins[i]==INVALIDPIN) {
			status = STISTATUS_ERROR;
			i=cnt;
			continue;
		}

		const char* connection = GetInterconnectModeP0(slots[i],pins[i]);
		int channels = GetNumberOfInterconnectChannels(connection);
//		int firstChannel = pins[i] - GetInterconnectChannelNumberP0(slots[i], pins[i]);

//		if (firstChannel != pins[i])
	    if (pins[i] != GetMasterChannelP0(slots[i], pins[i]))
		{
			TraceDriver ("Qfvi: SetForceM : Supplied channel is not a master channel for a ganged configuration");
			//TraceDriver ("Error: Attempt to address slave channel.");

			status = STISTATUS_ERROR;                
			i=cnt;
			continue;               
		}

	    double current, chanRange, masterCurrent;
	    QfviChannelMultiplier multiplier;

		int j=0;
		int chan = pins[i];
	    UINT mask = (GetInterconnectChannelMaskP0(connection, pins[i]) >> pins[i]);
		for (chan = pins[i], j=0; mask; mask >>= 1, j++, chan++)
		{
			if (mask & 1)
			{
				multiplier=GetChannelForceMultiplierP0(pins[i],connection,channelMode,j % channels);
				current = forceCurrent[i] * multiplier.multiplier;
				if (j==0)
					masterCurrent = current;
				QFVI_RANGES tmpRange;
				double inputRange;
				if (iRange!=NULL)
					inputRange=iRange[i];
				else
					inputRange = TR_NO_FLOAT;

				if (multiplier.range!=0)
					chanRange=multiplier.range;
				else
					chanRange=inputRange*multiplier.multiplier;
				if (multiplier.mode==QFVI_MODE_CURRENT)
				{
					if (inputRange == TR_NO_FLOAT)
						tmpRange = QFVI_RANGE_AUTO;
					else
						// not 0-based pin!
						tmpRange = GetCurrentRange(slots[i], chan+1, chanRange);
				}
				else if (multiplier.mode==QFVI_MODE_VOLTAGE)
				{
					// This is to deal wil the special situation for voltage stacking
					// Slave channels in FI mode need to force 0 Volts with current clamps opened up
					// to the current being forced on the master channel
					if (channelMode == QFVI_MODE_CURRENT)
						QfviSetIClamps(slots[i], chan, fabs(masterCurrent), -fabs(masterCurrent), QFVI_RANGE_5A);
					else
					{
						// lets check for the case of going to FV from FI
						// in voltage stacking mode
						// In this case we need to reprogram Iclamps on slave channels
						// We can detect this mode as follows:
						// previous stae of the channel was FV and previous state of its master channel was FI

						QfviChannelState& slaveHardwareState = ModChannelHsStateP0(slots[i], chan);
						QFVI_CHANNEL_MODE slaveMode = slaveHardwareState.m_mode;
						QfviChannelState& masterHardwareState = ModChannelHsStateP0(slots[i], GetMasterChannelP0(slots[i], pins[i]));
						QFVI_CHANNEL_MODE masterMode = masterHardwareState.m_mode;

						if (masterMode == QFVI_MODE_CURRENT && slaveMode == QFVI_MODE_VOLTAGE)
							QfviSetIClamps(slots[i], chan, masterHardwareState.m_clampIHiDac, masterHardwareState.m_clampILoDac, masterHardwareState.m_iClampLastRange);
					}


					if (inputRange == TR_NO_FLOAT)
						tmpRange = QFVI_RANGE_AUTO;
					else
						// not 0-based pin!
						tmpRange = GetVoltageRange(slots[i], chan+1, chanRange);
				}
				else
					status = STISTATUS_ERROR;

				UINT tmpCounter = i;
				if (j>0) {
					// lets create additional entry at the end
					// extra optimization can be achieved by inserting the entry after the current one
					extraChannels++;
					tmpCounter = cnt+extraChannels-1;
					slots[tmpCounter]=slots[i];
					pins[tmpCounter]=chan;
				}
				mode[tmpCounter]=multiplier.mode;
				range[tmpCounter]=tmpRange;
				if (ampMeterCompensation)
					compensation[tmpCounter] = ampMeterCompensation[i];
				else
					compensation[tmpCounter] = FALSE;

				if (voltageSupplyMode)
					supplyMode[tmpCounter] = voltageSupplyMode[i];
				else
					supplyMode[tmpCounter] = FALSE;


				bandWidth[tmpCounter] = 0;
				force[tmpCounter] = current;
			}
		}
//	    for (int j=0;j<channels;j++)
//	    {
//			multiplier=GetChannelForceMultiplierP0(pins[i],connection,channelMode,j);
//			current = forceCurrent[i] * multiplier.multiplier;
//                        if (j==0)
//                            masterCurrent = current;
//			QFVI_RANGES tmpRange;
//			double inputRange;
//			if (iRange!=NULL)
//				inputRange=iRange[i];
//			else
//				inputRange = TR_NO_FLOAT;
//
//			if (multiplier.range!=0)
//				chanRange=multiplier.range;
//			else
//				chanRange=inputRange*multiplier.multiplier;
//			if (multiplier.mode==QFVI_MODE_CURRENT)
//			{
//				if (inputRange == TR_NO_FLOAT)
//					tmpRange = QFVI_RANGE_AUTO;
//				else
//					// not 0-based pin!
//					tmpRange = GetCurrentRange(slots[i], firstChannel+j+1, chanRange);
//			}
//			else if (multiplier.mode==QFVI_MODE_VOLTAGE)
//			{
//                            // This is to deal wil the special situation for voltage stacking
//                            // Slave channels in FI mode need to force 0 Volts with current clamps opened up
//                            // to the current being forced on the master channel
//                            if (channelMode == QFVI_MODE_CURRENT)
//                                QfviSetIClamps(slots[i], firstChannel + j, fabs(masterCurrent), -fabs(masterCurrent), QFVI_RANGE_5A);
//                            else
//                            {
//                                // lets check for the case of going to FV from FI
//                                // in voltage stacking mode
//                                // In this case we need to reprogram Iclamps on slave channels
//                                // We can detect this mode as follows:
//                                // previous stae of the channel was FV and previous state of its master channel was FI
//
//                        	QfviChannelState& slaveHardwareState = ModChannelHsStateP0(slots[i], firstChannel + j);
//                                QFVI_CHANNEL_MODE slaveMode = slaveHardwareState.m_mode;
//                        	QfviChannelState& masterHardwareState = ModChannelHsStateP0(slots[i], firstChannel);
//                                QFVI_CHANNEL_MODE masterMode = masterHardwareState.m_mode;
//
//                                if (masterMode == QFVI_MODE_CURRENT && slaveMode == QFVI_MODE_VOLTAGE)
//                                    QfviSetIClamps(slots[i], firstChannel + j, masterHardwareState.m_clampIHiDac, masterHardwareState.m_clampILoDac, masterHardwareState.m_iClampLastRange);
//                            }
//
//
//			    if (inputRange == TR_NO_FLOAT)
//				tmpRange = QFVI_RANGE_AUTO;
//                            else
//				// not 0-based pin!
//				tmpRange = GetVoltageRange(slots[i], firstChannel+j+1, chanRange);
//			}
//			else
//				status = STISTATUS_ERROR;
//
//			UINT tmpCounter = i;
//			if (j>0) {
//				// lets create additional entry at the end
//				// extra optimization can be achieved by inserting the entry after the current one
//				extraChannels++;
//				tmpCounter = cnt+extraChannels-1;
//				slots[tmpCounter]=slots[i];
//				pins[tmpCounter]=firstChannel+j;
//			}
//                         mode[tmpCounter]=multiplier.mode;
//			range[tmpCounter]=tmpRange;
//			if (ampMeterCompensation)
//				compensation[tmpCounter] = ampMeterCompensation[i];
//			else
//				compensation[tmpCounter] = FALSE;
//
//			if (voltageSupplyMode)
//				supplyMode[tmpCounter] = voltageSupplyMode[i];
//			else
//				supplyMode[tmpCounter] = FALSE;
//
//
//			bandWidth[tmpCounter] = 0;
//			force[tmpCounter] = current;
//		}
	}

	UINT counter = cnt + extraChannels;

	if (status==STISTATUS_OK) 
	{
		QfviDisableTD(slots, pins, counter, mode, force, range, tdena);

		status = QfviForceM(slots, pins, counter, mode, force, range, bandWidth, compensation, supplyMode);

		QfviEnableTD(slots, pins, counter, mode, tdena);

		// update GDT shadow for interconnected channels
		for (UINT i=0; i < counter; i++) 
			UpdateGDTInterconnectShadowP0(slots[i], pins[i]);
	}

	free(slots);
	free(pins);
	free(mode);
	free(force);
	free(range);
	free(bandWidth);
	free(compensation);
	free(supplyMode);
	free(tdena);

	return status;
}



void StiQfvi::UpdateGDTInterconnectShadowP0(UINT slot, UINT pin)
{
	const char* connection = GetInterconnectModeP0(slot,pin);
	int channel = GetInterconnectChannelNumberP0(slot, pin);
	QfviChannelState& hardwareState = ModChannelHsStateP0(slot, pin);
	QFVI_CHANNEL_MODE mode = hardwareState.m_mode;
	QfviChannelMultiplier multiplier = GetChannelForceMultiplierP0(pin,connection ,mode, channel);
	double clampMultiplier = GetChannelClampsMultiplier(connection, mode, channel);
	if ( multiplier.multiplier != 0)
	{
		hardwareState.m_ic_forceDac = hardwareState.m_forceDac / multiplier.multiplier;
		if (multiplier.mode == QFVI_MODE_VOLTAGE)
		{
			hardwareState.m_ic_posRail = hardwareState.m_posRail / multiplier.multiplier;
			hardwareState.m_ic_negRail = hardwareState.m_negRail / multiplier.multiplier;
		}
	}
	else
	{
		hardwareState.m_ic_forceDac = 0;
		if (multiplier.mode == QFVI_MODE_VOLTAGE)
		{	
			hardwareState.m_ic_posRail = hardwareState.m_posRail;
			hardwareState.m_ic_negRail = hardwareState.m_negRail;
		}
	}
	if (clampMultiplier != 0)
	{
		hardwareState.m_ic_clampHiDac = hardwareState.m_clampHiDac / clampMultiplier;
		hardwareState.m_ic_clampLoDac = hardwareState.m_clampLoDac / clampMultiplier;
		hardwareState.m_ic_clampRange = GetRangeFromEnum(hardwareState.m_clampRange) / clampMultiplier; 		
		if (multiplier.mode != QFVI_MODE_VOLTAGE)
		{	
			hardwareState.m_ic_posRail = hardwareState.m_posRail / clampMultiplier;
			hardwareState.m_ic_negRail = hardwareState.m_negRail / clampMultiplier;
		}
	}
	else
	{
		hardwareState.m_ic_clampHiDac = hardwareState.m_clampHiDac;
		hardwareState.m_ic_clampLoDac = hardwareState.m_clampLoDac;
		hardwareState.m_ic_clampRange = GetRangeFromEnum(hardwareState.m_clampRange);
		if (multiplier.mode != QFVI_MODE_VOLTAGE)
		{	
			hardwareState.m_ic_posRail = hardwareState.m_posRail;
			hardwareState.m_ic_negRail = hardwareState.m_negRail;
		}		
	}
	if (multiplier.range == 0 && multiplier.multiplier != 0)
	{
		if (multiplier.multiplier != 0)
			hardwareState.m_ic_range =  GetRangeFromEnum(hardwareState.m_range) / multiplier.multiplier;
		else
			hardwareState.m_ic_range =  GetRangeFromEnum(hardwareState.m_range);
	}
	else
		hardwareState.m_ic_range =  multiplier.range;
	if (hardwareState.m_mode == QFVI_MODE_CURRENT)
		hardwareState.m_ic_currentMeasureRange = hardwareState.m_ic_range;
	else		
		hardwareState.m_ic_currentMeasureRange = hardwareState.m_ic_clampRange;

	double measureMultiplier;
	
	measureMultiplier = 0;
	{
		int ii;
		int numChannels=GetNumberOfInterconnectChannels(connection);
		for (ii=0; ii < numChannels; ii++) 
			measureMultiplier += GetChannelMeasureMultiplierP0(pin, connection, QFVI_MODE_VOLTAGE, ii);
	}
	
	//measureMultiplier = GetChannelMeasureMultiplier (connection, QFVI_MODE_VOLTAGE, channel);
	if ( GetChannelMeasureMultiplierP0 (pin, connection, QFVI_MODE_VOLTAGE, channel) != 0)
	{
		hardwareState.m_ic_lastVoltageMeasure = hardwareState.m_lastVoltageMeasure / measureMultiplier;
		hardwareState.m_ic_measureRange = GetRangeFromEnum(hardwareState.m_measureRange) / measureMultiplier;
		if (hardwareState.m_lastMeasureRange < QFVI_RANGE_5A) 
			hardwareState.m_ic_lastMeasureRange = GetRangeFromEnum(hardwareState.m_lastMeasureRange)  / measureMultiplier;
		hardwareState.m_ic_lastVoltageMeasureRange = GetRangeFromEnum(hardwareState.m_lastVoltageMeasureRange)  / measureMultiplier;
	}
	else
	{
		hardwareState.m_ic_lastVoltageMeasure = hardwareState.m_lastVoltageMeasure;
		hardwareState.m_ic_measureRange = GetRangeFromEnum(hardwareState.m_measureRange);
		if (hardwareState.m_lastMeasureRange < QFVI_RANGE_5A) 
			hardwareState.m_ic_lastMeasureRange = GetRangeFromEnum(hardwareState.m_lastMeasureRange);
		hardwareState.m_ic_lastVoltageMeasureRange = GetRangeFromEnum(hardwareState.m_lastVoltageMeasureRange);
	}
	
	measureMultiplier = 0;
	{
		int ii;
		int numChannels=GetNumberOfInterconnectChannels(connection);
		for (ii=0;ii < numChannels; ii++) 
			measureMultiplier += GetChannelMeasureMultiplierP0(pin, connection, QFVI_MODE_CURRENT, ii);
	}
		
	//measureMultiplier = GetChannelMeasureMultiplier (connection, QFVI_MODE_CURRENT, channel);
	if ( GetChannelMeasureMultiplierP0 (pin, connection, QFVI_MODE_CURRENT, channel) != 0)
	{
		hardwareState.m_ic_lastCurrentMeasure = hardwareState.m_lastCurrentMeasure / measureMultiplier;
		hardwareState.m_ic_lastCurrentMeasureRange = GetRangeFromEnum(hardwareState.m_lastCurrentMeasureRange)  / measureMultiplier;
		if (hardwareState.m_lastMeasureRange >= QFVI_RANGE_5A) 
			hardwareState.m_ic_lastMeasureRange = GetRangeFromEnum(hardwareState.m_lastMeasureRange)  / measureMultiplier;
	}
	else
	{
		hardwareState.m_ic_lastCurrentMeasure = hardwareState.m_lastCurrentMeasure;
		hardwareState.m_ic_lastCurrentMeasureRange = GetRangeFromEnum(hardwareState.m_lastCurrentMeasureRange);
		if (hardwareState.m_lastMeasureRange >= QFVI_RANGE_5A) 
			hardwareState.m_ic_lastMeasureRange = GetRangeFromEnum(hardwareState.m_lastMeasureRange);
	}
}

/////////////////////////////////
const QfviChannelState& StiQfvi::GetChannelHsState (UINT slot, UINT pin)
{
	slot = TranslateSlot(slot);
	pin = TranslatePin(slot,pin);

    return GetChannelHsStateP0(slot, pin);
}

const QfviChannelState& StiQfvi::GetChannelHsStateP0 (UINT slot, UINT pin)
{
	StiQfviBoard* board = QfviGetTestHeadBoard(slot);
    return board->GetShadow().GetChannel(pin);
}


QfviChannelState& StiQfvi::ModChannelHsStateP0 (UINT slot, UINT pin)
{
	StiQfviBoard* board = QfviGetTestHeadBoard(slot);
    return *(board->ModShadow().GetChannelPtr(pin));
}


/////////
// 

#define QFVI_STATE_CHANGED(X) (storedState.X != hardwareState.X)

void StiQfvi::GoToConnect (UINT slot, UINT pin, const QfviChannelState& storedState)
{
    const QfviChannelState& hardwareState = GetChannelHsState(slot, pin);
    if (QFVI_STATE_CHANGED(m_connection))
		Connect(slot, pin , storedState.m_connection);
}

void StiQfvi::GoToGate (UINT slot, UINT pin, const QfviChannelState& storedState)
{
    QfviChannelState& hardwareState = ModChannelHsStateP0(slot, pin-1);
    if (QFVI_STATE_CHANGED(m_gated) ||
		QFVI_STATE_CHANGED(m_gateOffMode))
        if (storedState.m_gated)
            GateOff (slot, pin, storedState.m_gateOffMode);
        else
            GateOn  (slot, pin );

    if (QFVI_STATE_CHANGED(gateOnTime))
    	hardwareState.gateOnTime = storedState.gateOnTime;	       
}

void StiQfvi::GoToPowerRails (UINT slot, UINT pin, const QfviChannelState& storedState)
{
	const QfviChannelState& hardwareState = GetChannelHsState(slot, pin);

	if (QFVI_STATE_CHANGED(m_railAutoMode) ||
		QFVI_STATE_CHANGED(m_ic_posRail) ||
		QFVI_STATE_CHANGED(m_ic_negRail))
	{
		if (storedState.m_railAutoMode) 
			SetPowerRails(slot,pin);
		else
			SetPowerRails (slot, pin, storedState.m_ic_negRail, storedState.m_ic_posRail);
	}
}


void StiQfvi::GoToForce (UINT slot, UINT pin, const QfviChannelState& storedState)
{
    const QfviChannelState& hardwareState = GetChannelHsState(slot, pin);

	if (QFVI_STATE_CHANGED(m_mode) ||
		QFVI_STATE_CHANGED(m_ic_range) ||
		QFVI_STATE_CHANGED(m_bandwidth) ||
		QFVI_STATE_CHANGED(m_ic_forceDac) ||
		QFVI_STATE_CHANGED(m_ampMeterCompensation))
	{
		if (storedState.m_mode == QFVI_MODE_CURRENT) 
			SetCurrent(slot, pin, storedState.m_ic_forceDac, storedState.m_ic_range, storedState.m_ampMeterCompensation);
		else
			SetVoltage(slot, pin, storedState.m_ic_forceDac, storedState.m_ic_range, storedState.m_ampMeterCompensation);

		//if (storedState.m_mode == QFVI_MODE_CURRENT) 
		//	storedState.m_ic_currentMeasureRange = hardwareState.m_ic_range;
	}
}

void StiQfvi::GoToClamps (UINT slot, UINT pin, const QfviChannelState& storedState)
{
    const QfviChannelState& hardwareState = GetChannelHsState(slot, pin);

	if (QFVI_STATE_CHANGED(m_ic_clampRange) || 
		QFVI_STATE_CHANGED(m_ic_clampHiDac) || 
		QFVI_STATE_CHANGED(m_ic_clampLoDac))
	{	
		if (storedState.m_mode == QFVI_MODE_VOLTAGE) 
			SetIClamps(slot, pin, storedState.m_ic_clampHiDac, storedState.m_ic_clampLoDac, storedState.m_ic_clampRange);
		else
			SetVClamps(slot, pin, storedState.m_ic_clampHiDac, storedState.m_ic_clampLoDac, storedState.m_ic_clampRange);
	}
}


void StiQfvi::GoToCompensation (UINT slot, UINT pin, const QfviChannelState& storedState)
{
    const QfviChannelState& hardwareState = GetChannelHsState(slot, pin);
    if (storedState.m_bandwidth != hardwareState.m_bandwidth ||
        storedState.m_loopGain != hardwareState.m_loopGain)
        SetBandWidth(slot, pin, storedState.m_bandwidth,  storedState.m_loopGain);

}



void StiQfvi::GoToSetMeasure (UINT slot, UINT pin, const QfviChannelState& storedState)
{
	const QfviChannelState& hardwareState = GetChannelHsState(slot, pin);

	if (QFVI_STATE_CHANGED(m_measureMode) || 
		QFVI_STATE_CHANGED(m_ic_measureRange) || 
		QFVI_STATE_CHANGED(m_ic_currentMeasureRange) || 
		QFVI_STATE_CHANGED(m_measureFilter))
	{
		if (storedState.m_measureMode == QFVI_MODE_VOLTAGE) 
			SetMeasure(slot, pin, storedState.m_measureMode, static_cast<float>(storedState.m_ic_measureRange), storedState.m_measureFilter);
		else
			SetMeasure(slot, pin, storedState.m_measureMode, static_cast<float>(storedState.m_ic_currentMeasureRange), storedState.m_measureFilter);
	}

}

void StiQfvi::GoToMeasureSetup (UINT slot, UINT pin, const QfviChannelState& storedState)
{
    const QfviChannelState& hardwareState = GetChannelHsState(slot, pin);
    if (storedState.m_measureSetupMode  != hardwareState.m_measureSetupMode || 
        storedState.m_measureSamples    != hardwareState.m_measureSamples   || 
        storedState.m_measurePeriod     != hardwareState.m_measurePeriod    || 
        storedState.m_measureSyncbusLine!= hardwareState.m_measureSyncbusLine)
    {
        MeasureSetup (slot, pin, storedState.m_measureSetupMode, storedState.m_measureSamples, storedState.m_measurePeriod, storedState.m_measureSyncbusLine, TRUE);
    }
}

BOOL StiQfvi::PowerUp (UINT slot, UINT pin, const QfviChannelState& storedState)
{
    const QfviChannelState& hardwareState = GetChannelHsState(slot, pin);
    BOOL powerUp = TRUE;
    if (storedState.m_connection == QFVI_DISCONNECTED && hardwareState.m_connection != QFVI_DISCONNECTED)
        powerUp = FALSE;
    if (! storedState.m_gated && hardwareState.m_gated)
        powerUp = FALSE;
    return powerUp;
}

STISTATUS StiQfvi::GotoStoredState (UINT slot, UINT pin, const QfviChannelState& storedState)
{
    STISTATUS status = STISTATUS_OK;

	if (TranslatePin(slot,pin) != INVALIDPIN)
    {
        if (PowerUp(slot, pin, storedState))
        {   // Turning things on.
			GoToPowerRails  (slot, pin, storedState);
            GoToConnect     (slot, pin, storedState);
            GoToCompensation(slot, pin, storedState);
			GoToClamps      (slot, pin, storedState);
			GoToForce       (slot, pin, storedState);
			GoToGate        (slot, pin, storedState);

            GoToSetMeasure  (slot, pin, storedState);
            GoToMeasureSetup(slot, pin, storedState);
        }
        else
        {   // Turning things off.
			GoToPowerRails  (slot, pin, storedState);
            GoToMeasureSetup(slot, pin, storedState);
			// Force always needs to happen before measure 
			// (otherwise  m_ic_currentMeasureRange will be wrong)
            GoToForce       (slot, pin, storedState); 
            GoToSetMeasure  (slot, pin, storedState);
            GoToGate        (slot, pin, storedState);
            GoToCompensation(slot, pin, storedState);
            GoToConnect     (slot, pin, storedState);
        }
    }
    else
    {
        TraceDriver (LoadIDriverString (IDS_OVIDRIVER_TRACE19));
        status = STISTATUS_ERROR;
    }
    return status;
}

STISTATUS StiQfvi::ChannelInit     (UINT* slots, UINT* pins, UINT cnt)
{
	STISTATUS status = STISTATUS_OK;
	for (UINT i = 0; i < cnt; i++) 
	{
		UINT slot = TranslateSlot(slots[i]);
		UINT pin = TranslatePin(slots[i],pins[i]);

		if (pin == INVALIDPIN)
			continue;

		const char* connection = GetInterconnectModeP0(slot,pin);
//		int channels = GetNumberOfInterconnectChannels(connection);
//		int firstChannel = pin - GetInterconnectChannelNumberP0(slot, pin);
//		if (firstChannel == pin)
	    if (pin == GetMasterChannelP0(slot, pin))
	    {
	        UINT mask = (GetInterconnectChannelMaskP0(connection, pin) >> pin);
	    	for (int chan = pin; mask; mask >>= 1, chan++)
	    	{
	    		if (mask & 1)
	    		{
					STISTATUS t = QfviChannelInit(slot,chan);
					status=max(status, t);
	    		}
	    	}
//			for (int j=0;j<channels;j++)
//			{
//				STISTATUS t = QfviChannelInit(slot,firstChannel+j);
//				status=max(status, t);
//			}
	    }
		UpdateGDTInterconnectShadowP0(slot, pin);
	}
	return status;
}

