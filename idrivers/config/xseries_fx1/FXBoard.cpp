/*************************************************************************\
* (c) Copyright 2010-2013 Ltx-Credence Inc, unpublished work.
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of Ltx-Credence.  All use, disclosure, and/or
*   reproduction is prohibited unless authorized in writing by an officer
*   of Ltx-Credence.  All Rights Reserved.
\*************************************************************************/
#include "FXBoard.h" // 1st include to assure can compile standalone.
#include "instrument_generic/generic/IdEeprom.h"
#include "xseries_initMgr/UTLXInit.h"
#include "FX1Regs.h"
#include "config/xseries_initMgr/FXBoardCalData.h"
#include "instrument_generic/generic/InstrumentBusSM.h"

using namespace LTXC;
using Xseries::FXBoard;

//-----------------------------------------------------------------------------
FXBoard::FXBoard(const Core::InstrumentInfo &iInfo, Core::RegisterBus &rBus, Core::IdEeprom *id) :
	InstrumentModule(iInfo, "FX1"),
	_BI_Fpga(iInfo, getName()+"_BI"),
	_REG_Fpga(iInfo, getName()+"_REG"),
	 _serialMutex((getName()+"_Mutex").c_str()),
	 _jtagMaster(iInfo, "Master", _serialMutex),
	 _jtagPort(_jtagMaster, 1, "JTag0",rBus),
	_myBus(rBus), _brdId(!id?iInfo.getId():id->getId()), _idEp(id), _fac(false)
{
	registerFpga(_BI_Fpga);
	registerFpga(_REG_Fpga);
	_BI_Fpga.setLoadDelay(200000);
	_fac = _brdId.partNum().find("1008") == std::string::npos;

	Core::JTagDevice *bi_eepdev = new Core::JTagDevice(_jtagPort, "BI_Flash", 1, Core::JTagDevice::getControl("XCF"));
	Core::JTagDevice *bi_jdev = new Core::JTagDevice(_jtagPort, _BI_Fpga.getName(), 2, Core::JTagDevice::getControl("XC3S"));
	Core::JTagDevice *reg_eepdev = new Core::JTagDevice(_jtagPort, "REG_Flash", 3, Core::JTagDevice::getControl("XCF"));
	Core::JTagDevice *reg_jdev = new Core::JTagDevice(_jtagPort, _REG_Fpga.getName(), 4, Core::JTagDevice::getControl("XC4V"));

	if(bi_eepdev)  _BI_Fpga.setJTagEeprom(*bi_eepdev);
	if(bi_jdev)    _BI_Fpga.setJTagDevice(*bi_jdev);
	if(reg_eepdev) _REG_Fpga.setJTagEeprom(*reg_eepdev);
	if(reg_jdev)   _REG_Fpga.setJTagDevice(*reg_jdev);
}

//-----------------------------------------------------------------------------
FXBoard::~FXBoard()
{
}

//-----------------------------------------------------------------------------
namespace {
	// TODO fill in
}

//-----------------------------------------------------------------------------
void FXBoard::constructJtagChain(Core::JTagPort &chain)
{
	// Xseries backplanes do not have JTag chains.
	// This file is also  used in the DiamondX config driver, and this function is used only in DiamondX 
	// TODO fill in if this instrument exists on DiamondX 
}

//-----------------------------------------------------------------------
void FXBoard::addTestRegisters(Core::TestSupport::RegisterSet &rset) const
{
	using namespace Core::TestSupport;
	ModuleRegRsrcIter *mItr(new ModuleRegRsrcIter(getInstrTypeInfo(),ModuleRegRsrcIter::ByModule,getName()));
	using namespace LTXC::XSeries_FX1::BIG::FX1;
	rset.insert(RegisterObj(getInstrTypeInfo(), "BI", 0x0000ffff, RegisterObj::DiagOnly, 
							_myBus.getRegisterTable().getReg(BI_TEST), 
							&_myBus.getRegisterTable().getReg(REGCAP_TEST), mItr));
	rset.insert(RegisterObj(getInstrTypeInfo(), "BI", 0x0000ffff, RegisterObj::BasicTest, 
							_myBus.getRegisterTable().getReg(REGCAP_TEST),
							&_myBus.getRegisterTable().getReg(BI_TEST), mItr));
}

//-----------------------------------------------------------------------
void FXBoard::addTestHydrants(Core::TestSupport::HydrantSet &/*hset*/) const
{
	//SPR144722 Fx digital not support this test
}

//-----------------------------------------------------------------------
// Confirms communication to all FPGAs and CPLDs which are dynamically loaded during system startup.
// TODO: read/write tests should be implemented if/when dynamic loading is used
bool FXBoard::isAlive(Core::HWContext &hwc, std::ostream *str) const
{
	bool alive(false);
	if (_state >= Configured) {
		Core::Register &reg(hwc.getRegister());
		using namespace XSeries_FX1::BIG::FX1;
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
		alive |= hwc.isSimMode();
		if (!alive && (str != 0))
			*str<<std::hex<<"("<<hwr1<<","<<hwr2<<","<<dbg1<<","<<dbg2<<") "<<std::dec;
	}
	if (str) *str << getStateString(alive);
	return alive;
}

//--------------------------------------------------------------------------
// Finalize the config (occurs 1 time object instance).
// Also sets the FPGA revisions for all FPGAs and CPLDs
void FXBoard::configFinalize(Core::HWContext &hwc, Core::InstrumentConfig::ConfigMode cmode)
{
	if (_state != Configured) return; // Do not redo other than first time.

	if (isAlive(hwc)) {
	        Core::Register &reg(hwc.getRegister());
		using namespace XSeries_FX1::BIG::FX1;
	        reg.setRegisterBus(_myBus);
		unsigned int designRev = reg.read(BI_FPGA_REV) & 0xFF;
		setFpgaDesignRev(_BI_Fpga, designRev, designRev); // Set the FPGA Design rev to allow for SW revision checking.
		designRev = reg.read(REGCAP_FPGA_REV) & 0xFF;
		setFpgaDesignRev(_REG_Fpga, designRev, designRev); // Set the FPGA Design rev to allow for SW revision checking.
		_state = IsAlive; // Set the FPGA Design rev to allow for SW revision checking.
	}
	else if (_state != NeedsFpga) // Let NeedsFpga state remain if already set.
		_state = ConfigError;
}

// Instantiate and initialize legacy drivers (occurs 1 time object instance).
void FXBoard::instantiateDrivers(Core::InstrumentTypeInfo&)
{
	UTL_XInit();
}

//-----------------------------------------------------------------------
// Initalize the FX (may occur multiple times after power-on).
void FXBoard::selfInit(Core::HWContext &hwc)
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
void FXBoard::selfReset(Core::HWContext &hwc)
{
}

//-----------------------------------------------------------------------
bool FXBoard::checkAndClearStatus(Core::TesterBus::ErrorStatus&)
{
	return false;
}

//-----------------------------------------------------------------------
void FXBoard::proValidateState(Core::HWContext &hwc, Core::InstrumentConfig::SystemState sstate)
{
}

//-----------------------------------------------------------------------
void FXBoard::proStoreStateValues(Core::HWContext &hwc, Core::InstrumentConfig::SystemState sstate)
{
}

//-----------------------------------------------------------------------------
void FXBoard::finalizeConstruction()
{
	_jtagMaster.configure(); // Configure JTag (without HW access).
	_jtagMaster.getInstrInfo().getInstr().getBus().registerJTagPort(_jtagPort);
}
//-----------------------------------------------------------------------------
void FXBoard::validateJTag(Core::HWContext &hwc)
{
	_jtagMaster.validatePorts(hwc); // Validate jtag chains to allow FPGA setup.
}
//-----------------------------------------------------------------------------
void FXBoard::displayExtra(Core::HWContext &hwc, std::ostream &str, Core::ConfigDisplay::Flags flgs, const std::string &offs) const
{
	if (flgs & Core::ConfigDisplay::Extra) {
		_jtagMaster.displayConfig(hwc, str, flgs, offs);
	}
}
