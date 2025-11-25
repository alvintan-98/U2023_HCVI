/*************************************************************************\    
* (c) Copyright 2010-2011 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
#include "StandaloneXAdapter.h" // 1st include to assure can compile standalone.
#include "config/infrastructures/PhxInfrastruc/databus/InstrumentFactory.h"
#include "config/infrastructures/PhxInfrastruc/independent/ICpiFabric.h" // Needed for testharness.

#define CREATE_CODEFLASH_TESTHARNESS 1
//#define SELFLOAD_CPI_TESTHARNESS 1

using namespace LTXC;
using Phoenix::XAdapterInstrument;

//-----------------------------------------------------------------------------
namespace {
	enum relativeResourceAssignments {
		RelRsrcBig    =  0,		// Each segment needs its own rsrc for access in bus debug scripts.
		RelRsrcBig2   =  1,		// Each segment needs its own rsrc for access in bus debug scripts.
		RelRsrcSeg1   =  2,
		MaxNumRelRsrc = 16		// Keep minimum resource assignment at 16.
	};

    Phoenix::InstrumentFactory<XAdapterInstrument> myFac("LTXC_PHX_XAdapter", Phoenix::InstrumentPciFabric::XAdapter);

#ifdef SELFLOAD_CPI_TESTHARNESS
	// Used to test the CPI self load capability in a DMDx system setting.
	class LoaderShadow : public Phoenix::CpiFpga::LoadPort {
		Phoenix::CpiShadowSpi       _spiShadower;
		Phoenix::CpiFpga::LoadPort &_shadowPort;
	public: 
		LoaderShadow(const Core::InstrumentInfo &i, Phoenix::CpiFpga::LoadPort &p):
			_spiShadower(i), _shadowPort(p) { }
		~LoaderShadow() { }
		void triggerLoad(Core::HWContext &hwc) { _shadowPort.triggerLoad(hwc); }
		Core::SPI_Bus             &getSpiBus() { return _spiShadower; }
		void        setSpi(Core::SPI_Bus &spi) { _spiShadower.setShadow(spi); }
	private: // Disallow copies of any kind.
		LoaderShadow(const LoaderShadow&);
		LoaderShadow &operator=(const LoaderShadow&);
	};

	Phoenix::InstrumentPciFabric &shadowLoader(const Core::InstrumentInfo &iInfo,
											   Phoenix::InstrumentPciFabric &pci) {
		pci.setLoadPort(*new LoaderShadow(iInfo, pci.getCpiLoadPort()));
		return pci;
	}

	void createSelfLoadSpi(Phoenix::InstrumentPciFabric &pci,
						   Core::InstrumentBusSM &busSM) {
		static_cast<LoaderShadow&>(pci.getCpiLoadPort())
			.setSpi(*new Phoenix::ICpi::SupportFabric::ICpi_CodeSpi
					(busSM.getI2cBus("CpiB1").getMutex(), *busSM.getRegBuses()[1]));
	}
#else // Normal usage do nothing, pass PciFabric straight thru.
#define shadowLoader(a,b) b
#define createSelfLoadSpi(a,b) 
#endif

#ifdef CREATE_CODEFLASH_TESTHARNESS
	class TestLocalAccess : public Core::InstrumentModule {
	public:
		TestLocalAccess(Core::InstrumentInfo &iInfo):
			InstrumentModule(iInfo, "LocalCode"),
			_internalSpi(iInfo.getInstr().getBus().getI2cBus("CpiId").getMutex(), 
						 iInfo.getInstr().getRegisterBusByIndex(1)),
			_codeFlash(iInfo, "LocalCode", _internalSpi, 0x800000, 256, 31) 
		{
		}
		~TestLocalAccess() 
		{
		}

		Core::Eeprom *findEeprom(const std::string &n, std::string *lst) {
			Cosmos::Token tok(n.c_str());
			if (tok == "LocalImage") return &_codeFlash;
			if (lst && n.empty()) *lst = "LocalImage";
			return 0; 
		}

	private:
		Phoenix::ICpi::SupportFabric::ICpi_CodeSpi _internalSpi;
		Core::SPI_FlashX25 _codeFlash;

		// Disallow copies of any kind.
		TestLocalAccess(const TestLocalAccess&);
		TestLocalAccess &operator=(const TestLocalAccess&);
	};

#define createCodeAccess(a) new TestLocalAccess(a)
#else
#define createCodeAccess(a) 0
#endif
}

//-----------------------------------------------------------------------------
XAdapterInstrument::XAdapterInstrument(const Core::InstrumentId &id, Phoenix::InstrumentPciFabric &pci):
    Instrument(id), 
	_myBus(_instrInfo, shadowLoader(_instrInfo, pci), CPIxRegisterMapper::Generic),
	_xBrd(_instrInfo, _myBus.getBigXBus())
{
    _myBus.establishXBusSM(_xBrd); // Establish the xBusSM prior to anything else.

    registerCore(_myBus, _myBus.idEeprom(), _myBus.instrHistory(), _myBus.calDataStore());
	registerModule(_xBrd);	// Register the xbus as a simple module interface.

	// Test structure to access code Flash locally.
	createSelfLoadSpi(pci, _myBus);
	Core::InstrumentModule *testCodeAccess(createCodeAccess(_instrInfo));
	if (testCodeAccess) registerModule(*testCodeAccess);

    // After all completion of all sections/segments finalize the Construction.
    _myBus.finalizeConstruction();
}

//-----------------------------------------------------------------------------
XAdapterInstrument::~XAdapterInstrument() 
{
}

//-----------------------------------------------------------------------------
const std::string &XAdapterInstrument::getInstallDir() const
{
    return myFac.findInstallDir();
}

const std::string &XAdapterInstrument::getFactoryName() const
{
    return myFac.name();
}

//-----------------------------------------------------------------------------
void XAdapterInstrument::getThreadableRsrcTable(Core::InstrumentBase::ThreadableRsrcTable &tTbl)
{
	_myBus.getThreadableRsrcTable(tTbl);
}

//-----------------------------------------------------------------------------
// Called at program load time, shutdown time, and after every device tested.
// Checks for any instrument errors to record them in the error status mechanism.
//
bool XAdapterInstrument::checkAndClearStatus(Core::TesterBus::ErrorStatus &estat) 
{ 
	return _myBus.checkAndClearStatus(estat);
}

//-----------------------------------------------------------------------------
void XAdapterInstrument::initialize(Core::HWContext& hwc) 
{
    if (!isConfigured()) return;

    // Must do serial initialization for each module / segBus section.
    Instrument::initSerial(hwc);
}

//-----------------------------------------------------------------------------
// Called at program load time and unload time or if user hits reset button.
// e.g. Could reload cal values
// Should run in order 5 ms.
void XAdapterInstrument::fullReset (Core::HWContext& hwc) 
{
    if (!isConfigured()) return;

    // Must do serial reset for each module / segBus section.
    Instrument::resetSerial(hwc);
}

//-----------------------------------------------------------------------------
// Called at the beginning of every device test.
// Not called at end of test so that tools can query results.
// Should run in order 10 Us.
void XAdapterInstrument::fastReset (Core::HWContext& hwc) 
{
    if (!isConfigured()) return;

	// With serial Initialization required, leave fast Reset to the registered drivers.
}

//-----------------------------------------------------------------------------
// Currently the property manger instantiates drivers.
// This method is reserved for future use when we re-factor drivers.
// Leave as a no-op for now.
void XAdapterInstrument::instantiateDrivers() 
{
	_myBus.instantiateDrivers(_instrInfo.accessTypeInfo());
}

void XAdapterInstrument::identifyUnisonIDrivers()
{
}

//-----------------------------------------------------------------------------
int XAdapterInstrument::getResourceSpaceSize() const 
{ 
    return MaxNumRelRsrc;
}

//-----------------------------------------------------------------------------
void XAdapterInstrument::hwProbe (Core::HWContext & hwc) 
{
    _myBus.validateCPIx( hwc); // First validate JTag, this may determine Hw module existence.
	static_cast<Core::InstrumentModule&>(_xBrd).validId(hwc); // See if module exists.
    Cosmos::BitMask seg1Msk, big1Msk, big2Msk;
    // Do not assign a resource to the huge bus this triggers unison init errors.
    //  Unison (TR_WRITE) huge bus register table is built when HugeBus resource exist.
    //  If this XAdapter is only instrument in system with huge bus there is no Unison driver to provide data.
    const Cosmos::BitMask &hugeMsk = Cosmos::BitMask::emptyMask();

    seg1Msk += getBaseRsrc() + RelRsrcSeg1;
    big1Msk += getBaseRsrc() + RelRsrcBig;
    big2Msk += getBaseRsrc() + RelRsrcBig;
	_myBus.initBus(seg1Msk, big1Msk, big2Msk, hugeMsk);
	registerRsrcList(seg1Msk + big1Msk + big2Msk + hugeMsk);

    _state = Instanciated;
}

//-----------------------------------------------------------------------------
void XAdapterInstrument::configFinalize(Core::HWContext &hwc, Core::InstrumentConfig::ConfigMode cmode)
{
	if (!_myBus.isAlive(hwc)) _state = ConfigError;
    else Instrument::configFinalize(hwc, cmode);
    if (!isConfigured()) return;
	_myBus.initializeMirror(hwc, true); // All our FPGA's are setup, start the statusMirror/Poller.
}

//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
XAdapterInstrument::DmyXBrd::DmyXBrd(const Core::InstrumentInfo &iInfo, Core::RegisterBus &b):
	InstrumentBusSM(iInfo, "DmyXBrd"),
	_bigBus(b), 
	_i2cMutex(__FILE__),
	_i2cBus(_i2cMutex, /*register*/ 1, "i2c_bus1", _bigBus),
	_idEep(iInfo, (iInfo.getName()+"_IdEeprom").c_str(), _i2cBus, /*chipId*/0, 2048, LTXC::Core::I2C_Bus::S100k),
	_idTrans(new Core::EepromSection(_idEep, "XseriesId", 0, 256), /*simParentId*/ iInfo.getId()),
	_eventLink(iInfo)
{
	_idTrans.registerId(_adpId);
	iInfo.getInstr().registerEeprom(*new Core::EepromSection(_idEep, "InstId-Spare",   256, _idEep.getSize()-512));
	iInfo.getInstr().registerEeprom(*new Core::EepromSection(_idEep, "InstId-Scratch", _idEep.getSize()-256, 256));
	_state = Instanciated;
}

XAdapterInstrument::DmyXBrd::~DmyXBrd()
{
}

bool XAdapterInstrument::DmyXBrd::isAlive(Core::HWContext &hwc, std::ostream *str) const
{
	bool alive(false);
	if (_state >= Instanciated) {
		Core::Register &reg(hwc.getRegister());
		reg.setRegisterBus(_bigBus); // Read/Write something common. 
		reg.write(1, 0); 		// Write pat to Eeprom port.
		unsigned int vId1 = reg.read(0);
		unsigned int dbg1 = reg.read(1);
		reg.write(1, 1);
		unsigned int vId2 = reg.read(0);
		unsigned int dbg2 = reg.read(1);
		//std::cout<<" RegRead:"<<std::hex<<" "<<vId1<<"=="<<vId2
		//  <<" "<<dbg1<<" / "<<dbg2<<std::dec<<std::endl;
		alive = ((vId1 == vId2) && (dbg1 != dbg2));
		alive |= hwc.isSimMode();
	}
	if (str) *str << getStateString(alive);
	return alive;
}

Core::RegisterBus &XAdapterInstrument::DmyXBrd::getAssignedRegBus(int)
{
	return _bigBus;
}

bool XAdapterInstrument::DmyXBrd::checkAndClearStatus(Core::TesterBus::ErrorStatus&)
{
	return false;
}

void XAdapterInstrument::DmyXBrd::busInit()
{
}

//-----------------------------------------------------------------------------
void XAdapterInstrument::DmyXBrd::hwProbe(Core::HWContext &hwc)
{
	_state = Configured;
}

void XAdapterInstrument::DmyXBrd::configInitialize(Core::HWContext &hwc, ConfigMode cmode)
{
	_state = Configured;
	configFinalize(hwc, cmode);
}

void XAdapterInstrument::DmyXBrd::configFinalize(Core::HWContext &hwc, ConfigMode cmode)
{
	if (_state == Configured) {
		if (!isAlive(hwc)) _state = ConfigError;
		else {
			_state = IsAlive;
			_idTrans.updateInstrId(hwc);
		}
	}
}

Core::IdEeprom *XAdapterInstrument::DmyXBrd::findIdEeprom()
{
	return &_idTrans;
}

bool XAdapterInstrument::DmyXBrd::validId(Core::HWContext &hwc)
{
	if (hwc.isSimMode()) return true;
	if (!isAlive(hwc)) { // Instrument  not responsive, 
		_state = NonExistent;	// Cannot talk to Instrument, the board is non-existent.
		return false;
	}
	else if (_state < IsAlive) _state = Configured;
	return true; // Reg access ok, Eeprom should be accessable.
}

void XAdapterInstrument::DmyXBrd::print(std::ostream &str) const
{
	// Issue display to the module (bypass BusSM) so we print the id if available.
	InstrumentModule::print(str);
}

void XAdapterInstrument::DmyXBrd::displayConfig(Core::HWContext &hwc, std::ostream &ostr, 
												Core::ConfigDisplay::Flags flags, const std::string &offs) const
{
	// Issue display to the module (bypass BusSM) so we print the id if available.
	InstrumentModule::displayConfig(hwc, ostr, flags, offs);
}

//-----------------------------------------------------------------------------
