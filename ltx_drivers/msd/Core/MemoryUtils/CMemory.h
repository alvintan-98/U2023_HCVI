#ifndef CMEMORY_H
#define CMEMORY_H


#include "PMM.h"
#include "DdpAssert.h"
#include "SNM.h"
#include "CBoard.h"
#include "Source/IDrivers/DynamicDigital/Include/DynamicDigital.h"

typedef unsigned int address_t;
typedef unsigned int data_t;
typedef unsigned int *dataptr;
typedef unsigned short process_t;

#define MemoryType		1

class DDPDLL_API CMemory : public BaseReference
{
public:
	CMemory ();
	~CMemory ();
	void Reinit();

	virtual void address ( address_t address );
	virtual const address_t address ( void );
	virtual void SetData ( dataptr data );
	virtual void GetData ( dataptr data );

	virtual const int Load   ( address_t addr, int count, register_t data[] ) = 0;
	virtual const int UnLoad ( address_t addr, int count, register_t data[] ) = 0;
	virtual const short GetWidth ( void ) const = 0;

	// Even next functions declared virtual, this is not recomended to try to overwrite them

	virtual const address_t Alloc ( process_t process, address_t size, address_t module = 0 );	// Allocate area
	virtual void Free ( process_t process, address_t ptr );			// Free area, this function would fail if ptr doesn't belong to the process
																	// Also, ptr should be exactly the same as returned by Alloc
	virtual void FreeAll ( process_t process );						// This would free all blocks allocated by the process.
	virtual unsigned int Size ( process_t process, address_t ptr );
	virtual unsigned int Size ( process_t process );

	virtual void SetCurAddr ( const unsigned int addr );
	virtual const unsigned int GetCurAddr ( void );

protected:

	int nwords;
	int	width;

	unsigned int m_CurAddr;

	// Even next functions declared virtual, this is not recomended to try to overwrite them

	virtual void InitHeap ( address_t size );

	SNM * nametable;	
	PMM * heap;

};

#endif //CMEMORY_H


