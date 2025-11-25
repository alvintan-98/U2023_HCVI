/*************************************************************************\    
* (c) Copyright 2010-2012 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
#include "QtmpBurstReader.h" // 1st include to assure can compile standalone.
#include "testerbus/hwaccess/HWContext.h"

#include "registers/QTMP.h"

using namespace LTXC;
using Phoenix::QtmpRegisterBus;

//---------------------------------------------------
QtmpRegisterBus::QtmpRegisterBus()
{
}

QtmpRegisterBus::~QtmpRegisterBus()
{
}

void QtmpRegisterBus::dmaRead(unsigned int hwaddr, Cosmos::ArrayOfInt &arr)
{
	RegisterBus::RegException regExcep;
	Core::HwAccess reg;
	using namespace PHX_QTMP::BIG::QTMP;
	Core::DmaAccessBuffer dmaBuff(reg); // Accumulate DMA operations in access buffer
	dmaBuff.setRegisterBus(*this); // Establish as the parent bus for equivalency testing
	if (hwaddr == mapToHw(TUMEMDATA_0, regExcep, dmaBuff, false) || 
		hwaddr == mapToHw(TUMEMDATA_2, regExcep, dmaBuff, false)) {

		dmaBuff.setRegisterBus(tracedSelf());
		unsigned int burstCnt = (arr.size() * 2) -1; // Xseries BI count is always -1.
		dmaBuff.write(QTMU_BD_BCNT_L, burstCnt & 0xFFFF); // Burst count on HSB instruments
		dmaBuff.write(QTMU_BD_BCNT_H, (burstCnt >> 16) & 0xFF);

		burstRead(dmaBuff, hwaddr, arr); // Have CPIx BigBus Mapper do the CPIx specific items and trigger the DMA.
	}
	else
		CPIxRegisterMapper::BigRemapper::dmaRead(hwaddr, arr); // Use the standard method (slow) for non-burstable registers
}

//---------------------------------------------------
