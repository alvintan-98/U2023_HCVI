#include <Unison.h>
#include <vector>
#include "dataVectors.inc"

using namespace std;

PinM p00("P00");
PinM p01("P01");
PinM p02("P02");
PinM p03("P03");
PinM p04("P04");
PinM p05("P05");
PinM p06("P06");
PinM p07("P07");
PinM p08("P08");
PinM p09("P09");
PinM p10("P10");
PinM p11("P11");
PinM p12("P12");
PinM p13("P13");
PinM p14("P14");
PinM p15("P15");
PinM p16("P16");
PinM p17("P17");
PinM p18("P18");
PinM p19("P19");
PinM p20("P20");
PinM p21("P21");
PinM p22("P22");
PinM p23("P23");
PinML allAnalog("AllAnalog");

GlobalIntS runNumber("runNumber", IntS(-1));
IntS nLoops;
LimitTable activeLimTable;

// do this in OnInit
void incRunNumber() {
    IntS sz(intValues.size());
    runNumber.Value() = runNumber + 1;
    if (runNumber.Value() >= sz)
        runNumber.Value() = 0;
}

// do this in OnInit
void readLoopCount() {
    OpVar loopOpVar("NLoopDlogs");
    // for some reason the opvar is a float
    FloatS opVarVal;

    if (loopOpVar.GetContent().GetType() == SV_FLOAT) {
        opVarVal = loopOpVar.GetContent().GetFloatValue()[ActiveSites.Begin().GetValue()];
        nLoops = int(opVarVal);
    } else if (loopOpVar.GetContent().GetType() == SV_INT) {
        nLoops = loopOpVar.GetContent().GetIntValue()[ActiveSites.Begin().GetValue()];
    }
}

void initGlobals() {
    incRunNumber();
    readLoopCount();
    activeLimTable = TestProg.GetActiveLimitTable();
}

bool getLS(const StringS & name, LimitStruct & ls) {
    if (activeLimTable.Valid()) {
        ls = activeLimTable.FindLimit(name);
        if (ls.Valid())
            return (true);
    }
    return (false);
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// Int
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

TMResultM TestIntMLocal() {
    IntM val(110);
    IntM llim(0);
    IntM hlim(1024);
    TMResultM ret(TM_NOTEST);
    TMResultM temp(TM_NOTEST);
    int i;

    for (i = 0; i < nLoops; ++i) {
        temp = DLOG.Value(p02, val, llim, hlim, "", "IntM scalar");
        DLOG.AccumulateResults(ret, temp);
    }
    
    // make data multisite 
    llim[ActiveSites.Begin().GetValue()] = -1;
    hlim[ActiveSites.Begin().GetValue()] = 1025;
    for (SiteIter si = ActiveSites.Begin(); !si.End(); ++si) 
        val[*si] = intValues[runNumber.Value()][0][*si-1]; // use "Pin" 0 in vector
    
    for (i = 0; i < nLoops; ++i) {
        temp = DLOG.Value(UTL_VOID, val, llim, hlim, "", "IntM sited - no pin");
        DLOG.AccumulateResults(ret, temp);
    }
    
    // multiple pins
    ++val;
    for (i = 0; i < nLoops; ++i) {
        temp = DLOG.Value(p08+p09+p10+p20+p21+p22, val, llim, hlim, "", "IntM multi-pin");
        DLOG.AccumulateResults(ret, temp);
    }
    
    // pingroup
    ++val;
    for (i = 0; i < nLoops; ++i) {
        temp = DLOG.Value(allAnalog, val, llim, hlim, "", "IntM pingroup");
        DLOG.AccumulateResults(ret, temp);
    }
    
    return (ret);
}

TMResultM TestIntM1DLocal() {
    IntM1D val(6,84);
    IntM1D llim(6,9);
    IntM1D hlim(6,1200);
    TMResultM ret(TM_NOTEST);
    TMResultM temp(TM_NOTEST);
    int i;

    for (i = 0; i < nLoops; ++i) {
        temp = DLOG.Value(p02+p03+p04+p05+p06+p07, val, llim, hlim, "", "IntM1D scalar test");
        DLOG.AccumulateResults(ret, temp);
    }
    
    // one site one pin diff limits
    llim[ActiveSites.Begin().GetValue()][1] = -3;
    hlim[ActiveSites.Begin().GetValue()][1] = 1017;
    
    for (SiteIter si = ActiveSites.Begin(); !si.End(); ++si) 
        for (int pin = 0; pin < 6; ++pin)
            val[*si][pin] = intValues[runNumber.Value()][pin][*si-1];
        
    for (i = 0; i < nLoops; ++i) {
        temp = DLOG.Value(allAnalog, val, llim, hlim, "", "IntM1D test site-diff");
        DLOG.AccumulateResults(ret, temp);
    }
    
    return (ret);
}

TMResultM TestIntMStruct() {
    IntM val(110);
    TMResultM ret(TM_NOTEST);
    TMResultM temp(TM_NOTEST);
    LimitStruct ls;
    int i;

    if (getLS("IntMTest1", ls)) {
        // no loop b/c looping limit struct gets repeated test #, which is a no-no
        temp = DLOG.ValueLS(p02, val, ls);
        DLOG.AccumulateResults(ret, temp);
    }
    
    for (SiteIter si = ActiveSites.Begin(); !si.End(); ++si) 
        val[*si] = intValues[runNumber.Value()][0][*si-1]; // use "Pin" 0 in vector
    
    if (getLS("IntMTest2", ls)) {
        temp = DLOG.ValueLS(val, ls);
        DLOG.AccumulateResults(ret, temp);
    }
    
    // multiple pins
    ++val;
    if (getLS("IntMTest3", ls)) {
        temp = DLOG.ValueLS(p08+p09+p10+p20+p21+p22, val, ls);
        DLOG.AccumulateResults(ret, temp);
    }
    
    // pingroup
    ++val;
    if (getLS("IntMTest4", ls)) {
        temp = DLOG.ValueLS(allAnalog, val, ls);
        DLOG.AccumulateResults(ret, temp);
    }
    
    return (ret);
}

TMResultM TestIntM1DStruct() {
    IntM1D val(6,84);
    TMResultM ret(TM_NOTEST);
    TMResultM temp(TM_NOTEST);
    LimitStruct ls;
    int i;
    
    if (getLS("IntM1DTest1", ls)) {
        temp = DLOG.ValueLS(p02+p03+p04+p05+p06+p07, val, ls);
        DLOG.AccumulateResults(ret, temp);
    }

    for (SiteIter si = ActiveSites.Begin(); !si.End(); ++si) 
        for (int pin = 0; pin < 6; ++pin)
            val[*si][pin] = intValues[runNumber.Value()][pin][*si-1];
        
    if (getLS("IntM1DTest2", ls)) {
        temp = DLOG.ValueLS(allAnalog, val, ls);
        DLOG.AccumulateResults(ret, temp);
    }
    
    
    return (ret);
}

TMResultM TestIntArrayOfM1DStruct() {
    ArrayOfBasicVar arrM1D(3);
    ArrayOfPinML  arrPML(3);
    IntM1D val(3,84);
    TMResultM ret(TM_NOTEST);
    TMResultM temp(TM_NOTEST);
    LimitStruct ls;
    int i;
    
    for (i=0; i < 3; ++i) {
        for (SiteIter si = ActiveSites.Begin(); !si.End(); ++si) {
            for (int j = 0; j < 3; ++j) {
                val[*si][j] = intValues[runNumber.Value()][i*3+j][*si-1];
            }
        }
        arrM1D[i] = val;
        arrPML[i] = p00+p01+p02;
    }
    
    if (getLS("IntArrM1DTest1", ls)) {
        temp = DLOG.ArrayLS(arrPML, arrM1D, ls,true);
        DLOG.AccumulateResults(ret, temp);
    }
    
    return (ret);

}

TMResultM TestInt() {
    TMResultM ret = TestIntMLocal();
    DLOG.AccumulateResults(ret, TestIntM1DLocal());
    DLOG.AccumulateResults(ret, TestIntMStruct());
    DLOG.AccumulateResults(ret, TestIntM1DStruct());
    DLOG.AccumulateResults(ret, TestIntArrayOfM1DStruct());
    return (ret);
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// Unsigned
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////


TMResultM TestUnsignedMLocal() {
    UnsignedM val(512);
    UnsignedM llim(128);
    UnsignedM hlim(768);
    TMResultM ret(TM_NOTEST);
    TMResultM temp(TM_NOTEST);
    int i;

    for (i = 0; i < nLoops; ++i) {
        temp = DLOG.Value(p20, val, llim, hlim, "", "UnsignedM scalar");
        DLOG.AccumulateResults(ret, temp);
    }
    
    // make data multisite 
    llim[ActiveSites.Begin().GetValue()] = 510;
    hlim[ActiveSites.Begin().GetValue()] = 800;
    for (SiteIter si = ActiveSites.Begin(); !si.End(); ++si) 
        val[*si] = unsignedValues[runNumber.Value()][0][*si-1]; // use "Pin" 0 in vector
    
    for (i = 0; i < nLoops; ++i) {
        temp = DLOG.Value(UTL_VOID, val, llim, hlim, "", "UnsignedM sited - no pin");
        DLOG.AccumulateResults(ret, temp);
    }
    
    // multiple pins
    ++val;
    for (i = 0; i < nLoops; ++i) {
        temp = DLOG.Value(p08+p09+p10+p20+p21+p22, val, llim, hlim, "", "UnsignedM multi-pin");
        DLOG.AccumulateResults(ret, temp);
    }
    
    // pingroup
    ++val;
    for (i = 0; i < nLoops; ++i) {
        temp = DLOG.Value(allAnalog, val, llim, hlim, "", "UnsignedM pingroup");
        DLOG.AccumulateResults(ret, temp);
    }
    
    // No limits (informational)
    val += 99;
    for (i = 0; i < nLoops; ++i) {
        temp = DLOG.Value(val, UTL_VOID, UTL_VOID, "", "UnsignedM Data only");
        DLOG.AccumulateResults(ret, temp);
    }
    
    return (ret);
}

TMResultM TestUnsignedM1DLocal() {
    UnsignedM1D val(6,382);
    UnsignedM1D llim(6,120);
    UnsignedM1D hlim(6,749);
    TMResultM ret(TM_NOTEST);
    TMResultM temp(TM_NOTEST);
    int i;

    for (i = 0; i < nLoops; ++i) {
        temp = DLOG.Value(p02+p03+p04+p05+p06+p07, val, llim, hlim, "", "UnsignedM1D scalar test");
        DLOG.AccumulateResults(ret, temp);
    }
    
    // one site one pin diff limits
    llim[ActiveSites.Begin().GetValue()][1] = 113;
    hlim[ActiveSites.Begin().GetValue()][1] = 788;
    
    for (SiteIter si = ActiveSites.Begin(); !si.End(); ++si) 
        for (int pin = 0; pin < 6; ++pin)
            val[*si][pin] = unsignedValues[runNumber.Value()][pin][*si-1];
        
    for (i = 0; i < nLoops; ++i) {
        temp = DLOG.Value(allAnalog, val, llim, hlim, "", "UnsignedM1D test site-diff");
        DLOG.AccumulateResults(ret, temp);
    }
    
    return (ret);
}

TMResultM TestUnsignedMStruct() {
    UnsignedM val(200);
    TMResultM ret(TM_NOTEST);
    TMResultM temp(TM_NOTEST);
    LimitStruct ls;
    int i;

    if (getLS("UnsignedMTest1", ls)) {
        // no loop b/c looping limit struct gets repeated test #, which is a no-no
        temp = DLOG.ValueLS(p02, val, ls);
        DLOG.AccumulateResults(ret, temp);
    }
    
    for (SiteIter si = ActiveSites.Begin(); !si.End(); ++si) 
        val[*si] = unsignedValues[runNumber.Value()][0][*si-1]; // use "Pin" 0 in vector
    
    if (getLS("UnsignedMTest2", ls)) {
        temp = DLOG.ValueLS(val, ls);
        DLOG.AccumulateResults(ret, temp);
    }
    
    // multiple pins
    ++val;
    if (getLS("UnsignedMTest3", ls)) {
        temp = DLOG.ValueLS(p08+p09+p13+p20+p21+p22, val, ls);
        DLOG.AccumulateResults(ret, temp);
    }
    
    // pingroup
    ++val;
    if (getLS("UnsignedMTest4", ls)) {
        temp = DLOG.ValueLS(allAnalog, val, ls);
        DLOG.AccumulateResults(ret, temp);
    }
    
    return (ret);
}

TMResultM TestUnsignedM1DStruct() {
    UnsignedM1D val(6,484);
    TMResultM ret(TM_NOTEST);
    TMResultM temp(TM_NOTEST);
    LimitStruct ls;
    int i;
    
    if (getLS("UnsignedM1DTest1", ls)) {
        temp = DLOG.ValueLS(p02+p03+p14+p05+p06+p07, val, ls);
        DLOG.AccumulateResults(ret, temp);
    }

    for (SiteIter si = ActiveSites.Begin(); !si.End(); ++si) 
        for (int pin = 0; pin < 6; ++pin)
            val[*si][pin] = unsignedValues[runNumber.Value()][pin][*si-1];
        
    if (getLS("UnsignedM1DTest2", ls)) {
        temp = DLOG.ValueLS(allAnalog, val, ls);
        DLOG.AccumulateResults(ret, temp);
    }
    
    
    return (ret);
}

TMResultM TestUnsignedArrayOfM1DStruct() {
    ArrayOfBasicVar arrM1D(3);
    ArrayOfPinML  arrPML(3);
    UnsignedM1D val(3,417);
    TMResultM ret(TM_NOTEST);
    TMResultM temp(TM_NOTEST);
    LimitStruct ls;
    int i;
    
    for (i=0; i < 3; ++i) {
        for (SiteIter si = ActiveSites.Begin(); !si.End(); ++si) {
            for (int j = 0; j < 3; ++j) {
                val[*si][j] = unsignedValues[runNumber.Value()][i*3+j][*si-1];
            }
        }
        arrM1D[i] = val;
        arrPML[i] = p00+p01+p05;
    }
    
    if (getLS("UnsignedArrM1DTest1", ls)) {
        temp = DLOG.ArrayLS(arrPML, arrM1D, ls,true);
        DLOG.AccumulateResults(ret, temp);
    }
    
    return (ret);

}

TMResultM TestUnsigned() {
    TMResultM ret = TestUnsignedMLocal();
    DLOG.AccumulateResults(ret, TestUnsignedM1DLocal());
    DLOG.AccumulateResults(ret, TestUnsignedMStruct());
    DLOG.AccumulateResults(ret, TestUnsignedM1DStruct());
    DLOG.AccumulateResults(ret, TestUnsignedArrayOfM1DStruct());
    return (ret);
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// Float 
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////


TMResultM TestFloatMLocal() {
    FloatM val(1pA);
    FloatM llim(-1pA);
    FloatM hlim(100nA);
    TMResultM ret(TM_NOTEST);
    TMResultM temp(TM_NOTEST);
    int i;

    for (i = 0; i < nLoops; ++i) {
        temp = DLOG.Value(p20, val, llim, hlim, "", "FloatM scalar");
        DLOG.AccumulateResults(ret, temp);
    }
    
    // make data multisite 
    llim[ActiveSites.Begin().GetValue()] = -1.1pA;
    hlim[ActiveSites.Begin().GetValue()] = 10nA;
    for (SiteIter si = ActiveSites.Begin(); !si.End(); ++si) 
        val[*si] = floatTinyValues[runNumber.Value()][0][*si-1]; // use "Pin" 0 in vector
    
    for (i = 0; i < nLoops; ++i) {
        temp = DLOG.Value(UTL_VOID, val, llim, hlim, "nA", "FloatM tiny sited - no pin");
        DLOG.AccumulateResults(ret, temp);
    }
    
    // multiple pins
    val+= 1nA;
    for (i = 0; i < nLoops; ++i) {
        temp = DLOG.Value(p08+p09+p10+p20+p21+p22, val, llim, hlim, "", "FloatM multi-pin");
        DLOG.AccumulateResults(ret, temp);
    }
    
    // pingroup
    val+=1nA;
    for (i = 0; i < nLoops; ++i) {
        temp = DLOG.Value(allAnalog, val, llim, hlim, "", "FloatM pingroup");
        DLOG.AccumulateResults(ret, temp);
    }
    
    llim = 70GHz;
    hlim = 80GHz;
    for (SiteIter si = ActiveSites.Begin(); !si.End(); ++si) 
        val[*si] = floatLargeValues[runNumber.Value()][0][*si-1]; // use "Pin" 0 in vector
    
    for (i = 0; i < nLoops; ++i) {
        temp = DLOG.Value(val, llim, hlim, "", "FloatM large no unit");
        temp = DLOG.Value(val, llim, hlim, "GHz", "FloatM large unit");
        DLOG.AccumulateResults(ret, temp);
    }
    
    return (ret);
}

TMResultM TestFloatM1DLocal() {
    FloatM1D val(6,10mA);
    FloatM1D llim(6,5mA);
    FloatM1D hlim(6,15mA);
    TMResultM ret(TM_NOTEST);
    TMResultM temp(TM_NOTEST);
    int i;

    for (i = 0; i < nLoops; ++i) {
        temp = DLOG.Value(p02+p03+p04+p05+p06+p07, val, llim, hlim, "=mA", "FloatM1D scalar test");
        DLOG.AccumulateResults(ret, temp);
    }
    
    // one site one pin diff limits
    hlim[ActiveSites.Begin().GetValue()][1] = 15.5mA;
    
    for (SiteIter si = ActiveSites.Begin(); !si.End(); ++si) 
        for (int pin = 0; pin < 6; ++pin)
            val[*si][pin] = floatmAValues[runNumber.Value()][pin][*si-1];
        
    for (i = 0; i < nLoops; ++i) {
        temp = DLOG.Value(allAnalog, val, UTL_VOID, hlim, "", "FloatM1D test site-diff");
        DLOG.AccumulateResults(ret, temp);
    }
    
    return (ret);
}

TMResultM TestFloatMStruct() {
    FloatM val(2.4V);
    TMResultM ret(TM_NOTEST);
    TMResultM temp(TM_NOTEST);
    LimitStruct ls;
    int i;

    if (getLS("FloatMTest1", ls)) {
        // no loop b/c looping limit struct gets repeated test #, which is a no-no
        temp = DLOG.ValueLS(p02, val, ls);
        DLOG.AccumulateResults(ret, temp);
    }
    
    for (SiteIter si = ActiveSites.Begin(); !si.End(); ++si) 
        val[*si] = floatVValues[runNumber.Value()][0][*si-1]; // use "Pin" 0 in vector
    
    if (getLS("FloatMTest2", ls)) {
        temp = DLOG.ValueLS(val, ls);
        DLOG.AccumulateResults(ret, temp);
    }
    
    // multiple pins
    val += 0.03;
    if (getLS("FloatMTest3", ls)) {
        temp = DLOG.ValueLS(p08+p09+p13+p20+p21+p22, val, ls);
        DLOG.AccumulateResults(ret, temp);
    }
    
    // pingroup
    val += 0.01;
    if (getLS("FloatMTest4", ls)) {
        temp = DLOG.ValueLS(allAnalog, val, ls);
        DLOG.AccumulateResults(ret, temp);
    }
    
    return (ret);
}

TMResultM TestFloatM1DStruct() {
    FloatM1D val(6,2.6V);
    TMResultM ret(TM_NOTEST);
    TMResultM temp(TM_NOTEST);
    LimitStruct ls;
    int i;
    
    if (getLS("FloatM1DTest1", ls)) {
        temp = DLOG.ValueLS(p02+p03+p14+p05+p06+p07, val, ls);
        DLOG.AccumulateResults(ret, temp);
    }

    for (SiteIter si = ActiveSites.Begin(); !si.End(); ++si) 
        for (int pin = 0; pin < 6; ++pin)
            val[*si][pin] = floatVValues[runNumber.Value()][pin][*si-1];
        
    if (getLS("FloatM1DTest2", ls)) {
        temp = DLOG.ValueLS(allAnalog, val, ls);
        DLOG.AccumulateResults(ret, temp);
    }
    
    
    return (ret);
}

TMResultM TestFloatArrayOfM1DStruct() {
    ArrayOfBasicVar arrM1D(3);
    ArrayOfPinML  arrPML(3);
    FloatM1D val(3,10nA);
    TMResultM ret(TM_NOTEST);
    TMResultM temp(TM_NOTEST);
    LimitStruct ls;
    int i;
    
    for (i=0; i < 3; ++i) {
        for (SiteIter si = ActiveSites.Begin(); !si.End(); ++si) {
            for (int j = 0; j < 3; ++j) {
                val[*si][j] = floatTinyValues[runNumber.Value()][i*3+j][*si-1];
            }
        }
        arrM1D[i] = val;
        arrPML[i] = p00+p01+p05;
    }
    
    if (getLS("FloatArrM1DTest1", ls)) {
        temp = DLOG.ArrayLS(arrPML, arrM1D, ls,true);
        DLOG.AccumulateResults(ret, temp);
    }
    
    return (ret);

}

TMResultM TestFloat() {
    TMResultM ret = TestFloatMLocal();
    DLOG.AccumulateResults(ret, TestFloatM1DLocal());
    DLOG.AccumulateResults(ret, TestFloatMStruct());
    DLOG.AccumulateResults(ret, TestFloatM1DStruct());
    DLOG.AccumulateResults(ret, TestFloatArrayOfM1DStruct());
    return (ret);
}

TMResultM DowngradeBinCheck() {
    FloatM val(122MHz);
    TMResultM ret(TM_NOTEST);
    LimitStruct ls;
    
    for (SiteIter si = ActiveSites.Begin(); !si.End(); ++si) {
        val[*si] = floatFreqValues[runNumber.Value()][0][*si-1];
    }
    
    if (getLS("FreqLim", ls)) {
        ret = DLOG.ValueLS(val, ls);
    }
    
    return(ret);
}

