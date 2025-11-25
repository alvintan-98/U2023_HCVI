//-----------------------------------------------------------------------------
// ProfilerInAPILIB.cpp
//
// created  2015/07/14 - ksahakya
//
//-----------------------------------------------------------------------------
// The unit test(ut) checks is there a call to a timer profiler in all general APIs.
//
// Timer profiler is called by using macros  IDRIVER_TRACE(),  UTL_TRACE_BIFS_SSITE/UTL_TRACE_BIFS_MSITE() 
// at the beginning of each general functions.
// If a macro will be deleted, the program will catch it due to changes in profiler .nest file
// and comparing will fail with a .gold file.
//
// Note 1: File comparing will fail also if function interface will be changed.
// Note 2: The program tests the availability of a macro for not all general API
//         tested API: /vobs/bifs/time/Time.cpp  - all ,
//                      /vobs/idriver/vi/vi.cpp  - subset


// IMPORT -- ENVISION LIBRARIES ************************************************
#include <Profiler/Region_Timer.hxx>


#ifndef RUNTIMEDATA_HXX
#include <RunTimeData.hxx>
#endif

// Unison includes
#include <Unison.h>
#include <dev/UTLDigitalSupport.h>

#include <unit_test/LtxUtso.h>
#include <iostream>
#include <fstream>
#include <string>
#include <sstream>

using namespace std;

void getTestFile(const string & profilerName)
{
    ifstream inFile;
    ofstream outFile;
    string inputFilename = profilerName + ".nest.csv";
    string outputFilename;
    outputFilename = string("TestProfilerInAPI.test");

    inFile.open(inputFilename.c_str(), ios::in);

    if (!inFile) {
        cerr << "Can't open input file " << inputFilename << endl;
        exit(1);
    }

    outFile.open(outputFilename.c_str(), ios::out);

    if (!outFile) {
        cerr << "Can't open output file " << outputFilename << endl;
        exit(1);
    }

    string line;
    string time1, time2, time3, level, description;

    // store in the out file a substrings started with "UTL::"
    while (std::getline(inFile, line))
    {
        size_t pos = line.find("UTL::");
        if (pos == -1)
          continue;
        else 
        {
            string outline = line.substr(pos);
            outFile << outline << endl;
        }
    }

    inFile.close();
    outFile.close();
}
 


// TESTINT IMPLEMENTATION ******************************************************
TEST(ProfilerInAllAPI)
{
  cout << "----------- TEST(ProfilerInAllAPI) ------\n";

  SharedMemory::lock shmLock;
  EV_CURTP->set_profiler_mode(EVX_PROFILER_PROGRAM);
  EV_CURTP->set_profiler_path(".");
  EV_CURTP->set_profiler_name("UnitTestProfilerCalls");
  EV_CURTP->set_profiler_presentation(ProfilerHow::DO_ALL);

  ProfilerControl::setup();

  std::pair<int, EV_RefString> data = ProfilerControl::startup("TestProfilerInAPI", EVX_PROFILER_PROGRAM);
{
  // Time API
  UnsignedS d1, d2, d3;
  TIME.DisableSystemDelays ();
  TIME.EnableSystemDelays ();
  TIME.GetDate(d1, d2, d3);
  TIME.GetSystemDelaysState ();
  TIME.GetTime(d1, d2, d3);
  TIME.GetTimer ();
  TIME.ProfilerMarker ("Start Of Program");
  TIME.QueueDelay("Name", 0.01);
  TIME.StartTimer ();
  TIME.StopTimer ();
  TIME.Wait ("DelayName");
  TIME.Wait (0.1);
  TIME.WaitForAllDelays ();
   
  
// VI driver API
  PinML pinsAll("pinGroupAll");
  CHECK(pinsAll.Valid());
  
  FloatM1D Results;
  FloatM Expect;
  UnsignedM1D UnsignedResults;

  VI.InitializeMeasure(pinsAll);
  VI.SetMeasureMethod(MEASURE_PARALLEL);
  DIGITAL.SetDriveMode(pinsAll,DIGITAL_DRV_MODE_OFF);
  DIGITAL.Connect(pinsAll, DIGITAL_DCL_TO_DUT);
  VI.Connect(pinsAll,VI_TO_DUT,VI_MODE_LOCAL);
  VI.Force(pinsAll, VI_FORCE_I, 1 mA, 5 mA, 5 V, 0 V);
  VI.StartMeasure(pinsAll, VI_MEASURE_V, VI_MEASURE_AVERAGE, 5 V,10, 10e-6);
  VI.ReadMeasureAverage(pinsAll, Results, Expect);
  VI.Disconnect(pinsAll);
  DIGITAL.Disconnect(pinsAll, DIGITAL_DCL_TO_DUT);

}

  ProfilerControl::done(data, EVX_PROFILER_PROGRAM, true, 0.0);
  string profilerName(data.second.getSafeString());

  getTestFile(profilerName); //new .gold file can be ctreated just remaning .test file" 

  CHECK_FILE_EXACT("TestProfilerInAPI.test", "TestProfilerInAPI_GCCNew.gold");

  EVW_WFDataLog *obj = (EVW_WFDataLog *)TR_FindSymbol(EV_CURTP->get_profiler_name());
  if (obj) obj->Destruct();
}


