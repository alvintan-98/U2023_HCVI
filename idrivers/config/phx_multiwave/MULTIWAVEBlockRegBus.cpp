/*************************************************************************\    
* (c) Copyright 2010-2017 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
#include "MULTIWAVEBlockRegBus.h" // 1st include to assure can compile standalone.
#include "phoenixItf_ioctl.h"
#include <linux/ioctl.h>
#include <iomanip>
#include <errno.h>

#include "XDB/Phoenix/derived/registers/MultiWave.h"

using namespace LTXC;
using Phoenix::MULTIWAVEBlockRegBus;

namespace {
	enum {
		ICMEM_MOVE_SMSK = 0x0003ff80, // 256k mod 128 is size range in bytes.
		ICMEM_MOVE_SMIN = 0x00000080, // 128 bytes is min.

		LAST = -1
	};
}
#ifndef DMD_NEW_BURST_MODE
#define DMD_NEW_BURST_MODE = 0x40000000,
#endif

//-------------------------------------------------------------------------
MULTIWAVEBlockRegBus::MULTIWAVEBlockRegBus(Core::PciDevice &pci):
	DmdRegisterDirector(pci)
{
}

MULTIWAVEBlockRegBus::~MULTIWAVEBlockRegBus()
{
}

void MULTIWAVEBlockRegBus::dmaRead(unsigned int baseAddr, Cosmos::ArrayOfInt &data)
{
	if (data.size() <= 0) return;

	using namespace PHX_MULTIWAVE::DMD;
	if (!dmaEnabled(true) ||
		(((baseAddr & ~0x18000) != MW_IC::IC_ADC_MEM_DATA_R) &&
		 ((baseAddr & ~0x18000) != MW_IC::IC_DAC_MEM_DATA_R))) {
		DmdRegisterDirector::dmaRead(baseAddr, data); // Use default dmaRead interface.
		return;
	}

	// What we get passed in for the baseAddr is the IC MEM_DATA_R for either ADC or DAC memory along with the channel offset
	// Determine which one by taking the difference. This is used for accessing the proper register in subsequent setups
	unsigned int baseOffs(baseAddr - MW_IC::IC_ADC_MEM_DATA_R);
	Core::HwAccess reg;
	reg.setRegisterBus(tracedSelf()); // Point to our traced self (for tracing).
	reg.write(baseOffs+MW_IC::IC_ADC_MEM_BLOCK_XFER_CSR, 1); // Reset any prior block transfer

	// Create remainder buffer directly on the stack.  Needed to assure all data is moved with DMA.
	int lclBuf[ICMEM_MOVE_SMIN/sizeof(int)];
	PHX_IOCTL_PARMS dmaCtl;
	memset(reinterpret_cast<void*>(&dmaCtl),0,sizeof(dmaCtl));

	for(unsigned int rdPos(0); rdPos < data.size(); ) {
		int remSize((data.size() - rdPos) * sizeof(int));
		int dmaSize(remSize);
		if (dmaSize > ICMEM_MOVE_SMSK) dmaSize = ICMEM_MOVE_SMSK;
		else dmaSize &= ICMEM_MOVE_SMSK; // Mask to legal size: 256k mod 128.
		bool useLcl(!dmaSize);
		if (useLcl) dmaSize = sizeof(lclBuf);

		dmaCtl.buf1   = NULL;
		dmaCtl.count1 = 128; // service block size, 32 DWORDS
		dmaCtl.count  = dmaSize | DMD_NEW_BURST_MODE; // Requested size in new mode
		dmaCtl.buf    = (useLcl ? &lclBuf[0] : &data[rdPos]);
		if (_pciDev.devIoctl(PHX_IOCTL_DMD_BLK_SETUP, 0, &dmaCtl) >= 0 && 
			(dmaCtl.buf1 != 0) && (dmaCtl.count != 0)) { // We have a valid DMA buffer.

			unsigned int preBiStat(reg.read(MW_BI::BI_MASTER_CSR0)); // Read BI status, used in error msg.
			reg.write(baseOffs+MW_IC::IC_ADC_MEM_BLOCK_XFER_CSR, 1); // Reset the block transfer
			unsigned int preIcStat(reg.read(baseOffs+MW_IC::IC_ADC_MEM_BLOCK_XFER_CSR)); // Assure reset is processed.
			reg.write(baseOffs+MW_IC::IC_ADC_MEM_ADDR_BLOCK_COUNT, (dmaSize/sizeof(int))-1); // Start the transfer

			Cosmos::MicroSecDelay::wait(dmaSize/100); // Initial wait, 100MBs : 10ns per byte

			if (_pciDev.devIoctl(PHX_IOCTL_DMD_BLK_FINISH, 0, &dmaCtl) < 0) {
				// Error, try to unlock the transfer.
				reg.write(baseOffs+MW_IC::IC_ADC_MEM_BLOCK_XFER_CSR, 1); // Reset the block transfer
				reg.write(MW_BI::BI_MASTER_CSR0, 0); // Disable BI MasterMode controller.
				unsigned int bStat(reg.read(MW_BI::BI_MASTER_CSR0));
				unsigned int cStat(reg.read(baseOffs+MW_IC::IC_ADC_MEM_BLOCK_XFER_CSR));
				std::stringstream detail;
				detail<<"DataSize="<<data.size()<<", transferSize="<<dmaSize
					  <<", BIstat=0x"<<std::hex<<bStat<<" pre=0x"<<preBiStat
					  <<", ICstat=0x"<<cStat<<" pre=0x"<<preIcStat
					  <<", DvrBits=0x"<<((dmaCtl.count&0xFFF00)>>8)
					  <<", "<<Cosmos::ErrorData::getSysErrNumString(errno)
					  <<std::dec
					  <<", Chan["<<((baseAddr & ~0x18000) / 0x8000)
					  <<"]-"<<(((baseAddr&~0x18000)==MW_IC::IC_ADC_MEM_DATA_R)?"ADC":"DAC");
				COSMOS_THROW(Cosmos::RuntimeError, 
							 (getName()+":dmaRead: DMA transfer error"), detail.str());
			}
			dmaSize = dmaCtl.count & 0x000fffff;
		}
		else
			COSMOS_THROW(Cosmos::RuntimeError, 
						 (getName()+":dmaRead: DMA transfer error"), 
						 ("Driver did not handle buffer:"+Cosmos::ErrorData::getSysErrNumString(errno)));

		if (useLcl) { // Remainder buf used, copy last piece into user buffer.
			if (dmaSize < remSize) remSize = dmaSize; // Shrink to actual dma'd size.
			memcpy(&data[rdPos], &lclBuf[0], remSize);
		}
		rdPos += dmaSize / sizeof(int);
	}
}
