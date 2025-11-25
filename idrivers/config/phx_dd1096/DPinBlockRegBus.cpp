/*************************************************************************\    
* (c) Copyright 2010-2012 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
#include "DPinBlockRegBus.h" // 1st include to assure can compile standalone.
#include "testerbus/manager/TesterBusIf.h"
#include "phoenixItf_ioctl.h"
#include <linux/ioctl.h>
#include "config/infrastructures/PhxAdaptDInfra/DmdSimRegDirector.h"
#include <errno.h>
#include <iomanip>

#include "registers/DPIN96.h"
#include "valgrind/memcheck.h"

using namespace LTXC;
using Phoenix::DPinBlockRegBus;

namespace {
	enum {
		DCM_SCRAM_SMSK = 0x000fff80,
		DCM_SCRAM_SMIN = 0x00000080,

		LAST = -1
	};
}
#ifndef DMD_NEW_BURST_MODE
#define DMD_NEW_BURST_MODE = 0x40000000,
#endif

//-------------------------------------------------------------------------
DPinBlockRegBus::DPinBlockRegBus(Core::PciDevice &pci):
	DmdRegisterDirector(pci)
{
}

DPinBlockRegBus::~DPinBlockRegBus()
{
}

void DPinBlockRegBus::dmaRead(unsigned int baseAddr, Cosmos::ArrayOfInt &data)
{
	if (data.size() <= 0) return;

	using namespace PHX_DPIN96::DMD;
	if (!dmaEnabled(true) ||
		(baseAddr != DPIN96_IC::IC_DCM_SCRAM_CSR0)) {
		DmdRegisterDirector::dmaRead(baseAddr, data); // Use default dmaRead interface.
		return;
	}

	Core::HwAccess reg;
	reg.setRegisterBus(tracedSelf());

	// Due to IC / VCM constraints, read one transactional buffer as large as possible.
	//  Upper level app must read IC_DCM_SCRAM_CURR_LENGTH to determine actual size.
	int blkSize(data.size() * sizeof(int));
	if (blkSize > DCM_SCRAM_SMSK) blkSize = DCM_SCRAM_SMSK;
	else blkSize &= DCM_SCRAM_SMSK; // Mask to legal size: 1Meg mod 128.
	int lclBuff[DCM_SCRAM_SMIN / sizeof(int)];
	bool useLcl(!blkSize);
	int dmaSize(useLcl ? DCM_SCRAM_SMIN : blkSize);
	PHX_IOCTL_PARMS dmaCtl;
	dmaCtl.buf1   = NULL;
	dmaCtl.count1 = 0;
	dmaCtl.count  = dmaSize | DMD_NEW_BURST_MODE; // Requested size in new mode
	dmaCtl.buf    = (useLcl ? &lclBuff[0] : &data[0]);
	if ((_pciDev.devIoctl(PHX_IOCTL_DMD_BLK_SETUP, 0, &dmaCtl) >= 0) && 
		dmaCtl.buf1) { // We have a valid DMA buffer.

		int rdSize(dmaCtl.count);
		if (!rdSize)
			COSMOS_THROW(Cosmos::RuntimeError, 
						 (getName()+":dmaRead: DCM Scrambler DMA error"), 
						 "Null buffer size returned from driver");

		if      (rdSize > dmaSize)        rdSize = dmaSize;
		else if (rdSize < DCM_SCRAM_SMIN) rdSize = DCM_SCRAM_SMIN;
		else if (rdSize < dmaSize)       rdSize &= DCM_SCRAM_SMSK; // Mask to legal size: 1Meg mod 128.
		reg.write(DPIN96_IC::IC_DCM_SCRAM_XFER_LENGTH, rdSize); // Set new length.
		reg.write(DPIN96_IC::IC_DCM_SCRAM_CSR0, 0x1); // Start the transfer.

		Cosmos::MicroSecDelay::wait(rdSize/100); // Initial wait, 100Mbs : 10ns per byte.

			/*
			// Wait for finish. Use status poller
			Core::HwStatus::ItemPtr blockBusy(_myBus -> getStatusItem(sstr.str()));
			Core::HwStatus::Event blockEvent(blockBusy, Core::HwStatus::IsClear);
			Core::HwStatus::TagPtr blockTag(_myBus -> getTag(0));
			blockTag -> append(blockEvent, 1000);
			Cosmos::MicroSecDelay::wait(blockTag.get());
			*/
		Cosmos::MicroSecDelay timeOut(20000); // Use 20ms timeout for worst-case support.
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

		int dStat(_pciDev.devIoctl(PHX_IOCTL_DMD_BLK_FINISH, 0, &dmaCtl));
		unsigned int icCrc(reg.read(DPIN96_IC::IC_MASTER_CRC32));
		unsigned int biCrc(reg.read(DPIN96_BI::BI_MASTER_CRC32));
		if ((cStat & 0x4) || (bStat & 0x2) || (dStat < 0) || (icCrc != biCrc)) {
			std::stringstream detail;
			detail<<"DataSize="<<data.size()<<", transferSize="<<rdSize
				  <<", ICstat=0x"<<std::hex<<cStat<<", BIstat=0x"<<bStat
				  <<", CRC: "<<icCrc<<"/"<<biCrc
				  <<std::dec;
			if (dStat < 0)
				detail<<", "<<Cosmos::ErrorData::getSysErrNumString(errno);
			COSMOS_THROW(Cosmos::RuntimeError, 
						 (getName()+":dmaRead: DCM Scrambler DMA transfer error"), detail.str());
		} 

		if (useLcl) // Copy local data to buffer.
			memcpy(&data[0], &lclBuff[0], (data.size() * sizeof(int)));

                VALGRIND_MAKE_MEM_DEFINED(data.getBuffer(false), data.size()*sizeof(int));

	}
	else
		COSMOS_THROW(Cosmos::RuntimeError, 
					 (getName()+":dmaRead: DCM Scrambler DMA error"), 
					 ("Driver did not handle buffer:"+Cosmos::ErrorData::getSysErrNumString(errno)));
}
//-------------------------------------------------------------------------
DPinBlockRegBus::RegStarter::RegStarter(const Core::InstrumentInfo &i, Core::PciDevice &p):
	_simMapper(Core::TesterBusIf().isSimMode()?new Diamond::DPinSimRegMapper(i):0),
	_baseBus(_simMapper
			 ? static_cast<DmdRegisterDirector*>(new DmdSimRegDirector(p,*_simMapper))
			 : static_cast<DmdRegisterDirector*>(new DPinBlockRegBus(p))),
	_dmdBus(_baseBus->registerToBusManager())
{
}

DPinBlockRegBus::RegStarter::~RegStarter()
{
	delete _baseBus;
}

//-------------------------------------------------------------------------
