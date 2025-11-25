/*************************************************************************\    
* (c) Copyright 2010-2012 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
#include "QfviBurstReader.h" // 1st include to assure can compile standalone.
#include "testerbus/hwaccess/HWContext.h"

#include "registers/QFVI.h"

using namespace LTXC;
using Phoenix::QfviRegisterBus;

namespace {
}

//---------------------------------------------------
QfviRegisterBus::QfviRegisterBus()
{
}

QfviRegisterBus::~QfviRegisterBus()
{
}

void QfviRegisterBus::dmaRead(unsigned int hwaddr, Cosmos::ArrayOfInt &arr)
{
	RegisterBus::RegException regExcep;
	Core::HwAccess reg;
	Core::DmaAccessBuffer dmaBuff(reg); // Accumulate DMA operations in access buffer
	dmaBuff.setRegisterBus(*this); // Establish as the parent bus for equivalency testing
	using namespace PHX_QFVI::BIG;
	if ((hwaddr & ~(0x103 * 4)) == mapToHw(QFVI::QFVI_FIFO_1, regExcep, dmaBuff, false)) {
		dmaBuff.setRegisterBus(tracedSelf());
		unsigned int baddr(((hwaddr / 4) & 0x1ff) +4);
		unsigned int burstCnt = (arr.size() * 2);
		dmaBuff.write(baddr, burstCnt); // QFVI Per channel BurstCount (why per channel??)
		burstRead(dmaBuff, hwaddr, arr); // Have CPIx BigBus Mapper do the CPIx specific items and trigger the DMA.
	}
	else 
		CPIxRegisterMapper::BigRemapper::dmaRead(hwaddr, arr); // Use the standard method (slow) for non-burstable registers
}

//---------------------------------------------------
