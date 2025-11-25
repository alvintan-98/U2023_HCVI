/*************************************************************************\    
* (c) Copyright 2011-2011 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
#include "XSysHugeRsrcIter.h" // Assure can build standalone.
#include "testerbus/resource/SegmentRsrcIter.h"

using namespace LTXC;
using Phoenix::XSysHugeRsrcIter;

namespace {
	XSysHugeRsrcIter::FormatIterTable _iterTable;
}

void XSysHugeRsrcIter::initialize(const Core::ResourceId &hugeRid)
{	// Create XSysHuge space Format Type Iter table.
	_iterTable.clear();

	Core::Resource hugeRsrc(hugeRid);
	for(Core::SegmentRsrcIter sItr(hugeRsrc); !sItr.atEnd(); ++sItr) {
		const Core::ResourceItem &rItem(sItr.getFirstResourceItem());
		_iterTable.push_back(FormatIterElem(&rItem, sItr.getRsrcId().getMask()));
	}
	return;
	std::cout<<" XSysHugeRsrcIter init: "<<hugeRsrc<<std::endl;
	std::cout<<"  InstrTbl: = "<< _iterTable.size() <<std::endl;
	for(unsigned int i(0); i < _iterTable.size(); ++i)
		std::cout<<"    "<<*_iterTable[i].first<<"  == "<<_iterTable[i].second<<std::endl;
}

//-----------------------------------------------------------------------------
XSysHugeRsrcIter::XSysHugeRsrcIter(const Core::Resource &pRsrc, int cpixReg):
	ResourceIter(pRsrc,"XSysHugeItr"),
	_fmtSize(32)
{ 
	switch((cpixReg&0xf000)>>12) {
	case 0: _fmtSize =  1; break;
	case 1: _fmtSize =  2; break;
	case 2: _fmtSize =  4; break;
	case 3: _fmtSize =  8; break;
	case 4: _fmtSize = 16; break;
	default: break;				// 32 (perInstrument) is default.
	}
	_setBegin(); 
}

//-----------------------------------------------------------------------------
XSysHugeRsrcIter::XSysHugeRsrcIter(const XSysHugeRsrcIter &rhs):
	ResourceIter(rhs,"SegItr"), 
	_fmtSize(rhs._fmtSize), 
	_currInst(rhs._currInst),
	_currRsrc(rhs._currRsrc) 
{
}

//-----------------------------------------------------------------------------
XSysHugeRsrcIter::~XSysHugeRsrcIter() 
{
}

//-----------------------------------------------------------------------------
const Core::Resource &XSysHugeRsrcIter::_getResource()
{
	if (_currIndex >= 0) 
		_myRsrc = getFirstResourceItem();
	else						// Return NullRsrc group.
		_myRsrc = Core::ResourceManager::Reference().getNullResourceItem();

	_setIndex(_currIndex);
	return _myRsrc;
}

//-----------------------------------------------------------------------------
XSysHugeRsrcIter &XSysHugeRsrcIter::operator=(const XSysHugeRsrcIter &rhs)
{
	if (this != &rhs) {
		ResourceIter::operator=(rhs);
		_fmtSize  = rhs._fmtSize;
		_currInst = rhs._currInst;
		_currRsrc = rhs._currRsrc;
	}
	return *this;
}

//-----------------------------------------------------------------------------
unsigned int XSysHugeRsrcIter::numItems() const
{
	unsigned int num = 0;
	XSysHugeRsrcIter itr(*this); 
	itr._setBegin();
	for(; !itr.atEnd(); ++itr) 
		++num;

	return num;
}

//-----------------------------------------------------------------------------
Core::RegisterBus *XSysHugeRsrcIter::currRegisterBus() const
{
	if (_currIndex < 0) return 0;
	return &_currInst->first->getRegisterBus();
}

//-----------------------------------------------------------------------------
void XSysHugeRsrcIter::_setBegin()
{ 
	_currInst  = _iterTable.begin();
	_currRsrc  = _siteAdjMask.begin();
	_firstRsrc = *_currRsrc;
	const FormatIterTable::const_iterator eitr(_iterTable.end());
	for(; _currInst != eitr; ++_currInst) 
		if (_currInst->second[_firstRsrc]) {
			_currIndex = _getIndex();
			return;
		}
	_setEnd();
}

//-----------------------------------------------------------------------------
void XSysHugeRsrcIter::_setEnd() 
{ 
	_currInst  = _iterTable.end(); 
	_currRsrc  = _siteAdjMask.end();
	_currIndex = -1; 
	_firstRsrc = -1; 
}

//-----------------------------------------------------------------------------
void XSysHugeRsrcIter::_next(int delta) 
{ 
	if (delta > 0) {
		if (_siteAdjMask.isMulti() &&
			(_firstRsrc >= 0)) {
			const FormatIterTable::const_iterator eitr(_iterTable.end());
			int priorRsrc = _firstRsrc;
			while(_currInst != eitr) {
				int idx(_firstRsrc - _currInst->second.first());
				idx &= ~(_fmtSize-1);
				idx += _fmtSize;
				idx += _currInst->second.first(); // Reset back to instrRelative
				_currRsrc = idx; // currRsrc will iter to next selected.
				if (_currRsrc.atEnd()) break;

				_firstRsrc = *_currRsrc;
				for(; _currInst != eitr; ++_currInst) 
					if (_currInst->second[_firstRsrc]) {
						_currIndex += _siteAdjMask.deltaBits(priorRsrc,_firstRsrc);
						if (--delta <= 0) return;
						priorRsrc = _firstRsrc;
						break; // Repeat for each increment count.
					}
			}
		}
		_setEnd();
	}
}

//--------------------------------------------------------------------------
const Core::ResourceId &XSysHugeRsrcIter::getRsrcId() const
{ 
	if (_currIndex >= 0) {
		int idx(_firstRsrc - _currInst->second.first());
		idx &= ~(_fmtSize-1);
		idx += _currInst->second.first(); // Reset back to instrRelative
		return Core::ResourceManager::Reference().getResourceItem(idx);
	}
	return Core::ResourceManager::Reference().getNullResourceItem();
}

//--------------------------------------------------------------------------
void XSysHugeRsrcIter::getIterRsrcIds(XSysHugeRsrcIter::RsrcIdTbl &tbl) const
{
	tbl.clear();
	XSysHugeRsrcIter itr(*this); 
	itr._setBegin();
	for(; !itr.atEnd(); ++itr) 
		tbl.push_back(&itr.getRsrcId());
}


//--------------------------------------------------------------------------
