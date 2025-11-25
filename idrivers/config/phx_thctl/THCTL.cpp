/*************************************************************************\
* (c) Copyright 2020-2023, Cohu Inc.                                      *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu. Unless otherwise agreed to in writing  *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.                                     *
*   All Rights Reserved.                                                  *
\*************************************************************************/
#include "THCTL.h" // 1st include to assure can compile standalone.
#include "ImaBackplane.h"
#include "ThctlPowerIta.h"
#include "cosmlib/string_util/OStreamFlags.h"
#include "config/infrastructures/PhxInfrastruc/databus/CpiDcSyncControl.h" //CpiDcSync_Control2
#include "core/testerbus/manager/InstrumentTable.h"
#include "core/testerbus/manager/TesterBusIf.h"
#include "core/testerbus/manager/ThreadInfo.h"
#include "config/infrastructures/PhxInfrastruc/configurator/PciFabric.h"
#include "config/infrastructures/PhxInfrastruc/configurator/ClaimableDevice.h"
#include "config/infrastructures/PhxInfrastruc/databus/InstrumentFactory.h"
#include "SysTrigEvents.h"
#include "ThctlInstrCal.h"

#include <sstream>
#include <iomanip>
#include <boost/lexical_cast.hpp>

#define INSTALL_REGTABLE 1
#include "XDB/Phoenix/derived/registers/THCTL.h"
#undef  INSTALL_REGTABLE

using namespace LTXC;
using Phoenix::THCTL_Instrument;
using Phoenix::THCTL3_Instrument;

//-----------------------------------------------------------------------------
namespace {
	enum relativeResourceAssignments {
		RelRsrcSlot0    =  0,
		RelRsrcThctlCpi = 20,
		RelRsrcLastSlot = RelRsrcThctlCpi,
		RelRsrcAdjIma   = 21,	// Mapping in the EVS for the Crosslink resource.
		RelRsrcSysThc   = 31,
		RelRsrcSysTrigIn = 32,
		RelRsrcSysTrigOut = 96,
		MaxNumRelRsrc   = 160
	};

	// THCTL factories.
	Phoenix::InstrumentFactory<THCTL3_Instrument> _thctlFactory3("LTXC_PHX_THCTL3");
	Phoenix::InstrumentFactory<THCTL_Instrument> _thctlFactory("LTXC_PHX_THCTL");
	unsigned int kernelRev;
        // THCTL3 uses DCSYNC type 2
        Phoenix::CpiDcSync_Control2 &getPowerIta(Core::InstrumentTypeInfo &tinfo)
        {
            // Get / Register our PowerIta control unit for our instrument type.
            // We use a type 2 setup (400kHz to 780kHz program range with system default of 500kHz).
            double min= 1000e3,  max = 2500e3,  dflt= 1250e3, nmin = 500e3, nmax = 750e3, ndflt = 625e3;
            static Phoenix::CpiDcSync_Control2 *pwrIta = new Phoenix::CpiDcSync_Control2(tinfo,  Phoenix::CpiDcSync_Control2::phase0, min,  max,  dflt, Phoenix::CpiDcSync_Control2::phase0, nmin, nmax, ndflt); // Compiler will make this thread safe 1-time execution.
            return *pwrIta;
        }
}

static XDB::RegisterTable &thcReg1()
{
	static XDB::RegisterTable *instance = new XDB::RegisterTable("THCTL_Seg1", THCTL::SEG1::installRegTable);

	return *instance;
}


static XDB::RegisterTable &thcReg2()
{
	static XDB::RegisterTable *instance = new XDB::RegisterTable("THCTL_Seg2", THCTL::SEG2::installRegTable);

	return *instance;
}

//-----------------------------------------------------------------------------
THCTL3_Instrument::THCTL3_Instrument(const Core::InstrumentId &id,
								   Phoenix::InstrumentPciFabric &pci, bool isThctl3):
	Instrument(id),
	_myBus(_instrInfo, pci),
	_evsMod(_instrInfo, _myBus.getRegisterBus("Seg1")),
	_thcMod(_instrInfo, _myBus.getRegisterBus("Seg2"), isThctl3),
	_imaFabric(_instrInfo, _myBus.getRegisterBus("Seg0"),
                   _myBus.getRegisterBus("Seg1"), _myBus.getRegisterBus("Seg2"), _evsMod),
        _cmiCpld(NULL),
        _isThctl3(isThctl3) // Set to true, original THCTL will reset it.
{
	_myBus.establishImaFabric(_imaFabric); // All modules need to see ImaFabric.
	_thcMod.establishImaFabric(_imaFabric);
	_evsMod.establishImaFabric(_imaFabric);

	registerCore(_myBus, _myBus.idEeprom(), _myBus.instrHistory(), _myBus.calDataStore());
	registerModule(_evsMod);
	registerModule(_thcMod);

	//Fill in our direct module JTag devices chain objects of the PCB.
	Core::JTagPort &jtagB0(_myBus.getJTagPort("JTag2_0"));
	_evsMod.setJTagDev(new Core::JTagDevice(jtagB0, _evsMod.getName(), 1, _evsMod.getJTagDevControl()));
	_thcMod.setJTagDev(new Core::JTagDevice(jtagB0, _thcMod.getName(), 2, _thcMod.getJTagDevControl(isThctl3)));
        
	// REM: ** The PciFabric registers itself separately and is part of our ImaFabric.

	_myBus.mergeSegRegTbl(1, thcReg1());
	_myBus.mergeSegRegTbl(2, thcReg2());

    // Register the SysTrig capabilities.
    SysTrigEvents::registerToLink(_myBus.getEventLink());

	// THCTL finalization of the JTag construction occurs in HwProbe
	//  to allow the PciFabric to be tied in by the PciConfigurator.
}

THCTL_Instrument::THCTL_Instrument(const Core::InstrumentId &id,
								   Phoenix::InstrumentPciFabric &pci):
    THCTL3_Instrument(id, pci, false),
    _clkMod(_instrInfo, _myBus.getI2cBus("CpiB1"))
{
    registerModule(_clkMod);
}

THCTL3_Instrument::~THCTL3_Instrument()
{
}

//-----------------------------------------------------------------------------
void THCTL3_Instrument::registerModule(Core::InstrumentModule &mod)
{
	Instrument::registerModule(mod);
	PciFabric *pFab(dynamic_cast<PciFabric*>(&mod));
	if (pFab) {
		kernelRev = pFab->getKernelRev();
		pFab->setEventFabric(_imaFabric); // Cross register to the THCTL ImaFabric.
	}
}

const std::string &THCTL3_Instrument::getInstallDir() const
{
	return _thctlFactory.findInstallDir();
}

const std::string &THCTL3_Instrument::getFactoryName() const
{
	return _thctlFactory.name();
}

int  THCTL3_Instrument::getResourceSpaceSize() const
{
	return MaxNumRelRsrc;
}

void THCTL3_Instrument::getThreadableRsrcTable(Core::InstrumentBase::ThreadableRsrcTable &tTbl)
{
    // THCTL has no AdapterBoard referenced items and is not part of the Instancing segBus assignment process.
}

bool THCTL3_Instrument::checkAndClearStatus(Core::TesterBus::ErrorStatus &estat)
{
	bool err(_myBus.checkAndClearStatus(estat));
	err |= _imaFabric.checkAndClearStatus(estat); // Ima fabric handles evs errors.
	err |= _thcMod.checkAndClearStatus(estat);
	// Do PciFabric errors after all other slots / event info is added.
	err |= _imaFabric.getPciFabric().checkAndClearStatus(estat);
	return err;
}

void THCTL3_Instrument::instantiateDependencies(Core::InstrumentConfig::ConfigMode mode, Core::InstrumentIDMap const &simIDs)
{
	if (Core::TesterBus::InstrumentTable::getInstrumentTable().getAllSlots()[getSlotId()+1])
		return; // Backplane instrument already inplace, skip add.

	// Instantiate the backplane instrument module.
	//  The backplane (a separate FRU) contains History information.
	//  A simple instrument is used to provide this to the system.
	Core::HWContext hwc; // Get the Backplane I2c, it is needed to read the eeprom.
	Core::I2C_Bus &bpI2c(_myBus.getI2cBus("CpiB2"));
	Core::I2C_EepromT1 bpEep(getInstrInfo(), "BackplaneEep", bpI2c, 0);
	Core::IdEeprom idEep(new Core::EepromSection(bpEep, "Id", 256, 256));
	Core::InstrumentId bpId; //  Now read the Id info and create the instrument.
	idEep.registerId(bpId);
	if (!idEep.updateInstrId(hwc)) {
		Core::InstrumentIDMap::const_iterator itr(simIDs.find(getSlotId()+1));
		if (itr != simIDs.end())
			bpId = itr->second;
		else
		bpId = ImaBackplane::getDefaultId();
	}

	// Then stuff it into the instrument table for our IMA module.
	Core::Instrument *bpInstr(new ImaBackplane(bpId, bpI2c));
	std::stringstream indexName;
	indexName <<"IMA"<<_myBus.getPciFabric().getImaId()<<"_"<<bpInstr->getName();
	bpInstr->registerIndexName(indexName.str());
	Core::TesterBus::InstrumentTable::getInstrumentTable().add(getSlotId()+1, bpInstr);
}

//-----------------------------------------------------------------------------------------
void THCTL3_Instrument::instantiateDrivers()
{
        getPowerIta(_instrInfo.accessTypeInfo()); // Register DCSYNC2 ITA power driver.
}

//-----------------------------------------------------------------------------------------
void THCTL_Instrument::instantiateDrivers()
{
    _myBus.instantiateDrivers(_instrInfo.accessTypeInfo());
    new ThctlPower(_instrInfo.accessTypeInfo());
}

void THCTL3_Instrument::identifyUnisonIDrivers()
{
}

//-----------------------------------------------------------------------------------------
void THCTL3_Instrument::hwProbe(Core::HWContext &hwc)
{
	// Prior to validating the JTag finalize the construction.
	//  For THCTL this must occur here to allow the PciFabric to register it's JTagDevices.
        if (_isThctl3) {
            _cmiCpld = new Core::Fpga(_instrInfo, "CMICPLD");
            _cmiCpld->setJTagDevice(*new Core::JTagDevice(_myBus.getJTagPort("JTag1_1"), "CMI", 1, *new Core::JTagDevice::DevControl("MAX10",   1,  10,   0x006,  0x007, 0x3fb, 0x151)));
        }
	_myBus.finalizeConstruction // Includes definition of the CPIn JTag device.
		(new Core::JTagDevice(_myBus.getJTagPort("JTag1_0"), "CPIn", 1, _myBus.getJTagDevControl()));
	_myBus.validateJTag(hwc); // First validate JTag, this may determine Hw module existence.
	registerUniqueId(_myBus.getUid(hwc)); // Register our Uid if we have one.

    Cosmos::BitMask seg1Msk; // Seg1 is EVS.  This has the EventLink ResourceItems.
    for(int i(RelRsrcSlot0); i <= RelRsrcLastSlot; ++i) seg1Msk += getBaseRsrc()+i;
    seg1Msk += getBaseRsrc()+RelRsrcAdjIma; // The alternate IMA module.

    Cosmos::BitMask seg2MskHw; // Establish our resource / bus assignment.
    Cosmos::BitMask seg2MskSw;
    //
    // Add the systrig resources to the software mask on IMA 0 only
    const int numSysTrig = 64;
    seg2MskHw += getBaseRsrc()+RelRsrcSysThc; // THC system resource assignment.
    seg2MskSw = seg2MskHw;
    if (_myBus.getPciFabric().isMasterIma()) {
        for (int sysTrig = 0; sysTrig < numSysTrig; sysTrig++) {
            seg2MskSw += getBaseRsrc() + RelRsrcSysTrigIn + sysTrig;
            seg2MskSw += getBaseRsrc() + RelRsrcSysTrigOut + sysTrig;
        }
    }
	_myBus.initBus(0, Cosmos::BitMask::emptyMask()); // Update seg0 rsrc masks.
    _myBus.initBus(1, seg1Msk); // EVS Seg1 - EventLink rsrc masks.
    _myBus.initBus(2, seg2MskSw, seg2MskHw); // THC - Seg2 get the reset.

	if (hwc.isSimMode()) // Enable broadcast simulation support, THCTL CPI defines 32Meg Bar5 space for broadcast.
		static_cast<Phoenix::ClaimablePciDevice&>(_myBus.getPciFabric().getCpiDevice()).setBarSize(5,0x2000000);

    registerRsrcList(seg1Msk + seg2MskSw); // Report total to our parent.
	_state = Instanciated;
}

// Create the special Resoruce Groups for the instrument.
void THCTL3_Instrument::createSpecialGroups()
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

	int const thctlSlotNum(imaId == 0 ? 30 : 62);
	// Create resource for the diag mode THCTL pin.  Resource name should
	// match the Unison pseudo-pin name.  Resource number is chosen to match
	// the THC resource in seg 2.
	tMsk = 0; tMsk += getBaseRsrc()+RelRsrcSysThc;
	std::stringstream thctlRsrcName;
	thctlRsrcName << "Slot" << thctlSlotNum << ".THCTL_1" ; 
	rMgr.createResourceGroup(thctlRsrcName.str(), tMsk);

	std::string evsName("EVS");
	evsName+=(imaName.str()+"_");
	for(int i(RelRsrcSlot0); i < RelRsrcLastSlot; ++i) {
		std::stringstream rsrcName;
		rsrcName<<evsName<<"SLOT"<<i;
		tMsk = 0; tMsk += getBaseRsrc()+i; rMgr.createResourceGroup(rsrcName.str(), tMsk);
	}
	const int numSysTrig = 64;
	tMsk = 0; tMsk += getBaseRsrc()+RelRsrcThctlCpi;
	rMgr.createResourceGroup((evsName+"THCTL_CPIN"), tMsk);
	tMsk = 0; tMsk += getBaseRsrc()+RelRsrcAdjIma;
	rMgr.createResourceGroup((evsName+"CROSSLINK"), tMsk);
    if (_myBus.getPciFabric().isMasterIma()) {
        for (int sysTrig = 0; sysTrig < numSysTrig; sysTrig++) {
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
        if (_isThctl3) {
            tMsk = 0; tMsk += thctlSlotNum;
            rMgr.growResourceGroup("_PHX_THCTL3", tMsk);
        }
        if (_isThctl3
            || ((_instrInfo.getId().partNum().find("-1297") != std::string::npos)
                && _instrInfo.getId().revisionId() >= "KA")) { // To be used by THCTL diag to determine if the new fan speed algorithm should be used
            tMsk = 0; tMsk += thctlSlotNum;
            rMgr.growResourceGroup("_THCTLNEWFAN", tMsk);
        }
	_imaFabric.createRsrcGroups(); // Create the needed resource groups.
}

void THCTL3_Instrument::powerOnReset(Core::HWContext &hwc)
{
	_imaFabric.resetDDS(hwc); // First reset the system clocks.

	int revErr(0);
	Core::Register &reg(hwc.getRegister());
	using namespace THCTL::SEG2; // Set to Segment2 access.
	reg.setRegisterBus(*_myBus.getRegBuses()[2]);
	unsigned int thcRev(reg.read(CPIN::FPGA_REV));
	if (reg.isSimMode()) thcRev = kernelRev = 0xffffff;
	if (thcRev < 0x010210) revErr |= 1;
	if (kernelRev < 0x010113) revErr |= 2;
	if (revErr) {
		std::cout<<"********************************************************************"<<std::endl
				 <<"********************************************************************"<<std::endl
				 <<"*** Cannot properly reset system. ***"<<std::endl;
		if (revErr & 1)
			std::cout<<"*** THCTL-THC Fpga revision issue, rev= 0x"
					 << std::hex << thcRev << std::dec <<" requires >= 0x00010210"<<std::endl;
		if (revErr & 2)
			std::cout<<"*** PhoenixITF driver revision issue, rev= 0x"
					 << std::hex << kernelRev << std::dec <<" requires >= 0x010113"<<std::endl;
		std::cout<<"********************************************************************"<<std::endl
				 <<"********************************************************************"<<std::endl;
	}
	else
		_myBus.powerOnReset(hwc); //  Then trigger a board reset.
}

void THCTL3_Instrument::configFinalize(Core::HWContext &hwc, Core::InstrumentConfig::ConfigMode cmode)
{
	if (!_myBus.isAlive(hwc)) _state = ConfigError;
    else Instrument::configFinalize(hwc, cmode);
    if (!isConfigured()) return;

	_imaFabric.initClkRef(hwc);

	// All setup, start the statusMirror/Poller, with access limited to what is configured.
	Cosmos::BitMask pollerSegments;
	if (_evsMod.isConfigured()) pollerSegments += 1;
	if (_thcMod.isConfigured()) pollerSegments += 2;
	_myBus.initializeMirror(hwc, pollerSegments);
        getPowerIta(_instrInfo.accessTypeInfo()).initSwitcherFreq(hwc); // DCSYNC2
}

void THCTL_Instrument::configFinalize(Core::HWContext &hwc, Core::InstrumentConfig::ConfigMode cmode)
{
	if (!_myBus.isAlive(hwc)) _state = ConfigError;
    else Instrument::configFinalize(hwc, cmode);
    if (!isConfigured()) return;

	_imaFabric.initClkRef(hwc);

	// All setup, start the statusMirror/Poller, with access limited to what is configured.
	Cosmos::BitMask pollerSegments;
	if (_evsMod.isConfigured()) pollerSegments += 1;
	if (_thcMod.isConfigured()) pollerSegments += 2;
	_myBus.initializeMirror(hwc, pollerSegments);
}

void THCTL3_Instrument::initialize(Core::HWContext &hwc)
{
	// THCTL must do serial initialization for each module / segBus section.
	Instrument::initSerial(hwc);
}

void THCTL3_Instrument::fullReset(Core::HWContext &hwc)
{
	// THCTL must do serial reset for each module / segBus section.
	Instrument::resetSerial(hwc);
}

void THCTL3_Instrument::fastReset(Core::HWContext &hwc)
{
	if (!isConfigured()) return; // Skip if not configured.

	// Note:: Fast reset does not have a serial mode since this is not fast.
	// Need to do whatever is called for at instrument level to fast reset.
	//  For THCTL the registered drivers should handle this.
}

void THCTL3_Instrument::selfInit(Core::HWContext &hwc)
{
	if (!isConfigured()) return; // Skip if not configured.

	if (_imaFabric.isMaster())
		_imaFabric.initialize(hwc); // Establish the EventFabric setup.

	selfReset(hwc);
	if (_state >= Configured) {
		// Make sure the cal data object has been instantiated before cal expired
		// checking occurs.  This is the cal data object for cal expired checking
		// only, the actual cal data are found in ThctlBoardCalData.
		ThctlInstrCal &caldata(ThctlInstrCal::reference(getInstrInfo(), Core::InstrCal::READONLY_CAL));
		// No hardware cal to load.
	}
}

void THCTL3_Instrument::selfReset(Core::HWContext &hwc)
{
	if (!isConfigured()) return; // Skip if not configured.

	std::stringstream detail;
	if (!_evsMod.isConfigured()) detail<<" EVS-"<<_evsMod.getStateString(false);
	if (!_thcMod.isConfigured()) detail<<" THC-"<<_evsMod.getStateString(false);

	if (_imaFabric.isMaster()) { // Program the default frequency and force initialization.

		hwc.usDelay().wait();	// Wait for all reset delays in process.
		_imaFabric.setClkRefFreq(-1, 0, true);

		if (!_evsMod.isConfigured() || !_thcMod.isConfigured())
			std::cout<<"****"<<getIndexName()<<":"<<getName()
					 <<"-ImaFabric not available:"<<detail.str()<<std::endl;
		else if (!_imaFabric.checkAlignment(hwc, Core::ConfigDisplay::Extra))
			std::cout<<"****"<<getName()<<"-ImaLinkAlignment complete with errors ****"<<std::endl;

		_imaFabric.defaultEvsSetup(hwc); // Then default evs setup.
	}
	else if (!_evsMod.isConfigured() || !_thcMod.isConfigured())
		std::cout<<"****"<<getIndexName()<<":"<<getName()
				 <<"-ImaFabric not available:"<<detail.str()<<std::endl;
}

//------------------------------------------------------------------
//-----------------------------------------------------------------------------
THCTL3_Instrument::THCTL_BusSm::THCTL_BusSm(const Core::InstrumentInfo &info, InstrumentPciFabric &pci):
    CPInModule(info,pci), 
    _imaFabric(0),
    _rhSensor(0)
{
    if (info.getName() == "LTXC_PHX_THCTL3")
        _rhSensor = new THCTL_BusSm::I2C_HDC302xRhSensor(getI2cBus("CpiId"),0);
}

THCTL3_Instrument::THCTL_BusSm::~THCTL_BusSm()
{
}

void THCTL3_Instrument::THCTL_BusSm::configInitialize(Core::HWContext &hwc, Core::InstrumentConfig::ConfigMode cmode)
{
	if ((cmode >= Load) && _imaFabric) {
		_imaFabric->disableEventLink(hwc);
		hwc.usDelay().wait();		// Wait for all slots before continuing.
	}
	CPInModule::configInitialize(hwc, cmode);
}

double THCTL_Instrument::THCTL_BusSm::getTemp(Core::HWContext &hwc, unsigned id) const
{
    if (id >= 0 && id <= 3)
        return CPInativeModule::getTemp(hwc, id);
    else if (_rhSensor) { // Use ID 4 and 5 for new Temperature/humidity sensor
        if (id <= 5)
            return _rhSensor->readSensor(hwc, id == 4);
    }
    return -1.0;
}

void THCTL3_Instrument::THCTL_BusSm::displayExtra(Core::HWContext &hwc, std::ostream &str, Core::ConfigDisplay::Flags flgs, const std::string &offs) const
{
    CPInModule::displayExtra(hwc, str, flgs, offs); // Call implementation in base object
    // THCTL3 has an extra tamperature/humidity sensor
    if ((flgs & Core::ConfigDisplay::Extra) && _rhSensor) {
        double humidity, temp;
        temp = getTemp(hwc, 4);
        humidity = getTemp(hwc, 5);
        if(Cosmos::OStreamFlags::isXml(str)) {
            str << "<RHTemp>" << temp << "</RHTemp>" << "<RH>" << humidity << "</RH>" << std::endl;
        }
        else {
            str << offs <<  "RH Sensor: Temperature: " << temp << "C / " <<  "RH: " << humidity << "%" << std::endl;
        }
    }
}

namespace {
	std::string itos(int v) {
		std::stringstream sstr;
		sstr<<v;
		return sstr.str();
	}
	std::string dtos(double v) {
		std::stringstream sstr;
		sstr<<v;
		return sstr.str();
	}
}

//-----------------------------------------------------------------------------
THCTL3_Instrument::THCTL_BusSm::I2C_HDC302xRhSensor::I2C_HDC302xRhSensor(Core::I2C_Bus &i2c, int chipId, double lsb, Core::I2C_Bus::Speed spd)
	: _i2c(i2c), _chipId(chipId << 1), _lsb(lsb), _speed(spd)
{
	if ((chipId < 0) || (chipId > 3))
		COSMOS_THROW(Cosmos::RuntimeError, "I2C_HDC302xRhSensor:: Illegal chipId",
					 (_i2c.name()+" Id="+itos(chipId)));

	if (lsb < 0)
		COSMOS_THROW(Cosmos::RuntimeError, "I2C_HDC302xRhSensor:: Illegal lsb",
					 (_i2c.name()+" Lsb="+dtos(lsb)));
}

THCTL3_Instrument::THCTL_BusSm::I2C_HDC302xRhSensor::~I2C_HDC302xRhSensor()
{
}

int THCTL3_Instrument::THCTL_BusSm::I2C_HDC302xRhSensor::getI2cBaseAddr() const
{
	return 0x88;
}
	
//-----------------------------------------------------------------------------
bool THCTL3_Instrument::THCTL_BusSm::I2C_HDC302xRhSensor::isAvailable(Core::HWContext &hwc) const
{
	if (hwc.isSimMode()) return true;

	unsigned char cmd(getI2cBaseAddr() | _chipId);
	Cosmos::Mutex::Lock portLock(_i2c.getMutex()); // Get access to port.
	_i2c.init(hwc,_speed); // Select port and set scan speed.
	// Trigger busy poll on port by doing a device select.
	bool avail(_i2c.write(hwc, &cmd, 1, true, true) || // Try 2 times.
			   _i2c.write(hwc, &cmd, 1, true, true));
	_i2c.disable(hwc);			// Done, disable access.
	return avail;
}

//-----------------------------------------------------------------------------
double THCTL3_Instrument::THCTL_BusSm::I2C_HDC302xRhSensor::readSensor(Core::HWContext &hwc, bool readTemp) const
{
	if (hwc.isSimMode()) return -45.0;

	Cosmos::Mutex::Lock portLock(_i2c.getMutex()); // Get access to port.
	_i2c.init(hwc,_speed);		// Select port and set scan speed.

	bool err(false);
	std::string errStr;

	unsigned char wcmd[3];
	unsigned char cval[6];
	wcmd[0] = (getI2cBaseAddr() | _chipId);
	wcmd[1] = 0x24;				// Trigger on demand read temp/humidity, low power
	wcmd[2] = 0x0;
	unsigned char rcmd(getI2cBaseAddr() | _chipId | 1); 
	for(int trys = 2; trys > 0; --trys) { // Try access 2 times.
            _i2c.blockRead(hwc, wcmd,3, &rcmd,1, cval, 6); // 2 bytes temp, 2 bytes RH, 2 bytes CRC (one per temp/RH) ignored for now.
		err = _i2c.hasError(hwc, &errStr);
		if (!err) break;
	}
	_i2c.disable(hwc);			// Done, disable access.

	if (err) {
		hwc.getCOut()<<"****I2C_HDC302xRhSensor::"<<_i2c.name()<<" access error= "<<errStr<<std::endl;
		return 0.0;
	}
	union { // Convert value
		short whole;
		unsigned char buff[2];
	} split16;
	split16.whole = 0;
        if (readTemp) {
            split16.buff[1] = cval[0];
            split16.buff[0] = cval[1];
            return (-45.0) + 175.0 * (_lsb * split16.whole); // Conversion to deg C
        }
        else {
            split16.buff[1] = cval[3];
            split16.buff[0] = cval[4];
            return 100 *(_lsb * split16.whole); // Conversion to humidity %
        }
}

//-----------------------------------------------------------------------------
void THCTL3_Instrument::THCTL_BusSm::I2C_HDC302xRhSensor::initOS(Core::HWContext &hwc, int mode, double tOS, double tHys)
{
    // Add code here if we want to enable alarms or other features in the future.
}

//-----------------------------------------------------------------------------
