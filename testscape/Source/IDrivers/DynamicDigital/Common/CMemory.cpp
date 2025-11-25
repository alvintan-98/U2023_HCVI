//*****************************************************************************
//            Copyright(C) 1999 StepTech Inc.                                 *
//*****************************************************************************



//**************************************************************************
//
// PROJECT:     
// PROGRAM:     
// FILE:			CMemory.cpp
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
#include "CMemory.h"

CMemory::CMemory ( )
{
	heap = new PMM;
	nametable = new SNM;
	m_CurAddr = 0;
}

CMemory::~CMemory ( )
{
	delete heap;
	delete nametable;
}

void CMemory::Reinit ( ) //force memory pointer to location 0
{
	unsigned int m_size = heap->GetSize();
	delete heap;
	delete nametable;

	heap = new PMM;
	heap->Init(m_size);
	nametable = new SNM;
	m_CurAddr = 0;
}

void CMemory::address ( address_t address )
{
	return;
}

const address_t CMemory::address ( void )
{
	return (address_t) -1;
}

void CMemory::SetData ( dataptr data )
{
	return;
}

void CMemory::GetData ( dataptr data )
{ 
	return;
}

//const int CMemory::Load ( address_t addr, int count, register_t data[] )
//{
//	return 0;
//}
//
//const int CMemory::UnLoad ( address_t addr, int count, register_t data[] )
//{
//	return 0;
//}

const address_t CMemory::Alloc ( process_t process, address_t size, address_t module )
{
	char Name[] = "Process";
	address_t newaddr;
	SNMDataClass data;

	if ( !module )
	{
		newaddr = heap->alloc ( size );
	}
	else
	{
		newaddr = heap->modalloc ( size, module );
	}

	if ( nametable->IsDefined ( Name, process, 1 ) )
	{
		data = nametable->Get ( Name, process, 1 );
		data >>= 1;
		data.Set ( 0, newaddr );
		nametable->Update ( Name, process, 1, data );
	}
	else
	{
		data = newaddr;
		nametable->Add ( Name, process, 1, data );
	}

	return newaddr;
}

void CMemory::Free ( process_t process, address_t ptr )
{
	char Name[] = "Process";
	SNMDataClass data;
	int i;

	if ( ! nametable->IsDefined ( Name, process, 1 ) )
		return;

	data = nametable->Get ( Name, process, 1 );

	for ( i = 0; i < data.Size (); i++ )
	{
		if ( data.Get(i) == ptr )
		{
			heap->free ( ptr );
			if ( data.Size () == 1 )
			{
				nametable->Remove ( Name, process, 1 );
			}
			else
			{
				data.Delete (i);
				nametable->Update ( Name, process, 1, data );
			}

			return;
		}
	}

	return; // It's not here;
}

unsigned int CMemory::Size ( process_t process, address_t ptr )
{
	char Name[] = "Process";
	SNMDataClass data;
	int i;

	if ( ! nametable->IsDefined ( Name, process, 1 ) )
		return 0;

	data = nametable->Get ( Name, process, 1 );

	for ( i = 0; i < data.Size (); i++ )
	{
		if ( data.Get(i) == ptr )
		{
			return heap->size ( ptr );
		}
	}

	return 0; // It's not here;
}
	
unsigned int CMemory::Size ( process_t process )
{
	char Name[] = "Process";
	SNMDataClass data;
	int i;
	unsigned int size = 0;

	if ( ! nametable->IsDefined ( Name, process, 1 ) )
		return 0;	// Well, it's not here...

	data = nametable->Get ( Name, process, 1 );

	for ( i = 0; i < data.Size (); i++ )
	{
		size += heap->size ( data.Get(i) );
	}

	return size;
}

void CMemory::FreeAll ( process_t process )
{
	char Name[] = "Process";
	SNMDataClass data;
	int i;

	if ( ! nametable->IsDefined ( Name, process, 1 ) )
		return;	// Well, it's not here...

	data = nametable->Get ( Name, process, 1 );

	for ( i = 0; i < data.Size (); i++ )
	{
		heap->free ( data.Get(i) );
	}

	nametable->Remove ( Name, process, 1 );

	return;
}

void CMemory::InitHeap ( address_t size )
{
	heap->Init ( size );
}

void CMemory::SetCurAddr ( const unsigned int addr )
{
	m_CurAddr = addr;
	return;
}
	
const unsigned int CMemory::GetCurAddr ( void )
{
	return m_CurAddr;
}

