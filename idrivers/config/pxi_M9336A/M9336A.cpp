/*************************************************************************\    
 * (c) Copyright 2011-2022 Ltx-Credence Inc, unpublished work.             *
 *   This computer program includes Confidential, Proprietary Information  *
 *   and is a trade secret of Credence.  All use, disclosure, and/or       *
 *   reproduction is prohibited unless authorized in writing by an officer *
 *   of Ltx-Credence.  All Rights Reserved.                                *
 \*************************************************************************/
///////////////////////////////////////////////////////////////////////////////
// M9336A - I/Q Arbitrary Waveform Generator 500 MHz BW 16 bit 3 channels

#include "M9336A.h" // 1st include to assure can build standalone

#include "cosmlib/exception/Exceptions.h"
#include "config/infrastructures/InfrastrucSupport/configuration/PluginFinder.h"
#include "config/infrastructures/PhxInfrastruc/eventbus/CpiBasicUserEvAction.h"
#include "config/infrastructures/PhxInfrastruc/eventbus/CpiEventLink.h"
#include "config/infrastructures/PhxInfrastruc/eventbus/ImaEvent.h"
#include "config/infrastructures/PhxInfrastruc/globals/PhxResourceHelper.h"
#include "config/infrastructures/PxiInfrastruc/InstrumentFactory.h"

#include "support_lib/rf_config/RFConfigManager.h"

#include "M9336A_globals.h"

using namespace LTXC;
using PxiRack::M9336A;

namespace {
  PxiRack::InstrumentFactory<M9336A> instrFac(UTL_M9336A_FULL_NAME);

  const Cosmos::KeyToken &_kUsrCtrl(Cosmos::KeyToken::get("User", false));
  const Cosmos::PooledString _pUserEv(_kUsrCtrl.getName().c_str());
  Cosmos::TokenCodeSet usrEvnts(false);  // CodeSet for User events

  const Cosmos::TokenCode _eUsrX("UserX",  Phoenix::CpiBasicUserEvent::XMask, usrEvnts);

  class M9336EvAcc : public Core::EventLink::ActionCreator {
  public: 
    M9336EvAcc(): ActionCreator("M9336:EvAcc") {}
    ~M9336EvAcc() {}

    void createAction(Core::EventMessage &msg, Core::EventLink &awgLink, 
                      Core::EventLink::Capability const &awgCap, bool isActor,
                      Core::EventMessage::Intent const &awgIntent) const;
    void applicableResources(Core::Resource &awgRsrc, Core::InstrumentInfo const &iInfo,
                             Core::EventLink::Capability const &awgCap) const;
    Cosmos::TokenCode const *matchUserIntent(Core::EventMessage::Intent const &awgIntent,
                                             Core::EventLink::Capability const &awgCap) const;

  private: // Disallow copies of any kind
    M9336EvAcc(M9336EvAcc const &) = delete;
    M9336EvAcc &operator=(M9336EvAcc const &) = delete;
  };

  M9336EvAcc m9336EvAcc; // A static <singleton> object.

  class M9336Event : public Core::EventMessage::Action {
  public:
    static void registerToLink(Core::EventLink &link); // M9336Event registration to EventLink

    M9336Event(Core::EventMessage &msg, bool isActor,
               Core::Resource const &awgRsrc, Core::EventMessage::Intent const &awgIntent,
               Core::Resource const &mmwRsrc, Core::EventLink &mmwLink, Core::EventLink::Capability const &mmwCap);
    virtual ~M9336Event() {}

    Core::EventMessage const &getMessage() const { return msg; }
    int getHwId() const { return (!mmwAction) ? -1 : mmwAction->getHwId(); }

    // Warning: do not delegate to mmwAction because caller EventMessage iterates through all actions

    // Allocation mapping process.  
    // Performed in succession.  All actions instantiate, all configure, all validate
    bool validate(std::ostream &errDetail) { return !mmwAction; } // Validate allocation

    // HW execution
    void   setup(Core::HWContext &) {}  // Setup HW for execution: folder->register()
    void  re_arm(Core::HWContext &) {}  // (Re)arm for execution:  folder->clearHistory()
    void release(Core::HWContext &) {}  // Release HW setup:       folder->release()

    void describeMapping(std::ostream &stm) const;

  private:
    Core::EventMessage &msg;
    bool const isActor;
    Core::EventMessage::Action *mmwAction; // Mapped mmw action for delegation
    Core::EventMessage::Intent const mmwIntent; // Keep the mmwIntent so it isn't destroyed after the constructor

    // Disallow copies of any kind
    M9336Event(M9336Event const &) = delete;
    M9336Event &operator=(M9336Event const &) = delete;
  };
}

void M9336EvAcc::createAction(Core::EventMessage &msg, Core::EventLink &awgLink, 
                              Core::EventLink::Capability const &awgCap, bool isActor,
                              Core::EventMessage::Intent const &awgIntent) const
{
  if (&awgCap.getActionCreator() != this) return; // Not our capability, nothing to do
  Cosmos::TokenCode const *const tCode(matchUserIntent(awgIntent, awgCap));
  if (!tCode) return; // No match, nothing to do

  Phoenix::ImaEvent *imaMsg(dynamic_cast<Phoenix::ImaEvent *>(&msg));
  if (!imaMsg) return; // Not needed on PAX, setup is controlled in the IDriver
  // Now guaranteed not to be on XSeries, thus have access to Phoenix

  // awgks EventBus control is in the MMW_SLOT Fpga on seg1
  Core::InstrumentInfo const &awgInstrInfo(awgLink.getInstrInfo());
  Core::Resource awgRsrc(awgInstrInfo.getRsrcId());
  awgRsrc &= awgIntent.getResource(); // awgRsrc represents awgks pins within a slot

  // Translate awgRsrc to KSAWG<slot>_EXT[1,2]
  // According to awgks prConnecTrigger syncbus, EXT1:start/act, EXT2:marker1&2/gen
  std::string mmwStr("KSAWG"+std::to_string(awgInstrInfo.getSlotId())+((isActor) ? "_EXT1" : "_EXT2"));
  Core::Resource mmwRsrc(mmwStr);
  if (!mmwRsrc.any()) {
    std::ostringstream detail;
    detail <<"The unison_config is missing MMW_SLOT to KSAWG mapping information to send and receive triggers/markers. unison_config must contain the following line:"
           <<"\nRFSYNC<S>_J<N> = " << mmwStr
           <<";\nwhere <S> is the MMW_SLOT slot number and <N> is the MMW_SLOT connector Id which is a value between 1 and 4";
    COSMOS_USER_THROW(Core::EventAllocationError,
                      "M9336EvAcc::createAction(): unison_config is invalid", detail.str());
  }
  Core::EventLink &mmwLink(mmwRsrc.getInstrument().getBus().getEventLink());

  // Find mmwCap matching awgCap
  Core::EventLink::Capability const *mmwCapPtr(0);
  Core::EventLink::CapabilitySet const &mmwCaps(mmwLink.getCapabilities());
  for (Core::EventLink::CapabilitySet::const_iterator cItr(mmwCaps.begin()), cEnd(mmwCaps.end()); !mmwCapPtr && cItr != cEnd; ++cItr)
    if (cItr->getKey() == awgCap.getKey())
      // M9336A actor created awgCap thus we control its attributes
      // CPIxAdapter of MMW config driver created mmwCap thus we also control its attributes.
      // So, for now, no need to spend time verifying matching attributes
      mmwCapPtr = &(*cItr);
  if (!mmwCapPtr) return; // Return if can't find matching User capability

  msg.addAction(new M9336Event(msg, isActor, awgRsrc, awgIntent, mmwRsrc, mmwLink, *mmwCapPtr), isActor);
}

void M9336EvAcc::applicableResources(Core::Resource &awgRsrc, Core::InstrumentInfo const &iInfo,
                                     Core::EventLink::Capability const &awgCap) const
{
  if (&awgCap.getActionCreator() != this) 
    awgRsrc -= awgRsrc; // Set to null resource group
  else
    awgRsrc &= iInfo.getRsrcId();
}

Cosmos::TokenCode const *M9336EvAcc::matchUserIntent(Core::EventMessage::Intent const &awgIntent,
                                                     Core::EventLink::Capability const &awgCap) const
{
  if (awgCap.getKey() != _kUsrCtrl) return 0; // Only match with our registered capability set
  Core::EventMessage::Intent::AttributeMap const &attrs(awgIntent.getAttributes());
  Core::EventMessage::Intent::AttributeMap::const_iterator aItr(attrs.find(_pUserEv));
  if (aItr != attrs.end()) { // Allow definition as: User=UserX
    if (aItr->second.empty()) return 0; // No value name
    if (_eUsrX == aItr->second.begin()->cString()) return &_eUsrX;
  }
  return 0;
}

void M9336Event::registerToLink(Core::EventLink &link)
{
  link.addCapability(Core::EventLink::Capability(_kUsrCtrl, "Class=Actor,Generator;Type=Event;User=UserX", m9336EvAcc));
}

M9336Event::M9336Event(Core::EventMessage &msg, bool isActor,
                       Core::Resource const &awgRsrc, Core::EventMessage::Intent const &awgIntent,
                       Core::Resource const &mmwRsrc, Core::EventLink &mmwLink, Core::EventLink::Capability const &mmwCap) :
  Action(awgIntent, awgRsrc), msg(msg), isActor(isActor), mmwAction(0), mmwIntent(awgIntent.getName(), mmwRsrc, awgIntent.getAttributes())
{
  mmwCap.getActionCreator().createAction(msg, mmwLink, mmwCap, isActor, mmwIntent);
  // Search for just created mmwAction to save ptr for delegation in case mmwAction is not first generator
  // because EventMessage chooses first generator if it has multiple generators
  for (Core::EventMessage::Action *action : msg.getGeneratorActions()) {
    Core::EventMessage::Intent const &intent(action->getIntent());
    if (action->getResource().hasIntersect(mmwRsrc) &&
        intent.getName() == mmwIntent.getName() && // Intent has no op== so manually compare here
        intent.getResource() == mmwIntent.getResource() &&
        intent.getAttributes() == mmwIntent.getAttributes())
      mmwAction = action; // Set ptr to last matching gen action for MMW bc multiple actions can exist
  }
  for (Core::EventMessage::Action *action : msg.getActorActions()) {
    Core::EventMessage::Intent const &intent(action->getIntent());
    if (action->getResource().hasIntersect(mmwRsrc) &&
        intent.getName() == mmwIntent.getName() && // Intent has no op== so manually compare here
        intent.getResource() == mmwIntent.getResource() &&
        intent.getAttributes() == mmwIntent.getAttributes())
      mmwAction = action; // Set ptr to last matching act action for MMW bc multiple actions can exist
  }
}

void M9336Event::describeMapping(std::ostream &stm) const
{
  stm <<"<-S"<<getResource().getSlotId()<<((isActor) ? "Ext1" : "Ext2");
}

M9336A::M9336A(const Core::InstrumentId &id) :
  Instrument(id), bus(_instrInfo)
{
  registerCore(bus, bus.idEeprom(), bus.instrHistory(), bus.calDataStore());

  M9336Event::registerToLink(bus.getEventLink());
}

M9336A::~M9336A()
{
}

bool M9336A::checkAndClearStatus(Core::TesterBus::ErrorStatus&)
{
    return false;  // No Error.
}

const std::string &M9336A::getInstallDir() const
{
    return instrFac.findInstallDir();
}

const std::string &M9336A::getFactoryName() const
{
    return instrFac.name();
}

// Our assigned getSlotId() is our only resource.
int M9336A::getResourceSpaceSize() const
{
    return MAX_RESOURCES_PER_M9336A;
}

void M9336A::getThreadableRsrcTable(ThreadableRsrcTable &threadRsrcs)
{
}

void M9336A::hwProbe(Core::HWContext &hwc)
{
    Cosmos::BitMask rsrcMsk;  // Establish our resource / bus assignment.

    // Allocate all channel resources's as they all exist when the instrument exists.
    int jdx(getBaseRsrc());
    for (int idx(MAX_RESOURCES_PER_M9336A); --idx >= 0; ++jdx)
        rsrcMsk += jdx;

    bus.initBus(rsrcMsk);  // Update rsrc masks.
    registerRsrcList(rsrcMsk);  // Report total to our parent.
    _state = Instanciated;

}


void M9336A::initialize(Core::HWContext &)
{
}

void M9336A::fullReset(Core::HWContext &)
{
}

void M9336A::fastReset(Core::HWContext &)
{
}

//----------------------------------------------------------------------------------
void M9336A::instantiateDrivers()
{
    // directly load associated PhysicalDrivers.
    CommonSys::PluginFinder::loadIDriver("PXI", "awgks", getInstallDir());
}

void M9336A::identifyUnisonIDrivers()
{
}

//----------------------------------------------------------------------------------
namespace {
	const Cosmos::PooledString psAwg("AWG");

	class KsAwgConfigHelper : public RFSystem::HwConfigTable::InstrHelper {
		~KsAwgConfigHelper() {} // Helpers are never deleted.
	public:
		KsAwgConfigHelper(const Core::InstrumentInfo &iInfo): InstrHelper(iInfo, psAwg) {}
 
		// For now we have no special cal / parsing needs.  
		//  The PXI_X40872 mux handles the mux connection for the AWGKS and SWGHSB.

		KsAwgConfigHelper(const KsAwgConfigHelper&) = delete;
		KsAwgConfigHelper &operator=(const KsAwgConfigHelper&) = delete;
	};
}

// Create the special Resource Groups for the instrument.
void M9336A::createSpecialGroups()
{
    // Create uniquely numbered pre-defined names for resources's.
    //  ** Do the individual Names first so the Resources pick up these names.
    //     Then do the groups.
    int baseRsrc = getBaseRsrc();
    Core::ResourceManager &rMgr(Core::ResourceManager::Reference());
    Cosmos::BitMask tMsk;
    tMsk += baseRsrc;

    std::string slotName = "Slot";
    slotName += std::to_string(getSlotId());
    std::string base = slotName + "." + UTL_M9336A_PIN_NAME_PREFIX + "_";

    tMsk = 0, tMsk += baseRsrc + 0, rMgr.createResourceGroup(base + "1_P", tMsk);
    tMsk = 0, tMsk += baseRsrc + 1, rMgr.createResourceGroup(base + "1_N", tMsk);
    tMsk = 0, tMsk += baseRsrc + 2, rMgr.createResourceGroup(base + "2_P", tMsk);
    tMsk = 0, tMsk += baseRsrc + 3, rMgr.createResourceGroup(base + "2_N", tMsk);
    tMsk = 0, tMsk += baseRsrc + 4, rMgr.createResourceGroup(base + "3_P", tMsk);
    tMsk = 0, tMsk += baseRsrc + 5, rMgr.createResourceGroup(base + "3_N", tMsk);

    tMsk = "0-6";
    tMsk.shift(baseRsrc);  // Shift into proper position.
    // Create un-numbered pre-defined names for resources.
    rMgr.growResourceGroup(UTL_M9336A_HWTYPE, tMsk);
    rMgr.growResourceGroup("RF_CONTROLABLE", tMsk);
    rMgr.growResourceGroup("RF_CONTROL_AWG", tMsk);

    // Define names matching jconnectors for usage in RFConnectionMap 
	for(int index(0); index < 3; ++index) {
		tMsk = 0; 
		tMsk += index*2 + getBaseRsrc();
		std::string name = "AWGKS"+std::to_string(getSlotId())+"_J"+std::to_string(index+1);
		rMgr.createResourceGroup(name, tMsk);
	}

    new KsAwgConfigHelper(getInstrInfo());
}
