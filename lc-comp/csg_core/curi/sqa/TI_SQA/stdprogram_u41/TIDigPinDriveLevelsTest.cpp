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

TMResultM TIDigPinDriveLevelsTest(PinML devpins) {
 TMResultM test_result = TM_NOTEST;
 //test_result = TM_PASS;
  bool site_result_check;
  FloatM force_v;
  FloatM meas_range_v;
  float force_i;
  float force_range_i;
  FloatM vlow;
  FloatM vhigh;
  FloatM tdelay;
  FloatS setdelay;
  FloatM max_v[3];
  FloatM min_v[3];
  float acc_v;
  FloatM delta_minv;
  FloatM delta_maxv;
  float clamp_min;
  float clamp_max;
  float pgm_clamp_min;
  float pgm_clamp_max;
  float ppmu_rng_v[16];
  float ppmu_rng_acc_v[16];
  float step_v;
  float measv_print, vlow_print, vhigh_print;
  FloatM tlimit;
  int loop;
  int site_loop;
//  int max_site;
  int range_loop;
  int pinloop;
//  int totalpins;
//  bool lresult;
//  bool tresult;
//  string vxtype;
  UnsignedM avgcnt;
//  StringSL active_sites;


  bool retestresult;
  bool dotest;
  bool errmsg;
  bool setvars;
  bool header;
  UnsignedS tmp1;
  UnsignedS tmp2;
  UnsignedS tmp3;
  int tmp4;
  int tmp5;
  int tmp6;
  StringS LOGFILE;
  PinML dutpins;
  StringS tstr1, tstr2, tstr3;
//  string molist;
//  string progname;
//  IntS failfile;
//  string failmsg;
  IntM tmpword;
  FloatM1D measv, dp_measv;
  bool screenprint;
  bool pinfail;
//  string progloc;
//end local
//body
  FloatM SimValue, dp_SimValue;
  BoolM tresult, lresult;
  StringS proglocvalue;
  FloatM reads;
  IntS failfile;
  IntS ErrorNum;
  StringS failmsg, failmsg1;
  UnsignedS h,s;
  UnsignedS m,d,y;

  delta_maxv        = 5.0V;
  delta_minv        = 300mV;
  force_i           = 0.0uA;
  errmsg            = false;
  setvars           = false;
  header            = true;
  dotest            = true;
  site_result_check = true;
  loop              = 0;
  force_v           = 0.0V;
  force_range_i     = 400uA;
  step_v            = 200.0mV; // was 250.0mV;
  tdelay            = 10ms;
  setdelay          = 10ms;
  avgcnt            = 10;
  SimValue          = 0.0V;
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

  cout << " dutpins start " << dutpins << endl;
  Expression minv1 = "MINIDIAGVILMIN.Meas";
  minv1 = "MINIDIAGVILMIN.Meas";
  Expression maxv1 = "MINIDIAGVILMAX.Meas";
  maxv1 = "MINIDIAGVILMAX.Meas";
  Expression minv2 = "MINIDIAGVIHMIN.Meas";
  minv2 = "MINIDIAGVIHMIN.Meas";
  Expression maxv2 = "MINIDIAGVIHMAX.Meas";
  maxv2 = "MINIDIAGVIHMAX.Meas";

  min_v[1] = minv1.GetFloatValue();
  max_v[1] = maxv1.GetFloatValue();
  min_v[2] = minv2.GetFloatValue();
  max_v[2] = maxv2.GetFloatValue();
  cout << "min_v[1] " << min_v[1] << " min_v[2] " << min_v[2] << endl;
  cout << "max_v[1] " << max_v[1] << " max_v[2] " << max_v[2] << endl;

  
//  FloatS max_v1("TestProgData.MINIDIAGVILMAX.Meas");
//  FloatS min_v2("TestProgData.MINIDIAGVIHMIN.Meas");
//  FloatS max_v2("TestProgData.MINIDIAGVIHMAX.Meas");
//  min_v[1] = min_v1;
//  max_v[1] = max_v1;
//  min_v[2] = min_v2;
//  max_v[2] = max_v2;

  cout << " ngek " << endl;
  if (totalpins > 0) {
//    get_expr("evConfig.DigitalType", vxtype);
// DPIN96-32 SPEC page
//    if (tester_type_loc == "DMDx") {
    StringS tester_type = "DMDx"; 
    tester_type = SYS.GetTestHeadType();
    if (tester_type == "DMDx") {
       cout << "Setting DMDx Specs " << endl;
       clamp_min         = -1.0V;
       clamp_max         = 6.0V;
       acc_v             = 15mV;
       delta_minv        = 200mV;
       delta_maxv        = 7.0V;
       ppmu_rng_v    [1] = 7.0V;
       ppmu_rng_acc_v[1] = 15mV;
       ppmu_rng_v    [2] = 11V;
       ppmu_rng_acc_v[2] = 25mV;
    }
    if (tester_type == "EX") {
       cout << "Setting EX Specs " << endl;
       clamp_min         = -2.0V;
       clamp_max         = 7.0V;
       acc_v             = 33.0mV;
       delta_minv        = 300.0mV;
       delta_maxv        = 7.0V;
       ppmu_rng_v    [1] = 7.0V;
       ppmu_rng_acc_v[1] = 6.0mV;
       //ppmu_rng_v    [2] = 11V;
       //ppmu_rng_acc_v[2] = 25mV;
    } 
    if (tester_type == "DMD") { 
       cout << "Setting DMD Specs " << endl;
       clamp_min         = -1.0V;
       clamp_max         = 6.0V;
       acc_v             = 15mV;
       delta_minv        = 200mV;
       delta_maxv        = 7.0V;
       ppmu_rng_v    [1] = 7.0V;
       ppmu_rng_acc_v[1] = 15mV;
       ppmu_rng_v    [2] = 11V;
       ppmu_rng_acc_v[2] = 25mV;
       }

       
    cout << "tester_type = " << tester_type << endl;
//    if (fabs(min_v[2] - min_v[1]) < delta_minv) 
      if (MATH.Abs(min_v[2] - min_v[1]) < delta_minv) {
      min_v[2] = min_v[1] + delta_minv;
      cout << "min_v[2] =" << min_v[2] << endl; 
    }
//    if (fabs(max_v[2] - max_v[1]) < delta_minv) 
      if (MATH.Abs(max_v[2] - max_v[1]) < delta_minv) {
      max_v[1] = max_v[2] - delta_minv;
      cout << "max_v[2] =" << max_v[2] << endl;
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
    
    VI.SetClampsV(dutpins, clamp_max, clamp_min);
    
    for (SiteIter site_loop = ActiveSites.Begin(); !site_loop.End(); ++site_loop) {
     tresult[*site_loop] = true;
     lresult[*site_loop] = true;
     cout << " initial lresult true " << lresult << endl;
     cout << " initial tresult true " << tresult << endl;
    } // for SiteIter site_loop
     
     // loop = 0 VIL Test
     // loop = 1 VIH Test
     
     DIGITAL.SetDriveMode(dutpins, DIGITAL_DRV_MODE_PATTERN);
     
     while (loop < 2) {
        
        DIGITAL.SetDriveState(dutpins, DIGITAL_DRV_STATE_OFF);
        DIGITAL.SetVihVil(dutpins, (min_v[1] + delta_maxv),min_v[1]);
        cout << " LOOP " << loop << endl;
        force_v = min_v[loop+1];
        range_loop = 1;
        
        for ( force_v; force_v < max_v[loop+1]; force_v = force_v + step_v) {
          cout << " force_v is less than max_v " << force_v << " " << max_v[loop+1] << endl;
          if (loop == 0) {
            if (MATH.Abs(max_v[2] - force_v) > delta_maxv) {
              cout << "Setting VIH to force_v + delta_maxv " << force_v + delta_maxv << endl;
              DIGITAL.SetVih(dutpins, force_v + delta_maxv);
              DIGITAL.SetVil(dutpins, force_v);
            } 
            else {
              cout << "Setting VIH to max_v[2] " << max_v[2] << endl;
              DIGITAL.SetVih(dutpins, max_v[2]);
              DIGITAL.SetVil(dutpins, force_v);
            }
          } // if loop = 0
          else {
            if (MATH.Abs(force_v - min_v[1]) > delta_maxv) {
              cout << "Setting VIL to force_v - delta_maxv " << force_v - delta_maxv << endl;
              DIGITAL.SetVih(dutpins, force_v);
              DIGITAL.SetVil(dutpins, force_v - delta_maxv);
            }
            else {
              cout << "Setting VIL to min_v[1] " << min_v[1] << endl;
              DIGITAL.SetVih(dutpins, force_v);
              DIGITAL.SetVil(dutpins, min_v[1]);
            }
          } 
        cout << "force_v " << force_v << endl;
        if (force_v < 0.0V) {
          meas_range_v = MATH.Abs(force_v + 0.500V);
        }
        else {
          meas_range_v = force_v + 0.500V;
        }
        cout << "meas_range_v " << meas_range_v << endl;
        if (force_v > ppmu_rng_v[range_loop]) {
          range_loop = range_loop + 1;
        }
        cout << "range_loop " << range_loop << endl; 
        if ((proglocvalue == "SPCEndLot") || (proglocvalue == "SPCMidLot")) {
          tlimit = ((acc_v + ppmu_rng_acc_v[range_loop])*2.0*2.0*1.5) / 2.0;
        }
        else {
          tlimit = (acc_v + ppmu_rng_acc_v[range_loop]) *2.0;
        }
        cout << "tlimit " << tlimit << endl;
        vlow = force_v - tlimit;
        vhigh = force_v + tlimit;
        cout << "vlow " << vlow << " vhigh " << vhigh << endl;
        
        if (loop == 0) {
          cout << "Digital setvil" << endl;
          DIGITAL.SetVil(dutpins, force_v);
        }
        else {
          cout << "Digital setvih" << endl;
          DIGITAL.SetVih(dutpins, force_v);
        }
        
        /* connect digital ppmu dutpins to fi force_i */
        DIGITAL.Connect(dutpins,DIGITAL_DCL_TO_DUT);
        VI.Connect(dutpins,VI_TO_DUT,VI_MODE_LOCAL);
        VI.ForceI(dutpins, force_i);
        //DIGITAL.Connect(dutpins,DIGITAL_DCL_TO_DUT);
        
        if (loop == 0) {
           cout << " SetDriveMode LOW VI Meas: Loop " << loop << endl;
           DIGITAL.SetDriveMode(dutpins, DIGITAL_DRV_MODE_LOW);
        /* measure digital ppmu dutpins voltage vmax meas_range_v average avgcnt 
           delay tdelay dcl closed low limit vlow high limit vhigh 
           dlog "Pin VIL Test" fail into lresult */
           VI.ClearMeasurements(dutpins);
           VI.SetClampsV(dutpins, clamp_max, clamp_min);
           VI.SetMeasureMethod(MEASURE_PARALLEL);
           VI.SetMeasureVRange(dutpins, meas_range_v);
           VI.SetMeasureSamples(dutpins, avgcnt);
           VI.SetMeasureDelay(dutpins, tdelay);
           VI.ForceI(dutpins, force_i);
           cout << " Measure VI : dutpins " << dutpins << endl;
           VI.MeasureVAverage(dutpins, dp_measv, dp_SimValue);
           cout << " done measure : " << endl;
           if ((dp_measv > vhigh) || (dp_measv < vlow)) {
              lresult = false;
           }
           cout << " dp_measv " << dp_measv << " " << lresult << endl;
        }
        else {
           cout << "SetDriveMode HIGH " << endl;
           DIGITAL.SetDriveMode(dutpins, DIGITAL_DRV_MODE_HIGH);
        /* measure digital ppmu dutpins voltage vmax meas_range_v average avgcnt 
           delay tdelay dcl closed low limit vlow high limit vhigh 
           dlog "Pin VIH Test" fail into lresult */
           VI.ClearMeasurements(dutpins);
           VI.SetClampsV(dutpins, clamp_max, clamp_min);
           VI.SetMeasureMethod(MEASURE_PARALLEL);
           VI.SetMeasureVRange(dutpins, meas_range_v);
           VI.SetMeasureSamples(dutpins, avgcnt);
           VI.SetMeasureDelay(dutpins, tdelay);
           VI.ForceI(dutpins, force_i);
           VI.MeasureVAverage(dutpins, dp_measv, dp_SimValue);
           if ((dp_measv > vhigh) || (dp_measv < vlow)) {
              lresult = false;
           }
           cout << " dp_measv " << dp_measv << " " << lresult << endl;
        }
        for (PinMLIter piniter = dutpins.Begin();!piniter.End();++piniter) {
           if ((lresult == 0) || screenprint) {
              /* deactivate site active_sites */
              /*retestresult = true;*/
              /* activate site active_sites[site_loop] */
              /* tmpword = dp_ptc(dutpins) */
              /* measure digital ppmu dutpins voltage vmax meas_range_v average avgcnt 
                 delay tdelay dcl closed into measv */
                 //DCTEST.Setup(*piniter, VI_FORCE_I,force_i,force_i,VI_MEASURE_V,
                        //meas_range_v, clamp_max, clamp_min,vhigh, vlow);
                 //DCTEST.Measure(*piniter,MEASURE_PARALLEL,OPTIMIZE_FOR_SPEED,
                        //VI_MAKE_BEFORE_BREAK,setdelay, tdelay, avgcnt, measv, SimValue);
                cout << "Doing VI Measure " << lresult <<  " lresult " << *piniter << endl;
                VI.ClearMeasurements(*piniter);
                VI.SetClampsV(*piniter, clamp_max, clamp_min);
                VI.SetMeasureMethod(MEASURE_PARALLEL);
                VI.SetMeasureVRange(*piniter, meas_range_v);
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
                 if (loop == 0) {
                    cout << "  VIL    " << PinInfo.Channels[*site_loop] << "  " << vlow[*site_loop] << " V  " << measv[*site_loop] << " V  " << vhigh[*site_loop] << " V  " << tstr1 << endl;
                 }
                 else {
                    cout << "  VIH    " << PinInfo.Channels[*site_loop] << "  " << vlow[*site_loop] << " V  " << measv[*site_loop] << " V  " << vhigh[*site_loop] << " V  " << tstr1 << endl;                 
                 }
                 
                 if ((setvars) && (pinfail)) {
                   cout << "inside setvars/pinfail ";
                   failfile = IO.Open(LOGFILE, "a");
                   ErrorNum = IO.GetErrorNumber();
                   cout << "ErroNum " << ErrorNum << endl;
                   if (ErrorNum == 0) {
                       if (loop == 0) {
                       failmsg1 = failmsg + "  VIL  " + force_v[*site_loop] + " " + vlow[*site_loop] + " " 
                                  + measv[*site_loop] + " " + vhigh[*site_loop] + " " + PinInfo.Channels[*site_loop] + " " + "FAILED" + "\n";
                       cout << "failmsg1 " << failmsg1 << endl;
                       IO.Write(failfile, failmsg1);  
                       }
                       else {
                       failmsg1 = failmsg + "  VIH  " + force_v[*site_loop] + " " + vlow[*site_loop] + " "
                                  + measv[*site_loop] + " " + vhigh[*site_loop] + " " + PinInfo.Channels[*site_loop] + " " + "FAILED" + "\n";
                       cout << "failmsg1 " << failmsg1 << endl;
                       IO.Write(failfile, failmsg1);                       
                       }
                   }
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
     
     cout << "loop = " << loop << " " << force_v << endl;
     cout << "tlimit = " << tlimit << endl;
     cout << "pinfail" << pinfail << " screenprint " << screenprint << endl;
     } // for force_v
     ++loop;
     } // while loop <= 1
   
  } // if totalpins > 0 
  else { // totalpins = 0
      dotest = false;
      site_result_check = true;
  }
  
  if (dotest) {
     if (site_result_check == 0) {
       cout << "MiniDiags VIL/VIH Test     ... FAILED" << endl;
     }
     else {
       cout << "MiniDiags VIL/VIH Test     ... PASSED" << endl;
     }
  } // if dotest
  else {
     cout << "MiniDiags VIL/VIH Test     ... NO PINS TESTED" << endl;
  }
  
  if (site_result_check == 1) {
     test_result = TM_PASS;
  }
  else {
     test_result = TM_FAIL;
  }
  
return test_result;
 
} // TIDigPinDriveLevelsTest
