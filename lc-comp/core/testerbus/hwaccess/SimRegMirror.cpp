/*************************************************************************\    
* (c) Copyright 2010-2014 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
#include "SimRegMirror.h" // Assure can compile standalone

using namespace LTXC;
using Core::SimRegMirror;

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

	//------------------------------------------
	//------------------------------------------
	class NoopReg : public SimRegMirror::SimReg {
		class NDat : public SimRegMirror::SimReg::Data {
		public:
			NDat() {}
			virtual ~NDat() {}
			void write(const SimRegMirror::WriteData&) { }
			unsigned int read() { return 0; }
			void set(unsigned int v) { }
			unsigned int get() { return 0; }
		private: // Disallow copies of any kind.
			NDat(const NDat&);
			NDat &operator=(const NDat&);
		};
		NDat _data;
	public:
		NoopReg(const XDB::RegisterInfo &reg): SimReg(reg) {}
		~NoopReg() {}
		Data &operator[](unsigned int) { return _data; }
		void fillIndexList(const Cosmos::BitMask&, Cosmos::BitMask &list) const { list = 0; }
		void display(std::ostream &ostr, std::string offs) const {
			ostr<<offs<<"<nullReg>";
		}

	private: // Disallow copies of any kind.
		NoopReg(const NoopReg&);
		NoopReg &operator=(const NoopReg&);
	};
	NoopReg _noopReg(XDB::RegisterInfo::nullReg());

	//------------------------------------------
	//------------------------------------------
	class BasicData : public SimRegMirror::SimReg::Data {
		unsigned int _data;
	public:
		BasicData(): _data(0) {}
		virtual ~BasicData() {}
		void write(const SimRegMirror::WriteData &d) { 
			_data &= ~d.mask32();
			_data |=  d.data32(); 
		}
		unsigned int read() { return _data; }
		void set(unsigned int v) { _data = v; }
		unsigned int get() { return _data; }
	private: // Disallow copies of any kind.
		BasicData(const BasicData&);
		BasicData &operator=(const BasicData&);
	};
	//--------------------------------------------------------
	//--------------------------------------------------------
	// Simulator Memory manager:
	//--------------------------
	/*
	class SimDataMem { 
		unsigned int _dmy;
		unsigned int _reqSize;
		unsigned int _limSize;
		std::vector<int*> _pageTbl;		
	public:
		SimDataMem(unsigned int s): _dmy(0), _reqSize(s), _limSize(0) {}
		~SimDataMem() {}
		unsigned int &operator[](unsigned int idx) {
			if (idx >= _limSize) return _dmy;

	};
	*/
	//--------------------------------------------------------
	class MemHydrant : public SimRegMirror::SimReg::Data {
	protected:
		Cosmos::ArrayOfInt _data;// SimDataMem _data;
		Data        *_addr; 
		unsigned int _aMask;
		unsigned int _iSize;
		unsigned int inc(unsigned int inc=1) { 
			unsigned int data(_addr->get());
			unsigned int addr(data & _aMask);
			if (inc) {
				unsigned int bump(addr + (inc * _iSize));
				bump &=  _aMask;
				data &= ~_aMask;
				_addr->set(bump | data);
			}
			return (addr/ _iSize) % _data.size(); 
		}
		void upd(unsigned int val) { 
			val *= _iSize;
			unsigned int data(_addr->get());
			data &= ~_aMask;
			val  &=  _aMask;
			_addr->set(val | data);
		}

		void set(unsigned int v) { _data[inc(0)] = v; }
		unsigned int get() { return _data[inc(0)]; }

		void write(const SimRegMirror::WriteData &d) { 
			unsigned int addr(inc());
			_data[addr] &= ~d.mask32();
			_data[addr] |=  d.data32(); 
		}
		unsigned int read() { return _data[inc()]; }
		void writeArr(const SimRegMirror::WriteData &d) { 
			// Must be direct write to get here with array.
			const Cosmos::ConstArrayOfInt &arr(d.arr());
			unsigned int addr(inc(0));
			for(int idx(0); idx < arr.size(); addr=0) {
				int num(arr.size() - idx);
				int space(_data.size() - addr);
				if (num > space) num = space;
				for( ; num > 0; --num, ++addr, ++idx) 
					_data[addr] = (arr[idx] & d.mask32());
				upd(addr);
			}
		}
		void read (Cosmos::ArrayOfInt &arr) {
			unsigned int addr(inc(0));
			addr %= _data.size();
			for(int idx(0); idx < arr.size(); addr=0) {
				int num(arr.size() - idx);
				int space(_data.size() - addr);
				if (num > space) num = space;
				for( ; num > 0; --num, ++addr, ++idx) 
					arr[idx] = _data[addr];
				upd(addr);
			}
		}

	public:
		MemHydrant(): _addr(0), _aMask(0), _iSize(1) { }
		virtual ~MemHydrant() {}

		// Update _addr info.
		void xRefUpdate(const XDB::RegisterInfo &r, const SimRegMirror::SimReg::Table &simTbl, int rsrc, SimRegMirror &par) {
			_addr = 0;
			unsigned int fid(par.calcRegIndex(r.memHydrant()->hydPtrReg()));
			SimRegMirror::SimReg *aReg((fid < simTbl.size())?simTbl[fid]:0);
			if (aReg) _addr = &(*aReg)[aReg->calcIndex(rsrc)];
			if (!_addr) {
				std::cout<<"Error configuring MemHyd: "<<r<<std::endl;
				_addr = &_noopReg[0];
			}
			_data.resize(r.memHydrant()->getDepth());
			_aMask  = r.memHydrant()->addrField();
			_iSize  = _aMask; // Determine lsb Inc size.
			_iSize ^= (_aMask << 1);
			_iSize &= _aMask;
		}

	private: // Disallow copies of any kind.
		MemHydrant(const MemHydrant&);
		MemHydrant &operator=(const MemHydrant&);
	};

	//--------------------------------------------------------
	//--------------------------------------------------------
	// SimReg classes. Null / Global / Resourced / RsrcMem
	//--------------------------------------------------------
	//--------------------------------------------------------
	// Global register (one per segment).
	template<typename DaT> class GlobalReg : public SimRegMirror::SimReg {
		DaT _data;
	public:
		GlobalReg(const XDB::RegisterInfo &r): SimReg(r) { }
		~GlobalReg() {} 
		void xRefUpdate(const SimReg::Table &tbl, SimRegMirror &par) { _data.xRefUpdate(regInfo(),tbl,0,par); }
		SimReg::Data &operator[](unsigned int) { return _data; }
		void fillIndexList(const Cosmos::BitMask&, Cosmos::BitMask &list) const { list = 1; }
		void display(std::ostream &ostr, std::string offs) const {
			ostr<<offs<<"Global:"<<regInfo()<<std::endl;
		}

	private: // Disallow copies of any kind.
		GlobalReg(const GlobalReg&);
		GlobalReg &operator=(const GlobalReg&);
	};

	//--------------------------------------------------------
	// Resourced register (N-data elements per segment).
	template<typename DaT> class ResourcedReg : public SimRegMirror::SimReg {
		unsigned int _size;
		DaT *_datArr;
		int _lstRsrc;
		int _secRsrc;
		const Cosmos::BitMask *_contig;
		typedef std::map<int,int> IdxMap;
		IdxMap _idxMap;
	public:
		ResourcedReg(const XDB::RegisterInfo &r):
			SimReg(r), _size(r.getRsrcs().numBits()), _datArr(0), 
			_lstRsrc(0), _secRsrc(0), _contig(0) {
			if (_size > 2) {
				// See if Rsrc list is contiguous and can be used as the index.
				const Cosmos::BitMask &rsrcs(r.getRsrcs());
				if ((rsrcs.last()+1) == (int)_size) _contig = &rsrcs;
				else {
					Cosmos::BitMask tmp=rsrcs;
					tmp.shift(1);
					tmp += rsrcs.first(); // If tmp fully contains the list, list is contiguous.
					if (tmp.fullyContains(rsrcs)) _contig = &rsrcs;
				}

				if (!_contig) { // Build the indexTable.
					int i(0);
					for(Cosmos::BitMask::iterator bItr(rsrcs.begin()); !bItr.atEnd(); ++bItr, ++i)
						_idxMap[*bItr] = i;
					_secRsrc = (++_idxMap.begin())->first;
					_lstRsrc = _idxMap.rbegin()->first;
				}
				else {
					_secRsrc = *(_contig->begin()+1);
					_lstRsrc = _contig->last();
				}
			} // Size 1, both lst and sec index rsrc 0.
			else if (_size <= 1) _size = 1;
			else // Size 2, both lst and sec index rsrc are the same.
				_secRsrc = _lstRsrc = r.getRsrcs().last();

			_datArr = new DaT[_size];
		}
		~ResourcedReg() { 
			delete[] _datArr;
		}
		void xRefUpdate(const SimReg::Table &tbl, SimRegMirror &par) { 
			for(unsigned int i(0); i<_size; ++i) {
				_datArr[i].xRefUpdate(regInfo(),tbl,calcRsrc(i),par);
			}
		}
		SimReg::Data &operator[](unsigned int i) { 
			if (i < _size) return _datArr[i]; 
			return _noopReg[0];
		}
		unsigned int calcIndex(unsigned int i) const { 
			if (i >= (unsigned int)_lstRsrc) return _size-1;
			if (i  < (unsigned int)_secRsrc) return 0;
			// Second / last check assure everything else is inbetween.
			if  (_contig) return i-_contig->first();
			// Upper bound returns Next index, so index is prior one.
			return _idxMap.upper_bound(i)->second -1;
		}
		unsigned int calcRsrc(unsigned int i) const { 
			if (i == 0)     return 0; // 0 is always the first Rsrc.
			if (i >= _size) return _lstRsrc;
			if (i == 1)     return _secRsrc; 
			// Second / last check assure everything else is inbetween.
			if  (_contig) return i+_contig->first();
			IdxMap::const_iterator itr(_idxMap.begin());
			++itr; ++itr; // Start on the third element, first/second/last already handled.
			for(const IdxMap::const_iterator eItr(_idxMap.end()); itr != eItr; ++itr)
				if (itr->second == (int) i) return itr->first;
			return 0; // Error if we get here
		}
		void fillIndexList(const Cosmos::BitMask &rsrcs, Cosmos::BitMask &list) const { 
			if (rsrcs.empty()) list = 0;	// Return empty list.
			else if (_idxMap.empty()) { 
				if (_contig) {	// No index table, either contiguous or LE 2 indexs.
					list = (*_contig);
					list &= rsrcs;
					list.shift(-_contig->first());
				}
				else list = 0;	// Clear list.
				// Set the first/second index if applicable.
				if (rsrcs.last()  >= _lstRsrc) list += _size-1;
				if (rsrcs.first()  < _secRsrc) list += 0;
			}
			else {		  // byX mode, map rsrcs to index using table.
				list =0; // Start with an empty list.
				// Pre-set the first / last index. This assures all values are inbetween.
				if (rsrcs.last()  >= _lstRsrc) list += _size-1;
				if (rsrcs.first()  < _secRsrc) list += 0;
				// Start on resource of the second index.
				Cosmos::BitMask::iterator rItr(rsrcs, _secRsrc);
				if (*rItr < 0) ++rItr; // Handle initial startup range (_secRsrc below first used Rsrc).
				for(IdxMap::const_iterator iItr(_idxMap.upper_bound(*rItr)), eItr(_idxMap.end());
					!rItr.atEnd() && (iItr != eItr); iItr = _idxMap.upper_bound(*rItr)) {
					list += iItr->second -1;
					rItr  = iItr->first; // Move the rsrcIter to the next index rsrc.
				}
			}
		}
		void display(std::ostream &ostr, std::string offs) const {
			if              (_contig) ostr<<offs<<"ContigRsrc:"<<regInfo()<<", Size="<<_size;
			else if (_idxMap.empty()) ostr<<offs<<"DoubleRsrc:"<<regInfo()<<", Spilt="<<_lstRsrc;
			else {
				ostr<<offs<<"MappedRsrc:"<<regInfo()<<", Size="<<_size<<std::endl;
				ostr<<offs<<"  Tbl=";
				for(IdxMap::const_iterator itr(_idxMap.begin()); itr!=_idxMap.end(); ++itr)
					ostr<<" ("<<itr->first<<"/"<<itr->second<<")";
			}
			ostr<<std::endl;
		}

	private: // Disallow copies of any kind.
		ResourcedReg(const ResourcedReg&);
		ResourcedReg &operator=(const ResourcedReg&);
	};

	//----------------------------------------------------------
	//----------------------------------------------------------
	// Data handlers determine Data Write-enable / Masked info.
	//----------------------------------------------------------
	// WriteData handler to handle field writeEnables.
	class ProcessW32 : public SimRegMirror::WriteData {
		unsigned int _mask;
		unsigned int _data;		
		unsigned int _raw;
		
	public:
		ProcessW32(const XDB::RegisterInfo &r, unsigned int d): 
			WriteData(r), _raw(d) { _data = r.calcReadExpect(d, _mask); }
		~ProcessW32() {}
		bool directWrite() const { return true; } // W32 is always direct write
		unsigned int mask32() const { return _mask; }
		unsigned int data32() const { return _data; }
		unsigned int  raw32() const { return _raw; }
	private:
		ProcessW32(const ProcessW32&);
		ProcessW32 &operator=(const ProcessW32&);
	};

	//------------------
	class ProcessW64 : public SimRegMirror::WriteData {
		Cosmos::ulong64 _raw;
		union {
			Cosmos::ulong64 whole;
			unsigned int dword[2];
		} _mask, _data;
	public:
		ProcessW64(const XDB::RegisterInfo &r, Cosmos::ulong64 d): 
			WriteData(r), _raw(d) {
			union {
				Cosmos::ulong64 whole;
				unsigned int dword[2];
			} wdata;
			wdata.whole = d;
			_data.dword[0] = r.calcReadExpect(wdata.dword[0], _mask.dword[0]);
			_data.dword[1] = r.calcReadExpect(wdata.dword[1], _mask.dword[1]);
		}
		~ProcessW64() {}
		bool directWrite() const { return true; }
		Cosmos::ulong64 mask64() const { return _mask.whole; }
		Cosmos::ulong64 data64() const { return _data.whole; }
		Cosmos::ulong64  raw64() const { return _raw; }
	private:
		ProcessW64(const ProcessW64&);
		ProcessW64 &operator=(const ProcessW64&);
	};

	class ProcessArr : public SimRegMirror::WriteData {
		const Cosmos::ConstArrayOfInt &_arr;
		unsigned int _mask;
	public:
		ProcessArr(const XDB::RegisterInfo &r, const Cosmos::ConstArrayOfInt &a):
			WriteData(r), _arr(a),
			_mask(r.bitControl().allControl()==0 ? r.controlableBits() : 0) {
		}
		~ProcessArr() {}
		bool directWrite() const { return _mask != 0; }
		const Cosmos::ConstArrayOfInt &arr() const { return _arr; }
		unsigned int mask32() const { return _mask; }
	private:
		ProcessArr(const ProcessArr&);
		ProcessArr &operator=(const ProcessArr&);
	};
	const Cosmos::ConstArrayOfInt _nullArr;
}

//------------------------------------------------------------------------------
const Cosmos::ConstArrayOfInt &SimRegMirror::WriteData::arr() const 
{
	return _nullArr;
}

//------------------------------------------------------------------------------
//------------------------------------------------------------------------------
SimRegMirror::SimReg::Data::Data() 
{
}

SimRegMirror::SimReg::Data::~Data() 
{
}

void SimRegMirror::SimReg::Data::write64(const SimRegMirror::WriteData &data)
{ 
	union {
		Cosmos::ulong64 whole;
		unsigned int dword[2];
	} splitter;
	splitter.whole = data.data64();
	ProcessW32 w0(data.info(), splitter.dword[0]);
	write(w0);
	ProcessW32 w1(data.info(), splitter.dword[1]);
	write(w1);
}

Cosmos::ulong64 SimRegMirror::SimReg::Data::read64()
{ 
	union {
		Cosmos::ulong64 whole;
		unsigned int dword[2];
	} splitter;
	splitter.dword[0] = read();
	splitter.dword[1] = read();
	return splitter.whole;
}

void SimRegMirror::SimReg::Data::writeArr(const SimRegMirror::WriteData &data)
{
	const Cosmos::ConstArrayOfInt &arr(data.arr());
	for(int i = 0; (i < arr.size()); ++i) {
		ProcessW32 aw(data.info(), arr[i]);
		write(aw);
	}
}

void SimRegMirror::SimReg::Data::readArr(Cosmos::ArrayOfInt &arr)
{
	for(int i = 0; (i < arr.size()); ++i)
		arr[i] = read();
}

//--------------------------------------------
//--------------------------------------------
SimRegMirror::SimReg::SimReg(const XDB::RegisterInfo &r):
	_regInfo(r)
{
}

SimRegMirror::SimReg::~SimReg()
{
}

//------------------------------------------------------------------------------
//------------------------------------------------------------------------------
namespace {
	//----------------------------------------
	//----------------------------------------
	// Create our Resource Handler methods.
	//--------------
	// Null method
	class NullHandler : public SimRegMirror::SimHandler {
	public:
		NullHandler() {}
		~NullHandler() {}
		void write  (const SimRegMirror&, const SimRegMirror::WriteData&) const {}
		void write64(const SimRegMirror&, const SimRegMirror::WriteData&) const {}
		void writeArr(const SimRegMirror&, const SimRegMirror::WriteData&) const {}
		unsigned int      read(const SimRegMirror&) const { return 0; }
		Cosmos::ulong64 read64(const SimRegMirror&) const { return 0; }
		void readArr(const SimRegMirror&, Cosmos::ArrayOfInt&) const {}
	private: // Disallow copies of any kind.
		NullHandler(const NullHandler&);
		NullHandler &operator=(const NullHandler&);
	};
	const NullHandler _nullHandler;

	//--------------
	// Single Resource method
	class SingleHandler : public SimRegMirror::SimHandler {
	public:
		SingleHandler() {}
		~SingleHandler() {}
		void write  (const SimRegMirror &p, const SimRegMirror::WriteData &d) const {
			getData(p).write(d);   }
		void write64(const SimRegMirror &p, const SimRegMirror::WriteData &d) const { 
			if (!d.directWrite()) SimHandler::write64(p, d);				
			else	   // Direct write data, use 64bit access on data.
				getData(p).write64(d); 
		}
		void writeArr(const SimRegMirror &p, const SimRegMirror::WriteData &d) const { 
			if (!d.directWrite()) SimHandler::writeArr(p, d); 
			else	   // Direct write data, use 64bit access on data.
				getData(p).writeArr(d);
		}
		unsigned int      read(const SimRegMirror &p) const { return getData(p).read(); }
		Cosmos::ulong64 read64(const SimRegMirror &p) const { return getData(p).read64(); }
		void readArr(const SimRegMirror &p, Cosmos::ArrayOfInt &arr) const { getData(p).readArr(arr); }
	private: // Disallow copies of any kind.
		SingleHandler(const SingleHandler&);
		SingleHandler &operator=(const SingleHandler&);
	};
	const SingleHandler _singleHandler;

	//--------------
	// Group Resource method
	class GroupHandler : public SimRegMirror::SimHandler {
	public:
		GroupHandler() {}
		~GroupHandler() {}
		void write(const SimRegMirror &p, const SimRegMirror::WriteData &d) const { 
			for(Cosmos::BitMask::iterator bItr(itmList(p).begin()); !bItr.atEnd(); ++bItr)
				getData(p,*bItr).write(d); 
		}
		void write64(const SimRegMirror &p, const SimRegMirror::WriteData &d) const { 
			if (!d.directWrite()) SimHandler::write64(p, d);				
			else	   // Direct write data, use 64bit access on data.
				for(Cosmos::BitMask::iterator bItr(itmList(p).begin()); !bItr.atEnd(); ++bItr)
					getData(p,*bItr).write64(d); 
		}
		void writeArr(const SimRegMirror &p, const SimRegMirror::WriteData &d) const { 
			if (!d.directWrite()) SimHandler::writeArr(p, d);				
			else				// Direct write data, use array access on data.
				for(Cosmos::BitMask::iterator bItr(itmList(p).begin()); !bItr.atEnd(); ++bItr)
					getData(p,*bItr).writeArr(d); 
		}
		unsigned int read(const SimRegMirror &p) const {
			unsigned int val(0);
			for(Cosmos::BitMask::iterator bItr(itmList(p).begin()); !bItr.atEnd(); ++bItr)
				val |= getData(p,*bItr).read();
			return val;			// Return wired-or read of element.
		}
		Cosmos::ulong64 read64(const SimRegMirror &p) const {
			Cosmos::ulong64 val(0);
			for(Cosmos::BitMask::iterator bItr(itmList(p).begin()); !bItr.atEnd(); ++bItr)
				val |= getData(p,*bItr).read64();
			return val;			// Return wired-or read of element.
		}
		void readArr(const SimRegMirror &p, Cosmos::ArrayOfInt &arr) const { 
			for(int i(0); i < arr.size(); ++i) // Group array read, do individual wire-or read.
				arr[i] = read(p);
		}
	private: // Disallow copies of any kind.
		GroupHandler(const GroupHandler&);
		GroupHandler &operator=(const GroupHandler&);
	};
	const GroupHandler  _groupHandler;
}

//------------------------------------------------------------------------------
void SimRegMirror::SimHandler::write64(const SimRegMirror &p, const SimRegMirror::WriteData &d) const
{
	union {			   // Field enable register, write in 32bit chunks.
		Cosmos::ulong64 whole;
		unsigned int dword[2];
	} splitter;
	splitter.whole = d.data64();
	ProcessW32 w0(d.info(), splitter.dword[0]);
	write(p, w0);
	ProcessW32 w1(d.info(), splitter.dword[1]);
	write(p, w1);
}

void SimRegMirror::SimHandler::writeArr(const SimRegMirror &p, const SimRegMirror::WriteData &d) const
{			   // Field enable register, write in 32bit chunks.
	const Cosmos::ConstArrayOfInt &arr(d.arr());
	for(int i(0); i < arr.size(); ++i) {
		ProcessW32 w0(d.info(), arr[i]);
		write(p, w0);
	}
}

//------------------------------------------------------------------------------
//------------------------------------------------------------------------------
SimRegMirror::SimRegMirror():
	_funcMask(0), _simReg(&_noopReg), _itmIdx(0)
{
}

SimRegMirror::~SimRegMirror()
{
	for (auto it = _simTable.begin(); it != _simTable.end(); ++it)
		delete *it;
}

//------------------------------------------------------------------------------
void SimRegMirror::buildSimTable(const XDB::RegisterTable &tbl, unsigned int fMsk)
{
    _funcMask = fMsk;
	unsigned int needSize(calcRegIndex(_funcMask)+1);
    if (_simTable.size() < needSize) {
		_simTable.reserve(needSize);
		for(int i(needSize - _simTable.size()); --i >= 0; )
			_simTable.push_back(0); // Fill table with null pointer.
	}

	XDB::RegisterTable::FuncSet funcs;
	tbl.listRegFuncs(funcs, true); // List all the segments registers.
    // Remove SW registers (func# > FuncMask).
	funcs.erase(funcs.lower_bound(_funcMask+1), funcs.end());

    // Create rsrc simulation entries and remove from func list.
	XDB::RegisterTable::FuncSet rsrcFuncs;
    defineRsrcRegs(tbl, rsrcFuncs);
	for(XDB::RegisterTable::FuncSet::iterator itr(rsrcFuncs.begin()); itr != rsrcFuncs.end(); ++itr)
        funcs.erase(*itr);

	bool usesRsrcCtl(false);
	// For all defined segment HW based registers create a simTable entry.
	for(XDB::RegisterTable::FuncSet::iterator itr(funcs.begin()); itr != funcs.end(); ++itr)
	{
		const XDB::RegisterInfo &reg(tbl.getReg(*itr));
		int idx = calcRegIndex(reg.getFunc());
		delete _simTable[idx];

		if (reg.getRsrcs().isMulti())
		{
			usesRsrcCtl = true;

			if (reg.memHydrant() != 0)
				_simTable[idx] = new ResourcedReg<MemHydrant>(reg);
			else
				_simTable[idx] = new ResourcedReg<BasicData>(reg);
		}
		else
		{
			if (reg.memHydrant() != 0)
				_simTable[idx] = new GlobalReg<MemHydrant>(reg);
			else
				_simTable[idx] = new GlobalReg<BasicData>(reg);
		}
	}
	if (!rsrcFuncs.empty())
		insertRsrcRegs(tbl);

	// Table is built, update any xrefs.
	for(unsigned int i(0); i < _simTable.size(); ++i)
		if (_simTable[i] != 0) 
			_simTable[i]->xRefUpdate(_simTable, *this);

	if (usesRsrcCtl && rsrcFuncs.empty())
		std::cout<<"**** ResourceSetup Error on segment. Segment has no RsrcControl but has resourced registers."<<std::endl;
}

void SimRegMirror::setRsrcFuncMsk(const Cosmos::BitMask &bMsk, unsigned int fMsk)
{
	_nrmBaseMsk = bMsk;
	if (!_nrmBaseMsk.empty())
		_nrmBaseMsk.shift(-bMsk.first()); // Normalize to 0.

    _funcMask = fMsk;
}

void SimRegMirror::displayTable(std::ostream &ostr)
{
	// Table is built, update any xrefs.
	for(unsigned int i(0); i < _simTable.size(); ++i)
		if (_simTable[i] != 0) 
			_simTable[i]->display(ostr, "    ");
}

//------------------------------------------------------------------------------
//------------------------------------------------------------------------------
const SimRegMirror::SimHandler &SimRegMirror::_getHandler(unsigned int hwaddr)
{
    int idx(calcRegIndex(hwaddr));
    if (idx >= _simTable.size()) _simReg = 0;
    else _simReg = _simTable[idx]; // Get reg Id (0 to 2047).
	if (_simReg) {
        determineIList(hwaddr, _simReg, _itmList);
        if (_itmList.isSingle()) {
            _itmIdx  = _itmList.first();
            return _singleHandler;
        }
        if (_itmList.isMulti()) {
			_itmIdx  = 0; 
			return _groupHandler;
		}
	}
	_simReg  = &_noopReg;
	_itmIdx  = 0; 
	_itmList = 0; 
	return _nullHandler;
}

//------------------------------------------------------------------------------
void SimRegMirror::write(unsigned int hwaddr, unsigned int value)
{
	const SimHandler &hndl(_getHandler(hwaddr));
	ProcessW32 w0(_simReg->regInfo(), value);
	hndl.write(*this, w0);
}

void SimRegMirror::write64(unsigned int hwaddr, Cosmos::ulong64 value)
{
	const SimHandler &hndl(_getHandler(hwaddr));
	ProcessW64 w0(_simReg->regInfo(), value);
	hndl.write64(*this, w0);
}

unsigned int SimRegMirror::read(unsigned int hwaddr)
{
	return _getHandler(hwaddr).read(*this);
}

Cosmos::ulong64 SimRegMirror::read64(unsigned int hwaddr)
{
	return _getHandler(hwaddr).read64(*this);
}

void SimRegMirror::dmaWrite(unsigned int hwaddr, const Cosmos::ConstArrayOfInt &arr)
{
	const SimHandler &hndl(_getHandler(hwaddr));
	ProcessArr wa(_simReg->regInfo(), arr);
	hndl.writeArr(*this, wa);
}

void SimRegMirror::dmaRead(unsigned int hwaddr, Cosmos::ArrayOfInt &arr)
{
	_getHandler(hwaddr).readArr(*this, arr);
}

//------------------------------------------------------------------------------
//------------------------------------------------------------------------------

