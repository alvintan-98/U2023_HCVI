/*************************************************************************\
* (c) Copyright 2010-2013 Ltx-Credence Inc, unpublished work.
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of Ltx-Credence.  All use, disclosure, and/or
*   reproduction is prohibited unless authorized in writing by an officer
*   of Ltx-Credence.  All Rights Reserved.
\*************************************************************************/
#include "SSBAModule.h" // 1st include to assure can compile standalone.
#include "config/infrastructures/InfrastrucSupport/caldata/No_calCalData.h"

using namespace LTXC;
using Xseries::SsbaModule;

namespace {
    // Loadboard-control registers for the SSBA (slot 1)
    enum {
        SSBA_BD_CSR      = 0x08,   // Register. aka SBA_CONTROL_STATUS
        POWER_FAULT      = 0x0200, // bits inside the register
        DUT_SITE_OFF     = 0x0100,
        DUTPOWER_ENABLE  = 0x0080
    };
}

//-----------------------------------------------------------------------------
SsbaModule::SsbaModule(const Core::InstrumentInfo &iInfo, Core::RegisterBus &big)
	: InstrumentModule(iInfo, "SSBA"), _myBus(big)
{
}

//-----------------------------------------------------------------------------
SsbaModule::~SsbaModule()
{
}

//-----------------------------------------------------------------------------
void SsbaModule::addTestRegisters(Core::TestSupport::RegisterSet &rset) const
{
}

//-----------------------------------------------------------------------
void SsbaModule::addTestHydrants(Core::TestSupport::HydrantSet &hset) const
{
}

//--------------------------------------------------------------------------
// Finalize the config (occurs 1 time object instance).
// Also sets the FPGA revisions for all FPGAs and CPLDs
void SsbaModule::configFinalize(Core::HWContext &hwc, Core::InstrumentConfig::ConfigMode cmode)
{
	if (_state != Configured) return; // Do not redo other than first time.

    _state = isAlive(hwc) ? IsAlive : ConfigError;
}

//-----------------------------------------------------------------------
// Initalize the SSBA (may occur multiple times after power-on).
void SsbaModule::selfInit(Core::HWContext &hwc)
{
	selfReset(hwc);
	if (_state >= Configured) {
		// Make sure the cal data object has been instantiated before cal expired checking occurs.
		try { // catch the exception in case of bad calData reference and output the error message
			No_calCalData &caldata(No_calCalData::reference(getInstrInfo(), Core::InstrCal::READONLY_CAL));
			// No hardware cal to load.
		}
		catch (Cosmos::BaseException &exc) {
			std::cout<<std::endl
				<<"**** Warning: Failed to reference calData."<<std::endl
				<<" Instrument="<<getInstrInfo().getName()
				<<" Slot="<<getInstrInfo().getSlotId()
				<<", error:"<<exc.getErrorData().getDetail()
				<<std::endl;
		}
		Cosmos::BaseException::clearException();
	}
}

//-----------------------------------------------------------------------
// Reset from any condition.
void SsbaModule::selfReset(Core::HWContext &hwc)
{
	Core::Register &reg(hwc.getRegister());
	reg.setRegisterBus(_myBus);
	int regVal(reg.read(SSBA_BD_CSR));
	regVal &= ~(DUT_SITE_OFF|POWER_FAULT);
	regVal |= DUTPOWER_ENABLE;
	reg.write(SSBA_BD_CSR, regVal);
	hwc.usDelay() |= reg.getTag(2000).get(); // post a 2ms wait after Init
}

//-----------------------------------------------------------------------
bool SsbaModule::checkAndClearStatus(Core::TesterBus::ErrorStatus&)
{
	return false;
}

//-----------------------------------------------------------------------
