
/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */

#include "DdpLIDriver.h"
#include "DdpDsqList.h"

//-----------------------------------------------------------------------------
// Ddp primative level function.
// Each function maps to one instrument actions. such as setting a voltage.
//-----------------------------------------------------------------------------


//*****************************************************************************
//            Copyright(C) 2000 StepTech Inc.                                 *
//            All Rights Reserved                                             *
//*****************************************************************************


/*
 *
 * FILE			DdpLoader.cpp
 *
 * 
 *
 * ABSTRACT
 *
 * 
 *
 * PORTABILITY
 *
 *  This code is written in ANSI C.
 *
 *
 * REVISION HISTORY
 *------------------------------------------------------------
 * July 9, 1999   StepTech      Created.
 *
 *------------------------------------------------------------
 * INCLUDES
 */

void DumpSeq (Pattern *pattern);


//static DsqPatchInstr dsqPatchBuf[4];        // form SVM-to-LVM instructions



unsigned char pinValTbl[] = 
{
    DPC_PIN_DRV_LO,     // CV_0 = 0,
    DPC_PIN_DRV_HI,     // CV_1,
    DPC_PIN_CMP_LO,     // CV_L,
    DPC_PIN_CMP_HI,     // CV_H,
    DPC_PIN_WAV_SND,    // CV_W,
    DPC_PIN_CMP_VALID,  // CV_V,
    DPC_PIN_CMP_MASK,   // CV_M,
    DPC_PIN_CMP_TRI,    // CV_T,
    DPC_PIN_SRC_SCAN,   // CV_S,
    DPC_PIN_SRC_PREV,   // CV_REP,
    DPC_PIN_ILLEGAL,    // CV_BADCHANNEL = 0xF, // leave last;
};


//static unsigned int LVMBufferCount;
//static unsigned int LVMBufferCurrentAddr;
//static unsigned int LVMBufferSize;
//static unsigned int LVMBufferPhysAddr;


/*-------------------------------------------------------------------
 *
 *  FUNCTION:  DdpDoPatternDump
 *  
 *  ABSTRACT:
 *	This function performs the pattern dump.
 *  
 *  INPUTS:
 *		patternFile		loaded pattern to be dumped
 *		cFile			where to dump the pattern memories
 *		flags			logical OR of the following bit fields:
 *						0x01	- dump sequencer memories
 *						0x02	- dump pin card memories		
 *
 *
 *  RETURNS
 *     
 *
 *-----------------------------------------------------------------*/

static void DUMPRECORD(FILE * cFile,char * dbuf)  
{
    if (cFile)                      
        fprintf(cFile,"%s", dbuf);  
    else                            
        printf("%s", dbuf);                     
}       


int 
DdpDoPatternDump (PatternFile *patternFile, FILE *cFile, int flags)
{
    MsgList ml;
    unsigned int  i;
    McodeWord curMcode;
    FlagWord  curFlags;
    unsigned short LVMflags, LVMRepCount;
	
    // get addresses of the allocate memory
	
    unsigned int baseSVMaddr = patternFile->GetSVMBase();
    unsigned int baseLVMaddr = patternFile->GetLVMBase();
    unsigned int addr;
	
    unsigned int size;
	char dbuf[132];
	
    if (flags & 0x1) {
		size = dsqInstance->SVM()->Size(1, baseSVMaddr);        // SVM size
		// dump MRAM first
		
		addr = baseSVMaddr;
		sprintf(dbuf, "// MRAM data\n");
		DUMPRECORD (cFile, dbuf);
		sprintf(dbuf, "@%03x\n", addr);
		DUMPRECORD (cFile, dbuf);
		
		for (i=0; i<size; i++) {
			
			dsqInstance->SVM()->GetWord(addr, &curMcode, &curFlags);
			unsigned short dataH = curMcode.DataH.Value;
			unsigned short dataL = curMcode.DataL.Value;
			
			sprintf(dbuf,"%02x_%02x_%02x    //  addr %04x \n", dataH, 
				(unsigned char)((dataL&0xff00)>>8), (unsigned char)(dataL&0x00ff), addr );
			DUMPRECORD (cFile, dbuf);
			
			addr++;
		}
		
		// dump FRAM second
		
		addr = baseSVMaddr;
		sprintf(dbuf, "// FRAM data\n");
		DUMPRECORD (cFile, dbuf);
		sprintf(dbuf, "@%03x\n", addr);
		DUMPRECORD (cFile, dbuf);
		
		for (i=0; i<size; i++) {
			
			dsqInstance->SVM()->GetWord(addr, &curMcode, &curFlags);
			unsigned short dataH = curFlags.DataH.Value;
			unsigned short dataL = curFlags.DataL.Value;
			
			
			sprintf(dbuf, "%02x_%02x_%02x    //  addr %04x \n", dataH, 
				(unsigned char)((dataL&0xff00)>>8), (unsigned char)(dataL&0x00ff), addr );
			DUMPRECORD (cFile, dbuf);
			
			addr++;
		}
		
		// dump LVM 
		
		size = dsqInstance->LVM()->Size(1, baseLVMaddr);        // LVM size
		addr = baseLVMaddr;
		sprintf(dbuf, "// LVM data\n");
		DUMPRECORD (cFile, dbuf);
		sprintf(dbuf, "@%05x\n", addr);
		DUMPRECORD (cFile, dbuf);
		
		for (i=0; i<size; i++) {
			
			dsqInstance->LVM()->GetWord(addr, &LVMflags, &LVMRepCount );
			unsigned short dataH = LVMflags;
			unsigned short dataL = LVMRepCount;
			
			sprintf(dbuf,"%02x_%02x_%02x_%02x    //  addr %04x \n", 
				(unsigned char)((dataH&0xff00)>>8), (unsigned char)(dataH&0x00ff),
				(unsigned char)((dataL&0xff00)>>8), (unsigned char)(dataL&0x00ff), 
				addr );
			DUMPRECORD (cFile, dbuf);
			
			addr++;
		}
    }
	
	// dump DPC's 
    if (flags & 0x2) {
		int j;
		DpcSys *selDpc;
		int brdNum;
		DPCSVMWord dpcSVMData;
		DPCLVMWord dpcLVMData;
		
		for (j = 0; j < numDpcs; j++)
		{
			brdNum = dpcSlot[j];
			if (DsqList::IsInCage(brdNum, dsqInstance)) {
				selDpc = dpcInstance[brdNum];
				// dump SVM  first
				size = dsqInstance->SVM()->Size(1, baseSVMaddr);        // SVM size
				addr = baseSVMaddr;
				
				sprintf(dbuf, "// Pin Card %d, Slot %d, SVM Data\n",(j+1), brdNum);
				DUMPRECORD (cFile, dbuf);
				sprintf(dbuf, "@%03x\n", addr);
				DUMPRECORD (cFile, dbuf);
				
				for (i=0; i<size; i++) {
					selDpc->SVM()->GetWord(addr, &dpcSVMData);
					sprintf(dbuf,"%04x_%04x_%04x_%04x_%04x    //  addr %04x \n", 
						dpcSVMData.words[4], dpcSVMData.words[3], dpcSVMData.words[2],
						dpcSVMData.words[1], dpcSVMData.words[0], addr); 
					DUMPRECORD (cFile, dbuf);
					addr++;
				}
				// dump LVM  second
				size = dsqInstance->LVM()->Size(1, baseLVMaddr);        // LVM size
				addr = baseLVMaddr;
				
				sprintf(dbuf, "// Pin Card %d, Slot %d, LVM Data\n",(j+1), brdNum);
				DUMPRECORD (cFile, dbuf);
				sprintf(dbuf, "@%03x\n", addr);
				DUMPRECORD (cFile, dbuf);
				
				for (i=0; i<size; i++) {
					selDpc->LVM()->GetWord(addr, &dpcLVMData);
					sprintf(dbuf,"%04x_%04x_%04x_%04x    //  addr %04x \n", 
						dpcLVMData.words[3], dpcLVMData.words[2], dpcLVMData.words[1],
						dpcLVMData.words[0], addr); 
					DUMPRECORD ( cFile, dbuf);
					addr++;
				}		
			}
		}
	}
		
	return 0;		
}


/*static unsigned short DacBitsTbl[] = {
			 DPC_SVM_RRAM_HOLD,		// DAC_HOLD
			 DPC_SVM_RRAM_SHIFT,	// DAC_SHIFT
			 DPC_SVM_RRAM_STORE,	// DAC_STORE
			 DPC_SVM_RRAM_SHIFTHOLD	// DAC_SHIFTST
};*/

/*static unsigned short DscBitsTbl[] = {
			DPC_SVM_SRAM_HOLD,		// DSC_HOLD
			DPC_SVM_SRAM_SHIFT,		// DSC_SHIFT
			DPC_SVM_SRAM_START,		// DSC_START
			DPC_SVM_SRAM_NEXT,		// DSC_NEXT
			DPC_SVM_SRAM_ADDR_HI,
			DPC_SVM_SRAM_ADDR_LO,
			DPC_SVM_SRAM_CNT_HI,
			DPC_SVM_SRAM_CNT_LO,
};*/

/*static unsigned short AsmrBitsTbl[] = {
			DPC_SVM_ARAM_NOP,		// ASMR_NOP
			DPC_SVM_ARAM_TRIG,		// ASMR_TRIGGER
};*/





/*-------------------------------------------------------------------
 *
 *  FUNCTION:  DumpSeq
 *  
 *  ABSTRACT:
 *	This function dumps the sequencer memories ...
 *  
 *  INPUTS:
 *		pattern		current pattern instance
 *
 *  RETURNS
 *     
 *
 *-----------------------------------------------------------------*/

void DumpSeq (Pattern *pattern)
{
    unsigned int numVecs, ind, id=0;
    const VectorBlock *vBlock;

    unsigned int pInd=0;
    vBlock = pattern->GetFirstVectorBlock();

    while (vBlock != 0) {
        numVecs = vBlock->NumVectors();
        for (ind = 0; ind < numVecs; ind++) {
            VectorInfo  *vInfo = (VectorInfo*)pattern->GetAtVectorInfo(pInd++);
            signed int           Val;
			//take care of aligning
			memcpy((char *)&Val, (const char *)&(vInfo->m_value), sizeof(Val));
//            printf("block = %d, ind = %d, opCode = %d, val = %d \n", id, ind, opCode, Val);
        }
     id++;
     vBlock = (const VectorBlock*)vBlock->Next();
    }
}


