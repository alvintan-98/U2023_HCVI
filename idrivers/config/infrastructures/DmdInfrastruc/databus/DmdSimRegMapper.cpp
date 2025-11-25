/*************************************************************************\    
* (c) Copyright 2012-2012 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
#include "DmdSimRegMapper.h" // Assure can compile standalone

using namespace LTXC;
using Diamond::DmdSimRegMapper;

namespace {
	enum { BaseMask = 0x3ffffc }; // Limit to 4Meg

	class NullMapper : public DmdSimRegMapper {
	public:
		NullMapper() {}  // Null Mapper == 0 size.
		~NullMapper() {} 
		int getMemSize() const { return 0; } 
		unsigned int mapToMem(unsigned int, Core::Register&) const { return 0; }
		int getCopyRng(unsigned int, int) const { return 0; }
	private: // Disallow copies of any kind.
		NullMapper(const NullMapper&);
		NullMapper &operator=(const NullMapper&);
	};

	NullMapper _nullMapper;
}

DmdSimRegMapper &DmdSimRegMapper::getNullMapper() { return _nullMapper; }

//-------------------------------------------------------------------------
//-------------------------------------------------------------------------
DmdSimRegMapper::DmdSimRegMapper()
{
}

DmdSimRegMapper::~DmdSimRegMapper()
{
}

void DmdSimRegMapper::doInit()
{
}

//------------------------------------------------------------------------------------------------
void DmdSimRegMapper::write(void *simMem, unsigned int hwaddr, unsigned int value)
{
	if (!simMem) return;
	hwaddr &= BaseMask;
	if ((int)hwaddr < getMemSize())
		*((volatile unsigned int *)(hwaddr + (unsigned char *)simMem)) = value;
}

unsigned int DmdSimRegMapper::read(void *simMem, unsigned int hwaddr)
{
	if (!simMem) return 0;
	hwaddr &= BaseMask;
	if ((int)hwaddr < getMemSize())
		return *((volatile unsigned int *)(hwaddr + (unsigned char *)simMem));
	else 
		return 0;
}

void DmdSimRegMapper::dmaWr(void *simMem, unsigned int hwaddr, const Cosmos::ConstArrayOfInt &arr)
{
	hwaddr &= BaseMask;
	if (((int)hwaddr < getMemSize()) && (arr.size() != 0))
		write(simMem, hwaddr, arr[arr.size()-1]);  // Simply write last value.
}

void DmdSimRegMapper::dmaRd(void *simMem, unsigned int hwaddr, Cosmos::ArrayOfInt &arr)
{
	hwaddr &= BaseMask;
	if (((int)hwaddr >= getMemSize()) || (arr.size() == 0)) return;
	unsigned int rdata(read(simMem, hwaddr));
	for(int i(0); i< arr.size(); ++i)
		arr[i] = rdata; // Copy data to all locations.
}

void DmdSimRegMapper::blkWr(void *simMem, unsigned int baseAddr, const Cosmos::ConstArrayOfInt &arr)
{
	if (arr.size() == 0) return;
	baseAddr &= BaseMask;
	int cpySize(getCopyRng(baseAddr, arr.size()));
	if (!simMem || !cpySize) return;

	int cpyStrt(0);
	if      (cpySize > arr.size()) cpySize = arr.size();
	else if (cpySize < arr.size()) cpyStrt = arr.size() - cpySize;
	memcpy(((unsigned int *)(baseAddr + (unsigned char *)simMem)), &arr[cpyStrt], cpySize*sizeof(int));
}

void DmdSimRegMapper::blkRd(void *simMem, unsigned int baseAddr, Cosmos::ArrayOfInt &arr)
{
	if (arr.size() == 0) return;
	baseAddr &= BaseMask;
	int cpySize(getCopyRng(baseAddr, arr.size()));
	if (!simMem || !cpySize) {
		memset(arr.getBuffer(), 0, arr.size()*sizeof(int));
		return;
	}

	if (cpySize > arr.size()) cpySize = arr.size();
	for(int cpyDest(0); true; ) {
		memcpy(&arr[cpyDest], ((unsigned int *)(baseAddr + (unsigned char *)simMem)), cpySize*sizeof(int));
		cpyDest += cpySize;
		if (cpyDest >= arr.size()) break;
		if (cpyDest+cpySize > arr.size())
			cpySize = arr.size()-cpyDest;
	}
}

//------------------------------------------------------------------------------------------------
