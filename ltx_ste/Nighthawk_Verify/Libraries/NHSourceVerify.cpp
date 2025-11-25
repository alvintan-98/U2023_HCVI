#include "NHSourceVerify.h"
#include "NHVerifyLibrary.h"
#include "RFSourceVerify.h"
#include "RFCommon.h"

TMResultS NHSourceVerify(PinML srcPins, StringS srcSpecFile, IntS specNum, IntS rfNum, IntS fvlNum, BoolS EnablePlots)
{
    // OpVars
    StringS opvarStr = "APP_TRACE";
    APPTrace = NHGetBoolOpVar( opvarStr);

    opvarStr = "RF_TRACE";
    RFTrace = NHGetBoolOpVar( opvarStr);

    opvarStr = "EXPANDED_DATALOG";
    ExpandedDatalog = NHGetBoolOpVar( opvarStr);

    opvarStr = "DEBUG_MEAS_DELAY";
    DebugMeasDelay = NHGetBoolOpVar( opvarStr);
    if(DebugMeasDelay<0.0)
    {
        DebugMeasDelay=0.0;
    }
    if(DebugMeasDelay>1.0e-9)
    {
        std::cout << "DebugMeasDelay = " << DebugMeasDelay << " seconds" << std::endl;
    }

    APP_TRACE( "srcPins", srcPins )
    APP_TRACE( "srcSpecFile", srcSpecFile )
    
    // Add the AppPath the SpecFile name
    srcSpecFile = SYS.GetProgramPath() + srcSpecFile;
    APP_TRACE( "srcSpecFile with path", srcSpecFile )
  
    TMResultS tmRtn = TM_PASS;
    BoolS boolStat = true; 
    
    // Setup ( Get the NH Measure Pins associated with the Source Pins)
    PinML msrPins;
    boolStat &= NHGetPairedPins( srcPins, msrPins );
    APP_TRACE( "srcPins", srcPins )

    
    // Test     
    //RF_TRACE_BEGIN   // TODO: RFDIAG.SetDebug not working for NH Driver?
    //if( RFTrace ) 
    RFDIAG.SetDebug( (UTL::RF_DEBUG)(RF_DEBUG_INFO | RF_DEBUG_TRACE) );

    if( boolStat ) 
    {
        boolStat &= RFSourceAccuracy( srcPins, msrPins, srcSpecFile, specNum, rfNum, fvlNum, EnablePlots );
    }
    else
    {
        DLOG.Text( "Setup Fail: RFSourceAccuracy Not Run!" );
    }

    // Cleanup
    //RF_TRACE_END   // TODO: RFDIAG.SetDebug not working for NH Driver?
    //if( RFTrace ) 
    RF.Initialize(); 

    // Initialize DIG
    PinML allDigPins = "ALL_DIGNH";
    DSP.Initialize(allDigPins);
    RFDIAG.SetDebug( RF_DEBUG_OFF );

    // Return
    if( boolStat )
        tmRtn = TM_PASS;
    else
        tmRtn = TM_FAIL;       
    return( tmRtn );
} 
 
 
// Get the Paired Pins that can be connected to the Pins through the Loadboard
BoolS NHGetPairedPins( PinML &pins, PinML &pairedPins )
{
    BoolS boolRtn = true;
    
    // Determine Paired Pins to use ( based on NH Loadboard RF loopback connections: RF1<-->RF2 and RF3<-->RF4 )
    int numPins = pins.GetNumPins();
    pairedPins = UTL_VOID;
    for( IntS p=0; p<numPins; ++p )
    {
        StringS pinName = pins[p].GetName();
        IntS nameLen = pinName.Length();
        StringS pinStr = pinName.Substring(nameLen-1,1);
        StringS slotStr = pinName.Substring(0,nameLen-1);
        IntS pinNum = CONV.StringToInt( pinStr );
        IntS pairedPinNums[4] = {2,1,4,3};
        IntS pairedPinNum = pairedPinNums[pinNum-1];
        StringS pairedPinNumStr = pairedPinNum.GetText();
        StringS pairedPinStr = slotStr + pairedPinNumStr; 
        pairedPins += pairedPinStr;      
    }

    return( boolRtn );
}
// Example:
//      pins = "Slot216_RF_1+Slot216_RF_2+Slot216_RF_3+Slot216_RF_4";
//      pairedPins = "Slot216_RF_2+Slot216_RF_1+Slot216_RF_4+Slot216_RF_3";

 
