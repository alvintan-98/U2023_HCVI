//*****************************************************************************
//            Copyright(C) 1999 StepTech Inc.                                 *
//*****************************************************************************



//**************************************************************************
//
// PROJECT:     
// PROGRAM:     
// FILE:			DSQHRAM.cpp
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
#include "DsqHRAM.h"
#include "DsqBase.h"
#include "../../StepBusIo.h"

DSQHRAM::DSQHRAM()
{
		nwords = DDP_HRAM_SIZE;
		width  = DSQ_HRAM_WIDTH;
		InitHeap ( nwords );
};



void DSQHRAM::SetAddress (const unsigned short val)
{ 
    ((DSQBase *)GetBaseBoard())->SetReg (DSQ_HRAM_ADDR, val);
}

const unsigned short DSQHRAM::GetCounter (void)
{
    return (((DSQBase *)GetBaseBoard())->GetReg (DSQ_HRAM_COUNTER));
}



const int DSQHRAM::ReadData (DDP_HRAM_RECORD_RAW dataRaw[], int offset, int count)
{
    unsigned short tmp[DSQ_HRAM_WIDTH], tmp0, tmp7;
	DDP_HRAM_RECORD_RAW	*dataPtr = dataRaw;
	for (int i=0; i<count; i++) {
		UnLoad ((address_t)offset, count, tmp);

	    tmp0 = tmp[0];
	    dataPtr->cycleCount  = (unsigned int)tmp[4] | ((unsigned int)tmp[5]<<16);
		dataPtr->loopCount   = (unsigned int)tmp[1];
		dataPtr->repeatCount = (unsigned int)tmp[2] | ((unsigned int)tmp[3]<<16);
		dataPtr->SVMAddress = (unsigned int)tmp0 & 0x7fff;

		dataPtr->LVMAddress = (unsigned int)tmp[6] | ((unsigned int)(tmp[7] & 0x00ff) << 16);
		tmp7= tmp[7];       
		dataPtr->seqFlags.AF = (tmp7 & 0x0100) ? 1:0;
		dataPtr->seqFlags.C1 = (tmp7 & 0x0200) ? 1:0;
		dataPtr->seqFlags.C2 = (tmp7 & 0x0400) ? 1:0;
		dataPtr->seqFlags.DM = (tmp7 & 0x0800) ? 1:0;
	    dataPtr->seqFlags.A0 = (tmp7 & 0x1000) ? 1:0;
		dataPtr->seqFlags.A1 = (tmp7 & 0x2000) ? 1:0;
		dataPtr->seqFlags.PF = (tmp7 & 0x4000) ? 1:0;
		dataPtr->seqFlags.SM = (tmp7 & 0x8000) ? 1:0;
		dataPtr->seqFlags.SDM =(tmp0 & 0x8000) ? 1:0;

		dataPtr++;
		offset++;
	}

    return 0;

}

//**************************************************************************
//
// FUNCTION:    DSQHRAM::Load
//
// PARAMETERS:	None
//      addr    starting address in the SVM memory
//      count   number of elements to load
//      data    CPU address to load data from
//              
//
// RETURN VALUE:
//      number of actually loaded elements
//                        
//
// PURPOSE:		
//              
//
//**************************************************************************
const int DSQHRAM::Load   ( address_t addr, int count, register_t data[] )
{
    unsigned short dataW;
    int i, j,reg, k = 0;
 	unsigned short reg_val = 0x0;

//store the value of the control register
	reg_val = (((DSQBase *)GetBaseBoard())->GetReg(DSQ_CONTROL_2));
   
// load initial address

    SetAddress ((const unsigned short)addr);

// enable write access; aslo make sure that read access is disabled

    ((DSQBase *)GetBaseBoard())->SetMaskedReg (DSQ_CONTROL_2,
	 	 DSQ_CONTROL_2_HRAM_CPU_WR, (DSQ_CONTROL_2_HRAM_CPU_WR | DSQ_CONTROL_2_HRAM_CPU_RD));
    
    for (i = 0; i < count; i++) {
      for (j=0; j<DSQ_HRAM_WIDTH; j++) {
        dataW = data[k++];
        reg = DSQ_HRAM_DATA_0 + j;
        ((DSQBase *)GetBaseBoard())->SetReg(reg, dataW);
      }
    }
    
//restore the value of the control register
	((DSQBase *)GetBaseBoard())->SetReg (DSQ_CONTROL_2, reg_val);

    return (count);  
}
//**************************************************************************
//
// FUNCTION:    DSQHRAM::UnLoad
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


const int DSQHRAM::UnLoad ( address_t addr, int count, register_t data[])
{
	int i, j;
	int k = 0;
	unsigned short reg_val = 0x0;
	unsigned short regnum;

// enable read access; aslo make sure that write access is disabled
    ((DSQBase *)GetBaseBoard())->SetMaskedReg (DSQ_CONTROL_2,
	 	 DSQ_CONTROL_2_HRAM_CPU_RD, (DSQ_CONTROL_2_HRAM_CPU_WR | DSQ_CONTROL_2_HRAM_CPU_RD));
    
// load initial address

	SetAddress ((const unsigned short)addr);

//store the value of the control register
	reg_val = (((DSQBase *)GetBaseBoard())->GetReg(DSQ_CONTROL_2));
	
	(((DSQBase *)GetBaseBoard())->GetReg(DSQ_HRAM_ADDR));

	
//	ClearPipeLine( ((DSQBase *)GetBaseBoard())->GetSlotNum(),DSQ_HRAM_DATA_0); //dummy read to adjust for autoincrement
	
    
	for ( i = 0; i < count; i++) {			// HRAM Locations
		for (j=0, regnum = DSQ_HRAM_DATA_0; j<=7; j++, regnum++) {	// 8 Words per HRAM Location
		    data[k++] = (((DSQBase *)GetBaseBoard())->GetReg(regnum));
		}
    }

//restore the value of the control register
	((DSQBase *)GetBaseBoard())->SetReg (DSQ_CONTROL_2, reg_val);

    return (count);

}



