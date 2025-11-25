/*************************************************************************\
* (c) Copyright 2015-2015, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
*                                                                         *
* PD2 VI GDT                                                            *
\*************************************************************************/

#include "pd2gdt.h"
#include "config/phx_pd1/PD1Globals.h"
namespace {
  char const DRIVER_NAME[] = "pd2";
  double const PD_VRANGE_10V = 10.0;
  double const PD_VRANGE_20V = 20.0;
 
  enum PD2X_VI_GDT_PR {
    VI_GDT_PR_VFORCE_CONTINUITY = VI_GDT_PR_NUMBER + 1,
    VI_GDT_PR_VFORCE_LEAKAGE,
    VI_GDT_PR_CONNECT_VFORCE_PIN_RELAY_CONTINUITY,
    VI_GDT_PR_CONNECT_VFORCE_PIN_RELAY_LEAKAGE,
    VI_GDT_PR_CONNECT_VFORCE_RELAY_CONTINUITY,
    VI_GDT_PR_CONNECT_VFORCE_RELAY_LEAKAGE,
    VI_GDT_PR_CONNECT_ALT_INPUT_RELAY_CONTINUITY,
    VI_GDT_PR_CONNECT_ALT_INPUT_RELAY_LEAKAGE,
    VI_GDT_PR_OUTPUT_RESISTANCE_VALUE_CONTINUITY,
    VI_GDT_PR_OUTPUT_RESISTANCE_VALUE_LEAKAGE,
    VI_GDT_PR_HVDAC_FORCE,
    VI_GDT_PR_VOLTAGE_FORCE_RANGE,
    VI_GDT_PR_CONNECT_CONTINUITY_HVDAC_RELAY,
    VI_GDT_PR_CONNECT_LEAKAGE_HVDAC_RELAY,
    VI_GDT_PR_CONNECT_CONTINUITY_VFORCE_HVDAC_DUT_RELAY,
    VI_GDT_PR_CONNECT_LEAKAGE_VFORCE_HVDAC_DUT_RELAY,
    VI_GDT_PR_CONNECT_DUT_RELAY
  };
  enum VI_PD2X_VFORCE_RANGE
  {
    VI_GDT_PD2X_VRANGE_10V,  
    VI_GDT_PD2X_VRANGE_20V  
  };
}

PD2_GDT_Instrument::PD2_GDT_Instrument(UTL_PROPERTY_MANAGER const &viPropMgr, int hwType) :
  UTL_GDT_INSTRUMENT(VI_GDT_NAME, hwType), viPropMgr(viPropMgr)
{
}

// Creates the GDT properties. The enumerated lists are supposed to be loaded
// by the GDT infrastructure from the physical drivers that will be responsible
// for the XML files when such a file is selected.
// Registration of GDT properties requires an ID, name, type, units, editable
// flag and optional tool tip and property check flags.
//
// Note that registering a GDT property here determines if it appears in the
// spreadsheet but the order is set by the GDT property enum
int PD2_GDT_Instrument::Initialize()
{
  //NOTE : below is the effective constructor used for UTL_GDT_PROPERTY. Note the last argument indicated whether to call CheckProperties or not. It is defaulted to not.
  // UTL_GDT_PROPERTY(const char *name, GDT_PROPERTY_TYPE typ, const char *unitsString, int editable, const char *toolTip = NULL, int checkProperty = 0);
  // Create and register properties by specifying an ID, name, type, units, editable flag and optional tool tip and property check flags.

  RegisterProperty(VI_GDT_PR_CONNECT_DUT_RELAY, new UTL_GDT_PROPERTY("Connect DUT Relay", GDT_PROPERTY_TYPE_BOOLEAN, 0, false, "Connect Dut Relay"));
  RegisterProperty(VI_GDT_PR_HVDAC_FORCE, new UTL_GDT_PROPERTY("HVDAC Force", GDT_PROPERTY_TYPE_FLOAT, "V", false, "High Voltage Dac value to force"));
  RegisterProperty(VI_GDT_PR_VOLTAGE_FORCE_RANGE, new UTL_GDT_PROPERTY("Force Range", GDT_PROPERTY_TYPE_ENUM, 0, true, "VI_GDT_PD2X_VRANGE_10V,VI_GDT_PD2X_VRANGE_20V"));
  RegisterProperty(VI_GDT_PR_VFORCE_CONTINUITY, new UTL_GDT_PROPERTY("Continuity Vforce", GDT_PROPERTY_TYPE_FLOAT, "V", true, "Continuity Voltage value to force"));
  RegisterProperty(VI_GDT_PR_VFORCE_LEAKAGE, new UTL_GDT_PROPERTY("Leakage Vforce", GDT_PROPERTY_TYPE_FLOAT, "V", true, "Leakage Voltage value to force"));
  //RegisterProperty(VI_GDT_PR_VFORCE_RANGE_CONTINUITY, new UTL_GDT_PROPERTY("Continuity Vforce Range", GDT_PROPERTY_TYPE_FLOAT, "V", false, "Continuity Voltage force range to use"));
  //RegisterProperty(VI_GDT_PR_VFORCE_RANGE_LEAKAGE, new UTL_GDT_PROPERTY("Leakage Vforce Range", GDT_PROPERTY_TYPE_FLOAT, "V", false, "Leakage Voltage force range to use"));
  RegisterProperty(VI_GDT_PR_VCLAMP_MAX, new UTL_GDT_PROPERTY("Maximum V Clamp", GDT_PROPERTY_TYPE_FLOAT, "V", false, "Maximum voltage for V clamp"));
  RegisterProperty(VI_GDT_PR_VCLAMP_MIN, new UTL_GDT_PROPERTY("Minimum V Clamp", GDT_PROPERTY_TYPE_FLOAT, "V", false, "Minimum voltage for V clamp"));
  RegisterProperty(VI_GDT_PR_MEASURE_VALUE, new UTL_GDT_PROPERTY("Measurement", GDT_PROPERTY_TYPE_FLOAT, "V", false, "Measurement made"));
  RegisterProperty(VI_GDT_PR_MEASURE_MODE, new UTL_GDT_PROPERTY("Measure Mode", GDT_PROPERTY_TYPE_ENUM, 0, true, "Average or Samples"));
  RegisterProperty(VI_GDT_PR_MEASURE_VRANGE, new UTL_GDT_PROPERTY("Measure Vrange", GDT_PROPERTY_TYPE_FLOAT, "V", false, "Voltage range to use for measurement"));
  RegisterProperty(VI_GDT_PR_MEASURE_SAMPLES, new UTL_GDT_PROPERTY("Measure Samples", GDT_PROPERTY_TYPE_UINT, 0, true, "Number of samples in measurement"));
  RegisterProperty(VI_GDT_PR_MEASURE_AVERAGE_COUNT, new UTL_GDT_PROPERTY("Measure Average Count", GDT_PROPERTY_TYPE_UINT, 0, true, "Measure Samples Average Count"));
  RegisterProperty(VI_GDT_PR_MEASURE_DELAY, new UTL_GDT_PROPERTY("Measure Delay", GDT_PROPERTY_TYPE_FLOAT,  "s", true, "Time to delay between samples"));
  RegisterProperty(VI_GDT_PR_MEASURE_SIMULATED_VALUE, new UTL_GDT_PROPERTY("Simulated Value", GDT_PROPERTY_TYPE_FLOAT, "V", true, "Value to use for simulated reading"));
  RegisterProperty(VI_GDT_PR_MEASURE_COUNT, new UTL_GDT_PROPERTY("Measure Count", GDT_PROPERTY_TYPE_UINT, 0, false, "Measurement samples"));
  RegisterProperty(VI_GDT_PR_CONNECT_PATH, new UTL_GDT_PROPERTY("Connect Path", GDT_PROPERTY_TYPE_ENUM, 0, true, "VI_TO_DUT,VI_LOOPBACK,VI_DISCONNECTED"));
  RegisterProperty(VI_GDT_PR_CONNECT_MODE_HS, new UTL_GDT_PROPERTY("Connect Mode HS", GDT_PROPERTY_TYPE_ENUM, 0, true, "VI_MODE_VM,VI_MODE_LOCAL,VI_MODE_THROUGH"));
//  RegisterProperty(VI_GDT_PR_CONNECT_MODE_LS, new UTL_GDT_PROPERTY("Connect Mode LS", GDT_PROPERTY_TYPE_ENUM, 0, true, "Local or Remote for Low Sense or DZ"));
  RegisterProperty(VI_GDT_PR_CONNECT_CONTINUITY_HVDAC_RELAY, new UTL_GDT_PROPERTY("Continuity HVDAC Relay", GDT_PROPERTY_TYPE_BOOLEAN, 0, false, "Continuity HVDAC Relay"));
  RegisterProperty(VI_GDT_PR_CONNECT_LEAKAGE_HVDAC_RELAY, new UTL_GDT_PROPERTY("Leakage HVDAC Relay", GDT_PROPERTY_TYPE_BOOLEAN, 0, false, "Leakage HVDAC Relay"));
//  RegisterProperty(VI_GDT_PR_CONNECT_CONTINUITY_VFORCE_HVDAC_DUT_RELAY, new UTL_GDT_PROPERTY("Continuity VForce HVDac Dut Relay", GDT_PROPERTY_TYPE_BOOLEAN, 0, false, "Continuity VForce HVDAC Dut Relay"));
//  RegisterProperty(VI_GDT_PR_CONNECT_LEAKAGE_VFORCE_HVDAC_DUT_RELAY, new UTL_GDT_PROPERTY("Leakage VForce HVDac Dut Relay", GDT_PROPERTY_TYPE_BOOLEAN, 0, false, "Leakage VForce HVDAC Dut Relay"));
  RegisterProperty(VI_GDT_PR_CONNECT_VFORCE_PIN_RELAY_CONTINUITY, new UTL_GDT_PROPERTY("Continuity Vforce Pin Relay", GDT_PROPERTY_TYPE_BOOLEAN, 0, false, "Continuity Vforce per Pin"));
  RegisterProperty(VI_GDT_PR_CONNECT_VFORCE_PIN_RELAY_LEAKAGE, new UTL_GDT_PROPERTY("Leakage Vforce Pin Relay", GDT_PROPERTY_TYPE_BOOLEAN, 0, false, "Leakage Vforce per Pin"));
  RegisterProperty(VI_GDT_PR_CONNECT_VFORCE_RELAY_CONTINUITY, new UTL_GDT_PROPERTY("Continuity Vforce Relay", GDT_PROPERTY_TYPE_BOOLEAN, 0, false, "Continuity Voltage Force Relay"));
  RegisterProperty(VI_GDT_PR_CONNECT_VFORCE_RELAY_LEAKAGE, new UTL_GDT_PROPERTY("Leakage Vforce Relay", GDT_PROPERTY_TYPE_BOOLEAN, 0, false, "Leakage Voltage Force Relay"));
  RegisterProperty(VI_GDT_PR_CONNECT_ALT_INPUT_RELAY_CONTINUITY, new UTL_GDT_PROPERTY("Continuity ALT Input Relay", GDT_PROPERTY_TYPE_BOOLEAN, 0, false, "Continuity ALT Input"));
  RegisterProperty(VI_GDT_PR_CONNECT_ALT_INPUT_RELAY_LEAKAGE, new UTL_GDT_PROPERTY("Leakage ALT Input Relay", GDT_PROPERTY_TYPE_BOOLEAN, 0, false, "Leakage ALT Input"));
  RegisterProperty(VI_GDT_PR_MEAS_TRIG_START_STATE, new UTL_GDT_PROPERTY("Start Measure Trig State", GDT_PROPERTY_TYPE_BOOLEAN, 0, true, "Connect State for Measure Start Trigger"));
  RegisterProperty(VI_GDT_PR_MEAS_TRIG_START_SYNCREF, new UTL_GDT_PROPERTY("Start Measure Trig SyncRef", GDT_PROPERTY_TYPE_STRING, 0, true, "SyncRef for Measure Start Trigger"));
  RegisterProperty(VI_GDT_PR_MEAS_TRIG_STEP_STATE, new UTL_GDT_PROPERTY("Step Measure Trig State", GDT_PROPERTY_TYPE_BOOLEAN, 0, true, "Connect State for Measure Step Trigger"));
  RegisterProperty(VI_GDT_PR_MEAS_TRIG_STEP_SYNCREF, new UTL_GDT_PROPERTY("Step Measure Trig SyncRef", GDT_PROPERTY_TYPE_STRING, 0, true, "SyncRef for Measure Step Trigger"));
  RegisterProperty(VI_GDT_PR_MEAS_TRIG_DELAY, new UTL_GDT_PROPERTY("Measure Trig Delay", GDT_PROPERTY_TYPE_FLOAT, "s", true, "Measure Trigger delay"));
//  RegisterProperty(VI_GDT_PR_TIMEOUT, new UTL_GDT_PROPERTY("Timeout", GDT_PROPERTY_TYPE_FLOAT, "s", true, "Timeout (0 to disable timeout)"));
  RegisterProperty(VI_GDT_PR_SOURCE, new UTL_GDT_PROPERTY("Source", GDT_PROPERTY_TYPE_ENUM, 0, true, "VI_SOURCE_LOAD_CONTINUITY,VI_SOURCE_LOAD_LEAKAGE"));
  RegisterProperty(VI_GDT_PR_OUTPUT_RESISTANCE_VALUE_CONTINUITY, new UTL_GDT_PROPERTY("Continuity Output Resistance", GDT_PROPERTY_TYPE_FLOAT, "Ohm", false, "Continuity Output Load Resistance"));
  RegisterProperty(VI_GDT_PR_OUTPUT_RESISTANCE_VALUE_LEAKAGE, new UTL_GDT_PROPERTY("Leakage Output Resistance", GDT_PROPERTY_TYPE_FLOAT, "Ohm", false, "Leakage Output Load Resistance"));

  // Create and register an operation. Again, the ID is passed to the constructor.
  RegisterOperation(VI_GDT_OP_INITIALIZE, new UTL_GDT_OPERATION("Initialize"));
  RegisterOperation(VI_GDT_OP_MEASURE_INITIALIZE, new UTL_GDT_OPERATION("Init Meas"));
  RegisterOperation(VI_GDT_OP_MEASURE_START, new UTL_GDT_OPERATION("Start Meas"));
  RegisterOperation(VI_GDT_OP_MEASURE_READ_AVE, new UTL_GDT_OPERATION("Read Ave"));
  RegisterOperation(VI_GDT_OP_MEASURE, new UTL_GDT_OPERATION("Measure Immed"));

  InitializeSpecific(); // defined by each physical driver GDT instrument
  return 0;
}

void PD2_GDT_Instrument::InitializeSpecific()
{
  char const *xmlFile = "pd2.xml";

  RegisterPanel(DRIVER_NAME, VI_GDT_PANEL_MAIN, new UTL_GDT_PANEL("GDT_PD2_Link", xmlFile, LTXC::UTL_PHX_HWTYPE_PD2, GetHardwareType()));

  // register the all possible enum values for this physical GDT instrument
  int idx(-1);
  LoadEnum(VI_GDT_PR_CONNECT_PATH, ++idx, "VI_TO_DUT", VI_TO_DUT);
  LoadEnum(VI_GDT_PR_CONNECT_PATH, ++idx, "VI_LOOPBACK", VI_LOOPBACK);
  LoadEnum(VI_GDT_PR_CONNECT_PATH, ++idx, "VI_DISCONNECTED", VI_DISCONNECTED);

  idx = -1;
  LoadEnum(VI_GDT_PR_VOLTAGE_FORCE_RANGE, ++idx, "VI_GDT_PD2X_VRANGE_10V", VI_GDT_PD2X_VRANGE_10V);
  LoadEnum(VI_GDT_PR_VOLTAGE_FORCE_RANGE, ++idx, "VI_GDT_PD2X_VRANGE_20V", VI_GDT_PD2X_VRANGE_20V);

  idx = -1;
  LoadEnum(VI_GDT_PR_CONNECT_MODE_HS, ++idx, "VI_MODE_VM", VI_MODE_VM);
  LoadEnum(VI_GDT_PR_CONNECT_MODE_HS, ++idx, "VI_MODE_LOCAL", VI_MODE_LOCAL);
  LoadEnum(VI_GDT_PR_CONNECT_MODE_HS, ++idx, "VI_MODE_THROUGH", VI_MODE_THROUGH);

  idx = -1;
  LoadEnum(VI_GDT_PR_MEAS_TRIG_START_STATE, ++idx, "CONNECT_OFF", CONNECT_OFF);
  LoadEnum(VI_GDT_PR_MEAS_TRIG_START_STATE, ++idx, "CONNECT_ON", CONNECT_ON);
  idx = -1;
  LoadEnum(VI_GDT_PR_MEAS_TRIG_STEP_STATE, ++idx, "CONNECT_OFF", CONNECT_OFF);
  LoadEnum(VI_GDT_PR_MEAS_TRIG_STEP_STATE, ++idx, "CONNECT_ON", CONNECT_ON);
  idx = -1;
  LoadEnum(VI_GDT_PR_MEASURE_MODE, ++idx, "VI_MEASURE_AVERAGE", VI_MEASURE_AVERAGE);
  LoadEnum(VI_GDT_PR_MEASURE_MODE, ++idx, "VI_MEASURE_SAMPLES", VI_MEASURE_SAMPLES);

  idx = -1;
  LoadEnum(VI_GDT_PR_SOURCE, ++idx, "VI_SOURCE_LOAD_CONTINUITY", VI_SOURCE_LOAD_CONTINUITY);
  LoadEnum(VI_GDT_PR_SOURCE, ++idx, "VI_SOURCE_LOAD_LEAKAGE", VI_SOURCE_LOAD_LEAKAGE);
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
void PD2_GDT_Instrument::GetProperties(PinML const &pins)
{
  // Read the data from the driver and pass it to GDT only for the
  // properties that are valid for the current XML/HW type:

  // Pin site loops are necessary if a GUI property needs to be modified
  // specifically based on M1D data read from the instrument. This can be
  // graying/ungraying out, recalculation, coloring, etc.
  int	const npins(pins.GetNumPins());
  // miscellaneous
  VISourceM1D const &source(VI.GetSource(pins));
  //std::cout << "GetProperties:: source = " << source << std::endl;
  SetPropertyValueIntM1D(VI_GDT_PR_SOURCE, pins, source);

  VIConnectModeM1D connectModeBoardCont(npins), connectModeBoardLeak(npins);
  VI.SetSource(pins, VI_SOURCE_LOAD_CONTINUITY);
  viPropMgr.GetProperty(VI_PR_LS_CONNECT_MODE, pins, connectModeBoardCont);
  SetPropertyValueFloatM1D(VI_GDT_PR_OUTPUT_RESISTANCE_VALUE_CONTINUITY, pins, VI.ReadOutputResistance(pins));
  VI.SetSource(pins, VI_SOURCE_LOAD_LEAKAGE);
  viPropMgr.GetProperty(VI_PR_LS_CONNECT_MODE, pins, connectModeBoardLeak);
  SetPropertyValueFloatM1D(VI_GDT_PR_OUTPUT_RESISTANCE_VALUE_LEAKAGE, pins, VI.ReadOutputResistance(pins));
  
  if (source.GetDataConfig() == SV_SCALAR_S)
    VI.SetSource(pins, source.GetScalarValue());
  else {
    PinML pinsCont, pinsLeak;
    for (int pIdx = 0; pIdx < npins; ++pIdx)
      if (VI_SOURCE_LOAD_CONTINUITY == source[*ActiveSites.Begin()][pIdx])
        pinsCont += pins[pIdx];
      else
        pinsLeak += pins[pIdx];
    VI.SetSource(pinsCont, VI_SOURCE_LOAD_CONTINUITY);
    VI.SetSource(pinsLeak, VI_SOURCE_LOAD_LEAKAGE);
  }
  //std::cout<<pins<<" cont "<<connectModeBoardCont<<" leak "<<connectModeBoardLeak<<std::endl;
  // connection
                                                   
  SetPropertyValueIntM1D(VI_GDT_PR_CONNECT_PATH, pins, VI.GetConnectPath(pins));
  VIConnectModeM1D const &connectMode(VI.GetConnectMode(pins));
  SetPropertyValueIntM1D(VI_GDT_PR_CONNECT_MODE_HS, pins, connectMode);

  FloatM1D const &vForceRange(VI.GetForceVRange(pins));
  //std::cout << "Pins " << pins << std::endl;
  //std::cout << "vForceRange = "  << vForceRange << " first vForceRange = " << vForceRange[*(ActiveSites.Begin())][0] << std::endl;
  //std::cout << "vForce = " << VI.GetForceV(pins) << std::endl;
  // connection, force and miscellaneous with temporary modification of source
  FloatM1D const &vForce(VI.GetForceV(pins));
  for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter)
    for (int pIdx = 0; pIdx < npins; ++pIdx) {
      bool isConnectModeBoardContLocal(connectModeBoardCont[*siter][pIdx]==VI_MODE_LOCAL);
      bool isConnectModeBoardLeakLocal(connectModeBoardLeak[*siter][pIdx]==VI_MODE_LOCAL);
      bool isConnectModeBoardContThrough(connectModeBoardCont[*siter][pIdx]==VI_MODE_THROUGH);
      bool isConnectModeBoardLeakThrough(connectModeBoardLeak[*siter][pIdx]==VI_MODE_THROUGH);

      if (vForceRange[*siter][pIdx] <= PD_VRANGE_10V) {
          SetPropertyValueBoolS(VI_GDT_PR_CONNECT_VFORCE_RELAY_CONTINUITY, pIdx, *siter, isConnectModeBoardContLocal);
          SetPropertyValueBoolS(VI_GDT_PR_CONNECT_VFORCE_RELAY_LEAKAGE, pIdx, *siter, isConnectModeBoardLeakLocal);
          SetPropertyValueBoolS(VI_GDT_PR_CONNECT_CONTINUITY_HVDAC_RELAY, pIdx, *siter, false);
          SetPropertyValueBoolS(VI_GDT_PR_CONNECT_LEAKAGE_HVDAC_RELAY, pIdx, *siter, false);
          if (isConnectModeBoardContLocal || isConnectModeBoardContThrough) {
              SetPropertyValueFloatS(VI_GDT_PR_HVDAC_FORCE, pIdx, *siter, 0.0);
              SetPropertyValueFloatS(VI_GDT_PR_VFORCE_CONTINUITY, pIdx, *siter, vForce[*siter][pIdx]);
          } else {
              SetPropertyValueFloatS(VI_GDT_PR_VFORCE_LEAKAGE, pIdx, *siter, vForce[*siter][pIdx]);
          }
      } else {
          SetPropertyValueBoolS(VI_GDT_PR_CONNECT_VFORCE_RELAY_CONTINUITY, pIdx, *siter, false); // isConnectModeBoardContLocal);
          SetPropertyValueBoolS(VI_GDT_PR_CONNECT_VFORCE_RELAY_LEAKAGE, pIdx, *siter, false); // isConnectModeBoardLeakLocal);
          SetPropertyValueBoolS(VI_GDT_PR_CONNECT_CONTINUITY_HVDAC_RELAY, pIdx, *siter, isConnectModeBoardContLocal);
          SetPropertyValueBoolS(VI_GDT_PR_CONNECT_LEAKAGE_HVDAC_RELAY, pIdx, *siter, isConnectModeBoardLeakLocal);
          SetPropertyValueFloatS(VI_GDT_PR_VFORCE_CONTINUITY, pIdx, *siter, vForce[*siter][pIdx]);
          SetPropertyValueFloatS(VI_GDT_PR_HVDAC_FORCE, pIdx, *siter, vForce[*siter][pIdx]);
      }
      SetPropertyValueBoolS(VI_GDT_PR_CONNECT_ALT_INPUT_RELAY_CONTINUITY, pIdx, *siter, isConnectModeBoardContThrough);
      SetPropertyValueBoolS(VI_GDT_PR_CONNECT_ALT_INPUT_RELAY_LEAKAGE, pIdx, *siter, isConnectModeBoardLeakThrough);

      SetPropertyValueIntS(VI_GDT_PR_VOLTAGE_FORCE_RANGE, pIdx, *siter, (vForceRange[*siter][pIdx] <= PD_VRANGE_10V) ? VI_GDT_PD2X_VRANGE_10V : VI_GDT_PD2X_VRANGE_20V);
      bool isContinuity(VI_SOURCE_LOAD_CONTINUITY == source[*siter][pIdx]);
      switch (connectMode[*siter][pIdx]) {
      case VI_MODE_LOCAL:
        SetPropertyValueBoolS((isContinuity) ? VI_GDT_PR_CONNECT_VFORCE_PIN_RELAY_CONTINUITY : VI_GDT_PR_CONNECT_VFORCE_PIN_RELAY_LEAKAGE, pIdx, *siter, 1);
        SetPropertyValueBoolS((isContinuity) ? VI_GDT_PR_CONNECT_VFORCE_PIN_RELAY_LEAKAGE : VI_GDT_PR_CONNECT_VFORCE_PIN_RELAY_CONTINUITY, pIdx, *siter, 0);
        break;
      case VI_MODE_THROUGH:
        SetPropertyValueBoolS((isContinuity) ? VI_GDT_PR_CONNECT_VFORCE_PIN_RELAY_CONTINUITY : VI_GDT_PR_CONNECT_VFORCE_PIN_RELAY_LEAKAGE, pIdx, *siter, 1);
        SetPropertyValueBoolS((isContinuity) ? VI_GDT_PR_CONNECT_VFORCE_PIN_RELAY_LEAKAGE : VI_GDT_PR_CONNECT_VFORCE_PIN_RELAY_CONTINUITY, pIdx, *siter, 0);
        break;
      case VI_MODE_VM:
        SetPropertyValueBoolS(VI_GDT_PR_CONNECT_VFORCE_PIN_RELAY_CONTINUITY, pIdx, *siter, 0);
        SetPropertyValueBoolS(VI_GDT_PR_CONNECT_VFORCE_PIN_RELAY_LEAKAGE, pIdx, *siter, 0);
        break;
      default:
        break;
      }
      if (GetPropertyValueIntM1D(VI_GDT_PR_CONNECT_PATH, pins) == VI_TO_DUT)
          SetPropertyValueBoolS(VI_GDT_PR_CONNECT_DUT_RELAY, pIdx, *siter, 1);
      else 
          SetPropertyValueBoolS(VI_GDT_PR_CONNECT_DUT_RELAY, pIdx, *siter, 0);
    }

  // triggers
  ConnectStateM1D triggerState(VI.GetMeasureTriggerConnectState(pins, VI_TRIGGER_START));
  for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter)
    for (int pIdx = 0; pIdx < npins; ++pIdx)
      SetPropertyValueBoolS(VI_GDT_PR_MEAS_TRIG_START_STATE, pIdx, *siter, triggerState[*siter][pIdx] == CONNECT_ON);
  SetPropertyValueStringM1D(VI_GDT_PR_MEAS_TRIG_START_SYNCREF, pins, VI.GetMeasureTriggerSyncRef(pins, VI_TRIGGER_START));
  triggerState = VI.GetMeasureTriggerConnectState(pins, VI_TRIGGER_STEP);
  for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter)
    for (int pIdx = 0; pIdx < npins; ++pIdx)
      SetPropertyValueBoolS(VI_GDT_PR_MEAS_TRIG_STEP_STATE, pIdx, *siter, triggerState[*siter][pIdx] == CONNECT_ON);
  SetPropertyValueStringM1D(VI_GDT_PR_MEAS_TRIG_STEP_SYNCREF, pins, VI.GetMeasureTriggerSyncRef(pins, VI_TRIGGER_STEP));
  SetPropertyValueFloatM1D(VI_GDT_PR_MEAS_TRIG_DELAY, pins, VI.GetMeasureTriggerDelay(pins));

  // clamps
  SetPropertyValueFloatM1D(VI_GDT_PR_VCLAMP_MAX, pins, VI.GetClampVmax(pins));
  SetPropertyValueFloatM1D(VI_GDT_PR_VCLAMP_MIN, pins, VI.GetClampVmin(pins));

  // force
  // miscellaneous
  //SetPropertyValueFloatM1D(VI_GDT_PR_VFORCE_RANGE_CONTINUITY, pins, vforceRange);
  //SetPropertyValueFloatM1D(VI_GDT_PR_VFORCE_RANGE_LEAKAGE, pins, vforceRange);

  // measure
  SetPropertyValueIntM1D(VI_GDT_PR_MEASURE_MODE, pins, VI.GetMeasureMode(pins));
  SetPropertyValueFloatM1D(VI_GDT_PR_MEASURE_VRANGE, pins, VI.GetMeasureVRange(pins));
  SetPropertyValueUnsignedM1D(VI_GDT_PR_MEASURE_SAMPLES, pins, VI.GetMeasureSamples(pins));
  SetPropertyValueUnsignedM1D(VI_GDT_PR_MEASURE_AVERAGE_COUNT, pins, VI.GetSamplesAverageCount(pins));
  SetPropertyValueFloatM1D(VI_GDT_PR_MEASURE_DELAY, pins, VI.GetMeasureDelay(pins));
}

// This method is called for one channel at a time.
// The purpose is to find properties which are related with the ones which
// are not applied yet and modify them in the GDT. This method does not
// interact with the hardware.
void PD2_GDT_Instrument::CheckProperties(PinM const &pin)
{
  // Check if specific properties have new values for the given pin,
  // then modify the data or the state of the related properties accordingly.
  // If a property does not exist for the given pin,
  // PropertyHasNewValue should return false.
}

void PD2_GDT_Instrument::ApplyProperties(PinM const &pin)
{
  //std::cout << "ApplyProperties() pin" << pin << std::endl;
  // For each instrument statement, check if all corresponding
  // properties exist and if any of them have new values, call the statement.
  // Do the same for enums, getting the value as integer.
  bool isNewSource(PropertyHasNewValue(VI_GDT_PR_SOURCE, pin));
  VI_SOURCE_TYPE const &source = (static_cast<VI_SOURCE_TYPE>(GetPropertyValueIntS(VI_GDT_PR_SOURCE, pin)));
  // connection
  if (isNewSource || PropertyHasNewValue(VI_GDT_PR_CONNECT_PATH, pin) || PropertyHasNewValue(VI_GDT_PR_CONNECT_MODE_HS, pin))
  {
      VI_CONNECT_PATH connectPath(static_cast<VI_CONNECT_PATH>(GetPropertyValueIntS(VI_GDT_PR_CONNECT_PATH, pin)));
      VI_CONNECT_MODE connectMode(static_cast<VI_CONNECT_MODE>(GetPropertyValueIntS(VI_GDT_PR_CONNECT_MODE_HS, pin)));
      VI.SetSource(pin, source);
      if (connectPath == VI_DISCONNECTED)
      {
          //std::cout << "ApplyProperties::DisConnected" << std::endl;
          VI.Disconnect(pin);
      } 
      else 
      {   
          //if (connectPath == VI_TO_DUT) std::cout << "ApplyProperties::ConnectToDut" << std::endl;
          //else std::cout << "ApplyProperties::ConnectLoopBack" << std::endl;
          VI.Connect(pin, connectPath, connectMode);
      } 
  }

  // triggers
  if (PropertyHasNewValue(VI_GDT_PR_MEAS_TRIG_START_STATE, pin) || PropertyHasNewValue(VI_GDT_PR_MEAS_TRIG_START_SYNCREF, pin)) {
    StringS	const &syncRef(GetPropertyValueStringS(VI_GDT_PR_MEAS_TRIG_START_SYNCREF, pin));
    if (GetPropertyValueBoolS(VI_GDT_PR_MEAS_TRIG_START_STATE, pin) == CONNECT_OFF || syncRef.Length() < 1)
      VI.DisconnectMeasureTrigger(pin, VI_TRIGGER_START);
    else
      VI.ConnectMeasureTrigger(pin, VI_TRIGGER_START, syncRef);
  }
  if (PropertyHasNewValue(VI_GDT_PR_MEAS_TRIG_STEP_STATE, pin) || PropertyHasNewValue(VI_GDT_PR_MEAS_TRIG_STEP_SYNCREF, pin)) {
    StringS	const &syncRef(GetPropertyValueStringS(VI_GDT_PR_MEAS_TRIG_STEP_SYNCREF, pin));
    if (GetPropertyValueBoolS(VI_GDT_PR_MEAS_TRIG_STEP_STATE, pin) == CONNECT_OFF || syncRef.Length() < 1)
      VI.DisconnectMeasureTrigger(pin, VI_TRIGGER_STEP);
    else
      VI.ConnectMeasureTrigger(pin, VI_TRIGGER_STEP, syncRef);
  }
  if (PropertyHasNewValue(VI_GDT_PR_MEAS_TRIG_DELAY, pin))
    VI.SetMeasureTriggerDelay(pin, GetPropertyValueFloatS(VI_GDT_PR_MEAS_TRIG_DELAY, pin));

  bool HVDac = false;
  bool isNewForceRange(PropertyHasNewValue(VI_GDT_PR_VOLTAGE_FORCE_RANGE, pin));
  if (GetPropertyValueIntS(VI_GDT_PR_VOLTAGE_FORCE_RANGE, pin) == VI_GDT_PD2X_VRANGE_20V) {
    HVDac = true;
  }
  // force
  bool isVforceNewCont(PropertyHasNewValue(VI_GDT_PR_VFORCE_CONTINUITY, pin));
  if ((isVforceNewCont || isNewForceRange) && (source == VI_SOURCE_LOAD_CONTINUITY)) {
    //std::cout << "Force Continuity update" << std::endl;
    VI.ForceV(pin, GetPropertyValueFloatS(VI_GDT_PR_VFORCE_CONTINUITY, pin), ((HVDac) ? PD_VRANGE_20V : PD_VRANGE_10V));
  }
  bool isVforceNewLeak(PropertyHasNewValue(VI_GDT_PR_VFORCE_LEAKAGE, pin));
  if ((isVforceNewLeak || isNewForceRange) && (source == VI_SOURCE_LOAD_LEAKAGE)) {
    //std::cout << "Force Leakage update" << std::endl;
    VI.ForceV(pin, GetPropertyValueFloatS(VI_GDT_PR_VFORCE_LEAKAGE, pin), ((HVDac) ? PD_VRANGE_20V : PD_VRANGE_10V));
  }

  // measure
  if (PropertyHasNewValue(VI_GDT_PR_MEASURE_SAMPLES, pin))
    VI.SetMeasureSamples(pin, GetPropertyValueUnsignedS(VI_GDT_PR_MEASURE_SAMPLES, pin));
  if (PropertyHasNewValue(VI_GDT_PR_MEASURE_AVERAGE_COUNT, pin))
    VI.SetSamplesAverageCount(pin, GetPropertyValueUnsignedS(VI_GDT_PR_MEASURE_AVERAGE_COUNT, pin));
  if (PropertyHasNewValue(VI_GDT_PR_MEASURE_DELAY, pin))
    VI.SetMeasureDelay(pin, GetPropertyValueFloatS(VI_GDT_PR_MEASURE_DELAY, pin));
}

// The purpose of this method is to perform an operation on the given pins.
// Its naturally called for one hardware type at a time since the operation
// buttons are only available in the diagrams and those are hardware type
// specific.
void PD2_GDT_Instrument::DoOperation(PinML const &pins, int operation)
{
  //std::cout<<operation<<" DoOperation "<<pins<<std::endl;
  switch (operation) {
    // general GDT operations
  case VI_GDT_OP_INITIALIZE:
    //std::cout<<"DoOperation VI.Initialize "<<pins<<std::endl;
    VI.Initialize(pins);
    break;
    // measure GDT operations
  case VI_GDT_OP_MEASURE_INITIALIZE:
    VI.InitializeMeasure(pins);
    break;
  case VI_GDT_OP_MEASURE_CLEAR:
    VI.ClearMeasurements(pins);
    break;
  case VI_GDT_OP_MEASURE_START: {
    int const npins(pins.GetNumPins());
    VIMeasureModeM1D mode(npins, VI_MEASURE_SAMPLES);
    IntM1D const &modeInt(GetPropertyValueIntM1D(VI_GDT_PR_MEASURE_MODE, pins));
    for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter)
      for (int pIdx = 0; pIdx < npins; ++pIdx)
        if (VI_MEASURE_AVERAGE == modeInt[*siter][pIdx])
          mode[*siter][pIdx] = static_cast<VI_MEASURE_MODE>(modeInt[*siter][pIdx]);
    VI.StartMeasure(pins, VI_MEASURE_V, mode);
    //VI.StartMeasure(pins, VI_MEASURE_V, static_cast<VIMeasureModeS>(GetPropertyValueIntS(VI_GDT_PR_MEASURE_MODE, pins[0])));
    //VI.StartMeasure(pins, VI_MEASURE_V, VI_MEASURE_AVERAGE); //	can not do VI_MEASURE_SAMPLES in GDT panel?
    break;
  }
  case VI_GDT_OP_MEASURE_READ_AVE: {
    int npins(pins.GetNumPins());
    FloatM1D simValue(GetPropertyValueFloatM1D(VI_GDT_PR_MEASURE_SIMULATED_VALUE, pins));
    simValue.SetUnits("V");
    FloatM1D results(npins, 0.0);
    VI.ReadMeasureAverage(pins, results, simValue);
    SetPropertyValueFloatM1D(VI_GDT_PR_MEASURE_VALUE, pins, results);
    break;
  }
  case VI_GDT_OP_MEASURE: {
    int npins(pins.GetNumPins());
    FloatM1D simValue(GetPropertyValueFloatM1D(VI_GDT_PR_MEASURE_SIMULATED_VALUE, pins));
    simValue.SetUnits("V");
    FloatM1D results;
    VI.MeasureVAverage(pins, results, simValue);
    SetPropertyValueFloatM1D(VI_GDT_PR_MEASURE_VALUE, pins, results);
    break;
  }
  default:
    break;
  }
}
