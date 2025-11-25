/*************************************************************************\    
* (c) Copyright 2002-2010 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
#include "Register.h" // Assure can build standalone
#include "SwRegister.h"

#include <iostream>
#include <iomanip>

// RegisterBus.cpp contains base-class implementation.
// Register.cpp    contains main usage implementations.
using namespace LTXC;
using Core::HwAccess;
using Core::DmaScatterBuffer;
using Core::DmaAccessBuffer;

//-----------------------------------------------------------------------------
void Core::Register::dmaScatter(const DmaScatterBuffer &buf)
{
	const ConstDmaScatterArray tbl(buf.rawTable().getBuffer(), buf.size(), false);
	dmaScatter(tbl); // Pass-thru properly sized table.
}

Core::HwStatus::ItemPtr Core::Register::getStatusItem(const std::string &item)
{
	return _regBus().getStatusItem(item);
}

//-----------------------------------------------------------------------------
HwAccess::HwAccess(): _accessCnt(0), _postReadEnabled(false)
{
}

HwAccess::~HwAccess()
{
}

unsigned int HwAccess::_checkAccess(unsigned int func, Core::RegisterBus::RegException &regE)
{ 
	return _regBus().mapToHw(func+_funcOffs, regE, *this, ((++_accessCnt & 0x3ff) == 0));
}

Core::HwStatus::TagPtr HwAccess::getTag(unsigned int udly)
{
	return _regBus().getTag(udly);
}

void HwAccess::waitForTag(Core::HwStatus::TagPtr tag)
{
	if (tag.valid() && !tag->isDone()) // Convert to a MicroSecDelay::DelayItemPtr to wait on.
		Cosmos::MicroSecDelay(tag.get()).wait();
}

void HwAccess::setRegisterBus(Core::RegisterBus &regBus)
{
	_setBus(regBus);
}

void HwAccess::setResource(const Core::Resource &rsrc)
{	// Have the hw implementation convert the resource to the appropriate register writes.
	_checkBus(rsrc);
	_regBus().setResource(rsrc, *this);
}

void HwAccess::write(unsigned int func, unsigned int val)
{
	RegisterBus::RegException regE;
	unsigned int hwAddr(_checkAccess(func, regE)); 
	if (regE) regE->write(*this, val);
	else _regBus().write(hwAddr,val);
}

unsigned int HwAccess::read(unsigned int func)
{
	RegisterBus::RegException regE;
	unsigned int hwAddr(_checkAccess(func, regE)); 
	if (regE) return regE->read(*this);
	return _regBus().read(hwAddr);
}

void HwAccess::write64(unsigned int func, Cosmos::ulong64 val)
{
	RegisterBus::RegException regE;
	unsigned int hwAddr(_checkAccess(func, regE)); 
	if (regE) regE->write64(*this, val);
	else _regBus().write64(hwAddr,val);
}

Cosmos::ulong64 HwAccess::read64(unsigned int func)
{
	RegisterBus::RegException regE;
	unsigned int hwAddr(_checkAccess(func, regE)); 
	if (regE) return regE->read64(*this);
	return _regBus().read64(hwAddr);
}

void HwAccess::dmaWrite(unsigned int func, const Cosmos::ConstArrayOfInt &arr)
{
	RegisterBus::RegException regE;
	unsigned int hwAddr(_checkAccess(func, regE)); 
	if (regE) regE->dmaWrite(*this, arr);
	else _regBus().dmaWrite(hwAddr, arr);
}

void HwAccess::dmaRead (unsigned int func, Cosmos::ArrayOfInt &arr)
{
	RegisterBus::RegException regE;
	unsigned int hwAddr(_checkAccess(func, regE)); 
	if (regE) regE->dmaRead(*this, arr);
	else _regBus().dmaRead(hwAddr, arr);
}

void HwAccess::memBlkWrite(unsigned int baseOffs, const Cosmos::ConstArrayOfInt &wdata)
{
    RegisterBus::RegException regE;
    unsigned int baseAddr(_checkAccess(baseOffs, regE)); 
    if (regE) {
		std::stringstream detail;
		detail<<"BaseOffs: 0x"<<std::hex<<baseOffs<<std::dec;
		COSMOS_THROW(Cosmos::RuntimeError, 
					 "Register::memBlkWrite() not supported on RegisterExceptions", detail.str());
    }
	_regBus().memBlkWrite(baseAddr, wdata);
}

void HwAccess::memBlkRead(unsigned int baseOffs, Cosmos::ArrayOfInt &rdata)
{
    RegisterBus::RegException regE;
    unsigned int baseAddr(_checkAccess(baseOffs, regE)); 
    if (regE) {
		std::stringstream detail;
		detail<<"BaseOffs: 0x"<<std::hex<<baseOffs<<std::dec;
		COSMOS_THROW(Cosmos::RuntimeError, 
					 "Register::memBlkRead() not supported on RegisterExceptions", detail.str());
    }
	_regBus().memBlkRead(baseAddr, rdata);
}

void HwAccess::dmaScatter(const Core::ConstDmaScatterArray &arr)
{
	_regBus().dmaScatter(arr);
}

void HwAccess::dmaScatter(const DmaScatterBuffer &buf)
{
	buf.verifyBus(_regBus()); // Assure the buffer is mapped to the correct bus.
	Register::dmaScatter(buf);
}

void HwAccess::postDmaWrite (unsigned int func, const Cosmos::ConstArrayOfInt &arr)
{
    dmaWrite(func, arr); // just call the immediate version
}

void HwAccess::postDmaScatter(const Core::ConstDmaScatterArray &arr)
{
    dmaScatter(arr); // just call the immediate version
}

void HwAccess::postDmaScatter(const DmaScatterBuffer &buf)
{
    dmaScatter(buf); // just call the immediate version
}

void HwAccess::postMemBlkWrite(unsigned int baseOffs, const Cosmos::ConstArrayOfInt &wdata)
{
    memBlkWrite(baseOffs, wdata); // just call the immediate version
}

void HwAccess::postMemBlkRead(unsigned int baseOffs, Cosmos::ArrayOfInt &rdata)
{
    memBlkRead(baseOffs, rdata); // just call the immediate version
}

int  HwAccess::postRead(unsigned int func)
{
    RegisterBus::RegException regE;
    unsigned int hwAddr(_checkAccess(func, regE)); 
    if (regE) {
		std::stringstream detail;
		detail<<"RegAddr: 0x"<<std::hex<<func<<std::dec;
		COSMOS_THROW(Cosmos::RuntimeError, 
					 "HwAccess::postRead() not supported on RegisterExceptions", detail.str());
    }
	if(!_postReadEnabled) 
	    COSMOS_THROW(Cosmos::RuntimeError, 
			 "HwAccess::postRead not enabled", "");

	int retrieveIndex = _rdRslts.size();

	// For HwAccess postRead we do an immediate read 
	unsigned int readResult = _regBus().read(hwAddr);
	_rdRslts.push_back(readResult);

	return retrieveIndex;
}

void HwAccess::postRead(unsigned int func, unsigned int &val)
{
    RegisterBus::RegException regE;
    unsigned int hwAddr(_checkAccess(func, regE)); 
    if (regE) {
		std::stringstream detail;
		detail<<"RegAddr: 0x"<<std::hex<<func<<std::dec;
		COSMOS_THROW(Cosmos::RuntimeError, 
					 "HwAccess::postRead() not supported on RegisterExceptions", detail.str());
    }
	val = _regBus().read(hwAddr); // just call the immediate version
}

void HwAccess::postDmaRead  (unsigned int func, Cosmos::ArrayOfInt &arr)
{
    RegisterBus::RegException regE;
    unsigned int hwAddr(_checkAccess(func, regE)); 
    if (regE) {
		std::stringstream detail;
		detail<<"RegAddr: 0x"<<std::hex<<func<<std::dec;
		COSMOS_THROW(Cosmos::RuntimeError, 
					 "HwAccess::postDmaRead() not supported on RegisterExceptions", detail.str());
	}
	_regBus().dmaRead(hwAddr, arr); // just call the immediate version
}

void HwAccess::initPostRead(int reservedWordCount)
{
    _postReadEnabled = true; // Allow calls to postRead
    _rdRslts.reserve(reservedWordCount);

    for(int i(_rdRslts.size()); i > 0; --i) // Clear unused entries without memory release
	_rdRslts.pop_back();
}

bool HwAccess::isProcessed() const
{
    return true; // already read it immediately in postRead
}

unsigned int HwAccess::retrieveRead(int id)
{
    _postReadEnabled = false; // Force a call to initPostRead before next postRead
    if ((id >= 0) && (id < (int)_rdRslts.size()))
	return _rdRslts[id];

    COSMOS_THROW(Cosmos::RuntimeError, 
		 "HwAccess::retrieveRead() out of bounds id", "");
}

//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
DmaScatterBuffer::DmaScatterBuffer(Register &reg, unsigned int sz):
	Register(reg), _tbl(sz), _ownerBus(0), _used(0)
{
}

void DmaScatterBuffer::verifyBus(Core::RegisterBus &execBus) const
{
	if (_ownerBus && (_ownerBus != &execBus))
		COSMOS_THROW(Cosmos::RuntimeError, 
					 "DmaScatterBuffer Mixed RegBus usage detected", 
					 ("OwnerBus: "+_ownerBus->getName()+", ExecutionBus: "+execBus.getName()));
}

void DmaScatterBuffer::setRegisterBus(Core::RegisterBus &execBus)
{
	if (!_ownerBus) {
		_ownerBus = &execBus;
		_setBus(execBus);
	}
	else if (_ownerBus->isEquivRegBus(execBus)) // See if busses are "equivalent"
	        _setBus(execBus);
	else
		COSMOS_THROW(Cosmos::RuntimeError, 
					 "DmaScatterBuffer Mixed RegBus usage detected", 
					 ("OwnerBus: "+_ownerBus->getName()+", ExecutionBus: "+execBus.getName()));
}

void DmaScatterBuffer::setResource(const Core::Resource &rsrc)
{
	if (_checkBus(rsrc)) {
		if (!_ownerBus) _ownerBus = &_regBus();
		else if (!_ownerBus->isEquivRegBus(_regBus())) // See if busses are "equivalent"
			COSMOS_THROW(Cosmos::RuntimeError, 
						 "DmaScatterBuffer Mixed RegBus usage detected", 
						 ("OwnerBus: "+_ownerBus->getName()+", AccessBus: "+_regBus().getName()));
	}
	_regBus().setResource(rsrc, *this);
}

void DmaScatterBuffer::clear()
{
	_tbl.clear();
	_used = 0;
	_ownerBus = 0;
}

void DmaScatterBuffer::reserve(int rSize)
{
	if (rSize > _tbl.size())
		_tbl.resize(rSize);
}

void DmaScatterBuffer::_checkSize(int needed)
{
	if (!_ownerBus) _ownerBus = &_regBus();
	else if (_ownerBus != &_regBus())
		COSMOS_THROW(Cosmos::RuntimeError, 
					 "DmaScatterBuffer Mixed RegBus usage detected", 
					 ("OwnerBus: "+_ownerBus->getName()+", AccessBus: "+_regBus().getName()));

	if (_used+needed > capacity()) {
		int newSize = capacity();
		if      (newSize <   64) newSize  = 128;
		else if (newSize < 1024) newSize *= 2;
		else                     newSize += 1024;
		if (newSize < _used+needed)
			newSize = _used + needed + 128;
		reserve(newSize);
	}
}

//-----------------------------------------------------------------------------
void DmaScatterBuffer::write(unsigned int func, unsigned int val)
{
	RegisterBus::RegException regE;
	unsigned int hwAddr(_calcHwAddr(func, regE)); 
	if (regE) regE->write(*this, val);
	else {
		_checkSize(1);
		_regBus().formatScatterData(_tbl[_used++], hwAddr, val);
	}
}

void DmaScatterBuffer::write64(unsigned int func, Cosmos::ulong64 val)
{
	RegisterBus::RegException regE;
	unsigned int hwAddr(_calcHwAddr(func, regE)); 
	if (regE) regE->write64(*this, val);
	else {
		union {
			Cosmos::ulong64 whole;
			unsigned int dword[2];
		} splitter;
		splitter.whole = val;
		_checkSize(2);
		_regBus().formatScatterData(_tbl[_used++], hwAddr, splitter.dword[0]);
		_regBus().formatScatterData(_tbl[_used++], hwAddr, splitter.dword[1]);
	}
}

void DmaScatterBuffer::dmaWrite(unsigned int func, const Cosmos::ConstArrayOfInt &arr)
{
	RegisterBus::RegException regE;
	unsigned int hwAddr(_calcHwAddr(func, regE)); 
	if (regE) regE->dmaWrite(*this, arr);
	else {
		_checkSize(arr.size());
		for(int i(0); i < arr.size(); ++i)
			_regBus().formatScatterData(_tbl[_used++], hwAddr, arr[i]);
	}
}

void DmaScatterBuffer::dmaScatter(const Core::ConstDmaScatterArray &arr)
{
	_checkSize(arr.size()); // Assume given proper format.
	for(int i(0); i < arr.size(); )
		_tbl[_used++] = arr[i++];
}

void DmaScatterBuffer::dmaScatter(const DmaScatterBuffer &buf)
{
	if (&buf == this)
		COSMOS_THROW(Cosmos::RuntimeError, 
					 "DmaScatterBuffer::dmaScatter() recursive inclusion detected", "");

	Register::dmaScatter(buf);	// Pass thru for conversion to DmaScatterArray.
}

void DmaScatterBuffer::postDmaScatter(const Core::ConstDmaScatterArray &arr)
{
    dmaScatter(arr); // just call the immediate version
}

void DmaScatterBuffer::postDmaScatter(const DmaScatterBuffer &sbuf)
{
    if (&sbuf == this)
	COSMOS_THROW(Cosmos::RuntimeError, 
		     "DmaScatterBuffer::postDmaScatter() recursive inclusion detected", "");

    dmaScatter(sbuf); // just call the immediate version
}

void DmaScatterBuffer::postDmaWrite(unsigned int func, const Cosmos::ConstArrayOfInt &wdata)
{
    dmaWrite(func, wdata); // just call the immediate version
}

void DmaScatterBuffer::memBlkWrite(unsigned int baseOffs, const Cosmos::ConstArrayOfInt &wdata)
{
    RegisterBus::RegException regE;
	unsigned int baseAddr(_calcHwAddr(baseOffs, regE)); 
    if (regE) {
		std::stringstream detail;
		detail<<"BaseOffs: 0x"<<std::hex<<baseOffs<<std::dec;
		COSMOS_THROW(Cosmos::RuntimeError, 
					 "Register::memBlkWrite() not supported on RegisterExceptions", detail.str());
    }
	_checkSize(wdata.size());
	for(int i(0); i < wdata.size(); ++i)
		_regBus().formatScatterData(_tbl[_used++], baseAddr+(i*4), wdata[i]);
}

void DmaScatterBuffer::postMemBlkWrite(unsigned int baseOffs, const Cosmos::ConstArrayOfInt &wdata)
{
	memBlkWrite(baseOffs, wdata); // just call the immediate version
}

//-----------------------------------------------------------------------------
unsigned int DmaScatterBuffer::read(unsigned int func)
{
	std::stringstream detail;
	detail<<"RegAddr: 0x"<<std::hex<<func<<std::dec;
	COSMOS_THROW(Cosmos::RuntimeError, 
				 "DmaScatterBuffer::read() illegal operation", detail.str());
}

Cosmos::ulong64 DmaScatterBuffer::read64(unsigned int func)
{
	std::stringstream detail;
	detail<<"RegAddr: 0x"<<std::hex<<func<<std::dec;
	COSMOS_THROW(Cosmos::RuntimeError, 
				 "DmaScatterBuffer::read64() illegal operation", detail.str());
}

void DmaScatterBuffer::dmaRead(unsigned int func, Cosmos::ArrayOfInt&)
{
	std::stringstream detail;
	detail<<"RegAddr: 0x"<<std::hex<<func<<std::dec;
	COSMOS_THROW(Cosmos::RuntimeError, 
				 "DmaScatterBuffer::dmaRead() illegal operation", detail.str());
}

Core::HwStatus::TagPtr DmaScatterBuffer::getTag(unsigned int)
{
	COSMOS_THROW(Cosmos::RuntimeError, 
				 "DmaScatterBuffer::getTag() illegal operation", "");
}

void DmaScatterBuffer::waitForTag(Core::HwStatus::TagPtr tag)
{
	COSMOS_THROW(Cosmos::RuntimeError, 
				 "DmaScatterBuffer::waitForTag() illegal operation", "");
}

int DmaScatterBuffer::postRead(unsigned int func)
{
	std::stringstream detail;
	detail<<"RegAddr: 0x"<<std::hex<<func<<std::dec;
	COSMOS_THROW(Cosmos::RuntimeError, 
				 "DmaScatterBuffer::postRead() illegal operation", detail.str());
}

void DmaScatterBuffer::postRead(unsigned int func, unsigned int &val)
{
	std::stringstream detail;
	detail<<"RegAddr: 0x"<<std::hex<<func<<std::dec;
	COSMOS_THROW(Cosmos::RuntimeError, 
				 "DmaScatterBuffer::postRead() illegal operation", detail.str());
}

void DmaScatterBuffer::postDmaRead(unsigned int func, Cosmos::ArrayOfInt&)
{
	std::stringstream detail;
	detail<<"RegAddr: 0x"<<std::hex<<func<<std::dec;
	COSMOS_THROW(Cosmos::RuntimeError, 
				 "DmaScatterBuffer::postDmaRead() illegal operation", detail.str());
}

void DmaScatterBuffer::memBlkRead(unsigned int baseOffs, Cosmos::ArrayOfInt&)
{
	std::stringstream detail;
	detail<<"BaseOffs: 0x"<<std::hex<<baseOffs<<std::dec;
	COSMOS_THROW(Cosmos::RuntimeError, 
				 "DmaScatterBuffer::memBlkRead() illegal operation", detail.str());
}

void DmaScatterBuffer::postMemBlkRead(unsigned int baseOffs, Cosmos::ArrayOfInt&)
{
	std::stringstream detail;
	detail<<"BaseOffs: 0x"<<std::hex<<baseOffs<<std::dec;
	COSMOS_THROW(Cosmos::RuntimeError, 
				 "DmaScatterBuffer::postMemBlkRead() illegal operation", detail.str());
}

void DmaScatterBuffer::initPostRead(int reservedWordCount)
{
	COSMOS_THROW(Cosmos::RuntimeError, 
				 "DmaScatterBuffer::initPostRead() illegal operation", "");
}

bool DmaScatterBuffer::isProcessed() const
{
	COSMOS_THROW(Cosmos::RuntimeError, 
				 "DmaScatterBuffer::isProcessed() illegal operation", "");
}

unsigned int DmaScatterBuffer::retrieveRead(int id)
{
	COSMOS_THROW(Cosmos::RuntimeError, 
				 "DmaScatterBuffer::retrieveRead() illegal operation", "");
}

//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
DmaAccessBuffer::DmaAccessBuffer(Register &reg, unsigned int sz):
    Register(reg), _tbl(sz), _ownerBus(0), _requestedRds(0), _requestedIndRds(0), _used(0), _opFlags(fastMode), _processed(false)
{
}

void DmaAccessBuffer::clrFastMode()
{
  _opFlags &= ~fastMode;
}

void DmaAccessBuffer::clear()
{
	_ownerBus = 0;
	_tbl.clear();
	_rdRslts.clear();
	_requestedRds=0;
	_requestedIndRds=0;
	_used = 0;
	_opFlags = 0;
	_processed= false;
}

void DmaAccessBuffer::reserve(int rSize)
{
	if (rSize > _tbl.size())
		_tbl.resize(rSize);
}

void DmaAccessBuffer::setRegisterBus(Core::RegisterBus &execBus)
{
	if (!_ownerBus) {
		_ownerBus = &execBus;
		_setBus(execBus);
	}
	else if (_ownerBus->isEquivRegBus(execBus)) // See if busses are "equivalent"
	        _setBus(execBus);
	else
		COSMOS_THROW(Cosmos::RuntimeError, 
					 "DmaAccessBuffer Mixed RegBus usage detected", 
					 ("OwnerBus: "+_ownerBus->getName()+", ExecutionBus: "+execBus.getName()));
}

void DmaAccessBuffer::setResource(const Core::Resource &rsrc)
{
	if (_checkBus(rsrc)) {
		if (!_ownerBus) _ownerBus = &_regBus();
		else if (!_ownerBus->isEquivRegBus(_regBus())) // See if busses are "equivalent"
			COSMOS_THROW(Cosmos::RuntimeError, 
						 "DmaAccessBuffer Mixed RegBus usage detected", 
						 ("OwnerBus: "+_ownerBus->getName()+", AccessBus: "+_regBus().getName()));
	}
	_regBus().setResource(rsrc, *this);
}

void DmaAccessBuffer::_checkSize(int needed)
{
	if (_used+needed > capacity()) {
		int newSize = capacity();
		if      (newSize <   64) newSize  = 128;
		else if (newSize < 1024) newSize *= 2;
		else                     newSize += 1024;
		if (newSize < _used+needed)
			newSize = _used + needed + 128;
		reserve(newSize);
	}
}

//-----------------------------------------------------------------------------
void DmaAccessBuffer::write(unsigned int func, unsigned int val)
{
	_opFlags |= RegWrOp;
	RegisterBus::RegException regE;
	unsigned int hwAddr(_calcHwAddr(func, regE)); 
	if (regE) regE->write(*this, val);
	else {
		_checkSize(1);
		hwAddr = _regBus().formatDmaBufferAddr(hwAddr);
		DmaScatterData &elem(_tbl[_used++].sData);
		elem.hw.addr = hwAddr | AccessTypeRegWr;
		elem.hw.data = val;
	}
}

void DmaAccessBuffer::write64(unsigned int func, Cosmos::ulong64 val)
{
	_opFlags |= RegWrOp;
	RegisterBus::RegException regE;
	unsigned int hwAddr(_calcHwAddr(func, regE)); 
	if (regE) regE->write64(*this, val);
	else {
		_checkSize(2);
		hwAddr = _regBus().formatDmaBufferAddr(hwAddr);
		DmaScatterData &elem1(_tbl[_used++].sData);
		DmaScatterData &elem2(_tbl[_used++].sData);
		elem1.hw.addr = elem2.hw.addr = hwAddr | AccessTypeRegWr;
		union {
			Cosmos::ulong64 whole;
			unsigned int dword[2];
		} splitter;
		splitter.whole = val;
		elem1.hw.data = splitter.dword[0];
		elem2.hw.data = splitter.dword[1];
	}
}

void DmaAccessBuffer::dmaWrite(unsigned int func, const Cosmos::ConstArrayOfInt &arr)
{
	_opFlags |= DmaWrOp;
	RegisterBus::RegException regE;
	unsigned int hwAddr(_calcHwAddr(func, regE));
	if (regE) regE->dmaWrite(*this, arr);
	else {
		// Perform a sanity check for our implementation of the serialization process.
		_regBus().serializeDmaBufferAccess(AccessTypeRegWr, arr.size(), size());

		_checkSize(arr.size());
		hwAddr = _regBus().formatDmaBufferAddr(hwAddr);
		for(int i(0); i < arr.size(); ++i) {
			DmaScatterData &elem(_tbl[_used++].sData);
			elem.hw.addr = hwAddr | AccessTypeRegWr;
			elem.hw.data = arr[i];
		}
	}
}

void DmaAccessBuffer::memBlkWrite(unsigned int baseOffs, const Cosmos::ConstArrayOfInt &arr)
{
	_opFlags |= DmaWrOp;
	RegisterBus::RegException regE;
	unsigned int baseAddr(_calcHwAddr(baseOffs, regE));
	if (regE) {
		std::stringstream detail;
		detail<<"BaseOffs: 0x"<<std::hex<<baseOffs<<std::dec;
		COSMOS_THROW(Cosmos::RuntimeError, 
					 "DmaAccessBuffer::memBlkWrite() not supported on RegisterExceptions", detail.str());
	}

	// Perform a sanity check for our implementation of the serialization process.
	_regBus().serializeDmaBufferAccess(AccessTypeRegWr, arr.size(), size());

	_checkSize(arr.size());
	baseAddr = _regBus().formatDmaBufferAddr(baseAddr);
	for(int i(0); i < arr.size(); ++i, baseAddr+=4) {
		DmaScatterData &elem(_tbl[_used++].sData);
		elem.hw.addr = baseAddr | AccessTypeRegWr;
		elem.hw.data = arr[i];
	}
}

void DmaAccessBuffer::dmaScatter(const Core::ConstDmaScatterArray &arr)
{
	_opFlags |= DmaWrOp;
	// Perform a sanity check for our implementation of the serialization process.
	_regBus().serializeDmaBufferAccess(AccessTypeRegWr, arr.size(), size());

	_checkSize(arr.size());
	for(int i(0); i < arr.size(); ++i) {
		unsigned int hwAddr, sData;
		_regBus().extractScatterData(arr[i], hwAddr, sData);
		hwAddr = _regBus().formatDmaBufferAddr(hwAddr);
		DmaScatterData &elem(_tbl[_used++].sData);
		elem.hw.addr = hwAddr | AccessTypeRegWr;
		elem.hw.data = sData;
	}
}

//-----------------------------------------------------------------------------
void DmaAccessBuffer::postDmaScatter(const Core::ConstDmaScatterArray &arr)
{
	_opFlags |= DmaWrOp;
	if (_regBus().serializeDmaBufferAccess(AccessTypeDmaSc, arr.size(), size()))
		dmaScatter(arr); // Serialize if required.
	else {
		_checkSize(2);
		DmaScatterData &elem(_tbl[_used++].sData);
		elem.hw.addr = AccessTypeDmaSc;
		elem.hw.data = arr.size();
		_tbl[_used++].sDma = arr.getBuffer(); // Reference the underlying buffer.
	}
}

void DmaAccessBuffer::postDmaScatter(const DmaScatterBuffer &sbuf)
{
	_opFlags |= DmaWrOp;
	if (_regBus().serializeDmaBufferAccess(AccessTypeDmaSc, sbuf.size(), size())) {
		const ConstDmaScatterArray tbl(sbuf.rawTable().getBuffer(), sbuf.size(), false);
		dmaScatter(tbl); // Pass-thru properly sized table.
	}
	else {
		_checkSize(2);
		DmaScatterData &elem(_tbl[_used++].sData);
		elem.hw.addr = AccessTypeDmaSc;
		elem.hw.data = sbuf.size();
		_tbl[_used++].sDma = sbuf.rawTable().getBuffer(); // Reference the underlying buffer.
	}
}

void DmaAccessBuffer::postDmaWrite(unsigned int func, const Cosmos::ConstArrayOfInt &wdata)
{
	_opFlags |= DmaWrOp;
	RegisterBus::RegException regE;
	unsigned int hwAddr(_calcHwAddr(func, regE));
	if (regE) regE->dmaWrite(*this, wdata);
	else if (_regBus().serializeDmaBufferAccess(AccessTypeDmaWr, wdata.size(), size()))
		dmaWrite(func, wdata); // Serialize if required.
	else {
		_checkSize(2);
		hwAddr = _regBus().formatDmaBufferAddr(hwAddr);
		DmaScatterData &elem(_tbl[_used++].sData);
		elem.hw.addr = hwAddr | AccessTypeDmaWr;
		elem.hw.data = wdata.size();
		_tbl[_used++].wDma = wdata.getBuffer(); // Reference the underlying buffer.
	}
}

void DmaAccessBuffer::postDmaRead(unsigned int func, Cosmos::ArrayOfInt &rdata)
{
	_opFlags |= DmaRdOp;
	RegisterBus::RegException regE;
	unsigned int hwAddr(_calcHwAddr(func, regE));
	if (regE) {
		std::stringstream detail;
		detail<<"RegAddr: 0x"<<std::hex<<func<<std::dec;
		COSMOS_THROW(Cosmos::RuntimeError, 
					 "DmaAccessBuffer::postDmaRead() not supported on RegisterExceptions", detail.str());
	}
	if (_regBus().serializeDmaBufferAccess(AccessTypeDmaRd, rdata.size(), size())) {
		for(int i(0); i < rdata.size(); ++i)  // Serialize if required.
			postRead(func, *((unsigned int*)&rdata[i]));
	}
	else {
		_checkSize(2);
		hwAddr = _regBus().formatDmaBufferAddr(hwAddr);
		DmaScatterData &elem(_tbl[_used++].sData);
		elem.hw.addr = hwAddr | AccessTypeDmaRd;
		elem.hw.data = rdata.size();
		_tbl[_used++].rDma = rdata.getBuffer(); // Reference the underlying buffer.
	}
}

void DmaAccessBuffer::postMemBlkWrite(unsigned int baseOffs, const Cosmos::ConstArrayOfInt &wdata)
{
	_opFlags |= DmaWrOp;
	RegisterBus::RegException regE;
	unsigned int baseAddr(_calcHwAddr(baseOffs, regE));
	if (regE) {
		std::stringstream detail;
		detail<<"BaseOffs: 0x"<<std::hex<<baseOffs<<std::dec;
		COSMOS_THROW(Cosmos::RuntimeError, 
					 "DmaAccessBuffer::postMemBlkWrite() not supported on RegisterExceptions", detail.str());
	}
	if (_regBus().serializeDmaBufferAccess(AccessTypeMemWr, wdata.size(), size()))
		memBlkWrite(baseOffs, wdata); // Serialize if required.
	else {
		_checkSize(2);
		baseAddr = _regBus().formatDmaBufferAddr(baseAddr);
		DmaScatterData &elem(_tbl[_used++].sData);
		elem.hw.addr = baseAddr | AccessTypeMemWr;
		elem.hw.data = wdata.size();
		_tbl[_used++].wDma = wdata.getBuffer(); // Reference the underlying buffer.
	}
}

void DmaAccessBuffer::postMemBlkRead(unsigned int baseOffs, Cosmos::ArrayOfInt &rdata)
{
	_opFlags |= DmaRdOp;
	RegisterBus::RegException regE;
	unsigned int baseAddr(_calcHwAddr(baseOffs, regE));
	if (regE) {
		std::stringstream detail;
		detail<<"BaseOffs: 0x"<<std::hex<<baseOffs<<std::dec;
		COSMOS_THROW(Cosmos::RuntimeError, 
					 "DmaAccessBuffer::postMemBlkRead() not supported on RegisterExceptions", detail.str());
	}
	if (_regBus().serializeDmaBufferAccess(AccessTypeMemRd, rdata.size(), size())) {
		for(int i(0); i < rdata.size(); ++i)  // Serialize if required.
			postRead(baseAddr+(i*4), *((unsigned int*)&rdata[i]));
	}
	else {
		_checkSize(2);
		baseAddr = _regBus().formatDmaBufferAddr(baseAddr);
		DmaScatterData &elem(_tbl[_used++].sData);
		elem.hw.addr = baseAddr | AccessTypeMemRd;
		elem.hw.data = rdata.size();
		_tbl[_used++].rDma = rdata.getBuffer(); // Reference the underlying buffer.
	}
}

void DmaAccessBuffer::estDmaRate(unsigned int rate)
{
	_checkSize(1);
	DmaScatterData &elem(_tbl[_used++].sData);
	elem.hw.addr = AccessTypeXfrRt;
	elem.hw.data = rate;
}

int DmaAccessBuffer::postRead(unsigned int func)
{
	_opFlags |= RegRdOp;
	RegisterBus::RegException regE;
	unsigned int hwAddr(_calcHwAddr(func, regE));
	if (regE) {
		std::stringstream detail;
		detail<<"RegAddr: 0x"<<std::hex<<func<<std::dec;
		COSMOS_THROW(Cosmos::RuntimeError, 
					 "DmaAccessBuffer::postRead() not supported on RegisterExceptions", detail.str());
	}
	_checkSize(1);
	hwAddr = _regBus().formatDmaBufferAddr(hwAddr);
	DmaScatterData &elem(_tbl[_used++].sData);
	elem.hw.addr = hwAddr | AccessTypeRegRd;
	elem.hw.data = _requestedRds++; // Data is index into result array.
	return elem.hw.data;			// Return index for retrieval
}

void DmaAccessBuffer::postRead(unsigned int func, unsigned int &val)
{
	_opFlags |= RegRdOp;
	RegisterBus::RegException regE;
	unsigned int hwAddr(_calcHwAddr(func, regE));
	if (regE) {
		std::stringstream detail;
		detail<<"RegAddr: 0x"<<std::hex<<func<<std::dec;
		COSMOS_THROW(Cosmos::RuntimeError, 
					 "DmaAccessBuffer::postRead() not supported on RegisterExceptions", detail.str());
	}
	_checkSize(2);
	hwAddr = _regBus().formatDmaBufferAddr(hwAddr);
	DmaScatterData &elem(_tbl[_used++].sData);
	elem.hw.addr = hwAddr | AccessTypeIndRd;
	elem.hw.data = 1;
	_tbl[_used++].rDma = (int*)&val;
	_requestedIndRds++; // Need count to determine if we should emulate reads
}

void DmaAccessBuffer::initPostRead(int reservedWordCount)
{
    _requestedRds=0;
    _requestedIndRds=0;
    _rdRslts.clear();
}

unsigned int DmaAccessBuffer::retrieveRead(int id)
{
    if ((id >= 0) && (id < _rdRslts.size()))
		return _rdRslts[id];

	if (!_processed)
		COSMOS_THROW(Cosmos::RuntimeError, 
					 "DmaAccessBuffer::retrieveRead() illegal access before processing", "");

	COSMOS_THROW(Cosmos::RuntimeError, 
				 "DmaAccessBuffer::retrieveRead() out of bounds id", "");
}

void DmaAccessBuffer::displayStructure(std::ostream &ostr) const
{
	ostr<<"DmaAccessBuffer:"<<this<<" size="<<size()<<" localized reads:"<<_requestedRds+_requestedIndRds<<" Bus="<<_regBus().getName();
	for(int i(0); i < size(); ++i) {
		const DmaScatterData &elem(_tbl[i].sData);
		unsigned int tcode = elem.hw.addr &  AccessTypeFMask;
		unsigned int hwadd = elem.hw.addr & ~AccessTypeFMask;
		ostr<<"\n "<<std::setw(3)<<i<<"="<<std::hex;
		if      (tcode == AccessTypeRegWr) ostr<<"wreg "<<_regBus().extractDmaBufferAddr(hwadd)<<", "<<elem.hw.data;
		else if (tcode == AccessTypeRegRd) ostr<<"rreg "<<_regBus().extractDmaBufferAddr(hwadd)<<" Buffered";
		else if (tcode == AccessTypeXfrRt) ostr<<"XFrRateCode "<<elem.hw.data;
		else if (tcode == AccessTypeSqITm) ostr<<"DSeqInitTim T"<<hwadd<<", "<<elem.hw.data;
		else if (tcode == AccessTypeSqWTm) ostr<<"DSeqWaitTim T"<<hwadd;
		else {
			if (++i >= size()) {
			    ostr<<"Corruptted Buffer***";
			    break;
			}
			const BufferedAccessData &data(_tbl[i]);
			if      (tcode == AccessTypeIndRd) ostr<<"rreg "<<_regBus().extractDmaBufferAddr(hwadd)<<" Indirect="<<data.rDma;
			else if (tcode == AccessTypeDmaSc) ostr<<"dmaScat  Buffer="<<data.sDma<<", items="<<std::dec<<elem.hw.data<<" bytes "<<(elem.hw.data*sizeof(DmaScatterData))<<std::hex;
			else if (tcode == AccessTypeDmaWr) ostr<<"dmaWr "<<_regBus().extractDmaBufferAddr(hwadd)<<" Buffer="<<data.wDma<<", words="<<std::dec<<elem.hw.data<<" bytes "<<(elem.hw.data*sizeof(int))<<std::hex;
			else if (tcode == AccessTypeDmaRd) ostr<<"dmaRd "<<_regBus().extractDmaBufferAddr(hwadd)<<" Buffer="<<data.rDma<<", words="<<std::dec<<elem.hw.data<<" bytes "<<(elem.hw.data*sizeof(int))<<std::hex;
			else if (tcode == AccessTypeMemWr) ostr<<"blkWr "<<_regBus().extractDmaBufferAddr(hwadd)<<" Buffer="<<data.wDma<<", words="<<std::dec<<elem.hw.data<<" bytes "<<(elem.hw.data*sizeof(int))<<std::hex;
			else if (tcode == AccessTypeMemRd) ostr<<"blkRd "<<_regBus().extractDmaBufferAddr(hwadd)<<" Buffer="<<data.rDma<<", words="<<std::dec<<elem.hw.data<<" bytes "<<(elem.hw.data*sizeof(int))<<std::hex;
			else if (tcode == AccessTypeSqWTg) ostr<<"DSeqWaitTag ";
			else  ostr<<"**** Unknown code ****";
		}
	}
	ostr<<std::dec<<std::endl;
}

//-----------------------------------------------------------------------------
Core::HwStatus::TagPtr DmaAccessBuffer::triggerDma()
{
	_rdRslts.resize(_requestedRds);
	_regBus().dmaAccess(*this, _rdRslts);
	_processed = true; // For now, the trigger operation includes processing. This is not manditory.
	return _regBus().getTag(0);
}

void DmaAccessBuffer::doDma()
{
    _rdRslts.resize(_requestedRds);

    // loop to recover from dma interrupt
    long long TryLimit = 3;
    for (int tryCount(TryLimit); tryCount > 0; ) {
        try {
            _regBus().dmaAccess(*this, _rdRslts);
            tryCount = 0; // Good dma, terminate try loop.
        }
        catch (LTXC::Cosmos::DmaInterrupt &err) {
            if (--tryCount <= 0) {
                err.prependDetail("DmaInterupt retried "+std::to_string(TryLimit)+" times", true);
                throw err;
            }
        }
        Cosmos::BaseException::clearException();
    }
    
    _processed = true;
}

Core::HwStatus::TagPtr DmaAccessBuffer::getTag(unsigned int udly)
{
	COSMOS_THROW(Cosmos::RuntimeError, 
				 "DmaAccessBuffer::getTag() not supported", "");
}

void DmaAccessBuffer::waitForTag(Core::HwStatus::TagPtr tag)
{
	COSMOS_THROW(Cosmos::RuntimeError, 
				 "DmaAccessBuffer::waitForTag() not supported", "");
}

//-----------------------------------------------------------------------------
unsigned int DmaAccessBuffer::read(unsigned int func)
{
	std::stringstream detail;
	detail<<"RegAddr: 0x"<<std::hex<<func<<std::dec;
	COSMOS_THROW(Cosmos::RuntimeError, 
				 "DmaAccessBuffer::read() illegal operation", detail.str());
}

Cosmos::ulong64 DmaAccessBuffer::read64(unsigned int func)
{
	std::stringstream detail;
	detail<<"RegAddr: 0x"<<std::hex<<func<<std::dec;
	COSMOS_THROW(Cosmos::RuntimeError, 
				 "DmaAccessBuffer::read64() illegal operation", detail.str());
}

void DmaAccessBuffer::dmaRead(unsigned int func, Cosmos::ArrayOfInt&)
{
	std::stringstream detail;
	detail<<"RegAddr: 0x"<<std::hex<<func<<std::dec;
	COSMOS_THROW(Cosmos::RuntimeError, 
				 "DmaAccessBuffer::dmaRead() illegal operation", detail.str());
}

void DmaAccessBuffer::memBlkRead(unsigned int baseOffs, Cosmos::ArrayOfInt&)
{
	std::stringstream detail;
	detail<<"BaseOffs: 0x"<<std::hex<<baseOffs<<std::dec;
	COSMOS_THROW(Cosmos::RuntimeError, 
				 "DmaAccessBuffer::memBlkRead() illegal operation", detail.str());
}
