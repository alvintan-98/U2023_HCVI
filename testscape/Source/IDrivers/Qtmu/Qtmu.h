/*
 * Copyright (c) 2000 StepTech Inc.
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

#ifndef Qtmu_H
#define Qtmu_H

#include "../GIDrivers.h"
#include "../IDriver.h"
#include "QtmuBoard.h"

class IDRIVERS_API Qtmu : public StiIDriver
{
public:
  static BOOL      IsQtmu (UINT slot);
  Qtmu() {};
  ~Qtmu() {};
  STISTATUS ConnectDirectPath               (UINT slot, UINT pin, eQtmuFilter Filter, double MinVoltage, double MaxVoltage);
  STISTATUS ConnectBufferedPath             (UINT slot, UINT pin, eQtmuFilter Filter, double MinVoltage, double MaxVoltage);
  STISTATUS ConnectDutPath                  (UINT slot, UINT pin);
  STISTATUS DisconnectPath                  (UINT slot, UINT pin);
  STISTATUS Start                           (UINT slot, UINT pin);
  STISTATUS MeasurementStatus               (UINT slot, UINT pin, bool *done, int *errorCode = NULL);
  STISTATUS ReadMeasurements                (UINT slot, UINT pin, unsigned int *num_measurements, unsigned int **events, double **measurements, unsigned int **st0data = 0, unsigned int **td0data = 0);
  void      SetRiseMode                     (UINT slot, UINT pin, QtmuRiseParameters *RiseParameters);
  void      SetFallMode                     (UINT slot, UINT pin, QtmuFallParameters *FallParameters);
  void      SetPeriodMode                   (UINT slot, UINT pin, QtmuPeriodParameters *PeriodParameters);
  void      SetPulseWidthMode               (UINT slot, UINT pin, QtmuPulseWidthParameters *PulseWidthParameters);
  void      SetDelayMode                    (UINT slot, UINT pin, QtmuDelayParameters *DelayParameters);
  void      SetFrequencyMode                (UINT slot, UINT pin, QtmuFrequencyParameters *FrequencyParameters);
  void      SetDutyCycleMode                (UINT slot, UINT pin, QtmuDutyCycleParameters *DutyCycleParameters);
  void      SetTEDMode                      (UINT slot, UINT pin, QtmuTEDParameters *TEDParameters);
  void      SetArmMode                      (UINT slot, UINT pin, QtmuArmParameters *ArmParameters);
  void      SetVoh                          (UINT slot, UINT pin, double voh);
  void      SetVohHyst                      (UINT slot, UINT pin, double voh_hyst);
  void      SetVol                          (UINT slot, UINT pin, double vol);
  void      SetVolHyst                      (UINT slot, UINT pin, double vol_hyst);
  void      SetVtrig                        (UINT slot, UINT pin, double vtrig);
  void      SetTrigHyst                     (UINT slot, UINT pin, double trig_hyst);
  STISTATUS ConnectCalBusPath               (UINT slot, UINT pin);
  STISTATUS ConnectCalbusToBackplane        (UINT slot);
  STISTATUS DisconnectCalbusFromBackplane   (UINT slot);
  STISTATUS StartSelfTestWaveform           (UINT slot, QtmuSelfTestWaveformParameters *WaveformParameters);
  STISTATUS StopSelfTestWaveform            (UINT slot);
  STISTATUS SetStartECLDelay                (UINT slot, UINT pin, UINT delay); 
  STISTATUS SetStopECLDelay                 (UINT slot, UINT pin, UINT delay); 
  STISTATUS SetTriggerECLDelay              (UINT slot, UINT pin, UINT delay); 
  STISTATUS SetCalpot                       (UINT slot, UINT pin, eQtmuCalpotRegister calpot_reg, unsigned char value);           
  STISTATUS SetRegister                     (UINT slot, UINT offset, STEPREG contents);
  STISTATUS SetRegister                     (UINT slot, UINT offset, unsigned int contents);
  STISTATUS ReadRegister                    (UINT slot, UINT offset, STEPREG *contents);
  STISTATUS ReadRegister                    (UINT slot, UINT offset, unsigned int *contents);
  void      SetDebugFlag                    (UINT flag);
  // Inventory support for riders
  STISTATUS ReadRiderEEPromHeader           (UINT slot, StiFlashHeader& eeprom, UINT rider);
  BOOL      InitRiderDtt                    (UINT slot, UINT rider);
  BOOL      DetectRider                     (UINT slot, UINT rider);
  BOOL      IsRiderPresent                  (UINT slot, UINT rider);
  STEPREG   ReadRiderFpgaRev                (UINT slot, UINT rider);
  STEPREG   ReadInterfaceFpgaRev            (UINT slot);
  // Required overrides.
  STISTATUS BoardInit                       (UINT slot);
  BOOL IsThis                               (UINT slot);
  const char* GetTraceModule (void) {return "Qtmu Driver API";}
  const char* GetTraceId     (void) {return "Qtmu Driver";}
  
    //burst read functions

  STISTATUS ReadData                        (UINT slot, UINT which_tmu, ULONG numPoints, ULONG* samples, bool diag_mode = false);
  
private:
};
 
 
#endif
