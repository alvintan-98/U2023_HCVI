
/* *****************************************************************************
    Copyright (C) LTX 1989.  All rights reserved.      

    File: ev_dma_prims.cxx

    Created:  Todd Kemmerling, Date 4/7/92

    Purpose: RTTS routines that excercise the tpatp dma and pattern decompress
             hardware at the same time.

    Example:

    Performance:

    Bugs:

    Limitations and Side Effects:

    Coding and Maintenance Information:

    History:


   ***************************************************************************** */


#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include "rtts_stubs.h"


static int32 *DatalogInfo = NULL;
static int32 DatalogIndex = 0;
static int32 NewRun = 1;

static void mymemset( char *data , int value, int length )
{
    for ( int i = 0; i < length; i++ )
        data[i] = (char)value;
}

static void mymemcpy( char *dest , char *targ , int length )
{
    for ( int i = 0; i < length; i++ )
        dest[i] = targ[i];
}

void InsertDiagDatalog( int32 resource , int32 expect , int32 actual )
{
    if (( DatalogInfo ) && ( NewRun ))
        {
            int r_elements = 3 * 1024 * sizeof(int32);
            mymemset( (char *)DatalogInfo , 0 , r_elements );
            delete[] DatalogInfo;
            DatalogInfo = NULL;
            DatalogIndex = 0;
            NewRun = 0;
        }

    if ( DatalogInfo == NULL )
    {
       DatalogInfo = new int32 [ 3 * 1024 ];
       memset( DatalogInfo, 0, sizeof( int32[3*1024] ));
    }
    if ( DatalogIndex == 1024 )
        return;

//     *( DatalogInfo + ( DatalogIndex * 3 )) = resource;
//     *( DatalogInfo + ( DatalogIndex * 3 ) + 1 ) = expect;
//     *( DatalogInfo + ( DatalogIndex * 3 ) + 2 ) = actual;
    DatalogInfo[ DatalogIndex * 3 ] = resource;
    DatalogInfo[( DatalogIndex * 3 ) + 1 ] = expect;
    DatalogInfo[( DatalogIndex * 3 ) + 2 ] = actual;
    DatalogIndex++;
}

    
int32 tr_diag_datalog(tr_tpa_number , void *results, tr_read_block_size r_elements )
{

    mymemcpy( (char *)results , (char *)DatalogInfo , r_elements );
    int32 r_value = DatalogIndex;
    DatalogIndex = 0;
    NewRun = 1;
    return( r_value  ); /* number of failures */
}

void tr_diag_dma_decompress( int32 Command ,
                            int32 Instance ,
                            void *Data , 
                            tr_send_block_size DataBlockSize,
                            int32 PatternTwoOffset,
                            int32 StoredOffset
                            )
{
    Command = 0;
    Instance = 0;
    Data = (char *)0;
    DataBlockSize = 0;
    PatternTwoOffset = 0;
    StoredOffset = 0;
}

