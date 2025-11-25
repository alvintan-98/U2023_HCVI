//*****************************************************************************
//            Copyright(C) 2000 StepTech Inc.                                 *
//            All Rights Reserved                                             *
//*****************************************************************************

#ifndef DPC_ARAM_H
#define DPC_ARAM_H

#include "CMemory.h"
#include "DdpCommon.h"
#include "Waveform.h"
#include "Source/IDrivers/DynamicDigital/Include/DdpAssert.h"

#define DPC_ARAM_SIZE	256*1024
#define DPC_ARAM_WIDTH	1


class DDPDLL_API DPCARAM : public CMemory
{
public:
	DPCARAM ();

	const int Init(void);

// low level register access


    void SetAddress (const unsigned int val);
    virtual void SetData ( dataptr data );
    virtual void GetData ( dataptr data );
// compound ops


	const int Load   ( address_t addr, int count, register_t data[] );
	const int UnLoad ( address_t addr, int count, register_t data[] );
	const short GetWidth ( void ) const {return DPC_ARAM_WIDTH;};

	const DdpErrorCode DefineWaveform (
		const char * name,
		const unsigned int size
		);
	const BOOL VerifyWaveform ( 
		const char * name, 
		const unsigned int size
		);


	const int UndefineAllWaveforms (
		void 
		);


};

#endif // DPC_ARAM_H

