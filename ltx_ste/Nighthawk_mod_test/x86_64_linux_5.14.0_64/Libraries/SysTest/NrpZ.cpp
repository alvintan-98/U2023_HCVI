#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <math.h>

#include "nrplib.h"

#define _MAX_PATH 255

/*===========================================================================*/
/* Function: Watt2dBm                                                        */
/* Purpose:  convert power value from Watt to dBm                            */
/*                                                                           */
/*===========================================================================*/
double Watt2dBm( double dW )
{
	if ( dW < 1.0e-14 )
        return -110.0;
    
    return 10.0 * log10( dW ) + 30.0;
}

/* METHOD ******************************************************************
 *
 *  ReportError
 *  Retrieve the error text for an error and display it
 *
 * @precondition    None
 * @postcondition   None
 * @side_effects    None
 *
 * @param           iErr    - Error number to display the text for
 *
 * @return          None
 * @exception  
 ***************************************************************************/
void ReportError( long iErr )
{
    long  iLen    = NrpGetErrorText( iErr, NULL, 0 );   // Just retrieve length
    char *pcText = new char[ iLen + 1 ];
    
    NrpGetErrorText( iErr, pcText, iLen + 1 );

    printf( "Error: <%s>\n", pcText );

    delete [] pcText;
}



/* METHOD ******************************************************************
 *
 *  StoreBinBuffer
 *  Stores the contents of a binary buffer in a temporary file
 *
 * @precondition    None
 * @postcondition   None
 * @side_effects    None
 *
 * @param           pBuf    - Pointer to the buffer with binary data
 *                  lCount  - Number of bytes in buffer
 *
 * @return          None
 * @exception  
 ***************************************************************************/
void StoreBinBuffer( unsigned char *pBuf, long lCount )
{
    char  szFilename[ _MAX_PATH ];
    int    iFh = 0;

    snprintf( szFilename, _MAX_PATH, "binbuf.bin" );

    iFh = open( szFilename, O_CREAT | O_RDWR );
    if ( iFh )
    {
        write( iFh, pBuf, lCount );
        close( iFh );
    }
}



/* METHOD ******************************************************************
 *
 *  OpenFirstSensor
 *  Opens the first sensor found on the USB
 *
 * @precondition    None
 * @postcondition   None
 * @side_effects    None
 *
 * @param           plSession   - Pointer to a session handle (returning)
 *
 * @return          A possible error code
 * @exception  
 ***************************************************************************/
long OpenFirstSensor( long * plSession )
{
    long    lListEntries;
    long    lIsConnected;
    char    szName[ 128 ];
    char    szType[ 128 ];
    char    szModel[ 128 ];
    char    szSerial[ 128 ];
    char    szDescriptor[ 256 ];

    memset( szDescriptor, 0, sizeof( szDescriptor ) );

    NrpLockDeviceList();
    NrpGetDeviceListLength( &lListEntries );


    for ( long l = 0; l < lListEntries; l++ )
    {
    	NrpGetDeviceInfo( l, szName, szType, szSerial, &lIsConnected );
    	strcpy( szModel, szType );

        if ( lIsConnected != 0 )
            NrpGetResourceName( l, szDescriptor, 256 );

    }

    long lError = NrpOpenSensor( "*", plSession );

    if ( lError == NRP_SUCCESS )
    {
        printf ( "NRP Sensor %s opened\n", szDescriptor );
    }
    else
    {
        printf ( "Cannot open an NRP Sensor...\n" );
    }

    return lError;

}


/* METHOD ******************************************************************
 *
 *  main
 *  Main program
 *
 * @precondition    None
 * @postcondition   None
 * @side_effects    None
 *
 * @param           lSession   - session handle
 *
 * @return          None
 * @exception  
 ***************************************************************************/
const int ST_IDLE   = 0;
const int ST_INIT   = 1;
const int ST_RESULT = 2;
const int ST_READ   = 3;












