/*************************************************************************\
* (c) Copyright 2010-2013 Ltx-Credence Inc, unpublished work.
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of Ltx-Credence.  All use, disclosure, and/or
*   reproduction is prohibited unless authorized in writing by an officer
*   of Ltx-Credence.  All Rights Reserved.
\*************************************************************************/
#include "TMBDFXBoard.h" // 1st include to assure can compile standalone.
#include "xseries_initMgr/UTLXInit.h"
#include "config/infrastructures/InfrastrucSupport/caldata/No_calCalData.h"
#include "FxtmuCalData.h"


using namespace LTXC;
using Xseries::TMBDFXBoard;

//-----------------------------------------------------------------------------
TMBDFXBoard::TMBDFXBoard(const Core::InstrumentInfo &iInfo, Core::RegisterBus &rBus) :
	InstrumentModule(iInfo, "TMBDFX"),
	_BI_Fpga(iInfo, getName()+"_BI"),
	_myBus(rBus),
	_direct_path((getId().partName().find("_DIR"   ) != std::string::npos)),
	_refclk     ((getId().partName().find("_REFCLK") != std::string::npos)),
	_tmu        ((getId().partName().find("_TMU"   ) != std::string::npos) || (getId().partName().find("_TMP"   ) != std::string::npos))
{
	registerFpga(_BI_Fpga);
	_BI_Fpga.setLoadDelay(200000);
}

//-----------------------------------------------------------------------------
TMBDFXBoard::~TMBDFXBoard()
{
}

//-----------------------------------------------------------------------------
namespace {
	// TODO fill in
}

//-----------------------------------------------------------------------------
void TMBDFXBoard::constructJtagChain(Core::JTagPort &chain)
{
	// Xseries backplanes do not have JTag chains.
	// This file is also  used in the DiamondX config driver, and this function is used only in DiamondX 
	// TODO fill in if this instrument exists on DiamondX 
}

//-----------------------------------------------------------------------
void TMBDFXBoard::addTestRegisters(Core::TestSupport::RegisterSet &/*rset*/) const
{
	//SPR144722 XDB does not generate a Register Set for FX2 testing
}

//-----------------------------------------------------------------------
void TMBDFXBoard::addTestHydrants(Core::TestSupport::HydrantSet &/*hset*/) const
{
	//SPR144722 Fx digital not support this test
}

//-----------------------------------------------------------------------
// Confirms communication to all FPGAs and CPLDs which are dynamically loaded during system startup.
// TODO: read/write tests should be implemented if/when dynamic loading is used
bool TMBDFXBoard::isAlive(Core::HWContext &hwc, std::ostream *str) const
{
	bool alive(true);

	alive |= hwc.isSimMode();
	if (str) *str << getStateString(alive);
	return alive;
}

//--------------------------------------------------------------------------
// Finalize the config (occurs 1 time object instance).
// Also sets the FPGA revisions for all FPGAs and CPLDs
void TMBDFXBoard::configFinalize(Core::HWContext &hwc, Core::InstrumentConfig::ConfigMode cmode)
{
	if (_state != Configured) return; // Do not redo other than first time.


	const int FPGA_REV = 0x8;
	if (isAlive(hwc)) {
	        Core::Register &reg(hwc.getRegister());
	        reg.setRegisterBus(_myBus);
		unsigned int designRev = reg.read(FPGA_REV) & 0xFF;
		setFpgaDesignRev(_BI_Fpga, designRev, designRev);
		_state = IsAlive; // Set the FPGA Design rev to allow for SW revision checking.
	}
	else if (_state != NeedsFpga) // Let NeedsFpga state remain if already set.
		_state = ConfigError;
}

// Instantiate and initialize legacy drivers (occurs 1 time object instance).
void TMBDFXBoard::instantiateDrivers(Core::InstrumentTypeInfo&)
{
	UTL_XInit();
}

//-----------------------------------------------------------------------
// Initalize the TMBDFX (may occur multiple times after power-on).
void TMBDFXBoard::selfInit(Core::HWContext &hwc)
{
	selfReset(hwc);
	if (_state >= Configured) {
		// Make sure the cal data object has been instantiated before cal expired
		// checking occurs.  If the TMU rider card is present in this slot,
		// instantiate a Tmu cal data class, otherwise, the no-cal data class.
		if (isTmu() || isTmp()) {
			try { // catch the exception in case of bad calData reference and output the error message
				FxtmuCalData &caldata(FxtmuCalData::reference(getInstrInfo(), Core::InstrCal::READONLY_CAL));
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
		else {
			try { // catch the exception in case of bad calData reference and output the error message
				No_calCalData &caldata(No_calCalData::reference(getInstrInfo(), Core::InstrCal::READONLY_CAL));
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
		// No hardware cal to load.
	}
}

//-----------------------------------------------------------------------
// Reset from any condition.
void TMBDFXBoard::selfReset(Core::HWContext &hwc)
{
}

//-----------------------------------------------------------------------
bool TMBDFXBoard::checkAndClearStatus(Core::TesterBus::ErrorStatus&)
{
	return false;
}

//-----------------------------------------------------------------------
void TMBDFXBoard::proValidateState(Core::HWContext &hwc, Core::InstrumentConfig::SystemState sstate)
{
}

//-----------------------------------------------------------------------
void TMBDFXBoard::proStoreStateValues(Core::HWContext &hwc, Core::InstrumentConfig::SystemState sstate)
{
}

//-----------------------------------------------------------------------------
