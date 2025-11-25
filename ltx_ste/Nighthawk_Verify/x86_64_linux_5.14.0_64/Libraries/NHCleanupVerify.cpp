#include "NHCleanupVerify.h"
#include "NHVerifyLibrary.h"
#include "RFCommon.h"
#include "relayBoard.h"

extern BoolS AutoCalLoadboardOpened;
extern USB_RELAY_BOARD *pRelayBoard;


TMResultM NHCleanupVerify() 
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

    TMResultS tmRtn = TM_PASS;
    BoolS boolStat = true;

    // Close autocal if opened
    if( AutoCalLoadboardOpened )
    {
        RF.CloseAutoCalLoadBoard();
        AutoCalLoadboardOpened = false;
    }

    // Terminate RF Pins for good measure
    PinML allNHRFPins = "ALL_RFNH";
    RF.Terminate( allNHRFPins);

    // Inialize the SGS100A
    boolStat &= RFInitializeRFGen(); // Partial initialize sets frequency and level to minimum
    boolStat &= CloseRFGen();

    //RF_TRACE_BEGIN   // TODO: RFDIAG.SetDebug not working for NH Driver?
    if( RFTrace ) 
    RFDIAG.SetDebug( (UTL::RF_DEBUG)(RF_DEBUG_INFO | RF_DEBUG_TRACE) );

    // Cleanup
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



