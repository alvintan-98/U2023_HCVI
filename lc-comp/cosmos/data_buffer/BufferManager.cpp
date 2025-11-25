/*************************************************************************\
* (c) Copyright 2021-2021, Cohu Corporation                               *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in writing *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.                All Rights Reserved. *
\*************************************************************************/

#include "data_buffer/BufferManager.h" // Assure can build standalone.
#include "cosmlib/thread_support/ThreadTagger.h"
#include "cosmlib/token/NameTokenTree.h"
#include "data_buffer/MemoryPool.h"
#include "testerbus/hwaccess/HWContext.h"
#include "testerbus/hwaccess/RegisterBus.h"
#include "testerbus/instrument/InstrumentBase.h"
#include "testerbus/manager/BusManager.h"
#include "testerbus/manager/InstrumentTable.h"
#include <iomanip>
#include <iterator>
#include <sstream>

//#define DEBUG_DATABUFFER

#ifdef DEBUG_DATABUFFER
#include "cosmos/cosmlib/numeric/EngValue.h" 
#endif

//#define DEBUG_THREADEXEC

using namespace LTXC;
using NamedBuffer::RuntimeManager;
// warning: cannot using alias class NamedBuffer because there is a namespace od same name
using TestGroup    = RuntimeManager::TestGroup;
using DataLink     = RuntimeManager::DataLink;
using BufferStuffer= RuntimeManager::BufferStuffer;
using BufferWriter = RuntimeManager::BufferWriter;
using ExceptionData= RuntimeManager::ExceptionData;
using ThreadGroupMap= RuntimeManager::ThreadGroupMap;
using DataType     = DataBuffer::DataType;
using PinId        = DataBuffer::PinId;
using BufferHandle = DataBuffer::BufferHandle;
using BufferExec   = DataBuffer::BufferExec;

#ifndef DEBUG_THREADEXEC
#define DEBUG_THREADEXEC_COUT0(text) ;
#define DEBUG_THREADEXEC_COUT(text, ptr) ;
#else
#define DEBUG_THREADEXEC_COUT0(text) { \
  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext()); \
  hwc.getCOut()<<Cosmos::CpuTickTime().count()<<' '<<std::hex<<pthread_self()<<std::dec<<(text)<<std::endl; \
}
#define DEBUG_THREADEXEC_COUT(text, ptr) { \
  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext()); \
  hwc.getCOut()<<Cosmos::CpuTickTime().count()<<' '<<std::hex<<pthread_self()<<std::dec<<(text)<<(ptr)<<','<<(ptr)->getRefCount()<<std::endl; \
}
#endif

namespace {
  std::size_t const dataTypeBytes[] = {0, sizeof(double),
                                       sizeof(long long), sizeof(int), sizeof(short), sizeof(char),
                                       sizeof(unsigned long long), sizeof(unsigned int), sizeof(unsigned short), sizeof(unsigned char)};

    class ManagerRoot {
        class NullTestGroup : public TestGroup {
        public:
            NullTestGroup() : TestGroup(0) {} // Prevent startup deadlock.
            ~NullTestGroup() {}
        };

        ManagerRoot(): _activationId(0), _flags(0) {}
        ~ManagerRoot() {}
    public:
        static ManagerRoot &get() {
            static ManagerRoot *self(new ManagerRoot); // Compiler assures thread safe one-time allocation
            return *self;
        }

        Cosmos::Mutex   _mu;
        ulong64       _activationId;  // Incrementing Id used for uid creation.
        NullTestGroup _nullGroup;
        int _flags;

        ManagerRoot(const ManagerRoot&) = delete;
        ManagerRoot &operator=(const ManagerRoot&) = delete;
    };

    class ThreadActivator {
        ThreadActivator() {
            int numProc(Cosmos::ProcCpuInfo::reference().NumProcessors());
            numProc *= 2; // Reserve 2x num of CpuProcessors as nominal thread count.
            Cosmos::FutureData::ThreadPool::Reserve(numProc);
        }
        ~ThreadActivator() {}
    public:
        static ThreadActivator &get() {
            static ThreadActivator *self(new ThreadActivator); // Compiler assures thread safe one-time allocation
            return *self;
        }

        void launch(Cosmos::FutureData::Table &launchTbl) {
            Cosmos::FutureData::ThreadPool::TriggerExecution(launchTbl);
        }

        ThreadActivator(const ThreadActivator&) = delete;
        ThreadActivator &operator=(const ThreadActivator&) = delete;
    };

    DataType primitiveType(DataType dataType) {
    switch (dataType) {
    case DataType::I64Data:
    case DataType::I16Data:
    case DataType::I8Data:
      dataType = DataType::I32Data;
      break;
    case DataType::U64Data:
    case DataType::U16Data:
    case DataType::U8Data:
      dataType = DataType::U32Data;
      break;
    default: break;
    }
    return dataType;
    }
}

//------------------------------------------------------------------------------------------
RuntimeManager &RuntimeManager::get() 
{
    static RuntimeManager *self(new RuntimeManager);
    return *self;
}

RuntimeManager::RuntimeManager()
{
}

RuntimeManager::~RuntimeManager()
{
}

ulong64 RuntimeManager::getActivationId()
{
    ManagerRoot &root(ManagerRoot::get());
    Cosmos::Mutex::Lock lockit(root._mu);
    return ++root._activationId;
}

RuntimeManager::NamedBuffer &RuntimeManager::createBuffer(const char *name, DataType dataType) //TODO add defaulted parameter flag only set by DATABUFF.Create call
{
    std::string bufferName(name);
    if (bufferName.empty())
        COSMOS_USER_THROW(Cosmos::ValueSyntax, "UTL_DATABUFFER.createBuffer: Empty name given", "");
    ManagerRoot &root(ManagerRoot::get());
    Cosmos::Mutex::Lock lockit(root._mu);
    auto ftr(_knownBuffers.emplace(bufferName, ((NamedBuffer*)0)).first);
    if (!ftr->second)
        ftr->second = new RuntimeManager::NamedBuffer(ftr->first, ++root._activationId, dataType);
    else if (ftr->second->markedForDeletion()) {
        _buffersToDelete.erase(bufferName);
        ftr->second->markAsActivated();
    }
    /* dataType      namedBuffer::getDataType()  T action
     *   Non           Non                       T none
     *   Non           Dbl, I*, U*               D none
     *   Dbl,I*,U*     Non                       D setDataType(dataType)
     *   Dbl           Dbl                       D none
     *   Dbl           I* U*                     D error
     *   I*            Dbl, U*                   D error
     *   I*            I*                        D none //error if not exactly same when called from DATABUFF.Create
     *   U*            Dbl, I*                   D error
     *   U*            U*                        D none //error if not exactly same when called from DATABUFF.Create
     */
    if (dataType != DataType::NonData && primitiveType(dataType) != primitiveType(ftr->second->getDataType()))
        ftr->second->setDataType(dataType);
    return *ftr->second;
}

void RuntimeManager::deleteBuffer(const char *name)
{
    std::string bufferName(name);
    ManagerRoot &root(ManagerRoot::get());
    Cosmos::Mutex::Lock lockit(root._mu);
    auto ftr(_knownBuffers.find(bufferName));
    if (ftr != _knownBuffers.end() && ftr->second && !ftr->second->markedForDeletion()) {
        ftr->second->clearData(true);
        _buffersToDelete.insert(bufferName);
    }
}

bool RuntimeManager::garbageCollect()
{
    bool wasDeleted(false);
    ManagerRoot &root(ManagerRoot::get());
    Cosmos::Mutex::Lock lockit(root._mu);
    if (root._flags & AvailableForGarbageCollection)
        for (auto itr(_knownBuffers.begin()), etr(_knownBuffers.end()); itr != etr; ++itr) {
            NamedBuffer& buff(*(itr->second));
            if (buff.getFlags() & AvailableForGarbageCollection) {
                wasDeleted = true;
                buff.clearData(buff.getFlags() & MarkForDelete, true);
            }
        }
    root._flags &= ~AvailableForGarbageCollection; //clear global garbage available flag
    return wasDeleted;
}

RuntimeManager::NamedBuffer *RuntimeManager::findBuffer(const char *name) const
{
    std::string bufferName(name);
    ManagerRoot &root(ManagerRoot::get());
    Cosmos::Mutex::Lock lockit(root._mu);
    auto ftr(_knownBuffers.find(bufferName));
    return ftr != _knownBuffers.end() ? ftr->second : 0;
}

void RuntimeManager::registerExecObject(BufferExec &exec)
{
    ManagerRoot &root(ManagerRoot::get());
    Cosmos::Mutex::Lock lockit(root._mu);
    _knownExecs[exec.getName()] = &exec;
}

void RuntimeManager::deleteExecObject(BufferExec &exec)
{
    ManagerRoot &root(ManagerRoot::get());
    Cosmos::Mutex::Lock lockit(root._mu);
    _knownExecs.erase(exec.getName());
    for(auto itr(_knownBuffers.begin()), etr(_knownBuffers.end()); itr != etr; ++itr) 
        itr->second->clearExecAssignment(&exec);
}

void RuntimeManager::assignExec(char const *bname, char const *ename, bool perSlice)
{
    std::string buffName(!bname?"":bname);
    std::string execName(!ename?"":ename);
    ManagerRoot &root(ManagerRoot::get());
    Cosmos::Mutex::Lock lockit(root._mu);
    BufferExec *eObj(0);
    if (!execName.empty()) {
        auto ftr(_knownExecs.find(execName));
        if (ftr == _knownExecs.end()) {
            COSMOS_USER_THROW(Cosmos::ValueSyntax, "UTL_DATABUFFER.AssignExec: ExecObject not found", "Name="+execName);
        } 
        else eObj = ftr->second;
    }
    auto ntr(_knownBuffers.find(buffName));
    if (ntr == _knownBuffers.end()) {
        COSMOS_USER_THROW(Cosmos::ValueSyntax, "UTL_DATABUFFER.AssignExec: NamedBuffer not found", "Name="+buffName);
    }
    else if (eObj != 0)
        ntr->second->assignExecObj(eObj, perSlice);
}

void RuntimeManager::assignMultiPinExec(char const *buffName, char const *execName) // per pin
{
    /* FIXME TODO multipin exec
    ManagerRoot &root(ManagerRoot::get());
    Cosmos::Mutex::Lock lockit(root._mu);
    auto ftr(_knownMpExecs.find(execName));
    if (ftr == _knownMpExecs.end()) {
        COSMOS_USER_THROW(Cosmos::OutOfBounds, "UTL_DATABUFFER.AssignMultiPinExec: ExecObject not found", "Name="+std::string(execName));
        }
    */
    RuntimeManager::NamedBuffer &namedBuf(createBuffer(buffName));
    namedBuf.assignMultiPinExec(0);
}

// returns the pointer to the unique internal storage of the pinId
// callers do not own the pointers
PinId const *RuntimeManager::createPinId(char const *pinName, int utlId, int siteId)
{
    ManagerRoot &root(ManagerRoot::get());
    Cosmos::Mutex::Lock lockit(root._mu);
    // pinName is the unique internal storage pointed to by PinId::_pinName
    char const *const pinIdName(_knownPins.emplace(pinName).first->c_str()); // create once only
    _knownPinIds.emplace_back(new PinIdD(pinIdName, _knownPinIds.size(), utlId, siteId));
    return _knownPinIds.back().get();
}

const PinId *RuntimeManager::findPinId(std::string const &pinName, int site) const
{
    ManagerRoot &root(ManagerRoot::get());
    Cosmos::Mutex::Lock lockit(root._mu);
    for (auto const &pinId : _knownPinIds) {
      if (!pinName.compare(pinId->getPinName()) && (pinId->getSiteId() == site))
        return pinId.get();
    }
    if (pinName.empty() && !site)
        return &PinId::getNullId(); //null PinId for global buffer when both pinName is "" and site is 0
    return 0; //otherwise invalid pinId
}

const PinId *RuntimeManager::findPinId(int uid) const
{
    ManagerRoot &root(ManagerRoot::get());
    Cosmos::Mutex::Lock lockit(root._mu);
    if (_knownPinIds.size() <= static_cast<std::size_t>(uid))
        return 0;
    return _knownPinIds[uid].get();
}

void RuntimeManager::triggerLaunch(DataLink *dLnk, BufferExec *eMth, const Cosmos::BitMask &sliceIds)
{
    if (!dLnk || !eMth) return; // Crash protect.
    DEBUG_THREADEXEC_COUT0(" >RtMgr::triggerLaunch         ALFPFR  ActiveExecs LaunchTbl Fdat PendingActions ReturedFdat    i inc  d delpre D delpost  - id  _ iD");
    RuntimeManager::NamedBuffer &namBuf(dLnk->getParent());
    TestGroup tGrp(getCurrentThreadGroupId());
    Cosmos::FutureData::Table launchTbl;
    for(Cosmos::BitMask::iterator itr(sliceIds.begin()); !itr.atEnd(); ++itr) {
        BufferStuffer datBuf(dLnk, false); // Read only access
        datBuf.setSliceId(*itr);
        launchTbl.push_back(new RuntimeManager::ThreadExec(tGrp, namBuf, datBuf, eMth, 0));
        DEBUG_THREADEXEC_COUT("  RtMgr::triggerLaunchNewThdEx ii....  ", launchTbl.back());
    }
    ThreadActivator::get().launch(launchTbl); // For per-pin/slice execution assure we initialize the max usable thread count.
    DEBUG_THREADEXEC_COUT(" <RtMgr::triggerLaunch         .D....* ", launchTbl.back());
}

void RuntimeManager::triggerLaunch(DataLink *dLnk, void *eMth)
{
    //if (!dLnk || !eMth) return; // Crash protect.
    //RuntimeManager::NamedBuffer &namBuf(dLnk->getParent());
    //TestGroup tGrp(getCurrentThreadGroupId());
    //BufferStuffer noopBuf(dLnk, false); // Read only access, not used 
    //Cosmos::FutureData::Table launchTbl;
    //FIXME RuntimeManager::ThreadExec *exec(new RuntimeManager::ThreadExec(tGrp, namBuf, noopBuf, 0, eMth));
    //exec->triggerExecution();
}

const TestGroup &RuntimeManager::getCurrentThreadGroupId()
{
    ManagerRoot &root(ManagerRoot::get());
    RuntimeManager &mgr(RuntimeManager::get());
    Cosmos::Mutex::Lock lockit(root._mu);
    auto itr(mgr._threadGroupMap.emplace(pthread_self(), root._nullGroup).first);
    return itr->second;
}

NamedBuffer::StringList RuntimeManager::getBufferNames(bool allKnown) const
{
    StringList nameList;
    ManagerRoot &root(ManagerRoot::get());
    Cosmos::Mutex::Lock lockit(root._mu);
    for(auto itr(_knownBuffers.begin()), etr(_knownBuffers.end()); itr != etr; ++itr) { 
        if (!itr->second->markedForDeletion() && (allKnown || itr->second->hasActiveData()))
            nameList.push_back(itr->first);
    }
    return nameList;
}

NamedBuffer::StringList RuntimeManager::getPinNames() const
{
    StringList pinList;
    for (auto itr(_knownPins.begin()); itr != _knownPins.end(); ++itr) {
        pinList.push_back(*itr);
    }
    return pinList;
}

std::vector<DataBuffer::PinId> RuntimeManager::getPinIds() const
{
    std::vector<DataBuffer::PinId> pinIds;
    for (auto itr(_knownPinIds.begin()); itr != _knownPinIds.end(); ++itr) {
        pinIds.push_back(**itr);
    }
    return pinIds;
}

void RuntimeManager::displayPinIds(std::ostream &stm) const
{
    stm << "knownPinIds["<< _knownPinIds.size() << "],";
    int const pinIdw(std::to_string(_knownPinIds.size()).size());
    int idx(-1);
    for (auto const &pinIdPtr : _knownPinIds)
        stm << "\n  [" << std::setw(pinIdw) << (++idx) << "]=(" << pinIdPtr.get() << ')' << *pinIdPtr << ',';
}

std::vector<int> RuntimeManager::getPinUniqueIds() const
{
    std::vector<int> pinUids;
    for (auto itr(_knownPinIds.begin()); itr != _knownPinIds.end(); ++itr) {
        pinUids.push_back((*itr)->getUniqueId());
    }
    return pinUids;
}

std::vector<int> RuntimeManager::getPinSiteIds(const std::string& pinName) const
{
    std::vector<int> siteIds;
    for (auto itr(_knownPinIds.begin()); itr != _knownPinIds.end(); ++itr) {
        if (std::string((*itr)->getPinName()) == pinName)
            siteIds.push_back((*itr)->getSiteId());
    }
    return siteIds;
}

void RuntimeManager::clearForStartOfTest()
{
    garbageCollect(); //garbage collect locks itself but must be done before we delete deletable buffers
    ManagerRoot &root(ManagerRoot::get());
    Cosmos::Mutex::Lock lockit(root._mu);
    _associatedBuffers.clear();
    for(auto itr(_execErrors.begin()), etr(_execErrors.end()); itr != etr; ++itr) 
        for(auto ytr(itr->second.begin()), ztr(itr->second.end()); ytr != ztr; ++ytr) 
            delete (*ytr);
    _execErrors.clear();
    for(auto itr(_buffersToDelete.begin()), etr(_buffersToDelete.end()); itr != etr; ++itr) {
        auto ftr(_knownBuffers.find(*itr));
        if ((ftr != _knownBuffers.end()) && ftr->second->markedForDeletion())
            _knownBuffers.erase(ftr);
    }
    _buffersToDelete.clear();
}

void RuntimeManager::clearPinMaps()
{
    ManagerRoot &root(ManagerRoot::get());
    Cosmos::Mutex::Lock lockit(root._mu);
    _knownPins.clear();
    _knownPinIds.clear();
}

void RuntimeManager::displayStatus(std::ostream &ostm, bool isDetail)
{
    if (isDetail) {
        ostm << "activeExecs[" << _activeExecs.size() << "]=";
        int cnt(-1);
        for (auto itr(_activeExecs.begin()), etr(_activeExecs.end()); itr != etr; ++itr) {
            if (++cnt)
                ostm << ", ";
            ostm << *itr;
        }
        ostm << "\nknownExecs[" << _knownExecs.size() << "]=";
        cnt = -1;
        for (auto itr(_knownExecs.begin()), etr(_knownExecs.end()); itr != etr; ++itr) {
            if (++cnt)
                ostm << ", ";
            ostm << itr->first;
        }
        ostm << "\nknownBuffers[" << _knownBuffers.size() << "]=";
        cnt = -1;
        for (auto itr(_knownBuffers.begin()), etr(_knownBuffers.end()); itr != etr; ++itr) {
            if (++cnt)
                ostm << ", ";
            ostm << itr->first;
        }
        ostm << "\nknownPins[" << _knownPinIds.size() << "]=";
        cnt = -1;
        for (auto itr(_knownPinIds.begin()), etr(_knownPinIds.end()); itr != etr; ++itr) {
            auto const &pinIdPtr(*itr);
            if (++cnt)
                ostm << ", ";
            ostm << '(' << pinIdPtr->getPinName();
            if (!pinIdPtr->getSiteId())
              ostm << ",NO_SITES)";
            else
              ostm << ",SITE_" << pinIdPtr->getSiteId() << ')';
        }
        ostm << "\nbuffersToDelete[" << _buffersToDelete.size() << "]=";
        cnt = -1;
        for (auto itr(_buffersToDelete.begin()), etr(_buffersToDelete.end()); itr != etr; ++itr) {
            if (++cnt)
                ostm << ", ";
            ostm << *itr;
        }
        ostm << std::endl;
    }
    else {
        ostm << "activeExecs[" << _activeExecs.size() << "], knownExecs[" << _knownExecs.size() << "], knownBuffers[" << _knownBuffers.size() << "], knownPins[" << _knownPinIds.size() << "], buffersToDelete[" << _buffersToDelete.size() << "]" << std::endl;
    }
}

//------------------------------------------------------------------------------------------
//------------------------------------------------------------------------------------------
TestGroup::TestGroup():
    _groupId(0)
{
    ManagerRoot &root(ManagerRoot::get());
    RuntimeManager &mgr(RuntimeManager::get());
    Cosmos::Mutex::Lock lockit(root._mu);
    _groupId = ++root._activationId;
    auto itr(mgr._threadGroupMap.emplace(pthread_self(), root._nullGroup).first);
    itr->second = *this;
}

TestGroup::TestGroup(ulong64 id):
    _groupId(id)
{
}

TestGroup::~TestGroup()
{
}

TestGroup::TestGroup(const TestGroup &rhs):
    _groupId(rhs._groupId)
{
}

TestGroup &TestGroup::operator=(const TestGroup &rhs)
{
    if (this != &rhs) _groupId = rhs._groupId;
    return *this;
}

//------------------------------------------------------------------------------------------
DataLink::DataLink(RuntimeManager::NamedBuffer &par, const TestGroup &grp, const PinId &pin, ulong64 uid):
    _testGroup(grp), _parent(par), _pinId(pin), _uid(uid), _usageId(0), _flags(0),
    _numSlices(0), _sliceSize(0), _actualBytes(0), _availBytes(0), _dataPtr(0)
{
}

DataLink::~DataLink()
{
    MemoryPool::get().releaseData(_dataPtr, _actualBytes);
}

std::size_t DataLink::getDataTypeBytes() const
{
    return dataTypeBytes[getDataType()];
}

bool DataLink::isComplete() const
{
    Cosmos::Mutex::Lock lockit(_dataMu);
    return _flags & IsComplete;
}

unsigned int DataLink::getNumSlices() const
{
    Cosmos::Mutex::Lock lockit(_dataMu);
    return _numSlices;
}

unsigned int DataLink::getSliceSize() const
{
    Cosmos::Mutex::Lock lockit(_dataMu);
    return _sliceSize;
}

ulong64 DataLink::getUsageId() const
{
    Cosmos::Mutex::Lock lockit(_dataMu);
    return _usageId;
}

void *DataLink::accessData() const
{
    Cosmos::Mutex::Lock lockit(_dataMu);
    return _dataPtr;
}

void *DataLink::accessData()
{
    Cosmos::Mutex::Lock lockit(_dataMu);
    return _dataPtr;
}

ulong64 DataLink::requestedBytes() const
{
    Cosmos::Mutex::Lock lockit(_dataMu);
    return _numSlices * _sliceSize * getDataTypeBytes();
}

void DataLink::clearExecAssignment(BufferExec *eMth)
{
    Cosmos::Mutex::Lock lockit(_dataMu);
    ++_usageId;
    if (!eMth) {
        _perSliceExecs.clear();
        _perPinExecs.clear();
    }
    else {
        _perSliceExecs.erase(eMth);
        _perPinExecs.erase(eMth);
    }
}

void DataLink::assignExecObj(BufferExec *eMth, bool perSlice) 
{
    Cosmos::Mutex::Lock lockit(_dataMu);
    ++_usageId;
    if (perSlice) _perSliceExecs[eMth] = 0;
    else          _perPinExecs[eMth]   = 0;
}

void DataLink::reEnableExecution()
{
    Cosmos::Mutex::Lock lockit(_dataMu); // Clear launch table for re-execution and check for valid Execs.
    ++_usageId;
    _setForReExecution();
}

void DataLink::resize(const TestGroup &grp, unsigned int numSlices, ulong64 sliceSize)
{
    if (!getDataTypeBytes()) {
        COSMOS_USER_THROW(Cosmos::ValidationError, "BufferHandle::setArraySize(): NonData DataType is not allowed", "Call BufferHandle::getDataBuffer() to set a DataType other than NonData");
        return;
    }
    if ((numSlices == 0) && (sliceSize != 0)) numSlices = 1;
    Cosmos::Mutex::Lock lockit(_dataMu);
    ++_usageId;
    _setForReExecution();
    _testGroup   = grp;
    _numSlices   = numSlices;
    _sliceSize   = sliceSize;
    _actualBytes = MemoryPool::get().resizeIfNeeded(_dataPtr, _numSlices * _sliceSize * getDataTypeBytes(), _actualBytes);
}

ulong64 DataLink::availBytes() const
{
    Cosmos::Mutex::Lock lockit(_dataMu);
    return _availBytes;
}

void DataLink::setAvailBytes(ulong64 numBytes, bool isComplete)
{
    Cosmos::Mutex::Lock lockit(_dataMu);
    if ((numBytes != _availBytes) && (isComplete != (bool)(_flags & IsComplete)))
        ++_usageId; // Mark for change.

    ulong64 const requestBytes(_numSlices * _sliceSize * getDataTypeBytes());
    if (numBytes > requestBytes) {
        std::ostringstream detail;
        detail<<"Buffer:"<<getParent().getName();
        if (getPinId().isNull()) detail<<" Global";  // Null pin is global
        else                     detail<<" Pin="<<getPinId();
        detail<<"Bytes written="<<numBytes<<", available="<<requestBytes;
        COSMOS_USER_THROW(Cosmos::OutOfBounds, "UTL_DATABUFFER.Write: writen size exceeds allocated size, memory corrupted.", detail.str());
    }

    if (isComplete || numBytes == requestBytes)
        _flags |= IsComplete;
    _availBytes = numBytes;
    _wakeupFlg.broadcast(); // Tell any waiting threads.

    _launchNeededExecs(lockit);
}

void DataLink::markComplete()
{
    Cosmos::Mutex::Lock lockit(_dataMu);
    if (!(_flags & IsComplete))
        ++_usageId; // Mark for change.

    _flags |= IsComplete;
    _wakeupFlg.broadcast(); // Tell any waiting threads.

    _launchNeededExecs(lockit);
}

void DataLink::_setForReExecution()
{ // Called from within the mutex.
    _flags      &= ~IsComplete; // Reset complete flag and available bytes along with 
    _availBytes  = 0;           // Clear launch table for re-execution as data is updated.
    for(auto itr(_perSliceExecs.begin()), etr(_perSliceExecs.end()); itr != etr; ++itr) itr->second = 0;
    for(auto itr(_perPinExecs.begin()),   etr(_perPinExecs.end());   itr != etr; ++itr) itr->second = 0;
}

void DataLink::_launchNeededExecs(Cosmos::Mutex::Lock &lck) 
{   // Called from within the mutex.  Launch any exec objects needed.
    int sliceBytes(_sliceSize * getDataTypeBytes());
    int maxSlice(!sliceBytes ? 0 : _availBytes / sliceBytes);
    Cosmos::BitMask sliceLaunch;
    for(auto itr(_perSliceExecs.begin()), etr(_perSliceExecs.end()); itr != etr; ++itr) {
        sliceLaunch = 0; // Clear without allocation change.
        if (itr->second.last() < maxSlice) {
            for(int i(itr->second.last()+1); i <= maxSlice; ++i) sliceLaunch += i;
            itr->second |= sliceLaunch;
        }
        if (!sliceLaunch.empty()) {
            lck.unlock();
            RuntimeManager::get().triggerLaunch(this, itr->first, sliceLaunch);
            lck.lock();
        }
    }
    for(auto itr(_perPinExecs.begin()), etr(_perPinExecs.end()); itr != etr; ++itr) {
        if (!(itr->second & WasLaunched)) {
            itr->second |= WasLaunched;
            sliceLaunch = 1; // Set bit0 without allocation change.
            lck.unlock();
            RuntimeManager::get().triggerLaunch(this, itr->first, sliceLaunch);
            lck.lock();
        }
    }
}

ulong64 DataLink::waitFor(ulong64 targetBytes, double timeOut) const
{
#ifdef DEBUG_DATABUFFER
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    hwc.getCOut()<<" DataLink::waitFor, f,"<<std::hex<<_flags<<std::dec<<", t,"<<targetBytes<<", a,"<<_availBytes;
    Cosmos::CpuTickTime tb4;
#endif
    Cosmos::MicroSecDelay tOut(timeOut * 1e6); // Convert to us delay
    Cosmos::Mutex::Lock lockit(_dataMu);
#ifdef DEBUG_DATABUFFER
    bool isTimedout(false);
#endif
    // targetBytes=0 means wait for IsComplete flag, regardless of targetBytes
    while (!(_flags & IsComplete) && (!targetBytes || _availBytes < targetBytes))
#ifdef DEBUG_DATABUFFER
        if ((isTimedout = !_wakeupFlg.wait(_dataMu, tOut))) // timeout returns false.
#else
        if (!_wakeupFlg.wait(_dataMu, tOut)) // timeout returns false.
#endif
            break;

#ifdef DEBUG_DATABUFFER
    Cosmos::CpuTickTime taf;
    hwc.getCOut()<<" -> f,"<<std::hex<<_flags<<std::dec<<", a,"<<_availBytes<<", timeOut,"<<Cosmos::SecondsValue(timeOut)<<", isTimedout,"<<isTimedout;
    if (isTimedout)
      hwc.getCOut()<<", b4,"<<tb4.count()<<", af,"<<taf.count();
    hwc.getCOut()<<", "<<Cosmos::SecondsValue(taf.time(tb4))<<std::endl;
#endif
    return _availBytes;
}

//------------------------------------------------------------------------------------------
RuntimeManager::NamedBuffer::NamedBuffer(const std::string &name, ulong64 uid, DataBuffer::DataType dt):
    _name(name), _uid(uid), _usageId(0), _flags(0), _dataType(dt)
{
}

RuntimeManager::NamedBuffer::~NamedBuffer()
{
}

void RuntimeManager::NamedBuffer::clearData(bool markDeleted, bool forceDelete)
{
    ManagerRoot &root(ManagerRoot::get());
    Cosmos::Mutex::Lock lockit(root._mu);
    ++_usageId;
    if (forceDelete) {
        for(auto itr(_dataTable.begin()), etr(_dataTable.end()); itr != etr; ++itr) 
            itr->second->destroy();
        _dataTable.clear();
        _flags        = 0;
    }
    else {
        _flags = AvailableForGarbageCollection;
        root._flags = AvailableForGarbageCollection; //mark global garbage available flag
    }
    _assignedExecs.clear();
    _multiPinExecs.clear();
    if (markDeleted) {
        _dataType = DataBuffer::DataType::NonData;
        _flags |= MarkForDelete;
    }
}

void RuntimeManager::NamedBuffer::setDataType(DataBuffer::DataType dataType)
{
    ManagerRoot &root(ManagerRoot::get());
    Cosmos::Mutex::Lock lockit(root._mu);
    if (_dataType == dataType)
        return;
    if (_dataType == DataBuffer::DataType::NonData) {
        ++_usageId;
        _dataType = dataType;
        return;
    }
    std::stringstream detail;
    detail <<  "Cannot set DataType " << getDataTypeName(dataType) << " for Namedbuffer \"" << _name << "\" because it was already set to " << getDataTypeName(_dataType);
    COSMOS_USER_THROW(Cosmos::ValueSyntax, "setDataType(): NamedBuffer DataType already set.", detail.str());
}

const char * RuntimeManager::NamedBuffer::getDataTypeName(DataBuffer::DataType dataType) {
   switch(dataType) {
   case DataBuffer::DataType::DblData: return "DOUBLE_DATA";
   case DataBuffer::DataType::I64Data: return "INT_64_DATA";
   case DataBuffer::DataType::I32Data: return "INT_32_DATA";
   case DataBuffer::DataType::I16Data: return "INT_16_DATA";
   case DataBuffer::DataType::I8Data:  return "INT_8_DATA";
   case DataBuffer::DataType::U64Data: return "UNSIGNED_64_DATA";
   case DataBuffer::DataType::U32Data: return "UNSIGNED_32_DATA";
   case DataBuffer::DataType::U16Data: return "UNSIGNED_16_DATA";
   case DataBuffer::DataType::U8Data: return  "UNSIGNED_8_DATA";
   default: return "NON_DATA";
   } 
}

int RuntimeManager::NamedBuffer::getFlags() {
  return _flags;
}

void RuntimeManager::NamedBuffer::clearExecAssignment(BufferExec *eMth)
{
    ManagerRoot &root(ManagerRoot::get());
    Cosmos::Mutex::Lock lockit(root._mu);
    ++_usageId;
    if (!eMth) _assignedExecs.clear();
    else _assignedExecs.erase(eMth);
    for(auto itr(_dataTable.begin()), etr(_dataTable.end()); itr != etr; ++itr) 
        itr->second->clearExecAssignment(eMth);
}

void RuntimeManager::NamedBuffer::clearMPinExecAssignment(void *eMth)
{
    ManagerRoot &root(ManagerRoot::get());
    Cosmos::Mutex::Lock lockit(root._mu);
    ++_usageId;
    if (!eMth) _multiPinExecs.clear();
    else _multiPinExecs.erase(eMth);
}

void RuntimeManager::NamedBuffer::reEnableExecution()
{
    ManagerRoot &root(ManagerRoot::get());
    Cosmos::Mutex::Lock lockit(root._mu);
    ++_usageId;
    for(auto itr(_dataTable.begin()), etr(_dataTable.end()); itr != etr; ++itr) 
        itr->second->reEnableExecution();

    for(auto itr(_multiPinExecs.begin()), etr(_multiPinExecs.end()); itr != etr; ++itr)
        itr->second = 0; // clear execution flag
}

void RuntimeManager::NamedBuffer::assignExecObj(BufferExec *eMth, bool perSlice) 
{
    if (eMth == 0) return;
    ManagerRoot &root(ManagerRoot::get());
    Cosmos::Mutex::Lock lockit(root._mu);
    ++_usageId;
    _assignedExecs[eMth] = perSlice ? PerSliceExec : 0;
    for(auto itr(_dataTable.begin()), etr(_dataTable.end()); itr != etr; ++itr) 
        itr->second->assignExecObj(eMth, perSlice);
}

void RuntimeManager::NamedBuffer::assignMultiPinExec(void *eMth)
{
    if (eMth == 0) return;
    ManagerRoot &root(ManagerRoot::get());
    Cosmos::Mutex::Lock lockit(root._mu);
    ++_usageId;
    _multiPinExecs[eMth] = 0;
}

void RuntimeManager::NamedBuffer::markAsActivated()
{
    if (!markedForDeletion())
        return;
    ManagerRoot &root(ManagerRoot::get());
    Cosmos::Mutex::Lock lockit(root._mu);
    ++_usageId;
    for(auto itr(_dataTable.begin()), etr(_dataTable.end()); itr != etr; ++itr) 
        itr->second->destroy();
    _dataTable.clear();
    _flags &= ~MarkForDelete;
}

const std::string &RuntimeManager::NamedBuffer::getAttribute(const Cosmos::NameToken &tok) const
{
    auto ftr(_attributes.find(Cosmos::KeyNameToken::SearchIndex(tok)));
    if (ftr != _attributes.end()) return ftr->second;
    static std::string *nstr(new std::string);
    return *nstr;
}

std::string RuntimeManager::NamedBuffer::queryAttribute(const Cosmos::NameToken &tok) const
{
    ManagerRoot &root(ManagerRoot::get());
    Cosmos::Mutex::Lock lockit(root._mu);
    auto ftr(_attributes.find(Cosmos::KeyNameToken::SearchIndex(tok)));
    if (ftr != _attributes.end()) return ftr->second;
    return "";
}

void RuntimeManager::NamedBuffer::setAttribute(const Cosmos::NameToken &tok, const std::string &val)
{
    ManagerRoot &root(ManagerRoot::get());
    Cosmos::Mutex::Lock lockit(root._mu);
    _attributes[Cosmos::KeyNameToken::get(tok,false)] = val;
    ++_usageId;
}

DataLink *RuntimeManager::NamedBuffer::getDataLink(const TestGroup &grp, const PinId &pin)
{
    ManagerRoot &root(ManagerRoot::get());
    Cosmos::Mutex::Lock lockit(root._mu);
    DataLink *&ptr(_dataTable.emplace(pin.getUniqueId(), static_cast<DataLink *>(0)).first->second);
    if (!ptr) {
        ++_usageId;
        ptr = new DataLink(*this, grp, pin, ++root._activationId);
        ptr->incRefCount();

        for(auto itr(_assignedExecs.begin()), etr(_assignedExecs.end()); itr != etr; ++itr) 
            ptr->assignExecObj(itr->first, itr->second & PerSliceExec);

        for(auto itr(_multiPinExecs.begin()), etr(_multiPinExecs.end()); itr != etr; ++itr) 
            if (!(itr->second & MultiPinTrig)) {
                itr->second |= MultiPinTrig;
                //lockit.unlock(); // FIXME when MultiPin implemented.
                //MultiPinHandle mpHandle(this);
                //RuntimeManager::get().triggerLaunch(mpHandle, x.first);
                //lockit.lock();
            }
    }
    return ptr; 
}

DataLink *RuntimeManager::NamedBuffer::findDataLink(unsigned long long pinUid) const
{
    ManagerRoot &root(ManagerRoot::get());
    Cosmos::Mutex::Lock lockit(root._mu);
    auto dlinkItr(_dataTable.find(pinUid));
    return (dlinkItr == _dataTable.end()) ? 0 : dlinkItr->second;
}

bool RuntimeManager::NamedBuffer::hasActiveData() const
{
    ManagerRoot &root(ManagerRoot::get());
    Cosmos::Mutex::Lock lockit(root._mu);
    for(auto itr(_dataTable.begin()), etr(_dataTable.end()); itr != etr; ++itr) 
        if (itr->second->hasData())
            return true;
    return false;
}

ulong64 RuntimeManager::NamedBuffer::getUsageId() const
{
    ManagerRoot &root(ManagerRoot::get());
    Cosmos::Mutex::Lock lockit(root._mu);
    return _usageId;
}

NamedBuffer::PinIdList RuntimeManager::NamedBuffer::availablePins(bool hasData) const
{
    PinIdList pinList;
    ManagerRoot &root(ManagerRoot::get());
    Cosmos::Mutex::Lock lockit(root._mu);
    for(auto itr(_dataTable.begin()), etr(_dataTable.end()); itr != etr; ++itr) 
        if (!hasData || itr->second->hasData())
            pinList.push_back(itr->second->getPinId());
    return pinList;
}

NamedBuffer::StringList RuntimeManager::NamedBuffer::getPerPinExecs() const
{
    StringList slist;
    ManagerRoot &root(ManagerRoot::get());
    Cosmos::Mutex::Lock lockit(root._mu);
    for(auto itr(_assignedExecs.begin()), etr(_assignedExecs.end()); itr != etr; ++itr) 
        if (!(itr->second & PerSliceExec))
            slist.push_back(itr->first->getName());
    return slist;
}

NamedBuffer::StringList RuntimeManager::NamedBuffer::getPerSliceExecs() const
{
    StringList slist;
    ManagerRoot &root(ManagerRoot::get());
    Cosmos::Mutex::Lock lockit(root._mu);
    for(auto itr(_assignedExecs.begin()), etr(_assignedExecs.end()); itr != etr; ++itr) 
        if (itr->second & PerSliceExec)
            slist.push_back(itr->first->getName());
    return slist;
}

NamedBuffer::StringList RuntimeManager::NamedBuffer::getMultiPinExecs() const
{
    StringList slist;
    //ManagerRoot &root(ManagerRoot::get());
    //Cosmos::Mutex::Lock lockit(root._mu);
    //for(auto itr(_multiPinExecs.begin()), etr(_multiPinExecs.end()); itr != etr; ++itr) 
    //slist.push_back(itr-first->getName());
    return slist;
}

//------------------------------------------------------------------------------------------
BufferStuffer::BufferStuffer(DataLink *ptr, bool wEnable):
    BufferHandle((void*)ptr, wEnable)
{
}

BufferStuffer::BufferStuffer(BufferHandle const & buffh):
    BufferHandle(buffh)
{
}

BufferStuffer::~BufferStuffer()
{
}

DataLink *BufferStuffer::getDataLink() const {
    return static_cast<DataLink *>(getInternals());
}

//------------------------------------------------------------------------------------------
BufferWriter::BufferWriter(const BufferHandle &buf, const TestGroup &grp):
    BufferHandle(buf), _uid(RuntimeManager::get().getActivationId()), _testGroup(grp)
{
}

BufferWriter::~BufferWriter()
{
}

void BufferWriter::setArraySize(unsigned int sliceSize, unsigned int numSlices)
{
    setPinId(getPinId()); // assigns _internals if needed
    DataLink *const dataLink(static_cast<DataLink *>(getInternals()));
    dataLink->resize(_testGroup, numSlices, sliceSize); // Use given testGroup.
}

void BufferWriter::setAvailableBytes(unsigned long long numBytes, bool isComplete)
{
    DataLink *const dataLink(static_cast<DataLink *>(getInternals()));
    dataLink->setAvailBytes(numBytes, isComplete);
}

void BufferWriter::setDataComplete(bool isComplete)
{
    if (isComplete) {
        DataLink *const dataLink(static_cast<DataLink *>(getInternals()));
        dataLink->markComplete();
    }
}

//------------------------------------------------------------------------------------------
ExceptionData::ExceptionData(const TestGroup &grp, const std::string &ename, const RuntimeManager::NamedBuffer *buf, 
                                             const PinId &pin, const Cosmos::ErrorData &dat):
    _testGroup(grp), _execName(ename), _parBuffer(buf->getName()), _bufUid(buf->getUid()), _pinId(pin), _errData(dat)
{
}

ExceptionData::~ExceptionData()
{
}

void ExceptionData::setSubErrors(const Cosmos::ErrorDataList &elist)
{
    if (!elist.empty())
        _subErrs.insert(_subErrs.end(), elist.begin(), elist.end());
}

//------------------------------------------------------------------------------------------
RuntimeManager::ThreadExec::ThreadExec(const TestGroup &grp, RuntimeManager::NamedBuffer &buf, 
                                       BufferHandle &dat, BufferExec *mtd, void *mpex):
    _testGroup(grp), _parent(buf), _handle(new BufferHandle(dat)), _method(mtd), _mpinExec(mpex), _priorGroup(grp)
{
    ManagerRoot &root(ManagerRoot::get());
    RuntimeManager &mgr(RuntimeManager::get());
    Cosmos::Mutex::Lock lockit(root._mu);
    mgr._activeExecs.insert(this);
    //DEBUG_THREADEXEC_COUT("  RtMgr::ThdExThdEx            i.....  ", this);
}

RuntimeManager::ThreadExec::~ThreadExec()
{
    DEBUG_THREADEXEC_COUT("       RtMgr::ThdEx~ThdEx      ......  ", this);
    //delete _handle; // should be noop with _handle=0 in UserCode()
}

void RuntimeManager::ThreadExec::UserCode()
{
    DEBUG_THREADEXEC_COUT("            >RtMgr::ThdExUsrCo ......  ", this);
    ManagerRoot &root(ManagerRoot::get());
    RuntimeManager &mgr(RuntimeManager::get());
    Cosmos::Mutex::Lock lockit(root._mu);
    _threadMapItr = mgr._threadGroupMap.emplace(pthread_self(), root._nullGroup).first;
    _priorGroup = _threadMapItr->second; // Save prior group for restore after we run the userCode();
    _threadMapItr->second = _testGroup;
    lockit.unlock();
    ExceptionData *edat(0);
    try {
        if (_method) _method->userCode(*_handle);
        else {
            // FIXME DO _mpinExec
        }
    }
    catch (Cosmos::BaseException &e) {
        edat = new ExceptionData(_testGroup, _method->getName(), &_parent, _handle->getPinId(), e.getErrorData());
        edat->setSubErrors(e.getSubErrors());
    }
    catch (std::exception &e) {
        edat = new ExceptionData(_testGroup, _method->getName(), &_parent, _handle->getPinId(),
                                 Cosmos::ErrorData(false, "NameBuffer: std::exception caught", e.what(), 
                                                   "RuntimeError", __FILE__, __LINE__));
    }
    catch (...) {
        edat = new ExceptionData(_testGroup, _method->getName(), &_parent, _handle->getPinId(),
                                 Cosmos::ErrorData(false, "NameBuffer: unknown exception caught", "", 
                                                   "RuntimeError", __FILE__, __LINE__));
    }
    Cosmos::BaseException::clearException();
    delete _handle; // release refCnt to DataLink
    _handle = nullptr; // should not be needed because UserCode() is called only once per ThreadExec object
    lockit.lock();
    if (edat) mgr._execErrors[_testGroup].push_back(edat);
    _threadMapItr->second = _priorGroup; // Restore prior testGroup(or nullGroup).
    mgr._activeExecs.erase(this); // Erase ourself from the active list, this will trigger deletion upon cleanup.
    DEBUG_THREADEXEC_COUT("            >RtMgr::ThdExUsrCo d.....  ", this);
} // This ThreadExec-object will be deleted now when the FutureData mechanism looses our pointer.

//------------------------------------------------------------------------------------------
namespace LTXC {
  namespace NamedBuffer { 
std::ostream &operator<<(std::ostream &stm, TestGroup const &self)
{
  return stm << "TestGroup {id," << self.groupId() << '}';
}

std::ostream &operator<<(std::ostream &stm, DataLink const &self)
{
  stm << "DataLink (" << self.getRefCount() << ',' << &self << "){" << self.getTestGroup()
      << ", parent," << &self.getParent() << ", " << self.getPinId()
      << ", uid," << self.getUid() << ", usageId," << self.getUsageId() << ", flags,";
  if (self._flags) {
    stm << '(';
    if (DataLink::IsComplete   & self._flags) stm << 'C';
    stm << ",0x" << std::hex;
  }
  stm << self._flags;
  if (self._flags) stm << std::dec << ')';
  stm << ", numSlices," << self.getNumSlices() << ", sliceSize," << self.getSliceSize()
      << ", actualBytes," << self.requestedBytes() << ", availBytes," << self.availBytes()
      << ", dataPtr," << self._dataPtr
      << ", perSliceExecs,";
  if (self._perSliceExecs.empty())
    stm << "0";
  else 
    for(auto const &x : self._perSliceExecs) 
        stm << x.first->getName()<<","<<x.second;
  stm<< ", perPinExecs,";
  if (self._perPinExecs.empty())
    stm << "0";
  else 
    for(auto const &x : self._perPinExecs)
        stm << x.first->getName()<<","<<x.second;
  return stm;
}

std::ostream &operator<<(std::ostream &stm, RuntimeManager::NamedBuffer const &self)
{
  stm << "NamedBuffer (" << &self << "){name," << self.getName() << ", uid," << self.getUid() << ", attributes[" << self._attributes.size() << ']';
  if (self._attributes.size()) stm << ",{";
  for (auto const &attribute : self._attributes)
    stm << "[" << attribute.first.get() << "]=" << attribute.second << ',';
  if (self._attributes.size()) stm << '}';
  stm << ", flags,";
  if (self._flags) {
    stm << '(';
    if (RuntimeManager::NamedBuffer::MultiPinTrig  & self._flags) stm << 'M';
    if (RuntimeManager::NamedBuffer::PerSliceExec  & self._flags) stm << 'S';
    if (RuntimeManager::NamedBuffer::MarkForDelete & self._flags) stm << 'D';
    stm << ",0x" << std::hex;
  }
  stm << self._flags;
  if (self._flags) stm << std::dec << ')';
  stm << ", " << self.getDataType() << ", usageId," << self._usageId << ", hasActiveData()," << self.hasActiveData()
      << ", dataTable[" << self._dataTable.size() << "]";
  for (auto const &data : self._dataTable)
    stm << ",\n   [" << data.first << "]=" << *data.second;
  return stm << '}';
}

std::ostream &operator<<(std::ostream &stm, ExceptionData const &self) 
{
  stm << "ExceptionData (" << &self << "){" << self.getTestGroup() << ", methodName," << self.getMethodName() << ", bufferName," << self.getBufferName() << ", bufUid," << self.getBufUid() << ", pinId," << self.getPinId() << "}";
  return stm;
}

std::ostream &operator<<(std::ostream &stm, RuntimeManager const &self)
{
  stm << "RuntimeManager {";
  stm << "\n activeExecs[" << self._activeExecs.size() << "],";
  for (auto itr(self._activeExecs.begin()), etr(self._activeExecs.end()); itr != etr; ++itr) {
    if (itr != self._activeExecs.begin())
      stm << ", ";
    stm << *itr;
  }
  stm << "\n knownBuffers["<< self._knownBuffers.size() << "],";
  for (auto const &buff : self._knownBuffers)
    stm << "\n  [" << buff.first << "]=" << *(buff.second) << ',';
  stm << "\n knownExecs["<< self._knownExecs.size() << "],";
  for (auto const &exec : self._knownExecs)
    stm << "\n  [" << exec.first << "]=" << *exec.second << ',';
  stm << "\n knownPins["<< self._knownPins.size() << "],";
  std::copy(self._knownPins.begin(), self._knownPins.end(), std::ostream_iterator<std::string>(stm, ", "));
  stm << "\n ";
  self.displayPinIds(stm);
  stm << "\n threadGroupMap["<< self._threadGroupMap.size() << "], ";
  for (auto const &threadGroup : self._threadGroupMap) {
    stm << "\n  pthreadId," << threadGroup.first << ", "<< threadGroup.second << ",";
  }
  stm << "\n associatedBuffers["<< self._associatedBuffers.size() << "],";
  for (auto const &buff : self._associatedBuffers) {
    stm << "\n  [" << buff.first << "]=";
    for (auto const &str : buff.second)
      stm << str << ',';
  }
  stm << "\n execErrors["<< self._execErrors.size() << "], ";
  for (auto const &execErr : self._execErrors) {
    stm << "\n  " << execErr.first << ", ";
    stm << "\n   ";
    for (auto const &excData : execErr.second) {
      stm << *excData;
    }
  }
  stm << "\n buffersToDelete["<< self._buffersToDelete.size() << "]";
  for (auto const &str : self._buffersToDelete)
    stm << ',' << str;
  return stm << "\n}";
}
  }
}
