//////////////////////////////////////////////////////////////////////
//             Copyright 1998, LTX Corporation, Westwood, MA
//
// ProgramControlSingle.hxx  --
//
// Revision History:
//
//
//////////////////////////////////////////////////////////////////////
#ifndef PROGRAMCONTROLSINGLE_HXX
#define PROGRAMCONTROLSINGLE_HXX

#include "TesterConnectionSingle.hxx"
#include "evxa/EVX_Streams.hxx"
#include "evxa/EVXA_Structs.hxx"
#include "mtplib/evx_typedefs.hxx"
#include "mtplib/evx_flow_entry_point.h"
#include <string>
#include <list>
#include <vector>

//This structure is required to pass the bin information to the client.
//A pointer to this structure in the program ,will get the information about the following bin elements:
//bin_name , bin_count, hwbin,swbin,bin_type.
struct ProgramControlBinInfoStruct;
class ProgramControlSingle_i;
class envDbgData;

class ProgramControlSingle
{
private:
    ProgramControlSingle();
    ProgramControlSingle(const ProgramControlSingle&);
    ProgramControlSingle& operator= (const ProgramControlSingle&);

    ProgramControlSingle_i *d_impl;

    EVXAStatus spawning_iostream( EV_IO_TYPE  the_io_type,
                                  const char* the_client,
                                  const char* the_toolname );
public:
    ProgramControlSingle(const TestheadConnectionSingle& testhead);
    ~ProgramControlSingle();

    //get a handle to the TestheadConnection object
    TestheadConnectionSingle *getTestheadConnection();

    // Methods to check tester.
    int isProgramLoaded() const;
    int isEnvisionLoaded() const;
    int isTesterLoaded() const;
    int isProgramRunning() const;
    int isLedRunning() const;
    int isGemRunning() const;
    GemControlMode getGemControlMode() const;
    int isEnvisionProgramChanged();
    bool isSessionTypeUnison() const;
    bool isProgramLoadDone();

    //methods for vx250 operation
    void resetDigitalSystem(EVXA_ULONG flags);

    // Methods for user info.
    const char *getUserInfo() const;
    const char *getProgramName() const;
    const char *getProgramPath() const;
    EVXAStatus    setProgramPath(const char *path);
    const char *getUserName() const;
    const char *getUserId() const;
    const char *getStartTime() const;
    const char *getDisplay() const;

    EVX_SESSION_TYPE getSessionConfig() const; // 0 for Cadence, 1 for Unison, and 2 for both

    // Methods for program actions.
    EVXAStatus newProgram(const char *programName = "Untitled",
                          WAIT_MODE waitMode = EVXA::WAIT,
                          DISPLAY_MODE displayMode = EVXA::DISPLAY,
                          const char **commandLineArgs = 0);  // JT 11-12-98
    EVXAStatus setFailLimitOpVar(const char *failLimit = "128");
    const char *getFailLimitOpVar();
    EVXAStatus setMaxLineOpVar(const char *maxLine = "128");
    const char *getMaxLineOpVar();
    EVXAStatus newProgram(EVX_SESSION_TYPE sessionType, // 0 for Cadence, 1 for UTL
                          const char *programName = "Untitled",
                          WAIT_MODE waitMode = EVXA::WAIT,
                          DISPLAY_MODE displayMode = EVXA::DISPLAY,
                          const char **commandLineArgs = 0);
    EVXAStatus abortLoad(WAIT_MODE waitMode = EVXA::NO_WAIT, int waitTime = 0);
    EVXAStatus save(const char *programName, WAIT_MODE waitMode = EVXA::WAIT);
    EVXAStatus RemoveEngrTools(WAIT_MODE waitMode = EVXA::WAIT);
    EVXAStatus overlay(const char *programName);
    EVXAStatus overlay(const char *programName, int the_autocompile );
    EVXAStatus overlay(const char *programName, int the_autocompile, int auto_bins, int extref );
    EVXAStatus overlay(const char *programName, int the_autocompile, int auto_bins, int extref, WAIT_MODE waitMode );
    EVXAStatus start(WAIT_MODE waitMode = EVXA::WAIT) const;
    EVXAStatus restart(WAIT_MODE waitMode = EVXA::WAIT) const;
    EVXAStatus reset(const char* reason = NULL);
    // The following methods are intended for Fusion Gem
    // Please consult the documentation
    EVXAStatus pause(); 
    EVXAStatus resume(); 
    int isTesterPaused();


    EVXAStatus setProgramName(char* obj_name); // rename program

    int checkReset();
    EVXAStatus halt(const char* reason = NULL);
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
    BOOL getBreakpointStatus( const char *name ); 
    EVXAStatus setBreakpointStatus( const char *name, BOOL selected );
    std::string getBreakpointState();

    EVX_FlowPolicy getFlowPolicy();
    EVXAStatus setFlowPolicy(EVX_FlowPolicy policy);

    const char *getExpression(const char *exprName,
                              EVX_EXPR_DISPLAY_MODE displayMode);
    EVXAStatus setExpression(const char *expr_name, const char *expr_value);

    const char *getComments(EVX_COMMENT_TYPE commentType);
    EVXAStatus setComments(EVX_COMMENT_TYPE commentType, const char *comments);

    int getNumberCounters();
    int getCounterValue(int counterNumber);
    EVXAStatus setCounterValue(int counterNumber, int counterValue);
    EVXAStatus resetAllCounters();

    EVXAStatus setStartOfLot(const char *lot_id = NULL);
    EVXAStatus setEndOfLot(boolean do_final_summary = FALSE);
    const char *getLotInformation(EVX_LOTINFO_TYPE lotInfoType);
    EVXAStatus setLotInformation(EVX_LOTINFO_TYPE lotInfoType, const char *info);
    EVXAStatus resetAllLotInformation();

    EVXAStatus setLotRetest(bool is_retest_lot, const std::vector<int> &retest_hwbins);
    EVXAStatus getLotRetest(bool &is_retest_lot, std::vector<int> &retest_hwbins);
    EVXAStatus setLotRetest(bool is_retest_lot, const std::vector<std::string> &retest_binnames);
    EVXAStatus getLotRetest(bool &is_retest_lot, std::vector<std::string> &retest_binnames);

    int getPerformanceState(EVX_PERFORMANCE_STATE state);
    EVXAStatus setPerformanceState(EVX_PERFORMANCE_STATE state, int stateValue);
    const char *getPerformanceString(EVX_PERFORMANCE_TYPE perfType);
    EVXAStatus updatePerformance();

    EVXAStatus profilerStart(int doTc = 1, int doTpa = 1);
    EVXAStatus profilerStop();
    EVXAStatus profilerTransfer(const char *profileName = 0);
    EVXAStatus profilerReset();
      EVXAStatus startNautoProfiling( const char* the_path    = NULL,
				      int         the_program = 0,
				      int         the_level   = 0,
				      int         the_wfc     = 1,
				      int         the_html    = 0,
				      WAIT_MODE   waitMode    = EVXA::WAIT );

      const envDbgData& ENVDebugOption( int the_nums, const char* the_option[],
                                        bool the_syntax = false );

    int getProfilerTpaState();
    EVXAStatus setProfilerTpaState(int state);
    int getProfilerTcState();
    EVXAStatus setProfilerTcState(int state);
    EVXAStatus setProfilerState(int tpaState, int tcState);
    EVX_PROFILER_MODE getProfilerMode();
    EVXAStatus setProfilerMode(EVX_PROFILER_MODE mode);
    const char *getProfilerName();
    EVXAStatus setProfilerName(const char *name);

    const char *getProfilerPath();
    EVXAStatus setProfilerPath(const char *path);
      boolean getProfilerLevel();
      EVXAStatus setProfilerLevel( boolean the_value );
    boolean getProfilerMakecsv();
    EVXAStatus setProfilerMakecsv( boolean the_value );
      boolean getProfilerWFC();
      EVXAStatus setProfilerWFC( boolean the_value );
      boolean getProfilerHTML();
      EVXAStatus setProfilerHTML( boolean the_value );
      unsigned int getProfilerPresentation();
      EVXAStatus setProfilerPresentation( unsigned int the_value );

  bool getProfilerEnableStats();
  EVXAStatus setProfilerEnableStats(bool);
  int getProfilerSampleSize();
  EVXAStatus setProfilerSampleSize(int);


      bool       getShowAllExecTime( void );
      EVXAStatus setShowAllExecTime( bool the_value );

      // BSB 150549 11-20-2013 TransientDetect support
      bool       getTransientDetect( const char *paramName );
      EVXAStatus setTransientDetect( const char *paramName, bool the_value );

    EVXAStatus recalibrateTester();

    int getNumActiveObjects(EVX_ACTIVEOBJECT_TYPE type);
    const char *returnActiveObjects(EVX_ACTIVEOBJECT_TYPE type, int activeObject);
    const char *getActiveObject(EVX_ACTIVEOBJECT_TYPE type);
    EVXAStatus setActiveObject(EVX_ACTIVEOBJECT_TYPE type, const char *objectName);

    const char *getSampleFreq();
    EVXAStatus setSampleFreq(const char *);
    const char *getSampleFreqForStream(int);
    EVXAStatus setSampleFreqForStream(int, const char *);
    const char *getTestIdForStream(int, int);
    EVXAStatus setTestIdForStream(int ,const char *);
    const char *getDatalogFileFreq(int, int);
    EVXAStatus setDatalogFileFreq(int, const char *);
    const char *getDatalogFileDestination(int, int);
    EVXAStatus setDatalogFileDestination(int, const char *);
    const char *getDatalogType(int);
    EVXAStatus setDatalogType(int, const char *);

    const char *getFunctionFailcount();
    EVXAStatus setFunctionFailcount(const char *);
    const char *getScanFailcount();
    EVXAStatus setScanFailcount(const char *);
    const char *getBeforeFailcount();
    EVXAStatus setBeforeFailcount(const char *);
    const char *getAfterFailcount();
    EVXAStatus setAfterFailcount(const char *);

    // Methods for datalog.
    int getDefaultDatalog();
    EVXAStatus setDefaultDatalog(int onOff, int);
    int getDefaultDatalogBefore();
    const char *getDatalogString(int dlogRow, int dlogCol, int displayMode);
    EVXAStatus setDatalogString(int dlogRow, int dlogCol, const char *dlogString);
    int getNumDatalogs();
    int getNumDatalogFormats();
    const char *getDatalogFormat(int number);
    int getNumDatalogAttributes(int column);
    const char *getDlogAttributeString(int column, int attribute);
    void setDlogAttribute(int column, int attribute, bool value);
    int findDlogIndex(const char* datalogger_name = "");
    int findDlogMethod(const char* datalogger_name);
    EVXAStatus addDlogClient(char* datalogger_name, \
                             char* client_name = NULL, \
                             EV_IO_TYPE io_type = EV_IO_TYPE_FILE, \
                             EV_IO_FLUSH flush_type = DFLT_FLUSH, \
                             char* socket_path = 0, \
                             const char display_name[] = ":0.0", \
                             int buffered = 0,
                             const char* enable_exp = "Dlog:FilterOn");

  // Methods for EIMs.
    int getNumEimMethods();
    const char *getEimMethod(int number);
    int getNumEimObjects();
    const char *getEimObject(int number);
    int getNumCurrentEimMethods(const char *objectName);
    const char *getEimSelected(const char *objectName, int eimNum);
    EVXAStatus setEimCurrentObject(const char *objectName);
    const char *getEimCurrentObject();
    const char **getEimCurrentMethods();
    EVXAStatus deleteEimObject(const char *objectName);

    // These methods are not finalized.
    EVXAStatus insertEim(const char *, const char *);
    EVXAStatus deleteEim(const char *, const char *);
    EVXAStatus examineEim(const char *);
    EVXAStatus loadEim();
    EVXAStatus saveEim();

    // Methods for MultiSite
    EVXAStatus setStartOfWafer(const char *waferId="");
    EVXAStatus setEndOfWafer();
    EVXAStatus setSelectedSites(int array_size, int *site_array);
    EVXAStatus setLoadedSites(int array_size, int *site_array);
    int getNumberOfSelectedSites();
    int getNumberOfLoadedSites();
    int getNumberOfLoadedSitesModule();
    int *getSelectedSites();
    int *getLoadedSites();
    int *getLoadedSitesModule();
    EVXAStatus setWaferCoords(int array_size, int *site_array, int *x_coord_array, int *y_coord_array);
    EVXAStatus getWaferCoords(int array_size, int *site_array, int *x_coord_array, int *y_coord_array);

    // Methods for summaries.
    ON_OFF_TYPE getSummary(EVX_SUMMARY_TYPE summaryType);
    EVXAStatus setSummary(EVX_SUMMARY_TYPE summaryType, ON_OFF_TYPE onOff);
    EVXAStatus setSummaryType(EVX_SUMMARY_QA_PROD summaryType);
    EVXAStatus outputPartialSummary(WAIT_MODE waitMode = EVXA::WAIT);
    EVXAStatus outputFinalSummary(WAIT_MODE waitmode = EVXA::WAIT);
    EVXAStatus clearPartialSummary(WAIT_MODE waitmode = EVXA::WAIT);
    EVXAStatus clearFinalSummary(WAIT_MODE waitmode = EVXA::WAIT);
    EVX_LOT_TYPE_SUMMARY getLotTypeSummary( void );
    EVXAStatus           setLotTypeSummary( EVX_LOT_TYPE_SUMMARY the_type );

    // Methods for test IDs.
    const char *getTestId(EVX_TESTID_TYPE);
    EVXAStatus setTestId(EVX_TESTID_TYPE, const char *);
    int getTestIdInt(EVX_TESTID_INT_TYPE);
    EVXAStatus setTestIdInt(EVX_TESTID_INT_TYPE, int);
    EVXAStatus formatNextMajorIdDefault(char *buffer, int buffer_len);
    EVX_TESTID_DATATYPE getMajorIdType();
    EVX_TESTID_DATATYPE getMinorIdType();
    EVX_TESTID_INTEGERMODE getTestIdMode();
    EVXAStatus setTestIdMode(EVX_TESTID_INTEGERMODE);

    // Methods for Operator Variables.
    EVXAStatus insertOpVar(const char *name);
    EVXAStatus insertOpVar(int row);
    EVXAStatus deleteOpVar(const char *name);
    EVXAStatus deleteOpVar(int row);
    int getNumOpVars();
    OpVarStruct *getOpVar(const char *name);
    OpVarStruct *getOpVar(int row);
    EVXAStatus setOpVar(const char *name, OpVarStruct *ov);
    EVXAStatus setOpVar(int rowID, OpVarStruct *ov);
    OpVarStruct *getOpVarList() ;
    EVXAStatus setOpVarList(OpVarStruct *ovlist, int length);

    // Misc methods.
    EVXAStatus startTool(EVX_Tool tool, EVXA_LONG windowId = 0,
                         char* tool_name = 0, char* display_name = 0,
                         char* object_name = 0);
    EVXAStatus setOperationMode(EVX_OPERATION_MODE mode);
    void setWindowId(long windowId);
    long getWindowId();
    char* translate_expr_string(char* the_client);

    // Misc Cadence methods.
    void printer(char *printer);
    void statusCmdf(CMDF_STATUS *status);
    void statusDebug(DEBUG_STATUS *status);
    void statusPrinter(PRINTER_STATUS *status);

    void setTimeout(int time);
#ifdef UNUSED_CADENCE
    void raiseCadenceDebugger(void);
#endif // UNUSED_CADENCE

    // Methods for status.
    EVXAStatus getStatus() const;
    const char *getStatusBuffer() const;
    EVXAStatus clearStatus();

    EVXAStatus addClient( char*             the_client,
                          EV_IO_TYPE        the_io_type,
                          EV_IO_FLUSH       the_flush_type     = DFLT_FLUSH,
                          EVXA_ULONG        the_stream_list    = DFLT_STRM,
                          char*             the_socket_path    = 0,
                          const char        the_display_name[] = ":0.0" );
    

    // Alternate version to be used when client names may contain system and/or
    // environment variables to be translated.  The translated client name is
    // passed back in the "client_name" argument.
    EVXAStatus addClient( char*             the_client,
                          EV_IO_TYPE        the_io_type,
                          EV_IO_FLUSH       the_flush_type,
                          EVXA_ULONG        the_stream_list,
                          char*             the_socket_path,
                          const char        the_display_name[],
                          char*&            client_name,
                          boolean           backup_flag = FALSE );

    EVXAStatus delClient( char*       the_client,
                          EV_IO_TYPE  the_io_type );

    //Methods to support I/O using streams. Callers need to allocate reply char buffer.
    EVXAStatus readln(const char *prompt, const int reply_size, char *reply);
    EVXAStatus writeln(EVXA_ULONG streamList, const char *format, ...);

    EVXAStatus prepend_LTXPATH( char* the_path );

    //methods for fault check
    EVXAStatus setFaultCheck(int state);
    int getFaultCheck(void) const;

    //Methods for EIM_PROC RPC
    EVXAStatus sendConnectEimProc(int port_number, char *eim_name);

    // sendExtIntfCommand: commandData has a string limit of BUFSIZ bytes.
    EVXAStatus sendExtIntfCommand(ExtIntfPort port_type, int address, char *commandData, int responseNeeded,
                                  int fid);
    
    // getExtIntfData: responseData has a string limit of BUFSIZ bytes that will be returned.
    EVXAStatus getExtIntfData(ExtIntfPort port_type, int address, char *responseData, int fid);

      EVXAStatus SetForcePatternReload( boolean the_new_value,
                                        boolean the_flow_level_scope = TRUE );
      EVP_OverrideMode GetForcePatternReload( boolean the_flow_level_scope = TRUE );

      EVXAStatus SetSkipPatternLoad( boolean the_new_value );
      int GetSkipPatternLoad( void );

    EVXAStatus sendObjectmanAbort(EVX_OBJMAN_ABORT_TYPE obj_action = EVX_OBJMAN_ABORT_SAVE);

    EVXAStatus returnExitCode(BOOL raw_data);

  // GetBinName returns a string for the bin name which corresponds
  // to the software bin number passed into the funciton.
  // if more than on bin has the same software bin number then
  // the names are semicolin delimited.
    const char * GetBinName( int soft_bin_num);

    // GetMaxBinObjects returns the max number of bin objects
    int GetMaxBinObjects();

    //GetBinInfo gives the information of the bin to the client
    EVXAStatus GetBinInfo(ProgramControlBinInfoStruct *&binPtr);

    // GetBinCounts returns true if bin_name and site are valid, and then sets 
    // site specific bin information in count and totalCount
    // Returns false if bin_name or site are not valid, and does sets the counts to ??
    bool getBinCounts(const std::string &bin_name, const EVXA_ULONG site, 
                      EVXA_ULONG &count, EVXA_ULONG &totalCount);


    // Methods for Pattern Verification and pattern info
    // Return values are as follows:
    // -1 = Function call failed
    // 0 = Pattern loaded corectly 
    // 1 = Pattern not loaded correctly
    // 2 = Pattern not loaded.
    int VerifyPattern(const char *pat_name, boolean enable_log = FALSE);
    int VerifyPatterns( boolean enable_log = FALSE);
    const char **GetLoadedPatterns();
    int GetNumLoadedPatterns();

      int  getMainBackgroundResults( void ) const;
      void enableMainBackgroundResults( void );
      void disableMainBackgroundResults( void );

      int isLogDefined( const char* the_name ) const;
      int LogNumColumns( const char* the_name ) const;
      int LogNumRows( const char* the_name, int the_col ) const;
      
      int LogGetIntData( const char* the_name, int the_col, int the_row,
			 int         the_site ) const;
      double LogGetDoubleData( const char* the_name, int the_col, int the_row,
			       int         the_site ) const;

      // Do a copy of a data, since subsequent call will replace the content of
      // the string.
      char* LogGetStringData( const char* the_name, int the_col, int the_row,
			      int         the_site ) const;

      int LogGetData( const char* the_name, int the_col, int the_storage[],
		      int         the_storage_size, int the_site ) const;
      int LogGetData( const char* the_name, int the_col, double the_storage[],
		      int         the_storage_size, int the_site ) const;
      int LogGetData( const char* the_name, int the_col, char* the_storage[],
		      int         the_storage_size, int the_site ) const;

      EVXAStatus LogSetData( const char* the_name, int the_col, int the_row,
			     int         the_data, int the_site );
      EVXAStatus LogSetData( const char* the_name, int the_col, int the_row,
			     double      the_data, int the_site );
      EVXAStatus LogSetData( const char* the_name, int the_col, int the_row,
			     char*       the_data, int the_site );

      EVXAStatus LogResetData( const char* the_name );
    int ConvertToAutobase (EVX_CONVERT_USER_MODE convert_user_mode = EVX_CONVERT_PERIOD_ADDERS);
    int ProgramValidate (EVC_ProgramValidation validate = EVC_ALL_VALIDATION,
			 EVC_HeaderType header_type = EVC_HEADER_OFF,
			 EVC_AbortMode abort_mode = EVC_ABORT_ON_ERROR);

    // Robot interface APIs
    EVXAStatus setCuriEquipList (std::vector<std::string> equipList);
    int getNumberOfRobotNames ();
    EVXAStatus getRobotNames (std::vector<std::string> &robotList);
    std::string getRobotName (int index);
    EVXAStatus deleteRobotEquip (const std::string equipObjectName, const std::string equipName);
    EVXAStatus insertRobotEquip (const std::string equipObjectName, const std::string equipName);
    EVXAStatus deleteRobotOptions (const std::string equipObjectName, const std::vector<std::string> optionNames);	
    EVXAStatus setRobotOptions (const std::string equipObjectName, const std::vector<std::string> optionNames, const std::vector<std::string> optionValues);
    std::string getRobotEquipFromObject (const std::string equipObjectName);
    EVXAStatus getRobotOptionsFromObject (const std::string equipObjectName, std::vector<std::string> &optionNames, std::vector<std::string> &optionValues);
    EVXAStatus setActiveExtInterfaceObject(const std::string equipObjectName);
    std::string getActiveExtInterfaceObject();
    EVXAStatus deleteEquipObject(const std::string equipObjectName);
    EVXAStatus insertEquipObject(const std::string equipObjectName);
    int getNumExtInterfaceObjects();
    std::string getExtInterfaceName(int number);
    EVXAStatus getExtInterfaceNames(std::vector<std::string> &objectList);

    // for compatability with OIC in Unison 1.0
    EVXAStatus getTestExecType(TestExecType& type);
    EVXAStatus enableBinToolRunning(bool enable);
    EVXAStatus enableErrorToolRunning(bool enable);

    EVXAStatus getEnvifCommandLine(int& envifMode,
                  DISPLAY_MODE& displayMode,
                  const char **&arguments,
                  const char *programName,
                  EVX_SESSION_TYPE& sessionType,
                  char* path1, const char **argv, char* simName);

    bool checkSameUser(const char* service_file, const char* testerName);
    EVXAStatus setLTUserData(WAIT_MODE waitMode);
    void loadsWaitForNotifications();
    void openNotification();
    void closeNotification();
    EVXAStatus waitForNotification(EVX_PROGRAM_STATE *states = 0, int waitTime = 0);
    EVXAStatus waitForNotificationAllSockets(EVX_PROGRAM_STATE *states);
    EVXAStatus getDefaultFileFilter(const std::string& filterType, std::string& defaultFilter);
    void setupProgramControlWaitData();
    int getProgramControlWaitData();

    EVXAStatus setWaferInformation(EVX_WAFER_UNIT unit, double wafer_size, double die_height, double die_width, double flat, unsigned int num_die);
    EVXAStatus setSubstrateInformation(const char *substrate_type, EVX_SUBSTRATE_UNIT unit, double wafer_size, double die_height, double die_width,
                                       unsigned num_x_die, unsigned num_y_die, double flat, unsigned num_die, EVX_SUBSTRATE_ORIGIN origin);
    EVXAStatus setWaferCenterDie(int x, int y); 
    EVXAStatus setWaferCoordDirection(bool left, bool up);  // true is going left or up.
    EVXAStatus setWaferFirstDie(int x, int y);
    EVXAStatus setWaferReferenceDie(int x, int y); 

    EVXAStatus getPluginList (std::vector<std::string> &pluginList);

    EVX_QA_MODE getQAMode();
    EVXAStatus  setQAMode(EVX_QA_MODE mode);
    
    EVXAStatus setQARetestCount(unsigned);
    unsigned getQARetestCount();
    
    boolean     getSamplingEnable();   
    boolean     getSamplingEnable(int test_number);
    
    EVXAStatus  setSamplingEnable(boolean enable);
    int         getSamplingStartAfter(int test_number);
    int         getSamplingInterval(int test_number);   
    EVXAStatus  setSkippingEnable(boolean enable);    
    
    boolean     getSkipping(int test_number);
    EVXAStatus  setSkipping(int test_number, boolean enable);       

    std::vector<int> getTestNumbers();

    boolean     getProtectedProgram();   

    // mulitsite setExpression exprValues are sized for number of selected sites +1.
    // and start at index 1 (sites are 1-based).
    EVXAStatus setExpression(const std::string &exprName, const std::vector<std::string> &exprValues);

}; // ProgramControl

#endif
