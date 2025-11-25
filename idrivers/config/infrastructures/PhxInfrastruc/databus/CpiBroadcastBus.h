#pragma once
/*************************************************************************\
* (c) Copyright 2019      Cohu Inc,         unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.      All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Cohu.          All Rights Reserved.                                *
\*************************************************************************/
/*! @file
 *
 *  CPI Broadcast registerbus. Setup by configurator/BaseConfigurator.cpp
 *
 *  Determine broadcastable instruments using instrument type iterator.
 *  Broadcast is handled at 2 levels. 
 *   A. Within instrument across segments.  Indicated by Bar5 space on instrument.
 *   B. Across system, on common instrument types (as defined by InstrTypeGroups).
 *      The THCTL defines a common PCIe Bar5 space that can be setup for PCIe-Multicast
 *
 *  If dualIMA find top Multi-cast capable bus. If this maps both IMA's, setup common broadcast.
 *   Otherwise setup broadcast per IMA.
 *  If THCTL does not have broadcast seg5 space defined, disable system-level broadcast for this IMA.
 *
 *  CpiBroadcastBus uses SegIP rsrcMem capabilty.  This is in the SegIP block within the down stream FPGA.
 *    Architecturally this is between 512 and 128 locations.
 *    The CpiRegisterBus object has an interface to return the supported value.
 *    If the Hw readback value is 0 (less than 128) Broadcast is not supported.
 *    
 *    The CpiBroadcastBus maintains an LRU map of the ResourceMem content.
 *     When new rsrcMem locations are needed, the Least-Recently-Used (LRU) location is loaded with the new value.
 *     From a register address standpoint the RsrcMsk address selection is used.
*/
#include "CpiRegisterBus.h"
#include "testerbus/xdb/RegTypes.h"

namespace LTXC
{
	namespace Phoenix {

        typedef std::vector<CpiRegBus*> CpiBusTable;
		class CpiBroadcastBus : public Core::RegisterBus {
            class LRUMap {
                struct Node { // Link list object to manage LRU.
                    int   _id;
                    Node *_prev;
                    Node *_next;
                Node(): _id(-1), _prev(0), _next(0) {}
                };
                Node _head; // Points to most recently used Item.
                Node _tail; // Least recently used Item.
                unsigned _capacity;
                unsigned _numRemaps;
                // Tables grow to _capacity size. The idMap will grow+1 on new "finds".  LRU entries are deleted when at capacity.
                std::vector<const Cosmos::BitMask*> _idTable; // Id lookup to BitMask. RsrcMem image.
                std::map<Cosmos::BitMask, Node> _idMap;
                std::vector<unsigned> _usageCount; // Usage count table, for debug display-dump detail.

                void addNode(Node*);    // Add to head of list (most recently used).
                void removeNode(Node*); // Remove node from list.
                Node *popTail();        // Node in Tail is LeastRecentlyUsed item.
                
            public:
                LRUMap(unsigned cap);
                ~LRUMap();

                std::pair<int, bool> find(const Cosmos::BitMask&); // Bool flag is true if bitMask needs loaded.
                void print(std::ostream&) const;
                void dumpTbl(std::ostream&, const std::string&) const;

                const std::vector<const Cosmos::BitMask*> &rsrcMemImage() const { return _idTable; }
                unsigned size()     const { return _idTable.size(); }
                unsigned capacity() const { return _capacity; }
                int lastId()        const { return _head._next->_id; }
            };

        protected:
			const Core::InstrumentInfo &_parInfo; // Parent instrument we are registered to.
			const Core::ResourceId &_rsrcId; // Our built up RsrcId object.
			const void             *_memMap; // The assigned memMap pointer.
			const CpiBusTable _busTable;
			LRUMap            _rsrcMap; // resource memory LRU map.

		public:
			CpiBroadcastBus(const Core::InstrumentInfo&, const CpiBusTable&, void *memAdd, unsigned rMemSize=512);
			virtual ~CpiBroadcastBus();

            //---------------------------------------------------------------------
            const Core::InstrumentInfo &getParentInfo() const;
			std::string getName(bool fullPath=true) const;
			const Core::ResourceId &getRsrcId() const;
            void display(std::ostream&, bool detail=false, const std::string &offs="") const;

            //---------------------------------------------------------------------
            // Utilizes table from first _busTable.front();
            Phoenix::CpiRegBus &getFirstBus() const;
			std::string determineRegisterName(unsigned int hwaddr); 
			const XDB::RegisterTable &getRegisterTable();
			bool statusItemExists(const std::string&) const;
			void getStatusItems(Cosmos::ArrayOfString&) const;

            //---------------------------------------------------------------------
			unsigned int mapToHw(unsigned int, Core::RegisterBus::RegException&, Core::Register&, bool);

			virtual void setResource(const Core::Resource&, Core::Register&);
			virtual void write  (unsigned int hwaddr, unsigned int value);
			virtual void write64(unsigned int hwaddr, Cosmos::ulong64 value);

			virtual Core::HwStatus::TagPtr  getTag(unsigned int usDly);
			virtual Core::HwStatus::ItemPtr getStatusItem(const std::string&);

            //---------------------------------------------------------------------
            // Reads/DMA/DataSequencer are illegal with Broadcast bus and will issue exception
			virtual unsigned int read(unsigned int hwaddr);
			virtual Cosmos::ulong64 read64(unsigned int hwaddr);

			virtual void dmaWrite  (unsigned int hwaddr, const Cosmos::ConstArrayOfInt&);
			virtual void dmaRead   (unsigned int hwaddr,            Cosmos::ArrayOfInt&);
			virtual void dmaScatter(const Core::ConstDmaScatterArray&);
			virtual void dmaAccess (const Core::DmaAccessBuffer&, Cosmos::ArrayOfInt&);

			virtual void createDataSeqManager(CpiRegBus &regBus0);
			virtual Core::DataSequencer* createDataSequencer(); 

			virtual Core::HwStatus::ItemPtr registerStatusItem(Core::HwRegisterStatus::Pointer);

			virtual void updateRegTable(const XDB::RegisterTable&);
			virtual void assignRsrcId(const Core::ResourceId&);

            //---------------------------------------------------------------------
			CpiBroadcastBus(const CpiBroadcastBus&) = delete; // No copies
			CpiBroadcastBus &operator=(const CpiBroadcastBus&) = delete; // No assignment
		};

		class CpiSimBroadcast : public CpiBroadcastBus {
		public:
			CpiSimBroadcast(const Core::InstrumentInfo&, const CpiBusTable&, unsigned rCap);
			virtual ~CpiSimBroadcast();

			virtual void write  (unsigned int hwaddr, unsigned int value);
			virtual void write64(unsigned int hwaddr, Cosmos::ulong64 value);

			CpiSimBroadcast(const CpiSimBroadcast&) = delete; // No copies
			CpiSimBroadcast &operator=(const CpiSimBroadcast&) = delete; // No assignment
        };
	}
}
