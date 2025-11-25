/*************************************************************************\    
* (c) Copyright 2010-2010 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
#include "AssignableBigBus.h" // Assure can compile standalone.

using namespace LTXC;
using Phoenix::AssignableBigBus;

//---------------------------------------------------
AssignableBigBus::AssignableBigBus(Core::RegisterBus &bus):
	_bigBus(bus.wrappedBus()), _instrInfo(0)
{
}

AssignableBigBus::~AssignableBigBus()
{
}

void AssignableBigBus::assignInstr(const Core::InstrumentInfo &iInfo) {
	if (_instrInfo)				// Do not allow re-assign once made.
		COSMOS_THROW(Cosmos::RuntimeError, 
					 (getName()+"::assignInstr assignment error"), 
					 ("Trying to assign new Instr: "+iInfo.getName()));
	_instrInfo = &iInfo;
}

const Core::InstrumentInfo &AssignableBigBus::getInstrInfo() const {
	if (_instrInfo) return *_instrInfo;
	return Core::InstrumentInfo::getNullInfo();
}

std::string AssignableBigBus::getName(bool fullPath) const
{
	if (fullPath) return getInstrInfo().getPathName()+".BigBus";
	return "BigBus";
}

//------------------------------------------------------------------------------------------------
int AssignableBigBus::getBaseRsrc() const {
	return _bigBus.getBaseRsrc();
}

const Core::ResourceId &AssignableBigBus::getRsrcId() const {
	return _bigBus.getRsrcId();
}

//------------------------------------------------------------------------------------------------
void AssignableBigBus::setResource(const Core::Resource &rsrc, Core::Register &reg) {
	_bigBus.setResource(rsrc,reg);
}

void AssignableBigBus::write(unsigned int hwaddr, unsigned int value) {
	_bigBus.write(hwaddr, value);
}

void AssignableBigBus::write64(unsigned int hwaddr, Cosmos::ulong64 value) {
	_bigBus.write64(hwaddr, value);
}

unsigned int AssignableBigBus::read(unsigned int hwaddr) {
	_bigBus.read(hwaddr); // This is a StepBus1 Brick cable interface, always do preread.
	if ((hwaddr & 0x7ff) >= 0x400) _bigBus.read(hwaddr); // For module registers another preread.
	return _bigBus.read(hwaddr);

}

Cosmos::ulong64 AssignableBigBus::read64(unsigned int hwaddr) {
	return _bigBus.read64(hwaddr);
}

void AssignableBigBus::dmaWrite(unsigned int hwaddr, const Cosmos::ConstArrayOfInt &arr) {
	_bigBus.dmaWrite(hwaddr, arr);
}

void AssignableBigBus::dmaRead(unsigned int hwaddr, Cosmos::ArrayOfInt &arr) {
	_bigBus.dmaRead(hwaddr, arr);
}

void AssignableBigBus::dmaScatter(const Core::ConstDmaScatterArray &buff) {
	_bigBus.dmaScatter(buff);
}

void AssignableBigBus::dmaAccess(const Core::DmaAccessBuffer &buff, Cosmos::ArrayOfInt &arr) {
	_bigBus.dmaAccess(buff, arr);
}

void AssignableBigBus::memBlkWrite(unsigned int baseaddr, const Cosmos::ConstArrayOfInt &arr) {
	_bigBus.memBlkWrite(baseaddr, arr);
}

void AssignableBigBus::memBlkRead(unsigned int baseaddr, Cosmos::ArrayOfInt &arr) {
	_bigBus.memBlkRead(baseaddr, arr);
}

//------------------------------------------------------------------------------------------------
Core::HwStatus::TagPtr AssignableBigBus::getTag(unsigned int usDly) {
	return _bigBus.getTag(usDly);
}

Core::HwStatus::ItemPtr AssignableBigBus::getStatusItem(const std::string &name) {
	return _bigBus.getStatusItem(name);
}

void AssignableBigBus::getStatusItems(Cosmos::ArrayOfString &names) const {
	_bigBus.getStatusItems(names);
}

Core::HwStatus::ItemPtr AssignableBigBus::registerStatusItem(Core::HwRegisterStatus::Pointer ptr) {
	return _bigBus.registerStatusItem(ptr);
}

//------------------------------------------------------------------------------------------------
void AssignableBigBus::traceCheck(Core::Register &reg) {
	_bigBus.traceCheck(reg);
}

void AssignableBigBus::tracerMark(const std::string &name) {
	_bigBus.tracerMark(name);
}

unsigned int AssignableBigBus::mapToHw(unsigned int funcC, Core::RegisterBus::RegException &rexc, 
									   Core::Register &reg, bool vflg) {
	return _bigBus.mapToHw(funcC, rexc, reg, vflg);
}

std::string AssignableBigBus::determineRegisterName(unsigned int hwAddr) {
	return _bigBus.determineRegisterName(hwAddr);
}

const XDB::RegisterTable &AssignableBigBus::getRegisterTable() {
	return _bigBus.getRegisterTable();
}

const Core::RegisterBus &AssignableBigBus::wrappedBus() const {
	return _bigBus.wrappedBus();
}

Core::RegisterBus &AssignableBigBus::wrappedBus() {
	return _bigBus.wrappedBus();
}

void AssignableBigBus::assignRsrcId(const Core::ResourceId &rid) {
	_bigBus.assignRsrcId(rid);
}

bool AssignableBigBus::isEquivRegBus(const Core::RegisterBus &execBus) const {
	return (this == &execBus || _bigBus.isEquivRegBus(execBus));
}

//------------------------------------------------------------------------------------------------
Core::DataSequencer* AssignableBigBus::createDataSequencer() {
    return _bigBus.createDataSequencer();
}

int AssignableBigBus::getDataSeqUid() {
    return _bigBus.getDataSeqUid();
}

unsigned int AssignableBigBus::adjustDataSeqHwAddr(unsigned int val) {
    return _bigBus.adjustDataSeqHwAddr(val);
}

//------------------------------------------------------------------------------------------------
