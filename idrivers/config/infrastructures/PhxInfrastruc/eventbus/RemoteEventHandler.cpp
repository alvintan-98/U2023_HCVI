/*************************************************************************\
* (c) Copyright 2010-2023, Cohu Inc, unpublished work.                    *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  All use, disclosure, and/or           *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Cohu.  All Rights Reserved.                                        *
\*************************************************************************/
#include "RemoteEventHandler.h" // Assure can compile standalone.
#include "cosmlib/thread_support/ThreadTagger.h"
#include "cap/worker/capconnect/RootNavigator.h"
#include "testerbus/manager/InstanceTable.h"
#include "testerbus/manager/InstrumentTable.h"
#include "testerbus/resource/SegmentRsrcIter.h"
#include "testerbus/resource/SlotRsrcIter.h"
#include "instrument_generic/generic/Instrument.h"
#include "instrument_generic/generic/InstrumentBusSM.h"

#include <iomanip>
#include <sys/time.h>

using namespace LTXC;
using Phoenix::RemoteEventHandler;

//-----------------------------------------------------------------------------------
namespace {
    //-------------------------------------------------------------------------------------
    Cosmos::Token _tName     ("Name");   // Generic tokens
    Cosmos::Token _tSelect   ("Select");
    Cosmos::Token _tUid      ("Uid");
    Cosmos::Token _tDisplay  ("Display");
    Cosmos::Token _tValue    ("Value");
    Cosmos::Token _tAtParse  ("AttrParse");

    Cosmos::Token _evFolderPath("CAP.TesterBus.Event.Folder");
    Cosmos::Token _evIntentPath("CAP.TesterBus.Event.Intent");

    Cosmos::Token _ftAddMsg   ("AddMessage"); // EventFolder tokens
    Cosmos::Token _ftAllocate ("Allocate");
    Cosmos::Token _ftClrHist  ("ClearHistory");
    Cosmos::Token _ftCreate   ("Create");
    Cosmos::Token _ftRegister ("Register");
    Cosmos::Token _ftRelease  ("Release");
    Cosmos::Token _ftMessage  ("Message");
    Cosmos::Token _ftGetMsgHId("MsgHwId");
    Cosmos::Token _ftDelete   ("DeleteFolder"); // FIXME
    Cosmos::Token _ftDelAllMsg("DeleteAllMsgs"); // FIXME

    Cosmos::Token _mtGenerate("Generate");     // EventMessage tokens
    Cosmos::Token _mtTypInfo ("TypeInfo");
    Cosmos::Token _mtIsRecrd ("IsRecorded");
    Cosmos::Token _mtGetHwId ("EventId");
    Cosmos::Token _mtDependOn("DependOn");
    Cosmos::Token _mtActIntnt("Action");
    Cosmos::Token _mtGenIntnt("Generation");
    Cosmos::Token _mtHasOccrd("HasOccurred");
    Cosmos::Token _mtReadClr ("ReadClear");
    Cosmos::Token _mtHasOccHw("HasOccurredHw");
    Cosmos::Token _mtClrIntnt("ClearIntent");
	Cosmos::Token _mtActInfo ("ActionInfo");

    Cosmos::Token _mtDispOffs("DisplayOffs");
    Cosmos::Token _mtDispActs("DisplayActs");
    Cosmos::Token _mtDispGens("DisplayGens");
    Cosmos::Token _mtDelete  ("DeleteMessage");// FIXME

    Cosmos::Token _atSyncStat("Event.SyncState");    // Event Manager tokens
    Cosmos::Token _atDispCfg ("Event.DisplayConfig");
    Cosmos::Token _atDispEvt ("Event.DisplayEvents");
    Cosmos::Token _atDispErr ("Event.DisplayErrors");

    Cosmos::Token _rtSetRsrcName("CAP.TesterBus.Resource.Name");
    Cosmos::Token _rtParseRsrcName("CAP.TesterBus.Resource.Parse");
    Cosmos::Token _rtRsrcRegBus("CAP.TesterBus.Resource.RegisterBus");
    Cosmos::Token _rtRBusRsrcId("CAP.TesterBus.RegisterBus.RsrcGroup");
    Cosmos::Token _rtMakeName("CAP.TesterBus.Resource.MakeName");
    Cosmos::Token _rtGrowName("CAP.TesterBus.Resource.GrowName");    
    
    //-------------------------------------------------------------------------------------
    //-------------------------------------------------------------------------------------
    class RehRoot {
        Cosmos::Mutex            _srvMu; // Lock for the serverCap to assure only 1 thread talks at a given time from this process.
        Cosmos::CapArea::Pointer _svrCap;
        Cosmos::ManagedObjectMap<int,Cosmos::CapArea> _fldrCaps;
        std::map<int, std::string> _segRsrcIdName; // [segId] RsrcIdName

        RehRoot() {}
        ~RehRoot() {}
    public:
        static RehRoot &get() {
            static RehRoot *self(new RehRoot); // Compiler assures one time thread-safe instantiation.
            return *self;
        }
        
        Cosmos::Mutex &mutex() { return _srvMu; }

        Cosmos::CapArea &getServerHandle() {
            Cosmos::ThreadTagger()<<_svrCap.get()<<"RemoteEventHandler::getServerHandle"<<std::endl;
            if (!_svrCap.valid()) {
                Cosmos::Mutex::Lock lock(_srvMu);
                // If running from Unison, UTLDriverManager has already established our leader.
                _svrCap = Cosmos::CapConnect::RootNavigator::accessSessionLeader();
                bool doPrint(true);
                if (_svrCap.valid()) {
                    std::string pname;
                    _svrCap->getS("CAP.RootNavigator.Server.Name", pname);
                    if (pname.substr(0,7) != "cmiServ")
                        _svrCap = 0; // Not the correct leader, do local lookup for cmiServer/cmiService
                    else doPrint = false;
                    Cosmos::ThreadTagger()<<_svrCap.get()<<"RemoteEventHandler::SessionLeader procName="<<pname<<std::endl;
                }
                if (!_svrCap.valid())                
                    _svrCap = Cosmos::CapArea::rootArea("cmiServer","",false);
                if (!_svrCap.valid())
                    _svrCap = Cosmos::CapArea::rootArea("cmiService","",false);
                if (!_svrCap.valid())
                    COSMOS_THROW(Cosmos::RuntimeError, 
                                 "RemoteEventHandler: Cannot connect to cmiServer process.","");
                if (doPrint) {
                    std::string pname;
                    _svrCap->getS("CAP.RootNavigator.Server.Name", pname);
                    Cosmos::ThreadTagger()<<_svrCap.get()<<"RemoteEventHandler::SessionLeader procName="<<pname<<std::endl;
                }

                _svrCap->setAreaName("TesterBus");
                
                // Build server [SegId] RsrcId name table.
                Core::Resource allRsrcs(Core::AllSystemResources);
                std::string slotRsrc;
                Cosmos::CapArea::Pointer rsrcCap(_svrCap->getArea("Resource"));
                for(Core::SlotRsrcIter slotItr(allRsrcs); !slotItr.atEnd(); ++slotItr) {
                    slotRsrc="Slot"+std::to_string(slotItr.getSlotId());
                    rsrcCap->setS("Name", slotRsrc);
                    std::vector<int> sbIds;
                    Cosmos::CapArea::Pointer siCap(rsrcCap->getArea("SegmentRsrcIter"));
                    while(true) {
                        bool atEnd;
                        siCap->getB("AtEnd", atEnd);
                        if (atEnd) break;
                        Cosmos::CapArea::Pointer rbCap(siCap->getArea("RegisterBus"));
                        int id;
                        rbCap->getI("Id",id);
                        sbIds.push_back(id);
                        siCap->invoke("IncNext");
                    }
                    unsigned sIdx(0);
                    Core::Resource lclRsrc(slotRsrc);
                    for(Core::SegmentRsrcIter segItr(lclRsrc); !segItr.atEnd(); ++segItr, ++sIdx) {
                        if (sIdx >= sbIds.size()) break;
                        const Core::ResourceItem &rItm(segItr.getFirstResourceItem());
                        _segRsrcIdName[rItm.getRegisterBus().getUid()] = "SegmentBus"+std::to_string(sbIds[sIdx]);
                    }
                }

                // Send our CurrInstanceResources to server as: InstanceGroup# 
                Core::Resource instanceRsrcs(Core::TesterBus::CurrInstanceResources); 
                Cosmos::CapArea::Pointer tmpCap(_svrCap->getArea("Resource"));
                std::string rsrcStr;
                for(Core::SegmentRsrcIter segItr(instanceRsrcs); !segItr.atEnd(); ++segItr) {
                    if (!rsrcStr.empty()) rsrcStr+='+';
                    rsrcStr+=_segRsrcIdName[segItr.currRegisterBus()->getUid()];
                }
                tmpCap->cacheS(_rtParseRsrcName, rsrcStr);
                int id(Core::TesterBus::InstanceTable::Reference().getInstanceId());
                std::string insGrpName("InstanceGroup"+std::to_string(id));
                tmpCap->cacheS(_rtMakeName,insGrpName); // Create our instance GroupName.
                tmpCap->cacheS(_rtGrowName,Core::TesterBus::AllInstancesResource); // Grow Server AllInstances group.
                tmpCap->setS(_rtSetRsrcName,insGrpName); // Leave context with only this instance resources selected.
            }
            return *_svrCap.get();
        }

        Cosmos::CapArea *getFolderHandle(const Core::EventFolder &fldr, bool mustExist = true) {
            Cosmos::CapArea *fCap(_fldrCaps.find(fldr.getUid()));
            if (!fCap && mustExist)
                COSMOS_THROW(Cosmos::RuntimeError,
                             "RemoteEventHandler: Folder not established on server.", ("Folder="+fldr.getName()));
            return fCap;
        }

        void saveFolderHandle(const Core::EventFolder &fldr, Cosmos::CapArea *fCap) {
            _fldrCaps.insert(fldr.getUid(), fCap);
        }

        const Core::Resource &getActiveRsrcs(bool rebuild = false) {
            static Core::Resource activeRsrcs; // FIXME must trigger rebuild on AdapterBoard change.  How to do this??
            if (activeRsrcs.empty() || rebuild) {
                activeRsrcs  = Core::Resource(Core::allPins); // Select all user pins.
                activeRsrcs += Core::Resource("RF_CONFIGURED"); // RF_Configured are not directly in the AdapterBoard (IE AWG/DIG rsrcs).
                activeRsrcs += Core::Resource("GLOBAL_CONTROL"); // These are global resources which will never be part of user AdapterBoard definiton (IE TopHat(e.g., UCST) rsrcs)
            }
            return activeRsrcs;  //  Return all active rsrcs.  Sitemask will knock out the non-selected sited resources.
        }

        void setSiteSegResource(Cosmos::CapArea &cap) {
            std::string rsrcStr;
            for(Core::SegmentRsrcIter segItr(getActiveRsrcs()); !segItr.atEnd(); ++segItr) {
                if (!rsrcStr.empty()) rsrcStr+='+';
                rsrcStr+=_segRsrcIdName[segItr.currRegisterBus()->getUid()];
            }
            cap.cacheS(_rtParseRsrcName, rsrcStr);
        }

        RehRoot(const RehRoot&) = delete; // No copies 
        RehRoot &operator=(const RehRoot&) = delete; // No assignment
    };
    //-------------------------------------------------------------------------------------
    //-------------------------------------------------------------------------------------
    class RemEvMsg : public Core::EventMessage {
        Cosmos::CapArea::Pointer _myCap; // Our connection to the message on the server.
        const RemEvMsg *_dependsOn; 
        std::string     _typName; // Typename is retrieved in allocation process.
        unsigned        _svrUid;  // Uid of server message.

        // Status flags to indicate if message re-allocation on server is needed.
        unsigned _numIntents; // Num server allocated intents (Actor and Generators)

        int      _assignedId;
        // registration retrieval request for efficiency.
        bool   _needHwId; // ID needs retrieval after registration.
        bool _needActIds; // Action IDs need retrieval after registration.

    public:
        RemEvMsg(Core::EventFolder &par, const Cosmos::PooledString &nam):
            EventMessage(par, nam), 
            _dependsOn(0), _svrUid(0), _numIntents(0), 
            _assignedId(-2), _needHwId(false), _needActIds(false) { 
        }
        ~RemEvMsg() {
        }

        void setSvrInfo(Cosmos::CapArea::Pointer, int);
        void setType(const std::string &typ)       { _typName = typ; }
        void setHwId(int id)                       { _assignedId = id; }
        void setNeedActionIds()                    { _needActIds = true; }

        Cosmos::CapArea &getCap() const; // Our connection to the message on the server.
        Cosmos::CapArea::Pointer getCapP() const { return _myCap; }
        unsigned      getSvrUid() const { return _svrUid; }
        std::string    typeInfo() const { return _typName; }
        int          assignedId() const { return _assignedId; }

        int             getHwId() const;
        bool    needIdRetrieval() const { return _needHwId || _needActIds; }
        bool      needActionIds() const { return _needActIds; }

        bool        isDependent() const { return _dependsOn != 0; }
        bool      isDependValid() const;

        void stuffAction(Action *act, bool typ) { Core::EventMessage::addAction(act, typ); }

        const Core::EventMessage& getDependsOn() const;
        void dependOn(const Core::EventMessage&);
        void clearDependOn();

        bool intentNeedsRebuild() const;
        void clearForRebuild();
        void clearActions();

        void displayActs(std::ostream&, const std::string&) const;
        void displayGens(std::ostream&, const std::string&) const;

        //------------------------------------------------------------
        // Baseclass impl ok
        //virtual void clearForRebuild();
        //virtual void clearHistory();
        //virtual bool hasOccured() const;
        //virtual Core::EventTimeMark lastOccurance() const;
        //virtual int lastOccuranceIndex() const;
        //virtual int recordEvent(double);
        //virtual bool isCpuGenerated() const;
        //virtual void print(std::ostream &str) const;

        //------------------------------------------------------------
        // Not valid on remoteEvent.  These should only be called on the server side.
        void addAction(Action*, bool);
        void configureActions();
        bool validateActions(std::ostream&);

        bool processIntent(const Core::EventMessage::Intent*, Cosmos::CapArea&);

        //------------------------------------------------------------
        RemEvMsg(const RemEvMsg&) = delete; // No copies
        RemEvMsg &operator=(const RemEvMsg&) = delete; // No assignment
    };

    const Core::ResourceId &parseRsrcIdStr(const std::string str) {
        int relIndx = 0; // Parse out the relIndex in the string. 
        char c;
        const char *ptr(str.c_str());
        while(((c = *ptr++) != 0) && (c != '['));
        if (c == '[') {
            while(((c = *ptr++) != 0) && isdigit(c)) {
                relIndx *= 10;
                relIndx += c - '0';
            }
        }

        Core::Resource tstRsrc(str); // Let resource system process first.
        const Core::ResourceItem &rItm(tstRsrc.getFirstResourceItem());
        if (rItm.getInstrRelativeId() == relIndx) { // Index matches.  Must be correct item.
            if (rItm.getRegisterBus().getRsrcId().getMask()[rItm.getRsrcNum()])
                return rItm.getRegisterBus().getRsrcId();
            else 
                return rItm.getInstrInfo().getRsrcId();
        }
        // Need to grab the instrument relative Id from the resourceManager.
        Core::ResourceManager &rMgr(Core::ResourceManager::Reference());
        int hwRsrcNum(rItm.getInstrument().getBaseRsrc() + relIndx);
        const Core::ResourceItem &hItm(rMgr.getResourceItem(hwRsrcNum));
        if (hItm.getRegisterBus().getRsrcId().getMask()[hItm.getRsrcNum()])
            return hItm.getRegisterBus().getRsrcId();
        else 
            return hItm.getInstrInfo().getRsrcId();
    }

    class RemEvAction : public Core::EventMessage::Action {
        RemEvMsg  &_parent;
        int  _assignedId;
    public:
        RemEvAction(const Core::EventMessage::Intent &utt, const Core::Resource &rsrc, RemEvMsg &par):
            Action(utt, rsrc), _parent(par), _assignedId(-2) {
        }
        ~RemEvAction() {
        }

        const RemEvMsg &getMessage() const { return _parent; }
        void setHwId(int id) { _assignedId = id; }
        int assignedId() const { return _assignedId; }

        int getHwId() const;

        //------------------------------------------------------------
        // These all issue exception on usage.  They should never be used on the local instance.
        void   setup(Core::HWContext&); 
        void  re_arm(Core::HWContext&);
        void release(Core::HWContext&);
        void describeMapping(std::ostream&) const;
        //------------------------------------------------------------
        RemEvAction(const RemEvAction&) = delete; // No copies
        RemEvAction &operator=(const RemEvAction&) = delete; // No assignment
    };
}

//-----------------------------------------------------------------------------------
RemoteEventHandler::RemoteEventHandler():
    _instanceId(Core::TesterBus::InstanceTable::Reference().getInstanceId())
{
    struct timeval tv;
    gettimeofday(&tv,0);
    _procTodRef = tv.tv_sec;

    auto iTbl(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstruments());
    for(auto item : iTbl)  
        if (item != 0) { // Get event capability from all instruments.  Some could be mapped.
            const Core::EventLink::CapabilitySet &cSet(item->getInstrument().getBus().getEventLink().getCapabilities());
            if (!cSet.empty())  // Only register if not empty.
                _sysCaps.push_back(InstrCapability(&item->getInstrInfo(), &cSet));
        }
}

RemoteEventHandler::~RemoteEventHandler()
{
}

RemoteEventHandler &RemoteEventHandler::getHandler()
{
    static RemoteEventHandler *self(new RemoteEventHandler()); // Compiler assure one time thread-safe instantiation.
    return *self;
}

//----------------------------------------------------------------------------
RemoteEventHandler::CapLocker::CapLocker():
    _lock(RehRoot::get().mutex(), false)
{
}

RemoteEventHandler::CapLocker::~CapLocker()
{
}

Cosmos::CapArea &RemoteEventHandler::CapLocker::getCap()
{
    _lock.lock();
    return RehRoot::get().getServerHandle();
}

//----------------------------------------------------------------------------
const Core::TesterBus::EventHandler::SystemCapabilities &RemoteEventHandler::getSystemCapabilities() const
{
    return _sysCaps; 
}

void RemoteEventHandler::setCurrentTime(Core::EventTimeMark &tMark)
{
    struct timeval tv;
    gettimeofday(&tv,0);
    double currT((tv.tv_sec - _procTodRef) + (tv.tv_usec * 1e-6));
    tMark.setTime(currT);
}

void RemoteEventHandler::initHw(Core::HWContext &hwc)
{
    // Do nothing in remote node.  Only used on server.
}

Core::EventMessage *RemoteEventHandler::createMessage(Core::EventFolder &folder, const Cosmos::PooledString &msgName)
{
    return new RemEvMsg(folder, msgName);
}

//-----------------------------------------------------------------------------------------
//-----------------------------------------------------------------------------------------
// Primary communication interface to handler.
//  EventFolder allocateEvents is expected to only occur occasionally.  
//  Typically once per folder. 
void RemoteEventHandler::allocateEvents(Core::EventFolder &folder)
{
    // We only get here if the folder see it is not up-to-date.
    // Allocation is typically only performed once per folder creation.
    //  RF Folders since they are build dynamically can see the Intent add resources as
    //  the setup changes but this stops once the intents are all grown to full size.

    if (folder.isRegistered())
        COSMOS_THROW(Cosmos::RuntimeError, 
                     "EvsEventHandler::AllocateEvents folder is active", ("Folder:"+folder.getName()));

    RehRoot &rRoot(RehRoot::get());
    bool newFolder(false);
    Cosmos::Mutex::Lock lock(rRoot.mutex());
    Cosmos::CapArea::Pointer fCap(rRoot.getFolderHandle(folder, false));
    if (!fCap.valid()) { // Need to create folder on the server.
        newFolder = true; // New folder, need to fully build it on the server.
        Cosmos::CapArea &svrCap(rRoot.getServerHandle());
        fCap = svrCap.getArea(_evFolderPath);
        std::string fName("MIU"+std::to_string(_instanceId));
        if (!folder.getName().empty()) fName += "_" + folder.getName();
        fName += "_Uid"+std::to_string(folder.getUid());
        fCap->setS(_ftCreate, fName);
        rRoot.saveFolderHandle(folder, fCap.get());
    }
    rRoot.setSiteSegResource(*fCap.get());

    // For all Folder events, clear out for rebuild.
    bool checkRebuild(false);
    const Core::EventFolder::MessageList &msgs(folder.getMessages());
    for(unsigned i(0); i < msgs.size(); ++i) {
        RemEvMsg *rMsg(static_cast<RemEvMsg*>(msgs[i]));
        checkRebuild |= rMsg->intentNeedsRebuild();
        rMsg->clearActions();
    }
    if (!newFolder && checkRebuild) {
        bool fullRebuild(false); // Check server folder for message mis-match.
        Cosmos::ArrayOfInt iarr;
        fCap->getIarray(_ftMessage, iarr, 0,0); // Get message UID's from server side
        if (iarr.size() > (int)msgs.size()) fullRebuild = true; // More messages on server == force full rebuild
        else {
            int numNewMsgs(0);
            for(unsigned i(0); i < msgs.size(); ++i) { // Check message UID's to find new / mismatch id's.
                RemEvMsg *rMsg(static_cast<RemEvMsg*>(msgs[i]));
                unsigned svrId(rMsg->getSvrUid());
                if (svrId == 0) numNewMsgs++; 
                else {
                    bool foundMsg(false);
                    for(int j(0); j<iarr.size(); ++j) 
                        if (iarr[j] == (int)svrId) {
                            foundMsg = true;
                            break;
                        }
                    if (!foundMsg) {
                        fullRebuild = true;  // Mismatch in ID's == need full rebuild.
                        break;
                    }
                }
            }
            if ((numNewMsgs + iarr.size()) != (int)msgs.size())
                fullRebuild = true;  // Mismatch in size == need full rebuild.
        }
        if (fullRebuild) { // Server has message mis-match.  
            for(unsigned i(0); i < msgs.size(); ++i) { 
                RemEvMsg *rMsg(static_cast<RemEvMsg*>(msgs[i]));
                rMsg->setSvrInfo(0,0); // Release message cap area and clear ID.
            }
            fCap->invoke(_ftDelAllMsg); // Delete all folder messages on server.
        }
    }

    { // Update the messages in the server folder.
        Cosmos::CapArea::Pointer iCap;
        for(unsigned i(0); i < msgs.size(); ++i) {
            RemEvMsg *rMsg(static_cast<RemEvMsg*>(msgs[i]));
            if (rMsg->getSvrUid() == 0) { // New message, create server version.
                fCap->setS(_tSelect, std::string(rMsg->getName())); // Cannot cache across getarea.
                Cosmos::CapArea::Pointer mCap(fCap->getArea(_ftAddMsg));
                int msgUid;
                mCap->getI(_tUid, msgUid);
                rMsg->setSvrInfo(mCap,msgUid);
            }
            else if (rMsg->intentNeedsRebuild()) { // Existing message, see if intent needs update.
                rMsg->getCap().invoke(_mtClrIntnt); // Clear all current intent on server.
            }
            else continue; // No intent change, server version is ok. Continue to next message.
           
            if (!iCap.valid())
                iCap = fCap->getArea(_evIntentPath);

            for(auto intent : rMsg->getActionIntent()) 
                if(rMsg->processIntent(intent, *iCap.get()))
                    rMsg->getCap().setArea(_mtActIntnt, iCap);

            for(auto intent : rMsg->getGenerationIntent()) 
                if (rMsg->processIntent(intent, *iCap.get()))
                    rMsg->getCap().setArea(_mtGenIntnt, iCap);
        }
    }
    fCap->invoke(_ftAllocate); // Messages & intent all updated. Trigger allocation.
    // Walk thru server messages and make matching RemEvActions for all server folder actions.
    for(unsigned i(0); i < msgs.size(); ++i) {
        RemEvMsg *rMsg(static_cast<RemEvMsg*>(msgs[i]));
        Cosmos::ArrayOfString actions;
        unsigned typReqId = rMsg->getCap().requestS(_mtTypInfo);
        unsigned hwReqId  = rMsg->getCap().requestI(_mtGetHwId);
        unsigned recReqId = rMsg->getCap().requestB(_mtIsRecrd);
        rMsg->getCap().getSarray(_mtActInfo,actions,0,0);
        std::string tInfo;
        bool isRec;
        int hwId;
        rMsg->getCap().retrieveS(typReqId,tInfo);
        rMsg->getCap().retrieveI(hwReqId,hwId);
        rMsg->getCap().retrieveB(recReqId,isRec);
        rMsg->setType(tInfo);
        rMsg->setHwId(hwId < 0 ? -2 : hwId); // -2 means getHwId after registration will trigger retrieval.
        rMsg->setRecordMode(isRec);

        bool isAct(false);
        const Core::EventMessage::Intent *utt(0);
        for(int j(0); j<actions.size(); ++j) {
            const std::string &str(actions[j]);
            unsigned sz(str.size());
            if ((sz > 2) && (str[1] == ':')) {
                Cosmos::PooledString actName(str.substr(2,sz-2).c_str());
                isAct = (str[0] == 'A');
                auto const &ilist(isAct ? rMsg->getActionIntent() : rMsg->getGenerationIntent());
                utt = 0;
                for(auto it : ilist) 
                    if (it->getName() == actName) {
                        utt = it;
                        break;
                    }
                continue;
            }
            if (!utt) break;
            // Must be a resource to get here.  See if single segment or group.
            Core::Resource actRsrc;
            size_t nend(str.find_first_of('+'));
            if (nend == std::string::npos) 
                actRsrc = parseRsrcIdStr(str);
            else
                for(size_t nhead(0); nhead != std::string::npos; ) {
                    size_t len = (nend == std::string::npos) ? str.size() - nhead : nend - nhead;
                    if (!nhead) actRsrc  = parseRsrcIdStr(str.substr(nhead,len));
                    else        actRsrc |= parseRsrcIdStr(str.substr(nhead,len));
                    if (nend == std::string::npos) nhead = nend;
                    else {
                        nhead = nend+1;
                        nend = str.find_first_of('+',nhead);
                    }
                }
            Core::Resource preRsrc(actRsrc);
            actRsrc &= utt->getResource(); // Add action to the message.
            //if (actRsrc.empty()) std::cout<<" EmptyRsrc: "<<str<<" actRsrc="<<preRsrc<<std::endl;
            rMsg->stuffAction(new RemEvAction(*utt, actRsrc, *rMsg), isAct);
        }
    }
}

//-----------------------------------------------------------------------------------------
void RemoteEventHandler::reportFolderDeletion(Core::EventFolder &folder)
{
    RehRoot &rRoot(RehRoot::get());
    Cosmos::Mutex::Lock lock(rRoot.mutex());
    Cosmos::CapArea *fCap(rRoot.getFolderHandle(folder, false));
    if (fCap != 0) {
        fCap->invoke(_ftDelete);
        rRoot.saveFolderHandle(folder, 0);
    }
}

void RemoteEventHandler::reportEventDeletion(Core::EventFolder &folder, Core::EventMessage &eMsg)
{
    RehRoot &rRoot(RehRoot::get());
    Cosmos::Mutex::Lock lock(rRoot.mutex());
    Cosmos::CapArea *fCap(rRoot.getFolderHandle(folder, false));
    if (fCap != 0) {
        // FIXME
    }
}

namespace {
    struct EvRReqInfo {
        unsigned svrId;
        unsigned hwReq;
        EvRReqInfo(int id, unsigned req): svrId(id), hwReq(req) {}
    };
}

void RemoteEventHandler::registerEvents(Core::HWContext &hwc, Core::EventFolder &folder)
{
    if (folder.isRegistered()) 
        COSMOS_THROW(Cosmos::RuntimeError, 
                     "RemoteEventHandler::RegisterEvents folder is already active", ("Folder:"+folder.getName()));

    RehRoot &rRoot(RehRoot::get());
    Cosmos::Mutex::Lock lock(rRoot.mutex());
    Cosmos::CapArea *fCap(rRoot.getFolderHandle(folder));
    rRoot.setSiteSegResource(*fCap);

    std::vector<EvRReqInfo> reqTbl;
    //fCap->cacheInvoke(_ftRegister);
    fCap->invoke(_ftRegister);
    for(auto msg : folder.getMessages()) { // Get all requested Id's in one transaction.
        RemEvMsg* rMsg(static_cast<RemEvMsg*>(msg));
        fCap->cacheI(_tSelect,rMsg->getSvrUid());
        if (rMsg->needIdRetrieval()) {
            fCap->cacheI(_tSelect,rMsg->getSvrUid());
            unsigned reqId = (rMsg->needActionIds()
                              ? fCap->requestIarray(_ftGetMsgHId,0,0) // Request All Ids: Msg(1),Gen(n),Act(n)
                              : fCap->requestI(_ftGetMsgHId)); // Just request MsgId.
            reqTbl.push_back(EvRReqInfo(rMsg->getSvrUid(),reqId));
        }
    }
    if (!reqTbl.empty()) {
        unsigned idx(0);
        for(auto msg : folder.getMessages()) {
            if (idx >= reqTbl.size()) break;
            RemEvMsg* rMsg(static_cast<RemEvMsg*>(msg));
            EvRReqInfo &reqInfo(reqTbl[idx++]);// Retrieve requested hwId's
            if (reqInfo.svrId != rMsg->getSvrUid()) continue;
            if (rMsg->needIdRetrieval()) {
                if (rMsg->needActionIds()) { // All ids are in one array
                    Cosmos::ArrayOfInt hwIds;
                    fCap->retrieveIarray(reqInfo.hwReq, hwIds);
                    if (hwIds.size() == (int)(1+msg->getGeneratorActions().size()+msg->getActorActions().size())) {
                        rMsg->setHwId(hwIds[0]); // Msg id is always first.
                        unsigned j(1);
                        auto gens(msg->getGeneratorActions()); // Generator ids are next.
                        for(unsigned k(0); k<gens.size(); ++k, ++j)
                            static_cast<RemEvAction*>(gens[k])->setHwId(hwIds[j]);
                        auto acts(msg->getActorActions()); // Actor ids are last.
                        for(unsigned k(0); k<acts.size(); ++k, ++j)
                            static_cast<RemEvAction*>(acts[k])->setHwId(hwIds[j]);
                    }
                }
                else {
                    int hwId;
                    fCap->retrieveI(reqInfo.hwReq, hwId);
                    rMsg->setHwId(hwId);
                }
            }
        }
    }
}

void RemoteEventHandler::releaseEvents (Core::HWContext &hwc, Core::EventFolder &folder)
{
    RehRoot &rRoot(RehRoot::get());
    Cosmos::Mutex::Lock lock(rRoot.mutex());
    Cosmos::CapArea *fCap(rRoot.getFolderHandle(folder));
    rRoot.setSiteSegResource(*fCap);

    fCap->invoke(_ftRelease);

    for(auto msg : folder.getMessages()) { // Clear all assigned HW ids
        static_cast<RemEvMsg*>(msg)->setHwId(-2);
        for(auto act : msg->getGeneratorActions()) 
            static_cast<RemEvAction*>(act)->setHwId(-2);
        for(auto act : msg->getActorActions()) 
            static_cast<RemEvAction*>(act)->setHwId(-2);
    }
}

void RemoteEventHandler::clearHistory(Core::HWContext &hwc, Core::EventFolder &folder)
{
    RehRoot &rRoot(RehRoot::get());
    Cosmos::Mutex::Lock lock(rRoot.mutex());
    rRoot.getFolderHandle(folder)->invoke(_ftClrHist);
}

void RemoteEventHandler::generateEvent(Core::HWContext &hwc, Core::EventMessage &msg)
{
    Cosmos::Mutex::Lock lock(RehRoot::get().mutex());
    RemEvMsg &eMsg(static_cast<RemEvMsg&>(msg));
    if (!msg.isActive()) {
        std::stringstream detail;
        detail<<"Msg= "<<msg.getName();
        COSMOS_THROW(Cosmos::RuntimeError, 
                     "RemoteEventHandler::generateEvent: Not an active Message", detail.str());
    }
    eMsg.getCap().invoke(_mtGenerate);
}

//-----------------------------------------------------------------------------------------
bool RemoteEventHandler::hasEventOccured(Core::HWContext &hwc, const Core::EventMessage &msg, bool rdClr)
{
    Cosmos::Mutex::Lock lock(RehRoot::get().mutex());
    const RemEvMsg &eMsg(static_cast<const RemEvMsg&>(msg));
    bool eFlg(false);
    eMsg.getCap().cacheB(_mtReadClr, rdClr);
    eMsg.getCap().getB(_mtHasOccHw, eFlg);
    return eFlg;
}
//-----------------------------------------------------------------------------------------
void RemoteEventHandler::syncronizeState(Core::HWContext &hwc)
{
    CapLocker().getCap().invoke(_atSyncStat);
}

void RemoteEventHandler::displayConfig(std::ostream &ostr)
{
    std::string msg;
    CapLocker().getCap().getS(_atDispCfg, msg);
    ostr<<msg; 
}

void RemoteEventHandler::displayEvents(std::ostream &ostr)
{
    std::string msg;
    CapLocker().getCap().getS(_atDispEvt, msg);
    ostr<<msg; 
}

void RemoteEventHandler::displayErrors(std::ostream &ostr)
{
    std::string msg;
    CapLocker().getCap().getS(_atDispErr, msg);
    ostr<<msg; 
}

//---------------------------------------------------------------------------------------------------------------
//---------------------------------------------------------------------------------------------------------------
void RemEvMsg::setSvrInfo(Cosmos::CapArea::Pointer cap, int id)
{
    _myCap = cap; 
    _svrUid = id;
}

int RemEvMsg::getHwId() const 
{
    if (_assignedId < -1) { // -2 indicates this has never been retrieved.  -1 is possible value from the server
        Cosmos::Mutex::Lock lock(RehRoot::get().mutex());
        RemEvMsg *rMsg(&static_cast<RemEvMsg&>(getFolder().getMessage(getUid())));
        rMsg->_needHwId = true;// Use parent Folder access to update message.
        rMsg->getCap().getI(_mtGetHwId, rMsg->_assignedId);
    }
    return _assignedId;
}

bool RemEvMsg::isDependValid() const 
{
    if (!_dependsOn) return true; // No depends, always valid.
    pthread_t tId(getThreadId());
    return (!tId ? true :		// Is always valid if we are not active.
            tId == _dependsOn->getThreadId()); // ThreadId must match.
}

const Core::EventMessage& RemEvMsg::getDependsOn() const 
{
    if (!_dependsOn) {
        COSMOS_THROW(Cosmos::RuntimeError,
                     ("RemoteEvent::getDependsOn: called for uninitialized dependsOn."), 
                     ("Msg="+std::string(getName())));
    }
    return _dependsOn->isDependent() ? _dependsOn->getDependsOn() : *_dependsOn;
}
void RemEvMsg::clearDependOn()
{
    Cosmos::Mutex::Lock lock(RehRoot::get().mutex());
    _dependsOn = 0;
    getCap().setB(_mtDependOn, 0); // Clear dependency on server.
}

void RemEvMsg::dependOn(const Core::EventMessage &msg) 
{
    const RemEvMsg &remEv(static_cast<const RemEvMsg&>(msg));
    if ((_dependsOn != 0) && (_dependsOn != &remEv)) {
        std::stringstream detail;
        detail<<"Msg="<<getName()<<" already depends on "
              <<_dependsOn->getName()<<", cannot add dependence on "<<remEv.getName();
        COSMOS_THROW(Cosmos::RuntimeError,
                     ("EventMessage::dependOn: Cannot over-ride dependence."), 
                     detail.str());
    }
    if(&msg.getFolder() == &getFolder()) {
        std::stringstream detail;
        detail<<"Msg="<<getName();
        COSMOS_THROW(Cosmos::RuntimeError,
                     ("EventMessage::dependOn: Messages within a folder cannot depend on each other."), 
                     detail.str());
    }
    // Check dependency across folders.
    const Core::EventFolder *dpdFldr(msg.isDependent() ? &msg.getDependsOn().getFolder() : &msg.getFolder());
    for(auto im : getFolder().getMessages()) { // Look at all parent folder messages.
        if(im->isDependent()) { // All dependent messages must depend on same folder.
            const Core::EventFolder *folder(&im->getDependsOn().getFolder());
            if(folder != dpdFldr) { // No the same folder, issue error message.
                std::stringstream detail;
                detail<< "Msg="<<getName()<<" hasInvalidDependsOn folder " << folder->getName()
                      << " for EventMessage " << im->getName() 
                      << " differs from " << dpdFldr->getName();
                COSMOS_THROW(Cosmos::RuntimeError,
                             ("EventMessage::dependOn: Messages within a folder must all depend on the same EventFolder."), 
                             detail.str());
            }
        }
    }
    Cosmos::Mutex::Lock lock(RehRoot::get().mutex());
    getCap().setArea(_mtDependOn, remEv.getCapP()); // Add dependency on server.
    _dependsOn = &remEv; // Replace / update dependency to new message.
}

//---------------------------------------------------------------------------------------------------------------
bool RemEvMsg::intentNeedsRebuild() const
{
    return _numIntents != (_actionIntent.size() + _generationIntent.size());
}

void RemEvMsg::clearForRebuild() // call by base-class when intent changes.
{
    clearActions(); 
    _numIntents = 0; // Trigger server intents to be cleared.
}

void RemEvMsg::clearActions()
{
    EventMessage::clearForRebuild();
    _typName.clear();
}

//---------------------------------------------------------------------------------------------------------------
Cosmos::CapArea &RemEvMsg::getCap() const
{
    if (!_myCap.valid()) {
        COSMOS_THROW(Cosmos::RuntimeError,
                     "RemoteEvent: Server connection not established.", 
                     ("Folder="+getFolder().getName()+" Msg="+std::string(getName())));
    }
    return *_myCap.get();
}

void RemEvMsg::displayActs(std::ostream &ost, const std::string &offs) const
{
    if (getActorActions().empty()) return;
    Cosmos::Mutex::Lock lock(RehRoot::get().mutex());
    std::string msg;
    Cosmos::CapArea &cap(getCap());
    cap.cacheS(_mtDispOffs, offs);
    cap.getS(_mtDispActs, msg);
    if (!msg.empty()) ost<<msg;
}

void RemEvMsg::displayGens(std::ostream &ost, const std::string &offs) const
{
    if (getGeneratorActions().empty()) return;
    Cosmos::Mutex::Lock lock(RehRoot::get().mutex());
    std::string msg;
    Cosmos::CapArea &cap(getCap());
    cap.cacheS(_mtDispOffs, offs);
    cap.getS(_mtDispGens, msg);
    if (!msg.empty()) ost<<msg;
}

//---------------------------------------------------------------------------------------------------------------
namespace {
    void setServerResource(Cosmos::CapArea &cap, const Core::Resource &rsrc) {
        std::string rsrcStr;
        for(Core::SegmentRsrcIter segItr(rsrc); !segItr.atEnd(); ++segItr) {
            const Core::ResourceItem &rsrcItm(segItr.getFirstResourceItem());
            if (!rsrcStr.empty()) rsrcStr+='+';
            rsrcStr+=("Slot"+std::to_string(rsrcItm.getSlotId())
                      +"["+std::to_string(rsrcItm.getInstrRelativeId())+"]");
        }
        cap.cacheS(_rtParseRsrcName, rsrcStr);
    }
}

//---------------------------------------------------------------------------------------------------------------
bool RemEvMsg::processIntent(const Core::EventMessage::Intent *utt, Cosmos::CapArea &cap)
{
    if (!utt) return false;
    Cosmos::Mutex::Lock lock(RehRoot::get().mutex());
    setServerResource(cap, utt->getResource());
    cap.cacheS(_tName, std::string(utt->getName()));
    std::stringstream atVal;
    utt->printAttributes(atVal);
    cap.setS(_tAtParse, atVal.str()); // Trigger intent to fill in.
    return true;
}

//---------------------------------------------------------------------------------------------------------------
int RemEvAction::getHwId() const
{
    if (_assignedId < -1) { // -2 indicates this has never been retrieved.  -1 is possible value from the server
        RehRoot &rRoot(RehRoot::get());
        Cosmos::Mutex::Lock lock(rRoot.mutex());
        _parent.setNeedActionIds();
        Cosmos::ArrayOfInt hwIds; 
        Cosmos::CapArea *cap(rRoot.getFolderHandle(_parent.getFolder()));
        cap->cacheI(_tSelect,_parent.getSvrUid());
        cap->getIarray(_ftGetMsgHId,hwIds,0,0); // All Ids is: Msg(1),Gen(n),Act(n)
        if (hwIds.size() == (int)(1+_parent.getGeneratorActions().size()+_parent.getActorActions().size())) {
            _parent.setHwId(hwIds[0]); // Msg id is always first.
            unsigned j(1);
            auto gens(_parent.getGeneratorActions()); // Generator ids are next.
            for(unsigned k(0); k<gens.size(); ++k, ++j)
                static_cast<RemEvAction*>(gens[k])->setHwId(hwIds[j]);
            auto acts(_parent.getActorActions()); // Actor ids are last.
            for(unsigned k(0); k<acts.size(); ++k, ++j)
                static_cast<RemEvAction*>(acts[k])->setHwId(hwIds[j]);
        }
    }
    return _assignedId;
}

//---------------------------------------------------------------------------------------------------------------
void RemEvMsg::addAction(Core::EventMessage::Action*, bool isActor) 
{
    COSMOS_THROW(Cosmos::RuntimeError,
                 "RemoteEvent::addAction: method not valid on MultiInstance.", 
                 ("Msg="+std::string(getName())));
}

void RemEvMsg::configureActions() 
{
    COSMOS_THROW(Cosmos::RuntimeError,
                 "RemoteEvent::configureActions: method not valid on MultiInstance.", 
                 ("Msg="+std::string(getName())));
}

bool RemEvMsg::validateActions(std::ostream &errDetail)
{
    COSMOS_THROW(Cosmos::RuntimeError,
                 "RemoteEvent::validateActions: method not valid on MultiInstance.", 
                 ("Msg="+std::string(getName())));
}

//---------------------------------------------------------------------------------------------------------------
void RemEvAction::setup(Core::HWContext&)
{
    COSMOS_THROW(Cosmos::RuntimeError,
                 "RemoteEvent::Action::setup: method not valid on MultiInstance.", 
                 ("Msg="+std::string(_parent.getName())+", Action="+std::string(getIntent().getName())));
}

void RemEvAction::re_arm(Core::HWContext&)
{
    COSMOS_THROW(Cosmos::RuntimeError,
                 "RemoteEvent::Action::re_arm: method not valid on MultiInstance.", 
                 ("Msg="+std::string(_parent.getName())+", Action="+std::string(getIntent().getName())));
}

void RemEvAction::release(Core::HWContext&)
{
    COSMOS_THROW(Cosmos::RuntimeError,
                 "RemoteEvent::Action::release: method not valid on MultiInstance.", 
                 ("Msg="+std::string(_parent.getName())+", Action="+std::string(getIntent().getName())));
}

void RemEvAction::describeMapping(std::ostream&) const
{ // Should not be called.  Server version should be called. No exception since this is for debug output only.
}

//---------------------------------------------------------------------------------------------------------------
