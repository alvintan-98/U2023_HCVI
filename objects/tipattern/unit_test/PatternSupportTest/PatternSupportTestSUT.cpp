// ****************************** Unison ***************************************
// PatternSupportTestSUT.cpp
// Unit test code for testing Pattern Support classes.
// ****************************** Unison ***************************************

#include <algorithm>
#include <PatternLV.hxx>

#include <unit_test/LtxSutMacros.h>
#include <BaseObjSupport.h>

// ---------------------------------------------------------------------------

static unsigned int sut_debug_code = 0;
// Set the environment variable SUT_DEBUG before executing the test. (e.g., $ setenv SUT_DEBUG 0x1; PatternSupportTestSUT.ut)
// BIT_0  = 0x00000001 - To enable the debug dump of VM_PatDataPerDataRatio
// BIT_1  = 0x00000002 - To enable the debug dump of EVP_PerSliceIdSupport
// BIT_2  = 0x00000004 - To enable the debug dump of IntVector
// BIT_3  = 0x00000008 - Ununsed

// ---------------------------------------------------------------------------

static unsigned int htoi(const char* s)
{
    unsigned int code;
    std::istringstream(s) >> std::hex >> code;
    return (code);
} // htoi ()

// ---------------------------------------------------------------------------

// This should be the 1st TEST to ensure these variables gets set correctly
TEST (SetGlobalDebugEnvironment)
{
    const char *SUT_DEBUG_STRING = getenv("SUT_DEBUG");
    if (SUT_DEBUG_STRING != NULL) {
        sut_debug_code = htoi(SUT_DEBUG_STRING);
        std::cout << "SUT_DEBUG (input string) : " << SUT_DEBUG_STRING << " - sut_debug_code : " << sut_debug_code << " (0x" << std::hex << sut_debug_code << std::dec << ")" << std::endl;
    } // if (SUT_DEBUG_STRING != NULL)
} // TEST (SetGlobalDebugEnvironment)

// ---------------------------------------------------------------------------

static void DumpContainer(const std::string DebugInfo, const VM_PatDataPerDataRatio& Container, const std::string objname)
{
    if (sut_debug_code & 0x1) {
        fprintf(stdout, "-------- DebugInfo: %s --------\n", DebugInfo.c_str());
        Container.DebugDump(stdout, 1, objname.c_str());
    }
}

// ---------------------------------------------------------------------------

static void DumpPerSliceIdSupport(const std::string DebugInfo, const EVP_PerSliceIdSupport& PerSliceIdSupport)
{
    if (sut_debug_code & 0x2) {
        fprintf(stdout, "-------- DebugInfo: %s --------\n", DebugInfo.c_str());
        PerSliceIdSupport.DebugDump(stdout, 1);
    }
}

// ---------------------------------------------------------------------------

static void DumpUIntVector(const std::string DebugInfo, const std::vector<unsigned int>& Vec, bool hex = true)
{
    if (sut_debug_code & 0x4) {
        fprintf(stdout, "-------- DebugInfo: %s --------\n", DebugInfo.c_str());
        fprintf(stdout, "    Vec.size() = %zd, Data: { ",  Vec.size());
        for (std::vector<unsigned int>::const_iterator iter = Vec.begin(); iter != Vec.end(); ++iter) {
            if (hex)
                fprintf(stdout, "0x%08x, ",  (*iter));
            else
                fprintf(stdout, "%d, ",  (*iter));
        }
        fprintf(stdout, " }\n");
    }
}

// ---------------------------------------------------------------------------

static bool CompareContainer(const VM_PatDataPerDataRatio& Container1, const VM_PatDataPerDataRatio& Container2, bool display_fail = true)
{
    int max_data_ratio_c1 = Container1.GetMaxDataRatios();
    int max_data_ratio_c2 = Container2.GetMaxDataRatios();
    if (max_data_ratio_c1 != max_data_ratio_c2) {
        if (display_fail) std::cout << "Container1.GetMaxDataRatios() != Container2.GetMaxDataRatios()" << std::endl;
        return (false);
    }

    // Compare each data ratio records
    for (int data_ratio = 0; data_ratio < max_data_ratio_c1; ++data_ratio) {
        const Vector2dInt& PatDataDataRatio_1 = Container1.GetPatDataRatioVector(data_ratio);
        const Vector2dInt& PatDataDataRatio_2 = Container2.GetPatDataRatioVector(data_ratio);
        if (PatDataDataRatio_1.size() != PatDataDataRatio_2.size()) {
            if (display_fail) std::cout << "For data_ratio: " << data_ratio << ", PatDataDataRatio_1.size() != PatDataDataRatio_2.size()" << std::endl;
            return (false);
        }
        if (PatDataDataRatio_1.size() == 0) continue; // with next data_ratio
        for (int dr_phase = 0; dr_phase < data_ratio; ++dr_phase) {
            const Vector1dInt& PatDataVector_1 = Container1.GetPatDataVector(data_ratio, dr_phase);
            const Vector1dInt& PatDataVector_2 = Container2.GetPatDataVector(data_ratio, dr_phase);
            if (PatDataVector_1.size() != PatDataVector_2.size()) {
                if (display_fail) std::cout << "For data_ratio: " << data_ratio << ", dr_phase: " << dr_phase << ", PatDataVector_1.size() != PatDataVector_2.size()" << std::endl;
                return (false);
            }
            Vector1dIntConstIter iter1, iter2;
            for (iter1 = PatDataVector_1.begin(), iter2 = PatDataVector_2.begin(); iter1 != PatDataVector_1.end(); ++iter1, ++iter2) {
                if (*iter1 != *iter2) {
                    if (display_fail) std::cout << "For data_ratio: " << data_ratio << ", dr_phase: " << dr_phase << ", *iter1 != *iter2" << std::endl;
                    return (false);
                }
            }
            if (iter2 != PatDataVector_2.end()) {
                if (display_fail) std::cout << "For data_ratio: " << data_ratio << ", dr_phase: " << dr_phase << ", iter1 == end, but iter2 != end" << std::endl;
                return (false);
            }
        }
    }

    return (true);
}

// ---------------------------------------------------------------------------

static bool CompareUIntVector(const std::vector<unsigned int>& IVec1, const std::vector<unsigned int>& IVec2, bool display_fail = true)
{
    int ivec1_size = IVec1.size();
    int ivec2_size = IVec2.size();
    if (ivec1_size != ivec2_size) {
        if (display_fail) std::cout << "Container1.GetMaxDataRatios() != Container2.GetMaxDataRatios()" << std::endl;
        return (false);
    }
    for (std::vector<unsigned int>::const_iterator iter1 = IVec1.begin(), iter2 = IVec2.begin(); iter1 != IVec1.end(); ++iter1, ++iter2) {
        if ((*iter1) != (*iter2)) {
            if (display_fail) std::cout << "((*iter1) != (*iter2)), (*iterm1) = " << (*iter1) << ", (*iter2) = " << (*iter2)  << std::endl;
            return (false);
        }
    }
    return (true);
}

// ---------------------------------------------------------------------------

static std::vector<unsigned int> GenDomainPSelIdData(std::vector<unsigned int> data_ratios, 
						     std::vector<unsigned int> domainIds,
						     int num_pins,
                                                     int start_pin_dri0, int stop_pin_dri0, int value_dri0,
                                                     int start_pin_dri1, int stop_pin_dri1, int value_dri1,
                                                     int start_pin_dri2, int stop_pin_dri2, int value_dri2,
                                                     EVP_PerSliceIdSupport& base_id_support)
{
    std::vector<unsigned int> domain_data_vector; // { NumSlices, DigSliceM, DRm_Id1, DRm_Id2, ..., DRm_IdM, DigSliceN, DRn_Id1, DRn_Id2, ..., DRn_IdN, ... }
    VM_PatDataPerDataRatio PatData; // "AutogenPSelIdPatData"
    PatData.PreSize(data_ratios, num_pins);
    domain_data_vector.push_back(data_ratios.size());
    int data_ratio_index = 0;
    for (std::vector<unsigned int>::const_iterator drIter = data_ratios.begin(); drIter != data_ratios.end(); ++drIter, ++data_ratio_index) {
        int data_ratio = *drIter;
	int domainId = domainIds[data_ratio_index];
        domain_data_vector.push_back((int)UTLDigitalSlice(domainId, data_ratio));
        for (int drPhase = 0; drPhase < data_ratio; ++drPhase) {
            if (data_ratio_index == 0) {
                for (int pin = start_pin_dri0; pin < stop_pin_dri0; ++pin) {
                    PatData.SetPatData(data_ratio, drPhase, pin, (data_ratio + value_dri0));
                }
            }
            else if (data_ratio_index == 1) {
                for (int pin = start_pin_dri1; pin < stop_pin_dri1; ++pin) {
                    PatData.SetPatData(data_ratio, drPhase, pin, (data_ratio + value_dri1));
                }
            }
            else if (data_ratio_index == 2) {
                for (int pin = start_pin_dri2; pin < stop_pin_dri2; ++pin) {
                    PatData.SetPatData(data_ratio, drPhase, pin, (data_ratio + value_dri2));
                }
            }
            const Vector1dInt& drPhaseVec1dInt = PatData.GetPatDataVector(data_ratio, drPhase);
            EVP_PSELId Id(drPhaseVec1dInt);
            int global_id = Id.GetID();
            base_id_support.AddDataRatioId(data_ratio, global_id, 1);
            domain_data_vector.push_back(global_id);
        }
    }
    return (domain_data_vector);
}

// ---------------------------------------------------------------------------

static std::vector<unsigned int> GenDomainDirIdData(std::vector<unsigned int> data_ratios, 
						    std::vector<unsigned int> domainIds,
						    int num_pins,
                                                    int start_pin_dri0, int stop_pin_dri0, int value_dri0,
                                                    int start_pin_dri1, int stop_pin_dri1, int value_dri1,
                                                    int start_pin_dri2, int stop_pin_dri2, int value_dri2,
                                                    EVP_PerSliceIdSupport& base_id_support)
{
    std::vector<unsigned int> domain_data_vector; // { NumSlices, DigSliceM, DRm_Id1, DRm_Id2, ..., DRm_IdM, DigSliceN, DRn_Id1, DRn_Id2, ..., DRn_IdN, ... }
    VM_PatDataPerDataRatio PatData; // "AutogenDirIdPatData"
    PatData.PreSize(data_ratios, num_pins+1); // +1 for keep alive flag
    domain_data_vector.push_back(data_ratios.size());
    int data_ratio_index = 0;
    for (std::vector<unsigned int>::const_iterator drIter = data_ratios.begin(); drIter != data_ratios.end(); ++drIter, ++data_ratio_index) {
        int data_ratio = *drIter;
	int domainId = domainIds[data_ratio_index];
        domain_data_vector.push_back((int)UTLDigitalSlice(domainId, data_ratio));
        for (int drPhase = 0; drPhase < data_ratio; ++drPhase) {
            if (data_ratio_index == 0) {
                for (int pin = start_pin_dri0; pin < stop_pin_dri0; ++pin) {
                    PatData.SetPatData(data_ratio, drPhase, pin, (data_ratio + value_dri0));
                }
            }
            else if (data_ratio_index == 1) {
                for (int pin = start_pin_dri1; pin < stop_pin_dri1; ++pin) {
                    PatData.SetPatData(data_ratio, drPhase, pin, (data_ratio + value_dri1));
                }
            }
            else if (data_ratio_index == 2) {
                for (int pin = start_pin_dri2; pin < stop_pin_dri2; ++pin) {
                    PatData.SetPatData(data_ratio, drPhase, pin, (data_ratio + value_dri2));
                }
            }
            const Vector1dInt& drPhaseVec1dInt = PatData.GetPatDataVector(data_ratio, drPhase);
            EVP_IdDir Id(drPhaseVec1dInt);
            int global_id = Id.GetID();
            base_id_support.AddDataRatioId(data_ratio, global_id, 1);
            domain_data_vector.push_back(global_id);
        }
    }
    return (domain_data_vector);
}

// ---------------------------------------------------------------------------

static std::vector<unsigned int> GenDomainGWIDData(std::vector<unsigned int> data_ratios,
						   std::vector<unsigned int> domainIds,
						   int num_pins,
                                                   int start_pin_dri0, int stop_pin_dri0, int value_dri0,
                                                   int start_pin_dri1, int stop_pin_dri1, int value_dri1,
                                                   int start_pin_dri2, int stop_pin_dri2, int value_dri2,
                                                   EVP_PerSliceIdSupport& base_id_support)
{
    std::vector<unsigned int> domain_data_vector; // { NumSlices, DigSliceM, DRm_Id1, DRm_Id2, ..., DRm_IdM, DigSliceN, DRn_Id1, DRn_Id2, ..., DRn_IdN, ... }
    VM_PatDataPerDataRatio PatData; // "AutogenGWIDPatData"
    PatData.PreSize(data_ratios, num_pins+1); // +1 for wftref id
    domain_data_vector.push_back(data_ratios.size());
    int data_ratio_index = 0;
    for (std::vector<unsigned int>::const_iterator drIter = data_ratios.begin(); drIter != data_ratios.end(); ++drIter, ++data_ratio_index) {
        int data_ratio = *drIter;
	int domainId = domainIds[data_ratio_index];
        domain_data_vector.push_back((int)UTLDigitalSlice(domainId, data_ratio));
        for (int drPhase = 0; drPhase < data_ratio; ++drPhase) {
            if (data_ratio_index == 0) {
                for (int pin = start_pin_dri0; pin < stop_pin_dri0; ++pin) {
                    PatData.SetPatData(data_ratio, drPhase, pin, (data_ratio + value_dri0));
                }
            }
            else if (data_ratio_index == 1) {
                for (int pin = start_pin_dri1; pin < stop_pin_dri1; ++pin) {
                    PatData.SetPatData(data_ratio, drPhase, pin, (data_ratio + value_dri1));
                }
            }
            else if (data_ratio_index == 2) {
                for (int pin = start_pin_dri2; pin < stop_pin_dri2; ++pin) {
                    PatData.SetPatData(data_ratio, drPhase, pin, (data_ratio + value_dri2));
                }
            }
            const Vector1dInt& drPhaseVec1dInt = PatData.GetPatDataVector(data_ratio, drPhase);
            EVP_IdGWID Id(drPhaseVec1dInt);
            int global_id = Id.GetID();
            base_id_support.AddDataRatioId(data_ratio, global_id, 1);
            domain_data_vector.push_back(global_id);
        }
    }
    return (domain_data_vector);
}

// ---------------------------------------------------------------------------

//============================================================================
// Test VM_PatDataPerDataRatio class operation
//============================================================================
TEST(PatternLVUtilityTest)
{
    std::cout << std::endl;
    std::cout << "Start of PatternLVUtility Test" << std::endl;
    // Ensure the PatternLV::PatternLVFlags fits within 32-bits
    CHECK_EQUAL(sizeof(unsigned32), sizeof(PatternLV::PatternLVFlags));
    std::cout << "End of PatternLVUtility Test" << std::endl << std::endl;
}

// ---------------------------------------------------------------------------

//============================================================================
// Test VM_PatDataPerDataRatio class operation
//============================================================================
TEST(VM_PatDataPerDataRatioTest)
{
    std::cout << "Start of VM_PatDataPerDataRatio Test" << std::endl;

    // Test the default constructor
    std::cout << "    Default constructor test:" << std::endl;
    VM_PatDataPerDataRatio Container1; // "Data1"
    DumpContainer("Default Constructor of Container1", Container1, "Data1");
    CHECK_EQUAL(0, Container1.GetMaxDataRatios());
    CHECK_EQUAL(0, Container1.GetPatDataRatioVector(0).size());
    // Test the PreSize() API
    std::cout << "    PreSize() API test" << std::endl;
    unsigned int data_ratios1[] = { 1, 4 };
    std::vector<unsigned int> DataRatios14Used(data_ratios1, data_ratios1 + sizeof(data_ratios1) / sizeof(int));
    Container1.PreSize(DataRatios14Used, 32);
    DumpContainer("After PreSize of Container1 (DR14, 32):", Container1, "Data1");
    CHECK_EQUAL(4, Container1.GetMaxDataRatios());
    for (int dr = 0; dr <= Container1.GetMaxDataRatios(); ++dr) {
        bool dr_used = (std::find(DataRatios14Used.begin(), DataRatios14Used.end(), dr) != DataRatios14Used.end()) ? true : false;
        if (dr_used == true) {
            const Vector2dInt& drVec2dInt = Container1.GetPatDataRatioVector(dr);
            CHECK_EQUAL(dr, drVec2dInt.size());
            for (int dr_phase = 0; dr_phase < dr; ++dr_phase) {
                const Vector1dInt& drPhaseVec1dInt = Container1.GetPatDataVector(dr, dr_phase);
                CHECK_EQUAL(32, drPhaseVec1dInt.size());
                for (int pin = 0; pin < drPhaseVec1dInt.size(); ++pin) {
                    CHECK_EQUAL(-1, drPhaseVec1dInt[pin]);
                }
            }
        }
        else {
            CHECK_EQUAL(0, Container1.GetPatDataRatioVector(dr).size());
        }
    }

    // Test the Clear() API
    std::cout << "    Clear() API test" << std::endl;
    Container1.Clear();
    DumpContainer("After Clear of Container1:", Container1, "Data1");
    CHECK_EQUAL(0, Container1.GetMaxDataRatios());
    CHECK_EQUAL(0, Container1.GetPatDataRatioVector(0).size());

    // Test data set/get functionality
    std::cout << "    Set()/Get() data API test" << std::endl;
    Container1.PreSize(DataRatios14Used, 16);
    DumpContainer("After PreSize of Container1 (DR14, 16):", Container1, "Data1");
    std::vector<unsigned int> domain14PSelIdData, domain14DirIdData, domain14GWIDData; // Data: { NumSlices, DigSliceM, DRm_Id1, DRm_Id2, ..., DRm_IdM, DigSliceN, DRn_Id1, DRn_Id2, ..., DRn_IdN, ... }
    domain14PSelIdData.push_back(DataRatios14Used.size());
    domain14DirIdData.push_back(DataRatios14Used.size());
    domain14GWIDData.push_back(DataRatios14Used.size());
    CHECK_EQUAL(4, Container1.GetMaxDataRatios());
    for (std::vector<unsigned int>::const_iterator drIter = DataRatios14Used.begin(); drIter != DataRatios14Used.end(); ++drIter) {
        int data_ratio = *drIter;
        domain14PSelIdData.push_back((int)UTLDigitalSlice(0, data_ratio));
        domain14DirIdData.push_back((int)UTLDigitalSlice(0, data_ratio));
        domain14GWIDData.push_back((int)UTLDigitalSlice(0, data_ratio));
        for (int drPhase = 0; drPhase < data_ratio; ++drPhase) {
            const Vector1dInt& drPhaseVec1dInt = Container1.GetPatDataVector(data_ratio, drPhase);
            CHECK_EQUAL(16, drPhaseVec1dInt.size());
            for (int pin = data_ratio*2; pin < drPhaseVec1dInt.size() - data_ratio; pin++) {
                Container1.SetPatData(data_ratio, drPhase, pin, (data_ratio + pin*2 + drPhase));
            }
            // Verify the index 0 to data_ratio*2 contains default value of -1
            for (int pin = 0; pin < data_ratio*2; ++pin) {
                CHECK_EQUAL(-1, drPhaseVec1dInt[pin]);
            }
            // Verify the index data_ratio*2 to drPhaseVec1dInt.size() - data_ratio contains value = <data_ratio + pin*2 + drPhase>
            for (int pin = data_ratio*2; pin < drPhaseVec1dInt.size() - data_ratio; ++pin) {
                CHECK_EQUAL((data_ratio + pin*2 + drPhase), drPhaseVec1dInt[pin]);
            }
            // Verify the index drPhaseVec1dInt.size() - data_ratio to end contains default value of -1
            for (int pin = drPhaseVec1dInt.size() - data_ratio; pin < drPhaseVec1dInt.size(); ++pin) {
                CHECK_EQUAL(-1, drPhaseVec1dInt[pin]);
            }
            EVP_PSELId pselId(drPhaseVec1dInt);
            domain14PSelIdData.push_back(pselId.GetID());
            EVP_IdDir dirId(drPhaseVec1dInt);
            domain14DirIdData.push_back(dirId.GetID());
            EVP_IdGWID gwId(drPhaseVec1dInt);
            domain14GWIDData.push_back(gwId.GetID());
        }
    }
    DumpContainer("After Set of values in Container1:", Container1, "Data1");
    CHECK_EQUAL(8, domain14PSelIdData.size()); // { 2, [0:1], DR1_Id1, [0:4], DR4_Id1, DR4_Id2, DR4_Id3, DR4_Id4 }
    CHECK_EQUAL(8, domain14DirIdData.size()); // { 2, [0:1], DR1_Id1, [0:4], DR4_Id1, DR4_Id2, DR4_Id3, DR4_Id4 }
    CHECK_EQUAL(8, domain14GWIDData.size()); // { 2, [0:1], DR1_Id1, [0:4], DR4_Id1, DR4_Id2, DR4_Id3, DR4_Id4 }
    EVP_DomainPSelId Domain14PSelId(domain14PSelIdData);
    EVP_DomainDirId Domain14DirId(domain14DirIdData);
    EVP_DomainGWID Domain14GWID(domain14GWIDData);

    VM_PatDataPerDataRatio Container2; // "Data2"
    DumpContainer("Default Constructor of Container2", Container2, "Data2");
    unsigned int data_ratios2[] = { 2, 8 };
    std::vector<unsigned int> DataRatios28Used(data_ratios2, data_ratios2 + sizeof(data_ratios2) / sizeof(int));
    Container2.PreSize(DataRatios28Used, 32);
    DumpContainer("After PreSize of Container2 (DR28, 32):", Container2, "Data2");
    std::vector<unsigned int> domain28PSelIdData, domain28DirIdData, domain28GWIDData; // Data: { NumSlices, DigSliceM, DRm_Id1, DRm_Id2, ..., DRm_IdM, DigSliceN, DRn_Id1, DRn_Id2, ..., DRn_IdN, ... }
    domain28PSelIdData.push_back(DataRatios28Used.size());
    domain28DirIdData.push_back(DataRatios28Used.size());
    domain28GWIDData.push_back(DataRatios28Used.size());
    CHECK_EQUAL(8, Container2.GetMaxDataRatios());
    CHECK_EQUAL(0, Container2.GetPatDataRatioVector(0).size());
    CHECK_EQUAL(2, Container2.GetPatDataRatioVector(2).size());
    CHECK_EQUAL(8, Container2.GetPatDataRatioVector(8).size());
    for (std::vector<unsigned int>::const_iterator drIter = DataRatios28Used.begin(); drIter != DataRatios28Used.end(); ++drIter) {
        int data_ratio = *drIter;
        domain28PSelIdData.push_back((int)UTLDigitalSlice(0, data_ratio));
        domain28DirIdData.push_back((int)UTLDigitalSlice(0, data_ratio));
        domain28GWIDData.push_back((int)UTLDigitalSlice(0, data_ratio));
        for (int drPhase = 0; drPhase < data_ratio; ++drPhase) {
            const Vector1dInt& drPhaseVec1dInt = Container2.GetPatDataVector(data_ratio, drPhase);
            CHECK_EQUAL(32, drPhaseVec1dInt.size());
            for (int pin = data_ratio; pin < drPhaseVec1dInt.size() - data_ratio; pin++) {
                Container2.SetPatData(data_ratio, drPhase, pin, (data_ratio + pin*3 + drPhase));
            }
            // Verify the index 0 to data_ratio contains default value of -1
            for (int pin = 0; pin < data_ratio; ++pin) {
                CHECK_EQUAL(-1, drPhaseVec1dInt[pin]);
            }
            // Verify the index data_ratio to drPhaseVec1dInt.size() - data_ratio contains value = <data_ratio + pin*3 + drPhase>
            for (int pin = data_ratio; pin < drPhaseVec1dInt.size() - data_ratio; ++pin) {
                CHECK_EQUAL((data_ratio + pin*3 + drPhase), drPhaseVec1dInt[pin]);
            }
            // Verify the index drPhaseVec1dInt.size() - data_ratio to end contains default value of -1
            for (int pin = drPhaseVec1dInt.size() - data_ratio; pin < drPhaseVec1dInt.size(); ++pin) {
                CHECK_EQUAL(-1, drPhaseVec1dInt[pin]);
            }
            EVP_PSELId pselId(drPhaseVec1dInt);
            domain28PSelIdData.push_back(pselId.GetID());
            EVP_IdDir dirId(drPhaseVec1dInt);
            domain28DirIdData.push_back(dirId.GetID());
            EVP_IdGWID gwId(drPhaseVec1dInt);
            domain28GWIDData.push_back(gwId.GetID());
        }
    }
    DumpContainer("After Set of values in Container2:", Container2, "Data2");
    CHECK_EQUAL(13, domain28PSelIdData.size()); // { 2, [0:2], DR2_Id1, DR2_Id2, [0:8], DR8_Id1, DR8_Id2, DR8_Id3, DR8_Id4, DR8_Id5, DR8_Id6, DR8_Id7, DR8_Id8 }
    CHECK_EQUAL(13, domain28DirIdData.size()); // { 2, [0:2], DR2_Id1, DR2_Id2, [0:8], DR8_Id1, DR8_Id2, DR8_Id3, DR8_Id4, DR8_Id5, DR8_Id6, DR8_Id7, DR8_Id8 }
    CHECK_EQUAL(13, domain28GWIDData.size()); // { 2, [0:2], DR2_Id1, DR2_Id2, [0:8], DR8_Id1, DR8_Id2, DR8_Id3, DR8_Id4, DR8_Id5, DR8_Id6, DR8_Id7, DR8_Id8 }
    EVP_DomainPSelId Domain28PSelId(domain28PSelIdData);
    EVP_DomainDirId Domain28DirId(domain28DirIdData);
    EVP_DomainGWID Domain28GWID(domain28GWIDData);

    // Test constructor with EVP_BaseID using DomainPSelId
    std::cout << "    Constructor test using DomainPSelId" << std::endl;
    {
        VM_PatDataPerDataRatio Container1ByDomainPSelId(/* "Container1ByDomainPSelId" ,*/ Domain14PSelId.GetID());
        DumpContainer("Constructor with DomainPSelId of Container1:", Container1ByDomainPSelId, "Container1ByDomainPSelId");
        // Check that Container1ByDomainPSelId is same as Container1 (using DomainPSelId)
        CHECK_EQUAL(true, CompareContainer(Container1ByDomainPSelId, Container1));
        VM_PatDataPerDataRatio Container2ByDomainPSelId(/*"Container2ByDomainPSelId", */ Domain28PSelId.GetID());
        DumpContainer("Constructor with DomainPSelId of Container2:", Container2ByDomainPSelId, "Container2ByDomainPSelId");
        // Check that Container2ByDomainPSelId is same as Container2 (using DomainPSelId)
        CHECK_EQUAL(true, CompareContainer(Container2ByDomainPSelId, Container2));
    }

    // Test constructor with EVP_BaseID using DomainDirId
    std::cout << "    Constructor test using DomainDirId" << std::endl;
    {
        VM_PatDataPerDataRatio Container1ByDomainDirId(/*"Container1ByDomainDirId",*/ Domain14DirId.GetID());
        DumpContainer("Constructor with DomainDirId of Container1:", Container1ByDomainDirId, "Container1ByDomainDirId");
        // Check that Container1ByDomainDirId is same as Container1 (using DomainDirId)
        CHECK_EQUAL(true, CompareContainer(Container1ByDomainDirId, Container1));
        VM_PatDataPerDataRatio Container2ByDomainDirId(/*"Container2ByDomainDirId",*/ Domain28DirId.GetID());
        DumpContainer("Constructor with DomainDirId of Container2:", Container2ByDomainDirId, "Container2ByDomainDirId");
        // Check that Container2ByDomainDirId is same as Container2 (using DomainDirId)
        CHECK_EQUAL(true, CompareContainer(Container2ByDomainDirId, Container2));
    }

    // Test copy constructor
    std::cout << "    Copy constructor test" << std::endl;
    {
        VM_PatDataPerDataRatio CopyOfContainer2(Container2);
        CHECK_EQUAL(true, CompareContainer(CopyOfContainer2, Container2));
        CHECK_EQUAL(8, CopyOfContainer2.GetMaxDataRatios());
        CHECK_EQUAL(2, CopyOfContainer2.GetPatDataRatioVector(2).size());
        CHECK_EQUAL(8, CopyOfContainer2.GetPatDataRatioVector(8).size());
        // Invalid data_ratio check to ensure it returns empty vector
        CHECK_EQUAL(0, CopyOfContainer2.GetPatDataRatioVector(0).size());
        for (std::vector<unsigned int>::const_iterator drIter = DataRatios28Used.begin(); drIter != DataRatios28Used.end(); ++drIter) {
            int data_ratio = *drIter;
            for (int drPhase = 0; drPhase < data_ratio; ++drPhase) {
                const Vector1dInt& drPhaseVec1dInt = CopyOfContainer2.GetPatDataVector(data_ratio, drPhase);
                CHECK_EQUAL(32, drPhaseVec1dInt.size());
                // Verify the index 0 to data_ratio contains default value of -1
                for (int pin = 0; pin < data_ratio; ++pin) {
                    CHECK_EQUAL(-1, drPhaseVec1dInt[pin]);
                }
                // Verify the index data_ratio to drPhaseVec1dInt.size() - data_ratio contains value = <data_ratio + pin*3 + drPhase>
                for (int pin = data_ratio; pin < drPhaseVec1dInt.size() - data_ratio; ++pin) {
                    CHECK_EQUAL((data_ratio + pin*3 + drPhase), drPhaseVec1dInt[pin]);
                }
                // Verify the index drPhaseVec1dInt.size() - data_ratio to end contains default value of -1
                for (int pin = drPhaseVec1dInt.size() - data_ratio; pin < drPhaseVec1dInt.size(); ++pin) {
                    CHECK_EQUAL(-1, drPhaseVec1dInt[pin]);
                }
            }
        }
    }

    // Test assignment operator
    std::cout << "    Assignment operator test" << std::endl;
    {
        VM_PatDataPerDataRatio TempContainer; // "AssignmentTestContainer"
        DumpContainer("Empty TempContainer:", TempContainer, "AssignmentTestContainer");
        CHECK_EQUAL(0, TempContainer.GetMaxDataRatios());
        CHECK_EQUAL(0, TempContainer.GetPatDataRatioVector(0).size());
        TempContainer = Container2;
        DumpContainer("After TempContainer = Container2:", TempContainer, "AssignmentTestContainer");
        CHECK_EQUAL(true, CompareContainer(TempContainer, Container2));
        CHECK_EQUAL(8, TempContainer.GetMaxDataRatios());
        CHECK_EQUAL(32, TempContainer.GetPatDataVector(2, 0).size());
        CHECK_EQUAL(32, TempContainer.GetPatDataVector(2, 1).size());
        CHECK_EQUAL(32, TempContainer.GetPatDataVector(8, 0).size());
        CHECK_EQUAL(32, TempContainer.GetPatDataVector(8, 1).size());
        CHECK_EQUAL(32, TempContainer.GetPatDataVector(8, 2).size());
        CHECK_EQUAL(32, TempContainer.GetPatDataVector(8, 3).size());
        CHECK_EQUAL(32, TempContainer.GetPatDataVector(8, 4).size());
        CHECK_EQUAL(32, TempContainer.GetPatDataVector(8, 5).size());
        CHECK_EQUAL(32, TempContainer.GetPatDataVector(8, 6).size());
        CHECK_EQUAL(32, TempContainer.GetPatDataVector(8, 7).size());
        // Invalid index check to ensure it returns empty vector
        CHECK_EQUAL(0,  TempContainer.GetPatDataVector(1, 0).size());
        CHECK_EQUAL(0,  TempContainer.GetPatDataVector(4, 0).size());
        CHECK_EQUAL(0,  TempContainer.GetPatDataVector(8, 8).size());
        TempContainer = Container1;
        DumpContainer("After TempContainer = Container1:", TempContainer, "AssignmentTestContainer");
        CHECK_EQUAL(true, CompareContainer(TempContainer, Container1));
        CHECK_EQUAL(4, TempContainer.GetMaxDataRatios());
        CHECK_EQUAL(16, TempContainer.GetPatDataVector(1, 0).size());
        CHECK_EQUAL(16, TempContainer.GetPatDataVector(4, 0).size());
        CHECK_EQUAL(16, TempContainer.GetPatDataVector(4, 1).size());
        CHECK_EQUAL(16, TempContainer.GetPatDataVector(4, 2).size());
        CHECK_EQUAL(16, TempContainer.GetPatDataVector(4, 3).size());
        CHECK_EQUAL(false, CompareContainer(TempContainer, Container2, false));
    }

    std::cout << "End of VM_PatDataPerDataRatio Test" << std::endl << std::endl;
}

// ---------------------------------------------------------------------------

//============================================================================
// Test EVP_PerSliceIdSupport class operation
//============================================================================
TEST(EVP_PerSliceIdSupport)
{
    std::cout << "Start of EVP_PerSliceIdSupport Test" << std::endl;

    // Test the default constructor
    std::cout << "    Default constructor test:" << std::endl;
    EVP_PerSliceIdSupport PerSliceSupport1;
    DumpPerSliceIdSupport("Default Constructor of PerSliceSupport1", PerSliceSupport1);
    CHECK_EQUAL(0, PerSliceSupport1.GetDataRatiosUsage().size());
    CHECK_EQUAL(0, PerSliceSupport1.GetIdUsageCount().LargestDefined() + 1);
    CHECK_EQUAL(0, PerSliceSupport1.GetLocalToGlobalIdLookup().LargestDefined() + 1);

    std::cout << "    AddDataRatioId()/RemoveDataRatioId() data API test" << std::endl;

    struct DataSetStruct {
        int data_ratio;
        int global_id;
        int local_id;
        int usage;
    };

    struct DataSetStruct TestDataSet1[] = {
        { 1, 0x1000, 0, 1 },
        { 1, 0x1001, 1, 1 },
        { 1, 0x1000, 0, 2 },
        { 1, 0x1002, 2, 1 },
        { 1, 0x1003, 3, 1 },
        { 1, 0x1001, 1, 2 },  // This element is used to check increase/decrease in usage
        { 1, 0x1004, 4, 1 },
        { 4, 0x4008, 5, 1 },
        { 4, 0x4007, 6, 1 },
        { 4, 0x4006, 7, 1 },
        { 4, 0x4005, 8, 1 },  // This element is used to check decrease in usage
        { 4, 0x4000, 9, 1 },
        { 4, 0x4000, 9, 2 },
        { 4, 0x4000, 9, 3 },
    };
    int NumTestDataSet1 = sizeof(TestDataSet1) / sizeof(TestDataSet1[0]);
    for (int ii = 0; ii < NumTestDataSet1; ++ii) {
        PerSliceSupport1.AddDataRatioId(TestDataSet1[ii].data_ratio, TestDataSet1[ii].global_id, 1);
        CHECK_EQUAL(TestDataSet1[ii].local_id, PerSliceSupport1.GetLocalId(TestDataSet1[ii].global_id));
        CHECK_EQUAL(TestDataSet1[ii].global_id, PerSliceSupport1.GetGlobalId(TestDataSet1[ii].local_id));
        CHECK_EQUAL(TestDataSet1[ii].usage, PerSliceSupport1.GetGlobalIdUsage(TestDataSet1[ii].global_id));
    }
    CHECK_EQUAL(-1, PerSliceSupport1.GetLocalId(0xDEAD));
    CHECK_EQUAL(-1, PerSliceSupport1.GetGlobalId(0xBAD));
    DumpPerSliceIdSupport("After Set of values in PerSliceSupport1", PerSliceSupport1);
    CHECK_EQUAL(2, PerSliceSupport1.GetDataRatiosUsage().size());
    CHECK_EQUAL(false, PerSliceSupport1.HasDataRatioUsage(0));
    CHECK_EQUAL( true, PerSliceSupport1.HasDataRatioUsage(1));
    CHECK_EQUAL(false, PerSliceSupport1.HasDataRatioUsage(2));
    CHECK_EQUAL(false, PerSliceSupport1.HasDataRatioUsage(3));
    CHECK_EQUAL( true, PerSliceSupport1.HasDataRatioUsage(4));
    CHECK_EQUAL(false, PerSliceSupport1.HasDataRatioUsage(8));

    CHECK_EQUAL(2, PerSliceSupport1.GetGlobalIdUsage(TestDataSet1[5].global_id));
    PerSliceSupport1.AddDataRatioId(TestDataSet1[5].data_ratio, TestDataSet1[5].global_id, 1);
    CHECK_EQUAL(3, PerSliceSupport1.GetGlobalIdUsage(TestDataSet1[5].global_id));
    PerSliceSupport1.RemoveDataRatioId(TestDataSet1[5].data_ratio, TestDataSet1[5].global_id, 1);
    CHECK_EQUAL(2, PerSliceSupport1.GetGlobalIdUsage(TestDataSet1[5].global_id));

    CHECK_EQUAL(5, PerSliceSupport1.GetDataSliceIdSet(TestDataSet1[10].data_ratio).LargestDefined() + 1);
    CHECK_EQUAL(1, PerSliceSupport1.GetGlobalIdUsage(TestDataSet1[10].global_id));
    PerSliceSupport1.RemoveDataRatioId(TestDataSet1[10].data_ratio, TestDataSet1[10].global_id, 1);
    DumpPerSliceIdSupport("After RemoveDataRatioId in PerSliceSupport1, reduce UsageCount to 0", PerSliceSupport1);
    CHECK_EQUAL(0, PerSliceSupport1.GetGlobalIdUsage(TestDataSet1[10].global_id));
    PerSliceSupport1.AddDataRatioId(TestDataSet1[10].data_ratio, TestDataSet1[10].global_id, 1);
    DumpPerSliceIdSupport("After AddDataRatioId in PerSliceSupport1, increase UsageCount to 1", PerSliceSupport1);
    CHECK_EQUAL(1, PerSliceSupport1.GetGlobalIdUsage(TestDataSet1[10].global_id));

    std::cout << "    ChangeDataRatioId() data API test" << std::endl;
    int old_local_id = PerSliceSupport1.GetLocalId(TestDataSet1[3].global_id);
    CHECK_EQUAL(1, PerSliceSupport1.GetGlobalIdUsage(TestDataSet1[3].global_id));
    CHECK_EQUAL(1, PerSliceSupport1.GetGlobalIdUsage(TestDataSet1[4].global_id));
    CHECK_EQUAL(true, (PerSliceSupport1.ChangeDataRatioId(TestDataSet1[3].data_ratio, old_local_id, TestDataSet1[4].global_id) != -1));
    DumpPerSliceIdSupport("After ChangeDataRatioId", PerSliceSupport1);
    CHECK_EQUAL(0, PerSliceSupport1.GetGlobalIdUsage(TestDataSet1[3].global_id));
    CHECK_EQUAL(2, PerSliceSupport1.GetGlobalIdUsage(TestDataSet1[4].global_id));

    std::cout << "End of EVP_PerSliceIdSupport Test" << std::endl << std::endl;
}

// ---------------------------------------------------------------------------

//============================================================================
// Test EVP_DomainPSelId class operation
//============================================================================
TEST(EVP_DomainPSelIdTest)
{
    std::cout << "Start of EVP_DomainPSelId Test" << std::endl;

#define EVP_ID_DOMAIN_ID_TYPE EVP_ID_DOMAIN_PSELID
#define DOMAIN_ID_CLASS_NAME  EVP_DomainPSelId
#define GEN_DOMAIN_FUNC_NAME  GenDomainPSelIdData

    // Test the default constructor
    std::cout << "    Testing Default constructor:" << std::endl;
    {
        DOMAIN_ID_CLASS_NAME id_invalid;
        CHECK_EQUAL(false, id_invalid.Valid());
        CHECK_EQUAL(0, id_invalid.GetData().size());
    }

    std::cout << "    Testing Constructor with content and other APIs:" << std::endl;
    {
        int data_set1_array[] = { 2, 0x10000, 100, 0x20000, 45, 9 };
        int data_set1_size = sizeof(data_set1_array)/sizeof(int);
        CHECK_EQUAL(6, data_set1_size);
        DOMAIN_ID_CLASS_NAME id1(data_set1_array, data_set1_size);
        CHECK_EQUAL(true, id1.Valid());
        CHECK_EQUAL(EVP_ID_DOMAIN_ID_TYPE, id1.GetType());
        std::vector<unsigned int> id1_data = id1.GetData();
        CHECK_EQUAL(data_set1_size, id1_data.size());
        for (int ii = 0; ii < data_set1_size; ++ii) {
            CHECK_EQUAL(data_set1_array[ii], id1_data[ii]);
        }
        int data_set2_array[] = { 2, 0x20000, 20, 21, 0x40000, 41, 42, 43, 44 };
        int data_set2_size = sizeof(data_set2_array)/sizeof(int);
        CHECK_EQUAL(9, data_set2_size);
        std::vector<unsigned int> data_set2_vector(data_set2_array, data_set2_array + data_set2_size);
        DOMAIN_ID_CLASS_NAME id2(data_set2_vector);
        CHECK_EQUAL(true, id2.Valid());
        CHECK_EQUAL(EVP_ID_DOMAIN_ID_TYPE, id2.GetType());
        CHECK_EQUAL(false, (id2.GetID() == id1.GetID()));

        UTLDigitalSlice slice1(0x20000), slice2(0x40000), invalid_slice(0x80000);
        std::vector<unsigned int> id2_slice1_ids = id2.GetPSelIds(slice1);
        DumpUIntVector("id2_slice1_ids", id2_slice1_ids);
        CHECK_EQUAL(2, id2_slice1_ids.size());
        CHECK_EQUAL(data_set2_array[2], id2_slice1_ids[0]);
        CHECK_EQUAL(data_set2_array[3], id2_slice1_ids[1]);
        std::vector<unsigned int> id2_slice2_ids = id2.GetPSelIds(slice2);
        DumpUIntVector("id2_slice2_ids", id2_slice2_ids);
        CHECK_EQUAL(4, id2_slice2_ids.size());
        CHECK_EQUAL(data_set2_array[5], id2_slice2_ids[0]);
        CHECK_EQUAL(data_set2_array[6], id2_slice2_ids[1]);
        CHECK_EQUAL(data_set2_array[7], id2_slice2_ids[2]);
        CHECK_EQUAL(data_set2_array[8], id2_slice2_ids[3]);
        std::vector<unsigned int> id2_slice_invalid_ids = id2.GetPSelIds(invalid_slice);
        DumpUIntVector("id2_slice_invalid_ids", id2_slice_invalid_ids);
        CHECK_EQUAL(0, id2_slice_invalid_ids.size());

        int id1_index = id1.GetIdIndex();
        DOMAIN_ID_CLASS_NAME id1_alt(id1_index, EVP_ID_DOMAIN_ID_TYPE);;
        CHECK_EQUAL(true, id1_alt.Valid());
        CHECK_EQUAL(true, (id1.GetID() == id1_alt.GetID()));
        int id2_index = id2.GetIdIndex();
        CHECK_EQUAL(true, (id1_index != id2_index));
        DOMAIN_ID_CLASS_NAME id2_alt(id2_index, EVP_ID_DOMAIN_ID_TYPE);;
        CHECK_EQUAL(true, id2_alt.Valid());
        std::vector<unsigned int> id2_alt_data = id2_alt.GetData();
        CHECK_EQUAL(data_set2_size, id2_alt_data.size());
    }

    std::cout << "    Testing ConvertGlobalIdToLocalId()/ConvertLocalIdToGlobalId(): DataRatio: { 2, 4 }" << std::endl;
    {
        std::vector<unsigned int> data_ratio_24;
        data_ratio_24.push_back(2);
        data_ratio_24.push_back(4);
        std::vector<unsigned int> domainIds_24;
	domainIds_24.push_back(0);
	domainIds_24.push_back(0);


        EVP_PerSliceIdSupport IdSupport_24;
        // Data: { NumSlices, DigSliceM, DRm_Id1, DRm_Id2, ..., DRm_IdM, DigSliceN, DRn_Id1, DRn_Id2, ..., DRn_IdN, ... }
        std::vector<unsigned int> id_24_1_data  = GEN_DOMAIN_FUNC_NAME(data_ratio_24,  domainIds_24, 32,  0, 16,  1, 16, 32,  1, -1, -1, -1, IdSupport_24);
        CHECK_EQUAL(9, id_24_1_data.size());
        CHECK_EQUAL(1, IdSupport_24.GetDataSliceIdSet(2).LargestDefined() + 1);
        CHECK_EQUAL(1, IdSupport_24.GetDataSliceIdSet(4).LargestDefined() + 1);
        std::vector<unsigned int> id_24_2_data  = GEN_DOMAIN_FUNC_NAME(data_ratio_24,  domainIds_24, 32,  0, 16,  1, 16, 32,  2, -1, -1, -1, IdSupport_24);
        CHECK_EQUAL(1, IdSupport_24.GetDataSliceIdSet(2).LargestDefined() + 1);
        CHECK_EQUAL(2, IdSupport_24.GetDataSliceIdSet(4).LargestDefined() + 1);
        std::vector<unsigned int> id_24_3_data  = GEN_DOMAIN_FUNC_NAME(data_ratio_24,  domainIds_24, 32,  0, 16,  1, 16, 32,  3, -1, -1, -1, IdSupport_24);
        CHECK_EQUAL(1, IdSupport_24.GetDataSliceIdSet(2).LargestDefined() + 1);
        CHECK_EQUAL(3, IdSupport_24.GetDataSliceIdSet(4).LargestDefined() + 1);
        std::vector<unsigned int> id_24_4_data  = GEN_DOMAIN_FUNC_NAME(data_ratio_24,  domainIds_24, 32,  0, 16,  1, 16, 32,  4, -1, -1, -1, IdSupport_24);
        CHECK_EQUAL(1, IdSupport_24.GetDataSliceIdSet(2).LargestDefined() + 1);
        CHECK_EQUAL(4, IdSupport_24.GetDataSliceIdSet(4).LargestDefined() + 1);
        std::vector<unsigned int> id_24_5_data  = GEN_DOMAIN_FUNC_NAME(data_ratio_24,  domainIds_24, 32,  0, 16,  1, 16, 32,  3, -1, -1, -1, IdSupport_24);
        CHECK_EQUAL(1, IdSupport_24.GetDataSliceIdSet(2).LargestDefined() + 1);
        CHECK_EQUAL(4, IdSupport_24.GetDataSliceIdSet(4).LargestDefined() + 1);
        DumpPerSliceIdSupport("IdSupport_24 after filling", IdSupport_24);

        DOMAIN_ID_CLASS_NAME id_24_1(id_24_1_data);
        DOMAIN_ID_CLASS_NAME id_24_2(id_24_2_data);
        DOMAIN_ID_CLASS_NAME id_24_3(id_24_3_data);
        DOMAIN_ID_CLASS_NAME id_24_3_again(id_24_3_data);
        DOMAIN_ID_CLASS_NAME id_24_4(id_24_4_data);
        DOMAIN_ID_CLASS_NAME id_24_5(id_24_5_data);
        DOMAIN_ID_CLASS_NAME id_24_5_again(id_24_5_data);
        CHECK_EQUAL(false, (id_24_1.GetID() == id_24_2.GetID()));
        CHECK_EQUAL( true, (id_24_3.GetID() == id_24_3_again.GetID()));
        CHECK_EQUAL( true, (id_24_5.GetID() == id_24_5_again.GetID()));

	std::vector<int> domainLookup;
	domainLookup.push_back(0);

        std::vector<unsigned int> id_24_2_data_ret = id_24_2.GetData();
        DumpUIntVector("id_24_2_data_ret", id_24_2_data_ret);
        CHECK_EQUAL(true, CompareUIntVector(id_24_2_data_ret, id_24_2_data));
        DOMAIN_ID_CLASS_NAME::ConvertGlobalIdToLocalId(id_24_2_data_ret, &IdSupport_24, domainLookup);
        DumpUIntVector("id_24_2_data_ret after ConvertGlobalIdToLocalId()", id_24_2_data_ret);
        CHECK_EQUAL(false, CompareUIntVector(id_24_2_data_ret, id_24_2_data, false));
        DOMAIN_ID_CLASS_NAME::ConvertLocalIdToGlobalId(id_24_2_data_ret, &IdSupport_24, domainLookup);
        DumpUIntVector("id_24_2_data_ret after ConvertLocalIdToGlobalId()", id_24_2_data_ret);
        CHECK_EQUAL(true, CompareUIntVector(id_24_2_data_ret, id_24_2_data));
    }

    std::cout << "    Testing ConvertGlobalIdToLocalId()/ConvertLocalIdToGlobalId(): DataRatio: { 1, 2, 8 }" << std::endl;
    {
        std::vector<unsigned int> data_ratio_128;
        data_ratio_128.push_back(1);
        data_ratio_128.push_back(2);
        data_ratio_128.push_back(8);
	std::vector<unsigned int> domainIds_128;
	domainIds_128.push_back(6);
	domainIds_128.push_back(10);
	domainIds_128.push_back(12);

        EVP_PerSliceIdSupport IdSupport_128;
        // Data: { NumSlices, DigSliceM, DRm_Id1, DRm_Id2, ..., DRm_IdM, DigSliceN, DRn_Id1, DRn_Id2, ..., DRn_IdN, ... }
        std::vector<unsigned int> id_128_1_data = GEN_DOMAIN_FUNC_NAME(data_ratio_128, domainIds_128, 32,  0, 16,  1, 16, 24,  1, 24, 32,  1, IdSupport_128);
        CHECK_EQUAL(15, id_128_1_data.size());
        CHECK_EQUAL(1, IdSupport_128.GetDataSliceIdSet(1).LargestDefined() + 1);
        CHECK_EQUAL(1, IdSupport_128.GetDataSliceIdSet(2).LargestDefined() + 1);
        CHECK_EQUAL(1, IdSupport_128.GetDataSliceIdSet(8).LargestDefined() + 1);
        std::vector<unsigned int> id_128_2_data = GEN_DOMAIN_FUNC_NAME(data_ratio_128, domainIds_128, 32,  0, 16,  1, 16, 24,  1, 24, 32,  2, IdSupport_128);
        CHECK_EQUAL(1, IdSupport_128.GetDataSliceIdSet(1).LargestDefined() + 1);
        CHECK_EQUAL(1, IdSupport_128.GetDataSliceIdSet(2).LargestDefined() + 1);
        CHECK_EQUAL(2, IdSupport_128.GetDataSliceIdSet(8).LargestDefined() + 1);
        std::vector<unsigned int> id_128_3_data = GEN_DOMAIN_FUNC_NAME(data_ratio_128, domainIds_128, 32,  0, 16,  1, 16, 24,  2, 24, 32,  1, IdSupport_128);
        CHECK_EQUAL(1, IdSupport_128.GetDataSliceIdSet(1).LargestDefined() + 1);
        CHECK_EQUAL(2, IdSupport_128.GetDataSliceIdSet(2).LargestDefined() + 1);
        CHECK_EQUAL(2, IdSupport_128.GetDataSliceIdSet(8).LargestDefined() + 1);
        std::vector<unsigned int> id_128_4_data = GEN_DOMAIN_FUNC_NAME(data_ratio_128, domainIds_128, 32,  0, 16,  1, 16, 24,  2, 24, 32,  2, IdSupport_128);
        CHECK_EQUAL(1, IdSupport_128.GetDataSliceIdSet(1).LargestDefined() + 1);
        CHECK_EQUAL(2, IdSupport_128.GetDataSliceIdSet(2).LargestDefined() + 1);
        CHECK_EQUAL(2, IdSupport_128.GetDataSliceIdSet(8).LargestDefined() + 1);
        std::vector<unsigned int> id_128_5_data = GEN_DOMAIN_FUNC_NAME(data_ratio_128, domainIds_128, 32,  0, 16,  2, 16, 24,  1, 24, 32,  1, IdSupport_128);
        CHECK_EQUAL(2, IdSupport_128.GetDataSliceIdSet(1).LargestDefined() + 1);
        CHECK_EQUAL(2, IdSupport_128.GetDataSliceIdSet(2).LargestDefined() + 1);
        CHECK_EQUAL(2, IdSupport_128.GetDataSliceIdSet(8).LargestDefined() + 1);
        std::vector<unsigned int> id_128_6_data = GEN_DOMAIN_FUNC_NAME(data_ratio_128, domainIds_128, 32,  0, 16,  1, 16, 24,  1, 24, 32,  3, IdSupport_128);
        CHECK_EQUAL(2, IdSupport_128.GetDataSliceIdSet(1).LargestDefined() + 1);
        CHECK_EQUAL(2, IdSupport_128.GetDataSliceIdSet(2).LargestDefined() + 1);
        CHECK_EQUAL(3, IdSupport_128.GetDataSliceIdSet(8).LargestDefined() + 1);
        std::vector<unsigned int> id_128_7_data = GEN_DOMAIN_FUNC_NAME(data_ratio_128, domainIds_128, 32,  0, 16,  1, 16, 24,  1, 24, 32,  4, IdSupport_128);
        CHECK_EQUAL(2, IdSupport_128.GetDataSliceIdSet(1).LargestDefined() + 1);
        CHECK_EQUAL(2, IdSupport_128.GetDataSliceIdSet(2).LargestDefined() + 1);
        CHECK_EQUAL(4, IdSupport_128.GetDataSliceIdSet(8).LargestDefined() + 1);
        std::vector<unsigned int> id_128_8_data = GEN_DOMAIN_FUNC_NAME(data_ratio_128, domainIds_128, 32,  0, 16,  1, 16, 24,  1, 24, 32,  5, IdSupport_128);
        CHECK_EQUAL(2, IdSupport_128.GetDataSliceIdSet(1).LargestDefined() + 1);
        CHECK_EQUAL(2, IdSupport_128.GetDataSliceIdSet(2).LargestDefined() + 1);
        CHECK_EQUAL(5, IdSupport_128.GetDataSliceIdSet(8).LargestDefined() + 1);
        std::vector<unsigned int> id_128_9_data = GEN_DOMAIN_FUNC_NAME(data_ratio_128, domainIds_128, 32,  0, 16,  1, 16, 24,  1, 24, 32,  6, IdSupport_128);
        CHECK_EQUAL(2, IdSupport_128.GetDataSliceIdSet(1).LargestDefined() + 1);
        CHECK_EQUAL(2, IdSupport_128.GetDataSliceIdSet(2).LargestDefined() + 1);
        CHECK_EQUAL(6, IdSupport_128.GetDataSliceIdSet(8).LargestDefined() + 1);
        DumpPerSliceIdSupport("IdSupport_128 after filling in", IdSupport_128);

        DOMAIN_ID_CLASS_NAME id_128_1(id_128_1_data);
        DOMAIN_ID_CLASS_NAME id_128_2(id_128_2_data);
        DOMAIN_ID_CLASS_NAME id_128_3(id_128_3_data);
        DOMAIN_ID_CLASS_NAME id_128_4(id_128_4_data);
        DOMAIN_ID_CLASS_NAME id_128_5(id_128_5_data);
        DOMAIN_ID_CLASS_NAME id_128_6(id_128_6_data);
        DOMAIN_ID_CLASS_NAME id_128_7(id_128_7_data);
        DOMAIN_ID_CLASS_NAME id_128_8(id_128_8_data);
        DOMAIN_ID_CLASS_NAME id_128_9(id_128_9_data);
        DOMAIN_ID_CLASS_NAME id_128_7_again(id_128_7_data);
        CHECK_EQUAL(false, (id_128_3.GetID() == id_128_7.GetID()));
        CHECK_EQUAL( true, (id_128_7.GetID() == id_128_7_again.GetID()));

	std::vector<int> domainGtoL;
	domainGtoL.resize(13);
	domainGtoL[6] = 0;
	domainGtoL[10] = 1;
	domainGtoL[12] = 2;

        std::vector<unsigned int> id_128_3_data_ret = id_128_3.GetData();
        DumpUIntVector("id_128_3_data_ret", id_128_3_data_ret);
        CHECK_EQUAL(true, CompareUIntVector(id_128_3_data_ret, id_128_3_data));
        DOMAIN_ID_CLASS_NAME::ConvertGlobalIdToLocalId(id_128_3_data_ret, &IdSupport_128, domainGtoL);
        DumpUIntVector("id_128_3_data_ret after ConvertGlobalIdToLocalId()", id_128_3_data_ret);
        CHECK_EQUAL(false, CompareUIntVector(id_128_3_data_ret, id_128_3_data, false));

	std::vector<int> domainLtoG;
	domainLtoG.push_back(6);
	domainLtoG.push_back(10);
	domainLtoG.push_back(12);

        DOMAIN_ID_CLASS_NAME::ConvertLocalIdToGlobalId(id_128_3_data_ret, &IdSupport_128, domainLtoG);
        DumpUIntVector("id_128_3_data_ret after ConvertLocalIdToGlobalId()", id_128_3_data_ret);
        CHECK_EQUAL(true, CompareUIntVector(id_128_3_data_ret, id_128_3_data));
    }

#undef EVP_ID_DOMAIN_ID_TYPE
#undef DOMAIN_ID_CLASS_NAME
#undef GEN_DOMAIN_FUNC_NAME

    std::cout << "End of EVP_DomainPSelId Test" << std::endl << std::endl;
}

// ---------------------------------------------------------------------------

//============================================================================
// Test EVP_DomainDirId class operation
//============================================================================
TEST(EVP_DomainDirIdTest)
{
    std::cout << "Start of EVP_DomainDirId Test" << std::endl;

#define EVP_ID_DOMAIN_ID_TYPE EVP_ID_DOMAIN_DIRID
#define DOMAIN_ID_CLASS_NAME  EVP_DomainDirId
#define GEN_DOMAIN_FUNC_NAME  GenDomainDirIdData

    // Test the default constructor
    std::cout << "    Testing Default constructor:" << std::endl;
    {
        DOMAIN_ID_CLASS_NAME id_invalid;
        CHECK_EQUAL(false, id_invalid.Valid());
        CHECK_EQUAL(0, id_invalid.GetData().size());
    }

    std::cout << "    Testing Constructor with content and other APIs:" << std::endl;
    {
        int data_set1_array[] = { 2, 0x10000, 100, 0x20000, 45, 9 };
        int data_set1_size = sizeof(data_set1_array)/sizeof(int);
        CHECK_EQUAL(6, data_set1_size);
        DOMAIN_ID_CLASS_NAME id1(data_set1_array, data_set1_size);
        CHECK_EQUAL(true, id1.Valid());
        CHECK_EQUAL(EVP_ID_DOMAIN_ID_TYPE, id1.GetType());
        std::vector<unsigned int> id1_data = id1.GetData();
        CHECK_EQUAL(data_set1_size, id1_data.size());
        for (int ii = 0; ii < data_set1_size; ++ii) {
            CHECK_EQUAL(data_set1_array[ii], id1_data[ii]);
        }
        int data_set2_array[] = { 2, 0x20000, 20, 21, 0x40000, 41, 42, 43, 44 };
        int data_set2_size = sizeof(data_set2_array)/sizeof(int);
        CHECK_EQUAL(9, data_set2_size);
        std::vector<unsigned int> data_set2_vector(data_set2_array, data_set2_array + data_set2_size);
        DOMAIN_ID_CLASS_NAME id2(data_set2_vector);
        CHECK_EQUAL(true, id2.Valid());
        CHECK_EQUAL(EVP_ID_DOMAIN_ID_TYPE, id2.GetType());
        CHECK_EQUAL(false, (id2.GetID() == id1.GetID()));

        UTLDigitalSlice slice1(0x20000), slice2(0x40000), invalid_slice(0x80000);
        std::vector<unsigned int> id2_slice1_ids = id2.GetDirIds(slice1);
        DumpUIntVector("id2_slice1_ids", id2_slice1_ids);
        CHECK_EQUAL(2, id2_slice1_ids.size());
        CHECK_EQUAL(data_set2_array[2], id2_slice1_ids[0]);
        CHECK_EQUAL(data_set2_array[3], id2_slice1_ids[1]);
        std::vector<unsigned int> id2_slice2_ids = id2.GetDirIds(slice2);
        DumpUIntVector("id2_slice2_ids", id2_slice2_ids);
        CHECK_EQUAL(4, id2_slice2_ids.size());
        CHECK_EQUAL(data_set2_array[5], id2_slice2_ids[0]);
        CHECK_EQUAL(data_set2_array[6], id2_slice2_ids[1]);
        CHECK_EQUAL(data_set2_array[7], id2_slice2_ids[2]);
        CHECK_EQUAL(data_set2_array[8], id2_slice2_ids[3]);
        std::vector<unsigned int> id2_slice_invalid_ids = id2.GetDirIds(invalid_slice);
        DumpUIntVector("id2_slice_invalid_ids", id2_slice_invalid_ids);
        CHECK_EQUAL(0, id2_slice_invalid_ids.size());

        int id1_index = id1.GetIdIndex();
        DOMAIN_ID_CLASS_NAME id1_alt(id1_index, EVP_ID_DOMAIN_ID_TYPE);;
        CHECK_EQUAL(true, id1_alt.Valid());
        CHECK_EQUAL(true, (id1.GetID() == id1_alt.GetID()));
        int id2_index = id2.GetIdIndex();
        CHECK_EQUAL(true, (id1_index != id2_index));
        DOMAIN_ID_CLASS_NAME id2_alt(id2_index, EVP_ID_DOMAIN_ID_TYPE);;
        CHECK_EQUAL(true, id2_alt.Valid());
        std::vector<unsigned int> id2_alt_data = id2_alt.GetData();
        CHECK_EQUAL(data_set2_size, id2_alt_data.size());
    }

    std::cout << "    Testing ConvertGlobalIdToLocalId()/ConvertLocalIdToGlobalId(): DataRatio: { 2, 4 }" << std::endl;
    {
        std::vector<unsigned int> data_ratio_24;
        data_ratio_24.push_back(2);
        data_ratio_24.push_back(4);
        std::vector<unsigned int> domainIds_24;
	domainIds_24.push_back(2);
	domainIds_24.push_back(3);

        EVP_PerSliceIdSupport IdSupport_24;
        // Data: { NumSlices, DigSliceM, DRm_Id1, DRm_Id2, ..., DRm_IdM, DigSliceN, DRn_Id1, DRn_Id2, ..., DRn_IdN, ... }
        std::vector<unsigned int> id_24_1_data  = GEN_DOMAIN_FUNC_NAME(data_ratio_24,  domainIds_24, 32,  0, 16,  1, 16, 32,  1, -1, -1, -1, IdSupport_24);
        CHECK_EQUAL(9, id_24_1_data.size());
        CHECK_EQUAL(1, IdSupport_24.GetDataSliceIdSet(2).LargestDefined() + 1);
        CHECK_EQUAL(1, IdSupport_24.GetDataSliceIdSet(4).LargestDefined() + 1);
        std::vector<unsigned int> id_24_2_data  = GEN_DOMAIN_FUNC_NAME(data_ratio_24,  domainIds_24, 32,  0, 16,  1, 16, 32,  2, -1, -1, -1, IdSupport_24);
        CHECK_EQUAL(1, IdSupport_24.GetDataSliceIdSet(2).LargestDefined() + 1);
        CHECK_EQUAL(2, IdSupport_24.GetDataSliceIdSet(4).LargestDefined() + 1);
        std::vector<unsigned int> id_24_3_data  = GEN_DOMAIN_FUNC_NAME(data_ratio_24,  domainIds_24, 32,  0, 16,  1, 16, 32,  3, -1, -1, -1, IdSupport_24);
        CHECK_EQUAL(1, IdSupport_24.GetDataSliceIdSet(2).LargestDefined() + 1);
        CHECK_EQUAL(3, IdSupport_24.GetDataSliceIdSet(4).LargestDefined() + 1);
        std::vector<unsigned int> id_24_4_data  = GEN_DOMAIN_FUNC_NAME(data_ratio_24,  domainIds_24, 32,  0, 16,  1, 16, 32,  4, -1, -1, -1, IdSupport_24);
        CHECK_EQUAL(1, IdSupport_24.GetDataSliceIdSet(2).LargestDefined() + 1);
        CHECK_EQUAL(4, IdSupport_24.GetDataSliceIdSet(4).LargestDefined() + 1);
        std::vector<unsigned int> id_24_5_data  = GEN_DOMAIN_FUNC_NAME(data_ratio_24,  domainIds_24, 32,  0, 16,  1, 16, 32,  3, -1, -1, -1, IdSupport_24);
        CHECK_EQUAL(1, IdSupport_24.GetDataSliceIdSet(2).LargestDefined() + 1);
        CHECK_EQUAL(4, IdSupport_24.GetDataSliceIdSet(4).LargestDefined() + 1);
        DumpPerSliceIdSupport("IdSupport_24 after filling", IdSupport_24);

        DOMAIN_ID_CLASS_NAME id_24_1(id_24_1_data);
        DOMAIN_ID_CLASS_NAME id_24_2(id_24_2_data);
        DOMAIN_ID_CLASS_NAME id_24_3(id_24_3_data);
        DOMAIN_ID_CLASS_NAME id_24_3_again(id_24_3_data);
        DOMAIN_ID_CLASS_NAME id_24_4(id_24_4_data);
        DOMAIN_ID_CLASS_NAME id_24_5(id_24_5_data);
        DOMAIN_ID_CLASS_NAME id_24_5_again(id_24_5_data);
        CHECK_EQUAL(false, (id_24_1.GetID() == id_24_2.GetID()));
        CHECK_EQUAL( true, (id_24_3.GetID() == id_24_3_again.GetID()));
        CHECK_EQUAL( true, (id_24_5.GetID() == id_24_5_again.GetID()));

	std::vector<int> domainGtoL;
	domainGtoL.push_back(-1);
	domainGtoL.push_back(-1);
	domainGtoL.push_back(0);
	domainGtoL.push_back(1);

        std::vector<unsigned int> id_24_2_data_ret = id_24_2.GetData();
        DumpUIntVector("id_24_2_data_ret", id_24_2_data_ret);
        CHECK_EQUAL(true, CompareUIntVector(id_24_2_data_ret, id_24_2_data));
        DOMAIN_ID_CLASS_NAME::ConvertGlobalIdToLocalId(id_24_2_data_ret, &IdSupport_24, domainGtoL);
        DumpUIntVector("id_24_2_data_ret after ConvertGlobalIdToLocalId()", id_24_2_data_ret);
        CHECK_EQUAL(false, CompareUIntVector(id_24_2_data_ret, id_24_2_data, false));

	std::vector<int> domainLtoG;
	domainLtoG.push_back(2);
	domainLtoG.push_back(3);

        DOMAIN_ID_CLASS_NAME::ConvertLocalIdToGlobalId(id_24_2_data_ret, &IdSupport_24, domainLtoG);
        DumpUIntVector("id_24_2_data_ret after ConvertLocalIdToGlobalId()", id_24_2_data_ret);
        CHECK_EQUAL(true, CompareUIntVector(id_24_2_data_ret, id_24_2_data));
    }

    std::cout << "    Testing ConvertGlobalIdToLocalId()/ConvertLocalIdToGlobalId(): DataRatio: { 1, 2, 8 }" << std::endl;
    {
        std::vector<unsigned int> data_ratio_128;
        data_ratio_128.push_back(1);
        data_ratio_128.push_back(2);
        data_ratio_128.push_back(8);

	std::vector<unsigned int> domainIds_128;
	domainIds_128.push_back(6);
	domainIds_128.push_back(10);
	domainIds_128.push_back(12);

        EVP_PerSliceIdSupport IdSupport_128;
        // Data: { NumSlices, DigSliceM, DRm_Id1, DRm_Id2, ..., DRm_IdM, DigSliceN, DRn_Id1, DRn_Id2, ..., DRn_IdN, ... }
        std::vector<unsigned int> id_128_1_data = GEN_DOMAIN_FUNC_NAME(data_ratio_128, domainIds_128, 32,  0, 16,  1, 16, 24,  1, 24, 32,  1, IdSupport_128);
        CHECK_EQUAL(15, id_128_1_data.size());
        CHECK_EQUAL(1, IdSupport_128.GetDataSliceIdSet(1).LargestDefined() + 1);
        CHECK_EQUAL(1, IdSupport_128.GetDataSliceIdSet(2).LargestDefined() + 1);
        CHECK_EQUAL(1, IdSupport_128.GetDataSliceIdSet(8).LargestDefined() + 1);
        std::vector<unsigned int> id_128_2_data = GEN_DOMAIN_FUNC_NAME(data_ratio_128, domainIds_128, 32,  0, 16,  1, 16, 24,  1, 24, 32,  2, IdSupport_128);
        CHECK_EQUAL(1, IdSupport_128.GetDataSliceIdSet(1).LargestDefined() + 1);
        CHECK_EQUAL(1, IdSupport_128.GetDataSliceIdSet(2).LargestDefined() + 1);
        CHECK_EQUAL(2, IdSupport_128.GetDataSliceIdSet(8).LargestDefined() + 1);
        std::vector<unsigned int> id_128_3_data = GEN_DOMAIN_FUNC_NAME(data_ratio_128, domainIds_128, 32,  0, 16,  1, 16, 24,  2, 24, 32,  1, IdSupport_128);
        CHECK_EQUAL(1, IdSupport_128.GetDataSliceIdSet(1).LargestDefined() + 1);
        CHECK_EQUAL(2, IdSupport_128.GetDataSliceIdSet(2).LargestDefined() + 1);
        CHECK_EQUAL(2, IdSupport_128.GetDataSliceIdSet(8).LargestDefined() + 1);
        std::vector<unsigned int> id_128_4_data = GEN_DOMAIN_FUNC_NAME(data_ratio_128, domainIds_128, 32,  0, 16,  1, 16, 24,  2, 24, 32,  2, IdSupport_128);
        CHECK_EQUAL(1, IdSupport_128.GetDataSliceIdSet(1).LargestDefined() + 1);
        CHECK_EQUAL(2, IdSupport_128.GetDataSliceIdSet(2).LargestDefined() + 1);
        CHECK_EQUAL(2, IdSupport_128.GetDataSliceIdSet(8).LargestDefined() + 1);
        std::vector<unsigned int> id_128_5_data = GEN_DOMAIN_FUNC_NAME(data_ratio_128,domainIds_128,  32,  0, 16,  2, 16, 24,  1, 24, 32,  1, IdSupport_128);
        CHECK_EQUAL(2, IdSupport_128.GetDataSliceIdSet(1).LargestDefined() + 1);
        CHECK_EQUAL(2, IdSupport_128.GetDataSliceIdSet(2).LargestDefined() + 1);
        CHECK_EQUAL(2, IdSupport_128.GetDataSliceIdSet(8).LargestDefined() + 1);
        std::vector<unsigned int> id_128_6_data = GEN_DOMAIN_FUNC_NAME(data_ratio_128, domainIds_128, 32,  0, 16,  1, 16, 24,  1, 24, 32,  3, IdSupport_128);
        CHECK_EQUAL(2, IdSupport_128.GetDataSliceIdSet(1).LargestDefined() + 1);
        CHECK_EQUAL(2, IdSupport_128.GetDataSliceIdSet(2).LargestDefined() + 1);
        CHECK_EQUAL(3, IdSupport_128.GetDataSliceIdSet(8).LargestDefined() + 1);
        std::vector<unsigned int> id_128_7_data = GEN_DOMAIN_FUNC_NAME(data_ratio_128, domainIds_128, 32,  0, 16,  1, 16, 24,  1, 24, 32,  4, IdSupport_128);
        CHECK_EQUAL(2, IdSupport_128.GetDataSliceIdSet(1).LargestDefined() + 1);
        CHECK_EQUAL(2, IdSupport_128.GetDataSliceIdSet(2).LargestDefined() + 1);
        CHECK_EQUAL(4, IdSupport_128.GetDataSliceIdSet(8).LargestDefined() + 1);
        std::vector<unsigned int> id_128_8_data = GEN_DOMAIN_FUNC_NAME(data_ratio_128, domainIds_128, 32,  0, 16,  1, 16, 24,  1, 24, 32,  5, IdSupport_128);
        CHECK_EQUAL(2, IdSupport_128.GetDataSliceIdSet(1).LargestDefined() + 1);
        CHECK_EQUAL(2, IdSupport_128.GetDataSliceIdSet(2).LargestDefined() + 1);
        CHECK_EQUAL(5, IdSupport_128.GetDataSliceIdSet(8).LargestDefined() + 1);
        std::vector<unsigned int> id_128_9_data = GEN_DOMAIN_FUNC_NAME(data_ratio_128, domainIds_128, 32,  0, 16,  1, 16, 24,  1, 24, 32,  6, IdSupport_128);
        CHECK_EQUAL(2, IdSupport_128.GetDataSliceIdSet(1).LargestDefined() + 1);
        CHECK_EQUAL(2, IdSupport_128.GetDataSliceIdSet(2).LargestDefined() + 1);
        CHECK_EQUAL(6, IdSupport_128.GetDataSliceIdSet(8).LargestDefined() + 1);
        DumpPerSliceIdSupport("IdSupport_128 after filling in", IdSupport_128);

        DOMAIN_ID_CLASS_NAME id_128_1(id_128_1_data);
        DOMAIN_ID_CLASS_NAME id_128_2(id_128_2_data);
        DOMAIN_ID_CLASS_NAME id_128_3(id_128_3_data);
        DOMAIN_ID_CLASS_NAME id_128_4(id_128_4_data);
        DOMAIN_ID_CLASS_NAME id_128_5(id_128_5_data);
        DOMAIN_ID_CLASS_NAME id_128_6(id_128_6_data);
        DOMAIN_ID_CLASS_NAME id_128_7(id_128_7_data);
        DOMAIN_ID_CLASS_NAME id_128_8(id_128_8_data);
        DOMAIN_ID_CLASS_NAME id_128_9(id_128_9_data);
        DOMAIN_ID_CLASS_NAME id_128_7_again(id_128_7_data);
        CHECK_EQUAL(false, (id_128_3.GetID() == id_128_7.GetID()));
        CHECK_EQUAL( true, (id_128_7.GetID() == id_128_7_again.GetID()));

	std::vector<int> domainGtoL;
	domainGtoL.resize(13);
	domainGtoL[6] = 0;
	domainGtoL[10] = 1;
	domainGtoL[12] = 2;

        std::vector<unsigned int> id_128_3_data_ret = id_128_3.GetData();
        DumpUIntVector("id_128_3_data_ret", id_128_3_data_ret);
        CHECK_EQUAL(true, CompareUIntVector(id_128_3_data_ret, id_128_3_data));
        DOMAIN_ID_CLASS_NAME::ConvertGlobalIdToLocalId(id_128_3_data_ret, &IdSupport_128, domainGtoL);
        DumpUIntVector("id_128_3_data_ret after ConvertGlobalIdToLocalId()", id_128_3_data_ret);
        CHECK_EQUAL(false, CompareUIntVector(id_128_3_data_ret, id_128_3_data, false));

	std::vector<int> domainLtoG;
	domainLtoG.push_back(6);
	domainLtoG.push_back(10);
	domainLtoG.push_back(12);

        DOMAIN_ID_CLASS_NAME::ConvertLocalIdToGlobalId(id_128_3_data_ret, &IdSupport_128, domainLtoG);
        DumpUIntVector("id_128_3_data_ret after ConvertLocalIdToGlobalId()", id_128_3_data_ret);
        CHECK_EQUAL(true, CompareUIntVector(id_128_3_data_ret, id_128_3_data));
    }

#undef EVP_ID_DOMAIN_ID_TYPE
#undef DOMAIN_ID_CLASS_NAME
#undef GEN_DOMAIN_FUNC_NAME

    std::cout << "End of EVP_DomainDirId Test" << std::endl << std::endl;
}

// ---------------------------------------------------------------------------

//============================================================================
// Test EVP_DomainGWID class operation
//============================================================================
TEST(EVP_DomainGWIDTest)
{
    std::cout << "Start of EVP_DomainGWID Test" << std::endl;

#define EVP_ID_DOMAIN_ID_TYPE EVP_ID_DOMAIN_GWID
#define DOMAIN_ID_CLASS_NAME  EVP_DomainGWID
#define GEN_DOMAIN_FUNC_NAME  GenDomainGWIDData

    // Test the default constructor
    std::cout << "    Testing Default constructor:" << std::endl;
    {
        DOMAIN_ID_CLASS_NAME id_invalid;
        CHECK_EQUAL(false, id_invalid.Valid());
        CHECK_EQUAL(0, id_invalid.GetData().size());
    }

    std::cout << "    Testing Constructor with content and other APIs:" << std::endl;
    {
        int data_set1_array[] = { 2, 0x10000, 100, 0x20000, 45, 9 };
        int data_set1_size = sizeof(data_set1_array)/sizeof(int);
        CHECK_EQUAL(6, data_set1_size);
        DOMAIN_ID_CLASS_NAME id1(data_set1_array, data_set1_size);
        CHECK_EQUAL(true, id1.Valid());
        CHECK_EQUAL(EVP_ID_DOMAIN_ID_TYPE, id1.GetType());
        std::vector<unsigned int> id1_data = id1.GetData();
        CHECK_EQUAL(data_set1_size, id1_data.size());
        for (int ii = 0; ii < data_set1_size; ++ii) {
            CHECK_EQUAL(data_set1_array[ii], id1_data[ii]);
        }
        int data_set2_array[] = { 2, 0x20000, 20, 21, 0x40000, 41, 42, 43, 44 };
        int data_set2_size = sizeof(data_set2_array)/sizeof(int);
        CHECK_EQUAL(9, data_set2_size);
        std::vector<unsigned int> data_set2_vector(data_set2_array, data_set2_array + data_set2_size);
        DOMAIN_ID_CLASS_NAME id2(data_set2_vector);
        CHECK_EQUAL(true, id2.Valid());
        CHECK_EQUAL(EVP_ID_DOMAIN_ID_TYPE, id2.GetType());
        CHECK_EQUAL(false, (id2.GetID() == id1.GetID()));

        UTLDigitalSlice slice1(0x20000), slice2(0x40000), invalid_slice(0x80000);
        std::vector<unsigned int> id2_slice1_ids = id2.GetGwids(slice1);
        DumpUIntVector("id2_slice1_ids", id2_slice1_ids);
        CHECK_EQUAL(2, id2_slice1_ids.size());
        CHECK_EQUAL(data_set2_array[2], id2_slice1_ids[0]);
        CHECK_EQUAL(data_set2_array[3], id2_slice1_ids[1]);
        std::vector<unsigned int> id2_slice2_ids = id2.GetGwids(slice2);
        DumpUIntVector("id2_slice2_ids", id2_slice2_ids);
        CHECK_EQUAL(4, id2_slice2_ids.size());
        CHECK_EQUAL(data_set2_array[5], id2_slice2_ids[0]);
        CHECK_EQUAL(data_set2_array[6], id2_slice2_ids[1]);
        CHECK_EQUAL(data_set2_array[7], id2_slice2_ids[2]);
        CHECK_EQUAL(data_set2_array[8], id2_slice2_ids[3]);
        std::vector<unsigned int> id2_slice_invalid_ids = id2.GetGwids(invalid_slice);
        DumpUIntVector("id2_slice_invalid_ids", id2_slice_invalid_ids);
        CHECK_EQUAL(0, id2_slice_invalid_ids.size());

        int id1_index = id1.GetIdIndex();
        DOMAIN_ID_CLASS_NAME id1_alt(id1_index, EVP_ID_DOMAIN_ID_TYPE);;
        CHECK_EQUAL(true, id1_alt.Valid());
        CHECK_EQUAL(true, (id1.GetID() == id1_alt.GetID()));
        int id2_index = id2.GetIdIndex();
        CHECK_EQUAL(true, (id1_index != id2_index));
        DOMAIN_ID_CLASS_NAME id2_alt(id2_index, EVP_ID_DOMAIN_ID_TYPE);;
        CHECK_EQUAL(true, id2_alt.Valid());
        std::vector<unsigned int> id2_alt_data = id2_alt.GetData();
        CHECK_EQUAL(data_set2_size, id2_alt_data.size());
    }

    std::cout << "    Testing ConvertGlobalIdToLocalId()/ConvertLocalIdToGlobalId(): DataRatio: { 2, 4 }" << std::endl;
    {
        std::vector<unsigned int> data_ratio_24;
        data_ratio_24.push_back(2);
        data_ratio_24.push_back(4);
        std::vector<unsigned int> domainIds_24;
	domainIds_24.push_back(2);
	domainIds_24.push_back(3);

        EVP_PerSliceIdSupport IdSupport_24;
        // Data: { NumSlices, DigSliceM, DRm_Id1, DRm_Id2, ..., DRm_IdM, DigSliceN, DRn_Id1, DRn_Id2, ..., DRn_IdN, ... }
        std::vector<unsigned int> id_24_1_data  = GEN_DOMAIN_FUNC_NAME(data_ratio_24, domainIds_24, 32,  0, 16,  1, 16, 32,  1, -1, -1, -1, IdSupport_24);
        CHECK_EQUAL(9, id_24_1_data.size());
        CHECK_EQUAL(1, IdSupport_24.GetDataSliceIdSet(2).LargestDefined() + 1);
        CHECK_EQUAL(1, IdSupport_24.GetDataSliceIdSet(4).LargestDefined() + 1);
        std::vector<unsigned int> id_24_2_data  = GEN_DOMAIN_FUNC_NAME(data_ratio_24,  domainIds_24, 32,  0, 16,  1, 16, 32,  2, -1, -1, -1, IdSupport_24);
        CHECK_EQUAL(1, IdSupport_24.GetDataSliceIdSet(2).LargestDefined() + 1);
        CHECK_EQUAL(2, IdSupport_24.GetDataSliceIdSet(4).LargestDefined() + 1);
        std::vector<unsigned int> id_24_3_data  = GEN_DOMAIN_FUNC_NAME(data_ratio_24,  domainIds_24, 32,  0, 16,  1, 16, 32,  3, -1, -1, -1, IdSupport_24);
        CHECK_EQUAL(1, IdSupport_24.GetDataSliceIdSet(2).LargestDefined() + 1);
        CHECK_EQUAL(3, IdSupport_24.GetDataSliceIdSet(4).LargestDefined() + 1);
        std::vector<unsigned int> id_24_4_data  = GEN_DOMAIN_FUNC_NAME(data_ratio_24,  domainIds_24, 32,  0, 16,  1, 16, 32,  4, -1, -1, -1, IdSupport_24);
        CHECK_EQUAL(1, IdSupport_24.GetDataSliceIdSet(2).LargestDefined() + 1);
        CHECK_EQUAL(4, IdSupport_24.GetDataSliceIdSet(4).LargestDefined() + 1);
        std::vector<unsigned int> id_24_5_data  = GEN_DOMAIN_FUNC_NAME(data_ratio_24,  domainIds_24, 32,  0, 16,  1, 16, 32,  3, -1, -1, -1, IdSupport_24);
        CHECK_EQUAL(1, IdSupport_24.GetDataSliceIdSet(2).LargestDefined() + 1);
        CHECK_EQUAL(4, IdSupport_24.GetDataSliceIdSet(4).LargestDefined() + 1);
        DumpPerSliceIdSupport("IdSupport_24 after filling", IdSupport_24);

        DOMAIN_ID_CLASS_NAME id_24_1(id_24_1_data);
        DOMAIN_ID_CLASS_NAME id_24_2(id_24_2_data);
        DOMAIN_ID_CLASS_NAME id_24_3(id_24_3_data);
        DOMAIN_ID_CLASS_NAME id_24_3_again(id_24_3_data);
        DOMAIN_ID_CLASS_NAME id_24_4(id_24_4_data);
        DOMAIN_ID_CLASS_NAME id_24_5(id_24_5_data);
        DOMAIN_ID_CLASS_NAME id_24_5_again(id_24_5_data);
        CHECK_EQUAL(false, (id_24_1.GetID() == id_24_2.GetID()));
        CHECK_EQUAL( true, (id_24_3.GetID() == id_24_3_again.GetID()));
        CHECK_EQUAL( true, (id_24_5.GetID() == id_24_5_again.GetID()));

	std::vector<int> domainGtoL;
	domainGtoL.push_back(-1);
	domainGtoL.push_back(-1);
	domainGtoL.push_back(0);
	domainGtoL.push_back(1);

        std::vector<unsigned int> id_24_2_data_ret = id_24_2.GetData();
        DumpUIntVector("id_24_2_data_ret", id_24_2_data_ret);
        CHECK_EQUAL(true, CompareUIntVector(id_24_2_data_ret, id_24_2_data));
        DOMAIN_ID_CLASS_NAME::ConvertGlobalIdToLocalId(id_24_2_data_ret, &IdSupport_24, domainGtoL);
        DumpUIntVector("id_24_2_data_ret after ConvertGlobalIdToLocalId()", id_24_2_data_ret);
        CHECK_EQUAL(false, CompareUIntVector(id_24_2_data_ret, id_24_2_data, false));

	std::vector<int> domainLtoG;
	domainLtoG.push_back(2);
	domainLtoG.push_back(3);

        DOMAIN_ID_CLASS_NAME::ConvertLocalIdToGlobalId(id_24_2_data_ret, &IdSupport_24, domainLtoG);
        DumpUIntVector("id_24_2_data_ret after ConvertLocalIdToGlobalId()", id_24_2_data_ret);
        CHECK_EQUAL(true, CompareUIntVector(id_24_2_data_ret, id_24_2_data));
    }

    std::cout << "    Testing ConvertGlobalIdToLocalId()/ConvertLocalIdToGlobalId(): DataRatio: { 1, 2, 8 }" << std::endl;
    {
        std::vector<unsigned int> data_ratio_128;
        data_ratio_128.push_back(1);
        data_ratio_128.push_back(2);
        data_ratio_128.push_back(8);

	std::vector<unsigned int> domainIds_128;
	domainIds_128.push_back(6);
	domainIds_128.push_back(10);
	domainIds_128.push_back(12);


        EVP_PerSliceIdSupport IdSupport_128;
        // Data: { NumSlices, DigSliceM, DRm_Id1, DRm_Id2, ..., DRm_IdM, DigSliceN, DRn_Id1, DRn_Id2, ..., DRn_IdN, ... }
        std::vector<unsigned int> id_128_1_data = GEN_DOMAIN_FUNC_NAME(data_ratio_128, domainIds_128, 32,  0, 16,  1, 16, 24,  1, 24, 32,  1, IdSupport_128);
        CHECK_EQUAL(15, id_128_1_data.size());
        CHECK_EQUAL(1, IdSupport_128.GetDataSliceIdSet(1).LargestDefined() + 1);
        CHECK_EQUAL(1, IdSupport_128.GetDataSliceIdSet(2).LargestDefined() + 1);
        CHECK_EQUAL(1, IdSupport_128.GetDataSliceIdSet(8).LargestDefined() + 1);
        std::vector<unsigned int> id_128_2_data = GEN_DOMAIN_FUNC_NAME(data_ratio_128, domainIds_128, 32,  0, 16,  1, 16, 24,  1, 24, 32,  2, IdSupport_128);
        CHECK_EQUAL(1, IdSupport_128.GetDataSliceIdSet(1).LargestDefined() + 1);
        CHECK_EQUAL(1, IdSupport_128.GetDataSliceIdSet(2).LargestDefined() + 1);
        CHECK_EQUAL(2, IdSupport_128.GetDataSliceIdSet(8).LargestDefined() + 1);
        std::vector<unsigned int> id_128_3_data = GEN_DOMAIN_FUNC_NAME(data_ratio_128, domainIds_128, 32,  0, 16,  1, 16, 24,  2, 24, 32,  1, IdSupport_128);
        CHECK_EQUAL(1, IdSupport_128.GetDataSliceIdSet(1).LargestDefined() + 1);
        CHECK_EQUAL(2, IdSupport_128.GetDataSliceIdSet(2).LargestDefined() + 1);
        CHECK_EQUAL(2, IdSupport_128.GetDataSliceIdSet(8).LargestDefined() + 1);
        std::vector<unsigned int> id_128_4_data = GEN_DOMAIN_FUNC_NAME(data_ratio_128, domainIds_128, 32,  0, 16,  1, 16, 24,  2, 24, 32,  2, IdSupport_128);
        CHECK_EQUAL(1, IdSupport_128.GetDataSliceIdSet(1).LargestDefined() + 1);
        CHECK_EQUAL(2, IdSupport_128.GetDataSliceIdSet(2).LargestDefined() + 1);
        CHECK_EQUAL(2, IdSupport_128.GetDataSliceIdSet(8).LargestDefined() + 1);
        std::vector<unsigned int> id_128_5_data = GEN_DOMAIN_FUNC_NAME(data_ratio_128, domainIds_128, 32,  0, 16,  2, 16, 24,  1, 24, 32,  1, IdSupport_128);
        CHECK_EQUAL(2, IdSupport_128.GetDataSliceIdSet(1).LargestDefined() + 1);
        CHECK_EQUAL(2, IdSupport_128.GetDataSliceIdSet(2).LargestDefined() + 1);
        CHECK_EQUAL(2, IdSupport_128.GetDataSliceIdSet(8).LargestDefined() + 1);
        std::vector<unsigned int> id_128_6_data = GEN_DOMAIN_FUNC_NAME(data_ratio_128, domainIds_128, 32,  0, 16,  1, 16, 24,  1, 24, 32,  3, IdSupport_128);
        CHECK_EQUAL(2, IdSupport_128.GetDataSliceIdSet(1).LargestDefined() + 1);
        CHECK_EQUAL(2, IdSupport_128.GetDataSliceIdSet(2).LargestDefined() + 1);
        CHECK_EQUAL(3, IdSupport_128.GetDataSliceIdSet(8).LargestDefined() + 1);
        std::vector<unsigned int> id_128_7_data = GEN_DOMAIN_FUNC_NAME(data_ratio_128, domainIds_128, 32,  0, 16,  1, 16, 24,  1, 24, 32,  4, IdSupport_128);
        CHECK_EQUAL(2, IdSupport_128.GetDataSliceIdSet(1).LargestDefined() + 1);
        CHECK_EQUAL(2, IdSupport_128.GetDataSliceIdSet(2).LargestDefined() + 1);
        CHECK_EQUAL(4, IdSupport_128.GetDataSliceIdSet(8).LargestDefined() + 1);
        std::vector<unsigned int> id_128_8_data = GEN_DOMAIN_FUNC_NAME(data_ratio_128, domainIds_128, 32,  0, 16,  1, 16, 24,  1, 24, 32,  5, IdSupport_128);
        CHECK_EQUAL(2, IdSupport_128.GetDataSliceIdSet(1).LargestDefined() + 1);
        CHECK_EQUAL(2, IdSupport_128.GetDataSliceIdSet(2).LargestDefined() + 1);
        CHECK_EQUAL(5, IdSupport_128.GetDataSliceIdSet(8).LargestDefined() + 1);
        std::vector<unsigned int> id_128_9_data = GEN_DOMAIN_FUNC_NAME(data_ratio_128, domainIds_128, 32,  0, 16,  1, 16, 24,  1, 24, 32,  6, IdSupport_128);
        CHECK_EQUAL(2, IdSupport_128.GetDataSliceIdSet(1).LargestDefined() + 1);
        CHECK_EQUAL(2, IdSupport_128.GetDataSliceIdSet(2).LargestDefined() + 1);
        CHECK_EQUAL(6, IdSupport_128.GetDataSliceIdSet(8).LargestDefined() + 1);
        DumpPerSliceIdSupport("IdSupport_128 after filling in", IdSupport_128);

        DOMAIN_ID_CLASS_NAME id_128_1(id_128_1_data);
        DOMAIN_ID_CLASS_NAME id_128_2(id_128_2_data);
        DOMAIN_ID_CLASS_NAME id_128_3(id_128_3_data);
        DOMAIN_ID_CLASS_NAME id_128_4(id_128_4_data);
        DOMAIN_ID_CLASS_NAME id_128_5(id_128_5_data);
        DOMAIN_ID_CLASS_NAME id_128_6(id_128_6_data);
        DOMAIN_ID_CLASS_NAME id_128_7(id_128_7_data);
        DOMAIN_ID_CLASS_NAME id_128_8(id_128_8_data);
        DOMAIN_ID_CLASS_NAME id_128_9(id_128_9_data);
        DOMAIN_ID_CLASS_NAME id_128_7_again(id_128_7_data);
        CHECK_EQUAL(false, (id_128_3.GetID() == id_128_7.GetID()));
        CHECK_EQUAL( true, (id_128_7.GetID() == id_128_7_again.GetID()));


	std::vector<int> domainGtoL;
	domainGtoL.resize(13);
	domainGtoL[6] = 0;
	domainGtoL[10] = 1;
	domainGtoL[12] = 2;


        std::vector<unsigned int> id_128_3_data_ret = id_128_3.GetData();
        DumpUIntVector("id_128_3_data_ret", id_128_3_data_ret);
        CHECK_EQUAL(true, CompareUIntVector(id_128_3_data_ret, id_128_3_data));
        DOMAIN_ID_CLASS_NAME::ConvertGlobalIdToLocalId(id_128_3_data_ret, &IdSupport_128, domainGtoL);
        DumpUIntVector("id_128_3_data_ret after ConvertGlobalIdToLocalId()", id_128_3_data_ret);
        CHECK_EQUAL(false, CompareUIntVector(id_128_3_data_ret, id_128_3_data, false));

	std::vector<int> domainLtoG;
	domainLtoG.push_back(6);
	domainLtoG.push_back(10);
	domainLtoG.push_back(12);

        DOMAIN_ID_CLASS_NAME::ConvertLocalIdToGlobalId(id_128_3_data_ret, &IdSupport_128, domainLtoG);
        DumpUIntVector("id_128_3_data_ret after ConvertLocalIdToGlobalId()", id_128_3_data_ret);
        CHECK_EQUAL(true, CompareUIntVector(id_128_3_data_ret, id_128_3_data));
    }

#undef EVP_ID_DOMAIN_ID_TYPE
#undef DOMAIN_ID_CLASS_NAME
#undef GEN_DOMAIN_FUNC_NAME

    std::cout << "End of EVP_DomainGWID Test" << std::endl << std::endl;
}

// ---------------------------------------------------------------------------

SIMPLE_RUN_ALL();

// ---------------------------------------------------------------------------
