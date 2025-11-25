/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */

//------------------------------------------------------------------------------
// Read a file containing  RF Z cal data.
// Each data line of the file contains a frequency, and ZDATA_SIZE data values.
//------------------------------------------------------------------------------

#include "StdAfx.h"
#include "TestExecApi.h"
#include "VectorZFlash.h"

#ifdef WIN32
STISTATUS ReadVectorZFile (const char* fileName, unsigned int numFreqs, VectorZData* VectorZCal)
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

STISTATUS WriteVectorZFile (const char* fileName, unsigned int numFreqs, VectorZData* VectorZCal)
{
	TRY
	{
		char line[512];
	    CStdioFile outFile(fileName, CFile::shareDenyWrite | CFile::modeWrite | CFile::typeText);

	    for ( unsigned int i = 0;  i < numFreqs;  i++ ) 
		{
		    VectorZData *calLine = &VectorZCal[i];

			sprintf( line, "%lf %lf %lf %lf %lf %lf %lf %lf %lf\n",
					calLine->frequency, calLine->data[0], calLine->data[1],
				    calLine->data[2], calLine->data[3], calLine->data[4],
					calLine->data[5], calLine->data[6], calLine->data[7] );

			outFile.WriteString( line );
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
#endif

#ifndef WIN32
// CStdioFile::ReadString analog
static int read_string_from_file( FILE *src, char *buf, unsigned int len )
{
	ASSERT( buf );
	unsigned int i;

	len--;

	for ( i = 0;  i < len;  i++ ) {

		fscanf( src, "%c", &buf[i] );

		if ( buf[i] == '\n' ) {
			buf[++i] = '\0';
			return i;
		}
	}

	buf[i] = '\0';
	return i;
}


STISTATUS ReadVectorZFile (const char* fileName, unsigned int numFreqs, VectorZData* VectorZCal)
{
	const unsigned int sz = 512;
    char line[sz];
    unsigned int i;
    VectorZData calLine;

	FILE *file = fopen( fileName, "rt" );

	if ( !file )
		return STISTATUS_ERROR;

	for ( i = 0;  i < 5;  i++ )
		read_string_from_file( file, line, sz );

	for ( i = 0;  i < numFreqs;  i++ ) {

		int retval = fscanf( file, "%lf %lf %lf %lf %lf %lf %lf %lf %lf",
							&calLine.frequency, &calLine.data[0], &calLine.data[1],
							&calLine.data[2], &calLine.data[3], &calLine.data[4],
							&calLine.data[5], &calLine.data[6], &calLine.data[7] );

	    if ( retval == EOF || retval != 9 )
		    return STISTATUS_ERROR;

		memcpy( &VectorZCal[i], &calLine, sizeof(calLine) );
	}

    return STISTATUS_OK;
}


STISTATUS WriteVectorZFile (const char* fileName, unsigned int numFreqs, VectorZData* VectorZCal)
{
	FILE *file = fopen( fileName, "wt" );

	if ( !file )
		return STISTATUS_ERROR;

	for ( unsigned int i = 0;  i < numFreqs;  i++ ) {

		VectorZData *calLine = &VectorZCal[i];

		fprintf( file, "%lf %lf %lf %lf %lf %lf %lf %lf %lf\n",
				calLine->frequency, calLine->data[0], calLine->data[1],
				calLine->data[2], calLine->data[3], calLine->data[4],
				calLine->data[5], calLine->data[6], calLine->data[7] );
	}

	fclose( file );

    return STISTATUS_OK;
}
#endif
