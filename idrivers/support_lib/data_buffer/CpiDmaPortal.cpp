/*************************************************************************\
* (c) Copyright 2021-2021, Cohu Corporation                               *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in writing *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.                All Rights Reserved. *
\*************************************************************************/
#include "CpiDmaPortal.h" // First include to assure can compile standalone.
#include "config/infrastructures/PhxInfrastruc/databus/CpiRegisterBus.h"
#include "cosmlib/thread_support/BasicThread.h"
#include "testerbus/hwaccess/HWContext.h"
#include "include/phoenixItf_ioctl.h"

using namespace LTXC;
using NamedBuffer::CpiDmaReadContext;

namespace {
    class PortalRoot {
        class ReadTracker : public Cosmos::BasicThread {
            void Exec(); // Thread to track DMA progress on each active DMA to NamedBuffer.
        public:
            ReadTracker():BasicThread("NameBuff.CpiDmaPortal") {
                if (!Core::HWContext::isSimMode()) 
                    startup(); // Only startup thread on real HW.  NO need in simulation.
            }
            ~ReadTracker() {
                shutdown();
            }
        };

        Cosmos::Mutex                  _mu;
        Cosmos::Mutex::WakeupCondition _wakeFlg;
        ReadTracker                    _trackerThread;

        std::set<CpiDmaReadContext*>   _activeDmas;
        ulong64                        _updCount;

        PortalRoot(): _updCount(0) {
        }
        ~PortalRoot() {}

    public:
        static PortalRoot &get() {
            static PortalRoot *self(new PortalRoot);
            return *self;
        }

        Cosmos::Mutex &getMutex() { return _mu; }

        void addDmaContext(CpiDmaReadContext *cxt) {
            Cosmos::Mutex::Lock lock(_mu);
            _activeDmas.insert(cxt);
            _updCount++;
            _wakeFlg.signal(); // Start poller thread if not already running.
        }
        void eraseDmaContext(CpiDmaReadContext *cxt) {
            Cosmos::Mutex::Lock lock(_mu);
            _activeDmas.erase(cxt);
            _updCount++;
        }
    };
}

//---------------------------------------------------------------------------------------------------------------
CpiDmaReadContext::CpiDmaReadContext(const RuntimeManager::TestGroup &grp, const DataBuffer::BufferHandle h, Phoenix::CpiRegBus &b, ulong64 z):
    BufferWriter(h, grp), _regBus(b), _bytesToXfer(z), _offsBytes(0), _currBytes(0), _lastDma(0)
{
}

CpiDmaReadContext::~CpiDmaReadContext()
{
    if (std::uncaught_exceptions()) setDataComplete(true);
    else setAvailableBytes(_bytesToXfer,true);
}

bool CpiDmaReadContext::setDmaCurrBytes(ulong64 numBytes, bool isSim)
{ // In portal.root lock when called from background Exec method.
    bool firstTime(!isSim && (_lastDma == 0));
    if (!firstTime && (numBytes <= _lastDma))
        return false; // Assure we wait for DMA activity on current transaction.
    _lastDma = numBytes; 
    numBytes += _offsBytes;
    if (firstTime || (numBytes <= _currBytes))
        return false; // No change to report to dataBuffer.
    _currBytes = numBytes;
    
    setAvailableBytes(numBytes, false);
    return true;
}

//---------------------------------------------------------------------------------------------------------------
//---------------------------------------------------------------------------------------------------------------
CpiDmaReadContext::EnableUpdate::EnableUpdate(CpiDmaReadContext &p, ulong64 dSize, ulong64 offs):
    _parent(p), _sectionEnd(dSize+offs)
{
    _parent._offsBytes = offs;
    _parent._lastDma   = 0;
    PortalRoot::get().addDmaContext(&_parent);
}
                
CpiDmaReadContext::EnableUpdate::~EnableUpdate()
{
    PortalRoot::get().eraseDmaContext(&_parent); // Once erased from list, parent data is not changing in poller thread.
}
                
//---------------------------------------------------------------------------------------------------------------
//---------------------------------------------------------------------------------------------------------------
// Once CpiTracker is created, it runs until killed (process termination). 
void PortalRoot::ReadTracker::Exec() 
{
    PortalRoot &root(PortalRoot::get());
    struct IdRegPair {
        CpiDmaReadContext  *_parent; // Buffer context being checked.
        const ulong64       _refUid; //  id of parent at time if capture.
        Phoenix::CpiRegBus &_regBus; //  independent link to the regBus, since parent can go away at any time.
        IdRegPair(CpiDmaReadContext *rhs):
            _parent(rhs), _refUid(rhs->getUid()), _regBus(rhs->regBus() ) {
        }
        bool stillActive(PortalRoot &root) {
            auto itr(root._activeDmas.find(_parent));
            if (itr == root._activeDmas.end())
                return false;
            return (*itr)->getUid() == _refUid;
        }
    };
    std::vector<IdRegPair> scanList;
    ulong64 scanBldId(0);
    Cosmos::Mutex::Lock lock(root._mu, false);
	while(!isInShutdown()) {
        lock.lock(); // Lock to look at _activeDma list.
        while (scanList.empty()) { // Start wakeup sequence.
            scanBldId = root._updCount; // Capture scantable bldId as updCount of activeDma set.
            for(auto x : root._activeDmas)
                if (x != 0)
                    scanList.push_back(IdRegPair(x));

            if (scanList.empty()) {
                Cosmos::MicroSecDelay pollDly(500000); // Wakeup every 0.5sec when idle.
                root._wakeFlg.wait(root._mu, pollDly);
            }
        }
        lock.unlock(); // Done with activeDma list

        bool hadChange(false);  // Do scan of regBus dma activity outside of lock.
        Phoenix::CpiRegBus *currRegBus(0);
        while(!scanList.empty()) {
            IdRegPair &cp(scanList.back());
            lock.lock();  // Do not check item if not active.
            bool stillActive(cp.stillActive(root)); // Verify still active.
            lock.unlock();

            if(stillActive) {
                currRegBus = &cp._regBus;

                PHX_DMA_COUNT availBytes(0); // No timeout, return current count immediately.
                if (currRegBus->devIoctl(PHX_IOCTL_DMA_COUNT, &availBytes) < 0) // Do ioctl outside of lock.  No wait here.
                    return; // If we get an exception, exit the thread as this feature is not supported.
                lock.lock();
                if (cp.stillActive(root)) // Cannot update item if it is nolonger active.
                    hadChange |= cp._parent->setDmaCurrBytes(availBytes.bytesTransferred);
                lock.unlock();
            }
            scanList.pop_back(); // Remove element without memory deletion.
        }
        if (!isInShutdown() && currRegBus && !hadChange) {
            lock.lock();
            hadChange |= (scanBldId != root._updCount); // check dmalist for change also.
            lock.unlock();            
            if (!hadChange) { // No change of any kind, wait for RegBus wakeup or pollDly

                PHX_DMA_COUNT availBytes(10000); // 10ms timeout
                currRegBus->devIoctl(PHX_IOCTL_DMA_COUNT, &availBytes); // Wait for some activity
            }
        }
    }
}
