//*****************************************************************************
//            Copyright(C) 2000 StepTech Inc.                                 *
//            All Rights Reserved                                             *
//*****************************************************************************

#ifndef DSQ_HRAM_H
#define DSQ_HRAM_H


#include "CMemory.h"
#include "DdpCommon.h"

#define DSQ_HRAM_WIDTH	8

class DDPDLL_API DSQHRAM : public CMemory
{

	typedef struct {
		unsigned short SVMAddr;
		unsigned short LoopCount;
		unsigned short RepeatCountLO;
		unsigned short RepeatCountHI;
		unsigned short CycleCountLO;
		unsigned short CycleCountHI;
		unsigned short LVMAddrLO;
		union {
			unsigned short Value;
			struct {
				unsigned LVMAddrHI		:9;
				unsigned AF				:1;
				unsigned C1Flag			:1;
				unsigned C2Flag			:1;
				unsigned DM				:1;
				unsigned DG				:1;
				unsigned WG				:1;
				unsigned PF				:1;
				unsigned SM				:1;
			} Flags;
		}Reg8;
	}HRAMRegs;

public:		
	DSQHRAM ();

	const register_t GetWidth () {return (DSQ_HRAM_WIDTH); }; 


    void SetAddress (const unsigned short val);
    const unsigned short GetCounter (void);


	// unformatted memory access
	const int Load   ( address_t addr, int count, register_t data[] );
	const int UnLoad ( address_t addr, int count, register_t data[] );
	const short GetWidth ( void ) const {return DSQ_HRAM_WIDTH;};

    const int ReadData (DDP_HRAM_RECORD_RAW *dataRaw, const int offset, const int count);

};

#endif// DSQ_HRAM_H

