//*****************************************************************************
//            Copyright(C) 2000 StepTech Inc.                                 *
//            All Rights Reserved                                             *
//*****************************************************************************

#ifndef DPC_SYS_H
#define DPC_SYS_H

#include "DpcDrv.h"
#include "Source/IDrivers/DynamicDigital/Include/DpcBrd.h"
#include "DpcBase.h"
#include "DpcSVM.h"
#include "DpcLVM.h"
#include "DpcHRAM.h"
#include "DpcRRAM.h"
#include "DpcSRAM.h"
#include "DpcARAM.h"
#include "DpcPE.h"
#include "DpcCRef.h"
#include "DpcPinControl.h"

class DDPDLL_API DpcSys
{
public:
	DpcSys();
	DpcSys (int slot);

   	void Init (void);
    void DpcReset ( void );

	void SetLoadPinVal (unsigned int ldAddr, int pinNum, unsigned short pinVal);

	DPCChanRef * ChannelRef ( void ) { return &_ChanRef; };
    DPCPEControl * PEControl ( void) { return &_PEControl; };
    DPCPEMeasure * PEMeasure ( void) { return &_PEMeasure; };
	DPCLVM * LVM ( void ) { return &_LVM; };
	DPCSVM * SVM ( void ) { return &_SVM; };
	DPCHRAM * HRAM ( void ) { return &_HRAM; };
	DPCSRAM * SRAM ( void ) { return &_SRAM; };
	DPCRRAM * RRAM ( void ) { return &_RRAM; };
	DPCARAM * ARAM ( void ) { return &_ARAM; };
	DPCPinControl	*Dpin (int pinNum) {return &_Dpin[pinNum]; };

// Member functions using multiple functional blocks
	DPCBase * BaseBoard ( void ) { return &baseBrd; };

protected:

	int m_slot;
// Base Board
	DPCBase baseBrd;

// SVM Mem
	DPCSVM _SVM;

// LVM Memory Access
	DPCLVM _LVM;

// History RAM Control
	DPCHRAM	_HRAM;

// Send Memory 
	DPCSRAM _SRAM;

// Receive Memory
	DPCRRAM _RRAM;

// Async Receive RAM Control
	DPCARAM _ARAM;

// Pin Electronics Control
	DPCPEControl	_PEControl;

// Pin Electronics Measure
	DPCPEMeasure	_PEMeasure;

// Sample and Hold Memory
	DPCChanRef		_ChanRef;

// Pin Control (via Fedex: Format, Edge Delay and Expect Logic)
	DPCPinControl	_Dpin[NUM_PINS_PER_BOARD];

};

	extern DpcSys	*dpcInstance[OEM_TOTAL_SLOTS];
	extern DDPDLL_API int		 dpc_count;
	extern DDPDLL_API DpcSys	*dpc_cards[OEM_TOTAL_SLOTS];

#endif //DPC_SYS_H
