/*************************************************************************\
* (c) Copyright 2010-2013 Ltx-Credence Inc, unpublished work.
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of Ltx-Credence.  All use, disclosure, and/or
*   reproduction is prohibited unless authorized in writing by an officer
*   of Ltx-Credence.  All Rights Reserved.
\*************************************************************************/
#include "OVIBoard.h" // 1st include to assure can compile standalone.
#include "OVIRegs.h"
#include "config/xseries_initMgr/XseriesBoardCalData.h"

using namespace LTXC;
using Xseries::OVIBoard;

//-----------------------------------------------------------------------------
OVIBoard::OVIBoard(const Core::InstrumentInfo &iInfo, Core::RegisterBus &rBus)
	: InstrumentModule(iInfo, "OCTAL_VI")
	// TODO fill in
	, _BI_Fpga(iInfo, getName()+"_BI")
	//, _IC_Fpga(iInfo, getName()+"_IC")
	, _myBus(rBus)
{
	// TODO fill in
	registerFpga(_BI_Fpga);
	//registerFpga(_IC_Fpga);
}

//-----------------------------------------------------------------------------
OVIBoard::~OVIBoard()
{
}

//-----------------------------------------------------------------------------
namespace {
	// TODO fill in
}

//-----------------------------------------------------------------------------
void OVIBoard::constructJtagChains(Core::JTagPort &chain1, Core::JTagPort &chain2)
{
	// Xseries backplanes do not have JTag chains.
	// This file is also  used in the DiamondX config driver, and this function is used only in DiamondX 
	// TODO fill in if this instrument exists on DiamondX 
}

//-----------------------------------------------------------------------
void OVIBoard::addTestRegisters(Core::TestSupport::RegisterSet &rset) const
{
	using namespace Core::TestSupport;
	ModuleRegRsrcIter *mItr(new ModuleRegRsrcIter(getInstrTypeInfo(),ModuleRegRsrcIter::ByModule,getName()));
	using namespace LTXC::XSeries_OVI::BIG::OVI;
	rset.insert(RegisterObj(getInstrTypeInfo(), "BI", 0x0000ffff, RegisterObj::DiagOnly, 
							_myBus.getRegisterTable().getReg(AVERAGE_DELAY), 
							&_myBus.getRegisterTable().getReg(AVERAGE_NUMBER), mItr));
	rset.insert(RegisterObj(getInstrTypeInfo(), "BI", 0x0000ffff, RegisterObj::BasicTest, 
							_myBus.getRegisterTable().getReg(AVERAGE_NUMBER),
							&_myBus.getRegisterTable().getReg(AVERAGE_DELAY), mItr));
}

//-----------------------------------------------------------------------
void OVIBoard::addTestHydrants(Core::TestSupport::HydrantSet &hset) const
{
}

//-----------------------------------------------------------------------
// Confirms communication to all FPGAs and CPLDs which are dynamically loaded during system startup.
// TODO: read/write tests should be implemented if/when dynamic loading is used
bool OVIBoard::isAlive(Core::HWContext &hwc, std::ostream *str) const
{
	bool alive(true);

	alive |= hwc.isSimMode();
	if (str) *str << getStateString(alive);
	return alive;
}

//--------------------------------------------------------------------------
// Finalize the config (occurs 1 time object instance).
// Also sets the FPGA revisions for all FPGAs and CPLDs
void OVIBoard::configFinalize(Core::HWContext &hwc, Core::InstrumentConfig::ConfigMode cmode)
{
	if (_state != Configured) return; // Do not redo other than first time.

	const int FPGA_REV = 0x1;
	
	if (isAlive(hwc)) {
		Core::Register &reg(hwc.getRegister());
	    reg.setRegisterBus(_myBus);
		unsigned int designRev = (reg.read(FPGA_REV) >> 8) & 0xFF;
		setFpgaDesignRev(_BI_Fpga, designRev, designRev);
		_state = IsAlive; // Set the FPGA Design rev to allow for SW revision checking.
	}
	else {
		_state = ConfigError;
	}
}

//-----------------------------------------------------------------------
// Register the Instrument TYPE drivers (occurs 1 time per Instrument Type)object instance).
// Currently the property manger instantiates drivers.
// This method is reserved for future use when we re-factor drivers.
// Leave as a no-op for now.
void OVIBoard::instantiateDrivers(Core::InstrumentTypeInfo&)
{
}

//-----------------------------------------------------------------------
// Initalize the OVI (may occur multiple times after power-on).
void OVIBoard::selfInit(Core::HWContext &hwc)
{
	selfReset(hwc);
	if (_state >= Configured) {
		// Make sure the cal data object gets constructed before cal expired
		// checking occurs.
		try { // catch the exception in case of bad calData reference and output the error message
			XseriesBoardCalData &caldata(XseriesBoardCalData::reference(getInstrInfo(), "ovi", Core::InstrCal::READONLY_CAL));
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
void OVIBoard::selfReset(Core::HWContext &hwc)
{
}

//-----------------------------------------------------------------------
bool OVIBoard::checkAndClearStatus(Core::TesterBus::ErrorStatus&)
{
	return false;
}

//-----------------------------------------------------------------------
void OVIBoard::proValidateState(Core::HWContext &hwc, Core::InstrumentConfig::SystemState sstate)
{
}

//-----------------------------------------------------------------------
void OVIBoard::proStoreStateValues(Core::HWContext &hwc, Core::InstrumentConfig::SystemState sstate)
{
}

