//--------------------------------------------------------------------------------------------------------------------
//	QtmuIDriver.h
//	Copyright 2006, LTX Corporation, Westwood, MA
//  All Rights Reserved
//
//  Revision history:
//  2006-02-??       cheil      Created.
//--------------------------------------------------------------------------------------------------------------------

#ifndef QtmuIDriver_H
#define QtmuIDriver_H

#include "QtmuBoard.h"
#include "../GIDrivers.h"


#define QTMU_SIGNAL1_A     1  // Channel 1, Start Path
#define QTMU_SIGNAL1_B     2  // Channel 1, Stop Path
#define QTMU_SIGNAL2_A     3  // Channel 2, Start Path
#define QTMU_SIGNAL2_B     4  // Channel 2, Stop Path
#define QTMU_SIGNAL3_A     5  // Channel 3, Start Path
#define QTMU_SIGNAL3_B     6  // Channel 3, Stop Path
#define QTMU_SIGNAL4_A     7  // Channel 4, Start Path
#define QTMU_SIGNAL4_B     8  // Channel 4, Stop Path
#define QTMU_TRIGGER1      9  // Channel 1, Trigger Path
#define QTMU_TRIGGER2     10  // Channel 2, Trigger Path
#define QTMU_TRIGGER3     11  // Channel 3, Trigger Path
#define QTMU_TRIGGER4     12  // Channel 4, Trigger Path

#define QTMU_MAX_BOARDS_PER_SYSTEM       32  //slots 5, 6, 9,10,11,12,13,21 X 4 crates
#define QTMU_MAX_SIGNAL_INPUTS           (QTMU_SIGNAL_INPUTS_PER_BOARD*QTMU_MAX_BOARDS_PER_SYSTEM)
#define QTMU_MAX_TRIGGER_INPUTS          (QTMU_TRIGGER_INPUTS_PER_BOARD*QTMU_MAX_BOARDS_PER_SYSTEM)

#define QTMU_MAX_INPUTS                  (QTMU_MAX_SIGNAL_INPUTS+QTMU_MAX_TRIGGER_INPUTS)

//-----------------------------------------------------------------------------
// Qtmu driver error codes
//-----------------------------------------------------------------------------
#define QTMU_NO_ERROR                            0
#define QTMU_ERROR_VOL_GREATER_THAN_MAX          1
#define QTMU_ERROR_VOL_LESS_THAN_MIN             2
#define QTMU_ERROR_VOH_GREATER_THAN_MAX          3
#define QTMU_ERROR_VOH_LESS_THAN_MIN             4
#define QTMU_ERROR_VTRIG_GREATER_THAN_MAX        5
#define QTMU_ERROR_VTRIG_LESS_THAN_MIN           6
#define QTMU_ERROR_CHANNEL_NOT_CONNECTED         7
#define QTMU_ERROR_MEASUREMENT_MODE_NOT_SELECTED 8
#define QTMU_ERROR_ARM_MODE_NOT_SELECTED         9
#define QTMU_ERROR_MEASURE_MODE_NOT_SELECTED     10
#define QTMU_ERROR_MEASUREMENT_OUT_OF_RANGE      11
#define QTMU_ERROR_INVALID_NUMBER_OF_EDGES       12
#define QTMU_ERROR_INTERNAL_DRIVER_ERROR         1000
#define QTMU_EVENT_DELAY_NOT_VALID         	 20

//-----------------------------------------------------------------------------
// Qtmu primitive level function.
// Each function maps to one instrument actions. such as setting a voltage.
//-----------------------------------------------------------------------------


             IDRIVERS_API STISTATUS    QtmuInitialize                    (UINT slot);
             IDRIVERS_API STISTATUS    QtmuSetRegister                   (UINT slot, UINT offset, unsigned int value);
             IDRIVERS_API STISTATUS    QtmuReadRegister                  (UINT slot, UINT offset, unsigned int *value);
             IDRIVERS_API void         QtmuLoadNominalCalFactors         (UINT slot);
C_DRIVER_API IDRIVERS_API STISTATUS    QtmuBoardInit                     (UINT slot, BOOL memory);
C_DRIVER_API IDRIVERS_API QtmuBoard*   QtmuGetBoard                      (UINT slot);
C_DRIVER_API IDRIVERS_API STISTATUS    QtmuInitialize                    (UINT slot, UINT pin);
C_DRIVER_API IDRIVERS_API STISTATUS    QtmuResetChannel                  (UINT slot, UINT pin);
C_DRIVER_API IDRIVERS_API STISTATUS    QtmuStart                         (UINT slot, UINT pin);
C_DRIVER_API IDRIVERS_API STISTATUS    QtmuConnectDirectPath             (UINT slot, UINT pin, eQtmuFilter Filter, double MinVoltage, double MaxVoltage);
C_DRIVER_API IDRIVERS_API STISTATUS    QtmuConnectBufferedPath           (UINT slot, UINT pin, eQtmuFilter Filter, double MinVoltage, double MaxVoltage);
C_DRIVER_API IDRIVERS_API STISTATUS    QtmuSelectFilter                  (UINT slot, UINT pin, eQtmuFilter Filter);
C_DRIVER_API IDRIVERS_API STISTATUS    QtmuDisconnectPath                (UINT slot, UINT pin);
C_DRIVER_API IDRIVERS_API STISTATUS    QtmuSetRegister                   (UINT slot, UINT offset, STEPREG value);
C_DRIVER_API IDRIVERS_API STISTATUS    QtmuReadRegister                  (UINT slot, UINT offset, STEPREG *value);
C_DRIVER_API IDRIVERS_API STISTATUS    QtmuConnectDutPath                (UINT slot, UINT pin);
C_DRIVER_API IDRIVERS_API STISTATUS    QtmuConnectCalBusPath             (UINT slot, UINT pin);
C_DRIVER_API IDRIVERS_API STISTATUS    QtmuSelectDutInput                (UINT slot, UINT pin);
C_DRIVER_API IDRIVERS_API STISTATUS    QtmuSetCalpot                     (UINT slot, UINT pin, eQtmuCalpotRegister calpot_register, unsigned char value);
C_DRIVER_API IDRIVERS_API STISTATUS    QtmuConnectCalbusToBackplane      (UINT slot);
C_DRIVER_API IDRIVERS_API STISTATUS    QtmuDisconnectCalbusFromBackplane (UINT slot);
C_DRIVER_API IDRIVERS_API STISTATUS    QtmuApplySignalLevels             (UINT slot, UINT pin);
C_DRIVER_API IDRIVERS_API STISTATUS    QtmuApplyTriggerLevels            (UINT slot, UINT pin);
C_DRIVER_API IDRIVERS_API STISTATUS    QtmuApplyArmMode                  (UINT slot, UINT pin);
C_DRIVER_API IDRIVERS_API STISTATUS    QtmuApplyMeasurementMode          (UINT slot, UINT pin);
C_DRIVER_API IDRIVERS_API STISTATUS    QtmuReadMeasurements              (UINT slot, UINT pin, unsigned int *num_measurements, unsigned int **events, double **measurement,
      unsigned int **st0data = 0, unsigned int **td0data = 0);
C_DRIVER_API IDRIVERS_API unsigned int QtmuLevelDACCode                  (UINT slot, UINT pin, eQtmuLevelDAC DAC, double level);
C_DRIVER_API IDRIVERS_API unsigned int QtmuHystDACCode                   (UINT slot, UINT pin, eQtmuLevelDAC DAC, double level);
C_DRIVER_API IDRIVERS_API STISTATUS    QtmuEnableTrigger                 (UINT slot, UINT pin, bool enable);
C_DRIVER_API IDRIVERS_API STISTATUS    QtmuConnectSignalInput            (UINT slot, UINT pin);
C_DRIVER_API IDRIVERS_API STISTATUS    QtmuFlipEdges                     (UINT slot, UINT pin, eQtmuEdge StartEdge, eQtmuEdge StopEdge);
C_DRIVER_API IDRIVERS_API STISTATUS    QtmuMeasurementStatus             (UINT slot, UINT pin, bool *done, int *errorCode = 0);
C_DRIVER_API IDRIVERS_API STISTATUS    QtmuTriggerStatus                 (UINT slot, UINT pin, bool *trig_rec);
C_DRIVER_API IDRIVERS_API STISTATUS    QtmuSetSelfTestWaveform           (UINT slot, QtmuSelfTestWaveformParameters *parameters);
C_DRIVER_API IDRIVERS_API STISTATUS    QtmuStartSelfTestWaveform         (UINT slot);
C_DRIVER_API IDRIVERS_API STISTATUS    QtmuStopSelfTestWaveform          (UINT slot);
C_DRIVER_API IDRIVERS_API void         QtmuLoadNominalCalFactors         (UINT slot, UINT pin);
C_DRIVER_API IDRIVERS_API double       QtmuCalibrateLevel                (UINT slot, UINT pin, eQtmuPath path, eQtmuFilter filter, eQtmuLevelDAC DAC, double  Level);
C_DRIVER_API IDRIVERS_API double       QtmuEdgeTime                      (unsigned int tid, unsigned int restart_count, unsigned int Start_01);
C_DRIVER_API IDRIVERS_API unsigned int QtmuErrorCode                     ();
C_DRIVER_API IDRIVERS_API STISTATUS    QtmuSetTriggerECLDelay            (UINT slot, UINT pin, UINT delay); 
C_DRIVER_API IDRIVERS_API STISTATUS    QtmuSetStartECLDelay              (UINT slot, UINT pin, UINT delay); 
C_DRIVER_API IDRIVERS_API STISTATUS    QtmuSetStopECLDelay               (UINT slot, UINT pin, UINT delay); 
C_DRIVER_API IDRIVERS_API void         QtmuSetDebugFlag                  (UINT flag);
C_DRIVER_API IDRIVERS_API void         QtmuSetVoh                        (UINT slot, UINT pin, double voh);
C_DRIVER_API IDRIVERS_API void         QtmuSetVol                        (UINT slot, UINT pin, double vol);
C_DRIVER_API IDRIVERS_API void         QtmuSetVohHyst                    (UINT slot, UINT pin, double voh_hyst);
C_DRIVER_API IDRIVERS_API void         QtmuSetVolHyst                    (UINT slot, UINT pin, double vol_hyst);
C_DRIVER_API IDRIVERS_API void         QtmuSetVtrig                      (UINT slot, UINT pin, double vtrig);
C_DRIVER_API IDRIVERS_API void         QtmuSetTrigHyst                   (UINT slot, UINT pin, double trig_hyst);
C_DRIVER_API IDRIVERS_API void         QtmuSetRiseMeasurementMode        (UINT slot, UINT pin, QtmuRiseParameters *parameters);
C_DRIVER_API IDRIVERS_API void         QtmuSetFallMeasurementMode        (UINT slot, UINT pin, QtmuFallParameters *parameters);
C_DRIVER_API IDRIVERS_API void         QtmuSetPulseWidthMode             (UINT slot, UINT pin, QtmuPulseWidthParameters *parameters);
C_DRIVER_API IDRIVERS_API void         QtmuSetFrequencyMode              (UINT slot, UINT pin, QtmuFrequencyParameters *parameters);
C_DRIVER_API IDRIVERS_API void         QtmuSetPeriodMode                 (UINT slot, UINT pin, QtmuPeriodParameters *parameters);
C_DRIVER_API IDRIVERS_API void         QtmuSetDutyCycleMode              (UINT slot, UINT pin, QtmuDutyCycleParameters *parameters);
C_DRIVER_API IDRIVERS_API void         QtmuSetDutyCycleMode              (UINT slot, UINT pin, QtmuDutyCycleParameters *parameters);
C_DRIVER_API IDRIVERS_API void         QtmuSetDelayMode                  (UINT slot, UINT pin, QtmuDelayParameters *parameters);
C_DRIVER_API IDRIVERS_API void         QtmuSetTEDMode                    (UINT slot, UINT pin, QtmuTEDParameters *parameters);
C_DRIVER_API IDRIVERS_API void         QtmuSetArmMode                    (UINT slot, UINT pin, QtmuArmParameters *parameters);
C_DRIVER_API IDRIVERS_API QtmuShadow*  Shadow                            (UINT slot);

  // Inventory support for riders
C_DRIVER_API IDRIVERS_API STISTATUS QtmuReadRiderEEPromHeader   (UINT slot, StiFlashHeader& eeprom, UINT rider);
C_DRIVER_API IDRIVERS_API BOOL      QtmuInitRiderDtt            (UINT slot, UINT rider);
C_DRIVER_API IDRIVERS_API BOOL      QtmuDetectRider             (UINT slot, UINT rider);
C_DRIVER_API IDRIVERS_API BOOL      QtmuIsRiderPresent          (UINT slot, UINT rider);
C_DRIVER_API IDRIVERS_API STEPREG   QtmuReadRiderFpgaRev        (UINT slot, UINT rider);
C_DRIVER_API IDRIVERS_API STEPREG   QtmuReadInterfaceFpgaRev    (UINT slot);
C_DRIVER_API IDRIVERS_API STISTATUS QtmuReadComparatorState(UINT slot, UINT pin, UINT* state);
C_DRIVER_API IDRIVERS_API BOOL      IsQtmp                      (UINT slot);


C_DRIVER_API IDRIVERS_API void QtmuSetTrimpot25VCal(UINT slot, UINT pin,  int value);
C_DRIVER_API IDRIVERS_API void QtmuSetTrimpot100VCal(UINT slot, UINT pin,  int value);

//burst read functions
C_DRIVER_API IDRIVERS_API void ReadQtmuBurstLet (UINT slot, UINT which_tmu, ULONG startAddress, ULONG numPoints, USHORT *buffer, bool diag_mode = false);
C_DRIVER_API IDRIVERS_API void ReadQtmuBurstDataRaw (UINT slot, UINT which_tmu, ULONG startAddress, ULONG numPoints, USHORT *buffer , bool diag_mode = false);
C_DRIVER_API IDRIVERS_API STISTATUS ReadQtmuData (UINT slot, UINT which_tmu, ULONG numPoints, ULONG* samples , bool diag_mode = false);
C_DRIVER_API IDRIVERS_API BOOL QtmuGoodForBurst (UINT slot);

C_DRIVER_API IDRIVERS_API BOOL QtmuBurstEnabled (void);
C_DRIVER_API IDRIVERS_API void QtmuEnableBurstRead (void);
C_DRIVER_API IDRIVERS_API void QtmuDisableBurstRead (void);


//GDT

void QtmuDebugMessage(const char *format, ...);
int qtmuConvertPinToChan(int pin);

#ifdef __cplusplus
inline QtmuCalFactors* CalFactors(UINT Slot);
#endif
#endif
