/*************************************************************************\    
* (c) Copyright 2010-2010 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
#include "CpiRegMirror.h" // Assure can compile standalone

#include "registers/CPIN_ONLY.h"

using namespace LTXC;
using Phoenix::CpiRegMirror;

//------------------------------------------------------------------------------
namespace {
	class Initer {
	public:
		~Initer() {}
		Initer(const char *p) {
			std::cout<<"GotHere "<<__FILE__<<" "<<p<<std::endl;
		}
	private:
		Initer(const Initer&);
		Initer &operator=(const Initer&);
	};
	//Initer tagA("Preinit");

	//--------------------------------------------------------
	// Specialized ResourceMask (Hydrant) register handling.
	//----------------------------
	// The resourceMask hydrant address (with mask clear command).
	class RMaskPReg : public Core::SimRegMirror::SimReg {
		class PtrData : public SimReg::Data {
            unsigned int _data;
			Cosmos::BitMask &_rsrcs;
			void write(const Core::SimRegMirror::WriteData &d) {
				if (d.raw32() & CPIN_ONLY::SEG1::CPIN::RSRC_MSK_P_CLR) _rsrcs = 0; // Clear resource mask.
			_data &= ~d.mask32();
			_data |=  d.data32(); 
		}
		unsigned int read() { return _data; }
		void set(unsigned int v) { _data = v; }
		unsigned int get() { return _data; }
		public:
			PtrData(Cosmos::BitMask &m): _rsrcs(m), _data(0) {}
			~PtrData() {}
		private: // Disallow copies of any kind.
			PtrData(const PtrData&);
			PtrData &operator=(const PtrData&);
		};
		PtrData _data;
	public:
		RMaskPReg(const XDB::RegisterInfo &r, Cosmos::BitMask &m): SimReg(r), _data(m) { }
		~RMaskPReg() {} 
		void xRefUpdate(const Core::SimRegMirror::SimReg::Table &tbl, Core::SimRegMirror &par) { 
            _data.xRefUpdate(regInfo(),tbl,0,par); }
		SimReg::Data &operator[](unsigned int) { return _data; }
		void fillIndexList(const Cosmos::BitMask&, Cosmos::BitMask &list) const { list = 1; }
		void display(std::ostream &ostr, std::string offs) const {
			ostr<<offs<<"RsrcPtr:"<<regInfo()<<std::endl;
		}
	private: // Disallow copies of any kind.
		RMaskPReg(const RMaskPReg&);
		RMaskPReg &operator=(const RMaskPReg&);
	};
	//----------------------------
	// The resourceMask data port.
	class RMaskDReg : public Core::SimRegMirror::SimReg {
		class MskData : public SimReg::Data {
			SimReg::Data    &_addr;
			Cosmos::BitMask &_rsrcs;
		public:
			MskData(SimReg::Data &p, Cosmos::BitMask &m): _addr(p), _rsrcs(m) {}
			virtual ~MskData() {}
			unsigned int inc(unsigned int inc=1) { 
				unsigned int data(_addr.get());
				unsigned int addr(data & CPIN_ONLY::SEG1::CPIN::RSRC_MSK_P_ADR);
				if (inc) {
					unsigned int bump(addr + inc);
					bump &=  CPIN_ONLY::SEG1::CPIN::RSRC_MSK_P_ADR;
					data &= ~CPIN_ONLY::SEG1::CPIN::RSRC_MSK_P_ADR;
					_addr.set(bump | data);
				}
				return addr; 
			}
			void write(const Core::SimRegMirror::WriteData &d) {
				unsigned int offs(inc()*32);
				Cosmos::ulong64 raw(_rsrcs.extract(offs));
				Cosmos::ulong64 msk(0xffffffff);
				raw &= ~msk; // Mask out lower 32 bits.
				raw |= (msk & d.data32()); // Or in new part.
				_rsrcs.insert(offs,raw);
			}
			void write64(const Core::SimRegMirror::WriteData &d) { 
				_rsrcs.insert((inc(2)*32),d.data64()); }

			unsigned int read() { return _rsrcs.extract(inc()*32); }
			Cosmos::ulong64 read64() { return _rsrcs.extract(inc(2)*32); }

			void set(unsigned int v) {
				unsigned int offs(inc(0)*32);
				Cosmos::ulong64 raw(_rsrcs.extract(offs));
				Cosmos::ulong64 msk(0xffffffff);
				raw &= ~msk; // Mask out lower 32 bits.
				raw |= (msk & v); // Or in new part.
				_rsrcs.insert(offs,raw);
			}
			unsigned int get() { return _rsrcs.extract(inc(0)*32); }

		private: // Disallow copies of any kind.
			MskData(const MskData&);
			MskData &operator=(const MskData&);
		};
		MskData _data;
	public:
		RMaskDReg(const XDB::RegisterInfo &r, SimReg &p, Cosmos::BitMask &m): SimReg(r), _data(p[0],m) { }
		~RMaskDReg() {} 
		void xRefUpdate(const Core::SimRegMirror::SimReg::Table &tbl, Core::SimRegMirror &par) { 
            _data.xRefUpdate(regInfo(),tbl,0,par); }
		SimReg::Data &operator[](unsigned int) { return _data; }
		void fillIndexList(const Cosmos::BitMask&, Cosmos::BitMask &list) const { list = 1; }
		void display(std::ostream &ostr, std::string offs) const {
			ostr<<offs<<"RsrcHyd:"<<regInfo()<<std::endl;
		}
	private:
		RMaskDReg(const RMaskDReg&);
		RMaskDReg &operator=(const RMaskDReg&);
	};
}

//------------------------------------------------------------------------------
//------------------------------------------------------------------------------
CpiRegMirror::SegMirror::SegMirror(const XDB::RegisterTable &rtbl, bool seg0):
    _rsrcHwMask(seg0?0:AllRsrc)
{
    buildSimTable(rtbl, FuncMask);
}

CpiRegMirror::SegMirror::~SegMirror()
{
}

void CpiRegMirror::SegMirror::setupBusInfo(const CpiRegMirror &par)
{
    setRsrcFuncMsk(par._baseMsk, FuncMask);
    if (par._hwMask == GlblOnly) _rsrcHwMask = 0;
    else _rsrcHwMask = par._hwMask; // Full mask including Rsrc codes.
}

void CpiRegMirror::SegMirror::defineRsrcRegs(const XDB::RegisterTable &rtbl, XDB::RegisterTable::FuncSet &funcs)
{
    if (!_rsrcHwMask ||
        !rtbl.findReg(CPIN_ONLY::SEG1::CPIN::RSRC_MSK_P) ||
        !rtbl.findReg(CPIN_ONLY::SEG1::CPIN::RSRC_MSK_P)) return;

	funcs.insert(CPIN_ONLY::SEG1::CPIN::RSRC_MSK);
    funcs.insert(CPIN_ONLY::SEG1::CPIN::RSRC_MSK_P);
}

void CpiRegMirror::SegMirror::insertRsrcRegs(const XDB::RegisterTable &rtbl)
{
    const XDB::RegisterInfo &rpReg(rtbl.getReg(CPIN_ONLY::SEG1::CPIN::RSRC_MSK_P));
    const XDB::RegisterInfo &rmReg(rtbl.getReg(CPIN_ONLY::SEG1::CPIN::RSRC_MSK));
    SimReg *rpSim(new RMaskPReg(rpReg, _simRsrcMsk));

    unsigned int index = calcRegIndex(rpReg.getFunc());
    delete _simTable[index];
    _simTable[index] = rpSim;

	index = calcRegIndex(rmReg.getFunc());
	delete _simTable[index];
    _simTable[index] = new RMaskDReg(rmReg, *rpSim, _simRsrcMsk);
}

void CpiRegMirror::SegMirror::determineIList(unsigned int hwaddr, const Core::SimRegMirror::SimReg *simReg, Cosmos::BitMask &iList)
{
    iList = 0; 
    unsigned int rNum(hwaddr & _rsrcHwMask);
    if (rNum <= (_rsrcHwMask - GlblOnly))
        iList += _simReg->calcIndex(rNum >> RsrcShft); 
    else if (rNum != (NoopRsrc & _rsrcHwMask)) {
        const Cosmos::BitMask &currMsk((rNum == (RmskRsrc & _rsrcHwMask)) ? _simRsrcMsk :
                                       (rNum == (AllRsrc  & _rsrcHwMask)) ? _nrmBaseMsk : 
                                       Cosmos::BitMask::emptyMask());
        _simReg->fillIndexList(currMsk, iList);
	}
}

//------------------------------------------------------------------------------
//------------------------------------------------------------------------------
CpiRegMirror::CpiRegMirror(const Core::InstrumentInfo &iInfo, int id, 
						   Phoenix::InstrumentPciFabric &pci, 
						   const XDB::RegisterTable &regs):
	CpiRegBus(iInfo, id, pci, regs), _segMirror(regs, id==0)
{
}

CpiRegMirror::~CpiRegMirror()
{
}

//------------------------------------------------------------------------------
void CpiRegMirror::updateRegTable(const XDB::RegisterTable &tbl)
{
	if (&tbl != &getRegisterTable()) {
		CpiRegBus::updateRegTable(tbl);
		_segMirror.buildSimTable(tbl, FuncMask);
	}
}

void CpiRegMirror::setupBusInfo(const Cosmos::BitMask &bmask)
{
	CpiRegBus::setupBusInfo(bmask);
	_segMirror.setupBusInfo(*this);
}

void CpiRegMirror::displaySimTable(std::ostream &ostr)
{
	// Table is built, update any xrefs.
	ostr<<"  "<<getName()<<" SimTable:"<<std::endl;
	_segMirror.displayTable(ostr);
}

//------------------------------------------------------------------------------
void CpiRegMirror::write(unsigned int hwaddr, unsigned int value)
{
	Cosmos::Mutex::Lock lock(_segMutex);
    _segMirror.write(hwaddr, value);
}

void CpiRegMirror::write64(unsigned int hwaddr, Cosmos::ulong64 value)
{
	Cosmos::Mutex::Lock lock(_segMutex);
    _segMirror.write64(hwaddr, value);
}

unsigned int CpiRegMirror::read(unsigned int hwaddr)
{
	Cosmos::Mutex::Lock lock(_segMutex);
    return _segMirror.read(hwaddr);
}

Cosmos::ulong64 CpiRegMirror::read64(unsigned int hwaddr)
{
	Cosmos::Mutex::Lock lock(_segMutex);
    return _segMirror.read64(hwaddr);
}

void CpiRegMirror::dmaWrite(unsigned int hwaddr, const Cosmos::ConstArrayOfInt &arr)
{
	Cosmos::Mutex::Lock lock(_segMutex);
    return _segMirror.dmaWrite(hwaddr,arr);
}

void CpiRegMirror::dmaRead(unsigned int hwaddr, Cosmos::ArrayOfInt &arr)
{
	Cosmos::Mutex::Lock lock(_segMutex);
    return _segMirror.dmaRead(hwaddr,arr);
}

void CpiRegMirror::dmaScatter(const Core::ConstDmaScatterArray &arr)
{
	RegisterBus::dmaScatter(arr); // Use default interface to break up buffer.
}

void CpiRegMirror::dmaAccess(const Core::DmaAccessBuffer &buf, Cosmos::ArrayOfInt &rarr) 
{
	RegisterBus::dmaAccess(buf, rarr);  // Use default interface to break up buffer.
}

//------------------------------------------------------------------------------
//------------------------------------------------------------------------------
namespace {
	class SimTag : public Core::HwStatus::Tag {
		CpiRegMirror &_parent;
		unsigned int _id;
		unsigned int _tcount; // Number of times to check
		~SimTag() {} // Only deletable by baseclass destroy method.
	public:
		SimTag(CpiRegMirror &p, unsigned int i, unsigned int d): Tag(d), _parent(p), _id(i), _tcount(d/50) {
			if (_tcount < 1) _tcount = 1; // Assure 1 check.
			if (_tcount > 5) _tcount = 5; // Limit to 5 checks.
		}
		unsigned int tagId() const { return _id; }
		// Overload methods which touch HW.
		bool canMerge(Cosmos::MicroSecDelay::DelayItem *itm) { 
			if (getRefCount() > 1) return false; // If referenced by others, we cannot change our content.
			SimTag *rhs(dynamic_cast<SimTag*>(itm));
			if (!rhs) return false;
			if (&rhs->_parent != &_parent) return false; // Different bus, we cannot merge with it.

			// By definition our delays can merge.
			if (rhs->_id > _id)
				_id = rhs->_id; // Update ID to later time.

			for(unsigned int i(0); i < rhs->_evTbl.size(); ++i)
				if (!rhs->_evTbl[i].hasOccured(false))
					append(rhs->_evTbl[i], rhs->maxTimeOut());

			if (_tcount < 2) _tcount = 2; // Assure we do a new check sequence.
			return true;
		}
		int resolveDelay(bool) {
			if (_tcount == 0) return -1;
			if (firstActiveEvent()) return 0; // Active events remaining delay unknown.
			--_tcount;
			return 0;
		} 
	private: // Disallow copies of any kind.
		SimTag(const SimTag&);
		SimTag &operator=(const SimTag&);
	};
}

void CpiRegMirror::resyncMirroredTagId(bool)
{
	Cosmos::Mutex::Lock lock(_segMutex);
	_recievedTag = ++_allocatedTag;
}

unsigned int CpiRegMirror::getMirroredTagId()
{
	return _recievedTag;
}

Core::HwStatus::TagPtr CpiRegMirror::getTag(unsigned int usDly)
{
	// Must allocate and write the tag within the mutexLock.
	Cosmos::Mutex::Lock lock(_segMutex);
	unsigned int myTag(++_allocatedTag);
	unsigned int tagVal;
	tagVal  = usDly << 1;	 // Rem LSB of segment timer is 500ns.
	if      (tagVal >= 0x00ffffff) tagVal = 0x00ffffff;
	else if (tagVal ==          0) tagVal = 1;
	tagVal |= ((myTag & 0xff) << 24); // Lower 8bits is reflected tag part.

	// Write simulated tag register so log reflects update.
    _segMirror.write(CPIN_ONLY::SEG0::CPIN::TAGDELAY, tagVal);

	_recievedTag = myTag; // Written to hw, return Tag object.
	lock.unlock();
	return new SimTag(*this, myTag, usDly);
}

//------------------------------------------------------------------------------
//------------------------------------------------------------------------------
namespace {
	class SimItem : public Core::HwRegisterStatus {
		mutable bool _toggle;
		~SimItem() {} // Only destructable by baseclass destroy method.
	public:
		SimItem(Core::HwRegisterStatus &p): 
            HwRegisterStatus(p.getRegisterBus(), p.getFunc(), p.getMask(), p.getXor(),
                             p.getNZero(), p.getName(), p.getType()), _toggle(true) {}

		bool isSet() const {
			_toggle = !_toggle;
			return _toggle;
		}
	private: // Disallow copies of any kind
		SimItem(const SimItem&);
		SimItem &operator=(const SimItem&);
	};
}

Core::HwStatus::ItemPtr CpiRegMirror::getStatusItem(const std::string &iname)
{
	PollerItemMap::iterator itr(_pollerTable.find(iname));
	if (itr != _pollerTable.end() && (itr->second.valid()))
		return new SimItem(*itr->second.get());

	COSMOS_THROW(Cosmos::RuntimeError, 
				 (getName()+"CpiRegMirror:getStatusItem Item not available"), 
				 ("Item= "+iname));
}

//------------------------------------------------------------------------------

