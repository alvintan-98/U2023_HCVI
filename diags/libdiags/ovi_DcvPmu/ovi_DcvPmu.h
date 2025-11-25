////////////////////////////////////////////////////////////////////////////////
// File:        ovi_DcvPmu.h
//
// Detailed comments on DcvPmu functions appear in the base class
// (DcvPmu.cpp).  The comments in this file are mainly limited to pointing out
// implementation details, and differences from the generic behavior.
//
////////////////////////////////////////////////////////////////////////////////

#ifndef INC_OVI_DCVPMU
#define INC_OVI_DCVPMU

#ifndef   WIN32
#define OVI_DCVPMU_API	/*nothing*/
#define OVI_DCVPMU_DATA	extern
#define OVI_DCVPMU_CLASS	/*nothing*/
#else  /* WIN32 */
#ifdef OVI_DCVPMU_DLL
#define OVI_DCVPMU_API	__declspec(dllexport)
#define OVI_DCVPMU_DATA	extern __declspec(dllexport)
#define OVI_DCVPMU_CLASS	__declspec(dllexport)
#else
#define OVI_DCVPMU_API	__declspec(dllimport)
#define OVI_DCVPMU_DATA	extern __declspec(dllimport)
#define OVI_DCVPMU_CLASS	__declspec(dllimport)
#endif
#endif /* WIN32 */

#include "DcvPmu.h"


// ^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^
class OVI_DCVPMU_CLASS ovi_dcvpmu	:	public DcvPmu
{
public:
				ovi_dcvpmu();
				ovi_dcvpmu(unsigned int cage, int slot);
				~ovi_dcvpmu();

	virtual bool 		init(int slot);

	virtual bool		connect_channel(int slot, unsigned short channel);
	virtual bool		disconnect_channel(int slot, unsigned short channel);

	virtual bool		connect_force(int slot, unsigned short channel);
	virtual bool		disconnect_force(int slot, unsigned short channel);
	virtual bool		connect_sense(int slot, unsigned short channel);
	virtual bool		disconnect_sense(int slot, unsigned short channel);

	virtual bool		close_relay_analog_bus_hi(int slot, unsigned short channel, int busNum);
	virtual bool		close_relay_analog_bus_lo(int slot, unsigned short channel, int busNum);
	virtual bool		open_relay_analog_bus_hi(int slot, unsigned short channel, int busNum);
	virtual bool		open_relay_analog_bus_lo(int slot, unsigned short channel, int busNum);

	virtual bool		close_relay_cal_bus(int slot, unsigned short channel);
	virtual bool		open_relay_cal_bus(int slot, unsigned short channel);

	virtual bool		close_local_ground_sense(int slot);
	virtual bool		open_local_ground_sense(int slot);

	virtual bool		gate_on(int slot, unsigned short channel);
	virtual bool		gate_off(int slot, unsigned short channel);

	virtual bool		force(int slot, unsigned short channel, double voltage, double vrange, double current, double irange, ForceMode mode);

	virtual bool		set_measure_mode_voltage(int slot, unsigned short channel, double vrange);
	virtual bool		set_measure_mode_current(int slot, unsigned short channel, double irange);
	virtual bool		measure(int slot, unsigned short channel, double *result);
	virtual bool		measure_average(int slot, unsigned short channel, int samples, double sample_period, double *result, double *stdev = 0);
	virtual bool		measure_setup(int slot, unsigned short channel, int instance,
				int num_samples, double sample_period, bool must_use_hw);
	virtual bool		read_measured(int slot, unsigned short channel, int instance,
				int num_samples, std::vector<double> &result);
	virtual bool		is_pmu_calibrated(int slot);


private:
	unsigned int	cage_no;
	unsigned int	slot_no;

	unsigned int	first_channel;
	unsigned int	last_channel;

	double			max_positive_voltage;
	double			max_negative_voltage;
	double			max_positive_current;
	double			max_negative_current;

	MeasureMode		meas_mode;

	bool			dcvpmu_object_init();
	bool			valid_channel(unsigned short channel, const char *calling_func);
	unsigned int    oviSlotForCageSlot(int slot);
};

// ^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

#endif /* INC_OVI_DCVPMU */
