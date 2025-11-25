/*************************************************************************\
* (c) Copyright 2012-2013 Ltx-Credence Inc, unpublished work.
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of Ltx-Credence.  All use, disclosure, and/or
*   reproduction is prohibited unless authorized in writing by an officer
*   of Ltx-Credence.  All Rights Reserved.
\*************************************************************************/
#include "FXHSBoard.h" // 1st include to assure can compile standalone.
#include "instrument_generic/generic/IdEeprom.h"
#include "xseries_initMgr/UTLXInit.h"
#include "FXHSRegs.h"
#include "config/xseries_initMgr/FXBoardCalData.h"
 

using namespace LTXC;
using Xseries::FXHSBoard;

//-----------------------------------------------------------------------------
FXHSBoard::FXHSBoard(const Core::InstrumentInfo &iInfo, Core::RegisterBus &rBus,Core::RegisterBus &hBus, Core::IdEeprom *id) :
	InstrumentModule(iInfo, "FXHS"),
	_BI_Fpga(iInfo, getName()+"_BI"),
	_REG_Fpga(iInfo, getName()+"_REG"),
	_bigBus(rBus), _hugeBus(hBus), _brdId(!id?iInfo.getId():id->getId()), _idEp(id)
{
	registerFpga(_BI_Fpga);
	registerFpga(_REG_Fpga);
	_BI_Fpga.setLoadDelay(200000);
}

//-----------------------------------------------------------------------------
FXHSBoard::~FXHSBoard()
{
}

//-----------------------------------------------------------------------------
namespace {
	// TODO fill in
}

//-----------------------------------------------------------------------------
void FXHSBoard::constructJtagChain(Core::JTagPort &chain)
{
	// Xseries backplanes do not have JTag chains.
	// This file is also  used in the DiamondX config driver, and this function is used only in DiamondX 
	// TODO fill in if this instrument exists on DiamondX 
}

//-----------------------------------------------------------------------
void FXHSBoard::addTestRegisters(Core::TestSupport::RegisterSet &rset) const
{
	using namespace Core::TestSupport;
	ModuleRegRsrcIter *mItr(new ModuleRegRsrcIter(getInstrTypeInfo(),ModuleRegRsrcIter::ByModule,getName()));
	using namespace LTXC::XSeries_FXHS::BIG::FXHS;
	rset.insert(RegisterObj(getInstrTypeInfo(), "BI", 0x0000ffff, RegisterObj::DiagOnly, 
							_bigBus.getRegisterTable().getReg(BI_TEST), 
							&_bigBus.getRegisterTable().getReg(REGCAP_TEST), mItr));
	rset.insert(RegisterObj(getInstrTypeInfo(), "BI", 0x0000ffff, RegisterObj::BasicTest, 
							_bigBus.getRegisterTable().getReg(REGCAP_TEST),
							&_bigBus.getRegisterTable().getReg(BI_TEST), mItr));
}

//-----------------------------------------------------------------------
void FXHSBoard::addTestHydrants(Core::TestSupport::HydrantSet &/*hset*/) const
{
	//SPR144722 Fx digital not support this test
}

//-----------------------------------------------------------------------
// Confirms communication to all FPGAs and CPLDs which are dynamically loaded during system startup.
// TODO: read/write tests should be implemented if/when dynamic loading is used
bool FXHSBoard::isAlive(Core::HWContext &hwc, std::ostream *str) const
{
	bool alive(true);

	alive |= hwc.isSimMode();
	if (str) *str << getStateString(alive);
	return alive;
}

//--------------------------------------------------------------------------
// Finalize the config (occurs 1 time object instance).
// Also sets the FPGA revisions for all FPGAs and CPLDs
void FXHSBoard::configFinalize(Core::HWContext &hwc, Core::InstrumentConfig::ConfigMode cmode)
{
	if (_state != Configured) return; // Do not redo other than first time.

	if (isAlive(hwc)) {
	        Core::Register &reg(hwc.getRegister());
		using namespace LTXC::XSeries_FXHS::BIG::FXHS;
	        reg.setRegisterBus(_bigBus);
		unsigned int designRev = reg.read(BI_FPGA_REV) & 0xFF;
		setFpgaDesignRev(_BI_Fpga, designRev, designRev);
		designRev = reg.read(REGCAP_FPGA_REV) & 0xFF;
		setFpgaDesignRev(_REG_Fpga, designRev, designRev);
		_state = IsAlive; // Set the FPGA Design rev to allow for SW revision checking.
	}
	else if (_state != NeedsFpga) // Let NeedsFpga state remain if already set.
		_state = ConfigError;
}

// Instantiate and initialize legacy drivers (occurs 1 time object instance).
void FXHSBoard::instantiateDrivers(Core::InstrumentTypeInfo&)
{
	UTL_XInit();
}

//-----------------------------------------------------------------------
// Initalize the FXHS (may occur multiple times after power-on).
void FXHSBoard::selfInit(Core::HWContext &hwc)
{
	selfReset(hwc);
	if (_state >= Configured) {
		// Make sure the cal data object gets constructed before cal expired
		// checking occurs.
		try { // catch the exception in case of bad calData reference and output the error message
			FXBoardCalData &caldata(FXBoardCalData::reference(getInstrInfo(), Core::InstrCal::READONLY_CAL));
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
void FXHSBoard::selfReset(Core::HWContext &hwc)
{
}

//-----------------------------------------------------------------------
bool FXHSBoard::checkAndClearStatus(Core::TesterBus::ErrorStatus&)
{
	return false;
}

//-----------------------------------------------------------------------
void FXHSBoard::proValidateState(Core::HWContext &hwc, Core::InstrumentConfig::SystemState sstate)
{
}

//-----------------------------------------------------------------------
void FXHSBoard::proStoreStateValues(Core::HWContext &hwc, Core::InstrumentConfig::SystemState sstate)
{
}

//-----------------------------------------------------------------------------
