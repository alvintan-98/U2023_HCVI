#ifndef _PHOENIX_CPI_DATASEQ_H_
#define _PHOENIX_CPI_DATASEQ_H_
/*************************************************************************\
 * (c) Copyright 2002-2010 Ltx-Credence Inc, unpublished work.             *
 *   This computer program includes Confidential, Proprietary Information  *
 *   and is a trade secret of Credence.  All use, disclosure, and/or       *
 *   reproduction is prohibited unless authorized in writing by an officer *
 *   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/
/*! @file
 *
 *  CPI implementation of the Data Sequencer
 *
 */

#include "cosmlib/thread_support/BasicThread.h"
#include "testerbus/hwaccess/DataSequencer.h"
#include "CpiRegisterBus.h"

namespace LTXC
{
    namespace Phoenix {

        //-----------------------------------------------------------
        //-----------------------------------------------------------
        // The managed DataSequencer recorder/player, and data store.
        // This derived class provides the hardware interface.
        // Supports posted reads using MeasureFifo(for reads).
        class CpiDataSequencer : public Core::DataSequencer {
        public:
            CpiDataSequencer(Core::Register&, CpiRegBus&, CpiDataSeqManager&);

            Core::DataSequencer::State getState() const;
            void addState(Core::DataSequencer::State);
            void setState(Core::DataSequencer::State);

            // Filled by CpiSeqTranslator and used for execution.
            unsigned int                 &getExpExecTimeUs()    { return _expExecTimeUs; }
            std::vector<Cosmos::ulong64> &getUcodeVector()      { return _ucodeVector; }
            std::vector<Cosmos::ulong64> &getMFifoVector()      { return _mfifoVector; }
            std::vector<unsigned int>    &getRegRdIndexVector() { return _regRdIndexVector; }
            std::vector<int*>            &getIndRdAddrVector()  { return _indRdAddrVector; }
            std::vector<int*>            &getDmaRdAddrVector()  { return _dmaRdAddrVector; }
            Cosmos::ArrayOfInt           &getMfifoArr()         { return _mfifoArr; }

            unsigned int getMemSize()       const { return _memSize; }
            unsigned int getStartAddr()     const { return _startAddr; }
            unsigned int getNextAddr()      const { return _startAddr + _memSize; }

            unsigned int getExpExecTimeUs() const { return _expExecTimeUs; }

            void setMemSize(unsigned int memSize)     { _memSize = memSize; }
            void setStartAddr(unsigned int startAddr) { _startAddr = startAddr; }

            void                   loadSequenceHw   (Core::HWContext&, Core::EventMessage&);
            Core::HwStatus::TagPtr startSequenceHw  (Core::HWContext&, int usTimeout);
            Core::HwStatus::TagPtr getSequenceDone  (Core::HWContext&, int usTimeout);
            void                   checkHwStatus    (Core::HWContext &, bool &busy, bool &timedOut) const;
            void                   processSequenceHw(Core::HWContext&, Cosmos::ArrayOfInt &rdArr);
            void                   stopSequence     (Core::HWContext&);

            // Are events available
            bool hasEventGenAvailable() const;
            bool hasEventWaitAvailable() const;

            // generate/wait-for an event;  Subclass must register their intent if not already assigned.
            void addEventGen(Core::EventMessage&);
            void addEventWait(unsigned int timeout, Core::EventMessage&);

            // Synchronization control
            void addSyncPoint(bool start=false);

            void display(Core::HWContext &) const;
            void runFromFile(Core::HWContext&, const std::string &f); // Debug method to load and run from file.

        private: // Disallow copies of any kind.
            CpiDataSequencer(const CpiDataSequencer&);
            CpiDataSequencer &operator=(const CpiDataSequencer&);

            ~CpiDataSequencer(); // Only deletable by self destroy method.

            // Get Intent string for addEventGen and addEventWait
            std::string allocateEventGen();
            std::string allocateEventWait();

            CpiRegBus &_cpiRegBus;
            CpiDataSeqManager &_cpiDataSeqManager;

            Core::DataSequencer::State   _dataSequencerState; // object state
            unsigned int                 _memSize;            // number of 64-bit entries in SDRam
            unsigned int                 _startAddr;          // relative start address in SDRam
            unsigned int                 _expExecTimeUs;      // knowable exection time in usec
            std::vector<Cosmos::ulong64> _ucodeVector;        // Microcodes to be loaded into SDRam
            std::vector<Cosmos::ulong64> _mfifoVector;        // MFifo Result types
            std::vector<unsigned int>    _regRdIndexVector;   // for AccessTypeRegRd
            std::vector<int*>            _indRdAddrVector;    // for AccessTypeIndRd
            std::vector<int*>            _dmaRdAddrVector;    // for AccessTypeDmaRd
            Cosmos::ArrayOfInt           _mfifoArr;           // To hold measure results from HW
            Cosmos::BitMask              _allocMask;          // Used for EvGen(0..7) and EvWait(8..10);

            //-----------------------------------------------------------
            //-----------------------------------------------------------
            // EventFlag tag mechanism for DataSequencer coordination
            class EventFlagTag : public Core::HwStatus::Tag {
            public:
                EventFlagTag(unsigned int udly);

            private: // Disallow copies of any kind.
                EventFlagTag(const EventFlagTag&);
                EventFlagTag &operator=(const EventFlagTag&);

                ~EventFlagTag(); // Only deletable by baseclass destroy method.

                bool canMerge(Cosmos::MicroSecDelay::DelayItem*); // issues an exception
                int resolveDelay(bool okToSuspend); // issues an exception
            };

            Cosmos::ManagedObjectPointer<EventFlagTag> _managedEventFlagTag0;
            Cosmos::ManagedObjectPointer<EventFlagTag> _managedEventFlagTag1;
            Cosmos::ManagedObjectPointer<EventFlagTag> _managedEventFlagTag2;
            Cosmos::ManagedObjectPointer<EventFlagTag> _managedEventFlagTag3;
        };

        typedef Cosmos::ManagedObjectPointer<CpiDataSequencer> CpiDataSequencerPtr;
        typedef std::list<CpiDataSequencerPtr> CpiDataSequencerList;

        //-----------------------------------------------------------
        //-----------------------------------------------------------
        // Object for processing DataSequencer results
        class CpiSeqProcessor {
            const CpiDataSeqManager &_seqMgr;
        public:
            CpiSeqProcessor(CpiRegBus& regBus0, CpiRegBus& regBus, const CpiDataSeqManager &);
            ~CpiSeqProcessor();

            void processSequence(Core::HWContext&, CpiDataSequencer&, Cosmos::ArrayOfInt&);

        private: // Disallow copies of any kind.
            CpiSeqProcessor(const CpiSeqProcessor&);
            CpiSeqProcessor &operator=(const CpiSeqProcessor&);

            CpiRegBus &_cpiRegBus0; // required to write/read segment 0 registers
            CpiRegBus &_cpiRegBus;  // required to write/read my segment's registers
        };

        //-----------------------------------------------------------
        //-----------------------------------------------------------
        // Used for DataSequencer coordination (it is an exception if eventFlag > 3).
        class EventFlagItem : public Core::HwStatus::Item {
            CpiRegBus &_cpiRegBus;
            ~EventFlagItem(); // Only destructable by baseclass destroy method.
        public:
            EventFlagItem(CpiRegBus &bus, const std::string& name);

            bool isSet() const;
            bool operator==(const Item&) const;

        private:
            EventFlagItem(const EventFlagItem&);
            EventFlagItem &operator=(const EventFlagItem&);
        };

        typedef Cosmos::ManagedObjectPointer<EventFlagItem> EventFlagItemPtr;
        typedef std::map<std::string, EventFlagItemPtr, 
            Cosmos::KeyToken::caseLessStrComp> EventFlagItemMap;

        //-----------------------------------------------------------
        //-----------------------------------------------------------
        class CpiDataSeqManager {
            class DmaThreadMgr : public Cosmos::BasicThread {
                CpiRegBus &_cpiRegBus;
                Cosmos::ArrayOfInt &_dmaReadBuf;
                void Exec();
            public:
                DmaThreadMgr(CpiRegBus&, Cosmos::ArrayOfInt&);
                ~DmaThreadMgr();
            private:
                DmaThreadMgr (const DmaThreadMgr&);
                DmaThreadMgr &operator=(const DmaThreadMgr&);
            };
        public:
            CpiDataSeqManager(CpiRegBus &bus0, CpiRegBus &bus);
            ~CpiDataSeqManager();

            int getUid() { return _uid; }
            Core::DataSequencer* createDataSequencer();

            void init   (Core::HWContext&); // clears memory (destroys persistance)
            void reset  (Core::HWContext&); // recovers hw without destroying persistance

            void loadSequence   (Core::HWContext&, CpiDataSequencer&);
            int  startSequence  (Core::HWContext&, CpiDataSequencer&);
            void checkHwStatus  (Core::HWContext&, bool &busy, bool &timedOut) const;
            void processSequence(Core::HWContext&, CpiDataSequencer&, Cosmos::ArrayOfInt &rdArr);
            void stopSequence   (Core::HWContext&);

            void getEventFlagItemSet(std::set<Core::HwStatus::Item*> &) const;
            EventFlagItem *getEventFlagItem(std::string& name);
            Core::HwStatus::Event* getDoneEvent(unsigned int id);

            enum FailState {
                FS_NO_FAILS = 0,
                FS_SEG0_STATU_SQRAM_INIT_DONE = (1 <<  0)
            };
            FailState getState() const;

            void display(Core::HWContext &) const;
            void runFromFile(Core::HWContext&, const std::string &file); // Debug method to load and run from file.
            const DmaThreadMgr *getThrMgr() const { return _thrMgr; }

        private: // Disallow copies of any kind.
            CpiDataSeqManager(const CpiDataSeqManager&);
            CpiDataSeqManager &operator=(const CpiDataSeqManager&);

            void addState(FailState state);
            void setState(FailState state);
            void clearErrors(Core::HWContext&);
            void getFreeMem(CpiDataSequencer*);

            CpiRegBus &_cpiRegBus0; // required to write/read segment 0 registers
            CpiRegBus &_cpiRegBus;  // required to write/read my segment's registers

            int _uid;
            FailState _failState;

            Core::HwStatus::Event* _dsqDoneEventA;
            Core::HwStatus::Event* _dsqDoneEventB;
            Core::HwStatus::Event* _dsqDoneEventC;
            Core::HwStatus::Event* _dsqDoneEventD;

            EventFlagItemMap _eventFlagMap;

            CpiDataSequencerPtr _endOfMemDataSeq;
            CpiDataSequencerList _cpiDataSequencerList;
            DmaThreadMgr *_thrMgr;
        };
    }
}
#endif //_PHOENIX_CPI_DATASEQ_H_
