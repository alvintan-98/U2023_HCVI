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

////////////////////////////////////////////////////////////////////////////////////////////
/// \file DcvApiMeter.h
/// \brief Contains definitions of 3rd party DcvMeter - the wrapper class for Generic Meter.
///
/// Class definition for Generic Meter wrapper class.
////////////////////////////////////////////////////////////////////////////////////////////
/// @{
/// @ingroup Diags


/// General namespace for all LTXC API's and related objects.
namespace LTXC
{
/// Top-level namespace for all API's related to diagnostics, calibration, and verify (DCV).
namespace DCVAPI
{

/// \brief A class that provide interaface for Generic Meter functions
///
/// DcvMeter is wrapper class for Generic Meter
class DcvMeter
{
	private:
		/// \name Prevent copies and assignments
		//@{
		DcvMeter(const DcvMeter& );
		DcvMeter& operator = (const DcvMeter& );
		//@}
	public:
		/// Measurement Ranges
		typedef enum
		{
			DCVM_NULL_RANGE,	///< null range
			DCVM_100_MILLI_V,	///< 100mV (voltage range )
			DCVM_1_V,			///< 1V
			DCVM_10_V,			///< 10V
			DCVM_100_V,			///< 100V
			DCVM_1000_V,		///< 1000V
			DCVM_10_OHM,		///< 10 ohm (resistance range)
			DCVM_100_OHM,		///< 100 ohm
			DCVM_1K_OHM,		///< 1 kilo ohm
			DCVM_10K_OHM,		///< 10 kilo ohm
			DCVM_100K_OHM,		///< 100 kilo ohm
			DCVM_1M_OHM,		///< 1 milli ohm
			DCVM_10M_OHM,		///< 10 milli ohm
			DCVM_100M_OHM,		///< 100 milli ohm
			DCVM_1G_OHM,		///< 1 giga ohm
			DCVM_100_NANO_I,	///< 100 nano-Amp (current range)
			DCVM_1_MICRO_I,		///< 1 micro-Amp
			DCVM_10_MICRO_I,	///< 10 micro-Amp
			DCVM_100_MICRO_I,	///< 100 micro-Amp
			DCVM_1_MILLI_I,	 	///< 1 milli-Amp
			DCVM_10_MILLI_I, 	///< 10 milli-Amp
			DCVM_100_MILLI_I,	///< 100 milli-Amp
			DCVM_1_I,			///< 1 A
			DCVM_10_I,			///< 10 A
			DCVM_3_I,			///< 3 A
			DCVM_1000_HZ,		///< 1000 Hz (frequency range)
			DCVM_10K_HZ,		///< 10 kilo Hz
			DCVM_100K_HZ,		///< 100 kilo Hz
			DCVM_1M_HZ  		///< 1 mega Hz
		} Measure_Range;

		/// Measurement Types
		typedef enum
		{
			DCVM_NULL_MEASURE,	///< null measurement
			DCVM_VOLTS_DC,		///< dc voltage measurement
			DCVM_VOLTS_AC,		///< ac voltage measurement
			DCVM_CURRENT_DC,	///< dc current measurement
			DCVM_CURRENT_AC,	///< ac current measurement
			DCVM_RESISTANCE,	///< resistance measurement
			DCVM_FREQUENCY,		///< frequency(or period) measurement
			DCVM_DIODE,			///< check diodes
			DCVM_FOUR_RES,		///< 4-Wire ohms measurement
		} Measure_Type;

		/// AC Signal Filters (Applies to ac voltage and ac current measurements only.)
		typedef enum
		{
			DCVM_NULL_RATE,		///< null rate
			DCVM_SLOW_RATE,		///< slow filter
			DCVM_MEDIUM_RATE,	///< medium filter
			DCVM_FAST_RATE,		///< fast filter
		} Measure_Rate;


		/// \name Constructor / Destructor
		//@{

		/// \brief Constructor
		///
		/// Throws std::runtime_error exception if the device not found \b
		DcvMeter();

		/// \brief Destructor
		virtual ~DcvMeter();
		//@}

		/// \name Meter Configuration Methods
		/// The following methods will be used to configure the meter.
		//@{

		/// The intent of this method is to configure the meter to make a measurement.
		/// The user will need to specify the desired type of measurement, for example volts,
		/// and the desired range for the measurement.
		///
		/// \param measure_type - desired type of measurement. Can be any from Measure_Type enum.
		/// \param range		- desired range for the measurement. Can be any from Measure_Range enum.
		/// \param measure_rate - desired rate of measurement. Can be any from Measure_Rate enum.
		/// \param resolution	- an indication of how many digits of precision should be used meter measurements.
		///
		/// \return true if success, false otherwise.
		bool set_meter_config(Measure_Type measure_type, Measure_Range range, Measure_Rate measure_rate, double resolution);

		///	This method needs to clear any errors and reset the meter.
		///
		/// \return true if success, false otherwise.
		bool meter_reset(void);

		/// This method places the meter in remote mode so that the operating system can
		/// communicate to the meter through either GPIB or RS232.
		///
		/// \return true if success, false otherwise.
		bool set_remote(void);

		/// This method places the meter in local mode so that a user can modify how it is set up.
		/// This may not be needed for there is button on the front of both the HP34401A and the HP3458A.
		///
		/// \return true if success, false otherwise.
		bool set_local(void);

		/// This method sends a Boolean value indicating whether the meter is configured to make measurements using the rear (true) or front (false) terminals.
		/// Changing this setting requires pushing a button on the meter front panel.
		///
		/// \return true if success, false otherwise.
		bool rear_terminals_connected(void);

		/// Sets the meter’s input resistance (impedance) to the chosen value.
		/// For the typical case of the Agilent 34401A meter, only two input resistance values are available: 10 million ohms, and 10 billion ohms.
		/// The software will round the requested value to the closest available meter setting.
		/// The change does not take effect until set_meter_config() is called.
		///
		/// \param resistance - input resistance for the meter.
		///
		/// \return true if success, false otherwise.
		bool SetInputResistance(double resistance);

		/// Returns a floating-point value indicating the resistance (impedance) setting of the meter input terminals.
		/// For the typical case of the Agilent 34401A meter, the return value will be 10 million or 10 billion (the units are ohms).
		///
		/// \param sim_value - value that will be returned when running an offline tester simulation. Default value for sim_value is 10.0E+06.
		///
		/// \return  Value indicating the resistance (impedance) setting of the meter input terminals.
		double GetInputResistance(double sim_value = 10.0E+06);

		/// This method checks to see if the DVM is present (installed) on the tester host computer.
		///
		/// param slot			- number to select which cage (or IMA, or head) will be connected to the meter. Any legal slot number is allowed, and that slot number will be “mapped” to the cal bus for that slot’s cage.
		/// param DVMrequired	- Boolean indicating whether the caller (i.e. the diagnostic) requires the meter (true), or can do something useful if it is not present (false).
		/// param sim_value		- value that will be returned when running an offline tester simulation. Default value for sim_value is 1.
		///
		/// \return It can return 3 possible values {1, 0, -1}, which tell's the caller if the external meter is present and connected properly. 3PTODO: Explain returned values
		int  DVMPresent(int slot, bool DVMrequired, int sim_value = 1);
		//@}

		/// \name Meter Measurement Methods
		///This method makes a single measurement using the meter and returns the results to the caller.
		//@{

		/// The intent of this method is to make a single measurement with the meter.
		///
		/// \param value		- measured value
		/// \param sim_value	- value that will be returned when running an offline tester simulation. Default value for sim_value is 0.0.
		///
		/// \return true if success, false otherwise.
		bool make_meter_measurement(double &value, double sim_value = 0.0);
		//@}

		/// \name Connection Methods
		///These methods are used to connect or disconnect the meter from tester resources.
		///The actual resources (e.g. the cal bus) will differ somewhat from tester to tester.
		//@{

		/// Connect the DVM to the tester calibration bus, and configure the meter for measuring current.
		///
		/// param slot - number to select which cage (or IMA, or head) will be connected to the meter.  Any legal slot number is allowed, and that slot number will be “mapped” to the cal bus for that slot’s cage.
		///
		/// \return true if success, false otherwise.
		bool ConnectDVMCurrent(int slot);

		/// Connect the DVM to the tester calibration bus, and configure the meter for measuring voltage.
		///
		/// \param slot - number to select which cage (or IMA, or head) will be connected to the meter.  Any legal slot number is allowed, and that slot number will be “mapped” to the cal bus for that slot’s cage.
		///
		/// \return true if success, false otherwise.
		bool ConnectDVMVoltage(int slot);

		/// Connect the DVM to the tester calibration bus, and configure the meter for measuring voltage.
		///
		/// \param slot		- number to select which cage (or IMA, or head) will be connected to the meter. Any legal slot number is allowed, and that slot number will be “mapped” to the cal bus for that slot’s cage.
		/// \param viaRelay - define's how will be made the connection. If "viaRelay" is true, the connection will be made using relays, otherwise using photomos or semiconductor switch. This option is not supported on all tester types.
		///
		/// \return true if success, false otherwise.
		bool ConnectDVMVoltage(int slot, bool viaRelay);

		///	Connect the DVM to the tester calibration bus, and configure the meter for measuring resistance.
		///
		/// \param slot     - number to select which cage (or IMA, or head) will be connected to the meter.  Any legal slot number is allowed, and that slot number will be “mapped” to the cal bus for that slot’s cage.
		/// \param fourWire	- define's which configuration will be used. If true, "fourWire"   will configure the meter for a 4-wire measurement, normally used when very small resistances are expected. If false, a normal 2-wire ohmmeter configuration will be used. This option is  not supported for all tester types.
		///
		/// \return true if success, false otherwise.
		bool ConnectDVMResistance(int slot, bool fourWire);

		/// Disconnect the DVM from the tester calibration bus, and configure the meter for measuring resistance.
		///  No "viaRelay" argument is required, since all relays / switches are opened unconditionally.
		///  This function will open the relays/switches, even if they were closed via means other than the DCV generic Meter.
		///
		/// \param slot - number to select which cage (or IMA, or head) will be connected to the meter.  Any legal slot number is allowed, and that slot number will be “mapped” to the cal bus for that slot’s cage.
		///
		/// \return true if success, false otherwise.
		bool DisconnectDVM(int slot);
		//@}

	private:
		#ifndef DOXYGEN_SHOULD_SKIP_THIS
			void* m_pImpl;
		#endif
};

} // end of namespace DCVAPI

} // end of namespace LTXC

/// @}

