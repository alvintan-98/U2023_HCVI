/*************************************************************************\
* (c) Copyright 2010-2013 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Credence.  All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/
#include "MP1BusSM.h" // Assure can compile standalone
#include "core/testerbus/manager/TesterBusIf.h"
#include "config/infrastructures/PhxInfrastruc/databus/CpiRegMirror.h"
// #include "MP1RegMirror.h" // FIXME
#include "config/infrastructures/PhxInfrastruc/databus/CpiRegVerilogSim.h"
// #include "MP1RegVerilogSim.h" // FIXME

// Top-level instrument for our type is only place 
//  which should include with INSTALL_REGTABLE set.
#define INSTALL_REGTABLE 1
#include "XDB/Phoenix/derived/registers/PHX_MP1.h"
#undef INSTALL_REGTABLE

#include "XDB/Phoenix/derived/registers/CPIN_ONLY.h"

using namespace LTXC;
using Phoenix::MP1BusSM;
using Phoenix::CPInativeModule;

// Register tables for the entire MP1 instrument.

static const XDB::RegisterTable &seg0Regs()
{
	static XDB::RegisterTable *instance = new XDB::RegisterTable("MP1CPI_Seg0", PHX_MP1::SEG0::installRegTable);

	return *instance;
}


static const XDB::RegisterTable &seg1Regs()
{
	static XDB::RegisterTable *instance = new XDB::RegisterTable("MP1CPI_Seg1", PHX_MP1::SEG1::installRegTable);

	return *instance;
}


static const XDB::RegisterTable &seg2Regs()
{
	static XDB::RegisterTable *instance = new XDB::RegisterTable("MP1CPI_Seg2", PHX_MP1::SEG2::installRegTable);

	return *instance;
}


namespace {
	//---------------------------------------------------------
	class MP1RegBus : public Phoenix::CpiRegBus {
	public:
		MP1RegBus(const Core::InstrumentInfo &iInfo, int id, 
			  Phoenix::InstrumentPciFabric &pci, const XDB::RegisterTable &regs) : CpiRegBus(iInfo, id, pci, regs)
		{}

		virtual ~MP1RegBus() {} // Subclassed by Mirror and Verilog simulators
		
		void setResource(const Core::Resource &rsrc, Core::Register &reg)
		{
			if (!rsrc.any())
				reg.setRsrcCode((NoopRsrc & _hwMask));
			else if (_baseMsk.isSingle()) // We are a global only select.
				reg.setRsrcCode(0);
			else {
				Cosmos::BitMask tmpRsrc(_baseMsk);	// Mask to our resources.
				rsrc.andToMask(tmpRsrc, false); // First access without siteMask.
				if (!tmpRsrc.isSingle())
					tmpRsrc &= rsrc.getSiteRsrcs(); // Not single, mask to site resources.
				if (tmpRsrc.isSingle()) {
					int rval(tmpRsrc.first() - getBaseRsrc());
					reg.setRsrcCode(rval << RsrcShft);
				}
				else if (rsrc.isEquivalent(Core::ResourceManager::Reference().getAllSystemResourceGroup()))
					reg.setRsrcCode((AllRsrc & _hwMask)); // All rsrcs - hardwired selection.
				else { // We have rsrcMask, write it.
					using namespace PHX_MP1::SEG1::PAT;
					using namespace CPIN_ONLY::SEG1::CPIN; // Reset pointer and clear RsrcMask.
					//  write both sections of XPAT / MPAT for the ResourceMask value
					reg.setRsrcCode(0);
					reg.write(RSRC_MSK_P, RSRC_MSK_P_CLR |RSRC_MSK_P_ADR_WE);
					reg.write(MPAT_RSRC_MSK_P, MPAT_RSRC_MSK_P_CLR | MPAT_RSRC_MSK_P_ADR_WE);
					for(int r(getBaseRsrc()); (r <= tmpRsrc.last()); r+=64) {
						Cosmos::ulong64 rmsk(tmpRsrc.extract(r));
						reg.write64(RSRC_MSK, rmsk);
						reg.write64(MPAT_RSRC_MSK, rmsk);
					}
					reg.setRsrcCode((RmskRsrc & _hwMask));
				}
			}
		}

	private: // Disallow copying of any type.
		MP1RegBus(const MP1RegBus&);
		MP1RegBus &operator=(const MP1RegBus&);
	};

	//---------------------------------------------------------
	class MP1RegMirror : public Phoenix::CpiRegMirror {
	public:
		MP1RegMirror(const Core::InstrumentInfo &iInfo, int id, 
			     Phoenix::InstrumentPciFabric &pci, 
			     const XDB::RegisterTable &regs) : CpiRegMirror(iInfo, id, pci, regs)
		{}

		~MP1RegMirror() {}
											   
		void setResource(const Core::Resource &rsrc, Core::Register &reg)
		{
			if (!rsrc.any())
				reg.setRsrcCode((NoopRsrc & _hwMask));
			else if (_baseMsk.isSingle()) // We are a global only select.
				reg.setRsrcCode(0);
			else {
				Cosmos::BitMask tmpRsrc(_baseMsk);	// Mask to our resources.
                                rsrc.andToMask(tmpRsrc, false); // First access without siteMask.
                                if (!tmpRsrc.isSingle())
                                        tmpRsrc &= rsrc.getSiteRsrcs(); // Not single, mask to site resources.
				if (tmpRsrc.isSingle()) {
					int rval(tmpRsrc.first() - getBaseRsrc());
					reg.setRsrcCode(rval << RsrcShft);
				}
				else if (rsrc.isEquivalent(Core::ResourceManager::Reference().getAllSystemResourceGroup()))
					reg.setRsrcCode((AllRsrc & _hwMask)); // All rsrcs - hardwired selection.
				else { // We have rsrcMask, write it.
					using namespace PHX_MP1::SEG1::PAT;
					using namespace CPIN_ONLY::SEG1::CPIN; // Reset pointer and clear RsrcMask.
					//  write both sections of XPAT / MPAT for the ResourceMask value
					reg.write(RSRC_MSK_P, RSRC_MSK_P_CLR |RSRC_MSK_P_ADR_WE);
					reg.write(MPAT_RSRC_MSK_P, MPAT_RSRC_MSK_P_CLR | MPAT_RSRC_MSK_P_ADR_WE);
					for(int r(getBaseRsrc()); (r < tmpRsrc.last()); r+=64) {
						Cosmos::ulong64 rmsk(tmpRsrc.extract(r));
						reg.write64(RSRC_MSK, rmsk);
						reg.write64(MPAT_RSRC_MSK, rmsk);
					}
					reg.setRsrcCode((RmskRsrc & _hwMask));
				}
			}
		}		
	private:
		// Disallow copying of any type.
		MP1RegMirror(const MP1RegMirror&);
		MP1RegMirror &operator=(const MP1RegMirror&);
	};

	//---------------------------------------------------------
	// BusAccess modules:
	//  Real HW module.
	class HwAccess : public CPInativeModule::BusAccess {
		Phoenix::InstrumentPciFabric &_instrPci;
		Phoenix::CpiRegBus _cpiBus0;
		MP1RegBus _cpiBus1; // specialized to handle XPAT and MPAT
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
		MP1RegMirror _cpiBus1; // specialized to handle XPAT and MPAT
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
		Phoenix::VerilogInstrSim::CpiSegment _cpiBus1; // FIXME Phoenix::VerilogInstrSim::MP1Segment _cpiBus1; // specialized to handle XPAT and MPAT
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

MP1BusSM::MP1BusSM(const Core::InstrumentInfo &iInfo, Phoenix::InstrumentPciFabric &instrPci) :
	CPInativeModule(iInfo, instrPci, "CPIn", determineAccess(iInfo, instrPci)),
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

MP1BusSM::~MP1BusSM()
{
}

void MP1BusSM::finalizeConstruction(Core::JTagDevice *jdev)
{
	if (jdev) _cpiFpga.setJTagDevice(*jdev); // Update our jtag device info.
	_jtagMaster1.configure(); // Then configure JTag (without HW access).
	_jtagMaster2.configure();

	// After all done, establish the Ima EventLink for our slot.
	getPciFabric().registerEventLink(_eventLink);
}

void MP1BusSM::validateJTag(Core::HWContext &hwc)
{
	_jtagMaster1.validatePorts(hwc); // Validate jtag chains to allow FPGA setup.
	_jtagMaster2.validatePorts(hwc);
}

void MP1BusSM::displayExtra(Core::HWContext &hwc, std::ostream &str, Core::ConfigDisplay::Flags flgs, const std::string &offs) const
{
	if (flgs & Core::ConfigDisplay::Extra) {
		_busAccess->instrFabric().displayConfig(str, true, offs);
		_jtagMaster1.displayConfig(hwc, str, flgs, offs);
		_jtagMaster2.displayConfig(hwc, str, flgs, offs);
	}
}
