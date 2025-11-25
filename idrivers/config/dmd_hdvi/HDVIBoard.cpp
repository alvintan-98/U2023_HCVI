/*************************************************************************\
* (c) Copyright 2010-2011 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Credence.  All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/
#include "HDVIBoard.h" // Assure can compile standalone.
#include "config/dmd_initMgr/UTLDMDInit.h"
#include "instrument_generic/generic/IdEeprom.h"
#include "cosmlib/string_util/EnvAccess.h"
#include "testerbus/manager/TesterBusIf.h"
#include "HDVIBoardCalData.h"

#include "registers/HDVI.h"

using namespace LTXC;
using Diamond::HDVIBoard;

//-----------------------------------------------------------------------------
HDVIBoard::HDVIBoard(const Core::InstrumentInfo &iInfo, Core::RegisterBus &rBus, Core::JTagFpga &IC_Fpga, Core::PciDevice &pci, Core::IdEeprom *id) :
	InstrumentModule(iInfo, "HDVI"),
	_IC_Fpga(IC_Fpga),
	_myBus(rBus), _brdId(!id?iInfo.getId():id->getId()), _pci(pci), _idEp(id)
{
	registerFpga(_IC_Fpga);

	int pollerMode(Cosmos::EnvAccess::getInt("CPID_STATPOLL_HDVI", 0xff)); // Default is all on.
	using namespace DMD_HDVI::DMD::HDVI;
	// HwRegisterStatus items must use atomic register access (non-Page) HW access.
	if (pollerMode & 0x01) // Poll BI
		rBus.registerStatusItem(new Core::HwRegisterStatus(rBus, CSCHDVI_BI_ALARM, 
														   0x4000000, 0, true, "BI::ALARM_FAULT:26"));
	if (pollerMode & 0x02) // Poll IC
		rBus.registerStatusItem(new Core::HwRegisterStatus(rBus, CSCHDVI_IC_ICSTATUS, 
														   0x200, 0, false, "IC::STATUS:9"));
	if (pollerMode & 0x04) // Poll VIS
		rBus.registerStatusItem(new Core::HwRegisterStatus(rBus, CSCHDVI_VIS_ALARMSTATUS, 
														   0x200, 0, false, "VIS::ALARMSTATUS:9"));
}

//-----------------------------------------------------------------------------
HDVIBoard::~HDVIBoard()
{
}

//-----------------------------------------------------------------------------
void HDVIBoard::constructJtagChain(Core::JTagPort &chain)
{
	// Construct the JTag devices on each chain.

	// Diamond IC
	Core::JTagDevice *ic_jdev = new Core::JTagDevice(chain, "IC", 5, Core::JTagDevice::getControl("XC3S"));
	if(ic_jdev)
		_IC_Fpga.setJTagDevice(*ic_jdev);
	// No FPGA required since we do not want to reprogram this device with software release updates.
	new Core::JTagDevice(chain, "IC_FLASH", 1, Core::JTagDevice::getControl("XCFS"));
	new Core::JTagDevice(chain, "IC_FLASH", 2, Core::JTagDevice::getControl("XCFS"));
	new Core::JTagDevice(chain, "IC_FLASH", 3, Core::JTagDevice::getControl("XCFS"));
	new Core::JTagDevice(chain, "IC_FLASH", 4, Core::JTagDevice::getControl("XCFS"));
}

//-----------------------------------------------------------------------
void HDVIBoard::addTestRegisters(Core::TestSupport::RegisterSet &rset) const
{
	using namespace Core::TestSupport;
	ModuleRegRsrcIter *mItr(new ModuleRegRsrcIter(getInstrTypeInfo(),ModuleRegRsrcIter::ByModule,getName()));
	using namespace DMD_HDVI::DMD::HDVI;
	rset.insert(RegisterObj(getInstrTypeInfo(), "BI", 0xffffffff, RegisterObj::DiagOnly, 
							_myBus.getRegisterTable().getReg(CSCHDVI_BI_LBUSCLK), 
							&_myBus.getRegisterTable().getReg(CSCHDVI_BI_MMHOSTMSGBSE), mItr));
	rset.insert(RegisterObj(getInstrTypeInfo(), "BI", 0xffffffff, RegisterObj::BasicTest, 
							_myBus.getRegisterTable().getReg(CSCHDVI_BI_MMHOSTMSGBSE), 
							&_myBus.getRegisterTable().getReg(CSCHDVI_BI_LBUSCLK), mItr));
	rset.insert(RegisterObj(getInstrTypeInfo(), "BI", 0xffffff80, RegisterObj::BasicTest, 
							_myBus.getRegisterTable().getReg(CSCHDVI_BI_MASTERPHYSADDR), 
							&_myBus.getRegisterTable().getReg(CSCHDVI_BI_MMHOSTBASEADDR), mItr));
	rset.insert(RegisterObj(getInstrTypeInfo(), "BI", 0x0000ffff, RegisterObj::BasicTest, 
							_myBus.getRegisterTable().getReg(CSCHDVI_BI_MMHOSTBASEADDR), 
							&_myBus.getRegisterTable().getReg(CSCHDVI_BI_MASTERPHYSADDR), mItr));

	rset.insert(RegisterObj(getInstrTypeInfo(), "VIS", 0x0000ffff, RegisterObj::BasicTest, 
							_myBus.getRegisterTable().getReg(CSCHDVI_VIS_MEASBUFPOINTER),
							&_myBus.getRegisterTable().getReg(CSCHDVI_VIS_WAVEBUFPOINTER), mItr));
	rset.insert(RegisterObj(getInstrTypeInfo(), "VIS", 0x00000fff, RegisterObj::BasicTest, 
							_myBus.getRegisterTable().getReg(CSCHDVI_VIS_WAVEBUFPOINTER),
							&_myBus.getRegisterTable().getReg(CSCHDVI_VIS_MEASBUFPOINTER), mItr));
}

//-----------------------------------------------------------------------
namespace {
	using namespace Core::TestSupport;
	class IC_BlkMemHydCtrl : public MemBlkHydCtrl {
		const RegisterObj _bankReg;
		~IC_BlkMemHydCtrl() {		// Only deletable by destroy method.
		}
	public:
		IC_BlkMemHydCtrl(const RegisterObj &breg, unsigned int msz):
			MemBlkHydCtrl(msz), _bankReg(breg) {
		}

		void initForTest(Core::Register &reg, unsigned int addr, bool wflg) const {
			_bankReg.dataWrite(reg, 0x83);	// Select Bank3 for test purposes.
			_bankReg.dataRead(reg); // Simple read to provide a delay.
			reg.waitForTag(reg.getTag(120)); // 120us wait between 
		}

	private: // Disallow copies of any kind.
		IC_BlkMemHydCtrl(const IC_BlkMemHydCtrl&);
		IC_BlkMemHydCtrl &operator=(const IC_BlkMemHydCtrl&);
	};
}

void HDVIBoard::addTestHydrants(Core::TestSupport::HydrantSet &hset) const
{
	using namespace Core::TestSupport;
	ModuleRegRsrcIter *mItr(new ModuleRegRsrcIter(getInstrTypeInfo(),ModuleRegRsrcIter::ByModule,getName()));
	using namespace DMD_HDVI::DMD::HDVI;

	RegisterObj icBankSel(getInstrTypeInfo(), "IC", 0x0000ffff, RegisterObj::AddrPointer, 
						  _myBus.getRegisterTable().getReg(CSCHDVI_IC_MEMORYBANKSELECT), 0, mItr);
	RegisterObj icMemPort(getInstrTypeInfo(), "IC", 0x0003ffff, RegisterObj::MemoryPort, 
						  _myBus.getRegisterTable().getReg(CSCHDVI_IC_GROUP_DATA), 0, mItr);
	hset.insert(TestHydrant("IC_DRAM", icMemPort, new IC_BlkMemHydCtrl(icBankSel, 0xfffff)));
}

//-----------------------------------------------------------------------
namespace {
	bool _checkAlive(Core::Register &reg, std::ostream *str) {
		using namespace DMD_HDVI::DMD::HDVI;
		unsigned int stat = reg.read(CSCHDVI_IC_ICSTATUS2); // Read status register
		unsigned int savtst = reg.read(CSCHDVI_IC_MEMORYBANKSELECT); // Read test register
		unsigned int exp1 = (savtst ^ 0x35a) & 0x3ff;
		reg.write(CSCHDVI_IC_MEMORYBANKSELECT, exp1);
		unsigned int hwr1 = reg.read(CSCHDVI_IC_FPGAREVISION); // Read revision register
		unsigned int dbg1 = reg.read(CSCHDVI_IC_MEMORYBANKSELECT); // Read revision register		
		reg.write(CSCHDVI_IC_MEMORYBANKSELECT, savtst);
		unsigned int hwr2 = reg.read(CSCHDVI_IC_FPGAREVISION); // Read registers again
		unsigned int dbg2 = reg.read(CSCHDVI_IC_MEMORYBANKSELECT); // Read test register
		bool alive = (((stat & 0xff0000) == 0x5a0000) &&
					  (hwr1 != 0xBAD1FFFF) && (hwr1 == hwr2) && 
					  (dbg1 == exp1) && (dbg2 == savtst));
		if (!alive && (str != 0))
			*str<<std::hex<<"IC("
				<<stat<<","<<savtst<<","
				<<hwr1<<","<<dbg1<<","
				<<hwr2<<","<<dbg2<<") "<<std::dec;
		return alive;
	}
}

bool HDVIBoard::isAlive(Core::HWContext &hwc, std::ostream *str) const
{
	bool alive(false);
	if (_state >= Instanciated) {
		Core::PciDevice::InvokeToken protBus(hwc, _pci, "Plx8112Protect");
		Core::Register &reg(hwc.getRegister());
		reg.setRegisterBus(_myBus);
		alive = _checkAlive(reg, str);
	}
	if (str) *str << getStateString(alive);
	return alive || hwc.isSimMode();
}

//--------------------------------------------------------------------------
// Finalize the config (occurs 1 time object instance).
void HDVIBoard::configFinalize(Core::HWContext &hwc, Core::InstrumentConfig::ConfigMode cmode)
{
	if (_state != Configured) return; // Do not redo other than first time.

	Core::PciDevice::InvokeToken protBus(hwc, _pci, "Plx8112Protect");
	Core::Register &reg(hwc.getRegister());
	reg.setRegisterBus(_myBus);
	using namespace DMD_HDVI::DMD::HDVI;

	reg.read(CSCHDVI_BI_FPGAREVISION);
	reg.write(CSCHDVI_BI_RESET, 0x1); // Always issue BI reset to finalize board config.
	Cosmos::MicroSecDelay::wait(1000); // Wait 1ms for reset to settle.

	if (_checkAlive(reg,0)) {
		_state = IsAlive; // Set the FPGA Design rev to allow for SW revision checking.
		unsigned int designRev = reg.read(CSCHDVI_IC_FPGAREVISION); // Get the result
		if (LTXC::Core::TesterBusIf().getSystemConfiguratorName() == "PHX")
		  designRev = (designRev << 8) | ((designRev >> 28) & 0xF); // Include hardware (PCB) rev for DMDx
		else
		  designRev &= 0xFFFF; // Only want the FPGA version on DMD
		setFpgaDesignRev(_IC_Fpga, designRev, designRev);
	}
	else if (_state != NeedsFpga) // Let NeedsFpga state remain if already set.
		_state = ConfigError;
}

// Instantiate and initialize legacy drivers (occurs 1 time object instance).
void HDVIBoard::instantiateDrivers(Core::InstrumentTypeInfo&)
{
	UTL_DMDInit();
}

//-----------------------------------------------------------------------
// Initalize the HDVI (may occur multiple times after power-on).
void HDVIBoard::selfInit(Core::HWContext &hwc)
{
	selfReset(hwc);

	if (_state >= Configured) {
		// Make sure the cal data object gets constructed before cal expired
		// checking occurs.
		// Don't want to do it unless the instrument is configured and Fpga is loaded.
		try { // catch the exception in case of bad calData reference and output the error message
			HDVIBoardCalData &caldata(HDVIBoardCalData::reference(getInstrInfo(), Core::InstrCal::READONLY_CAL));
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
void HDVIBoard::selfReset(Core::HWContext &hwc)
{
}

//-----------------------------------------------------------------------
bool HDVIBoard::checkAndClearStatus(Core::TesterBus::ErrorStatus&)
{
	return false;
}

//-----------------------------------------------------------------------
void HDVIBoard::proValidateState(Core::HWContext &hwc, Core::InstrumentConfig::SystemState sstate)
{
}

//-----------------------------------------------------------------------
void HDVIBoard::proStoreStateValues(Core::HWContext &hwc, Core::InstrumentConfig::SystemState sstate)
{
}

//-----------------------------------------------------------------------------
