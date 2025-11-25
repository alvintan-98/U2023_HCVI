//-----------------------------------------------------------------------------
// TestHsioSequenceLIB.cpp
//-----------------------------------------------------------------------------


#ifndef RUNTIMEDATA_HXX
#include <RunTimeData.hxx>
#endif

#include <time.h>
#include <BaseObjSupport.h>
#include <HsioCtrl.h>

#include <unit_test/LtxUtso.h>
#include "testerbus/manager/TesterBusIf.h"


#define EPSILON 0.1

using namespace std;

bool isEUT = false;  // TestHsioLevelEUT.cpp set true because standalone EUT not supporting user defined constraint
//-----------------------------------------------------------------------------
// Support functions
//-----------------------------------------------------------------------------
namespace {

  bool isVerbose = false; // for debug verbose mode

  PinML RPin     = "RxPin5N";
  PinML TPin     = "TxPin1N";
  PinML RPinPair = "RxPin5";
  PinML TPinPair = "TxPin1";
  PinML RPinS   = "RxPin5+RxPin8";
  PinML RPinS_P = "RxPin5P+RxPin8P";
  PinML RPinS_N = "RxPin5N+RxPin8N";
  PinML TPinS   = "TxPin1+TxPin4";
  PinML TPinS_P = "TxPin1P+TxPin4P";
  PinML TPinS_N = "TxPin1N+TxPin4N";
  PinML allTPinS = "TxPin1+TxPin2+TxPin3+TxPin4";
  PinML allRPinS = "RxPin5+RxPin6+RxPin7+RxPin8";
  PinML allHsioPins   = "TxPin1+TxPin2+TxPin3+TxPin4+RxPin5+RxPin6+RxPin7+RxPin8";
  double vih_max,vil_max,vob_max,vcom_max,emphasis_max,vod_max,vref_max,equalization_max,vswing_max,
         vih_min,vil_min,vob_min,vcom_min,emphasis_min,vod_min,vref_min,equalization_min,vswing_min;

  UTL_DRIVER_MANAGER *dvrMgr = UTL_DRIVER_MANAGER::GetDriverManager();

  // return true is on simulator
  bool isSim() {
    static bool isSim = dvrMgr->isSimulator();
    return isSim;
  } // isSim()


  void testVcom(PinML& pins, PinML& pins_p, PinML& pins_n , double vcom, FloatM1D& values_p, FloatM1D& values_n, double expect_p, double expect_n, bool print )
  {
	  if (print) cout << "vcom:" << vcom << endl;
	  SERDES.SetVcom (pins, vcom);
	  SERDES.SetCommonMode(pins, SERDES_COM_MODE_ON);
	  VI.MeasureVAverage( RPinS_P, values_p, expect_p );
	  if (print) cout << "RPinS_P:Vcom_P measured(expect:" << expect_p << "):" << values_p << endl;
	  VI.MeasureVAverage( RPinS_N, values_n, expect_n );
	  if (print) cout << "RPinS_N:Vcom_N measured(expect:" << expect_n << "):" << values_n << endl;
  }
  double VwithVcom(double vDriver, double vCom)
  {
	  return (vDriver/50 + vCom/50)*50/3; // 50 is ohm of Driver, vCom(ppmu), Receiver to vterm

  }
  void testVob(PinML& pins, PinML& pins_p, PinML& pins_n , double vob, FloatM1D& values_p, FloatM1D& values_n, double expect_p, double expect_n, bool print )
  {
	  if (print) cout << "vob:" << vob << endl;
	  SERDES.SetVob (pins, vob);
	  // The next section is to turn on Diag bit to verify VOB level. It will be set back to avoid out of sync with cache
	  CHsioCtrl *HsioCtrl = CHsioCtrl::GetInstance();
	  const utl_IPinML iTPinS = UTL_GetInternalPinML(TPinS);
	  HsioCtrl->HsioWrite(STXDPCTL, iTPinS, -1, (unsigned int)0x3C000, HsioIterator::hsio_resource_grp_1, "w STXDPCTL.TPinS 0x3C000");

	  VI.MeasureVAverage( RPinS_P, values_p, expect_p );
	  if (print) cout << "RPinS_P:Vob_P measured(expect:" << expect_p << "):" << values_p << endl;
	  VI.MeasureVAverage( RPinS_N, values_n, expect_n );
	  if (print) cout << "RPinS_N:Vob_N measured(expect:" << expect_n << "):" << values_n << endl;

	  // Set thevob Diag bit back
	  HsioCtrl->HsioWrite(STXDPCTL, iTPinS, -1, (unsigned int)0x28000, HsioIterator::hsio_resource_grp_1, "w STXDPCTL.TPinS 0x3C000");

   }
   
   // ---------------------------------------------------------------------------
   TMResultM AccumulateResults(TMResultM &test_result, TMResultM new_result) 
   {
        // accumulates non-passing site results from new_result into passing sites in test_result
        SiteIter site_iter = ActiveSites.Begin();
        for(site_iter.Begin(); !site_iter.End(); ++site_iter) {
            if (test_result[site_iter.GetValue()] == TM_PASS || test_result[site_iter.GetValue()] == TM_NOTEST) {
                switch (new_result[site_iter.GetValue()]) {
                    case TM_PASS:
                    case TM_FAIL:
                    case TM_PARAM_FAIL:
                    case TM_NOTEST:
                    case TM_REPAIRABLE:
                    case TM_TIMEOUT: { test_result[site_iter.GetValue()] = new_result[site_iter.GetValue()]; break; }
                    default: { break; }
                }
            }
        }
        return test_result;
    }
} // namespace

// This must be the first test
TEST (LoadBoardCheck)
{
    if(!LTXC::Core::TesterBusIf().getSystemConfiguratorName().compare("Xseries"))
        CHECK_ABORT_FAIL_UT(UT_ValidateLoadBoard(UT_LoadBoard(974, 1075, 0, 100))); // FVLB2
}

TEST(TestConstraints)
{
    FloatS   fmin;
    FloatS   fmax;
    FloatS1D fminD(TPinS.GetNumPins());
    FloatS1D fmaxD(TPinS.GetNumPins());

    cout << endl << "=== Start of Contraints test ===" << endl << endl;

//
//  Stand alone EUT environment not supporting user constraint. So, EUT uses hardware constraint
//  HUT uses user constraint if any.
    if (isEUT) {
       vswing_max = static_cast<double>(UTL_VOID_VALUE); vswing_min = -static_cast<double>(UTL_VOID_VALUE);
       vih_max  = 1.8;  vih_min = 0.1;
       vil_max  = 1.7;  vil_min = 0.0;
       vob_max  = 1.5;  vob_min = 0.0;
       vcom_max = 3.5;  vcom_min = 0.0;
       vod_max  = 1.5;  vod_min = -1.5;
       vref_max = 1.5;  vref_min = 0.0;
       emphasis_max = 1.0;     emphasis_min = 0.0;
       equalization_max = 1.0, equalization_min = 0.0;
    }
    else {
        vswing_max = static_cast<double>(UTL_VOID_VALUE); vswing_min = -static_cast<double>(UTL_VOID_VALUE);
        vih_max  = 1.8;  vih_min = 0.1;
        vil_max  = 1.7;  vil_min = 0.0;
        vob_max  = 1.45;  vob_min = 0.05;
        vcom_max = 3.45;   vcom_min = 0.05;
        vod_max  = 1.45;   vod_min = -1.45;
        vref_max = 1.45;   vref_min = 0.05;
        emphasis_max = 1.0;     emphasis_min = 0.0;
        equalization_max = 1.0, equalization_min = 0.0;
    }

    SERDES.GetConstraints(TPin, SERDES_CONSTR_VSWING, fmax, fmin);
    CHECK_CLOSE(vswing_max, fmax, EPSILON);
    CHECK_CLOSE(vswing_min, fmin, EPSILON);
    SERDES.GetConstraints(TPin, SERDES_CONSTR_VIH, fmax, fmin);
    CHECK_CLOSE(vih_max, fmax, EPSILON);
    CHECK_CLOSE(vih_min, fmin, EPSILON);
    SERDES.GetConstraints(TPinS, SERDES_CONSTR_VIH, fmax, fmin);
    CHECK_CLOSE(vih_max, fmax, EPSILON);
    CHECK_CLOSE(vih_min, fmin, EPSILON);
    SERDES.GetConstraints(TPinS, SERDES_CONSTR_VIH, fmaxD, fminD);
    CHECK_CLOSE(vih_max, fmaxD, EPSILON);
    CHECK_CLOSE(vih_min, fminD, EPSILON);

    SERDES.GetConstraints(TPin, SERDES_CONSTR_VIL, fmax, fmin);
    CHECK_CLOSE(vil_max, fmax, EPSILON);
    CHECK_CLOSE(vil_min, fmin, EPSILON);
    SERDES.GetConstraints(TPinS, SERDES_CONSTR_VIL, fmax, fmin);
    CHECK_CLOSE(vil_max, fmax, EPSILON);
    CHECK_CLOSE(vil_min, fmin, EPSILON);
    SERDES.GetConstraints(TPinS, SERDES_CONSTR_VIL, fmaxD, fminD);
    CHECK_CLOSE(vil_max, fmaxD, EPSILON);
    CHECK_CLOSE(vil_min, fminD, EPSILON);


    SERDES.GetConstraints(TPin, SERDES_CONSTR_VOB, fmax, fmin);
    CHECK_CLOSE(vob_max, fmax, EPSILON);
    CHECK_CLOSE(vob_min, fmin, EPSILON);
    SERDES.GetConstraints(TPinS, SERDES_CONSTR_VOB, fmax, fmin);
    CHECK_CLOSE(vob_max, fmax, EPSILON);
    CHECK_CLOSE(vob_min, fmin, EPSILON);
    SERDES.GetConstraints(TPinS, SERDES_CONSTR_VOB, fmaxD, fminD);
    CHECK_CLOSE(vob_max, fmaxD, EPSILON);
    CHECK_CLOSE(vob_min, fminD, EPSILON);


    SERDES.GetConstraints(TPin, SERDES_CONSTR_VCOM, fmax, fmin);
    CHECK_CLOSE(vcom_max, fmax, EPSILON);
    CHECK_CLOSE(vcom_min, fmin, EPSILON);
    SERDES.GetConstraints(TPinS, SERDES_CONSTR_VCOM, fmax, fmin);
    CHECK_CLOSE(vcom_max, fmax, EPSILON);
    CHECK_CLOSE(vcom_min, fmin, EPSILON);
    SERDES.GetConstraints(TPinS, SERDES_CONSTR_VCOM, fmaxD, fminD);
    CHECK_CLOSE(vcom_max, fmaxD, EPSILON);
    CHECK_CLOSE(vcom_min, fminD, EPSILON);


    SERDES.GetConstraints(TPin, SERDES_CONSTR_EMPHASIS, fmax, fmin);
    CHECK_CLOSE(emphasis_max, fmax, EPSILON);
    CHECK_CLOSE(emphasis_min, fmin, EPSILON);
    SERDES.GetConstraints(TPinS, SERDES_CONSTR_EMPHASIS, fmax, fmin);
    CHECK_CLOSE(emphasis_max, fmax, EPSILON);
    CHECK_CLOSE(emphasis_min, fmin, EPSILON);
    SERDES.GetConstraints(TPinS, SERDES_CONSTR_EMPHASIS, fmaxD, fminD);
    CHECK_CLOSE(emphasis_max, fmaxD, EPSILON);
    CHECK_CLOSE(emphasis_min, fminD, EPSILON);


    SERDES.GetConstraints(RPin, SERDES_CONSTR_VOD, fmax, fmin);
    CHECK_CLOSE(vod_max, fmax, EPSILON);
    CHECK_CLOSE(vod_min, fmin, EPSILON);
    SERDES.GetConstraints(RPinS, SERDES_CONSTR_VOD, fmax, fmin);
    CHECK_CLOSE(vod_max, fmax, EPSILON);
    CHECK_CLOSE(vod_min, fmin, EPSILON);
    SERDES.GetConstraints(RPinS, SERDES_CONSTR_VOD, fmaxD, fminD);
    CHECK_CLOSE(vod_max, fmaxD, EPSILON);
    CHECK_CLOSE(vod_min, fminD, EPSILON);


    SERDES.GetConstraints(RPin, SERDES_CONSTR_VREF, fmax, fmin);
    CHECK_CLOSE(vref_max, fmax, EPSILON);
    CHECK_CLOSE(vref_min, fmin, EPSILON);
    SERDES.GetConstraints(RPinS, SERDES_CONSTR_VREF, fmax, fmin);
    CHECK_CLOSE(vref_max, fmax, EPSILON);
    CHECK_CLOSE(vref_min, fmin, EPSILON);
    SERDES.GetConstraints(RPinS, SERDES_CONSTR_VREF, fmaxD, fminD);
    CHECK_CLOSE(vref_max, fmaxD, EPSILON);
    CHECK_CLOSE(vref_min, fminD, EPSILON);


    SERDES.GetConstraints(RPin, SERDES_CONSTR_EQUALIZATION, fmax, fmin);
    CHECK_CLOSE(equalization_max, fmax, EPSILON);
    CHECK_CLOSE(equalization_min, fmin, EPSILON);
    SERDES.GetConstraints(RPinS, SERDES_CONSTR_EQUALIZATION, fmax, fmin);
    CHECK_CLOSE(equalization_max, fmax, EPSILON);
    CHECK_CLOSE(equalization_min, fmin, EPSILON);
    SERDES.GetConstraints(RPinS, SERDES_CONSTR_EQUALIZATION, fmaxD, fminD);
    CHECK_CLOSE(equalization_max, fmaxD, EPSILON);
    CHECK_CLOSE(equalization_min, fminD, EPSILON);
}

TEST(TestHsioVswing)
{
    FloatM1D fvalues(allTPinS.GetNumPins(), 0.0);
    int      size;

    if (!isSim()) return;
    cout << endl << "=== Start of TestHsioVswing test ===" << endl << endl;

    //
    //  Test Vswing
    //
    
    // Test vswing is a noop for Rx pin including cache won't get set
    SERDES.SetVswing(RPin, vswing_max);
    CHECK (SERDES.GetVswing(allHsioPins) == UTL_VOID_VALUE);

    SERDES.SetVswing(RPinS, vswing_max);
    CHECK (SERDES.GetVswing(allHsioPins) == UTL_VOID_VALUE);
    
    // Test passing Min & Max for Tx pins
    SERDES.SetVswing(TPin, vswing_max);
    CHECK (SERDES.GetVswing(TPinPair) == UTL_VOID_VALUE);
    SERDES.SetVswing(TPinS, vswing_max);
    CHECK (SERDES.GetVswing(TPinS) == UTL_VOID_VALUE);

    SERDES.SetVswing(TPin, vswing_min);
    CHECK (SERDES.GetVswing(TPinPair) == UTL_VOID_VALUE);
    SERDES.SetVswing(TPinS, vswing_min);
    CHECK (SERDES.GetVswing(TPinS) == UTL_VOID_VALUE);
}

TEST(TestHsioNegative)
{
   if (!isSim()) return;
    cout << endl << "=== Start of TestHsioNegative test ===" << endl << endl;
    SERDES.Initialize(allHsioPins); 

    // negative test: min and max vil/vih separation violate
    SERDES.SetVihVil(allHsioPins, 1.8, 0.0);
    SERDES.SetVihVil(allHsioPins, 1.5, 1.5);
    SERDES.SetVihVil(allHsioPins, 0.1, -0.1);    
    SERDES.SetVihVil(allHsioPins, 1.9, 1.3);
    SERDES.SetVihVil(allHsioPins, 0.0, -0.1);
}

TEST(TestHsioVih)
{
    FloatM1D fvalues(allTPinS.GetNumPins(), 0.0);
    int      size;

    if (!isSim()) return;
    cout << endl << "=== Start of TestHsioVih test ===" << endl << endl;
    SERDES.Initialize(allHsioPins); // Wait until fully implemented
   
    //
    //  Test Vih
    //
    //. By default VIL = 0.0, VIH = 0.1 for all pins
    // bring vih to 0.4 and vil to 0.3 to avoid min, max separation of 1.5V
    SERDES.SetVih(allTPinS, 0.4);   
    SERDES.SetVil(allTPinS, 0.3);  

    // Test vih is a noop for receiver pin including cache won't get set even with single or mult receiver pins
    SERDES.SetVih(RPin, vih_max);    // try to set single RPin to 1.8, but noop it is still 0.1
    CHECK_CLOSE(0.4, SERDES.GetVih(TPin),EPSILON);
    CHECK_CLOSE(0.1, SERDES.GetVih(RPin),EPSILON);  
    SERDES.SetVih(RPinS, vih_max);   // set vih for more than on RPins to 1.8, but noop, they are still remain 0.1
    CHECK_CLOSE(0.4, SERDES.GetVih(TPinS),EPSILON);
    CHECK_CLOSE(0.1, SERDES.GetVih(RPinS),EPSILON);

    // Test passing Min & Max: set vih for one Tpin_N, it will also program its pin pair TPin_P,Tpin_N to the same value
    SERDES.SetVih(TPin, vih_max);  
    CHECK_CLOSE( vih_max, SERDES.GetVih(TPinPair), EPSILON);
    SERDES.SetVih(TPinS, vih_max);
    CHECK_CLOSE( vih_max, SERDES.GetVih(TPinS), EPSILON);

    SERDES.SetVihVil(TPinS, vih_max-0.3, vil_min); // avoid min, max seperation 
    SERDES.SetVih(TPin, vih_min);
    CHECK_CLOSE( vih_min, SERDES.GetVih(TPinPair), EPSILON);
    SERDES.SetVih(TPinS, vih_min);
    CHECK_CLOSE( vih_min, SERDES.GetVih(TPinS), EPSILON);

    // Test single pin only update the differential pair cache
    SERDES.SetVih(TPin, vih_max - 0.5);
    CHECK_CLOSE( vih_max - 0.5, SERDES.GetVih(TPinPair), EPSILON);
    CHECK_CLOSE( 0.1, SERDES.GetVih(allRPinS), EPSILON);   // RPins is noop

    // Test multiple pin only update the corresponding cache
    SERDES.SetVih(TPinS, vih_max - 0.4);
    CHECK_CLOSE( vih_max - 0.4, SERDES.GetVih(TPinS), EPSILON);
    CHECK_CLOSE( 0.1, SERDES.GetVih(allRPinS), EPSILON);

    SERDES.SetVih(allTPinS, vih_max - 0.6);
    CHECK_CLOSE( vih_max - 0.6, SERDES.GetVih(allTPinS), EPSILON);
    CHECK_CLOSE( 0.1, SERDES.GetVih(allHsioPins - allTPinS), EPSILON);

    // Test multiple pin program FloatM1D accordingly
    size = allTPinS.GetNumPins();
    for (int i = 0; i < size; i++) {
    	// P pin and N pin share the same value
        fvalues.SetValue(i, (int)((i/2)*2+1)*0.15);
    }
    SERDES.SetVih(allTPinS,fvalues);
    CHECK_CLOSE(fvalues,SERDES.GetVih(allTPinS), EPSILON);
}

TEST(TestHsioVil)
{
    FloatM1D fvalues(allTPinS.GetNumPins(), 0.0);
    int      size;

    if (!isSim()) return;
    cout << endl << "=== Start of TestHsioVil test ===" << endl << endl;

    //
    //  Test Vil
    //
//  SERDES.Initialize(allHsioPins);  Wait until fully implemented
    SERDES.SetVihVil(allTPinS, 0.4, vil_min);   // avoid min seperation
    
    // Test vil is a noop for receiver pin including cache won't get set
    SERDES.SetVil(RPinS, vil_min + 0.2);
    CHECK_CLOSE(0.0, SERDES.GetVil(allHsioPins),EPSILON);

	SERDES.SetVil(RPin, vil_min + 0.3);
    CHECK_CLOSE(0.0, SERDES.GetVil(allHsioPins),EPSILON);

    // Test passing Min & Max
    SERDES.SetVihVil(allTPinS, vih_max, vil_min + 0.3); // avoid min vih vil separation error
    SERDES.SetVil(TPin, vih_max - 0.1);
    CHECK_CLOSE(vih_max - 0.1, SERDES.GetVil(TPinPair), EPSILON);
    SERDES.SetVil(TPinS, vih_max - 0.1);
    CHECK_CLOSE(vih_max - 0.1, SERDES.GetVil(TPinS), EPSILON);
    SERDES.SetVil(TPinS, vih_max - 0.4);
    CHECK_CLOSE(vih_max - 0.4, SERDES.GetVil(TPinS), EPSILON);
    
    SERDES.SetVih(allTPinS, vih_max - 0.3); // avoid min vih vil separation error
    SERDES.SetVil(TPin, vil_min);
    CHECK_CLOSE( vil_min, SERDES.GetVil(TPinPair), EPSILON);
    SERDES.SetVil(TPinS, vil_min);
    CHECK_CLOSE( vil_min, SERDES.GetVil(TPinS), EPSILON);

    // Test single pin only update the differential pair cache
    SERDES.SetVil(TPin, vil_min + 0.4);
    CHECK_CLOSE( vil_min + 0.4, SERDES.GetVil(TPinPair), EPSILON);
    CHECK_CLOSE( 0.0, SERDES.GetVil(allRPinS), EPSILON);

    // Test multiple pin only update the corresponding cache
    SERDES.SetVil(TPinS, vil_min + 0.4);
    CHECK_CLOSE( vil_min + 0.4, SERDES.GetVil(TPinS), EPSILON);
    CHECK_CLOSE( 0.0, SERDES.GetVil(allHsioPins - allTPinS), EPSILON);
    CHECK_CLOSE( 0.3, SERDES.GetVil(allTPinS-TPinS), EPSILON);

    SERDES.SetVil(allHsioPins, vil_min + 0.1);
    CHECK_CLOSE( vil_min + 0.1, SERDES.GetVil(allTPinS), EPSILON);
    CHECK_CLOSE( 0.0, SERDES.GetVil(allHsioPins - allTPinS), EPSILON);

    // Test multiple pin program FloatM1D accordingly
    size = allTPinS.GetNumPins();
    for (int i = 0; i < size; i++) {
    	// P pin and N pin share the same value
        fvalues.SetValue(i, (int)((i/2)*2+1)*0.1);
    }
    SERDES.SetVil(allTPinS,fvalues);
    CHECK_CLOSE(fvalues,SERDES.GetVil(allTPinS), EPSILON);
}

TEST(TestHsioVihVil)
{

    FloatM1D fvalues(allTPinS.GetNumPins(), 0.0);
    int      size;

    if (!isSim()) return;
    cout << endl << "=== Start of TestHsioVihVil test ===" << endl << endl;

    //
    //  Test VihVil
    //
    // Test vihvil is a noop for receiver pin including cache won't get set
//	SERDES.Initialize(allHsioPins);
    SERDES.SetVihVil(allHsioPins, vil_min + 0.1, vil_min);  // avoid min/max separation
    SERDES.SetVihVil(RPin, vih_max, vil_min+0.3);         // noop
    CHECK_CLOSE(0.0, SERDES.GetVil(allRPinS), EPSILON);
    CHECK_CLOSE(0.1, SERDES.GetVih(allRPinS), EPSILON);

    SERDES.SetVihVil(RPinS, vih_max, vil_min);   // no op
    CHECK_CLOSE(0.0, SERDES.GetVil(allRPinS), EPSILON);
    CHECK_CLOSE(0.1, SERDES.GetVih(allRPinS), EPSILON);

    // Test passing Min & Max on one pin, affect also pin pair
    SERDES.SetVihVil(TPin, vih_max, vil_max);
    CHECK_CLOSE( vih_max, SERDES.GetVih(TPinPair), EPSILON);
    CHECK_CLOSE( vil_max, SERDES.GetVil(TPinPair), EPSILON);
    SERDES.SetVihVil(TPinS, vih_max, vil_max);
    CHECK_CLOSE( vih_max, SERDES.GetVih(TPinS), EPSILON);
    CHECK_CLOSE( vil_max, SERDES.GetVil(TPinS), EPSILON);

    SERDES.SetVihVil(TPin, vil_min + 0.1, vil_min);
    CHECK_CLOSE( vil_min + 0.1, SERDES.GetVih(TPinPair), EPSILON);
    CHECK_CLOSE( vil_min,       SERDES.GetVil(TPinPair), EPSILON);
    SERDES.SetVihVil(TPinS, vil_min + 0.1, vil_min);
    CHECK_CLOSE( vil_min + 0.1, SERDES.GetVih(TPinS), EPSILON);
    CHECK_CLOSE( vil_min,       SERDES.GetVil(TPinS), EPSILON);

    // Test single pin only update the differential pair cache
    SERDES.SetVihVil(allHsioPins, vih_max, vil_max);
    SERDES.SetVihVil(TPin, vih_min + 0.1, vil_min);
    CHECK_CLOSE( vil_min, SERDES.GetVil(TPinPair), EPSILON);
    CHECK_CLOSE( vil_max, SERDES.GetVil(allTPinS - TPinPair), EPSILON);
    CHECK_CLOSE( vih_min + 0.1, SERDES.GetVih(TPinPair), EPSILON);
    CHECK_CLOSE( vih_max, SERDES.GetVih(allTPinS - TPinPair), EPSILON);

    // Test multiple pin only update the corresponding cache
    SERDES.SetVihVil(allTPinS, vih_max, vil_min+0.3);
    SERDES.SetVihVil(TPinS, 1.2, 0.4);
    CHECK_CLOSE( 0.4, SERDES.GetVil(TPinS), EPSILON);
    CHECK_CLOSE( vil_min+0.3, SERDES.GetVil(allTPinS - TPinS), EPSILON);
    CHECK_CLOSE( 1.2, SERDES.GetVih(TPinS), EPSILON);
    CHECK_CLOSE( vih_max, SERDES.GetVih(allTPinS - TPinS), EPSILON);

    SERDES.SetVihVil(allHsioPins, 1.2, 0.2);
    CHECK_CLOSE( 0.2, SERDES.GetVil(allTPinS), EPSILON);
    CHECK_CLOSE( 0.0, SERDES.GetVil(allHsioPins - allTPinS), EPSILON);
    CHECK_CLOSE( 1.2, SERDES.GetVih(allTPinS), EPSILON);
    CHECK_CLOSE( 0.1, SERDES.GetVih(allHsioPins - allTPinS), EPSILON);

    // Test multiple pin program FloatM1D accordingly
    size = allTPinS.GetNumPins();
    for (int i = 0; i < size; i++) {
    	// P pin and N pin share the same value
        fvalues.SetValue(i, (int)((i/2)*2+1)*0.2);
    }
    SERDES.SetVihVil(allTPinS,fvalues, fvalues - 0.1);
    CHECK_CLOSE(fvalues - 0.1, SERDES.GetVil(allTPinS), EPSILON);
    CHECK_CLOSE(fvalues,       SERDES.GetVih(allTPinS), EPSILON);
}

TEST(TestHsioVob)
{
    FloatM1D fvalues(allTPinS.GetNumPins(), 0.0);
    int      size;

    if (!isSim()) return;
    cout << endl << "=== Start of TestHsioVob test ===" << endl << endl;

    //
    //  Test Vob
    //
    // Test vob is a noop for receiver pin including cache won't get set
    //	SERDES.Initialize(allHsioPins);  Wait until fully implemented
    SERDES.SetVob(RPin, vob_max);
    CHECK_CLOSE(0.0, SERDES.GetVob(allHsioPins),EPSILON);

    SERDES.SetVob(RPinS, vob_max - 0.2);
    CHECK_CLOSE(0.0, SERDES.GetVob(allHsioPins),EPSILON);

    // Test passing Min & Max
    SERDES.SetVob(TPin, vob_max);
    CHECK_CLOSE( vob_max, SERDES.GetVob(TPinPair), EPSILON);
    SERDES.SetVob(TPinS, vob_max);
    CHECK_CLOSE( vob_max, SERDES.GetVob(TPinS), EPSILON);

    SERDES.SetVob(TPin, vob_min);
    CHECK_CLOSE( vob_min, SERDES.GetVob(TPinPair), EPSILON);
    SERDES.SetVob(TPinS, vob_min);
    CHECK_CLOSE( vob_min, SERDES.GetVob(TPinS), EPSILON);

    // Test single pin only update the differential pair cache
    SERDES.SetVob(allHsioPins, vob_min);
    SERDES.SetVob(TPin, vob_max);
    CHECK_CLOSE( vob_max, SERDES.GetVob(TPinPair), EPSILON);
    CHECK_CLOSE( vob_min, SERDES.GetVob(allTPinS - TPinPair), EPSILON);
    CHECK_CLOSE( 0.0,  SERDES.GetVob(allHsioPins - allTPinS), EPSILON);

    // Test multiple pin only update the corresponding cache
    SERDES.SetVob(allTPinS, vob_min);
    SERDES.SetVob(TPinS, vob_max - 0.1);
    CHECK_CLOSE( vob_max - 0.1, SERDES.GetVob(TPinS), EPSILON);
    CHECK_CLOSE( vob_min, SERDES.GetVob(allTPinS - TPinS), EPSILON);

    SERDES.SetVob(allHsioPins, vob_max - 0.2);
    CHECK_CLOSE( vob_max - 0.2, SERDES.GetVob(allTPinS), EPSILON);
    CHECK_CLOSE( 0.0, SERDES.GetVob(allHsioPins - allTPinS), EPSILON);

    // Test multiple pin program FloatM1D accordingly
    size = allTPinS.GetNumPins();
    for (int i = 0; i < size; i++) {
    	// P pin and N pin share the same value
        fvalues.SetValue(i, (int)((i/2)*2+1)*0.1);
    }
    SERDES.SetVob(allTPinS,fvalues);
    CHECK_CLOSE(fvalues,SERDES.GetVob(allTPinS), EPSILON);
}

TEST(TestHsioVcom)
{
    FloatM1D fvalues(allTPinS.GetNumPins(), 0.0);
    int      size;

    if (!isSim()) return;
    cout << endl << "=== Start of TestHsioVcom test ===" << endl << endl;

    //
    //  Test Vcom
    //
    SERDES.SetVcom(RPin, vcom_max);
    CHECK_CLOSE( vcom_max, SERDES.GetVcom(RPinPair), EPSILON);

    SERDES.SetVcom(RPinS, vcom_max - 0.1);
    CHECK_CLOSE( 0.0, SERDES.GetVcom(allRPinS-RPinS), EPSILON);
    CHECK_CLOSE( vcom_max-0.1, SERDES.GetVcom(RPinS), EPSILON);

    // Test passing Min & Max
    SERDES.SetVcom(TPin, vcom_max);
    CHECK_CLOSE( vcom_max, SERDES.GetVcom(TPinPair), EPSILON);
    SERDES.SetVcom(TPinS, vcom_max);
    CHECK_CLOSE( vcom_max, SERDES.GetVcom(TPinS), EPSILON);




    SERDES.SetVcom(TPin, vcom_min);
    CHECK_CLOSE( vcom_min, SERDES.GetVcom(TPinPair), EPSILON);
    SERDES.SetVcom(TPinS, vcom_min);
    CHECK_CLOSE( vcom_min, SERDES.GetVcom(TPinS), EPSILON);

    // Test single pin only update the differential pair cache
    SERDES.SetVcom(allHsioPins, vcom_min);
    SERDES.SetVcom(TPin, vcom_max);
    CHECK_CLOSE( vcom_max, SERDES.GetVcom(TPinPair), EPSILON);
    CHECK_CLOSE( vcom_min, SERDES.GetVcom(allTPinS - TPinPair), EPSILON);
    CHECK_CLOSE( 0.0, SERDES.GetVcom(allHsioPins - allTPinS), EPSILON);

    // Test multiple pin only update the corresponding cache
    SERDES.SetVcom(allHsioPins, vcom_min);
    SERDES.SetVcom(TPinS, vcom_max - 0.2);
    CHECK_CLOSE( vcom_max - 0.2, SERDES.GetVcom(TPinS), EPSILON);
    CHECK_CLOSE( vcom_min, SERDES.GetVcom(allTPinS - TPinS), EPSILON);
    CHECK_CLOSE( 0.0, SERDES.GetVcom(allHsioPins - allTPinS), EPSILON);

    SERDES.SetVcom(allHsioPins, vcom_max - 0.3);
    CHECK_CLOSE( vcom_max - 0.3, SERDES.GetVcom(allTPinS), EPSILON);
    CHECK_CLOSE( vcom_max - 0.3, SERDES.GetVcom(allHsioPins - allTPinS), EPSILON);

    // Test multiple pin program FloatM1D accordingly
    size = allTPinS.GetNumPins();
    for (int i = 0; i < size; i++) {
    	// P pin and N pin share the same value
        fvalues.SetValue(i, (int)((i/2)*2+1)*0.1);
    }
    SERDES.SetVcom(allTPinS,fvalues);
    CHECK_CLOSE(fvalues,SERDES.GetVcom(allTPinS), EPSILON);
}

TEST(TestHsioEmphasis)
{
    FloatM1D fvalues(allTPinS.GetNumPins(), 0.0);
    int      size;

    if (!isSim()) return;
    cout << endl << "=== Start of TestHsioEmphasis test ===" << endl << endl;

    //
    //  Test Emphasis
    //
    
    // Test Emphasis is a noop for receiver pin including cache won't get set
    SERDES.SetEmphasis(RPin, equalization_max);
    CHECK_CLOSE(0.0, SERDES.GetEmphasis(allHsioPins), EPSILON);

    SERDES.SetEmphasis(RPinS, equalization_max - 0.2);
    CHECK_CLOSE(0.0, SERDES.GetEmphasis(allHsioPins), EPSILON);

    // Test passing Min & Max
    SERDES.SetEmphasis(TPin, equalization_max);
    CHECK_CLOSE( equalization_max, SERDES.GetEmphasis(TPinPair), EPSILON);
    SERDES.SetEmphasis(TPinS, equalization_max);
    CHECK_CLOSE( equalization_max, SERDES.GetEmphasis(TPinS), EPSILON);

    SERDES.SetEmphasis(TPin, equalization_min);
    CHECK_CLOSE( equalization_min, SERDES.GetEmphasis(TPinPair), EPSILON);
    SERDES.SetEmphasis(TPinS, equalization_min);
    CHECK_CLOSE( equalization_min, SERDES.GetEmphasis(TPinS), EPSILON);

    // Test single pin only update the differential pair cache
    SERDES.SetEmphasis(TPin, equalization_max);
    CHECK_CLOSE( equalization_max, SERDES.GetEmphasis(TPinPair), EPSILON);
    CHECK_CLOSE( 0.0, SERDES.GetEmphasis(allHsioPins - TPinPair), EPSILON);

    // Test multiple pin only update the corresponding cache
    SERDES.SetEmphasis(TPinS, equalization_max - 0.4);
    CHECK_CLOSE( equalization_max - 0.4, SERDES.GetEmphasis(TPinS), EPSILON);
    CHECK_CLOSE( 0.0, SERDES.GetEmphasis(allHsioPins - TPinS), EPSILON);

    SERDES.SetEmphasis(allHsioPins, equalization_max - 0.3);
    CHECK_CLOSE( equalization_max - 0.3, SERDES.GetEmphasis(allTPinS), EPSILON);
    CHECK_CLOSE( 0.0, SERDES.GetEmphasis(allHsioPins - allTPinS), EPSILON);

    // Test multiple pin program FloatM1D accordingly
    size = allTPinS.GetNumPins();
    for (int i = 0; i < size; i++) {
    	// P pin and N pin share the same value
        fvalues.SetValue(i, (int)((i/2)*2+1)*0.1);
    }
    SERDES.SetEmphasis(allTPinS,fvalues);
    CHECK_CLOSE(fvalues,SERDES.GetEmphasis(allTPinS), EPSILON);
}

TEST(TestHsioVod)
{
    FloatM1D fvalues(allRPinS.GetNumPins(), 0.0);
    int      size;

    if (!isSim()) return;
    cout << endl << "=== Start of TestHsioVod test ===" << endl << endl;

    //
    //  Test Vod
    //
    // Test Vod is a noop for transmitter pin including cache won't get set
    //	SERDES.Initialize(allHsioPins);  Wait until fully implemented
    SERDES.SetVod(TPin, vod_max);
    CHECK_CLOSE(0.0, SERDES.GetVod(allHsioPins),EPSILON);

    SERDES.SetVod(TPinS, vod_max - 0.1);
    CHECK_CLOSE(0.0, SERDES.GetVod(allHsioPins),EPSILON);

    // Test passing Min & Max
    SERDES.SetVod(RPin, vod_max);
    CHECK_CLOSE( vod_max, SERDES.GetVod(RPinPair), EPSILON);
    SERDES.SetVod(RPinS, vod_max);
    CHECK_CLOSE( vod_max, SERDES.GetVod(RPinS), EPSILON);

    SERDES.SetVod(RPin, vod_min);
    CHECK_CLOSE( vod_min, SERDES.GetVod(RPinPair), EPSILON);
    SERDES.SetVod(RPinS, vod_min);
    CHECK_CLOSE( vod_min, SERDES.GetVod(RPinS), EPSILON);
    SERDES.SetVod(RPinS, 0.0);  // for the next 0.0 test

     // Test single pin only update the differential pair cache
    SERDES.SetVod(RPin, vod_max);
    CHECK_CLOSE( vod_max, SERDES.GetVod(RPinPair), EPSILON);
    CHECK_CLOSE( 0.0, SERDES.GetVod(allHsioPins - RPinPair), EPSILON);

    // Test multiple pin only update the corresponding cache
    SERDES.SetVod(RPinS, vod_max - 0.3);
    CHECK_CLOSE( vod_max - 0.3, SERDES.GetVod(RPinS), EPSILON);
    CHECK_CLOSE( 0.0, SERDES.GetVod(allHsioPins - RPinS), EPSILON);

    SERDES.SetVod(allHsioPins, vod_max - 0.5);
    CHECK_CLOSE( vod_max - 0.5, SERDES.GetVod(allRPinS), EPSILON);
    CHECK_CLOSE( 0.0, SERDES.GetVod(allHsioPins - allRPinS), EPSILON);

    // Test multiple pin program FloatM1D accordingly
    size = allRPinS.GetNumPins();
    for (int i = 0; i < size; i++) {
    	// P pin and N pin share the same value
        fvalues.SetValue(i, (int)((i/2)*2+1)*0.1);
    }
    SERDES.SetVod(allRPinS,fvalues);
    CHECK_CLOSE(fvalues,SERDES.GetVod(allRPinS), EPSILON);
}

TEST(TestHsioVref)
{
    FloatM1D fvalues(allRPinS.GetNumPins(), 0.0);
    int      size;

    if (!isSim()) return;
    cout << endl << "=== Start of TestHsioVref Test ===" << endl << endl;

    //
    //  Test Vref
    //
    // Test Vref is a noop for transmitter pin including cache won't get set
    SERDES.SetVref(TPin, vref_max);
    CHECK_CLOSE(0.0, SERDES.GetVref(allHsioPins),EPSILON);

    SERDES.SetVref(TPinS, vref_max - 0.1);
    CHECK_CLOSE(0.0, SERDES.GetVref(allHsioPins),EPSILON);

    // Test passing Min & Max
    SERDES.SetVref(RPin, vref_max);
    CHECK_CLOSE( vref_max, SERDES.GetVref(RPinPair), EPSILON);
    SERDES.SetVref(RPinS, vref_max);
    CHECK_CLOSE( vref_max, SERDES.GetVref(RPinS), EPSILON);

    SERDES.SetVref(RPin, vref_min);
    CHECK_CLOSE( vref_min, SERDES.GetVref(RPinPair), EPSILON);
    SERDES.SetVref(RPinS, vref_min);
    CHECK_CLOSE( vref_min, SERDES.GetVref(RPinS), EPSILON);

    // Test single pin only update the differential pair cache
    SERDES.SetVref(allHsioPins, vref_min);
    SERDES.SetVref(RPin, vref_max - 0.1);
    CHECK_CLOSE( vref_max - 0.1, SERDES.GetVref(RPinPair), EPSILON);
    CHECK_CLOSE( vref_min, SERDES.GetVref(allRPinS - RPinPair), EPSILON);
    CHECK_CLOSE( 0.0, SERDES.GetVref(allHsioPins - allRPinS), EPSILON);

    // Test multiple pin only update the corresponding cache
    SERDES.SetVref(allHsioPins, vref_min);
    SERDES.SetVref(RPinS, vref_max - 0.3);
    CHECK_CLOSE( vref_max - 0.3, SERDES.GetVref(RPinS), EPSILON);
    CHECK_CLOSE( vref_min, SERDES.GetVref(allRPinS - RPinS), EPSILON);
    CHECK_CLOSE( 0.0, SERDES.GetVref(allHsioPins - allRPinS), EPSILON);

    SERDES.SetVref(allHsioPins, vref_max - 0.4);
    CHECK_CLOSE( vref_max - 0.4, SERDES.GetVref(allRPinS), EPSILON);
    CHECK_CLOSE( 0.0, SERDES.GetVref(allHsioPins - allRPinS), EPSILON);

    // Test multiple pin program FloatM1D accordingly
    size = allRPinS.GetNumPins();
    for (int i = 0; i < size; i++) {
    	// P pin and N pin share the same value
        fvalues.SetValue(i, (int)((i/2)*2+1)*0.1);
    }
    SERDES.SetVref(allRPinS,fvalues);
    CHECK_CLOSE(fvalues,SERDES.GetVref(allRPinS), EPSILON);
}

TEST(TestHsioEqualization)
{
    FloatM1D fvalues(allRPinS.GetNumPins(), 0.0);
    int      size;

    if (!isSim()) return;
    cout << endl << "=== Start of TestHsioEqualization test ===" << endl << endl;

    //
    //  Test Vod
    //
    // Test Vod is a noop for transmitter pin including cache won't get set
	//	SERDES.Initialize(allHsioPins);  Wait until fully implemented
    SERDES.SetEqualization(TPin, equalization_max);
    CHECK_CLOSE(0.0, SERDES.GetEqualization(allHsioPins),EPSILON);

    SERDES.SetEqualization(TPinS, equalization_max - 0.1);
    CHECK_CLOSE(0.0, SERDES.GetEqualization(allHsioPins),EPSILON);

    // Test passing Min & Max
    SERDES.SetEqualization(RPin, equalization_max);
    CHECK_CLOSE( equalization_max, SERDES.GetEqualization(RPinPair), EPSILON);
    SERDES.SetEqualization(RPinS, equalization_max);
    CHECK_CLOSE( equalization_max, SERDES.GetEqualization(RPinS), EPSILON);

    SERDES.SetEqualization(RPin, equalization_min);
    CHECK_CLOSE( equalization_min, SERDES.GetEqualization(RPinPair), EPSILON);
    SERDES.SetEqualization(RPinS, equalization_min);
    CHECK_CLOSE( equalization_min, SERDES.GetEqualization(RPinS), EPSILON);

    // Test single pin only update the differential pair cache
    SERDES.SetEqualization(RPin, equalization_max - 0.2);
    CHECK_CLOSE( equalization_max - 0.2, SERDES.GetEqualization(RPinPair), EPSILON);
    CHECK_CLOSE( 0.0, SERDES.GetEqualization(allHsioPins - RPinPair), EPSILON);

    // Test multiple pin only update the corresponding cache
    SERDES.SetEqualization(RPinS, equalization_max - 0.3);
    CHECK_CLOSE( equalization_max - 0.3, SERDES.GetEqualization(RPinS), EPSILON);
    CHECK_CLOSE( 0.0, SERDES.GetEqualization(allHsioPins - RPinS), EPSILON);

    SERDES.SetEqualization(allHsioPins, equalization_max - 0.4);
    CHECK_CLOSE( equalization_max - 0.4, SERDES.GetEqualization(allRPinS), EPSILON);
    CHECK_CLOSE( 0.0, SERDES.GetEqualization(allHsioPins - allRPinS), EPSILON);

    // Test multiple pin program FloatM1D accordingly
    size = allRPinS.GetNumPins();
    for (int i = 0; i < size; i++) {
    	// P pin and N pin share the same value
        fvalues.SetValue(i, (int)((i/2)*2+1)*0.1);
    }
    SERDES.SetEqualization(allRPinS,fvalues);
    CHECK_CLOSE(fvalues,SERDES.GetEqualization(allRPinS), EPSILON);
}

/*** Temporarily tpo
TEST(NegativeTest)
{
    cout << endl << "=== Start of TestHsioLevelNegative test ===" << endl << endl;

    SERDES.SetVihVil(TPin,  1.0, 0.0); // init to a good values
    SERDES.SetVihVil(TPinS, 1.0, 0.0); // init to a good values
    SERDES.SetVihVil(TPin,  0.1, 1.1); // vih must > vil for hsio
    SERDES.SetVihVil(TPinS, 0.1, 1.1); // vih must > vil for hsio
    SERDES.SetVih(TPin,  1.5 + EPSILON);         // over max
    SERDES.SetVih(TPinS, 1.5 + EPSILON);         // over max
    SERDES.SetVil(TPin,  - EPSILON);             // less than min
    SERDES.SetVil(TPinS, - EPSILON);             // less than min
    SERDES.SetVihVil(TPin,  0.7, 0.6 + EPSILON); // violate min separation(0.1)
    SERDES.SetVihVil(TPinS, 0.7, 0.6 + EPSILON); // violate min separation(0.1)
    SERDES.SetVih(TPin,  0.15);                          // violate min separation(0.15 - 0.1) < 0.1
    SERDES.SetVih(TPinS, 0.15);                          // violate min separation(0.15 - 0.1) < 0.1

    SERDES.SetVob(TPin,  1.5 + EPSILON);
    SERDES.SetVob(TPinS, 1.5 + EPSILON);
    SERDES.SetVob(TPin,  0.0 - EPSILON);
    SERDES.SetVob(TPinS, 0.0 - EPSILON);

    SERDES.SetVcom(TPin,  3.5 + EPSILON);
    SERDES.SetVcom(TPinS, 3.5 + EPSILON);
    SERDES.SetVcom(TPin,  0.0 - EPSILON);
    SERDES.SetVcom(TPinS, 0.0 - EPSILON);

    SERDES.SetEmphasis(TPin,  1.0 + EPSILON);
    SERDES.SetEmphasis(TPinS, 1.0 + EPSILON);
    SERDES.SetEmphasis(TPin,  0.0 - EPSILON);
    SERDES.SetEmphasis(TPinS, 0.0 - EPSILON);

    SERDES.SetVod(RPin,   1.5 + EPSILON);
    SERDES.SetVod(RPinS,  1.5 + EPSILON);
    SERDES.SetVod(RPin,  -1.5 - EPSILON);
    SERDES.SetVod(RPinS, -1.5 - EPSILON);

    SERDES.SetVref(RPin,  1.5 + EPSILON);
    SERDES.SetVref(RPinS, 1.5 + EPSILON);
    SERDES.SetVref(RPin,  0.0 - EPSILON);
    SERDES.SetVref(RPinS, 0.0 - EPSILON);

    SERDES.SetEqualization(RPin,  1.0 + EPSILON);
    SERDES.SetEqualization(RPinS, 1.0 + EPSILON);
    SERDES.SetEqualization(RPin,  0.0 - EPSILON);
    SERDES.SetEqualization(RPinS, 0.0 - EPSILON);
}
***/

TEST(TestOnHardware)
{
    CHsioCtrl *HsioCtrl = CHsioCtrl::GetInstance();
    bool doTrace = false;

    if (isSim()) return;
    cout << endl << "=== Start of TestOnHardware test ===" << endl << endl;

    //Without the following call, we need to use BringUp Tool to set SDU DUT_SITE bit
    CHsioCtrl::HsioWrite(BPEST, UTL_GetInternalPinML(allHsioPins), -1, (unsigned int) 0x3000, HsioIterator::hsio_resource_grp_32, "w BPEST.%d 0x3000");
    //
    //  Test Vih, Vil with Rcvr ppmu voltage measurement.------------------------------------------------------
    //  Recr is DC coupled with 50 ohm termination to GND.
    //
    double vih = 1.0;
    double vil = 0.2;
    //system ("shmem +C30 bits -h ev_hsio_debug 0xffffffff"); // ??? debug

    SERDES.SetVihVil (TPinS, vih, vil);
    //SERDES.SetVob (TPinS, 0.05); 
    SERDES.SetVcom (TPinS, 0.05);
    SERDES.SetVref(RPinS, 0.05); 
    SERDES.Connect (TPinS+RPinS, SERDES_DCL_TO_DUT);

    int numPins = RPinS_P.GetNumPins();
    FloatM1D simVolts(numPins, -999.99);
    FloatM1D simAmps(numPins, -999.99);
    FloatM1D values(numPins, -9900.99);
    FloatM1D values_p(numPins, -9900.99);
    FloatM1D values_n(numPins, -9900.99); // P and N with same numPins

    VI.Initialize(RPinS);
    VI.ClearMeasurements( RPinS );

    //  Measure the Transmiter directly
    VI.SetMeasureSamples( TPinS, 3);
    VI.SetMeasureDelay( TPinS, 1.0e-3);
    VI.SetMeasureVRange( TPinS, 3.5);

    //for debugging
    //VI.Connect ( TPinS, VI_TO_DUT, VI_MODE_VM );
    //VI.MeasureVAverage( TPinS_P, values, simVolts );
    //cout << "TPinS_P measured:" << values << endl;
    //VI.MeasureVAverage( TPinS_N, values, simVolts );
    //cout << "TPinS_N measured:" << values << endl;
    //End of Trnasmitter ppmu

    VI.Connect ( RPinS, VI_TO_DUT, VI_MODE_VM );

    //system ("shmem +C30 bits -h ev_hsio_debug 0"); // ??? debug
    //-----------------------------------------------------------------------------------------
    // Test Vob-----------------------------------------------------------------------------------------------------
    //    Rcvrs are 50hm terminated. Vob use trasmitter diag bit to test the levels are setup correctly
    //    So, Rcvr's ppmu should measured the Vob / 2
    // This test should be placed as the first test because this test manuplate OOB_DIAG bit directly
    // that interfer with DRV_MODE_LOW.

    //system ("shmem +C30 bits -h ev_hsio_debug 0xffffffff");

    cout << "vob test" << endl;
    SERDES.SetDriveMode(TPinS, SERDES_DRV_MODE_PAT); // vob only used with DRV_MODE_PAT. Otherwise, leftover state DRV_MODE_LOW causes fail at 2nd run
    double vob = 1.1;
    testVob(TPinS, RPinS_P, RPinS_N, vob, values_p, values_n, vob/2, vob/2, doTrace);
    simVolts = vob / 2 ;
    CHECK_CLOSE(simVolts, values_p, EPSILON);
    simVolts = vob / 2 ;
    CHECK_CLOSE(simVolts, values_n, EPSILON);

    vob = 0.8;
    testVob(TPinS, RPinS_P, RPinS_N, vob, values_p, values_n, vob/2, vob/2, doTrace);
    simVolts = vob / 2 ;
    CHECK_CLOSE(simVolts, values_p, EPSILON);
    simVolts = vob / 2 ;
    CHECK_CLOSE(simVolts, values_n, EPSILON);

    vob = 0.05;
    testVob(TPinS, RPinS_P, RPinS_N, vob, values_p, values_n, vob/2, vob/2, doTrace);
    simVolts = vob / 2 ;
    CHECK_CLOSE(simVolts, values_p, EPSILON);
    simVolts = vob / 2 ;
    CHECK_CLOSE(simVolts, values_n, EPSILON);

	/*** Note:  stop working ~1.1V????????  Need Diag group's help
    vob = 1.45;
	testVob(TPinS, RPinS_P, RPinS_N, vob, values_p, values_n, vob/2, vob/2, doTrace);
	simVolts = vob / 2 ;
	CHECK_CLOSE(simVolts, values_p, EPSILON);
	simVolts = vob / 2 ;
	CHECK_CLOSE(simVolts, values_n, EPSILON);
    ***/


    //-----------------------------------------------------------------------------------------

    SERDES.SetDriveMode(TPinS, SERDES_DRV_MODE_LOW);

    cout << "vih/vil test" << endl;
    simVolts = vil / 2;           // divider
    VI.MeasureVAverage( RPinS_P, values, simVolts );
    CHECK_CLOSE(simVolts, values, EPSILON);
    simVolts = vih /2 ;
    VI.MeasureVAverage( RPinS_N, values, simVolts );
    CHECK_CLOSE(simVolts, values, EPSILON);
    //dumpReg("After VihVil Dump TPinS:", TPinS); //???
    //dumpReg("After VihVil Dump RPinS:", RPinS); //???

    // Test Vcom-----------------------------------------------------------------------------------------------------
    //    Rcvrs are 50hm terminated. Vcom is from Transmitter's pmuFV.
    //    So, Rcvr's ppmu should measured the voltage calculated in local function VwithVcom(...)
    cout << "vcom test" << endl;
    double vcom = 0.2;
    testVcom(TPinS, RPinS_P, RPinS_N, vcom, values_p, values_n, VwithVcom(vih,vcom), VwithVcom(vil, vcom), doTrace);
    simVolts = VwithVcom(vil, vcom) ;
    CHECK_CLOSE(simVolts, values_p, EPSILON);
    simVolts = VwithVcom(vih, vcom) ;
    CHECK_CLOSE(simVolts, values_n, EPSILON);

    vcom = 0.5;
    testVcom(TPinS, RPinS_P, RPinS_N, vcom, values_p, values_n, VwithVcom(vih,vcom), VwithVcom(vil, vcom), doTrace);
    simVolts = VwithVcom(vil, vcom) ;
    CHECK_CLOSE(simVolts, values_p, EPSILON);
    simVolts = VwithVcom(vih, vcom) ;
    CHECK_CLOSE(simVolts, values_n, EPSILON);

    vcom = 0.8;
    testVcom(TPinS, RPinS_P, RPinS_N, vcom, values_p, values_n, VwithVcom(vih,vcom), VwithVcom(vil, vcom), doTrace);
    simVolts = VwithVcom(vil, vcom) ;
    CHECK_CLOSE(simVolts, values_p, EPSILON);
    simVolts = VwithVcom(vih, vcom) ;
    CHECK_CLOSE(simVolts, values_n, EPSILON);

    vcom = 1.2;
    testVcom(TPinS, RPinS_P, RPinS_N, vcom, values_p, values_n, VwithVcom(vih,vcom), VwithVcom(vil, vcom), doTrace);
    simVolts = VwithVcom(vil, vcom) ;
    CHECK_CLOSE(simVolts, values_p, EPSILON);
    simVolts = VwithVcom(vih, vcom) ;
    CHECK_CLOSE(simVolts, values_n, EPSILON);

    vcom = 1.5;
    testVcom(TPinS, RPinS_P, RPinS_N, vcom, values_p, values_n, VwithVcom(vih,vcom), VwithVcom(vil, vcom), doTrace);
    simVolts = VwithVcom(vil, vcom) ;
    CHECK_CLOSE(simVolts, values_p, EPSILON);
    simVolts = VwithVcom(vih, vcom) ;
    CHECK_CLOSE(simVolts, values_n, EPSILON);
    /**?? Note: When Vcom around 1.8V. Either P or N Driver may be saturated. delta is over 40mV
          This differnt from the ac coupling usage model, so it is OK.
    vcom = 1.8;
    testVcom(TPinS, RPinS_P, RPinS_N, vcom, values_p, values_n, VwithVcom(vih,vcom), VwithVcom(vil, vcom), doTrace);
    simVolts = VwithVcom(vil, vcom) ;
    CHECK_CLOSE(simVolts, values_p, EPSILON);
    simVolts = VwithVcom(vih, vcom) ;
    CHECK_CLOSE(simVolts, values_n, EPSILON);
    vob = 0.8;
    testVob(TPinS, RPinS_P, RPinS_N, vob, values_p, values_n, vob/2, vob/2, doTrace);
    simVolts = vob / 2 ;
    CHECK_CLOSE(simVolts, values_p, EPSILON);
    simVolts = vob / 2 ;
    CHECK_CLOSE(simVolts, values_n, EPSILON);
    **/
    SERDES.SetCommonMode(TPinS, SERDES_COM_MODE_OFF);
    // VI.Disconnect(TPinS);  // make sure ppmuFV(vcom) of Transmitter pin out of the way

    // Make sure we are back to normal mode vih/vil test still passing
    simVolts = vil / 2;           // divider
    VI.MeasureVAverage( RPinS_P, values, simVolts );
    CHECK_CLOSE(simVolts, values, EPSILON);
    simVolts = vih /2 ;
    VI.MeasureVAverage( RPinS_N, values, simVolts );
    CHECK_CLOSE(simVolts, values, EPSILON);

    // Test Vref-----------------------------------------------------------------------------------------------------
    //    Reciver is 50hm terminated to Vref. transmitter driver voltage has 50ohm output impedance
    //    PPMU voltage measurement is the mid-point voltage
    cout << "vref test" << endl;
    for ( double vref = vref_min; vref < vref_max; vref = vref + 0.3)
    {
        //cout << "vref:" << vref << "  vil:" <<  vil << "  vih:" << vih  << endl;

        //system ("shmem +C30 bits -h ev_hsio_debug 0xffffffff"); // ??? debug
    	SERDES.SetVref(RPinS_P + RPinS_N, vref);
        //system ("shmem +C30 bits -h ev_hsio_debug 0"); // ??? debug

	simVolts = (vref - vil)/2 + vil;
	VI.MeasureVAverage(RPinS_P, values, simVolts);
	//cout <<  "Measured P: " << values << endl;
	CHECK_CLOSE(simVolts, values, EPSILON);

	simVolts = (vref - vih)/2 + vih;
	VI.MeasureVAverage(RPinS_N, values, simVolts);
	//cout <<  "Measured N: " << values << endl;
	CHECK_CLOSE(simVolts, values, EPSILON);
    }

    // Test Emphasis--------------------------------------------------------------------------------------------
    //    Verify the hardware register values
    cout << "emphasis test" << endl;
    for (double empha = emphasis_min; empha <= emphasis_max; empha = empha + 0.2)
    {
        IntM1D intReadData(TPinS.GetNumPins());
        SERDES.SetEmphasis(TPinS, empha);

        HsioCtrl->HsioRead(LOTXPRPKSD, TPinS, intReadData);
        CHECK_CLOSE((int)(empha*31), intReadData, 1);

        HsioCtrl->HsioRead(LOTXPRPKSI, TPinS, intReadData);
        CHECK_CLOSE((int)(empha*31), intReadData, 1);

    }

    // Test Equalization----------------------------------------------------------------------------------------
    //    Verify the hardware register values
    cout << "equalization test" << endl;
    for (double equal = equalization_min; equal <= equalization_max; equal = equal + 0.25)
    {
        IntM1D intReadData(RPinS.GetNumPins());
        int    reg_data = 0;

        SERDES.SetEqualization(RPinS, equal);
        reg_data = (int) (equal / 0.25);
        if (reg_data >= 4) reg_data = 3;
        HsioCtrl->HsioRead(LORXEQHYS, TPinS, intReadData);
        intReadData = intReadData & 3;
        CHECK_EQUAL(reg_data, intReadData);
    }
}

TEST(TestLevelObject)
{
	cout << endl << "=== Start of TestHsioLevelObject test ===" << endl << endl;

	{ 
		UnitTestSetupObjects setupObject("hsio_levels1");CHECK(setupObject.Valid());

	UTL::Levels lv = "hsio_levels1";
	CHECK(lv.Valid());
	CHECK_EQUAL(SERDES_COLUMN,lv.GetColumnType(0));
	CHECK_EQUAL(0,lv.FindColumn(StringS("lv_norm1")));
	LevelsSerdesInfo lSerdesInfo = lv.GetSerdesInfo(0);
	CHECK_EQUAL(StringS("lv_norm1"), lSerdesInfo.Name);
	CHECK_CLOSE(0.2, lSerdesInfo.Vil, EPSILON);
	CHECK_CLOSE(0.2, SERDES.GetVil(allTPinS),EPSILON);


	CHECK_CLOSE(1.2, lSerdesInfo.Vih, EPSILON);
	CHECK_CLOSE(1.2, SERDES.GetVih(allTPinS),EPSILON);

	CHECK_CLOSE(0.8, lSerdesInfo.Vob, EPSILON);
	CHECK_CLOSE(0.8, SERDES.GetVob(allTPinS),EPSILON);

	CHECK_CLOSE(0.5, lSerdesInfo.Vcom, EPSILON);
	CHECK_CLOSE(0.5, SERDES.GetVcom(allTPinS),EPSILON);

	CHECK_CLOSE(0.45, lSerdesInfo.Emphasis, EPSILON);
	CHECK_CLOSE(0.45, SERDES.GetEmphasis(allTPinS),EPSILON);


	CHECK_CLOSE(0.4, lSerdesInfo.Vod, EPSILON);
	CHECK_CLOSE(0.4, SERDES.GetVod(allRPinS),EPSILON);

	CHECK_CLOSE(0.3, lSerdesInfo.Vref, EPSILON);
	CHECK_CLOSE(0.3, SERDES.GetVref(allRPinS),EPSILON);

	CHECK_CLOSE(0.9, lSerdesInfo.Equalization, EPSILON);
	CHECK_CLOSE(0.9, SERDES.GetEqualization(allRPinS),EPSILON);

	CHECK_EQUAL(PinML("AllSerdesPins"),lSerdesInfo.Pins);
	}


	{
		UnitTestSetupObjects setupObject("hsio_levels2");CHECK(setupObject.Valid());

	UTL::Levels lv = "hsio_levels2";
	CHECK(lv.Valid());
	CHECK_EQUAL(SERDES_COLUMN,lv.GetColumnType(0));
	CHECK_EQUAL(0,lv.FindColumn(StringS("lv_norm2")));
	LevelsSerdesInfo lSerdesInfo = lv.GetSerdesInfo(0);
	CHECK_EQUAL(StringS("lv_norm2"), lSerdesInfo.Name);

	CHECK_CLOSE(0.1, lSerdesInfo.Vil, EPSILON);
	CHECK_CLOSE(0.1, SERDES.GetVil(TPin),EPSILON);

	CHECK_CLOSE(0.7, lSerdesInfo.Vob, EPSILON);
	CHECK_CLOSE(0.7, SERDES.GetVob(TPin),EPSILON);

	CHECK_CLOSE(0.8, lSerdesInfo.Emphasis, EPSILON);
	CHECK_CLOSE(0.8, SERDES.GetEmphasis(TPin),EPSILON);

	CHECK_EQUAL(PinML("TxPin1"),lSerdesInfo.Pins);
	}


	{
		UnitTestSetupObjects setupObject("hsio_levels3");CHECK(setupObject.Valid());

	UTL::Levels lv = "hsio_levels3";
	CHECK(lv.Valid());
	CHECK_EQUAL(SERDES_COLUMN,lv.GetColumnType(0));
	CHECK_EQUAL(0,lv.FindColumn(StringS("lv_norm3")));
	LevelsSerdesInfo lSerdesInfo = lv.GetSerdesInfo(0);
	CHECK_EQUAL(StringS("lv_norm3"), lSerdesInfo.Name);
	CHECK_CLOSE(1.4, lSerdesInfo.Vih, EPSILON);
	CHECK_CLOSE(1.4, SERDES.GetVih(allTPinS),EPSILON);
	CHECK_CLOSE(0.5, lSerdesInfo.Equalization, EPSILON);
	CHECK_CLOSE(0.5, SERDES.GetEqualization(allRPinS),EPSILON);
	CHECK_EQUAL(PinML("AllSerdesPins"),lSerdesInfo.Pins);
	}
}


TEST(HsioLevelStaticPpmu)
{
    cout << endl << "=== Start of TestHsioLevelsStaticPpmu  ===" << endl << endl;
    PinML allTxPinP("TxPin1P+TxPin2P+TxPin3P+TxPin4P");
    PinML allTxPinN("TxPin1N+TxPin2N+TxPin3N+TxPin4N");
    PinML allRxPinP("RxPin5P+RxPin6P+RxPin7P+RxPin8P");
    PinML allRxPinN("RxPin5N+RxPin6N+RxPin7N+RxPin8N");
    
    PinML ForcePins(allTxPinP+allTxPinN);
    PinML TestPins(allRxPinP+allRxPinN);
    FloatM ResolutionValue(0.1);  
    {
        FloatM BeginValue(0.0), EndValue(1.71), ResolutionValue(0.1);  // VIL limit
        TMResultM test_result = TM_PASS;
        TMResultM local_result = TM_PASS;
        
        PinML AllSerdesPins;
        AllSerdesPins += ForcePins;
        AllSerdesPins += TestPins;
                    
        VI.Initialize(AllSerdesPins);
        RunTime.Breakpoint ("after VI.Initialize", "after VI.Initialize");
     
        SERDES.Initialize(AllSerdesPins);
        RunTime.Breakpoint ("after SERDES.Initialize", "after SERDES.Initialize");
     
        VI.Disconnect(AllSerdesPins);
        RunTime.Breakpoint ("after VI.Disconnect", "after VI.Disconnect");
        FloatM vih, vil;
        
        VI.SetMeasureMethod(MEASURE_PARALLEL);
        VI.SetMeasureVRange(TestPins, 3.5);
        VI.SetMeasureDelay(TestPins, 200e-6);
        VI.SetMeasureSamples(TestPins, 16);
        SERDES.Connect (ForcePins, SERDES_DCL_TO_DUT);
        std::cout << "    1. Fixed max_vih, varies vil" << std::endl;
        for (int testLoop = 0; testLoop < 2; ++testLoop) { // test = 0, keep Vih the same, varies vol, test = 1, varies vih, and keep vil the same
            for(int i=0; i < ForcePins.GetNumPins(); i++) {
                //set forcePins_TxP drive mode to LOW, and forcePins_TxN to HIGH when vih = 1.8 varies vil, measure RxP = 1.8, and RxN = vil 
                //set forcePins_TxP drive mode to HIGH, and forcePins_TxN to LOW when vih = varies and vil = 0.0, measure RxP = 0.0, RxN = vih                
                if (ForcePins[i].GetName().RFind("P") > 2) 
                    SERDES.SetDriveMode (ForcePins[i], ((!testLoop)?SERDES_DRV_MODE::SERDES_DRV_MODE_LOW:SERDES_DRV_MODE::SERDES_DRV_MODE_HIGH));
                else 
                    SERDES.SetDriveMode (ForcePins[i], ((!testLoop)?SERDES_DRV_MODE::SERDES_DRV_MODE_HIGH:SERDES_DRV_MODE::SERDES_DRV_MODE_LOW));              
            }
            if (testLoop == 1) {  // update limit for VIH
                std::cout << "    2. Fix_min vil, varies vih" << std::endl;
                BeginValue = 0.1;
                EndValue = 1.81;
            }
            FloatM1D MeasureResults;
            
            for( FloatM value = BeginValue; value <= EndValue; value += ResolutionValue) { 
                if ( !testLoop ) { 
                    vih = 1.8; 
                    if (vih - value > 1.5 + 0.000001) 
                        continue;
                    vil = value;                   
                    SERDES.SetVihVil (ForcePins, 1.8, value);   // Vih 1.8V, Vil = 0.3V ~ 1.7V
                    //std::cout << "vih = " << vih << " vil == " << vil << " " << std::endl;
                    
                } else { 
                    vih = value; 
                    vil = 0.0; 
                    if (vih - vil > 1.5 + 0.000001)
                        continue;
                    SERDES.SetVihVil (ForcePins, value, 0.0);  // Vih = 0.1V ~ 1.5V, Vil = 0.0V
                    //std::cout << "vil = " << vil << " vih == " << vih << " " << std::endl;
                }
                FloatM1D simResult(TestPins.GetNumPins(), value);

                for (int i = 0; i < TestPins.GetNumPins(); ++i) {
                    if (TestPins[i].GetName().RFind("P") > 2) 
                        simResult.SetValue(i, (!testLoop) ? 1.8 : 0.0);
                }
                VI.Connect(TestPins, VI_TO_DUT, VI_MODE_VM);        
                VI.MeasureVAverage(TestPins, MeasureResults, simResult);
                CHECK_CLOSE(simResult, MeasureResults, 0.09);
                FloatM1D LowLimit = simResult - 90-3;   // +/-90mV
                FloatM1D HighLimit = simResult + 90-3;
                local_result = DLOG.Value(ForcePins, MeasureResults, LowLimit, HighLimit, "V",
                                RunTime.GetActiveTest().GetName()+","+simResult[ActiveSites.Begin().GetValue()]+",VI"+","+"PARALLEL",
                                UTL_VOID, UTL_VOID, UTL_VOID, ER_DONT_CARE);
                test_result = AccumulateResults(test_result, local_result);                         
                VI.Disconnect(TestPins);                         

           }
        }
        SERDES.SetVihVil (ForcePins, 1.1, 0.3);
        SERDES.SetDriveMode (ForcePins, SERDES_DRV_MODE_PAT); 
        SERDES.Disconnect(ForcePins, SERDES_DCL_TO_DUT);
    }   
     
    {
        TMResultM test_result = TM_PASS;
        TMResultM local_result = TM_PASS;
        
        PinML AllSerdesPins;
        AllSerdesPins += ForcePins;
        AllSerdesPins += TestPins;
        
        VI.Initialize(AllSerdesPins);
        RunTime.Breakpoint ("after VI.Initialize", "after VI.Initialize");
     
        SERDES.Initialize(AllSerdesPins);
        
        RunTime.Breakpoint ("after SERDES.Initialize", "after SERDES.Initialize");     
        VI.Disconnect(AllSerdesPins);
        
        RunTime.Breakpoint ("after VI.Disconnect", "after VI.Disconnect");
        FloatM vih, vil;
        cout << "    3. For each Vih value, loop Vil from Vih - 0.1 to at most 1.7V" << endl;    
        SERDES.Connect (ForcePins, SERDES_DCL_TO_DUT);               
        
        for(int i=0; i < ForcePins.GetNumPins(); i++) {
            if (ForcePins[i].GetName().RFind("P") > 2) 
                SERDES.SetDriveMode (ForcePins[i], SERDES_DRV_MODE::SERDES_DRV_MODE_LOW);
            else 
                SERDES.SetDriveMode (ForcePins[i], SERDES_DRV_MODE::SERDES_DRV_MODE_HIGH);
        }
        for (vih = 0.1; vih < 1.81; vih += ResolutionValue) { // for each Vih, varies vil from 0.0 to 1.7
            //std::cout << std::endl;
            for( vil = 0.0; vil < 1.71 && (vih - vil <= 1.5 + 0.000001) && vih > vil; vil += ResolutionValue) {
                if (vih == vil) continue;
                SERDES.SetVihVil (ForcePins, vih, vil);   
                //std::cout << "vih = " << vih << " vil == " << vil << " " << std::endl; 
         
                VI.Connect(TestPins, VI_TO_DUT, VI_MODE_VM);                
                FloatM1D MeasureResults;
                FloatM1D simResult(TestPins.GetNumPins(), vil);
                for (int i = 0; i < TestPins.GetNumPins(); ++i) {
                    if (TestPins[i].GetName().RFind("P") > 2) 
                        simResult.SetValue(i, vih);
                }                
                VI.MeasureVAverage(TestPins, MeasureResults, simResult);
                CHECK_CLOSE(simResult, MeasureResults, 0.09);
                FloatM1D LowLimit = simResult - 90-3;   // +/-90mV
                FloatM1D HighLimit = simResult + 90-3;
                local_result = DLOG.Value(ForcePins, MeasureResults, LowLimit, HighLimit, "V",
                                RunTime.GetActiveTest().GetName()+","+simResult[ActiveSites.Begin().GetValue()]+",VI"+","+"PARALLEL",
                                UTL_VOID, UTL_VOID, UTL_VOID, ER_DONT_CARE);
                test_result = AccumulateResults(test_result, local_result);                         
                
                VI.Disconnect(TestPins);                                          
            }            
        }
        cout << "    4. For each Vil value, loop Vih from Vil + 0.1 to at most 1.8V" << endl;    
        for(int i=0; i < ForcePins.GetNumPins(); i++) {
            if (ForcePins[i].GetName().RFind("P") > 2)
                SERDES.SetDriveMode (ForcePins[i], SERDES_DRV_MODE::SERDES_DRV_MODE_HIGH);
            else 
                SERDES.SetDriveMode (ForcePins[i], SERDES_DRV_MODE::SERDES_DRV_MODE_LOW);
        }
       
        for (vil = 0.0; vil < 1.71; vil += ResolutionValue) { // for each Vil, varies vih form 0.1 to 1.8
            //std::cout << std::endl;
            for( vih = vil + 0.1; vih < 1.81 && (vih - vil <= 1.5 + 0.000001) && vih > vil; vih += ResolutionValue) {
                if (vih <= vil) vih += ResolutionValue; 
                SERDES.SetVihVil (ForcePins, vih, vil);   
                //std::cout << "vil = " << vil << " vih = " << vih << " " << std::endl;          
                VI.Connect(TestPins, VI_TO_DUT, VI_MODE_VM);
                FloatM1D MeasureResults;
                FloatM1D simResult(TestPins.GetNumPins(), vih);
                for (int i = 0; i < TestPins.GetNumPins(); ++i) {
                    if (TestPins[i].GetName().RFind("P") > 2) 
                        simResult.SetValue(i, vil);
                }                
                VI.MeasureVAverage(TestPins, MeasureResults, simResult);
                CHECK_CLOSE(simResult, MeasureResults, 0.09);            
                FloatM1D LowLimit = simResult - 90-3;  // +/-90mV
                FloatM1D HighLimit = simResult + 90-3;
                local_result = DLOG.Value(ForcePins, MeasureResults, LowLimit, HighLimit, "V",
                                RunTime.GetActiveTest().GetName()+","+simResult[ActiveSites.Begin().GetValue()]+",VI"+","+"PARALLEL",
                                UTL_VOID, UTL_VOID, UTL_VOID, ER_DONT_CARE);
                test_result = AccumulateResults(test_result, local_result);                         
                VI.Disconnect(TestPins);
            }            
        }

        SERDES.SetVihVil (ForcePins, 1.1, 0.3);
        SERDES.SetDriveMode (ForcePins, SERDES_DRV_MODE_PAT); 
        SERDES.Disconnect (ForcePins, SERDES_DCL_TO_DUT);
        
    }   
    
}
