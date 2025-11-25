//*****************************************************************************
//            Copyright(C) 1999 StepTech Inc.                                 *
//            All Rights Reserved
//*****************************************************************************



//**************************************************************************
//
// PROJECT:     
// PROGRAM:     
// FILE:			DpcRRAM.cpp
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

#ifdef WIN32
#pragma warning ( disable : 4244 )
#endif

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

#include "DpcRRAM.h"
#include "DpcBase.h"

#include "../../StepBusIo.h"

DPCRRAM::DPCRRAM()
{
		nwords = DPC_RRAM_SIZE;
		width  = DPC_RRAM_WIDTH;
		InitHeap ( DPC_RRAM_SIZE );
};

void DPCRRAM::Address ( const data_t address )
{
	((DPCBase *)GetBaseBoard ())->SetReg (DPC_RRAM_ADDR_LO, (register_t) address & 0xFFFF);
	((DPCBase *)GetBaseBoard ())->SetReg (DPC_RRAM_ADDR_HI, (register_t) (address >> 16) & 0x3);
	((DPCBase *)GetBaseBoard ())->SetReg (DPC_RRAM_ADDR_COUNTER_LO, (register_t) 0 );
}


void DPCRRAM::address ( address_t address )
{
	Address ( address );
}

const data_t DPCRRAM::AddressCounter ( void )
{
	return ( ( ( (DPCBase *) GetBaseBoard () )->GetReg (DPC_RRAM_ADDR_COUNTER_LO) ) & 0xFFFF ) 
		 | ( ( ( ( (DPCBase *) GetBaseBoard () )->GetReg (DPC_RRAM_ADDR_COUNTER_HI) ) & 0x3) << 16 );
}

const address_t DPCRRAM::address ( void )
{
	return AddressCounter ();
}

void DPCRRAM::Vector ( const data_t vector )
{
	((DPCBase *)GetBaseBoard ())->SetReg (DPC_RRAM_VEC_LO, (register_t) vector & 0xFFFF);
	((DPCBase *)GetBaseBoard ())->SetReg (DPC_RRAM_VEC_HI, (register_t) (vector >> 16) & 0x3);
	((DPCBase *)GetBaseBoard ())->SetReg (DPC_RRAM_ADDR_COUNTER_LO, (register_t) 0 );
}



void DPCRRAM::Data ( register_t data )
{
	((DPCBase *)GetBaseBoard())->SetReg (DPC_RRAM_DATA, data);
}

const register_t DPCRRAM::Data ( void )
{
	return ((DPCBase *)GetBaseBoard ())->GetReg ( DPC_RRAM_DATA, false ); //false means one read );
}

void DPCRRAM::SetData ( dataptr data )
{
	Data ( (register_t) ((* data) & 0xffff) );
}

void DPCRRAM::GetData ( dataptr data )
{
	((DPCBase *)GetBaseBoard())->ClearReg(DPC_RRAM_DATA);
	* data = Data ();
}

void DPCRRAM::TerminateAcquire ( void )
{
	((DPCBase *)GetBaseBoard ())->SetMaskedReg ( DPC_RRAM_STATUS, RRAM_ACQUIRE_STOP_BIT, RRAM_ACQUIRE_STOP_MASK );
}

void DPCRRAM::AutoIncrement ( const BOOL state )
{
	((DPCBase *)GetBaseBoard ())->SetMaskedReg ( DPC_RRAM_CONTROL_SELECT, RRAM_AUTOINCREMENT * ((state)?1:0), RRAM_AUTOINCREMENT );
}


void DPCRRAM::CPUAccess ( const BOOL state )
{
	((DPCBase *)GetBaseBoard ())->SetMaskedReg ( DPC_RRAM_CONTROL_SELECT, RRAM_CPU_ALLOW * ((state)?1:0), RRAM_CPU_ALLOW );
}


void DPCRRAM::Mode ( const int state ) 		// DPC_MEM_MODE_PARALLEL
											// DPC_MEM_MODE_LSB
{											// DPC_MEM_MODE_MSB
	((DPCBase *)GetBaseBoard ())->SetMaskedReg ( DPC_RRAM_CONTROL_SELECT,
		( state == WAVEFORM_MODE_PARALLEL ) ? RRAM_PARALLEL_BIT :
		( state == WAVEFORM_MODE_MSB ) ? RRAM_SERIAL_BIT : 0, RRAM_SERIAL_BIT|RRAM_PARALLEL_BIT );
}

const int DPCRRAM::Mode ( void )
{
	register_t WMCR = ( (DPCBase *)GetBaseBoard ())->GetReg ( DPC_RRAM_CONTROL_SELECT );

	return (WMCR&RRAM_PARALLEL_BIT) ? WAVEFORM_MODE_PARALLEL : (WMCR&RRAM_SERIAL_BIT) ? WAVEFORM_MODE_MSB : WAVEFORM_MODE_LSB;
}



const DdpErrorCode DPCRRAM::DefineWaveform ( const char * name, const unsigned int size,
											const unsigned char width, const int mode,
											address_t address)
{
	SNMDataClass wave;
//	address_t address;

	if ( nametable->IsDefined ( name, WaveNameType ) )
		return DDP_ERROR_WAVEFORM_ALREADY_DEFINED;

	if ( mode != WAVEFORM_MODE_MSB && mode != WAVEFORM_MODE_LSB && mode != WAVEFORM_MODE_PARALLEL )
		return DDP_ERROR_WAVEFORM_INVALID_MODE;

	if ( address == 0xFFFFFFFF ) {
		if ( ( address = Alloc ( WaveNameType, size * ( (width-1) / 16 + 1) ) ) == PMMADDRNOTVALID )
			return DDP_ERROR_WAVEFORM_ALLOCATION_FAILED;
	}
	
	wave = SNMDataClass ( 4, size, width, mode, address);

	nametable->Add ( name, WaveNameType, wave );

	return DDP_SUCCESS;
}

const BOOL DPCRRAM::VerifyWaveform ( const char * name, 
				const unsigned int size, const unsigned char width,
				const int mode )
{
	SNMDataClass wave;
	
	if ( !nametable->IsDefined ( name, WaveNameType ) )
		return true;

	wave = nametable->Get ( name, WaveNameType );

	if ( size != wave.Get ( 0 ) ) return false;
	if ( width != wave.Get ( 1 ) ) return false;
	if ( mode != (int) wave.Get ( 2 ) ) return false;

	return true;
}


const int DPCRRAM::UndefineAllWaveforms ( void )
{
	SNMDataClass wave;
	TList * list;

	int c = nametable->Count ( WaveNameType );

	if ( !c )
		return 0;

	list = nametable->List->Tail();
	while (list){
		wave = list->Data();
		Free ( WaveNameType, wave.Get ( 3 ) );
		nametable->Remove ( list->Name(), WaveNameType );
		list = nametable->List->Tail();
	}

	return c;
}


//***************************************************************************************************************
// Please, note, that Load is system debug function. Calling Load would always terminate running waveform if any.

const int DPCRRAM::Load ( address_t addr, int count, register_t data[] )
{
	CPUAccess ( true );
	AutoIncrement ( true );
	TerminateAcquire ();
	
	Address ( addr );
	Vector ( count -1);
	
	for ( int n = 0; n < count; n ++ ) {
		Data ( data[n] );
	}
	
	AutoIncrement ( false );
	CPUAccess ( false );
	return true;
}


//***************************************************************************************************************
// Please, note, that UnLoad is system debug function. Calling UnLoad would always terminate running waveform if any.

const int DPCRRAM::UnLoad ( address_t addr, int count, register_t data[] )
{
	CPUAccess ( true );
	AutoIncrement ( true );
	TerminateAcquire ();
	
	Address ( addr );
	Vector ( count -1 );
	
	unsigned short slot = ((DPCBase *)GetBaseBoard ())->GetSlotNum();
    ((DPCBase *)GetBaseBoard())->ClearReg(DPC_RRAM_DATA);
	ReadBlock ( (UINT)slot, DPC_OFFSET_RRAM_DATA, count, data);
	
	AutoIncrement ( false );
	CPUAccess ( false );
	
	return true;
}


const short DPCRRAM::GetWidth ( void ) const
{
	return DPC_RRAM_WIDTH;
}

