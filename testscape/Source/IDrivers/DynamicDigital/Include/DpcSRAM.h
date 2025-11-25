//*****************************************************************************
//            Copyright(C) 2000 StepTech Inc.                                 *
//            All Rights Reserved                                             *
//*****************************************************************************

#ifndef DPC_SRAM_H
#define DPC_SRAM_H

#include "CMemory.h"
#include "Waveform.h"
#include "Source/IDrivers/DynamicDigital/Include/DdpAssert.h"

#define DPC_SRAM_SIZE	4*65536
#define DPC_SRAM_WIDTH	1

class DDPDLL_API DPCSRAM : public CMemory
{
public:
	DPCSRAM ();

	void address ( address_t address );
	const address_t address ( void );
	void SetData ( dataptr data );
	void GetData ( dataptr data );

//	const BOOL DefineWaveform ( const char * name, const Waveform &Waveform );
	const DdpErrorCode DefineWaveform ( const char * name, const unsigned int size, 
								const unsigned char width, const int mode,
								address_t address = 0xFFFFFFFF);
	const BOOL VerifyWaveform ( const char * name, const unsigned int size, 
								const unsigned char width, const int mode );

	const int UndefineAllWaveforms ( void );

//	const BOOL WriteWaveform ( const char * name, const Waveform &Waveform );
//	const Waveform ReadWaveform ( const char * name ) const;

	const int Load   ( address_t addr, int count, register_t data[] );
	const int UnLoad ( address_t addr, int count, register_t data[] );
	const short GetWidth ( void ) const;
	
protected:
	void Address ( const data_t address );
	const data_t AddressCounter ( void );

	void Vector ( const data_t address );

	void Data ( register_t data );
	const register_t Data ( void );

	void Trigger ( const int state );

	void AutoIncrement ( const BOOL state );

	void Mode ( const int state );
	const int Mode ( void );

	void CPUAccess ( const BOOL state );

	void CPUMuxAccess ( const BOOL state );

	void CPUMemAccess ( const BOOL state );

//private:
//	SNM * wavelist;
};

#endif //DPC_SRAM_H

