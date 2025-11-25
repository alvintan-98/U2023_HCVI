/*************************************************************************\
* (c) Copyright 2002-2012, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

#pragma once

#include "UTLProperty.h"

// This is a protected API for the Unison 3rd party interface. Do not change
// the API without explicit authorization.

/// @cond INTERNAL

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// PROPERTIES
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
namespace UTL
{

  // bulk supply tasks
  enum UTL_VI_BULK_SUPPLY_TASK_ENUM
  {
    UTL_VI_BULK_SUPPLY_SET_TASK,
    UTL_VI_BULK_SUPPLY_POWER_TASK,
    UTL_VI_BULK_SUPPLY_MEASURE_TASK,
    UTL_VI_BULK_SUPPLY_TASK_NUM
  };

  // cal isink tasks
  enum UTL_VI_CAL_ISINK_TASK_ENUM
  {
    UTL_VI_CAL_ISINK_SET_TASK,
    UTL_VI_CAL_ISINK_TASK_NUM
  };

  // channel dac tasks
  enum UTL_VI_CHANNEL_DAC_TASK_ENUM
  {
    UTL_VI_CHANNEL_DAC_READ_RAW_TASK,
    UTL_VI_CHANNEL_DAC_WRITE_TASK,
    UTL_VI_CHANNEL_DAC_WRITE_RAW_TASK,
    UTL_VI_CHANNEL_DAC_TASK_NUM
  };

  // debug tasks
  enum UTL_VI_DEBUG_TASK_ENUM
  {
    UTL_VI_DEBUG_SET_TASK,
    UTL_VI_DEBUG_TASK_NUM
  };

  // register tasks
  enum UTL_VI_REGISTER_TASK_ENUM
  {
    UTL_VI_REGISTER_WRITE_TASK,
    UTL_VI_REGISTER_READ_TASK,
    UTL_VI_REGISTER_TASK_NUM
  };

  // reset tasks
  enum UTL_VI_RESET_TASK_ENUM
  {
    UTL_VI_RESET_SLOT_TASK,
    UTL_VI_RESET_TASK_NUM
  };

  // serial number tasks
  enum UTL_VI_SERIAL_NUM_TASK_ENUM
  {
    UTL_VI_SERIAL_NUM_READ_TASK,
    UTL_VI_SERIAL_NUM_NUM
  };

  // temperature tasks
  enum UTL_VI_TEMPERATURE_TASK_ENUM
  {
    UTL_VI_TEMPERATURE_INIT_SENSORS_TASK,
    UTL_VI_TEMPERATURE_SET_ALARM_TEMP_TASK,
    UTL_VI_TEMPERATURE_READ_BOARD_TEMP_TASK,
    UTL_VI_TEMPERATURE_READ_CHANNEL_TEMP_TASK,
    UTL_VI_TEMPERATURE_TASK_NUM
  };

  // voltmeter tasks
  enum UTL_VI_VOLTMETER_TASK_ENUM
  {
    UTL_VI_VOLTMETER_CONNECT_INTERNAL_TASK,
    UTL_VI_VOLTMETER_TASK_NUM
  };

  // force voltage channel tasks
  enum UTL_VI_FORCEV_CHANNEL_TASK_ENUM
  {
    UTL_VI_FORCEV_CHANNEL_TASK,
    UTL_VI_FORCEV_CHANNEL_TASK_NUM
  };

  // compensation channel tasks
  enum UTL_VI_COMPENSATION_CHANNEL_TASK_ENUM
  {
    UTL_VI_COMPENSATION_CHANNEL_TASK,
    UTL_VI_COMPENSATION_CHANNEL_TASK_NUM
  };

  // bandwidth channel tasks
  enum UTL_VI_BANDWIDTH_CHANNEL_TASK_ENUM
  {
    UTL_VI_BANDWIDTH_CHANNEL_TASK,
    UTL_VI_BANDWIDTH_CHANNEL_TASK_NUM
  };

  // measure energy tasks
  enum UTL_VI_MEASURE_ENERGY_SETUP_TASK_ENUM
  {
    UTL_VI_ENERGY_THRESHOLD_TASK,
    UTL_VI_WAIT_FOR_ENERGY_TASK,
    UTL_VI_READ_ENERGY_LEVEL_TASK,
    UTL_VI_MEASURE_ENERGY_SETUP_TASK_NUM
  };

  // measure setup tasks
  enum UTL_VI_MEASURE_SETUP_CHANNEL_TASK_ENUM
  {
    UTL_VI_MEASURE_VOLTAGE_CHANNEL_TASK,
    UTL_VI_MEASURE_CURRENT_CHANNEL_TASK,
    UTL_VI_MEASURE_FILTER_CHANNEL_TASK,
    UTL_VI_MEASURE_START_CHANNEL_TASK,
    UTL_VI_MEASURE_SETUP_CHANNEL_TASK_NUM
  };

  // wait for measure done task
  enum UTL_VI_WAIT_FOR_MEASURE_DONE_TASK_ENUM
  {
    UTL_VI_WAIT_FOR_MEASURE_DONE_TASK,
    UTL_VI_WAIT_FOR_MEASURE_DONE_TASK_NUM
  };

  // read measure channel tasks
  enum UTL_VI_READ_MEASURE_CHANNEL_TASK_ENUM
  {
    UTL_VI_READ_MEASURE_AVERAGE_CHANNEL_TASK,
    UTL_VI_READ_MEASURE_SAMPLES_CHANNEL_TASK,
    UTL_VI_READ_MEASURE_CHANNEL_TASK_NUM
  };

  // voltage alarms task
  enum UTL_VI_VOLTAGE_ALARMS_TASK_ENUM
  {
    UTL_VI_VOLTAGE_ALARMS_TASK,
    UTL_VI_VOLTAGE_ALARMS_TASK_NUM
  };

  // initialize slot task
  enum UTL_VI_INITIALIZE_SLOT_TASK_ENUM
  {
    UTL_VI_INITIALIZE_SLOT_TASK,
    UTL_VI_INITIALIZE_SLOT_TASK_NUM
  };

  // overpower setup task
  enum UTL_VI_OVERPOWER_SETUP_TASK_ENUM
  {
    UTL_VI_OVERPOWER_INTERLOCK_TASK,
    UTL_VI_OVERPOWER_SETUP_TASK_NUM
  };

  // set cal factors tasks
  enum UTL_VI_SET_CAL_FACTORS_TASK_ENUM
  {
    UTL_VI_SET_CAL_FORCE_VOLTAGE_TASK,
    UTL_VI_SET_CAL_MEASURE_VOLTAGE_TASK,
    UTL_VI_SET_CAL_MEASURE_CURRENT_TASK,
    UTL_VI_SET_CAL_FACTORS_TASK_NUM
  };

  // set get cal factors valid tasks
  enum UTL_VI_CAL_VALID_TASK_ENUM
  {
    UTL_VI_SET_CAL_VALID_FV_TASK,
    UTL_VI_GET_CAL_VALID_FV_TASK,
    UTL_VI_SET_CAL_VALID_MV_TASK,
    UTL_VI_GET_CAL_VALID_MV_TASK,
    UTL_VI_SET_CAL_VALID_MI_TASK,
    UTL_VI_GET_CAL_VALID_MI_TASK,
    UTL_VI_CAL_VALID_TASK_NUM
  };

  // cal identity numbers tasks
  enum UTL_VI_CAL_IDENTITY_NUM_TASK_ENUM
  {
    UTL_VI_SET_CAL_PART_NUM_TASK,
    UTL_VI_GET_CAL_PART_NUM_TASK,
    UTL_VI_SET_CAL_SERIAL_NUM_TASK,
    UTL_VI_GET_CAL_SERIAL_NUM_TASK,
    UTL_VI_CAL_IDENTITY_NUM_TASK_NUM
  };

  // apply cal factors tasks
  enum UTL_VI_APPLY_CAL_FACTORS_TASK_ENUM
  {
    UTL_VI_APPLY_CAL_FORCE_VOLTAGE_TASK,
    UTL_VI_APPLY_CAL_MEASURE_VOLTAGE_TASK,
    UTL_VI_APPLY_CAL_MEASURE_CURRENT_TASK,
    UTL_VI_APPLY_CAL_FACTORS_TASK_NUM
  };

  // cal file read write tasks
  enum UTL_VI_CAL_FILE_READ_WRITE_TASK_ENUM
  {
    UTL_VI_CAL_FILE_READ_TASK,
    UTL_VI_CAL_FILE_WRITE_TASK,
    UTL_VI_CAL_FILE_READ_WRITE_TASK_NUM
  };

  // cal temperature tasks
  enum UTL_VI_CAL_TEMPERATURE_TASK_ENUM
  {
    UTL_VI_SET_CAL_TEMPERATURE_BOARD_TASK,
    UTL_VI_GET_CAL_TEMPERATURE_BOARD_TASK,
    UTL_VI_SET_CAL_TEMPERATURE_CHANNEL_TASK,
    UTL_VI_GET_CAL_TEMPERATURE_CHANNEL_TASK,
    UTL_VI_CAL_TEMPERATURE_TASK_NUM
  };


  // bulk supply struct
  struct UTL_VI_BULK_SUPPLY_STRUCT : public UTL_GENERIC_STRUCT
  {
    UTL_VI_BULK_SUPPLY_TASK_ENUM Task;
    const UnsignedS&    Slot;
    const BoolS&        Power;
    FloatS&             Vprog;
    FloatS&             Iprog;
    FloatS&             Vmon;
    FloatS&             Imon;
    FloatS&             Reference;
    BoolS&              Status;

    UTL_VI_BULK_SUPPLY_STRUCT (UTL_VI_BULK_SUPPLY_TASK_ENUM task, const UnsignedS& slot, const BoolS& power, FloatS& vprog, FloatS& iprog, FloatS& vmon, FloatS& imon, FloatS& reference, BoolS& status) :
        Task(task), Slot(slot), Power(power), Vprog(vprog), Iprog(iprog), Vmon(vmon), Imon(imon), Reference(reference), Status(status)
    {
    }
  };

  // cal isink struct
  struct UTL_VI_CAL_ISINK_STRUCT : public UTL_GENERIC_STRUCT
  {
    UTL_VI_CAL_ISINK_TASK_ENUM Task;
    const UnsignedS&          Slot;
    const FloatS&             Value;
    const FloatS&             Range;
    BoolS&                    Status;

    UTL_VI_CAL_ISINK_STRUCT (UTL_VI_CAL_ISINK_TASK_ENUM task, const UnsignedS& slot, const FloatS& value, const FloatS& range, BoolS& status) :
        Task(task), Slot(slot), Value(value), Range(range), Status(status)
    {
    }
  };

  // channel dac struct
  struct UTL_VI_CHANNEL_DAC_STRUCT : public UTL_GENERIC_STRUCT
  {
    UTL_VI_CHANNEL_DAC_TASK_ENUM Task;
    const UnsignedS&          Slot;
    const UnsignedS&          Channel;
    const BoolS&              ISinkDAC;
    const FloatS&             Value;
    const FloatS&             Range;
    UnsignedS&                RawValue;
    BoolS&                    Status;

    UTL_VI_CHANNEL_DAC_STRUCT (UTL_VI_CHANNEL_DAC_TASK_ENUM task, const UnsignedS& slot, const UnsignedS& channel, const BoolS& isinkdac, const FloatS& value, const FloatS& range, UnsignedS& rawvalue, BoolS& status) :
        Task(task), Slot(slot), Channel(channel), ISinkDAC(isinkdac), Value(value), Range(range), RawValue(rawvalue), Status(status)
    {
    }
  };

  // debug struct
  struct UTL_VI_DEBUG_STRUCT : public UTL_GENERIC_STRUCT
  {
    UTL_VI_DEBUG_TASK_ENUM    Task;
    const UnsignedS&          Value;
    const BoolS&              On;

    UTL_VI_DEBUG_STRUCT (UTL_VI_DEBUG_TASK_ENUM task, const UnsignedS& value, const BoolS& on) :
        Task(task), Value(value), On(on)
    {
    }
  };

  // register struct
  struct UTL_VI_REGISTER_STRUCT : public UTL_GENERIC_STRUCT
  {
    UTL_VI_REGISTER_TASK_ENUM Task;
    const UnsignedS&          Slot;
    const UnsignedS&          Channel;
    const UnsignedS&          Address;
    UnsignedS&                Value;

    UTL_VI_REGISTER_STRUCT (UTL_VI_REGISTER_TASK_ENUM task, const UnsignedS& slot, const UnsignedS& channel, const UnsignedS& address, UnsignedS& value) :
        Task(task), Slot(slot), Channel(channel), Address(address), Value(value)
    {
    }
  };


  // reset struct
  struct UTL_VI_RESET_STRUCT : public UTL_GENERIC_STRUCT
  {
    UTL_VI_RESET_TASK_ENUM Task;
    const UnsignedS&          Slot;
    const BoolS&              ProgramISink;
    const BoolS&              ISinkOn;

    UTL_VI_RESET_STRUCT (UTL_VI_RESET_TASK_ENUM task, const UnsignedS& slot, const BoolS& programisink, const BoolS& isinkon) :
        Task(task), Slot(slot), ProgramISink(programisink), ISinkOn(isinkon)
    {
    }
  };

  // serial num struct
  struct UTL_VI_SERIAL_NUM_STRUCT : public UTL_GENERIC_STRUCT
  {
    UTL_VI_SERIAL_NUM_TASK_ENUM Task;
    const UnsignedS&          Slot;
    StringS&            SerialNum;

    UTL_VI_SERIAL_NUM_STRUCT (UTL_VI_SERIAL_NUM_TASK_ENUM task, const UnsignedS& slot, StringS& serialnum) :
        Task(task), Slot(slot), SerialNum(serialnum)
    {
    }
  };

  // temperature struct
  struct UTL_VI_TEMPERATURE_STRUCT : public UTL_GENERIC_STRUCT
  {
    UTL_VI_TEMPERATURE_TASK_ENUM Task;
    const UnsignedS&          Slot;
    const UnsignedS&          Channel;
    const FloatS&             Tmin;
    const FloatS&             Tmax;
    FloatS&                   Temperature;
    BoolS&                    Status;

    UTL_VI_TEMPERATURE_STRUCT (UTL_VI_TEMPERATURE_TASK_ENUM task, const UnsignedS& slot, const UnsignedS& channel, const FloatS& tmin, const FloatS& tmax, FloatS& temperature, BoolS& status) :
        Task(task), Slot(slot), Channel(channel), Tmin(tmin), Tmax(tmax), Temperature(temperature), Status(status)
    {
    }
  };

  // voltmeter struct
  struct UTL_VI_VOLTMETER_STRUCT : public UTL_GENERIC_STRUCT
  {
    UTL_VI_VOLTMETER_TASK_ENUM Task;
    const UnsignedS&          Slot;
    const UnsignedS&          Channel;
    const UnsignedS&          PosInput;
    const UnsignedS&          NegInput;

    UTL_VI_VOLTMETER_STRUCT (UTL_VI_VOLTMETER_TASK_ENUM task, const UnsignedS& slot, const UnsignedS& channel, const UnsignedS& posinput, const UnsignedS& neginput) :
        Task(task), Slot(slot), Channel(channel), PosInput(posinput), NegInput(neginput)
    {
    }
  };

  // forceV struct
  struct UTL_VI_FORCEV_CHANNEL_STRUCT : public UTL_GENERIC_STRUCT
  {
    UTL_VI_FORCEV_CHANNEL_TASK_ENUM Task;
    const UnsignedS&          Slot;
    const UnsignedS&          Channel;
    const FloatS&             Vforce;
    const FloatS&             Vrange;

    UTL_VI_FORCEV_CHANNEL_STRUCT (UTL_VI_FORCEV_CHANNEL_TASK_ENUM task, const UnsignedS& slot, const UnsignedS& channel, const FloatS& vforce, const FloatS& vrange) :
        Task(task), Slot(slot), Channel(channel), Vforce (vforce), Vrange (vrange)
    {
    }
  };

  // set compesation struct
  struct UTL_VI_COMPENSATION_CHANNEL_STRUCT : public UTL_GENERIC_STRUCT
  {
    UTL_VI_COMPENSATION_CHANNEL_TASK_ENUM   Task;
    const UnsignedS&                        Slot;
    const UnsignedS&                        Channel;
    const VI_COMPENSATION_TYPE&             CompType;

    UTL_VI_COMPENSATION_CHANNEL_STRUCT (UTL_VI_COMPENSATION_CHANNEL_TASK_ENUM task, const UnsignedS& slot, const UnsignedS& channel, const VI_COMPENSATION_TYPE& comp_type) :
        Task(task), Slot(slot), Channel(channel), CompType(comp_type)
    {
    }
  };

  // set bandwidth struct
  struct UTL_VI_BANDWIDTH_CHANNEL_STRUCT : public UTL_GENERIC_STRUCT
  {
    UTL_VI_BANDWIDTH_CHANNEL_TASK_ENUM      Task;
    const UnsignedS&                        Slot;
    const UnsignedS&                        Channel;
    const FloatS&                           Bandwidth;

    UTL_VI_BANDWIDTH_CHANNEL_STRUCT (UTL_VI_BANDWIDTH_CHANNEL_TASK_ENUM task, const UnsignedS& slot, const UnsignedS& channel, const FloatS& bandwidth) :
        Task(task), Slot(slot), Channel(channel), Bandwidth(bandwidth)
    {
    }
  };

  // energy measure energy setup struct
  struct UTL_VI_MEASURE_ENERGY_SETUP_STRUCT : public UTL_GENERIC_STRUCT
  {
    UTL_VI_MEASURE_ENERGY_SETUP_TASK_ENUM   Task;
    const UnsignedS&                        Slot;
    const UnsignedS&                        Channel;
    const FloatS&                           Threshold;
    const FloatS&                           Timeout;
    FloatS&                                 Level;
    BoolS&                                  Timedout;
    BoolS&                                  Status;

    UTL_VI_MEASURE_ENERGY_SETUP_STRUCT (UTL_VI_MEASURE_ENERGY_SETUP_TASK_ENUM task, const UnsignedS& slot, const UnsignedS& channel, const FloatS& threshold, const FloatS& timeout,
                                        FloatS& level, BoolS& timedout, BoolS& status) :
        Task(task), Slot(slot), Channel(channel), Threshold(threshold), Timeout(timeout), Level(level), Timedout(timedout), Status(status)
    {
    }
  };

  // measure setup channel struct
  struct UTL_VI_MEASURE_SETUP_CHANNEL_STRUCT : public UTL_GENERIC_STRUCT
  {
    UTL_VI_MEASURE_SETUP_CHANNEL_TASK_ENUM  Task;
    const UnsignedS&                        Slot;
    const UnsignedS&                        Channel;
    const UnsignedS1D&                      Slots;
    const UnsignedS1D&                      Channels;
    const FloatS&                           Range;
    const UnsignedS&                        Samples;
    const UnsignedS1D&                      SamplesArray;
    const VIFilterTypeS&                    Filter;
    const VIMeasureTypeS&                   MeasType;

    UTL_VI_MEASURE_SETUP_CHANNEL_STRUCT (UTL_VI_MEASURE_SETUP_CHANNEL_TASK_ENUM task, const UnsignedS& slot, const UnsignedS& channel, const UnsignedS1D& slots, const UnsignedS1D& channels, 
                                         const FloatS& range, const UnsignedS& samples, const UnsignedS1D& samplesArray, const VIFilterTypeS& filter, const VIMeasureTypeS& measType) :
        Task(task), Slot(slot), Channel(channel), Slots(slots), Channels(channels), Range(range), Samples(samples), SamplesArray(samplesArray), Filter(filter), MeasType(measType)
    {
    }
  };

  // wait for measure done struct
  struct UTL_VI_WAIT_FOR_MEASURE_DONE_STRUCT : public UTL_GENERIC_STRUCT
  {
    UTL_VI_WAIT_FOR_MEASURE_DONE_TASK_ENUM  Task;
    const UnsignedS&                        Slot;
    const UnsignedS&                        Channel;
    const UnsignedS1D&                      Slots;
    const UnsignedS1D&                      Channels;
    const VIMeasureTypeS&                   MeasType;
    const FloatS&                           Timeout;
    BoolS&                                  Timedout;

    UTL_VI_WAIT_FOR_MEASURE_DONE_STRUCT (UTL_VI_WAIT_FOR_MEASURE_DONE_TASK_ENUM task, const UnsignedS& slot, const UnsignedS& channel, const UnsignedS1D& slots, const UnsignedS1D& channels,
                                         const VIMeasureTypeS& measType, const FloatS& timeout, BoolS& timedout) :
        Task(task), Slot(slot), Channel(channel), Slots(slots), Channels(channels), MeasType(measType), Timeout(timeout), Timedout(timedout)
    {
    }
  };

  // wait for read measure struct
  struct UTL_VI_READ_MEASURE_CHANNEL_STRUCT : public UTL_GENERIC_STRUCT
  {
    UTL_VI_READ_MEASURE_CHANNEL_TASK_ENUM   Task;
    const UnsignedS&                        Slot;
    const UnsignedS&                        Channel;
    const VIMeasureTypeS&                   MeasType;
    const UnsignedS&                        Samples;
    const FloatS&                           Range;
    FloatS1D&                               Data;
    FloatS&                                 Value;

    UTL_VI_READ_MEASURE_CHANNEL_STRUCT (UTL_VI_READ_MEASURE_CHANNEL_TASK_ENUM task, const UnsignedS& slot, const UnsignedS& channel, const VIMeasureTypeS& measType, const UnsignedS& samples, 
                                        const FloatS& range, FloatS1D& data, FloatS& value) :
        Task(task), Slot(slot), Channel(channel), MeasType(measType), Samples(samples), Range(range), Data(data), Value(value)
    {
    }
  };

  // voltage alarms struct
  struct UTL_VI_VOLTAGE_ALARMS_STRUCT : public UTL_GENERIC_STRUCT
  {
    UTL_VI_VOLTAGE_ALARMS_TASK_ENUM     Task;
    const UnsignedS&                    Slot;
    UnsignedS&                          OverUnderStatus;

    UTL_VI_VOLTAGE_ALARMS_STRUCT (UTL_VI_VOLTAGE_ALARMS_TASK_ENUM task, const UnsignedS& slot, UnsignedS& overUnderStatus) :
        Task(task), Slot(slot), OverUnderStatus(overUnderStatus)
    {
    }
  };

  // initialize slot struct
  struct UTL_VI_INITIALIZE_SLOT_STRUCT : public UTL_GENERIC_STRUCT
  {
    UTL_VI_INITIALIZE_SLOT_TASK_ENUM    Task;
    const UnsignedS&                    Slot;
    BoolS&                              Status;

    UTL_VI_INITIALIZE_SLOT_STRUCT (UTL_VI_INITIALIZE_SLOT_TASK_ENUM task, const UnsignedS& slot, BoolS& status) :
        Task(task), Slot(slot), Status(status)
    {
    }
  };

  // overpower setup struct
  struct UTL_VI_OVERPOWER_SETUP_STRUCT : public UTL_GENERIC_STRUCT
  {
    UTL_VI_OVERPOWER_SETUP_TASK_ENUM    Task;
    bool                                Enable;

    UTL_VI_OVERPOWER_SETUP_STRUCT (UTL_VI_OVERPOWER_SETUP_TASK_ENUM task, const bool enable) :
        Task(task), Enable(enable)
    {
    }
  };

  //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  // calibration support
  //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

  // set cal factors struct
  struct UTL_VI_SET_CAL_FACTORS_STRUCT : public UTL_GENERIC_STRUCT
  {
    UTL_VI_SET_CAL_FACTORS_TASK_ENUM        Task;
    const UnsignedS&                        Slot;
    const FloatS2D&                         GainsFV;
    const FloatS2D&                         OffsetsFV;
    const FloatS2D&                         GainspMV;
    const FloatS2D&                         OffsetspMV;
    const FloatS2D&                         GainsmMV;
    const FloatS2D&                         OffsetsmMV;
    const FloatS2D&                         GainsMI;
    const FloatS2D&                         OffsetsMI;

    UTL_VI_SET_CAL_FACTORS_STRUCT (UTL_VI_SET_CAL_FACTORS_TASK_ENUM task, const UnsignedS& slot, const FloatS2D& gainsFV, const FloatS2D& offsetsFV, const FloatS2D& gainspMV, 
                                         const FloatS2D& offsetspMV, const FloatS2D& gainsmMV, const FloatS2D& offsetsmMV, const FloatS2D& gainsMI, const FloatS2D& offsetsMI) :
        Task(task), Slot(slot), GainsFV(gainsFV), OffsetsFV(offsetsFV), GainspMV(gainspMV), OffsetspMV(offsetspMV), GainsmMV(gainsmMV), OffsetsmMV(offsetsmMV), GainsMI(gainsMI), OffsetsMI(offsetsMI)
    {
    }
  };

  // set and get cal valid struct
  struct UTL_VI_CAL_VALID_STRUCT : public UTL_GENERIC_STRUCT
  {
    UTL_VI_CAL_VALID_TASK_ENUM          Task;
    const UnsignedS&                    Slot;
    const BoolS&                        Valid;
    BoolS&                              Status;

    UTL_VI_CAL_VALID_STRUCT (UTL_VI_CAL_VALID_TASK_ENUM task, const UnsignedS& slot, const BoolS& valid, BoolS& status) :
        Task(task), Slot(slot), Valid(valid), Status(status)
    {
    }
  };

  // identity numbers struct
  struct UTL_VI_CAL_IDENTITY_NUM_STRUCT : public UTL_GENERIC_STRUCT
  {
    UTL_VI_CAL_IDENTITY_NUM_TASK_ENUM   Task;
    const UnsignedS&                    Slot;
    const StringS&                      SetNumString;
    StringS&                            GetNumString;

    UTL_VI_CAL_IDENTITY_NUM_STRUCT (UTL_VI_CAL_IDENTITY_NUM_TASK_ENUM task, const UnsignedS& slot, const StringS& setNumString, StringS& getNumString) :
        Task(task), Slot(slot), SetNumString(setNumString), GetNumString(getNumString)
    {
    }
  };

  // apply cal factors struct
  struct UTL_VI_APPLY_CAL_FACTORS_STRUCT : public UTL_GENERIC_STRUCT
  {
    UTL_VI_APPLY_CAL_FACTORS_TASK_ENUM      Task;
    const UnsignedS&                        Slot;
    const UnsignedS&                        Channel;
    const FloatS&                           Value;
    const FloatS&                           Range;
    const BoolS&                            IsSenseP;
    FloatS&                                 CalValue;

    UTL_VI_APPLY_CAL_FACTORS_STRUCT (UTL_VI_APPLY_CAL_FACTORS_TASK_ENUM task, const UnsignedS& slot, const UnsignedS& channel, const FloatS& value, const FloatS& range, 
                                         const BoolS& isSenseP, FloatS& calValue) :
        Task(task), Slot(slot), Channel(channel), Value(value), Range(range), IsSenseP(isSenseP), CalValue(calValue)
    {
    }
  };

  // cal file read write struct
  struct UTL_VI_CAL_FILE_READ_WRITE_STRUCT : public UTL_GENERIC_STRUCT
  {
    UTL_VI_CAL_FILE_READ_WRITE_TASK_ENUM    Task;
    const UnsignedS&                        Slot;
    BoolS&                                  Status;

    UTL_VI_CAL_FILE_READ_WRITE_STRUCT (UTL_VI_CAL_FILE_READ_WRITE_TASK_ENUM task, const UnsignedS& slot, BoolS& status) :
        Task(task), Slot(slot), Status(status)
    {
    }
  };

  // cal temperature struct
  struct UTL_VI_CAL_TEMPERATURE_STRUCT : public UTL_GENERIC_STRUCT
  {
    UTL_VI_CAL_TEMPERATURE_TASK_ENUM    Task;
    const UnsignedS&                    Slot;
    const UnsignedS&                    Channel;
    const FloatS&                       SetTemperature;
    FloatS&                             GetTemperature;

    UTL_VI_CAL_TEMPERATURE_STRUCT (UTL_VI_CAL_TEMPERATURE_TASK_ENUM task, const UnsignedS& slot, const UnsignedS& channel, const FloatS& setTemperature, FloatS& getTemperature) :
        Task(task), Slot(slot), Channel(channel), SetTemperature(setTemperature), GetTemperature(getTemperature)
    {
    }
  };

}

/// @endcond
