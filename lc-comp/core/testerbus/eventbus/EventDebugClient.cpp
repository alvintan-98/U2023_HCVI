/*************************************************************************\
* (c) Copyright 2016-2022, Cohu Inc.                                      *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu. Unless otherwise agreed to in writing  *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.                                     *
*   All Rights Reserved.                                                  *
\*************************************************************************/
#include "EventDebugClient.h" // First include to assure can compile standalone
#include "cosmlib/numeric/EngValue.h"
#include "cosmlib/thread_support/ThreadTagger.h"
#include "testerbus/manager/BusManager.h"
#include "EventHandler.h"

using namespace LTXC;

using Core::TesterBus::EventDebugClient;

//---------------------------------------------------------------------------------
namespace {
    class edcRoot {
        struct ClientInfo {
            int uid;
            int markCount;
            int captureCount;
            std::string captureMsg;
            Core::EventTimeMark crefTime;
            ClientInfo(): uid(-1), markCount(0), captureCount(0), crefTime(Core::EventTimeMark::Sys) {
            }
            void clear() {
                captureMsg.clear();
                markCount = 0;
                captureCount = 0;
                crefTime.setTime(0);
            }
        };
        struct ClientRequest {
            int activatedCount;
            EventDebugClient::RequestFlags requestFlags;            
            ClientRequest(): activatedCount(0), requestFlags(EventDebugClient::NoopMark) {
            }
        };
        struct FolderInfo {
            Core::EventFolder *folderPtr;
            int folderUid;
            int updCount;
            bool hwActive; // Is registered to HW.
            std::map<ClientInfo*, ClientRequest> requestMap;
            FolderInfo(): folderPtr(0), folderUid(0), updCount(0), hwActive(0) {
            }
            ClientRequest *getClient(ClientInfo* clt) {
                static ClientRequest emptyReq;
                auto itr(requestMap.emplace(clt,emptyReq).first);
                return &itr->second;
            }
        };
        
        Cosmos::Mutex _mu;
        Cosmos::Mutex::WakeupCondition _wakeUp;
        Core::TesterBus::EventHandler *_evHandler;
        int _clientCount;
        std::map<std::string, FolderInfo> _knownFolders;
        std::map<EventDebugClient*, ClientInfo> _knownClients;

        edcRoot(): _evHandler(0), _clientCount(0) {
        }
        ~edcRoot() {}; // Never deleted.

        Core::TesterBus::EventHandler &getEvHandler() {
            if (!_evHandler)
                _evHandler = &Core::TesterBus::BusManager::getInstance().getEventHandler();
            return *_evHandler;
        }

    public:
        static edcRoot &get() {
            static edcRoot *self(new edcRoot()); // Compiler assures thread-safe one-time instantiation.
            return *self;
        }

        //-------------------------------------------------------------------------
        //-------------------------------------------------------------------------
        // Folder actions: These are runtime items and need to have minumal impact.
        //  Folders with can come / go with the same name.
        //   Debug request need to hold over this transition.
        void folderCreated(Core::EventFolder &fldr) {
            Cosmos::Mutex::Lock lock(_mu);
            auto itr(_knownFolders.emplace(fldr.getName(),FolderInfo()).first);
            itr->second.updCount++; // Bump the update count.
            itr->second.folderUid = fldr.getUid();
            itr->second.folderPtr = &fldr;
        }
        void folderDeleted(Core::EventFolder &fldr) {
            Cosmos::Mutex::Lock lock(_mu);
            auto itr(_knownFolders.find(fldr.getName()));
            if (itr == _knownFolders.end()) return;
            itr->second.folderUid = 0; // Set uid and ptr to 0, to indicate non-viable at this time.
            itr->second.folderPtr = 0;
            itr->second.hwActive = false; // Should already non-Active, just make sure it's marked that way.
        }
        //-------------------------------------------------------------------------
        // Register/Release/Generate are runtime items. Minimal overhead with debug active.
        //  Overhead without debug enabled must be as close to nothing as possible.
        void registerEvents(Core::EventFolder &fldr) {
            Cosmos::Mutex::Lock lock(_mu);
            if (_knownClients.empty()) return;

            auto itr(_knownFolders.find(fldr.getName()));
            if (itr == _knownFolders.end()) return;
            itr->second.hwActive = true; // Set active with registration.

            Core::EventTimeMark ctime(Core::EventTimeMark::Sys);
            getEvHandler().setCurrentTime(ctime);
            bool markRequest(false);
            for(auto &clElem : itr->second.requestMap) {
                ClientRequest &request(clElem.second);
                request.activatedCount++;
                if (request.requestFlags & EventDebugClient::RegisterMark) {
                    if (request.requestFlags & EventDebugClient::CaptureConfig ||
                        request.requestFlags & EventDebugClient::CaptureName) {
                        clElem.first->captureCount++;
                        std::stringstream ostr;
                        double dtime(ctime.getTime(&clElem.first->crefTime));
                        ostr<<"FolderRegistered:["<<fldr.getUid()<<"]:"<<fldr.getName()
                            <<",RegC="<<fldr.getRegistrationCount()
                            <<" @ "<<Cosmos::SecondsValue(ctime.getTime());
                        if (clElem.first->crefTime.getTime() > 10e-9) ostr<<" priorMark "<<Cosmos::SecondsValue(dtime);
                        ostr<<"\n";
                        if (request.requestFlags & EventDebugClient::CaptureConfig) {
                            if (request.requestFlags & EventDebugClient::CapSysConfig)
                                getEvHandler().displayConfig(ostr);
                            else
                                fldr.displayConfig(ostr);
                        }
                        clElem.first->captureMsg += ostr.str();
                    }
                    markRequest = true;
                    clElem.first->markCount++;
                    clElem.first->crefTime = ctime;
                }
            }
            if (markRequest) // A request was marked. Update anyone waiting for it.
                _wakeUp.broadcast();
        }

        void generateEvent(Core::EventMessage &msg) {
            Cosmos::Mutex::Lock lock(_mu);
            if (_knownClients.empty()) return;

            auto itr(_knownFolders.find(msg.getFolder().getName()));
            if (itr == _knownFolders.end()) return;

            Core::EventTimeMark ctime(Core::EventTimeMark::Sys);
            getEvHandler().setCurrentTime(ctime);
            bool markRequest(false);
            for(auto &clElem : itr->second.requestMap) {
                ClientRequest &request(clElem.second);
                if (request.requestFlags & EventDebugClient::GenerateEvent) {
                    if (request.requestFlags & EventDebugClient::CaptureName) {
                        clElem.first->captureCount++;
                        std::stringstream ostr;
                        double dtime(ctime.getTime(&clElem.first->crefTime));
                        ostr<<"EventGenerated:"<<msg.getFolder().getName()<<"."<<msg.getName()
                            <<" @ "<<Cosmos::SecondsValue(ctime.getTime());
                        if (clElem.first->crefTime.getTime() > 10e-9) ostr<<" priorMark "<<Cosmos::SecondsValue(dtime);
                        ostr<<"\n";
                        clElem.first->captureMsg += ostr.str();
                    }
                    markRequest = true;
                    clElem.first->markCount++;
                    clElem.first->crefTime = ctime;
                }
            }
            if (markRequest) // A request was marked. Update anyone waiting for it.
                _wakeUp.broadcast();
        }

        void releaseEvents(Core::EventFolder &fldr) {
            Cosmos::Mutex::Lock lock(_mu);
            if (_knownClients.empty()) return;

            auto itr(_knownFolders.find(fldr.getName()));
            if (itr == _knownFolders.end()) return;
            itr->second.hwActive = false;

            Core::EventTimeMark ctime(Core::EventTimeMark::Sys);
            getEvHandler().setCurrentTime(ctime);
            bool markRequest(false);
            for(auto &clElem : itr->second.requestMap) {
                ClientRequest &request(clElem.second);
                if (request.requestFlags & EventDebugClient::ReleaseMark) {
                    if (request.requestFlags & EventDebugClient::CaptureEvLog ||
                        request.requestFlags & EventDebugClient::CaptureName) {
                        clElem.first->captureCount++;
                        std::stringstream ostr;
                        double dtime(ctime.getTime(&clElem.first->crefTime));
                        ostr<<"FolderReleased:["<<fldr.getUid()<<"]:"<<fldr.getName()
                            <<",RegC="<<fldr.getRegistrationCount()
                            <<" @ "<<Cosmos::SecondsValue(ctime.getTime());
                        if (clElem.first->crefTime.getTime() > 10e-9) ostr<<" priorMark "<<Cosmos::SecondsValue(dtime);
                        ostr<<"\n";
                        if ((request.requestFlags & EventDebugClient::CaptureConfig) &&
                            ((request.requestFlags & EventDebugClient::RegisterMark) == 0)) {
                            if (request.requestFlags & EventDebugClient::CapSysConfig)
                                getEvHandler().displayConfig(ostr);
                            else
                                fldr.displayConfig(ostr); // Log config on release if not logged on register.
                        }
                        if (request.requestFlags & EventDebugClient::CaptureEvLog)
                            fldr.displayEvents(ostr);
                        if (request.requestFlags & EventDebugClient::CapSysEvDbg)
                            getEvHandler().displayEvents(ostr);
                        clElem.first->captureMsg += ostr.str();
                    }
                    markRequest = true;
                    clElem.first->markCount++;
                    clElem.first->crefTime = ctime;
                }
            }
            if (markRequest) // A request was marked. Update anyone waiting for it.
                _wakeUp.broadcast();
        }
        //-------------------------------------------------------------------------
        //-------------------------------------------------------------------------
        int regClient(EventDebugClient *edc) {
            Cosmos::Mutex::Lock lock(_mu);
            auto itr(_knownClients.emplace(edc,ClientInfo()).first);
            itr->second.uid = ++_clientCount;
            return itr->second.uid;
        }
        void cleanup(EventDebugClient *edc) {
            Cosmos::Mutex::Lock lock(_mu);
            auto itr(_knownClients.find(edc));
            if (itr != _knownClients.end()) { // Clear client from all folder requests.
                for(auto &fldElem : _knownFolders)
                    fldElem.second.requestMap.erase(&itr->second);
                _knownClients.erase(itr); // Then erase from knowClients list.
            }
        }

        //-------------------------------------------------------------------------
        bool isFolderKnown(const std::string &name) {
            Cosmos::Mutex::Lock lock(_mu);
            auto itr(_knownFolders.find(name));
            return itr != _knownFolders.end();
        }
        Core::EventFolder *getFolder(const std::string &name) {
            Cosmos::Mutex::Lock lock(_mu);
            auto itr(_knownFolders.find(name));
            if (itr == _knownFolders.end()) return 0;
            return itr->second.folderPtr;
        }
        void folderList(EventDebugClient::StringList &list, int code) {
            list.clear();
            Cosmos::Mutex::Lock lock(_mu);
            for(auto &fldr : _knownFolders) 
                if (code < 0 ? fldr.second.folderUid == 0 :
                    code == 0 ? fldr.second.folderUid != 0 :
                    fldr.second.hwActive)
                    list.push_back(fldr.first);
        }
        
        //-------------------------------------------------------------------------
        int folderActiveCount(EventDebugClient *edc, const std::string &fname, bool clr) {
            if (fname.empty()) return false;
            Cosmos::Mutex::Lock lock(_mu);
            auto citr(_knownClients.find(edc));
            if (citr == _knownClients.end()) return false; // Should not happen but handle anyway.
            auto fitr(_knownFolders.find(fname));
            if (fitr == _knownFolders.end()) return false;

            // We have folder and clientInfo.  See if active.
            auto ritr(fitr->second.requestMap.find(&citr->second));
            if (ritr == fitr->second.requestMap.end()) return false;

            int count(ritr->second.activatedCount);
            if (clr) ritr->second.activatedCount = fitr->second.hwActive ? 1 : 0;
            return count;
        }
        void clearActiveDetectList(EventDebugClient *edc) {
            Cosmos::Mutex::Lock lock(_mu);
            auto itr(_knownClients.find(edc));
            if (itr != _knownClients.end()) { 
                for(auto &felem : _knownFolders)
                    felem.second.getClient(&itr->second)->activatedCount = felem.second.hwActive ? 1 : 0;
            }
        }

        //-------------------------------------------------------------------------
        void registerMark(EventDebugClient *edc, const std::string &fname, EventDebugClient::RequestFlags mtype) {
            Cosmos::Mutex::Lock lock(_mu);
            auto citr(_knownClients.find(edc));
            if (citr == _knownClients.end()) return;
            auto fitr(_knownFolders.find(fname));
            if (fitr == _knownFolders.end()) return;

            fitr->second.getClient(&citr->second)->requestFlags = mtype;
        }

        EventDebugClient::RequestFlags getMarkFlgs(EventDebugClient *edc, const std::string &fname) {
            Cosmos::Mutex::Lock lock(_mu);
            auto citr(_knownClients.find(edc));
            if (citr == _knownClients.end()) return EventDebugClient::NoopMark;
            auto fitr(_knownFolders.find(fname));
            if (fitr == _knownFolders.end()) return EventDebugClient::NoopMark;
            return fitr->second.getClient(&citr->second)->requestFlags;
        }

        bool checkForMark(EventDebugClient *edc, Cosmos::MicroSecDelay &tOut) {
            Cosmos::Mutex::Lock lock(_mu);
            auto citr(_knownClients.find(edc));
            if (citr == _knownClients.end()) return false;

            if (citr->second.markCount != 0) return true;

            while(!tOut.isDone()) {
                if (citr->second.markCount == 0)
                    _wakeUp.wait(_mu, tOut); // Wait for timeout or mark.
            }
            return citr->second.markCount != 0;
        }
        int getMarkCount(EventDebugClient *edc) {
            Cosmos::Mutex::Lock lock(_mu);
            auto citr(_knownClients.find(edc));
            if (citr == _knownClients.end()) return 0;
            return citr->second.markCount;
        }
        bool getMarkMsg(EventDebugClient *edc, std::string &msg, bool doClr) {
            Cosmos::Mutex::Lock lock(_mu);
            auto citr(_knownClients.find(edc));
            if (citr == _knownClients.end()) {
                msg.clear();
                return false;
            }
            bool stat(citr->second.markCount != 0);
            msg = citr->second.captureMsg;
            if (doClr) citr->second.clear();
            return stat;
        }

        void clearMarkMsg(EventDebugClient *edc) {
            Cosmos::Mutex::Lock lock(_mu);
            auto citr(_knownClients.find(edc));
            if (citr == _knownClients.end()) return;

            citr->second.clear();
        }
        //-------------------------------------------------------------------------
    };
}

//---------------------------------------------------------------------------------------------------
//---------------------------------------------------------------------------------------------------
EventDebugClient::EventDebugClient()
{
    _uid = edcRoot::get().regClient(this);
}

EventDebugClient::~EventDebugClient()
{
    edcRoot::get().cleanup(this);
}

int EventDebugClient::getUid() const
{
    return _uid;
}

//---------------------------------------------------------------------------------------------------
bool EventDebugClient::isFolderKnown(const std::string &name)
{
    return edcRoot::get().isFolderKnown(name);
}

void EventDebugClient::validFolders(StringList &list)
{
    edcRoot::get().folderList(list, 0);
}

void EventDebugClient::deletedFolders(StringList &list)
{
    edcRoot::get().folderList(list, -1);
}

void EventDebugClient::activeFolders(StringList &list)
{
    edcRoot::get().folderList(list, 1);
}

Core::EventFolder *EventDebugClient::getFolder(const std::string &name)
{
    return edcRoot::get().getFolder(name);
}

//---------------------------------------------------------------------------------------------------
int EventDebugClient::getFolderActiveCount(const std::string &fname, bool clr)
{
    return edcRoot::get().folderActiveCount(this, fname, clr);
}

void EventDebugClient::enableAndClearActiveDetectList()
{
    edcRoot::get().clearActiveDetectList(this);
}

//---------------------------------------------------------------------------------------------------
//---------------------------------------------------------------------------------------------------
void EventDebugClient::registerMark(EventDebugClient::RequestFlags mtype, const std::string &fName)
{
    if (!fName.empty())
        edcRoot::get().registerMark(this, fName, mtype);
}

EventDebugClient::RequestFlags EventDebugClient::getMark(const std::string &fName)
{
    return edcRoot::get().getMarkFlgs(this, fName);
}

int EventDebugClient::getMarkCount()
{
    return edcRoot::get().getMarkCount(this);
}

bool EventDebugClient::getMarkMsg(std::string &msg, bool doClr)
{
    return edcRoot::get().getMarkMsg(this, msg, doClr);
}

void EventDebugClient::clearMarkMsg()
{
    edcRoot::get().clearMarkMsg(this);
}

bool EventDebugClient::checkForMark(Cosmos::MicroSecDelay &tOut)
{
    return edcRoot::get().checkForMark(this, tOut);
}

//---------------------------------------------------------------------------------------------------
//---------------------------------------------------------------------------------------------------
EventDebugClient::Handler::Handler()
{
}

EventDebugClient::Handler::~Handler()
{
}

EventDebugClient::Handler &EventDebugClient::Handler::get()
{
    static EventDebugClient::Handler *self(new EventDebugClient::Handler());
    return *self;
}

//----------------------------------------------------------------------
void EventDebugClient::Handler::folderCreated(EventFolder &fldr)
{
    edcRoot::get().folderCreated(fldr);
}

void EventDebugClient::Handler::folderDeleted(EventFolder &fldr)
{
    edcRoot::get().folderDeleted(fldr);
}

void EventDebugClient::Handler::registerEvents (EventFolder &fldr)
{
    edcRoot::get().registerEvents(fldr);
}

void EventDebugClient::Handler::generateEvent (EventMessage &msg)
{
    edcRoot::get().generateEvent(msg);
}

void EventDebugClient::Handler::releaseEvents (EventFolder &fldr)
{
    edcRoot::get().releaseEvents(fldr);
}

//---------------------------------------------------------------------------------------------------
