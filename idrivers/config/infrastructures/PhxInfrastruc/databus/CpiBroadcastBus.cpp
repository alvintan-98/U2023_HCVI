/*************************************************************************\    
* (c) Copyright 2022      Cohu Inc,         unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Cohu.      All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Cohu.          All Rights Reserved.                                *
\*************************************************************************/    
#include "CpiBroadcastBus.h"
#include "testerbus/hwaccess/Register.h"
#include "testerbus/resource/Resource.h"
#include "testerbus/resource/ResourceManager.h"
#include "testerbus/manager/InstrumentTable.h"
#include "instrument_generic/generic/Instrument.h"
#include <iomanip>

// For RSRC_MSK / RSRC_MSK_P definition.
#include "registers/CPIN_ONLY.h"

using namespace LTXC;
using Phoenix::CpiBroadcastBus;
using Phoenix::CpiSimBroadcast;

//------------------------------------------------------------------------------
namespace {
    const Core::ResourceId &buildRsrcId(const Phoenix::CpiBusTable &tbl) {
        if (tbl.empty()) 
            return Core::RegisterBus::getNullBus().getRsrcId();

        std::string baseName(tbl.front()->getInstrInfo().getId().partName());
        if(baseName.substr(0,4) == "PHX_")
            baseName.erase(0,4);
        std::string busName("Bcst"+baseName);
        Cosmos::BitMask fullMsk;
        for(auto rbus : tbl)
            fullMsk += rbus->getRsrcId().getMask();
        return Core::ResourceManager::Reference().createResourceGroup(busName, fullMsk);
    }
}

//------------------------------------------------------------------------------
CpiBroadcastBus::CpiBroadcastBus(const Core::InstrumentInfo &par, const Phoenix::CpiBusTable &tbl, void *mAddr, unsigned rCap):
    _parInfo(par), _rsrcId(buildRsrcId(tbl)), _memMap(mAddr), _busTable(tbl), _rsrcMap(rCap)
{
    if (_busTable.empty()) 
        COSMOS_THROW(Cosmos::RuntimeError,
                     "CpiBroadcastBus cannot be created with empty BusTable.", "ParentInstr="+par.getName());

    Core::HwAccess reg;
    std::map<const Core::InstrumentInfo*, Cosmos::BitMask> slotSegs; // Table to build segments per slot info.
    for(auto bus : _busTable)
        slotSegs[&bus->getInstrInfo()] += bus->getSegId();
    for(auto const &sSeg : slotSegs) 
        if (sSeg.second.isMulti()) { // MultiSegments on slot.  Need to program CPI Broadcast enable.
            using namespace CPIN_ONLY::SEG0::CPIN;
            reg.setRegisterBus(sSeg.first->getInstr().getRegisterBusByName("Seg0"));
            unsigned mask(sSeg.second.extract(0)); // Get SegBus enable mask. 
            mask >>= 1; // Shift seg1 to bit0 position.
            reg.write(BRDCST_EN, (BRDCST_EN_SEG_WE |  // Enable selected segments to be writen with Bar5 MRW transaction.
                                  ((mask << BRDCST_EN_SEG_OFFSET) & BRDCST_EN_SEG)));
        }
}

CpiBroadcastBus::~CpiBroadcastBus()
{
}

const Core::InstrumentInfo &CpiBroadcastBus::getParentInfo() const
{
    return _parInfo;
}

std::string CpiBroadcastBus::getName(bool full) const
{
    if (full) return _parInfo.getPathName()+"."+_rsrcId.getName();
    return _rsrcId.getName();
}

const Core::ResourceId &CpiBroadcastBus::getRsrcId() const
{
    return _rsrcId;
}

void CpiBroadcastBus::display(std::ostream &ost, bool doDump, const std::string &offs) const
{
    Cosmos::Mutex::Lock lock(getFirstBus().getSegMutex()); // _rsrcMap LRU access must be locked.
    ost<<offs<<getName()<<" = "<<_busTable.size()<<" segments, ";
    _rsrcMap.print(ost);
    ost<<", "<<getRsrcId()
       <<std::endl;
    if (doDump) {
        ost<<offs<<" MemMap: "<<_memMap<<"["<<std::hex<<(getFirstBus().getHwMask()|Phoenix::CpiRegBus::FuncMask)
           <<"]"<<std::endl;
        _rsrcMap.dumpTbl(ost, offs+" ");
        
        { 
            Core::HwAccess reg;
            using namespace CPIN_ONLY::SEG0::CPIN; // Display broadcast seg0 reg counts.  Do not clear.
            reg.setRegisterBus(_parInfo.getInstr().getRegisterBusByName("Seg0"));
            unsigned numWr(reg.read(BRDCST_MRW)); // At thctl, these numbers should be 0.
            unsigned numRd(reg.read(BRDCST_MRR));
            unsigned bmsk(reg.read(BRDCST_EN));
            ost<<offs<<" HwBusInfo: Parent:"<<_parInfo.getIndexName()<<":"<<_parInfo.getName();
            if (bmsk != 0) ost<<" SegEnable:"<<std::hex<<bmsk<<std::dec;
            ost<<" detected Wr/Rds:"<<numWr<<" "<<numRd;
            if (numRd != 0) ost<<" **** Expected 0 ****";
            ost<<std::endl;

            Cosmos::BitMask msegSlots;
            Cosmos::BitMask slots;
            for(auto bus : _busTable) {
                int slot(bus->getInstrInfo().getSlotId());
                if(slots[slot]) msegSlots += slot; // Multiple segments on slot, must be using CPI broadcast.
                else slots += slot;
            }
            Core::TesterBus::InstrumentTable &iTbl(Core::TesterBus::InstrumentTable::getInstrumentTable());
            for(Cosmos::BitMask::iterator itr(msegSlots.begin()); !itr.atEnd(); ++itr) {
                Core::Instrument *inst(iTbl.getInstrument(*itr));
                if (inst != &_parInfo.getInstr()) {
                    reg.setRegisterBus(inst->getRegisterBusByName("Seg0"));
                    numWr = reg.read(BRDCST_MRW); // Num broadcast writes seen by instrument.
                    numRd = reg.read(BRDCST_MRR); // Should never see a broadcast read at the instrument.
                    bmsk  = reg.read(BRDCST_EN);

                    ost<<offs<<"  "<<reg.getRegisterBusName()
                       <<" SegEnable:"<<std::hex<<bmsk<<std::dec
                       <<" detected Wr/Rds:"<<numWr<<" "<<numRd;
                    if (numRd != 0) ost<<" **** Expected 0 reads ****";
                    ost<<std::endl;
                }
            }
        }
    }
}

//------------------------------------------------------------------------------
//---------------------------------------------------------------------
Phoenix::CpiRegBus &CpiBroadcastBus::getFirstBus() const
{
    return *_busTable.front(); // Always have a valid table to get here.
}

std::string CpiBroadcastBus::determineRegisterName(unsigned int hwaddr)
{
    return getFirstBus().determineRegisterName(hwaddr);
}

const XDB::RegisterTable &CpiBroadcastBus::getRegisterTable()
{
    return getFirstBus().getRegisterTable();
}

bool CpiBroadcastBus::statusItemExists(const std::string &name) const
{
    return getFirstBus().statusItemExists(name);
}

void CpiBroadcastBus::getStatusItems(Cosmos::ArrayOfString &names) const
{
    getFirstBus().getStatusItems(names);
}

//---------------------------------------------------------------------
unsigned int CpiBroadcastBus::mapToHw(unsigned int funcC, Core::RegisterBus::RegException&, Core::Register &reg, bool)
{
	if (funcC <= CpiRegBus::FuncMask) // Or in rsrc code.
		return funcC | reg.getRsrcCode();

    unsigned hwMask(getFirstBus().getHwMask());
	if ((funcC & ~(hwMask | CpiRegBus::FuncMask)) == 0) // Rsrc included (debug / hwStatus usage)
		return funcC;

	std::stringstream detail;
	detail<<"Addr["<<std::hex<<funcC<<std::dec<<"]";
	COSMOS_THROW(Cosmos::RuntimeError,
				 (getName()+":CpiBroadcastBus non-existent Register accessed"), detail.str());
}

//---------------------------------------------------------------------
void CpiBroadcastBus::setResource(const Core::Resource &rsrc, Core::Register &reg)
{
    Cosmos::BitMask broadcastRsrcs;
	if (rsrc.any())
        rsrc.constructMask(broadcastRsrcs, true); // Get site adjusted bitMask;

    unsigned hwMask(getFirstBus().getHwMask());
    if (broadcastRsrcs.first() < 0)
        reg.setRsrcCode(CpiRegBus::NoopRsrc & hwMask); // Nothing selected, use noop resource.
    else {
        Cosmos::Mutex::Lock lock(getFirstBus().getSegMutex()); // _rsrcMap LRU access must be locked.
        using namespace CPIN_ONLY::SEG1::CPIN;
        auto rIdx(_rsrcMap.find(broadcastRsrcs)); // Find index and put into RSRC_MSK_P register format.
        if (rIdx.second) { // Need to load bitMask to RsrcMask register for each segment.
            for(auto rbus : _busTable) { // For Broadcast, All segments must be loaded whether they are used or not.
                reg.setRegisterBus(rbus->tracedSelf()); // Point to traced segment registerBus. 
                CpiRegBus::SegBusRsrcWriter::getWriter(*rbus).setForBroadcast(broadcastRsrcs, reg, *rbus);
            }
            // Done with RsrcMask update. 
            reg.setRegisterBus(tracedSelf()); // Repoint to broadcast bus (tracedSelf).
        }
        CpiRegBus::SegBusRsrcWriter::getWriter(*_busTable.front()).writeResourceMemIndex(reg, rIdx.first, rIdx.second);
        reg.setRsrcCode(CpiRegBus::RmskRsrc & hwMask); // Select RsrcGrp in reg object.
    }
}

void CpiBroadcastBus::write(unsigned int hwaddr, unsigned int value)
{
    *((volatile unsigned int *)(hwaddr + (unsigned char *)_memMap)) = value;
}

//----------------------------------------------------------------------------
namespace {
	// Hw based routines to issue 64bit transactions on the PCIe bus.
	inline void BCWrite64SSE2(uintptr_t hwaddr, Cosmos::ulong64 value) {
		asm volatile ("movsd (%1), %%xmm0\n\t"
					  "movsd %%xmm0, (%0)\n\t"
					  : /* No output */
					  : "r" (hwaddr), "r" (&value)
					  : /*"ebx"*/
					  );
	}
}

void CpiBroadcastBus::write64(unsigned int hwaddr, Cosmos::ulong64 value)
{
    if ((getFirstBus().getOverRideMode() & CpiRegBus::W64_OverRide) || (hwaddr & 0x4))
        RegisterBus::write64(hwaddr, value); // Drop to individual 32 bit writes if overriden or mis-aligned address
    else
        BCWrite64SSE2(hwaddr + reinterpret_cast<uintptr_t>(_memMap), value);	// 32_to_64_porting
}

//---------------------------------------------------------------------
namespace {
    unsigned _tagAllocator(0);

    class BCstTag : public Core::HwStatus::Tag {
        unsigned _id;
        Phoenix::CpiRegBus &_parent; // First bus of our broadcast group.
        Cosmos::ManagedObjectVector<Core::HwStatus::Tag> _tagTable;
    public:
        BCstTag(unsigned usDly, const Cosmos::BitMask &msk, const Phoenix::CpiBusTable &tbl):
            Tag(usDly), _id(++_tagAllocator), _parent(*tbl.front()) { 
            for(auto rbus : tbl) // Only add items that are part of the rsrcMsk.
                if (rbus->getRsrcId().getMask().hasIntersect(msk)) 
                    _tagTable.push_back(rbus->getTag(usDly));
        }
        ~BCstTag() { }

        bool isValid() const {
            return !_tagTable.empty();
        }

        unsigned int tagId() const { return _id; }

        bool canMerge(Cosmos::MicroSecDelay::DelayItem *itm) {
            BCstTag *rhs(dynamic_cast<BCstTag*>(itm));
            if (!rhs) return false;
            if (getRefCount() > 1) return false; // If referenced by others, we cannot change our content *ThreadSafty*
            if (&rhs->_parent != &_parent) return false; // Different broadcast group, we cannot merge with it.

            if (rhs->_id > _id)
                _id = rhs->_id; // Update ID to later time.

            unsigned origSz(_tagTable.size()); // lock in our tagTable size for merge scan.
            unsigned nxtIdx(0); // Start with tag0 in our table. TagTables will be stuffed in similar order.
            for(auto rhsTag : rhs->_tagTable) // Merge TagTables.
                if (!rhsTag->isDone()) {
                    bool stillNeeded(true);
                    if (nxtIdx >= origSz) nxtIdx = 0; // Restart for merge check.
                    for(unsigned cIdx(nxtIdx); cIdx < origSz; ++cIdx) // Only scan to orig table size.
                        if (_tagTable[cIdx]->canMerge(rhsTag)) {
                            stillNeeded = false;
                            nxtIdx = cIdx+1; // Start next rhs merge check with next elem in our table.
                            break;
                        }
                    if (stillNeeded)
                        _tagTable.push_back(rhsTag);
                }
            return true;
        }

        int resolveDelay(bool okToSuspend) {
            int accumDly(0);
            for(int i(_tagTable.size()); i >= 0; --i) {
                auto tag(_tagTable[i]);
                int remDly(tag->resolveDelay(okToSuspend));
                if (remDly == 0) return 0; // Tag still has unresolved delay.
                if (remDly > 0) accumDly += remDly;
                else if (((i+1) == (int)_tagTable.size()) && // Resolved tag(-1) and Last table item
                         (getRefCount() == 1)) // and we are not reference by others *ThreadSafty*
                    _tagTable.pop_back(); // Remove last item.  Speeds up follow-on resolves in loops.
            }
            return accumDly == 0 ? -1 : accumDly;
        }

        BCstTag(const BCstTag&) = delete; // No copies
        BCstTag &operator=(const BCstTag&) = delete; // No assignment
    };


    class BCstItem : public Core::HwStatus::Item { // Const object from baseClass visbility.
        Cosmos::ManagedObjectVector<Core::HwStatus::Item> _itemTable;
    public:
        BCstItem(const Cosmos::BitMask &msk, const Phoenix::CpiBusTable &tbl, const Core::HwStatus::Item &pItem):
            Item(pItem.getName(), pItem.getType()) { 
            for(auto rbus : tbl) // Only add items that are part of the rsrcMsk.
                if (rbus->getRsrcId().getMask().hasIntersect(msk)) 
                    _itemTable.push_back(rbus->getStatusItem(pItem.getName()));
        }
        ~BCstItem() { }

        bool isValid() const {
            return !_itemTable.empty();
        }

        bool isSet() const {
            for(auto const &item : _itemTable)
                if (!item->isSet()) return false;
            return true; // All items set to get here.
        }

        bool operator==(const Item &rhs) const {
            return &rhs == this;
        }
        BCstItem(const BCstItem&) = delete; // No copies
        BCstItem &operator=(const BCstItem&) = delete; // No assignment
    };
}

Core::HwStatus::TagPtr CpiBroadcastBus::getTag(unsigned int usDly)
{
    Cosmos::Mutex::Lock lock(getFirstBus().getSegMutex()); // _rsrcMap LRU access must be locked.
    int lastId(_rsrcMap.lastId());
    if (lastId >= 0) {
        BCstTag *tag(new BCstTag(usDly, *_rsrcMap.rsrcMemImage()[lastId], _busTable));
        if (tag->isValid()) 
            return tag;

        delete tag;
    }
    return getFirstBus().getTag(usDly); // Nothing active, return frontBus tag.
}

Core::HwStatus::ItemPtr CpiBroadcastBus::getStatusItem(const std::string &name)
{
    Core::HwStatus::ItemPtr iPtr(getFirstBus().getStatusItem(name));
	if (!iPtr.valid())
        COSMOS_THROW(Cosmos::RuntimeError,
                     (getName()+":CpiBroadcastBus:getStatusItem() not found"), ("Item="+name));

    Cosmos::Mutex::Lock lock(getFirstBus().getSegMutex()); // _rsrcMap LRU access must be locked.
    int lastId(_rsrcMap.lastId());
    if (lastId >= 0) {
        BCstItem *item(new BCstItem(*_rsrcMap.rsrcMemImage()[lastId], _busTable, *iPtr.get()));
        if (item->isValid()) 
            return item;

        delete item;
    }
    return iPtr; // Nothing active, return frontBus item.
}

//---------------------------------------------------------------------
//---------------------------------------------------------------------
unsigned int CpiBroadcastBus::read(unsigned int hwaddr)
{
	COSMOS_THROW(Cosmos::RuntimeError,
				 (getName()+":CpiBroadcastBus:read() not supported"), ("Reg="+getFirstBus().determineRegisterName(hwaddr)));
    return 0;
}

Cosmos::ulong64 CpiBroadcastBus::read64(unsigned int hwaddr)
{
	COSMOS_THROW(Cosmos::RuntimeError,
				 (getName()+":CpiBroadcastBus:read64() not supported"), ("Reg="+getFirstBus().determineRegisterName(hwaddr)));
    return 0;
}

void CpiBroadcastBus::dmaWrite(unsigned int hwaddr, const Cosmos::ConstArrayOfInt&)
{
	COSMOS_THROW(Cosmos::RuntimeError,
				 (getName()+":CpiBroadcastBus:dmaWrite() not supported"), ("Reg="+getFirstBus().determineRegisterName(hwaddr)));
}

void CpiBroadcastBus::dmaRead(unsigned int hwaddr, Cosmos::ArrayOfInt&)
{
	COSMOS_THROW(Cosmos::RuntimeError,
				 (getName()+":CpiBroadcastBus:dmaRead() not supported"), ("Reg="+getFirstBus().determineRegisterName(hwaddr)));
}

void CpiBroadcastBus::dmaScatter(const Core::ConstDmaScatterArray&)
{
	COSMOS_THROW(Cosmos::RuntimeError,
				 (getName()+":CpiBroadcastBus:dmaScatter() not supported"), "");
}

void CpiBroadcastBus::dmaAccess(const Core::DmaAccessBuffer&, Cosmos::ArrayOfInt&)
{
	COSMOS_THROW(Cosmos::RuntimeError,
				 (getName()+":CpiBroadcastBus:dmaAccess() not supported"), "");
}

void CpiBroadcastBus::createDataSeqManager(CpiRegBus &regBus0)
{
	COSMOS_THROW(Cosmos::RuntimeError,
				 (getName()+":CpiBroadcastBus:dmaRead() not supported"), "");
}

Core::DataSequencer* CpiBroadcastBus::createDataSequencer()
{
	COSMOS_THROW(Cosmos::RuntimeError,
				 (getName()+":CpiBroadcastBus:createDataSequencer() not supported"), "")
    return 0;
}

Core::HwStatus::ItemPtr CpiBroadcastBus::registerStatusItem(Core::HwRegisterStatus::Pointer) 
{
	COSMOS_THROW(Cosmos::RuntimeError,
				 (getName()+":CpiBroadcastBus:registerStatusItem() not supported"), "");
    return Core::HwStatus::ItemPtr(0);
}

void CpiBroadcastBus::updateRegTable(const XDB::RegisterTable&)
{
	COSMOS_THROW(Cosmos::RuntimeError,
				 (getName()+":CpiBroadcastBus:updateRegTable() not supported"), "");
}

void CpiBroadcastBus::assignRsrcId(const Core::ResourceId&)
{
	COSMOS_THROW(Cosmos::RuntimeError,
				 (getName()+":CpiBroadcastBus:assignRsrcId() not supported"), "");
}

//------------------------------------------------------------------------------
//------------------------------------------------------------------------------
CpiSimBroadcast::CpiSimBroadcast(const Core::InstrumentInfo &par, const Phoenix::CpiBusTable &tbl, unsigned rCap):
    CpiBroadcastBus(par, tbl, 0, rCap)
{
}

CpiSimBroadcast::~CpiSimBroadcast()
{
}

void CpiSimBroadcast::write(unsigned int hwaddr, unsigned int value)
{
    for(auto rbus : _busTable) // Copy data to all 
        rbus->wrappedBus().write(hwaddr, value); // Do not trace. We were already traced if enabled.
}

void CpiSimBroadcast::write64(unsigned int hwaddr, Cosmos::ulong64 value)
{
    for(auto rbus : _busTable)
        rbus->wrappedBus().write64(hwaddr, value); // Do not trace. We were already traced if enabled.
}

//------------------------------------------------------------------------------
//------------------------------------------------------------------------------
CpiBroadcastBus::LRUMap::LRUMap(unsigned cap):
    _capacity(cap), _numRemaps(0), _usageCount(cap,0)
{
    _head._next = &_tail; // Link head to tail, initializing LRU as empty
    _tail._prev = &_head;
}

CpiBroadcastBus::LRUMap::~LRUMap()
{
}

void CpiBroadcastBus::LRUMap::addNode(Node *node)
{
    node->_prev = &_head;
    node->_next = _head._next;
    _head._next->_prev = node; // Add node to head of list (most recently used).
    _head._next        = node;
}

void CpiBroadcastBus::LRUMap::removeNode(Node *node)
{
    Node *pre(node->_prev);
    Node *nxt(node->_next);
    pre->_next = nxt; // Disconnect node from list.
    nxt->_prev = pre;
}

CpiBroadcastBus::LRUMap::Node *CpiBroadcastBus::LRUMap::popTail()
{
    Node *elem(_tail._prev);
    removeNode(elem);
    return elem;
}

std::pair<int, bool> CpiBroadcastBus::LRUMap::find(const Cosmos::BitMask &msk)
{
    std::pair<int, bool> val(-1, false);
    auto mItr(_idMap.emplace(msk, Node()));
    Node &node(mItr.first->second);
    if (mItr.second) { // New entry.
        val.second = true; // BitMask needs loaded into HW.
        if (_idTable.size() < _capacity) { // Empty position still exists.
            node._id = _idTable.size(); // Set Index value.
            _idTable.push_back(&mItr.first->first); // Insert new BitMask Map Element in idTable.
            addNode(&node); // Connect to front of list.
        }
        else { // Replace least recently used element.
            Node *lru(popTail());
            node._id = lru->_id; // Reuse lastID value.
            _idMap.erase(*_idTable[lru->_id]); // Remove the lru element and BitMask.
            _idTable[node._id] = &mItr.first->first; // Point idTable to new BitMask Map Element.
            addNode(&node); // Connect to front of list.
            _numRemaps++;
        }
        _usageCount[node._id] = 1;
    } 
    else { // Existing element, move to front of LRU list (last used).
        _usageCount[node._id] += 1; // Increment usageCount.
        removeNode(&node);
        addNode(&node);
    }

    val.first = node._id;
    return val;
}

void CpiBroadcastBus::LRUMap::print(std::ostream &ost) const
{
    unsigned activeUsage(0);
    unsigned maxUsage(0);
    for(auto v : _usageCount) {
        activeUsage += v;
        if (v > maxUsage) maxUsage = v;
    }
    ost<<"RsrcMem["<<_capacity<<"] used="<<_idTable.size()<<"/"<<_idMap.size()
       <<" active="<<activeUsage<<" max="<<maxUsage<<" #remaps="<<_numRemaps;
}

void CpiBroadcastBus::LRUMap::dumpTbl(std::ostream &ost, const std::string &offs) const
{
    for(unsigned i(0); i < _idTable.size(); ++i) 
        ost<<offs<<"Idx["<<i<<"] usage="<<_usageCount[i]<<" == "<<*_idTable[i]<<std::endl;
}

//------------------------------------------------------------------------------
