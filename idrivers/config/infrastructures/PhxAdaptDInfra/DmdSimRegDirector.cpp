/*************************************************************************\    
* (c) Copyright 2012-2012 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
#include "DmdSimRegDirector.h" // Assure can compile standalone

using namespace LTXC;
using Phoenix::DmdSimRegDirector;

//-------------------------------------------------------------------------
DmdSimRegDirector::DmdSimRegDirector(Core::PciDevice &p, Diamond::DmdSimRegMapper &m):
	DmdRegisterDirector(p), _simMapper(m)
{
	unsigned int memSize(_simMapper.getMemSize());
	if (!memSize) _memMap = 0;
	else _memMap = new unsigned char [memSize]();
}

DmdSimRegDirector::~DmdSimRegDirector()
{
}

void DmdSimRegDirector::assignRsrcId(const Core::ResourceId &rid)
{
	bool firstRun(!_rsrcId);
	DmdRegisterDirector::assignRsrcId(rid);
	if (firstRun) _simMapper.doInit();
}

//---------------------------------------------------------------------------
unsigned int DmdSimRegDirector::mapToHw(unsigned int func, Core::RegisterBus::RegException &e, Core::Register &r, bool b)
{
	return _simMapper.mapToMem(func,r);
}

void DmdSimRegDirector::write(unsigned int hwaddr, unsigned int value)
{
	_simMapper.write(_memMap, hwaddr, value);
}

unsigned int DmdSimRegDirector::read(unsigned int hwaddr)
{
	return _simMapper.read(_memMap, hwaddr);
}

void DmdSimRegDirector::dmaWrite(unsigned int hwaddr, const Cosmos::ConstArrayOfInt &arr)
{
	_simMapper.dmaWr(_memMap, hwaddr, arr);
}

void DmdSimRegDirector::dmaRead(unsigned int hwaddr, Cosmos::ArrayOfInt &arr)
{
	_simMapper.dmaRd(_memMap, hwaddr, arr);
}

void DmdSimRegDirector::memBlkWrite(unsigned int baseAddr, const Cosmos::ConstArrayOfInt &arr)
{
	_simMapper.blkWr(_memMap, baseAddr, arr);
}

void DmdSimRegDirector::memBlkRead(unsigned int baseAddr, Cosmos::ArrayOfInt &arr)
{
	_simMapper.blkRd(_memMap, baseAddr, arr);
}

//------------------------------------------------------------------------------------------------
