//*****************************************************************************
//            Copyright(C) 1999 StepTech Inc.                                 *
//*****************************************************************************



//**************************************************************************
//
// PROJECT:     
// PROGRAM:     
// FILE:			DSQSVM.cpp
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

unsigned char opCodeTbl[] = {
    MRAM_NOP,	//  OPCODE_NOP  = 0x00,
    MRAM_LCNT,  //  OPCODE_LCNT,
    MRAM_ENDL,  //  OPCODE_ENDL,
    MRAM_JMP,   //  OPCODE_JMP,
    MRAM_CJMP,  //  OPCODE_CJMP,
    MRAM_JSR,   //  OPCODE_JSR,
    MRAM_CJSR,  //  OPCODE_CJSR,
    MRAM_RTN,   //  OPCODE_RTN,
    MRAM_CRTN,  // OPCODE_CRTN,
    MRAM_HALT,  // OPCODE_HALT,
    MRAM_CWAIT, // OPCODE_CWAIT,
    MRAM_REP,   // OPCODE_REP,

    MRAM_KA,    // OPCODE_KA,
    MRAM_RCODE, // OPCODE_RCODE,

    MRAM_EXT,  // OPCODE_LWAL,
    MRAM_EXT,  // OPCODE_LWAH,
    MRAM_EXT,  // OPCODE_LWLH,
    MRAM_EXT,  // OPCODE_LWLL,

    MRAM_EXT,  // OPCODE_LSAL,
    MRAM_EXT,  // OPCODE_LSAH,
    MRAM_EXT,  // OPCODE_LSLH,
    MRAM_EXT,  // OPCODE_LSLL

	MRAM_JMPI,	// OPCODE_JMPI
	MRAM_JSRI,	// OPCODE_JSRI

    MRAM_LOPR,  // OPCODE_LOPR,
};


DSQSVM::DSQSVM()
{
		nwords = DDP_SVM_SIZE;
		width  = DSQ_SVM_WIDTH;

        InitHeap (nwords);
};


// low level register access

void DSQSVM::address (address_t address)
{
    SetCR((const unsigned short)address);
}

const address_t DSQSVM::address ( void )
{
  return CMemory::address();
}


void
DSQSVM::SetCR (const unsigned short  address)
{
    ((DSQBase *)GetBaseBoard())->SetReg (DSQ_SVM_CR, address);
}


void
DSQSVM::GetWord(const unsigned int addr, McodeWord *mcodeWord, FlagWord *flagWord)
{
//    *mcodeWord = mem[addr].mcode;
//    *flagWord  = mem[addr].flags;
    int k = addr*DSQ_SVM_WIDTH;
    mcodeWord->DataL.Value = mem[k++];
    mcodeWord->DataH.Value = mem[k++];
    flagWord->DataL.Value  = mem[k++];
    flagWord->DataH.Value  = mem[k++];

};


void DSQSVM::SetFRAMLO (const unsigned short addr, const unsigned short val)
{
//    mem[addr].flags.DataL.Value = val;
    int k = addr*DSQ_SVM_WIDTH+2;
    mem[k] = val;
}
const unsigned short DSQSVM::GetFRAMLO (const unsigned short addr)
{
//	return mem[addr].mcode.DataL.Value;
    int k = addr*DSQ_SVM_WIDTH+2;
    return (mem[k]);
}
void DSQSVM::SetFRAMHI (const unsigned short addr, const unsigned short val)
{
//    mem[addr].flags.DataH.Value = val;
    int k = addr*DSQ_SVM_WIDTH+3;
    mem[k] = val;
}
const unsigned short DSQSVM::GetFRAMHI (const unsigned short addr)
{
//	return mem[addr].flags.DataH.Value;
    int k = addr*DSQ_SVM_WIDTH+3;
    return (mem[k]);
}


//
// modify timing set number
//
void DSQSVM::ModTset ( const unsigned short addr, const int tsetNumber)
{
    FWordDataL flagsVal;

    flagsVal.Value = GetFRAMLO(addr);
    flagsVal.Flags.Tset = tsetNumber;

    SetFRAMLO (addr, flagsVal.Value);

	Load (addr, 1, (unsigned short*)&mem[DSQ_SVM_WIDTH*addr]);

}

//
// modify control flag
//
void DSQSVM::ModFlag ( const unsigned short addr, const DDP_CONTROL_FLAG flag,
                        const unsigned short val)
{
    FWordDataL flagsL;
    FWordDataH flagsH;

    flagsL.Value = GetFRAMLO(addr);
    flagsH.Value = GetFRAMHI(addr);
    switch (flag) {
        case DDP_MATCH_FLAG:
            flagsL.Flags.Match = val;
            break;
        case DDP_TMU_ARM_FLAG:
            flagsL.Flags.TmuArm = val;
            break;
        case DDP_DIG_SYNC_FLAG:
            flagsL.Flags.DigSync = val;
            break;
        case DDP_WG_SYNC_FLAG:
            flagsL.Flags.WGSync = val;
            break;
        case DDP_A0_SYNC_FLAG:
            flagsL.Flags.A0Sync = val;
            break;
        case DDP_A1_SYNC_FLAG:
            flagsL.Flags.A1Sync = val;
            break;
        case DDP_S1_SYNC_FLAG:
            flagsL.Flags.S1Sync = val;
            break;
        case DDP_S2_SYNC_FLAG:
            flagsL.Flags.S2Sync = val;
            break;
        case DDP_MASK_FLAG:
            flagsL.Flags.Mask = val;
            break;
        case DDP_BREAK_FLAG:
            flagsL.Flags.Break = val;
            break;
        case DDP_SCOPE_SYNC_FLAG:
            flagsL.Flags.Mask = val;
            break;
        case DDP_SEQ_SYNC_T0_FLAG:
            flagsL.Flags.SeqSyncT0 = val;
            break;
        case DDP_SEQ_MASTER_FLAG:
            flagsH.Flags.SeqMstr = val;
            break;
        case DDP_SB_SYNC_FLAG:
            flagsH.Flags.SBSync = val;
            break;

    }
    SetFRAMLO (addr, flagsL.Value);
    SetFRAMHI (addr, flagsH.Value);

	Load (addr, 1, (unsigned short*)&mem[DSQ_SVM_WIDTH*addr]);

}

void DSQSVM::ModMcodeWord (
	const unsigned int addr,
	const int  opCode,
	const int  condArg,
	const unsigned int offset)
{
	register_t tmpData[DSQ_SVM_WIDTH];
	McodeWord  mcodeWord;
	int count = 1;
// read microcode word from the pattern memory
	UnLoad (addr, count, tmpData);

    // get opcode from the table
	unsigned char opCodeByte = opCodeTbl[opCode];

// process condArg, for now we need only to 
// decrement low 7 bits by 1

	unsigned char condByte = condArg, negCode;
	negCode = (condArg & MRAM_COND_INVERT) >> 3;
	condByte = condArg & ~MRAM_COND_INVERT;
    if (condByte != 0) {
		condByte--;
	    condByte |= negCode;
        opCodeByte |= condByte;
    }


	mcodeWord.DataH.Value    = opCodeByte;
	mcodeWord.DataL.Value    = (unsigned short)offset;


// now put ucode word into the shadow ram

//    mem[addr].mcode = *mcodeWord;

    tmpData[0] = mcodeWord.DataL.Value;
    tmpData[1] = mcodeWord.DataH.Value;
// put data back into the pattern memory
	Load (addr, count, tmpData);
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

const int DSQSVM::Load   ( address_t addr, int count, register_t data[] )
{
    unsigned short cBits, dataW;
    unsigned short holdBuf[DSQ_SVM_WIDTH];
    int i, j, k = 0;
    unsigned short reg;

// form control word to init CPU write

    cBits = DSQ_SBI_CR_SVM_ACCESS_CPU | DSQ_SBI_CR_SVM_MODE_WRITE;
    
    ((DSQBase *)GetBaseBoard())->SetReg (DSQ_SBI_LCR, cBits);
    
// load initial address

    SetCR ((const unsigned short)addr);

// form control word for write accesses

    cBits = DSQ_SBI_CR_SVM_WRITE_ALL | DSQ_SBI_CR_SVM_INCR |
            DSQ_SBI_CR_SVM_ACCESS_CPU | DSQ_SBI_CR_SVM_MODE_WRITE;
    
// make sure that cpu write is enabled

    for (i = 0; i < count; i++) {
      for (j=0; j<DSQ_SVM_WIDTH; j++) {
        dataW = data[k++];
        if ((i == 0) || (holdBuf[j] != dataW)) {
            reg = DSQ_MRAM_DATA_0 + j;
            ((DSQBase *)GetBaseBoard())->SetReg(reg, dataW);
            holdBuf[j] = dataW;
        }
      }
        // do SVM write 
        ((DSQBase *)GetBaseBoard())->SetReg (DSQ_SBI_LCR, cBits);
    }
    
    return (count);  
}

//**************************************************************************
//
// FUNCTION:    DSQLVM::UnLoad
//
// PARAMETERS:	
//      addr    starting address in the SVM memory to get data from
//      count   number of elements to unload
//      data    CPU address to put data to
//              
//
// RETURN VALUE:
//      number of actually unloaded elements
//                        
//
// PURPOSE:		
//              
//
//**************************************************************************

const int DSQSVM::UnLoad ( address_t addr, int count, register_t data[] )
{
    unsigned short cBits;
    int i,j,k = 0;
    unsigned short reg;

// form control word to start CPU read

    cBits = DSQ_SBI_CR_SVM_ACCESS_CPU | DSQ_SBI_CR_SVM_INCR;

      // do SVM read
    ((DSQBase *)GetBaseBoard())->SetReg (DSQ_SBI_LCR, cBits);

// load initial address

    SetCR ((const unsigned short)addr);

// make sure that cpu read is enabled

    for ( i = 0; i < count; i++) {
      for (j=0; j<DSQ_SVM_WIDTH; j++) {
        reg = DSQ_MRAM_DATA_0 + j;
        data[k++] = (((DSQBase *)GetBaseBoard())->GetReg(reg));
      }

	  ((DSQBase *)GetBaseBoard())->SetReg (DSQ_SBI_LCR, cBits);
    }
    return (count);

}


