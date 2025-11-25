/*************************************************************************\
* (c) Copyright 2010-2013 Ltx-Credence Inc, unpublished work.
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of Ltx-Credence.  All use, disclosure, and/or
*   reproduction is prohibited unless authorized in writing by an officer
*   of Ltx-Credence.  All Rights Reserved.
\*************************************************************************/
#include "HVBoard.h" // 1st include to assure can compile standalone.
#include "instrument_generic/generic/IdEeprom.h"
#include "xseries_initMgr/UTLXInit.h"
#include "FXHVRegs.h"
#include "config/xseries_initMgr/FXBoardCalData.h"

using namespace LTXC;
using Xseries::HVBoard;

//-----------------------------------------------------------------------------
HVBoard::HVBoard(const Core::InstrumentInfo &iInfo, Core::RegisterBus &rBus, Core::IdEeprom *id) :
	InstrumentModule(iInfo, "FXHV"),
	_BI_Fpga(iInfo, getName()+"_BI"),
	_REG_Fpga(iInfo, getName()+"_REG"),
	_myBus(rBus), _brdId(!id?iInfo.getId():id->getId()), _idEp(id)
{
	registerFpga(_BI_Fpga);
	registerFpga(_REG_Fpga);
	_BI_Fpga.setLoadDelay(200000);
}

//-----------------------------------------------------------------------------
HVBoard::~HVBoard()
{
}

//-----------------------------------------------------------------------------
namespace {
	// TODO fill in
}

//-----------------------------------------------------------------------------
void HVBoard::constructJtagChain(Core::JTagPort &chain)
{
	// Xseries backplanes do not have JTag chains.
	// This file is also  used in the DiamondX config driver, and this function is used only in DiamondX 
	// TODO fill in if this instrument exists on DiamondX 
}

//-----------------------------------------------------------------------
void HVBoard::addTestRegisters(Core::TestSupport::RegisterSet &rset) const
{
	using namespace Core::TestSupport;
	ModuleRegRsrcIter *mItr(new ModuleRegRsrcIter(getInstrTypeInfo(),ModuleRegRsrcIter::ByModule,getName()));
	using namespace LTXC::XSeries_FXHV::BIG::FXHV;
	rset.insert(RegisterObj(getInstrTypeInfo(), "BI", 0x0000ffff, RegisterObj::DiagOnly, 
							_myBus.getRegisterTable().getReg(BI_TEST), 
							&_myBus.getRegisterTable().getReg(REGCAP_TEST), mItr));
	rset.insert(RegisterObj(getInstrTypeInfo(), "BI", 0x0000ffff, RegisterObj::BasicTest, 
							_myBus.getRegisterTable().getReg(REGCAP_TEST),
							&_myBus.getRegisterTable().getReg(BI_TEST), mItr));
}

//-----------------------------------------------------------------------
void HVBoard::addTestHydrants(Core::TestSupport::HydrantSet &hset) const
{
}

//-----------------------------------------------------------------------
// Confirms communication to all FPGAs and CPLDs which are dynamically loaded during system startup.
// TODO: read/write tests should be implemented if/when dynamic loading is used
bool HVBoard::isAlive(Core::HWContext &hwc, std::ostream *str) const
{
	bool alive(false);
	if (_state >= Configured) {
		Core::Register &reg(hwc.getRegister());
		using namespace LTXC::XSeries_FXHV::BIG::FXHV;
		reg.setRegisterBus(_myBus);
		reg.write(BI_TEST, 0x1936); // Overwrite with debug value
		unsigned int hwr1 = reg.read(BI_FPGA_REV); // Read revision register
		unsigned int dbg1 = reg.read(BI_TEST) & 0xFFFF; // Read debug value
		reg.write(BI_TEST, 0xa2cf);
		unsigned int hwr2 = reg.read(BI_FPGA_REV); // Read registers again
		unsigned int dbg2 = reg.read(BI_TEST) & 0xFFFF;
		alive = ((hwr1 == hwr2) && 
				(dbg1 == 0x1936) &&
				(dbg2 == 0xa2cf)); // Make sure everything matches
		alive |=  hwc.isSimMode();
		if (!alive && (str != 0))
			*str<<std::hex<<"("<<hwr1<<","<<hwr2<<","<<dbg1<<","<<dbg2<<") "<<std::dec;
	}
	if (str) *str << getStateString(alive);
	return alive;
}

//--------------------------------------------------------------------------
// Finalize the config (occurs 1 time object instance).
// Also sets the FPGA revisions for all FPGAs and CPLDs
void HVBoard::configFinalize(Core::HWContext &hwc, Core::InstrumentConfig::ConfigMode cmode)
{
	if (_state != Configured) return; // Do not redo other than first time.

	if (isAlive(hwc)) {
	        Core::Register &reg(hwc.getRegister());
		using namespace LTXC::XSeries_FXHV::BIG::FXHV;
	        reg.setRegisterBus(_myBus);
		unsigned int designRev = reg.read(BI_FPGA_REV);
		setFpgaDesignRev(_BI_Fpga, designRev, designRev); // Set the FPGA Design rev to allow for SW revision checking.    	
		designRev = reg.read(REGCAP_FPGA_REV);
		setFpgaDesignRev(_REG_Fpga, designRev, designRev); // Set the FPGA Design rev to allow for SW revision checking.    	
		_state = IsAlive; // Set the FPGA Design rev to allow for SW revision checking.
	}
	else if (_state != NeedsFpga) // Let NeedsFpga state remain if already set.
		_state = ConfigError;
}

// Instantiate and initialize legacy drivers (occurs 1 time object instance).
void HVBoard::instantiateDrivers(Core::InstrumentTypeInfo&)
{
	UTL_XInit();
}

//-----------------------------------------------------------------------
// Initalize the HV (may occur multiple times after power-on).
void HVBoard::selfInit(Core::HWContext &hwc)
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
void HVBoard::selfReset(Core::HWContext &hwc)
{
}

//-----------------------------------------------------------------------
bool HVBoard::checkAndClearStatus(Core::TesterBus::ErrorStatus&)
{
	return false;
}

//-----------------------------------------------------------------------
void HVBoard::proValidateState(Core::HWContext &hwc, Core::InstrumentConfig::SystemState sstate)
{
}

//-----------------------------------------------------------------------
void HVBoard::proStoreStateValues(Core::HWContext &hwc, Core::InstrumentConfig::SystemState sstate)
{
}

//-----------------------------------------------------------------------------
