#include "NHMeasureVerify.h"
#include "RFMeasureVerify.h"
#include "RFCommon.h"
#include "NHVerifyLibrary.h"


TMResultS NHMeasureVerify( PinML msrPins, StringS measSpecFile, IntS specNum, IntS rfNum, IntS fvlNum, IntS ifNum, BoolS EnablePlots )
{
    // OpVars
    StringS opvarStr = "APP_TRACE";
    APPTrace = NHGetBoolOpVar( opvarStr);

    opvarStr = "RF_TRACE";
    RFTrace = NHGetBoolOpVar( opvarStr);

    opvarStr = "EXPANDED_DATALOG";
    ExpandedDatalog = NHGetBoolOpVar( opvarStr);

    opvarStr = "DEBUG_MEAS_DELAY";
    DebugMeasDelay = NHGetFloatOpVar( opvarStr);
    if(DebugMeasDelay<0.0)
    {
        DebugMeasDelay=0.0;
    }
    if(DebugMeasDelay>1.0e-9)
    {
        std::cout << "DebugMeasDelay = " << DebugMeasDelay << " seconds" << std::endl;
    }

    APP_TRACE( "msrPins", msrPins )
    APP_TRACE( "measSpecFile", measSpecFile )
    
    // Add the AppPath the SpecFile name
    measSpecFile = SYS.GetProgramPath() + measSpecFile;
    APP_TRACE( "measSpecFile with path", measSpecFile )
  
    TMResultS tmRtn = TM_PASS;
    BoolS boolStat = true;

    // Setup ( Get the NH Source Pins associated with the Measure Pins)
    PinML srcPins;
    boolStat &= NHGetPins( msrPins, srcPins );
    APP_TRACE( "srcPins", srcPins )

    // Turn On DUT Powerr
    PinM DutPowerPin;
    DutPowerPin = "Slot0_P48V_1"; // required for GAB, it was "SDUP48V1";
    if (DutPowerPin.Valid())  SYS.EnableDUTPower(DutPowerPin);
    DutPowerPin = "Slot0_P15V_1"; // required for GAB, was "SDUP15V1";
    if (DutPowerPin.Valid())  SYS.EnableDUTPower(DutPowerPin);
    DutPowerPin = "Slot0_P5V_1"; // required for GAB, was "SDUP5V1";
    if (DutPowerPin.Valid())
    {
       SYS.EnableDUTPower(DutPowerPin);
       DLOG.Text( "Waiting for RF32 LoadBoard Power up(20 seconds)....." );
       if( !SYS.TesterSimulated() ) TIME.Wait(20.0);
    }
    
    // Terminate RF Pins
    RF.Terminate( msrPins+srcPins);
  
    // Inialize the SGS100A
    boolStat &= RFInitializeRFGen(); // Partial initialize sets frequency and level to minimum
    
    // Dump the NH brick
    if( APPTrace)   
       RFDIAG.DumpNighthawkMeasSetup(RF_BRICK_1);
    

    
    //RF_TRACE_BEGIN   // TODO: RFDIAG.SetDebug not working for NH Driver?
    if( RFTrace ) 
    RFDIAG.SetDebug( (UTL::RF_DEBUG)(RF_DEBUG_INFO | RF_DEBUG_TRACE) );
    
    // Get NH Input Cable Calfactors
    FloatS2D RFInCableCalfactor; //( 2,1000 );
    RFInCableCalfactor = NHReadCalFile("");
    IntS calFactorSize = RFInCableCalfactor.GetSize()/2;
    if( calFactorSize < 1 )
    {
        DLOG.Text( "Cable Calfactor Error: Size <1" );
        boolStat = false;
    }     
    if( APPTrace && calFactorSize>0)
    {
        APP_TRACE( "Cable Calibration Data", 0 )
        for(int n=0; n < calFactorSize;++n)
        { 
            APP_TRACE( "n", n )
            APP_TRACE( "Freq[n]", RFInCableCalfactor[0][n] )
            APP_TRACE( "Factor[n]", RFInCableCalfactor[1][n] )        
        }
    }

    ////////
    // TEST
    ////////
    if( boolStat ) 
    {
        // Test Measure Accuracy
        boolStat &= RFMeasureAccuracy( msrPins, srcPins, measSpecFile, specNum, rfNum, fvlNum, ifNum, EnablePlots, RFInCableCalfactor, CallBack_GetGenToRFPinCalfactor );
    }
    else
    {
        DLOG.Text( "Setup Fail: RFMeasureAccuracy Not Run!" );
    }
    
    // Cleanup
    //RF_TRACE_END   // TODO: RFDIAG.SetDebug not working for NH Driver?
    //if( RFTrace ) 
    boolStat &= RFInitializeRFGen(); // Partial initialize sets frequency and level to minimum

    RFDIAG.SetDebug( RF_DEBUG_OFF );
    
    // Return
    if( boolStat )
        tmRtn = TM_PASS;
    else
        tmRtn = TM_FAIL;       
    return( tmRtn );
}

// Get the Source Pins can be connected to the Measure Pins through the Loadboard
BoolS NHGetPins(  PinML &msrPins, PinML &srcPins  )
{
    BoolS boolRtn = true;
    
    // Determine Source Pins to use ( based on NH Loadboard RF loopback connections: RF1<-->RF2 and RF3<-->RF4 )
    int numPins = msrPins.GetNumPins();
    srcPins = UTL_VOID;
    for( IntS p=0; p<numPins; ++p )
    {
        StringS pinName = msrPins[p].GetName();
        IntS nameLen = pinName.Length();
        StringS pinStr = pinName.Substring(nameLen-1,1);
        StringS slotStr = pinName.Substring(0,nameLen-1);
        IntS pinNum = CONV.StringToInt( pinStr );
        IntS srcPinNums[4] = {2,1,4,3};
        IntS srcPinNum = srcPinNums[pinNum-1];
        StringS srcPinNumStr = srcPinNum.GetText();
        StringS srcPinStr = slotStr + srcPinNumStr; 
        srcPins += srcPinStr;      
    }

    return( boolRtn );
}
// Example:
//      msrPins = "Slot216_RF_1+Slot216_RF_2+Slot216_RF_3+Slot216_RF_4";
//      srcPins = "Slot216_RF_2+Slot216_RF_1+Slot216_RF_4+Slot216_RF_3";

FloatS CallBack_GetGenToRFPinCalfactor(PinML &measPin)
{
    //stub for now
    FloatS cfRFGenToPin = 0.0;
    
    return( cfRFGenToPin );
}
    

