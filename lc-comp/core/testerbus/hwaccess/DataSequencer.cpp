/*************************************************************************\    
* (c) Copyright 2002-2015 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
#include "DataSequencer.h" // Assure can build standalone
#include "SwRegister.h"
#include "testerbus/eventbus/EventFolder.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/ThreadInfo.h"
#include "testerbus/resource/SiteHelper.h"

#include <iostream>
#include <iomanip>

using namespace LTXC;
using Core::DataSequencer;
using Core::DataSeqCoordinator;
using Core::DSeqMicroSecDelay;

namespace {

    Cosmos::Mutex _myMutex;
    int _dataSeqCoordinatorId(1);
    int getDataSeqCoodinatorUid() {
        Cosmos::Mutex::Lock lock(_myMutex);
        if(_dataSeqCoordinatorId == 0)
            _dataSeqCoordinatorId = 1; // handle wrap at MAXINT
        return _dataSeqCoordinatorId++;
    }
    const Cosmos::PooledString _psDatSeq("DataSeq");
    const Cosmos::PooledString _psDsqDone("DsqDone");
}

//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
DataSequencer::DataSequencer(Register &reg, unsigned int sz):
    Register(reg), _ownerBus(0), _active(true), 
    _tbl(sz), _used(0), _buildCount(0), _updateCount(1),
    _requestedRds(0), _processed(false)  
{
}

DataSequencer::~DataSequencer()
{
    clear();
}

// Managed object control
signed int DataSequencer::getRefCount() const 
{ 
    return _refCount.get(); 
}
void DataSequencer::incRefCount() 
{ 
    _refCount.inc(); 
}

void DataSequencer::destroy() 
{
    if (_refCount.dec()) delete this; 
}

// Object management.
void DataSequencer::clear()
{
    // Walk through _tbl and call destroy on HwStatus::Tag tags that we are managing.
    for(int i(0); i < size(); ++i) {
        const DmaScatterData &elem(_tbl[i].sData);
        unsigned int tcode = elem.hw.addr &  AccessTypeFMask;
        if      (tcode == AccessTypeRegWr) continue;
        else if (tcode == AccessTypeRegRd) continue;
        else if (tcode == AccessTypeXfrRt) continue;
        else if (tcode == AccessTypeSqITm) continue;
        else if (tcode == AccessTypeSqWTm) continue;
        else {
            if (++i >= size())
                COSMOS_THROW(Cosmos::RuntimeError, 
                             ("DataSequencer::clear() corrupt buffer"), "");        
            if (tcode == AccessTypeSqWTg) {
                const BufferedAccessData &data(_tbl[i]);
                HwStatus::Tag* pTag = static_cast<HwStatus::Tag*>(data.pTag);
                if(pTag)
                    pTag->destroy();
            }
        }
    }
    _tbl.clear();
    _rdRslts.clear();
    _ownerBus = 0;
    _requestedRds = 0;
    _used = 0;
    _active = true;
    _processed = false;
    _managedTimerTag1 = 0;
    _managedTimerTag2 = 0;
    // Note: _buildCount and _updateCount should never be cleared.
}

void DataSequencer::setRegisterBus(Core::RegisterBus &execBus)
{
    if (!_ownerBus) {
        _ownerBus = &execBus;
        _setBus(execBus);
    }
    else if (_ownerBus->isEquivRegBus(execBus)) { // See if busses are "equivalent"
        _setBus(execBus);
    }
    else if(_ownerBus->getDataSeqUid() == execBus.getDataSeqUid()) { // they share the same data sequencer hardware
        _setBus(execBus);
    }
    else
        COSMOS_THROW(Cosmos::RuntimeError, 
                     "DataSequencer Mixed RegBus usage detected", 
                     ("OwnerBus: "+_ownerBus->getName()+", ExecutionBus: "+execBus.getName()));
}

void DataSequencer::setResource(const Core::Resource &rsrc)
{
    if (_checkBus(rsrc)) {
        if (!_ownerBus) _ownerBus = &_regBus();
        else if (_ownerBus != &_regBus())
            COSMOS_THROW(Cosmos::RuntimeError, 
                         "DataSequencer Mixed RegBus usage detected", 
                         ("OwnerBus: "+_ownerBus->getName()+", AccessBus: "+_regBus().getName()));
    }
    _regBus().setResource(rsrc, *this);
}

void DataSequencer::reserve(int rSize)
{
    if (rSize > _tbl.size())
        _tbl.resize(rSize);
}

void DataSequencer::_checkSize(int needed)
{
    if(!_active)
        COSMOS_THROW(Cosmos::RuntimeError, 
                     "DataSequencer illegal operation", "recording not active");
    _updateCount++;

    if (_used+needed > capacity()) {
        int newSize = capacity();
        if      (newSize <   64) newSize  = 128;
        else if (newSize < 1024) newSize *= 2;
        else                     newSize += 1024;
        if (newSize < _used+needed)
            newSize = _used + needed + 128;
        reserve(newSize);
    }
}

void DataSequencer::initPostRead(int reservedWordCount)
{
    _requestedRds=0;
    _rdRslts.clear();
}

//-----------------------------------------------------------------------------
void DataSequencer::write(unsigned int func, unsigned int val)
{
    RegisterBus::RegException regE;
    unsigned int hwAddr(_regBus().adjustDataSeqHwAddr(_calcHwAddr(func, regE)));
    if (regE) regE->write(*this, val);
    else {
        _checkSize(1);
        DmaScatterData &elem(_tbl[_used++].sData);
        elem.hw.addr = hwAddr | AccessTypeRegWr;
        elem.hw.data = val;
    }
}

void DataSequencer::write64(unsigned int func, Cosmos::ulong64 val)
{
    RegisterBus::RegException regE;
    unsigned int hwAddr(_regBus().adjustDataSeqHwAddr(_calcHwAddr(func, regE))); 
    if (regE) regE->write64(*this, val);
    else {
        _checkSize(2);
        DmaScatterData &elem1(_tbl[_used++].sData);
        DmaScatterData &elem2(_tbl[_used++].sData);
        elem1.hw.addr = elem2.hw.addr = hwAddr | AccessTypeRegWr;
        union {
            Cosmos::ulong64 whole;
            unsigned int dword[2];
        } splitter;
        splitter.whole = val;
        elem1.hw.data = splitter.dword[0];
        elem2.hw.data = splitter.dword[1];
    }
}

void DataSequencer::dmaWrite(unsigned int func, const Cosmos::ConstArrayOfInt &arr)
{
    RegisterBus::RegException regE;
    unsigned int hwAddr(_regBus().adjustDataSeqHwAddr(_calcHwAddr(func, regE)));
    if (regE) regE->dmaWrite(*this, arr);
    else {
        _checkSize(arr.size());
        for(int i(0); i < arr.size(); ++i) {
            DmaScatterData &elem(_tbl[_used++].sData);
            elem.hw.addr = hwAddr | AccessTypeRegWr;
            elem.hw.data = arr[i];
        }
    }
}

void DataSequencer::memBlkWrite(unsigned int baseOffs, const Cosmos::ConstArrayOfInt &arr)
{
    RegisterBus::RegException regE;
    unsigned int baseAddr(_regBus().adjustDataSeqHwAddr(_calcHwAddr(baseOffs, regE)));
    if (regE) {
        std::stringstream detail;
        detail<<"BaseOffs: 0x"<<std::hex<<baseOffs<<std::dec;
        COSMOS_THROW(Cosmos::RuntimeError, 
                     "DataSequencer::memBlkWrite() not supported on RegisterExceptions", detail.str());
    }
    _checkSize(arr.size());
    for(int i(0); i < arr.size(); ++i, baseAddr+=4) {
        DmaScatterData &elem(_tbl[_used++].sData);
        elem.hw.addr = baseAddr | AccessTypeRegWr;
        elem.hw.data = arr[i];
    }
}

void DataSequencer::dmaScatter(const Core::ConstDmaScatterArray &arr)
{
    _checkSize(arr.size());
    for(int i(0); i < arr.size(); ++i) {
        unsigned int hwAddr, sData;
        _regBus().extractScatterData(arr[i], hwAddr, sData);
        DmaScatterData &elem(_tbl[_used++].sData);
        elem.hw.addr = _regBus().adjustDataSeqHwAddr(hwAddr | AccessTypeRegWr);
        elem.hw.data = sData;
    }
}

void DataSequencer::postDmaScatter(const Core::ConstDmaScatterArray &arr)
{
    _checkSize(2);
    DmaScatterData &elem(_tbl[_used++].sData);
    elem.hw.addr = AccessTypeDmaSc;
    elem.hw.data = arr.size();
    _tbl[_used++].sDma = arr.getBuffer(); // Reference the underlying buffer.
}

void DataSequencer::postDmaScatter(const DmaScatterBuffer &sbuf)
{
    _checkSize(2);
    DmaScatterData &elem(_tbl[_used++].sData);
    elem.hw.addr = AccessTypeDmaSc;
    elem.hw.data = sbuf.size();
    _tbl[_used++].sDma = sbuf.rawTable().getBuffer(); // Reference the underlying buffer.
}

void DataSequencer::postDmaWrite(unsigned int func, const Cosmos::ConstArrayOfInt &wdata)
{
    RegisterBus::RegException regE;
    unsigned int hwAddr(_regBus().adjustDataSeqHwAddr(_calcHwAddr(func, regE)));
    if (regE) regE->dmaWrite(*this, wdata);
    else {
        _checkSize(2);
        DmaScatterData &elem(_tbl[_used++].sData);
        elem.hw.addr = hwAddr | AccessTypeDmaWr;
        elem.hw.data = wdata.size();
        _tbl[_used++].wDma = wdata.getBuffer(); // Reference the underlying buffer.
    }
}

void DataSequencer::postDmaRead(unsigned int func, Cosmos::ArrayOfInt &rdata)
{
    RegisterBus::RegException regE;
    unsigned int hwAddr(_regBus().adjustDataSeqHwAddr(_calcHwAddr(func, regE)));
    if (regE) {
        std::stringstream detail;
        detail<<"RegAddr: 0x"<<std::hex<<func<<std::dec;
        COSMOS_THROW(Cosmos::RuntimeError, 
                     "DataSequencer::postDmaRead() not supported on RegisterExceptions", detail.str());
    }
    _checkSize(2);
    DmaScatterData &elem(_tbl[_used++].sData);
    elem.hw.addr = hwAddr | AccessTypeDmaRd;
    elem.hw.data = rdata.size();
    _tbl[_used++].rDma = rdata.getBuffer(); // Reference the underlying buffer.
}

void DataSequencer::estDmaRate(unsigned int rate)
{
    _checkSize(1);
    DmaScatterData &elem(_tbl[_used++].sData);
    elem.hw.addr = AccessTypeXfrRt;
    elem.hw.data = rate;
}

int DataSequencer::postRead(unsigned int func)
{
    RegisterBus::RegException regE;
    unsigned int hwAddr(_regBus().adjustDataSeqHwAddr(_calcHwAddr(func, regE)));
    if (regE) {
        std::stringstream detail;
        detail<<"RegAddr: 0x"<<std::hex<<func<<std::dec;
        COSMOS_THROW(Cosmos::RuntimeError, 
                     "DataSequencer::postRead() not supported on RegisterExceptions", detail.str());
    }
    _checkSize(1);
    DmaScatterData &elem(_tbl[_used++].sData);
    elem.hw.addr = hwAddr | AccessTypeRegRd;
    elem.hw.data = _requestedRds++; // Data is index into result array.
    return elem.hw.data;        // Return index for retrieval
}

void DataSequencer::postRead(unsigned int func, unsigned int &val)
{
    RegisterBus::RegException regE;
    unsigned int hwAddr(_regBus().adjustDataSeqHwAddr(_calcHwAddr(func, regE)));
    if (regE) {
        std::stringstream detail;
        detail<<"RegAddr: 0x"<<std::hex<<func<<std::dec;
        COSMOS_THROW(Cosmos::RuntimeError, 
                     "DataSequencer::postRead() not supported on RegisterExceptions", detail.str());
    }
    _checkSize(2);
    DmaScatterData &elem(_tbl[_used++].sData);
    elem.hw.addr = hwAddr | AccessTypeIndRd;
    elem.hw.data = 1;
    _tbl[_used++].rDma = (int*)&val;
}

void DataSequencer::postMemBlkWrite(unsigned int baseOffs, const Cosmos::ConstArrayOfInt &wdata)
{
    RegisterBus::RegException regE;
    unsigned int baseAddr(_regBus().adjustDataSeqHwAddr(_calcHwAddr(baseOffs, regE)));
    if (regE) {
        std::stringstream detail;
        detail<<"BaseOffs: 0x"<<std::hex<<baseOffs<<std::dec;
        COSMOS_THROW(Cosmos::RuntimeError, 
                     "DataSequencer::postDmaRead() not supported on RegisterExceptions", detail.str());
    }
    _checkSize(2);
    DmaScatterData &elem(_tbl[_used++].sData);
    elem.hw.addr = baseAddr | AccessTypeMemWr;
    elem.hw.data = wdata.size();
    _tbl[_used++].wDma = wdata.getBuffer(); // Reference the underlying buffer.
}

void DataSequencer::postMemBlkRead(unsigned int baseOffs, Cosmos::ArrayOfInt &rdata)
{
    RegisterBus::RegException regE;
    unsigned int baseAddr(_regBus().adjustDataSeqHwAddr(_calcHwAddr(baseOffs, regE)));
    if (regE) {
        std::stringstream detail;
        detail<<"BaseOffs: 0x"<<std::hex<<baseOffs<<std::dec;
        COSMOS_THROW(Cosmos::RuntimeError, 
                     "DataSequencer::postMemBlkRead() not supported on RegisterExceptions", detail.str());
    }
    _checkSize(2);
    DmaScatterData &elem(_tbl[_used++].sData);
    elem.hw.addr = baseAddr | AccessTypeMemRd;
    elem.hw.data = rdata.size();
    _tbl[_used++].rDma = rdata.getBuffer(); // Reference the underlying buffer.
}

Core::HwStatus::TagPtr DataSequencer::getTag(unsigned int udly)
{
    // getTag is reserved for all requests other than 
    // SEQ.QueueDelay(name, time) and SEQ.Wait(name) (see getTimer below)
    // and unconditionally uses timer 1.

    // DataSeqTimerCapture not like a normal runtime tag. 
    // It is used just for recording udly for playback.
    // udly is a timer start value that starts one of the 2 timers
    // when the sequence is played.
    //
    unsigned int timer(1);
    if (!_managedTimerTag1.valid())
        _managedTimerTag1 = new DataSeqTimerCapture(udly, 1, *this);
    
    _checkSize(1);
    DmaScatterData &elem(_tbl[_used++].sData);
    elem.hw.addr = AccessTypeSqITm | timer; // InitTimer
    elem.hw.data = udly;
    _managedTimerTag1->setNewDly(udly);
    return _managedTimerTag1.get(); // Convert ManagedObjectPointer to TagPtr
}

Core::HwStatus::TagPtr DataSequencer::getTimer(unsigned int id, unsigned int udly)
{
    // getTimer is reserved for SEQ.QueueDelay(name, time) and SEQ.Wait(name)
    // which unconditionally uses timer 2.

    // DataSeqTimerCapture not like a normal runtime tag. 
    // It is used just for recording udly for playback.
    // udly is a timer start value that starts one of the 2 timers
    // when the sequence is played.
    //
    unsigned int timer(id+1); // id is zero based

    Cosmos::ManagedObjectPointer<DataSeqTimerCapture> timPtr;
    if (timer == 1) {
        timPtr = _managedTimerTag1;
        if(!timPtr.valid())
            _managedTimerTag1 = timPtr = new DataSeqTimerCapture(udly, 1, *this);
    }
    else if (timer == 2) {
        timPtr = _managedTimerTag2;
        if(!timPtr.valid())
            _managedTimerTag2 = timPtr = new DataSeqTimerCapture(udly, 2, *this);
    }
    else {
        std::stringstream detail;
        detail<<"DataSequencer::getTimer(): invalid id " << id << ". Allowable values are 0 or 1.";
        COSMOS_THROW(Cosmos::RuntimeError, detail.str(), "");
    }
    
    _checkSize(1);
    DmaScatterData &elem(_tbl[_used++].sData);
    elem.hw.addr = AccessTypeSqITm | timer; // InitTimer
    elem.hw.data = udly;
    timPtr->setNewDly(udly);
    return timPtr.get(); // Convert ManagedObjectPointer to TagPtr
}

void DataSequencer::waitForTag(Core::HwStatus::TagPtr tag)
{
    if(!tag.valid())
        COSMOS_THROW(Cosmos::RuntimeError, 
                     "DataSequencer::waitForTag(): invalid tag", "");
    
    unsigned int timer(0);
    Cosmos::ManagedObjectPointer<DataSeqTimerCapture> timPtr;
    if (tag.get() == _managedTimerTag1.get()) {
        timer  = 1;
        timPtr = _managedTimerTag1;
        _managedTimerTag1 = 0;
    }
    else if (tag.get() == _managedTimerTag2.get()) {
        timer  = 2; 
        timPtr = _managedTimerTag2;
        _managedTimerTag2 = 0;
    }
    if(timer != 0) {
        _checkSize(1);
        DmaScatterData &elem(_tbl[_used++].sData);
        elem.hw.addr = AccessTypeSqWTm | timer; // DataSeq wait for timer
        elem.hw.data = 0; // not used
    }

    const Core::HwStatus::EventTbl &evTbl(tag->getEvents());
    if(evTbl.size() > 0) {
        _checkSize(2);
        DmaScatterData &elem(_tbl[_used++].sData);
        elem.hw.addr = AccessTypeSqWTg; // DataSeq wait for non-timer tag
        elem.hw.data = 0; // not used
        Core::HwStatus::Tag *pTag(tag.get()); // we are providing managed object support directly
        pTag->incRefCount(); // we need to walk _tbl and call destroy before _tbl is cleared
        _tbl[_used++].pTag = pTag;
    }
    if (timPtr.valid())
        timPtr->consumeTag(false);  // Consume TimerTag, already processed.
}

//-----------------------------------------------------------------------------
namespace {
    class ProcessContextDly : public Cosmos::MicroSecDelay {
    public:
        ProcessContextDly(Core::HWContext &hwc) {
            // Consume all DataSeqTimer objects in the 
            const DlyItemList &dList(getDlyItemList(hwc.usDelay()));
            for(DlyItemList::const_iterator itr(dList.begin()), etr(dList.end()); itr != etr; ++itr) {
                Core::DataSequencer::DataSeqTimerCapture *timer
                    (dynamic_cast<Core::DataSequencer::DataSeqTimerCapture*>(*itr));
                if (timer) timer->consumeTag(true); // Wait for active tags.
            }
            // Delay should be done.  If not issue exception
            if (!hwc.usDelay().isDone()) 
                COSMOS_THROW(Cosmos::RuntimeError, 
                             "DataSequencer::closeRecording - ContextDly not empty.",
                             "HWContext usDelay is not done after processing known tags.");
        }
        ~ProcessContextDly() { }

    private:
        ProcessContextDly(const ProcessContextDly&);
        ProcessContextDly &operator=(const ProcessContextDly&);
    };
}

void DataSequencer::closeRecording(Core::HWContext &hwc)
{
    ProcessContextDly x(hwc);
    _active = false;
}

void DataSequencer::loadSequence(Core::HWContext &hwc, Core::EventMessage& em)
{
    if(_buildCount == _updateCount)
        return;

    loadSequenceHw(hwc, em);
    _buildCount = _updateCount;
}

Core::HwStatus::TagPtr DataSequencer::startSequence(Core::HWContext &hwc, int usTimeout)
{
    _processed = false;
    return startSequenceHw(hwc, usTimeout); // returns sequencer active tag
}

void DataSequencer::processResults(Core::HWContext &hwc)
{
    _rdRslts.resize(_requestedRds);
    processSequenceHw(hwc, _rdRslts);
    _processed = true;
}

unsigned int DataSequencer::retrieveRead(int id)
{
    if ((id >= 0) && (id < _rdRslts.size()))
        return _rdRslts[id];

    if (!_processed)
        COSMOS_THROW(Cosmos::RuntimeError, 
                     "DataSequencer::retrieveRead() illegal access before processing", "");

    COSMOS_THROW(Cosmos::RuntimeError, 
                 "DataSequencer::retrieveRead() out of bounds id", "");
}

void DataSequencer::display(Core::HWContext &) const
{
    std::cout << std::endl;
    std::cout << "  DataSequencer::display() this " << this << std::endl;
    std::cout << "  _active:        " << _active << std::endl;
    std::cout << "  _processed:     " << _processed << std::endl;
    std::cout << "  getRefCount():  " << getRefCount() << std::endl;
    std::cout << "  _used:          " << _used << std::endl;
    std::cout << "  _buildCount:    " << _buildCount << std::endl;
    std::cout << "  _updateCount:   " << _updateCount << std::endl;
    std::cout << "  _requestedRds:  " << _requestedRds << std::endl;
    std::cout << "  _managedTimerTag1.valid(): " << _managedTimerTag1.valid() << std::endl;
    std::cout << "  _managedTimerTag2.valid(): " << _managedTimerTag2.valid() << std::endl;
    std::cout << "  _tbl: " << std::endl;
    std::cout << std::setfill ('0');
    for(int i(0); i<size(); ++i)
        std::cout << "    i = " << std::setw(4)  << i 
                  << " 0x" << std::hex << std::setw(16) << _tbl[i].sData.whole << std::dec << std::endl;
    std::cout << "  _rdRslts.size() " << _rdRslts.size() << std::endl;
    std::cout << "  _rdRslts: " << std::endl;
    for(int i(0); i<_rdRslts.size(); ++i)
        std::cout << "    i = " << std::setw(4)  << i 
                  << " 0x" << std::hex << std::setw(8) << _rdRslts[i] << std::dec << std::endl;
    
    std::cout << std::setfill (' ') << std::endl;
}

//-----------------------------------------------------------------------------
unsigned int DataSequencer::read(unsigned int func)
{
    std::stringstream detail;
    detail<<"RegAddr: 0x"<<std::hex<<func<<std::dec;
    COSMOS_THROW(Cosmos::RuntimeError, 
                 "DataSequencer::read() illegal operation", detail.str());
}

Cosmos::ulong64 DataSequencer::read64(unsigned int func)
{
    std::stringstream detail;
    detail<<"RegAddr: 0x"<<std::hex<<func<<std::dec;
    COSMOS_THROW(Cosmos::RuntimeError, 
                 "DataSequencer::read64() illegal operation", detail.str());
}

void DataSequencer::dmaRead(unsigned int func, Cosmos::ArrayOfInt&)
{
    std::stringstream detail;
    detail<<"RegAddr: 0x"<<std::hex<<func<<std::dec;
    COSMOS_THROW(Cosmos::RuntimeError, 
                 "DataSequencer::dmaRead() illegal operation", detail.str());
}

void DataSequencer::memBlkRead(unsigned int baseOffs, Cosmos::ArrayOfInt&)
{
    std::stringstream detail;
    detail<<"BaseOffs: 0x"<<std::hex<<baseOffs<<std::dec;
    COSMOS_THROW(Cosmos::RuntimeError, 
                 "DataSequencer::memBlkRead() illegal operation", detail.str());
}

//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
DataSequencer::DataSeqTimerCapture::DataSeqTimerCapture(unsigned int usDly, int id, Core::DataSequencer &dsq):
    Tag(usDly), _parent(dsq), _id(id)
{
}

bool DataSequencer::DataSeqTimerCapture::canMerge(Cosmos::MicroSecDelay::DelayItem *item)
{
    DataSeqTimerCapture *rhs(dynamic_cast<DataSeqTimerCapture*>(item));
    if ((_id <= 0) || (rhs == 0)) return false; 
    if (rhs->_id <= 0) return true; // Item already consumed, mark as merged.
    if (_id != rhs->_id) return false; // Not same timer.
    if (!_parent._regBus().isEquivRegBus(rhs->_parent._regBus())) return false; // Not equiv bus's.
    if (rhs->_evTbl.empty()) return true; // Merge possible.
    return false; // Same bus/timer, with non-empty evtables.  Merge not possible.
}

int DataSequencer::DataSeqTimerCapture::resolveDelay(bool okToSuspend)
{
    if (_id <= 0) return -1;    // tag resolved already.
    COSMOS_THROW(Cosmos::RuntimeError, 
                 "DataSequencer::DataSeqTimerCapture::resolveDelay() illegal operation", 
                 "Resolution only possible within dataSequencer.");
}

void DataSequencer::DataSeqTimerCapture::setNewDly(unsigned int dly)
{
    if (dly > _usDly) _usDly = dly;
}

void DataSequencer::DataSeqTimerCapture::consumeTag(bool doWait)
{
    if (doWait && (_id > 0)) _parent.waitForTag(this);
    _id = 0; // Set Id to 0 to indicate we are done.
}

//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
// DataSeqCoordinator uses NullRegBus by design 
// since it delegates hw access to _dataSequencer.
//
DataSeqCoordinator::DataSeqCoordinator(const std::string &name, int seqUsTimeout) :
    _name(name), _seqUsTimeout(seqUsTimeout), 
    _uid(getDataSeqCoodinatorUid()), _dataSequencer(0),
    _closed(false), _loaded(false), _started(false), _timedOut(false),
    _lastDsqUid(0), _numSyncPoints(0), _retrieveIndex(0), 
    _dsqEventFolder(0), _dsqStartEventMessage(0), _availSyncId(0)
{
}

DataSeqCoordinator::~DataSeqCoordinator()
{
    clear();
}

Core::RegisterBus &DataSeqCoordinator::_regBus() const
{
    if(_dataSequencer != NULL)
        return _dataSequencer->_regBus();
    return Register::_regBus();
}

DataSequencer &DataSeqCoordinator::getDataSequencer() const
{
    if(_dataSequencer == NULL)
        COSMOS_THROW(Cosmos::RuntimeError, 
                     "DataSeqCoordinator::getDataSequencer called for uninitialized DataSequencer", ""); 

    return *_dataSequencer;
}

//-----------------------------------------------------------------------------
// Operations on individual DataSequencers
//-----------------------------------------------------------------------------
void DataSeqCoordinator::reserve(int rSize)
{
    getDataSequencer().reserve(rSize);
}

int DataSeqCoordinator::capacity() const
{
    return getDataSequencer().capacity();
}

int DataSeqCoordinator::size() const 
{ 
    return getDataSequencer().size(); 
}

int DataSeqCoordinator::requestedRds() const 
{ 
    return getDataSequencer().requestedRds(); 
}

const Core::BufferedAccessArray &DataSeqCoordinator::getBufferedAccessArray() const 
{ 
    return getDataSequencer().getBufferedAccessArray(); 
}

void DataSeqCoordinator::setResource(const Core::Resource &rsrc)
{
    setRegisterBus(rsrc.getRegisterBus()); // instantiate _dataSequencer if necessary
    getDataSequencer().setResource(rsrc);
}

void DataSeqCoordinator::write(unsigned int func, unsigned int val)
{
    getDataSequencer().write(func, val);
}

void DataSeqCoordinator::write64(unsigned int func, Cosmos::ulong64 val)
{
    getDataSequencer().write64(func, val);
}

void DataSeqCoordinator::dmaWrite(unsigned int func, const Cosmos::ConstArrayOfInt &arr)
{
    getDataSequencer().dmaWrite(func, arr);
}

void DataSeqCoordinator::dmaScatter(const Core::ConstDmaScatterArray &arr)
{
    getDataSequencer().dmaScatter(arr);
}

void DataSeqCoordinator::memBlkWrite(unsigned int baseOffs, const Cosmos::ConstArrayOfInt &wdata)
{
    getDataSequencer().memBlkWrite(baseOffs, wdata);
}

void DataSeqCoordinator::postDmaScatter(const Core::ConstDmaScatterArray &arr)
{
    getDataSequencer().postDmaScatter(arr);
}

void DataSeqCoordinator::postDmaScatter(const DmaScatterBuffer &sbuf)
{
    getDataSequencer().postDmaScatter(sbuf);
}

void DataSeqCoordinator::postDmaWrite(unsigned int func, const Cosmos::ConstArrayOfInt &wdata)
{
    getDataSequencer().postDmaWrite(func, wdata);
}

void DataSeqCoordinator::postDmaRead(unsigned int func, Cosmos::ArrayOfInt &rdata)
{
    getDataSequencer().postDmaRead(func, rdata);
}

void DataSeqCoordinator::estDmaRate(unsigned int rate)
{
    getDataSequencer().estDmaRate(rate);
}

void DataSeqCoordinator::postRead(unsigned int func, unsigned int &val)
{
    getDataSequencer().postRead(func, val);
}

void DataSeqCoordinator::postMemBlkWrite(unsigned int baseOffs, const Cosmos::ConstArrayOfInt &wdata)
{
    getDataSequencer().postMemBlkWrite(baseOffs, wdata);
}

void DataSeqCoordinator::postMemBlkRead(unsigned int baseOffs, Cosmos::ArrayOfInt &rdata)
{
    getDataSequencer().postMemBlkRead(baseOffs, rdata);
}

void DataSeqCoordinator::initPostRead(int reservedWordCount)
{
    getDataSequencer().initPostRead(reservedWordCount);
}

//-----------------------------------------------------------------------------
// Illegal calls
//-----------------------------------------------------------------------------
unsigned int DataSeqCoordinator::read(unsigned int func)
{
    COSMOS_THROW(Cosmos::RuntimeError, 
                 "DataSeqCoordinator::read() illegal operation", "");
}

Cosmos::ulong64 DataSeqCoordinator::read64(unsigned int func)
{
    COSMOS_THROW(Cosmos::RuntimeError, 
                 "DataSeqCoordinator::read64() illegal operation", "");
}

void DataSeqCoordinator::dmaRead(unsigned int func, Cosmos::ArrayOfInt&arr)
{
    COSMOS_THROW(Cosmos::RuntimeError, 
                 "DataSeqCoordinator::dmaRead() illegal operation", "");
}

void DataSeqCoordinator::memBlkRead(unsigned int baseOffs, Cosmos::ArrayOfInt &rdata)
{
    COSMOS_THROW(Cosmos::RuntimeError, 
                 "DataSeqCoordinator::memBlkRead() illegal operation", "");
}

//-----------------------------------------------------------------------------
// Specialized control of DataSequencers
//-----------------------------------------------------------------------------
void DataSeqCoordinator::clear()
{ 
    // never clear _name, _uid, or _seqUsTimeout
    _dataSequencer = 0;

    _closed  = false;
    _loaded  = false;
    _started = false;
    _timedOut = false;

    _lastDsqUid = 0;
    _numSyncPoints = 0;
    _retrieveIndex = 0;

    _availSyncId = 0;
    _eventMessageMap.clear();

    _dataSequencerRetrieveVector.clear();

    if(_dsqEventFolder != NULL)
        delete _dsqEventFolder;
    _dsqEventFolder = 0;

    _activeSites.clear();
    _activeResources = Resource(); // create a NULL resource
    _dsqStartEventMessage = 0;

    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    for(DataSequencerMap::const_iterator itr(_dataSequencerMap.begin()), 
            etr(_dataSequencerMap.end()); itr != etr; ++itr) {

        itr->second->stopSequence(hwc);
    }

    _dataSequencerMap.clear();
    _getTagMap.clear();

    for(CachedRequestVector::iterator itr(_cachedRequestVector.begin()), 
            etr(_cachedRequestVector.end()); itr != etr; ++itr) {

        CachedGetTagRequest      *getTagRequest     (dynamic_cast<CachedGetTagRequest      *>(*itr));
        CachedGetTimerRequest    *getTimerRequest   (dynamic_cast<CachedGetTimerRequest    *>(*itr));
        CachedWaitForTagRequest  *waitForTagRequest (dynamic_cast<CachedWaitForTagRequest  *>(*itr));
        CachedWaitForTrigRequest *waitForTrigRequest(dynamic_cast<CachedWaitForTrigRequest *>(*itr));
        CachedGenTrigRequest     *genTrigRequest    (dynamic_cast<CachedGenTrigRequest     *>(*itr));

        if(getTagRequest != NULL) {
            delete getTagRequest;
        }
        else if(getTimerRequest != NULL) {
            delete getTimerRequest;
        }
        else if(waitForTagRequest != NULL) {
            delete waitForTagRequest;
        }
        else if(waitForTrigRequest != NULL) {
            delete waitForTrigRequest;
        }
        else if(genTrigRequest != NULL) {
            delete genTrigRequest;
        }
        else {
            COSMOS_THROW(Cosmos::RuntimeError, 
                         "DataSeqCoordinator::clear: found unexpected CachedRequest", "");
        }
    }
    _cachedRequestVector.clear();
    _cachedGetTagMap.clear();
}

void DataSeqCoordinator::createEventFolder()
{
    if(_dsqEventFolder == NULL) {
        std::stringstream eventFolderName;
        eventFolderName << "DSQ" << _name << _uid;
        _dsqEventFolder = new Core::EventFolder(eventFolderName.str());
    }
}

void DataSeqCoordinator::releaseEventFolder(Core::HWContext &hwc)
{
  if(_dsqEventFolder != NULL)
    if(_dsqEventFolder->isRegistered()) {
      _dsqEventFolder->syncronizeHistory(hwc);
      _dsqEventFolder->releaseFolder(hwc);
    }
}

void DataSeqCoordinator::setRegisterBus(Core::RegisterBus &regBus)
{
    DataSequencerMap::iterator itr;
    int uid(regBus.getDataSeqUid());

    itr = _dataSequencerMap.find(uid);
    if(itr == _dataSequencerMap.end()) {
        DataSequencer* dataSequencer(regBus.createDataSequencer());
        if(dataSequencer == NULL)
            COSMOS_THROW(Cosmos::RuntimeError, 
                         "DataSeqCoordinator::setRegisterBus createDataSequencer returned NULL pointer", "");

        _dataSequencerMap.insert(std::pair<int, DataSequencerPtr>(uid, dataSequencer));
        itr = _dataSequencerMap.find(uid);
        if(itr == _dataSequencerMap.end()) {
            COSMOS_THROW(Cosmos::RuntimeError, 
                         "DataSeqCoordinator::setRegisterBus insertion into map failed", "");
        }

        _dataSequencer = itr->second;
        if(_dataSequencer == NULL)
            COSMOS_THROW(Cosmos::RuntimeError, 
                         "DataSeqCoordinator::setRegisterBus: null DataSequencer returned from map", ""); 

        getDataSequencer().setRegisterBus(regBus);
        _activeSites |= regBus.getSites();
        _activeResources |= regBus.getRsrcId();

        // Insert sync point for start as first microinstruction
        getDataSequencer().addSyncPoint(true);

        // Get this new one synchronized to the existing ones
        for(unsigned int i=0; i<_numSyncPoints; ++i) {
            getDataSequencer().addSyncPoint();
        }

        // If any requests have been cached then record them now
        // in the order received and remove them from the cache.
        for(CachedRequestVector::iterator itr(_cachedRequestVector.begin()), 
                etr(_cachedRequestVector.end()); itr != etr; ++itr) {

            CachedGetTagRequest      *getTagRequest     (dynamic_cast<CachedGetTagRequest      *> (*itr));
            CachedGetTimerRequest    *getTimerRequest   (dynamic_cast<CachedGetTimerRequest    *> (*itr));
            CachedWaitForTagRequest  *waitForTagRequest (dynamic_cast<CachedWaitForTagRequest  *> (*itr));
            CachedWaitForTrigRequest *waitForTrigRequest(dynamic_cast<CachedWaitForTrigRequest *> (*itr));
            CachedGenTrigRequest     *genTrigRequest    (dynamic_cast<CachedGenTrigRequest     *> (*itr));

            if(getTagRequest != NULL) {
                // Guaranteed not to cache again since _dataSequencer != NULL
                Core::HwStatus::TagPtr tag(getTag(getTagRequest->getUdly()));
                _cachedGetTagMap[getTagRequest->getTag()] = tag;
                delete getTagRequest;
            }
            else if(getTimerRequest != NULL) {
                // Guaranteed not to cache again since _dataSequencer != NULL
                Core::HwStatus::TagPtr tag(getTimer(getTimerRequest->getId(), getTimerRequest->getUdly()));
                _cachedGetTagMap[getTimerRequest->getTag()] = tag;
                delete getTimerRequest;
            }
            else if(waitForTagRequest != NULL) {
                CachedGetTagMap::iterator itr(_cachedGetTagMap.find(waitForTagRequest->getTag()));
                if(itr == _cachedGetTagMap.end())
                    COSMOS_THROW(Cosmos::RuntimeError, "DataSeqCoordinator::setRegisterBus: setup error",
                                 "Found cached waitForTag Request without cached getTag Request");
                // Guaranteed not to cache again since _dataSequencer != NULL
                waitForTag(itr->second);
                delete waitForTagRequest;
            }
            else if(waitForTrigRequest != NULL) {
                // Guaranteed not to cache again since _dataSequencer != NULL
                waitForTrigger(waitForTrigRequest->getHWContext(), waitForTrigRequest->getEventMessage());
                delete waitForTrigRequest;
            }
            else if(genTrigRequest != NULL) {
                // Guaranteed not to cache again since _dataSequencer != NULL
                generateTrigger(genTrigRequest->getHWContext(), genTrigRequest->getEventMessage());
                delete genTrigRequest;
            }
            else {
                COSMOS_THROW(Cosmos::RuntimeError, 
                             "DataSeqCoordinator::setRegisterBus unexpected CachedRequest", "");
            }
        }
        _cachedRequestVector.clear();
    }
    else {
        _dataSequencer = itr->second;
        
        if(_dataSequencer == NULL)
            COSMOS_THROW(Cosmos::RuntimeError, 
                         "DataSeqCoordinator::setRegisterBus: null DataSequencer returned from map", ""); 

        // It's register bus has already been set but we need to reset 
        // it here so that it can calculate the correct hardware address. 
        // It will throw an exception if it does NOT share the data sequencer hardware.
        getDataSequencer().setRegisterBus(regBus);

        // It already has the initial wait for sync
        // It is already synchronized to the others
    }

    if(uid != _lastDsqUid) {
        _lastDsqUid = uid;
    }
}

int DataSeqCoordinator::postRead(unsigned int func)
{
    int index = getDataSequencer().postRead(func);
    unsigned int retrieveIndex(_retrieveIndex++);
    _dataSequencerRetrieveVector[retrieveIndex] = std::pair<DataSequencer*, int>(_dataSequencer, index);
    return retrieveIndex;
}

unsigned int DataSeqCoordinator::retrieveRead(int id)
{
    if (id >= (int)_dataSequencerRetrieveVector.size())
        COSMOS_THROW(Cosmos::RuntimeError, 
                     "DataSeqCoordinator::retrieveRead called with out of bounds id", ""); 

    std::pair<DataSequencer*, int> retrievePair(_dataSequencerRetrieveVector[id]);
    if(retrievePair.first == NULL)
        COSMOS_THROW(Cosmos::RuntimeError, 
                     "DataSeqCoordinator::retrieveRead found NULL DataSequencer*", ""); 

    return retrievePair.first->retrieveRead(retrievePair.second);
}

void DataSeqCoordinator::addSync()
{
    if(_dataSequencerMap.size() > 0) {
        ++_numSyncPoints;
        for(DataSequencerMap::const_iterator itr(_dataSequencerMap.begin()), 
                etr(_dataSequencerMap.end()); itr != etr; ++itr) {
        
            itr->second->addSyncPoint();
        }
    }
}

Core::HwStatus::TagPtr DataSeqCoordinator::getTag(unsigned int udly)
{
    if(_dataSequencer != NULL) {
        Core::HwStatus::TagPtr tag(_dataSequencer->getTag(udly));
        _getTagMap[tag] = _dataSequencer;
        return tag;
    }
    else {
        // Cache the call in the order received.
        // If _dataSequencer gets instantiated then record the cached calls.
        // At startSequence pass cached tag to cached waitForTag for any unrecordered calls.
        CachedGetTagRequest *getTagRequest(new CachedGetTagRequest(udly));
        _cachedRequestVector.push_back(getTagRequest);
        return getTagRequest->getTag();
    }
}

Core::HwStatus::TagPtr DataSeqCoordinator::getTimer(unsigned int id, unsigned int udly)
{
    if(_dataSequencer != NULL) {
        Core::HwStatus::TagPtr tag(_dataSequencer->getTimer(id, udly));
        _getTagMap[tag] = _dataSequencer;
        return tag;
    }
    else {
        // Cache the call in the order received.
        // If _dataSequencer gets instantiated then record the cached calls.
        // At startSequence pass cached tag to cached waitForTag for any unrecordered calls.
        CachedGetTimerRequest *getTimerRequest(new CachedGetTimerRequest(id, udly));
        _cachedRequestVector.push_back(getTimerRequest);
        return getTimerRequest->getTag();
    }
}

void DataSeqCoordinator::waitForTag2(Core::HwStatus::TagPtr tag, bool doAddSync)
{
    if(_dataSequencer != NULL) {
        // There is a special case for getTag/waitForTag pairs that MUST be handled here:
        // If getTag is cached followed by a command that calls setRegisterBus
        // (which removes it from the cache) followed by waitForTag which
        // reaches this code then exchange the cached tag for the real one
        //
        CachedGetTagMap::iterator cacheItr(_cachedGetTagMap.find(tag));
        if(cacheItr != _cachedGetTagMap.end()) {
            tag = cacheItr->second;
            _cachedGetTagMap.erase(cacheItr);
        }

        // We must use the dataSequencer that provided the tag.
        //
        GetTagMap::iterator itr(_getTagMap.find(tag));
        if(itr == _getTagMap.end()) {
            COSMOS_THROW(Cosmos::RuntimeError, 
                         "DataSeqCoordinator::waitForTag::cannot find DataSequencer in getTagMap", "");
        }
        itr->second->waitForTag(tag);
        if(doAddSync)
            addSync(); // add a sync to force all participants to sync to this point.
    }
    else {
        // Cache the call in the order received.
        // If _dataSequencer gets instantiated then record the cached calls.
        // At startSequence perform CPU waitForTag for any unrecordered calls.
        _cachedRequestVector.push_back(new CachedWaitForTagRequest(tag));
    }
}

void DataSeqCoordinator::waitForTag(Core::HwStatus::TagPtr tag)
{
    waitForTag2(tag, true); // true = doAddSync
}

void DataSeqCoordinator::waitForTrigger(Core::HWContext &hwc, Core::EventMessage &evtMsg)
{
    if(!_dataSequencerMap.empty()) {
        createEventFolder(); // no-op if already created
        Core::EventMessage *waitForTriggerEventMessage = _dsqEventFolder->findMessage(evtMsg.getName());
        if (!waitForTriggerEventMessage) {
            waitForTriggerEventMessage = &_dsqEventFolder->createMessage(evtMsg.getName());
            waitForTriggerEventMessage->dependOn(evtMsg);
        }
        const Core::EventMessage::IntentList &waitIntents(waitForTriggerEventMessage->getActionIntent());
        if (!waitIntents.empty()) {
            setResource(waitIntents[0]->getResource()); // Re-execute wait on currently assigned sequencer.
            getDataSequencer().addEventWait(_seqUsTimeout, *waitForTriggerEventMessage);
        }
        else {
            // Find the 1st sequencer for adding the wait availability
            DataSequencerMap::const_iterator itr(_dataSequencerMap.begin());
            DataSequencerMap::const_iterator etr(_dataSequencerMap.end());
            for(; itr != etr; ++itr) {
                if (itr->second->hasEventWaitAvailable()) {
                    itr->second->addEventWait(_seqUsTimeout, *waitForTriggerEventMessage);
                    break;
                }
            }
            if (itr == etr) {
                std::stringstream detail;
                detail << "Requested Event Message name = " << evtMsg.getName();
                COSMOS_THROW(Cosmos::RuntimeError, 
                             "DataSeqCoordinator::waitForTrigger: None of the active sequencers have any wait availability left", detail.str());
            }
        }
    }
    else {
        // Cache the call in the order received.
        // If _dataSequencer gets instantiated then record the cached calls.
        // At startSequence perform CPU waitForEvent for any unrecordered calls.
        _cachedRequestVector.push_back(new CachedWaitForTrigRequest(hwc, evtMsg));
    }
}

void DataSeqCoordinator::generateTrigger(Core::HWContext &hwc, Core::EventMessage &evtMsg)
{
    if(!_dataSequencerMap.empty()) {
        createEventFolder(); // no-op if already created
        Core::EventMessage *generateTriggerEventMessage = _dsqEventFolder->findMessage(evtMsg.getName());
        if (!generateTriggerEventMessage) {
            generateTriggerEventMessage = &_dsqEventFolder->createMessage(evtMsg.getName());
            generateTriggerEventMessage->dependOn(evtMsg);
        }
        const Core::EventMessage::IntentList &genIntents(generateTriggerEventMessage->getGenerationIntent());
        if (!genIntents.empty()) {
            setResource(genIntents[0]->getResource()); // Re-execute wait on currently assigned sequencer.
            getDataSequencer().addEventGen(*generateTriggerEventMessage);
        }
        else {
            // Find the 1st sequencer for adding the generate availability
            DataSequencerMap::const_iterator itr(_dataSequencerMap.begin());
            DataSequencerMap::const_iterator etr(_dataSequencerMap.end());
            for(; itr != etr; ++itr) {
                if (itr->second->hasEventGenAvailable()) {
                    itr->second->addEventGen(*generateTriggerEventMessage);
                    break;
                }
            }
            if (itr == etr) {
                std::stringstream detail;
                detail << "Requested Event Message name = " << evtMsg.getName();
                COSMOS_THROW(Cosmos::RuntimeError, 
                             "DataSeqCoordinator::generateTrigger: None of the active sequencers have any generate availability left", detail.str());
            }
        }
    }
    else {
        // Cache the call in the order received.
        // If _dataSequencer gets instantiated then record the cached calls.
        // At startSequence CPU generateTrigger for any unrecordered calls.
        _cachedRequestVector.push_back(new CachedGenTrigRequest(hwc, evtMsg));
    }
}

void DataSeqCoordinator::clearHistory(Core::HWContext &hwc, Core::EventMessage &evtMsg)
{
    if(_dsqEventFolder != NULL) {
        EventMessage *foundMsg = _dsqEventFolder->findMessage(evtMsg.getName());
        if(foundMsg != NULL) {
            foundMsg->clearHistory();
        }
    }
}

bool DataSeqCoordinator::hasOccured(Core::HWContext &hwc, Core::EventMessage &evtMsg)
{
    if(_dsqEventFolder != NULL) {
        EventMessage *foundMsg = _dsqEventFolder->findMessage(evtMsg.getName());
        if(foundMsg != NULL)
            if(foundMsg->hasOccured(hwc))
                return true;
    }
    return false;
}

// Called during DataSeqCoordinator::loadSequence for the case that 
// setRegisterBus has never been called (_dataSequencerMap.size() == 0).
// Used to emulate waitForTrigger and generateTrigger
// 
void DataSeqCoordinator::getEventMessageInfo(const Cosmos::PooledString &evtMsgName, int &syncId, std::string& intentStr)
{
    // Emulate what DataSequencer would have done.
    EventMessageMap::iterator itr = _eventMessageMap.find(evtMsgName);
    if(itr == _eventMessageMap.end()) {
        _eventMessageMap[evtMsgName] = _availSyncId++; // consume a HwEvent sync id
        itr = _eventMessageMap.find(evtMsgName);
    }
    syncId = itr->second;
    syncId += 1; // DataSeqCoordinator uses 1 event for sequencer synchronization.
    syncId = (syncId > 3) ? 1 : syncId;
    char intentChar('A' + syncId); // B,C,D,B,C,D,...
    std::stringstream ss;
    ss << "HwEvent=Sync" << intentChar;
    intentStr = ss.str();
}

void DataSeqCoordinator::closeRecording(Core::HWContext &hwc)
{
    if(_closed)
        COSMOS_THROW(Cosmos::RuntimeError, 
                     "DataSeqCoordinator::closeRecording has already been called", ""); 

    if((_dataSequencerMap.size() > 0) && (_cachedRequestVector.size() > 0))
        COSMOS_THROW(Cosmos::RuntimeError, 
                     "DataSeqCoordinator::closeRecording: found unrecorded cached tag requests", ""); 

    LTXC::Core::SiteHelper siteHelper(_activeSites);
    Core::HWContext::ResourcePusher rsrcPusherActive(hwc, _activeResources);
    ProcessContextDly x(hwc); // Process all remaining getTags not closed.

    for(DataSequencerMap::const_iterator itr(_dataSequencerMap.begin()), 
            etr(_dataSequencerMap.end()); itr != etr; ++itr) {

        itr->second->addSyncPoint();
        itr->second->closeRecording(hwc);
    }
    _getTagMap.clear(); // only useful while recording
    _closed = true;
}

void DataSeqCoordinator::loadSequence(Core::HWContext &hwc)
{    
    if(_loaded)
        return; 
    if(!_closed)
        COSMOS_THROW(Cosmos::RuntimeError, 
                     "DataSeqCoordinator::loadSequence called before closeRecording", ""); 

    if(_dataSequencerMap.size() == 0) {
        // Handle the special case where requests were cached but 
        // _dataSequencer was never allocated.

        // setup _dsqEventFolder for cached requests
        for(CachedRequestVector::iterator itr(_cachedRequestVector.begin()), 
                etr(_cachedRequestVector.end()); itr != etr; ++itr) {
    
            CachedGetTagRequest      *getTagRequest     (dynamic_cast<CachedGetTagRequest      *>(*itr));
            CachedGetTimerRequest    *getTimerRequest   (dynamic_cast<CachedGetTimerRequest    *>(*itr));
            CachedWaitForTagRequest  *waitForTagRequest (dynamic_cast<CachedWaitForTagRequest  *>(*itr));
            CachedWaitForTrigRequest *waitForTrigRequest(dynamic_cast<CachedWaitForTrigRequest *>(*itr));
            CachedGenTrigRequest     *genTrigRequest    (dynamic_cast<CachedGenTrigRequest     *>(*itr));
    
            if(getTagRequest != NULL) {
                continue; // handled during startSequence
            }
            else if(getTimerRequest != NULL) {
                continue; // handled during startSequence
            }
            else if(waitForTagRequest != NULL) {
                continue; // handled during startSequence
            }
            else if(waitForTrigRequest != NULL) {
                int syncId;
                std::string intentStr;
                Core::EventMessage &evtMsg(waitForTrigRequest->getEventMessage());
                getEventMessageInfo(evtMsg.getName(), syncId, intentStr);
                createEventFolder(); // no-op if already created
                Core::EventMessage &waitForTriggerEventMessage = _dsqEventFolder->createMessage(evtMsg.getName()); // "non-failure find"
                Core::Resource genRsrcs;
                const Core::EventMessage::IntentList genIntentList(evtMsg.getGenerationIntent());
                for(Core::EventMessage::IntentList::const_iterator itr(genIntentList.begin()), etr(genIntentList.end()); itr != etr; ++itr)
                    genRsrcs += (*itr)->getResource();
                if(!genRsrcs.any())
                    COSMOS_THROW(Cosmos::RuntimeError, 
                                 "DataSeqCoordinator::loadSequence: WaitForTrigger EventMessage has no resources", "");
                waitForTriggerEventMessage.addIntent(new Core::EventMessage::Intent(_psDatSeq, genRsrcs, intentStr), true); // is actor
                waitForTriggerEventMessage.dependOn(evtMsg);
            }
            else if(genTrigRequest != NULL) {
                int syncId;
                std::string intentStr;
                Core::EventMessage &evtMsg(genTrigRequest->getEventMessage());
                getEventMessageInfo(evtMsg.getName(), syncId, intentStr);
                createEventFolder(); // no-op if already created
                Core::EventMessage &generateTrigEventMessage = _dsqEventFolder->createMessage(evtMsg.getName()); // "non-failure find"
                Core::Resource actRsrcs;
                const Core::EventMessage::IntentList actIntentList(evtMsg.getActionIntent());
                for(Core::EventMessage::IntentList::const_iterator itr(actIntentList.begin()), etr(actIntentList.end()); itr != etr; ++itr)
                    actRsrcs += (*itr)->getResource();
                if(!actRsrcs.any())
                    COSMOS_THROW(Cosmos::RuntimeError, 
                                 "DataSeqCoordinator::loadSequence: GenerateTrigger EventMessage has no resources", "");
                generateTrigEventMessage.addIntent(new Core::EventMessage::Intent(_psDatSeq, actRsrcs, intentStr), false); // is generator
                generateTrigEventMessage.dependOn(evtMsg);
            }
            else {
                COSMOS_THROW(Cosmos::RuntimeError, 
                             "DataSeqCoordinator::loadSequence unexpected CachedRequest", "");
            }
        }
        if(_dsqEventFolder != NULL) {
            // _dsqEventFolder->displayConfig(std::cout);
            // _dsqEventFolder->displayEvents(std::cout);
            _dsqEventFolder->allocateEvents();
        }
    }
    else { // _dataSequencerMap.size() > 0

        LTXC::Core::SiteHelper siteHelper(_activeSites);
        Core::HWContext::ResourcePusher rsrcPusherActive(hwc, _activeResources);
        createEventFolder(); // no-op if already created
        _dsqStartEventMessage = &_dsqEventFolder->createMessage(_psDsqDone); // "non-failure find"
        if(_dsqStartEventMessage == NULL) {
            COSMOS_THROW(Cosmos::RuntimeError,
                         "DataSeqCoordinator::loadSequence dsqEventFolder->createMessage return uninitialized pointer", "");
        }

        for(DataSequencerMap::const_iterator itr(_dataSequencerMap.begin()), 
                etr(_dataSequencerMap.end()); itr != etr; ++itr) {

            itr->second->loadSequence(hwc, *_dsqStartEventMessage);
        }
        // _dsqEventFolder->displayConfig(std::cout);
        // _dsqEventFolder->displayEvents(std::cout);
        _dsqEventFolder->allocateEvents();
    }
    _loaded = true;
}

Core::HwStatus::TagPtr DataSeqCoordinator::startSequence(Core::HWContext &hwc)
{
    LTXC::Core::SiteHelper siteHelper(_activeSites);
    Core::HWContext::ResourcePusher rsrcPusherActive(hwc, _activeResources);
    Core::BasicAccumTag *accumTag(new Core::BasicAccumTag(_seqUsTimeout));
    if(_started) {
        // Check if we're not busy before we start again.
        bool busy(false), timedOut(false);
        checkHwStatus(hwc, busy, timedOut);
        if(!busy)
            _started = false;
        else
            COSMOS_THROW(Cosmos::RuntimeError, 
                         "DataSeqCoordinator::startSequence: sequence is already running.", ""); 
    }
    if(!_loaded)
        COSMOS_THROW(Cosmos::RuntimeError, 
                     "DataSeqCoordinator::startSequence called before loadSequence", ""); 
    
    _timedOut = false; // for sw emulation of waitForTrigger
    if(_dataSequencerMap.size() == 0) {
        // Handle the special case where requests were cached but 
        // _dataSequencer was never allocated.
        
        if((_dsqEventFolder != NULL) && (!_dsqEventFolder->isRegistered()))
            _dsqEventFolder->registerFolder(hwc);

        // emulate data sequencer for cached requests
        _cachedGetTagMap.clear();
        for(CachedRequestVector::iterator itr(_cachedRequestVector.begin()), 
                etr(_cachedRequestVector.end()); itr != etr; ++itr) {

            CachedGetTagRequest      *getTagRequest     (dynamic_cast<CachedGetTagRequest      *>(*itr));
            CachedGetTimerRequest    *getTimerRequest   (dynamic_cast<CachedGetTimerRequest    *>(*itr));
            CachedWaitForTagRequest  *waitForTagRequest (dynamic_cast<CachedWaitForTagRequest  *>(*itr));
            CachedWaitForTrigRequest *waitForTrigRequest(dynamic_cast<CachedWaitForTrigRequest *>(*itr));
            CachedGenTrigRequest     *genTrigRequest    (dynamic_cast<CachedGenTrigRequest     *>(*itr));
    
            if(getTagRequest != NULL) {
                // Provide a lookup for waitForTagRequest to match this getTagRequest
                Core::HwStatus::TagPtr tag(getTagRequest->getTag());
                _cachedGetTagMap[tag] = tag;
            }
            else if(getTimerRequest != NULL) {
                // Provide a lookup for waitForTagRequest to match this getTagRequest
                Core::HwStatus::TagPtr tag(getTimerRequest->getTag());
                _cachedGetTagMap[tag] = tag;
            }
            else if(waitForTagRequest != NULL) {
                CachedGetTagMap::iterator itr(_cachedGetTagMap.find(waitForTagRequest->getTag()));
                if(itr == _cachedGetTagMap.end())
                    COSMOS_THROW(Cosmos::RuntimeError, 
                                 "DataSeqCoordinator::startSequence: found cached waitForTag Request without cached getTag Request", "");
                // Do a CPU wait
                Cosmos::MicroSecDelay(itr->second.get()).wait(itr->second.get()->initialDelay());
            }
            else if(waitForTrigRequest != NULL) {
                if(!waitForTrigRequest->getEventMessage().hasOccured())
                    _timedOut = true;
            }
            else if(genTrigRequest != NULL) {
                genTrigRequest->getEventMessage().generateEvent(hwc); // generate a CPU event
            }
            else {
                COSMOS_THROW(Cosmos::RuntimeError, 
                             "DataSeqCoordinator::loadSequence unexpected CachedRequest", "");
            }
        }
    }
    else { // _dataSequencerMap.size() > 0
        if(_dsqEventFolder == NULL)
            COSMOS_THROW(Cosmos::RuntimeError, 
                         "DataSeqCoordinator::startSequence found NULL dsqEventFolder", ""); 
        
        if(_dsqStartEventMessage == NULL)
            COSMOS_THROW(Cosmos::RuntimeError, 
                         "DataSeqCoordinator::startSequence found NULL dsqStartEventMessage", ""); 

        if(!_dsqEventFolder->isRegistered())
            _dsqEventFolder->registerFolder(hwc); // Will throw an exception if already registered
        
        Core::HwStatus::TagPtr activeTag;
        Cosmos::MicroSecDelay seqReady;
        for(DataSequencerMap::const_iterator itr(_dataSequencerMap.begin()), 
                etr(_dataSequencerMap.end()); itr != etr; ++itr) {

            activeTag = itr->second->startSequence(hwc); // will start but wait for an event to continue
            seqReady |= activeTag.get();
            accumTag->accum(activeTag);
        }
        
        seqReady.wait();
        if (!seqReady.isDone())
            COSMOS_THROW(Cosmos::RuntimeError, 
                         "DataSeqCoordinator::startSequence seqReady is not done", "");
        
        _dsqStartEventMessage->generateEvent(hwc);
    }
    _started = true;
    return accumTag;
}

Core::HwStatus::TagPtr DataSeqCoordinator::getSequenceDone(Core::HWContext &hwc, int usTimeout)
{
    LTXC::Core::SiteHelper siteHelper(_activeSites);
    Core::HWContext::ResourcePusher rsrcPusherActive(hwc, _activeResources);
    Core::BasicAccumTag *doneTag(new Core::BasicAccumTag(usTimeout));
    if(_dataSequencerMap.size() > 0) {
        for(DataSequencerMap::const_iterator itr(_dataSequencerMap.begin()), 
                etr(_dataSequencerMap.end()); itr != etr; ++itr) {
            
            doneTag->accum(itr->second->getSequenceDone(hwc, usTimeout));
        }
    }
    return doneTag;
}

void DataSeqCoordinator::checkHwStatus(Core::HWContext &hwc, bool &busy, bool &timedOut) const
{
    // Note: if(_dataSequencerMap.size() == 0) then _timedOut may have been set to true
    // by a CachedWaitForTrigRequest within DataSeqCoordinator::startSequence.
    // The only way to clear it would be to call startSequence again.
    //
    // if(_dataSequencerMap.size() > 0) then it is possible that this method
    // was called before the sequencer was done and had not yet timed out
    // so it is reasonable to call it multiple times. 
    //
    if(_dataSequencerMap.size() == 0) {
        // no real sequencers
        busy = false;
        timedOut = _timedOut;
    }
    else {
        LTXC::Core::SiteHelper siteHelper(_activeSites);
        Core::HWContext::ResourcePusher rsrcPusherActive(hwc, _activeResources);
        busy = false;
        timedOut = false;

        for(DataSequencerMap::const_iterator itr(_dataSequencerMap.begin()), 
                etr(_dataSequencerMap.end()); itr != etr; ++itr) {
            
            bool bz, to;
            itr->second->checkHwStatus(hwc, bz, to);
            busy |= bz;
            timedOut |= to;
        }
    }
}

void DataSeqCoordinator::processResults(Core::HWContext &hwc)
{
    LTXC::Core::SiteHelper siteHelper(_activeSites);
    Core::HWContext::ResourcePusher rsrcPusherActive(hwc, _activeResources);
    for(DataSequencerMap::const_iterator itr(_dataSequencerMap.begin()), 
            etr(_dataSequencerMap.end()); itr != etr; ++itr) {
        
        itr->second->processResults(hwc);
    }
}

void DataSeqCoordinator::stopSequence(Core::HWContext &hwc)
{
    LTXC::Core::SiteHelper siteHelper(_activeSites);
    Core::HWContext::ResourcePusher rsrcPusherActive(hwc, _activeResources);
    for(DataSequencerMap::const_iterator itr(_dataSequencerMap.begin()), 
            etr(_dataSequencerMap.end()); itr != etr; ++itr) {
        
        itr->second->stopSequence(hwc);
    }
    _started = false;
}

bool DataSeqCoordinator::isProcessed() const
{
    bool isproc(true);
    for(DataSequencerMap::const_iterator itr(_dataSequencerMap.begin()), 
            etr(_dataSequencerMap.end()); itr != etr; ++itr) {
        
        isproc &= itr->second->isProcessed();
    }
    return isproc;
}

void DataSeqCoordinator::display(Core::HWContext &hwc) const
{
    LTXC::Core::SiteHelper siteHelper(_activeSites);
    Core::HWContext::ResourcePusher rsrcPusherActive(hwc, _activeResources);

    std::cout << "DataSeqCoordinator::display() this " << this << std::endl;
    std::cout << std::endl;
    std::cout << "  _uid:             " << _uid << std::endl;
    std::cout << "  _name:            " << _name << std::endl;
    std::cout << "  _seqUsTimeout:    " << _seqUsTimeout << std::endl;
    std::cout << "  _closed:          " << _closed << std::endl;
    std::cout << "  _loaded:          " << _loaded << std::endl;
    std::cout << "  _started:         " << _started << std::endl;
    std::cout << "  _timedOut         " << _timedOut << std::endl;
    std::cout << "  _lastDsqUid       " << _lastDsqUid << std::endl;
    std::cout << "  _numSyncPoints:   " << _numSyncPoints << std::endl;
    std::cout << "  _retrieveIndex:   " << _retrieveIndex << std::endl;
    std::cout << "  _activeSites:     " << _activeSites << std::endl;
    std::cout << "  _activeResources: " << _activeResources << std::endl;
    std::cout << "  _availSyncId:     " << _availSyncId << std::endl;
    std::cout << "  getSites():       " << getSites() << std::endl;

    std::cout << std::endl;
    std::cout << "  _dsqEventFolder: " << std::endl;
    _dsqEventFolder->displayConfig(std::cout);
    std::cout << std::endl;

    std::cout << "  _dataSequencerMap.size() " << _dataSequencerMap.size() << std::endl;
    
    for(DataSequencerMap::const_iterator itr(_dataSequencerMap.begin()), 
            etr(_dataSequencerMap.end()); itr != etr; ++itr) {
        
        itr->second->display(hwc);
    }
}

//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
DSeqMicroSecDelay::DSeqMicroSecDelay(): Cosmos::MicroSecDelay()
{
}

//-----------------------------------------------------------------------------
DSeqMicroSecDelay::~DSeqMicroSecDelay()
{
}

//-----------------------------------------------------------------------------
DSeqMicroSecDelay &DSeqMicroSecDelay::operator=(const Cosmos::MicroSecDelay &rhs)
{
    COSMOS_THROW(Cosmos::RuntimeError, 
                 "DSeqMicroSecDelay::operator=(const Cosmos::MicroSecDelay &rhs) illegal operation", "");
}

//-----------------------------------------------------------------------------
DSeqMicroSecDelay &DSeqMicroSecDelay::operator|=(const Cosmos::MicroSecDelay &rhs)
{
    COSMOS_THROW(Cosmos::RuntimeError, 
                 "DSeqMicroSecDelay::operator|=(const Cosmos::MicroSecDelay &rhs) illegal operation", "");
}

//-----------------------------------------------------------------------------
DSeqMicroSecDelay &DSeqMicroSecDelay::operator=(unsigned int usdly)
{
    _end = usdly;
    return *this;
}

//-----------------------------------------------------------------------------
DSeqMicroSecDelay &DSeqMicroSecDelay::operator|=(unsigned int usdly)
{
    if(_end  < usdly) _end = usdly;
    return *this;
}

//-----------------------------------------------------------------------------
DSeqMicroSecDelay &DSeqMicroSecDelay::operator=(DelayItemPtr item)
{
    HwStatus::Tag *tag(dynamic_cast<HwStatus::Tag *>(item.get()));
    if(tag == 0) {
        COSMOS_THROW(Cosmos::RuntimeError, 
                     "DSeqMicroSecDelay::operator=(DelayItemPtr item): item must resolve to a  HwStatus::Tag", "");
    }
    Cosmos::MicroSecDelay::operator=(item);
    return *this;
}

//-----------------------------------------------------------------------------
DSeqMicroSecDelay &DSeqMicroSecDelay::operator|=(DelayItemPtr item)
{
    HwStatus::Tag *tag(dynamic_cast<HwStatus::Tag *>(item.get()));
    if(tag == 0) {
        COSMOS_THROW(Cosmos::RuntimeError, 
                     "DSeqMicroSecDelay::operator=(DelayItemPtr item): item must resolve to a  HwStatus::Tag", "");
    }
    Cosmos::MicroSecDelay::operator|=(item);
    return *this;
}

//-----------------------------------------------------------------------------
bool DSeqMicroSecDelay::isDone()
{
    COSMOS_THROW(Cosmos::RuntimeError, 
                 "DSeqMicroSecDelay::isDone() illegal operation", "");
}

//-----------------------------------------------------------------------------
void DSeqMicroSecDelay::wait()
{
    LTXC::Core::HWContext &hwc(LTXC::Core::HWContext::getCurrentThreadHWContext());
    LTXC::Core::Register &reg(hwc.getRegister());
    LTXC::Core::DataSeqCoordinator *dsc(dynamic_cast<LTXC::Core::DataSeqCoordinator*>(&reg));
    if(dsc == NULL) {
        COSMOS_THROW(Cosmos::RuntimeError, 
                     "DSeqMicroSecDelay::wait(): reg did not cast to a DataSeqCoordinator", "");
    }

    for(DlyItemList::const_iterator itr(_dlyList.begin()), etr(_dlyList.end()); itr != etr; ++itr) {
        HwStatus::Tag *tag(dynamic_cast<HwStatus::Tag *>(*itr));
        if(tag != 0) {
            dsc->waitForTag2(tag, false);
        }
        else {
            COSMOS_THROW(Cosmos::RuntimeError, 
                         "DSeqMicroSecDelay::wait(): _dlyList item did not resolve to a HwStatus::Tag", "");
        }
    }
    dsc->addSync();
    Cosmos::MicroSecDelay::clear();
}

//-----------------------------------------------------------------------------
void DSeqMicroSecDelay::clear()
{
    COSMOS_THROW(Cosmos::RuntimeError, 
                 "DSeqMicroSecDelay::clear() illegal operation", "");
}

//-----------------------------------------------------------------------------
unsigned int DSeqMicroSecDelay::remaining() const
{
    COSMOS_THROW(Cosmos::RuntimeError, 
                 "DSeqMicroSecDelay::remaining() illegal operation", "");
}
