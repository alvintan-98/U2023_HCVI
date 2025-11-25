
#pragma once

// This is a compatibility class for legacy famodules.
//
// This should not be used for any other purpose

#include "TestheadConnectionWrapper.h"
#include "EvxaDefs.h"
#include <string>
#include <memory>

class envDbgData;

namespace LTXC { namespace Uxi { class UxiManager; }}

inline namespace FAMODULE // prevent symbol name conflicts with libevxa if that happens to get linked in
{
//This structure is required to pass the bin information to the client.
//A pointer to this structure in the program ,will get the information about the following bin elements:
//bin_name , bin_count, hwbin,swbin,bin_type.
struct ProgramControlBinInfoStruct
{
    ProgramControlBinInfoStruct();
    ~ProgramControlBinInfoStruct();
    int    d_no_bin_objs; // max number of bin objects as obtained from ProgramControl::GetMaxBinObjects()
    char** d_bin_name;    // array of d_no_bin_objs bin names
    int*   d_bin_count;   // array of d_no_bin_objs bin counts
    int*   d_hwbin;       // array of d_no_bin_objs hw bins
    int*   d_swbin;       // array of d_no_bin_objs sw bins
    char** d_bin_type;    // array of d_no_bin_objs bin types
};

class ProgramControl
{
private:
    ProgramControl() = delete;
    ProgramControl(const ProgramControl&);

    EVX_TESTER_MODE get_tester_mode(void) const;

    LTXC::Uxi::UxiManager& managerRef;
    LTXC::Uxi::UxiManager& manager();
    LTXC::Uxi::UxiManager& manager() const;

    std::shared_ptr<TestheadConnection> testHeadConnection;


    mutable EVXAStatus m_status;  // Global status returned by getStatus.
    mutable std::string m_statusBuffer;
    int *m_loadedSites;
    int* m_selectedSites;
    OpVarStruct *m_opvarList;
    OpVarStruct *m_opvarSingle;
    int m_opvarListSize;
    static bool programControlEnabled;

public:
    ProgramControl(LTXC::Uxi::UxiManager& manager);
    ~ProgramControl();

    //get a handle to the TestheadConnection object
    TestheadConnection* getTestheadConnection();

    static void enableProgramCtrl();
    static bool isProgramCtrlEnabled();

    // Methods to check tester.
    int            isProgramLoaded() const;
    int            isCadenceLoaded() const;
    int            isEnvisionLoaded() const;
    int            isTesterLoaded() const;
    int            isProgramRunning() const;
    int            isLedRunning() const;
    int            isGemRunning() const;
    GemControlMode getGemControlMode() const;
    int            isEnvisionProgramChanged();
    int            isCadenceProgramChanged();

    bool isSessionTypeCadence() const;
    bool isSessionTypeUnison() const;

    //methods for vx250 operation
    void resetDigitalSystem(EVXA_ULONG flags);

    // Methods for user info.
    const char* getUserInfo() const;
    const char* getProgramName() const;
    const char* getProgramPath() const;
    EVXAStatus  setProgramPath(const char* path);
    const char* getUserName() const;
    const char* getUserId() const;
    const char* getStartTime() const;
    const char* getDisplay() const;

    EVX_SESSION_TYPE getSessionConfig() const; // 0 for Cadence, 1 for Unison, and 2 for both

    // Methods for program actions.
    EVXAStatus  newProgram(const char*  programName     = "Untitled",
                           WAIT_MODE    waitMode        = EVXA::WAIT,
                           DISPLAY_MODE displayMode     = EVXA::DISPLAY,
                           const char** commandLineArgs = 0); // JT 11-12-98
    EVXAStatus  setFailLimitOpVar(const char* failLimit = "128");
    const char* getFailLimitOpVar();
    EVXAStatus  setMaxLineOpVar(const char* maxLine = "128");
    const char* getMaxLineOpVar();
    EVXAStatus  newProgram(EVX_SESSION_TYPE sessionType, // 0 for Cadence, 1 for UTL
                           const char*      programName     = "Untitled",
                           WAIT_MODE        waitMode        = EVXA::WAIT,
                           DISPLAY_MODE     displayMode     = EVXA::DISPLAY,
                           const char**     commandLineArgs = 0);
    EVXAStatus  load(const char* programName, WAIT_MODE waitMode = EVXA::WAIT,
                     DISPLAY_MODE displayMode     = EVXA::DISPLAY,
                     const char** commandLineArgs = 0); // JT 09-24-98
    EVXAStatus  abortLoad(WAIT_MODE waitMode = EVXA::NO_WAIT, int waitTime = 0);
    EVXAStatus  save(const char* programName, WAIT_MODE waitMode = EVXA::WAIT);
    EVXAStatus  unload(WAIT_MODE waitMode = EVXA::WAIT, int waitTime = 0, boolean dontSave = FALSE);
    EVXAStatus  RemoveEngrTools(WAIT_MODE waitMode = EVXA::WAIT);
    EVXAStatus  overlay(const char* programName);
    EVXAStatus  overlay(const char* programName, int the_autocompile);
    EVXAStatus  overlay(const char* programName, int the_autocompile, int auto_bins, int extref);
    EVXAStatus  overlay(const char* programName, int the_autocompile, int auto_bins, int extref, WAIT_MODE waitMode);
    EVXAStatus  start(WAIT_MODE waitMode = EVXA::WAIT) const;
    EVXAStatus  restart(WAIT_MODE waitMode = EVXA::WAIT) const;
    EVXAStatus  reset(const char* reason = NULL);
    EVXAStatus  dmdStop();
    // The following methods are intended for Fusion Gem
    // Please consult the documentation
    EVXAStatus pause();
    EVXAStatus dmdPause();
    EVXAStatus resume();
    EVXAStatus dmdResume();
    int        isTesterPaused();

    EVXAStatus setProgramName(char* obj_name); // rename program

    int        checkReset();
    EVXAStatus halt(const char* reason = NULL);
    EVXAStatus fault() const;
    EVXAStatus executeFlow(evo_flow_entry_point flow_entry_point, WAIT_MODE waitMode = EVXA::NO_WAIT);
    EVXAStatus executeTestFlow(evo_flow_entry_point flow_entry_point, WAIT_MODE waitMode = EVXA::NO_WAIT);
    EVXAStatus executeFlowWithReset(evo_flow_entry_point flow_entry_point, WAIT_MODE waitMode = EVXA::NO_WAIT);

    EVX_Filter getBreak();
    EVXAStatus setBreak(EVX_Filter filter);

    EVX_Filter getTrace();
    EVXAStatus setTrace(EVX_Filter filter);

    EVX_Filter getDatalog();
    EVXAStatus setDatalog(EVX_Filter filter);

    EVX_Filter getOverride();
    EVXAStatus setOverride(EVX_Filter filter);

    EVX_BREAKPOINT_LIST getBreakpointList();
    BOOL                getBreakpointStatus(const char* name);
    EVXAStatus          setBreakpointStatus(const char* name, BOOL selected);
    std::string         getBreakpointState();

    EVX_FlowPolicy getFlowPolicy();
    EVXAStatus     setFlowPolicy(EVX_FlowPolicy policy);

    const char* getExpression(const char*           exprName,
                              EVX_EXPR_DISPLAY_MODE displayMode);
    EVXAStatus  setExpression(const char* expr_name, const char* expr_value);

    const char* getComments(EVX_COMMENT_TYPE commentType);
    EVXAStatus  setComments(EVX_COMMENT_TYPE commentType, const char* comments);

    int        getNumberCounters();
    int        getCounterValue(int counterNumber);
    EVXAStatus setCounterValue(int counterNumber, int counterValue);
    EVXAStatus resetAllCounters();

    EVXAStatus  setStartOfLot(const char* lot_id = NULL);
    EVXAStatus  setEndOfLot(boolean do_final_summary = FALSE);
    const char* getLotInformation(EVX_LOTINFO_TYPE lotInfoType);
    EVXAStatus  setLotInformation(EVX_LOTINFO_TYPE lotInfoType, const char* info);
    EVXAStatus  resetAllLotInformation();

    EVXAStatus setLotRetest(bool is_retest_lot, const std::vector<int>& retest_hwbins);
    EVXAStatus getLotRetest(bool& is_retest_lot, std::vector<int>& retest_hwbins);
    EVXAStatus setLotRetest(bool is_retest_lot, const std::vector<std::string>& retest_binnames);
    EVXAStatus getLotRetest(bool& is_retest_lot, std::vector<std::string>& retest_binnames);

    int         getPerformanceState(EVX_PERFORMANCE_STATE state);
    EVXAStatus  setPerformanceState(EVX_PERFORMANCE_STATE state, int stateValue);
    const char* getPerformanceString(EVX_PERFORMANCE_TYPE perfType);
    EVXAStatus  updatePerformance();

    EVXAStatus profilerStart(int doTc = 1, int doTpa = 1);
    EVXAStatus profilerStop();
    EVXAStatus profilerTransfer(const char* profileName = 0);
    EVXAStatus profilerReset();
    EVXAStatus startNautoProfiling(const char* the_path    = NULL,
                                   int         the_program = 0,
                                   int         the_level   = 0,
                                   int         the_wfc     = 1,
                                   int         the_html    = 0,
                                   WAIT_MODE   waitMode    = EVXA::WAIT);

    const envDbgData& ENVDebugOption(int the_nums, const char* the_option[],
                                     bool the_syntax = false);

    int               getProfilerTpaState();
    EVXAStatus        setProfilerTpaState(int state);
    int               getProfilerTcState();
    EVXAStatus        setProfilerTcState(int state);
    EVXAStatus        setProfilerState(int tpaState, int tcState);
    EVX_PROFILER_MODE getProfilerMode();
    EVXAStatus        setProfilerMode(EVX_PROFILER_MODE mode);
    const char*       getProfilerName();
    EVXAStatus        setProfilerName(const char* name);

    const char*  getProfilerPath();
    EVXAStatus   setProfilerPath(const char* path);
    boolean      getProfilerLevel();
    EVXAStatus   setProfilerLevel(boolean the_value);
    boolean      getProfilerMakecsv();
    EVXAStatus   setProfilerMakecsv(boolean the_value);
    boolean      getProfilerWFC();
    EVXAStatus   setProfilerWFC(boolean the_value);
    boolean      getProfilerHTML();
    EVXAStatus   setProfilerHTML(boolean the_value);
    unsigned int getProfilerPresentation();
    EVXAStatus   setProfilerPresentation(unsigned int the_value);

    bool       getProfilerEnableStats();
    EVXAStatus setProfilerEnableStats(bool);
    int        getProfilerSampleSize();
    EVXAStatus setProfilerSampleSize(int);

    bool       getShowAllExecTime(void);
    EVXAStatus setShowAllExecTime(bool the_value);

    // BSB 150549 11-20-2013 TransientDetect support
    bool       getTransientDetect(const char* paramName);
    EVXAStatus setTransientDetect(const char* paramName, bool the_value);

    EVXAStatus recalibrateTester();

    int         getNumActiveObjects(EVX_ACTIVEOBJECT_TYPE type);
    const char* returnActiveObjects(EVX_ACTIVEOBJECT_TYPE type, int activeObject);
    const char* getActiveObject(EVX_ACTIVEOBJECT_TYPE type);
    EVXAStatus  setActiveObject(EVX_ACTIVEOBJECT_TYPE type, const char* objectName);

    const char* getSampleFreq();
    EVXAStatus  setSampleFreq(const char* freq);
    const char* getSampleFreqForStream(int dlogIndex);
    EVXAStatus  setSampleFreqForStream(int dlogIndex, const char* freq);
    const char* getTestIdForStream(int dlogIndex, int displayMode);
    EVXAStatus  setTestIdForStream(int dlogIndex, const char* freq);
    const char* getDatalogFileFreq(int dlogIndex, int displayMode);
    EVXAStatus  setDatalogFileFreq(int dlogIndex, const char* ffreq);
    const char* getDatalogFileDestination(int dlogIndex, int displayMode);
    EVXAStatus  setDatalogFileDestination(int dlogIndex, const char* fdest);
    const char* getDatalogType(int dlogIndex);
    EVXAStatus  setDatalogType(int dlogIndex, const char* type);

    const char* getFunctionFailcount();
    EVXAStatus  setFunctionFailcount(const char* fail_count);
    const char* getScanFailcount();
    EVXAStatus  setScanFailcount(const char* fail_count);
    const char* getBeforeFailcount();
    EVXAStatus  setBeforeFailcount(const char* fail_count);
    const char* getAfterFailcount();
    EVXAStatus  setAfterFailcount(const char* fail_count);

    // Methods for datalog.
    int         getDefaultDatalog();
    EVXAStatus  setDefaultDatalog(int onOff, int is_immediate);
    int         getDefaultDatalogBefore();
    const char* getDatalogString(int dlogIndex, int select, int displayMode);
    EVXAStatus  setDatalogString(int dlogIndex, int select, const char* dlogString);
    int         getNumDatalogs();
    int         getNumDatalogFormats();
    const char* getDatalogFormat(int number);
    int         getNumDatalogAttributes(int column);
    const char* getDlogAttributeString(int column, int attribute);
    void        setDlogAttribute(int column, int attribute, bool value);
    int         findDlogIndex(const char* datalogger_name = "");
    int         findDlogMethod(const char* datalogger_name);
    EVXAStatus  addDlogClient(char*       datalogger_name,
                              char*       client_name    = NULL,
                              EV_IO_TYPE  io_type        = EV_IO_TYPE_FILE,
                              EV_IO_FLUSH flush_type     = DFLT_FLUSH,
                              char*       socket_path    = 0,
                              const char  display_name[] = ":0.0",
                              int         buffered       = 0,
                              const char* enable_exp     = "Dlog:FilterOn");

    // Methods for EIMs.
    int          getNumEimMethods();
    const char*  getEimMethod(int number);
    int          getNumEimObjects();
    const char*  getEimObject(int number);
    int          getNumCurrentEimMethods(const char* objectName);
    const char*  getEimSelected(const char* objectName, int eimNum);
    EVXAStatus   setEimCurrentObject(const char* objectName);
    const char*  getEimCurrentObject();
    const char** getEimCurrentMethods();
    EVXAStatus   deleteEimObject(const char* objectName);

    // These methods are not finalized.
    EVXAStatus insertEim(const char* s1, const char* s2);
    EVXAStatus deleteEim(const char* s1, const char* s2);
    EVXAStatus examineEim(const char* s1);
    EVXAStatus loadEim();
    EVXAStatus saveEim();

    // Methods for MultiSite
    EVXAStatus setStartOfWafer(const char* waferId = "");
    EVXAStatus setEndOfWafer();
    EVXAStatus setSelectedSites(int array_size, int* site_array);
    EVXAStatus setLoadedSites(int array_size, int* site_array);
    int        getNumberOfSelectedSites();
    int        getNumberOfLoadedSites();
    int*       getSelectedSites();
    int*       getLoadedSites();
    EVXAStatus setWaferCoords(int array_size, int* site_array, int* x_coord_array, int* y_coord_array);
    EVXAStatus getWaferCoords(int array_size, int* site_array, int* x_coord_array, int* y_coord_array);

    // Methods for summaries.
    ON_OFF_TYPE          getSummary(EVX_SUMMARY_TYPE summaryType);
    EVXAStatus           setSummary(EVX_SUMMARY_TYPE summaryType, ON_OFF_TYPE onOff);
    EVXAStatus           setSummaryType(EVX_SUMMARY_QA_PROD summaryType);
    EVXAStatus           outputPartialSummary(WAIT_MODE waitMode = EVXA::WAIT);
    EVXAStatus           outputFinalSummary(WAIT_MODE waitmode = EVXA::WAIT);
    EVXAStatus           clearPartialSummary(WAIT_MODE waitmode = EVXA::WAIT);
    EVXAStatus           clearFinalSummary(WAIT_MODE waitmode = EVXA::WAIT);
    EVX_LOT_TYPE_SUMMARY getLotTypeSummary(void);
    EVXAStatus           setLotTypeSummary(EVX_LOT_TYPE_SUMMARY the_type);

    // Methods for test IDs.
    const char*            getTestId(EVX_TESTID_TYPE type);
    EVXAStatus             setTestId(EVX_TESTID_TYPE type, const char* id);
    int                    getTestIdInt(EVX_TESTID_INT_TYPE type);
    EVXAStatus             setTestIdInt(EVX_TESTID_INT_TYPE type, int id);
    EVXAStatus             formatNextMajorIdDefault(char* buffer, int buffer_len);
    EVX_TESTID_DATATYPE    getMajorIdType();
    EVX_TESTID_DATATYPE    getMinorIdType();
    EVX_TESTID_INTEGERMODE getTestIdMode();
    EVXAStatus             setTestIdMode(EVX_TESTID_INTEGERMODE type);

    // Methods for Operator Variables.
    EVXAStatus   insertOpVar(const char* name);
    EVXAStatus   insertOpVar(int row);
    EVXAStatus   deleteOpVar(const char* name);
    EVXAStatus   deleteOpVar(int row);
    int          getNumOpVars();
    OpVarStruct* getOpVar(const char* name);
    OpVarStruct* getOpVar(int row);
    EVXAStatus   setOpVar(const char* name, OpVarStruct* ov);
    EVXAStatus   setOpVar(int rowID, OpVarStruct* ov);
    OpVarStruct* getOpVarList();
    EVXAStatus   setOpVarList(OpVarStruct* ovlist, int length);

    // Misc methods.
    const char* getToolName(EVX_Tool tool);
    EVXAStatus  startTool(EVX_Tool tool, EVXA_LONG windowId = 0,
                          char* tool_name = 0, char* display_name = 0,
                          char* object_name = 0);
    EVXAStatus  setOperationMode(EVX_OPERATION_MODE mode);
    void        setWindowId(long windowId);
    long        getWindowId();
    char*       translate_expr_string(char* the_client);

    // Misc Cadence methods.
    void printer(char* printer);
    void statusCmdf(CMDF_STATUS* status);
    void statusDebug(DEBUG_STATUS* status);
    void statusPrinter(PRINTER_STATUS* status);
    void dbgEnd();

    void setTimeout(int time);
    void raiseCadenceDebugger(void);

    // Methods for status.
    EVXAStatus  getStatus() const;
    const char* getStatusBuffer() const;
    EVXAStatus  clearStatus();

    EVXAStatus addClient(char*       the_client,
                         EV_IO_TYPE  the_io_type,
                         EV_IO_FLUSH the_flush_type     = DFLT_FLUSH,
                         EVXA_ULONG  the_stream_list    = DFLT_STRM,
                         char*       the_socket_path    = 0,
                         const char  the_display_name[] = ":0.0");


    // Alternate version to be used when client names may contain system and/or
    // environment variables to be translated.  The translated client name is
    // passed back in the "client_name" argument.
    EVXAStatus addClient(char*       the_client,
                         EV_IO_TYPE  the_io_type,
                         EV_IO_FLUSH the_flush_type,
                         EVXA_ULONG  the_stream_list,
                         char*       the_socket_path,
                         const char  the_display_name[],
                         char*&      client_name,
                         boolean     backup_flag = FALSE);

    EVXAStatus delClient(char*      the_client,
                         EV_IO_TYPE the_io_type);

    //Methods to support I/O using streams. Callers need to allocate reply char buffer.
    EVXAStatus readln(const char* prompt, const int reply_size, char* reply);
    EVXAStatus readlnWithModule(int moduleId, const char* prompt, const int reply_size, char* reply);
    EVXAStatus writeln(EVXA_ULONG streamList, const char* format, ...);
    EVXAStatus writelnWithModule(int moduleId, EVXA_ULONG streamList, const char* format, ...);

    EVXAStatus prepend_LTXPATH(char* the_path);

    //methods for fault check
    EVXAStatus setFaultCheck(int state);
    int        getFaultCheck(void) const;

    //Methods for EIM_PROC RPC
    EVXAStatus sendConnectEimProc(int port_number, char* eim_name);

    // sendExtIntfCommand: commandData has a string limit of BUFSIZ bytes.
    EVXAStatus sendExtIntfCommand(ExtIntfPort port_type, int address, char* commandData, int responseNeeded,
                                  int fid);

    // getExtIntfData: responseData has a string limit of BUFSIZ bytes that will be returned.
    EVXAStatus getExtIntfData(ExtIntfPort port_type, int address, char* responseData, int fid);

    EVXAStatus       SetForcePatternReload(boolean the_new_value,
                                           boolean the_flow_level_scope = TRUE);
    EVP_OverrideMode GetForcePatternReload(boolean the_flow_level_scope = TRUE);

    EVXAStatus SetSkipPatternLoad(boolean the_new_value);
    int        GetSkipPatternLoad(void);

    EVXAStatus sendObjectmanAbort(EVX_OBJMAN_ABORT_TYPE obj_action = EVX_OBJMAN_ABORT_SAVE);

    EVXAStatus returnExitCode(BOOL raw_data);

    // GetBinName returns a string for the bin name which corresponds
    // to the software bin number passed into the funciton.
    // if more than on bin has the same software bin number then
    // the names are semicolin delimited.
    const char* GetBinName(int soft_bin_num);

    // GetMaxBinObjects returns the max number of bin objects
    int GetMaxBinObjects();

    //GetBinInfo gives the information of the bin to the client
    EVXAStatus GetBinInfo(ProgramControlBinInfoStruct*& binPtr);

    // Due to complete different approach Diamond testers required separate
    // functions for hardware and software bins
    EVXAStatus GetDmdHwBinInfo(ProgramControlBinInfoStruct*& binPtr);
    EVXAStatus GetDmdSwBinInfo(ProgramControlBinInfoStruct*& binPtr);

    // GetBinCounts returns true if bin_name and site are valid, and then sets
    // site specific bin information in count and totalCount
    // Returns false if bin_name or site are not valid, and does sets the counts to ??
    bool getBinCounts(const std::string& bin_name, const EVXA_ULONG site,
                      EVXA_ULONG& count, EVXA_ULONG& totalCount);


    // Methods for Pattern Verification and pattern info
    // Return values are as follows:
    // -1 = Function call failed
    // 0 = Pattern loaded corectly
    // 1 = Pattern not loaded correctly
    // 2 = Pattern not loaded.
    int          VerifyPattern(const char* pat_name, boolean enable_log = FALSE);
    int          VerifyPatterns(boolean enable_log = FALSE);
    const char** GetLoadedPatterns();
    int          GetNumLoadedPatterns();

    int  getMainBackgroundResults(void) const;
    void enableMainBackgroundResults(void);
    void disableMainBackgroundResults(void);

    int isLogDefined(const char* the_name) const;
    int LogNumColumns(const char* the_name) const;
    int LogNumRows(const char* the_name, int the_col) const;

    int    LogGetIntData(const char* the_name, int the_col, int the_row,
                         int the_site) const;
    double LogGetDoubleData(const char* the_name, int the_col, int the_row,
                            int the_site) const;

    // Do a copy of a data, since subsequent call will replace the content of
    // the string.
    char* LogGetStringData(const char* the_name, int the_col, int the_row,
                           int the_site) const;

    int LogGetData(const char* the_name, int the_col, int the_storage[],
                   int the_storage_size, int the_site) const;
    int LogGetData(const char* the_name, int the_col, double the_storage[],
                   int the_storage_size, int the_site) const;
    int LogGetData(const char* the_name, int the_col, char* the_storage[],
                   int the_storage_size, int the_site) const;

    EVXAStatus LogSetData(const char* the_name, int the_col, int the_row,
                          int the_data, int the_site);
    EVXAStatus LogSetData(const char* the_name, int the_col, int the_row,
                          double the_data, int the_site);
    EVXAStatus LogSetData(const char* the_name, int the_col, int the_row,
                          char* the_data, int the_site);

    EVXAStatus LogResetData(const char* the_name);
    int        ConvertToAutobase(EVX_CONVERT_USER_MODE convert_user_mode = EVX_CONVERT_PERIOD_ADDERS);
    int        ProgramValidate(EVC_ProgramValidation validate    = EVC_ALL_VALIDATION,
                               EVC_HeaderType        header_type = EVC_HEADER_OFF,
                               EVC_AbortMode         abort_mode  = EVC_ABORT_ON_ERROR);

    // Tester Health functions
    static EVX_STATE         tester_health_tester_state(void);
    static EVX_PROGRAM_STATE tester_health_program_state(void);
    static void              tester_health_total_crashes(int& num_crit_crash, int& num_non_crit_crash);
    static boolean           tester_health_critical_processes_up(void);
    static char*             tester_health_critical_processes_hung(EVX_PROCESS_HEALTH_STATE& process_state);
    static void              tester_health_dump(void);
    static bool              isProgramUnison(const char* progrName, std::string& errMsg);
    static bool              isUnisonFileExt(const char* filename);
    static bool              isUnisonHeader(const char* str);
    static bool              isUnisonNoRevHeader(const char* str);

    // Robot interface APIs
    EVXAStatus  setCuriEquipList(const std::vector<std::string>& equipList);
    int         getNumberOfRobotNames();
    EVXAStatus  getRobotNames(std::vector<std::string>& robotList);
    std::string getRobotName(int index);
    EVXAStatus  deleteRobotEquip(const std::string& equipObjectName, const std::string& equipName);
    EVXAStatus  insertRobotEquip(const std::string& equipObjectName, const std::string& equipName);
    EVXAStatus  deleteRobotOptions(const std::string& equipObjectName, const std::vector<std::string>& optionNames);
    EVXAStatus  setRobotOptions(const std::string& equipObjectName, const std::vector<std::string>& optionNames, const std::vector<std::string>& optionValues);
    std::string getRobotEquipFromObject(const std::string& equipObjectName);
    EVXAStatus  getRobotOptionsFromObject(const std::string& equipObjectName, std::vector<std::string>& optionNames, std::vector<std::string>& optionValues);
    EVXAStatus  setActiveExtInterfaceObject(const std::string& equipObjectName);
    std::string getActiveExtInterfaceObject();
    EVXAStatus  deleteEquipObject(const std::string& equipObjectName);
    EVXAStatus  insertEquipObject(const std::string& equipObjectName);
    int         getNumExtInterfaceObjects();
    std::string getExtInterfaceName(int number);
    EVXAStatus  getExtInterfaceNames(std::vector<std::string>& objectList);
    EVXAStatus  setDmdActiveRobotEquipment(const std::string& equipObjectName);
    std::string getDmdActiveRobotEquipment() const;

    //faproc interface APIs
    EVXAStatus faprocInvoke(const std::string& command);
    EVXAStatus faprocInvoke(const std::string& command, const EVXA_ULONG site);
    EVXAStatus faprocInvoke(const std::string& command, const std::string& param);
    EVXAStatus faprocInvoke(const std::string& command, const std::string& param, const EVXA_ULONG site);
    EVXAStatus faprocSet(const std::string& token, const EVXA_LONG value);
    EVXAStatus faprocSet(const std::string& token, const EVXA_LONG value, const EVXA_ULONG site);
    EVXAStatus faprocSet(const std::string& token, const std::string& value);
    EVXAStatus faprocSet(const std::string& token, const std::string& value, const EVXA_ULONG site);
    EVXAStatus faprocGet(const std::string& token, std::string& value);
    EVXAStatus faprocGet(const std::string& token, const EVXA_ULONG site, std::string& value);
    EVXAStatus faprocGet(const std::string& token, EVXA_LONG& value);
    EVXAStatus faprocGet(const std::string& token, const EVXA_ULONG site, EVXA_LONG& value);
    EVXAStatus faprocGetEquipmentList(std::vector<std::string>& equipList);
    EVXAStatus faprocSetServerConnection(const EVX_FAPROC_SERVER_CONNECTION connection);
    EVXAStatus faprocLoadUserLibrary(const std::string& libName, const int priority);
    EVXAStatus faprocUnloadUserLibrary(const std::string& libName);
    EVXAStatus faprocGetUserLibraryList(std::vector<std::string>& libList);
    EVXAStatus faprocSendCommand(const std::string& command, const std::string& s_param1 = "", const EVXA_ULONG l_param2 = 0, const bool b_param3 = false);

    // For starting a UDS session from optool or start_diags
    EVXAStatus newDiagnosticSession(EVX_SESSION_TYPE sessionType     = EVX_NO_SESSION_TYPE, // 0 for Cadence, 1 for UTL
                                    const char*      programName     = "Untitled",
                                    WAIT_MODE        waitMode        = EVXA::NO_WAIT,
                                    DISPLAY_MODE     displayMode     = EVXA::DISPLAY,
                                    const char**     commandLineArgs = 0);

    // for compatability with OIC in Unison 1.0
    EVXAStatus setCwd(const char* path);
    EVXAStatus clearAlarm(bool rearm);
    EVXAStatus setRealTimeDatalogDisplayWidth(unsigned int width);

    EVXAStatus getDmdFixtureCalFlags(const std::string& jobFile, std::string& strFlags);

    EVXAStatus getTestExecType(TestExecType& type) const;

    EVXAStatus getDefaultFileFilter(const std::string& filterType, std::string& defaultFilter);
    EVXAStatus findDiagPath(const std::string& diagName, const EVX_DIGITAL_CRATE_TYPE digCrate, std::string& diagPath);
    bool       isProgramLoadDone();

    // GEM Interface Methods
    EVX_GemStatus            gemGetStatus();
    EVX_GemStatus            gemGetRecipeList(std::vector<std::string>& recipeList);
    EVX_GemStatus            gemUploadRecipe(const std::string& pcPPID);
    EVX_GemStatus            gemDownloadRecipe(const std::string& pcPPID);
    EVX_GemStatus            gemCreateRecipe(const std::string& pcPPID, const std::string& pcPPBody);
    EVX_GemStatus            gemDeleteRecipe(const std::string& pcPPID);
    EVX_GemStatus            gemLoadRecipe(const std::string& pcPPID);
    EVX_GemStatus            gemOpenRecipe(const std::string& pcPPID, std::string& strPath);
    EVX_GemStatus            gemCloseRecipe(const std::string& pcPPID, const std::string& strPath);
    EVX_GemLinkState         gemGetLinkState();
    EVX_GemLinkState         gemGetDefaultLinkState();
    EVX_GemControlState      gemGetControlState();
    EVX_GemControlState      gemGetDefaultControlState();
    EVX_GemSpoolState        gemGetSpoolState();
    EVX_GemStatus            gemSetLinkState(bool blEnabled);
    EVX_GemStatus            gemSetDefaultLinkState(bool blEnabled);
    EVX_GemStatus            gemSetControlState(EVX_GemControlState controlState);
    EVX_GemStatus            gemSetDefaultControlState(EVX_GemControlState controlState);
    EVX_GemStatus            gemSendMsgToHost(const std::string& pcMessage);
    EVX_GemStatus            gemAckMsgReceived();
    EVXAStatus               notifyGemRunning();
    EVXAStatus               notifyGemStateChange(const bool linkState, const bool controlState, const bool spoolState, const char* text_msg);
    EVXAStatus               notifyGemTerminalMessage(const std::string& pcMessage);
    bool                     registerRecipeExtension(const std::string& ext_text);                            // depricated do not use
    bool                     unregisterRecipeExtension();                                                     // depricated do not use
    EVX_RecipeExtensionState validateRecipeExtension(const std::string& ext_text);                            // depricated do not use
    EVXAStatus               notifyRecipeDecode(const std::string& ext_text, const std::string& recipe_text); // depricated do not use
    EVXAStatus               notifyDecodedRecipe(const std::string& prog_name);                               // depricated do not use
    EVXAStatus               notifyRecipeStatus(const std::string& status_text);                              // depricated do not use

    // WCR interface.
    EVXAStatus  setWaferInformation(EVX_WAFER_UNIT unit, double wafer_size, double die_height, double die_width, double flat, unsigned int num_die); // substrate_type will be "Wafer"
    EVXAStatus  setSubstrateInformation(const char* substrate_type, EVX_SUBSTRATE_UNIT unit, double wafer_size, double die_height, double die_width,
                                        unsigned num_x_die, unsigned num_y_die, double flat, unsigned num_die, EVX_SUBSTRATE_ORIGIN origin);
    EVXAStatus  setWaferCenterDie(int x, int y);
    EVXAStatus  setWaferCoordDirection(bool left, bool up); // true is going left or up.
    EVXAStatus  setWaferFirstDie(int x, int y);
    EVXAStatus  setWaferReferenceDie(int x, int y);
    EVXAStatus  setEndOfWafer(WAIT_MODE waitMode);                         // Similar to the call above but this one blocks if waitMode = EVXA::WAIT
    EVXAStatus  setEndOfLot(WAIT_MODE waitMode, boolean do_final_summary); // Similar to the call above but this one blocks if waitMode = EVXA::WAIT
    EVX_QA_MODE getQAMode();

    EVXAStatus getPluginList(std::vector<std::string>& pluginList);

    EVXAStatus setQAMode(EVX_QA_MODE mode);

    EVXAStatus setQARetestCount(unsigned);
    unsigned   getQARetestCount();

    boolean getSamplingEnable();
    boolean getSamplingEnable(int test_number);

    EVXAStatus setSamplingEnable(boolean enable);
    EVXAStatus setSamplingEnable(int test_number, boolean enable, int start_after = 0, int interval = 1);

    int getSamplingStartAfter(int test_number);
    int getSamplingInterval(int test_number);

    boolean    getSkippingEnable();
    EVXAStatus setSkippingEnable(boolean enable);

    boolean    getSkipping(int test_number);
    EVXAStatus setSkipping(int test_number, boolean enable);

    std::vector<int> getTestNumbers();

    EVXAStatus notifyRecipeStatus(const EVX_RECIPE_PARSE_STATUS& status);
    EVXAStatus BlockRobot();
    EVXAStatus UnblockRobot();

    // mulitsite setExpression exprValues are sized for number of selected sites +1.
    // and start at index 1 (sites are 1-based).
    EVXAStatus setExpression(const std::string& exprName, const std::vector<std::string>& exprValues);

    boolean getProtectedProgram();
}; // ProgramControl

} // namespace FAMODULE