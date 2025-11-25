#include "thorpmeter.h"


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
    long  iLen    = NrpGetErrorText(iErr, NULL, 0);     // Just retrieve length
    char *pcText = new char[ iLen + 1 ];

    NrpGetErrorText(iErr, pcText, iLen + 1);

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

    NrpLockDeviceList();
    NrpGetDeviceListLength(&lListEntries);


    for(long l = 0; l < lListEntries; l++)
    {
        NrpGetDeviceInfo(l, szName, szType, szSerial, &lIsConnected);
        strcpy(szModel, szType);

        if(lIsConnected != 0)
            NrpGetResourceName(l, szDescriptor, 256);

    }

    long lError = NrpOpenSensor("*", plSession);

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
    long            lError;
    long            lGetDataError;
    long            lDataType = -1L;
    long            lGroupNo  = -1L;
    long            lParamNo  = -1L;
    float           *pfArray  = 0;
    long            *plArray  = 0;
    char            *pcBuf    = 0;
    unsigned char   *pBinBuf  = 0;
    double  value = 999.9;

    // Get type of next data to fetch
    lGetDataError = NrpGetData(lSession, &lDataType, &lGroupNo, &lParamNo);

    while(NRP_SUCCESS == lGetDataError)
    {

        //   if ( lDataType >0 )
        //       printf( "GrpNo: %2ld, ParmNo: %2ld ", lGroupNo, lParamNo );

        switch(lDataType)       // Select action by resulting data type
        {
            case DATA_FLOATARRAY:
                lError  = NrpGetFloatArrayLength(lSession, &lCount);
                pfArray = new float[ lCount ];
                lError  = NrpGetFloatArray(lSession, pfArray, lCount, &lDummy);

                printf("\rFLOATARRAY\r\n");
                //                for ( long l = 0;  l < lCount; l++ )
                //                    printf( "%d\t  %e\r\n", l, pfArray[ l ] );
                delete [] pfArray;
                break;


            case DATA_BINARYBLOCK:
                lCount  = NrpGetBinaryResult(lSession, NULL, 0, &lDummy);
                pBinBuf = new unsigned char[ lCount ];

                printf("Binary block has %d bytes\n", lCount);

                lError = NrpGetBinaryResult(lSession, pBinBuf, lCount, &lDummy);

                // DisplayBinBuffer( BinBuf, count );
                StoreBinBuffer(pBinBuf, lCount);
                delete [] pBinBuf;
                break;


            case DATA_STRING:
                lCount = NrpGetStringResult(lSession, NULL, 0);
                pcBuf  = new char [ lCount + 1 ];
                lError = NrpGetStringResult(lSession, pcBuf, lCount);
                pcBuf[ lCount ] = 0;

                printf("STRING: '%s'\r\n", pcBuf);

                delete[] pcBuf;
                break;


            case DATA_FLOATPARAM:
                NrpGetFloatResult(lSession, &f1, &f2, &f3);
                printf("FLOATPARAM 1,2,3: %e; %e; %e\r\n", f1, f2, f3);

                break;


            case DATA_FLOATRESULT:
                NrpGetFloatResult(lSession, &f1, &f2, &f3);

                value = Watt2dBm(f1);
                //  printf( "FLOATRESULT 1,2,3: %e; %e; %e\r\n", Watt2dBm(f1), f2, f3 );

                break;


            case DATA_FLOATLIMIT:
                NrpGetFloatResult(lSession, &f1, &f2, &f3);

                //    printf( "FLOATLIMIT 1,2,3: %e; %e; %e\r\n", f1, f2, f3 );

                break;


            case DATA_LONGPARAM:
                NrpGetLongResult(lSession, &l1, &l2, &l3);

                //  printf( "LONGPARAM 1,2,3: %ld; %ld; %ld\r\n", l1, l2, l3 );

                break;


            case DATA_LONGLIMIT:
                NrpGetLongResult(lSession, &l1, &l2, &l3);

                //    printf( "LONGLIMIT 1,2,3: %ld; %ld; %ld\r\n", l1, l2, l3);

                break;


            case DATA_BITFIELDPARAM:
                NrpGetBitfieldResult(lSession, &l1, &l2, &l3);

                //   printf( "BITFIELD 1,2,3: %ld; %ld; %ld\r\n", l1, l2, l3 );

                break;


            case DATA_BITFIELDFEATURE:
                NrpGetBitfieldResult(lSession, &l1, &l2, &l3);

                //    printf( "FEATURE: 0x%X, 0x%X, 0x%X\r\n", l1, l2, l3 );

                break;


            default:
                printf("\r\n");

                break;

        } // switch ( data type )

        // Get next data type and group/parameter:
        lGetDataError = NrpGetData(lSession, &lDataType, &lGroupNo, &lParamNo);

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
    NrpOpenDriver();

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
        NrpCloseDriver();
        return -1;
    }


    // Discard all messages for the Sensor
    NrpEmptyAllBuffers(lSession);

    // Now sending some reasonable settings to the Sensor
#if 0
    NrpSendCommand(lSession, "*idn?",                   1000);     // Identification
    NrpSendCommand(lSession, "sens:func \"power:avg\"", 1000);     // Power-Average mode
    NrpSendCommand(lSession, "sens:aver:count 256",     1000);     // Setting depth of Avg Filter
    NrpSendCommand(lSession, "sens:aver:stat on",       1000);     // Setting Avg Filter ON
    NrpSendCommand(lSession, "trig:sour imm",           1000);     // Immediate trigger
    //  NrpSendCommand( lSession, "sens:aux minmax",         1000 );   // We want Min/Max values also
#else
    //  NrpSendCommand( lSession, "*idn?",                      1000 );   // Identification
    NrpSendCommand(lSession, "sens:func \"power:avg\"",    1000);     // Power-Average mode
    NrpSendCommand(lSession, "sens:aver:count 8",          1000);     // Setting depth of Avg Filter
    NrpSendCommand(lSession, "sens:aver:stat on",          1000);     // Setting Avg Filter ON
    NrpSendCommand(lSession, "sens:pow:avg:smo:stat on",   1000);     // Set Smoothing
    NrpSendCommand(lSession, "sens:aver:count:auto:mtime 0.04", 1000);     // 40ms Averaging

    char buf[255];
    sprintf(buf, "sens:freq %f", freq);
    NrpSendCommand(lSession, buf             ,             1000);     // Set Frequency
    NrpSendCommand(lSession, "sens:range:auto on",         1000);     // Set Range
    NrpSendCommand(lSession, "trig:sour imm",              1000);     // Immediate trigger
#endif                                                                   //   (not all sensors do supply
    //    min/max values though!)


    // NrpSendCommand( lSession, "sens:pow:avg:aper 2e-3", 1000 );


    // Now READING data from sensor...
    // -------------------------------
    long lDataCount = 0;
    long lMsgCount  = 0;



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
                NrpSendCommand(lSession, "init:imm", 1000);
                iState = ST_RESULT;
                break;

            case ST_RESULT:         // Check for a result being available
                lDataCount = 0;
                lError = NrpDataAvailable(lSession, &lDataCount);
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
    NrpCloseDriver();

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

    NrpOpenDriver();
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
    NrpCloseDriver();
    Session = 0;
    meterOpened = false;

    return(METER_OK);
}
int NhPowerMeter::Init()
{
    long GetDataError = 0;
    long DataType, GroupNo, ParamNo, Count;

    NrpEmptyAllBuffers(Session);

    if(!meterOpened)
    {
        fprintf(stderr, "Error: Meter not opened!\n");
        return(METER_ERROR);
    }


    NrpSendCommand(Session, "*idn?",                      1000);     // Identification

    IdString = ReadStringResult(Session);
    //  GetDataError = NrpGetData( Session, &DataType, &GroupNo, &ParamNo );

    // if(DataType!=DATA_STRING)
    if(IdString.length() == 0)
    {
        fprintf(stderr, "Error: Unable to ID Power meter. Failed to Initialize!\n");
        return(METER_INIT_ERROR);
    }

    //    Count = NrpGetStringResult( Session, NULL, 0 );  //Get Size
    //    char *buf  = new char [ Count + 1 ];
    //    GetDataError = NrpGetStringResult(Session, buf, Count );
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
    NrpSendCommand(Session, "sens:func \"power:avg\"",    1000);     // Power-Average mode
    NrpSendCommand(Session, "sens:aver:count 1",          1000);     // Setting depth of Avg Filter
    NrpSendCommand(Session, "sens:aver:stat on",          1000);     // Setting Avg Filter ON
    NrpSendCommand(Session, "sens:pow:avg:smo:stat off",   1000);     // Set Smoothing
    NrpSendCommand(Session, "sens:aver:count:auto:mtime 0.04",  1000);     // 40ms Averaging
    NrpSendCommand(Session, "sens:aver:count:auto:off",  1000);     // 40ms Averaging
    NrpSendCommand(Session, "sens:range:auto on",         1000);     // Set Range
    NrpSendCommand(Session, "trig:sour imm",              1000);     // Immediate trigger


    //    NrpSendCommand( Session, "sens:func \"power:avg\"",    1000 );   // Power-Average mode
    //    NrpSendCommand( Session, "sens:aver:count 1",          1000 );   // Setting depth of Avg Filter
    //    NrpSendCommand( Session, "sens:aver:stat on",          1000 );   // Setting Avg Filter ON
    //    NrpSendCommand( Session, "sens:pow:avg:smo:stat off",   1000 );   // Set Smoothing
    //    NrpSendCommand( Session, "sens:aver:count:auto:mtime 0.04",   1000 );   // 40ms Averaging
    //
    //    NrpSendCommand(Session, "sens:aver:count:auto off", 1000);
    //
    //  NrpSendCommand( Session, "sens:range:auto on",         1000 );   // Set Range
    //    NrpSendCommand( Session, "trig:sour imm",              1000 );   // Immediate trigger
    NrpEmptyAllBuffers(Session);
    
    // Add here!!!
    NrpSendCommand(Session, "sens:func \"power:avg\"",    1000);     // Power-Average mode
    NrpSendCommand(Session, "sens:aver:count 1",          1000);     // Setting depth of Avg Filter
    NrpSendCommand(Session, "sens:aver:stat on",          1000);     // Setting Avg Filter ON
    NrpSendCommand(Session, "sens:pow:avg:smo:stat off",   1000);     // Set Smoothing
    NrpSendCommand(Session, "sens:aver:count:auto:mtime 0.04",  1000);     // 40ms Averaging
    NrpSendCommand(Session, "sens:aver:count:auto off", 1000);
    //char buf[255];
    //sprintf(buf, "sens:freq %f", frequency);
    //NrpSendCommand(Session, buf,1000);     // Set Frequency
    NrpSendCommand(Session, "sens:range:auto on",         1000);     // Set Range
    NrpSendCommand(Session, "trig:sour imm",              1000);     // Immediate trigger

    return(METER_OK);
}

double NhPowerMeter::MeasurePowerDbm()
{
    long lDataCount = 0;
    int iState = 0;
    long lError = 0;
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
                NrpSendCommand(Session, "init:imm", 1000);
                iState = ST_RESULT;
                break;

            case ST_RESULT:         // Check for a result being available
                lDataCount = 0;
                lError = NrpDataAvailable(Session, &lDataCount);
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
    long lMsgCount  = 0;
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
    // NrpSendCommand( Session, buf,1000 );   // Set Frequency


#if 1
    NrpSendCommand(Session, "sens:func \"power:avg\"",    1000);     // Power-Average mode
    NrpSendCommand(Session, "sens:aver:count 1",          1000);     // Setting depth of Avg Filter
    NrpSendCommand(Session, "sens:aver:stat on",          1000);     // Setting Avg Filter ON
    NrpSendCommand(Session, "sens:pow:avg:smo:stat off",   1000);     // Set Smoothing
    NrpSendCommand(Session, "sens:aver:count:auto:mtime 0.04",  1000);     // 40ms Averaging

    NrpSendCommand(Session, "sens:aver:count:auto off", 1000);
#endif

    char buf[255];
    sprintf(buf, "sens:freq %f", frequency);
    NrpSendCommand(Session, buf,1000);     // Set Frequency


    NrpSendCommand(Session, "sens:range:auto on",         1000);     // Set Range
    NrpSendCommand(Session, "trig:sour imm",              1000);     // Immediate trigger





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
                NrpSendCommand(Session, "init:imm", 1000);
                iState = ST_RESULT;
                break;

            case ST_RESULT:         // Check for a result being available
                lDataCount = 0;
                lError = NrpDataAvailable(Session, &lDataCount);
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
    long lMsgCount  = 0;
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
    // NrpSendCommand( Session, buf,1000 );   // Set Frequency


    char buf[255];
#if 1
    NrpSendCommand(Session, "sens:func \"power:avg\"",    1000);     // Power-Average mode

    NrpSendCommand(Session, "sens:aver:count 1",          1000);     // Setting depth of Avg Filter
    NrpSendCommand(Session, "sens:aver:stat on",          1000);     // Setting Avg Filter ON
    NrpSendCommand(Session, "sens:pow:avg:smo:stat off",   1000);     // Set Smoothing
    NrpSendCommand(Session, "sens:aver:count:auto:mtime 0.4",   1000);     // 40ms Averaging

    NrpSendCommand(Session, "sens:aver:count:auto off", 1000);
#endif


    sprintf(buf, "sens:freq %f", frequency);
    NrpSendCommand(Session, buf,1000);     // Set Frequency


    NrpSendCommand(Session, "sens:range:auto on",         1000);     // Set Range
    NrpSendCommand(Session, "trig:sour imm",              1000);     // Immediate trigger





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
                NrpSendCommand(Session, "init:imm", 1000);
                iState = ST_RESULT;
                break;

            case ST_RESULT:         // Check for a result being available
                lDataCount = 0;
                lError = NrpDataAvailable(Session, &lDataCount);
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
    long            lError;
    long            lGetDataError;
    long            lDataType = -1L;
    long            lGroupNo  = -1L;
    long            lParamNo  = -1L;
    float           *pfArray  = 0;
    long            *plArray  = 0;
    char            *pcBuf    = 0;
    unsigned char   *pBinBuf  = 0;
    double  value = -999.9;

    // Get type of next data to fetch
    lGetDataError = NrpGetData(lSession, &lDataType, &lGroupNo, &lParamNo);

    while(NRP_SUCCESS == lGetDataError)
    {


        switch(lDataType)       // Select action by resulting data type
        {
            case DATA_FLOATARRAY:
                printf("*****Floatarray\n");
                lError  = NrpGetFloatArrayLength(lSession, &lCount);
                pfArray = new float[ lCount ];
                lError  = NrpGetFloatArray(lSession, pfArray, lCount, &lDummy);
                delete [] pfArray;
                break;
            case DATA_BINARYBLOCK:
                printf("*****Bblock\n");
                lCount  = NrpGetBinaryResult(lSession, NULL, 0, &lDummy);
                pBinBuf = new unsigned char[ lCount ];
                lError = NrpGetBinaryResult(lSession, pBinBuf, lCount, &lDummy);
                delete [] pBinBuf;
                break;
            case DATA_STRING:
                printf("*****String\n");
                lCount = NrpGetStringResult(lSession, NULL, 0);
                pcBuf  = new char [ lCount + 1 ];
                lError = NrpGetStringResult(lSession, pcBuf, lCount);
                pcBuf[ lCount ] = 0;
                delete[] pcBuf;
                break;
            case DATA_FLOATPARAM:
                printf("*****Floatparam\n");
                NrpGetFloatResult(lSession, &f1, &f2, &f3);
                break;
            case DATA_FLOATRESULT:  //This is the only one I care about
                // printf("*****Floatarray\n")
                NrpGetFloatResult(lSession, &f1, &f2, &f3);
                value =  f1;
                break;
            case DATA_FLOATLIMIT:
                printf("*****Floatlimit\n");
                NrpGetFloatResult(lSession, &f1, &f2, &f3);
                break;
            case DATA_LONGPARAM:
                printf("*****longparam\n");
                NrpGetLongResult(lSession, &l1, &l2, &l3);
                printf("****** %i %i %i\n", l1, l2, l3);
                break;
            case DATA_LONGLIMIT:
                printf("*****longlimit\n");
                NrpGetLongResult(lSession, &l1, &l2, &l3);
                break;
            case DATA_BITFIELDPARAM:
                printf("*****bitfieldparam\n");
                NrpGetBitfieldResult(lSession, &l1, &l2, &l3);
                break;
            case DATA_BITFIELDFEATURE:
                printf("*****butfieldfeature\n");
                NrpGetBitfieldResult(lSession, &l1, &l2, &l3);
                break;
            default:
                printf("*****def\n");
                break;

        }

        // Get next data type and group/parameter:
        lGetDataError = NrpGetData(lSession, &lDataType, &lGroupNo, &lParamNo);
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
    long            lError;
    long            lGetDataError;
    long            lDataType = -1L;
    long            lGroupNo  = -1L;
    long            lParamNo  = -1L;
    float           *pfArray  = 0;
    long            *plArray  = 0;
    char            *pcBuf    = 0;
    unsigned char   *pBinBuf  = 0;
    double  value = -999.9;
    std::string temp;
    // Get type of next data to fetch
    lGetDataError = NrpGetData(lSession, &lDataType, &lGroupNo, &lParamNo);

    while(NRP_SUCCESS == lGetDataError)
    {


        switch(lDataType)       // Select action by resulting data type
        {
            case DATA_FLOATARRAY:
                lError  = NrpGetFloatArrayLength(lSession, &lCount);
                pfArray = new float[ lCount ];
                lError  = NrpGetFloatArray(lSession, pfArray, lCount, &lDummy);
                delete [] pfArray;
                break;
            case DATA_BINARYBLOCK:
                lCount  = NrpGetBinaryResult(lSession, NULL, 0, &lDummy);
                pBinBuf = new unsigned char[ lCount ];
                lError = NrpGetBinaryResult(lSession, pBinBuf, lCount, &lDummy);
                delete [] pBinBuf;
                break;
            case DATA_STRING:
                lCount = NrpGetStringResult(lSession, NULL, 0);
                pcBuf  = new char [ lCount + 1 ];

                lError = NrpGetStringResult(lSession, pcBuf, lCount);
                pcBuf[ lCount ] = '\0';
                temp=pcBuf;
                delete[] pcBuf;
                break;
            case DATA_FLOATPARAM:
                NrpGetFloatResult(lSession, &f1, &f2, &f3);
                break;
            case DATA_FLOATRESULT:  //This is the only one I care about
                NrpGetFloatResult(lSession, &f1, &f2, &f3);
                value =  f1;
                break;
            case DATA_FLOATLIMIT:
                NrpGetFloatResult(lSession, &f1, &f2, &f3);
                break;
            case DATA_LONGPARAM:
                NrpGetLongResult(lSession, &l1, &l2, &l3);
                break;
            case DATA_LONGLIMIT:
                NrpGetLongResult(lSession, &l1, &l2, &l3);
                break;
            case DATA_BITFIELDPARAM:
                NrpGetBitfieldResult(lSession, &l1, &l2, &l3);
                break;
            case DATA_BITFIELDFEATURE:
                NrpGetBitfieldResult(lSession, &l1, &l2, &l3);
                break;
            default:
                break;

        }

        // Get next data type and group/parameter:
        lGetDataError = NrpGetData(lSession, &lDataType, &lGroupNo, &lParamNo);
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
    size_t comment_found = 0;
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
    for(int i = 0; i<num_tokens; i++)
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

    NrpLockDeviceList();
    NrpGetDeviceListLength(&lListEntries);


    for(long l = 0; l < lListEntries; l++)
    {
        NrpGetDeviceInfo(l, szName, szType, szSerial, &lIsConnected);
        strcpy(szModel, szType);

        if(lIsConnected != 0)
            NrpGetResourceName(l, szDescriptor, 256);

    }

    long lError = NrpOpenSensor("*", plSession);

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
    long  iLen    = NrpGetErrorText(iErr, NULL, 0);     // Just retrieve length
    char *pcText = new char[ iLen + 1 ];

    NrpGetErrorText(iErr, pcText, iLen + 1);

    printf("Error: <%s>\n", pcText);

    delete [] pcText;
}









