//*****************************************************************************
//            Copyright(C) 2000 StepTech Inc.                                 *
//            All Rights Reserved                                             *
//*****************************************************************************

#ifndef DPC_SVM_H
#define DPC_SVM_H


#include "CMemory.h"
#include "DdpCommon.h"

#define DPC_SVM_WIDTH	5

typedef union {
	unsigned short Value;
	struct {
		unsigned Send		:3;
		unsigned Recv		:2;
		unsigned ArecTrig	:1;
	} Control;
}Xcode;

typedef union {
    unsigned short words[5];
} DPCSVMWord;


class DDPDLL_API DPCSVM : public CMemory
{

public:
	DPCSVM ();
	void Init();

	const register_t GetWidth () {return (DPC_SVM_WIDTH); }; 

    // low level register access
    void SetAddressLO (const unsigned short address);


	const int Load   ( address_t addr, int count, register_t data[] );
	const int UnLoad ( address_t addr, int count, register_t data[] );
	const short GetWidth ( void ) const {return DPC_SVM_WIDTH;};

    const int  Load   ( address_t addr, int count) 
        {return (Load(addr,count, (register_t *)&mem[addr*DPC_SVM_WIDTH]));};

    void WriteXcode (
		const unsigned int ldAddr,
        const unsigned short bits);

    void GetWord(const unsigned int addr, DPCSVMWord *dpcData);

	void ModChanData (const unsigned int addr, const int chan, 
						const unsigned short data);



//    DPCSVMWord      mem[DDP_SVM_SIZE];
    unsigned short  mem[DDP_SVM_SIZE * DPC_SVM_WIDTH];
};

#endif//DPC_SVM_H

