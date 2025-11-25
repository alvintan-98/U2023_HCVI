/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */

//------------------------------------------------------------------------------
//------------------------------------------------------------------------------

#define ZDATA_SIZE 8
struct VectorZData
{
    double frequency;
    double data[ZDATA_SIZE];
};
 
int       GetVectorZFrequencies (UINT chip);
STISTATUS ReadVectorZFlash (UINT chip, int numFreqs, VectorZData* VectorZCal);
STISTATUS WriteVectorZFlash(UINT chip, int numFreqs, VectorZData* VectorZCal);
