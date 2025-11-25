//////////////////////////////////////////////////////////////////////
//             Copyright 2000, LTX Corporation, Westwood, MA
//
// Author: Mike Carney
// EV_DlogProgInfo.cxx  --
//
//////////////////////////////////////////////////////////////////////

#include <strings.h>
#include <TestProg.hxx>
#include <dlog/EV_DlogProgInfo.hxx>
#include <evxa/ProgramControl.hxx>
#include <Device.hxx>

#ifndef MAX
#define MAX(aa,bb) ((aa) >= (bb) ? (aa) : (bb))
#endif

TransCounter64 EV_DlogProgInfo::TransactionCount(0);

char   EV_DlogProgInfo::TestProgName[EV_DlogProgInfo::BUFSIZE]     = "";
char   EV_DlogProgInfo::UserName[EV_DlogProgInfo::BUFSIZE]         = "";
char   EV_DlogProgInfo::TestProgFileName[EV_DlogProgInfo::BUFSIZE] = "";
char   EV_DlogProgInfo::DeviceName[EV_DlogProgInfo::BUFSIZE]       = "";
char   EV_DlogProgInfo::LotID[EV_DlogProgInfo::BUFSIZE]            = "";
char   EV_DlogProgInfo::LotStartTime[EV_DlogProgInfo::BUFSIZE]     = "";
char   EV_DlogProgInfo::SubLotID[EV_DlogProgInfo::BUFSIZE]         = "";
int    EV_DlogProgInfo::LotStatus                                  = EV_NEW_TEST;
int    EV_DlogProgInfo::LotType                                    = EV_PRE_BURN;
char   EV_DlogProgInfo::LotDescription[EV_DlogProgInfo::BUFSIZE]   = "";
char   EV_DlogProgInfo::ProductID[EV_DlogProgInfo::BUFSIZE]        = "";
char   EV_DlogProgInfo::WaferID[EV_DlogProgInfo::BUFSIZE]          = "";
char   EV_DlogProgInfo::FabID[EV_DlogProgInfo::BUFSIZE]            = "";
char   EV_DlogProgInfo::PHID[EV_DlogProgInfo::BUFSIZE]             = "";
char   EV_DlogProgInfo::StartTime[EV_DlogProgInfo::BUFSIZE]        = "";
char   EV_DlogProgInfo::Shift[EV_DlogProgInfo::BUFSIZE]            = "";
char   EV_DlogProgInfo::OperatorID[EV_DlogProgInfo::BUFSIZE]       = "";
char   EV_DlogProgInfo::TesterName[EV_DlogProgInfo::BUFSIZE]       = "";
int    EV_DlogProgInfo::TestHead                                   = 1;
char   EV_DlogProgInfo::CustomerHeader[EV_DlogProgInfo::BUFSIZE]   = "";
char   EV_DlogProgInfo::ActiveFlow[EV_DlogProgInfo::BUFSIZE]       = "";
char   EV_DlogProgInfo::ActiveLoadBoard[EV_DlogProgInfo::BUFSIZE]  = "";
char   EV_DlogProgInfo::ActiveTrigger[EV_DlogProgInfo::BUFSIZE]    = "";
char   EV_DlogProgInfo::ProberHandler[EV_DlogProgInfo::BUFSIZE]    = "";
char   EV_DlogProgInfo::SummaryHeader[EV_DlogProgInfo::BUFSIZE]    = "";
char   EV_DlogProgInfo::TcName[EV_DlogProgInfo::BUFSIZE]           = "";
char   EV_DlogProgInfo::TsName[EV_DlogProgInfo::BUFSIZE]           = "";
char   EV_DlogProgInfo::DlgComment[EV_DlogProgInfo::BUFSIZE]       = "";
char   EV_DlogProgInfo::SummaryComment[EV_DlogProgInfo::BUFSIZE]   = "";
int    EV_DlogProgInfo::SerialNumber[ev_MaxSite+1];

// Additional fields added for STDF MIR records, etc...
char   EV_DlogProgInfo::ActiveLoadBrdName[EV_DlogProgInfo::BUFSIZE] = "";
char   EV_DlogProgInfo::AuxDataFile[EV_DlogProgInfo::BUFSIZE]      = "";
char   EV_DlogProgInfo::CardId[EV_DlogProgInfo::BUFSIZE]           = "";
char   EV_DlogProgInfo::CardType[EV_DlogProgInfo::BUFSIZE]         = "";
char   EV_DlogProgInfo::CommandMode[EV_DlogProgInfo::BUFSIZE]      = "";
char   EV_DlogProgInfo::ContactorId[EV_DlogProgInfo::BUFSIZE]      = "";
char   EV_DlogProgInfo::ContactorType[EV_DlogProgInfo::BUFSIZE]    = "";
char   EV_DlogProgInfo::DIBType[EV_DlogProgInfo::BUFSIZE]          = "";
char   EV_DlogProgInfo::DateCode[EV_DlogProgInfo::BUFSIZE]         = "";
char   EV_DlogProgInfo::DesignRev[EV_DlogProgInfo::BUFSIZE]        = "";
char   EV_DlogProgInfo::DispCode[EV_DlogProgInfo::BUFSIZE]         = "";
char   EV_DlogProgInfo::EngrLotId[EV_DlogProgInfo::BUFSIZE]        = "";
char   EV_DlogProgInfo::ExecDesc[EV_DlogProgInfo::BUFSIZE]         = "";
char   EV_DlogProgInfo::ExtEquipId[EV_DlogProgInfo::BUFSIZE]       = "";
char   EV_DlogProgInfo::ExtEquipType[EV_DlogProgInfo::BUFSIZE]     = "";
char   EV_DlogProgInfo::FabWaferFrame[EV_DlogProgInfo::BUFSIZE]    = "";
char   EV_DlogProgInfo::FabWaferId[EV_DlogProgInfo::BUFSIZE]       = "";
char   EV_DlogProgInfo::FileNameRev[EV_DlogProgInfo::BUFSIZE]      = "";
char   EV_DlogProgInfo::HandlerType[EV_DlogProgInfo::BUFSIZE]      = "";
char   EV_DlogProgInfo::IfCableId[EV_DlogProgInfo::BUFSIZE]        = "";
char   EV_DlogProgInfo::IfCableType[EV_DlogProgInfo::BUFSIZE]      = "";
char   EV_DlogProgInfo::LaserId[EV_DlogProgInfo::BUFSIZE]          = "";
char   EV_DlogProgInfo::LaserType[EV_DlogProgInfo::BUFSIZE]        = "";
char   EV_DlogProgInfo::LoadBrdId[EV_DlogProgInfo::BUFSIZE]        = "";
char   EV_DlogProgInfo::LoadBrdType[EV_DlogProgInfo::BUFSIZE]      = "";
char   EV_DlogProgInfo::OperFreq[EV_DlogProgInfo::BUFSIZE]         = "";
char   EV_DlogProgInfo::Package[EV_DlogProgInfo::BUFSIZE]          = "";
char   EV_DlogProgInfo::ProtectionCode[EV_DlogProgInfo::BUFSIZE]   = "";
char   EV_DlogProgInfo::RomCode[EV_DlogProgInfo::BUFSIZE]          = "";
char   EV_DlogProgInfo::Supervisor[EV_DlogProgInfo::BUFSIZE]       = "";
char   EV_DlogProgInfo::SystemName[EV_DlogProgInfo::BUFSIZE]       = "";
char   EV_DlogProgInfo::TargetName[EV_DlogProgInfo::BUFSIZE]       = "";
char   EV_DlogProgInfo::TestFacility[EV_DlogProgInfo::BUFSIZE]     = "";
char   EV_DlogProgInfo::TestFloor[EV_DlogProgInfo::BUFSIZE]        = "";
char   EV_DlogProgInfo::TestMode[EV_DlogProgInfo::BUFSIZE]         = "";
char   EV_DlogProgInfo::TestPhase[EV_DlogProgInfo::BUFSIZE]        = "";
char   EV_DlogProgInfo::TestSetup[EV_DlogProgInfo::BUFSIZE]        = "";
char   EV_DlogProgInfo::TestSpecName[EV_DlogProgInfo::BUFSIZE]     = "";
char   EV_DlogProgInfo::TestSpecRev[EV_DlogProgInfo::BUFSIZE]      = "";
char   EV_DlogProgInfo::TestTemp[EV_DlogProgInfo::BUFSIZE]         = "";
char   EV_DlogProgInfo::TesterSerNum[EV_DlogProgInfo::BUFSIZE]     = "";
char   EV_DlogProgInfo::UserText[EV_DlogProgInfo::BUFSIZE]         = "";
char   EV_DlogProgInfo::WaferMask[EV_DlogProgInfo::BUFSIZE]        = "";
char   EV_DlogProgInfo::WaferUserDesc[EV_DlogProgInfo::BUFSIZE]    = "";
char   EV_DlogProgInfo::ActiveWaferMapName[EV_DlogProgInfo::BUFSIZE] = "";
char   EV_DlogProgInfo::STDFFileName[EV_DlogProgInfo::BUFSIZE]     = "";
char   EV_DlogProgInfo::TstrTyp[EV_DlogProgInfo::BUFSIZE]     	  = "";
int    EV_DlogProgInfo::LotBurnInTime = 0;

char  EV_DlogProgInfo::HWBinName[EVX_MAX_HWBIN_SIZE][BUFSIZE] = {{""}};

char**		EV_DlogProgInfo::pinname_array = NULL;
int		EV_DlogProgInfo::pinname_array_size = 0;
uintptr_t* 	EV_DlogProgInfo::pingroup_array = NULL;
int		EV_DlogProgInfo::pingroup_array_size = 0;
LWORD*		EV_DlogProgInfo::pgid_to_group_lookup = NULL;
int		EV_DlogProgInfo::num_group_pgids = 0;

int    EV_DlogProgInfo::max_site = 0;
PgidCxnInfo** EV_DlogProgInfo::pgid_cxn_info_array = NULL;

ProgramControl* EV_DlogProgInfo::EVXDlogProgramControlPtr = NULL;
TestheadConnection* EV_DlogProgInfo::EVXDlogTestheadConnectionPtr = NULL;

boolean EV_DlogProgInfo::ExtendedDlog = FALSE;
boolean EV_DlogProgInfo::MulticolumnDlog = FALSE;
boolean EV_DlogProgInfo::UniformDlogUnitsScaling = FALSE;
boolean EV_DlogProgInfo::DlogAllSegmentInfo = FALSE;
int EV_DlogProgInfo::TestEvent = EV_DO_NOTHING;
ev_SiteInfo EV_DlogProgInfo::LoadedSites;
ev_SiteInfo EV_DlogProgInfo::SelectedSites;
int EV_DlogProgInfo::RunMode = EV_TP_LOAD;
boolean EV_DlogProgInfo::UpdateBreakout = FALSE;
boolean EV_DlogProgInfo::DlogPinsOpVar = FALSE;

boolean EV_DlogProgInfo::ProductionDoneOnce = FALSE;


//initialize all the static members of this "static class" to the default value as in
//the original code, this is to prepare evtc for each new session - yux -5/13/2003
void EV_DlogProgInfo::
InitDlogProgInfo()
{
    TransactionCount.Reset();

    TestProgName[0]     = '\0';
    UserName[0]         = '\0';
    TestProgFileName[0] = '\0';
    DeviceName[0]       = '\0';
    LotID[0]            = '\0';
    LotStartTime[0]     = '\0';
    SubLotID[0]         = '\0';
    LotStatus        = EV_NEW_TEST;
    LotType          = EV_PRE_BURN;
    LotDescription[0]   = '\0';
    ProductID[0]        = '\0';
    WaferID[0]          = '\0';
    FabID[0]            = '\0';
    PHID[0]             = '\0';
    StartTime[0]        = '\0';
    Shift[0]            = '\0';
    OperatorID[0]       = '\0';
    TesterName[0]       = '\0';
    TestHead         = 1;
    CustomerHeader[0]   = '\0';
    ActiveFlow[0]       = '\0';
    ActiveLoadBoard[0]  = '\0';
    ActiveTrigger[0]    = '\0';
    ProberHandler[0]    = '\0';
    SummaryHeader[0]    = '\0';
    TcName[0]           = '\0';
    TsName[0]           = '\0';
    DlgComment[0]       = '\0';
    SummaryComment[0]   = '\0';

    for (int i = 0; i <= ev_MaxSite; i++)
        SerialNumber[i] = 0;
    // Additional fields added for STDF MIR records, etc...
    ActiveLoadBrdName[0] = '\0';
    AuxDataFile[0]      = '\0';
    CardId[0]           = '\0';
    CardType[0]         = '\0';
    CommandMode[0]      = '\0';
    ContactorId[0]      = '\0';
    ContactorType[0]    = '\0';
    DIBType[0]          = '\0';
    DateCode[0]         = '\0';
    DesignRev[0]        = '\0';
    DispCode[0]         = '\0';
    EngrLotId[0]        = '\0';
    ExecDesc[0]         = '\0';
    ExtEquipId[0]       = '\0';
    ExtEquipType[0]     = '\0';
    FabWaferFrame[0]    = '\0';
    FabWaferId[0]       = '\0';
    FileNameRev[0]      = '\0';
    HandlerType[0]      = '\0';
    IfCableId[0]        = '\0';
    IfCableType[0]      = '\0';
    LaserId[0]          = '\0';
    LaserType[0]        = '\0';
    LoadBrdId[0]        = '\0';
    LoadBrdType[0]      = '\0';
    OperFreq[0]         = '\0';
    Package[0]          = '\0';
    ProtectionCode[0]   = '\0';
    RomCode[0]          = '\0';
    Supervisor[0]       = '\0';
    SystemName[0]       = '\0';
    TargetName[0]       = '\0';
    TestFacility[0]     = '\0';
    TestFloor[0]        = '\0';
    TestMode[0]         = '\0';
    TestPhase[0]        = '\0';
    TestSetup[0]        = '\0';
    TestSpecName[0]     = '\0';
    TestSpecRev[0]      = '\0';
    TestTemp[0]         = '\0';
    TesterSerNum[0]     = '\0';
    UserText[0]         = '\0';
    WaferMask[0]        = '\0';
    WaferUserDesc[0]    = '\0';
    ActiveWaferMapName[0] = '\0';
    TstrTyp[0]		= '\0';
    LotBurnInTime = 0;

    // This funciton gets called at ghost_cleanup.  Clear the HBIN_NAMES.	
    for (int idx=0; idx<EVX_MAX_HWBIN_SIZE; idx++) {
	strcpy(HWBinName[idx], "");
    }
}

TransCounter64 EV_DlogProgInfo::
UpdateProductionString(char* buf, const Expr* ee)
{
    if (ee != NULL)
    {
        TransCounter64 tc = ee->GetTransactionCount();
        if (tc > TransactionCount)
            // means this expr has changed since info was updated in the
            // datalogger.
        {
            buf[0] = '\0';
            const char* val = ee->GetValue(NATURAL_FORMAT);
            if (val != NULL)
                strncpy(buf, val, EV_DlogProgInfo::BUFSIZE-1);
            return tc;
        }
    }
    return TransactionCount;
}

TransCounter64 EV_DlogProgInfo::
UpdateProductionInt(int& val, const Expr* ee)
{
    if (ee != NULL)
    {
        TransCounter64 tc = ee->GetTransactionCount();
        if (tc > TransactionCount)
            // means this expr has changed since info was updated in the
            // datalogger.
        {
            val = ee->GetIntValue();
            return tc;
        }
    }
    return TransactionCount;
}

void EV_DlogProgInfo::
UpdateProductionInfo()
{
    TransCounter64 new_tc = 0;
    new_tc = MAX(new_tc,UpdateProductionString(TestProgName, EVO_TestProgData::GetProgNameExpr()));
    new_tc = MAX(new_tc,UpdateProductionString(UserName, EVO_TestProgData::GetUserExpr ()));
    new_tc = MAX(new_tc,UpdateProductionString(TestProgFileName, EVO_TestProgData::GetFileNameExpr()));
    new_tc = MAX(new_tc,UpdateProductionString(DeviceName, EVO_TestProgData::GetDeviceExpr ()));
    new_tc = MAX(new_tc,UpdateProductionString(LotID, EVO_TestProgData::GetLotIdExpr ()));
    new_tc = MAX(new_tc,UpdateProductionString(LotStartTime, EVO_TestProgData::GetLotStartTimeExpr ()));
    new_tc = MAX(new_tc,UpdateProductionString(SubLotID, EVO_TestProgData::GetSublotIdExpr ()));
    new_tc = MAX(new_tc,UpdateProductionInt(LotType, EVO_TestProgData::GetLotStatusBurnExpr ()));
    new_tc = MAX(new_tc,UpdateProductionString(LotDescription, EVO_TestProgData::GetLotDescExpr ()));
    new_tc = MAX(new_tc,UpdateProductionString(ProductID, EVO_TestProgData::GetProdIdExpr ()));
    new_tc = MAX(new_tc,UpdateProductionString(WaferID, EVO_TestProgData::GetWaferIdExpr ()));
    new_tc = MAX(new_tc,UpdateProductionString(FabID, EVO_TestProgData::GetFabIdExpr ()));
    new_tc = MAX(new_tc,UpdateProductionString(PHID, EVO_TestProgData::GetPHIdExpr ()));
    new_tc = MAX(new_tc,UpdateProductionString(StartTime, EVO_TestProgData::GetLoadTimeExpr ()));
    new_tc = MAX(new_tc,UpdateProductionString(Shift, EVO_TestProgData::GetShiftExpr ()));
    new_tc = MAX(new_tc,UpdateProductionString(OperatorID, EVO_TestProgData::GetOperatorExpr ()));
    new_tc = MAX(new_tc,UpdateProductionInt(TestHead, EVO_TestProgData::GetHeadExpr()));
    new_tc = MAX(new_tc,UpdateProductionString(CustomerHeader, EVO_TestProgData::GetDlgHeaderExpr ()));
    new_tc = MAX(new_tc,UpdateProductionString(ActiveFlow, EVO_TestProgData::GetActiveFlowNameExpr()));
    new_tc = MAX(new_tc,UpdateProductionString(ActiveLoadBoard, EVO_TestProgData::GetActiveLoadboardExpr()));
    // Need to add ActiveTrigger - NOT part of TestProgData.
    new_tc = MAX(new_tc,UpdateProductionString(ProberHandler, EVO_TestProgData::GetPHIdExpr ()));
    new_tc = MAX(new_tc,UpdateProductionString(DlgComment, EVO_TestProgData::GetDlgCommentExpr ()));
    new_tc = MAX(new_tc,UpdateProductionString(SummaryHeader, EVO_TestProgData::GetSumHeaderExpr ()));
    new_tc = MAX(new_tc,UpdateProductionString(SummaryComment, EVO_TestProgData::GetSumCommentExpr ()));
    new_tc = MAX(new_tc,UpdateProductionString(TsName, EVO_TestProgData::GetTsNameExpr ()));
    new_tc = MAX(new_tc,UpdateProductionString(TcName, EVO_TestProgData::GetTcNameExpr ()));
    new_tc = MAX(new_tc,UpdateProductionString(TesterName, EVO_TestProgData::GetTsNameExpr ())); // ???

    new_tc = MAX(new_tc,UpdateProductionString(ActiveLoadBrdName, EVO_TestProgData::GetActiveLoadBrdName ()));
    new_tc = MAX(new_tc,UpdateProductionString(AuxDataFile, EVO_TestProgData::GetAuxDataFile ()));
    new_tc = MAX(new_tc,UpdateProductionString(CardId, EVO_TestProgData::GetCardId ()));
    new_tc = MAX(new_tc,UpdateProductionString(CardType, EVO_TestProgData::GetCardType ()));
    new_tc = MAX(new_tc,UpdateProductionString(CommandMode, EVO_TestProgData::GetCommandMode ()));
    new_tc = MAX(new_tc,UpdateProductionString(ContactorId, EVO_TestProgData::GetContactorId ()));
    new_tc = MAX(new_tc,UpdateProductionString(ContactorType, EVO_TestProgData::GetContactorType ()));
    new_tc = MAX(new_tc,UpdateProductionString(DIBType, EVO_TestProgData::GetDIBType ()));
    new_tc = MAX(new_tc,UpdateProductionString(DateCode, EVO_TestProgData::GetDateCode ()));
    new_tc = MAX(new_tc,UpdateProductionString(DesignRev, EVO_TestProgData::GetDesignRev ()));
    new_tc = MAX(new_tc,UpdateProductionString(DispCode, EVO_TestProgData::GetDispCode ()));
    new_tc = MAX(new_tc,UpdateProductionString(EngrLotId, EVO_TestProgData::GetEngrLotId ()));
    new_tc = MAX(new_tc,UpdateProductionString(ExecDesc, EVO_TestProgData::GetExecDesc ()));
    new_tc = MAX(new_tc,UpdateProductionString(ExtEquipId, EVO_TestProgData::GetExtEquipId ()));
    new_tc = MAX(new_tc,UpdateProductionString(ExtEquipType, EVO_TestProgData::GetExtEquipType ()));
    new_tc = MAX(new_tc,UpdateProductionString(FabWaferFrame, EVO_TestProgData::GetFabWaferFrame ()));
    new_tc = MAX(new_tc,UpdateProductionString(FabWaferId, EVO_TestProgData::GetFabWaferId ()));
    new_tc = MAX(new_tc,UpdateProductionString(FileNameRev, EVO_TestProgData::GetFileNameRev ()));
    new_tc = MAX(new_tc,UpdateProductionString(HandlerType, EVO_TestProgData::GetHandlerType ()));
    new_tc = MAX(new_tc,UpdateProductionString(IfCableId, EVO_TestProgData::GetIfCableId ()));
    new_tc = MAX(new_tc,UpdateProductionString(IfCableType, EVO_TestProgData::GetIfCableType ()));
    new_tc = MAX(new_tc,UpdateProductionString(LaserId, EVO_TestProgData::GetLaserId ()));
    new_tc = MAX(new_tc,UpdateProductionString(LaserType, EVO_TestProgData::GetLaserType ()));
    new_tc = MAX(new_tc,UpdateProductionString(LoadBrdId, EVO_TestProgData::GetLoadBrdId ()));
    new_tc = MAX(new_tc,UpdateProductionString(LoadBrdType, EVO_TestProgData::GetLoadBrdType ()));
    new_tc = MAX(new_tc,UpdateProductionString(OperFreq, EVO_TestProgData::GetOperFreq ()));
    new_tc = MAX(new_tc,UpdateProductionString(Package, EVO_TestProgData::GetPackage ()));
    new_tc = MAX(new_tc,UpdateProductionString(ProtectionCode, EVO_TestProgData::GetProtectionCode ()));
    new_tc = MAX(new_tc,UpdateProductionString(RomCode, EVO_TestProgData::GetRomCode ()));
    new_tc = MAX(new_tc,UpdateProductionString(Supervisor, EVO_TestProgData::GetSupervisor ()));
    new_tc = MAX(new_tc,UpdateProductionString(SystemName, EVO_TestProgData::GetSystemName ()));
    new_tc = MAX(new_tc,UpdateProductionString(TargetName, EVO_TestProgData::GetTargetName ()));
    new_tc = MAX(new_tc,UpdateProductionString(TestFacility, EVO_TestProgData::GetTestFacility ()));
    new_tc = MAX(new_tc,UpdateProductionString(TestFloor, EVO_TestProgData::GetTestFloor ()));
    new_tc = MAX(new_tc,UpdateProductionString(TestMode, EVO_TestProgData::GetTestMode ()));
    new_tc = MAX(new_tc,UpdateProductionString(TestPhase, EVO_TestProgData::GetTestPhase ()));
    new_tc = MAX(new_tc,UpdateProductionString(TestSetup, EVO_TestProgData::GetTestSetup ()));
    new_tc = MAX(new_tc,UpdateProductionString(TestSpecName, EVO_TestProgData::GetTestSpecName ()));
    new_tc = MAX(new_tc,UpdateProductionString(TestSpecRev, EVO_TestProgData::GetTestSpecRev ()));
    new_tc = MAX(new_tc,UpdateProductionString(TestTemp, EVO_TestProgData::GetTestTemp ()));
    new_tc = MAX(new_tc,UpdateProductionString(TesterSerNum, EVO_TestProgData::GetTesterSerNum ()));
    new_tc = MAX(new_tc,UpdateProductionString(UserText, EVO_TestProgData::GetUserText ()));
    new_tc = MAX(new_tc,UpdateProductionString(WaferMask, EVO_TestProgData::GetWaferMask ()));
    new_tc = MAX(new_tc,UpdateProductionString(WaferUserDesc, EVO_TestProgData::GetWaferUserDesc ()));
    new_tc = MAX(new_tc,UpdateProductionString(ActiveWaferMapName, EVO_TestProgData::GetActiveWaferMapName()));
    new_tc = MAX(new_tc,UpdateProductionInt(LotBurnInTime, EVO_TestProgData::GetLotBurnInTimeExpr()));
    new_tc = MAX(new_tc,UpdateProductionString(TstrTyp, EVO_TestProgData::GetTesterTypeExpr()));
    
    for (int idx=0; idx<EVX_MAX_HWBIN_SIZE; idx++) {
	new_tc = MAX(new_tc,UpdateProductionString(HWBinName[idx], EVO_TestProgData::GetHWBinNameExpr(idx)));
    }

    // ActiveTrigger isn't part of TestProgData.  For now we'll just use the
    // "brute force" method to retrieve it...
    const char *trigname = NULL;
    BaseSymbol *trig = EV_CURTP->GetActiveTrigger();
    if (trig == NULL || (trigname = trig->GetName()) == NULL)
        ActiveTrigger[0] = '\0';
    else
        strncpy(ActiveTrigger, trigname, EV_DlogProgInfo::BUFSIZE-1);

    LoadedSites = EV_CURTP -> GetLoadedSites();
    ExtendedDlog = EV_CURTP -> GetExtendedDlog();
    MulticolumnDlog = EV_CURTP -> GetMulticolumnDlog();
    UniformDlogUnitsScaling = EV_CURTP -> GetUniformDlogUnitsScaling();
    DlogAllSegmentInfo = EV_CURTP -> GetDlogAllSegmentInfo();

    STDFFileName[0] = '\0';
    if (TR_SymbolExists("STDF_filename")) {
        Expr Test_Options("STDF_filename");
	const char *str = Test_Options.GetValue(NATURAL_FORMAT);
	if (str != NULL)
            strcpy(STDFFileName, str);
    }

    TransactionCount = new_tc;
// if (ProductionDoneOnce) fprintf(stdout, "Incremental update to datalog production cache.\n");
    ProductionDoneOnce = TRUE;
}

void EV_DlogProgInfo::
UpdateRuntimeInfo()
{
			/* There is a dirty system in evtc that should update the production
			   stuff but it won't call it on an empty program, so this transfers
			   the defaults from TestProgData to here. */
    if (ProductionDoneOnce == FALSE)
	UpdateProductionInfo();

    TestEvent = (int) EV_CURTP -> CheckEventTrigger(EV_TEST_DLOG);
    SelectedSites = EV_CURTP -> GetSelectedSites();
    RunMode = (int) EV_CURTP -> GetRunMode();
    UpdateBreakout = EV_CURTP -> GetUpdateBreakout();
			/* This is used as a backdoor test mechanism for our ASCII datalogger */
    DlogPinsOpVar = FALSE;
    if (TR_SymbolExists("DLOGPINS")) {
	Expr Test_Options("DLOGPINS");
        if (strcmp("TRUE", Test_Options.GetValue(NATURAL_FORMAT)) == 0)
	    DlogPinsOpVar = TRUE;
    }
}

const char* EV_DlogProgInfo::
GetTestProgName()
{
    return ((const char*)TestProgName);
}

const char* EV_DlogProgInfo::
GetTestProgFileName()
{
    return (const char *)TestProgFileName;
}

const char* EV_DlogProgInfo::
GetDeviceName()
{
    return (const char *)DeviceName;
}

const char* EV_DlogProgInfo::
GetLotID()
{
    return (const char *)LotID;

}


const char* EV_DlogProgInfo::
GetUserName()
{
    return (const char *)UserName;
}

const char* EV_DlogProgInfo::
GetSubLotID()
{
    return (const char *)SubLotID;
}

const char* EV_DlogProgInfo::
GetLotStatus()
{
    return EV_Name_Lot_Test((EV_LOT_TEST)LotStatus);
}

const char* EV_DlogProgInfo::
GetLotType()
{
    return EV_Name_Lot_Burn((EV_LOT_BURN)LotType);
}

const char* EV_DlogProgInfo::
GetLotDescription()
{
    return (const char *)LotDescription;
}

const char* EV_DlogProgInfo::
GetProductID()
{
    return (const char *)ProductID;
}

const char* EV_DlogProgInfo::
GetFabID()
{
    return (const char *)FabID;
}
const char* EV_DlogProgInfo::
GetWaferID()
{
    return (const char *)WaferID;
}
const char* EV_DlogProgInfo::
GetShift()
{
    return (const char *)Shift;
}


const char* EV_DlogProgInfo::
GetOperatorID()
{
    return (const char *)OperatorID;
}

const char* EV_DlogProgInfo::
GetSummaryHeader()
{
    return (const char *)SummaryHeader;
}

const char* EV_DlogProgInfo::
GetActiveFlow()
{
    return (const char *)ActiveFlow;
}

const char* EV_DlogProgInfo::
GetActiveLoadBoard()
{
    return (const char *)ActiveLoadBoard;
}
const char* EV_DlogProgInfo::
GetProberHandler()
{
    return (const char *)ProberHandler;
}

int EV_DlogProgInfo::
GetTestHead()
{
    // Testheads stored in TestProgData start at 0, but dataloggers expect
    // testhead numbering to start at 1...
    return TestHead + 1;
}

void EV_DlogProgInfo::
FreeCachedPinInfo()
{
  PgidCxnInfo* cxn_info;
  char* pinname;
  int i;  

  // Deallocate any previously cached pin group data.  
  if(pingroup_array && (pingroup_array_size > 0))
    {
      EV_DlogPgid **PGArr = (EV_DlogPgid **)pingroup_array;
      for(i = 0; i < pingroup_array_size ; i++)
        {
          if(PGArr[i] != NULL) {
            delete(PGArr[i]);
	    PGArr[i] = NULL;
	  }
        }

      free(pingroup_array);

      if (pgid_to_group_lookup != NULL)
         delete [] pgid_to_group_lookup;

      pingroup_array_size = 0;
      pingroup_array = NULL;
      pgid_to_group_lookup = NULL;
      num_group_pgids = 0;
    }

  // Deallocate any previously cached pin name data.
  if(pinname_array && (pinname_array_size > 0))
    {
      for(i = 0; i < pinname_array_size ; i++)
        {
          pinname = (char*)pinname_array[i];
          if(pinname)
            free(pinname);        

          // Free the cxn info array as needed
          if(pgid_cxn_info_array)
            {
              cxn_info = (PgidCxnInfo*)pgid_cxn_info_array[i];
              if(cxn_info)
                {
                  pgid_cxn_info_array[i] = 0;
                  delete cxn_info;
                }          
            }
        }
          
      if(pgid_cxn_info_array)
        free(pgid_cxn_info_array);      

      free(pinname_array);

      pinname_array_size = 0;
      pinname_array = NULL;
    }  
}



void EV_DlogProgInfo::ReleaseProgInfo()
{
  FreeCachedPinInfo();
  
  if(EVXDlogProgramControlPtr)
    {
      delete EVXDlogProgramControlPtr;
      EVXDlogProgramControlPtr = NULL;
    }

  if(EVXDlogTestheadConnectionPtr)
    {
      delete EVXDlogTestheadConnectionPtr;
      EVXDlogTestheadConnectionPtr = NULL;
    }
}

const char *EV_DlogProgInfo::
GetCachedPinName(int pgid)
{
    if(pgid >= 0) {
	if (IS_PIN(pgid) && pinname_array && (pinname_array_size > 0) && (pgid < pinname_array_size)) {
            return((char*)pinname_array[pgid]);
        }
        else if(IS_PGID(pgid) && pingroup_array && (pingroup_array_size > 0)) {
	    int idx = pgid - EV_GROUP_START;
	    if ((idx >= 0) && (idx < num_group_pgids)) {
	    	EV_DlogPgid **PGArr = (EV_DlogPgid **)pingroup_array;
	    	LWORD *Id2Idx = pgid_to_group_lookup;
		LWORD gpidx = Id2Idx[idx];
		if ((gpidx >= 0) && (gpidx < pingroup_array_size))
		    return PGArr[gpidx] -> GetName();
	    }
        }
    }
  
    return(NULL);
}





// Caches all pgid connection information.
PgidCxnInfo::PgidCxnInfo(int pgid)
{
  int cxn_index, i;

  my_pgid = pgid;
  num_cxns = 0;

  Loadboard *AdptrBd = (Loadboard*)EV_CURTP->GetActiveLoadboard();
  PackagePin *PinPtr = NULL;

  cxn_names = NULL;
  for(i=0 ; i <= MAX_SITES ; i++)
    cxn_tcstrs[i] = NULL;

  // Check site info...
  int num_sites = AdptrBd->GetMaxSite();
  ev_SiteInfo &LoadedSites = EV_CURTP->GetLoadedSites();
  ev_SiteIterator nSites (&LoadedSites);

  // Look up pin info and cache it all...
  PinPtr = AdptrBd->GetPin(pgid, TRUE);
  if (PinPtr && PinPtr->GetPinName())
    {
      num_cxns = PinPtr->GetNumConnections();
      if(num_cxns < 0)
        num_cxns = 0;

      // Connections were found for this pin, cache the connection info.
      if(num_cxns)
        {
          // Allocate array space for all of the entries...
          cxn_names = (char**)calloc(num_cxns, sizeof(char*));
          
          for(i=0 ; i <= MAX_SITES ; i++)
            cxn_tcstrs[i] = (char**)calloc(num_cxns, sizeof(char*));
          
          // Loop over all connections to this pin...
          for(cxn_index = 0; cxn_index < num_cxns; cxn_index++)
            {
              Connection *ConnectionPtr = PinPtr->GetConnection(cxn_index);
              if (ConnectionPtr && (ConnectionPtr->GetPgid() >= 0))
                {
                  // Each connection has only 1 name
                  setCxnName(cxn_index, ConnectionPtr->GetName());                     
                  
                  for (ev_SiteNumber site = nSites.Start(); !nSites.Done(); site = nSites.Next())
                    {
                      // Cache the TCStr at this site, and the connection name
                      setTCStr(site, cxn_index, (char*)ConnectionPtr->GetTCStr(site));
                    }                              
                }
            }
        }
    }
}

PgidCxnInfo::~PgidCxnInfo()
{
  int i,j;
  char *name;
  char** array;

  // Deallocate array space for all of the entries...
  for(j=0 ; j < num_cxns ; j++)
    {
      if(cxn_names[j])
        {
          name = (char*)cxn_names[j];
          free(name);
          cxn_names[j] = 0;
        }
    }        
  free(cxn_names);
  cxn_names = NULL;

  for(i=0 ; i <= MAX_SITES ; i++)
    {
      if(cxn_tcstrs[i])
        {
          array = cxn_tcstrs[i];
          for(j=0 ; j < num_cxns ; j++)
            {
              name = (char*)array[j];
              array[j] = 0;

              if(name)
                free(name);  
            }

          free(cxn_tcstrs[i]);
          cxn_tcstrs[i] = 0;
        }      
    }    

}

void PgidCxnInfo::dump(FILE* file)
{
  int i,j;
  const char* cxn;

  fprintf(file, "********** PgidCxnInfo dump ****************\n");

  fprintf(file, "  my_pgid : %i              Pin:[%s]\n", my_pgid, \
          EV_DlogProgInfo::GetCachedPinName(my_pgid) ? EV_DlogProgInfo::GetCachedPinName(my_pgid) : "NULL");

  fprintf(file, "  num_cxns: %i\n", num_cxns);
  for(i=0 ; i < num_cxns ; i++)
    {
      cxn = getCxnName(i);
      if(!cxn)
        cxn = "NULL";
      else if(!strcmp(cxn, ""))
        cxn = "connection not named";
              
      fprintf(file, "     (cxn %i of %i): [%s]\n", i+1, num_cxns, cxn);      
    }

  for(i=0 ; i <= MAX_SITES ; i++)
    {
      if(cxn_tcstrs[i])
        {
           for(j=0 ; j < num_cxns ; j++)
            {
              cxn = getTCStr(i, j);
              if(cxn)
                fprintf(file, "          TCString (site:%i, cxn %i of %i) : [%s]\n", i, j+1, num_cxns, cxn);                 
            }
        }
    }

  fprintf(file, "\n");  
}

char* PgidCxnInfo::getTCStr(int site, int cxn_num)
{
  char** array = cxn_tcstrs[site];

  return((char*)array[cxn_num]);
}

void PgidCxnInfo::setTCStr(int site, int cxn_num, const char* str)
{
  char** array = cxn_tcstrs[site];
  char* name;

  if(cxn_num < num_cxns)
    {  
      if(array[cxn_num])
        {
          name = (char*)array[cxn_num];
          free(name);
          array[cxn_num] = 0;
        }
      
      if(str)
        array[cxn_num] = strdup(str);
    }
}

void PgidCxnInfo::setCxnName(int cxn_num, const char* cxn_name)
{
  if(cxn_num < num_cxns)
    {
      char* name = (char*)cxn_names[cxn_num];
      if(name)
        {
          free(name);
          cxn_names[cxn_num] = 0;
        }
      
      if(cxn_name)
        cxn_names[cxn_num] = strdup(cxn_name);    
    }
}

char* PgidCxnInfo::getCxnName(int cxn_num)
{
  if(cxn_num < num_cxns)
    return((char*)cxn_names[cxn_num]);
  
  return(NULL);
}


/* ***************************************************************************** */

EV_DlogPgid::
EV_DlogPgid(int pgid, const char *name) : Pgid(-1), Name(NULL), NPins(0), Pins(NULL)
{
    SetPgid(pgid, name);
}

EV_DlogPgid::
EV_DlogPgid(const EV_DlogPgid &other) : Pgid(-1), Name(NULL), NPins(0), Pins(NULL)
{
    *this = other;
}

EV_DlogPgid::
~EV_DlogPgid()
{
    Zap();
}

EV_DlogPgid &EV_DlogPgid::
operator = (const EV_DlogPgid &other)
{
	if (this==&other) return *this;
    Zap();
    if (other.Valid()) {
	Name = strdup(other.Name);
	NPins = other.NPins;
	Pgid = other.Pgid;
	Pins = new int[NPins];
	memcpy(Pins, other.Pins, NPins * sizeof(int));
    }
    return *this;
}

void EV_DlogPgid::
Zap()
{
    if (Name != NULL) {
	free( Name );
	Name = NULL;
    }
    if (Pins != NULL) {
	delete[] Pins;
	Pins = NULL;
    }
    NPins = 0;
    Pgid = -1;
}

const char *EV_DlogPgid::
GetName() const
{
    if (Name != NULL)
	return Name;
    return "";
}

void EV_DlogPgid::
SetPgid(int pgid, const char *name)
{
    Zap();
    Pgid = pgid;
    EV_Pgid RPgid = pgid;
    if (IS_PIN(pgid)) {
	const char *nm = name;
        if ((name == NULL) && (pgid >= 0) && (pgid < EV_DlogProgInfo::pinname_array_size)) {
	    const char **arr = (const char **)EV_DlogProgInfo::pinname_array;
            if (arr[pgid] != NULL)
                nm = arr[pgid];
	}
	if (nm != NULL)
	    Name = strdup(nm);
	Pins = new int[1];
	if (Pins != NULL) {
	    *Pins = pgid;
	    NPins = 1;
	}
    }
    else if (IS_PGID(pgid)) {
	const char *nm = (name != NULL) ? name : RPgid.GetName();
	if (nm != NULL)
	    Name = strdup(nm);
	int npins;
	int *pins = RPgid.GetPinList(npins);
	if (npins > 0) {
	    Pins = new int[npins];
	    if (Pins != NULL) {
	    	memcpy(Pins, pins, npins * sizeof(int));
	    	NPins = npins;
	    }
	}
    }
}

boolean EV_DlogPgid::
Valid() const
{
    return (IS_PIN(Pgid) || IS_PGID(Pgid)) ? TRUE : FALSE;
}

int EV_DlogPgid::
GetPgid() const
{
    return Pgid;
}

//
// Local Variables:
// c-file-style: "envision"
// End:
//

