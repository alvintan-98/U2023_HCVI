/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */

//------------------------------------------------------------------------------
// Read a file containing  RF Z cal data.
// Each data line of the file contains a frequency, and ZDATA_SIZE data values.
//------------------------------------------------------------------------------

#include "stdafx.h"
#include "TestExecApi.h"
#include "VectorZFlash.h"
#include "VectorZFile.h"

STISTATUS ReadVectorZFile (const char* fileName, int numFreqs, VectorZData* VectorZCal)
{
    char line[512];
    int i, count;
    VectorZData calLine;
	TRY
	{
	    CStdioFile inFile(fileName, CFile::shareDenyWrite | CFile::modeRead | CFile::typeText);

	    for (i = 0 ; i < 5 ; i++) 
		    inFile.ReadString(line, 512);

	    for (i = 0 ; i < numFreqs ; i++) 
		{
			inFile.ReadString(line, 512);
	        count = sscanf(line,"%lf %lf %lf %lf %lf %lf %lf %lf %lf",
		        &calLine.frequency, &calLine.data[0], &calLine.data[1],
			    &calLine.data[2], &calLine.data[3], &calLine.data[4],
				&calLine.data[5], &calLine.data[6], &calLine.data[7]);
	        if (count != 9)
		        return STISTATUS_ERROR;
			memcpy (&VectorZCal[i], &calLine, sizeof(calLine));
	    }
	}
	CATCH (CFileException, x)
	{
		x->ReportError();
		return STISTATUS_ERROR;
	}
    END_CATCH

    return STISTATUS_OK;
}

