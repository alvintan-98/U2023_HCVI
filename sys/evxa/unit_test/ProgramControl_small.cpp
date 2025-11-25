#include "test_framework.h"
#include "unistd.h"
#include <algorithm>
#include <math.h>
#include <iostream>
#include "cosmlib/thread_support/Mutex.h"

// Globals:
const int numBinCheckerOpVars = 18;
static const char* BinCheckerOpVars[numBinCheckerOpVars] = 
  { "MaxHardwareBin",
    "RandomBinning",
    "Site1ConstBin",
    "Site2ConstBin",
    "Site3ConstBin",
    "Site4ConstBin",
    "Site5ConstBin",
    "Site6ConstBin",
    "Site7ConstBin",
    "Site8ConstBin",
    "Site9ConstBin",
    "Site10ConstBin",
    "Site11ConstBin",
    "Site12ConstBin",
    "Site13ConstBin",
    "Site14ConstBin",
    "Site15ConstBin",
    "Site16ConstBin"
  };


LTXC::Cosmos::Mutex mutex;

// int ProgramControl::checkReset()
TEST(ProgramControl_checkReset)
{
    CHECK_EQUAL(programControl->checkReset(), 0);
}

// EVXAStatus ProgramControl::clearStatus()
TEST(ProgramControl_clearStatus)
{
    CHECK_EQUAL(programControl->clearStatus(), EVXA::OK);
}

// const char * ProgramControl::getAfterFailcount()
TEST(ProgramControl_getAfterFailcount)
{
    //CHECK_EQUAL(programControl->getAfterFailcount(), "0");
    CHECK(programControl->getAfterFailcount());
}

// const char * ProgramControl::getBeforeFailcount()
TEST(ProgramControl_getBeforeFailcount)
{
    //CHECK_EQUAL(programControl->getBeforeFailcount(), "0");
    CHECK(programControl->getBeforeFailcount());
}

// const char * ProgramControl::GetBinName(int)
TEST(ProgramControl_GetBinName)
{
    //CHECK_EQUAL(programControl->GetBinName(0), "BIN_00");
    CHECK(programControl->GetBinName(0));
}

// EVX_Filter ProgramControl::getBreak()
TEST(ProgramControl_getBreak)
{
    CHECK_EQUAL(programControl->getBreak(), EVX_FilterOff);
}

// EVX_BREAKPOINT_LIST ProgramControl::getBreakpointList()
TEST(ProgramControl_getBreakpointList)
{
    EVX_BREAKPOINT_LIST val = programControl->getBreakpointList();
    EVX_BREAKPOINT_LIST::iterator it = val.begin(), end = val.end();
    
    CHECK(it != end);

    const char * arr[] = {
        "OnFail",
        "AfterSetup",
        "AfterTest",
        "AfterPreset"
    };

    size_t nit = 0;
    for (; it != end; ++it, ++nit)
    {
        CHECK_EQUAL(it->name, arr[nit]);
        CHECK_EQUAL(it->selected,0);
    }
}

// std::string ProgramControl::getBreakpointState()
TEST(ProgramControl_getBreakpointState)
{
    CHECK_EQUAL(programControl->getBreakpointState(), "None");
}

// const char * ProgramControl::getComments(EVX_COMMENT_TYPE)
TEST(ProgramControl_getComments)
{
    //CHECK_EQUAL(programControl->getComments(EVX_CommentProgramHeader), "");
    CHECK(programControl->getComments(EVX_CommentProgramHeader));
}

// int ProgramControl::getCounterValue(int)
TEST(ProgramControl_getCounterValue)
{
    CHECK_EQUAL(programControl->getCounterValue(0), 0);
}

// EVX_Filter ProgramControl::getDatalog()
TEST(ProgramControl_getDatalog)
{
  // I am changing this randomly to induce the callback -- make sure that it is one
  // of the values
  EVX_Filter filt = programControl->getDatalog();
  
  CHECK(filt == EVX_FilterOn || filt == EVX_FilterOff || filt == EVX_FilterFail ||
        filt == EVX_FilterTrigger || filt == EVX_FilterFailFunWave || 
        filt == EVX_FilterFailFunPat || filt == EVX_FilterClear);
}

// const char * ProgramControl::getDatalogFormat(int)
TEST(ProgramControl_getDatalogFormat)
{
    //CHECK_EQUAL(programControl->getDatalogFormat(0), "LTXC_Datalog:ASCII");
    CHECK(programControl->getDatalogFormat(0));
}

// int ProgramControl::getDefaultDatalog()
TEST(ProgramControl_getDefaultDatalog)
{
    CHECK_EQUAL(programControl->getDefaultDatalog(), 0);
}

// int ProgramControl::getDefaultDatalogBefore()
TEST(ProgramControl_getDefaultDatalogBefore)
{
    CHECK_EQUAL(programControl->getDefaultDatalogBefore(), 0);
}

// const char * ProgramControl::getDisplay() const
TEST(ProgramControl_getDisplay)
{
    //CHECK_STR(programControl->getDisplay());
    CHECK(programControl->getDisplay());
}

// std::string ProgramControl::getDmdActiveRobotEquipment() const
TEST(ProgramControl_getDmdActiveRobotEquipment)
{
    // NOT IMPLEMENTED - Fails when threaded
    //CHECK_EQUAL(programControl->getDmdActiveRobotEquipment(), "");
}

// const char ** ProgramControl::getEimCurrentMethods()
TEST(ProgramControl_getEimCurrentMethods)
{
    CHECK(programControl->getEimCurrentMethods());
}

// const char * ProgramControl::getEimCurrentObject()
TEST(ProgramControl_getEimCurrentObject)
{
    //CHECK_EQUAL(programControl->getEimCurrentObject(), "AETRIUM_TR_SERIES");
    CHECK(programControl->getEimCurrentObject());
}

// const char * ProgramControl::getEimMethod(int)
TEST(ProgramControl_getEimMethod)
{
    //CHECK_EQUAL(programControl->getEimMethod(0), "");
    CHECK(programControl->getEimMethod(0));
}

// const char * ProgramControl::getEimObject(int)
TEST(ProgramControl_getEimObject)
{
    //CHECK_EQUAL(programControl->getEimObject(0), "AETRIUM_5050_QTS");
    CHECK(programControl->getEimObject(0));
}

// const char * ProgramControl::getEimSelected(char const*, int)
TEST(ProgramControl_getEimSelected)
{
    //CHECK_EQUAL(programControl->getEimSelected("",0), "");
    CHECK(programControl->getEimSelected("",0));
}

// const char * ProgramControl::getFailLimitOpVar()
TEST(ProgramControl_getFailLimitOpVar)
{
    // NOT IMPLEMENTED - Errors with ShmPtr 
}

// int ProgramControl::getFaultCheck() const
TEST(ProgramControl_getFaultCheck)
{
    CHECK_EQUAL(programControl->getFaultCheck(), 0);
}

// EVX_FlowPolicy ProgramControl::getFlowPolicy()
TEST(ProgramControl_getFlowPolicy)
{
    CHECK_EQUAL(programControl->getFlowPolicy(), EVX_FlowPolicyRunToEnd);
}

// EVP_OverrideMode ProgramControl::GetForcePatternReload(int)
TEST(ProgramControl_GetForcePatternReload)
{
    CHECK_EQUAL(programControl->GetForcePatternReload(0), EVP_NoState);
}

// const char * ProgramControl::getFunctionFailcount()
TEST(ProgramControl_getFunctionFailcount)
{
    //CHECK_EQUAL(programControl->getFunctionFailcount(), "1");
    CHECK(programControl->getFunctionFailcount());
}

// GemControlMode ProgramControl::getGemControlMode() const
TEST(ProgramControl_getGemControlMode)
{
    CHECK_EQUAL(programControl->getGemControlMode(), GemLocal);
}

// const char** ProgramControl::GetLoadedPatterns()
TEST(ProgramControl_GetLoadedPatterns)
{
    CHECK(programControl->GetLoadedPatterns());
}

// int * ProgramControl::getLoadedSites()
TEST(ProgramControl_getLoadedSites)
{
    // NOT IMPLEMENTED
    // Like getSelectedSites, getLoadedSites reallocates the return data
    CHECK(programControl->getLoadedSites());
    /*
    int numSites = programControl->getNumberOfLoadedSites();
    int *sites = programControl->getLoadedSites();
    CHECK(sites);

    for (int i = 1; i < numSites; i++)
        CHECK(sites[i] == 0  ||  sites[i] == 1)*/
}

// const char * ProgramControl::getLotInformation(EVX_LOTINFO_TYPE)
TEST(ProgramControl_getLotInformation)
{
    //CHECK_EQUAL(programControl->getLotInformation(EVX_LotDevice), "");
    CHECK(programControl->getLotInformation(EVX_LotDevice));
}

// EVX_LOT_TYPE_SUMMARY ProgramControl::getLotTypeSummary()
TEST(ProgramControl_getLotTypeSummary)
{
    CHECK_EQUAL(programControl->getLotTypeSummary(), EVX_LOT_SUMMARY);
}

// int ProgramControl::getMainBackgroundResults() const
TEST(ProgramControl_getMainBackgroundResults)
{
    CHECK_EQUAL(programControl->getMainBackgroundResults(), 1);
}

// EVX_TESTID_DATATYPE ProgramControl::getMajorIdType()
TEST(ProgramControl_getMajorIdType)
{
    //CHECK_EQUAL(programControl->getMajorIdType(), EVX_Integer);
}


// these have to be outside of the function so the compiler will initialize them
// instead of them getting initialized the first time the function is called because
// the latter is not thread-safe
static bool numBinObjInitialized = false;
static int expectedNumObj = 0;  //initialize with first call, just make sure always get
                               // back same number

// int ProgramControl::GetMaxBinObjects()
TEST(ProgramControl_GetMaxBinObjects)
{
  int numObj = programControl->GetMaxBinObjects();

  LTXC::Cosmos::Mutex::Lock lock(mutex);

  if (!numBinObjInitialized) {
    expectedNumObj = numObj;
    numBinObjInitialized = true;
  }
  CHECK_EQUAL(numObj, expectedNumObj);
}

// const char * ProgramControl::getMaxLineOpVar()
TEST(ProgramControl_getMaxLineOpVar)
{
    // NOT IMPLEMENTED - Errors with ShmPtr
}

// EVX_TESTID_DATATYPE ProgramControl::getMinorIdType()
TEST(ProgramControl_getMinorIdType)
{
    CHECK_EQUAL(programControl->getMinorIdType(), EVX_Integer);
}

// int ProgramControl::getNumActiveObjects(EVX_ACTIVEOBJECT_TYPE)
TEST(ProgramControl_getNumActiveObjects)
{
    CHECK_EQUAL(programControl->getNumActiveObjects(EVX_ActiveAdapter), 1);
}

// int ProgramControl::getNumberCounters()
TEST(ProgramControl_getNumberCounters)
{
    CHECK_EQUAL(programControl->getNumberCounters(), 1);
}

// int ProgramControl::getNumberOfLoadedSites()
TEST(ProgramControl_getNumberOfLoadedSites)
{
    // Note that BinChecker has 16 sites, but EAL_GetNumberOfLoadedSites says it
    // returns the max loaded site + 1 so I'm just going to go with it
    // Note also that this function is not documented
    CHECK(programControl->getNumberOfLoadedSites() == 17);
}

// int ProgramControl::getNumberOfRobotNames()
TEST(ProgramControl_getNumberOfRobotNames)
{
  // this doesn't produce consistent results
  //CHECK_EQUAL(programControl->getNumberOfRobotNames(), 67);
}

// int ProgramControl::getNumberOfSelectedSites()
TEST(ProgramControl_getNumberOfSelectedSites)
{
  // It looks like this returns the index + 1 in the array that will be returned from
  // getSelectedSites that is the largest site that is selected presumably because
  // that is how much will need to be iterated in that array if you want to see which
  // sites are selected.
  // I am randomly setting which site to select now so that the sites actually change
  // and the callback for that will get called. So just make sure this is greater
  // than 0.
  CHECK(programControl->getNumberOfSelectedSites() > 0);
}

// int ProgramControl::getNumCurrentEimMethods(char const*)
TEST(ProgramControl_getNumCurrentEimMethods)
{
    CHECK_EQUAL(programControl->getNumCurrentEimMethods(""), 0);
}

// these have to be outside of the function so the compiler will initialize them
// instead of them getting initialized the first time the function is called because
// the latter is not thread-safe
static bool numAttrInitialized = false;
static int expectedNumAttr = 0;  //initialize with first call, just make sure always get
                                 // back same number

// int ProgramControl::getNumDatalogAttributes(int)
TEST(ProgramControl_getNumDatalogAttributes)
{
  int numAttr = programControl->getNumDatalogAttributes(0);

  LTXC::Cosmos::Mutex::Lock lock(mutex);

  if (!numAttrInitialized) {
    expectedNumAttr = numAttr;
    numAttrInitialized = true;
  }
  CHECK_EQUAL(numAttr,expectedNumAttr);
}

// int ProgramControl::getNumDatalogFormats()
TEST(ProgramControl_getNumDatalogFormats)
{
    CHECK(programControl->getNumDatalogFormats() > 0);
}

// int ProgramControl::getNumDatalogs()
TEST(ProgramControl_getNumDatalogs)
{
    CHECK_EQUAL(programControl->getNumDatalogs(), 10);
}

// int ProgramControl::getNumEimMethods()
TEST(ProgramControl_getNumEimMethods)
{
    CHECK_EQUAL(programControl->getNumEimMethods(), 0);
}

// int ProgramControl::getNumEimObjects()
TEST(ProgramControl_getNumEimObjects)
{
    CHECK_EQUAL(programControl->getNumEimObjects(), 63);
}

// int ProgramControl::getNumExtInterfaceObjects()
TEST(ProgramControl_getNumExtInterfaceObjects)
{
    CHECK_EQUAL(programControl->getNumExtInterfaceObjects(), 63);
}

// int ProgramControl::GetNumLoadedPatterns()
TEST(ProgramControl_GetNumLoadedPatterns)
{
    CHECK_EQUAL(programControl->GetNumLoadedPatterns(), 0);
}

// int ProgramControl::getNumOpVars()
TEST(ProgramControl_getNumOpVars)
{
    CHECK_EQUAL(programControl->getNumOpVars(), 18);
}

// OpVarStruct * ProgramControl::getOpVar(char const*)
TEST(ProgramControl_getOpVar_string)
{
    OpVarStruct * ptr = programControl->getOpVar("");
    CHECK(ptr);
    CHECK_EQUAL(ptr->name,"EMPTY_OPVAR_EXPR_ROW");
}

// OpVarStruct * ProgramControl::getOpVar(int)
TEST(ProgramControl_getOpVar_int)
{
    OpVarStruct * ptr = programControl->getOpVar(0);
    CHECK(ptr);
    CHECK_EQUAL(ptr->name, "MaxHardwareBin");
}

// OpVarStruct * ProgramControl::getOpVarList()
TEST(ProgramControl_getOpVarList)
{
    int numOpVars = programControl -> getNumOpVars();
    CHECK(numOpVars == numBinCheckerOpVars);

    // I am not always getting this list back in the order I expected above. So just
    // make sure everything that I do get is good data that is somewhere in my list
    OpVarStruct * opVarList = programControl -> getOpVarList();
    for (int i = 0; i < numOpVars; i++)
    {
        bool found = false;
        for (int j = 0; j < numOpVars && !found; j++)
        {
            if (strcmp(opVarList[i].name, BinCheckerOpVars[j]) == 0)
                found = true;
        }
        CHECK(found);
    }
}

// EVX_Filter ProgramControl::getOverride()
TEST(ProgramControl_getOverride)
{
    CHECK_EQUAL(programControl->getOverride(), EVX_FilterOff);
}

// boolean ProgramControl::getProfilerHTML()
TEST(ProgramControl_getProfilerHTML)
{
    CHECK_EQUAL(programControl->getProfilerHTML(), 0);
}

// boolean ProgramControl::getProfilerLevel()
TEST(ProgramControl_getProfilerLevel)
{
    // NOT IMPLEMENTED - value changes based on state of execution
    programControl->getProfilerLevel();
}

// boolean ProgramControl::getProfilerMakecsv()
TEST(ProgramControl_getProfilerMakecsv)
{
    CHECK_EQUAL(programControl->getProfilerMakecsv(), 1);
}

// EVX_PROFILER_MODE ProgramControl::getProfilerMode()
TEST(ProgramControl_getProfilerMode)
{
    CHECK_EQUAL(programControl->getProfilerMode(), EVX_PROFILER_OFF);
}

// const char * ProgramControl::getProfilerName()
TEST(ProgramControl_getProfilerName)
{
    //CHECK_EQUAL(programControl->getProfilerName(), "DefaultProfiler");
    CHECK(programControl->getProfilerName());
}

// const char * ProgramControl::getProfilerPath()
TEST(ProgramControl_getProfilerPath)
{
    //CHECK_EQUAL(programControl->getProfilerPath(), "");
    CHECK(programControl->getProfilerPath());
}

// int ProgramControl::getProfilerTcState()
TEST(ProgramControl_getProfilerTcState)
{
    CHECK_EQUAL(programControl->getProfilerTcState(), 1);
}

// int ProgramControl::getProfilerTpaState()
TEST(ProgramControl_getProfilerTpaState)
{
    CHECK_EQUAL(programControl->getProfilerTpaState(), 1);
}

// boolean ProgramControl::getProfilerWFC()
TEST(ProgramControl_getProfilerWFC)
{
    CHECK_EQUAL(programControl->getProfilerWFC(), 0);
}

// const char * ProgramControl::getProgramName() const
TEST(ProgramControl_getProgramName)
{
    //CHECK_EQUAL(programControl->getProgramName(), "BinInterfaceTest");
    CHECK(programControl->getProgramName());
}

// const char * ProgramControl::getProgramPath() const
TEST(ProgramControl_getProgramPath)
{
    //std::string customer_dir = getenv("CUSTOMER_DIR");
    //std::string program_path = customer_dir + "/test_programs/BinChecker/Program/BinChecker.una";

    const char * path = programControl->getProgramPath();
    CHECK(path);
    //CHECK_EQUAL(path, program_path.c_str());
}

// std::string ProgramControl::getRobotEquipFromObject(std::string const&)
TEST(ProgramControl_getRobotEquipFromObject)
{
  // this issues an advisory that says
  //   External Interface Objects must be named for the robot to be returned
  //CHECK_EQUAL(programControl->getRobotEquipFromObject(""), "");
}

// std::string ProgramControl::getRobotName(int)
TEST(ProgramControl_getRobotName)
{
  // this doesn't produce consistent results
  //CHECK_EQUAL(programControl->getRobotName(0), "Aetrium 55v8");
}

// EVXAStatus ProgramControl::getRobotNames(std::vector<std::string>&)
TEST(ProgramControl_getRobotNames)
{
    std::vector<std::string> vec;
    CHECK_EQUAL(programControl->getRobotNames(vec), EVXA::OK);

    // this doesn't produce consistent results
    //CHECK(vec.size() > 0);
    //CHECK_EQUAL(vec[0], "Aetrium 55v8");
}

// EVXAStatus ProgramControl::getRobotOptionsFromObject(std::string const&, std::vector<std::string>&, std::vector<std::string>&)
TEST(ProgramControl_getRobotOptionsFromObject)
{
  /* this produces an advisor that:
   *   External Interface Objects must be named for the options to be returned
    std::vector<std::string> vec1,vec2;
    CHECK_EQUAL(programControl->getRobotOptionsFromObject("",vec1,vec2), EVXA::OK);
    CHECK_EQUAL(vec1.size(),0);
    CHECK_EQUAL(vec2.size(),0);
  */
}

// const char * ProgramControl::getSampleFreq()
TEST(ProgramControl_getSampleFreq)
{
    //CHECK_EQUAL(programControl->getSampleFreq(), "1");
    CHECK(programControl->getSampleFreq());
}

// int * ProgramControl::getSelectedSites()
TEST(ProgramControl_getSelectedSites)
{
    // NOT IMPLEMENTED - getSelectedSites is not safe to use due to return value being reallocated inside of it
    // Just call it and ignore the return:
    CHECK(programControl->getSelectedSites());
    /*int numSites = programControl->getNumberOfSelectedSites();
    int *sites = programControl->getSelectedSites();

    // I think there should either be a 0 or a 1 for each sites indicating if that site
    // is selected
    for (int i = 1; i < numSites; i++)
        CHECK(sites[i] == 0  ||  sites[i] == 1)*/
}

// EVX_SESSION_TYPE ProgramControl::getSessionConfig() const
TEST(ProgramControl_getSessionConfig)
{
    CHECK_EQUAL(programControl->getSessionConfig(), EVX_UNISON_SESSION_TYPE);
}

// bool ProgramControl::getShowAllExecTime()
TEST(ProgramControl_getShowAllExecTime)
{
    // NOT IMPLEMENTED - causes other calls to fail, including returnExitCode, getBreakpointState
    // CHECK(programControl->getShowAllExecTime());
}

// int ProgramControl::GetSkipPatternLoad()
TEST(ProgramControl_GetSkipPatternLoad)
{
    CHECK_EQUAL(programControl->GetSkipPatternLoad(), 0);
}

// const char * ProgramControl::getStartTime() const
TEST(ProgramControl_getStartTime)
{
    CHECK_STR(programControl->getStartTime());
}

// const char * ProgramControl::getStatusBuffer() const
TEST(ProgramControl_getStatusBuffer)
{
    //CHECK_EQUAL(programControl->getStatusBuffer(), "");
    CHECK(programControl->getStatusBuffer());
}

// EVXAStatus ProgramControl::getStatus() const
TEST(ProgramControl_getStatus)
{
    CHECK_EQUAL(programControl->getStatus(), EVXA::OK);
}

// EVX_TESTER_MODE ProgramControl::get_tester_mode() const
TEST(ProgramControl_get_tester_mode)
{
    // NOT IMPLEMENTED - get_tester_mode is private
}

// EVXAStatus ProgramControl::getTestExecType(TestExecType&) const
TEST(ProgramControl_getTestExecType)
{
    TestExecType type;
    CHECK_EQUAL(programControl->getTestExecType(type), EVXA::OK);
    CHECK_EQUAL(type, TestExecUtl);
}

// TestheadConnection * ProgramControl::getTestheadConnection()
TEST(ProgramControl_getTestheadConnection)
{
    CHECK(programControl->getTestheadConnection());
}

// EVX_TESTID_INTEGERMODE ProgramControl::getTestIdMode()
TEST(ProgramControl_getTestIdMode)
{
    CHECK_EQUAL(programControl->getTestIdMode(), EVX_Concat);
}

// EVX_Filter ProgramControl::getTrace()
TEST(ProgramControl_getTrace)
{
    CHECK_EQUAL(programControl->getTrace(), EVX_FilterOff);
}

// const char * ProgramControl::getUserId() const
TEST(ProgramControl_getUserId)
{
    //CHECK_EQUAL(programControl->getUserId(), "0");
    CHECK(programControl->getUserId());
}

// const char * ProgramControl::getUserInfo() const
TEST(ProgramControl_getUserInfo)
{
    const char * str = programControl->getUserInfo();
    CHECK(str);
    //std::string val = str;
    //std::string expectedStart = "Program Name:\t";
    //CHECK(val.compare(0, expectedStart.length(), expectedStart) == 0);

}

// const char * ProgramControl::getUserName() const
TEST(ProgramControl_getUserName)
{
    //CHECK_EQUAL(programControl->getUserName(), getlogin());
    CHECK(programControl->getUserName());
}

// long int ProgramControl::getWindowId()
TEST(ProgramControl_getWindowId)
{
    CHECK_EQUAL(programControl->getWindowId(), 0);
}

// int ProgramControl::isCadenceLoaded() const
TEST(ProgramControl_isCadenceLoaded)
{
    CHECK_EQUAL(programControl->isCadenceLoaded(), 0);
}

// int ProgramControl::isCadenceProgramChanged()
TEST(ProgramControl_isCadenceProgramChanged)
{
    CHECK_EQUAL(programControl->isCadenceProgramChanged(), 0);
}

// int ProgramControl::isEnvisionLoaded() const
TEST(ProgramControl_isEnvisionLoaded)
{
    CHECK_EQUAL(programControl->isEnvisionLoaded(), 1);
}

// int ProgramControl::isEnvisionProgramChanged()
TEST(ProgramControl_isEnvisionProgramChanged)
{
    CHECK_EQUAL(programControl->isEnvisionProgramChanged(), 1);
}

// int ProgramControl::isGemRunning() const
TEST(ProgramControl_isGemRunning)
{
    CHECK_EQUAL(programControl->isGemRunning(), 0);
}

// int ProgramControl::isLedRunning() const
TEST(ProgramControl_isLedRunning)
{
    CHECK_EQUAL(programControl->isLedRunning(), 0);
}

// int ProgramControl::isLogDefined(char const*) const
TEST(ProgramControl_isLogDefined)
{
    CHECK_EQUAL(programControl->isLogDefined(""), 0);
}

// bool ProgramControl::isProgramLoadDone()
TEST(ProgramControl_isProgramLoadDone)
{
    CHECK_EQUAL(programControl->isProgramLoadDone(), true);
}

// int ProgramControl::isProgramLoaded() const
TEST(ProgramControl_isProgramLoaded)
{
    CHECK(programControl->isProgramLoaded());
}

// int ProgramControl::isProgramRunning() const
TEST(ProgramControl_isProgramRunning)
{
    // Program may be running due to starting execution
    int running = programControl->isProgramRunning();
    CHECK(running == 0 || running == true);
}

// bool ProgramControl::isProgramUnison(char const*, std::string&)
TEST(ProgramControl_isProgramUnison)
{
    std::string str;
    CHECK_EQUAL(programControl->isProgramUnison("",str), false);
}

// bool ProgramControl::isSessionTypeCadence() const
TEST(ProgramControl_isSessionTypeCadence)
{
    CHECK_EQUAL(programControl->isSessionTypeCadence(), false);
}

// bool ProgramControl::isSessionTypeUnison() const
TEST(ProgramControl_isSessionTypeUnison)
{
    CHECK_EQUAL(programControl->isSessionTypeUnison(), true);
}

// int ProgramControl::isTesterLoaded() const
TEST(ProgramControl_isTesterLoaded)
{
    CHECK_EQUAL(programControl->isTesterLoaded(), 1);
}

// int ProgramControl::isTesterPaused()
TEST(ProgramControl_isTesterPaused)
{
    CHECK_EQUAL(programControl->isTesterPaused(), 0);
}

// bool ProgramControl::isUnisonFileExt(char const*)
TEST(ProgramControl_isUnisonFileExt)
{
    CHECK_EQUAL(programControl->isUnisonFileExt(""), false);
}

// bool ProgramControl::isUnisonHeader(char const*)
TEST(ProgramControl_isUnisonHeader)
{
    CHECK_EQUAL(programControl->isUnisonHeader(""), false);
}

// bool ProgramControl::isUnisonNoRevHeader(char const*)
TEST(ProgramControl_isUnisonNoRevHeader)
{
    CHECK_EQUAL(programControl->isUnisonNoRevHeader(""), false);
}

// int ProgramControl::LogNumColumns(char const*) const
TEST(ProgramControl_LogNumColumns)
{
    CHECK_EQUAL(programControl->LogNumColumns(""), 0);
}

// int ProgramControl::LogNumRows(char const*, int) const
TEST(ProgramControl_LogNumRows)
{
    CHECK_EQUAL(programControl->LogNumRows("",0), 0);
}

// EVXAStatus ProgramControl::LogResetData(char const*)
TEST(ProgramControl_LogResetData)
{
    CHECK_EQUAL(programControl->LogNumColumns(""), 0);
}

// EVXAStatus ProgramControl::resetAllCounters()
TEST(ProgramControl_resetAllCounters)
{
    CHECK_EQUAL(programControl->resetAllCounters(), EVXA::OK);
}

// EVXAStatus ProgramControl::resetAllLotInformation()
TEST(ProgramControl_resetAllLotInformation)
{
    CHECK_EQUAL(programControl->resetAllLotInformation(), EVXA::OK);
}

// EVXAStatus ProgramControl::returnExitCode(int)
TEST(ProgramControl_returnExitCode)
{
    CHECK_EQUAL(programControl->returnExitCode(0), EVXA::OK);
}

// EVXAStatus ProgramControl::setCwd(char const*)
TEST(ProgramControl_setCwd)
{
    // NOT IMPLEMENTED - Causes unload not to work
}


// char* ProgramControl::tester_health_critical_processes_hung(EVX_PROCESS_HEALTH_STATE&)
TEST(ProgramControl_tester_health_critical_processes_hung)
{
    // NOT IMPLEMENTED
}

// boolean ProgramControl::tester_health_critical_processes_up()
TEST(ProgramControl_tester_health_critical_processes_up)
{
    // NOT IMPLEMENTED
}

// EVX_PROGRAM_STATE ProgramControl::tester_health_program_state()
TEST(ProgramControl_tester_health_program_state)
{
    // NOT IMPLEMENTED
}

// EVX_STATE ProgramControl::tester_health_tester_state()
TEST(ProgramControl_tester_health_tester_state)
{
    // NOT IMPLEMENTED
}

// void ProgramControl::tester_health_total_crashes(int&, int&)
TEST(ProgramControl_tester_health_total_crashes)
{
    // NOT IMPLEMENTED
}


///////////////////////////////////////////////////////////////////////////////
//
//  These were all added to induce state changes for the callbacks
//


TEST(ProgramControl_setStartOfWafer)
{
  CHECK_EQUAL(programControl->setStartOfWafer(), EVXA::OK);
}

TEST(ProgramControl_setEndOfWafer)
{
  CHECK_EQUAL(programControl->setEndOfWafer(), EVXA::OK);
}

TEST(ProgramControl_setStartOfLot)
{
  CHECK_EQUAL(programControl->setStartOfLot(), EVXA::OK);
}

TEST(ProgramControl_setEndOfLot)
{
  CHECK_EQUAL(programControl->setEndOfLot(), EVXA::OK);
}


/////////////////////////////////////////////////////////////////////////////////////
//
//  Added to test new APIs added for AutoProfiler Performance Unit Test (PUT)
//  enhancements.
//
TEST(AutoProfilerPUTAPIs)
{
  // Had to put calls to test the default values of the new API in
  // ExecuteSingleRunTests (see comments there).
  // It is called from main before the stress tests are run and if it fails it sets
  // these bools.  So check them here so I get a TEST failure if the values were wrong.
  extern bool getProfilerEnableStatsDefFailed;
  extern bool getProfilerSampleSizeDefFailed;
  CHECK_EQUAL(getProfilerEnableStatsDefFailed, false);
  CHECK_EQUAL(getProfilerSampleSizeDefFailed, false);

  // ExecuteSingleRunTests enabled the stats and set the sample size to 42
  bool enabled = programControl->getProfilerEnableStats();
  CHECK_EQUAL(enabled, true);

  int size = programControl->getProfilerSampleSize();
  CHECK_EQUAL(size, 42);
}

