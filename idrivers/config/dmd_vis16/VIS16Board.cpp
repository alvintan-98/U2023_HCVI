/*************************************************************************\
* (c) Copyright 2010-2011 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Credence.  All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/
#include "VIS16Board.h" // 1st include to assure can compile standalone.
#include "instrument_generic/generic/IdEeprom.h"
#include "cosmlib/string_util/EnvAccess.h"
#include "config/dmd_initMgr/UTLDMDInit.h"
#include "services/CInstrumentManager.h"
#include "VIS16Type.h"
#include "VIS16BoardCalData.h"
#include "XDB/DMD/derived/registers/VIS16.h"

using namespace LTXC;
using Diamond::VIS16Board;

//-----------------------------------------------------------------------------
namespace {
  static const int VIS_CH_OFFSET = 0x8000;

  unsigned int getVisRev(Core::Register &reg, unsigned int revAddr, unsigned int buildAddr) {
    reg.write(revAddr, 0); // Get version build number
    unsigned int rev = reg.read(buildAddr) & 0xFF;
    rev |= reg.read(revAddr) << 8;
    return rev;
  }
}


//-----------------------------------------------------------------------------
VIS16Board::VIS16Board(const Core::InstrumentInfo &iInfo, Core::RegisterBus &rBus, Core::PciDevice &pci, Core::IdEeprom *id) :
	InstrumentModule(iInfo, "VIS16"),
	_IC_1_Fpga(iInfo, getName()+"_IC"),
	_IC_2_Fpga(iInfo, getName()+"_IC"),
	_IC_3_Fpga(iInfo, getName()+"_IC"),
	_IC_4_Fpga(iInfo, getName()+"_IC"),
	_LS_Fpga(iInfo, getName()+"_LS"),
	_myBus(rBus), _brdId(!id?iInfo.getId():id->getId()), _pci(pci), _idEp(id)
{
	registerFpga(_LS_Fpga, true);
	registerFpga(_IC_1_Fpga);
	registerFpga(_IC_2_Fpga);
	registerFpga(_IC_3_Fpga);
	registerFpga(_IC_4_Fpga);

	int pollerMode(Cosmos::EnvAccess::getInt("CPID_STATPOLL_VIS16", 0x01)); // Default is BI only.
	using namespace DMD_VIS16::DMD;
	// HwRegisterStatus items must use atomic register access (non-Page) HW access.
	if (pollerMode & 0x01) // Poll BI
		rBus.registerStatusItem(new Core::HwRegisterStatus(rBus, VIS16_BI::BI_ALARM, 
														   0x00ff, 0, true, "BI::ALARM_FAULT"));
	if (pollerMode & 0x02) // Poll LS
		rBus.registerStatusItem(new Core::HwRegisterStatus(rBus, VIS16_LS::LS_SUPPLY_STATUS,
														   0x007f, 0, true, "LS::POWER_FAULT"));
	if (pollerMode & 0x10) // Poll IC0
		rBus.registerStatusItem(new Core::HwRegisterStatus(rBus, VIS16_IC::IC_READ_ALARM +  0*0x8000,
														   0x000f, 0, true, "IC0::ALARM"));
	if (pollerMode & 0x20) // Poll IC1
		rBus.registerStatusItem(new Core::HwRegisterStatus(rBus, VIS16_IC::IC_READ_ALARM +  4*0x8000,
													   0x000f, 0, true, "IC1::ALARM"));
	if (pollerMode & 0x40) // Poll IC2
		rBus.registerStatusItem(new Core::HwRegisterStatus(rBus, VIS16_IC::IC_READ_ALARM +  8*0x8000,
														   0x000f, 0, true, "IC2::ALARM"));
	if (pollerMode & 0x80) // Poll IC3
		rBus.registerStatusItem(new Core::HwRegisterStatus(rBus, VIS16_IC::IC_READ_ALARM + 12*0x8000,
														   0x000f, 0, true, "IC3::ALARM"));

	CSCInstrumentManager::getIMInstance()->registerPlugin(CSCInstrumentPluginT<CSCVIS16Type>::instance(csc::keInstrumentType_VIS16));
}

//-----------------------------------------------------------------------------
VIS16Board::~VIS16Board()
{
}

//-----------------------------------------------------------------------------
namespace {
}

//-----------------------------------------------------------------------------
void VIS16Board::constructJtagChain(Core::JTagPort &chain)
{
	// Construct the JTag devices on each chain.
        // Flash devices
	new Core::JTagDevice(chain, "LS_IC_FLASH", 1, Core::JTagDevice::getControl("XCF"));
	// Diamond LS
	Core::JTagDevice *ls_jdev = new Core::JTagDevice(chain, "LS", 2, Core::JTagDevice::getControl("XC3S"));
	if(ls_jdev)
		_LS_Fpga.setJTagDevice(*ls_jdev);

	// Diamond IC
	Core::JTagDevice *ic_1_jdev = new Core::JTagDevice(chain, "IC_CH1-4", 3, Core::JTagDevice::getControl("XC3S"));
	Core::JTagDevice *ic_2_jdev = new Core::JTagDevice(chain, "IC_CH5-8", 4, Core::JTagDevice::getControl("XC3S"));
	Core::JTagDevice *ic_3_jdev = new Core::JTagDevice(chain, "IC_CH9-12", 5, Core::JTagDevice::getControl("XC3S"));
	Core::JTagDevice *ic_4_jdev = new Core::JTagDevice(chain, "IC_CH12-16", 6, Core::JTagDevice::getControl("XC3S"));
	if(ic_1_jdev)
		_IC_1_Fpga.setJTagDevice(*ic_1_jdev);
	if(ic_2_jdev)
		_IC_2_Fpga.setJTagDevice(*ic_2_jdev);
	if(ic_3_jdev)
		_IC_3_Fpga.setJTagDevice(*ic_3_jdev);
	if(ic_4_jdev)
		_IC_4_Fpga.setJTagDevice(*ic_4_jdev);

}

//-----------------------------------------------------------------------
void VIS16Board::addTestRegisters(Core::TestSupport::RegisterSet &rset) const
{
	using namespace Core::TestSupport;
	ModuleRegRsrcIter *mItr(new ModuleRegRsrcIter(getInstrTypeInfo(),ModuleRegRsrcIter::ByModule,getName()));
	using namespace DMD_VIS16::DMD;
	rset.insert(RegisterObj(getInstrTypeInfo(), "BI", 0xffffffff, RegisterObj::DiagOnly + RegisterObj::InvertRd, 
							_myBus.getRegisterTable().getReg(VIS16_BI::BI_REG_TEST),
							&_myBus.getRegisterTable().getReg(VIS16_LS::LS_REG_TEST), mItr));
	rset.insert(RegisterObj(getInstrTypeInfo(), "LS", 0x0000ffff, RegisterObj::DiagOnly + RegisterObj::InvertRd, 
							_myBus.getRegisterTable().getReg(VIS16_LS::LS_REG_TEST),
							&_myBus.getRegisterTable().getReg(VIS16_BI::BI_REG_TEST), mItr));

	rset.insert(RegisterObj(getInstrTypeInfo(), "IC0", 0x0000ffff, RegisterObj::DiagOnly + RegisterObj::InvertRd, 
							_myBus.getRegisterTable().getReg(VIS16_IC::IC_REG_TEST),
							&_myBus.getRegisterTable().getReg(VIS16_IC::IC_REG_TEST_4), mItr));
	rset.insert(RegisterObj(getInstrTypeInfo(), "IC1", 0x0000ffff, RegisterObj::DiagOnly + RegisterObj::InvertRd, 
							_myBus.getRegisterTable().getReg(VIS16_IC::IC_REG_TEST_4),
							&_myBus.getRegisterTable().getReg(VIS16_IC::IC_REG_TEST), mItr));
	rset.insert(RegisterObj(getInstrTypeInfo(), "IC2", 0x0000ffff, RegisterObj::DiagOnly + RegisterObj::InvertRd, 
							_myBus.getRegisterTable().getReg(VIS16_IC::IC_REG_TEST_8),
							&_myBus.getRegisterTable().getReg(VIS16_IC::IC_REG_TEST_12), mItr));
	rset.insert(RegisterObj(getInstrTypeInfo(), "IC3", 0x0000ffff, RegisterObj::DiagOnly + RegisterObj::InvertRd, 
							_myBus.getRegisterTable().getReg(VIS16_IC::IC_REG_TEST_12),
							&_myBus.getRegisterTable().getReg(VIS16_IC::IC_REG_TEST_8), mItr));

	rset.insert(RegisterObj(getInstrTypeInfo(), "IC0", 0x00001fff, RegisterObj::BasicTest,
							_myBus.getRegisterTable().getReg(VIS16_IC::IC_RAM_GEN_ADDR_OFS),
							&_myBus.getRegisterTable().getReg(VIS16_IC::IC_RAM_GEN_ADDR_OFS_4), mItr));
	rset.insert(RegisterObj(getInstrTypeInfo(), "IC1", 0x00001fff, RegisterObj::BasicTest, 
							_myBus.getRegisterTable().getReg(VIS16_IC::IC_RAM_GEN_ADDR_OFS_4),
							&_myBus.getRegisterTable().getReg(VIS16_IC::IC_RAM_GEN_ADDR_OFS), mItr));
	rset.insert(RegisterObj(getInstrTypeInfo(), "IC2", 0x00001fff, RegisterObj::BasicTest, 
							_myBus.getRegisterTable().getReg(VIS16_IC::IC_RAM_GEN_ADDR_OFS_8),
							&_myBus.getRegisterTable().getReg(VIS16_IC::IC_RAM_GEN_ADDR_OFS_12), mItr));
	rset.insert(RegisterObj(getInstrTypeInfo(), "IC3", 0x00001fff, RegisterObj::BasicTest, 
							_myBus.getRegisterTable().getReg(VIS16_IC::IC_RAM_GEN_ADDR_OFS_12),
							&_myBus.getRegisterTable().getReg(VIS16_IC::IC_RAM_GEN_ADDR_OFS_8), mItr));

	rset.insert(RegisterObj(getInstrTypeInfo(), "IC0", 0x0000ffff, RegisterObj::BasicTest, 
							_myBus.getRegisterTable().getReg(VIS16_IC::IC_GEN_START_VALUE),
							&_myBus.getRegisterTable().getReg(VIS16_IC::IC_GEN_STOP_VALUE), mItr));
	rset.insert(RegisterObj(getInstrTypeInfo(), "IC0", 0x0000ffff, RegisterObj::BasicTest, 
							_myBus.getRegisterTable().getReg(VIS16_IC::IC_GEN_STOP_VALUE),
							&_myBus.getRegisterTable().getReg(VIS16_IC::IC_GEN_START_VALUE), mItr));
}

//-----------------------------------------------------------------------
namespace {
	using namespace Core::TestSupport;
	class Vis16AddrReg : public BasicMemAddrReg {
		const RegisterObj _rintReg;

		~Vis16AddrReg() {		// Only deletable by destroy method.
		}
	public:
		Vis16AddrReg(const RegisterObj &areg, const RegisterObj &rint, unsigned int msz):
			BasicMemAddrReg(areg, msz), _rintReg(rint) {
		}

		void initForTest(Core::Register &reg, unsigned int addr, bool wflg) const {
			_rintReg.dataWrite(reg, 0);	// Init the ramInit register.
			addr &= _maxSize;
			_addrReg.dataWrite(reg, addr);
		}

	private: // Disallow copies of any kind.
		Vis16AddrReg(const Vis16AddrReg&);
		Vis16AddrReg &operator=(const Vis16AddrReg&);
	};
}

void VIS16Board::addTestHydrants(Core::TestSupport::HydrantSet &hset) const
{
	using namespace Core::TestSupport;
	ModuleRegRsrcIter *mItr(new ModuleRegRsrcIter(getInstrTypeInfo(),ModuleRegRsrcIter::ByModule,getName()));
	using namespace DMD_VIS16::DMD;

	RegisterObj ic0Ptr(getInstrTypeInfo(), "IC0", 0x00001fff, RegisterObj::DoNotTest, 
					   _myBus.getRegisterTable().getReg(VIS16_IC::IC_RAM_ADDR), 0, mItr);
	RegisterObj ic0Rint(getInstrTypeInfo(), "IC0", 0x0000ffff, RegisterObj::DoNotTest, 
						_myBus.getRegisterTable().getReg(VIS16_IC::IC_RAM_DISTRIBUTION), 0, mItr);
	RegisterObj ic0Data(getInstrTypeInfo(), "IC0", 0x0000ffff, RegisterObj::MemoryPort, 
						_myBus.getRegisterTable().getReg(VIS16_IC::IC_RAM_DATA), 0, mItr);
	HydControlReg ic0Hyd(new Vis16AddrReg(ic0Ptr, ic0Rint, 0x1fff));
	hset.insert(TestHydrant("IC0_RAM", ic0Data, ic0Hyd));

	RegisterObj ic1Ptr(getInstrTypeInfo(), "IC1", 0x00001fff, RegisterObj::DoNotTest, 
					   _myBus.getRegisterTable().getReg(VIS16_IC::IC_RAM_ADDR_4), 0, mItr);
	RegisterObj ic1Rint(getInstrTypeInfo(), "IC1", 0x0000ffff, RegisterObj::DoNotTest, 
						_myBus.getRegisterTable().getReg(VIS16_IC::IC_RAM_DISTRIBUTION_4), 0, mItr);
	RegisterObj ic1Data(getInstrTypeInfo(), "IC1", 0x0000ffff, RegisterObj::MemoryPort, 
						_myBus.getRegisterTable().getReg(VIS16_IC::IC_RAM_DATA_4), 0, mItr);
	HydControlReg ic1Hyd(new Vis16AddrReg(ic1Ptr, ic1Rint, 0x1fff));
	hset.insert(TestHydrant("IC1_RAM", ic1Data, ic1Hyd));

	RegisterObj ic2Ptr(getInstrTypeInfo(), "IC2", 0x00001fff, RegisterObj::DoNotTest, 
					   _myBus.getRegisterTable().getReg(VIS16_IC::IC_RAM_ADDR_8), 0, mItr);
	RegisterObj ic2Rint(getInstrTypeInfo(), "IC2", 0x0000ffff, RegisterObj::DoNotTest, 
						_myBus.getRegisterTable().getReg(VIS16_IC::IC_RAM_DISTRIBUTION_8), 0, mItr);
	RegisterObj ic2Data(getInstrTypeInfo(), "IC2", 0x0000ffff, RegisterObj::MemoryPort, 
						_myBus.getRegisterTable().getReg(VIS16_IC::IC_RAM_DATA_8), 0, mItr);
	HydControlReg ic2Hyd(new Vis16AddrReg(ic2Ptr, ic2Rint, 0x1fff));
	hset.insert(TestHydrant("IC2_RAM", ic2Data, ic2Hyd));

	RegisterObj ic3Ptr(getInstrTypeInfo(), "IC3", 0x00001fff, RegisterObj::DoNotTest, 
					   _myBus.getRegisterTable().getReg(VIS16_IC::IC_RAM_ADDR_12), 0, mItr);
	RegisterObj ic3Rint(getInstrTypeInfo(), "IC3", 0x0000ffff, RegisterObj::DoNotTest, 
						_myBus.getRegisterTable().getReg(VIS16_IC::IC_RAM_DISTRIBUTION_12), 0, mItr);
	RegisterObj ic3Data(getInstrTypeInfo(), "IC3", 0x0000ffff, RegisterObj::MemoryPort, 
						_myBus.getRegisterTable().getReg(VIS16_IC::IC_RAM_DATA_12), 0, mItr);
	HydControlReg ic3Hyd(new Vis16AddrReg(ic3Ptr, ic3Rint, 0x1fff));
	hset.insert(TestHydrant("IC3_RAM", ic3Data, ic3Hyd));
}

//-----------------------------------------------------------------------
bool VIS16Board::isAlive(Core::HWContext &hwc, std::ostream *str) const
{
	bool alive(false);
	if (_state >= Instanciated) {
		Core::PciDevice::InvokeToken protBus(hwc, _pci, "Plx8112Protect");
		Core::Register &reg(hwc.getRegister());
		using namespace DMD_VIS16::DMD;
		reg.setRegisterBus(_myBus);
		reg.write(VIS16_LS::LS_REG_TEST, 0x1936); // Overwrite with debug value
		unsigned int hwr1 = reg.read(VIS16_LS::LS_PLD_VER); // Read revision register
		unsigned int dbg1 = reg.read(VIS16_LS::LS_REG_TEST); // Read debug value
		reg.write(VIS16_LS::LS_REG_TEST, 0xa2cf);
		unsigned int hwr2 = reg.read(VIS16_LS::LS_PLD_VER); // Read registers again
		unsigned int dbg2 = reg.read(VIS16_LS::LS_REG_TEST);
		alive = ((hwr1 == hwr2) && 
			 (dbg1 == (~0x1936 & 0xFFFF)) &&
			 (dbg2 == (~0xa2cf & 0xFFFF))); // Make sure everything matches
		if (!alive && (str != 0))
			*str<<std::hex<<"LS("<<hwr1<<","<<hwr2<<","<<dbg1<<","<<dbg2<<") "<<std::dec;
		for (int i = 0;alive && i < 16; i+=4) { // Instrument controller, each FPGA drives 4 channels
			int regOffset = i * VIS_CH_OFFSET;
			reg.write(VIS16_IC::IC_REG_TEST+regOffset, 0x1936); // Overwrite with debug value
			unsigned int hwr1 = reg.read(VIS16_IC::IC_PLD_VER+regOffset); // Read revision register
			unsigned int dbg1 = reg.read(VIS16_IC::IC_REG_TEST+regOffset); // Read debug value
			reg.write(VIS16_IC::IC_REG_TEST+regOffset, 0xa2cf);
			unsigned int hwr2 = reg.read(VIS16_IC::IC_PLD_VER+regOffset); // Read registers again
			unsigned int dbg2 = reg.read(VIS16_IC::IC_REG_TEST+regOffset);
			alive = ((hwr1 == hwr2) && 
					 (dbg1 == (~0x1936 & 0xFFFF)) &&
					 (dbg2 == (~0xa2cf & 0xFFFF))); // Make sure everything matches
			if (!alive && (str != 0))
				*str<<std::hex<<"IC"<<i/4<<"("<<hwr1<<","<<hwr2<<","<<dbg1<<","<<dbg2<<") "<<std::dec;
		}
		alive |= hwc.isSimMode();
	}
	if (str) *str << getStateString(alive);
	return alive;
}

//--------------------------------------------------------------------------
// Finalize the config (occurs 1 time object instance).
void VIS16Board::configFinalize(Core::HWContext &hwc, Core::InstrumentConfig::ConfigMode cmode)
{
	if (_state != Configured) return; // Do no redo other than first time.

	if (isAlive(hwc)) {
		Core::PciDevice::InvokeToken protBus(hwc, _pci, "Plx8112Protect");
		_state = IsAlive; // Set the FPGA Design rev to allow for SW revision checking.
		Core::Register &reg(hwc.getRegister());
		using namespace DMD_VIS16::DMD;
		reg.setRegisterBus(_myBus);
		for (int i = 0;i <= 4;i++) {
		  Core::Fpga &myFpga(*getFpgaList()[i]);
		  unsigned int designRev;
		  if (i == 0)
		    designRev = getVisRev(reg, VIS16_LS::LS_PLD_VER, VIS16_LS::LS_PLD_BUILD);
		  else
		    designRev = getVisRev(reg, 
								  VIS16_IC::IC_PLD_VER   + ((i-1) * 4 * VIS_CH_OFFSET), 
								  VIS16_IC::IC_PLD_BUILD + ((i-1) * 4 * VIS_CH_OFFSET));
		  setFpgaDesignRev(myFpga, designRev, designRev);
		}
		if (cmode >= Core::InstrumentConfig::Load) { // Only when loading FPGA's dynamically
		  reg.write(VIS16_BI::BI_RST, VIS16_BI::BI_RST_BI_RST_INIT_OPT_F); // Force cal EEPROM transfer
		  // Wait up to 400mS for the EEPROM (expect about 12mS).
		  for (int i(0); i < 400; i++) {
			int busy = reg.read(VIS16_BI::BI_RST);
			if ((busy & VIS16_BI::BI_RST_BI_RST_INIT_OPT_F) == 0)
			  break;
			Cosmos::MicroSecDelay::wait(1000);
		  }
		}
	}
	else if (_state != NeedsFpga) // Let NeedsFpga state remain if already set.
		_state = ConfigError;
}

// Instantiate and initialize legacy drivers (occurs 1 time object instance).
void VIS16Board::instantiateDrivers(Core::InstrumentTypeInfo&)
{
	UTL_DMDInit();
}

//-----------------------------------------------------------------------
// Initalize the VIS16 (may occur multiple times after power-on).
void VIS16Board::selfInit(Core::HWContext &hwc)
{
	selfReset(hwc);

	if (_state >= Configured) {
		// Make sure the cal data object gets constructed before cal expired
		// checking occurs.
		// Don't want to do it unless the instrument is configured and Fpga is loaded.
		try { // catch the exception in case of bad calData reference and output the error message
			VIS16BoardCalData &caldata(VIS16BoardCalData::reference(getInstrInfo(), Core::InstrCal::READONLY_CAL));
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
void VIS16Board::selfReset(Core::HWContext &hwc)
{
}

//-----------------------------------------------------------------------
bool VIS16Board::checkAndClearStatus(Core::TesterBus::ErrorStatus&)
{
	return false;
}

//-----------------------------------------------------------------------
void VIS16Board::proValidateState(Core::HWContext &hwc, Core::InstrumentConfig::SystemState sstate)
{
}

//-----------------------------------------------------------------------
void VIS16Board::proStoreStateValues(Core::HWContext &hwc, Core::InstrumentConfig::SystemState sstate)
{
}

//-----------------------------------------------------------------------------
