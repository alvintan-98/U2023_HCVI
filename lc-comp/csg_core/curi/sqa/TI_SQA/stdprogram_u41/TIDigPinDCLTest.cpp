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

StringS GetDateTime() {

   UnsignedS tmp1, tmp2, tmp3;
   int tmp4, tmp5, tmp6;
   StringS tstr1, tstr2, tstr3, rslt;

   UnsignedS m,d,y;
   TIME.GetDate(m, d, y);
   StringS molist[] = {"Jan","Feb","Mar","Apr","May","Jun","Jul","Aug","Sep","Oct","Nov","Dec"};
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

      rslt = " " + tstr1  + " " + tstr2 + " " + tstr3;

      UnsignedS h,s;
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
      rslt = rslt + " " + tstr1  + ":" + tstr2 + ":" + tstr3;
      rslt = rslt + progname;
   return(rslt);
} // GetDateTime

BoolM DriverTest(PinML ALL_pins, StringS datetime) {
   
   int idx, max_site, siteno, siteidx;
   BoolM tresult, pinfail, header;
   FloatM vilmin, vilmax, vihmin, vihmax, vlimit, vdmin, vdmax;
   FloatM vtmp, vstep, vminstep, vlo, vhi, vclo, vchi;
   FloatM vtcl, vtch;
   FloatM delay;
   PinML testpins;
   //word active_sites;
   BoolM rslthi, rsltlo;
   bool screenprint;
   int SAMPLES;

tresult = true;
cout << "FIRST tresult " << tresult << endl;
header = false;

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
 
  SAMPLES = 10;

int totalpins(ALL_pins.GetNumPins());

// need to check DMDx spec
if (totalpins > 0) {
   vlimit   = 200mV;
   vminstep = 1mV;
   vdmin    = -1.0V;
   vdmax    = 6.0V;
   
  Expression minv1 = "MINIDIAGVILMIN.Meas";
  minv1 = "MINIDIAGVILMIN.Meas";
  Expression maxv1 = "MINIDIAGVILMAX.Meas";
  maxv1 = "MINIDIAGVILMAX.Meas";
  Expression minv2 = "MINIDIAGVIHMIN.Meas";
  minv2 = "MINIDIAGVIHMIN.Meas";
  Expression maxv2 = "MINIDIAGVIHMAX.Meas";
  maxv2 = "MINIDIAGVIHMAX.Meas";

  vilmin = minv1.GetFloatValue();
  vilmax = maxv1.GetFloatValue();
  vihmin = minv2.GetFloatValue();
  vihmax = maxv2.GetFloatValue();

   if (vilmin < vdmin) vilmin = vdmin;
   if (vilmax > vdmax) vilmax = vdmax;
   if (vihmin < vdmin) vihmin = vdmin;
   if (vihmax > vdmax) vihmax = vdmax;
   
   //read clamp voltage
   vchi = vdmax;
   vclo = vdmin;
   cout << "vchi = " << vchi << endl;
   cout << "vclo = " << vclo << endl;
for (PinMLIter piniter = ALL_pins.Begin();!piniter.End();++piniter) {

   vtcl = DIGITAL.GetVcl(*piniter);
   cout << *piniter << " " << vtcl << " vtcl " << endl;
   vtch = DIGITAL.GetVch(*piniter);
   cout << *piniter << " " << vtcl << " vtch " << endl;  
   if (vtch < vchi) vchi = vtch;
   if (vtcl > vclo) vclo = vtcl;
   cout << "second vchi = " << vchi << endl;
   cout << "second vclo = " << vclo << endl;
   if (vilmin < vclo) vilmin = vclo + vlimit;
   if (vihmin < vclo) vihmin = vclo + vlimit;
   if (vilmax > vchi) vilmax = vchi - vlimit;
   if (vihmax > vchi) vihmax = vchi - vlimit;
   vtmp = MATH.Abs(vihmin) - MATH.Abs(vilmin);
   if (MATH.Abs(vtmp) < 400mV) vihmin = vilmin + 400mV;
   //set max level and step size
   vtmp = MATH.Abs(vihmax) - MATH.Abs(vilmax);
   if (MATH.Abs(vtmp) < 400mV) vilmax = vihmax - 400mV;
   vstep = (vihmax - vihmin) / SAMPLES;
   if (vstep < 15mV) vstep = 15mV;
   cout << "vilmin = " << vilmin << endl;
   cout << "vihmin = " << vihmin << endl;
   cout << "vilmax = " << vilmax << endl;
   cout << "vihmax = " << vihmax << endl;
   cout << "vtmp = " << vtmp << endl;
   cout << "vstep = " << vstep << endl;
   DIGITAL.SetDriveMode(*piniter,DIGITAL_DRV_MODE_PATTERN);
   DIGITAL.Connect(*piniter,DIGITAL_DCL_TO_DUT);
   //DIGITAL.Disconnect(*piniter,DIGITAL_DCL_TO_DUT);
   vhi = vihmin;
   vlo = vilmin;
   
   while (vhi < vihmax) {
//   DIGITAL.SetLoadMode(*piniter,DIGITAL_LD_MODE_NONE);  
   DIGITAL.SetVihVil(*piniter,vhi,vlo);
   DIGITAL.SetVohVol(*piniter,vhi-vlimit,vlo+vlimit);
   
   DIGITAL.SetDriveMode(*piniter,DIGITAL_DRV_MODE_LOW);
  
   //DIGITAL.SetCompareMode(*piniter,DIGITAL_CMP_MODE_ACTIVE);
   DigitalCmpStateM rsltlo_state, simstate;
   simstate = DIGITAL_CMP_STATE_LOW;
   DIGITAL.SetDriveState(*piniter,DIGITAL_DRV_STATE_LOW);
   DIGITAL.ReadCompareState(*piniter,rsltlo_state,simstate);
   cout << " rsltlo state " << rsltlo_state << " sim is " << simstate << endl;
   if (rsltlo_state == DIGITAL_CMP_STATE_LOW) rsltlo = true;
   else rsltlo = false;
   
   cout << "rsltlo = " << rsltlo;
   for (SiteIter sitex = ActiveSites.Begin();!sitex.End();++sitex) {
      if (!rsltlo[*sitex]) {
      tresult = false;
      cout << "PRINT rsltlo FAILED VIL " << endl;
      }
      if (screenprint) cout << datetime << "VIL " << *piniter << " " << vlo << " " << *sitex << endl;
   } // for SiteIter sitex

//   DIGITAL.SetLoadMode(*piniter,DIGITAL_LD_MODE_NONE);
   DIGITAL.SetVihVil(*piniter,vhi,vlo);
   DIGITAL.SetVohVol(*piniter,vhi-vlimit,vlo+vlimit);
   DIGITAL.SetDriveMode(*piniter,DIGITAL_DRV_MODE_HIGH);
   DIGITAL.SetCompareMode(*piniter,DIGITAL_CMP_MODE_ACTIVE);
   DigitalCmpStateM rslthi_state;
   simstate = DIGITAL_CMP_STATE_HIGH;
   DIGITAL.SetDriveState(*piniter,DIGITAL_DRV_STATE_HIGH);
   DIGITAL.ReadCompareState(*piniter,rslthi_state,simstate); 
   cout << " rslthi state " << rslthi_state << " sim is " << simstate << endl;   
   if (rslthi_state == DIGITAL_CMP_STATE_HIGH) rslthi = true;
   else rslthi = false;
   cout << "rslthi = " << rslthi;
   for (SiteIter sitex = ActiveSites.Begin();!sitex.End();++sitex) {
      if (!rslthi[*sitex]) {
      tresult = false;
      cout << "PRINT rslthi FAILED VIH " << endl;
      }
      if (screenprint) cout << datetime << "VIH " << *piniter << " " << vlo << " " << *sitex << endl;
   } // for SiteIter sitex
   
   vlo = vlo + vstep;
   vhi = vhi + vstep;
   cout << "vlo = " << vlo << endl;
   cout << "vhi = " << vhi << endl;
   cout << "vlimit = " << vlimit << endl; 
   } // while
   
//   DIGITAL.SetVihVil(*piniter,vhi,vlo);
//   DIGITAL.SetLoadMode(*piniter,DIGITAL_LD_MODE_NONE);
//   DIGITAL.SetDriveMode(*piniter,DIGITAL_DRV_MODE_PATTERN);
//   DIGITAL.Disconnect(*piniter,DIGITAL_DCL_TO_DUT);
//   DIGITAL.Connect(*piniter,DIGITAL_DCL_TO_DUT);
   } // piniter
  } // totalpins > 0

  if (tresult == true) cout << "MiniDiags DCL VIL/VIH Test ... PASSED" << endl;
  else cout << "MiniDiags DCL VIL/VIH Test ... FAILED" << endl;

  cout << tresult;
return(tresult);
} // DriverTest

BoolM LoadVTest(PinML ALL_pins, StringS datetime) {
   
   int idx, max_site, siteno, siteidx;
   BoolM tresult, pinfail, header;
   FloatM vrefmin, vrefmax, vvref, vlimit, vcmin, vcmax;
   FloatM vstep, vminstep, maxiol, minioh, vlo, vhi, vclo, vchi;
   FloatM vtcl, vtch;
   FloatM delay;
   PinML testpins;
   //word active_sites;
   BoolM rslt;
   bool screenprint;
   int SAMPLES;

tresult = true;
cout << "FIRST tresult " << tresult << endl;
header = false;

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
 
  SAMPLES = 10;

int totalpins(ALL_pins.GetNumPins());

// need to check DMDx spec
if (totalpins > 0) {
   vlimit   = 160mV;
   vminstep = 1mV;
   vcmin    = -1.0V;
   vcmax    = 6.0V;
   
  Expression minvref = "MINIDIAGVREFMIN.Meas";
  minvref = "MINIDIAGVREFMIN.Meas";
  Expression maxvref = "MINIDIAGVREFMAX.Meas";
  maxvref = "MINIDIAGVREFMAX.Meas";
  Expression iohmin = "MINIDIAGIOHMIN.Meas";
  iohmin = "MINIDIAGIOHMIN.Meas";
  Expression iolmax = "MINIDIAGIOLMAX.Meas";
  iolmax = "MINIDIAGIOLMAX.Meas";

  vrefmin = minvref.GetFloatValue();
  cout << "1 vrefmin " << vrefmin << endl;
  vrefmax = maxvref.GetFloatValue();
  cout << "1 vrefmax " << vrefmax << endl;
  minioh = iohmin.GetFloatValue();
  maxiol = iolmax.GetFloatValue();

   if (vrefmax > (vcmax+vlimit)) vrefmax = vcmax - vlimit;
   if (vrefmin < (vcmin-vlimit)) vrefmin = vcmin + vlimit;
  cout << "2 vrefmin " << vrefmin << endl;
  cout << "2 vrefmax " << vrefmax << endl;
   // read clamp voltage
   vchi = vcmax;
   vclo = vcmin;
   cout << "vchi = " << vchi << endl;
   cout << "vclo = " << vclo << endl;
   for (PinMLIter piniter = ALL_pins.Begin();!piniter.End();++piniter) {
      vtch = DIGITAL.GetVch(*piniter);
      vtcl = DIGITAL.GetVcl(*piniter);
      if (vtch < vchi) vchi = vtch;
      if (vtcl > vclo) vclo = vtcl;

      if (vrefmin < vclo) vrefmin = vclo + vlimit;
      if (vrefmax > vchi) vrefmax = vchi - vlimit;
      cout << "vref here " << vrefmax << endl;
   // set stepsize
      vstep = (vrefmax - vrefmin) / SAMPLES;
      if (vstep < vminstep) vstep = vminstep;
      if (MATH.Abs(maxiol) > MATH.Abs(minioh)) maxiol = MATH.Abs(minioh);
      if (MATH.Abs(maxiol) < MATH.Abs(minioh)) minioh = maxiol*-1.0;
      if (MATH.Abs(maxiol) > 1mA) { 
         maxiol = 1.0mA;
         minioh = -1.0mA;
      }

      DIGITAL.Disconnect(ALL_pins,DIGITAL_DCL_TO_DUT);
      DIGITAL.SetDriveMode(ALL_pins,DIGITAL_DRV_MODE_PATTERN);
      DIGITAL.SetDriveMode(ALL_pins,DIGITAL_DRV_MODE_OFF);
//      DIGITAL.SetCompareMode(ALL_pins,DIGITAL_CMP_MODE_FLOAT);
      
      cout << "vstep " << vstep << endl;
      vvref = vrefmin;
      cout << "vvref " << vvref << " vrefmin " << vrefmin << " vrefmax " << vrefmax << endl;
      while (vvref < vrefmax) {
         DIGITAL.SetVohVol(*piniter,vvref+vlimit,vvref-vlimit);
         //DIGITAL.SetIohIol(*piniter,minioh,maxiol,vvref); // apparently this dont work...
         //DIGITAL.SetIoh(*piniter,minioh);// not implemented on DPIN96 per help doc
         //DIGITAL.SetIol(*piniter,maxiol);// not implemented on DPIN96 per help doc
         DIGITAL.SetVref(*piniter,vvref);
         DigitalCmpStateM rslt_state, simstate;
         simstate = DIGITAL_CMP_STATE_FLOAT;
         DIGITAL.ReadCompareState(*piniter,rslt_state,simstate); 
         if (rslt_state == DIGITAL_CMP_STATE_FLOAT) rslt = true;
         else rslt = false;
         cout << "rslt = " << rslt << " rslt_state " << rslt_state << endl;;
         for (SiteIter sitex = ActiveSites.Begin();!sitex.End();++sitex) {
             if (!rslt[*sitex]) {
                tresult = false;
                cout << "PRINT rslt FAILED VREF " << endl; // need to print to file
             }
             if (screenprint) cout << datetime << "VREF " << *piniter << " " << vvref << " " << *sitex << endl;
         } // for SiteIter sitex
         vvref = vvref + vstep;
         cout << "vvref " << vvref << endl;
      } // while vvref < vrefmax
      DIGITAL.SetDriveMode(ALL_pins,DIGITAL_DRV_MODE_PATTERN);
      DIGITAL.Connect(ALL_pins,DIGITAL_DCL_TO_DUT);    
   } // PinMLIter piniter 
} // if totalpins

if (tresult == true) cout << "MiniDiags DCL VREF Test ... PASSED" << endl;
  else cout << "MiniDiags DCL VREF Test ... FAILED" << endl;

  cout << tresult;
return(tresult);

} // LoadVTest
