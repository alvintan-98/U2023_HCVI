////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation 2009
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////

// IMPORT -- ENVISION LIBRARIES ************************************************
#include <Profiler/Region_Timer.hxx>
#include <TestProg.hxx>
#include <WFDataLog.hxx>

// IMPORT -- UNISON LIBRARIES **************************************************
// enVision header files must be included before Unison.h
#include <unit_test/LtxSutMacros.h>
#include <Unison.h>

using namespace std;

int tr_sw_test_program = 1; // indicates to sur_main that this is a test prog
int ev_i_am_ghost      = 1; // so the auto profiler can just test it out.

namespace {
  string getLastLine(const string &filename)
  {
    /* example file content
            START    EVENT TYPE  NUMBER  DESCRIPTIONS
      0.0000 s   ENTRANCE       1   ProfilerTest
     56.9820us   ENTRANCE       2   ProfilerTest2
    120.8782us   ENTRANCE       3   In For loop [idx=0]
    182.8671us   EXIT           3   In For loop [idx=0]
    265.8367us   ENTRANCE       4   In For loop [idx=1]
    273.9429us   EXIT           4   In For loop [idx=1]
    282.0492us   ENTRANCE       5   In For loop [idx=2]
    289.9170us   EXIT           5   In For loop [idx=2]
    298.9769us   ENTRANCE       6   In For loop [idx=3]
    304.9374us   EXIT           6   In For loop [idx=3]
    320.9114us   ENTRANCE       7   In For loop [idx=4]
    326.8719us   EXIT           7   In For loop [idx=4]
    352.8595us   ENTRANCE       8   Profiler Marker [MarkerTest]
    360.9657us   EXIT           8   Profiler Marker [MarkerTest]
    375.0324us   ENTRANCE       9   Profiler Marker [MarkerTest2]
    380.9929us   EXIT           9   Profiler Marker [MarkerTest2]
    385.0460us   EXIT           2   ProfilerTest2
    387.9070us   EXIT           1   ProfilerTest
    
    Number of events: 18
    */
    ifstream listfile((filename + ".list.csv").c_str());
    char buf[256] = "";
    while (listfile.getline(buf, 256)) {
      if (strstr(buf, "Number of events"))
        break;
    }
    return buf;
  }
}

// TESTINT IMPLEMENTATION ******************************************************
TEST(Profiler)
{
  SharedMemory::lock shmLock;
  EV_CURTP->set_profiler_mode(EVX_PROFILER_PROGRAM);
  EV_CURTP->set_profiler_path(".");
  EV_CURTP->set_profiler_name("UnitTest");
  EV_CURTP->set_profiler_presentation(ProfilerHow::DO_ALL);
  EV_CURTP->set_profiler_tctpa(ProfilerWhere::Everywhere());

  ProfilerControl::setup();

  std::pair<int, EV_RefString> data = ProfilerControl::startup("ProfilerUnitTest", EVX_PROFILER_PROGRAM);

  {
    Profiler pf("ProfilerTest");
    Profiler pf1("ProfilerTest2");
    for (int idx = 0; idx < 5; ++idx) {
      char msg[10];
      sprintf(msg, "idx=%d", idx);
      Profiler pf2("In For loop", msg);
    }

    Profiler::Marker("MarkerTest");
    Profiler::Marker("MarkerTest2");
  }

  ProfilerControl::done(data, EVX_PROFILER_PROGRAM, true, 0.0);
  cout << "Result is in: " << data.second.getSafeString() << endl;

  // check the last line of .list file for # of events
  string line(getLastLine(data.second.getSafeString()));
  CHECK_EQUAL("Number of events: 18", line.c_str());

  EVW_WFDataLog *obj = (EVW_WFDataLog *)TR_FindSymbol(EV_CURTP->get_profiler_name());
  if (obj) obj->Destruct();
}

// ***************************************************************************** 
SIMPLE_RUN_ALL();
