////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX Corporation  2008
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:  Mark Deome
// Module:  LevelsSupportTest.cpp
//
// History: Date             Comments
//          ----------  ---  ------------------------------------------------
//
////////////////////////////////////////////////////////////////////////////////

#include <RunTimeData.hxx>

#include "unit_test_plus_plus/UnitTest++.h"
#include "unit_test/UTL_UnitTestSutMacros.h"
#include <dev/UTL_ModelSupport.h>
#include <UTL_ModelInterface.h>
#include <Unison.h>

#include <tester_struct.h>
// lc-comp/cosmos/cosmlib
#include <vector>
#include <string>
// lc-comp/core/testerbus
// source/include

using namespace std;


extern void load_pin_group_lite(int32 pin_group, tr_int_array pins, int32 pg_size);
static bool utlVerifyPingroup(const PinML &pins)
{
    int id = UTL_GetPgidFromPinML(pins);
    EV_Pgid pgid = id;
    EV_PinGroupData* data = pgid.GetData();
    if ((data != NULL) && pgid.IsGroup()) {
	if (data->GetStatus() == FALSE) {
	    load_pin_group_lite(id, data->GetPinArray(), data->NumOfPins());
	    data->SetStatus(TRUE);
	}
	return true;
    }
    return false;
}

// TESTINT IMPLEMENTATION ******************************************************

// ***************************************************************************** 

// ***************************************************************************** 


void DoDebugDump(const char *name)
{
    BaseSymbol *sym = TR_FindSymbol(name);
    if (sym != NULL)
	sym -> DebugDump(stdout, 1, NULL);
}

TEST(PinType)
{
    int dp96_32type = UTL_RESOURCE_MANAGER::instance() -> GetHardwareType("DD1096_32");
    FloatS v1, v2;
    FloatM vm1, vm2, vm3, vm4;
    PinML r1_pins = "DCR1";
    CHECK(utlVerifyPingroup(r1_pins));
    PinML r2_pins = "DCR2";
    CHECK(utlVerifyPingroup(r2_pins));
    PinML d1_pins = "Digital1";
    CHECK(utlVerifyPingroup(d1_pins));
    PinML d2_pins = "Digital2";
    CHECK(utlVerifyPingroup(d2_pins));
    PinML p1_pins = "PWR1";
    CHECK(utlVerifyPingroup(p1_pins));
    PinML p2_pins = "PWR2";
    CHECK(utlVerifyPingroup(p2_pins));

    PinType d1 = "digital1";
    CHECK(d1.Valid());
    UTLPinType ud1 = d1.GetIdentifier();
    CHECK(ud1.Valid());
    CHECK(ud1.GetPinTypeObject() == d1);		// test GetPinTypeObject method
    CHECK(ud1.GetBasicType() == PINTYPE_DIGITAL_PIN);	// test GetBasicType method
    CHECK(d1_pins.Valid());
    CHECK(ud1.GetPin() == d1_pins);
    Expression ed1 = ud1.GetPinGroupExpr();		// test GetPinGroupExpr method
    CHECK(ed1.Valid());
    UTLVIPinType pp1 = ud1.GetVIPinType();
    CHECK(pp1.Valid() == false);
    CHECK(ud1.HasUserDefinedValues(PINTYPE_VIL, false) == true);
    CHECK(ud1.HasUserDefinedValues(PINTYPE_VIL, true) == false);
    CHECK(ud1.HasUserDefinedValues(PINTYPE_VOH, false) == false);
    CHECK(ud1.HasUserDefinedValues(PINTYPE_VOH, true) == false);
    CHECK(ud1.GetUserConstraints(PINTYPE_VIL, v1, v2) == true);
    CHECK_CLOSE(-300e-3, v1, 1e-12);
    CHECK(v2 == UTL_VOID);
    CHECK(ud1.GetUserConstraints(PINTYPE_VOH, v1, v2) == false);
    CHECK(v1 == UTL_VOID);
    CHECK(v2 == UTL_VOID);
    Expression ed12 = ud1.GetMaxAbsExpr(PINTYPE_VIL);
    CHECK(ed12.Valid() == true);
    CHECK_CLOSE(300e-3, ed12.GetFloatValue(), 1e-12);
    ed12 = ud1.GetMaxAbsExpr(PINTYPE_VOH);
    CHECK(ed12.Valid() == false);
    CHECK(d1_pins.GetConstraints(PINTYPE_VOH, vm1, vm2) == true);
    ud1.UpdateHWConstraint(dp96_32type, PINTYPE_VOH, -4.0, 10.0);
    CHECK(d1_pins.GetConstraints(PINTYPE_VOH, vm3, vm4) == true);

#if 0
	cout << "\t $$$$$$$$$  vm1 : " << vm1 << endl;
	cout << "\t $$$$$$$$$  vm2 : " << vm2 << endl;
	cout << "\t $$$$$$$$$  vm3 : " << vm3 << endl;
	cout << "\t $$$$$$$$$  vm4 : " << vm4 << endl;
#endif

    CHECK(vm1 != vm3);
    CHECK(vm2 != vm4);
    CHECK_CLOSE(-4.0, vm3.GetScalarValue(), 1e-12);
    CHECK_CLOSE(10.0, vm4.GetScalarValue(), 1e-12);

    ud1.UpdateHWConstraint(dp96_32type, PINTYPE_VOH, -3.0, 11.0);
    CHECK(d1_pins.GetConstraints(PINTYPE_VOH, vm3, vm4) == true);

    CHECK(vm1 != vm3);
    CHECK(vm2 != vm4);
    CHECK_CLOSE(-3.0, vm3.GetScalarValue(), 1e-12);
    CHECK_CLOSE(11.0, vm4.GetScalarValue(), 1e-12);

    PinType d2 = "digital2";
    CHECK(d2.Valid());
    UTLPinType ud2 = d2.GetIdentifier();
    CHECK(ud2.Valid());
    CHECK(ud2.GetPinTypeObject() == d2);		// test GetPinTypeObject method
    CHECK(ud2.GetBasicType() == PINTYPE_DIGITAL_PIN);	// test GetBasicType method
    CHECK(d2_pins.Valid());
    CHECK(ud2.GetPin() == d2_pins);
    Expression ed2 = ud2.GetPinGroupExpr();		// test GetPinGroupExpr method
    CHECK(ed2.Valid());
    UTLVIPinType pp2 = ud2.GetVIPinType();
    CHECK(pp2.Valid() == false);
    CHECK(ud2.HasUserDefinedValues(PINTYPE_VIL, false) == false);
    CHECK(ud2.HasUserDefinedValues(PINTYPE_VIL, true) == false);
    CHECK(ud2.HasUserDefinedValues(PINTYPE_VOH, false) == false);
    CHECK(ud2.HasUserDefinedValues(PINTYPE_VOH, true) == true);

    PinType p1 = "power1";
    CHECK(p1.Valid());
    UTLPinType up1 = p1.GetIdentifier();
    CHECK(up1.Valid());
    CHECK(up1.GetPinTypeObject() == p1);		// test GetPinTypeObject method
    CHECK(up1.GetBasicType() == PINTYPE_VI_PIN);	// test GetBasicType method
    CHECK(p1_pins.Valid());
    CHECK(up1.GetPin() == p1_pins);
    Expression ep1 = up1.GetPinGroupExpr();		// test GetPinGroupExpr method
    CHECK(ep1.Valid());
    pp1 = up1.GetVIPinType();				// test GetVIPinType method
    CHECK(pp1.Valid());
    CHECK(pp1.GetPinTypeObject() == p1);		// test GetPinTypeObject method
    CHECK(pp1.GetPin() == p1_pins);
    CHECK(ep1 == pp1.GetPinGroupExpr());		// test GetPinGroupExpr method
							// test GetMaxAbsoluteCurrent method
    CHECK_CLOSE(500e-3, pp1.GetMaxAbsoluteCurrent(), 1e-9);
							// test HasUserDefinedValues method
    CHECK(pp1.HasUserDefinedValues(UTLVIPinType::AbsLoadComp) == true);
    CHECK(pp1.HasUserDefinedValues(UTLVIPinType::AbsICCMax) == true);
    CHECK(pp1.HasUserDefinedValues(UTLVIPinType::PowerSupplyMin) == true);
    CHECK(pp1.HasUserDefinedValues(UTLVIPinType::PowerSupplyMax) == true);
    CHECK(pp1.HasUserDefinedValues(UTLVIPinType::TimeConst) == false);
    CHECK(pp1.HasUserDefinedValues(UTLVIPinType::Gain) == false);
							// test GetFieldExpression method
    Expression lc1 = pp1.GetFieldExpression(UTLVIPinType::AbsLoadComp);
    CHECK(lc1.Valid());
    CHECK_CLOSE(1e-6, lc1.GetFloatValue().GetScalarValue(), 1e-12);
    Expression icc1 = pp1.GetFieldExpression(UTLVIPinType::AbsICCMax);
    CHECK(icc1.Valid());
    CHECK_CLOSE(500e-3, icc1.GetFloatValue().GetScalarValue(), 1e-9);
    Expression vmin1 = pp1.GetFieldExpression(UTLVIPinType::PowerSupplyMin);
    CHECK(vmin1.Valid());
    CHECK_CLOSE(-500e-3, vmin1.GetFloatValue().GetScalarValue(), 1e-9);
    Expression vmax1 = pp1.GetFieldExpression(UTLVIPinType::PowerSupplyMax);
    CHECK(vmax1.Valid());
    CHECK_CLOSE(3.2, vmax1.GetFloatValue().GetScalarValue(), 1e-9);
    Expression tc1 = pp1.GetFieldExpression(UTLVIPinType::TimeConst);
    CHECK(tc1.Valid() == false);
    Expression ga1 = pp1.GetFieldExpression(UTLVIPinType::Gain);
    CHECK(ga1.Valid() == false);

    PinType p2 = "power2";
    CHECK(p2.Valid());
    UTLPinType up2 = p2.GetIdentifier();
    CHECK(up2.Valid());
    CHECK(up2.GetPinTypeObject() == p2);		// test GetPinTypeObject method
    CHECK(up2.GetBasicType() == PINTYPE_VI_PIN);	// test GetBasicType method
    CHECK(p2_pins.Valid());
    CHECK(up2.GetPin() == p2_pins);
    Expression ep2 = up2.GetPinGroupExpr();		// test GetPinGroupExpr method
    CHECK(ep2.Valid());
    pp2 = up2.GetVIPinType();				// test GetVIPinType method
    CHECK(pp2.Valid());
    CHECK(pp2.GetPinTypeObject() == p2);		// test GetPinTypeObject method
    CHECK(pp2.GetPin() == p2_pins);
    CHECK(ep2 == pp2.GetPinGroupExpr());		// test GetPinGroupExpr method

    CHECK(pp2.CheckControlFlag(UTLVIPinType::AllowGanging) == true);
							// test GetMaxAbsoluteCurrent method
    CHECK_CLOSE(200e-3, pp2.GetMaxAbsoluteCurrent(), 1e-9);
							// test HasUserDefinedValues method
    CHECK(pp2.HasUserDefinedValues(UTLVIPinType::AbsLoadComp) == true);
    CHECK(pp2.HasUserDefinedValues(UTLVIPinType::AbsICCMax) == true);
    CHECK(pp2.HasUserDefinedValues(UTLVIPinType::PowerSupplyMin) == false);
    CHECK(pp2.HasUserDefinedValues(UTLVIPinType::PowerSupplyMax) == true);
    CHECK(pp2.HasUserDefinedValues(UTLVIPinType::TimeConst) == false);
    CHECK(pp2.HasUserDefinedValues(UTLVIPinType::Gain) == false);
							// test GetFieldExpression method
    Expression lc2 = pp2.GetFieldExpression(UTLVIPinType::AbsLoadComp);
    CHECK(lc2.Valid());
    CHECK_CLOSE(10e-6, lc2.GetFloatValue().GetScalarValue(), 1e-12);
    Expression icc2 = pp2.GetFieldExpression(UTLVIPinType::AbsICCMax);
    CHECK(icc2.Valid());
    CHECK_CLOSE(200e-3, icc2.GetFloatValue().GetScalarValue(), 1e-9);
    Expression vmin2 = pp2.GetFieldExpression(UTLVIPinType::PowerSupplyMin);
    CHECK(vmin2.Valid() == false);
    Expression vmax2 = pp2.GetFieldExpression(UTLVIPinType::PowerSupplyMax);
    CHECK(vmax2.Valid());
    CHECK_CLOSE(2.2, vmax2.GetFloatValue().GetScalarValue(), 1e-9);
    Expression tc2 = pp2.GetFieldExpression(UTLVIPinType::TimeConst);
    CHECK(tc2.Valid() == false);
    Expression ga2 = pp2.GetFieldExpression(UTLVIPinType::Gain);
    CHECK(ga2.Valid() == false);

    PinType r1 = "dcref1";
    CHECK(r1.Valid());
    UTLPinType ur1 = r1.GetIdentifier();
    CHECK(ur1.Valid());
    CHECK(ur1.GetPinTypeObject() == r1);		// test GetPinTypeObject method
    CHECK(ur1.GetBasicType() == PINTYPE_VI_PIN);	// test GetBasicType method
    CHECK(r1_pins.Valid());
    CHECK(ur1.GetPin() == r1_pins);
    Expression er1 = ur1.GetPinGroupExpr();		// test GetPinGroupExpr method
    CHECK(er1.Valid());
    pp1 = ud1.GetVIPinType();
    CHECK(pp1.Valid() == false);
    pp2 = ur1.GetVIPinType();				// test GetVIPinType method
    CHECK(pp2.Valid());
    CHECK(pp2.CheckControlFlag(UTLVIPinType::AllowGanging) == false);

    PinType r2 = "dcref2";
    CHECK(r2.Valid());
    UTLPinType ur2 = r2.GetIdentifier();
    CHECK(ur2.Valid());
    CHECK(ur2.GetPinTypeObject() == r2);		// test GetPinTypeObject method
    CHECK(ur2.GetBasicType() == PINTYPE_VI_PIN);	// test GetBasicType method
    CHECK(r2_pins.Valid());
    CHECK(ur2.GetPin() == r2_pins);
    Expression er2 = ur2.GetPinGroupExpr();		// test GetPinGroupExpr method
    CHECK(er2.Valid());
    pp1 = ud2.GetVIPinType();
    CHECK(pp1.Valid() == false);
    pp2 = ur2.GetVIPinType();				// test GetVIPinType method
    CHECK(pp2.Valid());
    CHECK(pp2.CheckControlFlag(UTLVIPinType::AllowGanging) == false);

    PinType n1 = "null_pt";
    CHECK(n1.Valid());
    UTLPinType un1 = n1.GetIdentifier();
    CHECK(un1.Valid());
    CHECK(un1.GetPinTypeObject() == n1);		// test GetPinTypeObject method
    CHECK(un1.GetBasicType() == PINTYPE_NULL_PIN);	// test GetBasicType method
    CHECK(un1.GetPin().GetNumPins() == 0);
    Expression en1 = un1.GetPinGroupExpr();		// test GetPinGroupExpr method
    CHECK(en1.Valid());
    pp1 = un1.GetVIPinType();
    CHECK(pp1.Valid() == false);
}

TEST(RunTimeSupport)
{
    CHECK_EQUAL(UTLRuntimeSupport::GetCompatibilityLevel(), 1);
    CHECK_EQUAL(UTLRuntimeSupport::IsMeasureWaitTimeEnabled(), false);
    UTLRuntimeSupport::EnableMeasureWaitTime(true);
    CHECK_EQUAL(UTLRuntimeSupport::IsMeasureWaitTimeEnabled(), true);
    UTLRuntimeSupport::AddWaitTime(1e-3);
    CHECK_CLOSE(UTLRuntimeSupport::GetWaitTime(), 1e-3, 1e-9);
    UTLRuntimeSupport::ResetWaitTime();
    CHECK_CLOSE(UTLRuntimeSupport::GetWaitTime(), 0, 1e-9);
    UTLRuntimeSupport::EnableMeasureWaitTime(false);
    CHECK_EQUAL(UTLRuntimeSupport::IsMeasureWaitTimeEnabled(), false);
}

// ***************************************************************************** 

struct CalLevelExpect {
    const char *Pin;
    double VrefVih;
    double VrefVil;
    double VihVref;
    double VilVref;
    double VihVil;
    double VilVih;
};

static CalLevelExpect CalExpects[] = {
    { "P00",	2.0,	1.0,	2.5,	0.5, 	1.6,	1.4 },
    { "P01",	-100.0,	-100.0,	-100.0,	-100.0,	-100.0,	-100.0 },
    { "P02",	2.3,	0.7,	2.2,	0.8, 	2.0,	1.0 },
    { "P03",	-100.0,	-100.0,	-100.0,	-100.0,	-100.0,	-100.0 },
    { "P12",	-100.0,	-100.0,	-100.0,	-100.0,	-100.0,	-100.0 },
    { "P13",	-100.0,	-100.0,	-100.0,	-100.0,	-100.0,	-100.0 },
    { "P14",	-100.0,	-100.0,	-100.0,	-100.0,	-100.0,	-100.0 },
    { "P15",	-100.0,	-100.0,	-100.0,	-100.0,	-100.0,	-100.0 }
};

TEST(Levels)
{
    UnitTestSetupObjects setupObjects("SubF_10MHz_OnStart_0_4__0");
    CHECK(setupObjects.Valid());
    if (!setupObjects.Valid())
        return;
    UTL::Levels levels1 = "diag_levels2";
    CHECK(levels1.Valid());
    int ii = 0;
    UTLCalibration cal1 = UTLCalibration::GetCalibration("FC1");
    CHECK(cal1.Valid());
    CHECK(cal1.GetObjectName() == "FC1");
    CHECK(cal1.GetReservedCalID() > 0);
    CHECK(cal1.IsStandardCal() == true);
    CHECK(cal1.GetLocalCalID() == 0);
    cal1.SetToFocusCal();
    CHECK(cal1.IsStandardCal() == false);
    CHECK(cal1.GetLocalCalID() == cal1.GetReservedCalID());
    cal1.SetToStandardCal();
    CHECK(cal1.IsStandardCal() == true);
    CHECK(cal1.GetLocalCalID() == 0);

    for (ii = 0; ii < sizeof(CalExpects)/sizeof(CalExpects[0]); ii++) {
	PinML Pin = CalExpects[ii].Pin;
	CHECK(Pin.Valid());
	utl_IPinML ipin = UTL_GetInternalPinML(Pin);
	for (utl_IPinMLIter it1 = ipin.Begin(); !it1.End(); ++it1) {
	    int res = (*it1).GetResource();
	    CHECK_CLOSE(cal1.GetVref2Vih(res), -100.0, 1e-12);
	    CHECK_CLOSE(cal1.GetVref2Vil(res), -100.0, 1e-12);
	    CHECK_CLOSE(cal1.GetVih2Vref(res), -100.0, 1e-12);
	    CHECK_CLOSE(cal1.GetVil2Vref(res), -100.0, 1e-12);
	    CHECK_CLOSE(cal1.GetVih2Vil(res), -100.0, 1e-12);
	    CHECK_CLOSE(cal1.GetVil2Vih(res), -100.0, 1e-12);
	}
    }
    levels1.Execute();
    for (ii = 0; ii < sizeof(CalExpects)/sizeof(CalExpects[0]); ii++) {
	PinML Pin = CalExpects[ii].Pin;
	CHECK(Pin.Valid());
	utl_IPinML ipin = UTL_GetInternalPinML(Pin);
	for (utl_IPinMLIter it1 = ipin.Begin(); !it1.End(); ++it1) {
	    int res = (*it1).GetResource();
	    CHECK_CLOSE(cal1.GetVref2Vih(res), CalExpects[ii].VrefVih, 1e-12);
	    CHECK_CLOSE(cal1.GetVref2Vil(res), CalExpects[ii].VrefVil, 1e-12);
	    CHECK_CLOSE(cal1.GetVih2Vref(res), CalExpects[ii].VihVref, 1e-12);
	    CHECK_CLOSE(cal1.GetVil2Vref(res), CalExpects[ii].VilVref, 1e-12);
	    CHECK_CLOSE(cal1.GetVih2Vil(res), CalExpects[ii].VihVil, 1e-12);
	    CHECK_CLOSE(cal1.GetVil2Vih(res), CalExpects[ii].VilVih, 1e-12);
	}
    }
}

TEST(LevelsDelay)
{
    UTL::Levels levels1 = "diag_levels1";
    CHECK(levels1.Valid());
    TIME.StartTimer();
    levels1.Execute();
    float time = TIME.StopTimer();
    CHECK(time >= 5);
}

// *****************************************************************************

TEST(FNTest)
{
    unsigned int calid1 = 0, calid2 = 0;
    EV_CURTP -> SetCalTransactionCount();
    {
        UnitTestSetupObjects setupObjects("Test_0_78__0");
        CHECK(setupObjects.Valid());
        if (!setupObjects.Valid())
            return;

        UTLFlowNode fn1(UTLFlowNode::GetActiveFlowNodeID());
        CHECK(fn1.Valid());
        UTLCalibration fc1 = fn1.GetCalibrationObject();
        CHECK(fc1.Valid());
        fc1.SetToFocusCal();
        calid1 = UTLFlowNode::GetActiveCalibrationID();
        CHECK(calid1 == fc1.GetLocalCalID());
        CHECK(calid1 > 0);
    }
    {
        UnitTestSetupObjects setupObjects("Test_0_79__0");
        CHECK(setupObjects.Valid());
        if (!setupObjects.Valid())
            return;

        UTLFlowNode fn2(UTLFlowNode::GetActiveFlowNodeID());
        CHECK(fn2.Valid());
        UTLCalibration fc2 = fn2.GetCalibrationObject();
        CHECK(fc2.Valid());
        fc2.SetToFocusCal();
        calid2 = UTLFlowNode::GetActiveCalibrationID();
        CHECK(calid2 == fc2.GetLocalCalID());
        CHECK(calid2 > 0);
        CHECK(calid1 != calid2);
    }
}

// *****************************************************************************

//
// Copied this function from /vobs/src/rtls/parameters/FX1/FX1_rtls_dynamic_config.cxx
// the original called read_user_config which was unneeded in this context and caused
// issues on build machines which did not have /opt/ltx/testers directories configured
void evD_UpdateExprs ();
void UTLCreateHWConstraintsExpr();
void local_evD_config_init()
{
    reg_names reg;

    /* Need to check the tester configuration to determine which power supply instruments
       (OVI/VI16) are installed.  The PinType ev_hwcs will reflect the tester's
       capabilities in the PowerSupply (Min/Max Voltage) and IccMax (Min/Max Current)
       parameters.
    */
    ev_param_union_t pin_union;
    int aa, num_ovi = 0, num_vi16 = 0 ,num_vi16b = 0,num_hcovi = 0;
    for (aa = ev_FIRST_PS; aa <= ev_LAST_PS; aa++) {
	pin_union.iv = aa;
	if (evP_tpin_number (pin_union, NULL, aa) == EVe_NO_ERROR) {
	    if (EV_IS_VALID_OVI (aa))
		num_ovi++;
	    else if (EV_IS_VALID_VI16 (aa))
		num_vi16++;
	    else if (EV_IS_VALID_VI16B (aa))
		num_vi16b++;
	    else if (EV_IS_VALID_HCOVI (aa))
		num_hcovi++;
	}
    }

    /* Caculate the Min/Max Current value for IccMax based on the configuration */
    float icc_max, icc_max_ovi = 0.0, /*icc_max_vi16 = 0.0 ,icc_max_vi16b = 0.0 ,*/ icc_max_hcovi = 0.0;

    icc_max_ovi = reg_limits[EVp_ICC_MAX_OVI].max_limit;
    //icc_max_vi16 = reg_limits[EVp_ICC_MAX_VI16].max_limit;
    //icc_max_vi16b = reg_limits[EVp_ICC_MAX_VI16B].max_limit;
    icc_max_hcovi = num_hcovi * reg_limits[EVp_ICC_MAX_HCOVI].max_limit;
    icc_max = icc_max_hcovi < icc_max_ovi ? icc_max_ovi : icc_max_hcovi;

    /* Obtain the Min/Max Voltage values for PowerSupply based on the configuration */
    float vcc_min, vcc_max;
    if (num_ovi > 0) {
	vcc_min = reg_limits[EVp_VCC_OVI].min_limit;
	vcc_max = reg_limits[EVp_VCC_OVI].max_limit;
    }
    else if (num_vi16 > 0 ) {
	vcc_min = reg_limits[EVp_VCC_VI16].min_limit;
	vcc_max = reg_limits[EVp_VCC_VI16].max_limit;
    }
    else if (num_vi16b > 0 ) {
	vcc_min = reg_limits[EVp_VCC_VI16B].min_limit;
	vcc_max = reg_limits[EVp_VCC_VI16B].max_limit;
    }
    else if (num_hcovi > 0 ) {
	vcc_min = reg_limits[EVp_VCC_HCOVI].min_limit;
	vcc_max = reg_limits[EVp_VCC_HCOVI].max_limit;
    }
    else { /* Must default to something */
	vcc_min = reg_limits[EVp_VCC_OVI].min_limit;
	vcc_max = reg_limits[EVp_VCC_OVI].max_limit;
    }
    TR_DEBUG7 (DEVICE_SUPPORT, BIT_9, 0, "num_ovi = %d, num_vi16 = %d, num_vi16b = %d, num_hcovi = %d, icc_max = %f, vcc_min = %f, vcc_max = %f", 
	       num_ovi, num_vi16,num_vi16b,num_hcovi, icc_max, vcc_min, vcc_max);

    // Stuff-in max/min freq in reg_limits
    reg_limits[EVp_FREQ_LIM].min_limit = EV_MIN_FREQ_LIM;
    reg_limits[EVp_FREQ_LIM].max_limit = EV_MAX_FREQ_LIM;
    // sturff-in min/max value of frequency counter underflow
    reg_limits[EVp_FREQ_GATETIME].min_limit = EV_MIN_FREQ_GATETIME;
 
    int ii = 0;
    for (ii = FIRST_REG; ii < EVp_PARAM_END; ii++)
	reg_limits[ii].modifier = -1;

    EVO_PinType *pt = (EVO_PinType *)TR_FindSymbol("ev_hwcs", EV_PIN_TYPE);
    EVP_HWCSPinType *hwcs = NULL;
    if (pt != NULL) {
	hwcs = pt->GetHWCSPinType ();
    }
    if (getenv ("HFiAdapterBd") != NULL) {
	strcpy(ev_ts->TesterHWConfig.tester_config.EX2HFi_adapter_name, "MSRF");
	ev_ts->TesterHWConfig.tester_config.EX2HFi_adapter_rev = 2;
    }

    int num_constraints = EVO_PinType::GetNumRows (END_PIN_TYPE);
    const evp_TSPinTypeData *pin_type_data = EVO_PinType::GetPinTypeData (END_PIN_TYPE);
    for (ii = 0; (ii < num_constraints) && (pin_type_data != NULL); ii++)
    {
	reg = (reg_names)(pin_type_data[ii].Register);
	if (hwcs != NULL)
        {
	    Expr *min_cell = hwcs->GetMin(ii);
	    Expr *max_cell = hwcs->GetMax(ii);
	    switch(reg) {
	    case EVp_PIN_VOLTAGE:
		min_cell->Jam(reg_limits[reg].min_limit);
		max_cell->Jam(reg_limits[reg].max_limit);
		break;
	    case EVp_PIN_CURRENT:
		min_cell->Jam(reg_limits[reg].min_limit);
		max_cell->Jam(reg_limits[reg].max_limit);
		break;
	    case EVp_VIL:
		min_cell->Jam(ev_ts->DynamicConfig.LimPEDVL_Lo);
		max_cell->Jam(ev_ts->DynamicConfig.LimPEDVL_Hi);
		break;
	    case EVp_VIH:
		min_cell->Jam(ev_ts->DynamicConfig.LimPEDVH_Lo);
		max_cell->Jam(ev_ts->DynamicConfig.LimPEDVH_Hi);
		break;
	    case EVp_VOL:
		min_cell->Jam(ev_ts->DynamicConfig.LimComparatorLo);
		max_cell->Jam(ev_ts->DynamicConfig.LimComparatorHi);
		break;
	    case EVp_VOH:
		min_cell->Jam(ev_ts->DynamicConfig.LimComparatorLo);
		max_cell->Jam(ev_ts->DynamicConfig.LimComparatorHi);
		break;
	    case EVp_VREF:
		min_cell->Jam(ev_ts->DynamicConfig.LimPEVREF_Lo);
		max_cell->Jam(ev_ts->DynamicConfig.LimPEVREF_Hi);
		break;
	    case EVp_IOL:
		min_cell->Jam(reg_limits[reg].min_limit);
		max_cell->Jam(reg_limits[reg].max_limit);
		break;
	    case EVp_IOH:
		min_cell->Jam(reg_limits[reg].min_limit);
		max_cell->Jam(reg_limits[reg].max_limit);
		break;
	    case EVp_TCLO:
		min_cell->Jam(ev_ts->DynamicConfig.LimPETCL_Lo);
		max_cell->Jam(ev_ts->DynamicConfig.LimPETCL_Hi);
		break;
	    case EVp_TCHI:
		min_cell->Jam(ev_ts->DynamicConfig.LimPETCH_Lo);
		max_cell->Jam(ev_ts->DynamicConfig.LimPETCH_Hi);
		break;
	    case EVp_VCC:
		min_cell->Jam(vcc_min);
		max_cell->Jam(vcc_max);
		break;
	    case EVp_ICC_MAX:
		min_cell->Jam(-icc_max);
		max_cell->Jam(icc_max);
		break;
	    case EVp_PS_COMP:
		min_cell->Jam(reg_limits[reg].min_limit);
		max_cell->Jam(reg_limits[reg].max_limit);
		break;
	    case EVp_VTRM:
		min_cell->Jam(reg_limits[reg].min_limit);
		max_cell->Jam(reg_limits[reg].max_limit);
		break;
	    case EVp_REFPIN_VOLTAGE:
		min_cell->Jam(ev_ts->DynamicConfig.PPMU_MIN_FV);
		max_cell->Jam(ev_ts->DynamicConfig.PPMU_MAX_FV);
		break;
	    case EVp_REFPIN_CURRENT:
		min_cell->Jam(ev_ts->DynamicConfig.PPMU_MIN_FI);
		max_cell->Jam(ev_ts->DynamicConfig.PPMU_MAX_FI);
		break;  
	    default:
		min_cell->Jam(reg_limits[reg].min_limit);
		max_cell->Jam(reg_limits[reg].max_limit);
		break;
	    }
        }
	reg_limits[reg].modifier = ii;
    }

    UTLCreateHWConstraintsExpr();
    reg_limits[EVp_IOH].modifier = EVP_Ioh;
    reg_limits[EVp_TCLO].modifier = EVP_ClampLo;
    reg_limits[EVp_TCHI].modifier = EVP_ClampHi;
    reg_limits[EVp_REFPIN_VOLTAGE].modifier = EVP_PinVoltage;
    reg_limits[EVp_REFPIN_CURRENT].modifier = EVP_PinCurrent;
      
    // Initialize hardware constraints for FXHV digital card
    reg_limits[EVp_PIN_VOLTAGE].modifier = EVP_PinVoltage;
    reg_limits[EVp_PIN_CURRENT].modifier = EVP_PinCurrent;
    reg_limits[EVp_VIL_HV].modifier = EVP_Vil;
    reg_limits[EVp_VIH_HV].modifier = EVP_Vih;
    reg_limits[EVp_VOL_HV].modifier = EVP_Vol;
    reg_limits[EVp_VOH_HV].modifier = EVP_Voh;
    reg_limits[EVp_VREF_HV].modifier = EVP_Vref;
    reg_limits[EVp_IOL_HV].modifier = EVP_Iol;
    reg_limits[EVp_IOH_HV].modifier = EVP_Ioh;
    reg_limits[EVp_TCLO_HV].modifier = EVP_ClampLo;
    reg_limits[EVp_TCHI_HV].modifier = EVP_ClampHi;
    reg_limits[EVp_REFPIN_VOLTAGE].modifier = EVP_PinVoltage;
    reg_limits[EVp_REFPIN_CURRENT].modifier = EVP_PinCurrent;

    // Initialize hardware constraints for FXHS digital card
    reg_limits[EVp_PIN_VOLTAGE].modifier = EVP_PinVoltage;
    reg_limits[EVp_PIN_CURRENT].modifier = EVP_PinCurrent;
    reg_limits[EVp_VIL_HS].modifier = EVP_Vil;
    reg_limits[EVp_VIH_HS].modifier = EVP_Vih;
    reg_limits[EVp_VOL_HS].modifier = EVP_Vol;
    reg_limits[EVp_VOH_HS].modifier = EVP_Voh;
    reg_limits[EVp_VREF_HS].modifier = EVP_Vref;
    reg_limits[EVp_IOL_HS].modifier = EVP_Iol;
    reg_limits[EVp_IOH_HS].modifier = EVP_Ioh;
    reg_limits[EVp_TCLO_HS].modifier = EVP_ClampLo;
    reg_limits[EVp_TCHI_HS].modifier = EVP_ClampHi;
    reg_limits[EVp_REFPIN_VOLTAGE].modifier = EVP_PinVoltage;
    reg_limits[EVp_REFPIN_CURRENT].modifier = EVP_PinCurrent;
      
    // Initialize hardware constraints for OVI
    reg_limits[EVp_REFPIN_VOLTAGE].modifier = EVP_PinVoltage;
    reg_limits[EVp_REFPIN_CURRENT].modifier = EVP_PinCurrent;
    reg_limits[EVp_ICC_MAX_OVI].modifier = EVP_PinCurrent;
    reg_limits[EVp_VCC_OVI].modifier = EVP_PinVoltage;
    reg_limits[EVp_PS_COMP].modifier = EVP_LoadComp;

    // Initialize hardware constraints for HCOVI
    reg_limits[EVp_ICC_MAX_HCOVI].modifier = EVP_PinCurrent;
    reg_limits[EVp_VCC_HCOVI].modifier = EVP_PinVoltage;
    reg_limits[EVp_PS_COMP].modifier = EVP_LoadComp;

    // Initialize hardware constraints for VI16
    reg_limits[EVp_REFPIN_VOLTAGE].modifier = EVP_PinVoltage;
    reg_limits[EVp_REFPIN_CURRENT].modifier = EVP_PinCurrent;
    reg_limits[EVp_ICC_MAX_VI16].modifier = EVP_PinCurrent;
    reg_limits[EVp_VCC_VI16].modifier = EVP_PinVoltage;

    reg_limits[EVp_PS_COMP].modifier = EVP_LoadComp;
      

    // Initialize hardware constraints for VI16B
    reg_limits[EVp_REFPIN_VOLTAGE].modifier = EVP_PinVoltage;
    reg_limits[EVp_REFPIN_CURRENT].modifier = EVP_PinCurrent;
    reg_limits[EVp_ICC_MAX_VI16B].modifier = EVP_PinCurrent;
    reg_limits[EVp_VCC_VI16B].modifier = EVP_PinVoltage;
    reg_limits[EVp_PS_COMP].modifier = EVP_LoadComp;
      
    // Initialize hardware constraints for GND
    // Use broadest constraints of OVI and HCOVI and VI16s
    reg_limits[EVp_ICC_MAX_OVI].modifier = EVP_PinCurrent;
    reg_limits[EVp_VCC_OVI].modifier = EVP_PinVoltage;
    reg_limits[EVp_PS_COMP].modifier = EVP_LoadComp;

    // after building all the Constraint expressions, use them to update
    // the DynamicConfig variable by computing the min of the max values
    // and the max of the min values of all the digital boards in the head.
    // The evD_GetMinValue and evD_GetMaxValue functions work off the
    // expressions created above which are initialized in part by the
    // FX1 specific orginal values of this parameters.
			
    ev_ts->DynamicConfig.LimPEDVH_Hi = evD_GetMinValue(EVP_Vih, EVP_ColumnMax);
    ev_ts->DynamicConfig.LimPEDVH_Lo = evD_GetMaxValue(EVP_Vih, EVP_ColumnMin);
    ev_ts->DynamicConfig.LimPEDVL_Hi = evD_GetMinValue(EVP_Vil, EVP_ColumnMax);
    ev_ts->DynamicConfig.LimPEDVL_Lo = evD_GetMaxValue(EVP_Vil, EVP_ColumnMin);
    ev_ts->DynamicConfig.LimComparatorHi = evD_GetMinValue(EVP_Voh, EVP_ColumnMax);
    ev_ts->DynamicConfig.LimComparatorLo = evD_GetMaxValue(EVP_Voh, EVP_ColumnMin);
    ev_ts->DynamicConfig.LimPETCH_Hi = evD_GetMinValue(EVP_ClampHi, EVP_ColumnMax);
    ev_ts->DynamicConfig.LimPETCH_Lo = evD_GetMaxValue(EVP_ClampHi, EVP_ColumnMin);
    ev_ts->DynamicConfig.LimPETCL_Hi = evD_GetMinValue(EVP_ClampLo, EVP_ColumnMax);
    ev_ts->DynamicConfig.LimPETCL_Lo = evD_GetMaxValue(EVP_ClampLo, EVP_ColumnMin);
    ev_ts->DynamicConfig.LimPEVREF_Hi = evD_GetMinValue(EVP_Vref, EVP_ColumnMax);
    ev_ts->DynamicConfig.LimPEVREF_Lo = evD_GetMaxValue(EVP_Vref, EVP_ColumnMin);

    evD_UpdateExprs ();
}

bool SetupForTests()
{
    SharedMemory::lock shmLock;
    EV_CURTP -> SetIFModes(EVP_3RD_PARTY_MODE, EVP_3RD_PARTY_MODE);
    UTL_GateModelDriverCalls(true);
    Loadboard* lb = (Loadboard *)TR_FindSymbol("AdaptS2", EV_LOADBOARD);
    if (lb != NULL)
        EV_CURTP->SetActiveLoadboard(( BaseSymbol* )lb );
    local_evD_config_init();

    return true;
}

bool PresetupPattern()
{
#if 0
  // extract from UTLDriverManager.cpp:bootTP()
  try {
    // setup install directories, including plugins/
    LTXC::Cosmos::EnvAccess::initialize();

    LTXC::Core::TesterBusIf testerBusIf;
    // Step1: Bus detect
    testerBusIf.busDetect();

    // First all required Hw area plugins.
    LTXC::Cosmos::Silo::Manager::loadAllPlugins("hw/required");

    // Step2: Instantiate instruments
    LTXC::Core::TesterBusIf::InstrumentIDMap instrIDs;
    // in sim, populate instrtbl
    instrIDs[0] = LTXC::Core::InstrumentId("LTXC", "DMD_DD1096_32", "", "671-7419-13", "");
    instrIDs[8] = LTXC::Core::InstrumentId("LTXC", "DMD_HDVI",      "", "671-7642-00", "");
    instrIDs[9] = LTXC::Core::InstrumentId("LTXC", "DMD_DIBU",      "", "671-7045-09", "");
    testerBusIf.probeBus(instrIDs);

	// Step3: InstrumentTable config
	// InstrumentConfig::Update: Full mode will do bootstrap / fpga loading
	testerBusIf.configBus(LTXC::Core::InstrumentConfig::Update, instrIDs);
	testerBusIf.initBus();

	/*
	// Step4: Probe instruments
	Core::HWContext context;
	const Cosmos::BitMask &allSlots(instTable.getAllSlots());
	for(Cosmos::BitMask::iterator slot(allSlots.begin()); !slot.atEnd(); ++slot) {
        Core::Instrument *instr(instTable.getInstrument(*slot));
        instr->probeConfig(context);
	}
	// Step5: Configure ResourceManager
	rsrcMgr.initialize();

	// Step6: Configure instruments
	Core::Resource allRsrcs("AllSystemResources");
	for(Core::InstrTypeRsrcIter rItr(allRsrcs); !rItr.atEnd(); ++rItr) {
        Core::HWContext::ResourcePusher push(context, *rItr);
        Core::Instrument &instr(rItr.getInstrument());
        instr.hwConfig(context, Core::InstrumentConfig::Update);
	}
	// Step7: Initialize instrument and register drivers
	instTable.registerDrivers();

	// Step8: Reset the system
	Cosmos::CapArea::rootArea("")->setS("Config.Reset", "SystemInitialize");
	// ******* Now we have configured and usable system. *******
	*/

    std::string const &testerType(testerBusIf.getSystemConfiguratorName());
    if (testerType.compare("DMD"))
      std::cout << "DMD PciConfigurator failed to initialize" << std::endl;
    }
    UTL_COSMOS_HANDLE_EXCEPTIONS(NO_SITES, UTL_VOID)

    UTL_DRIVER_MANAGER *pDM = UTL_DRIVER_MANAGER::GetDriverManager();
    pDM->LoadDrivers(UTL_DRIVER_TYPE_GENERIC_APPS);
    //      these are the only physical drivers we need
	//
	//		dmd_system must be loaded first
	//
	pDM->LoadDriver("dmd_system");
	if (pDM->GetDriver("dmd_system") == NULL) 
		fprintf(stdout, "\n    Driver dmd_system failed to load\n");
    pDM->LoadDriver("global_dmd_digital");
    if (pDM->GetDriver("global_dmd_digital") == NULL) 
        fprintf(stdout, "\n    Driver global_dmd_digital failed to load\n");
    pDM->LoadDriver("dpin96_digital");
    if (pDM->GetDriver("dpin96_digital") == NULL) 
        fprintf(stdout, "\n    Driver dpin96_digital failed to load\n");
    pDM->LoadDriver("type_d96_digital");
    if (pDM->GetDriver("type_d96_digital") == NULL) 
        fprintf(stdout, "\n    Driver type_d96_digital failed to load\n");
    pDM->LoadDriver("hdvi");
    if (pDM->GetDriver("hdvi") == NULL) 
        fprintf(stdout, "\n    Driver hdvi failed to load\n");
    pDM->Initialize();
#endif
    return true;
}

// *****************************************************************************

LOAD_OBJECTS_RUN_ALL_WITH_PRE_AND_POST_SETUP("LevelsSupport.una", PresetupPattern, SetupForTests);

