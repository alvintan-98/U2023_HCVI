#ifndef RUNTIMEDATA_HXX
#include "RunTimeData.hxx"
#endif
#include <sys/utsname.h>
#include "UnisonDriver.h"
#include "unit_test/LtxUtso.h"
#include "utl_PinML.h"
#include "support_lib/xs_digital/waveform_compiler/XS_WFCompiler.h"
#include "tester_struct.h"
#include <rtts_stubs.h>

using namespace std;

// ***************************************************************************** 
// note: m_details and testResults_ are UnitTest::Test class member data or member function parameters.
//       Passing them as parameters allows the CHECK macros to be used inside validateCycleCount() which
//       is not a member of UnitTest::Test.
static void validateCycleCount(const PinML &pins, int expectedCycleCount, const UnitTest::TestDetails& m_details, UnitTest::TestResults& testResults_, bool is_evX2 = false)
{
    UnsignedM cc = 0; 
    DIGITAL.ReadCounter( DIGITAL_CYCLE_COUNTER , cc , 0 );
    CHECK(cc == expectedCycleCount);
    if (cc != expectedCycleCount)
        cout << "    executed cycle count = " << cc << ", Expected = " << expectedCycleCount << endl;
}


// ***************************************************************************** 
// note: m_details and testResults_ are UnitTest::Test class member data or member function parameters.
//       Passing them as parameters allows the CHECK macros to be used inside validateCycleCount() which
//       is not a member of UnitTest::Test.
static void validateFailCount(const PinML &pins, FloatM expectedFailCount, const UnitTest::TestDetails& m_details, UnitTest::TestResults& testResults_, bool is_evX2 = false)
{
    UnsignedM1D fc(pins.GetNumPins(), expectedFailCount);
    DIGITAL.ReadCounter( pins , DIGITAL_FAIL_COUNTER , fc , 0 );
    
    CHECK(fc == expectedFailCount);
    if (fc != expectedFailCount)
        cout << "    executed fail count = " << fc << ", Expected = " << expectedFailCount << endl;
}

// note: m_details and testResults_ are UnitTest::Test class member data or member function parameters.
//       Passing them as parameters allows the CHECK macros to be used inside validateBurstResult() which
//       is not a member of UnitTest::Test.
static void validateBurstResult(const TMResultM& resultM, const TMResultM& expectedResult,
                                const UnitTest::TestDetails& m_details, UnitTest::TestResults& testResults_)
{
    CHECK(resultM == expectedResult);
    if (resultM != expectedResult) {
        for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
            cout << "Site " << *siteItr << " Pass/Fail status = "
                    << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS"
                            : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL"
                               : ((resultM[*siteItr] == TM_NOTEST) ? "TM_NOTEST"
                                    : "TM_TIMEOUT")))
                    << ".  Expected = " << expectedResult[*siteItr] << endl;
        }
    }
}

static bool ValidateSites(const UTL::PinML &pins, XS::WFCompiler *wfc)
{
    bool status = true;
    int err_flag, tpin, msfmm_val, msfmm_ex, setup_val, setup_ex, setup_mask = 0x01800000; // VD6SEL setup mask    
    utl_IPinML ipins = UTL_GetInternalPinML(pins);
    ipins.SetFilter(XS::WFCompilerManager::GetHardwareTypes());
    int npins = ipins.GetNumPins();

    int nsites = 0;
    const SITE *sites = UTL_SiteInfo::GetLoadedSites(nsites);
    
    for (int ii = 0; ii < npins; ii++) {
        for (int si = 0; si < nsites; si++) {
            const utl_PinSRec rec = ipins.GetFilteredPinRec(sites[si], ii);
            int tpin = rec.GetInstance();
            int site = rec.GetSite();
            if (UTL_SiteInfo::ValidActiveSite(sites[si])) { // Active site
                setup_ex = 0;
                setup_val = tr_read_int(TPA_0, SETUP, ~tpin, &err_flag);
                if ((setup_val & setup_mask) != setup_ex) {
                    status = false;
                    fprintf(stdout, "Site %d, Channel %4d, %s = 0x%08X, expect 0x%08X\n", site, tpin, " SETUP", (setup_val & setup_mask), setup_ex);
                }
                const Vx6_Attr &attr = wfc -> GetLSAttr(ii);
                bool is_msd = (attr.AttrType () == AttrMSD) ? true : false;
                if (is_msd) {
                   msfmm_ex = 0x37C7F8F7;
                   msfmm_val = tr_read_int(TPA_0, MSFMM, ~tpin, &err_flag);
		   if (msfmm_val != msfmm_ex) {
		       status = false;
                       fprintf(stdout, "Site %d, Channel %4d, %s = 0x%08X, expect 0x%08X\n", site, tpin, " MSFMM", msfmm_val, msfmm_ex); 
		   }
                }                
            }
            else { // Inactive site
                setup_ex = 0x01800000; 
                setup_val = tr_read_int(TPA_0, SETUP, ~tpin, &err_flag);
                if ((setup_val & setup_mask) != setup_ex) { 
                    status = false;
                    fprintf(stdout, "Site %d, Channel %4d, %s = 0x%08X, expect 0x%08X\n", site, tpin, " SETUP", (setup_val & setup_mask), setup_ex);
                }
                msfmm_ex = 0xFFFFFFFF;
                msfmm_val = tr_read_int(TPA_0, MSFMM, ~tpin, &err_flag);
                if (msfmm_val != msfmm_ex) {
                    status = false;
                    fprintf(stdout, "Site %d, Channel %4d, %s = 0x%08X, expect 0x%08X\n", site, tpin, " MSFMM", msfmm_val, msfmm_ex);
                }
            }
        }    
    }
    return status;
}

static void performSetup(const PinML &pins, FloatM Vref)
{
    DIGITAL.SetVihVil       ( pins , 1.0 , 0.0 );
    DIGITAL.SetVohVol       ( pins , 0.8 , 0.2 );
    DIGITAL.SetIohIol       ( pins , -0.01 , +0.01 , 1.0 );
    DIGITAL.SetRlv          ( pins , 1000.0 );
    DIGITAL.SetVref         ( pins , Vref );

    DIGITAL.SetLoadMode     ( pins , DIGITAL_LD_MODE_ACTIVE_LOAD );
    DIGITAL.Connect         ( pins , DIGITAL_DCL_TO_DUT );

    DIGITAL.SetTimeout(1.0);
}

static void disconnect(const PinML &pins)
{
    TIME.Wait(0.01);
    DIGITAL.Disconnect  ( pins , DIGITAL_ALL_PATHS );
}

static bool DBDone = false;
static int DBInstalled = 0;
static const int FX1Mask =  0x1;
static const int FX2Mask =  0x2;

TEST(InitializeAdapterBoard)
{
    static int dig_slots[] = { 13, 14, 15, 16, 18, 19, 20, 21, 45, 46, 47, 48, 50, 51, 52, 53,
                               77, 78, 79, 80, 82, 83, 84, 85, 109, 110, 111, 112, 114, 115, 116, 117 };
    if (DBDone == false) {
        BoolS slot_valid;
        StringS DB = "Site1_____";
        for (int ii = 0; ii < sizeof(dig_slots)/sizeof(dig_slots[0]); ii++) {
            BoardInfoStruct bd = SYS.TesterBoardInfo(TESTHEAD_CRATE, dig_slots[ii], slot_valid);
            if (slot_valid == true) {
                if (bd.PartName == "TH_PECFX") {
                    DB[6] = '1';
                    DBInstalled |= FX1Mask;
                }
                else if (bd.PartName == "TH_PECFX2") {
                    DB[7] = '2';
                    DBInstalled |= FX2Mask;
                }
            }
        }
        Adapterboard AB(DB);
        if (AB.Valid()) {
            BaseSymbol *symb = TR_FindSymbol((const char *)DB);
            if (symb != NULL) {
                EV_CURTP -> SetActiveLoadboard(symb);
                std::cout << "Setting Adapterboard to " << DB << std::endl;
                DBDone = true;
            }
        }
    }
    CHECK(DBDone == true);
    PinML pins("TPins");
    DLOG.Functional(pins, TM_PASS, UTL_VOID, "Pass", UTL_VOID, 10, ER_FAIL);
}

TEST(XSBurstTestMS)
{
    PinML   TPins("USED_DP");
    FloatM Vref(2.0);
    bool connectedToTester = evc_RunTime::ConnectedToTester();    
    UnitTestSetupObjects setupObjects("BurstControlTest","MyPatternSetup");
    CHECK(setupObjects.Valid());
    {

        FloatM failCount(0);
        TMResultM expectedResultsM(TM_PASS);
        int cc = 2050;
        
        cout << "1. Testing pass all sites" << endl;
        performSetup(TPins, Vref);
        cout << "  Testing DIGITAL.TestPattern(PatternMS.Start,true);" << endl; 
        TMResultM ResultsM = DIGITAL.TestPattern("PatternMS.Start",true, TM_PASS);
        validateBurstResult(ResultsM, expectedResultsM, m_details, testResults_);
        if (connectedToTester) {
            validateCycleCount(TPins, cc, m_details, testResults_);
            validateFailCount(TPins, failCount, m_details, testResults_);
        }
    
        cout << "  Testing DIGITAL.StartPattern(PatternMS.Start,true);" << endl;
        DIGITAL.StartPattern("PatternMS.Start",true);
        ResultsM = DIGITAL.WaitForPatternResult(TM_NOTEST);
        validateBurstResult(ResultsM, expectedResultsM, m_details, testResults_);
        if (connectedToTester) {
            validateCycleCount(TPins, cc, m_details, testResults_);
            validateFailCount(TPins, failCount, m_details, testResults_);
        }
        disconnect(TPins);
        
        cout << "2. Testing force fail all sites" << endl;
        Vref = 0.5;
        failCount = 2001;
        expectedResultsM = TM_FAIL;
        
        performSetup(TPins, Vref);
        cout << "  Testing DIGITAL.TestPattern(PatternMS.Start,true);" << endl; 
        ResultsM = DIGITAL.TestPattern("PatternMS.Start",true, TM_FAIL);
        validateBurstResult(ResultsM, expectedResultsM, m_details, testResults_);
        if (connectedToTester) {
            validateCycleCount(TPins, cc, m_details, testResults_);
            validateFailCount(TPins, failCount, m_details, testResults_);
        }
        cout << "  Testing DIGITAL.StartPattern(PatternMS.Start,true);" << endl;
        DIGITAL.StartPattern("PatternMS.Start",true);
        ResultsM = DIGITAL.WaitForPatternResult(TM_NOTEST);
        validateBurstResult(ResultsM, expectedResultsM, m_details, testResults_);
        if (connectedToTester) {
            validateCycleCount(TPins, cc, m_details, testResults_);
            validateFailCount(TPins, failCount, m_details, testResults_);
        }
        
        disconnect(TPins);
    
        cout << "3. Testing force SITE_1 fail" << endl;    
        Vref = 2.0;
        Vref[SITE_1] = 0.5;
        failCount = 0;
        failCount[SITE_1] = 2001;
        expectedResultsM = TM_PASS;
        expectedResultsM[SITE_1] = TM_FAIL;
        
        performSetup(TPins, Vref);    
        cout << "  Testing DIGITAL.TestPattern(PatternMS.Start,true);" << endl;         
        ResultsM = DIGITAL.TestPattern("PatternMS.Start",true, TM_FAIL);
        validateBurstResult(ResultsM, expectedResultsM, m_details, testResults_);
        if (connectedToTester) {
            validateCycleCount(TPins, cc, m_details, testResults_);
            validateFailCount(TPins, failCount, m_details, testResults_);
        }
        cout << "  Testing DIGITAL.StartPattern(PatternMS.Start,true);" << endl;
        DIGITAL.StartPattern("PatternMS.Start",true);
        ResultsM = DIGITAL.WaitForPatternResult(TM_NOTEST);
        validateBurstResult(ResultsM, expectedResultsM, m_details, testResults_);
        if (connectedToTester) {
            validateCycleCount(TPins, cc, m_details, testResults_);
            validateFailCount(TPins, failCount, m_details, testResults_);
        }
        
        disconnect(TPins);
            
        cout << "4. Testing force SITE_2 fail" << endl;    
        Vref = 2.0;
        Vref[SITE_2] = 0.5;
        failCount = 0;
        failCount[SITE_2] = 2001;
        expectedResultsM = TM_PASS;
        expectedResultsM[SITE_2] = TM_FAIL;
        
        performSetup(TPins, Vref);
        ResultsM = DIGITAL.TestPattern("PatternMS.Start",true, TM_FAIL);
        validateBurstResult(ResultsM, expectedResultsM, m_details, testResults_);
        if (connectedToTester) {
            validateCycleCount(TPins, cc, m_details, testResults_);
            validateFailCount(TPins, failCount, m_details, testResults_);
        }
        disconnect(TPins);
            
        cout << "5. Testing force SITE_1, SITE_3 fail" << endl;    
        Vref = 2.0;
        Vref[SITE_1] = Vref[SITE_3] = 0.5;
        failCount = 0;
        failCount[SITE_1] = failCount[SITE_3] = 2001;
        expectedResultsM = TM_PASS;
        expectedResultsM[SITE_1] = expectedResultsM[SITE_3] = TM_FAIL;
    
        performSetup(TPins, Vref);
        ResultsM = DIGITAL.TestPattern("PatternMS.Start",true, TM_FAIL);
        validateBurstResult(ResultsM, expectedResultsM, m_details, testResults_);
        if (connectedToTester) {
            validateCycleCount(TPins, cc, m_details, testResults_);
            validateFailCount(TPins, failCount, m_details, testResults_);
        }
        disconnect(TPins);
    
    
        cout << "6. Testing force SITE_2, SITE_4 fail" << endl;    
        Vref = 2.0;
        Vref[SITE_2] = Vref[SITE_4] = 0.5;
        failCount = 0;
        failCount[SITE_2] = failCount[SITE_4] = 2001;
        expectedResultsM = TM_PASS;
        expectedResultsM[SITE_2] = expectedResultsM[SITE_4] = TM_FAIL;
    
        performSetup(TPins, Vref);
        ResultsM = DIGITAL.TestPattern("PatternMS.Start",true, TM_FAIL);
        validateBurstResult(ResultsM, expectedResultsM, m_details, testResults_);
        if (connectedToTester) {
            validateCycleCount(TPins, cc, m_details, testResults_);
            validateFailCount(TPins, failCount, m_details, testResults_);
        }
        disconnect(TPins);
        
        cout << "7. Testing force SITE_1, SITE_2 fail" << endl;    
        Vref = 2.0;
        Vref[SITE_1] = Vref[SITE_2] = 0.5;
        failCount = 0;
        failCount[SITE_1] = failCount[SITE_2] = 2001;
        expectedResultsM = TM_PASS;
        expectedResultsM[SITE_1] = expectedResultsM[SITE_2] = TM_FAIL;
    
        performSetup(TPins, Vref);
        ResultsM = DIGITAL.TestPattern("PatternMS.Start",true, TM_FAIL);
        validateBurstResult(ResultsM, expectedResultsM, m_details, testResults_);
        if (connectedToTester) {
            validateCycleCount(TPins, cc, m_details, testResults_);
            validateFailCount(TPins, failCount, m_details, testResults_);
        }
        disconnect(TPins);
    
    
        cout << "8. Testing force SITE_3, SITE_4 fail" << endl;    
        Vref = 2.0;
        Vref[SITE_3] = Vref[SITE_4] = 0.5;
        failCount = 0;
        failCount[SITE_3] = failCount[SITE_4] = 2001;
        expectedResultsM = TM_PASS;
        expectedResultsM[SITE_3] = expectedResultsM[SITE_4] = TM_FAIL;
    
        performSetup(TPins, Vref);
        ResultsM = DIGITAL.TestPattern("PatternMS.Start",true, TM_FAIL);
        validateBurstResult(ResultsM, expectedResultsM, m_details, testResults_);
        if (connectedToTester) {
            validateCycleCount(TPins, cc, m_details, testResults_);
            validateFailCount(TPins, failCount, m_details, testResults_);
        }
        disconnect(TPins);
        
        cout << "9. Testing force SITE_1, SITE_2, SITE_3 fail" << endl;    
        Vref = 0.5;
        Vref[SITE_4] = 2.0;
        failCount = 2001;
        failCount[SITE_4] = 0;
        expectedResultsM = TM_FAIL;
        expectedResultsM[SITE_4] = TM_PASS;
    
        performSetup(TPins, Vref);
        ResultsM = DIGITAL.TestPattern("PatternMS.Start",true, TM_FAIL);
        validateBurstResult(ResultsM, expectedResultsM, m_details, testResults_);
        if (connectedToTester) {
            validateCycleCount(TPins, cc, m_details, testResults_);
            validateFailCount(TPins, failCount, m_details, testResults_);
        }
        disconnect(TPins);
    
        cout << "10. Testing force SITE_1, SITE_2, SITE_4 fail" << endl;    
        Vref = 0.5;
        Vref[SITE_3] = 2.0;
        failCount = 2001;
        failCount[SITE_3] = 0;
        expectedResultsM = TM_FAIL;
        expectedResultsM[SITE_3] = TM_PASS;
    
        performSetup(TPins, Vref);
        ResultsM = DIGITAL.TestPattern("PatternMS.Start",true, TM_FAIL);
        validateBurstResult(ResultsM, expectedResultsM, m_details, testResults_);
        if (connectedToTester) {
            validateCycleCount(TPins, cc, m_details, testResults_);
            validateFailCount(TPins, failCount, m_details, testResults_);
        }
        disconnect(TPins);
        
        cout << "11. Testing force SITE_2, SITE_3, SITE_4 fail" << endl;    
        Vref = 0.5;
        Vref[SITE_1] = 2.0;
        failCount = 2001;
        failCount[SITE_1] = 0;
        expectedResultsM = TM_FAIL;
        expectedResultsM[SITE_1] = TM_PASS;
    
        performSetup(TPins, Vref);
        ResultsM = DIGITAL.TestPattern("PatternMS.Start",true, TM_FAIL);
        validateBurstResult(ResultsM, expectedResultsM, m_details, testResults_);
        if (connectedToTester) {
            validateCycleCount(TPins, cc, m_details, testResults_);
            validateFailCount(TPins, failCount, m_details, testResults_);
        }
        disconnect(TPins);        
    }
}

TEST(XSBurstTestMS_SPR182520)
{    
    cout << endl << "Start of TEST(XSBurstTestMS_SPR182520)" << endl;
    
    PinML AllPins("DP0+DP1");
    DIGITAL.Connect(AllPins, DIGITAL_DCL_TO_DUT); // Connect the pins before test
    UnitTestSetupObjects setup_objects ("PatSetup_SPR182520");
    CHECK(setup_objects.Valid());
    
    bool connectedToTester = evc_RunTime::ConnectedToTester();   
    DIGITAL.SetTimeout(2);
    
    UTL::PatternSetup usetup("PatSetup_SPR182520");
    CHECK(usetup.Valid());
    unsigned int wfc_id = usetup.GetIdentifier();
    UTLWFCompilerSupport wfc1(wfc_id);
    if (wfc1.Valid()) {
        XS::WFCompilerManager *WCM = XS::WFCompilerManager::instance();
        XS::WFCompiler *wfc = WCM -> GetWFCompiler(wfc_id);
        if (wfc != NULL) {
            StringS Msg, PatName = "Pat_SPR182520"; 
            int num_pins = wfc -> GetNumPgids();
            DIGITAL.TestPattern(PatName); // all sites are active
            if (connectedToTester)
                CHECK(ValidateSites(AllPins, wfc));            
            Sites SaveSites = ActiveSites;        
            for (SiteIter s1 = ActiveSites.Begin(); !s1.End(); ++s1) { // set one site at a time in the sites loop
                SITE site = s1.GetValue();
                cout << "Executing Site= " << site << " Pattern= " << PatName << endl;
                RunTime.SetActiveSites(*s1);
                DIGITAL.TestPattern(PatName);
                if (connectedToTester)
                    CHECK(ValidateSites(AllPins, wfc));                
                Msg = "Site Loop " + PatName;
                RunTime.Breakpoint("AfterBurst", Msg);
            }
            if (SaveSites.GetNumSites() > 0 )
                RunTime.SetActiveSites(SaveSites);        // restore for further testing
            // Disconnect the DIGITAL
            DIGITAL.Disconnect(AllPins, DIGITAL_DCL_TO_DUT);    
        }    
    }      
 
    cout << "End of TEST(XSBurstTestMS_SPR182520)" << endl;

}

