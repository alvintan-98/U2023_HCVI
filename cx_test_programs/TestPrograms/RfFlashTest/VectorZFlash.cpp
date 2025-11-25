/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */

//------------------------------------------------------------------------------
// Write/Read a ZData structure to or from a flash chip.
// A header is placed in page 0 of the flash, data starts with page 1.
// The header contains version, validation, and size information.
//------------------------------------------------------------------------------

#include "stdafx.h"
#include "TestExecApi.h"
#include "RfFlash.h"
#include "StepDll.h"
#include "VectorZFlash.h"

struct RFDutFlashHeader
{
    short version;
    short csum;
    short frequencies;
    char  filler [PAGESIZE - 3 * 2];
};

static void EndianTranslate (unsigned char* data, size_t size)
{
#ifndef WIN32
    unsigned char temp[16];
    int i;
    
    for (i = 0 ; i < size ; i++)
       temp[i] = *(data + (size - 1) - i);
    memcpy(data, temp, size);
#endif
}

static void EndianTranslateCal (int numFreqs, VectorZData* VectorZCal)
{
    int i, j;
    for (i = 0 ; i < numFreqs ; i++)
    {
        EndianTranslate((unsigned char*) &VectorZCal[i].frequency, sizeof(double));
        for (j = 0 ; j < ZDATA_SIZE ; j++)
            EndianTranslate((unsigned char*) &VectorZCal[i].data[j], sizeof(double));
    }
}

STISTATUS ReadVectorZFlash (UINT chip, int numFreqs, VectorZData* VectorZCal)
{
    int i, j;
    size_t dataSize = sizeof (VectorZData) * numFreqs;
    int pages = dataSize / PAGESIZE;
    unsigned char* pagePointer = (unsigned char*) VectorZCal;
    short csum = 0;
    RFDutFlashHeader header;

    // Header page read...
    if (ReadDutFlashPage(chip, 0, (unsigned char*) &header) == STISTATUS_ERROR)
        return STISTATUS_ERROR;
    EndianTranslate((unsigned char*) &header.version    , sizeof(short));
    EndianTranslate((unsigned char*) &header.csum       , sizeof(short));
    EndianTranslate((unsigned char*) &header.frequencies, sizeof(short));
    if (header.version != 1)
        return STISTATUS_ERROR;
    if (header.frequencies != numFreqs)
        return STISTATUS_ERROR;
    // Whole pages
    pages++;
    for (i = 1 ; i < pages ; i++) 
    {
        if (ReadDutFlashPage(chip, i, pagePointer) == STISTATUS_ERROR)
            return STISTATUS_ERROR;
        for (j = 0 ; j < PAGESIZE ; j++)
            csum += pagePointer[j];
        pagePointer += PAGESIZE;
    }
    // Partial page ...
    int partialPageSize = dataSize % PAGESIZE;
    if (partialPageSize)
    {
        unsigned char pageBuff[PAGESIZE];
        memset (pageBuff, 0, sizeof(pageBuff));

        if (ReadDutFlashPage(chip, i, pageBuff) == STISTATUS_ERROR)
            return STISTATUS_ERROR;
        memcpy (pagePointer, pageBuff, partialPageSize);
        for (j = 0 ; j < partialPageSize ; j++)
            csum += pagePointer[j];
    }

    EndianTranslateCal (numFreqs, VectorZCal);

    csum = ~csum;
    if (header.csum != csum)
        return STISTATUS_ERROR;
    return STISTATUS_OK;
}

STISTATUS WriteVectorZFlash(UINT chip, int numFreqs, VectorZData* VectorZCal)
{
    int i, j;
    size_t dataSize = sizeof (VectorZData) * numFreqs;
    int pages = dataSize / PAGESIZE;
    unsigned char* pagePointer = (unsigned char*) VectorZCal;
    short csum = 0;
    RFDutFlashHeader header;

    // Whole pages
    pages++;
    for (i = 1 ; i < pages ; i++) 
    {
        for (j = 0 ; j < PAGESIZE ; j++)
            csum += pagePointer[j];
        if (WriteDutFlashPage(chip, i, pagePointer) == STISTATUS_ERROR)
            return STISTATUS_ERROR;
        pagePointer += PAGESIZE;
    }
    // Partial page ...
    int partialPageSize = dataSize % PAGESIZE;
    if (partialPageSize)
    {
        unsigned char pageBuff[PAGESIZE];
        memset (pageBuff, 0, sizeof(pageBuff));
        memcpy (pageBuff, pagePointer, partialPageSize);

        for (j = 0 ; j < partialPageSize ; j++)
            csum += pageBuff[j];
        if (WriteDutFlashPage(chip, i, pageBuff) == STISTATUS_ERROR)
            return STISTATUS_ERROR;
    }

    csum = ~csum;
    // Header page write...
    header.csum = csum;
    header.version = 1;
    header.frequencies = numFreqs;
    if (WriteDutFlashPage(chip, 0, (unsigned char*) &header) == STISTATUS_ERROR)
        return STISTATUS_ERROR;

    return STISTATUS_OK;
}

int GetVectorZFrequencies (UINT chip)
{
    RFDutFlashHeader header;
    // Header page read...
    if (ReadDutFlashPage(chip, 0, (unsigned char*) &header) == STISTATUS_ERROR)
        return 0;
    EndianTranslate((unsigned char*) &header.version    , sizeof(short));
    EndianTranslate((unsigned char*) &header.frequencies, sizeof(short));
    if (header.version != 1)
        return 0;

    return header.frequencies;
}

