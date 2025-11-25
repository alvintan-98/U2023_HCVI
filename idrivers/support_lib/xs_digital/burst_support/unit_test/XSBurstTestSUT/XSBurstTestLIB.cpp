// Copyright (C) LTX-Credence Corporation 2015
//               ALL RIGHTS RESERVED

#include <unit_test/LtxUtso.h>
#include <TIPattern.hxx>
#include <XS_PatternExec.h>
#include <dev/UTLDigitalSupport.h>
#include "hwp.h"
#include "PatSetup.hxx"
#include "UTL_ModelInterface.h"

#include <iostream>

//------------------------------------------------------------------------------
//------------------------------------------------------------------------------
namespace {

    unsigned int digital_typeid = UTLPatternSupport::GetDigitalTypeId("FX");

    //----------------------------------------------------------------------------
    class TestMsg 
    {
    public:
        TestMsg(const char* msg) : _msg(msg) {
            std::cout << "-----------------------------" << std::endl;
            std::cout << "Entering TEST(" << _msg << ")" << std::endl;
        }

        ~TestMsg() {
            std::cout << "Exiting  TEST(" << _msg << ")" << std::endl;
        }
    private:
        const char* _msg;
    };

    //----------------------------------------------------------------------------
    bool IsDebug() {
        static bool isDebug = !!::getenv("XS_BURST_SUT_DEBUG");
        return isDebug;
    }

    //----------------------------------------------------------------------------
    const std::vector<std::string> TestGroupStrings = {

        // positive tests first
        "BurstTest_evX1_DPM_pos",
        "BurstTest_evX2_DPM_pos",
        "BurstTest_evX1_CPM_pos",

        // negative tests last
        "BurstTest_evX1_DPM_neg",

        "InvalidTestGroup"
    };

    enum TestGroupEnum { 
        BurstTest_evX1_DPM_pos,
        BurstTest_evX2_DPM_pos,
        BurstTest_evX1_CPM_pos,

        BurstTest_evX1_DPM_neg,

        InvalidTestGroup
    };

}; // namespace

//------------------------------------------------------------------------------
//------------------------------------------------------------------------------
#define _BurstTest_evX1_DPM_pos         1
#define _BurstTest_evX2_DPM_pos         1
#define _BurstTest_evX1_CPM_pos         1
#define _BurstTest_evX1_DPM_neg         1
#define _BurstTest_resource_report      1

//------------------------------------------------------------------------------
//------------------------------------------------------------------------------
class CommonTest
{
public:
    static void SetTestGroup(TestGroupEnum testGroup) { m_TestGroup = testGroup; }

protected:
    CommonTest() : m_ClassName("BadClassName") {}

    void EntryMessage(const char *className);

    struct DigitalBurstModesData
    {
        DigitalBurstModesData() 
            : ignore_count(-2), stop_on_count(-2), collect_size(-2), 
              collect_mode(DIGITAL_COLLECT_MODE(-2)),
              dlog_enable(false), num_slices(1)
        {}

        int ignore_count;
        int stop_on_count;
        int collect_size;
        DIGITAL_COLLECT_MODE collect_mode;
        bool dlog_enable;
        int num_slices;
    };

    struct PatternSequenceData
    {
        PatternSequenceData() 
            : pat("InvalidPattern"), em(EVP_END_EXECUTE_MODE), lt(XS_NullLaunch), 
              st_offset(-2), sp_offset(-2), dpm_count(-2), num_slices(1)
        {}

        UTL::StringS pat;
        EVP_ExecutionMode em;
        unsigned int lt; // cast from XS_AG_launch_type
        int st_offset;
        int sp_offset;
        int dpm_count;
        int num_slices;
    };

    virtual void GetExpectedDigitalBurstModesData(DigitalBurstModesData &dbmd) {}
    virtual void GetExpectedPatternSequenceData(int index, PatternSequenceData &psd) {}
    virtual void GetExternalResult(TMResultM res = TM_PASS, DIGITAL_COLLECT_MODE cmode = DIGITAL_COLLECT_MODE(-1), int ncollect = -1);

    void ValidateDigitalBurstModes();
    void ValidatePatternSequenceData(int size);

    int GetPatternSize(const UTL::StringS pat);

    void DebugDump();

    static TestGroupEnum m_TestGroup;

private:

    std::string m_ClassName;

    XS_FX_PatternExec *GetActivePatternExecPtr();
    UTLPatternSupport GetPatternSupportFromPattern(const UTL::StringS pat);
};

TestGroupEnum CommonTest::m_TestGroup = TestGroupEnum::InvalidTestGroup;


void CommonTest::EntryMessage(const char *className) 
{ 
    std::cout << "  " << className << std::endl; 
    m_ClassName = className;
}

void CommonTest::GetExternalResult(TMResultM res, DIGITAL_COLLECT_MODE cmode, int ncollect)
{
    IMPORT_UT_CONTEXT();

    DigitalPatternInfoStruct patternInfo = DIGITAL.GetPatternInfo();
    if ((res == TM_FAIL) && (cmode >= 0) && (cmode < DIGITAL_COLLECT_COMPARE) && (ncollect > 0)) {
        CHECK(patternInfo.NumRecords > 0);
        CHECK(patternInfo.NumRecords <= ncollect);
        CHECK(patternInfo.Burst != UTL_VOID);
        CHECK(patternInfo.Setup != UTL_VOID);
        CHECK(patternInfo.BurstName != UTL_VOID);
        CHECK(patternInfo.Mode == cmode);
        CHECK(patternInfo.Result != UTL_VOID);
        CHECK(patternInfo.Count != UTL_VOID);
        CHECK(patternInfo.VecOffset != UTL_VOID);
        CHECK(patternInfo.SourceFile != UTL_VOID);
        CHECK(patternInfo.SourceLine != UTL_VOID);
        CHECK(patternInfo.ScanRegister != UTL_VOID);
        CHECK(patternInfo.ScanBit != UTL_VOID);

        if ((cmode == DIGITAL_COLLECT_PIN_FAILS) || (cmode == DIGITAL_COLLECT_ALL_PINS)) {
            DigitalPatternPinStruct patternPinInfo = DIGITAL.GetPatternPinInfo();
            CHECK(patternPinInfo.NumRecords == patternInfo.NumRecords);
            CHECK(patternPinInfo.Pins != UTL_VOID);
            CHECK(patternPinInfo.FailingPinsCount != UTL_VOID);
            CHECK(patternPinInfo.PinStatus != UTL_VOID);
        }
        else {
            DigitalPatternPinStruct patternPinInfo = DIGITAL.GetPatternPinInfo();
            CHECK(patternPinInfo.NumRecords == 0);
            CHECK(patternPinInfo.Pins != UTL_VOID);
            CHECK(patternPinInfo.FailingPinsCount == UTL_VOID);
            CHECK(patternPinInfo.PinStatus != UTL_VOID);
        }

        IntM numPatInfoRecs = DIGITAL.GetNumPatternInfoRecs();
        CHECK(numPatInfoRecs == patternInfo.NumRecords);
    }
    else {
        CHECK(patternInfo.NumRecords == 0);
        CHECK(patternInfo.Burst == UTL_VOID);
        CHECK(patternInfo.Setup == UTL_VOID);
        CHECK(patternInfo.BurstName == UTL_VOID);
        CHECK(patternInfo.Mode == UTL_VOID);
        CHECK(patternInfo.Result == TM_NOTEST);
        CHECK(patternInfo.Count == UTL_VOID);
        CHECK(patternInfo.VecOffset == UTL_VOID);
        CHECK(patternInfo.SourceFile == UTL_VOID);
        CHECK(patternInfo.SourceLine == UTL_VOID);
        CHECK(patternInfo.ScanRegister == UTL_VOID);
        CHECK(patternInfo.ScanBit == UTL_VOID);

        DigitalPatternPinStruct patternPinInfo = DIGITAL.GetPatternPinInfo();
        CHECK(patternPinInfo.NumRecords == 0);
        CHECK(patternPinInfo.Pins == UTL_VOID);
        CHECK(patternPinInfo.FailingPinsCount == UTL_VOID);
        CHECK(patternPinInfo.PinStatus == UTL_VOID);

        IntM numPatInfoRecs = DIGITAL.GetNumPatternInfoRecs();
        CHECK(numPatInfoRecs == 0);
    }

    DIGITAL.WaitForPattern();

    DigitalPatternStatusM patternStatus;
    DIGITAL.ReadPatternStatus (patternStatus);
    CHECK(patternStatus == DIGITAL_PATTERN_IDLE);

    DIGITAL.ReadPatternStatus(patternStatus, DIGITAL_PATTERN_IDLE);
    CHECK(patternStatus == DIGITAL_PATTERN_IDLE);

    DIGITAL.ReadPatternStatus(patternStatus, DIGITAL_PATTERN_RUNNING);
    CHECK(patternStatus == DIGITAL_PATTERN_RUNNING);

    DIGITAL.ReadPatternStatus(patternStatus, DIGITAL_PATTERN_KAP);
    CHECK(patternStatus == DIGITAL_PATTERN_KAP);

    DIGITAL.AbortPattern();
}

void CommonTest::DebugDump()
{
    IMPORT_UT_CONTEXT();

    std::stringstream ss;
    ss << "DebugDump_" << TestGroupStrings[m_TestGroup] << "_" << m_ClassName << ".txt";
    FILE *fp = fopen(ss.str().c_str(), "w");
    CHECK(fp != NULL);
    XS_FX_PatternExec* xs_pattern_exec_ptr(GetActivePatternExecPtr());
    xs_pattern_exec_ptr->DebugDump(fp, 0);

    fclose(fp);
}

int CommonTest::GetPatternSize(const UTL::StringS pat)
{
    IMPORT_UT_CONTEXT();

    UTLPatternSupport patSupport(GetPatternSupportFromPattern(pat));
    UTLDigitalSliceIter dsIter(patSupport.GetDigitalSliceIter());

    int patternSize(0);
    for (dsIter.Begin(); !dsIter.End(); ++dsIter) {
        UTLDigitalSlice slice(*dsIter);
        UTLPatternType cpatType(XS_CPM_PAT, digital_typeid, slice.GetDataRatio());
        UTLPatternType dpatType(XS_DPM_PAT, digital_typeid, slice.GetDataRatio());
        UTLInstrPatVarSupport cpat_translv = patSupport.GetTranslatedPatternVar(slice, cpatType);
        UTLInstrPatVarSupport dpat_translv = patSupport.GetTranslatedPatternVar(slice, dpatType);
        if (cpat_translv.Valid()) {
            XS_PatternLV *xs_patternlv_ptr = XS_PatternLVManager::Instance () -> GetPatternLV (cpat_translv.GetID());
            CHECK(xs_patternlv_ptr != NULL);
            patternSize += xs_patternlv_ptr -> GetPatternSize();
        }
        if (dpat_translv.Valid()) {
            XS_PatternLV *xs_patternlv_ptr = XS_PatternLVManager::Instance()->GetPatternLV(dpat_translv.GetID());
            CHECK(xs_patternlv_ptr != NULL);
            patternSize += xs_patternlv_ptr -> GetPatternSize();
        }
    }
    return patternSize;
}

void CommonTest::ValidateDigitalBurstModes()
{
    IMPORT_UT_CONTEXT();
    
    XS_FX_PatternExec* xs_pattern_exec_ptr(GetActivePatternExecPtr());
    CHECK(xs_pattern_exec_ptr != NULL);

    int burstId(UTLBurstExecSupport::GetActiveBurstId());
    UTLBurstExecSupport burst(burstId);
    UTLDigitalSliceIter dsIter = burst.GetDigitalSliceIter();

    DigitalBurstModesData dbmd_exp;
    GetExpectedDigitalBurstModesData(dbmd_exp);

    // logic hidden from the user
    if (dbmd_exp.ignore_count < 0) {
        dbmd_exp.ignore_count = 0;
    }

    // logic hidden from the user
    if (dbmd_exp.dlog_enable == false) {
        dbmd_exp.collect_size = 0;
    }

    // logic hidden from the user
    switch (dbmd_exp.collect_mode) {
    case DIGITAL_COLLECT_PIN_FAILS :
    case DIGITAL_COLLECT_ALL_PINS :
    case DIGITAL_COLLECT_COMPARE :
        if (dbmd_exp.collect_size == 0)
            dbmd_exp.collect_mode = DIGITAL_COLLECT_PATTERN;
        break;
    default:
        break;
    }

    int num_slices(0);
    for (dsIter.Begin(); !dsIter.End(); ++dsIter) {
        ++num_slices;
        UTLDigitalSlice slice(*dsIter);
        int sliceID = static_cast<int>(*dsIter);

        DigitalBurstModesData dbmd_act;

        dbmd_act.collect_size  = burst.GetActiveDatalogSize();
        dbmd_act.ignore_count  = burst.GetIgnoreCount(slice);
        dbmd_act.stop_on_count = burst.GetStopOnCount(slice);
        dbmd_act.collect_mode  = burst.GetActiveDatalogMode();
        dbmd_act.dlog_enable   = dbmd_exp.dlog_enable; // This is indirectly tested via collect_mode

        CHECK_EQUAL(dbmd_exp.collect_size  ,dbmd_act.collect_size);
        CHECK_EQUAL(dbmd_exp.ignore_count  ,dbmd_act.ignore_count);
        CHECK_EQUAL(dbmd_exp.stop_on_count ,dbmd_act.stop_on_count);
        CHECK_EQUAL(dbmd_exp.collect_mode  ,dbmd_act.collect_mode);
        CHECK_EQUAL(dbmd_exp.dlog_enable   ,dbmd_act.dlog_enable);
    }
    CHECK_EQUAL(dbmd_exp.num_slices ,num_slices); // This will change with MTD patterns
}

void CommonTest::ValidatePatternSequenceData(int size)
{
    IMPORT_UT_CONTEXT();

    XS_FX_PatternExec* xs_pattern_exec_ptr(GetActivePatternExecPtr());
    CHECK(xs_pattern_exec_ptr != NULL);

    XS_FX_SequenceDataTable* pSeqDataTable = xs_pattern_exec_ptr->GetActiveSequenceDataTable();
    CHECK(pSeqDataTable != NULL);

    int burstId(UTLBurstExecSupport::GetActiveBurstId());

    UTLBurstExecSupport burst(burstId);
    UTLDigitalSliceIter dsIter = burst.GetDigitalSliceIter();

    for(int index(0); index<size; ++index) {

        PatternSequenceData psd_exp;
        GetExpectedPatternSequenceData(index, psd_exp);

        int num_slices(0);
        for (dsIter.Begin(); !dsIter.End(); ++dsIter) {
            ++num_slices;
            UTLDigitalSlice slice(*dsIter);
            int sliceID = static_cast<int>(*dsIter);

            XS_SequenceData* pSeqData = pSeqDataTable->GetSeqDataPtr(sliceID);
            CHECK(pSeqData != NULL);
            CHECK_EQUAL(size, pSeqData->GetNumData());
            CHECK_EQUAL(size, pSeqData->GetNumSeqVecs());

            XS_AG_load_t *xs_ag_load_t(pSeqData->GetSeqData (index));
            CHECK(xs_ag_load_t != NULL);
            CHECK(xs_ag_load_t->Valid());

            PatternSequenceData psd_act;

            psd_act.lt = static_cast<unsigned int>(xs_ag_load_t->GetType());
            psd_act.lt &= XS_AG_launch_type::XS_SQ_MASK;
            psd_act.em = xs_pattern_exec_ptr->GetExecutionMode(slice);
            psd_act.dpm_count = xs_ag_load_t->GetDPMCount();

            XS_pattern_label_t *ev_pattern_label_cpm_st(xs_ag_load_t->GetCPMStart());
            XS_pattern_label_t *ev_pattern_label_cpm_sp(xs_ag_load_t->GetCPMStop());
            XS_pattern_label_t *ev_pattern_label_dpm_st(xs_ag_load_t->GetDPMStart());
            XS_pattern_label_t *ev_pattern_label_dpm_sp(xs_ag_load_t->GetDPMStop());

            CHECK(ev_pattern_label_cpm_st != NULL);
            CHECK(ev_pattern_label_cpm_sp != NULL);
            CHECK(ev_pattern_label_dpm_st != NULL);
            CHECK(ev_pattern_label_dpm_sp != NULL);

            switch(psd_exp.lt) {
            case XS_SQ_DPM :
            case XS_SQ_DPM_END :
                psd_act.st_offset = ev_pattern_label_dpm_st->GetOffset();
                psd_act.sp_offset = ev_pattern_label_dpm_sp->GetOffset();
                break;
            case XS_SQ_CPM :
            case XS_SQ_CPM_END :
                psd_act.st_offset = ev_pattern_label_cpm_st->GetOffset();
                psd_act.sp_offset = ev_pattern_label_cpm_sp->GetOffset();
                break;
            }

            CHECK_EQUAL(psd_exp.em        ,psd_act.em);
            CHECK_EQUAL(psd_exp.lt        ,psd_act.lt);
            CHECK_EQUAL(psd_exp.st_offset ,psd_act.st_offset);
            CHECK_EQUAL(psd_exp.sp_offset ,psd_act.sp_offset);
            CHECK_EQUAL(psd_exp.dpm_count ,psd_act.dpm_count);
        }
        CHECK_EQUAL(psd_exp.num_slices, num_slices); // This will change with MTD patterns
    }
}

XS_FX_PatternExec *CommonTest::GetActivePatternExecPtr()
{
    IMPORT_UT_CONTEXT();
    unsigned int activeBurstId = UTLBurstExecSupport::GetActiveBurstId();
    CHECK(activeBurstId != UTLBaseWrapper::InvalidID);
    return XS_PatternExecMgr::Instance()->GetPatternExec(activeBurstId);
}

UTLPatternSupport CommonTest::GetPatternSupportFromPattern(const UTL::StringS pat)
{
    IMPORT_UT_CONTEXT();
    EVO_TIPattern *tipat = (EVO_TIPattern *)TR_FindSymbol (pat, EV_TI_PATTERN);
    CHECK(tipat != NULL);
    UTLPatternSupport patSupport(tipat->GetTIPatternID());
    return patSupport;
}

//------------------------------------------------------------------------------
// void DIGITAL.ExecutePattern (const StringS &Name)
//------------------------------------------------------------------------------
class ExecutePatternTest : public CommonTest
{
public:
protected:
    ExecutePatternTest() : m_ExpectedResult(TM_PASS), m_NameIndex(0) {}

    TMResultM m_ExpectedResult;
    std::vector<StringS> m_Name;

    StringS GetName() { return m_Name[m_NameIndex]; }
    void RunTest();
    virtual void GetExternalResult();

private:
    unsigned int m_NameIndex;

    bool GetNextCombination();
    void EvaluateResult();

    friend std::ostream &operator<<(std::ostream &out, ExecutePatternTest &rhs) {
        out << "ExecutePatternTest(" << (rhs.GetName()) << ")";
        return out;
    }
};

void ExecutePatternTest::RunTest()
{
    if(!m_Name.size()) 
        throw("ERROR: RunTest called with uninitialized values.");

    do {
        DIGITAL.ExecutePattern (GetName());
        EvaluateResult();
        GetExternalResult();
        if(IsDebug()) 
            std::cout << *this << std::endl;
    } while(GetNextCombination());
}

void ExecutePatternTest::GetExternalResult()
{
    CommonTest::GetExternalResult();
}

void ExecutePatternTest::EvaluateResult()
{
    IMPORT_UT_CONTEXT();

    TMResultM result(DIGITAL.WaitForPatternResult(m_ExpectedResult));
    CHECK_EQUAL(m_ExpectedResult, result );
    if(result == m_ExpectedResult) return;
    std::cout << *this << " FAILED" <<std::endl;
}

bool ExecutePatternTest::GetNextCombination()
{
    if(++m_NameIndex >= m_Name.size())
        return false;
    return true;
}

//------------------------------------------------------------------------------
class ExecutePatternTestPos01 : public ExecutePatternTest
{
public:
    ExecutePatternTestPos01()
    {
        EntryMessage(__func__);
        switch(m_TestGroup) {
        case BurstTest_evX1_DPM_pos :
            m_Name = { "PatDPM_0_evX1" };
            break;
        case BurstTest_evX2_DPM_pos :
            m_Name = { "PatDPM_0_evX2" };
            break;
        case BurstTest_evX1_CPM_pos :
            m_Name = { "PatCPM_0_evX1" };
            break;
        default:
            throw("ERROR: Test called with invalid TestGroup.");
        }
        m_ExpectedResult = TM_PASS;
        RunTest();
        DebugDump();
    }

    void GetExternalResult()
    {
        CommonTest::GetExternalResult();
        ValidatePatternSequenceData(1);
    }

    void GetExpectedPatternSequenceData(int index, PatternSequenceData &psd)
    {
        // index ignored for single pattern
        switch(m_TestGroup) {
        case BurstTest_evX1_DPM_pos :
            psd.pat = GetName();
            psd.em = EVP_ExecuteNormal;
            psd.lt = XS_SQ_DPM_END;
            psd.st_offset = 0;
            psd.sp_offset = 65;
            psd.dpm_count = 124;
            break;
        case BurstTest_evX2_DPM_pos :
            psd.pat = GetName();
            psd.em = EVP_ExecuteDVM;
            psd.lt = XS_SQ_DPM_END;
            psd.st_offset = 0;
            psd.sp_offset = 67;
            psd.dpm_count = 52;
            break;
        case BurstTest_evX1_CPM_pos :
            psd.pat = GetName();
            psd.em = EVP_ExecuteNormal;
            psd.lt = XS_SQ_CPM_END;
            psd.st_offset = 0;
            psd.sp_offset = 65;
            psd.dpm_count = 0;
            break;
        }
    }
};

//------------------------------------------------------------------------------
class ExecutePatternTestPos02 : public ExecutePatternTest
{
public:
    ExecutePatternTestPos02()
    {
        EntryMessage(__func__);
        switch(m_TestGroup) {
        case BurstTest_evX1_DPM_pos :
            m_Name = { "PatDPM_0_evX1", "Burst_1_DPM_evX1", "Burst_3_DPM_evX1", "Burst_1_DPM_fail_evX1" };
            break;
        case BurstTest_evX2_DPM_pos :
            m_Name = { "PatDPM_0_evX2", "Burst_1_DPM_evX2", "Burst_3_DPM_evX2", "Burst_1_DPM_fail_evX2" };
            break;
        case BurstTest_evX1_CPM_pos :
            m_Name = { "PatCPM_0_evX1", 
                       "Burst_1_CPM_evX1", 
                       "Burst_1_CPM_evX1_01", 
                       "Burst_1_CPM_evX1_02", 
                       "Burst_1_CPM_evX1_03", 
                       "Burst_3_CPM_evX1",
                       "Burst_3_CPM_evX1_01_01_01",
                       "Burst_3_CPM_evX1_01_02_01",
                       "Burst_3_CPM_evX1_01_02_03",
                       "Burst_3_CPM_evX1_03_03_03",
                       "Burst_1_CPM_fail_evX1" };
            break;
        default:
            throw("ERROR: Test called with invalid TestGroup.");
        }
        m_ExpectedResult = TM_PASS;
        RunTest();
        DebugDump();
    }
};

//------------------------------------------------------------------------------
class ExecutePatternTestPos03 : public ExecutePatternTest
{
public:
    ExecutePatternTestPos03()
    {
        EntryMessage(__func__);
        switch(m_TestGroup) {
        case BurstTest_evX1_DPM_pos :
            m_Name = { "Burst_3_DPM_evX1" };
            break;
        case BurstTest_evX2_DPM_pos :
            m_Name = { "Burst_3_DPM_evX2" };
            break;
        case BurstTest_evX1_CPM_pos :
            m_Name = { "Burst_3_CPM_evX1_01_02_03" };
            break;
        default:
            throw("ERROR: Test called with invalid TestGroup.");
        }
        m_ExpectedResult = TM_PASS;
        RunTest();
        DebugDump();
    }

    void GetExternalResult()
    {
        CommonTest::GetExternalResult();
        ValidatePatternSequenceData(3);
    }

    void GetExpectedPatternSequenceData(int index, PatternSequenceData &psd)
    {
        switch(m_TestGroup) {
        case BurstTest_evX1_DPM_pos :
            psd.em = EVP_ExecuteNormal;
            switch(index) {
            case 0:
                psd.pat = "PatDPM_0_evX1"; psd.lt = XS_SQ_DPM; psd.st_offset = 0; psd.sp_offset = 65; psd.dpm_count = 124;
                break;
            case 1:
                psd.pat = "PatDPM_1_evX1"; psd.lt = XS_SQ_DPM;  psd.st_offset = 0; psd.sp_offset = 66; psd.dpm_count = 127;
                break;
            case 2:
                psd.pat = "PatDPM_2_evX1"; psd.lt = XS_SQ_DPM_END; psd.st_offset = 0; psd.sp_offset = 67; psd.dpm_count = 130;
                break;
            }
            break;
        case BurstTest_evX2_DPM_pos :
            psd.em = EVP_ExecuteDVM;
            switch(index) {
            case 0:
                psd.pat = "PatDPM_0_evX2"; psd.lt = XS_SQ_DPM; psd.st_offset = 0; psd.sp_offset = 67; psd.dpm_count = 52;
                break;
            case 1:
                psd.pat = "PatDPM_1_evX2"; psd.lt = XS_SQ_DPM; psd.st_offset = 0; psd.sp_offset = 69; psd.dpm_count = 55;
                break;
            case 2:
                psd.pat = "PatDPM_2_evX2"; psd.lt = XS_SQ_DPM_END; psd.st_offset = 0; psd.sp_offset = 71; psd.dpm_count = 58;
                break;
            }
            break;
        case BurstTest_evX1_CPM_pos :
            psd.em = EVP_ExecuteNormal;
            switch(index) {
            case 0:
                psd.pat = "PatCPM_0_evX1"; psd.lt = XS_SQ_CPM; psd.st_offset = 0; psd.sp_offset = 0; psd.dpm_count = 0;
                break;
            case 1:
                psd.pat = "PatCPM_1_evX1"; psd.lt = XS_SQ_CPM;  psd.st_offset = 0; psd.sp_offset = 53; psd.dpm_count = 0;
                break;
            case 2:
                psd.pat = "PatCPM_2_evX1"; psd.lt = XS_SQ_CPM_END; psd.st_offset = 0; psd.sp_offset = 67; psd.dpm_count = 0;
                break;
            }
            break;
        }
    }
};

//------------------------------------------------------------------------------
class ExecutePatternTestPos04 : public ExecutePatternTest
{
public:
    ExecutePatternTestPos04()
    {
        EntryMessage(__func__);
        switch(m_TestGroup) {
        case BurstTest_evX1_DPM_pos :
            m_Name = { "Burst_1_DPM_evX1_StopCount" }; // __StopCount = "17"
            break;
        case BurstTest_evX2_DPM_pos :
            m_Name = { "Burst_1_DPM_evX2_StopCount" }; // __StopCount = "17"
            break;
        case BurstTest_evX1_CPM_pos :
            m_Name = { "Burst_1_CPM_evX1_StopCount" }; // __StopCount = "17"
            break;
        default:
            throw("ERROR: Test called with invalid TestGroup.");
        }
        m_ExpectedResult = TM_PASS;
        RunTest();
        DebugDump();
    }

    void GetExternalResult()
    {
        CommonTest::GetExternalResult();
        ValidatePatternSequenceData(1);
        ValidateDigitalBurstModes();
    }

    void GetExpectedPatternSequenceData(int index, PatternSequenceData &psd)
    {
        // index ignored for burst with a single pattern
        switch(m_TestGroup) {
        case BurstTest_evX1_DPM_pos :
            psd.em = EVP_ExecuteNormal;
            psd.pat = "PatDPM_0_evX1";
            psd.lt = XS_SQ_DPM_END;
            psd.st_offset = 0;
            psd.sp_offset = 65;
            psd.dpm_count = 124;
            break;
        case BurstTest_evX2_DPM_pos :
            psd.pat = GetName();
            psd.em = EVP_ExecuteDVM;
            psd.lt = XS_SQ_DPM_END;
            psd.st_offset = 0;
            psd.sp_offset = 67;
            psd.dpm_count = 52;
            break;
        case BurstTest_evX1_CPM_pos :
            psd.pat = GetName();
            psd.em = EVP_ExecuteNormal;
            psd.lt = XS_SQ_CPM_END;
            psd.st_offset = 0;
            psd.sp_offset = 65;
            psd.dpm_count = 0;
            break;
        }
    }

    void GetExpectedDigitalBurstModesData(DigitalBurstModesData &dbmd)
    {
        dbmd.ignore_count = 0;
        dbmd.stop_on_count = 17;
        dbmd.collect_size = 0;
        dbmd.collect_mode = DIGITAL_COLLECT_MODE(-1);
        dbmd.dlog_enable = false;
    }
};

//------------------------------------------------------------------------------
class ExecutePatternTestPos05 : public ExecutePatternTest
{
public:
    ExecutePatternTestPos05()
    {
        EntryMessage(__func__);
        switch(m_TestGroup) {
        case BurstTest_evX1_CPM_pos :
            m_Name = { "PatCPM_0_evX1.ST_02" };
            break;
        default:
            throw("ERROR: Test called with invalid TestGroup.");
        }
        m_ExpectedResult = TM_PASS;
        RunTest();
        DebugDump();
    }

    void GetExternalResult()
    {
        CommonTest::GetExternalResult();
        ValidatePatternSequenceData(1);
    }

    void GetExpectedPatternSequenceData(int index, PatternSequenceData &psd)
    {
        // index ignored for single pattern
        switch(m_TestGroup) {
        case BurstTest_evX1_CPM_pos :
            psd.pat = GetName();
            psd.em = EVP_ExecuteNormal;
            psd.lt = XS_SQ_CPM_END;
            psd.st_offset = 10;
            psd.sp_offset = 65;
            psd.dpm_count = 0;
            break;
        }
    }
};

//------------------------------------------------------------------------------
class ExecutePatternTestPos06 : public ExecutePatternTest
{
public:
    ExecutePatternTestPos06()
    {
        EntryMessage(__func__);
        switch(m_TestGroup) {
        case BurstTest_evX1_DPM_pos :
            m_Name = { "PatDPM_0_evX1" };
            break;
        case BurstTest_evX2_DPM_pos :
            m_Name = { "PatDPM_0_evX2" };
            break;
        case BurstTest_evX1_CPM_pos :
            m_Name = { "PatCPM_0_evX1" };
            break;
        default:
            throw("ERROR: Test called with invalid TestGroup.");
        }
        m_ExpectedResult = TM_PASS;
        RunTest();
        DebugDump();
    }
};


//------------------------------------------------------------------------------
class ExecutePatternTestPos07 : public ExecutePatternTest
{
public:
    ExecutePatternTestPos07()
    {
        EntryMessage(__func__);
        switch(m_TestGroup) {
        case BurstTest_evX1_CPM_pos :
            m_Name = { "Burst_CPM_DPM_evX1" };
            break;
        default:
            throw("ERROR: Test called with invalid TestGroup.");
        }
        m_ExpectedResult = TM_PASS;
        RunTest();
        DebugDump();
    }

    void GetExternalResult()
    {
        CommonTest::GetExternalResult();
        ValidatePatternSequenceData(2);
    }

    void GetExpectedPatternSequenceData(int index, PatternSequenceData &psd)
    {
        // index ignored for single pattern
        switch(m_TestGroup) {
        case BurstTest_evX1_CPM_pos :
            psd.em = EVP_ExecuteNormal;
            switch(index) {
            case 0:
                psd.pat = "PatCPM_0_evX1"; psd.lt = XS_SQ_CPM; psd.st_offset = 0; psd.sp_offset = 65; psd.dpm_count = 0;
                break;
            case 1:
                psd.pat = "PatDPM_0_evX1"; psd.lt = XS_SQ_DPM_END;  psd.st_offset = 0; psd.sp_offset = 65; psd.dpm_count = 124;
                break;
            }
        }
    }
};
//------------------------------------------------------------------------------
class ExecutePatternTestNeg01 : public ExecutePatternTest
{
public:
    ExecutePatternTestNeg01()
    {
        EntryMessage(__func__);
        m_Name = { "BadPattern" };
        m_ExpectedResult = TM_FAIL;
        RunTest();
    }
};

//------------------------------------------------------------------------------
// void DIGITAL.StartPattern(const StringS &Name, const DigitalBurstModes &Modes, const BoolS &EnableDlog=false) 
// void DIGITAL.StartPattern(const StringS &Name,                                 const BoolS &EnableDlog=false)
//------------------------------------------------------------------------------
class StartPatternTest : public CommonTest
{
public:
protected:
    StartPatternTest() : m_ExpectedResult(TM_PASS), m_NameIndex(0), m_ModesIndex(0), m_EnableDlogIndex(0) {}

    TMResultM                      m_ExpectedResult;
    std::vector<StringS>           m_Name;
    std::vector<DigitalBurstModes> m_Modes;
    std::vector<BoolS>             m_EnableDlog;

    StringS           GetName()       { return m_Name      [m_NameIndex]; }
    DigitalBurstModes GetModes()      { return m_Modes     [m_ModesIndex]; }
    BoolS             GetEnableDlog() { return m_EnableDlog[m_EnableDlogIndex]; }

    void RunTest();
    virtual void GetExternalResult();

private:
    unsigned int m_NameIndex;
    unsigned int m_ModesIndex;
    unsigned int m_EnableDlogIndex;

    bool GetNextCombination();
    void EvaluateResult();

    friend std::ostream &operator<<(std::ostream &out, StartPatternTest &rhs) {
        out << "StartPatternTest(" << (rhs.GetName());
        if(rhs.m_Modes.size()) out << ", DigitalBurstModes()";
        if(rhs.m_EnableDlog.size()) out << ", " << (rhs.GetEnableDlog() ? "true" : "false");
        out << ")";
        return out;
    }
};

void StartPatternTest::RunTest()
{
    if(!m_Name.size()) {
        throw("ERROR: RunTest called with uninitialized values.");
    }

    do {
        if(m_Modes.size() && m_EnableDlog.size())
            DIGITAL.StartPattern (GetName(), GetModes(), GetEnableDlog());
        else if(m_EnableDlog.size())
            DIGITAL.StartPattern (GetName(), GetEnableDlog());
        else
            DIGITAL.StartPattern (GetName());

        EvaluateResult();
        GetExternalResult();
        if(IsDebug()) 
            std::cout << *this << std::endl;
    } while(GetNextCombination());
}

void StartPatternTest::GetExternalResult()
{
    CommonTest::GetExternalResult();
}

void StartPatternTest::EvaluateResult()
{
    IMPORT_UT_CONTEXT();

    TMResultM result(DIGITAL.WaitForPatternResult(m_ExpectedResult));
    CHECK_EQUAL(m_ExpectedResult, result );
    if(result == m_ExpectedResult) return;
    std::cout << *this << " FAILED" <<std::endl;
}

bool StartPatternTest::GetNextCombination()
{
    if(++m_NameIndex >= m_Name.size()) {
        m_NameIndex = 0;
        if(++m_ModesIndex >= m_Modes.size()) {
            m_ModesIndex = 0;
            if(++m_EnableDlogIndex >= m_EnableDlog.size()) {
                m_EnableDlogIndex = 0;
                return false;
            }
        }
    }
    return true;
}

//------------------------------------------------------------------------------
class StartPatternTestPos01 : public StartPatternTest
{
public:
    StartPatternTestPos01()
    {
        EntryMessage(__func__);
        switch(m_TestGroup) {
        case BurstTest_evX1_DPM_pos :
            m_Name = { "PatDPM_0_evX1", "Burst_1_DPM_evX1", "Burst_3_DPM_evX1", "Burst_1_DPM_fail_evX1" };
            break;
        case BurstTest_evX2_DPM_pos :
            m_Name = { "PatDPM_0_evX2", "Burst_1_DPM_evX2", "Burst_3_DPM_evX2", "Burst_1_DPM_fail_evX2" };
            break;
        case BurstTest_evX1_CPM_pos :
            m_Name = { "PatCPM_0_evX1", "Burst_1_CPM_evX1", "Burst_3_CPM_evX1", "Burst_1_CPM_fail_evX1" };
            break;
        default:
            throw("ERROR: Test called with invalid TestGroup.");
        }
        m_ExpectedResult = TM_PASS;
        RunTest();
        DebugDump();
    }
};

//------------------------------------------------------------------------------
class StartPatternTestPos02 : public StartPatternTest
{
public:
    StartPatternTestPos02()
    {
        EntryMessage(__func__);
        switch(m_TestGroup) {
        case BurstTest_evX1_DPM_pos :
            m_Name = { "PatDPM_0_evX1", "Burst_1_DPM_evX1", "Burst_3_DPM_evX1", "Burst_1_DPM_fail_evX1" };
            break;
        case BurstTest_evX2_DPM_pos :
            m_Name = { "PatDPM_0_evX2", "Burst_1_DPM_evX2", "Burst_3_DPM_evX2", "Burst_1_DPM_fail_evX2" };
            break;
        case BurstTest_evX1_CPM_pos :
            m_Name = { "PatCPM_0_evX1", "Burst_1_CPM_evX1", "Burst_3_CPM_evX1", "Burst_1_CPM_fail_evX1" };
            break;
        default:
            throw("ERROR: Test called with invalid TestGroup.");
        }
        m_ExpectedResult = TM_PASS;
        m_EnableDlog = {false, true};
        RunTest();
        DebugDump();
    }
};

//------------------------------------------------------------------------------
class StartPatternTestPos03 : public StartPatternTest
{
public:
    StartPatternTestPos03()
    {
        EntryMessage(__func__);
        switch(m_TestGroup) {
        case BurstTest_evX1_DPM_pos :
            m_Name = { "PatDPM_0_evX1", "Burst_1_DPM_evX1", "Burst_3_DPM_evX1", "Burst_1_DPM_fail_evX1" };
            break;
        case BurstTest_evX2_DPM_pos :
            m_Name = { "PatDPM_0_evX2", "Burst_1_DPM_evX2", "Burst_3_DPM_evX2", "Burst_1_DPM_fail_evX2" };
            break;
        case BurstTest_evX1_CPM_pos :
            m_Name = { "PatCPM_0_evX1", "Burst_1_CPM_evX1", "Burst_3_CPM_evX1", "Burst_1_CPM_fail_evX1" };
            break;
        default:
            throw("ERROR: Test called with invalid TestGroup.");
        }
        m_ExpectedResult = TM_PASS;
        m_EnableDlog = {true};
        DebugDump();
    }
};

//------------------------------------------------------------------------------
class StartPatternTestNeg01 : public StartPatternTest
{
public:
    StartPatternTestNeg01()
    {
        EntryMessage(__func__);
        m_Name = { "BadPattern" };
        m_ExpectedResult = TM_FAIL;
        RunTest();
    }
};

//------------------------------------------------------------------------------
// TMResultM DIGITAL.TestPattern(const StringS &Name, const DigitalBurstModes &Modes, const BoolS &EnableDlog=false, const TMResultM &SimulatedValue=TM_PASS) 
// TMResultM DIGITAL.TestPattern(const StringS &Name,                                 const BoolS &EnableDlog=false, const TMResultM &SimulatedValue=TM_PASS) 
//------------------------------------------------------------------------------
class TestPatternTest : public CommonTest
{
public:
protected:
    TestPatternTest() : m_ExpectedResult(0), m_SitesIndex(0), m_NameIndex(0), m_KapIndex(0), m_ModesIndex(0), m_EnableDlogIndex(0) {}

    std::vector<int>               m_NumSites;
    std::vector<TMResultM>         m_ExpectedResult;
    std::vector<StringS>           m_Name;
    std::vector<StringS>           m_Kap;
    std::vector<DigitalBurstModes> m_Modes;
    std::vector<BoolS>             m_EnableDlog;

    int               GetNumSites()       { return m_NumSites      [m_SitesIndex]; }
    StringS           GetName()           { return m_Name          [m_NameIndex]; }
    StringS           GetKap()            { return m_Kap           [m_KapIndex]; }
    DigitalBurstModes GetModes()          { return m_Modes         [m_ModesIndex]; }
    BoolS             GetEnableDlog()     { return m_EnableDlog    [m_EnableDlogIndex]; }
    TMResultM         GetSimulatedValue() { return UTL_VOID; }

    void RunTest();
    virtual void GetExternalResult();

private:
    unsigned int m_SitesIndex;
    unsigned int m_NameIndex;
    unsigned int m_KapIndex;
    unsigned int m_ModesIndex;
    unsigned int m_EnableDlogIndex;

    bool GetNextCombination();
    void EvaluateResult(TMResultM);

    friend std::ostream &operator<<(std::ostream &out, TestPatternTest &rhs) {
        out << "TestPatternTest(" << (rhs.GetName());
        if(rhs.m_Kap.size()) out << ", " << rhs.GetKap();
        if(rhs.m_Modes.size()) out << ", DigitalBurstModes()";
        if(rhs.m_EnableDlog.size()) out << ", " << (rhs.GetEnableDlog() ? "true" : "false");
        out << ")";
        return out;
    }
};

static void UpdateSites(int nsites)
{
    if (nsites == 1)
        RunTime.SetActiveSites(SITE_1);
    else
        RunTime.SetActiveSites(LoadedSites);
}

extern void XS_SetExecuteInSim(bool ena);
extern void internal_write_FAILSD8(int reg_off, int start, int end, int data);

static void UpdateFails(bool is_fail, bool dlog_fail)
{
    static int cnt = 0;
    static int last_fail = -1;
    int ii;
    XS_SetExecuteInSim(is_fail);
    static int fcounts[] = { 35, 34, 1010, 1020, 33 };
    int nfails = dlog_fail ? fcounts[cnt++ % sizeof(fcounts)/sizeof(int)] : 0;
    for (ii = 0; ii < 64; ii++) {
        write_sim_reg(TSFS, ii, is_fail ? 0x10001 : 0);
        write_sim_reg(FAFPIN, ii, is_fail ? 0x5555 : 0);
        write_sim_reg(BFCNT, ii, is_fail ? nfails : 0);
        if (last_fail != nfails) {
            internal_write_FAILSD8(ii*PINS_PER_PE, 0, nfails, is_fail ? 0x11111111 : 0);
            internal_write_FAILSD8(ii*PINS_PER_PE, nfails+1, 1023, 0);
            internal_write_FAILSD8((ii*PINS_PER_PE) + 8, 0, nfails, is_fail ? 0x11111111 : 0);
            internal_write_FAILSD8((ii*PINS_PER_PE) + 8, nfails+1, 1023, 0);
        }
    }
    last_fail = nfails;
}

void TestPatternTest::RunTest()
{
    if(!m_Name.size())
        throw("ERROR: RunTest called with uninitialized values.");

    do {
        bool gen_fails = (m_Modes.empty() || m_EnableDlog.empty() || (m_EnableDlog[m_EnableDlogIndex] == false) || 
                         (m_ExpectedResult[m_NameIndex] != TM_FAIL) || (m_Modes[m_ModesIndex].CollectMode < 0) || 
                         (m_Modes[m_ModesIndex].CollectMode >= DIGITAL_COLLECT_COMPARE) || (m_Modes[m_ModesIndex].CollectSize < 1)) ? false : true;
        UpdateFails(m_ExpectedResult[m_NameIndex] == TM_FAIL, gen_fails);
        UpdateSites(GetNumSites());
        TMResultM result(TM_FAIL);

        if(m_Kap.size())
            DIGITAL.SetActiveKeepAlivePattern(GetKap());
        else
            DIGITAL.ClearActiveKeepAlivePattern();

        if(m_Modes.size() && m_EnableDlog.size())
            result = DIGITAL.TestPattern (GetName(), GetModes(), GetEnableDlog(), UTL_VOID);
        else if(m_Modes.size())
            result = DIGITAL.TestPattern (GetName(), GetModes(), false, UTL_VOID);
        else if(m_EnableDlog.size())
            result = DIGITAL.TestPattern (GetName(), GetEnableDlog(), UTL_VOID);
        else
            result = DIGITAL.TestPattern (GetName(), false, UTL_VOID);

        EvaluateResult(result);
        if (m_Modes.empty() || m_EnableDlog.empty() || (m_EnableDlog[m_EnableDlogIndex] == false))
            GetExternalResult();
        else
            CommonTest::GetExternalResult(m_ExpectedResult[m_NameIndex], m_Modes[m_ModesIndex].CollectMode, m_Modes[m_ModesIndex].CollectSize);
        if(IsDebug()) 
            std::cout << *this << std::endl;
    } while(GetNextCombination());
    UpdateSites(9);		// restore
}

void TestPatternTest::GetExternalResult()
{
    CommonTest::GetExternalResult();
}

void TestPatternTest::EvaluateResult(TMResultM result)
{
    IMPORT_UT_CONTEXT();

    CHECK_EQUAL(m_ExpectedResult[m_NameIndex], result );
    if(result == m_ExpectedResult[m_NameIndex]) return;
    std::cout << *this << " FAILED" <<std::endl;
}

bool TestPatternTest::GetNextCombination()
{
    if(++m_SitesIndex >= m_NumSites.size()) {
        m_SitesIndex = 0;
        if(++m_NameIndex >= m_Name.size()) {
            m_NameIndex = 0;
            if(++m_ModesIndex >= m_Modes.size()) {
                m_ModesIndex = 0;
                if(++m_EnableDlogIndex >= m_EnableDlog.size()) {
                    m_EnableDlogIndex = 0;
                    return false;
                }
            }
        }
    }
    return true;
}

//------------------------------------------------------------------------------
class TestPatternTestPos01 : public TestPatternTest
{
public:
    TestPatternTestPos01()
    {
        EntryMessage(__func__);
        switch(m_TestGroup) {
        case BurstTest_evX1_DPM_pos :
            m_Name = { "PatDPM_0_evX1", "Burst_1_DPM_evX1", "Burst_3_DPM_evX1", "Burst_1_DPM_fail_evX1" };
            m_ExpectedResult = { TM_PASS, TM_PASS, TM_PASS, TM_FAIL };
            break;
        case BurstTest_evX2_DPM_pos :
            m_Name = { "PatDPM_0_evX2", "Burst_1_DPM_evX2", "Burst_3_DPM_evX2", "Burst_1_DPM_fail_evX2" };
            m_ExpectedResult = { TM_PASS, TM_PASS, TM_PASS, TM_FAIL };
            break;
        case BurstTest_evX1_CPM_pos :
            m_Name = { "PatCPM_0_evX1", "Burst_1_CPM_evX1", "Burst_3_CPM_evX1", "Burst_1_CPM_fail_evX1" };
            m_ExpectedResult = { TM_PASS, TM_PASS, TM_PASS, TM_FAIL };
            break;
        default:
            throw("ERROR: Test called with invalid TestGroup.");
        }
        m_NumSites = { 9, 1 };
        m_EnableDlog = {false, true};
        RunTest();
        DebugDump();
    }
};

//------------------------------------------------------------------------------
// DigitalBurstModes ()
//------------------------------------------------------------------------------
class TestPatternTestPos07 : public TestPatternTest
{
public:
    TestPatternTestPos07()
    {
        EntryMessage(__func__);
        switch(m_TestGroup) {
        case BurstTest_evX1_DPM_pos :
            m_Name = { "PatDPM_0_evX1", "Burst_1_DPM_evX1", "Burst_3_DPM_evX1", "Burst_1_DPM_fail_evX1" };
            m_ExpectedResult = { TM_PASS, TM_PASS, TM_PASS, TM_FAIL };
            break;
        case BurstTest_evX2_DPM_pos :
            m_Name = { "PatDPM_0_evX2", "Burst_1_DPM_evX2", "Burst_3_DPM_evX2", "Burst_1_DPM_fail_evX2" };
            m_ExpectedResult = { TM_PASS, TM_PASS, TM_PASS, TM_FAIL };
            break;
        case BurstTest_evX1_CPM_pos :
            m_Name = { "PatCPM_0_evX1", "Burst_1_CPM_evX1", "Burst_3_CPM_evX1", "Burst_1_CPM_fail_evX1" };
            m_ExpectedResult = { TM_PASS, TM_PASS, TM_PASS, TM_FAIL };
            break;
        default:
            throw("ERROR: Test called with invalid TestGroup.");
        }
        m_NumSites = { 9, 1 };
        m_Modes = { DigitalBurstModes() };

        RunTest();
        DebugDump();
    }

    void GetExternalResult()
    {
        CommonTest::GetExternalResult();
        ValidateDigitalBurstModes();
    }

    void GetExpectedDigitalBurstModesData(DigitalBurstModesData &dbmd)
    {
        dbmd.ignore_count = 0;
        dbmd.stop_on_count = 0;
        dbmd.collect_size = 0;
        dbmd.collect_mode = DIGITAL_COLLECT_PATTERN;
        dbmd.dlog_enable = false;
    }
};

//------------------------------------------------------------------------------
// DigitalBurstModes (const IntS &ignore_count)
//------------------------------------------------------------------------------
class TestPatternTestPos08 : public TestPatternTest
{
public:
    TestPatternTestPos08()
    {
        EntryMessage(__func__);
        int patternSize(0);
        switch(m_TestGroup) {
        case BurstTest_evX1_DPM_pos :
            m_Name = { "PatDPM_0_evX1" };
            patternSize = GetPatternSize("PatDPM_0_evX1");
            break;
        case BurstTest_evX2_DPM_pos :
            m_Name = { "PatDPM_0_evX2" };
            patternSize = GetPatternSize("PatDPM_0_evX2");
            break;
        case BurstTest_evX1_CPM_pos :
            patternSize = GetPatternSize("PatCPM_0_evX1");
            m_Name = { "PatCPM_0_evX1" };
            break;
        default:
            throw("ERROR: Test called with invalid TestGroup.");
        }
        m_NumSites = { 9, 1 };
        m_ExpectedResult = { TM_PASS };
        m_EnableDlog = {true};

        std::vector<IntS> ignore_count = {-1, 0, 1, patternSize-1, patternSize, patternSize+1 };
        for(auto itr(ignore_count.begin()), etr(ignore_count.end()); itr != etr; ++itr) {
            m_Modes = { DigitalBurstModes(*itr) };
            RunTest();
        }
        DebugDump();
    }

    void GetExternalResult()
    {
        CommonTest::GetExternalResult();
        ValidateDigitalBurstModes();
    }

    void GetExpectedDigitalBurstModesData(DigitalBurstModesData &dbmd)
    {
        dbmd.ignore_count = GetModes().IgnoreCount;
        dbmd.stop_on_count = 0;
        dbmd.collect_size = 0;
        dbmd.collect_mode = DIGITAL_COLLECT_PATTERN;
        dbmd.dlog_enable = false;
    }
};

//------------------------------------------------------------------------------
// DigitalBurstModes (const DIGITAL_EXEC_MODE &exec_mode)
//------------------------------------------------------------------------------
class TestPatternTestPos09 : public TestPatternTest
{
public:
    TestPatternTestPos09()
    {
        EntryMessage(__func__);
        switch(m_TestGroup) {
        case BurstTest_evX1_DPM_pos :
            m_Name = { "PatDPM_0_evX1", "Burst_1_DPM_evX1", "Burst_3_DPM_evX1", "Burst_1_DPM_fail_evX1" };
            m_ExpectedResult = { TM_PASS, TM_PASS, TM_PASS, TM_FAIL };
            break;
        case BurstTest_evX2_DPM_pos :
            m_Name = { "PatDPM_0_evX2", "Burst_1_DPM_evX2", "Burst_3_DPM_evX2", "Burst_1_DPM_fail_evX2" };
            m_ExpectedResult = { TM_PASS, TM_PASS, TM_PASS, TM_FAIL };
            break;
        case BurstTest_evX1_CPM_pos :
            m_Name = { "PatCPM_0_evX1", "Burst_1_CPM_evX1", "Burst_3_CPM_evX1", "Burst_1_CPM_fail_evX1" };
            m_ExpectedResult = { TM_PASS, TM_PASS, TM_PASS, TM_FAIL };
            break;
        default:
            throw("ERROR: Test called with invalid TestGroup.");
        }
        m_NumSites = { 9, 1 };
        m_EnableDlog = {true, false};

        DebugDump();
    }

    void GetExternalResult()
    {
        CommonTest::GetExternalResult();
        ValidateDigitalBurstModes();
    }

    void GetExpectedDigitalBurstModesData(DigitalBurstModesData &dbmd)
    {
        dbmd.ignore_count = 0;
        dbmd.stop_on_count = 0;
        dbmd.collect_size = 0;
        dbmd.collect_mode = DIGITAL_COLLECT_PATTERN;
        dbmd.dlog_enable = GetEnableDlog();
    }
};

//------------------------------------------------------------------------------
// DigitalBurstModes (const IntS &ignore_count, const DigitalCollectModeS &collect_mode, const IntS &collect_size)
//------------------------------------------------------------------------------
class TestPatternTestPos10 : public TestPatternTest
{
public:
    TestPatternTestPos10()
    {
        EntryMessage(__func__);
        int patternSize(0);

        switch(m_TestGroup) {
        case BurstTest_evX1_DPM_pos :
            m_Name = { "Burst_1_DPM_fail_evX1" };
            patternSize = GetPatternSize("PatDPM_fail_evX1");
            break;
        case BurstTest_evX2_DPM_pos :
            m_Name = { "Burst_1_DPM_fail_evX2" };
            patternSize = GetPatternSize("PatDPM_fail_evX2");
            break;
        case BurstTest_evX1_CPM_pos :
            m_Name = { "Burst_1_CPM_fail_evX1" };
            patternSize = GetPatternSize("PatCPM_fail_evX1");
            break;
        default:
            throw("ERROR: Test called with invalid TestGroup.");
        }
        m_NumSites = { 9, 1 };
        m_ExpectedResult = { TM_FAIL };
        m_EnableDlog = {true};

        std::vector<IntS> ignore_count = {-1, 0, 1, patternSize-1, patternSize, patternSize+1 };
        std::vector<IntS> collect_size = { -1, 0, 1, patternSize-1, patternSize, patternSize+1 };
        std::vector<DigitalCollectModeS> collect_mode = { DIGITAL_COLLECT_PATTERN, DIGITAL_COLLECT_PIN_FAILS, DIGITAL_COLLECT_ALL_PINS };

        for(auto itrIC(ignore_count.begin()), etrIC(ignore_count.end()); itrIC != etrIC; ++itrIC) {
            for(auto itrCM(collect_mode.begin()), etrCM(collect_mode.end()); itrCM != etrCM; ++itrCM) {
                for(auto itrCS(collect_size.begin()), etrCS(collect_size.end()); itrCS != etrCS; ++itrCS) {
                    m_Modes = { DigitalBurstModes(*itrIC, *itrCM, *itrCS) };
                    RunTest();
                }
            }
        }
        DebugDump();
    }

    void GetExternalResult()
    {
        CommonTest::GetExternalResult();
        ValidateDigitalBurstModes();
    }

    void GetExpectedDigitalBurstModesData(DigitalBurstModesData &dbmd)
    {
        dbmd.ignore_count = GetModes().IgnoreCount;
        dbmd.stop_on_count = 0;
        dbmd.collect_size = GetModes().CollectSize;
        dbmd.collect_mode = GetModes().CollectMode;
        dbmd.dlog_enable = false;
    }
};

//------------------------------------------------------------------------------
class TestPatternTestPos11 : public TestPatternTest
{
public:
    TestPatternTestPos11()
    {
        EntryMessage(__func__);
        switch(m_TestGroup) {
        case BurstTest_evX1_DPM_pos :
            m_Name = { "Burst_1_DPM_evX1_IgnoreCount" }; // __IgnoreCount = "6"
            break;
        case BurstTest_evX2_DPM_pos :
            m_Name = { "Burst_1_DPM_evX2_IgnoreCount" }; // __IgnoreCount = "6"
            break;
        case BurstTest_evX1_CPM_pos :
            m_Name = { "Burst_1_CPM_evX1_IgnoreCount" }; // __IgnoreCount = "6"
            break;
        default:
            throw("ERROR: Test called with invalid TestGroup.");
        }
        m_NumSites = { 9, 1 };
        m_ExpectedResult = { TM_PASS };
        m_EnableDlog = {true};

        std::vector<IntS> ignore_count = { -1, 0, 1, 5, 6, 7 };
        for(auto itr(ignore_count.begin()), etr(ignore_count.end()); itr != etr; ++itr) {
            m_Modes = { DigitalBurstModes(*itr) };
            RunTest();
        }
        DebugDump();
    }

    void GetExternalResult()
    {
        CommonTest::GetExternalResult();
        ValidateDigitalBurstModes();
    }

    void GetExpectedDigitalBurstModesData(DigitalBurstModesData &dbmd)
    {
        int testIgnoreCount(GetModes().IgnoreCount);

        dbmd.ignore_count = ((testIgnoreCount < 1) ? 6 : testIgnoreCount);
        dbmd.stop_on_count = 0;
        dbmd.collect_size = 0;
        dbmd.collect_mode = DIGITAL_COLLECT_PATTERN;
        dbmd.dlog_enable = false;
    }
};

//------------------------------------------------------------------------------
class TestPatternTestPos12 : public TestPatternTest
{
public:
    TestPatternTestPos12()
    {
        EntryMessage(__func__);
        switch(m_TestGroup) {
        case BurstTest_evX1_DPM_pos :
            m_Name = { "PatDPM_0_evX1", "Burst_1_DPM_evX1", "Burst_3_DPM_evX1", "Burst_1_DPM_fail_evX1" };
            m_ExpectedResult = { TM_PASS, TM_PASS, TM_PASS, TM_FAIL };
            break;
        case BurstTest_evX2_DPM_pos :
            m_Name = { "PatDPM_0_evX2", "Burst_1_DPM_evX2", "Burst_3_DPM_evX2", "Burst_1_DPM_fail_evX2" };
            m_ExpectedResult = { TM_PASS, TM_PASS, TM_PASS, TM_FAIL };
            break;
        case BurstTest_evX1_CPM_pos :
            m_Name = { "PatCPM_0_evX1", 
                       "Burst_1_CPM_evX1", 
                       "Burst_1_CPM_evX1_01", 
                       "Burst_1_CPM_evX1_02", 
                       "Burst_1_CPM_evX1_03", 
                       "Burst_3_CPM_evX1",
                       "Burst_3_CPM_evX1_01_01_01",
                       "Burst_3_CPM_evX1_01_02_01",
                       "Burst_3_CPM_evX1_01_02_03",
                       "Burst_3_CPM_evX1_03_03_03",
                       "Burst_1_CPM_fail_evX1" };
            m_ExpectedResult = { TM_PASS, TM_PASS, TM_PASS, TM_PASS, TM_PASS, TM_PASS, TM_PASS, TM_PASS, TM_PASS, TM_PASS, TM_FAIL };
            break;
        default:
            throw("ERROR: Test called with invalid TestGroup.");
        }
        m_NumSites = { 9, 1 };
        m_EnableDlog = {false, true};
        RunTest();
        DebugDump();
    }
};

//------------------------------------------------------------------------------
// DigitalBurstModes (const DigitalExecModeS &exec_mode, const IntS &ignore_count)
//------------------------------------------------------------------------------
class TestPatternTestPos13 : public TestPatternTest
{
public:
    TestPatternTestPos13()
    {
        EntryMessage(__func__);

        switch(m_TestGroup) {
        case BurstTest_evX1_DPM_pos :
            m_Name = { "PatDPM_0_evX1" };
            break;
        case BurstTest_evX2_DPM_pos :
            m_Name = { "PatDPM_0_evX2" };
            break;
        case BurstTest_evX1_CPM_pos :
            m_Name = { "PatCPM_0_evX1" };
            break;
        default:
            throw("ERROR: Test called with invalid TestGroup.");
        }
        m_NumSites = { 9, 1 };
        m_ExpectedResult = { TM_PASS };

        std::vector<IntS> ignore_count = {-1, 0, 1};

        for(auto itrIC(ignore_count.begin()), etrIC(ignore_count.end()); itrIC != etrIC; ++itrIC) {
            m_Modes = { DigitalBurstModes(*itrIC) };
            RunTest();
        }
        DebugDump();
    }

    void GetExternalResult()
    {
        CommonTest::GetExternalResult();
        ValidateDigitalBurstModes();
    }

    void GetExpectedDigitalBurstModesData(DigitalBurstModesData &dbmd)
    {
        dbmd.ignore_count = GetModes().IgnoreCount;
        dbmd.stop_on_count = 0;
        dbmd.collect_size = 0;
        dbmd.collect_mode = DIGITAL_COLLECT_PATTERN;
        dbmd.dlog_enable = false;
    }
};

//------------------------------------------------------------------------------
// DigitalBurstModes (const DigitalExecModeS &exec_mode)
//------------------------------------------------------------------------------
class TestPatternTestPos14 : public TestPatternTest
{
public:
    TestPatternTestPos14()
    {
        EntryMessage(__func__);
        switch(m_TestGroup) {
        case BurstTest_evX1_DPM_pos :
            m_Name = { "PatDPM_0_evX1" };
            break;
        case BurstTest_evX2_DPM_pos :
            m_Name = { "PatDPM_0_evX2" };
            break;
        case BurstTest_evX1_CPM_pos :
            m_Name = { "PatCPM_0_evX1" };
            break;
        default:
            throw("ERROR: Test called with invalid TestGroup.");
        }
        m_NumSites = { 9, 1 };
        m_ExpectedResult = { TM_PASS };

        DebugDump();
    }

    void GetExternalResult()
    {
        CommonTest::GetExternalResult();
        ValidateDigitalBurstModes();
    }

    void GetExpectedDigitalBurstModesData(DigitalBurstModesData &dbmd)
    {
        dbmd.ignore_count = 0;
        dbmd.stop_on_count = 0;
        dbmd.collect_size = 0;
        dbmd.collect_mode = DIGITAL_COLLECT_PATTERN;
        dbmd.dlog_enable = false;
    }
};

//------------------------------------------------------------------------------
// DigitalBurstModes (const DigitalCollectModeS &collect_mode, const IntS &collect_size)
//------------------------------------------------------------------------------
class TestPatternTestPos15 : public TestPatternTest
{
public:
    TestPatternTestPos15()
    {
        EntryMessage(__func__);

        switch(m_TestGroup) {
        case BurstTest_evX1_DPM_pos :
            m_Name = { "PatDPM_0_evX1" };
            break;
        case BurstTest_evX2_DPM_pos :
            m_Name = { "PatDPM_0_evX2" };
            break;
        case BurstTest_evX1_CPM_pos :
            m_Name = { "PatCPM_0_evX1" };
            break;
        default:
            throw("ERROR: Test called with invalid TestGroup.");
        }
        m_NumSites = { 9, 1 };
        m_ExpectedResult = { TM_PASS };

        std::vector<DigitalCollectModeS> collect_mode = { DIGITAL_COLLECT_PATTERN, DIGITAL_COLLECT_PIN_FAILS, DIGITAL_COLLECT_ALL_PINS, DIGITAL_COLLECT_COMPARE };
        std::vector<IntS> collect_size = { -1, 0, 1 };

        for(auto itrCM(collect_mode.begin()), etrCM(collect_mode.end()); itrCM != etrCM; ++itrCM) {
            for(auto itrCS(collect_size.begin()), etrCS(collect_size.end()); itrCS != etrCS; ++itrCS) {
                m_Modes = { DigitalBurstModes(*itrCM, *itrCS) };
                RunTest();
            }
        }
        DebugDump();
    }

    void GetExternalResult()
    {
        CommonTest::GetExternalResult();
        ValidateDigitalBurstModes();
    }

    void GetExpectedDigitalBurstModesData(DigitalBurstModesData &dbmd)
    {
        dbmd.ignore_count = 0;
        dbmd.stop_on_count = 0;
        dbmd.collect_size = GetModes().CollectSize;
        dbmd.collect_mode = GetModes().CollectMode;
        dbmd.dlog_enable = false;
    }
};

//------------------------------------------------------------------------------
class TestPatternTestPos16 : public TestPatternTest
{
public:
    TestPatternTestPos16()
    {
        EntryMessage(__func__);
        switch(m_TestGroup) {
        case BurstTest_evX1_DPM_pos :
            m_Name = { "PatDPM_0_evX1" };
            m_Kap = { "PatKAP_evX1" };
            break;
        case BurstTest_evX2_DPM_pos :
            m_Name = { "PatDPM_0_evX2" };
            m_Kap = { "PatKAP_evX2" };
            break;
        case BurstTest_evX1_CPM_pos :
            m_Name = { "PatCPM_0_evX1" };
            m_Kap = { "PatKAP_evX1" };
            break;
        default:
            throw("ERROR: Test called with invalid TestGroup.");
        }
        m_NumSites = { 9, 1 };
        m_ExpectedResult = { TM_PASS };
        RunTest();
        DebugDump();
    }

    void GetExternalResult()
    {
        CommonTest::GetExternalResult();
        ValidatePatternSequenceData(2);
    }

    void GetExpectedPatternSequenceData(int index, PatternSequenceData &psd)
    {
        switch(m_TestGroup) {
        case BurstTest_evX1_DPM_pos :
            psd.em = EVP_ExecuteNormal;
            switch(index) {
            case 0:
                psd.pat = GetName(); psd.lt = XS_SQ_DPM; psd.st_offset = 0; psd.sp_offset = 65; psd.dpm_count = 124;
                break;
            case 1:
                psd.pat = GetKap(); psd.lt = XS_SQ_KAP;  psd.st_offset = -2; psd.sp_offset = -2; psd.dpm_count = 80;
                break;
            }
            break;
        case BurstTest_evX2_DPM_pos :
            psd.em = EVP_ExecuteDVM;
            switch(index) {
            case 0:
                psd.pat = GetName(); psd.lt = XS_SQ_DPM; psd.st_offset = 0; psd.sp_offset = 67; psd.dpm_count = 52;
                break;
            case 1:
                psd.pat = GetKap(); psd.lt = XS_SQ_KAP;  psd.st_offset = -2; psd.sp_offset = -2; psd.dpm_count = 80;
                break;
            }
            break;
        case BurstTest_evX1_CPM_pos :
            psd.em = EVP_ExecuteNormal;
            switch(index) {
            case 0:
                psd.pat = GetName(); psd.lt = XS_SQ_CPMK; psd.st_offset = -2; psd.sp_offset = -2; psd.dpm_count = 0;
                break;
            case 1:
                psd.pat = GetKap(); psd.lt = XS_SQ_KAP;  psd.st_offset = -2; psd.sp_offset = -2; psd.dpm_count = 80;
                break;
            }
            break;
        }
    }
};

//------------------------------------------------------------------------------
class TestPatternTestNeg01 : public TestPatternTest
{
public:
    TestPatternTestNeg01()
    {
        EntryMessage(__func__);
        m_Name = { "BadPattern" };
        m_ExpectedResult = { TM_FAIL };
        m_NumSites = { 9 };
        RunTest();
   }
};

//------------------------------------------------------------------------------
// DigitalPackedFailsStruct DIGITAL.CaptureAllCycles(
//     const PinML &Pins, 
//     const StringS &Name, 
//     const UnsignedS &MaxExecs, 
//     const DigitalPackModeS &PackMode, 
//     const UnsignedS &StartCycle, 
//     const UnsignedS &MaxCycles)
//------------------------------------------------------------------------------
//------------------------------------------------------------------------------
// DigitalPackedFailsStruct DIGITAL.CaptureFailCycles (
//     const PinML &Pins, 
//     const StringS &Name, 
//     const UnsignedS &MaxExecs, 
//     const DigitalPackModeS &PackMode, 
//     const UnsignedS &StartCycle, 
//     const UnsignedS &MaxFailCycles)
//------------------------------------------------------------------------------
class CaptureCyclesTest : public CommonTest
{
public:
protected:
    CaptureCyclesTest() : m_NameIndex(0), m_MaxExecsIndex(0), m_PackModeIndex(0), m_StartCycleIndex(0), m_MaxCyclesIndex(0) {}

    PinML                          m_Pins;
    std::vector<StringS>           m_Name;
    std::vector<UnsignedS>         m_MaxExecs;
    std::vector<DigitalPackModeS>  m_PackMode;
    std::vector<UnsignedS>         m_StartCycle;
    std::vector<UnsignedS>         m_MaxCycles;

    PinML            GetPins()       { return m_Pins; }
    StringS          GetName()       { return m_Name       [m_NameIndex]; }
    UnsignedS        GetMaxExecs()   { return m_MaxExecs   [m_MaxExecsIndex]; }
    DigitalPackModeS GetPackMode()   { return m_PackMode   [m_PackModeIndex]; }
    UnsignedS        GetStartCycle() { return m_StartCycle [m_StartCycleIndex]; }
    UnsignedS        GetMaxCycles()  { return m_MaxCycles  [m_MaxCyclesIndex]; }

    void RunTest();
    virtual void GetExternalResult();

private:
    unsigned int m_NameIndex;
    unsigned int m_MaxExecsIndex;
    unsigned int m_PackModeIndex;
    unsigned int m_StartCycleIndex;
    unsigned int m_MaxCyclesIndex;

    DigitalPackedFailsStruct m_AllCyclesStruct;
    DigitalPackedFailsStruct m_AllFailsStruct;

    bool GetNextCombination();

    friend std::ostream &operator<<(std::ostream &out, CaptureCyclesTest &rhs) {
        out << "CaptureCyclesTest(";
        if(rhs.GetPins().GetName() != "") out << rhs.GetPins().GetName(); 
        else out << "Invalid pin";
        out << ", " << rhs.GetName();
        out << ", " << rhs.GetMaxExecs();
        out << ", " << rhs.GetPackMode();
        out << ", " << rhs.GetStartCycle();
        out << ", " << rhs.GetMaxCycles();
        out << ")";
        return out;
    }
};

void CaptureCyclesTest::RunTest()
{
    if(!m_Name.size() || !m_MaxExecs.size() || !m_PackMode.size() || !m_StartCycle.size() || !m_MaxCycles.size())
        throw("ERROR: RunTest called with uninitialized values.");

    do {
        UpdateFails(true, true);
        m_AllCyclesStruct = DIGITAL.CaptureAllCycles (GetPins(), GetName(), GetMaxExecs(), GetPackMode(), GetStartCycle(), GetMaxCycles());
        UpdateFails(true, true);
        m_AllFailsStruct  = DIGITAL.CaptureFailCycles(GetPins(), GetName(), GetMaxExecs(), GetPackMode(), GetStartCycle(), GetMaxCycles());
        GetExternalResult(); // All validation is done here
        if(IsDebug()) 
            std::cout << *this << std::endl;
    } while(GetNextCombination());
    UpdateFails(false, false);
}

void CaptureCyclesTest::GetExternalResult()
{
    CommonTest::GetExternalResult();
}

bool CaptureCyclesTest::GetNextCombination()
{
    if(++m_NameIndex >= m_Name.size()) {
        m_NameIndex = 0;
        if(++m_MaxExecsIndex >= m_MaxExecs.size()) {
            m_MaxExecsIndex = 0;
            if(++m_PackModeIndex >= m_PackMode.size()) {
                m_PackModeIndex = 0;
                if(++m_StartCycleIndex >= m_StartCycle.size()) {
                    m_StartCycleIndex = 0;
                    if(++m_MaxCyclesIndex >= m_MaxCycles.size()) {
                        m_MaxCyclesIndex = 0;
                        return false;
                    }
                }
            }
        }
    }
    return true;
}

//------------------------------------------------------------------------------
class CaptureCyclesTestPos01 : public CaptureCyclesTest
{
public:
    CaptureCyclesTestPos01()
    {
        EntryMessage(__func__);
        int patternSize(0);
        switch(m_TestGroup) {
        case BurstTest_evX1_DPM_pos :
            m_Name = { "PatDPM_0_evX1" };
            patternSize = GetPatternSize("PatDPM_0_evX1");
            break;
        case BurstTest_evX2_DPM_pos :
            m_Name = { "PatDPM_0_evX2" };
            patternSize = GetPatternSize("PatDPM_0_evX2");
            break;
        case BurstTest_evX1_CPM_pos :
            m_Name = { "PatCPM_0_evX1" };
            patternSize = GetPatternSize("PatCPM_0_evX1");
            break;
        default:
            throw("ERROR: Test called with invalid TestGroup.");
        }
        m_Pins = "AllPins";
        m_MaxExecs = {static_cast<unsigned int>(-1), 0, 1, 29 };
        m_PackMode = { DIGITAL_PACK_BY_PINS, DIGITAL_PACK_BY_CYCLE };
        m_StartCycle = { static_cast<unsigned int>(-1), 0, 1, static_cast<unsigned int>(patternSize-1),
            static_cast<unsigned int>(patternSize), static_cast<unsigned int>(patternSize+1) };
        m_MaxCycles = { static_cast<unsigned int>(-1), 0, 1, 29 };
        RunTest();
        DebugDump();
    }
};

//------------------------------------------------------------------------------
class CaptureCyclesTestPos02 : public CaptureCyclesTest
{
public:
    CaptureCyclesTestPos02()
    {
        EntryMessage(__func__);
        switch(m_TestGroup) {
        case BurstTest_evX1_DPM_pos :
            m_Name = { "PatDPM_0_evX1", "Burst_1_DPM_evX1", "Burst_3_DPM_evX1", "Burst_1_DPM_fail_evX1" };
            break;
        case BurstTest_evX2_DPM_pos :
            m_Name = { "PatDPM_0_evX2", "Burst_1_DPM_evX2", "Burst_3_DPM_evX2", "Burst_1_DPM_fail_evX2" };
            break;
        case BurstTest_evX1_CPM_pos :
            m_Name = { "PatCPM_0_evX1", "Burst_1_CPM_evX1", "Burst_3_CPM_evX1", "Burst_1_CPM_fail_evX1" };
            break;
        default:
            throw("ERROR: Test called with invalid TestGroup.");
        }
        m_Pins = "AllPins";
        m_MaxExecs = { 1 };
        m_PackMode = { DIGITAL_PACK_BY_PINS, DIGITAL_PACK_BY_CYCLE };
        m_StartCycle = { 0 };
        m_MaxCycles = { 1 };
        RunTest();
        DebugDump();
    }
};

//------------------------------------------------------------------------------
class CaptureCyclesTestNeg01 : public CaptureCyclesTest
{
public:
    CaptureCyclesTestNeg01()
    {
        EntryMessage(__func__);

        m_Pins = "AllPins";
        m_Name = { "BadPattern" };
        m_MaxExecs = { 1 };
        m_PackMode = { DIGITAL_PACK_BY_PINS };
        m_StartCycle = { 0 };
        m_MaxCycles = { 1 };
        RunTest();
    }
};

//------------------------------------------------------------------------------
class CaptureCyclesTestNeg02 : public CaptureCyclesTest
{
public:
    CaptureCyclesTestNeg02()
    {
        EntryMessage(__func__);
        switch(m_TestGroup) {
        case BurstTest_evX1_DPM_neg :
            m_Name = { "PatDPM_0_evX1" };
            break;
        default:
            throw("ERROR: Test called with invalid TestGroup.");
        }
        m_Pins = PinML(); // invalid pin
        m_MaxExecs = { 1 };
        m_PackMode = { DIGITAL_PACK_BY_PINS };
        m_StartCycle = { 0 };
        m_MaxCycles = { 1 };
        RunTest();
        DebugDump();
    }
};
//------------------------------------------------------------------------------
// void   DIGITAL.SetFlag     (                   const DigitalFlagS &Flag, const BoolM   &Value) 
// BoolM  DIGITAL.WaitForFlag (                   const DigitalFlagS &Flag, const BoolM   &Value) 
// void   DIGITAL.ReadFlag    (                   const DigitalFlagS &Flag,       BoolM   &Value, const BoolM &SimulatedValue)
// void   DIGITAL.ReadFlag    (const PinM  &Pin,  const DigitalFlagS &Flag,       BoolM   &Value, const BoolM &SimulatedValue)
// void   DIGITAL.ReadFlag    (const PinML &Pins, const DigitalFlagS &Flag,       BoolM1D &Value, const BoolM &SimulatedValue)
//------------------------------------------------------------------------------
class FlagTest : public CommonTest
{
public:
protected:
    FlagTest() : m_PinIndex(0), m_PinsIndex(0), m_SetFlagIndex(0), m_WaitFlagIndex(0), m_ReadFlagIndex(0), m_ValueIndex(0), m_SimulatedValueIndex(0) {}

    std::vector<PinM>         m_Pin;
    std::vector<PinML>        m_Pins;
    std::vector<DigitalFlagS> m_SetFlag;
    std::vector<DigitalFlagS> m_WaitFlag;
    std::vector<DigitalFlagS> m_ReadFlag;
    std::vector<BoolM>        m_Value;
    std::vector<BoolM>        m_SimulatedValue;

    PinM         GetPin()            { return m_Pin            [m_PinIndex]; }
    PinML        GetPins()           { return m_Pins           [m_PinsIndex]; }
    DigitalFlagS GetSetFlag()        { return m_SetFlag        [m_SetFlagIndex]; }
    DigitalFlagS GetWaitFlag()       { return m_WaitFlag       [m_WaitFlagIndex]; }
    DigitalFlagS GetReadFlag()       { return m_ReadFlag       [m_ReadFlagIndex]; }
    BoolM        GetValue()          { return m_Value          [m_ValueIndex]; }
    BoolM        GetSimulatedValue() { return m_SimulatedValue [m_SimulatedValueIndex]; }

    void RunTest();
    virtual void GetExternalResult();

private:
    unsigned int m_PinIndex;
    unsigned int m_PinsIndex;
    unsigned int m_SetFlagIndex;
    unsigned int m_WaitFlagIndex;
    unsigned int m_ReadFlagIndex;
    unsigned int m_ValueIndex;
    unsigned int m_SimulatedValueIndex;

    bool GetNextCombination();
    BoolM GetExpectedValue();

    friend std::ostream &operator<<(std::ostream &out, FlagTest &rhs) {
        out << "FlagTest(";
        if(rhs.m_Pin.size()) (rhs.GetPin().GetName() != "") ? (out << "Pin = " << rhs.GetPin().GetName()) : (out << "Pin = Invalid pin");
        else out << "Pin = <empty>";
        if(rhs.m_Pins.size()) (rhs.GetPins().GetName() != "") ? (out << ", Pins = " << rhs.GetPins().GetName()) : (out << ", Pins = Invalid pin");
        else out << ", Pins = <empty>";
        if(rhs.m_SetFlag.size()) out << ", SetFlag = " << rhs.GetSetFlag();
        if(rhs.m_WaitFlag.size()) out << ", WaitFlag = " << rhs.GetWaitFlag();
        if(rhs.m_ReadFlag.size()) out << ", ReadFlag = " << rhs.GetReadFlag();
        if(rhs.m_Value.size()) out << ", Value = " << rhs.GetValue();
        if(rhs.m_SimulatedValue.size()) {
            if(rhs.GetSimulatedValue() == UTL_VOID)
                out << ", SimulatedValue = UTL_VOID";
            else
                out << ", SimulatedValue = " << rhs.GetSimulatedValue()[SITE_1];
        }
        out << ")";
        return out;
    }
};

void FlagTest::RunTest()
{
    do {
        IMPORT_UT_CONTEXT();

        if(m_SetFlag.size() && m_Value.size()) {
            DIGITAL.SetFlag(GetSetFlag(), GetValue());
        }

        if(m_WaitFlag.size() && m_Value.size()) {
            BoolM Value;
            BoolM Result(DIGITAL.WaitForFlag(GetWaitFlag(), Value));
            CHECK_EQUAL(false, Value);
        }

        if(m_Pin.size() && m_ReadFlag.size() && m_Value.size() && m_SimulatedValue.size()) {
            BoolM Value;
            DIGITAL.ReadFlag(GetPin(), GetReadFlag(), Value, GetSimulatedValue());
            CHECK_EQUAL(GetExpectedValue(), Value);
        }
        if(m_Pins.size() && m_ReadFlag.size() && m_Value.size() && m_SimulatedValue.size()) {
            BoolM1D Value;
            DIGITAL.ReadFlag(GetPins(), GetReadFlag(), Value, GetSimulatedValue());
            CHECK_EQUAL(GetExpectedValue(), Value);
        }
        if(m_ReadFlag.size() && m_Value.size() && m_SimulatedValue.size()) {
            BoolM Value;
            DIGITAL.ReadFlag(GetReadFlag(), Value, GetSimulatedValue());
            CHECK_EQUAL(GetExpectedValue(), Value);
        }            

        if(IsDebug ()) 
            std::cout << *this << std::endl;

    } while(GetNextCombination());
}

void FlagTest::GetExternalResult()
{
    CommonTest::GetExternalResult();
}

bool FlagTest::GetNextCombination()
{
    if(++m_PinIndex >= m_Pin.size()) {
        m_PinIndex=0;
        if(++m_PinsIndex >= m_Pins.size()) {
            m_PinsIndex=0;
            if(++m_SetFlagIndex >= m_SetFlag.size()) {
                m_SetFlagIndex=0;
                if(++m_WaitFlagIndex >= m_WaitFlag.size()) {
                    m_WaitFlagIndex = 0;
                    if(++m_ReadFlagIndex >= m_ReadFlag.size()) {
                        m_ReadFlagIndex = 0;
                        if(++m_ValueIndex >= m_Value.size()) {
                            m_ValueIndex = 0;
                            if(++m_SimulatedValueIndex >= m_SimulatedValue.size()) {
                                m_SimulatedValueIndex = 0;
                                return false;
                            }
                        }
                    }
                }
            }
        }
    }
    return true;
}

BoolM FlagTest::GetExpectedValue()
{
    BoolM ExpectedValue(GetValue());
    BoolM SimulatedValue(GetSimulatedValue());

    // logic hidden from the user
    if(ExpectedValue == UTL_VOID) ExpectedValue = false;

    // logic hidden from the user
    if(ExpectedValue == true) ExpectedValue = false;

    // logic hidden from the user
    if(SimulatedValue == true) ExpectedValue = true;

    return ExpectedValue;
}

//------------------------------------------------------------------------------
class FlagTestPos01 : public FlagTest
{
public:
    FlagTestPos01()
    {
        EntryMessage(__func__);

        m_SetFlag = { DIGITAL_FLAG_F1, DIGITAL_FLAG_F2, DIGITAL_FLAG_F3 };
        m_ReadFlag = { DIGITAL_FLAG_F1, DIGITAL_FLAG_F2, DIGITAL_FLAG_F3 };
        m_Value = { true, false };
        m_SimulatedValue = { UTL_VOID, true, false };

        RunTest();
        DebugDump();
    }
};

//------------------------------------------------------------------------------
class FlagTestPos02 : public FlagTest
{
public:
    FlagTestPos02()
    {
        EntryMessage(__func__);

        m_SetFlag = { DIGITAL_FLAG_CPU };
        m_Value = { false };

        RunTest();
        DebugDump();
    }
};

//------------------------------------------------------------------------------
class FlagTestPos03 : public FlagTest
{
public:
    FlagTestPos03()
    {
        EntryMessage(__func__);

        m_ReadFlag = { DIGITAL_FLAG_FAIL };
        m_Pin = { "P000" };
        m_Pins = { "AllPins" };
        m_Value = { true };
        m_SimulatedValue = { UTL_VOID, true };

        RunTest();
        DebugDump();
    }
};

//------------------------------------------------------------------------------
class FlagTestPos04 : public FlagTest
{
public:
    FlagTestPos04()
    {
        EntryMessage(__func__);

        m_WaitFlag = { DIGITAL_FLAG_F1, DIGITAL_FLAG_F2, DIGITAL_FLAG_F3 };
        m_Value = { true, false };
        m_SimulatedValue = { UTL_VOID, true, false };

        RunTest();
        DebugDump();
    }
};

//------------------------------------------------------------------------------
class FlagTestNeg01 : public FlagTest
{
public:
    FlagTestNeg01()
    {
        EntryMessage(__func__);

        m_ReadFlag = { DIGITAL_FLAG_CPU, DIGITAL_FLAG_F1, DIGITAL_FLAG_F2, DIGITAL_FLAG_F3, DIGITAL_FLAG_USEQ_F1, DIGITAL_FLAG_USEQ_F2, DIGITAL_FLAG_USEQ_F3 };
        m_Pin = { "P000" };
        m_Pins = { "AllPins" };
        m_Value = { true };
        m_SimulatedValue = { UTL_VOID };

        RunTest();
        DebugDump();
    }
};

//------------------------------------------------------------------------------
class FlagTestNeg02 : public FlagTest
{
public:
    FlagTestNeg02()
    {
        EntryMessage(__func__);

        m_SetFlag = { DIGITAL_FLAG_CPU };
        m_Value = { UTL_VOID, true };

        RunTest();
        DebugDump();
    }
};

//------------------------------------------------------------------------------
class FlagTestNeg03 : public FlagTest
{
public:
    FlagTestNeg03()
    {
        EntryMessage(__func__);

        m_SetFlag = { DIGITAL_FLAG_FAIL };
        m_WaitFlag = { DIGITAL_FLAG_FAIL };
        m_Value = { true };

        RunTest();
        DebugDump();
    }
};

//------------------------------------------------------------------------------
// void DIGITAL.ReadCounter(                   const DigitalCounterS &Counter, UnsignedM   &Value, const UnsignedM &SimulatedValue) 
// void DIGITAL.ReadCounter(const PinM  &Pin,  const DigitalCounterS &Counter, UnsignedM   &Value, const UnsignedM &SimulatedValue) 
// void DIGITAL.ReadCounter(const PinML &Pins, const DigitalCounterS &Counter, UnsignedM1D &Value, const UnsignedM &SimulatedValue) 
//------------------------------------------------------------------------------
class ReadCounterTest : public CommonTest
{
public:
protected:
    ReadCounterTest() : m_Check(true) {}
    
    std::vector<DigitalCounterS> m_Counter;
    std::vector<PinM>  m_Pin;
    std::vector<PinML> m_Pins;

    bool m_Check;

    void RunTestNoPins();
    void RunTestWithPins();

private:
};

void ReadCounterTest::RunTestNoPins()
{
    IMPORT_UT_CONTEXT();

    for(auto itrC(m_Counter.begin()), etrC(m_Counter.end()); itrC != etrC; ++itrC) {
        DigitalCounterS Counter(*itrC);
        UnsignedM ValueM;

        ValueM = 11;
        DIGITAL.ReadCounter(Counter, ValueM, UTL_VOID);
        for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End() && m_Check; ++siteItr) {
            CHECK_EQUAL(0, ValueM[*siteItr]);
        }

        ValueM = 83;
        DIGITAL.ReadCounter(Counter, ValueM, 29);
        for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End() && m_Check; ++siteItr) {
            CHECK_EQUAL(29, ValueM[*siteItr]);
        }
    }
}

void ReadCounterTest::RunTestWithPins()
{
    IMPORT_UT_CONTEXT();

    for(auto itrC(m_Counter.begin()), etrC(m_Counter.end()); itrC != etrC; ++itrC) {
        DigitalCounterS Counter(*itrC);

        for(auto itrPM(m_Pin.begin()), etrPM(m_Pin.end()); itrPM != etrPM; ++itrPM) {
            PinM Pin(*itrPM);
            UnsignedM ValueM;

            ValueM = 93;
            DIGITAL.ReadCounter(Pin, Counter, ValueM, UTL_VOID);
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End() && m_Check; ++siteItr) {
                CHECK_EQUAL(0, ValueM[*siteItr]);
            }

            ValueM = 79;
            DIGITAL.ReadCounter(Pin, Counter, ValueM, 37);
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End() && m_Check; ++siteItr) {
                CHECK_EQUAL(37, ValueM[*siteItr]);
            }
        }

        for(auto itrPML(m_Pins.begin()), etrPML(m_Pins.end()); itrPML != etrPML; ++itrPML) {
            PinML Pins(*itrPML);
            unsigned int NumPins(Pins.GetNumPins());
            UnsignedM1D ValueM1D(NumPins, UnsignedM(0));

            ValueM1D = 17;
            DIGITAL.ReadCounter(Pins, Counter, ValueM1D, UTL_VOID);
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End() && m_Check; ++siteItr) {
                UTL::SITE site(*siteItr);
                for (int i(0); i<NumPins; ++i) {
                    CHECK_EQUAL(0, ValueM1D[site][i]);
                }
            }

            ValueM1D = 103;
            DIGITAL.ReadCounter(Pins, Counter, ValueM1D, 43);
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End() && m_Check; ++siteItr) {
                UTL::SITE site(*siteItr);
                for (int i(0); i<NumPins; ++i) {
                    CHECK_EQUAL(43, ValueM1D[site][i]);
                }
            }
        }
    }
}

//------------------------------------------------------------------------------
class ReadCounterTestPos01 : public ReadCounterTest
{
public:
    ReadCounterTestPos01()
    {
        EntryMessage(__func__);

        m_Counter = { DIGITAL_CYCLE_COUNTER, DIGITAL_INHIBIT_CYCLE_COUNTER,
                      DIGITAL_COUNTER_CA, DIGITAL_COUNTER_CB, DIGITAL_COUNTER_CC, DIGITAL_COUNTER_CD };

        RunTestNoPins();
    }
};

//------------------------------------------------------------------------------
class ReadCounterTestPos02 : public ReadCounterTest
{
public:
    ReadCounterTestPos02()
    {
        EntryMessage(__func__);

        m_Counter = { DIGITAL_FAIL_COUNTER };
        m_Pin = { "P001", "P028", "P009" }; 
        m_Pins = { "AllPins" };

        RunTestWithPins();
    }
};

//------------------------------------------------------------------------------
class ReadCounterTestNeg01 : public ReadCounterTest
{
public:
    ReadCounterTestNeg01()
    {
        EntryMessage(__func__);

        m_Counter = { DIGITAL_CYCLE_COUNTER, DIGITAL_INHIBIT_CYCLE_COUNTER,
                      DIGITAL_COUNTER_CA, DIGITAL_COUNTER_CB, DIGITAL_COUNTER_CC, DIGITAL_COUNTER_CD };

        m_Pin = { "P001" };
        m_Pins = { "AllPins" };
        m_Check = false;

        RunTestWithPins();
    }
};

//------------------------------------------------------------------------------
class ReadCounterTestNeg02 : public ReadCounterTest
{
public:
    ReadCounterTestNeg02()
    {
        EntryMessage(__func__);

        m_Counter = { DIGITAL_FAIL_COUNTER };

        RunTestNoPins();
    }
};

//------------------------------------------------------------------------------
// BEGIN POSITIVE TESTS
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
//------------------------------------------------------------------------------
#if _BurstTest_evX1_DPM_pos
TEST(BurstTest_evX1_DPM_pos)
{
    TestMsg tm("BurstTest_evX1_DPM_pos");

    UnitTestSetupObjects setupObjects("BurstTest_evX1", "MaskTiming", "MaskLevels", "Levels1", "PatSetup_evX1");
    CHECK(setupObjects.Valid());

    CommonTest::SetTestGroup(BurstTest_evX1_DPM_pos);

    ExecutePatternTestPos01();
    ExecutePatternTestPos02();
    ExecutePatternTestPos03();
    ExecutePatternTestPos04();

    ExecutePatternTestPos06();

    StartPatternTestPos01();
    StartPatternTestPos02();
    StartPatternTestPos03();

    TestPatternTestPos01();
    TestPatternTestPos07();
    TestPatternTestPos08();
    TestPatternTestPos09();
    TestPatternTestPos10();
    TestPatternTestPos11();
    TestPatternTestPos12();
    TestPatternTestPos13();
    TestPatternTestPos14();
    TestPatternTestPos15();
    TestPatternTestPos16();

    CaptureCyclesTestPos01();
    CaptureCyclesTestPos02();

    FlagTestPos01();
    FlagTestPos02();
    FlagTestPos03();
    FlagTestPos04();

    ReadCounterTestPos01();
    ReadCounterTestPos02();
}
#endif

//------------------------------------------------------------------------------
//------------------------------------------------------------------------------
#if _BurstTest_evX2_DPM_pos
TEST(BurstTest_evX2_DPM_pos)
{
    TestMsg tm("BurstTest_evX2_DPM_pos");

    UnitTestSetupObjects setupObjects("BurstTest_evX2", "MaskTiming", "MaskLevels", "Levels1", "PatSetup_evX2");
    CHECK(setupObjects.Valid());

    CommonTest::SetTestGroup(BurstTest_evX2_DPM_pos);

    ExecutePatternTestPos01();
    ExecutePatternTestPos02();
    ExecutePatternTestPos03();
    ExecutePatternTestPos04();

    ExecutePatternTestPos06();

    StartPatternTestPos01();
    StartPatternTestPos02();
    StartPatternTestPos03();

    TestPatternTestPos01();
    TestPatternTestPos07();
    TestPatternTestPos08();
    TestPatternTestPos09();
    TestPatternTestPos10();
    TestPatternTestPos11();
    TestPatternTestPos12();
    TestPatternTestPos13();
    TestPatternTestPos14();
    TestPatternTestPos15();
    TestPatternTestPos16();

    CaptureCyclesTestPos01();
    CaptureCyclesTestPos02();

    ReadCounterTestPos01();
    ReadCounterTestPos02();
}
#endif

//------------------------------------------------------------------------------
//------------------------------------------------------------------------------
#if _BurstTest_evX1_CPM_pos
TEST(BurstTest_evX1_CPM_pos)
{
    TestMsg tm("BurstTest_evX1_CPM_pos");

    UnitTestSetupObjects setupObjects("BurstTest_evX1", "MaskTiming", "MaskLevels", "Levels1", "PatSetup_evX1");
    CHECK(setupObjects.Valid());

    CommonTest::SetTestGroup(BurstTest_evX1_CPM_pos);

    ExecutePatternTestPos01();
    ExecutePatternTestPos02();
    ExecutePatternTestPos03();
    ExecutePatternTestPos04();
    ExecutePatternTestPos05();
    ExecutePatternTestPos06();
    ExecutePatternTestPos07();

    StartPatternTestPos01();
    StartPatternTestPos02();
    StartPatternTestPos03();

    TestPatternTestPos01();
    TestPatternTestPos07();
    TestPatternTestPos08();
    TestPatternTestPos09();
    TestPatternTestPos10();
    TestPatternTestPos11();
    TestPatternTestPos12();
    TestPatternTestPos13();
    TestPatternTestPos14();
    TestPatternTestPos15();
    TestPatternTestPos16();

    CaptureCyclesTestPos01();
    CaptureCyclesTestPos02();

    ReadCounterTestPos01();
    ReadCounterTestPos02();
}
#endif

//------------------------------------------------------------------------------
// BEGIN NEGATIVE TESTS
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
//------------------------------------------------------------------------------
#if _BurstTest_evX1_DPM_neg
TEST(BurstTest_evX1_DPM_neg)
{
    TestMsg tm("BurstTest_evX1_DPM_neg");

    UnitTestSetupObjects setupObjects("BurstTest_evX1", "MaskTiming", "MaskLevels", "Levels1", "PatSetup_evX1");
    CHECK(setupObjects.Valid());

    CommonTest::SetTestGroup(BurstTest_evX1_DPM_neg);

    ExecutePatternTestNeg01();
    StartPatternTestNeg01();
    TestPatternTestNeg01();

    CaptureCyclesTestNeg01();
    CaptureCyclesTestNeg02();

    FlagTestNeg01();
    FlagTestNeg02();
    FlagTestNeg03();

    ReadCounterTestNeg01();
    ReadCounterTestNeg02();
}
#endif

//------------------------------------------------------------------------------
// BEGIN PATTERN RESOURCE REPORT TESTS
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
//------------------------------------------------------------------------------
#if _BurstTest_resource_report

namespace {

    //--------------------------------------------------------------------------
    class RedirectPrintf
    {
    public:
        RedirectPrintf(const char* outFile)
        {
            IMPORT_UT_CONTEXT();
            save_stdout = stdout;
            fp = fopen(outFile, "w");
            CHECK_ABORT_FAIL(fp != NULL);
            stdout = fp;
        }
        ~RedirectPrintf()
        {
            stdout = save_stdout;
            fclose(fp);
        }
    private:
        FILE *fp;
        FILE *save_stdout;
    };

    //--------------------------------------------------------------------------
    class CheckReport
    {
    public:
        CheckReport(const char* patsetup)
        {
            IMPORT_UT_CONTEXT();

            EVO_PatSetup* pat_setup = (EVO_PatSetup*)TR_FindSymbol(patsetup, EV_PAT_SETUP);
            CHECK_ABORT_FAIL(pat_setup != NULL);

            // For debugging just run the report without redirecting to file and/or checking gold file.
            static bool skipRedirect = !!::getenv("SKIP_REDIRECT");
            static bool skipCheck    = !!::getenv("SKIP_CHECK");

            std::stringstream reportName, goldName;
            reportName << "ResourceReport_" << patsetup << ".txt";
            goldName << reportName.str() << ".gold";

            if(!skipRedirect) {
                // Pattern report uses std::cout and is checked by this unit test.
                // RedirectCout constructor will re-direct cout to a file.
                // RedirectCout destructor will restore cout.
                RedirectCout rco(reportName.str().c_str());
                CHECK(pat_setup->GetPatternCompileInfo() == true);
            }
            else {
                CHECK(pat_setup->GetPatternCompileInfo() == true);
            }

            if(skipRedirect || skipCheck)
                return;

            // Check that the files match
            std::stringstream cmd;
            cmd << "diff -q " << reportName.str().c_str() << " " << goldName.str().c_str();
            CHECK(system(cmd.str().c_str()) == 0);
        }

    private:
        class RedirectCout
        {
        public:
            RedirectCout(const char* outFile)
            {
                fileOFS.open (outFile);
                backupSB = std::cout.rdbuf();
                std::streambuf *fileSB = fileOFS.rdbuf();
                std::cout.rdbuf(fileSB);
            }
            ~RedirectCout()
            {
                std::cout.rdbuf(backupSB);
                fileOFS.close();
            }
        private:
            std::streambuf *backupSB;
            std::ofstream fileOFS;
        };
    };
};


TEST(BurstTest_resource_report)
{
    TestMsg tm("BurstTest_resource_report");
    {
        UnitTestSetupObjects setupObjects("BurstTest_evX1", "MaskTiming", "MaskLevels", "Levels1", "PatSetup_evX1");
        CHECK(setupObjects.Valid());
        CheckReport("PatSetup_evX1");
    }
    {
        UnitTestSetupObjects setupObjects("BurstTest_evX2", "MaskTiming", "MaskLevels", "Levels1", "PatSetup_evX2");
        CHECK(setupObjects.Valid());
        CheckReport("PatSetup_evX2");
    }
}

TEST(BurstTest_debug_dump)
{
    TestMsg tm("BurstTest_debug_dump");
    {
        RedirectPrintf rpf("BurstTest_debug_dump.txt");
        UTL_BurstLoaderEvent(UTL_BL_DEBUG_DUMP, -1, 0); // Calls pattern allocator
        UTL_BurstLoaderEvent(UTL_BL_DEBUG_DUMP,  0, 0); // Calls burst loader with indentation 0
        UTL_BurstLoaderEvent(UTL_BL_DEBUG_DUMP,  2, 0); // Calls burst loader with indentation 2 (8 spaces)
        UTL_BurstLoaderEvent(UTL_BL_DEBUG_DUMP, -9, 0); // Calls burst loader with indentation 0
    }
}
#endif
