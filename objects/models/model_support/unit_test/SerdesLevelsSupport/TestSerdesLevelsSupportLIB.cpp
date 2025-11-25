//
//
//

#include "TestProg.hxx" // For EV_CURTP
#include <Unison.h>
#include <unit_test/LtxUtso.h>
#include <dev/UTL_ModelSupport.h>
/**
#include <RunTimeData.hxx>
#include <Device.hxx>
#include <PinGroupExpr.hxx>
#include <rtus_stubs.h>
#include <BaseObjSupport.h>
**/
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
/***
void DoDebugDump(const char *name)
{
    BaseSymbol *sym = TR_FindSymbol(name);
    if (sym != NULL)
	sym -> DebugDump(stdout, 1, NULL);
}
***/
TEST(PinType)
{
    FloatS v1, v2;
    FloatM vm1, vm2, vm3, vm4;

    int digitalPinType = UTL_RESOURCE_MANAGER::instance()->GetHardwareType("FX2");
    PinML d1_pins = "Digital1";
    CHECK(utlVerifyPingroup(d1_pins));//TODO: See if utlVerifyPingroup() can be replaced by documented method
    PinML d2_pins = "Digital2";
    CHECK(utlVerifyPingroup(d2_pins));
    PinML s1_pins = "HSIOIn";
    CHECK(utlVerifyPingroup(s1_pins));
    PinML s2_pins = "HSIOOut";
    CHECK(utlVerifyPingroup(s2_pins));
    PinType d1 = "digital1";
    /***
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
    ud1.UpdateHWConstraint(digitalPinType, PINTYPE_VOH, -4.0, 10.0);
    CHECK(d1_pins.GetConstraints(PINTYPE_VOH, vm3, vm4) == true);
    CHECK(vm1 != vm3);
    CHECK(vm2 != vm4);
    CHECK_CLOSE(-4.0, vm3.GetScalarValue(), 1e-12);
    CHECK_CLOSE(10.0, vm4.GetScalarValue(), 1e-12);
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
***/
    PinType s1 = "serdesIn";
    CHECK(s1.Valid());
    UTLPinType us1 = s1.GetIdentifier();
    CHECK(us1.Valid());
    CHECK(us1.GetPinTypeObject() == s1);             // test GetPinTypeObject method
    CHECK(us1.GetBasicType() == PINTYPE_SERDES_PIN); // test GetBasicType method
    CHECK(us1.GetPin() == s1_pins);
    Expression es1 = us1.GetPinGroupExpr();		// test GetPinGroupExpr method
    CHECK(es1.Valid());
    UTLVIPinType badus1 = us1.GetVIPinType();
    CHECK(badus1.Valid() == false);
    CHECK(us1.HasUserDefinedValues(PINTYPE_VIL, false) == false);
    CHECK(us1.HasUserDefinedValues(PINTYPE_VIL, true) == true);
    CHECK(us1.HasUserDefinedValues(PINTYPE_VOH, false) == false);
    CHECK(us1.HasUserDefinedValues(PINTYPE_VOH, true) == false);
    CHECK(us1.GetUserConstraints(PINTYPE_VIL, v1, v2) == true);
    CHECK_CLOSE(0.1, v2, 1e-12);
    CHECK(v1 == UTL_VOID);
    CHECK(us1.GetUserConstraints(PINTYPE_VOH, v1, v2) == false);
    CHECK(v1 == UTL_VOID);
    CHECK(v2 == UTL_VOID);
    Expression es12 = us1.GetMaxAbsExpr(PINTYPE_VOB);
    CHECK(es12.Valid() == true);
    CHECK_CLOSE(2.0, es12.GetFloatValue(), 1e-12);

    UTLSerdesPinType spt1 = us1.GetSerdesPinType();    // test GetSerdesPinType method
    CHECK(spt1.Valid());
    Expression SyncKeyExpr1 = spt1.GetFieldExpression (UTLSerdesPinType::SyncKey);    // test GetFieldExpression method
    CHECK(SyncKeyExpr1.Valid());
    EV_Mcl &pto_mcl = EV_CURTP -> GetPTOneTime();      // test AddCellToPTOneTime
    int pto_ref = pto_mcl.NumOfCells();
    spt1.AddCellToPTOneTime(10, -1, 0, 20, spt1.GetPinGroupExpr(), SyncKeyExpr1, 30);
    CHECK(pto_mcl.NumOfCells() == (pto_ref + 1));

    PinType s2 = "serdesOut";
    CHECK(s2.Valid());
    UTLPinType us2 = s2.GetIdentifier();
    CHECK(us2.Valid());
    CHECK(us2.GetPinTypeObject() == s2);             // test GetPinTypeObject method
    CHECK(us2.GetBasicType() == PINTYPE_SERDES_PIN); // test GetBasicType method
    CHECK(us2.GetPin() == s2_pins);
    Expression es2 = us2.GetPinGroupExpr();		// test GetPinGroupExpr method
    CHECK(es2.Valid());
    UTLVIPinType badus2 = us2.GetVIPinType();
    CHECK(badus2.Valid() == false);
    CHECK(us2.HasUserDefinedValues(PINTYPE_VOD,  false) == false);
    CHECK(us2.HasUserDefinedValues(PINTYPE_VOD,  true) == true);
    CHECK(us2.HasUserDefinedValues(PINTYPE_VREF, false) == true);
    CHECK(us2.HasUserDefinedValues(PINTYPE_VREF, true) == true);
    CHECK(us2.HasUserDefinedValues(PINTYPE_VCOM, false) == true);
    CHECK(us2.HasUserDefinedValues(PINTYPE_VCOM, true) == false);
    CHECK(us2.GetUserConstraints(PINTYPE_VCOM, v1, v2) == true);
    CHECK_CLOSE(-0.05, v1, 1e-12);
    CHECK(v2 == UTL_VOID);
    CHECK(us2.GetUserConstraints(PINTYPE_VOB, v1, v2) == false);
    CHECK(v1 == UTL_VOID);
    CHECK(v2 == UTL_VOID);
    Expression es22 = us2.GetMaxAbsExpr(PINTYPE_VREF);
    CHECK(es22.Valid() == true);
    CHECK_CLOSE(0.5, es22.GetFloatValue(), 1e-12);

/***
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
 ***/
    UTLSerdesPinType spt2 = us2.GetSerdesPinType();    // test GetSerdesPinType method
    CHECK(spt2.Valid());
    Expression SyncKeyExpr2 = spt2.GetFieldExpression (UTLSerdesPinType::SyncKey);    // test GetFieldExpression method
    CHECK(SyncKeyExpr2.Valid());
    pto_ref = pto_mcl.NumOfCells();                   // test AddCellToPTOneTime
    spt2.AddCellToPTOneTime(100, -1, 0, 200, spt2.GetPinGroupExpr(), SyncKeyExpr2, 300);
    CHECK(pto_mcl.NumOfCells() == (pto_ref + 1));
}
