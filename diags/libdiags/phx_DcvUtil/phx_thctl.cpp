//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// system_diag.cpp
//
// 2014-07-17 dshahnaz
//An alternate interface to THCTL-related system
//driver APIs that allows HUTs to run in apps mode and have access to
//diag-only functionality.
//
////-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------


#include "libdiags/phx_DcvUtil/phx_thctl.h"


extern UTL_PROPERTY_MANAGER* SystemPropertyManager;

void systemThctl::SetRelay(UnsignedS slot, StringS relayName, BoolS state)
{
	IDRIVER_TRACE();


   SYSTEM_DCV_RELAY_STRUCT  relayStruct(
         slot, static_cast<std::string>(relayName), state);

   SystemPropertyManager->WriteProperty(SYSTEM_PR_DCV_RELAY_CONTROL,
      relayStruct);

}

void systemThctl::InitDCSubSystem(IntS slot)
{
	IDRIVER_TRACE();

   // A struct is overkill here, but I kept getting property value mismatch
   // errors at program load time, when using IntS as the data type.
   SYSTEM_DCV_DC_INIT_STRUCT  initStruct(slot);

   SystemPropertyManager->WriteProperty(SYSTEM_PR_DCV_DC_INIT,
      initStruct);

}

//
// DC Cal related functions
//

void systemThctl::SetReferenceResistorMux(IntS slot, SYSDiagRefResistorS resistor)
{
	IDRIVER_TRACE();

   SYSTEM_DCV_REF_RESISTOR_STRUCT  resistorStruct(
         slot, resistor);

   SystemPropertyManager->WriteProperty(SYSTEM_PR_DCV_REF_RESISTOR,
      resistorStruct);
}

// Close the relays & switches needed to connect Vforce to the cal bus.
// This is a low-level control of the voltage source, intended for use by
// checkers and the DCV generic PMU.
void systemThctl::SetVoltageForceRelays(IntS slot, BoolS relayState)
{
	IDRIVER_TRACE();

   SYSTEM_DCV_DC_CONTROL_STRUCT dc_control(slot,
      SYSTEM_DCV_FORCE_VSRC_SET_RELAYS,
      0.0, 0.0,
      0.0, 0.0, relayState);

   SystemPropertyManager->WriteProperty(SYSTEM_PR_DCV_DC_CONTROL,
      dc_control);
}


// Open or close the switches needed for connecting the current source to the
// cal bus.
void systemThctl::SetCurrentForceRelays(IntS slot, BoolS relayState)
{
	IDRIVER_TRACE();

   SYSTEM_DCV_DC_CONTROL_STRUCT dc_control(slot,
      SYSTEM_DCV_FORCE_ISRC_SET_RELAYS,
      0.0, 0.0,
      0.0, 0.0, relayState);

   SystemPropertyManager->WriteProperty(SYSTEM_PR_DCV_DC_CONTROL,
      dc_control);
}

// Open or close the switches needed for connecting the diag voltmeter to the
// cal bus.
void systemThctl::SetVoltageMeasureRelays(IntS slot, BoolS relayState)
{
	IDRIVER_TRACE();

   SYSTEM_DCV_DC_CONTROL_STRUCT dc_control(slot,
      SYSTEM_DCV_VMEASURE_SET_RELAYS,
      0.0, 0.0,
      0.0, 0.0, relayState);

   SystemPropertyManager->WriteProperty(SYSTEM_PR_DCV_DC_CONTROL,
      dc_control);
}

// Set the central PMU voltage output polarity.
// Values > 0 indicate positive polarity, and values < 0 indicate negative
// polarity.
void systemThctl::SetVoltagePolarity(IntS slot, FloatS polarity)
{
	IDRIVER_TRACE();

   SYSTEM_DCV_DC_CONTROL_STRUCT dc_control(slot,
      SYSTEM_DCV_FORCE_VSRC_POLARITY,
      polarity, 0.0,
      0.0, 0.0, false);

   SystemPropertyManager->WriteProperty(SYSTEM_PR_DCV_DC_CONTROL,
      dc_control);
}

// The intent of this function is to program the force DAC(s) (and
// clamp(s), if present) but not to close any relays or switches.  This
// low-level control is needed by the relay test.
void systemThctl::ForceVoltageDAC(IntS slot, FloatS voltage, FloatS vrange)
{
	IDRIVER_TRACE();

   SYSTEM_DCV_DC_CONTROL_STRUCT dc_control(slot,
      SYSTEM_DCV_FORCE_VSRC_DAC,
      voltage, vrange,
      0.0, 0.0, false);

   SystemPropertyManager->WriteProperty(SYSTEM_PR_DCV_DC_CONTROL,
      dc_control);
}

// The intent of this function is to program the force DAC(s) (and
// clamp(s), if present) but not to close any relays or switches.  This
// low-level control is needed by the relay test.
void systemThctl::ForceCurrentDAC(IntS slot, FloatS current, FloatS irange)
{
	IDRIVER_TRACE();

   SYSTEM_DCV_DC_CONTROL_STRUCT dc_control(slot,
      SYSTEM_DCV_FORCE_ISRC_DAC,
      0.0, 0.0,
      current, irange, false);

   SystemPropertyManager->WriteProperty(SYSTEM_PR_DCV_DC_CONTROL,
      dc_control);
}

// Set the central PMU voltage range.
// For THCTL, vrange value should be either +16.0 or -16.0.
void systemThctl::SetVoltageRange(IntS slot, FloatS vrange)
{
	IDRIVER_TRACE();

   SYSTEM_DCV_DC_CONTROL_STRUCT dc_control(slot,
      SYSTEM_DCV_FORCE_VSRC_RANGE,
      0.0, vrange,
      0.0, 0.0, false);

   SystemPropertyManager->WriteProperty(SYSTEM_PR_DCV_DC_CONTROL,
      dc_control);
}

// Set FPGA configuration and internal switches needed to force voltage.
// This is a low-level control of the voltage source, intended for use by
// checkers and the DCV generic PMU.
void systemThctl::SetVoltageForceConfig(IntS slot, FloatS voltage, FloatS vrange)
{
	IDRIVER_TRACE();

   SYSTEM_DCV_DC_CONTROL_STRUCT dc_control(slot,
      SYSTEM_DCV_FORCE_VSRC_INTERNAL_CONFIG,
      voltage, vrange,
      0.0, 0.0, false);

   SystemPropertyManager->WriteProperty(SYSTEM_PR_DCV_DC_CONTROL,
      dc_control);
}


// Make a voltage measurement (for Phoenix, use the THCTL central Vmeas
// resource).
FloatS systemThctl::MeasureVoltage(IntS slot, FloatS simValue)
{
	IDRIVER_TRACE();
   if ( SYS.TesterSimulated() )
   {
      return simValue;
   }

   SYSTEM_DCV_VMEASURE_STRUCT  vmeas_struct(
			slot,
      0,       // instance
      1,       // num_samples
      false,   // must_use_hw
      0.0,     // sample period
      0.0);    // vmeas return value

   SystemPropertyManager->ReadProperty(SYSTEM_PR_DCV_VMEASURE,
      vmeas_struct);

   // Assign vmeas as a separate statement, because totalview cannot display
   // the contents of a FloatS.
   double vmeas = vmeas_struct.getVmeas();
   return(FloatS(vmeas));
}

// This API supports multiple sampling with the data sequencer.  It is
// intended to be called while recording a sequence, while ReadMeasured()
// should be called after the sequence has finished executing.
// slot        :  instrument slot (or PMU slot)
// channel     :  PMU channel (always 1 for THCTL)
// instance    :  specifies which measure setup, when doing multiple measurements
//                (not used at this time).
// num_samples :  how many samples to take (limited to MAX_SAMPLES for THCTL / CPId)
// sample_period : sampling period (min period = 500 nsec for THCTL / CPId)
// must_use_hw   : cause MeasureSetup to return false if hardware-assisted
//                 real-time sampling is not available.
void systemThctl::MeasureSetup(IntS slot, IntS instance,
				 IntS num_samples, FloatS sample_period, BoolS must_use_hw)
{
	IDRIVER_TRACE();
	if ( SYS.TesterSimulated() )
	{
		return;
	}

	SYSTEM_DCV_VMEASURE_STRUCT  vmeas_struct(
	  slot,
		instance,
		num_samples,
		must_use_hw,
		sample_period,
		0.0);     // vmeas return value

	SystemPropertyManager->WriteProperty(SYSTEM_PR_DCV_MEASURE_SETUP,
		vmeas_struct);

	return;
}


// This diag API supports multiple sampling with the data sequencer.
// It is intended to be called _after_ MeasureSetup().
// The result array will be cleared before it is stuffed with data.
// sim_value     : an array of results to be returned in simulation.  If
//                 sim_value == UTL_VOID, then the caller requires real-time
//                 sampling in hardware.
// For further comments, see MeasureSetup().
void systemThctl::ReadMeasured(IntS slot, IntS instance,
				 IntS num_samples, FloatS1D &result, FloatS1D sim_value)
{
	IDRIVER_TRACE();
	if ( SYS.TesterSimulated() && (sim_value != UTL_VOID))
	{
		// In sim, results array will contain whatever the caller put in it.
		for (unsigned int i=0; i < num_samples; i++) {
			result[i] = sim_value[i];
		}
		return;
	}

	SYSTEM_DCV_VMEASURE_STRUCT  vmeas_struct(
	  slot,
		instance,
		num_samples,
		false,   // must_use_hw
		0.0,     // sample period
		0.0);    // vmeas return value

	SystemPropertyManager->ReadProperty(SYSTEM_PR_DCV_READ_MEASURED,
		vmeas_struct);

	// Stuff results into FloatS1D array.
	for (int i=0; i < vmeas_struct.m_vmeas_samples.size(); i++) {
		result[i] = vmeas_struct.m_vmeas_samples[i];
	}

	return;
}

void systemThctl::WriteRegister(UnsignedS regAddr, IntS slot, IntS segment, UnsignedS value)
{
   IDRIVER_TRACE();

   SYSTEM_DCV_REGISTER_ACCESS_STRUCT  regAccessStruct(
         SYSTEM_DCV_REG_ACCESS_WRITE, regAddr, slot, segment, value);

   SystemPropertyManager->WriteProperty(SYSTEM_PR_DCV_REGISTER_ACCESS,
      regAccessStruct);

}

// Generic function to check CSR status bits for any instrument.  Status item
// names must be defined in the physical driver.  For example, THC::DC_BSY for
// system_phx.
BoolS systemThctl::CheckStatus(StringS statusItem, IntS slot, IntS segment, BoolS sim)
{
   IDRIVER_TRACE();

   if ( SYS.TesterSimulated() )
   {
      return sim;
   }

   BoolS value;
   SYSTEM_DCV_STATUS_STRUCT  statusStruct(
         statusItem, slot, segment, value);

   SystemPropertyManager->ReadProperty(SYSTEM_PR_DCV_STATUS_ITEM,
      statusStruct);

   value = statusStruct.getStatus();

   return value;
}

BoolS systemThctl::IsCalibrated(int slot)
{
	IDRIVER_TRACE();

   SYSTEM_DCV_IS_CALIBRATED_STRUCT  value(slot, false);

   SystemPropertyManager->ReadProperty(SYSTEM_PR_DCV_IS_CALIBRATED, 
      value);

   return( value.getCalibrated() );
}



