/*************************************************************************\
* (c) Copyright 2016-2025, Cohu Inc.                                      *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in writing *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.                                     *
*   All Rights Reserved.                                                  *
\*************************************************************************/
#include "CPI3.h" // Assure can compile standalone
#include "config/infrastructures/PhxInfrastruc/databus/CpiRegVerilogSim.h"
#include "testerbus/manager/InstrumentTable.h"
#include "testerbus/manager/TesterBusIf.h"
#include "config/infrastructures/PhxInfrastruc/databus/CpiRegMirror.h"
#include "config/infrastructures/PhxInfrastruc/databus/CpiTestSupport.h"
#include "cosmlib/numeric/EngValue.h"
#include "cosmlib/string_util/OStreamFlags.h"
#include "cosmlib/string_util/EnvAccess.h"
#include "cosmlib/time/CpuTickTime.h"
#include "config/infrastructures/PhxAdaptXInfra/AdaptXPowerIta.h"
#include "config/infrastructures/PhxAdaptXInfra/XSysHugeReg.h"
#include <iomanip>

#define INSTALL_REGTABLE
#include "registers/STEPBUS3.h"
#undef INSTALL_REGTABLE
using namespace LTXC;
using Xseries::CPI3;

//-----------------------------------------------------------------------------
namespace {

	// Register tables for the CPIx only registers.
    static XDB::RegisterTable &seg0Regs() {
        static XDB::RegisterTable *instance = new XDB::RegisterTable("SB3_Seg0", STEPBUS3::SEG0::installRegTable, true);
        return *instance;
    }

    static XDB::RegisterTable &seg1Regs() {
        static XDB::RegisterTable *instance = new XDB::RegisterTable("SB3_Seg1", STEPBUS3::SEG1::installRegTable, true);
        return *instance;
    }

	// Bit defines to be moved into the header file.
	const XDB::REG_MASK_TYPE SEG0_STATL_INT_WCHDOG = 0x00000004;
	const XDB::REG_MASK_TYPE SEG0_STATL_IPIFC_ERR  = 0x00000100;
	const XDB::REG_MASK_TYPE SEG0_STATL_IPFRM_ERR  = 0x00000200;
	const XDB::REG_MASK_TYPE SEG0_STATL_IPLEN_ERR  = 0x00000400;
	const XDB::REG_MASK_TYPE SEG0_STATL_IPPSN_ERR  = 0x00000800;
	const XDB::REG_MASK_TYPE SEG0_STATL_IPTTY_ERR  = 0x00001000;
	const XDB::REG_MASK_TYPE SEG0_STATL_IPBEN_ERR  = 0x00002000;
	const XDB::REG_MASK_TYPE SEG0_STATL_IPENA_STAT = 0x00004000;
	const XDB::REG_MASK_TYPE SEG0_STATL_IPTRG_STAT = 0x00008000;
	const XDB::REG_MASK_TYPE SEG0_STATL_OPCMD_ERR  = 0x00010000;
	const XDB::REG_MASK_TYPE SEG0_STATL_OPARB_ERR  = 0x00020000;
	const XDB::REG_MASK_TYPE SEG0_STATL_OPLEN_ERR  = 0x00040000;
	const XDB::REG_MASK_TYPE SEG0_STATL_OPCRD_ERR  = 0x00080000;
	const XDB::REG_MASK_TYPE SEG0_STATL_OPENA_STAT = 0x00400000;
	const XDB::REG_MASK_TYPE SEG0_STATL_OPTRG_STAT = 0x00800000;

	//---------------------------------------------------------
	// SSB3 Bar1 (seg1) bus is CPI based but allows raw access for debug support.
	class SSB3_Bar1 : public Phoenix::CpiRegBus {
	public:
		SSB3_Bar1(const Core::InstrumentInfo &iInfo, Phoenix::InstrumentPciFabric &pci):
			Phoenix::CpiRegBus(iInfo, 1, pci, seg1Regs()) {}
		~SSB3_Bar1() {}
		void setResource(const Core::Resource&, Core::Register&) { } // No Rsrc usage, directly map funcCode to hwAddr.
		unsigned int mapToHw(unsigned int funcC, Core::RegisterBus::RegException&, Core::Register&, bool) {
			return funcC & 0x3fffffe; }
        void init(Core::HWContext&) {}
        void reset(Core::HWContext&) {}
        void createDataSeqManager(Phoenix::CpiRegBus&) {
            COSMOS_THROW(Cosmos::RuntimeError, 
                         (getName()+"CpiRegBus::createDataSeqManager illegal call for StepBus3 Instrument."), "");
        }
	private: // Disallow copies of any kind.
		SSB3_Bar1(const SSB3_Bar1&);
		SSB3_Bar1 &operator=(const SSB3_Bar1&);
	};
	class SSB3_Mirror1 : public Phoenix::CpiRegMirror {
	public:
		SSB3_Mirror1(const Core::InstrumentInfo &iInfo, Phoenix::InstrumentPciFabric &pci):
			Phoenix::CpiRegMirror(iInfo, 1, pci, seg1Regs()) {}
		~SSB3_Mirror1() {}
		void setResource(const Core::Resource&, Core::Register&) { } // No Rsrc usage, directly map funcCode to hwAddr.
		unsigned int mapToHw(unsigned int funcC, Core::RegisterBus::RegException&, Core::Register&, bool) {
			return funcC & 0x3fffffe; }
        void init(Core::HWContext&) {}
        void reset(Core::HWContext&) {}
        void createDataSeqManager(Phoenix::CpiRegBus&) {
            COSMOS_THROW(Cosmos::RuntimeError, 
                         (getName()+"CpiRegBus::createDataSeqManager illegal call for StepBus3 Instrument."), "");
        }
	private: // Disallow copies of any kind.
		SSB3_Mirror1(const SSB3_Mirror1&);
		SSB3_Mirror1 &operator=(const SSB3_Mirror1&);
	};
	//---------------------------------------------------------
	// BusAccess modules:
	//  Real HW module.
	class HwAccess : public CPI3::BusAccess {
		Phoenix::InstrumentPciFabric &_instrPci;
		Phoenix::CpiRegBus _cpiBus0;
		SSB3_Bar1          _sb3Bus1;
	public:
		HwAccess(const Core::InstrumentInfo &iInfo, Phoenix::InstrumentPciFabric &pci):
			_instrPci(pci),
			_cpiBus0(iInfo,0,_instrPci,seg0Regs()),
			_sb3Bus1(iInfo,_instrPci) {}
		~HwAccess() {}
		Phoenix::InstrumentPciFabric &instrFabric() { return _instrPci; }
		Phoenix::CpiRegBus &cpiBus0() { return _cpiBus0; }
		Phoenix::CpiRegBus &cpiBus1() { return _sb3Bus1; }
	private: // Disallow copies of any kind.
		HwAccess(const HwAccess&);
		HwAccess &operator=(const HwAccess&);
	};
	//---------------------------------------------------------
	// Mirror Simulator Module
	class MirAccess : public CPI3::BusAccess {
		Phoenix::InstrumentPciFabric &_instrPci;
		Phoenix::CpiRegMirror _cpiBus0;
		SSB3_Mirror1          _sb3Bus1;
	public:
		MirAccess(const Core::InstrumentInfo &iInfo, Phoenix::InstrumentPciFabric &pci):
			_instrPci(pci),
			_cpiBus0(iInfo,0,_instrPci,seg0Regs()),
			_sb3Bus1(iInfo,_instrPci) {}
		~MirAccess() {}
		Phoenix::InstrumentPciFabric &instrFabric() { return _instrPci; }
		Phoenix::CpiRegBus &cpiBus0() { return _cpiBus0; }
		Phoenix::CpiRegBus &cpiBus1() { return _sb3Bus1; }
	private: // Disallow copies of any kind.
		MirAccess(const MirAccess&);
		MirAccess &operator=(const MirAccess&);
	};
	//---------------------------------------------------------
	// Verilog Simulator Module
	class VSimAccess : public CPI3::BusAccess {
		Phoenix::VerilogInstrSim           _simFabric;
		Phoenix::VerilogInstrSim::CpiSegment _cpiBus0;
		Phoenix::VerilogInstrSim::CpiSegment _cpiBus1;
	public:
		VSimAccess(const Core::InstrumentInfo &iInfo, 
				   Phoenix::InstrumentPciFabric &pci,
				   Cosmos::CapArea::Pointer cap):
			_simFabric(pci, cap),
			_cpiBus0(_simFabric,0,seg0Regs()),
			_cpiBus1(_simFabric,1,seg1Regs()) {}
		~VSimAccess() {}
		Phoenix::InstrumentPciFabric &instrFabric() { return _simFabric; }
		Phoenix::CpiRegBus &cpiBus0() { return _cpiBus0; }
		Phoenix::CpiRegBus &cpiBus1() { return _cpiBus1; }
	private: // Disallow copies of any kind.
		VSimAccess(const VSimAccess&);
		VSimAccess &operator=(const VSimAccess&);
	};


	//---------------------------------------------------------
	CPI3::BusAccess *determineAccess(const Core::InstrumentInfo &iInfo, 
                                     Phoenix::InstrumentPciFabric &instrPci)
	{
								// Finalize the PCI info config at the earliest possible time.
		instrPci.finalizeConfig(iInfo);

		if (!Core::TesterBusIf().isSimMode()) 
			return new HwAccess(iInfo, instrPci);

		Cosmos::CapArea::Pointer _simCap;
		// Check for Verilog Sim request.
		// if requested, get CapConnect.
		if (_simCap.valid())
			return new VSimAccess(iInfo, instrPci, _simCap);

		// Always return a Mirror Access module if nothing else is available.
		return new MirAccess(iInfo, instrPci);
	}
	//---------------------------------------------------------	
}

//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
CPI3::CPI3(const Core::InstrumentInfo &iInfo, Phoenix::InstrumentPciFabric &instrPci, Core::RegisterBus& bigBus):
	InstrumentBusSM(iInfo, "SB3"),
	_busAccess(determineAccess(iInfo, instrPci)),
	_segBus0(_busAccess->cpiBus0().registerToBusManager()),
	_segBus1(_busAccess->cpiBus1().registerToBusManager()),
	_bigBus(bigBus),
	_pciCfgBus(instrPci.getCpiDevice(), "CpiCfgBus"),
	_i2cPort0(_serialMutex, 0, "CpiId", _segBus1),
	_i2cPort1(_serialMutex, 1, "CpiB1", _segBus1),
	_i2cPort2(_serialMutex, 2, "CpiB2", _segBus1),
	_spiPort0(_serialMutex, 0, "Spi0", _segBus1),
	_spiPort1(_serialMutex, 1, "Spi1", _segBus1),
	_spiPort2(_serialMutex, 2, "Spi2", _segBus1),
	_jtagMaster(iInfo, "Master", _serialMutex),
	_jtagPort0(_jtagMaster, 1, "JTag0", _segBus1),
	_jtagPort1(_jtagMaster, 2, "JTag1", _segBus1),
	_codeFlash(iInfo, "CodeFlash", instrPci.getCpiLoadPort().getSpiBus(), 0x1000000, 256, 5),
	_i2c_bus1(_serialMutex, Xseries::EEPROM_REG, "XsId", bigBus),
	_idI2C_Eeprom(iInfo, (iInfo.getName()+"_IdEeprom").c_str(), _i2c_bus1, 0, 2048, Core::I2C_Bus::S100k),
	_idSection(new Core::EepromSection(_idI2C_Eeprom, "XseriesId", 0, 256)),
	_idTranslator(_idSection, iInfo.getId()),
	_cpiFpga(iInfo, "SB3", _codeFlash, instrPci.getCpiLoadPort()),
	_emptyEventLink(iInfo)
{
	// Register all our buses.  Assure tables are filled in proper order.
	_regBuses.push_back(&_segBus0);
	_regBuses.push_back(&_segBus1);
	_regBuses.push_back(&_bigBus);
	_regBuses.push_back(&_pciCfgBus.registerToBusManager());
	_i2cBuses.push_back(&_i2cPort0);
	_i2cBuses.push_back(&_i2cPort1);
	_i2cBuses.push_back(&_i2cPort2);
	_jtagPorts.push_back(&_jtagPort0);
	_jtagPorts.push_back(&_jtagPort1);

	// Only register the available Spi ports (devices) we do not use.
	//  These are allocated (extracted) by other sections of the instrument.
	_availSpi.push_back(&_spiPort1);
	_availSpi.push_back(&_spiPort2);

	registerFpga(_cpiFpga); // Register our Fpga to our module.

	// Create/register general eeprom sections the Instrument.

	//Fill in the CPId JTag device/chain setup.
	_cpiFpga.setJTagDevice(*new Core::JTagDevice(_jtagPort0, _cpiFpga.getName(), 1, 
												 Core::JTagDevice::getControl("EP2AGX")));
	// Create DataSequencer object
	//_busAccess->cpiBus1().createDataSeqManager(_busAccess->cpiBus0()); // We need bus0 to write and read seg0 registers

	// Register our mirrored status bits.
	// ** BITS that are not registered are DISABLED from mirroring. 
	//  This assures only requested information is mirrored (which consumes bandwidth).
	//  NOTE: This needs to include Driver level interuptable (DMA) status.
	{
		using namespace STEPBUS3::SEG0::SB3;
		//_busAccess->cpiBus0().registerStatusItem(LTXC::Phoenix::CpiSeg0_Mirror::TOUT_STAT,  Core::HwStatus::Error, SEG0_STATL, SEG0_STATL_TOUT_STAT, 0,true);
		_busAccess->cpiBus0().registerStatusItem(LTXC::Phoenix::CpiSeg0_Mirror::INT_WCHDOG, Core::HwStatus::Error, SEG0_STATL, SEG0_STATL_INT_WCHDOG,0,true);
		_busAccess->cpiBus0().registerStatusItem(LTXC::Phoenix::CpiSeg0_Mirror::IPIFC_ERR,  Core::HwStatus::Error, SEG0_STATL, SEG0_STATL_IPIFC_ERR, 0,true);
		_busAccess->cpiBus0().registerStatusItem(LTXC::Phoenix::CpiSeg0_Mirror::IPFRM_ERR,  Core::HwStatus::Error, SEG0_STATL, SEG0_STATL_IPFRM_ERR, 0,true);
		_busAccess->cpiBus0().registerStatusItem(LTXC::Phoenix::CpiSeg0_Mirror::IPLEN_ERR,  Core::HwStatus::Error, SEG0_STATL, SEG0_STATL_IPLEN_ERR, 0,true);
		_busAccess->cpiBus0().registerStatusItem(LTXC::Phoenix::CpiSeg0_Mirror::IPPSN_ERR,  Core::HwStatus::Error, SEG0_STATL, SEG0_STATL_IPPSN_ERR, 0,true);
		_busAccess->cpiBus0().registerStatusItem(LTXC::Phoenix::CpiSeg0_Mirror::IPTTY_ERR,  Core::HwStatus::Error, SEG0_STATL, SEG0_STATL_IPTTY_ERR, 0,true);
		_busAccess->cpiBus0().registerStatusItem(LTXC::Phoenix::CpiSeg0_Mirror::IPBEN_ERR,  Core::HwStatus::Error, SEG0_STATL, SEG0_STATL_IPBEN_ERR, 0,true); 
		_busAccess->cpiBus0().registerStatusItem(LTXC::Phoenix::CpiSeg0_Mirror::IPENA_STAT, Core::HwStatus::Info,  SEG0_STATL, SEG0_STATL_IPENA_STAT,0,true);
		_busAccess->cpiBus0().registerStatusItem(LTXC::Phoenix::CpiSeg0_Mirror::IPTRG_STAT, Core::HwStatus::Info,  SEG0_STATL, SEG0_STATL_IPTRG_STAT,0,true);
		_busAccess->cpiBus0().registerStatusItem(LTXC::Phoenix::CpiSeg0_Mirror::OPCMD_ERR,  Core::HwStatus::Error, SEG0_STATL, SEG0_STATL_OPCMD_ERR, 0,true); 
		_busAccess->cpiBus0().registerStatusItem(LTXC::Phoenix::CpiSeg0_Mirror::OPARB_ERR,  Core::HwStatus::Error, SEG0_STATL, SEG0_STATL_OPARB_ERR, 0,true);
		_busAccess->cpiBus0().registerStatusItem(LTXC::Phoenix::CpiSeg0_Mirror::OPLEN_ERR,  Core::HwStatus::Error, SEG0_STATL, SEG0_STATL_OPLEN_ERR, 0,true);
		_busAccess->cpiBus0().registerStatusItem(LTXC::Phoenix::CpiSeg0_Mirror::OPCRD_ERR,  Core::HwStatus::Error, SEG0_STATL, SEG0_STATL_OPCRD_ERR, 0,true);
		_busAccess->cpiBus0().registerStatusItem(LTXC::Phoenix::CpiSeg0_Mirror::OPENA_STAT, Core::HwStatus::Info,  SEG0_STATL, SEG0_STATL_OPENA_STAT,0,true);
		_busAccess->cpiBus0().registerStatusItem(LTXC::Phoenix::CpiSeg0_Mirror::OPTRG_STAT, Core::HwStatus::Info,  SEG0_STATL, SEG0_STATL_OPTRG_STAT,0,true);

	}
	{
		using namespace STEPBUS3::SEG1::SB3;
		_busAccess->cpiBus1().registerStatusItem(LTXC::Phoenix::CpiSegX_Mirror::DMA_ERR,  Core::HwStatus::Error, SEG_STATL, SEG_STATL_DMA_ERR, 0,true);
		_busAccess->cpiBus1().registerStatusItem(LTXC::Phoenix::CpiSegX_Mirror::DMA_BUSY, Core::HwStatus::Busy,  SEG_STATL, SEG_STATL_DMA_BUSY,0,true);
		_busAccess->cpiBus1().registerStatusItem(LTXC::Phoenix::CpiSegX_Mirror::SEG_ERR,  Core::HwStatus::Error, SEG_STATL, SEG_STATL_SEG_ERR, 0,true);
		_busAccess->cpiBus1().registerStatusItem(LTXC::Phoenix::CpiSegX_Mirror::SGB_OFF,  Core::HwStatus::Error, SEG_STATL, SEG_STATL_SGB_OFF, 0,true);
		_busAccess->cpiBus1().registerStatusItem(LTXC::Phoenix::CpiSegX_Mirror::DAC_NZ,   Core::HwStatus::Busy,  SEG_STATL, SEG_STATL_DAC_NZ,  0,true);
	}
}

CPI3::~CPI3()
{
	delete _busAccess;
}
//---------------------------------------------------------------------------
void CPI3::instantiateDrivers(Core::InstrumentTypeInfo &tInfo)
{ // Instantiate our instrument TYPE ITA drivers. 
	new LTXC::Phoenix::AdaptXPower(tInfo);		// Our Power control interface
}

Core::Eeprom &CPI3::calDataStore()
{
	return Core::Eeprom::getNullEeprom();
}

Core::InstrumentHistory &CPI3::instrHistory()
{
	return Core::InstrumentHistory::getNullHistory();
}

//---------------------------------------------------------------------------
bool CPI3::isAlive(Core::HWContext &hwc, std::ostream *str) const
{
	bool alive(false);
	if (_state >= Instanciated) {
		Core::Register &reg(hwc.getRegister());
		using namespace STEPBUS3::SEG0; // Set to Segment0 access.
		reg.setRegisterBus(_segBus0);
		reg.write(SB3::SEG_DIAG, 0x1936);
		unsigned int hwr1 = reg.read(SB3::FPGA_REV);
		unsigned int dbg1 = reg.read(SB3::SEG_DIAG);
		reg.write(SB3::SEG_DIAG, 0xa73f);
		unsigned int hwr2 = reg.read(SB3::FPGA_REV);
		unsigned int dbg2 = reg.read(SB3::SEG_DIAG);
		alive = ((hwr1 == hwr2) && 
				 ((dbg1 & 0xffff) == 0x1936) &&
				 ((dbg2 & 0xffff) == 0xa73f));
		alive |= hwc.isSimMode();
	}
	if (str) *str << getStateString(alive);
	return alive;
}

double CPI3::getTemp(Core::HWContext &hwc, bool hot) const
{
	return getSensorMgr().read((hot) ? 0 : 1, hwc);
}

Core::IdEeprom *CPI3::findIdEeprom()
{
	return &_idTranslator;
}

Core::Eeprom *CPI3::findEeprom(const std::string &name, std::string *nameList)
{
	Cosmos::Token tok(name.c_str());
	if (tok == "Code")    return &_codeFlash;
	if (tok == "Id")      return &_idI2C_Eeprom;
	if (nameList && name.empty()) *nameList = "Code,Id";
	return 0; 
}

//----------------------------------------------------------------------
void CPI3::displayExtra(Core::HWContext &hwc, std::ostream &str, 
							  Core::ConfigDisplay::Flags flgs, const std::string &offs) const
{
	if (flgs & Core::ConfigDisplay::Extra) {
		_busAccess->instrFabric().displayConfig(str, true, offs);
		_jtagMaster.displayConfig(hwc, str, flgs, offs);
	}
}

//----------------------------------------------------------------------
Phoenix::InstrumentPciFabric &CPI3::getPciFabric()
{
	return _busAccess->instrFabric();
}


void CPI3::getThreadableRsrcTable(Core::InstrumentBase::ThreadableRsrcTable &tTbl)
{ // CPI3 supports only 1 thread to match Xseries setup
    tTbl.push_back(getInstrInfo().getRsrcId().getMask());
}


bool CPI3::validId(Core::HWContext &hwc)
{ 
	if (hwc.isSimMode()) return true;
	if (_state == NonExistent) return false; // Nonexistent cannot be brought back to life.
	if (!isAlive(hwc)) { // not responsive, 
		bool regOk(false);
		if (_state != Instanciated) {
			// If we are not a fresh instanciation, refresh driver (which re-probes/sets-up Pci devices).
			powerOnReset(hwc);
			hwc.usDelay().wait();
			regOk = isAlive(hwc);
		}
		if (!regOk) {
			_state = NeedsFpga;	// Cannot talk to CPI, it needs to be reloaded.
			return false;
		}
	}
	_state = IsAlive; // CPId module is alive.
	// Reg access ok, check for Eeprom existence.
	return true;
}

void CPI3::initBus(const Cosmos::BitMask &msk)
{
}

void CPI3::finalizeConstruction()
{
	_jtagMaster.configure(); // Configure JTag (without HW access).
}

void CPI3::validateSB3(Core::HWContext &hwc)
{
	_jtagMaster.validatePorts(hwc); // Validate jtag chains to allow FPGA setup.

	Core::Register &reg(hwc.getRegister());
	reg.setRegisterBus(_segBus1);
}

void CPI3::busInit()
{
	// fill in label
	Cosmos::BitMask slot;
	slot += getInstrInfo().getSlotId();
	Core::TesterBus::InstrumentTable::getInstrumentTable().setLabel("PHX", slot);
	Core::TesterBus::InstrumentTable::getInstrumentTable().setLabel("Xseries", slot);
}

//-----------------------------------------------------------------------
void CPI3::powerOnReset(Core::HWContext &hwc)
{
	Core::Register &reg(hwc.getRegister());
	using namespace STEPBUS3::SEG0::SB3; // Set to Segment0 access.
	reg.setRegisterBus(_segBus0);
	reg.read(CKR_RST); // Read before to assure reset is processed next. ** Cannot read after until delay is processed.
	reg.write(CKR_RST, CKR_RST_LCL_RST | CKR_RST_GLBL_RST); // Hard reset internal CPI / external board.
	Cosmos::MicroSecDelay::wait(50); // Wait 50us before any read/writes to CPI
	getPciFabric().getCpiDevice().reloadPwrOnState(hwc); // Refresh internal Cpi data.
	hwc.usDelay() |= 100000;	// Wait 100ms for reset to settle out.
}

//-----------------------------------------------------------------------
void CPI3::configInitialize(Core::HWContext &hwc, Core::InstrumentConfig::ConfigMode cmode)
{
	if (cmode >= Load)
		disablePoller(hwc);	// Assure poller is disabled prior to loading FPGA's

	InstrumentBusSM::configInitialize(hwc, cmode);
}

// Finalize the config (occurs 1 time object instance & after powerOnReset).
void CPI3::configFinalize(Core::HWContext &hwc, Core::InstrumentConfig::ConfigMode cmode)
{
	if (_state == Configured) {
		Core::Register &reg(hwc.getRegister());
		{
			using namespace STEPBUS3::SEG0::SB3; // Set to Segment0 access.
			reg.setRegisterBus(_segBus0);

			// Reset must be done coherently across all boards when CPI is reloaded.
			//  This is handled with cmiServer / powerOnReset control.

			reg.write(ITR_CTL, (ITR_CTL_CLR_ERR | ITR_CTL_CLR_ERR_WE));
			reg.write(IPP_PKT_ERR, (IPP_PKT_ERR_BYTE |
									IPP_PKT_ERR_TYPE |
									IPP_PKT_ERR_POIS |
									IPP_PKT_ERR_LEN  |
									IPP_PKT_ERR_FRM  |
									IPP_PKT_ERR_PCIE));
			reg.write(OPA_PKT_ERR, (OPA_PKT_ERR_CRED |
									OPA_PKT_ERR_LEN  |
									OPA_PKT_ERR_ARB  |
									OPA_PKT_ERR_CMD));
		}
		{ // Switch to SegBus1 to initialize error latches and XCAGE slot
			using namespace STEPBUS3::SEG1::SB3;
			reg.setRegisterBus(_segBus1);
			reg.write(SBUS_STAT, (SBUS_STAT_SB_OFF  |
								  SBUS_STAT_SB_TO  |
								  SBUS_STAT_P0_TO));
		}
		InstrumentBusSM::configFinalize(hwc, cmode);

		if (_state == IsAlive) { // Set the FPGA Design rev to allow for SW revision checking.
			using namespace STEPBUS3::SEG0; // Set to Segment0 access.
			Core::Register &reg(hwc.getRegister());
			reg.setRegisterBus(_segBus0);
			unsigned int designRev(reg.read(SB3::FPGA_REV));
			unsigned int   pureRev(designRev & (SB3::FPGA_REV_MAJOR | SB3::FPGA_REV_MINOR));
			setFpgaDesignRev(_cpiFpga, designRev, pureRev);

			getSensorMgr().registerSensors(hwc, *this);
            _cpiFpga.updateOTPName(hwc); // Assure the CPI type name is valid to support bad-image recovery.


            if (Cosmos::EnvAccess::getInt("XCONFIG_BIGBUS_SPEED_CHECK",0)) {
                using namespace STEPBUS3::SEG0; // Set to Segment0 access.
                reg.setRegisterBus(_segBus0);
                reg.write(SB3::SEG_DIAG, 0x1936);
                Cosmos::CpuTickTime sT0_0;
                unsigned int hwr01 = reg.read(SB3::FPGA_REV);
                Cosmos::CpuTickTime sT0_1;
                unsigned int dbg01 = reg.read(SB3::SEG_DIAG);
                Cosmos::CpuTickTime sT0_2;
                reg.write(SB3::SEG_DIAG, 0xa73f);
                unsigned int hwr02 = reg.read(SB3::FPGA_REV);
                Cosmos::CpuTickTime sT0_3;
                unsigned int dbg02 = reg.read(SB3::SEG_DIAG);
                Cosmos::CpuTickTime sT0_4;

                reg.setRegisterBus(_segBus1);
                reg.write(SB3::SEG_DIAG, 0x1936);
                Cosmos::CpuTickTime sT1_0;
                unsigned int hwr11 = reg.read(SB3::SEG0_CTL);
                Cosmos::CpuTickTime sT1_1;
                unsigned int dbg11 = reg.read(SB3::SEG_DIAG);
                Cosmos::CpuTickTime sT1_2;
                reg.write(SB3::SEG_DIAG, 0xa73f);
                unsigned int hwr12 = reg.read(SB3::SEG0_CTL);
                Cosmos::CpuTickTime sT1_3;
                unsigned int dbg12 = reg.read(SB3::SEG_DIAG);
                Cosmos::CpuTickTime sT1_4;
                std::cout<<"SB3 Seg0/1 speed to SEG_DIAG/FPGA_REV:"
                         <<"\n "<<Cosmos::SecondsValue(sT0_1.time(sT0_0))
                         <<","<<Cosmos::SecondsValue(sT0_2.time(sT0_1))
                         <<","<<Cosmos::SecondsValue(sT0_3.time(sT0_2))
                         <<","<<Cosmos::SecondsValue(sT0_4.time(sT0_3))
                         <<" ReadVals:"<<std::hex<<hwr01<<" "<<hwr02<<" "<<dbg01<<" "<<dbg02<<std::dec
                         <<"\n "<<Cosmos::SecondsValue(sT1_1.time(sT1_0))
                         <<","<<Cosmos::SecondsValue(sT1_2.time(sT1_1))
                         <<","<<Cosmos::SecondsValue(sT1_3.time(sT1_2))
                         <<","<<Cosmos::SecondsValue(sT1_4.time(sT1_3))
                         <<" ReadVals:"<<std::hex<<hwr11<<" "<<hwr12<<" "<<dbg11<<" "<<dbg12<<std::dec
                         <<std::endl;
            }
		}
	}
}

void CPI3::disablePoller(Core::HWContext &hwc)
{
	Core::HwAccess s0Reg;
	s0Reg.setRegisterBus(_segBus0);
	Core::Register &reg(hwc.getRegister());
	reg.setRegisterBus(_segBus0);
	_busAccess->cpiBus0().setupStatusPoller(false, reg, s0Reg, 0);
	reg.setRegisterBus(_segBus1);
	_busAccess->cpiBus1().setupStatusPoller(false, reg, s0Reg, 0);
	LTXC::Phoenix::XSysHugeReg::initRsrcTbls();
}

void CPI3::initializeMirror(Core::HWContext &hwc, bool instReady)
{
	Core::HwAccess s0Reg;
	s0Reg.setRegisterBus(_segBus0);
	Core::Register &reg(hwc.getRegister());
	reg.setRegisterBus(_segBus0);
	bool enabled(_busAccess->cpiBus0().setupStatusPoller(true, reg, s0Reg, 0));
	reg.setRegisterBus(_segBus1);
	_busAccess->cpiBus1().setupStatusPoller(enabled, reg, s0Reg, instReady);
	LTXC::Phoenix::XSysHugeReg::initRsrcTbls();
}

//-----------------------------------------------------------------------
// Initalize the CPId (may occur multiple times after power-on).
void CPI3::selfInit(Core::HWContext &hwc)
{
	selfReset(hwc);
	_busAccess->cpiBus0().init(hwc);
	_busAccess->cpiBus1().init(hwc);
}

// Reset from any condition.
void CPI3::selfReset(Core::HWContext &hwc)
{
	_busAccess->cpiBus0().reset(hwc);
	_busAccess->cpiBus1().reset(hwc);
}

bool CPI3::checkAndClearStatus(Core::TesterBus::ErrorStatus &estat)
{
	// Handle CPIx related errors.  PCI is already handled by the THCTL-PciFabric module.
	bool err(false);
	std::stringstream errMsg;

	union {
		unsigned int w[2];
		Cosmos::ulong64 q;
	} stat0, stat1;

	Core::HWContext hwc;
	Core::Register &reg(hwc.getRegister());
	if (reg.isSimMode()) return err;
	{
		using namespace STEPBUS3::SEG0::SB3; // Set to Segment0 access.
		reg.setRegisterBus(_segBus0);
		unsigned int ictl(reg.read(ITR_CTL));
		if ((ictl & ITR_CTL_MIR_EN) == 0) { 
			err = true; estat.insertError(getSlotId(), 0x40000010, "Mirroring disabled"); 
			stat0.w[0] = reg.read(SEG0_STATL); // Mirroring disabled, read the status directly.
			stat0.w[1] = reg.read(SEG0_STATU);
			stat1.w[0] = reg.read(SEG_STATL_S1); // Read the seg1/2 status via Seg0 (will not block).
			stat1.w[1] = reg.read(SEG_STATU_S1);
		}
		else { // Mirroring enabled, simply read the mirrored data.
			stat0.q = _busAccess->cpiBus0().getMirroredStatus();
			stat1.q = _busAccess->cpiBus1().getMirroredStatus();
		}

		// Process Seg0 error status.
		if ((stat0.w[0] & (/*SEG0_STATL_TOUT_STAT  |*/
													   SEG0_STATL_INT_WCHDOG |
													   SEG0_STATL_IPIFC_ERR  |
													   SEG0_STATL_IPFRM_ERR  |
													   SEG0_STATL_IPLEN_ERR  |
													   SEG0_STATL_IPPSN_ERR  |
													   SEG0_STATL_IPTTY_ERR  |
													   SEG0_STATL_IPBEN_ERR  |
													   SEG0_STATL_OPCMD_ERR  |
													   SEG0_STATL_OPARB_ERR  |
													   SEG0_STATL_OPLEN_ERR  |
													   SEG0_STATL_OPCRD_ERR
					                                          )
                   )) {
			std::stringstream detail;
			detail<<"Seg0Err(0x"<<std::hex<<stat0.q<<std::dec<<"):";
			if (stat0.w[0] /*& SEG0_STATL_TOUT_STAT*/) {
				detail<<" Timeout";
				//reg.write(SEG0_STATL, SEG0_STATL_TOUT_STAT);
			}
			if (stat0.w[0] & SEG0_STATL_INT_WCHDOG) {
				unsigned int sstat = reg.read(ITR_CTL);
				detail<<" Interupt Swarm detected, setup=0x"<<std::hex<<sstat<<std::dec;
				reg.write(ITR_CTL, (ITR_CTL_CLR_ERR | ITR_CTL_CLR_ERR_WE));
			}
			if (stat0.w[0] & (SEG0_STATL_IPIFC_ERR  |
							  SEG0_STATL_IPFRM_ERR  |
							  SEG0_STATL_IPLEN_ERR  |
							  SEG0_STATL_IPPSN_ERR  |
							  SEG0_STATL_IPTTY_ERR  |
							  SEG0_STATL_IPBEN_ERR)) {
				detail<<" IPP-PCIe(";
				if (stat0.w[0] & SEG0_STATL_IPIFC_ERR) detail<<" Interface";
				if (stat0.w[0] & SEG0_STATL_IPFRM_ERR) detail<<" Frame";
				if (stat0.w[0] & SEG0_STATL_IPLEN_ERR) detail<<" Lenght";
				if (stat0.w[0] & SEG0_STATL_IPPSN_ERR) detail<<" Poisoned";
				if (stat0.w[0] & SEG0_STATL_IPTTY_ERR) detail<<" TransType";
				if (stat0.w[0] & SEG0_STATL_IPBEN_ERR) detail<<" ByteEn";
				reg.write(IPP_PKT_ERR, ((stat0.w[0]/SEG0_STATL_IPIFC_ERR) & 0x3f));
				detail<<" )";
			}
			if (stat0.w[0] & (SEG0_STATL_OPCMD_ERR  |
							  SEG0_STATL_OPARB_ERR  |
							  SEG0_STATL_OPLEN_ERR  |
							  SEG0_STATL_OPCRD_ERR)) {
				detail<<"OPP(";
				if (stat0.w[0] & SEG0_STATL_OPCMD_ERR) detail<<" BadCmd";
				if (stat0.w[0] & SEG0_STATL_OPARB_ERR) detail<<" Arb";
				if (stat0.w[0] & SEG0_STATL_OPLEN_ERR) detail<<" Length";
				if (stat0.w[0] & SEG0_STATL_OPCRD_ERR) detail<<" PCIe Credit";
				reg.write(OPA_PKT_ERR, ((stat0.w[0]/SEG0_STATL_OPCMD_ERR) & 0xf));
				detail<<" )";
			}
			err = true; estat.insertError(getSlotId(), 0x40000010, detail.str());
		}
	}
	{
		using namespace STEPBUS3::SEG1::SB3;
		// Process Seg1 error status.
		if (stat1.w[0] & (SEG_STATL_DMA_ERR | 
						  SEG_STATL_SEG_ERR | 
						  SEG_STATL_SGB_OFF 
				 )) {
			std::stringstream detail;
			detail<<"Seg1Err(0x"<<std::hex<<stat1.q<<std::dec<<"):";
			reg.setRegisterBus(_segBus1); // Switch to SegBus1 to get detail / clear eror.
			if (stat1.w[0] & (SEG_STATL_SEG_ERR |
							  SEG_STATL_SGB_OFF)) {
				unsigned int sstat = reg.read(SBUS_STAT);
				detail<<" SBus=0x"<<std::hex<<sstat<<std::dec<<"(";
				if (sstat & SBUS_STAT_P0_TO) detail<<" P0TO";
				if (sstat & SBUS_STAT_RD_TO) detail<<" RDTO";
				if ((stat1.w[0] & SEG_STATL_SEG_ERR) &&
					!(sstat & (SBUS_STAT_P0_TO | 
							   SBUS_STAT_RD_TO))) detail<<" Seg-ERR";
				if (sstat & SBUS_STAT_SB_TO) detail<<" SBTO";
				if (sstat & SBUS_STAT_SB_OFF) detail<<" SBOFF";
				else if (stat1.w[0] & SEG_STATL_SGB_OFF) detail<<" SBus-OFF";
				detail<<" )";
				reg.write(SBUS_STAT, (SBUS_STAT_SB_TO |
									  SBUS_STAT_P0_TO |
									  SBUS_STAT_RD_TO | 
									  SBUS_STAT_SB_OFF));
			}
			if (stat1.w[0] & SEG_STATL_DMA_ERR) {
				// Simply report status, dma handler needs to clear errors.
				unsigned int sstat = reg.read(DMA_CSR);
				detail<<" DMA=0x"<<std::hex<<sstat<<std::dec;
			}
			err = true; estat.insertError(getSlotId(), 0x40000010, detail.str());
		}
	}
	Core::PciDevice::ErrorMask emask;
	std::string estr;
	if ((emask = getPciFabric().getCpiDevice().hasError(&estr,true)) != 0) {
		std::stringstream msg; msg<<"CPIx-PciErrs="<<estr; 
		err = true; estat.insertError(getSlotId(), emask, msg.str()); estr =""; 
	}

	return err;
}

//--------------------------------------------------------------------------------------
void CPI3::addTestRegisters(Core::TestSupport::RegisterSet &rset) const
{
    Core::TestSupport::RegRsrcIter s0Itr(new Core::TestSupport::BusInstrIter(getInstrTypeInfo(), _segBus0.getName(false)));
    Core::TestSupport::RegRsrcIter s1Itr(new Core::TestSupport::BusInstrIter(getInstrTypeInfo(), _segBus1.getName(false)));

	using Core::TestSupport::RegisterObj;
	using namespace STEPBUS3;

	// SegBus0
	rset.insert(RegisterObj(getInstrTypeInfo(), "CPI_Seg0", 0xffffffff, RegisterObj::BasicTest, 
							 _segBus0.getRegisterTable().getReg(SEG0::SB3::OPA_LOG_MSK3),
							 &_segBus0.getRegisterTable().getReg(SEG0::SB3::OPA_LOG_CMP3), s0Itr));
	rset.insert(RegisterObj(getInstrTypeInfo(), "CPI_Seg0", 0xffffffff, RegisterObj::BasicTest, 
							 _segBus0.getRegisterTable().getReg(SEG0::SB3::OPA_LOG_CMP3),
							 &_segBus0.getRegisterTable().getReg(SEG0::SB3::OPA_LOG_MSK3), s0Itr));

	// SegBus1
	rset.insert(RegisterObj(getInstrTypeInfo(), "CPI_SegIf", 0xffffffff, RegisterObj::BasicTest, 
							_segBus1.getRegisterTable().getReg(SEG1::SB3::JTAG_RD0),
							&_segBus1.getRegisterTable().getReg(SEG1::SB3::JTAG_RD1), s1Itr));

	// add in the ErrorSync register using a Write SEG_STATL=1.
	rset.insert(RegisterObj(getInstrTypeInfo(), "CPI_SegIf", 0x0000001, RegisterObj::WrErrSync, 
							_segBus1.getRegisterTable().getReg(SEG1::SB3::SEG_STATL)));
}

void CPI3::addTestHydrants(Core::TestSupport::HydrantSet &hset) const
{
    Core::TestSupport::RegRsrcIter s1Itr(new Core::TestSupport::BusInstrIter(getInstrTypeInfo(), _segBus1.getName(false)));
	using namespace Core::TestSupport;
	using namespace STEPBUS3;

	RegisterObj lfsrDat(getInstrTypeInfo(), "CPI_SegIf", 
						SEG1::SB3::SEG_LFSR_SEED, RegisterObj::MemoryPort, 
						_segBus1.getRegisterTable().getReg(SEG1::SB3::SEG_LFSR), 0, s1Itr);
	RegisterObj lfsrCsr(getInstrTypeInfo(), "CPI_SegIf", 0, 
						RegisterObj::AddrPointer+RegisterObj::DoNotTest,
						_segBus1.getRegisterTable().getReg(SEG1::SB3::SBUS_STAT), 0, s1Itr);
	HydControlReg lfsrHyd(new Phoenix::TestSupport::CpiLfsrHydCtrlReg(lfsrDat, lfsrCsr, SEG1::SB3::SBUS_STAT_LFSR_ERR));
	hset.insert(TestHydrant("CPI_LFSR", lfsrDat, lfsrHyd));
}

Core::RegisterBus &CPI3::getAssignedRegBus(int rsrcNum) 
{ 
    return _bigBus; // All our resources point to the BigBus
}

//-----------------------------------------------------------------------
void CPI3::print(std::ostream &str) const
{
	if(Cosmos::OStreamFlags::isXml(str))
		str <<"<BusSM name='"<<getName()<<"'>" 
			<< "<Rsrc>0x"<<std::hex<<getBaseRsrc()<<std::dec<<"</Rsrc>"
			<<getId()
			<<"</BusSM>";
	else
		str <<"BusSM:"<<getName()<<":: Rsrc 0x"<<std::hex<<std::setfill('0')
			<<std::setw(4)<<getBaseRsrc()
			<<std::dec<<std::setfill(' ') 
			<<", "<<getId()
			;
}

//-----------------------------------------------------------------------
