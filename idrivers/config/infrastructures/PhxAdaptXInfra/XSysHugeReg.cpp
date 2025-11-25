/*************************************************************************\    
* (c) Copyright 2011-2011 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
#include "XSysHugeReg.h" // Assure can compile standalone
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/ThreadInfo.h"
#include "testerbus/resource/SegmentRsrcIter.h"
#include "cosmlib/thread_support/Mutex.h"
#include "XSysHugeRsrcIter.h"
#include <iomanip>

using namespace LTXC;
using Phoenix::XSysHugeReg;

//------------------------------------------------------------------------------
namespace {
	// Resource ID of the system Huge space.
	Cosmos::Mutex _mutex;
	const Core::ResourceId *_hugeRid(&Core::ResourceManager::Reference().getNullResourceGroup());
	unsigned int _buildCount(0);

	typedef std::map<int, Core::Resource> ThreadRsrcMap;
	ThreadRsrcMap _threadRsrcMap;

	const Core::Resource &_threadRsrc(int id) {
		Cosmos::Mutex::Lock lock(_mutex);
		return _threadRsrcMap[id];
	}
}

//------------------------------------------------------------------------------
void XSysHugeReg::updateRsrcIds(const Core::ResourceId &newId)
{ // trigger update of ResourceId's
	const Core::ResourceId *hid(&Core::ResourceManager::Reference().getResourceId(XseriesHugeSpace));
	if (!hid->getMask().fullyContains(newId.getMask())) {
		Cosmos::BitMask newMsk(newId.getMask());
		newMsk|= hid->getMask(); // Grow the hugespace resource group.
		Core::ResourceManager::Reference().createResourceGroup(XseriesHugeSpace, newMsk);
	}
	hid = &Core::ResourceManager::Reference().getResourceId(XseriesHugeInstr);
	if (!hid->getMask()[newId.getMask().first()]) {
		Cosmos::BitMask newMsk(hid->getMask());
		newMsk += newId.getMask().first(); // Grow the hugespace instrument group.
		Core::ResourceManager::Reference().createResourceGroup(XseriesHugeInstr, newMsk);
	}
}

void XSysHugeReg::initRsrcTbls()
{ // trigger update of ResourceId's
	Cosmos::Mutex::Lock lock(_mutex);
	_hugeRid = &Core::ResourceManager::Reference().getResourceId(XseriesHugeSpace);
	if (_buildCount != _hugeRid->getUpdCount()) {
		XSysHugeRsrcIter::initialize(*_hugeRid);
		_buildCount = _hugeRid->getUpdCount();
	}
}

//------------------------------------------------------------------------------
void XSysHugeReg::setResource(const Core::Resource &rsrc)
{
	Cosmos::Mutex::Lock lock(_mutex);
	Core::Resource &hRsrc(_threadRsrcMap[Core::TesterBusIf().getThreadInfo().getId()]);
	hRsrc  = rsrc;
	hRsrc &= *_hugeRid; // Mask down to the hugeBus resource ID's.
}

void XSysHugeReg::setResourceId(const Core::ResourceId &rid)
{
	Cosmos::Mutex::Lock lock(_mutex);
	Core::Resource &hRsrc(_threadRsrcMap[Core::TesterBusIf().getThreadInfo().getId()]);
	hRsrc  = rid;
	hRsrc &= *_hugeRid; // Mask down to the hugeBus resource ID's.
}

void XSysHugeReg::write(unsigned int cpixReg, unsigned int val)
{
	Core::TesterBus::ThreadInfo &tinfo(Core::TesterBusIf().getThreadInfo());
	Core::Register &reg(tinfo.getHWContext().getRegister()); // could be HwAccess or DataSequencer.
	const Core::Resource &rsrc(_threadRsrc(tinfo.getId()));
	if (rsrc.isSingle()) {
		reg.setResource(rsrc);
		reg.write(cpixReg,val);
	}
	else {
		for(XSysHugeRsrcIter hugeItr(rsrc,cpixReg); !hugeItr.atEnd(); ++hugeItr) {
			reg.setResource(*hugeItr);
			reg.write(cpixReg,val);
		}
	}
}


void XSysHugeReg::dmaWrite(unsigned int cpixReg, const Cosmos::ConstArrayOfInt &arr) 
{
	Core::TesterBus::ThreadInfo &tinfo(Core::TesterBusIf().getThreadInfo());
	Core::Register &reg(tinfo.getHWContext().getRegister()); // could be HwAccess or DataSequencer.
	const Core::Resource &rsrc(_threadRsrc(tinfo.getId()));
	if (rsrc.isSingle()) {
		reg.setResource(rsrc);
		reg.dmaWrite(cpixReg,arr);
	}
	else {
		for(XSysHugeRsrcIter hugeItr(rsrc,cpixReg); !hugeItr.atEnd(); ++hugeItr) {
			reg.setResource(*hugeItr);
			reg.dmaWrite(cpixReg,arr);
		}
	}
}

void XSysHugeReg::dmaScatter(const Core::ConstDmaScatterArray &arr)
{
	Core::TesterBus::ThreadInfo &tinfo(Core::TesterBusIf().getThreadInfo());
	Core::Register &reg(tinfo.getHWContext().getRegister()); // could be HwAccess or DataSequencer.
	const Core::Resource &rsrc(_threadRsrc(tinfo.getId()));
	if (rsrc.isSingle()) {
		reg.setResource(rsrc);
		reg.dmaScatter(arr);
	}
	else {
		for(Core::SegmentRsrcIter hugeItr(rsrc); !hugeItr.atEnd(); ++hugeItr) {
			reg.setResource(*hugeItr);
			reg.dmaScatter(arr);
		}
	}
}

//------------------------------------------------------------------------------
unsigned int XSysHugeReg::read(unsigned int cpixReg)
{
	unsigned int rslt(0);
	Core::TesterBus::ThreadInfo &tinfo(Core::TesterBusIf().getThreadInfo());
	Core::Register &reg(tinfo.getHWContext().getRegister()); // could be HwAccess or DataSequencer.
	const Core::Resource &rsrc(_threadRsrc(tinfo.getId()));
	if (rsrc.isSingle()) {
		reg.setResource(rsrc);
		rslt |= reg.read(cpixReg);
	}
	else {
		for(XSysHugeRsrcIter hugeItr(rsrc,cpixReg); !hugeItr.atEnd(); ++hugeItr) {
			reg.setResource(*hugeItr);
			rslt |= reg.read(cpixReg);
		}
	}
	return rslt;
}


void XSysHugeReg::dmaRead(unsigned int cpixReg, Cosmos::ArrayOfInt &rsltArr)
{
	bool first(true);
	Cosmos::ArrayOfInt arr(rsltArr.size());
	Core::TesterBus::ThreadInfo &tinfo(Core::TesterBusIf().getThreadInfo());
	Core::Register &reg(tinfo.getHWContext().getRegister()); // could be HwAccess or DataSequencer.
	const Core::Resource &rsrc(_threadRsrc(tinfo.getId()));
	if (rsrc.isSingle()) {
		reg.setResource(rsrc);
		if (first) reg.dmaRead(cpixReg,rsltArr);
		else {
			if (!arr.size()) arr.resize(rsltArr.size());
			reg.dmaRead(cpixReg,arr);
			for(int i(0); i<rsltArr.size(); ++i)
				rsltArr[i] |= arr[i];
		}
	}
	else {
		for(XSysHugeRsrcIter hugeItr(rsrc,cpixReg); !hugeItr.atEnd(); ++hugeItr) {
			reg.setResource(*hugeItr);
			if (first) reg.dmaRead(cpixReg,rsltArr);
			else {
				if (!arr.size()) arr.resize(rsltArr.size());
				reg.dmaRead(cpixReg,arr);
				for(int i(0); i<rsltArr.size(); ++i)
					rsltArr[i] |= arr[i];
			}
		}
	}
}
//------------------------------------------------------------------------------
namespace {
	class TagAccum : public Core::HwStatus::Tag {
		std::vector<Core::HwStatus::TagPtr> _tags; 
	public:
		TagAccum(unsigned int usDly): Tag(usDly) {} 
		~TagAccum() {}
		bool canMerge(Cosmos::MicroSecDelay::DelayItem*) { 
			return false; 
		}
		int resolveDelay(bool okToSuspend) { 
			int dly(-1);
			for(unsigned int i(0); i < _tags.size(); ++i) {
				Core::HwStatus::TagPtr &tag(_tags[i]);
				if (tag.valid()) {
					int rem(tag->resolveDelay(okToSuspend));
					if (rem == 0) return 0; // Undeterminent dly left, return 0;
					else if (rem < 0) tag = 0; // Dereference tag it is done.
					else if (dly < rem) dly = rem;
				}
			}
			return dly;
		}
		void accum(const Core::HwStatus::TagPtr &tag) {
			if (!tag.valid()) return;
			_tags.push_back(tag);
			accumTimeOut(tag->maxTimeOut());
		}
	private: // Disallow copies of any kind.
		TagAccum(const TagAccum&);
		TagAccum &operator=(const TagAccum&);
	};
}

Core::HwStatus::TagPtr XSysHugeReg::getTag(unsigned int udly)
{
	TagAccum *acc(new TagAccum(udly));
	Core::TesterBus::ThreadInfo &tinfo(Core::TesterBusIf().getThreadInfo());
	Core::Register &reg(tinfo.getHWContext().getRegister()); // could be HwAccess or DataSequencer.
	for(Core::SegmentRsrcIter hugeItr(_threadRsrc(tinfo.getId())); !hugeItr.atEnd(); ++hugeItr) {
		reg.setResource(*hugeItr);
		acc->accum(reg.getTag(udly));
	}
	return acc;
}

//------------------------------------------------------------------------------
