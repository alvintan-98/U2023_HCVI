/*************************************************************************\    
* (c) Copyright 2010-2012 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
#include "testerbus/capconnect/RegisterCap.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/resource/ResourceManager.h"
#include "cosmlib/string_util/EnvAccess.h"
#include "cap/worker/driver/CapDriverCapability.h"
#include "cap/worker/driver/CapFactoryCapability.h"
#include "DmdRegSimulator.h"
#include <iomanip>
#include <fcntl.h>

using namespace LTXC;
using Diamond::DmdRegisterBus;

namespace {
	bool _isChecked(false);
	enum {
		WDma_OverRide  = 0x04,
		RDma_OverRide  = 0x08,
		Known_OvrRides = 0x0c
	};
	unsigned int _overRideMode(0);
	int _dmaWrTune(20); // Default to 20 word write DMA tuning.
	int _dmaRdTune(4);  // Default to  4 word read  DMA tuning.

	Cosmos::TokenCodeSet ovrCodes;	// CodeSet for OverRideModes
	const Cosmos::TokenCode _ovWDma("WDMA",  WDma_OverRide,  ovrCodes, "Dma writes");
	const Cosmos::TokenCode _ovRDma("RDMA",  RDma_OverRide,  ovrCodes, "Dma reads");

	//------------------------------------------------------------------------------
	const Cosmos::Token _dmdRegCapPath ("DMD.RegBus");

	Cosmos::CapImpl::DriverDesc _dmdRegBusDescription("\
DMD::RegBus driver:  Provides debug access to the DmdRegisterBus in addition \
to the normal capabilities provided thru the TesterBus::RegisterBus interface.");

	Cosmos::CapImpl::CallbackToken tIsValid("IsValid",    "Validity test for DmdRegisterBus object.");
	Cosmos::CapImpl::CallbackToken tOvRide ("OverRide",   "RegisterBus disable control for", ovrCodes);
	Cosmos::CapImpl::CallbackToken tEnable ("Enable",     "RegisterBus enable control, clears OverRide");
	Cosmos::CapImpl::CallbackToken tDTuneWr("DmaTuneWr",  "RegisterBus tune point for writes.");
	Cosmos::CapImpl::CallbackToken tDTuneRd("DmaTuneRd",  "RegisterBus tune point for reads.");

	//-----------------------------------------------------------------------
	// DmdRegBus CAP driver
	class DmdRegCap : public Cosmos::CapDriver {
		~DmdRegCap() {} 

		// Dynamically access the current context bus so that we track with
		//  the given Register->RegisterBus cap area.
		DmdRegisterBus *getBus(Cosmos::CapContext &cxt) {
			Core::RegisterBus *rbus(Core::TesterBus::Cap::RegBusCap::Factory::find(cxt));
			if (rbus) return dynamic_cast<DmdRegisterBus*>(&rbus->wrappedBus());
			return 0;
		}

		DmdRegCap();

		void setOverRide(const Cosmos::Token&, const std::string &val, Cosmos::CapContext&, bool) {
			for(Cosmos::TokenParser parse(val.c_str(),","); !parse.atEnd(); parse.next())
				_overRideMode |= ovrCodes.find(parse, true)->code();
		}
		void getOverRide(const Cosmos::Token&, std::string &val, Cosmos::CapContext&) {
			val.clear();
			for(int bit(0x100); bit != 0; bit>>=1)
				if (bit & (Known_OvrRides & _overRideMode)) {
					if (!val.empty()) val += ",";
					val += ovrCodes.name(bit);
				}
		}
		void setEnabled(const Cosmos::Token&, const std::string &val, Cosmos::CapContext&, bool) {
			for(Cosmos::TokenParser parse(val.c_str(),","); !parse.atEnd(); parse.next())
				_overRideMode &= ~ovrCodes.find(parse, true)->code();
		}
		void getEnabled(const Cosmos::Token&, std::string &val, Cosmos::CapContext&) {
			val.clear();
			for(int bit(0x100); bit != 0; bit>>=1)
				if (bit & (Known_OvrRides & ~_overRideMode)) {
					if (!val.empty()) val += ",";
					val += ovrCodes.name(bit);
				}
		}

		void setDmaRdTune (const Cosmos::Token&, int val, Cosmos::CapContext&, bool) {
			_dmaRdTune = val;
		}
		void setDmaWrTune (const Cosmos::Token&, int val, Cosmos::CapContext&, bool) {
			_dmaWrTune = val;
		}
		void getDmaRdTune (const Cosmos::Token&, int &val, Cosmos::CapContext&) {
			val = _dmaRdTune;
		}
		void getDmaWrTune (const Cosmos::Token&, int &val, Cosmos::CapContext&) {
			val = _dmaWrTune;
		}

	public:
		//----------------------------------------------------
		// All access is thru registered cap interface which is
		//  managed by our Factory which is only object with access.
		class Factory : public Cosmos::CapFactory {
		public:
			~Factory() {}

			//-----------------------------------------------------------------------
			Factory(): CapFactory(_dmdRegCapPath.c_str()) {
				// Register our callbacks.
				add(new Cosmos::CapFactoryBCallback<Factory>(tIsValid, this,0,&Factory::isValid));
				add(new Cosmos::CapDriverSCallback<DmdRegCap,Factory>
					(tOvRide, this,&DmdRegCap::setOverRide,&DmdRegCap::getOverRide));
				add(new Cosmos::CapDriverSCallback<DmdRegCap,Factory>
					(tEnable, this,&DmdRegCap::setEnabled,&DmdRegCap::getEnabled));
				add(new Cosmos::CapDriverICallback<DmdRegCap,Factory>
					(tDTuneWr,this,&DmdRegCap::setDmaWrTune,&DmdRegCap::getDmaWrTune));
				add(new Cosmos::CapDriverICallback<DmdRegCap,Factory>
					(tDTuneRd,this,&DmdRegCap::setDmaRdTune,&DmdRegCap::getDmaRdTune));
			}

			void doInit(Cosmos::CapContext&) {}
			void doReset(Cosmos::CapContext&) {}
			const Cosmos::CapImpl::DriverDesc &getDescription() const { return _dmdRegBusDescription; }

			void isValid(const Cosmos::Token&, bool &val, Cosmos::CapContext &cxt) {
				Core::RegisterBus *rbus(Core::TesterBus::Cap::RegBusCap::Factory::find(cxt));
				if (!rbus) val = false;
				else 				// We are only valid if we are a real DmdRegisterBus object.
					val = (0 != dynamic_cast<DmdRegisterBus*>(&rbus->wrappedBus()));
			}

			Factory *factoryTokenHandler(Cosmos::CapContext &cxt, Cosmos::CapImpl::CallBack*) { 
				return this; 
			}
			DmdRegCap *driverTokenHandler(Cosmos::CapContext &cxt, Cosmos::CapImpl::CallBack*) {
				DmdRegCap *dvr(static_cast<DmdRegCap*>(cxt.getDriver(this)));
				if (!dvr) cxt.setDriver(this, dvr = new DmdRegCap());
				return dvr;
			}

		private: // Disallow any copies.
			Factory(const Factory&);
			Factory &operator=(const Factory&);
		};

	private: // Disallow copies of any kind.
		DmdRegCap(const DmdRegCap&);
		DmdRegCap &operator=(const DmdRegCap&);
	};

	DmdRegCap::Factory _dmdRegFac;

	DmdRegCap::DmdRegCap(): 
		CapDriver(_dmdRegFac) {
	}

	const std::string _myName("DmdBus");
}

//-------------------------------------------------------------------------
//-------------------------------------------------------------------------
DmdRegisterBus::DmdRegisterBus(Core::PciDevice &p, unsigned int tagRegAddr):
	_dmdPci(dynamic_cast<Diamond::DmdPciDevice*>(&p)), 
	_rsrcId(0), _plxBus(0), _memMap(0), _addrMask(0), _tagRegAddr(tagRegAddr), 
	_regTbl(&XDB::RegisterTable::nullTable())
{
	int msize(p.getBarSize(2));
	if (msize > 0) {
		_addrMask = (msize -1) & ~3; // Mask lower bits for a 32bit aligned address.
		if (!isSimMode()) 
			_memMap = p.getBar(2);
	}

	// Initialize the Diamond instrument register table to empty.
	if (!_isChecked) {
		_isChecked = true;

		int overRide(Cosmos::EnvAccess::getInt("DMD_REGBUS_OVERRIDE")); 
		if (overRide) {
			_overRideMode = overRide;
			std::cout<<"  DMD_REGBUS_OVERRIDE set to : 0x"
					 <<std::hex<<_overRideMode<<std::dec<<std::endl; 
		}
	}
}

DmdRegisterBus::~DmdRegisterBus()
{
}

bool DmdRegisterBus::dmaEnabled(bool rdMode) const
{
	if (rdMode) return (_overRideMode & _ovRDma.code()) == 0;
	return (_overRideMode & _ovWDma.code()) == 0;
}

void DmdRegisterBus::establishPlxBus(Core::RegisterBus &plx)
{
	if (_dmdPci) _plxBus = &plx;
}


std::string DmdRegisterBus::getName(bool fullPath) const 
{
	std::string instrName;
	if (fullPath) {
		if (!_dmdPci) instrName = "NullPci.";
		else {
			try {
				instrName = _dmdPci->getInstrInfo().getPathName()+".";
			}
			catch (...) {
				instrName = "NullInstr.";
			}
			Cosmos::BaseException::clearException();
		}
	}
	return instrName+_myName;
}

void DmdRegisterBus::assignRsrcId(const Core::ResourceId &newId)
{
	if ((_rsrcId != 0) && _rsrcId->getMask().any() && 
		!_rsrcId->getMask().fullyContains(newId.getMask())) {
		std::stringstream detail;
		detail<<"NewId="<<newId<<", currId="<<*_rsrcId;
		COSMOS_THROW(Cosmos::RuntimeError, 
					 (getName()+":DmdBus:assignRsrcId() Non-contained RsrcId detected"), detail.str());
	}
	_rsrcId = &newId;
}

const Core::ResourceId &DmdRegisterBus::getRsrcId() const
{
	if (_rsrcId != 0) return *_rsrcId;
	return Core::ResourceManager::Reference().getNullResourceGroup();
}

int DmdRegisterBus::getBaseRsrc() const 
{
	if (_rsrcId) return _rsrcId->getMask().first();
	if (_dmdPci) _dmdPci->getInstrInfo().getSlotId();
	return 0;
}

unsigned int DmdRegisterBus::mapToHw(unsigned int funcC, Core::RegisterBus::RegException&, Core::Register&, bool)
{
	return funcC & _addrMask;
}

void DmdRegisterBus::setResource(const Core::Resource&, Core::Register& reg)
{
	reg.setRsrcCode(0);
}

void DmdRegisterBus::write(unsigned int hwaddr, unsigned int value)
{
	if (_memMap) 
		*((volatile unsigned int *)(hwaddr + (unsigned char *)_memMap)) = value;
}

unsigned int DmdRegisterBus::read(unsigned int hwaddr)
{
	if (!_memMap) return 0;
	return *((volatile unsigned int *)(hwaddr + (unsigned char *)_memMap));
}

//------------------------------------------------------------------------------------------------
//------------------------------------------------------------------------------------------------
void DmdRegisterBus::dmaWrite(unsigned int hwaddr, const Cosmos::ConstArrayOfInt &arr)
{
	if (!_memMap || (arr.size() == 0)) return;

	if ((_plxBus != 0) && dmaEnabled(false) && (arr.size() >= _dmaWrTune)) {
		DmdPciDevice::DmaControl dmaCtrl(DmdPciDevice::DmaControl::DmaWr, arr.size()*sizeof(int), *_dmdPci, *_plxBus);
		if (dmaCtrl.dmaBuffSize()) { // Buffer available, use PLX dma.

			for(int curPos(0); curPos < arr.size(); ) {
				unsigned int dSize((arr.size() - curPos) * sizeof(int));
				if (dSize > dmaCtrl.dmaBuffSize()) dSize = dmaCtrl.dmaBuffSize();
				memcpy(dmaCtrl.dmaBuffAddr(), &arr[curPos], dSize);

				dmaCtrl.doMove(dSize, hwaddr);

				curPos += dSize/sizeof(int);
			}
			return; // Done with DMA.
		}
	}
	// Default to parents DMA, out-side of dmaLock.
	Core::RegisterBus::dmaWrite(hwaddr, arr);
}

void DmdRegisterBus::dmaRead(unsigned int hwaddr, Cosmos::ArrayOfInt &arr)
{
	if (!_memMap || (arr.size() == 0)) return;

	if ((_plxBus != 0) && dmaEnabled(true) && (arr.size() >= _dmaRdTune)) {
		DmdPciDevice::DmaControl dmaCtrl(DmdPciDevice::DmaControl::DmaRd, arr.size()*sizeof(int), *_dmdPci, *_plxBus);
		if (dmaCtrl.dmaBuffSize()) { // Buffer available, use PLX dma.

			for(int curPos(0); curPos < arr.size(); ) {
				unsigned int dSize((arr.size() - curPos)*sizeof(int));
				if (dSize > dmaCtrl.dmaBuffSize()) dSize = dmaCtrl.dmaBuffSize();

				dmaCtrl.doMove(dSize, hwaddr);
				
				memcpy(&arr[curPos], dmaCtrl.dmaBuffAddr(), dSize);
				curPos += dSize/sizeof(int);
			}
			return; // Done with DMA.
		}
	}
	// Default to parents DMA, out-side of dmaLock.
	Core::RegisterBus::dmaWrite(hwaddr, arr);
}

void DmdRegisterBus::memBlkWrite(unsigned int baseAddr, const Cosmos::ConstArrayOfInt &arr)
{
	if (!_memMap || (arr.size() == 0)) return;

	if ((_plxBus != 0) && dmaEnabled(false) && (arr.size() >= _dmaWrTune)) {
		DmdPciDevice::DmaControl dmaCtrl(DmdPciDevice::DmaControl::BlkWr, arr.size()*sizeof(int), *_dmdPci, *_plxBus);
		if (dmaCtrl.dmaBuffSize()) { // Buffer available, use PLX dma.
			
			for(int curPos(0); curPos < arr.size(); ) {
				unsigned int dSize((arr.size() - curPos)*sizeof(int));
				if (dSize > dmaCtrl.dmaBuffSize()) dSize = dmaCtrl.dmaBuffSize();
				memcpy(dmaCtrl.dmaBuffAddr(), &arr[curPos], dSize);

				dmaCtrl.doMove(dSize, (baseAddr + curPos*sizeof(int)));

				curPos += dSize/sizeof(int);
			}
			return; // Done with DMA.
		}
	}
	// Default to parents DMA, out-side of dmaLock.
	Core::RegisterBus::memBlkWrite(baseAddr, arr);
}

void DmdRegisterBus::memBlkRead(unsigned int baseAddr, Cosmos::ArrayOfInt &arr)
{
	if (!_memMap || (arr.size() == 0)) return;

	if ((_plxBus != 0) && dmaEnabled(true) && (arr.size() >= _dmaRdTune)) {
		DmdPciDevice::DmaControl dmaCtrl(DmdPciDevice::DmaControl::BlkRd, arr.size()*sizeof(int), *_dmdPci, *_plxBus);
		if (dmaCtrl.dmaBuffSize()) { // Buffer available, use PLX dma.
			
			for(int curPos(0); curPos < arr.size(); ) {
				unsigned int dSize((arr.size() - curPos)*sizeof(int));
				if (dSize > dmaCtrl.dmaBuffSize()) dSize = dmaCtrl.dmaBuffSize();

				dmaCtrl.doMove(dSize, (baseAddr + curPos*sizeof(int)));

				memcpy(&arr[curPos], dmaCtrl.dmaBuffAddr(), dSize);
				curPos += dSize/sizeof(int);
			}
			return; // Done with DMA.
		}
	}
	// Default to parents DMA, out-side of dmaLock.
	Core::RegisterBus::memBlkWrite(baseAddr, arr);
}

//------------------------------------------------------------------------------------------------
//------------------------------------------------------------------------------------------------
Core::HwStatus::TagPtr DmdRegisterBus::getTag(unsigned int udly) 
{
	// Do a dummy read of location 0(slot0/vendorId) on the .
	read(_tagRegAddr);
	// This assures the data path is flushed up to the current data.
	return new Core::BasicDelayTag(udly);
}


// Return a pointer to the XDB register table.
const XDB::RegisterTable &DmdRegisterBus::getRegisterTable()
{
    return *_regTbl;
}

// Update (replace) the XDB register table for this DMD bus segment.
void DmdRegisterBus::updateRegTable(const XDB::RegisterTable &tbl)
{
    _regTbl = &tbl;
}

// Convert register address to string name.
std::string DmdRegisterBus::determineRegisterName(unsigned int hwaddr)
{
    std::string path;
    unsigned int funcCode(hwaddr &  FuncMask);
    const XDB::RegisterInfo *reg(getRegisterTable().findReg(funcCode, &path));
    if (reg)
        path+=reg->getName();
    else
        path+=Core::RegisterBus::determineRegisterName(funcCode);

    // Diamond instruments do not have resource codes, so there's nothing to
    // do here.  For native Phoenix registers, we would append additional
    // info to the path string.

    return path;
}

//---------------------------------------------------------------------------
// Reg starter determines is sim or real object to create.
DmdRegisterBus::RegStarter::RegStarter(Core::PciDevice &p, DmdSimRegMapper &m, unsigned int tagRegAddr):
	_baseBus(Core::TesterBusIf().isSimMode() 
			 ? static_cast<DmdRegisterBus*>(new DmdRegSimulator(p,m))
			 : static_cast<DmdRegisterBus*>(new DmdRegisterBus(p, tagRegAddr))),
	_dmdBus(_baseBus->registerToBusManager())
{
}

DmdRegisterBus::RegStarter::~RegStarter()
{
	delete _baseBus;
}

//---------------------------------------------------------------------------
//---------------------------------------------------------------------------
