////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX Corporation  2007
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Vinh Doan
// Module:      FX1TestLib.cpp
// Created:     Jan 29, 2008
//
// Description:
//

#define TPA 1   // required to pick up definition of evReg
#include <RegHandler.hxx>
#undef TPA
#include <rtts_stubs.h>

#ifndef RUNTIMEDATA_HXX
#include <RunTimeData.hxx>
#endif
                                                                                                   
#include <utl_PinML.h>
#include "fx2_digital_levels.h"
#include <dev/UTLDigitalSupport.h>

#include "UnisonDriver.h"
#include <unit_test/LtxUtso.h>
#include "UTL_ModelInterface.h"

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

// Test APIs which are not supported and not issuing an error (noop, bypass)
TEST(NoOp)
{
    cout << "Running NoOp Test..." << endl;
    PinML pins = "AD_bus";

    // Verify that RLV has no effect
    FloatM1D rlv (pins.GetNumPins(), 1e6);
    DIGITAL.SetRlv(pins, rlv);
    CHECK_EQUAL(UTL_VOID_VALUE, DIGITAL.GetRlv(pins));

    // Verify that IOH argument is set IOH Range argument has no effect
    FloatM1D ioh (pins.GetNumPins(), IOH_MIN * 0.01);
    FloatM1D iohRange(pins.GetNumPins(), IOH_MIN * 100);
    DIGITAL.SetIoh(pins, ioh, iohRange);
    CHECK_CLOSE(ioh, DIGITAL.GetIoh(pins), 1e-04);
    CHECK_EQUAL(IOH_MIN, DIGITAL.GetIohRange(pins));

    // Verify that IOH argument is set and IOL Range argument has no effect
    FloatM1D iol (pins.GetNumPins(), IOL_MAX * 0.01);
    FloatM1D iolRange(pins.GetNumPins(), IOL_MAX * 100);
    DIGITAL.SetIol(pins, iol, iolRange);
    CHECK_CLOSE(iol, DIGITAL.GetIol(pins), 1e-04);
    CHECK_EQUAL(IOL_MAX, DIGITAL.GetIolRange(pins));
}

TEST(DefaultsAtEndOfTest)
{
    // run both on simulator amd tester
    PinML pins = "AD_bus";
    CHECK(pins.Valid());

    cout << "Running Defauts at End of Test..." << endl;


    for (int cnt = 0; cnt < 3; ++cnt)
    {
        dvrMgr->ProcessEvent(UTL_DRIVER_EVENT_END_OF_TEST);

        // Levels
        CHECK_CLOSE(VIH_VIL_SEP, DIGITAL.GetVih(pins), 1e-3);
        CHECK_CLOSE(0.0, DIGITAL.GetVil(pins), 1e-3);
        CHECK_CLOSE(0.0, DIGITAL.GetVoh(pins), 1e-3);
        CHECK_CLOSE(0.0, DIGITAL.GetVol(pins), 1e-3);
        CHECK_CLOSE(0.0, DIGITAL.GetIol(pins), 1e-4);
        CHECK_CLOSE(IOL_MAX, DIGITAL.GetIolRange(pins), 1e-4);
        CHECK_CLOSE(0.0, DIGITAL.GetIoh(pins), 1e-4);
        CHECK_CLOSE(IOH_MIN, DIGITAL.GetIohRange(pins), 1e-4);
        CHECK_CLOSE(0.0, DIGITAL.GetVref(pins), 1e-3);
        CHECK_EQUAL(UTL_VOID_VALUE, DIGITAL.GetRlv(pins));
        CHECK_CLOSE(VCH_MAX, DIGITAL.GetVch(pins), 1e-3);
        CHECK_CLOSE(VCL_MIN, DIGITAL.GetVcl(pins), 1e-3);

        // Pin Modes
        CHECK_EQUAL(DIGITAL_DRV_MODE_PATTERN, DIGITAL.GetDriveMode(pins));
        CHECK_EQUAL(DIGITAL_CMP_MODE_MASK, DIGITAL.GetCompareMode(pins));
        CHECK_EQUAL(DIGITAL_LD_MODE_OFF, DIGITAL.GetLoadMode(pins));

        // Pin States
        CHECK_EQUAL(DIGITAL_DRV_STATE_OFF, DIGITAL.GetDriveState(pins));

        // Vref
        DIGITAL.SetLoadMode(pins, DIGITAL_LD_MODE_ACTIVE_LOAD);
        CHECK_CLOSE(0.0, DIGITAL.GetVref(pins), 1e-3);
        DIGITAL.SetLoadMode(pins, DIGITAL_LD_MODE_VTT);
        CHECK_CLOSE(0.0, DIGITAL.GetVref(pins), 1e-3);
        DIGITAL.SetLoadMode(pins, DIGITAL_LD_MODE_HVTT);
        CHECK_CLOSE(0.0, DIGITAL.GetVref(pins), 1e-3);
        DIGITAL.SetLoadMode(pins, DIGITAL_LD_MODE_OFF);
        CHECK_CLOSE(0.0, DIGITAL.GetVref(pins), 1e-3);
    }
}

TEST(FX2_Initialize)
{
    UTL_ProcessEvent(UTL_PRE_LOAD_EVENT);     // Sets up the XS hardware types in the drivers

    PinML pins = "AD_bus";
    cout << "Running Initialize to defaults test..." << endl;

    // Clear the FAPFM register, or the compare mode will read back as mask.
    evReg.Write (CBALL, 0, 0x3);
    evReg.Write (FAPFM, 0, 0xaaaaaaaa);
    evReg.Write (CBALL, 0, 0x2);

    // Toggle all level parameters
    DIGITAL.SetVih(pins, 3.0);
    CHECK_CLOSE(3.0, DIGITAL.GetVih(pins), 1e-3);
    DIGITAL.SetVil(pins, 1.0);
    CHECK_CLOSE(1.0, DIGITAL.GetVil(pins), 1e-3);
    DIGITAL.SetVoh(pins, 2.5);
    CHECK_CLOSE(2.5, DIGITAL.GetVoh(pins), 1e-3);
    DIGITAL.SetVol(pins, 1.5);
    CHECK_CLOSE(1.5, DIGITAL.GetVol(pins), 1e-3);
    DIGITAL.SetIol(pins, 0.001, 1.0);
    CHECK_CLOSE(0.001, DIGITAL.GetIol(pins), 1e-4);
    CHECK_CLOSE(IOL_MAX, DIGITAL.GetIolRange(pins), 1e-4);
    DIGITAL.SetIoh(pins, -0.001, -1.0);
    CHECK_CLOSE(-0.001, DIGITAL.GetIoh(pins), 1e-4);
    CHECK_CLOSE(IOH_MIN, DIGITAL.GetIohRange(pins), 1e-4);
    DIGITAL.SetVref(pins, 2.0);
    CHECK_CLOSE(2.0, DIGITAL.GetVref(pins), 1e-3);
    DIGITAL.SetRlv(pins, 100000);
    CHECK_EQUAL(UTL_VOID_VALUE, DIGITAL.GetRlv(pins));
    DIGITAL.SetVch(pins, 4.0);
    CHECK_CLOSE(4.0, DIGITAL.GetVch(pins), 1e-3);
    DIGITAL.SetVcl(pins, 2.0);
    CHECK_CLOSE(2.0, DIGITAL.GetVcl(pins), 1e-3);
    
    // Toggle Pin Modes
    DIGITAL.SetDriveMode(pins, DIGITAL_DRV_MODE_HIGH);
    CHECK_EQUAL(DIGITAL_DRV_MODE_HIGH, DIGITAL.GetDriveMode(pins));
    DIGITAL.SetCompareMode(pins, DIGITAL_CMP_MODE_MASK);
    CHECK_EQUAL(DIGITAL_CMP_MODE_MASK, DIGITAL.GetCompareMode(pins));
    DIGITAL.SetLoadMode(pins, DIGITAL_LD_MODE_ACTIVE_LOAD);
    CHECK_EQUAL(DIGITAL_LD_MODE_ACTIVE_LOAD, DIGITAL.GetLoadMode(pins));

    // Initialize all to defaults
    DIGITAL.Initialize(pins);

    CHECK_CLOSE(VIH_VIL_SEP, DIGITAL.GetVih(pins), 1e-3);
    CHECK_CLOSE(0.0, DIGITAL.GetVil(pins), 1e-3);
    CHECK_CLOSE(0.0, DIGITAL.GetVoh(pins), 1e-3);
    CHECK_CLOSE(0.0, DIGITAL.GetVol(pins), 1e-3);
    CHECK_CLOSE(0.0, DIGITAL.GetIol(pins), 1e-4);
    CHECK_CLOSE(IOL_MAX, DIGITAL.GetIolRange(pins), 1e-4);
    CHECK_CLOSE(0.0, DIGITAL.GetIoh(pins), 1e-4);
    CHECK_CLOSE(IOH_MIN, DIGITAL.GetIohRange(pins), 1e-4);
    CHECK_CLOSE(0.0, DIGITAL.GetVref(pins), 1e-3);
    CHECK_EQUAL(UTL_VOID_VALUE, DIGITAL.GetRlv(pins));
    CHECK_CLOSE(VCH_MAX, DIGITAL.GetVch(pins), 1e-3);
    CHECK_CLOSE(VCL_MIN, DIGITAL.GetVcl(pins), 1e-3);

    // Pin Modes
    CHECK_EQUAL(DIGITAL_DRV_MODE_PATTERN, DIGITAL.GetDriveMode(pins));
    CHECK_EQUAL(DIGITAL_CMP_MODE_PATTERN, DIGITAL.GetCompareMode(pins));
    CHECK_EQUAL(DIGITAL_LD_MODE_OFF, DIGITAL.GetLoadMode(pins));

    // Vrefs
    DIGITAL.SetLoadMode(pins, DIGITAL_LD_MODE_ACTIVE_LOAD);
    CHECK_CLOSE(0.0, DIGITAL.GetVref(pins), 1e-3);
    DIGITAL.SetLoadMode(pins, DIGITAL_LD_MODE_VTT);
    CHECK_CLOSE(0.0, DIGITAL.GetVref(pins), 1e-3);
    DIGITAL.SetLoadMode(pins, DIGITAL_LD_MODE_HVTT);
    CHECK_CLOSE(0.0, DIGITAL.GetVref(pins), 1e-3);
    DIGITAL.SetLoadMode(pins, DIGITAL_LD_MODE_OFF);
    CHECK_CLOSE(0.0, DIGITAL.GetVref(pins), 1e-3);

    // Pin States - pin-state only change the HW when the pin-mode is set to DIGITAL_DRV_MODE_PATTERN; hence the
    //              additional test unique to pin-state.
    DIGITAL.SetDriveMode(pins, DIGITAL_DRV_MODE_PATTERN);    
    DIGITAL.SetDriveState(pins, DIGITAL_DRV_STATE_HIGH);
    CHECK_EQUAL(DIGITAL_DRV_STATE_HIGH, DIGITAL.GetDriveState(pins));
    DIGITAL.Initialize(pins);
    CHECK_EQUAL(DIGITAL_DRV_STATE_OFF, DIGITAL.GetDriveState(pins));
}


TEST(Constraints)
{
    if(!isSim())
        return;

    cout << "Running Constraints Test..." << endl;
    PinML pins = "AD_bus";
    FloatS1D fmin, fmax;

    DIGITAL.GetConstraints(pins, DIGITAL_CONSTR_VIL, fmax, fmin);
    CHECK_EQUAL(VIL_MIN, fmin);
    CHECK_EQUAL(VIL_MAX, fmax);

    DIGITAL.GetConstraints(pins, DIGITAL_CONSTR_VIH, fmax, fmin);
    CHECK_EQUAL(VIH_MIN, fmin);
    CHECK_EQUAL(VIH_MAX, fmax);

    DIGITAL.GetConstraints(pins, DIGITAL_CONSTR_VOL, fmax, fmin);
    CHECK_EQUAL(VOL_MIN, fmin);
    CHECK_EQUAL(VOL_MAX, fmax);

    DIGITAL.GetConstraints(pins, DIGITAL_CONSTR_VOH, fmax, fmin);
    CHECK_EQUAL(VOL_MIN, fmin);
    CHECK_EQUAL(VOL_MAX, fmax);

    DIGITAL.GetConstraints(pins, DIGITAL_CONSTR_IOH, fmax, fmin);
    CHECK_EQUAL(IOH_MIN, fmin);
    CHECK_EQUAL(IOH_MAX, fmax);

    DIGITAL.GetConstraints(pins, DIGITAL_CONSTR_IOHR, fmax, fmin);
    CHECK_EQUAL(IOH_MIN, fmin);
    CHECK_EQUAL(IOH_MIN, fmax);

    DIGITAL.GetConstraints(pins, DIGITAL_CONSTR_IOL, fmax, fmin);
    CHECK_EQUAL(IOL_MIN, fmin);
    CHECK_EQUAL(IOL_MAX, fmax);

    DIGITAL.GetConstraints(pins, DIGITAL_CONSTR_IOLR, fmax, fmin);
    CHECK_EQUAL(IOL_MAX, fmin);
    CHECK_EQUAL(IOL_MAX, fmax);

    DIGITAL.GetConstraints(pins, DIGITAL_CONSTR_VREF, fmax, fmin);
    CHECK_EQUAL(VREF_MIN, fmin);
    CHECK_EQUAL(VREF_MAX, fmax);

    DIGITAL.GetConstraints(pins, DIGITAL_CONSTR_RLV, fmax, fmin);
    CHECK_EQUAL(-static_cast<double>(UTL_VOID_VALUE), fmin);
    CHECK_EQUAL(UTL_VOID_VALUE, fmax);

    DIGITAL.GetConstraints(pins, DIGITAL_CONSTR_VCL, fmax, fmin);
    CHECK_EQUAL(VCL_MIN, fmin);
    CHECK_EQUAL(VCL_MAX, fmax);

    DIGITAL.GetConstraints(pins, DIGITAL_CONSTR_VCH, fmax, fmin);
    CHECK_EQUAL(VCH_MIN, fmin);
    CHECK_EQUAL(VCH_MAX, fmax);
}

#define DEBUG_LEVELS false
#define CHECK_LEVEL(level, voltage, voltage1)\
    DIGITAL.Set##level(pins, voltage1);\
if(DEBUG_LEVELS){\
    cout << "DIGITL.Set"#level"      " << voltage1 << endl;\
    cout << "DIGITL.Get"#level"      " << DIGITAL.Get##level(pins) << endl;}\
CHECK_EQUAL( voltage, DIGITAL.Get##level(pins) ); 

#define CHECK_LEVEL_CLOSE(level, voltage, voltage1, precision)\
    DIGITAL.Set##level(pins, voltage1);\
if(DEBUG_LEVELS){\
    cout << "DIGITL.Set"#level"      " << voltage1 << endl;\
    cout << "DIGITL.Get"#level"      " << DIGITAL.Get##level(pins) << endl;}\
CHECK_CLOSE( voltage, DIGITAL.Get##level(pins), precision); 


#define CHECK_LEVELS(vh, vl, high, low, high1, low1)\
    DIGITAL.Set##vh##vl(pins, high1, low1);\
if(DEBUG_LEVELS){\
    cout << "DIGITL.Set"#vh#vl" High " << high1 << endl;\
    cout << "DIGITL.Get"#vh"         " << DIGITAL.Get##vh(pins) << endl;\
    cout << "DIGITL.Set"#vh#vl" Low  " << low1 << endl;\
    cout << "DIGITL.Get"#vl"         " << DIGITAL.Get##vl(pins) << endl;}\
CHECK_EQUAL( high, DIGITAL.Get##vh(pins));\
CHECK_EQUAL( low, DIGITAL.Get##vl(pins));

#define CHECK_LEVELS_LOAD(vh, vl, high, low, vf, high1, low1, vf1)\
    DIGITAL.Set##vh##vl(pins, high1, low1, vf1);\
    if(DEBUG_LEVELS){\
        cout << "DIGITL.Set"#vh#vl" High " << high1 << endl;\
        cout << "DIGITL.Get"#vh"         " << DIGITAL.Get##vh(pins) << endl;\
        cout << "DIGITL.Set"#vh#vl" Low  " << low1 << endl;\
        cout << "DIGITL.Get"#vl"         " << DIGITAL.Get##vl(pins) << endl;\
        cout << "DIGITL.Set"#vh#vl" Vref " << vf1 << endl;\
        cout << "DIGITL.GetVref          " << DIGITAL.GetVref(pins) << endl;}\
    CHECK_CLOSE( high, DIGITAL.Get##vh(pins), 1e-04);\
    CHECK_CLOSE( low, DIGITAL.Get##vl(pins), 1e-04);\
    CHECK_CLOSE( vf, DIGITAL.GetVref(pins), 1e-03);


TEST(FX2_levels)
{
    PinML pins = "AD_bus";
    CHECK(pins.Valid());

    cout << "Running Levels Test..." << endl;

    const FloatM1D vih(pins.GetNumPins(), VIH_MAX - 10 mV);
    const FloatM1D vil(pins.GetNumPins(), VIL_MIN + 10 mV);

    FloatM1D vih_invalid(pins.GetNumPins());
    FloatM1D vil_invalid(pins.GetNumPins());

    CHECK_LEVELS(Vih,Vil, vih, vil, vih, vil);
    // Check values are unchanged when min separation constraint is violated
    // by setting both vih and vil values simultaneously
    vih_invalid = (VIH_MAX + VIH_MIN) / 2;
    vil_invalid = vih_invalid - (VIH_VIL_SEP - 10 mV);

    CHECK_LEVELS(Vih,Vil, vih, vil, vih_invalid, vil_invalid);

    // Check values are unchanged when min separation constraint is violated
    // by setting the vih value too close to vil value
    vih_invalid = vil + (VIH_VIL_SEP - 10 mV);
    CHECK_LEVEL(Vih, vih, vih_invalid);

    // Check values are unchanged when min separation constraint is violated
    // by setting the vil value too close to vih valued
    vil_invalid = vih - (VIH_VIL_SEP - 10 mV);
    CHECK_LEVEL(Vil, vil, vil_invalid);

    vih_invalid = VIH_MAX + 10 mV;
    vil_invalid = VIL_MIN - 10 mV;

    // Check values are unchanged when both min and max constraints are simultaneously violated
    CHECK_LEVELS(Vih,Vil, vih, vil, vih_invalid, vil_invalid);

    // Check value is unchanged when max constraint is violated
    CHECK_LEVEL(Vih, vih, vih_invalid);

    // Check value is unchanged when min constraint is violated
    CHECK_LEVEL(Vil, vil, vil_invalid);

    const FloatM1D voh(pins.GetNumPins(), VOH_MAX - 10 mV);
    const FloatM1D vol(pins.GetNumPins(), VOL_MIN + 10 mV);

    FloatM1D voh_invalid(pins.GetNumPins());
    FloatM1D vol_invalid(pins.GetNumPins());

    CHECK_LEVELS(Voh,Vol, voh, vol, voh, vol);

    voh_invalid = VOH_MAX + 10 mV;
    vol_invalid = VOL_MIN - 10 mV;

    // Check values are unchanged when both min and max constraints are simultaneously voolated
    CHECK_LEVELS(Voh,Vol, voh, vol, voh_invalid, vol_invalid);

    // Check value is unchanged when max constraint is voolated
    CHECK_LEVEL(Voh, voh, voh_invalid);

    // Check value is unchanged when min constraint is voolated
    CHECK_LEVEL(Vol, vol, vol_invalid);

    const FloatM1D vch(pins.GetNumPins(), VCH_MAX - 10 mV);
    const FloatM1D vcl(pins.GetNumPins(), VCL_MIN + 10 mV);

    FloatM1D vch_invalid(pins.GetNumPins());
    FloatM1D vcl_invalid(pins.GetNumPins());

    CHECK_LEVELS(Vch,Vcl, vch, vcl, vch, vcl);

    // Check values are unchanged when min separation constraint is violated
    // by setting both vih and vcl values simultaneously
    vch_invalid = (VCH_MAX + VCH_MIN) / 2;
    vcl_invalid = vch_invalid - (VCH_VCL_SEP - 10 mV);

    CHECK_LEVELS(Vch,Vcl, vch, vcl, vch_invalid, vcl_invalid);

    // Check values are unchanged when min separation constraint is violated
    // by setting the vch value too close to vcl value
    vch_invalid = vcl + (VCH_VCL_SEP - 10 mV);
    CHECK_LEVEL(Vch, vch, vch_invalid);

    // Check values are unchanged when min separation constraint is violated
    // by setting the vcl value too close to vch valued
    vcl_invalid = vch - (VCH_VCL_SEP - 10 mV);
    CHECK_LEVEL(Vcl, vcl, vcl_invalid);

    vch_invalid = VCH_MAX + 10 mV;
    vcl_invalid = VCL_MIN - 10 mV;

    // Check values are unchanged when both min and max constraints are simultaneously violated
    CHECK_LEVELS(Vch,Vcl, vch, vcl, vch_invalid, vcl_invalid);

    // Check value is unchanged when max constraint is violated
    CHECK_LEVEL(Vch, vch, vch_invalid);

    // Check value is unchanged when min constraint is violated
    CHECK_LEVEL(Vcl, vcl, vcl_invalid);

    const FloatM1D ioh(pins.GetNumPins(), IOH_MAX - 100 uA);
    const FloatM1D iol(pins.GetNumPins(), IOL_MIN + 100 uA);
    const FloatM1D vref(pins.GetNumPins(), VREF_MIN + 10 mV);

    DigitalLoadModeM1D loadMode(pins.GetNumPins(), DIGITAL_LD_MODE_VTT);
	DIGITAL.SetLoadMode(pins, loadMode);

    CHECK_LEVELS_LOAD(Ioh, Iol, ioh, iol, vref, ioh, iol, vref);

    CHECK_LEVEL_CLOSE(Ioh, ioh, ioh, 1e-04); 

    CHECK_LEVEL_CLOSE(Iol, iol, iol, 1e-04); 

    CHECK_LEVEL_CLOSE(Vref, vref, vref, 1e-03); 

    DIGITAL.SetIoh(pins, ioh);
    CHECK_EQUAL(IOH_MIN, DIGITAL.GetIohRange(pins));

    DIGITAL.SetIol(pins, iol);
    CHECK_EQUAL(IOL_MAX, DIGITAL.GetIolRange(pins));

    FloatM1D ioh_invalid(pins.GetNumPins(), IOH_MAX + 100 uA);
    FloatM1D iol_invalid(pins.GetNumPins(), IOL_MIN - 100 uA);
    FloatM1D vref_invalid(pins.GetNumPins(), VREF_MIN - 10 mV);

    //all values remain unchanged in case one or more arguments are invalid

    CHECK_LEVELS_LOAD(Ioh, Iol, ioh, iol, vref, ioh_invalid, iol_invalid, vref_invalid);

    CHECK_LEVELS_LOAD(Ioh, Iol, ioh, iol, vref, ioh, iol_invalid, vref_invalid);
    CHECK_LEVELS_LOAD(Ioh, Iol, ioh, iol, vref, ioh_invalid, iol, vref_invalid);
    CHECK_LEVELS_LOAD(Ioh, Iol, ioh, iol, vref, ioh_invalid, iol_invalid, vref);

    CHECK_LEVELS_LOAD(Ioh, Iol, ioh, iol, vref, ioh_invalid, iol, vref);
    CHECK_LEVELS_LOAD(Ioh, Iol, ioh, iol, vref, ioh, iol_invalid, vref_invalid);
    CHECK_LEVELS_LOAD(Ioh, Iol, ioh, iol, vref, ioh, iol, vref_invalid);

    CHECK_LEVEL_CLOSE(Ioh, ioh, ioh_invalid, 1e-04); 
    CHECK_LEVEL_CLOSE(Iol, iol, iol_invalid, 1e-04); 
    CHECK_LEVEL_CLOSE(Vref, vref, vref_invalid, 1e-03); 
	
	//Check HVTT
	DIGITAL.SetLoadMode(pins, DIGITAL_LD_MODE_HVTT);

    const FloatM1D hvtt(pins.GetNumPins(), HVTT_MAX - 10 mV);
    CHECK_LEVEL_CLOSE(Vref, hvtt, hvtt, 1e-03);

	//Check HVTT value unchanged in case of ivalid argument
    FloatM1D hvtt_invalid(pins.GetNumPins(), HVTT_MAX + 10 mV);
    CHECK_LEVEL_CLOSE(Vref, hvtt, hvtt_invalid, 1e-03);

}

namespace{
    void ChekPerSiteCombination ()
    {
        IMPORT_UT_CONTEXT();
        PinML pins = "AD_bus";
        CHECK(pins.Valid());

        BaseSymbol *lvNorm = TR_FindSymbol("levels_normal");
        dvrMgr->ProcessEvent(UTL_DRIVER_EVENT_PROGRAM_START);
#if DEBUG_LEVELS
        cout << "ActiveSites: ";
#endif
        for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        {
#if DEBUG_LEVELS
            cout << "SITE_" << (*si1) << " ";
#endif
            lvNorm -> Execute();
            CHECK_EQUAL(1 V, DIGITAL.GetVil(pins));
            CHECK_EQUAL(4 V, DIGITAL.GetVih(pins));
            CHECK_EQUAL(2 V, DIGITAL.GetVol(pins));
            CHECK_EQUAL(3 V, DIGITAL.GetVoh(pins));
            CHECK_CLOSE(5 mA, DIGITAL.GetIol(pins), 1e-04);
            CHECK_CLOSE(-5 mA, DIGITAL.GetIoh(pins), 1e-04);
            CHECK_CLOSE(1.5 V, DIGITAL.GetVref(pins), 1e-03);
            CHECK_EQUAL(-1 V, DIGITAL.GetVcl(pins));
            CHECK_EQUAL(6 V, DIGITAL.GetVch(pins));
        }
#if DEBUG_LEVELS
        cout << endl;
#endif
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
    PinML pins = "AD_bus";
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

    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
    {
	// 'level_min_sep' object contains combinations of min separation constraint violations
	// for Vih/Vil and clampHi/clampLo 
    BaseSymbol *lvMinSep = TR_FindSymbol("levels_min_sep" );
	lvMinSep -> Execute();
	vil = DIGITAL.GetVil(pins);
	CHECK_EQUAL(1 V, vil);
	vih = DIGITAL.GetVih(pins);
	CHECK_EQUAL(4 V, vih);
	vcl = DIGITAL.GetVcl(pins);
	CHECK_EQUAL(2 V, vcl);
	vch = DIGITAL.GetVch(pins);
	CHECK_EQUAL(3 V, vch);

	// Combination Test - Levels Object in combination with DIGITAL API.

        // Check values are unchanged when min separation constraint is violated
        // by setting the vih value from DIGITAL API too close to vil value from
        // the LEVELS object
        vih_invalid = vil + (VIH_VIL_SEP - 10 mV);
        CHECK_LEVEL(Vih, vih, vih_invalid);

        // Check values are unchanged when min separation constraint is violated
        // by setting the vil value from DIGITAL API too close to vih valued from
        // the LEVELS object
        vil_invalid = vih - (VIH_VIL_SEP - 10 mV);
        CHECK_LEVEL(Vil, vil, vil_invalid);

        // Check values are unchanged when min separation constraint is violated
        // by setting both vih and vil values simultaneously from DIGITAL API
        // with VIH and VIH initially setup with LEVELS object.
        vih_invalid = (VIH_MAX + VIH_MIN) / 2;
        vil_invalid = vih_invalid - (VIH_VIL_SEP - 10 mV);
        CHECK_LEVELS(Vih, Vil, vih, vil, vih_invalid, vil_invalid);

        // Check values are unchanged when min separation constraint is violated
        // by setting the vch value from DIGITAL API too close to vcl value from
        // the LEVELS object
        vch_invalid = vcl + (VCH_VCL_SEP - 10 mV);
        CHECK_LEVEL(Vch, vch, vch_invalid);

        // Check values are unchanged when min separation constraint is violated
        // by setting the vcl value from DIGITAL API too close to vch valued from
        // the LEVELS object
        vcl_invalid = vch - (VCH_VCL_SEP - 10 mV);
        CHECK_LEVEL(Vcl, vcl, vcl_invalid);

        // Check values are unchanged when min separation constraint is violated
        // by setting both vch and vcl values simultaneously from DIGITAL API
        // with VCH and VCH initially setup with LEVELS object.
        vch_invalid = (VCH_MAX + VCH_MIN) / 2;
        vcl_invalid = vch_invalid - (VCH_VCL_SEP - 10 mV);
        CHECK_LEVELS(Vch, Vcl, vch, vcl, vch_invalid, vcl_invalid);

        vih = 5 V;
        vil = 2 V;
        DIGITAL.SetVihVil(pins, vih, vil);
        vch = 4 V;
        vcl = 1 V;
        DIGITAL.SetVchVcl(pins, vch, vcl);

        BaseSymbol *lvMinSepNoop = TR_FindSymbol("levels_min_sep_noop" );
        lvMinSepNoop -> Execute();
        CHECK_EQUAL(vil, DIGITAL.GetVil(pins));
        CHECK_EQUAL(vih, DIGITAL.GetVih(pins));
        CHECK_EQUAL(vcl, DIGITAL.GetVcl(pins));
        CHECK_EQUAL(vch, DIGITAL.GetVch(pins));
}
}

#define DEBUG_PINMODES false
#define CheckMode(mode, value)\
	DIGITAL.Set##mode##Mode(pins, value);\
if(DEBUG_PINMODES){\
    cout << "DIGITL.Set"#mode"Mode " << value << endl;\
    cout << "DIGITL.Get"#mode"Mode " << DIGITAL.Get##mode##Mode(pins) << endl;}\
CHECK( value == DIGITAL.Get##mode##Mode(pins) ); 

TEST(FX2_PinModes)
{
    PinML pins("AD_bus");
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
    for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter) 
        for (int i = 0; i < size; ++i)
            loadMode[*siter][i] = DIGITAL_LOAD_MODE((i + size * *siter) % 4);
    CheckMode(Load, loadMode);
}

inline bool Even(int channel){return !(channel % 2);}
inline int RandomDiff(unsigned int& s){return rand_r(&s) % 4;}
inline int RandomDiffOn(unsigned int& s){return 1 + rand_r(&s) % 3;}
inline int RandomInputOff(unsigned int& s){return rand_r(&s) % 2;}
TEST(FX2_DiferentionMode)
{
	cout << "Running Differential Mode Test..." << endl;
	const char * pin_groups[] = {"AD15+AD14+AD13+AD12","AD15+AD12+AD11+AD8", "AD15+AD14", "AD15+AD13", "AD14+AD12"};// "AD_even", "AD_odd";

    for (int i = 0; i < sizeof(pin_groups)/sizeof(char*); i++) {
        for (int j = 0; j < 4; j++) {
			PinML Pins(pin_groups[i]);
			CHECK(Pins.Valid());

			int size = Pins.GetNumPins();
			utl_IPinMLIter piter;

            DIGITAL_SetDifferentialMode(Pins, DIGITAL_DIFF_NONE);
			typedef std::map<int, int> CHANNEL_MAP;
			CHANNEL_MAP chMap;

			const utl_IPinML IPins = UTL_GetInternalPinML(Pins);
            for (piter = IPins.Begin() ; !piter.End() ; piter++) {
				int channel = (*piter).GetInstance();
				chMap.insert(CHANNEL_MAP::value_type(channel, DIGITAL_DIFF_NONE));
			}
			CHANNEL_MAP::iterator it;// = chMap.begin();
			unsigned int s = (i+1)+j*9;
            for (it = chMap.begin(); it != chMap.end(); it++) {
				int& diff_mode = (*it).second;
				int channel = (*it).first;
				switch(j){
					case 0: diff_mode = RandomDiff(s); break;
					case 1: diff_mode = RandomDiffOn(s); break;
					case 2: diff_mode = RandomInputOff(s); break;
					case 3: 
						diff_mode = RandomInputOff(s); 
						if(Even(channel)) 
							if( chMap.end() != chMap.find(channel + 1))
								(*++it).second = diff_mode;
						break;
				}
			}

			DigitalDiffModeM1D ModesUserDefined(size);
			DigitalDiffModeM1D ModesExpected(size);//, DIGITAL_DIFF_NONE);

			utl_IRWEnumM1DIter UserDefinedIter(ModesUserDefined, piter);
			utl_IRWEnumM1DIter ExpectedIter(ModesExpected, piter);

			bool err = false;
            for (piter = IPins.Begin() ; !piter.End() ; piter++) {
				int channel = (*piter).GetInstance();

				//choose a user mode value arbitrarily, not depending whether it's on even or odd channel
				*UserDefinedIter = DIGITAL_DIFF_MODE(chMap[channel]);
				//set the values that must be chencked against. A value that was written
				//to an even channel to be checked against both odd and even channels
				//skip error values
				*ExpectedIter = chMap.find(channel - channel % 2) != chMap.end() ? chMap[channel - channel%2] : chMap[channel];
				if(Even(channel) && chMap.find(channel+1) != chMap.end()
						|| !Even(channel) && chMap.find(channel-1) != chMap.end()){
					int mode1 = chMap[channel];
					int mode2 = chMap[channel + (channel%2 ? -1 : 1)];
					if( mode1 != DIGITAL_DIFF_NONE && mode2 == DIGITAL_DIFF_NONE || mode2 != DIGITAL_DIFF_NONE && mode1 == DIGITAL_DIFF_NONE)
						err = true;
				}
#ifdef DEBUG_DIFF
				cout << "\t" << "Channel " << channel << "\tUser Defined " << *UserDefinedIter << "\tExpected " << *ExpectedIter << endl;
#endif
			}
			// Expect all values unchaged in case of expected error
            if (err) {
                ModesExpected =  DIGITAL_GetDifferentialMode(Pins);
				ExpectedIter.Install(ModesExpected);
			}

            DIGITAL_SetDifferentialMode(Pins, ModesUserDefined);
            DigitalDiffModeM1D ModesActual = DIGITAL_GetDifferentialMode(Pins);
			utl_IRWEnumM1DIter ActualIter(ModesActual, piter);

			CHECK_EQUAL(IntM1D(ModesExpected), IntM1D(ModesActual));
#ifdef DEBUG_DIFF
            for (piter = IPins.Begin() ; !piter.End() ; piter++) {
				int channel = (*piter).GetInstance();
				//skipp error values
				if(Even(channel) && chMap.find(channel+1) != chMap.end()
						|| !Even(channel) && chMap.find(channel-1) != chMap.end()){
					int mode1 = chMap[channel];
					int mode2 = chMap[channel + (channel%2 ? -1 : 1)];
					err = ( mode1 != DIGITAL_DIFF_NONE && mode2 == DIGITAL_DIFF_NONE || mode2 != DIGITAL_DIFF_NONE && mode1 == DIGITAL_DIFF_NONE);
				}

				cout << dec << "Channel " << channel << "\tUser Defined " << *UserDefinedIter << "\tExpected " << *ExpectedIter 
					<< "\tActual " << *ActualIter << (err ? "\tERROR" : "") << endl;

				CHECK_EQUAL(*ExpectedIter, *ActualIter);
			}
			if(DEBUG.BreakpointActive("BP1"))
				DEBUG.Breakpoint("BP1", "myBP 1\n");
#endif
			chMap.erase(chMap.begin(), chMap.end());
		}
	}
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

    EVO_PatSetup* setup = NULL;

    {
        BaseSymbol *symb = TR_FindSymbol("MPSA");
        if (symb != NULL && (symb -> GetType() == EV_PAT_SETUP))
        {
             setup = (EVO_PatSetup *)symb;
        }
    }

    if(setup)
    {
        PinML pins("AD_bus");
        CHECK(pins.Valid());

        cout << "Running PatternSetup Pin Modes Test..." << endl;
        int size = pins.GetNumPins();

        //The number of pinmode subrows in una file matches the number of pins in the pin group
        //i.e each pin in AD_bus has a pin mode subrow defined. 
        for(int i = 0; i < size; i++)
        {
            //Get the pin's pin mode subrow
               const EVM_PinModesRow* row = setup->GetPinModesRow(0, i);

            CHECK_EQUAL(row->GetDrive(), drvModeMap[DIGITAL.GetDriveMode(pins[i])[SITE_1]]);
	    if ( row->GetDrive() != drvModeMap[DIGITAL.GetDriveMode(pins[i])[SITE_1]] ) {
	       cout << "Row =" << i <<", Drive mode" << endl;
	    }
            CHECK_EQUAL(row->GetCompare(), cmpModeMap[DIGITAL.GetCompareMode(pins[i])[SITE_1]]);
	    if (row->GetCompare() != cmpModeMap[DIGITAL.GetCompareMode(pins[i])[SITE_1]]  ) {
	       cout << "Row =" << i <<", Compare mode" << endl;
	    }
            CHECK_EQUAL(row->GetTermination(), loadModeMap[DIGITAL.GetLoadMode(pins[i])[SITE_1]]);
	    if ( row->GetTermination() != loadModeMap[DIGITAL.GetLoadMode(pins[i])[SITE_1]] ) {
	       cout << "Row =" << i <<", Termination mode" << endl;
	    }
            CHECK_EQUAL(row->GetDiff(), diffModeMap[DIGITAL_GetDifferentialMode(pins[i])[SITE_1]]);
            if ( row->GetDiff() != diffModeMap[DIGITAL_GetDifferentialMode(pins[i])[SITE_1]] ) {
	        cout << "Row =" << i <<", Differential mode" << endl;
	    }
        }
    }
}

void SetSimRegCmpStateVal(PinML pins, DIGITAL_CMP_STATE state)
{
    if(!isSim())
        return;

    unsigned regValue = 0x0;
    switch (state)
    {
        case DIGITAL_CMP_STATE_LOW:
            regValue = 0x4000;
            break;
        case DIGITAL_CMP_STATE_HIGH:
            regValue = 0x8000;
            break;
        case DIGITAL_CMP_STATE_FLOAT:
            regValue = 0x0000;
            break;
        case DIGITAL_CMP_STATE_REVERSE:
            regValue = 0xC000;
            break;
    }

    EV_Pgid Pgid(UTL_GetPgidFromPinML(pins));

    int npins = pins.GetNumPins();
    for(int ii = 0; ii<npins; ii++)
        tr_write_int_sim(FAFMTMD, Pgid.GetPin(ii), regValue);
}

TEST(FX2_DRIVESTATES)
{
    PinML pins("AD_bus");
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
    for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter)
    {
        for (int i = 0; i < pins.GetNumPins(); ++i){
            state[*siter][i] = DIGITAL_DRV_STATE(totalCount % 3);
            mode[*siter][i] = DIGITAL_DRV_MODE(totalCount++ % 5);
        }
    }

    DIGITAL.SetDriveMode(pins, mode);
    DIGITAL.SetDriveState(pins, state);

    DigitalDrvModeM1D getMode = DIGITAL.GetDriveMode(pins);
    DigitalDrvStateM1D getState = DIGITAL.GetDriveState(pins);

    for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter)
    {
        for (int i = 0; i < pins.GetNumPins(); ++i)
        {
            CHECK_EQUAL(getMode, mode);
            DIGITAL_DRV_MODE m = mode[*siter][i];
            DIGITAL_DRV_MODE gm = getMode[*siter][i];
            DIGITAL_DRV_STATE s = state[*siter][i];
            DIGITAL_DRV_STATE gs = getState[*siter][i];

            switch (m)
            {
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

TEST(FX2_CMPSTATES)
{
    PinML pins = "AD_bus";
    cout << "Running Pin Compare States Test..." << endl;
    CHECK(pins.Valid());

    TMResultM Result;
    DigitalCmpStateM simValue;
    DigitalCmpStateM1D CompareState;
    DigitalDrvStateM1D DriveState;

    DIGITAL.Disconnect(pins, DIGITAL_DCL_TO_DUT);
    DIGITAL.SetDriveMode(pins, DIGITAL_DRV_MODE_PATTERN);
    DIGITAL.SetLoadMode(pins, DIGITAL_LD_MODE_ACTIVE_LOAD);
    DIGITAL_SetDifferentialMode(pins, DIGITAL_DIFF_NONE);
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
    simValue = DIGITAL_CMP_STATE_FLOAT;
    SetSimRegCmpStateVal(pins, DIGITAL_CMP_STATE_FLOAT);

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
    SetSimRegCmpStateVal(pins, DIGITAL_CMP_STATE_LOW);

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
    SetSimRegCmpStateVal(pins, DIGITAL_CMP_STATE_HIGH);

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
    SetSimRegCmpStateVal(pins, DIGITAL_CMP_STATE_REVERSE);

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
    SetSimRegCmpStateVal(pins, DIGITAL_CMP_STATE_REVERSE);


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
    SetSimRegCmpStateVal(pins, DIGITAL_CMP_STATE_FLOAT);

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
    SetSimRegCmpStateVal(pins, DIGITAL_CMP_STATE_HIGH);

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
    SetSimRegCmpStateVal(pins, DIGITAL_CMP_STATE_LOW);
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
    SetSimRegCmpStateVal(pins, DIGITAL_CMP_STATE_LOW);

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
    SetSimRegCmpStateVal(pins, DIGITAL_CMP_STATE_HIGH);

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

TEST(FX2_CMPSTATES_SEQUENTIAL)
{
    PinML pins = "AD_bus";
    cout << "Running Pin Compare States Sequential Test..." << endl;
    CHECK(pins.Valid());

    TMResultM Result;
    DigitalCmpStateM simValue;
    DigitalCmpStateM1D CompareState(pins.GetNumPins());
    DigitalDrvStateM1D DriveState(pins.GetNumPins());
	FloatM1D delay(pins.GetNumPins(), isSim() ? 0 : 0.1);

    DIGITAL.Disconnect(pins, DIGITAL_DCL_TO_DUT);
    DIGITAL.SetVihVil(pins, 3 V, 0 V);
    DIGITAL.SetVohVol(pins, 2 V, 1 V);
    DIGITAL.SetIohIol(pins, -5 mA, 5 mA, 1.5 V);
    DIGITAL.SetDriveMode(pins, DIGITAL_DRV_MODE_PATTERN);
    DIGITAL.SetLoadMode(pins, DIGITAL_LD_MODE_ACTIVE_LOAD);
    DIGITAL_SetDifferentialMode(pins, DIGITAL_DIFF_NONE);

	typedef std::map<DIGITAL_CMP_STATE, DIGITAL_DRV_STATE> STATE_MAP; 
	STATE_MAP m;
	//TestCompareStateSuquential() below should pass on the following 
	// compare/drive  and fail on all othres combinations
	m.insert(STATE_MAP::value_type(DIGITAL_CMP_STATE_LOW, DIGITAL_DRV_STATE_LOW));
	m.insert(STATE_MAP::value_type(DIGITAL_CMP_STATE_HIGH, DIGITAL_DRV_STATE_HIGH));
	m.insert(STATE_MAP::value_type(DIGITAL_CMP_STATE_FLOAT, DIGITAL_DRV_STATE_OFF));
	m.insert(STATE_MAP::value_type(DIGITAL_CMP_STATE_REVERSE, DIGITAL_DRV_STATE_OFF));
	
	for( int i = DIGITAL_CMP_STATE_LOW; i <= DIGITAL_CMP_STATE_REVERSE; i++){
		simValue = DIGITAL_CMP_STATE(i);
		SetSimRegCmpStateVal(pins, DIGITAL_CMP_STATE(i));

    	if(DIGITAL_CMP_STATE(i) == DIGITAL_CMP_STATE_REVERSE) 
			DIGITAL.SetVohVol(pins, 1 V, 2 V);

		//Set Drive State to the corresponding compare states, the one on which the test whould pass
		DriveState = m[ DIGITAL_CMP_STATE(i)];
		//Test for pass/fail on all drive/copare state pairs
		for( int s = DIGITAL_CMP_STATE_LOW; s <= DIGITAL_CMP_STATE_REVERSE; s++){
			CompareState = DIGITAL_CMP_STATE(s);
			Result = DIGITAL.TestCompareStateSequential(pins, DriveState, CompareState, delay, TMResultM(DIGITAL_CMP_STATE(i) == DIGITAL_CMP_STATE(s) ? TM_PASS : TM_FAIL));
			//Check for TM_PASS on the corresponding drive state, TM_FAIL otherwise
			CHECK_EQUAL(TMResultM(DIGITAL_CMP_STATE(i) == DIGITAL_CMP_STATE(s) ? TM_PASS : TM_FAIL), Result);
		}
	}
}


// ******************************************************************************************************
TEST(FX2TestConnect)
{
	PinML AD_bus = "AD_bus";
	PinML AD0 = "AD0";

	CHECK(AD_bus.Valid());

    DIGITAL.Connect(AD_bus, DIGITAL_DCL_TO_DUT);
    CHECK_EQUAL( CONNECT_ON, DIGITAL.GetConnectState(AD_bus, DIGITAL_DCL_TO_DUT) );

    DIGITAL.Disconnect(AD_bus, DIGITAL_DCL_TO_DUT);
    CHECK_EQUAL( CONNECT_OFF, DIGITAL.GetConnectState(AD_bus, DIGITAL_DCL_TO_DUT) );

    DIGITAL.Connect(AD_bus, DIGITAL_DCL_TO_DUT);
    CHECK_EQUAL( CONNECT_ON, DIGITAL.GetConnectState(AD_bus, DIGITAL_DCL_TO_DUT) );

    DIGITAL.Disconnect(AD_bus, DIGITAL_ALL_PATHS);
    CHECK_EQUAL( CONNECT_OFF, DIGITAL.GetConnectState(AD_bus, DIGITAL_DCL_TO_DUT) );
}
