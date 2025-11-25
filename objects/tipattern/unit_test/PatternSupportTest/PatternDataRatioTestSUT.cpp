// ****************************** Unison ***************************************
// PatternDataRatioTestSUT.cpp
// Unit test code for testing data ratio pattern support.
// ****************************** Unison ***************************************

#include <algorithm>
#include <TIPattern.hxx>
#include <PatternGroup.hxx>
#include <PatSetup.hxx>

#include <unit_test/LtxSutMacros.h>
#include <BaseObjSupport.h>

// ---------------------------------------------------------------------------

static unsigned int sut_debug_code = 0;
// Set the environment variable SUT_DEBUG before executing the test. (e.g., $ setenv SUT_DEBUG 0x1; PatternDataRatioTestSUT.ut)
// BIT_0  = 0x00000001 - Dump out the ValidationStruct database for each pattern
// BIT_1  = 0x00000002 - Enable  pattern   Gwid/DomainGwid   dumps upon validation
// BIT_2  = 0x00000004 - Enable  pattern PSelId/DomainPSelId dumps upon validation
// BIT_3  = 0x00000008 - Enable  pattern  DirId/DomainDirId  dumps upon validation
// BIT_8  = 0x00000100 - Dump out the ValidationStruct database for each pattern setup
// BIT_16 = 0x00010000 - Disable pattern   Gwid/DomainGwid   validation
// BIT_17 = 0x00020000 - Disable pattern PSelId/DomainPSelId validation
// BIT_18 = 0x00040000 - Disable pattern  DirId/DomainDirId  validation
// BIT_20 = 0x00100000 - Dump out GWID   block data as part of Insert/Delete() validation
// BIT_21 = 0x00200000 - Dump out PSelId block data as part of Insert/Delete() validation
// BIT_22 = 0x00400000 - Dump out DirId  block data as part of Insert/Delete() validation

// ---------------------------------------------------------------------------

static unsigned int htoi(const char* s)
{
    unsigned int code;
    std::istringstream(s) >> std::hex >> code;
    return (code);
} // htoi ()

// ---------------------------------------------------------------------------

class Indent {
    int m_indent;

public:
    const char* AddIndentation() const {
        switch (m_indent) {
        case 0: return "";
        case 1: return "    ";
        case 2: return "        ";
        case 3: return "            ";
        case 4: return "                ";
        case 5: return "                    ";
        case 6: return "                        ";
        case 7: return "                            ";
        case 8: return "                                ";
        case 9: return "                                    ";
        case 10: return "                                        ";
        case 11: return "                                            ";
        case 12: return "                                                ";
        case 13: return "                                                    ";
        case 14: return "                                                        ";
        }
        return ("    ");
    }

    Indent(int indent) : m_indent(indent) {
        // Intentionally left blank
    }
};

// ---------------------------------------------------------------------------

std::ostream& operator<<(std::ostream& os, const Indent& obj)
{
    return (os << obj.AddIndentation());
}

// ---------------------------------------------------------------------------

std::ostream& operator<<(std::ostream& os, const std::set<unsigned int> obj)
{
    ios_base::fmtflags saveFlags = os.flags();
    int size = obj.size();
    os.unsetf(std::ios::hex);  // deactivate hex (if set)
    os << "size = " << size << ", { ";
    os.setf(saveFlags); // restore the flags
    if (size <= 20) {
        for (std::set<unsigned int>::const_iterator it = obj.begin(); it != obj.end(); ++it) {
            if (it != obj.begin()) os << ", ";
            os << (*it);
        }
    }
    else {
        // Display first 10 and last 10 elements
        int count = 0;
        for (std::set<unsigned int>::const_iterator it = obj.begin(); count < 10; ++it, ++count) {
            if (it != obj.begin()) os << ", ";
            os << (*it);
        }
        os << ", ..., ";
        std::set<unsigned int> last10;
        std::set<unsigned int>::reverse_iterator rit;
        for (rit = obj.rbegin(); ((rit != obj.rend()) && (count > 0)); ++rit, --count) {
            last10.insert(*rit);
        }
        for (std::set<unsigned int>::const_iterator it = last10.begin(); it != last10.end(); ++it) {
            if (it != last10.begin()) os << ", ";
            os << (*it);
        }
    }
    os << " }";
    return os;
}

// ---------------------------------------------------------------------------

std::ostream& operator<<(std::ostream& os, const std::vector<unsigned int> obj)
{
    ios_base::fmtflags saveFlags = os.flags();
    int size = obj.size();
    os.unsetf(std::ios::hex);  // deactivate hex (if set)
    os << "size = " << size << ", { ";
    os.setf(saveFlags);  // restore the flags
    if (size <= 20) {
        for (std::vector<unsigned int>::const_iterator it = obj.begin(); it != obj.end(); ++it) {
            if (it != obj.begin()) os << ", ";
            os << (*it);
        }
    }
    else {
        // Display first 10 and last 10 elements
        int count = 0;
        for (std::vector<unsigned int>::const_iterator it = obj.begin(); count < 10; ++it, ++count) {
            if (it != obj.begin()) os << ", ";
            os << (*it);
        }
        os << ", ...";
        for (int ii = size - 10; ii < size; ++ii) {
            if (ii != size) os << ", ";
            os << obj[ii];
        }
    }
    os << " }";
    return os;
}

// ---------------------------------------------------------------------------

void DumpVectorUnsignedInt(std::string info, const std::vector<unsigned int> obj, int num)
{
    int size = obj.size();
    std::cout << info << "obj.size = " << size << ", {";
    if (size <= num) {
        int count = 0;
        for (std::vector<unsigned int>::const_iterator it = obj.begin(); it != obj.end(); ++it, ++count) {
            if (it != obj.begin()) std::cout << ", ";
            if ((count % 256) == 0) std::cout << std::endl << "    ";
            std::cout << std::hex << std::showbase << setw(10) << (*it);
        }
        std::cout << std::dec;
    }
    else {
        // Display first num/2 and last num/2 elements
        int count = 0;
        for (std::vector<unsigned int>::const_iterator it = obj.begin(); count < num/2; ++it, ++count) {
            if (it != obj.begin()) std::cout << ", ";
            std::cout << (*it);
        }
        std::cout << ", ...";
        for (int ii = size - num/2; ii < size; ++ii) {
            if (ii != size) std::cout << ", ";
            std::cout << obj[ii];
        }
    }
    std::cout << " }" << std::endl;
}

// ---------------------------------------------------------------------------

std::ostream& operator<<(std::ostream& os, const std::vector<int> obj)
{
    ios_base::fmtflags saveFlags = os.flags();
    int size = obj.size();
    os.unsetf(std::ios::hex);  // deactivate hex (if set)
    os << "size = " << size << ", { ";
    os.setf(saveFlags);  // restore the flags
    if (size <= 20) {
        for (std::vector<int>::const_iterator it = obj.begin(); it != obj.end(); ++it) {
            if (it != obj.begin()) os << ", ";
            os << (*it);
        }
    }
    else {
        // Display first 10 and last 10 elements
        int count = 0;
        for (std::vector<int>::const_iterator it = obj.begin(); count < 10; ++it, ++count) {
            if (it != obj.begin()) os << ", ";
            os << (*it);
        }
        os << ", ...";
        for (int ii = size - 10; ii < size; ++ii) {
            if (ii != size) os << ", ";
            os << obj[ii];
        }
    }
    os << " }";
    return os;
}

// ---------------------------------------------------------------------------

// This should be the 1st TEST to ensure these variables gets set correctly
TEST(SetGlobalDebugEnvironment)
{
    std::cout << std::endl;
    std::cout << Indent(0) << "Start of SetGlobalDebugEnvironment Test" << std::endl;
    const char *SUT_DEBUG_STRING = getenv("SUT_DEBUG");
    if (SUT_DEBUG_STRING != NULL) {
        sut_debug_code = htoi(SUT_DEBUG_STRING);
    } // if (SUT_DEBUG_STRING != NULL)
    std::cout << Indent(1) << "SUT_DEBUG (input string) : " << ((SUT_DEBUG_STRING != NULL) ? SUT_DEBUG_STRING : "(null)") << " - sut_debug_code : " << sut_debug_code << " (0x" << std::hex << sut_debug_code << std::dec << ")" << std::endl;
    std::cout << Indent(0) << "End of SetGlobalDebugEnvironment Test" << std::endl << std::endl;
} // TEST(SetGlobalDebugEnvironment)

// ---------------------------------------------------------------------------

// Data structures for Pattern DataRatio API validations

struct PatternPerBlockData_t {
    unsigned int* First10Ids;
    unsigned int* Last10Ids;
};

struct PatternPerDataRatio_t {
    int DataRatio;
    int NumGwidIds;
    int NumPSelIds;
    int NumDirIds;
    int NumDataRatioBlocks;
    PatternPerBlockData_t** GwidDataArray;
    PatternPerBlockData_t** PSelDataArray;
    PatternPerBlockData_t** DirDataArray;
};

struct PatternDomainData_t {
    int DomainId;
    int NumVecs;
    int NumDomainBlocks;
    int NumLtoGGwidIds;
    int NumLtoGDomainGwidIds;
    int NumLtoGPSelIds;
    int NumLtoGDomainPSelIds;
    int NumLtoGDirIds;
    int NumLtoGDomainDirIds;
    int NumDataRatio;
    PatternPerDataRatio_t** DataRatioDataArray;
    int NumDomainGwidIds;
    PatternPerBlockData_t** DomainGwidDataArray;
    int NumDomainPSelIds;
    PatternPerBlockData_t** DomainPSelDataArray;
    int NumDomainDirIds;
    PatternPerBlockData_t** DomainDirDataArray;
};

struct PatternDataRatioValidationStruct {
    int Index;
    const char* PatName;
    bool HasGwid;
    bool HasPSelId;
    bool HasDirId;
    int NumDomains;
    PatternDomainData_t** DomainDataArray;
};

// ---------------------------------------------------------------------------

// Pat_DR1111_1 Domain_1 data ratio data
static PatternPerDataRatio_t pat_dr1111_1_domain_1_dr1_data = {
    1,                                          // DataRatio
    0,                                          // NumGwidIds
    0,                                          // NumPSelIds
    0,                                          // NumDirIds
    1,                                          // NumDataRatioBlocks
    NULL,                                       // GwidDataArray
    NULL,                                       // PSelDataArray
    NULL                                        // DirDataArray
};

static PatternPerDataRatio_t* pat_dr1111_1_domain_1_drarray[] = {
    &pat_dr1111_1_domain_1_dr1_data
};

static PatternDomainData_t pat_dr1111_1_domain_1_data = {
    0,                                          // DomainId
    100,                                        // NumVecs
    1,                                          // NumDomainBlocks
    0,                                          // NumLtoGGwidIds
    0,                                          // NumLtoGDomainGwidIds
    0,                                          // NumLtoGPSelIds
    0,                                          // NumLtoGDomainPSelIds
    0,                                          // NumLtoGDirIds
    0,                                          // NumLtoGDomainDirIds
    1,                                          // NumDataRatio
    pat_dr1111_1_domain_1_drarray,              // DataRatioDataArray
    0,                                          // NumDomainGwidIds
    NULL,                                       // DomainGwidDataArray
    0,                                          // NumDomainPSelIds
    NULL,                                       // DomainPSelDataArray
    0,                                          // NumDomainDirIds
    NULL                                        // DomainDirDataArray
};

static PatternDomainData_t* pat_dr1111_1_domain_data_array[] = { &pat_dr1111_1_domain_1_data };

// ---------------------------------------------------------------------------

// Pat_DR1111_2 Gwid vector data
static unsigned int pat_dr1111_2_first_gwid_dr1_vec_blk0[] = { 0, 1, 0, 2, 3, 0, 0, 4, 0, 0 };
static unsigned int pat_dr1111_2__last_gwid_dr1_vec_blk0[] = { 4, 4, 1, 0, 2, 2, 2, 0, 2, 1 };
static PatternPerBlockData_t pat_dr1111_2_domain_1_dr1_gwid_blk0 = { pat_dr1111_2_first_gwid_dr1_vec_blk0, pat_dr1111_2__last_gwid_dr1_vec_blk0 };
static PatternPerBlockData_t *pat_dr1111_2_domain_1_dr1_gwid_array[] = { &pat_dr1111_2_domain_1_dr1_gwid_blk0 };

// Pat_DR1111_2 PSelId vector data
static unsigned int pat_dr1111_2_first_pselid_dr1_vec_blk0[] = { 0, 1, 2, 0, 0, 0, 2, 0, 0, 3 };
static unsigned int pat_dr1111_2__last_pselid_dr1_vec_blk0[] = { 0, 0, 0, 3, 0, 0, 0, 5, 0, 5 };
static PatternPerBlockData_t pat_dr1111_2_domain_1_dr1_pselid_blk0 = { pat_dr1111_2_first_pselid_dr1_vec_blk0, pat_dr1111_2__last_pselid_dr1_vec_blk0 };
static PatternPerBlockData_t *pat_dr1111_2_domain_1_dr1_pselid_array[] = { &pat_dr1111_2_domain_1_dr1_pselid_blk0 };

// Pat_DR1111_2 DirId vector data
static unsigned int pat_dr1111_2_first_dirid_dr1_vec_blk0[] = { 0, 1, 2, 3, 4, 0, 2, 4, 0, 5 };
static unsigned int pat_dr1111_2__last_dirid_dr1_vec_blk0[] = { 4, 4, 0, 6, 3, 3, 3, 7, 3, 7 };
static PatternPerBlockData_t pat_dr1111_2_domain_1_dr1_dirid_blk0 = { pat_dr1111_2_first_dirid_dr1_vec_blk0, pat_dr1111_2__last_dirid_dr1_vec_blk0 };
static PatternPerBlockData_t *pat_dr1111_2_domain_1_dr1_dirid_array[] = { &pat_dr1111_2_domain_1_dr1_dirid_blk0 };

// Pat_DR1111_2 DomainGwid vector data
// Note: For Pattern with single data ratio, domain vector data matches slice vector data
static PatternPerBlockData_t *pat_dr1111_2_domain_1_domain_gwid_array[] = { &pat_dr1111_2_domain_1_dr1_gwid_blk0 };

// Pat_DR1111_2 DomainPSelId vector data
// Note: For Pattern with single data ratio, domain vector data matches slice vector data
static PatternPerBlockData_t *pat_dr1111_2_domain_1_domain_pselid_array[] = { &pat_dr1111_2_domain_1_dr1_pselid_blk0 };

// Pat_DR1111_2 DomainDirId vector data
// Note: For Pattern with single data ratio, domain vector data matches slice vector data
static PatternPerBlockData_t *pat_dr1111_2_domain_1_domain_dirid_array[] = { &pat_dr1111_2_domain_1_dr1_dirid_blk0 };

// Pat_DR1111_2 Domain_1 data ratio data
static PatternPerDataRatio_t pat_dr1111_2_domain_1_dr1_data = {
    1,                                          // DataRatio
    5,                                          // NumGwidIds
    6,                                          // NumPSelIds
    8,                                          // NumDirIds
    1,                                          // NumDataRatioBlocks
    pat_dr1111_2_domain_1_dr1_gwid_array,       // GwidDataArray
    pat_dr1111_2_domain_1_dr1_pselid_array,     // PSelDataArray
    pat_dr1111_2_domain_1_dr1_dirid_array       // DirDataArray
};

static PatternPerDataRatio_t* pat_dr1111_2_domain_1_drarray[] = {
    &pat_dr1111_2_domain_1_dr1_data
};

static PatternDomainData_t pat_dr1111_2_domain_1_data = {
    0,                                          // DomainId
    100,                                        // NumVecs
    1,                                          // NumDomainBlocks
    5,                                          // NumLtoGGwidIds
    5,                                          // NumLtoGDomainGwidIds
    6,                                          // NumLtoGPSelIds
    6,                                          // NumLtoGDomainPSelIds
    8,                                          // NumLtoGDirIds
    8,                                          // NumLtoGDomainDirIds
    1,                                          // NumDataRatio
    pat_dr1111_2_domain_1_drarray,              // DataRatioDataArray
    5,                                          // NumDomainGwidIds
    pat_dr1111_2_domain_1_domain_gwid_array,    // DomainGwidDataArray
    6,                                          // NumDomainPSelIds
    pat_dr1111_2_domain_1_domain_pselid_array,  // DomainPSelDataArray
    8,                                          // NumDomainDirIds
    pat_dr1111_2_domain_1_domain_dirid_array    // DomainDirDataArray
};

static PatternDomainData_t* pat_dr1111_2_domain_data_array[] = { &pat_dr1111_2_domain_1_data };

// ---------------------------------------------------------------------------

// Pat_DR1122_1 Gwid vector data
static unsigned int pat_dr1122_1_first_gwid_dr1_vec_blk0[] = { 0, 2, 2, 4, 4, 4, 0, 0, 0, 0 };
static unsigned int pat_dr1122_1__last_gwid_dr1_vec_blk0[] = { 4, 4, 4, 0, 0, 0, 0, 0, 2, 2 };
static PatternPerBlockData_t pat_dr1122_1_domain_1_dr1_gwid_blk0 = { pat_dr1122_1_first_gwid_dr1_vec_blk0, pat_dr1122_1__last_gwid_dr1_vec_blk0 };
static PatternPerBlockData_t *pat_dr1122_1_domain_1_dr1_gwid_array[] = { &pat_dr1122_1_domain_1_dr1_gwid_blk0 };

static unsigned int pat_dr1122_1_first_gwid_dr2_vec_blk0[] = {  1,  1,  3,  3,  3,  3,  5,  5,  5,  5 };
static unsigned int pat_dr1122_1__last_gwid_dr2_vec_blk0[] = {  1,  1,  1,  1,  1,  1,  3,  3,  3,  3 };
static PatternPerBlockData_t pat_dr1122_1_domain_1_dr2_gwid_blk0 = { pat_dr1122_1_first_gwid_dr2_vec_blk0, pat_dr1122_1__last_gwid_dr2_vec_blk0 };
static PatternPerBlockData_t *pat_dr1122_1_domain_1_dr2_gwid_array[] = { &pat_dr1122_1_domain_1_dr2_gwid_blk0 };

// Pat_DR1122_1 PSelId vector data
static unsigned int pat_dr1122_1_first_pselid_dr1_vec_blk0[] = { 0, 0, 0, 2, 4, 0, 0, 0, 0, 0 };
static unsigned int pat_dr1122_1__last_pselid_dr1_vec_blk0[] = { 0, 0, 0, 4, 2, 0, 0, 0, 0, 0 };
static PatternPerBlockData_t pat_dr1122_1_domain_1_dr1_pselid_blk0 = { pat_dr1122_1_first_pselid_dr1_vec_blk0, pat_dr1122_1__last_pselid_dr1_vec_blk0 };
static PatternPerBlockData_t *pat_dr1122_1_domain_1_dr1_pselid_array[] = { &pat_dr1122_1_domain_1_dr1_pselid_blk0 };

static unsigned int pat_dr1122_1_first_pselid_dr2_vec_blk0[] = { 1, 1, 1, 1, 1, 1, 3, 1, 1, 3 };
static unsigned int pat_dr1122_1__last_pselid_dr2_vec_blk0[] = { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 };
static PatternPerBlockData_t pat_dr1122_1_domain_1_dr2_pselid_blk0 = { pat_dr1122_1_first_pselid_dr2_vec_blk0, pat_dr1122_1__last_pselid_dr2_vec_blk0 };
static PatternPerBlockData_t *pat_dr1122_1_domain_1_dr2_pselid_array[] = { &pat_dr1122_1_domain_1_dr2_pselid_blk0 };

// Pat_DR1122_1 DirId vector data
static unsigned int pat_dr1122_1_first_dirid_dr1_vec_blk0[] = { 0, 0, 2, 2, 2, 0, 5, 5, 5, 5 };
static unsigned int pat_dr1122_1__last_dirid_dr1_vec_blk0[] = { 5, 5, 0, 2, 2, 0, 2, 2, 0, 0 };
static PatternPerBlockData_t pat_dr1122_1_domain_1_dr1_dirid_blk0 = { pat_dr1122_1_first_dirid_dr1_vec_blk0, pat_dr1122_1__last_dirid_dr1_vec_blk0 };
static PatternPerBlockData_t *pat_dr1122_1_domain_1_dr1_dirid_array[] = { &pat_dr1122_1_domain_1_dr1_dirid_blk0 };

static unsigned int pat_dr1122_1_first_dirid_dr2_vec_blk0[] = { 1, 1, 1, 1, 3, 3, 4, 4, 4, 4 };
static unsigned int pat_dr1122_1__last_dirid_dr2_vec_blk0[] = { 1, 1, 3, 3, 3, 3, 1, 1, 1, 1 };
static PatternPerBlockData_t pat_dr1122_1_domain_1_dr2_dirid_blk0 = { pat_dr1122_1_first_dirid_dr2_vec_blk0, pat_dr1122_1__last_dirid_dr2_vec_blk0 };
static PatternPerBlockData_t *pat_dr1122_1_domain_1_dr2_dirid_array[] = { &pat_dr1122_1_domain_1_dr2_dirid_blk0 };

// Pat_DR1122_1 DomainGwid vector data
static unsigned int pat_dr1122_1_first_domain_gwid_vec_blk0[] = { 0, 1, 1, 2, 2, 2, 0, 0, 0, 0 };
static unsigned int pat_dr1122_1__last_domain_gwid_vec_blk0[] = { 2, 2, 2, 0, 0, 0, 0, 0, 1, 1 };
static PatternPerBlockData_t pat_dr1122_1_domain_1_domain_gwid_blk0 = { pat_dr1122_1_first_domain_gwid_vec_blk0, pat_dr1122_1__last_domain_gwid_vec_blk0 };
static PatternPerBlockData_t *pat_dr1122_1_domain_1_domain_gwid_array[] = { &pat_dr1122_1_domain_1_domain_gwid_blk0 };

// Pat_DR1122_1 DomainPSelId vector data
static unsigned int pat_dr1122_1_first_domain_pselid_vec_blk0[] = { 0, 0, 0, 1, 2, 0, 0, 0, 0, 0 };
static unsigned int pat_dr1122_1__last_domain_pselid_vec_blk0[] = { 0, 0, 0, 2, 1, 0, 0, 0, 0, 0 };
static PatternPerBlockData_t pat_dr1122_1_domain_1_domain_pselid_blk0 = { pat_dr1122_1_first_domain_pselid_vec_blk0, pat_dr1122_1__last_domain_pselid_vec_blk0 };
static PatternPerBlockData_t *pat_dr1122_1_domain_1_domain_pselid_array[] = { &pat_dr1122_1_domain_1_domain_pselid_blk0 };

// Pat_DR1122_1 DomainDirId vector data
static unsigned int pat_dr1122_1_first_domain_dirid_vec_blk0[] = { 0, 0, 1, 2, 2, 0, 3, 3, 3, 3 };
static unsigned int pat_dr1122_1__last_domain_dirid_vec_blk0[] = { 4, 4, 0, 2, 2, 0, 1, 1, 0, 0 };
static PatternPerBlockData_t pat_dr1122_1_domain_1_domain_dirid_blk0 = { pat_dr1122_1_first_domain_dirid_vec_blk0, pat_dr1122_1__last_domain_dirid_vec_blk0 };
static PatternPerBlockData_t *pat_dr1122_1_domain_1_domain_dirid_array[] = { &pat_dr1122_1_domain_1_domain_dirid_blk0 };

static PatternPerDataRatio_t pat_dr1122_1_domain_1_dr1_data = {
    1,                                          // DataRatio
    3,                                          // NumGwidIds
    9,                                          // NumPSelIds
    3,                                          // NumDirIds
    1,                                          // NumDataRatioBlocks
    pat_dr1122_1_domain_1_dr1_gwid_array,       // GwidDataArray
    pat_dr1122_1_domain_1_dr1_pselid_array,     // PSelDataArray
    pat_dr1122_1_domain_1_dr1_dirid_array       // DirDataArray
};

static PatternPerDataRatio_t pat_dr1122_1_domain_1_dr2_data = {
    2,                                          // DataRatio
    4,                                          // NumGwidIds
    5,                                          // NumPSelIds
    5,                                          // NumDirIds
    1,                                          // NumDataRatioBlocks
    pat_dr1122_1_domain_1_dr2_gwid_array,       // GwidDataArray
    pat_dr1122_1_domain_1_dr2_pselid_array,     // PSelDataArray
    pat_dr1122_1_domain_1_dr2_dirid_array       // DirDataArray
};

static PatternPerDataRatio_t* pat_dr1122_1_domain_1_drarray[] = {
    &pat_dr1122_1_domain_1_dr1_data,
    &pat_dr1122_1_domain_1_dr2_data
};

static PatternDomainData_t pat_dr1122_1_domain_1_data = {
    0,                                          // DomainId
    91,                                         // NumVecs
    1,                                          // NumDomainBlocks
    7,                                          // NumLtoGGwidIds
    4,                                          // NumLtoGDomainGwidIds
    14,                                         // NumLtoGPSelIds
    9,                                          // NumLtoGDomainPSelIds
    8,                                          // NumLtoGDirIds
    5,                                          // NumLtoGDomainDirIds
    2,                                          // NumDataRatio
    pat_dr1122_1_domain_1_drarray,              // DataRatioDataArray
    4,                                          // NumDomainGwidIds
    pat_dr1122_1_domain_1_domain_gwid_array,    // DomainGwidDataArray
    9,                                          // NumDomainPSelIds
    pat_dr1122_1_domain_1_domain_pselid_array,  // DomainPSelDataArray
    5,                                          // NumDomainDirIds
    pat_dr1122_1_domain_1_domain_dirid_array    // DomainDirDataArray
};

static PatternDomainData_t* pat_dr1122_1_domain_data_array[] = { &pat_dr1122_1_domain_1_data };

// ---------------------------------------------------------------------------

static PatternPerDataRatio_t pat_dr1122_2_domain_1_dr1_data = {
    1,                                          // DataRatio
    3,                                          // NumGwidIds
    0,                                          // NumPSelIds
    0,                                          // NumDirIds
    1,                                          // NumDataRatioBlocks
    pat_dr1122_1_domain_1_dr1_gwid_array,       // GwidDataArray
    NULL,                                       // PSelDataArray
    NULL                                        // DirDataArray
};

static PatternPerDataRatio_t pat_dr1122_2_domain_1_dr2_data = {
    2,                                          // DataRatio
    4,                                          // NumGwidIds
    0,                                          // NumPSelIds
    0,                                          // NumDirIds
    1,                                          // NumDataRatioBlocks
    pat_dr1122_1_domain_1_dr2_gwid_array,       // GwidDataArray
    NULL,                                       // PSelDataArray
    NULL                                        // DirDataArray
};

static PatternPerDataRatio_t* pat_dr1122_2_domain_1_drarray[] = {
    &pat_dr1122_2_domain_1_dr1_data,
    &pat_dr1122_2_domain_1_dr2_data
};

static PatternDomainData_t pat_dr1122_2_domain_1_data = {
    0,                                          // DomainId
    91,                                         // NumVecs
    1,                                          // NumDomainBlocks
    7,                                          // NumLtoGGwidIds
    4,                                          // NumLtoGDomainGwidIds
    0,                                          // NumLtoGPSelIds
    0,                                          // NumLtoGDomainPSelIds
    0,                                          // NumLtoGDirIds
    0,                                          // NumLtoGDomainDirIds
    2,                                          // NumDataRatio
    pat_dr1122_2_domain_1_drarray,              // DataRatioDataArray
    4,                                          // NumDomainGwidIds
    pat_dr1122_1_domain_1_domain_gwid_array,    // DomainGwidDataArray
    0,                                          // NumDomainPSelIds
    NULL,                                       // DomainPSelDataArray
    0,                                          // NumDomainDirIds
    NULL                                        // DomainDirDataArray
};

static PatternDomainData_t* pat_dr1122_2_domain_data_array[] = { &pat_dr1122_2_domain_1_data };

// ---------------------------------------------------------------------------

static PatternPerDataRatio_t pat_dr1122_3_domain_1_dr1_data = {
    1,                                          // DataRatio
    0,                                          // NumGwidIds
    9,                                          // NumPSelIds
    0,                                          // NumDirIds
    1,                                          // NumDataRatioBlocks
    NULL,                                       // GwidDataArray
    pat_dr1122_1_domain_1_dr1_pselid_array,     // PSelDataArray
    NULL                                        // DirDataArray
};

static PatternPerDataRatio_t pat_dr1122_3_domain_1_dr2_data = {
    2,                                          // DataRatio
    0,                                          // NumGwidIds
    5,                                          // NumPSelIds
    0,                                          // NumDirIds
    1,                                          // NumDataRatioBlocks
    NULL,                                       // GwidDataArray
    pat_dr1122_1_domain_1_dr2_pselid_array,     // PSelDataArray
    NULL                                        // DirDataArray
};

static PatternPerDataRatio_t* pat_dr1122_3_domain_1_drarray[] = {
    &pat_dr1122_3_domain_1_dr1_data,
    &pat_dr1122_3_domain_1_dr2_data
};

static PatternDomainData_t pat_dr1122_3_domain_1_data = {
    0,                                          // DomainId
    91,                                         // NumVecs
    1,                                          // NumDomainBlocks
    0,                                          // NumLtoGGwidIds
    0,                                          // NumLtoGDomainGwidIds
    14,                                         // NumLtoGPSelIds
    9,                                          // NumLtoGDomainPSelIds
    0,                                          // NumLtoGDirIds
    0,                                          // NumLtoGDomainDirIds
    2,                                          // NumDataRatio
    pat_dr1122_3_domain_1_drarray,              // DataRatioDataArray
    0,                                          // NumDomainGwidIds
    NULL,                                       // DomainGwidDataArray
    9,                                          // NumDomainPSelIds
    pat_dr1122_1_domain_1_domain_pselid_array,  // DomainPSelDataArray
    0,                                          // NumDomainDirIds
    NULL                                        // DomainDirDataArray
};

static PatternDomainData_t* pat_dr1122_3_domain_data_array[] = { &pat_dr1122_3_domain_1_data };

// ---------------------------------------------------------------------------

static PatternPerDataRatio_t pat_dr1122_4_domain_1_dr1_data = {
    1,                                          // DataRatio
    0,                                          // NumGwidIds
    0,                                          // NumPSelIds
    3,                                          // NumDirIds
    1,                                          // NumDataRatioBlocks
    NULL,                                       // GwidDataArray
    NULL,                                       // PSelDataArray
    pat_dr1122_1_domain_1_dr1_dirid_array       // DirDataArray
};

static PatternPerDataRatio_t pat_dr1122_4_domain_1_dr2_data = {
    2,                                          // DataRatio
    0,                                          // NumGwidIds
    0,                                          // NumPSelIds
    5,                                          // NumDirIds
    1,                                          // NumDataRatioBlocks
    NULL,                                       // GwidDataArray
    NULL,                                       // PSelDataArray
    pat_dr1122_1_domain_1_dr2_dirid_array       // DirDataArray
};

static PatternPerDataRatio_t* pat_dr1122_4_domain_1_drarray[] = {
    &pat_dr1122_4_domain_1_dr1_data,
    &pat_dr1122_4_domain_1_dr2_data
};

static PatternDomainData_t pat_dr1122_4_domain_1_data = {
    0,                                          // DomainId
    91,                                         // NumVecs
    1,                                          // NumDomainBlocks
    0,                                          // NumLtoGGwidIds
    0,                                          // NumLtoGDomainGwidIds
    0,                                          // NumLtoGPSelIds
    0,                                          // NumLtoGDomainPSelIds
    8,                                          // NumLtoGDirIds
    5,                                          // NumLtoGDomainDirIds
    2,                                          // NumDataRatio
    pat_dr1122_4_domain_1_drarray,              // DataRatioDataArray
    0,                                          // NumDomainGwidIds
    NULL,                                       // DomainGwidDataArray
    0,                                          // NumDomainPSelIds
    NULL,                                       // DomainPSelDataArray
    5,                                          // NumDomainDirIds
    pat_dr1122_1_domain_1_domain_dirid_array    // DomainDirDataArray
};

static PatternDomainData_t* pat_dr1122_4_domain_data_array[] = { &pat_dr1122_4_domain_1_data };

// ---------------------------------------------------------------------------

static PatternPerDataRatio_t pat_dr1122_5_domain_1_dr1_data = {
    1,                                          // DataRatio
    0,                                          // NumGwidIds
    0,                                          // NumPSelIds
    0,                                          // NumDirIds
    1,                                          // NumDataRatioBlocks
    NULL,                                       // GwidDataArray
    NULL,                                       // PSelDataArray
    NULL                                        // DirDataArray
};

static PatternPerDataRatio_t pat_dr1122_5_domain_1_dr2_data = {
    2,                                          // DataRatio
    0,                                          // NumGwidIds
    0,                                          // NumPSelIds
    0,                                          // NumDirIds
    1,                                          // NumDataRatioBlocks
    NULL,                                       // GwidDataArray
    NULL,                                       // PSelDataArray
    NULL                                        // DirDataArray
};

static PatternPerDataRatio_t* pat_dr1122_5_domain_1_drarray[] = {
    &pat_dr1122_5_domain_1_dr1_data,
    &pat_dr1122_5_domain_1_dr2_data
};

static PatternDomainData_t pat_dr1122_5_domain_1_data = {
    0,                                          // DomainId
    91,                                         // NumVecs
    1,                                          // NumDomainBlocks
    0,                                          // NumLtoGGwidIds
    0,                                          // NumLtoGDomainGwidIds
    0,                                          // NumLtoGPSelIds
    0,                                          // NumLtoGDomainPSelIds
    0,                                          // NumLtoGDirIds
    0,                                          // NumLtoGDomainDirIds
    2,                                          // NumDataRatio
    pat_dr1122_5_domain_1_drarray,              // DataRatioDataArray
    0,                                          // NumDomainGwidIds
    NULL,                                       // DomainGwidDataArray
    0,                                          // NumDomainPSelIds
    NULL,                                       // DomainPSelDataArray
    0,                                          // NumDomainDirIds
    NULL                                        // DomainDirDataArray
};

static PatternDomainData_t* pat_dr1122_5_domain_data_array[] = { &pat_dr1122_5_domain_1_data };

// ---------------------------------------------------------------------------

// Pat_DR2211_1 Gwid vector data (Data Ratio = 1)
static unsigned int pat_dr2211_1_first_gwid_dr1_vec_blk0[] = { 2, 0, 0, 0, 0, 2, 2, 4, 5, 6 };
static unsigned int pat_dr2211_1__last_gwid_dr1_vec_blk0[] = { 2, 0, 0, 0, 0, 0, 0, 2, 0, 0 };
static PatternPerBlockData_t pat_dr2211_1_domain_1_dr1_gwid_blk0 = { pat_dr2211_1_first_gwid_dr1_vec_blk0, pat_dr2211_1__last_gwid_dr1_vec_blk0 };
static unsigned int pat_dr2211_1_first_gwid_dr1_vec_blk1[] = { 0, 2, 0, 0, 0, 0, 0, 0, 2, 0 };
static unsigned int pat_dr2211_1__last_gwid_dr1_vec_blk1[] = { 0, 0, 0, 0, 0, 0, 0, 0, 2, 2 };
static PatternPerBlockData_t pat_dr2211_1_domain_1_dr1_gwid_blk1 = { pat_dr2211_1_first_gwid_dr1_vec_blk1, pat_dr2211_1__last_gwid_dr1_vec_blk1 };
static unsigned int pat_dr2211_1_first_gwid_dr1_vec_blk2[] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
static unsigned int pat_dr2211_1__last_gwid_dr1_vec_blk2[] = { 2, 2, 0, 0, 0, 0, 0, 0, 2, 2 };
static PatternPerBlockData_t pat_dr2211_1_domain_1_dr1_gwid_blk2 = { pat_dr2211_1_first_gwid_dr1_vec_blk2, pat_dr2211_1__last_gwid_dr1_vec_blk2 };
static unsigned int pat_dr2211_1_first_gwid_dr1_vec_blk3[] = { 0, 2, 2, 2, 0, 2, 2, 0, 0, 0 };
static unsigned int pat_dr2211_1__last_gwid_dr1_vec_blk3[] = { 0, 0, 0, 0, 2, 0, 0, 0, 2, 2 };
static PatternPerBlockData_t pat_dr2211_1_domain_1_dr1_gwid_blk3 = { pat_dr2211_1_first_gwid_dr1_vec_blk3, pat_dr2211_1__last_gwid_dr1_vec_blk3 };
static PatternPerBlockData_t *pat_dr2211_1_domain_1_dr1_gwid_array[] = {
    &pat_dr2211_1_domain_1_dr1_gwid_blk0,
    &pat_dr2211_1_domain_1_dr1_gwid_blk1,
    &pat_dr2211_1_domain_1_dr1_gwid_blk2,
    &pat_dr2211_1_domain_1_dr1_gwid_blk3
};

// Pat_DR2211_1 Gwid vector data (Data Ratio = 2)
static unsigned int pat_dr2211_1_first_gwid_dr2_vec_blk0[] = { 3, 3, 1, 1, 1, 1, 1, 1, 1, 1 };
static unsigned int pat_dr2211_1__last_gwid_dr2_vec_blk0[] = { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 };
static PatternPerBlockData_t pat_dr2211_1_domain_1_dr2_gwid_blk0 = { pat_dr2211_1_first_gwid_dr2_vec_blk0, pat_dr2211_1__last_gwid_dr2_vec_blk0 };
static unsigned int pat_dr2211_1_first_gwid_dr2_vec_blk1[] = { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 };
static unsigned int pat_dr2211_1__last_gwid_dr2_vec_blk1[] = { 1, 1, 1, 1, 3, 3, 1, 1, 1, 1 };
static PatternPerBlockData_t pat_dr2211_1_domain_1_dr2_gwid_blk1 = { pat_dr2211_1_first_gwid_dr2_vec_blk1, pat_dr2211_1__last_gwid_dr2_vec_blk1 };
static unsigned int pat_dr2211_1_first_gwid_dr2_vec_blk2[] = { 1, 1, 3, 3, 1, 1, 1, 1, 1, 1 };
static unsigned int pat_dr2211_1__last_gwid_dr2_vec_blk2[] = { 1, 1, 1, 1, 1, 1, 3, 3, 1, 1 };
static PatternPerBlockData_t pat_dr2211_1_domain_1_dr2_gwid_blk2 = { pat_dr2211_1_first_gwid_dr2_vec_blk2, pat_dr2211_1__last_gwid_dr2_vec_blk2 };
static unsigned int pat_dr2211_1_first_gwid_dr2_vec_blk3[] = { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 };
static unsigned int pat_dr2211_1__last_gwid_dr2_vec_blk3[] = { 1, 1, 1, 1, 1, 1, 3, 3, 3, 3 };
static PatternPerBlockData_t pat_dr2211_1_domain_1_dr2_gwid_blk3 = { pat_dr2211_1_first_gwid_dr2_vec_blk3, pat_dr2211_1__last_gwid_dr2_vec_blk3 };
static unsigned int pat_dr2211_1_first_gwid_dr2_vec_blk4[] = { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 };
static unsigned int pat_dr2211_1__last_gwid_dr2_vec_blk4[] = { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 };
static PatternPerBlockData_t pat_dr2211_1_domain_1_dr2_gwid_blk4 = { pat_dr2211_1_first_gwid_dr2_vec_blk4, pat_dr2211_1__last_gwid_dr2_vec_blk4 };
static unsigned int pat_dr2211_1_first_gwid_dr2_vec_blk5[] = { 1, 1, 3, 3, 1, 1, 1, 1, 1, 1 };
static unsigned int pat_dr2211_1__last_gwid_dr2_vec_blk5[] = { 1, 1, 1, 1, 1, 1, 3, 3, 3, 3 };
static PatternPerBlockData_t pat_dr2211_1_domain_1_dr2_gwid_blk5 = { pat_dr2211_1_first_gwid_dr2_vec_blk5, pat_dr2211_1__last_gwid_dr2_vec_blk5 };
static unsigned int pat_dr2211_1_first_gwid_dr2_vec_blk6[] = { 1, 1, 3, 3, 3, 3, 3, 3, 1, 1 };
static unsigned int pat_dr2211_1__last_gwid_dr2_vec_blk6[] = { 1, 1, 1, 1, 1, 1, 3, 3, 3, 3 };
static PatternPerBlockData_t pat_dr2211_1_domain_1_dr2_gwid_blk6 = { pat_dr2211_1_first_gwid_dr2_vec_blk6, pat_dr2211_1__last_gwid_dr2_vec_blk6 };
static PatternPerBlockData_t *pat_dr2211_1_domain_1_dr2_gwid_array[] = {
    &pat_dr2211_1_domain_1_dr2_gwid_blk0,
    &pat_dr2211_1_domain_1_dr2_gwid_blk1,
    &pat_dr2211_1_domain_1_dr2_gwid_blk2,
    &pat_dr2211_1_domain_1_dr2_gwid_blk3,
    &pat_dr2211_1_domain_1_dr2_gwid_blk4,
    &pat_dr2211_1_domain_1_dr2_gwid_blk5,
    &pat_dr2211_1_domain_1_dr2_gwid_blk6
};

// Pat_DR2211_1 PSelId vector data (Data Ratio = 1)
static unsigned int pat_dr2211_1_first_pselid_dr1_vec_blk0[] = { 0, 0, 0, 0, 0, 6, 7, 0, 0, 0 };
static unsigned int pat_dr2211_1__last_pselid_dr1_vec_blk0[] = { 0, 0, 0, 0, 0, 0, 0, 6, 0, 0 };
static PatternPerBlockData_t pat_dr2211_1_domain_1_dr1_pselid_blk0 = { pat_dr2211_1_first_pselid_dr1_vec_blk0, pat_dr2211_1__last_pselid_dr1_vec_blk0 };
static unsigned int pat_dr2211_1_first_pselid_dr1_vec_blk1[] = { 0, 6, 0, 0, 0, 0, 0, 0, 6, 0 };
static unsigned int pat_dr2211_1__last_pselid_dr1_vec_blk1[] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 6 };
static PatternPerBlockData_t pat_dr2211_1_domain_1_dr1_pselid_blk1 = { pat_dr2211_1_first_pselid_dr1_vec_blk1, pat_dr2211_1__last_pselid_dr1_vec_blk1 };
static unsigned int pat_dr2211_1_first_pselid_dr1_vec_blk2[] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
static unsigned int pat_dr2211_1__last_pselid_dr1_vec_blk2[] = { 6, 7, 0, 0, 0, 0, 0, 0, 6, 7 };
static PatternPerBlockData_t pat_dr2211_1_domain_1_dr1_pselid_blk2 = { pat_dr2211_1_first_pselid_dr1_vec_blk2, pat_dr2211_1__last_pselid_dr1_vec_blk2 };
static unsigned int pat_dr2211_1_first_pselid_dr1_vec_blk3[] = { 0, 0, 6, 7, 0, 6, 7, 0, 0, 0 };
static unsigned int pat_dr2211_1__last_pselid_dr1_vec_blk3[] = { 9, 8, 0, 0, 0, 6, 6, 0, 0, 0 };
static PatternPerBlockData_t pat_dr2211_1_domain_1_dr1_pselid_blk3 = { pat_dr2211_1_first_pselid_dr1_vec_blk3, pat_dr2211_1__last_pselid_dr1_vec_blk3 };
static PatternPerBlockData_t *pat_dr2211_1_domain_1_dr1_pselid_array[] = {
    &pat_dr2211_1_domain_1_dr1_pselid_blk0,
    &pat_dr2211_1_domain_1_dr1_pselid_blk1,
    &pat_dr2211_1_domain_1_dr1_pselid_blk2,
    &pat_dr2211_1_domain_1_dr1_pselid_blk3
};

// Pat_DR2211_1 PSelId vector data (Data Ratio = 2)
static unsigned int pat_dr2211_1_first_pselid_dr2_vec_blk0[] = { 1, 1, 2, 3, 4, 2, 5, 5, 1, 1 };
static unsigned int pat_dr2211_1__last_pselid_dr2_vec_blk0[] = { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 };
static PatternPerBlockData_t pat_dr2211_1_domain_1_dr2_pselid_blk0 = { pat_dr2211_1_first_pselid_dr2_vec_blk0, pat_dr2211_1__last_pselid_dr2_vec_blk0 };
static unsigned int pat_dr2211_1_first_pselid_dr2_vec_blk1[] = { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 };
static unsigned int pat_dr2211_1__last_pselid_dr2_vec_blk1[] = { 1, 1, 1, 1, 1, 1, 2, 3, 4, 2 };
static PatternPerBlockData_t pat_dr2211_1_domain_1_dr2_pselid_blk1 = { pat_dr2211_1_first_pselid_dr2_vec_blk1, pat_dr2211_1__last_pselid_dr2_vec_blk1 };
static unsigned int pat_dr2211_1_first_pselid_dr2_vec_blk2[] = { 5, 5, 1, 1, 1, 1, 1, 1, 1, 1 };
static unsigned int pat_dr2211_1__last_pselid_dr2_vec_blk2[] = { 1, 1, 1, 1, 1, 1, 1, 1, 2, 1 };
static PatternPerBlockData_t pat_dr2211_1_domain_1_dr2_pselid_blk2 = { pat_dr2211_1_first_pselid_dr2_vec_blk2, pat_dr2211_1__last_pselid_dr2_vec_blk2 };
static unsigned int pat_dr2211_1_first_pselid_dr2_vec_blk3[] = { 1, 2,11, 1, 1,11,14, 1, 1,14 };
static unsigned int pat_dr2211_1__last_pselid_dr2_vec_blk3[] = { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 };
static PatternPerBlockData_t pat_dr2211_1_domain_1_dr2_pselid_blk3 = { pat_dr2211_1_first_pselid_dr2_vec_blk3, pat_dr2211_1__last_pselid_dr2_vec_blk3 };
static unsigned int pat_dr2211_1_first_pselid_dr2_vec_blk4[] = { 1, 1, 2, 3, 4, 2, 1, 1, 1, 1 };
static unsigned int pat_dr2211_1__last_pselid_dr2_vec_blk4[] = { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 };
static PatternPerBlockData_t pat_dr2211_1_domain_1_dr2_pselid_blk4 = { pat_dr2211_1_first_pselid_dr2_vec_blk4, pat_dr2211_1__last_pselid_dr2_vec_blk4 };
static unsigned int pat_dr2211_1_first_pselid_dr2_vec_blk5[] = { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 };
static unsigned int pat_dr2211_1__last_pselid_dr2_vec_blk5[] = { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 };
static PatternPerBlockData_t pat_dr2211_1_domain_1_dr2_pselid_blk5 = { pat_dr2211_1_first_pselid_dr2_vec_blk5, pat_dr2211_1__last_pselid_dr2_vec_blk5 };
static unsigned int pat_dr2211_1_first_pselid_dr2_vec_blk6[] = { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 };
static unsigned int pat_dr2211_1__last_pselid_dr2_vec_blk6[] = { 1, 1, 5, 5, 1, 1, 1, 1, 1, 1 };
static PatternPerBlockData_t pat_dr2211_1_domain_1_dr2_pselid_blk6 = { pat_dr2211_1_first_pselid_dr2_vec_blk6, pat_dr2211_1__last_pselid_dr2_vec_blk6 };
static PatternPerBlockData_t *pat_dr2211_1_domain_1_dr2_pselid_array[] = {
    &pat_dr2211_1_domain_1_dr2_pselid_blk0,
    &pat_dr2211_1_domain_1_dr2_pselid_blk1,
    &pat_dr2211_1_domain_1_dr2_pselid_blk2,
    &pat_dr2211_1_domain_1_dr2_pselid_blk3,
    &pat_dr2211_1_domain_1_dr2_pselid_blk4,
    &pat_dr2211_1_domain_1_dr2_pselid_blk5,
    &pat_dr2211_1_domain_1_dr2_pselid_blk6
};

// Pat_DR2211_1 DirId vector data (Data Ratio = 1)
static unsigned int pat_dr2211_1_first_dirid_dr1_vec_blk0[] = { 0, 2, 2, 4, 4, 5, 6, 4, 4, 4 };
static unsigned int pat_dr2211_1__last_dirid_dr1_vec_blk0[] = { 0, 4, 4, 4, 4, 4, 4, 5, 2, 2 };
static PatternPerBlockData_t pat_dr2211_1_domain_1_dr1_dirid_blk0 = { pat_dr2211_1_first_dirid_dr1_vec_blk0, pat_dr2211_1__last_dirid_dr1_vec_blk0 };
static unsigned int pat_dr2211_1_first_dirid_dr1_vec_blk1[] = { 4, 5, 4, 4, 4, 2, 2, 4, 5, 4 };
static unsigned int pat_dr2211_1__last_dirid_dr1_vec_blk1[] = { 4, 4, 4, 4, 4, 4, 4, 4, 0, 5 };
static PatternPerBlockData_t pat_dr2211_1_domain_1_dr1_dirid_blk1 = { pat_dr2211_1_first_dirid_dr1_vec_blk1, pat_dr2211_1__last_dirid_dr1_vec_blk1 };
static unsigned int pat_dr2211_1_first_dirid_dr1_vec_blk2[] = { 2, 2, 2, 2, 2, 2, 2, 2, 2, 2 };
static unsigned int pat_dr2211_1__last_dirid_dr1_vec_blk2[] = { 5, 6, 4, 4, 4, 4, 4, 4, 5, 6 };
static PatternPerBlockData_t pat_dr2211_1_domain_1_dr1_dirid_blk2 = { pat_dr2211_1_first_dirid_dr1_vec_blk2, pat_dr2211_1__last_dirid_dr1_vec_blk2 };
static unsigned int pat_dr2211_1_first_dirid_dr1_vec_blk3[] = { 4, 0, 5, 6, 4, 5, 6, 4, 4, 4 };
static unsigned int pat_dr2211_1__last_dirid_dr1_vec_blk3[] = { 2, 2, 4, 4, 0, 9, 9, 4, 0, 0 };
static PatternPerBlockData_t pat_dr2211_1_domain_1_dr1_dirid_blk3 = { pat_dr2211_1_first_dirid_dr1_vec_blk3, pat_dr2211_1__last_dirid_dr1_vec_blk3 };
static PatternPerBlockData_t *pat_dr2211_1_domain_1_dr1_dirid_array[] = {
    &pat_dr2211_1_domain_1_dr1_dirid_blk0,
    &pat_dr2211_1_domain_1_dr1_dirid_blk1,
    &pat_dr2211_1_domain_1_dr1_dirid_blk2,
    &pat_dr2211_1_domain_1_dr1_dirid_blk3
};

// Pat_DR2211_1 DirId vector data (Data Ratio = 2)
static unsigned int pat_dr2211_1_first_dirid_dr2_vec_blk0[] = { 1, 1, 3, 3, 3, 3, 3, 3, 3, 3 };
static unsigned int pat_dr2211_1__last_dirid_dr2_vec_blk0[] = { 3, 3, 3, 3, 3, 3, 3, 3, 3, 3 };
static PatternPerBlockData_t pat_dr2211_1_domain_1_dr2_dirid_blk0 = { pat_dr2211_1_first_dirid_dr2_vec_blk0, pat_dr2211_1__last_dirid_dr2_vec_blk0 };
static unsigned int pat_dr2211_1_first_dirid_dr2_vec_blk1[] = { 3, 3, 3, 3, 3, 3, 3, 3, 3, 3 };
static unsigned int pat_dr2211_1__last_dirid_dr2_vec_blk1[] = { 3, 3, 3, 3, 1, 1, 3, 3, 3, 3 };
static PatternPerBlockData_t pat_dr2211_1_domain_1_dr2_dirid_blk1 = { pat_dr2211_1_first_dirid_dr2_vec_blk1, pat_dr2211_1__last_dirid_dr2_vec_blk1 };
static unsigned int pat_dr2211_1_first_dirid_dr2_vec_blk2[] = { 3, 3, 1, 1, 3, 3, 3, 3, 3, 3 };
static unsigned int pat_dr2211_1__last_dirid_dr2_vec_blk2[] = { 3, 3, 3, 3, 3, 3, 1, 1, 3, 3 };
static PatternPerBlockData_t pat_dr2211_1_domain_1_dr2_dirid_blk2 = { pat_dr2211_1_first_dirid_dr2_vec_blk2, pat_dr2211_1__last_dirid_dr2_vec_blk2 };
static unsigned int pat_dr2211_1_first_dirid_dr2_vec_blk3[] = { 3, 3, 3, 3, 3, 3, 3, 3, 3, 3 };
static unsigned int pat_dr2211_1__last_dirid_dr2_vec_blk3[] = { 3, 3, 3, 3, 3, 3, 1, 1, 1, 1 };
static PatternPerBlockData_t pat_dr2211_1_domain_1_dr2_dirid_blk3 = { pat_dr2211_1_first_dirid_dr2_vec_blk3, pat_dr2211_1__last_dirid_dr2_vec_blk3 };
static unsigned int pat_dr2211_1_first_dirid_dr2_vec_blk4[] = { 3, 3, 3, 3, 3, 3, 3, 3, 3, 3 };
static unsigned int pat_dr2211_1__last_dirid_dr2_vec_blk4[] = { 3, 3, 3, 3, 3, 3, 3, 3, 3, 3 };
static PatternPerBlockData_t pat_dr2211_1_domain_1_dr2_dirid_blk4 = { pat_dr2211_1_first_dirid_dr2_vec_blk4, pat_dr2211_1__last_dirid_dr2_vec_blk4 };
static unsigned int pat_dr2211_1_first_dirid_dr2_vec_blk5[] = { 3, 3, 1, 1, 3, 3, 3, 3, 3, 3 };
static unsigned int pat_dr2211_1__last_dirid_dr2_vec_blk5[] = { 3, 3, 3, 3, 3, 3, 1, 1, 1, 1 };
static PatternPerBlockData_t pat_dr2211_1_domain_1_dr2_dirid_blk5 = { pat_dr2211_1_first_dirid_dr2_vec_blk5, pat_dr2211_1__last_dirid_dr2_vec_blk5 };
static unsigned int pat_dr2211_1_first_dirid_dr2_vec_blk6[] = { 3, 3, 1, 1, 1, 1, 1, 1, 3, 3 };
static unsigned int pat_dr2211_1__last_dirid_dr2_vec_blk6[] = { 3, 3, 3, 3, 3, 3, 1, 1, 1, 1 };
static PatternPerBlockData_t pat_dr2211_1_domain_1_dr2_dirid_blk6 = { pat_dr2211_1_first_dirid_dr2_vec_blk6, pat_dr2211_1__last_dirid_dr2_vec_blk6 };
static PatternPerBlockData_t *pat_dr2211_1_domain_1_dr2_dirid_array[] = {
    &pat_dr2211_1_domain_1_dr2_dirid_blk0,
    &pat_dr2211_1_domain_1_dr2_dirid_blk1,
    &pat_dr2211_1_domain_1_dr2_dirid_blk2,
    &pat_dr2211_1_domain_1_dr2_dirid_blk3,
    &pat_dr2211_1_domain_1_dr2_dirid_blk4,
    &pat_dr2211_1_domain_1_dr2_dirid_blk5,
    &pat_dr2211_1_domain_1_dr2_dirid_blk6
};

// Pat_DR2211_1 DomainGwid vector data (Domain = 0)
static unsigned int pat_dr2211_1_first_domain_gwid_vec_blk0[] = { 1, 0, 0, 0, 0, 1, 1, 2, 3, 4 };
static unsigned int pat_dr2211_1__last_domain_gwid_vec_blk0[] = { 1, 0, 0, 0, 0, 0, 0, 1, 0, 0 };
static PatternPerBlockData_t pat_dr2211_1_domain_1_domain_gwid_blk0 = { pat_dr2211_1_first_domain_gwid_vec_blk0, pat_dr2211_1__last_domain_gwid_vec_blk0 };
static unsigned int pat_dr2211_1_first_domain_gwid_vec_blk1[] = { 0, 1, 0, 0, 0, 0, 0, 0, 1, 0 };
static unsigned int pat_dr2211_1__last_domain_gwid_vec_blk1[] = { 0, 0, 0, 0, 0, 0, 0, 0, 1, 1 };
static PatternPerBlockData_t pat_dr2211_1_domain_1_domain_gwid_blk1 = { pat_dr2211_1_first_domain_gwid_vec_blk1, pat_dr2211_1__last_domain_gwid_vec_blk1 };
static unsigned int pat_dr2211_1_first_domain_gwid_vec_blk2[] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
static unsigned int pat_dr2211_1__last_domain_gwid_vec_blk2[] = { 1, 1, 0, 0, 0, 0, 0, 0, 1, 1 };
static PatternPerBlockData_t pat_dr2211_1_domain_1_domain_gwid_blk2 = { pat_dr2211_1_first_domain_gwid_vec_blk2, pat_dr2211_1__last_domain_gwid_vec_blk2 };
static unsigned int pat_dr2211_1_first_domain_gwid_vec_blk3[] = { 0, 1, 1, 1, 0, 1, 1, 0, 0, 0 };
static unsigned int pat_dr2211_1__last_domain_gwid_vec_blk3[] = { 0, 0, 0, 0, 1, 0, 0, 0, 1, 1 };
static PatternPerBlockData_t pat_dr2211_1_domain_1_domain_gwid_blk3 = { pat_dr2211_1_first_domain_gwid_vec_blk3, pat_dr2211_1__last_domain_gwid_vec_blk3 };
static PatternPerBlockData_t *pat_dr2211_1_domain_1_domain_gwid_array[] = {
    &pat_dr2211_1_domain_1_domain_gwid_blk0,
    &pat_dr2211_1_domain_1_domain_gwid_blk1,
    &pat_dr2211_1_domain_1_domain_gwid_blk2,
    &pat_dr2211_1_domain_1_domain_gwid_blk3
};

// Pat_DR2211_1 DomainPSelId vector data (Domain = 0)
static unsigned int pat_dr2211_1_first_domain_pselid_vec_blk0[] = { 0, 1, 2, 3, 0, 4, 5, 0, 0, 0 };
static unsigned int pat_dr2211_1__last_domain_pselid_vec_blk0[] = { 0, 0, 0, 0, 0, 0, 0, 4, 1, 2 };
static PatternPerBlockData_t pat_dr2211_1_domain_1_domain_pselid_blk0 = { pat_dr2211_1_first_domain_pselid_vec_blk0, pat_dr2211_1__last_domain_pselid_vec_blk0 };
static unsigned int pat_dr2211_1_first_domain_pselid_vec_blk1[] = { 3, 4, 0, 0, 0, 1, 2, 3, 4, 0 };
static unsigned int pat_dr2211_1__last_domain_pselid_vec_blk1[] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 4 };
static PatternPerBlockData_t pat_dr2211_1_domain_1_domain_pselid_blk1 = { pat_dr2211_1_first_domain_pselid_vec_blk1, pat_dr2211_1__last_domain_pselid_vec_blk1 };
static unsigned int pat_dr2211_1_first_domain_pselid_vec_blk2[] = { 0, 1, 2, 0, 0, 0, 0, 0, 0, 0 };
static unsigned int pat_dr2211_1__last_domain_pselid_vec_blk2[] = { 4, 5, 0, 0, 0, 0, 0, 0, 4, 5 };
static PatternPerBlockData_t pat_dr2211_1_domain_1_domain_pselid_blk2 = { pat_dr2211_1_first_domain_pselid_vec_blk2, pat_dr2211_1__last_domain_pselid_vec_blk2 };
static unsigned int pat_dr2211_1_first_domain_pselid_vec_blk3[] = { 0, 0, 4, 5, 0, 4, 5, 0, 0, 0 };
static unsigned int pat_dr2211_1__last_domain_pselid_vec_blk3[] = {15,14, 3, 3, 0, 4,18, 0, 0, 0 };
static PatternPerBlockData_t pat_dr2211_1_domain_1_domain_pselid_blk3 = { pat_dr2211_1_first_domain_pselid_vec_blk3, pat_dr2211_1__last_domain_pselid_vec_blk3 };
static PatternPerBlockData_t *pat_dr2211_1_domain_1_domain_pselid_array[] = {
    &pat_dr2211_1_domain_1_domain_pselid_blk0,
    &pat_dr2211_1_domain_1_domain_pselid_blk1,
    &pat_dr2211_1_domain_1_domain_pselid_blk2,
    &pat_dr2211_1_domain_1_domain_pselid_blk3
};

// Pat_DR2211_1 DomainDirId vector data (Domain = 0)
static unsigned int pat_dr2211_1_first_domain_dirid_vec_blk0[] = { 0, 1, 1, 2, 2, 3, 4, 2, 2, 2 };
static unsigned int pat_dr2211_1__last_domain_dirid_vec_blk0[] = { 0, 2, 2, 2, 2, 2, 2, 3, 1, 1 };
static PatternPerBlockData_t pat_dr2211_1_domain_1_domain_dirid_blk0 = { pat_dr2211_1_first_domain_dirid_vec_blk0, pat_dr2211_1__last_domain_dirid_vec_blk0 };
static unsigned int pat_dr2211_1_first_domain_dirid_vec_blk1[] = { 2, 3, 2, 2, 2, 1, 1, 2, 3, 2 };
static unsigned int pat_dr2211_1__last_domain_dirid_vec_blk1[] = { 2, 2, 2, 2, 2, 2, 2, 2, 0, 3 };
static PatternPerBlockData_t pat_dr2211_1_domain_1_domain_dirid_blk1 = { pat_dr2211_1_first_domain_dirid_vec_blk1, pat_dr2211_1__last_domain_dirid_vec_blk1 };
static unsigned int pat_dr2211_1_first_domain_dirid_vec_blk2[] = { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 };
static unsigned int pat_dr2211_1__last_domain_dirid_vec_blk2[] = { 3, 4, 2, 2, 2, 2, 2, 2, 3, 4 };
static PatternPerBlockData_t pat_dr2211_1_domain_1_domain_dirid_blk2 = { pat_dr2211_1_first_domain_dirid_vec_blk2, pat_dr2211_1__last_domain_dirid_vec_blk2 };
static unsigned int pat_dr2211_1_first_domain_dirid_vec_blk3[] = { 2, 0, 3, 4, 2, 3, 4, 2, 2, 2 };
static unsigned int pat_dr2211_1__last_domain_dirid_vec_blk3[] = { 5, 5, 2, 2, 0, 7, 7, 2, 0, 0 };
static PatternPerBlockData_t pat_dr2211_1_domain_1_domain_dirid_blk3 = { pat_dr2211_1_first_domain_dirid_vec_blk3, pat_dr2211_1__last_domain_dirid_vec_blk3 };
static PatternPerBlockData_t *pat_dr2211_1_domain_1_domain_dirid_array[] = {
    &pat_dr2211_1_domain_1_domain_dirid_blk0,
    &pat_dr2211_1_domain_1_domain_dirid_blk1,
    &pat_dr2211_1_domain_1_domain_dirid_blk2,
    &pat_dr2211_1_domain_1_domain_dirid_blk3
};

static PatternPerDataRatio_t pat_dr2211_1_domain_1_dr1_data = {
    1,                                          // DataRatio
    6,                                          // NumGwidIds
    11,                                         // NumPSelIds
    7,                                          // NumDirIds
    4,                                          // NumDataRatioBlocks
    pat_dr2211_1_domain_1_dr1_gwid_array,       // GwidDataArray
    pat_dr2211_1_domain_1_dr1_pselid_array,     // PSelDataArray
    pat_dr2211_1_domain_1_dr1_dirid_array       // DirDataArray
};

static PatternPerDataRatio_t pat_dr2211_1_domain_1_dr2_data = {
    2,                                          // DataRatio
    2,                                          // NumGwidIds
    8,                                          // NumPSelIds
    3,                                          // NumDirIds
    7,                                          // NumDataRatioBlocks
    pat_dr2211_1_domain_1_dr2_gwid_array,       // GwidDataArray
    pat_dr2211_1_domain_1_dr2_pselid_array,     // PSelDataArray
    pat_dr2211_1_domain_1_dr2_dirid_array       // DirDataArray
};

static PatternPerDataRatio_t* pat_dr2211_1_domain_1_drarray[] = {
    &pat_dr2211_1_domain_1_dr1_data,
    &pat_dr2211_1_domain_1_dr2_data
};

static PatternDomainData_t pat_dr2211_1_domain_1_data = {
    0,                                          // DomainId
    27400,                                      // NumVecs
    4,                                          // NumDomainBlocks
    8,                                          // NumLtoGGwidIds
    6,                                          // NumLtoGDomainGwidIds
    19,                                         // NumLtoGPSelIds
    19,                                         // NumLtoGDomainPSelIds
    10,                                         // NumLtoGDirIds
    8,                                          // NumLtoGDomainDirIds
    2,                                          // NumDataRatio
    pat_dr2211_1_domain_1_drarray,              // DataRatioDataArray
    6,                                          // NumDomainGwidIds
    pat_dr2211_1_domain_1_domain_gwid_array,    // DomainGwidDataArray
    19,                                         // NumDomainPSelIds
    pat_dr2211_1_domain_1_domain_pselid_array,  // DomainPSelDataArray
    8,                                          // NumDomainDirIds
    pat_dr2211_1_domain_1_domain_dirid_array    // DomainDirDataArray
};

static PatternDomainData_t* pat_dr2211_1_domain_data_array[] = { &pat_dr2211_1_domain_1_data };

// ---------------------------------------------------------------------------

// Pat_DR2288_1 Gwid vector data (Data Ratio = 2)
static unsigned int pat_dr2288_1_first_gwid_dr2_vec_blk0[] = { 0, 0, 2, 2, 2, 2, 2, 2, 0, 0 };
static unsigned int pat_dr2288_1__last_gwid_dr2_vec_blk0[] = { 0, 0, 2, 2, 2, 2, 2, 2, 0, 0 };
static PatternPerBlockData_t pat_dr2288_1_domain_1_dr2_gwid_blk0 = { pat_dr2288_1_first_gwid_dr2_vec_blk0, pat_dr2288_1__last_gwid_dr2_vec_blk0 };
static PatternPerBlockData_t *pat_dr2288_1_domain_1_dr2_gwid_array[] = {
    &pat_dr2288_1_domain_1_dr2_gwid_blk0
};

// Pat_DR2288_1 Gwid vector data (Data Ratio = 8)
static unsigned int pat_dr2288_1_first_gwid_dr8_vec_blk0[] = { 1, 1, 1, 1, 1, 1, 1, 1, 3, 3 };
static unsigned int pat_dr2288_1__last_gwid_dr8_vec_blk0[] = { 3, 3, 1, 1, 1, 1, 1, 1, 1, 1 };
static PatternPerBlockData_t pat_dr2288_1_domain_1_dr8_gwid_blk0 = { pat_dr2288_1_first_gwid_dr8_vec_blk0, pat_dr2288_1__last_gwid_dr8_vec_blk0 };
static PatternPerBlockData_t *pat_dr2288_1_domain_1_dr8_gwid_array[] = {
    &pat_dr2288_1_domain_1_dr8_gwid_blk0
};

// Pat_DR2288_1 PSelId vector data (Data Ratio = 2)
static unsigned int pat_dr2288_1_first_pselid_dr2_vec_blk0[] = { 0, 0, 0, 0, 3, 3, 0, 0, 0, 0 };
static unsigned int pat_dr2288_1__last_pselid_dr2_vec_blk0[] = { 0, 0, 0, 0, 3, 3, 0, 0, 0, 0 };
static PatternPerBlockData_t pat_dr2288_1_domain_1_dr2_pselid_blk0 = { pat_dr2288_1_first_pselid_dr2_vec_blk0, pat_dr2288_1__last_pselid_dr2_vec_blk0 };
static PatternPerBlockData_t *pat_dr2288_1_domain_1_dr2_pselid_array[] = {
    &pat_dr2288_1_domain_1_dr2_pselid_blk0
};

// Pat_DR2288_1 PSelId vector data (Data Ratio = 8)
static unsigned int pat_dr2288_1_first_pselid_dr8_vec_blk0[] = { 1, 1, 1, 1, 1, 1, 1, 1, 2, 2 };
static unsigned int pat_dr2288_1__last_pselid_dr8_vec_blk0[] = { 2, 2, 1, 1, 1, 1, 1, 1, 1, 1 };
static PatternPerBlockData_t pat_dr2288_1_domain_1_dr8_pselid_blk0 = { pat_dr2288_1_first_pselid_dr8_vec_blk0, pat_dr2288_1__last_pselid_dr8_vec_blk0 };
static PatternPerBlockData_t *pat_dr2288_1_domain_1_dr8_pselid_array[] = {
    &pat_dr2288_1_domain_1_dr8_pselid_blk0
};

// Pat_DR2288_1 DirId vector data (Data Ratio = 2)
static unsigned int pat_dr2288_1_first_dirid_dr2_vec_blk0[] = { 0, 0, 0, 0, 3, 3, 0, 0, 0, 0 };
static unsigned int pat_dr2288_1__last_dirid_dr2_vec_blk0[] = { 0, 0, 0, 0, 3, 3, 0, 0, 0, 0 };
static PatternPerBlockData_t pat_dr2288_1_domain_1_dr2_dirid_blk0 = { pat_dr2288_1_first_dirid_dr2_vec_blk0, pat_dr2288_1__last_dirid_dr2_vec_blk0 };
static PatternPerBlockData_t *pat_dr2288_1_domain_1_dr2_dirid_array[] = {
    &pat_dr2288_1_domain_1_dr2_dirid_blk0
};

// Pat_DR2288_1 DirId vector data (Data Ratio = 8)
static unsigned int pat_dr2288_1_first_dirid_dr8_vec_blk0[] = { 1, 1, 1, 1, 1, 1, 1, 1, 2, 2 };
static unsigned int pat_dr2288_1__last_dirid_dr8_vec_blk0[] = { 2, 2, 1, 1, 1, 1, 1, 1, 1, 1 };
static PatternPerBlockData_t pat_dr2288_1_domain_1_dr8_dirid_blk0 = { pat_dr2288_1_first_dirid_dr8_vec_blk0, pat_dr2288_1__last_dirid_dr8_vec_blk0 };
static PatternPerBlockData_t *pat_dr2288_1_domain_1_dr8_dirid_array[] = {
    &pat_dr2288_1_domain_1_dr8_dirid_blk0
};

// Pat_DR2288_1 DomainGwid vector data (Domain = 0)
static unsigned int pat_dr2288_1_first_domain_gwid_vec_blk0[] = { 0, 1, 1, 1, 0, 1, 0, 0, 0, 0 };
static unsigned int pat_dr2288_1__last_domain_gwid_vec_blk0[] = { 0, 0, 0, 0, 0, 0, 1, 1, 1, 0 };
static PatternPerBlockData_t pat_dr2288_1_domain_1_domain_gwid_blk0 = { pat_dr2288_1_first_domain_gwid_vec_blk0, pat_dr2288_1__last_domain_gwid_vec_blk0 };
static PatternPerBlockData_t *pat_dr2288_1_domain_1_domain_gwid_array[] = {
    &pat_dr2288_1_domain_1_domain_gwid_blk0
};

// Pat_DR2288_1 DomainPSelId vector data (Domain = 0)
static unsigned int pat_dr2288_1_first_domain_pselid_vec_blk0[] = { 0, 1, 2, 1, 0, 3, 0, 0, 0, 0 };
static unsigned int pat_dr2288_1__last_domain_pselid_vec_blk0[] = { 0, 0, 0, 0, 0, 0, 1, 2, 1, 0 };
static PatternPerBlockData_t pat_dr2288_1_domain_1_domain_pselid_blk0 = { pat_dr2288_1_first_domain_pselid_vec_blk0, pat_dr2288_1__last_domain_pselid_vec_blk0 };
static PatternPerBlockData_t *pat_dr2288_1_domain_1_domain_pselid_array[] = {
    &pat_dr2288_1_domain_1_domain_pselid_blk0
};

// Pat_DR2288_1 DomainDirId vector data (Domain = 0)
static unsigned int pat_dr2288_1_first_domain_dirid_vec_blk0[] = { 0, 1, 2, 1, 0, 3, 0, 4, 4, 0 };
static unsigned int pat_dr2288_1__last_domain_dirid_vec_blk0[] = { 4, 4, 0, 0, 0, 0, 1, 2, 1, 0 };
static PatternPerBlockData_t pat_dr2288_1_domain_1_domain_dirid_blk0 = { pat_dr2288_1_first_domain_dirid_vec_blk0, pat_dr2288_1__last_domain_dirid_vec_blk0 };
static PatternPerBlockData_t *pat_dr2288_1_domain_1_domain_dirid_array[] = {
    &pat_dr2288_1_domain_1_domain_dirid_blk0
};

static PatternPerDataRatio_t pat_dr2288_1_domain_1_dr2_data = {
    2,                                          // DataRatio
    2,                                          // NumGwidIds
    2,                                          // NumPSelIds
    4,                                          // NumDirIds
    1,                                          // NumDataRatioBlocks
    pat_dr2288_1_domain_1_dr2_gwid_array,       // GwidDataArray
    pat_dr2288_1_domain_1_dr2_pselid_array,     // PSelDataArray
    pat_dr2288_1_domain_1_dr2_dirid_array       // DirDataArray
};

static PatternPerDataRatio_t pat_dr2288_1_domain_1_dr8_data = {
    8,                                          // DataRatio
    2,                                          // NumGwidIds
    3,                                          // NumPSelIds
    5,                                          // NumDirIds
    1,                                          // NumDataRatioBlocks
    pat_dr2288_1_domain_1_dr8_gwid_array,       // GwidDataArray
    pat_dr2288_1_domain_1_dr8_pselid_array,     // PSelDataArray
    pat_dr2288_1_domain_1_dr8_dirid_array       // DirDataArray
};

static PatternPerDataRatio_t* pat_dr2288_1_domain_1_drarray[] = {
    &pat_dr2288_1_domain_1_dr2_data,
    &pat_dr2288_1_domain_1_dr8_data
};

static PatternDomainData_t pat_dr2288_1_domain_1_data = {
    0,                                          // DomainId
    100,                                        // NumVecs
    1,                                          // NumDomainBlocks
    4,                                          // NumLtoGGwidIds
    2,                                          // NumLtoGDomainGwidIds
    5,                                          // NumLtoGPSelIds
    4,                                          // NumLtoGDomainPSelIds
    9,                                          // NumLtoGDirIds
    7,                                          // NumLtoGDomainDirIds
    2,                                          // NumDataRatio
    pat_dr2288_1_domain_1_drarray,              // DataRatioDataArray
    2,                                          // NumDomainGwidIds
    pat_dr2288_1_domain_1_domain_gwid_array,    // DomainGwidDataArray
    4,                                          // NumDomainPSelIds
    pat_dr2288_1_domain_1_domain_pselid_array,  // DomainPSelDataArray
    7,                                          // NumDomainDirIds
    pat_dr2288_1_domain_1_domain_dirid_array    // DomainDirDataArray
};

static PatternDomainData_t* pat_dr2288_1_domain_data_array[] = { &pat_dr2288_1_domain_1_data };

// ---------------------------------------------------------------------------

// Pat_DR2288_2 Gwid vector data (Data Ratio = 2)
static unsigned int pat_dr2288_2_first_gwid_dr2_vec_blk0[] = { 0, 0, 2, 2, 2, 2, 2, 2, 0, 0 };
static unsigned int pat_dr2288_2__last_gwid_dr2_vec_blk0[] = { 0, 0, 2, 2, 2, 2, 2, 2, 0, 0 };
static PatternPerBlockData_t pat_dr2288_2_domain_1_dr2_gwid_blk0 = { pat_dr2288_2_first_gwid_dr2_vec_blk0, pat_dr2288_2__last_gwid_dr2_vec_blk0 };
static PatternPerBlockData_t *pat_dr2288_2_domain_1_dr2_gwid_array[] = {
    &pat_dr2288_2_domain_1_dr2_gwid_blk0
};

// Pat_DR2288_2 Gwid vector data (Data Ratio = 8)
static unsigned int pat_dr2288_2_first_gwid_dr8_vec_blk0[] = { 1, 1, 1, 1, 1, 1, 1, 1, 3, 3 };
static unsigned int pat_dr2288_2__last_gwid_dr8_vec_blk0[] = { 3, 3, 1, 1, 1, 1, 1, 1, 1, 1 };
static PatternPerBlockData_t pat_dr2288_2_domain_1_dr8_gwid_blk0 = { pat_dr2288_2_first_gwid_dr8_vec_blk0, pat_dr2288_2__last_gwid_dr8_vec_blk0 };
static PatternPerBlockData_t *pat_dr2288_2_domain_1_dr8_gwid_array[] = {
    &pat_dr2288_2_domain_1_dr8_gwid_blk0
};

// Pat_DR2288_2 PSelId vector data (Data Ratio = 2)
static unsigned int pat_dr2288_2_first_pselid_dr2_vec_blk0[] = { 0, 0, 0, 0, 3, 3, 0, 0, 0, 0 };
static unsigned int pat_dr2288_2__last_pselid_dr2_vec_blk0[] = { 0, 0, 0, 0, 3, 3, 0, 0, 0, 0 };
static PatternPerBlockData_t pat_dr2288_2_domain_1_dr2_pselid_blk0 = { pat_dr2288_2_first_pselid_dr2_vec_blk0, pat_dr2288_2__last_pselid_dr2_vec_blk0 };
static PatternPerBlockData_t *pat_dr2288_2_domain_1_dr2_pselid_array[] = {
    &pat_dr2288_2_domain_1_dr2_pselid_blk0
};

// Pat_DR2288_2 PSelId vector data (Data Ratio = 8)
static unsigned int pat_dr2288_2_first_pselid_dr8_vec_blk0[] = { 1, 1, 1, 1, 1, 1, 1, 1, 2, 2 };
static unsigned int pat_dr2288_2__last_pselid_dr8_vec_blk0[] = { 2, 2, 1, 1, 1, 1, 1, 1, 1, 1 };
static PatternPerBlockData_t pat_dr2288_2_domain_1_dr8_pselid_blk0 = { pat_dr2288_2_first_pselid_dr8_vec_blk0, pat_dr2288_2__last_pselid_dr8_vec_blk0 };
static PatternPerBlockData_t *pat_dr2288_2_domain_1_dr8_pselid_array[] = {
    &pat_dr2288_2_domain_1_dr8_pselid_blk0
};

// Pat_DR2288_2 DirId vector data (Data Ratio = 2)
static unsigned int pat_dr2288_2_first_dirid_dr2_vec_blk0[] = { 0, 0, 0, 0, 3, 3, 0, 0, 0, 0 };
static unsigned int pat_dr2288_2__last_dirid_dr2_vec_blk0[] = { 0, 0, 0, 0, 3, 3, 0, 0, 0, 0 };
static PatternPerBlockData_t pat_dr2288_2_domain_1_dr2_dirid_blk0 = { pat_dr2288_2_first_dirid_dr2_vec_blk0, pat_dr2288_2__last_dirid_dr2_vec_blk0 };
static PatternPerBlockData_t *pat_dr2288_2_domain_1_dr2_dirid_array[] = {
    &pat_dr2288_2_domain_1_dr2_dirid_blk0
};

// Pat_DR2288_2 DirId vector data (Data Ratio = 8)
static unsigned int pat_dr2288_2_first_dirid_dr8_vec_blk0[] = { 1, 1, 1, 1, 1, 1, 1, 1, 2, 2 };
static unsigned int pat_dr2288_2__last_dirid_dr8_vec_blk0[] = { 2, 2, 1, 1, 1, 1, 1, 1, 1, 1 };
static PatternPerBlockData_t pat_dr2288_2_domain_1_dr8_dirid_blk0 = { pat_dr2288_2_first_dirid_dr8_vec_blk0, pat_dr2288_2__last_dirid_dr8_vec_blk0 };
static PatternPerBlockData_t *pat_dr2288_2_domain_1_dr8_dirid_array[] = {
    &pat_dr2288_2_domain_1_dr8_dirid_blk0
};

// Pat_DR2288_2 DomainGwid vector data (Domain = 0)
static unsigned int pat_dr2288_2_first_domain_gwid_vec_blk0[] = { 0, 1, 1, 1, 0, 1, 0, 0, 0, 0 };
static unsigned int pat_dr2288_2__last_domain_gwid_vec_blk0[] = { 0, 0, 0, 0, 0, 0, 1, 1, 1, 0 };
static PatternPerBlockData_t pat_dr2288_2_domain_1_domain_gwid_blk0 = { pat_dr2288_2_first_domain_gwid_vec_blk0, pat_dr2288_2__last_domain_gwid_vec_blk0 };
static PatternPerBlockData_t *pat_dr2288_2_domain_1_domain_gwid_array[] = {
    &pat_dr2288_2_domain_1_domain_gwid_blk0
};

// Pat_DR2288_2 DomainPSelId vector data (Domain = 0)
static unsigned int pat_dr2288_2_first_domain_pselid_vec_blk0[] = { 0, 1, 2, 1, 0, 3, 0, 0, 0, 0 };
static unsigned int pat_dr2288_2__last_domain_pselid_vec_blk0[] = { 0, 0, 0, 0, 0, 0, 1, 2, 1, 0 };
static PatternPerBlockData_t pat_dr2288_2_domain_1_domain_pselid_blk0 = { pat_dr2288_2_first_domain_pselid_vec_blk0, pat_dr2288_2__last_domain_pselid_vec_blk0 };
static PatternPerBlockData_t *pat_dr2288_2_domain_1_domain_pselid_array[] = {
    &pat_dr2288_2_domain_1_domain_pselid_blk0
};

// Pat_DR2288_2 DomainDirId vector data (Domain = 0)
static unsigned int pat_dr2288_2_first_domain_dirid_vec_blk0[] = { 0, 1, 2, 1, 0, 3, 0, 4, 4, 0 };
static unsigned int pat_dr2288_2__last_domain_dirid_vec_blk0[] = { 4, 4, 0, 0, 0, 0, 1, 2, 1, 0 };
static PatternPerBlockData_t pat_dr2288_2_domain_1_domain_dirid_blk0 = { pat_dr2288_2_first_domain_dirid_vec_blk0, pat_dr2288_2__last_domain_dirid_vec_blk0 };
static PatternPerBlockData_t *pat_dr2288_2_domain_1_domain_dirid_array[] = {
    &pat_dr2288_2_domain_1_domain_dirid_blk0
};

static PatternPerDataRatio_t pat_dr2288_2_domain_1_dr2_data = {
    2,                                          // DataRatio
    2,                                          // NumGwidIds
    2,                                          // NumPSelIds
    4,                                          // NumDirIds
    1,                                          // NumDataRatioBlocks
    pat_dr2288_2_domain_1_dr2_gwid_array,       // GwidDataArray
    pat_dr2288_2_domain_1_dr2_pselid_array,     // PSelDataArray
    pat_dr2288_2_domain_1_dr2_dirid_array       // DirDataArray
};

static PatternPerDataRatio_t pat_dr2288_2_domain_1_dr8_data = {
    8,                                          // DataRatio
    2,                                          // NumGwidIds
    3,                                          // NumPSelIds
    5,                                          // NumDirIds
    1,                                          // NumDataRatioBlocks
    pat_dr2288_2_domain_1_dr8_gwid_array,       // GwidDataArray
    pat_dr2288_2_domain_1_dr8_pselid_array,     // PSelDataArray
    pat_dr2288_2_domain_1_dr8_dirid_array       // DirDataArray
};

static PatternPerDataRatio_t* pat_dr2288_2_domain_1_drarray[] = {
    &pat_dr2288_2_domain_1_dr2_data,
    &pat_dr2288_2_domain_1_dr8_data
};

static PatternDomainData_t pat_dr2288_2_domain_1_data = {
    0,                                          // DomainId
    100,                                        // NumVecs
    1,                                          // NumDomainBlocks
    4,                                          // NumLtoGGwidIds
    2,                                          // NumLtoGDomainGwidIds
    5,                                          // NumLtoGPSelIds
    4,                                          // NumLtoGDomainPSelIds
    9,                                          // NumLtoGDirIds
    7,                                          // NumLtoGDomainDirIds
    2,                                          // NumDataRatio
    pat_dr2288_2_domain_1_drarray,              // DataRatioDataArray
    2,                                          // NumDomainGwidIds
    pat_dr2288_2_domain_1_domain_gwid_array,    // DomainGwidDataArray
    4,                                          // NumDomainPSelIds
    pat_dr2288_2_domain_1_domain_pselid_array,  // DomainPSelDataArray
    7,                                          // NumDomainDirIds
    pat_dr2288_2_domain_1_domain_dirid_array    // DomainDirDataArray
};

static PatternDomainData_t* pat_dr2288_2_domain_data_array[] = { &pat_dr2288_2_domain_1_data };

// ---------------------------------------------------------------------------

static PatternDataRatioValidationStruct PatternValidationData[] = {
    // -----  ----------------  -------  ---------  --------  ----------  ------------------------------
    // Index           PatName  HasGwid  HasPSelId  HasDirId  NumDomains                 DomainDataArray
    // -----  ----------------  -------  ---------  --------  ----------  ------------------------------
    {      0,   "Pat_DR1111_1",   false,     false,     false,         1, pat_dr1111_1_domain_data_array },
    {      1,   "Pat_DR1111_2",    true,      true,      true,         1, pat_dr1111_2_domain_data_array },
    {      2,   "Pat_DR1122_1",    true,      true,      true,         1, pat_dr1122_1_domain_data_array },
    {      3,   "Pat_DR1122_2",    true,     false,     false,         1, pat_dr1122_2_domain_data_array },
    {      4,   "Pat_DR1122_3",   false,      true,     false,         1, pat_dr1122_3_domain_data_array },
    {      5,   "Pat_DR1122_4",   false,     false,      true,         1, pat_dr1122_4_domain_data_array },
    {      6,   "Pat_DR1122_5",   false,     false,     false,         1, pat_dr1122_5_domain_data_array },
    {      7,   "Pat_DR2211_1",    true,      true,      true,         1, pat_dr2211_1_domain_data_array },
    {      8,   "Pat_DR2288_1",    true,      true,      true,         1, pat_dr2288_1_domain_data_array },
    {      9,   "Pat_DR2288_2",    true,      true,      true,         1, pat_dr2288_2_domain_data_array }
};

static int NumPatternValidationData = sizeof(PatternValidationData)/sizeof(struct PatternDataRatioValidationStruct);

// ---------------------------------------------------------------------------

static void DebugDumpPerBlockData(int indent, int index, PatternPerBlockData_t* BlockDataPtr)
{
    std::cout << Indent(indent) << "DebugDumpPerBlockData(indent = " << indent << ", index = " << index << ", BlockDataPtr = " << BlockDataPtr << ")" << std::endl;
    if (BlockDataPtr != NULL) {
        PatternPerBlockData_t& PerDataBlock = *BlockDataPtr;
        std::cout << Indent(indent+1) << "First10Ids = { " << ((PerDataBlock.First10Ids != NULL) ? "" : "NULL");
        if (PerDataBlock.First10Ids != NULL) {
            for (int ii = 0; ii < 10; ++ii) { std::cout << PerDataBlock.First10Ids[ii] << ", "; }
        }
        std::cout << " }" << std::endl;
        std::cout << Indent(indent+1) << "Last10Ids = { " << ((PerDataBlock.Last10Ids != NULL) ? "" : "NULL");
        if (PerDataBlock.Last10Ids != NULL) {
            for (int ii = 0; ii < 10; ++ii) { std::cout << PerDataBlock.Last10Ids[ii] << ", "; }
        }
        std::cout << " }" << std::endl;
    }
}

// ---------------------------------------------------------------------------

static void DebugDumpPerDataRatio(int indent, int index, PatternPerDataRatio_t* DataRatioDataPtr)
{
    std::cout << Indent(indent) << "DebugDumpPerDataRatio(indent = " << indent << ", index = " << index << ", DataRatioDataPtr = " << DataRatioDataPtr << ")" << std::endl;
    if (DataRatioDataPtr != NULL) {
        PatternPerDataRatio_t& DataRatioData = *DataRatioDataPtr;
        std::cout << Indent(indent+1) << "DataRatio = "          << DataRatioData.DataRatio          << std::endl;
        std::cout << Indent(indent+1) << "NumGwidIds = "         << DataRatioData.NumGwidIds         << std::endl;
        std::cout << Indent(indent+1) << "NumPSelIds = "         << DataRatioData.NumPSelIds         << std::endl;
        std::cout << Indent(indent+1) << "NumDirIds = "          << DataRatioData.NumDirIds          << std::endl;
        std::cout << Indent(indent+1) << "NumDataRatioBlocks = " << DataRatioData.NumDataRatioBlocks << std::endl;
        std::cout << Indent(indent+1) << "GwidDataArray = "      << DataRatioData.GwidDataArray      << std::endl;
        if (DataRatioData.GwidDataArray != NULL) {
            for (int ii = 0; ii < DataRatioData.NumDataRatioBlocks; ++ii) {
                PatternPerBlockData_t* BlockDataPtr = DataRatioData.GwidDataArray[ii];
                DebugDumpPerBlockData(indent+2, ii, BlockDataPtr);
            }
        }
        std::cout << Indent(indent+1) << "PSelDataArray = " << DataRatioData.PSelDataArray << std::endl;
        if (DataRatioData.PSelDataArray != NULL) {
            for (int ii = 0; ii < DataRatioData.NumDataRatioBlocks; ++ii) {
                PatternPerBlockData_t* BlockDataPtr = DataRatioData.PSelDataArray[ii];
                DebugDumpPerBlockData(indent+2, ii, BlockDataPtr);
            }
        }
        std::cout << Indent(indent+1) << "DirDataArray = " << DataRatioData.DirDataArray << std::endl;
        if (DataRatioData.DirDataArray != NULL) {
            for (int ii = 0; ii < DataRatioData.NumDataRatioBlocks; ++ii) {
                PatternPerBlockData_t* BlockDataPtr = DataRatioData.DirDataArray[ii];
                DebugDumpPerBlockData(indent+2, ii, BlockDataPtr);
            }
        }
    }
}

// ---------------------------------------------------------------------------

static void DebugDumpPatternDomainData(int indent, int index, PatternDomainData_t* PatDomainDataPtr)
{
    std::cout << Indent(indent) << "DebugDumpPatternDomainData(indent = " << indent << ", index = " << index << ", PatDomainDataPtr = " << PatDomainDataPtr << ")" << std::endl;
    if (PatDomainDataPtr != NULL) {
        PatternDomainData_t& PatDomainData = *PatDomainDataPtr;
        std::cout << Indent(indent+1) << "DomainId = "             << PatDomainData.DomainId             << std::endl;
        std::cout << Indent(indent+1) << "NumVecs = "              << PatDomainData.NumVecs              << std::endl;
        std::cout << Indent(indent+1) << "NumDomainBlocks = "      << PatDomainData.NumDomainBlocks      << std::endl;
        std::cout << Indent(indent+1) << "NumLtoGGwidIds = "       << PatDomainData.NumLtoGGwidIds       << std::endl;
        std::cout << Indent(indent+1) << "NumLtoGDomainGwidIds = " << PatDomainData.NumLtoGDomainGwidIds << std::endl;
        std::cout << Indent(indent+1) << "NumLtoGPSelIds = "       << PatDomainData.NumLtoGPSelIds       << std::endl;
        std::cout << Indent(indent+1) << "NumLtoGDomainPSelIds = " << PatDomainData.NumLtoGDomainPSelIds << std::endl;
        std::cout << Indent(indent+1) << "NumLtoGDirIds = "        << PatDomainData.NumLtoGDirIds        << std::endl;
        std::cout << Indent(indent+1) << "NumLtoGDomainDirIds = "  << PatDomainData.NumLtoGDomainDirIds  << std::endl;
        std::cout << Indent(indent+1) << "NumDataRatio = "         << PatDomainData.NumDataRatio         << std::endl;
        std::cout << Indent(indent+1) << "DataRatioDataArray = "   << PatDomainData.DataRatioDataArray   << std::endl;
        if (PatDomainData.DataRatioDataArray != NULL) {
            for (int ii = 0; ii < PatDomainData.NumDataRatio; ++ii) {
                PatternPerDataRatio_t* DataRatioDataPtr = PatDomainData.DataRatioDataArray[ii];
                DebugDumpPerDataRatio(indent+2, ii, DataRatioDataPtr);
            }
        }
    }
}

// ---------------------------------------------------------------------------

static void DebugPatternDataRatioValidationStruct(int indent, int pat_index)
{
    std::cout << Indent(indent) << "DebugPatternDataRatioValidationStruct(indent = " << indent << ", pat_index = " << pat_index << ")" << std::endl;
    PatternDataRatioValidationStruct& PatRecord = PatternValidationData[pat_index];
    std::cout << Indent(indent+1) << "PatRecord.Index = "           << PatRecord.Index           << std::endl;
    std::cout << Indent(indent+1) << "PatRecord.PatName = "         << PatRecord.PatName         << std::endl;
    std::cout << Indent(indent+1) << "PatRecord.HasGwid = "         << PatRecord.HasGwid         << std::endl;
    std::cout << Indent(indent+1) << "PatRecord.HasPSelId = "       << PatRecord.HasPSelId       << std::endl;
    std::cout << Indent(indent+1) << "PatRecord.HasDirId = "        << PatRecord.HasDirId        << std::endl;
    std::cout << Indent(indent+1) << "PatRecord.NumDomains = "      << PatRecord.NumDomains      << std::endl;
    std::cout << Indent(indent+1) << "PatRecord.DomainDataArray = " << PatRecord.DomainDataArray << std::endl;
    if (PatRecord.DomainDataArray != NULL) {
        for (int di = 0; di < PatRecord.NumDomains; ++di) {
            PatternDomainData_t* PatDomainDataPtr = PatRecord.DomainDataArray[di];
            DebugDumpPatternDomainData(indent+2, di, PatDomainDataPtr);
        }
    }
}

// ---------------------------------------------------------------------------

// Note: m_details and testResults_ are UnitTest::Test class member data or member function parameters.
//       Passing them as parameters allows the CHECK macros to be used inside ValidateHsioIterator () which
//       is not a member of UnitTest::Test.
static void CheckPatternGwidUsage(int indent, int pat_index, const UTLPatternSupport& pat_support, const UnitTest::TestDetails& m_details, UnitTest::TestResults& testResults_)
{
    CHECK(pat_support.Valid() == true);
    CHECK((pat_index >= 0) && (pat_index < NumPatternValidationData));
    PatternDataRatioValidationStruct& PatRecord = PatternValidationData[pat_index];
    bool has_usage = PatRecord.HasGwid;
    std::cout << Indent(indent) << "Checking for " << (has_usage ? "VALID" : "NO") << " GWID support for Pattern: " << pat_support.GetName() << std::endl;
    int num_domains = pat_support.GetNumDomains();
    CHECK_EQUAL(PatRecord.NumDomains, num_domains);

    CHECK(PatRecord.DomainDataArray != NULL);
    if (PatRecord.DomainDataArray == NULL) return;

    int last_domain_index = -1;
    UTLDigitalSliceIter ds_iter = pat_support.GetDigitalSliceIter();
    for (ds_iter.Begin(); !ds_iter.End(); ++ds_iter) {
        // Use the ds_iter to get digital slice information
        UTLDigitalSlice ds(*ds_iter);
        int ds_domain_id = ds.GetDomainId();
        int ds_data_ratio = ds.GetDataRatio();

        UTLSrcPatVarSupport src_pat_support = pat_support.GetSourcePatternVar(ds);
        CHECK(src_pat_support.Valid() == true);

        // Find the domain_index for the current digital slice
        int domain_index = -1;
        for (int ii = 0; ii < PatRecord.NumDomains; ++ii) {
            PatternDomainData_t* PatDomainDataPtr = PatRecord.DomainDataArray[ii];
            if (PatDomainDataPtr != NULL) {
                if (PatDomainDataPtr->DomainId == ds_domain_id) {
                    domain_index = ii;
                    break; // found the domain_index
                }
            }
        }
        CHECK(domain_index != -1);
        if (domain_index == -1) continue;
        PatternDomainData_t* PatDomainDataPtr = PatRecord.DomainDataArray[domain_index];
        CHECK(PatDomainDataPtr != NULL);
        if (PatDomainDataPtr == NULL) continue;
        PatternDomainData_t& PatDomainData = *PatDomainDataPtr;
        CHECK_EQUAL(PatDomainData.DomainId, ds_domain_id);
        // Verify the number of data ratios within the domain is correct
        CHECK(PatDomainData.NumDataRatio > 0);
        CHECK_EQUAL(PatDomainData.NumDataRatio, src_pat_support.GetNumDataRatio());
        CHECK(PatDomainData.DataRatioDataArray != NULL);
        if (PatDomainData.DataRatioDataArray == NULL) continue;

        // Domain Id opeartion are same for all the slices within the domain, hence perform only on 1st slice of that domain
        if (last_domain_index != domain_index) {
            last_domain_index = domain_index;

            // Verify the UTLSrcPatVarSupport::GetPatternSize() API
            std::cout << Indent(indent+1) << "UTLSrcPatVarSupport::GetPatternSize() test for DomainId = " << ds_domain_id << std::endl;
            int num_domain_vecs = src_pat_support.GetPatternSize();
            CHECK_EQUAL(PatDomainData.NumVecs, num_domain_vecs);

            // Verify the UTLSrcPatVarSupport::GetNumBlocks() API
            std::cout << Indent(indent+1) << "UTLSrcPatVarSupport::GetNumBlocks() test for DomainId = " << ds_domain_id << std::endl;
            int num_domain_blocks = src_pat_support.GetNumBlocks();
            CHECK_EQUAL(PatDomainData.NumDomainBlocks, num_domain_blocks);

            // Verify the UTLSrcPatVarSupport::GetLGWidToGWidLookup() API
            std::cout << Indent(indent+1) << "UTLSrcPatVarSupport::GetLGWidToGWidLookup() test for DomainId = " << ds_domain_id << std::endl;
            std::vector<unsigned int> ltog_lookup = src_pat_support.GetLGWidToGWidLookup();
            CHECK_EQUAL(PatDomainData.NumLtoGGwidIds, ltog_lookup.size());
            if ((has_usage == true) || (!ltog_lookup.empty())) {
                if (sut_debug_code & 0x2) {
                    std::cout << Indent(indent+2) << "ltog_lookup: " << std::hex << std::showbase << ltog_lookup << std::dec << std::endl;
                }
            }

            // Verify the UTLSrcPatVarSupport::GetLDomainGWidToDomainGWidLookup() API
            std::cout << Indent(indent+1) << "UTLSrcPatVarSupport::GetLDomainGWidToDomainGWidLookup() test for DomainId = " << ds_domain_id << std::endl;
            std::vector<unsigned int> ltog_domain_lookup = src_pat_support.GetLDomainGWidToDomainGWidLookup();
            CHECK_EQUAL(PatDomainData.NumLtoGDomainGwidIds, ltog_domain_lookup.size());
            if ((has_usage == true) || (!ltog_domain_lookup.empty())) {
                if (sut_debug_code & 0x2) {
                    std::cout << Indent(indent+2) << "ltog_domain_lookup: " << std::hex << std::showbase << ltog_domain_lookup << std::dec << std::endl;
                }
                // Check to make sure the DomainGWids contains Gwids which are part of LtoGLookup
                for (std::vector<unsigned int>::const_iterator ltog_dgiter = ltog_domain_lookup.begin(); ltog_dgiter != ltog_domain_lookup.end(); ++ltog_dgiter) {
                    UTLDomainGWidSupport dgwid(*ltog_dgiter);
                    CHECK_EQUAL(true, dgwid.Valid());
                    std::vector<UTLDomainGWidSupport::DomainGWidStruct> domainGWids;
                    dgwid.GetGWidIds(domainGWids);
                    // Verify UTLDomainGWidSupport.GetGWidIds(domainGWids) (Number of records = NumDomains)
                    CHECK_EQUAL(PatDomainData.NumDataRatio, domainGWids.size());
                    // PENDING: Verifying the data returned in domainGWids
                    // Verify UTLDomainGWidSupport.GetGWidIds(digSlice, gwidSupport) (Number of records = DataRatio)
                    for (int dr_index = 0; dr_index < PatDomainData.NumDataRatio; ++dr_index) {
                        PatternPerDataRatio_t* DataRatioDataPtr = (PatDomainData.DataRatioDataArray != NULL) ? PatDomainData.DataRatioDataArray[dr_index] : NULL;
                        CHECK(DataRatioDataPtr != NULL);
                        if (DataRatioDataPtr == NULL) continue;
                        PatternPerDataRatio_t& DataRatioData = *DataRatioDataPtr;
                        UTLDigitalSlice data_ratio_ds(ds_domain_id, DataRatioData.DataRatio);
                        std::vector<unsigned int> gwidSupport;
                        dgwid.GetGWidIds(data_ratio_ds, gwidSupport);
                        CHECK_EQUAL(DataRatioData.DataRatio, gwidSupport.size());
                        for (std::vector<unsigned int>::const_iterator gwid_iter = gwidSupport.begin(); gwid_iter != gwidSupport.end(); ++gwid_iter) {
                            unsigned int dr_gwid = *gwid_iter;
                            std::vector<unsigned int>::const_iterator find_iter = std::find(ltog_lookup.begin(), ltog_lookup.end(), dr_gwid);
                            CHECK(find_iter != ltog_lookup.end());
                        }
                    }
                }
            }

            // Verify UTLSrcPatVarSupport::GetGWidsByDomain() API
            std::cout << Indent(indent+1) << "UTLSrcPatVarSupport::GetGWidsByDomain() test for DomainId = " << ds_domain_id << std::endl;
            std::set<unsigned int> domainGWidSupportSet;
            src_pat_support.GetGWidsByDomain(domainGWidSupportSet);
            CHECK_EQUAL(PatDomainData.NumDomainGwidIds, domainGWidSupportSet.size());
            if ((has_usage == true) || (!domainGWidSupportSet.empty())) {
                if (sut_debug_code & 0x2) {
                    std::cout << Indent(indent+2) << "domainGWidSupportSet: " << std::hex << std::showbase << domainGWidSupportSet << std::dec << std::endl;
                }
                // Verify that they are part of ltog_domain_lookup
                for (std::set<unsigned int>::const_iterator dgwid_iter = domainGWidSupportSet.begin(); dgwid_iter != domainGWidSupportSet.end(); ++dgwid_iter) {
                    unsigned int domain_gwid = *dgwid_iter;
                    std::vector<unsigned int>::const_iterator find_iter = std::find(ltog_domain_lookup.begin(), ltog_domain_lookup.end(), domain_gwid);
                    CHECK(find_iter != ltog_domain_lookup.end());
                }
            }

            if (PatDomainData.NumDomainGwidIds > 0) {
                CHECK(PatDomainData.DomainGwidDataArray != NULL);
                if (PatDomainData.DomainGwidDataArray == NULL) continue;
            }

            // Verify UTLSrcPatVarSupport::GetVectorGWidsByDomain() API
            std::cout << Indent(indent+1) << "UTLSrcPatVarSupport::GetVectorGWidsByDomain() test for DomainId = " << ds_domain_id << std::endl;
            for (int block_index = 0; block_index < PatDomainData.NumDomainBlocks; ++block_index) {
                std::vector<unsigned int> domainGWidSupportVector;
                src_pat_support.GetVectorGWidsByDomain(block_index, domainGWidSupportVector);
                CHECK_EQUAL((has_usage == false), domainGWidSupportVector.empty());
                if ((has_usage == true) || (!domainGWidSupportVector.empty())) {
                    if (sut_debug_code & 0x2) {
                        std::cout << Indent(indent+2) << "domainGWidSupportVector[" << block_index << "]: " << domainGWidSupportVector << std::endl;
                    }
                    PatternPerBlockData_t* DomainBlockDataPtr = (PatDomainData.DomainGwidDataArray != NULL) ? PatDomainData.DomainGwidDataArray[block_index] : NULL;
                    CHECK(DomainBlockDataPtr != NULL);
                    if (DomainBlockDataPtr == NULL) continue;
                    PatternPerBlockData_t& DomainBlockData = *DomainBlockDataPtr;
                    int domain_vector_size = domainGWidSupportVector.size();
                    CHECK(domain_vector_size >= 20);
                    CHECK(DomainBlockData.First10Ids != NULL);
                    if (DomainBlockData.First10Ids == NULL) continue;
                    unsigned int* domain_vector_data = domainGWidSupportVector.data();
                    for (int ii = 0; ii < 10; ++ii) {
                        CHECK_EQUAL(DomainBlockData.First10Ids[ii], domain_vector_data[ii]);
                    }
                    CHECK(DomainBlockData.Last10Ids != NULL);
                    if (DomainBlockData.Last10Ids == NULL) continue;
                    for (int ii = 0; ii < 10; ++ii) {
                        CHECK_EQUAL(DomainBlockData.Last10Ids[ii], domain_vector_data[domain_vector_size - 10 + ii]);
                    }
                }
            } // for (int block_index = 0; ...)
        } // if (last_domain_index != domain_index)

        // Find the data for current digial slice
        int dr_index = -1;
        for (int ii = 0; ii < PatDomainData.NumDataRatio; ++ii) {
            PatternPerDataRatio_t* DataRatioDataPtr = (PatDomainData.DataRatioDataArray != NULL) ? PatDomainData.DataRatioDataArray[ii] : NULL;
            CHECK(DataRatioDataPtr != NULL);
            if (DataRatioDataPtr == NULL) continue;
            if (ds_data_ratio == DataRatioDataPtr->DataRatio) {
                dr_index = ii;
                break;
            }
        }
        CHECK(dr_index != -1);
        if (dr_index == -1) continue;
        PatternPerDataRatio_t* DataRatioDataPtr = (PatDomainData.DataRatioDataArray != NULL) ? PatDomainData.DataRatioDataArray[dr_index] : NULL;
        CHECK(DataRatioDataPtr != NULL);
        if (DataRatioDataPtr == NULL) continue;
        PatternPerDataRatio_t& DataRatioData = *DataRatioDataPtr;

        // Verify UTLSrcPatVarSupport::GetGWidsBySlice() API
        std::cout << Indent(indent+1) << "UTLSrcPatVarSupport::GetGWidsBySlice() test for DomainId = " << ds_domain_id << ", DataRatio = " << ds_data_ratio << std::endl;
        std::set<unsigned int> gwidSupportSet;
        src_pat_support.GetGWidsBySlice(ds, gwidSupportSet);
        CHECK_EQUAL(DataRatioData.NumGwidIds, gwidSupportSet.size());
        if ((has_usage == true) || (!gwidSupportSet.empty())) {
            if (sut_debug_code & 0x2) {
                std::cout << Indent(indent+2) << "gwidSupportSet: " << std::hex << std::showbase << gwidSupportSet << std::dec << std::endl;
            }
            CHECK_EQUAL(DataRatioData.NumDataRatioBlocks, src_pat_support.GetNumDigitalSliceBlocks(ds));
            CHECK(DataRatioData.GwidDataArray != NULL);
            if (DataRatioData.GwidDataArray == NULL) continue;
            // Verify UTLSrcPatVarSupport::GetVectorGWidsBySlice() API
            std::cout << Indent(indent+1) << "UTLSrcPatVarSupport::GetVectorGWidsBySlice() test for DomainId = " << ds_domain_id << ", DataRatio = " << ds_data_ratio << std::endl;
            for (int block_index = 0; block_index < DataRatioData.NumDataRatioBlocks; ++block_index) {
                std::vector<unsigned int> gwidSupportVector;
                src_pat_support.GetVectorGWidsBySlice(ds, block_index, gwidSupportVector);
                if ((has_usage == true) || (!gwidSupportVector.empty())) {
                    if (sut_debug_code & 0x2) {
                        std::cout << Indent(indent+3) << "gwidSupportVector[" << block_index << "]: " << gwidSupportVector << std::endl;
                    }
                    PatternPerBlockData_t* DataRatioBlockDataPtr = DataRatioData.GwidDataArray[block_index];
                    CHECK(DataRatioBlockDataPtr != NULL);
                    if (DataRatioBlockDataPtr == NULL) continue;
                    PatternPerBlockData_t& DataRatioBlockData = *DataRatioBlockDataPtr;
                    int dr_gwid_vector_size = gwidSupportVector.size();
                    CHECK(dr_gwid_vector_size >= 20);
                    CHECK(DataRatioBlockData.First10Ids != NULL);
                    if (DataRatioBlockData.First10Ids == NULL) continue;
                    unsigned int* dr_gwid_vector_data = gwidSupportVector.data();
                    for (int ii = 0; ii < 10; ++ii) {
                        CHECK_EQUAL(DataRatioBlockData.First10Ids[ii], dr_gwid_vector_data[ii]);
                    }
                    CHECK(DataRatioBlockData.Last10Ids != NULL);
                    if (DataRatioBlockData.Last10Ids == NULL) continue;
                    for (int ii = 0; ii < 10; ++ii) {
                        CHECK_EQUAL(DataRatioBlockData.Last10Ids[ii], dr_gwid_vector_data[dr_gwid_vector_size - 10 + ii]);
                    }
                }
            }
        } // if ((has_usage == true) || (!gwidSupportSet.empty()))
    } // for (ds_iter.Begin(); ...)
} // CheckPatternGwidUsage()

// ---------------------------------------------------------------------------

// Note: m_details and testResults_ are UnitTest::Test class member data or member function parameters.
//       Passing them as parameters allows the CHECK macros to be used inside ValidateHsioIterator () which
//       is not a member of UnitTest::Test.
static void CheckPatternPSelIdUsage(int indent, int pat_index, const UTLPatternSupport& pat_support, const UnitTest::TestDetails& m_details, UnitTest::TestResults& testResults_)
{
    CHECK(pat_support.Valid() == true);
    CHECK((pat_index >= 0) && (pat_index < NumPatternValidationData));
    PatternDataRatioValidationStruct& PatRecord = PatternValidationData[pat_index];
    bool has_usage = PatRecord.HasPSelId;
    std::cout << Indent(indent) << "Checking for " << (has_usage ? "VALID" : "NO") << " PSelId support for Pattern: " << pat_support.GetName() << std::endl;
    int num_domains = pat_support.GetNumDomains();
    CHECK_EQUAL(PatRecord.NumDomains, num_domains);

    CHECK(PatRecord.DomainDataArray != NULL);
    if (PatRecord.DomainDataArray == NULL) return;

    int last_domain_index = -1;
    UTLDigitalSliceIter ds_iter = pat_support.GetDigitalSliceIter();
    for (ds_iter.Begin(); !ds_iter.End(); ++ds_iter) {
        // Use the ds_iter to get digital slice information
        UTLDigitalSlice ds(*ds_iter);
        int ds_domain_id = ds.GetDomainId();
        int ds_data_ratio = ds.GetDataRatio();

        UTLSrcPatVarSupport src_pat_support = pat_support.GetSourcePatternVar(ds);
        CHECK(src_pat_support.Valid() == true);

        // Find the domain_index for the current digital slice
        int domain_index = -1;
        for (int ii = 0; ii < PatRecord.NumDomains; ++ii) {
            PatternDomainData_t* PatDomainDataPtr = PatRecord.DomainDataArray[ii];
            if (PatDomainDataPtr != NULL) {
                if (PatDomainDataPtr->DomainId == ds_domain_id) {
                    domain_index = ii;
                    break; // found the domain_index
                }
            }
        }
        CHECK(domain_index != -1);
        if (domain_index == -1) continue;
        PatternDomainData_t* PatDomainDataPtr = PatRecord.DomainDataArray[domain_index];
        CHECK(PatDomainDataPtr != NULL);
        if (PatDomainDataPtr == NULL) continue;
        PatternDomainData_t& PatDomainData = *PatDomainDataPtr;
        CHECK_EQUAL(PatDomainData.DomainId, ds_domain_id);
        // Verify the number of data ratios within the domain is correct
        CHECK(PatDomainData.NumDataRatio > 0);
        CHECK_EQUAL(PatDomainData.NumDataRatio, src_pat_support.GetNumDataRatio());
        CHECK(PatDomainData.DataRatioDataArray != NULL);
        if (PatDomainData.DataRatioDataArray == NULL) continue;

        // Domain Id opeartion are same for all the slices within the domain, hence perform only on 1st slice of that domain
        if (last_domain_index != domain_index) {
            last_domain_index = domain_index;

            // Verify the UTLSrcPatVarSupport::GetPatternSize() API
            std::cout << Indent(indent+1) << "UTLSrcPatVarSupport::GetPatternSize() test for DomainId = " << ds_domain_id << std::endl;
            int num_domain_vecs = src_pat_support.GetPatternSize();
            CHECK_EQUAL(PatDomainData.NumVecs, num_domain_vecs);

            // Verify the UTLSrcPatVarSupport::GetNumBlocks() API
            std::cout << Indent(indent+1) << "UTLSrcPatVarSupport::GetNumBlocks() test for DomainId = " << ds_domain_id << std::endl;
            int num_domain_blocks = src_pat_support.GetNumBlocks();
            CHECK_EQUAL(PatDomainData.NumDomainBlocks, num_domain_blocks);

            // Verify the UTLSrcPatVarSupport::GetLPSelIdToPSelIdLookup() API
            std::cout << Indent(indent+1) << "UTLSrcPatVarSupport::GetLPSelIdToPSelIdLookup() test for DomainId = " << ds_domain_id << std::endl;
            std::vector<unsigned int> ltog_lookup = src_pat_support.GetLPSelIdToPSelIdLookup();
            CHECK_EQUAL(PatDomainData.NumLtoGPSelIds, ltog_lookup.size());
            if ((has_usage == true) || (!ltog_lookup.empty())) {
                if (sut_debug_code & 0x4) {
                    std::cout << Indent(indent+2) << "ltog_lookup: " << std::hex << std::showbase << ltog_lookup << std::dec << std::endl;
                }
            }

            // Verify the UTLSrcPatVarSupport::GetLDomainPSelIdToDomainPSelIdLookup() API
            std::cout << Indent(indent+1) << "UTLSrcPatVarSupport::GetLDomainPSelIdToDomainPSelIdLookup() test for DomainId = " << ds_domain_id << std::endl;
            std::vector<unsigned int> ltog_domain_lookup = src_pat_support.GetLDomainPSelIdToDomainPSelIdLookup();
            CHECK_EQUAL(PatDomainData.NumLtoGDomainPSelIds, ltog_domain_lookup.size());
            if ((has_usage == true) || (!ltog_domain_lookup.empty())) {
                if (sut_debug_code & 0x4) {
                    std::cout << Indent(indent+2) << "ltog_domain_lookup: " << std::hex << std::showbase << ltog_domain_lookup << std::dec << std::endl;
                }
                // Check to make sure the DomainPSelIds contains PSelId which are part of LtoGLookup
                for (std::vector<unsigned int>::const_iterator ltog_dgiter = ltog_domain_lookup.begin(); ltog_dgiter != ltog_domain_lookup.end(); ++ltog_dgiter) {
                    UTLDomainPatSelIdSupport dpselid(*ltog_dgiter);
                    CHECK_EQUAL(true, dpselid.Valid());
                    std::vector<UTLDomainPatSelIdSupport::DomainPatSelIdStruct> domainPatSelIds;
                    dpselid.GetPatSelIds(domainPatSelIds);
                    // Verify UTLDomainPatSelIdSupport.GetPatSelIds(domainPatSelIds) (Number of records = NumDomains)
                    CHECK_EQUAL(PatDomainData.NumDataRatio, domainPatSelIds.size());
                    // PENDING: Verifying the data returned in domainPatSelIds
                    // Verify UTLDomainPatSelIdSupport.GetPatSelIds(digSlice, patSelIdSupport) (Number of records = DataRatio)
                    for (int dr_index = 0; dr_index < PatDomainData.NumDataRatio; ++dr_index) {
                        PatternPerDataRatio_t* DataRatioDataPtr = (PatDomainData.DataRatioDataArray != NULL) ? PatDomainData.DataRatioDataArray[dr_index] : NULL;
                        CHECK(DataRatioDataPtr != NULL);
                        if (DataRatioDataPtr == NULL) continue;
                        PatternPerDataRatio_t& DataRatioData = *DataRatioDataPtr;
                        UTLDigitalSlice data_ratio_ds(ds_domain_id, DataRatioData.DataRatio);
                        std::vector<unsigned int> patSelIdSupport;
                        dpselid.GetPatSelIds(data_ratio_ds, patSelIdSupport);
                        CHECK_EQUAL(DataRatioData.DataRatio, patSelIdSupport.size());
                        for (std::vector<unsigned int>::const_iterator pselid_iter = patSelIdSupport.begin(); pselid_iter != patSelIdSupport.end(); ++pselid_iter) {
                            unsigned int dr_pselid = *pselid_iter;
                            std::vector<unsigned int>::const_iterator find_iter = std::find(ltog_lookup.begin(), ltog_lookup.end(), dr_pselid);
                            CHECK(find_iter != ltog_lookup.end());
                        }
                    }
                }
            }

            // Verify UTLSrcPatVarSupport::GetPatSelIdsByDomain() API
            std::cout << Indent(indent+1) << "UTLSrcPatVarSupport::GetPatSelIdsByDomain() test for DomainId = " << ds_domain_id << std::endl;
            std::set<unsigned int> domainPatSelIdSupport;
            src_pat_support.GetPatSelIdsByDomain(domainPatSelIdSupport);
            CHECK_EQUAL(PatDomainData.NumDomainPSelIds, domainPatSelIdSupport.size());
            if ((has_usage == true) || (!domainPatSelIdSupport.empty())) {
                if (sut_debug_code & 0x4) {
                    std::cout << Indent(indent+2) << "domainPatSelIdSupport: " << std::hex << std::showbase << domainPatSelIdSupport << std::dec << std::endl;
                }
                // Verify that they are part of ltog_domain_lookup
                for (std::set<unsigned int>::const_iterator dpselid_iter = domainPatSelIdSupport.begin(); dpselid_iter != domainPatSelIdSupport.end(); ++dpselid_iter) {
                    unsigned int domain_pselid = *dpselid_iter;
                    std::vector<unsigned int>::const_iterator find_iter = std::find(ltog_domain_lookup.begin(), ltog_domain_lookup.end(), domain_pselid);
                    CHECK(find_iter != ltog_domain_lookup.end());
                }
            }

            if (PatDomainData.NumDomainPSelIds > 0) {
                CHECK(PatDomainData.DomainPSelDataArray != NULL);
                if (PatDomainData.DomainPSelDataArray == NULL) continue;
            }

            // Verify UTLSrcPatVarSupport::GetVectorPatSelIdsByDomain() API
            std::cout << Indent(indent+1) << "UTLSrcPatVarSupport::GetVectorPatSelIdsByDomain() test for DomainId = " << ds_domain_id << std::endl;
            for (int block_index = 0; block_index < PatDomainData.NumDomainBlocks; ++block_index) {
                std::vector<unsigned int> domainPatSelIdSupportVector;
                src_pat_support.GetVectorPatSelIdsByDomain(block_index, domainPatSelIdSupportVector);
                CHECK_EQUAL((has_usage == false), domainPatSelIdSupportVector.empty());
                if ((has_usage == true) || (!domainPatSelIdSupportVector.empty())) {
                    if (sut_debug_code & 0x4) {
                        std::cout << Indent(indent+2) << "domainPatSelIdSupportVector[" << block_index << "]: " << domainPatSelIdSupportVector << std::endl;
                    }
                    PatternPerBlockData_t* DomainBlockDataPtr = (PatDomainData.DomainPSelDataArray != NULL) ? PatDomainData.DomainPSelDataArray[block_index] : NULL;
                    CHECK(DomainBlockDataPtr != NULL);
                    if (DomainBlockDataPtr == NULL) continue;
                    PatternPerBlockData_t& DomainBlockData = *DomainBlockDataPtr;
                    int domain_vector_size = domainPatSelIdSupportVector.size();
                    CHECK(domain_vector_size >= 20);
                    CHECK(DomainBlockData.First10Ids != NULL);
                    if (DomainBlockData.First10Ids == NULL) continue;
                    unsigned int* domain_vector_data = domainPatSelIdSupportVector.data();
                    for (int ii = 0; ii < 10; ++ii) {
                        CHECK_EQUAL(DomainBlockData.First10Ids[ii], domain_vector_data[ii]);
                    }
                    CHECK(DomainBlockData.Last10Ids != NULL);
                    if (DomainBlockData.Last10Ids == NULL) continue;
                    for (int ii = 0; ii < 10; ++ii) {
                        CHECK_EQUAL(DomainBlockData.Last10Ids[ii], domain_vector_data[domain_vector_size - 10 + ii]);
                    }
                }
            } // for (int block_index = 0; ...)
        } // if (last_domain_index != domain_index)

        // Find the data for current digial slice
        int dr_index = -1;
        for (int ii = 0; ii < PatDomainData.NumDataRatio; ++ii) {
            PatternPerDataRatio_t* DataRatioDataPtr = (PatDomainData.DataRatioDataArray != NULL) ? PatDomainData.DataRatioDataArray[ii] : NULL;
            CHECK(DataRatioDataPtr != NULL);
            if (DataRatioDataPtr == NULL) continue;
            if (ds_data_ratio == DataRatioDataPtr->DataRatio) {
                dr_index = ii;
                break;
            }
        }
        CHECK(dr_index != -1);
        if (dr_index == -1) continue;
        PatternPerDataRatio_t* DataRatioDataPtr = (PatDomainData.DataRatioDataArray != NULL) ? PatDomainData.DataRatioDataArray[dr_index] : NULL;
        CHECK(DataRatioDataPtr != NULL);
        if (DataRatioDataPtr == NULL) continue;
        PatternPerDataRatio_t& DataRatioData = *DataRatioDataPtr;

        // Verify UTLSrcPatVarSupport::GetPatSelIdsBySlice() API
        std::cout << Indent(indent+1) << "UTLSrcPatVarSupport::GetPatSelIdsBySlice() test for DomainId = " << ds_domain_id << ", DataRatio = " << ds_data_ratio << std::endl;
        std::set<unsigned int> patSelIdSupport;
        src_pat_support.GetPatSelIdsBySlice(ds, patSelIdSupport);
        CHECK_EQUAL(DataRatioData.NumPSelIds, patSelIdSupport.size());
        if ((has_usage == true) || (!patSelIdSupport.empty())) {
            if (sut_debug_code & 0x4) {
                std::cout << Indent(indent+2) << "patSelIdSupport: " << std::hex << std::showbase << patSelIdSupport << std::dec << std::endl;
            }
            CHECK_EQUAL(DataRatioData.NumDataRatioBlocks, src_pat_support.GetNumDigitalSliceBlocks(ds));
            CHECK(DataRatioData.PSelDataArray != NULL);
            if (DataRatioData.PSelDataArray == NULL) continue;
            // Verify UTLSrcPatVarSupport::GetVectorPatSelIdsBySlice() API
            std::cout << Indent(indent+1) << "UTLSrcPatVarSupport::GetVectorPatSelIdsBySlice() test for DomainId = " << ds_domain_id << ", DataRatio = " << ds_data_ratio << std::endl;
            for (int block_index = 0; block_index < DataRatioData.NumDataRatioBlocks; ++block_index) {
                std::vector<unsigned int> patSelIdSupportVector;
                src_pat_support.GetVectorPatSelIdsBySlice(ds, block_index, patSelIdSupportVector);
                if ((has_usage == true) || (!patSelIdSupportVector.empty())) {
                    if (sut_debug_code & 0x4) {
                        std::cout << Indent(indent+3) << "patSelIdSupportVector[" << block_index << "]: " << patSelIdSupportVector << std::endl;
                    }
                    PatternPerBlockData_t* DataRatioBlockDataPtr = DataRatioData.PSelDataArray[block_index];
                    CHECK(DataRatioBlockDataPtr != NULL);
                    if (DataRatioBlockDataPtr == NULL) continue;
                    PatternPerBlockData_t& DataRatioBlockData = *DataRatioBlockDataPtr;
                    int dr_vector_size = patSelIdSupportVector.size();
                    CHECK(dr_vector_size >= 20);
                    CHECK(DataRatioBlockData.First10Ids != NULL);
                    if (DataRatioBlockData.First10Ids == NULL) continue;
                    unsigned int* dr_vector_data = patSelIdSupportVector.data();
                    for (int ii = 0; ii < 10; ++ii) {
                        CHECK_EQUAL(DataRatioBlockData.First10Ids[ii], dr_vector_data[ii]);
                    }
                    CHECK(DataRatioBlockData.Last10Ids != NULL);
                    if (DataRatioBlockData.Last10Ids == NULL) continue;
                    for (int ii = 0; ii < 10; ++ii) {
                        CHECK_EQUAL(DataRatioBlockData.Last10Ids[ii], dr_vector_data[dr_vector_size - 10 + ii]);
                    }
                }
            } // for (int block_index = 0; ...)
        } // if ((has_usage == true) || (!patSelIdSupportVector.empty()))
    } // for (ds_iter.Begin(); ...)
} // CheckPatternPSelIdUsage()

// ---------------------------------------------------------------------------

// Note: m_details and testResults_ are UnitTest::Test class member data or member function parameters.
//       Passing them as parameters allows the CHECK macros to be used inside ValidateHsioIterator () which
//       is not a member of UnitTest::Test.
static void CheckPatternDirIdUsage(int indent, int pat_index, const UTLPatternSupport& pat_support, const UnitTest::TestDetails& m_details, UnitTest::TestResults& testResults_)
{
    CHECK(pat_support.Valid() == true);
    CHECK((pat_index >= 0) && (pat_index < NumPatternValidationData));
    PatternDataRatioValidationStruct& PatRecord = PatternValidationData[pat_index];
    bool has_usage = PatRecord.HasDirId;
    std::cout << Indent(indent) << "Checking for " << (has_usage ? "VALID" : "NO") << " DirId support for Pattern: " << pat_support.GetName() << std::endl;
    int num_domains = pat_support.GetNumDomains();
    CHECK_EQUAL(PatRecord.NumDomains, num_domains);

    CHECK(PatRecord.DomainDataArray != NULL);
    if (PatRecord.DomainDataArray == NULL) return;

    int last_domain_index = -1;
    UTLDigitalSliceIter ds_iter = pat_support.GetDigitalSliceIter();
    for (ds_iter.Begin(); !ds_iter.End(); ++ds_iter) {
        // Use the ds_iter to get digital slice information
        UTLDigitalSlice ds(*ds_iter);
        int ds_domain_id = ds.GetDomainId();
        int ds_data_ratio = ds.GetDataRatio();

        UTLSrcPatVarSupport src_pat_support = pat_support.GetSourcePatternVar(ds);
        CHECK(src_pat_support.Valid() == true);

        // Find the domain_index for the current digital slice
        int domain_index = -1;
        for (int ii = 0; ii < PatRecord.NumDomains; ++ii) {
            PatternDomainData_t* PatDomainDataPtr = PatRecord.DomainDataArray[ii];
            if (PatDomainDataPtr != NULL) {
                if (PatDomainDataPtr->DomainId == ds_domain_id) {
                    domain_index = ii;
                    break; // found the domain_index
                }
            }
        }
        CHECK(domain_index != -1);
        if (domain_index == -1) continue;
        PatternDomainData_t* PatDomainDataPtr = PatRecord.DomainDataArray[domain_index];
        CHECK(PatDomainDataPtr != NULL);
        if (PatDomainDataPtr == NULL) continue;
        PatternDomainData_t& PatDomainData = *PatDomainDataPtr;
        CHECK_EQUAL(PatDomainData.DomainId, ds_domain_id);
        // Verify the number of data ratios within the domain is correct
        CHECK(PatDomainData.NumDataRatio > 0);
        CHECK_EQUAL(PatDomainData.NumDataRatio, src_pat_support.GetNumDataRatio());
        CHECK(PatDomainData.DataRatioDataArray != NULL);
        if (PatDomainData.DataRatioDataArray == NULL) continue;

        // Domain Id opeartion are same for all the slices within the domain, hence perform only on 1st slice of that domain
        if (last_domain_index != domain_index) {
            last_domain_index = domain_index;

            // Verify the UTLSrcPatVarSupport::GetPatternSize() API
            std::cout << Indent(indent+1) << "UTLSrcPatVarSupport::GetPatternSize() test for DomainId = " << ds_domain_id << std::endl;
            int num_domain_vecs = src_pat_support.GetPatternSize();
            CHECK_EQUAL(PatDomainData.NumVecs, num_domain_vecs);

            // Verify the UTLSrcPatVarSupport::GetNumBlocks() API
            std::cout << Indent(indent+1) << "UTLSrcPatVarSupport::GetNumBlocks() test for DomainId = " << ds_domain_id << std::endl;
            int num_domain_blocks = src_pat_support.GetNumBlocks();
            CHECK_EQUAL(PatDomainData.NumDomainBlocks, num_domain_blocks);

            // Verify the UTLSrcPatVarSupport::GetLDirIdToDirIdLookup() API
            std::cout << Indent(indent+1) << "UTLSrcPatVarSupport::GetLDirIdToDirIdLookup() test for DomainId = " << ds_domain_id << std::endl;
            std::vector<unsigned int> ltog_lookup = src_pat_support.GetLDirIdToDirIdLookup();
            CHECK_EQUAL(PatDomainData.NumLtoGDirIds, ltog_lookup.size());
            if ((has_usage == true) || (!ltog_lookup.empty())) {
                if (sut_debug_code & 0x8) {
                    std::cout << Indent(indent+2) << "ltog_lookup: " << std::hex << std::showbase << ltog_lookup << std::dec << std::endl;
                }
            }

            // Verify the UTLSrcPatVarSupport::GetLDomainDirIdToDomainDirIdLookup() API
            std::cout << Indent(indent+1) << "UTLSrcPatVarSupport::GetLDomainDirIdToDomainDirIdLookup() test for DomainId = " << ds_domain_id << std::endl;
            std::vector<unsigned int> ltog_domain_lookup = src_pat_support.GetLDomainDirIdToDomainDirIdLookup();
            CHECK_EQUAL(PatDomainData.NumLtoGDomainDirIds, ltog_domain_lookup.size());
            if ((has_usage == true) || (!ltog_domain_lookup.empty())) {
                if (sut_debug_code & 0x8) {
                    std::cout << Indent(indent+2) << "ltog_domain_lookup: " << std::hex << std::showbase << ltog_domain_lookup << std::dec << std::endl;
                }
                // Check to make sure the DomainDirIds contains DirIds which are part of LtoGLookup
                for (std::vector<unsigned int>::const_iterator ltog_dgiter = ltog_domain_lookup.begin(); ltog_dgiter != ltog_domain_lookup.end(); ++ltog_dgiter) {
                    UTLDomainDirIdSupport ddirid(*ltog_dgiter);
                    CHECK_EQUAL(true, ddirid.Valid());
                    std::vector<UTLDomainDirIdSupport::DomainDirIdStruct> domainDirIds;
                    ddirid.GetDirIds(domainDirIds);
                    // Verify UTLDomainDirIdSupport.GetDirIds(domainDirIds) (Number of records = NumDomains)
                    CHECK_EQUAL(PatDomainData.NumDataRatio, domainDirIds.size());
                    // PENDING: Verifying the data returned in domainDirIds
                    // Verify UTLDomainDirIdSupport.GetDirIds(digSlice, dirIdSupport) (Number of records = DataRatio)
                    for (int dr_index = 0; dr_index < PatDomainData.NumDataRatio; ++dr_index) {
                        PatternPerDataRatio_t* DataRatioDataPtr = (PatDomainData.DataRatioDataArray != NULL) ? PatDomainData.DataRatioDataArray[dr_index] : NULL;
                        CHECK(DataRatioDataPtr != NULL);
                        if (DataRatioDataPtr == NULL) continue;
                        PatternPerDataRatio_t& DataRatioData = *DataRatioDataPtr;
                        UTLDigitalSlice data_ratio_ds(ds_domain_id, DataRatioData.DataRatio);
                        std::vector<unsigned int> dirIdSupport;
                        ddirid.GetDirIds(data_ratio_ds, dirIdSupport);
                        CHECK_EQUAL(DataRatioData.DataRatio, dirIdSupport.size());
                        for (std::vector<unsigned int>::const_iterator dirid_iter = dirIdSupport.begin(); dirid_iter != dirIdSupport.end(); ++dirid_iter) {
                            unsigned int dr_dirid = *dirid_iter;
                            std::vector<unsigned int>::const_iterator find_iter = std::find(ltog_lookup.begin(), ltog_lookup.end(), dr_dirid);
                            CHECK(find_iter != ltog_lookup.end());
                        }
                    }
                }
            }

            // Verify UTLSrcPatVarSupport::GetDirIdsByDomain() API
            std::cout << Indent(indent+1) << "UTLSrcPatVarSupport::GetDirIdsByDomain() test for DomainId = " << ds_domain_id << std::endl;
            std::set<unsigned int> domainDirIdSupport;
            src_pat_support.GetDirIdsByDomain(domainDirIdSupport);
            CHECK_EQUAL(PatDomainData.NumDomainDirIds, domainDirIdSupport.size());
            if ((has_usage == true) || (!domainDirIdSupport.empty())) {
                if (sut_debug_code & 0x8) {
                    std::cout << Indent(indent+2) << "domainDirIdSupport: " << std::hex << std::showbase << domainDirIdSupport << std::dec << std::endl;
                }
                // Verify that they are part of ltog_domain_lookup
                for (std::set<unsigned int>::const_iterator ddirid_iter = domainDirIdSupport.begin(); ddirid_iter != domainDirIdSupport.end(); ++ddirid_iter) {
                    unsigned int domain_dirid = *ddirid_iter;
                    std::vector<unsigned int>::const_iterator find_iter = std::find(ltog_domain_lookup.begin(), ltog_domain_lookup.end(), domain_dirid);
                    CHECK(find_iter != ltog_domain_lookup.end());
                }
            }

            if (PatDomainData.NumDomainDirIds > 0) {
                CHECK(PatDomainData.DomainDirDataArray != NULL);
                if (PatDomainData.DomainDirDataArray == NULL) continue;
            }

            // Verify UTLSrcPatVarSupport::GetVectorDirIdsByDomain() API
            std::cout << Indent(indent+1) << "UTLSrcPatVarSupport::GetVectorDirIdsByDomain() test for DomainId = " << ds_domain_id << std::endl;
            for (int block_index = 0; block_index < PatDomainData.NumDomainBlocks; ++block_index) {
                std::vector<unsigned int> domainDirIdsSupportVector;
                src_pat_support.GetVectorDirIdsByDomain(block_index, domainDirIdsSupportVector);
                CHECK_EQUAL((has_usage == false), domainDirIdsSupportVector.empty());
                if ((has_usage == true) || (!domainDirIdsSupportVector.empty())) {
                    if (sut_debug_code & 0x8) {
                        std::cout << Indent(indent+2) << "domainDirIdsSupportVector[" << block_index << "]: " << domainDirIdsSupportVector << std::endl;
                    }
                    PatternPerBlockData_t* DomainBlockDataPtr = (PatDomainData.DomainDirDataArray != NULL) ? PatDomainData.DomainDirDataArray[block_index] : NULL;
                    CHECK(DomainBlockDataPtr != NULL);
                    if (DomainBlockDataPtr == NULL) continue;
                    PatternPerBlockData_t& DomainBlockData = *DomainBlockDataPtr;
                    int domain_vector_size = domainDirIdsSupportVector.size();
                    CHECK(domain_vector_size >= 20);
                    CHECK(DomainBlockData.First10Ids != NULL);
                    if (DomainBlockData.First10Ids == NULL) continue;
                    unsigned int* domain_vector_data = domainDirIdsSupportVector.data();
                    for (int ii = 0; ii < 10; ++ii) {
                        CHECK_EQUAL(DomainBlockData.First10Ids[ii], domain_vector_data[ii]);
                    }
                    CHECK(DomainBlockData.Last10Ids != NULL);
                    if (DomainBlockData.Last10Ids == NULL) continue;
                    for (int ii = 0; ii < 10; ++ii) {
                        CHECK_EQUAL(DomainBlockData.Last10Ids[ii], domain_vector_data[domain_vector_size - 10 + ii]);
                    }
                }
            } // for (int block_index = 0; ...)
        } // if (last_domain_index != domain_index)

        // Find the data for current digial slice
        int dr_index = -1;
        for (int ii = 0; ii < PatDomainData.NumDataRatio; ++ii) {
            PatternPerDataRatio_t* DataRatioDataPtr = (PatDomainData.DataRatioDataArray != NULL) ? PatDomainData.DataRatioDataArray[ii] : NULL;
            CHECK(DataRatioDataPtr != NULL);
            if (DataRatioDataPtr == NULL) continue;
            if (ds_data_ratio == DataRatioDataPtr->DataRatio) {
                dr_index = ii;
                break;
            }
        }
        CHECK(dr_index != -1);
        if (dr_index == -1) continue;
        PatternPerDataRatio_t* DataRatioDataPtr = (PatDomainData.DataRatioDataArray != NULL) ? PatDomainData.DataRatioDataArray[dr_index] : NULL;
        CHECK(DataRatioDataPtr != NULL);
        if (DataRatioDataPtr == NULL) continue;
        PatternPerDataRatio_t& DataRatioData = *DataRatioDataPtr;

        // Verify UTLSrcPatVarSupport::GetDirIdsBySlice() API
        std::cout << Indent(indent+1) << "UTLSrcPatVarSupport::GetDirIdsBySlice() test for DomainId = " << ds_domain_id << ", DataRatio = " << ds_data_ratio << std::endl;
        std::set<unsigned int> dirIdSupport;
        src_pat_support.GetDirIdsBySlice(ds, dirIdSupport);
        CHECK_EQUAL(DataRatioData.NumDirIds, dirIdSupport.size());
        if ((has_usage == true) || (!dirIdSupport.empty())) {
            if (sut_debug_code & 0x8) {
                std::cout << Indent(indent+2) << "dirIdSupport: " << std::hex << std::showbase << dirIdSupport << std::dec << std::endl;
            }
            CHECK_EQUAL(DataRatioData.NumDataRatioBlocks, src_pat_support.GetNumDigitalSliceBlocks(ds));
            CHECK(DataRatioData.DirDataArray != NULL);
            if (DataRatioData.DirDataArray == NULL) continue;
            // Verify UTLSrcPatVarSupport::GetVectorDirIdsBySlice() API
            std::cout << Indent(indent+1) << "UTLSrcPatVarSupport::GetVectorDirIdsBySlice() test for DomainId = " << ds_domain_id << ", DataRatio = " << ds_data_ratio << std::endl;
            for (int block_index = 0; block_index < DataRatioData.NumDataRatioBlocks; ++block_index) {
                std::vector<unsigned int> dirIdSupportVector;
                src_pat_support.GetVectorDirIdsBySlice(ds, block_index, dirIdSupportVector);
                if ((has_usage == true) || (!dirIdSupportVector.empty())) {
                    if (sut_debug_code & 0x8) {
                        std::cout << Indent(indent+3) << "dirIdSupportVector[" << block_index << "]: " << dirIdSupportVector << std::endl;
                    }
                    PatternPerBlockData_t* DataRatioBlockDataPtr = DataRatioData.DirDataArray[block_index];
                    CHECK(DataRatioBlockDataPtr != NULL);
                    if (DataRatioBlockDataPtr == NULL) continue;
                    PatternPerBlockData_t& DataRatioBlockData = *DataRatioBlockDataPtr;
                    int dr_vector_size = dirIdSupportVector.size();
                    CHECK(dr_vector_size >= 20);
                    CHECK(DataRatioBlockData.First10Ids != NULL);
                    if (DataRatioBlockData.First10Ids == NULL) continue;
                    unsigned int* dr_vector_data = dirIdSupportVector.data();
                    for (int ii = 0; ii < 10; ++ii) {
                        CHECK_EQUAL(DataRatioBlockData.First10Ids[ii], dr_vector_data[ii]);
                    }
                    CHECK(DataRatioBlockData.Last10Ids != NULL);
                    if (DataRatioBlockData.Last10Ids == NULL) continue;
                    for (int ii = 0; ii < 10; ++ii) {
                        CHECK_EQUAL(DataRatioBlockData.Last10Ids[ii], dr_vector_data[dr_vector_size - 10 + ii]);
                    }
                }
            } // for (int block_index = 0; ...)
        } // if ((has_usage == true) || (!dirIdSupportVector.empty()))
    } // for (ds_iter.Begin(); ...)
} // CheckPatternDirIdUsage()

// ---------------------------------------------------------------------------

//============================================================================
// Test UTLSrcPatVarSupport API test operation
//============================================================================
TEST(UTLSrcPatVarSupportAPITest)
{
    int indent = 0;
    std::cout << std::endl;
    std::cout << Indent(indent) << "Start of UTLSrcPatVarSupport API Test" << std::endl;

    if (sut_debug_code & 0x1) {
        std::cout << Indent(indent) << "NumPatternValidationData: " << NumPatternValidationData << std::endl;
        for (int ii = 0; ii < NumPatternValidationData; ++ii) {
            DebugPatternDataRatioValidationStruct(indent+1, ii);
        }
    } // if (sut_debug_code & 0x1)

    //
    //  [x] Model support (UTLSrcPatVarSupport) API test
    //      [x] void GetDirIdsByDomain (std::set<unsigned int>& domainDirIdSupport) const;
    //      [x] void GetVectorDirIdsByDomain (int blockNum, std::vector<unsigned int>& domainDirIdsSupport) const;
    //      [x] void GetDirIdsBySlice (const UTLDigitalSlice& digSlice, std::set<unsigned int>& dirIdSupport) const;
    //      [x] void GetVectorDirIdsBySlice (const UTLDigitalSlice& digSlice, int blockNum, std::vector<unsigned int>& dirIdSupport) const;
    //      [x] std::vector<unsigned int> GetLDirIdToDirIdLookup() const;
    //      [x] std::vector<unsigned int> GetLDomainDirIdToDomainDirIdLookup() const;
    //
    //      [x] void GetPatSelIdsByDomain (std::set<unsigned int>& domainPatSelIdSupport) const;
    //      [x] void GetVectorPatSelIdsByDomain (int blockNum, std::vector<unsigned int>& domainPatSelIdSupport) const;
    //      [x] void GetPatSelIdsBySlice (const UTLDigitalSlice& digSlice, std::set<unsigned int>& patSelIdSupport) const;
    //      [x] void GetVectorPatSelIdsBySlice (const UTLDigitalSlice& digSlice, int blockNum, std::vector<unsigned int>& patSelIdSupport) const;
    //      [x] std::vector<unsigned int> GetLPSelIdToPSelIdLookup() const;
    //      [x] std::vector<unsigned int> GetLDomainPSelIdToDomainPSelIdLookup() const;
    //
    //      [x] void GetGWidsByDomain (std::set<unsigned int>& domainGWidSupport) const;
    //      [x] void GetVectorGWidsByDomain (int blockNum, std::vector<unsigned int>& domainGWidSupport) const;
    //      [x] void GetGWidsBySlice (const UTLDigitalSlice& digSlice, std::set<unsigned int>& gwidSupport) const;
    //      [x] void GetVectorGWidsBySlice (const UTLDigitalSlice& digSlice, int blockNum, std::vector<unsigned int>& gwidSupport) const;
    //      [x] std::vector<unsigned int> GetLGWidToGWidLookup() const;
    //      [x] std::vector<unsigned int> GetLDomainGWidToDomainGWidLookup() const;
    //
    //      [x] int GetNumBlocks(UTL_SrcBlkType blk_type) const;
    //      [x] int GetNumDigitalSliceBlocks(const UTLDigitalSlice& digSlice, UTL_SrcBlkType blk_type) const;
    //      [x] int GetNumDataRatio() const;
    //      [x] int GetPatternSize(UTL_SrcBlkType blk_type) const;
    //

    std::cout << Indent(indent+1) << "Number of Patterns to validate: " << NumPatternValidationData << std::endl;
    for (int pat_index = 0; pat_index < NumPatternValidationData; ++pat_index) {
        std::cout << Indent(indent+1) << "Validating pattern[" << pat_index << "]: " << PatternValidationData[pat_index].PatName << std::endl;
        EVO_TIPattern *tipat_ptr = (EVO_TIPattern*)TR_FindSymbol(PatternValidationData[pat_index].PatName, EV_TI_PATTERN);
        CHECK(tipat_ptr != NULL);
        if (tipat_ptr == NULL) continue;
        CHECK_EQUAL(PatternValidationData[pat_index].NumDomains, tipat_ptr->GetNumDomains());

        for (int domain_index = 0; domain_index < PatternValidationData[pat_index].NumDomains; ++domain_index) {
            PatternLV* generic_patlv_ptr = tipat_ptr->GetGenericPatternLVI(domain_index);
            CHECK(generic_patlv_ptr != NULL);
            if (generic_patlv_ptr == NULL) continue;
            // prevent translation because of SUT environment (physical drivers are not present);
            generic_patlv_ptr->SetTranslationState(LV_TranslationNeeded);

            bool opened_session = false;
            WSVectorDataStorage* ws_ptr = generic_patlv_ptr->GetWSPtr(opened_session, true);
            CHECK_EQUAL(true, opened_session);
            CHECK(ws_ptr != NULL);
            CHECK_EQUAL(ws_ptr, generic_patlv_ptr->GetDataRatioWSPtr(1));
        } // for (int domain_index = 0; ...)

        UTLPatternSupport pat_support(tipat_ptr->GetTIPatternID());
        CHECK(pat_support.Valid() == true);

        if ((sut_debug_code & 0x00010000) != 0x00010000) {
            // Check pattern GWID usage
            CheckPatternGwidUsage(indent+2, pat_index, pat_support, m_details, testResults_);
        }
        if ((sut_debug_code & 0x00020000) != 0x00020000) {
            // Check pattern PSelId usage
            CheckPatternPSelIdUsage(indent+2, pat_index, pat_support, m_details, testResults_);
        }
        if ((sut_debug_code & 0x00040000) != 0x00040000) {
            // Check pattern DirId usage
            CheckPatternDirIdUsage(indent+2, pat_index, pat_support, m_details, testResults_);
        }
    } // for (int pat_index = 0; ...)

    for (int pat_index = 0; pat_index < NumPatternValidationData; ++pat_index) {
        EVO_TIPattern *tipat_ptr = (EVO_TIPattern*)TR_FindSymbol(PatternValidationData[pat_index].PatName, EV_TI_PATTERN);
        CHECK(tipat_ptr != NULL);
        if (tipat_ptr == NULL) continue;

        for (int domain_index = 0; domain_index < PatternValidationData[pat_index].NumDomains; ++domain_index) {
            PatternLV* generic_patlv_ptr = tipat_ptr->GetGenericPatternLVI(domain_index);
            CHECK(generic_patlv_ptr != NULL);
            if (generic_patlv_ptr == NULL) continue;

            CHECK_EQUAL(0, generic_patlv_ptr->CloseSession());
        } // for (int domain_index = 0; ...)
    }

    std::cout << "End of UTLSrcPatVarSupport API Test" << std::endl << std::endl;
}

// ---------------------------------------------------------------------------

#if 0
//============================================================================
// Test PatternLV DataRatio API operation
//============================================================================
TEST(PatternLVDataRatioAPITest)
{
    int indent = 0;
    std::cout << std::endl;
    std::cout << Indent(indent) << "Start of PatternLVDataRatio API Test" << std::endl;

    // ---------------------------------------------------------------------------
    // APIs for domain pattern select support (EVP_DomainPSelId)
    // ---------------------------------------------------------------------------

    // This method is used to return set of DomainPatSelId for the source pattern.
    // Use UTLDomainPatSelIdSupport to get per slice PatSelIds for given DomainPatSelId.
    // Returns empty set, for invalid source pattern or if pattern does not contain DomainPatSelId.
    void GetPatSelIdsByDomain(std::set<unsigned int>& domainPatSelIdSupport) const;

    // This method is used to return set of PatSelId for the given digital slice of the pattern.
    // Use UTLPatSelectSupport to get additional information for given PatSelId.
    // Returns empty set, for invalid source pattern, digital slice or if pattern does not contain PatSelId.
    void GetPatSelIdsBySlice (const UTLDigitalSlice& digSlice, std::set<unsigned int>& patSelIdSupport) const;

    // ---------------------------------------------------------------------------
    // APIs for domain direction id support (EVP_DomainDirId)
    // ---------------------------------------------------------------------------

    // This method is used to return set of DomainDirId for the source pattern.
    // Use UTLDomainDirIdSupport to get per slice DirIds for given DomainDirId.
    // Returns empty set, for invalid source pattern or if pattern does not contain DomainDirId.
    void GetDirIdsByDomain (std::set<unsigned int>& domainDirIdSupport) const;

    // This method is used to return set of DirId for the given digital slice of the pattern.
    // Use UTLDirIdSupport object to get additional information for given DirId.
    // Returns empty set, for invalid source pattern, digital slice or if pattern does not contain DirId.
    void GetDirIdsBySlice (const UTLDigitalSlice& digSlice, std::set<unsigned int>& diridSupport) const;

    // ---------------------------------------------------------------------------
    // APIs for domain global waveform id support (EVP_DomainGWID)
    // ---------------------------------------------------------------------------

    // This method is used to return set of DomainGWid for the source pattern.
    // Use UTLDomainGWidSupport to get per slice GWids for given DomainGWid.
    // Returns empty set, for invalid source pattern or if pattern does not contain DomainGWid.
    void GetGWidsByDomain (std::set<unsigned int>& domainGWidSupport) const;

    // This method is used to return set of GWid for the given digital slice of the pattern.
    // Use UTLGWidSupport object to get additional information for given GWid.
    // Returns empty set, for invalid source pattern, digital slice or if pattern does not contain GWid.
    void GetGWidsBySlice (const UTLDigitalSlice& digSlice, std::set<unsigned int>& gwidSupport) const;

    std::cout << "End of PatternLVDataRatio API Test" << std::endl << std::endl;
}
#endif

// ---------------------------------------------------------------------------

static void genereateWSData(UnitTest::TestResults& testResults_,
                            const UnitTest::TestDetails& m_details,
                            int indent,
                            const std::string& message,
                            WSVectorDataStorage* ws_ptr,
                            std::vector<unsigned int>& vector_gwid_data,
                            std::vector<unsigned int>& vector_pselid_data,
                            std::vector<unsigned int>& vector_dirid_data,
                            std::vector<unsigned int>& vector_domain_gwid_data,
                            std::vector<unsigned int>& vector_domain_pselid_data,
                            std::vector<unsigned int>& vector_domain_dirid_data)
{
    // genereateWSData (testResults_, m_details, ...);
    std::cout << Indent(indent) << "Generating " << message << std::endl;
    const int data_ratio = ws_ptr->GetDataRatio();
    const int num_dr_vecs = ws_ptr->GetNumVectors();
    const int num_user_vecs = num_dr_vecs / data_ratio;
    vector_gwid_data.resize  (num_dr_vecs, 0);
    vector_pselid_data.resize(num_dr_vecs, 0);
    vector_dirid_data.resize (num_dr_vecs, 0);
    if (data_ratio == 1) {
        vector_domain_gwid_data.resize  (num_dr_vecs, 0);
        vector_domain_pselid_data.resize(num_dr_vecs, 0);
        vector_domain_dirid_data.resize (num_dr_vecs, 0);
    }
    unsigned int *vector_gwid_data_array   = vector_gwid_data.data();
    unsigned int *vector_pselid_data_array = vector_pselid_data.data();
    unsigned int *vector_dirid_data_array  = vector_dirid_data.data();
    unsigned int *vector_domain_gwid_data_array   = (data_ratio == 1) ? vector_domain_gwid_data.data()   : NULL;
    unsigned int *vector_domain_pselid_data_array = (data_ratio == 1) ? vector_domain_pselid_data.data() : NULL;
    unsigned int *vector_domain_dirid_data_array  = (data_ratio == 1) ? vector_domain_dirid_data.data()  : NULL;
    std::vector<int> gwid_data(data_ratio, 0), dirid_data(data_ratio, 0);
    std::vector<unsigned int> pselid_data(data_ratio, 0);
    for (int dr_vec_index = 0; dr_vec_index < num_dr_vecs; dr_vec_index+=data_ratio) {
        if ((dr_vec_index % 8192) < data_ratio) {
            std::cout << Indent(indent + 1) << "Vector: " << dr_vec_index << "..." << std::endl;
        }
        for (int dr_index = 0; dr_index < data_ratio; ++dr_index) {
            int base_data = dr_vec_index + dr_index;
            gwid_data  [dr_index] = base_data;
            pselid_data[dr_index] = base_data + 0x100000;
            dirid_data [dr_index] = base_data + 0x200000;
            int data_index = dr_vec_index + dr_index;
            vector_gwid_data_array  [data_index] = gwid_data  [dr_index];
            vector_pselid_data_array[data_index] = pselid_data[dr_index];
            vector_dirid_data_array [data_index] = dirid_data [dr_index];
        }
        int vec_index = dr_vec_index / data_ratio; // workspace take user vector as index
        ws_ptr->SetGWID      (vec_index, gwid_data);
        ws_ptr->SetPSelNumber(vec_index, pselid_data);
        ws_ptr->SetDirId     (vec_index, dirid_data);
        if (data_ratio == 1) {
            vector_domain_gwid_data_array  [vec_index] = vec_index + 0x300000;
            vector_domain_pselid_data_array[vec_index] = vec_index + 0x400000;
            vector_domain_dirid_data_array [vec_index] = vec_index + 0x500000;
            ws_ptr->SetDomainGWID  (vec_index, vector_domain_gwid_data_array  [vec_index]);
            ws_ptr->SetDomainPSelId(vec_index, vector_domain_pselid_data_array[vec_index]);
            ws_ptr->SetDomainDirId (vec_index, vector_domain_dirid_data_array [vec_index]);
        }
    }
}

// ---------------------------------------------------------------------------

static void validateWSData(UnitTest::TestResults& testResults_,
                           const UnitTest::TestDetails& m_details,
                            int indent,
                           const std::string& message,
                           const WSVectorDataStorage* ws_ptr,
                           const std::vector<unsigned int>& vector_gwid_data,
                           const std::vector<unsigned int>& vector_pselid_data,
                           const std::vector<unsigned int>& vector_dirid_data,
                           const std::vector<unsigned int>& vector_domain_gwid_data,
                           const std::vector<unsigned int>& vector_domain_pselid_data,
                           const std::vector<unsigned int>& vector_domain_dirid_data)
{
    // validateWSData(testResults_, m_details, ...);
    std::cout << Indent(indent) << "Validating " << message << std::endl;
    const int data_ratio = ws_ptr->GetDataRatio();
    const int num_dr_vecs = ws_ptr->GetNumVectors();
    CHECK_EQUAL(vector_gwid_data.size(),   num_dr_vecs);
    CHECK_EQUAL(vector_pselid_data.size(), num_dr_vecs);
    CHECK_EQUAL(vector_dirid_data.size(),  num_dr_vecs);
    const unsigned int *vector_gwid_data_array   = vector_gwid_data.data();
    const unsigned int *vector_pselid_data_array = vector_pselid_data.data();
    const unsigned int *vector_dirid_data_array  = vector_dirid_data.data();
    const unsigned int *vector_domain_gwid_data_array   = NULL;
    const unsigned int *vector_domain_pselid_data_array = NULL;
    const unsigned int *vector_domain_dirid_data_array  = NULL;
    if (data_ratio == 1) {
        CHECK_EQUAL(vector_domain_gwid_data.size(),   num_dr_vecs);
        CHECK_EQUAL(vector_domain_pselid_data.size(), num_dr_vecs);
        CHECK_EQUAL(vector_domain_dirid_data.size(),  num_dr_vecs);
        vector_domain_gwid_data_array   = vector_domain_gwid_data.data();
        vector_domain_pselid_data_array = vector_domain_pselid_data.data();
        vector_domain_dirid_data_array  = vector_domain_dirid_data.data();
    }
    std::vector<int> gwids(data_ratio, 0), dirids(data_ratio, 0);
    std::vector<unsigned int> pselids(data_ratio, 0);
    for (int dr_vec_index = 0; dr_vec_index < num_dr_vecs; dr_vec_index+=data_ratio) {
        if ((dr_vec_index % 8192) < data_ratio) {
            std::cout << Indent(indent + 1) << "Vector: " << dr_vec_index << "..." << std::endl;
        }
        int vec_index = dr_vec_index / data_ratio; // workspace take user vector as index
        ws_ptr->GetGWID      (vec_index, gwids);
        ws_ptr->GetPSelNumber(vec_index, pselids);
        ws_ptr->GetDirId     (vec_index, dirids);
        CHECK_EQUAL(gwids.size(),   data_ratio);
        CHECK_EQUAL(pselids.size(), data_ratio);
        CHECK_EQUAL(dirids.size(),  data_ratio);
        for (int dr_index = 0; dr_index < data_ratio; ++dr_index) {
            int data_index = vec_index*data_ratio + dr_index;
            CHECK_EQUAL(gwids  [dr_index], vector_gwid_data_array  [data_index]);
            CHECK_EQUAL(pselids[dr_index], vector_pselid_data_array[data_index]);
            CHECK_EQUAL(dirids [dr_index], vector_dirid_data_array [data_index]);
        }
        if (data_ratio == 1) {
            int domain_gwid    = ws_ptr->GetDomainGWID  (vec_index);
            int domain_pselids = ws_ptr->GetDomainPSelId(vec_index);
            int domain_dirids  = ws_ptr->GetDomainDirId (vec_index);
            CHECK_EQUAL(domain_gwid,    vector_domain_gwid_data_array  [vec_index]);
            CHECK_EQUAL(domain_pselids, vector_domain_pselid_data_array[vec_index]);
            CHECK_EQUAL(domain_dirids,  vector_domain_dirid_data_array [vec_index]);
        }
    }
}

// ---------------------------------------------------------------------------

//============================================================================
// Test PatternDataRatio Workspace API operation
//============================================================================
TEST(PatternDataRatioWorkspaceAPITest)
{
    int indent = 0;
    std::cout << std::endl;
    std::cout << Indent(indent) << "Start of PatternDataRatio Workspace API Test" << std::endl;

    //
    //  [x] Workspace API test
    //
    //      // Get/Set APIs for GWID (Global Waveform Id) data
    //      [x] int GetGWID(int vector_number, std::vector<int>& gwids) const;
    //      [x] int SetGWID(int vector_number, const std::vector<int>& gwids);
    //      [x] int GetGWIDArray(int block_num, std::vector<unsigned int> &data_array) const;
    //
    //      // Get/Set APIs for Pattern Select data
    //      [x] int GetPSelNumber(int vector_number, std::vector<int>& psel_ids) const;
    //      [x] int SetPSelNumber(int vector_number, const std::vector<int>& psel_ids);
    //      [x] int GetPSelIdArray(int block_num, std::vector<unsigned int> &data_array) const;
    //
    //      // Get/Set APIs for Direction Id data
    //      [x] int GetDirId(int vector_number, std::vector<int>& dir_ids) const;
    //      [x] int SetDirId(int vector_number, const std::vector<int>& dir_ids);
    //      [x] int GetDirIdArray(int block_num, std::vector<unsigned int> &data_array) const;
    //
    //      // Get/Set APIs for Domain GWID data
    //      [x] int SetDomainGWID(int vector_number, int data_id);
    //      [x] int GetDomainGWID(int vector_number) const;
    //      [x] int GetDomainGWIDArray(int block_num, std::vector<unsigned int> &data_array) const;
    //
    //      // Get/Set APIs for Domain Pattern Select data
    //      [x] int SetDomainPSelId(int vector_number, int data_id);
    //      [x] int GetDomainPSelId(int vector_number) const;
    //      [x] int GetDomainPSelArray(int block_num, std::vector<unsigned int> &data_array) const;
    //
    //      // Get/Set APIs for Domain Direction Id data
    //      [x] int SetDomainDirId(int vector_number, int data_id);
    //      [x] int GetDomainDirId(int vector_number) const;
    //      [x] int GetDomainDirIdArray(int block_num, std::vector<unsigned int> &data_array) const;
    // 
    //      // Insert/Delete of vectors from workspace (verified via corresponding PatternLV APIs)
    //      [x] int InsertVector(int vector_number, int num_vectors = 1);
    //      [x] int DeleteVector(int vector_number, int num_vectors = 1);
    //

    EVO_TIPattern *tipat_ptr = (EVO_TIPattern*)TR_FindSymbol("Pat_DR2211_1", EV_TI_PATTERN);
    CHECK(tipat_ptr != NULL);
    if (tipat_ptr == NULL) return;
    CHECK_EQUAL(1, tipat_ptr->GetNumDomains());

    PatternLV* generic_patlv_ptr = tipat_ptr->GetGenericPatternLVI(0);
    CHECK(generic_patlv_ptr != NULL);
    if (generic_patlv_ptr == NULL) return;
    // prevent translation because of SUT environment (physical drivers are not present);
    generic_patlv_ptr->SetTranslationState(LV_TranslationNeeded);

    bool opened_session = false;
    WSVectorDataStorage* dr1_ws_ptr = generic_patlv_ptr->GetWSPtr(opened_session, true);
    CHECK_EQUAL(true, opened_session);
    CHECK(dr1_ws_ptr != NULL);
    CHECK_EQUAL(dr1_ws_ptr, generic_patlv_ptr->GetDataRatioWSPtr(1));
    WSVectorDataStorage* dr2_ws_ptr = generic_patlv_ptr->GetDataRatioWSPtr(2);
    CHECK(dr2_ws_ptr != NULL);
    CHECK(dr2_ws_ptr != dr1_ws_ptr);

    int dr1_data_ratio = dr1_ws_ptr->GetDataRatio();
    int dr2_data_ratio = dr2_ws_ptr->GetDataRatio();
    CHECK_EQUAL(dr1_data_ratio, 1);
    CHECK_EQUAL(dr2_data_ratio, 2);

    CHECK_EQUAL(dr1_ws_ptr->GetNumBlocks(), 4);
    CHECK_EQUAL(dr2_ws_ptr->GetNumBlocks(), 7);

    CHECK_EQUAL(dr1_ws_ptr->GetNumVectors(), 27400);
    CHECK_EQUAL(dr2_ws_ptr->GetNumVectors(), 27400*2);

    std::vector<unsigned int> dr1_vector_gwid_data, dr1_vector_pselid_data, dr1_vector_dirid_data, dr1_vector_domain_gwid_data, dr1_vector_domain_pselid_data, dr1_vector_domain_dirid_data;
    std::vector<unsigned int> dr2_vector_gwid_data, dr2_vector_pselid_data, dr2_vector_dirid_data, dr2_dummy_domain_data;
    genereateWSData(testResults_, m_details, indent+1, "DR1 Data Generation", dr1_ws_ptr, dr1_vector_gwid_data, dr1_vector_pselid_data, dr1_vector_dirid_data, dr1_vector_domain_gwid_data, dr1_vector_domain_pselid_data, dr1_vector_domain_dirid_data);
    genereateWSData(testResults_, m_details, indent+1, "DR2 Data Generation", dr2_ws_ptr, dr2_vector_gwid_data, dr2_vector_pselid_data, dr2_vector_dirid_data, dr2_dummy_domain_data,       dr2_dummy_domain_data,         dr2_dummy_domain_data);

    // DebugDump information (if enabled)
    if (sut_debug_code & 0x00F00000) {
        int num_dr1_blocks = dr1_ws_ptr->GetNumBlocks();
        for (int ii_dr1 = 0; ii_dr1 < num_dr1_blocks; ++ii_dr1) {
            std::vector<unsigned int> dr1_gwid_array, dr1_pselid_array, dr1_dirid_array;
            std::vector<unsigned int> dr1_domain_gwid_array, dr1_domain_pselid_array, dr1_domain_dirid_array;
            ostringstream block_comment;
            block_comment << "block[" << ii_dr1 << "] of DR=1 before any operation: ";
            if (sut_debug_code & 0x00100000) {
                dr1_ws_ptr->GetGWIDArray(ii_dr1, dr1_gwid_array);
                DumpVectorUnsignedInt("GWID   " + block_comment.str(), dr1_gwid_array,   dr1_gwid_array.size());
                dr1_ws_ptr->GetDomainGWIDArray(ii_dr1, dr1_domain_gwid_array);
                DumpVectorUnsignedInt("DomainGWID   " + block_comment.str(), dr1_domain_gwid_array,   dr1_domain_gwid_array.size());
            }
            if (sut_debug_code & 0x00200000) {
                dr1_ws_ptr->GetPSelIdArray(ii_dr1, dr1_pselid_array);
                DumpVectorUnsignedInt("PSelId " + block_comment.str(), dr1_pselid_array, dr1_pselid_array.size());
                dr1_ws_ptr->GetDomainPSelArray(ii_dr1, dr1_domain_pselid_array);
                DumpVectorUnsignedInt("DomainPSelId " + block_comment.str(), dr1_domain_pselid_array, dr1_domain_pselid_array.size());
            }
            if (sut_debug_code & 0x00400000) {
                dr1_ws_ptr->GetDirIdArray(ii_dr1, dr1_dirid_array);
                DumpVectorUnsignedInt("DirId  " + block_comment.str(), dr1_dirid_array,  dr1_dirid_array.size());
                dr1_ws_ptr->GetDomainDirIdArray(ii_dr1, dr1_domain_dirid_array);
                DumpVectorUnsignedInt("DomainDirId  " + block_comment.str(), dr1_domain_dirid_array,  dr1_domain_dirid_array.size());
            }
        }
        int num_dr2_blocks = dr2_ws_ptr->GetNumBlocks();
        for (int ii_dr2 = 0; ii_dr2 < num_dr2_blocks; ++ii_dr2) {
            std::vector<unsigned int> dr2_gwid_array, dr2_pselid_array, dr2_dirid_array;
            ostringstream block_comment;
            block_comment << "block[" << ii_dr2 << "] of DR=2 before any operation: ";
            if (sut_debug_code & 0x00100000) {
                dr2_ws_ptr->GetGWIDArray(ii_dr2, dr2_gwid_array);
                DumpVectorUnsignedInt("GWID   " + block_comment.str(), dr2_gwid_array,   dr2_gwid_array.size());
            }
            if (sut_debug_code & 0x00200000) {
                dr2_ws_ptr->GetPSelIdArray(ii_dr2, dr2_pselid_array);
                DumpVectorUnsignedInt("PSelId " + block_comment.str(), dr2_pselid_array, dr2_pselid_array.size());
            }
            if (sut_debug_code & 0x00400000) {
                dr2_ws_ptr->GetDirIdArray(ii_dr2, dr2_dirid_array);
                DumpVectorUnsignedInt("DirId  " + block_comment.str(), dr2_dirid_array,  dr2_dirid_array.size());
            }
        }
    }

    // Validate the generated data
    validateWSData(testResults_, m_details, indent+1, "DR1 Before any operation", dr1_ws_ptr, dr1_vector_gwid_data, dr1_vector_pselid_data, dr1_vector_dirid_data, dr1_vector_domain_gwid_data, dr1_vector_domain_pselid_data, dr1_vector_domain_dirid_data);
    validateWSData(testResults_, m_details, indent+1, "DR2 Before any operation", dr2_ws_ptr, dr2_vector_gwid_data, dr2_vector_pselid_data, dr2_vector_dirid_data, dr2_dummy_domain_data,       dr2_dummy_domain_data,         dr2_dummy_domain_data);

    struct InsertDeleteStruct {
        const char* Message; // Information message
        int OperationCode;   // 0 for insertion, 1 for deletion
        int NumVec;          // Number of vectors to perform operation on
        int VecLoc;          // Staring user vector number to perform operation on
    } InsertDeleteOperations[] = {
        { "Insert 0x100 vectors at location 0x2000",  0,   0x100,  0x2000 },
        { "Insert 1 vector at location 0",            0,       1,       0 },
        { "Insert 0x2FF vectors at location 0x000",   0,   0x2FF,       0 },
        { "Delete 0x300 vectors at location 0x200",   1,   0x300,   0x200 },
        { "Insert 0x200 vectors at location 0x500",   0,   0x200,   0x500 },
        { "Insert 0x100 vectors at location 16k",     0,   0x100, 16*1024 },
        { "Insert 1 vectors at location 100",         0,       1,     100 },
        { "Delete 1 vectors at location 100",         1,       1,     100 },
        { "Delete 0x1500 vectors at location 0x1500", 1,  0x1500,  0x1500 },
        { "Delete 0x2000 vectors at location 0x2000", 1,  0x2000,  0x2000 }
    };

    int num_InsertDeleteOperations = sizeof(InsertDeleteOperations)/sizeof(InsertDeleteStruct);
    for (int operation_index = 0; operation_index < num_InsertDeleteOperations; ++operation_index) {

        std::cout << std::endl << Indent(indent+1) << "Performing operation: " << InsertDeleteOperations[operation_index].Message << std::endl;
        int operation_code   = InsertDeleteOperations[operation_index].OperationCode;
        int oper_vector_loc  = InsertDeleteOperations[operation_index].VecLoc;
        int oper_num_vectors = InsertDeleteOperations[operation_index].NumVec;

        // Perform the operation on Pattern / Pattern Workspace
        if (operation_code == 0) { // Insert operation

            // Call to generic pattern calls the individual data ratio InsertVector() API
            // dr1_ws_ptr->InsertVector(oper_vector_loc, oper_num_vectors);
            // dr2_ws_ptr->InsertVector(oper_vector_loc, oper_num_vectors);
            generic_patlv_ptr->InsertVector(oper_vector_loc, oper_num_vectors);

            // Update the validation data
            dr1_vector_gwid_data.insert  (dr1_vector_gwid_data.begin()   + oper_vector_loc,   oper_num_vectors,   -1);
            dr1_vector_pselid_data.insert(dr1_vector_pselid_data.begin() + oper_vector_loc,   oper_num_vectors,   -1);
            dr1_vector_dirid_data.insert (dr1_vector_dirid_data.begin()  + oper_vector_loc,   oper_num_vectors,   -1);
            dr2_vector_gwid_data.insert  (dr2_vector_gwid_data.begin()   + oper_vector_loc*2, oper_num_vectors*2, -1);
            dr2_vector_pselid_data.insert(dr2_vector_pselid_data.begin() + oper_vector_loc*2, oper_num_vectors*2, -1);
            dr2_vector_dirid_data.insert (dr2_vector_dirid_data.begin()  + oper_vector_loc*2, oper_num_vectors*2, -1);
            dr1_vector_domain_gwid_data.insert  (dr1_vector_domain_gwid_data.begin()   + oper_vector_loc, oper_num_vectors, -1);
            dr1_vector_domain_pselid_data.insert(dr1_vector_domain_pselid_data.begin() + oper_vector_loc, oper_num_vectors, -1);
            dr1_vector_domain_dirid_data.insert (dr1_vector_domain_dirid_data.begin()  + oper_vector_loc, oper_num_vectors, -1);
        }
        else if (operation_code == 1) { // Delete operation

            // Call to generic pattern calls the individual data ratio DeleteVector() API
            // dr1_ws_ptr->DeleteVector(oper_vector_loc, oper_num_vectors);
            // dr2_ws_ptr->DeleteVector(oper_vector_loc, oper_num_vectors);
            generic_patlv_ptr->DeleteVector(oper_vector_loc, oper_num_vectors);

            // Update the validation data
            dr1_vector_gwid_data.erase  (dr1_vector_gwid_data.begin()   + oper_vector_loc,   dr1_vector_gwid_data.begin()   + oper_vector_loc   + oper_num_vectors);
            dr1_vector_pselid_data.erase(dr1_vector_pselid_data.begin() + oper_vector_loc,   dr1_vector_pselid_data.begin() + oper_vector_loc   + oper_num_vectors);
            dr1_vector_dirid_data.erase (dr1_vector_dirid_data.begin()  + oper_vector_loc,   dr1_vector_dirid_data.begin()  + oper_vector_loc   + oper_num_vectors);
            dr2_vector_gwid_data.erase  (dr2_vector_gwid_data.begin()   + oper_vector_loc*2, dr2_vector_gwid_data.begin()   + oper_vector_loc*2 + oper_num_vectors*2);
            dr2_vector_pselid_data.erase(dr2_vector_pselid_data.begin() + oper_vector_loc*2, dr2_vector_pselid_data.begin() + oper_vector_loc*2 + oper_num_vectors*2);
            dr2_vector_dirid_data.erase (dr2_vector_dirid_data.begin()  + oper_vector_loc*2, dr2_vector_dirid_data.begin()  + oper_vector_loc*2 + oper_num_vectors*2);
            dr1_vector_domain_gwid_data.erase  (dr1_vector_domain_gwid_data.begin()   + oper_vector_loc, dr1_vector_domain_gwid_data.begin()   + oper_vector_loc + oper_num_vectors);
            dr1_vector_domain_pselid_data.erase(dr1_vector_domain_pselid_data.begin() + oper_vector_loc, dr1_vector_domain_pselid_data.begin() + oper_vector_loc + oper_num_vectors);
            dr1_vector_domain_dirid_data.erase (dr1_vector_domain_dirid_data.begin()  + oper_vector_loc, dr1_vector_domain_dirid_data.begin()  + oper_vector_loc + oper_num_vectors);
        }

        // DebugDump information (if enabled)
        if (sut_debug_code & 0x00F00000) {
            int num_dr1_blocks = dr1_ws_ptr->GetNumBlocks();
            for (int ii_dr1 = 0; ii_dr1 < num_dr1_blocks; ++ii_dr1) {
                std::vector<unsigned int> dr1_gwid_array, dr1_pselid_array, dr1_dirid_array;
                std::vector<unsigned int> dr1_domain_gwid_array, dr1_domain_pselid_array, dr1_domain_dirid_array;
                ostringstream block_comment;
                block_comment << "block[" << ii_dr1 << "] of DR=1 after  operation: ";
                if (sut_debug_code & 0x00100000) {
                    dr1_ws_ptr->GetGWIDArray(ii_dr1, dr1_gwid_array);
                    DumpVectorUnsignedInt("GWID   " + block_comment.str(), dr1_gwid_array,   dr1_gwid_array.size());
                    dr1_ws_ptr->GetDomainGWIDArray(ii_dr1, dr1_domain_gwid_array);
                    DumpVectorUnsignedInt("DomainGWID   " + block_comment.str(), dr1_domain_gwid_array,   dr1_domain_gwid_array.size());
                }
                if (sut_debug_code & 0x00200000) {
                    dr1_ws_ptr->GetPSelIdArray(ii_dr1, dr1_pselid_array);
                    DumpVectorUnsignedInt("PSelId " + block_comment.str(), dr1_pselid_array, dr1_pselid_array.size());
                    dr1_ws_ptr->GetDomainPSelArray(ii_dr1, dr1_domain_pselid_array);
                    DumpVectorUnsignedInt("DomainPSelId " + block_comment.str(), dr1_domain_pselid_array, dr1_domain_pselid_array.size());
                }
                if (sut_debug_code & 0x00400000) {
                    dr1_ws_ptr->GetDirIdArray(ii_dr1, dr1_dirid_array);
                    DumpVectorUnsignedInt("DirId  " + block_comment.str(), dr1_dirid_array,  dr1_dirid_array.size());
                    dr1_ws_ptr->GetDomainDirIdArray(ii_dr1, dr1_domain_dirid_array);
                    DumpVectorUnsignedInt("DomainDirId  " + block_comment.str(), dr1_domain_dirid_array,  dr1_domain_dirid_array.size());
                }
            }
            int num_dr2_blocks = dr2_ws_ptr->GetNumBlocks();
            for (int ii_dr2 = 0; ii_dr2 < num_dr2_blocks; ++ii_dr2) {
                std::vector<unsigned int> dr2_gwid_array, dr2_pselid_array, dr2_dirid_array;
                ostringstream block_comment;
                block_comment << "block[" << ii_dr2 << "] of DR=2 after  operation: ";
                if (sut_debug_code & 0x00100000) {
                    dr2_ws_ptr->GetGWIDArray(ii_dr2, dr2_gwid_array);
                    DumpVectorUnsignedInt("GWID   " + block_comment.str(), dr2_gwid_array,   dr2_gwid_array.size());
                }
                if (sut_debug_code & 0x00200000) {
                    dr2_ws_ptr->GetPSelIdArray(ii_dr2, dr2_pselid_array);
                    DumpVectorUnsignedInt("PSelId " + block_comment.str(), dr2_pselid_array, dr2_pselid_array.size());
                }
                if (sut_debug_code & 0x00400000) {
                    dr2_ws_ptr->GetDirIdArray(ii_dr2, dr2_dirid_array);
                    DumpVectorUnsignedInt("DirId  " + block_comment.str(), dr2_dirid_array,  dr2_dirid_array.size());
                }
            }

            if (sut_debug_code & 0x00100000) {
                DumpVectorUnsignedInt("GWID DR1 Validation Data ", dr1_vector_gwid_data, dr1_vector_gwid_data.size());
                DumpVectorUnsignedInt("GWID DR2 Validation Data ", dr2_vector_gwid_data, dr2_vector_gwid_data.size());
                DumpVectorUnsignedInt("DomainGWID Validation Data ", dr1_vector_domain_gwid_data, dr1_vector_domain_gwid_data.size());
            }
            if (sut_debug_code & 0x00200000) {
                DumpVectorUnsignedInt("PSelId DR1 Validation Data ", dr1_vector_pselid_data, dr1_vector_pselid_data.size());
                DumpVectorUnsignedInt("PSelId DR2 Validation Data ", dr2_vector_pselid_data, dr2_vector_pselid_data.size());
                DumpVectorUnsignedInt("DomainPSelId Validation Data ", dr1_vector_domain_pselid_data, dr1_vector_domain_pselid_data.size());
            }
            if (sut_debug_code & 0x00400000) {
                DumpVectorUnsignedInt("DirId DR1 Validation Data ", dr1_vector_dirid_data, dr1_vector_dirid_data.size());
                DumpVectorUnsignedInt("DirId DR2 Validation Data ", dr2_vector_dirid_data, dr2_vector_dirid_data.size());
                DumpVectorUnsignedInt("DomainDirId Validation Data ", dr1_vector_domain_dirid_data, dr1_vector_domain_dirid_data.size());
            }
        }

        // Perform the validation of operation on Pattern / Pattern Workspace
        validateWSData(testResults_, m_details, indent+2, std::string("DR1 - ") + InsertDeleteOperations[operation_index].Message, dr1_ws_ptr, dr1_vector_gwid_data, dr1_vector_pselid_data, dr1_vector_dirid_data, dr1_vector_domain_gwid_data, dr1_vector_domain_pselid_data, dr1_vector_domain_dirid_data);
        validateWSData(testResults_, m_details, indent+2, std::string("DR2 - ") + InsertDeleteOperations[operation_index].Message, dr2_ws_ptr, dr2_vector_gwid_data, dr2_vector_pselid_data, dr2_vector_dirid_data, dr2_dummy_domain_data,       dr2_dummy_domain_data,         dr2_dummy_domain_data);
    }

    std::cout << Indent(indent) << "End of PatternDataRatio Workspace API Test" << std::endl << std::endl;
}

// ---------------------------------------------------------------------------

// Data structures for PatSetup DataRatio API validations

struct PatSetupPerDataRatio_t {
    int DataRatio;
    int NumGwidIds;
    int NumPSelIds;
    int NumDirIds;
};

struct PatSetupDomainData_t {
    int DomainId;
    int NumDomainPSelIds;
    int NumDomainDirIds;
    int NumDataRatio;
    PatSetupPerDataRatio_t** DataRatioDataArray;
};

struct PatSetupDataRatioValidationStruct {
    int Index;
    const char* PatSetupName;
    bool HasGwid;
    bool HasPSelId;
    bool HasDirId;
    int NumDomains;
    PatSetupDomainData_t** DomainDataArray;
};

// ---------------------------------------------------------------------------

static PatSetupPerDataRatio_t patsetup_dr1111_domain_1_dr1_data = {
    1, // DataRatio
    0, // NumGwidIds
    6, // NumPSelIds
    8  // NumDirIds
};

static PatSetupPerDataRatio_t* patsetup_dr1111_domain_1_drarray[] = {
    &patsetup_dr1111_domain_1_dr1_data
};

static PatSetupDomainData_t patsetup_dr1111_domain_1_data = {
    0, // DomainId
    6, // NumDomainPSelIds
    8, // NumDomainDirIds
    1, // NumDataRatio
    patsetup_dr1111_domain_1_drarray  // DataRatioDataArray
};

static PatSetupDomainData_t* patsetup_dr1111_domain_data_array[] = { &patsetup_dr1111_domain_1_data };

// ---------------------------------------------------------------------------

static PatSetupPerDataRatio_t patsetup_dr1122_domain_1_dr1_data = {
    1, // DataRatio
    0, // NumGwidIds
    9, // NumPSelIds
    3  // NumDirIds
};

static PatSetupPerDataRatio_t patsetup_dr1122_domain_1_dr2_data = {
    2, // DataRatio
    0, // NumGwidIds
    5, // NumPSelIds
    5  // NumDirIds
};

static PatSetupPerDataRatio_t* patsetup_dr1122_domain_1_drarray[] = {
    &patsetup_dr1122_domain_1_dr1_data,
    &patsetup_dr1122_domain_1_dr2_data
};

static PatSetupDomainData_t patsetup_dr1122_domain_1_data = {
    0, // DomainId
    9, // NumDomainPSelIds
    5, // NumDomainDirIds
    2, // NumDataRatio
    patsetup_dr1122_domain_1_drarray  // DataRatioDataArray
};

static PatSetupDomainData_t* patsetup_dr1122_domain_data_array[] = { &patsetup_dr1122_domain_1_data };

// ---------------------------------------------------------------------------

static PatSetupPerDataRatio_t patsetup_dr2211_domain_1_dr1_data = {
    1,  // DataRatio
    0,  // NumGwidIds
    11, // NumPSelIds
    7   // NumDirIds
};

static PatSetupPerDataRatio_t patsetup_dr2211_domain_1_dr2_data = {
    2, // DataRatio
    0, // NumGwidIds
    8, // NumPSelIds
    3  // NumDirIds
};

static PatSetupPerDataRatio_t* patsetup_dr2211_domain_1_drarray[] = {
    &patsetup_dr2211_domain_1_dr2_data,
    &patsetup_dr2211_domain_1_dr1_data
};

static PatSetupDomainData_t patsetup_dr2211_domain_1_data = {
    0,  // DomainId
    19, // NumDomainPSelIds
    8,  // NumDomainDirIds
    2,  // NumDataRatio
    patsetup_dr2211_domain_1_drarray  // DataRatioDataArray
};

static PatSetupDomainData_t* patsetup_dr2211_domain_data_array[] = { &patsetup_dr2211_domain_1_data };

// ---------------------------------------------------------------------------

static PatSetupPerDataRatio_t patsetup_dr2288_1_domain_1_dr2_data = {
    2, // DataRatio
    0, // NumGwidIds
    2, // NumPSelIds
    4  // NumDirIds
};

static PatSetupPerDataRatio_t patsetup_dr2288_1_domain_1_dr8_data = {
    8, // DataRatio
    0, // NumGwidIds
    3, // NumPSelIds
    5  // NumDirIds
};

static PatSetupPerDataRatio_t* patsetup_dr2288_1_domain_1_drarray[] = {
    &patsetup_dr2288_1_domain_1_dr2_data,
    &patsetup_dr2288_1_domain_1_dr8_data
};

static PatSetupDomainData_t patsetup_dr2288_1_domain_1_data = {
    0, // DomainId
    4, // NumDomainPSelIds
    7, // NumDomainDirIds
    2, // NumDataRatio
    patsetup_dr2288_1_domain_1_drarray  // DataRatioDataArray
};

static PatSetupDomainData_t* patsetup_dr2288_1_domain_data_array[] = { &patsetup_dr2288_1_domain_1_data };

// ---------------------------------------------------------------------------

static PatSetupPerDataRatio_t patsetup_dr2288_2_domain_1_dr2_data = {
    2, // DataRatio
    0, // NumGwidIds
    2, // NumPSelIds
    4  // NumDirIds
};

static PatSetupPerDataRatio_t patsetup_dr2288_2_domain_1_dr8_data = {
    8, // DataRatio
    0, // NumGwidIds
    3, // NumPSelIds
    5  // NumDirIds
};

static PatSetupPerDataRatio_t* patsetup_dr2288_2_domain_1_drarray[] = {
    &patsetup_dr2288_2_domain_1_dr2_data,
    &patsetup_dr2288_2_domain_1_dr8_data
};

static PatSetupDomainData_t patsetup_dr2288_2_domain_1_data = {
    0, // DomainId
    4, // NumDomainPSelIds
    7, // NumDomainDirIds
    2, // NumDataRatio
    patsetup_dr2288_2_domain_1_drarray  // DataRatioDataArray
};

static PatSetupDomainData_t* patsetup_dr2288_2_domain_data_array[] = { &patsetup_dr2288_2_domain_1_data };

// ---------------------------------------------------------------------------

static PatSetupPerDataRatio_t patsetup_dr2288_domain_1_dr2_data = {
    2, // DataRatio
    0, // NumGwidIds
    3, // NumPSelIds
    5  // NumDirIds
};

static PatSetupPerDataRatio_t patsetup_dr2288_domain_1_dr8_data = {
    8, // DataRatio
    0, // NumGwidIds
    4, // NumPSelIds
    7  // NumDirIds
};

static PatSetupPerDataRatio_t* patsetup_dr2288_domain_1_drarray[] = {
    &patsetup_dr2288_domain_1_dr2_data,
    &patsetup_dr2288_domain_1_dr8_data
};

static PatSetupDomainData_t patsetup_dr2288_domain_1_data = {
    0,  // DomainId
    6,  // NumDomainPSelIds
    10, // NumDomainDirIds
    2,  // NumDataRatio
    patsetup_dr2288_domain_1_drarray  // DataRatioDataArray
};

static PatSetupDomainData_t* patsetup_dr2288_domain_data_array[] = { &patsetup_dr2288_domain_1_data };

// ---------------------------------------------------------------------------

static PatSetupDataRatioValidationStruct PatSetupValidationData[] = {
    // -----  ----------------  -------  ---------  --------  ----------  ------------------------------
    // Index      PatSetupName  HasGwid  HasPSelId  HasDirId  NumDomains         DomainDataArray
    // -----  ----------------  -------  ---------  --------  ----------  ------------------------------
    {      0,      "PS_DR1111",    true,      true,     true,          1, patsetup_dr1111_domain_data_array   },
    {      1,      "PS_DR1122",    true,      true,     true,          1, patsetup_dr1122_domain_data_array   },
    {      2,      "PS_DR2211",   false,      true,     true,          1, patsetup_dr2211_domain_data_array   },
    {      3,    "PS_DR2288_1",   false,      true,     true,          1, patsetup_dr2288_1_domain_data_array },
    {      4,    "PS_DR2288_2",   false,      true,     true,          1, patsetup_dr2288_2_domain_data_array },
    {      5,      "PS_DR2288",   false,      true,     true,          1, patsetup_dr2288_domain_data_array   }
};

static int NumPatSetupValidationData = sizeof(PatSetupValidationData)/sizeof(struct PatSetupDataRatioValidationStruct);

// ---------------------------------------------------------------------------

static void DebugDumpPatSetupPerDataRatio(int indent, int index, PatSetupPerDataRatio_t* DataRatioDataPtr)
{
    std::cout << Indent(indent) << "DebugDumpPatSetupPerDataRatio(indent = " << indent << ", index = " << index << ", DataRatioDataPtr = " << DataRatioDataPtr << ")" << std::endl;
    if (DataRatioDataPtr != NULL) {
        PatSetupPerDataRatio_t& DataRatioData = *DataRatioDataPtr;
        std::cout << Indent(indent+1) << "DataRatio = "  << DataRatioData.DataRatio  << std::endl;
        std::cout << Indent(indent+1) << "NumGwidIds = " << DataRatioData.NumGwidIds << std::endl;
        std::cout << Indent(indent+1) << "NumPSelIds = " << DataRatioData.NumPSelIds << std::endl;
        std::cout << Indent(indent+1) << "NumDirIds = "  << DataRatioData.NumDirIds  << std::endl;
    }
}

// ---------------------------------------------------------------------------

static void DebugDumpPatSetupDomainData(int indent, int index, PatSetupDomainData_t* PatSetupDomainDataPtr)
{
    std::cout << Indent(indent) << "DebugDumpPatSetupDomainData(indent = " << indent << ", index = " << index << ", PatSetupDomainDataPtr = " << PatSetupDomainDataPtr << ")" << std::endl;
    if (PatSetupDomainDataPtr != NULL) {
        PatSetupDomainData_t& PatSetupDomainData = *PatSetupDomainDataPtr;
        std::cout << Indent(indent+1) << "DomainId = "           << PatSetupDomainData.DomainId           << std::endl;
        std::cout << Indent(indent+1) << "NumDataRatio = "       << PatSetupDomainData.NumDataRatio       << std::endl;
        std::cout << Indent(indent+1) << "DataRatioDataArray = " << PatSetupDomainData.DataRatioDataArray << std::endl;
        if (PatSetupDomainData.DataRatioDataArray != NULL) {
            for (int ii = 0; ii < PatSetupDomainData.NumDataRatio; ++ii) {
                PatSetupPerDataRatio_t* DataRatioDataPtr = PatSetupDomainData.DataRatioDataArray[ii];
                DebugDumpPatSetupPerDataRatio(indent+2, ii, DataRatioDataPtr);
            }
        }
    }
}

// ---------------------------------------------------------------------------

static void DebugDumpDataRatioValidationStruct(int indent, int ps_index)
{
    std::cout << Indent(indent) << "DebugDumpDataRatioValidationStruct(indent = " << indent << ", ps_index = " << ps_index << ")" << std::endl;
    PatSetupDataRatioValidationStruct& PatSetupRecord = PatSetupValidationData[ps_index];
    std::cout << Indent(indent+1) << "PatSetupRecord.Index = "           << PatSetupRecord.Index           << std::endl;
    std::cout << Indent(indent+1) << "PatSetupRecord.PatSetupName = "    << PatSetupRecord.PatSetupName    << std::endl;
    std::cout << Indent(indent+1) << "PatSetupRecord.HasGwid = "         << PatSetupRecord.HasGwid         << std::endl;
    std::cout << Indent(indent+1) << "PatSetupRecord.HasPSelId = "       << PatSetupRecord.HasPSelId       << std::endl;
    std::cout << Indent(indent+1) << "PatSetupRecord.HasDirId = "        << PatSetupRecord.HasDirId        << std::endl;
    std::cout << Indent(indent+1) << "PatSetupRecord.NumDomains = "      << PatSetupRecord.NumDomains      << std::endl;
    std::cout << Indent(indent+1) << "PatSetupRecord.DomainDataArray = " << PatSetupRecord.DomainDataArray << std::endl;
    if (PatSetupRecord.DomainDataArray != NULL) {
        for (int di = 0; di < PatSetupRecord.NumDomains; ++di) {
            PatSetupDomainData_t* PatSetupDomainDataPtr = PatSetupRecord.DomainDataArray[di];
            DebugDumpPatSetupDomainData(indent+2, di, PatSetupDomainDataPtr);
        }
    }
}

// ---------------------------------------------------------------------------

// Note: m_details and testResults_ are UnitTest::Test class member data or member function parameters.
//       Passing them as parameters allows the CHECK macros to be used inside ValidateHsioIterator () which
//       is not a member of UnitTest::Test.
static void CheckPatSetupPSelIdUsage(int indent, int ps_index, const UTLWFCompilerSupport& wfc_support, const UnitTest::TestDetails& m_details, UnitTest::TestResults& testResults_)
{
    CHECK(wfc_support.Valid() == true);
    CHECK((ps_index >= 0) && (ps_index < NumPatSetupValidationData));
    PatSetupDataRatioValidationStruct& PatSetupRecord = PatSetupValidationData[ps_index];
    bool has_usage = PatSetupRecord.HasPSelId;
    std::cout << Indent(indent) << "Checking for " << (has_usage ? "VALID" : "NO") << " PSelId support for PatternSetup: " << wfc_support.GetParentName() << std::endl;
    int num_domains = wfc_support.GetNumDomains();
    CHECK_EQUAL(PatSetupRecord.NumDomains, num_domains);

    CHECK(PatSetupRecord.DomainDataArray != NULL);
    if (PatSetupRecord.DomainDataArray == NULL) return;

    int last_domain_index = -1;
    UTLDigitalSliceIter ds_iter = wfc_support.GetDigitalSliceIter();
    for (ds_iter.Begin(); !ds_iter.End(); ++ds_iter) {
        // Use the ds_iter to get digital slice information
        UTLDigitalSlice ds(*ds_iter);
        int ds_domain_id = ds.GetDomainId();
        int ds_data_ratio = ds.GetDataRatio();

        // Find the domain_index for the current digital slice
        int domain_index = -1;
        for (int di = 0; di < PatSetupRecord.NumDomains; ++di) {
            PatSetupDomainData_t* DomainDataPtr = PatSetupRecord.DomainDataArray[di];
            if (DomainDataPtr != NULL) {
                if (DomainDataPtr->DomainId == ds_domain_id) {
                    domain_index = di;
                    break; // found the domain_index
                }
            }
        }
        CHECK(domain_index != -1);
        if (domain_index == -1) continue;
        PatSetupDomainData_t* DomainDataPtr = PatSetupRecord.DomainDataArray[domain_index];
        CHECK(DomainDataPtr != NULL);
        if (DomainDataPtr == NULL) continue;
        PatSetupDomainData_t& PatSetupDomainData = *DomainDataPtr;
        CHECK_EQUAL(PatSetupDomainData.DomainId, ds_domain_id);
        // Verify the number of data ratios within the domain is correct
        CHECK(PatSetupDomainData.NumDataRatio > 0);
        CHECK_EQUAL(PatSetupDomainData.NumDataRatio, wfc_support.GetNumDataRatio(domain_index));
        CHECK(PatSetupDomainData.DataRatioDataArray != NULL);
        if (PatSetupDomainData.DataRatioDataArray == NULL) continue;

        // Domain Id opeartion are same for all the slices within the domain, hence perform only on 1st slice of that domain
        if (last_domain_index != domain_index) {
            last_domain_index = domain_index;

            // Verify UTLWFCompilerSupport::GetPatSelIdsByDomain() API
            std::cout << Indent(indent+1) << "UTLWFCompilerSupport::GetPatSelIdsByDomain() test for DomainId = " << ds_domain_id << std::endl;
            std::set<unsigned int> domainPatSelIdSupport;
            wfc_support.GetPatSelIdsByDomain(ds_domain_id, domainPatSelIdSupport);
            CHECK_EQUAL(PatSetupDomainData.NumDomainPSelIds, domainPatSelIdSupport.size());
            if ((has_usage == true) || (!domainPatSelIdSupport.empty())) {
                if (sut_debug_code & 0x4) {
                    std::cout << Indent(indent+2) << "domainPatSelIdSupport: " << std::hex << std::showbase << domainPatSelIdSupport << std::dec << std::endl;
                }
            }
        } // if (last_domain_index != domain_index)

        // Find the data for current digial slice
        int dr_index = -1;
        for (int ii = 0; ii < PatSetupDomainData.NumDataRatio; ++ii) {
            PatSetupPerDataRatio_t* DataRatioDataPtr = (PatSetupDomainData.DataRatioDataArray != NULL) ? PatSetupDomainData.DataRatioDataArray[ii] : NULL;
            CHECK(DataRatioDataPtr != NULL);
            if (DataRatioDataPtr == NULL) continue;
            if (ds_data_ratio == DataRatioDataPtr->DataRatio) {
                dr_index = ii;
                break;
            }
        }
        CHECK(dr_index != -1);
        if (dr_index == -1) continue;
        PatSetupPerDataRatio_t* DataRatioDataPtr = (PatSetupDomainData.DataRatioDataArray != NULL) ? PatSetupDomainData.DataRatioDataArray[dr_index] : NULL;
        CHECK(DataRatioDataPtr != NULL);
        if (DataRatioDataPtr == NULL) continue;
        PatSetupPerDataRatio_t& DataRatioData = *DataRatioDataPtr;

        // Verify UTLWFCompilerSupport::GetPatSelIdsBySlice() API
        std::cout << Indent(indent+1) << "UTLWFCompilerSupport::GetPatSelIdsBySlice() test for DomainId = " << ds_domain_id << ", DataRatio = " << ds_data_ratio << std::endl;
        std::set<unsigned int> patSelIdSupport;
        wfc_support.GetPatSelIdsBySlice(ds, patSelIdSupport);
        CHECK_EQUAL(DataRatioData.NumPSelIds, patSelIdSupport.size());
        if ((has_usage == true) || (!patSelIdSupport.empty())) {
            if (sut_debug_code & 0x4) {
                std::cout << Indent(indent+2) << "patSelIdSupport: " << std::hex << std::showbase << patSelIdSupport << std::dec << std::endl;
            }
        } // if ((has_usage == true) || (!patSelIdSupportVector.empty()))
    } // for (ds_iter.Begin(); ...)
} // CheckPatSetupPSelIdUsage()

// ---------------------------------------------------------------------------

// Note: m_details and testResults_ are UnitTest::Test class member data or member function parameters.
//       Passing them as parameters allows the CHECK macros to be used inside ValidateHsioIterator () which
//       is not a member of UnitTest::Test.
static void CheckPatSetupDirIdUsage(int indent, int ps_index, const UTLWFCompilerSupport& wfc_support, const UnitTest::TestDetails& m_details, UnitTest::TestResults& testResults_)
{
    CHECK(wfc_support.Valid() == true);
    CHECK((ps_index >= 0) && (ps_index < NumPatSetupValidationData));
    PatSetupDataRatioValidationStruct& PatSetupRecord = PatSetupValidationData[ps_index];
    bool has_usage = PatSetupRecord.HasDirId;
    std::cout << Indent(indent) << "Checking for " << (has_usage ? "VALID" : "NO") << " DirId support for PatternSetup: " << wfc_support.GetParentName() << std::endl;
    int num_domains = wfc_support.GetNumDomains();
    CHECK_EQUAL(PatSetupRecord.NumDomains, num_domains);

    CHECK(PatSetupRecord.DomainDataArray != NULL);
    if (PatSetupRecord.DomainDataArray == NULL) return;

    int last_domain_index = -1;
    UTLDigitalSliceIter ds_iter = wfc_support.GetDigitalSliceIter();
    for (ds_iter.Begin(); !ds_iter.End(); ++ds_iter) {
        // Use the ds_iter to get digital slice information
        UTLDigitalSlice ds(*ds_iter);
        int ds_domain_id = ds.GetDomainId();
        int ds_data_ratio = ds.GetDataRatio();

        // Find the domain_index for the current digital slice
        int domain_index = -1;
        for (int di = 0; di < PatSetupRecord.NumDomains; ++di) {
            PatSetupDomainData_t* DomainDataPtr = PatSetupRecord.DomainDataArray[di];
            if (DomainDataPtr != NULL) {
                if (DomainDataPtr->DomainId == ds_domain_id) {
                    domain_index = di;
                    break; // found the domain_index
                }
            }
        }
        CHECK(domain_index != -1);
        if (domain_index == -1) continue;
        PatSetupDomainData_t* DomainDataPtr = PatSetupRecord.DomainDataArray[domain_index];
        CHECK(DomainDataPtr != NULL);
        if (DomainDataPtr == NULL) continue;
        PatSetupDomainData_t& PatSetupDomainData = *DomainDataPtr;
        CHECK_EQUAL(PatSetupDomainData.DomainId, ds_domain_id);
        // Verify the number of data ratios within the domain is correct
        CHECK(PatSetupDomainData.NumDataRatio > 0);
        CHECK_EQUAL(PatSetupDomainData.NumDataRatio, wfc_support.GetNumDataRatio(domain_index));
        CHECK(PatSetupDomainData.DataRatioDataArray != NULL);
        if (PatSetupDomainData.DataRatioDataArray == NULL) continue;

        // Domain Id opeartion are same for all the slices within the domain, hence perform only on 1st slice of that domain
        if (last_domain_index != domain_index) {
            last_domain_index = domain_index;

            // Verify UTLWFCompilerSupport::GetDirIdsByDomain() API
            std::cout << Indent(indent+1) << "UTLWFCompilerSupport::GetDirIdsByDomain() test for DomainId = " << ds_domain_id << std::endl;
            std::set<unsigned int> domainDirIdSupport;
            wfc_support.GetDirIdsByDomain(ds_domain_id, domainDirIdSupport);
            CHECK_EQUAL(PatSetupDomainData.NumDomainDirIds, domainDirIdSupport.size());
            if ((has_usage == true) || (!domainDirIdSupport.empty())) {
                if (sut_debug_code & 0x8) {
                    std::cout << Indent(indent+2) << "domainDirIdSupport: " << std::hex << std::showbase << domainDirIdSupport << std::dec << std::endl;
                }
            }
        } // if (last_domain_index != domain_index)

        // Find the data for current digial slice
        int dr_index = -1;
        for (int ii = 0; ii < PatSetupDomainData.NumDataRatio; ++ii) {
            PatSetupPerDataRatio_t* DataRatioDataPtr = (PatSetupDomainData.DataRatioDataArray != NULL) ? PatSetupDomainData.DataRatioDataArray[ii] : NULL;
            CHECK(DataRatioDataPtr != NULL);
            if (DataRatioDataPtr == NULL) continue;
            if (ds_data_ratio == DataRatioDataPtr->DataRatio) {
                dr_index = ii;
                break;
            }
        }
        CHECK(dr_index != -1);
        if (dr_index == -1) continue;
        PatSetupPerDataRatio_t* DataRatioDataPtr = (PatSetupDomainData.DataRatioDataArray != NULL) ? PatSetupDomainData.DataRatioDataArray[dr_index] : NULL;
        CHECK(DataRatioDataPtr != NULL);
        if (DataRatioDataPtr == NULL) continue;
        PatSetupPerDataRatio_t& DataRatioData = *DataRatioDataPtr;

        // Verify UTLWFCompilerSupport::GetDirIdsBySlice() API
        std::cout << Indent(indent+1) << "UTLWFCompilerSupport::GetDirIdsBySlice() test for DomainId = " << ds_domain_id << ", DataRatio = " << ds_data_ratio << std::endl;
        std::set<unsigned int> dirIdSupport;
        wfc_support.GetDirIdsBySlice(ds, dirIdSupport);
        CHECK_EQUAL(DataRatioData.NumDirIds, dirIdSupport.size());
        if ((has_usage == true) || (!dirIdSupport.empty())) {
            if (sut_debug_code & 0x8) {
                std::cout << Indent(indent+2) << "dirIdSupport: " << std::hex << std::showbase << dirIdSupport << std::dec << std::endl;
            }
        } // if ((has_usage == true) || (!dirIdSupportVector.empty()))
    } // for (ds_iter.Begin(); ...)
} // CheckPatSetupDirIdUsage()

// ---------------------------------------------------------------------------

//============================================================================
// Test UTLWFCompilerSupport API test operation
//============================================================================
TEST(UTLWFCompilerSupportAPITest)
{
    int indent = 0;
    std::cout << std::endl;
    std::cout << Indent(indent) << "Start of UTLWFCompilerSupport API Test" << std::endl;

    if (sut_debug_code & 0x00000100) {
        std::cout << Indent(indent) << "NumPatSetupValidationData: " << NumPatSetupValidationData << std::endl;
        for (int ii = 0; ii < NumPatSetupValidationData; ++ii) {
            DebugDumpDataRatioValidationStruct(indent+1, ii);
        }
    } // if (sut_debug_code & 0x1)

    //
    // [x] WFCompiler support: Pattern Select Id services
    //     [x] void GetPatSelIdsByDomain(int domain_id, std::set<unsigned int>& domainPatSelIdSupport) const;
    //     [x] void GetPatSelIdsBySlice(const UTLDigitalSlice& digSlice, std::set<unsigned int>& patSelIdSupport) const;
    //
    // [x] WFCompiler support: Direction Id services
    //     [x] void GetDirIdsByDomain(int domain_id, std::set<unsigned int>& domainDirIdSupport) const;
    //     [x] void GetDirIdsBySlice(const UTLDigitalSlice& digSlice, std::set<unsigned int>& diridSupport) const;
    //

    std::cout << Indent(indent+1) << "Number of PatSetup to validate: " << NumPatSetupValidationData << std::endl;
    for (int ps_index = 0; ps_index < NumPatSetupValidationData; ++ps_index) {
        std::cout << Indent(indent+1) << "Validating PatSetup[" << ps_index << "]: " << PatSetupValidationData[ps_index].PatSetupName << std::endl;
        EVO_PatSetup *patsetup_ptr = (EVO_PatSetup*)TR_FindSymbol(PatSetupValidationData[ps_index].PatSetupName, EV_PAT_SETUP);
        CHECK(patsetup_ptr != NULL);
        if (patsetup_ptr == NULL) continue;
        CHECK_EQUAL(PatSetupValidationData[ps_index].NumDomains, patsetup_ptr->GetNumDomains());

        UTLWFCompilerSupport wfc_support(patsetup_ptr->GetDigitalId());
        CHECK(wfc_support.Valid() == true);

        // Check PatSetup PSelId usage
        for (int domain_index = 0; domain_index < PatSetupValidationData[ps_index].NumDomains; ++domain_index) {
            // Check pattern PSelId usage
            CheckPatSetupPSelIdUsage(indent+2, ps_index, wfc_support, m_details, testResults_);
        } // for (int domain_index = 0; ...)

        // Check PatSetup DirId usage
        for (int domain_index = 0; domain_index < PatSetupValidationData[ps_index].NumDomains; ++domain_index) {
            // Check pattern DirId usage
            CheckPatSetupDirIdUsage(indent+2, ps_index, wfc_support, m_details, testResults_);
        } // for (int domain_index = 0; ...)
    } // for (int ps_index = 0; ...)

    std::cout << "End of UTLWFCompilerSupport API Test" << std::endl << std::endl;
}

// ---------------------------------------------------------------------------

bool PreSetup()
{
    bool status = true;
    //   bool CompilePattern(          const char* unafile,                const* opt, const char* spath, const char* bpath,  const char* pname, bool force_compile);
    //                       -----------------------------  -------------------------  -----------------  -----------------  ------------------  ------------------
    status &= CompilePattern("PatternDataRatioTestSUT.una", "                       ",              "./",              "./", "Pat_DR1111_1.uno",              false);
    status &= CompilePattern("PatternDataRatioTestSUT.una", "-fGWID -fPSELID -fDIRID",              "./",              "./", "Pat_DR1111_2.uno",              false);
    status &= CompilePattern("PatternDataRatioTestSUT.una", "-fGWID -fPSELID -fDIRID",              "./",              "./", "Pat_DR1122_1.uno",              false);
    status &= CompilePattern("PatternDataRatioTestSUT.una", "-fGWID                 ",              "./",              "./", "Pat_DR1122_2.uno",              false);
    status &= CompilePattern("PatternDataRatioTestSUT.una", "       -fPSELID        ",              "./",              "./", "Pat_DR1122_3.uno",              false);
    status &= CompilePattern("PatternDataRatioTestSUT.una", "                -fDIRID",              "./",              "./", "Pat_DR1122_4.uno",              false);
    status &= CompilePattern("PatternDataRatioTestSUT.una", "                       ",              "./",              "./", "Pat_DR1122_5.uno",              false);
    status &= CompilePattern("PatternDataRatioTestSUT.una", "-fGWID -fPSELID -fDIRID",              "./",              "./", "Pat_DR2211_1.uno",              false);
    status &= CompilePattern("PatternDataRatioTestSUT.una", "-nt -fGWID -fPSELID -fDIRID",          "./",              "./", "Pat_DR2288_1.uno",              false);
    status &= CompilePattern("PatternDataRatioTestSUT.una", "-nt -fGWID -fPSELID -fDIRID",          "./",              "./", "Pat_DR2288_2.uno",              false);
    return (status);
} // PreSetup()

// ---------------------------------------------------------------------------

bool PostSetup(void)
{
    // Intentionally left blank
    return true;
} // PostSetup()

// ---------------------------------------------------------------------------

LOAD_OBJECTS_RUN_ALL_WITH_PRE_AND_POST_SETUP("PatternDataRatioTestSUT.una", PreSetup, PostSetup);

// ---------------------------------------------------------------------------
