//*****************************************************************************
//            Copyright(C) 1999 StepTech Inc.                                 *
//            All Rights Reserved
//*****************************************************************************



//**************************************************************************
//
// PROJECT:     
// PROGRAM:     
// FILE:			DpcLVM.cpp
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
// FUNCTION:    
//
// AUTHOR:      
// DATE:        
//
// PARAMETERS:
//              
//
// RETURN VALUE:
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
#include "DpcLVM.h"
#include "DpcBase.h"

DPCLVM::DPCLVM()
{
		nwords = DDP_LVM_SIZE;
		width  = DPC_LVM_WIDTH;
}


//**************************************************************************
//
// FUNCTION:    DPCLVM::Init
//
// PARAMETERS:	None
//              
//
// RETURN VALUE:	0 - success
//					1 - failure
//                        
//
// PURPOSE:		Initialize pin card LVM
//              
//
//**************************************************************************

const int DPCLVM::Init(void)
{
 unsigned short i,result;

	((DPCBase *)GetBaseBoard())->SetReg (DPC_LVM_CONTROL, DPC_LVM_CNTRL_RESET); //reset

	// disable refresh during the init
    ((DPCBase *)GetBaseBoard())->SetReg (DPC_LVM_CONTROL, DPC_LVM_RF_DISABLE);
	// clear all conflict bits (just in case)

    ((DPCBase *)GetBaseBoard())->SetMaskedReg (DPC_LVM_CONTROL,
		DPC_LVM_CLR_CONFLICT, DPC_LVM_CLR_CONFLICT);
    ((DPCBase *)GetBaseBoard())->SetMaskedReg (DPC_LVM_CONTROL, 
		0,DPC_LVM_CLR_CONFLICT);
	// pulse the INIT bit
    ((DPCBase *)GetBaseBoard())->SetMaskedReg (DPC_LVM_CONTROL,
		DPC_LVM_SDRAM_INIT, DPC_LVM_SDRAM_INIT);
    ((DPCBase *)GetBaseBoard())->SetMaskedReg (DPC_LVM_CONTROL,
		0,DPC_LVM_SDRAM_INIT);
    result = 0x001;
    for (i = 0; i < 0x7FFF; i++) {
        result = ((DPCBase *)GetBaseBoard())->GetReg (DPC_LVM_STATUS);
        if ((result & 0x0001) == 0)
            break;
    }
    if (i >= 0x7FFF) {
        perror("DPCLVM::Init - Time Out DPC_LVM_CONTROL");
        return 1;
    }
	// enable refresh
    ((DPCBase *)GetBaseBoard())->SetReg (DPC_LVM_CONTROL, 0);
	return 0;

}


// low level pin card history ram registers










void DPCLVM::GetWord(const unsigned int physAddr, DPCLVMWord *dpcData)
{
    unsigned int bufAddr = physAddr & (DDP_LVM_BUF_SIZE-1);
//    dpcData->Value = mem[physAddr].Value;
    int k = bufAddr * DPC_LVM_WIDTH;
    dpcData->words[0] = mem[k++];
    dpcData->words[1] = mem[k++];
    dpcData->words[2] = mem[k++];
    dpcData->words[3] = mem[k++];

}



void
DPCLVM::SetAddress (address_t address)
{
    unsigned short loAddr = (unsigned short) (address &0x0000ffff);
    unsigned short hiAddr = (unsigned short) (address >> 16);

// MUST load hi part first
    ((DPCBase *)GetBaseBoard())->SetReg (DPC_LVM_ADDR_HI, hiAddr);
    ((DPCBase *)GetBaseBoard())->SetReg (DPC_LVM_ADDR_LO, loAddr);
};


// 
// Load
//
// Args
//      addr    starting address in the LVM memory
//      count   number of elements to load
//      data    CPU address to load data from
//
//
// Returns
//      number of actually loaded elements
//

const int DPCLVM::Load   ( address_t addr, int count, register_t data[] )
{
    unsigned short cBits, dataW;
    unsigned short holdBuf[DPC_LVM_WIDTH];
    int i, j;
    unsigned short reg;
    register_t firstBuf[DDP_LVM_BLOCK*DPC_LVM_WIDTH];
    register_t lastBuf[DDP_LVM_BLOCK*DPC_LVM_WIDTH];
    int tmpCount;
    unsigned int tmpAddr;
    register_t *dataPtr;

// provide access to the GCR
//	int slot = ((DPCBase *)GetBaseBoard())->GetSlotNum();
//OEM    ((DPCBase *)GetBaseBoard())->SetReg (DPC_SBI_GSID, (slot | DPC_SBI_GSID_ENABLE));


// if address is not an exact multiple of 8, 
// get previous block to perform read-modify-write on it
// load initial address

    int firstBlock = addr & (DDP_LVM_BLOCK-1);
    tmpAddr  = addr  - firstBlock;
    tmpCount = count + firstBlock;
// get part of the first block, so we will be able to start
// write on 8 word boundary

    if (firstBlock) {
        UnLoad (tmpAddr, firstBlock, firstBuf);
        dataPtr = firstBuf;
    }
    else {
        dataPtr = data;
    }

// now check the if the last block is full

    int lastBlock = ((tmpAddr + tmpCount) & (DDP_LVM_BLOCK-1));
	int lastBufOffset = tmpCount;

    if (lastBlock ) {
        unsigned int lastAddr = tmpAddr + tmpCount;
        UnLoad (lastAddr, (DDP_LVM_BLOCK-lastBlock), lastBuf);
        tmpCount += (DDP_LVM_BLOCK-lastBlock);
    }
    
// form control word to init CPU write

    cBits = DPC_SBI_CR_LVM_ACCESS_CPU | DPC_SBI_CR_LVM_MODE_WRITE;
    
    ((DPCBase *)GetBaseBoard())->SetReg (DPC_SBI_LCR, cBits);

// load initial address

    SetAddress (tmpAddr);

// form control word for write accesses

    cBits = DPC_SBI_CR_LVM_WRITE_ALL  | DPC_SBI_CR_LVM_INCR |
            DPC_SBI_CR_LVM_ACCESS_CPU | DPC_SBI_CR_LVM_MODE_WRITE;
    
    for (i = 0; i < tmpCount; i++) {
        if (i == firstBlock) {
          // switch to the user buffer
            dataPtr = data;
        }
		  // switch to the last buffer (if there is one)
        else if (i == lastBufOffset) {
            dataPtr = lastBuf;
        }
        for (j=0; j<DPC_LVM_WIDTH; j++) {
        dataW = *dataPtr++;
        if ((i == 0) || (holdBuf[j] != dataW)) {
            reg = DPC_LVM_DATA_0 + j;
            ((DPCBase *)GetBaseBoard())->SetReg(reg, dataW);
            holdBuf[j] = dataW;
        }
      }
      
      // do LVM write, advance fifo pointer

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
//      addr    starting address in the LVM memory to get data from
//      count   number of elements to unload
//      data    CPU address to put data to
//
//
// Returns
//      number of actually unloaded elements
//

const int DPCLVM::UnLoad   ( address_t addr, int count, register_t data[] )
{
    unsigned short cBits;
    int i,j/*,k = 0*/;
    unsigned short reg;
    int tmpCount;
    unsigned int tmpAddr;

// provide access to the GCR
//	int slot = ((DPCBase *)GetBaseBoard())->GetSlotNum();
//OEM    ((DPCBase *)GetBaseBoard())->SetReg (DPC_SBI_GSID, (slot | DPC_SBI_GSID_ENABLE));


// form control word to start CPU read
// make sure that cpu read is enabled

    cBits = DPC_SBI_CR_LVM_ACCESS_CPU;

    ((DPCBase *)GetBaseBoard())->SetReg (DPC_SBI_LCR, cBits);

// if address is not an exact multiple of 8, start from
// the previous multiple of 8 address, and discard redundant
// data
// load initial address

    int firstBlock = addr & (DDP_LVM_BLOCK-1);
    tmpAddr  = addr  - firstBlock;
    tmpCount = count + firstBlock;

    SetAddress (tmpAddr);

// form control word for read accesses

    cBits = DPC_SBI_CR_LVM_INCR | DPC_SBI_CR_LVM_ACCESS_CPU | 
				DPC_SBI_CR_LVM_MODE_READ;
    

// number of words in the first block to skip

    //k = 0;
    register_t *dataPtr = data;

    for ( i = 0; i < tmpCount; i++) {
        for (j = 0; j < DPC_LVM_WIDTH; j++) {
            reg = DPC_LVM_DATA_0 + j;
            if (i >= firstBlock) {
                *dataPtr++ = (((DPCBase *)GetBaseBoard())->GetReg(reg));
            }
			else {
				//dummy read 
                (((DPCBase *)GetBaseBoard())->GetReg(reg));
			}

        }

    // addvance FIFO read address
     ((DPCBase *)GetBaseBoard())->SetReg (DPC_SBI_LCR, cBits);
    }
    
	// disable CPU access
    ((DPCBase *)GetBaseBoard())->SetReg (DPC_SBI_LCR, 0);
    return (count);

}

void DPCLVM::ModChanData (const unsigned int addr, const int chan, 
						  const unsigned short data)
{
	register_t tmpData[DPC_LVM_WIDTH];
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


