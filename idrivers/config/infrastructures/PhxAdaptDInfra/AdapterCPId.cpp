/*************************************************************************\
* (c) Copyright 2010-2025, Cohu Inc.                                      *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in writing *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.                                     *
*   All Rights Reserved.                                                  *
\*************************************************************************/
#include "AdapterCPId.h" // 1st include to assure can compile standalone
#include "config/infrastructures/PhxAdaptDInfra/DmdRegisterDirector.h"
#include "instrument_generic/generic/Instrument.h"
#include "testerbus/manager/InstrumentTable.h"
#include "testerbus/manager/TesterBusIf.h"
#include "config/infrastructures/PhxInfrastruc/databus/CpiRegMirror.h"
#include "config/infrastructures/PhxInfrastruc/databus/CpiRegVerilogSim.h"
#include "config/infrastructures/PhxInfrastruc/databus/CpiTestSupport.h"
#include "cosmlib/string_util/OStreamFlags.h"
#include "AdaptDPowerIta.h"
#include <iomanip>

// This is the only place that should be installing the D-Adapter registerTable.
#define INSTALL_REGTABLE 1
#include "registers/PHX_DADAPTER.h"
#undef INSTALL_REGTABLE

using namespace LTXC;
using Phoenix::AdapterCPId;


// Register tables for the CPId only registers.

static XDB::RegisterTable &seg0Regs()
{
	static XDB::RegisterTable *instance = new XDB::RegisterTable("CPID_Seg0", PHX_DADAPTER::SEG0::installRegTable);

	return *instance;
}

static XDB::RegisterTable &seg1Regs()
{
	static XDB::RegisterTable *instance = new XDB::RegisterTable("CPID_Seg1", PHX_DADAPTER::SEG1::installRegTable);

	return *instance;
}


//-----------------------------------------------------------------------------
namespace {
	// Bit defines to be moved into the header file.
	const XDB::REG_MASK_TYPE SEG0_STATL_TOUT_STAT  = 0x00000002;
	const XDB::REG_MASK_TYPE SEG0_STATL_INT_WCHDOG = 0x00000004;
	const XDB::REG_MASK_TYPE SEG0_STATL_PTIFC_ERR  = 0x00000100;
	const XDB::REG_MASK_TYPE SEG0_STATL_PTBEN_ERR  = 0x00000200;
	const XDB::REG_MASK_TYPE SEG0_STATL_PTENA_STAT = 0x00004000;
	const XDB::REG_MASK_TYPE SEG0_STATL_PTTRG_STAT = 0x00008000;
	const XDB::REG_MASK_TYPE SEG0_STATL_POCMD_ERR  = 0x00010000;
	const XDB::REG_MASK_TYPE SEG0_STATL_POARB_ERR  = 0x00020000;
	const XDB::REG_MASK_TYPE SEG0_STATL_POABT_ERR  = 0x00040000;
	const XDB::REG_MASK_TYPE SEG0_STATL_POETE_STAT = 0x00080000;
	const XDB::REG_MASK_TYPE SEG0_STATL_POENA_STAT = 0x00400000;
	const XDB::REG_MASK_TYPE SEG0_STATL_POTRG_STAT = 0x00800000;
	const XDB::REG_MASK_TYPE SEG0_STATL_EVLNK_ERR  = 0x01000000;
	const XDB::REG_MASK_TYPE SEG0_STATL_EVCHK_ERR  = 0x02000000;
	const XDB::REG_MASK_TYPE SEG0_STATL_EVADN_STAT = 0x04000000;
	const XDB::REG_MASK_TYPE SEG0_STATL_EVALC_STAT = 0x08000000;
	const XDB::REG_MASK_TYPE SEG0_STATL_EVPLC_STAT = 0x10000000;

	const XDB::REG_MASK_TYPE SEG0_STATU_DSQ1ST_ERR = 0x00000001;
	const XDB::REG_MASK_TYPE SEG0_STATU_DSQ1SD_ERR = 0x00000004;
	const XDB::REG_MASK_TYPE SEG0_STATU_DSPLL_ERR  = 0x00000020;
	const XDB::REG_MASK_TYPE SEG0_STATU_DSPLL_STAT = 0x00000040;
	const XDB::REG_MASK_TYPE SEG0_STATU_DSINI_DONE = 0x00000080;

	//---------------------------------------------------------
	//---------------------------------------------------------
	// BusAccess modules:
	//  Real HW module.
	class HwAccess : public AdapterCPId::BusAccess {
		Phoenix::InstrumentPciFabric &_instrPci;
		AdapterCPId::CPIdRegBus _cpiBus0;
		AdapterCPId::CPIdRegBus _cpiBus1;
	public:
		HwAccess(const Core::InstrumentInfo &iInfo, Phoenix::InstrumentPciFabric &pci):
			_instrPci(pci),
			_cpiBus0(iInfo,0,_instrPci, seg0Regs()),
			_cpiBus1(iInfo,1,_instrPci, seg1Regs()) {}
		~HwAccess() {}
		Phoenix::InstrumentPciFabric &instrFabric() { return _instrPci; }
		Phoenix::CpiRegBus &cpiBus0() { return _cpiBus0; }
		Phoenix::CpiRegBus &cpiBus1() { return _cpiBus1; }
	private: // Disallow copies of any kind.
		HwAccess(const HwAccess&);
		HwAccess &operator=(const HwAccess&);
	};
	//---------------------------------------------------------
	// Mirror Simulator Module
	class MirAccess : public AdapterCPId::BusAccess {
		Phoenix::InstrumentPciFabric &_instrPci;
		Phoenix::CpiRegMirror _cpiBus0;
		Phoenix::CpiRegMirror _cpiBus1;
	public:
		MirAccess(const Core::InstrumentInfo &iInfo, Phoenix::InstrumentPciFabric &pci):
			_instrPci(pci),
			_cpiBus0(iInfo,0,_instrPci, seg0Regs()),
			_cpiBus1(iInfo,1,_instrPci, seg1Regs()) {}
		~MirAccess() {}
		Phoenix::InstrumentPciFabric &instrFabric() { return _instrPci; }
		Phoenix::CpiRegBus &cpiBus0() { return _cpiBus0; }
		Phoenix::CpiRegBus &cpiBus1() { return _cpiBus1; }
	private: // Disallow copies of any kind.
		MirAccess(const MirAccess&);
		MirAccess &operator=(const MirAccess&);
	};
	//---------------------------------------------------------
	// Verilog Simulator Module
	class VSimAccess : public AdapterCPId::BusAccess {
		Phoenix::VerilogInstrSim           _simFabric;
		Phoenix::VerilogInstrSim::CpiSegment _cpiBus0;
		Phoenix::VerilogInstrSim::CpiSegment _cpiBus1;
	public:
		VSimAccess(const Core::InstrumentInfo &iInfo, 
				   Phoenix::InstrumentPciFabric &pci,
				   Cosmos::CapArea::Pointer cap):
			_simFabric(pci, cap),
			_cpiBus0(_simFabric,0, seg0Regs()),
			_cpiBus1(_simFabric,1, seg1Regs()) {}
		~VSimAccess() {}
		Phoenix::InstrumentPciFabric &instrFabric() { return _simFabric; }
		Phoenix::CpiRegBus &cpiBus0() { return _cpiBus0; }
		Phoenix::CpiRegBus &cpiBus1() { return _cpiBus1; }
	private: // Disallow copies of any kind.
		VSimAccess(const VSimAccess&);
		VSimAccess &operator=(const VSimAccess&);
	};

	//---------------------------------------------------------
        // Subclass from special token access for Adapted Diamond specific actions on 8112 bridge
        class AdapterProtect : public Core::PciDevice::TokenAccess {
	        Core::Plx8112 &_bridgeDev;
	public:
	        AdapterProtect(Core::Plx8112 &bridgeDev) : _bridgeDev(bridgeDev) {};
	        virtual ~AdapterProtect() {};
	        virtual unsigned int push(Core::HWContext &hwc) { return _bridgeDev.setBusTimeout(hwc); }
	        virtual void pop(Core::HWContext &hwc, unsigned int saveVal) { _bridgeDev.clrBusTimeout(hwc, saveVal); }
	private: // Disallow copying of any type.
	        AdapterProtect(const AdapterProtect&);
	        AdapterProtect &operator=(const AdapterProtect&);
	};

	//---------------------------------------------------------
	AdapterCPId::BusAccess *_determineAccess(const Core::InstrumentInfo &iInfo, 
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
	enum { 
		PlxCfgEepSize  = 16384,
		PlxCfgStart = 0,
		PlxCfgSize  = (PlxCfgEepSize-2048),
		PlxIdStart  = PlxCfgSize,
		PlxIdSize   = 256,
		PlxSpareStrt= (PlxIdStart+PlxIdSize),
		PlxSpareSize= (PlxCfgEepSize-PlxSpareStrt)
	};
	//---------------------------------------------------------	
}

//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
AdapterCPId::AdapterCPId(const Core::InstrumentInfo &iInfo, Phoenix::InstrumentPciFabric &instrPci, 
						 Core::RegisterBus &dmdBus, bool fixClk):
	InstrumentBusSM(iInfo, "CPId"), _dBusSM(0),
	_busAccess(_determineAccess(iInfo, instrPci)),
	_segBus0(_busAccess->cpiBus0().registerToBusManager()),
	_segBus1(_busAccess->cpiBus1().registerToBusManager()),
	_dmdBus(dmdBus),
	_pciCfgBus(instrPci.getCpiDevice(), "CpiCfgBus"),
	_pcieBridge(&instrPci.getSlotDevice()),
	_eventLink(iInfo, instrPci, _segBus0, _segBus1),
	_serialMutexS1((iInfo.getName()+"_SerialSeg1").c_str()), 
	_i2cPort0(_serialMutexS1, 0, "CpiId", _segBus1), 
	_i2cPort1(_serialMutexS1, 1, "CpiB1", _segBus1), 
	_i2cPort2(_serialMutexS1, 2, "CpiB2", _segBus1), 
	_spiPort0(_serialMutexS1, 0, "Spi0", _segBus1), 
	_spiPort1(_serialMutexS1, 1, "Spi1", _segBus1), 
	_spiPort2(_serialMutexS1, 2, "Spi2", _segBus1), 
	_jtagMasterA(iInfo, "MasterA", _serialMutexS1),
	_jtagPortA0(_jtagMasterA, 1, "JTagA0", _segBus1), 
	_jtagPortA1(_jtagMasterA, 2, "JTagA1", _segBus1),
	_jtagMasterB(iInfo, "MasterB", _serialMutexS1),
	_jtagPortB0(_jtagMasterB, 1, "JTagB0", _segBus1), 
	_jtagPortB1(_jtagMasterB, 2, "JTagB1", _segBus1),
	_brdIdEep(iInfo, "InstrId", _i2cPort0, 0, 8192, 32),
	_dataFlash(iInfo, "DataFlash", _spiPort0,    0x800000, 256, 32),
	_codeFlash(iInfo, "CodeFlash", instrPci.getCpiLoadPort().getSpiBus(), 0x800000, 256, 5),
	_instIdEep(new CpiIdEep(iInfo, CpiIdEep::InstrId, _brdIdEep)),
	_instrHist(new CpiFlash(iInfo, CpiFlash::History, _dataFlash)),
	_calStore(iInfo, CpiFlash::CalData, _dataFlash),
	_cpiFpga(iInfo, "CPId", _codeFlash, instrPci.getCpiLoadPort()),
	_adaptIdEep(new CpiIdEep(iInfo, CpiIdEep::AdapterId, _brdIdEep)),
	_cfg8112(iInfo, "Plx8112:Eep", _spi8112, PlxCfgEepSize),
	_BILoadPort(_segBus1),
	_fixedClk(fixClk)
{
	_spi8112.setParent(_pcieBridge);
	_adaptIdEep.registerId(_adapterId); // Id for the adapterBoard.

	// Register all our buses.  Assure tables are filled in proper order.
	_regBuses.push_back(&_segBus0);
	_regBuses.push_back(&_segBus1);
	_regBuses.push_back(&_dmdBus);
	_regBuses.push_back(&_pciCfgBus.registerToBusManager());
	_regBuses.push_back(&_pcieBridge.getRegisterBus());
	_i2cBuses.push_back(&_i2cPort0);
	_i2cBuses.push_back(&_i2cPort1);
	_i2cBuses.push_back(&_i2cPort2);
	_jtagPorts.push_back(&_jtagPortA0);
	_jtagPorts.push_back(&_jtagPortA1);
	_jtagPorts.push_back(&_jtagPortB0);
	_jtagPorts.push_back(&_jtagPortB1);

	// Only register the available Spi ports (devices) we do not use.
	//  These are allocated (extracted) by other sections of the instrument.
	_availSpi.push_back(&_spiPort1);
	_availSpi.push_back(&_spiPort2);

	registerFpga(_cpiFpga); // Register our Fpga to our module.

	// Create/register general eeprom sections the Instrument.
	iInfo.getInstr().registerEeprom(*new CpiIdEep(iInfo, CpiIdEep::Spare,   _brdIdEep));
	iInfo.getInstr().registerEeprom(*new CpiIdEep(iInfo, CpiIdEep::Scratch, _brdIdEep));
	iInfo.getInstr().registerEeprom(*new CpiFlash(iInfo, CpiFlash::Scratch, _dataFlash));

	//Fill in the CPId JTag device/chain setup.
	_cpiFpga.setJTagDevice(*new Core::JTagDevice(_jtagPortA0, _cpiFpga.getName(), 1, 
												 Core::JTagDevice::getControl("EP3SL"))); 
	new Core::JTagDevice(_jtagPortA0, "PCIeBr", 2, Core::Plx8112::getJTagDevControl());

	// Create DataSequencer object
	_busAccess->cpiBus1().createDataSeqManager(_busAccess->cpiBus0()); // We need bus0 to write and read seg0 registers

	AdapterProtect *bridgeAccess = new AdapterProtect(_pcieBridge); // Create special access object
	if (instrPci.hasDmdInstr())
		instrPci.getDmdDevice().registerAccessToken("Plx8112Protect", bridgeAccess); // Register it with DMD PciDevice
	// Register our mirrored status bits.
	{
		using namespace PHX_DADAPTER::SEG0::CPID;
		_busAccess->cpiBus0().registerStatusItem(CpidSeg0_Mirror::TOUT_STAT,  Core::HwStatus::Error, SEG0_STATL, SEG0_STATL_TOUT_STAT, 0,true);
		_busAccess->cpiBus0().registerStatusItem(CpidSeg0_Mirror::INT_WCHDOG, Core::HwStatus::Error, SEG0_STATL, SEG0_STATL_INT_WCHDOG,0,true);
		_busAccess->cpiBus0().registerStatusItem(CpidSeg0_Mirror::PTIFC_ERR,  Core::HwStatus::Error, SEG0_STATL, SEG0_STATL_PTIFC_ERR, 0,true);
		_busAccess->cpiBus0().registerStatusItem(CpidSeg0_Mirror::PTBEN_ERR,  Core::HwStatus::Error, SEG0_STATL, SEG0_STATL_PTBEN_ERR, 0,true);
		_busAccess->cpiBus0().registerStatusItem(CpidSeg0_Mirror::PTENA_STAT, Core::HwStatus::Info,  SEG0_STATL, SEG0_STATL_PTENA_STAT,0,true);
		_busAccess->cpiBus0().registerStatusItem(CpidSeg0_Mirror::PTTRG_STAT, Core::HwStatus::Info,  SEG0_STATL, SEG0_STATL_PTTRG_STAT,0,true);
		_busAccess->cpiBus0().registerStatusItem(CpidSeg0_Mirror::POCMD_ERR,  Core::HwStatus::Error, SEG0_STATL, SEG0_STATL_POCMD_ERR, 0,true); 
		_busAccess->cpiBus0().registerStatusItem(CpidSeg0_Mirror::POARB_ERR,  Core::HwStatus::Error, SEG0_STATL, SEG0_STATL_POARB_ERR, 0,true);
		_busAccess->cpiBus0().registerStatusItem(CpidSeg0_Mirror::POABT_ERR,  Core::HwStatus::Error, SEG0_STATL, SEG0_STATL_POABT_ERR, 0,true);
		_busAccess->cpiBus0().registerStatusItem(CpidSeg0_Mirror::POETE_STAT, Core::HwStatus::Info,  SEG0_STATL, SEG0_STATL_POETE_STAT,0,true); 
		_busAccess->cpiBus0().registerStatusItem(CpidSeg0_Mirror::POENA_STAT, Core::HwStatus::Info,  SEG0_STATL, SEG0_STATL_POENA_STAT,0,true);
		_busAccess->cpiBus0().registerStatusItem(CpidSeg0_Mirror::POTRG_STAT, Core::HwStatus::Info,  SEG0_STATL, SEG0_STATL_POTRG_STAT,0,true);
		_busAccess->cpiBus0().registerStatusItem(CpidSeg0_Mirror::EVLNK_ERR,  Core::HwStatus::Error, SEG0_STATL, SEG0_STATL_EVLNK_ERR, 0,true);
		_busAccess->cpiBus0().registerStatusItem(CpidSeg0_Mirror::EVCHK_ERR,  Core::HwStatus::Error, SEG0_STATL, SEG0_STATL_EVCHK_ERR, 0,true);
		_busAccess->cpiBus0().registerStatusItem(CpidSeg0_Mirror::EVADN_STAT, Core::HwStatus::Info,  SEG0_STATL, SEG0_STATL_EVADN_STAT,0,true);
		_busAccess->cpiBus0().registerStatusItem(CpidSeg0_Mirror::EVALC_STAT, Core::HwStatus::Info,  SEG0_STATL, SEG0_STATL_EVALC_STAT,0,true);
		_busAccess->cpiBus0().registerStatusItem(CpidSeg0_Mirror::EVPLC_STAT, Core::HwStatus::Error, SEG0_STATL, SEG0_STATL_EVPLC_STAT,0,true);

		_busAccess->cpiBus0().registerStatusItem(CpiSeg0_Mirror::DSQ1ST_ERR, Core::HwStatus::Error, SEG0_STATU, SEG0_STATU_DSQ1ST_ERR,0,true);
		_busAccess->cpiBus0().registerStatusItem(CpiSeg0_Mirror::DSQ1SD_ERR, Core::HwStatus::Error, SEG0_STATU, SEG0_STATU_DSQ1SD_ERR,0,true);
		_busAccess->cpiBus0().registerStatusItem(CpiSeg0_Mirror::DSPLL_ERR,  Core::HwStatus::Error, SEG0_STATU, SEG0_STATU_DSPLL_ERR, 0,true);
		_busAccess->cpiBus0().registerStatusItem(CpiSeg0_Mirror::DSPLL_STAT, Core::HwStatus::Info,  SEG0_STATU, SEG0_STATU_DSPLL_STAT,0,true);
		_busAccess->cpiBus0().registerStatusItem(CpiSeg0_Mirror::DSINI_DONE, Core::HwStatus::Error, SEG0_STATU, SEG0_STATU_DSINI_DONE,0,true);
	}
	{
		using namespace PHX_DADAPTER::SEG1::CPID;
		_busAccess->cpiBus1().registerStatusItem(CpiSegX_Mirror::DMA_ERR,  Core::HwStatus::Error, SEG_STATL, SEG_STATL_DMA_ERR, 0,true);
		_busAccess->cpiBus1().registerStatusItem(CpiSegX_Mirror::DMA_BUSY, Core::HwStatus::Busy,  SEG_STATL, SEG_STATL_DMA_BUSY,0,true);
		_busAccess->cpiBus1().registerStatusItem(CpiSegX_Mirror::STP_ERR,  Core::HwStatus::Error, SEG_STATL, SEG_STATL_STP_ERR, 0,true);
		_busAccess->cpiBus1().registerStatusItem(CpiSegX_Mirror::STP_BUSY, Core::HwStatus::Busy,  SEG_STATL, SEG_STATL_STP_BUSY,0,true);
		_busAccess->cpiBus1().registerStatusItem(CpidSeg_Mirror::SEG_ERR,  Core::HwStatus::Error, SEG_STATL, SEG_STATL_SEG_ERR, 0,true);
		_busAccess->cpiBus1().registerStatusItem(CpidSeg_Mirror::CAL_BUSY, Core::HwStatus::Busy,  SEG_STATL, SEG_STATL_CAL_BUSY,0,true);
		_busAccess->cpiBus1().registerStatusItem(CpidSeg_Mirror::RA_ERR,   Core::HwStatus::Error, SEG_STATL, SEG_STATL_RA_ERR,  0,true);
		_busAccess->cpiBus1().registerStatusItem(CpidSeg_Mirror::RA_BUSY,  Core::HwStatus::Busy,  SEG_STATL, SEG_STATL_RA_BUSY, 0,true);
		_busAccess->cpiBus1().registerStatusItem(CpiSegX_Mirror::DSQ_ERR,  Core::HwStatus::Error, SEG_STATL, SEG_STATL_DSQ_ERR, 0,true);
		_busAccess->cpiBus1().registerStatusItem(CpiSegX_Mirror::DSQ_BUSY, Core::HwStatus::Busy,  SEG_STATL, SEG_STATL_DSQ_BUSY,0,true);
		_busAccess->cpiBus1().registerStatusItem(CpiSegX_Mirror::MF_DATA,  Core::HwStatus::Info,  SEG_STATL, SEG_STATL_MF_DATA, 0,true);
		_busAccess->cpiBus1().registerStatusItem(CpiSegX_Mirror::DAC_NZ,   Core::HwStatus::Busy,  SEG_STATL, SEG_STATL_DAC_NZ,  0,true);
	}
	_state = Instanciated;
}

AdapterCPId::~AdapterCPId()
{
	delete _busAccess;
}

void AdapterCPId::establishDBusSM(Core::InstrumentBusSM &dBSM)
{
	_dBusSM = &dBSM;

	// Transfer DmdBusSM registration to the Cpi adapter for system visibility.
	const RegBusTable &dmdRegs(_dBusSM->getRegBuses());
	for(unsigned int i(1); i<dmdRegs.size(); ++i) // DmdBus handled explicitly above as index[2].
		_regBuses.push_back(dmdRegs[i]);
	const I2cBusTable &i2cBuss(_dBusSM->getI2cBuses());
	for(unsigned int i(0); i<i2cBuss.size(); ++i)
		_i2cBuses.push_back(i2cBuss[i]);
	const JTagPortTable &jPorts(_dBusSM->getJTagPorts());
	for(unsigned int i(0); i<jPorts.size(); ++i)
		_jtagPorts.push_back(jPorts[i]);
}

void AdapterCPId::LoadPort::triggerLoad(Core::HWContext &hwc)
{
  Core::Register &reg(hwc.getRegister());
  reg.setRegisterBus(_segBus);
  using namespace PHX_DADAPTER::SEG1; // Set to Segment0 access.
  reg.write(CPID::INST_CSR, 0xC000); // Force the BI to reload from flash, it self clears after internal timeout
  Cosmos::MicroSecDelay::wait(6500000);
}

//---------------------------------------------------------------------------
void AdapterCPId::instantiateDrivers(Core::InstrumentTypeInfo &tInfo)
{ // Instantiate our instrument TYPE ITA drivers. 
	new AdaptDPower(tInfo);		// Our Power control interface
}

//---------------------------------------------------------------------------
bool AdapterCPId::isAlive(Core::HWContext &hwc, std::ostream *str) const
{
	bool alive(false);
	if (_state >= Instanciated) {
		Core::Register &reg(hwc.getRegister());
		using namespace PHX_DADAPTER::SEG0; // Set to Segment0 access.
		reg.setRegisterBus(_segBus0);
		reg.write(CPID::SEG_DIAG, 0x1936);
		unsigned int hwr1 = reg.read(CPID::FPGA_REV);
		unsigned int dbg1 = reg.read(CPID::SEG_DIAG);
		reg.write(CPID::SEG_DIAG, 0xa2cf);
		unsigned int hwr2 = reg.read(CPID::FPGA_REV);
		unsigned int dbg2 = reg.read(CPID::SEG_DIAG);
		alive = ((hwr1 == hwr2) && 
				 ((dbg1 & 0xffff) == 0x1936) &&
				 ((dbg2 & 0xffff) == 0xa2cf));
		alive |= hwc.isSimMode();
	}
	if (str) *str << getStateString(alive);
	return alive;
}

double AdapterCPId::getTemp(Core::HWContext &hwc, bool hot) const
{
	if (hot) return getSensorMgr().read(0, hwc); // D-Adapter only has hot side temp.
	return -1.0;
}

bool AdapterCPId::hasTemp(bool hot) const
{
	return hot; // D-Adapter only has hot side temp.
}

std::string AdapterCPId::getUid(Core::HWContext &hwc)
{
	_dataFlash.isAvailable(hwc);
	if (!_dataFlash.getUid().empty())
		return _dataFlash.getUid();	// Return UID if it has one.
	return ""; // Otherwise return an empty string.
}

Core::Eeprom *AdapterCPId::findEeprom(const std::string &name, std::string *nameList)
{
	Cosmos::Token tok(name.c_str());
	if (tok == "Code")    return &_codeFlash;
	if (tok == "Data")    return &_dataFlash;
	if (tok == "Id")      return &_brdIdEep;
	if (tok == "Cfg8112") return &_cfg8112;
	if (nameList && name.empty()) *nameList = "Code,Data,Id,Cfg8112";
	return 0; 
}

//----------------------------------------------------------------------
void AdapterCPId::displayExtra(Core::HWContext &hwc, std::ostream &str, 
							  Core::ConfigDisplay::Flags flgs, const std::string &offs) const
{
	if (flgs & Core::ConfigDisplay::Extra) {
		_busAccess->instrFabric().displayConfig(str, true, offs);
		_jtagMasterA.displayConfig(hwc, str, flgs, offs);
		_jtagMasterB.displayConfig(hwc, str, flgs, offs);
	}
}

//----------------------------------------------------------------------
Phoenix::InstrumentPciFabric &AdapterCPId::getPciFabric()
{
	return _busAccess->instrFabric();
}

Core::RegisterBus &AdapterCPId::getAssignedRegBus(int rsrcNum)
{	// Return the system provided version which could be shadowed.
	if (_busAccess->cpiBus0().getBaseMask()[rsrcNum]) return _segBus0; 
	if (_busAccess->cpiBus1().getBaseMask()[rsrcNum]) return _segBus1; 
	if (_dmdBusMask[rsrcNum]) return _dmdBus; 
	return Core::RegisterBus::getNullBus();
}

void AdapterCPId::getThreadableRsrcTable(Core::InstrumentBase::ThreadableRsrcTable &tTbl)
{
    tTbl.push_back(_busAccess->cpiBus0().getBaseMask()); // Index0 is always the Seg0 - SlotID
    Cosmos::BitMask brdMsk(getInstrInfo().getRsrcId().getMask()); // Get the instrument Mask
    brdMsk -= getInstrInfo().getSlotId(); // Knock out the slotId resource.
    tTbl.push_back(brdMsk);
}

Core::SPI_Bus &AdapterCPId::allocateSpiPort(int portId) 
{
	for(unsigned int i(0); i < _availSpi.size(); ++i) {
		CpiSpi *spi(_availSpi[i]);
		if ((spi) && (spi->getId() == portId)) {
			_availSpi[i] = 0;	// Allocate port, only 1 usage allowed per port.
			return *spi;
		}
	}
	std::stringstream detail;
	detail<<"Port# "<<portId;
	COSMOS_THROW(Cosmos::RuntimeError, 
				 (getInstrName()+":allocateSpiPort Port not available"), detail.str());
}

bool AdapterCPId::validId(Core::HWContext &hwc)
{ 
	if (hwc.isSimMode()) return true;
	if (_state == NonExistent) return false; // Nonexistent cannot be brought back to life.
	if (!isAlive(hwc)) { // CPIn not responsive, 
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
	return _brdIdEep.isAvailable(hwc);
}

void AdapterCPId::initBus(const Cosmos::BitMask &seg1, const Cosmos::BitMask &dmd)
{
	Cosmos::BitMask seg0;  seg0 += getSlotId();
	_busAccess->cpiBus0().setupBusInfo(seg0);
	_busAccess->cpiBus1().setupBusInfo(seg1);
	_dmdBusMask = dmd;
}

void AdapterCPId::assignDmdBus(Core::InstrumentModule &mod)
{
	mod.setRsrcList(_dmdBusMask);	// Have module build a RsrcId for the DmdBus Rsrcs.
	_dmdBus.assignRsrcId(mod.getRsrcId()); // Assign this rsrcId to the bus.
}

void AdapterCPId::finalizeConstruction()
{
	if (!_dBusSM)
		COSMOS_THROW(Cosmos::RuntimeError, 
					 (getInstrName()+":finalizeConstruction dBusSM not established."),"");

	// If real HW mode, estabilish the segBus link to the DmdRegisterDirector.
	DmdRegisterDirector *ddir(dynamic_cast<DmdRegisterDirector*>(&_dmdBus.wrappedBus()));
	if (ddir)
		ddir->establishSegBus(_busAccess->cpiBus1());

	_jtagMasterA.configure(); // Configure JTag controllers (without HW access).
	_jtagMasterB.configure();

	// After all done, establish the Ima EventLink for our slot.
	getPciFabric().registerEventLink(_eventLink);
}

void AdapterCPId::validateJTag(Core::HWContext &hwc)
{
	_jtagMasterA.validatePorts(hwc); // Validate jtag chains to allow FPGA setup.
	_jtagMasterB.validatePorts(hwc);
}

void AdapterCPId::busConfig(Core::InstrumentConfig::ConfigMode cmode)
{
	if (_dBusSM && (cmode >= Core::InstrumentConfig::Load))
		setState(*_dBusSM, NeedsFpga); // DMD board FPGA reload needed on clock disruption.
}

void AdapterCPId::busInit()
{
	_dBusSM->busInit(); // Provide default setup for boot process;
	Cosmos::BitMask msk;
	msk += getBaseRsrc();
	initBus(msk, msk);

	// fill in label
	Cosmos::BitMask slot;
	slot += getInstrInfo().getSlotId();
	Core::TesterBus::InstrumentTable::getInstrumentTable().setLabel("PHX", slot);
}

//-----------------------------------------------------------------------
void AdapterCPId::powerOnReset(Core::HWContext &hwc)
{
	// GLBL reset shuts down poller, not need for manual disable.
	//reg.write(CKR_RST, CKR_RST_LCL_RST); // Hard reset external board only.
	//disablePoller(hwc); // Assure Poller is disabled prior to reseting board.

	Core::Register &reg(hwc.getRegister());
	{
		using namespace PHX_DADAPTER::SEG1::CPID; // Set to Segment1 access.
		reg.setRegisterBus(_segBus1);
		int cstat(reg.read(INST_CSR) & (INST_CSR_CLK_MUX | INST_CSR_PLL_LOCK)); // Get mode.
		int estat(_fixedClk?INST_CSR_CLK_MUX:0); // Determine if fixedClk or ClkRef50 is needed.
		estat |= INST_CSR_PLL_LOCK; // PLL Needs to be locked for no change needed.

		bool doClkInit(cstat != estat);	// Change of state or pll-reset needed due to Pll lock state.
		doClkInit |= (_dBusSM && (getState(*_dBusSM) == NeedsFpga)); // If reloading BI, issue a pll Reset.
		if (doClkInit) { 
			if (_dBusSM)
				setState(*_dBusSM, NeedsFpga); // DMD board FPGA reload needed on clock disruption.

			reg.write(INST_CSR, (INST_CSR_CLK_MUX_WE | estat));
			reg.read(INST_CSR); // Dummy read, cannot use tag in powerOnReset.
			hwc.usDelay().wait(100);  //  Wait for selection change.
			reg.write(INST_CSR, (INST_CSR_PLL_RST_WE | INST_CSR_PLL_RST)); // Issue reset.
			reg.read(INST_CSR); // Dummy read, cannot use tag in powerOnReset.
			reg.write(INST_CSR, INST_CSR_PLL_RST_WE); // Clear reset, it is sticky.
			reg.read(INST_CSR); // Dummy read, cannot use tag in powerOnReset.
			if (!reg.isSimMode())
				hwc.usDelay().wait(10000); // Trigger 10ms wait for DDS to settle out.
		}
		int rstat(reg.read(INST_CSR));
		if (!reg.isSimMode()) {
			if (!(rstat & INST_CSR_PLL_LOCK)) {
				hwc.usDelay().wait(10000); // Trigger 10ms wait for DDS to settle out.
				rstat = reg.read(INST_CSR);
				if (!(rstat & INST_CSR_PLL_LOCK)) {
					hwc.getCOut()<<getInstrInfo()<<" CPId::Pll lock error, stat="
								 <<std::hex<<rstat<<std::dec<<std::endl;
				}
			}
		}
	}
	using namespace PHX_DADAPTER::SEG0::CPID; // Set to Segment0 access.
	reg.setRegisterBus(_segBus0);
	reg.read(CKR_RST); // Read before to assure reset is processed next. ** Cannot read after until delay is processed.
	reg.write(CKR_RST, CKR_RST_LCL_RST | CKR_RST_GLBL_RST); // Hard reset internal CPI / external board.
	Cosmos::MicroSecDelay wtime(50); // Wait 50us before any read/writes to CPI.
	_dBusSM->powerOnReset(hwc); // Have Diamond board reset, ** NO CPI access.
	wtime.wait();
	getPciFabric().getCpiDevice().reloadPwrOnState(hwc); // Refresh internal Cpi data.
	hwc.usDelay() |= 100000;	// Wait 100ms for reset to settle out.
} 

void AdapterCPId::configInitialize(Core::HWContext &hwc, ConfigMode cmode)
{
	hwProbe(hwc);
	InstrumentModule::configInitialize(hwc, cmode);

	bool biNeedsFlashed(false);
	biNeedsFlashed |= (_dBusSM && ((getState(*_dBusSM) == NeedsFpga) ||
								   (getState(*_dBusSM) == ConfigError) ||
								   (!_dBusSM->isAlive(hwc))));

	if (biNeedsFlashed && (cmode >= Load)) { // Only reflash if loadmode.
		disablePoller(hwc); // Assure poller is disabled prior to loading FPGA's

		Core::Register &reg(hwc.getRegister());
		using namespace PHX_DADAPTER::SEG1::CPID; // Set to Segment1 access.
		reg.setRegisterBus(_segBus1);
		reg.write(INST_CSR, INST_CSR_PLL_SYNC); // When reflashing, always resync Adapter PLL.
		reg.read(INST_CSR); 	// Dummy read for simple dly.

		hwc.getCOut()<<getInstrInfo()<<" CPId::Pll resync & BI reloaded"<<std::endl;
		const Core::Instrument::InstrModList &mods(getInstrInfo().getInstr().getModules());
		getLoadPort().triggerLoad(hwc); // Trigger BI to reprogram from flash. (** Causes a board power-cycle **).
		setState(*_dBusSM, Configured); // DMD board FPGA was configured.
		doConfigInit(*_dBusSM, hwc, Load); // Update the BI fpga info.
		for(unsigned int i(0); i<mods.size(); ++i) 
			if (mods[i] != _dBusSM) {
				if (mods[i]->isAlive(hwc)) {
					setState(*mods[i], Configured); // Trigger fpgas to update info.
					doConfigFinal(*mods[i], hwc, Load);
				}
				else
					setState(*mods[i], NeedsFpga); // Trigger fpga for reload.
			}
	}
	_state = Configured;
	configFinalize(hwc, cmode);
}

//-----------------------------------------------------------------------
// Finalize the config (occurs 1 time object instance & after powerOnReset).
void AdapterCPId::configFinalize(Core::HWContext &hwc, Core::InstrumentConfig::ConfigMode cmode)
{
	if (_state == Configured) {
		Core::Register &reg(hwc.getRegister());
		{
			using namespace PHX_DADAPTER::SEG0::CPID; // Set to Segment0 access.
			reg.setRegisterBus(_segBus0);

			// Reset must be done coherently across all boards when CPI is reloaded.
			//  This is handled with cmiServer / powerOnReset control.

			reg.write(SEG0_STATL, SEG0_STATL_TOUT_STAT); // Clear Seg0 timeout status.
			reg.write(ITR_CTL, (ITR_CTL_CLR_ERR | ITR_CTL_CLR_ERR_WE));
			reg.write(PTP_ERR, (PTP_ERR_PCI |
								PTP_ERR_BE  |
								PTP_ERR_PCI));
			reg.write(POA_ERR, (POA_ERR_CMD  |
								POA_ERR_ARB  |
								POA_ERR_ABRT |
								POA_ERR_END  |
								POA_ERR_LEN));
		}
		{ // Switch to SegBus1 to initialize error latches.
			using namespace PHX_DADAPTER::SEG1::CPID; // Set to Segment0 access.
			reg.setRegisterBus(_segBus1);
			reg.write(CMDQ_STAT, (CMDQ_STAT_EACK_ERR |
								  CMDQ_STAT_IACK_ERR |
								  CMDQ_STAT_P01_TO));
			reg.write(RA_CSR, RA_CSR_WERR);
			reg.write(STP_CSR, (STP_CSR_RD_ERR  |
								STP_CSR_P0_ERR  |
								STP_CSR_SQ_ERR));
		}
		InstrumentBusSM::configFinalize(hwc, cmode);

		if (_state == IsAlive) { // Set the FPGA Design rev to allow for SW revision checking.
			using namespace PHX_DADAPTER::SEG0; // Set to Segment0 access.
			Core::Register &reg(hwc.getRegister());
			reg.setRegisterBus(_segBus0);
			unsigned int designRev(reg.read(CPID::FPGA_REV));
			unsigned int   pureRev(designRev & (CPID::FPGA_REV_MAJOR | CPID::FPGA_REV_MINOR));
			setFpgaDesignRev(_cpiFpga, designRev, pureRev);

			getSensorMgr().registerSensors(hwc, *this);
			_adaptIdEep.updateInstrId(hwc);

            _cpiFpga.updateOTPName(hwc); // Assure the CPI type name is valid to support bad-image recovery.
		}
	}
}

void AdapterCPId::definePollerPrioritizer(CpiRegBus::PollerPrioritizer &p)
{
	_busAccess->cpiBus1().definePollerPrioritizer(p); 
}

void AdapterCPId::disablePoller(Core::HWContext &hwc)
{
	Core::HwAccess s0Reg;
	s0Reg.setRegisterBus(_segBus0);
	Core::Register &reg(hwc.getRegister());
	reg.setRegisterBus(_segBus0);
	_busAccess->cpiBus0().setupStatusPoller(false, reg, s0Reg, 0);
	reg.setRegisterBus(_segBus1);
	_busAccess->cpiBus1().setupStatusPoller(false, reg, s0Reg, 0);
}

void AdapterCPId::initializeMirror(Core::HWContext &hwc, bool instReady)
{
	Core::HwAccess s0Reg;
	s0Reg.setRegisterBus(_segBus0);
	Core::Register &reg(hwc.getRegister());
	reg.setRegisterBus(_segBus0);
	bool enabled(_busAccess->cpiBus0().setupStatusPoller(true, reg, s0Reg, 0));
	reg.setRegisterBus(_segBus1);
	_busAccess->cpiBus1().setupStatusPoller(enabled, reg, s0Reg, instReady);
}

//-----------------------------------------------------------------------
// Initalize the CPId (may occur multiple times after power-on).
void AdapterCPId::selfInit(Core::HWContext &hwc)
{
	selfReset(hwc);
	_busAccess->cpiBus0().init(hwc);
	_busAccess->cpiBus1().init(hwc);
}

// Reset from any condition.
void AdapterCPId::selfReset(Core::HWContext &hwc)
{
	_eventLink.defaultSetup(hwc);
	_busAccess->cpiBus0().reset(hwc);
	_busAccess->cpiBus1().reset(hwc);
}

bool AdapterCPId::checkAndClearStatus(Core::TesterBus::ErrorStatus &estat)
{
	// Handle CPIn related errors.  PCI is already handled by the THCTL-PciFabric module.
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
		using namespace PHX_DADAPTER::SEG0::CPID; // Set to Segment0 access.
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
		if (((stat0.w[0] ^ (SEG0_STATL_EVADN_STAT |
							SEG0_STATL_EVALC_STAT |
							SEG0_STATL_EVPLC_STAT)) & (SEG0_STATL_TOUT_STAT  |
													   SEG0_STATL_INT_WCHDOG |
													   SEG0_STATL_PTIFC_ERR  |
													   SEG0_STATL_PTBEN_ERR  |
													   SEG0_STATL_POCMD_ERR  |
													   SEG0_STATL_POARB_ERR  |
													   SEG0_STATL_POABT_ERR  |
													   SEG0_STATL_EVCHK_ERR  |
													   SEG0_STATL_EVADN_STAT |
													   SEG0_STATL_EVALC_STAT |
													   SEG0_STATL_EVPLC_STAT)) || 
			((stat0.w[1] ^ (SEG0_STATU_DSINI_DONE)) & (SEG0_STATU_DSINI_DONE |
													   SEG0_STATU_DSPLL_ERR  |
													   SEG0_STATU_DSQ1ST_ERR |
													   SEG0_STATU_DSQ1SD_ERR))) {
			std::stringstream detail;
			detail<<"Seg0Err(0x"<<std::hex<<stat0.q<<std::dec<<"):";
			if (stat0.w[0] & SEG0_STATL_TOUT_STAT) {
				detail<<" Timeout";
				reg.write(SEG0_STATL, SEG0_STATL_TOUT_STAT);
			}
			if (stat0.w[0] & SEG0_STATL_INT_WCHDOG) {
				unsigned int sstat = reg.read(ITR_CTL);
				detail<<" Interupt Swarm detected, setup=0x"<<std::hex<<sstat<<std::dec;
				reg.write(ITR_CTL, (ITR_CTL_CLR_ERR | ITR_CTL_CLR_ERR_WE));
			}
			if (stat0.w[0] & (SEG0_STATL_PTIFC_ERR  |
							  SEG0_STATL_PTBEN_ERR)) {
				detail<<" PTP(";
				if (stat0.w[0] & SEG0_STATL_PTIFC_ERR) detail<<" Interface";
				if (stat0.w[0] & SEG0_STATL_PTBEN_ERR) detail<<" ByteEn";
				reg.write(PTP_ERR, ((stat0.w[0]/SEG0_STATL_PTIFC_ERR) & 0x3));
				detail<<" )";
			}
			if (stat0.w[0] & (SEG0_STATL_POCMD_ERR  |
							  SEG0_STATL_POARB_ERR  |
							  SEG0_STATL_POABT_ERR)) {
				detail<<"POA(";
				if (stat0.w[0] & SEG0_STATL_POCMD_ERR) detail<<" BadCmd";
				if (stat0.w[0] & SEG0_STATL_POARB_ERR) detail<<" ArbErr";
				if (stat0.w[0] & SEG0_STATL_POABT_ERR) detail<<" Abort";
				reg.write(POA_ERR, ((stat0.w[0]/SEG0_STATL_POCMD_ERR) & 0x3f));
				detail<<" )";
			}
			if ((stat0.w[0] ^ (SEG0_STATL_EVADN_STAT |
							   SEG0_STATL_EVALC_STAT |
							   SEG0_STATL_EVPLC_STAT)) & (SEG0_STATL_EVLNK_ERR  |
														  SEG0_STATL_EVCHK_ERR  |
														  SEG0_STATL_EVADN_STAT |
														  SEG0_STATL_EVALC_STAT |
														  SEG0_STATL_EVPLC_STAT)) {
				detail<<" EVT(";
				if (stat0.w[0] & SEG0_STATL_EVLNK_ERR) detail<<" LnkErr";
				if (stat0.w[0] & SEG0_STATL_EVCHK_ERR) detail<<" ChkErr";
				if (!(stat0.w[0] & SEG0_STATL_EVADN_STAT)) detail<<" !Algn";
				if (!(stat0.w[0] & SEG0_STATL_EVALC_STAT)) detail<<" !ALock";
				if (!(stat0.w[0] & SEG0_STATL_EVPLC_STAT)) detail<<" !PLLlock";
				detail<<" )";
			}
			if ((stat0.w[1] ^ (SEG0_STATU_DSINI_DONE)) & (SEG0_STATU_DSINI_DONE |
														  SEG0_STATU_DSPLL_ERR  |
														  SEG0_STATU_DSQ1ST_ERR |
														  SEG0_STATU_DSQ1SD_ERR)) {
				detail<<" DSQ(";
				if (stat0.w[1] & SEG0_STATU_DSQ1ST_ERR)    detail<<" S1Tim"; 
				if (stat0.w[1] & SEG0_STATU_DSQ1SD_ERR)    detail<<" S1Dly"; 
				if (stat0.w[1] & SEG0_STATU_DSPLL_ERR)     detail<<" !PLLlock"; 
				if (!(stat0.w[1] & SEG0_STATU_DSINI_DONE)) detail<<" !RamInit"; 
				detail<<" )";
				if (stat0.w[1] & (SEG0_STATU_DSPLL_ERR  |
								  SEG0_STATU_DSQ1ST_ERR |
								  SEG0_STATU_DSQ1SD_ERR))
					reg.write(SQR_ERR, ((stat0.w[1]/SEG0_STATU_DSQ1ST_ERR) & 0x1f));
				if (!(stat0.w[1] & SEG0_STATU_DSINI_DONE))
					reg.write(CKR_RST, CKR_RST_SDR_RST);
			}
			err = true; estat.insertError(getSlotId(), 0x40000010, detail.str());
		}
	}
	{
		using namespace PHX_DADAPTER::SEG1::CPID;
		// Process Seg1 error status.
		if (stat1.w[0] & (SEG_STATL_STP_ERR | 
						  SEG_STATL_DMA_ERR | 
						  SEG_STATL_RA_ERR  | 
						  SEG_STATL_SEG_ERR)) {
			std::stringstream detail;
			detail<<"Seg1Err(0x"<<std::hex<<stat1.q<<std::dec<<"):";
			reg.setRegisterBus(_segBus1); // Switch to SegBus1 to get detail / clear eror.
			if (stat1.w[0] & SEG_STATL_SEG_ERR) {
				unsigned int sstat = reg.read(CMDQ_STAT);
				detail<<" SegErr=0x"<<std::hex<<sstat<<std::dec<<"(";
				if (sstat & CMDQ_STAT_EACK_ERR) detail<<" EAckErr";
				if (sstat & CMDQ_STAT_IACK_ERR) detail<<" IAckErr";
				if (sstat & CMDQ_STAT_P01_TO)   detail<<" P01_TO";
				detail<<" )";
				reg.write(CMDQ_STAT, (CMDQ_STAT_EACK_ERR |
									  CMDQ_STAT_IACK_ERR |
									  CMDQ_STAT_P01_TO));
			}
			if (stat1.w[0] & SEG_STATL_RA_ERR) {
				detail<<" RAerr";
				//unsigned int sstat = reg.read(RA_CSR);
				//detail<<" RAErr=0x"<<std::hex<<sstat<<std::dec;
				reg.write(RA_CSR, RA_CSR_WERR);
			}
			if (stat1.w[0] & SEG_STATL_STP_ERR) {
				unsigned int sstat = reg.read(STP_CSR);
				detail<<" Poll=0x"<<std::hex<<sstat<<std::dec<<"(";
				if (sstat & STP_CSR_RD_ERR) detail<<" RdErr";
				if (sstat & STP_CSR_P0_ERR) detail<<" AcqErr";
				if (sstat & STP_CSR_SQ_ERR) detail<<" SeqErr";
				detail<<" )";
				reg.write(STP_CSR, (STP_CSR_RD_ERR  |
									STP_CSR_P0_ERR  |
									STP_CSR_SQ_ERR));
			}
			if (stat1.w[0] & SEG_STATL_DMA_ERR) {
				// Simply report status, dma handler needs to clear errors.
				unsigned int sstat = reg.read(DMA_CSR);
				detail<<" DMA=0x"<<std::hex<<sstat<<std::dec;
			}
			err = true; estat.insertError(getSlotId(), 0x40000010, detail.str());
		}
		if ((stat1.w[0] & SEG_STATL_STP_BUSY) == 0) {
			err = true; estat.insertError(getSlotId(), 0x40000010, ("Seg1 Poller disabled")); 
		}
	}
	Core::PciDevice::ErrorMask emask;
	std::string estr;
	if ((emask = getPciFabric().getSlotDevice().hasError(&estr,true)) != 0) {
		std::stringstream msg; msg<<"Plx8112-PciErrs="<<estr; 
		err = true; estat.insertError(getSlotId(), emask, msg.str()); estr =""; 
	}
	if ((emask = getPciFabric().getCpiDevice().hasError(&estr,true)) != 0) {
		std::stringstream msg; msg<<"CPId-PciErrs="<<estr; 
		err = true; estat.insertError(getSlotId(), emask, msg.str()); estr =""; 
	}
	if (_dBusSM) err |= _dBusSM->checkAndClearStatus(estat);
	else if ((getPciFabric().hasDmdInstr()) && 
			 ((emask = getPciFabric().getDmdDevice().hasError(&estr,true)) != 0)) {
		std::stringstream msg; msg<<"Plx9656-PciErrs="<<estr; 
		err = true; estat.insertError(getSlotId(), emask, msg.str()); estr =""; 
	}

	return err;
}

//--------------------------------------------------------------------------------------
void AdapterCPId::addTestRegisters(Core::TestSupport::RegisterSet &rset) const
{
	TestSupport::SegBusRegRsrcIter *s0Itr(new TestSupport::SegBusRegRsrcIter(getInstrTypeInfo(), 0));
	Core::TestSupport::RegRsrcIter sbItr;
	CpiRegBus &cBus(_busAccess->cpiBus1());
 	if (cBus.getBaseMask().empty()) // If no rsrcs assigned, create bus based iterator.
	  sbItr = new Core::TestSupport::BusInstrIter(getInstrTypeInfo(), cBus.getName(false));
	else
	  sbItr = new TestSupport::SegBusRegRsrcIter(getInstrTypeInfo(), 1);

	using Core::TestSupport::RegisterObj;
	using namespace PHX_DADAPTER;
	// SegBus0
	rset.insert(RegisterObj(getInstrTypeInfo(), "CPI_Seg0", 0xfffffff0, RegisterObj::DiagOnly, 
							 _segBus0.getRegisterTable().getReg(SEG0::CPID::SEG_DIAG),
							 &_segBus0.getRegisterTable().getReg(SEG0::CPID::SQR_BIST_DPTH), s0Itr));
	rset.insert(RegisterObj(getInstrTypeInfo(), "CPI_Seg0", 0x03fffffc, RegisterObj::DiagOnly, 
							 _segBus0.getRegisterTable().getReg(SEG0::CPID::SQR_BIST_DPTH),
							 &_segBus0.getRegisterTable().getReg(SEG0::CPID::SEG_DIAG), s0Itr));
	rset.insert(RegisterObj(getInstrTypeInfo(), "CPI_Seg0", 0xffffffff, RegisterObj::BasicTest, 
							 _segBus0.getRegisterTable().getReg(SEG0::CPID::PTP_LOG_MSK2),
							 &_segBus0.getRegisterTable().getReg(SEG0::CPID::PTP_LOG_CMP2), s0Itr));
	rset.insert(RegisterObj(getInstrTypeInfo(), "CPI_Seg0", 0xffffffff, RegisterObj::BasicTest, 
							 _segBus0.getRegisterTable().getReg(SEG0::CPID::PTP_LOG_CMP2),
							 &_segBus0.getRegisterTable().getReg(SEG0::CPID::PTP_LOG_MSK2), s0Itr));
	// SegBus1
	rset.insert(RegisterObj(getInstrTypeInfo(), "CPI_SegIf", 0xfffffff0, RegisterObj::DiagOnly, 
							 _segBus1.getRegisterTable().getReg(SEG1::CPID::SEG_DIAG),
							 &_segBus1.getRegisterTable().getReg(SEG1::CPID::DSQ_MEM_P), sbItr));
	rset.insert(RegisterObj(getInstrTypeInfo(), "CPI_SegIf", 0xffffffff, RegisterObj::BasicTest, 
							_segBus1.getRegisterTable().getReg(SEG1::CPID::JTAG_RD0),
							&_segBus1.getRegisterTable().getReg(SEG1::CPID::JTAG_RD1), sbItr));
	// add in the ErrorSync register using a Write SEG_STATL=1.
	rset.insert(RegisterObj(getInstrTypeInfo(), "CPI_SegIf", 0x0000001, RegisterObj::WrErrSync, 
							_segBus1.getRegisterTable().getReg(SEG1::CPID::SEG_STATL)));
}

void AdapterCPId::addTestHydrants(Core::TestSupport::HydrantSet &hset) const
{
	Core::TestSupport::RegRsrcIter sbItr;
	CpiRegBus &cBus(_busAccess->cpiBus1());
 	if (cBus.getBaseMask().empty()) // If no rsrcs assigned, create bus based iterator.
	  sbItr = new Core::TestSupport::BusInstrIter(getInstrTypeInfo(), cBus.getName(false));
	else
	  sbItr = new TestSupport::SegBusRegRsrcIter(getInstrTypeInfo(), 1);

	using namespace Core::TestSupport;
	using namespace PHX_DADAPTER;

	RegisterObj mfifoDat(getInstrTypeInfo(), "CPI_SegIf", 
						 SEG1::CPID::DSQ_MFIFO_DAT, RegisterObj::MemoryPort, 
						 _segBus1.getRegisterTable().getReg(SEG1::CPID::DSQ_MFIFO), 0, sbItr);
	RegisterObj mfifoPtr(getInstrTypeInfo(), "CPI_SegIf", SEG1::CPID::DSQ_MFIFO_P_ADR,
						 RegisterObj::AddrPointer+RegisterObj::DoNotTest,
						 _segBus1.getRegisterTable().getReg(SEG1::CPID::DSQ_MFIFO_P), 0, sbItr);
	HydControlReg mfifoHyd(new BasicMemAddrReg(mfifoPtr, SEG1::CPID::DSQ_MFIFO_P_ADR));
	hset.insert(TestHydrant("CPI_MFIFO", mfifoDat, mfifoHyd));

	RegisterObj lfsrDat(getInstrTypeInfo(), "CPI_SegIf", 
						SEG1::CPID::SEG_LFSR_SEED, RegisterObj::MemoryPort, 
						_segBus1.getRegisterTable().getReg(SEG1::CPID::SEG_LFSR), 0, sbItr);
	RegisterObj lfsrCsr(getInstrTypeInfo(), "CPI_SegIf", 0, 
						RegisterObj::AddrPointer+RegisterObj::DoNotTest,
						_segBus1.getRegisterTable().getReg(SEG1::CPID::CMDQ_STAT), 0, sbItr);
	HydControlReg lfsrHyd(new Phoenix::TestSupport::CpiLfsrHydCtrlReg(lfsrDat, lfsrCsr, SEG1::CPID::CMDQ_STAT_LFSR_ERR));
	hset.insert(TestHydrant("CPI_LFSR", lfsrDat, lfsrHyd));
}

void AdapterCPId::proValidateState(Core::HWContext &hwc, Core::InstrumentConfig::SystemState sstate)
{
}

void AdapterCPId::proStoreStateValues(Core::HWContext &hwc, Core::InstrumentConfig::SystemState sstate)
{
}

//-----------------------------------------------------------------------
//-----------------------------------------------------------------------
AdapterCPId::Seg1JTagPort::Seg1JTagPort(Core::JTagMaster &m, int p, const std::string &n, Core::RegisterBus &b):
	CpiJTagPort(m,p,n,b)
{
}

AdapterCPId::Seg1JTagPort::~Seg1JTagPort()
{
}

unsigned int AdapterCPId::Seg1JTagPort::_calcFunc(unsigned int func) const
{
	//XXXX
	return func + 0x100;
}

//-----------------------------------------------------------------------
//-----------------------------------------------------------------------
AdapterCPId::CPIdRegBus::CPIdRegBus(const Core::InstrumentInfo &iInfo, int id, 
									Phoenix::InstrumentPciFabric &pci, const XDB::RegisterTable &xdb):
	CpiRegBus(iInfo, id, pci, xdb)
{
}

AdapterCPId::CPIdRegBus::~CPIdRegBus()
{
}

// CPId must use 32bit access as it sits on a 32bit PCI bus.
void AdapterCPId::CPIdRegBus::write64(unsigned int hwaddr, Cosmos::ulong64 value)
{
	RegisterBus::write64(hwaddr, value);
}

Cosmos::ulong64 AdapterCPId::CPIdRegBus::read64(unsigned int hwaddr)
{
	return RegisterBus::read64(hwaddr);
}

void AdapterCPId::updateSegRegTbl(int segId, const XDB::RegisterTable &regs) 
{
	switch(segId) {
	case 0: _busAccess->cpiBus0().updateRegTable(regs); return;
	case 1: _busAccess->cpiBus1().updateRegTable(regs); return;
	default:
		std::stringstream detail;
		detail<<"SegId "<<segId;
		COSMOS_THROW(Cosmos::RuntimeError, 
					 (getInstrName()+":updateSegRegTbl Invalid Id"), detail.str());
	}
}

void AdapterCPId::updateDmdRegTbl(const XDB::RegisterTable &regs) 
{
	_dmdBus.updateRegTable(regs);
}

//-----------------------------------------------------------------------
void AdapterCPId::print(std::ostream &str) const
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
