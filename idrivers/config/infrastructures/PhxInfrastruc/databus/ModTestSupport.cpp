/*************************************************************************\    
* (c) Copyright 2010-2013 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
#include "ModTestSupport.h" // Assure can compile standalone.

using namespace LTXC;
using Phoenix::TestSupport::ModLfsr16HydCtrlReg;

//-----------------------------------------------------------------------
ModLfsr16HydCtrlReg::ModLfsr16HydCtrlReg(const Core::TestSupport::RegisterObj &dat, 
									 const Core::TestSupport::RegisterObj &csr, unsigned int statMsk):
	_lfsrDat(dat), _lfsrCsr(csr), _statusMsk(statMsk)
{
}

ModLfsr16HydCtrlReg::~ModLfsr16HydCtrlReg()
{
}

unsigned int ModLfsr16HydCtrlReg::nextValue(unsigned int currVal) const
{
        short lsb = (currVal ? 0 : 1);
	lsb ^= (((currVal & 0x0008) == 0) ? 0 : 1); // lfsr[3]
	lsb ^= (((currVal & 0x1000) == 0) ? 0 : 1); // lfsr[12]
	lsb ^= (((currVal & 0x4000) == 0) ? 0 : 1); // lfsr[14]
	lsb ^= (((currVal & 0x8000) == 0) ? 0 : 1); // lfsr[15]
	return ((currVal<<1)+lsb) & 0xFFFF;
}

void ModLfsr16HydCtrlReg::initForTest(Core::Register &reg, unsigned int seed, bool) const
{ // Clear the LFSR error for start of test, the seed has already been written.
	reg.read(_lfsrCsr.getAddr()); // Dummy read to help with "ChipScope" arming for error capture.
	reg.write(_lfsrDat.getAddr(), seed); // Set seed and
	reg.write(_lfsrCsr.getAddr(), _statusMsk); // clear errors for start of test.
}

bool ModLfsr16HydCtrlReg::getErrorStatus(Core::Register &reg) const
{ // Return the pass/fail write data status which has the accumulated result.
        unsigned int statVal = reg.read(_lfsrCsr.getAddr());
	return (statVal & _statusMsk) != 0;
}

//-----------------------------------------------------------------------
