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

BoolM TIDigPinMiniDiagLimits (PinML devpins, TMResultM sim_value) {
    BoolM test_result;
    test_result = false;
    int totalpins(devpins.GetNumPins());
    PinML allpins(devpins.GetPinML());
    bool setlimit;
    StringS pintype;
    StringS vstr;
    FloatM minvil, maxvil, minvih, maxvih, miniol, maxiol,
          minioh, maxioh, minvref, maxvref, loopv;
    Expression exp_minvil, exp_maxvil, exp_minvih, exp_maxvih, exp_miniol, exp_maxiol,
               exp_minioh, exp_maxioh, exp_minvref, exp_maxvref, exp_loopv;
    Expression exp_maxli, exp_minli, exp_maxlv, exp_minlv;
    cout << totalpins << " total pins " << endl;
    
    FloatM maxsupplycomp, maxi, mini, maxv, minv,
           maxli, minli, minlv, maxlv;
    
    
    Parameter minidiagvilmin("MINIDIAGVILMIN");
    Parameter minidiagvilmax("MINIDIAGVILMAX");
    Parameter minidiagvihmin("MINIDIAGVIHMIN");
    Parameter minidiagvihmax("MINIDIAGVIHMAX");
    Parameter minidiagiolmin("MINIDIAGIOLMIN");
    Parameter minidiagiolmax("MINIDIAGIOLMAX");
    Parameter minidiagiohmin("MINIDIAGIOHMIN");
    Parameter minidiagiohmax("MINIDIAGIOHMAX");
    Parameter minidiagvrefmin("MINIDIAGVREFMIN");
    Parameter minidiagvrefmax("MINIDIAGVREFMAX");
    
    cout << "param" << endl;
    Adapterboard adapter1 = TestProg.GetActiveAdapterboard();  
    /*cout << "adapter" << endl;
    PinType IO_pt = "IO";
    cout << "io";
    PinType I_pt = "I";
    cout << "i ";
    PinType O_pt = "O";*/
    
    cout << "pintype " << endl;
    Expression setmdlimit = "TICheckMiniDiagPins.Typ.TIGlobalTypes";
    BoolM setmdlimitvalue = setmdlimit.GetBoolValue();
    cout << setmdlimitvalue << " setmdlimitvalue " << endl;
    cout << setmdlimit << " setmdlimit " << endl;

    if (totalpins > 0) {
       test_result = TM_PASS;
       if (setmdlimitvalue == 1) {
       FunctionCall fc1 = "GetMiniDiagSupply_MF";
       fc1.Execute();
       setlimit = true;
       } // if setmdlimit
       else {
       setlimit = false;
       }
    } // if totalpins
    else {
       test_result = TM_FAIL;
       minvil = 0.0V;
       maxvil = 1.0V;
       minvih = 0.0V;
       maxvih = 1.0V;
       miniol = 0.0uA;
       maxiol = 1.0mA;
       minioh = -1.0mA;
       maxioh = 0.0uA;
       minvref = 0.0V;
       maxvref = 1.0V;
       setlimit = true;

    } // else
    
    if (setmdlimitvalue == 1) {

      for( PinMLIter PinIter = allpins.Begin(); !PinIter.End(); ++PinIter) {
             AdapterPinInfo pininfo = adapter1.GetPinInfo(*PinIter);
             PinType piniter_type(pininfo.Type);
             StringS pintype = piniter_type.GetName();
             

          if ( PinIter == allpins.Begin()) {

                StringS minvil_s = pintype + ".Vil.Min"; 
                exp_minvil = minvil_s;
                minvil = exp_minvil.GetFloatValue();
                
                StringS minvih_s = pintype + ".Vih.Min";
                exp_minvih = minvih_s;
                minvih = exp_minvih.GetFloatValue();
                
                StringS maxvil_s = pintype + ".Vil.Max";
                exp_maxvil = maxvil_s;
                maxvil = exp_maxvil.GetFloatValue();
                
                StringS maxvih_s = pintype + ".Vih.Max";
                exp_maxvih = maxvih_s;
                maxvih = exp_maxvih.GetFloatValue();
                
                StringS miniol_s = pintype + ".Iol.Min";
                exp_miniol = miniol_s;
                miniol = exp_miniol.GetFloatValue();
                
                StringS maxiol_s = pintype + ".Iol.Max";
                exp_maxiol = maxiol_s;
                maxiol = exp_maxiol.GetFloatValue();
                
                StringS minioh_s = pintype + ".Ioh.Min";
                exp_minioh = minioh_s;
                minioh = exp_minioh.GetFloatValue();
                
                StringS maxioh_s = pintype + ".Ioh.Max";
                exp_maxioh = maxioh_s;
                maxioh = exp_maxioh.GetFloatValue();
                
                StringS minvref_s = pintype + ".Vref.Min";
                exp_minvref = minvref_s;
                minvref = exp_minvref.GetFloatValue();
                
                StringS maxvref_s = pintype + ".Vref.Max";
                exp_maxvref = maxvref_s;
                maxvref = exp_maxvref.GetFloatValue();

                cout << "MIN : Vil " << minvil << " VIH " << minvih << " VREF " << minvref << endl;
                cout << "MAX : Vil " << maxvil << " VIH " << maxvih << " VREF " << maxvref << endl;
                cout << "MIN : Iol " << miniol << " IoH " << minioh << endl;
                cout << "MAX : Iol " << maxiol << " IoH " << maxioh << endl;

              } //if allpins.Begin 
             else {

                   StringS loopv_s = pintype + ".Vil.Min";
                   exp_loopv = loopv_s;
                   loopv = exp_loopv.GetFloatValue();
                   cout << *PinIter << " VIL MIN " << piniter_type << loopv << endl;
                   if (loopv > minvil) { minvil = loopv; }
                   loopv_s = pintype + ".Vih.Min";
                   exp_loopv = loopv_s;
                   loopv = exp_loopv.GetFloatValue();
                   cout << *PinIter << " VIH MIN " << piniter_type << loopv << endl;
                   if (loopv > minvih) { minvih = loopv; }                   
                   loopv_s = pintype + ".Vil.Max";
                   exp_loopv = loopv_s;
                   loopv = exp_loopv.GetFloatValue();
                   cout << *PinIter << " VIL MAX " << piniter_type << loopv << endl;
                   if (loopv < maxvil) { maxvil = loopv; }
                   loopv_s = pintype + ".Vih.Max";
                   exp_loopv = loopv_s;
                   loopv = exp_loopv.GetFloatValue();
                   cout << *PinIter << " VIH MAX " << piniter_type << loopv << endl;
                   if (loopv < maxvih) { maxvih = loopv; }
                   
                   loopv_s = pintype + ".Vref.Min";
                   exp_loopv = loopv_s;
                   loopv = exp_loopv.GetFloatValue();
                   cout << *PinIter << " VREF MIN " << piniter_type << loopv << endl;
                   if (loopv > minvref) { minvref = loopv; }
                   loopv_s = pintype + ".Vref.Max";
                   exp_loopv = loopv_s;
                   loopv = exp_loopv.GetFloatValue();
                   cout << *PinIter << " VREF MAX " << piniter_type << loopv << endl;
                   if (loopv < maxvref) { maxvref = loopv; } 
                   
                   loopv_s = pintype + ".PinVoltage.Min";
                   exp_loopv = loopv_s;
                   loopv = exp_loopv.GetFloatValue();
                   cout << *PinIter << " PIN VOLTAGE MIN " << piniter_type << loopv << endl;
                   if (loopv > minvil) { minvil = loopv; }
                   if (loopv > minvih) { minvih = loopv; }
                   if (loopv > minvref) { minvref = loopv; }
                   loopv_s = pintype + ".PinVoltage.Max";
                   exp_loopv = loopv_s;
                   loopv = exp_loopv.GetFloatValue();
                   cout << *PinIter << " PIN VOLTAGE MAX " << piniter_type << loopv << endl;
                   if (loopv < maxvil) { maxvil = loopv; }
                   if (loopv < maxvih) { maxvih = loopv; }
                   if (loopv < maxvref) { maxvref = loopv; }
                   /* VOL VOH
                   StringS loopv_s = pintype + ".Vol.Min";
                   exp_loopv = loopv_s;
                   loopv = exp_loopv.GetFloatValue();
                   cout << *PinIter << " " << piniter_type << loopv << endl;
                   if (loopv > minvol) { minvol = loopv; }
                   loopv_s = pintype + ".Voh.Min";
                   exp_loopv = loopv_s;
                   loopv = exp_loopv.GetFloatValue();
                   cout << *PinIter << " " << piniter_type << loopv << endl;
                   if (loopv > minvoh) { minvoh = loopv; }                   
                   loopv_s = pintype + ".Vol.Max";
                   exp_loopv = loopv_s;
                   loopv = exp_loopv.GetFloatValue();
                   cout << *PinIter << " " << piniter_type << loopv << endl;
                   if (loopv > maxvol) { maxvol = loopv; }
                   loopv_s = pintype + ".Voh.Max";
                   exp_loopv = loopv_s;
                   loopv = exp_loopv.GetFloatValue();
                   cout << *PinIter << " " << piniter_type << loopv << endl;
                   if (loopv > maxvoh) { maxvoh = loopv; }
                   */
                   loopv_s = pintype + ".Iol.Min";
                   exp_loopv = loopv_s;
                   loopv = exp_loopv.GetFloatValue();
                   cout << *PinIter << " IOL MIN " << piniter_type << loopv << endl;
                   if (loopv > miniol) { miniol = loopv; }
                   loopv_s = pintype + ".Ioh.Min";
                   exp_loopv = loopv_s;
                   loopv = exp_loopv.GetFloatValue();
                   cout << *PinIter << " IOH MIN " << piniter_type << loopv << endl;
                   if (loopv > minioh) { minioh = loopv; }                  
                   loopv_s = pintype + ".Iol.Max";
                   exp_loopv = loopv_s;
                   loopv = exp_loopv.GetFloatValue();
                   cout << *PinIter << " IOL MAX " << piniter_type << loopv << endl;
                   if (loopv < maxiol) { maxiol = loopv; }
                   loopv_s = pintype + ".Ioh.Max";
                   exp_loopv = loopv_s;
                   loopv = exp_loopv.GetFloatValue();
                   cout << *PinIter << " IOH MAX " << piniter_type << loopv << endl;
                   if (loopv < maxioh) { maxioh = loopv; }
                   loopv_s = pintype + ".PinCurrent.Min";
                   exp_loopv = loopv_s;
                   loopv = exp_loopv.GetFloatValue();
                   cout << *PinIter << " PIN CURRENT MIN " << piniter_type << loopv << endl;
                   if (loopv > miniol) { miniol = loopv; }
                   if (loopv > minioh) { minioh = loopv; }
                   loopv_s = pintype + ".PinCurrent.Max";
                   exp_loopv = loopv_s;
                   loopv = exp_loopv.GetFloatValue();
                   cout << *PinIter << " PIN CURRENT MAX " << piniter_type << loopv << endl;
                   if (loopv < maxiol) { maxiol = loopv; }
                   if (loopv < maxioh) { maxioh = loopv; }
                   
                cout << "MIN : Vil " << minvil << " VIH " << minvih << " VREF " << minvref << endl;
                cout << "MAX : Vil " << maxvil << " VIH " << maxvih << " VREF " << maxvref << endl;
                cout << "MIN : Iol " << miniol << " IoH " << minioh << endl;
                cout << "MAX : Iol " << maxiol << " IoH " << maxioh << endl;
           
           } //else
      } // PinMLIter
    
    
    } // setmdlimitvalue true or 1
    
    if (setlimit = true) {
    minidiagvilmin.SetMeasureValue(minvil);
    minidiagvilmax.SetMeasureValue(maxvil);
    minidiagvihmin.SetMeasureValue(minvih);
    minidiagvihmax.SetMeasureValue(maxvih);
    minidiagiolmin.SetMeasureValue(miniol);
    minidiagiolmax.SetMeasureValue(maxiol);
    minidiagiohmin.SetMeasureValue(minioh);
    minidiagiohmax.SetMeasureValue(maxioh);
    minidiagvrefmin.SetMeasureValue(minvref);
    minidiagvrefmax.SetMeasureValue(maxvref);
    }
    maxsupplycomp = 0.0;
    maxv = 0.0V;
    minv = 0.0V;
    maxi = 0.0A;
    mini = 0.0A;
    
    Expression allsupplypins("TIALLSUPPLIES.Meas");
    PinML SupplyPins = allsupplypins.GetPinValue();
    
    for (PinMLIter supplyiter = SupplyPins.Begin();!supplyiter.End();++supplyiter) {
         cout << *supplyiter << " " << " limits not set! " << endl;
         AdapterPinInfo pininfo = adapter1.GetPinInfo(*supplyiter);
         PinType supplyname(pininfo.Type);
         cout << supplyname << endl;
         int num_cs = supplyname.GetNumberOfConstraints();
            for (int ii = 0; ii < num_cs; ii++) {
             StringS cs_name = supplyname.GetConstraintName(ii);
             cout << ii << " " << cs_name << endl;
                 if (ii == 0) { /* PinCurrent */
                    maxli = supplyname.GetUserConstraint(ii, PINTYPE_COL_MAX);
                    minli = supplyname.GetUserConstraint(ii, PINTYPE_COL_MIN);
                 }
                 if (ii == 1) { /* PinVoltage */
                    maxlv = supplyname.GetUserConstraint(ii, PINTYPE_COL_MAX);
                    minlv = supplyname.GetUserConstraint(ii, PINTYPE_COL_MIN);
                 }
                 
            }
         cout << "maxli " << maxli << " minli " << minli << " maxlv " << maxlv << " minlv " << minlv << endl;

/*      if (loopv > maxsupplycomp) then
        maxsupplycomp = loopv
      endif */

      if ((maxlv <= 8.0V) && (maxlv > maxv)) {
        maxv = maxlv;
      }

      if ((minlv >= -8.0V) && (minlv < minv)) {
        minv = minlv;
      }

      if ((maxli <= 5.0A) && (maxli > maxi)) {
        maxi = maxli;
      }

      if ((minli >= -5.0A) && (minli < mini)) {
        mini = minli;
      }
         
    } // for supplyiter

    cout << "After loop " << "maxi " << maxi << " mini " << mini << " maxv " << maxv << " minv " << minv << endl;

    if (minv == maxv) {
      maxv = 5.0V;
      minv = 0.0V;
    }

    if (maxi > 4.5A) {
      maxi = 4.5A;
    }
    
    if (mini < -4.5A) {
      mini = -4.5A;
    }

    if (mini == maxi) {
      maxi = 1.0A;
      mini = 0.0A;
    }

    Parameter minidiagsupplycomp("MINIDIAGSUPPLYCOMP");
    minidiagsupplycomp.SetMeasureValue(maxsupplycomp);
    Parameter minidiagsupplyminv("MINIDIAGSUPPLYMINV");
    minidiagsupplyminv.SetMeasureValue(minv);
    Parameter minidiagsupplymaxv("MINIDIAGSUPPLYMAXV");
    minidiagsupplymaxv.SetMeasureValue(maxv);
    Parameter minidiagsupplymini("MINIDIAGSUPPLYMINI");
    minidiagsupplymini.SetMeasureValue(mini);
    Parameter minidiagsupplymaxi("MINIDIAGSUPPLYMAXI");
    minidiagsupplymaxi.SetMeasureValue(maxi);
    
   return(test_result);
} // function TIDigPinMiniDiagLimits
