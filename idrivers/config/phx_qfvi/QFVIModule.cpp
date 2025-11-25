/****************************************************************************\
* (c) Copyright 2012-2013, LTX-Credence Corporation                          *
*   This computer program includes Confidential, Proprietary Information and *
*   is a trade secret of LTX-Credence. Unless otherwise agreed to in writing *
*   by LTX-Credence, you have no license to use or exploit this program, and *
*   all use, disclosure, and/or reproduction is prohibited unless authorized *
*   in writing by an officer of LTX-Credence. All Rights Reserved.           *
\****************************************************************************/
#include "QFVIModule.h" // 1st include to assure can compile standalone.
#include "core/instrument_generic/generic/InstrumentBusSM.h"
#include "config/infrastructures/PhxInfrastruc/databus/CpiRegisterBus.h"
#include "instrument_generic/jtag/JTagMaster.h"

#include "registers/QFVI.h"

using namespace LTXC;
using Phoenix::QFVIModule;

//-----------------------------------------------------------------------------
QFVIModule::QFVIModule(const Core::InstrumentInfo &iInfo, Core::RegisterBus &rBus)
	: Xseries::QFVIBoard(iInfo, rBus)
	, _cpld5(iInfo, "CPLD5", "CH_CPLD"), _cpld6(iInfo, "CPLD6", "CH_CPLD")
	, _cpld7(iInfo, "CPLD7", "CH_CPLD"), _cpld8(iInfo, "CPLD8", "CH_CPLD")
{
	registerFpga(_cpld5);
	registerFpga(_cpld6);
	registerFpga(_cpld7);
	registerFpga(_cpld8);
}

QFVIModule::~QFVIModule()
{
}

void QFVIModule::constructJtagChain(Core::JTagPort &chain)
{
    const Core::JTagDevice::DevControl &dCtl(Core::JTagDevice::getControl("MAX2"));
	_cpld3.setJTagDevice(*new Core::JTagDevice(chain, _cpld3.getName(), 1, dCtl));
	_cpld7.setJTagDevice(*new Core::JTagDevice(chain, _cpld7.getName(), 2, dCtl));
	_cpld4.setJTagDevice(*new Core::JTagDevice(chain, _cpld4.getName(), 3, dCtl));
	_cpld8.setJTagDevice(*new Core::JTagDevice(chain, _cpld8.getName(), 4, dCtl));
	_cpld2.setJTagDevice(*new Core::JTagDevice(chain, _cpld2.getName(), 5, dCtl));
	_cpld6.setJTagDevice(*new Core::JTagDevice(chain, _cpld6.getName(), 6, dCtl));
	_cpld5.setJTagDevice(*new Core::JTagDevice(chain, _cpld5.getName(), 7, dCtl));
	_cpld1.setJTagDevice(*new Core::JTagDevice(chain, _cpld1.getName(), 8, dCtl));
    chain.master().setPortIndependentMaxSpeed(chain, 5); // Limit chain to 5MHz without impacting full instrument.
}

//--------------------------------------------------------------------------
// Finalize the config (occurs 1 time object instance).
void QFVIModule::configFinalize(Core::HWContext &hwc, Core::InstrumentConfig::ConfigMode cmode)
{
	if (_state != Configured) return; // Do not redo other than first time.

	Xseries::QFVIBoard::configFinalize(hwc, cmode);

	if (isAlive(hwc))
	{
		using namespace PHX_QFVI::BIG::QFVI;
	    _state = IsAlive; // Set the FPGA Design rev to allow for SW revision checking.
	    Core::Register &reg(hwc.getRegister());
		{
            reg.read(QFVI_REV_5); // Dummy pipeline read.
			unsigned int designRev = (reg.read(QFVI_REV_5)) & 0xFF;
			setFpgaDesignRev(_cpld5, designRev, designRev);
		}
		{
            reg.read(QFVI_REV_6); // Dummy pipeline read.
			unsigned int designRev = (reg.read(QFVI_REV_6)) & 0xFF;
			setFpgaDesignRev(_cpld6, designRev, designRev);
		}
		{
            reg.read(QFVI_REV_7); // Dummy pipeline read.
			unsigned int designRev = (reg.read(QFVI_REV_7)) & 0xFF;
			setFpgaDesignRev(_cpld7, designRev, designRev);
		}
		{
            reg.read(QFVI_REV_8); // Dummy pipeline read.
			unsigned int designRev = (reg.read(QFVI_REV_8)) & 0xFF;
			setFpgaDesignRev(_cpld8, designRev, designRev);
		}
	}
	else if (_state != NeedsFpga) // Let NeedsFpga state remain if already set.
		_state = ConfigError;
}
