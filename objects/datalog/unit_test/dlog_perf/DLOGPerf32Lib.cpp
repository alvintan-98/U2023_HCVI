#include <Unison.h>
#include <stdio.h>
#include <string.h>
#include <RunTimeData.hxx>
#include <dlfcn.h>
#include <UTL_ModelInterface.h>
#include <unit_test/LtxSutMacros.h>
#include "/user/tools/linux/Development/valgrind/v3.8.1/3.10.0/include/valgrind/callgrind.h"

using namespace std;


static StringS GetSitesDisplay(const BoolM &status, int max_len = 30)
{
    StringS ret_str;
    SITE last_site = NO_SITES, start_group = NO_SITES;
    for (SiteIter s1 = ActiveSites.Begin(); !s1.End(); ++s1) {
        SITE site = *s1;
        if (status[site] == false) {
            if (last_site == (site - 1)) {
                if (start_group == NO_SITES) {
                    ret_str += "..";
                    start_group = last_site;
                }
            }
            else {
                if (start_group != NO_SITES) {
                    ret_str += IntS((int)last_site).GetText();
                    start_group = NO_SITES;
                    if (ret_str.Length() > max_len) {
                        ret_str += "...";
                        return ret_str;
                    }
                }
                if (last_site != NO_SITES)
                    ret_str += ",";
                ret_str += IntS((int)site).GetText();
                last_site = site;
                if (ret_str.Length() > max_len) {
                    ret_str += "...";
                    return ret_str;
                }
            }
        }
    }
    return ret_str;
}

void SetDatalogEnables(int enable)
{
    TestProg.SetDatalogFilter(1, enable & 1 ? DATALOG_FILTER_ON : DATALOG_FILTER_OFF);
    TestProg.SetDatalogFilter(2, enable & 2 ? DATALOG_FILTER_ON : DATALOG_FILTER_OFF);
    TestProg.SetDatalogFilter(3, enable & 4 ? DATALOG_FILTER_ON : DATALOG_FILTER_OFF);
}

void ClearDatalogFiles()
{
    system("rm -f /tmp/DMDxMultisitePUT.*");
}

TMResultM Connection_GX1(const PinML &pins, const BoolS &connect)
{
    if (connect) {
        DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT);
    }
    else {
        DIGITAL.Disconnect(pins, DIGITAL_DCL_TO_DUT);
    }

    return TM_PASS;
}

TMResultM Connection_HDVI(const PinML &pins, const PinML &pins1, const BoolS &connect)
{
    if (connect) {
        {
            VI.Connect(pins, VI_TO_DUT, VI_MODE_REMOTE);
            VI.Gate(pins, VI_GATE_ON);
	}
        {
            VI.Connect(pins1, VI_TO_DUT, VI_MODE_REMOTE);
            VI.Gate(pins1, VI_GATE_ON);
        }
    }
    else {
        {
            VI.Gate(pins, VI_GATE_OFF_LOZ); 
            VI.Disconnect(pins);
	}
        {
            VI.Gate(pins1, VI_GATE_OFF_LOZ); 
            VI.Disconnect(pins1);
	}
    }
    TIME.Wait(2ms);

    return TM_PASS;
}

TMResultM Continuity_GX1(const PinML &in_pins, const PinML &out_pins)
{
    StringS BlockName = RunTime.GetActiveTestBlockName();
    
    int num_in_pins = in_pins.GetNumPins();
    int num_out_pins = out_pins.GetNumPins();
    // Do parameter checking
    if (num_in_pins != num_out_pins) {
        cout << "Error in Continuity_GX1. Number of in_pins (" << num_in_pins << ") not equal to number of out_pins (" << num_out_pins << "). Test will FAIL!" << endl;
        return TM_FAIL;
    }
    if (num_in_pins == 0) {
        cout << "Error in Continuity_GX1. Empty pin groups passed in. Test will FAIL!" << endl;
        return TM_FAIL;
    }
    DIGITAL.SetDriveMode(out_pins, DIGITAL_DRV_MODE_OFF);
    DIGITAL.SetDriveMode(in_pins, DIGITAL_DRV_MODE_LOW);
    TM_RESULT res = TM_PASS;
    DigitalCmpStateM ret_state;
    for (int pi = 0; pi < num_in_pins; ++pi) {
        DIGITAL.SetDriveMode(in_pins[pi], DIGITAL_DRV_MODE_HIGH);
        DIGITAL.ReadCompareState(out_pins[pi], ret_state, DIGITAL_CMP_STATE_HIGH);
        if (ret_state != DIGITAL_CMP_STATE_HIGH) {
            cout << "Continuity_GX1 failed connection test for pin " << in_pins[pi] << " to pin " << out_pins[pi] << " for sites \"" << GetSitesDisplay(ret_state.Equal(DIGITAL_CMP_STATE_HIGH)) << "\". Test will Fail!" << endl;
            res = TM_FAIL;
        }
        DIGITAL.SetDriveMode(in_pins[pi], DIGITAL_DRV_MODE_LOW);
    }
    return res;
}

TMResultM Continuity_GX1_Ppmu(const PinML &in_pins, const PinML &out_pins)
{
    TM_RESULT res = TM_PASS;
    StringS BlockName = RunTime.GetActiveTestBlockName();
    int num_in_pins = 1;
    int num_out_pins = 1;
    
    {
        num_in_pins = in_pins.GetNumPins();
        num_out_pins = out_pins.GetNumPins();
        if (num_in_pins != num_out_pins) {
            cout << "Error in Continuity_GX1. Number of in_pins (" << num_in_pins << ") not equal to number of out_pins (" << num_out_pins << "). Test will FAIL!" << endl;
            return TM_FAIL;
        }
        if (num_in_pins == 0) {
            cout << "Error in Continuity_GX1. Empty pin groups passed in. Test will FAIL!" << endl;
            return TM_FAIL;
        }
        
        DIGITAL.SetDriveMode(in_pins, DIGITAL_DRV_MODE_OFF);
        DIGITAL.SetLoadMode(in_pins, DIGITAL_LD_MODE_VTT);
        DIGITAL.SetIohIol(in_pins, -0.0000, 0.0000, 0.0);
    }

    {
        DIGITAL.SetDriveMode(out_pins, DIGITAL_DRV_MODE_OFF);
        DIGITAL.SetLoadMode(out_pins, DIGITAL_LD_MODE_OFF);
        DCTEST.Setup(out_pins, VI_FORCE_I, 20mA, 50mA, VI_MEASURE_V, 2.5, 2.5, -1.5, 1.2, 0.8);

        VI.Connect(out_pins, VI_TO_DUT, VI_MODE_LOCAL);
        VI.Gate(out_pins, VI_GATE_ON);

        FloatM1D MeasValues, SimValues(num_in_pins, 0.02*50);
        BoolM ret_state = true;
        for (int pi = 0; pi < num_in_pins; ++pi) {
            DCTEST.Measure(out_pins[pi], MEASURE_PARALLEL, OPTIMIZE_FOR_SPEED, VI_NO_BREAK, 1e-3, 200e-6, 16, MeasValues, SimValues);   
            if ( ( MeasValues < 0.8 ) || ( MeasValues > 1.2 ) ) {
                ret_state = false;
                cout << "Continuity_GX1 failed connection test for pin " << in_pins[pi] << " to pin " << out_pins[pi] << " for sites \"" << GetSitesDisplay(ret_state) << "\". Test will Fail!" << endl;
                res = TM_FAIL;
            }
        }

        VI.Gate(out_pins, VI_GATE_OFF_LOZ); 
        VI.Disconnect(out_pins);

    }

    {
        DIGITAL.SetDriveMode(in_pins, DIGITAL_DRV_MODE_OFF);
        DIGITAL.SetLoadMode(in_pins, DIGITAL_LD_MODE_OFF);

        DIGITAL.SetDriveMode(out_pins, DIGITAL_DRV_MODE_OFF);
        DIGITAL.SetDriveMode(in_pins, DIGITAL_DRV_MODE_LOW);
    }

    return res;
}

TMResultM Continuity_HDVI_FVMV(const PinML &in_pins, const PinML &out_pins)
{
    TM_RESULT res = TM_PASS;
    StringS BlockName = RunTime.GetActiveTestBlockName();
    int num_in_pins = 1;
    int num_out_pins = 1;
    
    {
        StringS BlockName = RunTime.GetActiveTestBlockName();
    
        num_in_pins = in_pins.GetNumPins();
        num_out_pins = out_pins.GetNumPins();
        if (num_in_pins != num_out_pins) {
            cout << "Error in Continuity_HDVI. Number of in_pins (" << num_in_pins << ") not equal to number of out_pins (" << num_out_pins << "). Test will FAIL!" << endl;
            return TM_FAIL;
        }
        if (num_in_pins == 0) {
            cout << "Error in Continuity_HDVI. Empty pin groups passed in. Test will FAIL!" << endl;
            return TM_FAIL;
        }

        VI.ForceV(in_pins, 0.0);
        VI.Connect(in_pins, VI_TO_DUT, VI_MODE_REMOTE);
        VI.Gate(in_pins, VI_GATE_ON);
        TIME.Wait(1ms);
   }

   {
       VI.Connect(out_pins, VI_TO_DUT, VI_MODE_VM);
       VI.Gate(out_pins, VI_GATE_ON);
       
       VI.InitializeMeasure(out_pins);
       VI.SetMeasureVRange(out_pins, 3.6);
       VI.SetMeasureMethod(MEASURE_PARALLEL);
       VI.Force(in_pins, VI_FORCE_V, 3.6, 3.6, 256mA, -256mA );

       FloatM1D MeasValues, SimValues(num_in_pins, 3.6);
       BoolM ret_state = true;
       for (int pi = 0; pi < num_in_pins; ++pi) {
           VI.MeasureVAverage(out_pins, MeasValues, SimValues);
	   //cout << "FVMV MeasValues = " << MeasValues << ", at FV=3.6" << endl;   
           if ( (MeasValues < 3.6*0.90) || (MeasValues > 3.6*1.10) ) {
               ret_state = false;
               cout << "Continuity_HDVI_FVMV failed connection test for pin " << in_pins[pi] << " to pin " << out_pins[pi] << " for sites \"" << GetSitesDisplay(ret_state) << "\". Test will Fail!" << endl;
               res = TM_FAIL;
           }
       }
       
       VI.Gate(out_pins, VI_GATE_OFF_LOZ);
       VI.Disconnect(out_pins);
    }

    {
        VI.ForceV(in_pins, 0.0);
        VI.Gate(in_pins, VI_GATE_OFF_LOZ);
        VI.Disconnect(in_pins);
    }
    
    return res;
}


TMResultM Continuity_HDVI_FIMI(const PinML &in_pins, const PinML &out_pins)
{
    TM_RESULT res = TM_PASS;
    StringS BlockName = RunTime.GetActiveTestBlockName();
    int num_in_pins = 1;
    int num_out_pins = 1;
    
    {
        num_in_pins = in_pins.GetNumPins();
        num_out_pins = out_pins.GetNumPins();
        if (num_in_pins != num_out_pins) {
            cout << "Error in Continuity_HDVI. Number of in_pins (" << num_in_pins << ") not equal to number of out_pins (" << num_out_pins << "). Test will FAIL!" << endl;
            return TM_FAIL;
        }
        if (num_in_pins == 0) {
            cout << "Error in Continuity_HDVI. Empty pin groups passed in. Test will FAIL!" << endl;
            return TM_FAIL;
        }
    
        VI.Force(out_pins, VI_FORCE_V, 0.0, 3.6, 128mA, 0.0 );
        VI.Connect(in_pins, VI_TO_DUT, VI_MODE_REMOTE);
        VI.Gate(in_pins, VI_GATE_ON);
    }

    {
        VI.Connect(out_pins, VI_TO_DUT, VI_MODE_REMOTE);
        VI.Gate(out_pins, VI_GATE_ON);

        VI.InitializeMeasure(out_pins);
        VI.SetMeasureIRange(out_pins, 256mA);
        VI.SetMeasureMethod(MEASURE_PARALLEL);
        VI.Force(in_pins, VI_FORCE_I, -50mA, 256mA, 3.6, -1.0 );
        TIME.Wait(1ms);

        FloatM1D MeasValues, SimValues(num_in_pins, 50mA);
        BoolM ret_state = true;
        for (int pi = 0; pi < num_in_pins; ++pi) {
            VI.MeasureIAverage(out_pins, MeasValues, SimValues);
	    //cout << "FIMI MeasValues = " << MeasValues << ", at FI=-50mA" << endl;
            if ( (MeasValues < 50mA*0.90) || (MeasValues > 50mA*1.10) ) {
                ret_state = false;
                cout << "Continuity_HDVI failed connection test for pin " << in_pins[pi] << " to pin " << out_pins[pi] << " for sites \"" << GetSitesDisplay(ret_state) << "\". Test will Fail!" << endl;
                res = TM_FAIL;
            }
        }

        VI.Gate(out_pins, VI_GATE_OFF_LOZ); 
        VI.Disconnect(out_pins);
    }

    {
        VI.ForceI(in_pins, 0.0);
        VI.Gate(in_pins, VI_GATE_OFF_LOZ); 
        VI.Disconnect(in_pins);
    }

    return res;
}

TMResultM Continuity_HDVI_FIMV(const PinML &in_pins, const PinML &out_pins, FloatM FI)
{
    TM_RESULT res = TM_PASS;
    StringS BlockName = RunTime.GetActiveTestBlockName();
    int num_in_pins = 1;
    int num_out_pins = 1;

    {
        StringS BlockName = RunTime.GetActiveTestBlockName();
    
        num_in_pins = in_pins.GetNumPins();
        num_out_pins = out_pins.GetNumPins();
        if (num_in_pins != num_out_pins) {
            cout << "Error in Continuity_HDVI. Number of in_pins (" << num_in_pins << ") not equal to number of out_pins (" << num_out_pins << "). Test will FAIL!" << endl;
            return TM_FAIL;
        }
        if (num_in_pins == 0) {
            cout << "Error in Continuity_HDVI. Empty pin groups passed in. Test will FAIL!" << endl;
            return TM_FAIL;
        }

        VI.Force(out_pins, VI_FORCE_I, 0.0, 128mA, 1.8, 0.0 ); // 50mA
        VI.Connect(in_pins, VI_TO_DUT, VI_MODE_REMOTE);
        VI.Gate(in_pins, VI_GATE_ON);
    }

    {
        VI.Connect(out_pins, VI_TO_DUT, VI_MODE_REMOTE);
        VI.Gate(out_pins, VI_GATE_ON);

        VI.InitializeMeasure(out_pins);
        VI.SetMeasureVRange(out_pins, 1.8);
        VI.SetMeasureMethod(MEASURE_PARALLEL);

        VI.Force(in_pins, VI_FORCE_I, FI, 128mA, 1.8, 0.0 ); // 50mA  -5mA -> 200mV
        TIME.Wait(1ms);

        FloatM1D MeasValues, SimValues(num_in_pins, 5mV);
        BoolM ret_state = true;
        for (int pi = 0; pi < num_in_pins; ++pi) {
            VI.MeasureVAverage(out_pins, MeasValues, SimValues);
	    //cout << "FIMV MeasValues = " << MeasValues << ", at FI=" << FI << "mA" << endl;
            if ( (MeasValues < 0.2*0.7) || (MeasValues > 0.2*1.3) ) {
                ret_state = false;
                cout << "Continuity_HDVI failed connection test for pin " << in_pins[pi] << " to pin " << out_pins[pi] << " for sites \"" << GetSitesDisplay(ret_state) << "\". Test will Fail!" << endl;
                res = TM_FAIL;
            }
        }

        VI.Gate(out_pins, VI_GATE_OFF_LOZ); 
        VI.Disconnect(out_pins);
    }

    {
        VI.ForceI(in_pins, 0.0);
        VI.Gate(in_pins, VI_GATE_OFF_LOZ); 
        VI.Disconnect(in_pins);
    }

    return res;
}

TMResultM Continuity_HDVI_FVMI(const PinML &in_pins, const PinML &out_pins, FloatM FV)
{
    TM_RESULT res = TM_PASS;
    StringS BlockName = RunTime.GetActiveTestBlockName();
    int num_in_pins = 1;
    int num_out_pins = 1;

    {
        num_in_pins = in_pins.GetNumPins();
        num_out_pins = out_pins.GetNumPins();
        if (num_in_pins != num_out_pins) {
            cout << "Error in Continuity_HDVI. Number of in_pins (" << num_in_pins << ") not equal to number of out_pins (" << num_out_pins << "). Test will FAIL!" << endl;
            return TM_FAIL;
        }
        if (num_in_pins == 0) {
            cout << "Error in Continuity_HDVI. Empty pin groups passed in. Test will FAIL!" << endl;
            return TM_FAIL;
        }

        VI.Force(in_pins, VI_FORCE_V, FV, 1.8, 128mA, -0mA );
    }

    {

        VI.InitializeMeasure(out_pins);
        VI.SetMeasureIRange(out_pins, 128mA);
        VI.SetMeasureMethod(MEASURE_PARALLEL);
        VI.Force(out_pins, VI_FORCE_V, 0.0, 1.8, 128mA, -0mA );
        TIME.Wait(2ms);

        FloatM1D MeasValues(num_in_pins), SimValues(num_in_pins, 50mA);
        BoolM ret_state = true;
        for (int pi = 0; pi < num_in_pins; ++pi) {
            VI.MeasureIAverage(out_pins[pi], MeasValues, SimValues);
	    if ( !((MeasValues[pi] > 50mA*0.6) && (MeasValues[pi] < 50mA*1.4)) ) {
                ret_state = false;
                cout << "Continuity_HDVI_FVMI failed connection test for pin " << in_pins[pi] << " to pin " << out_pins[pi] << " for sites \"" << GetSitesDisplay(ret_state) << "\". Test will Fail!" << endl;
                res = TM_FAIL;
            }
        }
    }

    {
        VI.ForceV(in_pins, 0.0);
    }
    
    return res;
}

template<class obj, class prim>
static obj GetPerSiteValuesM1D(int npins, prim min, prim max, bool fail_vals = false)
{
    obj value(npins);
    prim *start = NULL, *stop = NULL;
    double lsb = (double)(max - min) / (fail_vals ? 48.0 : 65.0);
    prim start_val = ((max + min) / 2) - (prim)(lsb * 32);
    int num = LoadedSites.GetNumSites();
    for (int ii = 0; ii < num; ii++) {
        prim site_val = start_val + (prim)(ii * lsb);
        value[SITE(ii + 1)].GetPointers(start, stop);
        double lsb2 = lsb * 0.01;
        if (start != NULL) {
            for (int zz = 0; zz < npins; ++zz)
                start[zz] = site_val + (zz * lsb2);
        }
    }
    return value;
}

template<class obj, class prim>
static obj GetPerSiteLimits(int npins, prim min, prim max)
{
    obj value(npins);
    prim *start = NULL, *stop = NULL;
    double lsb = (double)(max - min) / 65.0;
    prim start_val = ((max + min) / 2) - (prim)(lsb * 32);
    int num = LoadedSites.GetNumSites();
    for (int ii = 0; ii < num; ii++) {
        prim site_val = start_val + (prim)(ii * lsb);
        value[SITE(ii + 1)] = site_val;
    }
    return value;
}

template <class obj, class prim>
static obj GetPerPinLimits(int npins, prim min, prim max)
{
    obj value(npins);
    prim *start = NULL, *stop = NULL;
    double lsb = (double)(max - min) / (npins + 1);
    prim start_val = ((max + min) / 2) - (prim)(lsb * (npins / 2));
    std::vector<prim> pin_vals;
    for (int pin = 0; pin < npins; ++pin)
        pin_vals.push_back(start_val + (prim)(pin * lsb));
    int num = LoadedSites.GetNumSites();
    for (int ii = 0; ii < num; ii++) {
        value[SITE(ii + 1)].GetPointers(start, stop);
        if (start != NULL) {
            for (int zz = 0; zz < npins; ++zz)
                start[zz] = pin_vals[zz];
        }
    }
    return value;
}

template <class obj, class prim>
static obj GetPerSiteValuesM(prim min, prim max, bool fail_vals = false)
{
    obj value;
    double lsb = (double)(max - min) / (fail_vals ? 48.0 : 65.0);
    prim start_val = ((max + min) / 2) - (prim)(lsb * 32);
    int num = LoadedSites.GetNumSites();
    for (int ii = 0; ii < num; ii++)
        value[SITE(ii + 1)] = start_val + (prim)(ii * lsb);
    return value;
}

template <class obj, class prim>
static obj GetArrayOf(int nelems, const prim &val)
{
    obj value(nelems);
    for (int ii = 0; ii < nelems; ++ii)
        value[ii] = val;
    return value;
}

static IntS1D GetIDArr(int nelems, int &minor_id)
{
    IntS1D value(nelems);
    for (int ii = 0; ii < nelems; ++ii)
        value[ii] = minor_id++;
    return value;
}

static TMResultM DLOGValueExec(const PinML &Pins, const std::vector<std::string> &contexts, int dlog_slot)
{
    // This test does not require the tester since it is testing the DLOG BIF and the Datalog under it.
    // There are 19 variations of the DLOG.Value. The following tests siteless and multisite limits on each
    // and also tests per pin limits on all the M1D variations. 
    TMResultM test_result = TM_PASS;
    if (contexts.size() < 4)
        return TM_FAIL;
    int minor_id = 10, num_pins = Pins.GetNumPins();
    int aofsize = 2;
    double fvalmin = 0.1, fvalmax = 0.7;
    static FloatM fvalM = GetPerSiteValuesM<FloatM, double>(fvalmin, fvalmax);
    static FloatM fminM = GetPerSiteValuesM<FloatM, double>(fvalmin * 0.99, fvalmin * 1.01);
    static FloatM fmaxM = GetPerSiteValuesM<FloatM, double>(fvalmax * 0.99, fvalmax * 1.01);
    static FloatM1D fvalM1D = GetPerSiteValuesM1D<FloatM1D, double>(num_pins, fvalmin, fvalmax);
    static FloatM1D fminM1D(num_pins, fvalmin);
    static FloatM1D fmaxM1D(num_pins, fvalmax);
    static FloatM1D fminM1DP = GetPerPinLimits<FloatM1D, double>(num_pins, fvalmin * 0.99, fvalmin * 1.01);
    static FloatM1D fmaxM1DP = GetPerPinLimits<FloatM1D, double>(num_pins, fvalmax * 0.99, fvalmax * 1.01);
    static FloatM1D fminM1DS = GetPerSiteLimits<FloatM1D, double>(num_pins, fvalmin * 0.99, fvalmin * 1.01);
    static FloatM1D fmaxM1DS = GetPerSiteLimits<FloatM1D, double>(num_pins, fvalmax * 0.99, fvalmax * 1.01);
    static FloatM1D fminM1DSP = GetPerSiteValuesM1D<FloatM1D, double>(num_pins, fvalmin * 0.99, fvalmin * 1.01);
    static FloatM1D fmaxM1DSP = GetPerSiteValuesM1D<FloatM1D, double>(num_pins, fvalmax * 0.99, fvalmax * 1.01);
    unsigned uvalmin = 10000, uvalmax = 800000;    // These numbers need to be atleast this large to get uniqueness needed to route this uniquely through datalog
    static UnsignedM uvalM = GetPerSiteValuesM<UnsignedM, unsigned int>(uvalmin, uvalmax);
    static UnsignedM uminM = GetPerSiteValuesM<UnsignedM, unsigned int>(uvalmin * 0.99, uvalmin * 1.01);
    static UnsignedM umaxM = GetPerSiteValuesM<UnsignedM, unsigned int>(uvalmax * 0.99, uvalmax * 1.01);
    static UnsignedM1D uvalM1D = GetPerSiteValuesM1D<UnsignedM1D, unsigned int>(num_pins, uvalmin, uvalmax);
    static UnsignedM1D uminM1D(num_pins, uvalmin);
    static UnsignedM1D umaxM1D(num_pins, uvalmax);
    static UnsignedM1D uminM1DP = GetPerPinLimits<UnsignedM1D, unsigned int>(num_pins, uvalmin * 0.99, uvalmin * 1.01);
    static UnsignedM1D umaxM1DP = GetPerPinLimits<UnsignedM1D, unsigned int>(num_pins, uvalmax * 0.99, uvalmax * 1.01);
    static UnsignedM1D uminM1DS = GetPerSiteLimits<UnsignedM1D, unsigned int>(num_pins, uvalmin * 0.99, uvalmin * 1.01);
    static UnsignedM1D umaxM1DS = GetPerSiteLimits<UnsignedM1D, unsigned int>(num_pins, uvalmax * 0.99, uvalmax * 1.01);
    static UnsignedM1D uminM1DSP = GetPerSiteValuesM1D<UnsignedM1D, unsigned int>(num_pins, uvalmin * 0.99, uvalmin * 1.01);
    static UnsignedM1D umaxM1DSP = GetPerSiteValuesM1D<UnsignedM1D, unsigned int>(num_pins, uvalmax * 0.99, uvalmax * 1.01);
    int ivalmin = -100000, ivalmax = 3000000;    // These numbers need to be atleast this large to get uniqueness needed to route this uniquely through datalog
    static IntM ivalM = GetPerSiteValuesM<IntM, int>(ivalmin, ivalmax);
    static IntM iminM = GetPerSiteValuesM<IntM, int>(ivalmin * 0.99, ivalmin * 1.01);
    static IntM imaxM = GetPerSiteValuesM<IntM, int>(ivalmax * 0.99, ivalmax * 1.01);
    static IntM1D ivalM1D = GetPerSiteValuesM1D<IntM1D, int>(num_pins, ivalmin, ivalmax);
    static IntM1D iminM1D(num_pins, ivalmin);
    static IntM1D imaxM1D(num_pins, ivalmax);
    static IntM1D iminM1DP = GetPerPinLimits<IntM1D, int>(num_pins, ivalmin * 0.99, ivalmin * 1.01);
    static IntM1D imaxM1DP = GetPerPinLimits<IntM1D, int>(num_pins, ivalmax * 0.99, ivalmax * 1.01);
    static IntM1D iminM1DS = GetPerSiteLimits<IntM1D, int>(num_pins, ivalmin * 0.99, ivalmin * 1.01);
    static IntM1D imaxM1DS = GetPerSiteLimits<IntM1D, int>(num_pins, ivalmax * 0.99, ivalmax * 1.01);
    static IntM1D iminM1DSP = GetPerSiteValuesM1D<IntM1D, int>(num_pins, ivalmin * 0.99, ivalmin * 1.01);
    static IntM1D imaxM1DSP = GetPerSiteValuesM1D<IntM1D, int>(num_pins, ivalmax * 0.99, ivalmax * 1.01);

//    TestProg.SetDatalogFilter(dlog_slot, DATALOG_FILTER_ON);
    {
        DLOG.Value(fvalM, fvalmin, fvalmax, "V", "DLOG Value simple limit FloatM", UTL_VOID, UTL_VOID, minor_id++);
        DLOG.Value(Pins, fvalM, fvalmin, fvalmax, "V", "DLOG Value simple limit FloatM", UTL_VOID, UTL_VOID, minor_id++);
        DLOG.Value(uvalM, uvalmin, uvalmax, UTL_VOID, "DLOG Value simple limit UnsignedM", UTL_VOID, UTL_VOID, minor_id++);
        DLOG.Value(Pins, uvalM, uvalmin, uvalmax, UTL_VOID, "DLOG Value simple limit UnsignedM", UTL_VOID, UTL_VOID, minor_id++);
        DLOG.Value(ivalM, ivalmin, ivalmax, UTL_VOID, "DLOG Value simple limit IntM", UTL_VOID, UTL_VOID, minor_id++);
        DLOG.Value(Pins, ivalM, ivalmin, ivalmax, UTL_VOID, "DLOG Value simple limit IntM", UTL_VOID, UTL_VOID, minor_id++);
        DLOG.Value(Pins, fvalM1D, fminM1D, fmaxM1D, "V", "DLOG Value simple limit FloatM1D", UTL_VOID, UTL_VOID, minor_id++);
        DLOG.Value(Pins, uvalM1D, uminM1D, umaxM1D, UTL_VOID, "DLOG Value simple limit UnsignedM1D", UTL_VOID, UTL_VOID, minor_id++);
        DLOG.Value(Pins, ivalM1D, iminM1D, imaxM1D, UTL_VOID, "DLOG Value simple limit IntM1D", UTL_VOID, UTL_VOID, minor_id++);
        DLOG.Value(GetArrayOf<ArrayOfFloatM, FloatM>(aofsize, fvalM), GetArrayOf<ArrayOfFloatM, FloatM>(aofsize, fminM), GetArrayOf<ArrayOfFloatM, FloatM>(aofsize, fmaxM), 
                   StringS1D(aofsize, "V"), StringS1D(aofsize, "DLOG Value simple limit ArrayOfFloatM"), UTL_VOID, UTL_VOID, GetIDArr(aofsize, minor_id));
        DLOG.Value(GetArrayOf<ArrayOfPinML, PinML>(aofsize, Pins), GetArrayOf<ArrayOfFloatM, FloatM>(aofsize, fvalM), 
                   GetArrayOf<ArrayOfFloatM, FloatM>(aofsize, fminM), GetArrayOf<ArrayOfFloatM, FloatM>(aofsize, fmaxM), 
                   StringS1D(aofsize, "V"), StringS1D(aofsize, "DLOG Value simple limit ArrayOfFloatM"), UTL_VOID, UTL_VOID, GetIDArr(aofsize, minor_id));
        DLOG.Value(GetArrayOf<ArrayOfPinML, PinML>(2, Pins), GetArrayOf<ArrayOfFloatM1D, FloatM1D>(aofsize, fvalM1D), 
                   GetArrayOf<ArrayOfFloatM1D, FloatM1D>(aofsize, fminM1D), GetArrayOf<ArrayOfFloatM1D, FloatM1D>(aofsize, fmaxM1D), 
                   StringS1D(aofsize, "V"), StringS1D(aofsize,"DLOG Value simple limit ArrayOfFloatM1D"), UTL_VOID, UTL_VOID, GetIDArr(aofsize, minor_id));
        DLOG.Value(GetArrayOf<ArrayOfUnsignedM, UnsignedM>(aofsize, uvalM), GetArrayOf<ArrayOfUnsignedM, UnsignedM>(aofsize, uminM), GetArrayOf<ArrayOfUnsignedM, UnsignedM>(aofsize, umaxM), 
                   UTL_VOID, StringS1D(aofsize, "DLOG Value simple limit ArrayOfUnsignedM"), UTL_VOID, UTL_VOID, GetIDArr(aofsize, minor_id));
        DLOG.Value(GetArrayOf<ArrayOfPinML, PinML>(aofsize, Pins), GetArrayOf<ArrayOfUnsignedM, UnsignedM>(aofsize, uvalM), 
                   GetArrayOf<ArrayOfUnsignedM, UnsignedM>(aofsize, uminM), GetArrayOf<ArrayOfUnsignedM, UnsignedM>(aofsize, umaxM), 
                   UTL_VOID, StringS1D(aofsize, "DLOG Value simple limit ArrayOfUnsignedM"), UTL_VOID, UTL_VOID, GetIDArr(aofsize, minor_id));
        DLOG.Value(GetArrayOf<ArrayOfPinML, PinML>(aofsize, Pins), GetArrayOf<ArrayOfUnsignedM1D, UnsignedM1D>(aofsize, uvalM1D), 
                   GetArrayOf<ArrayOfUnsignedM1D, UnsignedM1D>(aofsize, uminM1D), GetArrayOf<ArrayOfUnsignedM1D, UnsignedM1D>(aofsize, umaxM1D), 
                   UTL_VOID, StringS1D(aofsize, "DLOG Value simple limit ArrayOfUnsignedM1D"), UTL_VOID, UTL_VOID, GetIDArr(aofsize, minor_id));
        DLOG.Value(GetArrayOf<ArrayOfIntM, IntM>(aofsize, ivalM), GetArrayOf<ArrayOfIntM, IntM>(aofsize, iminM), GetArrayOf<ArrayOfIntM, IntM>(aofsize, imaxM), 
                   UTL_VOID, StringS1D(aofsize, "DLOG Value simple limit ArrayOfIntM"), UTL_VOID, UTL_VOID, GetIDArr(aofsize, minor_id));
        DLOG.Value(GetArrayOf<ArrayOfPinML, PinML>(aofsize, Pins), GetArrayOf<ArrayOfIntM, IntM>(aofsize, ivalM), 
                   GetArrayOf<ArrayOfIntM, IntM>(aofsize, iminM), GetArrayOf<ArrayOfIntM, IntM>(aofsize, imaxM), 
                   UTL_VOID, StringS1D(aofsize, "DLOG Value simple limit ArrayOfIntM"), UTL_VOID, UTL_VOID, GetIDArr(aofsize, minor_id));
        DLOG.Value(GetArrayOf<ArrayOfPinML, PinML>(aofsize, Pins), GetArrayOf<ArrayOfIntM1D>(aofsize, ivalM1D), 
                   GetArrayOf<ArrayOfIntM1D>(aofsize, iminM1D), GetArrayOf<ArrayOfIntM1D>(aofsize, imaxM1D), 
                   UTL_VOID, StringS1D(aofsize, "DLOG Value simple limit ArrayOfIntM1D"), UTL_VOID, UTL_VOID, GetIDArr(aofsize, minor_id));
        ArrayOfBasicVar barr(3), bmin(3), bmax(3);
        StringS1D bunit(3), btext(3);
        barr[0] = fvalM; bmin[0] = FloatM(fvalmin); bmax[0] = FloatM(fvalmax), bunit[0] = "V"; btext[0] = "DLOG Value simple limit ArrayOfBasicVar FloatM";
        barr[1] = uvalM; bmin[1] = UnsignedM(uvalmin); bmax[1] = UnsignedM(uvalmax), bunit[1] = UTL_VOID; btext[1] = "DLOG Value simple limit ArrayOfBasicVar UnsignedM";
        barr[2] = ivalM; bmin[2] = IntM(ivalmin); bmax[2] = IntM(ivalmax), bunit[2] = UTL_VOID; btext[2] = "DLOG Value simple limit ArrayOfBasicVar IntM";
        DLOG.Value(GetArrayOf<ArrayOfPinML, PinML>(3, Pins), barr, bmin, bmax, bunit, btext, UTL_VOID, UTL_VOID, GetIDArr(3, minor_id));
    }
    {
        DLOG.Value(Pins, fvalM1D, fminM1DP, fmaxM1DP, "V", "DLOGValue limit per pin FloatM1D", UTL_VOID, UTL_VOID, minor_id++);
        DLOG.Value(Pins, uvalM1D, uminM1DP, umaxM1DP, UTL_VOID, "DLOGValue limit per pin UnsignedM1D", UTL_VOID, UTL_VOID, minor_id++);
        DLOG.Value(Pins, ivalM1D, iminM1DP, imaxM1DP, UTL_VOID, "DLOGValue limit per pin IntM1D", UTL_VOID, UTL_VOID, minor_id++);
        DLOG.Value(GetArrayOf<ArrayOfPinML, PinML>(2, Pins), GetArrayOf<ArrayOfFloatM1D, FloatM1D>(aofsize, fvalM1D), 
                   GetArrayOf<ArrayOfFloatM1D, FloatM1D>(aofsize, fminM1DP), GetArrayOf<ArrayOfFloatM1D, FloatM1D>(aofsize, fmaxM1DP), 
                   StringS1D(aofsize, "V"), StringS1D(aofsize,"DLOGValue limit per pin ArrayOfFloatM1D"), UTL_VOID, UTL_VOID, GetIDArr(aofsize, minor_id));
        DLOG.Value(GetArrayOf<ArrayOfPinML, PinML>(aofsize, Pins), GetArrayOf<ArrayOfUnsignedM1D, UnsignedM1D>(aofsize, uvalM1D), 
                   GetArrayOf<ArrayOfUnsignedM1D, UnsignedM1D>(aofsize, uminM1DP), GetArrayOf<ArrayOfUnsignedM1D, UnsignedM1D>(aofsize, umaxM1DP), 
                   UTL_VOID, StringS1D(aofsize, "DLOGValue limit per pin ArrayOfUnsignedM1D"), UTL_VOID, UTL_VOID, GetIDArr(aofsize, minor_id));
        DLOG.Value(GetArrayOf<ArrayOfPinML, PinML>(aofsize, Pins), GetArrayOf<ArrayOfIntM1D>(aofsize, ivalM1D), 
                   GetArrayOf<ArrayOfIntM1D>(aofsize, iminM1DP), GetArrayOf<ArrayOfIntM1D>(aofsize, imaxM1DP), 
                   UTL_VOID, StringS1D(aofsize, "DLOGValue limit per pin ArrayOfIntM1D"), UTL_VOID, UTL_VOID, GetIDArr(aofsize, minor_id));
    }
    {
        DLOG.Value(fvalM, fminM, fmaxM, "V", "DLOGValue multisite limit FloatM", UTL_VOID, UTL_VOID, minor_id++);
        DLOG.Value(Pins, fvalM, fminM, fmaxM, "V", "DLOGValue multisite limit FloatM", UTL_VOID, UTL_VOID, minor_id++);
        DLOG.Value(uvalM, uminM, umaxM, UTL_VOID, "DLOGValue multisite limit UnsignedM", UTL_VOID, UTL_VOID, minor_id++);
        DLOG.Value(Pins, uvalM, uminM, umaxM, UTL_VOID, "DLOGValue multisite limit UnsignedM", UTL_VOID, UTL_VOID, minor_id++);
        DLOG.Value(ivalM, iminM, imaxM, UTL_VOID, "DLOGValue multisite limit IntM", UTL_VOID, UTL_VOID, minor_id++);
        DLOG.Value(Pins, ivalM, iminM, imaxM, UTL_VOID, "DLOGValue multisite limit IntM", UTL_VOID, UTL_VOID, minor_id++);
        DLOG.Value(Pins, fvalM1D, fminM1DS, fmaxM1DS, "V", "DLOGValue multisite limit FloatM1D", UTL_VOID, UTL_VOID, minor_id++);
        DLOG.Value(Pins, uvalM1D, uminM1DS, umaxM1DS, UTL_VOID, "DLOGValue multisite limit UnsignedM1D", UTL_VOID, UTL_VOID, minor_id++);
        DLOG.Value(Pins, ivalM1D, iminM1DS, imaxM1DS, UTL_VOID, "DLOGValue multisite limit IntM1D", UTL_VOID, UTL_VOID, minor_id++);
        DLOG.Value(GetArrayOf<ArrayOfFloatM, FloatM>(aofsize, fvalM), GetArrayOf<ArrayOfFloatM, FloatM>(aofsize, fminM), GetArrayOf<ArrayOfFloatM, FloatM>(aofsize, fmaxM), 
                   StringS1D(aofsize, "V"), StringS1D(aofsize, "DLOGValue multisite limit ArrayOfFloatM"), UTL_VOID, UTL_VOID, GetIDArr(aofsize, minor_id));
        DLOG.Value(GetArrayOf<ArrayOfPinML, PinML>(aofsize, Pins), GetArrayOf<ArrayOfFloatM, FloatM>(aofsize, fvalM), 
                   GetArrayOf<ArrayOfFloatM, FloatM>(aofsize, fminM), GetArrayOf<ArrayOfFloatM, FloatM>(aofsize, fmaxM), 
                   StringS1D(aofsize, "V"), StringS1D(aofsize, "DLOGValue multisite limit ArrayOfFloatM"), UTL_VOID, UTL_VOID, GetIDArr(aofsize, minor_id));
        DLOG.Value(GetArrayOf<ArrayOfPinML, PinML>(2, Pins), GetArrayOf<ArrayOfFloatM1D, FloatM1D>(aofsize, fvalM1D), 
                   GetArrayOf<ArrayOfFloatM1D, FloatM1D>(aofsize, fminM1DS), GetArrayOf<ArrayOfFloatM1D, FloatM1D>(aofsize, fmaxM1DS), 
                   StringS1D(aofsize, "V"), StringS1D(aofsize,"DLOGValue multisite limit ArrayOfFloatM1D"), UTL_VOID, UTL_VOID, GetIDArr(aofsize, minor_id));
        DLOG.Value(GetArrayOf<ArrayOfUnsignedM, UnsignedM>(aofsize, uvalM), GetArrayOf<ArrayOfUnsignedM, UnsignedM>(aofsize, uminM), GetArrayOf<ArrayOfUnsignedM, UnsignedM>(aofsize, umaxM), 
                   UTL_VOID, StringS1D(aofsize, "DLOGValue multisite limit ArrayOfUnsignedM"), UTL_VOID, UTL_VOID, GetIDArr(aofsize, minor_id));
        DLOG.Value(GetArrayOf<ArrayOfPinML, PinML>(aofsize, Pins), GetArrayOf<ArrayOfUnsignedM, UnsignedM>(aofsize, uvalM), 
                   GetArrayOf<ArrayOfUnsignedM, UnsignedM>(aofsize, uminM), GetArrayOf<ArrayOfUnsignedM, UnsignedM>(aofsize, umaxM), 
                   UTL_VOID, StringS1D(aofsize, "DLOGValue multisite limit ArrayOfUnsignedM"), UTL_VOID, UTL_VOID, GetIDArr(aofsize, minor_id));
        DLOG.Value(GetArrayOf<ArrayOfPinML, PinML>(aofsize, Pins), GetArrayOf<ArrayOfUnsignedM1D, UnsignedM1D>(aofsize, uvalM1D), 
                   GetArrayOf<ArrayOfUnsignedM1D, UnsignedM1D>(aofsize, uminM1DS), GetArrayOf<ArrayOfUnsignedM1D, UnsignedM1D>(aofsize, umaxM1DS), 
                   UTL_VOID, StringS1D(aofsize, "DLOGValue multisite limit ArrayOfUnsignedM1D"), UTL_VOID, UTL_VOID, GetIDArr(aofsize, minor_id));
        DLOG.Value(GetArrayOf<ArrayOfIntM, IntM>(aofsize, ivalM), GetArrayOf<ArrayOfIntM, IntM>(aofsize, iminM), GetArrayOf<ArrayOfIntM, IntM>(aofsize, imaxM), 
                   UTL_VOID, StringS1D(aofsize, "DLOGValue multisite limit ArrayOfIntM"), UTL_VOID, UTL_VOID, GetIDArr(aofsize, minor_id));
        DLOG.Value(GetArrayOf<ArrayOfPinML, PinML>(aofsize, Pins), GetArrayOf<ArrayOfIntM, IntM>(aofsize, ivalM), 
                   GetArrayOf<ArrayOfIntM, IntM>(aofsize, iminM), GetArrayOf<ArrayOfIntM, IntM>(aofsize, imaxM), 
                   UTL_VOID, StringS1D(aofsize, "DLOGValue multisite limit ArrayOfIntM"), UTL_VOID, UTL_VOID, GetIDArr(aofsize, minor_id));
        DLOG.Value(GetArrayOf<ArrayOfPinML, PinML>(aofsize, Pins), GetArrayOf<ArrayOfIntM1D>(aofsize, ivalM1D), 
                   GetArrayOf<ArrayOfIntM1D>(aofsize, iminM1DS), GetArrayOf<ArrayOfIntM1D>(aofsize, imaxM1DS), 
                   UTL_VOID, StringS1D(aofsize, "DLOGValue multisite limit ArrayOfIntM1D"), UTL_VOID, UTL_VOID, GetIDArr(aofsize, minor_id));
        ArrayOfBasicVar barr(3), bmin(3), bmax(3);
        StringS1D bunit(3), btext(3);
        barr[0] = fvalM; bmin[0] = fminM; bmax[0] = fmaxM, bunit[0] = "V"; btext[0] = "DLOGValue multisite limit ArrayOfBasicVar FloatM";
        barr[1] = uvalM; bmin[1] = uminM; bmax[1] = umaxM, bunit[1] = UTL_VOID; btext[1] = "DLOGValue multisite limit ArrayOfBasicVar UnsignedM";
        barr[2] = ivalM; bmin[2] = iminM; bmax[2] = imaxM, bunit[2] = UTL_VOID; btext[2] = "DLOGValue multisite limit ArrayOfBasicVar IntM";
        DLOG.Value(GetArrayOf<ArrayOfPinML, PinML>(3, Pins), barr, bmin, bmax, bunit, btext, UTL_VOID, UTL_VOID, GetIDArr(3, minor_id));
    }
    {
        DLOG.Value(Pins, fvalM1D, fminM1DSP, fmaxM1DSP, "V", "DLOGValue multisite per pin limit FloatM1D", UTL_VOID, UTL_VOID, minor_id++);
        DLOG.Value(Pins, uvalM1D, uminM1DSP, umaxM1DSP, UTL_VOID, "DLOGValue multisite per pin limit UnsignedM1D", UTL_VOID, UTL_VOID, minor_id++);
        DLOG.Value(Pins, ivalM1D, iminM1DSP, imaxM1DSP, UTL_VOID, "DLOGValue multisite per pin limit IntM1D", UTL_VOID, UTL_VOID, minor_id++);
        DLOG.Value(GetArrayOf<ArrayOfPinML, PinML>(2, Pins), GetArrayOf<ArrayOfFloatM1D, FloatM1D>(aofsize, fvalM1D), 
                   GetArrayOf<ArrayOfFloatM1D, FloatM1D>(aofsize, fminM1DSP), GetArrayOf<ArrayOfFloatM1D, FloatM1D>(aofsize, fmaxM1DSP), 
                   StringS1D(aofsize, "V"), StringS1D(aofsize,"DLOGValue multisite per pin limit ArrayOfFloatM1D"), UTL_VOID, UTL_VOID, GetIDArr(aofsize, minor_id));
        DLOG.Value(GetArrayOf<ArrayOfPinML, PinML>(aofsize, Pins), GetArrayOf<ArrayOfUnsignedM1D, UnsignedM1D>(aofsize, uvalM1D), 
                   GetArrayOf<ArrayOfUnsignedM1D, UnsignedM1D>(aofsize, uminM1DSP), GetArrayOf<ArrayOfUnsignedM1D, UnsignedM1D>(aofsize, umaxM1DSP), 
                   UTL_VOID, StringS1D(aofsize, "DLOGValue multisite per pin limit ArrayOfUnsignedM1D"), UTL_VOID, UTL_VOID, GetIDArr(aofsize, minor_id));
        DLOG.Value(GetArrayOf<ArrayOfPinML, PinML>(aofsize, Pins), GetArrayOf<ArrayOfIntM1D>(aofsize, ivalM1D), 
                   GetArrayOf<ArrayOfIntM1D>(aofsize, iminM1DSP), GetArrayOf<ArrayOfIntM1D>(aofsize, imaxM1DSP), 
                   UTL_VOID, StringS1D(aofsize, "DLOGValue multisite per pin limit ArrayOfIntM1D"), UTL_VOID, UTL_VOID, GetIDArr(aofsize, minor_id));
    }
            
//    TestProg.SetDatalogFilter(dlog_slot, DATALOG_FILTER_OFF);
    return test_result;
}

static TMResultM DLOGValueLSExec(const PinML &Pins, const std::vector<std::string> &contexts, int dlog_slot)
{
    // This test does not require the tester since it is testing the DLOG BIF and the Datalog under it
    // There are 6 variations of the DLOG.ValueLS. The following tests only the Siteless limit variations 
    // tested in the DLOG.Value function above. The tested values should be behaviorly the same as the
    // Value variations giving us a way to monitor the performance difference between LimitStructs and 
    // user specified setups.
    if (contexts.size() < 1)
        return TM_FAIL;
    TMResultM test_result = TM_PASS;
    int num_pins = Pins.GetNumPins();
    int aofsize = 2;
    double fvalmin = 0.1, fvalmax = 0.7;
    FloatM fvalM = GetPerSiteValuesM<FloatM, double>(fvalmin, fvalmax);
    unsigned uvalmin = 10000, uvalmax = 800000;    // These numbers need to be atleast this large to get uniqueness needed to route this uniquely through datalog
    UnsignedM uvalM = GetPerSiteValuesM<UnsignedM, unsigned int>(uvalmin, uvalmax);
    int ivalmin = -100000, ivalmax = 3000000;    // These numbers need to be atleast this large to get uniqueness needed to route this uniquely through datalog
    IntM ivalM = GetPerSiteValuesM<IntM, int>(ivalmin, ivalmax);
    LimitTable limits = TestProg.GetActiveLimitTable();
    if (!limits.Valid())
        return TM_FAIL;
    LimitStruct fls = limits.FindLimit("DLOGValueLS_FM");
    LimitStruct uls = limits.FindLimit("DLOGValueLS_UM");
    LimitStruct ils = limits.FindLimit("DLOGValueLS_IM");
    if (!fls.Valid() || !uls.Valid() || !ils.Valid())
        return TM_FAIL;

//    TestProg.SetDatalogFilter(dlog_slot, DATALOG_FILTER_ON);

    DLOG.ValueLS(Pins, fvalM, fls);
    DLOG.ValueLS(Pins, uvalM, uls);
    DLOG.ValueLS(Pins, ivalM, ils);
    DLOG.ValueLS(fvalM, fls);
    DLOG.ValueLS(uvalM, uls);
    DLOG.ValueLS(ivalM, ils);
    DLOG.ValueLS(Pins, fvalM, 6015001);
    DLOG.ValueLS(Pins, uvalM, 6015002);
    DLOG.ValueLS(Pins, ivalM, 6015003);
    DLOG.ValueLS(fvalM, 6015001);
    DLOG.ValueLS(uvalM, 6015002);
    DLOG.ValueLS(ivalM, 6015003);
    DLOG.ValueLS(Pins, fvalM, "DLOGValueLS_FM");
    DLOG.ValueLS(Pins, uvalM, "DLOGValueLS_UM");
    DLOG.ValueLS(Pins, ivalM, "DLOGValueLS_IM");
    DLOG.ValueLS(fvalM, "DLOGValueLS_FM");
    DLOG.ValueLS(uvalM, "DLOGValueLS_UM");
    DLOG.ValueLS(ivalM, "DLOGValueLS_IM");
            
//    TestProg.SetDatalogFilter(dlog_slot, DATALOG_FILTER_OFF);
    return test_result;
}

static TMResultM DLOGArrayLSExec(const PinML &Pins, const std::vector<std::string> &contexts, int dlog_slot)
{
    // This test does not require the tester since it is testing the DLOG BIF and the Datalog under it.
    // There are 12 variations of ArrayLS, 6 using BasicVar and 6 using ArrayOfBasicVar.
    if (contexts.size() < 1)
        return TM_FAIL;
    TMResultM test_result = TM_PASS;
    int num_pins = Pins.GetNumPins();
    
    ArrayOfBasicVar aof_array(3);
    double fvalmin = 0.1, fvalmax = 0.7;
    static FloatM1D fvalM1D = GetPerSiteValuesM1D<FloatM1D, double>(num_pins, fvalmin, fvalmax);
    aof_array[0] = GetPerSiteValuesM<FloatM, double>(fvalmin, fvalmax);
    unsigned uvalmin = 10000, uvalmax = 800000;    // These numbers need to be atleast this large to get uniqueness needed to route this uniquely through datalog
    aof_array[1] = GetPerSiteValuesM<UnsignedM, unsigned int>(uvalmin, uvalmax);
    int ivalmin = -100000, ivalmax = 3000000;    // These numbers need to be atleast this large to get uniqueness needed to route this uniquely through datalog
    aof_array[2] = GetPerSiteValuesM<IntM, int>(ivalmin, ivalmax);
    LimitTable limits = TestProg.GetActiveLimitTable();
    if (!limits.Valid())
        return TM_FAIL;
    LimitStruct m1darray = limits.FindLimit("DLOGArrayLS_IN1");
    LimitStruct marray = limits.FindLimit("DLOGValueLS_FM");
    if (!marray.Valid() || !m1darray.Valid())
        return TM_FAIL;
    ArrayOfPinML aof_pins = GetArrayOf<ArrayOfPinML, PinML>(3, Pins);

//    TestProg.SetDatalogFilter(dlog_slot, DATALOG_FILTER_ON);

    DLOG.ArrayLS(Pins, fvalM1D, m1darray);
    DLOG.ArrayLS(fvalM1D, m1darray);
    DLOG.ArrayLS(Pins, fvalM1D, 6016001);
    DLOG.ArrayLS(fvalM1D, 6016001);
    DLOG.ArrayLS(Pins, fvalM1D, "DLOGArrayLS_IN1");
    DLOG.ArrayLS(fvalM1D, "DLOGArrayLS_IN1");

    DLOG.ArrayLS(aof_pins, aof_array, marray);
    DLOG.ArrayLS(aof_array, marray);
    DLOG.ArrayLS(aof_pins, aof_array, 6015001);
    DLOG.ArrayLS(aof_array, 6015001);
    DLOG.ArrayLS(aof_pins, aof_array, "DLOGValueLS_FM");
    DLOG.ArrayLS(aof_array, "DLOGValueLS_FM");
            
//    TestProg.SetDatalogFilter(dlog_slot, DATALOG_FILTER_OFF);
    return test_result;
}

static TMResultM DLOGFunctionalExec(const PinML &Pins, const std::vector<std::string> &contexts, int dlog_slot)
{
    // There is a single variation of DLOG.Functional but the performance of the datalog for digital is centered
    // in the datalog collection built into the DIGITAL driver. There are a set of DLOG.FunctionalLS statements
    // but they are not on the PIF list so omitted. Under DLOG.Functional there are two main modes, Functional 
    // Test and Scan Test each having different collection requirements. Typically in production the Functional
    // is setup for to capture a single fail per burst and to collect only Pattern information (not pin information).
    // But if Scan collection is enabled, the goal is to database multiple (thousands to millions) for feedback
    // into design of the device. The vector execution itself usually dominates the test time except on small
    // patterns so this function tests both passing and failing, both Functional and Scan, and both small and
    // Large patterns resulting in 8 contexts.
    if (contexts.size() < 8)
        return TM_FAIL;
    TMResultM result = TM_PASS, local_result = TM_PASS;
    int minor_id = 10000;
//    TestProg.SetDatalogFilter(dlog_slot, DATALOG_FILTER_ON);
    {
        local_result = DIGITAL.TestPattern("DigPatSmallP", true, TM_PASS);
        local_result = DLOG.Functional(Pins, local_result, "DLOGFunctional Dig Pass Small", UTL_VOID, UTL_VOID, minor_id++);
    }
    {
        DLOG.AccumulateResults(result, local_result);
    }
    {
        local_result = DIGITAL.TestPattern("DigPatSmallF", true, TM_FAIL);
        local_result = DLOG.Functional(Pins, local_result, "DLOGFunctional Dig Fail Small", UTL_VOID, UTL_VOID, minor_id++, ER_FAIL);
    }
    {
        DLOG.AccumulateResults(result, local_result);
    }
    {
        local_result = DIGITAL.TestPattern("ScanPatSmallP", true, TM_PASS);
        local_result = DLOG.Functional(Pins, local_result, "DLOGFunctional Scan Pass Small", UTL_VOID, UTL_VOID, minor_id++);
    }
    {
        DLOG.AccumulateResults(result, local_result);
    }
    {
        local_result = DIGITAL.TestPattern("ScanPatSmallF", true, TM_FAIL);
        local_result = DLOG.Functional(Pins, local_result, "DLOGFunctional Scan Fail Small", UTL_VOID, UTL_VOID, minor_id++, ER_FAIL);
    }
    {
        DLOG.AccumulateResults(result, local_result);
    }
    {
        local_result = DIGITAL.TestPattern("DigPatLargeP", true, TM_PASS);
        local_result = DLOG.Functional(Pins, local_result, "DLOGFunctional Dig Pass Large", UTL_VOID, UTL_VOID, minor_id++);
    }
    {
        DLOG.AccumulateResults(result, local_result);
    }
    {
        local_result = DIGITAL.TestPattern("DigPatLargeF", true, TM_FAIL);
        local_result = DLOG.Functional(Pins, local_result, "DLOGFunctional Dig Fail Large", UTL_VOID, UTL_VOID, minor_id++, ER_FAIL);
    }
    {
        DLOG.AccumulateResults(result, local_result);
    }
    {
        local_result = DIGITAL.TestPattern("ScanPatLargeP", true, TM_PASS);
        local_result = DLOG.Functional(Pins, local_result, "DLOGFunctional Scan Pass Large", UTL_VOID, UTL_VOID, minor_id++);
    }
    {
        DLOG.AccumulateResults(result, local_result);
    }
    {
        local_result = DIGITAL.TestPattern("ScanPatLargeF", true, TM_FAIL);
        local_result = DLOG.Functional(Pins, local_result, "DLOGFunctional Scan Fail Large", UTL_VOID, UTL_VOID, minor_id++, ER_FAIL);
    }
    {
        DLOG.AccumulateResults(result, local_result);
    }
//    TestProg.SetDatalogFilter(dlog_slot, DATALOG_FILTER_OFF);
    return result;
}

TEST(DoCleanup)
{
    system("rm -f /tmp/GXMSProg.std* /tmp/GXMSProg.ritdb*");
}

const int loops = 32;
const int enable_stdf = 1;
const int enable_ritfile = 2;
const int enable_ritstrm = 4;
const int enable_all_slots = enable_stdf /* | enable_ritfile | enable_ritstrm */;
extern void ev_test_event(const char *name);
extern void ev_end_test_event(const char *name);
extern void ev_end_of_lot_event();

TEST(DatalogEmulation)
{
    PinML Pins("AllPins");
    static std::vector<std::string> contexts11 { "STDFDLOGValue_S", "STDFDLOGValue_SP", "STDFDLOGValue_M", "STDFDLOGValue_MP" };
    static std::vector<std::string> contexts12 { "STDFDLOGValueLS" };
    static std::vector<std::string> contexts13 { "STDFDLOGArrayLS" };
    static std::vector<std::string> contexts14 { "STDFFunctional_DPS", "STDFFunctional_DFS", "STDFFunctional_SPS", "STDFFunctional_SFS", "STDFFunctional_DPL", "STDFFunctional_DFL", "STDFFunctional_SPL", "STDFFunctional_SFL" };
    static std::vector<std::string> contexts21 { "RITFileDLOGValue_S", "RITFileDLOGValue_SP", "RITFileDLOGValue_M", "RITFileDLOGValue_MP" };
    static std::vector<std::string> contexts22 { "RITFileDLOGValueLS" };
    static std::vector<std::string> contexts23 { "RITFileDLOGArrayLS" };
    static std::vector<std::string> contexts24 { "RITFileFunctional_DPS", "RITFileFunctional_DFS", "RITFileFunctional_SPS", "RITFileFunctional_SFS", "RITFileFunctional_DPL", "RITFileFunctional_DFL", "RITFileFunctional_SPL", "RITFileFunctional_SFL" };
    static std::vector<std::string> contexts31 { "RITStrmDLOGValue_S", "RITStrmDLOGValue_SP", "RITStrmDLOGValue_M", "RITStrmDLOGValue_MP" };
    static std::vector<std::string> contexts32 { "RITStrmDLOGValueLS" };
    static std::vector<std::string> contexts33 { "RITStrmDLOGArrayLS" };
    static std::vector<std::string> contexts34 { "RITStrmFunctional_DPS", "RITStrmFunctional_DFS", "RITStrmFunctional_SPS", "RITStrmFunctional_SFS", "RITStrmFunctional_DPL", "RITStrmFunctional_DFL", "RITStrmFunctional_SPL", "RITStrmFunctional_SFL" };
    EVO_PatSetup *setup = (EVO_PatSetup *)TR_FindSymbol("Setup1");
    CALLGRIND_START_INSTRUMENTATION;
    for (int ii = 0; ii < loops; ++ii) {
        SetDatalogEnables(enable_all_slots);		// turn them all on for start of test
        ev_test_event("my_prog");
        if (setup != NULL) {
            setup -> Execute();
            ev_RunTime.RegisterPatSetup(setup);
        }

	// STDF
        SetDatalogEnables(enable_stdf);		// Select STDF slot only
        DLOGValueExec(Pins, contexts11, 1);
        DLOGValueLSExec(Pins, contexts12, 1);
        DLOGArrayLSExec(Pins, contexts13, 1);
        DLOGFunctionalExec(Pins, contexts14, 1);
#if 0
        // RITdb File
        SetDatalogEnables(enable_ritfile);		// Select RITdb File slot only
        DLOGValueExec(Pins, contexts21, 2);
        DLOGValueLSExec(Pins, contexts22, 2);
        DLOGArrayLSExec(Pins, contexts23, 2);
        DLOGFunctionalExec(Pins, contexts24, 2);
        // RITdb Stream
        SetDatalogEnables(enable_ritstrm);		// Select RITdb Stream slot only
        DLOGValueExec(Pins, contexts31, 3);
        DLOGValueLSExec(Pins, contexts32, 3);
        DLOGArrayLSExec(Pins, contexts33, 3);
        DLOGFunctionalExec(Pins, contexts34, 3);
#endif

        SetDatalogEnables(enable_all_slots);		// turn them all on for end of test
        ev_end_test_event("my_prog");
    }
}

TEST(DoSummary)
{
    ev_end_of_lot_event();    
}

