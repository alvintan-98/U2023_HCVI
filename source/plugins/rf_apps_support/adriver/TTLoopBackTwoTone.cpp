#include <Unison.h>

#include <iostream>
#include <iomanip>
#include <string>
#include <map>
#include <cmath>
#include <stdio.h>

#include "testerbus/hwaccess/HWContext.h"
#include "testerbus/manager/TesterBusIf.h"
#include "cosmlib/exception/Exceptions.h"
#include "dev/DcvApiDiagSupport.h"
#include "include/rfAppsSupport.h"
#include "genericDlog.h"
#include "Source/IDrivers/Multipliers.h"   // should be last
#include "TTIQModulatorCalV3.h"
#define FW               10   // field width for cout
#define HW               30   // header field width for cout
// ThisOneHere

using namespace std;
using namespace LTXC;
 
//IQModulatorCalxy IQCX;

// create enum to control spectrum plot 
enum            acSpectrumPlotEnum { NO_PLOT, STAGGERED, OVERLAY};
typedef EnumS  <acSpectrumPlotEnum> acSpectrumPlot; 
static bool AutoCalLoadboardOpened = false;
void PowerUpUserSupply();
void PowerDownUserSupply();
void DisconnectAutocal();
TMResultM CheckRFWorking( const PinM & SRC, const PinM & MSR, FloatS RF_Freq, FloatS RF_Level, const BoolS & useSplitMode );
///////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////

TMResultS TwoToneCal::Loopback_TwoTone_Sweep  ( PinM SRC, PinM MSR, FloatS rfFreq , FloatS toneSpacing , BoolS DlogOn , BoolS alternateSite )
{
    TMResultS   TestResult          = TM_FAIL;
    BoolM       Test_Failed         = false;
    StringS     bin                 = "Pass";
    BoolS       UserQuit            = false;  
    StringS     OperatorString      = "";
    StringS     TestName            = "";
    UnsignedS   TNum                = 0;
    FloatS      c1result            = -200;
    StringS     rfSetup             = "TT_Cal_rfSetup";
    static BoolS firstRun           = true;
    DSP.DeleteAllWaveforms ( );
    BoolS useSplitMode = false;
    IQCX.SetSitesType ( ACTIVE_SITES_TYPE );
        
    if ( firstRun )
        {
    // rfSetup
        if (useSplitMode)   {RF.DefineSetup  (rfSetup, SRC, RF_SOURCE_MOD, RF_GEN_SPLIT   );}
        else                {RF.DefineSetup  (rfSetup, SRC, RF_SOURCE_MOD, RF_GEN_PER_PORT);}
        RF.DefineSetup  (rfSetup, MSR   , RF_MEASURE  );
        RF.ResolveSetup (rfSetup);
    //        RF.SelectSetup  (rfSetup);
        RF.SetTimeout   (0.5);
    
    //Turn on RF32 LoadBoard Power
        StringS testHeadType = SYS.GetTestHeadType ( );
        if ( testHeadType == "DMDx" ) 
            {
            PinM DutPowerPin;
            DutPowerPin = "SDUP48V1";
            if (DutPowerPin.Valid())
                {
                SYS.EnableDUTPower(DutPowerPin);
                }
            DutPowerPin = "SDUP15V1";
            if (DutPowerPin.Valid())
                {
                SYS.EnableDUTPower(DutPowerPin);
                }
            DutPowerPin = "SDUP5V1";
            if (DutPowerPin.Valid())
                {
                SYS.EnableDUTPower(DutPowerPin);
                cout << "waiting 10 seconds for LoadBoard to power up ...." << endl;
                TIME.Wait(10.0);
                }
            }
    // open autocal LB
        if (!AutoCalLoadboardOpened)
            {
            RFAutoCalTypeS lbType = RF.GetAutoCalLoadBoardType();
            if (lbType == RF_AUTOCAL_NONE)
                {
                printf("-------------------------------------------------------\n");
                printf("-----                                             -----\n");
                printf("----- REQUIRES AUTOCAL LOAD BOARD TO RUN          -----\n");
                printf("-----                                             -----\n");
                printf("-------------------------------------------------------\n");
                } 
            else
                {
                // open loadboard
                RFAutoCalStatusS LBStatus = RF.OpenAutoCalLoadBoard(false);
    
                AutoCalLoadboardOpened = true;
                cout << endl;
                }
            }
        firstRun = true;//false;
        }
        
    Sites savedSites = ActiveSites;
    SiteIter si;
    IntS numSites = ActiveSites.GetNumSites( );
    if ( numSites == 1 )
        {
        }
    else
        {
        BoolS switchBool = alternateSite;
        for ( si = ActiveSites.Begin ( )  ; !si.End ( ) ; ++si )
            {
            if ( !switchBool ) break;
            switchBool = !switchBool;
            }
        RunTime.SetActiveSites ( *si );
        }
    if (AutoCalLoadboardOpened)
        {
        RF.ConnectAutoCalLoadBoard ( PinML ( SRC ) , PinML ( MSR  ) , RF_AUTOCAL_THRU );
        TIME.Wait(100e-3);
        }
    
    IQCX.CorrectWaveError_TwoTone ( SRC , MSR , toneSpacing , rfFreq , useSplitMode , si );
    RunTime.SetActiveSites( savedSites );

    return TestResult;
}

//==========================================================================================
 TMResultS  TwoToneCal::Loopback_TwoTone_RF32  ( IntS BrickCount, IntS StartPortNum, IntS StopPortNum , FloatS rfFreq , FloatS toneSpacing , BoolS DlogOn , BoolS alternateSite )
{
//-------------------------------------------------------------------------------------------------------------------------
    TMResultS   TestResult          = TM_FAIL;
    BoolM       Test_Failed         = false;
    StringS     bin                 = "Pass";
    BoolS       UserQuit            = false;  
    StringS     OperatorString      = "";
    StringS     TestName            = "";
    UnsignedS   TNum                = 0;
    FloatS      c1result            = -200;
//--------------------------------------------------------------------------------------------------------------------------
//    FloatS2D ttCalPairs;
//    IQCX.GetTTCalSet ( ttCalPairs );

    BoolS useSplitMode = false;
    BoolS LockMsr = false;
    FloatS rfMsrRngLock = 0;
    BoolS enableBreak =false;
    PinM SRC; 
    PinM MSR; 
    IntS srcPortNum = 1;
    IntS msrPortNum = 3;
    IntS numPorts = 16;
    IntS StepPortNum = 1;

    // RF32_1, RF32_2, etc. are pin names from the AB_MX_odd_RF32
    // adapterboard (in the apps program).  In the diag auto-gen adapterboard,
    // the corresponding names are SLOT228_RF_1, SLOT229_RF_2, etc (slot = 228
    // or 229 for Xseries, slot = 20 or 21 for DMDx).  bjwhite
    //
    // From Dave Goddard, for a single-brick Raven in DMDx:
    // Slot21_RF_2+Slot21_RF_4+Slot21_RF_6+Slot21_RF_8+Slot21_RF_10+Slot21_RF_12+Slot21_RF_14+Slot21_RF_16
    // Conclusion:  in the Diag auto-gen adapterboard, Raven pin names are the
    // same as RF32 pin names, although one-brick systems appear to have
    // even-numbered ports (pins), and each Raven brick has only 8 ports.

#if 0
    // Pin names from the user program adapterboard, for reference.
    StringS portNames[32];
    StringS partner2brickPortNames[32]            = {"RF32_2","RF32_1","RF32_4","RF32_3","RF32_6","RF32_5","RF32_8","RF32_7","RF32_10","RF32_9","RF32_12","RF32_11","RF32_14","RF32_13","RF32_16","RF32_15","RF32_18","RF32_17","RF32_20","RF32_19","RF32_22","RF32_21","RF32_24","RF32_23","RF32_26","RF32_25","RF32_28","RF32_27","RF32_30","RF32_29","RF32_32","RF32_31"};
    StringS oneBrickPortNames[16]                 = {"RF32_1","RF32_3","RF32_5","RF32_7","RF32_9","RF32_11","RF32_13","RF32_15","RF32_17","RF32_19","RF32_21","RF32_23","RF32_25","RF32_27","RF32_29","RF32_31"};
    StringS partnerOneBrickPortNames[16]          = {"RF32_3","RF32_1","RF32_7","RF32_5","RF32_11","RF32_9","RF32_15","RF32_13","RF32_19","RF32_17","RF32_23","RF32_21","RF32_27","RF32_25","RF32_31","RF32_29"};
    StringS RavenPortNames[32];
    StringS partnerRavenPortNames[32];
    StringS oneBrickEvenRavenPortNames[16]        = {"RAVEN_2","RAVEN_4","RAVEN_6","RAVEN_8"};
    StringS partnerOneBrickEvenRavenPortNames[16] = {"RAVEN_4","RAVEN_2","RAVEN_8","RAVEN_6"};
#else
    StringS portNames[32];
    StringS partner2brickPortNames[32];
    StringS oneBrickPortNames[16];
    StringS partnerOneBrickPortNames[16];
    StringS RavenPortNames[16];
    StringS partnerRavenPortNames[16];
    StringS oneBrickEvenRavenPortNames[8];
    StringS partnerOneBrickEvenRavenPortNames[8];
#endif

    int oddSlot=0, evenSlot=0;
    std::string const &testerType(LTXC::Core::TesterBusIf().getSystemConfiguratorName());
    if (testerType == "PHX") {
        // Odd-numbered RF ports are in the first slot, (e.g. Slot20_RF_1),
        // and even-numbered ports are in the second slot (e.g. Slot20_RF_2).
        oddSlot  = 20;
        evenSlot = 21;
    }
    else if (testerType == "Xseries") {
        oddSlot  = 228;
        evenSlot = 229;
    }
    else {
        COSMOS_THROW(Cosmos::RuntimeError, __func__, "unexpected tester type.");
    }
    // Compose the port name strings, for example Slot20_RF_1, Slot20_RF_2, etc.
    // Partner names are of the form Slot20_RF_2, Slot20_RF_1, etc.
    for (int i=1; i<=32; ++i) {
        ostringstream name;
        ostringstream partner;
        int slot = (i%2 == 0) ? evenSlot : oddSlot;
        name         << "Slot" << slot << "_RF_"    << i ;
        partner      << "Slot" << slot << "_RF_"    << ((i%2 == 0) ? (i-1) : (i+1));
        portNames[i-1]              = name.str().c_str();
        partner2brickPortNames[i-1] = partner.str().c_str();
    }
    for (int i=1; i<=32; i += 2) {
        ostringstream name;
        ostringstream partner;
        int slot = (i%2 == 0) ? evenSlot : oddSlot;
        name         << "Slot" << slot << "_RF_"    << i ;
        partner      << "Slot" << slot << "_RF_"    << (((i-1)%4 == 0) ? (i+2) : (i-2));
        oneBrickPortNames[(i/2)]      = name.str().c_str();
        partnerOneBrickPortNames[i/2] = partner.str().c_str();
    }
    for (int i=1; i<=16; ++i) {
        ostringstream name;
        ostringstream partner;
        int slot        = (i%2 == 0) ? evenSlot : oddSlot;
        int partnerSlot = (i%2 == 0) ?  oddSlot : evenSlot;
        name         << "Slot" << slot        << "_RF_"    << i ;
        partner      << "Slot" << partnerSlot << "_RF_"    << ((i%2 == 0) ? (i-1) : (i+1));
        RavenPortNames[i-1]        = name.str().c_str();
        partnerRavenPortNames[i-1] = partner.str().c_str();
    }
    for (int i=2; i<=16; i += 2) {
        ostringstream name;
        ostringstream partner;
    // Slot21_RF_2+Slot21_RF_4+Slot21_RF_6+Slot21_RF_8+Slot21_RF_10+Slot21_RF_12+Slot21_RF_14+Slot21_RF_16
        int slot = (i%2 == 0) ? evenSlot : oddSlot;
        name         << "Slot" << slot << "_RF_"    << i ;
        partner      << "Slot" << slot << "_RF_"    << ((i%4 == 0) ? (i-2) : (i+2));
        oneBrickEvenRavenPortNames[((i-1)/2)]      = name.str().c_str();
        partnerOneBrickEvenRavenPortNames[(i-1)/2] = partner.str().c_str();
    }

#if 0   // bjwhite
    // Dump the names for debug
    cout << "portNames[i]\tpartnerNames[i]" << endl;
    for (int i=1; i<=32; ++i) {
        cout << portNames[i-1] << "\t" << partner2brickPortNames[i-1] << endl;
    }
    cout << "oneBrickportNames[i]\tOneBrickPartnerNames[i]" << endl;
    for (int i=1; i<=16; ++i) {
        cout << oneBrickPortNames[i-1] << "\t" << partnerOneBrickPortNames[i-1] << endl;
    }
    cout << "ravenPortNames[i]\travenPartnerNames[i]" << endl;
    for (int i=1; i<=16; ++i) {
        cout << RavenPortNames[i-1] << "\t" << partnerRavenPortNames[i-1] << endl;
    }
    cout << "oneBrickEvenRavenPortNames[i]\tpartnerOneBrickEvenRavenPortNames[i]" << endl;
    for (int i=1; i<=8; ++i) {
        cout << oneBrickEvenRavenPortNames[i-1] << "\t" << partnerOneBrickEvenRavenPortNames[i-1] << endl;
    }
#endif

    if((BrickCount ==1) && (StopPortNum >15))
        {
        StopPortNum = 16;     
        StepPortNum = 1;
        }
#if 0
    cout << "StartPortNum = " << StartPortNum << endl;
    cout << "StopPortNum  = " << StopPortNum << endl;
    cout << "BrickCount   = " << BrickCount << endl;
#endif
    for (int msrPortNum = StartPortNum; msrPortNum <= StopPortNum; msrPortNum = msrPortNum + StepPortNum)
        { 
#if 0
        cout << "msrPortNum  = " << msrPortNum  << endl;
#endif
        PinM pinSrc;
        PinM pinMsr;
        StringS testHeadType = SYS.GetTestHeadType ( );
      // cout << "testHeadType  = " <<testHeadType << endl;    // bjwhite
        if(BrickCount > 1)
            {
            pinSrc = portNames[msrPortNum-1];
            pinMsr = partner2brickPortNames[msrPortNum-1];  // pins for talking to autocalibration board
            }
        if(BrickCount == 1)
            {
            if ( testHeadType == "DMDx" ) 
                {
                pinSrc = oneBrickEvenRavenPortNames[msrPortNum-1];
                pinMsr = partnerOneBrickEvenRavenPortNames[msrPortNum-1];  // pins for talking to autocalibration board
                }
            else
                {
                pinSrc = oneBrickPortNames[msrPortNum];
                pinMsr = partnerOneBrickPortNames[msrPortNum];  // pins for talking to autocalibration board
                }
             }
        SRC = pinSrc;
        MSR = pinMsr;
#if 0
      cout << "pinSrc = " << pinSrc << endl;   // bjwhite
      cout << "pinMsr = " << pinMsr << endl;
#endif
        TestResult = Loopback_TwoTone_Sweep  ( SRC, MSR , rfFreq , toneSpacing , DlogOn , alternateSite );         
         
        }
     

    return TestResult;
}                                

// None of the input args are needed.  Everything is read from the config
// file, per Bill Corley, 2019-03-05.
// Bill is mistaken.  These params are defined in the .una file, and they are
// indeed used. 2019-03-06.
//
TMResultS  TwoToneCal::Loopback_TwoTone_  ( IntS BrickCount , IntS StartPortNum , IntS StopPortNum , FloatS rfFreq , FloatS toneSpacing , BoolS DlogOn )
{
#if 0   // bjwhite
    cout <<  BrickCount << endl;
    cout <<  StartPortNum << endl;
    cout <<  StopPortNum << endl;
    cout <<  rfFreq << endl;
    cout <<  toneSpacing << endl;
#endif

    RF.Initialize();   // previously was in onLoadF()

    //Revert to single site if 2nd RF gen not present.
    BoolS rf32Present   = IQCX.InventoryUnitPresent ( "RF32" );
    BoolS ravenPresent  = IQCX.InventoryUnitPresent ( "RAVEN" );
    BoolS rfGen3Present = IQCX.RfGenPresent ( 3 );
    if ( !rfGen3Present )
        {
        Sites savedSites = ActiveSites;
        SiteIter s1 = savedSites.Begin();
        RunTime.SetActiveSites(*s1);
        }
    IQCX.SetSitesType ( ACTIVE_SITES_TYPE );
    TMResultS TestResult;
//    FloatS2D ttCalPairs;
    FloatS2D ttCalQuints;
//    IQCX.GetTTCalSet ( ttCalPairs );
    IQCX.GetTTPerPortCalSet ( ttCalQuints );
    IntS numCalPoints = ttCalQuints.GetSize ( )/5;
    IntS calStartTime = IQCX.SetCalStartTime ( );

    IntS i;
    for ( i = 0 ; i < numCalPoints ; ++i )
        {
        rfFreq = ttCalQuints [ i ] [ 1 ] * 1000000.0;
        toneSpacing = ttCalQuints [ i ] [ 2 ] * 1000000.0;
        IQCX.SetTTPwrRange ( ttCalQuints [ i ] );      
        StartPortNum =  int ( ttCalQuints [ i ] [ 0 ] ) / 2;
        StopPortNum = StartPortNum;
        if ( rf32Present || ravenPresent )
            TestResult = Loopback_TwoTone_RF32  (  BrickCount , StartPortNum     , StopPortNum     , rfFreq , toneSpacing , DlogOn , false );
            if ( rfGen3Present )
                TestResult = Loopback_TwoTone_RF32  (  BrickCount , StartPortNum ^ 2 , StopPortNum ^ 2 , rfFreq , toneSpacing , DlogOn , true );
        }
        
    if (AutoCalLoadboardOpened)
        {
        RF.CloseAutoCalLoadBoard(false);
        AutoCalLoadboardOpened = false;
        }
    
    return TestResult;
}
    
TMResultM  TwoToneCal::Loopback_TwoTone_RF32X  ( IntS BrickCount, IntS srcPortNum , FloatS rfFreq , FloatS toneSpacing , BoolS DlogOn , BoolS alternateSite )
{
//-------------------------------------------------------------------------------------------------------------------------
    TMResultM   TestResult          = TM_FAIL;
    BoolM       Test_Failed         = false;
    StringS     bin                 = "Pass";
    BoolS       UserQuit            = false;  
    StringS     OperatorString      = "";
    StringS     TestName            = "";
    UnsignedS   TNum                = 0;
    FloatS      c1result            = -200;
//--------------------------------------------------------------------------------------------------------------------------
//    FloatS2D ttCalPairs;
//    IQCX.GetTTCalSet ( ttCalPairs );

    BoolS useSplitMode = false;
    BoolS LockMsr = false;
    FloatS rfMsrRngLock = 0;
    BoolS enableBreak =false;
    PinM SRC; 
    PinM MSR; 
    StringS SRC_str; 
    StringS MSR_str; 
//    IntS srcPortNum = StartPortNum;
//    IntS msrPortNum = 3;
//    IntS numPorts = 16;
//    IntS StepPortNum = 1;

//    const StringS portNames[32]                         = {"RF32_1","RF32_2","RF32_3","RF32_4","RF32_5","RF32_6","RF32_7","RF32_8","RF32_9","RF32_10","RF32_11","RF32_12","RF32_13","RF32_14","RF32_15","RF32_16","RF32_17","RF32_18","RF32_19","RF32_20","RF32_21","RF32_22","RF32_23","RF32_24","RF32_25","RF32_26","RF32_27","RF32_28","RF32_29","RF32_30","RF32_31","RF32_32"};
//    const StringS partner2brickPortNames[32]            = {"RF32_2","RF32_1","RF32_4","RF32_3","RF32_6","RF32_5","RF32_8","RF32_7","RF32_10","RF32_9","RF32_12","RF32_11","RF32_14","RF32_13","RF32_16","RF32_15","RF32_18","RF32_17","RF32_20","RF32_19","RF32_22","RF32_21","RF32_24","RF32_23","RF32_26","RF32_25","RF32_28","RF32_27","RF32_30","RF32_29","RF32_32","RF32_31"};
//    const StringS oneBrickPortNames[32]                 = {"RF32_1","RF32_3","RF32_5","RF32_7","RF32_9","RF32_11","RF32_13","RF32_15","RF32_17","RF32_19","RF32_21","RF32_23","RF32_25","RF32_27","RF32_29","RF32_31"};
//    const StringS partnerOneBrickPortNames[32]          = {"RF32_3","RF32_1","RF32_7","RF32_5","RF32_11","RF32_9","RF32_15","RF32_13","RF32_19","RF32_17","RF32_23","RF32_21","RF32_27","RF32_25","RF32_31","RF32_29"};
//    const StringS oneBrickEvenRavenPortNames[32]        = {"RAVEN_2","RAVEN_4","RAVEN_6","RAVEN_8"};
//    const StringS partnerOneBrickEvenRavenPortNames[32] = {"RAVEN_4","RAVEN_2","RAVEN_8","RAVEN_6"};
     
    const StringS portNames[32]                         = {"1","2","3","4","5","6","7","8","9","10","11","12","13","14","15","16","17","18","19","20","21","22","23","24","25","26","27","28","29","30","31","32"};
    // Partner port will follow autocal capability for a single brick
    const StringS partnerPortNames[32]                  = {"3","4","1","2","7","8","5","6","11","12","9","10","15","16","13","14","19","20","17","18","23","24","21","22","27","28","25","26","31","32","29","30"};

//    PinM pinSrc;
//    PinM pinMsr;
    StringS testHeadType = SYS.GetTestHeadType ( );
    
    IntS slot;
    if( srcPortNum % 2 == 0 )
    {
        slot = 21;
    }
    else
    {
        slot = 20;
    }
    
    BoolS slot_valid;
    StringS1D HWType = SYS.GetHardwareType( slot, slot_valid );
    if( !slot_valid )
    {
        ERR.ReportError( ERR_GENERIC_CRITICAL, "Cannot use RF port "+srcPortNum+" because slot "+slot+" doesn't contains valid HW", UTL_VOID, NO_SITES, UTL_VOID );
    }
    StringS PinPrefix = "Slot"+slot+"_RF_";
    if( !HWType.AnyEqual("RF32") and
        !HWType.AnyEqual("RAVEN") and 
        !HWType.AnyEqual("CARDINAL") )
    {
        ERR.ReportError( ERR_GENERIC_CRITICAL, "Unknown HW type in slot "+slot, HWType, NO_SITES, UTL_VOID );
    }

//        if(BrickCount > 1)
//            {
//            pinSrc = portNames[msrPortNum-1];
//            pinMsr = partner2brickPortNames[msrPortNum-1];  // pins for talking to autocalibration board
//            }
    if(BrickCount == 1)
        {
        if ( testHeadType == "DMDx" ) 
            {
//                pinSrc = oneBrickEvenRavenPortNames[msrPortNum-1];
//                pinMsr = partnerOneBrickEvenRavenPortNames[msrPortNum-1];  // pins for talking to autocalibration board
            SRC_str = PinPrefix+portNames[srcPortNum-1];
            SRC = SRC_str; 
            MSR_str = PinPrefix+partnerPortNames[srcPortNum-1];
            MSR = MSR_str;  // pins for talking to autocalibration board
            }
//            else
//                {
//                pinSrc = oneBrickPortNames[msrPortNum];
//                pinMsr = partnerOneBrickPortNames[msrPortNum];  // pins for talking to autocalibration board
//                }
         }
         
    if( !SRC.Valid() )
    {
        ERR.ReportError( ERR_GENERIC_CRITICAL, "Invalid SRC pin", SRC_str, NO_SITES, UTL_VOID );
    }
    if( !MSR.Valid() )
    {
        ERR.ReportError( ERR_GENERIC_CRITICAL, "Invalid MSR pin", MSR_str, NO_SITES, UTL_VOID );
    }
    
    TestResult = Loopback_TwoTone_Sweep  ( SRC, MSR , rfFreq , toneSpacing , DlogOn , alternateSite );         
     
     

    return TestResult;
}   
TMResultM  TwoToneCal::Loopback_TwoTone_X  ( IntS BrickCount , IntS StartPortNum , IntS StopPortNum , FloatS rfFreq , FloatS toneSpacing , BoolS DlogOn )
{

    //Revert to single site if 2nd RF gen not present.
    BoolS rf32Present   = IQCX.InventoryUnitPresent ( "RF32" );
    BoolS ravenPresent  = IQCX.InventoryUnitPresent ( "RAVEN" );
    BoolS rfGen3Present = IQCX.InventoryUnitPresent ( "rfe_gen3" );
    if ( !rfGen3Present )
        {
        Sites savedSites = ActiveSites;
        SiteIter s1 = savedSites.Begin();
        RunTime.SetActiveSites(*s1);
        }
    IQCX.SetSitesType ( ACTIVE_SITES_TYPE );
    TMResultM TestResult;
//    FloatS2D ttCalPairs;
    FloatS2D ttCalTriplets;
//    IQCX.GetTTCalSet ( ttCalPairs );
    IQCX.GetTTPerPortCalSet ( ttCalTriplets );
    IntS numCalPoints = ttCalTriplets.GetSize ( )/5;
    IntS calStartTime = IQCX.SetCalStartTime ( );

    IntS i;
    for ( i = 0 ; i < numCalPoints ; ++i )
        {
        rfFreq = ttCalTriplets [ i ] [ 1 ] * 1000000.0;
        toneSpacing = ttCalTriplets [ i ] [ 2 ] * 1000000.0;
        StartPortNum =  int ( ttCalTriplets [ i ] [ 0 ] );
//        StopPortNum = StartPortNum;
//        if ( rf32Present || ravenPresent )
//            TestResult = Loopback_TwoTone_RF32  (  BrickCount , StartPortNum     , rfFreq , toneSpacing , DlogOn , false );
//            if ( rfGen3Present )
//                TestResult = Loopback_TwoTone_RF32  (  BrickCount , StartPortNum ^ 2 , rfFreq , toneSpacing , DlogOn , true );
        }
        
    if (AutoCalLoadboardOpened)
        {
        RF.CloseAutoCalLoadBoard(false);
        AutoCalLoadboardOpened = false;
        }
    
    return TestResult;
}                      

void TwoToneCal::PowerUpUserSupply()
{
    StringS testHeadType = SYS.GetTestHeadType ( );
    if ( testHeadType == "DMDx" ) 
        {
        PinM DutPowerPin;
        DutPowerPin = "Slot0_P48V_1"; //"SDUP48V1";
        if (DutPowerPin.Valid())
            {
            SYS.EnableDUTPower(DutPowerPin);
            }
        DutPowerPin = "Slot0_P15V_1"; //"SDUP15V1";
        if (DutPowerPin.Valid())
            {
            SYS.EnableDUTPower(DutPowerPin);
            }
        DutPowerPin = "Slot0_P5V_1"; //"SDUP5V1";
        if (DutPowerPin.Valid())
            {
            SYS.EnableDUTPower(DutPowerPin);
            cout << "waiting 10 seconds for LoadBoard to power up ...." << endl;
            TIME.Wait(10.0);
            }
        }
}

void TwoToneCal::PowerDownUserSupply()
{
    StringS testHeadType = SYS.GetTestHeadType ( );
    if ( testHeadType == "DMDx" ) 
        {
        PinM DutPowerPin;
        DutPowerPin = "Slot0_P48V_1"; //"SDUP48V1";
        if (DutPowerPin.Valid())
            {
            SYS.DisableDUTPower(DutPowerPin);
            }
        DutPowerPin = "Slot0_P15V_1"; //"SDUP15V1";
        if (DutPowerPin.Valid())
            {
            SYS.DisableDUTPower(DutPowerPin);
            }
        DutPowerPin = "Slot0_P5V_1"; //"SDUP5V1";
        if (DutPowerPin.Valid())
            {
            SYS.DisableDUTPower(DutPowerPin);
            }
        }
}

TMResultM TwoToneCal::CheckRFWorking( const PinM & SRC, const PinM & MSR, FloatS RF_Freq, FloatS RF_Level, const BoolS & useSplitMode )
{
    const StringS rfSetup = StringS(__func__)+"_RF_Setup_"+SRC+"_"+MSR;
        
    // rfSetup
    if (useSplitMode)   {RF.DefineSetup  (rfSetup, SRC, RF_SOURCE_CW, RF_GEN_SPLIT   );}
    else                {RF.DefineSetup  (rfSetup, SRC, RF_SOURCE_CW, RF_GEN_PER_PORT);}
    RF.DefineSetup  (rfSetup, MSR   , RF_MEASURE  );
    RF.ResolveSetup (rfSetup);
    //        RF.SelectSetup  (rfSetup);
    RF.SetTimeout   (0.5);
    
    RF_Level.SetUnits("dBm");
    RF_Freq.SetUnits("Hz");

    RF.SetSource( SRC, RF_Level, RF_Freq );
    RF.SetMeasure( MSR, RF_SCALAR, RF_Level, RF_Freq, 1000 /*1kHz*/ );
    
    RF.Prepare();
    
    RF.StartMeasure( MSR );
    BoolM time_out = RF.Wait( MSR );
    if( time_out.AnyEqual( true ) )
    {
        ERR.ReportError( ERR_GENERIC_CRITICAL, "Timeout occured during simple scalar measurement", time_out, NO_SITES, UTL_VOID );
    }
    FloatM Power;
    RF.ReadPower( MSR, Power, Power );
    // TODO  Use DCV datalog.  Possibly Dlog in linear units.
    TMResultM result = DLOG.Value( MSR, Power, RF_Level-10 dBm, RF_Level, "dBm", StringS("Loopback Check@")+
                                                                                 "RFIN"   +"="+SRC
                                                                           +"::"+"RFOUT"  +"="+MSR
                                                                           +"::"+"Freq"   +"="+RF_Freq
                                                                           +"::"+"Level"  +"="+RF_Level
                                                                           );
    
    RF.Terminate( SRC+MSR );
    return result;
}

void TwoToneCal::DisconnectAutocal()
{
    if (AutoCalLoadboardOpened)
        {
        RF.CloseAutoCalLoadBoard(false);
        AutoCalLoadboardOpened = false;
        }

}


