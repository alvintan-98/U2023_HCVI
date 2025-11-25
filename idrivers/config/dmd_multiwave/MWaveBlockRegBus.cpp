/*************************************************************************\    
* (c) Copyright 2010-2017 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
#include "MWaveBlockRegBus.h" // 1st include to assure can compile standalone.
#include <iomanip>

#include "XDB/DMD/derived/registers/MultiWave.h"

using namespace LTXC;
using Diamond::MWaveBlockRegBus;

namespace {
	enum {
		LBUS_ADDR_WINDOW = 0x50000000,

		ICMEM_MOVE_SMSK = 0x000fff80,
		ICMEM_MOVE_SMIN = 0x00000080,

		LAST = -1
	};
}

using namespace DMD_MULTIWAVE::DMD;

//-------------------------------------------------------------------------
MWaveBlockRegBus::MWaveBlockRegBus(Core::PciDevice &pci) :
	DmdRegisterBus(pci, MW_IC::IC_REG_TEST /*or on BI reg MW_BI::BI_REG_TEST or IC last chan reg? + MW_IC::MW_CH_OFFSET * 3*/)
{
}

MWaveBlockRegBus::~MWaveBlockRegBus()
{
}

void MWaveBlockRegBus::dmaRead(unsigned int baseAddr, Cosmos::ArrayOfInt &data)
{
	if ((_plxBus != 0) && dmaEnabled(true) &&
		(((baseAddr & ~0x18000) == MW_IC::IC_ADC_MEM_DATA_R) ||
		 ((baseAddr & ~0x18000) == MW_IC::IC_DAC_MEM_DATA_R))) {
		DmdPciDevice::DmaControl dmaLock(*_dmdPci, *_plxBus, LBUS_ADDR_WINDOW, data.size()*sizeof(int));
		if (dmaLock.dmaBuffSize()) { // Buffer available, use specialized DMA, maintain dmaLock 
			unsigned int baseOffs(baseAddr - MW_IC::IC_ADC_MEM_DATA_R);
			Core::HwAccess reg;
			reg.setRegisterBus(tracedSelf()); // Point to our traced self (for tracing).

			reg.write(baseOffs+MW_IC::IC_ADC_MEM_BLOCK_XFER_CSR, 1); // Reset any prior block transfer
			reg.write(MW_BI::BI_MASTER_CSR0, 0); // Disable BI MasterMode controller for re-setup.
			reg.read(MW_BI::BI_MASTER_CSR0); // Dummy read to allow propigation.

			reg.write(MW_BI::BI_MASTER_PHYS_ADDR, LBUS_ADDR_WINDOW); // Set the BI pointer to the 9656 for access.

			volatile unsigned int *serviceCntPntr(&((unsigned int*)dmaLock.dmaBuffAddr())[1]);
			for(unsigned int rdPos(0); rdPos < data.size(); ) {
				int remSize((data.size() - rdPos) * sizeof(int));
				int rdSize(remSize + ICMEM_MOVE_SMIN-1); // Round up so transfer includes all data if possible.
				if (rdSize > (dmaLock.dmaBuffSize()-128)) rdSize = (dmaLock.dmaBuffSize()-128);
				rdSize &= ICMEM_MOVE_SMSK; // Mask to legal size: 1Meg mod 128.
				//if (rdSize > 0x800) rdSize = 0x800; // Truncate to small size for testing.
				if (!rdSize) rdSize = ICMEM_MOVE_SMIN; // Read one line min

				reg.write(MW_BI::BI_MASTER_CSR0, 1); // Enable BI MasterMode controller.
				unsigned int preBiStat(reg.read(MW_BI::BI_MASTER_CSR0)); // Assure enable is processed.
				reg.write(baseOffs+MW_IC::IC_ADC_MEM_BLOCK_XFER_CSR, 1); // Reset the block transfer
				unsigned int preIcStat(reg.read(baseOffs+MW_IC::IC_ADC_MEM_BLOCK_XFER_CSR)); // Assure reset is processed.
				unsigned int currServiceCount(*serviceCntPntr & 0xFFFF0000);
				reg.write(baseOffs+MW_IC::IC_ADC_MEM_ADDR_BLOCK_COUNT, (rdSize/sizeof(int))-1); // Start the transfer

				Cosmos::MicroSecDelay::wait(rdSize/100); // Initial wait, 100Mbs : 10ns per byte.

				Cosmos::MicroSecDelay timeOut(20000); // Wait for IC to complete transfer.
				while((currServiceCount == (*serviceCntPntr & 0xFFFF0000)) && !timeOut.isDone())
					Cosmos::MicroSecDelay::wait(50); 

				unsigned int endServiceCount(*serviceCntPntr & 0xFFFF0000);
				if (currServiceCount == endServiceCount)
					reg.write(baseOffs+MW_IC::IC_ADC_MEM_BLOCK_XFER_CSR, 1); // Reset the block transfer
				reg.write(MW_BI::BI_MASTER_CSR0, 0); // Disable BI MasterMode controller.
				if (currServiceCount == endServiceCount) {
					// Try one more time to unlock the transfer.
					reg.write(baseOffs+MW_IC::IC_ADC_MEM_BLOCK_XFER_CSR, 1); // Reset the block transfer
					reg.write(MW_BI::BI_MASTER_CSR0, 0); // Disable BI MasterMode controller.
					unsigned int bStat(reg.read(MW_BI::BI_MASTER_CSR0));
					unsigned int cStat(reg.read(baseOffs+MW_IC::IC_ADC_MEM_BLOCK_XFER_CSR));
					std::stringstream detail;
					detail<<"DataSize="<<data.size()<<", transferSize="<<rdSize
						  <<", BIstat=0x"<<std::hex<<bStat<<" pre=0x"<<preBiStat
						  <<", ICstat=0x"<<cStat<<" pre=0x"<<preIcStat
						  <<", ServiceBlockCnt=0x"<<currServiceCount<<"/"<<endServiceCount
						  <<std::dec
						  <<", Chan["<<((baseAddr & ~0x18000) / 0x8000)
						  <<"]-"<<(((baseAddr&~0x18000)==MW_IC::IC_ADC_MEM_DATA_R)?"ADC":"DAC");
					COSMOS_THROW(Cosmos::RuntimeError, 
								 (getName()+":dmaRead: DMA transfer error"), detail.str());
				} 
				else {
					// Do a read to give the IC time to complete the serviceBlock statemachine cleanup.
					unsigned int cStat(reg.read(baseOffs+MW_IC::IC_ADC_MEM_BLOCK_XFER_CSR));
				}
				if (rdSize > remSize) rdSize = remSize;
				memcpy(&data[rdPos], &((unsigned char*)dmaLock.dmaBuffAddr())[128], rdSize);
				rdPos += (rdSize / sizeof(int));
			}
			return; // Done with DMA.
		}
	}
	// Default to parents DMA, out-side of dmaLock since DmdRegBus also does a lock.
	DmdRegisterBus::dmaRead(baseAddr, data);
}
