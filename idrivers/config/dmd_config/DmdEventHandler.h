#pragma once
/*************************************************************************\    
* (c) Copyright 2002-2010 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
/*! @file
 *
 *  DMD implementation of the TesterBus::EventHandler interface.
 *   This is a singleton object
 *
*/
#include "testerbus/eventbus/EventHandler.h"

namespace LTXC
{
    namespace Diamond 
    {
        class DMD_SyncAllocator
        {
        public:

            // allocate and free sync lines
            int allocateSyncLine(int cage);
            bool freeSyncLine(int cage, int syncLine);
            void freeAllSyncLines();

            // returns singleton instance
            static DMD_SyncAllocator* Instance();

        private:
            DMD_SyncAllocator()
            {
                freeAllSyncLines();
            }
            ~DMD_SyncAllocator()
            {
            }

            // disallow default constructor, copies, and assignment
            DMD_SyncAllocator(const DMD_SyncAllocator &);
            DMD_SyncAllocator& operator=(const DMD_SyncAllocator &);

            std::vector<unsigned int>     _availSyncLinesByCage;  // set of available Sync lines, used during allocation

            static DMD_SyncAllocator*     _instance;              // singleton instance pointer
        };


        class DmdEvent : public Core::EventMessage
        {
            //------------------------------------------------------------------
            class Dmdaction : public Core::EventMessage::Action
            { // The resultant instrument-threadable actions.
                const DmdEvent &_event;
            public:
                Dmdaction(const DmdEvent &event, const EventMessage::Intent&, const Core::ResourceCache&);
                virtual ~Dmdaction();

                // Let subclass provide polymorphic EventMessage access method.
                virtual const EventMessage &getMessage() const
                {
                    return _event;
                };
                virtual int getHwId() const
                {
                    return _event.getHwId();
                }; // Hw ID from last registration.

                //-------------------------------------------------
                // Allocation mapping process.  
                //  Performed in succession.  All actions instantiate, all configure, all validate.
                virtual void configure()
                {
                } // Configure / compute any needed info.
                virtual bool validate(std::ostream&)
                {
                    return false;
                } // Validate allocation.
                //-------------------------------------------------
                // HW execution
                virtual void    setup(Core::HWContext&)
                {
                }; // Setup HW for execution: folder->register()
                virtual void   re_arm(Core::HWContext&)
                {
                }; // (Re)arm for execution:  folder->clearHistory()
                virtual void  release(Core::HWContext&)
                {
                }; // Release HW setup:       folder->release()

                //--------------------------------------------------------
                virtual void describeMapping(std::ostream&) const
                {
                }; // S18(E7=sA+pStr)

            private: // Disallow copies of any kind.
                Dmdaction(const Dmdaction&);
                Dmdaction &operator=(const Dmdaction&);
            };

        public:
            DmdEvent(Core::EventFolder&, const Cosmos::PooledString&);
            virtual ~DmdEvent(); //  a EventMessage when the folder is deleted.
            virtual int getHwId() const
            {
                return _hwId;
            }; // Hw ID from last registration.
            void setHwId(int hwId)
            {
                _hwId = hwId;
            }
            // Depend on another message for generation.
            //  Can be a different folder.  Does not affect allocation.
            //  Can only depend on one message at a time.
            //  If supported by HW, can translate across message types.
            //  At registration time the depended event MUST BE registered.
            virtual bool isDependValid() const; // Checks that event is still registered.
            virtual void dependOn(const EventMessage&); 
            virtual bool isDependent() const; // Checks if we depend on another message.
            virtual const EventMessage &getDependsOn() const;
            virtual void clearDependOn();
            int getCage() const;
            bool hasInvalidDependsOn(const Core::EventFolder *, const Core::EventFolder &, std::stringstream &);
            void createActions();

        protected:
            private: // Disallow copies of any kind.
            DmdEvent(const EventMessage&);
            DmdEvent &operator=(const EventMessage&);

            const DmdEvent *_dependsOn;
            int _hwId; // the allocated sync line for this message
        };

        class DmdEventHandler : public Core::TesterBus::EventHandler
        {
        public:
            DmdEventHandler();
            ~DmdEventHandler();

            //---------------------------------------------------------
            const SystemCapabilities &getSystemCapabilities() const
            {
                return _sysCaps;
            }

            void initHw(Core::HWContext&);

            Core::EventMessage *createMessage(Core::EventFolder&, const Cosmos::PooledString&);
            void allocateEvents(Core::EventFolder&);

            void registerEvents (Core::HWContext&, Core::EventFolder&);
            void clearHistory   (Core::HWContext&, Core::EventFolder&);
            void generateEvent  (Core::HWContext&, Core::EventMessage &sMsg);
            bool hasEventOccured(Core::HWContext&, const Core::EventMessage &sMsg, bool);
            void releaseEvents  (Core::HWContext&, Core::EventFolder&);

            void setCurrentTime (Core::EventTimeMark &tMark);
            void displayConfig(std::ostream&);
            void displayEvents(std::ostream&);
            void displayErrors(std::ostream&);

        private: // Disallow copying of any type.

            SystemCapabilities _sysCaps; // Accumulated capabilities of the system.
            DMD_SyncAllocator *allocator;

            DmdEventHandler(const DmdEventHandler&);
            DmdEventHandler &operator=(const DmdEventHandler&);
        };
    }
}
