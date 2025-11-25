/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */

//------------------------------------------------------------------------------
// Read a file containing  RF Z cal data.
// Each data line of the file contains a frequency, and ZDATA_SIZE data values.
//------------------------------------------------------------------------------

STISTATUS ReadVectorZFile (const char* fileName, unsigned int numFreqs, VectorZData* VectorZCal);
STISTATUS WriteVectorZFile (const char* fileName, unsigned int numFreqs, VectorZData* VectorZCal);
