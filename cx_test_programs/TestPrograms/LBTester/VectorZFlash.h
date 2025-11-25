/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */

//------------------------------------------------------------------------------
//------------------------------------------------------------------------------
#include "StepDll.h"

#define ZDATA_SIZE 8
struct VectorZData
{
    double frequency;
    double data[ZDATA_SIZE];
};

struct RFDutFlashHeader
{
    short version;
    short csum;
    short frequencies;
	short upperCsum;
	short collversion;
	char  calloc[3];
    char  filler[PAGESIZE];
};
 
extern int       GetVectorZFrequencies (UINT chip);
extern STISTATUS ReadVectorZFlash (UINT chip, UINT startPage, int numFreqs, VectorZData* VectorZCal);
extern STISTATUS WriteVectorZFlash(UINT chip, UINT startPage, int numFreqs, VectorZData* VectorZCal);
extern STISTATUS WriteFileFlashHeader(UINT chip, UINT Page, char *line);
extern STISTATUS ReadFileFlashHeader(UINT chip, UINT Page, char *line);
