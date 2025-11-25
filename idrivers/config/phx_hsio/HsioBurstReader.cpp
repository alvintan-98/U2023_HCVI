/*************************************************************************\    
* (c) Copyright 2010-2012 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
#include "HsioBurstReader.h" // 1st include to assure can compile standalone.
#include "testerbus/hwaccess/HWContext.h"

#include "registers/HSIO.h"

using namespace LTXC;
using Phoenix::HSIOBigRegisterBus;

#ifndef MIN
#define MIN(X,Y) (X < Y) ? X : Y
#endif

namespace {
  static const int HSB_BURST_DATA_1 = 0x104;
  static const int HSB_BURST_DATA_2 = 0x184;
  static const int HSB_XCNT_HI = 0x4;
  static const int HSB_XCNT_LO = 0x5;
  static const int HSIO_BSCNT = 0x14;
  static const int HSIO_SD_SDRAM_DATA = 0x17;
}

//---------------------------------------------------
//---------------------------------------------------
HSIOBigRegisterBus::HSIOBigRegisterBus()
{
}

HSIOBigRegisterBus::~HSIOBigRegisterBus()
{
}

void HSIOBigRegisterBus::dmaRead(unsigned int hwaddr, Cosmos::ArrayOfInt &arr)
{
	RegisterBus::RegException regExcep;
	Core::HwAccess reg;
	Core::DmaAccessBuffer dmaBuff(reg); // Accumulate DMA operations in access buffer
	dmaBuff.setRegisterBus(*this); // Establish as the parent bus for equivalency testing
	if (hwaddr == mapToHw(HSIO_SD_SDRAM_DATA, regExcep, dmaBuff, false)) {
		using namespace PHX_HSIO::SEG1::CPIX;
		std::vector<Cosmos::ArrayOfInt*> segVec;
		try {
			dmaBuff.setRegisterBus(tracedRef(cpiSegBus()));
			dmaBuff.write(SBUS_CTL, SBUS_CTL_ST_DSQ | SBUS_CTL_ST_DSQ_WE | SBUS_CTL_ST_STP | SBUS_CTL_ST_STP_WE); // Stall the data sequencer and status poller
			dmaBuff.postRead(SBUS_CTL); // Clear the pipe
			unsigned int burstCnt = arr.size() * 2;
			for (int i = 0;i < burstCnt;) {
				int burstSegCount = MIN(burstCnt, 1024); // Instrument only supports 1024 16 bit words at a time
				Cosmos::ArrayOfInt *arrSeg = new Cosmos::ArrayOfInt(&(arr[i/2]), burstSegCount/2, false);
				segVec.push_back(arrSeg); // Keep array segments until DMAis complete

				dmaBuff.setRegisterBus(tracedSelf());
				dmaBuff.write(HSIO_BSCNT, burstSegCount-1); // Set instrument burst size

				dmaBuff.setRegisterBus(tracedRef(cpiSegBus()));
				dmaBuff.write(XBCNT, (burstSegCount-1) | XBCNT_DAT_WE | XBCNT_BURST | XBCNT_BURST_WE); // Set CPIx BURST size and enable BURST in CPIx
				dmaBuff.setRegisterBus(tracedSelf());
				dmaBuff.postDmaRead(hwaddr | 0x2000, *arrSeg); // Perform DMA, packed burst
				dmaBuff.setRegisterBus(tracedRef(cpiSegBus()));
				dmaBuff.write(XBCNT, XBCNT_BURST_WE); // Terminate BURST

				i+= burstSegCount;
			}
			dmaBuff.setRegisterBus(tracedRef(cpiSegBus()));
			dmaBuff.write(SBUS_CTL, SBUS_CTL_ST_DSQ_WE | SBUS_CTL_ST_STP_WE); // Release the data sequencer and status poller
			dmaBuff.setRegisterBus(cpiSegBus()); // Setback to non-traced mode before triggering DMA, we already traced on input call.
			dmaBuff.doDma(); // Perform the DMA
			for (int i = 0;i < segVec.size();i++) { // Delete the array segments now that we are done.
				delete segVec[i];
			}
		}
		catch(...) {				// Assure CPIx burst read is unlocked.
			clearBurstError();
			throw;  // Continue exception.
		}
	}
	else
		CPIxRegisterMapper::BigRemapper::dmaRead(hwaddr, arr); // Use the standard method (slow) for non-burstable registers
}
