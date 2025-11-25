//*****************************************************************************
//            Copyright(C) 1999 StepTech Inc.                                 *
//*****************************************************************************



//**************************************************************************
//
// PROJECT:     
// PROGRAM:     
// FILE:			DSQLVM.cpp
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

#include "DsqSys.h"

DSQLVM::DSQLVM()
{
		nwords = DDP_LVM_SIZE;
		width  = DSQ_LVM_WIDTH;

        InitHeap (nwords);

};


//**************************************************************************
//
// FUNCTION:    Init
//
// PARAMETERS:	None
//              
//
// RETURN VALUE:	0 - success
//					1 - failure
//                        
//
// PURPOSE:		Initialize sequencer LVM
//              
//
//**************************************************************************

const int DSQLVM::Reset(void)
{
	// Reset LVM Controller
    ((DSQBase *)GetBaseBoard())->SetReg (DSQ_LVM_CONTROL, DSQ_LVM_CNTRL_RESET);
	return 0;

}

//**************************************************************************
//
// FUNCTION:    Init
//
// PARAMETERS:	None
//              
//
// RETURN VALUE:	0 - success
//					1 - failure
//                        
//
// PURPOSE:		Initialize sequencer LVM
//              
//
//**************************************************************************

const int DSQLVM::Init(void)
{
	// disable refresh during the init
    ((DSQBase *)GetBaseBoard())->SetReg (DSQ_LVM_CONTROL, DPC_LVM_RF_DISABLE);
	// clear all conflict bits (just in case)

    ((DSQBase *)GetBaseBoard())->SetMaskedReg (DSQ_LVM_CONTROL,
		DSQ_LVM_CLR_CONFLICT, DSQ_LVM_CLR_CONFLICT);
    ((DSQBase *)GetBaseBoard())->SetMaskedReg (DSQ_LVM_CONTROL, 
		DSQ_LVM_CLR_CONFLICT, 0);
	// pulse the INIT bit
    ((DSQBase *)GetBaseBoard())->SetMaskedReg (DSQ_LVM_CONTROL,
		DSQ_LVM_SDRAM_INIT, DSQ_LVM_SDRAM_INIT);
    ((DSQBase *)GetBaseBoard())->SetMaskedReg (DSQ_LVM_CONTROL,
		DSQ_LVM_SDRAM_INIT, 0);
	// enable refresh
    ((DSQBase *)GetBaseBoard())->SetReg (DSQ_LVM_CONTROL, 0);

	return 0;

}


// low level register access




void
DSQLVM::SetAddress (address_t address)
{
    unsigned short loAddr = (unsigned short) (address &0x0000ffff);
    unsigned short hiAddr = (unsigned short) (address >> 16);

// MUST load hi part first
    ((DSQBase *)GetBaseBoard())->SetReg (DSQ_LVM_ADDR_HI, hiAddr);
    ((DSQBase *)GetBaseBoard())->SetReg (DSQ_LVM_ADDR_LO, loAddr);
};




void DSQLVM::SetWord (
	const unsigned int physAddr,
	const unsigned short flagWord,
	const unsigned short repCount)
{
    unsigned int bufAddr = physAddr & (DDP_LVM_BUF_SIZE-1);
//    mem[bufAddr].DataH.Value = flagWord;
//    mem[bufAddr].DataL.Value = repCount;
    int k = bufAddr * DSQ_LVM_WIDTH;
    mem[k++] = repCount;           // LVM Data Low
    mem[k++] = flagWord;           // LVM Data High
    return;
}


void DSQLVM::GetWord (
	const unsigned int physAddr,
	unsigned short *flagWord,
	unsigned short *repCount)
{
    unsigned int bufAddr = physAddr & (DDP_LVM_BUF_SIZE-1);
//  *flagWord = mem[bufAddr].DataH.Value;
//  *repCount = mem[bufAddr].DataL.Value;
    int k = bufAddr * DSQ_LVM_WIDTH;
    *repCount = mem[k++];
    *flagWord = mem[k];

    return;
}

//
// modify timing set number
//
void DSQLVM::ModTset ( const unsigned int addr, const int tsetNumber)
{
    unsigned short repW;
    LVMDataH flags;
    

    GetWord(addr, &flags.Value, &repW);

    flags.LVMFlags.Tset = tsetNumber;


    SetWord (addr, flags.Value, repW);

}

//
// modify flag number
//
void DSQLVM::ModFlag ( const unsigned int addr, const DDP_CONTROL_FLAG flag,
                        const unsigned short val)
{
    LVMDataH flags;
	unsigned short data[DSQ_LVM_WIDTH];
    
	UnLoad (addr, 1, data);
	flags.Value = data[1];


//    flags.LVMFlags.Tset = tsetNumber;

    switch (flag) {
        case DDP_MATCH_FLAG:
            flags.LVMFlags.Match = val;
            break;
        case DDP_TMU_ARM_FLAG:
            flags.LVMFlags.TmuArm = val;
            break;
        case DDP_DIG_SYNC_FLAG:
            flags.LVMFlags.DigSync = val;
            break;
        case DDP_WG_SYNC_FLAG:
            flags.LVMFlags.WGSync = val;
            break;
        case DDP_A0_SYNC_FLAG:
            flags.LVMFlags.A0Sync = val;
            break;
        case DDP_A1_SYNC_FLAG:
            flags.LVMFlags.A1Sync = val;
            break;
        case DDP_S1_SYNC_FLAG:
            flags.LVMFlags.S1Sync = val;
            break;
        case DDP_S2_SYNC_FLAG:
            flags.LVMFlags.S2Sync = val;
            break;
        case DDP_MASK_FLAG:
            flags.LVMFlags.Mask = val;
            break;
        case DDP_BREAK_FLAG:
            flags.LVMFlags.Break = val;
            break;
        case DDP_SCOPE_SYNC_FLAG:
            flags.LVMFlags.Mask = val;
            break;
        case DDP_SEQ_SYNC_T0_FLAG:
            flags.LVMFlags.SeqSyncT0 = val;
            break;
    }

	data[1] = flags.Value;
	Load (addr, 1, data);

}


void DSQLVM::ModWord (
	const unsigned int physAddr,
	const unsigned short flagWord,
	const unsigned short repCount)
{
//    mem[bufAddr].DataH.Value = flagWord;
//    mem[bufAddr].DataL.Value = repCount;

	register_t tmpData[DSQ_LVM_WIDTH];
	int count =1;

	UnLoad (physAddr, count, tmpData);
    tmpData[0] = repCount;           // LVM Data Low
    tmpData[1] = flagWord;           // LVM Data High

	Load (physAddr, count, tmpData);

    return;
}
/*
ChannelValueList channelValueList[] =
{
    { "0" },
    { "1" },
    { "L" },
    { "H" },
    { "W" },
    { "V" },
    { "M" },
    { "T" },
    { "S" },
    { "-" },
    { (const char *)0 } // Leave last;
};
*/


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

const int DSQLVM::Load ( address_t addr, int count, register_t data[] )
{
    unsigned short cBits, dataW;
    unsigned short holdBuf[DSQ_LVM_WIDTH];
    int i, j;
    unsigned short reg;
    register_t firstBuf[DDP_LVM_BLOCK*DSQ_LVM_WIDTH];
    register_t lastBuf[DDP_LVM_BLOCK*DSQ_LVM_WIDTH];
    int tmpCount;
    unsigned int tmpAddr;
    register_t *dataPtr;


// if address is not an exact multiple of 8, 
// get first block to perform read-modify-write on it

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

    cBits = DSQ_SBI_CR_LVM_ACCESS_CPU | DSQ_SBI_CR_LVM_MODE_WRITE;
    
    ((DSQBase *)GetBaseBoard())->SetReg (DSQ_SBI_LCR, cBits);

// load initial address

    SetAddress (tmpAddr);

// form control word for write accesses

    cBits = DSQ_SBI_CR_LVM_WRITE_ALL  | DSQ_SBI_CR_LVM_INCR |
            DSQ_SBI_CR_LVM_ACCESS_CPU | DSQ_SBI_CR_LVM_MODE_WRITE;
    
// make sure that cpu write is enabled

    for (i = 0; i < tmpCount; i++) {
        if (i == firstBlock) {
          // switch to the user buffer
            dataPtr = data;
        }
		// switch to the last buffer if there is one
        else if (i == lastBufOffset) {
            dataPtr = lastBuf;
        }
        for (j=0; j<DSQ_LVM_WIDTH; j++) {
        dataW = *dataPtr++;
        if ((i == 0) || (holdBuf[j] != dataW)) {
            reg = DSQ_LVM_DATA_0 + j;
            ((DSQBase *)GetBaseBoard())->SetReg(reg, dataW);
            holdBuf[j] = dataW;
        }
      }
      
      // do LVM write, advance fifo pointer

      ((DSQBase *)GetBaseBoard())->SetReg (DSQ_SBI_LCR, cBits);
    }
    
    ((DSQBase *)GetBaseBoard())->SetReg (DSQ_SBI_LCR, 0);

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

const int DSQLVM::UnLoad ( address_t addr, int count, register_t data[] )
{
    unsigned short cBits;
    int i,j/*,k = 0*/;
    unsigned short reg;
    int tmpCount;
    unsigned int tmpAddr;

// form control word to start CPU read
// make sure that cpu read is enabled

    cBits = DSQ_SBI_CR_LVM_ACCESS_CPU;

    ((DSQBase *)GetBaseBoard())->SetReg (DSQ_SBI_LCR, cBits);

// if address is not an exact multiple of 8, start from
// the previous multiple of 8 address, and discard redundant
// data
// load initial address

    int firstBlock = addr & (DDP_LVM_BLOCK-1);
    tmpAddr  = addr  - firstBlock;
    tmpCount = count + firstBlock;

    SetAddress (tmpAddr);

// form control word for read accesses

    cBits = DSQ_SBI_CR_LVM_INCR | DSQ_SBI_CR_LVM_ACCESS_CPU | 
				DSQ_SBI_CR_LVM_MODE_READ;
    
// number of words in the first block to skip

    //k = 0;
    register_t *dataPtr = data;

    for ( i = 0; i < tmpCount; i++) {
        for (j = 0; j < DSQ_LVM_WIDTH; j++) {
            reg = DSQ_LVM_DATA_0 + j;
            if (i >= firstBlock) {
                *dataPtr++ = (((DSQBase *)GetBaseBoard())->GetReg(reg));
            }
			else {
				//dummy read 
                (((DSQBase *)GetBaseBoard())->GetReg(reg));
			}
        }

    // addvance FIFO read address
     ((DSQBase *)GetBaseBoard())->SetReg (DSQ_SBI_LCR, cBits);
    }
    
    ((DSQBase *)GetBaseBoard())->SetReg (DSQ_SBI_LCR, 0);
    return (count);

}




