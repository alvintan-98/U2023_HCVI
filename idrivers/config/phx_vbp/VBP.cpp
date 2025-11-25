/*************************************************************************\
* (c) Copyright 2019      Cohu Inc,         unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.      All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Cohu.          All Rights Reserved.                                *
\*************************************************************************/
#include "VBP.h" // 1st include to assure can compile standalone.
#include "ThctlPowerIta.h"
#include "VTAPGlobals.h"
#include "SDU3Instrument.h"
#include "core/testerbus/manager/InstrumentTable.h"
#include "core/testerbus/manager/TesterBusIf.h"
#include "config/infrastructures/PhxInfrastruc/configurator/PciFabric.h"
#include "config/infrastructures/PhxInfrastruc/databus/InstrumentFactory.h"
#include "config/infrastructures/PhxInfrastruc/globals/PhxResourceHelper.h"
#include "config/infrastructures/PhxInfrastruc/databus/CpiRegMirror.h"
#include "config/infrastructures/PhxInfrastruc/databus/CpiRegVerilogSim.h"
#include "SysTrigEvents.h"

#include <sstream>
#include <iomanip>
#include <boost/lexical_cast.hpp>

#define INSTALL_REGTABLE 1
#include "XDB/Phoenix/derived/registers/PHX_VTAP.h"
#undef  INSTALL_REGTABLE

using namespace LTXC;
using Phoenix::VBP_Instrument;
using Phoenix::CPInativeModule;

//-----------------------------------------------------------------------------
static XDB::RegisterTable &seg0Regs()
{
	static XDB::RegisterTable *instance = new XDB::RegisterTable("VBP_Seg0", PHX_VTAP::SEG0::installRegTable);

	return *instance;
}

static XDB::RegisterTable &thcReg1()
{
	static XDB::RegisterTable *instance = new XDB::RegisterTable("VBP_Seg1", PHX_VTAP::SEG1::installRegTable);

	return *instance;
}


static XDB::RegisterTable &thcReg2()
{
	static XDB::RegisterTable *instance = new XDB::RegisterTable("VBP_Seg2", PHX_VTAP::SEG2::installRegTable);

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
			_cpiBus1(iInfo,1,_instrPci, thcReg1()),
			_cpiBus2(iInfo,2,_instrPci, thcReg2()) {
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
			_cpiBus1(iInfo,1,_instrPci, thcReg1()),
			_cpiBus2(iInfo,2,_instrPci, thcReg2()) {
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
			_cpiBus1(_simFabric,1, thcReg1()),
			_cpiBus2(_simFabric,2, thcReg2()) {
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

	enum relativeResourceAssignments {
		RelRsrcSlot0    =  0,
		RelRsrcThctlCpi = 5,
		RelRsrcLastSlot = RelRsrcThctlCpi,
		RelRsrcAdjIma   = 6,	// Mapping in the EVS for the Crosslink resource.
		RelRsrcSysThc   = 8,
		RelRsrcSysTrigIn = 16,
		RelRsrcSysTrigOut = 80,
		MaxNumRelRsrc   = 144
	};

	// THCTL factories.
  Phoenix::InstrumentFactory<VBP_Instrument> _thctlFactory("LTXC_PHX_VBP", Phoenix::InstrumentPciFabric::DxVvtmc);
	unsigned int kernelRev;
}


//-----------------------------------------------------------------------------
VBP_Instrument::VBP_Instrument(const Core::InstrumentId &id,
								   Phoenix::InstrumentPciFabric &pci):
	Instrument(id),
	_myBus(_instrInfo, pci),
	_evsMod(_instrInfo, _myBus.getRegisterBus("Seg1")),
	_thcMod(_instrInfo, _myBus.getRegisterBus("Seg2")),
	_imaFabric(_instrInfo, _myBus.getRegisterBus("Seg0"),
		   _myBus.getRegisterBus("Seg1"), _myBus.getRegisterBus("Seg2"), _evsMod),
	_refMod(NULL)
{
	registerCore(_myBus, _myBus.idEeprom(), _myBus.instrHistory(), _myBus.calDataStore());
	registerModule(_evsMod);
	registerModule(_thcMod);

	_myBus.mergeSegRegTbl(1, thcReg1());
	_myBus.mergeSegRegTbl(2, thcReg2());

	// Register the SysTrig capabilities.
	SysTrigEvents::registerToLink(_myBus.getEventLink());

	// For VBP finalization of the JTag construction occurs in HwProbe
	//  to allow the PciFabric to be tied in by the PciConfigurator.
	// Need to create the virtual SDU3 instrument here. Since this controls the LoadBoard
	// It needs to be present before instantiateDependencies is called, otherwise a legacy SDU gets first LoadBoard slot
	Core::InstrumentId sduId(SDU3Instrument::getDefaultId());
	Core::InstrumentId::Updater updater(sduId);
	updater.setPartNum("979-1681"); // Need a unique part number for all the resource stuff to work right, use the VLBI number
	// Then stuff it into the instrument table for our IMA module.
        Core::Instrument *sduInstr(new SDU3Instrument(sduId, _myBus));
	int sduSlot(_myBus.getPciFabric().getImaId()*32);
	std::stringstream sduName;
	sduName <<"IMA"<<_myBus.getPciFabric().getImaId()<<"_Slot0";
	sduInstr->registerIndexName(sduName.str());
	Core::TesterBus::InstrumentTable::getInstrumentTable().add(sduSlot, sduInstr);
	std::cout << "  Created Instrument:" << *sduInstr << std::endl;
        Cosmos::BitMask slotMask;
        slotMask += sduSlot;
        Core::TesterBus::InstrumentTable::getInstrumentTable().setLabel("PHX", slotMask);
}

void VBP_Instrument::registerModule(Core::InstrumentModule &mod)
{
	Instrument::registerModule(mod);
	PciFabric *pFab(dynamic_cast<PciFabric*>(&mod));
	if (pFab) {
		kernelRev = pFab->getKernelRev();
		pFab->setEventFabric(_imaFabric); // Cross register to the VBP ImaFabric.
	}
}

VBP_Instrument::~VBP_Instrument()
{
}

const std::string &VBP_Instrument::getInstallDir() const
{
	return _thctlFactory.findInstallDir();
}

const std::string &VBP_Instrument::getFactoryName() const
{
	return _thctlFactory.name();
}

int  VBP_Instrument::getResourceSpaceSize() const
{
	return MaxNumRelRsrc;
}

void VBP_Instrument::getThreadableRsrcTable(Core::InstrumentBase::ThreadableRsrcTable &tTbl)
{
    // VBP has no AdapterBoard referenced items and is not part of the Instancing segBus assignment process.
}

bool VBP_Instrument::checkAndClearStatus(Core::TesterBus::ErrorStatus &estat)
{
	bool err(_myBus.checkAndClearStatus(estat));
	err |= _imaFabric.checkAndClearStatus(estat); // Ima fabric handles evs errors.
	err |= _thcMod.checkAndClearStatus(estat);
	// Do PciFabric errors after all other slots / event info is added.
	err |= _imaFabric.getPciFabric().checkAndClearStatus(estat);
	return err;
}

void VBP_Instrument::instantiateDependencies(Core::InstrumentConfig::ConfigMode mode, Core::InstrumentIDMap const &simIDs)
{
	if (Core::TesterBus::InstrumentTable::getInstrumentTable().getAllSlots()[getSlotId()+1])
		return; // Backplane instrument already inplace, skip add.
//	if (_myBus.getPciFabric().getImaId() == 0) { // REF card only on IMA0
	  Core::HWContext hwc; // Get the REF card I2c, it is needed to read the eeprom.
	  Core::I2C_Bus &refI2c(_myBus.getI2cBus("CpiB1"));
	  Core::I2C_EepromT1 refEep(getInstrInfo(), "RefEep", refI2c, 0);
	  Core::IdEeprom idEep(new Core::EepromSection(refEep, "Id", 256, 256));
	  Core::InstrumentId refId; //  Now read the Id info and create the instrument.
	  idEep.registerId(refId);
	  if (!idEep.updateInstrId(hwc)) {
	    Core::InstrumentIDMap::const_iterator itr(simIDs.find(getSlotId()+1));
	    if (itr != simIDs.end())
	      refId = itr->second;
	    else
	      refId = RefInstr::getDefaultId();
	  }

	// Then stuff it into the instrument table for our IMA module.
	  Core::Instrument *refInstr(new RefInstr(refId, _myBus.getRegisterBus("Seg2"), refI2c, _myBus.getJTagPort("JTag2_1"), getInstallDir()));
	  std::stringstream indexName;
	  indexName <<"IMA"<<_myBus.getPciFabric().getImaId()<<"_Slot31";
	  refInstr->registerIndexName(indexName.str());
	  Core::TesterBus::InstrumentTable::getInstrumentTable().add(getSlotId()+1, refInstr);
          Cosmos::BitMask slotMask;
          slotMask += (getSlotId() + 1);
          Core::TesterBus::InstrumentTable::getInstrumentTable().setLabel("PHX", slotMask);
	  _refMod = (RefModule *)refInstr->findModule("VTMC_REF");
	  _myBus.establishImaFabric(_imaFabric, _refMod); // All modules need to see ImaFabric.
	  _evsMod.establishImaFabric(_imaFabric);
//	}
}

//-----------------------------------------------------------------------------------------
void VBP_Instrument::instantiateDrivers()
{
	_myBus.instantiateDrivers(_instrInfo.accessTypeInfo());
	new ThctlPower(_instrInfo.accessTypeInfo());
}

void VBP_Instrument::identifyUnisonIDrivers()
{
}

//-----------------------------------------------------------------------------------------
void VBP_Instrument::hwProbe(Core::HWContext &hwc)
{
	// Prior to validating the JTag finalize the construction.
	//  For VBP this must occur here to allow the PciFabric to register it's JTagDevices.
	_myBus.finalizeConstruction // Includes definition of the CPIv JTag device.
	  (new Core::JTagDevice(_myBus.getJTagPort("JTag1_0"), "VTMC", 1, Core::JTagDevice::getControl("EP5AGX")));

	_myBus.validateJTag(hwc); // First validate JTag, this may determine Hw module existence.
	registerUniqueId(_myBus.getUid(hwc)); // Register our Uid if we have one.

	Cosmos::BitMask seg1MskHw; // Establish our resource / bus assignment.
	Cosmos::BitMask seg1MskSw;
	Cosmos::BitMask seg2Msk;
	int jdx(getBaseRsrc());
	Cosmos::BitMask seg2MskHw;
	for(int i(RelRsrcSlot0); i <= RelRsrcLastSlot; ++i) seg1MskHw += getBaseRsrc()+i;
	seg1MskHw += getBaseRsrc()+RelRsrcAdjIma; // The alternate IMA module.
	//
	// Add the systrig resources to the software mask on IMA 0 only
	const int numSysTrig = 64;
	seg1MskSw = seg1MskHw;
	if (_myBus.getPciFabric().isMasterIma())
	  {
	    for (int sysTrig = 0; sysTrig < numSysTrig; sysTrig++)
	      {
		seg1MskSw += getBaseRsrc() + RelRsrcSysTrigIn + sysTrig;
		seg1MskSw += getBaseRsrc() + RelRsrcSysTrigOut + sysTrig;
	      }
	    jdx += MaxNumRelRsrc;
	  }
	else {
	  jdx += RelRsrcSysThc;
	}
	_myBus.initBus(0, Cosmos::BitMask::emptyMask()); // Update seg0 rsrc masks.
	_myBus.initBus(1, seg1MskSw, seg1MskHw); // Update seg1 rsrc masks.
	registerRsrcList(seg1MskSw); // Report total to our parent.
	_state = Instanciated;
}

// Create the special Resoruce Groups for the instrument.
void VBP_Instrument::createSpecialGroups()
{
    //--------------------------------------------------------
    // Create uniquely numbered pre-defined names for resources's.
	//  ** Do the individual Names first so the Resources pick up these names.
	//     Then do the groups.
    //--------------------------------------------------------
	Core::ResourceManager &rMgr(Core::ResourceManager::Reference());
	Cosmos::BitMask tMsk, gmsk;
	std::stringstream imaName;
	int const imaId(_myBus.getPciFabric().getImaId());
	imaName<<"IMA"<<imaId;

	int const vtrefSlotNum(imaId * 32 + 31);
	// Create resource for the diag mode VTREF pin.  Resource name should
	// match the Unison pseudo-pin name.  Resource number is chosen to match
	// the THC resource in seg 2.
	tMsk = 0; tMsk += vtrefSlotNum;
	std::stringstream vtrefRsrcName;
	vtrefRsrcName << "Slot" << vtrefSlotNum << ".VTREF_1" ; 
	rMgr.createResourceGroup(vtrefRsrcName.str(), tMsk);

	std::string evsName("EVS");
	evsName+=(imaName.str()+"_");
	for(int i(RelRsrcSlot0); i < RelRsrcLastSlot; ++i) {
		std::stringstream rsrcName;
		rsrcName<<evsName<<"SLOT"<<(i+1);
		tMsk = 0; tMsk += getBaseRsrc()+i; rMgr.createResourceGroup(rsrcName.str(), tMsk);
	}
	const int numSysTrig = 64;
	tMsk = 0; tMsk += getBaseRsrc()+RelRsrcThctlCpi;
	rMgr.createResourceGroup((evsName+"SLOT0"),tMsk);
	rMgr.createResourceGroup((evsName+"VBP_CPIN"), tMsk);
	tMsk = 0; tMsk += getBaseRsrc()+RelRsrcAdjIma;
	rMgr.createResourceGroup((evsName+"CROSSLINK"), tMsk);
	if (_myBus.getPciFabric().isMasterIma())
	  {
	    for (int sysTrig = 0; sysTrig < numSysTrig; sysTrig++)
	      {
		std::string rsrcName = "SYSTRIGIN_" + boost::lexical_cast<std::string>(sysTrig + 1);
		tMsk = 0; tMsk += getBaseRsrc() + RelRsrcSysTrigIn + sysTrig;
		rMgr.createResourceGroup(rsrcName, tMsk);
		rMgr.growResourceGroup("SYSTRIG", tMsk);
		rMgr.growResourceGroup("SYSTRIGIN", tMsk);
	      }
	    for (int sysTrig = 0; sysTrig < numSysTrig; sysTrig++)
	      {
		std::string rsrcName = "SYSTRIGOUT_" + boost::lexical_cast<std::string>(sysTrig + 1);
		tMsk = 0; tMsk += getBaseRsrc() + RelRsrcSysTrigOut + sysTrig;
		rMgr.createResourceGroup(rsrcName, tMsk);
		rMgr.growResourceGroup("SYSTRIG", tMsk);
		rMgr.growResourceGroup("SYSTRIGOUT", tMsk);
	      }
	  }

	// Create Ima based group names for EVS and THC.
	rMgr.createResourceGroup((imaName.str()+"_EVSLINKS"), _myBus.getSegBusMask(1));
	if (_imaFabric.isMaster())
	    rMgr.createResourceGroup(("MASTER_EVSLINKS"), _myBus.getSegBusMask(1));	
	rMgr.createResourceGroup((imaName.str()+"_THC"),      _myBus.getSegBusMask(2));

	// Establish our named module resource information and assign the segBus's
	_myBus.assignBusToModule(1, _evsMod);
	_myBus.assignBusToModule(2, _thcMod);

	_imaFabric.createRsrcGroups(); // Create the needed resource groups.
}

void VBP_Instrument::powerOnReset(Core::HWContext &hwc)
{
        _imaFabric.resetDDS(hwc); // Reset the system clocks.
	_myBus.powerOnReset(hwc); //  Then trigger a board reset.
}

void VBP_Instrument::configFinalize(Core::HWContext &hwc, Core::InstrumentConfig::ConfigMode cmode)
{
	if (!_myBus.isAlive(hwc)) _state = ConfigError;
	else Instrument::configFinalize(hwc, cmode);
}

void VBP_Instrument::initialize(Core::HWContext &hwc)
{
	// VBP must do serial initialization for each module / segBus section.
	Instrument::initSerial(hwc);
}

void VBP_Instrument::fullReset(Core::HWContext &hwc)
{
	// VBP must do serial reset for each module / segBus section.
	Instrument::resetSerial(hwc);
}

void VBP_Instrument::fastReset(Core::HWContext &hwc)
{
	if (!isConfigured()) return; // Skip if not configured.

	// Note:: Fast reset does not have a serial mode since this is not fast.
	// Need to do whatever is called for at instrument level to fast reset.
	//  For VBP the registered drivers should handle this.
}

void VBP_Instrument::selfInit(Core::HWContext &hwc)
{
	if (!isConfigured()) return; // Skip if not configured.
	if (_imaFabric.isMaster() && (!_refMod || _refMod->isConfigured()))
		_imaFabric.initialize(hwc); // Establish the EventFabric setup.
	selfReset(hwc);
}

void VBP_Instrument::selfReset(Core::HWContext &hwc)
{
	if (!isConfigured()) return; // Skip if not configured.

	std::stringstream detail;
	if (_refMod && _refMod->isConfigured()) {
	        _imaFabric.initClkRef(hwc);
		// All setup, start the statusMirror/Poller, with access limited to what is configured.
		Cosmos::BitMask pollerSegments;
		if (_evsMod.isConfigured()) pollerSegments += 1;
		if (_thcMod.isConfigured()) pollerSegments += 2;
		_myBus.initializeMirror(hwc, pollerSegments);
	}
	if (!_evsMod.isConfigured()) detail<<" EVS-"<<_evsMod.getStateString(false);
	if (_imaFabric.isMaster()) { // Program the default frequency and force initialization.

		hwc.usDelay().wait();	// Wait for all reset delays in process.

		if (_refMod && !_refMod->isConfigured()) { // Need ref module before event alignment can continue
		        detail<<" VTREF-"<<_refMod->getStateString(false);
			std::cout<<"****"<<getIndexName()<<":"<<getName()
					 <<"-ImaFabric not available:"<<detail.str()<<std::endl;
		}
		else {
            _imaFabric.setClkRefFreq(-1, static_cast<int64_t>(0), true);


			if (!_imaFabric.checkAlignment(hwc, Core::ConfigDisplay::Extra))
			        std::cout<<"****"<<getName()<<"-ImaLinkAlignment complete with errors ****"<<std::endl;
		}
		_imaFabric.defaultEvsSetup(hwc); // Then default evs setup.
	}
}

//-----------------------------------------------------------------------------
VBP_Instrument::VBP_BusSm::VBP_BusSm(const Core::InstrumentInfo &iInfo, Phoenix::InstrumentPciFabric &instrPci) :
	CPInativeModule(iInfo, instrPci, "VTMC", determineAccess(iInfo, instrPci)),
	_imaFabric(0),
	_refMod(NULL),
	_eventLink(iInfo, instrPci, _segBus0, _segBus1, _segBus2),
	_jtagMaster1(iInfo, "Master1", _serialMutexS1),
	_jtagPort1A(_jtagMaster1, 1, "JTag1_0", _segBus1),
	_jtagPort1B(_jtagMaster1, 2, "JTag1_1", _segBus1),
	_serialMutexS2((iInfo.getName()+"_SerialSeg2").c_str()),
	_jtagMaster2(iInfo, "Master2", _serialMutexS2),
	_jtagPort2A(_jtagMaster2, 1, "JTag2_0", _segBus2),
	_jtagPort2B(_jtagMaster2, 2, "JTag2_1", _segBus2),
	_Vbpi2c0(_serialMutexS2, 0, "Vbp0", getRegisterBus("Seg2"), PHX_VTAP::SEG2::VTMC::TH_I2C_CSR)
{
	registerJTagPort(_jtagPort1A);
	registerJTagPort(_jtagPort1B);
	registerJTagPort(_jtagPort2A);
	registerJTagPort(_jtagPort2B);
        registerI2cBus(_Vbpi2c0);
	_cpiFpga.setLoadDelay(15000000); // Currently it takes about 10-11 seconds to load from flash
}

VBP_Instrument::VBP_BusSm::~VBP_BusSm()
{
}

//------------------------------------------------------------------
void VBP_Instrument::VBP_BusSm::configInitialize(Core::HWContext &hwc, Core::InstrumentConfig::ConfigMode cmode)
{
	if ((cmode >= Load) && _imaFabric) {
	        if (_refMod && _refMod->isConfigured())
		        _imaFabric->disableEventLink(hwc);
		hwc.usDelay().wait();		// Wait for all slots before continuing.
	}
	CPInativeModule::configInitialize(hwc, cmode);
}

void VBP_Instrument::VBP_BusSm::finalizeConstruction(Core::JTagDevice *jdev)
{
	if (jdev) _cpiFpga.setJTagDevice(*jdev); // Update our jtag device info.
	_jtagMaster1.configure(); // Then configure JTag (without HW access).
	_jtagMaster2.configure();

	// After all done, establish the Ima EventLink for our slot.
	getPciFabric().registerEventLink(_eventLink);
}

void VBP_Instrument::VBP_BusSm::validateJTag(Core::HWContext &hwc)
{
	_jtagMaster1.validatePorts(hwc); // Validate jtag chains to allow FPGA setup.
	_jtagMaster2.validatePorts(hwc);
}

void VBP_Instrument::VBP_BusSm::displayExtra(Core::HWContext &hwc, std::ostream &str, Core::ConfigDisplay::Flags flgs, const std::string &offs) const
{
	if (flgs & Core::ConfigDisplay::Extra) {
		_busAccess->instrFabric().displayConfig(str, true, offs);
		_jtagMaster1.displayConfig(hwc, str, flgs, offs);
		_jtagMaster2.displayConfig(hwc, str, flgs, offs);
	}
}
