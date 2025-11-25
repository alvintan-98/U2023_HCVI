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

// This is a protected API for the Unison 3rd party interface. Do not change
// the API without explicit authorization.

////////////////////////////////////////////////////////////////////////////////
/// \file DcvApiPmu.h
/// \brief contains definitions of DcvPmu - the wrapper class for generic PMU .
///
/// Class definition for generic PMU wrapper class.
////////////////////////////////////////////////////////////////////////////////
/// @{
/// @ingroup Diags



/// \brief General namespace for all LTXC API's and related objects.
namespace LTXC
{
/// \brief Top-level namespace for all API's related to diagnostics, calibration, and verify (DCV).
namespace DCVAPI
{


/// \brief A class that provides interaface for PMU functions
///
/// DcvPmu is wrapper class for for generic PMU.
class DcvPmu
{
public:

	/// Force states
	typedef enum
	{

		ForceVoltage,   ///< voltage force mode
		ForceCurrent,   ///< voltage current mode
		ForceNone       ///< force 'none' mode (measure only)
	} ForceMode;

	/// \name Constructor & Destructor
	//@{

	/// Will throw an std::logic_error exception if used on Diamond tester.
	/// Diamond tester does not have or need PMU
	DcvPmu();
	virtual ~DcvPmu();

    //@}

	/// \name Initialization
	/// The following methods will be used to bring the state of the instrument to a known safe state.
	//@{

	/// \brief Restore the instrument to its default settings
	///
	/// Resets the following states of the DCVPMU to the default condition, for all cages / instances:
	/// - IO relays are disconnected
	/// - Output voltage for all channels are set to Force 0V
	/// - Output current for all channels are set to ~0A (prevent oscillation)
	/// - Alarms are cleared and disabled
	/// - External triggers are disabled
	/// - External triggers' threshold is set to 0V
	/// - Voltage Source(s) and Current Source(s) are disconnected from the cal bus, analog bus, and DUT I/O pins
	/// - Force mode is set to ForceNone
	/// - Voltage Measure and Current Measure circuit(s), if present, are disconnected from the cal bus.
	///
	/// \param slot - The value for slot may be any legal tester slot number.  The generic PMU library will "map" that slot to the PMU instrument residing in that cage.
	///
	/// \return true if success, false otherwise.
	bool init(int slot);
	//@}


	/// \name Relay Controls
	//@{
	/// Connects the Force and Sense of the specified channel to the DUT IO.
	/// \param slot - The value for slot may be any legal tester slot number.  The generic PMU library will "map" that slot to the PMU instrument residing in that cage.
	/// \param channel - channel number
	///
	/// \return true if success, false otherwise.
	bool connect_channel(int slot, unsigned short channel);

	/// Disconnects the Force and Sense of the specified channel to the DUT IO.
	/// \param slot - The value for slot may be any legal tester slot number.  The generic PMU library will "map" that slot to the PMU instrument residing in that cage.
	/// \param channel - channel number
	///
	/// \return true if success, false otherwise.
	bool disconnect_channel(int slot, unsigned short channel);

	/// Connects the Force of the specified channel to the DUT IO.
	/// \param slot - The value for slot may be any legal tester slot number.  The generic PMU library will "map" that slot to the PMU instrument residing in that cage.
	/// \param channel - channel number
	///
	/// \return true if success, false otherwise.
	bool connect_force(int slot, unsigned short channel);

	/// Disconnects the Force of the specified channel to the DUT IO.
	/// \param slot - The value for slot may be any legal tester slot number.  The generic PMU library will "map" that slot to the PMU instrument residing in that cage.
	/// \param channel - channel number
	///
	/// \return true if success, false otherwise.
	bool disconnect_force(int slot, unsigned short channel);

	/// Connects the Sense of the specified channel to the DUT IO.
	/// \param slot - The value for slot may be any legal tester slot number.  The generic PMU library will "map" that slot to the PMU instrument residing in that cage.
	/// \param channel - channel number
	///
	/// \return true if success, false otherwise.
	bool connect_sense(int slot, unsigned short channel);


	/// Disconnects the Sense of the specified channel to the DUT IO.
	/// \param slot - The value for slot may be any legal tester slot number.  The generic PMU library will "map" that slot to the PMU instrument residing in that cage.
	/// \param channel - channel number
	///
	/// \return true if success, false otherwise.
	bool disconnect_sense(int slot, unsigned short channel);


	/// Disconnects the specified channel to the calibration bus.
	/// \param slot - The value for slot may be any legal tester slot number.  The generic PMU library will "map" that slot to the PMU instrument residing in that cage.
	/// \param channel - channel number
	///
	/// \return true if success, false otherwise.
	bool close_relay_cal_bus(int slot, unsigned short channel);

	/// Connects the specified channel to the calibration bus.
	/// \param slot - The value for slot may be any legal tester slot number.  The generic PMU library will "map" that slot to the PMU instrument residing in that cage.
	/// \param channel - channel number
	///
	/// \return true if success, false otherwise.
	bool open_relay_cal_bus(int slot, unsigned short channel);


	/// close_local_ground_sense() connects the cal bus low sense to ground at the PMU (locally).
	/// \param slot - The value for slot may be any legal tester slot number.  The generic PMU library will "map" that slot to the PMU instrument residing in that cage.
	///
	/// \return true if success, false otherwise.
	bool close_local_ground_sense(int slot);

	/// open_local_ground_sense() disconnects the cal bus low sense from local ground, allowing the use of remote (4-wire) sensing.
	/// \param slot - The value for slot may be any legal tester slot number.  The generic PMU library will "map" that slot to the PMU instrument residing in that cage.
	///
	/// \return true if success, false otherwise.
	bool open_local_ground_sense(int slot);
	//@}

	/// \name Force Controls
	/// These commands allow the user to set the instrument up to deliver voltage or current to the application.
	//@{

	/// \brief This function is used to gate on the DCVPMU
	///
	/// gate_on() will restore the channel’s saved state.
	/// \param slot - The value for slot may be any legal tester slot number.  The generic PMU library will "map" that slot to the PMU instrument residing in that cage.
	/// \param channel - channel number
	///
	/// \return true if success, false otherwise.
	bool gate_on(int slot, unsigned short channel);

	/// \brief This function is used to gate of the DCVPMU
	///
	/// gate_off() will save the present state of the DCVPMU channel into memory, then set the channel to the idle state.
	/// \param slot - The value for slot may be any legal tester slot number.  The generic PMU library will "map" that slot to the PMU instrument residing in that cage.
	/// \param channel - channel number
	///
	/// \return true if success, false otherwise.
	bool gate_off(int slot, unsigned short channel);

	/// \brief Allows the user to set the force voltage or force current within specific ranges.
	///
	/// Allows the user to set the force voltage or force current within specific ranges. \n
	/// The force voltage and force current will not be written to hardware until a call to gate_on(). \n
	/// Once gate_on() is set active, the user will not be able to define a different voltage or current range. \n
	/// This is done to prevent glitches from occurring during a possible range change. \n
	/// The user will need to set gate_off() active, call force() with the new range, and then call gate_on() to turn the VI back on.
	///
	/// All input arguments are checked to determine if the:
	///
	/// - Specified channels are available.
	/// - Voltage and current values are within the specified ranges.
	/// - Specified ranges are acceptable.
	///
	/// \param slot - The value for slot may be any legal tester slot number.  The generic PMU library will "map" that slot to the PMU instrument residing in that cage.
	/// \param channel - channel number
	/// \param voltage - voltage
	/// \param vrange - voltage range
	/// \param current - current
	/// \param irange - current range
	/// \param mode - ForceMode
	/// \note The vrange and irange parameters can be programmed to any value within the valid range of the instrument. \n
	/// This does not need to be an exact range boundary and allows an easy transition of the code to other instruments. \n
	/// The actual range chosen is hardware dependent and will be the next largest appropriate range. \n
	/// To ensure predictable behavior, the force mode should not be changed while the cal bus relays are connected (closed).
	///
	/// \return true if success, false otherwise.
	bool force(int slot, unsigned short channel, double voltage, double vrange, double current, double irange, ForceMode mode);
	//@}

	/// \name Measure Controls
	/// This section describes the method calls related to measure control.
	//@{

	/// This method sets the measurement mode for the specified channel to measure voltage. \n
	/// Measure mode can be specified independent of force mode, where hardware permits.
	/// \param slot - The value for slot may be any legal tester slot number.  The generic PMU library will "map" that slot to the PMU instrument residing in that cage.
	/// \param channel - channel number
	/// \param vrange - Indicates the measurement voltage range.
	///
	/// \return true if success, false otherwise.
	bool set_measure_mode_voltage(int slot, unsigned short channel, double vrange);


	/// This method sets the measurement mode for the specified channel to measure current. \n
	/// Measure mode can be specified independent of force mode, where hardware permits.
	/// \param slot - The value for slot may be any legal tester slot number.  The generic PMU library will "map" that slot to the PMU instrument residing in that cage.
	/// \param channel - channel number
	/// \param irange - Indicates the measurement current range.
	///
	/// \return true if success, false otherwise.
	bool set_measure_mode_current(int slot, unsigned short channel, double irange);

	/// This method makes a single measurement on the specified channel, \n
	/// either voltage or current, depending on the selected measure mode.
	/// \param slot - The value for slot may be any legal tester slot number.  The generic PMU library will "map" that slot to the PMU instrument residing in that cage.
	/// \param channel - channel number
	/// \param result - returned value for the measurement.
	///
	/// \return true if success, false otherwise.
	bool measure(int slot, unsigned short channel, double &result);

	/// This method returns the average of ‘n’ measurements taken at a given sample rate, for the specified channel. \n
	/// The result will be for either voltage or current depending on the selected measure mode. \n
	/// If the VI hardware does not support a sampling period, it will be implemented in software. \n
	/// If implemented in software, the sampling period will be as close as possible, but will not be accurate. \n
	/// Setting the sample period to zero indicates no delay between samples.
	/// \param slot - The value for slot may be any legal tester slot number.  The generic PMU library will "map" that slot to the PMU instrument residing in that cage.
	/// \param channel - channel number.
	/// \param samples - number of samples to average.
	/// \param sample_period - period for sample measurements.
	/// \param result - returned value for the measurement.
	///
	/// \return true if success, false otherwise.
	bool measure_average(int slot, unsigned short channel, int samples, double sample_period, double &result);
	//@}

	/// \name Miscellaneous
	//@{

	/// \brief  This function returns a value indicating whether the PMU is calibrated.
	///
	/// It compares the timestamp of the most recent calibration with the required calibration interval to determine if the PMU is calibrated.
	/// \param slot - The value for slot may be any legal tester slot number.  The generic PMU library will "map" that slot to the PMU instrument residing in that cage.
	///
	/// \return true means calibrated, false means not calibrated.
	bool is_pmu_calibrated(int slot);
	//@}
private:
	DcvPmu(const DcvPmu&);
	DcvPmu &operator=(const DcvPmu&); //making non copyable

	#ifndef DOXYGEN_SHOULD_SKIP_THIS
		void* m_pImpl;
	#endif
}; // DcvPmu

} // end of namespace DCVAPI

} // end of namespace LTXC

/// @}

