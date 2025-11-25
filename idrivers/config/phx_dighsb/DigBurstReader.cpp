/*************************************************************************\    
* (c) Copyright 2010-2012 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
#include "DigBurstReader.h" // 1st include to assure can compile standalone.
#include "testerbus/hwaccess/HWContext.h"


using namespace LTXC;
using Phoenix::DigHsbRegisterBus;

#ifndef MIN
#define MIN(X,Y) (X < Y) ? X : Y
#endif

namespace {
  static const int HSB_BURST_DATA_1 = 0x104;
  static const int HSB_BURST_DATA_2 = 0x184;
  static const int HSB_BURST_MKR_1 = 0x105;
  static const int HSB_BURST_MKR_2 = 0x185;
  static const int HSB_XCNT_HI = 0x4;
  static const int HSB_XCNT_LO = 0x5;
  static const int HSIO_BSCNT = 0x14;
  static const int HSIO_SD_SDRAM_DATA = 0x17;
}

//---------------------------------------------------
DigHsbRegisterBus::DigHsbRegisterBus()
{
}

DigHsbRegisterBus::~DigHsbRegisterBus()
{
}

void DigHsbRegisterBus::dmaRead(unsigned int hwaddr, Cosmos::ArrayOfInt &arr)
{
	RegisterBus::RegException regExcep;
	Core::HwAccess reg;
	Core::DmaAccessBuffer dmaBuff(reg); // Accumulate DMA operations in access buffer
	dmaBuff.setRegisterBus(*this); // Establish as the parent bus for equivalency testing
	if (hwaddr == mapToHw(HSB_BURST_DATA_1, regExcep, dmaBuff, false) || 
		hwaddr == mapToHw(HSB_BURST_DATA_2, regExcep, dmaBuff, false) || 
		hwaddr == mapToHw(HSB_BURST_MKR_1, regExcep, dmaBuff, false) || 
		hwaddr == mapToHw(HSB_BURST_MKR_2, regExcep, dmaBuff, false)) {

		dmaBuff.setRegisterBus(tracedSelf());
		unsigned int burstCnt = (arr.size() * 2) -1; // Xseries BI count is always -1.
		dmaBuff.write(HSB_XCNT_LO, burstCnt & 0xFFFF); // Burst count on HSB instruments
		dmaBuff.write(HSB_XCNT_HI, (burstCnt >> 16) & 0xFF);

		burstRead(dmaBuff, hwaddr, arr); // Have CPIx BigBus Mapper do the CPIx specific items and trigger the DMA.
	}
	else
		CPIxRegisterMapper::BigRemapper::dmaRead(hwaddr, arr); // Use the standard method (slow) for non-burstable registers
}

//---------------------------------------------------
