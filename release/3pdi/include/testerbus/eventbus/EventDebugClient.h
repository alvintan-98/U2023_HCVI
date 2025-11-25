#pragma once
/*************************************************************************\
* (c) Copyright 2016-2022, Cohu Inc.                                      *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu. Unless otherwise agreed to in writing  *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.                                     *
*   All Rights Reserved.                                                  *
\*************************************************************************/

#include <map>
#include <set>
#include <string>
#include <vector>
#include "cosmlib/time/MicroSecDelay.h"
#include "EventFolder.h"

namespace LTXC
{
	namespace Core {
		namespace TesterBus {

			class EventDebugClient {
                int _uid;
            public:
                EventDebugClient();
                ~EventDebugClient();
                //-----------------------------------------------------------
                typedef std::vector<std::string> StringList;
                typedef std::set<std::string>    StringSet;
                //-----------------------------------------------------------
                int getUid() const;
                //-----------------------------------------------------------
				bool isFolderKnown(const std::string&); // Known folders exist for life of parent process.
				void validFolders  (StringList&); // Valid folders. (at instant of request).
				void deletedFolders(StringList&); // Deleted folders (at instant of request).
				void activeFolders (StringList&); // Active folders (at instant of request).
                //-----------------------------------------------------------
                // Return folder **** this object can be deleted by runtime actions.
                //  User beware of this going away.  Debug user should know when folders are alive.
                Core::EventFolder *getFolder(const std::string&);
                //-----------------------------------------------------------
                // Enable and clear folder/client active counters.
                void enableAndClearActiveDetectList();                
                // For this client was the folder active since last clear??
                int getFolderActiveCount(const std::string&, bool clearList=false);
                //-----------------------------------------------------------
                //-----------------------------------------------------------
                // Marks are all relative to this Debug Client.
                //  each debug client can have different requests.
                //  A single debug client can only look for one folder info at a time.
                //-----------------------------------------------------------
                typedef enum {
                    NoopMark = 0,
                    RegisterMark=0x1, ReleaseMark=0x2, GenerateEvent=0x4,
                    CaptureName=0x10000, CaptureConfig=0x20000, CaptureEvLog=0x40000,
                    CapSysConfig=0x100000, CapSysEvDbg=0x200000,
                    CaptureNeeded=0x370000
                } RequestFlags;
				void registerMark(RequestFlags, const std::string &fldName="");
                RequestFlags getMark(const std::string&);
				int getMarkCount();
				bool getMarkMsg(std::string&, bool doClr=true);                
                void clearMarkMsg();                
                //-----------------------------------------------------------
                // Check for mark is expected from debug python handlers in a loop waiting for something to happen.
                //  Set time-out to be less than the Cap Time-out time for waiting process.
				bool checkForMark(Cosmos::MicroSecDelay &timeOut);

                //-----------------------------------------------------------
                EventDebugClient(const EventDebugClient&) = delete; // No copies
                EventDebugClient &operator=(const EventDebugClient&) = delete; // No assignment

                //-----------------------------------------------------------
                //-----------------------------------------------------------
                class Handler { // Singleton handler, called by EventHandler/Folder upon key actions.
                    Handler();
                    ~Handler();
                public:
                    static Handler &get();
                    //-----------------------------------------------------------
                    //-EventHandler / EventFolder call these methods when stuff happens.
                    void registerEvents (EventFolder&);
                    void generateEvent  (EventMessage&);
                    void releaseEvents  (EventFolder&);
                    //-----------------------------------------------------------
                    void folderCreated(EventFolder&);
                    void folderDeleted(EventFolder&);
                    //-----------------------------------------------------------
                    Handler(const Handler&) = delete; // No copies
                    Handler &operator=(const Handler&) = delete; // No assignment.
                };
            };
		}
	}
}
