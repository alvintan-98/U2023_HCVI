///////////////////////////////////////////////////////
//
//      DMM DIAG DRIVER
//
///////////////////////////////////////////////////////

#include "UnisonDriver.h"
#include "testerbus/manager/TesterBusIf.h"
#include "DMMDiag.h"

//#define DEBUG_PRINT 1
#undef DEBUG_PRINT

extern UTL_PROPERTY_MANAGER *dmmPM;
using namespace LTXC;

namespace {

#if defined(DEBUG_PRINT)
	int showDebug(1);
#else
	int showDebug(0);
#endif

}

//-------------------------------------------------------------------------------------------------
// Start of DMM API
//-------------------------------------------------------------------------------------------------

//////////////////////////////////////////////////////////////////////////////
// For detailed comments on each API function, see the header file
// DMMDiag.h.
//////////////////////////////////////////////////////////////////////////////

// GetMeasureRange() is part of the DMM apps API.  SetMeasureRange is
// diag-only.
void UTL_DMMDIAG::SetMeasureRange(PinM pin, double rng)
{
	IDRIVER_TRACE();
	// A FloatM1D is used here, because the apps driver has previously defined
	// the DMM_PR_MEASURE_RANGE property as UTL_PROPERTY_VALUE_FLOAT_PM1D.
	// Size == 1 (we don't really need an array here), and the value is rng.
	FloatM1D rangeM1D(1, rng);

	dmmPM->WriteProperty(DMM_PR_MEASURE_RANGE, PinML(pin), rangeM1D);
}

// GetMeasureResolution() is part of the DMM apps API.  SetMeasureResolution is
// diag-only.
void UTL_DMMDIAG::SetMeasureResolution(PinM pin, double res)
{
	IDRIVER_TRACE();
	// A FloatM1D is used here, because the apps driver has previously defined
	// the DMM_PR_MEASURE_RESOLUTION property as UTL_PROPERTY_VALUE_FLOAT_PM1D.
	// Size == 1 (we don't really need an array here), and the value is res.
	FloatM1D resM1D(1, res);

	dmmPM->WriteProperty(DMM_PR_MEASURE_RESOLUTION, PinML(pin), resM1D);
}

void UTL_DMMDIAG::SetMeasureRate(PinM pin, const DMMRateS &rate)
{
	IDRIVER_TRACE();
	DMMRateM1D rateM1D(1, DMMRateM(rate));
	dmmPM->WriteProperty(DMM_PR_MEASURE_RATE, PinML(pin), rateM1D);
}

void UTL_DMMDIAG::SetVoltageConfig(PinM pin, double range, double resolution)
{
	IDRIVER_TRACE();
	DMM_CONFIG_STRUCT cfg(DMM_MODE_MEASURE_V, range, resolution);
	dmmPM->WriteProperty(DMM_PR_CONFIG, PinML(pin), cfg);
}

void UTL_DMMDIAG::SetCurrentConfig(PinM pin, double range, double resolution)
{
	IDRIVER_TRACE();
	DMM_CONFIG_STRUCT cfg(DMM_MODE_MEASURE_I, range, resolution);
	dmmPM->WriteProperty(DMM_PR_CONFIG, PinML(pin), cfg);
}

void UTL_DMMDIAG::SetResistanceConfig(PinM pin, DMM_Enum::eWire wiring,
	double range, double resolution)
{
	IDRIVER_TRACE();
	DMMMeasureModeS mode;
	switch (wiring) {
	case DMM_Enum::two_Wire:
		mode = DMM_MODE_MEASURE_R2W;
		break;
	case DMM_Enum::four_Wire:
		mode = DMM_MODE_MEASURE_R4W;
		break;
	default:
		mode = DMM_DISCONNECTED;
		break;
	}
	DMM_CONFIG_STRUCT cfg(mode, range, resolution);
	dmmPM->WriteProperty(DMM_PR_CONFIG, PinML(pin), cfg);
}

	// Takes a meter reading without changing any meter settings, and returns the
	// result as a floating point number. If the meter has been previously set up
	// to take multiple samples, the returned value will be the average of those
	// samples, as computed by the meter.  Note that the System Apps driver also
	// provides a function with the same name that takes range and resolution as
	// input arguments, and performs the necessary meter configuration in a single
	// call.  The Diag function is for tests that need to separate setup from
	// measurement.
double UTL_DMMDIAG::Measure(PinM pin, double simValue)
{
	IDRIVER_TRACE();

	FloatM1D resultM1D(1, 0.0);
	FloatM1D simValueM1D(1, simValue);

	dmmPM->ReadProperty(DMM_PR_READ_MEASURE,
		static_cast<const PinML>(pin), resultM1D, simValueM1D);
	double result = resultM1D[UTL_SiteInfo::GetFirstActiveSite()][0];
	return result;
}

void UTL_DMMDIAG::ReadStatistics(PinM pin, int samples, double &avg, double &min, double &max)
{
	IDRIVER_TRACE();
	if (Core::TesterBusIf().isSimMode()) {
		// In sim, return the input values unchanged, as the statistics.
		return;
	}
	DMM_STATISTICS_STRUCT stats(samples, avg, min, max);

	// Set # of samples
	dmmPM->WriteProperty(DMM_PR_STATISTICS, PinML(pin), stats);
	// Make measurement and return the values.
	dmmPM->ReadProperty(DMM_PR_STATISTICS,
		static_cast<const PinML>(pin), stats);
	avg = stats.Average;
	min = stats.Min;
	max = stats.Max;
}


void UTL_DMMDIAG::SetAutoZero(PinM pin, const DMMAutoZeroS &autoZero)
{
	IDRIVER_TRACE();

	DMMAutoZeroM1D autoZeroM1D(1, DMMAutoZeroM(autoZero));
	dmmPM->WriteProperty(DMM_PR_AUTO_ZERO, PinML(pin), autoZeroM1D);
}


void UTL_DMMDIAG::SetInputImpedance(PinM pin, double r)
{
	IDRIVER_TRACE();
	FloatM1D impM1D(1, r);

	dmmPM->WriteProperty(DMM_PR_INPUT_IMPEDANCE, PinML(pin), impM1D);
}
double UTL_DMMDIAG::GetInputImpedance(PinM pin, double simValue)
{
	IDRIVER_TRACE();

	FloatM1D impM1D(1, 0.0);
	FloatM1D simValueM1D(1, simValue);

	// 'simValueM1D' is not used by the physical driver, but the ReadProperty syntax
	// requires it.
	dmmPM->ReadProperty(DMM_PR_INPUT_IMPEDANCE,
		static_cast<const PinML>(pin), impM1D, simValueM1D);
	double r = static_cast<double>(impM1D[UTL_SiteInfo::GetFirstActiveSite()][0]);
	return r;
}

bool UTL_DMMDIAG::UsingRearTerminals(PinM pin, bool simValue)
{
	IDRIVER_TRACE();
	BoolM1D usingRearM1D(1, false);
	BoolM1D simValueM1D(1, simValue);
	dmmPM->ReadProperty(DMM_PR_REAR, PinML(pin), usingRearM1D, simValueM1D);
	bool r = static_cast<bool>(usingRearM1D[UTL_SiteInfo::GetFirstActiveSite()][0]);
	return r;
}

void UTL_DMMDIAG::DisplayOff(PinM pin, bool b, std::string msg)
{
	IDRIVER_TRACE();
	if (Core::TesterBusIf().isSimMode()) {
		return;
	}

	// b==false - turn display on
	// b==true - turn display off
	DMM_DISPLAY_CTL_STRUCT dispStruct(b, msg);

	dmmPM->WriteProperty(DMM_PR_DISPLAY, PinML(pin), dispStruct);
}

void UTL_DMMDIAG::LockFrontPanel(PinM pin, bool b)
{
	IDRIVER_TRACE();
	BoolS lockS(b);

	// WriteProperty will up-cast BoolS to IntS.
	dmmPM->WriteProperty(DMM_PR_FRONT_PANEL, PinML(pin), lockS);
}

std::string UTL_DMMDIAG::GetSerialNum(PinM pin, std::string simValue)
{
	IDRIVER_TRACE();

	StringM1D serialM1D(1, "");
	StringM1D simValueM1D(1, "");

	dmmPM->ReadProperty(DMM_PR_SERIAL_NUM,
		PinML(pin), serialM1D, simValueM1D);
	std::string s = static_cast<std::string>(serialM1D[UTL_SiteInfo::GetFirstActiveSite()][0]);
	return s;
}

void UTL_DMMDIAG::WriteString(PinM pin, std::string s)
{
	IDRIVER_TRACE();
	StringM1D strM1D(1, s.c_str());

	dmmPM->WriteProperty(DMM_PR_STRING, PinML(pin), strM1D);
}

std::string UTL_DMMDIAG::ReadString(PinM pin, std::string simValue)
{
	IDRIVER_TRACE();
	StringM1D strM1D(1, "");
	StringM1D simValueM1D(1, "");

	// 'simValueM1D' is not used by the physical driver, but the ReadProperty syntax
	// requires it.
	if (showDebug) {
		std::cout << "UTL_DMMDIAG::ReadString()  " << std::endl;
	}
	if (Core::TesterBusIf().isSimMode()) {
		return simValue;
	}
	dmmPM->ReadProperty(DMM_PR_STRING,
		static_cast<const PinML>(pin), strM1D, simValueM1D);
	std::string s = static_cast<std::string>(strM1D[UTL_SiteInfo::GetFirstActiveSite()][0]);
	return s;
}

void UTL_DMMDIAG::setNPLC(PinM pin, DMM_MEASURE_MODE mode, double nplc)
{
	IDRIVER_TRACE();
	if (Core::TesterBusIf().isSimMode()) {
		return;
	}

	DMM_NPLC_STRUCT nplcStruct(mode, nplc);

	dmmPM->WriteProperty(DMM_PR_NPLC, PinML(pin), nplcStruct);
}

double UTL_DMMDIAG::getNPLC(PinM pin, DMM_MEASURE_MODE mode, double simValue)
{
	IDRIVER_TRACE();
	if (Core::TesterBusIf().isSimMode()) {
		return simValue;
	}

	DMM_NPLC_STRUCT nplcStruct(mode, 0.0);
	dmmPM->ReadProperty(DMM_PR_NPLC,
		static_cast<const PinML>(pin), nplcStruct);
	return nplcStruct.Nplc;
}

void UTL_DMMDIAG::setTimeout(PinM pin, double timeout)
{
	IDRIVER_TRACE();
	if (Core::TesterBusIf().isSimMode()) {
		return;
	}
	FloatM1D impM1D(1, timeout);
 	dmmPM->WriteProperty(DMM_PR_TIMEOUT, PinML(pin), impM1D);
 }

double UTL_DMMDIAG::getTimeout(PinM pin, double simValue)
{
	IDRIVER_TRACE();
	if (Core::TesterBusIf().isSimMode()) {
		return simValue;
	}
	FloatM1D impM1D(1, 0.0);
	FloatM1D simValueM1D(1, simValue);
	dmmPM->ReadProperty(DMM_PR_TIMEOUT, static_cast<const PinML>(pin), impM1D, simValueM1D);
	double value = impM1D.GetScalarValue();
	return value;
 }
// The following line resulted in undefined symbols in the client code (e.g.
// dmd_bringup).  It was found that the UTL:: namespace prefix is required for
// executables to link properly to the dmm generic driver library.
// UTL_DMMDIAG DMMDIAG;

UTL::UTL_DMMDIAG UTL::DMMDIAG;

