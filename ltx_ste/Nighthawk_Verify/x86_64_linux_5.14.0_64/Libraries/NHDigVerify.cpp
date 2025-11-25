#include "NHDigVerify.h"
#include "NHVerifyLibrary.h"
#include "BBDigVerify.h"
#include "BBCommon.h"
#include "RFCommon.h"
#include "relayBoard.h"

extern USB_RELAY_BOARD *pRelayBoard;

TMResultM NHDigVerify( PinML digPins, StringS acAccSpecFile,  StringS dcAccSpecFile,  StringS spectrumSpecFile, IntS fileNum, IntS specNum, IntS fNum, IntS vNum, IntS oNum, BoolS EnablePlots) 
{
    // OpVars
    StringS opvarStr = "APP_TRACE";
    APPTrace = NHGetBoolOpVar( opvarStr);

    opvarStr = "RF_TRACE";
    RFTrace = NHGetBoolOpVar( opvarStr);

    opvarStr = "EXPANDED_DATALOG";
    ExpandedDatalog = NHGetBoolOpVar( opvarStr);

    APP_TRACE( "digPins", digPins )
    APP_TRACE( "acAccSpecFile", acAccSpecFile )
    APP_TRACE( "dcAccSpecFile", dcAccSpecFile )
    APP_TRACE( "spectrumSpecFile", spectrumSpecFile )

    // Add the AppPath the SpecFile names
    acAccSpecFile = SYS.GetProgramPath() + acAccSpecFile;
    APP_TRACE( "acAccSpecFile with path", acAccSpecFile )
    dcAccSpecFile = SYS.GetProgramPath() + dcAccSpecFile;
    APP_TRACE( "dcAccSpecFile with path", dcAccSpecFile )
    spectrumSpecFile = SYS.GetProgramPath() + spectrumSpecFile;
    APP_TRACE( "spectrumSpecFile with path", spectrumSpecFile )
    APP_TRACE( "specNum", specNum )
  
    TMResultS tmRtn = TM_PASS;
    BoolS boolStat = true;

    // Setup ( Get the NH AWG Pin to connect to the Dig - must be used serially because of hardware constraints)
    PinML awgPins;
    boolStat &= NHDigGetAwgPins( digPins, awgPins );
    APP_TRACE( "awgPins", awgPins )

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
    //RF.Terminate( allNHRFPins);

    // Inialize the SGS100A
    boolStat &= RFInitializeRFGen(); // Partial initialize sets frequency and level to minimum

    // NH Brick Info
    StringS     PartNumber;
    StringS     SerialNumber;
    StringS     Revision;
    RFDIAG.GetNighthawkBoardInfo( RF_BRICK_1, PartNumber, SerialNumber, Revision);
    DLOG.Text( StringS("Part Number   =") + PartNumber );
    DLOG.Text( StringS("Serial Number =") + SerialNumber );
    DLOG.Text( StringS("Revision      =") + Revision );
    if( APPTrace) RFDIAG.DumpNighthawkMeasSetup(RF_BRICK_1);

    //RF_TRACE_BEGIN   // TODO: RFDIAG.SetDebug not working for NH Driver?
    if( RFTrace ) 
    RFDIAG.SetDebug( (UTL::RF_DEBUG)(RF_DEBUG_INFO | RF_DEBUG_TRACE) );

    // Initialize the Loadboard Relay
    pRelayBoard = new(USB_RELAY_BOARD);
    pRelayBoard->ConnectionMake(NO_CONNECT);

    ////////////////////////////////////////
    // Test: -1=NoSpec, 0=AllSpecs, N=SpecN
    ////////////////////////////////////////
    if( fileNum==0 ||fileNum==1 )
    {
        BoolS relToFmin = false;
        boolStat &= NHDigAcAccuracy(  digPins, awgPins, acAccSpecFile, specNum, fNum, vNum, oNum, EnablePlots, relToFmin );
    }
    if( fileNum==0 ||fileNum==2 )
    {
        boolStat &= NHDigDcAccuracy( digPins, awgPins, dcAccSpecFile, specNum, fNum, vNum, oNum, EnablePlots);
    }
    if( fileNum==0 ||fileNum==3 )
    {
        boolStat &= NHDigSpectrum( digPins, awgPins, spectrumSpecFile, specNum, fNum, vNum, oNum, EnablePlots);
    }
    
    // Cleanup
    //RF_TRACE_END   // TODO: RFDIAG.SetDebug not working for NH Driver?
    //if( RFTrace ) 
    boolStat &= RFInitializeRFGen(); // Partial initialize sets frequency and level to minimum
    pRelayBoard->RelayReset();
    delete pRelayBoard; // destructor will take care of resetting board which will disconnect all ports.
    
    // Initialize DIG
    DSP.Initialize(digPins);

    // Return
    if( boolStat )
        tmRtn = TM_PASS;
    else
        tmRtn = TM_FAIL;       
    return( tmRtn );
}

bool NHDigAcAccuracy( PinML& digPins, PinML& awgPins, StringS& accSpecFileName, IntS& accSpecNum, IntS& fNum, IntS& vNum, IntS& oNum, BoolS& EnablePlots, BoolS& relToFmin)
{
    bool rtnBool = true;

    rtnBool &= BBDigAcAccuracy( digPins, awgPins, accSpecFileName, accSpecNum, fNum, vNum, oNum, EnablePlots, relToFmin);

    return( rtnBool);
}


bool NHDigDcAccuracy( PinML& digPins, PinML& awgPins, StringS& offSpecFileName, IntS& offSpecNum, IntS& fNum, IntS& vNum, IntS& oNum, BoolS& EnablePlots)
{
    bool rtnBool = true;
    rtnBool &= BBDigDcAccuracy( digPins, awgPins, offSpecFileName, offSpecNum, fNum, vNum, oNum, EnablePlots);

    return( rtnBool);
}


bool NHDigSpectrum( PinML& digPins, PinML& awgPins, StringS& spectrumSpecFileName, IntS& spectrumSpecNum, IntS& fNum, IntS& vNum, IntS& oNum, BoolS& EnablePlots)
{
    bool rtnBool = true;

    rtnBool &= BBDigSpectrum( digPins, awgPins, spectrumSpecFileName, spectrumSpecNum, fNum, vNum, oNum, EnablePlots);

    return( rtnBool);
}

// Get the Source Pins can be connected to the Measure Pins through the Loadboard
BoolS NHDigGetAwgPins(  PinML &digPins, PinML &awgPins  )
{
    BoolS boolRtn = true;
    
    // Determine AWG Pin to use (ie...AWG1, this will need to be done serially for each to use AWG1)
    int numPins = digPins.GetNumPins();
    awgPins = UTL_VOID;
    for( IntS p=0; p<numPins; ++p )
    {
        StringS pinName = digPins[p].GetName();
        IntS nameLen = pinName.Length();
        StringS pinStr = pinName.Substring(nameLen-1,1);
        StringS slotStr = pinName.Substring(0,7);
        IntS pinNum = CONV.StringToInt( pinStr );
        IntS awgPinNums[4] = {1,1,1,1};
        IntS awgPinNum = awgPinNums[p];
        StringS awgPinNumStr = awgPinNum.GetText();
        StringS awgPinStr = slotStr + "_AWG_" + awgPinNumStr; 
        awgPins += awgPinStr;      
    }

    return( boolRtn );
}
// Example:
//      digPins = "Slot216_DIG_1+Slot216_DIG_2+Slot216_DIG_3+Slot216_DIG_4";
//      awgPins = "Slot216_AWG_1+Slot216_AWG_1+Slot216_AWG_1+Slot216_AWG_1";


