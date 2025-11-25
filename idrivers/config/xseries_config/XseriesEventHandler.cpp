/*************************************************************************\
* (c) Copyright 2010-2022, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/
#include "XseriesEventHandler.h" // Assure can compile standalone.
#include <iomanip>
#include <sys/time.h>
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/resource/RsrcItemIter.h"
#include "testerbus/resource/SlotRsrcIter.h"
#include <stdexcept>
#include <boost/lexical_cast.hpp>

enum EV_SYNCBUS_LINE {
    EV_SYNC_INVALID  = -1,
    EV_SYNCBUS_L1    = 0,
    EV_SYNCBUS_L2    = 1,
    EV_SYNCBUS_L3    = 2,
    EV_SYNCBUS_L4    = 3,
    EV_SYNCBUS_L5    = 4,
    EV_SYNCBUS_L6    = 5,
    EV_SYNCBUS_L7    = 6,
    EV_SYNCBUS_L8    = 7,
    EV_DUT_SYNC      = 8,
    EV_SYS_TRIG      = 9
};

enum EV_SyncRefConnectionType {
    EV_SRCT_NO_CONNECT   = 0x00,
    EV_SRCT_TR_CT_PEC    = 0x01,
    EV_SRCT_PEC_TO_CAGE  = 0x02,
    EV_SRCT_CAGE_TO_DEST = 0x04,
    EV_SRCT_PEC_A0_TIME  = 0x10,
    EV_SRCT_DUT_AS_DEST  = 0x20,
    EV_SRCT_SYS_AS_DEST  = 0x40
};

using namespace std;
using namespace LTXC;
using namespace Xseries;
//
// APIs from EVm_SyncBus.h. Including that file pulls in too much envision stuff
bool EVm_InitSyncBus ();
bool EVm_ConnCageToDestSync (const int Src_cage_s, const unsigned short Cage_line_s, const unsigned short System_line_s, const int *Dest_cage_arr_s);
bool EVm_ConnSysTrigAsSrc (const int Sys_sync_cage_s, const unsigned short System_line_s, const int *Dest_cage_arr_s);
bool EVm_ConnSysTrigAsDest (const unsigned short System_line_s, const int Sys_trig_s);
bool EVm_ConnDUTSyncAsSrc (const int DUT_sync_cage_s, const unsigned short System_line_s, const int *Dest_cage_arr_s);
bool EVm_ConnDUTSyncAsDest (const unsigned short System_line_s, const int *DUT_cage_arr_s);
bool EVm_DiscCageFromGlobalAndDestCage (const int Srccage_no_s, const unsigned short Local_sync_line_s, const unsigned short Global_sync_line_s, const int *Dest_cage_arr_s);
bool EVm_DiscDUTSyncLine (const unsigned short Global_sync_line_s, const int *DUT_cage_arr_s);
bool EVm_DiscSYSSyncLine (const unsigned short Global_sync_line_s, const int Sys_trig_s);

static const int *makeArrayFromMask(unsigned int mask);
//-----------------------------------------------------------------------
namespace {
    Cosmos::Mutex lcl_mu;
    std::set<Core::EventFolder*> lcl_activeFolders;
}

//-----------------------------------------------------------------------
// Subclass of the action class
XseriesEvent::XseriesAction::XseriesAction(const XseriesEvent& event, const EventMessage::Intent& intent, const Core::ResourceCache& rsrc) :
   _event(event),  Core::EventMessage::Action(intent, rsrc), _hwId(-1) { }

XseriesEvent::XseriesAction::~XseriesAction() { }

// Setup HW for execution: folder->register()
void    XseriesEvent::XseriesAction::setup(Core::HWContext&)
{
};

// (Re)arm for execution:  folder->clearHistory()
void   XseriesEvent::XseriesAction::re_arm(Core::HWContext&)
{
};

// Release HW setup:       folder->release()
void  XseriesEvent::XseriesAction::release(Core::HWContext&)
{
};

//-----------------------------------------------------------------------
// Subclass of the Event Message
XseriesEvent::XseriesEvent(Core::EventFolder& p, const Cosmos::PooledString& n) :
   EventMessage(p, n), _dependsOn(0), _hwId(-1), _globalFlag(false), _groupId(' '), _allocatedActorCages(0), _connectionType(EV_SRCT_NO_CONNECT)
{
     _allocatedGeneratorCageLine = make_pair (-1, -1);
}

XseriesEvent::~XseriesEvent() { }

namespace {

// Dummy class, we need this to satisfy the capability constructor but it
// won't actually be used.
class PatControlEvAcc : public Core::EventLink::ActionCreator
{
public:
    PatControlEvAcc() : ActionCreator("XSeries:PatControlEvAcc") { }
    ~PatControlEvAcc() { }
    void createAction(Core::EventMessage&, Core::EventLink&,
                      const Core::EventLink::Capability&, bool actNGen,
                      const Core::EventMessage::Intent&) const {}
    void applicableResources(Core::Resource&, const Core::InstrumentInfo&,
                             const Core::EventLink::Capability&) const {}
private: // Disallow copies of any kind.
    PatControlEvAcc(const PatControlEvAcc&);
    PatControlEvAcc &operator=(const PatControlEvAcc&);
};
//-----------------------------------------------------
PatControlEvAcc _patCtlEvAcc; // A static <singleton> object.
}

const Cosmos::KeyToken &_kPatCtrl(Cosmos::KeyToken::get("Pattern", false));

//-----------------------------------------------------------------------
void XseriesEvent::registerToLink(Core::EventLink& link)
{
    Core::EventLink::CapabilitySet caps;
    Core::EventLink::Capability::AttributeTable atTbl;
    atTbl.push_back(Core::EventLink::Capability::parseAtMap(std::string("Class=Generator;Type=Event;PatternTriggersPerSegment=Trig1;")));       
    caps.insert(Core::EventLink::Capability(_kPatCtrl, atTbl, _patCtlEvAcc));
    link.addCapabilities(caps);
}

//
// Event dependancy support, not sure if this is needed
bool XseriesEvent::hasInvalidDependsOn(const Core::EventFolder *newDependOnFolder, const Core::EventFolder& folder, std::stringstream& err)
{
    // If msgFolder has any dependencies that are not the root folder then return true.
    const Core::EventFolder::MessageList& msgs(folder.getMessages());
    for (unsigned int i(0); i < msgs.size(); ++i)
    {
        if (msgs[i]->isDependent())
        {
            const Core::EventFolder *folder(&msgs[i]->getDependsOn().getFolder());
            if (folder != newDependOnFolder)
            {
                err << "XseriesEvent::hasInvalidDependsOn: folder " << folder->getName()
                   << " for EventMessage " << msgs[i]->getName()
                   << " differs from " << newDependOnFolder->getName();
                return (true);
            }
        }
    }
    return (false);
}

//-----------------------------------------------------------------------
void XseriesEvent::dependOn(const Core::EventMessage& msg)
{
    const XseriesEvent& xseriesEv(static_cast<const XseriesEvent&>(msg));
    if ((_dependsOn != 0) && (_dependsOn != &xseriesEv))
    {
        std::stringstream detail;
		detail <<"Event["<<getUid()<<"]:"<<getName() << " already depends on "
               << _dependsOn->getName() << ", cannot add dependence on " << xseriesEv.getName();
        COSMOS_THROW(Cosmos::RuntimeError,
                     ("EventMessage::dependOn: Cannot over-ride dependence."),
                     detail.str());
    }
    if (&msg.getFolder() == &getFolder())
    {
        std::stringstream detail;
		detail <<"Event["<<getUid()<<"]:"<<getName();
        COSMOS_THROW(Cosmos::RuntimeError,
                     ("EventMessage::dependOn: Messages within a folder cannot depend on each other."),
                     detail.str());
    }
    // Find the root folder that msg depends on and
    // determine if I already have dependencies to a different folder.
    const Core::EventFolder *newDependOnFolder(msg.isDependent() ? &msg.getDependsOn().getFolder() : &msg.getFolder());
    std::stringstream err;
    if (hasInvalidDependsOn(newDependOnFolder, getFolder(), err))
    {
        std::stringstream detail;
		detail <<"Event["<<getUid()<<"]:"<<getName()<< " " << err.str();
        COSMOS_THROW(Cosmos::RuntimeError,
                     ("EventMessage::dependOn: Messages within a folder must all depend on the same EventFolder."),
                     detail.str());
    }
    _dependsOn = &xseriesEv;
}

void XseriesEvent::clearDependOn()
{
    _dependsOn = 0;
}

bool XseriesEvent::isDependent() const
{
    return (_dependsOn != 0);
}

bool XseriesEvent::isDependValid() const
{
    if (!_dependsOn)
        return (true); // No depends, always valid.
    pthread_t tId(getThreadId());
    if (!tId)
        return (true);      // Is always valid if we are not active.
    return (tId == _dependsOn->getThreadId()); // ThreadId must match.
}

const Core::EventMessage& XseriesEvent::getDependsOn() const
{
    if (!_dependsOn)
    {
        COSMOS_THROW(Cosmos::RuntimeError,
                     "XseriesEvent::getDependsOn: called for uninitialized dependsOn.", "");
    }
    if (_dependsOn->isDependent())
        return (_dependsOn->getDependsOn());
    return (*_dependsOn);
}

//
// Search the intents for the global flag
void XseriesEvent::setGlobalFlagFromIntents()
{
    static Cosmos::PooledString key("User");
    static Cosmos::PooledString globalFlag("GlobalFlag");
    setGlobalFlag(false);

    const Core::EventMessage::IntentList& gList(getGenerationIntent());
    for (unsigned int j(0); j < gList.size(); ++j)
    {
        const EventMessage::Intent::AttributeMap& attr = gList[j]->getAttributes();
        const EventMessage::Intent::AttributeMap::const_iterator attrIter = attr.find(key);
        if (attrIter == attr.end())
            continue;
        if (attrIter->second.count(globalFlag))
        {
            setGlobalFlag(true);
            return;
        }
    }
    const Core::EventMessage::IntentList& aList(getActionIntent());
    for (unsigned int j(0); j < aList.size(); ++j)
    {
        const EventMessage::Intent::AttributeMap& attr = aList[j]->getAttributes();
        const EventMessage::Intent::AttributeMap::const_iterator attrIter = attr.find(key);
        if (attrIter == attr.end())
            continue;
        if (attrIter->second.count(globalFlag))
        {
            setGlobalFlag(true);
            return;
        }
    }
}

//
// Search the intents for a group id
void XseriesEvent::setGroupIdFromIntents()
{
    static Cosmos::PooledString key("User");
    const Core::EventMessage::IntentList& gList(getGenerationIntent());
    for (unsigned int j(0); j < gList.size(); ++j)
    {
        const EventMessage::Intent::AttributeMap& attr = gList[j]->getAttributes();
        const EventMessage::Intent::AttributeMap::const_iterator attrIter = attr.find(key);
        if (attrIter == attr.end())
            continue;
        for(Cosmos::PooledString flag : attrIter->second)
        {
            char group = ' ';
            if (strncmp ("Group:", flag.cString(), 6) == 0)
                if (sscanf (flag.cString(), "Group:%254s", &group) == 1)
                {
                    setGroupId(group);
                    return;
                }

        }
    }
    const Core::EventMessage::IntentList& aList(getActionIntent());
    for (unsigned int j(0); j < aList.size(); ++j)
    {
        const EventMessage::Intent::AttributeMap& attr = aList[j]->getAttributes();
        const EventMessage::Intent::AttributeMap::const_iterator attrIter = attr.find(key);
        if (attrIter == attr.end())
            continue;
        for(Cosmos::PooledString flag : attrIter->second)
        {
            char group = ' ';
            if (strncmp ("Group:", flag.cString(), 6) == 0)
                if (sscanf (flag.cString(), "Group:%254s", &group) == 1)
                {
                    setGroupId(group);
                    return;
                }

        }
    }
}

namespace LTXC {
 const Core::Resource& GetDigitalResources(); // implementation in UTLSyncReference.cpp
}

//
// return true is the actors are exclusively digital pins which signals a TMU destination
bool XseriesEvent::isTMUDestination() const
{
    bool TMUDestination = getActorActions().empty() ? false : true;
    for(LTXC::Core::EventMessage::Action* action : getActorActions())
    {
        Core::ResourceCache rsrc = action->getResource();
        if (!GetDigitalResources().isInclusive(rsrc))
            TMUDestination = false;
    }
    return TMUDestination;
}

bool XseriesEvent::hasSysTrigLine(bool &generator, bool &actor) const
{
    actor = generator = false;
    const Core::Resource systrigResources("SYSTRIG");
    for(LTXC::Core::EventMessage::Action* action : getGeneratorActions())
    {
        Core::ResourceCache rsrc = action->getResource();
        rsrc &= systrigResources;
        if (rsrc.any())
            generator = true;
    }
    for(LTXC::Core::EventMessage::Action* action : getActorActions())
    {
        Core::ResourceCache rsrc = action->getResource();
        rsrc &= systrigResources;
        if (rsrc.any())
            actor = true;
    }
    return (actor | generator);
}

bool XseriesEvent::hasSyncLine(bool &generator, int &generatorCage, bool &actor, unsigned int &cageMask) const
{
    actor = generator = false;
    generatorCage = -1;
    cageMask = 0;
    const Core::Resource syncResources("SSBASYNC");
    for(LTXC::Core::EventMessage::Action* action : getGeneratorActions())
    {
        Core::ResourceCache rsrc = action->getResource();
        rsrc &= syncResources;
        if (rsrc.any())
        {
            if ((generatorCage = Xseries_SyncAllocator::getCageNumForResource(rsrc)) >= 0)
                generator = true;
        }
    }
    int numCage = Xseries_SyncAllocator::getNumCage();
    cageMask = getActorActions().empty() ? (0x1 << numCage)-1 : 0; // no destination pins means all cages
    for(LTXC::Core::EventMessage::Action* action : getActorActions())
    {
        Core::ResourceCache rsrc = action->getResource();
        rsrc &= syncResources;
        if (rsrc.any())
        {
            actor = true;
            int cageIdx = Xseries_SyncAllocator::getCageNumForResource(rsrc);
            if (cageIdx >= 0)
                cageMask |= 0x1 << cageIdx;
        }
    }
    return (actor | generator);
}

unsigned int XseriesEvent::getActorCageMask() const
{
    unsigned int rval = 0;
    const Core::Resource systrigResources("SYSTRIG");

    int numCage = Xseries_SyncAllocator::getNumCage();
    rval = getActorActions().empty() ? (0x1 << numCage)-1 : 0; // no destination pins means all cages
    for(Core::EventMessage::Action *action : getActorActions())
    {
        Core::ResourceCache rsrc = action->getResource();
        if (!systrigResources.hasIntersect(rsrc))
        {
            for (Core::RsrcItemIter rItr(rsrc); !rItr.atEnd(); ++rItr)
            {
                int cageIdx = Xseries_SyncAllocator::getCageNumForResource(*rItr);
                if (cageIdx >= 0)
                    rval |= 0x1 << cageIdx;
            }
        }
    }
    return rval;
}

unsigned int XseriesEvent::getGeneratorCageMask() const
{
    unsigned int rval = 0;
    const Core::Resource systrigResources("SYSTRIG");

    for(Core::EventMessage::Action *action : getGeneratorActions())
    {
        Core::ResourceCache rsrc = action->getResource();
        if (!systrigResources.hasIntersect(rsrc))
        {
            int cageIdx = Xseries_SyncAllocator::getCageNumForResource(rsrc);
            if (cageIdx >= 0)
                rval |= 0x1 << cageIdx;
        }
    }
    return rval;
}

//
// Populate the intents with corresponding actions
void XseriesEvent::createActions()
{
    setGlobalFlagFromIntents();
    setGroupIdFromIntents();
    const Core::EventMessage::IntentList& gList(getGenerationIntent());
    if (gList.size() > 1)
        COSMOS_THROW(Core::EventAllocationError, 
                     "XseriesEvent::createActions(): generator list size > 1", "");

    int genCage = -1;
    for (unsigned int j(0); j < gList.size(); ++j)
    {
        const Core::Resource rsrc = gList[j]->getResource();
        genCage = Xseries_SyncAllocator::getCageNumForResource(rsrc);
        addAction(new XseriesEvent::XseriesAction(*this, *(gList[j]), rsrc), false);
    }
    const Core::EventMessage::IntentList& aList(getActionIntent());
    for (unsigned int j(0); j < aList.size(); ++j)
    {
        const Core::Resource rsrc = aList[j]->getResource();
        for (Core::RsrcItemIter rItr(rsrc); !rItr.atEnd(); ++rItr)
        {
            int actorCage = Xseries_SyncAllocator::getCageNumForResource(*rItr);
            if (actorCage == -1 || genCage == -1 || genCage != actorCage)
            {
                setGlobalFlag(true);
                break;
            }
        }
        addAction(new XseriesEvent::XseriesAction(*this, *(aList[j]), rsrc), true);
    }
}

void XseriesEvent::configureActions()
{
}

//
// the event requires a backplane sync line if the global flag is set, or if
// another event in the same group has the global flag set.
bool XseriesEvent::requiresBackplaneSyncLine(bool checkGroup) const
{
    // if all the actor resources are digital pins (which signals a TMU destination), then do not
    // allocate a system backplane line. The TMU has its own special lines on the backplane.
    if (isTMUDestination())
        return false;

    bool rval = getGlobalFlag(); // if the global flag is set, we need a backplane sync line
                                 // if we are in a group, and any other message in our group 
                                 // has the global flag set, then we need a backplane sync line.
    // check for more than one cage
    unsigned int cageMask = getActorCageMask() | getGeneratorCageMask();
    if (isDependent())
    {
        const XseriesEvent& eMsg(*static_cast<const XseriesEvent *>(&getDependsOn()));
        cageMask |= (eMsg.getActorCageMask() | eMsg.getGeneratorCageMask());
    }
    int numBits = 0;
    while (cageMask > 0)
    {
        if (cageMask & 0x1)
            numBits++;
        cageMask >>= 1;
    }
    if (numBits > 1)
        rval = true;
    //
    // check for systrig, dut_sync
    bool actorSysTrig, generatorSysTrig, actorSync, generatorSync;
    unsigned int dummy = 0;
    int generatorCage = 0;
    if (hasSyncLine (generatorSync, generatorCage, actorSync, dummy) ||
        hasSysTrigLine (generatorSysTrig, actorSysTrig))
         rval = true;

    if (rval == false && isDependent())
    {
        const XseriesEvent& eMsg(*static_cast<const XseriesEvent *>(&getDependsOn()));
        rval = eMsg.requiresBackplaneSyncLine();
    }
    //
    // Check to see if this message is a member of a group and if so, check to see whether
    // any of the other messages within the group need a backplane sync line 
    if (rval == false && checkGroup &&  (_groupId != ' '))
    {
        const Core::EventFolder& folder = getFolder();
        const Core::EventFolder::MessageList& msgs(folder.getMessages());
        for (unsigned int i(0); i < msgs.size(); ++i)
        {
            if (msgs[i] == this)
                continue;
            // if this message is a member of the same group, check to see whether it
            // requires a backplane sync line.
            XseriesEvent& eMsg(*static_cast<XseriesEvent *>(msgs[i]));
            if (eMsg.getGroupId() == _groupId && eMsg.requiresBackplaneSyncLine(false))
            {
                rval = true;
                break;
            }
         }
    }
    return (rval);
}

bool XseriesEvent::GetEventLineUsage( bool& systemLine, int& generatorCageMask, int& actorCageMask)
{
    systemLine = requiresBackplaneSyncLine(true);
    generatorCageMask = getGeneratorCageMask();
    actorCageMask = getActorCageMask();
    return true;
}


void XseriesEvent::print(std::ostream &str) const
{
    Core::EventMessage::print(str);
}

std::string XseriesEvent::typeInfo() const
{
    std::string tName;
    if (_globalFlag) tName += "Global";
    tName += "Event";
    if (getHwId() >= 0) tName += std::to_string(getHwId());
    if (_groupId != ' ') tName += "-Grp"+_groupId;
    return tName;
}

void XseriesEvent::displayActs(std::ostream &str, const std::string &offs) const
{
    str <<offs<<"GroupId='"<<_groupId
        <<"', SysBPLine="<<getHwId()
        <<", Global="<<(_globalFlag?"true":"false")
        <<", ActorCageMask=0x"<<std::hex<<_allocatedActorCages<<std::dec
        <<", GenLine="<<_allocatedGeneratorCageLine.second
        << ":cage"<<_allocatedGeneratorCageLine.first;
    str<<std::endl;
    for(auto const &act : getActorActions()) {
        str<<" "<<offs<<"Act:HwId"<<act->getHwId()<<"=="<<act->getResource();
        for (Core::SlotRsrcIter sItr(act->getResource()); !sItr.atEnd(); ++sItr)
            str<<" S"<<sItr->getSlotId();
        str<<std::endl;
    }
}

void XseriesEvent::displayGens(std::ostream &str, const std::string &offs) const
{
    // Gen top level printed in actor section
    for(auto const &act : getGeneratorActions()) {
        str<<" "<<offs<<"Gen:HwId"<<act->getHwId()<<"=="<<act->getResource();
        for (Core::SlotRsrcIter sItr(act->getResource()); !sItr.atEnd(); ++sItr)
            str<<" S"<<sItr->getSlotId();
        str<<std::endl;
    }
}

//------------------------------------------------------------------
// The event handler
XseriesEventHandler::XseriesEventHandler() : allocator(NULL)
{
    allocator = Xseries_SyncAllocator::Instance(); // instantiate the allocator
}

XseriesEventHandler::~XseriesEventHandler() { }

void XseriesEventHandler::markOverFlowErr()
{
    // not supported
}

void XseriesEventHandler::initHw(Core::HWContext& hwc)
{
    // not supported
}

//-----------------------------------------------------------------------------------------
// Initialize the events in the event folder with actions
void XseriesEventHandler::allocateEvents(Core::EventFolder& folder)
{
    if (folder.isRegistered())
        COSMOS_THROW(Cosmos::RuntimeError,
                     "XseriesEventHandler::AllocateEvents folder is active", ("Folder:" + folder.getName()));

    // Delete existing actions
    const Core::EventFolder::MessageList& msgs(folder.getMessages());
    for (unsigned int i(0); i < msgs.size(); ++i)
        msgs[i]->clearForRebuild();

    // Create Actions Here
    for (unsigned int i(0); i < msgs.size(); ++i)
    {
        XseriesEvent& eMsg(*static_cast<XseriesEvent *>(msgs[i]));
        eMsg.createActions();
    }

    // For all Folder events, have the created actions perform the needed configuration.
    // NOP on Xseries
    for (unsigned int i(0); i < msgs.size(); ++i)
        msgs[i]->configureActions();

    // After all have configured, now check for validity. This may default undefined actions.
    bool hasErr(false);
    std::stringstream detail;
    for (unsigned int i(0); i < msgs.size(); ++i)
        hasErr |= msgs[i]->validateActions(detail);

    if (hasErr)
        COSMOS_USER_THROW(Core::EventAllocationError,
                          "XseriesEventHandler::AllocateEvents Allocation error.", detail.str());
}

//
// This message depends on another message. The two messages combined form the complete definition
// there should only be two types of dependent events. RF pin substitutions and pattern triggers
void XseriesEventHandler::registerDependentEvent(Core::HWContext& hwc, Core::EventFolder& folder, XseriesEvent& eMsg)
{
    const XseriesEvent &dependEventConst = dynamic_cast<const XseriesEvent &>(eMsg.getDependsOn());           // get the mama event
    XseriesEvent &dependEvent = const_cast<XseriesEvent &>(dependEventConst);           // get the mama event
    int allocatedBackplaneSyncLine = dependEvent.getHwId();    // system line allocated to the mama event
    unsigned int cage_mask = eMsg.getActorCageMask() | dependEvent.getActorCageMask();
    //
    // if we need a system line and we don't have one yet, allocate one
    if (eMsg.requiresBackplaneSyncLine() && (allocatedBackplaneSyncLine == -1) && (eMsg.getHwId() == -1))
    {
        allocatedBackplaneSyncLine = allocator->allocateSystemSyncLine(cage_mask);
        //
        // update the mama event with our new system sync line
        dependEvent.setHwId(allocatedBackplaneSyncLine); // store it in the mama message as well
        dependEvent.setAllocatedActorCages(cage_mask);
        for(Core::EventMessage::Action *action : dependEvent.getActorActions())
        {
            int previousAllocation = dynamic_cast<XseriesEvent::XseriesAction *>(action)->getHwId();
            if (previousAllocation != -1 && previousAllocation != allocatedBackplaneSyncLine)
            {
                // uh oh, we are changing a previous allocation.
                COSMOS_THROW(Core::EventAllocationError,
                             "XseriesEventHandler::registerDependentEvent changing an allocation when we shouldn't.", "");
            }
            dynamic_cast<XseriesEvent::XseriesAction *>(action)->setHwId(allocatedBackplaneSyncLine);
        }
    }
    //
    // update this event with the system backplane line either from the parent event or that we just allocated
    if (allocatedBackplaneSyncLine != -1)
    {
        eMsg.setHwId(allocatedBackplaneSyncLine);
        eMsg.setAllocatedActorCages(cage_mask);
        
        for(Core::EventMessage::Action *action : eMsg.getActorActions())
            dynamic_cast<XseriesEvent::XseriesAction *>(action)->setHwId(allocatedBackplaneSyncLine);        
    }
    else
    {
        releaseEvents (hwc, folder);
        COSMOS_THROW(Core::EventAllocationError,
                     "XseriesEventHandler::registerDependentEvent Ran out of available sync lines", "");
    }
    //
    // now allocate generator events and unallocated actor events
    // there should either be a previous allocation for the generator event in the mama message
    // or there should be a single generator action in this message. Anything else is an error
    std::pair<int,int> generatorCageLine = dependEvent.getAllocatedGeneratorCageLine();;
    for(Core::EventMessage::Action *actionIt : eMsg.getGeneratorActions())
    {
        XseriesEvent::XseriesAction *action = dynamic_cast<XseriesEvent::XseriesAction *>(actionIt);
        if (generatorCageLine != make_pair (-1,-1))
            COSMOS_THROW(Core::EventAllocationError, // should never happen
                         "XseriesEventHandler::registerDependentEvent generator sync line is already allocated", "");

        int cage = Xseries_SyncAllocator::getCageNumForResource(action->getResource());
        if (cage != -1)
            generatorCageLine = make_pair (cage, allocator->allocateCageSyncLine(cage));
    }
    //
    // Do the hardware writes necessary to set up the connection on the backplane
    if (allocatedBackplaneSyncLine != -1 && generatorCageLine.first != -1 && generatorCageLine.second != -1)
    {
        int numCage = Xseries_SyncAllocator::getNumCage();

        eMsg.setConnectionType( EV_SRCT_CAGE_TO_DEST);
        if (EVm_ConnCageToDestSync (generatorCageLine.first, generatorCageLine.second, 
                                    allocatedBackplaneSyncLine, makeArrayFromMask(cage_mask)) == false)
            COSMOS_THROW(Core::EventAllocationError,
                         "XseriesEventHandler::registerDependentEvent unable to set up backplane connection for sync resolver", "");
    }

    //
    // no system sync line means local cage line which matches the generator line.
    if (allocatedBackplaneSyncLine == -1)
    {
        if (generatorCageLine.second == -1)
            COSMOS_THROW(Core::EventAllocationError,
                         "XseriesEventHandler::registerDependentEvent generator line was not allocated", "");

        for(Core::EventMessage::Action *action : eMsg.getActorActions())
            dynamic_cast<XseriesEvent::XseriesAction *>(action)->setHwId(generatorCageLine.second);
    }
}

static const int *makeArrayFromMask(unsigned int mask)
{
    const int Size = 4;
    static int array[Size];

    for (int i = 0; i < Size; ++i)
    {
        array[i] = (mask & 0x1) ? 1 : -1;
        mask >>= 1;
    }

    return array;
}

//
// Allocate system sync lines for the event messages in the folder
void XseriesEventHandler::registerEvents(Core::HWContext& hwc, Core::EventFolder& folder)
{
    const Core::EventFolder::MessageList& msgs(folder.getMessages());
    int numCage = Xseries_SyncAllocator::getNumCage();

    //
    // Just to make life easier, do dependent messages in another function
    for (unsigned int i(0); i < msgs.size(); ++i)
    {
        XseriesEvent& eMsg(*static_cast<XseriesEvent *>(msgs[i]));
        eMsg.clearConnectionType();
        if (eMsg.isDependent())
            registerDependentEvent(hwc, folder, eMsg);
    }
    //
    // Allocate the system backplane lines on the messages that require them
    for (unsigned int i(0); i < msgs.size(); ++i)
    {
        XseriesEvent& eMsg(*static_cast<XseriesEvent *>(msgs[i]));
        if (eMsg.isDependent())
            continue;

        unsigned int cage_mask = eMsg.getActorCageMask();

        //
        //
        if (eMsg.requiresBackplaneSyncLine() && (eMsg.getHwId() == -1))
        {
            int allocatedBackplaneSyncLine = -1;
            // allocate the system backplane line and the cage backplane lines for
            // actors.
            allocatedBackplaneSyncLine = allocator->allocateSystemSyncLine(cage_mask);
            if (allocatedBackplaneSyncLine != -1)
            {
                eMsg.setHwId(allocatedBackplaneSyncLine);
                eMsg.setAllocatedActorCages(cage_mask);
                for(Core::EventMessage::Action * action : eMsg.getActorActions())
                   dynamic_cast<XseriesEvent::XseriesAction *>(action)->setHwId(allocatedBackplaneSyncLine);
            } else
            {
                releaseEvents(hwc, folder);
                COSMOS_THROW(Core::EventAllocationError,
                             "XseriesEventHandler::registerEvents Ran out of available sync lines", "");
            }
            bool actorSysTrig, generatorSysTrig, actorSync, generatorSync;
            eMsg.hasSysTrigLine (generatorSysTrig, actorSysTrig);
            unsigned int cageMask = 0;
            int generatorCage = 0;
            eMsg.hasSyncLine (generatorSync, generatorCage, actorSync, cageMask);

            if (actorSysTrig)
            {
                eMsg.setConnectionType( EV_SRCT_SYS_AS_DEST);
                EVm_ConnSysTrigAsDest (allocatedBackplaneSyncLine, EV_SYS_TRIG);
            }
            if (actorSync)
            {
                eMsg.setConnectionType(  EV_SRCT_DUT_AS_DEST);
                EVm_ConnDUTSyncAsDest (allocatedBackplaneSyncLine, makeArrayFromMask(cageMask));
            }
            else
            {
            }
            //
            // There should always be 1 generator action, but it doesn't hurt to check
            if (eMsg.getGeneratorActions().size() > 0)
            {
                XseriesEvent::XseriesAction *genAction = dynamic_cast<XseriesEvent::XseriesAction *>(eMsg.getGeneratorActions().front());
                if (generatorSysTrig)
                {
                    genAction->setHwId(allocatedBackplaneSyncLine); // the caller knows that it is a backplane line
                    EVm_ConnSysTrigAsSrc (allocatedBackplaneSyncLine, allocatedBackplaneSyncLine, makeArrayFromMask(cage_mask));
                    eMsg.setAllocatedGeneratorCageLine (make_pair(-1,-1));
                }
                else if (generatorSync)
                {
                    pair<int,int> generatorCageLine = make_pair (generatorCage, allocator->allocateCageSyncLine(generatorCage));
                    if (generatorCageLine.second != -1)
                    {
                        genAction->setHwId(0); // set to 0 to show it's allocated, this line won't be used
                        eMsg.setAllocatedGeneratorCageLine (generatorCageLine);
                        EVm_ConnDUTSyncAsSrc  (generatorCage, allocatedBackplaneSyncLine, makeArrayFromMask(cage_mask));
                    }
                }
                else
                {
                    // allocate a generator line if there is a generator action
                    int cage = Xseries_SyncAllocator::getCageNumForResource(genAction->getResource());
                    pair<int, int> generatorCageLine = make_pair(cage, allocator->allocateCageSyncLine(cage));
                    if (cage != -1 && generatorCageLine.second != -1)
                    {
                        genAction->setHwId(generatorCageLine.second);
                        eMsg.setAllocatedGeneratorCageLine(generatorCageLine);
                        if (EVm_ConnCageToDestSync(generatorCageLine.first, generatorCageLine.second,
                                                   allocatedBackplaneSyncLine, makeArrayFromMask(cage_mask)) == false)
                            COSMOS_THROW(Core::EventAllocationError,
                                         "XseriesEventHandler::registerEvents connection of cage sync lines failed", ""); // error
                    }
                }
            }
        }
    }
    //
    // Now allocate local lines for messages that do not require system lines
    for (unsigned int i(0); i < msgs.size(); ++i)
    {
        XseriesEvent& eMsg(*static_cast<XseriesEvent *>(msgs[i]));
        if (eMsg.isDependent() || (eMsg.getHwId() != -1)) // no system backplane line
            continue;

        // if all the actor resources are digital pins (which signals a TMU destination), then do not
        // allocate a local line. The TMU has its own special lines on the backplane.
        bool tmuTrigger = eMsg.isTMUDestination();

        int line = -1;
        for(Core::EventMessage::Action * action : eMsg.getGeneratorActions())
        {
            int cage = allocator->getCageNumForResource(action->getResource());
            int numCage = allocator->getNumCage();
            if ((cage >= 0) && (cage < numCage)) // No cage line necessary if source/destination is a dut board resource
            {
                line = -1;
                if (!tmuTrigger)
                {
                    line = allocator->allocateCageSyncLine(cage); 
                    if (line == -1)
                    {
                        releaseEvents(hwc, folder);
                        std::stringstream detail;
                        detail <<"Event["<<eMsg.getUid()<<"]:"<<eMsg.getName()
                               <<", Intent["<<action->getIntent().getName()<<"]:Gen=Event"
                               <<", Slot="<<action->getResource().getFirstResourceItem().getSlotId();
                        COSMOS_USER_THROW(Core::EventAlreadyAllocated,
                                          "XseriesEventHandler::registerEvents Event already allocated", detail.str());
                    }
                    else {
                        if(!_usedLines[cage*8+line]) { // SPR187795 - if SSBA_BP lines unused (initialized), disable SBBA from driving
                            _usedLines += cage*8+line;
                            EVm_DiscCageFromGlobalAndDestCage(cage, line, line, makeArrayFromMask(eMsg.getAllocatedActorCages()));
                        }
                        eMsg.setAllocatedGeneratorCageLine(make_pair(cage, line));
                    }
                }
                else
                    line = -2; // magic value for tmu triggers. 
                               // It's not a failure (-1) but we don't want it to be a valid sync line, either.
                dynamic_cast<XseriesEvent::XseriesAction *>(action)->setHwId(line);
            }
        }
        for(Core::EventMessage::Action *action : eMsg.getActorActions())
            dynamic_cast<XseriesEvent::XseriesAction *>(action)->setHwId(line);
    }

    Cosmos::Mutex::Lock lock(lcl_mu);
    lcl_activeFolders.insert(&folder);
}

//
// Deallocate the system sync lines for the event messages in the folder
void XseriesEventHandler::releaseEvents(Core::HWContext& hwc, Core::EventFolder& folder)
{
    const Core::EventFolder::MessageList& msgs(folder.getMessages());
    //
    // nothing is allocated, just init the whole sync bus
    for (unsigned int i(0); i < msgs.size(); ++i)
    {
        XseriesEvent& eMsg(*static_cast<XseriesEvent *>(msgs[i]));
        int connectionType = eMsg.getConnectionType();
        int allocatedSyncLine = eMsg.getHwId();
        int allocatedActorCageMask = eMsg.getAllocatedActorCages();
        pair<int, int> allocatedGeneratorCageLine = eMsg.getAllocatedGeneratorCageLine();
        if (connectionType & EV_SRCT_CAGE_TO_DEST)
        {
            // Disconnect SYS trig (SSBI CPU trig/detect) from global syncbus line.
            EVm_DiscSYSSyncLine (allocatedSyncLine, 0); 
        }
        if (connectionType & EV_SRCT_DUT_AS_DEST)
        {
            // Disconnect DUT sync from global syncbus line.
            EVm_DiscDUTSyncLine (allocatedSyncLine, makeArrayFromMask(allocatedActorCageMask));
        }
        if (!connectionType || (~(EV_SRCT_CAGE_TO_DEST | EV_SRCT_DUT_AS_DEST) & connectionType))
        {
            //
            // HW write to disconnect message
            const int Srccage_no_s =  (allocatedGeneratorCageLine.first >= 0) ? allocatedGeneratorCageLine.first : 0;
            const unsigned short Local_sync_line_s = (allocatedGeneratorCageLine.second >= 0) ? allocatedGeneratorCageLine.second : 0;
            const unsigned short Global_sync_line_s = (allocatedSyncLine >= 0) ? allocatedSyncLine : 0;
            EVm_DiscCageFromGlobalAndDestCage(Srccage_no_s, Local_sync_line_s, Global_sync_line_s, makeArrayFromMask(allocatedActorCageMask));
        }
    }
    //
    // Free up sync lines from allocator
    for (unsigned int i(0); i < msgs.size(); ++i)
    {
        XseriesEvent& eMsg(*static_cast<XseriesEvent *>(msgs[i]));
        int allocatedSyncLine = eMsg.getHwId();
        pair<int, int> allocatedGeneratorCageLine = eMsg.getAllocatedGeneratorCageLine();
        int allocatedActorCageMask = eMsg.getAllocatedActorCages();
        for (int cage = 0; (allocatedActorCageMask != 0); cage++, allocatedActorCageMask >>= 1)
            if (allocatedActorCageMask & 0x1)
                allocator->freeCageSyncLine(cage, allocatedSyncLine);
        allocator->freeCageSyncLine(allocatedGeneratorCageLine.first, allocatedGeneratorCageLine.second);
        allocator->freeSystemSyncLine(allocatedSyncLine);
        eMsg.setHwId(-1);
        for(LTXC::Core::EventMessage::Action* action : eMsg.getGeneratorActions())
            dynamic_cast<XseriesEvent::XseriesAction *>(action)->setHwId(-1);
        for(LTXC::Core::EventMessage::Action* action : eMsg.getActorActions())
            dynamic_cast<XseriesEvent::XseriesAction *>(action)->setHwId(-1);
    }

    Cosmos::Mutex::Lock lock(lcl_mu);
    lcl_activeFolders.erase(&folder);
}

//-----------------------------------------------------------------------------------------
// Create a new event message
Core::EventMessage* XseriesEventHandler::createMessage(Core::EventFolder& folder, const Cosmos::PooledString& msgName)
{
    Core::EventMessage *rval = new XseriesEvent(folder, msgName);
    return (rval);
}

void XseriesEventHandler::generateEvent(Core::HWContext& hwc, Core::EventMessage& msg)
{
    COSMOS_THROW(Cosmos::RuntimeError,
                 "XseriesEventHandler::generateEvent not supported on Xseries", "");
}

//-----------------------------------------------------------------------------------------
bool XseriesEventHandler::hasEventOccured(Core::HWContext& hwc, const Core::EventMessage& msg, bool rdClr)
{
    return (false); // NOP on Xseries
}

void XseriesEventHandler::clearHistory(Core::HWContext& hwc, Core::EventFolder& folder)
{
    // NOP on Xseries
}

//-----------------------------------------------------------------------------------------
void XseriesEventHandler::setCurrentTime(Core::EventTimeMark& tMark)
{
    // NOP on Xseries
}

void XseriesEventHandler::displayConfig(std::ostream& str)
{
    Xseries_SyncAllocator::Instance()->displayConfig(str);
    Cosmos::Mutex::Lock lock(lcl_mu);
    if (!lcl_activeFolders.empty()) str<<"ActiveFolders:"<<std::endl;
    for(auto folder : lcl_activeFolders) 
        folder->displayConfig(str);
}

void XseriesEventHandler::displayEvents(std::ostream& str)
{
    // NOP on Xseries
}

void XseriesEventHandler::displayErrors(std::ostream& str)
{
    // NOP on Xseries
}

//------------------------------------------------------------------


// ***************************************************************************************
//     Xseries_SyncAllocator class
//         This class tracks the usage of the Xseries sync lines on the backplane
// ***************************************************************************************

// Xseries has 8 backplane sync lines and 8 sync lines on each cages backplane
Xseries_SyncAllocator *Xseries_SyncAllocator::_instance = 0;    // static singleton pointer

Xseries_SyncAllocator::Xseries_SyncAllocator()
{
    freeAllSyncLines();
    EVm_InitSyncBus ();
}

Xseries_SyncAllocator::~Xseries_SyncAllocator()
{
}

// get pointer to singleton
Xseries_SyncAllocator* Xseries_SyncAllocator::Instance()
{
    if (_instance == NULL)
    {
        _instance = new Xseries_SyncAllocator();
    }
    return (_instance);
}

bool Xseries_SyncAllocator::noLinesAllocated()
{
    if (_availSystemSyncLines.count() < NUM_SYSTEM_SYNC_LINES)
        return false;
    for(std::bitset<NUM_CAGE_SYNC_LINES> cageMask : _availSyncLinesByCage)
        if (cageMask.count() < NUM_CAGE_SYNC_LINES)
            return false;
    return true;
}

int Xseries_SyncAllocator::allocateSystemSyncLine(unsigned int cages, int requested_line)
{
    int sync_line = -1;
    if (requested_line != -1)
    {
        if (_availSystemSyncLines[requested_line] && lineAvailableOnCages(requested_line, cages))
            sync_line = requested_line;
    }
    else
        sync_line = getNextFreeSystemSyncLine(cages);

    if (sync_line != -1)
    {
        _availSystemSyncLines[sync_line] = 0;
        for (int cage = 0; cage < _availSyncLinesByCage.size(); cage++)
            if (cages & (0x1 << cage))
                _availSyncLinesByCage[cage][sync_line] = false;
    }
    return (sync_line);
}

int Xseries_SyncAllocator::allocateCageSyncLine(int cage, int requested_line)
{
    int rval = -1;
    if ((cage >= 0) && (cage < getNumCage()))
    {
        if (requested_line != -1)
        {
            if (_availSyncLinesByCage[cage][requested_line])
            {
                _availSyncLinesByCage[cage][requested_line] = false;
                rval = requested_line;
            }
        } else
        {
            int line = getNextFreeCageSyncLine(cage);
            if (line != -1)
            {
                _availSyncLinesByCage[cage][line] = false;
                rval = line;
            }
        }
    }
    return (rval);
}

void Xseries_SyncAllocator::freeSystemSyncLine(int sync_line)
{
  if (sync_line >= 0)
    _availSystemSyncLines[sync_line] = true;
}

bool Xseries_SyncAllocator::freeCageSyncLine(int cage, int syncLine)
{
    bool status = true;
    if ((cage >= 0) && (cage < getNumCage()) && (syncLine >= 0))
        _availSyncLinesByCage[cage][syncLine] = true;
    else
        status = false;
    return (status);
}

void Xseries_SyncAllocator::freeAllSyncLines()
{
    const unsigned int CAGE_LINES_MASK = (0x1 << NUM_CAGE_SYNC_LINES) - 1;
    const unsigned int SYSTEM_LINES_MASK = (0x1 << NUM_SYSTEM_SYNC_LINES) - 1;
    _availSyncLinesByCage.clear();
    int numCage = getNumCage();
    for (int i = 0; i < numCage; i++)
        _availSyncLinesByCage.push_back(std::bitset<NUM_CAGE_SYNC_LINES>(CAGE_LINES_MASK));
    _availSystemSyncLines = SYSTEM_LINES_MASK;
}


int Xseries_SyncAllocator::getNextFreeSystemSyncLine(unsigned int cages)
{
    for (int i = 0; i < NUM_SYSTEM_SYNC_LINES; i++)
        if (_availSystemSyncLines[i] && lineAvailableOnCages(i, cages))
            return (i);
    return (-1);
}

bool Xseries_SyncAllocator::lineAvailableOnCages(int line, unsigned int cages)
{
    for (int cage = 0; cage < _availSyncLinesByCage.size(); cage++)
        if ((cages & (0x1 << cage)) && _availSyncLinesByCage[cage][line] == false)
            return false;
    return true;
}

// returns the next available sync line, but does not allocate it
int Xseries_SyncAllocator::getNextFreeCageSyncLine(int cage)
{
    if ((cage >= 0) && (cage < getNumCage()))
    {
        // prefer lines whose system counterparts are already allocated. This saves the cage lines whose
        // system counterparts are free for situations where they have to match
        for (int i = 0; i < NUM_CAGE_SYNC_LINES; i++)
            if (_availSystemSyncLines[i] == false && _availSyncLinesByCage[cage][i])
                return (i);

        // check for free cage lines
        for (int i = 0; i < NUM_CAGE_SYNC_LINES; i++)
            if (_availSyncLinesByCage[cage][i])
                return (i);
    }
    return (-1);
}

int Xseries_SyncAllocator::getNumCage()
{
    return LTXC::Core::TesterBusIf().getUserSystemTranslator().getMaxPhysicalCages();
}

int Xseries_SyncAllocator::getCageNumForResource(const Core::Resource& resource)
{
    LTXC::Core::TesterBus::UserSystemTranslator const& translator(LTXC::Core::TesterBusIf().getUserSystemTranslator());
    int slot = resource.getSlotId();
    int cage = -1;
    LTXC::Core::TesterBusIf().getUserSystemTranslator().systemSlot2physicalCageSlot(slot, cage);

    if (cage == -1 || cage > 3) {
        Core::Resource ksAwg("KS_PXI_M9336A");
        if (resource.hasIntersect(ksAwg))
           cage = 0;
    }
    return (cage);
}

void Xseries_SyncAllocator::displayConfig(std::ostream &str) const
{
    Cosmos::BitMask usedSys;
    for(int i(NUM_SYSTEM_SYNC_LINES); --i >= 0; )
        if (!_availSystemSyncLines[i]) usedSys += i;
    int numCages(getNumCage());
    str<<"XseriesSyncs:"
       <<" NumSysLines:"<<NUM_SYSTEM_SYNC_LINES
       <<", used="<<usedSys.numBits();
    if (usedSys.any())
        str<<", lines="<<usedSys;
    str<<", numCages="<<numCages
       <<std::endl;
    const char *sep=" ";
    for(int cage(0); cage < numCages; ++cage, sep=",") {
        Cosmos::BitMask usedCage;
        for(int i(NUM_CAGE_SYNC_LINES); --i >= 0; )
            if (!_availSyncLinesByCage[cage][i]) usedCage += i;
        if (usedCage.any()) 
            str<<sep<<" Cage"<<cage<<": "<<usedCage.numBits()<<" ("<<usedCage<<")";
        else
            str<<sep<<" Cage"<<cage<<" notActive";
    }
    str<<std::endl;
}
