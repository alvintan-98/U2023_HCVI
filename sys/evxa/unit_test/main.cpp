#include <iostream>
#include <pthread.h>
#include <sys/wait.h>
#include <unistd.h>
#include "callbacks.h"
#include "test_framework.h"

using namespace std;


//-----------------------------------------------------------------------------
//
//-----------------------------------------------------------------------------

static void ErrorExit(const std::string & message)
{
	cout << "Error: " << message << endl;
	exit(1);
}


//-----------------------------------------------------------------------------
//
//-----------------------------------------------------------------------------

static void Initialize(const char *testerName)
{
	if (!(testerName && strlen(testerName)))
		ErrorExit("No tester name provided.");

	// Connect to the tester and initialize the global variables.

	testerConnection = new TesterConnection(testerName);
	if (testerConnection->getStatus() != EVXA::OK)
		ErrorExit("testerConnection constructor");

	testheadConnection = new TestheadConnection(*testerConnection, 1);
	if (testheadConnection->getStatus() != EVXA::OK)
		ErrorExit("testheadConnection constructor");

	if (!testheadConnection->isTesterReady())
		ErrorExit("tester is not ready");

	programControl = new ProgramControl(*testheadConnection);
	if (programControl->getStatus() != EVXA::OK)
		ErrorExit("programControl constructor");
}


//-----------------------------------------------------------------------------
//
//-----------------------------------------------------------------------------
static pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;

int NumRunLoops = 20;
bool LoopForever = false;
static void *StressLoop(void *)
{
	if (LoopForever)
          cout << "Running stress-test thread forever... " << endl;
        else
          cout << "Running stress-test thread for " << NumRunLoops << " loops..." << endl;
	cout.flush();

	for (int i = 0; i < NumRunLoops || LoopForever; ++i)
	{
        try
        {
            cout << "\n\n****************************************************\n" << endl;
            cout << "*  Running loop iteration " << i << endl;
            cout << "****************************************************\n\n" << endl;
            Test::RunTests();
        }
        catch (std::exception & ex)
        {
            pthread_mutex_lock(&mutex);
            cout << "Exception caught: " << ex.what() << endl;
            cout.flush();
            pthread_mutex_unlock(&mutex);
            return 0;
        }
	}

	return 0;
}


//-----------------------------------------------------------------------------
//
//-----------------------------------------------------------------------------

static void RunTestsInThreads()
{
	const int NumThreads = 10;

	pthread_t threadId[NumThreads];

	// Run all the threads.

	for (int i = 0; i < NumThreads; ++i)
		pthread_create(&threadId[i], 0, StressLoop, 0);

	// Wait for them to finish.

	for (int i = 0; i < NumThreads; ++i)
		pthread_join(threadId[i], 0);
}


//-----------------------------------------------------------------------------
//
//-----------------------------------------------------------------------------


//-----------------------------------------------------------------------------
//
//-----------------------------------------------------------------------------
WAIT_MODE WaitForLoad = EVXA::WAIT;
static void LoadTestprogram(const char *una)
{
	cout << "Loading" << endl;
	programControl->load(una, WaitForLoad);
        sleep(1);

	while(!programControl->isProgramLoadDone())
          sleep(1);

	cout << "Checking if the program is loaded" << endl;
	testerConnection->isProgramLoaded(1);
	testheadConnection->isProgramLoaded();
	programControl->isProgramLoaded();

	cout << "... done loading" << endl;
}


//-----------------------------------------------------------------------------
//
//-----------------------------------------------------------------------------
bool getProfilerEnableStatsDefFailed = true;
bool getProfilerSampleSizeDefFailed = true;

void ExecuteSingleRunTests()
{
  // I wanted to test these new ProgramControl APIs that were added for the
  // AutoProfiler updates done for Performance Unit Tests.  I want to get the default
  // values, then change them and then get the new values.
  // I can't test the default values in the stress tests because it is run in
  // multiple threads, so once I change it, the default value is gone. 
  // So I added this to test the defaults and if it fails I set a global fail flag
  // that I have the new TEST in ProgramControl_small checking. Then that test
  // gets the values again and expects them to be what I set it to below

  cout << "\n\nRunning AutoProfilerPUTAPIs\n\n";

  // defaults to disabled and sample size is 32
  bool enabled = programControl->getProfilerEnableStats();
  if (enabled == false)
    getProfilerEnableStatsDefFailed = false;

  int size = programControl->getProfilerSampleSize();
  if (size == 32)
    getProfilerSampleSizeDefFailed = false;

  // now enable it and change the sample size
  // The AutoProfilerPUTAPIs test in ProgramControl_small.cpp expects these values 
  /*EVXAStatus stat =*/ programControl->setProfilerEnableStats(true);
  /*stat =*/ programControl->setProfilerSampleSize(42);
}

//-----------------------------------------------------------------------------
//
//-----------------------------------------------------------------------------
bool DoLoad = true;
static void RunStressTest(const char *testerName)
{
    
    if (!DoLoad) {
      while(!programControl->isProgramLoadDone())  // wait for program load
        sleep(1);
    }
    else if(programControl->isProgramLoaded())  // If we're already loaded, unload first
      programControl->unload();

    // Start the callback handler thread.
    pthread_t cbThreadId;
    pthread_create(&cbThreadId, 0, Callback::Listen, 0);
    sleep(1);

    // Load a testprogram.
    std::string customer_dir = getenv("CUSTOMER_DIR");

    std::string program_path = customer_dir + "/test_programs/BinChecker/Program/BinChecker.una";

    //LoadUsingSeparateProcess(testerName, program_path.c_str());
    if (DoLoad) LoadTestprogram(program_path.c_str());

    ExecuteSingleRunTests();

    // setSelectedSites sets to 1 site, getNumberOfSelectedSites depends on this
    try
    {
        Test::RunTests("setSelectedSites");
        programControl->executeTestFlow(EVOF_ON_START, EVXA::WAIT);
    }
    catch (std::exception & ex)
    {
        ErrorExit(ex.what());
    }

    // Run all tests once in single-threaded serial mode

    try
    {
        Test::RunTests();
    }
    catch (std::exception & ex)
    {
        ErrorExit(std::string("Exception caught in serial single-threaded run: ") + ex.what());
    }

    // Stress test.
    RunTestsInThreads();

    // If this test loaded the program then unload, otherwise don't
    if (DoLoad) {
	cout << "Unloading" << endl;
	programControl->unload();
	cout << "Unloaded" << endl;
    }

    // Kill the callback thread
    pthread_kill(cbThreadId, 2);

    if (DoLoad  &&  programControl->isProgramLoaded())
      ErrorExit("program still loaded");
}



//-----------------------------------------------------------------------------
//
// Depending on the command-line arguments, this executable may do different
// things.
//
//-----------------------------------------------------------------------------

int main(int argc, char *argv[])
{
  Initialize(argv[1]);

  bool justLoad = false;
  std::string testProgName;

  for (int arg = 2; arg < argc; arg++) {
    if (strcmp(argv[arg], "-load") == 0 && argc > arg + 1) {
      testProgName = argv[++arg];
      justLoad = true;
    }
    else if (strcmp(argv[arg], "-noload") == 0) {
      DoLoad = false;               // used by RunStressTest
    }
    else if (strcmp(argv[arg], "-loops") == 0  && argc > arg + 1) {
      if (strcmp(argv[arg+1], "forever") == 0)
        LoopForever = true;         // these two used by StressLoop
      else
        NumRunLoops = strtol(argv[arg+1], NULL, 0);  
      arg++;
    }
    else if (strcmp(argv[arg], "-noWaitOnLoad") == 0) {
      WaitForLoad = EVXA::NO_WAIT;  // used by LoadTestprogram
    }
    else {
      cout << "Unexpected argument: " << argv[arg] << endl;
      cout << "Usage:  evxaStressTest <tester-name> " << endl;
      cout << "Followed optionally by: " << endl;
      cout << "-load <program-name>    just loads, runs no tests" << endl;
      cout << "-noload                 expects program to be loaded and only runs tests" 
           << endl;
      cout << "-loops <num-loops>      number of test loops to run, 20 is default"
           << endl;
      cout << "-noWaitOnLoad           pass EVXA::NO_WAIT to ProgramControl::load, waits by default"
           << endl;
      ErrorExit("Unexpected Argument");
    }
  }

  // This can be called to just load the test program
  // We did that when we were loading in a separate process and we changed it to not
  // do that by default. But leaving this here because we might want to add the
  // option to run it that way.
  if (justLoad)
    LoadTestprogram(testProgName.c_str());
  else
    RunStressTest(argv[1]);

}

