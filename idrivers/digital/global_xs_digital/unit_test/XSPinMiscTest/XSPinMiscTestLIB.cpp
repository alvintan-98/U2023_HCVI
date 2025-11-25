////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX Corporation  2007
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
// Module:      XSPinMiscTestLIB.cpp
//
// Description:
//

#define TPA 1   // required to pick up definition of evReg
#include <RegHandler.hxx>
#undef TPA

#ifndef RUNTIMEDATA_HXX
#include <RunTimeData.hxx>
#endif
                                                                                                   
#include <utl_PinML.h>
#include <dev/UTLDigitalSupport.h>

#include "UnisonDriver.h"
#include <unit_test/LtxUtso.h>

#include "XS_Utilities.h" // for evRead, evWrite

using namespace std;

// ***************************************************************************** 
namespace {

        bool isVerbose = false; // for debug verbose mode
        std::string const DRIVERS[] = {"x_system", "awgmw", ""};
        UTL_DRIVER_MANAGER *dvrMgr = UTL_DRIVER_MANAGER::GetDriverManager();

	// return true is on simulator
        bool isSim() {
                static bool isSim = dvrMgr->isSimulator();
                return isSim;
        }

    UTL_PROPERTY_MANAGER* GetDigitalPropertyManager()
    {
        static UTL_PROPERTY_MANAGER* DigitalPropMgr = NULL;
        if (DigitalPropMgr == NULL) {
            DigitalPropMgr = UTL_DRIVER_MANAGER::GetDriverManager()->GetPropertyManager("digital");
        }
        return (DigitalPropMgr);
    }

    void DIGITAL_SetDifferentialMode(const PinML& Pins, const DigitalDiffModeM1D& Mode)
    {
        UTL_PROPERTY_MANAGER* DigitalPropMgr = GetDigitalPropertyManager();
        if (DigitalPropMgr != NULL) {
            DigitalPropMgr->WriteProperty(DIGITAL_PR_DIFFMODE, Pins, Mode);
        }
        else {
            cout << "Error: Faield to write DIGITAL_PR_DIFFMODE proeprty..." << endl;
        }
    }

    void DIGITAL_SetDifferentialMode(const PinML& Pins, const DigitalDiffModeM& Mode)
    {
        DigitalDiffModeM1D a_Mode (Pins.GetNumPins(), Mode);
        DIGITAL_SetDifferentialMode(Pins, a_Mode);
    }

    DigitalDiffModeM1D DIGITAL_GetDifferentialMode(const PinML& Pins)
    {
        DigitalDiffModeM1D DiffMode(Pins.GetNumPins()); 
        UTL_PROPERTY_MANAGER* DigitalPropMgr = GetDigitalPropertyManager();
        if (DigitalPropMgr != NULL) {
            DigitalPropMgr->GetProperty(DIGITAL_PR_DIFFMODE, Pins, DiffMode); 
        }
        else {
            cout << "Error: Faield to read DIGITAL_PR_DIFFMODE proeprty..." << endl;
        }
        return (DiffMode);
    }

    DigitalDiffModeM DIGITAL_GetDifferentialMode (const PinM& Pin)
    {
        return (DIGITAL_GetDifferentialMode ((const PinML) Pin)[0]);
    }

} // namespace

// ***************************************************************************** 

static bool DBDone = false;
static bool HasFX1Pins = false;
static bool HasFX2Pins = false;
static bool HasFXHVPins = false;
static bool HasFXHSPins = false;

static PinML get_available_pins()
{
    std::string str;
    if (HasFX1Pins) {
        if (str.size() > 0)
            str += "+";
        str += "FX1Pins";
    }
    if (HasFX2Pins) {
        if (str.size() > 0)
            str += "+";
        str += "FX2Pins16+FX2Pins32";
    }
    if (HasFXHVPins) {
        if (str.size() > 0)
            str += "+";
        str += "FXHVPins";
    }
    if (HasFXHSPins) {
        if (str.size() > 0)
            str += "+";
        str += "FXHSPins";
    }
    return PinML(str.c_str());
}

// This must be the first test
TEST (LoadBoardCheck)
{
    CHECK_ABORT_FAIL_UT(UT_ValidateLoadBoard(UT_LoadBoard(0, 0, 0, 0))); // no load board
}

TEST(Initialize)                // This test needs to be the second test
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
                    HasFX1Pins = true;
                }
                else if (bd.PartName == "TH_PECFX2") {
                    DB[7] = '2';
                    HasFX2Pins = true;
                }
                else if (bd.PartName == "TH_PECHV") {
                    DB[8] = 'V';
                    HasFXHVPins = true;
                }
                else if (bd.PartName == "TH_PECHS") {
                    DB[9] = 'S';
                    HasFXHSPins = true;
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
    PinML pins(get_available_pins());
    DLOG.Functional(pins, TM_PASS, UTL_VOID, "Pass", UTL_VOID, 10, ER_FAIL);
}

// ***************************************************************************** 

#define CHECK_LEVEL(level, voltage, voltage1)\
    DIGITAL.Set##level(pins, voltage1);\
CHECK_EQUAL( voltage, DIGITAL.Get##level(pins) ); 

#define CHECK_LEVEL_CLOSE(level, voltage, voltage1, precision)\
    DIGITAL.Set##level(pins, voltage1);\
CHECK_CLOSE( voltage, DIGITAL.Get##level(pins), precision); 


#define CHECK_LEVELS(vh, vl, high, low, high1, low1)\
    DIGITAL.Set##vh##vl(pins, high1, low1);\
CHECK_EQUAL( high, DIGITAL.Get##vh(pins));\
CHECK_EQUAL( low, DIGITAL.Get##vl(pins));

#define CHECK_LEVELS_LOAD(vh, vl, high, low, vf, high1, low1, vf1)\
    DIGITAL.Set##vh##vl(pins, high1, low1, vf1);\
    CHECK_CLOSE( high, DIGITAL.Get##vh(pins), 1e-04);\
    CHECK_CLOSE( low, DIGITAL.Get##vl(pins), 1e-04);\
    CHECK_CLOSE( vf, DIGITAL.GetVref(pins), 1e-03);


namespace{
    void ChekPerSiteCombination ()
    {
        IMPORT_UT_CONTEXT();
        PinML pins = get_available_pins();
        PinML clamp_pins = pins - PinML("FXHVPins");
        CHECK(pins.Valid());

        BaseSymbol *lvNorm = TR_FindSymbol("levels_normal");
        dvrMgr->ProcessEvent(UTL_DRIVER_EVENT_PROGRAM_START);
        for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1) {
            lvNorm -> Execute();
            CHECK_EQUAL(1 V, DIGITAL.GetVil(pins));
            CHECK_EQUAL(4 V, DIGITAL.GetVih(pins));
            CHECK_EQUAL(2 V, DIGITAL.GetVol(pins));
            CHECK_EQUAL(3 V, DIGITAL.GetVoh(pins));
            CHECK_CLOSE(5 mA, DIGITAL.GetIol(pins), 1e-04);
            CHECK_CLOSE(-5 mA, DIGITAL.GetIoh(pins), 1e-04);
            CHECK_CLOSE(1.5 V, DIGITAL.GetVref(pins), 1e-03);
            CHECK_EQUAL(-1 V, DIGITAL.GetVcl(clamp_pins));
            CHECK_EQUAL(6 V, DIGITAL.GetVch(clamp_pins));
        }
        dvrMgr->ProcessEvent(UTL_DRIVER_EVENT_END_OF_TEST);
    }
    void CheckLevelsOnSiteCombinations()
    {
        IMPORT_UT_CONTEXT();
        Sites savedSites = ActiveSites;
        // Iterate though all combinations of loaded sites
        unsigned int loadedSitesMask((1 << LoadedSites.GetNumSites()) - 1); // e.g. 3 sites -> (1 << 3) - 1 = 0x7 = binary 111
        for(unsigned int siteMask(1); siteMask <= loadedSitesMask; ++siteMask) {

            unsigned int siteNum(1);
            Sites currentSites;
            unsigned int siteMaskCopy(siteMask);
            while(siteMaskCopy) {
                if(siteMaskCopy & 0x1)
                    currentSites += (SITE)siteNum;
                siteMaskCopy >>=  1;
                ++siteNum;
            };
            RunTime.SetActiveSites(currentSites);            
            ChekPerSiteCombination();
        }
        RunTime.SetActiveSites(savedSites);
    }
}
        
TEST(LevelsObject)
{
    PinML pins = get_available_pins();
    FloatM1D vih(pins.GetNumPins());
    FloatM1D vil(pins.GetNumPins());
    FloatM1D vih_invalid(pins.GetNumPins());
    FloatM1D vil_invalid(pins.GetNumPins());
    FloatM1D vch(pins.GetNumPins());
    FloatM1D vcl(pins.GetNumPins());
    FloatM1D vch_invalid(pins.GetNumPins());
    FloatM1D vcl_invalid(pins.GetNumPins());

    CHECK(pins.Valid());
    cout << "Running Levels Object Test..." << endl;

    CheckLevelsOnSiteCombinations();

}

#define DEBUG_PINMODES false
#define CheckMode(mode, value)\
        DIGITAL.Set##mode##Mode(pins, value);\
if(DEBUG_PINMODES){\
    cout << "DIGITL.Set"#mode"Mode " << value << endl;\
    cout << "DIGITL.Get"#mode"Mode " << DIGITAL.Get##mode##Mode(pins) << endl;}\
CHECK( value == DIGITAL.Get##mode##Mode(pins) ); 

TEST(XS_PinModes)
{
    PinML pins(get_available_pins());
    CHECK(pins.Valid());

    // Clear the Pin fail mask, so the compare mode doesn't read back as mask
    evReg.Write (CBALL, 0, 0x3);
    evReg.Write (FAPFM, 0, 0xaaaaaaaa);
    evReg.Write (CBALL, 0, 0x2);

    cout << "Running Pin Modes Test..." << endl;
    int size = pins.GetNumPins();

    DigitalDrvModeM1D drvMode(size);

    for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter) 
        for (int i = 0; i < size; ++i)
            drvMode[*siter][i] = DIGITAL_DRV_MODE((i + size * *siter) % 5);
    CheckMode(Drive, drvMode);

    DigitalCmpModeM1D cmpMode(size);
    for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter) 
        for (int i = 0; i < size; ++i)
            cmpMode[*siter][i] = DIGITAL_CMP_MODE((i + size * *siter) % 4);

    CheckMode(Compare, cmpMode);

    DigitalLoadModeM1D loadMode(size);
    for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter) {
        for (int i = 0; i < size; ++i) {
            int pgid = UTL_GetPgidFromPinM(pins[i]);
            int modval = (pgid < 16) ? 3 : ((pgid >= 64) && (pgid < 80)) ? 2 : 4;
            loadMode[*siter][i] = DIGITAL_LOAD_MODE((i + size * *siter) % modval);
        }
    }
    CheckMode(Load, loadMode);
}

TEST(PatternSetup_PinModes)
{
    UnitTestSetupObjects setupObjects("MPSA");
    CHECK(setupObjects.Valid());
    typedef std::map<DIGITAL_LOAD_MODE, evPM_pin_termination_t> LD_MODE_MAP_t;
    LD_MODE_MAP_t loadModeMap;
    loadModeMap.insert(LD_MODE_MAP_t::value_type(DIGITAL_LD_MODE_ACTIVE_LOAD, EVPM_TerminationActiveLoad));
    loadModeMap.insert(LD_MODE_MAP_t::value_type(DIGITAL_LD_MODE_OFF, EVPM_TerminationLoadOff));
    loadModeMap.insert(LD_MODE_MAP_t::value_type(DIGITAL_LD_MODE_VTT, EVPM_TerminationVTT));
    loadModeMap.insert(LD_MODE_MAP_t::value_type(DIGITAL_LD_MODE_HVTT, EVPM_TerminationHVTT));

    typedef std::map<DIGITAL_DRV_MODE, evPM_pin_drive_t> DRV_MODE_MAP_t;
    DRV_MODE_MAP_t drvModeMap;
    drvModeMap.insert(DRV_MODE_MAP_t::value_type(DIGITAL_DRV_MODE_PATTERN, EVPM_DriveNorm));
    drvModeMap.insert(DRV_MODE_MAP_t::value_type(DIGITAL_DRV_MODE_LOW, EVPM_DriveLow));
    drvModeMap.insert(DRV_MODE_MAP_t::value_type(DIGITAL_DRV_MODE_HIGH, EVPM_DriveHigh));
    drvModeMap.insert(DRV_MODE_MAP_t::value_type(DIGITAL_DRV_MODE_OFF, EVPM_DriveOff));
    drvModeMap.insert(DRV_MODE_MAP_t::value_type(DIGITAL_DRV_MODE_ON, EVPM_DriveOn));

    typedef std::map<DIGITAL_CMP_MODE, evPM_pin_compare_t> CMP_MODE_MAP_t;
    CMP_MODE_MAP_t cmpModeMap;
    cmpModeMap.insert(CMP_MODE_MAP_t::value_type(DIGITAL_CMP_MODE_PATTERN, EVPM_CompareNorm));
    cmpModeMap.insert(CMP_MODE_MAP_t::value_type(DIGITAL_CMP_MODE_MASK, EVPM_CompareMask));

    typedef std::map<DIGITAL_DIFF_MODE, evPM_pin_diff_t> DIFF_MODE_MAP_t;
    DIFF_MODE_MAP_t diffModeMap;
    diffModeMap.insert(DIFF_MODE_MAP_t::value_type(DIGITAL_DIFF_NONE, EVPM_DiffNorm));
    diffModeMap.insert(DIFF_MODE_MAP_t::value_type(DIGITAL_DIFF_INPUT, EVPM_DiffIn));
    diffModeMap.insert(DIFF_MODE_MAP_t::value_type(DIGITAL_DIFF_OUTPUT, EVPM_DiffOut));
    diffModeMap.insert(DIFF_MODE_MAP_t::value_type(DIGITAL_DIFF_BIDIRECT, EVPM_DiffBidirect));

    EVO_PatSetup* setup = (EVO_PatSetup *)TR_FindSymbol("MPSA", EV_PAT_SETUP);
    if (setup != NULL) {
        PinML pins(get_available_pins());
        CHECK(pins.Valid());

        cout << "Running PatternSetup Pin Modes Test..." << endl;
        int size = pins.GetNumPins();

        //The number of pinmode subrows in una file matches the number of pins in the pin group
        //i.e each pin in AllPins has a pin mode subrow defined. 
        for (int ii = 0; ii < size; ii++) {
            //Get the pin's pin mode subrow
            int pgid = UTL_GetPgidFromPinM(pins[ii]);
            static int row_lu[] = { 0, 1, 2, 2, 3, 4 };
            static int subrow_lu[] = { 0xF, 0xF, 0x1F, 0x1F, 0xF, 0xF };
            int rownum = row_lu[pgid / 16];
            int subrownum = pgid & subrow_lu[pgid / 16];
            const EVM_PinModesRow *row = setup -> GetPinModesRow(rownum, subrownum);
            CHECK(row != NULL);
            if (row != NULL) {
                CHECK_EQUAL(row->GetDrive(), drvModeMap[DIGITAL.GetDriveMode(pins[ii])[SITE_1]]);
                if ( row->GetDrive() != drvModeMap[DIGITAL.GetDriveMode(pins[ii])[SITE_1]])
                    cout << "Row =" << ii <<", Drive mode" << endl;
                CHECK_EQUAL(row->GetCompare(), cmpModeMap[DIGITAL.GetCompareMode(pins[ii])[SITE_1]]);
                if (row->GetCompare() != cmpModeMap[DIGITAL.GetCompareMode(pins[ii])[SITE_1]])
                    cout << "Row =" << ii <<", Compare mode" << endl;
                CHECK_EQUAL(row->GetTermination(), loadModeMap[DIGITAL.GetLoadMode(pins[ii])[SITE_1]]);
                if ( row->GetTermination() != loadModeMap[DIGITAL.GetLoadMode(pins[ii])[SITE_1]])
                    cout << "Row =" << ii <<", Termination mode" << endl;
                if (pgid >= 16) {
                    CHECK_EQUAL(row->GetDiff(), diffModeMap[DIGITAL_GetDifferentialMode(pins[ii])[SITE_1]]);
                    if ( row->GetDiff() != diffModeMap[DIGITAL_GetDifferentialMode(pins[ii])[SITE_1]])
                        cout << "Row =" << ii <<", Differential mode" << endl;
                }
            }
        }
    }
}

TEST(XS_DRIVESTATES)
{
    PinML pins(get_available_pins());
    cout << "Running Pin Drive States Test..." << endl;

    CHECK(pins.Valid());

    DIGITAL.SetDriveMode(pins, DIGITAL_DRV_MODE_PATTERN);
    CHECK_EQUAL(DIGITAL_DRV_MODE_PATTERN, DIGITAL.GetDriveMode(pins));

    DIGITAL.SetDriveState(pins, DIGITAL_DRV_STATE_HIGH);
    CHECK_EQUAL(DIGITAL_DRV_STATE_HIGH, DIGITAL.GetDriveState(pins));
    DIGITAL.SetDriveState(pins, DIGITAL_DRV_STATE_LOW);
    CHECK_EQUAL(DIGITAL_DRV_STATE_LOW, DIGITAL.GetDriveState(pins));
    DIGITAL.SetDriveState(pins, DIGITAL_DRV_STATE_OFF);
    CHECK_EQUAL(DIGITAL_DRV_STATE_OFF, DIGITAL.GetDriveState(pins));

    DIGITAL.SetDriveMode(pins, DIGITAL_DRV_MODE_HIGH);

    DIGITAL.SetDriveState(pins, DIGITAL_DRV_STATE_LOW);
    CHECK_EQUAL(DIGITAL_DRV_STATE_HIGH, DIGITAL.GetDriveState(pins));
    DIGITAL.SetDriveState(pins, DIGITAL_DRV_STATE_OFF);
    CHECK_EQUAL(DIGITAL_DRV_STATE_HIGH, DIGITAL.GetDriveState(pins));

    DIGITAL.SetDriveMode(pins, DIGITAL_DRV_MODE_LOW);

    DIGITAL.SetDriveState(pins, DIGITAL_DRV_STATE_HIGH);
    CHECK_EQUAL(DIGITAL_DRV_STATE_LOW, DIGITAL.GetDriveState(pins));
    DIGITAL.SetDriveState(pins, DIGITAL_DRV_STATE_OFF);
    CHECK_EQUAL(DIGITAL_DRV_STATE_LOW, DIGITAL.GetDriveState(pins));

    DIGITAL.SetDriveMode(pins, DIGITAL_DRV_MODE_OFF);

    DIGITAL.SetDriveState(pins, DIGITAL_DRV_STATE_HIGH);
    CHECK_EQUAL(DIGITAL_DRV_STATE_OFF, DIGITAL.GetDriveState(pins));
    DIGITAL.SetDriveState(pins, DIGITAL_DRV_STATE_LOW);
    CHECK_EQUAL(DIGITAL_DRV_STATE_OFF, DIGITAL.GetDriveState(pins));

    DIGITAL.SetDriveMode(pins, DIGITAL_DRV_MODE_ON);

    DIGITAL.SetDriveState(pins, DIGITAL_DRV_STATE_LOW);
    CHECK_EQUAL(DIGITAL_DRV_STATE_LOW, DIGITAL.GetDriveState(pins));
    DIGITAL.SetDriveState(pins, DIGITAL_DRV_STATE_HIGH);
    CHECK_EQUAL(DIGITAL_DRV_STATE_HIGH, DIGITAL.GetDriveState(pins));
    DIGITAL.SetDriveState(pins, DIGITAL_DRV_STATE_OFF);
    CHECK_EQUAL(DIGITAL_DRV_STATE_HIGH, DIGITAL.GetDriveState(pins));

    DigitalDrvModeM1D mode(pins.GetNumPins());
    DigitalDrvStateM1D state (pins.GetNumPins());
    int totalCount = 0;
    for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter) {
        for (int i = 0; i < pins.GetNumPins(); ++i) {
            state[*siter][i] = DIGITAL_DRV_STATE(totalCount % 3);
            mode[*siter][i] = DIGITAL_DRV_MODE(totalCount++ % 5);
        }
    }

    DIGITAL.SetDriveMode(pins, mode);
    DIGITAL.SetDriveState(pins, state);

    DigitalDrvModeM1D getMode = DIGITAL.GetDriveMode(pins);
    DigitalDrvStateM1D getState = DIGITAL.GetDriveState(pins);

    for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter) {
        for (int i = 0; i < pins.GetNumPins(); ++i) {
            CHECK_EQUAL(getMode, mode);
            DIGITAL_DRV_MODE m = mode[*siter][i];
            DIGITAL_DRV_MODE gm = getMode[*siter][i];
            DIGITAL_DRV_STATE s = state[*siter][i];
            DIGITAL_DRV_STATE gs = getState[*siter][i];

            switch (m) {
                case DIGITAL_DRV_MODE_PATTERN:
                    CHECK_EQUAL(s, gs);
                    break;
                case DIGITAL_DRV_MODE_HIGH:
                    CHECK_EQUAL(DIGITAL_DRV_STATE_HIGH, gs);
                    break;
                case DIGITAL_DRV_MODE_LOW:
                    CHECK_EQUAL(DIGITAL_DRV_STATE_LOW, gs);
                    break;
                case DIGITAL_DRV_MODE_ON:
                    if (s == DIGITAL_DRV_STATE_OFF)
                        s = DIGITAL_DRV_STATE_HIGH;     // Use state prior to off setting.

                    CHECK_EQUAL(s, gs);
                    break;
                case DIGITAL_DRV_MODE_OFF:
                    CHECK_EQUAL(DIGITAL_DRV_STATE_OFF, gs);
                    break;
            }
#ifdef DEBUG_PIN_STATES
            cout << " mode " << m << " getMode " << gm << " state " << s <<  " getState " << gs << endl;
#endif
        }
    }
}

TEST(XS_CMPSTATES)
{
    PinML pins = get_available_pins();
    PinML diff_pins = pins - PinML("FX1Pins");
    cout << "Running Pin Compare States Test..." << endl;
    CHECK(pins.Valid());

    TMResultM Result;
    DigitalCmpStateM1D CompareState;
    DigitalDrvStateM1D DriveState;

    DIGITAL.Disconnect(pins, DIGITAL_DCL_TO_DUT);
    DIGITAL.SetDriveMode(pins, DIGITAL_DRV_MODE_PATTERN);
    DIGITAL.SetLoadMode(pins, DIGITAL_LD_MODE_ACTIVE_LOAD);
    if (diff_pins.GetNumPins() > 0)
        DIGITAL_SetDifferentialMode(diff_pins, DIGITAL_DIFF_NONE);
    DIGITAL.SetVihVil(pins, 3 V, 0 V);
    DIGITAL.SetVohVol(pins, 2 V, 1 V);
    DIGITAL.SetIohIol(pins, -5 mA, 5 mA, 1.5 V);
    DIGITAL.SetVref(pins, 1.5 V);

    struct timespec delay;
    delay.tv_sec = 0;
    delay.tv_nsec = 1;

    nanosleep(&delay, NULL);
    // ************** (1) Drive Mode: pattern | Drive State: off | Compare State: float
    DIGITAL.SetDriveState(pins, DIGITAL_DRV_STATE_OFF);
    DigitalCmpStateM simValue;

    simValue = DIGITAL_CMP_STATE_FLOAT;
    // delay to allow the driver a little time to reach the float state
    delay.tv_nsec = 10e6; // 10 million nSec = 10 mS
    nanosleep(&delay, NULL);
    DIGITAL.ReadCompareState(pins, CompareState, simValue);
    CHECK_EQUAL(DIGITAL_CMP_STATE_FLOAT, CompareState);
    Result = DIGITAL.TestCompareState(pins, DIGITAL_CMP_STATE_LOW, TMResultM(TM_FAIL));
    CHECK_EQUAL(TMResultM(TM_FAIL), Result);
    Result = DIGITAL.TestCompareState(pins, DIGITAL_CMP_STATE_HIGH, TMResultM(TM_FAIL));
    CHECK_EQUAL(TMResultM(TM_FAIL), Result);
    Result = DIGITAL.TestCompareState(pins, DIGITAL_CMP_STATE_FLOAT, TMResultM(TM_PASS));
    CHECK_EQUAL(TMResultM(TM_PASS), Result);
    Result = DIGITAL.TestCompareState(pins, DIGITAL_CMP_STATE_REVERSE, TMResultM(TM_FAIL));
    CHECK_EQUAL(TMResultM(TM_FAIL), Result);

    // ************** (2) Drive Mode: pattern | Drive State: L | Compare State: L
    DIGITAL.SetDriveState(pins, DIGITAL_DRV_STATE_LOW);

    simValue = DIGITAL_CMP_STATE_LOW;
    DIGITAL.ReadCompareState(pins, CompareState, simValue);
    CHECK_EQUAL(DIGITAL_CMP_STATE_LOW, CompareState);
    Result = DIGITAL.TestCompareState(pins, DIGITAL_CMP_STATE_LOW, TMResultM(TM_PASS));
    CHECK_EQUAL(TMResultM(TM_PASS), Result);
    Result = DIGITAL.TestCompareState(pins, DIGITAL_CMP_STATE_HIGH, TMResultM(TM_FAIL));
    CHECK_EQUAL(TMResultM(TM_FAIL), Result);
    Result = DIGITAL.TestCompareState(pins, DIGITAL_CMP_STATE_FLOAT, TMResultM(TM_FAIL));
    CHECK_EQUAL(TMResultM(TM_FAIL), Result);
    Result = DIGITAL.TestCompareState(pins, DIGITAL_CMP_STATE_REVERSE, TMResultM(TM_FAIL));
    CHECK_EQUAL(TMResultM(TM_FAIL), Result);

    // ************** (3) Drive Mode: pattern | Drive State: H | Compare State: H
    DIGITAL.SetDriveState(pins, DIGITAL_DRV_STATE_HIGH);

    simValue = DIGITAL_CMP_STATE_HIGH;
    DIGITAL.ReadCompareState(pins, CompareState, simValue);
    CHECK_EQUAL(DIGITAL_CMP_STATE_HIGH, CompareState);
    Result = DIGITAL.TestCompareState(pins, DIGITAL_CMP_STATE_LOW, TMResultM(TM_FAIL));
    CHECK_EQUAL(TMResultM(TM_FAIL), Result);
    Result = DIGITAL.TestCompareState(pins, DIGITAL_CMP_STATE_HIGH, TMResultM(TM_PASS));
    CHECK_EQUAL(TMResultM(TM_PASS), Result);
    Result = DIGITAL.TestCompareState(pins, DIGITAL_CMP_STATE_FLOAT, TMResultM(TM_FAIL));
    CHECK_EQUAL(TMResultM(TM_FAIL), Result);
    Result = DIGITAL.TestCompareState(pins, DIGITAL_CMP_STATE_REVERSE, TMResultM(TM_FAIL));
    CHECK_EQUAL(TMResultM(TM_FAIL), Result);

    // ************** (4) Drive Mode: pattern | Drive State: off | Compare State: reverse
    DIGITAL.SetVohVol(pins, 1 V, 2 V);
        nanosleep(&delay, NULL);
    DIGITAL.SetDriveState(pins, DIGITAL_DRV_STATE_OFF);

    simValue = DIGITAL_CMP_STATE_REVERSE;
    DIGITAL.ReadCompareState(pins, CompareState, simValue);
    CHECK_EQUAL(DIGITAL_CMP_STATE_REVERSE, CompareState);
    Result = DIGITAL.TestCompareState(pins, DIGITAL_CMP_STATE_LOW, TMResultM(TM_FAIL));
    CHECK_EQUAL(TMResultM(TM_FAIL), Result);
    Result = DIGITAL.TestCompareState(pins, DIGITAL_CMP_STATE_HIGH, TMResultM(TM_FAIL));
    CHECK_EQUAL(TMResultM(TM_FAIL), Result);
    Result = DIGITAL.TestCompareState(pins, DIGITAL_CMP_STATE_FLOAT, TMResultM(TM_FAIL));
    CHECK_EQUAL(TMResultM(TM_FAIL), Result);
    Result = DIGITAL.TestCompareState(pins, DIGITAL_CMP_STATE_REVERSE, TMResultM(TM_PASS));
    CHECK_EQUAL(TMResultM(TM_PASS), Result);

    // ************** (5) Drive Mode: off | Compare State: reverse
    DIGITAL.SetDriveMode(pins, DIGITAL_DRV_MODE_OFF);


    simValue = DIGITAL_CMP_STATE_REVERSE;
    DIGITAL.ReadCompareState(pins, CompareState, simValue);
    CHECK_EQUAL(DIGITAL_CMP_STATE_REVERSE, CompareState);
    Result = DIGITAL.TestCompareState(pins, DIGITAL_CMP_STATE_LOW, TMResultM(TM_FAIL));
    CHECK_EQUAL(TMResultM(TM_FAIL), Result);
    Result = DIGITAL.TestCompareState(pins, DIGITAL_CMP_STATE_HIGH, TMResultM(TM_FAIL));
    CHECK_EQUAL(TMResultM(TM_FAIL), Result);
    Result = DIGITAL.TestCompareState(pins, DIGITAL_CMP_STATE_FLOAT, TMResultM(TM_FAIL));
    CHECK_EQUAL(TMResultM(TM_FAIL), Result);
    Result = DIGITAL.TestCompareState(pins, DIGITAL_CMP_STATE_REVERSE, TMResultM(TM_PASS));
    CHECK_EQUAL(TMResultM(TM_PASS), Result);

    // ************** (6) Drive Mode: off | Compare State: float
    DIGITAL.SetVohVol(pins, 2 V, 1 V);
        nanosleep(&delay, NULL);

    simValue = DIGITAL_CMP_STATE_FLOAT;
    DIGITAL.ReadCompareState(pins, CompareState, simValue);
    CHECK_EQUAL(DIGITAL_CMP_STATE_FLOAT, CompareState);
    Result = DIGITAL.TestCompareState(pins, DIGITAL_CMP_STATE_LOW, TMResultM(TM_FAIL));
    CHECK_EQUAL(TMResultM(TM_FAIL), Result);
    Result = DIGITAL.TestCompareState(pins, DIGITAL_CMP_STATE_HIGH, TMResultM(TM_FAIL));
    CHECK_EQUAL(TMResultM(TM_FAIL), Result);
    Result = DIGITAL.TestCompareState(pins, DIGITAL_CMP_STATE_FLOAT, TMResultM(TM_PASS));
    CHECK_EQUAL(TMResultM(TM_PASS), Result);
    Result = DIGITAL.TestCompareState(pins, DIGITAL_CMP_STATE_REVERSE, TMResultM(TM_FAIL));
    CHECK_EQUAL(TMResultM(TM_FAIL), Result);

    // ************** (7) Drive Mode: high | Compare State: high
    DIGITAL.SetDriveMode(pins, DIGITAL_DRV_MODE_HIGH);

    simValue = DIGITAL_CMP_STATE_HIGH;
    DIGITAL.ReadCompareState(pins, CompareState, simValue);
    CHECK_EQUAL(DIGITAL_CMP_STATE_HIGH, CompareState);
    Result = DIGITAL.TestCompareState(pins, DIGITAL_CMP_STATE_LOW, TMResultM(TM_FAIL));
    CHECK_EQUAL(TMResultM(TM_FAIL), Result);
    Result = DIGITAL.TestCompareState(pins, DIGITAL_CMP_STATE_HIGH, TMResultM(TM_PASS));
    CHECK_EQUAL(TMResultM(TM_PASS), Result);
    Result = DIGITAL.TestCompareState(pins, DIGITAL_CMP_STATE_FLOAT, TMResultM(TM_FAIL));
    CHECK_EQUAL(TMResultM(TM_FAIL), Result);
    Result = DIGITAL.TestCompareState(pins, DIGITAL_CMP_STATE_REVERSE, TMResultM(TM_FAIL));
    CHECK_EQUAL(TMResultM(TM_FAIL), Result);

    // ************** (8) Drive Mode: low | Compare State: low
    DIGITAL.SetDriveMode(pins, DIGITAL_DRV_MODE_LOW);
    simValue = DIGITAL_CMP_STATE_LOW;
    DIGITAL.ReadCompareState(pins, CompareState, simValue);
    CHECK_EQUAL(DIGITAL_CMP_STATE_LOW, CompareState);
    Result = DIGITAL.TestCompareState(pins, DIGITAL_CMP_STATE_LOW, TMResultM(TM_PASS));
    CHECK_EQUAL(TMResultM(TM_PASS), Result);
    Result = DIGITAL.TestCompareState(pins, DIGITAL_CMP_STATE_HIGH, TMResultM(TM_FAIL));
    CHECK_EQUAL(TMResultM(TM_FAIL), Result);
    Result = DIGITAL.TestCompareState(pins, DIGITAL_CMP_STATE_FLOAT, TMResultM(TM_FAIL));
    CHECK_EQUAL(TMResultM(TM_FAIL), Result);
    Result = DIGITAL.TestCompareState(pins, DIGITAL_CMP_STATE_REVERSE, TMResultM(TM_FAIL));
    CHECK_EQUAL(TMResultM(TM_FAIL), Result);


    // ************** (9) Drive Mode: on | Compare State: low
    DIGITAL.SetDriveMode(pins, DIGITAL_DRV_MODE_OFF);
    DIGITAL.SetDriveMode(pins, DIGITAL_DRV_MODE_ON);

    simValue = DIGITAL_CMP_STATE_LOW;
    DIGITAL.ReadCompareState(pins, CompareState, simValue);
    CHECK_EQUAL(DIGITAL_CMP_STATE_LOW, CompareState);
    Result = DIGITAL.TestCompareState(pins, DIGITAL_CMP_STATE_LOW, TMResultM(TM_PASS));
    CHECK_EQUAL(TMResultM(TM_PASS), Result);
    Result = DIGITAL.TestCompareState(pins, DIGITAL_CMP_STATE_HIGH, TMResultM(TM_FAIL));
    CHECK_EQUAL(TMResultM(TM_FAIL), Result);
    Result = DIGITAL.TestCompareState(pins, DIGITAL_CMP_STATE_FLOAT, TMResultM(TM_FAIL));
    CHECK_EQUAL(TMResultM(TM_FAIL), Result);
    Result = DIGITAL.TestCompareState(pins, DIGITAL_CMP_STATE_REVERSE, TMResultM(TM_FAIL));
    CHECK_EQUAL(TMResultM(TM_FAIL), Result);

    // ************** (10) Drive Mode: on | Compare State: high

    DIGITAL.SetDriveMode(pins, DIGITAL_DRV_MODE_HIGH);
    DIGITAL.SetDriveMode(pins, DIGITAL_DRV_MODE_OFF);
    DIGITAL.SetDriveMode(pins, DIGITAL_DRV_MODE_ON);

    simValue = DIGITAL_CMP_STATE_HIGH;
    DIGITAL.ReadCompareState(pins, CompareState, simValue);
    CHECK_EQUAL(DIGITAL_CMP_STATE_HIGH, CompareState);
    Result = DIGITAL.TestCompareState(pins, DIGITAL_CMP_STATE_LOW, TMResultM(TM_FAIL));
    CHECK_EQUAL(TMResultM(TM_FAIL), Result);
    Result = DIGITAL.TestCompareState(pins, DIGITAL_CMP_STATE_HIGH, TMResultM(TM_PASS));
    CHECK_EQUAL(TMResultM(TM_PASS), Result);
    Result = DIGITAL.TestCompareState(pins, DIGITAL_CMP_STATE_FLOAT, TMResultM(TM_FAIL));
    CHECK_EQUAL(TMResultM(TM_FAIL), Result);
    Result = DIGITAL.TestCompareState(pins, DIGITAL_CMP_STATE_REVERSE, TMResultM(TM_FAIL));
    CHECK_EQUAL(TMResultM(TM_FAIL), Result);
}

TEST(XS_CMPSTATES_SEQUENTIAL)
{
    PinML pins = get_available_pins();
    PinML diff_pins = pins - PinML("FX1Pins");
    cout << "Running Pin Compare States Sequential Test..." << endl;
    CHECK(pins.Valid());

    TMResultM Result;
    DigitalCmpStateM1D CompareState(pins.GetNumPins());
    DigitalDrvStateM1D DriveState(pins.GetNumPins());
        FloatM1D delay(pins.GetNumPins(), isSim() ? 0 : 0.1);

    DIGITAL.Disconnect(pins, DIGITAL_DCL_TO_DUT);
    DIGITAL.SetVihVil(pins, 3 V, 0 V);
    DIGITAL.SetVohVol(pins, 2 V, 1 V);
    DIGITAL.SetIohIol(pins, -5 mA, 5 mA, 1.5 V);
    DIGITAL.SetDriveMode(pins, DIGITAL_DRV_MODE_PATTERN);
    DIGITAL.SetLoadMode(pins, DIGITAL_LD_MODE_ACTIVE_LOAD);
    if (diff_pins.GetNumPins() > 0)
        DIGITAL_SetDifferentialMode(diff_pins, DIGITAL_DIFF_NONE);

    typedef std::map<DIGITAL_CMP_STATE, DIGITAL_DRV_STATE> STATE_MAP; 
    STATE_MAP m;
        //TestCompareStateSuquential() below should pass on the following 
        // compare/drive  and fail on all othres combinations
    m.insert(STATE_MAP::value_type(DIGITAL_CMP_STATE_LOW, DIGITAL_DRV_STATE_LOW));
    m.insert(STATE_MAP::value_type(DIGITAL_CMP_STATE_HIGH, DIGITAL_DRV_STATE_HIGH));
    m.insert(STATE_MAP::value_type(DIGITAL_CMP_STATE_FLOAT, DIGITAL_DRV_STATE_OFF));
    m.insert(STATE_MAP::value_type(DIGITAL_CMP_STATE_REVERSE, DIGITAL_DRV_STATE_OFF));
        
    for (int i = DIGITAL_CMP_STATE_LOW; i <= DIGITAL_CMP_STATE_REVERSE; i++) {

        if (DIGITAL_CMP_STATE(i) == DIGITAL_CMP_STATE_REVERSE) 
            DIGITAL.SetVohVol(pins, 1 V, 2 V);

		//Set Drive State to the corresponding compare states, the one on which the test whould pass
        DriveState = m[ DIGITAL_CMP_STATE(i)];
		//Test for pass/fail on all drive/copare state pairs
        for (int s = DIGITAL_CMP_STATE_LOW; s <= DIGITAL_CMP_STATE_REVERSE; s++) {
            CompareState = DIGITAL_CMP_STATE(s);
            Result = DIGITAL.TestCompareStateSequential(pins, DriveState, CompareState, delay, TMResultM(DIGITAL_CMP_STATE(i) == DIGITAL_CMP_STATE(s) ? TM_PASS : TM_FAIL));
			//Check for TM_PASS on the corresponding drive state, TM_FAIL otherwise
            CHECK_EQUAL(TMResultM(DIGITAL_CMP_STATE(i) == DIGITAL_CMP_STATE(s) ? TM_PASS : TM_FAIL), Result);
        }
    }
}


// ******************************************************************************************************

TEST(XSTestConnect)
{
    PinML AllPins = get_available_pins();

    CHECK(AllPins.Valid());

    DIGITAL.Connect(AllPins, DIGITAL_DCL_TO_DUT);
    CHECK_EQUAL( CONNECT_ON, DIGITAL.GetConnectState(AllPins, DIGITAL_DCL_TO_DUT));

    DIGITAL.Disconnect(AllPins, DIGITAL_DCL_TO_DUT);
    CHECK_EQUAL( CONNECT_OFF, DIGITAL.GetConnectState(AllPins, DIGITAL_DCL_TO_DUT));

    DIGITAL.Connect(AllPins, DIGITAL_DCL_TO_DUT);
    CHECK_EQUAL( CONNECT_ON, DIGITAL.GetConnectState(AllPins, DIGITAL_DCL_TO_DUT));

    DIGITAL.Disconnect(AllPins, DIGITAL_ALL_PATHS);
    CHECK_EQUAL( CONNECT_OFF, DIGITAL.GetConnectState(AllPins, DIGITAL_DCL_TO_DUT));
}

TEST(XS_PowerCycle)
{
    cout << "Running Power Cycle Test..." << endl;
    PinML AllPins = get_available_pins();
    CHECK(AllPins.Valid());
    if (AllPins.GetNumPins() < 1) {
        std::cout << "  No valid FX pins available. Skipping test." << std::endl;
        return;
    }
    PinM fxPin(AllPins[0]); // only one pin is needed for this test

    FloatM VIHlvl(4.0);
    DIGITAL.Connect(fxPin, DIGITAL_DCL_TO_DUT);
    DIGITAL.SetVihVil(fxPin, VIHlvl, 1.0);
    DIGITAL.SetDriveMode(fxPin, DIGITAL_DRV_MODE_HIGH);

    VI.Connect(fxPin, VI_TO_DUT, VI_MODE_VM);
    FloatM measV;
    VI.SetMeasureSamples(fxPin, 10);
    VI.MeasureVAverage(fxPin, measV, VIHlvl);
    CHECK_CLOSE(VIHlvl, measV, 100.0e-3); // check that we measure 4V (100mV tolerance)

    // Read the original offset and gain values
    IntS offsetVal1, gainVal1;
    evRead(PEDVHOF, fxPin, offsetVal1);
    evRead(PEDVHGN, fxPin, gainVal1);

    // Write the PEDVH offset and gain registers with bad values
    IntS writeVal(0xFFFF);
    evWrite(PEDVHOF, fxPin, writeVal);
    evWrite(PEDVHGN, fxPin, writeVal);

    IntS offsetValBad, gainValBad;
    evRead(PEDVHOF, fxPin, offsetValBad);
    evRead(PEDVHGN, fxPin, gainValBad);
    CHECK_EQUAL(writeVal, offsetValBad);
    CHECK_EQUAL(writeVal, gainValBad);

    DIGITAL.Disconnect(fxPin, DIGITAL_ALL_PATHS);
    VI.Disconnect(fxPin);

    dvrMgr->ProcessEvent(UTL_DRIVER_EVENT_POWER_CYCLED); // power cycle event should reset the cal values (PEDVH regs)
    FloatS regVal;
    evRead(PECVH, fxPin, regVal); // SPR154901 was caused by PECVH being set to 7V after toggling DUT power
    CHECK_CLOSE(0.5, regVal, 100.0e-3); // verify that now, power cycle event resets PECVH back to default of 0.5V

    // Check that the offset and gain values were reset back to what they were before messing them up
    IntS offsetVal2, gainVal2;
    evRead(PEDVHOF, fxPin, offsetVal2);
    evRead(PEDVHGN, fxPin, gainVal2);
    CHECK_EQUAL(offsetVal1, offsetVal2);
    CHECK_EQUAL(gainVal1, gainVal2);

    DIGITAL.Connect(fxPin, DIGITAL_DCL_TO_DUT);
    DIGITAL.SetVihVil(fxPin, VIHlvl, 1.0);
    DIGITAL.SetDriveMode(fxPin, DIGITAL_DRV_MODE_HIGH);

    VI.Connect(fxPin, VI_TO_DUT, VI_MODE_VM);
    VI.SetMeasureSamples(fxPin, 10);
    VI.MeasureVAverage(fxPin, measV, VIHlvl);
    CHECK_CLOSE(VIHlvl, measV, 100.0e-3); // check that after power cycle, we once again measure 4V (100mV tolerance)

    DIGITAL.Disconnect(fxPin, DIGITAL_ALL_PATHS);
    VI.Disconnect(fxPin);
}
