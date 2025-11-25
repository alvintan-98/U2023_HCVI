/*
 * Copyright (c) 2000-2002 StepTech Inc.
 * All Rights Reserved
 */

//---------------------------------------------------------------------------
// Qtmu api level for StepTech OEM system.
// 
// This modules essential function is to lookup and translate PinMap
// entries into a multisite list of slot/pin combinations.
//
// PinMaps are specified by name (const char *).
// A straight pass through call is also provided.
//---------------------------------------------------------------------------

#include "Qtmu.h"
#include "QtmuIDriver.h"

extern CHANNEL_MAP  qtmu_map[];

// ========================================================================= 
// ConnectDutPath
// =========================================================================
STISTATUS Qtmu::ConnectDutPath(UINT slot, UINT pin)
{
  return QtmuConnectDutPath(slot, pin);
}

// ========================================================================= 
// ConnectDirectPath
// =========================================================================
STISTATUS Qtmu::ConnectDirectPath(UINT slot, UINT pin, eQtmuFilter Filter, double MinVoltage, double MaxVoltage)
{
  return QtmuConnectDirectPath(slot, pin, Filter, MinVoltage, MaxVoltage);
}

// ========================================================================= 
// ConnectBufferedPath
// =========================================================================
STISTATUS Qtmu::ConnectBufferedPath(UINT slot, UINT pin, eQtmuFilter Filter, double MinVoltage, double MaxVoltage)
{
  return QtmuConnectBufferedPath(slot, pin, Filter, MinVoltage, MaxVoltage);
}

// ========================================================================= 
// DisconnectPath
// =========================================================================
STISTATUS Qtmu::DisconnectPath(UINT slot, UINT pin)
{
  return QtmuDisconnectPath(slot, pin);
}

// ========================================================================= 
// Start
// =========================================================================
STISTATUS Qtmu::Start(UINT slot, UINT pin)
{
  return QtmuStart(slot, pin);
}

// ========================================================================= 
// MeasurementStatus
// =========================================================================
STISTATUS Qtmu::MeasurementStatus(UINT slot, UINT pin, bool *done, int *errorCode)
{
  return QtmuMeasurementStatus(slot, pin, done, errorCode);
}

// ========================================================================= 
// ReadMeasurements
// =========================================================================
STISTATUS Qtmu::ReadMeasurements(UINT slot, UINT pin, unsigned int *num_measurements, unsigned int **events, double **measurements, unsigned int **st0data, unsigned int **td0data)
{
  return QtmuReadMeasurements(slot, pin, num_measurements, events, measurements, st0data, td0data);
}

// ========================================================================= 
// SetRiseMode
// =========================================================================
void Qtmu::SetRiseMode(UINT slot, UINT pin, QtmuRiseParameters *RiseParameters)
{
  QtmuSetRiseMeasurementMode(slot, pin, RiseParameters);
}

// ========================================================================= 
// SetFallMode
// =========================================================================
void Qtmu::SetFallMode(UINT slot, UINT pin, QtmuFallParameters *FallParameters)
{
  QtmuSetFallMeasurementMode(slot, pin, FallParameters);
}

// ========================================================================= 
// SetPeriodMode
// =========================================================================
void Qtmu::SetPeriodMode(UINT slot, UINT pin, QtmuPeriodParameters *PeriodParameters)
{
  QtmuSetPeriodMode(slot, pin, PeriodParameters);
}

// ========================================================================= 
// SetPulseWidthMode
// =========================================================================
void Qtmu::SetPulseWidthMode(UINT slot, UINT pin, QtmuPulseWidthParameters *PulseWidthParameters)
{
  QtmuSetPulseWidthMode(slot, pin, PulseWidthParameters);
}

// ========================================================================= 
// SetDelayMode
// =========================================================================
void Qtmu::SetDelayMode(UINT slot, UINT pin, QtmuDelayParameters *DelayParameters)
{
  QtmuSetDelayMode(slot, pin, DelayParameters);
}

// ========================================================================= 
// SetFrequencyMode
// =========================================================================
void Qtmu::SetFrequencyMode(UINT slot, UINT pin, QtmuFrequencyParameters *FrequencyParameters)
{
  QtmuSetFrequencyMode(slot, pin, FrequencyParameters);
}

// ========================================================================= 
// SetDutyCycleMode
// =========================================================================
void Qtmu::SetDutyCycleMode(UINT slot, UINT pin, QtmuDutyCycleParameters *DutyCycleParameters)
{
  QtmuSetDutyCycleMode(slot, pin, DutyCycleParameters);
}

// ========================================================================= 
// SetTEDMode
// =========================================================================
void Qtmu::SetTEDMode(UINT slot, UINT pin, QtmuTEDParameters *TEDParameters)
{
  QtmuSetTEDMode(slot, pin, TEDParameters);
}

/// ========================================================================= 
// SetArmMode
// =========================================================================
void Qtmu::SetArmMode(UINT slot, UINT pin, QtmuArmParameters *ArmParameters)
{
  QtmuSetArmMode(slot, pin, ArmParameters);
}

// ========================================================================= 
// SetVoh
// =========================================================================
void Qtmu::SetVoh(UINT slot, UINT pin, double voh)
{
  QtmuSetVoh(slot, pin, voh);
}

// ========================================================================= 
// SetVohHyst
// =========================================================================
void Qtmu::SetVohHyst(UINT slot, UINT pin, double voh_hyst)
{
  QtmuSetVohHyst(slot, pin, voh_hyst);
}

// ========================================================================= 
// SetVol
// =========================================================================
void Qtmu::SetVol(UINT slot, UINT pin, double vol)
{
  QtmuSetVol(slot, pin, vol);
}

// ========================================================================= 
// SetVolHyst
// =========================================================================
void Qtmu::SetVolHyst(UINT slot, UINT pin, double vol_hyst)
{
  QtmuSetVolHyst(slot, pin, vol_hyst);
}

// ========================================================================= 
// SetVtrig
// =========================================================================
void Qtmu::SetVtrig(UINT slot, UINT pin, double vtrig)
{
  QtmuSetVtrig(slot, pin, vtrig);
}

// ========================================================================= 
// SetTrigHyst
// =========================================================================
void Qtmu::SetTrigHyst(UINT slot, UINT pin, double trig_hyst)
{
  QtmuSetTrigHyst(slot, pin, trig_hyst);
}

  
// ========================================================================= 
// ConnectCalBusPath
// =========================================================================
STISTATUS Qtmu::ConnectCalBusPath(UINT slot, UINT pin)
{
  return QtmuConnectCalBusPath(slot, pin);
}

// ========================================================================= 
// ConnectCalbusToBackplane
// =========================================================================
STISTATUS Qtmu::ConnectCalbusToBackplane(UINT slot)
{
  return QtmuConnectCalbusToBackplane(slot);
}

// ========================================================================= 
// DisonnectCalbusFromBackplane
// =========================================================================
STISTATUS Qtmu::DisconnectCalbusFromBackplane(UINT slot)
{
  return QtmuDisconnectCalbusFromBackplane(slot);
}

// ========================================================================= 
// SetStartECLDelay
// =========================================================================
STISTATUS Qtmu::SetStartECLDelay(UINT slot, UINT pin, UINT delay)
{
  return QtmuSetStartECLDelay(slot, pin, delay);
}

// ========================================================================= 
// SetStopECLDelay
// =========================================================================
STISTATUS Qtmu::SetStopECLDelay(UINT slot, UINT pin, UINT delay)
{
  return QtmuSetStopECLDelay(slot, pin, delay);
}

// ========================================================================= 
// SetTriggerECLDelay
// =========================================================================
STISTATUS Qtmu::SetTriggerECLDelay(UINT slot, UINT pin, UINT delay)
{
  return QtmuSetTriggerECLDelay(slot, pin, delay);
}

// ========================================================================= 
// SetCalpot
// =========================================================================
STISTATUS Qtmu::SetCalpot(UINT slot, UINT pin, eQtmuCalpotRegister calpot_reg, unsigned char value)
{
  return QtmuSetCalpot(slot, pin, calpot_reg, value);
}

// ========================================================================= 
// SetRegister
// =========================================================================
STISTATUS Qtmu::SetRegister(UINT slot, UINT offset, STEPREG contents)
{
  return QtmuSetRegister(slot, offset, contents);
}

 
STISTATUS Qtmu::SetRegister(UINT slot, UINT offset, unsigned int contents)
{
  return QtmuSetRegister(slot, offset, contents);
}

// ========================================================================= 
// ReadRegister
// =========================================================================
STISTATUS Qtmu::ReadRegister(UINT slot, UINT offset, STEPREG *contents)
{
  return QtmuReadRegister(slot, offset, contents);
}

// 
STISTATUS Qtmu::ReadRegister(UINT slot, UINT offset, unsigned int *contents)
{
  return QtmuReadRegister(slot, offset, contents);
}

// ========================================================================= 
// StartSelfTestWaveform
// =========================================================================
STISTATUS Qtmu::StartSelfTestWaveform(UINT slot, QtmuSelfTestWaveformParameters *WaveformParameters)
{
  if (QtmuSetSelfTestWaveform(slot, WaveformParameters) == STISTATUS_OK) {
    return QtmuStartSelfTestWaveform(slot);
  }

  return STISTATUS_ERROR;
}

// ========================================================================= 
// StopSelfTestWaveform
// =========================================================================
STISTATUS Qtmu::StopSelfTestWaveform(UINT slot)
{
  return QtmuStopSelfTestWaveform(slot);
}

// ========================================================================= 
// SetDebugFlag
// =========================================================================
void Qtmu::SetDebugFlag(UINT flag)
{
  QtmuSetDebugFlag(flag);
}


// Required base class overrides.
// ========================================================================= 
// BoardInit
// =========================================================================

STISTATUS Qtmu::BoardInit (UINT slot)
{
  STISTATUS status;

  status = QtmuBoardInit(slot, false);

  return status;
}


// ========================================================================= 
// IsQtmu
// =========================================================================
BOOL Qtmu::IsQtmu (UINT slot)
{
    if (slot < OEM_TOTAL_SLOTS)
        if (QtmuGetBoard(slot))
            return TRUE; 
    return FALSE;
}

// ========================================================================= 
// IsThis
// =========================================================================
BOOL Qtmu::IsThis (UINT slot)
{
    return IsQtmu(slot);
}

// ========================================================================= 
// Rider board inventory support
// =========================================================================
BOOL Qtmu::DetectRider(UINT slot, UINT rider)
{
    return QtmuDetectRider(slot, rider);
}


STISTATUS Qtmu::ReadRiderEEPromHeader  (UINT slot, StiFlashHeader& eeprom, UINT rider)
{
    return QtmuReadRiderEEPromHeader (slot, eeprom, rider);
}

STEPREG Qtmu::ReadRiderFpgaRev (UINT slot, UINT rider)
{
    return QtmuReadRiderFpgaRev (slot, rider);
}

BOOL Qtmu::InitRiderDtt (UINT slot, UINT rider)
{
    return QtmuInitRiderDtt (slot, rider);
}


STEPREG Qtmu::ReadInterfaceFpgaRev (UINT slot) 
{
    return QtmuReadInterfaceFpgaRev (slot);
}

BOOL Qtmu::IsRiderPresent (UINT slot, UINT rider)
{
    return QtmuIsRiderPresent (slot, rider);
}


STISTATUS Qtmu::ReadData (UINT slot, UINT which_tmu, ULONG numPoints, ULONG* samples, bool diag_mode )

{

    return ReadQtmuData (slot, which_tmu, numPoints, samples, diag_mode);

}

