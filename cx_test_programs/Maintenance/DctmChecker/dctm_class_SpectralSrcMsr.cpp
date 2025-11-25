//-----------------------------------------------------------------------------
//
//  Module : dctm_class_SpectralSrcMsr.cxx
//  Purpose:  dctm_class_SpectralSrcMsr class
//
//-----------------------------------------------------------------------------
// Class for Common Spectral Instrumentation testing and use in DCV programs
// 


#include "dctm_class_SpectralSrcMsr.h"
#include "GnuPlot.h"
#include "AppsLib/MathUtilLib/dspFunctions.h"
#include "AppsLib/MathUtilLib/dspMeasurement.h"

using namespace DCV;


// EXTERNAL VARIABLES ************************************************************

extern iDctm idctm;
//extern DCTM_RANGE_INFO DctmACMsrRange[];
//extern DCTM_RANGE_INFO DctmACSrcRange[];
extern double DctmACMsrFrequencyDirect[];
extern double DctmACSrcFrequency[];
//extern DCTM_FILTER_INFO DctmACSrcFilter[];

using namespace DCV;
// Class implemetation
//------------------------------------------------------------------------------
// Method: 			SpectralSrcMsr
// Description:		Construct a SpectralSrcMsr class object                 
// Preconditions:	input arguments point to objects
// Inputs:          pMeterManDriver is pointer to an StiMeterMan driver
//                  pdctmdriver is pointer to Dctm driver
//                  istestersimulated is true if tester is being simulated
// Return:          na
// Postconditions:  private properties save the input arguments
// Notes:           
//------------------------------------------------------------------------------
SpectralSrcMsr::SpectralSrcMsr(
                              diagDlogHelper* pDlog, 
                              //StiMeterMan* pMeterManDriver, 
                              Dctm* pdctmdriver, 
                              //StiSba* psbaDriver, 
                              //StiVi* poviDriver, 
                              DctmDcvConnections* pConnections,
                              bool istestersimulated,
                              bool factoryTestMode,
                              int debugACSrcBitMask,
                              int debugACMsrBitMask,
                              bool enable_AWeight_THD_ACSource_Spectrum, 
                              bool enable_AWeight_SNR_ACSource_Spectrum, 
                              bool enable_AWeight_SINAD_ACSource_Spectrum, 
                              bool enable_Nyquist_SNR_ACSource_Spectrum, 
                              bool enable_Nyquist_SINAD_ACSource_Spectrum, 
                              bool enable_Include_Skirt_ACSource_Spectrum )



{
    _pDlog = pDlog;                                                 // Not changed from here on
//   _pMeterManDriver = pMeterManDriver;                             // Not changed from here on
    _pDctmDriver = pdctmdriver;                                     // Not changed from here on
    //_pSbaDriver = psbaDriver;                                       // Not changed from here on
    //_pOviDriver = poviDriver;                                       // Not changed from here on
    _pConnections = pConnections;                                   // Not changed from here on
    _IsTesterSimulated = istestersimulated;                         // Not changed from here on
    _MaxSrcRngV[0]=idctm.GetACSrcRangeVoltage(DCTM_ASRC_RANGE_1_375V); // Not changed from here on
    _MaxSrcRngV[1]=idctm.GetACSrcRangeVoltage(DCTM_ASRC_RANGE_2_75V);  // Not changed from here on
    _MaxSrcRngV[2]=idctm.GetACSrcRangeVoltage(DCTM_ASRC_RANGE_5_5V);   // Not changed from here on
    _MaxSrcRngV[3]=idctm.GetACSrcRangeVoltage(DCTM_ASRC_RANGE_11V);    // Not changed from here on
    _MaxMeasRngV[0]=idctm.GetACMsrRangeVoltage(DCTM_AMSR_RANGE_0_16V); // Not changed from here on
    _MaxMeasRngV[1]=idctm.GetACMsrRangeVoltage(DCTM_AMSR_RANGE_1_6V);  // Not changed from here on
    _MaxMeasRngV[2]=idctm.GetACMsrRangeVoltage(DCTM_AMSR_RANGE_16V);   // Not changed from here on
    _MaxChannelNum=4;                                               // Not changed from here on
    _FactoryTestMode = factoryTestMode;
    _DebugACSrcBitMask = debugACSrcBitMask;     
    _DebugACMsrBitMask = debugACMsrBitMask;
    _Enable_AWeight_THD_ACSource_Spectrum = enable_AWeight_THD_ACSource_Spectrum;
    _Enable_AWeight_SNR_ACSource_Spectrum = enable_AWeight_SNR_ACSource_Spectrum;
    _Enable_AWeight_SINAD_ACSource_Spectrum = enable_AWeight_SINAD_ACSource_Spectrum;
    _Enable_Nyquist_SNR_ACSource_Spectrum = enable_Nyquist_SNR_ACSource_Spectrum;
    _Enable_Nyquist_SINAD_ACSource_Spectrum = enable_Nyquist_SINAD_ACSource_Spectrum;
    _Enable_Include_Skirt_ACSource_Spectrum = enable_Include_Skirt_ACSource_Spectrum;

}



SpectralSrcMsr::~SpectralSrcMsr()
{
}

//------------------------------------------------------------------------------
// Method: 			SetSource
// Description:		Sets the specified Source channel to the specific conditions.
// Preconditions:	Board that source is on must have been initialized.
// Inputs:          TODO:
// Return:          true=success, false=unsuccessful.
// Notes:           Called by public SetTestSource and SetDUTSource.
//------------------------------------------------------------------------------
bool SpectralSrcMsr::SetSource(
                              int slotNum, 
                              int  chanNum, 
                              int rangeNum,
                              double fundamentalFrequency, 
                              double fundamentalAmplitude, 
                              double fundamentalPhase, 
                              int NumberOfHarmonics, 
                              double* harmonicAmplitudesArray, 
                              double* harmonicPhasesArray, 
                              double sineDACOffset, 
                              DCTM_ASRC_CONFIG configMode,
                              double cmOffset )
{
    bool rtnBool=true;
    STISTATUS stiStat = STISTATUS_OK; 


    // Check harmonic data arrays
    if( !harmonicAmplitudesArray || !harmonicPhasesArray ) 
    {
        rtnBool=false;
        _DlogF.printf("Slot=%d Chan=%d SpectralSrcMsr::SetSource: Invalid harmonic arrays", slotNum, chanNum);
        return( rtnBool );
    }

    // Check harmonic data arguments
    if( NumberOfHarmonics < 1 || NumberOfHarmonics > 9 ) 
    {
        rtnBool=false;
        _DlogF.printf("Slot=%d Chan=%d SpectralSrcMsr::SetSource: Invalid number of AC source harmonics argument", slotNum, chanNum);
        return( rtnBool );
    }

    // Check source range arguments
    if( rangeNum < 1 || rangeNum > 4 ) 
    {
        rtnBool=false;
        _DlogF.printf("Slot=%d Chan=%d SpectralSrcMsr::SetSource: Invalid number AC source range argument", slotNum, chanNum);
        return( rtnBool );
    }

    // Check source amplitude and limit to max or min 
    if( fundamentalAmplitude > _MaxSrcRngV[rangeNum-1] ) 
    {
        fundamentalAmplitude = _MaxSrcRngV[rangeNum-1];
    }
    else if( fundamentalAmplitude < 0.0 )
    {
        fundamentalAmplitude = 0.0;
    }
//_pDctmDriver->SetDebug(DCTM_DEBUG_ON);    

    // Set the AC source configuration
    // Determine whether to change ACSrc configuration based on last programmed source and configMode
    if( (_LastSourceProgrammed==DCTM_SPECTRAL_SOURCE_TEST ) && (configMode != _TestSource_ConfigMode_LastProgrammed ) )
    {
        _pDctmDriver->SetACSrcConfiguration(slotNum, chanNum, configMode);
        _TestSource_ConfigMode_LastProgrammed = configMode;
    }
    else if( (_LastSourceProgrammed==DCTM_SPECTRAL_SOURCE_DUT ) && (configMode != _DUTSource_ConfigMode_LastProgrammed ) )
    {
        _pDctmDriver->SetACSrcConfiguration(slotNum, chanNum, configMode);
        _DUTSource_ConfigMode_LastProgrammed = configMode;
    }
    else
    {
        // Configuration is the same
        //_pDctmDriver->SetACSrcConfiguration(slotNum, chanNum, configMode);
    }
	_pDctmDriver->WaitWithSlotWrite(1000 * 1, slotNum);


    // Set the AC source filter
    //_pDctmDriver->SetACSrcFilter(slotNum, chanNum, filter);

    // Set the AC source range
    _pDctmDriver->SetACSrcRange(slotNum, chanNum, _MaxSrcRngV[rangeNum-1] );
//_pDctmDriver->SetDebug(DCTM_DEBUG_DATA); 
	_pDctmDriver->WaitWithSlotWrite(1000 * 1, slotNum);

    // Set the AC source fundamental parameters
//    _DlogF.printf( "\n------------------\nDCV_Debug: SetACSrcFundamental\n------------------\n");
    stiStat = _pDctmDriver->SetACSrcFundamental(slotNum, chanNum, fundamentalFrequency, fundamentalAmplitude, fundamentalPhase, sineDACOffset);
    if( stiStat!=STISTATUS_OK) 
    {
         rtnBool=false;
    }
	_pDctmDriver->WaitWithSlotWrite(1000 * 1, slotNum);

//    _DlogF.printf( "\n------------------\nDCV_Debug: SetACSrcFundamental Chan=%i, fundamentalFrequency=%f, fundamentalAmplitude=%f, fundamentalPhase=%f, sineDACOffset=%f, stiStatus=%i\n------------------\n", chanNum, fundamentalFrequency, fundamentalAmplitude, fundamentalPhase, sineDACOffset, stiStat );  // TODO: remove
//    _pDctmDriver->SetDebug(DCTM_DEBUG_OFF); 

    // Set the AC source harmonic parameters for harmonics 2 to 10
    for(int harmonicArrayIdx = 0; harmonicArrayIdx < NumberOfHarmonics; harmonicArrayIdx++)
    {
        _pDctmDriver->SetACSrcHarmonic(slotNum, chanNum, harmonicArrayIdx + 2, harmonicAmplitudesArray[harmonicArrayIdx], harmonicPhasesArray[harmonicArrayIdx] );
    }
	_pDctmDriver->WaitWithSlotWrite(1000 * 1, slotNum);

    // Set the AC source Common Mode offset
    _pDctmDriver->SetACSrcOffset(slotNum, chanNum, cmOffset);
  
	_pDctmDriver->WaitWithSlotWrite(1000 * 1, slotNum);

    return( rtnBool );
}


//------------------------------------------------------------------------------
// Method: 			StopSource
// Description:		Stops the waveform signal of the specified Source channel.
//                  Disables audio source waveform (Waveform playout
//                  may take up to approximately 5.2uS to stop)
// Preconditions:	Board that source is on must have been initialized. 
//                  Connect().
// Inputs:          TODO:
// Return:          true=success, false=unsuccessful.
// Notes:           Uses Dctm driver StopACSrc()
//                  Called by public SetTestSource and SetDUTSource.
//------------------------------------------------------------------------------
bool SpectralSrcMsr::StopSource( int slotNum, int chanNum )
{
    bool rtnBool=true;

    // Start the AC source
    if(_pDctmDriver->StopACSrc( slotNum, chanNum ) != STISTATUS_OK)
        rtnBool=false;

    return( rtnBool );

}


//------------------------------------------------------------------------------
// Method: 			GetMeasureArray
// Description:		Sets the specified Measure channel to the specific conditions,
//                  and captures an array of data.
// Preconditions:	Board that measure is on must have been initialized.
// Inputs:                   int slotNum,                               Slot number   
//                           int chanNum,                               Channel number
//                           int rangeNum,                              Meter Range number  1= 0.08,2=0.8,3=8
//                           DCTM_METER_CONNECTION_MODE connection,     Connection type, Full diff ,Pseudo Diff....
//                           unsigned int dataArrayNumSamples,         Number of samples to take
//                           double *dataArray,                         The array containing the returned data
//                           bool useSrcClock                           Use alternate Clock instead of source clock
//                           double sampleRate,                         The Sample rate of the ADC
//                           double delay,                              The Delay before starting the ACQ
//                           SYNCBUS_LINE trigger,                      Syncbus line to start ACQ,0 is cpu trigger
//                           DctmDcvConnectACEnum other conn            The driver will reset connections when the configuration is changed
//                           Frequency of fundamental
//           
// Return:          False if Meter over range
// Postconditions:  dataArray contains the Acquired data
// Notes:           default to max sample frequency,0 delay,4096 samples,syncbus default = cpu trigger.
//------------------------------------------------------------------------------
bool SpectralSrcMsr::GetMeasureArray(
                                    int slotNum,              
                                    int chanNum, 
                                    int rangeNum,
                                    DCTM_AMSR_CONFIG connection,
                                    DCTM_AMSR_FILTER useFilter,
                                    unsigned int dataArrayNumSamples,
                                    double *dataArray,
                                    bool useSrcClock,
                                    double sampleRateMsrClock,
                                    double delaySec,
                                    SYNCBUS_LINE trigger,
                                    DctmDcvConnectACEnum  msrConnection,
                                    double Frequency,
                                    unsigned short utp_average,
                                    unsigned long long DisconnectRelays)
{
    double captureTimeOut = 5.0; //sec
    bool overrange[4]; 
    bool rtnBool=true;
    //unsigned int sbaSlot;
    //sbaSlot = SbaSlotForCageSlot(slotNum);
    DiagCriteriaFlt dlogF;
    STISTATUS stiStat = STISTATUS_OK; 

    // Check source range arguments
    if( rangeNum < 1 || rangeNum > 3 )
    {
        _DlogF.printf("Internal Measure Error: Meter Slot=%d Chan=%d SpectralSrcMsr::SetMeasure: Invalid AC Meter range argument %i\n", slotNum, chanNum, rangeNum);
        return( false );
    }

    // Set AC measure Range
    _pDctmDriver->SetACMsrRange (slotNum, chanNum,_MaxMeasRngV[rangeNum-1]);
	_pDctmDriver->WaitWithSlotWrite(1000 * 1, slotNum);

    // Make Configuration Connections
    stiStat =  _pDctmDriver->SetACMsrConfiguration(slotNum, chanNum,connection);
    if( stiStat!=STISTATUS_OK) 
    {
         rtnBool=false;
    }
       
    // Make Additional Measurement Connections
    if( msrConnection != DCTM_CONNECTION_A_NUM )
    {
        _pConnections->ConnectAC( slotNum, chanNum, msrConnection);
    }
	_pDctmDriver->WaitWithSlotWrite(1000 * 1, slotNum);


    // Set the Ac Measurement Filter
    stiStat =  _pDctmDriver->SetACMsrFilter (slotNum, chanNum,useFilter);
    if( stiStat!=STISTATUS_OK) 
    {
          rtnBool=false;
    }
	_pDctmDriver->WaitWithSlotWrite(1000 * 1, slotNum);


    // Select the Measurement Clock
    if(useSrcClock==false)
    {   
        // Select and Programmable Clock
        _pDctmDriver->SetACMsrClock (slotNum, chanNum, DCTM_AMSR_CLOCK_MEASURE);
        stiStat = _pDctmDriver->SetACMsrSampleRate (slotNum,sampleRateMsrClock);
        if( stiStat!=STISTATUS_OK) 
        {
              rtnBool=false;
        }    
    }
    else
    {
        // Set to Source Clock
        stiStat = _pDctmDriver->SetACMsrClock (slotNum, chanNum, DCTM_AMSR_CLOCK_SOURCE);
        if( stiStat!=STISTATUS_OK) 
        {
             return( false );
        }   
    }
	_pDctmDriver->WaitWithSlotWrite(1000 * 1, slotNum);


    
    //do a hard reset on the AD1955
    if( _DebugACMsrBitMask&1 )
    {

        printf("doing a hard reset all AD1955s\n");
        //reset source here and restart
        unsigned short reg18E;
        //now done in driver top level
        //reset alll 1955
        _pDctmDriver->WriteRegister( slotNum, 1, 0x180, 0x0003,0.0);
        _pDctmDriver->ReadRegister( slotNum, 1, 0x109, &reg18E);
        _pDctmDriver->WaitWithSlotWrite(100, slotNum);                           
        _pDctmDriver->WriteRegister( slotNum, 1, 0x180, 0x0002,0.0);
        
        for(int n = 1; n< 5; n++)
        {
            //set AD1955s defaults
            _pDctmDriver->WaitWithSlotWrite(100, slotNum);
            _pDctmDriver->WriteRegister( slotNum, n, 0x188, 0x0000,0.0);
            _pDctmDriver->WaitWithSlotWrite(100, slotNum);
            _pDctmDriver->WriteRegister( slotNum, n, 0x189, 0x0000,0.0);
            _pDctmDriver->WaitWithSlotWrite(100, slotNum);
            _pDctmDriver->WriteRegister( slotNum, n, 0x188, 0x0A00,0.0);
            _pDctmDriver->WaitWithSlotWrite(100, slotNum);
            _pDctmDriver->WriteRegister( slotNum, n, 0x189, 0x0A00,0.0);
        }
		_pDctmDriver->WaitWithSlotWrite(1000 * 10, slotNum);
    
    }



    _pDctmDriver->DisconnectAC(slotNum, chanNum,DisconnectRelays);


    // Start the Measurement Capture
    _WasLastCaptureOverRanged = false;
    stiStat =_pDctmDriver->SetACMsrCapture(slotNum, chanNum, dataArrayNumSamples,Frequency, utp_average );//slot,chan,samples,Test Frequency,utp_average
    if( stiStat!=STISTATUS_OK) 
        {
             return( false );
        } 
	_pDctmDriver->WaitWithSlotWrite(1000 * (int)(1000.0*delaySec), slotNum);
    stiStat =_pDctmDriver->StartACMsr (slotNum, chanNum, trigger);    
    if( stiStat!=STISTATUS_OK) 
        {
             return( false );
        } 
	_pDctmDriver->WaitWithSlotWrite(1000 * 1, slotNum);

    // Get the Captured Samples from the AC Meter
//_pDctmDriver->SetDebug(DCTM_DEBUG_ON);
    stiStat = _pDctmDriver->ReadACMsrCapture (slotNum, chanNum, &dataArray[0], captureTimeOut, &overrange[0]);
//_pDctmDriver->SetDebug(DCTM_DEBUG_OFF);
	_pDctmDriver->WaitWithSlotWrite(1000 * 1, slotNum);

    // Check the Measurement Capture Status
    if( stiStat==STISTATUS_WARNING)
    {
        //dlogF.printf("Internal Measure Error: Fail: Meter Capture STISTATUS_WARNING\n");
        rtnBool=false;
    }
    else if( stiStat==STISTATUS_ERROR)
    {
        //dlogF.printf("Internal Measure Error: Fail: Meter Capture STISTATUS_ERROR\n");
        rtnBool=false;
    }

    //check the meter over range flag
    for(short flag = 0 ; flag < 2 ; flag++)
    {
        if(overrange[flag])
        {
            //dlogF.printf("Internal Measure Error: Fail: Meter Capture Over Range. flag = %d\n",flag);
             _WasLastCaptureOverRanged = true; 
            rtnBool=false;    
        }
    }

    return( rtnBool );//return false if fail or meter over range flag

}


//------------------------------------------------------------------------------
// Method: 			SetSlotChanDefault
// Description:		Sets the specified AC Source and Measure to default conditions.
// Preconditions:	Dctm Board in slot must have been initialized.
// Inputs:          Slot Number to set to default.
//                  Channel Number to set default.
// Return:          true=succes, false=unsuccessful
// Notes:           
//------------------------------------------------------------------------------
bool SpectralSrcMsr::SetSlotChanDefault( int slotNum, int chanNum)
{
    bool rtnBool = true;

    // Set Channel in Slot to AC default condition
    _pDctmDriver->SetACDefault( slotNum, chanNum );

    return( rtnBool );
}


//------------------------------------------------------------------------------
// Method: 			SetDefault
// Description:		Sets all of the AC Source and Measure channels in the
//                  Test and DUT slots to default conditions, and disconnect 
//                  all AC and DC connections.
// Preconditions:	Dctm Boards in slots specified must have been initialized.
// Inputs:          Test slot to set to default.
//                  DUT slot to set to default.
// Return:          true=success, false=unsuccessful.
// Notes:           Uses SetDefault( slot, chan ).
//------------------------------------------------------------------------------
bool SpectralSrcMsr::SetDefault( int testSlotNum, int dutSlotNum )
{
    bool rtnBool = true;

    // Set All channels in both slots to default conditions
    for( int chanNum=1; chanNum<=_MaxChannelNum; chanNum++)
    {
        rtnBool &= SetSlotChanDefault( testSlotNum, chanNum );
        if( dutSlotNum != testSlotNum )
        {
            rtnBool &= SetSlotChanDefault( dutSlotNum, chanNum );
        }
        
    }

    // reset Source Start Flags
    _IsTestSourceStarted = false;
    _IsDUTSourceStarted  = false;

    // reset ACSrc configuration mode members to default
    _TestSource_ConfigMode_LastProgrammed = DCTM_ASRC_CONFIG_RESET;
    _DUTSource_ConfigMode_LastProgrammed = DCTM_ASRC_CONFIG_RESET;

    // Remove all connections
    _pConnections->DisconnectACAll();
    _pConnections->DisconnectDCAll();

    // Remember the reset connection state
    _TestConnect_ACEnum = DCTM_CONNECTION_A_UNKNOWN;
    _DUTConnect_ACEnum  = DCTM_CONNECTION_A_UNKNOWN;

    return( rtnBool );
}

//------------------------------------------------------------------------------
// Method: 			Connect
// Description:		Makes the two connections specified for the specified slots and chans.
// Preconditions:	Dctm Boards in slots specified must have been initialized.
// Inputs:          
// Return:          true=succes, false=unsuccessful.
// Notes:           All arguments are saved in the class for use by DSP() and Plot().
//                  If dutSlotNum==0 then don't try to connect the DUT
//------------------------------------------------------------------------------
bool SpectralSrcMsr::ConnectAC(
                              int testSlotNum, 
                              int testChanNum, 
                              DctmDcvConnectACEnum testConnectACEnum,
                              int dutSlotNum, 
                              int dutChanNum, 
                              DctmDcvConnectACEnum dutConnectACEnum )
{
    bool rtnBool=true;

    // Only do something if something has changed
    if(  _TestConnect_SlotNum != testSlotNum      || 
         _TestConnect_ChanNum != testChanNum      ||
         _TestConnect_ACEnum  != testConnectACEnum ||
         _DUTConnect_SlotNum  != dutSlotNum        ||
         _DUTConnect_ChanNum  != dutChanNum        || 
         _DUTConnect_ACEnum   != dutConnectACEnum   )
    {

        // Make the connection as long as the Test and DUT channels are not the same and in the Same Slot.
        if( testSlotNum==dutSlotNum && testChanNum==dutChanNum)
        {
            _DlogF.printf("SpectralSrcMst::ConnectAC: Invalid Channel assignments - Test Slot(%d) and Chan(%d) can not be the same as DUT Slot(%d) and Chan(%d).\n",
                          testSlotNum, testChanNum, dutSlotNum, dutChanNum );
            rtnBool=false;
        }
        else
        {
            // make the Test slot connections
            if( dutSlotNum!=0) 
                // connect test and dut instruments
                rtnBool &=  _pConnections->ConnectAC( testSlotNum, testChanNum, testConnectACEnum,
                                                      dutSlotNum,    dutChanNum,    dutConnectACEnum  );
            else
                // connect test instruments only
                rtnBool &=  _pConnections->ConnectAC( testSlotNum, testChanNum, testConnectACEnum);
        }

        // Remember the Connections
        _TestConnect_SlotNum=testSlotNum; 
        _TestConnect_ChanNum=testChanNum; 
        _TestConnect_ACEnum=testConnectACEnum;
        _DUTConnect_SlotNum=dutSlotNum; 
        _DUTConnect_ChanNum=dutChanNum; 
        _DUTConnect_ACEnum=dutConnectACEnum;

    } // if something has changed

    return( rtnBool );
}

//------------------------------------------------------------------------------
// Method: 			Connect
// Description:		Makes the AC DVM to Test and DUT
// Preconditions:	ConnectAC must have been called
// Inputs:          
// Return:          true=success, false=unsuccessful.
// Notes:           Uses the test slot and channel specified in ConnectAC
//------------------------------------------------------------------------------
bool SpectralSrcMsr::ConnectACTestDvm( DctmConnectDvmEnum dvmConnectEnum)
{
    bool rtnBool=true;

    // Remember the connection mode enum
    _TestConnect_DvmEnum = dvmConnectEnum;

    // make the Test  slot connections
    rtnBool &= _pConnections->ConnectACDvm( _TestConnect_SlotNum, _TestConnect_ChanNum, dvmConnectEnum );

    return( rtnBool );
}

//------------------------------------------------------------------------------
// Method: 			DisconnectACDvm
// Description:		Removes all the dvm connections for the spectral class test slot and chan.
// Preconditions:	Dctm Boards in slots specified must have been initialized and ConnectAC and ConnectACTestDvm called.
// Inputs:          
// Return:          true=succes, false=unsuccessful.
// Notes:           Uses the test slot and channel specified in ConnectAC, and DvmEnum from ConnectACTestDvm.
//------------------------------------------------------------------------------
bool SpectralSrcMsr::DisconnectACTestDvm( )
{
    bool rtnBool = true;

    // Remove DVM connection to board
    rtnBool &=  _pConnections->DisconnectACDvm( _TestConnect_SlotNum, _TestConnect_ChanNum, _TestConnect_DvmEnum );

    return( rtnBool );
}

//------------------------------------------------------------------------------
// Method: 			SetTestSource
// Description:		Sets the specified Source channel to the specific Test conditions.
// Preconditions:	Board that source is on must have been initialized. 
//                  Connect().
// Inputs:          TODO:
// Return:          true=success, false=unsuccessful.
// Notes:           Calls SetSource().
//                  All arguments are saved in the class for use by DSP() and Plot().
//------------------------------------------------------------------------------
bool SpectralSrcMsr::SetTestSource(
                                  int  testSlotNum,
                                  int  chanNum, 
                                  int rangeNum,
                                  double fundamentalFrequency, 
                                  double fundamentalAmplitude, 
                                  double fundamentalPhase, 
                                  int NumberOfHarmonics,
                                  double* harmonicAmplitudesArray, 
                                  double* harmonicPhasesArray, 
                                  double sineDACOffset, 
                                  DCTM_ASRC_CONFIG configMode,
                                  SYNCBUS_LINE trigger,
                                  double cmOffset )
{
    bool rtnBool=false;

    // Save the Test Source arguments
    _TestSource_SlotNum = testSlotNum; 
    _TestSource_ChanNum = chanNum; 
    _TestSource_RangeNum = rangeNum;
    _TestSource_FundamentalFrequency = fundamentalFrequency; 
    _TestSource_FundamentalAmplitude = fundamentalAmplitude; 
    _TestSource_FundamentalPhase = fundamentalPhase; 
    _TestSource_NumberOfHarmonics = NumberOfHarmonics;
    _TestSource_HarmonicAmplitudesArray = harmonicAmplitudesArray; 
    _TestSource_HarmonicPhasesArray = harmonicPhasesArray; 
    _TestSource_SineDACOffset = sineDACOffset; 
    _TestSource_ConfigMode = configMode;
    _TestSource_TriggerLine = trigger;
    _TestSource_CMOffset = cmOffset; 

    _LastSourceProgrammed = DCTM_SPECTRAL_SOURCE_TEST;  // This is also used in SetSource

    rtnBool = SetSource(
                       _TestSource_SlotNum, 
                       _TestSource_ChanNum, 
                       _TestSource_RangeNum,
                       _TestSource_FundamentalFrequency, 
                       _TestSource_FundamentalAmplitude, 
                       _TestSource_FundamentalPhase, 
                       _TestSource_NumberOfHarmonics,
                       _TestSource_HarmonicAmplitudesArray, 
                       _TestSource_HarmonicPhasesArray, 
                       _TestSource_SineDACOffset, 
                       _TestSource_ConfigMode,
                       _TestSource_CMOffset );

    // Start the source if not started otherwise just changing parameters
    if(_IsTestSourceStarted==false)
    {
        _pDctmDriver->StartACSrc(_TestSource_SlotNum, _TestSource_ChanNum, _TestSource_TriggerLine );
       // _DlogF.printf( "DCV_Debug: TestSourceStarted");
        _IsTestSourceStarted = true;
    }

    return( rtnBool );
}

//------------------------------------------------------------------------------
// Method: 			StopTestSource
// Description:		Stops the waveform signal of the specified Source channel.
//                  Disables audio source waveform (Waveform playout
//                  may take up to approximately 5.2uS to stop)
// Preconditions:	Board that source is on must have been initialized. 
//                  Connect().
// Inputs:          TODO:
// Return:          true=success, false=unsuccessful.
// Notes:           Calls StopSource().
//------------------------------------------------------------------------------
bool SpectralSrcMsr::StopTestSource()
{
    bool rtnBool=false;
    rtnBool = StopSource( _TestSource_SlotNum, _TestSource_ChanNum );
    _IsTestSourceStarted = false;
    return( rtnBool );
}

bool SpectralSrcMsr::SetDUTSource(
                                 int dutSlotNum,
                                 int  chanNum, 
                                 int rangeNum,
                                 double fundamentalFrequency, 
                                 double fundamentalAmplitude, 
                                 double fundamentalPhase, 
                                 int NumberOfHarmonics,
                                 double* harmonicAmplitudesArray, 
                                 double* harmonicPhasesArray, 
                                 double sineDACOffset, 
                                 DCTM_ASRC_CONFIG configMode,
                                 SYNCBUS_LINE trigger,
                                 double cmOffset )
{
    bool rtnBool=false;

    // Save the DUT Source arguments
    _DUTSource_SlotNum = dutSlotNum; 
    _DUTSource_ChanNum = chanNum; 
    _DUTSource_RangeNum = rangeNum;
    _DUTSource_FundamentalFrequency = fundamentalFrequency; 
    _DUTSource_FundamentalAmplitude = fundamentalAmplitude; 
    _DUTSource_FundamentalPhase = fundamentalPhase; 
    _DUTSource_NumberOfHarmonics = NumberOfHarmonics;
    _DUTSource_HarmonicAmplitudesArray = harmonicAmplitudesArray; 
    _DUTSource_HarmonicPhasesArray = harmonicPhasesArray; 
    _DUTSource_SineDACOffset = sineDACOffset; 
    _DUTSource_ConfigMode = configMode;
    _DUTSource_TriggerLine = trigger;
    _DUTSource_CMOffset = cmOffset; 

    _LastSourceProgrammed = DCTM_SPECTRAL_SOURCE_DUT;   // This is also used in SetSource

    rtnBool = SetSource(
                       _DUTSource_SlotNum, 
                       _DUTSource_ChanNum, 
                       _DUTSource_RangeNum,
                       _DUTSource_FundamentalFrequency, 
                       _DUTSource_FundamentalAmplitude, 
                       _DUTSource_FundamentalPhase, 
                       _DUTSource_NumberOfHarmonics,
                       _DUTSource_HarmonicAmplitudesArray, 
                       _DUTSource_HarmonicPhasesArray, 
                       _DUTSource_SineDACOffset, 
                       _DUTSource_ConfigMode,
                       _DUTSource_CMOffset );

    // Start the source if not started otherwise just changing parameters
    if(_IsDUTSourceStarted==false)
    {
        _pDctmDriver->StartACSrc(_DUTSource_SlotNum, _DUTSource_ChanNum, _DUTSource_TriggerLine );
        //_DlogF.printf( "DCV_Debug: DUTSourceStarted");
        _IsDUTSourceStarted = true;
    }

    return( rtnBool );
}

//------------------------------------------------------------------------------
// Method: 			StopDUTSource
// Description:		Stops the waveform signal of the specified Source channel.
//                  Disables audio source waveform (Waveform playout
//                  may take up to approximately 5.2uS to stop)
// Preconditions:	Board that source is on must have been initialized. 
//                  Connect().
// Inputs:          TODO:
// Return:          true=success, false=unsuccessful.
// Notes:           Calls StopSource().
//------------------------------------------------------------------------------
bool SpectralSrcMsr::StopDUTSource()
{
    bool rtnBool=false;
    rtnBool = StopSource( _DUTSource_SlotNum, _DUTSource_ChanNum );
    _IsDUTSourceStarted = false;
    return( rtnBool );
}

//------------------------------------------------------------------------------
// Method: 			GetTestMeasureArray
// Description:		Sets the specified Measure channel to the specific conditions,
//                  and captures an array of Test data.
// Preconditions:	Board that measure is on must have been initialized.
//                  Connect(), SetTestSource(), SetDUTSource() 
// Inputs:          TODO:
// Return:          true=success, false=unsuccessful.
// Notes:           Called by public GetTestMeasureArray and GetDUTMeasureArray.
//                  All arguments are saved in the class for use by DSP() and Plot().
//------------------------------------------------------------------------------
bool SpectralSrcMsr::GetTestMeasureArray(
                                        int slotNum,
                                        int chanNum,
                                        int rangeNum,
                                        DCTM_AMSR_CONFIG connection,
                                        DCTM_AMSR_FILTER useFilter,
                                        unsigned int timeDataArrayLen,
                                        double* timeDataArray,
                                        bool useSrcClock,
                                        double sampleRateMsrClock, // TODO = AM_MAX_SAMPLE_RATE
                                        double delaySec,
                                        SYNCBUS_LINE trigger,
                                        DctmDcvConnectACEnum msrConnection,
                                        double Frequency,
                                        unsigned short utp_average,
                                        unsigned long long DisconnectRelays)
{
    bool rtnBool = true;

    // Save the Test Measure Arguments
    _TestMeasure_SlotNum = slotNum;              
    _TestMeasure_ChanNum = chanNum; 
    _TestMeasure_RangeNum = rangeNum;
    _TestMeasure_Connection = connection;
    _TestMeasure_UseFilter = useFilter;
    _TestMeasure_TimeDomainLen = timeDataArrayLen;
    _TestMeasure_TimeDomainArray = timeDataArray;

    _TestMeasure_UseSrcClock = useSrcClock;
    _TestMeasure_sampleRateMsrClock = sampleRateMsrClock; 
    _TestMeasure_DelaySec = delaySec;
    _TestMeasure_TriggerLine = trigger;
    _TestMeasure_ADDConnection = msrConnection;
    _TestMeasure_Frequency = Frequency;
    _TestMeasure_UtpAverage = utp_average;
    _TestMeasure_DisconnectRelays = DisconnectRelays;





    rtnBool = GetMeasureArray(
                             _TestMeasure_SlotNum,              
                             _TestMeasure_ChanNum, 
                             _TestMeasure_RangeNum,
                             _TestMeasure_Connection,
                             _TestMeasure_UseFilter,
                             _TestMeasure_TimeDomainLen,
                             _TestMeasure_TimeDomainArray,
                             _TestMeasure_UseSrcClock,
                             _TestMeasure_sampleRateMsrClock,
                             _TestMeasure_DelaySec,
                             _TestMeasure_TriggerLine,
                             _TestMeasure_ADDConnection,
                             _TestMeasure_Frequency,
                             _TestMeasure_UtpAverage,
                             _TestMeasure_DisconnectRelays
                             );
    _LastMeterMeasured = DCTM_SPECTRAL_METER_TEST;
    return( rtnBool );
}

//------------------------------------------------------------------------------
// Method: 			GetDUTMeasureArray
// Description:		Sets the specified Measure channel to the specific conditions,
//                  and captures an array of Test data.
// Preconditions:	Board that measure is on must have been initialized.
//                  Connect(), SetTestSource(), SetDUTSource() 
// Inputs:          TODO:
// Return:          true=success, false=unsuccessful.
// Notes:           Called by public GetTestMeasureArray and GetDUTMeasureArray.
//                  All arguments are saved in the class for use by DSP() and Plot().
//------------------------------------------------------------------------------
bool SpectralSrcMsr::GetDUTMeasureArray(
                                        int slotNum,
                                        int chanNum,
                                        int rangeNum,
                                        DCTM_AMSR_CONFIG connection,
                                        DCTM_AMSR_FILTER useFilter,
                                        unsigned int timeDataArrayLen,
                                        double* timeDataArray,
                                        bool useSrcClock,
                                        double sampleRateMsrClock, // TODO = AM_MAX_SAMPLE_RATE
                                        double delaySec,
                                        SYNCBUS_LINE trigger,
                                        DctmDcvConnectACEnum msrConnection,
                                        double Frequency,
                                        unsigned short utp_average,
                                        unsigned long long DisconnectRelays )
{
    bool rtnBool = true;

    // Save the Test Measure Arguments
    _DUTMeasure_SlotNum = slotNum;              
    _DUTMeasure_ChanNum = chanNum; 
    _DUTMeasure_RangeNum = rangeNum;
    _DUTMeasure_Connection = connection;
    _DUTMeasure_UseFilter = useFilter;
    _DUTMeasure_TimeDomainLen = timeDataArrayLen;
    _DUTMeasure_TimeDomainArray = timeDataArray;

    _DUTMeasure_UseSrcClock = useSrcClock;
    _DUTMeasure_sampleRateMsrClock = sampleRateMsrClock; 
    _DUTMeasure_DelaySec = delaySec;
    _DUTMeasure_TriggerLine = trigger;
    _DUTMeasure_ADDConnection = msrConnection;
    _DUTMeasure_Frequency = Frequency;
    _DUTMeasure_UtpAverage = utp_average;
    _DUTMeasure_DisconnectRelays = DisconnectRelays;




    rtnBool = GetMeasureArray(
                             _DUTMeasure_SlotNum,              
                             _DUTMeasure_ChanNum, 
                             _DUTMeasure_RangeNum,
                             _DUTMeasure_Connection,
                             _DUTMeasure_UseFilter,
                             _DUTMeasure_TimeDomainLen,
                             _DUTMeasure_TimeDomainArray,
                             _DUTMeasure_UseSrcClock,
                             _DUTMeasure_sampleRateMsrClock,
                             _DUTMeasure_DelaySec,
                             _DUTMeasure_TriggerLine,
                             _DUTMeasure_ADDConnection,
                             _DUTMeasure_Frequency,
                             _DUTMeasure_UtpAverage,
                             _DUTMeasure_DisconnectRelays
                             );
    _LastMeterMeasured = DCTM_SPECTRAL_METER_DUT;
     return( rtnBool );
}


//------------------------------------------------------------------------------
// Method: 			DSP
// Description:		DSP processes time data into frequency domain data,
//                  using the time data array obtained by GetTestMeasureArray().
// Preconditions:	Connect(), SetTestSource(), SetDUTSource() GetTestMeasureArray()
// Inputs:          Array and length to place Frequency Data into.
// Return:          true=success, false=unsuccessful.
// Notes:           All arguments are saved in the class for use by Plot().
//------------------------------------------------------------------------------
bool SpectralSrcMsr::DSP(
                        double* FreqDomainMagArray, 
                        double* FreqDomainPhaseArray,
                        unsigned int freqDomainLen,
                        bool updateDSPArgsOnly,
                        double audioNoiseBWLoFreq,
                        double audioNoiseBWHiFreq,
                        double wideNoiseBWLoFreq,
                        double wideNoiseBWHiFreq,
                        bool doMagAndPhaseOnly
                        )
{
    bool rtnBool=true;
//    double sampleRate= 768.0e3;
//    double utp = 0.001;
//    int dutSourceCycles = 1;
//    int fundamentalBin = 1;
//    unsigned int measLen=768;
//    double fundamentalFrequency=1.0e3;
//    double* timeDomainArray;

    // Save DSP arguments
    _DSP_FreqDomainMagArray = FreqDomainMagArray; 
    _DSP_FreqDomainLen = freqDomainLen; 
    _DSP_AudioNoiseBWLoFreq = audioNoiseBWLoFreq;
    _DSP_AudioNoiseBWHiFreq = audioNoiseBWHiFreq;
    _DSP_WideNoiseBWLoFreq = wideNoiseBWLoFreq;
    _DSP_WideNoiseBWHiFreq = wideNoiseBWHiFreq;

    ////////////////////////////////////////////////////////////////////////
    // Process _Test/DUTMeasure_TimeDomainArray into _DSP_FreqDomainMagArray
    ////////////////////////////////////////////////////////////////////////

    // Calculate Spectral Values
    _DSP_FreqDomainLen = freqDomainLen; 
    _DSP_FreqDomainMagArray = FreqDomainMagArray; 
    _DSP_FreqDomainPhaseArray = FreqDomainPhaseArray; 
    _DSP_NumberOfHarmonics = 9;

    // Determine ACSrc sampling parameters based on last measure
    if( _LastMeterMeasured==DCTM_SPECTRAL_METER_TEST )
    {
        if( _TestMeasure_UseSrcClock==true )
            _DSP_SampleRate = 768.0e3;
        else
            _DSP_SampleRate = _TestMeasure_sampleRateMsrClock;
        _DSP_TimeDomainLen = _TestMeasure_TimeDomainLen;
        _DSP_Utp = _DSP_TimeDomainLen / _DSP_SampleRate;
        _DSP_TimeDomainArray = _TestMeasure_TimeDomainArray;
    }
    else // DUT Meter
    {
        if( _DUTMeasure_UseSrcClock==true )
            _DSP_SampleRate = 768.0e3;
        else
            _DSP_SampleRate = _DUTMeasure_sampleRateMsrClock;
        _DSP_TimeDomainLen = _DUTMeasure_TimeDomainLen;
        _DSP_Utp = _DSP_TimeDomainLen / _DSP_SampleRate;
        _DSP_TimeDomainArray = _DUTMeasure_TimeDomainArray;
    }
    _DSP_BinFreq = 1.0/_DSP_Utp;

    // Determine ACSrc frequency parameters base on last programmed source
    if( _LastSourceProgrammed==DCTM_SPECTRAL_SOURCE_TEST )
    {
        _DSP_SourceCycles = (int)( _DSP_Utp * _TestSource_FundamentalFrequency + 0.0001);
        _DSP_FundamentalBin = (int)( _TestSource_FundamentalFrequency/_DSP_SampleRate * _DSP_TimeDomainLen + 0.50);
        _DSP_FundamentalFrequency = _TestSource_FundamentalFrequency;
    }
    else
    {
        _DSP_SourceCycles = (int)( _DSP_Utp * _DUTSource_FundamentalFrequency + 0.0001);
        _DSP_FundamentalBin = (int)( _DUTSource_FundamentalFrequency/_DSP_SampleRate * _DSP_TimeDomainLen + 0.50 );
        _DSP_FundamentalFrequency = _DUTSource_FundamentalFrequency;
    }

    // calculate the Bandwidth bins
    _DSP_AudioNoiseBWLoBin = (int)(_DSP_AudioNoiseBWLoFreq/_DSP_BinFreq)+1;
    if( _DSP_AudioNoiseBWLoBin<1 ) _DSP_AudioNoiseBWLoBin=1;
    if( _DSP_AudioNoiseBWLoBin>_DSP_FreqDomainLen-1 ) _DSP_AudioNoiseBWLoBin=_DSP_FreqDomainLen-1;

    _DSP_AudioNoiseBWHiBin = (int)(_DSP_AudioNoiseBWHiFreq/_DSP_BinFreq)-1; 
    if( _DSP_AudioNoiseBWHiBin<1 ) _DSP_AudioNoiseBWHiBin=1;
    if( _DSP_AudioNoiseBWHiBin>_DSP_FreqDomainLen-1 ) _DSP_AudioNoiseBWHiBin=_DSP_FreqDomainLen-1;

    _DSP_WideNoiseBWLoBin = (int)(_DSP_WideNoiseBWLoFreq/_DSP_BinFreq)+1; 
    if( _DSP_WideNoiseBWLoBin<1 ) _DSP_WideNoiseBWLoBin=1;
    if( _DSP_WideNoiseBWLoBin>_DSP_FreqDomainLen-1 ) _DSP_WideNoiseBWLoBin=_DSP_FreqDomainLen-1;

    _DSP_WideNoiseBWHiBin = (int)(_DSP_WideNoiseBWHiFreq/_DSP_BinFreq)-1;
    if( _DSP_WideNoiseBWHiBin<1 ) _DSP_WideNoiseBWHiBin=1;
    if( _DSP_WideNoiseBWHiBin>_DSP_FreqDomainLen-1 ) _DSP_WideNoiseBWHiBin=_DSP_FreqDomainLen-1;

    if( _DebugACSrcBitMask&4096 ) // print Audio Frequencies and bins and DSP parameters
    {
        _DlogF.printf( "\tDCV_Debug: AudioNoiseBW: LoFreq=%f, HiFreq=%f, WideNoiseBW: LoFreq=%f, HiFreq=%f\n", _DSP_AudioNoiseBWLoFreq, _DSP_AudioNoiseBWHiFreq, _DSP_WideNoiseBWLoFreq, _DSP_WideNoiseBWHiFreq );
        _DlogF.printf( "\tDCV_Debug: AudioNoiseBW: LoBin=%i, HiBin=%i, WideNoiseBW: LoBin=%i, HiBin=%i\n", _DSP_AudioNoiseBWLoBin, _DSP_AudioNoiseBWHiBin, _DSP_WideNoiseBWLoBin, _DSP_WideNoiseBWHiBin );
        _DlogF.printf( "\tDCV_Debug: Utp=%f, FundFreq=%f, Samples=%i, Bins=%i, Cycles=%i, FundBin=%i, BinFreq=%f\n", _DSP_Utp, _DSP_FundamentalFrequency, _DSP_TimeDomainLen, _DSP_FreqDomainLen, _DSP_SourceCycles, _DSP_FundamentalBin, _DSP_BinFreq );
    }


    // Do not perform DSP if you only want to recalculate DSP arguments 
    if (updateDSPArgsOnly == false)
    {
        //////////////////////
        // Mag FFTs
        //////////////////////
        Magfft( _DSP_TimeDomainLen, false, _DSP_TimeDomainArray, _DSP_FreqDomainMagArray );


        /////////////
        // Phase FFTs
        /////////////
        PhaseResponse (_DSP_TimeDomainLen, _DSP_TimeDomainArray ,_DSP_FreqDomainPhaseArray, /*unWrap*/false);   

    }

    ///////
    // DC
    ///////
    _DSP_DC = _DSP_FreqDomainMagArray[0];


    ////////////////////////
    // Fundamental Amplitude
    ////////////////////////
    _DSP_Amplitude = _DSP_FreqDomainMagArray[_DSP_FundamentalBin];


    ////////////////////////
    // Fundamental Frequency
    ////////////////////////
    _DSP_Frequency = _DSP_FundamentalFrequency;


    ////////////////////
    // Fundamental Phase
    ////////////////////
    _DSP_Phase = _DSP_FreqDomainPhaseArray[_DSP_FundamentalBin];

    //////////////////////
    // Harmonics
    //////////////////////
    _DSP_NumHarmonics=9;
    unsigned int harmBin=0;
    for( int harmNum=2; harmNum<=_DSP_NumHarmonics+1; harmNum++)
    {
        harmBin = _DSP_FundamentalBin*harmNum;
        if( harmBin< _DSP_FreqDomainLen )
        {
            _DSP_HarmonicAmplitudesArray[harmNum-2] = _DSP_FreqDomainMagArray[harmBin];
            _DSP_HarmonicPhasesArray[harmNum-2]     = _DSP_FreqDomainPhaseArray[harmBin];
        }
        else
        {
            _DSP_HarmonicAmplitudesArray[harmNum-2] = 0.0;
            _DSP_HarmonicPhasesArray[harmNum-2]     = 0.0;
        }
    }


    // Don't calculate all the rest of the parameters if not interested
    if( doMagAndPhaseOnly==false )
    {

        //////////////
        // Audio Noise 
        //////////////
        _DSP_AudioNoise = (1.0/sqrt(2.0)) * SqrtSumSqs( _DSP_FreqDomainMagArray, _DSP_FreqDomainLen, _DSP_FundamentalBin, /*start*/_DSP_AudioNoiseBWLoBin, /*stop*/_DSP_AudioNoiseBWHiBin, 
                                                        /*DC*/false, /*Fund*/false, /*Harms*/false, /*noise*/true, /*AWeight*/false, _DSP_BinFreq );  // Vrms

        _DSP_AudioNoiseAWeighted = (1.0/sqrt(2.0)) * SqrtSumSqs( _DSP_FreqDomainMagArray, _DSP_FreqDomainLen, _DSP_FundamentalBin, /*start*/_DSP_AudioNoiseBWLoBin, /*stop*/_DSP_AudioNoiseBWHiBin, 
                                                                 /*DC*/false, /*Fund*/false, /*Harms*/false, /*noise*/true, /*AWeight*/true, _DSP_BinFreq );  // Vrms

        // Select A weighted Noise
        //if( _DebugACSrcBitMask&1024 )  // Turn off using A Weighting for Debug purposes
        //{
        //    // Use Non-A-Weighting
        //    _DlogF.printf("\tDCV_Debug: Audio Noise A-weighting disabled\n");
        //}
        //else
        if( _Enable_AWeight_SNR_ACSource_Spectrum == true)
        {
            // Use A-Weighting
            _DSP_AudioNoise = _DSP_AudioNoiseAWeighted;
        }

        //////////////////////
        // Audio Noise Density
        //////////////////////
        _DSP_AudioNoiseDensity = _DSP_AudioNoise / sqrt( _DSP_AudioNoiseBWHiFreq - _DSP_AudioNoiseBWLoFreq);


        //////////////////////
        // Wide Noise 
        //////////////////////
        _DSP_WideNoise = (1.0/sqrt(2.0)) * SqrtSumSqs( _DSP_FreqDomainMagArray, _DSP_FreqDomainLen, _DSP_FundamentalBin, /*start*/_DSP_AudioNoiseBWLoBin, /*stop*/_DSP_WideNoiseBWHiBin, 
                                                       /*DC*/false, /*Fund*/false, /*Harms*/false, /*noise*/true, /*AWeight*/false, _DSP_BinFreq );


        //////////////////////
        // Full Noise 
        //////////////////////
        _DSP_FullNoise = (1.0/sqrt(2.0)) * SqrtSumSqs( _DSP_FreqDomainMagArray, _DSP_FreqDomainLen, _DSP_FundamentalBin, /*start*/1, /*stop*/_DSP_FreqDomainLen, 
                                                       /*DC*/false, /*Fund*/false, /*Harms*/false, /*noise*/true, /*AWeight*/false, _DSP_BinFreq );  // Full Fourier Spectrum

        //////////////////////
        // Noise Floor
        //////////////////////
        _DSP_NoiseFloor = 20.0*log10(_DSP_AudioNoise/1.0); // dBv of Audio Noise


        //////////////////////
        // THD
        //////////////////////
        _DSP_THD = 20.0*log10( SqrtSumSqs( _DSP_FreqDomainMagArray, _DSP_FreqDomainLen, _DSP_FundamentalBin, /*start*/_DSP_AudioNoiseBWLoBin, /*stop at 10th harm*/(10*_DSP_FundamentalBin<=_DSP_AudioNoiseBWHiBin)?(10*_DSP_FundamentalBin):_DSP_AudioNoiseBWHiBin,
                                           /*DC*/false, /*Fund*/false, /*Harms*/true, /*noise*/false, /*AWeight*/_Enable_AWeight_THD_ACSource_Spectrum, _DSP_BinFreq ) / _DSP_FreqDomainMagArray[_DSP_FundamentalBin] );  

        _DSP_THDF = 20.0*log10( SqrtSumSqs( _DSP_FreqDomainMagArray, _DSP_FreqDomainLen, _DSP_FundamentalBin, /*start*/1, /*stop at 10th harm*/(10*_DSP_FundamentalBin<=_DSP_FreqDomainLen)?(10*_DSP_FundamentalBin):_DSP_FreqDomainLen, 
                                           /*DC*/false, /*Fund*/false, /*Harms*/true, /*noise*/false, /*AWeight*/false, _DSP_BinFreq ) / _DSP_FreqDomainMagArray[_DSP_FundamentalBin] );  

        //////////////////////
        // THD+Noise
        //////////////////////
        //double _DSP_THDNoise2 = 0.0;  // Total Harmonic Distortion + Noise
        bool useAWeightnoiseAndHarms = true;
        if( ( _DebugACSrcBitMask&2048 ) || (_Enable_AWeight_SINAD_ACSource_Spectrum == false) ) // Disable THD+Noise A-weighting
        {
            useAWeightnoiseAndHarms=false;
            //_DlogF.printf("\tDCV_Debug: Noise&Harmonics A-weighting disabled\n");
        }

        // AudioBand limited
        _DSP_NoiseAndHarms = SqrtSumSqs( _DSP_FreqDomainMagArray, _DSP_FreqDomainLen, _DSP_FundamentalBin, /*start*/_DSP_AudioNoiseBWLoBin, /*stop*/_DSP_AudioNoiseBWHiBin, 
                                         /*DC*/false, /*Fund*/false, /*Harms*/true, /*noise*/true, /*AWeight*/useAWeightnoiseAndHarms, _DSP_BinFreq );  
        // Nyquist Band
        _DSP_NoiseAndHarmsF = SqrtSumSqs( _DSP_FreqDomainMagArray, _DSP_FreqDomainLen, _DSP_FundamentalBin, /*start*/1, /*stop*/_DSP_FreqDomainLen, 
                                         /*DC*/false, /*Fund*/false, /*Harms*/true, /*noise*/true, /*AWeight*/false, _DSP_BinFreq );  


        _DSP_THDNoise = 20.0*log10( _DSP_NoiseAndHarms / _DSP_FreqDomainMagArray[_DSP_FundamentalBin]  );  


        //////////////////////
        // SNR
        //////////////////////

        if( _Enable_AWeight_SNR_ACSource_Spectrum == true)
        {
            // Use A-Weighting
            _DSP_SNR = 20.0*log10( _DSP_Amplitude / (sqrt(2.0)*_DSP_AudioNoiseAWeighted) );        // Signal to Noise Ratio A-Weighted
        }
        else
        {
            // Use Non-A-Weighting across audio band
            _DSP_SNR = 20.0*log10( _DSP_Amplitude / (sqrt(2.0)*_DSP_AudioNoise)  );       // Signal to Noise Ratio
        }

        // Use Non-A-Weighting for full spectrum
        _DSP_SNRF = 20.0*log10( _DSP_Amplitude / (sqrt(2.0)*_DSP_FullNoise) );        // Signal to Noise Ratio across Nyquist


        //////////////////////
        // SINAD
        //////////////////////
        _DSP_SINAD = 20.0*log10( _DSP_FreqDomainMagArray[_DSP_FundamentalBin] / ( sqrt(2.0)*_DSP_NoiseAndHarms) );

        _DSP_SINADF = 20.0*log10( _DSP_FreqDomainMagArray[_DSP_FundamentalBin] / ( sqrt(2.0)*_DSP_NoiseAndHarmsF) );

        //////////////////////
        // SFDR
        //////////////////////
        _DSP_MaxSpur=0.0;
        _DSP_MaxSpurBin=0;
        _DSP_MaxSpurH=0.0;
        _DSP_MaxSpurBinH=0;
        _DSP_MaxSpurF=0.0;
        _DSP_MaxSpurBinF=0;
        _DSP_MaxSpurX=0.0;
        _DSP_MaxSpurBinX=0;
        bool skipSkirt = ( !(_DebugACSrcBitMask&512) || (_Enable_Include_Skirt_ACSource_Spectrum==false) );// Turn Off Ignoring Fundamental Skirt Bins
        for(unsigned int bin=_DSP_AudioNoiseBWLoBin; bin<=_DSP_FreqDomainLen; bin++)
        {
            if( bin==_DSP_FundamentalBin ) continue;
            if(  (skipSkirt==true)  && bin>=(_DSP_FundamentalBin-10) && bin<=(_DSP_FundamentalBin+10)  ) continue;
            // Audio Band
            if( _DSP_FreqDomainMagArray[bin]>_DSP_MaxSpur && bin<=_DSP_AudioNoiseBWHiBin )
            {
                _DSP_MaxSpur=_DSP_FreqDomainMagArray[bin];
                _DSP_MaxSpurBin = bin;
            }
            // Harmonic Window - 20Hz up to but not including first harmonic after the fundamental
            if( _DSP_FreqDomainMagArray[bin]>_DSP_MaxSpurH && bin<_DSP_FundamentalBin*2 )
            {
                _DSP_MaxSpurH=_DSP_FreqDomainMagArray[bin];
                _DSP_MaxSpurBinH = bin;
            }
            // Full Band - from 2nd harmonic to Nyquist
            if( _DSP_FreqDomainMagArray[bin]>_DSP_MaxSpurF && bin>=_DSP_FundamentalBin*2 )
            {
                _DSP_MaxSpurF=_DSP_FreqDomainMagArray[bin];
                _DSP_MaxSpurBinF = bin;
            }
            // Non Harmonic Full Band - from 2nd harmonic to Nyquist excluding all harmonics
            if( _DSP_FreqDomainMagArray[bin]>_DSP_MaxSpurX && bin>_DSP_FundamentalBin*2 && ((bin%_DSP_FundamentalBin)!=0) )
            {
                _DSP_MaxSpurX=_DSP_FreqDomainMagArray[bin];
                _DSP_MaxSpurBinX = bin;
            }
            if(_DebugACSrcBitMask&256) // Print all bin spurs
                printf( "\tDCV_Debug: bin=%u spur=%fV\n", bin, _DSP_FreqDomainMagArray[bin]);
        }

        // Audio Band
        _DSP_SFDR = 20.0*log10( _DSP_FreqDomainMagArray[_DSP_FundamentalBin] / _DSP_MaxSpur );

        // Harmonic Window - 20Hz up to but not including first harmonic after the fundamental
        _DSP_SFDRH = 20.0*log10( _DSP_FreqDomainMagArray[_DSP_FundamentalBin] / _DSP_MaxSpurH );

        // Full Band - from 2nd harmonic to Nyquist
        _DSP_SFDRF = 20.0*log10( _DSP_FreqDomainMagArray[_DSP_FundamentalBin] / _DSP_MaxSpurF );

        // Full Band - from 2nd harmonic to Nyquist excluding all harmonics
        _DSP_SFDRX = 20.0*log10( _DSP_FreqDomainMagArray[_DSP_FundamentalBin] / _DSP_MaxSpurX );

        // AWeighting is undefined for frequency > 20kHz
        //if( (_DSP_MaxSpurBinF * _DSP_BinFreq)<=20e6 )
        //{
        //    _DSP_SFDRA = 20.0*log10( _DSP_FreqDomainMagArray[_DSP_FundamentalBin] /(_DSP_MaxSpurF * AWeight((double)_DSP_MaxSpurBinF*_DSP_BinFreq)) );
        //}
        //else
        //{
            //_DSP_SFDRA = ; ????
        //}



        //////////////////////
        // Spurs
        //////////////////////
        _DSP_NumSpurs=9;
        unsigned int maxBinArray[20]={0,0,0,0,0, 0,0,0,0,0, 0,0,0,0,0, 0,0,0,0,0};
        bool isPreviousSpur = false;
        for( int i=0; i<20; i++) maxBinArray[i]=-1;
        for( int spurNum=1; spurNum<=_DSP_NumSpurs; spurNum++)
        {
            // reset values for this spur hunt
            double maxAmpl=0.0;
            int maxBin=0;

            //find the largest spur in all the bins
            for( unsigned int bin=1; bin<_DSP_FreqDomainLen; bin++ )
            {
                // skip fundamental and harmonics
                if( (bin%_DSP_FundamentalBin)==0  ) continue;

                // skip previously found max spur bins
                isPreviousSpur = false;
                for( int s=1; s<spurNum; s++)
                {
                    if( bin==maxBinArray[s-1] )
                    {
                        isPreviousSpur=true;
                        break;
                    }

                }
                if( isPreviousSpur==true ) continue;

                // remember the largest spur and bin
                if( _DSP_FreqDomainMagArray[bin]>maxAmpl )
                {
                    maxAmpl = _DSP_FreqDomainMagArray[bin];
                    maxBin = bin;
                }

            } // for bin

            // remember the max spurs bins found
            maxBinArray[spurNum-1] = maxBin;

            // remember the spur amplitudes and frequencies
            _DSP_SpurAmplitudesArray[spurNum-1] =maxAmpl;
            _DSP_SpurFrequenciesArray[spurNum-1] = (double)maxBin * _DSP_BinFreq ;

        } // for spurNum

        // Test Parameters against the DSP Library
        if( _DebugACSrcBitMask&4096 ) // print Audio Frequencies and bins and DSP parameters
        {
            double _DSP_AudioNoise2 = measureNoiseRms( _DSP_TimeDomainLen, _DSP_FundamentalBin, _DSP_TimeDomainArray, _DSP_AudioNoiseBWLoBin, _DSP_AudioNoiseBWHiBin );
            printf( "\tDCV_Debug: AudioBW Noise= %f %f\n", _DSP_AudioNoise, _DSP_AudioNoise2 );

            double _DSP_AudioNoiseDensity2 = measureNoiseRms( _DSP_TimeDomainLen, _DSP_FundamentalBin, _DSP_TimeDomainArray, _DSP_AudioNoiseBWLoBin, _DSP_AudioNoiseBWHiBin ) 
                                             / sqrt( _DSP_AudioNoiseBWHiFreq - _DSP_AudioNoiseBWLoFreq);
            printf( "\tDCV_Debug:  AudioBW Noise Density= %f %f\n", _DSP_AudioNoiseDensity*1.0e6, _DSP_AudioNoiseDensity2*1.0e6 );

            double _DSP_WideNoise2 = measureNoiseRms( _DSP_TimeDomainLen, _DSP_FundamentalBin, _DSP_TimeDomainArray, 1, _DSP_WideNoiseBWHiBin );
            printf( "\tDCV_Debug: WideBW Noise= %f %f\n", _DSP_WideNoise, _DSP_WideNoise2 );

            double _DSP_FullNoise2 = measureNoiseRms( _DSP_TimeDomainLen, _DSP_FundamentalBin, _DSP_TimeDomainArray, 1, _DSP_FreqDomainLen); // Full Fourier spectrum
            printf( "\tDCV_Debug: FullBW Noise= %f %f\n", _DSP_FullNoise, _DSP_FullNoise2 );

            printf("\tDCV_Debug: DSP_FundamentalBin=%u DSP_FreqDomainMagArray[_DSP_FundamentalBin]=%f\n",_DSP_FundamentalBin, _DSP_FreqDomainMagArray[_DSP_FundamentalBin]);

            double _DSP_THD2 = measureTHD( _DSP_TimeDomainLen, _DSP_FundamentalBin, _DSP_NumberOfHarmonics, _DSP_TimeDomainArray, /*inDB*/true, 1, _DSP_AudioNoiseBWHiBin ); // Total Harmonic Distortion
            printf( "\tDCV_Debug: THD= %f %f\n", _DSP_THD, _DSP_THD2 );

            printf( "\tDCV_Debug: THD+N= %f NA\n", _DSP_THDNoise );

            double _DSP_SINAD2 = measureSINAD(  _DSP_TimeDomainLen, _DSP_FundamentalBin, _DSP_TimeDomainArray, _DSP_AudioNoiseBWLoBin, _DSP_AudioNoiseBWHiBin );  // Signal-including-noise-and-distortion to noise-and-distortion
            printf( "\tDCV_Debug: SINAD= %f %f\n", _DSP_SINAD, _DSP_SINAD2 );

            double percentFundamental = ( _DSP_AudioNoiseBWHiFreq /_DSP_FundamentalFrequency - 1.0) * 100.0;
            double _DSP_SFDR2 = measureSFDR( _DSP_TimeDomainLen, _DSP_FundamentalBin, _DSP_TimeDomainArray, percentFundamental ); // Sprious Free Dynamic Range ( main signal power to greatest spur )
            printf( "\tDCV_Debug: SFDR= %f %f, maxSpur=%f maxSpurBin=%i\n", _DSP_SFDR, _DSP_SFDR2, _DSP_MaxSpur, _DSP_MaxSpurBin );
        } // end if( _DebugACSrcBitMask&4096 )

    } // end  if( doMagAndPhaseOnly!=true )



    return( rtnBool );

}

bool SpectralSrcMsr::PlotFFT(
                            bool plotEnabled,
                            const char* title, ... ) // plots frequency domain data only
{
    bool rtnBool = PlotFFT( plotEnabled, plotEnabled, false, plotEnabled, plotEnabled, plotEnabled, title );
    return( rtnBool );
}
//------------------------------------------------------------------------------
// Method: 			PlotFFT
// Description:		Plots the DSP Frequency domain array as an FFT
// Preconditions:	Connect(), SetTestSource(), SetDUTSource() GetTestMeasureArray(), DSP()
// Inputs:          Enable and Title
// Return:          true=success, false=unsuccessful.
// Notes:           
//------------------------------------------------------------------------------
bool SpectralSrcMsr::PlotFFT(
                            bool plotEnableTime,
                            bool plotEnableFreq,
                            bool plotEnablePhase,
                            bool plotEnableHarmMags,
                            bool plotEnableHarmPhases,
                            bool plotEnableMulti,
                            const char* title, ... ) // plots frequency domain data only
{
    bool rtnBool=false;
    char plotDescription[1024] = "";
    char xAxisDescscription[100] = "";

    const char TimeDataFileName[100]="/tmp/TimeDomainArray.dat";
    const char MagDataFileName[100]="/tmp/DSPMagArray.dat";
    const char HarmMagDataFileName[100]="/tmp/DSPHarmMagArray.dat";
    const char HarmPhaseDataFileName[100]="/tmp/DSPHarmPhaseArray.dat";
    const char* multiPlotFileNames[4] = { "/tmp/TimeDomainArray.dat", "/tmp/DSPMagArray.dat", "/tmp/DSPHarmMagArray.dat", "/tmp/DSPHarmPhaseArray.dat"};

    DctmPnuPlot* pPlot = new DctmPnuPlot();

    //1
    double plotLimit = 0;
    if( _LastMeterMeasured == DCTM_SPECTRAL_METER_TEST )
        if(_TestMeasure_Connection>=DCTM_AMSR_CONFIG_DIFF_NULL)
        {
            plotLimit = _MaxMeasRngV[ _TestMeasure_RangeNum-1 ] /4.0;
        }
        else
        {
            plotLimit = _MaxMeasRngV[ _TestMeasure_RangeNum-1 ] *2.0;//1.2;
        }
    else
        if(_DUTMeasure_Connection>=DCTM_AMSR_CONFIG_DIFF_NULL)
        {
            plotLimit = _MaxMeasRngV[ _DUTMeasure_RangeNum-1 ] /4.0;
        }
        else
        {
            plotLimit = _MaxMeasRngV[ _DUTMeasure_RangeNum-1 ] *2.0;//1.2;
        }

    pPlot->SaveData( "/tmp/TimeDomainArray.dat", _DSP_TimeDomainArray, _DSP_TimeDomainLen ); 
    sprintf(  plotDescription, "Time Domain,%s",title);
    sprintf(  xAxisDescscription, "Points (1 point = %.3E sec)",1.0/_DSP_SampleRate);
    pPlot->PlotData( plotEnableTime, "/tmp/TimeDomainArray.dat", plotDescription, xAxisDescscription,1, _DSP_TimeDomainLen, /*logscale*/false, "Volts", -plotLimit, plotLimit, false, "Time Domain" );
    //1a
    unsigned int xAxisLen = _DSP_TimeDomainLen/_DSP_SourceCycles;
    pPlot->PlotData( plotEnableTime, "/tmp/TimeDomainArray.dat", plotDescription, xAxisDescscription,1, xAxisLen, /*logscale*/false, "Volts", -plotLimit, plotLimit, false, "Time Domain" );

    //2
    pPlot->SaveData( "/tmp/DSPMagArray.dat", _DSP_FreqDomainMagArray, _DSP_FreqDomainLen ); 
    sprintf(  plotDescription, "Freq Domain Mags, %s", title );
    xAxisLen = 11*_DSP_FundamentalBin;
    if(xAxisLen>_DSP_FreqDomainLen)
    {
        xAxisLen=_DSP_FreqDomainLen;
    }

    double plotMaxZoomY = _TestSource_FundamentalAmplitude>0.0 ? (50.0e-6*_TestSource_FundamentalAmplitude/10.0) : 1.0e-5; // For spectrum noise test where amplitude = 0.0V
    sprintf(  xAxisDescscription, "Bins (1 bin = %.1f Hz)",_DSP_BinFreq);
    pPlot->PlotData( plotEnableFreq, "/tmp/DSPMagArray.dat", plotDescription, xAxisDescscription,_DSP_FundamentalBin-25, _DSP_FundamentalBin+110,/*logscale*/false, "Volts", 0.0,plotMaxZoomY,  true, "Frequency Domain Magnitude", true, true, 0, 0.0, 0.0 );
    //3
    double plotMaxY = _TestSource_FundamentalAmplitude>0.0 ? 22.0 : 1.0e-5;  // For spectrum noise test where amplitude = 0.0V
    pPlot->PlotData( plotEnableFreq, "/tmp/DSPMagArray.dat", plotDescription, xAxisDescscription,1, xAxisLen,           /*logscale*/false, "Volts", 1.0e-8,plotMaxY,  true, "Frequency Domain Magnitude" );
    pPlot->PlotData( plotEnableFreq, "/tmp/DSPMagArray.dat", plotDescription, xAxisDescscription,1, _DSP_AudioNoiseBWHiBin,    /*logscale*/false, "Volts", 1.0e-8,plotMaxY,  true, "Frequency Domain Magnitude" );
    pPlot->PlotData( plotEnableFreq, "/tmp/DSPMagArray.dat", plotDescription, xAxisDescscription,1, _DSP_FreqDomainLen, /*logscale*/false, "Volts", 1.0e-8,plotMaxY,  true, "Frequency Domain Magnitude" );

    //4
    pPlot->SaveData( "/tmp/DSPPhaseArray.dat", _DSP_FreqDomainPhaseArray, _DSP_FreqDomainLen ); 
    sprintf(  plotDescription, "Freq Domain Phase, %s", title );
    pPlot->PlotData( plotEnablePhase, "/tmp/DSPPhaseArray.dat", plotDescription, xAxisDescscription,1, xAxisLen/*_DSP_FreqDomainLen*/, /*logscale*/false, "Radians", -3.1416,+3.1416,  false, "Frequency Domain Phase" );
    //5
    pPlot->PlotData( plotEnablePhase, "/tmp/DSPPhaseArray.dat", plotDescription, xAxisDescscription,1, /*xAxisLen*/_DSP_FreqDomainLen, /*logscale*/false, "Radians", -3.1416,+3.1416,  false, "Frequency Domain Phase" );


    //6
    pPlot->SaveData( "/tmp/DSPHarmMagArray.dat", _DSP_HarmonicAmplitudesArray, _DSP_NumHarmonics ); 
    sprintf(  plotDescription, "Harm Mags, %s", title );
    pPlot->PlotData( plotEnableHarmMags, "/tmp/DSPHarmMagArray.dat", plotDescription, "Harmonics-2",1, _DSP_NumHarmonics, /*logscale*/false, "Volts", 1.0e-8,22.0,  true, "Harmonics Mag", true, true, 0, 0.0, 0.0 );

    //7
    pPlot->SaveData( "/tmp/DSPHarmPhaseArray.dat", _DSP_HarmonicPhasesArray, _DSP_NumHarmonics ); 
    sprintf(  plotDescription, "Harm Phases, %s",title);
    pPlot->PlotData( plotEnableHarmPhases, "/tmp/DSPHarmPhaseArray.dat", plotDescription, "Harmonics-2",1, _DSP_NumHarmonics, /*logscale*/false, "Radians", -3.141592654,+3.141592654,  false, "Harmonics Phase", true, true, 0, 0.0, 0.0 );

    //8
    multiPlotFileNames[0]=TimeDataFileName;
    multiPlotFileNames[1]=MagDataFileName;
    multiPlotFileNames[2]=HarmMagDataFileName;
    multiPlotFileNames[3]=HarmPhaseDataFileName;

    if( plotEnableMulti==true)
        pPlot->MultiPlotData( (const char**)multiPlotFileNames, 4);

    if ( pPlot != NULL)
    {
        delete pPlot;
    }

    return( rtnBool );
}

//------------------------------------------------------------------------------
// Method: 			ReportDSP
// Description:		Makes the DSP Report String and reports to a file
// Preconditions:	Connect(), SetTestSource(), SetDUTSource() GetTestMeasureArray(), DSP()
// Inputs:          Enable and report file name
// Return:          true=success, false=unsuccessful.
// Notes:           
//------------------------------------------------------------------------------
bool SpectralSrcMsr::ReportDSP(
                              bool reportEnabled,
                              bool verboseEnable,
                              const char* reportFileName ) 
{
    bool rtnBool=false;
    FILE* fp;

    // Skip the report if not enabled
    if( reportEnabled==false) return( rtnBool );

    // Mark the Report Time
    char  zReportTimeStr[24];
    time_t reportTime;
    time ( &reportTime );
    tm t;
    struct tm* ptmReport = localtime_r ( &reportTime, &t );
    strftime( zReportTimeStr, 24,"%Y%m%d%H%M", ptmReport);

    _DSP_ReportString = "\n-----------------------------DSP Report-----------------------------------------------\n";
    _DSP_ReportString.concatSprintf( "ReportFileName,%s\n", reportFileName );
    _DSP_ReportString += "\n";
    _DSP_ReportString.concatSprintf( "Program_Name  ,%s\n", _pDlog->Program_Name.getSafeString() );
    _DSP_ReportString.concatSprintf( "TestName      ,%s\n", _pDlog->Test_Name.getSafeString() );
    _DSP_ReportString.concatSprintf( "Date          ,%s\n", zReportTimeStr);
    _DSP_ReportString.concatSprintf( "Board         ,%i\n", _pDlog->Test_BoardSerialNumber );
    _DSP_ReportString.concatSprintf( "Test_SlotNum  ,%i\n", _pDlog->Test_SlotNum);
    _DSP_ReportString.concatSprintf( "Test_ChanNum  ,%i\n", _pDlog->Test_ChanNum);
    _DSP_ReportString.concatSprintf( "Test_RngNum   ,%i\n", _pDlog->Parameter_RangeNum);
    _DSP_ReportString.concatSprintf( "DUT_ChanNum   ,%i\n", _DUTSource_ChanNum);
    _DSP_ReportString.concatSprintf( "ParamName     ,%s\n", _pDlog->Parameter_Name.getSafeString() );
    _DSP_ReportString.concatSprintf( "ParamDescript ,%s\n", _pDlog->Parameter_Description.getSafeString() );
    _DSP_ReportString += "\n";
    _DSP_ReportString.concatSprintf("DSP_SampleRate,          %f\n",     _DSP_SampleRate);
    _DSP_ReportString.concatSprintf("DSP_TimeDomainLen,       %i\n",     _DSP_TimeDomainLen);
    _DSP_ReportString.concatSprintf("DSP_Utp,                 %f Sec\n", _DSP_Utp);
    _DSP_ReportString.concatSprintf("DSP_FundamentalFrequency,%f Hz\n",  _DSP_FundamentalFrequency);
    _DSP_ReportString.concatSprintf("DSP_SourceCycles,        %i\n",     _DSP_SourceCycles);
    _DSP_ReportString.concatSprintf("DSP_FundamentalBin,      %i\n",     _DSP_FundamentalBin);
    _DSP_ReportString.concatSprintf("DSP_BinFreq,             %f\n",     _DSP_BinFreq);
    _DSP_ReportString += "\n";
    _DSP_ReportString += "-----------------------------DSP Results---------------------------------------------\n";
    _DSP_ReportString.concatSprintf( "\tDSP_FreqDomainLen, %i, num\n",     _DSP_FreqDomainLen );
    _DSP_ReportString.concatSprintf( "\tDSP_DC,            %f, Vdc\n",     _DSP_DC );
    _DSP_ReportString.concatSprintf( "\tDSP_Amplitude,     %f, Vp\n",      _DSP_Amplitude );
    _DSP_ReportString.concatSprintf( "\tDSP_Phase,         %f, rad\n",     _DSP_Phase );
    _DSP_ReportString.concatSprintf( "\tDSP_FullNoise,     %f, Vrms\n",    _DSP_FullNoise );
    _DSP_ReportString.concatSprintf( "\tDSP_WideNoise,     %f, Vrms\n",    _DSP_WideNoise );
    _DSP_ReportString.concatSprintf( "\tDSP_AudioNoise,    %f, Vrms\n",    _DSP_AudioNoise );
    _DSP_ReportString.concatSprintf( "\tDSP_AudioNoiseDensity, %f, nVrms/rHz\n",  _DSP_AudioNoiseDensity*1.0e9 );
    _DSP_ReportString.concatSprintf( "\tDSP_AudioNoiseFloor,   %f, dBv\n",       _DSP_NoiseFloor );
    _DSP_ReportString.concatSprintf( "\tDSP_THD,           %f, dBc\n",     _DSP_THD );
    _DSP_ReportString.concatSprintf( "\tDSP_THD+Noise,     %f, dBc\n",     _DSP_THDNoise );
    _DSP_ReportString.concatSprintf( "\tDSP_SNR,           %f, dBc\n",     _DSP_SNR );
    _DSP_ReportString.concatSprintf( "\tDSP_SINAD,         %f, dBc\n",     _DSP_SINAD );
    _DSP_ReportString.concatSprintf( "\tDSP_SFDR,          %f, dBc\n",     _DSP_SFDR );

    for( int harmNum=2; harmNum<=_DSP_NumHarmonics+1; harmNum++)
    {
        _DSP_ReportString.concatSprintf( "\tDSP_HarmonicAmplitudesArray[%i], %f, Vp\n", harmNum, _DSP_HarmonicAmplitudesArray[harmNum-2] );
    }
    for( int harmNum=2; harmNum<=_DSP_NumHarmonics+1; harmNum++)
    {
       _DSP_ReportString.concatSprintf( "\tDSP_HarmonicPhasesArray[%i], %f, rad\n",     harmNum, _DSP_HarmonicPhasesArray[harmNum-2] );
    }

    for( int spurNum=1; spurNum<=_DSP_NumSpurs; spurNum++)
    {
        _DSP_ReportString.concatSprintf( "\tDSP_SpurAmplitudesArray[%i], %f, Vp\n", spurNum, _DSP_SpurAmplitudesArray[spurNum-1] );
    }
    for( int spurNum=1; spurNum<=_DSP_NumSpurs; spurNum++)
    {
        _DSP_ReportString.concatSprintf( "\tDSP_SpurFrequenciesArray[%i], %f, Hz\n", spurNum, _DSP_SpurFrequenciesArray[spurNum-1] );
    }
    for( int bin=0; bin<=5; bin++)
    {
        _DSP_ReportString.concatSprintf( "\tDSP_FreqDomainMagArray[%i], %f, Vp\n", bin, _DSP_FreqDomainMagArray[bin] );
    }
    for( unsigned int bin=_DSP_FundamentalBin-5; bin<=_DSP_FundamentalBin+25; bin++)
    {
        _DSP_ReportString.concatSprintf( "\tDSP_FreqDomainMagArray[%i], %f, Vp\n", bin, _DSP_FreqDomainMagArray[bin] );
    }
    _DSP_ReportString += "\n";

    if( verboseEnable==true )
    {
        _DSP_ReportString += "--------------------Test DUT Connections Conditions---------------------------------\n";
    _DSP_ReportString.concatSprintf( "\t\tTestConnect_SlotNum, %i\n",     _TestConnect_SlotNum );
    _DSP_ReportString.concatSprintf( "\t\tTestConnect_ChanNum, %i\n",     _TestConnect_ChanNum );
    _DSP_ReportString.concatSprintf( "\t\tTestConnect_ACEnum, %i\n",      _TestConnect_ACEnum );
    _DSP_ReportString.concatSprintf( "\t\tDUTConnect_SlotNum, %i\n",      _DUTConnect_SlotNum );
    _DSP_ReportString.concatSprintf( "\t\tDUTConnect_ChanNum, %i\n",      _DUTConnect_ChanNum );
    _DSP_ReportString.concatSprintf( "\t\tDUTConnect_ACEnum, %i\n",       _DUTConnect_ACEnum );
        _DSP_ReportString += "\n";
        _DSP_ReportString += "-----------------------Test Source Conditions---------------------------------------\n";
    _DSP_ReportString.concatSprintf( "\t\tTestSource_SlotNum, %i\n",                   _TestSource_SlotNum );
    _DSP_ReportString.concatSprintf( "\t\tTestSource_ChanNum, %i\n",                   _TestSource_ChanNum );
    _DSP_ReportString.concatSprintf( "\t\tTestSource_RangeNum, %i\n",                  _TestSource_RangeNum );
    _DSP_ReportString.concatSprintf( "\t\tTestSource_FundamentalFrequency, %f\n",      _TestSource_FundamentalFrequency );
    _DSP_ReportString.concatSprintf( "\t\tTestSource_FundamentalAmplitude, %f\n",      _TestSource_FundamentalAmplitude );
    _DSP_ReportString.concatSprintf( "\t\tTestSource_FundamentalPhase, %f\n",          _TestSource_FundamentalPhase );
    _DSP_ReportString.concatSprintf( "\t\tTestSource_NumberOfHarmonics, %i\n",         _TestSource_NumberOfHarmonics );

    for( int harmNum=2; harmNum<=_TestSource_NumberOfHarmonics+1; harmNum++)
    {
            _DSP_ReportString.concatSprintf( "\t\tTestSource_HarmonicAmplitudesArray[%i], %f\n",  harmNum,  _TestSource_HarmonicAmplitudesArray[harmNum-2] );
    }
    for( int harmNum=2; harmNum<=_TestSource_NumberOfHarmonics+1; harmNum++)
    {
            _DSP_ReportString.concatSprintf( "\t\tTestSource_HarmonicPhasesArray[%i], %f\n",      harmNum,  _TestSource_HarmonicPhasesArray[harmNum-2] );
    }

    _DSP_ReportString.concatSprintf( "\t\tTestSource_SineDACOffset, %f\n",             _TestSource_SineDACOffset );
    _DSP_ReportString.concatSprintf( "\t\tTestSource_ConfigMode, %i\n",                _TestSource_ConfigMode );
    _DSP_ReportString.concatSprintf( "\t\tTestSource_TriggerLine, %i\n",               _TestSource_TriggerLine );
    _DSP_ReportString.concatSprintf( "\t\tTestSource_CMOffset, %f\n",                  _TestSource_CMOffset );
        _DSP_ReportString += "\n";
        _DSP_ReportString += "-------------------------DUT Source Conditions--------------------------------------\n";
    _DSP_ReportString.concatSprintf( "\t\tDUTSource_SlotNum, %i\n",                   _DUTSource_SlotNum );
    _DSP_ReportString.concatSprintf( "\t\tDUTSource_ChanNum, %i\n",                   _DUTSource_ChanNum );
    _DSP_ReportString.concatSprintf( "\t\tDUTSource_RangeNum, %i\n",                  _DUTSource_RangeNum );
    _DSP_ReportString.concatSprintf( "\t\tDUTSource_FundamentalFrequency, %f\n",      _DUTSource_FundamentalFrequency );
    _DSP_ReportString.concatSprintf( "\t\tDUTSource_FundamentalAmplitude, %f\n",      _DUTSource_FundamentalAmplitude );
    _DSP_ReportString.concatSprintf( "\t\tDUTSource_FundamentalPhase, %f\n",          _DUTSource_FundamentalPhase );
    _DSP_ReportString.concatSprintf( "\t\tDUTSource_NumberOfHarmonics, %i\n",         _DUTSource_NumberOfHarmonics );

    for( int harmNum=2; harmNum<=_DUTSource_NumberOfHarmonics+1; harmNum++)
    {
            _DSP_ReportString.concatSprintf( "\t\tDUTSource_HarmonicAmplitudesArray[%i], %f\n", harmNum,  _DUTSource_HarmonicAmplitudesArray[harmNum-2] );
    }
    for( int harmNum=2; harmNum<=_DUTSource_NumberOfHarmonics+1; harmNum++)
    {
            _DSP_ReportString.concatSprintf( "\t\tDUTSource_HarmonicPhasesArray[%i], %f\n",     harmNum,  _DUTSource_HarmonicPhasesArray[harmNum-2] );
    }

    _DSP_ReportString.concatSprintf( "\t\tDUTSource_SineDACOffset, %f\n",             _DUTSource_SineDACOffset );
    _DSP_ReportString.concatSprintf( "\t\tDUTSource_ConfigMode, %i\n",                _DUTSource_ConfigMode );
    _DSP_ReportString.concatSprintf( "\t\tDUTSource_TriggerLine, %i\n",               _DUTSource_TriggerLine );
    _DSP_ReportString.concatSprintf( "\t\tDUTSource_CMOffset, %f\n",                  _DUTSource_CMOffset );
    _DSP_ReportString += "\n";
    _DSP_ReportString += "------------------------Test Measure Conditions-------------------------------------\n";
    _DSP_ReportString.concatSprintf( "\t\tTestMeasure_Slot_Num, %i\n",              _TestMeasure_SlotNum );
    _DSP_ReportString.concatSprintf( "\t\tTestMeasure_ChanNum, %i\n",               _TestMeasure_ChanNum );
    _DSP_ReportString.concatSprintf( "\t\tTestMeasure_Connection, %i\n",            _TestMeasure_Connection );
    _DSP_ReportString.concatSprintf( "\t\tTestMeasure_TimeDomainLen, %i\n",         _TestMeasure_TimeDomainLen );
    _DSP_ReportString.concatSprintf( "\t\tTestMeasure_UseSrcClock, %i\n",           _TestMeasure_UseSrcClock );
    _DSP_ReportString.concatSprintf( "\t\tTestMeasure_sampleRateMsrClock, %f\n",    _TestMeasure_sampleRateMsrClock );
    _DSP_ReportString.concatSprintf( "\t\tTestMeasure_DelaySec, %f\n",              _TestMeasure_DelaySec );
    _DSP_ReportString.concatSprintf( "\t\tTestMeasure_TriggerLine, %i\n",           _TestMeasure_TriggerLine );
    _DSP_ReportString.concatSprintf( "\t\tTestMeasure_ADDConnection, %i\n",            _TestMeasure_ADDConnection );
    _DSP_ReportString += "\n";
    _DSP_ReportString += "------------------------DUT Measure Conditions-------------------------------------\n";
    _DSP_ReportString.concatSprintf( "\t\tDUTMeasure_Slot_Num, %i\n",              _DUTMeasure_SlotNum );
    _DSP_ReportString.concatSprintf( "\t\tDUTMeasure_ChanNum, %i\n",               _DUTMeasure_ChanNum );
    _DSP_ReportString.concatSprintf( "\t\tDUTMeasure_Connection, %i\n",            _DUTMeasure_Connection );
    _DSP_ReportString.concatSprintf( "\t\tDUTMeasure_TimeDomainLen, %i\n",         _DUTMeasure_TimeDomainLen );
    _DSP_ReportString.concatSprintf( "\t\tDUTMeasure_UseSrcClock, %i\n",           _DUTMeasure_UseSrcClock );
    _DSP_ReportString.concatSprintf( "\t\tDUTMeasure_sampleRateMsrClock, %f\n",    _DUTMeasure_sampleRateMsrClock );
    _DSP_ReportString.concatSprintf( "\t\tDUTMeasure_DelaySec, %f\n",              _DUTMeasure_DelaySec );
    _DSP_ReportString.concatSprintf( "\t\tDUTMeasure_TriggerLine, %i\n",           _DUTMeasure_TriggerLine );
    _DSP_ReportString.concatSprintf( "\t\tDUTMeasure_ADDConnection, %i\n",      _DUTMeasure_ADDConnection );
    _DSP_ReportString += "\n";

    } // verboseEnable

    if( reportEnabled==true )
    {
        // To Data Viewer
        _DlogF.printf( "%s\n", _DSP_ReportString.getSafeString() );

        // To File
        fp = fopen( reportFileName, "w" );
        if( fp != NULL )
        {
            fprintf( fp, "%s\n", _DSP_ReportString.getSafeString() );
            fclose( fp );
        }
        rtnBool=true;
    }
    return( rtnBool );
}


///////////
// Getters
// ////////

    double  SpectralSrcMsr::GetDC()
    {
        return( _DSP_DC);
    }

    double  SpectralSrcMsr::GetAmplitude()
    {
        return( _DSP_Amplitude);
    }


    double  SpectralSrcMsr::GetPhase()
    {
        return( _DSP_Phase);
    }

double  SpectralSrcMsr::GetFullNoise() // deprecate
    {
        return( _DSP_FullNoise);
    }


    double  SpectralSrcMsr::GetAudioNoiseDensity() // Vrms/rootHz for DSP Audio Lo to Hi Bandwith
    {
        return( _DSP_AudioNoiseDensity);
    }
    double  SpectralSrcMsr::GetAudioNoise()    //Vrms for DSP Audio Lo to Hi Bandwidth
    {
        return( _DSP_AudioNoise);
    }
    double  SpectralSrcMsr::GetAudioNoiseAweighted()    //Vrms for DSP Audio Lo to Hi Bandwidth
    {
        return( _DSP_AudioNoiseAWeighted);
    }
    double  SpectralSrcMsr::GetWideNoise()     //Vrms for DSP Audio Lo to Hi Bandwidth
    {
        return( _DSP_WideNoise);
    }

    double  SpectralSrcMsr::GetTHD()       // Total Harmonic Distortion
    {
        return( _DSP_THD);
    }

    double  SpectralSrcMsr::GetFullTHD()       // Total Harmonic Distortion Full Bandwidth
    {
        return( _DSP_THDF);
    }

    double  SpectralSrcMsr::GetTHDNoise()  // Total Harmonic Distortion + Noise
    {
        return( _DSP_THDNoise);
    }

    double  SpectralSrcMsr::GetSNR()       // Signal to Noise Ratio
    {
        return( _DSP_SNR);
    }

    double  SpectralSrcMsr::GetFullSNR()       // Signal to Noise Ratio Full Bandwidth
    {
        return( _DSP_SNRF);
    }


    double  SpectralSrcMsr::GetFullMaxSpur()      // Sprious Free Dynamic Range (  2nd harmonic to greatest spur Full Bandwidth )
    {
        return( _DSP_MaxSpurF);
    }
    int     SpectralSrcMsr::GetFullMaxSpurBin()
    {
        return( _DSP_MaxSpurBinF);
    }

    double  SpectralSrcMsr::GetNonHarmonicMaxSpur()      // Sprious Free Dynamic Range ( 2nd harmonic to greatest spur Full Bandwidth excluding all harmonics )
    {
        return( _DSP_MaxSpurX);
    }
    int     SpectralSrcMsr::GetNonHarmonicMaxSpurBin()
    {
        return( _DSP_MaxSpurBinX);
    }

    double  SpectralSrcMsr::GetHarmWindowMaxSpur()      // Sprious Free Dynamic Range ( main signal power to greatest spur up to but not including the first harmonic )
    {
        return( _DSP_MaxSpurH);
    }
    int     SpectralSrcMsr::GetHarmWindowMaxSpurBin()
    {
        return( _DSP_MaxSpurBinH);
    }


    double  SpectralSrcMsr::GetHarmWindowSFDR()      // Sprious Free Dynamic Range ( main signal power to greatest spur up to but not including the first harmonic )
    {
        return( _DSP_SFDRH);
    }

    double  SpectralSrcMsr::GetFullSFDR()      // Sprious Free Dynamic Range ( 2nd Harmonic to greatest spur Full Bandwidth )
    {
        return( _DSP_SFDRF);
    }

    double  SpectralSrcMsr::GetNonHarmonicSFDR()      // Sprious Free Dynamic Range ( 2nd Harmonic to greatest excluding all harmonics )
    {
        return( _DSP_SFDRX);
    }



    void    SpectralSrcMsr::GetHarmonicMagnitudesArray( double* harmMagArray, int harmLen, double MainHarmScalingFactor )
    {
        for( int harmNum=2; harmNum<=harmLen+1; harmNum++)
        {
            harmMagArray[harmNum-2] = MainHarmScalingFactor*_DSP_HarmonicAmplitudesArray[harmNum-2];
            //printf("harmMagArray[%i]=%f\n", harmNum, harmMagArray[harmNum-2] );
        }
    }

    void    SpectralSrcMsr::GetHarmonicPhasesArray( double* harmPhaseArray, int harmLen )
    {
//        double pi = 3.141592654;
        for( int harmNum=2; harmNum<=harmLen+1; harmNum++)
        {
            // Phase 
            harmPhaseArray[harmNum-2] = _DSP_HarmonicPhasesArray[harmNum-2];
            //printf("harmPhaseArray[%i]=%f \n",  harmNum, harmPhaseArray[harmNum-2]);  
        }
    }


    unsigned int SpectralSrcMsr::CalcDataLen( double srcFreq, double sampleFreq, double utp )
    {

        unsigned int timeDataLen = (unsigned int)( utp*sampleFreq );

        // Protect from too many samples
        if( timeDataLen>2000000) timeDataLen=2000000;

        return( timeDataLen );
    }


    bool    SpectralSrcMsr::WasLastCaptureOverRanged()
    {
        return( _WasLastCaptureOverRanged );
    }


    //------------------------------------------------------------------------------
    // Method: 			SqrtSumSqs
    // Description:		Calculate sum of frequency domain bins.
    // Preconditions:	None
    // Inputs:          
    // Return:          Sum of frequency domain bins
    // Notes:           Use in DSP method
    //------------------------------------------------------------------------------
    double SpectralSrcMsr::SqrtSumSqs( double* freqDomainArray, int freqDomainLen, int fundBin, int startBin, int stopBin, bool includeDC, bool includeFund, bool includeHarms, bool includeNoise, bool useAWeight, double binFreq )
    {
        double binSqSum=0.0;
        double binSum=0.0;

        // check input arguments
        if( freqDomainArray==NULL) return( 9999.1);
        if( freqDomainLen<=0) return( 9999.2);
        if( fundBin<=0) return( 9999.3);
        if( fundBin>freqDomainLen || startBin>freqDomainLen || startBin>freqDomainLen ) return( 9999.4 ); 

        if( startBin<0) startBin=0;
        if( stopBin<=0) stopBin=freqDomainLen;

        bool skipSkirt = ( !(_DebugACSrcBitMask&512) || (_Enable_Include_Skirt_ACSource_Spectrum==false) );// Turn Off Ignoring Fundamental Skirt Bins
        //_DlogF.printf("\tDCV_Debug: fundBin=%i, startBin=%i, stopBin=%i, binFreq=%f, skipSkirt=%i\n", fundBin, startBin, stopBin, binFreq, skipSkirt);

        // calculate the sum
        for( int bin=startBin; bin<stopBin; bin++)
        {
            bool add2SqSum=false;

            // ignore the first bin
            if( (bin>=(fundBin-1) && bin<fundBin) || (bin>fundBin && (bin<=fundBin+1)) ) continue;

            // ignore spurs in +/-10 bins around the fundamental
            if(  (skipSkirt==true) && ( (bin>=(fundBin-10) && bin<fundBin) || (bin>fundBin && (bin<=fundBin+10)) ) ) continue;

            // RSS the bin values to be included
            if( bin==0)
            {
               // DC
               if( includeDC==true) add2SqSum=true;
            }
            else if( bin%fundBin==0 )
            {
                // fundamental or harmonic
                if( bin==fundBin )
                {
                    // fundamental
                    if( includeFund==true) { add2SqSum=true;}
                }
                else
                {
                    // harmonic
                    if( includeHarms==true ){ add2SqSum=true;}
                }
            }
            else
            {
                // Noise
                if( includeNoise==true) add2SqSum=true;
            }

            if( add2SqSum==true) 
            {
                if( useAWeight==false )
                {
                    binSqSum += freqDomainArray[bin]*freqDomainArray[bin];
                }
                else
                {
                    // AWeighting is undefined for frequency > 20kHz
                    if( (bin*binFreq)<=20e6 )
                    {
                        binSqSum += freqDomainArray[bin] * AWeight((double)bin*binFreq) * freqDomainArray[bin] * AWeight((double)bin*binFreq);
                    }
                    else
                    {
                        binSqSum += 0.0; //freqDomainArray[bin]*freqDomainArray[bin];
                    }
                }
                if(_DebugACSrcBitMask&256) // Print a bin values
                     printf("\tDCV_Debug: bin= %i, val=%f, Aweight=%f, binSqSumx1.0e6= %f\n", bin, freqDomainArray[bin], AWeight((double)bin*binFreq), binSqSum*1.0e6 );
            }
                
        }
        binSum=sqrt( binSqSum );

        return( binSum);
    }

    double SpectralSrcMsr::AWeight( double frequency )
    {
        double Aweight=0.0;

        double freq2 = frequency*frequency;
        double freq4 = freq2 * freq2;
        double N1  = 1.2589254179;
        double N22 = 12200.0*12200.0;
        double D12 = 20.6*20.6;
        double D22 = 107.7*107.7;
        double D32 = 737.9*737.9;
        double D42 = 12200.0*12200.0;

        // R(f) = 10^0.1 * 12200^2 * f^4 / (  (f^2+20.6^2) * sqrt( (f^2+107.7^2)*f^2+737.9^2) ) * (f^2+12200^2)  )
        Aweight = N1 * N22 * freq4 / (  (freq2+D12) * sqrt( (freq2+D22)*(freq2+D32) ) * (freq2+D42) );

        return( Aweight );
    }

    bool SpectralSrcMsr::UT_SqrtSumSqs( int testMask )
    {
        bool rtnBool=true;

         DctmPnuPlot* pPlot = new DctmPnuPlot();

        double tArray[102400];
        double fArray[51200];
        int fBins=51200;                              printf( "\nfBins=%i\n", fBins);

        // Utp = Cycles/Fcycles = Samples/Fsamples = 1/Ffourier
        int Samples = 102400;                         printf( "Samples=%i\n", Samples);
        double Fsamples = 1.024e6;                    printf( "Fsamples=%f\n", Fsamples);
        int Cycles = 100;                             printf( "Cycles=%i\n", Cycles);
        double Fcycles = (double)Cycles/(double)Samples*Fsamples;     printf( "Fcycles=%f\n", Fcycles);
        double Utp=(double)Samples/Fsamples;          printf( "Utp=%f\n", Utp);
        double Ffourier=1.0/Utp;                      printf( "Ffourier=%f\n", Ffourier);


        
        for( int i=0; i<Samples; i++ ) tArray[i] = 0.010;                           // DC 0.01

        for( int i=0; i<Samples; i++ ) tArray[i] += 10.0*sin( (double)i/((double)Samples/100.0)*M_PI*2.0 );   // Funamental   100
                                                                               
        for( int i=0; i<Samples; i++ ) tArray[i] += 0.000100*sin((double)i/512.0*M_PI*2.0);  // 2nd -100 dbc 200
        for( int i=0; i<Samples; i++ ) tArray[i] += 0.000050*sin((double)i/256.0*M_PI*2.0);  // 3rd -106 dbc 300
        for( int i=0; i<Samples; i++ ) tArray[i] += 0.000020*sin((double)i/128.0*M_PI*2.0);  // 4rd -114dbc  400
        for( int i=0; i<Samples; i++ ) tArray[i] += 0.000010*sin((double)i/64.0*M_PI*2.0);   // 5rd -120 dbc 500
        for( int i=0; i<Samples; i++ ) tArray[i] += 0.000010*sin((double)i/32.0*M_PI*2.0);   // 6rd -120 dbc 600
                                                                              
        for( int i=0; i<Samples; i++ ) tArray[i] += 0.000200*sin((double)i/5.0*M_PI*2.0);    // spur -94 dbc

        for( int i=0; i<Samples; i++ ) tArray[i] += 0.000005*sin((double)i/700.0*M_PI*2.0);  // noise -126 dbc
        for( int i=0; i<Samples; i++ ) tArray[i] += 0.000005*sin((double)i/300.0*M_PI*2.0);  // noise -126 dbc
        for( int i=0; i<Samples; i++ ) tArray[i] += 0.000005*sin((double)i/200.0*M_PI*2.0);  // noise -126 dbc
        for( int i=0; i<Samples; i++ ) tArray[i] += 0.000005*sin((double)i/100.0*M_PI*2.0);  // noise -126 dbc                                                                       
        for( int i=0; i<Samples; i++ ) tArray[i] += 0.000005*sin((double)i/50.0*M_PI*2.0);   // noise -126 dbc                                                                       


        pPlot->SaveData( "/tmp/tArray.dat", tArray, Samples ); 
        pPlot->PlotData( true, "/tmp/tArray.dat", "Time Domain", "Samples",1.0, (double)Samples, /*logscale*/false, "Volts", -20.0, +20.0, true, "time" );

        Magfft( Samples, false, tArray, fArray );

        pPlot->SaveData( "/tmp/fArray.dat", fArray, fBins ); 
        pPlot->PlotData( true, "/tmp/fArray.dat", "Freq Domain", "Bins",1.0, 10000.0/*(double)fBins*/, /*logscale*/false, "Volts", 1.0e-9, 100.0, true, "freq" );

        double fundFreq = Fsamples/1024.0;    printf( "fundFreq=%f\n", fundFreq); 
        int funBin= (int)(fundFreq/Ffourier);  printf( "funBin=%i\n", funBin);                                                                          
        int bin10hz = (int)(10.0/Ffourier);   printf( "bin10hz=%i\n", bin10hz);
        int bin20khz = (int)(20.0e3/Ffourier);printf( "bin20khz=%i\n\n", bin20khz);

        double val = SqrtSumSqs( fArray, fBins, funBin, bin10hz, bin20khz, /*DC*/false, /*Fund*/true, /*Harms*/false, /*noise*/false, /*AWeight*/true, Ffourier );
        printf( "Fundamental= %f\n",  val );

        val = SqrtSumSqs( fArray, fBins, funBin, bin10hz, bin20khz, /*DC*/true, /*Fund*/false, /*Harms*/false, /*noise*/false, /*AWeight*/true, Ffourier );
        printf( "DC= %f\n",  val );


        if ( pPlot != NULL)
        {
            delete pPlot;
        }

        return( rtnBool );
    }





    void SpectralSrcMsr::GetSpursMagAndFreqArrays( double* freqDomainArray, int freqDomainLen, int fundBin,double binSize, int startSpurBin,int stopSpurbin,int numberOfSpurs,double* spurMagArray,double* spurFreqArray )
    {
        const int maxNumSpurs=100;
        int maxBinArray[maxNumSpurs];
        for ( int i=0; i<maxNumSpurs; i++) maxBinArray[i]=-1;
        if (numberOfSpurs > maxNumSpurs)  numberOfSpurs = maxNumSpurs;
    
        //Default funbin if 0 
        if (fundBin ==0)
            fundBin = freqDomainLen;
    
    
        bool isPreviousSpur = false;
        for ( int spurNum=1; spurNum<=numberOfSpurs; spurNum++)
        {
            // reset values for this spur hunt
            double maxAmpl=0.0;
            int maxBin=0;
    
            //find the largest spur in all the bins
            for ( int bin=startSpurBin; bin<=stopSpurbin; bin++ )
            {
                // skip fundamental and harmonics
                if ( (bin%fundBin)==0  ) continue;
    
                // skip previously found max spur bins
                isPreviousSpur = false;
                for ( int s=1; s<spurNum; s++)
                {
                    if ( bin==maxBinArray[s-1] )
                    {
                        isPreviousSpur=true;
                        break;
                    }
                }
                if ( isPreviousSpur==true ) continue;
    
                // remember the largest spur and bin
                if ( freqDomainArray[bin]>maxAmpl )
                {
                    maxAmpl = freqDomainArray[bin];
                    maxBin = bin;
                }
            } // for bin
            // remember the max spurs bins found
            maxBinArray[spurNum-1] = maxBin;
    
            // remember the spur amplitudes and frequencies
            spurMagArray[spurNum-1] =maxAmpl;
            spurFreqArray[spurNum-1] = (double)maxBin * binSize;
    
        } // for spurNum
    }//end of function get spurs












