//*****************************************************************************
//            Copyright(C) 2000 StepTech Inc.                                 *
//            All Rights Reserved                                             *
//*****************************************************************************

#ifndef DPC_HRAM_H
#define DPC_HRAM_H


#include "CMemory.h"
#include "DdpCommon.h"

#define DPC_HRAM_WIDTH	4

class DDPDLL_API DPCHRAM : public CMemory
{
public:
	DPCHRAM ();

	const register_t GetWidth () { return (DPC_HRAM_WIDTH); } ; 
// HRAM access registers

// low level register access

    void SetAddress (const unsigned short val);


	void  ClrAFR (void);


// pin access support 

    const DDP_PIN_DATA GetPinData (const int chan, const int offset);

	const int Autoincrement(void);

// unformatted memory access
	const int Load   ( address_t addr, int count, register_t data[] );
	const int UnLoad ( address_t addr, int count, register_t data[] );
	const short GetWidth ( void ) const {return DPC_HRAM_WIDTH;};


    

};

#endif //DPC_HRAM_H

