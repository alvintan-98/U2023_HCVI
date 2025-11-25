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
using namespace std;

TMResultM TIDigPin50ohmTest(PinML devpins) {
  TMResultM test_result = TM_NOTEST;
  bool site_result_check;
  bool no_test, dotest;
  float acc_v;
  float force_i;
  FloatM vexpect;
  FloatM max_v, min_v;
  float ppmu_acc_v;
  float step_v;
  FloatM tdelay;
  FloatM vhigh, vlow;
  float tlimit;
  int loop;
  int max_site;
  int site_loop;
  BoolM lresult;
  BoolM tresult;
  //string[10]        : vxtype
  UnsignedS avgcnt;
  //word list[256]    : active_sites

  bool retestresult;  
  bool errmsg;
  bool header;
  bool setvars;
  UnsignedS tmp1, tmp2, tmp3;
  int tmp4;
  int tmp5;
  int tmp6;
  //integer           : totalpins
  //integer           : pinloop
  StringS LOGFILE;
  PinML dutpins;
  StringS tstr1, tstr2, tstr3;
  StringS proglocvalue;
  //string[256]       : molist
  //string[256]       : progname
  //string[256]       : failfile
  //string[1024]      : failmsg
  IntM tmpword;
  FloatM1D measv, dp_measv;
  bool screenprint;
  bool pinfail;
  //string[32]        : progloc
  FloatM SimValue, dp_SimValue;
  IntS failfile;
  IntS ErrorNum;
  StringS failmsg, failmsg1;
  UnsignedS h,s;
  UnsignedS m,d,y;

  no_test           = false;
  errmsg            = false;
  setvars           = false;
  header            = true;
  site_result_check = true;
  max_v             = 3.0V;
  force_i           = 20.0mA;
  tdelay            = 1ms;
  avgcnt            = 10;
  dp_SimValue       = 0.0V;

  Expression progloc = "MINIDIAGPOSITION.Typ.TIGlobalTypes";
  progloc = "MINIDIAGPOSITION.Typ.TIGlobalTypes";
  proglocvalue = progloc.GetInputString();
  cout << "progloc = " << progloc << " " << proglocvalue <<  endl;
  Expression tstr4 = "TIScreenPrint.Typ.TIVariables";
  tstr4 = "TIScreenPrint.Typ.TIVariables";
  BoolM tstr4s = tstr4.GetBoolValue();
// if tstr4s == "TRUE"
  if (tstr4s == "1") {
  screenprint = true;
  }
  else { 
  screenprint = false; 
  }


  dutpins = devpins;
  int totalpins(devpins.GetNumPins());
  Adapterboard adapter1 = TestProg.GetActiveAdapterboard();

  //Check DMDx Specifications
  StringS tester_type = "DMDx"; 
  tester_type = SYS.GetTestHeadType();
  cout << "tester_type = " << tester_type << endl;
  if (tester_type == "DMDx") {  
      ppmu_acc_v = 15mV;
  }
  if (tester_type == "EX") {
     ppmu_acc_v = 6.0mV;
  }
  if (tester_type == "DMD") {
     ppmu_acc_v = 15mV;
  }  
    if (!setvars) {
         IO.ClearError();
         LOGFILE = "./MiniDiagsFailFile1";
         failfile = IO.Open(LOGFILE, "r");
         ErrorNum = IO.GetErrorNumber();
         if (ErrorNum = 0) {
            IO.Close(failfile);
         }
         else {
         failfile = IO.Open(LOGFILE, "w");
         IO.Close(failfile);
         system("chmod 666 ./MiniDiagsFailFile1");
         }
      setvars = true;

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
    } //if !setvars
  
if (totalpins > 0) {
  

  Expression tstr4 = "TIScreenPrint.Typ.TIVariables";
  tstr4 = "TIScreenPrint.Typ.TIVariables";
  BoolM tstr4s = tstr4.GetBoolValue();
  // if tstr4s == "TRUE"
  if (tstr4s == "1") screenprint = true;
  else screenprint = false; 

  cout << " dutpins start " << dutpins << endl;
  tlimit = ppmu_acc_v;
  vexpect = (force_i * 50.0);
   
  if ((proglocvalue == "SPCEndLot") || (proglocvalue == "SPCMidLot")) {
     vlow = ((force_i * (50*0.85)) - tlimit) * 0.95;
     vhigh = ((force_i * (50*1.15)) + tlimit) * 1.05;
  }
  else {
     vlow  = (force_i * (50*0.85)) - tlimit;
     vhigh = (force_i * (50*1.15)) + tlimit;
  }
  cout << "tlimit = " << tlimit << endl;
  cout << "vlow = " << vlow << endl;
  cout << "vhigh = " << vhigh << endl;
  cout << "force_i = " << force_i << endl;
  
  for (SiteIter site_loop = ActiveSites.Begin(); !site_loop.End(); ++site_loop) {
     tresult[*site_loop] = true;
     lresult[*site_loop] = true;
     cout << " initial lresult true " << lresult << endl;
     cout << " initial tresult true " << tresult << endl;
    }  
  
  DIGITAL.Connect(dutpins,DIGITAL_DCL_TO_DUT);
  DIGITAL.SetLoadMode(dutpins,DIGITAL_LD_MODE_VTT);
  DIGITAL.SetDriveMode(dutpins,DIGITAL_DRV_MODE_PATTERN); // 50ohm term is on when driver is off
  DIGITAL.SetDriveState(dutpins, DIGITAL_DRV_STATE_OFF); // tristate
  DIGITAL.SetVref(dutpins, 0.0V);
  VI.Connect(dutpins,VI_TO_DUT,VI_MODE_LOCAL);
  VI.ClearMeasurements(dutpins);
  VI.SetMeasureMethod(MEASURE_PARALLEL);
  VI.SetMeasureSamples(dutpins, avgcnt);
  VI.SetMeasureDelay(dutpins, tdelay);
  VI.ForceI(dutpins, force_i);
  cout << " Measure VI : dutpins " << dutpins << endl;
  VI.MeasureVAverage(dutpins, dp_measv, dp_SimValue);
  cout << " done measure : " << endl;
  if ((dp_measv > vhigh) || (dp_measv < vlow)) {
      lresult = false;
  }
     
/*for (SiteIter site_loop = ActiveSites.Begin(); !site_loop.End(); ++site_loop) {
     tresult[*site_loop] = true;
     lresult[*site_loop] = true;
     cout << " initial lresult true " << lresult << endl;
     cout << " initial tresult true " << tresult << endl;
    }  */
     
     /*VI.Connect(dutpins,VI_TO_DUT,VI_MODE_LOCAL);
     VI.ClearMeasurements(dutpins);
     VI.SetMeasureMethod(MEASURE_PARALLEL);
     VI.SetMeasureSamples(dutpins, avgcnt);
     VI.SetMeasureDelay(dutpins, tdelay);
     VI.ForceI(dutpins, force_i);
     cout << " Measure VI : dutpins " << dutpins << endl;
     VI.MeasureVAverage(dutpins, dp_measv, dp_SimValue);
     cout << " done measure : " << endl;
     if ((dp_measv > vhigh) || (dp_measv < vlow)) {
        lresult = false;
     }*/
     cout << " dp_measv " << dp_measv << " " << lresult << endl;     
    for (PinMLIter piniter = dutpins.Begin();!piniter.End();++piniter) {
           if ((lresult == 0) || screenprint) {     
                cout << "Doing VI Measure " << lresult <<  " lresult " << *piniter << endl;
                VI.ClearMeasurements(*piniter);
                VI.SetMeasureMethod(MEASURE_PARALLEL);
                VI.SetMeasureSamples(*piniter, avgcnt);
                VI.SetMeasureDelay(*piniter, tdelay);
                VI.ForceI(*piniter, force_i);
                VI.MeasureVAverage(*piniter, measv, SimValue);
                cout << "DUTPINS inside piniter " << dutpins << endl;
                cout << "VI measv " << *piniter << " " << measv << endl; 
              for (SiteIter site_loop = ActiveSites.Begin();!site_loop.End();++site_loop) {              
                 retestresult = true;
                 if ((measv[*site_loop] > vhigh[*site_loop]) || (measv[*site_loop] < vlow[*site_loop])) {
                   pinfail = true;
                   lresult[*site_loop] = false;
                   tstr1 = "FAILED";
                 } 
                 else {
                   pinfail = false;
                   tstr1 = "PASSED";
                 }
                 
                 if (pinfail || screenprint) {
                   retestresult = false;
                   if (header) {
                      header = false;
                      cout << "  " << endl;
                      cout << "  TEST   CHAN    LOLIMIT     MEASURED      HILIMIT    TEST RESULT" << endl;
                      cout << "  =====  ====  ===========  ===========  ===========  ===========" << endl;     
                   }
                 }
                 //vlow_print = vlow[*site_loop];
                 //measv_print = measv[*site_loop];
                 //vhigh_print = vhigh[*site_loop];
                 AdapterPinInfo PinInfo = adapter1.GetPinInfo(*piniter);                 

                 cout << "  50Ohm    " << PinInfo.Channels[*site_loop] << "  " << vlow[*site_loop] << " V  " << measv[*site_loop] << " V  " << vhigh[*site_loop] << " V  " << tstr1 << endl;

                 
                 if ((setvars) && (pinfail)) {
                   cout << "inside setvars/pinfail ";
                   failfile = IO.Open(LOGFILE, "a");
                   ErrorNum = IO.GetErrorNumber();
                   cout << "ErroNum " << ErrorNum << endl;
                   if (ErrorNum == 0) {
                       failmsg1 = failmsg + "  50Ohm  " + vexpect[*site_loop] + " " + vlow[*site_loop] + " " 
                                  + measv[*site_loop] + " " + vhigh[*site_loop] + " " + PinInfo.Channels[*site_loop] + " " + "FAILED" + "\n";
                       cout << "failmsg1 " << failmsg1 << endl;
                       IO.Write(failfile, failmsg1);  
                       
                   } //ErrorNum == 0
                   else {
                       if (errmsg == 0) {
                         errmsg = true;
                         cout << "  " << failfile << " not available for writing... " << endl;
                       }
                   }
                   IO.Close(failfile);
                 }
                 if (retestresult) {
                   lresult[*site_loop] = true;
                 } // if retestresult                
              } // for site_loop
           } // if lresult or screenprint

        } // for piniter
     //set digital pin dutpins driver tristate
     //disconnect digital ppmu dutpins from fi 
     //disconnect digital pin dutpins from ppmu
     
     DIGITAL.SetDriveMode(dutpins, DIGITAL_DRV_MODE_OFF);
     DIGITAL.Disconnect(dutpins, DIGITAL_DCL_TO_DUT);
     VI.Disconnect(dutpins);
     
     cout << "site_result_check " << site_result_check << endl;
     if (site_result_check == 1) {
        for (SiteIter site_loop = ActiveSites.Begin();!site_loop.End();++site_loop) {
             cout << "lresult per site " << lresult[*site_loop] << " " << *site_loop << endl;
             if (!lresult[*site_loop]) {
                tresult = lresult;
                site_result_check = false;
                //site_loop = site_loop.End();
             }
        }
     } // site_result_check

} // if totalpins > 0 
  else { // totalpins = 0
      dotest = false;
      site_result_check = true;
  }
  
  if (dotest) {
     if (site_result_check == 0) {
       cout << "MiniDiags 50Ohm Test     ... FAILED" << endl;
     }
     else {
       cout << "MiniDiags 50Ohm Test     ... PASSED" << endl;
     }
  } // if dotest
  else {
     cout << "MiniDiags 50Ohm Test     ... NO PINS TESTED" << endl;
  }
  
  if (site_result_check == 1) {
     test_result = TM_PASS;
  }
  else {
     test_result = TM_FAIL;
  }  
	return test_result;
} //TIDigPin50ohmTest
