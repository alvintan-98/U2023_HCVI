////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX Corporation  2013
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Jeff Hanson
// Module:      D96NullPinTestLIB.cpp
//
// Description:
//
////////////////////////////////////////////////////////////////////////////////

#ifndef RUNTIMEDATA_HXX
#include <RunTimeData.hxx>
#endif

#include <time.h>
#include <Unison.h>
#include <BaseObjSupport.h>
#include <dev/UTLDriverManager.h>

#include <unit_test/LtxUtso.h>

using namespace std;
// *****************************************************************************

void CallBreakpoint (const StringS BreakName, const StringS Message, TMResultM Results)
{
    if (RunTime.BreakpointActive (BreakName)) {
        StringS BreakString = BreakName;
        BreakString += ", ";
        BreakString += Message;
        BreakString += ", Results: \n";
        for (SiteIter s1 = ActiveSites.Begin(); !s1.End(); ++s1) {
            char buff2[8192];
            sprintf (buff2, "Site[%d]: = %s\n", *s1, (Results[*s1] == TM_PASS) ? "TM_PASS" : (Results[*s1] == TM_FAIL) ? "TM_FAIL" : "Unknown ??");
            BreakString += buff2;
        }
        RunTime.Breakpoint (BreakName, BreakString);
    }
}

void Breakpoint (const char* BPName)
{
    //char *BPName = "AfterBurst";
    if (RunTime.BreakpointActive(BPName))
    {
        StringS UserStr = "At Breakpoint: ";
        UserStr += BPName;
        RunTime.Breakpoint(BPName, UserStr);
    }
}

void UnRegisterPsetup(const char *Name) {
    BaseSymbol *symb = TR_FindSymbol(Name);
    bool ret = false;
    if (symb != NULL) {
        if (symb -> GetType() == EV_PAT_SETUP) {
            EVO_PatSetup *setup = (EVO_PatSetup *)symb;
            ev_RunTime.UnregisterPatSetup(setup);
        }
    }
}

bool printDebug() {
    return false;
}

namespace {
  UTL_DRIVER_MANAGER *dvrMgr = UTL_DRIVER_MANAGER::GetDriverManager();

  // return true is on simulator
  bool isSim() {
    static bool isSim = dvrMgr->isSimulator();
    return isSim;
  }


} // namespace

// *****************************************************************************

TEST(D96NullPinsTest)
{
    if (isSim()) {
        return;
    }
    cout << "Start of D96NullPinsTest." << endl;

#if 1
    PinML data_pins("DataPins");

    {
        // Mimick OnInit flow
        UnitTestSetupObjects setupObjects("FuncPatTest__0", "ACMask", "AllLevelsZero", "UdigPatSetup");
        CHECK(setupObjects.Valid());
        if(!setupObjects.Valid()) {
            return;
        }

        // Connect pins (but not really since they are type NullPin)
        DIGITAL.Connect(data_pins, DIGITAL_DCL_TO_DUT);
        CHECK_EQUAL(CONNECT_OFF, DIGITAL.GetConnectState(data_pins, DIGITAL_DCL_TO_DUT));
    }

    {
        UnitTestSetupObjects setupObjects("FuncPatTest__0", "ACMask", "FuncBasicLevels", "UdigPatSetup");
        CHECK(setupObjects.Valid());
        if(!setupObjects.Valid()) {
            return;
        }
        //        // Execute the pattern
        //        StringS pat_name("Pat1");
        //        TMResultM ResultsM = DIGITAL.TestPattern(StringS("SinglePatBurst"), true, TM_PASS);
        //        DLOG.Functional (RunTime.GetActivePatternSetup().GetPatternPins(), ResultsM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex () * 10000, ER_PASS);
        //        CallBreakpoint("AfterUdigPatSetup", "D96NullPinsTest-UdigPatSetup", ResultsM);
        //
        //        if (ResultsM == TM_PASS) {
        //            cout << "  Functional test PASSED!" << endl;
        //        }
        //        else {
        //            if (ResultsM == TM_TIMEOUT)
        //                cout << "  Functional test TIMEOUT!" << endl;
        //            else
        //                cout << "  Functional test FAILED!" << endl;
        //        }
    }

    {
        UnitTestSetupObjects setupObjects("FuncPatTest__0", "ACMask", "AllLevelsZero", "UdigPatSetup");
        CHECK(setupObjects.Valid());
        if(!setupObjects.Valid()) {
            return;
        }
        // disconnect pins at end of test
        DIGITAL.Disconnect(data_pins, DIGITAL_DCL_TO_DUT);
        CHECK_EQUAL(CONNECT_OFF, DIGITAL.GetConnectState(data_pins, DIGITAL_DCL_TO_DUT));
    }
#endif
    cout << "End of D96NullPinsTest." << endl << endl;
}
// *****************************************************************************

