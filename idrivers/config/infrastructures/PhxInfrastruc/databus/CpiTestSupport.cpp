/*************************************************************************\    
* (c) Copyright 2010-2010 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
#include "CpiTestSupport.h" // Assure can compile standalone.
#include "instrument_generic/generic/Instrument.h"
#include "testerbus/resource/InstrItemRsrcIter.h"

using namespace LTXC;
using Phoenix::TestSupport::SegBusRegRsrcIter;
using Phoenix::TestSupport::CpiLfsrHydCtrlReg;

namespace {
	typedef std::set<int> ISet;
	bool validSelect(int i, ISet &iSet, bool &err) {
		err = false;
		if (i < 0) return false;
		if (iSet.insert(i).second) // Valid and unique
			return true; // Selection is good.
		err = true;
		return false;
	}
}

//-----------------------------------------------------------------------
SegBusRegRsrcIter::SegBusRegRsrcIter(const Core::InstrumentTypeInfo &tInfo, 
									 int a, int b, int c, int d, int e, int f):
	_tInfo(tInfo)
{
	ISet iSet; 
	bool err(false);
	if (validSelect(a, iSet, err)) _segIds.push_back(a);
	if (validSelect(b, iSet, err)) _segIds.push_back(b);
	if (validSelect(c, iSet, err)) _segIds.push_back(c);
	if (validSelect(d, iSet, err)) _segIds.push_back(d);
	if (validSelect(e, iSet, err)) _segIds.push_back(e);
	if (validSelect(f, iSet, err)) _segIds.push_back(f);
	if (_segIds.empty() || err)
		COSMOS_THROW(Cosmos::RuntimeError, 
					 (tInfo.getTypeName()+":SegBusRegRsrcIter Invalid SegmentList"), "");
}

const Core::ResourceItem &SegBusRegRsrcIter::getNextItem(const Core::Resource &rsrc, 
														 const Core::ResourceItem &rItem) const
{
	Core::ResourceManager &rMgr(Core::ResourceManager::Reference());
	Core::InstrItemRsrcIter itemItr(rsrc);
	unsigned int idIdx(0);
	if (!rItem.getMask().empty()) {
		bool found(false); // Find currently selected instrument.
		itemItr.find(rItem.getInstrItemId());
		if (!itemItr.atEnd()) {
			for(; (!found && (idIdx < _segIds.size())); ++idIdx) {
				Core::RegisterBus &bus(itemItr.getInstrument().getRegisterBusByIndex(_segIds[idIdx]));
				if (bus.getRsrcId().getMask().any()) // Skip segBus's with no rsrc assignment.
					found = (bus.getBaseRsrc() == rItem.getRsrcNum()); // Found current busItem.
			}
		}
		if (!found) // Bus not selected, stop iteration returning nullItem.
			return rMgr.getNullResourceItem();
	}
	for(; !itemItr.atEnd(); ++itemItr) {
		for(; (idIdx < _segIds.size()); ++idIdx) {
			Core::RegisterBus &bus(itemItr.getInstrument().getRegisterBusByIndex(_segIds[idIdx]));
			if (bus.getRsrcId().getMask().any()) { // Skip segBus's with no rsrc assignment.
				const Core::ResourceItem &next(rMgr.getResourceItem(bus.getBaseRsrc()));
				if (rsrc.hasIntersect(next))
					return rMgr.getResourceItem(bus.getBaseRsrc());
			}
		}
		idIdx = 0; // Set for next slot.
	}
	// No rsrc selected, stop iteration returning nullItem.
	return rMgr.getNullResourceItem();
}

//-----------------------------------------------------------------------
CpiLfsrHydCtrlReg::CpiLfsrHydCtrlReg(const Core::TestSupport::RegisterObj &dat, 
									 const Core::TestSupport::RegisterObj &csr, unsigned int statMsk):
	_lfsrDat(dat), _lfsrCsr(csr), _statusMsk(statMsk)
{
}

CpiLfsrHydCtrlReg::~CpiLfsrHydCtrlReg()
{
}

unsigned int CpiLfsrHydCtrlReg::nextValue(unsigned int currVal) const
{
	int lsb = currVal & 0x00000001; // lfsr[0]
	lsb ^= (((currVal & 0x00000002) == 0) ? 0 : 1); // lfsr[1]
	lsb ^= (((currVal & 0x00200000) == 0) ? 0 : 1); // lfsr[21]
	lsb ^= (((currVal & 0x80000000) == 0) ? 0 : 1); // lfsr[31]
	return (currVal<<1)+lsb;
}

void CpiLfsrHydCtrlReg::initForTest(Core::Register &reg, unsigned int seed, bool) const
{ // Clear the LFSR error for start of test, the seed has already been written.
	reg.read(_lfsrCsr.getAddr()); // Dummy read to help with "ChipScope" arming for error capture.
	reg.write(_lfsrDat.getAddr(), seed); // Set seed and
	reg.write(_lfsrCsr.getAddr(), _statusMsk); // clear errors for start of test.
}

bool CpiLfsrHydCtrlReg::getErrorStatus(Core::Register &reg) const
{ // Return the pass/fail write data status which has the accumulated result.
	return (reg.read(_lfsrCsr.getAddr()) & _statusMsk) != 0;
}

//-----------------------------------------------------------------------
