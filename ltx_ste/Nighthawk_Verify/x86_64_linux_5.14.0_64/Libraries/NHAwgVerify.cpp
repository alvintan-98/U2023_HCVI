#include "NHAwgVerify.h"
#include "NHVerifyLibrary.h"
#include "BBAwgVerify.h"
#include "BBCommon.h"
#include "RFCommon.h"
#include "relayBoard.h"


extern USB_RELAY_BOARD *pRelayBoard;


TMResultM NHAwgVerify( PinML awgPins, StringS acSpecFileName, StringS dcSpecFileName, IntS fileNum, IntS specNum, IntS fNum, IntS vNum, IntS oNum, BoolS EnablePlots) 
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

    APP_TRACE( "awgPins", awgPins )
    APP_TRACE( "acSpecFileName", acSpecFileName )
    
    // Add the AppPath the SpecFile name
    acSpecFileName = SYS.GetProgramPath() + acSpecFileName;
    APP_TRACE( "acSpecFileName with path", acSpecFileName )
  
    // Add the AppPath the SpecFile name
    dcSpecFileName = SYS.GetProgramPath() + dcSpecFileName;
    APP_TRACE( "dcSpecFileName with path", dcSpecFileName )

    TMResultS tmRtn = TM_PASS;
    BoolS boolStat = true;

    // Setup ( Get the NH AWG Pin to connect to the Dig - must be used serially because of hardware constraints)
    PinML digPins;
    boolStat &= NHAwgGetDigPins( awgPins, digPins );
    APP_TRACE( "digPins", digPins )

    // Turn On DUT Power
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

    // Terminate RF Pins for good measure
    PinML allNHRFPins = "ALL_RFNH";
    RF.Terminate( allNHRFPins);

    // Inialize the SGS100A
    boolStat &= RFInitializeRFGen(); // Partial initialize sets frequency and level to minimum

    //RF_TRACE_BEGIN   // TODO: RFDIAG.SetDebug not working for NH Driver?
    if( RFTrace ) 
    RFDIAG.SetDebug( (UTL::RF_DEBUG)(RF_DEBUG_INFO | RF_DEBUG_TRACE) );

    ////////////////////////////////////////
    // Test: -1=NoSpec, 0=AllSpecs, N=SpecN
    ////////////////////////////////////////
    pRelayBoard = new(USB_RELAY_BOARD);
    pRelayBoard->ConnectionMake(NO_CONNECT);

    if( fileNum == 0 || fileNum == 1 )
    {
        boolStat &= NHAwgAcAccuracy(awgPins, digPins, acSpecFileName, specNum, fNum, vNum, oNum, EnablePlots);
    }
    if( fileNum == 0 || fileNum == 2 )
    {
        boolStat &= NHAwgDcAccuracy(awgPins, digPins, dcSpecFileName, specNum, fNum, vNum, oNum, EnablePlots);
    }

    // Cleanup
    boolStat &= RFInitializeRFGen(); // Partial initialize sets frequency and level to minimum
    pRelayBoard->RelayReset();
    delete pRelayBoard; // destructor will take care of resetting board which will disconnect all ports.

    //RF_TRACE_END   // TODO: RFDIAG.SetDebug not working for NH Driver?
    //if( RFTrace ) 
    RFDIAG.SetDebug( RF_DEBUG_OFF );
    
    // Return
    if( boolStat )
        tmRtn = TM_PASS;
    else
        tmRtn = TM_FAIL; 
          
    return( tmRtn );

} // NHAwgVerify


bool NHAwgAcAccuracy( PinML& awgPins, PinML& digPins, StringS& acSpecFileName, IntS specNum, IntS fNum, IntS vNum, IntS oNum, BoolS EnablePlots)
{
    bool rtnBool = true;
    rtnBool &= BBAwgAcAccuracy( awgPins, digPins, acSpecFileName, specNum, fNum, vNum, oNum, EnablePlots);

    return( rtnBool);
}

bool NHAwgDcAccuracy( PinML& awgPins, PinML& digPins, StringS& dcSpecFileName, IntS specNum, IntS fNum, IntS vNum, IntS oNum, BoolS EnablePlots)
{
    bool rtnBool = true;
    rtnBool &= BBAwgDcAccuracy( awgPins, digPins, dcSpecFileName, specNum, fNum, vNum, oNum, EnablePlots);

    return( rtnBool);
}


// Get the Source Pins can be connected to the Measure Pins through the Loadboard
BoolS NHAwgGetDigPins(  PinML &awgPins, PinML &digPins  )
{
    BoolS boolRtn = true;
    
    // Determine AWG Pin to use (ie...AWG1, this will need to be done serially for each to use AWG1)
    int numPins = awgPins.GetNumPins();
    IntS digPinNums[4] = {1,2,1,2};
    for( IntS p=0; p<numPins; ++p )
    {
        StringS pinName = awgPins[p].GetName();
        IntS nameLen = pinName.Length();
        StringS pinStr = pinName.Substring(nameLen-1,1);
        StringS slotStr = pinName.Substring(0,nameLen-1);
        IntS pos = slotStr.Find("AWG");
        slotStr.Replace(pos, 3, "DIG");
        IntS pinNum = CONV.StringToInt( pinStr );
        IntS digPinNum = digPinNums[pinNum-1];
        StringS digPinNumStr = digPinNum.GetText();
        StringS digPinStr = slotStr + digPinNumStr; 
        digPins += digPinStr;      
    }

    return( boolRtn );
}
// Example:
//      awgPins = "Slot216_AWG_1+Slot216_AWG_2";
//      digPins = "Slot216_DIG_1+Slot216_DIG_2";


