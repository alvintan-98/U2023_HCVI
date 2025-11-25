/*************************************************************************\
* (c) Copyright 2010-2013, LTX-Credence Corporation
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in
*   writing by LTX-Credence, you have no license to use or exploit this
*   program, and all use, disclosure, and/or reproduction is prohibited
*   unless authorized in writing by an officer of LTX-Credence.
*   All Rights Reserved.
\*************************************************************************/

////////////////////////////////////////////////////////////////////////////////
// File:        ovi_DcvPmu.cpp
//
// Detailed comments on DcvPmu functions appear in the base class
// (DcvPmu.cpp).  The comments in this file are mainly limited to pointing out
// implementation details, and differences from the generic behavior.
//
////////////////////////////////////////////////////////////////////////////////

#include "ovi_DcvPmu.h"                 // class definition must be the first #include
#include "Ovi/Ovi.h"
#include "Ovi/OviIDriver.h"
#include "UnisonDiagnosticDrivers.h"    // for UTL::SYSTEMDIAG
#include "InitTester.h"                 // for GetIDriverPointer
#include "vector"
#include "UnisonErrors.h"

#include <iostream>
#include <string.h>
#include <fstream>
#include <math.h>

using namespace UTL;
using namespace std;

#if 0
static const char* convert_range_enum_to_string (VI_RANGES range_enum);
#endif
static bool valid_busNum( int busNum, const char *calling_func);

// ************************************************************************

ovi_dcvpmu::ovi_dcvpmu()
{
	cage_no = 0;
	slot_no = 2;

	dcvpmu_object_init();
}

// ************************************************************************

ovi_dcvpmu::ovi_dcvpmu(unsigned int cage, int slot)
{
	cage_no = cage;
	slot_no = slot;

	dcvpmu_object_init();
}

// ************************************************************************

ovi_dcvpmu::~ovi_dcvpmu()
{
	// Nothing to do here.
}

// ************************************************************************

static StiVi *ovi_pmu;

bool ovi_dcvpmu::dcvpmu_object_init()
{
	// The intent of this methond is it initialize member variables that
	// will be left constant for the life of the object.

	// Let's instantiate the ovi object here for now.
	ovi_pmu = (StiVi*) GetIDriverPointer(TH_SLOT_OVI);

	max_positive_voltage = 16.0;
	max_negative_voltage = -(max_positive_voltage);

	max_positive_current = 1.0;
	max_negative_current = -(max_positive_current);

	meas_mode = MEASURE_VOLTAGE_MODE;

	// Only the first 2 OVI channels have the required relays to be used as PMU.
	first_channel = OVI_CHAN1;
	last_channel = OVI_CHAN2;

   // SPR 131179:  This is a hardware init, not a class object init, and since
   // it's not clear which OVI board should be initialized, it has been disabled.
	// ovi_dcvpmu::init();

	// Fill in pmu info structure for the X-Series OVI
	pmu_info.pmu_type = X_OVI;
	pmu_info.num_channels = 2;
	pmu_info.first_channel_num = first_channel;

	return(true);
}

// ************************************************************************

bool ovi_dcvpmu::init(int slot)
{
	// initialize the OVI
	slot_no = oviSlotForCageSlot(slot);
    STISTATUS status = ovi_pmu->BoardInit(slot_no);

	return(status == STISTATUS_OK ? true : false);
}

// ************************************************************************

bool ovi_dcvpmu::connect_channel(int slot, unsigned short channel)
{
	if (!valid_channel(channel, "connect_channel"))
		return(false);

	slot_no = oviSlotForCageSlot(slot);
	STISTATUS status = ovi_pmu->Connect(slot_no, channel, VI_REMOTE);

	return(status == STISTATUS_OK ? true : false);
}

// ************************************************************************

bool ovi_dcvpmu::disconnect_channel(int slot, unsigned short channel)
{
	if (!valid_channel(channel, "disconnect_channel"))
		return(false);

	slot_no = oviSlotForCageSlot(slot);
	STISTATUS status = ovi_pmu->Disconnect(slot_no, channel);

	return(status == STISTATUS_OK ? true : false);
}

// ************************************************************************

bool ovi_dcvpmu::connect_force(int slot, unsigned short channel)
{
	if (!valid_channel(channel, "connect_force"))
		return(false);

	slot_no = oviSlotForCageSlot(slot);
	STISTATUS status = ovi_pmu->Connect(slot_no, channel, VI_LOCAL);

	return(status == STISTATUS_OK ? true : false);
}

// ************************************************************************

bool ovi_dcvpmu::disconnect_force(int slot, unsigned short channel)
{
	if (!valid_channel(channel, "disconnect_force"))
		return(false);

	slot_no = oviSlotForCageSlot(slot);
	STISTATUS status = ovi_pmu->Disconnect(slot_no, channel);

	return(status == STISTATUS_OK ? true : false);
}

// ************************************************************************

bool ovi_dcvpmu::connect_sense(int slot, unsigned short channel)
{
	if (!valid_channel(channel, "connect_sense"))
		return(false);

	STISTATUS status = STISTATUS_OK;

	slot_no = oviSlotForCageSlot(slot);
	status = ovi_pmu->Connect(slot_no, channel, VI_VM);

	return(status == STISTATUS_OK ? true : false);
}

// ************************************************************************

bool ovi_dcvpmu::disconnect_sense(int slot, unsigned short channel)
{
	if (!valid_channel(channel, "disconnect_sense"))
		return(false);

	slot_no = oviSlotForCageSlot(slot);
	STISTATUS status = ovi_pmu->Disconnect(slot_no, channel);

	return(status == STISTATUS_OK ? true : false);
}

// ************************************************************************
// for Ovi bus lo, busNum can be 1,2,3 or 4 and it will correspond to ForceLo or SenseLo or ForceHi senseHi respectively
bool ovi_dcvpmu::close_relay_analog_bus_lo(int slot, unsigned short channel, int busNum)
{
	if (!valid_channel(channel, "ovi_dcvpmu::close_relay_analog_bus_lo"))
		return(false);

	if (!valid_busNum(busNum, "ovi_dcvpmu::close_relay_analog_bus_lo"))
		return(false);

	STISTATUS status;
	slot_no = oviSlotForCageSlot(slot);
	if ((busNum==1) || (busNum==3)) // 1, 3 is force
		status = ovi_pmu->ConnectAnalogBus(slot_no,channel,OVI_RELAY_CLOSE,OVI_RELAY_FORCE);
	else
		status = ovi_pmu->ConnectAnalogBus(slot_no,channel,OVI_RELAY_CLOSE,OVI_RELAY_SENSE);

	return(status == STISTATUS_OK ? true : false);
}
// ************************************************************************
// for Ovi bus hi, busNum can be 1,2,3 or 4 and it will correspond to ForceHi or SenseHi or ForceHi senseHi respectively
bool ovi_dcvpmu::close_relay_analog_bus_hi(int slot, unsigned short channel, int busNum)
{
	if (!valid_channel(channel, "ovi_dcvpmu::close_relay_analog_bus_hi"))
		return(false);

	if (!valid_busNum(busNum, "ovi_dcvpmu::close_relay_analog_bus_hi"))
		return(false);

	// it is the same for Ovi. because hi and lo is determined by Channel 2 or 1 respectively.
	return close_relay_analog_bus_lo( slot,  channel, busNum);

}

// ************************************************************************
// for Ovi bus lo, busNum can be 1,2,3 or 4 and it will correspond to ForceLo or SenseLo or ForceHi senseHi respectively
bool ovi_dcvpmu::open_relay_analog_bus_lo(int slot, unsigned short channel, int busNum)
{
	 // channel should be 1 or 2
	if (!valid_channel(channel, "ovi_dcvpmu::open_relay_analog_bus_lo"))
		return(false);

	if (!valid_busNum(busNum, "ovi_dcvpmu::open_relay_analog_bus_lo"))
		return(false);

	STISTATUS status;

	slot_no = oviSlotForCageSlot(slot);
	if ((busNum==1) ||(busNum==3)) // 1, 3 is force
		status = ovi_pmu->ConnectAnalogBus(slot_no,channel,OVI_RELAY_OPEN,OVI_RELAY_FORCE);
	else
		status = ovi_pmu->ConnectAnalogBus(slot_no,channel,OVI_RELAY_OPEN,OVI_RELAY_SENSE);

	return(status == STISTATUS_OK ? true : false);
}
// ************************************************************************
// for Ovi bus hi, busNum can be 1,2,3 or 4
bool ovi_dcvpmu::open_relay_analog_bus_hi(int slot, unsigned short channel, int busNum)
{
	if (!valid_channel(channel, "ovi_dcvpmu::open_relay_analog_bus_hi"))
		return(false);

	if (!valid_busNum(busNum, "ovi_dcvpmu::open_relay_analog_bus_hi"))
		return(false);

	// it is the same for Ovi. because hi and lo is determined by Channel 2 or 1 respectively.
	return open_relay_analog_bus_lo( slot,  channel, busNum);
}

// ************************************************************************

bool ovi_dcvpmu::close_relay_cal_bus(int slot, unsigned short channel)
{
	if (!valid_channel(channel, "close_relay_cal_bus"))
		return(false);

	slot_no = oviSlotForCageSlot(slot);
	STISTATUS status = ovi_pmu->SetRelays(slot_no, channel, OVI_RELAY_CLOSE, OVI_RELAY_CALIBRATION);

	return(status == STISTATUS_OK ? true : false);
}

// ************************************************************************

bool ovi_dcvpmu::open_relay_cal_bus(int slot, unsigned short channel)
{
	// verify that the channel number is within range of the instrument
	if (!valid_channel(channel, "open_relay_cal_bus"))
		return(false);

	slot_no = oviSlotForCageSlot(slot);
	STISTATUS status = ovi_pmu->SetRelays(slot_no, channel, OVI_RELAY_OPEN, OVI_RELAY_CALIBRATION);

	return(status == STISTATUS_OK ? true : false);
}

// ************************************************************************
//Close GS to Ground (connects all 8 channels locally to GND) and also close ForceL_Cal to Ground.
bool ovi_dcvpmu::close_local_ground_sense(int slot)
{

	slot_no = oviSlotForCageSlot(slot);
	STISTATUS status = ovi_pmu->ConnectLocalGroundSense (slot_no, VI_RELAY_CLOSE);

	return(status == STISTATUS_OK ? true : false);
}

// ************************************************************************
//Open GS to Ground and also open  ForceL_Cal to Ground.
bool ovi_dcvpmu::open_local_ground_sense(int slot)
{

	slot_no = oviSlotForCageSlot(slot);
	STISTATUS status = ovi_pmu->ConnectLocalGroundSense (slot_no, VI_RELAY_OPEN);

	return(status == STISTATUS_OK ? true : false);
}

// ************************************************************************
bool ovi_dcvpmu::gate_on(int slot, unsigned short channel)
{
	if (!valid_channel(channel, "gate_on"))
		return(false);

	slot_no = oviSlotForCageSlot(slot);
    STISTATUS status = ovi_pmu->GateOn(slot_no, channel);

	return(status == STISTATUS_OK ? true : false);
}

// ************************************************************************

bool ovi_dcvpmu::gate_off(int slot, unsigned short channel)
{
	if (!valid_channel(channel, "gate_off"))
		return(false);

	slot_no = oviSlotForCageSlot(slot);
	STISTATUS status = ovi_pmu->GateOff(slot_no, channel);

	return(status == STISTATUS_OK ? true : false);
}

// ************************************************************************

bool ovi_dcvpmu::force(int slot, unsigned short channel, double voltage, double vrange, double current, double irange, ForceMode mode)
{
	// The intent of this methond is to set up the vi to force either a
	// current or a voltage.

	// Let's first verify the input parameters.

	if (!valid_channel(channel, "force"))
		return(false);

	// Verify values for voltage and voltage range
	if ((vrange < max_negative_voltage) || (vrange > max_positive_voltage))
	{
		cout << "Error: Calling DcvPmu::force() Invalid requested voltage range of " << vrange << endl;
		return(false);
	}
	if ((voltage < max_negative_voltage) || (voltage > max_positive_voltage))
	{
		cout << "Error: Calling DcvPmu::force() Invalid requested voltage of " << voltage << endl;
		return(false);
	}
	if (fabs(voltage) > fabs(vrange))
	{
		cout << "Error: Calling DcvPmu::force() Requested voltage greater than requested voltage range" << endl;
		return(false);
	}

	// Verify values for current and current range
	if ((irange < max_negative_current) || (irange > max_positive_current))
	{
		cout << "Error: Calling DcvPmu::force() Invalid current range of " << irange << endl;
		return(false);
	}
	if ((current < max_negative_current) || (current > max_positive_current))
	{
		cout << "Error: Calling DcvPmu::force() Invalid current of " << current << endl;
		return(false);
	}
	if (fabs(current) > fabs(irange))
	{
		cout << "Error in call to DcvPmu::force() Requested current greater than requested current range" << endl;
		return(false);
	}

	// If we've made it this far, than all of the input parameters are valid.
	STISTATUS status;

	slot_no = oviSlotForCageSlot(slot);
	VI_RANGES Vrange = ViFindVRangeEnum(slot_no, vrange);
	VI_RANGES Irange = ViFindIRangeEnum(slot_no, irange);

	//cout << "Force Voltage Range = " << convert_range_enum_to_string(Vrange) << endl;
	//cout << "Force Current Range = " << convert_range_enum_to_string(Irange) << endl;

	if (mode == ForceVoltage)
	{
		double ILimit = fabs(current);
		status = ovi_pmu->SetVoltage(slot_no, channel, voltage, ILimit, -ILimit, Irange, Vrange);
	}
	else if (mode == ForceCurrent)
	{
		double VLimit = fabs(voltage);
		status = ovi_pmu->SetCurrent(slot_no, channel, current, VLimit, -VLimit, Irange, Vrange);
	}
	else if (mode == ForceNone)
	{
		//Do nothing. The Pmu is used as a measure only.
		return true;
	}

	return(status == STISTATUS_OK ? true : false);
}

// ************************************************************************

bool ovi_dcvpmu::set_measure_mode_voltage(int slot, unsigned short channel, double vrange)
{
	if (!valid_channel(channel, "set_measure_mode_voltage"))
		return(false);

	meas_mode = MEASURE_VOLTAGE_MODE;

	slot_no = oviSlotForCageSlot(slot);
	VI_RANGES range = ViFindMVRangeEnum(slot_no, vrange);

	//cout << "Voltage Measure Range = " << convert_range_enum_to_string(range) << endl;

    STISTATUS status = ovi_pmu->SetMeasure(slot_no, channel, VI_MODE_VOLTAGE, range);

	return(status == STISTATUS_OK ? true : false);
}

// ************************************************************************

bool ovi_dcvpmu::set_measure_mode_current(int slot, unsigned short channel, double irange)
{
	if (!valid_channel(channel, "set_measure_mode_current"))
		return(false);

	meas_mode = MEASURE_CURRENT_MODE;

	slot_no = oviSlotForCageSlot(slot);
	VI_RANGES range = ViFindIRangeEnum(slot_no, irange);

	//cout << "Current Measure Range = " << convert_range_enum_to_string(range) << endl;

    STISTATUS status = ovi_pmu->SetMeasure(slot_no, channel, VI_MODE_CURRENT, range);

	return(status == STISTATUS_OK ? true : false);
}

// ************************************************************************

bool ovi_dcvpmu::measure(int slot, unsigned short channel, double *result)
{
	if (!valid_channel(channel, "measure"))
		return(false);

	STISTATUS status;

	slot_no = oviSlotForCageSlot(slot);
	if (meas_mode == MEASURE_CURRENT_MODE)
		status = ovi_pmu->MeasureCurrent(slot_no, channel, result);
	else
		status = ovi_pmu->MeasureVoltage(slot_no, channel, result);

	return(status == STISTATUS_OK ? true : false);
}

// ************************************************************************

bool ovi_dcvpmu::measure_average(int slot, unsigned short channel, int samples, double sample_period, double *result, double *stdev)
{
	if (!valid_channel(channel, "measure_average"))
		return(false);

	slot_no = oviSlotForCageSlot(slot);
	if (meas_mode == MEASURE_CURRENT_MODE)
		*result = ovi_pmu->MeasureAverageCurrent(slot_no, channel, samples, sample_period);
	else
		*result = ovi_pmu->MeasureAverageVoltage(slot_no, channel, samples, sample_period);

	return(true);
}

// ************************************************************************

bool ovi_dcvpmu::measure_setup(int slot, unsigned short channel, int instance,
		int num_samples, double sample_period, bool must_use_hw)
{
    // Parameter validation.
    if (!valid_channel(channel, "DcvPmu::measure_setup()")) {
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "ovi_dcvpmu::measure_setup:  Invalid channel specified.", NO_SITES, StringS(""), __FILE__, __LINE__);
        return false;
    }
    if ((num_samples > OVI_MAX_SAMPLES) || (num_samples < 2)) {
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "ovi_dcvpmu::measure_setup:  Invalid number of samples; max = 4096  ", NO_SITES, IntS(num_samples), __FILE__, __LINE__);
        return false;
    }
    if ((sample_period < SAMPLE_PERIOD_MINIMUM)) {
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "ovi_dcvpmu::measure_setup:  sample_period must be <= 5.04 microsec  ", NO_SITES, FloatS(sample_period), __FILE__, __LINE__);
        return false;
    }

    slot_no = oviSlotForCageSlot(slot);
    ovi_pmu->MeasureSetup(slot_no, channel, VI_MODE_VOLTAGE, VI_INTERNAL,
	num_samples, sample_period, SYNCBUS_LINE_DISABLED, TRUE/*resetFifo*/ );

    return true;
}

bool ovi_dcvpmu::read_measured(int slot, unsigned short channel, int instance,
		int num_samples, std::vector<double> &result)
{
    // Parameter validation.
    if (!valid_channel(channel, "ovi_DcvPmu::read_measured()")) {
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "ovi_dcvpmu::read_measured:  Invalid channel specified.", NO_SITES, StringS(""), __FILE__, __LINE__);
        return false;
    }
    if ((num_samples > OVI_MAX_SAMPLES) || (num_samples < 2)) {
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "ovi_dcvpmu::read_measured:  Invalid number of samples; max = 600  ", NO_SITES, IntS(num_samples), __FILE__, __LINE__);
        return false;
    }

    slot_no = oviSlotForCageSlot(slot);
    double pmu_data[num_samples];
    ovi_pmu->ReadMeasured(slot_no, &pmu_data[0], num_samples);

    result.clear();
    for (unsigned int i=0; i < num_samples; i++) {
        result.push_back(pmu_data[i]);
    }

    return true;
}

// ************************************************************************

bool ovi_dcvpmu::valid_channel(unsigned short channel, const char *calling_func)
{
	// The intent of this method is to verify that the channel number
	// is valid.

	if ( (channel == 1) || (channel == 2) )
		return(true);

	cout << "Parameter Error in DcvPmu::";
	if (calling_func && *calling_func)
	{
		cout << calling_func << "()";
	}
	cout << " Invalid channel number (" << channel << ") expected channel 1 or 2" << endl;
	return(false);
}

// ************************************************************************
#define	OVI_SLOT 2
#define OEM_TESTHEAD_SLOTS  32
// Convert instrument slot to OVI slot.  This is a static conversion; at this
// level, the software does not look at the inventory to see what is currently
// installed.
unsigned int ovi_dcvpmu::oviSlotForCageSlot(int slot)
{
	if(slot == 208)
		return OVI_SLOT;
	return ((slot / OEM_TESTHEAD_SLOTS) * OEM_TESTHEAD_SLOTS) + 2;
}

// ************************************************************************

#if 0
const char* convert_range_enum_to_string (VI_RANGES range_enum)
{
	// This function converts the range enum into a string so that it
	// can be printed.  This is just a helper function for debugging
	// and can be removed after the code has been debugged.

	const char *my_range;
	switch (range_enum)
	{
	case VI_RANGE_44V:   my_range = "VI_RANGE_44V";break;
	case VI_RANGE_16V:   my_range = "VI_RANGE_16V";break;
	case VI_RANGE_8V:    my_range = "VI_RANGE_8V";break;
	case VI_RANGE_4V:    my_range = "VI_RANGE_4V";break;
	case VI_RANGE_2V:    my_range = "VI_RANGE_2V";break;
	case VI_RANGE_0V:    my_range = "VI_RANGE_0V";break;
	case VI_RANGE_1A:    my_range = "VI_RANGE_1A";break;
	case VI_RANGE_100MA: my_range = "VI_RANGE_100MA";break;
	case VI_RANGE_50MA:  my_range = "VI_RANGE_50MA";break;
	case VI_RANGE_5MA:   my_range = "VI_RANGE_5MA";break;
	case VI_RANGE_500UA: my_range = "VI_RANGE_500UA";break;
	case VI_RANGE_50UA:  my_range = "VI_RANGE_50UA";break;
	case VI_RANGE_5UA:   my_range = "VI_RANGE_5UA";break;
	case VI_RANGE_AUTO:  my_range = "VI_RANGE_AUTO";break;
	default: my_range = "Unknown";
	}
	return (my_range);
}
#endif
//
// This implementation of is_pmu_calibrated is for the X-series OVI.
// It relies on the legacy Testscape IDrivers to determine the calibration
// status for the requested slot.
// Input slot:  Instrument slot for the client instrument (i.e. the instrument
//              using the OVI PMU).
//
// TODO:  document how this function behaves if a VI16 is installed in the OVI
// slot.
//
bool  ovi_dcvpmu::is_pmu_calibrated(int slot)
{
   // Convert instrument slot to OVI slot.
   int oviSlot = oviSlotForCageSlot(slot);

   if (UTL::SYSTEMDIAG.TesterSimulated()){
     return true;
   }

   // Ask the IDrivers for cal state for the OVI in oviSlot.  If there is no
   // OVI in that slot, the drivers will return CCV_NONE
   // (see StiIDriver::GetCalibrationState()).
	CCV_STATE ccv_state = ovi_pmu->GetCalibrationState(oviSlot);

   // Check all possible states, and display a warning message, if
   // other than "pass" .
   if (ccv_state == CCV_PASSED) {
      return true;
   }

   cout << "DcvPmu:  OVI slot " << oviSlot << " calibration state is: " ;
   switch (ccv_state) {
   case CCV_PASSED:
      // The 'passed' case is handled above.  It is repeated here only to prevent
      // compiler warnings about missing cases.
      return true;
   case CCV_FAILED:
         cout << "Failed." << endl;
      return false;
   case CCV_ABORTED:
         cout << "Aborted." << endl;
      return false;
   case CCV_NOT_RUN:
         cout << "Not run." << endl;
      return false;
   case CCV_INCOMPLETE:
         cout << "Incomplete." << endl;
      return false;
   case CCV_NONE:
         // This case applies if there is no OVI in slot 'oviSlot'.
         cout << "None, no OVI found in slot " << oviSlot << "." << endl;
      return false;

   // No 'default' case here!  We want the compiler to warn about missing enum
   // members.
   };

   return false;
}
// for Ovi, busNum can be 1,2,3,4 and it will correspond to Channel_1(ForceLo, SenseLo)  and Channel_2(ForceHi, SenseHi) respectively
 bool valid_busNum( int busNum, const char *calling_func){

	// Check if busNum is one of  1,2,3,4
	if ((busNum<1)||(4<busNum)){
		cout << "Parameter Error in " << calling_func  << " Invalid bus number (" << busNum << ") expected busNum 1,2,3 or 4" << endl;
		return false;
	}

	return true;
 }
