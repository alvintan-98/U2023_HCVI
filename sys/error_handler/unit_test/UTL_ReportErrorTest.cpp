////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX Corporation  2010
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////

// IMPORT -- STANDARD LIBRARIES ************************************************

#include <iostream>
using namespace std;

// IMPORT -- LOCAL LIBRARIES ***************************************************
#include <TestProg.hxx>
#include <unit_test/LtxSutMacros.h>
#include <Unison.h>
#include <BaseObjSupport.h>
#include <dev/PinSupport.h>

#include <sstream>

#include "thread_exception.hxx"
extern int  tr_sw_test_program;
extern bool LtxUnitTestProgram;
extern int  ev_i_am_utlrt;

TEST(ReportErrorTest)
{
    PinML g1("PinTwo");
    const utl_IPinML ipg1 = UTL_GetInternalPinML(g1);
    utl_PinSRec rec = ipg1.GetPinRec(SITE_1,0);

    UTL_ReportError( UTL_ERR_GENERIC_ADVISORY, "Error 1", rec, UTL_VOID, __FILE__, __LINE__);

}

TEST(ErrorRecursion)
{
    // setup variables to test the UTL_ErrorLog::ErrorRecurion is
    // correctly incremented & decrementd for critical errors
    tr_sw_test_program   = 0;
    LtxUnitTestProgram   = false;
    ev_i_am_utlrt        = 1;
    tr_sp->run_mode_flag = EVx_EXEC_RUN;

    UTL_ErrorLog *log = UTL_ErrorLog::instance(); CHECK(log);

    // production mode test
    log->OperationMode = EVX_PRODUCTION_MODE;
    tr_sp->reset_flag  = EVs_RUN_MODE;
    UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, "Production Mode Error 1");
    CHECK_EQUAL(0,                 log->ErrorRecursion);
    CHECK_EQUAL(EVs_RUNTIME_ERROR, tr_sp->reset_flag);

    tr_sp->reset_flag = EVs_RUN_MODE;
    UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, "Production Mode Error 2");
    CHECK_EQUAL(0,                 log->ErrorRecursion);
    CHECK_EQUAL(EVs_RUNTIME_ERROR, tr_sp->reset_flag);

    // engineering mode test
    log->OperationMode = EVX_ENGINEERING_MODE;
    try { UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, "Engineering Mode Error 1"); }
    catch (LTXC::Exception::ResetExecution &ex) {
        CHECK_EQUAL(0, log->ErrorRecursion);
    }

    try { UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, "Engineering Mode Error 2"); }
    catch (LTXC::Exception::ResetExecution &ex) {
        CHECK_EQUAL(0, log->ErrorRecursion);
    }

    // restore
    tr_sw_test_program   = 1;
    LtxUnitTestProgram   = true;
    ev_i_am_utlrt        = 0;
    tr_sp->run_mode_flag = EVx_EXEC_IDLE;

    // regenerate UTL_ReportErrorTest.err to filter out error messages because
    // they are printed out as non unit test mode and not same for every run.
    // example of before filtering:
    //  Host: mil-myeo-cnt, User: myeo, OS: UTL, Process: UTL_ReportErrorTest.ut
    //  20150902114850 - Error: Production Mode Error 1
    //  Host: mil-myeo-cnt, User: myeo, OS: UTL, Process: UTL_ReportErrorTest.ut
    //  20150902114850 - Error: Production Mode Error 2
    //  Host: mil-myeo-cnt, User: myeo, OS: UTL, Process: UTL_ReportErrorTest.ut
    //  20150902114850 - Error: Engineering Mode Error 1
    //  Host: mil-myeo-cnt, User: myeo, OS: UTL, Process: UTL_ReportErrorTest.ut
    //  20150902114850 - Error: Engineering Mode Error 2
    std::ifstream errfile("UTL_ReportErrorTest.err");
    if (errfile) {
        // get length of file
        errfile.seekg(0, errfile.end);
        int len = errfile.tellg();
        errfile.seekg(0, errfile.beg);

        // read data as a block
        char buf[len + 1];
        buf[len] = 0;
        errfile.read(buf, len);
        errfile.close();

        char newbuf[len];
        newbuf[0] = 0;

        char *save;
        for (char *str = strtok_r(buf, "\n", &save); str; str = strtok_r(0, "\n", &save)) {
            if (isalnum(*str) || strstr(str, "Host:")) // ignore
                continue;

            strcat(newbuf, str);
        }

        std::ofstream file("UTL_ReportErrorTest.err", ios::trunc);
        file << newbuf;
    }
}

bool TurnOnAdvisories()
{
  UTL_ErrorLog* log = UTL_ErrorLog::instance();
  log -> SetUnitTestCheckAdvisory(true);

  return true;
}

LOAD_OBJECTS_RUN_ALL_WITH_POST_SETUP("UTL_ReportErrorTest.uno", TurnOnAdvisories);
