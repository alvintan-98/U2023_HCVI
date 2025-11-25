//*****************************************************************************
//            Copyright(C) 1999 StepTech Inc.                                 *
//            All Rights Reserved
//*****************************************************************************


//**************************************************************************
//
// PROJECT:     
// PROGRAM:     
// FILE:			DpcARAM.cpp
//
// AUTHOR:      
// DATE:        
//
// USAGE:       
//
// CONTENTS:
//              Asyncronous Receive RAM driver.
//            
//
// PURPOSE:
//              
//
//**************************************************************************

#include "DpcARAM.h"
#include "DpcBase.h"

#include "../../StepBusIo.h"
//**************************************************************************
//
// FUNCTION:    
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

DPCARAM::DPCARAM()
{
		nwords = DPC_ARAM_SIZE;
		width  = DPC_ARAM_WIDTH;
		//++
		InitHeap ( DPC_ARAM_SIZE );
};


void DPCARAM::SetAddress (const unsigned int val)
{
	unsigned short val_lo = (unsigned short) (val & 0xffff);
	unsigned short val_hi = (unsigned short) (val >> 16);

    ((DPCBase *)GetBaseBoard())->SetReg(DPC_ARAM_ADDR_LO, val_lo);
    ((DPCBase *)GetBaseBoard())->SetReg(DPC_ARAM_ADDR_HI, val_hi);
}







void DPCARAM::SetData ( dataptr data )
{
  CMemory::SetData(data);
}
void DPCARAM::GetData ( dataptr data )
{
  CMemory::GetData(data);
}

///////////////////////////////////////////////////////////
const DdpErrorCode DPCARAM::DefineWaveform ( const char * name,
					const unsigned int size)
{
	SNMDataClass wave;

	if ( nametable->IsDefined ( name, WaveNameType ) )
		return DDP_ERROR_WAVEFORM_ALREADY_DEFINED;

	wave = SNMDataClass ( 1, size+2);		// Compensate for CPU Trigger Pipeline

	nametable->Add ( name, WaveNameType, wave );

	return DDP_SUCCESS;
}

const BOOL DPCARAM::VerifyWaveform ( const char * name, 
				const unsigned int size)
{
	SNMDataClass wave;
	
	if ( !nametable->IsDefined ( name, WaveNameType ) )
		return true;

	wave = nametable->Get ( name, WaveNameType );

	if ( (size + 2) != wave.Get ( 0 ) ) return false;

	return true;
}


const int DPCARAM::UndefineAllWaveforms ( void )
{
	SNMDataClass wave;
	TList * list;

	int c = nametable->Count ( WaveNameType );

	if ( !c )
		return 0;

	list = nametable->List->Tail();
	while (list){
		wave = list->Data();
		nametable->Remove ( list->Name(), WaveNameType );
		list = nametable->List->Tail();
	}

	return c;
}


const int DPCARAM::Load   ( address_t addr, int count, register_t data[] )
{ 
  unsigned short bits, mask, trig_mode;

	bits = DPC_ARAM_AREC_ACQUIRE_RESET;
	mask = DPC_ARAM_AREC_ACQUIRE_RESET;
	((DPCBase *)GetBaseBoard())->SetMaskedReg(DPC_ARAM_CONTROL, bits, mask);	// Reset the State Machine
// In case of CPU Trigger
	trig_mode = ((DPCBase *)GetBaseBoard())->GetReg(DPC_ARAM_CONTROL);
	bits = 0;

// for CPU write access (write enable + cpu trigger)

    bits = (DPC_ARAM_CONTROL_CPU_WRITE_ENABLE | DPC_ARAM_CONTROL_CPU_TRIGGER);  
    mask = (DPC_ARAM_CONTROL_CPU_WRITE_ENABLE | DPC_ARAM_CONTROL_CPU_TRIGGER);
    ((DPCBase *)GetBaseBoard())->SetMaskedReg(DPC_ARAM_CONTROL, bits, mask);

// load address into counter register

    SetAddress ((unsigned int)addr);

// start from the end of host array to compensate for auto decrement
	if (((trig_mode & DPC_ARAM_CONTROL_DUT_TRIGGER) != DPC_ARAM_CONTROL_DUT_TRIGGER) &&
		((trig_mode & DPC_ARAM_CONTROL_PATTERN_TRIGGER) != DPC_ARAM_CONTROL_PATTERN_TRIGGER)){
	    ((DPCBase *)GetBaseBoard())->SetReg(DPC_ARAM_DATA, 0);
		((DPCBase *)GetBaseBoard())->SetReg(DPC_ARAM_DATA, 0);
	}

    for (int i = 0; i < count; i++) {
        ((DPCBase *)GetBaseBoard())->SetReg(DPC_ARAM_DATA, data[count - (i+1)]);
    }

// perform 3 dummy write operations to pipeline data into the memory
	((DPCBase *)GetBaseBoard())->SetReg(DPC_ARAM_DATA, 0);
	((DPCBase *)GetBaseBoard())->SetReg(DPC_ARAM_DATA, 0);
	((DPCBase *)GetBaseBoard())->SetReg(DPC_ARAM_DATA, 0);

// disable the cpu write access

    ((DPCBase *)GetBaseBoard())->SetMaskedReg(DPC_ARAM_CONTROL, 0, mask);

    return (count);
}

//**************************************************************************
//
// FUNCTION:    DPCARAM::UnLoad
//
// PARAMETERS:	
//      addr    starting address in the ARAM memory to get data from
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
//	 copy data from ARAM to CPU memory 
//
//**************************************************************************

const int DPCARAM::UnLoad ( address_t addr, int count, register_t data[] )
{
  unsigned short bits, mask/*, dummy*/;// trig_mode;

	bits = DPC_ARAM_AREC_ACQUIRE_RESET;
	mask = DPC_ARAM_AREC_ACQUIRE_RESET;
	((DPCBase *)GetBaseBoard())->SetMaskedReg(DPC_ARAM_CONTROL, bits, mask);	// Reset the State Machine
// In case of CPU Trigger
	//trig_mode = ((DPCBase *)GetBaseBoard())->GetReg(DPC_ARAM_CONTROL);
	mask = 0;
	bits = 0;

// for CPU read access (write disable + cpu trigger)
    bits = (DPC_ARAM_CONTROL_CPU_TRIGGER);  
    mask = (DPC_ARAM_CONTROL_CPU_WRITE_ENABLE | DPC_ARAM_CONTROL_TRIGGER_MASK);
    
// load address

    SetAddress ((unsigned int)addr);

// make sure that cpu read is enabled

    ((DPCBase *)GetBaseBoard())->SetMaskedReg(DPC_ARAM_CONTROL, bits, mask);

// perform 5 dummy read operations to synchronize strobes

    ((DPCBase *)GetBaseBoard())->ClearReg(DPC_ARAM_DATA);
    /*dummy =*/ (((DPCBase *)GetBaseBoard())->GetReg(DPC_ARAM_DATA, false));
    /*dummy =*/ (((DPCBase *)GetBaseBoard())->GetReg(DPC_ARAM_DATA, false));
    /*dummy =*/ (((DPCBase *)GetBaseBoard())->GetReg(DPC_ARAM_DATA, false));
	/*dummy =*/ (((DPCBase *)GetBaseBoard())->GetReg(DPC_ARAM_DATA, false));

/* // we don't need dummy reads, we want to read real hardware
	if (((trig_mode & DPC_ARAM_CONTROL_DUT_TRIGGER) != DPC_ARAM_CONTROL_DUT_TRIGGER) &&
		((trig_mode & DPC_ARAM_CONTROL_PATTERN_TRIGGER) != DPC_ARAM_CONTROL_PATTERN_TRIGGER)){
	    dummy = ((DPCBase *)GetBaseBoard())->GetReg(DPC_ARAM_DATA, false);
		dummy = ((DPCBase *)GetBaseBoard())->GetReg(DPC_ARAM_DATA, false);
	}
*/

// start filling host array from the end

    for (int i = 0; i < count; i++) {

        data[i] = (((DPCBase *)GetBaseBoard())->GetReg(DPC_ARAM_DATA, false));
    }

// disable the cpu read access

    ((DPCBase *)GetBaseBoard())->SetMaskedReg(DPC_ARAM_CONTROL, 0, mask);

    return (count);

}

