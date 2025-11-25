/*************************************************************************\
* (c) Copyright 2010-2013 Ltx-Credence Inc, unpublished work.
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of Ltx-Credence.  All use, disclosure, and/or
*   reproduction is prohibited unless authorized in writing by an officer
*   of Ltx-Credence.  All Rights Reserved.
\*************************************************************************/
#include "DIGHRBoard.h" // 1st include to assure can compile standalone.
#include "instrument_generic/generic/IdEeprom.h"
#include "xseries_initMgr/UTLXInit.h"
#include "config/xseries_initMgr/XseriesBoardCalData.h"

using namespace LTXC;
using Xseries::DIGHRBoard;

//-----------------------------------------------------------------------------
DIGHRBoard::DIGHRBoard(const Core::InstrumentInfo &iInfo, Core::RegisterBus &rBus, Core::IdEeprom *id) :
  InstrumentModule(iInfo, "DIGHR"),
  // TODO fill in
  _BI_Fpga(iInfo, getName()+"_BI"),
  _IC1_Fpga(iInfo, getName()+"_IC1"),
  _IC2_Fpga(iInfo, getName()+"_IC2"),
  _myBus(rBus), _brdId(!id?iInfo.getId():id->getId()), _idEp(id)
{
  // TODO fill in
    registerFpga(_BI_Fpga);
    _BI_Fpga.setLoadDelay(200000);
    registerFpga(_IC1_Fpga);
    registerFpga(_IC2_Fpga);

}

//-----------------------------------------------------------------------------
DIGHRBoard::~DIGHRBoard()
{
}

//-----------------------------------------------------------------------------
namespace {
  // TODO fill in
}

//-----------------------------------------------------------------------------
void DIGHRBoard::constructJtagChain(Core::JTagPort &chain)
{
	// Xseries backplanes do not have JTag chains.
	// Construct the JTag devices on each chain.

	// Diamond BI
	// This file is also  used in the DiamondX config driver, and this function is used only in DiamondX 	
	Core::JTagDevice *bi_jdev = new Core::JTagDevice(chain, "BI_XC4V", 2, Core::JTagDevice::getControl("XC4V"));
	if(bi_jdev)
		_BI_Fpga.setJTagDevice(*bi_jdev);
}

//-----------------------------------------------------------------------
void DIGHRBoard::addTestRegisters(Core::TestSupport::RegisterSet &rset) const
{
}

//-----------------------------------------------------------------------
void DIGHRBoard::addTestHydrants(Core::TestSupport::HydrantSet &hset) const
{
}

//-----------------------------------------------------------------------
// Confirms communication to all FPGAs and CPLDs which are dynamically loaded during system startup.
// TODO: read/write tests should be implemented if/when dynamic loading is used
bool DIGHRBoard::isAlive(Core::HWContext &hwc, std::ostream *str) const
{
	bool alive(true);
	alive |= hwc.isSimMode();
	if (str) *str << getStateString(alive);
	return alive;
}

//--------------------------------------------------------------------------
// Finalize the config (occurs 1 time object instance).
// Also sets the FPGA revisions for all FPGAs and CPLDs
void DIGHRBoard::configFinalize(Core::HWContext &hwc, Core::InstrumentConfig::ConfigMode cmode)
{
	if (_state != Configured) return; // Do not redo other than first time.

	const int BI_FPGA_REV = 0x1;
	const int IC1_FPGA_REV = 0x100;
	const int IC2_FPGA_REV = 0x180;
	if (isAlive(hwc)) {
		Core::Register &reg(hwc.getRegister());
		reg.setRegisterBus(_myBus);
		unsigned int designRev = (reg.read(BI_FPGA_REV) >> 8) & 0xFF;
		setFpgaDesignRev(_BI_Fpga, designRev, designRev);
		designRev = reg.read(IC1_FPGA_REV) & 0xFF;
		setFpgaDesignRev(_IC1_Fpga, designRev, designRev);
		designRev = reg.read(IC2_FPGA_REV) & 0xFF;
		setFpgaDesignRev(_IC2_Fpga, designRev, designRev);
	}
	else {
		_state = ConfigError;
	}
}

// Instantiate and initialize legacy drivers (occurs 1 time object instance).
void DIGHRBoard::instantiateDrivers(Core::InstrumentTypeInfo&)
{
	UTL_XInit();
}

//-----------------------------------------------------------------------
// Initalize the DIGHR (may occur multiple times after power-on).
void DIGHRBoard::selfInit(Core::HWContext &hwc)
{
	selfReset(hwc);
	if (_state >= Configured) {
		// Make sure the cal data object gets constructed before cal expired
		// checking occurs.
		try { // catch the exception in case of bad calData reference and output the error message
			XseriesBoardCalData &caldata(XseriesBoardCalData::reference(getInstrInfo(), "dighr", Core::InstrCal::READONLY_CAL));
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
void DIGHRBoard::selfReset(Core::HWContext &hwc)
{
}

//-----------------------------------------------------------------------
bool DIGHRBoard::checkAndClearStatus(Core::TesterBus::ErrorStatus&)
{
    return false;
}

//-----------------------------------------------------------------------
void DIGHRBoard::proValidateState(Core::HWContext &hwc, Core::InstrumentConfig::SystemState sstate)
{
}

//-----------------------------------------------------------------------
void DIGHRBoard::proStoreStateValues(Core::HWContext &hwc, Core::InstrumentConfig::SystemState sstate)
{
}

//-----------------------------------------------------------------------------
