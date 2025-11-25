//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// vi_diag.cpp
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// 2010-01-29 klevis
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// INCLUDES
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// unison
#include "UnisonDiagnosticDrivers.h"
#include <UnisonDriverDiag.h>
#include "include/dev/UTLViDiagSupport.h"

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// VARIABLES
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// driver object
UTL_VIDIAG VIDIAG;

// property manager pointer
extern UTL_PROPERTY_MANAGER* viPropertyManager;


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// class UTL_VIDIAG
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_VIDIAG::WriteRegister()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

// initialize the board in slot
BoolS UTL_VIDIAG::InitializeSlot (const UnsignedS& Slot)
{
    BoolS status;
    viPropertyManager->WriteProperty(VI_PR_INITIALIZE_SLOT, UTL_VI_INITIALIZE_SLOT_STRUCT (UTL_VI_INITIALIZE_SLOT_TASK, Slot, status));
    return status;
}

// Make internal connections to the voltmeter
// this needs a token
void UTL_VIDIAG::ConnectVMInternal(const UnsignedS& Slot, const UnsignedS& Channel, const UnsignedS Pos, const UnsignedS Neg)
{
    viPropertyManager->WriteProperty(VI_PR_VOLTMETER, UTL_VI_VOLTMETER_STRUCT (UTL_VI_VOLTMETER_CONNECT_INTERNAL_TASK, Slot, Channel, Pos, Neg));
}

// initialize the temperature sensors
BoolS UTL_VIDIAG::InitTemperatureSensors(const UnsignedS& Slot, const FloatS& Tmin, const FloatS& Tmax)
{
    BoolS status;
    viPropertyManager->WriteProperty(VI_PR_TEMPERATURE, UTL_VI_TEMPERATURE_STRUCT (UTL_VI_TEMPERATURE_INIT_SENSORS_TASK, Slot, UTL_VOID, Tmin, Tmax, UTL_VOID, status));
    return status;
}

// Measure the bulk supply's programming, monitors, and reference signal
void UTL_VIDIAG::MeasureBulkSupply(const UnsignedS& Slot, FloatS& Vprog, FloatS& Iprog, FloatS& Vmon, FloatS& Imon, FloatS& Reference)
{
    viPropertyManager->WriteProperty(VI_PR_BULK_SUPPLY, UTL_VI_BULK_SUPPLY_STRUCT (UTL_VI_BULK_SUPPLY_MEASURE_TASK, Slot, UTL_VOID, Vprog, Iprog, Vmon, Imon, Reference, UTL_VOID));
}

// power the bulk supply on/off
void UTL_VIDIAG::PowerBulkSupply(const UnsignedS& Slot, const BoolS& On)
{
    viPropertyManager->WriteProperty(VI_PR_BULK_SUPPLY, UTL_VI_BULK_SUPPLY_STRUCT (UTL_VI_BULK_SUPPLY_POWER_TASK, Slot, On, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID));
}

// read the board's temperature sensor
FloatS UTL_VIDIAG::ReadBoardTemperature(const UnsignedS& Slot)
{
    FloatS readback;
    viPropertyManager->WriteProperty(VI_PR_TEMPERATURE, UTL_VI_TEMPERATURE_STRUCT (UTL_VI_TEMPERATURE_READ_BOARD_TEMP_TASK, Slot, UTL_VOID, UTL_VOID, UTL_VOID, readback, UTL_VOID));
    return readback;
}

// read the raw value from the channel dac
UnsignedS UTL_VIDIAG::ReadChannelDACRaw(const UnsignedS& Slot, const UnsignedS& Channel, const BoolS& ISinkDAC)
{
    UnsignedS readback;
    viPropertyManager->WriteProperty(VI_PR_CHANNEL_DAC, UTL_VI_CHANNEL_DAC_STRUCT (UTL_VI_CHANNEL_DAC_READ_RAW_TASK, Slot, Channel, ISinkDAC, UTL_VOID, UTL_VOID, readback, UTL_VOID));
    return readback;
}

// read the channel's temperature sensor
FloatS UTL_VIDIAG::ReadChannelTemperature(const UnsignedS& Slot, const UnsignedS& Channel)
{
    FloatS readback;
    viPropertyManager->WriteProperty(VI_PR_TEMPERATURE, UTL_VI_TEMPERATURE_STRUCT (UTL_VI_TEMPERATURE_READ_CHANNEL_TEMP_TASK, Slot, Channel, UTL_VOID, UTL_VOID, readback, UTL_VOID));
    return readback;
}

// returns the value read from the given register.
UnsignedS UTL_VIDIAG::ReadRegister (const UnsignedS& Slot, const UnsignedS& Channel, const UnsignedS& Address)
{
    UnsignedS readback;
    viPropertyManager->WriteProperty(VI_PR_REGISTER, UTL_VI_REGISTER_STRUCT (UTL_VI_REGISTER_READ_TASK, Slot, Channel, Address, readback));
    return readback;
}

// reset one slot, optionally programming current sink
void UTL_VIDIAG::ResetSlot (const UnsignedS& Slot, const BoolS& ProgramISink, const BoolS& ISinkOn)
{
    viPropertyManager->WriteProperty(VI_PR_RESET, UTL_VI_RESET_STRUCT (UTL_VI_RESET_SLOT_TASK, Slot, ProgramISink, ISinkOn));
}

// get the serial number
StringS UTL_VIDIAG::GetSerialNumber (const UnsignedS& Slot)
{
    StringS readback;
    viPropertyManager->WriteProperty(VI_PR_SERIAL_NUM, UTL_VI_SERIAL_NUM_STRUCT (UTL_VI_SERIAL_NUM_READ_TASK, Slot, readback));
    return readback;
}

// set the limits for temperature alarms
void UTL_VIDIAG::SetAlarmTemperature(const UnsignedS& Slot, const UnsignedS& Channel, const FloatS& Tmin, const FloatS& Tmax)
{
    viPropertyManager->WriteProperty(VI_PR_TEMPERATURE, UTL_VI_TEMPERATURE_STRUCT (UTL_VI_TEMPERATURE_SET_ALARM_TEMP_TASK, Slot, Channel, Tmin, Tmax, UTL_VOID, UTL_VOID));
}

// program the bulk supply
BoolS UTL_VIDIAG::SetBulkSupply(const UnsignedS& Slot, const FloatS& Voltage, const FloatS& ILimit)
{
    BoolS status;
    viPropertyManager->WriteProperty(VI_PR_BULK_SUPPLY, UTL_VI_BULK_SUPPLY_STRUCT (UTL_VI_BULK_SUPPLY_SET_TASK, Slot, UTL_VOID, (FloatS&)Voltage, (FloatS&)ILimit, UTL_VOID, UTL_VOID, UTL_VOID, status));
    return status;
}

// program the calibration ISink
BoolS UTL_VIDIAG::SetCalISink(const UnsignedS& Slot, const FloatS& Value, const FloatS& Range)
{
    BoolS status;
    viPropertyManager->WriteProperty(VI_PR_CAL_ISINK, UTL_VI_CAL_ISINK_STRUCT (UTL_VI_CAL_ISINK_SET_TASK, Slot, Value, Range, status));
    return status;
}

// Set a debug flag
void UTL_VIDIAG::SetDebug (const UnsignedS& Value, const BoolS& On)
{
   viPropertyManager->WriteProperty(VI_PR_DEBUG, UTL_VI_DEBUG_STRUCT (UTL_VI_DEBUG_SET_TASK, Value, On));
 }

// write the channel dac
BoolS UTL_VIDIAG::WriteChannelDAC(const UnsignedS& Slot, const UnsignedS& Channel, const BoolS& ISinkDAC, const FloatS& Value, const FloatS& Range)
{
    BoolS status;
    viPropertyManager->WriteProperty(VI_PR_CHANNEL_DAC, UTL_VI_CHANNEL_DAC_STRUCT (UTL_VI_CHANNEL_DAC_WRITE_TASK, Slot, Channel, ISinkDAC, Value, Range, UTL_VOID, status));
    return status;
}

// write the raw value to the channel dac
BoolS UTL_VIDIAG::WriteChannelDACRaw(const UnsignedS& Slot, const UnsignedS& Channel, const BoolS& ISinkDAC, const UnsignedS& RawValue)
{
    BoolS status;
    viPropertyManager->WriteProperty(VI_PR_CHANNEL_DAC, UTL_VI_CHANNEL_DAC_STRUCT (UTL_VI_CHANNEL_DAC_WRITE_RAW_TASK, Slot, Channel, ISinkDAC, UTL_VOID, UTL_VOID, (UnsignedS&)RawValue, status));
    return status;
}

// writes the given value to the given register.
void UTL_VIDIAG::WriteRegister (const UnsignedS& Slot, const UnsignedS& Channel, const UnsignedS& Address, const UnsignedS& Value)
{
    viPropertyManager->WriteProperty(VI_PR_REGISTER, UTL_VI_REGISTER_STRUCT (UTL_VI_REGISTER_WRITE_TASK, Slot, Channel, Address, (UnsignedS&)Value));
}

// Force a voltage
void UTL_VIDIAG::ForceVChannel(const UnsignedS& Slot, const UnsignedS& Channel, const FloatS& Voltage, const FloatS& Range)
{
    viPropertyManager->WriteProperty(VI_PR_VFORCE_CHANNEL, UTL_VI_FORCEV_CHANNEL_STRUCT (UTL_VI_FORCEV_CHANNEL_TASK, Slot, Channel, Voltage, Range));
}

// Set Compensation
void UTL_VIDIAG::SetCompensation(const UnsignedS& Slot, const UnsignedS& Channel, const VI_COMPENSATION_TYPE& CompType)
{
    viPropertyManager->WriteProperty(VI_PR_COMPENSATION_CHANNEL, UTL_VI_COMPENSATION_CHANNEL_STRUCT (UTL_VI_COMPENSATION_CHANNEL_TASK, Slot, Channel, CompType));
}

// Set Bandwidth
void UTL_VIDIAG::SetBandwidthChannel(const UnsignedS& Slot, const UnsignedS& Channel, const FloatS& Bandwidth)
{
    viPropertyManager->WriteProperty(VI_PR_BANDWIDTH_CHANNEL, UTL_VI_BANDWIDTH_CHANNEL_STRUCT (UTL_VI_BANDWIDTH_CHANNEL_TASK, Slot, Channel, Bandwidth));
}

// Set Energy Threshold
BoolS UTL_VIDIAG::SetEnergyThreshold(const UnsignedS& Slot, const FloatS& Threshold)
{
    BoolS status;
    viPropertyManager->WriteProperty(VI_PR_MEASURE_ENERGY_SETUP, UTL_VI_MEASURE_ENERGY_SETUP_STRUCT (UTL_VI_ENERGY_THRESHOLD_TASK, Slot, UTL_VOID, Threshold, UTL_VOID, UTL_VOID, UTL_VOID, status));
    return status;
}

// Wait For Energy
BoolS UTL_VIDIAG::WaitForEnergy(const UnsignedS& Slot, const UnsignedS& Channel, const FloatS& Timeout)
{
    BoolS timedout;
    viPropertyManager->WriteProperty(VI_PR_MEASURE_ENERGY_SETUP, UTL_VI_MEASURE_ENERGY_SETUP_STRUCT (UTL_VI_WAIT_FOR_ENERGY_TASK, Slot, Channel, UTL_VOID, Timeout, UTL_VOID, timedout, UTL_VOID));
    return timedout;
}

// Read Energy Level
FloatS UTL_VIDIAG::ReadEnergyLevel(const UnsignedS& Slot, const UnsignedS& Channel)
{
    FloatS level;
    viPropertyManager->WriteProperty(VI_PR_MEASURE_ENERGY_SETUP, UTL_VI_MEASURE_ENERGY_SETUP_STRUCT (UTL_VI_READ_ENERGY_LEVEL_TASK, Slot, Channel, UTL_VOID, UTL_VOID, level, UTL_VOID, UTL_VOID));
    return level;
}

// Sets Measure Filter for single slot and single channel
void UTL_VIDIAG::SetMeasureFilterChannel(const UnsignedS& Slot, const UnsignedS& Channel, const VIFilterTypeS& Filter)
{
    viPropertyManager->WriteProperty(VI_PR_MEASURE_SETUP_CHANNEL, UTL_VI_MEASURE_SETUP_CHANNEL_STRUCT (UTL_VI_MEASURE_FILTER_CHANNEL_TASK, Slot, Channel, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID, Filter, UTL_VOID));
}

// Sets Measure Filter for single slot and single channel
void UTL_VIDIAG::SetMeasureFilterChannels(const UnsignedS1D& Slots, const UnsignedS1D& Channels, const VIFilterTypeS& Filter)
{
    viPropertyManager->WriteProperty(VI_PR_MEASURE_SETUP_CHANNEL, UTL_VI_MEASURE_SETUP_CHANNEL_STRUCT (UTL_VI_MEASURE_FILTER_CHANNEL_TASK, UTL_VOID, UTL_VOID, Slots, Channels, UTL_VOID, UTL_VOID, UTL_VOID, Filter, UTL_VOID));
}

// Sets Measure Voltage for single slot and single channel
void UTL_VIDIAG::SetMeasureVChannel(const UnsignedS& Slot, const UnsignedS& Channel, const FloatS& Range, const UnsignedS& Samples)
{
    viPropertyManager->WriteProperty(VI_PR_MEASURE_SETUP_CHANNEL, UTL_VI_MEASURE_SETUP_CHANNEL_STRUCT (UTL_VI_MEASURE_VOLTAGE_CHANNEL_TASK, Slot, Channel, UTL_VOID, UTL_VOID, Range, Samples, UTL_VOID, UTL_VOID, UTL_VOID));
}

// Sets Measure Voltage for single slot and single channel
void UTL_VIDIAG::SetMeasureIChannel(const UnsignedS& Slot, const UnsignedS& Channel, const FloatS& Range, const UnsignedS& Samples)
{
    viPropertyManager->WriteProperty(VI_PR_MEASURE_SETUP_CHANNEL, UTL_VI_MEASURE_SETUP_CHANNEL_STRUCT (UTL_VI_MEASURE_CURRENT_CHANNEL_TASK, Slot, Channel, UTL_VOID, UTL_VOID, Range, Samples, UTL_VOID, UTL_VOID, UTL_VOID));
}

// Start Measure for single slot and single channel
void UTL_VIDIAG::StartMeasureChannel(const UnsignedS& Slot, const UnsignedS& Channel, const UnsignedS& Samples, const VIMeasureTypeS& MeasType)
{
    viPropertyManager->WriteProperty(VI_PR_MEASURE_SETUP_CHANNEL, UTL_VI_MEASURE_SETUP_CHANNEL_STRUCT (UTL_VI_MEASURE_START_CHANNEL_TASK, Slot, Channel, UTL_VOID, UTL_VOID, UTL_VOID, Samples, UTL_VOID, UTL_VOID, MeasType));
}

// Start Measure for multiple slots and channels
void UTL_VIDIAG::StartMeasureChannels(const UnsignedS1D& Slots, const UnsignedS1D& Channels, const UnsignedS1D& SamplesArray, const VIMeasureTypeS& MeasType)
{
    viPropertyManager->WriteProperty(VI_PR_MEASURE_SETUP_CHANNEL, UTL_VI_MEASURE_SETUP_CHANNEL_STRUCT (UTL_VI_MEASURE_START_CHANNEL_TASK, UTL_VOID, UTL_VOID, Slots, Channels, UTL_VOID, UTL_VOID, SamplesArray, UTL_VOID, MeasType));
}

// Wait For Measure on single slot and single channel
BoolS UTL_VIDIAG::WaitForMeasureDone(const UnsignedS& Slot, const UnsignedS& Channel, const VIMeasureTypeS& MeasType, const FloatS& Timeout)
{
    BoolS timedout;
    viPropertyManager->WriteProperty(VI_PR_WAIT_FOR_MEASURE_DONE, UTL_VI_WAIT_FOR_MEASURE_DONE_STRUCT (UTL_VI_WAIT_FOR_MEASURE_DONE_TASK, Slot, Channel, UTL_VOID, UTL_VOID, MeasType, Timeout, timedout));
    return timedout;
}

// Wait For Measure on multiple slots and channels
BoolS UTL_VIDIAG::WaitForMeasureDone(const UnsignedS1D& Slots, const UnsignedS1D& Channels, const VIMeasureTypeS& MeasType, const FloatS& Timeout)
{
    BoolS timedout;
    viPropertyManager->WriteProperty(VI_PR_WAIT_FOR_MEASURE_DONE, UTL_VI_WAIT_FOR_MEASURE_DONE_STRUCT (UTL_VI_WAIT_FOR_MEASURE_DONE_TASK, UTL_VOID, UTL_VOID, Slots, Channels, MeasType, Timeout, timedout));
    return timedout;
}

// ReadMeasureAverage for single slot and single channel
FloatS UTL_VIDIAG::ReadMeasureAverageChannel(const UnsignedS& Slot, const UnsignedS& Channel, const VIMeasureTypeS& MeasType, const UnsignedS& Samples, const FloatS& Range)
{
    FloatS value;
    viPropertyManager->WriteProperty(VI_PR_READ_MEASURE_CHANNEL, UTL_VI_READ_MEASURE_CHANNEL_STRUCT (UTL_VI_READ_MEASURE_AVERAGE_CHANNEL_TASK, Slot, Channel, MeasType, Samples, Range, UTL_VOID, value));
    return value;
}

// ReadMeasureSamples for single slot and single channel
void UTL_VIDIAG::ReadMeasureSamplesChannel(const UnsignedS& Slot, const UnsignedS& Channel, const VIMeasureTypeS& MeasType, const UnsignedS& Samples, const FloatS& Range, FloatS1D& Data)
{
    viPropertyManager->WriteProperty(VI_PR_READ_MEASURE_CHANNEL, UTL_VI_READ_MEASURE_CHANNEL_STRUCT (UTL_VI_READ_MEASURE_SAMPLES_CHANNEL_TASK, Slot, Channel, MeasType, Samples, Range, Data, UTL_VOID));
}

// read the board's voltage alarms
UnsignedS UTL_VIDIAG::ReadMeasureVoltageAlarms(const UnsignedS& Slot)
{
    UnsignedS overUnderStatus;
    viPropertyManager->WriteProperty(VI_PR_VOLTAGE_ALARMS, UTL_VI_VOLTAGE_ALARMS_STRUCT (UTL_VI_VOLTAGE_ALARMS_TASK, Slot, overUnderStatus));
    return overUnderStatus;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// calibration support
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

// set cal factors 
void UTL_VIDIAG::SetCalFV(const UnsignedS& Slot, const FloatS2D& Gains, const FloatS2D& Offsets)
{
    viPropertyManager->WriteProperty(VI_PR_CAL_SET_FACTORS, UTL_VI_SET_CAL_FACTORS_STRUCT (UTL_VI_SET_CAL_FORCE_VOLTAGE_TASK, Slot, Gains, Offsets, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID));
}

void UTL_VIDIAG::SetCalMV(const UnsignedS& Slot, const FloatS2D& Gainsp, const FloatS2D& Offsetsp, const FloatS2D& Gainsm, const FloatS2D& Offsetsm)
{
    viPropertyManager->WriteProperty(VI_PR_CAL_SET_FACTORS, UTL_VI_SET_CAL_FACTORS_STRUCT (UTL_VI_SET_CAL_MEASURE_VOLTAGE_TASK, Slot, UTL_VOID, UTL_VOID, Gainsp, Offsetsp, Gainsm, Offsetsm, UTL_VOID, UTL_VOID));
}

void UTL_VIDIAG::SetCalMI(const UnsignedS& Slot, const FloatS2D& Gains, const FloatS2D& Offsets)
{
    viPropertyManager->WriteProperty(VI_PR_CAL_SET_FACTORS, UTL_VI_SET_CAL_FACTORS_STRUCT (UTL_VI_SET_CAL_MEASURE_CURRENT_TASK, Slot, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID, Gains, Offsets));
}

// get cal valid
BoolS UTL_VIDIAG::GetCalValidFV(const UnsignedS& Slot)
{
    BoolS status;
    viPropertyManager->WriteProperty(VI_PR_CAL_VALID, UTL_VI_CAL_VALID_STRUCT (UTL_VI_GET_CAL_VALID_FV_TASK, Slot, UTL_VOID, status));
    return status;
}

BoolS UTL_VIDIAG::GetCalValidMV(const UnsignedS& Slot)
{
    BoolS status;
    viPropertyManager->WriteProperty(VI_PR_CAL_VALID, UTL_VI_CAL_VALID_STRUCT (UTL_VI_GET_CAL_VALID_MV_TASK, Slot, UTL_VOID, status));
    return status;
}

BoolS UTL_VIDIAG::GetCalValidMI(const UnsignedS& Slot)
{
    BoolS status;
    viPropertyManager->WriteProperty(VI_PR_CAL_VALID, UTL_VI_CAL_VALID_STRUCT (UTL_VI_GET_CAL_VALID_MI_TASK, Slot, UTL_VOID, status));
    return status;
}

// set cal valid
void UTL_VIDIAG::SetCalValidFV(const UnsignedS& Slot, const BoolS& Valid)
{
    viPropertyManager->WriteProperty(VI_PR_CAL_VALID, UTL_VI_CAL_VALID_STRUCT (UTL_VI_SET_CAL_VALID_FV_TASK, Slot, Valid, UTL_VOID));
}

void UTL_VIDIAG::SetCalValidMV(const UnsignedS& Slot, const BoolS& Valid)
{
    viPropertyManager->WriteProperty(VI_PR_CAL_VALID, UTL_VI_CAL_VALID_STRUCT (UTL_VI_SET_CAL_VALID_MV_TASK, Slot, Valid, UTL_VOID));
}

void UTL_VIDIAG::SetCalValidMI(const UnsignedS& Slot, const BoolS& Valid)
{
    viPropertyManager->WriteProperty(VI_PR_CAL_VALID, UTL_VI_CAL_VALID_STRUCT (UTL_VI_SET_CAL_VALID_MI_TASK, Slot, Valid, UTL_VOID));
}

// set and get cal identiification numbers
StringS UTL_VIDIAG::GetCalPartNumber(const UnsignedS& Slot)
{
    StringS getNumString;
    viPropertyManager->WriteProperty(VI_PR_CAL_IDENTITY_NUM, UTL_VI_CAL_IDENTITY_NUM_STRUCT (UTL_VI_GET_CAL_PART_NUM_TASK, Slot, UTL_VOID, getNumString));
    return getNumString;
}

void UTL_VIDIAG::SetCalPartNumber(const UnsignedS& Slot, const StringS& NumString)
{
    viPropertyManager->WriteProperty(VI_PR_CAL_IDENTITY_NUM, UTL_VI_CAL_IDENTITY_NUM_STRUCT (UTL_VI_SET_CAL_PART_NUM_TASK, Slot, NumString, UTL_VOID));
}

StringS UTL_VIDIAG::GetCalSerialNumber(const UnsignedS& Slot)
{
    StringS getNumString;
    viPropertyManager->WriteProperty(VI_PR_CAL_IDENTITY_NUM, UTL_VI_CAL_IDENTITY_NUM_STRUCT (UTL_VI_GET_CAL_SERIAL_NUM_TASK, Slot, UTL_VOID, getNumString));
    return getNumString;
}

void UTL_VIDIAG::SetCalSerialNumber(const UnsignedS& Slot, const StringS& NumString)
{
    viPropertyManager->WriteProperty(VI_PR_CAL_IDENTITY_NUM, UTL_VI_CAL_IDENTITY_NUM_STRUCT (UTL_VI_SET_CAL_SERIAL_NUM_TASK, Slot, NumString, UTL_VOID));
}

// apply cal factors
FloatS UTL_VIDIAG::ApplyCalFactorsFV(const UnsignedS& Slot, const UnsignedS& Channel, const FloatS& Voltage, const FloatS& Range)
{
    FloatS calValue;
    viPropertyManager->WriteProperty(VI_PR_CAL_APPLY_FACTORS, UTL_VI_APPLY_CAL_FACTORS_STRUCT (UTL_VI_APPLY_CAL_FORCE_VOLTAGE_TASK, Slot, Channel, Voltage, Range, UTL_VOID, calValue));
    return calValue;
}

FloatS UTL_VIDIAG::ApplyCalFactorsMV(const UnsignedS& Slot, const UnsignedS& Channel, const BoolS& IsSenseP, const FloatS& Voltage, const FloatS& Range)
{
    FloatS calValue;
    viPropertyManager->WriteProperty(VI_PR_CAL_APPLY_FACTORS, UTL_VI_APPLY_CAL_FACTORS_STRUCT (UTL_VI_APPLY_CAL_MEASURE_VOLTAGE_TASK, Slot, Channel, Voltage, Range, IsSenseP, calValue));
    return calValue;
}

FloatS UTL_VIDIAG::ApplyCalFactorsMI(const UnsignedS& Slot, const UnsignedS& Channel, const FloatS& Current, const FloatS& Range)
{
    FloatS calValue;
    viPropertyManager->WriteProperty(VI_PR_CAL_APPLY_FACTORS, UTL_VI_APPLY_CAL_FACTORS_STRUCT (UTL_VI_APPLY_CAL_MEASURE_CURRENT_TASK, Slot, Channel, Current, Range, UTL_VOID, calValue));
    return calValue;
}

// cal file read write
BoolS UTL_VIDIAG::WriteCalFile (const UnsignedS& Slot)
{
    BoolS status;
    viPropertyManager->WriteProperty(VI_PR_CAL_FILE_READ_WRITE, UTL_VI_CAL_FILE_READ_WRITE_STRUCT (UTL_VI_CAL_FILE_WRITE_TASK, Slot, status));
    return status;
}

BoolS UTL_VIDIAG::ReadCalFile (const UnsignedS& Slot)
{
    BoolS status;
    viPropertyManager->WriteProperty(VI_PR_CAL_FILE_READ_WRITE, UTL_VI_CAL_FILE_READ_WRITE_STRUCT (UTL_VI_CAL_FILE_READ_TASK, Slot, status));
    return status;
}

// set and get cal temperature stored in cal file
void UTL_VIDIAG::SetCalBoardTemperature(const UnsignedS& Slot, const FloatS& Temperature)
{
    viPropertyManager->WriteProperty(VI_PR_CAL_TEMPERATURE, UTL_VI_CAL_TEMPERATURE_STRUCT (UTL_VI_SET_CAL_TEMPERATURE_BOARD_TASK, Slot, UTL_VOID, Temperature, UTL_VOID));
}

FloatS UTL_VIDIAG::GetCalBoardTemperature(const UnsignedS& Slot)
{
    FloatS getTemperature;
    viPropertyManager->WriteProperty(VI_PR_CAL_TEMPERATURE, UTL_VI_CAL_TEMPERATURE_STRUCT (UTL_VI_GET_CAL_TEMPERATURE_BOARD_TASK, Slot, UTL_VOID, UTL_VOID, getTemperature));
    return getTemperature;
}

void UTL_VIDIAG::SetCalChannelTemperature(const UnsignedS& Slot, const UnsignedS& Channel, const FloatS& Temperature)
{
    viPropertyManager->WriteProperty(VI_PR_CAL_TEMPERATURE, UTL_VI_CAL_TEMPERATURE_STRUCT (UTL_VI_SET_CAL_TEMPERATURE_CHANNEL_TASK, Slot, Channel, Temperature, UTL_VOID));
}

FloatS UTL_VIDIAG::GetCalChannelTemperature(const UnsignedS& Slot, const UnsignedS& Channel)
{
    FloatS getTemperature;
    viPropertyManager->WriteProperty(VI_PR_CAL_TEMPERATURE, UTL_VI_CAL_TEMPERATURE_STRUCT (UTL_VI_GET_CAL_TEMPERATURE_CHANNEL_TASK, Slot, Channel, UTL_VOID, getTemperature));
    return getTemperature;
}

//DCV
static UTL_DELAY_MANAGER*  viDelayManager = UTL_DELAY_MANAGER::GetDelayManager();
void UTL_VIDIAG::StartMeasureDCV (
    const PinML& pins, 
    const VIMeasureTypeS& type,
    const VIMeasureModeM& mode,
    const FloatM& range, 
    const UnsignedM& samples,
    const FloatM& delay)
{
    int num_pins = pins.GetNumPins();
    VIMeasureModeM1D modeM1D    (num_pins, mode);
    FloatM1D         rangeM1D   (num_pins, range);
    UnsignedM1D      samplesM1D (num_pins, samples);
    FloatM1D         delayM1D   (num_pins, delay);
    StartMeasureDCV (pins, type, modeM1D, rangeM1D, samplesM1D, delayM1D);
}
void UTL_VIDIAG::StartMeasureDCV ( //This allows PMU measure without PPMU force connected(used in voltmeter mode). All relays of range resistors are opened thus isolating the pmu driver.
    const PinML& pins, 
    const VIMeasureTypeS& type,
    const VIMeasureModeM1D& mode,
    const FloatM1D& range,
    const UnsignedM1D& samples,
    const FloatM1D& delay)
{
    IDRIVER_TRACE();
    //Wait for system delays    
    viDelayManager->WaitForSystem();
    if(delay == UTL_VOID) //if the delay is utl void then use the min constraint
    {
        FloatS1D maxDelay, minDelay;
        GetConstraints  (pins, VI_CONSTR_MEASURE_DELAY, maxDelay, minDelay);
        viPropertyManager->WriteProperty (
            VI_PR_MEASURE_SETUP_DIAG,
            pins,
            UTL_VI_MEASURE_SETUP_STRUCT(
                UTL_VI_MEASURE_START_TASK,
                type,
                mode,
                range,
                samples,
                minDelay));
    }
    else
        viPropertyManager->WriteProperty (
            VI_PR_MEASURE_SETUP_DIAG,
            pins,
            UTL_VI_MEASURE_SETUP_STRUCT(
                UTL_VI_MEASURE_START_TASK,
                type,
                mode,
                range,
                samples,
                delay));
}

void UTL_VIDIAG::StartMeasureSync (
    const PinM& pin, 
    const VIMeasureTypeS& type,
    const VIMeasureModeM& mode,
    const FloatM& range, 
    const UnsignedM& samples,
    const FloatM& delay,
    const VITriggerTypeS& trigType,
    const ConnectStateM& trigConnectState,
    const UnsignedM& syncLines)
{
    //int num_pins = pins.GetNumPins();
    VIMeasureModeM1D modeM1D    (1, mode);
    FloatM1D         rangeM1D   (1, range);
    UnsignedM1D      samplesM1D (1, samples);
    FloatM1D         delayM1D   (1, delay);
    ConnectStateM1D  trigConnectStateM1D(1, trigConnectState);
    UnsignedM1D      syncLinesM1D (1, syncLines);
    StartMeasureSync (pin, type, modeM1D, rangeM1D, samplesM1D, delayM1D, trigType, trigConnectStateM1D, syncLinesM1D);
}
void UTL_VIDIAG::StartMeasureSync ( //This allows PMU measure without PPMU force connected(used in voltmeter mode). All relays of range resistors are opened thus isolating the pmu driver.
    const PinML& pins, 
    const VIMeasureTypeS& type,
    const VIMeasureModeM1D& mode,
    const FloatM1D& range,
    const UnsignedM1D& samples,
    const FloatM1D& delay,
    const VITriggerTypeS& trigType,
    const ConnectStateM1D& trigConnectState,
    const UnsignedM1D& syncLines)
{
    IDRIVER_TRACE();
    //Wait for system delays    
    viDelayManager->WaitForSystem();
    if(delay == UTL_VOID) //if the delay is utl void then use the min constraint
    {
        FloatS1D maxDelay, minDelay;
        GetConstraints  (pins, VI_CONSTR_MEASURE_DELAY, maxDelay, minDelay);
        viPropertyManager->WriteProperty (
            VI_PR_MEASURE_SETUP_DIAG,
            pins,
            UTL_VI_MEASURE_SETUP_STRUCT(
                UTL_VI_MEASURE_START_TASK,
                type,
                mode,
                range,
                samples,
                syncLines,
                minDelay,
                trigType,
                trigConnectState));
    }
    else
        viPropertyManager->WriteProperty (
            VI_PR_MEASURE_SETUP_DIAG,
            pins,
            UTL_VI_MEASURE_SETUP_STRUCT(
                UTL_VI_MEASURE_START_TASK,
                type,
                mode,
                range,
                samples,
                syncLines,
                delay,
                trigType,
                trigConnectState));
}

void UTL_VIDIAG::ConnectDCV(const PinML& pins, const VIConnectPathM& path, const VIConnectModeM& mode)
{
    int num_pins = pins.GetNumPins();
    VIConnectPathM1D pathM1D (num_pins, path);
    VIConnectModeM1D modeM1D (num_pins, mode);
    ConnectDCV(pins, pathM1D, modeM1D);
}

void UTL_VIDIAG::ConnectDCV(const PinML& pins, const VIConnectPathM1D& path, const VIConnectModeM1D& mode)
{
    IDRIVER_TRACE();
    viPropertyManager->WriteProperty(VI_PR_CONNECT_SETUP_DIAG, pins, UTL_VI_CONNECT_STRUCT (UTL_VI_CONNECT_TASK, path, mode, UTL_VOID));
}

//-------------------------------------------------------------------------------------------------
// disconnects the force and sense paths from their last connection
//-------------------------------------------------------------------------------------------------
void UTL_VIDIAG::DisconnectDCV(const PinML& pins)
{  
  DisconnectDCV(pins, false);
}

void UTL_VIDIAG::DisconnectDCV(const PinML& pins, bool instrToMatrixOnly)
{  
    IDRIVER_TRACE();
    int num_pins = pins.GetNumPins();
    VIConnectPathM1D pathM1D   (num_pins, VI_DISCONNECTED);
    VIConnectModeM1D modeM1D (num_pins, VI_MODE_LOCAL);
    viPropertyManager->WriteProperty(VI_PR_CONNECT_SETUP_DIAG, pins, UTL_VI_CONNECT_STRUCT (UTL_VI_DISCONNECT_TASK, pathM1D, modeM1D, UTL_VOID, instrToMatrixOnly));
}

// ForceVDCV API's

void UTL_VIDIAG::ForceVDCV (const PinML& pins, const FloatM& voltage)
{
    FloatM1D voltageM1D (pins.GetNumPins(), voltage);
    ForceVDCV(pins, voltageM1D);
}

void UTL_VIDIAG::ForceVDCV (const PinML& pins, const FloatM1D& voltage)
{
    IDRIVER_TRACE();
	int num_pins = pins.GetNumPins(); 
    viPropertyManager->WriteProperty( VI_PR_FORCEV_SETUP_DIAG, pins, UTL_VI_FORCEV_SETUP_STRUCT (UTL_VI_FORCEV_TASK, voltage, voltage ));
    //we never pass the cx driver a call without a range
    //here we are passing the voltage so it will auto range
}

void UTL_VIDIAG::ForceVDCV (const PinML& pins, const FloatM& voltage, const FloatM& range)
{
    int num_pins = pins.GetNumPins();
    FloatM1D voltageM1D (num_pins, voltage);
    FloatM1D rangeM1D   (num_pins, range); 
    ForceVDCV(pins, voltageM1D, rangeM1D);
}

void UTL_VIDIAG::ForceVDCV (const PinML& pins, const FloatM1D& voltage, const FloatM1D& range)
{
    IDRIVER_TRACE();
    int num_pins = pins.GetNumPins();
    FloatM  csmin, csmax;
    FloatM1D actrange = range;
    if (pins.GetConstraints(PINTYPE_VOLTAGE, csmin, csmax))
    {
        if (actrange.AnyGreater(csmax)) 
            actrange = csmax;
        else if (actrange.AnyLess(csmin)) 
            actrange = csmin;
    }
    viPropertyManager->WriteProperty( VI_PR_FORCEV_SETUP_DIAG, pins,  UTL_VI_FORCEV_SETUP_STRUCT (UTL_VI_FORCEV_WITH_RANGE_TASK, voltage, actrange ));
}

void UTL_VIDIAG::ForceIDCV (const PinML& pins, const FloatM& current)
{
    FloatM1D currentM1D (pins.GetNumPins(), current);
    ForceIDCV (pins, currentM1D);
}

// ForceIDCV API's

void UTL_VIDIAG::ForceIDCV (const PinML& pins, const FloatM1D& current) 
{
    IDRIVER_TRACE();
    int num_pins = pins.GetNumPins();
    viPropertyManager->WriteProperty( VI_PR_FORCEI_SETUP_DIAG, pins, UTL_VI_FORCEI_SETUP_STRUCT (UTL_VI_FORCEI_TASK, current, current));
    //we never pass the cx driver a call without a range
    //here we are passing the current so it will auto range

}

void UTL_VIDIAG::ForceIDCV (const PinML& pins, const FloatM& current, const FloatM& range)
{
    int num_pins = pins.GetNumPins();    
    FloatM1D currentM1D (num_pins, current);
    FloatM1D rangeM1D   (num_pins, range);
    ForceIDCV(pins, currentM1D, rangeM1D);
}

void UTL_VIDIAG::ForceIDCV (const PinML& pins, const FloatM1D& current, const FloatM1D& range)
{
    IDRIVER_TRACE();
    int num_pins = pins.GetNumPins();
    FloatM  csmin, csmax;
    FloatM1D actrange = range;
    if (pins.GetConstraints(PINTYPE_CURRENT, csmin, csmax))
    {
        if (actrange.AnyGreater(csmax)) 
            actrange = csmax;
        else if (actrange.AnyLess(csmin)) 
            actrange = csmin;
    }
    viPropertyManager->WriteProperty( VI_PR_FORCEI_SETUP_DIAG, pins, UTL_VI_FORCEI_SETUP_STRUCT (UTL_VI_FORCEI_WITH_RANGE_TASK, current, actrange ));
}

// ForceDCV API's

BoolM UTL_VIDIAG::ForceDCV(const PinM& pin, const VIForceTypeS& type, const FloatM& magnitude, const FloatM& range, const FloatM& clamp)
{
    FloatM1D magnitudeM1D  (1, magnitude);
    FloatM1D rangeM1D      (1, range);
    FloatM1D clampM1D      (1, clamp);
    ForceDCV(pin, type, magnitudeM1D, rangeM1D, clampM1D, -clampM1D);
    return UTL_VOID;
}

BoolM1D UTL_VIDIAG::ForceDCV(const PinML& pins, const VIForceTypeS& type, const FloatM& magnitude, const FloatM& range, const FloatM& clamp)
{
    int num_pins = pins.GetNumPins();
    FloatM1D magnitudeM1D  (num_pins, magnitude);
    FloatM1D rangeM1D      (num_pins, range);
    FloatM1D clampM1D      (num_pins, clamp);
    ForceDCV(pins, type, magnitudeM1D, rangeM1D, clampM1D, -clampM1D);
	return UTL_VOID;
}

BoolM1D UTL_VIDIAG::ForceDCV (const PinML& pins, const VIForceTypeS& type, const FloatM1D& magnitude, const FloatM1D& range, const FloatM1D& clamp)
{
    ForceDCV(pins, type, magnitude, range, clamp, -clamp);
	return UTL_VOID;
}

BoolM UTL_VIDIAG::ForceDCV (const PinM& pin, const VIForceTypeS& type, const FloatM& magnitude, const FloatM& range, const FloatM& clampMax, const FloatM& clampMin)
{
    FloatM1D magnitudeM1D  (1, magnitude);
    FloatM1D rangeM1D      (1, range);
    FloatM1D clampMaxM1D   (1, clampMax);
    FloatM1D clampMinM1D   (1, clampMin);
    ForceDCV(pin, type, magnitudeM1D, rangeM1D, clampMaxM1D, clampMinM1D);
    return UTL_VOID;
}

BoolM1D UTL_VIDIAG::ForceDCV (const PinML& pins, const VIForceTypeS& type, const FloatM& magnitude, const FloatM& range, const FloatM& clampMax, const FloatM& clampMin)
{
    int num_pins = pins.GetNumPins();
    FloatM1D magnitudeM1D  (num_pins, magnitude);
    FloatM1D rangeM1D      (num_pins, range);
    FloatM1D clampMaxM1D   (num_pins, clampMax);
    FloatM1D clampMinM1D   (num_pins, clampMin);
    ForceDCV(pins, type, magnitudeM1D, rangeM1D, clampMaxM1D, clampMinM1D);
	return UTL_VOID;
}

BoolM1D UTL_VIDIAG::ForceDCV (const PinML& pins, const VIForceTypeS& type, const FloatM1D& magnitude, const FloatM1D& range, const FloatM1D& clampMax, const FloatM1D& clampMin)
{
    IDRIVER_TRACE();
    FloatM  csmin, csmax;
    FloatM1D actrange = range;
    if (type == VI_FORCE_V)
    {
		if (pins.GetConstraints(PINTYPE_VOLTAGE, csmin, csmax))
    	{
        	if (actrange.AnyGreater(csmax)) 
            	actrange = csmax;
        	else if (actrange.AnyLess(csmin)) 
            	actrange = csmin;
    	}
        viPropertyManager->WriteProperty(VI_PR_FORCEV_SETUP_DIAG, pins, UTL_VI_FORCEV_SETUP_STRUCT (UTL_VI_FORCEV_WITH_CLAMPS_TASK, magnitude, actrange, clampMax, clampMin));
    }
    else
    {
		if (pins.GetConstraints(PINTYPE_CURRENT, csmin, csmax))
    	{
        	if (actrange.AnyGreater(csmax)) 
            	actrange = csmax;
        	else if (actrange.AnyLess(csmin)) 
            	actrange = csmin;
    	}
        viPropertyManager->WriteProperty(VI_PR_FORCEI_SETUP_DIAG, pins,  UTL_VI_FORCEI_SETUP_STRUCT (UTL_VI_FORCEI_WITH_CLAMPS_TASK, magnitude, actrange, clampMax, clampMin));
    }     
	return UTL_VOID;
}

BoolM UTL_VIDIAG::ForceDCV(const PinM& pin, const VIForceTypeS& type, const FloatM& magnitude, const FloatM& range, const FloatM& measRange, const FloatM& clampMax, const FloatM& clampMin, const VIForceControlS& forceControl)
{
    FloatM1D magnitudeM1D  (1, magnitude);
    FloatM1D rangeM1D      (1, range);
    FloatM1D measRangeM1D  (1, measRange);
    FloatM1D clampMaxM1D   (1, clampMax);
    FloatM1D clampMinM1D   (1, clampMin);
    ForceDCV(pin, type, magnitudeM1D, rangeM1D, measRangeM1D, clampMaxM1D, clampMinM1D,forceControl);
    return UTL_VOID;
}

BoolM1D UTL_VIDIAG::ForceDCV(const PinML& pins, const VIForceTypeS& type, const FloatM& magnitude, const FloatM& range, const FloatM& measRange, const FloatM& clampMax, const FloatM& clampMin, const VIForceControlS& forceControl)
{
    int num_pins = pins.GetNumPins();
    FloatM1D magnitudeM1D  (num_pins, magnitude);
    FloatM1D rangeM1D      (num_pins, range);
    FloatM1D measRangeM1D  (num_pins, measRange);
    FloatM1D clampMaxM1D   (num_pins, clampMax);
    FloatM1D clampMinM1D   (num_pins, clampMin);
    ForceDCV(pins, type, magnitudeM1D, rangeM1D, measRangeM1D, clampMaxM1D, clampMinM1D,forceControl);
	return UTL_VOID;
}

BoolM1D UTL_VIDIAG::ForceDCV(const PinML& pins, const VIForceTypeS& type, const FloatM1D& magnitude, const FloatM1D& range, const FloatM1D& measRange, const FloatM1D& clampMax, const FloatM1D& clampMin, const VIForceControlS& forceControl)
{
    IDRIVER_TRACE();
    if(forceControl == VI_FORCE_APPLY || forceControl == VI_FORCE_REMOVE ||forceControl == VI_FORCE_DISABLE )
    {//will gate off, connect, force and gate on 
        Gate (pins, VIGateStateM(VI_GATE_OFF_LOZ) ); 
        viDelayManager->WaitForSystem();
        viDelayManager->WaitForUser();
    }

    if(forceControl == VI_FORCE_APPLY || forceControl == VI_FORCE_CONNECT)
    {
        ConnectDCV(pins, VIConnectPathM(VI_TO_DUT), VIConnectModeM(VI_MODE_REMOTE));	
        if( forceControl == VI_FORCE_CONNECT)  //wait for all delays
        {
            viDelayManager->WaitForSystem();
            viDelayManager->WaitForUser();
        }

    }

    //measure range
    FloatM  csmin, csmax;
    FloatM1D actrange = range;
    if (type == VI_FORCE_V)
    {
        if (pins.GetConstraints(PINTYPE_VOLTAGE, csmin, csmax))
        {
            if (actrange.AnyGreater(csmax)) 
                actrange = csmax;
            else if (actrange.AnyLess(csmin)) 
                actrange = csmin;
        }
        viPropertyManager->WriteProperty(VI_PR_FORCEV_SETUP_DIAG, pins, UTL_VI_FORCEV_SETUP_STRUCT (UTL_VI_FORCEV_WITH_CLAMPS_TASK, magnitude, actrange, clampMax, clampMin));
        SetMeasureIRange(pins, measRange);
    }
    else
    {
        if (pins.GetConstraints(PINTYPE_CURRENT, csmin, csmax))
        {
            if (actrange.AnyGreater(csmax)) 
                actrange = csmax;
            else if (actrange.AnyLess(csmin)) 
                actrange = csmin;
        }
        viPropertyManager->WriteProperty(VI_PR_FORCEI_SETUP_DIAG, pins,  UTL_VI_FORCEI_SETUP_STRUCT (UTL_VI_FORCEI_WITH_CLAMPS_TASK, magnitude, actrange, clampMax, clampMin));
        SetMeasureVRange(pins, measRange);
    }

    if(forceControl == VI_FORCE_APPLY || forceControl == VI_FORCE_ENABLE)
    {
        Gate (pins, VIGateStateM(VI_GATE_ON) );
        //will Wait for all queued system delays
    }
    if(forceControl == VI_FORCE_REMOVE)
    {
        DisconnectDCV(pins);
    }

	return UTL_VOID;
}

void UTL_VIDIAG::ReadMeasureGanged (const PinML& pins, FloatM2D& Results, const FloatM2D& simValue)
{
    IDRIVER_TRACE();
    // if the user passes in an incorrectly sized results, it will get handled in the physical driver.
    viPropertyManager->ReadProperty(VI_PR_READ_MEASURE_GANGED_DIAG, pins, Results, simValue);
}

void UTL_VIDIAG::SetPowerOverloadInterlock (const PinML& pins, const bool enable)
{
    IDRIVER_TRACE();
    viPropertyManager->WriteProperty(VI_PR_OVERPOWER_SETUP_DIAG, pins, UTL_VI_OVERPOWER_SETUP_STRUCT (UTL_VI_OVERPOWER_INTERLOCK_TASK, enable));
}
