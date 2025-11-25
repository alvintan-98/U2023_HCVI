/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */

//------------------------------------------------------------------------------
// Read a file containing  RF Z cal data.
// Each data line of the file contains a frequency, and ZDATA_SIZE data values.
//------------------------------------------------------------------------------

#include <stdio.h>
#include <cstring>
#include <memory.h>
#include "VectorZFlash.h"

unsigned int ReadVectorZFile( const char *path, unsigned int numFreqs, VectorZData *VectorZCal )
{
	FILE *f = 0;

	if ( !(path && (f = fopen(path, "rt"))) )
		return 0;

	const unsigned int sz = 512;
    char line[sz];
    unsigned int i;
    VectorZData calLine;

	
	for ( i = 0;  i < 5;  i++ ) 
		fgets( line, sz, f );

	for ( i = 0;  i < numFreqs && fgets(line, sz, f);  i++ )
	{
		unsigned int count = sscanf( line, "%lf %lf %lf %lf %lf %lf %lf %lf %lf",
		    &calLine.frequency, &calLine.data[0], &calLine.data[1],
			&calLine.data[2], &calLine.data[3], &calLine.data[4],
			&calLine.data[5], &calLine.data[6], &calLine.data[7]);

	    if ( count != 9 )
		    break;

		memcpy( &VectorZCal[i], &calLine, sizeof(calLine) );
	}

	fclose( f );

    return i;
}

