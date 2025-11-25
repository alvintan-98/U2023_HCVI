#include <Unison.h>
#include <string>
#include <iostream>
#include <list>
#include <math.h>
#include <fstream>
#include <sstream>
#include <time.h>
using namespace std;
typedef unsigned int WORD;

// this can be compiled with coding error warnings enabled or with it turned off once verified
#define ERROR_ENABLE true
#define ADVISORY_ENABLE false

PinML TIDigPinLeakTest(PinML ALL_pins) {
    
    bool failtest   = false;
    bool errmsg     = false;
    bool leakheader = false;
    FloatM force_vp  = 1V;
    FloatM force_vn  = -1V;
    float maxi      = 10.0uA;
    FloatM limiti    = 0.5uA;
    FloatM limiti_lo = -0.5uA;
    float clamphi   = 1.0mA;
    float clamplo   = -1.0mA;
    FloatS setdelay  = 10.0us;
    FloatM measdelay = 10.0us;
    UnsignedM average = 10;
    FloatM simvalue   = 0.0A;
    IntS ipiniter     = 0;
    IntS isite        = 0;
    PinMLIter PinIter;
    SiteIter site;
    FloatM measval = -1.0mA;
    FloatM1D measvalue;
    BoolM chk_md_pins_v;
    IntS failfile;
    StringS LOGFILE;
    bool chkpins;
    UnsignedS tmp1;
    UnsignedS tmp2;
    UnsignedS tmp3;
    int tmp4;
    int tmp5;
    int tmp6;
    StringS tstr1, tstr2, tstr3;
    StringS failmsg, failmsg1;
    UnsignedS h,s;
    UnsignedS m,d,y;
    IntS ErrorNum;
    StringS log_force_v, log_limiti;
    
    failmsg = "";
    failmsg1 = "";
    Adapterboard adapter1 = TestProg.GetActiveAdapterboard();
    Expression chk_md_pins = "TICheckMiniDiagPins.Typ.TIGlobalTypes";
    chk_md_pins = "TICheckMiniDiagPins.Typ.TIGlobalTypes";
    chk_md_pins_v = chk_md_pins.GetBoolValue();
    if (chk_md_pins_v == "1") {
      chkpins = true;
      }
      else {
      chkpins = false;
      }
    int totalpins(ALL_pins.GetNumPins());
    if (totalpins > 0) {
      LOGFILE = "./MiniDiagsFailFile1";
      failfile = IO.Open(LOGFILE, "r");
      ErrorNum = IO.GetErrorNumber();
      if (ErrorNum = 0) {
        IO.Close(failfile);
      }
    }
    else {
       failfile = IO.Open(LOGFILE, "w");
       IO.Close(failfile);
       system("chmod 666 ./MinidiagsFailFile1");
    }
      TIME.GetDate(m, d, y);
//      molist = " Jan Feb Mar Apr May Jun Jul Aug Sep Oct Nov Dec";
      StringS molist[] = {"Jan","Feb","Mar","Apr","May","Jun","Jul","Aug","Sep","Oct","Nov","Dec"};
//      get_expr("TIDeviceProgram", progname);
      StringS progname(SYS.GetProgramFileName());

      tmp4 = m-1;
      tstr2 = molist[tmp4];
      if (d<10) {
         tstr1 = CONV.UnsignedToString(d);
         tstr1 = "0" + tstr1;
      }
      else {
         tstr1 = CONV.UnsignedToString(d);
      }
      y = y - 2000;
      if (y<10) {
         tstr3 = CONV.UnsignedToString(y);
         tstr3 = "0" + tstr3;
      }
      else {
         tstr3 = CONV.UnsignedToString(y);
      }
      
      failmsg = " " + tstr1  + " " + tstr2 + " " + tstr3;      
        

      TIME.GetTime(h, m, s);
        if (h<10) {
          tstr1 = CONV.UnsignedToString(h);
          tstr1 = "0" + tstr1;
        } 
        else {
          tstr1 = CONV.UnsignedToString(h);
        }
        if (m<10) {
          tstr2 = CONV.UnsignedToString(m);
          tstr2 = "0" + tstr2;
        } 
        else {
          tstr2 = CONV.UnsignedToString(m);
        }
        if (s<10) {
          tstr3 = CONV.UnsignedToString(s);
          tstr3 = "0" + tstr3;
        } 
        else {
          tstr3 = CONV.UnsignedToString(s);
        }
      failmsg = failmsg + " " + tstr1  + ":" + tstr2 + ":" + tstr3;
      failmsg = failmsg + " " + progname;
      cout << "failmsg " << failmsg << endl;
      failfile = IO.Open(LOGFILE, "w");
      IO.Write(failfile, failmsg);
      IO.Close(failfile);
    
    DIGITAL.SetDriveState(ALL_pins,DIGITAL_DRV_STATE_OFF); /* tristate */
    
    
    
    PinML devpins;

    PinML LeakFailPins_vp;

    for (PinIter = ALL_pins.Begin(); !PinIter.End(); PinIter++) {
     // do the force and measure, remove this pin if the pin fails leak limit.
        DCTEST.Setup(*PinIter,VI_FORCE_V,force_vp,force_vp,VI_MEASURE_I,
                      maxi,clamphi, clamplo, limiti, limiti_lo );
        DCTEST.Measure(*PinIter, MEASURE_SERIAL, OPTIMIZE_FOR_SPEED, VI_MAKE_BEFORE_BREAK, 
                        setdelay, measdelay, average, measval, simvalue);
      
        for (site = ActiveSites.Begin(); !site.End();++site) {
            isite = site.GetValue();
            cout << "Pin force_vp: " << *PinIter << " Site : " << *site << " meas val :" << measval[*site] << endl;
         if (measval[*site] > limiti[*site]) {
         PinM FailPin = *PinIter;
         LeakFailPins_vp = (LeakFailPins_vp + *PinIter);
         AdapterPinInfo PinInfo = adapter1.GetPinInfo(*PinIter);
         cout << "  HIGH LEAKAGE ON PIN : " << FailPin << " SITE : " << *site << " TesterChannel : " << PinInfo.Channels[*site] << " " << measval[*site] << endl;
         cout << "LeakFailPins " << LeakFailPins_vp << endl;
         failfile = IO.Open(LOGFILE, "a");
         ErrorNum = IO.GetErrorNumber();
         if (ErrorNum ==0) {
         
         failmsg1 = failmsg + "   Leak " + force_vp[*site] + " V              " + limiti[*site] + " A   " + measval[*site] + "    " + PinInfo.Channels[*site] + "\n";
         
         IO.Write(failfile,failmsg1);
         }
         else {
           cout << "  " << failfile << " not available for writing... " << endl;
         }
         IO.Close(failfile);
         } // if measval > limiti
        } // SiteIter
       } // PinMLIter
     
     PinML LeakFailPins_vn;
     PinML ALL_pins_vn;
     ALL_pins_vn = (ALL_pins - LeakFailPins_vp);

     if ((ALL_pins_vn.GetNumPins()) >> 0) {
      for (PinIter = ALL_pins_vn.Begin(); !PinIter.End(); PinIter++) {
      // do the force and measure, remove this pin if the pin fails leak limit.
        DCTEST.Setup(*PinIter,VI_FORCE_V,force_vn,force_vn,VI_MEASURE_I,
                      maxi,clamphi, clamplo, limiti, limiti_lo );
        DCTEST.Measure(*PinIter, MEASURE_SERIAL, OPTIMIZE_FOR_SPEED, VI_MAKE_BEFORE_BREAK, 
                        setdelay, measdelay, average, measval, simvalue);
      
        for (site = ActiveSites.Begin(); !site.End();++site) {
            isite = site.GetValue();
            cout << "Pin force_vn : " << *PinIter << " Site : " << *site << " meas val :" << measval[*site] << endl;
         if (measval[*site] > limiti[*site]) {
         PinML FailPin_vn = *PinIter;
         LeakFailPins_vn = (LeakFailPins_vn + *PinIter);
         AdapterPinInfo PinInfo = adapter1.GetPinInfo(*PinIter);
         cout << "  HIGH LEAKAGE ON PIN : " << FailPin_vn << " SITE : " << *site << " TesterChannel : " << PinInfo.Channels[*site] << " " << measval[*site] << endl;
         cout << "LeakFailPins " << LeakFailPins_vn << endl;
         failfile = IO.Open(LOGFILE, "a");
         ErrorNum = IO.GetErrorNumber();
         if (ErrorNum ==0) {

         failmsg1 = failmsg + "   Leak " + force_vn[*site] + " V              " + limiti[*site] + " A   " + measval[*site] + " A   " + PinInfo.Channels[*site] + "\n";
         IO.Write(failfile, failmsg1);
         }
         else {
           cout << "  " << failfile << " not available for writing... " << endl;
         }
         IO.Close(failfile);
         } // if measval > limiti
        } // SiteIter
       } // PinMLIter     
      } //if ALL_pins_vn >> 0
     
     devpins = (ALL_pins - LeakFailPins_vp - LeakFailPins_vn);
     cout << "MiniDiags Pins are : " << devpins << endl;
     if ((devpins.GetNumPins()) == 0) {
        cout << " No MINIDIAG Pins Left to Test " << endl;
     }
       
    // need to add logfile update
    Parameter minidiagpins("MINIDIAGPINS");
    minidiagpins.SetMeasureValue(devpins);
    return (devpins);
}
