#if _MSC_VER > 1000
#pragma once
#endif
#ifndef RF16LIB_VECTORZFLASH_H
#define RF16LIB_VECTORZFLASH_H


#include "RfFlash.h"

struct VectorZData
{
	double frequency;
	double data[8];	// 4 S-parameter pairs (Re & Im)
};
enum { s11_r, s11_i, s21_r, s21_i, s12_r, s12_i, s22_r, s22_i };

union RFDutFlashHeader {
	struct DUTheaderrData {
		short version;
		short csum;
		short frequencies;
		short upperCsum;
		short collversion;
		char  calloc[3];
	}				DataStruct;
	unsigned char	DataRaw[iFlashPageSize];
};
 
unsigned int GetVectorZFrequencies( unsigned int chip );
bool ReadVectorZFlash( unsigned int chip, unsigned int startPage, unsigned int numFreqs, VectorZData *VectorZCal );
#endif // RF16LIB_VECTORZFLASH_H
