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
 *  Xseries implementation of the TesterBus::EventHandler interface.
 *   This is a singleton object
 *
*/
#include "testerbus/eventbus/EventHandler.h"
#include <bitset>

#define NUM_CAGE_SYNC_LINES 8
#define NUM_SYSTEM_SYNC_LINES 8

namespace LTXC
{
    namespace Xseries 
    {
        class Xseries_SyncAllocator
        {
        public:
            // allocate and free sync lines
            bool noLinesAllocated();
            int allocateCageSyncLine(int cage, int requested_line = -1);
            int allocateSystemSyncLine(unsigned int cages, int requested_line = -1);
            void freeSystemSyncLine(int sync_line);
            bool freeCageSyncLine(int cage, int syncLine);
            bool freeSystemSyncLine();
            void freeAllSyncLines();
            bool lineAvailableOnCages(int line, unsigned int cages);

            // get next available sync line, but do not allocate it; special for handling VxTrigger routing
            int getNextFreeCageSyncLine(int cage);
            int getNextFreeSystemSyncLine(unsigned int cages);

            void displayConfig(std::ostream&) const;

            // returns singleton instance
            static Xseries_SyncAllocator* Instance();
            static int getNumCage();
            static int getCageNumForResource (const Core::Resource &resource);

        private:
            Xseries_SyncAllocator();
            ~Xseries_SyncAllocator();

            // disallow default constructor, copies, and assignment
            Xseries_SyncAllocator(const Xseries_SyncAllocator &);
            Xseries_SyncAllocator& operator=(const Xseries_SyncAllocator &);

            std::vector<std::bitset<NUM_CAGE_SYNC_LINES> > _availSyncLinesByCage;  // set of available Sync lines, used during allocation
            std::bitset<NUM_SYSTEM_SYNC_LINES> _availSystemSyncLines;

            static Xseries_SyncAllocator*     _instance;              // singleton instance pointer
        };


        class XseriesEvent : public Core::EventMessage
        {
        public:
            //------------------------------------------------------------------
            class XseriesAction : public Core::EventMessage::Action
            { // The resultant instrument-threadable actions.
                const XseriesEvent &_event;
            public:
                XseriesAction(const XseriesEvent &event, const EventMessage::Intent&, const Core::ResourceCache&);
                virtual ~XseriesAction();

                // Let subclass provide polymorphic EventMessage access method.
                virtual const EventMessage &getMessage() const
                {
                    return _event;
                };
                virtual int getHwId() const
                {
                    return _hwId;
                }; // Hw ID from last registration.
                void setHwId(int hwId)
                {
                    _hwId = hwId;
                }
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
                void    setup(Core::HWContext&);// Setup HW for execution: folder->register()
                void   re_arm(Core::HWContext&);// (Re)arm for execution:  folder->clearHistory()
                void  release(Core::HWContext&);// Release HW setup:       folder->release()

                //--------------------------------------------------------
                virtual void describeMapping(std::ostream&) const
                {
                }; // S18(E7=sA+pStr)

            private: // Disallow copies of any kind.
                int _hwId; // system backplane line and cage backplane line for actor actions
                XseriesAction(const XseriesAction&);
                XseriesAction &operator=(const XseriesAction&);
            };

        public:
            XseriesEvent(Core::EventFolder&, const Cosmos::PooledString&);
            virtual ~XseriesEvent(); //  a EventMessage when the folder is deleted.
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
            static void registerToLink(Core::EventLink& link);
            bool hasInvalidDependsOn(const Core::EventFolder *, const Core::EventFolder &, std::stringstream &);
            unsigned int getActorCageMask() const;
            unsigned int getGeneratorCageMask() const;
            void createActions();
            void configureActions();
            void setGroupId (char groupId) { _groupId = groupId; }
            char getGroupId() const { return _groupId; }
            void setGlobalFlag(bool globalFlag) { _globalFlag = globalFlag; }
            bool getGlobalFlag() const { return _globalFlag; }
            bool requiresBackplaneSyncLine(bool checkGroup = true) const;
            void setGlobalFlagFromIntents();
            void setGroupIdFromIntents();
            bool isTMUDestination() const;
            bool hasSysTrigLine(bool &generator, bool &actor) const;
            bool hasSyncLine(bool &generator, int &generatorCage, bool &actor, unsigned int &cageMask) const;
            void setAllocatedActorCages (unsigned int allocatedActorCages) { _allocatedActorCages = allocatedActorCages;}
            unsigned int getAllocatedActorCages() const { return _allocatedActorCages; }
            void setAllocatedGeneratorCageLine (std::pair<int,int> allocatedGeneratorCageLine) { _allocatedGeneratorCageLine = allocatedGeneratorCageLine;}
            std::pair<int,int> getAllocatedGeneratorCageLine() const { return _allocatedGeneratorCageLine; }
            void setConnectionType( int connectionType ) { _connectionType |= connectionType;}
            int  getConnectionType() const { return _connectionType;}
            virtual bool GetEventLineUsage( bool& systemLine, int& generatorCageMask, int& actorCageMask);
            void clearConnectionType() { _connectionType = 0; }

        protected:
            virtual void print(std::ostream &str) const;
			virtual std::string typeInfo() const;
			virtual void displayActs(std::ostream&, const std::string&) const;
			virtual void displayGens(std::ostream&, const std::string&) const;

        private: // Disallow copies of any kind.
            XseriesEvent(const EventMessage&);
            XseriesEvent &operator=(const EventMessage&);

            const XseriesEvent *_dependsOn;
            int _hwId; // the allocated sync line for this message
            bool _globalFlag;
            char _groupId;

            int _connectionType;
            unsigned int _allocatedActorCages; // mask of cages on which we allocated the cage backplane line
            std::pair<int,int> _allocatedGeneratorCageLine; // cage and cage backplane line for the generator action
        };

        class XseriesEventHandler : public Core::TesterBus::EventHandler
        {
        public:
            XseriesEventHandler();
            ~XseriesEventHandler();

            //---------------------------------------------------------
            const SystemCapabilities &getSystemCapabilities() const
            {
                return _sysCaps;
            }
			
            void markOverFlowErr();
            void initHw(Core::HWContext&);

            Core::EventMessage *createMessage(Core::EventFolder&, const Cosmos::PooledString&);
            void allocateEvents(Core::EventFolder&);

            void registerDependentEvent(Core::HWContext& hwc, Core::EventFolder& folder, XseriesEvent& eMsg);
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
            Xseries_SyncAllocator *allocator;
            Cosmos::BitMask _usedLines;

            XseriesEventHandler(const XseriesEventHandler&);
            XseriesEventHandler &operator=(const XseriesEventHandler&);
        };
    }
}
