//*****************************************************************************
//            Copyright(C) 2000 StepTech Inc.                                 *
//            All Rights Reserved                                             *
//*****************************************************************************



//**************************************************************************
//
// PROJECT:     
// PROGRAM:     
// FILE:			DpcSVM.cpp
//
// AUTHOR:      
// DATE:        
//
// USAGE:       
//
// CONTENTS:
//              
//
// PRECONDITIONS:       
//              
//
// POSTCONDITIONS:      
//              
//
// PURPOSE:
//              
//
//**************************************************************************

//**************************************************************************
//
// FUNCTION:	DPCSV::	
//
//
// PARAMETERS:
//              
//
// RETURN VALUE:
//              
//
// PURPOSE:
//              
//
//**************************************************************************
#include "DpcSVM.h"
#include "DpcBase.h"

DPCSVM::DPCSVM()
{
	nwords = DDP_SVM_SIZE;
	width  = DPC_SVM_WIDTH;
	InitHeap ( nwords );
}


// low level pin card history ram registers

void DPCSVM::SetAddressLO (const unsigned short val)
{ 
    ((DPCBase *)GetBaseBoard())->SetReg (DPC_SVM_ADDR_LO, val);
}





// 
// Load
//
// Args
//      addr    starting address in the SVM memory
//      count   number of elements to load
//      data    CPU address to load data from
//
//
// Returns
//      number of actually loaded elements
//

const int DPCSVM::Load ( address_t addr, int count, register_t data[] )
{
    unsigned short cBits, dataW;
    unsigned short holdBuf[DPC_SVM_WIDTH];
    int i, j, k = 0;
    unsigned short reg;

// provide access to the GCR
//	int slot = ((DPCBase *)GetBaseBoard())->GetSlotNum();
//OEM    ((DPCBase *)GetBaseBoard())->SetReg (DPC_SBI_GSID, (slot | DPC_SBI_GSID_ENABLE));


// form control word to init CPU write

    cBits = DPC_SBI_CR_SVM_ACCESS_CPU | DPC_SBI_CR_SVM_MODE_WRITE;
    
    ((DPCBase *)GetBaseBoard())->SetReg (DPC_SBI_LCR, cBits);
    
// load initial address

    SetAddressLO ((const unsigned short)addr);

// form control word for write accesses

    cBits = DPC_SBI_CR_SVM_WRITE_ALL | DPC_SBI_CR_SVM_INCR |
            DPC_SBI_CR_SVM_ACCESS_CPU | DPC_SBI_CR_SVM_MODE_WRITE;
    
// make sure that cpu write is enabled

    for (i = 0; i < count; i++) {
      for (j=0; j<DPC_SVM_WIDTH; j++) {
        dataW = data[k++];
        if ((i == 0) || (holdBuf[j] != dataW)) {
            reg = DPC_SVM_DATA_0 + j;
            ((DPCBase *)GetBaseBoard())->SetReg(reg, dataW);
            holdBuf[j] = dataW;
        }
      }
        // do SVM write 
        ((DPCBase *)GetBaseBoard())->SetReg (DPC_SBI_LCR, cBits);
    }
    
		// disable CPU access
    ((DPCBase *)GetBaseBoard())->SetReg (DPC_SBI_LCR, 0);


    return (count);  
}

// 
// UnLoad
//
// Args
//      addr    starting address in the SVM memory to get data from
//      count   number of elements to unload
//      data    CPU address to put data to
//
//
// Returns
//      number of actually unloaded elements
//

const int DPCSVM::UnLoad   ( address_t addr, int count, register_t data[] )
{
    unsigned short cBits;
    int i,j,k = 0;
    unsigned short reg;

// provide access to the GCR
//	int slot = ((DPCBase *)GetBaseBoard())->GetSlotNum();
//OEM    ((DPCBase *)GetBaseBoard())->SetReg (DPC_SBI_GSID, (slot | DPC_SBI_GSID_ENABLE));


// form control word to start CPU read

    cBits = DPC_SBI_CR_SVM_ACCESS_CPU | DPC_SBI_CR_SVM_INCR;;

    ((DPCBase *)GetBaseBoard())->SetReg (DPC_SBI_LCR, cBits);

// load initial address

    SetAddressLO ((const unsigned short)addr);

// make sure that cpu read is enabled

    for ( i = 0; i < count; i++) {
      for (j=0; j<DPC_SVM_WIDTH; j++) {
        reg = DPC_SVM_DATA_0 + j;
        data[k++] = (((DPCBase *)GetBaseBoard())->GetReg(reg));
      }
      // do SVM read
      ((DPCBase *)GetBaseBoard())->SetReg (DPC_SBI_LCR, cBits);

    }
	// disable CPU access
    ((DPCBase *)GetBaseBoard())->SetReg (DPC_SBI_LCR, 0);

    return (count);

}


void DPCSVM::GetWord(const unsigned int addr, DPCSVMWord *dpcData)
{
//    dpcData->pinVals = mem[addr].pinVals;
//    dpcData->xcode   = mem[addr].xcode;
    int k = addr * DPC_SVM_WIDTH;

    dpcData->words[0] = mem[k++];
    dpcData->words[1] = mem[k++];
    dpcData->words[2] = mem[k++];
    dpcData->words[3] = mem[k++];
//	dpcData->xcode.Value = mem[k];
    dpcData->words[4] = mem[k];

};

void DPCSVM::ModChanData (const unsigned int addr, const int chan, 
						  const unsigned short data)
{
	register_t tmpData[DPC_SVM_WIDTH];
	unsigned short mask;
	int ind, shift;
	int count =1;	// modify 1 vector
	// read from pattern memory
	UnLoad (addr, count, tmpData);
	// update requested channel
	ind = chan >> 2;
	shift = (chan & 0x3) << 2;
	mask = 0xf << shift;
	tmpData[ind] = (tmpData[ind] & ~mask) | (data << shift);
	// update channel data in the pattern memory
	Load (addr, count, tmpData);
}

