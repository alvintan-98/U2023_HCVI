/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */

//------------------------------------------------------------------------------
// Write/Read a ZData structure to or from a flash chip.
// A header is placed in page 0 of the flash, data starts with page 1.
// The header contains version, validation, and size information.
//------------------------------------------------------------------------------

#include "TestExecApi.h"
#include "VectorZFlash.h"


static void EndianTranslate( unsigned char *data, size_t size )
{
#if !defined( WIN32 ) && !defined( __i386__ )
	const unsigned int buf_sz = 2*sizeof(double); 
	unsigned char buf[buf_sz];
	assert( size <= buf_sz );

	for ( unsigned int i = 0; i < size; i++ )
		buf[i] = *(data + (size - 1) - i);

	memcpy( data, buf, size );
#endif
}

static void EndianTranslateCal( unsigned int numFreqs, VectorZData *VectorZCal )
{
	for ( unsigned int i = 0;  i < numFreqs;  i++ )
	{
		unsigned int data_sz = sizeof(VectorZCal[i].data) / sizeof(VectorZCal[i].data[0]);

		EndianTranslate( (unsigned char*) &VectorZCal[i].frequency, sizeof(VectorZCal[i].frequency) );

		for ( unsigned int j = 0;  j < data_sz;  j++ )
			EndianTranslate((unsigned char*) &VectorZCal[i].data[j], sizeof(VectorZCal[i].data[0]));
	}
}

bool ReadVectorZFlash( unsigned int chip, unsigned int startPage, unsigned int numFreqs, VectorZData *VectorZCal )
{
	RFDutFlashHeader header;
	assert( sizeof(header) == iFlashPageSize );

	// Header page read...
	ReadDutFlashPage( chip, 0, header.DataRaw );
	EndianTranslate((unsigned char*) &header.DataStruct.version    , sizeof(header.DataStruct.version));
	EndianTranslate((unsigned char*) &header.DataStruct.csum       , sizeof(header.DataStruct.csum));
	EndianTranslate((unsigned char*) &header.DataStruct.upperCsum  , sizeof(header.DataStruct.upperCsum));
	EndianTranslate((unsigned char*) &header.DataStruct.frequencies, sizeof(header.DataStruct.frequencies));

	if ( (header.DataStruct.version != 1)  ||
		 (header.DataStruct.frequencies != static_cast<short>(numFreqs)) )
		return false;

	// Whole pages
	size_t dataSize = sizeof(VectorZData) * numFreqs;
	unsigned int pages = dataSize / iFlashPageSize;
	pages++;
	unsigned char *pagePointer = (unsigned char*) VectorZCal;
	unsigned int i = startPage;
	short csum = 0;

	for ( ;  i < startPage + pages - 1;  i++ )
	{
		ReadDutFlashPage( chip, i, pagePointer );

		for ( unsigned int j = 0;  j < iFlashPageSize;  j++ )
			csum += pagePointer[j];

		pagePointer += iFlashPageSize;
	}

	// Partial page ...
	unsigned int partialPageSize = dataSize % iFlashPageSize;
	if ( partialPageSize )
	{
		unsigned char pageBuff[iFlashPageSize];

		ReadDutFlashPage( chip, i, pageBuff );
		memcpy( pagePointer, pageBuff, partialPageSize );

		for ( unsigned int j = 0;  j < partialPageSize;  j++ )
			csum += pagePointer[j];
	}

	EndianTranslateCal( numFreqs, VectorZCal );
	csum = ~csum;

	if ( (startPage > 1  &&  header.DataStruct.upperCsum != csum)  ||
		 (startPage <= 1  &&  header.DataStruct.csum != csum) )
		return false;

	return true;
}



unsigned int GetVectorZFrequencies( unsigned int chip )
{
	RFDutFlashHeader header;
	assert( sizeof(header) == iFlashPageSize );

	ReadDutFlashPage( chip, 0, header.DataRaw );
	EndianTranslate((unsigned char*) &header.DataStruct.version    , sizeof(header.DataStruct.version));
	EndianTranslate((unsigned char*) &header.DataStruct.frequencies, sizeof(header.DataStruct.frequencies));

	return header.DataStruct.version == 1 ? header.DataStruct.frequencies : 0;
}

