#include "STDFv4Reader.h"

#include "unit_test/LtxSutMacros.h"
#include "TestProg.hxx"
#include "mtplib/evx_arch_name.hxx"
#include "dlfcn.h"
#include "UTL_MidData.h"
#include "UtlDatalogMethod.h"
#include "Unison.h"
#include "BaseObjSupport.h"
#include "DatalogMethod.h"
#include "DatalogData.h"
#include "STDFv4Reader.h"

#include "dev/UTL_ModelSupport.h"
#include "dev/UTLDriverManager.h"
#include "UTL_ModelInterface.h"

#include <sstream>

using namespace std;
using namespace UTL;

namespace stdf = LTXC::STDFv4;

TEST(Test1)
{
    stringstream strm;

    // Enable Datalog
    EV_CURTP->SetDlogFilter(EV_FILTER_ON);

    UTLDatalogMethod::SetOutputStream(0, strm);
    UTLDatalogMethod::EnableDatalogMethod(0, true, false);

    UTLDatalogMethod::DoStartOfTest();
    stdf::Reader reader(strm);

    stdf::Reader::record_ptr_type cur;

    // Read and ignore all starting records
    while (!reader.eof() && (cur = reader.NextRecord())) ;

    reader.strm().clear();

    // DigitalPatternPinStruct Data
    PinML pins("P00 + P01 + P02 + P03 + P04 + P05 + P06 + P07 + P08 + P09 + P10 + P11 + P12 + P13");
    IntM numRecordsPPI(2);
    UnsignedM1D failingPinsCount(1);
    BoolM2D pinStatus(2);
    StringM1D datalogChar(7, "...H..H");
    IntM2D headerPinIndex(1, 1);
    headerPinIndex[SITE_1][0][0] = 1;
    ArrayOfPinML headerPins(2);
    headerPins[0] = PinML("P00 + P01 + P02 + P03 + P04 + P05 + P06 + P07 + P08 + P09 + P10 + P11 + P12 + P13");
    headerPins[1] = PinML("P00 + P01 + P02 + P03 + P04 + P05 + P06");

    const DigitalPatternPinStruct patternPinStruct{pins, numRecordsPPI, failingPinsCount, pinStatus, datalogChar, headerPinIndex, headerPins};

    // DigitalPatternInfoStruct Data
    StringS burstName;
    PatternBurst burst;
    PatternSetup setup;
    TMResultM result(2);
    DigitalCollectModeS mode;
    IntM numRecordsPI(2);
    BoolM failOverflow(1);
    UnsignedM1D count(1);
    ObjectM1D patternObject(1, "Site2"); // AdapterBoard name
    UnsignedM1D vecOffset(2);
    StringM1D sourceFile(2);
    UnsignedM1D sourceLine(2);
    IntM1D scanRegister(2);
    IntM1D scanBit(2);
    ArrayOfStringS domainName(2);
    ArrayOfIntS dataRatio(2);
    ArrayOfUnsignedM1D mtdCount(2);
    ArrayOfUnsignedM1D mtdVecOffset(2);
    ArrayOfUnsignedM1D mtdSourceLine(2);

    const DigitalPatternInfoStruct patternInfoStruct{burstName, burst, setup, result, mode, numRecordsPI, failOverflow, count, patternObject,
                                                     vecOffset, sourceFile, sourceLine, scanRegister, scanBit, domainName, dataRatio,
                                                     mtdCount, mtdVecOffset, mtdSourceLine};

    std::vector<STDFV4_FTR::FTR_RetState> returnLookup(87, STDFV4_FTR::FTR_RetState::NO_RET_STATE);
    returnLookup[46] = STDFV4_FTR::FTR_RetState::RET_UN;
    returnLookup[70] = STDFV4_FTR::FTR_RetState::RET_FAIL_MB;
    returnLookup[72] = STDFV4_FTR::FTR_RetState::RET_FAIL_HI;
    returnLookup[76] = STDFV4_FTR::FTR_RetState::RET_FAIL_LO;
    returnLookup[77] = STDFV4_FTR::FTR_RetState::RET_FAIL_MB;
    returnLookup[86] = STDFV4_FTR::FTR_RetState::RET_FAIL_GL;
    std::vector<STDFV4_FTR::FTR_ProgState> stateLookup;

    STDFV4_FTR recIn;
    recIn.SetFTRInfo(SITE::SITE_1, 0, patternInfoStruct, patternPinStruct, returnLookup, stateLookup, true, true, false);
    // Write record out to check for correctness
    STDFV4Interface::Write(recIn);

    cur = reader.NextRecord();
    CHECK(reader.eof());

    const stdf::FTR_struct & recOut = cur->Get<stdf::FTR_struct>();
    CHECK_EQUAL(SITE::SITE_1, recOut.SITE_NUM);
    CHECK_EQUAL(0, recOut.CYCL_CNT);
    CHECK_EQUAL(7, recOut.RTN_ICNT);
    CHECK_EQUAL(4, recOut.RTN_STAT.size());
    CHECK_EQUAL(0, recOut.PGM_ICNT);
    CHECK_EQUAL(7, recOut.RTN_INDX.size());
    CHECK_EQUAL(0, recOut.PGM_INDX.size());
    CHECK_EQUAL(0, recOut.PGM_STAT.size());

    UTLDatalogMethod::DoSummary(false);
    UTLDatalogMethod::ClearOutputStream(0);
}

bool init ()
{
    CompilePatterns("DLOGTestSUT.una", "D96");

    return true;
}

bool setupDlog ()
{
    // setup UnisonDatalog:ASCII datalog
    BaseSymbol * mid = TR_FindSymbol("UnisonDatalog", EV_MID_DATALOG_METHOD);
    if (!mid)
    {
        std::cout << "Cannot find 'UnisonDatalog'" << std::endl;
        return false;
    }
    EV_CURTP->GetUTLDlogImmediate()[0] = *(UTL_DatalogMethod *)mid;
    EV_CURTP->GetUTLDlogFormatNames()[0].strcpy("STDF", BASE_SHMINFO);

    // sync datalog records setup above
    extern void utl_install_dlmid();
    utl_install_dlmid();

    return true;
}


LOAD_OBJECTS_RUN_ALL_WITH_PRE_AND_POST_SETUP ("DLOGTestSUT.una", init, setupDlog);
