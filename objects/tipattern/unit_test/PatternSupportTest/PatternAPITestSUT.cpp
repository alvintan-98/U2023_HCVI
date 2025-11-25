// ****************************** Unison ***************************************
// PatternAPITestSUT.cpp
// Unit test code for testing pattern APIs
// ****************************** Unison ***************************************

#include <algorithm>
#include <TIPattern.hxx>
#include <PatSetup.hxx>

#include <unit_test/LtxSutMacros.h>
#include <BaseObjSupport.h>

namespace {

    // ---------------------------------------------------------------------------
    static unsigned int api_debug_code = 0;
    // Set the environment variable API_SUT_DEBUG before executing the test. (e.g., $ setenv API_SUT_DEBUG 0x1; PatternSyncRefUsagesTestSUT.ut)
    // 0x00000001 - call EVO_TIPattern::DebugDump(stdout, 0);
    // 0x00000002 - enable debug for GetSyncRefUsages()

    bool do_gcov = false;

    // ---------------------------------------------------------------------------
    static unsigned int htoi(const char* s)
    {
        unsigned int code;
        std::istringstream(s) >> std::hex >> code;
        return (code);
    }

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
    struct DomainSyncRefUsages {
        int domain_id;
        int syncref_id;
        int vector_offset;
        int type4;
    };

    //----------------------------------------------------------------------------
    static DomainSyncRefUsages DomainSyncRefUsages_Pat_SRU_01[] = {
        // --------- ---------- ------------- -------------
        // domain_id syncref_id vector_offset type4instr
        // --------- ---------- ------------- -------------
        {          0,        0,             0, UTL_GENERIC_TRIG },
        {          0,        0,            11, UTL_GENERIC_TRIG },
        {          0,        0,            14, UTL_GENERIC_TRIG },
        {          0,        0,            19, UTL_GENERIC_TRIG },
        {          0,        0,            20, UTL_GENERIC_RESYNC },
        {          0,        0,            31, UTL_GENERIC_TRIG | UTL_GENERIC_RESYNC },
        {          0,        0,            34, UTL_GENERIC_TRIG | UTL_GENERIC_RESYNC },
        {          0,        0,            39, UTL_GENERIC_TRIG | UTL_GENERIC_RESYNC },
        {          0,        0,            40, UTL_GENERIC_RESYNC },
        {          0,        0,            51, UTL_GENERIC_RESYNC },
        {          0,        0,            54, UTL_GENERIC_RESYNC },
        {          0,        0,            59, UTL_GENERIC_RESYNC },
        {          0,        1,             1, UTL_GENERIC_TRIG },
        {          0,        1,            11, UTL_GENERIC_TRIG },
        {          0,        1,            15, UTL_GENERIC_TRIG },
        {          0,        1,            19, UTL_GENERIC_TRIG },
        {          0,        1,            21, UTL_GENERIC_TRIG },
        {          0,        1,            31, UTL_GENERIC_TRIG | UTL_GENERIC_RESYNC },
        {          0,        1,            35, UTL_GENERIC_TRIG | UTL_GENERIC_RESYNC },
        {          0,        1,            39, UTL_GENERIC_TRIG | UTL_GENERIC_RESYNC },
        {          0,        1,            41, UTL_GENERIC_RESYNC },
        {          0,        1,            51, UTL_GENERIC_RESYNC },
        {          0,        1,            55, UTL_GENERIC_RESYNC },
        {          0,        1,            59, UTL_GENERIC_RESYNC },
        {          0,        2,             2, UTL_GENERIC_TRIG },
        {          0,        2,            11, UTL_GENERIC_TRIG },
        {          0,        2,            14, UTL_GENERIC_TRIG },
        {          0,        2,            19, UTL_GENERIC_TRIG },
        {          0,        2,            22, UTL_GENERIC_RESYNC },
        {          0,        2,            31, UTL_GENERIC_TRIG | UTL_GENERIC_RESYNC },
        {          0,        2,            34, UTL_GENERIC_TRIG | UTL_GENERIC_RESYNC },
        {          0,        2,            39, UTL_GENERIC_TRIG | UTL_GENERIC_RESYNC },
        {          0,        2,            42, UTL_GENERIC_RESYNC },
        {          0,        2,            51, UTL_GENERIC_RESYNC },
        {          0,        2,            54, UTL_GENERIC_RESYNC },
        {          0,        2,            59, UTL_GENERIC_RESYNC },
        {          0,        3,             3, UTL_GENERIC_TRIG },
        {          0,        3,            12, UTL_GENERIC_TRIG },
        {          0,        3,            15, UTL_GENERIC_TRIG },
        {          0,        3,            19, UTL_GENERIC_TRIG },
        {          0,        3,            23, UTL_GENERIC_TRIG },
        {          0,        3,            32, UTL_GENERIC_TRIG | UTL_GENERIC_RESYNC },
        {          0,        3,            35, UTL_GENERIC_TRIG | UTL_GENERIC_RESYNC },
        {          0,        3,            39, UTL_GENERIC_TRIG | UTL_GENERIC_RESYNC },
        {          0,        3,            43, UTL_GENERIC_RESYNC },
        {          0,        3,            52, UTL_GENERIC_RESYNC },
        {          0,        3,            55, UTL_GENERIC_RESYNC },
        {          0,        3,            59, UTL_GENERIC_RESYNC },
        {          0,        4,             4, UTL_GENERIC_TRIG },
        {          0,        4,            12, UTL_GENERIC_TRIG },
        {          0,        4,            16, UTL_GENERIC_TRIG },
        {          0,        4,            19, UTL_GENERIC_TRIG },
        {          0,        4,            24, UTL_GENERIC_RESYNC },
        {          0,        4,            32, UTL_GENERIC_TRIG | UTL_GENERIC_RESYNC },
        {          0,        4,            36, UTL_GENERIC_TRIG | UTL_GENERIC_RESYNC },
        {          0,        4,            39, UTL_GENERIC_TRIG | UTL_GENERIC_RESYNC },
        {          0,        4,            44, UTL_GENERIC_RESYNC },
        {          0,        4,            52, UTL_GENERIC_RESYNC },
        {          0,        4,            56, UTL_GENERIC_RESYNC },
        {          0,        4,            59, UTL_GENERIC_RESYNC },
        {          0,        5,             5, UTL_GENERIC_TRIG },
        {          0,        5,            12, UTL_GENERIC_TRIG },
        {          0,        5,            17, UTL_GENERIC_TRIG },
        {          0,        5,            19, UTL_GENERIC_TRIG },
        {          0,        5,            25, UTL_GENERIC_TRIG },
        {          0,        5,            32, UTL_GENERIC_TRIG | UTL_GENERIC_RESYNC },
        {          0,        5,            37, UTL_GENERIC_TRIG | UTL_GENERIC_RESYNC },
        {          0,        5,            39, UTL_GENERIC_TRIG | UTL_GENERIC_RESYNC },
        {          0,        5,            45, UTL_GENERIC_RESYNC },
        {          0,        5,            52, UTL_GENERIC_RESYNC },
        {          0,        5,            57, UTL_GENERIC_RESYNC },
        {          0,        5,            59, UTL_GENERIC_RESYNC },
        {          0,        6,             6, UTL_GENERIC_TRIG },
        {          0,        6,            12, UTL_GENERIC_TRIG },
        {          0,        6,            16, UTL_GENERIC_TRIG },
        {          0,        6,            19, UTL_GENERIC_TRIG },
        {          0,        6,            26, UTL_GENERIC_RESYNC },
        {          0,        6,            32, UTL_GENERIC_TRIG | UTL_GENERIC_RESYNC },
        {          0,        6,            36, UTL_GENERIC_TRIG | UTL_GENERIC_RESYNC },
        {          0,        6,            39, UTL_GENERIC_TRIG | UTL_GENERIC_RESYNC },
        {          0,        6,            46, UTL_GENERIC_RESYNC },
        {          0,        6,            52, UTL_GENERIC_RESYNC },
        {          0,        6,            56, UTL_GENERIC_RESYNC },
        {          0,        6,            59, UTL_GENERIC_RESYNC },
        {          0,        7,             7, UTL_GENERIC_TRIG },
        {          0,        7,            13, UTL_GENERIC_TRIG },
        {          0,        7,            17, UTL_GENERIC_TRIG },
        {          0,        7,            19, UTL_GENERIC_TRIG },
        {          0,        7,            27, UTL_GENERIC_TRIG },
        {          0,        7,            33, UTL_GENERIC_TRIG | UTL_GENERIC_RESYNC },
        {          0,        7,            37, UTL_GENERIC_TRIG | UTL_GENERIC_RESYNC },
        {          0,        7,            39, UTL_GENERIC_TRIG | UTL_GENERIC_RESYNC },
        {          0,        7,            47, UTL_GENERIC_RESYNC },
        {          0,        7,            53, UTL_GENERIC_RESYNC },
        {          0,        7,            57, UTL_GENERIC_RESYNC },
        {          0,        7,            59, UTL_GENERIC_RESYNC },
        {          0,        8,             8, UTL_GENERIC_TRIG },
        {          0,        8,            13, UTL_GENERIC_TRIG },
        {          0,        8,            18, UTL_GENERIC_TRIG },
        {          0,        8,            19, UTL_GENERIC_TRIG },
        {          0,        8,            28, UTL_GENERIC_RESYNC },
        {          0,        8,            33, UTL_GENERIC_TRIG | UTL_GENERIC_RESYNC },
        {          0,        8,            38, UTL_GENERIC_RESYNC },
        {          0,        8,            39, UTL_GENERIC_TRIG | UTL_GENERIC_RESYNC },
        {          0,        8,            48, UTL_GENERIC_RESYNC },
        {          0,        8,            53, UTL_GENERIC_RESYNC },
        {          0,        8,            58, UTL_GENERIC_RESYNC },
        {          0,        8,            59, UTL_GENERIC_RESYNC }
    };

    //----------------------------------------------------------------------------
    static DomainSyncRefUsages DomainSyncRefUsages_Pat_SRU_02[] = {
        // --------- ---------- ------------- -------------
        // domain_id syncref_id vector_offset type4instr
        // --------- ---------- ------------- -------------
        {          0,        1,             1, UTL_GENERIC_TRIG },
        {          0,        2,             3, UTL_GENERIC_RESYNC }
    };

    //----------------------------------------------------------------------------
    static DomainSyncRefUsages DomainSyncRefUsages_Pat_SRU_03[] = {
        // --------- ---------- ------------- -------------
        // domain_id syncref_id vector_offset type4instr
        // --------- ---------- ------------- -------------
        {          2,        10,              1, UTL_GENERIC_TRIG },
        {          2,        11,              3, UTL_GENERIC_RESYNC },
        {          3,        21,              0, UTL_GENERIC_TRIG },
        {          3,        24,              3, UTL_GENERIC_RESYNC }
    };

    //----------------------------------------------------------------------------
    struct PatternSyncRefUsagesValidationStruct {
        int Index;
        const char* PatName;
        int NumDomains;
        DomainSyncRefUsages *Usages;
    };

    //----------------------------------------------------------------------------
    static PatternSyncRefUsagesValidationStruct PatternValidationData[] = {
        // -----  ----------------  ---------- --------------------------------
        // Index           PatName  NumDomains                           Usages
        // -----  ----------------  ---------- --------------------------------
        {      0,     "Pat_SRU_01",          1,  DomainSyncRefUsages_Pat_SRU_01 },
        {      1,     "Pat_SRU_02",          1,  DomainSyncRefUsages_Pat_SRU_02 },
        {      2,     "Pat_SRU_03",          2,  DomainSyncRefUsages_Pat_SRU_03 }
    };

    static int NumPatternValidationData = sizeof(PatternValidationData)/sizeof(struct PatternSyncRefUsagesValidationStruct);

    //----------------------------------------------------------------------------
    static DomainSyncRefUsages DomainSyncRefUsages_Pat_SRU_02_AfterInsertVectorsAndSetSyncRefs[] = {
        // --------- ---------- ------------- -------------
        // domain_id syncref_id vector_offset type4instr
        // --------- ---------- ------------- -------------
        {          0,        0,             5, UTL_GENERIC_TRIG | UTL_GENERIC_RESYNC },
        {          0,        2,             7, UTL_GENERIC_RESYNC },
        {          0,        2,             5, UTL_GENERIC_TRIG | UTL_GENERIC_RESYNC },
        {          0,        3,             6, UTL_GENERIC_TRIG },
        {          0,        4,             4, UTL_GENERIC_RESYNC },
        {          0,        5,             3, UTL_GENERIC_TRIG },
        {          0,        5,             6, UTL_GENERIC_TRIG },
        {          0,        6,             0, UTL_GENERIC_TRIG },
        {          0,        6,             5, UTL_GENERIC_TRIG | UTL_GENERIC_RESYNC },
        {          0,        8,             0, UTL_GENERIC_TRIG }
    };

    //----------------------------------------------------------------------------
    static DomainSyncRefUsages DomainSyncRefUsages_Pat_SRU_02_AfterDelete_1[] = {
        // --------- ---------- ------------- -------------
        // domain_id syncref_id vector_offset type4instr
        // --------- ---------- ------------- -------------
        {          0,        0,             4, UTL_GENERIC_TRIG | UTL_GENERIC_RESYNC },
        {          0,        2,             6, UTL_GENERIC_RESYNC },
        {          0,        2,             4, UTL_GENERIC_TRIG | UTL_GENERIC_RESYNC },
        {          0,        3,             5, UTL_GENERIC_TRIG },
        {          0,        4,             3, UTL_GENERIC_RESYNC },
        {          0,        5,             2, UTL_GENERIC_TRIG },
        {          0,        5,             5, UTL_GENERIC_TRIG },
        {          0,        6,             4, UTL_GENERIC_TRIG | UTL_GENERIC_RESYNC }
    };

    //----------------------------------------------------------------------------
    static DomainSyncRefUsages DomainSyncRefUsages_Pat_SRU_02_AfterDelete_2[] = {
        // --------- ---------- ------------- -------------
        // domain_id syncref_id vector_offset type4instr
        // --------- ---------- ------------- -------------
        {          0,        0,             2, UTL_GENERIC_TRIG | UTL_GENERIC_RESYNC },
        {          0,        2,             4, UTL_GENERIC_RESYNC },
        {          0,        2,             2, UTL_GENERIC_TRIG | UTL_GENERIC_RESYNC },
        {          0,        3,             3, UTL_GENERIC_TRIG },
        {          0,        5,             3, UTL_GENERIC_TRIG },
        {          0,        6,             2, UTL_GENERIC_TRIG | UTL_GENERIC_RESYNC }
    };

    //----------------------------------------------------------------------------
    static DomainSyncRefUsages DomainSyncRefUsages_Pat_SRU_03_AfterSetSyncRefsDR8[] = {
        // --------- ---------- ------------- -------------
        // domain_id syncref_id vector_offset type4instr
        // --------- ---------- ------------- -------------
        {          2,        10,             1, UTL_GENERIC_TRIG },
        {          2,        12,             1, UTL_GENERIC_TRIG },
        {          2,        14,             0, UTL_GENERIC_TRIG },
        {          2,        15,             3, UTL_GENERIC_RESYNC },
        {          2,        17,             2, UTL_GENERIC_TRIG },
        {          3,        21,             0, UTL_GENERIC_TRIG },
        {          3,        24,             3, UTL_GENERIC_RESYNC }
    };

    //----------------------------------------------------------------------------
    static DomainSyncRefUsages DomainSyncRefUsages_Pat_SRU_03_AfterSetSyncRefsDR4[] = {
        // --------- ---------- ------------- -------------
        // domain_id syncref_id vector_offset type4instr
        // --------- ---------- ------------- -------------
        {          2,        10,             1, UTL_GENERIC_TRIG },
        {          2,        12,             1, UTL_GENERIC_TRIG },
        {          2,        14,             0, UTL_GENERIC_TRIG },
        {          2,        15,             3, UTL_GENERIC_RESYNC },
        {          2,        17,             2, UTL_GENERIC_TRIG },
        {          3,        21,             0, UTL_GENERIC_TRIG },
        {          3,        24,             3, UTL_GENERIC_RESYNC },
        {          3,        25,             0, UTL_GENERIC_TRIG },
        {          3,        25,             1, UTL_GENERIC_TRIG },
        {          3,        25,             2, UTL_GENERIC_TRIG },
        {          3,        25,             3, UTL_GENERIC_RESYNC },
        {          3,        25,             4, UTL_GENERIC_TRIG },
        {          3,        25,             5, UTL_GENERIC_TRIG },
        {          3,        25,             6, UTL_GENERIC_TRIG },
        {          3,        25,             7, UTL_GENERIC_TRIG }
    };

    // ---------------------------------------------------------------------------
    void CheckUsages(const char* msg,
                     const char* PatName, 
                     int NumDomains, 
                     const DomainSyncRefUsages *Usages,
                     bool doCheck=true);

    void CheckUsages(const char* msg,
                     const char* PatName, 
                     int NumDomains, 
                     const DomainSyncRefUsages *Usages,
                     bool doCheck)
    {
        IMPORT_UT_CONTEXT();

        // [d] directly called
        // [i] indirectly called
        //
        // [d] void UTLSrcPatVarSupport::GetSyncRefUsages(std::map<int, std::vector<std::pair<int,int> > > &sync_ref_usages) const
        // [i] void PatternLV::GetSyncRefUsages (std::map<int, std::vector<std::pair<int,int> > > &syncref_usages_map) const
        // [i] Int2dArray& PatternLV::GetSyncRefUsagesSubObj() const
        // [i] Int2dArray& EVP_TriggerRefData::GetSyncRefUsages()

        std::cout << "-- CheckUsages for pattern " << PatName << ": " << msg << std::endl;

        if(api_debug_code & 0x2) {
            std::cout << "        // --------- ---------- ------------- -------------" << std::endl;
            std::cout << "        // domain_id syncref_id vector_offset type4instr" << std::endl;
            std::cout << "        // --------- ---------- ------------- -------------" << std::endl;
        }

        EVO_TIPattern *tipat_ptr = (EVO_TIPattern*)TR_FindSymbol(PatName, EV_TI_PATTERN);
        CHECK(tipat_ptr != NULL);

        UTLPatternSupport pat_support(tipat_ptr->GetTIPatternID());
        CHECK(pat_support.Valid() == true);

        CHECK_EQUAL(NumDomains, tipat_ptr->GetNumDomains());

        int usages_index(0);
        UTLDigitalSliceIter ds_iter = pat_support.GetDigitalSliceIter();
        for (ds_iter.Begin(); !ds_iter.End(); ++ds_iter) {
            UTLDigitalSlice ds(*ds_iter);
            int domain_id = ds.GetDomainId();

            UTLSrcPatVarSupport src_pat_support = pat_support.GetSourcePatternVar(ds);
            CHECK(src_pat_support.Valid() == true);
            
            std::map<int, std::vector<std::pair<int,int> > > sync_ref_usages;
            src_pat_support.GetSyncRefUsages (sync_ref_usages);

            std::map<int, std::vector<std::pair<int,int> > >::iterator itr_map(sync_ref_usages.begin()), etr_map(sync_ref_usages.end());
            for( ; itr_map != etr_map; ++itr_map) {
                int syncref_id(itr_map->first);
                std::vector<std::pair<int,int> > usage_vec(itr_map->second);
                std::vector<std::pair<int,int> >::iterator itr_vec(usage_vec.begin()), etr_vec(usage_vec.end());
                for( ; itr_vec != etr_vec; ++itr_vec) {
                    int vector_offset(itr_vec->first);
                    int microinstr_id(itr_vec->second);
                    UTLPatternMicroInstrData uinstrData = src_pat_support.GetMicroInstrData(microinstr_id);
                    int type4 = uinstrData.GetPinReferenceInstrs();
                    if(doCheck) {
                        CHECK_EQUAL(Usages[usages_index].domain_id, domain_id);
                        CHECK_EQUAL(Usages[usages_index].syncref_id, syncref_id);
                        CHECK_EQUAL(Usages[usages_index].vector_offset, vector_offset);
                        CHECK_EQUAL(Usages[usages_index].type4, type4);
                        ++usages_index;
                    }
                    if(api_debug_code & 0x2) {
                        std::cout << "        {          "
                                  << domain_id
                                  << ",        "
                                  << syncref_id
                                  << ",             "
                                  << vector_offset << ", ";
                        if (type4 = (UTL_GENERIC_TRIG | UTL_GENERIC_RESYNC))
                            cout << "UTL_GENERIC_TRIG | UTL_GENERIC_RESYNC";
                        else if (type4 == UTL_GENERIC_TRIG)
                            cout << "UTL_GENERIC_TRIG";
                        else if (type4 == UTL_GENERIC_RESYNC)
                            cout << "UTL_GENERIC_RESYNC";
                        cout << " }," << std::endl;
                    }
                }
            }
        }
    }

}; // namespace

// ---------------------------------------------------------------------------
// This should be the 1st TEST to ensure these variables gets set correctly
TEST(SetGlobalDebugEnvironment)
{
    TestMsg tm("SetGlobalDebugEnvironment");
    const char *SUT_DEBUG_STRING = getenv("API_SUT_DEBUG");
    if (SUT_DEBUG_STRING != NULL) {
        api_debug_code = htoi(SUT_DEBUG_STRING);
    }
    std::cout << "-- API_SUT_DEBUG (input string) : " 
              << ((SUT_DEBUG_STRING != NULL) ? SUT_DEBUG_STRING : "(null)") 
              << " - api_debug_code : 0x" << std::hex << api_debug_code << std::dec << ")" << std::endl;
}

// ---------------------------------------------------------------------------
TEST(UTLSrcPatVarSupport_GetSyncRefUsages)
{
    TestMsg tm("UTLSrcPatVarSupport_GetSyncRefUsages");
    UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);

    for (int pat_index = 0; pat_index < NumPatternValidationData; ++pat_index) {

        CheckUsages("Initial Validation",
                    PatternValidationData[pat_index].PatName, 
                    PatternValidationData[pat_index].NumDomains, 
                    PatternValidationData[pat_index].Usages);

        if ((do_gcov) || (api_debug_code & 0x1)) {
            EVO_TIPattern *tipat_ptr = (EVO_TIPattern*)TR_FindSymbol(PatternValidationData[pat_index].PatName, EV_TI_PATTERN);
            CHECK(tipat_ptr != NULL);
            for (int domain_index = 0; domain_index < PatternValidationData[pat_index].NumDomains; ++domain_index) {
                PatternLV* generic_patlv_ptr = tipat_ptr->GetGenericPatternLVI(domain_index);
                CHECK(generic_patlv_ptr != NULL);
                generic_patlv_ptr->DebugDump__vtl(stdout);
            }
        }
    }
}

// ---------------------------------------------------------------------------
TEST(SyncRefUsages_IncrementalEdit)
{
    TestMsg tm("SyncRefUsages_IncrementalEdit");
    UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);

    // [d] directly called
    // [i] indirectly called
    //
    // [d] int  PatternLV::InsertVector(int vector_number, int num_vectors)
    // [d] int  PatternLV::DeleteVector(int vector_number, int num_vectors)
    // [d] bool PatternLV::SetSyncRefs(int vectorOffset, const std::string& syncRefsIn)
    // [d] void PatternLV::DebugDump__vtl (FILE *file, unsigned int indent, const char* selector) const
    // [i] void PatternLV::AddSyncRefUsage (int syncrefid, int vector_offset)
    // [i] void PatternLV::RemoveSyncRefUsage (int syncrefid, int vector_offset)

    const char* PatName("Pat_SRU_02");
    int NumDomains(1);

    EVO_TIPattern *tipat_ptr = (EVO_TIPattern*)TR_FindSymbol(PatName, EV_TI_PATTERN);
    CHECK(tipat_ptr != NULL);

    UTLPatternSupport pat_support(tipat_ptr->GetTIPatternID());
    CHECK(pat_support.Valid() == true);

    CHECK_EQUAL(NumDomains, tipat_ptr->GetNumDomains());

    int domain_index = 0;
    PatternLV* generic_patlv_ptr = tipat_ptr->GetGenericPatternLVI(domain_index);
    CHECK(generic_patlv_ptr != NULL);

    int status(-1);
    bool pass(false);
    std::string vectorString;
    std::string syncRefsString;

    //--------------------------------------------------------------------------
    // Pattern Pat_SRU_02 before incremental edit
    //
    // SyncRef {
    //       SR0   ,SR1   ,SR2   ,SR3   ,SR4   ,SR5   ,SR6   ,SR7   ,SR8   }
    // *0*; [      ,      ,      ,      ,      ,      ,      ,      ,      ]
    // *0*; [      ,TRIG  ,      ,      ,      ,      ,      ,      ,      ]
    // *0*; [      ,      ,      ,      ,      ,      ,      ,      ,      ]
    // *0*; [      ,      ,RESYNC,      ,      ,      ,      ,      ,      ]
    //--------------------------------------------------------------------------

    status = generic_patlv_ptr->InsertVector(3, 4);
    CHECK(status == 0);

    vectorString = "1";
    pass = generic_patlv_ptr->SetVectorAliases(3, vectorString); CHECK(pass == true);
    pass = generic_patlv_ptr->SetVectorAliases(4, vectorString); CHECK(pass == true);
    pass = generic_patlv_ptr->SetVectorAliases(5, vectorString); CHECK(pass == true);
    pass = generic_patlv_ptr->SetVectorAliases(6, vectorString); CHECK(pass == true);

    //                SyncRef
    //                ---------
    //                012345678
    syncRefsString = "      T T";    pass = generic_patlv_ptr->SetSyncRefs(0, syncRefsString); CHECK(pass);
    syncRefsString = "";             pass = generic_patlv_ptr->SetSyncRefs(1, syncRefsString); CHECK(pass); // intentionally empty string
                                                                                                            // intentionally skip vector 2
    syncRefsString = "     T";       pass = generic_patlv_ptr->SetSyncRefs(3, syncRefsString); CHECK(pass); // intentionally short string
    syncRefsString = "    R       "; pass = generic_patlv_ptr->SetSyncRefs(4, syncRefsString); CHECK(pass); // intentionally long string
    syncRefsString = "R T   R  ";    pass = generic_patlv_ptr->SetSyncRefs(5, syncRefsString); CHECK(pass);
    syncRefsString = "   T T   ";    pass = generic_patlv_ptr->SetSyncRefs(6, syncRefsString); CHECK(pass);
    syncRefsString = "  T      ";    pass = generic_patlv_ptr->SetSyncRefs(7, syncRefsString); CHECK(pass);

    CheckUsages("AfterInsertVectorsAndSetSyncRefs",
                PatName, 
                NumDomains, 
                DomainSyncRefUsages_Pat_SRU_02_AfterInsertVectorsAndSetSyncRefs);

    if (api_debug_code & 0x1)
        generic_patlv_ptr->DebugDump__vtl(stdout);

    //--------------------------------------------------------------------------
    // Pattern Pat_SRU_02 AfterInsertVectorsAndSetSyncRefs
    //
    // SyncRef {
    //       SR0   ,SR1   ,SR2   ,SR3   ,SR4   ,SR5   ,SR6   ,SR7   ,SR8   }
    // *0*; [      ,      ,      ,      ,      ,      ,TRIG  ,      ,TRIG  ] // 0 existing vector add 2 TRIG
    // *0*; [      ,      ,      ,      ,      ,      ,      ,      ,      ] // 1 existing vector del 1 TRIG
    // *0*; [      ,      ,      ,      ,      ,      ,      ,      ,      ] // 2 existing vector no change
    // *1*; [      ,      ,      ,      ,      ,TRIG  ,      ,      ,      ] // 3 insert   vector add 1 TRIG
    // *1*; [      ,      ,      ,      ,RESYNC,      ,      ,      ,      ] // 4 insert   vector add 1 RESYNC
    // *1*; [RESYNC,      ,TRIG  ,      ,      ,      ,RESYNC,      ,      ] // 5 insert   vector add 1 TRIG and 2 RESYNC
    // *1*; [      ,      ,      ,TRIG  ,      ,TRIG  ,      ,      ,      ] // 6 insert   vector add 2 TRIG
    // *0*; [      ,      ,TRIG  ,      ,      ,      ,      ,      ,      ] // 7 existing vector replace RESYNC with TRIG
    //--------------------------------------------------------------------------

    status = generic_patlv_ptr->DeleteVector(0, 1); CHECK(status == 0);

    CheckUsages("AfterDelete_1",
                PatName, 
                NumDomains, 
                DomainSyncRefUsages_Pat_SRU_02_AfterDelete_1);

    if (api_debug_code & 0x1)
        generic_patlv_ptr->DebugDump__vtl(stdout);

    //--------------------------------------------------------------------------
    // Pattern Pat_SRU_02 AfterDelete_1
    //
    // SyncRef {
    //       SR0   ,SR1   ,SR2   ,SR3   ,SR4   ,SR5   ,SR6   ,SR7   ,SR8   }
    // *0*; [      ,      ,      ,      ,      ,      ,      ,      ,      ]
    // *0*; [      ,      ,      ,      ,      ,      ,      ,      ,      ]
    // *1*; [      ,      ,      ,      ,      ,TRIG  ,      ,      ,      ]
    // *1*; [      ,      ,      ,      ,RESYNC,      ,      ,      ,      ]
    // *1*; [RESYNC,      ,TRIG  ,      ,      ,      ,RESYNC,      ,      ]
    // *1*; [      ,      ,      ,TRIG  ,      ,TRIG  ,      ,      ,      ]
    // *0*; [      ,      ,TRIG  ,      ,      ,      ,      ,      ,      ]
    //--------------------------------------------------------------------------

    status = generic_patlv_ptr->DeleteVector(2, 2); CHECK(status == 0);

    CheckUsages("AfterDelete_2",
                PatName, 
                NumDomains, 
                DomainSyncRefUsages_Pat_SRU_02_AfterDelete_2);

    if (api_debug_code & 0x1)
        generic_patlv_ptr->DebugDump__vtl(stdout);

    //--------------------------------------------------------------------------
    // Pattern Pat_SRU_02 AfterDelete_2
    //
    // SyncRef {
    //       SR0   ,SR1   ,SR2   ,SR3   ,SR4   ,SR5   ,SR6   ,SR7   ,SR8   }
    // *0*; [      ,      ,      ,      ,      ,      ,      ,      ,      ]
    // *0*; [      ,      ,      ,      ,      ,      ,      ,      ,      ]
    // *1*; [RESYNC,      ,TRIG  ,      ,      ,      ,RESYNC,      ,      ]
    // *1*; [      ,      ,      ,TRIG  ,      ,TRIG  ,      ,      ,      ]
    // *0*; [      ,      ,TRIG  ,      ,      ,      ,      ,      ,      ]
    //--------------------------------------------------------------------------

}

// ---------------------------------------------------------------------------
TEST(SyncRefUsages_IncrementalEdit_MTD)
{
    TestMsg tm("SyncRefUsages_IncrementalEdit_MTD");
    UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);

    // [d] directly called
    // [i] indirectly called
    //
    // [d] int  PatternLV::InsertVector(int vector_number, int num_vectors)
    // [d] int  PatternLV::DeleteVector(int vector_number, int num_vectors)
    // [d] bool PatternLV::SetSyncRefs(int vectorOffset, const std::string& syncRefsIn)
    // [d] void PatternLV::DebugDump__vtl (FILE *file, unsigned int indent, const char* selector) const
    // [i] void PatternLV::AddSyncRefUsage (int syncrefid, int vector_offset)
    // [i] void PatternLV::RemoveSyncRefUsage (int syncrefid, int vector_offset)

    const char* PatName("Pat_SRU_03");
    int NumDomains(2);

    EVO_TIPattern *tipat_ptr = (EVO_TIPattern*)TR_FindSymbol(PatName, EV_TI_PATTERN);
    CHECK(tipat_ptr != NULL);

    UTLPatternSupport pat_support(tipat_ptr->GetTIPatternID());
    CHECK(pat_support.Valid() == true);

    CHECK_EQUAL(NumDomains, tipat_ptr->GetNumDomains());

    int domain_index = 0;
    PatternLV* generic_patlv_ptr = tipat_ptr->GetGenericPatternLVI(domain_index);
    CHECK(generic_patlv_ptr != NULL);

    //int status(-1);
    bool pass(false);
    std::string vectorString;
    std::string syncRefsString;

    //--------------------------------------------------------------------------
    // Pattern Pat_SRU_03 before incremental edit
    //
    // Domain DR8 {
    // SyncRef { 
    //       SR0   ,SR1   ,SR2   ,SR3   ,SR4   ,SR5   ,SR6   ,SR7   ,SR8   }
    // *0*; [      ,      ,      ,      ,      ,      ,      ,      ,      ] // frame 1
    // *0*; [      ,TRIG  ,      ,      ,      ,      ,      ,      ,      ] // frame 2
    // *0*; [      ,      ,      ,      ,      ,      ,      ,      ,      ] // frame 3
    // *0*; [      ,      ,RESYNC,      ,      ,      ,      ,      ,      ] // frame 4
    //
    // Domain DR4 {
    // SyncRef { 
    //       SR0   ,SR1   ,SR2   ,SR3   ,SR4   ,SR5   ,SR6   ,SR7   ,SR8   }
    // *0*; [      ,      ,      ,TRIG  ,      ,      ,      ,      ,      ] // frame 1
    // *0*; [      ,      ,      ,      ,      ,      ,      ,      ,      ]
    // *0*; [      ,      ,      ,      ,      ,      ,      ,      ,      ] // frame 2
    // *0*; [      ,      ,      ,      ,      ,      ,      ,RESYNC,      ]
    // *0*; [      ,      ,      ,      ,      ,      ,      ,      ,      ] // frame 3
    // *0*; [      ,      ,      ,      ,      ,      ,      ,      ,      ]
    // *0*; [      ,      ,      ,      ,      ,      ,      ,      ,      ] // frame 4
    // *0*; [      ,      ,      ,      ,      ,      ,      ,      ,      ]
    //--------------------------------------------------------------------------

    //                SyncRef
    //                ---------
    //                012345678
    syncRefsString = "     T   "; pass = generic_patlv_ptr->SetSyncRefs(0, syncRefsString); CHECK(pass);
    syncRefsString = " R T     "; pass = generic_patlv_ptr->SetSyncRefs(1, syncRefsString); CHECK(pass);
    syncRefsString = "        T"; pass = generic_patlv_ptr->SetSyncRefs(2, syncRefsString); CHECK(pass);
    syncRefsString = "      R  "; pass = generic_patlv_ptr->SetSyncRefs(3, syncRefsString); CHECK(pass);

    CheckUsages("AfterSetSyncRefsDR8",
                PatName, 
                NumDomains, 
                DomainSyncRefUsages_Pat_SRU_03_AfterSetSyncRefsDR8);

    if (api_debug_code & 0x1)
        generic_patlv_ptr->DebugDump__vtl(stdout);

    //--------------------------------------------------------------------------
    // Pattern Pat_SRU_03 AfterSetSyncRefsDR8
    //
    // Domain DR8 {
    // SyncRef { 
    //       SR0   ,SR1   ,SR2   ,SR3   ,SR4   ,SR5   ,SR6   ,SR7   ,SR8   }
    // *0*; [      ,      ,      ,      ,      ,TRIG  ,      ,      ,      ] // frame 1
    // *0*; [      ,RESYNC,      ,TRIG  ,      ,      ,      ,      ,      ] // frame 2
    // *0*; [      ,      ,      ,      ,      ,      ,      ,      ,TRIG  ] // frame 3
    // *0*; [      ,      ,      ,      ,      ,      ,RESYNC,      ,      ] // frame 4
    //
    // Domain DR4 {
    // SyncRef { 
    //       SR0   ,SR1   ,SR2   ,SR3   ,SR4   ,SR5   ,SR6   ,SR7   ,SR8   }
    // *0*; [      ,      ,      ,TRIG  ,      ,      ,      ,      ,      ] // frame 1
    // *0*; [      ,      ,      ,      ,      ,      ,      ,      ,      ]
    // *0*; [      ,      ,      ,      ,      ,      ,      ,      ,      ] // frame 2
    // *0*; [      ,      ,      ,      ,      ,      ,      ,RESYNC,      ]
    // *0*; [      ,      ,      ,      ,      ,      ,      ,      ,      ] // frame 3
    // *0*; [      ,      ,      ,      ,      ,      ,      ,      ,      ]
    // *0*; [      ,      ,      ,      ,      ,      ,      ,      ,      ] // frame 4
    // *0*; [      ,      ,      ,      ,      ,      ,      ,      ,      ]
    //--------------------------------------------------------------------------

    domain_index = 1;
    generic_patlv_ptr = tipat_ptr->GetGenericPatternLVI(domain_index);
    CHECK(generic_patlv_ptr != NULL);

    //status = -1;
    pass = false;

    //                SyncRef
    //                ---------
    //                012345678
    syncRefsString = "   T    T"; pass = generic_patlv_ptr->SetSyncRefs(0, syncRefsString); CHECK(pass);
    syncRefsString = "        T"; pass = generic_patlv_ptr->SetSyncRefs(1, syncRefsString); CHECK(pass);
    syncRefsString = "        T"; pass = generic_patlv_ptr->SetSyncRefs(2, syncRefsString); CHECK(pass);
    syncRefsString = "       RT"; pass = generic_patlv_ptr->SetSyncRefs(3, syncRefsString); CHECK(pass);
    syncRefsString = "        T"; pass = generic_patlv_ptr->SetSyncRefs(4, syncRefsString); CHECK(pass);
    syncRefsString = "        T"; pass = generic_patlv_ptr->SetSyncRefs(5, syncRefsString); CHECK(pass);
    syncRefsString = "        T"; pass = generic_patlv_ptr->SetSyncRefs(6, syncRefsString); CHECK(pass);
    syncRefsString = "        T"; pass = generic_patlv_ptr->SetSyncRefs(7, syncRefsString); CHECK(pass);

    CheckUsages("AfterSetSyncRefsDR4",
                PatName, 
                NumDomains, 
                DomainSyncRefUsages_Pat_SRU_03_AfterSetSyncRefsDR4);

    if (api_debug_code & 0x1)
        generic_patlv_ptr->DebugDump__vtl(stdout);

    //--------------------------------------------------------------------------
    // Pattern Pat_SRU_03 AfterSetSyncRefsDR4
    //
    // Domain DR8 {
    // SyncRef { 
    //       SR0   ,SR1   ,SR2   ,SR3   ,SR4   ,SR5   ,SR6   ,SR7   ,SR8   }
    // *0*; [      ,      ,      ,      ,      ,TRIG  ,      ,      ,      ] // frame 1
    // *0*; [      ,RESYNC,      ,TRIG  ,      ,      ,      ,      ,      ] // frame 2
    // *0*; [      ,      ,      ,      ,      ,      ,      ,      ,TRIG  ] // frame 3
    // *0*; [      ,      ,      ,      ,      ,      ,RESYNC,      ,      ] // frame 4
    //
    // Domain DR4 {
    // SyncRef { 
    //       SR0   ,SR1   ,SR2   ,SR3   ,SR4   ,SR5   ,SR6   ,SR7   ,SR8   }
    // *0*; [      ,      ,      ,TRIG  ,      ,      ,      ,      ,TRIG  ] // frame 1
    // *0*; [      ,      ,      ,      ,      ,      ,      ,      ,TRIG  ]
    // *0*; [      ,      ,      ,      ,      ,      ,      ,      ,TRIG  ] // frame 2
    // *0*; [      ,      ,      ,      ,      ,      ,      ,RESYNC,TRIG  ]
    // *0*; [      ,      ,      ,      ,      ,      ,      ,      ,TRIG  ] // frame 3
    // *0*; [      ,      ,      ,      ,      ,      ,      ,      ,TRIG  ]
    // *0*; [      ,      ,      ,      ,      ,      ,      ,      ,TRIG  ] // frame 4
    // *0*; [      ,      ,      ,      ,      ,      ,      ,      ,TRIG  ]
    //--------------------------------------------------------------------------
}

// ---------------------------------------------------------------------------
bool PreSetup()
{
    const char *gcov(getenv("DO_GCOV"));
    if(gcov != NULL)
        do_gcov = true;

    bool status = true;

    // [d] directly called
    // [i] indirectly called
    //
    // [i] int  PatternLV::UpdateFlexFileContents()
    // [i] int  PatternLV::ReadLoadVariationFromFile(int domain_index, int instance)
    // [i] int  PatternLV::ParseTriggers (int vector_offset, WSVectorDataStorage* ws_ptr, EVO_SignalHeader* sh, int micro_id, const char* trigger_string)
    // [i] int  SyncRefUsagesData::FlexRead()
    // [i] int  SyncRefUsagesData::FlexWrite()

    status &= CompilePatterns("PatternAPITestSUT.una");
    return (status);
}

// ---------------------------------------------------------------------------
bool PostSetup(void)
{
    return true;
}

// ---------------------------------------------------------------------------

LOAD_OBJECTS_RUN_ALL_WITH_PRE_AND_POST_SETUP("PatternAPITestSUT.una", PreSetup, PostSetup);

// ---------------------------------------------------------------------------






