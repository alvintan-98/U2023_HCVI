#pragma once
/*************************************************************************\
* (c) Copyright 2021-2021, Cohu Corporation                               *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in writing *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.                All Rights Reserved. *
\*************************************************************************/
// 
// NamedBuffer::BufferManager- A singleton manager that manages the DataBuffer area
// FIXME TODO multipin exec not needed now but may be used for future project extension
// 
#include "cosmlib/array/ArrayDefinitions.h"
#include "cosmlib/bitmask/BitMask.h"
#include "cosmlib/thread_support/FutureData.h"
#include "cosmlib/token/NameToken.h"
#include "data_buffer/DataBuffer.h"
#include <memory>

namespace LTXC {
    using ulong64 = Cosmos::ulong64;

    namespace NamedBuffer { 

        // Helper typedefs.
        typedef std::map<Cosmos::KeyNameToken::Index, std::string> AttributeTable;
        typedef std::vector<std::string> StringList;
        typedef std::vector<DataBuffer::PinId> PinIdList;

        //-------------------------------------------------------------------------

        class RuntimeManager {
        public:
            friend std::ostream &operator<<(std::ostream &stm, RuntimeManager const &self);
            void displayStatus(std::ostream &ostm, bool isDetail);
            enum { MarkForDelete                = 0x0001, // Buffer marked for deletion.
                   PerSliceExec                 = 0x0002,
                   MultiPinTrig                 = 0x0004,  // Set when multiPinExec started
                   AvailableForGarbageCollection= 0x0008,  // Set in clearData if forceDelete is not chosen
            };

            class TestGroup {
                ulong64 _groupId;
            protected:
                TestGroup(ulong64);
            public:
                TestGroup();
                virtual ~TestGroup(); // Allow null group specialization.
                TestGroup(const TestGroup&);
                TestGroup &operator=(const TestGroup&);

                ulong64 groupId() const { return _groupId; }
                bool operator<(const TestGroup &rhs) const { return _groupId < rhs._groupId; }
            };
            typedef std::map<ulong64, TestGroup> ThreadGroupMap; // ThreadId(pthread_self) -> TestGroup

            class NamedBuffer;
            class DataLink { // DataLink object. Owns linkage to memoryPool data.
                TestGroup      _testGroup; // Test group that this buffer belongs to.
                NamedBuffer   &_parent;    // Our Parent NamedBuffer.
                const DataBuffer::PinId _pinId; // Our pinId.
                const ulong64  _uid;       // Creation Id. 
                ulong64        _usageId;   // UsageId (updates each time buffer is grabbed).
                
                enum { IsComplete  = 0x0001, // Buffer marked as complete (all data is written to buffer that will be for current testGroup).
                       WasLaunched = 0x0002 // flag used in the _perPinExec int field.
                };
                int      _flags;
                unsigned _numSlices;   // User requested num slices
                ulong64  _sliceSize;   // User requested slice size
                ulong64  _actualBytes; // Actual size. (mempool may bump the size larger).
                ulong64  _availBytes;  // Num bytes with filled in data (that we know about)

                void    *_dataPtr;  // Data pointer to pool data.

                // Exec maps. map.second is Launch status. Launch happens on availByte / completion update.
                std::map<DataBuffer::BufferExec*, Cosmos::BitMask> _perSliceExecs; 
                std::map<DataBuffer::BufferExec*, int>             _perPinExecs;
                void _setForReExecution(); 
                void _launchNeededExecs(Cosmos::Mutex::Lock&);

                mutable Cosmos::Mutex                  _dataMu;    // Data lock.
                mutable Cosmos::Mutex::WakeupCondition _wakeupFlg; // Wakeup flag for alloc size update.

                Cosmos::AtomicCounter _refCount;

                ~DataLink(); // Can only be deleted when refcount goes to 0.
            public:
                friend std::ostream &operator<<(std::ostream &stm, DataLink const &self);

                DataLink(NamedBuffer&, const TestGroup&, const DataBuffer::PinId&, ulong64 uid);

                void incRefCount() { _refCount.inc(); }
                void destroy()     { if (_refCount.dec()) delete this; }
                unsigned int getRefCount() const { return _refCount.get(); }
                
                const TestGroup         &getTestGroup() const { return _testGroup; } 
                NamedBuffer             &getParent()    const { return _parent; }
                const DataBuffer::PinId &getPinId()     const { return _pinId; }
                const ulong64            getUid()       const { return _uid; }

                DataBuffer::DataType getDataType() const { return _parent.getDataType(); }
                bool              hasData() const { return _dataPtr != 0; }
                std::size_t getDataTypeBytes() const;

                // These lock on access to support threading.
                bool isComplete() const;
                unsigned int getNumSlices() const;
                unsigned int getSliceSize() const;
                ulong64 getUsageId() const;
                void   *accessData() const; // Getting pointer is only thing locked. 
                void   *accessData();       // Getting pointer is only thing locked. 
                ulong64 requestedBytes() const;
                void resize(const TestGroup&, unsigned int numSlices, ulong64 sliceSize); // Re allocs datapointer if needed, always sets availSize to 0.
                ulong64 availBytes() const;
                void setAvailBytes(ulong64 numBytes, bool complete=false); // Wakes up waiting threads if any.  If size goes past allocated, trigger Cosmos exception.
                void markComplete(); // Wakes up waiting threads if any.  If size goes past allocated, trigger Cosmos exception.
                ulong64 waitFor(ulong64 targetBytes, double timeOut) const; // Waits till availBytes reaches target, or hits timeout. Returns availBytes.
                void clearExecAssignment(DataBuffer::BufferExec*);
                void assignExecObj(DataBuffer::BufferExec*, bool perSlice);
                void reEnableExecution(); 

                DataLink(const DataLink&) = delete; // No copies
                DataLink &operator=(const DataLink&) = delete; // No assignment
            };
            typedef Cosmos::ManagedObjectPointer<DataLink> DataLinkPtr;

            class NamedBuffer { // Internal named buffer object.  Contains all knowledge and reference to current data.
                const std::string &_name; // Pointer to name in manager map table.
                const ulong64      _uid; // UniqueId.
                AttributeTable     _attributes;
                ulong64            _usageId;   // UsageId (updates each time buffer is modified).

                enum { MarkForDelete                = 0x0001, // Buffer marked for deletion.
                       PerSliceExec                 = 0x0002,
                       MultiPinTrig                 = 0x0004,  // Set when multiPinExec started
                       AvailableForGarbageCollection= 0x0008,  // Set in clearData if forceDelete is not chosen
                };
                int                _flags;
                DataBuffer::DataType _dataType; // User requested DataType

                std::map<DataBuffer::BufferExec*, int> _assignedExecs; // Assigned Exec methods and type (perSlice / perPin).
                std::map<void*, int> _multiPinExecs; //DataBuffer::MultiPinExec *; // Exec method  // FIXME TODO multipin exec

                typedef std::map<unsigned int, DataLink*> PinDataTable; // [PinId::uid] Our table is a self managed object pointer.
                PinDataTable       _dataTable; // Global data is linked to nullPinId.
            public:
                friend std::ostream &operator<<(std::ostream &stm, NamedBuffer const &self);

                NamedBuffer(const std::string&, ulong64, DataBuffer::DataType dataType);
                ~NamedBuffer();

                void clearData(bool markDeleted=false, bool forceDelete=false); // Delete all content and possibly mark for deletion.
                void markAsActivated();
                bool markedForDeletion() const { return _flags & MarkForDelete; }
                DataBuffer::DataType getDataType() const { return _dataType; }
                void setDataType(DataBuffer::DataType dataType);
                static const char * getDataTypeName(DataBuffer::DataType dataType);
                int getFlags();

                // Not internally thread safe.  Intended for usage within outer lock.
                const AttributeTable &getAttributes() const { return _attributes; }
                const std::string    &getAttribute(const Cosmos::NameToken&) const;

                // Thread safe interface.
                const std::string &getName() const { return _name; } // Name is const once created so is thread-safe.
                ulong64 getUid() const { return _uid; }

                std::string queryAttribute(const Cosmos::NameToken&) const; // Thread safe versions do lock before access.
                void setAttribute(const Cosmos::NameToken&, const std::string&);
                ulong64 getUsageId() const;

                DataLink *getDataLink(const TestGroup&, const DataBuffer::PinId&); // Always returns a datalink object.
                DataLink *findDataLink(unsigned long long pinUid) const;

                void assignExecObj(DataBuffer::BufferExec*, bool perSlice);
                void assignMultiPinExec(void *); //DataBuffer::MultiPinExec*);
                void clearExecAssignment(DataBuffer::BufferExec*);
                void clearMPinExecAssignment(void *); //DataBuffer::MultiPinExec*);
                void reEnableExecution();

                bool hasActiveData() const; // DataLinks exist with data.
                PinIdList availablePins(bool withData=true) const;
                StringList getPerPinExecs() const;
                StringList getPerSliceExecs() const;
                StringList getMultiPinExecs() const;
                
                NamedBuffer(const NamedBuffer&) = delete; // No copies
                NamedBuffer &operator=(const NamedBuffer&) = delete; // No assignment
            };

            class BufferStuffer : public DataBuffer::BufferHandle {
            public:
                BufferStuffer(DataLink*, bool isWritable);
                BufferStuffer(DataBuffer::BufferHandle const &);
                ~BufferStuffer();
                DataLink *getDataLink() const;
            };

            class BufferWriter : public DataBuffer::BufferHandle {
                const ulong64    _uid;
                const TestGroup  _testGroup;
            public:
                BufferWriter(const DataBuffer::BufferHandle&, const TestGroup&);
                virtual ~BufferWriter();
            
                ulong64 getUid() const { return _uid; }  // Uid of this context object.
                TestGroup getTestGroup() const { return _testGroup; }
                void setArraySize(unsigned int sliceSize, unsigned int numSlices);
                void setAvailableBytes(unsigned long long, bool isComplete);
                void setDataComplete(bool isComplete);

                BufferWriter(const BufferWriter&) = delete;
                BufferWriter &operator=(const BufferWriter&) = delete;
            };

            class ExceptionData { 
                TestGroup             _testGroup;
                std::string           _execName;
                std::string           _parBuffer;
                ulong64               _bufUid;
                DataBuffer::PinId     _pinId;
                Cosmos::ErrorData     _errData;
                Cosmos::ErrorDataList _subErrs;
            public:
                ExceptionData(const TestGroup&, const std::string&, const NamedBuffer*, const DataBuffer::PinId&, const Cosmos::ErrorData&);
                ~ExceptionData();
                void setSubErrors(const Cosmos::ErrorDataList&);
                const TestGroup           &getTestGroup() const { return _testGroup; }
                const std::string        &getMethodName() const { return _execName; }
                const std::string        &getBufferName() const { return _parBuffer; }
                ulong64                       getBufUid() const { return _bufUid; }
                const DataBuffer::PinId       &getPinId() const { return _pinId; }
                const Cosmos::ErrorData   &getErrorData() const { return _errData; }
                const Cosmos::ErrorDataList &getSubErrs() const { return _subErrs; }

                ExceptionData(const ExceptionData&) = delete;
                ExceptionData &operator=(const ExceptionData&) = delete;
            };

            static RuntimeManager &get();

            ulong64 getActivationId();
            NamedBuffer &createBuffer(const char *bufferName, DataBuffer::DataType dataType=DataBuffer::DataType::NonData); // Create / return existing buffer.
            void deleteBuffer(const char *bufferName);
            bool garbageCollect();
            NamedBuffer *findBuffer(const char *bufferName) const; //returns null if buffer does not exist

            void registerExecObject(DataBuffer::BufferExec&);
            void deleteExecObject(DataBuffer::BufferExec&);
            //void registerExecObject(MultiPinExec&);

            void assignExec        (char const *buffName, char const *execName, bool perSlice); // global/pin data
            void assignMultiPinExec(char const *buffName, char const *execName);

            void triggerLaunch(DataLink*, DataBuffer::BufferExec*, const Cosmos::BitMask &sliceIds);
            void triggerLaunch(DataLink*, void*);// FIXME TODO multipin exec

            DataBuffer::PinId const *createPinId(char const *pinName, int utlId, int siteId); // returns new PinId
            const DataBuffer::PinId *findPinId(int uidKey) const; // finds PinId or returns 0
            const DataBuffer::PinId *findPinId(std::string const& pinName, int site) const; // finds PinId or returns 0
            const TestGroup &getCurrentThreadGroupId();

            StringList getBufferNames(bool allKnown=false) const; // Returns all incontext buffers by default
            StringList getPinNames() const; // Returns all known pin names
            std::vector<DataBuffer::PinId> getPinIds() const; // Returns all known pin ids
            void displayPinIds(std::ostream &stm) const; // Returns all known pin ids
            std::vector<int> getPinUniqueIds() const; // Returns all known pin unique ids
            std::vector<int> getPinSiteIds(const std::string& pinName) const; // Returns all known site ids for pinName passed in
            void clearForStartOfTest(); // Clear runtime tables for each StartOfTest.
            void clearPinMaps();        // Clear pinMaps at AdapterBoard build time.

            RuntimeManager(const RuntimeManager&) = delete;
            RuntimeManager &operator=(const RuntimeManager&) = delete;

            //-----------------------------------------------------------------------------------
        private:

            RuntimeManager();  // The table can only be created by our singleton get interface.
            ~RuntimeManager();

            class ThreadExec : public Cosmos::FutureData {
                const TestGroup           _testGroup;
                NamedBuffer              &_parent;
                DataBuffer::BufferHandle *_handle;
                DataBuffer::BufferExec   *_method;
                void* _mpinExec; // FIXME TODO multipin exec

                ThreadGroupMap::iterator _threadMapItr;
                TestGroup _priorGroup; // Prior testGroup for thread to restore on exit.
            public:
                ThreadExec(const TestGroup&, NamedBuffer&, DataBuffer::BufferHandle &, DataBuffer::BufferExec*, void*);
                ~ThreadExec();
                void UserCode();
                ThreadExec(const ThreadExec&) = delete; // No copies.
                ThreadExec &operator=(const ThreadExec&) = delete; // No assignment.
            };
            typedef Cosmos::ManagedObjectSet<ThreadExec> ActiveExecutions;

            // Runtime thread to TestGroup id lookup.
            ThreadGroupMap   _threadGroupMap; // pthreadId -> TestGroup. Used to maintain testGroup ownership of DataLink.
            ActiveExecutions _activeExecs;    // Active ThreadExec objects.

            // Known items, with user control
            typedef std::map<std::string, NamedBuffer*> NamedBufferTable;
            typedef std::map<std::string, DataBuffer::BufferExec*> BufferExecTable;
            typedef std::map<std::string, void*/*DataBuffer::MultiPinExec*/> MultiPinExecTable;
            NamedBufferTable  _knownBuffers;
            BufferExecTable   _knownExecs;
            MultiPinExecTable _multiPinExecs;

            // Pin lookup tables:  cleared on AdapterBoard rebuild.
            std::set<std::string> _knownPins; // set<pinName>   PinId::_pinName points to this unique storage
            class PinIdD : public DataBuffer::PinId {
            public:
                PinIdD(char const *name, unsigned int uniqueId, int utlId, int siteId) :
                    DataBuffer::PinId(name, uniqueId, utlId, siteId) {}
            };
            // must use unique_ptr to keep same ptr because vector may move it's table
            std::vector<std::unique_ptr<PinIdD> > _knownPinIds; // [PinId::_uniqueId], [0]=getNullId()

            // Runtime logging tables:  Cleared at each start of test.
            std::map<TestGroup, std::set<std::string> >       _associatedBuffers;
            std::map<TestGroup, std::vector<ExceptionData*> > _execErrors;
            std::set<std::string> _buffersToDelete; // NamedBuffers to check for deletion at next start of test.
        };
    }
}
