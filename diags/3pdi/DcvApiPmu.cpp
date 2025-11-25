////////////////////////////////////////////////////////////////////////////////
//  File:        DcvApiPmu.cpp
//
//  Contains implementation for LTXC::DCVAPI::DcvPmu
//  a 3rd party wrapper class for DcvPMU internal class.
//  (see /vobs/diags/include/DcvPmu.h )
////////////////////////////////////////////////////////////////////////////////

#include "dev/DcvApiPmu.h"
#include <stdexcept>
#include "libdiags/ovi_DcvPmu/ovi_DcvPmu.h"             // for ovi_DcvPmu
#include "libdiags/thctl_DcvPmu/thctl_DcvPmu.h"         // for thctl_DcvPmu
#include "system/diag/SYSTEMDiag.h"                     // for UTL_SYSTEMDIAG
#include "dev/UnisonErrors.h"

using namespace UTL;

namespace LTXC {
namespace DCVAPI {

static const ::DcvPmu::ForceMode dcvForceModeArray[] =
{
	::DcvPmu::ForceVoltage,
	::DcvPmu::ForceCurrent,
	::DcvPmu::ForceNone
};

DcvPmu::DcvPmu()
{
	StringS ThType = UTL_SYSTEMDIAG::GetTestHeadType();
	if (ThType == "DMD")
	{
		// Diamond "DMD" does not have or need a PMU
		// UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Diamond does not have or need a PMU.", NO_SITES, StringS(""), __FILE__, __LINE__);
		throw std::logic_error("Diamond does not have or need a PMU.");
	}

	if (ThType == "DMDx" || ThType == "DxV")
	{
		m_pImpl = new thctl_dcvpmu();
	}
	else  // "CX", "RX", "EX", "DX", "MX", "MX20C", or "LX"
	{
		m_pImpl = new ovi_dcvpmu();
	}
}


// static_cast construction doesn't compile with "::DcvPmur*" directly.
typedef ::DcvPmu* PtrToInternalMeter;

DcvPmu::~DcvPmu()
{
//	delete static_cast<::DcvPmu*>(m_pImpl); << Does not compile
	delete static_cast<PtrToInternalMeter>(m_pImpl);
}

bool DcvPmu::init(int slot)
{
	return static_cast<PtrToInternalMeter>(m_pImpl)->init(slot);
}


bool DcvPmu::close_relay_cal_bus(int slot, unsigned short channel)
{
	return static_cast<PtrToInternalMeter>(m_pImpl)->close_relay_cal_bus(slot, channel);
}

bool DcvPmu::open_relay_cal_bus(int slot, unsigned short channel)
{
	return static_cast<PtrToInternalMeter>(m_pImpl)->open_relay_cal_bus(slot, channel);
}


bool DcvPmu::gate_on(int slot, unsigned short channel)
{
	return static_cast<PtrToInternalMeter>(m_pImpl)->gate_on(slot, channel);
}

bool DcvPmu::gate_off(int slot, unsigned short channel)
{
	return static_cast<PtrToInternalMeter>(m_pImpl)->gate_off(slot, channel);
}

bool DcvPmu::force(int slot, unsigned short channel, double voltage, double vrange, double current, double irange, ForceMode mode)
{
	if ((unsigned int)mode > ForceNone)
	{
		UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Unknown DcvPmu::ForceMode enum type", NO_SITES, StringS(""), __FILE__, __LINE__);
		return false;
	}
	return static_cast<PtrToInternalMeter>(m_pImpl)->force(slot, channel, voltage, vrange, current, irange, dcvForceModeArray[mode]);
}

bool DcvPmu::set_measure_mode_voltage(int slot, unsigned short channel, double vrange)
{
	return static_cast<PtrToInternalMeter>(m_pImpl)->set_measure_mode_voltage(slot, channel, vrange);
}


bool DcvPmu::measure(int slot, unsigned short channel, double &result)
{
	return static_cast<PtrToInternalMeter>(m_pImpl)->measure(slot, channel, &result);
}

bool DcvPmu::measure_average(int slot, unsigned short channel, int samples, double sample_period, double &result)
{
	return static_cast<PtrToInternalMeter>(m_pImpl)->measure_average(slot, channel, samples, sample_period, &result);
}

bool DcvPmu::is_pmu_calibrated(int slot)
{
	return static_cast<PtrToInternalMeter>(m_pImpl)->is_pmu_calibrated(slot);
}

} // DCVAPI
} // LTXC


