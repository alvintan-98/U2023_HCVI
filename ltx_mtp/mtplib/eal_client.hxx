//////////////////////////////////////////////////////////////////////
//             Copyright 1998, LTX Corporation, Westwood, MA
//
// Author: Shah Alam
// eal_client.hxx 
//
//      This is the header file for the class EAL_CLIENT and
//      provides the client side of the RPC for the Envision Access
//      Library.
//
//      Client Applications (EVXA) must include mtplib/eal_client.hxx
//      and must link in any one of the following:
//		/vobs/ltx_mtp/mtplib/sun/eal_client.o
//		/vobs/ltx_mtp/mtplib/envision/eal_client.o
//
// 	99-08-24  alam  Added wait_for_reply() to handle timeouts
//      98-04-20  CEA   Added the following functions under
//                             command area:
//                             EAL_set_break()
//                             EAL_set_trace ()
//                             EAL_set_datalog ()
//                             EAL_set_override ()
//                             EAL_get_break ()
//                             EAL_get_trace ()
//                             EAL_get_datalog ()
//                             EAL_get_override ()
//                             Added the enum EVX_Filter
//
//////////////////////////////////////////////////////////////////////
#ifndef EAL_CLIENT_HXX
#define EAL_CLIENT_HXX

#include "include/sock_ipc.hxx"
#include "evxa/EVX_Streams.hxx"
#include <sys/types.h>
#include "mtp_boolean.h"
#include "include/sts.hxx"
#include "evxa/EVX_Types.hxx"
#include "ev_ExprDisplayMode.hxx"
#include "evx_flow_entry_point.h"
#include "evx_typedefs.hxx"
#include "evxLDLibPath.hxx"
#include <vector>
#include <iostream>

class EAL_CLIENT
{
private:

    SOCK_IPC *sipc;  //this is the connection to the NICIF and will be
	             //passed in via the constructor
    int hd;
    IPC_MSG msg;
    int dest;
    boolean timeout_occurred;
    bool is32Bit; // true if talking to a 32 bit server (U4 or later)
	
    EAL_CLIENT();
    EAL_CLIENT(const EAL_CLIENT &);
    EAL_CLIENT & operator=(const EAL_CLIENT &);

public:

     EAL_CLIENT(SOCK_IPC *sock_ipc, int head, STS &sts);
    ~EAL_CLIENT(){};


    void set32Bit(bool value) { is32Bit = value; }
    bool get32Bit() const { return is32Bit; }
    // =================================================================================
    // =                                                                               =
    // =                            Error Handler Operations                           =
    // =                                                                               =
    // =================================================================================

    void wait_for_reply(WORD expected_reply_cmd, STS &sts);
	
    int EAL_error_handler ( EVX_ERROR_LEVEL level,  // see levels above
                        const char *filename,   // __FILE__ file where the error occurs
                        int line_number,        // __LINE__ line of error
                        const char *error_string1,  // informative error string 1
                        const char *error_string2 );// informative error string 2	


    // =================================================================================
    // =                                                                               =
    // =                            Command Operations                                 =
    // =                                                                               =
    // =================================================================================


    void EAL_test(STS &sts);
    void EAL_retest(STS &sts);
    void EAL_pause(STS &sts);
    void EAL_resume(STS &sts);
    int  EAL_isTesterPaused(STS &sts);
    void EAL_check_reset(BOOL&, STS &sts);

    //Command Area: Break, Trace, Datalog, and Override Options...
    void EAL_set_break ( EVX_Filter, STS &sts );

    void EAL_set_trace ( EVX_Filter, STS &sts );

    void EAL_set_datalog ( EVX_Filter, STS &sts );
    void EAL_set_override ( EVX_Filter, STS &sts );

    void EAL_get_break ( EVX_Filter &, STS &sts );

    void EAL_get_trace ( EVX_Filter &, STS &sts );

    void EAL_get_datalog ( EVX_Filter &, STS &sts );

    void EAL_get_override ( EVX_Filter &, STS &sts );

    void EAL_getBreakpointList( EVX_BREAKPOINT_LIST &blist, STS &sts );
    void EAL_getBreakpointStatus( const char *name, BOOL &selected, STS &sts );
    void EAL_setBreakpointStatus( const char *name, BOOL selected, STS &sts );
    void EAL_getBreakpointState(std::string &state, STS &sts);

    void EAL_get_bin_name (char * &bin_name, int soft_bin_num, STS &sts);
	
    void EAL_get_max_bin_objects(int &bin_objects,STS &sts);

    void EAL_get_bin_info(int array_size,char **bin_name, int *bin_count,int *hwbin, int *swbin, char **bin_type, STS &sts);
      
    bool EAL_get_bin_counts(const std::string &bin_name, unsigned int site, 
                            unsigned int &count, unsigned int &totalCount, STS &sts);

    void EAL_verify_pattern(const char *pat_name , boolean enable_log, STS &sts); 

    void EAL_verify_patterns(boolean enable_log,STS &sts); 
     
    void EAL_get_loaded_patterns(int num_loaded_pats,char ** loaded_pats,STS &sts); 
      
    void EAL_get_num_loaded_patterns(int &num_loaded_pats,STS &sts); 

    // =================================================================================
    // =                                                                               =
    // =                             Tester Operations                                 =
    // =                                                                               =
    // =================================================================================

    void EAL_recalibrate_tester( STS &sts  );
    void EAL_reset_digital_system( unsigned int flags, STS &sts );    

    // =================================================================================
    // =                                                                               =
    // =                            File Menu Operations                               =
    // =                                                                               =
    // =================================================================================
	

    void EAL_save_filename(char *filename, int default_to_backup, STS &sts);

    void EAL_overlay_filename(char *filename, int autocompile, int auto_bins, int extref, STS &sts);

    void EAL_release_resources(BOOL prompt_if_modified, STS &sts);
    void EAL_release_resources(STS &sts)
        { EAL_release_resources (TRUE, sts); }



    // This function is used to check if a rpgoram has changed
    void EAL_check_program_changed(BOOL&, STS &sts);

	
    // =================================================================================
    // =                                                                               =
    // =                            Edit Menu Operations                               =
    // =                                                                               =
    // =================================================================================

    // Expressions - These are used in Lot information, Comments, and Performace APIs, but
    // can be used by themselves.
    void EAL_set_expression( boolean &, const char *expr_name, const char *expr_value, STS &sts );

    void EAL_get_expression( boolean &, const char *expr_name, ev_ExprDisplayMode display_mode, char *&expr_value, STS &sts );

    // Edit Menu: Comments
    void EAL_get_comments ( char *&, EVX_COMMENT_TYPE, STS &sts );// Original returns const char *

    void EAL_set_comments ( EVX_COMMENT_TYPE, const char *, STS &sts );

    // Edit Menu: Counters
    void EAL_get_number_counters( int &, STS &sts );// Original returns int

    void EAL_get_counter_value ( int &, int counter_number, STS &sts );// Original returns int

    void EAL_set_counter_value ( int counter_number, int counter_value, STS &sts);

    void EAL_reset_all_counters( STS &sts );

    // Edit Menu: Lot Information
    void EAL_get_lot_information ( char *&, EVX_LOTINFO_TYPE, STS &sts );// Original returns const char *

    void EAL_set_lot_information ( EVX_LOTINFO_TYPE, const char *, STS &sts );

    void EAL_reset_all_lot_information( STS &sts );

    void EAL_StartOfLot(const char *, STS &sts);

    void EAL_EndOfLot(boolean do_final_summary, STS &sts);

    void EAL_SetLotRetest(bool, const std::vector<int> &, STS &sts);

    void EAL_GetLotRetest(bool &, std::vector<int> &, STS &sts);

    void EAL_SetLotRetest(bool, const std::vector<std::string> &, STS &sts);

    void EAL_GetLotRetest(bool &, std::vector<std::string> &, STS &sts);

    // Edit Menu: Performance
    void EAL_set_performance_state ( EVX_PERFORMANCE_STATE, int, STS &sts );

    void EAL_get_performance_state ( int &, EVX_PERFORMANCE_STATE, STS &sts );// Original returns int

    void EAL_get_performance_string ( char *&, EVX_PERFORMANCE_TYPE, STS &sts );// Original returns const char *

    void EAL_update_performance( STS &sts );

    // Edit Menu: Performance: Profiler
    void EAL_profiler_start( int do_tc, int do_tpa, STS &sts );

    void EAL_profiler_stop( STS &sts );

    void EAL_profiler_transfer ( char *profile_name, STS &sts );

    void EAL_profiler_reset( STS &sts );

    void EAL_get_profiler_TPA_state( int &, STS &sts );// Original returns int

    void EAL_get_profiler_TC_state( int &, STS &sts );// Original returns int

    void EAL_get_profiler_mode( EVX_PROFILER_MODE &, STS &sts );// Original returns int

    void EAL_get_profiler_name( char *&, STS &sts );// Original returns const char *
    void EAL_get_profiler_path( char *&, STS &sts );// Original returns const char *

    void EAL_set_TPA_TC( int tpa, int tc, STS &sts );

    void EAL_set_profiler_name( const char *profiler_name, STS &sts );
    void EAL_set_profiler_path( const char *profiler_path, STS &sts );

    void EAL_set_profiler_mode( EVX_PROFILER_MODE profiler_mode, STS &sts );

    void EAL_get_profiler_level( boolean& the_value, STS& sts );
    void EAL_get_profiler_makecsv( boolean& the_value, STS& sts );
    void EAL_get_profiler_wfc( boolean& the_value, STS& sts );
    void EAL_get_profiler_html( boolean& the_value, STS& sts );
    void EAL_get_profiler_presentation( unsigned int& the_value, STS& sts );
    void EAL_set_profiler_level( boolean the_value, STS& sts );
    void EAL_set_profiler_makecsv( boolean the_value, STS& sts );
    void EAL_set_profiler_wfc( boolean the_value, STS& sts );
    void EAL_set_profiler_html( boolean the_value, STS& sts );
    void EAL_set_profiler_presentation( unsigned int the_value, STS& sts );

    void EAL_get_profiler_enable_stats( bool& the_value, STS& sts );
    void EAL_set_profiler_enable_stats( bool the_value, STS& sts );
    void EAL_get_profiler_sample_size( int &the_value, STS &sts );
    void EAL_set_profiler_sample_size( int the_value, STS &sts );

    void EAL_set_ShowAllExecTime( bool the_value, STS& sts );
    void EAL_get_ShowAllExecTime( bool& the_value, STS& sts );

    // BSB 150549 11-20-2013 TransientDetect support
    void EAL_set_TransientDetect( const char* ParamName, bool the_value, STS& sts );
    void EAL_get_TransientDetect( const char* ParamName, bool& the_value, STS& sts );

    void EAL_ENVDebugOption( int the_nums, const char* the_option[],
                             bool the_syntax,  envDbgData& the_value, STS& sts );

    // =================================================================================
    // =                                                                               =
    // =                            Setup Menu Operations                              =
    // =                                                                               =
    // =================================================================================

    // Setup Menu: AdapterBoard Selectction
    //             Active Bin Map
    //             Active Flow Selection
    //             Trigger Selection
    //             Active Wafer Selection
    void EAL_get_num_active_objects ( int &, EVX_ACTIVEOBJECT_TYPE, STS &sts );// Original returns int

    void EAL_return_active_objects ( char *&, EVX_ACTIVEOBJECT_TYPE, int, STS &sts );// Original returns const char *

    void EAL_get_active_object ( char *&, EVX_ACTIVEOBJECT_TYPE, STS &sts );// Original returns const char *

    void EAL_set_active_object ( EVX_ACTIVEOBJECT_TYPE, const char*, STS &sts  );

    // Setup Menu: Datalog Setup
    void EAL_set_sample_freq ( const char *, STS &sts );

    void EAL_get_sample_freq ( char *&, STS &sts );// Original returns const char *

    void EAL_get_sample_freq_for_dlog ( int, char *&, STS &sts );

    void EAL_set_sample_freq_for_dlog ( int, const char *, STS &sts );

    void EAL_get_testid_for_dlog ( int, int, char *&, STS &sts );

    void EAL_set_testid_for_dlog ( int, const char *, STS &sts );

    void EAL_get_file_freq_for_dlog ( int, int, char *&, STS &sts );

    void EAL_set_file_freq_for_dlog ( int, const char *, STS &sts );

    void EAL_get_file_dest_for_dlog(int, int, char *&, STS &sts );

    void EAL_set_file_dest_for_dlog(int, const char *, STS &sts );

    void EAL_get_type_for_dlog(int, char *&, STS &sts );

    void EAL_set_type_for_dlog(int, const char *, STS &sts );

    void EAL_set_function_failcount ( const char *, STS &sts );

    void EAL_get_function_failcount ( char *&, STS &sts );// Original returns const char *

    void EAL_set_scan_failcount ( const char *, STS &sts );

    void EAL_get_scan_failcount ( char *&, STS &sts );// Original returns const char *

    void EAL_set_before_failcount ( const char *, STS &sts );

    void EAL_get_before_failcount ( char *&, STS &sts );// Original returns const char *

    void EAL_set_after_failcount ( const char *, STS &sts );

    void EAL_get_after_failcount ( char *&, STS &sts );// Original returns const char *

    void EAL_set_default_datalog ( int, int, STS &sts );

    void EAL_get_default_datalog ( int &, STS &sts );// Original returns int

    void EAL_get_default_datalog_before( int &, STS &sts );// Original returns int

    void EAL_set_datalog_string ( int dlog_row, int dlog_col, const char *dlog_string, STS &sts );

    void EAL_get_datalog_string ( char *&, int dlog_row, int dlog_col, int displayMode, STS &sts );// Original returns const char *

    void EAL_get_num_datalogs( int &, STS &sts );// Original returns int

    void EAL_get_num_dlog_format ( int &,STS &sts);// Original returns int

    void EAL_get_dlog_format( char *&, int number, STS &sts );// Original returns const char *

    void EAL_get_num_dlog_attributes ( int &num_attributes, int column, STS &sts );

    void EAL_get_dlog_attribute_string ( char *&attr_string, int column, int attribute, STS & );

    void EAL_set_dlog_attribute ( int column, int attribute, bool value, STS & );

// Setup Menu: External Interface Setup
    void EAL_delete_EIM (  char *,  char *, STS &sts );

    void EAL_get_num_EIM_methods( int &, STS &sts );// Original returns int
    
    void EAL_delete_EIM_object(char *, STS &sts);

    void EAL_get_EIM_method( char *&, int number, STS &sts );  // for selection box of all methods, Original returns const char *  

    void EAL_get_num_EIM_objects( int &, STS &sts );// Original returns int

    void EAL_get_EIM_object( char *&, int number, STS &sts );  // for selection box of all objects, Original returns const char *

    void EAL_get_num_current_EIM_methods( int &, char *, STS &sts );// Original returns int

    void EAL_get_EIM_selected( char *&, char *, int number, STS &sts );  // for selection box of all objects, Original returns const char * 

    void EAL_insert_EIM ( char *, char *, STS &sts );

    void EAL_set_EIM_current_object ( const char *, STS &sts);
 
    void EAL_get_EIM_current_object(char *&, STS &sts);

    void EAL_get_EIM_current_methods(char ** , int , STS &sts);
        
    void EAL_examine_EIM ( const char *, STS &sts );//Not implemented...

    void EAL_load_EIM( STS &sts );//Not implemented...

    void EAL_save_EIM( STS &sts );//Not implemented...

    //Setup Menu: Summary
    void EAL_get_summary( boolean &, EVX_SUMMARY_TYPE, STS &sts );  //Original returns boolean

    void EAL_set_summary( EVX_SUMMARY_TYPE, boolean, STS &sts );

    void EAL_set_summary_type( EVX_SUMMARY_QA_PROD, STS &sts );

    void EAL_output_partial_summary(STS &sts);

    void EAL_output_final_summary(STS &sts);

    void EAL_clear_partial_summary(STS &sts);

    void EAL_clear_final_summary(STS &sts);

    void EAL_setLotTypeSummary( EVX_LOT_TYPE_SUMMARY, STS& sts );
    void EAL_getLotTypeSummary( EVX_LOT_TYPE_SUMMARY&, STS& sts );

    //Setup Menu: TestID
    void EAL_get_testID(char *&, EVX_TESTID_TYPE, STS &sts);  // Original returns const char *

    void EAL_set_testID(EVX_TESTID_TYPE, const char *, STS &sts);

    void EAL_get_testID_int(int &, EVX_TESTID_INT_TYPE, STS &sts);  // Original returns int

    void EAL_set_testID_int(EVX_TESTID_INT_TYPE, int, STS &sts);

    void EAL_format_next_major_ID_default(char *buffer, int buffer_len, STS &sts);

    void EAL_get_major_ID_type(EVX_TESTID_DATATYPE &, STS &sts);  //Original returns EVX_TESTID_DATATYPE

    void EAL_get_minor_ID_type(EVX_TESTID_DATATYPE &, STS &sts);  //Original returns EVX_TESTID_DATATYPE

    void EAL_get_testID_mode(EVX_TESTID_INTEGERMODE &, STS &sts);  //Original returns EVX_TESTID_INTEGERMODE

    void EAL_set_testID_mode(EVX_TESTID_INTEGERMODE, STS &sts);

    //Setup Menu: Operator Variables
    // insert a row before opvar "name" or row rowID.
    void EAL_insert_OpVar(const char *name, STS &sts);
    void EAL_insert_OpVar_int(int rowID, STS &sts);

    // remove opvar "name" or opvar at row rowID.
    void EAL_delete_OpVar(const char *name, STS &sts);
    void EAL_delete_OpVar_int(int rowID, STS &sts);

    // returns the last opvar row index, keeping in mind
    //  that it may not be the number of opvars, since
    //  there can be empty rows.
    void EAL_num_OpVar(int &, STS &sts);  // Original returns int

    // returns a pointer to a filled OpVarStruct for 
    //  opvar "name" or opvar at row rowID. If not
    //  found, it should pass back an empty structure.
    void EAL_get_OpVar_Name(OpVarStruct *&, const char *name, STS &sts);  //Original returns OpVarStruct *
    void EAL_get_OpVar_Row(OpVarStruct *&, int rowID, STS &sts);  //Original returns OpVarStruct *

    // sets the contents of opvar "name" or opvar at row rowID
    //  It is unknown if the name form should need to pass the name,
    //  since it is encoded in the structure. If the name doesn't
    //  exist, it should get created, either inster @ rowID, or at
    //  the bottom ?
    void EAL_set_OpVar_Name(const char *name, OpVarStruct *ov_struct, STS &sts);
    void EAL_set_OpVar_Row(int rowID, OpVarStruct *ov_struct, STS &sts);

    // gets the entire list of opvars, if there are none, should
    //  pass back 1 empty structure, ideally.
    void EAL_get_OpVar_list(OpVarStruct *&, int &length, STS &sts) ;  //Original returns OpVarStruct *

    // sets the entire list of opvars, dont pass a NULL, please.
    void EAL_set_OpVar_list( OpVarStruct *ovlist, int length, STS &sts);

    void EAL_SetFaultCheck(boolean state, STS &sts);
    void EAL_GetFaultCheck(boolean &state, STS &sts);
    void EAL_KillEngineerModeTools(STS &sts);

    void EAL_getPluginList(std::vector<std::string> &pluginList, STS &sts);

    void EAL_setQAMode(EVX_QA_MODE  mode, STS &sts);
    void EAL_getQAMode(EVX_QA_MODE &mode, STS &sts);
    
    void EAL_setQARetestCount(LWORD retest_count, STS &sts);
    void EAL_getQARetestCount(LWORD &retest_count, STS &sts); 
    
    void EAL_setSamplingEnable(BOOL  enable, STS &sts);
    void EAL_getSamplingEnable(BOOL &enable, STS &sts);
    
    void EAL_setSamplingEnable(int test_number, BOOL  enable, int start_after, int interval, STS &sts);
    void EAL_getSamplingEnable(int test_number, BOOL &enable, STS &sts);
    
    void EAL_getSamplingStartAfter(int test_number, int &start_after, STS &sts);
    void EAL_getSamplingInterval(int test_number, int &interval, STS &sts);
    
    void EAL_setSkippingEnable(BOOL  enable, STS &sts);
    void EAL_getSkippingEnable(BOOL &enable, STS &sts);

    void EAL_setSkipping(int test_number, BOOL  enable, STS &sts);
    void EAL_getSkipping(int test_number, BOOL &enable, STS &sts);
    
    void EAL_getTestNumbers(std::vector<int> &numbers, STS &sts);

    void EAL_getProtectedProgram(BOOL &val, STS &sts);

        // ******************************************************************************
        //EIM support for Site information
        // ******************************************************************************

        void EAL_StartOfWafer(const char * wafer_id, STS &sts);

        void EAL_EndOfWafer(STS &sts);

        void EAL_SetSelectedSites(int array_size, int *site_array, STS &sts);

        void EAL_SetLoadedSites(int array_size, int *site_array, STS &sts);

        void EAL_GetNumberOfSelectedSites(int &numSites, STS &sts);

        void EAL_GetNumberOfLoadedSites(int &numSites, STS &sts);

        void EAL_GetSelectedSites(int array_size, int site_array[], STS &sts);

        void EAL_GetLoadedSites(int array_size, int site_array[], STS &sts);

        void EAL_GetNumberOfLoadedSitesModule(int &numSites, STS &sts);

        void EAL_GetLoadedSitesModule(int array_size, int site_array[], STS &sts);

        void EAL_SetWaferCoords(int array_size, int site_array[], int x_coord_array[], int y_coord_array[], STS &sts);

        void EAL_GetWaferCoords(int array_size, int site_array[], int x_coord_array[], int y_coord_array[], STS &sts);


        // =================================================================================
        // =                                                                               =
        // =                            Tool Menu Operations                               =
        // =                                                                               =
        // =================================================================================

        void EAL_spawn_tool ( EVX_Tool tool, long windowID, const char *toolname, const char *display_name, const char *object_name, STS &sts);

        void EAL_spawn_tool ( EVX_Tool tool, long windowID, const char *toolname = NULL, const char *display_name = NULL, char *object_name = NULL)
        { STS sts(STS_DIE); EAL_spawn_tool(tool, windowID, toolname, display_name, object_name, sts); }
        

        // Items not included:
        //
        //   Test Options
        //   Output
        //   Test ID


        // Here is the description for EAL_error_handler

        // Usage notes from tr_err_msg.h

        // Return value:
//   This routine returns 2,1,0 and -1 according to difference
//   situation.  When an unknown severity, unknown error type,
//   unknown error string passes in or can't find tr_err_msg.txt,
//   a error message will be displayed and the reponse button
//   is changed to continue button. software will return -1 after 
//   the user pushes the continue button.  It returns 2 when
//   the severity is ERR_NO_LOG,ERR_ADVISORY,ERR_CONTINUE or ERR_YES_NO and 
//   the user's level is higher than the setup level value in tr_err_msg.txt.
//   Usually, this routine returns 1 or 0 according to different
//   severity and different buttons the user pushes.
// Severity:
//   Following are the list of response types according to the different 
//   severity setup.
 
//   EVX_NO_LOG --------- Will be displayed in the message area, but not logged
//                        to the errorlog.txt file. It has an advisory display
//                        and always return 1.
 
//   EVX_ADVISORY ------- Will be displayed in the message area and logged to the
//                        errorlog.txt file. It has an advisory display and 
//                        always return 1.
         
//   EVX_EVERROR -------- Will be displayed in the status area,message area,logged
//                        to errorlog.txt file. It has an error display with
//                        red color. There is only one "continue" button,
//                        It returns 1 after the user pushes the continue button.
 
//   EVX_CONTINUE ------- Will be displayed in the status area,message area,logged
//                        to errorlog.txt file and wait for the user pushing the
//                        continue button, then return 1. It has a warning display.
 
//   EVX_YES_NO --------- Will be displayed in the status area,message area,logged
//                        to errorlog.txt file and wait for the user pushing the
//                        YES or No button, then return 1 or 0 accordingly. It can
//                        also return a 2 under special circumstances.
//                        It has a warning display. 
 
//   EVX_SEVERE --------- Will be displayed in the status area,message area,logged
//                        to errorlog.txt file and wait for the user pushing the
//                        RESET or CONTINUE button, then return 1 when CONTINUE
//                        is chosen. RESET will cause a logjump to the program
//                        reset point and never return. It has a severe display.
 
//   EVX_XSEVERE -------- Will be displayed in the status area,message area,logged
//                        to errorlog.txt file and wait for the user pushing the
//                        RESET button, then call a longjump to the program reset 
//                        point and never return. It has a severe display.
 
//   EVX_FATAL ---------- Will be displayed in the status area,message area,logged
//                        to errorlog.txt file and wait for the user pushing the
//                        ACK button, then call tr_cleanup(). it has a fatal
//                        display. 
 
//   All severities except NO_LOG and ADVISORY also have an ABORT button, when
//   the user pushes this button, his test program will call tr_cleanup() and
//   exit.

//   Please note that if the ErrorTool is not started when the XXX_error_handler()
//   call is made, the output will be directed to the nearest stderr, and input
//   will be accepted from the nearest stdin.
	
        void EAL_addClient( char*       the_client,
                            EV_IO_TYPE  the_io_type,
                            STS&        sts );
        void EAL_delClient( char*       the_client,
                            EV_IO_TYPE  the_io_type,
                            STS&        sts );

        void EAL_prepend_LTXPATH( char* the_path,
                                  STS&  sts );

        // This call is to add Synchro capability to execute flows:

	void EAL_execute_flow(evo_flow_entry_point entry_point, STS& sts);

        void EAL_execute_flow_with_reset(evo_flow_entry_point entry_point, STS& sts);

        // This call is to execute flows with dlog/binning support. 
	void EAL_execute_test_flow(evo_flow_entry_point entry_point, STS& sts);

        void EAL_SetForcePatternReload( boolean the_new_value,
                                        boolean the_flow_level_scope,
                                        STS&    sts                  );
        void EAL_GetForcePatternReload( EVP_OverrideMode& the_result,
                                        boolean           the_flow_level_scope,
                                        STS&              sts                  );

        void EAL_SetSkipPatternLoad( boolean the_new_value,
                                     STS&    sts );
        void EAL_GetSkipPatternLoad( boolean& the_result,
                                     STS&     sts );

        void EAL_objman_abort(int obj_action, STS& sts);

        int  EAL_getMainBackgroundResults( STS& sts );
        void EAL_enableMainBackgroundResults( STS& sts );
        void EAL_disableMainBackgroundResults( STS& sts );

        int EAL_isLogDefined( const char* the_name, STS& sts );
        int EAL_LogNumColumns( const char* the_name, STS& sts );
        int EAL_LogNumRows( const char* the_name, int the_col, STS& sts );
      
        int EAL_LogGetIntData( const char* the_name, int  the_col, int the_row,
                               int         the_site, STS& sts );
        double EAL_LogGetDoubleData( const char* the_name, int  the_col, int the_row,
                                     int         the_site, STS& sts );
        int EAL_LogGetStringData( const char* the_name, int    the_col, int the_row,
                                  int         the_site, char*& the_data, STS& sts );

        int EAL_LogGetData( const char* the_name, int the_col, int the_storage[],
                            int         the_storage_size, int the_site, STS& sts );
        int EAL_LogGetData( const char* the_name, int the_col, double the_storage[],
                            int         the_storage_size, int the_site, STS& sts );
        int EAL_LogGetData( const char* the_name, int the_col, char* the_storage[],
                            int         the_storage_size, int the_site, STS& sts );

        int EAL_LogSetData( const char* the_name, int the_col, int the_row,
			  int the_data, int the_site, STS& sts );
      int EAL_LogSetData( const char* the_name, int the_col, int the_row,
			  double the_data, int the_site, STS& sts );
      int EAL_LogSetData( const char* the_name, int the_col, int the_row,
			  char* the_data, int the_site, STS& sts );

      int EAL_LogResetData( const char* the_name, STS& sts );

      // Generic call to get int value stored in server
        void EAL_get_int_data (int data_id, int &result , STS &sts);
        
        
      void EAL_convert_to_autobase (EVX_CONVERT_USER_MODE convert_user_mode,
				    STS &sts);

        void EAL_program_validate (EVC_ProgramValidation validate,
                                   EVC_HeaderType header_type,
                                   EVC_AbortMode abort_mode,
                                   STS & sts);
      void EAL_program_validate (EVC_ProgramValidation validate = EVC_ALL_VALIDATION,
				 EVC_HeaderType header_type = EVC_HEADER_OFF,
				 EVC_AbortMode abort_mode = EVC_ABORT_ON_ERROR)
        { STS sts(STS_DIE); EAL_program_validate(validate, header_type, abort_mode); }

    // Add robot support.
    void EAL_SetCuriEquipList( const std::vector<std::string> &equipList, STS &sts);
    void EAL_GetNumberOfRobots(int &num_robots, STS &sts);
    void EAL_GetRobotNames(std::vector<std::string> &robotList, STS &sts);
    void EAL_GetRobotName(int index, std::string &robotName, STS &sts); 
    void EAL_DeleteCuriEquip(const std::string &equipObjectName, const std::string &equipName, STS &sts); 
    void EAL_InsertCuriEquip(const std::string &equipObjectName, const std::string &equipName, STS &sts); 
    void EAL_DeleteRobotOptions(const std::string &equipObjectName, const std::vector<std::string> &optionNames, STS &sts); 
    void EAL_SetRobotOptions(const std::string &equipObjectName, const std::vector<std::string> &optionNames, const std::vector<std::string> &optionValues, STS &sts); 
    void EAL_GetRobotEquipFromObject(const std::string &equipObjectName, std::string &robotName, STS &sts); 
    void EAL_GetRobotOptionsFromObject(const std::string &equipObjectName, std::vector<std::string> &optionNames, std::vector<std::string> &optionValues, STS &sts); 
    void EAL_SetActiveExtInterfaceObject(const std::string &equipObjectName, STS &sts);
    void EAL_GetActiveExtInterfaceObject(std::string &equipObjectName, STS &sts);
    void EAL_DeleteEquipObject(const std::string &equipObjectName, STS &sts);	
    void EAL_InsertEquipObject(const std::string &equipObjectName, STS &sts);	
    void EAL_GetNumExtInterfaceObjects(int &num_objects, STS &sts);
    void EAL_GetExtInterfaceName(int number, std::string &objectName, STS &sts);
    void EAL_GetExtInterfaceNames(std::vector<std::string> &objectList, STS &sts);

    // WCR APIs
    void EAL_setWaferInformation(EVX_WAFER_UNIT unit, double wafer_size, double die_height, double die_width, double flat, unsigned int num_die, STS &sts);
    void EAL_setSubstrateInformation(const std::string substrate_type, EVX_SUBSTRATE_UNIT unit, double wafer_size, double die_height, double die_width,
                                       unsigned num_x_die, unsigned num_y_die, double flat, unsigned num_die, EVX_SUBSTRATE_ORIGIN origin, STS &sts);
    void EAL_setWaferCenterDie(int x, int y, STS &sts); 
    void EAL_setWaferCoordDirection(bool left, bool up, STS &sts);  // true is going left or up.
    void EAL_setWaferFirstDie(int x, int y, STS &sts);
    void EAL_setWaferReferenceDie(int x, int y, STS &sts); 

    // multisite expression
    void EAL_set_expression( boolean &status, const std::string &exprName, const std::vector<std::string> &exprValues, STS &sts );


};//class EAL_CLIENT_HXX

#endif





