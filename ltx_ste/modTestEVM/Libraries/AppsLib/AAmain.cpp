
#include <iostream>
#include <iomanip>
#include <string>
#include <cmath>


#include "SearchMod.h"
#include "profileTT.h"
#include "GNUPlotMod.h"
#include "GNUPlotFile.h"
#include "RF_math.h"
//#include "DlogMod.h"

#include "other.h"





using namespace std;

void        onLoadF             (){
//-----------------------------------------------------------------------------------------------------------------------
    cout<< "\n\n\n"
        << "========================================\n"
        << "Running onLoad\n";


    RF.Initialize(); 
    
    // init ModDemodLib
//    VSA.Library.ClearLibPathsFirstRun();
//    VSA.Library.AddLibPath(SYS.GetProgramPath() + "./ModDemodLib/DSP_LIBS");

    cout<< "...onLoad done \n" 
        << "========================================\n"
        << endl;
        
        
//    Adapterboard MyAdapter("AB_RF32_x1");
//    Adapterboard MyAdapter("AB_RF32_x8");
//    TestProg.SetActiveAdapterboard(MyAdapter);
        

}

void        onInitF             (){
//-----------------------------------------------------------------------------------------------------------------------

//    RF.Initialize(); //TTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTT

    // set up gnu plot file creation options    
    GPFILE.SetDataFilePath  (SYS.GetProgramPath() + "tmp_gnuplot/");
    GPFILE.m_dateCode      = ""; //"_120222";  
    GPFILE.m_printStrBuff  = true;      // print string stream to data viewer
    GPFILE.m_saveStrBuff   = true;      // save  string stream to file
    GPFILE.SetDebugLevel(0);            // 0=>> no debug, 1=>> some debug
    GPM.SetDebugLevel   (0);            // 0=>> no debug, 1=>> some debug
    cout << fixed << setprecision(3) << right;// globaly set fixed floating mode, precision and right justify

    // start test time profiler
    StringS titleStr = "ActiveSites ";
    for (SiteIter si = ActiveSites.Begin(); !si.End(); ++si) {
        IntS  sI = si.GetValue()  ; 
        titleStr += "S" + sI.GetText() + " " ; 
    }
    UnsignedS        timingMode   ("TimingMode"); // timing mode from optool
    ProfileTT::OnStartProfileTTime( timingMode, titleStr);	// start test time profiler from optool

//    DlogOnStart(GetBoolOpVar ("useMyDlist"));

//    GetIntOpVar("TimingMode");
//    GetIntOpVar("Enable_timing");
//TIME.EnableSystemDelays () ; 
//TIME.DisableSystemDelays() ;

ProfileTT::SnapProfileTTime(__func__);
}

void        onStopF             (){
//-----------------------------------------------------------------------------------------------------------------------

//    ProfileTT::SnapProfileTTime("onStopF_b");
//    TIME.Wait(0.3);
    ProfileTT::SnapProfileTTime("onStopF");

    // test time
    double      totalTT         = ProfileTT::OnStopProfileTTime();
    FloatM      measuredTT_ms   = totalTT/1000.;
    BoolM       orFailed_ms     = false;

//    DlogText("");
//    DlogNoPin(9999, measuredTT_ms, 0., 100, "=s" , "TestTime", "FAIL", orFailed_ms );
//    DlogText("");
//
//    DlogOnStop();
//    Wait_ms(100);

}






