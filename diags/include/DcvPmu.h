////////////////////////////////////////////////////////////////////////////////
// File:        DcvPmu.h
//
// Class definition for generic PMU base class.  The comments pertaining to
// each member function are in the implementation file (DcvPmu.cpp).  
//
////////////////////////////////////////////////////////////////////////////////

#ifndef INC_DCVPMU
#define INC_DCVPMU

#include <vector>

// Declaring the class avoids #including the header file when the caller does not need it.
class utl_IPinML;

// ^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^


class DcvPmu
{
public:
	typedef enum
	{
		ForceVoltage,
		ForceCurrent,
		ForceNone  // measure only
	} ForceMode;

	typedef enum 
	{
		MEASURE_VOLTAGE_MODE,
		MEASURE_CURRENT_MODE
	} MeasureMode;

	typedef enum
	{
		ASL_DVI,
		X_OVI,
		PHX_THCTL,
		UNDEFINED
	} PmuType;

	/* 
	This enum will not work for the existing dvi_dcvpmu, which is 0-based.
	Using this enum creates a DVI incompatibility bug for every usage.

	If you "fix" the design, you must fix all derived classes, including DVI
	and the code that uses it.
	*/

	// COMMENTS, PLEASE
	// enum PmuChannel
	// What is the intent of this enum?
	//   Use this enum as DcvPmu::CHAN1 or DcvPmu::CHAN2 when calling ???
	//   None of the DcvPmu member functions expect the PmuChannel enum.

/*	typedef enum
	{
		CHAN1=1,
		CHAN2
	} PmuChannel;
*/
	typedef struct
	{
		PmuType pmu_type;
		unsigned short num_channels;
		unsigned short first_channel_num;
	} PmuInfo;

public:
					DcvPmu();
	virtual			~DcvPmu();

	virtual bool 	init(int slot);
	virtual bool    init(utl_IPinML iPins);

   // SPR 128620 / 130582: added overloads that include "slot" argument.  Slot
   // select is needed for MX, EX, and Phoenix testers.  The channel-only
   // overloads remain (for now), for compatibility with existing diag code.
#ifdef SLOTLESS
	virtual	bool	connect_channel(unsigned short channel);
#endif /* SLOTLESS */
	virtual	bool	connect_channel(int slot, unsigned short channel);
	virtual	bool	connect_channel(utl_IPinML iPins, unsigned short channel);
#ifdef SLOTLESS
	virtual	bool	disconnect_channel(unsigned short channel);
#endif /* SLOTLESS */
	virtual	bool	disconnect_channel(int slot, unsigned short channel);
	virtual	bool	disconnect_channel(utl_IPinML iPins, unsigned short channel);

#ifdef SLOTLESS
	virtual	bool	connect_force(unsigned short channel);
#endif /* SLOTLESS */
	virtual	bool	connect_force(int slot, unsigned short channel);
	virtual	bool	connect_force(utl_IPinML iPins, unsigned short channel);
#ifdef SLOTLESS
	virtual	bool	disconnect_force(unsigned short channel);
#endif /* SLOTLESS */
	virtual	bool	disconnect_force(int slot, unsigned short channel);
	virtual	bool	disconnect_force(utl_IPinML iPins, unsigned short channel);
#ifdef SLOTLESS
	virtual	bool	connect_sense(unsigned short channel);
#endif /* SLOTLESS */
	virtual	bool	connect_sense(int slot, unsigned short channel);
	virtual	bool	connect_sense(utl_IPinML iPins, unsigned short channel);
#ifdef SLOTLESS
	virtual	bool	disconnect_sense(unsigned short channel);
#endif /* SLOTLESS */
	virtual	bool	disconnect_sense(int slot, unsigned short channel);
	virtual	bool	disconnect_sense(utl_IPinML iPins, unsigned short channel);

#ifdef SLOTLESS
	virtual	bool	close_relay_analog_bus(unsigned short channel);
	virtual	bool	open_relay_analog_bus(unsigned short channel);
#endif /* SLOTLESS */

	virtual	bool	close_relay_analog_bus_hi(int slot, unsigned short channel, int busNum);
	virtual	bool	close_relay_analog_bus_hi(utl_IPinML iPins, unsigned short channel, int busNum);

	virtual	bool	close_relay_analog_bus_lo(int slot, unsigned short channel, int busNum);
	virtual	bool	close_relay_analog_bus_lo(utl_IPinML iPins, unsigned short channel, int busNum);

	virtual	bool	open_relay_analog_bus_hi(int slot, unsigned short channel, int busNum);
	virtual	bool	open_relay_analog_bus_hi(utl_IPinML iPins, unsigned short channel, int busNum);

	virtual	bool	open_relay_analog_bus_lo(int slot, unsigned short channel, int busNum);
	virtual	bool	open_relay_analog_bus_lo(utl_IPinML iPins, unsigned short channel, int busNum);


#ifdef SLOTLESS
	virtual	bool	close_relay_cal_bus(unsigned short channel);
#endif /* SLOTLESS */
	virtual	bool	close_relay_cal_bus(int slot, unsigned short channel);
	virtual	bool	close_relay_cal_bus(utl_IPinML iPins, unsigned short channel);
#ifdef SLOTLESS
	virtual	bool	open_relay_cal_bus(unsigned short channel);
#endif /* SLOTLESS */
	virtual	bool	open_relay_cal_bus(int slot, unsigned short channel);
	virtual	bool	open_relay_cal_bus(utl_IPinML iPins, unsigned short channel);

	virtual	bool	close_local_ground_sense(int slot);
	virtual	bool	close_local_ground_sense(utl_IPinML iPins);
	virtual	bool	open_local_ground_sense(int slot);
	virtual	bool	open_local_ground_sense(utl_IPinML iPins);
#ifdef SLOTLESS
	virtual	bool	close_local_ground_sense();
	virtual	bool	open_local_ground_sense();
#endif /* SLOTLESS */

#ifdef SLOTLESS
	virtual	bool	gate_on(unsigned short channel);
#endif /* SLOTLESS */
	virtual	bool	gate_on(int slot, unsigned short channel);
	virtual	bool	gate_on(utl_IPinML iPins, unsigned short channel);
#ifdef SLOTLESS
	virtual	bool	gate_off(unsigned short channel);
#endif /* SLOTLESS */
	virtual	bool	gate_off(int slot, unsigned short channel);
	virtual	bool	gate_off(utl_IPinML iPins, unsigned short channel);

#ifdef SLOTLESS
	virtual	bool	force(unsigned short channel, double voltage, double vrange, double current, double irange, ForceMode mode);
#endif /* SLOTLESS */
	virtual	bool	force(int slot, unsigned short channel, double voltage, double vrange, double current, double irange, ForceMode mode);
	virtual	bool	force(utl_IPinML iPins, unsigned short channel, double voltage, double vrange, double current, double irange, ForceMode mode);

#ifdef SLOTLESS
	virtual	bool	set_measure_mode_voltage(unsigned short channel, double vrange);
#endif /* SLOTLESS */
	virtual	bool	set_measure_mode_voltage(int slot, unsigned short channel, double vrange);
	virtual	bool	set_measure_mode_voltage(utl_IPinML iPins, unsigned short channel, double vrange);
#ifdef SLOTLESS
	virtual	bool	set_measure_mode_current(unsigned short channel, double irange);
#endif /* SLOTLESS */
	virtual	bool	set_measure_mode_current(int slot, unsigned short channel, double irange);
	virtual	bool	set_measure_mode_current(utl_IPinML iPins, unsigned short channel, double irange);
#ifdef SLOTLESS
	virtual	bool	measure(unsigned short channel, double *result);
#endif /* SLOTLESS */
	virtual	bool	measure(int slot, unsigned short channel, double *result);
#ifdef SLOTLESS
	virtual	bool	measure_average(unsigned short channel, int samples, double sample_period, double *result, double *stdev = 0);
#endif /* 0 */
	virtual	bool	measure_average(int slot, unsigned short channel, int samples, double sample_period, double *result, double *stdev = 0);
	virtual	bool	measure_setup(int slot, unsigned short channel, int instance, int samples, double sample_period, bool must_use_hw);
	virtual	bool	read_measured(int slot, unsigned short channel, int instance, int samples, std::vector<double> &result);

	virtual	const	PmuInfo	*get_pmu_info(void) {return &pmu_info;};

	////////////////////////////////////////////////////
	// is_pmu_calibrated()
	// Returns true if the generic PMU serving the specified instrument_slot
	// is calibrated (cal file exists, and is not expired).
	//  
	// Otherwise, displays a message indicating why it failed,
	// and then returns false (cal file not present, cal expired, etc.).
	//
	// This function is declared as pure virtual.  Each derived class MUST
	// provide an implementation.
	virtual	bool    is_pmu_calibrated(int slot) = 0;

protected:
	PmuInfo			pmu_info;
};

// ^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

// Global data

// Global System PMU used for Calibration, Verify, and Checker
extern DcvPmu *g_pmu;		// ptr to meter object

#endif /* INC_DCVPMU */
