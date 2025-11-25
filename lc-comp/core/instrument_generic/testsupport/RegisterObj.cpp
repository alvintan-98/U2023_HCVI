/*************************************************************************\    
* (c) Copyright 2002-2010 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
#include "testerbus/resource/InstrItemRsrcIter.h"
#include "instrument_generic/generic/Instrument.h"
#include "instrument_generic/generic/InstrumentBusSM.h"
#include <iostream>
#include <iomanip>

using namespace LTXC;
using Core::TestSupport::RegisterObj;
using Core::TestSupport::ModuleRegRsrcIter;
using Core::TestSupport::ModMaskRegRsrcIter;
using Core::TestSupport::BusInstrIter;

//----------------------------------------------------------------------------------------
namespace {
	const Core::TestSupport::RegisterObj _nullReg("", 0);
}

const RegisterObj &RegisterObj::nullReg() { return _nullReg; }

//----------------------------------------------------------------------------------------
RegisterObj::RegisterObj(const std::string &mName, unsigned int addr,
						 const Core::TestSupport::RegRsrcIter &rItr):
	_mask(0), _nibbles(0), _addr(addr), _typeFlags(Undefined), _tInfo(InstrumentTypeInfo::getNullInfo()), 
	_modName(Cosmos::KeyNameToken::get(mName.c_str(), true).getName()),
	_regInfo(XDB::RegisterInfo::nullReg()), _partnerReg(0), _rsrcItr(rItr)
{
}

RegisterObj::RegisterObj(const Core::InstrumentTypeInfo &tInfo, const std::string &mName, 
						 Cosmos::ulong64 msk, int typeFlgs, const XDB::RegisterInfo &testReg, 
						 const XDB::RegisterInfo *partnerReg,
						 const Core::TestSupport::RegRsrcIter &rItr):
	_mask(msk), _nibbles(0), _addr(testReg.getFunc()), _typeFlags((TypeFlags)typeFlgs), 
	_tInfo(tInfo), _modName(Cosmos::KeyNameToken::get(mName.c_str(), true).getName()),
	_regInfo(testReg), _partnerReg(partnerReg), _rsrcItr(rItr)
{
	while (msk) msk >>= 4, _nibbles++;

	unsigned int tflgs = _typeFlags;
	if (_nibbles > 8) tflgs |=  Bits64;
	else              tflgs &= ~Bits64;
	_typeFlags = (TypeFlags)tflgs;
}

RegisterObj::RegisterObj(const RegisterObj &rhs):
	_mask(rhs._mask), _nibbles(rhs._nibbles), _addr(rhs._addr), 
	_typeFlags(rhs._typeFlags), _tInfo(rhs._tInfo), _modName(rhs._modName), 
	_regInfo(rhs._regInfo), _partnerReg(rhs._partnerReg), _rsrcItr(rhs._rsrcItr)
{
}

RegisterObj::~RegisterObj()
{
}

bool RegisterObj::operator<(const RegisterObj &rhs) const
{
	if (getAddr() <  rhs.getAddr()) return true;
	if (getAddr() != rhs.getAddr()) return false;
	if (getModName() <  rhs.getModName()) return true;
	if (getModName() != rhs.getModName()) return false;
	if (getBusName() <  rhs.getBusName()) return true;
	return false;
}

const Core::ResourceId &RegisterObj::getRsrcId() const
{
	return _tInfo.getInstrRsrcId();
}

RegisterObj::TypeFlags RegisterObj::getTypeFlags() const
{
	return _typeFlags; 
}

const std::string &RegisterObj::getModName() const
{
	return _modName;
}

const std::string &RegisterObj::getName() const
{
	return _regInfo.getName();
}

Cosmos::ulong64 RegisterObj::getMask() const
{
	return _mask; // regInfo.controlableBits();
}

unsigned int RegisterObj::getAddr() const
{ 
	return _addr;
}

bool RegisterObj::hasPartner() const
{ 
	return _partnerReg != 0;
}

unsigned int RegisterObj::getPartnerAddr() const
{
	return hasPartner() ? _partnerReg->getFunc() : 0;
}

namespace { // Basic iterator for each selected slot.
	const Core::ResourceItem &nextSlot(const Core::Resource &rsrc, const Core::ResourceItem &rItem)
	{
		if (rItem.getMask().empty()) // Beginning of iteration, return first selected ResourceItem.
			return rsrc.getFirstResourceItem();

		Core::ResourceManager &rmgr(Core::ResourceManager::Reference());
		if (!rsrc.getSiteRsrcs()[rItem.getRsrcNum()]) // Current item not in site selection, illegal condition, return nullItem.
			return rmgr.getNullResourceItem();

		// In iteration, return first selected resource of next slot.
		for(Core::InstrItemRsrcIter sItr(rsrc); !sItr.atEnd(); ++sItr)
			if (rmgr.getInstrItemGroup(sItr.getIterId()).getMask()[rItem.getRsrcNum()]) {
				if ((++sItr).atEnd()) break; // Return null Item if at end of list.
				return sItr.getFirstResourceItem();
			}
		// End of slots, return null.
		return rmgr.getNullResourceItem();
	}
}

const Core::ResourceItem &RegisterObj::getNextRsrcItem(const Core::Resource &rsrc, 
													   const Core::ResourceItem &rItem) const
{
	if (_rsrcItr.valid()) return _rsrcItr->getNextItem(rsrc, rItem);

	return nextSlot(rsrc, rItem); // Default is 1 register per slot (instrument instance).
}

unsigned int RegisterObj::getNumRsrcItems(const Core::Resource &rsrc) const
{
	const ResourceItem *rItem(&ResourceManager::Reference().getNullResourceItem());
	int num(0);
	for(; (true); ++num) {
		rItem = &getNextRsrcItem(rsrc, *rItem);
		if (rItem->getMask().empty()) break;
	}
	return num;
}

void RegisterObj::selectBus(Core::Register &reg, const Core::Resource &rsrc) const
{
	if (_rsrcItr.valid()) _rsrcItr->selectBus(reg, rsrc);
}

void RegisterObj::dataWrite(Core::Register &reg, Cosmos::ulong64 data) const
{
	reg.write(getAddr(), ((unsigned int)data));
}

Cosmos::ulong64 RegisterObj::dataRead(Core::Register &reg) const
{
	Cosmos::ulong64 rVal;
	rVal = reg.read(getAddr());
	return rVal & getMask();
}

void RegisterObj::initForTest(Core::Register &reg) const
{
	if (_rsrcItr.valid()) _rsrcItr->initForTest(reg);
}

void RegisterObj::restoreAfterTest(Core::Register &reg) const
{
	if (_rsrcItr.valid()) _rsrcItr->restoreAfterTest(reg);
}

//--------------------------------------------------------------------------------------
namespace {
	const std::string _nullString;
}

const std::string &RegisterObj::getBusName() const
{
	if (_rsrcItr.valid()) return _rsrcItr->getBusName();
	return _nullString;
}

const std::string &Core::TestSupport::BaseRegRsrcIter::getBusName() const
{
	return _nullString;
}

//--------------------------------------------------------------------------------------
namespace LTXC { namespace Core { namespace TestSupport {
	std::ostream &operator<<(std::ostream &ostr, const RegisterObj &rhs) {
		ostr<<rhs._tInfo.getTypeName()<<"::";
		if (!rhs.getBusName().empty()) ostr<<rhs.getBusName()<<".";
		ostr<<rhs.getModName()<<"."<<rhs.getName()
			<<"["<<std::hex<<std::setfill('0')<<std::setw(4)<<rhs.getAddr()
			<<"]:"<<std::setw(rhs._nibbles)<<rhs.getMask()
			<<std::dec<<std::setfill(' ');
		return ostr;
	}
}}}

//--------------------------------------------------------------------------------------
//--------------------------------------------------------------------------------------
ModuleRegRsrcIter::ModuleRegRsrcIter(const Core::InstrumentTypeInfo &tInfo, IterCount cnt, const ModList &mList):
	_tInfo(tInfo), _iCount(cnt), _modList(mList)
{
}

ModuleRegRsrcIter::ModuleRegRsrcIter(const Core::InstrumentTypeInfo &tInfo, IterCount cnt, const std::string &str):
	_tInfo(tInfo), _iCount(cnt)
{
	for(size_t i(0); i < str.length(); ) {
		size_t t(str.find(";",i));
		if (t == str.npos) t = str.length();
		_modList.push_back(str.substr(i,t-i));
		i = t+1;			// Point to next module name.
	}
}

//--------------------------------------------------------------------------------------
const Core::ResourceItem &ModuleRegRsrcIter::getNextItem(const Core::Resource &rsrc, 
														 const Core::ResourceItem &rItem) const
{
	InstrItemRsrcIter itemItr(rsrc); 
	ModList::const_iterator mItr(_modList.begin()); 
	if (!rItem.getMask().empty()) {
		// Verify current item is selected. 
		if (!itemItr.getOrigSiteAdjMask()[rItem.getRsrcNum()]) // Not selected, stop iteration returning nullItem.
			return ResourceManager::Reference().getNullResourceItem();

		Cosmos::BitMask modMask; // Find currently selected module.
		itemItr.find(rItem.getInstrItemId());
		if (!itemItr.atEnd()) {
			for(; mItr != _modList.end(); ++mItr) {
				InstrumentModule *mod(itemItr.getInstrument().findModule(*mItr));
				if (!mod) modMask=0;
				else {
					modMask  = mod->getRsrcList();
					if (modMask[rItem.getRsrcNum()]) break; // Found selected module.
				}
			}
		}
		if (modMask.empty()) // Module not selected, stop iteration returning nullItem.
			return ResourceManager::Reference().getNullResourceItem();

		if (_iCount) { // If there is a inter-module iter count look for next rsrc on module.
			int curr = (rItem.getRsrcNum() - modMask.first()) / _iCount;
			int next = ((curr +1) * _iCount) + modMask.first();
			modMask &= itemItr.getOrigSiteAdjMask(); // Mask to selected resource.
			if (next <= modMask.last()) 
				for(Cosmos::BitMask::iterator bItr(modMask.begin()); !bItr.atEnd(); ++bItr)
					if (*bItr >= next) // Select next section resource.
						return ResourceManager::Reference().getResourceItem(*bItr);
		}
		++mItr; // Find next module, possibly on next slot.
	}
	for(; !itemItr.atEnd(); ++itemItr) {
		for(; mItr != _modList.end(); ++mItr) {
			InstrumentModule *mod(itemItr.getInstrument().findModule(*mItr));
			if (mod) {
				Cosmos::BitMask tMask = mod->getRsrcList();
				tMask &= itemItr.getOrigSiteAdjMask(); // Mask with currently selected rsrcs.
				if (tMask.any()) 
					return ResourceManager::Reference().getResourceItem(tMask.first());
			}
		}
		mItr = _modList.begin(); // Set for next slot.
	}
	// No module rsrc selected, stop iteration returning nullItem.
	return ResourceManager::Reference().getNullResourceItem();
}

//--------------------------------------------------------------------------------------
//--------------------------------------------------------------------------------------
ModMaskRegRsrcIter::ModMaskRegRsrcIter(const Core::InstrumentTypeInfo &tInfo, const Cosmos::BitMask &bmsk, const ModList &mList):
	_tInfo(tInfo), _refMask(bmsk), _modList(mList)
{
}

ModMaskRegRsrcIter::ModMaskRegRsrcIter(const Core::InstrumentTypeInfo &tInfo, const char *bstr, const ModList &mList):
	_tInfo(tInfo), _refMask(bstr), _modList(mList)
{
}

void ModMaskRegRsrcIter::_procMods(const std::string &str) {
	for(size_t i(0); i < str.length(); ) {
		size_t t(str.find(";",i));
		if (t == str.npos) t = str.length();
		_modList.push_back(str.substr(i,t-i));
		i = t+1;			// Point to next module name.
	}
}

ModMaskRegRsrcIter::ModMaskRegRsrcIter(const Core::InstrumentTypeInfo &tInfo, const Cosmos::BitMask &bmsk, const std::string &str):
	_tInfo(tInfo), _refMask(bmsk)
{
	_procMods(str);
}

ModMaskRegRsrcIter::ModMaskRegRsrcIter(const Core::InstrumentTypeInfo &tInfo, const char *bstr, const std::string &str):
	_tInfo(tInfo), _refMask(bstr)
{
	_procMods(str);
}

//--------------------------------------------------------------------------------------
const Core::ResourceItem &ModMaskRegRsrcIter::getNextItem(const Core::Resource &rsrc, 
														  const Core::ResourceItem &rItem) const
{
	InstrItemRsrcIter itemItr(rsrc); 
	ModList::const_iterator mItr(_modList.begin()); 
	if (!rItem.getMask().empty()) {
		// Verify current item is selected. 
		if (!itemItr.getOrigSiteAdjMask()[rItem.getRsrcNum()]) // Not selected, stop iteration returning nullItem.
			return ResourceManager::Reference().getNullResourceItem();

		Cosmos::BitMask modMask; // Find currently selected module.
		int modBase(0);
		itemItr.find(rItem.getInstrItemId());
		if (!itemItr.atEnd()) {
			for(; mItr != _modList.end(); ++mItr) {
				InstrumentModule *mod(itemItr.getInstrument().findModule(*mItr));
				if (!mod) modMask=0;
				else {
					modMask = mod->getRsrcList();
					modBase = mod->getBaseRsrc();
					if (modMask[rItem.getRsrcNum()]) break; // Found selected module.
				}
			}
		}
		if (modMask.empty()) // Module not selected, stop iteration returning nullItem.
			return ResourceManager::Reference().getNullResourceItem();

		int curr(rItem.getRsrcNum()-modBase);
		Cosmos::BitMask::iterator relItr(_refMask, curr);
		if (*relItr == curr) ++relItr; // Move relative Iter to next item.
		if (!relItr.atEnd()) { // If more relative items look for next.
			int next = *relItr + modBase;
			modMask &= itemItr.getOrigSiteAdjMask(); // Mask to selected resource.
			if (next <= modMask.last()) 
				for(Cosmos::BitMask::iterator bItr(modMask.begin()); !bItr.atEnd(); ++bItr)
					if (*bItr >= next) // Select next section resource.
						return ResourceManager::Reference().getResourceItem(*bItr);
		}
		++mItr; // Find next module, possibly on next slot.
	}
	for(; !itemItr.atEnd(); ++itemItr) {
		for(; mItr != _modList.end(); ++mItr) {
			InstrumentModule *mod(itemItr.getInstrument().findModule(*mItr));
			if (mod) {
				Cosmos::BitMask tMask = mod->getRsrcList();
				tMask &= itemItr.getOrigSiteAdjMask(); // Mask with currently selected rsrcs.
				if (tMask.any()) 
					return ResourceManager::Reference().getResourceItem(tMask.first());
			}
		}
		mItr = _modList.begin(); // Set for next slot.
	}
	// No module rsrc selected, stop iteration returning nullItem.
	return ResourceManager::Reference().getNullResourceItem();
}

//--------------------------------------------------------------------------------------
//--------------------------------------------------------------------------------------
BusInstrIter::BusInstrIter(const Core::InstrumentTypeInfo &t, const std::string &n):
	_tInfo(t), _busName(n)
{
}

const Core::ResourceItem &BusInstrIter::getNextItem(const Core::Resource &rsrc, const Core::ResourceItem &rItem) const
{
	return nextSlot(rsrc, rItem); // One iteration per slot (instrument instance).
}

void BusInstrIter::selectBus(Core::Register &reg, const Core::Resource &rsrc) const
{
	reg.setRegisterBus(rsrc.getFirstResourceItem().getInstrument().getRegisterBusByName(_busName));
}

//--------------------------------------------------------------------------------------
