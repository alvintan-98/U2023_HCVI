#include "Unison.h"
#include "ModDemod.h"

#include "profileTT.h"
#include "TimerP.h"

#include "other.h"

void LoadStuff()
{
	VSA.Library.ClearLibPaths();
	VSA.Library.AddLibPath(SYS.GetProgramPath()+"ModDemodLib/DSP_LIBS");

  RunTime.RegisterBreakpoint ("MeasVerify");


}

void        onInitF             ()
{
//-----------------------------------------------------------------------------------------------------------------------

//return; //TTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTT

//    RF.Initialize(); //TTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTT

    // set up gnu plot file creation options    
//    GPFILE.SetDataFilePath  (SYS.GetProgramPath() + "../tmp_gnuplot/");
//    GPFILE.m_dateCode      = ""; //"_120222";  
//    GPFILE.m_printStrBuff  = true;      // print string stream to data viewer
//    GPFILE.m_saveStrBuff   = true;      // save  string stream to file
//    GPFILE.SetDebugLevel(0);            // 0=>> no debug, 1=>> some debug

//    cout << fixed << setprecision(3) << right;// globaly set fixed floating mode, precision and right justify

    // start test time profiler
    StringS titleStr = "ActiveSites ";
    for (SiteIter si = ActiveSites.Begin(); !si.End(); ++si) {
        IntS  sI = si.GetValue()  ; 
        titleStr += "S" + sI.GetText() + " " ; 
    }
    ProfileTT::OnStartProfileTTime(GetIntOpVar("TimingMode"), titleStr);	// start test time profiler from optool

//    DlogOnStart(GetBoolOpVar ("useMyDlist"));

//    GetIntOpVar("TimingMode");
//    GetIntOpVar("Enable_timing");

//TIME.EnableSystemDelays () ; 
//TIME.DisableSystemDelays() ;

//Try1 (); //TTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTT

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


//DLOG.Value( measuredTT_ms ,0.0,100.0,"=s","TestTime",UTL_VOID, UTL_VOID, 9999);

//DLOG.Value( measuredTT_ms ,0.0,100.0,"=s","TestTime");
//DLOG.Value( measuredTT_ms ,0.0,100.0,"=s","TestTime",FailBin=UTL_VOID, ORFail=UTL_VOID, 9999);
//Result = DLOG.Value (Value, LowLimit, HighLimit, Units, Comment, FailBin, ORFail, MinorID, ExpectedResult, DLOGEnable);


}

