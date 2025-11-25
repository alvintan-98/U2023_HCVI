/*************************************************************************\
* (c) Copyright 2010-2012 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Credence.  All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/
#include "CPInModule.h" // Assure can compile standalone
#include "testerbus/manager/TesterBusIf.h"
#include "CpiRegMirror.h"
#include "CpiRegVerilogSim.h"

// This is the only place that should be installing the CPIN_ONLY registerTable
#define INSTALL_REGTABLE 1
#include "registers/CPIN_ONLY.h"
#undef INSTALL_REGTABLE

using namespace LTXC;
using Phoenix::CPInModule;
using Phoenix::CPInativeModule;


// Register tables for the CPIn only registers.

static XDB::RegisterTable &seg0Regs()
{
	static XDB::RegisterTable *instance = new XDB::RegisterTable("CPIN_Seg0", CPIN_ONLY::SEG0::installRegTable);

	return *instance;
}

static XDB::RegisterTable &seg1Regs()
{
	static XDB::RegisterTable *instance = new XDB::RegisterTable("CPIN_Seg1", CPIN_ONLY::SEG1::installRegTable);

	return *instance;
}

static XDB::RegisterTable &seg2Regs()
{
	static XDB::RegisterTable *instance = new XDB::RegisterTable("CPIN_Seg2", CPIN_ONLY::SEG2::installRegTable);

	return *instance;
}


namespace {
	//---------------------------------------------------------
	// BusAccess modules:
	//  Real HW module.
	class HwAccess : public CPInativeModule::BusAccess {
		Phoenix::InstrumentPciFabric &_instrPci;
		Phoenix::CpiRegBus _cpiBus0;
		Phoenix::CpiRegBus _cpiBus1;
		Phoenix::CpiRegBus _cpiBus2;
	public:
		HwAccess(const Core::InstrumentInfo &iInfo, Phoenix::InstrumentPciFabric &pci) :
			_instrPci(pci),
			_cpiBus0(iInfo,0,_instrPci, seg0Regs()),
			_cpiBus1(iInfo,1,_instrPci, seg1Regs()),
			_cpiBus2(iInfo,2,_instrPci, seg2Regs()) {
			cpiBuses.push_back(&_cpiBus0);
			cpiBuses.push_back(&_cpiBus1);
			cpiBuses.push_back(&_cpiBus2);
		}
		~HwAccess() {}
		Phoenix::InstrumentPciFabric &instrFabric() { return _instrPci; }

	private: // Disallow copies of any kind.
		HwAccess(const HwAccess&);
		HwAccess &operator=(const HwAccess&);
	};
	//---------------------------------------------------------
	// Mirror Simulator Module
	class MirAccess : public CPInativeModule::BusAccess {
		Phoenix::InstrumentPciFabric &_instrPci;
		Phoenix::CpiRegMirror _cpiBus0;
		Phoenix::CpiRegMirror _cpiBus1;
		Phoenix::CpiRegMirror _cpiBus2;
	public:
		MirAccess(const Core::InstrumentInfo &iInfo, Phoenix::InstrumentPciFabric &pci) :
			_instrPci(pci),
			_cpiBus0(iInfo,0,_instrPci, seg0Regs()),
			_cpiBus1(iInfo,1,_instrPci, seg1Regs()),
			_cpiBus2(iInfo,2,_instrPci, seg2Regs()) {
			cpiBuses.push_back(&_cpiBus0);
			cpiBuses.push_back(&_cpiBus1);
			cpiBuses.push_back(&_cpiBus2);
		}
		~MirAccess() {}
		Phoenix::InstrumentPciFabric &instrFabric() { return _instrPci; }
	private: // Disallow copies of any kind.
		MirAccess(const MirAccess&);
		MirAccess &operator=(const MirAccess&);
	};
	//---------------------------------------------------------
	// Verilog Simulator Module
	class VSimAccess : public CPInativeModule::BusAccess {
		Phoenix::VerilogInstrSim           _simFabric;
		Phoenix::VerilogInstrSim::CpiSegment _cpiBus0;
		Phoenix::VerilogInstrSim::CpiSegment _cpiBus1;
		Phoenix::VerilogInstrSim::CpiSegment _cpiBus2;
	public:
		VSimAccess(const Core::InstrumentInfo &iInfo, 
		           Phoenix::InstrumentPciFabric &pci,
		           Cosmos::CapArea::Pointer cap) :
			_simFabric(pci, cap),
			_cpiBus0(_simFabric,0, seg0Regs()),
			_cpiBus1(_simFabric,1, seg1Regs()),
			_cpiBus2(_simFabric,2, seg2Regs()) {
			cpiBuses.push_back(&_cpiBus0);
			cpiBuses.push_back(&_cpiBus1);
			cpiBuses.push_back(&_cpiBus2);
		}
		~VSimAccess() {}
		Phoenix::InstrumentPciFabric &instrFabric() { return _simFabric; }
	private: // Disallow copies of any kind.
		VSimAccess(const VSimAccess&);
		VSimAccess &operator=(const VSimAccess&);
	};

	CPInativeModule::BusAccess *determineAccess(Core::InstrumentInfo const &iInfo,
	                                            Phoenix::InstrumentPciFabric &instrPci) {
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
}

CPInModule::CPInModule(const Core::InstrumentInfo &iInfo, Phoenix::InstrumentPciFabric &instrPci, std::string const &name) :
	CPInativeModule(iInfo, instrPci, name, determineAccess(iInfo, instrPci)),
	_eventLink(iInfo, instrPci, _segBus0, _segBus1, _segBus2),
	_jtagMaster1(iInfo, "Master1", _serialMutexS1),
	_jtagPort1A(_jtagMaster1, 1, "JTag1_0", _segBus1),
	_jtagPort1B(_jtagMaster1, 2, "JTag1_1", _segBus1),
	_serialMutexS2((iInfo.getName()+"_SerialSeg2").c_str()),
	_jtagMaster2(iInfo, "Master2", _serialMutexS2),
	_jtagPort2A(_jtagMaster2, 1, "JTag2_0", _segBus2),
	_jtagPort2B(_jtagMaster2, 2, "JTag2_1", _segBus2)
{
	registerJTagPort(_jtagPort1A);
	registerJTagPort(_jtagPort1B);
	registerJTagPort(_jtagPort2A);
	registerJTagPort(_jtagPort2B);
}

CPInModule::~CPInModule()
{
}

void CPInModule::finalizeConstruction(Core::JTagDevice *jdev)
{
	if (jdev) _cpiFpga.setJTagDevice(*jdev); // Update our jtag device info.
	_jtagMaster1.configure(); // Then configure JTag (without HW access).
	_jtagMaster2.configure();

	// After all done, establish the Ima EventLink for our slot.
	getPciFabric().registerEventLink(getEventLink());
}

void CPInModule::validateJTag(Core::HWContext &hwc)
{
	_jtagMaster1.validatePorts(hwc); // Validate jtag chains to allow FPGA setup.
	_jtagMaster2.validatePorts(hwc);
}

void CPInModule::displayExtra(Core::HWContext &hwc, std::ostream &str, Core::ConfigDisplay::Flags flgs, const std::string &offs) const
{
	if (flgs & Core::ConfigDisplay::Extra) {
		_busAccess->instrFabric().displayConfig(str, true, offs);
		_jtagMaster1.displayConfig(hwc, str, flgs, offs);
		_jtagMaster2.displayConfig(hwc, str, flgs, offs);
	}
}
