//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// VIDiag.h
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// 2010-01-29 klevis
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
#pragma once

#include "../../vi/apps/VI.h"

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// NAMESPACE
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
namespace UTL
{
  //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  // CLASS UTL_VIDIAG
  //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  class UTL_VIDIAG : public UTL_VI
  {
    public:

      // constructor
      UTL_VIDIAG()
      {
      }

      // initialize the board in slot
      static BoolS InitializeSlot(const UnsignedS& Slot);

      // Make internal connections to the voltmeter
      // this needs a token
      static void ConnectVMInternal(const UnsignedS& Slot, const UnsignedS& Channel, const UnsignedS Pos, const UnsignedS Neg);

      // get the serial number
      static StringS GetSerialNumber(const UnsignedS& Slot);

      // initialize the temperature sensors
      static BoolS InitTemperatureSensors(const UnsignedS& Slot, const FloatS& Tmin, const FloatS& Tmax);

      // Measure the bulk supply's programming, monitors, and reference signal
      static void MeasureBulkSupply(const UnsignedS& Slot, FloatS& Vprog, FloatS& Iprog, FloatS& Vmon, FloatS& Imon, FloatS& Reference);

      // power the bulk supply on/off
      static void PowerBulkSupply(const UnsignedS& Slot, const BoolS& On);

      // read the board's temperature sensor
      static FloatS ReadBoardTemperature(const UnsignedS& Slot);

      // read the raw value from the channel dac
      static UnsignedS ReadChannelDACRaw(const UnsignedS& Slot, const UnsignedS& Channel, const BoolS& ISinkDAC);

      // read the channel's temperature sensor
      static FloatS ReadChannelTemperature(const UnsignedS& Slot, const UnsignedS& Channel);

      // returns the value read from the given register.
      static UnsignedS ReadRegister (const UnsignedS& Slot, const UnsignedS& Channel, const UnsignedS& Address);

      // reset one slot, optionally programming current sink
      static void ResetSlot (const UnsignedS& Slot, const BoolS& ProgramISink, const BoolS& ISinkOn);

      // set the limits for temperature alarms
      static void SetAlarmTemperature(const UnsignedS& Slot, const UnsignedS& Channel, const FloatS& Tmin, const FloatS& Tmax);

      // program the bulk supply
      static BoolS SetBulkSupply(const UnsignedS& Slot, const FloatS& Voltage, const FloatS& ILimit);

      // program the calibration ISink
      static BoolS SetCalISink(const UnsignedS& Slot, const FloatS& Value, const FloatS& Range);

      // Set a debug flag
      static void SetDebug (const UnsignedS& Value, const BoolS& On);

      // write the channel dac
      static BoolS WriteChannelDAC(const UnsignedS& Slot, const UnsignedS& Channel, const BoolS& ISinkDAC, const FloatS& Value, const FloatS& Range);

      // write the raw value to the channel dac
      static BoolS WriteChannelDACRaw(const UnsignedS& Slot, const UnsignedS& Channel, const BoolS& ISinkDAC, const UnsignedS& RawValue);

      // writes the given value to the given register.
      static void WriteRegister (const UnsignedS& Slot, const UnsignedS& Channel, const UnsignedS& Address, const UnsignedS& Value);

      // Force a voltage
      static void ForceVChannel(const UnsignedS& Slot, const UnsignedS& Channel, const FloatS& Voltage, const FloatS& Range);

      // Set compensation
      static void SetCompensation(const UnsignedS& Slot, const UnsignedS& Channel, const VI_COMPENSATION_TYPE& CompType);

      // Set bandwidth
      static void SetBandwidthChannel(const UnsignedS& Slot, const UnsignedS& Channel, const FloatS& Bandwidth);

      // Set Threshold
      static BoolS SetEnergyThreshold(const UnsignedS& Slot, const FloatS& Threshold);

      // Wait For Energy
      static BoolS WaitForEnergy(const UnsignedS& Slot, const UnsignedS& Channel, const FloatS& Timeout);

      // Read Energy Level
      static FloatS ReadEnergyLevel(const UnsignedS& Slot, const UnsignedS& Channel);

      // Sets Measure Filter for single slot and single channel
      static void SetMeasureFilterChannel(const UnsignedS& Slot, const UnsignedS& Channel, const VIFilterTypeS& Filter);

      // Sets Measure Filter for multiple slots and channels
      static void SetMeasureFilterChannels(const UnsignedS1D& Slots, const UnsignedS1D& Channels, const VIFilterTypeS& Filter);

      // Sets Measure Voltage for single slot and single channel
      static void SetMeasureVChannel(const UnsignedS& Slot, const UnsignedS& Channel, const FloatS& Range, const UnsignedS& Samples);

      // Sets Measure Current for single slot and single channel
      static void SetMeasureIChannel(const UnsignedS& Slot, const UnsignedS& Channel, const FloatS& Range, const UnsignedS& Samples);

      // Start Measure for single slot and single channel
      static void StartMeasureChannel(const UnsignedS& Slot, const UnsignedS& Channel, const UnsignedS& Samples, const VIMeasureTypeS& MeasType);

      // Start Measure for multiple slots and channels
      static void StartMeasureChannels(const UnsignedS1D& Slots, const UnsignedS1D& Channels, const UnsignedS1D& SamplesArray, const VIMeasureTypeS& MeasType);

      // Wait For Measure on single slot and single channel
      static BoolS WaitForMeasureDone(const UnsignedS& Slot, const UnsignedS& Channel, const VIMeasureTypeS& MeasType, const FloatS& Timeout);

      // Wait For Measure on multiple slots and channels
      static BoolS WaitForMeasureDone(const UnsignedS1D& Slots, const UnsignedS1D& Channels, const VIMeasureTypeS& MeasType, const FloatS& Timeout);

      // ReadMeasureAverage for single slot and single channel
      static FloatS ReadMeasureAverageChannel(const UnsignedS& Slot, const UnsignedS& Channel, const VIMeasureTypeS& MeasType, const UnsignedS& Samples, const FloatS& Range);

      // ReadMeasureSamples for single slot and single channel
      static void ReadMeasureSamplesChannel(const UnsignedS& Slot, const UnsignedS& Channel, const VIMeasureTypeS& MeasType, const UnsignedS& Samples, const FloatS& Range, FloatS1D& Data);

      // read the board's voltage alarms
      static UnsignedS ReadMeasureVoltageAlarms(const UnsignedS& Slot);
      
      //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
      // calibration support
      //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

      // set cal factors 
      static void SetCalFV(const UnsignedS& Slot, const FloatS2D& Gains, const FloatS2D& Offsets);
      static void SetCalMV(const UnsignedS& Slot, const FloatS2D& Gainsp, const FloatS2D& Offsetsp, const FloatS2D& Gainsm, const FloatS2D& Offsetsm);
      static void SetCalMI(const UnsignedS& Slot, const FloatS2D& Gains, const FloatS2D& Offsets);

      // get cal valid
      static BoolS GetCalValidFV(const UnsignedS& Slot);
      static BoolS GetCalValidMV(const UnsignedS& Slot);
      static BoolS GetCalValidMI(const UnsignedS& Slot);

      // set cal valid
      static void SetCalValidFV(const UnsignedS& Slot, const BoolS& Valid);
      static void SetCalValidMV(const UnsignedS& Slot, const BoolS& Valid);
      static void SetCalValidMI(const UnsignedS& Slot, const BoolS& Valid);

      // set and get cal identiification numbers
      static StringS GetCalPartNumber(const UnsignedS& Slot);
      static void SetCalPartNumber(const UnsignedS& Slot, const StringS& pn);
      static StringS GetCalSerialNumber(const UnsignedS& Slot);
      static void SetCalSerialNumber(const UnsignedS&, const StringS& pn);

      // apply cal factors
      static FloatS ApplyCalFactorsFV(const UnsignedS& Slot, const UnsignedS& Channel, const FloatS& Voltage, const FloatS& Range);
      static FloatS ApplyCalFactorsMV(const UnsignedS& Slot, const UnsignedS& Channel, const BoolS& IsSenseP, const FloatS& Voltage, const FloatS& Range);
      static FloatS ApplyCalFactorsMI(const UnsignedS& Slot, const UnsignedS& Channel, const FloatS& Current, const FloatS& Range);

      // cal file read write
      static BoolS WriteCalFile (const UnsignedS& Slot);
      static BoolS ReadCalFile (const UnsignedS& Slot);

      // set and get cal temperature stored in cal file
      static void SetCalBoardTemperature(const UnsignedS& Slot, const FloatS& Temperature);
      static FloatS GetCalBoardTemperature(const UnsignedS& Slot);
      static void SetCalChannelTemperature(const UnsignedS& Slot, const UnsignedS& Channel, const FloatS& Temperature);
      static FloatS GetCalChannelTemperature(const UnsignedS& Slot, const UnsignedS& Channel);

      //Make ppmu measurement with ppmu driver disabled
      static void StartMeasureDCV(const PinML& Pins, const VIMeasureTypeS& type, const VIMeasureModeM& MeasureMode, const FloatM& Range, const UnsignedM& Samples, const FloatM& Delay);
      static void StartMeasureDCV(const PinML& Pins, const VIMeasureTypeS& type, const VIMeasureModeM1D& MeasureMode, const FloatM1D& Range, const UnsignedM1D& Samples, const FloatM1D& Delay);

      //Make ppmu measurement with given sync lines
      static void StartMeasureSync(const PinM& Pin, const VIMeasureTypeS& type, const VIMeasureModeM& MeasureMode, const FloatM& Range, const UnsignedM& Samples, const FloatM& Delay, const VITriggerTypeS& trigType, const ConnectStateM& trigConnectState, const UnsignedM& syncLines);
      static void StartMeasureSync(const PinML& Pins, const VIMeasureTypeS& type, const VIMeasureModeM1D& MeasureMode, const FloatM1D& Range, const UnsignedM1D& Samples, const FloatM1D& Delay, const VITriggerTypeS& trigType, const ConnectStateM1D& trigConnectState, const UnsignedM1D& syncLines);

      //Make ppmu connect/disconnect with ppmu driver disabled
      static void ConnectDCV(const PinML& Pins, const VIConnectPathM&   Path, const VIConnectModeM&   Mode);
      static void ConnectDCV(const PinML& Pins, const VIConnectPathM1D& Path, const VIConnectModeM1D& Mode);
      static void DisconnectDCV(const PinML& Pins);
      static void DisconnectDCV(const PinML& Pins, bool instrToMatrix);

      static void ForceVDCV(const PinML& Pins, const FloatM&   Vforce);
      static void ForceVDCV   (const PinML& Pins, const FloatM1D& Vforce);
      static void ForceVDCV (const PinML& Pins, const FloatM&   Vforce, const FloatM&   Vrange);
      static void ForceVDCV (const PinML& Pins, const FloatM1D& Vforce, const FloatM1D& Vrange);

      static void ForceIDCV(const PinML& Pins, const FloatM&   Iforce);
      static void ForceIDCV(const PinML& Pins, const FloatM1D& Iforce);
      static void ForceIDCV(const PinML& Pins, const FloatM&   Iforce, const FloatM&   Irange);
      static void ForceIDCV(const PinML& Pins, const FloatM1D& Iforce, const FloatM1D& Irange);

      static BoolM ForceDCV(const PinM& Pins, const VIForceTypeS& ForceType, const FloatM& ForceValue, const FloatM& ForceRange, const FloatM& ClampValue);  
      static BoolM1D ForceDCV(const PinML& Pins, const VIForceTypeS& ForceType, const FloatM& ForceValue, const FloatM& ForceRange, const FloatM& ClampValue);
      static BoolM1D ForceDCV(const PinML& Pins, const VIForceTypeS& ForceType, const FloatM1D& ForceValue, const FloatM1D& ForceRange, const FloatM1D& ClampValue);

      static BoolM ForceDCV(const PinM&  Pins, const VIForceTypeS& ForceType, const FloatM& ForceValue, const FloatM& ForceRange, const FloatM& ClampMaxValue, const FloatM& ClampMinValue);
      static BoolM1D ForceDCV(const PinML& Pins, const VIForceTypeS& ForceType, const FloatM& ForceValue, const FloatM& ForceRange, const FloatM& ClampMaxValue, const FloatM& ClampMinValue);
      static BoolM1D ForceDCV(const PinML& Pins, const VIForceTypeS& ForceType, const FloatM1D& ForceValue, const FloatM1D& ForceRange, const FloatM1D& ClampMaxValue, const FloatM1D& ClampMinValue);

      static BoolM ForceDCV(const PinM& Pins, const VIForceTypeS& ForceType, const FloatM& ForceValue, const FloatM& ForceRange, const FloatM& MeasureRange, const FloatM& ClampMaxValue, const FloatM& ClampMinValue, const VIForceControlS& ForceControl);
      static BoolM1D ForceDCV(const PinML& Pins, const VIForceTypeS& ForceType, const FloatM& ForceValue, const FloatM& ForceRange, const FloatM& MeasureRange, const FloatM& ClampMaxValue, const FloatM& ClampMinValue, const VIForceControlS& ForceControl);
      static BoolM1D ForceDCV(const PinML& Pins, const VIForceTypeS& ForceType, const FloatM1D& ForceValue, const FloatM1D& ForceRange, const FloatM1D& MeasureRange, const FloatM1D& ClampMaxValue, const FloatM1D& ClampMinValue, const VIForceControlS& ForceControl);

      // Read back the last measured current value for each resource in a ganged configuration with the specified pin
      static void ReadMeasureGanged (const PinML& Pins, FloatM2D& Results, const FloatM2D& simValue);

      // Control the Power Overload Interlock behavior
      static void SetPowerOverloadInterlock (const PinML& Pins, const bool enable);
  }; // class UTL_VIDIAG

  extern UTL_VIDIAG VIDIAG;
}


