
////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX Corporation  2007
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Julie Techasaratoole (juliet)
// Module:      EnvSetup.cpp
// Created:     Jul 12, 2007
//
// Description:
//
// History:     Date           Comments
//              --------  ---  ------------------------------------------------
//              07/12/07       Initial implementation by juliet
//
////////////////////////////////////////////////////////////////////////////////

// IMPORT -- STANDARD LIBRARIES ************************************************

// IMPORT -- LOCAL LIBRARIES ***************************************************

#include <mtplib/tcid.hxx>
#include <mtplib/mtp_client.hxx>
#include <TestProg.hxx>
#include <object_load.hxx>
#include <Profiler/ProfilerTimer.hxx>

#include <include/tc_init.ph>
#include <include/tester_board_database.hxx>

// this is for the initialization of ev_ts
#include <tester_struct.h>

#include <unit_test/LtxUnitTestUtils.h>
#include "UTLErrorHandlerSA.hxx"
#include "mtplib/ev_iostream.hxx"
#include "include/UTLErrorHandlerEnum.hxx"
#include "include/statement_id.h"
#include <dev/UTLDriverManager.h>

// CosmLib includes.
#include "cosmlib/file/FileUtil.h"
#include <vector>
#include <string>
#include "cosmlib/string_util/EnvAccess.h"

// for loading application libraries
#include <UTL_MidData.h>
#include <mtplib/evx_arch_name.hxx>

#include <fpu_control.h>
// Semaphore class helper for Boost test cases
#include "unit_test/ShmSemaphore.h"

// All our work is in LTXC.  This is the only namespace that should be global to whole file.
using namespace LTXC;

//==============================================================================
// This allows us to convert the failure of UTSetupEnvision into an actual
// unit test failure...
#define ENV_SETUP

#include "unit_test_plus_plus/UnitTest++.h"
#include <unit_test/LtxUnitTestReporter.h>

// report failures only and no test time
LtxUnitTestReporter reporter(true, false);
UnitTest::TestList setupTestList;

static const char **evoFilesToLoadForTest = NULL;
static UnitTestSetupFunc preSetupFuncForTest = NULL;
static UnitTestSetupFunc postSetupFuncForTest = NULL;
static UnitTestSetupFunc preLoadFuncForTest = NULL;

static bool preSetupSucceeded = true;
static bool envFileLoadSucceeded = true;
static bool postSetupSucceeded = true;
static bool preLoadSucceeded = true;

static bool override_driver_load = false;

bool allowEnvFileLoadFailures = false;

// I added this new variable to identify unit tests in the new framework
// There is an extern for this in SutUtils.h, and its declaration is with
// tr_sw_test_program in $ms/rtm/sw_test_var.cxx
extern bool LtxUnitTestProgram;
extern bool LtxSoftwareUnitTestUserConfig;

//
// Code added as part of SPR142425, Third Party work in UnitTest Framework
//


// This file was being included in LtxSutMacros.h and LtxUtso.h
// the consumer is the code that was added to various macros to support the error
// enhancements made to the framework. Make wrappers here for what was being done and 
// update the macros to call that
void UTErrorLog_SetUnitTestDetails(const char *TestName, const char *SuiteName, 
                                   const char *SourceName, int LineNumber)
{
  UTL_ErrorLog::instance()->SetUnitTestDetails(TestName, SuiteName, 
                                               SourceName, LineNumber);
}

void UTErrorLog_PushLog(const char *filename)
{
  UTL_ErrorLog *errLog = UTL_ErrorLog::instance()->PushLog();
  errLog->SetFileName(filename);
}

void UTErrorLog_PopLog()
{
  UTL_ErrorLog::instance()->PopLog();
}

void SetUnitTestCheckAdvisory(bool check)
{
  UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(check);
}


//
// End code added as part of SPR142425, Third Party work in UnitTest Framework
//

void UTOverrideDriverLoad()
{
    override_driver_load = true;
}

void UTLoadDrivers()
{
    if ((MTP_Client::GetSessionType() == EVX_UNISON_SESSION_TYPE) && (override_driver_load == false)) 
    {
        UTL_DRIVER_MANAGER* UTLDriverManager = UTL_DRIVER_MANAGER::GetDriverManager();
        if (UTLDriverManager -> GetDriversNum() < 1) {
            printf("\n  ##### Loading Unison drivers...\n\n");

            if (EV_CURTP->IsUDSProgram())
                UTLDriverManager->LoadDrivers(UTL_DRIVER_TYPE_GENERIC_DIAG);
            else
                UTLDriverManager->LoadDrivers(UTL_DRIVER_TYPE_GENERIC_APPS);
            UTLDriverManager->LoadDrivers(UTL_DRIVER_TYPE_PHYSICAL);

            char szConfigFile[16];

            strcpy(szConfigFile, getenv("UI_TRANSLATE") ? "user_config" : "unison_config");
            
            if ( access( szConfigFile, R_OK ) == 0 )    //  only if there is a readable user_config file
            {
                int save_using_sim = using_sim;     //  this is a software only inventory - not hardware
                using_sim = true;

                tc_init( 0, 0 );                    //  flush inventory about

                using_sim = save_using_sim;
                LtxSoftwareUnitTestUserConfig = true;
            }

            UTLDriverManager->Initialize();
            ReleaseInventorySharedMemory();     //  no longer needed
        }
    }
}

bool LoadUnisonLibrary(const char *name)
{
  char filename[512];
  snprintf(filename, 512, "%s/unison/ltx/methods/%s/%s", getenv("CUSTOMER_DIR"), evx_arch_name(), name);
  void *fptr = dlopen(filename, RTLD_NOW);
  if (!fptr) {
    std::cout << "FAILED: dlopen(" << filename << ", RTLD_NOW): " << dlerror() << std::endl;
    return false;
  }
  return true;
}

void UTLoadApplicationLibraries()
{
  IMPORT_UT_CONTEXT();
  SharedMemory::lock shmLock;

  // Load all the libraries in $CUSTOMER_DIR/unison/ltx/methods
  //
  // Note that I am intentionally not loading in libLTXCBIFGroups.un.so becuase it is
  // not Mid based and does not install anything into shared memory and there is no
  // simple way to make sure it was loaded. This is just an example implementation of
  // a BifGroup which were created so that users could create their own BIFs

  bool SystemEnumsStat = LoadUnisonLibrary("libLTXCSystemEnums.un.so");
  CHECK(SystemEnumsStat);

  // if the drivers were not loaded then thes library will have unresolved symbols
  bool CoreMethodsStat =  true;
  bool DatalogMethodsStat =   true;
  bool SureTestStat =   true;
  if (!override_driver_load) {
    CoreMethodsStat =  LoadUnisonLibrary("libLTXCCoreMethods.un.so");
    CHECK(CoreMethodsStat);

    DatalogMethodsStat =  LoadUnisonLibrary("libLTXCDatalogMethods.un.so");
    CHECK(DatalogMethodsStat);

    SureTestStat =  LoadUnisonLibrary("libUnisonSureTests.un.so");
    CHECK(SureTestStat);
  }

  if (SystemEnumsStat && CoreMethodsStat && DatalogMethodsStat && SureTestStat) {
    bool installIntoSharedMemory = UTL_MidData::InstallTableIntoSharedMemory();
    if (!installIntoSharedMemory) {
      std::cout << "FAILED: UTL_MidData::InstallTableIntoSharedMemory()" << std::endl;
    }
    CHECK(installIntoSharedMemory);
  }
}

TEST_EX(RunPreSetup, setupTestList)
{
	using_sim = true;		//	override if needed in the PreSetupFunction

  // if a preSetupFunc was given, then execute it before loading the evo files
  if (preSetupFuncForTest != NULL) {
    SharedMemory::lock shmLock;
    preSetupSucceeded = (*preSetupFuncForTest)();
    CHECK(preSetupSucceeded);
  }
}

TEST_EX(LoadUnisonDrivers, setupTestList)
{
    UTLoadDrivers();
}


TEST_EX(RunPreLoad, setupTestList)
{

  // if a postSetupFunc was given, then execute it after loading the evo files
  if (preSetupSucceeded  && preLoadFuncForTest != NULL) {
    SharedMemory::lock shmLock;
    preLoadSucceeded = (*preLoadFuncForTest)();
    CHECK(preLoadSucceeded);
  }
}

TEST_EX(LoadApplicationLibraries, setupTestList) 
{
    UTLoadApplicationLibraries();
}


TEST_EX(LoadEnvisionFiles, setupTestList)
{
  SharedMemory::lock shmLock;
  // load the evo files -- evoFilesToLoad is a NULL terminated list of file names
  if (preSetupSucceeded && preLoadSucceeded &&  evoFilesToLoadForTest != NULL) {
    for (int i = 0; envFileLoadSucceeded && evoFilesToLoadForTest[i] != NULL; i++) {
      envFileLoadSucceeded = UTLoadEvoFile(evoFilesToLoadForTest[i]);
      if (!allowEnvFileLoadFailures)
        CHECK(envFileLoadSucceeded);
    }
  }
}

TEST_EX(RunPostSetup, setupTestList)
{
  SharedMemory::lock shmLock;
  // if a postSetupFunc was given, then execute it after loading the evo files
  if (preSetupSucceeded  && preLoadSucceeded && envFileLoadSucceeded  &&  postSetupFuncForTest != NULL) {
    postSetupSucceeded = (*postSetupFuncForTest)();
    CHECK(postSetupSucceeded);
  }
}


bool FinishSetup(const char **evoFilesToLoad,
                 UnitTestSetupFunc preSetupFunc,
                 UnitTestSetupFunc postSetupFunc,
                 UnitTestSetupFunc preLoadFunc)
{
  evoFilesToLoadForTest = evoFilesToLoad;
  preSetupFuncForTest = preSetupFunc;
  postSetupFuncForTest = postSetupFunc;
  preLoadFuncForTest = preLoadFunc;
  return (UnitTest::RunAllTests(reporter, setupTestList, NULL) == 0);
}

//==============================================================================


bool UTSetupEnvision(const char *UTName,
		     const char *evoFilesToLoad[],
                     UnitTestSetupFunc preSetupFunc,
                     UnitTestSetupFunc postSetupFunc,
                     UnitTestSetupFunc preLoadFunc)
{

  bool status = true;
  
  // get the tcid
  int tcid = getTcid();

  LtxUnitTestProgram = true; // Make sure error handling knows we are in a unit test

  if (UTName && *UTName) {
    UTL_ErrorLog::instance() -> SetFileName(UTName);
  }

  // Do first thing startup stuff missed in unit-tests with local ltx_main.
  Cosmos::BaseException::defineProductName("UNISON");
  std::string ltxHome(Cosmos::FileUtil::getArchPath());
  if (getenv("LD_LIBRARY_PATH") == 0) // set LD_LIBRARY_PATH
	  Cosmos::EnvAccess::putStr(ltxHome + "/lib64","LD_LIBRARY_PATH");
  if (getenv("DMD") == 0) // setup Diamond environment
	  Cosmos::EnvAccess::putStr((ltxHome+"/SiteConfig"),"DMD");
  // Setup customer dir
  Cosmos::EnvAccess::putStr(ltxHome,"CUSTOMER_DIR");

  // this sets up the statement id and tr_sp shared memory segments and 
  // initializes the envdebug options - it always returns 1 - when it fails 
  // to get the either of the shmem segments it will exit if you say exit 
  // on fail - but if it doesn't exit it still doesn't set return 0 instead.
  // So for now say to exitOnFail and fix it later if we don't want to do that.
  // Also, the_evtc_init controls some resetting of debug option stuff -- 
  // I need to ask Shirley about this...
  extern int shmemGlobalInitialization(int, bool, bool, bool, bool, bool, 
                                       bool the_evtc_init = false);
  bool init_shmem_flag = true;
  bool Special_debug = false;
  bool Special_break = false;
  bool debug = false;
  bool exitOnFail = true;
  shmemGlobalInitialization(tcid, init_shmem_flag,
                            Special_debug, Special_break, debug, exitOnFail);

  // this initializes s_tpa, mode, usage, tpa_sim_sem_key and some strings 
  // that probably don't get used (it use to init test_head but that is 
  // commented out - that was a bug)
  unsigned tpa_mask  = 1;
  tr_sp->InitSWTestFields(tpa_mask);

  // This gets the semaphore for tpa_sim_sem_key
  // I am not sure if I need this or not
  extern void ev_sw_test_program_semaphore_init ();
  ev_sw_test_program_semaphore_init ();

  // if I want to display the debug library revision
  //  void displayENVDebugLibraryRevision( void );
  //  if( !tr_sw_test_vmemory ) displayENVDebugLibraryRevision();

  // do I need to do this?
  //ev_PidFileInitialize ();

  // create shared memory
  EV_SharedMemory::MapAll();

  // initialize signals and semaphores
  sur_main_rtm.rtm_init ();

  // make the test program
  {
    SharedMemory::lock shmLock;
    TR_SwitchTestProgram (0);
  }

  // initialize the ev_ts tester_struct, needed so we can load AdapterBoards
  UTInitializeEvTs();
  
  // if I don't set this, the resources won't intialize themselves and AdapterBoard
  // loading will still crash -- if we ever do build anything as "ut_tool" then will
  // need a more flexible solution for this
  extern int ev_i_am_ghost;
  ev_i_am_ghost = 1;
  
  if ((tr_sp != NULL) && (tr_sp -> hwp_to_hw == FALSE)) {		// simulate mode
    static char dmd_tester_mode[PATH_MAX];
    sprintf(dmd_tester_mode, "DMD_TESTER_MODE=offline");
    if (putenv(dmd_tester_mode) != 0) { // error doing putenv
      fprintf(stderr, "ERROR UTSetupEnvision: putenv error %s\n", dmd_tester_mode);
    }
  }

  // This is the global variable that is used to tell enVision that 
  // an ART test is being run in the old unit test framework. Initially I 
  // was thinking I would not set this. If I set it and write a tr_main,
  // meaning that the standard ltx_main will run, then ART will gather 
  // statistics and print out the results and definitely don't want that. 
  // But since I decided to write ltx_mains for this framework that is 
  // not an issue. 
  // So now there are a several reasons I need to set this...
  // First, ObjectProcessor uses it so that it does not try to notify optool
  // about what is being loaded. Second, if we don't set it our EV_ASSERTS
  // will exit and we don't want them to do that. This will also give us 
  // access to things like the assert counter that ART tracks which we can 
  // add to the report. There are also several other places in the where 
  // it is used to not do things that require communicating with other 
  // enVision processes.
  extern int tr_sw_test_program;
  tr_sw_test_program = 1;

  UTL_InstallErrorHandler( UnitTestProgramErrorHandler );
  UTL_InstallStiTraceForEnvisionErrorHandler();

  // setup the session type -- this is determined from the file extension
  // if there are multiple files, only looks at the first one
  // if there are no files to load, then defaults to a unison session
  UTSetSessionType(UTGetSessionType(evoFilesToLoad != NULL ? evoFilesToLoad[0] : NULL));

  // load in the expr enums
  UTLoadExprEnums();
  
  // This will cause a unit test failure if any of the setups or file loading fails
  // By wrapping them in the TEST it will also trap on any SEGVs or other exceptions

  SharedMemory::lock shmLock;
  status = FinishSetup(evoFilesToLoad, preSetupFunc, postSetupFunc, preLoadFunc);
      
  return status;
}

void UTLoadExprEnums()
{
  static char include_path[2048]; // putenv requires static
  snprintf(include_path, 2048, "ENV_INCLUDE_PATH=%s/include", getenv("CUSTOMER_DIR"));
  putenv(include_path);

  // diana, 7/9/2009 Updated this to use the same code that loads the enums in a
  // legacy or unison session so that my unit test is testing the actual code for
  // correctness in loading the session type specific enums.
  extern int installing_expression_enums( void );
  installing_expression_enums();
}

void UTInitializeEvTs()
{
  // AdapterBoards need the ev_ts to access resources.
  // This code is taken from the ev_tester_init(...) function in
  // $ms/rtm/ev_tester_init.cxx -- that function does other things that I am not sure
  // we need or want -- so just add what I know we need for now.,
  //
  // tester_struct and ev_ts are in tester_struct.h
  //
  boolean new_ev_ts_segment;
  ev_ts = (tester_struct *) tr_get_shmem_ptr (SHMEM_BASE (tr_sp -> tcid) + CONFIG_KEY_OFFSET, sizeof (tester_struct), &new_ev_ts_segment);

  // HELP -- 
  // need to make this fail the test if we did not create the segment
  if (ev_ts != NULL) {
    ev_ts -> Init ();
    ev_ts -> UserConfig.test_head = 0;
  }
  else
    printf("UTInitializeEvTs FAILED to obtain the ev_ts shared memory segment!!\n");
}


EVX_SESSION_TYPE UTGetSessionType(const char* fileToLoad)
{
  // default to a unison session
  EVX_SESSION_TYPE sessionType = EVX_UNISON_SESSION_TYPE;

  int len = 0;
  if (fileToLoad != NULL)
    len = strlen(fileToLoad);

  if (len > 4) {
    while(fileToLoad[len - 1] == ' ')		// remove ending whitespace
      len--;

    const char *extension(&(fileToLoad[len - 4]));
    if (!strncmp(extension, ".uds", 4))
      EV_CURTP->SetDiagProg(UDSHeadlinePresent);
    else if (!strncmp(extension, ".un", 3)) {
      FILE *file = fopen(fileToLoad, "r");
      if (file) {
        char buf[64];
        if (fgets(buf, 64, file) && strstr(buf, "Unison-UDS"))
          EV_CURTP->SetDiagProg(UDSHeadlinePresent);
        fclose(file);
      }
    }
  }

  return sessionType;
}


void UTSetSessionType(EVX_SESSION_TYPE sessionType)
{
  // I know I am only calling this internally for legacy and unison
  // so that is all I am going to handle in this print statement for now
  // if someone calls it with both or none (the other EVX_SESSION_TYPE values) then
  // we can update this later.
  printf("\nSetting session type: %s...\n",
         sessionType == EVX_UNISON_SESSION_TYPE ? "Unison" : "Legacy");
  
  MTP_Client::SetSessionType(sessionType);

  SharedMemory::lock shmLock;
  EV_CURTP->setSessionType(sessionType);
  
}


// this version expects that it is loading only a partial program, 
// i.e. this is an evo file
bool UTLoadEvoFile(const char *fileToLoad)
{
  bool status = false;
  if (fileToLoad != NULL) {
    // I get this for the whole run in the "main" macros, but do it here 
    // too in case this needs to be called independent of those
    SharedMemory::lock shmLock;

    // the "true" tells StandAloneLoading that this is a file of objects, 
    // i.e. not a complete prog
    printf("\nLoading test program: %s...\n", fileToLoad);
//    UTL_DRIVER_MANAGER *DM = UTL_DRIVER_MANAGER::GetDriverManager();
//    if (DM != NULL)
//	DM -> ProcessEvent(UTL_DRIVER_EVENT_PROGRAM_PRE_LOAD);
    status = ObjectProcess::StandAloneLoading(fileToLoad, true);
    if (EV_CURTP -> GetActiveLoadboard() != NULL) {
	EV_CURTP -> SetActiveLoadboard(EV_CURTP -> GetActiveLoadboard());
//    	if (DM != NULL)
//	    DM -> ProcessEvent(UTL_DRIVER_EVENT_PROGRAM_PRE_LOAD);
        printf("... done loading test program and active Adapterboard\n");
    }
    else {
//    	if (DM != NULL)
//	    DM -> ProcessEvent(UTL_DRIVER_EVENT_PROGRAM_PRE_LOAD);
        printf("... done loading\n");
    }
  }

  return status;
}

#include <TIPattern.hxx>

void UTCleanupEnvision()
{
  // I don't think I need this unless I decide to call the pid initialize
  //cleanup_pid_file();

  // the first should be set with +K or +k,  the second should be set 
  // with +VMem -- but in that case I think we should still remove the 
  // semaphores so update the logic below to do that
  // for now declare these here temporarily
  bool tr_sw_test_keep_shmem = false;
  bool tr_sw_test_vmemory = false;
  if((tr_sw_test_keep_shmem && !tr_sw_test_vmemory) )
    // don't remove shared memory or the semaphores
    ;
  else {
  // PAR 4/21/2020 - There is a shared memory corruption bug that's causing crashes
  // in this code. I filed SPR179896 against it. This can be deleted when that bug is
  // fixed.
  const char* bypassSymbolTableDestroy = getenv("UT_BYPASS_DESTROY");
  if (bypassSymbolTableDestroy == nullptr)
    {
      SharedMemory::lock shmLock;
      EV_GetTestProgPtr(0)->GetSymbolTable().Destroy();
    }

    //Remove shared memory
    EV_SharedMemory::Destroy( tr_sp->tcid );

    //Remove semaphore - this is in $ms/primitives/sw_test.cxx
    extern void remove_sem();
    remove_sem();
    tr_sp = NULL;
  }
  EVO_TIPattern::RemoveTmpUpfDir();   // remove dir used for upfs during translation

}
// In case we get an unhandled exception, clean up the shmem mutex
struct CleanupShmem
{
  ~CleanupShmem()
  {
    if (tr_sp)
      SharedMemory::RemoveMutex();
  }
} cleanupShmemMutex;

bool CompilePatterns(const char* unafile, const char*, const char* opt, bool force_compile, const char* outfile) 
{
  if (unafile == NULL) return false;
  system("rm -f *.LOCK");

  char buff[4096];
  const char* opt_arg = "";
  if (opt != NULL)
    opt_arg = opt;
    // digital type name is not passed in use default value.
  if (outfile == NULL) {
    if (force_compile == false)
      sprintf(buff, "$CUSTOMER_DIR/bin/upc %s -c %s", opt_arg, unafile);
    else
      sprintf(buff, "$CUSTOMER_DIR/bin/upc -f %s -c %s", opt_arg, unafile);
  }
  else {
    if (force_compile == false)
	  sprintf(buff, "$CUSTOMER_DIR/bin/upc %s -c %s > %s", opt_arg, unafile, outfile);
    else
	  sprintf(buff, "$CUSTOMER_DIR/bin/upc -f %s -c %s > %s", opt_arg, unafile, outfile);
  }
  
  system(buff);
  return true;
}

bool CompilePattern(const char* unafile, const char* optional_arguments, const char* source_path, const char* binary_path, const char* pattern_name, bool force_compile, const char* outfile)
{
    if ((unafile == NULL) || (source_path == NULL) || (binary_path == NULL) || (pattern_name == NULL)) return false;
    system("rm -f *.LOCK");

    const char* opt_arg = "";
    if (optional_arguments != NULL)
        opt_arg = optional_arguments;

    char buff[4096];
    if (outfile == NULL) {
    if (force_compile == false)
        sprintf(buff, "$CUSTOMER_DIR/bin/upc %s -sp %s -bp %s -I %s %s", opt_arg, source_path, binary_path, unafile, pattern_name);
    else
        sprintf(buff, "$CUSTOMER_DIR/bin/upc -f %s -sp %s -bp %s -I %s %s", opt_arg, source_path, binary_path, unafile, pattern_name);
    }
    else {
	if (force_compile == false)
	    sprintf(buff, "$CUSTOMER_DIR/bin/upc %s -sp %s -bp %s -I %s %s > %s", opt_arg, source_path, binary_path, unafile, pattern_name, outfile);
	else
	    sprintf(buff, "$CUSTOMER_DIR/bin/upc -f %s -sp %s -bp %s -I %s %s >%s", opt_arg, source_path, binary_path, unafile, pattern_name, outfile);
  }
  
  system(buff);
  return true;
}

bool LoadDrivers(const std::vector<std::string> & vec)
{
    bool result = true;
    UTL_DRIVER_MANAGER *pDM = UTL_DRIVER_MANAGER::GetDriverManager();
    pDM->LoadDrivers( UTL_DRIVER_TYPE_GENERIC_APPS );
    std::vector<std::string>::const_iterator it = vec.begin(), end = vec.end();
    for(; it != end; ++it)
    {
        const std::string & str = *it;
        const char * name = str.c_str();
        pDM->LoadDriver( name );
        if ( pDM->GetDriver( name ) == NULL ) {
            std::cerr << "Failed to load driver: " << str << std::endl;
            result = false;
        }
    }
    pDM->Initialize();
    return result;
}


#include "dev/PluginManager.h"

void LoadPlugins()
{
  SharedMemory::lock shmLock;
  LTXC::RunTime::PluginManager::GetInstance()->LoadPlugins();
}


//==============================================================================

// Set up the ProfilerTimer for use in PUTs
// This will create a ProfilerTimer that is alive for the scope of a TEST() run.
class RunScopeTimer : public UnitTest::RunScopeBase
{
public:
    RunScopeTimer(const UnitTest::TestDetails & details) : 
      UnitTest::RunScopeBase(), 
      timer(details.testName,details.filename,details.lineNumber,static_cast<const char *>(NULL))
    {}
    virtual ~RunScopeTimer() {}
private:
    ProfilerTimer timer;
};


UnitTest::RunScopeBase * CreateProfilerTimerInstance(const UnitTest::TestDetails & details)
{
    return new RunScopeTimer(details);
}

bool InstallProfilerTimer()
{
    // Enable profiler timer in unit tests main thread
    LTXC::bProfilerTimerEnabled = true;
    UnitTest::SetRunScopeCreateInstance(CreateProfilerTimerInstance);
    return true;
}

bool initDummy = InstallProfilerTimer();


class ShmSemaphore::ShmSemaphoreImpl
{
public:
    SharedMemory::lock lock;
};

ShmSemaphore::ShmSemaphore() : ptr(new ShmSemaphore::ShmSemaphoreImpl{})
{
}
