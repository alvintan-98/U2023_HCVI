#include <boost/test/unit_test.hpp>
#include <boost/filesystem.hpp>
#include "Fixtures.h"
#include "mtplib/evxLDLibPath.hxx"
#include <iostream>

using namespace std;
namespace bfs = boost::filesystem;

void ProgramControlProfilerTest()
{
    auto Program           = StartUnisonFixture::Program.get();
    auto stateNotification = StartUnisonFixture::stateNotification.get();

    Program->clearStatus();
    BOOST_TEST(Program->profilerStart() == EVXA::OK);
    BOOST_TEST(Program->profilerStop() == EVXA::OK);
    BOOST_TEST(Program->profilerReset() == EVXA::OK);

    stateNotification->clear();
    // Only test this if in U2023 because a U1909 container test will
    // place the profiler in /opt/ltx/containers/storage/users/<username>/overlay/<unique_id>/tmp
    string path = bfs::unique_path("/tmp/%%%%%%%%%%%%").string() + "_evxaprofiler";
    if (!StartUnisonFixture::isU1909ContainerRelease())
    {
        BOOST_TEST(Program->startNautoProfiling(path.c_str()) == EVXA::OK);
        BOOST_TEST(stateNotification->waitFor(EVX_PROGRAM_START));
        BOOST_TEST(stateNotification->waitFor(EVX_PROGRAM_RUNNING));
        BOOST_TEST(stateNotification->waitFor(EVX_PROGRAM_TRANSFER_PROFILE));
        BOOST_TEST(stateNotification->waitFor(EVX_PROGRAM_READY));
        BOOST_TEST(StartUnisonFixture::stateNotification->waitFor(StateCallbackFlag::programRunDone, ""));
        BOOST_TEST(bfs::exists(path));
        boost::system::error_code ec;
        bfs::remove_all(path, ec);
    }
    Program->clearStatus();

    const char*       options[] = {"invalid1"};
    const envDbgData& dbgData   = Program->ENVDebugOption(1, options);
    BOOST_TEST(dbgData.hasReport() == false);
    BOOST_TEST(dbgData.hasUnknownArgs() == true);
    BOOST_TEST(dbgData.UnknownArgs() == options[0]);

    BOOST_TEST(Program->getProfilerTcState() == 1);
    BOOST_TEST(Program->setProfilerTcState(0) == EVXA::OK);
    BOOST_TEST(Program->getProfilerTcState() == 0);

    BOOST_TEST(Program->getProfilerTpaState() == 1);
    BOOST_TEST(Program->setProfilerTpaState(0) == EVXA::OK);
    BOOST_TEST(Program->getProfilerTpaState() == 0);

    BOOST_TEST(Program->setProfilerState(1, 0) == EVXA::OK);
    BOOST_TEST(Program->getProfilerTpaState() == 1);
    BOOST_TEST(Program->getProfilerTcState() == 0);

    BOOST_TEST(Program->getProfilerMode() == EVX_PROFILER_OFF);
    BOOST_TEST(Program->setProfilerMode(EVX_PROFILER_MANUAL) == EVXA::OK);
    BOOST_TEST(Program->getProfilerMode() == EVX_PROFILER_MANUAL);

    BOOST_TEST(Program->getProfilerName() == "DefaultProfiler");
    BOOST_TEST(Program->setProfilerName("profiler1") == EVXA::OK);
    BOOST_TEST(Program->getProfilerName() == "profiler1");
    if (!StartUnisonFixture::isU1909ContainerRelease())
        BOOST_TEST(Program->getProfilerPath() == path);
    BOOST_TEST(Program->setProfilerPath("/tmp/profiler") == EVXA::OK);
    BOOST_TEST(Program->getProfilerPath() == "/tmp/profiler");

    // BOOST_TEST(Program->getProfilerPresentation() == 0x20031A07);
    BOOST_TEST(Program->setProfilerPresentation(0) == EVXA::OK);
    BOOST_TEST(Program->getProfilerPresentation() == 0);

    BOOST_TEST(Program->getProfilerLevel() == false);
    BOOST_TEST(Program->setProfilerLevel(true) == EVXA::OK);
    BOOST_TEST(Program->getProfilerLevel() == true);

    BOOST_TEST(Program->getProfilerMakecsv() == false);
    BOOST_TEST(Program->setProfilerMakecsv(true) == EVXA::OK);
    BOOST_TEST(Program->getProfilerMakecsv() == true);

    BOOST_TEST(Program->getProfilerWFC() == false);
    BOOST_TEST(Program->setProfilerWFC(true) == EVXA::OK);
    BOOST_TEST(Program->getProfilerWFC() == true);

    BOOST_TEST(Program->getProfilerHTML() == false);
    BOOST_TEST(Program->setProfilerHTML(true) == EVXA::OK);
    BOOST_TEST(Program->getProfilerHTML() == true);

    BOOST_TEST(Program->getProfilerEnableStats() == false);
    BOOST_TEST(Program->setProfilerEnableStats(true) == EVXA::OK);
    BOOST_TEST(Program->getProfilerEnableStats() == true);

    BOOST_TEST(Program->getProfilerSampleSize() == 32);
    BOOST_TEST(Program->setProfilerSampleSize(50) == EVXA::OK);
    BOOST_TEST(Program->getProfilerSampleSize() == 50);

    BOOST_TEST(Program->profilerTransfer() == EVXA::OK);
}

//     EVXAStatus profilerStart(int doTc = 1, int doTpa = 1);
//     EVXAStatus profilerStop();
//     EVXAStatus profilerTransfer(const char *profileName = 0);
//     EVXAStatus profilerReset();
//       EVXAStatus startNautoProfiling( const char* the_path    = NULL,
// 				      int         the_program = 0,
// 				      int         the_level   = 0,
// 				      int         the_wfc     = 1,
// 				      int         the_html    = 0,
// 				      WAIT_MODE   waitMode    = EVXA::WAIT );

//       const envDbgData& ENVDebugOption( int the_nums, const char* the_option[],
//                                         bool the_syntax = false );

//     int getProfilerTpaState();
//     EVXAStatus setProfilerTpaState(int state);
//     int getProfilerTcState();
//     EVXAStatus setProfilerTcState(int state);
//     EVXAStatus setProfilerState(int tpaState, int tcState);
//     EVX_PROFILER_MODE getProfilerMode();
//     EVXAStatus setProfilerMode(EVX_PROFILER_MODE mode);
//     const char *getProfilerName();
//     EVXAStatus setProfilerName(const char *name);

//     const char *getProfilerPath();
//     EVXAStatus setProfilerPath(const char *path);
//       boolean getProfilerLevel();
//       EVXAStatus setProfilerLevel( boolean the_value );
//     boolean getProfilerMakecsv();
//     EVXAStatus setProfilerMakecsv( boolean the_value );
//       boolean getProfilerWFC();
//       EVXAStatus setProfilerWFC( boolean the_value );
//       boolean getProfilerHTML();
//       EVXAStatus setProfilerHTML( boolean the_value );
//       unsigned int getProfilerPresentation();
//       EVXAStatus setProfilerPresentation( unsigned int the_value );

//   bool getProfilerEnableStats();
//   EVXAStatus setProfilerEnableStats(bool);
//   int getProfilerSampleSize();
//   EVXAStatus setProfilerSampleSize(int);
