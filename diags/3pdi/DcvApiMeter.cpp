////////////////////////////////////////////////////////////////////////////////
//  File:        DcvApiMeter.cpp
//
//  Contains implementation for LTXC::DCVAPI::DcvMeter
//  a 3rd party wrapper class for DcvMeter internal class.
//  (see /vobs/diags/include/DcvMeter.h )
////////////////////////////////////////////////////////////////////////////////

#include "dev/DcvApiMeter.h"
#include <stdexcept>
#include "libdiags/x_DcvMeter/x_DcvMeter.h"
#include "libdiags/phx_DcvMeter/phx_DcvMeter.h"
#include "system/diag/SYSTEMDiag.h"

namespace LTXC
{
namespace DCVAPI
{
static ::DcvMeter::Measure_Range dcvMeasureRange[] =
{
	::DcvMeter::DCVM_NULL_RANGE,
	::DcvMeter::DCVM_100_MILLI_V,
	::DcvMeter::DCVM_1_V,
	::DcvMeter::DCVM_10_V,
	::DcvMeter::DCVM_100_V,
	::DcvMeter::DCVM_1000_V,
	::DcvMeter::DCVM_10_OHM,
	::DcvMeter::DCVM_100_OHM,
	::DcvMeter::DCVM_1K_OHM,
	::DcvMeter::DCVM_10K_OHM,
	::DcvMeter::DCVM_100K_OHM,
	::DcvMeter::DCVM_1M_OHM,
	::DcvMeter::DCVM_10M_OHM,
	::DcvMeter::DCVM_100M_OHM,
	::DcvMeter::DCVM_1G_OHM,
	::DcvMeter::DCVM_100_NANO_I,
	::DcvMeter::DCVM_1_MICRO_I,
	::DcvMeter::DCVM_10_MICRO_I,
	::DcvMeter::DCVM_100_MICRO_I,
	::DcvMeter::DCVM_1_MILLI_I,
	::DcvMeter::DCVM_10_MILLI_I,
	::DcvMeter::DCVM_100_MILLI_I,
	::DcvMeter::DCVM_1_I,
	::DcvMeter::DCVM_10_I,
	::DcvMeter::DCVM_3_I,
	::DcvMeter::DCVM_1000_HZ,
	::DcvMeter::DCVM_10K_HZ,
	::DcvMeter::DCVM_100K_HZ,
	::DcvMeter::DCVM_1M_HZ
};

static ::DcvMeter::Measure_Type dcvMeasureType[] =
{
	::DcvMeter::DCVM_NULL_MEASURE,
	::DcvMeter::DCVM_VOLTS_DC,
	::DcvMeter::DCVM_VOLTS_AC,
	::DcvMeter::DCVM_CURRENT_DC,
	::DcvMeter::DCVM_CURRENT_AC,
	::DcvMeter::DCVM_RESISTANCE,
	::DcvMeter::DCVM_FREQUENCY,
	::DcvMeter::DCVM_DIODE,
	::DcvMeter::DCVM_FOUR_RES
};

static ::DcvMeter::Measure_Rate dcvMeasureRate[] =
{
	::DcvMeter::DCVM_NULL_RATE,
	::DcvMeter::DCVM_SLOW_RATE,
	::DcvMeter::DCVM_MEDIUM_RATE,
	::DcvMeter::DCVM_FAST_RATE
};

DcvMeter::DcvMeter()
{
	UTL::StringS ThType = UTL::UTL_SYSTEMDIAG::GetTestHeadType();

	if (ThType == "DMDx" || ThType == "DxV" || ThType == "DMD")
	{
		m_pImpl = new phx_DcvMeter();
	}
	else // Assume it is one of the X-Series types
		// "CX", "RX", "EX", "DX", "MX", "MX20C", or "LX"
	{
		m_pImpl = new x_DcvMeter();
	}

	if(m_pImpl == NULL)
	{
		// UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Device is not found.", UTL::NO_SITES, UTL::StringS(""), __FILE__, __LINE__);
		throw std::runtime_error("Device is not found.");
	}
}


// static_cast construction doesn't compile with "::DcvMeter*" directly.
typedef ::DcvMeter* PtrToInternalMeter;

DcvMeter::~DcvMeter()
{
//	delete static_cast<::DcvMeter*>(m_pImpl); << Does not compile
	delete static_cast<PtrToInternalMeter>(m_pImpl);
}

bool DcvMeter::set_meter_config(Measure_Type measure_type, Measure_Range range, Measure_Rate measure_rate, double resolution)
{
	//3PTODO: Check measure_type, range and measure_rate be in proper enumeration range

	return static_cast<PtrToInternalMeter>(m_pImpl)->set_meter_config( dcvMeasureType[measure_type],
																	   dcvMeasureRange[range],
																	   dcvMeasureRate[measure_rate],
																	   resolution);
}

bool DcvMeter::meter_reset(void)
{
	return static_cast<PtrToInternalMeter>(m_pImpl)->meter_reset();
}

bool DcvMeter::set_remote(void)
{
	return static_cast<PtrToInternalMeter>(m_pImpl)->set_remote();
}

bool DcvMeter::rear_terminals_connected(void)
{
	return static_cast<PtrToInternalMeter>(m_pImpl)->rear_terminals_connected();
}

bool DcvMeter::SetInputResistance(double resistance)
{
	return static_cast<PtrToInternalMeter>(m_pImpl)->SetInputResistance(resistance);
}
int  DcvMeter::DVMPresent(int slot, bool DVMrequired, int sim_value)
{
	return static_cast<PtrToInternalMeter>(m_pImpl)->DVMPresent(slot, DVMrequired, sim_value);
}

bool DcvMeter::make_meter_measurement(double &value, double sim_value)
{
	return static_cast<PtrToInternalMeter>(m_pImpl)->make_meter_measurement(value, sim_value);
}

bool DcvMeter::ConnectDVMCurrent(int slot)
{
	return static_cast<PtrToInternalMeter>(m_pImpl)->ConnectDVMCurrent(slot);
}

bool DcvMeter::ConnectDVMVoltage(int slot)
{
	return static_cast<PtrToInternalMeter>(m_pImpl)->ConnectDVMVoltage(slot);
}

bool DcvMeter::ConnectDVMVoltage(int slot, bool viaRelay)
{
	return static_cast<PtrToInternalMeter>(m_pImpl)->ConnectDVMVoltage(slot, viaRelay);
}

bool DcvMeter::ConnectDVMResistance(int slot, bool fourWire)
{
	return static_cast<PtrToInternalMeter>(m_pImpl)->ConnectDVMResistance(slot, fourWire);
}

bool DcvMeter::DisconnectDVM(int slot)
{
	return static_cast<PtrToInternalMeter>(m_pImpl)->DisconnectDVM(slot);
}

} // end of namespace DCVAPI
} // end of namespace LTXC

