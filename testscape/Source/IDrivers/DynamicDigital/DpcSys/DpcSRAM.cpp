//*****************************************************************************
//            Copyright(C) 1999 StepTech Inc.                                 *
//            All Rights Reserved
//*****************************************************************************



//**************************************************************************
//
// PROJECT:     
// PROGRAM:     
// FILE:			DpcSRAM.cpp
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

#include "DpcSRAM.h"
#include "DpcBase.h"

#include "../../StepBusIo.h"

DPCSRAM::DPCSRAM()
{
		nwords = DPC_SRAM_SIZE;
		width  = DPC_SRAM_WIDTH;
		InitHeap ( DPC_SRAM_SIZE );
};

void DPCSRAM::Address ( const data_t address )
{
	((DPCBase *)GetBaseBoard ())->SetReg (DPC_SRAM_NEXT_ADDR_LO, (register_t) address & 0xFFFF);
	((DPCBase *)GetBaseBoard ())->SetReg (DPC_SRAM_NEXT_ADDR_HI, (register_t) (address >> 16) & 0x3);
}


void DPCSRAM::address ( address_t address )
{
	Address ( address );
}

const data_t DPCSRAM::AddressCounter ( void )
{
	return ( ( ( (DPCBase *) GetBaseBoard () )->GetReg (DPC_SRAM_ADDR_COUNTER_LO) ) & 0xFFFF ) 
		 | ( ( ( ( (DPCBase *) GetBaseBoard () )->GetReg (DPC_SRAM_ADDR_COUNTER_HI) ) & 0x3) << 16 );
}


const address_t DPCSRAM::address ( void )
{
	return AddressCounter ();
}

void DPCSRAM::Vector ( const data_t vector )
{
	((DPCBase *)GetBaseBoard ())->SetReg (DPC_SRAM_NEXT_VEC_LO, (register_t) vector & 0xFFFF);
	((DPCBase *)GetBaseBoard ())->SetReg (DPC_SRAM_NEXT_VEC_HI, (register_t) (vector >> 16) & 0x3);
}




void DPCSRAM::Data ( register_t data )
{
	((DPCBase *)GetBaseBoard())->SetReg (DPC_SRAM_DATA, data);
}

const register_t DPCSRAM::Data ( void )
{
	return ((DPCBase *)GetBaseBoard ())->GetReg ( DPC_SRAM_DATA, false ); //false means one read
}

void DPCSRAM::SetData ( dataptr data )
{
	Data ( (register_t) ((* data) & 0xffff) );
}

void DPCSRAM::GetData ( dataptr data )
{
	* data = Data ();
}

void DPCSRAM::Trigger ( const int value )
{
	((DPCBase *)GetBaseBoard ())->SetReg ( DPC_SRAM_TRIG, value );
}

void DPCSRAM::AutoIncrement ( const BOOL state )
{
	((DPCBase *)GetBaseBoard ())->SetMaskedReg ( DPC_SRAM_SHIFT_CONTROL, DPC_SRAM_AUTOINCREMENT * ((state)?1:0), DPC_SRAM_AUTOINCREMENT );
}


void DPCSRAM::Mode ( const int state ) 		// DPC_MEM_MODE_MSB
{											// DPC_MEM_MODE_LSB
	((DPCBase *)GetBaseBoard ())->SetMaskedReg ( DPC_SRAM_SHIFT_CONTROL,
		( state == WAVEFORM_MODE_LSB ) ? DPC_SRAM_LSBMODE : 0, DPC_SRAM_LSBMODE );
}

const int DPCSRAM::Mode ( void )
{
	register_t WMCR = ( (DPCBase *)GetBaseBoard ())->GetReg ( DPC_SRAM_SHIFT_CONTROL );

	return (WMCR&DPC_SRAM_LSBMODE) ? WAVEFORM_MODE_LSB : WAVEFORM_MODE_MSB;
}

void DPCSRAM::CPUAccess ( const BOOL state )
{
	((DPCBase *)GetBaseBoard ())->SetMaskedReg ( DPC_SRAM_SHIFT_CONTROL, DPC_SRAM_CPUACCESS * ((state)?1:0), DPC_SRAM_CPUACCESS );
}


void DPCSRAM::CPUMuxAccess ( const BOOL state )
{
	((DPCBase *)GetBaseBoard ())->SetMaskedReg ( DPC_SRAM_SHIFT_CONTROL, DPC_SRAM_CPUMUXACCESS * ((state)?1:0), DPC_SRAM_CPUMUXACCESS );
}


void DPCSRAM::CPUMemAccess ( const BOOL state )
{
	((DPCBase *)GetBaseBoard ())->SetMaskedReg ( DPC_SRAM_SHIFT_CONTROL, DPC_SRAM_CPUMEMACCESS * ((state)?1:0), DPC_SRAM_CPUMEMACCESS );
}


const DdpErrorCode DPCSRAM::DefineWaveform ( const char * name, const unsigned int size, 
							const unsigned char width, const int mode, address_t address)
{
	SNMDataClass wave;
	//address_t address;
	char * mapName_address = (char *)0;
	
	if ( nametable->IsDefined ( name, WaveNameType ) )
		return DDP_ERROR_WAVEFORM_ALREADY_DEFINED;

	if ( mode != WAVEFORM_MODE_MSB && mode != WAVEFORM_MODE_LSB && mode != WAVEFORM_MODE_PARALLEL)
		return DDP_ERROR_WAVEFORM_INVALID_MODE;

	if ( address == 0xFFFFFFFF ) {
		if ( ( address = Alloc ( WaveNameType, size * ( (width-1) / 16 + 1) ) ) == PMMADDRNOTVALID )
			return DDP_ERROR_WAVEFORM_ALLOCATION_FAILED;
	}

	wave = SNMDataClass ( 6, size, width, mode, address, (const uintptr_t)mapName_address);

	nametable->Add ( name, WaveNameType, wave );

	return DDP_SUCCESS;
}

const BOOL DPCSRAM::VerifyWaveform ( const char * name, const unsigned int size, 
							const unsigned char width, const int mode)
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

const int DPCSRAM::UndefineAllWaveforms ( void )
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
		if ( ((char *)wave.Get ( 4 )) != NULL )
			free ( (char *)wave.Get ( 4 ) );
		nametable->Remove ( list->Name(), WaveNameType );
		list = nametable->List->Tail();
	}

	return c;
}

const int DPCSRAM::Load ( address_t addr, int count, register_t data[] )
{
	CPUAccess ( true );
	AutoIncrement ( true );
	CPUMuxAccess ( true );	//new rev mux access
	CPUMemAccess ( true );	//new rev memory access
	Address ( addr );
	Vector ( count -1 );
	Trigger ( DPC_SRAM_TRIGGER_COUNTER );
	
	for ( int n = 0; n < count; n ++ ) {
		Data ( data[n] );
	}
	
	AutoIncrement ( false );
	CPUAccess ( false );
	CPUMuxAccess ( false );
	CPUMemAccess ( false );

	return 0;
}


const int DPCSRAM::UnLoad ( address_t addr, int count, register_t data[] )
{
	CPUAccess ( true );
	CPUMuxAccess ( true );	//new rev mux access
	CPUMemAccess ( true );	//new rev memory access
	AutoIncrement ( true );
	Address ( addr );
	Vector ( count -1 );
	Trigger ( DPC_SRAM_TRIGGER_COUNTER );
	
	//dummy read
	((DPCBase *)GetBaseBoard())->ClearReg(DPC_SRAM_DATA);
	for ( int n = 0; n < count; n ++ ) {
		data[n] = Data();
	}
	
	AutoIncrement ( false );
	CPUAccess ( false );
	CPUMuxAccess ( false );
	CPUMemAccess ( false );
	
	return 0;
}


const short DPCSRAM::GetWidth ( void ) const
{
	return DPC_SRAM_WIDTH;
}


