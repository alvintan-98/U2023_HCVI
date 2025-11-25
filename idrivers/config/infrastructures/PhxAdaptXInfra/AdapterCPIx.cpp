/*************************************************************************\
* (c) Copyright 2010-2025, Cohu Inc.                                      *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in writing *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.                                     *
*   All Rights Reserved.                                                  *
\*************************************************************************/
#include "AdapterCPIx.h" // Assure can compile standalone
#include "instrument_generic/generic/Instrument.h"
#include "testerbus/manager/InstrumentTable.h"
#include "testerbus/manager/TesterBusIf.h"
#include "config/infrastructures/PhxInfrastruc/databus/CpiRegMirror.h"
#include "config/infrastructures/PhxInfrastruc/databus/CpiRegVerilogSim.h"
#include "config/infrastructures/PhxInfrastruc/databus/CpiTestSupport.h"
#include "cosmlib/string_util/OStreamFlags.h"
#include "AdaptXPowerIta.h"
#include <iomanip>
#include "XSysHugeReg.h"

// This is the only place that should be installing the XADAPTER registerTable.
#define INSTALL_REGTABLE 1
#include "registers/PHX_XADAPTER.h"
#undef INSTALL_REGTABLE

using namespace LTXC;
using Phoenix::AdapterCPIx;


	// Register tables for the CPIx only registers.

static XDB::RegisterTable &seg0Regs()
{
	static XDB::RegisterTable *instance = new XDB::RegisterTable("CPIX_Seg0", PHX_XADAPTER::SEG0::installRegTable);

	return *instance;
}

static XDB::RegisterTable &seg1Regs()
{
	static XDB::RegisterTable *instance = new XDB::RegisterTable("CPIX_Seg1", PHX_XADAPTER::SEG1::installRegTable);

	return *instance;
}


//-----------------------------------------------------------------------------
namespace {
	// Bit defines to be moved into the header file.
	const XDB::REG_MASK_TYPE SEG0_STATL_TOUT_STAT  = 0x00000002;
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
	// BusAccess modules:
	//  Real HW module.
	class HwAccess : public AdapterCPIx::BusAccess {
		class SegNoRsrc : public Phoenix::CpiRegBus {
		public:
			SegNoRsrc(const Core::InstrumentInfo &iInfo, int id,
					  Phoenix::InstrumentPciFabric &pci, const XDB::RegisterTable &rtbl):
				Phoenix::CpiRegBus(iInfo,id,pci,rtbl) {}

			unsigned int mapToHw(unsigned int funcC, Core::RegisterBus::RegException&, Core::Register&, bool) {
				return funcC & (_hwMask | FuncMask); // open full access, Resource is not used on CPIx.
			}
		private: // Disallow copies of any kind.
			SegNoRsrc(const SegNoRsrc&);
			SegNoRsrc &operator=(const SegNoRsrc&);
		};

		Phoenix::InstrumentPciFabric &_instrPci;
		Phoenix::CpiRegBus _cpiBus0;
		SegNoRsrc _cpiBus1;
		//Phoenix::CpiRegBus _cpiBus1;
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
	class MirAccess : public AdapterCPIx::BusAccess {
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
	class VSimAccess : public AdapterCPIx::BusAccess {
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
	AdapterCPIx::BusAccess *determineAccess(const Core::InstrumentInfo &iInfo, 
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

	const char *determineFpga(Phoenix::CPIxRegisterMapper::StrapMode smode) {
		return (((int) smode & Phoenix::CPIxRegisterMapper::CPIxp) 
				? "CPIxp" : "CPIx");
	}
}

//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
AdapterCPIx::AdapterCPIx(const Core::InstrumentInfo &iInfo, Phoenix::InstrumentPciFabric &instrPci,
						 Phoenix::CPIxRegisterMapper::StrapMode smode, 
						 Phoenix::CPIxRegisterMapper::BigRemapper *bRdr,
			                         unsigned int xSlot):
	InstrumentBusSM(iInfo, "CPIx"), _xBusSM(0),
	_busAccess(determineAccess(iInfo, instrPci)),
	_segBus0(_busAccess->cpiBus0().registerToBusManager()),
	_segBus1(_busAccess->cpiBus1().registerToBusManager()),
	_xRegMapper(_busAccess->cpiBus1(), instrPci, smode, bRdr),
	_bigBus1(_xRegMapper.getBigBus(false).registerToBusManager()),
	_bigBus2(_xRegMapper.getBigBus(true).registerToBusManager()),
	_hugeBus(_xRegMapper.getHugeBus().registerToBusManager()),
	_pciCfgBus(instrPci.getCpiDevice(), "CpiCfgBus"),
	_eventLink(iInfo, instrPci, _segBus0, _segBus1),
	_serialMutexS1((iInfo.getName()+"_SerialSeg1").c_str()), 
	_i2cPort0(_serialMutexS1, 0, "CpiId", _segBus1), 
	_i2cPort1(_serialMutexS1, 1, "CpiB1", _segBus1), 
	_i2cPort2(_serialMutexS1, 2, "CpiB2", _segBus1), 
	_spiPort0(_serialMutexS1, 0, "Spi0", _segBus1), 
	_spiPort1(_serialMutexS1, 1, "Spi1", _segBus1), 
	_spiPort2(_serialMutexS1, 2, "Spi2", _segBus1), 
	_jtagMaster(iInfo, "Master", _serialMutexS1),
	_jtagPort0(_jtagMaster, CPIxJTag::Port0, "JTag0", _segBus1), 
	_jtagPort1(_jtagMaster, CPIxJTag::Port1, "JTag1", _segBus1),
	_brdIdEep(iInfo, "InstrId", _i2cPort0, 0, 8192, 32),
	_dataFlash(iInfo, "DataFlash", _spiPort0,    0x800000, 256, 32),
	_codeFlash(iInfo, "CodeFlash", instrPci.getCpiLoadPort().getSpiBus(), 0x800000, 256, 5),
	_instIdEep(new CpiIdEep(iInfo, CpiIdEep::InstrId, _brdIdEep)),
	_instrHist(new CpiFlash(iInfo, CpiFlash::History, _dataFlash)),
	_calStore(iInfo, CpiFlash::CalData, _dataFlash),
	_cpiFpga(iInfo, determineFpga(smode), _codeFlash, instrPci.getCpiLoadPort()),
	_adaptIdEep(new CpiIdEep(iInfo, CpiIdEep::AdapterId, _brdIdEep)),
	_xSlot(xSlot)
{
	_adaptIdEep.registerId(_adapterId); // Id for the adapterBoard.

	// Register all our buses.  Assure tables are filled in proper order.
	_regBuses.push_back(&_segBus0);
	_regBuses.push_back(&_segBus1);
	_regBuses.push_back(&_bigBus1);
	if (_xRegMapper.hasBus2()) // Only register Bus2 if it exists.
		_regBuses.push_back(&_bigBus2);
	if (_xRegMapper.hasHugeBus()) // Only register hugeBus if it exists.
		_regBuses.push_back(&_hugeBus);
	_regBuses.push_back(&_pciCfgBus.registerToBusManager());
	_i2cBuses.push_back(&_i2cPort0);
	_i2cBuses.push_back(&_i2cPort1);
	_i2cBuses.push_back(&_i2cPort2);
	_jtagPorts.push_back(&_jtagPort0);
	_jtagPorts.push_back(&_jtagPort1);

	// Register Spi port 1 and 2 for generic Debug access.
	registerSpiBusForDebugAccess(_spiPort1); 
	registerSpiBusForDebugAccess(_spiPort2);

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
	_cpiFpga.setJTagDevice(*new Core::JTagDevice(_jtagPort0, _cpiFpga.getName(), 1, 
												 Core::JTagDevice::getControl("EP2AGX")));
	// Create DataSequencer object
	_busAccess->cpiBus1().createDataSeqManager(_busAccess->cpiBus0()); // We need bus0 to write and read seg0 registers

	// Register our mirrored status bits.
	// ** BITS that are not registered are DISABLED from mirroring. 
	//  This assures only requested information is mirrored (which consumes bandwidth).
	//  NOTE: This needs to include Driver level interuptable (DMA) status.
	{
		using namespace PHX_XADAPTER::SEG0::CPIX;
		_busAccess->cpiBus0().registerStatusItem(CpiSeg0_Mirror::TOUT_STAT,  Core::HwStatus::Error, SEG0_STATL, SEG0_STATL_TOUT_STAT, 0,true);
		_busAccess->cpiBus0().registerStatusItem(CpiSeg0_Mirror::INT_WCHDOG, Core::HwStatus::Error, SEG0_STATL, SEG0_STATL_INT_WCHDOG,0,true);
		_busAccess->cpiBus0().registerStatusItem(CpiSeg0_Mirror::IPIFC_ERR,  Core::HwStatus::Error, SEG0_STATL, SEG0_STATL_IPIFC_ERR, 0,true);
		_busAccess->cpiBus0().registerStatusItem(CpiSeg0_Mirror::IPFRM_ERR,  Core::HwStatus::Error, SEG0_STATL, SEG0_STATL_IPFRM_ERR, 0,true);
		_busAccess->cpiBus0().registerStatusItem(CpiSeg0_Mirror::IPLEN_ERR,  Core::HwStatus::Error, SEG0_STATL, SEG0_STATL_IPLEN_ERR, 0,true);
		_busAccess->cpiBus0().registerStatusItem(CpiSeg0_Mirror::IPPSN_ERR,  Core::HwStatus::Error, SEG0_STATL, SEG0_STATL_IPPSN_ERR, 0,true);
		_busAccess->cpiBus0().registerStatusItem(CpiSeg0_Mirror::IPTTY_ERR,  Core::HwStatus::Error, SEG0_STATL, SEG0_STATL_IPTTY_ERR, 0,true);
		_busAccess->cpiBus0().registerStatusItem(CpiSeg0_Mirror::IPBEN_ERR,  Core::HwStatus::Error, SEG0_STATL, SEG0_STATL_IPBEN_ERR, 0,true); 
		_busAccess->cpiBus0().registerStatusItem(CpiSeg0_Mirror::IPENA_STAT, Core::HwStatus::Info,  SEG0_STATL, SEG0_STATL_IPENA_STAT,0,true);
		_busAccess->cpiBus0().registerStatusItem(CpiSeg0_Mirror::IPTRG_STAT, Core::HwStatus::Info,  SEG0_STATL, SEG0_STATL_IPTRG_STAT,0,true);
		_busAccess->cpiBus0().registerStatusItem(CpiSeg0_Mirror::OPCMD_ERR,  Core::HwStatus::Error, SEG0_STATL, SEG0_STATL_OPCMD_ERR, 0,true); 
		_busAccess->cpiBus0().registerStatusItem(CpiSeg0_Mirror::OPARB_ERR,  Core::HwStatus::Error, SEG0_STATL, SEG0_STATL_OPARB_ERR, 0,true);
		_busAccess->cpiBus0().registerStatusItem(CpiSeg0_Mirror::OPLEN_ERR,  Core::HwStatus::Error, SEG0_STATL, SEG0_STATL_OPLEN_ERR, 0,true);
		_busAccess->cpiBus0().registerStatusItem(CpiSeg0_Mirror::OPCRD_ERR,  Core::HwStatus::Error, SEG0_STATL, SEG0_STATL_OPCRD_ERR, 0,true);
		_busAccess->cpiBus0().registerStatusItem(CpiSeg0_Mirror::OPENA_STAT, Core::HwStatus::Info,  SEG0_STATL, SEG0_STATL_OPENA_STAT,0,true);
		_busAccess->cpiBus0().registerStatusItem(CpiSeg0_Mirror::OPTRG_STAT, Core::HwStatus::Info,  SEG0_STATL, SEG0_STATL_OPTRG_STAT,0,true);
		_busAccess->cpiBus0().registerStatusItem(CpiSeg0_Mirror::EVLNK_ERR,  Core::HwStatus::Error, SEG0_STATL, SEG0_STATL_EVLNK_ERR, 0,true);
		_busAccess->cpiBus0().registerStatusItem(CpiSeg0_Mirror::EVCHK_ERR,  Core::HwStatus::Error, SEG0_STATL, SEG0_STATL_EVCHK_ERR, 0,true);
		_busAccess->cpiBus0().registerStatusItem(CpiSeg0_Mirror::EVADN_STAT, Core::HwStatus::Info,  SEG0_STATL, SEG0_STATL_EVADN_STAT,0,true);
		_busAccess->cpiBus0().registerStatusItem(CpiSeg0_Mirror::EVALC_STAT, Core::HwStatus::Info,  SEG0_STATL, SEG0_STATL_EVALC_STAT,0,true);
		_busAccess->cpiBus0().registerStatusItem(CpiSeg0_Mirror::EVPLC_STAT, Core::HwStatus::Error, SEG0_STATL, SEG0_STATL_EVPLC_STAT,0,true);

		_busAccess->cpiBus0().registerStatusItem(CpiSeg0_Mirror::DSQ1ST_ERR, Core::HwStatus::Error, SEG0_STATU, SEG0_STATU_DSQ1ST_ERR,0,true);
		_busAccess->cpiBus0().registerStatusItem(CpiSeg0_Mirror::DSQ1SD_ERR, Core::HwStatus::Error, SEG0_STATU, SEG0_STATU_DSQ1SD_ERR,0,true);
		_busAccess->cpiBus0().registerStatusItem(CpiSeg0_Mirror::DSPLL_ERR,  Core::HwStatus::Error, SEG0_STATU, SEG0_STATU_DSPLL_ERR, 0,true);
		_busAccess->cpiBus0().registerStatusItem(CpiSeg0_Mirror::DSPLL_STAT, Core::HwStatus::Info,  SEG0_STATU, SEG0_STATU_DSPLL_STAT,0,true);
		_busAccess->cpiBus0().registerStatusItem(CpiSeg0_Mirror::DSINI_DONE, Core::HwStatus::Error, SEG0_STATU, SEG0_STATU_DSINI_DONE,0,true);
	}
	{
		using namespace PHX_XADAPTER::SEG1::CPIX;
		_busAccess->cpiBus1().registerStatusItem(CpiSegX_Mirror::DMA_ERR,  Core::HwStatus::Error, SEG_STATL, SEG_STATL_DMA_ERR, 0,true);
		_busAccess->cpiBus1().registerStatusItem(CpiSegX_Mirror::DMA_BUSY, Core::HwStatus::Busy,  SEG_STATL, SEG_STATL_DMA_BUSY,0,true);
		_busAccess->cpiBus1().registerStatusItem(CpiSegX_Mirror::STP_ERR,  Core::HwStatus::Error, SEG_STATL, SEG_STATL_STP_ERR, 0,true);
		_busAccess->cpiBus1().registerStatusItem(CpiSegX_Mirror::STP_BUSY, Core::HwStatus::Busy,  SEG_STATL, SEG_STATL_STP_BUSY,0,true);
		_busAccess->cpiBus1().registerStatusItem(CpiSegX_Mirror::SEG_ERR,  Core::HwStatus::Error, SEG_STATL, SEG_STATL_SEG_ERR, 0,true);
		_busAccess->cpiBus1().registerStatusItem(CpiSegX_Mirror::SGB_OFF,  Core::HwStatus::Error, SEG_STATL, SEG_STATL_SGB_OFF, 0,true);
		_busAccess->cpiBus1().registerStatusItem(CpiSegX_Mirror::DSQ_ERR,  Core::HwStatus::Error, SEG_STATL, SEG_STATL_DSQ_ERR, 0,true);
		_busAccess->cpiBus1().registerStatusItem(CpiSegX_Mirror::DSQ_BUSY, Core::HwStatus::Busy,  SEG_STATL, SEG_STATL_DSQ_BUSY,0,true);
		_busAccess->cpiBus1().registerStatusItem(CpiSegX_Mirror::MF_DATA,  Core::HwStatus::Info,  SEG_STATL, SEG_STATL_MF_DATA, 0,true);
		_busAccess->cpiBus1().registerStatusItem(CpiSegX_Mirror::DAC_NZ,   Core::HwStatus::Busy,  SEG_STATL, SEG_STATL_DAC_NZ,  0,true);

		_busAccess->cpiBus1().registerStatusItem("XCSR_ERR", Core::HwStatus::Error, SEG_STATL, SEG_STATL_XERR, 0,true);
	}
}

AdapterCPIx::~AdapterCPIx()
{
	delete _busAccess;
}

void AdapterCPIx::establishXBusSM(Core::InstrumentBusSM &xBSM)
{
	_xBusSM = &xBSM;

	// Transfer Xseries::BusSM registration to the Cpi adapter for system visibility.
	const RegBusTable &xRegs(_xBusSM->getRegBuses());
	for(unsigned int i(2); i<xRegs.size(); ++i) // Big/Huge handled explicitly above as index[2,3].
		_regBuses.push_back(xRegs[i]);
	const I2cBusTable &i2cBuss(_xBusSM->getI2cBuses());
	for(unsigned int i(0); i<i2cBuss.size(); ++i)
		_i2cBuses.push_back(i2cBuss[i]);
	const JTagPortTable &jPorts(_xBusSM->getJTagPorts());
	for(unsigned int i(0); i<jPorts.size(); ++i)
		_jtagPorts.push_back(jPorts[i]);
}

//---------------------------------------------------------------------------
void AdapterCPIx::instantiateDrivers(Core::InstrumentTypeInfo &tInfo, bool registerPower)
{ // Instantiate our instrument TYPE ITA drivers. 
	if (registerPower)
        new AdaptXPower(tInfo);		// Our Power control interface, with default 200-400khz (312.5dflt) setup
}

//---------------------------------------------------------------------------
bool AdapterCPIx::isAlive(Core::HWContext &hwc, std::ostream *str) const
{
	bool alive(false);
	if (_state >= Instanciated) {
		Core::Register &reg(hwc.getRegister());
		using namespace PHX_XADAPTER::SEG0; // Set to Segment0 access.
		reg.setRegisterBus(_segBus0);
		reg.write(CPIX::SEG_DIAG, 0x1936);
		unsigned int hwr1 = reg.read(CPIX::FPGA_REV);
		unsigned int dbg1 = reg.read(CPIX::SEG_DIAG);
		reg.write(CPIX::SEG_DIAG, 0xa73f);
		unsigned int hwr2 = reg.read(CPIX::FPGA_REV);
		unsigned int dbg2 = reg.read(CPIX::SEG_DIAG);
		alive = ((hwr1 == hwr2) && 
				 ((dbg1 & 0xffff) == 0x1936) &&
				 ((dbg2 & 0xffff) == 0xa73f));
		alive |= hwc.isSimMode();
	}
	if (str) *str << getStateString(alive);
	return alive;
}

double AdapterCPIx::getTemp(Core::HWContext &hwc, bool hot) const
{
	return getSensorMgr().read((hot) ? 0 : 1, hwc);
}

bool AdapterCPIx::hasTemp(bool hot) const
{
	return getSensorMgr().isSensorAvailable((hot) ? 0 : 1);
}

std::string AdapterCPIx::getUid(Core::HWContext &hwc)
{
	_dataFlash.isAvailable(hwc);
	if (!_dataFlash.getUid().empty())
		return _dataFlash.getUid();	// Return UID if it has one.
	return ""; // Otherwise return an empty string.
}

Core::Eeprom *AdapterCPIx::findEeprom(const std::string &name, std::string *nameList)
{
	Cosmos::Token tok(name.c_str());
	if (tok == "Code")    return &_codeFlash;
	if (tok == "Data")    return &_dataFlash;
	if (tok == "Id")      return &_brdIdEep;
	if (nameList && name.empty()) *nameList = "Code,Data,Id";
	return 0; 
}

//----------------------------------------------------------------------
void AdapterCPIx::displayExtra(Core::HWContext &hwc, std::ostream &str, 
							  Core::ConfigDisplay::Flags flgs, const std::string &offs) const
{
	if (flgs & Core::ConfigDisplay::Extra) {
		_busAccess->instrFabric().displayConfig(str, true, offs);
		_jtagMaster.displayConfig(hwc, str, flgs, offs);
	}
}

//----------------------------------------------------------------------
Phoenix::InstrumentPciFabric &AdapterCPIx::getPciFabric()
{
	return _busAccess->instrFabric();
}

Core::RegisterBus &AdapterCPIx::getAssignedRegBus(int rsrcNum)
{	// Return the system provided version which could be shadowed.
	const RegBusTable &regTbl(getRegBuses());
	for(unsigned int i(0); i < regTbl.size(); ++i)
		if (regTbl[i]->getBaseMask()[rsrcNum])
			return *regTbl[i];

	if (_busAccess->cpiBus0().getBaseMask()[rsrcNum]) return _segBus0; 
	if (_busAccess->cpiBus1().getBaseMask()[rsrcNum]) return _segBus1; 
	if (_xRegMapper.getBigMask(false)[rsrcNum]) return _bigBus1; 
	if (_xRegMapper.getBigMask(true)[rsrcNum]) return _bigBus2; 
	if (_xRegMapper.getHugeMask()[rsrcNum]) return _hugeBus; 
	return Core::RegisterBus::getNullBus();
}

Core::RegisterBus &AdapterCPIx::getHugeXBus()
{ 
	return _hugeBus;
}

Core::RegisterBus &AdapterCPIx::getBigXBus()
{
	return _bigBus1;
}

Core::RegisterBus &AdapterCPIx::getBigXBus2()
{
	return _bigBus2;
}

void AdapterCPIx::getThreadableRsrcTable(Core::InstrumentBase::ThreadableRsrcTable &tTbl)
{
    tTbl.push_back(_busAccess->cpiBus0().getBaseMask()); // Index0 is always the Seg0 - SlotID
    Cosmos::BitMask brdMsk(getInstrInfo().getRsrcId().getMask()); // Get the instrument Mask
    brdMsk -= getSlotId(); // Knock out the slotId resource.
    tTbl.push_back(brdMsk);
}

Core::SPI_Bus &AdapterCPIx::allocateSpiPort(int portId) 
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

bool AdapterCPIx::validId(Core::HWContext &hwc)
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

void AdapterCPIx::initBus(const Cosmos::BitMask &seg1, 
						  const Cosmos::BitMask &big1, 
						  const Cosmos::BitMask &big2, 
						  const Cosmos::BitMask &huge)
{
	Cosmos::BitMask seg0;  seg0 += getSlotId(); // Establish our bus/resource assignment.
	_busAccess->cpiBus0().setupBusInfo(seg0);
	_busAccess->cpiBus1().setupBusInfo(seg1);
	_xRegMapper.setBigMask(big1,false);
	_xRegMapper.setBigMask(big2,true);
	_xRegMapper.setHugeMask(huge);
}

void AdapterCPIx::updateXRegTbl(const XDB::RegisterTable &regs, bool hugebus2) 
{
	_xRegMapper.updateRegTbl(regs, hugebus2);
}

void AdapterCPIx::assignHugeBus(Core::InstrumentModule &mod)
{
	mod.setRsrcList(_xRegMapper.getHugeMask()); // Have module build a RsrcId for the HugeBus Rsrcs.
	_hugeBus.assignRsrcId(mod.getRsrcId()); // Assign this rsrcId to the bus.
}

void AdapterCPIx::assignBigXBus(Core::InstrumentModule &mod, bool bus2)
{
	if (!_xRegMapper.getBigMask(bus2).empty())
		mod.setRsrcList(_xRegMapper.getBigMask(bus2)); // Have module build a RsrcId for the bigBus Rsrcs.
	else {
		const Core::ResourceId &modId(mod.getRsrcId());
		if (modId.getMask().empty() || 
			modId.getMask().hasIntersect(getInstrInfo().getRsrcId().getMask()))
			return;				// Nothing to assign.

		_xRegMapper.setBigMask(mod.getRsrcId().getMask(), bus2);
	}
	if (bus2) _bigBus2.assignRsrcId(mod.getRsrcId()); // Assign this rsrcId to the bus.
	else      _bigBus1.assignRsrcId(mod.getRsrcId()); // Assign this rsrcId to the bus.
}

void AdapterCPIx::finalizeConstruction(bool needXBusSM)
{
	if (needXBusSM && (_xBusSM == 0))
		COSMOS_THROW(Cosmos::RuntimeError, 
					 (getInstrName()+":finalizeConstruction xBusSM not established."),"");

	// After all done, establish the Ima EventLink for our slot.
	getPciFabric().registerEventLink(_eventLink);
}

void AdapterCPIx::validateCPIx(Core::HWContext &hwc)
{
	_jtagMaster.configure(); // Configure JTag (without HW access).

	_jtagMaster.validatePorts(hwc); // Validate jtag chains to allow FPGA setup.
}

void AdapterCPIx::busInit()
{
	if (_xBusSM) 
		_xBusSM->busInit(); 
	Cosmos::BitMask msk, emptyMsk;
	msk += getBaseRsrc();	// Default setup for boot process, only seg1 gets a rsrc.
	initBus(msk, emptyMsk, emptyMsk, emptyMsk);

	// fill in label
	Cosmos::BitMask slot;
	slot += getInstrInfo().getSlotId();
	Core::TesterBus::InstrumentTable::getInstrumentTable().setLabel("PHX", slot);
}

//-----------------------------------------------------------------------
void AdapterCPIx::powerOnReset(Core::HWContext &hwc)
{
	// GLBL reset shuts down poller, not need for manual disable.
	//reg.write(CKR_RST, CKR_RST_LCL_RST); // Hard reset external board only.
	//disablePoller(hwc); // Assure Poller is disabled prior to reseting board.

	Core::Register &reg(hwc.getRegister());
	using namespace PHX_XADAPTER::SEG0::CPIX; // Set to Segment0 access.
	reg.setRegisterBus(_segBus0);
	reg.read(CKR_RST); // Read before to assure reset is processed next. ** Cannot read after until delay is processed.
	reg.write(CKR_RST, CKR_RST_LCL_RST | CKR_RST_GLBL_RST); // Hard reset internal CPI / external board.
	Cosmos::MicroSecDelay::wait(50); // Wait 50us before any read/writes to CPI
	getPciFabric().getCpiDevice().reloadPwrOnState(hwc); // Refresh internal Cpi data.
	if (_xBusSM) _xBusSM->powerOnReset(hwc); // Have X-board reset also.
	hwc.usDelay() |= 100000;	// Wait 100ms for reset to settle out.
}

//-----------------------------------------------------------------------
void AdapterCPIx::configInitialize(Core::HWContext &hwc, Core::InstrumentConfig::ConfigMode cmode)
{
	if (cmode >= Load)
		disablePoller(hwc);	// Assure poller is disabled prior to loading FPGA's

	InstrumentBusSM::configInitialize(hwc, cmode);
}

// Finalize the config (occurs 1 time object instance & after powerOnReset).
void AdapterCPIx::configFinalize(Core::HWContext &hwc, Core::InstrumentConfig::ConfigMode cmode)
{
	if (_state == Configured) {
		Core::Register &reg(hwc.getRegister());
		{
			using namespace PHX_XADAPTER::SEG0::CPIX; // Set to Segment0 access.
			reg.setRegisterBus(_segBus0);

			// Reset must be done coherently across all boards when CPI is reloaded.
			//  This is handled with cmiServer / powerOnReset control.

			reg.write(SEG0_STATL, SEG0_STATL_TOUT_STAT); // Clear Seg0 timeout status.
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
			using namespace PHX_XADAPTER::SEG1::CPIX;
			reg.setRegisterBus(_segBus1);
			reg.write(SBUS_STAT, (SBUS_STAT_SB_OFF  |
								  SBUS_STAT_SB_TO  |
								  SBUS_STAT_P0_TO));
			reg.write(STP_CSR, (STP_CSR_RD_ERR  |
								STP_CSR_P0_ERR  |
								STP_CSR_SQ_ERR));
			reg.write(XCAGE, (XCAGE_SLOT_WE | (_xSlot << XCAGE_SLOT_OFFSET) |
						XCAGE_CAGE_WE | (0x0 << XCAGE_CAGE_OFFSET)));
		}
		InstrumentBusSM::configFinalize(hwc, cmode);

		if (_state == IsAlive) { // Set the FPGA Design rev to allow for SW revision checking.
			using namespace PHX_XADAPTER::SEG0; // Set to Segment0 access.
			Core::Register &reg(hwc.getRegister());
			reg.setRegisterBus(_segBus0);
			unsigned int designRev(reg.read(CPIX::FPGA_REV));
			unsigned int   pureRev(designRev & (CPIX::FPGA_REV_MAJOR | CPIX::FPGA_REV_MINOR));
			setFpgaDesignRev(_cpiFpga, designRev, pureRev);

			getSensorMgr().registerSensors(hwc, *this);
			_adaptIdEep.updateInstrId(hwc);

            _cpiFpga.updateOTPName(hwc); // Assure the CPI type name is valid to support bad-image recovery.

			reg.setRegisterBus(_segBus1);
			if (!_xRegMapper.validateStrapping(reg))
				_state = ConfigError;
		}
	}
}


void AdapterCPIx::disablePoller(Core::HWContext &hwc)
{
	Core::HwAccess s0Reg;
	s0Reg.setRegisterBus(_segBus0);
	Core::Register &reg(hwc.getRegister());
	reg.setRegisterBus(_segBus0);
	_busAccess->cpiBus0().setupStatusPoller(false, reg, s0Reg, 0);
	reg.setRegisterBus(_segBus1);
	_busAccess->cpiBus1().setupStatusPoller(false, reg, s0Reg, 0);
	XSysHugeReg::initRsrcTbls();
}

void AdapterCPIx::initializeMirror(Core::HWContext &hwc, bool instReady)
{
	Core::HwAccess s0Reg;
	s0Reg.setRegisterBus(_segBus0);
	Core::Register &reg(hwc.getRegister());
	reg.setRegisterBus(_segBus0);
	bool enabled(_busAccess->cpiBus0().setupStatusPoller(true, reg, s0Reg, 0));
	reg.setRegisterBus(_segBus1);
	_busAccess->cpiBus1().setupStatusPoller(enabled, reg, s0Reg, instReady);
	XSysHugeReg::initRsrcTbls();
}

//-----------------------------------------------------------------------
// Initalize the CPId (may occur multiple times after power-on).
void AdapterCPIx::selfInit(Core::HWContext &hwc)
{
	selfReset(hwc);
	_busAccess->cpiBus0().init(hwc);
	_busAccess->cpiBus1().init(hwc);
}

// Reset from any condition.
void AdapterCPIx::selfReset(Core::HWContext &hwc)
{
	_eventLink.defaultSetup(hwc);
	_busAccess->cpiBus0().reset(hwc);
	_busAccess->cpiBus1().reset(hwc);

	Core::Register &reg(hwc.getRegister());
	using namespace PHX_XADAPTER::SEG1::CPIX;
	reg.setRegisterBus(_segBus1); // Hardwire DUT_SITE_ON for now.
	reg.write(XMISC, (XMISC_DUT_SITE_ON_OVR_WE | XMISC_DUT_SITE_ON_OVR));
}

bool AdapterCPIx::checkAndClearStatus(Core::TesterBus::ErrorStatus &estat)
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
		using namespace PHX_XADAPTER::SEG0::CPIX; // Set to Segment0 access.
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

		unsigned int seg0EventCheckMask(SEG0_STATL_EVLNK_ERR  |
										SEG0_STATL_EVCHK_ERR  |
										SEG0_STATL_EVADN_STAT |
										SEG0_STATL_EVALC_STAT |
										SEG0_STATL_EVPLC_STAT);
		if (_eventLink.evsRsrcId().getMask().empty()) // Indepentent CPI usage (Eg. NightHawk instrument).
			seg0EventCheckMask =0; // Only check if eventlink is active (THCTL env).

		// Process Seg0 error status.
		if (((stat0.w[0] ^ (SEG0_STATL_EVADN_STAT |
							SEG0_STATL_EVALC_STAT |
							SEG0_STATL_EVPLC_STAT)) & (SEG0_STATL_TOUT_STAT  |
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
													   SEG0_STATL_OPCRD_ERR  |
													   seg0EventCheckMask)) ||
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
			if (stat0.w[0] & (SEG0_STATL_IPIFC_ERR  |
							  SEG0_STATL_IPFRM_ERR  |
							  SEG0_STATL_IPLEN_ERR  |
							  SEG0_STATL_IPPSN_ERR  |
							  SEG0_STATL_IPTTY_ERR  |
							  SEG0_STATL_IPBEN_ERR)) {
				detail<<" IPP-PCIe(";
				if (stat0.w[0] & SEG0_STATL_IPIFC_ERR) detail<<" Interface";
				if (stat0.w[0] & SEG0_STATL_IPFRM_ERR) detail<<" Frame";
				if (stat0.w[0] & SEG0_STATL_IPLEN_ERR) detail<<" Length";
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
			if ((stat0.w[0] ^ (SEG0_STATL_EVADN_STAT |
							   SEG0_STATL_EVALC_STAT |
							   SEG0_STATL_EVPLC_STAT)) & seg0EventCheckMask) {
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
		using namespace PHX_XADAPTER::SEG1::CPIX;
		// Process Seg1 error status.
		if (stat1.w[0] & (SEG_STATL_STP_ERR | 
						  SEG_STATL_DMA_ERR | 
						  SEG_STATL_SEG_ERR | 
						  SEG_STATL_SGB_OFF |
						  SEG_STATL_XERR)) {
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
			if (stat1.w[0] & SEG_STATL_XERR) {
				// Process our stepBus error conditions.
				unsigned int sstat = reg.read(XSBB);
				detail<<" XSBB=0x"<<std::hex<<sstat<<std::dec<<"(";
				if (sstat & XSBB_ERR_RSTA)    detail<<" RSTA";
				if (sstat & XSBB_ERR_RSTB)    detail<<" RSTB";
				if (sstat & XSBB_ERR_BCNTL)   detail<<" BCNL";
				if (sstat & XSBB_ERR_BCNTH)   detail<<" BCNH";
				if (sstat & XSBB_ERR_HCNTL)   detail<<" HCNL";
				if (sstat & XSBB_ERR_HCNTH)   detail<<" HCNH";
				if (sstat & XSBB_ERR_TMO_WT)  detail<<" TMOW";
				if (sstat & XSBB_ERR_TMO_RD)  detail<<" TMOR";
				if (sstat & XSBB_ERR_TMO_R2R) detail<<" TMO2";
				if (sstat & XSBB_ERR_ITR)     detail<<" ILLT";
				if (sstat & XSBB_ERR_ROV)     detail<<" ROVF";
				if (sstat & XSBB_ERR_STALL)   detail<<" STAL";
				detail<<" )";
				reg.write(XSBB, (XSBB_ERR_RSTA   | XSBB_ERR_RSTB  | XSBB_ERR_BCNTL  | XSBB_ERR_BCNTH  |
								 XSBB_ERR_HCNTL  | XSBB_ERR_HCNTH | XSBB_ERR_TMO_WT | XSBB_ERR_TMO_RD |
								 XSBB_ERR_TMO_R2R | XSBB_ERR_ITR  | XSBB_ERR_ROV    | XSBB_ERR_STALL));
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
	if ((emask = getPciFabric().getCpiDevice().hasError(&estr,true)) != 0) {
		std::stringstream msg; msg<<"CPIx-PciErrs="<<estr; 
		err = true; estat.insertError(getSlotId(), emask, msg.str()); estr =""; 
	}
	if (_xBusSM) err |= _xBusSM->checkAndClearStatus(estat);

	return err;
}

//--------------------------------------------------------------------------------------
void AdapterCPIx::addTestRegisters(Core::TestSupport::RegisterSet &rset) const
{
	TestSupport::SegBusRegRsrcIter *s0Itr(new TestSupport::SegBusRegRsrcIter(getInstrTypeInfo(), 0));
	CpiRegBus &cBus(_busAccess->cpiBus1());
	Core::TestSupport::RegRsrcIter sbItr;
 	if (cBus.getBaseMask().empty()) // If no rsrcs assigned, create bus based iterator.
		sbItr = new Core::TestSupport::BusInstrIter(getInstrTypeInfo(), cBus.getName(false));
	else 
		sbItr = new TestSupport::SegBusRegRsrcIter(getInstrTypeInfo(), 1);

	using Core::TestSupport::RegisterObj;
	using namespace PHX_XADAPTER;

	// SegBus0
	rset.insert(RegisterObj(getInstrTypeInfo(), "CPI_Seg0", 0xfffffff0, RegisterObj::DiagOnly, 
							 _segBus0.getRegisterTable().getReg(SEG0::CPIX::SEG_DIAG),
							 &_segBus0.getRegisterTable().getReg(SEG0::CPIX::SQR_BIST_DPTH), s0Itr));
	rset.insert(RegisterObj(getInstrTypeInfo(), "CPI_Seg0", 0x03fffffc, RegisterObj::DiagOnly, 
							 _segBus0.getRegisterTable().getReg(SEG0::CPIX::SQR_BIST_DPTH),
							 &_segBus0.getRegisterTable().getReg(SEG0::CPIX::SEG_DIAG), s0Itr));
	rset.insert(RegisterObj(getInstrTypeInfo(), "CPI_Seg0", 0xffffffff, RegisterObj::BasicTest, 
							 _segBus0.getRegisterTable().getReg(SEG0::CPIX::OPA_LOG_MSK3),
							 &_segBus0.getRegisterTable().getReg(SEG0::CPIX::OPA_LOG_CMP3), s0Itr));
	rset.insert(RegisterObj(getInstrTypeInfo(), "CPI_Seg0", 0xffffffff, RegisterObj::BasicTest, 
							 _segBus0.getRegisterTable().getReg(SEG0::CPIX::OPA_LOG_CMP3),
							 &_segBus0.getRegisterTable().getReg(SEG0::CPIX::OPA_LOG_MSK3), s0Itr));

	// SegBus1
	rset.insert(RegisterObj(getInstrTypeInfo(), "CPI_SegIf", 0xfffffff0, RegisterObj::DiagOnly, 
							 _segBus1.getRegisterTable().getReg(SEG1::CPIX::SEG_DIAG),
							 &_segBus1.getRegisterTable().getReg(SEG1::CPIX::DSQ_MEM_P), sbItr));
	rset.insert(RegisterObj(getInstrTypeInfo(), "CPI_SegIf", 0xffffffff, RegisterObj::BasicTest, 
							_segBus1.getRegisterTable().getReg(SEG1::CPIX::JTAG_RD0),
							&_segBus1.getRegisterTable().getReg(SEG1::CPIX::JTAG_RD1), sbItr));

	// add in the ErrorSync register using a Write SEG_STATL=1.
	rset.insert(RegisterObj(getInstrTypeInfo(), "CPI_SegIf", 0x0000001, RegisterObj::WrErrSync, 
							_segBus0.getRegisterTable().getReg(SEG1::CPIX::SEG_STATL)));
}

void AdapterCPIx::addTestHydrants(Core::TestSupport::HydrantSet &hset) const
{
	CpiRegBus &cBus(_busAccess->cpiBus1());
	Core::TestSupport::RegRsrcIter sbItr;
 	if (cBus.getBaseMask().empty())  // If no rsrcs assigned, create bus based iterator.
		sbItr = new Core::TestSupport::BusInstrIter(getInstrTypeInfo(), cBus.getName(false));
	else
		sbItr = new TestSupport::SegBusRegRsrcIter(getInstrTypeInfo(), 1);

	using namespace Core::TestSupport;
	using namespace PHX_XADAPTER;

	RegisterObj mfifoDat(getInstrTypeInfo(), "CPI_SegIf", 
						 SEG1::CPIX::DSQ_MFIFO_DAT, RegisterObj::MemoryPort, 
						 _segBus1.getRegisterTable().getReg(SEG1::CPIX::DSQ_MFIFO), 0, sbItr);
	RegisterObj mfifoPtr(getInstrTypeInfo(), "CPI_SegIf", SEG1::CPIX::DSQ_MFIFO_P_ADR,
						 RegisterObj::AddrPointer+RegisterObj::DoNotTest,
						 _segBus1.getRegisterTable().getReg(SEG1::CPIX::DSQ_MFIFO_P), 0, sbItr);
	HydControlReg mfifoHyd(new BasicMemAddrReg(mfifoPtr, SEG1::CPIX::DSQ_MFIFO_P_ADR));
	hset.insert(TestHydrant("CPI_MFIFO", mfifoDat, mfifoHyd));

	RegisterObj lfsrDat(getInstrTypeInfo(), "CPI_SegIf", 
						SEG1::CPIX::SEG_LFSR_SEED, RegisterObj::MemoryPort, 
						_segBus1.getRegisterTable().getReg(SEG1::CPIX::SEG_LFSR), 0, sbItr);
	RegisterObj lfsrCsr(getInstrTypeInfo(), "CPI_SegIf", 0, 
						RegisterObj::AddrPointer+RegisterObj::DoNotTest,
						_segBus1.getRegisterTable().getReg(SEG1::CPIX::SBUS_STAT), 0, sbItr);
	HydControlReg lfsrHyd(new Phoenix::TestSupport::CpiLfsrHydCtrlReg(lfsrDat, lfsrCsr, SEG1::CPIX::SBUS_STAT_LFSR_ERR));
	hset.insert(TestHydrant("CPI_LFSR", lfsrDat, lfsrHyd));
}

void AdapterCPIx::proValidateState(Core::HWContext &hwc, Core::InstrumentConfig::SystemState sstate)
{
}

void AdapterCPIx::proStoreStateValues(Core::HWContext &hwc, Core::InstrumentConfig::SystemState sstate)
{
}

//-----------------------------------------------------------------------
void AdapterCPIx::print(std::ostream &str) const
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
//-----------------------------------------------------------------------
Phoenix::NativeCPIx::NativeCPIx(const Core::InstrumentInfo &iInfo, InstrumentPciFabric &pci, 
								CPIxRegisterMapper::StrapMode strap, CPIxRegisterMapper::BigRemapper *bbus,
				                                unsigned int xSlot):
	AdapterCPIx(iInfo, pci, strap, bbus, xSlot)
{
}

Phoenix::NativeCPIx::~NativeCPIx()
{
}

//-----------------------------------------------------------------------
