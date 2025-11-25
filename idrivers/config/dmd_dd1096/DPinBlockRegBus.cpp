/*************************************************************************\    
* (c) Copyright 2010-2012 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
#include "DPinBlockRegBus.h" // 1st include to assure can compile standalone.
#include "config/infrastructures/DmdInfrastruc/databus/DmdRegSimulator.h"
#include "testerbus/manager/TesterBusIf.h"
#include <iomanip>

#include "registers/DPIN96.h"

using namespace LTXC;
using Diamond::DPinBlockRegBus;

namespace {
	enum {
		LBUS_ADDR_WINDOW = 0x50000000,

		DCM_SCRAM_SMSK = 0x000fff80,
		DCM_SCRAM_SMIN = 0x00000080,

		LAST = -1
	};
}

//-------------------------------------------------------------------------
DPinBlockRegBus::DPinBlockRegBus(Core::PciDevice &pci) :
	DmdRegisterBus(pci)
{
}

DPinBlockRegBus::~DPinBlockRegBus()
{
}

void DPinBlockRegBus::dmaRead(unsigned int baseAddr, Cosmos::ArrayOfInt &data)
{
	using namespace DMD_DPIN96::DMD;
	if ((baseAddr == DPIN96_IC::IC_DCM_SCRAM_CSR0) && (_plxBus != 0) && dmaEnabled(true)) {
		DmdPciDevice::DmaControl dmaLock(*_dmdPci, *_plxBus, LBUS_ADDR_WINDOW, data.size()*sizeof(int));
		if (dmaLock.dmaBuffSize()) { // Buffer available, use specialized DMA, maintain dmaLock 
			Core::HwAccess reg;
			reg.setRegisterBus(tracedSelf()); // Point to our wrapped self (for tracing).

			reg.write(DPIN96_BI::BI_MASTER_PHYS_ADDR, LBUS_ADDR_WINDOW);
			unsigned int rdPos(0);

			// Due to IC / VCM constraints, read one transactional buffer as large as possible.
			//  Upper level app must read IC_DCM_SCRAM_CURR_LENGTH to determine actual size.
			int remSize(data.size() * sizeof(int));
			int rdSize(remSize + DCM_SCRAM_SMIN-1); // Round up so transfer includes all data if possible.
			if (rdSize > dmaLock.dmaBuffSize()) rdSize = dmaLock.dmaBuffSize();
			rdSize &= DCM_SCRAM_SMSK; // Mask to legal size: 1Meg mod 128.
			//if (rdSize > 0x800) rdSize = 0x800; // Truncate to small size for testing.
			if (!rdSize) rdSize = DCM_SCRAM_SMIN; // Read one line min

			reg.write(DPIN96_BI::BI_MASTER_MODE_CSR0, 1); // Enable BI MasterMode controller.
			reg.write(DPIN96_IC::IC_DCM_SCRAM_XFER_LENGTH, rdSize); // Set new length.
			reg.write(DPIN96_IC::IC_DCM_SCRAM_CSR0, 0x1); // Start the transfer.

			Cosmos::MicroSecDelay::wait(rdSize/100); // Initial wait, 100Mbs : 10ns per byte.

			Cosmos::MicroSecDelay timeOut(20000);
			int cStat(-1); // Wait for IC DCM to complete transfer.
			while(((cStat = reg.read(DPIN96_IC::IC_DCM_SCRAM_CSR0)) & 0x4) && !timeOut.isDone())
				Cosmos::MicroSecDelay::wait(50); 
			if (cStat & 0x4) 
				cStat = reg.read(DPIN96_IC::IC_DCM_SCRAM_CSR0);

			int bStat(-1);		  // Then wait for the BI to finish the final handshake.
			while(((bStat = reg.read(DPIN96_BI::BI_MASTER_MODE_CSR0)) & 0x2) && !timeOut.isDone())
				Cosmos::MicroSecDelay::wait(50); 
			if (bStat & 0x2)
				bStat = reg.read(DPIN96_BI::BI_MASTER_MODE_CSR0);

			reg.write(DPIN96_BI::BI_MASTER_MODE_CSR0, 0x0); // Transfer done, disable BI.
			unsigned int icCrc(reg.read(DPIN96_IC::IC_MASTER_CRC32));
			unsigned int biCrc(reg.read(DPIN96_BI::BI_MASTER_CRC32));
			if ((cStat & 0x4) || (bStat & 0x2) || (icCrc != biCrc)) {
				std::stringstream detail;
				detail<<"DataSize="<<data.size()<<", transferSize="<<rdSize
					  <<", ICstat=0x"<<std::hex<<cStat<<", BIstat=0x"<<bStat
					  <<", CRC: "<<icCrc<<"/"<<biCrc
					  <<std::dec;
				COSMOS_THROW(Cosmos::RuntimeError, 
							 (getName()+":dmaRead: DCM Scrambler DMA transfer error"), detail.str());
			} 
			if (rdSize > remSize) rdSize = remSize;
			memcpy(&data[0], dmaLock.dmaBuffAddr(), rdSize);

			return; // Done with DMA.
		}
	}
	// Default to parents DMA, out-side of dmaLock since DmdRegBus also does a lock.
	DmdRegisterBus::dmaRead(baseAddr, data);
}

//-------------------------------------------------------------------------
DPinBlockRegBus::RegStarter::RegStarter(const Core::InstrumentInfo &i, Core::PciDevice &p):
	_simMapper(Core::TesterBusIf().isSimMode()?new DPinSimRegMapper(i):0),
	_baseBus(_simMapper
			 ? static_cast<DmdRegisterBus*>(new DmdRegSimulator(p,*_simMapper)) 
			 : static_cast<DmdRegisterBus*>(new DPinBlockRegBus(p))),
	_dmdBus(_baseBus->registerToBusManager())
{
}

DPinBlockRegBus::RegStarter::~RegStarter()
{
	delete _baseBus;
}

//-------------------------------------------------------------------------
