/*************************************************************************\
* (c) Copyright 2010-2013 Ltx-Credence Inc, unpublished work.
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of Ltx-Credence.  All use, disclosure, and/or
*   reproduction is prohibited unless authorized in writing by an officer
*   of Ltx-Credence.  All Rights Reserved.
\*************************************************************************/
#include "LoadBoardHandler.h" // Assure can compile standalone.
#include "core/instrument_generic/generic/IdEeprom.h"
#include "core/instrument_generic/capconnect/EepromCap.h"
#include "core/instrument_generic/capconnect/HistoryCap.h"
#include "core/instrument_generic/capconnect/I2cCap.h"
#include "core/instrument_generic/capconnect/IdEepromCap.h"
#include "core/testerbus/resource/InstrItemRsrcIter.h"
#include "core/instrument_generic/capconnect/InstrGenericCap.h"
#include "core/testerbus/capconnect/RegisterCap.h"
#include "core/instrument_generic/capconnect/SpiCap.h"
#include "core/testerbus/capconnect/TesterBusCap.h"
#include "config/infrastructures/InfrastrucSupport/configuration/PluginFinder.h"
#include "core/testerbus/manager/TesterBusIf.h"
#include "cosmos/cosmlib/string_util/OStreamFlags.h"
#include "cosmos/cosmlib/silo/Silo.h"
#include "cosmos/cap/worker/driver/CapDriverCapability.h"
#include "cosmos/cap/worker/server/CapWorker.h"
#include "StackupAdapter.h"

using namespace LTXC;
using CommonSys::LoadBoardHandler;
using CommonSys::LoadBoard;
using CommonSys::LoadBoardFactoryItf;
using CommonSys::StackupAdapter;

namespace {
	const Core::InstrumentId _handlerId("LTXC","LoadBoardHandler","01.AA");
	static const Core::InstrumentId _noSelectionId("LoadBoard", "NoSelection", "");
	const std::string _lbrdRsrcName("LoadBoard");

	static int debug_enable(0);
	
	//------------------------------------------------------------------------------
	const Cosmos::Token _adapterBrdCapPath ("AdapterBoard");

	Cosmos::TokenCodeSet dsCodes;	// CodeSet for DutSiteOVR control
	const Cosmos::TokenCode _dsDflt("Default", LoadBoard::HwInterface::DutSiteDefault,  dsCodes);
	const Cosmos::TokenCode _dsFrc1("Force1",  LoadBoard::HwInterface::DutSiteForceON,  dsCodes);
	const Cosmos::TokenCode _dsFrc0("Force0",  LoadBoard::HwInterface::DutSiteForceOFF, dsCodes);

	Cosmos::CapImpl::DriverDesc _adapterBrdDescription("\
AdapterBoard driver:  Provides access to the generic AdapterBoard area.");

	Cosmos::CapImpl::CallbackToken tSelect("Select",    "Select stackup level[0-7], 0=Top/Dut/Default.");
	Cosmos::CapImpl::CallbackToken tRedtct("Redetect",  "Redetect the current loadboard");
	Cosmos::CapImpl::CallbackToken tIsPres("IsPresent", "Loadboard/Level HW presence detection");
	Cosmos::CapImpl::CallbackToken tDSite ("DutSiteEnable", "System DUT connect state & override control: ", dsCodes);

	Cosmos::CapImpl::CallbackToken tProvdr("Provider",  "Get provider InstrumentInfo object");
	Cosmos::CapImpl::CallbackToken tParent("Parent",    "Get handler parent InstrumentInfo object");
	Cosmos::CapImpl::CallbackToken tInstr ("Instrument","Get loadboard Instrument object");
	Cosmos::CapImpl::CallbackToken tInstId("InstrId",   "Get InstrumentId for stackup level");
	Cosmos::CapImpl::CallbackToken tUsrDat("UserData",  "Get UserData eeprom for stackup level");
	Cosmos::CapImpl::CallbackToken tIHist ("History",   "Get History object for stackup level");
	Cosmos::CapImpl::CallbackToken tCalStr("CalStorage","Get CalStorage eeprom for stackup level");
	Cosmos::CapImpl::CallbackToken tSimId ("SimulationId","Set simulation LoadboardId, using InstrGeneric.IdUpdater format");

	Cosmos::CapImpl::CallbackToken tRegBus("RegBus",    "Get Loadboard parallel RegisterBus");
	Cosmos::CapImpl::CallbackToken tSpiBus("SpiBus",    "Get Loadboard SpiBus");
	Cosmos::CapImpl::CallbackToken tI2cBus("I2cBus",    "Get Loadboard user-I2cBus");

	//-----------------------------------------------------------------------
	// AdpBrdBus CAP driver
	class AdpBrdCap : public Cosmos::CapDriver {
		LoadBoard *_lbrd;
		StackupAdapter *_stackup;
		int _level;
		~AdpBrdCap() {} 

		AdpBrdCap();

		void setLevel(const Cosmos::Token&, int val, Cosmos::CapContext &cxt, bool) {
			if (!_lbrd) return;
			_stackup = 0;
			_level = val;
			if (_level <= 0) _level = 0;
			else if (val < 10) {
				const Core::Instrument::InstrModList &mlist(_lbrd->getModules());
				Core::InstrumentModule *mod(0);
				char idChar('0' + val);
				for(unsigned int i(0); i < mlist.size() && !mod; ++i) {
					const std::string &mName(mlist[i]->getName());
					if (!mName.empty() && (mName[mName.size()-1] == idChar))
						mod = mlist[i]; // Match names ending in 1-7
				}
				if (mod)
					_stackup = dynamic_cast<StackupAdapter*>(mod);
			}
		}
		void getLevel(const Cosmos::Token&, int &val, Cosmos::CapContext &cxt) {
			val = _level;
		}

		void reDetect(const Cosmos::Token&, bool &val, Cosmos::CapContext &cxt) {
			Core::Resource hndlRsrc(_handlerId.partName()); // Get handler rsrcMask.
			Core::Resource lbrdRsrc(_lbrdRsrcName); // Get existing loadboard rsrcMask.
			Core::HWContext &hwc(Core::TesterBusCap::getHWC(cxt));
			Core::Resource tmpRsrc(hwc.getResource());
			tmpRsrc &= hndlRsrc; // Mask to any handler.
			if (tmpRsrc.hasIntersect(lbrdRsrc))
				tmpRsrc &= lbrdRsrc; // Mask to the selected loadboard.
			hwc.forceResource(tmpRsrc.getFirstResourceItem()); // Force resource into the passed-in CapContext.

			LoadBoard *newLbrd(0);
			if (!tmpRsrc.any()) _lbrd = 0;
			else {
				Core::Instrument *instr(&tmpRsrc.getFirstResourceItem().getInstrument());
				if (instr) 
					newLbrd = dynamic_cast<LoadBoard*>(instr);
				else
					_lbrd = 0;
			}
			if (!newLbrd) val = false;
			else {
				Core::Instrument &handler(newLbrd->getHwInterface().getHandler());
				handler.initialize(hwc); // Redetect the loadboard.
				Core::Instrument *instr(&handler.getInstrument()); // Access the loadboard.
				newLbrd = dynamic_cast<LoadBoard*>(instr);
				val = newLbrd != _lbrd;
				_lbrd = newLbrd;
			}
		}

		void isPresent(const Cosmos::Token&, bool &val, Cosmos::CapContext &cxt) {
			if      (_lbrd  == 0) val = false;
			else if (_level != 0) val = _stackup != 0;
			else {
				// _level 0 is the loadboard itself
				val = _lbrd->getId().getFullName() != LoadBoard::notPresentLbrd().getFullName();
			}
		}

		void dsiteOn(const Cosmos::Token&, bool &val, Cosmos::CapContext &cxt) {
			if (_lbrd == 0) val = false;
			else {
				Core::HWContext &hwc(Core::TesterBusCap::getHWC(cxt));
				val = _lbrd->getHwInterface().isDutSiteEnableOn(hwc);
			}
		}
		void dsiteCtl(const Cosmos::Token&, std::string &val, Cosmos::CapContext &cxt) {
            const Cosmos::TokenCode *tcode(&_dsDflt);
			if (_lbrd != 0) {
				Core::HWContext &hwc(Core::TesterBusCap::getHWC(cxt));
                tcode = dsCodes.find(_lbrd->getHwInterface().setDutSiteEnable(hwc, LoadBoard::HwInterface::DutSiteQuery));
                if (!tcode) tcode = &_dsDflt;
            }
            val = tcode->name();
		}
		void dsiteFrc(const Cosmos::Token&, const std::string &val, Cosmos::CapContext &cxt, bool) {
            int tcode(dsCodes.find(val.c_str(), true)->code());
			if (_lbrd == 0) return;
            Core::HWContext &hwc(Core::TesterBusCap::getHWC(cxt));
            _lbrd->getHwInterface().setDutSiteEnable(hwc, LoadBoard::HwInterface::DutSiteForce(tcode));
		}

		const Cosmos::CapRoute::Node *getProvider(const Cosmos::Token&, Cosmos::CapContext &val, Cosmos::CapContext &cxt) {
			if (_lbrd != 0) {
				const Core::InstrumentInfo &iInfo(_lbrd->getHwInterface().getProvider());
				Core::TesterBusCap::getHWC(val, iInfo.getRsrcId()); // Stuff a HWContext into the CapContext
				return Core::TesterBus::Cap::InstrInfoCap::Factory::stuff(val, iInfo);
			}
			COSMOS_USER_THROW(Cosmos::RuntimeError, 
							  (cxt.getAreaName()+" LoadBoard object not available"), 
							  "Unable to determine HwInterface provider Instrument.");
		}
		const Cosmos::CapRoute::Node *getParent(const Cosmos::Token&, Cosmos::CapContext &val, Cosmos::CapContext &cxt) {
			if (_lbrd != 0) {
				const Core::InstrumentInfo &iInfo(_lbrd->getHwInterface().getParent());
				Core::TesterBusCap::getHWC(val, iInfo.getRsrcId()); // Stuff a HWContext into the CapContext
				return Core::TesterBus::Cap::InstrInfoCap::Factory::stuff(val, iInfo);
			}
			COSMOS_USER_THROW(Cosmos::RuntimeError, 
							  (cxt.getAreaName()+" LoadBoard object not available"), 
							  "Unable to determine HwInterface parent Instrument.");
		}
		const Cosmos::CapRoute::Node *getHandler(const Cosmos::Token&, Cosmos::CapContext &val, Cosmos::CapContext &cxt) {
			if (_lbrd != 0) {
				Core::Instrument &instr(_lbrd->getHwInterface().getHandler());
				Core::TesterBusCap::getHWC(val, instr.getRsrcId()); // Stuff a HWContext into the CapContext
				return Core::InstrGeneric::Cap::InstrGenericCap::Factory::stuff(val, instr);
			}
			COSMOS_USER_THROW(Cosmos::RuntimeError, 
							  (cxt.getAreaName()+" LoadBoard object not available"), 
							  "Unable to determine loadboard instrument.");
		}

		const Cosmos::CapRoute::Node *getId(const Cosmos::Token&, Cosmos::CapContext &val, Cosmos::CapContext&) {
			if (_lbrd != 0) {
				Core::TesterBusCap::getHWC(val, _lbrd->getRsrcId()); // Stuff a HWContext into the CapContext
				if (_level == 0)
					return Core::TesterBus::Cap::InstrIdCap::Factory::stuff(val, _lbrd->getId());
				if (_stackup != 0)
					return Core::TesterBus::Cap::InstrIdCap::Factory::stuff(val, _stackup->getId());
			}
			return Core::TesterBus::Cap::InstrIdCap::Factory::stuff(val, _noSelectionId);
		}
		const Cosmos::CapRoute::Node *getUserData(const Cosmos::Token&, Cosmos::CapContext &val, Cosmos::CapContext&) {
			if (_lbrd != 0) {
				Core::TesterBusCap::getHWC(val, _lbrd->getRsrcId()); // Stuff a HWContext into the CapContext
				if (_level == 0)
					return Core::InstrGeneric::Cap::EepromCap::Factory::stuff(val, _lbrd->getUserData());
				if (_stackup != 0)
					return Core::InstrGeneric::Cap::EepromCap::Factory::stuff(val, _stackup->getUserData());
			}
			return Core::InstrGeneric::Cap::EepromCap::Factory::stuff(val, Core::Eeprom::getNullEeprom());
		}
		const Cosmos::CapRoute::Node *getHistory(const Cosmos::Token&, Cosmos::CapContext &val, Cosmos::CapContext&) {
			if (_lbrd != 0) {
				Core::TesterBusCap::getHWC(val, _lbrd->getRsrcId()); // Stuff a HWContext into the CapContext
				if (_level == 0)
					return Core::InstrGeneric::Cap::InstrHistoryCap::Factory::stuff(val, _lbrd->getInstrHistory());
				if (_stackup != 0)
					return Core::InstrGeneric::Cap::InstrHistoryCap::Factory::stuff(val, _stackup->getHistory());
			}
			return Core::InstrGeneric::Cap::InstrHistoryCap::Factory::stuff(val, Core::InstrumentHistory::getNullHistory());
		}
		const Cosmos::CapRoute::Node *getCalStore(const Cosmos::Token&, Cosmos::CapContext &val, Cosmos::CapContext&) {
			if (_lbrd != 0) {
				Core::TesterBusCap::getHWC(val, _lbrd->getRsrcId()); // Stuff a HWContext into the CapContext
				if (_level == 0)
					return Core::InstrGeneric::Cap::EepromCap::Factory::stuff(val, _lbrd->getCalStorage());
				if (_stackup != 0)
					return Core::InstrGeneric::Cap::EepromCap::Factory::stuff(val, _stackup->getCalStorage());
			}
			return Core::InstrGeneric::Cap::EepromCap::Factory::stuff(val, Core::Eeprom::getNullEeprom());
		}

		const Cosmos::CapRoute::Node *getReg(const Cosmos::Token&, Cosmos::CapContext &val, Cosmos::CapContext&) {
			if (!_lbrd)
				return Core::TesterBus::Cap::RegBusCap::Factory::stuff(val, Core::RegisterBus::getNullBus());

			Core::TesterBusCap::getHWC(val, _lbrd->getRsrcId()); // Stuff a HWContext into the CapContext (ifNeeded).
			return Core::TesterBus::Cap::RegBusCap::Factory::stuff(val, _lbrd->getHwInterface().regBus());
		}
		const Cosmos::CapRoute::Node *getI2c(const Cosmos::Token&, Cosmos::CapContext &val, Cosmos::CapContext&) {
			if (!_lbrd)
				return Core::InstrGeneric::Cap::I2cBusCap::Factory::stuff(val, Core::I2C_Bus::getNullBus());

			Core::TesterBusCap::getHWC(val, _lbrd->getRsrcId()); // Stuff a HWContext into the CapContext (ifNeeded).
			return Core::InstrGeneric::Cap::I2cBusCap::Factory::stuff(val, _lbrd->getHwInterface().i2cBus());
		}
		const Cosmos::CapRoute::Node *getSpi(const Cosmos::Token&, Cosmos::CapContext &val, Cosmos::CapContext&) {
			if (!_lbrd)
				return Core::InstrGeneric::Cap::SpiBusCap::Factory::stuff(val, Core::SPI_Bus::getNullBus());

			Core::TesterBusCap::getHWC(val, _lbrd->getRsrcId()); // Stuff a HWContext into the CapContext
			return Core::InstrGeneric::Cap::SpiBusCap::Factory::stuff(val, _lbrd->getHwInterface().spiBus());
		}

		//--------------------------------------------------------------------------------
		class LbrdSimIdEep : public Core::IdEeprom {
			Core::InstrumentId _simId; // The simulation Id to fill in.
		public:
			LbrdSimIdEep(): 
				IdEeprom(new Core::EepromSection(Core::Eeprom::getNullEeprom())), _simId("","","") {
				registerId(_simId); }
			~LbrdSimIdEep() { }
			bool updateInstrId(Core::HWContext&) { return true; }
			void updateEepromInfo(Core::HWContext&, const Core::InstrumentId &rhs) { _simId = rhs; }
			const Core::InstrumentId &getId() const { return _simId; }
		private: //! Disallow copies of any kind.
			LbrdSimIdEep(const LbrdSimIdEep&);
			LbrdSimIdEep &operator=(const LbrdSimIdEep&);
		};

		void setSimId(const Cosmos::Token&, const Cosmos::ConstArrayOfString &arr, 
					  int,int, Cosmos::CapContext &cxt, bool) {
			if (_lbrd == 0) 
				COSMOS_USER_THROW(Cosmos::RuntimeError, 
								  (cxt.getAreaName()+" LoadBoard object not available"), 
								  "Unable to determine loadboard instrument.");

			LbrdSimIdEep idEep; // Get SimIdEep updater and program it.
			Core::InstrGeneric::Cap::IdUpdaterCap::Factory::stuff(cxt, idEep);
			cxt.getParentWorker().setSarray("CAP.InstrGeneric.IdUpdater.Info",0,arr);
			cxt.getParentWorker().setI("CAP.InstrGeneric.IdUpdater.Slot",-1); // Assure IdEep is de-referenced.

			int simSlot(_lbrd->getSlotId());
			Core::InstrumentIDMap simIDs;
			simIDs[simSlot-1] = idEep.getId(); // Put in all slots we could be looking at.
			simIDs[simSlot+0] = idEep.getId();
			simIDs[simSlot+1] = idEep.getId();
			_lbrd->getHwInterface().getHandler().instantiateDependencies(Core::InstrumentConfig::Update, simIDs);
		}

		//--------------------------------------------------------------------------------
	public:
		//----------------------------------------------------
		// All access is thru registered cap interface which is
		//  managed by our Factory which is only object with access.
		class Factory : public Cosmos::CapFactory {
		public:
			~Factory() {}

			//-----------------------------------------------------------------------
			Factory(): CapFactory(_adapterBrdCapPath.c_str()) {
				// Register our callbacks.
				add(new Cosmos::CapDriverICallback<AdpBrdCap,Factory>(tSelect,this,&AdpBrdCap::setLevel,&AdpBrdCap::getLevel));
				add(new Cosmos::CapDriverBCallback<AdpBrdCap,Factory>(tRedtct,this,0,&AdpBrdCap::reDetect));
				add(new Cosmos::CapDriverBCallback<AdpBrdCap,Factory>(tIsPres,this,0,&AdpBrdCap::isPresent));

				add(new Cosmos::CapDriverAreaCallback<AdpBrdCap,Factory>(tProvdr,this,0,&AdpBrdCap::getProvider));
				add(new Cosmos::CapDriverAreaCallback<AdpBrdCap,Factory>(tParent,this,0,&AdpBrdCap::getParent));
				add(new Cosmos::CapDriverAreaCallback<AdpBrdCap,Factory>(tInstr ,this,0,&AdpBrdCap::getHandler));
				add(new Cosmos::CapDriverAreaCallback<AdpBrdCap,Factory>(tInstId,this,0,&AdpBrdCap::getId));

				add(new Cosmos::CapDriverAreaCallback<AdpBrdCap,Factory>(tUsrDat,this,0,&AdpBrdCap::getUserData));
				add(new Cosmos::CapDriverAreaCallback<AdpBrdCap,Factory>(tIHist ,this,0,&AdpBrdCap::getHistory));
				add(new Cosmos::CapDriverAreaCallback<AdpBrdCap,Factory>(tCalStr,this,0,&AdpBrdCap::getCalStore));

				add(new Cosmos::CapDriverAreaCallback<AdpBrdCap,Factory>(tRegBus,this,0,&AdpBrdCap::getReg));
				add(new Cosmos::CapDriverAreaCallback<AdpBrdCap,Factory>(tI2cBus,this,0,&AdpBrdCap::getI2c));
				add(new Cosmos::CapDriverAreaCallback<AdpBrdCap,Factory>(tSpiBus,this,0,&AdpBrdCap::getSpi));

				Cosmos::CapDriverAnyCallback<AdpBrdCap,Factory> *dsCb;
				add(dsCb = new Cosmos::CapDriverAnyCallback<AdpBrdCap,Factory>(tDSite, this));
				dsCb->addB(0,&AdpBrdCap::dsiteOn);
				dsCb->addS(&AdpBrdCap::dsiteFrc,&AdpBrdCap::dsiteCtl);

				add(new Cosmos::CapDriverSCallback<AdpBrdCap,Factory>(tSimId,this,0,0,&AdpBrdCap::setSimId));
			}

			void doInit(Cosmos::CapContext&) {}
			void doReset(Cosmos::CapContext&) {}
			const Cosmos::CapImpl::DriverDesc &getDescription() const { return _adapterBrdDescription; }

			AdpBrdCap *driverTokenHandler(Cosmos::CapContext &cxt, Cosmos::CapImpl::CallBack*) {
				AdpBrdCap *dvr(static_cast<AdpBrdCap*>(cxt.getDriver(this)));
				if (!dvr) {
					cxt.setDriver(this, dvr = new AdpBrdCap());

					Core::HWContext &hwc(Core::TesterBusCap::getHWC(cxt));
					if (hwc.getResource().empty()) { // If empty context rsrc
						Core::Resource lbrdRsrc(_lbrdRsrcName); // Get loadboard / handler rsrc.
						if (lbrdRsrc.empty())
							lbrdRsrc.updateId(_handlerId.partName().c_str());
						if (!lbrdRsrc.empty())
							hwc.forceResource(lbrdRsrc.getFirstResourceItem()); // Select first item. Force resource into the passed-in CapContext.
					}
					bool tmpB;
					dvr->reDetect(tRedtct,tmpB,cxt);
				}
				return dvr;
			}

		private: // Disallow any copies.
			Factory(const Factory&);
			Factory &operator=(const Factory&);
		};

	private: // Disallow copies of any kind.
		AdpBrdCap(const AdpBrdCap&);
		AdpBrdCap &operator=(const AdpBrdCap&);
	};

	AdpBrdCap::Factory _adpBrdFac;

	AdpBrdCap::AdpBrdCap(): 
		CapDriver(_adpBrdFac), _lbrd(0), _stackup(0), _level(0) {
	}
	//----------------------------------------------------------------------------
}

//-----------------------------------------------------------------------------
LoadBoardHandler::LoadBoardHandler(LoadBoard::HwInterface &hwIf):
    LoadBoard(_handlerId, hwIf),
	_sysConfiged(0), _userLbrd(0), _simLBInstrId(0),
    _lbrdId(LoadBoard::notPresentLbrd()) // Startup/PowerUp default is not present.
{
}

LoadBoardHandler::~LoadBoardHandler() 
{
    if (_userLbrd)     delete _userLbrd;
    if (_simLBInstrId) delete _simLBInstrId;
}

const Core::InstrumentId &LoadBoardHandler::getDefaultId()
{
	return _handlerId;
}

//-----------------------------------------------------------------------------
// Currently the property manager instantiates drivers.
// This method is reserved for future use when we re-factor drivers.
// Leave as a no-op for now.
void LoadBoardHandler::instantiateDrivers() 
{
}

void LoadBoardHandler::identifyUnisonIDrivers()
{ //**** Static method used for cross program checking at TestProgram Save time.
	// Load all instrumentDrivers for everything assure everything is identified.
	// Once the lists are empty (first pass) this part is a no-op.
	CommonSys::PluginFinder plugins(Cosmos::PooledString(Core::TesterBusIf().getSystemConfiguratorName().c_str()));
	plugins.loadAll();

	for(Cosmos::Silo::Map::const_iterator itr(LoadBoardFactoryItf::getSilo().begin()),
			etr(LoadBoardFactoryItf::getSilo().end()); itr != etr; ++itr) {
		LoadBoardFactoryItf *factory(dynamic_cast<LoadBoardFactoryItf*>(itr->second));
		if (factory)
			factory->identifyUnisonIDrivers();
	}
}

//-----------------------------------------------------------------------------
namespace {
    class MappingRItem : public Core::ResourceItem {
    public: // Remap ResourceItem to the installed LoadBoard.
        MappingRItem(int rnum, const Core::InstrumentInfo &iinfo, Core::RegisterBus &rbus):
            Core::ResourceItem(rnum, iinfo, rbus) { }
        ~MappingRItem() {}
        Core::Instrument                  &getInstrument() const { return  _iInfo.getInstr();  }
        Core::InstrumentBase         *currInstrumentBase() const { return &_iInfo.getInstr(); }
        const Core::InstrumentTypeInfo &getInstrTypeInfo() const { return  _iInfo.getInstr().getInstrTypeInfo(); }
        const Core::InstrumentInfo         &getInstrInfo() const { return  _iInfo.getInstr().getInstrInfo(); }
        int getInstrTypeId() const { return getInstrInfo().getInstrTypeId(); }
		int getInstrItemId() const { return getInstrInfo().getInstrItemId(); }
    private:
        MappingRItem(const MappingRItem&);
        MappingRItem &operator=(const MappingRItem&);
    };
}

// Provide capabilitity for un-installation and re-installation of the loadboard
void LoadBoardHandler::hwProbe (Core::HWContext &hwc) 
{
    if (_instrRsrcs.empty()) {
        Cosmos::BitMask msk;
        msk += getSlotId();
        registerRsrcList(msk);
        _instrRsrcs.push_back(new MappingRItem(getSlotId(), _instrInfo, getBus().getAssignedRegBus(getSlotId())));
    }
    if (_sysConfiged) 
		_setupLoadboard(hwc); // Only try to setup the loadboard once the handler is fully configured.
    else
		_state = Instanciated;
}

//-----------------------------------------------------------------------------
// Instantiate any instrument related dependencies (prior to resource assignment).
void LoadBoardHandler::instantiateDependencies(ConfigMode, Core::InstrumentIDMap const &simInstrIDs)
{
    // user_config is used to fill simInstrIDs for simulation.
    // The instrument configurator can only see instruments in 21 slots.
    // Slot224,225,226,... are the virtual slot numbers for the load boards.
    // If we find an instrumentID matched to our slot save it.
    // If already configured then call _setupLoadboard.
    int mySlot(Core::TesterBusIf().getUserSystemTranslator().system2userSlot(getSlotId(), true)); // allowLoadBoard=true
    const Core::InstrumentIDMap::const_iterator sItr(simInstrIDs.find(mySlot));

    if (_simLBInstrId) delete _simLBInstrId;
    _simLBInstrId = NULL;

    if ((sItr != simInstrIDs.end()) &&                // We have a id.
	!sItr->second.getFullName().empty() &&        // It is not empty
	(sItr->second.getFullName() != _handlerId.getFullName())) // It is not the handlerName itself.
      _simLBInstrId = new Core::InstrumentId(sItr->second); // Create id for initialization mechanism to pickup.
}

//-----------------------------------------------------------------------------
void LoadBoardHandler::configFinalize(Core::HWContext& hwc, ConfigMode cmode)
{
	Instrument::configFinalize(hwc, cmode);

    _sysConfiged = true;
	_setupLoadboard(hwc); // Only try to setup the loadboard once the handler is fully configured.
}

LoadBoard::HwInterface &LoadBoardHandler::getHwInterface() 
{
	if (_userLbrd) return _userLbrd->getHwInterface();
	return LoadBoard::getHwInterface();
}
			
//-----------------------------------------------------------------------------
// Called at program load time, shutdown time, and after every device tested.
// Checks for any instrument errors to record them in the error status mechanism.
//
bool LoadBoardHandler::checkAndClearStatus(Core::TesterBus::ErrorStatus& err) 
{ 
	bool hasErr(false);
	// FIX ME  do iterface level support prior to handover.
    if (_userLbrd) hasErr |= _userLbrd->checkAndClearStatus(err);
    return hasErr;
}

//-----------------------------------------------------------------------------
void LoadBoardHandler::displayConfig(Core::HWContext& hwc, std::ostream &str, 
									 Core::ConfigDisplay::Flags flags, const std::string &offs) const
{
    if (_userLbrd) _userLbrd->displayConfig(hwc, str, flags, offs);
	else LoadBoard::displayConfig(hwc, str, flags, offs);
}

void LoadBoardHandler::print(std::ostream &str) const
{
    if (_userLbrd) str << *_userLbrd;
	else if (_sysConfiged) {
		if (Cosmos::OStreamFlags::isXml(str))
			str << "<InstrumentId><LoadBoardHandler/>"<< _lbrdId << "</InstrumentId>";
		else {
			str << getInstrInfo().getIndexName()
				<< " Slot[" << getSlotId() << "]:"
				<< "LoadBoardHandler: " << _lbrdId.getFullName()
				<< ", PN# " << _lbrdId.partNum()
				<< ", SN# " << _lbrdId.serialNum()
				<< ", VRev " << _lbrdId.getFullVRev();
		}
    }
	else LoadBoard::print(str);
}
//-----------------------------------------------------------------------------
// This function is called for the Loadboard and each of the Stackups (1-7)
// to see if a specialized Instrument driver exists;
// if so, return a pointer to its LoadBoardFactoryItf
LoadBoardFactoryItf *LoadBoardHandler::findLoadBoardFactory(const Core::InstrumentId &lbId)
{
	CommonSys::PluginFinder plugins(Cosmos::PooledString(Core::TesterBusIf().getSystemConfiguratorName().c_str()));

	Cosmos::PooledString drvrName(lbId.getSystemDriverName().c_str());
	LoadBoardFactoryItf *factory 
		(dynamic_cast<LoadBoardFactoryItf*>(LoadBoardFactoryItf::getSilo().find(drvrName)));
	if (!factory || factory->pluginPath().empty()) { // Try loading plugin if factory not already available.
		std::string idName(lbId.getSystemDriverName());
		if (lbId.getSystemDriverName() != lbId.getFullName()) 
			idName += ", Id="+lbId.getFullName();
		try {
			if (plugins.find(drvrName, true)) {
				if (debug_enable) {
					std::cout << "     Found Loadboard driver     : " << lbId << std::endl;
				}
				// Loaded instrument plugin, try finding instrument instance again
				factory = dynamic_cast<LoadBoardFactoryItf*>(LoadBoardFactoryItf::getSilo().find(drvrName));
			}
		}
		catch (Cosmos::BaseException &e) { 
			std::cout<<"***LoadBoardHandler: Exception detected loading factory "
					 <<idName<<std::endl<<"   "<<e.getErrorData().getDetail()<<std::endl;
		}
		catch (std::exception &e) { 
			std::cout<<"***LoadBoardHandler: Std::Exception detected loading factory "
					 <<idName<<std::endl<<"   "<<e.what()<<std::endl;
		}
		catch (...) { 
			std::cout<<"***LoadBoardHandler: Unknown-Exception detected loading factory "
					 <<idName<<std::endl;
		}
		Cosmos::BaseException::clearException();
	}
	return factory;
} // end findLoadBoardFactory()

//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
const Core::InstrumentInfo &LoadBoardHandler::getInstrInfo() const
{
    return (_userLbrd) ? _userLbrd->getInstrInfo() : _instrInfo;
}

const Core::InstrumentId &LoadBoardHandler::getId() const
{
    return (_userLbrd) ? _userLbrd->getId() : _sysConfiged ? _lbrdId : LoadBoard::getId();
}

//-----------------------------------------------------------------------------
// The following methods directly shadow _userLbrd
Core::Instrument &LoadBoardHandler::getInstrument()
{
    if (_userLbrd) return _userLbrd->getInstrument();
    return *this;
}

const std::string &LoadBoardHandler::getFactoryName() const
{
    if (_userLbrd) return _userLbrd->getFactoryName();
    return _handlerId.getSystemDriverName();
}

const std::string &LoadBoardHandler::getName() const
{
    if (_userLbrd) return _userLbrd->getName();
    return LoadBoard::getName();
}

//-----------------------------------------------------------------------------
Core::Eeprom &LoadBoardHandler::getCalStorage() const
{
    if (_userLbrd) return _userLbrd->getCalStorage();
    return Instrument::getCalStorage();
}

Core::Eeprom &LoadBoardHandler::getUserData() 
{
    if (_userLbrd) return _userLbrd->getUserData();
    return LoadBoard::getUserData();
}

Core::IdEeprom &LoadBoardHandler::getIdEeprom() const
{
    if (_userLbrd) return _userLbrd->getIdEeprom();
    return Instrument::getIdEeprom();
}

Core::InstrumentHistory &LoadBoardHandler::getInstrHistory() const
{
    if (_userLbrd) return _userLbrd->getInstrHistory();
    return Instrument::getInstrHistory();
}

Core::InstrumentBusSM &LoadBoardHandler::getBus() const
{
    if (_userLbrd) return _userLbrd->getBus();
    return Instrument::getBus();
}

const Core::Instrument::InstrModList &LoadBoardHandler::getModules() const
{
    if (_userLbrd) return _userLbrd->getModules();
    return Instrument::getModules();
}

const Core::Instrument::EepromList &LoadBoardHandler::getEeproms() const
{
    if (_userLbrd) return _userLbrd->getEeproms();
    return Instrument::getEeproms();
}

//-----------------------------------------------------------------------------
void LoadBoardHandler::gatherFpgas(Core::HWContext& hwc, Core::FpgaList &fpgaList, std::string const &name)
{
    if (_userLbrd) _userLbrd->gatherFpgas(hwc, fpgaList, name);
    else Instrument::gatherFpgas(hwc, fpgaList, name);
}

void LoadBoardHandler::gatherModuleFpgas(Core::HWContext& hwc, Core::FpgaList &fpgaList, std::string const &name)
{
    if (_userLbrd) _userLbrd->gatherModuleFpgas(hwc, fpgaList, name);
    else Instrument::gatherModuleFpgas(hwc, fpgaList, name);
}

void LoadBoardHandler::loadFpga(Core::HWContext& hwc, std::string const &fpgaName, bool force, std::string const &fpgaFile)
{
    if (_userLbrd) _userLbrd->loadFpga(hwc, fpgaName, force, fpgaFile);
    else Instrument::loadFpga(hwc, fpgaName, force, fpgaFile);
}

//-----------------------------------------------------------------------------
// These are called for the type and must convert to per instrument/slot.
void LoadBoardHandler::initialize(Core::HWContext& hwc) 
{
	for(Core::InstrItemRsrcIter itemIter(hwc.getResource()); !itemIter.atEnd(); ++itemIter) {
		Core::HWContext::ResourcePusher pusher(hwc, *itemIter);
		LoadBoard *lbrd(dynamic_cast<LoadBoard*>(&itemIter.getInstrument()));
		if (lbrd) doSelfInit(lbrd->getHwInterface().getHandler(), hwc);
	}
}

void LoadBoardHandler::fullReset (Core::HWContext& hwc) 
{
	for(Core::InstrItemRsrcIter itemIter(hwc.getResource()); !itemIter.atEnd(); ++itemIter) {
		Core::HWContext::ResourcePusher pusher(hwc, *itemIter);
		LoadBoard *lbrd(dynamic_cast<LoadBoard*>(&itemIter.getInstrument()));
		if (lbrd) doSelfReset(lbrd->getHwInterface().getHandler(), hwc);
	}
}

//-----------------------------------------------------------------------------
void LoadBoardHandler::selfInit(Core::HWContext& hwc) 
{
    if (!isConfigured()) return;

	_setupLoadboard(hwc); // Reprobe the loadboard.

    // Do parallel initialization across all boards / modules.
    if (_userLbrd) {
		_userLbrd->initialize(hwc);
	}
}

void LoadBoardHandler::selfReset(Core::HWContext& hwc) 
{
    if (!isConfigured()) return;

	_setupLoadboard(hwc); // Reprobe the loadboard.

    // Do parallel full reset across all boards / modules.
    if (_userLbrd) _userLbrd->fullReset(hwc);
}

//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
