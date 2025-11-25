/*******************************************************************\
* (c) Copyright 2016-2017, LTX-Credence Corporation                *
*   This computer program includes Confidential, Proprietary       *
*   Information and is a trade secret of LTX-Credence.             *
*   LTX-Credence grants you a license to modify, copy, and use the *
*   code for your internal purposes only.  All other use,          *
*   exploitation, disclosure, and/or reproduction is prohibited    *
*   unless authorized in writing by an officer of LTX-Credence.    *
*   All Rights Reserved.                                           *
*   LTX-Credence Corporation provides no warranty and assumes no   *
*   liability for any defects that may be included in this code,   *
*   your use of the code, or the results of your use of this code, *
*   either direct or indirect.  In no event will LTX-Credence be   *
*   liable to you for any loss, claim, or damages arising out of   *
*   or relating in any way to your use of the code.                *
\*******************************************************************/

// .h is intentionally non self contained (see comment in .h)
// and requires prior necessary inclusions.



#include "dps1.h"
#include "dps1_vi_gdt.h"

#include "config/phx_dps1/DPS1Globals.h"
#include "XDB/Phoenix/derived/registers/PHX_DPS1.h"

// Note - as a debugging aide, output to std::cerr will appear in the DataViewer
//#define DPS1_DEBUG_LAST_MEASURE_TYPE

using namespace LTXC;
using namespace LTXC::PHX_DPS1::SEG1::HHOG;

namespace {
  unsigned int const DPS1_MEASURE_AVGCOUNT_MAX(256);
  double const DPS1_DOUBLE_LSB(1e-12); // tolerance for double value (16 digits)

  enum DPS1_VI_GDT_PR
  {
    DPS1_VI_GDT_PR_INVALID_MEASURE_VALUE = VI_GDT_PR_NUMBER + 1,
    DPS1_VI_GDT_PR_BOARD_TEMP,
    DPS1_VI_GDT_PR_POWER_MONITOR_READING,
    DPS1_VI_GDT_PR_POWER_MONITOR_QUOTIENT
  };

  static UTL_GDT_PROPERTY* prGDT_MeasureResult = NULL;
  static bool reportChanPowerUsage(false);
}

// Pass the instrument state to the GDT properties.
// The PinML that the GDT passes is created at run time out of the
// channels it is interested in. They are typically stored in the first
// active site, but we do not want to impose such a limitation.
// There is a service that can create such a PinML out of an
// array of tester resources. The pin and data iterators used by the
// driver infrastructure know how to handle such PinMLs.
// All pin-based instrument Get APIs return M1D types and the GDT
// property Set APIs should accept PinML and M1D types or single-site
// types along with a pin index and a site. The latter can be used also
// for non-pin-based instruments.
// Note that such a call will be made for each hardware type of the pins of
// interest. This is because each hardware type may imply a different set of
// properties to get. The GDT infrastructure must provide a way for this code
// to find out if a given property is applicable to the hardware type and its
// XML respectively and only then the corresponding instrument APIs should be
// called.

void DPS1_VI_GDT_Instrument::GetProperties (const UTL::PinML& pins)
{
  // Read the data from the driver and pass it to GDT only for the
  // properties that are valid for the current XML/HW type:

  // Pin site loops are necessary if a GUI property needs to be modified
  // specifically based on M1D data read from the instrument. This can be
  // graying/ungraying out, recalculation, coloring, etc.
  const int npins = pins.GetNumPins();

  IntM1D alarms(npins);
  alarms = VI.ReadAlarms(pins, VI_ALARM_NONE);

  VIConnectPathM1D connectPath = VI.GetConnectPath(pins);
  FloatM1D invalidMeasVal = VI.GetInvalidMeasureValue(pins);
  VIMeasureTypeM1D mType = VI.GetMeasureType(pins);
  // Only call trigger API's for DPS1 pins (errors get reported for DPS1_AS_DPS16 pins)
  ConnectStateM1D startTrigState(npins, CONNECT_OFF);
  ConnectStateM1D stepTrigState(npins, CONNECT_OFF);
  if ( !isHwTypeDps16Compa ) {
    startTrigState = VI.GetMeasureTriggerConnectState(pins, VI_TRIGGER_START);
    stepTrigState =  VI.GetMeasureTriggerConnectState(pins, VI_TRIGGER_STEP);
  }

  // Get the Temperature & Power information for the slots associated with these pins:sites
  // Need to use the property manager directly since no user (VI) API exists to obtain this information
  FloatM1D boardTemperature(npins);
  viPropMgr.ReadProperty(VI_PR_READ_TEMPERATURE, pins, boardTemperature, UTL_VOID);

  FloatM1D chanPowerUsed(npins);
  if ( reportChanPowerUsage ) {
    UTL_VI_READ_POWER_STRUCT chanPowerInfo(UTL_VI_READ_POWER_CHAN_INFO_TASK, chanPowerUsed);
    viPropMgr.ReadProperty(VI_PR_READ_POWER, pins, chanPowerInfo);
    chanPowerUsed.SetUnits("W");
  }

  FloatM1D boardPowerUsed(npins);
  FloatM1D boardPowerLimit(npins);
  UTL_VI_READ_POWER_STRUCT boardPowerInfo(UTL_VI_READ_POWER_BOARD_INFO_TASK, boardPowerUsed, boardPowerLimit);
  viPropMgr.ReadProperty(VI_PR_READ_POWER, pins, boardPowerInfo);

  if ( PropertyExists(VI_GDT_PR_CONNECT_PATH) )
    SetPropertyValueIntM1D(VI_GDT_PR_CONNECT_PATH, pins, connectPath);

  if ( PropertyExists(VI_GDT_PR_MEASURE_TYPE) )
    SetPropertyValueIntM1D (VI_GDT_PR_MEASURE_TYPE, pins, mType);

  if ( PropertyExists(VI_GDT_PR_MEASURE_SAMPLES) )
    SetPropertyValueUnsignedM1D (VI_GDT_PR_MEASURE_SAMPLES, pins, VI.GetMeasureSamples(pins));

  if ( PropertyExists(VI_GDT_PR_MEASURE_DELAY) )
    SetPropertyValueFloatM1D (VI_GDT_PR_MEASURE_DELAY, pins, VI.GetMeasureDelay(pins));

  if ( PropertyExists(VI_GDT_PR_MEASURE_AVERAGE_COUNT) )
    SetPropertyValueUnsignedM1D (VI_GDT_PR_MEASURE_AVERAGE_COUNT, pins, VI.GetSamplesAverageCount(pins));

  if ( PropertyExists(VI_GDT_PR_MEASURE_FILTER_FREQ) )
    SetPropertyValueFloatM1D (VI_GDT_PR_MEASURE_FILTER_FREQ, pins, VI.GetMeasureFilterFrequency(pins));

  if ( PropertyExists(DPS1_VI_GDT_PR_INVALID_MEASURE_VALUE) )
    SetPropertyValueFloatM1D (DPS1_VI_GDT_PR_INVALID_MEASURE_VALUE, pins, invalidMeasVal);

  // For DPS1x, all pins participating in a measurement will have the same trigger source and sample count

  IntM1D lastMType(npins);
  lastMType = GetPropertyValueIntM1D(VI_GDT_PR_LAST_MEASURE_TYPE, pins);
#ifdef DPS1_DEBUG_LAST_MEASURE_TYPE
  std::cerr << "GetProperties(VI_GDT_PR_LAST_MEASURE_TYPE) : pins= " << pins << "; lastMType= " << lastMType << std::endl;
#endif
  for ( SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter ) {
#ifdef DPS1_DEBUG_LAST_MEASURE_TYPE
    std::cerr << "  Site[" << *siter << "]" << std::endl;
#endif
    for ( int pIdx = 0; pIdx < npins; pIdx++ ) {
      if ( lastMType[*siter][pIdx] <= VI_MEASURE_UNDEFINED ) {
#ifdef DPS1_DEBUG_LAST_MEASURE_TYPE
        std::cerr << "    SetPropertyValueIntS(VI_GDT_PR_LAST_MEASURE_TYPE, pIdx=" << pIdx << ", site=" << *siter << ", " << VI_MEASURE_UNDEFINED << ")" << std::endl;
#endif
        SetPropertyValueIntS(VI_GDT_PR_LAST_MEASURE_TYPE, pIdx, *siter, VI_MEASURE_UNDEFINED);
      }
    }
  }

  unsigned measSamples(GetPropertyValueUnsignedS(VI_GDT_PR_MEASURE_SAMPLES, pins[0]));
  UnsignedM expectedMeasureCount((lastMType <= VI_MEASURE_UNDEFINED) ? 0 :
      ((CONNECT_OFF == stepTrigState[*(ActiveSites.Begin())][0]) && (measSamples <= DPS1_MEASURE_AVGCOUNT_MAX)) ? 1 : measSamples);
  UnsignedM1D count(npins);
  VI.ReadMeasureCount(pins, count, expectedMeasureCount);

  if ( PropertyExists(VI_GDT_PR_MEASURE_COUNT) )
    SetPropertyValueUnsignedM1D (VI_GDT_PR_MEASURE_COUNT, pins, count);

  if ( PropertyExists(VI_GDT_PR_GATE_STATE) )
    SetPropertyValueIntM1D (VI_GDT_PR_GATE_STATE, pins, VI.GetGateState(pins));

  if ( PropertyExists(VI_GDT_PR_ICLAMP_MAX) )
    SetPropertyValueFloatM1D (VI_GDT_PR_ICLAMP_MAX, pins, VI.GetClampImax(pins));

  if ( PropertyExists(VI_GDT_PR_VFORCE) )
    SetPropertyValueFloatM1D (VI_GDT_PR_VFORCE, pins, VI.GetForceV(pins));

  if ( PropertyExists(VI_GDT_PR_VFORCE_RANGE) )
    SetPropertyValueFloatM1D (VI_GDT_PR_VFORCE_RANGE, pins, VI.GetForceVRange(pins));

  if ( PropertyExists(VI_GDT_PR_MEASURE_VRANGE) )
    SetPropertyValueFloatM1D (VI_GDT_PR_MEASURE_VRANGE, pins, VI.GetMeasureVRange(pins));

  if ( PropertyExists(VI_GDT_PR_MEASURE_IRANGE) )
    SetPropertyValueFloatM1D (VI_GDT_PR_MEASURE_IRANGE, pins, VI.GetMeasureIRange(pins));

  if ( PropertyExists(VI_GDT_PR_MEAS_TRIG_START_SYNCREF) ) {
    if ( isHwTypeDps16Compa ) {
      StringM1D emptySyncRef(npins, "");
      SetPropertyValueStringM1D (VI_GDT_PR_MEAS_TRIG_START_SYNCREF, pins, emptySyncRef);
    } else
      SetPropertyValueStringM1D (VI_GDT_PR_MEAS_TRIG_START_SYNCREF, pins, VI.GetMeasureTriggerSyncRef(pins, VI_TRIGGER_START));
  }

  if ( PropertyExists(VI_GDT_PR_MEAS_TRIG_STEP_SYNCREF) ) {
    if ( isHwTypeDps16Compa ) {
      StringM1D emptySyncRef(npins, "");
      SetPropertyValueStringM1D (VI_GDT_PR_MEAS_TRIG_STEP_SYNCREF, pins, emptySyncRef);
    } else
      SetPropertyValueStringM1D (VI_GDT_PR_MEAS_TRIG_STEP_SYNCREF, pins, VI.GetMeasureTriggerSyncRef(pins, VI_TRIGGER_STEP));
  }

  if ( PropertyExists(VI_GDT_PR_KELVIN_THRESHOLD) )
    SetPropertyValueFloatM1D (VI_GDT_PR_KELVIN_THRESHOLD, pins, VI.GetKelvinAlarmThreshold(pins));

  for ( SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter ) {
    for ( int pIdx = 0; pIdx < npins; pIdx++ ) {
      // Alarms
      if ( PropertyExists(VI_GDT_PR_ALARM_GATE) ) {
        if ( VI_ALARM_GATE == (alarms[*siter][pIdx] & VI_ALARM_GATE) ) {
          SetPropertyValueBoolS (VI_GDT_PR_ALARM_GATE, pIdx, *siter, 1);
        } else {
          SetPropertyValueBoolS (VI_GDT_PR_ALARM_GATE, pIdx, *siter, 0);
        }
      }
      if ( PropertyExists(VI_GDT_PR_ALARM_CLAMP) ) {
        if ( VI_ALARM_CLAMP == (alarms[*siter][pIdx] & VI_ALARM_CLAMP) ) {
          SetPropertyValueBoolS (VI_GDT_PR_ALARM_CLAMP, pIdx, *siter, 1);
        } else {
          SetPropertyValueBoolS (VI_GDT_PR_ALARM_CLAMP, pIdx, *siter, 0);
        }
      }
      if ( PropertyExists(VI_GDT_PR_ALARM_KELVIN_HIGH) ) {
        if ( VI_ALARM_KELVIN_HIGH == (alarms[*siter][pIdx] & VI_ALARM_KELVIN_HIGH) ) {
          SetPropertyValueBoolS (VI_GDT_PR_ALARM_KELVIN_HIGH, pIdx, *siter, 1);
        } else {
          SetPropertyValueBoolS (VI_GDT_PR_ALARM_KELVIN_HIGH, pIdx, *siter, 0);
        }
      }
      if ( PropertyExists(VI_GDT_PR_ALARM_KELVIN_LOW) ) {
        if ( VI_ALARM_KELVIN_LOW == (alarms[*siter][pIdx] & VI_ALARM_KELVIN_LOW) ) {
          SetPropertyValueBoolS (VI_GDT_PR_ALARM_KELVIN_LOW, pIdx, *siter, 1);
        } else {
          SetPropertyValueBoolS (VI_GDT_PR_ALARM_KELVIN_LOW, pIdx, *siter, 0);
        }
      }
      if ( PropertyExists(VI_GDT_PR_ALARM_TRIGGER) ) {
        if ( VI_ALARM_TRIGGER == (alarms[*siter][pIdx] & VI_ALARM_TRIGGER) ) {
          SetPropertyValueBoolS (VI_GDT_PR_ALARM_TRIGGER, pIdx, *siter, 1);
        } else {
          SetPropertyValueBoolS (VI_GDT_PR_ALARM_TRIGGER, pIdx, *siter, 0);
        }
      }
      if ( PropertyExists(VI_GDT_PR_ALARM_MEASURE_OVERFLOW) ) {
        if ( VI_ALARM_MEASURE_OVERFLOW == (alarms[*siter][pIdx] & VI_ALARM_MEASURE_OVERFLOW) ) {
          SetPropertyValueBoolS (VI_GDT_PR_ALARM_MEASURE_OVERFLOW, pIdx, *siter, 1);
        } else {
          SetPropertyValueBoolS (VI_GDT_PR_ALARM_MEASURE_OVERFLOW, pIdx, *siter, 0);
        }
      }

      // Measure Setup
      if ( PropertyExists(VI_GDT_PR_MEASURE_IRELAY) && PropertyExists(VI_GDT_PR_MEASURE_VRELAY) ) {
        if ( VI_MEASURE_I == mType[*siter][pIdx] ) {
          SetPropertyValueBoolS (VI_GDT_PR_MEASURE_IRELAY, pIdx, *siter, 1);
          SetPropertyValueBoolS (VI_GDT_PR_MEASURE_VRELAY, pIdx, *siter, 0);
        } else {
          SetPropertyValueBoolS (VI_GDT_PR_MEASURE_IRELAY, pIdx, *siter, 0);
          SetPropertyValueBoolS (VI_GDT_PR_MEASURE_VRELAY, pIdx, *siter, 1);
        }
      }

      // Last Measurement
      // TODO - If handling measurements made from outside GDT, the best way to determine the last measurement type is to read the raw first sample and decode the info contained in it
      if ( 0 == count[*siter][pIdx] ) {
        if ( PropertyExists(VI_GDT_PR_MEASURE_VALUE) ) {
          SetPropertyValueFloatS (VI_GDT_PR_MEASURE_VALUE, pIdx, *siter, invalidMeasVal[*siter][pIdx]);
          prGDT_MeasureResult->set_unit_string("");
        }
      }

      // Temperature & Power
      if ( PropertyExists(DPS1_VI_GDT_PR_BOARD_TEMP) ) {
        SetPropertyValueFloatS (DPS1_VI_GDT_PR_BOARD_TEMP, pIdx, *siter, boardTemperature[*siter][pIdx]);
      }
      if ( PropertyExists(DPS1_VI_GDT_PR_POWER_MONITOR_READING) ) {
        SetPropertyValueFloatS (DPS1_VI_GDT_PR_POWER_MONITOR_READING, pIdx, *siter, boardPowerUsed[*siter][pIdx]);
      }
      if ( PropertyExists(DPS1_VI_GDT_PR_POWER_MONITOR_QUOTIENT) ) {
        FloatS powerQuotient((boardPowerUsed[*siter][pIdx] / boardPowerLimit[*siter][pIdx]) * 100.0);
        SetPropertyValueFloatS (DPS1_VI_GDT_PR_POWER_MONITOR_QUOTIENT, pIdx, *siter, powerQuotient);
      }
      if ( reportChanPowerUsage ) {
        std::cerr << "Power used by DPS1 " << pins[pIdx] << ".Site[" << *siter << "] = " << chanPowerUsed[*siter][pIdx] << "W" << std::endl;
      }

      // Triggers
      if ( PropertyExists(VI_GDT_PR_MEAS_TRIG_START_STATE) ) {
        if ( CONNECT_ON == startTrigState[*siter][pIdx] ) {
          SetPropertyValueBoolS (VI_GDT_PR_MEAS_TRIG_START_STATE, pIdx, *siter, 1);
        } else {
          SetPropertyValueBoolS (VI_GDT_PR_MEAS_TRIG_START_STATE, pIdx, *siter, 0);
        }
      }
      if ( PropertyExists(VI_GDT_PR_MEAS_TRIG_STEP_STATE) ) {
        if ( CONNECT_ON == stepTrigState[*siter][pIdx] ) {
          SetPropertyValueBoolS (VI_GDT_PR_MEAS_TRIG_STEP_STATE, pIdx, *siter, 1);
        } else {
          SetPropertyValueBoolS (VI_GDT_PR_MEAS_TRIG_STEP_STATE, pIdx, *siter, 0);
        }
      }

      // Connection
      if ( PropertyExists(VI_GDT_PR_CONNECT_PATH) ) {
        if ( PropertyExists(VI_GDT_PR_CONNECT_DUT_FORCE_RELAY) ) {
          if ( VI_TO_DUT == connectPath[*siter][pIdx] ) {
            SetPropertyValueBoolS (VI_GDT_PR_CONNECT_DUT_FORCE_RELAY, pIdx, *siter, 1);
          } else {
            SetPropertyValueBoolS (VI_GDT_PR_CONNECT_DUT_FORCE_RELAY, pIdx, *siter, 0);
          }
        }
        if ( PropertyExists(VI_GDT_PR_CONNECT_MODE_HS) ) {
          if ( VI_TO_DUT == connectPath[*siter][pIdx] ) {
            SetPropertyValueIntS(VI_GDT_PR_CONNECT_MODE_HS, pIdx, *siter, 1);
          } else {
            SetPropertyValueIntS(VI_GDT_PR_CONNECT_MODE_HS, pIdx, *siter, 0);
          }
        }
        if ( PropertyExists(VI_GDT_PR_CONNECT_DUT_HIGH_SENSE_RELAY) ) {
          if ( VI_TO_DUT == connectPath[*siter][pIdx] ) {
            SetPropertyValueBoolS (VI_GDT_PR_CONNECT_DUT_HIGH_SENSE_RELAY, pIdx, *siter, 1);
          } else {
            SetPropertyValueBoolS (VI_GDT_PR_CONNECT_DUT_HIGH_SENSE_RELAY, pIdx, *siter, 0);
          }
        }
      }
    }
  }
}

// This method is called for one channel at a time.
// The purpose is to find properties which are related with the ones which
// are not applied yet and modify them in the GDT. This method does not
// interact with the hardware.

void DPS1_VI_GDT_Instrument::CheckProperties (const UTL::PinM&  pin)
{
  // Check if specific properties have new values for the given pin,
  // then modify the data or the state of the related properties accordingly.
  // If a property does not exist for the given pin then PropertyHasNewValue should return false.
}

void DPS1_VI_GDT_Instrument::ApplyProperties (const UTL::PinM&  pin)
{
  // For each instrument statement, check if all corresponding
  // properties exist and if any of them have new values, call the statement.
  // Do the same for enums, getting the value as integer.

  // Constraints, Config, Ripple, Waveform, Transient Detect - N/A

  // Connect
  if ( PropertyExists(VI_GDT_PR_CONNECT_PATH) && PropertyHasNewValue(VI_GDT_PR_CONNECT_PATH, pin) ) {
    const int path = GetPropertyValueIntS(VI_GDT_PR_CONNECT_PATH, pin);
    if ( VI_DISCONNECTED == path ) {
      VI.Disconnect(pin);
    } else {
      VI.Connect(pin, VI_TO_DUT, VI_MODE_REMOTE);
    }
  }

  // Trigger
  if ( (PropertyExists(VI_GDT_PR_MEAS_TRIG_START_STATE) && PropertyExists(VI_GDT_PR_MEAS_TRIG_START_SYNCREF)) &&
       (PropertyHasNewValue(VI_GDT_PR_MEAS_TRIG_START_STATE, pin) || PropertyHasNewValue(VI_GDT_PR_MEAS_TRIG_START_SYNCREF, pin)) ) {
    const bool    tMeasState   = GetPropertyValueBoolS(VI_GDT_PR_MEAS_TRIG_START_STATE, pin);
    const StringS tMeasSyncRef = GetPropertyValueStringS(VI_GDT_PR_MEAS_TRIG_START_SYNCREF, pin);
    const bool   empty_syncref = (tMeasSyncRef.Length() < 1);

    if ( tMeasState && PropertyHasNewValue(VI_GDT_PR_MEAS_TRIG_START_STATE, pin) && empty_syncref ) {
      UTL_ReportError(UTL_ERR_INVALID_CONTEXT, "[GDT] Start Measure Trigger SyncRef name is not yet specified.", pin,
          NO_SITES, UTL_VOID, __FILE__, __LINE__);
    }

    if ( !empty_syncref && (tMeasState || PropertyHasNewValue(VI_GDT_PR_MEAS_TRIG_START_SYNCREF, pin)) ) {
      VI.ConnectMeasureTrigger(pin, VI_TRIGGER_START, tMeasSyncRef);
    } else {
      VI.DisconnectMeasureTrigger(pin, VI_TRIGGER_START);
    }
  }

  if ( (PropertyExists(VI_GDT_PR_MEAS_TRIG_STEP_STATE) && PropertyExists(VI_GDT_PR_MEAS_TRIG_STEP_SYNCREF)) &&
       (PropertyHasNewValue(VI_GDT_PR_MEAS_TRIG_STEP_STATE, pin) || PropertyHasNewValue(VI_GDT_PR_MEAS_TRIG_STEP_SYNCREF, pin)) ) {
    const bool    tMeasState   = GetPropertyValueBoolS(VI_GDT_PR_MEAS_TRIG_STEP_STATE, pin);
    const StringS tMeasSyncRef = GetPropertyValueStringS(VI_GDT_PR_MEAS_TRIG_STEP_SYNCREF, pin);
    const bool   empty_syncref = (tMeasSyncRef.Length() < 1);

    if ( tMeasState && PropertyHasNewValue(VI_GDT_PR_MEAS_TRIG_STEP_STATE, pin) && empty_syncref ) {
      UTL_ReportError(UTL_ERR_INVALID_CONTEXT, "[GDT] Step Measure Trigger SyncRef name is not yet specified.", pin,
          NO_SITES, UTL_VOID, __FILE__, __LINE__);
    }

    if ( !empty_syncref && (tMeasState || PropertyHasNewValue(VI_GDT_PR_MEAS_TRIG_STEP_SYNCREF, pin)) ) {
      VI.ConnectMeasureTrigger(pin, VI_TRIGGER_STEP, tMeasSyncRef);
    } else {
      VI.DisconnectMeasureTrigger(pin, VI_TRIGGER_STEP);
    }
  }

  // Force & Clamps
  if ( PropertyExists(VI_GDT_PR_ICLAMP_MAX) && PropertyExists(VI_GDT_PR_VFORCE) && PropertyExists(VI_GDT_PR_VFORCE_RANGE) ) {
    if ( PropertyHasNewValue(VI_GDT_PR_ICLAMP_MAX, pin) || PropertyHasNewValue(VI_GDT_PR_VFORCE, pin) || PropertyHasNewValue(VI_GDT_PR_VFORCE_RANGE, pin) ) {
      FloatS vforce = GetPropertyValueFloatS(VI_GDT_PR_VFORCE, pin);
      FloatS vrange = GetPropertyValueFloatS(VI_GDT_PR_VFORCE_RANGE, pin);
      FloatS isrc   = GetPropertyValueFloatS(VI_GDT_PR_ICLAMP_MAX, pin);
      VI.Force(pin, VI_FORCE_V, vforce, vrange, isrc);
    }
  }

  // Gate State
  if ( PropertyExists(VI_GDT_PR_GATE_STATE) && PropertyHasNewValue(VI_GDT_PR_GATE_STATE, pin) ) {
    const int gState = GetPropertyValueIntS(VI_GDT_PR_GATE_STATE, pin);
    VI.Gate(pin, static_cast<VI_GATE_STATE>(gState));
  }

  // Measure
  if ( PropertyExists(VI_GDT_PR_MEASURE_TYPE) && PropertyHasNewValue(VI_GDT_PR_MEASURE_TYPE, pin) ) {
    // only exception, set the measure type directly in the property since there is no language call to do this otherwise
    VIMeasureTypeM1D mType(1);
    mType = static_cast<VI_MEASURE_TYPE>(GetPropertyValueIntS(VI_GDT_PR_MEASURE_TYPE, pin));
    viPropMgr.WriteProperty(VI_PR_MEASURE_TYPE, pin, mType);
  }

  if ( PropertyExists(VI_GDT_PR_MEASURE_SAMPLES) && PropertyHasNewValue(VI_GDT_PR_MEASURE_SAMPLES, pin) )
    VI.SetMeasureSamples(pin, GetPropertyValueUnsignedS(VI_GDT_PR_MEASURE_SAMPLES, pin));

  if ( PropertyExists(VI_GDT_PR_MEASURE_DELAY) && PropertyHasNewValue(VI_GDT_PR_MEASURE_DELAY, pin) )
    VI.SetMeasureDelay(pin, FloatS(GetPropertyValueFloatS(VI_GDT_PR_MEASURE_DELAY, pin) + DPS1_DOUBLE_LSB));

  if ( PropertyExists(VI_GDT_PR_MEASURE_AVERAGE_COUNT) && PropertyHasNewValue(VI_GDT_PR_MEASURE_AVERAGE_COUNT, pin) )
    VI.SetSamplesAverageCount(pin, GetPropertyValueUnsignedS(VI_GDT_PR_MEASURE_AVERAGE_COUNT, pin));

  if ( PropertyExists(VI_GDT_PR_MEASURE_FILTER_FREQ) && PropertyHasNewValue(VI_GDT_PR_MEASURE_FILTER_FREQ, pin) )
    VI.SetMeasureFilter(pin, VI_FILTER_LOW_PASS, GetPropertyValueFloatS(VI_GDT_PR_MEASURE_FILTER_FREQ, pin));

  if ( PropertyExists(DPS1_VI_GDT_PR_INVALID_MEASURE_VALUE) && PropertyHasNewValue(DPS1_VI_GDT_PR_INVALID_MEASURE_VALUE, pin) )
    VI.SetInvalidMeasureValue(pin, GetPropertyValueFloatM1D(DPS1_VI_GDT_PR_INVALID_MEASURE_VALUE, pin));

  if ( PropertyExists(VI_GDT_PR_MEASURE_IRANGE) && PropertyHasNewValue(VI_GDT_PR_MEASURE_IRANGE, pin) ) {
      const double iRange = GetPropertyValueFloatS(VI_GDT_PR_MEASURE_IRANGE, pin);
      VI.SetMeasureIRange(pin, iRange);
  }

  if ( PropertyExists(VI_GDT_PR_MEASURE_VRANGE) && PropertyHasNewValue(VI_GDT_PR_MEASURE_VRANGE, pin) ) {
      const double vRange = GetPropertyValueFloatS(VI_GDT_PR_MEASURE_VRANGE, pin);
      VI.SetMeasureVRange(pin, vRange);
  }

  // Compensation (Nothing needed in GDT for this - yet)

  // Miscellaneous
  if ( PropertyExists(VI_GDT_PR_KELVIN_THRESHOLD) && PropertyHasNewValue(VI_GDT_PR_KELVIN_THRESHOLD, pin) )
    VI.SetKelvinAlarmThreshold(pin, GetPropertyValueFloatS(VI_GDT_PR_KELVIN_THRESHOLD, pin));
}

// The purpose of this method is to perform an operation on the given pins.
// It is naturally called for one hardware type at a time since the operation
// buttons are only available in the diagrams and those are hardware type specific.

void DPS1_VI_GDT_Instrument::DoOperation (const UTL::PinML& pins, int operationId)
{
  int const npins(pins.GetNumPins());
  //std::cerr << "=> DoOperation[" << operationId << "] " << pins << std::endl;
  switch ( operationId ) {
  // general GDT operations
  case VI_GDT_OP_INITIALIZE : {
    VI.Initialize(pins);
    if ( PropertyExists(VI_GDT_PR_LAST_MEASURE_TYPE) ) {
      IntM1D mType(npins);
      mType = VI_MEASURE_UNDEFINED;
      SetPropertyValueIntM1D(VI_GDT_PR_LAST_MEASURE_TYPE, pins, mType);
    }
    break;
  }
  case VI_GDT_OP_READ_ALARMS : { // This operation is actually used to try and clear alarms
    IntM1D Alarms = VI.ReadAlarms(pins, VI_ALARM_ALLBITS);
    break;
  }
  // measure GDT operations
  // Note: Measure Samples Mode is not currently supported from the GDT panels.
  //       One concept to support it is to show the results in a plot.
  case VI_GDT_OP_MEASURE_INITIALIZE : {
    VI.InitializeMeasure(pins);
    if ( PropertyExists(VI_GDT_PR_LAST_MEASURE_TYPE) ) {
      IntM1D mType(npins);
      mType = VI_MEASURE_UNDEFINED;
      SetPropertyValueIntM1D(VI_GDT_PR_LAST_MEASURE_TYPE, pins, mType);
    }
    break;
  }
  case VI_GDT_OP_MEASURE_CLEAR : {
    VI.ClearMeasurements(pins);
    if ( PropertyExists(VI_GDT_PR_LAST_MEASURE_TYPE) ) {
      IntM1D mType(npins);
      mType = VI_MEASURE_UNDEFINED;
      SetPropertyValueIntM1D(VI_GDT_PR_LAST_MEASURE_TYPE, pins, mType);
    }
    break;
  }
  case VI_GDT_OP_MEASURE : {
    FloatM1D results(npins);
    if ( PropertyExists(VI_GDT_PR_MEASURE_TYPE) && PropertyExists(VI_GDT_PR_MEASURE_SIMULATED_VALUE) && PropertyExists(VI_GDT_PR_LAST_MEASURE_TYPE) ) {
      const IntM1D mType(GetPropertyValueIntM1D(VI_GDT_PR_MEASURE_TYPE, pins));
      FloatM1D simValue(GetPropertyValueFloatM1D(VI_GDT_PR_MEASURE_SIMULATED_VALUE, pins));
      if ( mType.AllNotEqual(VI_MEASURE_V) ) {
        simValue.SetUnits("A");
        VI.MeasureIAverage(pins, results, simValue);
        //results.SetUnits("A");
      } else {
        simValue.SetUnits("V");
        VI.MeasureVAverage(pins, results, simValue);
        //results.SetUnits("V");
      }
      SetPropertyValueIntM1D(VI_GDT_PR_LAST_MEASURE_TYPE, pins, mType);
    }
    if ( PropertyExists(VI_GDT_PR_MEASURE_VALUE) ) {
      SetPropertyValueFloatM1D(VI_GDT_PR_MEASURE_VALUE, pins, results);
      prGDT_MeasureResult->set_unit_string(results.GetUnits());
    }
    break;
  }
  case VI_GDT_OP_MEASURE_START : {
    if ( PropertyExists(VI_GDT_PR_MEASURE_TYPE) && PropertyExists(VI_GDT_PR_LAST_MEASURE_TYPE) ) {
      const IntM1D mType(GetPropertyValueIntM1D(VI_GDT_PR_MEASURE_TYPE, pins));
      if ( mType.AllNotEqual(VI_MEASURE_V) ) {
        VI.StartMeasure(pins, VI_MEASURE_I, VI_MEASURE_AVERAGE);
      } else {
        VI.StartMeasure(pins, VI_MEASURE_V, VI_MEASURE_AVERAGE);
      }
      SetPropertyValueIntM1D(VI_GDT_PR_LAST_MEASURE_TYPE, pins, mType);
    }
    if ( PropertyExists(VI_GDT_PR_MEASURE_VALUE) && PropertyExists(DPS1_VI_GDT_PR_INVALID_MEASURE_VALUE) ) {
      SetPropertyValueFloatM1D(VI_GDT_PR_MEASURE_VALUE, pins, GetPropertyValueFloatM1D(DPS1_VI_GDT_PR_INVALID_MEASURE_VALUE, pins));
      prGDT_MeasureResult->set_unit_string("");
    }
    break;
  }
  case VI_GDT_OP_MEASURE_READ_AVE : {
    FloatM1D results(npins);
    FloatM1D simValue(npins, UTL_FAIL_VALUE);
    if ( PropertyExists(VI_GDT_PR_MEASURE_SIMULATED_VALUE) ) {
      simValue = GetPropertyValueFloatM1D(VI_GDT_PR_MEASURE_SIMULATED_VALUE, pins);
    } else if ( PropertyExists(DPS1_VI_GDT_PR_INVALID_MEASURE_VALUE) ) {
      simValue = GetPropertyValueFloatM1D(DPS1_VI_GDT_PR_INVALID_MEASURE_VALUE, pins);
    }
    VI.ReadMeasureAverage(pins, results, simValue);
    if ( PropertyExists(VI_GDT_PR_LAST_MEASURE_TYPE) ) {
      IntS lastMType(GetPropertyValueIntS(VI_GDT_PR_LAST_MEASURE_TYPE, pins[0]));
      results.SetUnits((VI_MEASURE_I == lastMType) ? "A" : "V");
    }
    if ( PropertyExists(VI_GDT_PR_MEASURE_VALUE) ) {
      SetPropertyValueFloatM1D(VI_GDT_PR_MEASURE_VALUE, pins, results);
      prGDT_MeasureResult->set_unit_string(results.GetUnits());
    }
    break;
  }
  default:
    break;
  }
}

// Creates the GDT properties. The enumerated lists are supposed to be loaded
// by the GDT infrastructure from the physical drivers that will be responsible
// for the XML files when such a file is selected.
// Registration of GDT properties requires an ID, name, type, units, editable
// flag and optional tool tip and property check flags.
//
// Note that registering a GDT property here determines if it appears in the
// spreadsheet but the order is set by the GDT property enum

int DPS1_VI_GDT_Instrument::Initialize(void)
{
  int const hwType(GetHardwareType());
  if ( hwType == DPS1_DRIVER::GetHardwareType(UTL_PHX_HWTYPE_DPS1_AS_DPS16) ) {
    isHwTypeDps16Compa = true;
  } else if ( hwType != DPS1_DRIVER::GetHardwareType(UTL_PHX_HWTYPE_DPS1) ) {
    UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, "[GDT] Unsupported Hardware Type", NO_SITES, UTL_VOID, __FILE__, __LINE__);
    return(-1);
  }

  // NOTE: below is the effective constructor used for UTL_GDT_PROPERTY. The last argument indicates whether to call CheckProperties or not. It is defaulted to not.
  // UTL_GDT_PROPERTY(const char *name, GDT_PROPERTY_TYPE typ, const char *unitsString, int editable, const char *toolTip = NULL, int checkProperty = 0);
  // Create and register properties by specifying an ID, name, type, units, editable flag and optional tool tip and property check flags.

  // Alarms
  RegisterProperty (VI_GDT_PR_ALARM_GATE,
      new UTL_GDT_PROPERTY ("LED_Alarm_Gate", GDT_PROPERTY_TYPE_BOOLEAN,
                            NULL, false, "Slot Power Overload"));

  RegisterProperty (VI_GDT_PR_ALARM_CLAMP,
      new UTL_GDT_PROPERTY ("LED_Alarm_Clamp", GDT_PROPERTY_TYPE_BOOLEAN,
                            NULL, false, "IClamp in VF mode"));

  RegisterProperty (VI_GDT_PR_ALARM_KELVIN_HIGH,
      new UTL_GDT_PROPERTY ("LED_Alarm_KelvinH", GDT_PROPERTY_TYPE_BOOLEAN,
                            NULL, false, "HF-HS exceeds Kelvin Alarm Threshold"));

  RegisterProperty (VI_GDT_PR_ALARM_KELVIN_LOW,
      new UTL_GDT_PROPERTY ("LED_Alarm_KelvinL", GDT_PROPERTY_TYPE_BOOLEAN,
                            NULL, false, "LF-LS exceeds Kelvin Alarm Threshold"));

  RegisterProperty (VI_GDT_PR_ALARM_TRIGGER,
      new UTL_GDT_PROPERTY ("LED_Alarm_Trigger", GDT_PROPERTY_TYPE_BOOLEAN,
                            NULL, false, "Insufficient interval between triggers"));

  RegisterProperty (VI_GDT_PR_ALARM_MEASURE_OVERFLOW,
      new UTL_GDT_PROPERTY ("LED_Alarm_MeasOverFlow", GDT_PROPERTY_TYPE_BOOLEAN,
                            NULL, false, "Capture Mem Full"));

  // Measure Setup
  RegisterProperty (VI_GDT_PR_MEASURE_TYPE,
      new UTL_GDT_PROPERTY ("MeasTypeControl", GDT_PROPERTY_TYPE_ENUM,
                            NULL, true, "Type of next measurement"));

  RegisterProperty (VI_GDT_PR_MEASURE_SAMPLES,
      new UTL_GDT_PROPERTY ("MeasSampleCount", GDT_PROPERTY_TYPE_UINT,
                            NULL, true, "Number of samples in measurement"));

  RegisterProperty (VI_GDT_PR_MEASURE_DELAY,
      new UTL_GDT_PROPERTY ("MeasDelay", GDT_PROPERTY_TYPE_FLOAT,
                            "s", true, "Time interval between samples"));

  RegisterProperty (VI_GDT_PR_MEASURE_AVERAGE_COUNT,
      new UTL_GDT_PROPERTY ("MeasAvgCount", GDT_PROPERTY_TYPE_UINT,
                            NULL, true, "Number of readings per sample"));

  RegisterProperty (VI_GDT_PR_MEASURE_FILTER_FREQ,
      new UTL_GDT_PROPERTY ("MeasFilterFco", GDT_PROPERTY_TYPE_FLOAT,
                            "Hz", true, "LPF Cutoff Frequency"));

  RegisterProperty (DPS1_VI_GDT_PR_INVALID_MEASURE_VALUE,
      new UTL_GDT_PROPERTY ("MeasInvalValue", GDT_PROPERTY_TYPE_FLOAT,
                            NULL, true, "Value to use for invalid measurements"));

  RegisterProperty (VI_GDT_PR_MEASURE_SIMULATED_VALUE,
      new UTL_GDT_PROPERTY ("MeasSimValue", GDT_PROPERTY_TYPE_FLOAT,
                            NULL, true, "Value to use for simulated reading"));

  RegisterProperty (VI_GDT_PR_MEASURE_IRELAY,
      new UTL_GDT_PROPERTY("MeasIRangeRelay", GDT_PROPERTY_TYPE_BOOLEAN, NULL, false, NULL));

  RegisterProperty (VI_GDT_PR_MEASURE_IRANGE,
      new UTL_GDT_PROPERTY ("MeasIRange", GDT_PROPERTY_TYPE_DOUBLE,
                            "A", true, "Current Measure range"));

  RegisterProperty (VI_GDT_PR_MEASURE_VRELAY,
      new UTL_GDT_PROPERTY("MeasVRangeRelay", GDT_PROPERTY_TYPE_BOOLEAN, NULL, false, NULL));

  RegisterProperty (VI_GDT_PR_MEASURE_VRANGE,
      new UTL_GDT_PROPERTY ("MeasVRange", GDT_PROPERTY_TYPE_DOUBLE,
                            "V", true, "Voltage Measure range"));

  // Last Measurement
  RegisterProperty (VI_GDT_PR_MEASURE_VALUE,
      prGDT_MeasureResult = new UTL_GDT_PROPERTY ("LastMeasValue", GDT_PROPERTY_TYPE_DOUBLE,
                            NULL, false, "Last measured value"));

  RegisterProperty (VI_GDT_PR_MEASURE_COUNT,
      new UTL_GDT_PROPERTY ("LastReadCount", GDT_PROPERTY_TYPE_UINT,
                            NULL, false, "Number of measured samples"));

  RegisterProperty (VI_GDT_PR_LAST_MEASURE_TYPE,
      new UTL_GDT_PROPERTY ("Last Measure Type", GDT_PROPERTY_TYPE_ENUM,
                            NULL, false, "Type of last measurement"));

  // Temperature & Power
  RegisterProperty (DPS1_VI_GDT_PR_BOARD_TEMP,
      new UTL_GDT_PROPERTY ("BoardTemperature", GDT_PROPERTY_TYPE_DOUBLE,
                            NULL, false, "Board Temperature @ Outlet Sensor"));

  RegisterProperty (DPS1_VI_GDT_PR_POWER_MONITOR_READING,
      new UTL_GDT_PROPERTY ("PowerUsed", GDT_PROPERTY_TYPE_DOUBLE,
                            "W", false, "Board Power Consumed"));

  RegisterProperty (DPS1_VI_GDT_PR_POWER_MONITOR_QUOTIENT,
      new UTL_GDT_PROPERTY ("PowerQuotient", GDT_PROPERTY_TYPE_DOUBLE,
                            NULL, false, "Percent of Board Power Limit"));

  // Force
  RegisterProperty (VI_GDT_PR_GATE_STATE,
      new UTL_GDT_PROPERTY ("GateState", GDT_PROPERTY_TYPE_ENUM,
                            NULL, true, "On or Off(FV=0)"));

  RegisterProperty (VI_GDT_PR_ICLAMP_MAX,
      new UTL_GDT_PROPERTY ("MaxIsource", GDT_PROPERTY_TYPE_DOUBLE,
                            "A", true, "Maximum Current Clamp (FV mode only)"));

  RegisterProperty (VI_GDT_PR_VFORCE,
      new UTL_GDT_PROPERTY ("ForceV", GDT_PROPERTY_TYPE_DOUBLE,
                            "V", true, "Voltage Force value"));

  RegisterProperty (VI_GDT_PR_VFORCE_RANGE,
      new UTL_GDT_PROPERTY ("ForceVRange", GDT_PROPERTY_TYPE_DOUBLE,
                            "V", true, "Voltage Force range"));

  // Trigger
  RegisterProperty (VI_GDT_PR_MEAS_TRIG_START_STATE,
      new UTL_GDT_PROPERTY ("StartMeasTrigState", GDT_PROPERTY_TYPE_BOOLEAN,
                            NULL, !isHwTypeDps16Compa, "Start Measure Trigger State"));

  RegisterProperty (VI_GDT_PR_MEAS_TRIG_STEP_STATE,
      new UTL_GDT_PROPERTY ("StepMeasTrigState", GDT_PROPERTY_TYPE_BOOLEAN,
                            NULL, !isHwTypeDps16Compa, "Step Measure Trigger State"));

  RegisterProperty (VI_GDT_PR_MEAS_TRIG_START_SYNCREF,
      new UTL_GDT_PROPERTY ("StartMeasTrigSyncRef", GDT_PROPERTY_TYPE_STRING,
                            NULL, !isHwTypeDps16Compa, "Start Measure Trigger SyncRef"));

  RegisterProperty (VI_GDT_PR_MEAS_TRIG_STEP_SYNCREF,
      new UTL_GDT_PROPERTY ("StepMeasTrigSyncRef", GDT_PROPERTY_TYPE_STRING,
                            NULL, !isHwTypeDps16Compa, "Step Measure Trigger SyncRef"));


  // Connect
  RegisterProperty (VI_GDT_PR_CONNECT_MODE_HS,
      new UTL_GDT_PROPERTY ("ConnectMode", GDT_PROPERTY_TYPE_ENUM,
                            NULL, false, "Sense connect"));

  RegisterProperty (VI_GDT_PR_CONNECT_DUT_HIGH_SENSE_RELAY,
      new UTL_GDT_PROPERTY("DUTSenseRelay", GDT_PROPERTY_TYPE_BOOLEAN, NULL, false, NULL));

  RegisterProperty (VI_GDT_PR_CONNECT_PATH,
      new UTL_GDT_PROPERTY ("ConnectPath", GDT_PROPERTY_TYPE_ENUM,
                            NULL, true, "DUT connect"));

  RegisterProperty (VI_GDT_PR_CONNECT_DUT_FORCE_RELAY,
      new UTL_GDT_PROPERTY("DUTForceRelay", GDT_PROPERTY_TYPE_BOOLEAN, NULL, false, NULL));


  // Kelvin
  RegisterProperty (VI_GDT_PR_KELVIN_THRESHOLD,
      new UTL_GDT_PROPERTY ("KelvinAlarmThreshold", GDT_PROPERTY_TYPE_DOUBLE,
                            "V", !isHwTypeDps16Compa, "HF-HS & LF-LS deltaV that trips the Kelvin Alarm"));

  // Create and register operations. Again, the ID is passed to the constructor.
  RegisterOperation(VI_GDT_OP_INITIALIZE,         new UTL_GDT_OPERATION("Initialize"));
  RegisterOperation(VI_GDT_OP_READ_ALARMS,        new UTL_GDT_OPERATION("Clear Alarms"));
  RegisterOperation(VI_GDT_OP_MEASURE_INITIALIZE, new UTL_GDT_OPERATION("Init Meas"));
  RegisterOperation(VI_GDT_OP_MEASURE_CLEAR,      new UTL_GDT_OPERATION("Clear Meas"));
  RegisterOperation(VI_GDT_OP_MEASURE_START,      new UTL_GDT_OPERATION("Start Meas"));
  RegisterOperation(VI_GDT_OP_MEASURE,            new UTL_GDT_OPERATION("Measure Immed"));
  RegisterOperation(VI_GDT_OP_MEASURE_READ_AVE,   new UTL_GDT_OPERATION("Read Meas Avg"));

  reportChanPowerUsage = !!::getenv("DPS1_REPORT_CHAN_POWER_USAGE");

  InitializeSpecific();
  return 0;
}

void DPS1_VI_GDT_Instrument::InitializeSpecific()
{
  // register the GDT panel for the hardware type
  char const *hwTypeName((false == isHwTypeDps16Compa) ? UTL_PHX_HWTYPE_DPS1 : UTL_PHX_HWTYPE_DPS1_AS_DPS16);
  int  const  hwType(GetHardwareType());
  RegisterPanel(DPS1_VI::DRIVER_NAME, VI_GDT_PANEL_MAIN, new UTL_GDT_PANEL("GDT_DPS1_VI_Link", "dps1_vi_gdt.xml", hwTypeName, hwType));

  // register the all possible enum values for this physical GDT instrument
  LoadEnum( VI_GDT_PR_CONNECT_MODE_HS, 0, "VI_MODE_LOCAL",  VI_MODE_LOCAL );
  LoadEnum( VI_GDT_PR_CONNECT_MODE_HS, 1, "VI_MODE_REMOTE", VI_MODE_REMOTE );

  LoadEnum( VI_GDT_PR_CONNECT_PATH, 0, "VI_DISCONNECTED", VI_DISCONNECTED);
  LoadEnum( VI_GDT_PR_CONNECT_PATH, 1, "VI_TO_DUT",       VI_TO_DUT);

  LoadEnum( VI_GDT_PR_GATE_STATE, 0, "VI_GATE_OFF_LOZ", VI_GATE_OFF_LOZ );
  LoadEnum( VI_GDT_PR_GATE_STATE, 1, "VI_GATE_ON",      VI_GATE_ON );

  LoadEnum( VI_GDT_PR_MEASURE_TYPE, 0, "VI_MEASURE_I", VI_MEASURE_I );
  LoadEnum( VI_GDT_PR_MEASURE_TYPE, 1, "VI_MEASURE_V", VI_MEASURE_V );

  LoadEnum( VI_GDT_PR_LAST_MEASURE_TYPE, 0, "VI_MEASURE_UNDEFINED", VI_MEASURE_UNDEFINED );
  LoadEnum( VI_GDT_PR_LAST_MEASURE_TYPE, 1, "VI_MEASURE_I",         VI_MEASURE_I );
  LoadEnum( VI_GDT_PR_LAST_MEASURE_TYPE, 2, "VI_MEASURE_V",         VI_MEASURE_V );
}
