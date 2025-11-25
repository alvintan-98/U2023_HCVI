/*************************************************************************\
* (c) Copyright 2010-2013 Ltx-Credence Inc, unpublished work.
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of Ltx-Credence.  All use, disclosure, and/or
*   reproduction is prohibited unless authorized in writing by an officer
*   of Ltx-Credence.  All Rights Reserved.
\*************************************************************************/
#include "SSBABoard.h" // 1st include to assure can compile standalone.
#include "config/infrastructures/InfrastrucSupport/caldata/No_calCalData.h"

using namespace LTXC;
using Xseries::SSBABoard;

//-----------------------------------------------------------------------------
// The SSBA is initially contructed with the I2C and backplane busses set to the NULL bus,
// they are filled in after the backplane is known to be constructed.
SSBABoard::SSBABoard(const Core::InstrumentInfo &iInfo, Core::RegisterBus &bigBus)
	: InstrumentModule(iInfo, "SSBA")
	// TODO fill in
	, _BI_Fpga(iInfo, getName()+"_BI")
	//, _IC_Fpga(iInfo, getName()+"_IC")
	, _bigBus(bigBus)
{
	// TODO fill in
	registerFpga(_BI_Fpga);
	//registerFpga(_IC_Fpga);
}

//-----------------------------------------------------------------------------
SSBABoard::~SSBABoard()
{
}

//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
void SSBABoard::constructJtagChains(Core::JTagPort &chain1, Core::JTagPort &chain2)
{
	// Xseries backplanes do not have JTag chains.
	// This file is also  used in the DiamondX config driver, and this function is used only in DiamondX 
	// TODO fill in if this instrument exists on DiamondX 
}

//-----------------------------------------------------------------------
void SSBABoard::addTestRegisters(Core::TestSupport::RegisterSet &rset) const
{
}

//-----------------------------------------------------------------------
void SSBABoard::addTestHydrants(Core::TestSupport::HydrantSet &hset) const
{
}

//-----------------------------------------------------------------------
// Confirms communication to all FPGAs and CPLDs which are dynamically loaded during system startup.
// TODO: read/write tests should be implemented if/when dynamic loading is used
bool SSBABoard::isAlive(Core::HWContext &hwc, std::ostream *str) const
{
	bool alive(true);

	alive |= hwc.isSimMode();
	if (str) *str << getStateString(alive);
	return alive;
}

// Instantiate and initialize legacy drivers (occurs 1 time object instance).
void SSBABoard::instantiateDrivers(Core::InstrumentTypeInfo&)
{
	//	UTL_XInit();
}

//--------------------------------------------------------------------------
// Finalize the config (occurs 1 time object instance).
// Also sets the FPGA revisions for all FPGAs and CPLDs
void SSBABoard::configFinalize(Core::HWContext &hwc, Core::InstrumentConfig::ConfigMode cmode)
{
	if (_state != Configured) return; // Do not redo other than first time.
	const int FPGA_REV = 0x1;

	if (isAlive(hwc)) {
		Core::Register &reg(hwc.getRegister());
	    reg.setRegisterBus(_bigBus);
		unsigned int designRev = (reg.read(FPGA_REV) >> 8) & 0xFF;
		setFpgaDesignRev(_BI_Fpga, designRev, designRev);
		_state = IsAlive; // Set the FPGA Design rev to allow for SW revision checking.
	}
	else {
		_state = ConfigError;
	}
}

//-----------------------------------------------------------------------
// Initalize the SSBA (may occur multiple times after power-on).
void SSBABoard::selfInit(Core::HWContext &hwc)
{
	selfReset(hwc);
	if (_state >= Configured) {
		// Make sure the cal data object has been instantiated before cal expired
		// checking occurs.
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
void SSBABoard::selfReset(Core::HWContext &hwc)
{
	Core::Register &reg(hwc.getRegister());
	reg.setRegisterBus(_bigBus);
	int regVal(reg.read(SSBA_BD_CSR));
	regVal &= ~(DUT_SITE_OFF|POWER_FAULT);
	regVal |= DUTPOWER_ENABLE;
	reg.write(SSBA_BD_CSR, regVal);
	hwc.usDelay() |= reg.getTag(2000).get(); // post a 2ms wait after Init
}

//-----------------------------------------------------------------------
bool SSBABoard::checkAndClearStatus(Core::TesterBus::ErrorStatus&)
{
	return false;
}

//-----------------------------------------------------------------------
void SSBABoard::proValidateState(Core::HWContext &hwc, Core::InstrumentConfig::SystemState sstate)
{
}

//-----------------------------------------------------------------------
void SSBABoard::proStoreStateValues(Core::HWContext &hwc, Core::InstrumentConfig::SystemState sstate)
{
}

