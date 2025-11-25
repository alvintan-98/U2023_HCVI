/*************************************************************************\
* (c) Copyright 2010-2013 Ltx-Credence Inc, unpublished work.
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of Ltx-Credence.  All use, disclosure, and/or
*   reproduction is prohibited unless authorized in writing by an officer
*   of Ltx-Credence.  All Rights Reserved.
\*************************************************************************/
#include "QTMPBoard.h" // Assure can compile standalone.
#include "config/xseries_initMgr/UTLXInit.h"
#include "config/xseries_initMgr/XseriesBoardCalData.h"

#include "registers/QTMP.h"

using namespace LTXC;
using Xseries::QTMPBoard;

//-----------------------------------------------------------------------------
QTMPBoard::QTMPBoard(const Core::InstrumentInfo &iInfo, Core::RegisterBus &rBus) :
	InstrumentModule(iInfo, "QTMP"),
	_BI_Fpga(iInfo, getName()+"_BI"),
	_myBus(rBus), _isQtmu(false)
{
	registerFpga(_BI_Fpga);
	_BI_Fpga.setLoadDelay(200000);
	_isQtmu = getId().partNum().find("1045") != std::string::npos;
}

//-----------------------------------------------------------------------------
QTMPBoard::~QTMPBoard()
{
}

//-----------------------------------------------------------------------------
void QTMPBoard::addTestRegisters(Core::TestSupport::RegisterSet &rset) const
{
	using namespace Core::TestSupport;
	ModuleRegRsrcIter *mItr(new ModuleRegRsrcIter(getInstrTypeInfo(),ModuleRegRsrcIter::ByModule,getName()));
	using namespace LTXC::XSeries_QTMP::BIG::QTMP;
	rset.insert(RegisterObj(getInstrTypeInfo(), "BI", 0x0000ffff, RegisterObj::DiagOnly, 
							_myBus.getRegisterTable().getReg(QTMU_TEST_REG), 
							&_myBus.getRegisterTable().getReg(QTMU_PUL_NUM), mItr));
	rset.insert(RegisterObj(getInstrTypeInfo(), "BI", 0x0000ffff, RegisterObj::BasicTest, 
							_myBus.getRegisterTable().getReg(QTMU_PUL_NUM),
							&_myBus.getRegisterTable().getReg(QTMU_TEST_REG), mItr));

	rset.insert(RegisterObj(getInstrTypeInfo(), "BI", 0x0000ffff, RegisterObj::BasicTest, 
							_myBus.getRegisterTable().getReg(QTMU_WAV_PER),
							&_myBus.getRegisterTable().getReg(QTMU_WAV_PWD), mItr));
	rset.insert(RegisterObj(getInstrTypeInfo(), "BI", 0x0000ffff, RegisterObj::BasicTest, 
							_myBus.getRegisterTable().getReg(QTMU_WAV_PWD), 
							&_myBus.getRegisterTable().getReg(QTMU_WAV_PER), mItr));
}

void QTMPBoard::addTestHydrants(Core::TestSupport::HydrantSet &hset) const
{
    // Hydrants are on the TMU Rider cards.
}

//-----------------------------------------------------------------------
// Confirms communication to all FPGAs and CPLDs which are dynamically loaded during system startup.
// TODO: read/write tests should be implemented if/when dynamic loading is used
bool QTMPBoard::isAlive(Core::HWContext &hwc, std::ostream *str) const
{
	bool alive(false);
	if (_state >= Instanciated) {
		Core::Register &reg(hwc.getRegister());
		using namespace XSeries_QTMP::BIG::QTMP; // Set to BI register namespace.
		reg.setRegisterBus(_myBus);
		unsigned int sav1 = reg.read(QTMU_TEST_REG);
		reg.write(QTMU_TEST_REG, 0x1936); // Overwrite with debug value
		unsigned int hwr1 = reg.read(QTMU_BDID); // Read revision register
		unsigned int dbg1 = reg.read(QTMU_TEST_REG) & 0xFFFF; // Read debug value
		reg.write(QTMU_TEST_REG, 0xa2cf);
		unsigned int hwr2 = reg.read(QTMU_BDID); // Read revision register
		unsigned int dbg2 = reg.read(QTMU_TEST_REG) & 0xFFFF;
		reg.write(QTMU_TEST_REG, sav1);
		alive = ((hwr1 == hwr2) && 
				 (dbg1 == 0x1936) &&
				 (dbg2 == 0xa2cf)); // Make sure everything matches

		alive |= reg.isSimMode();  // Simulator not functional currently.
		if (!alive && (str != 0))
			*str<<std::hex<<"BI("
				<<sav1<<","
				<<hwr1<<","<<dbg1<<","
				<<hwr2<<","<<dbg2<<") "<<std::dec;
	}
	if (str) *str << getStateString(alive);
	return alive;
}

//--------------------------------------------------------------------------
// Finalize the config (occurs 1 time object instance).
// Also sets the FPGA revisions for all FPGAs and CPLDs
void QTMPBoard::configFinalize(Core::HWContext &hwc, Core::InstrumentConfig::ConfigMode cmode)
{
	if (_state != Configured) return; // Do not redo other than first time.

	if (isAlive(hwc)) {
		Core::Register &reg(hwc.getRegister());
		using namespace XSeries_QTMP::BIG::QTMP; // Set to BI register namespace.
		reg.setRegisterBus(_myBus);

		unsigned int designRev(reg.read(QTMU_TMREV) & (QTMU_TMREV_MAJOR_REVISION | QTMU_TMREV_MINOR_REVISION));
		designRev <<= 8; // Shift to system defined position.
		setFpgaDesignRev(_BI_Fpga, designRev, designRev);
		_state = IsAlive; // Set the FPGA Design rev to allow for SW revision checking.
	}
	else if (_state != NeedsFpga) // Let NeedsFpga state remain if already set.
		_state = ConfigError;
}

// Instantiate and initialize legacy drivers (occurs 1 time object instance).
void QTMPBoard::instantiateDrivers(Core::InstrumentTypeInfo&)
{
	UTL_XInit();
}

//-----------------------------------------------------------------------
// Initalize the QTMP (may occur multiple times after power-on).
void QTMPBoard::selfInit(Core::HWContext &hwc)
{
	selfReset(hwc);
	if (_state >= Configured) {
		// Make sure the cal data object gets constructed before cal expired
		// checking occurs.
		try { // catch the exception in case of bad calData reference and output the error message
			XseriesBoardCalData &caldata(XseriesBoardCalData::reference(getInstrInfo(), "qtmu", Core::InstrCal::READONLY_CAL));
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
void QTMPBoard::selfReset(Core::HWContext &hwc)
{
}

//-----------------------------------------------------------------------
bool QTMPBoard::checkAndClearStatus(Core::TesterBus::ErrorStatus&)
{
	return false;
}

//-----------------------------------------------------------------------
