/*************************************************************************\
* (c) Copyright 2010-2013 Ltx-Credence Inc, unpublished work.
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of Ltx-Credence.  All use, disclosure, and/or
*   reproduction is prohibited unless authorized in writing by an officer
*   of Ltx-Credence.  All Rights Reserved.
\*************************************************************************/
#include "HVVIBoard.h" // 1st include to assure can compile standalone.
#include "config/xseries_initMgr/UTLXInit.h"
#include "config/xseries_initMgr/XseriesBoardCalData.h"

#include "registers/HVVI.h"

using namespace LTXC;
using Xseries::HVVIBoard;

//-----------------------------------------------------------------------------
HVVIBoard::HVVIBoard(const Core::InstrumentInfo &iInfo, Core::RegisterBus &rBus) :
	InstrumentModule(iInfo, "HVVI"),
	_BI_Fpga(iInfo, getName()+"_BI"),
	_adcCpld(iInfo, "ADC_CPLD"),
	_myBus(rBus)
{
	registerFpga(_BI_Fpga);
	_BI_Fpga.setLoadDelay(200000);
}

HVVIBoard::~HVVIBoard()
{
}

//-----------------------------------------------------------------------------
void HVVIBoard::updateJtag(Core::JTagDevice &biDev, Core::JTagDevice *adcDev)
{
	_BI_Fpga.setJTagDevice(biDev);
	if (adcDev) {
		_adcCpld.setJTagDevice(*adcDev);
		registerFpga(_adcCpld); // With JTagDev make Cpld visible
	}
}

//-----------------------------------------------------------------------------
namespace {
	// TODO fill in
}

//-----------------------------------------------------------------------------
void HVVIBoard::addTestRegisters(Core::TestSupport::RegisterSet &rset) const
{
}

//-----------------------------------------------------------------------
void HVVIBoard::addTestHydrants(Core::TestSupport::HydrantSet &hset) const
{
}

//-----------------------------------------------------------------------
// Confirms communication to all FPGAs and CPLDs which are dynamically loaded during system startup.
// TODO: read/write tests should be implemented if/when dynamic loading is used
bool HVVIBoard::isAlive(Core::HWContext &hwc, std::ostream *str) const
{
	bool alive(false);
	if (_state >= Instanciated) {
		Core::Register &reg(hwc.getRegister());
		using namespace XSeries_HVVI::BIG; // Set to HVVI-BI register namespace.
		reg.setRegisterBus(_myBus);
		unsigned int hwr1 = reg.read(HVVI::BOARD_ID);
		unsigned int dbg1 = reg.read(HVVI::EEPROM);
		unsigned int dbg2 = reg.read(HVVI::SAMPLE_COUNT);
		unsigned int hwr2 = reg.read(HVVI::BOARD_ID);
		unsigned int dbg3 = reg.read(HVVI::EEPROM);
		alive = ((hwr1 == hwr2) && 
				 (((dbg1 ^ dbg3) && HVVI::EEPROM_FPGA_REVISION) == 0) &&
				 ((hwr1 != dbg1) || (hwr1 != dbg2) || (dbg1 != dbg2)));

		alive |= reg.isSimMode();  // Simulator not functional currently.
		if (!alive && (str != 0))
			*str<<std::hex<<"BI("
				<<hwr1<<","<<dbg1<<","
				<<hwr2<<","<<dbg2<<","<<dbg3<<") "<<std::dec;
	}
	if (str) *str << getStateString(alive);
	return alive;
}

//--------------------------------------------------------------------------
// Finalize the config (occurs 1 time object instance).
// Also sets the FPGA revisions for all FPGAs and CPLDs
void HVVIBoard::configFinalize(Core::HWContext &hwc, Core::InstrumentConfig::ConfigMode cmode)
{
	if (_state != Configured) return; // Do not redo other than first time.

	if (isAlive(hwc)) {
		Core::Register &reg(hwc.getRegister());
		using namespace XSeries_HVVI::BIG; // Set to HVVI-BI register namespace.
		reg.setRegisterBus(_myBus);
		unsigned int designRev((reg.read(HVVI::EEPROM) & HVVI::EEPROM_FPGA_REVISION)
							   >> HVVI::EEPROM_FPGA_REVISION_OFFSET);
		setFpgaDesignRev(_BI_Fpga, designRev, designRev);
		_state = IsAlive; // Set the FPGA Design rev to allow for SW revision checking.

		// Set ADC Cpld designRev to the userCode value if we can see it.
		Core::JTagDevBase *cpld(_adcCpld.jTagDevice());
		if ((cpld != 0) && !((cpld->userCode() == 0) || (cpld->userCode() == 0xffffffff)))
			setFpgaDesignRev(_adcCpld, cpld->userCode(), cpld->userCode());
	}
	else if (_state != NeedsFpga) // Let NeedsFpga state remain if already set.
		_state = ConfigError;
}

// Instantiate and initialize legacy drivers (occurs 1 time object instance).
void HVVIBoard::instantiateDrivers(Core::InstrumentTypeInfo&)
{
	UTL_XInit();
}

//-----------------------------------------------------------------------
// Initalize the HVVI (may occur multiple times after power-on).
void HVVIBoard::selfInit(Core::HWContext &hwc)
{
	if (_state >= Configured) {
		// Make sure the cal data object gets constructed before cal expired
		// checking occurs.
		try { // catch the exception in case of bad calData reference and output the error message
			XseriesBoardCalData &caldata(XseriesBoardCalData::reference(getInstrInfo(), "hvvi", Core::InstrCal::READONLY_CAL));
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
void HVVIBoard::selfReset(Core::HWContext &hwc)
{
}

//-----------------------------------------------------------------------
bool HVVIBoard::checkAndClearStatus(Core::TesterBus::ErrorStatus&)
{
	return false;
}

//-----------------------------------------------------------------------------
