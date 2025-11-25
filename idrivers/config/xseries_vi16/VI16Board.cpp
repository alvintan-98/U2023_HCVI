/*************************************************************************\
* (c) Copyright 2010-2013 Ltx-Credence Inc, unpublished work.
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of Ltx-Credence.  All use, disclosure, and/or
*   reproduction is prohibited unless authorized in writing by an officer
*   of Ltx-Credence.  All Rights Reserved.
\*************************************************************************/
#include "VI16Board.h" // 1st include to assure can compile standalone.
#include "xseries_initMgr/UTLXInit.h"
#include "VI16Regs.h"
#include "config/xseries_initMgr/XseriesBoardCalData.h"

using namespace LTXC;
using Xseries::VI16Board;

//-----------------------------------------------------------------------------
VI16Board::VI16Board(const Core::InstrumentInfo &iInfo, Core::RegisterBus &rBus) :
	InstrumentModule(iInfo, "VI16"),
	_BI_Fpga(iInfo, getName()+"_BI"),
	_myBus(rBus), _isVi16b(false)
{
	registerFpga(_BI_Fpga);
	_BI_Fpga.setLoadDelay(200000);
	_isVi16b = getId().partNum().find("230") == std::string::npos;
}

//-----------------------------------------------------------------------------
VI16Board::~VI16Board()
{
}

//-----------------------------------------------------------------------------
namespace {
	// TODO fill in
}

//-----------------------------------------------------------------------------
void VI16Board::constructJtagChain(Core::JTagPort &chain)
{
	// Xseries backplanes do not have JTag chains.
	// This file is also  used in the DiamondX config driver, and this function is used only in DiamondX 
	// TODO fill in if this instrument exists on DiamondX 
}

//-----------------------------------------------------------------------
void VI16Board::addTestRegisters(Core::TestSupport::RegisterSet &rset) const
{
	using namespace Core::TestSupport;
	ModuleRegRsrcIter *mItr(new ModuleRegRsrcIter(getInstrTypeInfo(),ModuleRegRsrcIter::ByModule,getName()));
	using namespace LTXC::XSeries_VI16::BIG::VI16;
	rset.insert(RegisterObj(getInstrTypeInfo(), "BI", 0x0000ffff, RegisterObj::DiagOnly, 
							_myBus.getRegisterTable().getReg(AVERAGE_DELAY), 
							&_myBus.getRegisterTable().getReg(AVERAGE_NUMBER), mItr));
	rset.insert(RegisterObj(getInstrTypeInfo(), "BI", 0x0000ffff, RegisterObj::BasicTest, 
							_myBus.getRegisterTable().getReg(AVERAGE_NUMBER),
							&_myBus.getRegisterTable().getReg(AVERAGE_DELAY), mItr));
}

//-----------------------------------------------------------------------
void VI16Board::addTestHydrants(Core::TestSupport::HydrantSet &hset) const
{
}

//-----------------------------------------------------------------------
// Confirms communication to all FPGAs and CPLDs which are dynamically loaded during system startup.
// TODO: read/write tests should be implemented if/when dynamic loading is used
bool VI16Board::isAlive(Core::HWContext &hwc, std::ostream *str) const
{
	bool alive(true);

	alive |= hwc.isSimMode();
	if (str) *str << getStateString(alive);
	return alive;
}

//--------------------------------------------------------------------------
// Finalize the config (occurs 1 time object instance).
// Also sets the FPGA revisions for all FPGAs and CPLDs
void VI16Board::configFinalize(Core::HWContext &hwc, Core::InstrumentConfig::ConfigMode cmode)
{
	if (_state != Configured) return; // Do not redo other than first time.

	if (isAlive(hwc)) {
	        Core::Register &reg(hwc.getRegister());
		using namespace LTXC::XSeries_VI16::BIG::VI16;
	        reg.setRegisterBus(_myBus);
		unsigned int designRev = (reg.read(INVENTORY_EEPROM) >> 8) & 0xFF;
		setFpgaDesignRev(_BI_Fpga, designRev, designRev);
		_state = IsAlive; // Set the FPGA Design rev to allow for SW revision checking.
	}
	else if (_state != NeedsFpga) // Let NeedsFpga state remain if already set.
		_state = ConfigError;
}

// Instantiate and initialize legacy drivers (occurs 1 time object instance).
void VI16Board::instantiateDrivers(Core::InstrumentTypeInfo&)
{
	UTL_XInit();
}

//-----------------------------------------------------------------------
// Initalize the VI16 (may occur multiple times after power-on).
void VI16Board::selfInit(Core::HWContext &hwc)
{
	selfReset(hwc);
	if (_state >= Configured) {
		// Make sure the cal data object gets constructed before cal expired
		// checking occurs.
		std::string boardName = "vi16";
		if (_isVi16b)
			boardName = "vi16b";
		try { // catch the exception in case of bad calData reference and output the error message
			XseriesBoardCalData &caldata(XseriesBoardCalData::reference(getInstrInfo(), boardName, Core::InstrCal::READONLY_CAL));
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
void VI16Board::selfReset(Core::HWContext &hwc)
{
}

//-----------------------------------------------------------------------
bool VI16Board::checkAndClearStatus(Core::TesterBus::ErrorStatus&)
{
	return false;
}

//-----------------------------------------------------------------------
void VI16Board::proValidateState(Core::HWContext &hwc, Core::InstrumentConfig::SystemState sstate)
{
}

//-----------------------------------------------------------------------
void VI16Board::proStoreStateValues(Core::HWContext &hwc, Core::InstrumentConfig::SystemState sstate)
{
}

//-----------------------------------------------------------------------------
