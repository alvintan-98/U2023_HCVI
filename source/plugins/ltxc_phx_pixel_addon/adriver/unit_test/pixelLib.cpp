/*************************************************************************\
* (c) Copyright 2018-2018, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/
#ifndef RUNTIMEDATA_HXX
#include "RunTimeData.hxx"
#endif

#include "UnisonDriver.h"
#include "plugins/ltxc_phx_pixel_addon/adriver/include/PixelAdd.h"
#include "XDB/Phoenix/derived/registers/PHX_PD1.h"
#include "unit_test/LtxUtso.h"
#include "testerbus/manager/TesterBusIf.h"

using namespace LTXC;

namespace {
    double const PD_VRANGE_10V = 10.0;
    double const PD_VRANGE_20V = 20.0;
    double const PD_FORCEV_LSB = 10.5 / 32768.0; // 10V range
    double const PD_FORCEV_HV_LSB = 30.06 / 262144.0; // 30V range

    bool isSim()
    {
        return LTXC::Core::TesterBusIf().isSimMode();
    }

    void Breakpoint(char const *BPName, char const *detail) {
        if (RunTime.BreakpointActive(BPName)) {
            StringS UserStr = "At Breakpoint: ";
            UserStr += BPName;
            UserStr += " :: ";
            UserStr += detail;
            RunTime.Breakpoint(BPName, UserStr);
        }
    }
    const Core::Resource &GetAllPixelResources()
    {
        static bool buildResource = true;
        static LTXC::Core::Resource allPixelResource;
        if (buildResource == true) {
            buildResource = false;
            allPixelResource |= LTXC::Core::Resource("PD1");
            allPixelResource |= LTXC::Core::Resource("PD2");
        }
        return (allPixelResource);
    }
    
    bool isPD2(PinML &pins)
    {
        // Determine if running PD2x then also test 20V range, else use 10V range
        static bool doneCheck = false;
        static bool isPD2Inst = false;
        if (!doneCheck) {
            utl_IPinML iPins = UTL_GetInternalPinML(pins);
            int PD2HWType = UTL_DRIVER_MANAGER::GetDriverManager()->GetHardwareType("PD2");
            for (utl_IPinMLIter piter = iPins.Begin(); !piter.End(); ++piter) {
                if (piter->GetHardwareType() == PD2HWType)  
                {
                    isPD2Inst = true;
                    break;
                }
            }
            doneCheck = true;
        }
        return isPD2Inst;
    }  
 
    int isDebug() {
        static int debug = !!::getenv("PDADD_DEBUG");
        return debug;
    }
    void DumpDebug0(std::string const &str) {
        if (isDebug()) {
            static char const padding[] = "********************";
            // : "----------");
            std::cout << "\n" << padding << " " << str << " " << padding << std::endl;
        }
    }
    void DumpDebug1(std::string const &str) {
        if (isDebug()) {
            static char const padding[] = "----------";
            std::cout << padding << " " << str << padding << std::endl;
        }
    }

    void DumpUnsignedM(UnsignedM const &result) {
        if (isDebug() > 1)   
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) 
                std::cout << "Site_" << *siteItr << ": " << result[*siteItr]<<std::endl;

    }
    void DumpStringM(StringM const &result) {
        if (isDebug() > 1)
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) 
                std::cout << "Site_" << *siteItr << ": " << result[*siteItr]<<std::endl;
    
    }
    
    void DumpSamplesM1D(PinML &pin, FloatM1D const &fresult1D) {
        if (isDebug() > 1)
            for (int pdx(0); pdx < fresult1D.GetSize(); ++pdx)
              std::cout<<pin[pdx]<<": ("<<fresult1D[pdx]<<")"<<std::endl;
    }

    void DumpUnsignedM1D(PinML &pin, UnsignedM1D const &result1D) {
        if (isDebug() > 1)
            for (int pdx(0); pdx < result1D.GetSize(); ++pdx)
              std::cout<<pin[pdx]<<": ("<<result1D[pdx]<<")"<<std::endl;
    }

    void DumpSamplesM2D(PinML &pin, FloatM2D const &fresult2D) {
        if (isDebug() > 1) {
            for (int pdx(0); pdx < fresult2D.GetSize(2); ++pdx) {
              std::cout<<pin[pdx] <<": ";
              for (int idx(0); idx < fresult2D.GetSize(1); ++idx)
                 std::cout<<"("<<fresult2D[pdx][idx]<<")";
              std::cout<<std::endl;
            }
        }
    }
    void DumpLevelsData(PinML &pins) {
        if (isDebug() > 1) {

            cout << "VOL = " << PDADD.GetVol(pins) << endl;
            cout << "VOH = " << PDADD.GetVoh(pins) << endl;
            cout << "Force = " << VI.GetForceV(pins) << endl; 
        }   
    }
    
    void cleanVectorMemory()
    {
        int vecData[1024][20];  // 1K vecs of 20words per vec
        int bufSize = 1024 * 20;
        memset(vecData, 0xffffffff, sizeof(int) * bufSize);   // default to DONT CARE        
        const Core::Resource pdRsrcs = GetAllPixelResources();
        Core::Register &reg = Core::HWContext::getCurrentThreadHWContext().getRegister();
        for (Core::SegmentRsrcIter segItr(pdRsrcs); !segItr.atEnd(); ++segItr) 
        {
            reg.setResource(*segItr);
            reg.write(LTXC::PHX_PD1::SEG1::PDIG::CMP_MEM_P, 0);
            Cosmos::ConstArrayOfInt data((int *)vecData, bufSize, false);
            reg.dmaWrite(LTXC::PHX_PD1::SEG1::PDIG::CMP_MEM, data);
        }    
    }
} // namespace

// Test the default status values
// Defaults are tested after testprogram load and again after start-of-test
// CHECK_EQUAL() may be used as defaults are never rounded
TEST(Defaults)
{
    DumpDebug0("Defaults");
    // run on simulator EUT only
    if (!isSim())
    return;
    
    PinML pins("pgAll");  
    FloatM1D expectVal(pins.GetNumPins(), 0.0);  
    CHECK_CLOSE(expectVal, PDADD.GetVoh(pins), 10e-3);
    CHECK_CLOSE(expectVal, PDADD.GetVol(pins), 10e-3); 
    CHECK_EQUAL(TM_PASS, PDADD.GetPatternResult(TM_PASS));   
    CHECK_EQUAL(TM_NOTEST, PDADD.GetPatternResult(TM_NOTEST));   
    CHECK_EQUAL(0, PDADD.ReadExecCount(pins));
    UnsignedM1D results;
    UnsignedM1D simRes(pins.GetNumPins(), 4);
    PDADD.ReadFailCounter(pins, results, simRes);
    CHECK_EQUAL(simRes, results);
    UnsignedM offset(0);
    std::string str(pins.GetNumPins(), '.');
    StringM expStr(str.c_str());
    StringM datalogStr;
    PDADD.ReadDatalogString(pins, offset, datalogStr);
    CHECK_EQUAL(0, offset);
    CHECK_EQUAL(expStr, datalogStr);
}


// Negative test of routines
// Test Error message expected from APIs (exception path in routines)
// Refer to section Unit Test support in
// http://pdeng.ltx.com/projects/UTL/Worksheets/ErrorHandlingConcept.pdf
// to generate pixelEUT.err gold file
//   pixelEUT.ut
TEST(NegativeTests)
{
    DumpDebug0("NegativeTests");
    if (!isSim()) return;
    FloatM invalidPD2value(8.0);
    invalidPD2value[SITE_2] = 25.0;
    FloatM invalidPD1Value(12.0);
    FloatM invalidNeg(-12.0);
    FloatM invalidRange(10.0);
    invalidRange[SITE_2] = 20.0;
    FloatM invalidVohForRange10V(4.0);
    invalidVohForRange10V[SITE_2] = 12.0;
    FloatM invalidVolForRange20V(-2.0);
    PinML pins("pgAll");
    PinML contPins("pgCont");
    PinML leakPins("pgLeak");
    PinML allPins = contPins + leakPins;
    
    PDADD.SetVol(pins, invalidPD1Value);
    PDADD.SetVoh(pins, invalidPD1Value);
    PDADD.SetVohVol(pins, invalidPD1Value, invalidPD1Value);
    PDADD.SetVoh(pins, invalidPD2value);
    PDADD.SetVol(pins, invalidPD2value);
    PDADD.SetVohVol(pins, invalidPD2value, invalidPD2value);
    PDADD.SetVol(pins, invalidNeg);
    PDADD.SetVoh(pins, invalidNeg);
    PDADD.SetVohVol(pins, invalidNeg, invalidNeg);
    
    VI.SetMeasureVRange(pins, 10.0);
    PDADD.SetVoh(pins, invalidVohForRange10V);

    VI.SetMeasureVRange(pins, invalidRange);
    PDADD.SetVol(pins, invalidVolForRange20V);
    
    StringS patName("MyPat");        
    UnsignedS2D patData(pins.GetNumPins(), 3, 1);

    // Fail as request larger than memory size
    PDADD.AllocatePattern("largePat", pins, 1030);

    CHECK_EQUAL(true, PDADD.AllocatePattern(patName, pins, 3));   
    // return false when patName is already allocated 
    CHECK_EQUAL(false, PDADD.AllocatePattern(patName, pins, 3));  
    
    const char *patNameArr[] = {"Pat1", "Pat2", "Pat3"};
    const char *patNameArrErr[] = {"Pat1", "MyPat", "Pat3"};
    int sizes[3] = { 3, 6, 9};
    int sizesErr[2] = { 2, 4 };
    UnsignedS2D pat1Dat(pins.GetNumPins(), 2, 0);
    UnsignedS2D pat2Dat(pins.GetNumPins(), 4, 2);
    UnsignedS2D pat3Dat(pins.GetNumPins(), 6, 0);           
       
    // fail as the size of patNameArr is not the same as sizes
    CHECK_EQUAL(false, PDADD.AllocatePattern(patNameArr, pins, sizesErr));

    // fail as one of the patterbn in pattern list is already allocated    
    CHECK_EQUAL(false, PDADD.AllocatePattern(patNameArrErr, pins, sizes));
    
    // fail as pattern has not allocated or load
    PDADD.EnablePattern("abc");
     
    PDADD.LoadPattern(patName, pins, patData);
    // fail load as allocated pins are different with loaded pins
    PDADD.LoadPattern(patName, allPins, patData);
    // fail load as pins dimension size does not equal the number of pins in Pins parameter 
    PDADD.LoadPattern(patName, contPins, patData);
    
    PDADD.LoadPattern(patName, pins, patData);
    PDADD.DeallocatePattern(patName);
    // fail as YourPat is not allocated yet
    PDADD.LoadPattern("YourPat", pins, patData);
    PDADD.DeallocatePattern(patName);
    for (int pat = 0; pat < 3; ++pat)
        PDADD.DeallocatePattern(patNameArr[pat]); 
    
}

TEST(VohVol)
{
    DumpDebug0("VohVol");
    PinML pins("pgAll");
    VI.SetMeasureVRange(pins, PD_VRANGE_10V);
    PDADD.SetVoh(pins, 9.0);
    PDADD.SetVol(pins, -2.0);
    CHECK_CLOSE(9.0, PDADD.GetVoh(pins), 10e-3);
    CHECK_CLOSE(-2.0, PDADD.GetVol(pins), 10e-3);
    PDADD.SetVohVol(pins, 8.0, 5.0);
    CHECK_CLOSE(8.0, PDADD.GetVoh(pins), 10e-3);
    CHECK_CLOSE(5.0, PDADD.GetVol(pins), 10e-3);
    PDADD.SetVohVol(pins, 0.0, 0.0);
    CHECK_CLOSE(0.0, PDADD.GetVoh(pins), 10e-3);
    CHECK_CLOSE(0.0, PDADD.GetVol(pins), 10e-3);
    
    FloatM1D vMRange(pins.GetNumPins(), PD_VRANGE_10V);
    FloatM voh(8.0);
    if (isSim())
    {
        for ( int p = 0; p < pins.GetNumPins(); p++) 
            vMRange[SITE_1][p] = PD_VRANGE_10V;
        voh[SITE_1] = 7.0;
    }
    else if (isPD2(pins))
    {
        voh = 15.0;
        vMRange = PD_VRANGE_20V;
    }

    VI.SetMeasureVRange(pins, vMRange);
    PDADD.SetVoh(pins, voh);
    PDADD.SetVol(pins, 2.0);
    CHECK_CLOSE(voh, PDADD.GetVoh(pins), 10e-3);
    CHECK_CLOSE(2.0, PDADD.GetVol(pins), 10e-3);
    VI.SetMeasureVRange(pins, PD_VRANGE_10V);
    PDADD.SetVohVol(pins, 0.0, 0.0);
    CHECK_CLOSE(0.0, PDADD.GetVoh(pins), 10e-3);
    CHECK_CLOSE(0.0, PDADD.GetVol(pins), 10e-3);
    
}


TEST(Pattern)
{
    DumpDebug0("Pattern");   
    cleanVectorMemory();
          
    PinML pins("pgAll");
    PinML contPins("pgContPins");
    StringS patName("MyPat");
    const char *patNameArr[] = {"Pat1", "Pat2", "Pat3"};
    int sizes[3] = { 6, 4, 20 };
    UnsignedS2D patData(pins.GetNumPins(), 3, 0);
    UnsignedS2D pat1Dat(pins.GetNumPins(), 6, 0); // pass, mask no compare
    UnsignedS2D pat2Dat(pins.GetNumPins(), 4, 1); // fail expect low, but midpoint
    UnsignedS2D pat3Dat(pins.GetNumPins(), 20, 0); // fail on second vec due to exp hi, but midpoint 
    pat3Dat[0][1] = pat3Dat[1][1] = pat3Dat[2][1] = pat3Dat[3][1] = pat3Dat[4][1] = pat3Dat[5][1] = 3;
    pat3Dat[0][3] = pat3Dat[1][3] = pat3Dat[2][3] = pat3Dat[3][3] = pat3Dat[4][3] = pat3Dat[5][3] = 3;
    pat3Dat[8][1] = pat3Dat[9][2] = pat3Dat[10][3] = pat3Dat[11][4] = pat3Dat[12][4] = pat3Dat[13][4] = 3;
    pat3Dat[16][1] = pat3Dat[17][1] = pat3Dat[18][2] = pat3Dat[19][2] = pat3Dat[20][5] = pat3Dat[21][5] = 3;
    
    CHECK_EQUAL(true, PDADD.AllocatePattern(patName, pins, 3));    
    PDADD.LoadPattern(patName, pins, patData);
    Breakpoint("AfterTest", "LoadPattern()");
    
    PDADD.EnablePattern(patName); 
    Breakpoint("AfterTest", "EnablePattern()");
    PDADD.EnablePattern(UTL_VOID);      
    
    CHECK_EQUAL(true, PDADD.AllocatePattern(patNameArr, pins, sizes));
    unsigned testPointHi(5.0);
    unsigned testPointLo(2.0);
    unsigned forceVal(5.0);
    
    int numActiveSites = ActiveSites.GetNumSites();
    UnsignedM1D iresult1D(pins.GetNumPins(), 0);
    unsigned isamples;
    double measDelay(10e-6);
    double finterval(10e-6);
    VI.SetMeasureVRange(pins, PD_VRANGE_10V);    
    PDADD.SetVohVol(pins, 6.0, 3.0);   // 6.0, 1.0
    FloatM1D expVol(pins.GetNumPins(), 3.0);
    FloatM1D expVoh(pins.GetNumPins(), 6.0);
    CHECK_CLOSE(expVol, PDADD.GetVol(pins), 10e-3);
    CHECK_CLOSE(expVoh, PDADD.GetVoh(pins), 10e-3);

    PDADD.LoadPattern(patNameArr[0], pins, pat1Dat);
    PDADD.LoadPattern(patNameArr[1], pins, pat2Dat);
    PDADD.LoadPattern(patNameArr[2], pins, pat3Dat);
    Breakpoint("AfterTest", "LoadPattern()");
       
    for (int pat = 0; pat < 3; ++pat)
    {
        PinML pins("pgAll");
        VI.SetSource(pins, VI_SOURCE_LOAD_CONTINUITY);
        VI.ForceV(pins, forceVal);   
        DumpLevelsData(pins);             
        std::cout << "==================================" << std::endl;
        std::cout << "Running pattern " << patNameArr[pat] << " pins = " << pins.GetName() << std::endl;
        std::cout << "==================================" << std::endl;

        PDADD.EnablePattern(patNameArr[pat], contPins);
        Breakpoint("AfterTest", "EnablePattern()"); 
           
        DumpDebug1("StartMeasure(VI_MEASURE_V_SEQUENTIAL_CONTINUITY, VI_MEASURE_SAMPLES) start ");
        isamples = sizes[pat]; 
        FloatM2D fresult2D;
        FloatM2D fresult2Dexp(pins.GetNumPins(), isamples, forceVal);
        VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL);
        VI.SetMeasureDelay(pins, measDelay);
        VI.StartMeasure(pins, VI_MEASURE_V, VI_MEASURE_SAMPLES, 10.0, isamples, 10e-6);
        VI.ReadMeasureSamples(pins, fresult2D, fresult2Dexp);
        if (!isSim()) {
            DumpSamplesM2D(pins, fresult2D);
            CHECK_CLOSE(fresult2Dexp, fresult2D, 0.25);
        }

        if (!isSim()) CHECK_EQUAL(isamples, PDADD.ReadExecCount(pins));
        TMResultM simRes(TM_PASS);
        TMResultM patRes;
        patRes = PDADD.GetPatternResult(simRes);
        if (!isSim()) CHECK_EQUAL(patRes, (pat == 0) ? simRes : TM_FAIL);
        
        Breakpoint("AfterTest", "GetPatternResult()");

        UnsignedM1D failCntValue(pins.GetNumPins());
        UnsignedM1D failCntSim(pins.GetNumPins(), 0);
        PDADD.ReadFailCounter(pins, failCntValue, failCntSim);
        if (pat == 1) {
            for ( int i = 0; i < pins.GetNumPins(); i++) 
                if (i % 8 < 4)    
                    failCntSim[SITE_1][i] = failCntSim[SITE_2][i] = 4;
        }     
        else if (pat == 2) {
            for ( int i = 0; i < pins.GetNumPins(); i++) {  
                if (i < 4) 
                    failCntSim[SITE_1][i] = failCntSim[SITE_2][i] = 2;
                else if (i < 20 && (i % 8 < 4) )
                    failCntSim[SITE_1][i] = failCntSim[SITE_2][i] = 1;
                else 
                    failCntSim[SITE_1][i] = failCntSim[SITE_2][i] = 0;
            } 
            
        }
        if (!isSim()) CHECK_EQUAL(failCntSim, failCntValue);
        Breakpoint("AfterTest", "ReadFailCounter()");
        
        DumpUnsignedM1D(pins, failCntValue);
        
        UnsignedM1D States(pins.GetNumPins(), 0);
        UnsignedM1D SimStates(pins.GetNumPins(), 999); // default to unknown state
        switch(pat) {
        case 1:
            {
                for ( int p = 0; p < pins.GetNumPins(); p++) {  
                    if (p%8 < 4) {
                        SimStates[SITE_1][p] = SimStates[SITE_2][p] = 0x10;
                    }
                } 
            }
            break;
        case 2:
            {
                std::set<int> failingPinsFirstVec {0, 1, 2, 3, 8, 16, 17};
                for (std::set<int>::iterator pi=failingPinsFirstVec.begin(); pi != failingPinsFirstVec.end(); pi++) {
                    int pinIndex = *pi;
                    SimStates[SITE_1][pinIndex] = SimStates[SITE_2][pinIndex] = 0x10;
                }
            }
            break;
        }
        UnsignedM Offset(0), OffsetSim(0);
        StringM DatalogStr;
        PDADD.ReadDatalogStates(pins, Offset, States, SimStates);
        Breakpoint("AfterTest", "ReadDatalogStates()");
        
        if (pat == 0)
           OffsetSim = sizes[0];
        else if (pat == 2) 
           OffsetSim = 1;
        if (!isSim()) CHECK_EQUAL(OffsetSim, Offset);

        CHECK_EQUAL(SimStates, States);
        DumpDebug0("ReadStates() Dump");
        DumpUnsignedM1D(pins, States);
        DumpDebug0("ReadStatesExp() Dump");
        DumpUnsignedM1D(pins, SimStates);
        DumpUnsignedM(Offset);
        
        PDADD.ReadDatalogString(pins, Offset, DatalogStr);
        if (!isSim())
        {
            if (pat == 0)
                CHECK_EQUAL("..........................................", DatalogStr);
            else if (pat == 1) 
                CHECK_EQUAL("FFFF....FFFF....FFFF....FFFF....FFFF....FF", DatalogStr);
            else
                CHECK_EQUAL("FFFF....F.......FF........................", DatalogStr);
        }
        DumpUnsignedM(Offset);
        DumpStringM(DatalogStr);
        Breakpoint("AfterTest", "ReadDatalogString()");        
            
        PDADD.EnablePattern(UTL_VOID);
    }    
    VI.ForceV(pins, testPointHi);
    isamples = 30;
    FloatM2D fresult2D(pins.GetNumPins(), isamples , -1.0);
    FloatM2D fresult2Dexp(pins.GetNumPins(), isamples, 5.0);

    // Enable composite sequence pattern
    PDADD.EnablePattern(patNameArr[0]);

    VI.StartMeasure(pins, VI_MEASURE_V, VI_MEASURE_SAMPLES, 10.0, isamples, 10e-6);
    VI.ReadMeasureSamples(pins, fresult2D, -1.443);
    if (!isSim()) {
        CHECK_CLOSE(fresult2Dexp, fresult2D, 0.25);
    }    
    Breakpoint("BeforeTest", "ReadCount()");
    if (!isSim()) CHECK_EQUAL(30, PDADD.ReadExecCount(pins));
    
    // verify the number of fails for the composite sequence
    UnsignedM1D failCntValue(pins.GetNumPins());
    UnsignedM1D failCntSim(pins.GetNumPins(), 0);
    PDADD.ReadFailCounter(pins, failCntValue, failCntSim);

    for ( int i = 0; i < pins.GetNumPins(); i++) {  
        if (i < 4) 
            failCntSim[SITE_1][i] = failCntSim[SITE_2][i] = 6;
        else if (i < 20 && (i % 8 < 4) )
            failCntSim[SITE_1][i] = failCntSim[SITE_2][i] = 5;
        else  if (i % 8 < 4) 
            failCntSim[SITE_1][i] = failCntSim[SITE_2][i] = 4;
        else 
            failCntValue[SITE_1][i] = failCntValue[SITE_2][i] = 0;
    } 

    if (!isSim()) CHECK_EQUAL(failCntSim, failCntValue);
    Breakpoint("AfterTest", "ReadFailCounterComposite()");
        
    DumpDebug0("ReadFailCounter() Dump");
    DumpUnsignedM1D(pins, failCntValue);
    DumpDebug0("ReadFailCounterExp() Dump");
    DumpUnsignedM1D(pins, failCntSim);

    PDADD.EnablePattern(UTL_VOID);
    
    PDADD.DeallocatePattern(patName);
    for (int pat = 0; pat < 3; ++pat)
        PDADD.DeallocatePattern(patNameArr[pat]); 
    PDADD.SetVohVol(pins, 0.0, 0.0);
    VI.ForceV(pins, 0.0);
    VI.Disconnect(pins);
           
}


TEST(Fail)
{
    DumpDebug0("FailTest");  
    if (isSim()) return;
 
    cleanVectorMemory();
    PinML pins("pgAll");             
    PinML contPins("pgContPins");
    PinML leakPins("pgLeakPins");
    FloatM leakDAC(3.0);
    FloatM contDAC(6.0);
    double measDelay(100e-6);
    int measSamples(100);
    FloatM1D results(pins.GetNumPins(), -1.0);
    FloatM1D contDACResults(contPins.GetNumPins(), -1.0);
    FloatM1D leakDACResults(leakPins.GetNumPins(), -1.0);
    FloatM1D utlSimM1D(pins.GetNumPins());
    FloatM1D utlContDACSimM1D(contPins.GetNumPins(), contDAC);
    FloatM1D utlLeakDACSimM1D(leakPins.GetNumPins(), leakDAC);
    utlSimM1D = leakDAC;

    for ( int i = 0; i < pins.GetNumPins(); i++) {
        if (i%8 < 4) 
            utlSimM1D[SITE_1][i] = utlSimM1D[SITE_2][i] = 6.0;
        else 
            utlSimM1D[SITE_1][i] = utlSimM1D[SITE_2][i] = 3.0;
    } 
    // Midband setup
    VI.SetMeasureVRange(pins, PD_VRANGE_10V);
    PDADD.SetVohVol(pins, 7.0, 2.0);
    CHECK_CLOSE(2.0, PDADD.GetVol(pins), 10e-3);
    CHECK_CLOSE(7.0, PDADD.GetVoh(pins), 10e-3);
    
    VI.SetSource(leakPins, VI_SOURCE_LOAD_LEAKAGE);                                                                                                                              
    VI.ForceV(leakPins, leakDAC);
    VI.SetSource(contPins, VI_SOURCE_LOAD_CONTINUITY);
    VI.ForceV(contPins, contDAC);
    StringS patLo("PatLo");
    StringS patHi("PatHi");
    StringS patMid("PatMid");    
    std::cout << " ******** Pass pins as midband for both contPin and leakPins ******** " << std::endl;
    {
        DumpLevelsData(pins);        
        UnsignedS2D patData(pins.GetNumPins(), 5, 2);  // midband
        CHECK_EQUAL(true, PDADD.AllocatePattern(patMid, pins, 5));
        PDADD.LoadPattern(patMid, pins, patData);
        measSamples = 5;
    
        VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL);
        VI.SetMeasureSamples(pins, measSamples);
        VI.SetMeasureDelay(pins, measDelay);
    
        PDADD.EnablePattern(patMid);
        Breakpoint("AfterTest", "EnablePattern(patMid)");
        
        VI.StartMeasure(pins, VI_MEASURE_V, VI_MEASURE_SAMPLES);
        CHECK_EQUAL(false, VI.Wait(pins));
        Breakpoint("AfterTest", "StartMeasure PatMid()");
      
        if (isSim())
            results = utlSimM1D;       
        VI.ReadMeasureAverage(pins, results, utlSimM1D);
        CHECK_CLOSE(utlSimM1D, results, 0.25);
        if (!isSim())
            DumpSamplesM1D(pins, results);
    
        TMResultM simRes(TM_PASS);
        TMResultM patRes;
        patRes = PDADD.GetPatternResult(simRes);
        CHECK_EQUAL(patRes, simRes);            
        Breakpoint("AfterTest", "ReadPatternResult()");
    
        CHECK_EQUAL(measSamples, PDADD.ReadExecCount(pins));
        UnsignedM1D failCount;
        UnsignedM Offset(0), OffsetSim(5);
        StringM DatalogStr;
        UnsignedM1D States, SimStates(pins.GetNumPins(), 0);        
        UnsignedM1D simFailCount(pins.GetNumPins(), 0);
        PDADD.ReadFailCounter(pins, failCount, simFailCount);    
        CHECK_EQUAL(simFailCount, failCount);
        Breakpoint("AfterTest", "ReadFailCounter()");
    
        DumpSamplesM1D(pins, failCount);
        PDADD.ReadDatalogStates(pins, Offset, States, SimStates);
        Breakpoint("AfterTest", "ReadFailStates()");
                
        CHECK_EQUAL(SimStates, States);
        DumpUnsignedM1D(pins, States);
        CHECK_EQUAL(OffsetSim, Offset);        
        DumpUnsignedM(Offset);
        
        PDADD.ReadDatalogString(pins, Offset, DatalogStr);
        Breakpoint("AfterTest", "ReadDatalogString()");
        
        CHECK_EQUAL(OffsetSim, Offset);
        StringM simDatalogStr("..........................................");
        CHECK_EQUAL(simDatalogStr, DatalogStr);        
        DumpUnsignedM(Offset);
        DumpStringM(DatalogStr);
        
        PDADD.EnablePattern(UTL_VOID);
    }
    
    std::cout << " ******** fail as expect Lo for allPins******** " << std::endl;
    {
        DumpLevelsData(pins);
        UnsignedS2D patData(pins.GetNumPins(), 10, 1);  // expect lo but midband
        CHECK_EQUAL(true, PDADD.AllocatePattern(patLo, pins, 10));
        PDADD.LoadPattern(patLo, pins, patData);
        measSamples = 10;
    
        VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL);
        VI.SetMeasureSamples(pins, measSamples);
        VI.SetMeasureDelay(pins, measDelay);
    
        PDADD.EnablePattern(patLo);
        Breakpoint("AfterTest", "EnablePattern(patLo)");
        
        VI.StartMeasure(pins, VI_MEASURE_V, VI_MEASURE_SAMPLES);
        CHECK_EQUAL(false, VI.Wait(pins));
        Breakpoint("AfterTest", "StartMeasure PatLo()");
      
        if (isSim())
            results = utlSimM1D;       
        VI.ReadMeasureAverage(pins, results, utlSimM1D);
        CHECK_CLOSE(utlSimM1D, results, 0.25);
        if (!isSim())
            DumpSamplesM1D(pins, results);
    
        Breakpoint("BeforeTest", "ReadPatternResult()");
        TMResultM simRes(TM_FAIL);
        TMResultM patRes;
        patRes = PDADD.GetPatternResult(simRes);
        CHECK_EQUAL(patRes, simRes);            
    
        Breakpoint("BeforeTest", "ReadExecCounter()");   
        CHECK_EQUAL(measSamples, PDADD.ReadExecCount(pins));
        UnsignedM1D failCount;
        UnsignedM Offset(0), OffsetSim(0);
        StringM DatalogStr;
        UnsignedM1D States, SimStates(pins.GetNumPins(), 0x10);  // fail: cmp low but saw midband, fail midband
        UnsignedM1D simFailCount(pins.GetNumPins(), 10);        
        PDADD.ReadFailCounter(pins, failCount, simFailCount);    
        Breakpoint("AfterTest", "ReadFailCounter()");
        CHECK_EQUAL(simFailCount, failCount);    
        DumpSamplesM1D(pins, failCount);
 
        Breakpoint("BeforeTest", "ReadDatalogState()");
        PDADD.ReadDatalogStates(pins, Offset, States, SimStates);
        CHECK_EQUAL(SimStates, States); 
        CHECK_EQUAL(OffsetSim, Offset);
        DumpUnsignedM(Offset);
        DumpUnsignedM1D(pins, States);
        
        Breakpoint("BeforeTest", "ReadDatalogString()");
        PDADD.ReadDatalogString(pins, Offset, DatalogStr);
        CHECK_EQUAL(0, Offset);
        StringM simDatalogStr("FFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFF");
        CHECK_EQUAL(simDatalogStr, DatalogStr);        
        DumpUnsignedM(Offset);
        DumpStringM(DatalogStr);
        
        PDADD.EnablePattern(UTL_VOID);
    }    

    std::cout << " ******** fail as expect Hi for allPins ******** " << std::endl;
    {
        DumpLevelsData(pins);
    
        UnsignedS2D patData(pins.GetNumPins(), 6, 3);  // expect hi
        CHECK_EQUAL(true, PDADD.AllocatePattern(patHi, pins, 6));
        PDADD.LoadPattern(patHi, pins, patData);
        measSamples = 6;
    
        VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL);
        VI.SetMeasureSamples(pins, measSamples);
        VI.SetMeasureDelay(pins, measDelay);
    
        PDADD.EnablePattern(patHi);
        Breakpoint("AfterTest", "EnablePattern(patHi)");
        
        VI.StartMeasure(pins, VI_MEASURE_V, VI_MEASURE_SAMPLES);
        CHECK_EQUAL(false, VI.Wait(pins));
        Breakpoint("AfterTest", "StartMeasure PatHi()");
      
        if (isSim())
            results = utlSimM1D;       
        VI.ReadMeasureAverage(pins, results, utlSimM1D);
        CHECK_CLOSE(utlSimM1D, results, 0.25);
        if (!isSim())
            DumpSamplesM1D(pins, results);
    
        Breakpoint("BeforeTest", "ReadPatternResult()");
        TMResultM simRes(TM_FAIL);
        TMResultM patRes;
        patRes = PDADD.GetPatternResult(simRes);
        CHECK_EQUAL(patRes, simRes);            
    
        Breakpoint("BeforeTest", "ReadExecCounter()");   
        CHECK_EQUAL(measSamples, PDADD.ReadExecCount(pins));
        UnsignedM1D failCount;
        UnsignedM Offset(0), OffsetSim(0);
        StringM DatalogStr;
        UnsignedM1D States, SimStates(pins.GetNumPins(), 0x10);  // fail: cmp hi but fail midband        
        UnsignedM1D simFailCount(pins.GetNumPins(), 6);
        PDADD.ReadFailCounter(pins, failCount, simFailCount);    
        CHECK_EQUAL(simFailCount, failCount);
        Breakpoint("AfterTest", "ReadFailCounter()");
    
        DumpSamplesM1D(pins, failCount);
 
        Breakpoint("BeforeTest", "ReadDatalogState()");
        PDADD.ReadDatalogStates(pins, Offset, States, SimStates);
        CHECK_EQUAL(SimStates, States); 
        CHECK_EQUAL(OffsetSim, Offset);
        DumpUnsignedM(Offset);
        DumpUnsignedM1D(pins, States);
        
        Breakpoint("BeforeTest", "ReadDatalogString()");
        PDADD.ReadDatalogString(pins, Offset, DatalogStr);
        CHECK_EQUAL(0, Offset);
        StringM simDatalogStr("FFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFF");
        CHECK_EQUAL(simDatalogStr, DatalogStr);        
        DumpUnsignedM(Offset);
        DumpStringM(DatalogStr);
        
        PDADD.EnablePattern(UTL_VOID);
    }    
    PDADD.DeallocatePattern(patHi);
    PDADD.DeallocatePattern(patLo);
    PDADD.DeallocatePattern(patMid);

    std::cout << " ******** fail as expect Hi for contPins but pass for dontcare leakPins ******** " << std::endl;
    {
        DumpLevelsData(pins);
   
        UnsignedS2D patData(pins.GetNumPins(), 16, 3);  // expect hi
        CHECK_EQUAL(true, PDADD.AllocatePattern(patHi, pins, 16));
        PDADD.LoadPattern(patHi, pins, patData);
        measSamples = 16;
    
        VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL);
        VI.SetMeasureSamples(pins, measSamples);
        VI.SetMeasureDelay(pins, measDelay);
    
        PDADD.EnablePattern(patHi, contPins);   // only enable contPins
        Breakpoint("AfterTest", "EnablePattern(patHi)");
        
        VI.StartMeasure(pins, VI_MEASURE_V, VI_MEASURE_SAMPLES);
        CHECK_EQUAL(false, VI.Wait(pins));
        Breakpoint("AfterTest", "StartMeasure PatHi()");
      
        if (isSim())
            results = utlSimM1D;       
        VI.ReadMeasureAverage(pins, results, utlSimM1D);
        CHECK_CLOSE(utlSimM1D, results, 0.25);
        if (!isSim())
            DumpSamplesM1D(pins, results);
    
        Breakpoint("BeforeTest", "ReadPatternResult()");
        TMResultM simRes(TM_FAIL);
        TMResultM patRes;
        patRes = PDADD.GetPatternResult(simRes);
        CHECK_EQUAL(patRes, simRes);            
    
        Breakpoint("BeforeTest", "ReadExecCounter()");   
        CHECK_EQUAL(measSamples, PDADD.ReadExecCount(pins));
        UnsignedM1D failCount;
        UnsignedM Offset(0), OffsetSim(0);
        StringM DatalogStr;
        UnsignedM1D States, SimStates(pins.GetNumPins(), 0x10);  // fail: expect hi but fail midband for contPins, and pass for leakpins dont care
        UnsignedM1D simFailCount(pins.GetNumPins(), 16);
        
        for ( int i = 0; i < pins.GetNumPins(); i++) {
            if (i%8 >= 4) { 
                simFailCount[SITE_1][i] = simFailCount[SITE_2][i] = 0.0;
                SimStates[SITE_1][i] = SimStates[SITE_2][i] = 999;  // leakPins dont care pass, state unknown, midband pass 0x0
            }
        }         
        PDADD.ReadFailCounter(pins, failCount, simFailCount);    
        CHECK_EQUAL(simFailCount, failCount);
        Breakpoint("AfterTest", "ReadFailCounter()");
        DumpDebug0("failCount Dump");
        DumpSamplesM1D(pins, failCount);
        DumpDebug0("simFailCount Dump");
        DumpSamplesM1D(pins, simFailCount);
 
        Breakpoint("BeforeTest", "ReadDatalogState()");
        PDADD.ReadDatalogStates(pins, Offset, States, SimStates);
        CHECK_EQUAL(SimStates, States); 
        CHECK_EQUAL(OffsetSim, Offset);
        DumpUnsignedM(Offset);
        DumpUnsignedM1D(pins, States);
        
        Breakpoint("BeforeTest", "ReadDatalogString()");
        PDADD.ReadDatalogString(pins, Offset, DatalogStr);
        CHECK_EQUAL(0, Offset);
        StringM simDatalogStr("FFFF....FFFF....FFFF....FFFF....FFFF....FF");
        CHECK_EQUAL(simDatalogStr, DatalogStr);        
        DumpUnsignedM(Offset);
        DumpStringM(DatalogStr);
        
        PDADD.EnablePattern(UTL_VOID);
        PDADD.DeallocatePattern(patHi);

    }    
    
    VI.SetSource(contPins, VI_SOURCE_LOAD_CONTINUITY);
    VI.ForceV(contPins, 9.0);
    VI.SetSource(leakPins, VI_SOURCE_LOAD_LEAKAGE);
    VI.ForceV(leakPins, 1.0);
    for ( int i = 0; i < pins.GetNumPins(); i++) {
        if (i%8 < 4) 
            utlSimM1D[SITE_1][i] = utlSimM1D[SITE_2][i] = 9.0;
        else 
            utlSimM1D[SITE_1][i] = utlSimM1D[SITE_2][i] = 1.0;
    } 
 
    std::cout << " ******** Fail Hi for ContPins when CmpL******** " << std::endl;    
    {
        DumpLevelsData(pins);
    
        UnsignedS2D patData(pins.GetNumPins(), 10, 1);  // expect low, see low for leakPins, but see hi for contPins
        CHECK_EQUAL(true, PDADD.AllocatePattern(patLo, pins, 10));
        PDADD.LoadPattern(patLo, pins, patData);
        measSamples = 10;
    
        VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL);
        VI.SetMeasureSamples(pins, measSamples);
        VI.SetMeasureDelay(pins, measDelay);
    
        PDADD.EnablePattern(patLo, contPins);
        Breakpoint("AfterTest", "EnablePattern(patLo)");
        
        VI.StartMeasure(pins, VI_MEASURE_V, VI_MEASURE_SAMPLES);
        CHECK_EQUAL(false, VI.Wait(pins));
        Breakpoint("AfterTest", "StartMeasure PatLo()");
      
        if (isSim())
            results = utlSimM1D;       
        VI.ReadMeasureAverage(pins, results, utlSimM1D);
       
        CHECK_CLOSE(utlSimM1D, results, 0.25);
        if (!isSim())
            DumpSamplesM1D(pins, results);
    
        Breakpoint("BeforeTest", "ReadPatternResult()");
        TMResultM simRes(TM_FAIL);
        TMResultM patRes;
        patRes = PDADD.GetPatternResult(simRes);
        CHECK_EQUAL(patRes, simRes);            
    
        Breakpoint("BeforeTest", "ReadExecCounter()");   
        CHECK_EQUAL(measSamples, PDADD.ReadExecCount(pins));
        UnsignedM1D failCount;
        UnsignedM Offset(0), OffsetSim(0);
        StringM DatalogStr;
        UnsignedM1D States, SimStates(pins.GetNumPins(), 0x12); // hi for cont pins
        UnsignedM1D simFailCount(pins.GetNumPins(), 10);
        Breakpoint("BeforeTest", "ReadFailCounter()");
        for ( int i = 0; i < pins.GetNumPins(); i++) {
            if (i%8 >= 4) { 
                simFailCount[SITE_1][i] = simFailCount[SITE_2][i] = 0.0;
                SimStates[SITE_1][i] = SimStates[SITE_2][i] = 999;  // 0x1 low for leakPins, and pass, state unknown
            }
        } 
                
        PDADD.ReadFailCounter(pins, failCount, simFailCount);    
        CHECK_EQUAL(simFailCount, failCount);
        Breakpoint("AfterTest", "ReadFailCounter()");
    
        DumpSamplesM1D(pins, failCount);
 
        Breakpoint("BeforeTest", "ReadDatalogState()");
        PDADD.ReadDatalogStates(pins, Offset, States, SimStates);
        CHECK_EQUAL(SimStates, States); 
        CHECK_EQUAL(OffsetSim, Offset);
        DumpUnsignedM(Offset);
        DumpUnsignedM1D(pins, States);
        
        Breakpoint("BeforeTest", "ReadDatalogString()");
        PDADD.ReadDatalogString(pins, Offset, DatalogStr);
        CHECK_EQUAL(0, Offset);
        StringM simDatalogStr("FFFF....FFFF....FFFF....FFFF....FFFF....FF");
        CHECK_EQUAL(simDatalogStr, DatalogStr);        
        DumpUnsignedM(Offset);
        DumpStringM(DatalogStr);
        
        PDADD.EnablePattern(UTL_VOID);
        PDADD.DeallocatePattern(patLo);
    }
    
    std::cout << " ******** Fail Lo for LeakPins when CmpH******** " << std::endl;    
    {
        DumpLevelsData(pins);
    
        UnsignedS2D patData(pins.GetNumPins(), 20, 3);  // expect hi, see low for leakPins, but see hi for contPins
        CHECK_EQUAL(true, PDADD.AllocatePattern(patHi, pins, 20));
        PDADD.LoadPattern(patHi, pins, patData);
        measSamples = 20;
    
        VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL);
        VI.SetMeasureSamples(pins, measSamples);
        VI.SetMeasureDelay(pins, measDelay);
    
        PDADD.EnablePattern(patHi); // , contPins);
        Breakpoint("AfterTest", "EnablePattern(patHi)");
        
        VI.StartMeasure(pins, VI_MEASURE_V, VI_MEASURE_SAMPLES);
        CHECK_EQUAL(false, VI.Wait(pins));
        Breakpoint("AfterTest", "StartMeasure PatHi()");
      
        if (isSim())
            results = utlSimM1D;       
        VI.ReadMeasureAverage(pins, results, utlSimM1D);
       
        CHECK_CLOSE(utlSimM1D, results, 0.25);
        if (!isSim())
            DumpSamplesM1D(pins, results);
    
        Breakpoint("BeforeTest", "ReadPatternResult()");
        TMResultM simRes(TM_FAIL);
        TMResultM patRes;
        patRes = PDADD.GetPatternResult(simRes);
        CHECK_EQUAL(patRes, simRes);            
    
        Breakpoint("BeforeTest", "ReadExecCounter()");   
        CHECK_EQUAL(measSamples, PDADD.ReadExecCount(pins));
        UnsignedM1D failCount;
        UnsignedM Offset(0), OffsetSim(0);
        StringM DatalogStr;
        UnsignedM1D States, SimStates(pins.GetNumPins(), 999); // 0x2 hi for cont pins pass, state unknown
        UnsignedM1D simFailCount(pins.GetNumPins(), 0);
        Breakpoint("BeforeTest", "ReadFailCounter()");
        for ( int i = 0; i < pins.GetNumPins(); i++) {
            if (i%8 >= 4) { 
                simFailCount[SITE_1][i] = simFailCount[SITE_2][i] = 20;  // leakage pin fail
                SimStates[SITE_1][i] = SimStates[SITE_2][i] = 0x11;  // low for leakPins, and fail
            }
        } 
                
        PDADD.ReadFailCounter(pins, failCount, simFailCount);    
        CHECK_EQUAL(simFailCount, failCount);
        Breakpoint("AfterTest", "ReadFailCounter()");
    
        DumpSamplesM1D(pins, failCount);
 
        Breakpoint("BeforeTest", "ReadDatalogState()");
        PDADD.ReadDatalogStates(pins, Offset, States, SimStates);
        CHECK_EQUAL(SimStates, States); 
        CHECK_EQUAL(OffsetSim, Offset);
        DumpUnsignedM(Offset);
        DumpUnsignedM1D(pins, States);
        
        Breakpoint("BeforeTest", "ReadDatalogString()");
        PDADD.ReadDatalogString(pins, Offset, DatalogStr);
        CHECK_EQUAL(0, Offset);
        StringM simDatalogStr("....FFFF....FFFF....FFFF....FFFF....FFFF..");
        CHECK_EQUAL(simDatalogStr, DatalogStr);        
        DumpUnsignedM(Offset);
        DumpStringM(DatalogStr);
        
        PDADD.EnablePattern(UTL_VOID);
        PDADD.DeallocatePattern(patHi);
    }

    VI.SetSource(contPins, VI_SOURCE_LOAD_CONTINUITY);
    VI.ForceV(contPins, 1.0);
    VI.SetSource(leakPins, VI_SOURCE_LOAD_LEAKAGE);
    VI.ForceV(leakPins, leakDAC);
    for ( int i = 0; i < pins.GetNumPins(); i++) {
        if (i%8 < 4) 
            utlSimM1D[SITE_1][i] = utlSimM1D[SITE_2][i] = 1.0;
        else 
            utlSimM1D[SITE_1][i] = utlSimM1D[SITE_2][i] = 3.0;
    } 

    std::cout <<  " ******** Fail Low for LeakPins ******** " << std::endl;    
    {
        DumpLevelsData(pins);
        UnsignedS2D patData(pins.GetNumPins(), 20, 1);  // expect low
        CHECK_EQUAL(true, PDADD.AllocatePattern(patLo, pins, 20));
        PDADD.LoadPattern(patLo, pins, patData);
        measSamples = 20;
        
        VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL);
        VI.SetMeasureSamples(pins, measSamples);
        VI.SetMeasureDelay(pins, measDelay);
    
        PDADD.EnablePattern(patLo, leakPins);
        Breakpoint("AfterTest", "EnablePattern(PatLo)");
        
        VI.StartMeasure(pins, VI_MEASURE_V, VI_MEASURE_SAMPLES);
        CHECK_EQUAL(false, VI.Wait(pins));
        Breakpoint("AfterTest", "StartMeasure PatLo()");      
        if (isSim())
            results = utlSimM1D;       
        VI.ReadMeasureAverage(pins, results, utlSimM1D);
        CHECK_CLOSE(utlSimM1D, results, 0.25);
        if (!isSim())
            DumpSamplesM1D(pins, results);
    
        Breakpoint("BeforeTest", "ReadPatternResult()");
        TMResultM simRes(TM_FAIL);
        TMResultM patRes;
        patRes = PDADD.GetPatternResult(simRes);
        CHECK_EQUAL(patRes, simRes);
    
        Breakpoint("BeforeTest", "ReadExecCounter()");   
        CHECK_EQUAL(measSamples, PDADD.ReadExecCount(pins));
        UnsignedM1D failCount;
        UnsignedM Offset(0), OffsetSim(0);
        StringM DatalogStr;
        UnsignedM1D States, SimStates(pins.GetNumPins(), 0x10);        
        UnsignedM1D simFailCount(pins.GetNumPins(), 20);
        Breakpoint("BeforeTest", "ReadFailCounter()");
        for ( int i = 0; i < pins.GetNumPins(); i++) {
            if (i%8 < 4) {
                simFailCount[SITE_1][i] = simFailCount[SITE_2][i] = 0;
                SimStates[SITE_1][i] = SimStates[SITE_2][i] = 999; // leakage pin fail midbank cont pass low 0x1 state unknown ;
            }
        }         
        PDADD.ReadFailCounter(pins, failCount, simFailCount);    
        CHECK_EQUAL(simFailCount, failCount);        
        Breakpoint("AfterTest", "ReadFailCounter()");
    
        DumpDebug0("failCount Dump");
        DumpSamplesM1D(pins, failCount);
        DumpDebug0("simFailCount Dump");
        DumpSamplesM1D(pins, simFailCount);

        
        Breakpoint("BeforeTest", "ReadDatalogState()");
        PDADD.ReadDatalogStates(pins, Offset, States, SimStates);
        CHECK_EQUAL(SimStates, States); 
        CHECK_EQUAL(OffsetSim, Offset);
        DumpUnsignedM(Offset);
        DumpUnsignedM1D(pins, States);

        
        Breakpoint("BeforeTest", "ReadDatalogString()");
        PDADD.ReadDatalogString(pins, Offset, DatalogStr);
        CHECK_EQUAL(0, Offset);
        StringM simDatalogStr("....FFFF....FFFF....FFFF....FFFF....FFFF..");
        CHECK_EQUAL(simDatalogStr, DatalogStr);
        
        DumpUnsignedM(Offset);
        DumpStringM(DatalogStr);
        
        PDADD.EnablePattern(UTL_VOID);
        PDADD.DeallocatePattern(patLo);
    }

    PDADD.SetVohVol(pins, 0.0, 0.0);
    VI.ForceV(pins, 0.0, 10.0);
    VI.SetSource(pins, VI_SOURCE_LOAD_CONTINUITY);
    VI.Disconnect(pins);          
}


TEST(FunctestDiffVMRange)
{
    DumpDebug0("FunctestDiffVMRange");  
    if (isSim()) return;
 
    cleanVectorMemory();
    PinML pins("pgAll"); 
    FloatM vol(2.0); 
    FloatM voh(7.0);
    FloatM belowVol(1.0);
    FloatM aboveVoh(9.0);
    FloatM forceVal(5.0);
    double measDelay(100e-6);
    int measSamples(100);
    
    FloatM1D utlSimM1D(pins.GetNumPins(), forceVal);
    FloatM1D resultM1D(pins.GetNumPins());
    UnsignedS2D patData(pins.GetNumPins(), 5, 2);  // compare midband
    StringS patMid("PatMid");  
    
    CHECK_EQUAL(true, PDADD.AllocatePattern(patMid, pins, 5));
    PDADD.LoadPattern(patMid, pins, patData);

    int maxLoopTest = isPD2(pins) ? 2 : 1;
    double mVRange = 10.0;
    for (int loopTest = 0; loopTest < maxLoopTest; ++loopTest)
    {
    
        std::cout << "==================================" << std::endl;     
        std::cout << "Functional Test " << mVRange << "V Measure Range" << std::endl;  
        std::cout << "==================================" << std::endl;        
        VI.SetMeasureVRange(pins, mVRange);    

        PDADD.SetVohVol(pins, voh, vol);
        Breakpoint("AfterTest", "SetVohVol(7V, 2V)");
        CHECK_CLOSE(vol, PDADD.GetVol(pins), 10e-3);
        CHECK_CLOSE(voh, PDADD.GetVoh(pins), 10e-3);
        DumpLevelsData(pins);    

        PDADD.EnablePattern(patMid);
        Breakpoint("AfterTest", "EnablePattern(patMid)");
        
        VI.Initialize(pins);
        VI.InitializeMeasure(pins);
        VI.ClearMeasurements(pins);                                        
            
        TMResultM simRes(TM_PASS);
        TMResultM patRes;
        UnsignedM1D failCount;
        UnsignedM Offset(0), OffsetSim(5);
        StringM DatalogStr;
        UnsignedM1D States, SimStates(pins.GetNumPins(), 0);        
        UnsignedM1D simFailCount(pins.GetNumPins(), 0);
        StringM simDatalogStr("..........................................");  
        {
            std::cout << " ******** Pass pins as midband ******** " << std::endl;  

            VI.SetSource(pins, VI_SOURCE_LOAD_CONTINUITY);              
            VI.ForceV(pins, forceVal, mVRange);            
            VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL);    
            
            VI.SetMeasureSamples(pins, measSamples);
            VI.SetMeasureDelay(pins, measDelay);            
            VI.StartMeasure(pins, VI_MEASURE_V, VI_MEASURE_SAMPLES);
            CHECK_EQUAL(false, VI.Wait(pins));
            Breakpoint("AfterTest", "StartMeasure PatMid()");
            utlSimM1D = forceVal;
            if (isSim())
                resultM1D = utlSimM1D;
            VI.ReadMeasureAverage(pins, resultM1D, utlSimM1D);
            CHECK_CLOSE(utlSimM1D, resultM1D, 0.25);
            if (!isSim())
                DumpSamplesM1D(pins, resultM1D);
        
            patRes = PDADD.GetPatternResult(simRes);
            CHECK_EQUAL(simRes, patRes);            
            Breakpoint("AfterTest", "ReadPatternResult()");
        
            CHECK_EQUAL(measSamples, PDADD.ReadExecCount(pins));
            PDADD.ReadFailCounter(pins, failCount, simFailCount);    
            Breakpoint("AfterTest", "ReadFailCounter()");
        
            DumpSamplesM1D(pins, failCount);
            CHECK_EQUAL(simFailCount, failCount);
            
            PDADD.ReadDatalogStates(pins, Offset, States, SimStates);
            Breakpoint("AfterTest", "ReadFailStates()");            

            CHECK_EQUAL(SimStates, States);
            DumpUnsignedM1D(pins, States);
            
            CHECK_EQUAL(OffsetSim, Offset);            
            DumpUnsignedM(Offset);
            
            PDADD.ReadDatalogString(pins, Offset, DatalogStr);
            Breakpoint("AfterTest", "ReadDatalogString()");
            
            CHECK_EQUAL(OffsetSim, Offset);
            CHECK_EQUAL(simDatalogStr, DatalogStr);        
            DumpUnsignedM(Offset);
            DumpStringM(DatalogStr);
            
            PDADD.EnablePattern(UTL_VOID);
            
        }
        std::cout << " ******** Fail higher than voh ******** " << std::endl;
        {
            DumpLevelsData(pins);        
            
            VI.SetSource(pins, VI_SOURCE_LOAD_CONTINUITY);
            VI.ForceV(pins, aboveVoh);
            VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL);    
            PDADD.EnablePattern(patMid);
            Breakpoint("AfterTest", "EnablePattern(patMid)");
            VI.StartMeasure(pins, VI_MEASURE_V, VI_MEASURE_SAMPLES);
            CHECK_EQUAL(false, VI.Wait(pins));
            Breakpoint("AfterTest", "StartMeasure PatMid()");
          
            utlSimM1D = aboveVoh;
            if (isSim())
                resultM1D = utlSimM1D;
            VI.ReadMeasureAverage(pins, resultM1D, utlSimM1D);
            CHECK_CLOSE(utlSimM1D, resultM1D, 0.25);
            if (!isSim())
                DumpSamplesM1D(pins, resultM1D);
                
            simRes = TM_FAIL;
            patRes = PDADD.GetPatternResult(simRes);
            CHECK_EQUAL(simRes, patRes);            
            Breakpoint("AfterTest", "ReadPatternResult()");
        
            simFailCount = 5;
            CHECK_EQUAL(measSamples, PDADD.ReadExecCount(pins));
            PDADD.ReadFailCounter(pins, failCount, simFailCount);    
            CHECK_EQUAL(simFailCount, failCount);
            Breakpoint("AfterTest", "ReadFailCounter()");
        
            DumpSamplesM1D(pins, failCount);
            SimStates = 0x12;  // fail hi
            OffsetSim = 0;
            PDADD.ReadDatalogStates(pins, Offset, States, SimStates);
            
            CHECK_EQUAL(SimStates, States); 
            CHECK_EQUAL(OffsetSim, Offset);
            Breakpoint("AfterTest", "ReadFailStates()");
            
            DumpUnsignedM(Offset);
            DumpUnsignedM1D(pins, States);
            
            PDADD.ReadDatalogString(pins, Offset, DatalogStr);
            Breakpoint("AfterTest", "ReadDatalogString()");
            
            simDatalogStr = ("FFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFF");
            CHECK_EQUAL(OffsetSim, Offset);
            CHECK_EQUAL(simDatalogStr, DatalogStr);        
            DumpUnsignedM(Offset);
            DumpStringM(DatalogStr);
            
            PDADD.EnablePattern(UTL_VOID);
            
        }
        std::cout << " ******** Fail lower than vol ******** " << std::endl;
        {
            DumpLevelsData(pins);        
            
            VI.SetSource(pins, VI_SOURCE_LOAD_CONTINUITY);
            VI.ForceV(pins, belowVol);
            VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL);    
            PDADD.EnablePattern(patMid);
            Breakpoint("AfterTest", "EnablePattern(patMid)");
            VI.StartMeasure(pins, VI_MEASURE_V, VI_MEASURE_SAMPLES);
            CHECK_EQUAL(false, VI.Wait(pins));
            Breakpoint("AfterTest", "StartMeasure PatMid()");
          
            utlSimM1D = belowVol;
            if (isSim())
                resultM1D = utlSimM1D;
            VI.ReadMeasureAverage(pins, resultM1D, utlSimM1D);
            CHECK_CLOSE(utlSimM1D, resultM1D, 0.25);
            if (!isSim())
                DumpSamplesM1D(pins, resultM1D);
                
            simRes = TM_FAIL;
            patRes = PDADD.GetPatternResult(simRes);
            CHECK_EQUAL(simRes, patRes);            
            Breakpoint("AfterTest", "ReadPatternResult()");
        
            simFailCount = 5;
            CHECK_EQUAL(measSamples, PDADD.ReadExecCount(pins));
            PDADD.ReadFailCounter(pins, failCount, simFailCount);    
            CHECK_EQUAL(simFailCount, failCount);
            Breakpoint("AfterTest", "ReadFailCounter()");
        
            DumpSamplesM1D(pins, failCount);
            SimStates = 0x11;   // fail low
            OffsetSim = 0;
            PDADD.ReadDatalogStates(pins, Offset, States, SimStates);
            
            CHECK_EQUAL(SimStates, States); 
            CHECK_EQUAL(OffsetSim, Offset);
            Breakpoint("AfterTest", "ReadFailStates()");
            
            DumpUnsignedM(Offset);
            DumpUnsignedM1D(pins, States);
            
            PDADD.ReadDatalogString(pins, Offset, DatalogStr);
            Breakpoint("AfterTest", "ReadDatalogString()");
            
            simDatalogStr = ("FFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFF");
            CHECK_EQUAL(OffsetSim, Offset);
            CHECK_EQUAL(simDatalogStr, DatalogStr);        
            DumpUnsignedM(Offset);
            DumpStringM(DatalogStr);
            
            PDADD.EnablePattern(UTL_VOID);
            
        }
        if ((loopTest == 0) && isPD2(pins))  // after first loop and if PD2, forceVRange to 20V
            mVRange = PD_VRANGE_20V;  
        else 
            mVRange = PD_VRANGE_10V;

        VI.ForceV(pins, 0.0, mVRange);
        VI.Disconnect(pins);          
     
    }
    PDADD.DeallocatePattern(patMid);
}

TEST(SPR181940)
{
    DumpDebug0("SPR181940Test");  
    if (isSim()) return;
 
    cleanVectorMemory();
    PinML pins("pgAll");             
    PinML secondSlotPins("pin41+pin42");
    PinML someFirstSlotPins("pin5+pin6+pin7");
    double measDelay(100e-6);
    int measSamples(100);
    double voh(8.0), vol(4.0);
    double belowVol(1.0);
    double aboveVoh(9.0);
    double forceMid(6.0);
    FloatM1D resultsM1D(pins.GetNumPins(), -1.0);
    FloatM1D utlSimM1D(pins.GetNumPins(), forceMid);
    UnsignedM1D failCount;
    UnsignedM Offset(0), OffsetSim(5);
    StringM DatalogStr;
    UnsignedM1D States, SimStates(pins.GetNumPins(), 999);        
    UnsignedM1D simFailCount(pins.GetNumPins(), 0);
    TMResultM simRes(TM_PASS);
    TMResultM patRes;

    // Midband setup
    VI.SetMeasureVRange(pins, PD_VRANGE_10V);
    PDADD.SetVohVol(pins, voh, vol);
    CHECK_CLOSE(vol, PDADD.GetVol(pins), 10e-3);
    CHECK_CLOSE(voh, PDADD.GetVoh(pins), 10e-3);
    
    StringS patMid("PatMid"); 
    UnsignedS2D patData(pins.GetNumPins(), 5, 2);  // midband       
    StringM simDatalogStr("..........................................");
    std::cout << " ******** Pass pins as midband for all pins ******** " << std::endl;
    {
        DumpLevelsData(pins);        
        CHECK_EQUAL(true, PDADD.AllocatePattern(patMid, pins, 5));
        PDADD.LoadPattern(patMid, pins, patData);
        measSamples = 5;

        VI.SetSource(pins, VI_SOURCE_LOAD_LEAKAGE);                                                                                                                              
        VI.ForceV(pins, forceMid);
        VI.SetSource(secondSlotPins, VI_SOURCE_LOAD_CONTINUITY);
        VI.ForceV(secondSlotPins, forceMid);
    
        VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL);
        VI.SetMeasureSamples(pins, measSamples);
        VI.SetMeasureDelay(pins, measDelay);
    
        PDADD.EnablePattern(patMid);
        Breakpoint("AfterTest", "EnablePattern(patMid)");
        
        VI.StartMeasure(pins, VI_MEASURE_V, VI_MEASURE_SAMPLES);
        CHECK_EQUAL(false, VI.Wait(pins));
        Breakpoint("AfterTest", "StartMeasure PatMid()");
      
        if (isSim())
            resultsM1D = utlSimM1D;       
        VI.ReadMeasureAverage(pins, resultsM1D, utlSimM1D);
        CHECK_CLOSE(utlSimM1D, resultsM1D, 0.25);
        if (!isSim())
            DumpSamplesM1D(pins, resultsM1D);
    
        patRes = PDADD.GetPatternResult(simRes);
        CHECK_EQUAL(patRes, simRes);            
        Breakpoint("AfterTest", "ReadPatternResult()");
    
        CHECK_EQUAL(measSamples, PDADD.ReadExecCount(pins));
        PDADD.ReadFailCounter(pins, failCount, simFailCount);    
        CHECK_EQUAL(simFailCount, failCount);
        Breakpoint("AfterTest", "ReadFailCounter()");
    
        DumpSamplesM1D(pins, failCount);
        PDADD.ReadDatalogStates(pins, Offset, States, SimStates);
        Breakpoint("AfterTest", "ReadFailStates()");
                
        CHECK_EQUAL(SimStates, States);
        DumpUnsignedM1D(pins, States);
        CHECK_EQUAL(OffsetSim, Offset);        
        DumpUnsignedM(Offset);
        
        PDADD.ReadDatalogString(pins, Offset, DatalogStr);
        Breakpoint("AfterTest", "ReadDatalogString()");
        
        CHECK_EQUAL(OffsetSim, Offset);
        CHECK_EQUAL(simDatalogStr, DatalogStr);        
        DumpUnsignedM(Offset);
        DumpStringM(DatalogStr);
        
        PDADD.EnablePattern(UTL_VOID);
    }
    
    std::cout << " ******** Fail higher than voh on second pixel board ******** " << std::endl;
    {
        DumpLevelsData(pins);        
        
        VI.SetSource(secondSlotPins, VI_SOURCE_LOAD_CONTINUITY);
        VI.ForceV(secondSlotPins, aboveVoh);

        VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL);    
        PDADD.EnablePattern(patMid);
        Breakpoint("AfterTest", "EnablePattern(patMid)");
        VI.StartMeasure(pins, VI_MEASURE_V, VI_MEASURE_SAMPLES);
        CHECK_EQUAL(false, VI.Wait(pins));
        Breakpoint("AfterTest", "StartMeasure PatMid()");
      
        utlSimM1D[SITE_1][40] = utlSimM1D[SITE_2][40] = aboveVoh;
        utlSimM1D[SITE_1][41] = utlSimM1D[SITE_2][41] = aboveVoh;
        
        if (isSim())
            resultsM1D = utlSimM1D;
        VI.ReadMeasureAverage(pins, resultsM1D, utlSimM1D);
        CHECK_CLOSE(utlSimM1D, resultsM1D, 0.25);
        if (!isSim())
            DumpSamplesM1D(pins, resultsM1D);
            
        simRes = TM_FAIL;
        patRes = PDADD.GetPatternResult(simRes);
        CHECK_EQUAL(simRes, patRes);            
        Breakpoint("AfterTest", "ReadPatternResult()");
    
        simFailCount[SITE_1][40] = simFailCount[SITE_2][40] =  5;
        simFailCount[SITE_1][41] = simFailCount[SITE_2][41] =  5;
        CHECK_EQUAL(measSamples, PDADD.ReadExecCount(pins));
        PDADD.ReadFailCounter(pins, failCount, simFailCount);
         
        CHECK_EQUAL(simFailCount, failCount);
        Breakpoint("AfterTest", "ReadFailCounter()");
    
        DumpSamplesM1D(pins, failCount);
        SimStates[SITE_1][40] = SimStates[SITE_2][40] = 0x12;  // fail hi
        SimStates[SITE_1][41] = SimStates[SITE_2][41] = 0x12;  // fail hi
        
        OffsetSim = 0;
        PDADD.ReadDatalogStates(pins, Offset, States, SimStates);
        
        CHECK_EQUAL(SimStates, States); 
        CHECK_EQUAL(OffsetSim, Offset);
        Breakpoint("AfterTest", "ReadFailStates()");
        
        DumpUnsignedM(Offset);
        DumpUnsignedM1D(pins, States);
        
        PDADD.ReadDatalogString(pins, Offset, DatalogStr);
        Breakpoint("AfterTest", "ReadDatalogString()");
        
        simDatalogStr = ("........................................FF");
        CHECK_EQUAL(OffsetSim, Offset);
        CHECK_EQUAL(simDatalogStr, DatalogStr);        
        DumpUnsignedM(Offset);
        DumpStringM(DatalogStr);
        
        PDADD.EnablePattern(UTL_VOID);
        
    }
    std::cout << " ******** Fail lower than vol on second pixel board ******** " << std::endl;
    {
        DumpLevelsData(pins);        
        
        VI.SetSource(secondSlotPins, VI_SOURCE_LOAD_CONTINUITY);
        VI.ForceV(secondSlotPins, belowVol);

        VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL);    
        PDADD.EnablePattern(patMid);
        Breakpoint("AfterTest", "EnablePattern(patMid)");
        VI.StartMeasure(pins, VI_MEASURE_V, VI_MEASURE_SAMPLES);
        CHECK_EQUAL(false, VI.Wait(pins));
        Breakpoint("AfterTest", "StartMeasure PatMid()");
      
        utlSimM1D[SITE_1][40] = utlSimM1D[SITE_2][40] = belowVol;
        utlSimM1D[SITE_1][41] = utlSimM1D[SITE_2][41] = belowVol;
        
        if (isSim())
            resultsM1D = utlSimM1D;
        VI.ReadMeasureAverage(pins, resultsM1D, utlSimM1D);
        CHECK_CLOSE(utlSimM1D, resultsM1D, 0.25);
        if (!isSim())
            DumpSamplesM1D(pins, resultsM1D);
            
        simRes = TM_FAIL;
        patRes = PDADD.GetPatternResult(simRes);
        CHECK_EQUAL(simRes, patRes);            
        Breakpoint("AfterTest", "ReadPatternResult()");
    
        simFailCount[SITE_1][40] = simFailCount[SITE_2][40] =  5;
        simFailCount[SITE_1][41] = simFailCount[SITE_2][41] =  5;
        CHECK_EQUAL(measSamples, PDADD.ReadExecCount(pins));
        PDADD.ReadFailCounter(pins, failCount, simFailCount);
         
        CHECK_EQUAL(simFailCount, failCount);
        Breakpoint("AfterTest", "ReadFailCounter()");
    
        DumpSamplesM1D(pins, failCount);
        SimStates[SITE_1][40] = SimStates[SITE_2][40] = 0x11;  // fail lo
        SimStates[SITE_1][41] = SimStates[SITE_2][41] = 0x11;  // fail lo
        
        OffsetSim = 0;
        PDADD.ReadDatalogStates(pins, Offset, States, SimStates);
        
        CHECK_EQUAL(SimStates, States); 
        CHECK_EQUAL(OffsetSim, Offset);
        Breakpoint("AfterTest", "ReadFailStates()");
        
        DumpUnsignedM(Offset);
        DumpUnsignedM1D(pins, States);
        
        PDADD.ReadDatalogString(pins, Offset, DatalogStr);
        Breakpoint("AfterTest", "ReadDatalogString()");
        
        simDatalogStr = ("........................................FF");
        CHECK_EQUAL(OffsetSim, Offset);
        CHECK_EQUAL(simDatalogStr, DatalogStr);        
        DumpUnsignedM(Offset);
        DumpStringM(DatalogStr);
        
        PDADD.EnablePattern(UTL_VOID);        
    }
    
    // Reset all pins to forceMid as we are switch leakage force to different pin groups
    VI.SetSource(pins, VI_SOURCE_LOAD_LEAKAGE);                                                                                                                              
    VI.ForceV(pins, forceMid);
    SimStates = 999; 
    utlSimM1D = forceMid;
    simFailCount = 0;   
    std::cout << " ******** Fail higher than voh for some pins on first pixel board******** " << std::endl;
    {
        DumpLevelsData(pins);                        
              
        VI.SetSource(someFirstSlotPins, VI_SOURCE_LOAD_CONTINUITY);
        VI.ForceV(someFirstSlotPins, aboveVoh);

        VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL);    
        PDADD.EnablePattern(patMid);
        Breakpoint("AfterTest", "EnablePattern(patMid)");
        VI.StartMeasure(pins, VI_MEASURE_V, VI_MEASURE_SAMPLES);
        CHECK_EQUAL(false, VI.Wait(pins));
        Breakpoint("AfterTest", "StartMeasure PatMid()");
      
        utlSimM1D[SITE_1][4] = utlSimM1D[SITE_2][4] = aboveVoh;
        utlSimM1D[SITE_1][5] = utlSimM1D[SITE_2][5] = aboveVoh;
        utlSimM1D[SITE_1][6] = utlSimM1D[SITE_2][6] = aboveVoh;
        
        if (isSim())
            resultsM1D = utlSimM1D;
        VI.ReadMeasureAverage(pins, resultsM1D, utlSimM1D);
        CHECK_CLOSE(utlSimM1D, resultsM1D, 0.25);
        if (!isSim())
            DumpSamplesM1D(pins, resultsM1D);
            
        simRes = TM_FAIL;
        patRes = PDADD.GetPatternResult(simRes);
        CHECK_EQUAL(simRes, patRes);            
        Breakpoint("AfterTest", "ReadPatternResult()");
    
        simFailCount[SITE_1][4] = simFailCount[SITE_2][4] =  5;
        simFailCount[SITE_1][5] = simFailCount[SITE_2][5] =  5;
        simFailCount[SITE_1][6] = simFailCount[SITE_2][6] =  5;
        
        CHECK_EQUAL(measSamples, PDADD.ReadExecCount(pins));
        PDADD.ReadFailCounter(pins, failCount, simFailCount);
         
        CHECK_EQUAL(simFailCount, failCount);
        Breakpoint("AfterTest", "ReadFailCounter()");
    
        DumpSamplesM1D(pins, failCount);
        SimStates[SITE_1][4] = SimStates[SITE_2][4] = 0x12;  // fail hi
        SimStates[SITE_1][5] = SimStates[SITE_2][5] = 0x12;  // fail hi
        SimStates[SITE_1][6] = SimStates[SITE_2][6] = 0x12;  // fail hi
        
        OffsetSim = 0;
        PDADD.ReadDatalogStates(pins, Offset, States, SimStates);
        
        CHECK_EQUAL(SimStates, States); 
        CHECK_EQUAL(OffsetSim, Offset);
        Breakpoint("AfterTest", "ReadFailStates()");
        
        DumpUnsignedM(Offset);
        DumpUnsignedM1D(pins, States);
        
        PDADD.ReadDatalogString(pins, Offset, DatalogStr);
        Breakpoint("AfterTest", "ReadDatalogString()");
        
        simDatalogStr = ("....FFF...................................");
        CHECK_EQUAL(OffsetSim, Offset);
        CHECK_EQUAL(simDatalogStr, DatalogStr);        
        DumpUnsignedM(Offset);
        DumpStringM(DatalogStr);
        
        PDADD.EnablePattern(UTL_VOID);
        
    }
    std::cout << " ******** Fail lower than vol for some pins on first pixel board ******** " << std::endl;
    {
        DumpLevelsData(pins);        
        
        VI.SetSource(someFirstSlotPins, VI_SOURCE_LOAD_CONTINUITY);
        VI.ForceV(someFirstSlotPins, belowVol);

        VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL);    
        PDADD.EnablePattern(patMid);
        Breakpoint("AfterTest", "EnablePattern(patMid)");
        VI.StartMeasure(pins, VI_MEASURE_V, VI_MEASURE_SAMPLES);
        CHECK_EQUAL(false, VI.Wait(pins));
        Breakpoint("AfterTest", "StartMeasure PatMid()");
      
        utlSimM1D[SITE_1][4] = utlSimM1D[SITE_2][4] = belowVol;
        utlSimM1D[SITE_1][5] = utlSimM1D[SITE_2][5] = belowVol;
        utlSimM1D[SITE_1][6] = utlSimM1D[SITE_2][6] = belowVol;
        
        if (isSim())
            resultsM1D = utlSimM1D;
        VI.ReadMeasureAverage(pins, resultsM1D, utlSimM1D);
        CHECK_CLOSE(utlSimM1D, resultsM1D, 0.25);
        if (!isSim())
            DumpSamplesM1D(pins, resultsM1D);
            
        simRes = TM_FAIL;
        patRes = PDADD.GetPatternResult(simRes);
        CHECK_EQUAL(simRes, patRes);            
        Breakpoint("AfterTest", "ReadPatternResult()");
    
        simFailCount[SITE_1][4] = simFailCount[SITE_2][4] =  5;
        simFailCount[SITE_1][5] = simFailCount[SITE_2][5] =  5;
        simFailCount[SITE_1][6] = simFailCount[SITE_2][6] =  5;
        
        CHECK_EQUAL(measSamples, PDADD.ReadExecCount(pins));
        PDADD.ReadFailCounter(pins, failCount, simFailCount);
         
        CHECK_EQUAL(simFailCount, failCount);
        Breakpoint("AfterTest", "ReadFailCounter()");
    
        DumpSamplesM1D(pins, failCount);
        SimStates[SITE_1][4] = SimStates[SITE_2][4] = 0x11;  // fail lo
        SimStates[SITE_1][5] = SimStates[SITE_2][5] = 0x11;  // fail lo
        SimStates[SITE_1][6] = SimStates[SITE_2][6] = 0x11;  // fail lo
        
        OffsetSim = 0;
        PDADD.ReadDatalogStates(pins, Offset, States, SimStates);
        
        CHECK_EQUAL(SimStates, States); 
        CHECK_EQUAL(OffsetSim, Offset);
        Breakpoint("AfterTest", "ReadFailStates()");
        
        DumpUnsignedM(Offset);
        DumpUnsignedM1D(pins, States);
        
        PDADD.ReadDatalogString(pins, Offset, DatalogStr);
        Breakpoint("AfterTest", "ReadDatalogString()");
        
        simDatalogStr = ("....FFF...................................");
        CHECK_EQUAL(OffsetSim, Offset);
        CHECK_EQUAL(simDatalogStr, DatalogStr);        
        DumpUnsignedM(Offset);
        DumpStringM(DatalogStr);
        
        PDADD.EnablePattern(UTL_VOID);        
    }
    VI.ForceV(pins, 0.0, 10.0);
    VI.Disconnect(pins);              
    PDADD.DeallocatePattern(patMid);

}

