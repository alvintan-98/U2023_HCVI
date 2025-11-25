////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation 2017
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
#include <fstream>
#include "unit_test/LtxSutMacros.h"
#include "TestProg.hxx"
#include "UtlDatalogMethod.h"
#include "Unison.h"

//-----------------------------------------------------------------------------
TEST(ASCIIOptimizeForUnscaledValues)
{
    std::ofstream file("DatalogTestASCII.txt", std::ofstream::trunc);
    UTLDatalogMethod::SetOutputStream(0, file);

    // enable datalog
    EV_CURTP->SetDlogFilter(EV_FILTER_ON);
    UTLDatalogMethod::EnableDatalogMethod(0, true, false);

    FloatM  val("100000");
    FloatM  min("-100000");
    FloatM  max("200000");
    StringS unit("V");

    CHECK_EQUAL(false, EV_CURTP->GetUTLDlogAttribute(0, 1));

    // int_part_width = 6 (default)
    UTL_DLOG::Value(val, min, max, unit);

    UTL_DLOG::Text(""); // to print header again

    // enable ASCIIOptimizeForUnscaledValues attribute
    EV_CURTP->SetUTLDlogAttribute(0, 1, true);
    UTLDatalogMethod::SetupDatalogEnables();

    // int_part_width = 10
    UTL_DLOG::Value(val, min, max, unit);

    // compare the datalog output
    CHECK(system("diff DatalogTestASCII.gold DatalogTestASCII.txt") == 0);
}


//-----------------------------------------------------------------------------
bool init ()
{
    CompilePatterns("DLOGTestSUT.una", "D96");
    return true;
}

//-----------------------------------------------------------------------------
bool setupDlog ()
{
    // setup UnisonDatalog:ASCII datalog
    BaseSymbol *mid = TR_FindSymbol("UnisonDatalog", EV_MID_DATALOG_METHOD);
    if (!mid) {
        std::cout << "Cannot find 'UnisonDatalog'" << std::endl;
        return false;
    }
    EV_CURTP->GetUTLDlogImmediate()[0] = *(UTL_DatalogMethod *)mid;
    EV_CURTP->GetUTLDlogFormatNames()[0].strcpy("ASCII", BASE_SHMINFO);

    // sync datalog records setup above
    extern void utl_install_dlmid();
    utl_install_dlmid();

    return true;
}

//-----------------------------------------------------------------------------
LOAD_OBJECTS_RUN_ALL_WITH_PRE_AND_POST_SETUP ("DLOGTestSUT.una", init, setupDlog);
