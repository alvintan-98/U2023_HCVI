//*****************************************************************************
//            Copyright(C) 2000 StepTech Inc.                                 *
//            All Rights Reserved                                             *
//*****************************************************************************

#ifndef DPC_RRAM_H
#define DPC_RRAM_H

#include "CMemory.h"
#include "Waveform.h"
#include "Source/IDrivers/DynamicDigital/Include/DdpAssert.h"

#define DPC_RRAM_SIZE	4*65536
#define DPC_RRAM_WIDTH	1

#define RRAM_ACQUIRE_BIT		0x1
#define RRAM_ACQUIRE_STOP_BIT	0x2
#define RRAM_ACQUIRE_STOP_MASK	0x3

#define RRAM_AUTOINCREMENT		0x8000
#define RRAM_CPU_ALLOW			0x4000
#define RRAM_SERIAL_BIT			0x2000
#define RRAM_PARALLEL_BIT		0x1000
#define RRAM_SHIFT_COUNTER		0xf0
#define RRAM_CHANNEL_SELECT		0xf


class DDPDLL_API DPCRRAM : public CMemory
{
public:
	DPCRRAM ();

	void address ( address_t address );
	const address_t address ( void );
	void SetData ( dataptr data );
	void GetData ( dataptr data );

//	void load   ( address_t addr, int count, dataptr data );
//	void unload ( address_t addr, int count, dataptr data );

	const DdpErrorCode DefineWaveform ( const char * name, const unsigned int size, 
								const unsigned char width, const int mode,
								address_t address = 0xFFFFFFFF);

	const BOOL VerifyWaveform ( const char * name, const unsigned int size, 
								const unsigned char width, const int mode);

	const int UndefineAllWaveforms ( void );

	void TerminateAcquire ( void );

	const int Load   ( address_t addr, int count, register_t data[] );
	const int UnLoad ( address_t addr, int count, register_t data[] );
	const short GetWidth ( void ) const;

	
protected:
	void Address ( const data_t address );
	const data_t AddressCounter ( void );

	void Vector ( const data_t address );

	void Data ( register_t data );
	const register_t Data ( void );

	void AutoIncrement ( const BOOL state );

	void CPUAccess ( const BOOL state );

	void Mode ( const int state );
	const int Mode ( void );

	const int Channel ( void );
};

#endif // DPC_RRAM_H

