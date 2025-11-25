//*****************************************************************************
//            Copyright(C) 1999 StepTech Inc.                                 *
//            All Rights Reserved
//*****************************************************************************



//**************************************************************************
//
// PROJECT:     
// PROGRAM:     
// FILE:			DpcHRAM.cpp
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

#include "DpcHRAM.h"
#include "DpcBase.h"

#include "../../StepBusIo.h"

DPCHRAM::DPCHRAM()
{
		nwords = DDP_HRAM_SIZE;
		width  = DPC_HRAM_WIDTH;
		InitHeap ( nwords );
};

// low level pin card history ram registers

void DPCHRAM::SetAddress (const unsigned short val)
{ 
    ((DPCBase *)GetBaseBoard())->SetReg (DPC_HRAM_ADDR, val);
}


void DPCHRAM::ClrAFR (void)
{
	// enable CPU access to the HRAM

    ((DPCBase *)GetBaseBoard())->SetReg (DPC_HRAM_CONTROL, DPC_HRAM_CPU_ENABLE);

    ((DPCBase *)GetBaseBoard())->SetReg (DPC_HRAM_AFR, 0);

	// disable CPU access to the HRAM

    ((DPCBase *)GetBaseBoard())->SetReg (DPC_HRAM_CONTROL, 0);
}


// pin access support 

const DDP_PIN_DATA DPCHRAM::GetPinData (const int chan, const int offset)
{

	// enable CPU access to the HRAM

    ((DPCBase *)GetBaseBoard())->SetReg (DPC_HRAM_CONTROL, DPC_HRAM_CPU_ENABLE);

	SetAddress (offset);

    unsigned short reg = DPC_HRAM_DATA_0 + (chan>>2);       // 4 bits per reg (2 msb's)
    unsigned short shift = (chan & 0x3) << 2;               // 2 lbs's

    unsigned short regVal = (((DPCBase *)GetBaseBoard())->GetReg (reg));
    unsigned short chanStat = (regVal >> shift) & 0xf;

	// disable CPU access to the HRAM

    ((DPCBase *)GetBaseBoard())->SetReg (DPC_HRAM_CONTROL, 0);

	return (DDP_PIN_DATA)chanStat;

}


const int DPCHRAM::Autoincrement(void)
{
	return ( ( (DPCBase *)GetBaseBoard() )->GetReg(DPC_HRAM_CONTROL) & DPC_HRAM_AUTOINCREMENT);
}
//**************************************************************************
//
// FUNCTION:    DPCHRAM::Load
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

const int DPCHRAM::Load   ( address_t addr, int count, register_t data[] )
{
    unsigned short dataW;
    int i, j, reg, k = 0;
	unsigned short reg_val = 0x0;

	//store control register value
	reg_val = (((DPCBase *)GetBaseBoard())->GetReg(DPC_HRAM_CONTROL));

	// enable CPU access to the HRAM
	((DPCBase *)GetBaseBoard())->SetMaskedReg (DPC_HRAM_CONTROL, DPC_HRAM_CPU_ENABLE, DPC_HRAM_CPU_ENABLE);
	
	if (Autoincrement()){
		SetAddress ((const unsigned short)addr);
		for (i = 0; i < count; i++) {
		  for (j=0; j<DPC_HRAM_WIDTH; j++) {
			dataW = data[k++];
			reg = DPC_HRAM_DATA_0 + j;
			((DPCBase *)GetBaseBoard())->SetReg(reg, dataW);
		  }
		}
	}
	else{
		for (i = 0; i < count; i++) {
			SetAddress ((const unsigned short)addr+i);
			for (j=0; j<DPC_HRAM_WIDTH; j++) {
				dataW = data[k++];
				reg = DPC_HRAM_DATA_0 + j;
				((DPCBase *)GetBaseBoard())->SetReg(reg, dataW);
			}
		}
	}
	//restore control register value
	((DPCBase *)GetBaseBoard())->SetReg (DPC_HRAM_CONTROL, reg_val);
    return (count);  
}
//**************************************************************************
//
// FUNCTION:    DPCHRAM::UnLoad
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
const int DPCHRAM::UnLoad   ( address_t addr, int count, register_t data[] )
{
    int i,j,k = 0;
    int reg;
	unsigned short reg_val = 0x0;

	//store control register value
	reg_val = (((DPCBase *)GetBaseBoard())->GetReg(DPC_HRAM_CONTROL));
	//enable CPU
	((DPCBase *)GetBaseBoard())->SetMaskedReg (DPC_HRAM_CONTROL, DPC_HRAM_CPU_ENABLE, DPC_HRAM_CPU_ENABLE);

	SetAddress ((const unsigned short)addr);
		
	if (Autoincrement()){
		((DPCBase *)GetBaseBoard())->ClearReg(DPC_HRAM_DATA_0); //dummy read to adjust the pipeline
		for ( i = 0; i < count; i++) {
		  for (j=0; j<DPC_HRAM_WIDTH; j++) {
			reg = DPC_HRAM_DATA_0 + (j+1)%DPC_HRAM_WIDTH;
			data[k++] = (((DPCBase *)GetBaseBoard())->GetReg(reg, false));
		  }
		}
	}
	else{
		for ( i = 0; i < count; i++) {
			SetAddress ((const unsigned short)addr + i);
			((DPCBase *)GetBaseBoard())->ClearReg(DPC_HRAM_DATA_0); //dummy read to adjust the pipeline
			for (j=0; j<DPC_HRAM_WIDTH; j++) {
				reg = DPC_HRAM_DATA_0 + (j+1)%DPC_HRAM_WIDTH;
				data[k++] = (((DPCBase *)GetBaseBoard())->GetReg(reg, false));
			}
		}
	}
	//restore control register value
	((DPCBase *)GetBaseBoard())->SetReg (DPC_HRAM_CONTROL, reg_val);
    return (count);
}
