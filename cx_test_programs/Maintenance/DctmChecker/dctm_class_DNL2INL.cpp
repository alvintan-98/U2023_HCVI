//-----------------------------------------------------------------------------
//
//  Module : dctm_class_DNL2INL.cxx
//  Purpose: source file for dctm_DNL2INL class
//
//-----------------------------------------------------------------------------

#include "dctm_class_DNL2INL.h"

using namespace DCV;


// TODO:Refactor:  Move to Class implementation file
// Class implemetation
//------------------------------------------------------------------------------
// Method: 			DNL2INL
// Description:		Construct a DNL2INL class object
// Preconditions:	input arguments point to objects
// Inputs:          pmetermandriver is pointer to an StiMeterMan driver
//                  pdctmdriver is pointer to Dctm driver
//                  istestersimulated is true if tester is being simulated
// Return:          na
// Postconditions:  private properties save the input arguments
// Notes:
//------------------------------------------------------------------------------
DNL2INL::DNL2INL( diagDlogHelper* pDlog, /*StiMeterMan* pmetermandriver,*/ Dctm* pdctmdriver, /*StiSba* psbaDriver,  int sbaSlot,*/ DcvSync* gsync, bool istestersimulated, bool enableDNL2INLDebugMode )
{
    _pDlog = pDlog;                          // Not changed from here on
    //_pMeterManDriver = pmetermandriver;      // Not changed from here on
    _pDctmDriver = pdctmdriver;              // Not changed from here on
    _IsTesterSimulated = istestersimulated;  // Not changed from here on
    //_pSbaDriver = psbaDriver;                // Not changed from here on
    //_SbaSlot = sbaSlot;                      // Not changed from here on
    _g_sync = gsync;                         // Not changed from here on
    _MaxSrcRngV[0]=1.375;                    // Not changed from here on
    _MaxSrcRngV[1]=2.750;                    // Not changed from here on
    _MaxSrcRngV[2]=5.500;                    // Not changed from here on
    _MaxSrcRngV[3]=11.00;                    // Not changed from here on
    _CoarseDacNumBits=16;                                                  // Set in ConfigSourceAndBuck
    _SlotNum=0;                                                            // Set in ConfigSourceAndBuck
    _SourceChanNum=1;                                                      // Set in ConfigSourceAndBuck
    _BuckChanNum=2;                                                        // Set in ConfigSourceAndBuck
    _MeasChanNum=1;                                                        // Set in ConfigSourceAndBuck
    _RangeNum=4;                                                           // Set in ConfigSourceAndBuck
    _MaxSourceRangeV=_MaxSrcRngV[3];                                       // Set in ConfigSourceAndBuck
    _IdealLsbV=(_MaxSourceRangeV*2.0)/(  pow(2.0,_CoarseDacNumBits) );     // Set in ConfigSourceAndBuck
    _ActualLsbV=_IdealLsbV;                                                // Determined in TOD:
    _EnableDNL2INLDebugMode=enableDNL2INLDebugMode;

}
DNL2INL::~DNL2INL()
{
}

bool DNL2INL::SetSourceAndBuckRanges( int rng, DCTM_DSRC_DIFF_MODE diffmode, int coarsedacnumbits )
{
    bool rtnBool = false;
    if(rng>0 && rng<5)
    {
        _RangeNum = rng;
        _MaxSourceRangeV = _MaxSrcRngV[rng-1];
        rtnBool=true;
    }
    else
    {
        _MaxSourceRangeV = 11.00;
        rtnBool=false;
    }
    _CoarseDacNumBits = coarsedacnumbits;
    _IdealLsbV = (_MaxSourceRangeV*2.0)/( pow(2.0,coarsedacnumbits) );

    // Set the Source and Buck channel range
    _pDctmDriver->SetDCSrcRange(    _SlotNum, _SourceChanNum, _MaxSrcRngV[rng-1] );
    _pDctmDriver->SetDCSrcDiffMode( _SlotNum, _SourceChanNum, diffmode);
    _pDctmDriver->SetDCSrcRange(    _SlotNum, _BuckChanNum,   _MaxSrcRngV[rng-1] );
    _pDctmDriver->SetDCSrcDiffMode( _SlotNum, _BuckChanNum,   diffmode);

    return( rtnBool );
}


//------------------------------------------------------------------------------
// Method: 			ConfigSourceAndBuckCompare
// Description:		Configure the Source and Bucking Channels for Linearity Compare
// Preconditions:
// Inputs:          slot is the slot the board is in
//                  chan is the channel number 1 to 4 being tested
// Return:          na
// Postconditions:  private properties save the input arguments
// Notes:
//------------------------------------------------------------------------------
bool DNL2INL::ConfigSourceAndBuckCompare( int slot, int sourcechan, DctmDcvConnections* pDctmDcvConnect, DctmDcvConnectionModeEnum connectMode )
{
    unsigned long long sourceChanRelays;
    unsigned long long buckChanRelays;

//    unsigned long long srcMtrRelays =
//        DCTM_CONN_RELAY_DSHF_DSHS     |
//        DCTM_CONN_RELAY_DSLF_DSLS     |
//        DCTM_CONN_RELAY_DSHS_DMHP     |
//        DCTM_CONN_RELAY_DSLS_DMLP     |
//        DCTM_CONN_RELAY_DSHS_DMHD     |
//        DCTM_CONN_RELAY_DSLS_DMLD |
//        DCTM_CONN_RELAY_DSDZ_GND ;

//    unsigned long long srcRelays =
//        DCTM_CONN_RELAY_DSHF_DSHS     |
//        DCTM_CONN_RELAY_DSLF_DSLS     |
//        DCTM_CONN_RELAY_DSDZ_GND ;


    // Do not proceed if the connection mode is not ONBOARD
    if( connectMode!=DCTM_DCV_CONNECTION_MODE_ONBOARD ) return( false );

    // test and handle an invalid source channel number
    if( sourcechan<1 || sourcechan>4 ) return( false );

    // update class properties
    _SlotNum = slot;
    _SourceChanNum = sourcechan;


    // Make Source Connections for Double Bucking Technique
    switch( sourcechan )
    {
    case 1:
        _BuckChanNum = 2;
        _MeasChanNum = 1;
        sourceChanRelays =
        DCTM_CONN_RELAY_DSHF_DSHS     |
        DCTM_CONN_RELAY_DSLF_DSLS     |
        DCTM_CONN_RELAY_DSHS_DMHP     |
        DCTM_CONN_RELAY_DSLS_DMLP     |
        DCTM_CONN_RELAY_DSHS_DMHD     |
        DCTM_CONN_RELAY_DSLS_DMLD |
        DCTM_CONN_RELAY_DSDZ_GND ;
        buckChanRelays =
        DCTM_CONN_RELAY_DSHF_DSHS     |
        DCTM_CONN_RELAY_DSLF_DSLS     |
        DCTM_CONN_RELAY_DSDZ_GND ;
        //TODO:Release pDctmDcvConnect->ConnectDC( _SlotNum, _SourceChanNum, DCTM_CONNECTION_DS_LINEARITY_DNL2INL_SRC_MTR );
        //TODO:Release pDctmDcvConnect->ConnectDC( _SlotNum, _BuckChanNum, DCTM_CONNECTION_DS_LINEARITY_DNL2INL_SRC );
        break;
    case 2:
        _BuckChanNum = 1;
        _MeasChanNum = 1;
        sourceChanRelays =
        DCTM_CONN_RELAY_DSHF_DSHS     |
        DCTM_CONN_RELAY_DSLF_DSLS     |
        DCTM_CONN_RELAY_DSDZ_GND ;
        buckChanRelays =
        DCTM_CONN_RELAY_DSHF_DSHS     |
        DCTM_CONN_RELAY_DSLF_DSLS     |
        DCTM_CONN_RELAY_DSHS_DMHP     |
        DCTM_CONN_RELAY_DSLS_DMLP     |
        DCTM_CONN_RELAY_DSHS_DMHD     |
        DCTM_CONN_RELAY_DSLS_DMLD |
        DCTM_CONN_RELAY_DSDZ_GND ;
        //TODO:Release pDctmDcvConnect->ConnectDC( _SlotNum, _SourceChanNum, DCTM_CONNECTION_DS_LINEARITY_DNL2INL_SRC );
        //TODO:Release pDctmDcvConnect->ConnectDC( _SlotNum, _BuckChanNum, DCTM_CONNECTION_DS_LINEARITY_DNL2INL_SRC_MTR );
        break;
    case 3:
        _BuckChanNum = 4;
        _MeasChanNum = 3;
        sourceChanRelays =
        DCTM_CONN_RELAY_DSHF_DSHS     |
        DCTM_CONN_RELAY_DSLF_DSLS     |
        DCTM_CONN_RELAY_DSHS_DMHP     |
        DCTM_CONN_RELAY_DSLS_DMLP     |
        DCTM_CONN_RELAY_DSHS_DMHD |
        DCTM_CONN_RELAY_DSLS_DMLD |
        DCTM_CONN_RELAY_DSDZ_GND ;
        buckChanRelays =
        DCTM_CONN_RELAY_DSHF_DSHS     |
        DCTM_CONN_RELAY_DSLF_DSLS     |
        DCTM_CONN_RELAY_DSDZ_GND ;
        //TODO:Release pDctmDcvConnect->ConnectDC( _SlotNum, _SourceChanNum, DCTM_CONNECTION_DS_LINEARITY_DNL2INL_SRC_MTR );
        //TODO:Release pDctmDcvConnect->ConnectDC( _SlotNum, _BuckChanNum, DCTM_CONNECTION_DS_LINEARITY_DNL2INL_SRC );
        break;
    case 4:
        _BuckChanNum = 3;
        _MeasChanNum = 3;
        sourceChanRelays =
        DCTM_CONN_RELAY_DSHF_DSHS     |
        DCTM_CONN_RELAY_DSLF_DSLS     |
        DCTM_CONN_RELAY_DSDZ_GND ;
        buckChanRelays =
        DCTM_CONN_RELAY_DSHF_DSHS     |
        DCTM_CONN_RELAY_DSLF_DSLS     |
        DCTM_CONN_RELAY_DSHS_DMHP     |
        DCTM_CONN_RELAY_DSLS_DMLP     |
        DCTM_CONN_RELAY_DSHS_DMHD |
        DCTM_CONN_RELAY_DSLS_DMLD |
        DCTM_CONN_RELAY_DSDZ_GND ;
        //TODO:Release pDctmDcvConnect->ConnectDC( _SlotNum, _SourceChanNum, DCTM_CONNECTION_DS_LINEARITY_DNL2INL_SRC );
        //TODO:Release pDctmDcvConnect->ConnectDC( _SlotNum, _BuckChanNum, DCTM_CONNECTION_DS_LINEARITY_DNL2INL_SRC_MTR );
        break;
    default:/* Shouldn't Get Here!*/;
        break;
    }
    _pDctmDriver->ConnectDC( _SlotNum, _SourceChanNum, sourceChanRelays );
    _pDctmDriver->ConnectDC( _SlotNum, _BuckChanNum, buckChanRelays );

    // Set source and buck voltages to same value
    _pDctmDriver->SetDCSrcOutput( _SlotNum, _SourceChanNum, 0.0 );
    _pDctmDriver->SetDCSrcOutput( _SlotNum, _BuckChanNum, 0.0 );

    return( true );
}


double* DNL2INL::GetINLDNLCompareErr( int numpoints, int numsamples, double secsettling, int setBreakTestPoint, int breakInlDnl )
{
    double* pDnlCompareErrArray;
    double readingHi = 0.0;
    double readingLo = 0.0;
    double v1 = 0.0;
    double stepV = (double)(2.0*_MaxSourceRangeV)/(double)(numpoints);
    double sourceV = 0.0;
    double reading1=0.0;
    double reading2=0.0;
    bool overrange[4];
    char mtrErrStr[1024];
    const char* overLoadStr[4] = {"High+", "High-", "Low+", "Low-"};
    StiFlashHeader eeprom;


    // safety check before allocating the array
    if( numpoints>0 )
    {
        // valid condition so allocate the array
        pDnlCompareErrArray = new double[2*numpoints+1+1];
        pDnlCompareErrArray[0]=(double)(2*numpoints+1+0.0001); // assure conversion to int later
    }
    else
    {
        // invalid condition so return an array of 1
        pDnlCompareErrArray = new double[1];
        pDnlCompareErrArray[0]=(double)(1+0.0001); // assure conversion to int later
        return( pDnlCompareErrArray );
    }

    //set the DCTM meter range
    _pDctmDriver->SetDCMsrRange( _SlotNum, _MeasChanNum, 0.020 ); // TODO +/-20mV range

    // Get the INL Compare linearity pInlCompareErrArray
    int dotCount=0;
    for( int pnt=1; pnt<=numpoints; pnt++ )
    {
        if( setBreakTestPoint < 0)
        {
            // Do all points
        }
        else
        {
            // set up the hardware to break at compare point
            if( pnt != setBreakTestPoint) continue;
        }
        // Display a dot for progress indication to dataviewer
        dotCount++;
        if( dotCount>=1000)
        {
            _DlogF.printf( "." ); dotCount=0;
        }
        if( _IsTesterSimulated==false)
        {
            // Set source and buck voltages to same value
            // v1 = ((double)(pnt-1)/(double)(numpoints-1))*(2.0*_MaxSourceRangeV) -_MaxSourceRangeV;
            v1 = ((double)(pnt-1)*stepV) -_MaxSourceRangeV;
            _pDctmDriver->SetDCSrcOutput( _SlotNum, _SourceChanNum, v1 );
            _pDctmDriver->SetDCSrcOutput( _SlotNum, _BuckChanNum, v1 );
            if(pnt==1 || setBreakTestPoint>=0)
            {
                // Fullscale settling time between ramps
                _pDctmDriver->WaitWithSlotWrite(2000, _SlotNum); // make sure the first level is stable before reading
            }

            // Reading 1
            // DEBUG: _pDctmDriver->SetDebug(DCTM_DEBUG_REGISTERS);
            _pDctmDriver->SetDCMsrCapture( _SlotNum, _MeasChanNum, 1, DCTM_DMSR_CAPTURE_MODE_AVERAGE, numsamples, secsettling);
            _pDctmDriver->StartDCMsr( _SlotNum, _MeasChanNum, SYNCBUS_LINE_DISABLED, 1, 2.0e-6);  //no of triggers
            _pDctmDriver->WaitWithSlotWrite(5, _SlotNum);
            _pDctmDriver->GenerateDCSelfTestTriggers( _SlotNum, _MeasChanNum);
            _pDctmDriver->ReadDCMsrCapture( _SlotNum, _MeasChanNum, &readingHi, &readingLo, &sourceV,  /*timeout*/1.1*(secsettling + numsamples*1.02e-3), &overrange[0]); //STISTATUS_WARNING = timeout
            _pDctmDriver->StopDCMsr( _SlotNum, _MeasChanNum);
            // DEBUG: unsigned long jvf_points;
            // DEBUG: _pDctmDriver->GetDCMsrPointsCaptured(_SlotNum, _MeasChanNum, &jvf_points);
            // DEBUG: char str[100];
            // DEBUG: sprintf(str, "PC=%lu\n", jvf_points);
            // DEBUG: _DlogF.printf(str);
            // DEBUG: _pDctmDriver->SetDebug(DCTM_DEBUG_OFF);
            if( 0)
            {
                readingHi = 9999999.9; // force failure
                readingLo = -99999.9; // force failure
                sprintf( mtrErrStr,"Fail: Meter Timeout during capture reading1, Slot %i, Chan %i \n", _SlotNum, _MeasChanNum );
                _DlogF.printf(mtrErrStr);
            }
            for (short flag = 0 ; flag < 4 ; flag++)
            {
                if (overrange[flag])
                {
                    readingHi = 9999999.9; // force failure
                    readingLo = -99999.9; // force failure
                   sprintf( mtrErrStr,"Fail: Meter Over Range, %s, Slot %i, Chan %i \n", overLoadStr[flag], _SlotNum, _MeasChanNum );
                   _DlogF.printf(mtrErrStr);
                }
            }
            reading1 = readingHi - readingLo;

            // Only break at test point
            if( setBreakTestPoint>=0 && pnt==setBreakTestPoint && breakInlDnl==1  )
            {
                _pDlog->BreakWhenSelected("Linearity Compare point = %i, Src Ch%i set to %.8fV, Src Ch%i set to %.8fV,\n Meter Ch%i: readingHi = %.8fV, readingLo = %.8fV, readingHi - readingLo = %.8fV",
                                          pnt, _SourceChanNum, v1, _BuckChanNum, v1, _MeasChanNum, readingHi, readingLo, readingHi - readingLo );
            }


            // Step buck voltage
            _pDctmDriver->SetDCSrcOutput( _SlotNum, _SourceChanNum, v1 );
            _pDctmDriver->SetDCSrcOutput( _SlotNum, _BuckChanNum, v1 + stepV);
            if(pnt==1)
            {
                // Fullscale settling time between ramps
                _pDctmDriver->WaitWithSlotWrite(2000, _SlotNum); // make sure the first level is stable before reading
            }

            // Reading 2
            _pDctmDriver->SetDCMsrCapture( _SlotNum, _MeasChanNum, 1, DCTM_DMSR_CAPTURE_MODE_AVERAGE, numsamples, secsettling);
            _pDctmDriver->StartDCMsr( _SlotNum, _MeasChanNum, SYNCBUS_LINE_DISABLED, 1, 2.0e-6);  //no of triggers
            _pDctmDriver->WaitWithSlotWrite(5, _SlotNum);
            _pDctmDriver->GenerateDCSelfTestTriggers( _SlotNum, _MeasChanNum);
            _pDctmDriver->ReadDCMsrCapture( _SlotNum, _MeasChanNum, &readingHi, &readingLo, &sourceV,  /*timeout*/1.1*(secsettling + numsamples*1.02e-3), &overrange[0]); //STISTATUS_WARNING = timeout
            _pDctmDriver->StopDCMsr( _SlotNum, _MeasChanNum);
            if( 0)
            {
                readingHi = -9999999.9; // force failure
                readingLo = 99999.9; // force failure
                sprintf( mtrErrStr,"Fail: Meter Timeout during capture reading2, Slot %i, Chan %i \n", _SlotNum, _MeasChanNum );
                _DlogF.printf(mtrErrStr);
            }
            for (short flag = 0 ; flag < 4 ; flag++)
            {
                if (overrange[flag])
                {
                    readingHi = 9999999.9; // force failure
                    readingLo = -99999.9; // force failure
                   sprintf( mtrErrStr,"Fail: Meter Over Range, %s, Slot %i, Chan %i \n", overLoadStr[flag], _SlotNum, _MeasChanNum );
                   _DlogF.printf(mtrErrStr);
                }
            }

            reading2 = readingHi - readingLo;
            // pDnlCompareErrArray[pnt] = reading2 - reading1- 2*stepV;
            pDnlCompareErrArray[2*pnt-1] = reading1;
            pDnlCompareErrArray[2*pnt] = reading2;

            // Only break at test point
            if( setBreakTestPoint>=0 && pnt==setBreakTestPoint && breakInlDnl==2 )
            {
                _pDlog->BreakWhenSelected("DNL Compare point = %i, Src Ch%i set to %.8fV, Src Ch%i set to %.8fV,\n Meter Ch%i: readingHi = %.8fV, readingLo = %.8fV, readingHi - readingLo = %.8fV",
                                          pnt, _SourceChanNum, v1, _BuckChanNum, v1 + stepV, _MeasChanNum, readingHi, readingLo, readingHi - readingLo );
            }

            // if( pnt>(numpoints-10) ) _DlogF.printf("read[%i]=%f, read[%i]=%f, reading2=%f, reading1=%f, V=%f\n",2*pnt-1, pDnlCompareErrArray[2*pnt-1], 2*pnt, pDnlCompareErrArray[2*pnt], reading2, reading1, v1);

            // get reading of last point
            if(pnt==(numpoints))
            {
                // Set source and buck voltages to same value
                v1 = ((double)(pnt)*stepV) -_MaxSourceRangeV;
                _pDctmDriver->SetDCSrcOutput( _SlotNum, _SourceChanNum, v1 );
                _pDctmDriver->SetDCSrcOutput( _SlotNum, _BuckChanNum, v1 );

                // Reading 1
                _pDctmDriver->SetDCMsrCapture( _SlotNum, _MeasChanNum, 1, DCTM_DMSR_CAPTURE_MODE_AVERAGE, numsamples, secsettling);
                _pDctmDriver->StartDCMsr( _SlotNum, _MeasChanNum, SYNCBUS_LINE_DISABLED, 1, 2.0e-6);  //no of triggers
                _pDctmDriver->WaitWithSlotWrite(5, _SlotNum);
                _pDctmDriver->GenerateDCSelfTestTriggers( _SlotNum, _MeasChanNum);
                _pDctmDriver->ReadDCMsrCapture( _SlotNum, _MeasChanNum, &readingHi, &readingLo, &sourceV,  /*timeout*/1.1*(secsettling + numsamples*1.02e-3), &overrange[0]); //STISTATUS_WARNING = timeout
                _pDctmDriver->StopDCMsr( _SlotNum, _MeasChanNum);
                if( 0)
                {
                    sprintf( mtrErrStr,"Fail: Meter Timeout during captureof last point, Slot %i, Chan %i \n", _SlotNum, _MeasChanNum );
                    _DlogF.printf(mtrErrStr);
                }
                for (short flag = 0 ; flag < 4 ; flag++)
                {
                    if (overrange[flag])
                    {
                        readingHi = 9999999.9; // force failure
                        readingLo = -99999.9; // force failure
                       sprintf( mtrErrStr,"Fail: Meter Over Range, %s, Slot %i, Chan %i \n", overLoadStr[flag], _SlotNum, _MeasChanNum );
                       _DlogF.printf(mtrErrStr);
                    }
                }
                reading1 = readingHi - readingLo;
                pDnlCompareErrArray[2*(pnt+1)-1] = reading1;
                // _DlogF.printf("read[%i]=%f, reading2=%f, reading1=%f, V=%f\n",2*(pnt+1)-1, pDnlCompareErrArray[2*(pnt+1)-1], reading2, reading1, v1);

            }

        }
        else // simulating
        {
            // simulate with 0's for now
            pDnlCompareErrArray[pnt] = 0.0;
        }

        // Break if there was a timeout in the measure
        //if( stiStatus == STISTATUS_WARNING) break;

        // handle user request for reset
        //if( tr_sp->reset_flag != EVs_RUN_MODE ) break;

    } // for( int pnt=
//_pDctmDriver->SetDebug( DCTM_DEBUG_OFF );

    _DlogF.printf( "\n" );

    return( pDnlCompareErrArray );

}


//                unsigned long numSamplesCaptured = 0;
//                _pDctmDriver->StartDCMsr(_SlotNum, _MeasChanNum, SYNCBUS_LINE_DISABLED, 1, 2.0e-6); // trigger readings with Sync bus line 1
//                _pDctmDriver->WaitWithSlotWrite(10, _SlotNum);
//                _pDctmDriver->GenerateDCSelfTestTriggers( _SlotNum, _MeasChanNum );
//                _pDctmDriver->GetDCMsrSamplesCaptured( _SlotNum, _MeasChanNum, &numSamplesCaptured );


//-----------------------------------------------------------------------------
// Method: 			EndpointAdjust
// Description:		Adjust the array relative to the endpoints based on the weighting
// Preconditions:	ConfigSourceAndBuck() and GetDNLErr()
// Inputs:          parray is a pointer to and INL error array
//              GnuPlot    bitnum
// Return:          pointer to the array of INL errors
// Postconditions:  array index 0 is the length of the array. data starts at index=1.
// Notes:
//------------------------------------------------------------------------------
bool DNL2INL::EndpointAdjust( double* parray)
{
    int arrayNumPnts = (int)parray[0];
    double b = 0; // array offset = error at parray[1]
    double m = 0; // array gain = (parray[arrayNumPnts]-parray[1])/(arrayNumPnts-1)

    // protect against bad array
    if( arrayNumPnts<2 || arrayNumPnts>65535 ) return( false );

    // Adjust parray so that enpoints are zero
    // determine offset and gain of the adjustment
    b=parray[1];
    m=(parray[arrayNumPnts]-parray[1])/( (double)(arrayNumPnts-1) );
    for( int pnt=1; pnt<=arrayNumPnts; pnt++)
    {
        parray[pnt] -= (m*(double)(pnt-1) + b);
    }
    return( true );
}


//------------------------------------------------------------------------------
// Method: 			GetBuckChanNum
// Description:		Getter
// Preconditions:	ConfigSourceAndBuck()
// Inputs:          na
// Return:          BuckChanNum between 1 and 4
// Notes:
//------------------------------------------------------------------------------
int DNL2INL::GetBuckChanNum()
{
    return( _BuckChanNum );
}








