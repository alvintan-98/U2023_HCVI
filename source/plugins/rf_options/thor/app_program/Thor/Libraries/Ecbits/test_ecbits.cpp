#include <Unison.h>
#include <cmath>
#include "ecbit.h"
#include "timing.h"

using namespace std ;
//---------------------------------------------------------

    TMResultM   fflag  = TM_PASS ;
    BoolS       TesterSimulated = false ;

    StringS     FailBin      = "" ;
    StringS     TestName     = "" ;
    StringS     TestName_1   = "" ;
    StringS     TesterOS     = "" ;    
    StringS     TesterName   = "" ;    
    StringS     TestHead     = "" ;
    StringS     AdapterBoard = "" ;
    StringS     ProgramPath  = "" ;
    PinML       CbitPinList ;
    int         PinsNum ;

//##########################################################

TMResultM Test_ecbits ()
{
    Sites   active_sites     = ActiveSites ;
    IntS    active_sites_num = ActiveSites.GetNumSites() ;

//----------------------------------------------------------

    TesterName      = SYS.GetTesterName () ;
    TesterOS        = SYS.GetTesterOS () ;      
    TestHead        = SYS.GetTestHeadType () ;
    ProgramPath     = SYS.GetProgramPath () ;
    TesterSimulated = SYS.TesterSimulated () ;

    if (TestHead == "DMDx")
        SYS.EnableDUTPower ("PWR_RLY_5V") ; // 25apr12

    ECBIT_BUS0.SetModAddr (0x00);
    ECBIT_BUS0.Reset () ;
    TIME.Wait (5.0ms) ;

    UnsignedS   EcbitRev = ECBIT_BUS0.GetRev () ;
    cout << "ECBIT_REV = " << EcbitRev << endl ;    

//   CbitPinList = "ECBIT_1" ; 
    CbitPinList = "ECBIT_1 + ECBIT_16 + ECBIT_17" ;
//    CbitPinList = "ECBIT_ALL_PIN_LIST" ;


//    ECBIT_BUS0.PdcdEnabled (CbitPinList);
//    ECBIT_BUS0.PdcdDisabled (CbitPinList);
//    ECBIT_BUS0.SpldEnabled();
//    ECBIT_BUS0.SpldDisabled();
    BoolS1D pin_state;
    pin_state = ECBIT_BUS0.Get("ECBIT_ALL_PIN_LIST"); // testing of the new "Get" member function
    cout << "Cbits before set = " << pin_state << endl ;

    ECBIT_BUS0.Set (CbitPinList, "ECBIT_ALL_PIN_LIST") ;

    pin_state = ECBIT_BUS0.Get("ECBIT_ALL_PIN_LIST"); // testing of the new "Get" member function
    cout << "Cbits after set = " << pin_state << endl ;

    fflag = ECBIT_BUS0.Read(CbitPinList) ; //works
//    fflag = ECBIT_BUS0.ReadActual(CbitPinList) ; //works
//    fflag = ECBIT_BUS0.ReadExpected(CbitPinList) ;  //works
//    fflag = ECBIT_BUS0.ReadCompare(CbitPinList) ; //works
//    ECBIT_BUS0.Test (CbitPinList) ;
    ECBIT_BUS0.Reset () ;

//return (fflag) ;

//----------------------------------------------------------
  // *** In order NOT to process "null" pins
    if (active_sites_num == 1)
        CbitPinList = "ECBIT_ALL_PIN_LIST_SX1" ;
    if (active_sites_num == 2)
        CbitPinList = "ECBIT_ALL_PIN_LIST_SX2" ;        
    if (active_sites_num == 4)
        CbitPinList = "ECBIT_ALL_PIN_LIST_SX4" ;        
    if (active_sites_num == 8)
        CbitPinList = "ECBIT_ALL_PIN_LIST_SX8" ;        
    if (active_sites_num == 16)
        CbitPinList = "ECBIT_ALL_PIN_LIST_SX16" ;        
    if (active_sites_num == 32)
        CbitPinList = "ECBIT_ALL_PIN_LIST_SX32" ;       
    if (active_sites_num == 64)
        CbitPinList = "ECBIT_ALL_PIN_LIST_SX64" ;        
    if (active_sites_num == 128)
        CbitPinList = "ECBIT_ALL_PIN_LIST_SX128" ;       
    if (active_sites_num == 256)
        CbitPinList = "ECBIT_ALL_PIN_LIST_SX256" ;        

    ECBIT_BUS0.Set (CbitPinList) ;
    TIME.Wait (1.0ms) ;

    fflag = ECBIT_BUS0.Read ("ECBIT_ALL_PIN_LIST") ;
    cout << endl ;
    fflag = ECBIT_BUS0.Read (PinML("ECBIT_1 + ECBIT_64")) ;
    cout << endl ;
    fflag = ECBIT_BUS0.Read ("ECBIT_1 + ECBIT_2 + ECBIT_32 + ECBIT_63 + ECBIT_64 + ECBIT_65 + ECBIT_256") ;

    pin_state = ECBIT_BUS0.Get("ECBIT_ALL_PIN_LIST"); // testing of the new "Get" member function
    cout << "Cbits set before reset = " << pin_state << endl ;
    ECBIT_BUS0.Reset () ;
    pin_state = ECBIT_BUS0.Get("ECBIT_ALL_PIN_LIST"); // testing of the new "Get" member function
    cout << "Cbits set after reset = " << pin_state << endl ;
//    return (fflag) ;
    
//----------------------------------------------------------
    CbitPinList = "ECBIT_ALL_PIN_LIST" ;
    ECBIT_BUS0.Test (CbitPinList) ;
    TIME.Wait (1.0ms) ;
    return (fflag) ;
    
//----------------------------------------------------------
    CbitPinList = "ECBIT_64" ;
    ECBIT_BUS0.Close (CbitPinList) ;
    TIME.Wait (1.0ms) ;

//----------------------------------------------------------
    CbitPinList = "ECBIT_1" ;
    ECBIT_BUS0.Open (CbitPinList) ;
    TIME.Wait (1.0ms) ;

//-----------------------------------------------------------
    CbitPinList = "ECBIT_ALL_PIN_LIST" ; 
    ECBIT_BUS0.Set (CbitPinList) ;
    TIME.Wait (1.0ms) ;
    return (fflag) ;
}

//##########################################################

TMResultM User_load ()
{
    UnsignedS   RequestedSitesNum ; 

// SPR 138789, 138770, 138858 RX Test Head

    TesterName      = SYS.GetTesterName () ;
    TesterOS        = SYS.GetTesterOS () ;      
    TestHead        = SYS.GetTestHeadType () ;
    ProgramPath     = SYS.GetProgramPath () ;
    TesterSimulated = SYS.TesterSimulated () ;

    if (TestHead == "DMDx")
        SYS.EnableDUTPower ("PWR_RLY_5V") ; // 25apr12

    cout                                          << endl ; 
    cout << "-----------------------------------" << endl ;
    cout                                          << endl ; 
    cout << "Tester Name  is : " << TesterName    << endl ;
    cout << "Test   Head  is : " << TestHead      << endl ;    
    cout << "Tester OS    is : " << TesterOS      << endl ;
    cout << "Program Path is : " << ProgramPath   << endl ;

    if (TesterSimulated)
        cout << "Tester is Simulated" << endl ;

//--------------------------------------------------------

    cout                         << endl ;
    cout << "------------------" << endl ;
    cout                         << endl ;
    cout << "Enter :"            << endl ;
    cout                         << endl ;
    cout << "  1 -->   1 SITES"  << endl ;     
    cout << "  2 -->   2 SITES"  << endl ; 
    cout << "  4 -->   4 SITES"  << endl ; 
    cout << "  8 -->   8 SITES"  << endl ; 
    cout << " 16 -->  16 SITES"  << endl ; 
    cout << " 32 -->  32 SITES"  << endl ;
    cout << " 64 -->  64 SITES"  << endl ;    
    cout << "128 --> 128 SITES"  << endl ;
    cout << "256 --> 256 SITES"  << endl ;      
    cout                         << endl ;
    cout << "------------------" << endl ;   
    cout                         << endl ;

    BoolS   CtrlVar = false ;

    while (CtrlVar == false)
    {
    //  IO.Scan(IO.Stdin, "%s %f %x %d\n", MyString, MyFloat, MyUnsigned, MyInt) ;
        IO.Scan(IO.Stdin, "%d\n", RequestedSitesNum) ;
        CtrlVar = ((RequestedSitesNum == 1) || (RequestedSitesNum == 2) || (RequestedSitesNum == 4) || (RequestedSitesNum == 8) || (RequestedSitesNum == 16) || (RequestedSitesNum == 32) || (RequestedSitesNum == 64) || (RequestedSitesNum == 128) || (RequestedSitesNum == 256) ) ;
        if (CtrlVar == false)
        {
            cout                                << endl ;
            cout <<"Illegal entry!  Try again." << endl ;    
            cout                                << endl ;
        }
    }

//--------------------------------------------------------

    AdapterBoard = "UNKNOWN" ;
    if (RequestedSitesNum == 1)
        AdapterBoard = "BD_1" ;
    if (RequestedSitesNum == 2)
        AdapterBoard = "BD_2" ;
    if (RequestedSitesNum == 4)
        AdapterBoard = "BD_4" ;    
    if (RequestedSitesNum == 8)   
        AdapterBoard = "BD_8" ;       
    if (RequestedSitesNum == 16)
        AdapterBoard = "BD_16" ;
    if (RequestedSitesNum == 32)
        AdapterBoard = "BD_32" ;
    if (RequestedSitesNum == 64)
        AdapterBoard = "BD_64" ;                
    if (RequestedSitesNum == 128)
        AdapterBoard = "BD_128" ;       
    if (RequestedSitesNum == 256)
        AdapterBoard = "BD_256" ;    
        
//--------------------------------------------------------
// SPR 138789 about the "RX" TH.
    if (AdapterBoard == "UNKNOWN")
    {
        AdapterBoard = "BD_2" ; 

        cout                                               << endl ;
        cout << "-----------------------------------"      << endl ;
        cout                                               << endl ;    
        cout << "Can't Set Requested Active Adapter Board" << endl ;
        cout << "Default Adapter Board: " << AdapterBoard  << endl ;
    }

//--------------------------------------------------------
    cout << endl ;
    cout << "Setting up ActiveAdapter: " << AdapterBoard << endl ;
    cout << endl ;    
    TestProg.SetActiveAdapterboard(AdapterBoard) ;

//--------------------------------------------------------
    BoardInfoStruct Info = SYS.ReadDUTBoardInfo (DUT_BOARD_MAIN) ;  //In UXD3 and up
    IO.Print (IO.Stdout, "LBD ID = %d\n", Info.PartNumber) ;  
    if (Info.PartNumber != 1316)
    {
        ERR.ReportError (ERR_GENERIC_OK_DIALOG, "Expecting 1316 but Found: ", Info.PartNumber, NO_SITES, UTL_VOID) ;

        fflag = TM_FAIL ;
    }
    else
        fflag = TM_PASS ;    

//---------------------------------------------------------
    // If OnLoad Sublow has problems, the OnReset SubFlow is executed by default
    return (fflag) ; 
}

//#########################################################
TMResultM   User_init()
{
    fflag = TM_PASS ;  
	   return (fflag) ;
}

//#########################################################
TMResultM User_stop ()
{
    ECBIT_BUS0.Reset () ;
    return (fflag) ;
}

//##########################################################

TMResultM User_start ()
{
    return (fflag);
}

//#########################################################
