//*****************************************************************************
//            Copyright(C) 2000 StepTech Inc.                                 *
//            All Rights Reserved                                             *
//*****************************************************************************

#ifndef DPC_LVM_H
#define DPC_LVM_H


#include "CMemory.h"
#include "DdpCommon.h"

#define DPC_LVM_WIDTH	4

typedef union {
    unsigned short words[4];
} DPCLVMWord;

class DDPDLL_API DPCLVM : public CMemory
{
public:
	DPCLVM ();

	const int Init(void);

	const register_t GetWidth () {return (DPC_LVM_WIDTH); }; 

    // low level register access
   

    void SetAddress (const address_t addr) ;

// memory loader

	const int Load   ( address_t addr, int count, register_t data[] );
	const int UnLoad ( address_t addr, int count, register_t data[] );
	const short GetWidth ( void ) const {return DPC_LVM_WIDTH;};

    void GetWord(const unsigned int addr, DPCLVMWord *dpcData);

	void ModChanData (const unsigned int addr, const int chan, 
						const unsigned short data);

    unsigned short   mem[DDP_LVM_BUF_SIZE * DPC_LVM_WIDTH];


};

#endif //DPC_LVM_H

