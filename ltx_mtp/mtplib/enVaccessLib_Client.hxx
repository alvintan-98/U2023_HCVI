//////////////////////////////////////////////////////////////////////
//             Copyright 1998, LTX Corporation, Westwood, MA
//
// Author: Shah Alam
// envAccessLib_Client.hxx 
//
//      This is the header file for the Envision Access Library.
//	The function prototypes has been modifed to be extern.
//	The signatures has been modified to match with the eal_client.hxx
//	
//////////////////////////////////////////////////////////////////////

// TODO: These functions are all implemented in the utlrt process source directory
// TODO: Do not call these from outside utlrt. In fact, don't add any new calls to
// TODO: these functions at all. They should only be called from the EVXA server
// TODO: or the Uxi server implementations.



// *********************************************************************************
// *  Confidential and Proprietary.  Copyright (C) 1998 by LTX, San Jose, CA.      *
// *  Unpublished - All Rights Reserved Under Copyright Laws Of The United States. *
// *                        All Rights Reserved.                                   *
// *                                                                               *
// *  LTX reserves all rights, title and interest with respect to copying,         *
// *  modification or the distribution of such software programs and associated    *
// *  documentation.                                                               *
// *                                                                               *
// *  Module:   enVaccessLib_Client.hxx                                            *
// *                                                                               *
// *  Created:  03/30/98 for enVision OS                                           *
// *                                                                               *
// *  Purpose:  This file contains the enVision Access Library prototypes for the  *
// *            RPC server and Client application.                                 *
// *                                                                               *
// *  History:  Rev   Date      Intls  Comments                                    *
// *            ----  --------  -----  ------------------------------------------- *
// *            R6.0  03/30/98  CEA    LTXtr14394 - Create an API with Operator    *
// *                                   Tool functionality to work with enVision    *
// *                                   and to support devolopment of enVision++ OS.*
// *                                                                               *
// *            R10   04/03/98  CEA    LTXsj20300 - Moved to R10.0.X baseline      *
// *                                   for EVX development.                        *
// *                                                                               *
// *            R10   04/20/98  CEA    Moved all typedefs to EVX_Types.hxx. Added   *
// *                                   datalog and breakpoint option prototypes.   *
// *                                   Added const char * to interface on:         *
// *                                   EAL_get_num_current_EIM_methods() and       *
// *                                   EAL_get_EIM_selected()                      *
// *                                                                               *
// *            R10   04/23/98  CEA    Added EAL_spawn_tool().                     *
// *                                                                               *
// *            R10   12/18/00  stp    Added EAL_get/set_sample_freq_for_dlog()    *
// *                                   Added EAL_get/set_testid_filter()           *
// *                                   Added EAL_get/set_dlg_file_frequency()      *
// *                                                                               *
// *********************************************************************************

#ifndef ENV_ACCESS_LIB_HXX
#define ENV_ACCESS_LIB_HXX

#include <sys/types.h>
#include "mtp_boolean.h"
#include "include/sts.hxx"
#include "evxa/EVX_Types.hxx"
#include "ev_ExprDisplayMode.hxx"
#include "evx_flow_entry_point.h"
#include "evx_typedefs.hxx"
#include "evxLDLibPath.hxx"
#include <vector>
#include <string>
#include <list>
#include <optional>
#include <string_view>

// =================================================================================
// =                                                                               =
// =                            Error Handler Operations                           =
// =                                                                               =
// =================================================================================

extern int EAL_error_handler ( EVX_ERROR_LEVEL level,  // see levels above
                        const char *filename,   // __FILE__ file where the error occurs
                        int line_number,        // __LINE__ line of error
                        const char *error_string1,  // informative error string 1
                        const char *error_string2 );// informative error string 2


// =================================================================================
// =                                                                               =
// =                            Command Operations                                 =
// =                                                                               =
// =================================================================================

extern void EAL_test(bool instanceExecution);

extern void EAL_retest(bool instanceExecution, STS&);

extern void EAL_pause(STS &);

extern void EAL_resume(STS &);

extern void EAL_check_pause(BOOL &, STS &);

extern void EAL_reset(STS&);

extern void EAL_check_reset(BOOL&, STS&);

extern void EAL_execute_flow (evo_flow_entry_point, bool instanceExecution, STS&);

extern void EAL_execute_flow_with_reset (evo_flow_entry_point, STS&);

extern std::optional<std::string_view> EAL_execute_test_flow (evo_flow_entry_point, bool instanceExecution, STS&);

//Command Area: Break, Trace, Datalog, and Override Options...
extern void EAL_set_break ( EVX_Filter );

extern void EAL_set_trace ( EVX_Filter );

extern void EAL_set_datalog ( EVX_Filter );
extern void EAL_set_override ( EVX_Filter );

extern EVX_Filter EAL_get_break ();

extern EVX_Filter EAL_get_trace ();

extern EVX_Filter EAL_get_datalog ();

extern EVX_Filter EAL_get_override ();

extern void EAL_getBreakpointList( EVX_BREAKPOINT_LIST &blist );
extern void EAL_getBreakpointStatus( const char *name, BOOL &selected );
extern void EAL_setBreakpointStatus( const char *name, BOOL selected );
extern void EAL_getBreakpointState(std::string &state);


// =================================================================================
// =                                                                               =
// =                             Tester Operations                                 =
// =                                                                               =
// =================================================================================

extern void EAL_recalibrate_tester( STS &sts   );

extern void EAL_reset_digital_system(unsigned int);

// =================================================================================
// =                                                                               =
// =                            File Menu Operations                               =
// =                                                                               =
// =================================================================================

extern void EAL_load_filename(char *);
extern void EAL_load_filename( char*, int );

extern void EAL_save_as_filename(char *, char *, int default_translator_to_EVA = 1);

// 1st arg is filename, 2nd arg is backup state
extern void EAL_save_filename(char *, int default_to_backup = 1); 

extern void EAL_overlay_filename(char *);
extern void EAL_overlay_filename( char*, int );
extern void EAL_overlay_filename( char*, int, int, int );

extern void EAL_release_resources();

extern void EAL_delete_release_cache_file(char *);

extern void EAL_terminate_processes(pid_t, pid_t);

extern void EAL_terminate_power_processes(pid_t, pid_t, int default_to_SIGQUIT = 1);

// =================================================================================
// =                                                                               =
// =                            Edit Menu Operations                               =
// =                                                                               =
// =================================================================================

// Expression APIs
extern boolean EAL_set_expression( const char *expr_name, const char *expr_value, STS &sts  );

extern boolean EAL_get_expression( const char *expr_name, ev_ExprDisplayMode display_mode, const char *&expr_value, STS &sts  );

// Edit Menu: Comments
extern const char *EAL_get_comments ( EVX_COMMENT_TYPE, STS &sts  );

extern void EAL_set_comments ( EVX_COMMENT_TYPE, const char *, STS &sts  );

// Edit Menu: Counters
extern int EAL_get_number_counters( STS &sts  );

extern int EAL_get_counter_value ( int counter_number, STS &sts  );

extern void EAL_set_counter_value ( int counter_number, int counter_value, STS &sts  );

extern void EAL_reset_all_counters( STS &sts  );

// Edit Menu: Lot Information
extern const char *EAL_get_lot_information ( EVX_LOTINFO_TYPE, STS &sts   );

extern void EAL_set_lot_information ( EVX_LOTINFO_TYPE, const char *, STS &sts  );

extern void EAL_reset_all_lot_information(); //Not implemented at this time...

extern void EAL_SetLotRetest ( bool, const std::vector<int> &, STS &sts );

extern void EAL_GetLotRetest ( bool &, std::vector<int> &, STS &sts );

extern void EAL_SetLotRetest ( bool, const std::vector<std::string> &, STS &sts );

extern void EAL_GetLotRetest ( bool &, std::vector<std::string> &, STS &sts );

extern void EAL_StartOfLot(const char *lot_id, bool instanceExecution, STS &sts );

extern void EAL_EndOfLot(boolean do_final_summary, bool instanceExecution, STS &sts );

// Edit Menu: Performance
extern void EAL_set_performance_state ( EVX_PERFORMANCE_STATE, int, STS &sts  );

extern int EAL_get_performance_state ( EVX_PERFORMANCE_STATE , STS &sts  );

extern const char *EAL_get_performance_string ( EVX_PERFORMANCE_TYPE, STS &sts  );

extern void EAL_update_performance(); //Not implemented at this time...

// Edit Menu: Performance: Profiler
extern void EAL_profiler_start( int do_tc, int do_tpa, STS &sts  );

extern void EAL_profiler_stop( STS &sts  );

extern void EAL_profiler_transfer ( const char *profile_name, STS &sts  );

extern void EAL_profiler_reset( STS &sts  );

extern int EAL_get_profiler_TPA_state( STS &sts  );

extern int EAL_get_profiler_TC_state( STS &sts  );

extern EVX_PROFILER_MODE EAL_get_profiler_mode( STS &sts  );

extern const char *EAL_get_profiler_name( STS &sts  );
extern const char *EAL_get_profiler_path( STS &sts  );

extern void EAL_set_TPA_TC( int tpa, int tc, STS &sts  );

extern void EAL_set_profiler_name( const char *profiler_name, STS &sts  );
extern void EAL_set_profiler_path( const char *profiler_path, STS &sts  );

extern void EAL_set_profiler_mode( EVX_PROFILER_MODE profiler_mode, STS &sts  );

extern boolean EAL_get_profiler_level( STS &sts  );
extern boolean EAL_get_profiler_makecsv( STS &sts  );
extern boolean EAL_get_profiler_wfc( STS &sts  );
extern boolean EAL_get_profiler_html( STS &sts  );
extern unsigned int EAL_get_profiler_presentation ( STS &sts);
extern void EAL_set_profiler_level( boolean the_value, STS &sts  );
extern void EAL_set_profiler_makecsv( boolean the_value, STS &sts  );
extern void EAL_set_profiler_wfc( boolean the_value, STS &sts  );
extern void EAL_set_profiler_html( boolean the_value, STS &sts  );
extern void EAL_set_profiler_presentation (unsigned int the_value, STS &sts);

extern bool EAL_get_profiler_enable_stats( STS &sts  );
extern void EAL_set_profiler_enable_stats( bool value, STS &sts  );
extern int EAL_get_profiler_sample_size( STS &sts  );
extern void EAL_set_profiler_sample_size( int value, STS &sts  );

extern void EAL_set_ShowAllExecTime( bool the_value, STS &sts );
extern bool EAL_get_ShowAllExecTime( STS& sts );

// BSB 150549 11-20-2013 TransientDetect support
extern void EAL_set_TransientDetect( const char *paramName, bool value, STS &sts );
extern bool EAL_get_TransientDetect( const char *paramName, STS& sts );

extern const envDbgData& EAL_ENVDebugOption( int the_nums, const char* the_option[],
                                             bool the_syntax , STS& sts );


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
extern int EAL_get_num_active_objects ( EVX_ACTIVEOBJECT_TYPE, STS &sts  );

extern const char *EAL_return_active_objects ( EVX_ACTIVEOBJECT_TYPE, int, STS &sts  );

extern const char *EAL_get_active_object ( EVX_ACTIVEOBJECT_TYPE, STS &sts  );

extern void EAL_set_active_object ( EVX_ACTIVEOBJECT_TYPE, const char*, STS &sts   );

// Setup Menu: Datalog Setup
extern void EAL_set_sample_freq ( const char *, STS &sts  );

extern const char *EAL_get_sample_freq ( STS &sts );

extern void EAL_set_sample_freq_for_dlog (int, const char *, STS &sts  );

extern const char *EAL_get_sample_freq_for_dlog (int, STS &sts );

extern void EAL_set_testid_filter (int, const char *, STS &sts  );

extern const char *EAL_get_testid_filter (int, int, STS &sts );

extern void EAL_set_dlg_file_frequency (int, const char *, STS &sts  );

extern const char *EAL_get_dlg_file_frequency (int, int, STS &sts );

extern void EAL_set_dlg_file_destination (int, const char *, STS &sts  );

extern const char *EAL_get_dlg_file_destination (int, int, STS &sts );

extern void EAL_set_function_failcount ( const char *, STS &sts  );

extern const char *EAL_get_function_failcount ( STS &sts );

extern void EAL_set_scan_failcount ( const char *, STS &sts  );

extern const char *EAL_get_scan_failcount ( STS &sts );

extern void EAL_set_before_failcount ( const char *, STS &sts  );

extern const char *EAL_get_before_failcount ( STS &sts );

extern void EAL_set_after_failcount ( const char *, STS &sts  );

extern const char *EAL_get_after_failcount ( STS &sts );

extern void EAL_set_default_datalog ( int, int, STS &sts  );

extern int EAL_get_default_datalog ( STS &sts );

extern int EAL_get_default_datalog_before( STS &sts );

extern void EAL_set_datalog_string ( int row, int col, const char*, STS &sts  );

extern const char *EAL_get_datalog_string ( int row, int col, int displayMode, STS &sts  );

extern int EAL_get_num_datalogs( STS &sts );

extern int EAL_get_num_dlog_format ( STS &sts );

extern const char *EAL_get_dlog_format( int number, STS &sts  );

extern int EAL_get_num_dlog_attributes ( int column, STS & );

extern const char *EAL_get_dlog_attribute_string ( int column, int attribute, STS & );

extern void EAL_set_dlog_attribute ( int column, int attribute, bool value, STS & );

extern void EAL_set_dlg_type (int, const char *, STS &sts);

extern const char *EAL_get_dlg_type (int, STS &sts);

// Setup Menu: External Interface Setup
extern void EAL_delete_EIM ( const char *, const char *, STS &sts  );

extern int EAL_get_num_EIM_methods( STS &sts  );

extern const char *EAL_get_EIM_method( int number, STS &sts  );  // for selection box of all methods to choose from

extern int EAL_get_num_EIM_objects( STS &sts  );

extern void EAL_delete_EIM_object( const char *current_EIM_object_name, STS &sts );

extern const char *EAL_get_EIM_object( int number, STS &sts  );  // for selection box of all objects to choose from

extern int EAL_get_num_current_EIM_methods( const char *, STS &sts  );

extern const char *EAL_get_EIM_selected( const char *, int number, STS &sts  );  // for selection box of all objects to choose from

extern void EAL_insert_EIM ( const char *, const char *, STS &sts );

extern void EAL_set_EIM_current_object ( const char *current_EIM_object_name, STS &sts );

extern const char * EAL_get_EIM_current_object(STS &sts );

extern void EAL_get_EIM_current_methods(char ** method_names, STS &sts );
        
// The following EIM functions are not implemented.
extern void EAL_examine_EIM ( const char *, STS &sts  );//Not implemented...

extern void EAL_load_EIM( STS &sts  );//Not implemented...

extern void EAL_save_EIM( STS &sts  );//Not implemented...


//Site Information for EIMs
extern void EAL_StartOfWafer(const char *wafer_id, bool instanceExecution, STS &sts );

extern void EAL_EndOfWafer(bool instanceExecution, STS &sts );

extern void EAL_SetSelectedSites(const int array_size, const int site_array[], STS &sts );

extern void EAL_SetLoadedSites(const int array_size, const int site_array[], STS &sts );

extern int EAL_GetNumberOfSelectedSites(STS &sts );

extern void EAL_GetSelectedSites(const int array_size, int * site_array, STS &sts );

extern int EAL_GetNumberOfLoadedSites(STS &sts );

extern void EAL_GetLoadedSites(const int array_size, int * site_array, STS &sts );

extern int EAL_GetNumberOfSelectedSitesModule(STS &sts );

extern void EAL_GetSelectedSitesModule(const int array_size, int * site_array, STS &sts );

extern int EAL_GetNumberOfLoadedSitesModule(STS &sts );

extern void EAL_GetLoadedSitesModule(const int array_size, int * site_array, STS &sts );

extern void EAL_SetWaferCoords(const int array_size, const int site_array[], const int x_coord_array[], const int y_coord_array[], STS &sts );

extern void EAL_GetWaferCoords(const int array_size, int *site_array, int *x_coord_array, int *y_coord_array, STS &sts);

//Setup Menu: Summary
extern boolean EAL_get_summary( EVX_SUMMARY_TYPE, STS &sts  );

extern void EAL_set_summary( EVX_SUMMARY_TYPE, boolean, STS &sts  );

extern void EAL_set_summary_type( EVX_SUMMARY_QA_PROD, STS &sts );

extern void EAL_output_partial_summary(STS &sts );

extern void EAL_output_final_summary(bool instanceExecution, STS &sts );

extern void EAL_clear_partial_summary(STS &sts );

extern void EAL_clear_final_summary(STS &sts );
extern void EAL_setLotTypeSummary( EVX_LOT_TYPE_SUMMARY, STS& sts );
extern EVX_LOT_TYPE_SUMMARY EAL_getLotTypeSummary( STS& sts );

//Setup Menu: TestID
extern const char *EAL_get_testID(EVX_TESTID_TYPE, STS &sts );

extern void EAL_set_testID(EVX_TESTID_TYPE, const char *, STS &sts );

extern int EAL_get_testID_int(EVX_TESTID_INT_TYPE, STS &sts );

extern void EAL_set_testID_int(EVX_TESTID_INT_TYPE, int, STS &sts );

extern void EAL_format_next_major_ID_default(char *, int, STS &sts );

extern EVX_TESTID_DATATYPE EAL_get_major_ID_type(STS &sts );

extern EVX_TESTID_DATATYPE EAL_get_minor_ID_type(STS &sts );

extern EVX_TESTID_INTEGERMODE EAL_get_testID_mode(STS &sts );

extern void EAL_set_testID_mode(EVX_TESTID_INTEGERMODE, STS &sts );

extern void EAL_SetFaultCheck(boolean, STS &sts );

extern boolean EAL_GetFaultCheck(STS &sts );

extern void EAL_Kill_Engineer_Mode_Tools(STS &sts );

//Setup Menu: Operator Variables
// insert a row before opvar "name" or row rowID.
extern void EAL_insert_OpVar(const char *name, STS &sts );
extern void EAL_insert_OpVar_int(int rowID, STS &sts );

// remove opvar "name" or opvar at row rowID.
extern void EAL_delete_OpVar(const char *name, STS &sts );
extern void EAL_delete_OpVar_int(int rowID, STS &sts );

// returns the last opvar row index, keeping in mind
//  that it may not be the number of opvars, since
//  there can be empty rows.
extern int EAL_num_OpVar(STS &sts );

// free dynamically allocated memory in OpVarStruct
// Caller is still responsible for deleting the struct itself
extern void freeOpVarStruct(OpVarStruct& op_var);

// returns a pointer to a filled OpVarStruct for 
//  opvar "name" or opvar at row rowID. If not
//  found, it should pass back an empty structure.
extern OpVarStruct *EAL_get_OpVar_Name(const char *name, STS &sts );
extern OpVarStruct *EAL_get_OpVar_Row(int rowID, STS &sts );

// sets the contents of opvar "name" or opvar at row rowID
//  It is unknown if the name form should need to pass the name,
//  since it is encoded in the structure. If the name doesn't
//  exist, it should get created, either inster @ rowID, or at
//  the bottom ?
extern void EAL_set_OpVar_Name(char *name, OpVarStruct *ov, STS &sts );
extern void EAL_set_OpVar_Row(int rowID, OpVarStruct *ov, STS &sts );

// gets the entire list of opvars, if there are none, should
//  pass back 1 empty structure, ideally.
extern OpVarStruct *EAL_get_OpVar_list(int &length, STS &sts ) ;

// sets the entire list of opvars, dont pass a NULL, please.
extern void EAL_set_OpVar_list( OpVarStruct *ovlist, int length, STS &sts );

extern void EAL_getPluginList(std::vector<std::string> &pluginList, STS &sts);

extern void        EAL_setQAMode(EVX_QA_MODE mode, STS &sts);
extern EVX_QA_MODE EAL_getQAMode(STS &sts);

extern  void EAL_setQARetestCount(unsigned retest_count, STS &sts);
extern unsigned EAL_getQARetestCount(STS &sts); 
    
extern void        EAL_setSamplingEnable(bool mode, STS &sts);
extern bool        EAL_getSamplingEnable(STS &sts);

extern void        EAL_setSamplingEnable(int test_number, bool mode, int start_after, int interval, STS &sts);
extern bool        EAL_getSamplingEnable(int test_number, STS &sts);

extern int         EAL_getSamplingStartAfter(int test_number, STS &sts);
extern int         EAL_getSamplingInterval(int test_number, STS &sts);

extern void        EAL_setSkippingEnable(bool mode, STS &sts);
extern bool        EAL_getSkippingEnable(STS &sts);

extern void        EAL_setSkipping(int test_number, bool mode, STS &sts);
extern bool        EAL_getSkipping(int test_number, STS &sts);

extern void        EAL_getTestNumbers(std::vector<int> &testNumbers, STS &sts);

extern bool        EAL_getProtectedProgram(STS &sts);

// =================================================================================
// =                                                                               =
// =                            Tool Menu Operations                               =
// =                                                                               =
// =================================================================================

pid_t EAL_spawn_tool ( EVX_Tool tool, long int windowID,const char *toolname = NULL,const char *display_name = NULL,const char *object_name = NULL  );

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

extern void EAL_addClient( char* the_client, int the_iotype );
extern void EAL_delClient( char* the_client, int the_iotype );

// The path can be both relative or absolute.  However, if the path is relative,
// it will be relative to the path of startup of launcher.
extern void EAL_prepend_LTXPATH( char* the_path );

extern void EAL_SetForcePatternReload( boolean the_new_value,
                                       boolean the_flow_level_scope = TRUE );
extern EVP_OverrideMode EAL_GetForcePatternReload( boolean the_flow_level_scope = TRUE );

extern void EAL_SetSkipPatternLoad( boolean the_new_value );
extern boolean EAL_GetSkipPatternLoad( void );

extern void EAL_check_program_changed(BOOL&, STS&);


// Let clients delete save operations like om_helper does.
extern void EAL_objman_abort(BOOL &result, EVX_OBJMAN_ABORT_TYPE obj_action);

extern void EAL_get_bin_name(char *bin_name, int soft_bin_num, STS &);

extern void EAL_get_max_bin_objects(int&, STS&);

extern void EAL_get_bin_info(int array_size,char **bin_name,int *bin_count,int *hwbin, int *swbin, char **bin_type,STS &);

extern bool EAL_get_bin_counts(const char *bin_name, unsigned int site, 
                               unsigned int &count, unsigned int &totalCount, STS &);

extern void  EAL_verify_pattern(const char *pat_name, boolean enable_log,STS &sts );

extern void  EAL_verify_patterns(boolean enable_log ,STS &sts );

extern void  EAL_get_num_loaded_patterns(int &, STS &);

extern void  EAL_get_loaded_patterns(int num_loaded_pats, char **laoded_pats, STS &);

extern int  EAL_getMainBackgroundResults( STS& );
extern bool EAL_enableMainBackgroundResults( STS& );
extern bool EAL_disableMainBackgroundResults( STS& );

extern int EAL_isLogDefined( const char* the_name );
extern int EAL_LogNumColumns( const char* the_name );
extern int EAL_LogNumRows( const char* the_name, int the_col );
      
extern int EAL_LogGetIntData( const char* the_name, int  the_col, int the_row,
			      int         the_site );
extern double EAL_LogGetDoubleData( const char* the_name, int  the_col, int the_row,
				  int         the_site );
extern char* EAL_LogGetStringData( const char* the_name, int  the_col, int the_row,
				   int         the_site );

extern int EAL_LogGetData( const char* the_name, int the_col, int* the_storage,
			  int         the_storage_size, int the_site );
extern int EAL_LogGetData( const char* the_name, int the_col, double* the_storage,
			  int         the_storage_size, int the_site );
extern int EAL_LogGetData( const char* the_name, int the_col, const char* the_storage[],
			   int         the_storage_size, int the_site );

extern int EAL_LogSetData( const char* the_name, int the_col, int the_row,
			   int the_data, int the_site );
extern int EAL_LogSetData( const char* the_name, int the_col, int the_row,
			   double the_data, int the_site );
extern int EAL_LogSetData( const char* the_name, int the_col, int the_row,
			   char* the_data, int the_site );

extern void EAL_LogResetData( const char* the_name );

extern void EAL_get_int_data (int data_id, int &result, STS &sts);

extern void EAL_convert_to_autobase (EVX_CONVERT_USER_MODE convert_user_mode,
				     STS &sts );

extern void EAL_program_validate (EVC_ProgramValidation validate,
				  EVC_HeaderType header_type,
				  EVC_AbortMode abort_mode,
                                  STS& sts);
inline void EAL_program_validate (EVC_ProgramValidation validate = EVC_ALL_VALIDATION,
				  EVC_HeaderType header_type = EVC_HEADER_OFF,
				  EVC_AbortMode abort_mode = EVC_ABORT_ON_ERROR)
    { STS sts(STS_DIE); EAL_program_validate(validate, header_type, abort_mode, sts); }


/******************** ROBOT APIs  ****************************/
extern void EAL_SetCuriEquipList(std::vector<std::string> equipList, STS &sts);
extern void EAL_GetNumberOfRobots(int &num_robots, STS &sts);
extern void EAL_GetRobotNames(std::vector<std::string> &robotList, STS &sts);
extern void EAL_GetRobotName(int index, std::string &robotName, STS &sts);
extern void EAL_DeleteCuriEquip(const std::string equipObjectName, const std::string equipName, STS &sts);
extern void EAL_InsertCuriEquip(const std::string equipObjectName, const std::string equipName, STS &sts); 
extern void EAL_DeleteRobotOptions(const std::string equipObjectName, const std::vector<std::string> optionNames, STS &sts) ;
extern void EAL_SetRobotOptions(const std::string equipObjectName, const std::vector<std::string> optionNames, const std::vector<std::string> optionValues, STS &sts);
extern void EAL_GetRobotEquipFromObject(const std::string equipObjectName, std::string &robotName, STS &sts);
extern void EAL_GetRobotOptionsFromObject(const std::string equipObjectName, std::vector<std::string> &optionNames, std::vector<std::string> &optionValues, STS &sts);
extern void EAL_SetActiveExtInterfaceObject(const std::string equipObjectName, STS &sts);
extern void EAL_GetActiveExtInterfaceObject(std::string &equipObjectName, STS &sts);
extern void EAL_DeleteEquipObject(const std::string equipObjectName, STS &sts);
extern void EAL_InsertEquipObject(const std::string equipObjectName, STS &sts);
extern void EAL_GetNumExtInterfaceObjects(int &num_objects, STS &sts);
extern void EAL_GetExtInterfaceName(int number, std::string &objectName, STS &sts);
extern void EAL_GetExtInterfaceNames(std::vector<std::string> &objectList, STS &sts);

// WCR API's
extern void EAL_setWaferInformation(EVX_WAFER_UNIT unit, double wafer_size, double die_height, double die_width, double flat, unsigned int num_die, STS &sts);
extern void EAL_setSubstrateInformation(const std::string substrate_type, EVX_SUBSTRATE_UNIT unit, double wafer_size, double die_height, double die_width,
                                       unsigned num_x_die, unsigned num_y_die, double flat, unsigned num_die, EVX_SUBSTRATE_ORIGIN origin, STS &sts);
extern void EAL_setWaferCenterDie(int x, int y, STS &sts); 
extern void EAL_setWaferCoordDirection(bool left, bool up, STS &sts);  // true is going left or up.
extern void EAL_setWaferFirstDie(int x, int y, STS &sts);
extern void EAL_setWaferReferenceDie(int x, int y, STS &sts); 

// multisite set_expression
extern boolean EAL_set_expression( const std::string &exprName, const std::vector<std::string> &exprValues, STS &sts  );

#endif
