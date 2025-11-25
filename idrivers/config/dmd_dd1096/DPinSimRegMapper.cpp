/*************************************************************************\    
* (c) Copyright 2012-2012 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
#include "DPinSimRegMapper.h" // 1st include to assure can compile standalone
#include "DD1096BIModule.h"

#include "device/regsim/DPinSimEntry.h"

using namespace LTXC;
using Diamond::DPinSimRegMapper;

//-------------------------------------------------------------------------
DPinSimRegMapper::DPinSimRegMapper(const Core::InstrumentInfo &i):
	_iInfo(i), _lastPage(0)
{
}

DPinSimRegMapper::~DPinSimRegMapper()
{
}

int DPinSimRegMapper::getMemSize() const 
{
	return 0;  // Private simulator used, default sim has 0 size.
}

unsigned int DPinSimRegMapper::mapToMem(unsigned int hwaddr, Core::Register&) const
{
	return hwaddr & 0x00ffffff; // Mask to legal HW mask (16Meg limit).
}

int DPinSimRegMapper::getCopyRng(unsigned int baseAddr, int reqSize) const
{
	return 0;
}

//-------------------------------------------------------------------------
void DPinSimRegMapper::doInit()
{
	DPinSimEntry::RegisterInstrument(_iInfo);
}

void DPinSimRegMapper::write(void*, unsigned int hwaddr, unsigned int val)
{
	int addr;
	int page(DD1096BIModule::calcLegacyHwAddr(hwaddr, addr));
	if      (page == -1) page = _lastPage;
	else if (page <  -1) _lastPage = page = val;
	DPinSimEntry::writeDPinReg(_iInfo, page, addr, ((const int*)&val), 1);
}

unsigned int DPinSimRegMapper::read(void*, unsigned int hwaddr)
{
	int val = 0;
	int addr;
	int page(DD1096BIModule::calcLegacyHwAddr(hwaddr, addr));
	if      (page == -1) page = _lastPage;
	else if (page <  -1) page = 0;
	DPinSimEntry::readDPinReg(_iInfo, page, addr, &val, 1);
	return val;
}

void DPinSimRegMapper::dmaWr(void*, unsigned int hwaddr, const Cosmos::ConstArrayOfInt &arr)
{
	if (!arr.size()) return;
	int addr;
	int page(DD1096BIModule::calcLegacyHwAddr(hwaddr, addr));
	if      (page == -1) page = _lastPage;
	else if (page <  -1) _lastPage = page = arr[0];
	DPinSimEntry::writeDPinReg(_iInfo, page, addr, arr.getBuffer(), arr.size());
}

void DPinSimRegMapper::dmaRd(void*, unsigned int hwaddr, Cosmos::ArrayOfInt &arr)
{
	if (!arr.size()) return;
	int addr;
	int page(DD1096BIModule::calcLegacyHwAddr(hwaddr, addr));
	if      (page == -1) page = _lastPage;
	else if (page <  -1) page = 0;
	DPinSimEntry::readDPinReg(_iInfo, page, addr, arr.getBuffer(), arr.size());
}

void DPinSimRegMapper::blkWr(void*, unsigned int baseAddr, const Cosmos::ConstArrayOfInt &arr)
{
	if (!arr.size()) return;
	int addr;
	int page(DD1096BIModule::calcLegacyHwAddr(baseAddr, addr));
	if      (page == -1) page = _lastPage;
	else if (page <  -1) _lastPage = page = arr[0];
	DPinSimEntry::writeDPinReg(_iInfo, page, addr, arr.getBuffer(), arr.size());
}

void DPinSimRegMapper::blkRd(void*, unsigned int baseAddr, Cosmos::ArrayOfInt &arr)
{
	if (!arr.size()) return;
	int addr;
	int page(DD1096BIModule::calcLegacyHwAddr(baseAddr, addr));
	if      (page == -1) page = _lastPage;
	else if (page <  -1) page = 0;
	DPinSimEntry::readDPinReg(_iInfo, page, addr, arr.getBuffer(), arr.size());
}

//------------------------------------------------------------------------------------------------
