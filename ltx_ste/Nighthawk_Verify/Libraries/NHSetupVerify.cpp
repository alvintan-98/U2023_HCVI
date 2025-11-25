#include "NHSetupVerify.h"
#include "NHVerifyLibrary.h"
#include "RFCommon.h"

//UnsignedS numBricks;
//BoolS AutoCalLoadboardOpened = false;
//StringS CpinRev;
//StringS baseboardPartNumber, baseboardSerialNumber, baseboardRevision; 	  	
//StringS nhUnitPartNumber, nhUnitSerialNumber, nhUnitRevision;
//StringS NHSerialNumbersStr;
//RFBrickS nhBrick = RF_BRICK_1;  //global variables for Nighthawk bricks

extern BoolS AutoCalLoadboardOpened;
extern StringS NHSerialNumbersStr;


void PrintSystemInfo(PinML pins)
{

    UnsignedS numBricks;
    StringS CpinRev;
    StringS baseboardPartNumber, baseboardSerialNumber, baseboardRevision; 	  	
    StringS nhUnitPartNumber, nhUnitSerialNumber, nhUnitRevision;
    RFBrickS nhBrick = RF_BRICK_1;  //global variables for Nighthawk bricks

    StringS stringval;

    DLOG.Text( " ");
    DLOG.Text( "********************************************************************\n");
    DLOG.Text( "**************      NightHawk Verify     ***************************\n");
    DLOG.Text( "********************************************************************\n");

    UnsignedS nhBrickNum;
    StringS nhBrickString;
    UnsignedS nhckMonth, nhckDay, nhckYear, nhckHour, nhckMinute, nhckSecond;
    TIME.GetDate(nhckMonth, nhckDay, nhckYear);
    TIME.GetTime(nhckHour, nhckMinute, nhckSecond);
    DLOG.Text("Program Date Time       = " + nhckYear + nhckMonth + nhckDay + " " + nhckHour + ":" + nhckMinute + ":" + nhckSecond);

    StringS programFileName = SYS.GetProgramFileName();
    DLOG.Text("Program File Name       = " + programFileName);

    StringS programPath = SYS.GetProgramPath();
    DLOG.Text("Program Path            = " + programPath);

    StringS testerName = SYS.GetTesterName();
    DLOG.Text("Tester Name             = "+ testerName);

    StringS testerOs   = SYS.GetTesterOS();
    DLOG.Text("Tester Operating System = " + testerOs);

    StringS headType   = SYS.GetTestHeadType();
    DLOG.Text("Tester Type             = " + headType);

    DLOG.Text(" \n");
    BoolS IsNighthawkThere = RFDIAG.IsNighthawkCPIn();
    DLOG.Text("Nighthawk CPIn present " + StringS(IsNighthawkThere ? "TRUE" : "FALSE"));


    /* Check how many Nighthawks */
    IntM slot216= 216;
    IntM slot217= 217;
    BoolS RFNH_BRICK_1_PRESENT = false;
    for(int pdx = 0; pdx < pins.GetNumPins(); ++pdx )
    {
        if (slot216.AnyEqual( pins[pdx].GetSlotNumber()) )
        {
            RFNH_BRICK_1_PRESENT = true;
            break;  
        }
    }
    DLOG.Text("Nighthawk Brick 1 present " + StringS(RFNH_BRICK_1_PRESENT ? "TRUE" : "FALSE"));

    BoolS RFNH_BRICK_2_PRESENT = false;
    for(int pdx = 0; pdx < pins.GetNumPins(); ++pdx )
    {
        if (slot217.AnyEqual( pins[pdx].GetSlotNumber()) )
        {
            RFNH_BRICK_1_PRESENT = true;
            break;  
        }
    }
    DLOG.Text("Nighthawk Brick 2 present " + StringS(RFNH_BRICK_2_PRESENT ? "TRUE" : "FALSE"));

    if((RFNH_BRICK_1_PRESENT) && (RFNH_BRICK_2_PRESENT))
        numBricks = 2;
    else if((RFNH_BRICK_1_PRESENT) || (RFNH_BRICK_2_PRESENT))
        numBricks = 1;
    else
        numBricks = 0;

    DLOG.Text("Nighthawk Bricks present " + CONV.UnsignedToString(numBricks));

    /* start loop here for number of nighthawks found and change nhbrick to match brick tested */
    NHSerialNumbersStr = "";
    for(UnsignedS nhBrickNum = 0; nhBrickNum < numBricks; ++nhBrickNum)
    {
        if(nhBrickNum==0)
        {
             nhBrick = RF_BRICK_1;
         }
         else if(nhBrickNum==1)
         {
             nhBrick = RF_BRICK_2;
         }

        DLOG.Text( "********************************************************************\n");
        DLOG.Text( "Nighthawk Part Numbers, Serial Numbers and Revision Numbers " + nhBrick + "\n");
        DLOG.Text( "********************************************************************\n");
        CpinRev = RFDIAG.GetNighthawkCpinRev(nhBrick);
        DLOG.Text( "Nighthawk CPIn        Revision      " + CpinRev);
        DLOG.Text( " \n");

        RFDIAG.GetNighthawkUnitInfo(nhBrick, nhUnitPartNumber, nhUnitSerialNumber, nhUnitRevision);
        DLOG.Text( "Nighthawk Part Number " + nhUnitPartNumber);
        DLOG.Text( "Nighthawk Serial Number " + nhUnitSerialNumber);
        DLOG.Text( "Nighthawk Revision " + nhUnitRevision);
        DLOG.Text( " \n");

        RFDIAG.GetNighthawkBaseBoardInfo(nhBrick, baseboardPartNumber, baseboardSerialNumber, baseboardRevision);
        DLOG.Text( "Nighthawk Baseboard   Part   Number " + baseboardPartNumber);
        DLOG.Text( "Nighthawk Baseboard   Serial Number " + baseboardSerialNumber);
        DLOG.Text( "Nighthawk Baseboard   Revision      " + baseboardRevision);

        NHSerialNumbersStr += "_" + nhUnitSerialNumber;

    }

}

////////////////////
// Open Autocal
////////////////////
BoolS OpenRFAutoCalLoadboard()
{
    if( SYS.TesterSimulated() )
    {
        return true;
    }
    //Turn on RF32 LoadBoard Power
    PinM DutPowerPin;
    DutPowerPin = "Slot0_P48V_1";
    if( DutPowerPin.Valid() )
    {
        SYS.EnableDUTPower(DutPowerPin);
    }
    DutPowerPin = "Slot0_P15V_1";
    if( DutPowerPin.Valid() )
    {
        SYS.EnableDUTPower(DutPowerPin);
    }
    DutPowerPin = "Slot0_P5V_1";
    if( DutPowerPin.Valid() )
    {
        SYS.EnableDUTPower(DutPowerPin);
        std::cout << "waiting 10 seconds for LoadBoard to power up ...." << std::endl;
        TIME.Wait(10.0);
    }

    // open autocal LB
    if( RF.OpenAutoCalLoadBoard(true) == RF_AUTOCAL_OK)
    {
        AutoCalLoadboardOpened = true;
        DLOG.Text("AutoCalLoadboard Opened\n");
    }
    else
    {
        AutoCalLoadboardOpened = false;;
        DLOG.Text("AutoCalLoadboard FAILED to Open\n");
    }
    std::cout << std::endl;
    return AutoCalLoadboardOpened;
}

TMResultM NHSetupVerify() 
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

    // Setup
    RF.Initialize(); 
    boolStat &= OpenRFAutoCalLoadboard();

    // Terminate RF Pins for good measure
    PinML allNHRFPins = "ALL_RFNH";
    RF.Terminate( allNHRFPins);

    // Initialize DIG
    PinML allDigPins = "ALL_DIGNH";
    DSP.Initialize(allDigPins);

    // Open and Inialize the SGS100A
    boolStat &= OpenRFGen();
    bool isFullInit = true;
    boolStat &= RFInitializeRFGen(isFullInit);

    // NH Brick Info
    PrintSystemInfo(allNHRFPins);
    if( APPTrace) RFDIAG.DumpNighthawkMeasSetup(RF_BRICK_1);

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



