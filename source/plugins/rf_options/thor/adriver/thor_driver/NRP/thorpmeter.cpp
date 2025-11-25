/*************************************************************************\
* (c) Copyright 2019-2019, Cohu Inc.                                      *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in         *
*   writing by Cohu, you have no license to use or exploit this           *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of Cohu.                   *
*   All Rights Reserved.                                                  *
\*************************************************************************/

#include "thorpmeter.h"


#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <math.h>

#include "nrplib.h"

using namespace LTXC;

#define _MAX_PATH 255

/*===========================================================================*/
/* Function: Watt2dBm                                                        */
/* Purpose:  convert power value from Watt to dBm                            */
/*                                                                           */
/*===========================================================================*/
double Watt2dBm(double dW)
{
    if(dW < 1.0e-14)
        return -110.0;

    return 10.0 * log10(dW) + 30.0;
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
void ReportError(long iErr)
{
    long  iLen    = R_AND_S::NrpGetErrorText(iErr, NULL, 0);     // Just retrieve length
    char *pcText = new char[ iLen + 1 ];

    R_AND_S::NrpGetErrorText(iErr, pcText, iLen + 1);

    printf("Error: <%s>\n", pcText);

    delete [] pcText;
}


/* METHOD ******************************************************************
 *
 *  DisplayBinBuffer
 *  Displays the contents of a binary buffer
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
void DisplayBinBuffer(unsigned char *pBuf, long lCount)
{
    for(long l = 0; l < lCount; l++)
    {
        printf("%02x ", pBuf[ l ]);

        if((l % 8) == 7)
            printf("  ");

        if((l % 16) == 15)
            printf("\n");

    }

    printf("\n");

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
void StoreBinBuffer(unsigned char *pBuf, long lCount)
{
    char  szFilename[ _MAX_PATH ];
    int    iFh = 0;

    snprintf(szFilename, _MAX_PATH, "binbuf.bin");

    iFh = open(szFilename, O_CREAT | O_RDWR);
    if(iFh)
    {
        write(iFh, pBuf, lCount);
        close(iFh);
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
long OpenFirstSensor(long *plSession)
{
    long    lListEntries;
    long    lIsConnected;
    char    szName[ 128 ];
    char    szType[ 128 ];
    char    szModel[ 128 ];
    char    szSerial[ 128 ];
    char    szDescriptor[ 256 ];

    memset(szDescriptor, 0, sizeof(szDescriptor));

    R_AND_S::NrpLockDeviceList();
    R_AND_S::NrpGetDeviceListLength(&lListEntries);


    for(long l = 0; l < lListEntries; l++)
    {
        R_AND_S::NrpGetDeviceInfo(l, szName, szType, szSerial, &lIsConnected);
        strcpy(szModel, szType);

        if(lIsConnected != 0)
            R_AND_S::NrpGetResourceName(l, szDescriptor, 256);

    }

    long lError = R_AND_S::NrpOpenSensor("*", plSession);

    if(lError == NRP_SUCCESS)
    {
        printf("NRP Sensor %s opened\n", szDescriptor);
    }
    else
    {
        printf("Cannot open an NRP Sensor...\n");
    }

    return lError;

}


/* METHOD ******************************************************************
 *
 *  ReadDeviceResult
 *  Read return type information from sensore and retrieve the appropriate
 *  data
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
double ReadDeviceResult(long lSession)
{
    long            l1,l2,l3;
    float           f1,f2,f3;
    long            lCount;
    long            lDummy;
    long            lGetDataError;
    long            lDataType = -1L;
    long            lGroupNo  = -1L;
    long            lParamNo  = -1L;
    float           *pfArray  = 0;
    char            *pcBuf    = 0;
    unsigned char   *pBinBuf  = 0;
    double  value = 999.9;

    // Get type of next data to fetch
    lGetDataError = R_AND_S::NrpGetData(lSession, &lDataType, &lGroupNo, &lParamNo);

    while(NRP_SUCCESS == lGetDataError)
    {

        //   if ( lDataType >0 )
        //       printf( "GrpNo: %2ld, ParmNo: %2ld ", lGroupNo, lParamNo );

        switch(lDataType)       // Select action by resulting data type
        {
            case R_AND_S::DATA_FLOATARRAY:
                R_AND_S::NrpGetFloatArrayLength(lSession, &lCount);

                pfArray = new float[ lCount ];
                R_AND_S::NrpGetFloatArray(lSession, pfArray, lCount, &lDummy);

                printf("\rFLOATARRAY\r\n");
                //                for ( long l = 0;  l < lCount; l++ )
                //                    printf( "%d\t  %e\r\n", l, pfArray[ l ] );
                delete [] pfArray;
                break;


            case R_AND_S::DATA_BINARYBLOCK:
                lCount  = R_AND_S::NrpGetBinaryResult(lSession, NULL, 0, &lDummy);
                pBinBuf = new unsigned char[ lCount ];

                printf("Binary block has %ld bytes\n", lCount);

                R_AND_S::NrpGetBinaryResult(lSession, pBinBuf, lCount, &lDummy);

                // DisplayBinBuffer( BinBuf, count );
                StoreBinBuffer(pBinBuf, lCount);
                delete [] pBinBuf;
                break;


            case R_AND_S::DATA_STRING:
                lCount = R_AND_S::NrpGetStringResult(lSession, NULL, 0);
                pcBuf  = new char [ lCount + 1 ];
                R_AND_S::NrpGetStringResult(lSession, pcBuf, lCount);
                pcBuf[ lCount ] = 0;

                printf("STRING: '%s'\r\n", pcBuf);

                delete[] pcBuf;
                break;


            case R_AND_S::DATA_FLOATPARAM:
                R_AND_S::NrpGetFloatResult(lSession, &f1, &f2, &f3);
                printf("FLOATPARAM 1,2,3: %e; %e; %e\r\n", f1, f2, f3);

                break;


            case R_AND_S::DATA_FLOATRESULT:
                R_AND_S::NrpGetFloatResult(lSession, &f1, &f2, &f3);

                value = Watt2dBm(f1);
                //  printf( "FLOATRESULT 1,2,3: %e; %e; %e\r\n", Watt2dBm(f1), f2, f3 );

                break;


            case R_AND_S::DATA_FLOATLIMIT:
                R_AND_S::NrpGetFloatResult(lSession, &f1, &f2, &f3);

                //    printf( "FLOATLIMIT 1,2,3: %e; %e; %e\r\n", f1, f2, f3 );

                break;


            case R_AND_S::DATA_LONGPARAM:
                R_AND_S::NrpGetLongResult(lSession, &l1, &l2, &l3);

                //  printf( "LONGPARAM 1,2,3: %ld; %ld; %ld\r\n", l1, l2, l3 );

                break;


            case R_AND_S::DATA_LONGLIMIT:
                R_AND_S::NrpGetLongResult(lSession, &l1, &l2, &l3);

                //    printf( "LONGLIMIT 1,2,3: %ld; %ld; %ld\r\n", l1, l2, l3);

                break;


            case R_AND_S::DATA_BITFIELDPARAM:
                R_AND_S::NrpGetBitfieldResult(lSession, &l1, &l2, &l3);

                //   printf( "BITFIELD 1,2,3: %ld; %ld; %ld\r\n", l1, l2, l3 );

                break;


            case R_AND_S::DATA_BITFIELDFEATURE:
                R_AND_S::NrpGetBitfieldResult(lSession, &l1, &l2, &l3);

                //    printf( "FEATURE: 0x%X, 0x%X, 0x%X\r\n", l1, l2, l3 );

                break;


            default:
                printf("\r\n");

                break;

        } // switch ( data type )

        // Get next data type and group/parameter:
        lGetDataError = R_AND_S::NrpGetData(lSession, &lDataType, &lGroupNo, &lParamNo);

    } // while ( lGetDataError == NRP_SUCCESS )

    return(value);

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

double MeasurePowerMeter(double freq)
{
    long    lSession;
    long    lError;
    int     iState;
    double result = 999.9;

    // Establish Connection to USB-Driver
    R_AND_S::NrpOpenDriver();

    // For the sake of simplicity, we make the assumption
    // that only one Sensor is connected, or it would be
    // okay to use any Sensor found
    lError = OpenFirstSensor(&lSession);

    // If a Sensor could not have been opened, tell the user...
    ReportError(lError);

    // ...and exit
    if((NRP_SUCCESS != lError) || (lSession == 0))
    {
        // It is very important to close the driver before exiting!!!
        R_AND_S::NrpCloseDriver();
        return -1;
    }


    // Discard all messages for the Sensor
    R_AND_S::NrpEmptyAllBuffers(lSession);

    // Now sending some reasonable settings to the Sensor
#if 0
    R_AND_S::NrpSendCommand(lSession, "*idn?",                   1000);     // Identification
    R_AND_S::NrpSendCommand(lSession, "sens:func \"power:avg\"", 1000);     // Power-Average mode
    R_AND_S::NrpSendCommand(lSession, "sens:aver:count 256",     1000);     // Setting depth of Avg Filter
    R_AND_S::NrpSendCommand(lSession, "sens:aver:stat on",       1000);     // Setting Avg Filter ON
    R_AND_S::NrpSendCommand(lSession, "trig:sour imm",           1000);     // Immediate trigger
    //  R_AND_S::NrpSendCommand( lSession, "sens:aux minmax",         1000 );   // We want Min/Max values also
#else
    //  R_AND_S::NrpSendCommand( lSession, "*idn?",                      1000 );   // Identification
    R_AND_S::NrpSendCommand(lSession, "sens:func \"power:avg\"",    1000);     // Power-Average mode
    R_AND_S::NrpSendCommand(lSession, "sens:aver:count 8",          1000);     // Setting depth of Avg Filter
    R_AND_S::NrpSendCommand(lSession, "sens:aver:stat on",          1000);     // Setting Avg Filter ON
    R_AND_S::NrpSendCommand(lSession, "sens:pow:avg:smo:stat on",   1000);     // Set Smoothing
    R_AND_S::NrpSendCommand(lSession, "sens:aver:count:auto:mtime 0.04", 1000);     // 40ms Averaging

    char buf[255];
    sprintf(buf, "sens:freq %f", freq);
    R_AND_S::NrpSendCommand(lSession, buf             ,             1000);     // Set Frequency
    R_AND_S::NrpSendCommand(lSession, "sens:range:auto on",         1000);     // Set Range
    R_AND_S::NrpSendCommand(lSession, "trig:sour imm",              1000);     // Immediate trigger
#endif                                                                   //   (not all sensors do supply
    //    min/max values though!)


    // R_AND_S::NrpSendCommand( lSession, "sens:pow:avg:aper 2e-3", 1000 );


    // Now READING data from sensor...
    // -------------------------------
    long lDataCount = 0;



    iState = ST_IDLE;               // we start in 'idle' state

    unsigned int nMeas = 0;         // no measurements (so far)


    while(nMeas < 5)              // we're going to make 1 measurement
    {
        switch(iState)
        {
            case ST_IDLE:           // Go to the 'init' state
                iState = ST_INIT;
                break;

            case ST_INIT:           // Starting an immediate measurement
                R_AND_S::NrpSendCommand(lSession, "init:imm", 1000);
                iState = ST_RESULT;
                break;

            case ST_RESULT:         // Check for a result being available
                lDataCount = 0;
                lError = R_AND_S::NrpDataAvailable(lSession, &lDataCount);
                if(lDataCount > 0)
                    iState = ST_READ;
                break;

            case ST_READ:           // Read result
                result = ReadDeviceResult(lSession);
                nMeas++;            // Count the total measurements
                iState = ST_INIT;   // Go back to measurement start
                break;
        }

    }

    // It is very important to close the driver before exiting!!!
    R_AND_S::NrpCloseDriver();

    return result;
}

////////////////////////////////////////////////////
NhPowerMeter::NhPowerMeter()
{
    Session = 0;
    meterOpened = false;
    //    ClosePowerMeter();
    //    OpenPowerMeter();
    //    IdString.clear();
    //    long sts = Init();
    //    if(sts!=METER_OK)
    //        ClosePowerMeter();

}
NhPowerMeter::~NhPowerMeter()
{
    //    ClosePowerMeter();
    meterOpened = false;
    IdString.clear();

}
int NhPowerMeter::OpenPowerMeter()
{
    Session = 0;
    meterOpened = false;
    ClosePowerMeter();

    R_AND_S::NrpOpenDriver();
    long error = OpenFirstSensor(&Session);
    if((NRP_SUCCESS != error) || (Session == 0))
    {
        ReportError(error);
        ClosePowerMeter();
        meterOpened = false;
        return(METER_ERROR);
    }
    meterOpened = true;
    return(METER_OK);
}

int NhPowerMeter::ClosePowerMeter()
{
    // printf("Closing Meter\n");
    R_AND_S::NrpCloseDriver();
    Session = 0;
    meterOpened = false;

    return(METER_OK);
}
int NhPowerMeter::Init()
{
    //long DataType, GroupNo, ParamNo, Count;

    R_AND_S::NrpEmptyAllBuffers(Session);

    if(!meterOpened)
    {
        fprintf(stderr, "Error: Meter not opened!\n");
        return(METER_ERROR);
    }


    R_AND_S::NrpSendCommand(Session, "*idn?",                      1000);     // Identification

    IdString = ReadStringResult(Session);
    //R_AND_S::NrpGetData( Session, &DataType, &GroupNo, &ParamNo );

    // if(DataType!=R_AND_S::DATA_STRING)
    if(IdString.length() == 0)
    {
        fprintf(stderr, "Error: Unable to ID Power meter. Failed to Initialize!\n");
        return(METER_INIT_ERROR);
    }

    //    Count = R_AND_S::NrpGetStringResult( Session, NULL, 0 );  //Get Size
    //    char *buf  = new char [ Count + 1 ];
    //    R_AND_S::NrpGetStringResult(Session, buf, Count );
    //    buf[ Count ] = '\0';
    //    IdString = buf;
    //    delete[] buf;

    // printf("ID = %s\n", IdString.c_str());

    std::vector<std::string> idtokens = split_csv_string(IdString);
    Manufacturer    = idtokens[0];
    Model           = idtokens[1];
    Serial          = idtokens[2];
    FwVersion       = idtokens[3];

    //Setup
    R_AND_S::NrpSendCommand(Session, "sens:func \"power:avg\"",    1000);     // Power-Average mode
    R_AND_S::NrpSendCommand(Session, "sens:aver:count 1",          1000);     // Setting depth of Avg Filter
    R_AND_S::NrpSendCommand(Session, "sens:aver:stat on",          1000);     // Setting Avg Filter ON
    R_AND_S::NrpSendCommand(Session, "sens:pow:avg:smo:stat off",   1000);     // Set Smoothing
    R_AND_S::NrpSendCommand(Session, "sens:aver:count:auto:mtime 0.04",  1000);     // 40ms Averaging
    R_AND_S::NrpSendCommand(Session, "sens:aver:count:auto:off",  1000);     // 40ms Averaging
    R_AND_S::NrpSendCommand(Session, "sens:range:auto on",         1000);     // Set Range
    R_AND_S::NrpSendCommand(Session, "trig:sour imm",              1000);     // Immediate trigger


    //    R_AND_S::NrpSendCommand( Session, "sens:func \"power:avg\"",    1000 );   // Power-Average mode
    //    R_AND_S::NrpSendCommand( Session, "sens:aver:count 1",          1000 );   // Setting depth of Avg Filter
    //    R_AND_S::NrpSendCommand( Session, "sens:aver:stat on",          1000 );   // Setting Avg Filter ON
    //    R_AND_S::NrpSendCommand( Session, "sens:pow:avg:smo:stat off",   1000 );   // Set Smoothing
    //    R_AND_S::NrpSendCommand( Session, "sens:aver:count:auto:mtime 0.04",   1000 );   // 40ms Averaging
    //
    //    R_AND_S::NrpSendCommand(Session, "sens:aver:count:auto off", 1000);
    //
    //  R_AND_S::NrpSendCommand( Session, "sens:range:auto on",         1000 );   // Set Range
    //    R_AND_S::NrpSendCommand( Session, "trig:sour imm",              1000 );   // Immediate trigger
    R_AND_S::NrpEmptyAllBuffers(Session);
    
    // Add here!!!
    R_AND_S::NrpSendCommand(Session, "sens:func \"power:avg\"",    1000);     // Power-Average mode
    R_AND_S::NrpSendCommand(Session, "sens:aver:count 1",          1000);     // Setting depth of Avg Filter
    R_AND_S::NrpSendCommand(Session, "sens:aver:stat on",          1000);     // Setting Avg Filter ON
    R_AND_S::NrpSendCommand(Session, "sens:pow:avg:smo:stat off",   1000);     // Set Smoothing
    R_AND_S::NrpSendCommand(Session, "sens:aver:count:auto:mtime 0.04",  1000);     // 40ms Averaging
    R_AND_S::NrpSendCommand(Session, "sens:aver:count:auto off", 1000);
    //char buf[255];
    //sprintf(buf, "sens:freq %f", frequency);
    //R_AND_S::NrpSendCommand(Session, buf,1000);     // Set Frequency
    R_AND_S::NrpSendCommand(Session, "sens:range:auto on",         1000);     // Set Range
    R_AND_S::NrpSendCommand(Session, "trig:sour imm",              1000);     // Immediate trigger

    return(METER_OK);
}

double NhPowerMeter::MeasurePowerDbm()
{
    long lDataCount = 0;
    int iState = 0;
    double result;

    if(!meterOpened)
    {
        fprintf(stderr, "Error: Meter Not Opened!\n");
        return(-200.0);
    }

    iState = ST_IDLE;               // we start in 'idle' state

    unsigned int nMeas = 0;         // no measurements (so far)
    while(nMeas < 1)              // we're going to make 1 measurement
    {
        switch(iState)
        {
            case ST_IDLE:           // Go to the 'init' state
                iState = ST_INIT;
                break;

            case ST_INIT:           // Starting an immediate measurement
                R_AND_S::NrpSendCommand(Session, "init:imm", 1000);
                iState = ST_RESULT;
                break;

            case ST_RESULT:         // Check for a result being available
                lDataCount = 0;
                R_AND_S::NrpDataAvailable(Session, &lDataCount);
                if(lDataCount > 0)
                    iState = ST_READ;
                break;

            case ST_READ:           // Read result
                result = ReadDbmResult(Session);       //ReadDbmResult( Session );
                nMeas++;            // Count the total measurements
                iState = ST_INIT;   // Go back to measurement start
                break;
        }

    }

    return(result);
}
/*
double NhPowerMeter::MeasurePowerDbm(double frequency, double level)
{
    long lDataCount = 0;
    int iState = 0;
    long lError = 0;
    double result;

    // OpenPowerMeter();
    // Init();

    if(!meterOpened)
    {
        fprintf(stderr, "Error: Meter Not Opened!\n");
        return(-200.0);
    }

    // char buf[255];
    // sprintf(buf, "sens:freq %f", frequency);
    // R_AND_S::NrpSendCommand( Session, buf,1000 );   // Set Frequency


#if 1
    R_AND_S::NrpSendCommand(Session, "sens:func \"power:avg\"",    1000);     // Power-Average mode
    R_AND_S::NrpSendCommand(Session, "sens:aver:count 1",          1000);     // Setting depth of Avg Filter
    R_AND_S::NrpSendCommand(Session, "sens:aver:stat on",          1000);     // Setting Avg Filter ON
    R_AND_S::NrpSendCommand(Session, "sens:pow:avg:smo:stat off",   1000);     // Set Smoothing
    R_AND_S::NrpSendCommand(Session, "sens:aver:count:auto:mtime 0.04",  1000);     // 40ms Averaging

    R_AND_S::NrpSendCommand(Session, "sens:aver:count:auto off", 1000);
#endif

    char buf[255];
    sprintf(buf, "sens:freq %f", frequency);
    R_AND_S::NrpSendCommand(Session, buf,1000);     // Set Frequency


    R_AND_S::NrpSendCommand(Session, "sens:range:auto on",         1000);     // Set Range
    R_AND_S::NrpSendCommand(Session, "trig:sour imm",              1000);     // Immediate trigger






    iState = ST_IDLE;               // we start in 'idle' state

    unsigned int nMeas = 0;         // no measurements (so far)
    while(nMeas < 1)              // we're going to make 1 measurement
    {
        switch(iState)
        {
            case ST_IDLE:           // Go to the 'init' state
                iState = ST_INIT;
                break;

            case ST_INIT:           // Starting an immediate measurement
                R_AND_S::NrpSendCommand(Session, "init:imm", 1000);
                iState = ST_RESULT;
                break;

            case ST_RESULT:         // Check for a result being available
                lDataCount = 0;
                lError = R_AND_S::NrpDataAvailable(Session, &lDataCount);
                if(lDataCount > 0)
                    iState = ST_READ;
                break;

            case ST_READ:           // Read result
                result = ReadDbmResult(Session);       //ReadDbmResult( Session );
                nMeas++;            // Count the total measurements
                iState = ST_INIT;   // Go back to measurement start
                break;
        }

    }

    //  ClosePowerMeter();


    return(result);
}*/
/*
double NhPowerMeter::MeasurePowerDbm(double frequency)
{
    long lDataCount = 0;
    int iState = 0;
    long lError = 0;
    double result;

    // OpenPowerMeter();
    // Init();

    if(!meterOpened)
    {
        fprintf(stderr, "Error: Meter Not Opened!\n");
        return(-200.0);
    }

    // char buf[255];
    // sprintf(buf, "sens:freq %f", frequency);
    // R_AND_S::NrpSendCommand( Session, buf,1000 );   // Set Frequency


    char buf[255];
#if 1
    R_AND_S::NrpSendCommand(Session, "sens:func \"power:avg\"",    1000);     // Power-Average mode

    R_AND_S::NrpSendCommand(Session, "sens:aver:count 1",          1000);     // Setting depth of Avg Filter
    R_AND_S::NrpSendCommand(Session, "sens:aver:stat on",          1000);     // Setting Avg Filter ON
    R_AND_S::NrpSendCommand(Session, "sens:pow:avg:smo:stat off",   1000);     // Set Smoothing
    R_AND_S::NrpSendCommand(Session, "sens:aver:count:auto:mtime 0.4",   1000);     // 40ms Averaging

    R_AND_S::NrpSendCommand(Session, "sens:aver:count:auto off", 1000);
#endif


    sprintf(buf, "sens:freq %f", frequency);
    R_AND_S::NrpSendCommand(Session, buf,1000);     // Set Frequency


    R_AND_S::NrpSendCommand(Session, "sens:range:auto on",         1000);     // Set Range
    R_AND_S::NrpSendCommand(Session, "trig:sour imm",              1000);     // Immediate trigger





    iState = ST_IDLE;               // we start in 'idle' state

    unsigned int nMeas = 0;         // no measurements (so far)
    while(nMeas < 1)              // we're going to make 1 measurement
    {
        switch(iState)
        {
            case ST_IDLE:           // Go to the 'init' state
                iState = ST_INIT;
                break;

            case ST_INIT:           // Starting an immediate measurement
                R_AND_S::NrpSendCommand(Session, "init:imm", 1000);
                iState = ST_RESULT;
                break;

            case ST_RESULT:         // Check for a result being available
                lDataCount = 0;
                lError = R_AND_S::NrpDataAvailable(Session, &lDataCount);
                if(lDataCount > 0)
                    iState = ST_READ;
                break;

            case ST_READ:           // Read result
                result = ReadDbmResult(Session);       //ReadDbmResult( Session );
                nMeas++;            // Count the total measurements
                iState = ST_INIT;   // Go back to measurement start
                break;
        }

    }

    //  ClosePowerMeter();


    return(result);
}
*/

double NhPowerMeter::ReadDbmResult(long lSession)
{
    long            l1,l2,l3;
    float           f1,f2,f3;
    long            lCount;
    long            lDummy;
    long            lGetDataError;
    long            lDataType = -1L;
    long            lGroupNo  = -1L;
    long            lParamNo  = -1L;
    float           *pfArray  = 0;
    char            *pcBuf    = 0;
    unsigned char   *pBinBuf  = 0;
    double  value = -999.9;

    // Get type of next data to fetch
    lGetDataError = R_AND_S::NrpGetData(lSession, &lDataType, &lGroupNo, &lParamNo);

    while(NRP_SUCCESS == lGetDataError)
    {


        switch(lDataType)       // Select action by resulting data type
        {
            case R_AND_S::DATA_FLOATARRAY:
                printf("*****Floatarray\n");
                R_AND_S::NrpGetFloatArrayLength(lSession, &lCount);
                pfArray = new float[ lCount ];
                R_AND_S::NrpGetFloatArray(lSession, pfArray, lCount, &lDummy);
                delete [] pfArray;
                break;
            case R_AND_S::DATA_BINARYBLOCK:
                printf("*****Bblock\n");
                lCount  = R_AND_S::NrpGetBinaryResult(lSession, NULL, 0, &lDummy);
                pBinBuf = new unsigned char[ lCount ];
                R_AND_S::NrpGetBinaryResult(lSession, pBinBuf, lCount, &lDummy);
                delete [] pBinBuf;
                break;
            case R_AND_S::DATA_STRING:
                printf("*****String\n");
                lCount = R_AND_S::NrpGetStringResult(lSession, NULL, 0);
                pcBuf  = new char [ lCount + 1 ];
                R_AND_S::NrpGetStringResult(lSession, pcBuf, lCount);
                pcBuf[ lCount ] = 0;
                delete[] pcBuf;
                break;
            case R_AND_S::DATA_FLOATPARAM:
                printf("*****Floatparam\n");
                R_AND_S::NrpGetFloatResult(lSession, &f1, &f2, &f3);
                break;
            case R_AND_S::DATA_FLOATRESULT:  //This is the only one I care about
                // printf("*****Floatarray\n")
                R_AND_S::NrpGetFloatResult(lSession, &f1, &f2, &f3);
                value =  f1;
                break;
            case R_AND_S::DATA_FLOATLIMIT:
                printf("*****Floatlimit\n");
                R_AND_S::NrpGetFloatResult(lSession, &f1, &f2, &f3);
                break;
            case R_AND_S::DATA_LONGPARAM:
                printf("*****longparam\n");
                R_AND_S::NrpGetLongResult(lSession, &l1, &l2, &l3);
                printf("****** %ld %ld %ld\n", l1, l2, l3);
                break;
            case R_AND_S::DATA_LONGLIMIT:
                printf("*****longlimit\n");
                R_AND_S::NrpGetLongResult(lSession, &l1, &l2, &l3);
                break;
            case R_AND_S::DATA_BITFIELDPARAM:
                printf("*****bitfieldparam\n");
                R_AND_S::NrpGetBitfieldResult(lSession, &l1, &l2, &l3);
                break;
            case R_AND_S::DATA_BITFIELDFEATURE:
                printf("*****butfieldfeature\n");
                R_AND_S::NrpGetBitfieldResult(lSession, &l1, &l2, &l3);
                break;
            default:
                printf("*****def\n");
                break;

        }

        // Get next data type and group/parameter:
        lGetDataError = R_AND_S::NrpGetData(lSession, &lDataType, &lGroupNo, &lParamNo);
    }


    if(value < 1.0e-14)
    {


        //   printf("DataType=== %i\n", lDataType);
        return -76.54321;
    }

    return 10.0 * log10(value) + 30.0;

}
std::string NhPowerMeter::ReadStringResult(long lSession)
{
    long            l1,l2,l3;
    float           f1,f2,f3;
    long            lCount;
    long            lDummy;
    long            lGetDataError;
    long            lDataType = -1L;
    long            lGroupNo  = -1L;
    long            lParamNo  = -1L;
    float           *pfArray  = 0;
    char            *pcBuf    = 0;
    unsigned char   *pBinBuf  = 0;
    std::string temp;
    // Get type of next data to fetch
    lGetDataError = R_AND_S::NrpGetData(lSession, &lDataType, &lGroupNo, &lParamNo);

    while(NRP_SUCCESS == lGetDataError)
    {


        switch(lDataType)       // Select action by resulting data type
        {
            case R_AND_S::DATA_FLOATARRAY:
                R_AND_S::NrpGetFloatArrayLength(lSession, &lCount);
                pfArray = new float[ lCount ];
                R_AND_S::NrpGetFloatArray(lSession, pfArray, lCount, &lDummy);
                delete [] pfArray;
                break;
            case R_AND_S::DATA_BINARYBLOCK:
                lCount  = R_AND_S::NrpGetBinaryResult(lSession, NULL, 0, &lDummy);
                pBinBuf = new unsigned char[ lCount ];
                R_AND_S::NrpGetBinaryResult(lSession, pBinBuf, lCount, &lDummy);
                delete [] pBinBuf;
                break;
            case R_AND_S::DATA_STRING:
                lCount = R_AND_S::NrpGetStringResult(lSession, NULL, 0);
                pcBuf  = new char [ lCount + 1 ];

                R_AND_S::NrpGetStringResult(lSession, pcBuf, lCount);
                pcBuf[ lCount ] = '\0';
                temp=pcBuf;
                delete[] pcBuf;
                break;
            case R_AND_S::DATA_FLOATPARAM:
                R_AND_S::NrpGetFloatResult(lSession, &f1, &f2, &f3);
                break;
            case R_AND_S::DATA_FLOATRESULT:  //This is the only one I care about
                R_AND_S::NrpGetFloatResult(lSession, &f1, &f2, &f3);
                break;
            case R_AND_S::DATA_FLOATLIMIT:
                R_AND_S::NrpGetFloatResult(lSession, &f1, &f2, &f3);
                break;
            case R_AND_S::DATA_LONGPARAM:
                R_AND_S::NrpGetLongResult(lSession, &l1, &l2, &l3);
                break;
            case R_AND_S::DATA_LONGLIMIT:
                R_AND_S::NrpGetLongResult(lSession, &l1, &l2, &l3);
                break;
            case R_AND_S::DATA_BITFIELDPARAM:
                R_AND_S::NrpGetBitfieldResult(lSession, &l1, &l2, &l3);
                break;
            case R_AND_S::DATA_BITFIELDFEATURE:
                R_AND_S::NrpGetBitfieldResult(lSession, &l1, &l2, &l3);
                break;
            default:
                break;

        }

        // Get next data type and group/parameter:
        lGetDataError = R_AND_S::NrpGetData(lSession, &lDataType, &lGroupNo, &lParamNo);
    }



    return(temp) ;

}
std::string NhPowerMeter::GetMeterIdString()
{
    return(IdString);
}
std::vector<std::string> NhPowerMeter::split_csv_string(const std::string &st)
{
    std::vector<std::string> tokens;
    size_t delimiter_found = 0;
    unsigned long string_stop =st.size()-1; //This marks the last element of the string that we can use
    unsigned long string_start =0;


    string_stop = st.size();
    const char *delims = ",\n";
    std::string no_comment_string = st.substr(string_start, string_stop-string_start);
    no_comment_string+="\n";
    delimiter_found = no_comment_string.find_first_of(delims);
    while(delimiter_found != std::string::npos)
    {
        tokens.push_back(no_comment_string.substr(string_start, delimiter_found-string_start));
        string_start =  delimiter_found  +1;
        delimiter_found = no_comment_string.find_first_of(delims, string_start); // string_stop-string_start+1);

    }


    //Remove whitespace from the tokens vector
    //Any token that is entirely whitespace gets removed
    //Whitespace from individual tokens remain.
    unsigned num_tokens = tokens.size();
    for(unsigned int i = 0; i<num_tokens; i++)
    {
        delimiter_found = tokens[i].find_first_not_of("\t\n\v\f\r ");
        if(delimiter_found == std::string::npos)
        {
            tokens.erase(tokens.begin()+i);
            i--;
            num_tokens = tokens.size();
        }
    }


    return(tokens);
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
long NhPowerMeter::OpenFirstSensor(long *plSession)
{
    long    lListEntries;
    long    lIsConnected;
    char    szName[ 128 ];
    char    szType[ 128 ];
    char    szModel[ 128 ];
    char    szSerial[ 128 ];
    char    szDescriptor[ 256 ];

    memset(szDescriptor, 0, sizeof(szDescriptor));

    R_AND_S::NrpLockDeviceList();
    R_AND_S::NrpGetDeviceListLength(&lListEntries);


    for(long l = 0; l < lListEntries; l++)
    {
        R_AND_S::NrpGetDeviceInfo(l, szName, szType, szSerial, &lIsConnected);
        strcpy(szModel, szType);

        if(lIsConnected != 0)
            R_AND_S::NrpGetResourceName(l, szDescriptor, 256);
    }

    long lError = R_AND_S::NrpOpenSensor("*", plSession);

    if(lError == NRP_SUCCESS)
    {
        printf("NRP Sensor %s opened\n", szDescriptor);
    }
    else
    {
        printf("Cannot open an NRP Sensor...\n");
    }

    return lError;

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
void NhPowerMeter::ReportError(long iErr)
{
    long  iLen    = R_AND_S::NrpGetErrorText(iErr, NULL, 0);     // Just retrieve length
    char *pcText = new char[ iLen + 1 ];

    R_AND_S::NrpGetErrorText(iErr, pcText, iLen + 1);

    printf("Error: <%s>\n", pcText);

    delete [] pcText;
}









