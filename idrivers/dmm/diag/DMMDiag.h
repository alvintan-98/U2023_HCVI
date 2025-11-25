#pragma once

///////////////////////////////////////////////////////
//
//      DMM DIAG DRIVER
//      Additional APIs unique to diags.
//
///////////////////////////////////////////////////////

#include "UnisonDiagnosticDrivers.h"
//#include "support_lib/dmm_support/DMMDiagEnum.h"

namespace UTL {
class PinM;					// forward reference
class PinML;					// forward reference
};

namespace DMM_Enum {
    enum eWire {two_Wire,four_Wire};
}

namespace UTL
{

enum DMM_MEASURE_RATE {DMM_RATE_FAST, DMM_RATE_SLOW} ;
typedef EnumS<DMM_MEASURE_RATE> DMMRateS;
typedef EnumM<DMM_MEASURE_RATE> DMMRateM;
typedef EnumM1D<DMM_MEASURE_RATE> DMMRateM1D;

enum DMM_AUTO_ZERO {DMM_AUTO_ZERO_OFF, DMM_AUTO_ZERO_ONCE, DMM_AUTO_ZERO_ON} ;
typedef EnumS<DMM_AUTO_ZERO> DMMAutoZeroS;
typedef EnumM<DMM_AUTO_ZERO> DMMAutoZeroM;
typedef EnumM1D<DMM_AUTO_ZERO> DMMAutoZeroM1D;

/* Class for DMMDIAG driver API calls */
class UTL_DMMDIAG : public UTL_DMM
{
public:
	UTL_DMMDIAG()   {};  // xtor
	~UTL_DMMDIAG()  {};  // dtor

	// Sets the measurement range for the specified meter. The actual hardware
	// range chosen depends on the meter used. It will be the smallest hardware
  // range greater than or equal to the absolute value of rng.  The caller is
  // responsible for calling SetMeasureMode (in the apps API) before calling
  // SetMeasureRange.
	void SetMeasureRange(PinM pin, double rng);

	// These functions set the measurement mode, range, and resolution with a
	// single call.  Unlike the DMM Apps API's, the changes are written to the
	// meter immediately.  The actual hardware range chosen depends on the meter
	// used.  Available ranges (and resolution value) will vary depending on the
	// measure mode. Range will be the smallest hardware range greater than or
	// equal to the absolute value of rng.  Resolution will be sent to the meter
	// and interpreted by the meter, not by the software.
	// Input args:
	//    pin - represents a single DMM pin resource
	//    rng - if >= 0, chooses range as described above.  The following special
	//          cases (negative numbers) also apply:
	//          -1 : auto-ranging
	//          -2 : lowest available range
	//          -3 : highest available range
	//    resolution - if >= 0, chooses res as described above.  The following
	//          special cases (negative numbers) also apply:
	//          -1 : default resolution (5 1/2 digits slow for 34401A)
	//          -2 : highest resolution
	//          -3 : lowest resolution (least # of digits)
	void SetVoltageConfig(PinM pin, double rng, double resolution);
	void SetCurrentConfig(PinM pin, double rng, double resolution);
	void SetResistanceConfig(PinM pin, DMM_Enum::eWire w, double rng, double resolution);

	// Set the meters measurement resolution. res should be expressed as a
	// floating-point fraction, e.g. 0.001. Specify the resolution in the same
	// units as the measurement function, not in number of digits. For example,
	// for dc volts, specify the resolution in volts. For resistance, specify the
	// resolution in ohms.
	void SetMeasureResolution(PinM pin, double res);

	// Set the meters measurement rate (fast or slow). Slow measurements have
	// better accuracy.
	void SetMeasureRate(PinM pin, const DMMRateS &rate);

	// Takes a meter reading without changing any meter settings, and returns the
	// result as a floating point number. If the meter has been previously set up
	// to take multiple samples, the returned value will be the average of those
	// samples, as computed by the meter.  Note that the System Apps driver also
	// provides a function with the same name that takes range and resolution as
	// input arguments, and performs the necessary meter configuration in a single
	// call.  The Diag function is for tests that need to separate setup from
	// measurement.
	double Measure(PinM pin, double simValue);

	// Programs the meter to take a specified number of readings (samples), and
	// returns the statistics for that sample set. The meter configuration is not
	// changed, except to take multiple samples.  In simulation, the average, min,
	// and max values are returned to the caller without alteration.
	void ReadStatistics(PinM pin, int samples, double &avg, double &min, double &max);

	// Enables (true) or disables (false) the meter's auto-zero mode, for those
	// meters which support this feature.
	void SetAutoZero(PinM pin, const DMMAutoZeroS &autoZero);

	// Set and read the meters input impedance, for those meters which support
	// this feature. The input value is a double, for portability, but the meter
	// hardware generally supports only two possible values. The actual impedance
	// chosen will be the smallest hardware-supported value greater than or equal
	// to the absolute value of r. For "GetInputImpedance," the returned value
	// will be one of the supported values from the manufacturer's data sheet.
	void SetInputImpedance(PinM pin, double r);
	double GetInputImpedance(PinM pin, double simValue);

	// For those meters which support multiple DC inputs, returns true if the
	// meter is configured to measure from the rear terminals (the typical
	// rack-mounted scenario), or false if configured to measure from the front
	// terminals (the lab bench scenario). There is no 'set' function provided for
	// this feature, since the commonly used meters do not allow remote control of
	// this setting.  To determine if a meter is present, use the
	// SYS.InventoryUnitPresent driver call.
	bool UsingRearTerminals(PinM pin, bool simValue);

	// Allows diags to turn off updating of the front-panel display, for those
	// meters that support it. This does not blank the display, it merely disables
	// updating, to speed up throughput. 'True' turns off, and 'false' turns on.
	// An optional 'msg' will be displayed when the display is turned off. 'msg'
	// is ignored if the display is on.  When the input arg is 'true',
	// 'LockFrontPanel' will disable the controls on the meter front panel.
	void DisplayOff(PinM pin, bool b, std::string msg);
	void LockFrontPanel(PinM pin, bool b);

	// Returns the serial number of the meter, as a string, for those meters that
	// support it. If you need to know the meter type (model number), see
	// SYS.InventoryUnitPresent in the Unison API user manual.
	std::string GetSerialNum(PinM pin, std::string simValue);

	// For the rare cases where the published API does not meet your needs, raw
	// write and read of meter command strings and responses is provided. Note
	// that the meter language syntax differs for the commonly used meters (34401A
	// and 3458A). Therefore, diag code using these calls is inherently
	// non-generic.  Use sparingly.
	void WriteString(PinM pin, std::string);
	std::string ReadString(PinM pin, std::string simValue);

	// The following API functions exist for support of methods in the
	// CSCHP34401A legacy DMD meter driver.  The preferred way to set number of
	// power line cycles is to set the measurement range and rate.
	void setNPLC(PinM pin, DMM_MEASURE_MODE mode, double nplc);
	double getNPLC(PinM pin, DMM_MEASURE_MODE mode, double simValue);

	void setTimeout(PinM pin, double timeout);
	double getTimeout(PinM pin, double simValue);
};   // UTL_DMM


extern UTL_DMMDIAG DMMDIAG;         /* Instantiated class for DMMDIAG driver APIs */

} // namespace UTL

