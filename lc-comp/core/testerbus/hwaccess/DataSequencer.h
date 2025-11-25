/*************************************************************************\
* (c) Copyright 2002-2015, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

#pragma once

#include "testerbus/eventbus/EventMessage.h"
#include <sys/time.h> // GCC 4.3 requires this to see timeval

namespace LTXC
{
    namespace Core {

        //------------------------------------------------------------------
        // The managed DataSequencer recorder/player, and data store.
        // A derived class provides the hardware interface.
        // Supports posted reads using MeasureFifo(for reads).
        class DataSequencer : public Register {
            mutable Cosmos::AtomicCounter _refCount;
        protected:
            virtual ~DataSequencer(); // Only deletable by self destroy method.
        public:
            DataSequencer(Register &reg, unsigned int sz=64);

            RegisterBus &_regBus() const { return Register::_regBus(); } // call base class method

            enum State {
                Uninitialized = 0,

                Translated    = (1 << 0),
                MemAllocated  = (1 << 1),
                MemLoaded     = (1 << 2),
                Started       = (1 << 3),

                Processed     = (1 << 4),
                LoadError     = (1 << 5),
                StartError    = (1 << 6),
                ProcessError  = (1 << 7),

                HasError = LoadError | StartError | ProcessError
            };

            // Managed object control
            signed int getRefCount() const;
            void incRefCount();
            void destroy();

            // Object management.
            void  clear();
            void  reserve(int rSize);
            int   capacity() const { return _tbl.size(); }
            int   size() const { return _used; }
            int   requestedRds() const { return _requestedRds; }
            const BufferedAccessArray &getBufferedAccessArray() const { return _tbl; }

            // DataSequencer buffers issue exception if Bus changes once established for buffer.
            void setRegisterBus(RegisterBus&);
            void setResource(const Resource&);

            // Write data accumulates / Dma expands into <BufferedAccessData>_tbl.
            void    write (unsigned int func, unsigned int val);
            void  write64 (unsigned int func, Cosmos::ulong64);
            void dmaWrite (unsigned int func, const Cosmos::ConstArrayOfInt&);
            void dmaScatter(const ConstDmaScatterArray&);
            void memBlkWrite(unsigned int baseOffs, const Cosmos::ConstArrayOfInt&);

            // Posted Dma data must live as long as DataSequencer.
            void postDmaWrite (unsigned int func, const Cosmos::ConstArrayOfInt&);
            void postDmaScatter(const ConstDmaScatterArray&);
            void postDmaScatter(const DmaScatterBuffer&);

            // Reads post until block is processed.
            int  postRead(unsigned int func); // Returns index used for retrieval
            void postRead(unsigned int func, unsigned int &val);
            void postDmaRead  (unsigned int func, Cosmos::ArrayOfInt&);

            // Memory-Block Write/Read, uses incrementing address for each array element.
            void postMemBlkWrite(unsigned int baseOffs, const Cosmos::ConstArrayOfInt&);
            void postMemBlkRead (unsigned int baseOffs, Cosmos::ArrayOfInt&);

            // Setups to control DMA timeout value
            void estDmaRate(unsigned int rate); // Sets estimated DMA transfer rate for calculating timeout

            // Tags used for process validation.
            HwStatus::TagPtr getTag(unsigned int usDly);
            HwStatus::TagPtr getTimer(unsigned int id, unsigned int usDly);
            void waitForTag(HwStatus::TagPtr);

            // Once processed read data can be retrieved.
            void initPostRead(int reservedWordCount=16);
            bool isProcessed() const { return _processed; }
            unsigned int retrieveRead(int id);

            // Reads issue an exception, readPosting must be used.
            unsigned int read(unsigned int func);
            Cosmos::ulong64 read64(unsigned int func);
            void dmaRead  (unsigned int func, Cosmos::ArrayOfInt&);
            void memBlkRead (unsigned int baseOffs, Cosmos::ArrayOfInt&);

            // DataSequencer processing
            void             closeRecording (Core::HWContext &);
            void             loadSequence   (Core::HWContext &, Core::EventMessage&);
            HwStatus::TagPtr startSequence  (Core::HWContext &, int usTimeout=1000);   // returns active tag
            void             processResults (Core::HWContext &);

            virtual HwStatus::TagPtr getSequenceDone(Core::HWContext &, int usTimeout=100000)=0; // returns done tag
            virtual void             checkHwStatus  (Core::HWContext &, bool &busy, bool &timedOut) const=0;
            virtual void             stopSequence   (Core::HWContext &)=0;

            virtual void display(Core::HWContext &) const;

            //------------------------------
            // Hardware access and control
            //------------------------------

            // State, execution, and storage info
            virtual State getState() const=0;
            virtual unsigned int getMemSize() const=0;
            virtual unsigned int getExpExecTimeUs() const=0;

            // Are generate/wait for events available
            virtual bool hasEventGenAvailable() const { return false; }
            virtual bool hasEventWaitAvailable() const { return false; }

            // generate/wait-for an event;  Subclass must register their intent if not already assigned.
            virtual void addEventGen(Core::EventMessage&)= 0;
            virtual void addEventWait(unsigned int timeout, Core::EventMessage&)= 0;

            // Synchronization control
            virtual void addSyncPoint(bool start=false)=0;

            //------------------------------------------------------------------
            // Provides a HwStatus::Tag that participates in a Sequence.
            //  stores getTag usDly argument (as parent's Tag::_usDly) for Data Sequencer playback.
            // Tags must be consumed by waitForTag or be accumulated in the HWContext usDelay
            //  and then processed by closeRecording (locally or at parent Coordinator)
            // usDelay.wait() calls with an active tag, will issue an exception.
            class DataSeqTimerCapture : public HwStatus::Tag {
                DataSequencer &_parent;
                int _id; // >0 : Timer# / active.
                bool canMerge(Cosmos::MicroSecDelay::DelayItem*); 
                int resolveDelay(bool); // issues an exception if active.
                virtual ~DataSeqTimerCapture() {}; // Only deletable by baseclass destroy method.
            public:
                DataSeqTimerCapture(unsigned int usDly, int id, DataSequencer&);
                void setNewDly(unsigned int usDly);
                void consumeTag(bool process);
            private: // Disallow copies of any kind.
                DataSeqTimerCapture(const DataSeqTimerCapture&);
                DataSeqTimerCapture &operator=(const DataSeqTimerCapture&);
            };

            //--------------------------------------------------------------------
        protected:
            // DataSequencer processing
            virtual void             loadSequenceHw   (Core::HWContext &, Core::EventMessage&)=0;
            virtual HwStatus::TagPtr startSequenceHw  (Core::HWContext &, int usTimeout)=0; // returns active tag
            virtual void             processSequenceHw(Core::HWContext &, Cosmos::ArrayOfInt &rdArr)=0;

        private: //!< disallow copies of any kind.
            DataSequencer(const DataSequencer&);
            DataSequencer &operator=(const DataSequencer&);

            RegisterBus *_ownerBus;      // our RegisterBus
            bool _active;                // true when recording a sequence

            BufferedAccessArray _tbl;    // array of data sequencer instructions
            int _used;                   // size of _tbl
            int _buildCount;             // used to check if we need to call loadSequence
            int _updateCount;            // incremented when _tbl grows

            Cosmos::ArrayOfInt _rdRslts; // Posted read results.
            int _requestedRds;           // number of posted read results
            bool _processed;             // true when posted reads are ready to retrieve

            Cosmos::ManagedObjectPointer<DataSeqTimerCapture> _managedTimerTag1;
            Cosmos::ManagedObjectPointer<DataSeqTimerCapture> _managedTimerTag2;
            
            void _checkSize(int needed);
        };

        typedef Cosmos::ManagedObjectPointer<DataSequencer> DataSequencerPtr;

        //------------------------------------------------------------------
        // Coordinates a set of DataSequencers
        class DataSeqCoordinator : public Register {
        public:
            DataSeqCoordinator(const std::string &seqName, int seqUsTimeout);
            virtual ~DataSeqCoordinator();

            //------------------------------------------
            // Operations on individual DataSequencers
            //------------------------------------------

            // Object management
            void reserve(int rSize);
            int  capacity() const;
            int  size() const;
            int  requestedRds() const;
            const BufferedAccessArray &getBufferedAccessArray() const;

            void setResource(const Resource&);

            // Write data accumulates / Dma expands into <BufferedAccessData>_tbl.
            void    write (unsigned int func, unsigned int val);
            void  write64 (unsigned int func, Cosmos::ulong64);
            void dmaWrite (unsigned int func, const Cosmos::ConstArrayOfInt&);
            void dmaScatter(const ConstDmaScatterArray&);
            void memBlkWrite(unsigned int baseOffs, const Cosmos::ConstArrayOfInt&);

            // Posted Dma data must live as long as DataSequencer.
            void postDmaWrite (unsigned int func, const Cosmos::ConstArrayOfInt&);
            void postDmaScatter(const ConstDmaScatterArray&);
            void postDmaScatter(const DmaScatterBuffer&);

            // Reads post until block is processed.
            void postRead(unsigned int func, unsigned int &val);
            void postDmaRead  (unsigned int func, Cosmos::ArrayOfInt&);

            // Memory-Block Write/Read, uses incrementing address to for each array element.
            void postMemBlkWrite(unsigned int baseOffs, const Cosmos::ConstArrayOfInt&);
            void postMemBlkRead (unsigned int baseOffs, Cosmos::ArrayOfInt&);
            
            // Setups to control DMA timeout value
            void estDmaRate(unsigned int rate); // Sets estimated DMA transfer rate for calculating timeout
            
            // Once processed read data can be retrieved.
            void initPostRead(int reservedWordCount=16);

            // Reads issue an exception, readPosting must be used.
            unsigned int read(unsigned int func);
            Cosmos::ulong64 read64(unsigned int func);
            void dmaRead  (unsigned int func, Cosmos::ArrayOfInt&);
            void memBlkRead (unsigned int baseOffs, Cosmos::ArrayOfInt&);

            //------------------------------------------
            // Specialized control of DataSequencers
            //------------------------------------------

            // Clears private variables and calls clear on all DataSequencers
            void clear();

            void releaseEventFolder(Core::HWContext &);

            // If regBus seen for first time create new DataSequencer,
            // call setRegisterBus on it,
            // save it in map indexed by regBus's UID,
            // and synchronize with other DataSequencers.
            void setRegisterBus(RegisterBus&);

            // Map DataSequencer's return index to a unique lookup index.
            int postRead(unsigned int func);
            unsigned int retrieveRead(int id);

            // Add synchronization generate/wait pairs to all DataSequencers
            // to force them all to stop until all are ready to proceed together.
            void addSync();

            // The following methods need special handling:
            // If _dataSequencer is not NULL call it otherwise cache the request in the order received.
            // If _dataSequencer gets instantiated then record and delete the cached requests.
            // At startSequence perform appropriate CPU action for any unrecordered requests.
            HwStatus::TagPtr getTag(unsigned int usDly);
            HwStatus::TagPtr getTimer(unsigned int id, unsigned int usDly);
            void waitForTag (HwStatus::TagPtr);
            void waitForTag2(HwStatus::TagPtr, bool doAddSync); // Specialized version for DSeqMicroSecDelay::wait()
            void waitForTrigger (Core::HWContext &hwc, Core::EventMessage &evtMsg);
            void generateTrigger(Core::HWContext &hwc, Core::EventMessage &evtMsg) ;
            void clearHistory   (Core::HWContext &hwc, Core::EventMessage &evtMsg);
            bool hasOccured     (Core::HWContext &hwc, Core::EventMessage &evtMsg);

            // Extract accumulated waitTags from HWContext
            // Add a final synchronization generate/wait pair
            // and call closeRecording on all DataSequencers.
            // Required prior to loadSequence.
            void closeRecording(Core::HWContext &);

            // Identify participants for synchronization 
            // and call loadSequence on all DataSequencers
            // Required prior to startSequence
            void loadSequence(Core::HWContext &);

            // Register the "DsqDone" event folder, start all of the DataSequencers
            // collecting their "active" tags, wait for them all to be active,
            // and generate the "DsqDone" event.
            // Required prior to processResults
            HwStatus::TagPtr startSequence(Core::HWContext &);

            // Return the SeqenceDone tags from the DataSequencers.
            // Caller must verify not busy and not timed out before calling processResults.
            HwStatus::TagPtr getSequenceDone(Core::HWContext &, int usTimeout=100000);

            // Check hardware for busy and timed-out on all of the DataSequencers
            void checkHwStatus(Core::HWContext &, bool &busy, bool &timedOut) const;

            // Returns true only if all DataSequencers are processed.
            bool isProcessed() const;

            // Call processResults on all of the DataSequencers
            void processResults (Core::HWContext &);

            // Call stopSequence on all of the DataSequencers
            void stopSequence (Core::HWContext &);

            const std::string &getName()      const { return _name; }
            unsigned int       getUsTimeout() const { return _seqUsTimeout; }
            unsigned int       getUid()       const { return _uid; }

            void display(Core::HWContext &) const;

        private:
            //!< disallow copies of any kind.
            DataSeqCoordinator(const DataSeqCoordinator&);
            DataSeqCoordinator &operator=(const DataSeqCoordinator&);

            RegisterBus &_regBus() const;
            void createEventFolder();
            DataSequencer &getDataSequencer() const; // throws if _dataSequencer is NULL

            // Synchronization and trigger helpers
            void getEventMessageInfo(const Cosmos::PooledString &evtMsgName, int &syncId, std::string& intentStr);

            const std::string  _name;
            const unsigned int _seqUsTimeout;
            const unsigned int _uid;

            DataSequencer *_dataSequencer; // the current DataSequencer

            bool _closed;
            bool _loaded;
            bool _started;
            bool _timedOut; // for sw emulation of waitForTrigger

            unsigned int _lastDsqUid;    // the last DataSeqUid used in setRegisterBus
            unsigned int _numSyncPoints; // the number of calls to addSyncPoint()
            unsigned int _retrieveIndex; // track DataSecRec retrieve index

            std::vector <std::pair<DataSequencer*, int> > _dataSequencerRetrieveVector; // lookup for postRead(unsigned int func)

            Cosmos::BitMask _activeSites;
            Core::Resource _activeResources;
            Core::EventFolder  *_dsqEventFolder;
            Core::EventMessage *_dsqStartEventMessage;

            typedef std::map<int, DataSequencerPtr> DataSequencerMap;
            DataSequencerMap _dataSequencerMap;
            
            // Match waitForTag with the DataSequencer that returned getTag
            typedef std::map<Core::HwStatus::TagPtr, DataSequencerPtr> GetTagMap;
            GetTagMap _getTagMap;

            //--------------------------------------
            // Cache requests until _dataSequencer is defined.
            class CachedRequest 
            {
            protected:
                CachedRequest() {}
                virtual ~CachedRequest() {}
            private:
                // disallow copies of any kind.
                CachedRequest(const CachedRequest&);
                CachedRequest &operator=(const CachedRequest&);
            };

            class CachedGetTagRequest : public CachedRequest
            {
            public:
                CachedGetTagRequest(unsigned int udly)
                    : _tag(new Core::BasicDelayTag(udly)), _udly(udly) {}
                ~CachedGetTagRequest() {}
                Core::HwStatus::TagPtr getTag() { return _tag; }
                unsigned int getUdly() { return _udly; }
            private:
                // disallow copies of any kind.
                CachedGetTagRequest(const CachedGetTagRequest&);
                CachedGetTagRequest &operator=(const CachedGetTagRequest&);
                Core::HwStatus::TagPtr _tag;
                unsigned int _udly;
            };
    
            class CachedGetTimerRequest : public CachedRequest
            {
            public:
                CachedGetTimerRequest(unsigned int id, unsigned int udly)
                    : _tag(new Core::BasicDelayTag(udly)), _id(id), _udly(udly) {}
                ~CachedGetTimerRequest() {}
                Core::HwStatus::TagPtr getTag() { return _tag; }
                unsigned int getId() { return _id; }
                unsigned int getUdly() { return _udly; }
            private:
                // disallow copies of any kind.
                CachedGetTimerRequest(const CachedGetTimerRequest&);
                CachedGetTimerRequest &operator=(const CachedGetTimerRequest&);
                Core::HwStatus::TagPtr _tag;
                unsigned int _id;
                unsigned int _udly;
            };

            class CachedWaitForTagRequest : public CachedRequest
            {
            public:
                CachedWaitForTagRequest(Core::HwStatus::TagPtr tag) 
                    : _tag(tag) {}
                ~CachedWaitForTagRequest() {}
                Core::HwStatus::TagPtr getTag() { return _tag; }
            private:
                // disallow copies of any kind.
                CachedWaitForTagRequest(const CachedWaitForTagRequest&);
                CachedWaitForTagRequest &operator=(const CachedWaitForTagRequest&);
                Core::HwStatus::TagPtr _tag;
            };

            class CachedWaitForTrigRequest : public CachedRequest
            {
            public:
                CachedWaitForTrigRequest(Core::HWContext &hwc, Core::EventMessage &evtMsg)
                    : _hwc(hwc), _evtMsg(evtMsg) {}
                ~CachedWaitForTrigRequest() {}
                Core::HWContext &getHWContext() { return _hwc; }
                Core::EventMessage &getEventMessage() { return _evtMsg; }
            private:
                // disallow copies of any kind.
                CachedWaitForTrigRequest(const CachedWaitForTrigRequest&);
                CachedWaitForTrigRequest &operator=(const CachedWaitForTrigRequest&);
                Core::HWContext &_hwc;
                Core::EventMessage &_evtMsg;
            };

            class CachedGenTrigRequest : public CachedRequest
            {
            public:
                CachedGenTrigRequest(Core::HWContext &hwc, Core::EventMessage &evtMsg)
                    : _hwc(hwc), _evtMsg(evtMsg) {}
                ~CachedGenTrigRequest() {}
                Core::HWContext &getHWContext() { return _hwc; }
                Core::EventMessage &getEventMessage() { return _evtMsg; }
            private:
                // disallow copies of any kind.
                CachedGenTrigRequest(const CachedGenTrigRequest&);
                CachedGenTrigRequest &operator=(const CachedGenTrigRequest&);
                Core::HWContext &_hwc;
                Core::EventMessage &_evtMsg;
            };

            typedef std::vector<CachedRequest *> CachedRequestVector;
            CachedRequestVector _cachedRequestVector;

            typedef std::map<Core::HwStatus::TagPtr, Core::HwStatus::TagPtr> CachedGetTagMap;
            CachedGetTagMap _cachedGetTagMap; // maps cached TagPtr to real one

            // These are used if we need to emulate DataSequencer for getEventMessageInfo.
            int _availSyncId; // HwEvent Sync ID

            typedef std::map<Cosmos::PooledString, int> EventMessageMap; // <evtMsgName, syncId>
            EventMessageMap _eventMessageMap;
        };

        //------------------------------------------------------------------
        // Data Sequencer MicroSecDelay

		class DSeqMicroSecDelay : public Cosmos::MicroSecDelay {
		public:
			DSeqMicroSecDelay();
			~DSeqMicroSecDelay();

            DSeqMicroSecDelay &operator=(const Cosmos::MicroSecDelay&); // throws an exception
            DSeqMicroSecDelay &operator|=(const Cosmos::MicroSecDelay&); // throws an exception

            DSeqMicroSecDelay &operator=(unsigned int useconds);
            DSeqMicroSecDelay &operator|=(unsigned int useconds);

            DSeqMicroSecDelay &operator=(DelayItemPtr);
            DSeqMicroSecDelay &operator|=(DelayItemPtr);

			bool isDone(); // throws an exception
			void wait();
            void clear();  // throws an exception
			unsigned int remaining() const; // throws an exception
		};
    }
}
