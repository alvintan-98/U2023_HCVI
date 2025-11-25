/*************************************************************************\    
* (c) Copyright 2010-2010 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
#include "RegTypes.h" // Assure can build standalone
#include "cosmlib/exception/Exceptions.h"
#include "cosmlib/thread_support/Mutex.h"
#include "cosmlib/token/TokenCodeSet.h"
#include <iomanip>

using namespace LTXC;
using XDB::RWBitControl;
using XDB::MemHydrant;
using XDB::RegisterInfo;
using XDB::RegisterTable;

#include <cstring>


//-----------------------------------------------------------------------------
namespace {
	Cosmos::Mutex lclMutex(__FILE__);
	typedef std::set<Cosmos::BitMask> UniqueMasks;
	UniqueMasks _uniqueMsks;

	const Cosmos::BitMask &uniqueMsk(const char *rsrcList) 
	{
		if ((!rsrcList) || (*rsrcList == 0)) 
			return Cosmos::BitMask::emptyMask();

		Cosmos::BitMask tMsk(rsrcList);
		if (tMsk.empty()) 
			return Cosmos::BitMask::emptyMask();

		Cosmos::Mutex::Lock lock(lclMutex);
		UniqueMasks::const_iterator itr(_uniqueMsks.insert(tMsk).first);
		return *itr;
	}

	const RegisterInfo  _nullReg("NullReg",0,0);
	const RWBitControl  _nullBitControl(0,0,0,static_cast<const char *>(0));
}

const RegisterInfo     &RegisterInfo::nullReg() { return _nullReg; }

const RegisterTable &RegisterTable::nullTable()
{
	static RegisterTable *instance = new RegisterTable("NullRegTable");

	return *instance;
}

//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
RegisterInfo::RegisterInfo(const char *n, unsigned int f, const char *r, unsigned int m):
	_name(n?n:""), _func(f), _rsrcs(uniqueMsk(r)),
	_controlableBits(m), _memHyd(0), _bitCtl(&_nullBitControl)
{
}

RegisterInfo::~RegisterInfo()
{
	delete _memHyd;

	if (_bitCtl != &_nullBitControl)
		delete _bitCtl;
}

unsigned int RegisterInfo::calcReadExpect(unsigned int data, unsigned int &mask) const
{
	mask = _controlableBits;
	if (bitControl().allControl()) 
		return bitControl().calcEffect(0, data, mask);

	// Simple data register without special control.
	return data & mask; // Return expected read result data.
}

namespace LTXC { namespace XDB {
	std::ostream &operator<<(std::ostream &ostr, const RegisterInfo &rhs) {
		ostr<<rhs._name<<" = 0x"<<std::setfill('0')<<std::hex<<std::setw(4)<<rhs._func
			<<std::dec<<std::setfill(' ')<<" / Rsrc";
		if (rhs._rsrcs.isMulti()) ostr<<"s "<<rhs._rsrcs;
		else ostr<<" "<<rhs._rsrcs.any()?rhs._rsrcs.first():0;
		if (rhs.memHydrant()) ostr<<", MemHyd["<<rhs.memHydrant()->getDepth()<<"]";
		ostr<<std::hex;
		if (rhs._controlableBits != (unsigned int)~0) ostr<<", Bits:0x"<<rhs._controlableBits;
		if (rhs.bitControl().allControl()) 
			ostr<<", Ctl= 0x"<<rhs.bitControl().allControl()
				<<" / 0x"<<rhs.bitControl().allManaged();
		ostr<<std::dec;
		return ostr;
	}
}}

//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
bool RegisterTable::regFuncCmp::operator() (const RegisterInfo *lhs, const RegisterInfo *rhs) const
{
    if (!rhs)
        return false;
    if (!lhs)
        return true;
    return (lhs->getFunc() < rhs->getFunc());
}

namespace {
	bool ltString(const std::string &rhs, const std::string &lhs) {
		if (rhs.size() != lhs.size()) return rhs.size() < lhs.size();
		for(unsigned int i(0); i < rhs.size(); ++i) {
			char c1(tolower(rhs[i])), c2(tolower(lhs[i]));
			if (c1 != c2) return c1 < c2;
		}
		return false;
	}
}

bool RegisterTable::regNameCmp::operator() (const RegisterInfo *lhs, const RegisterInfo *rhs) const
{
	if (!lhs || !rhs) return false;
	return ltString(lhs->getName(), rhs->getName());
}

bool RegisterTable::tblNameCmp::operator() (const RegisterTable *lhs, const RegisterTable *rhs) const
{
	if (!lhs || !rhs) return false;
	return ltString(lhs->getName(), rhs->getName());
}

//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
RegisterTable::RegisterTable(const RegisterTable &prim, const RegisterTable &sec):
	_name(prim.getName()), _root(0), _warnCollisions(false)
{
	if (&sec != &prim) 
		_mergeList.push_back(&sec);
	_mergeList.push_back(&prim); // Primary is last.
}

bool RegisterTable::merge(const RegisterTable &tbl)
{
	if (_mergeList.empty())
		COSMOS_THROW(Cosmos::RuntimeError, 
					 "RegisterTable::merge Illegal on non-mergedTable.", 
					 ("Table:"+getName()+" merge branch:"+tbl.getName()));

	for(int i(_mergeList.size()); --i >= 0; )
		if (_mergeList[i] == &tbl) return false; // No DUPs
	_mergeList.push_back(&tbl);
	return true;
}

RegisterTable::RegisterTable(const char *name, RegisterTable *root):
	_name(name), _root(root), _warnCollisions((root)?root->_warnCollisions:false)
{
}

RegisterTable::RegisterTable(const char *name, void (*installRegTable)(RegisterTable *), bool wColl):
	_name(name), _root(0), _warnCollisions(wColl)
{
	installRegTable(this);
}

RegisterTable::~RegisterTable()
{
	// Delete the register info by function only.
	for(RegFuncTable::iterator itr(_funcTbl.begin()); itr != _funcTbl.end(); ++itr)
		delete (*itr); // Delete each RegisterInfo element.

	for(NestedLevels::iterator itr(_nest.begin()); itr != _nest.end(); ++itr)
		delete (*itr); // Delete each nested level.
}

bool RegisterTable::empty() const
{
	return _nest.empty() && _funcTbl.empty() && _mergeList.empty();
}

//-----------------------------------------------------------------------------
void RegisterTable::_displayTable(std::ostream &ostr, bool detail, std::string offs, FuncSet &fset) const
{
	offs += _name;
	if (detail) {
		offs += '.';
		for(RegFuncTable::const_iterator itr(_funcTbl.begin()); itr != _funcTbl.end(); ++itr)
			if (fset.count((*itr)->getFunc()) != 0) {
				ostr<<offs<<*(*itr)<<std::endl;
				fset.erase((*itr)->getFunc());
			}

		for(NestedLevels::const_iterator itr(_nest.begin()); itr != _nest.end(); ++itr)
			(*itr)->_displayTable(ostr,detail,offs,fset);
	}
	else {
		ostr<<offs<<"(";
		for(RegFuncTable::const_iterator itr(_funcTbl.begin()); itr != _funcTbl.end(); ++itr)
			if (fset.count((*itr)->getFunc()) != 0) {
				ostr<<" "<<(*itr)->getName();
				fset.erase((*itr)->getFunc());
			}
		ostr<<" )";
	}
}

void RegisterTable::displayTable(std::ostream &ostr, bool detail, std::string offs) const
{
	if (_mergeList.empty()) {
		offs += _name;
		if (detail) {
			offs += '.';
			for(RegFuncTable::const_iterator itr(_funcTbl.begin()); itr != _funcTbl.end(); ++itr)
				ostr<<offs<<*(*itr)<<std::endl;

			for(NestedLevels::const_iterator itr(_nest.begin()); itr != _nest.end(); ++itr)
				(*itr)->displayTable(ostr,detail,offs);
		}
		else {
			ostr<<offs<<"(";
			for(RegFuncTable::const_iterator itr(_funcTbl.begin()); itr != _funcTbl.end(); ++itr)
				ostr<<" "<<(*itr)->getName();
			ostr<<" )";
		}
	}
	else {
		FuncSet flist;
		listRegFuncs(flist, true);
		for(int i(_mergeList.size()); --i >= 0; )
			_mergeList[i]->_displayTable(ostr, detail, offs, flist);
	}
}

//-----------------------------------------------------------------------------
RegisterTable &RegisterTable::addLevel(const char *name)
{
	if (!_mergeList.empty())
		COSMOS_THROW(Cosmos::RuntimeError, 
					 "RegisterTable::addLevel Illegal on mergedTable.", 
					 ("Table:"+getName()+" addLevel:"+name));

	if (!name || (*name == 0)) return *this;

	RegisterTable tmp(name);
	NestedLevels::iterator itr(_nest.find(&tmp));
	if (itr == _nest.end()) 
		itr = _nest.insert(new RegisterTable(name, (!_root?this:_root))).first;
	return *(*itr);
}

//-----------------------------------------------------------------------------

void RegisterTable::add(RegisterInfo *r, RWBitControl *b)
{
	add(r, 0, b);
}

void RegisterTable::add(RegisterInfo *reg, MemHydrant *hyd, RWBitControl *ctl)
{
	if (!reg) return;
	
	if (!_mergeList.empty())
		COSMOS_THROW(Cosmos::RuntimeError, 
					 "RegisterTable::add Illegal on mergedTable.", 
					 ("Table:"+getName()+" add regName:"+reg->getName()));

	if (hyd) reg->_memHyd = hyd; // Stuff the extra info.
	if (ctl) reg->_bitCtl = ctl;

	bool warnPrint(false);
	if (_root) {
		std::string path;
		const RegisterInfo *conflict(_root->_findByFunc(*reg, &path));
		if (conflict) {
			if (!_warnCollisions)
				COSMOS_THROW(Cosmos::RuntimeError, 
							 "RegisterTable::add Register, func# collision ", 
							 ("Table:"+getName()+"-Reg:"+reg->getName()+
							  " collision with Table:"+path+"-Reg:"+conflict->getName()));

			std::cout<<"Warning: RegisterTable::add Register, func# collision"
					 <<", Table:"<<getName()<<"-Reg:"<<reg->getName()
					 <<" collision with Table:"<<path<<"-Reg:"<<conflict->getName()
					 <<std::endl;
			return;
		}
	}

	RegNameTable::iterator nitr(_nameTbl.find(reg));
	RegFuncTable::iterator fitr(_funcTbl.find(reg));
	if ((nitr == _nameTbl.end()) && 
		(fitr == _funcTbl.end())) {
		_nameTbl.insert(reg);
		_funcTbl.insert(reg);
		return;
	}

	if (nitr == _nameTbl.end()) { // Must be a func# collision.
		if (!_warnCollisions) 
			COSMOS_THROW(Cosmos::RuntimeError, 
						 "RegisterTable::add Register, func# collision", 
						 ("Table:"+getName()+"-Reg:"+(*fitr)->getName()+
						  " collision with Reg:"+reg->getName()));

		std::cout<<"Warning: RegisterTable::add Register, func# collision"
				 <<", Table:"<<getName()<<"-Reg:"<<(*fitr)->getName()
				 <<" collision with Reg:"<<reg->getName()
				 <<std::endl;
		return;
	}

	if (fitr == _funcTbl.end()) {// Must be a name collision.
		if (!_warnCollisions) 
			COSMOS_THROW(Cosmos::RuntimeError, 
						 "RegisterTable::add Register, name collision", 
						 ("Table:"+getName()+"-Reg:"+(*nitr)->getName()+
						  " collision with Reg:"+reg->getName()));
		
		std::cout<<"Warning: RegisterTable::add Register, name collision"
				 <<", Table:"<<getName()<<"-Reg:"<<(*nitr)->getName()
				 <<" collision with Reg:"<<reg->getName()
				 <<std::endl;
		return;
	}

	if ((*fitr != reg) && (*nitr != reg)) {
		if (!_warnCollisions) 
			COSMOS_THROW(Cosmos::RuntimeError, 
						 "RegisterTable::add Register, redefinition", 
						 ("Table:"+getName()+"-Reg:"+reg->getName()));

		std::cout<<"Warning: RegisterTable::add Register, redefinition"
				 <<", Table:"<<getName()<<"-Reg:"<<reg->getName()
				 <<std::endl;
		return;
	}
}

//-----------------------------------------------------------------------------
const RegisterInfo *RegisterTable::_findByFunc(const RegisterInfo &reg, std::string *path) const
{
	RegFuncTable::const_iterator itr(_funcTbl.find(&reg));
	if (itr != _funcTbl.end()) {
		if (path != 0) *path = getName(); // At leaf, set to our name.
		return *itr;
	}

	for(NestedLevels::const_iterator nitr(_nest.begin()), 
			endi(_nest.end()); nitr != endi; ++nitr) {
		const RegisterInfo *fnd((*nitr)->_findByFunc(reg));
		if (fnd) {
			if (path != 0) path->insert(0,getName()+".");
			return fnd;
		}
	}
	return 0;
}

const RegisterInfo *RegisterTable::_findByName(const char *name, std::string *path) const
{
	Cosmos::Token sortTok(name);
	while (sortTok.more()) { // Nested name.
		const RegisterTable *nest(findLevel(sortTok.str(true).c_str()));
		sortTok.next();
		if (nest) {
			if (path != 0) *path += getName()+".";
			return nest->findReg(sortTok.c_str(), path);
		}
	}
	const RegisterInfo tmp(sortTok.c_str(),0,0);
	RegNameTable::const_iterator itr(_nameTbl.find(&tmp));
	if (itr != _nameTbl.end()) {
		if (path != 0) *path = getName();
		return *itr;
	}

	int count(0); // not found local, check nested levels for unique match.
	std::string npath;
	const RegisterInfo *reg(0);
	for(NestedLevels::const_iterator nitr(_nest.begin()), 
			endi(_nest.end()); nitr != endi; ++nitr) {
		const RegisterInfo *fnd((*nitr)->findReg(sortTok.c_str(), &npath));
		if (fnd) { 
			count++;
			reg = fnd;
		}
	}
	if (count != 1) return 0;	// Not found or not unique.

	if (path) *path += npath;
	return reg;
}

const RegisterTable *RegisterTable::_findLevel(RegisterTable &rTbl) const
{
	NestedLevels::const_iterator itr(_nest.find(&rTbl));
	if (itr == _nest.end()) return 0;
	return *itr;
}

//-----------------------------------------------------------------------------
const RegisterInfo *RegisterTable::findReg(unsigned int fnum, std::string *path) const
{
	const RegisterInfo tmp("",fnum,0);
	if (_mergeList.empty())
		return _findByFunc(tmp, path);

	const RegisterInfo *rInfo(0);
	for(int i(_mergeList.size()); --i >= 0; ) // Search from back to front.
		if ((rInfo = _mergeList[i]->_findByFunc(tmp, path)) != 0)
			return rInfo;

	return 0;
}

const RegisterInfo *RegisterTable::findReg(const char *name, std::string *path) const
{
	if (!name || (*name == 0)) return 0;

	if (_mergeList.empty())
		return _findByName(name, path);

	const RegisterInfo *rInfo(0);
	for(int i(_mergeList.size()); --i >= 0; ) // Search from back to front.
		if ((rInfo = _mergeList[i]->_findByName(name, path)) != 0)
			return rInfo;

	return 0;
}

const RegisterTable *RegisterTable::findLevel(const char *name) const
{
	if (!name || (*name == 0)) return this;

	RegisterTable sTbl(name);
	if (_mergeList.empty())
		return _findLevel(sTbl);

	const RegisterTable *fTbl(0);
	for(int i(_mergeList.size()); --i >= 0; ) // Search from back to front.
		if ((fTbl = _mergeList[i]->_findLevel(sTbl)) != 0)
			return fTbl;

	return 0;
}

//-----------------------------------------------------------------------------
const RegisterInfo &RegisterTable::getReg(unsigned int fnum) const
{
	const RegisterInfo *reg(findReg(fnum));
	if (reg) return *reg;

	std::stringstream detail;
	detail<<"Table:"<<getName()<<", Addr:0x"<<std::hex<<fnum<<std::dec;
	COSMOS_THROW(Cosmos::RuntimeError, "RegisterTable::getReg, reg not found", detail.str());
}

const RegisterInfo &RegisterTable::getReg(const char *name) const
{
	const RegisterInfo *reg(findReg(name));
	if (reg) return *reg;

	COSMOS_THROW(Cosmos::RuntimeError, 
				 "RegisterTable::getReg, reg not found", 
				 ("Table:"+getName()+" Reg:"+name));
}

//-----------------------------------------------------------------------------
void RegisterTable::_listRegFuncs(FuncSet &list, bool goDeep) const
{
	for(RegFuncTable::const_iterator itr(_funcTbl.begin()), 
			eitr(_funcTbl.end()); itr != eitr; ++itr)
		list.insert((*itr)->getFunc());

	if (goDeep)
		for(NestedLevels::const_iterator itr(_nest.begin()),
				eitr(_nest.end()); itr != eitr; ++itr)
			(*itr)->listRegFuncs(list, true);
}

void RegisterTable::_accumRegs(NameSet &list, std::string path, bool goDeep) const
{								// Add our registers.
	for(RegNameTable::const_iterator itr(_nameTbl.begin()), 
			eitr(_nameTbl.end()); itr != eitr; ++itr)
		list.insert(path+(*itr)->getName());
	if (!goDeep) return;

	// Then add our nested levels.
	for(NestedLevels::const_iterator itr(_nest.begin()), 
			eitr(_nest.end()); itr != eitr; ++itr)
		(*itr)->_accumRegs(list, path+(*itr)->getName()+".", true);
}

void RegisterTable::_accumLevs(NameSet &list, std::string path) const
{
	path += _name;				// Add our name to path
	if (!_nameTbl.empty())		// We have registers.
		list.insert(path);
	path += '.'; // Insert our leaf node points.
	for(NestedLevels::const_iterator itr(_nest.begin()), 
			eitr(_nest.end()); itr != eitr; ++itr)
		_accumLevs(list, path);
}

void RegisterTable::listRegFuncs(FuncSet &list, bool goDeep) const
{
	if (_mergeList.empty())
		_listRegFuncs(list, goDeep);
	else 
		for(int i(_mergeList.size()); --i >= 0; )
			_mergeList[i]->_listRegFuncs(list, goDeep);
}

void RegisterTable::listRegNames(NameSet &list, bool goDeep) const
{
	if (_mergeList.empty())
		_accumRegs(list, "", goDeep);
	else 
		for(int i(_mergeList.size()); --i >= 0; )
			_mergeList[i]->_accumRegs(list, "", goDeep);
}
//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
namespace {
	// Types of control codes we care about.  NoAct must be 0 for clear operation.
	enum { NoAct=0, WEnable=1, RClear=2, RSet=3, WOnly=4 };

	Cosmos::TokenCodeSet cModeCodes;	// CodeSet for BitControl 
	const Cosmos::TokenCode _cWEna ("WE", WEnable, cModeCodes, "WriteEnable");
	const Cosmos::TokenCode _cRClr ("RC", RClear,  cModeCodes, "ReadClear");
	const Cosmos::TokenCode _cRSet ("RS", RSet,    cModeCodes, "ReadSet");
	const Cosmos::TokenCode _cWOnly("W",  WOnly,   cModeCodes, "WriteOnly");
}
#include <stdarg.h>

RWBitControl::RWBitControl(const char *ctype, unsigned int cbit, unsigned int abits, const char *vStrt, ...):
	_controlBits(0), _managedBits(0)
{
	memset(_ctlTable, 0, sizeof(_ctlTable)); // Clear out ctrl table.

	_stuff(ctype, cbit, abits); // Process first entry.
	ctype = vStrt;
	va_list args;				// Then process the remain (variable arg) entries.
	va_start(args, vStrt);		// There can only be 32 max entries (32bits in int).
	for(int count(1); ((ctype != 0) && (++count <= 32)); ctype = va_arg(args, const char*)) {
		cbit  = va_arg(args, unsigned int);
		abits = va_arg(args, unsigned int);
		_stuff(ctype, cbit, abits);
	}
	va_end(args);
}

RWBitControl::~RWBitControl()
{
}

void RWBitControl::_stuff(const char* ccode, unsigned int cbits, unsigned int abits)
{
	if (!ccode) return; // Special case for null
	const Cosmos::TokenCode *tcode(cModeCodes.find(ccode));
	if (!tcode) return; // Nothing defined for this control bit type.
	int maskAlign(0);
	for(unsigned int i(0), bit(1); ((bit != 0) && (cbits != 0)); ++i, bit<<=1)
		if (cbits & bit) {
			cbits &= ~bit;		// Knock bit out, we are done with it.

			struct _CCtl &ctl(_ctlTable[i]);
			ctl.cType = tcode->code();	// Stuff the table
			if      (tcode->code() == WOnly  ) ctl.affectedBits = bit;
			else if (tcode->code() == RClear ) ctl.affectedBits = bit;
			else if (tcode->code() == RSet   ) ctl.affectedBits = bit;
			else if (tcode->code() == WEnable) {
				if             (maskAlign) ctl.affectedBits = bit >> maskAlign;
				else if (!cbits || !abits) ctl.affectedBits = abits;
				else { // Multibit WE: calc maskAlignment with affected bits
					for(unsigned int a0(((abits << 1) ^ abits) & abits); // first Affect bit.
						maskAlign < 32; ++maskAlign, a0<<=1)
						if (a0 == bit) break;
					ctl.affectedBits = bit >> maskAlign;
				}
			}

			_controlBits |= bit; // Accumulate the control / managed bits.
			_managedBits |= bit; // Managed includes the control bit.
			_managedBits |= ctl.affectedBits;
		}
}

unsigned int RWBitControl::calcEffect(unsigned int cbits, unsigned int data, unsigned int &mask) const
{
	mask &= ~_managedBits; // Knock out all managed bits.
	cbits =  _controlBits; // Look at all control bits.
	for(unsigned int i(0), bit(1); ((bit != 0) && (cbits != 0)); ++i, bit<<=1)
		if (cbits & bit) {
			const struct _CCtl &ctl(_ctlTable[i]);
			if (data & bit) mask |= ctl.affectedBits; // Used affected bits are added to mask.
			if     ((ctl.cType == RClear) ||
					(ctl.cType == WOnly)) data &= ~ctl.affectedBits;
			else if (ctl.cType == RSet  ) data |=  ctl.affectedBits;
			cbits &= ~bit;		// Knock bit out, we are done with it.
		}
	return data & mask;			// Return expected read result.
}

const char *RWBitControl::getControlType(XDB::REG_MASK_TYPE cbits) const
{
	int data = cbits;
	data  &= _managedBits; // Look at the control bits.
	cbits &= _controlBits; // Look at the control bits.
	if (!cbits) {
		if (!data) return "x"; // Uncontrolled data.
		return "X"; // Controlled data.
	}
	for(unsigned int i(0), bit(1); ((bit != 0) && (cbits != 0)); ++i, bit<<=1)
		if (cbits & bit) {
			const struct _CCtl &ctl(_ctlTable[i]);
			return cModeCodes.find(ctl.cType,true)->name(); // Returns first controlled bit
		}
	return "na";
}

XDB::REG_MASK_TYPE RWBitControl::getControlAffect(XDB::REG_MASK_TYPE cbits) const
{
	REG_MASK_TYPE mask(0);
	cbits &= _controlBits; // Mask to control bits.
	for(unsigned int i(0), bit(1); ((bit != 0) && (cbits != 0)); ++i, bit<<=1)
		if (cbits & bit) {
			const struct _CCtl &ctl(_ctlTable[i]);
			mask |= ctl.affectedBits; 
			cbits &= ~bit;		// Knock bit out, we are done with it.
		}
	return mask;			// Return affected bits.
}

//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
MemHydrant::MemHydrant(unsigned int d, unsigned int r, unsigned int f):
	_hydPtrReg(r), _addrField(f), _simDepth(d)
{
}

MemHydrant::~MemHydrant()
{
}

//-----------------------------------------------------------------------------
