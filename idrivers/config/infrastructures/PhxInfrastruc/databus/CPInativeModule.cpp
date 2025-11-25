/*************************************************************************\
* (c) Copyright 2012-2012 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Credence.  All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/
#include "CPInativeModule.h" // Assure can compile standalone
#include "instrument_generic/generic/Instrument.h"
#include "testerbus/manager/InstrumentTable.h"
#include "CpiTestSupport.h"

#include "registers/CPIN_ONLY.h"

using namespace LTXC;
using Phoenix::CPInativeModule;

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
	const XDB::REG_MASK_TYPE SEG0_STATU_DSQ2ST_ERR = 0x00000002;
	const XDB::REG_MASK_TYPE SEG0_STATU_DSQ1SD_ERR = 0x00000004;
	const XDB::REG_MASK_TYPE SEG0_STATU_DSQ2SD_ERR = 0x00000008;
	const XDB::REG_MASK_TYPE SEG0_STATU_DSPLL_ERR  = 0x00000020;
	const XDB::REG_MASK_TYPE SEG0_STATU_DSPLL_STAT = 0x00000040;
	const XDB::REG_MASK_TYPE SEG0_STATU_DSINI_DONE = 0x00000080;
}

//-----------------------------------------------------------------------------
const Core::JTagDevice::DevControl &CPInativeModule::getJTagDevControl()
{
	return Core::JTagDevice::getControl("EP2AGX"); // Return Arria 2GX dev info.
}

Core::RegisterBus &CPInativeModule::BusAccess::getRegisteredBus(int segId) const
{
	return (_parent) ? *_parent->getRegBuses().at(segId) : // Ensure CpiBus are not re-registered
	       (segId < 0 || segId >= size()) ?
	       Core::RegisterBus::getNullBus() : cpiBus(segId).registerToBusManager();
}

//-----------------------------------------------------------------------------
CPInativeModule::CPInativeModule(Core::InstrumentInfo const &iInfo, Phoenix::InstrumentPciFabric &instrPci, std::string const &name, BusAccess *const busAccess):
	InstrumentBusSM(iInfo, name),
	_busAccess(busAccess),
	_segBus0(busAccess->getRegisteredBus(0)),
	_segBus1(busAccess->getRegisteredBus(1)),
	_segBus2(busAccess->getRegisteredBus(2)),
	_segBus3(busAccess->getRegisteredBus(3)),
	_segBus4(busAccess->getRegisteredBus(4)),
	_segBus5(busAccess->getRegisteredBus(5)),
	_pciCfgBus(instrPci.getCpiDevice(), "CpiCfgBus"),
	_serialMutexS1((iInfo.getName()+"_SerialSeg1").c_str()),
	_i2cPort0(_serialMutexS1, 0, "CpiId", _segBus1), 
	_i2cPort1(_serialMutexS1, 1, "CpiB1", _segBus1), 
	_i2cPort2(_serialMutexS1, 2, "CpiB2", _segBus1), 
	_spiPort0(_serialMutexS1, 0, "Spi0", _segBus1), 
	_spiPort1(_serialMutexS1, 1, "Spi1", _segBus1), 
	_spiPort2(_serialMutexS1, 2, "Spi2", _segBus1), 
	_brdIdEep(iInfo, "InstrId", _i2cPort0, 0, 8192, 32),
	_dataFlash(iInfo, "DataFlash", _spiPort0, 0x800000, 256, 32), // CPI SPI limit for timing spec is 31MHz
	_codeFlash(iInfo, "CodeFlash", instrPci.getCpiLoadPort().getSpiBus(), 0x800000, 256, 5), // Limit to 5MHz
	_instrId(new CpiIdEep(iInfo, CpiIdEep::InstrId, _brdIdEep)),
	_instrHist(new CpiFlash(iInfo, CpiFlash::History, _dataFlash)),
	_calStore(iInfo, CpiFlash::CalData, _dataFlash),
	_cpiFpga(iInfo, name, _codeFlash, instrPci.getCpiLoadPort())
{
	busAccess->setParent(this); // Ensure CpiBuses are not re-registered for BusManager tracing

	// Register all our buses.  Assure tables are filled in proper order.
	// Store segBuses first in regBuses (some code relies on _regBuses[N] = &_segBusN)
	Core::RegisterBus const &nullBus(Core::RegisterBus::getNullBus());
	if (!_segBus0.isEquivRegBus(nullBus)) registerRegBus(_segBus0);
	if (!_segBus1.isEquivRegBus(nullBus)) registerRegBus(_segBus1);
	if (!_segBus2.isEquivRegBus(nullBus)) registerRegBus(_segBus2);
	if (!_segBus3.isEquivRegBus(nullBus)) registerRegBus(_segBus3);
	if (!_segBus4.isEquivRegBus(nullBus)) registerRegBus(_segBus4);
	if (!_segBus5.isEquivRegBus(nullBus)) registerRegBus(_segBus5);
	registerRegBus(_pciCfgBus.registerToBusManager());
	registerI2cBus(_i2cPort0);
	registerI2cBus(_i2cPort1);
	registerI2cBus(_i2cPort2);

	// Register Spi port 1 and 2 for generic Debug access.
	registerSpiBusForDebugAccess(_spiPort1); 
	registerSpiBusForDebugAccess(_spiPort2);

	// Only register the available Spi ports (devices) we do not use.
	//  These are allocated (extracted) by other sections of the instrument.
	_availSpi.push_back(&_spiPort1);
	_availSpi.push_back(&_spiPort2);

	// Only register the available EepromSection (devices) we do not use.
	//  These are allocated (extracted) by other sections of the instrument.
	_availIdSec[CpiIdEep::AdapterId]    = new CpiIdEep(iInfo, CpiIdEep::AdapterId,    _brdIdEep);
	_availIdSec[CpiIdEep::BaseId]       = new CpiIdEep(iInfo, CpiIdEep::BaseId,       _brdIdEep);
	_availIdSec[CpiIdEep::FlyoverId]    = new CpiIdEep(iInfo, CpiIdEep::FlyoverId,    _brdIdEep);
	_availIdSec[CpiIdEep::InterposerId] = new CpiIdEep(iInfo, CpiIdEep::InterposerId, _brdIdEep);

	registerFpga(_cpiFpga); // Register our Fpga to our module.

	// Create/register general eeprom sections the Instrument.
	iInfo.getInstr().registerEeprom(*new CpiIdEep(iInfo, CpiIdEep::Spare,   _brdIdEep));
	iInfo.getInstr().registerEeprom(*new CpiIdEep(iInfo, CpiIdEep::Scratch, _brdIdEep));
	iInfo.getInstr().registerEeprom(*new CpiFlash(iInfo, CpiFlash::Scratch, _dataFlash));

	// Create DataSequencer objects
	CpiRegBus &cpiBus0(_busAccess->cpiBus(0));
	for (int segId(1), len(_busAccess->size()); segId < len; ++segId)
		_busAccess->cpiBus(segId).createDataSeqManager(cpiBus0); // We need bus0 to write and read seg0 registers

	// Register our mirrored status bits.
	// ** BITS that are not registered are DISABLED from mirroring.
	//  This assures only requested information is mirrored (which consumes bandwidth).
	//  NOTE: This needs to include Driver level interruptable (DMA) status.
	{
		using namespace CPIN_ONLY::SEG0::CPIN;
		cpiBus0.registerStatusItem(CpiSeg0_Mirror::TOUT_STAT,  Core::HwStatus::Error, SEG0_STATL, SEG0_STATL_TOUT_STAT, 0,true);
		cpiBus0.registerStatusItem(CpiSeg0_Mirror::INT_WCHDOG, Core::HwStatus::Error, SEG0_STATL, SEG0_STATL_INT_WCHDOG,0,true);
		cpiBus0.registerStatusItem(CpiSeg0_Mirror::IPIFC_ERR,  Core::HwStatus::Error, SEG0_STATL, SEG0_STATL_IPIFC_ERR, 0,true);
		cpiBus0.registerStatusItem(CpiSeg0_Mirror::IPFRM_ERR,  Core::HwStatus::Error, SEG0_STATL, SEG0_STATL_IPFRM_ERR, 0,true);
		cpiBus0.registerStatusItem(CpiSeg0_Mirror::IPLEN_ERR,  Core::HwStatus::Error, SEG0_STATL, SEG0_STATL_IPLEN_ERR, 0,true);
		cpiBus0.registerStatusItem(CpiSeg0_Mirror::IPPSN_ERR,  Core::HwStatus::Error, SEG0_STATL, SEG0_STATL_IPPSN_ERR, 0,true);
		cpiBus0.registerStatusItem(CpiSeg0_Mirror::IPTTY_ERR,  Core::HwStatus::Error, SEG0_STATL, SEG0_STATL_IPTTY_ERR, 0,true);
		cpiBus0.registerStatusItem(CpiSeg0_Mirror::IPBEN_ERR,  Core::HwStatus::Error, SEG0_STATL, SEG0_STATL_IPBEN_ERR, 0,true);
		cpiBus0.registerStatusItem(CpiSeg0_Mirror::IPENA_STAT, Core::HwStatus::Info,  SEG0_STATL, SEG0_STATL_IPENA_STAT,0,true);
		cpiBus0.registerStatusItem(CpiSeg0_Mirror::IPTRG_STAT, Core::HwStatus::Info,  SEG0_STATL, SEG0_STATL_IPTRG_STAT,0,true);
		cpiBus0.registerStatusItem(CpiSeg0_Mirror::OPCMD_ERR,  Core::HwStatus::Error, SEG0_STATL, SEG0_STATL_OPCMD_ERR, 0,true);
		cpiBus0.registerStatusItem(CpiSeg0_Mirror::OPARB_ERR,  Core::HwStatus::Error, SEG0_STATL, SEG0_STATL_OPARB_ERR, 0,true);
		cpiBus0.registerStatusItem(CpiSeg0_Mirror::OPLEN_ERR,  Core::HwStatus::Error, SEG0_STATL, SEG0_STATL_OPLEN_ERR, 0,true);
		cpiBus0.registerStatusItem(CpiSeg0_Mirror::OPCRD_ERR,  Core::HwStatus::Error, SEG0_STATL, SEG0_STATL_OPCRD_ERR, 0,true);
		cpiBus0.registerStatusItem(CpiSeg0_Mirror::OPENA_STAT, Core::HwStatus::Info,  SEG0_STATL, SEG0_STATL_OPENA_STAT,0,true);
		cpiBus0.registerStatusItem(CpiSeg0_Mirror::OPTRG_STAT, Core::HwStatus::Info,  SEG0_STATL, SEG0_STATL_OPTRG_STAT,0,true);
		cpiBus0.registerStatusItem(CpiSeg0_Mirror::EVLNK_ERR,  Core::HwStatus::Error, SEG0_STATL, SEG0_STATL_EVLNK_ERR, 0,true);
		cpiBus0.registerStatusItem(CpiSeg0_Mirror::EVCHK_ERR,  Core::HwStatus::Error, SEG0_STATL, SEG0_STATL_EVCHK_ERR, 0,true);
		cpiBus0.registerStatusItem(CpiSeg0_Mirror::EVADN_STAT, Core::HwStatus::Info,  SEG0_STATL, SEG0_STATL_EVADN_STAT,0,true);
		cpiBus0.registerStatusItem(CpiSeg0_Mirror::EVALC_STAT, Core::HwStatus::Info,  SEG0_STATL, SEG0_STATL_EVALC_STAT,0,true);
		cpiBus0.registerStatusItem(CpiSeg0_Mirror::EVPLC_STAT, Core::HwStatus::Error, SEG0_STATL, SEG0_STATL_EVPLC_STAT,0,true);

		cpiBus0.registerStatusItem(CpiSeg0_Mirror::DSQ1ST_ERR, Core::HwStatus::Error, SEG0_STATU, SEG0_STATU_DSQ1ST_ERR,0,true);
		cpiBus0.registerStatusItem(CpiSeg0_Mirror::DSQ2ST_ERR, Core::HwStatus::Error, SEG0_STATU, SEG0_STATU_DSQ2ST_ERR,0,true);
		cpiBus0.registerStatusItem(CpiSeg0_Mirror::DSQ1SD_ERR, Core::HwStatus::Error, SEG0_STATU, SEG0_STATU_DSQ1SD_ERR,0,true);
		cpiBus0.registerStatusItem(CpiSeg0_Mirror::DSQ2SD_ERR, Core::HwStatus::Error, SEG0_STATU, SEG0_STATU_DSQ2SD_ERR,0,true);
		cpiBus0.registerStatusItem(CpiSeg0_Mirror::DSPLL_ERR,  Core::HwStatus::Error, SEG0_STATU, SEG0_STATU_DSPLL_ERR, 0,true);
		cpiBus0.registerStatusItem(CpiSeg0_Mirror::DSPLL_STAT, Core::HwStatus::Info,  SEG0_STATU, SEG0_STATU_DSPLL_STAT,0,true);
		cpiBus0.registerStatusItem(CpiSeg0_Mirror::DSINI_DONE, Core::HwStatus::Error, SEG0_STATU, SEG0_STATU_DSINI_DONE,0,true);
	}
	using namespace CPIN_ONLY::SEG1::CPIN;
	for (int segId(1), len(_busAccess->size()); segId < len; ++segId) {
		//#Serial status is handled locally within each driver using the "Flow" controlled registers.
		CpiRegBus &cpiBus(_busAccess->cpiBus(segId));
		//#cpiBus.registerStatusItem(CpiSegX_Mirror::SER_ERR,  Core::HwStatus::Error, SEG_STATL, SEG_STATL_SER_ERR, 0,true);
		//#cpiBus.registerStatusItem(CpiSegX_Mirror::SER_BUSY, Core::HwStatus::Busy,  SEG_STATL, SEG_STATL_SER_BUSY,0,true);
		cpiBus.registerStatusItem(CpiSegX_Mirror::DMA_ERR,  Core::HwStatus::Error, SEG_STATL, SEG_STATL_DMA_ERR, 0,true);
		cpiBus.registerStatusItem(CpiSegX_Mirror::DMA_BUSY, Core::HwStatus::Busy,  SEG_STATL, SEG_STATL_DMA_BUSY,0,true);
		cpiBus.registerStatusItem(CpiSegX_Mirror::STP_ERR,  Core::HwStatus::Error, SEG_STATL, SEG_STATL_STP_ERR, 0,true);
		cpiBus.registerStatusItem(CpiSegX_Mirror::STP_BUSY, Core::HwStatus::Busy,  SEG_STATL, SEG_STATL_STP_BUSY,0,true);
		cpiBus.registerStatusItem(CpiSegX_Mirror::SEG_ERR,  Core::HwStatus::Error, SEG_STATL, SEG_STATL_SEG_ERR, 0,true);
		cpiBus.registerStatusItem(CpiSegX_Mirror::SGB_OFF,  Core::HwStatus::Error, SEG_STATL, SEG_STATL_SGB_OFF, 0,true);
		//#Flow Control is not mirrored as this can overwhelm the mirror for no real reason.
		//#cpiBus.registerStatusItem(CpiSegX_Mirror::SGB_HLD,  Core::HwStatus::Info,  SEG_STATL, SEG_STATL_SGB_HLD, 0,true);
		//#cpiBus.registerStatusItem(CpiSegX_Mirror::CMQ_G3Q,  Core::HwStatus::Info,  SEG_STATL, SEG_STATL_CMQ_G3Q, 0,true);
		//#cpiBus.registerStatusItem(CpiSegX_Mirror::CMQ_L1Q,  Core::HwStatus::Info,  SEG_STATL, SEG_STATL_CMQ_L1Q, 0,true);
		cpiBus.registerStatusItem(CpiSegX_Mirror::DSQ_ERR,  Core::HwStatus::Error, SEG_STATL, SEG_STATL_DSQ_ERR, 0,true);
		cpiBus.registerStatusItem(CpiSegX_Mirror::DSQ_BUSY, Core::HwStatus::Busy,  SEG_STATL, SEG_STATL_DSQ_BUSY,0,true);
		cpiBus.registerStatusItem(CpiSegX_Mirror::MF_DATA,  Core::HwStatus::Info,  SEG_STATL, SEG_STATL_MF_DATA, 0,true);
		cpiBus.registerStatusItem(CpiSegX_Mirror::DAC_NZ,   Core::HwStatus::Busy,  SEG_STATL, SEG_STATL_DAC_NZ,  0,true);
	}
}

CPInativeModule::~CPInativeModule()
{
	delete _busAccess;
}

//---------------------------------------------------------------------------
void CPInativeModule::instantiateDrivers(Core::InstrumentTypeInfo &tInfo)
{ // Instantiate our instrument TYPE ITA drivers. 
}

//---------------------------------------------------------------------------
bool CPInativeModule::isAlive(Core::HWContext &hwc, std::ostream *str) const
{
	bool alive(false);
	if (_state >= Instanciated) {
		Core::Register &reg(hwc.getRegister());
		using namespace CPIN_ONLY::SEG0; // Set to Segment0 access.
		reg.setRegisterBus(_segBus0);
		reg.write(CPIN::SEG_DIAG, 0x1235);
		unsigned int hwr1 = reg.read(CPIN::FPGA_REV);
		unsigned int dbg1 = reg.read(CPIN::SEG_DIAG);
		reg.write(CPIN::SEG_DIAG, 0xa7ce);
		unsigned int hwr2 = reg.read(CPIN::FPGA_REV);
		unsigned int dbg2 = reg.read(CPIN::SEG_DIAG);
		alive = ((hwr1 == hwr2) && 
				 ((dbg1 & 0xffff) == 0x1235) &&
				 ((dbg2 & 0xffff) == 0xa7ce));
		alive |= hwc.isSimMode();
	}
	if (str) *str << getStateString(alive);
	return alive;
}

double CPInativeModule::getTemp(Core::HWContext &hwc, bool hot) const
{
	return getSensorMgr().read((hot) ? 0 : 1, hwc);
}

bool CPInativeModule::hasTemp(bool hot) const
{
	return getSensorMgr().isSensorAvailable((hot) ? 0 : 1);
}

double CPInativeModule::getTemp(Core::HWContext &hwc, unsigned swId) const
{
	Core::SensorMgr const &sensorMgr(getSensorMgr());
	if (!sensorMgr.isSensorAvailable(swId))
		swId = 0; // defaults to hot temp (always exists)
	return sensorMgr.read(swId, hwc);
}

std::string CPInativeModule::getUid(Core::HWContext &hwc)
{
	_dataFlash.isAvailable(hwc);
	if (!_dataFlash.getUid().empty())
		return _dataFlash.getUid();	// Return UID if it has one.
	return ""; // Otherwise return an empty string.
}

Core::Eeprom *CPInativeModule::findEeprom(const std::string &name, std::string *nameList)
{
	Cosmos::Token tok(name.c_str());
	if (tok == "Code") return &_codeFlash;
	if (tok == "Data") return &_dataFlash;
	if (tok == "Id")   return &_brdIdEep;
	if (nameList && name.empty()) *nameList = "Code,Data,Id";
	return 0; 
}

//----------------------------------------------------------------------
Phoenix::InstrumentPciFabric &CPInativeModule::getPciFabric()
{
	return _busAccess->instrFabric();
}

void CPInativeModule::setCalBusState(Core::HWContext &hwc, int state)
{
        Core::Register &reg(hwc.getRegister());
	using namespace CPIN_ONLY::SEG0::CPIN; // Set to Segment0 access.
	const int CalBusMask(CALBUS_G | CALBUS_LS | CALBUS_HS | CALBUS_LF | CALBUS_HF);
	reg.setRegisterBus(_segBus0);
	int calBusState(reg.read(CALBUS)); // Get current CALBUS state
	reg.write(CALBUS, state & (CalBusMask | CALBUS_G_WE | CALBUS_LS_WE | CALBUS_HS_WE | CALBUS_LF_WE | CALBUS_HF_WE)); // Set new state.
	if ((reg.read(CALBUS) & CalBusMask) != (calBusState & CalBusMask))
	        hwc.usDelay() |= (calBusState & CALBUS_CVAL) >> CALBUS_CVAL_OFFSET; // If a relay changed state, set settling delay based on register setting
}

int CPInativeModule::getCalBusState(Core::HWContext &hwc)
{
        Core::Register &reg(hwc.getRegister());
	using namespace CPIN_ONLY::SEG0::CPIN; // Set to Segment0 access.
	reg.setRegisterBus(_segBus0);
	return reg.read(CALBUS) & (CALBUS_G | CALBUS_LS | CALBUS_HS | CALBUS_LF | CALBUS_HF);
}

Core::RegisterBus &CPInativeModule::getAssignedRegBus(int rsrcNum)
{	// Return the system provided version which could be shadowed.
	// rsrcNum is unique (mutually exclusive)
	const RegBusTable &regTbl(getRegBuses());
	for(unsigned int i(0); i < regTbl.size(); ++i)
		if (regTbl[i]->getBaseMask()[rsrcNum])
			return *regTbl[i];

	if (_busAccess->cpiBus(0).getBaseMask()[rsrcNum]) return _segBus0;
	for (int segId(1), len(_busAccess->size()); segId < len; ++segId)
		if (_segSwResources[segId][rsrcNum]) return *_regBuses[segId];
	return Core::RegisterBus::getNullBus();
}

void CPInativeModule::getThreadableRsrcTable(Core::InstrumentBase::ThreadableRsrcTable &tTbl)
{								// CPIn supports three threads.
	tTbl.push_back(_busAccess->cpiBus(0).getBaseMask());
	for (int segId(1), len(_busAccess->size()); segId < len; ++segId)
		if (_segSwResources[segId].any()) tTbl.push_back(_segSwResources[segId]);
}

Core::SPI_Bus &CPInativeModule::allocateSpiPort(int portId)
{
	Cosmos::BitMask avail;
	for(unsigned int i(0); i < _availSpi.size(); ++i) {
		CpiSpi *spi(_availSpi[i]);
		if ((spi) && (spi->getId() == portId)) {
			_availSpi[i] = 0;	// Allocate port, only 1 usage allowed per port.
			return *spi;
		}
		if (spi) avail += spi->getId();
	}
	std::ostringstream detail;
	detail<<"Port# "<<portId;
	if (avail.any()) detail<<", available ports:"<<avail;
	COSMOS_THROW(Cosmos::RuntimeError, 
				 (getInstrName()+":allocateSpiPort Port not available"), detail.str());
}

Core::Eeprom &CPInativeModule::allocateIdSection(Phoenix::CpiIdEep::SecType eId)
{
	Cosmos::BitMask avail;
	for(IdSecMap::iterator itr(_availIdSec.begin()), etr(_availIdSec.end()); itr != etr; ++itr)
		if (itr->second != 0) {
			if (itr->first != eId) avail += itr->first;
			else {
				Core::Eeprom *eep(itr->second);
				itr->second = 0;	// Allocate section, only 1 usage allowed.
				return *eep;
			}
		}
	std::ostringstream detail;
	detail<<"SecType# "<<eId;
	if (avail.any()) detail<<", available Sections:"<<avail;
	COSMOS_THROW(Cosmos::RuntimeError, 
				 (getInstrName()+":allocateIdSection Section not available"), detail.str());
}

bool CPInativeModule::validId(Core::HWContext &hwc)
{ 
	if (hwc.isSimMode()) return true;
	if (_state == NonExistent) return false; // Nonexistent cannot be brought back to life.
	if (!isAlive(hwc)) { // CPIn not responsive, 
		bool regOk(false);
		powerOnReset(hwc);
		hwc.usDelay().wait();
		regOk = isAlive(hwc);
		if (!regOk) {
			_state = NeedsFpga;	// Cannot talk to CPI, it needs to be reloaded.
			return false;
		}
	}
	_state = IsAlive; // CPI module is alive.
	// Reg access ok, check for Eeprom existence.
	return _brdIdEep.isAvailable(hwc);
}

void CPInativeModule::initBus(int segId, Cosmos::BitMask const &seg, Cosmos::BitMask const &bas)
{
	if (segId < 0 || segId >= _busAccess->size()) {
		std::ostringstream detail;
		detail << "SegId " << segId;
		COSMOS_THROW(Cosmos::RuntimeError, getInstrName() + ":initBus Invalid Id", detail.str());
	}

	CpiRegBus &cpiBus(_busAccess->cpiBus(segId));
	if (segId == 0 && bas.empty() && seg.empty()) {
		Cosmos::BitMask seg0; seg0 += getSlotId();
		cpiBus.setupBusInfo(seg0);
	}
	else
		cpiBus.setupBusInfo((bas.empty()) ? seg : bas);

	if (segId > 0) {
		_segSwResources[segId] = (seg.empty()) ? bas : seg;
		if (!_segSwResources[segId].fullyContains(cpiBus.getBaseMask())) {
			std::ostringstream detail;
			detail << "SegId " << segId
			       << ": SwRsrcs=" << _segSwResources[segId]
			       << ", HwMask=" << cpiBus.getBaseMask();
			COSMOS_THROW(Cosmos::RuntimeError, getInstrName() + ":initBus setup invalid", detail.str());
		}
	}
}

void CPInativeModule::mergeSegRegTbl(int segId, const XDB::RegisterTable &regs)
{
	int len(_busAccess->size());
	bool isValidSegId(segId > 0 && segId < len);
	if (isValidSegId && _busAccess->cpiBus(segId).isSegBusActive())
		_busAccess->cpiBus(segId).mergeRegTable(regs);
	else {
		std::ostringstream detail;
		detail<<"SegId"<<segId;
		if (segId == 0)
			detail << ", CPIn kernel space not definable.";
		else if (isValidSegId)
			detail << ", Remote bus not active";

		COSMOS_THROW(Cosmos::RuntimeError, 
					 (getInstrName()+":mergeSegRegTbl Invalid Id"), detail.str());
	}
}

const Cosmos::BitMask &CPInativeModule::getSegBusMask(int segId) const
{
	if (segId < 0 || segId >= _busAccess->size()) {
		std::ostringstream detail;
		detail<<"SegId "<<segId;
		COSMOS_THROW(Cosmos::RuntimeError,
					 (getInstrName()+":getSegBusMask Invalid Id"), detail.str());
	}
	return _busAccess->cpiBus(segId).getBaseMask();
}

void CPInativeModule::assignBusToModule(int segId, Core::InstrumentModule &mod)
{
	if (segId < 0 || segId >= _busAccess->size()) {
		std::ostringstream detail;
		detail<<"SegId "<<segId;
		COSMOS_THROW(Cosmos::RuntimeError,
					 (getInstrName()+":assignBusMod Invalid SegId"), detail.str());
	}
	CpiRegBus &bus(_busAccess->cpiBus(segId));
	mod.setRsrcList(bus.getBaseMask());	// Have module build a RsrcId for the Bus Rsrcs.
	bus.assignRsrcId(mod.getRsrcId()); // Assign this rsrcId to the bus.
}

void CPInativeModule::busInit()
{
	initBus(0, Cosmos::BitMask::emptyMask()); // seg0
	Cosmos::BitMask msk;
	msk += getBaseRsrc();
	for (int segId(1), len(_busAccess->size()); segId < len; ++segId)
		initBus(segId, msk); // Default setup for boot process;

	// fill in label
	Cosmos::BitMask slot;
	slot += getInstrInfo().getSlotId();
	Core::TesterBus::InstrumentTable::getInstrumentTable().setLabel("PHX", slot);
}

//-----------------------------------------------------------------------
void CPInativeModule::powerOnReset(Core::HWContext &hwc)
{
	// GLBL reset shuts down poller, not need for manual disable.
	//reg.write(CKR_RST, CKR_RST_LCL_RST); // Hard reset external board only.
	//disablePoller(hwc); // Assure Poller is disabled prior to reseting board.

	Core::Register &reg(hwc.getRegister());
	using namespace CPIN_ONLY::SEG0::CPIN; // Set to Segment0 access.
	reg.setRegisterBus(_segBus0);
	reg.read(CKR_RST); // Read before to assure reset is processed next. ** Cannot read after until delay is processed.
	reg.write(CKR_RST, CKR_RST_LCL_RST | CKR_RST_GLBL_RST); // Hard reset internal CPI / external board.
	Cosmos::MicroSecDelay::wait(50); // Wait 50us before any read/writes to CPI
	getPciFabric().reloadPwrOnState(hwc); // Refresh internal cpi data.
	hwc.usDelay() |= 100000;	// Wait 100ms for reset to settle out.
}

void CPInativeModule::issueLocalReset(Core::HWContext &hwc)
{
	Core::Register &reg(hwc.getRegister());

	// First disable polling while doing local reset.
	int const len(_busAccess->size());
	unsigned int preStat[6] = {0};
	for (int segId(1); segId < len; ++segId)
		if (_busAccess->cpiBus(segId).isSegBusActive()) {
			using namespace CPIN_ONLY::SEG1::CPIN; // Using SegN CPI registers.
			reg.setRegisterBus(*_regBuses[segId]);
			reg.write(SBUS_CTL, SBUS_CTL_ST_STP | SBUS_CTL_ST_STP_WE); // SPR163207, stall the status poller, don't disable it.
			preStat[segId] = reg.read(SBUS_STAT);
		}
	{
		using namespace CPIN_ONLY::SEG0::CPIN; // Set to Segment0 access.
		reg.setRegisterBus(_segBus0);
		reg.write(CKR_RST, CKR_RST_LCL_RST); // Hard reset external board only.
		Cosmos::MicroSecDelay::wait(50); // Wait 50us
	}
    unsigned int dmyBusStat(0), fpgaRev(0), offBusStat(0); // Debug helper visibility variables.
	for (int segId(1); segId < len; ++segId)
		if (_busAccess->cpiBus(segId).isSegBusActive()) {
			using namespace CPIN_ONLY::SEG1::CPIN; // Using SegN CPI registers.
			reg.setRegisterBus(*_regBuses[segId]);
			reg.write(SBUS_CTL, SBUS_CTL_RST); // Reset the segbus
			if (preStat[segId] & SBUS_STAT_SB_OFF)
				reg.write(SBUS_STAT, SBUS_STAT_SB_OFF); // Reset the the off status if it was set.

			dmyBusStat = reg.read(SBUS_STAT); // Dmy read for delay.
			if (preStat[segId] & SBUS_STAT_SB_OFF) { // Read external FPGA, verify bus / re-create Off status if dead.
				fpgaRev    = reg.read(FPGA_REV); 
				offBusStat = reg.read(SBUS_STAT); // dmy read for debug support 
			}
			reg.write(SBUS_CTL, SBUS_CTL_ST_STP_WE); // Unstall the status poller
		}
    return;
    // Dmy test to stop debig variables from issuing un-used variable warning.a
    if ((dmyBusStat == 0) || (fpgaRev == 0) || (offBusStat == 0)) {
    }
}

//-----------------------------------------------------------------------
void CPInativeModule::configInitialize(Core::HWContext &hwc, Core::InstrumentConfig::ConfigMode cmode)
{
	if (cmode >= Load)
		disablePoller(hwc);	// Assure poller is disabled prior to loading FPGA's

	InstrumentBusSM::configInitialize(hwc, cmode);
}

// Finalize the config (occurs 1 time object instance & after powerOnReset).
void CPInativeModule::configFinalize(Core::HWContext &hwc, Core::InstrumentConfig::ConfigMode cmode)
{
	if (_state == Configured) {

		Core::Register &reg(hwc.getRegister());
		{
			using namespace CPIN_ONLY::SEG0::CPIN; // Set to Segment0 access.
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
		for (int segId(1), len(_busAccess->size()); segId < len; ++segId) {
			// Switch to SegBusN to initialize error latches.
			using namespace CPIN_ONLY::SEG1::CPIN;
			reg.setRegisterBus(*_regBuses[segId]);
			unsigned int clrStat(SBUS_STAT_SB_TO  | 
								 SBUS_STAT_P0_TO);
			if (_busAccess->cpiBus(segId).isSegBusActive()) {
				clrStat |= SBUS_STAT_SB_OFF; // Only re-enable if bus is active.
				reg.write(SBUS_CTL, SBUS_CTL_RST);
				reg.read(SBUS_CTL);	// Do a simple delay.
				reg.read(FPGA_DIAG);// Do a flush read of the remote FPGA.
			}
			reg.write(SBUS_STAT, clrStat);
			reg.write(STP_CSR, (STP_CSR_RD_ERR  |
								STP_CSR_P0_ERR  |
								STP_CSR_SQ_ERR));
		}
		InstrumentBusSM::configFinalize(hwc, cmode);

		if (_state == IsAlive) { // Set the FPGA Design rev to allow for SW revision checking.
			using namespace CPIN_ONLY::SEG0; // Set to Segment0 access.
			Core::Register &reg(hwc.getRegister());
			reg.setRegisterBus(_segBus0);
			unsigned int designRev(reg.read(CPIN::FPGA_REV));
			unsigned int   pureRev(designRev & (CPIN::FPGA_REV_MAJOR | CPIN::FPGA_REV_MINOR));
			setFpgaDesignRev(_cpiFpga, designRev, pureRev);
			getSensorMgr().registerSensors(hwc, *this);
            _cpiFpga.updateOTPName(hwc); // Assure the CPI type name is valid to support bad-image recovery.
		}
	}
}

void CPInativeModule::disablePoller(Core::HWContext &hwc)
{
	Core::HwAccess s0Reg;
	s0Reg.setRegisterBus(_segBus0);
	Core::Register &reg(hwc.getRegister());
	for (int segId(0), len(_busAccess->size()); segId < len; ++segId) {
		reg.setRegisterBus(*_regBuses[segId]);
		_busAccess->cpiBus(segId).setupStatusPoller(false, reg, s0Reg, 0);
	}
}

void CPInativeModule::initializeMirror(Core::HWContext &hwc, const Cosmos::BitMask &segEnable)
{
	Core::HwAccess s0Reg;
	s0Reg.setRegisterBus(_segBus0);
	Core::Register &reg(hwc.getRegister());
	reg.setRegisterBus(_segBus0);
	bool enabled(_busAccess->cpiBus(0).setupStatusPoller(true, reg, s0Reg, 0));
	for (int segId(1), len(_busAccess->size()); segId < len; ++segId) {
		reg.setRegisterBus(*_regBuses[segId]);
		_busAccess->cpiBus(segId).setupStatusPoller(enabled, reg, s0Reg, segEnable[segId]);
	}
}

//-----------------------------------------------------------------------
// Initalize the CPIn (may occur multiple times after power-on).
void CPInativeModule::selfInit(Core::HWContext &hwc)
{
	selfReset(hwc);
	for (int segId(0), len(_busAccess->size()); segId < len; ++segId)
		_busAccess->cpiBus(segId).init(hwc);
}

// Reset from any condition.
void CPInativeModule::selfReset(Core::HWContext &hwc)
{
	getEventLink().defaultSetup(hwc);
	for (int segId(0), len(_busAccess->size()); segId < len; ++segId)
		_busAccess->cpiBus(segId).reset(hwc);
}

bool CPInativeModule::checkAndClearStatus(Core::TesterBus::ErrorStatus &estat, unsigned busMsk)
{
	// Handle CPIn related errors.  PCI is already handled by the THCTL-PciFabric module.
    // BusMask is for Unison instancing.
    //  Always look at seg0/PCI errors but do not clear if this process does not own full instrument.
    //  For the segments, only look at the segments owned by this instance.
	bool err(false), fullAccess(busMsk & 1); // Full instrument access allowed.
	int const len(_busAccess->size());
	union {
		unsigned int w[2];
		Cosmos::ulong64 q;
	} stat[len];

	Core::HWContext hwc;
	Core::Register &reg(hwc.getRegister());
	if (reg.isSimMode()) return err;
	{
		using namespace CPIN_ONLY::SEG0::CPIN; // Set to Segment0 access.
		reg.setRegisterBus(_segBus0);
		unsigned int ictl(reg.read(ITR_CTL));
		if ((ictl & ITR_CTL_MIR_EN) == 0) { 
			err = true; estat.insertError(getSlotId(), 0x40000010, "Mirroring disabled"); 
			stat[0].w[0] = reg.read(SEG0_STATL); // Mirroring disabled, read the status directly.
			stat[0].w[1] = reg.read(SEG0_STATU);
			for (int segId(1), offset(SEG_STATL_S1 - SEG0_STATL), bId(2); segId < len;
                 ++segId, bId*=2, offset+=(SEG_STATL_S2 - SEG_STATL_S1)) {
                if (busMsk & bId) {
                    stat[segId].w[0] = reg.read(SEG0_STATL + offset); // Read the segN status via Seg0 (will not block).
                    stat[segId].w[1] = reg.read(SEG0_STATU + offset);
                }
                else {
                    fullAccess = false;
                    stat[segId].q = 0;
                }
            }
        }
        else { // Mirroring enabled, simply read the mirrored data.
			for (int segId(0), bId(1); segId < len; ++segId, bId*=2) {
                if (busMsk & bId) 
                    stat[segId].q = _busAccess->cpiBus(segId).getMirroredStatus();
                else {
                    fullAccess = false;
                    stat[segId].q = 0;
                }
            }
        }

		unsigned int seg0EventCheckMask(SEG0_STATL_EVLNK_ERR  |
										SEG0_STATL_EVCHK_ERR  |
										SEG0_STATL_EVADN_STAT |
										SEG0_STATL_EVALC_STAT |
										SEG0_STATL_EVPLC_STAT);
		if (getEventLink().evsRsrcId().getMask().empty()) // Indepentent CPI usage (Eg. NightHawk instrument).
			seg0EventCheckMask =0; // Only check if eventlink is active (THCTL env).

		// Process Seg0 error status.
		if (((stat[0].w[0] ^ (SEG0_STATL_EVADN_STAT |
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
			((stat[0].w[1] ^ (SEG0_STATU_DSINI_DONE)) & (SEG0_STATU_DSINI_DONE |
													   SEG0_STATU_DSPLL_ERR  |
													   SEG0_STATU_DSQ1ST_ERR |
													   SEG0_STATU_DSQ2ST_ERR |
													   SEG0_STATU_DSQ1SD_ERR |
													   SEG0_STATU_DSQ2SD_ERR))) {
			std::ostringstream detail;
			detail<<"Seg0Err(0x"<<std::hex<<stat[0].q<<std::dec<<"):";
			if (stat[0].w[0] & SEG0_STATL_TOUT_STAT) {
				detail<<" Timeout";
				if (fullAccess)
                    reg.write(SEG0_STATL, SEG0_STATL_TOUT_STAT);
			}
			if (stat[0].w[0] & SEG0_STATL_INT_WCHDOG) {
				unsigned int sstat = reg.read(ITR_CTL);
				detail<<" Interupt Swarm detected, setup=0x"<<std::hex<<sstat<<std::dec;
				if (fullAccess)
                    reg.write(ITR_CTL, (ITR_CTL_CLR_ERR | ITR_CTL_CLR_ERR_WE));
			}
			if (stat[0].w[0] & (SEG0_STATL_IPIFC_ERR  |
							  SEG0_STATL_IPFRM_ERR  |
							  SEG0_STATL_IPLEN_ERR  |
							  SEG0_STATL_IPPSN_ERR  |
							  SEG0_STATL_IPTTY_ERR  |
							  SEG0_STATL_IPBEN_ERR)) {
				detail<<" IPP-PCIe(";
				if (stat[0].w[0] & SEG0_STATL_IPIFC_ERR) detail<<" Interface";
				if (stat[0].w[0] & SEG0_STATL_IPFRM_ERR) detail<<" Frame";
				if (stat[0].w[0] & SEG0_STATL_IPLEN_ERR) detail<<" Length";
				if (stat[0].w[0] & SEG0_STATL_IPPSN_ERR) detail<<" Poisoned";
				if (stat[0].w[0] & SEG0_STATL_IPTTY_ERR) detail<<" TransType";
				if (stat[0].w[0] & SEG0_STATL_IPBEN_ERR) detail<<" ByteEn";
				if (fullAccess)
                    reg.write(IPP_PKT_ERR, ((stat[0].w[0]/SEG0_STATL_IPIFC_ERR) & 0x3f));
				detail<<" )";
			}
			if (stat[0].w[0] & (SEG0_STATL_OPCMD_ERR  |
							  SEG0_STATL_OPARB_ERR  |
							  SEG0_STATL_OPLEN_ERR  |
							  SEG0_STATL_OPCRD_ERR)) {
				detail<<"OPP(";
				if (stat[0].w[0] & SEG0_STATL_OPCMD_ERR) detail<<" BadCmd";
				if (stat[0].w[0] & SEG0_STATL_OPARB_ERR) detail<<" Arb";
				if (stat[0].w[0] & SEG0_STATL_OPLEN_ERR) detail<<" Length";
				if (stat[0].w[0] & SEG0_STATL_OPCRD_ERR) detail<<" PCIe Credit";
				if (fullAccess)
                    reg.write(OPA_PKT_ERR, ((stat[0].w[0]/SEG0_STATL_OPCMD_ERR) & 0xf));
				detail<<" )";
			}
			if ((stat[0].w[0] ^ (SEG0_STATL_EVADN_STAT |
							   SEG0_STATL_EVALC_STAT |
							   SEG0_STATL_EVPLC_STAT)) & seg0EventCheckMask) {
				detail<<" EVT(";
				if (stat[0].w[0] & SEG0_STATL_EVLNK_ERR) detail<<" LnkErr";
				if (stat[0].w[0] & SEG0_STATL_EVCHK_ERR) detail<<" ChkErr";
				if (!(stat[0].w[0] & SEG0_STATL_EVADN_STAT)) detail<<" !Algn";
				if (!(stat[0].w[0] & SEG0_STATL_EVALC_STAT)) detail<<" !ALock";
				if (!(stat[0].w[0] & SEG0_STATL_EVPLC_STAT)) detail<<" !PLLlock";
				detail<<" )";
			}
			if ((stat[0].w[1] ^ (SEG0_STATU_DSINI_DONE)) & (SEG0_STATU_DSINI_DONE |
														  SEG0_STATU_DSPLL_ERR  |
														  SEG0_STATU_DSQ1ST_ERR |
														  SEG0_STATU_DSQ2ST_ERR |
														  SEG0_STATU_DSQ1SD_ERR |
														  SEG0_STATU_DSQ2SD_ERR)) {
				detail<<" DSQ(";
				if (stat[0].w[1] & SEG0_STATU_DSQ1ST_ERR)    detail<<" S1Tim";
				if (stat[0].w[1] & SEG0_STATU_DSQ1SD_ERR)    detail<<" S1Dly";
				if (stat[0].w[1] & SEG0_STATU_DSQ2ST_ERR)    detail<<" S2Tim";
				if (stat[0].w[1] & SEG0_STATU_DSQ2SD_ERR)    detail<<" S2Dly";
				if (stat[0].w[1] & SEG0_STATU_DSPLL_ERR)     detail<<" !PLLlock";
				if (!(stat[0].w[1] & SEG0_STATU_DSINI_DONE)) detail<<" !RamInit";
				detail<<" )";
				if (stat[0].w[1] & (SEG0_STATU_DSPLL_ERR  |
								  SEG0_STATU_DSQ1ST_ERR |
								  SEG0_STATU_DSQ2ST_ERR |
								  SEG0_STATU_DSQ1SD_ERR |
								  SEG0_STATU_DSQ2SD_ERR))
                    if (fullAccess)
                        reg.write(SQR_ERR, ((stat[0].w[1]/SEG0_STATU_DSQ1ST_ERR) & 0x1f));
				if (!(stat[0].w[1] & SEG0_STATU_DSINI_DONE))
                    if (fullAccess)
                        reg.write(CKR_RST, CKR_RST_SDR_RST);
			}
			err = true; estat.insertError(getSlotId(), 0x40000010, detail.str());
		}
	}

	using namespace CPIN_ONLY::SEG1::CPIN;
    for (int segId(1), bId(2); segId < len; ++segId, bId*=2) {
        if (busMsk & bId) {
            // Process SegN error status.
            unsigned int errStat(SEG_STATL_STP_ERR | SEG_STATL_DMA_ERR | SEG_STATL_SEG_ERR);
            if (_busAccess->cpiBus(segId).isSegBusActive())
                errStat |= SEG_STATL_SGB_OFF;
            errStat &= stat[segId].w[0];
            if (errStat) {
                std::ostringstream detail;
                detail<<"Seg"<<segId<<"Err(0x"<<std::hex<<stat[segId].q<<std::dec<<"):";
                reg.setRegisterBus(*_regBuses[segId]); // Switch to SegBusN to get detail / clear eror.
                if (errStat & (SEG_STATL_SEG_ERR | SEG_STATL_SGB_OFF)) {
                    unsigned int sstat = reg.read(SBUS_STAT);
                    detail<<" SBus=0x"<<std::hex<<sstat<<std::dec<<"(";
                    if (sstat & SBUS_STAT_P0_TO) detail<<" P0TO";
                    if (sstat & SBUS_STAT_RD_TO) detail<<" RDTO";
                    if ((errStat & SEG_STATL_SEG_ERR) &&
                        !(sstat & (SBUS_STAT_P0_TO | 
                                   SBUS_STAT_RD_TO))) detail<<" Seg-ERR";
                    if (sstat & SBUS_STAT_SB_TO) detail<<" SBTO";
                    if (_busAccess->cpiBus(segId).isSegBusActive()) {
                        if (sstat & SBUS_STAT_SB_OFF) detail<<" SBOFF";
                        else if (errStat & SEG_STATL_SGB_OFF) detail<<" SBus-OFF";
                    }
                    detail<<" )";
                    unsigned int clrStat(SBUS_STAT_SB_TO | SBUS_STAT_P0_TO | SBUS_STAT_RD_TO);
                    if (_busAccess->cpiBus(segId).isSegBusActive()) // Only re-enable if bus is active.
                        clrStat |= SBUS_STAT_SB_OFF;
                    reg.write(SBUS_STAT, clrStat);
                }

                if (stat[segId].w[0] & SEG_STATL_STP_ERR) {
                    unsigned int sstat = reg.read(STP_CSR);
                    detail<<" Poll=0x"<<std::hex<<sstat<<std::dec<<"(";
                    if (sstat & STP_CSR_RD_ERR) detail<<" RdErr";
                    if (sstat & STP_CSR_P0_ERR) detail<<" AcqErr";
                    if (sstat & STP_CSR_SQ_ERR) detail<<" SeqErr";
                    detail<<" )";
                    reg.write(STP_CSR, STP_CSR_RD_ERR | STP_CSR_P0_ERR | STP_CSR_SQ_ERR);
                }
                if (stat[segId].w[0] & SEG_STATL_DMA_ERR) {
                    // Simply report status, dma handler needs to clear errors.
                    unsigned int sstat = reg.read(DMA_CSR);
                    detail<<" DMA=0x"<<std::hex<<sstat<<std::dec;
                }
                err = true; estat.insertError(getSlotId(), 0x40000010, detail.str());
            }
        }
    }
	std::ostringstream stm;
    for (int segId(1), bId(2); segId < len; ++segId, bId*=2) {
        if (busMsk & bId) 
            if ((stat[segId].w[0] & SEG_STATL_STP_BUSY) == 0) {
                if (!stm.str().empty()) stm << "&";
                stm << segId;
            }
    }
    if (!stm.str().empty()) {
		err = true; estat.insertError(getSlotId(), 0x40000010, ("Seg"+stm.str()+" Poller disabled"));
	}
    std::string pstr("");
    Core::PciDevice::ErrorMask emask; // Only clear PCIe errors if we have fullAccess.
    if ((emask = getPciFabric().getCpiDevice().hasError(&pstr, fullAccess)) != 0) {
        std::ostringstream msg; msg<<"CPIn-PciErrs="<<pstr;
        err = true; estat.insertError(getSlotId(), emask, msg.str()); 
    }
	return err;
}

bool CPInativeModule::checkAndClearStatus(Core::TesterBus::ErrorStatus &estat)
{
    return checkAndClearStatus(estat, 0xffffffff);  // Scan all buss
}

//--------------------------------------------------------------------------------------
namespace {
	void addCpiRegs(Core::TestSupport::RegisterSet &rset, const Core::InstrumentTypeInfo &tInfo,
					Phoenix::CpiRegBus &bus, Core::TestSupport::RegRsrcIter itr) {
		using Core::TestSupport::RegisterObj;
		using namespace CPIN_ONLY::SEG1;
		rset.insert(RegisterObj(tInfo, "CPI_SegIf", 0xfffffff0, RegisterObj::DiagOnly, 
								bus.getRegisterTable().getReg(CPIN::SEG_DIAG),
								&bus.getRegisterTable().getReg(CPIN::DSQ_MEM_P), itr));
		rset.insert(RegisterObj(tInfo, "CPI_SegIf", 0x01ffffff, RegisterObj::BasicTest, 
								bus.getRegisterTable().getReg(CPIN::DSQ_MEM_P),
								&bus.getRegisterTable().getReg(CPIN::SEG_DIAG), itr));
		rset.insert(RegisterObj(tInfo, "CPI_SegIf", 0xffffffff, RegisterObj::BasicTest, 
								bus.getRegisterTable().getReg(CPIN::JTAG_RD0),
								&bus.getRegisterTable().getReg(CPIN::JTAG_RD1), itr));
		rset.insert(RegisterObj(tInfo, "CPI_SegIf", 0xffffffff, RegisterObj::BasicTest, 
								bus.getRegisterTable().getReg(CPIN::JTAG_RD1),
								&bus.getRegisterTable().getReg(CPIN::JTAG_RD0), itr));
	}

	void addRemRegs(Core::TestSupport::RegisterSet &rset, const Core::InstrumentTypeInfo &tInfo,
					Phoenix::CpiRegBus &bus, Core::TestSupport::RegRsrcIter itr) {
		using Core::TestSupport::RegisterObj;
		using namespace CPIN_ONLY::SEG1;
		rset.insert(RegisterObj(tInfo, "SEGBUS", 0xfffffff0, RegisterObj::DiagOnly,
								bus.getRegisterTable().getReg(CPIN::FPGA_DIAG), 0, itr));
	}
}

void CPInativeModule::addTestRegisters(Core::TestSupport::RegisterSet &rset) const
{
	{
		using Core::TestSupport::RegisterObj;
		using namespace CPIN_ONLY;

		// SegBus0 always exists and is resource based.
		Core::TestSupport::RegRsrcIter s0Itr(new TestSupport::SegBusRegRsrcIter(getInstrTypeInfo(), 0));
		rset.insert(RegisterObj(getInstrTypeInfo(), "CPI_Seg0", 0xfffffff0, RegisterObj::DiagOnly, 
								_segBus0.getRegisterTable().getReg(SEG0::CPIN::SEG_DIAG),
								&_segBus0.getRegisterTable().getReg(SEG0::CPIN::SQR_BIST_DPTH), s0Itr));
		rset.insert(RegisterObj(getInstrTypeInfo(), "CPI_Seg0", 0x03fffffc, RegisterObj::DiagOnly, 
								_segBus0.getRegisterTable().getReg(SEG0::CPIN::SQR_BIST_DPTH),
								&_segBus0.getRegisterTable().getReg(SEG0::CPIN::SEG_DIAG), s0Itr));
		rset.insert(RegisterObj(getInstrTypeInfo(), "CPI_Seg0", 0xffffffff, RegisterObj::BasicTest, 
								_segBus0.getRegisterTable().getReg(SEG0::CPIN::OPA_LOG_MSK3),
								&_segBus0.getRegisterTable().getReg(SEG0::CPIN::OPA_LOG_CMP3), s0Itr));
		rset.insert(RegisterObj(getInstrTypeInfo(), "CPI_Seg0", 0xffffffff, RegisterObj::BasicTest, 
								_segBus0.getRegisterTable().getReg(SEG0::CPIN::OPA_LOG_CMP3),
							 &_segBus0.getRegisterTable().getReg(SEG0::CPIN::OPA_LOG_MSK3), s0Itr));

		// add in the ErrorSync register using a Write SEG_STATL=1.  This works for all segment types.
		rset.insert(RegisterObj(getInstrTypeInfo(), "CPI_SegIf", 0x0000001, RegisterObj::WrErrSync, 
								_segBus1.getRegisterTable().getReg(SEG1::CPIN::SEG_STATL)));
	}

	enum { MaxSegs = 6 }; // max of 6 segments on CPI, segId = 0 not used
	int segIds[MaxSegs];
	for(int i(MaxSegs); --i >= 0; segIds[i] = -1);
	bool hasRsrcBasedRegs(false);
	bool hasInactiveSeg(false);
	bool hasActiveSeg(false);
	int segId(0);
	int const len(_busAccess->size());
	while (++segId < len) {
		CpiRegBus &cBus(_busAccess->cpiBus(segId));
		if (cBus.getBaseMask().empty()) { // If no rsrcs assigned, create bus based iterator.
			Core::TestSupport::RegRsrcIter ritr(new Core::TestSupport::BusInstrIter(getInstrTypeInfo(), cBus.getName(false)));
			addCpiRegs(rset, getInstrTypeInfo(), cBus, ritr);
			if (cBus.isSegBusActive()) addRemRegs(rset, getInstrTypeInfo(), cBus, ritr);
		}
		else {
			hasRsrcBasedRegs = true;
			segIds[segId] = segId;
			if (!cBus.isSegBusActive()) hasInactiveSeg = true;
			else hasActiveSeg = true;
		}
	}
	if (hasRsrcBasedRegs) {
		Core::TestSupport::RegRsrcIter ritr(new TestSupport::SegBusRegRsrcIter(getInstrTypeInfo(), segIds[0], segIds[1], 
										   segIds[2], segIds[3], segIds[4]));
		addCpiRegs(rset, getInstrTypeInfo(), _busAccess->cpiBus(1), ritr); // Use Seg1 registers, all the same.
		if (hasActiveSeg && hasInactiveSeg) {
			for(segId = 0; ++segId < len; ) if (!_busAccess->cpiBus(segId).isSegBusActive()) segIds[segId] = -1;
			// redefine iter for active Resource based SegBus's
			ritr = new TestSupport::SegBusRegRsrcIter(getInstrTypeInfo(), segIds[0], segIds[1], 
								  segIds[2], segIds[3], segIds[4]);
		}
		if (hasActiveSeg) 
			addRemRegs(rset, getInstrTypeInfo(), _busAccess->cpiBus(1), ritr); // Use Seg1 registers, all the same.
	}
}

namespace {
	void addCpiHydr(Core::TestSupport::HydrantSet &hset, const Core::InstrumentTypeInfo &tInfo,
					Phoenix::CpiRegBus &bus, Core::TestSupport::RegRsrcIter itr) {
		using namespace Core::TestSupport;
		using namespace CPIN_ONLY::SEG1;
		RegisterObj mfifoDat(tInfo, "CPI_SegIf", CPIN::DSQ_MFIFO_DAT,  // width of data register (mask)
							 RegisterObj::MemoryPort,
							 bus.getRegisterTable().getReg(CPIN::DSQ_MFIFO),  // addr of data reg
							 0, itr);
		RegisterObj mfifoPtr(tInfo, "CPI_SegIf", CPIN::DSQ_MFIFO_P_ADR,  // width of ptr reg; implies memory depth
							 RegisterObj::AddrPointer+RegisterObj::DoNotTest,
							 bus.getRegisterTable().getReg(CPIN::DSQ_MFIFO_P),  // addr of ptr reg
							 0, itr);
		HydControlReg mfifoHyd(new BasicMemAddrReg(mfifoPtr, CPIN::DSQ_MFIFO_P_ADR));
		hset.insert(TestHydrant("CPI_MFIFO", mfifoDat, mfifoHyd));

		RegisterObj lfsrDat(tInfo, "CPI_SegIf", CPIN::SEG_LFSR_SEED, RegisterObj::MemoryPort,
							bus.getRegisterTable().getReg(CPIN::SEG_LFSR), 0, itr);
		RegisterObj lfsrCsr(tInfo, "CPI_SegIf", 0, RegisterObj::AddrPointer+RegisterObj::DoNotTest,
							bus.getRegisterTable().getReg(CPIN::SBUS_STAT), 0, itr);
		HydControlReg lfsrHyd(new Phoenix::TestSupport::CpiLfsrHydCtrlReg(lfsrDat, lfsrCsr, CPIN::SBUS_STAT_LFSR_ERR));
		hset.insert(TestHydrant("CPI_LFSR", lfsrDat, lfsrHyd));
	}

	void addRemHydr(Core::TestSupport::HydrantSet &hset, const Core::InstrumentTypeInfo &tInfo,
					Phoenix::CpiRegBus &bus, Core::TestSupport::RegRsrcIter itr) {
		using namespace Core::TestSupport;
		using namespace CPIN_ONLY::SEG1;
		RegisterObj remlDat(tInfo, "SEGBUS", CPIN::SBUS_LFSR_SEED, RegisterObj::MemoryPort,
		                    bus.getRegisterTable().getReg(CPIN::SBUS_LFSR), 0, itr);
		RegisterObj remlCsr(tInfo, "SEGBUS", 0, RegisterObj::AddrPointer+RegisterObj::DoNotTest,
		                    bus.getRegisterTable().getReg(CPIN::RSRC_MSK_P), 0, itr);
		HydControlReg remlHyd(new Phoenix::TestSupport::CpiLfsrHydCtrlReg(remlDat, remlCsr, CPIN::RSRC_MSK_P_SBUS_LFSR_ERR));
		hset.insert(TestHydrant("SBUS_LFSR", remlDat, remlHyd));
	}
}

void CPInativeModule::addTestHydrants(Core::TestSupport::HydrantSet &hset) const
{
	enum { MaxSegs = 6 }; // max of 6 segments on CPI, segId = 0 not used
	int segIds[MaxSegs];
	for(int i(MaxSegs); --i >= 0; segIds[i] = -1);
	bool hasRsrcBasedRegs(false);
	bool hasInactiveSeg(false);
	bool hasActiveSeg(false);
	int segId(0);
	int const len(_busAccess->size());
	while (++segId < len) {
		CpiRegBus &cBus(_busAccess->cpiBus(segId));
		if (cBus.getBaseMask().empty()) { // If no rsrcs assigned, create bus based iterator.
			Core::TestSupport::RegRsrcIter ritr(new Core::TestSupport::BusInstrIter(getInstrTypeInfo(), cBus.getName(false)));
			addCpiHydr(hset, getInstrTypeInfo(), cBus, ritr);
			if (cBus.isSegBusActive()) addRemHydr(hset, getInstrTypeInfo(), cBus, ritr);
		}
		else {
			hasRsrcBasedRegs = true;
			segIds[segId] = segId;
			if (!cBus.isSegBusActive()) hasInactiveSeg = true;
			else hasActiveSeg = true;
		}
	}
	if (hasRsrcBasedRegs) {
		Core::TestSupport::RegRsrcIter ritr(new TestSupport::SegBusRegRsrcIter(getInstrTypeInfo(), segIds[0], segIds[1], 
										   segIds[2], segIds[3], segIds[4]));
		addCpiHydr(hset, getInstrTypeInfo(), _busAccess->cpiBus(1), ritr); // Use Seg1 registers, all the same.
		if (hasActiveSeg && hasInactiveSeg) {
			for(segId = 0; ++segId < len; ) if (!_busAccess->cpiBus(segId).isSegBusActive()) segIds[segId] = -1;
			// redefine iter for active Resource based SegBus's
			ritr = new TestSupport::SegBusRegRsrcIter(getInstrTypeInfo(), segIds[0], segIds[1], 
										   segIds[2], segIds[3], segIds[4]);
		}
		if (hasActiveSeg) 
			addRemHydr(hset, getInstrTypeInfo(), _busAccess->cpiBus(1), ritr); // Use Seg1 registers, all the same.
	}
}

void CPInativeModule::proValidateState(Core::HWContext &hwc, Core::InstrumentConfig::SystemState sstate)
{
}

void CPInativeModule::proStoreStateValues(Core::HWContext &hwc, Core::InstrumentConfig::SystemState sstate)
{
}

//-----------------------------------------------------------------------
