//
// Copyright (C) Trillium A Division of LTX 1995
//               ALL RIGHTS RESERVED
//
// Author: Michael D. Carney 
// Module: TestProgData.cxx
// Created: Nov 09, 1995
// Description:
//

#include <X11/Xlib.h>
#include <unistd.h>
#include <string.h>
#include <signal.h>
#include <stdio.h>
#include <pwd.h>
#include <limits.h>
#include <sys/utsname.h>
#include <TestProg.hxx>
#include "crash_handler/CrashHandler.h"

#define NO_TEST_PROG_DEF_FILE "ENVISION_NoName"
#define MONITOR_PARSE_EXPR_ID	1234

EVO_TestProgData* EVO_TestProgData::TestProgData = NULL;

inline const SharedString*
EVO_TestProgData::GetSharedString(const char*string)
{
        return EV_CURTP->GetSharedStringTable().Submit (EV_TEST_PROG, string);
}

struct LotStatusTestXForm {
    const char *string;
    const char *jam_value;
};
static struct LotStatusTestXForm OrigLotStatusTestStrs[] = {		// This must be maintained. Look at SetLotStatus and GetLotStatus methods below
    { "NewTest",	"'NewTest'" },
    { "ReTest",		"'ReTest'" },
    { "UnKnownTest",	"'UnKnownTest'" }
};
	
EVO_TestProgData::
EVO_TestProgData(ev_CascadeSite & /*LoadedSites */)
  : BaseSymbol(TestProgDataName, EV_TEST_PROG),
    CalMethod(*this, GetSharedString(CalMethodName)),

    BeforeFailCount(*this, GetSharedString("BeforeFailCount")),
    AfterFailCount(*this, GetSharedString("AfterFailCount")),
    UpdateFinal(*this, GetSharedString("UpdateFinal")),
    ClearPartial(*this, GetSharedString("ClearPartial")),
    ClearFinal(*this, GetSharedString("ClearFinal")),
    TotalPass(*this, GetSharedString("TotalPass")),
    TotalFail(*this, GetSharedString("TotalFail")),
    TotalPassFinal(*this, GetSharedString("TotalPassFinal")),
    TotalFailFinal(*this, GetSharedString("TotalFailFinal")),
    TotalPassAllSites(*this, GetSharedString("TotalPassAllSites")),
    TotalFailAllSites(*this, GetSharedString("TotalFailAllSites")),
    TotalPassFinalAllSites(*this, GetSharedString("TotalPassFinalAllSites")),
    TotalFailFinalAllSites(*this, GetSharedString("TotalFailFinalAllSites")),
    FirstSerial(*this, GetSharedString("FirstSerial")),
    CurSiteSerial(*this, GetSharedString("CurSiteSerial")),
    NextSerial(*this, GetSharedString("NextSerial")),
    NextSerialZeroSite(*this, GetSharedString("NextSerialZeroSite")),

    FileName(    *this, GetSharedString("FileName")),
    PathName(    *this, GetSharedString("PathName")),
    ProgFileName(*this, GetSharedString("ProgFileName")),
    ObjName(*this, GetSharedString("ObjName")),
    Device(*this, GetSharedString("Device")),
    NextDevice(*this, GetSharedString("NextDevice")),
    LotId(*this, GetSharedString("LotId")),
    NextLotId(*this, GetSharedString("NextLotId")),
    SublotId(*this, GetSharedString("SublotId")),
    NextSublotId(*this, GetSharedString("NextSublotId")),
    LotDesc(*this, GetSharedString("LotDesc")),
    LotStatusTest(*this, GetSharedString("LotStatusTest")),
    LotStatusBurn(*this, GetSharedString("LotStatusBurn")),
    LotStartTime(*this, GetSharedString("LotStartTime")),
    ProdId(*this, GetSharedString("ProdId")),
    NextProdId(*this, GetSharedString("NextProdId")),
    FabId(*this, GetSharedString("FabId")),
    NextFabId(*this, GetSharedString("NextFabId")),
    WaferId(*this, GetSharedString("WaferId")),
    NextWaferId(*this, GetSharedString("NextWaferId")),
    PHID(*this, GetSharedString("PHID")),
    NextPHID(*this, GetSharedString("NextPHID")),
    User(*this, GetSharedString("User")),
    OperatorTm(*this, GetSharedString("OperatorTm")),
    Operator(*this, GetSharedString("Operator")),
    Shift(*this, GetSharedString("Shift")),
    TsName(*this, GetSharedString("TsName")),
    TcName(*this, GetSharedString("TcName")),
    TesterType(*this, GetSharedString("TesterType")),
    LoadTime(*this, GetSharedString("LoadTime")),
    ParamCheck(*this, GetSharedString("ParamCheck")),
    CheckSpecsOnFlownode(*this, GetSharedString("CheckSpecsOnFlownode")),
    DlgHeader(*this, GetSharedString("DlgHeader")),
    DlgComment(*this, GetSharedString("DlgComment")),
    //    DlgSamplingSize(*this, GetSharedString("DlgSamplingSize")),
    //    TestIdFilter(*this, GetSharedString("TestIdFilter")),
    DlgFuncFails(*this, GetSharedString("DlgFuncFails")),
    DlgScanFails(*this, GetSharedString("DlgScanFails")),
    DefaultDlogMode(*this, GetSharedString("DefaultDlogMode")),
    DefaultDlogBefore(*this, GetSharedString("DefaultDlogBefore")),
    ExtendedDlog(*this, GetSharedString("ExtendedDlog")),
    DlogAllDeviceInfo(*this, GetSharedString("DlogAllDeviceInfo")),
    DlogAllSegmentInfo(*this, GetSharedString("DlogAllSegmentInfo")),
    MulticolumnDlog(*this, GetSharedString("MulticolumnDlog")),
    DlogAllTestDescInfo(*this, GetSharedString("DlogAllTestDescInfo")),
    CollectTestSummaryInfo(*this, GetSharedString("CollectTestSummaryInfo")),    
    UniformDlogUnitsScaling(*this, GetSharedString("UniformDlogUnitsScaling")),    
    SumHeader(*this, GetSharedString("SumHeader")),
    SumComment(*this, GetSharedString("SumComment")),
    SummaryBySite(*this, GetSharedString("SummaryBySite")),
    InitHeader(*this, GetSharedString("InitHeader")),
    InitComment(*this, GetSharedString("InitComment")),
    TPHeader(*this, GetSharedString("TPHeader")),
    TPComment(*this, GetSharedString("TPComment")),
    LastBin(*this, GetSharedString("LastBin")),
    LastHWBin(*this, GetSharedString("LastHWBin")),
    PUTResult(*this, GetSharedString("PUTResult")),
    LoopNum(*this, GetSharedString("LoopNum")),
    Head(*this, GetSharedString("Head")),
    aio_default_file(*this, GetSharedString("aio_default_file")),
    aio_default_path(*this, GetSharedString("aio_default_path")),
    evInitTime(*this, GetSharedString("evInitTime")),
    evEndExecTime(*this, GetSharedString("evEndExecTime")),
    evIndexTime(*this, GetSharedString("evIndexTime")),
    evFirstExecTime(*this, GetSharedString("evFirstExecTime")),
    evExecTime(*this, GetSharedString("evExecTime")),
    evMinExecTime(*this, GetSharedString("evMinExecTime")),
    evTPLoadTime(*this, GetSharedString("evTPLoadTime")),
    evPatLoadTime(*this, GetSharedString("evPatLoadTime")),
    evResolveTime(*this, GetSharedString("evResolveTime")),
    evCalibrationTime(*this, GetSharedString("evCalibrationTime")),
    FaultCheck(*this, GetSharedString("FaultCheck")),
    FaultStatus(*this, GetSharedString("FaultStatus")),
    evFastBinning(*this, GetSharedString("evFastBinning")),
    TestMode(*this, GetSharedString("TestMode")),
    ProtectionCode(*this, GetSharedString("ProtectionCode")),
    LotBurnInTime(*this, GetSharedString("LotBurnInTime")),
    CommandMode(*this, GetSharedString("CommandMode")),
    FileNameRev(*this, GetSharedString("FileNameRev")),
    SystemName(*this, GetSharedString("SystemName")),
    TargetName(*this, GetSharedString("TargetName")),
    TestPhase(*this, GetSharedString("TestPhase")),
    TestTemp(*this, GetSharedString("TestTemp")),
    UserText(*this, GetSharedString("UserText")),
    PartText(*this, GetSharedString("PartText")),
    AuxDataFile(*this, GetSharedString("AuxDataFile")),
    Package(*this, GetSharedString("Package")),
    DateCode(*this, GetSharedString("DateCode")),
    TestFacility(*this, GetSharedString("TestFacility")),
    TestFloor(*this, GetSharedString("TestFloor")),
    OperFreq(*this, GetSharedString("OperFreq")),
    TestSpecName(*this, GetSharedString("TestSpecName")),
    TestSpecRev(*this, GetSharedString("TestSpecRev")),
    ActiveFlowName(*this, GetSharedString("ActiveFlowName")),
    TestSetup(*this, GetSharedString("TestSetup")),
    DesignRev(*this, GetSharedString("DesignRev")),
    EngrLotId(*this, GetSharedString("EngrLotId")),
    RomCode(*this, GetSharedString("RomCode")),
    TesterSerNum(*this, GetSharedString("TesterSerNum")),
    Supervisor(*this, GetSharedString("Supervisor")),
    DispCode(*this, GetSharedString("DispCode")),
    ExecDesc(*this, GetSharedString("ExecDesc")),
    HandlerType(*this, GetSharedString("HandlerType")),
    CardType(*this, GetSharedString("CardType")),
    CardId(*this, GetSharedString("CardId")),
    LoadBrdType(*this, GetSharedString("LoadBrdType")),
    LoadBrdId(*this, GetSharedString("LoadBrdId")),
    DIBType(*this, GetSharedString("DIBType")),
    ActiveLoadBrdName(*this, GetSharedString("ActiveLoadBrdName")),
    IfCableType(*this, GetSharedString("IfCableType")),
    IfCableId(*this, GetSharedString("IfCableId")),
    ContactorType(*this, GetSharedString("ContactorType")),
    ContactorId(*this, GetSharedString("ContactorId")),
    LaserType(*this, GetSharedString("LaserType")),
    LaserId(*this, GetSharedString("LaserId")),
    ExtEquipType(*this, GetSharedString("ExtEquipType")),
    ExtEquipId(*this, GetSharedString("ExtEquipId")),
    FabWaferId(*this, GetSharedString("FabWaferId")),
    FabWaferFrame(*this, GetSharedString("FabWaferFrame")),
    WaferMask(*this, GetSharedString("WaferMask")),
    WaferUserDesc(*this, GetSharedString("WaferUserDesc")),
    ActiveWaferMapName(*this, GetSharedString("ActiveWaferMapName")),
    ActiveBinMapName(*this, GetSharedString("ActiveBinMapName")),
    XWaferCoords(*this, GetSharedString("XWaferCoords")),
    YWaferCoords(*this, GetSharedString("YWaferCoords")),
    XOverallWaferCoords(*this, GetSharedString("XOverallWaferCoords")),
    YOverallWaferCoords(*this, GetSharedString("YOverallWaferCoords")),
    OptoolMode(*this, GetSharedString("OptoolMode")),
    IMAModule(*this, GetSharedString("IMAModule")),
    NumIMAModules(*this, GetSharedString("NumIMAModules")),
    DlogSetupTime(*this, GetSharedString("DlogSetupTime")),
    LotRetest(*this, GetSharedString("LotRetest")),
    RetestBinIds(BASE_SHMINFO),
    RetestBinNames(BASE_SHMINFO),
    ExternalResponseString(*this, GetSharedString("ExternalResponseString")),
    SharedMemorySegment(*this, GetSharedString("SharedMemorySegment"))
{
    CalMethod.FixType(EVO_Calibration::CalMethodTypeName);

    char buf[128]; // size is arbitrary
    sprintf(buf,"%s%s", 
            EV_NS(EVO_Calibration::CalMethodTypeName),
            EV_NS(EVO_Calibration::GetCalMethodName(EVO_Calibration::FOCUS)));
    CalMethod.Change(buf);
    CalMethod.SetStatusFlag(ExprStatusType(SYSTEM_DEFINED_TYPE
                                           | SYSTEM_DEFAULTED_VALUE));

    // Set all the expressions to JAM Only
    ObjName.FixType(EXPR_STRING);
    ObjName.JamString("");
    ObjName.SetParentLookupId(MONITOR_PARSE_EXPR_ID);	/* cached by EV_DlogProgInfo */

    FileName.FixType(EXPR_STRING);
    FileName.JamString("");
    FileName.SetParentLookupId(MONITOR_PARSE_EXPR_ID);	/* cached by EV_DlogProgInfo */

    PathName.FixType(EXPR_STRING);
    PathName.JamString("");

    ProgFileName.FixType(EXPR_STRING);
    ProgFileName.JamString("");
    ProgFileName.SetParentLookupId(MONITOR_PARSE_EXPR_ID);	/* cached by EV_DlogProgInfo */

    LoopNum.FixType(EXPR_INTEGER);
    LoopNum.Jam(0);

    Head.FixType(EXPR_INTEGER);
    Head.Jam(0);
    Head.SetParentLookupId(MONITOR_PARSE_EXPR_ID);	/* cached by EV_DlogProgInfo */

    Device.SetOutputExpr();
    Device.JamType(EXPR_STRING);
    Device.Change("#");
    Device.JamString("");
    Device.SetParentLookupId(MONITOR_PARSE_EXPR_ID);	/* cached by EV_DlogProgInfo */

    NextDevice.SetOutputExpr();
    NextDevice.JamType(EXPR_STRING);
    NextDevice.Change("#");
    NextDevice.JamString("");

    // LotId, sublotId are assignable system expressions
    LotId.SetOutputExpr();
    LotId.JamType(EXPR_STRING);
    LotId.Change("#");
    SetLotId("");
    LotId.SetParentLookupId(MONITOR_PARSE_EXPR_ID);	/* cached by EV_DlogProgInfo */
    
    NextLotId.SetOutputExpr();
    NextLotId.JamType(EXPR_STRING);
    NextLotId.Change("#");
    NextLotId.JamString("");

    SublotId.SetOutputExpr();
    SublotId.JamType(EXPR_STRING);
    SublotId.Change("#");
    SetSublotId("");
    SublotId.SetParentLookupId(MONITOR_PARSE_EXPR_ID);	/* cached by EV_DlogProgInfo */

    NextSublotId.SetOutputExpr();
    NextSublotId.JamType(EXPR_STRING);
    NextSublotId.Change("#");
    NextSublotId.JamString("");

    LotDesc.SetOutputExpr();
    LotDesc.JamType(EXPR_STRING);
    LotDesc.Change("#");
    LotDesc.JamString("");
    LotDesc.SetParentLookupId(MONITOR_PARSE_EXPR_ID);	/* cached by EV_DlogProgInfo */

    // Create Enum Type for lost status test
    int index = ev_EnumTypeLookup ("EV_LOT_TEST:");
    if (index < 0) {
        index = ev_EnumCreateType ("EV_LOT_TEST:", 3, (ev_ExprEnumType)SystemDefined);
	ev_EnumAddElement (index, "EV_NEW_TEST", 0);
	ev_EnumAddElement (index, "EV_RETEST", 1);
	ev_EnumAddElement (index, "EV_UNKNOWN_TEST", 2);
    }

    // Create Enum Type for lost status burn
    index = ev_EnumTypeLookup ("EV_LOT_BURN:");
    if (index < 0) {
        index = ev_EnumCreateType ("EV_LOT_BURN:", 3, (ev_ExprEnumType)SystemDefined);
	ev_EnumAddElement (index, "EV_PRE_BURN", 0);
	ev_EnumAddElement (index, "EV_POST_BURN", 1);
	ev_EnumAddElement (index, "EV_UNKNOWN_BURN", 2);
    }

    // Create Enum Type for dlog file frequency
    index = ev_EnumTypeLookup ("DlogFreq:");
    if (index < 0) {
        index = ev_EnumCreateType ("DlogFreq:", 5, (ev_ExprEnumType)SystemDefined);
	for (int j = 0; j < 5; j++)
	  {
	    ev_EnumAddElement (index, EV_Name_Trigger_Freq (DLOG_FREQ (j)), j);
	  }
    }

    LotStatusTest.FixType(ExprType(EXPR_STRING));
    LotStatusTest.Jam(OrigLotStatusTestStrs[0].jam_value);

    LotStatusBurn.FixType(ExprType("EV_LOT_BURN:"));
    LotStatusBurn.Jam(EV_PRE_BURN);
    LotStatusBurn.SetParentLookupId(MONITOR_PARSE_EXPR_ID);	/* cached by EV_DlogProgInfo */

    LotStartTime.FixType(EXPR_STRING);
    LotStartTime.JamString("");
    LotStartTime.SetParentLookupId(MONITOR_PARSE_EXPR_ID);	/* cached by EV_DlogProgInfo */
    
    ProdId.SetOutputExpr();
    ProdId.JamType(EXPR_STRING);
    ProdId.Change("#");
    ProdId.JamString("");
    ProdId.SetParentLookupId(MONITOR_PARSE_EXPR_ID);	/* cached by EV_DlogProgInfo */

    NextProdId.SetOutputExpr();
    NextProdId.JamType(EXPR_STRING);
    NextProdId.Change("#");
    NextProdId.JamString("");

    FabId.SetOutputExpr();
    FabId.JamType(EXPR_STRING);
    FabId.Change("#");
    FabId.JamString("");
    FabId.SetParentLookupId(MONITOR_PARSE_EXPR_ID);	/* cached by EV_DlogProgInfo */

    NextFabId.SetOutputExpr();
    NextFabId.JamType(EXPR_STRING);
    NextFabId.Change("#");
    NextFabId.JamString("");

    WaferId.SetOutputExpr();
    WaferId.JamType(EXPR_STRING);
    WaferId.Change("#");
    WaferId.JamString("");
    WaferId.SetParentLookupId(MONITOR_PARSE_EXPR_ID);	/* cached by EV_DlogProgInfo */

    NextWaferId.SetOutputExpr();
    NextWaferId.JamType(EXPR_STRING);
    NextWaferId.Change("#");
    NextWaferId.JamString("");

    PHID.SetOutputExpr();
    PHID.JamType(EXPR_STRING);
    PHID.Change("#");
    PHID.JamString("");
    PHID.SetParentLookupId(MONITOR_PARSE_EXPR_ID);	/* cached by EV_DlogProgInfo */

    NextPHID.SetOutputExpr();
    NextPHID.JamType(EXPR_STRING);
    NextPHID.Change("#");
    NextPHID.JamString("");

	struct passwd pw;
	struct passwd *pwResult;
	const long getpwSize = sysconf(_SC_GETPW_R_SIZE_MAX);
	char pwBuffer[getpwSize];
	getpwuid_r(getuid(), &pw, pwBuffer, getpwSize, &pwResult);
    User.FixType(EXPR_STRING);
    User.JamString((pwResult && pwResult->pw_name) ? pwResult->pw_name : "USER");
    User.SetParentLookupId(MONITOR_PARSE_EXPR_ID);	/* cached by EV_DlogProgInfo */
//    free( (char *)pw ); RST 990416, pw is not malloced.

    OptoolMode.SetOutputExpr();
    OptoolMode.JamType(EXPR_INTEGER); // initialized in envif_init.cxx

    Operator.SetOutputExpr();
    Operator.JamType(EXPR_STRING);
    Operator.Change("#");
    SetOperator("");
    Operator.SetParentLookupId(MONITOR_PARSE_EXPR_ID);	/* cached by EV_DlogProgInfo */

    Shift.SetOutputExpr();
    Shift.JamType(EXPR_STRING);
    Shift.Change("#");
    Shift.JamString("");
    Shift.SetParentLookupId(MONITOR_PARSE_EXPR_ID);	/* cached by EV_DlogProgInfo */

    TsName.FixType(EXPR_STRING);
    TsName.JamString("");
    TsName.SetParentLookupId(MONITOR_PARSE_EXPR_ID);	/* cached by EV_DlogProgInfo */

    TcName.FixType(EXPR_STRING);
    TcName.JamString("");
    TcName.SetParentLookupId(MONITOR_PARSE_EXPR_ID);	/* cached by EV_DlogProgInfo */


    TesterType.SetOutputExpr();
    TesterType.JamType(EXPR_STRING);
    TesterType.Change("#");
    TesterType.SetParentLookupId(MONITOR_PARSE_EXPR_ID);	/* cached by EV_DlogProgInfo */

    LoadTime.FixType(EXPR_STRING);
    LoadTime.JamString("");
    LoadTime.SetParentLookupId(MONITOR_PARSE_EXPR_ID);	/* cached by EV_DlogProgInfo */

    ParamCheck.SetOutputExpr();
    ParamCheck.JamType(EXPR_REAL);
    ParamCheck.Change("#");
    ParamCheck.Jam(PARAM_FORCE_ON);

    CheckSpecsOnFlownode.FixType(EXPR_BOOLEAN);
    CheckSpecsOnFlownode.Jam(FALSE);

    DlgHeader.SetOutputExpr();
    DlgHeader.JamType(EXPR_STRING);
    DlgHeader.Change("#");
    DlgHeader.JamString("");
    DlgHeader.SetParentLookupId(MONITOR_PARSE_EXPR_ID);	/* cached by EV_DlogProgInfo */


    DlgComment.SetOutputExpr();
    DlgComment.JamType(EXPR_STRING);
    DlgComment.Change("#");
    DlgComment.JamString("");
    DlgComment.SetParentLookupId(MONITOR_PARSE_EXPR_ID);	/* cached by EV_DlogProgInfo */

    SumHeader.SetOutputExpr();
    SumHeader.JamType(EXPR_STRING);
    SumHeader.Change("#");
    SumHeader.JamString("");
    SumHeader.SetParentLookupId(MONITOR_PARSE_EXPR_ID);	/* cached by EV_DlogProgInfo */

    SumComment.SetOutputExpr();
    SumComment.JamType(EXPR_STRING);
    SumComment.Change("#");
    SumComment.JamString("");
    SumComment.SetParentLookupId(MONITOR_PARSE_EXPR_ID);	/* cached by EV_DlogProgInfo */

    InitHeader.SetOutputExpr();
    InitHeader.JamType(EXPR_STRING);
    InitHeader.Change("#");
    InitHeader.JamString("");

    InitComment.SetOutputExpr();
    InitComment.JamType(EXPR_STRING);
    InitComment.Change("#");
    InitComment.JamString("");

    TPHeader.SetOutputExpr();
    TPHeader.JamType(EXPR_STRING);
    TPHeader.Change("#");
    TPHeader.JamString("");

    TPComment.SetOutputExpr();
    TPComment.JamType(EXPR_STRING);
    TPComment.Change("#");
    TPComment.JamString("");


    OperatorTm.FixType(EXPR_STRING);
    OperatorTm.JamString("");

    LastBin.FixType(EXPR_INTEGER);
    LastBin.Jam(-1);
    LastHWBin.FixType(EXPR_INTEGER);
    LastHWBin.Jam(-1);

    PUTResult.FixType(EXPR_STRING);
    PUTResult.Jam("");

    evInitTime.FixType("s");
    evInitTime.Jam(0.0);

    evEndExecTime.FixType("s");
    evEndExecTime.Jam(0.0);

    evIndexTime.FixType("s");
    evIndexTime.Jam(0.0);

    evExecTime.FixType("s");
    evExecTime.Jam(0.0);

    evMinExecTime.FixType("s");
    evMinExecTime.Jam(0.0);

    evFirstExecTime.FixType("s");
    evFirstExecTime.Jam(0.0);

    evPatLoadTime.FixType("s");
    evPatLoadTime.Jam(0.0);

    evResolveTime.FixType("s");
    evResolveTime.Jam(0.0);

    evCalibrationTime.FixType("s");
    evCalibrationTime.Jam(0.0);

    evTPLoadTime.FixType("s");
    evTPLoadTime.Jam(0.0);

    aio_default_file.SetOutputExpr();
    aio_default_file.JamType(EXPR_STRING);
    aio_default_file.Change("#");
    aio_default_file.JamString("");

    aio_default_path.SetOutputExpr();
    aio_default_path.JamType(EXPR_STRING);
    aio_default_path.Change("#");
    aio_default_path.JamString("");

    LotRetest.FixType(EXPR_BOOLEAN);
    LotRetest.Jam(FALSE);

    // diana, 2/1/02, LTXun19795 - name all of these so that users
    // can access them. I tried to use ev_ArrayOfExpr, but that would
    // have required new cadence set_expr/get_expr APIs plus even the
    // envision API to set elements in an ev_ArrayOfExpr does not exist.
    // I had to make the first three output expressions because only output
    // expressions can be set from the cadence set_expr API. The last one
    // is an enum and there's no cadence API for setting those so I'm not
    // making that one an output expression.
    // Also, I would have liked to have done all of these arrays in
    // one loop, but when displayed in ExpressionTool, I want all of
    // the names that correspond to the same array to be consequtive,
    // and ExpressionTool displays them in the order they are in the
    // expression table.
    char exprName[20];
    int i = 0;
    for(i=0 ; i<10 ; i++)
      {
	DlgSamplingSize[i].SetOutputExpr();
        DlgSamplingSize[i].JamType(EXPR_INTEGER);
	DlgSamplingSize[i].Change("#");
	DlgSamplingSize[i].Jam(1);
        DlgSamplingSize[i].SetBasePointer(*this);
	sprintf(exprName, "%s%d", "DlgSamplingSize", i);
	DlgSamplingSize[i].SetAlias(GetSharedString(exprName));
      }	
    for(i=0 ; i<10 ; i++)
      {
	TestIdFilter[i].SetOutputExpr();
        TestIdFilter[i].JamType(EXPR_STRING);
	TestIdFilter[i].Change("#");
	TestIdFilter[i].JamString("");
	sprintf(exprName, "%s%d", "TestIdFilter", i);
	TestIdFilter[i].SetBasePointer(*this);
	TestIdFilter[i].SetAlias(GetSharedString(exprName));
      }	
    for(i=0 ; i<10 ; i++)
      {
	FileDestination[i].SetOutputExpr();
        FileDestination[i].JamType(EXPR_STRING);
	FileDestination[i].Change("#");
	FileDestination[i].JamString("");	
	sprintf(exprName, "%s%d", "FileDestination", i);
	FileDestination[i].SetBasePointer(*this);
	FileDestination[i].SetAlias(GetSharedString(exprName));
      }	
    for(i=0 ; i<10 ; i++)
      {
	DlogType[i].SetOutputExpr();
        DlogType[i].JamType(EXPR_STRING);
	DlogType[i].Change("#");
	DlogType[i].JamString("");	
	sprintf(exprName, "%s%d", "DlogType", i);
	DlogType[i].SetBasePointer(*this);
	DlogType[i].SetAlias(GetSharedString(exprName));
      }	
    for(i=0 ; i<10 ; i++)
      {
	DlgFileFreq[i].Change("DlogFreq:Lot");
	sprintf(exprName, "%s%d", "DlgFileFreq", i);
	DlgFileFreq[i].SetBasePointer(*this);
	DlgFileFreq[i].SetAlias(GetSharedString(exprName));
      }
    for(i=0 ; i<EVX_MAX_HWBIN_SIZE ; i++)
      {
	HWBinName[i].SetOutputExpr();
        HWBinName[i].JamType(EXPR_STRING);
	HWBinName[i].Change("#");
	HWBinName[i].JamString("");	
	sprintf(exprName, "%s%d", "HWBinName", i);
	HWBinName[i].SetBasePointer(*this);
	HWBinName[i].SetAlias(GetSharedString(exprName));
      }	

    DlgFuncFails.SetOutputExpr();
    DlgFuncFails.JamType(EXPR_INTEGER);
    DlgFuncFails.Change("#");
    DlgFuncFails.Jam(1);

    DlgScanFails.SetOutputExpr();
    DlgScanFails.JamType(EXPR_INTEGER);
    DlgScanFails.Change("#");
    DlgScanFails.Jam(1);

    DefaultDlogBefore.FixType(EXPR_INTEGER);
    DefaultDlogBefore.Jam(0);

    ExtendedDlog.FixType(EXPR_BOOLEAN);
    ExtendedDlog.Jam(FALSE);
    ExtendedDlog.SetParentLookupId(MONITOR_PARSE_EXPR_ID);	/* cached by EV_DlogProgInfo */

    DlogAllDeviceInfo.FixType(EXPR_BOOLEAN);
    DlogAllDeviceInfo.Jam(FALSE);  

    DlogAllSegmentInfo.FixType(EXPR_BOOLEAN);
    DlogAllSegmentInfo.Jam(FALSE);  
    DlogAllSegmentInfo.SetParentLookupId(MONITOR_PARSE_EXPR_ID);	/* cached by EV_DlogProgInfo */

    MulticolumnDlog.FixType(EXPR_BOOLEAN);
    MulticolumnDlog.Jam(FALSE);
    MulticolumnDlog.SetParentLookupId(MONITOR_PARSE_EXPR_ID);	/* cached by EV_DlogProgInfo */

    DlogAllTestDescInfo.FixType(EXPR_BOOLEAN);
    DlogAllTestDescInfo.Jam(FALSE);

    CollectTestSummaryInfo.FixType(EXPR_BOOLEAN);
    CollectTestSummaryInfo.Jam(TRUE);  

    UniformDlogUnitsScaling.FixType(EXPR_BOOLEAN);
    UniformDlogUnitsScaling.Jam(FALSE);
    UniformDlogUnitsScaling.SetParentLookupId(MONITOR_PARSE_EXPR_ID);	/* cached by EV_DlogProgInfo */
    
    DefaultDlogMode.FixType(EXPR_BOOLEAN);
    DefaultDlogMode.Jam(FALSE);

    DlogSetupTime.FixType(EXPR_STRING);
    DlogSetupTime.JamString("");

    SummaryBySite.SetOutputExpr();
    SummaryBySite.JamType(EXPR_BOOLEAN);
    SummaryBySite.Change("#");
    SummaryBySite.Jam(FALSE);

    FaultCheck.JamType(EXPR_BOOLEAN);
    FaultCheck.Jam(FALSE);

    // Initialize FaultStatus
    FaultStatus.SetOutputExpr();
    FaultStatus.SetRunTimeVariant();
    FaultStatus.JamType(EXPR_INTEGER);
    FaultStatus.Jam(0);
    
    // Initialize multi site system variables
    BeforeFailCount.SetOutputExpr();
    BeforeFailCount.SetStatusFlag(VOLATILE_EXPR);
    BeforeFailCount.JamType(EXPR_INTEGER);
    BeforeFailCount.Change("#");

    AfterFailCount.SetOutputExpr();
    AfterFailCount.SetStatusFlag(VOLATILE_EXPR);
    AfterFailCount.JamType(EXPR_INTEGER);
    AfterFailCount.Change("#");

    UpdateFinal.SetOutputExpr();
    UpdateFinal.SetStatusFlag(VOLATILE_EXPR);
    UpdateFinal.JamType(EXPR_BOOLEAN);
    UpdateFinal.Change("#");

    ClearPartial.SetOutputExpr();
    ClearPartial.SetStatusFlag(VOLATILE_EXPR);
    ClearPartial.JamType(EXPR_BOOLEAN);
    ClearPartial.Change("#");

    ClearFinal.SetOutputExpr();
    ClearFinal.SetStatusFlag(VOLATILE_EXPR);
    ClearFinal.JamType(EXPR_BOOLEAN);
    ClearFinal.Change("#");

    TotalPass.FixType(EXPR_INTEGER);
    TotalPass.SetStatusFlag(VOLATILE_EXPR);
    TotalPassAllSites.FixType(EXPR_INTEGER);
    TotalPassAllSites.SetStatusFlag(VOLATILE_EXPR);

    TotalFail.FixType(EXPR_INTEGER);
    TotalFail.SetStatusFlag(VOLATILE_EXPR);
    TotalFailAllSites.FixType(EXPR_INTEGER);
    TotalFailAllSites.SetStatusFlag(VOLATILE_EXPR);

    TotalPassFinal.FixType(EXPR_INTEGER);
    TotalPassFinal.SetStatusFlag(VOLATILE_EXPR);
    TotalPassFinalAllSites.FixType(EXPR_INTEGER);
    TotalPassFinalAllSites.SetStatusFlag(VOLATILE_EXPR);

    TotalFailFinal.FixType(EXPR_INTEGER);
    TotalFailFinal.SetStatusFlag(VOLATILE_EXPR);
    TotalFailFinalAllSites.FixType(EXPR_INTEGER);
    TotalFailFinalAllSites.SetStatusFlag(VOLATILE_EXPR);

    FirstSerial.SetOutputExpr();
    FirstSerial.JamType(EXPR_INTEGER);
    FirstSerial.Change("#");

    CurSiteSerial.SetOutputExpr();
    CurSiteSerial.JamType(EXPR_INTEGER);
    CurSiteSerial.Change("#");

    NextSerial.SetOutputExpr();
    NextSerial.JamType(EXPR_INTEGER);
    NextSerial.Change("#");

    NextSerialZeroSite.SetOutputExpr();
    NextSerialZeroSite.JamType(EXPR_INTEGER);
    NextSerialZeroSite.Change("#");

    // Initialize multisite variables
    BeforeFailCount.Jam(0);
    AfterFailCount.Jam(0);
    UpdateFinal.Jam(TRUE);
    ClearPartial.Jam(TRUE);
    ClearFinal.Jam(TRUE);
    TotalPass.Jam(0);
    TotalPassAllSites.Jam(0);
    TotalFail.Jam(0);
    TotalFailAllSites.Jam(0);
    TotalPassFinal.Jam(0);
    TotalPassFinalAllSites.Jam(0);
    TotalFailFinal.Jam(0);
    TotalFailFinalAllSites.Jam(0);
    FirstSerial.Jam(1);
    NextSerial.Jam(1);
    NextSerialZeroSite.Jam(1);
    CurSiteSerial.Jam(0);

    evFastBinning.SetOutputExpr();
    evFastBinning.JamType(EXPR_BOOLEAN);
    evFastBinning.Jam(FALSE);

    //additonal stdf variables
    // diana, SPR137953 - these variables did not have their JamType set so they
    // don't know their type until someone jams their first value. To fix unknown
    // type issues at load time, set the JamType and do a Change so they parse.
    TestMode.SetOutputExpr();
    TestMode.JamType(EXPR_STRING);
    TestMode.Change("#");

    ProtectionCode.SetOutputExpr();
    ProtectionCode.JamType(EXPR_STRING);
    ProtectionCode.Change("#");

    LotBurnInTime.SetOutputExpr();
    LotBurnInTime.JamType(EXPR_INTEGER);
    LotBurnInTime.Change("#");

    CommandMode.SetOutputExpr();
    CommandMode.JamType(EXPR_STRING);
    CommandMode.Change("#");

    FileNameRev.SetOutputExpr();
    FileNameRev.JamType(EXPR_STRING);
    FileNameRev.Change("#");

    SystemName.SetOutputExpr();
    SystemName.Jam("'Unison'");
    TargetName.SetOutputExpr();
    const char *targ_name = ev_GetTargetName();
    if (targ_name != NULL) {
	const char *str = strstr(targ_name, ":");
	char buff[8192];
        sprintf(buff, "'%s'", (str != NULL) ? ++str : targ_name);
	TargetName.Jam(buff);
    }

    TestPhase.SetOutputExpr();
    TestPhase.JamType(EXPR_STRING);
    TestPhase.Change("#");

    TestTemp.SetOutputExpr();
    TestTemp.JamType(EXPR_STRING);
    TestTemp.Change("#");

    UserText.SetOutputExpr();
    UserText.JamType(EXPR_STRING);
    UserText.Change("#");

    PartText.SetOutputExpr();
    PartText.JamType(EXPR_STRING);
    PartText.Change("#");
    PartText.JamString(" ");

    AuxDataFile.SetOutputExpr();
    AuxDataFile.JamType(EXPR_STRING);
    AuxDataFile.Change("#");

    Package.SetOutputExpr();
    Package.JamType(EXPR_STRING);
    Package.Change("#");

    DateCode.SetOutputExpr();
    DateCode.JamType(EXPR_STRING);
    DateCode.Change("#");

    TestFacility.SetOutputExpr();
    TestFacility.JamType(EXPR_STRING);
    TestFacility.Change("#");

    TestFloor.SetOutputExpr();
    TestFloor.JamType(EXPR_STRING);
    TestFloor.Change("#");

    OperFreq.SetOutputExpr();
    OperFreq.JamType(EXPR_STRING);
    OperFreq.Change("#");

    TestSpecName.SetOutputExpr();
    TestSpecName.JamType(EXPR_STRING);
    TestSpecName.Change("#");

    TestSpecRev.SetOutputExpr();
    TestSpecRev.JamType(EXPR_STRING);
    TestSpecRev.Change("#");

    ActiveFlowName.SetOutputExpr();
    ActiveFlowName.JamType(EXPR_STRING);
    ActiveFlowName.Change("#");
    ActiveFlowName.SetParentLookupId(MONITOR_PARSE_EXPR_ID);	/* cached by EV_DlogProgInfo */

    TestSetup.SetOutputExpr();
    TestSetup.JamType(EXPR_STRING);
    TestSetup.Change("#");

    DesignRev.SetOutputExpr();
    DesignRev.JamType(EXPR_STRING);
    DesignRev.Change("#");

    EngrLotId.SetOutputExpr();
    EngrLotId.JamType(EXPR_STRING);
    EngrLotId.Change("#");

    RomCode.SetOutputExpr();
    RomCode.JamType(EXPR_STRING);
    RomCode.Change("#");

    TesterSerNum.SetOutputExpr();
    TesterSerNum.JamType(EXPR_STRING);
    TesterSerNum.Change("#");

    Supervisor.SetOutputExpr();
    Supervisor.JamType(EXPR_STRING);
    Supervisor.Change("#");

    DispCode.SetOutputExpr();
    DispCode.JamType(EXPR_STRING);
    DispCode.Change("#");

    ExecDesc.SetOutputExpr();
    ExecDesc.JamType(EXPR_STRING);
    ExecDesc.Change("#");

    HandlerType.SetOutputExpr();
    HandlerType.JamType(EXPR_STRING);
    HandlerType.Change("#");
    HandlerType.SetParentLookupId(MONITOR_PARSE_EXPR_ID);	/* cached by EV_DlogProgInfo */

    CardType.SetOutputExpr();
    CardType.JamType(EXPR_STRING);
    CardType.Change("#");

    CardId.SetOutputExpr();
    CardId.JamType(EXPR_STRING);
    CardId.Change("#");

    LoadBrdType.SetOutputExpr();
    LoadBrdType.JamType(EXPR_STRING);
    LoadBrdType.Change("#");

    LoadBrdId.SetOutputExpr();
    LoadBrdId.JamType(EXPR_STRING);
    LoadBrdId.Change("#");

    DIBType.SetOutputExpr();
    DIBType.JamType(EXPR_STRING);
    DIBType.Change("#");

    ActiveLoadBrdName.SetOutputExpr();
    ActiveLoadBrdName.JamType(EXPR_STRING);
    ActiveLoadBrdName.Change("#");
    ActiveLoadBrdName.SetParentLookupId(MONITOR_PARSE_EXPR_ID);	/* cached by EV_DlogProgInfo */

    IfCableType.SetOutputExpr();
    IfCableType.JamType(EXPR_STRING);
    IfCableType.Change("#");

    IfCableId.SetOutputExpr();
    IfCableId.JamType(EXPR_STRING);
    IfCableId.Change("#");

    ContactorType.SetOutputExpr();
    ContactorType.JamType(EXPR_STRING);
    ContactorType.Change("#");

    ContactorId.SetOutputExpr();
    ContactorId.JamType(EXPR_STRING);
    ContactorId.Change("#");

    LaserType.SetOutputExpr();
    LaserType.JamType(EXPR_STRING);
    LaserType.Change("#");

    LaserId.SetOutputExpr();
    LaserId.JamType(EXPR_STRING);
    LaserId.Change("#");

    ExtEquipType.SetOutputExpr();
    ExtEquipType.JamType(EXPR_STRING);
    ExtEquipType.Change("#");

    ExtEquipId.SetOutputExpr();
    ExtEquipId.JamType(EXPR_STRING);
    ExtEquipId.Change("#");

    FabWaferId.SetOutputExpr();
    FabWaferId.JamType(EXPR_STRING);
    FabWaferId.Change("#");

    FabWaferFrame.SetOutputExpr();
    FabWaferFrame.JamType(EXPR_STRING);
    FabWaferFrame.Change("#");

    WaferMask.SetOutputExpr();
    WaferMask.JamType(EXPR_STRING);
    WaferMask.Change("#");

    WaferUserDesc.SetOutputExpr();
    WaferUserDesc.JamType(EXPR_STRING);
    WaferUserDesc.Change("#");

    ActiveWaferMapName.SetOutputExpr();
    ActiveWaferMapName.JamType(EXPR_STRING);
    ActiveWaferMapName.Change("#");

    ActiveBinMapName.SetOutputExpr();

    // X/Y Wafer Coord expressions used in the wafer tool and output in STDF
    // Default to -32768 which implies there is no value yet
    XWaferCoords.SetOutputExpr();
    XWaferCoords.JamType(EXPR_INTEGER);
    XWaferCoords.Jam(ev_NoWaferCoord);
    YWaferCoords.SetOutputExpr();
    YWaferCoords.JamType(EXPR_INTEGER);
    YWaferCoords.Jam(ev_NoWaferCoord);
    XOverallWaferCoords.SetOutputExpr();
    XOverallWaferCoords.JamType(EXPR_INTEGER);
    XOverallWaferCoords.Jam(ev_NoWaferCoord);
    YOverallWaferCoords.SetOutputExpr();
    YOverallWaferCoords.JamType(EXPR_INTEGER);
    YOverallWaferCoords.Jam(ev_NoWaferCoord);

    ExternalResponseString.SetOutputExpr();
    ExternalResponseString.JamType(EXPR_STRING);
    ExternalResponseString.Change("#");
    ExternalResponseString.JamString("");

    // MIMA variables
    IMAModule.JamType(EXPR_STRING);
    IMAModule.JamString("");
    if (tr_sp -> getInstanceIndex() >= 0) {
	char xbuff[16];
	sprintf(xbuff, "Mod%d", tr_sp -> getInstanceIndex());
	IMAModule.JamString(xbuff);
    }
    NumIMAModules.JamType(EXPR_INTEGER);
    NumIMAModules.Jam((tr_sp -> getInstanceIndex() < 0) ? 0 : tr_sp -> getInstanceCount());

    // Initialize SharedMemorySegment
    SharedMemorySegment.SetOutputExpr();
    SharedMemorySegment.JamType(EXPR_INTEGER);
    SharedMemorySegment.Jam(tr_sp->tcid);

     // Don't do this for ObjectProcessor
    // Added save function to TestProgData which will save the test prog
    //  SetReserved();
}

EVO_TestProgData::
~EVO_TestProgData()
{
}

const char* EVO_TestProgData::
GetCalMethod(ev_ExprDisplayMode mode) const
{
    return CalMethod.DisplayCell(mode);
}

void EVO_TestProgData::
SetCalMethod(const char* method)
{
    CalMethod.Change(method);
}

boolean EVO_TestProgData::
StandardCalOnly() const
{
    return boolean(CalMethod.GetIntValue() == EVO_Calibration::STANDARD);
}

void EVO_TestProgData::
SetFastBinning(boolean val)
{
    evFastBinning.Jam(val);
}

boolean EVO_TestProgData::
GetFastBinning() const
{
    return (evFastBinning.GetValue() != 0.0 ? TRUE : FALSE);
}

const EVO_TestProgData* EVO_TestProgData::
GetTestProgData()
{
    if (TestProgData == NULL)
    {
        TestProgData = (EVO_TestProgData*)TR_FindSymbol(TestProgDataName,
                                                        EV_TEST_PROG);
        EV_ASSERT1(TestProgData != NULL,
                   "Can't find %s in the symbol table",
                   TestProgDataName);
    }
    return TestProgData;
}

// Local Variables:
// mode: c++
// End:


const char *EVO_TestProgData::
GetFileName()
{
    const char *file_name = FileName.GetValue(NATURAL_FORMAT);

    if ((file_name != NULL) && (strcmp(file_name, "")))
        return file_name;

    return NULL;
}


const char *EVO_TestProgData::
GetPathName()
{
    return PathName.GetValue(NATURAL_FORMAT);
}


const char *EVO_TestProgData::
GetProgFileName()
{
    return ProgFileName.GetValue(NATURAL_FORMAT);
}



// Store file name in symbol table.  Parse path from file name, if any, and store path
// in symbol table also.

void EVO_TestProgData::SetFileName(const char *fileName) {
char  s[2048];
const char* p;
char* q;
char* r;
int   i;

  if (fileName) {
    
    for (p = fileName; *p && *p <= ' '; ) p++;              // Skip leading blanks, etc.

    for (i = 0, q = s, r = 0; *p && i < sizeof(s); i++, q++) 
                                                       {*q = *p++;    if (*q == '/') r = q;}
    if (i >= sizeof(s)) q--; *q = 0;

    if (r) {*r = 0; PathName.JamString(s);   ProgFileName.JamString(r+1);}
    else   {        PathName.JamString("."); ProgFileName.JamString(s);}
    }

  FileName.JamString(fileName);
  }


const char *EVO_TestProgData::
GetProgName()
{
    const char *prog_name = ObjName.GetValue(NATURAL_FORMAT);
 
    if ((prog_name != NULL) && (strcmp(prog_name, "")))
        return prog_name;

    return NULL;
}

void EVO_TestProgData::
SetProgName(const char *name)
{
    //    tr_check_shm_sem_c tp_check(__FILE__,__LINE__);
    if (EV_CheckNameSyntax(name))
    {
        stgcore::CommUtils::CrashHandler::getInstance()->setApplicationName(name);
        // Foll will not allow the TestProgName to be same as in the symbol table.
        // 06/16/97  to 06/26/97 RHJ
        BaseSymbol *bb = TR_FindSymbol (name);
	if (bb == NULL)
	    ObjName.JamString(name);
	else
	    if (bb -> GetType () != EV_NULL_SYMBOL)
	    {
	        tr_error_handler(CONTINUE, SYMBOL_TABLE, TR, "OBJEXIST", 0,
				 __FILE__, __LINE__, EV_NS(name), "TestProg", EV_NS(name),
				 EV_NS(ev_GetTypeStr (bb->GetType ())));

		TR_DEBUG1 (SYMBOL_TABLE, BIT_8, FALSE,
			   "In SetProgName, inserted by RHJ  this name =%s", name);
	    }
    }
}

const char * EVO_TestProgData::
GetDevice()
{
    const char *device = Device.GetValue(NATURAL_FORMAT);
 
    if ((device != NULL) && (strcmp(device, "")))
        return device;

    return NULL;
}

void EVO_TestProgData::
SetDevice(const char* dev)
{
    Device.SetNeedsParse();
    Device.JamString(dev);
}
const char* EVO_TestProgData::                
GetLotId()
{
    const char *lotid = LotId.GetValue(NATURAL_FORMAT);
 
    if ((lotid != NULL) && (strcmp(lotid, "")))
        return lotid;

    return NULL;
}

void  EVO_TestProgData::     
SetLotId(const char *lotid)
{
    LotId.SetNeedsParse();
    LotId.JamString(lotid);
}

const char* EVO_TestProgData::
GetNextLotId()
{
    const char *nextlotid = NextLotId.GetValue(NATURAL_FORMAT);
 
    if ((nextlotid != NULL) && (strcmp(nextlotid, "")))
        return nextlotid;

    return NULL;
} // end GetNextLotId ...

void EVO_TestProgData::
SetNextLotId(const char *lotid)
{
    NextLotId.JamString(lotid);
} // end SetNextLotId ...

void EVO_TestProgData::
UpdateLotId()
{
    SetLotId(GetNextLotId());
} // end UpdateLotId ...

const char*  EVO_TestProgData::               
GetSublotId()
{
    const char *sublotid = SublotId.GetValue(NATURAL_FORMAT);
 
    if ((sublotid != NULL) && (strcmp(sublotid, "")))
        return sublotid;

    return NULL;
}

void EVO_TestProgData::                 
SetSublotId(const char *sublotid)
{
    SublotId.SetNeedsParse();
    SublotId.JamString(sublotid);
}

const char*  EVO_TestProgData::               
GetNextSublotId()
{
    const char *sublotid = NextSublotId.GetValue(NATURAL_FORMAT);
 
    if ((sublotid != NULL) && (strcmp(sublotid, "")))
        return sublotid;

    return NULL;
}

void EVO_TestProgData::                 
SetNextSublotId(const char *sublotid)
{
    NextSublotId.JamString(sublotid);
}
const char * EVO_TestProgData::               
GetLotDesc()
{
    const char *desc = LotDesc.GetValue(NATURAL_FORMAT);
 
    if ((desc != NULL) && (strcmp(desc, "")))
        return desc;

    return NULL;
}

void EVO_TestProgData::                 
SetLotDesc(const char * desc)
{
    LotDesc.JamString(desc);
}

static int GetOrigLotStatusIndex(const char *str)
{
    static const int OrigLotStatusTestSize = EV_DIM(OrigLotStatusTestStrs) - 1;
    if ((str != NULL) and (*str != '\0'))
        for (int ii = 0; ii < OrigLotStatusTestSize; ii++)
            if (strcmp(str, OrigLotStatusTestStrs[ii].string) == 0)
                return ii;
    return OrigLotStatusTestSize;
}

const char *EVO_TestProgData::               
GetLotStatusTest()
{
    const char *lot_status_test = LotStatusTest.GetValue(NATURAL_FORMAT);
    if ((lot_status_test != NULL) && (*lot_status_test != '\0'))
        return lot_status_test;
    return OrigLotStatusTestStrs[EV_DIM(OrigLotStatusTestStrs) - 1].string;
}

void EVO_TestProgData::                 
SetLotStatusTest(const char *str)
{
    std::string estr;
    if ((str != NULL) && (*str != '\0')) {
        estr = "'";
        estr += str;
        estr += "'";
    }
    else
        estr = OrigLotStatusTestStrs[EV_DIM(OrigLotStatusTestStrs) - 1].jam_value;
    LotStatusTest.Jam(estr.c_str());
}

EV_LOT_BURN EVO_TestProgData::               
GetLotStatusBurn()
{
    return (EV_LOT_BURN)LotStatusBurn.GetValue();
}

void EVO_TestProgData::
SetLotStatusBurn(int burn)
{
    LotStatusBurn.Jam(burn);
}

struct EV_LOTSTATUS EVO_TestProgData::
GetLotStatus ()
{
    struct EV_LOTSTATUS st;
    
    st.test = EV_LOT_TEST(GetOrigLotStatusIndex(this -> GetLotStatusTest()));
    st.burn = GetLotStatusBurn();

    return st;
}

void EVO_TestProgData::
SetLotStatus (struct EV_LOTSTATUS st)
{
    if ((st.test >= 0) and (st.test < EV_DIM(OrigLotStatusTestStrs)))
        SetLotStatusTest(OrigLotStatusTestStrs[st.test].string);
    SetLotStatusBurn(st.burn);
}

const char* EVO_TestProgData::                
GetProdId()
{
    const char *prodid = ProdId.GetValue(NATURAL_FORMAT);
 
    if ((prodid != NULL) && (strcmp(prodid, "")))
        return prodid;

    return NULL;
}

void EVO_TestProgData::                 
SetProdId(const char *prodid)
{
    ProdId.SetNeedsParse();
    ProdId.JamString(prodid);
}

const char* EVO_TestProgData::                
GetFabId()
{
    const char *fabid = FabId.GetValue(NATURAL_FORMAT);
 
    if ((fabid != NULL) && (strcmp(fabid, "")))
        return fabid;

    return NULL;
}

void  EVO_TestProgData::                 
SetFabId(const char *fabid)
{
    FabId.SetNeedsParse();
    FabId.JamString(fabid);
}

const char* EVO_TestProgData::                
GetNextFabId()
{
    const char *fabid = NextFabId.GetValue(NATURAL_FORMAT);
 
    if ((fabid != NULL) && (strcmp(fabid, "")))
        return fabid;

    return NULL;
}

void  EVO_TestProgData::                 
SetNextFabId(const char *fabid)
{
    NextFabId.JamString(fabid);
}
const char*  EVO_TestProgData::                
GetWaferId()
{
    const char *waferid = WaferId.GetValue(NATURAL_FORMAT);

    if ((waferid != NULL) && (strcmp(waferid, "")))
        return waferid;

    return NULL;
}

void  EVO_TestProgData::                 
SetWaferId(const char *waferid)
{
    WaferId.SetNeedsParse();
    WaferId.JamString(waferid);
}

const char*  EVO_TestProgData::                
GetNextWaferId()
{
    const char *waferid = NextWaferId.GetValue(NATURAL_FORMAT);

    if ((waferid != NULL) && (strcmp(waferid, "")))
        return waferid;

    return NULL;
}

void  EVO_TestProgData::                 
SetNextWaferId(const char *waferid)
{
    NextWaferId.JamString(waferid);
}

void EVO_TestProgData::
UpdateWaferId()
{
    static std::string previousWaferId;
    const std::string WaferId = GetWaferId()?:"";
    if(WaferId == previousWaferId)
    {
        //WaferId wasn't updated so get NextWaferId
        SetWaferId(GetNextWaferId());
    }
    else
    {
        //WaferId was changed so don't use NextWaferId
        SetNextWaferId(WaferId.c_str());
    }
    previousWaferId = GetWaferId()?:"";
} // end UpdateWaferId ...

const char*  EVO_TestProgData::                
GetPHId()
{
    const char *PHid = PHID.GetValue(NATURAL_FORMAT);

    if ((PHid != NULL) && (strcmp(PHid, "")))
        return PHid;

    return NULL;
}

void  EVO_TestProgData::                 
SetPHId(const char *PHid)
{
    PHID.SetNeedsParse();
    PHID.JamString(PHid);
}

const char*  EVO_TestProgData::                
GetNextPHId()
{
    const char *PHid = NextPHID.GetValue(NATURAL_FORMAT);

    if ((PHid != NULL) && (strcmp(PHid, "")))
        return PHid;

    return NULL;
}

void  EVO_TestProgData::                 
SetNextPHId(const char *PHid)
{
    NextPHID.JamString(PHid);
}
const char*  EVO_TestProgData::                
GetUser()
{
    // tr_check_shm_sem_c tp_check(__FILE__,__LINE__);
    return User.GetValue(NATURAL_FORMAT);
}

void  EVO_TestProgData::                 
SetUser(const char *userid)
{
    // tr_check_shm_sem_c tp_check(__FILE__,__LINE__);
    User.JamString(userid);
}

const char*  EVO_TestProgData::                
GetOperator()
{
    //    tr_check_shm_sem_c tp_check(__FILE__,__LINE__);
    const char *op = Operator.GetValue(NATURAL_FORMAT);

    if ((op != NULL) && (strcmp(op, "")))
        return op;

    return NULL;
}

void  EVO_TestProgData::                 
SetOperator(const char *op)
{
    //   tr_check_shm_sem_c tp_check(__FILE__,__LINE__);
    Operator.SetNeedsParse();
    Operator.JamString(op);
}

const char*  EVO_TestProgData::                
GetOpTime()
{
    //  tr_check_shm_sem_c tp_check(__FILE__,__LINE__);
    return OperatorTm.GetValue(NATURAL_FORMAT);
}

void  EVO_TestProgData::                 
SetOpTime(const char *optime)
{
  char operatorTime[EV_TIMEBUF+1];

    // tr_check_shm_sem_c tp_check(__FILE__,__LINE__);
    tr_strncpy(operatorTime,optime,EV_TIMEBUF);

    OperatorTm.JamString(operatorTime);
}

const char*  EVO_TestProgData::                
GetPartText(ev_SiteNumber site)
{
    //  tr_check_shm_sem_c tp_check(__FILE__,__LINE__);
    const char * part_text = PartText.GetValue(NATURAL_FORMAT, 0, site);

    if ((part_text != NULL) && (strcmp(part_text, "")))
        return part_text;

    return NULL;
}

void  EVO_TestProgData::                 
SetPartText(const char *part_text, ev_SiteNumber site)
{
    PartText.JamString(part_text, site);
}

Expr & EVO_TestProgData::GetPartTextExpr()
{
    return PartText;
}

void EVO_TestProgData::
SetLotRetest(bool enable)
{
    LotRetest.Jam(enable ? TRUE : FALSE);
}

bool EVO_TestProgData::
GetLotRetest() const
{
    return bool(LotRetest.GetValue());
}

void EVO_TestProgData::
SetLotRetestBins(const std::vector<int> &bins)
{
    RetestBinIds.Memory_Destroy();
    RetestBinNames.Zap();
    int size = bins.size();
    if (size > 0) {
        RetestBinIds.PreSize(size - 1);
        for (int ii = 0; ii < size; ii++)
            RetestBinIds[ii] = bins[ii];
    }
}

void EVO_TestProgData::
SetLotRetestBins(const std::vector<std::string> &bins)
{
    RetestBinIds.Memory_Destroy();
    RetestBinNames.Zap();
    int size = bins.size();
    if (size > 0) {
        RetestBinNames.PreSize(size - 1);
        for (int ii = 0; ii < size; ii++)
            RetestBinNames[ii].strcpy(bins[ii].c_str(), BASE_SHMINFO);
    }
}

const IntArray &EVO_TestProgData::
GetLotRetestBinNumbers() const
{
    return RetestBinIds;
}

const Chrptr1dArray &EVO_TestProgData::
GetLotRetestBinNames() const
{
    return RetestBinNames;
}

const char*  EVO_TestProgData::                
GetShift()
{
    //    tr_check_shm_sem_c tp_check(__FILE__,__LINE__);
    const char *shift = Shift.GetValue(NATURAL_FORMAT);

    if ((shift != NULL) && (strcmp(shift, "")))
        return shift;

    return NULL;
}

void  EVO_TestProgData::                 
SetShift(const char *shift)
{
    //   tr_check_shm_sem_c tp_check(__FILE__,__LINE__);
    Shift.SetNeedsParse();
    Shift.JamString(shift);
}

			      /*******  Tester Status  *************/
const char*  EVO_TestProgData::                
GetTsName()
{
    //  tr_check_shm_sem_c tp_check(__FILE__,__LINE__);
    const char *tshost = TsName.GetValue(NATURAL_FORMAT);

    if ((tshost != NULL) && (strcmp(tshost, "")))
        return tshost;

    return NULL;
}

void  EVO_TestProgData::                 
SetTsName(const char *tshost)
{
    // tr_check_shm_sem_c tp_check(__FILE__,__LINE__);
    TsName.JamString(tshost);
}

const char*  EVO_TestProgData::                
GetTcName()
{
    // tr_check_shm_sem_c tp_check(__FILE__,__LINE__);
    const char *tchost = TcName.GetValue(NATURAL_FORMAT);

    if ((tchost != NULL) && (strcmp(tchost, "")))
        return tchost;

    return NULL;
}

void  EVO_TestProgData::                 
SetTcName(const char *tchost)
{
    //    tr_check_shm_sem_c tp_check(__FILE__,__LINE__);
    TcName.JamString(tchost);
}

const char*  EVO_TestProgData::                
GetTesterType()
{
    //   tr_check_shm_sem_c tp_check(__FILE__,__LINE__);
    return TesterType.GetValue(NATURAL_FORMAT);
}

void  EVO_TestProgData::                 
SetTesterType(const char* testertype)
{
    //  tr_check_shm_sem_c tp_check(__FILE__,__LINE__);
    TesterType.JamString(testertype);
}

const char*  EVO_TestProgData::                
GetLoadTime()
{
    // tr_check_shm_sem_c tp_check(__FILE__,__LINE__);

    return LoadTime.GetValue(NATURAL_FORMAT);
}

void  EVO_TestProgData::                 
SetLoadTime(const char *time)
{
    char loadTime[EV_TIMEBUF+1];
    //tr_check_shm_sem_c tp_check(__FILE__,__LINE__);

    strncpy(loadTime,time,EV_TIMEBUF);

    LoadTime.JamString(loadTime);
}

                /*******  Performance  *******************/

int32 EVO_TestProgData::
GetParamCheck()
{
    //    tr_check_shm_sem_c tp_check(__FILE__,__LINE__);
 
    return (int32)ParamCheck.GetValue();
}

void EVO_TestProgData::
SetParamCheck(int32 d)
{
    //   tr_check_shm_sem_c tp_check(__FILE__,__LINE__);

    ParamCheck.Jam(d);
}

boolean EVO_TestProgData::
GetFaultCheck() const
{
    //    tr_check_shm_sem_c tp_check(__FILE__,__LINE__);
 
    return (boolean)FaultCheck.GetValue();
}

void EVO_TestProgData::
SetFaultCheck(boolean state)
{
    //   tr_check_shm_sem_c tp_check(__FILE__,__LINE__);

    FaultCheck.Jam(state);
}

boolean EVO_TestProgData::
GetCheckSpecsOnFlownode() const
{
    return (boolean)CheckSpecsOnFlownode.GetValue();
};

void EVO_TestProgData::
SetCheckSpecsOnFlownode(boolean new_value)
{
    CheckSpecsOnFlownode.Jam(new_value);
};

const char *EVO_TestProgData::
GetDlgHeader()
{
    //    tr_check_shm_sem_c tp_check(__FILE__,__LINE__);
    const char *name = DlgHeader.GetValue(NATURAL_FORMAT);

    if ((name != NULL) && (strcmp(name, "")))
        return name;

    return NULL;
}

void EVO_TestProgData::
SetDlgHeader(const char *name)
{
    //    tr_check_shm_sem_c tp_check(__FILE__,__LINE__);
    DlgHeader.JamString(name);    

}

const char *EVO_TestProgData::
GetDlgComment()
{
    //    tr_check_shm_sem_c tp_check(__FILE__,__LINE__);
    const char *name = DlgComment.GetValue(NATURAL_FORMAT);

    if ((name != NULL) && (strcmp(name, "")))
        return name;

    return NULL;
}

void EVO_TestProgData::
SetDlgComment(const char *name)
{
    //    tr_check_shm_sem_c tp_check(__FILE__,__LINE__);
    DlgComment.JamString(name);    

}

Expr *EVO_TestProgData::
GetTestIdFilter(int dlog_index)
{
    return(&TestIdFilter[dlog_index]);
}

void EVO_TestProgData::
SetTestIdFilter(int dlog_index, const char *filter)
{
    TestIdFilter[dlog_index].Change(filter);  
}

Expr *EVO_TestProgData::
GetFileDestinationExpr(int dlog_index)
{
    return(&FileDestination[dlog_index]);
}

const char *EVO_TestProgData::
GetFileDestination(int dlog_index)
{
    const char *name = FileDestination[dlog_index].GetValue(NATURAL_FORMAT);

    if ((name != NULL) && (strcmp(name, "")))
        return name;

    return NULL;
}

void EVO_TestProgData::
SetFileDestination(int dlog_index, const char *dest)
{
  // diana, spr107586, 8/2006 - This use to do a Change. But FileDestination is an
  // output expression and should be jammed not changed. Otherwise, subsequent
  // attempts to change it, e.g. from set_expr in cadence, which expect to jam an
  // output expression will not work.

  if (dest == NULL) return;
  
  const char *newDest = NULL;
  Expr tempExpr;
  
  // I need to handle the case where the string is in expression format, i.e. with
  // single quotes, because it will come in from the ascii like this. So see if
  // it starts and ends with a quote.
  int len = strlen(dest);
  int firstChar = 0;
  int lastChar = len - 1;
  for (; firstChar < len  &&  isspace(dest[firstChar]); firstChar++);
  for (; lastChar >= 0 &&  isspace(dest[lastChar]); lastChar--);
  if (firstChar != lastChar  &&  dest[firstChar] == '\'' && dest[lastChar] == '\'') {
    tempExpr.Change(dest);
    // this check should be sufficient to tell us that it parsed successfully
    if (tempExpr.GetFundementalType() == EXPR_STRING)
      newDest = tempExpr.GetValue(NATURAL_FORMAT);
  }
  else
    newDest = dest;
  
  FileDestination[dlog_index].JamString(newDest);
}

Expr *EVO_TestProgData::GetDlogType(int dlog_index)
{
  return (&DlogType[dlog_index]);
}

namespace {
  const char *ProductionType = "Production";
  const char *InlineQAType   = "Inline QA";
}

void EVO_TestProgData::SetDlogType(int dlog_index, bool inlineQA)
{
  DlogType[dlog_index].JamString(inlineQA ? InlineQAType : ProductionType);
}

void EVO_TestProgData::SetDlogType(int dlog_index, const char *type)
{
  if (!type || !*type || strcmp(type, ProductionType) == 0 || strcmp(type, InlineQAType) == 0)
    DlogType[dlog_index].JamString(type);
  else if (strcmp(type, "ILQA") == 0) // for cex
    DlogType[dlog_index].JamString(InlineQAType);
  else {
    char buf[512];
    snprintf(buf, 512, "Ignored invalid Datalog Type %s. Should be '%s' or '%s'",
             type, ProductionType, InlineQAType);
    tr_error_handler(ERR_ADVISORY, SYMBOL_TABLE, ERR_TR,
                     "ERROR_1_STR", 0, __FILE__, __LINE__, buf);
  }
}

bool EVO_TestProgData::IsDlogTypeInlineQA(int dlog_index)
{
  const Expr *expr = GetDlogType(dlog_index);
  if (expr) {
    const char *type = expr->GetValue(NATURAL_FORMAT);
    if (type && strcmp(type, InlineQAType) == 0)
      return true;
  }

  return false;
}

Expr *EVO_TestProgData::
GetDlgFileFreq(int dlog_index)
{
   return(&DlgFileFreq[dlog_index]);
}

void EVO_TestProgData::
SetDlgFileFreq(int dlog_index, const char *freq)
{
    DlgFileFreq[dlog_index].Change(freq);
}

int EVO_TestProgData::
GetDlgSamplingSize(int dlog_index)
{
    return (int)DlgSamplingSize[dlog_index].GetValue();
}

void EVO_TestProgData::
SetDlgSamplingSize(int s, int dlog_index)
{
  if (dlog_index == -1)
    {
      if (s < 1)
	{
	  for (int i=0 ; i<10 ; i++)
	    DlgSamplingSize[i].Jam(1);
	}
      else
	{
	  for (int i=0 ; i<10 ; i++)
	    DlgSamplingSize[i].Jam(s); 
	}
    }
  else
    {
      if (s < 1)
        DlgSamplingSize[dlog_index].Jam(1);
      else
	DlgSamplingSize[dlog_index].Jam(s);
    }
}

int EVO_TestProgData::
GetDlgFuncFails()
{
    return (int)DlgFuncFails.GetValue();
}

void EVO_TestProgData::
SetDlgFuncFails(int f)
{
    if (f < 1)
        DlgFuncFails.Jam(1);
    else
        DlgFuncFails.Jam(f);
}

int EVO_TestProgData::
GetDlgScanFails()
{
    return (int)DlgScanFails.GetValue();
}

void EVO_TestProgData::
SetDlgScanFails(int f)
{
    if (f < 1)
        DlgScanFails.Jam(1);
    else
        DlgScanFails.Jam(f);
}

boolean EVO_TestProgData::
GetDefaultDlogMode()
{
    return (boolean)DefaultDlogMode.GetValue();
};

void EVO_TestProgData::
SetDefaultDlogMode(boolean mode)
{
    DefaultDlogMode.Jam(mode);
};

int EVO_TestProgData::
GetDefaultDlogBefore()
{
    return (boolean)DefaultDlogBefore.GetValue();
};

void EVO_TestProgData::
SetDefaultDlogBefore(int val)
{
    if (val < -1) DefaultDlogBefore.Jam(EV_NoDefaultDlog);
    else DefaultDlogBefore.Jam(val);
};

boolean EVO_TestProgData::
GetExtendedDlog()
{
    return (boolean)ExtendedDlog.GetValue();
};

void EVO_TestProgData::
SetExtendedDlog(boolean mode)
{
    ExtendedDlog.Jam(mode);
};

boolean EVO_TestProgData::
GetDlogAllDeviceInfo()
{
    return (boolean)DlogAllDeviceInfo.GetValue();
};

void EVO_TestProgData::
SetDlogAllDeviceInfo(boolean mode)
{
    DlogAllDeviceInfo.Jam(mode);
};


boolean EVO_TestProgData::
GetDlogAllSegmentInfo()
{
    return (boolean)DlogAllSegmentInfo.GetValue();
};

void EVO_TestProgData::
SetDlogAllSegmentInfo(boolean mode)
{
    DlogAllSegmentInfo.Jam(mode);
};


boolean EVO_TestProgData::
GetMulticolumnDlog()
{
    return (boolean)MulticolumnDlog.GetValue();
};

void EVO_TestProgData::
SetMulticolumnDlog(boolean mode)
{
    MulticolumnDlog.Jam(mode);
};

boolean EVO_TestProgData::
GetDlogAllTestDescInfo()
{
    return (boolean)DlogAllTestDescInfo.GetValue();
};

void EVO_TestProgData::
SetDlogAllTestDescInfo(boolean mode)
{
    DlogAllTestDescInfo.Jam(mode);
};

boolean EVO_TestProgData::
GetCollectTestSummaryInfo()
{
    return (boolean)CollectTestSummaryInfo.GetValue();
};

void EVO_TestProgData::
SetCollectTestSummaryInfo(boolean mode)
{
    CollectTestSummaryInfo.Jam(mode);
};

boolean EVO_TestProgData::
GetUniformDlogUnitsScaling()
{
    return (boolean)UniformDlogUnitsScaling.GetValue();
};

void EVO_TestProgData::
SetUniformDlogUnitsScaling(boolean mode)
{
    UniformDlogUnitsScaling.Jam(mode);
};


const char *EVO_TestProgData::
GetSumHeader()
{
    //    tr_check_shm_sem_c tp_check(__FILE__,__LINE__);
    const char *name = SumHeader.GetValue(NATURAL_FORMAT);

    if ((name != NULL) && (strcmp(name, "")))
        return name;

    return NULL;
}

void EVO_TestProgData::
SetSumHeader(const char *name)
{
    //    tr_check_shm_sem_c tp_check(__FILE__,__LINE__);
    SumHeader.JamString(name);    
}

const char *EVO_TestProgData::
GetSumComment()
{
    //    tr_check_shm_sem_c tp_check(__FILE__,__LINE__);
    const char *name = SumComment.GetValue(NATURAL_FORMAT);

    if ((name != NULL) && (strcmp(name, "")))
        return name;

    return NULL;
}

void EVO_TestProgData::
SetSumComment(const char *name)
{
    //    tr_check_shm_sem_c tp_check(__FILE__,__LINE__);
    SumComment.JamString(name);    
}

void EVO_TestProgData::
SetBeforeFailCount(int numvec, ev_SiteNumber site)
{
    tr_check_shm_sem_c tp_check(__FILE__,__LINE__);

    if (numvec < 0)
        return;

    if (site == ev_AllSites)
        BeforeFailCount.Jam(numvec, 1);
    else
        if (site <= ev_MaxSite)
	    BeforeFailCount.Jam(numvec, site);
	else
	    EV_ASSERT1(site <= ev_MaxSite,
		       "TestProgData::SetBeforeFailCount(site=%d), site out of bound",
		       site);
}
void EVO_TestProgData::
SetAfterFailCount(int numvec, ev_SiteNumber site)
{
    //    tr_check_shm_sem_c tp_check(__FILE__,__LINE__);

    if (numvec < 0)
        return;

    if (site == ev_AllSites)
        AfterFailCount.Jam(numvec, 1);
    else
        if (site <= ev_MaxSite)
	    AfterFailCount.Jam(numvec, site);
	else
	    EV_ASSERT1(site <= ev_MaxSite,
		       "TestProgData::SetAfterFailCount(site=%d), site out of bound",
		       site);

}
    
int EVO_TestProgData::
GetBeforeFailCount(ev_SiteNumber site)
{
    tr_check_shm_sem_c tp_check(__FILE__,__LINE__);

    if (site == ev_AllSites)
        return (int)BeforeFailCount.GetValue(1);
    else
        if (site <= ev_MaxSite)
	    return (int)BeforeFailCount.GetValue(site);

    EV_ASSERT1(site <= ev_MaxSite,
               "TestProgData::GetBeforeFailCount(site=%d), site out of bound",
               site);
    return -1;
}

int EVO_TestProgData::
GetAfterFailCount(ev_SiteNumber site)
{
    tr_check_shm_sem_c tp_check(__FILE__,__LINE__);

    if (site == ev_AllSites)
        return (int)AfterFailCount.GetValue(1);
    else
        if (site <= ev_MaxSite)
	    return (int)AfterFailCount.GetValue(site);

    EV_ASSERT1(site <= ev_MaxSite,
               "TestProgData::GetAfterFailCount(site=%d), site out of bound",
               site);
    return -1;
}

void EVO_TestProgData::
SetXWaferCoord(int coord, ev_SiteNumber site)
{
    //    tr_check_shm_sem_c tp_check(__FILE__,__LINE__);

    if (site == ev_AllSites)
        XWaferCoords.Jam(coord, 1);
    else
        if (site <= ev_MaxSite)
	    XWaferCoords.Jam(coord, site);
	else
	    EV_ASSERT1(site <= ev_MaxSite,
		       "TestProgData::SetXWaferCoord(site=%d), site out of bound",
		       site);
}

int EVO_TestProgData::
GetXWaferCoord(ev_SiteNumber site)
{
    if (site == ev_AllSites)
        return (int)XWaferCoords.GetValue(1);
    else
        if (site <= ev_MaxSite)
	    return (int)XWaferCoords.GetValue(site);

    EV_ASSERT1(site <= ev_MaxSite,
               "TestProgData::XWaferCoord(site=%d), site out of bound",
               site);
    return ev_NoWaferCoord;
};

void EVO_TestProgData::
SetYWaferCoord(int coord, ev_SiteNumber site)
{
    //    tr_check_shm_sem_c tp_check(__FILE__,__LINE__);

    if (site == ev_AllSites)
        YWaferCoords.Jam(coord, 1);
    else
        if (site <= ev_MaxSite)
	    YWaferCoords.Jam(coord, site);
	else
	    EV_ASSERT1(site <= ev_MaxSite,
		       "TestProgData::SetYWaferCoord(site=%d), site out of bound",
		       site);
}

int EVO_TestProgData::
GetYWaferCoord(ev_SiteNumber site)
{
    if (site == ev_AllSites)
        return (int)YWaferCoords.GetValue(1);
    else
        if (site <= ev_MaxSite)
	    return (int)YWaferCoords.GetValue(site);

    EV_ASSERT1(site <= ev_MaxSite,
               "TestProgData::YWaferCoord(site=%d), site out of bound",
               site);
    return ev_NoWaferCoord;
};

void EVO_TestProgData::
SetXOverallWaferCoord(int coord, ev_SiteNumber site)
{
    //    tr_check_shm_sem_c tp_check(__FILE__,__LINE__);

    if (site == ev_AllSites)
        XOverallWaferCoords.Jam(coord, 1);
    else
        if (site <= ev_MaxSite)
	    XOverallWaferCoords.Jam(coord, site);
	else
	    EV_ASSERT1(site <= ev_MaxSite,
		       "TestProgData::SetXOverallWaferCoord(site=%d), site out of bound",
		       site);
}

int EVO_TestProgData::
GetXOverallWaferCoord(ev_SiteNumber site)
{
    if (site == ev_AllSites)
        return (int)XOverallWaferCoords.GetValue(1);
    else
        if (site <= ev_MaxSite)
	    return (int)XOverallWaferCoords.GetValue(site);

    EV_ASSERT1(site <= ev_MaxSite,
               "TestProgData::XOverallWaferCoord(site=%d), site out of bound",
               site);
    return ev_NoWaferCoord;
};

void EVO_TestProgData::
SetYOverallWaferCoord(int coord, ev_SiteNumber site)
{
    //    tr_check_shm_sem_c tp_check(__FILE__,__LINE__);

    if (site == ev_AllSites)
        YOverallWaferCoords.Jam(coord, 1);
    else
        if (site <= ev_MaxSite)
	    YOverallWaferCoords.Jam(coord, site);
	else
	    EV_ASSERT1(site <= ev_MaxSite,
		       "TestProgData::SetYOverallWaferCoord(site=%d), site out of bound",
		       site);
}

int EVO_TestProgData::
GetYOverallWaferCoord(ev_SiteNumber site)
{
    if (site == ev_AllSites)
        return (int)YOverallWaferCoords.GetValue(1);
    else
        if (site <= ev_MaxSite)
	    return (int)YOverallWaferCoords.GetValue(site);

    EV_ASSERT1(site <= ev_MaxSite,
               "TestProgData::YOverallWaferCoord(site=%d), site out of bound",
               site);
    return ev_NoWaferCoord;
};

boolean  EVO_TestProgData::              
GetUpdateFinal(ev_SiteNumber site)
{
    if (site == ev_AllSites)
        return (boolean)UpdateFinal.GetValue(1);
    else
        if (site <= ev_MaxSite)
	    return (boolean)UpdateFinal.GetValue(site);

    EV_ASSERT1(site <= ev_MaxSite,
               "TestProgData::GetUpdateFinal(site=%d), site out of bound",
               site);
    return FALSE;
}

void  EVO_TestProgData::                 
SetUpdateFinal(boolean b, ev_SiteNumber site)
{
    if (site == ev_AllSites)
        UpdateFinal.Jam(b, 1);
    else
        if (site <= ev_MaxSite)
	    UpdateFinal.Jam(b, site);
	else
	    EV_ASSERT1(site <= ev_MaxSite,
		       "TestProgData::SetUpdateFinal(site=%d), site out of bound",
		       site);
}

boolean  EVO_TestProgData::              
GetClearPartial(ev_SiteNumber site)
{
    if (site == ev_AllSites)
        return (boolean)ClearPartial.GetValue(1);
    else
        if (site <= ev_MaxSite)
	    return (boolean)ClearPartial.GetValue(site);

    EV_ASSERT1(site <= ev_MaxSite,
               "TestProgData::GetClearPartial(site=%d), site out of bound",
               site);
    return FALSE;
}

void  EVO_TestProgData::                 
SetClearPartial(boolean b, ev_SiteNumber site)
{
    if (site == ev_AllSites)
        ClearPartial.Jam(b, 1);
    else
        if (site <= ev_MaxSite)
	    ClearPartial.Jam(b, site);
    else
      EV_ASSERT1(site <= ev_MaxSite,
		 "TestProgData::SetClearPartial(site=%d), site out of bound",
		 site);
}

boolean  EVO_TestProgData::              
GetClearFinal(ev_SiteNumber site)
{
    if (site == ev_AllSites)
        return (boolean)ClearFinal.GetValue(1);
    else
        if (site <= ev_MaxSite)
	    return (boolean)ClearFinal.GetValue(site);

    EV_ASSERT1(site <= ev_MaxSite,
               "TestProgData::GetClearFinal(site=%d), site out of bound",
               site);
    return FALSE;
}

void  EVO_TestProgData::                 
SetClearFinal(boolean b,ev_SiteNumber site)
{
    if (site == ev_AllSites)
        ClearFinal.Jam(b, 1);
    else
        if (site <= ev_MaxSite)
	    ClearFinal.Jam(b, site);
    else
        EV_ASSERT1(site <= ev_MaxSite,
		   "TestProgData::SetClearFinal(site=%d), site out of bound",
		   site);
}

boolean EVO_TestProgData::
GetSummaryBySite() const
{
    return (boolean)SummaryBySite.GetValue();
};

void EVO_TestProgData::
SetSummaryBySite(boolean b)
{
    SummaryBySite.Jam(b);
};


int EVO_TestProgData::
GetHead()
{
    //    tr_check_shm_sem_c tp_check(__FILE__,__LINE__);
    return (int)Head.GetValue();
}

void EVO_TestProgData::
SetHead(int test_head)
{
    //   tr_check_shm_sem_c tp_check(__FILE__,__LINE__);
    Head.Jam(test_head);
}

int32 EVO_TestProgData::
GetFirstSerial(ev_SiteNumber site)
{ 
    if (site == ev_AllSites)
        return (int32)FirstSerial.GetValue(1);
    else
        if (site <= ev_MaxSite) 
	    return (int32)FirstSerial.GetValue(site);

    EV_ASSERT1(site <= ev_MaxSite,
               "TestProgData::GetFirstSerial(site=%d), site out of bound",
               site);
    return -1;
}

void EVO_TestProgData::
SetFirstSerial(int32 s, ev_SiteNumber site)
{
    if (site == ev_AllSites)
        FirstSerial.Jam(s, 1);
    else
        if (site <= ev_MaxSite)
	    FirstSerial.Jam(s, site);
	else
	    EV_ASSERT1(site <= ev_MaxSite,
		       "TestProgData::GetFirstSerial(site=%d), site out of bound",
		       site);
}


                /*******  Tester Init & Quick Diag  ******/
const char* EVO_TestProgData::
GetInitHeader()
{
//    tr_check_shm_sem_c tp_check(__FILE__,__LINE__);
    const char *name = InitHeader.GetValue(NATURAL_FORMAT);

    if ((name != NULL) && (strcmp(name, "")))
        return name;

    return NULL;
}

void EVO_TestProgData::
SetInitHeader(const char* s)
{
 //   tr_check_shm_sem_c tp_check(__FILE__,__LINE__);
    InitHeader.JamString(s);
}

const char* EVO_TestProgData::
GetInitComment()
{
  //  tr_check_shm_sem_c tp_check(__FILE__,__LINE__);
    const char *name = InitComment.GetValue(NATURAL_FORMAT);

    if ((name != NULL) && (strcmp(name, "")))
        return name;

    return NULL;
}

void EVO_TestProgData::
SetInitComment(const char* s)
{
   // tr_check_shm_sem_c tp_check(__FILE__,__LINE__);
    InitComment.JamString(s);
}

                /*******  Test Prog Output  **************/
const char * EVO_TestProgData::
GetTPHeader()
{
    tr_check_shm_sem_c tp_check(__FILE__,__LINE__);
    const char *name = TPHeader.GetValue(NATURAL_FORMAT);

    if ((name != NULL) && (strcmp(name, "")))
        return name;

    return NULL;
}

void EVO_TestProgData::
SetTPHeader(const char* s)
{
    tr_check_shm_sem_c tp_check(__FILE__,__LINE__);
    TPHeader.JamString(s);
}

const char * EVO_TestProgData::
GetTPComment()
{
    tr_check_shm_sem_c tp_check(__FILE__,__LINE__);
    const char *name = TPComment.GetValue(NATURAL_FORMAT);

    if ((name != NULL) && (strcmp(name, "")))
        return name;

    return NULL;
}

void EVO_TestProgData::
SetTPComment(const char* s)
{
  // tr_check_shm_sem_c tp_check(__FILE__,__LINE__);
    TPComment.JamString(s);
}

int EVO_TestProgData::
GetLastBin()
{
    return (int)LastBin.GetValue();
}

int EVO_TestProgData::
GetLastHWBin()
{
    return (int)LastHWBin.GetValue();
}
void EVO_TestProgData::
SetTotalPass(int num, ev_SiteNumber site)
{
    if ((site == ev_AllSites) || (site == 0))
        TotalPassAllSites.Jam(num);
    else
        if (site <= ev_MaxSite)
	    TotalPass.Jam(num, site);
	else
	    EV_ASSERT1(site <= ev_MaxSite,
		       "TestProgData::SetTotalPass(site=%d), site out of bound",
		       site);
}

void EVO_TestProgData::
SetTotalFail(int num, ev_SiteNumber site)
{
    if ((site == ev_AllSites) || (site == 0))
        TotalFailAllSites.Jam(num);
    else
        if (site <= ev_MaxSite)
	    TotalFail.Jam(num, site);
	else
	    EV_ASSERT1(site <= ev_MaxSite,
		       "TestProgData::SetTotalFail(site=%d), site out of bound",
		       site);
}

int EVO_TestProgData::
GetTotalPass(ev_SiteNumber site)
{
    if ((site == ev_AllSites) || (site == 0))
        return (int)TotalPassAllSites.GetValue();
    else
        if (site <= ev_MaxSite)
	    return (int)TotalPass.GetValue(site);

    EV_ASSERT1(site <= ev_MaxSite,
               "TestProgData::GetTotalPass(site=%d), site out of bound",
               site);
    return -1;
}

int EVO_TestProgData::
GetTotalFail(ev_SiteNumber site)
{
    if ((site == ev_AllSites) || (site == 0))
        return (int)TotalFailAllSites.GetValue();
    else
        if (site <= ev_MaxSite)
	    return (int)TotalFail.GetValue(site);

    EV_ASSERT1(site <= ev_MaxSite,
               "TestProgData::GetTotalFail(site=%d), site out of bound",
               site);
    return -1;
}

void EVO_TestProgData::
IncrementTotalPass(ev_SiteNumber site)
{
    int num = GetTotalPass(site);

    SetTotalPass(++num, site);
}

void EVO_TestProgData::
IncrementTotalFail(ev_SiteNumber site)
{
    int num = GetTotalFail(site);

    SetTotalFail(++num, site);
}

void EVO_TestProgData::
DecrementTotalPass(ev_SiteNumber site)
{
    int num = GetTotalPass(site);

    SetTotalPass(--num, site);
}

void EVO_TestProgData::
DecrementTotalFail(ev_SiteNumber site)
{
    int num = GetTotalFail(site);

    SetTotalFail(--num, site);
}

void EVO_TestProgData::
SetTotalPassFinal(int num,ev_SiteNumber site)
{
    if ((site == ev_AllSites) || (site == 0))
        TotalPassFinalAllSites.Jam(num);
    else
        if (site <= ev_MaxSite)
	    TotalPassFinal.Jam(num, site);
    else
        EV_ASSERT1(site <= ev_MaxSite,
		   "TestProgData::SetTotalPassFinal(site=%d), site out of bound",
		   site);
}

void EVO_TestProgData::
SetTotalFailFinal(int num,ev_SiteNumber site)
{
    if ((site == ev_AllSites) || (site == 0))
        TotalFailFinalAllSites.Jam(num);
    else
        if (site <= ev_MaxSite)
	    TotalFailFinal.Jam(num, site);
    else
        EV_ASSERT1(site <= ev_MaxSite,
		   "TestProgData::SetTotalFailFinal(site=%d), site out of bound",
		   site);
}

int EVO_TestProgData::
GetTotalPassFinal(ev_SiteNumber site)
{
    if ((site == ev_AllSites) || (site == 0))
        return (int)TotalPassFinalAllSites.GetValue();
    else
        if (site <= ev_MaxSite)
	    return(int) TotalPassFinal.GetValue(site);

    EV_ASSERT1(site <= ev_MaxSite,
               "TestProgData::GetTotalPassFinal(site=%d), site out of bound",
               site);
    return -1;
}

int EVO_TestProgData::
GetTotalFailFinal(ev_SiteNumber site)
{
    if ((site == ev_AllSites) || (site == 0))
        return(int) TotalFailFinalAllSites.GetValue();
    else
        if (site <= ev_MaxSite)
	    return (int)TotalFailFinal.GetValue(site);

    EV_ASSERT1(site <= ev_MaxSite,
               "TestProgData:GetTotalFailFinal(site=%d), site out of bound",
               site);
    return -1;
}

int32 EVO_TestProgData::
GetLoopNum()
{
    //   tr_check_shm_sem_c tp_check(__FILE__,__LINE__);
    return (int32) LoopNum.GetValue();
}
int32 EVO_TestProgData::
GetCurSerial(ev_CascadeSite &OverallSelectedSites, ev_SiteNumber site)
{ 
    if (site == ev_AllSites) {
	int max = 0;
    	ev_SiteIterator Iter (&OverallSelectedSites);
    	for (ev_SiteNumber site_num = Iter.Start (); Iter.Done () == FALSE; site_num = Iter.Next ()) {
	    int Ser = CurSiteSerial.GetIntValue (site_num);
	    if (Ser > max) max = Ser;
	}
	return max;
    }
    return CurSiteSerial.GetIntValue(site);
}

void EVO_TestProgData::
SetCurSerial (int32 start, ev_CascadeSite &OverallSelectedSites)
{
    ev_SiteIterator Iter (&OverallSelectedSites);
    for (ev_SiteNumber site = Iter.Start (); Iter.Done () == FALSE; site = Iter.Next ())
	CurSiteSerial.Jam (start++, site);
}

// This function moves NextSerial to CurSiteSerial
void EVO_TestProgData::
UpdateSerial(ev_CascadeSite &OverallSelectedSites)
{
    ev_SiteIterator Iter (&OverallSelectedSites);
    for (ev_SiteNumber site = Iter.Start (); Iter.Done () == FALSE; site = Iter.Next ())
       CurSiteSerial.Jam (GetNextSerial(site), site);
}

/*
 
    *** IMPORTANT NOTE ***
 
    The serial number behavior in IMA currently enforces that the serial numbers are ascending with sites.
    The ustdfv4 merger depends on this behavior to merge touchdown pieces into a single touchdown.
 
*/
int32 EVO_TestProgData::
GetNextSerial(ev_SiteNumber site)
{
    if (site == ev_AllSites)
        return (int32)NextSerial.GetValue(1);
    else if (site == 0)
       return (int32)NextSerialZeroSite.GetValue();
    else if (site <= ev_MaxSite)
       return (int32)NextSerial.GetValue(site);

    EV_ASSERT1(site <= ev_MaxSite,
               "TestProgData::GetNextSerial(site=%d), site out of bound",
               site);
    return -1;
}

void EVO_TestProgData::
AssignNextSerial(int32 num, ev_SiteNumber site)
{
    if (site == 0)
        NextSerialZeroSite.Jam(num);
    else
        if (site <= ev_MaxSite)
	    NextSerial.Jam(num, site);
	else
	    EV_ASSERT1(site <= ev_MaxSite,
		       "TestProgData::AssignNextSerial(site=%d), site out of bound",
		       site);

}

void EVO_TestProgData::
SetNextSerial (int32 start, ev_CascadeSite &OverallLoadedSites, ev_CascadeSite &OverallSelectedSites)
{
    int TempNextSerialToUse = EV_CURTP -> GetNextSerialToUse ();
    int cacheNextSerial[ev_MaxSite + 1];
    int new_start = (TempNextSerialToUse < 0) ? 1 : TempNextSerialToUse;
    if (start < 0) {				/* find minimum existing S/N */
	ev_SiteIterator Iter (&OverallLoadedSites);
	for (ev_SiteNumber site = Iter.Start (); Iter.Done () == FALSE;
	                                         site = Iter.Next ()) {
	    cacheNextSerial[site] = GetNextSerial(site);
	}
    }
    else {  // set NextSerial to start value
      new_start = start;
      TempNextSerialToUse = start;
      EV_CURTP -> SetNextSerialToUse (start);
    }

    ev_SiteIterator Iter (&OverallLoadedSites);

    for (ev_SiteNumber next_site = Iter.Start (); Iter.Done () == FALSE;
    	 next_site = Iter.Next ())
    {
      // For each site put the cache serial number.  If the site isn't selected 
      // then see if the cache value is held from a previous time of not binning
      // or is a new serial number.  If it's a new serial number and the site is
      // disabled then put a -1 in that site's next serial.
      // any enabled sites that have a -1 in them will be set to the next serial number.
      int new_val = 0;
      int next_val = 0;
      if (OverallSelectedSites.IsSiteSet (next_site)) {
	if (start < 0) {
	  new_val = cacheNextSerial[next_site];
	  if (new_val < 0)  // NextSerial was set to -1
	    next_val = new_start++;
	  else
	    next_val = (new_val < TempNextSerialToUse) ? new_val : new_start++;
	}
	else { // set NextSerial to start value
	  next_val = new_start++;
	}
      }
      else {  // site is now disabled put -1 in if not holding prev serial number
	if (start < 0) {
	  new_val = cacheNextSerial[next_site];
	  next_val = (new_val < TempNextSerialToUse) ? new_val : -1;
	}
	else { // set NextSerial to -1;
	  next_val = -1;
	}
      }
      NextSerial.Jam (next_val, next_site);
    }
}

const char *EVO_TestProgData::
GetAioDefaultFile()
{
    tr_check_shm_sem_c tp_check(__FILE__,__LINE__);

    if (strcmp(aio_default_file.GetValue(NATURAL_FORMAT), "") == 0)
    {
	char temp_buf[PATH_MAX];
	const char *rval = GetProgName();
	if ((rval == NULL) || (rval[0] == '\0'))
	    rval = NO_TEST_PROG_DEF_FILE;
	sprintf(temp_buf,"%s.eva", EV_NS(rval));
	return EV_Buffer::Submit(temp_buf);
    }

    return aio_default_file.GetValue(NATURAL_FORMAT);
}

void  EVO_TestProgData::
SetAioDefaultFile(const char *s)
{
    tr_check_shm_sem_c tp_check(__FILE__,__LINE__);

    if ((s != NULL) || (s[0] != '\0'))
	aio_default_file.JamString(s);
}

const char *EVO_TestProgData::
GetAioDefaultPath()
{
    tr_check_shm_sem_c tp_check(__FILE__,__LINE__);
    if (strcmp(aio_default_path.GetValue(NATURAL_FORMAT), "") == 0)
    {
			// if no default has been assigned return current
			// sub-dir as default 
	char temp_buf[PATH_MAX];
	static char temp_cwd[PATH_MAX + 1];
	char *rval = getcwd((char *)temp_cwd, PATH_MAX);
	if (strlen(rval) < PATH_MAX)
	    strcpy(temp_buf,rval);
	else
	    temp_buf[0]	= '\0';
	return EV_Buffer::Submit(temp_buf);
    }

    return aio_default_path.GetValue(NATURAL_FORMAT);
}

void  EVO_TestProgData::
SetAioDefaultPath(const char *s)
{
    tr_check_shm_sem_c tp_check(__FILE__,__LINE__);

    if ((s != NULL) || (s[0] != '\0'))
        aio_default_path.JamString(s);
}

double EVO_TestProgData::
GetevInitTime()
{
    return evInitTime.GetValue();
}

void EVO_TestProgData::
SetevInitTime(double d)
{
    tr_check_shm_sem_c tp_check(__FILE__,__LINE__);
    evInitTime.Jam(d);
}

double EVO_TestProgData::
GetevEndExecTime()
{
    return evEndExecTime.GetValue();
}

void EVO_TestProgData::
SetevEndExecTime(double d)
{
    tr_check_shm_sem_c tp_check(__FILE__,__LINE__);
    evEndExecTime.Jam(d);
}

double EVO_TestProgData::
GetevIndexTime()
{
    return evIndexTime.GetValue();
}

void EVO_TestProgData::
SetevIndexTime(double d)
{
    tr_check_shm_sem_c tp_check(__FILE__,__LINE__);
    evIndexTime.Jam(d);
}

double EVO_TestProgData::
GetevFirstExecTime()
{
    return evFirstExecTime.GetValue();
}

void EVO_TestProgData::
SetevFirstExecTime(double d)
{
    evFirstExecTime.Jam(d);
}

double EVO_TestProgData::
GetevExecTime()
{
    return evExecTime.GetValue();
}

void EVO_TestProgData::
SetevExecTime(double d)
{
    evExecTime.Jam(d);
}

double EVO_TestProgData::
GetevMinExecTime()
{
    return evMinExecTime.GetValue();
}

void EVO_TestProgData::
SetevMinExecTime(double d)
{
    evMinExecTime.Jam(d);
}

double EVO_TestProgData::
GetevTPLoadTime()
{
    return evTPLoadTime.GetValue();
}

void EVO_TestProgData::
SetevTPLoadTime(double d)
{
    evTPLoadTime.Jam(d);
}

double EVO_TestProgData::
GetevPatLoadTime()
{
    return evPatLoadTime.GetValue();
}

void EVO_TestProgData::
SetevPatLoadTime(double d)
{
    evPatLoadTime.Jam(d);
}

double EVO_TestProgData::
GetevResolveTime()
{
    return evResolveTime.GetValue();
}

void EVO_TestProgData::
SetevResolveTime(double d)
{
    evResolveTime.Jam(d);
}


double EVO_TestProgData::
GetevCalibrationTime()
{
    return evCalibrationTime.GetValue();
}


void EVO_TestProgData::
SetevCalibrationTime(double d)
{
   evCalibrationTime.Jam(d);
}

Expr *EVO_TestProgData::
AddLotExpression(const char *name)
{
   if ((name != NULL) && strlen(name)) {
      char buff[8192];
      sprintf(buff, "%s.%s", TestProgDataName, name);
      Expr *ee = BaseSymbol::ExprLookup(buff);
      if (ee == NULL) {
          ee = new(BASE_SHMINFO) Expr(*this, GetSharedString(name));
          ee -> FixType(EXPR_STRING);
          ee -> JamString("");
      }
      return ee;
   }

   return 0;
}

//
// Check if the expression is a System Variable
//
boolean EVO_TestProgData::
IsSystemVariable(Expr *expr)
{
    Expr *nowarn = expr;
    return TRUE; // LTXun08925 - Open up to allow changes to any TestProgData member.
                 // MicroflowTool was restricted to changing only members in sys_var_names.
                 // Cadence set_expr and PROMPT were not restriced, why restrict enVision.
}

/* ***************************************************************************** */

void EVO_TestProgData::
DebugDump (FILE * fout, unsigned int indent, const char *section) const
			// Please list all fields of the TestProg object - even
			// if they are dumped elsewhere. Fields are grouped in
			// sections. If you add a new section, also add to the
			// testprog_usage() routine in the shmem program. Please
			// note the indentation scheme. Each section header is
			// indented by one. All the field information is
			// indented by two. If the field information is a list,
			// the header for the list is indented by 2 and the
			// information in the list is indented by 3. 
{
    if (strcmp (section, "all") == 0)
	section	= NULL;
    fprintf (fout, "%sDebugDump of EV_TestProgData. this=%0*tx\n",
	     EV_NS(Indent (indent)), int(sizeof(uintptr_t)<<1), (uintptr_t)this); // 32_to_64_porting

	if (DumpEnable(fout, section, "status", ""))
	{
	    fprintf (fout, "\n%sStatus Window variables\n", EV_NS(Indent (indent + 1)));
	    fprintf (fout, "%sFileName:     \t%s\n",  EV_NS(Indent (indent + 2)),
		     EV_NS(FileName.GetValue (NATURAL_FORMAT)));
	    FileName.DebugDump(fout, indent);
	    fprintf (fout, "%sPathName:     \t%s\n",  EV_NS(Indent (indent + 2)),
		     EV_NS(PathName.GetValue (NATURAL_FORMAT)));
	    PathName.DebugDump(fout, indent);
	    fprintf (fout, "%sProgFileName:     \t%s\n",  EV_NS(Indent (indent + 2)),
		     EV_NS(ProgFileName.GetValue (NATURAL_FORMAT)));
	    ProgFileName.DebugDump(fout, indent);
	    fprintf (fout, "%sObjName:      \t%s\n",  EV_NS(Indent (indent + 2)),
		     EV_NS(ObjName.GetValue (NATURAL_FORMAT)));
	    ObjName.DebugDump(fout, indent);
	    fprintf (fout, "%sLoopNum:      \t%d\n", EV_NS(Indent (indent + 2)), 
		     (int) LoopNum.GetValue());
	    LoopNum.DebugDump(fout, indent);
	    fprintf (fout, "%sHead:         \t%d\n", EV_NS(Indent (indent + 2)),
		     (int) Head.GetValue());
	    Head.DebugDump(fout, indent);
	}

	if (DumpEnable(fout, section, "lot", ""))
	{
	    fprintf (fout, "\n%sLot Information variables\n", EV_NS(Indent (indent + 1)));
	    fprintf (fout, "%sDevice:        \t%s\n", EV_NS(Indent (indent + 2)),
		     EV_NS(Device.GetValue(NATURAL_FORMAT)));
	    Device.DebugDump(fout, indent);
	    fprintf (fout, "%sFirstSerial[1]:   \t%d\n", EV_NS(Indent (indent + 2)),
		     (int) FirstSerial.GetValue(1));
	    FirstSerial.DebugDump(fout, indent);
	    fprintf (fout, "%sNextSerial[1]:   \t%d\n", EV_NS(Indent (indent + 2)),
		     (int) NextSerial.GetValue(1));
	    NextSerial.DebugDump(fout, indent);
	    fprintf (fout, "%sLotStartTime:  \t%s\n", EV_NS(Indent (indent + 2)),  
		     EV_NS(LotStartTime.GetValue(NATURAL_FORMAT)));
		fprintf (fout, "%sLotId:         \t%s\n", EV_NS(Indent (indent + 2)),
		     EV_NS(LotId.GetValue(NATURAL_FORMAT)));
	    fprintf (fout, "%sSublotId:      \t%s\n", EV_NS(Indent (indent + 2)),
		     EV_NS(SublotId.GetValue(NATURAL_FORMAT)));
	    SublotId.DebugDump(fout, indent);
	    fprintf (fout, "%sLotDesc:       \t%s\n", EV_NS(Indent (indent + 2)),
		     EV_NS(LotDesc.GetValue(NATURAL_FORMAT)));
	    LotDesc.DebugDump(fout, indent);
	    fprintf (fout, "%sProdId:        \t%s\n", EV_NS(Indent (indent + 2)),
		     EV_NS(ProdId.GetValue(NATURAL_FORMAT)));
	    ProdId.DebugDump(fout, indent);
	    fprintf (fout, "%sFabId:         \t%s\n", EV_NS(Indent (indent + 2)),
		     EV_NS(FabId.GetValue(NATURAL_FORMAT)));
	    FabId.DebugDump(fout, indent);
	    fprintf (fout, "%sWaferId:       \t%s\n", EV_NS(Indent (indent + 2)),
		     EV_NS(WaferId.GetValue(NATURAL_FORMAT)));
	    WaferId.DebugDump(fout, indent);
	    fprintf (fout, "%sPHID:          \t%s\n", EV_NS(Indent (indent + 2)),
		     EV_NS(PHID.GetValue(NATURAL_FORMAT)));
	    PHID.DebugDump(fout, indent);
	    fprintf (fout, "%sUser:          \t%s\n", EV_NS(Indent (indent + 2)),
		     EV_NS(User.GetValue(NATURAL_FORMAT)));
	    User.DebugDump(fout, indent);
	    fprintf (fout, "%sOperatorTm:    \t=%s\n", EV_NS(Indent (indent + 2)),
		     EV_NS(OperatorTm.GetValue(NATURAL_FORMAT)));
	    OperatorTm.DebugDump(fout, indent);
	    fprintf (fout, "%sOperator:      \t%s\n", EV_NS(Indent (indent + 2)),
		     EV_NS(Operator.GetValue(NATURAL_FORMAT)));
	    fprintf (fout, "%sShift:         \t%s\n", EV_NS(Indent (indent + 2)),
		     EV_NS(Shift.GetValue(NATURAL_FORMAT)));
	}

	if (DumpEnable(fout, section, "tester", ""))
	{
	    fprintf (fout, "\n%sTester Status\n", EV_NS(Indent (indent + 1)));
	    fprintf (fout, "%sTsName:       \t%s\n", EV_NS(Indent (indent + 2)),
		     EV_NS(TsName.GetValue(NATURAL_FORMAT)));
	    TsName.DebugDump(fout, indent);
	    fprintf (fout, "%sTcName:       \t%s\n", EV_NS(Indent (indent + 2)),
		     EV_NS(TcName.GetValue(NATURAL_FORMAT)));
	    TcName.DebugDump(fout, indent);
	    fprintf (fout, "%sTesterType:   \t%s\n", EV_NS(Indent (indent + 2)),
		     EV_NS(TesterType.GetValue(NATURAL_FORMAT)));
	    TesterType.DebugDump(fout, indent);
	}

	if (DumpEnable(fout, section, "paramcheck", ""))
	{
	    fprintf (fout, "\n%sParamCheck\n", EV_NS(Indent (indent + 1)));
	    fprintf (fout, "%sParamCheck:   \t=%d\n", EV_NS(Indent (indent + 2)),
		     (int) ParamCheck.GetValue());
	    fprintf (fout, "%sCheckSpecsOnFlownode:=%s\n", EV_NS(Indent (indent + 2)),
		     EV_NS(BooleanName(GetCheckSpecsOnFlownode())));
	    CheckSpecsOnFlownode.DebugDump(fout, indent);
	}

	if (DumpEnable(fout, section, "datalog", ""))
	{
	    fprintf (fout, "\n%sDatalog\n", EV_NS(Indent (indent + 1)));
	    fprintf (fout, "%sDlgHeader:    \t%s\n", EV_NS(Indent (indent + 2)),
		     EV_NS(DlgHeader.GetValue(NATURAL_FORMAT)));
	    DlgHeader.DebugDump(fout, indent + 2);
	    fprintf (fout, "%sDlgComment:   \t%s\n", EV_NS(Indent (indent + 2)),
		     EV_NS(DlgComment.GetValue(NATURAL_FORMAT)));
	    DlgComment.DebugDump(fout, indent + 2);

	    for (int idx = 0; idx < 2; idx++) {
		const Expr *expr = ((EVO_TestProgData *)this)->GetDlogType(idx);
		if (expr)
		    fprintf(fout, "%sDlogType[%d]: %s, %s\n", EV_NS(Indent(indent + 2)),
                            idx, EV_NS(expr->Id()), expr->GetValue(NATURAL_FORMAT));
	    }
	}

	if (DumpEnable(fout, section, "summary", ""))
	{
	    fprintf (fout, "\n%sSummary\n", EV_NS(Indent (indent + 1)));
		fprintf (fout, "%sSummaryBySite: \t=%s\n", EV_NS(Indent(indent+2)),
			 EV_NS(BooleanName(GetSummaryBySite())));
	    SummaryBySite.DebugDump(fout, indent);
	    fprintf (fout, "%sSumHeader:    \t%s\n", EV_NS(Indent (indent + 2)),
		     EV_NS(SumHeader.GetValue(NATURAL_FORMAT)));
	    SumHeader.DebugDump(fout, indent);
	    fprintf (fout, "%sSumComment:   \t%s\n", EV_NS(Indent (indent + 2)),
		     EV_NS(SumComment.GetValue(NATURAL_FORMAT)));
	    SumComment.DebugDump(fout, indent);
	}

	if (DumpEnable(fout, section, "diag", ""))
	{
	    fprintf (fout, "\n%sTester Init and Quick Diag\n", EV_NS(Indent (indent + 1)));
	    fprintf (fout, "%sInitHeader:   \t%s\n", EV_NS(Indent (indent + 2)),
		     EV_NS(InitHeader.GetValue(NATURAL_FORMAT)));
	    InitHeader.DebugDump(fout, indent);
	    fprintf (fout, "%sInitComment:  \t%s\n", EV_NS(Indent (indent + 2)),
		     EV_NS(InitComment.GetValue(NATURAL_FORMAT)));
	    InitComment.DebugDump(fout, indent);
	}

	if (DumpEnable(fout, section, "output", ""))
	{
	    fprintf (fout, "\n%sTest Prog Output\n", EV_NS(Indent (indent + 1)));
	    fprintf (fout, "%sTPHeader:     \t%s\n", EV_NS(Indent (indent + 2)),
		     EV_NS(TPHeader.GetValue(NATURAL_FORMAT)));
	    TPHeader.DebugDump(fout, indent);
            fprintf (fout, "%sTPComment:    \t%s\n", EV_NS(Indent (indent + 2)),
                     EV_NS(TPComment.GetValue(NATURAL_FORMAT)));
            TPComment.DebugDump(fout, indent);
            fprintf (fout, "%sPUT Result:    \t%s\n", EV_NS(Indent (indent + 2)),
                     EV_NS(PUTResult.GetValue(NATURAL_FORMAT)));
            PUTResult.DebugDump(fout, indent);
            fprintf (fout, "%sPUT Result:    \t%s\n", EV_NS(Indent (indent + 2)),
                     EV_NS(PUTResult.GetValue(NATURAL_FORMAT)));
            PUTResult.DebugDump(fout, indent);
	}

	if (DumpEnable(fout, section, "bin", ""))
	{
	    EVO_TestProgData *non_const_this = (EVO_TestProgData *) this;
	    fprintf (fout, "%sLastBin:      \t%d\n", EV_NS(Indent (indent + 2)), non_const_this->GetLastBin());
	    LastBin.DebugDump(fout, indent);
	    fprintf (fout, "%sLastHWBin:    \t%d\n", EV_NS(Indent (indent + 2)), non_const_this->GetLastHWBin());
	    LastHWBin.DebugDump(fout, indent);
	}

	if (DumpEnable(fout, section, "metrics", ""))
	{
	    fprintf (fout, "\n%sMetrics variables\n", EV_NS(Indent (indent + 1)));
	    fprintf (fout, "%sevInitTime:\n", EV_NS(Indent (indent + 2)));
	    evInitTime.DebugDump(fout, indent);
	    fprintf (fout, "%sevInitEndExecTime:\n", EV_NS(Indent (indent + 2)));
	    evEndExecTime.DebugDump(fout, indent);
	    fprintf (fout, "%sevIndexTime:\n", EV_NS(Indent (indent + 2)));
	    evIndexTime.DebugDump(fout, indent);
	    fprintf (fout, "%sevFirstExecTime:\n", EV_NS(Indent (indent + 2)));
	    evFirstExecTime.DebugDump(fout, indent);
	    fprintf (fout, "%sevExecTime:\n", EV_NS(Indent (indent + 2)));
	    evExecTime.DebugDump(fout, indent);
	    fprintf (fout, "%sevTPLoadTime:\n", EV_NS(Indent (indent + 2)));
	    evTPLoadTime.DebugDump(fout, indent);
	}

	if (DumpEnable(fout, section, "asciifile", ""))
	{
	    fprintf (fout, "\n%sAscii file information\n", EV_NS(Indent (indent + 1)));
	    fprintf (fout, "%saio_default_file:\n", EV_NS(Indent (indent + 2)));
	    aio_default_file.DebugDump(fout, indent);
	    fprintf (fout, "%saio_default_path:\n", EV_NS(Indent (indent + 2)));
	    aio_default_path.DebugDump(fout, indent);
	}

    fprintf (fout, "%sEnd of DebugDump of EV_TestProgData. this=%0*tx\n", EV_NS(Indent (indent)), int(sizeof(uintptr_t)<<1), (uintptr_t)this); // 32_to_64_porting
}				       /* EV_TestProg::DebugDump() */

const Expr* EVO_TestProgData::
GetProgNameExpr()
{
    return &(GetTestProgData()->ObjName);
}
const Expr* EVO_TestProgData::
GetUserExpr ()
{
    return &(GetTestProgData()->User);
}
const Expr* EVO_TestProgData::
GetFileNameExpr()
{
    return &(GetTestProgData()->FileName);
}
const Expr* EVO_TestProgData::
GetDeviceExpr ()
{
    return &(GetTestProgData()->Device);
}
const Expr* EVO_TestProgData::
GetLotIdExpr ()
{
    return &(GetTestProgData()->LotId);
}
const Expr* EVO_TestProgData::
GetSublotIdExpr ()
{
    return &(GetTestProgData()->SublotId);
}
const Expr* EVO_TestProgData::
GetLotStatusBurnExpr ()
{
    return &(GetTestProgData()->LotStatusBurn);
}
const Expr* EVO_TestProgData::
GetLotStartTimeExpr ()
{
    return &(GetTestProgData()->LotStartTime);
}
const Expr* EVO_TestProgData::
GetLotDescExpr ()
{
    return &(GetTestProgData()->LotDesc);
}
const Expr* EVO_TestProgData::
GetProdIdExpr ()
{
    return &(GetTestProgData()->ProdId);
}
const Expr* EVO_TestProgData::
GetWaferIdExpr ()
{
    return &(GetTestProgData()->WaferId);
}
const Expr* EVO_TestProgData::
GetFabIdExpr ()
{
    return &(GetTestProgData()->FabId);
}
const Expr* EVO_TestProgData::
GetPHIdExpr ()
{
    return &(GetTestProgData()->PHID);
}
const Expr* EVO_TestProgData::
GetLoadTimeExpr ()
{
    return &(GetTestProgData()->LoadTime);
}
const Expr* EVO_TestProgData::
GetShiftExpr ()
{
    return &(GetTestProgData()->Shift);
}
const Expr* EVO_TestProgData::
GetOperatorExpr ()
{
    return &(GetTestProgData()->Operator);
}
const Expr* EVO_TestProgData::
GetHeadExpr()
{
    return &(GetTestProgData()->Head);
}
const Expr* EVO_TestProgData::
GetDlgHeaderExpr ()
{
    return &(GetTestProgData()->DlgHeader);
}
const Expr* EVO_TestProgData::
GetActiveFlowNameExpr()
{
    return &(GetTestProgData()->ActiveFlowName);
}
const Expr* EVO_TestProgData::
GetActiveLoadboardExpr()
{
    return &(GetTestProgData()->ActiveLoadBrdName);
}
const Expr* EVO_TestProgData::
GetDlgCommentExpr ()
{
    return &(GetTestProgData()->DlgComment);
}
const Expr* EVO_TestProgData::
GetSumHeaderExpr ()
{
    return &(GetTestProgData()->SumHeader);
}
const Expr* EVO_TestProgData::
GetSumCommentExpr ()
{
    return &(GetTestProgData()->SumComment);
}
const Expr* EVO_TestProgData::
GetTsNameExpr ()
{
    return &(GetTestProgData()->TsName);
}
const Expr* EVO_TestProgData::
GetTcNameExpr ()
{
    return &(GetTestProgData()->TcName);
}

const Expr* EVO_TestProgData::
GetActiveLoadBrdName ()
{
    return &(GetTestProgData()->ActiveLoadBrdName);
}

const Expr* EVO_TestProgData::
GetAuxDataFile ()
{
    return &(GetTestProgData()->AuxDataFile);
}

const Expr* EVO_TestProgData::
GetCardId ()
{
    return &(GetTestProgData()->CardId);
}

const Expr* EVO_TestProgData::
GetCardType ()
{
    return &(GetTestProgData()->CardType);
}

const Expr* EVO_TestProgData::
GetCommandMode ()
{
    return &(GetTestProgData()->CommandMode);
}

const Expr* EVO_TestProgData::
GetContactorId ()
{
    return &(GetTestProgData()->ContactorId);
}

const Expr* EVO_TestProgData::
GetContactorType ()
{
    return &(GetTestProgData()->ContactorType);
}

const Expr* EVO_TestProgData::
GetDIBType ()
{
    return &(GetTestProgData()->DIBType);
}

const Expr* EVO_TestProgData::
GetDateCode ()
{
    return &(GetTestProgData()->DateCode);
}

const Expr* EVO_TestProgData::
GetDesignRev ()
{
    return &(GetTestProgData()->DesignRev);
}

const Expr* EVO_TestProgData::
GetDispCode ()
{
    return &(GetTestProgData()->DispCode);
}

const Expr* EVO_TestProgData::
GetEngrLotId ()
{
    return &(GetTestProgData()->EngrLotId);
}

const Expr* EVO_TestProgData::
GetExecDesc ()
{
    return &(GetTestProgData()->ExecDesc);
}

const Expr* EVO_TestProgData::
GetExtEquipId ()
{
    return &(GetTestProgData()->ExtEquipId);
}

const Expr* EVO_TestProgData::
GetExtEquipType ()
{
    return &(GetTestProgData()->ExtEquipType);
}

const Expr* EVO_TestProgData::
GetFabWaferFrame ()
{
    return &(GetTestProgData()->FabWaferFrame);
}

const Expr* EVO_TestProgData::
GetFabWaferId ()
{
    return &(GetTestProgData()->FabWaferId);
}

const Expr* EVO_TestProgData::
GetFileNameRev ()
{
    return &(GetTestProgData()->FileNameRev);
}

const Expr* EVO_TestProgData::
GetHandlerType ()
{
    return &(GetTestProgData()->HandlerType);
}

const Expr* EVO_TestProgData::
GetIfCableId ()
{
    return &(GetTestProgData()->IfCableId);
}

const Expr* EVO_TestProgData::
GetIfCableType ()
{
    return &(GetTestProgData()->IfCableType);
}

const Expr* EVO_TestProgData::
GetLaserId ()
{
    return &(GetTestProgData()->LaserId);
}

const Expr* EVO_TestProgData::
GetLaserType ()
{
    return &(GetTestProgData()->LaserType);
}

const Expr* EVO_TestProgData::
GetLoadBrdId ()
{
    return &(GetTestProgData()->LoadBrdId);
}

const Expr* EVO_TestProgData::
GetLoadBrdType ()
{
    return &(GetTestProgData()->LoadBrdType);
}

const Expr* EVO_TestProgData::
GetOperFreq ()
{
    return &(GetTestProgData()->OperFreq);
}

const Expr* EVO_TestProgData::
GetPackage ()
{
    return &(GetTestProgData()->Package);
}

const Expr* EVO_TestProgData::
GetProtectionCode ()
{
    return &(GetTestProgData()->ProtectionCode);
}

const Expr* EVO_TestProgData::
GetRomCode ()
{
    return &(GetTestProgData()->RomCode);
}

const Expr* EVO_TestProgData::
GetSupervisor ()
{
    return &(GetTestProgData()->Supervisor);
}

const Expr* EVO_TestProgData::
GetSystemName ()
{
    return &(GetTestProgData()->SystemName);
}

const Expr* EVO_TestProgData::
GetTargetName ()
{
    return &(GetTestProgData()->TargetName);
}

const Expr* EVO_TestProgData::
GetTestFacility ()
{
    return &(GetTestProgData()->TestFacility);
}

const Expr* EVO_TestProgData::
GetTestFloor ()
{
    return &(GetTestProgData()->TestFloor);
}

const Expr* EVO_TestProgData::
GetTestMode ()
{
    return &(GetTestProgData()->TestMode);
}

const Expr* EVO_TestProgData::
GetTestPhase ()
{
    return &(GetTestProgData()->TestPhase);
}

const Expr* EVO_TestProgData::
GetTestSetup ()
{
    return &(GetTestProgData()->TestSetup);
}

const Expr* EVO_TestProgData::
GetTestSpecName ()
{
    return &(GetTestProgData()->TestSpecName);
}

const Expr* EVO_TestProgData::
GetTestSpecRev ()
{
    return &(GetTestProgData()->TestSpecRev);
}

const Expr* EVO_TestProgData::
GetTestTemp ()
{
    return &(GetTestProgData()->TestTemp);
}

const Expr* EVO_TestProgData::
GetTesterSerNum ()
{
    return &(GetTestProgData()->TesterSerNum);
}

const Expr* EVO_TestProgData::
GetUserText ()
{
    return &(GetTestProgData()->UserText);
}

const Expr* EVO_TestProgData::
GetWaferMask ()
{
    return &(GetTestProgData()->WaferMask);
}

const Expr* EVO_TestProgData::
GetWaferUserDesc ()
{
    return &(GetTestProgData()->WaferUserDesc);
}

const Expr* EVO_TestProgData::
GetActiveWaferMapName()
{
    return &(GetTestProgData()->ActiveWaferMapName);
}

const Expr* EVO_TestProgData::
GetLotBurnInTimeExpr()
{
    return &(GetTestProgData()->LotBurnInTime);
}
void  EVO_TestProgData::     
SetDlogSetupTime(const char *time)
{
    DlogSetupTime.JamString(time);
}

const char* EVO_TestProgData::                
GetLotStartTime()
{
    const char *lotStartTime = LotStartTime.GetValue(NATURAL_FORMAT);
 
    if ((lotStartTime != NULL) && (strcmp(lotStartTime, "")))
        return lotStartTime;

    return NULL;
}

void  EVO_TestProgData::     
SetLotStartTime(const char *lotStartTime)
{
    LotStartTime.SetNeedsParse();
    LotStartTime.JamString(lotStartTime);
}

void EVO_TestProgData::
SetExprChange__vtl(const EVO_Status &stat, const Expr *expr)
{
    if ((stat.IsChangeBitSet (EVO_Status::ChangedExpr)) && (expr != NULL)) {
	int luid = expr -> GetParentLookupId ();
	if (luid == MONITOR_PARSE_EXPR_ID)
	    EV_CURTP -> SetChangeFlags(EVG_DLOG_CACHE_DIRTY);
    }
}

const Expr *EVO_TestProgData::
GetHWBinNameExpr(int bin_index)
{
    if ((bin_index < EVX_MAX_HWBIN_SIZE) && (bin_index >= 0))
	return(&(GetTestProgData()->HWBinName[bin_index]));
    return NULL;
}


const Expr* EVO_TestProgData::
GetTesterTypeExpr ()
{
    return &(GetTestProgData()->TesterType);
}




