#pragma once
/*************************************************************************\
* (c) Copyright 2023-2023, Cohu Inc.                                      *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu. Unless otherwise agreed to in writing  *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.                                     *
*   All Rights Reserved.                                                  *
\*************************************************************************/
#include "testerbus/eventbus/EventHandler.h"
#include "cap/area/CapArea.h"

namespace LTXC
{
	namespace Phoenix {

        class RemoteEventHandler : public Core::TesterBus::EventHandler {
            const int _instanceId;
			SystemCapabilities _sysCaps; // Accumulated capabilities of the system.
            unsigned int       _procTodRef; // TimeOfDay seconds startup reference.

            RemoteEventHandler();
            ~RemoteEventHandler();
        public:
            //------------------------------------------------------------------
            class CapLocker { // Stack based locker for serverCap access.
                Cosmos::Mutex::Lock _lock;
            public:
                CapLocker();
                ~CapLocker(); // Unlocks serverCap mutex on destruction.
                Cosmos::CapArea &getCap(); // Locks on getCap call
                CapLocker(const CapLocker&) = delete; // No copies.
                CapLocker &operator=(const CapLocker&) = delete; // No assignment.
            };
            //------------------------------------------------------------------
            static RemoteEventHandler &getHandler();
            //------------------------------------------------------------------
            // Local implementations.
            const SystemCapabilities &getSystemCapabilities() const;
            void setCurrentTime(Core::EventTimeMark&);
            Core::EventMessage *createMessage(Core::EventFolder&, const Cosmos::PooledString&);

            //------------------------------------------------------------------
            // Remote management commands that will take some time.
            void allocateEvents(Core::EventFolder&);
            void reportFolderDeletion(Core::EventFolder&);
            void reportEventDeletion(Core::EventFolder&, Core::EventMessage&);

            //------------------------------------------------------------------
            // Low-overhead commands.
            void registerEvents (Core::HWContext&, Core::EventFolder&);
            void releaseEvents  (Core::HWContext&, Core::EventFolder&);
            void clearHistory   (Core::HWContext&, Core::EventFolder&);
            void generateEvent  (Core::HWContext&, Core::EventMessage&);
            bool hasEventOccured(Core::HWContext&, const Core::EventMessage&, bool readClear);
            void syncronizeState(Core::HWContext&);

            //---------------------------------------------------------
            // Generic TesterBus::EventBus commands.
            void displayEvents(std::ostream&);
            void displayErrors(std::ostream&);
            void displayConfig(std::ostream&);

            //---------------------------------------------------------
            void initHw(Core::HWContext&); // Do nothing on remote instance.
            void iThreadTraceEvent(const Core::EventTimeMark&) {}
            void iThreadTraceError(const Core::EventTimeMark&) {}
            //---------------------------------------------------------

            RemoteEventHandler(const RemoteEventHandler&) = delete; // No copies
            RemoteEventHandler &operator=(const RemoteEventHandler&) = delete; // No assignment
        };
	}
}

