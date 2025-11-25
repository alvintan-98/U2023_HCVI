//////////////////////////////////////////////////////////////////////
//             Copyright 1998, LTX Corporation, Westwood, MA
//
// Author: Shah Alam
// eal_server.cxx 
//
//      This file contains  the server side of the RPC for the
//	Envision Access Library. The function rpc_handler_eal()
//	will get called from the application's (envif) server
//	loop. Depending on the command, the appropriate
//	handle_* function gets called. These handler functions
//	take care of the low level communication with the client and
//	finally call the actual implementaion of the Envision Access
//	Library declared in enVaccessLib_Client.hxx. The actual implementation
//	of the library must also be linked into the server
//	application (envif) in addition to what is described below.
//
//      Server Applications (envif) must include mtplib/eal_server.hxx
//      and must link in any one of the following:
//		/vobs/ltx_mtp/mtplib/sun/eal_server.o
//		/vobs/ltx_mtp/mtplib/envision/eal_server.o
//
//
//  Revision History
//
//  00-06-27   yux   Rewrote handle_reset, no reset result is written to optool(eal_client)
//
//////////////////////////////////////////////////////////////////////
// TODO: All of the implementation functions called here are in the utlrt source directory
// TODO: This library will only work linked into utlrt, it should really be part of the utlrt
// TODO: process.


#include <stdlib.h>
#include <alloca.h>
#include <errno.h>
#include <mtplib/enVaccessLib_Client.hxx>

#include "include/ipc_msg.hxx"
#include "include/cmds.h"
#ifdef ENVISION
#include <TestProg.hxx>
#endif


//////////////////////////////////////////////////////////////////////
//
//        Function Prototypes
//
//////////////////////////////////////////////////////////////////////
void handle_test(IPC_MSG &msg);
void handle_retest(IPC_MSG &msg);
void handle_reset(IPC_MSG &msg);
void handle_check_reset(IPC_MSG &msg);
void handle_load(IPC_MSG &msg);
void handle_save(IPC_MSG &msg);
void handle_save_as(IPC_MSG &msg);
void handle_overlay(IPC_MSG &msg);
void handle_Kill_eng_mode_tools(IPC_MSG &msg);
void handle_delete_release_cache_file(IPC_MSG &msg);
void handle_term_proc(IPC_MSG &msg);
void handle_term_power_proc(IPC_MSG &msg);
void handle_set_break(IPC_MSG &msg);
void handle_set_trace(IPC_MSG &msg);
void handle_set_datalog(IPC_MSG &msg);
void handle_set_override(IPC_MSG &msg);
void handle_get_break(IPC_MSG &msg);
void handle_get_trace(IPC_MSG &msg);
void handle_get_datalog(IPC_MSG &msg);
void handle_get_override(IPC_MSG &msg);
void handle_spawn_tool(IPC_MSG &msg);
void handle_get_comments(IPC_MSG &msg);
void handle_set_comments(IPC_MSG &msg);
void handle_get_number_counters(IPC_MSG &msg);
void handle_get_counter_value(IPC_MSG &msg);
void handle_set_counter_value(IPC_MSG &msg);
void handle_reset_counters(IPC_MSG &msg);
void handle_get_lot_info(IPC_MSG &msg);
void handle_set_lot_info(IPC_MSG &msg);
void handle_set_lot_retest(IPC_MSG &msg);
void handle_get_lot_retest(IPC_MSG &msg);
void handle_get_perf_state(IPC_MSG &msg);
void handle_set_perf_state(IPC_MSG &msg);
void handle_get_perf_string(IPC_MSG &msg);
void handle_profiler_start(IPC_MSG &msg);
void handle_profiler_stop(IPC_MSG &msg);
void handle_profiler_transfer(IPC_MSG &msg);
void handle_profiler_reset(IPC_MSG &msg);
void handle_get_num_active_obj(IPC_MSG &msg);
void handle_return_active_obj(IPC_MSG &msg);
void handle_get_active_obj(IPC_MSG &msg);
void handle_set_active_obj(IPC_MSG &msg);
void handle_set_sample_freq(IPC_MSG &msg);
void handle_get_sample_freq(IPC_MSG &msg);
void handle_set_sample_freq_for_dlog(IPC_MSG &msg);
void handle_get_sample_freq_for_dlog(IPC_MSG &msg);
void handle_set_testid_for_dlog(IPC_MSG &msg);
void handle_get_testid_for_dlog(IPC_MSG &msg);
void handle_set_file_freq_for_dlog(IPC_MSG &msg);
void handle_get_file_freq_for_dlog(IPC_MSG &msg);
void handle_set_file_dest_for_dlog(IPC_MSG &msg);
void handle_get_file_dest_for_dlog(IPC_MSG &msg);
void handle_set_type_for_dlog(IPC_MSG &msg);
void handle_get_type_for_dlog(IPC_MSG &msg);
void handle_set_func_failcount(IPC_MSG &msg);
void handle_get_func_failcount(IPC_MSG &msg);
void handle_set_scan_failcount(IPC_MSG &msg);
void handle_get_scan_failcount(IPC_MSG &msg);
void handle_set_before_failcount(IPC_MSG &msg);
void handle_get_before_failcount(IPC_MSG &msg);
void handle_set_after_failcount(IPC_MSG &msg);
void handle_get_after_failcount(IPC_MSG &msg);
void handle_set_default_datalog(IPC_MSG &msg);
void handle_get_default_datalog(IPC_MSG &msg);
void handle_get_dflt_datalog_before(IPC_MSG &msg);
void handle_set_datlog_string(IPC_MSG &msg);
void handle_get_datalog_string(IPC_MSG &msg);
void handle_get_num_datalogs(IPC_MSG &msg);
void handle_delete_EIM(IPC_MSG& msg);
void handle_get_num_EIM_methods(IPC_MSG& msg);
void handle_get_EIM_method(IPC_MSG& msg);
void handle_get_num_EIM_objects(IPC_MSG& msg);
void handle_get_EIM_object(IPC_MSG& msg);
void handle_get_num_curr_EIM_methods(IPC_MSG& msg);
void handle_get_EIM_selected(IPC_MSG& msg);
void handle_insert_EIM(IPC_MSG& msg);
void handle_set_EIM_current_object(IPC_MSG& msg);
void handle_get_EIM_current_object(IPC_MSG& msg);
void handle_get_EIM_current_methods(IPC_MSG& msg);
void handle_delete_EIM_object(IPC_MSG& msg);
void handle_set_expression(IPC_MSG &msg);
void handle_get_expression(IPC_MSG &msg);
void handle_get_summary(IPC_MSG &msg);
void handle_set_summary(IPC_MSG &msg);
void handle_get_num_dlog_format(IPC_MSG &msg);
void handle_get_dlog_format(IPC_MSG &msg);
void handle_get_num_dlog_attributes(IPC_MSG &msg);
void handle_get_dlog_attribute_string ( IPC_MSG &msg );
void handle_set_dlog_attribute ( IPC_MSG &msg );
void handle_output_partial_summary(IPC_MSG &msg);
void handle_output_final_summary(IPC_MSG &msg);
void handle_clear_partial_summary(IPC_MSG &msg);
void handle_clear_final_summary(IPC_MSG &msg);
void handle_setLotTypeSummary( IPC_MSG& msg );
void handle_getLotTypeSummary( IPC_MSG& msg );
void handle_get_testID(IPC_MSG &msg);
void handle_set_testID(IPC_MSG &msg);
void handle_get_testID_int(IPC_MSG &msg);
void handle_set_testID_int(IPC_MSG &msg);
void handle_format_next_major_ID_default(IPC_MSG &msg);
void handle_get_major_ID_type(IPC_MSG &msg);
void handle_get_minor_ID_type(IPC_MSG &msg);
void handle_get_testID_mode(IPC_MSG &msg);
void handle_set_testID_mode(IPC_MSG &msg);
void handle_insert_OpVar(IPC_MSG &msg);
void handle_insert_OpVar_int(IPC_MSG &msg);
void handle_delete_OpVar(IPC_MSG &msg);
void handle_delete_OpVar_int(IPC_MSG &msg);
void handle_num_OpVar(IPC_MSG &msg);
void handle_get_OpVar_Name(IPC_MSG &msg);
void handle_get_OpVar_Row(IPC_MSG &msg);
void handle_set_OpVar_Name(IPC_MSG &msg);
void handle_set_OpVar_Row(IPC_MSG &msg);
void handle_get_OpVar_list(IPC_MSG &msg);
void handle_set_OpVar_list(IPC_MSG &msg);
void handle_start_of_wafer(IPC_MSG &msg);
void handle_end_of_wafer(IPC_MSG &msg);
void handle_start_of_lot(IPC_MSG &msg);
void handle_end_of_lot(IPC_MSG &msg);
void handle_set_selected_sites(IPC_MSG &msg);
void handle_set_loaded_sites(IPC_MSG &msg);
void handle_get_number_selected_sites(IPC_MSG &msg);
void handle_get_selected_sites(IPC_MSG &msg);
void handle_get_number_loaded_sites(IPC_MSG &msg);
void handle_get_loaded_sites(IPC_MSG &msg);
void handle_set_wafer_coords(IPC_MSG &msg);
void handle_get_wafer_coords(IPC_MSG &msg);
void handle_get_profiler_TPA_state(IPC_MSG &msg);
void handle_get_profiler_TC_state(IPC_MSG &msg);
void handle_get_profiler_mode(IPC_MSG &msg);
void handle_get_profiler_name(IPC_MSG &msg);
void handle_get_profiler_path(IPC_MSG &msg);
void handle_get_profiler_level(IPC_MSG &msg);
void handle_get_profiler_makecsv(IPC_MSG &msg);
void handle_get_profiler_wfc(IPC_MSG &msg);
void handle_get_profiler_html(IPC_MSG &msg);
void handle_get_profiler_enable_stats(IPC_MSG &msg);
void handle_get_profiler_presentation(IPC_MSG &msg);
void handle_get_profiler_sample_size(IPC_MSG &msg);
void handle_set_TPA_TC(IPC_MSG &msg);
void handle_set_profiler_name(IPC_MSG &msg);
void handle_set_profiler_path(IPC_MSG &msg);
void handle_set_profiler_mode(IPC_MSG &msg);
void handle_set_profiler_level(IPC_MSG &msg);
void handle_set_profiler_makecsv(IPC_MSG &msg);
void handle_set_profiler_wfc(IPC_MSG &msg);
void handle_set_profiler_html(IPC_MSG &msg);
void handle_set_profiler_enable_stats(IPC_MSG &msg);
void handle_set_profiler_presentation(IPC_MSG &msg);
void handle_set_profiler_sample_size(IPC_MSG &msg);
void handle_set_ShowAllExecTime( IPC_MSG& msg );
void handle_get_ShowAllExecTime( IPC_MSG& msg );

// BSB 150549 11-20-2013 TransientDetect support
void handle_set_TransientDetect( IPC_MSG& msg );
void handle_get_TransientDetect( IPC_MSG& msg );

void handle_recalibrate_tester(IPC_MSG &msg);
void handle_reset_digital_system(IPC_MSG &msg);
void handle_addClient( IPC_MSG& msg );
void handle_delClient( IPC_MSG& msg );
void handle_set_fault_check( IPC_MSG &msg );
void handle_get_fault_check( IPC_MSG &msg );
void handle_prepend_ltxpath( IPC_MSG& msg );
void handle_SetForcePatternReload( IPC_MSG& msg );
void handle_GetForcePatternReload( IPC_MSG& msg );
void handle_SetSkipPatternLoad( IPC_MSG& msg );
void handle_GetSkipPatternLoad( IPC_MSG& msg );
void handle_check_program_changed(IPC_MSG &msg);
void handle_objmanAbort( IPC_MSG& msg);
void handle_get_bin_name( IPC_MSG& msg);
void handle_get_bin_info( IPC_MSG& msg);
void handle_get_max_bin_objects( IPC_MSG& msg);
void handle_get_bin_counts( IPC_MSG& msg);
void handle_getMainBackgroundResults( IPC_MSG& msg );
void handle_enableMainBackgroundResults( IPC_MSG& msg );
void handle_disableMainBackgroundResults( IPC_MSG& msg );
void handle_is_log_defined( IPC_MSG& msg );
void handle_log_num_columns( IPC_MSG& msg );
void handle_log_num_rows( IPC_MSG& msg );
void handle_log_get_data_int( IPC_MSG& msg );
void handle_log_get_data_double( IPC_MSG& msg );
void handle_log_get_data_char( IPC_MSG& msg );
void handle_log_get_storage_int( IPC_MSG& msg );
void handle_log_get_storage_double( IPC_MSG& msg );
void handle_log_get_storage_char( IPC_MSG& msg );
void handle_log_set_data_int( IPC_MSG& msg );
void handle_log_set_data_double( IPC_MSG& msg );
void handle_log_set_data_char( IPC_MSG& msg );
void handle_log_reset_data( IPC_MSG& msg );
void handle_verify_pattern( IPC_MSG &msg);
void handle_verify_patterns( IPC_MSG &msg);
void handle_get_loaded_patterns( IPC_MSG &msg);
void handle_get_num_loaded_patterns(IPC_MSG& msg);
void handle_convert_to_autobase(IPC_MSG &msg);
void handle_program_validate( IPC_MSG &msg);
void handle_envdebug_option( IPC_MSG& msg );
void handle_get_breakpoint_list( IPC_MSG& msg );
void handle_get_breakpoint_status( IPC_MSG& msg );
void handle_set_breakpoint_status( IPC_MSG& msg );
void handle_get_breakpoint_state(IPC_MSG& msg);
void handle_pause(IPC_MSG& msg);
void handle_resume(IPC_MSG& msg);
void handle_is_exec_paused(IPC_MSG& msg);
void handle_set_curi_equip_list(IPC_MSG& msg);
void handle_get_num_robot_names(IPC_MSG& msg);
void handle_get_robot_names(IPC_MSG& msg);
void handle_get_robot_name(IPC_MSG& msg);
void handle_delete_curi_equip(IPC_MSG& msg);
void handle_insert_curi_equip(IPC_MSG& msg);
void handle_delete_robot_options(IPC_MSG& msg);
void handle_insert_robot_options(IPC_MSG& msg);
void handle_get_robot_equip_from_object(IPC_MSG& msg);
void handle_get_robot_options_from_object(IPC_MSG& msg);
void handle_set_extintf_object(IPC_MSG& msg);
void handle_get_extintf_object(IPC_MSG& msg);
void handle_delete_extintf_object(IPC_MSG& msg);
void handle_setQAMode(IPC_MSG& msg);
void handle_getQAMode(IPC_MSG& msg);
void handle_setQARetestCount(IPC_MSG& msg);
void handle_getQARetestCount(IPC_MSG& msg);
void handle_setSamplingEnable(IPC_MSG& msg);
void handle_setSamplingEnablePerTest(IPC_MSG& msg);
void handle_getSamplingEnable(IPC_MSG& msg);
void handle_getSamplingEnablePerTest(IPC_MSG& msg);
void handle_setSkippingEnable(IPC_MSG& msg);
void handle_getSkippingEnable(IPC_MSG& msg);
void handle_setSkipping(IPC_MSG& msg);
void handle_getSkipping(IPC_MSG& msg);
void handle_getTestNumbers(IPC_MSG& msg);
void handle_multisite_set_expression(IPC_MSG &msg);
void handle_getProtectedProgram(IPC_MSG& msg);

int rpc_handler_eal(IPC_MSG& msg);


//////////////////// END Function Prototype //////////////////////////

//////////////////// Globals /////////////////////////////////////////

//////////////////// END Globals /////////////////////////////////////

//////////////////// External Globals ////////////////////////////////

extern int envifDebug;  // from envif_init.cxx

//////////////////// END External Globals ////////////////////////////

//-h- void handle_test(IPC_MSG &msg)
//   This function handles the test command and calls the EAL command
//
void handle_test(IPC_MSG &msg)
    {
    STS sts;
    BOOL bool_result = FALSE;

    //reply to the socket communication
    sts.clear();
    msg.reply(STS_OK,sts);
    if (!sts.ok())
	fprintf(stderr, "Error replying to TEST command:%s\n",sts.msg());

    //call EAL library here
    EAL_test(false);

    //send the result of the test
    sts.clear();
    msg.write(bool_result,sts);
    if(!sts.ok())
	fprintf(stderr, "Error writing the result of TEST command: %s\n",sts.msg());
    msg.close_write(sts);
    }

//-h- void handle_retest(IPC_MSG &msg)
//   This function handles the retest command and calls the EAL command
//
void handle_retest(IPC_MSG &msg)
    {
    STS sts;
    BOOL bool_result = FALSE;
    
    //reply to the socket communication
    sts.clear();
    msg.reply(STS_OK,sts);
    if (!sts.ok())
	fprintf(stderr, "Error replying to RETEST command:%s\n",sts.msg());

    //call EAL library here
    sts.clear();
    EAL_retest(false, sts);
    if (!sts.ok())
    {
	fprintf(stderr, "Error in call to EAL_retest:%s\n",sts.msg());
	bool_result = TRUE;
    }

    //send the result of retest
    sts.clear();
    msg.write(bool_result,sts);
    if(!sts.ok())
	fprintf(stderr, "Error writing the result of RETEST command: %s\n",sts.msg());
    msg.close_write(sts);
    }

//-h- void handle_reset(IPC_MSG &msg)
//   This function handles the reset command and calls the EAL command
//
void handle_reset(IPC_MSG &msg)
    {
    STS sts;
    //BOOL bool_result = FALSE;
    
    //reply to the socket communication
    sts.clear();
    msg.reply(STS_OK,sts);
    sts.clear();
    msg.close_write(sts);
    if (!sts.ok())
	fprintf(stderr, "Error replying to RESET command:%s\n",sts.msg());

    //call EAL library here
    EAL_reset(sts);
    if (!sts.ok())
	fprintf(stderr, "Error from EAL_reset:%s\n",sts.msg());

    //up to now envif knows nothing about if reset ok or not, and we don't care
    //here anyway, optool should get state notification from Ev_exec at the end
    //of the reset. yux 06/30/2000
    /*bool_result = FALSE;  //send this until can get real feedback.

    //send the result of the reset
    sts.clear();
    msg.write(bool_result,sts);
    if(!sts.ok())
	fprintf(stderr, "Error writing the result of RESET command: %s\n",sts.msg());
    msg.close_write(sts);
    */
    }


//-h- void handle_check_reset(IPC_MSG &msg)
//   This function handles the check_reset command and calls the EAL command
//
void handle_check_reset(IPC_MSG &msg)
    {
    STS sts;
    BOOL bool_result = FALSE;

    //reply to the socket communication
    sts.clear();
    msg.reply(STS_OK,sts);
    if (!sts.ok())
	fprintf(stderr, "Error handle_check_reset reply:%s\n",sts.msg());

    //call EAL library here
    EAL_check_reset(bool_result,sts);
    if (!sts.ok())
	fprintf(stderr, "Error from EAL_check_reset:%s\n",sts.msg());
   
    //send the result of the reset
    sts.clear();
    msg.write(bool_result,sts);
    if(!sts.ok())
	fprintf(stderr, "Error handle_check_reset write: %s\n",sts.msg());

    sts.clear();
    msg.close_write(sts);
    if(!sts.ok())
      fprintf(stderr, "Error handle_check_reset close_write: %s\n", sts.msg());
    }



//-h- void handle_load(IPC_MSG &msg)
//   This function handles the load command and calls the EAL command
//
void handle_load(IPC_MSG &msg)
    {
    STS sts;
    char filename[BUFSIZ] = "";
    BOOL bool_result = FALSE;
    
    //read the program name
    sts.clear();
    msg.read_lstr_buff(filename,BUFSIZ,sts);
    if (!sts.ok())
	fprintf(stderr, "Error reading the program name: %s\n",sts.msg());
	        
    // read the autocompile
    int autocompile = 0;
    sts.clear();
    msg.read( autocompile, sts );
    if( !sts.ok() )
       fprintf( stderr, "Error reading the autocompile: %s\n", sts.msg() );

    msg.close_read(sts);

    //reply to the socket communication
    sts.clear();
    msg.reply(STS_OK,sts);
    if (!sts.ok())
	fprintf(stderr, "Error replying to LOAD command:%s\n",sts.msg());

    //call EAL library here
    EAL_load_filename( filename, autocompile );
    bool_result = FALSE;  //send this until can get real feedback.

    //send the result of the load
    sts.clear();
    msg.write(bool_result,sts);
    if(!sts.ok())
	fprintf(stderr, "Error writing the result of LOAD command: %s\n",sts.msg());
    msg.close_write(sts);

    }


// -h- void handle_save(IPC_MSG &msg)
//  This function handles the save command and calls EAL command
//
void handle_save(IPC_MSG &msg)
    {
    STS sts;
    char filename[BUFSIZ] = "";
    int default_backup = 1;
    BOOL bool_result = FALSE;

#ifdef ENVISION
    // notify state saving
    EV_CURTP->EVXStateNotification(EVX_PROGRAM_SAVING,"Program saving");
#endif
    
    //read the program name
    sts.clear();
    msg.read_lstr_buff(filename,BUFSIZ,sts);
    if (!sts.ok())
	fprintf(stderr, "Error reading the program name: %s\n",sts.msg());

    //read the backup flag
    sts.clear();
    msg.read(default_backup, sts);
    if (!sts.ok())
	fprintf(stderr,"Error reading flag to start led: %s\n",sts.msg()); 

    msg.close_read(sts);
	    
    sts.clear();
    msg.reply(STS_OK,sts);
    if (!sts.ok())
	fprintf(stderr, "Error replying to SAVE command: %s\n",sts.msg());

    //send result now or else cannot abort
    bool_result = FALSE;
    msg.write_data(&bool_result, sizeof(bool_result),sts);
    msg.close_write(sts);

    //save the program using EAL lib, get bool_result or set it to NO
    EAL_save_filename(filename, default_backup);
   
    }


// -h- void handle_save_as(IPC_MSG &msg)
//  This function handles the save as command and calls EAL command
//
void handle_save_as(IPC_MSG &msg)
    {
    STS sts;
    char filename[BUFSIZ] = "";
    char copy_mode[BUFSIZ] = "";
    int default_translator = 1;
    BOOL bool_result = FALSE;

#ifdef ENVISION
    // notify state saving
    EV_CURTP->EVXStateNotification(EVX_PROGRAM_SAVING,"Program saving");
#endif
    //read the program name
    sts.clear();
    msg.read_lstr_buff(filename,BUFSIZ,sts);
    if (!sts.ok())
	fprintf(stderr, "Error reading the program name: %s\n",sts.msg());

    //read the copy_mode
    sts.clear();
    msg.read_lstr_buff(copy_mode,BUFSIZ,sts);
    if (!sts.ok())
	fprintf(stderr, "Error reading the copy mode: %s\n",sts.msg());

	    //read the translator flag
    sts.clear();
    msg.read(default_translator, sts);
    if (!sts.ok())
	fprintf(stderr,"Error reading translator flag: %s\n",sts.msg()); 

    msg.close_read(sts);

    //reply to the socket connection
    sts.clear();
    msg.reply(STS_OK,sts);
    if (!sts.ok())
	fprintf(stderr, "Error replying to SAVE AS command: %s\n",sts.msg());

    //send result now or else won't be able to abort
    bool_result = FALSE;
    msg.write_data(&bool_result, sizeof(bool_result),sts);
    msg.close_write(sts); 

    //save the program using EAL lib, get bool_result or set it to NO
#ifdef FRED
    EAL_save_as_filename(filename, copy_mode, default_translator);   
#else
    EAL_save_filename(filename, 1);
#endif // FRED
    }


// -h- void handle_overlay(IPC_MSG &msg)
//  This function handles the overlay command and calls the EAL command
//
void handle_overlay(IPC_MSG &msg)
    {
    STS sts;
    char filename[BUFSIZ] = "";
    BOOL bool_result = FALSE;
    
    //read the program name
    sts.clear();
    msg.read_lstr_buff(filename,BUFSIZ,sts);
    if (!sts.ok())
	fprintf(stderr, "Error reading the program name: %s\n",sts.msg());

    // read the autocompile
    int autocompile = 0;
    sts.clear();
    msg.read( autocompile, sts );
    if( !sts.ok() )
       fprintf( stderr, "Error reading the autocompile: %s\n", sts.msg() );

    // read the auto_bins
    int auto_bins = 0;
    sts.clear();
    msg.read( auto_bins, sts );
    if( !sts.ok() )
       fprintf( stderr, "Error reading the auto_bins: %s\n", sts.msg() );

    // read the extref
    int extref = 0;
    sts.clear();
    msg.read( extref, sts );
    if( !sts.ok() )
       fprintf( stderr, "Error reading the ext ref: %s\n", sts.msg() );

    msg.close_read(sts);

    //reply to the socket connection
    sts.clear();
    msg.reply(STS_OK,sts);
    if (!sts.ok())
	fprintf(stderr, "Error replying to OVERLAY command: %s\n",sts.msg());

    bool_result = FALSE;
    msg.write_data(&bool_result, sizeof(bool_result),sts);
    msg.close_write(sts); 

    //overlay the program using EAL, get bool_result or set it to NO
    EAL_overlay_filename(filename, autocompile, auto_bins, extref );
    }

// -h- void handle_delete_eng_mode_tools(IPC_MSG &msg)
//  This function handles del of eng mode tools when and eng changes his mode from
//  eng to prod.( provided he had logged in as an Operator.)
//

void handle_Kill_eng_mode_tools(IPC_MSG &msg)
    {
    STS sts;
    BOOL bool_result = FALSE;

    //reply to the socket connection
    sts.clear();
    msg.reply(STS_OK,sts);
    if (!sts.ok())
	fprintf(stderr, "Error replying to DEL_ENG_MODE_TOOLS command: %s\n",sts.msg());

    //release the program using EAL, get bool_result or set it to NO
    EAL_Kill_Engineer_Mode_Tools(sts);
    bool_result = FALSE;
    msg.write_data(&bool_result, sizeof(bool_result),sts);
    msg.close_write(sts);   

    }


// -h- void handle_delete_release_cache_file(IPC_MSG &msg)
//  This function handles the delete release cache file command
//  and calls the EAL command
//
void handle_delete_release_cache_file(IPC_MSG &msg)
    {
    STS sts;
    char filename[BUFSIZ] = "";
    BOOL bool_result = FALSE;

    //read the program name
    sts.clear();
    msg.read_lstr_buff(filename,BUFSIZ,sts);
    if (!sts.ok())
	fprintf(stderr, "Error reading the program name: %s\n",sts.msg());

    msg.close_read(sts);

    //reply to the socket connection
    sts.clear();
    msg.reply(STS_OK,sts);
    if (!sts.ok())
	fprintf(stderr, "Error replying to DEL CACHE FILE    command: %s\n",sts.msg());

    //call  EAL, get bool_result or set it to NO
    EAL_delete_release_cache_file(filename);
    bool_result = FALSE;
    msg.write_data(&bool_result, sizeof(bool_result),sts);
    msg.close_write(sts); 
    }


// -h- void handle_term_proc(IPC_MSG &msg)
//  This function handles the termination of processes and calls EAL
//
void handle_term_proc(IPC_MSG &msg)
    {

    STS sts;
    pid_t pid1, pid2;
    BOOL bool_result;
    
    //read the first pid
    sts.clear();
    msg.read(pid1,sts);
    if (!sts.ok())
	fprintf(stderr, "Error reading pid1: %s\n",sts.msg());

    //read the second pid
    sts.clear();
    msg.read(pid2,sts);
    if (!sts.ok())
	fprintf(stderr, "Error reading pid2: %s\n",sts.msg());
	    
    msg.close_read(sts);

    //reply to the socket connection
    sts.clear();
    msg.reply(STS_OK,sts);
    if (!sts.ok())
	fprintf(stderr, "Error replying to TERM PROCESScommand: %s\n",sts.msg());

    //call EAL, get bool_result or set it to NO
    EAL_terminate_processes(pid1,pid2);
    bool_result = FALSE;
    msg.write_data(&bool_result, sizeof(bool_result),sts);
    msg.close_write(sts);  
    }


// -h- void handle_term_power_proc(IPC_MSG &msg)
//  This function handles the termination of power processes and calls EAL
//
void handle_term_power_proc(IPC_MSG &msg)
    {
    STS sts;
    pid_t pid1, pid2;
    int default_SIGQUIT = 1;
    BOOL bool_result;

    //read the first pid
    sts.clear();
    msg.read(pid1,sts);
    if (!sts.ok())
	fprintf(stderr, "Error reading pid1: %s\n",sts.msg());

	    //read the second pid
    sts.clear();
    msg.read(pid2,sts);
    if (!sts.ok())
	fprintf(stderr, "Error reading pid2: %s\n",sts.msg());

	    //read SIGQUIT flag
    sts.clear();
    msg.read(default_SIGQUIT,sts);
    if (!sts.ok())
	fprintf(stderr, "Error reading default_SIGQUIT: %s\n",sts.msg());
	    
    msg.close_read(sts);

    //reply to the socket connection
    sts.clear();
    msg.reply(STS_OK,sts);
    if (!sts.ok())
	fprintf(stderr, "Error replying to TERM POWER PROCESS command: %s\n",sts.msg());

    //call EAL, get bool_result or set it to NO
    EAL_terminate_power_processes(pid1,pid2,default_SIGQUIT);
    bool_result = FALSE;
    msg.write_data(&bool_result, sizeof(bool_result),sts);
    msg.close_write(sts); 

    }



void handle_set_break(IPC_MSG &msg)
{
    STS sts;
    int value = 0;
    BOOL bool_result;

    //read the incoming value
    sts.clear();
    msg.read(value,sts);
    if (!sts.ok())
	fprintf(stderr, "Error reading value: %s\n",sts.msg());

    msg.close_read(sts);

    //reply to the socket connection
    sts.clear();
    msg.reply(STS_OK,sts);
    if (!sts.ok())
	fprintf(stderr, "Error replying to SET BREAK command: %s\n",sts.msg());

    //call EAL, get bool_result or set it to NO
    EAL_set_break( (EVX_Filter)value );
    bool_result = FALSE;
    msg.write_data(&bool_result, sizeof(bool_result),sts);
    msg.close_write(sts); 
}


void handle_set_trace(IPC_MSG &msg)
{
    STS sts;
    int value = 0;
    BOOL bool_result;

    //read the incoming value
    sts.clear();
    msg.read(value,sts);
    if (!sts.ok())
	fprintf(stderr, "Error reading value: %s\n",sts.msg());

    msg.close_read(sts);

    //reply to the socket connection
    sts.clear();
    msg.reply(STS_OK,sts);
    if (!sts.ok())
	fprintf(stderr, "Error replying to SET TRACE command: %s\n",sts.msg());

    //call EAL, get bool_result or set it to NO
    EAL_set_trace( (EVX_Filter)value );
    bool_result = FALSE;
    msg.write_data(&bool_result, sizeof(bool_result),sts);
    msg.close_write(sts); 
}


void handle_set_datalog(IPC_MSG &msg)
{
    STS sts;
    int value = 0;
    BOOL bool_result;

    //read the incoming value
    sts.clear();
    msg.read(value,sts);
    if (!sts.ok())
	fprintf(stderr, "Error reading value: %s\n",sts.msg());

    msg.close_read(sts);

    //reply to the socket connection
    sts.clear();
    msg.reply(STS_OK,sts);
    if (!sts.ok())
	fprintf(stderr, "Error replying to SET DATALOG command: %s\n",sts.msg());

    //call EAL, get bool_result or set it to NO
    EAL_set_datalog( (EVX_Filter)value );
    bool_result = FALSE;
    msg.write_data(&bool_result, sizeof(bool_result),sts);
    msg.close_write(sts); 
}


void handle_set_override(IPC_MSG &msg)
{
    STS sts;
    int value = 0;
    BOOL bool_result;

    //read the incoming value
    sts.clear();
    msg.read(value,sts);
    if (!sts.ok())
	fprintf(stderr, "Error reading value: %s\n",sts.msg());

    msg.close_read(sts);

    //reply to the socket connection
    sts.clear();
    msg.reply(STS_OK,sts);
    if (!sts.ok())
	fprintf(stderr, "Error replying to SET OVERRIDE command: %s\n",sts.msg());

    //call EAL, get bool_result or set it to NO
    EAL_set_override( (EVX_Filter)value );
    bool_result = FALSE;
    msg.write_data(&bool_result, sizeof(bool_result),sts);
    msg.close_write(sts); 
}


void handle_get_break(IPC_MSG &msg)
{

    STS sts;
    EVX_Filter filter;

    //close read, no data to read
    msg.close_read(sts);

    //reply to the socket connection
    sts.clear();
    msg.reply(STS_OK,sts);
    if (!sts.ok())
      fprintf(stderr, "Error replying to get break command: %s\n",sts.msg());

    //call EAL, get result
    filter = EAL_get_break();
    msg.write(filter,sts);
    msg.close_write(sts);
}


void handle_get_trace(IPC_MSG &msg)
{

    STS sts;
    EVX_Filter filter;

    //close read, no data to read
    msg.close_read(sts);

    //reply to the socket connection
    sts.clear();
    msg.reply(STS_OK,sts);
    if (!sts.ok())
      fprintf(stderr, "Error replying to get trace command: %s\n",sts.msg());

    //call EAL, get result
    filter = EAL_get_trace();
    msg.write(filter,sts);
    msg.close_write(sts);
}


void handle_get_datalog(IPC_MSG &msg)
{

    STS sts;
    EVX_Filter filter;

    //close read, no data to read
    msg.close_read(sts);

    //reply to the socket connection
    sts.clear();
    msg.reply(STS_OK,sts);
    if (!sts.ok())
      fprintf(stderr, "Error replying to get datalog command: %s\n",sts.msg());

    //call EAL, get result
    filter = EAL_get_datalog();
    msg.write(filter,sts);
    msg.close_write(sts);
}


void handle_get_override(IPC_MSG &msg)
{

    STS sts;
    EVX_Filter filter;

    //close read, no data to read
    msg.close_read(sts);

    //reply to the socket connection
    sts.clear();
    msg.reply(STS_OK,sts);
    if (!sts.ok())
      fprintf(stderr, "Error replying to get override command: %s\n",sts.msg());

    //call EAL, get result
    filter = EAL_get_override();
    msg.write(filter,sts);
    msg.close_write(sts);
}


void handle_spawn_tool(IPC_MSG &msg)
{
  STS sts;
  BOOL bool_result;
  int read_tool = 0;//Cast to EVX_Tool type...
  long read_windowID = 0;
  char read_toolname[BUFSIZ] = "";
  char read_display_name[BUFSIZ] = "";
  char read_object_name[BUFSIZ] = "";

    //read the TOOL value
    sts.clear();
    msg.read(read_tool,sts);
    if (!sts.ok())
	fprintf(stderr, "Error reading tool type: %s\n",sts.msg());

    //read the window ID
    sts.clear();
    msg.read(read_windowID,sts);
    if (!sts.ok())
	fprintf(stderr, "Error reading window ID: %s\n",sts.msg());

    //read the tool name
    sts.clear();
    msg.read_lstr_buff(read_toolname,BUFSIZ,sts);
    if (!sts.ok())
	fprintf(stderr, "Error reading the tool name: %s\n",sts.msg());

    //read the display name
    sts.clear();
    msg.read_lstr_buff(read_display_name,BUFSIZ,sts);
    if (!sts.ok())
	fprintf(stderr, "Error reading the display name: %s\n",sts.msg());

    //read the object name
    sts.clear();
    msg.read_lstr_buff(read_object_name,BUFSIZ,sts);
    if (!sts.ok())
	fprintf(stderr, "Error reading the object name: %s\n",sts.msg());

    msg.close_read(sts);

    //reply to the socket connection
    sts.clear();
    msg.reply(STS_OK,sts);
    if (!sts.ok())
	fprintf(stderr, "Error replying to SPAWN TOOL command: %s\n",sts.msg());

    //call EAL, get bool_result or set it to NO
    EAL_spawn_tool((EVX_Tool)read_tool, read_windowID, read_toolname, read_display_name,read_object_name);
    bool_result = FALSE;
    msg.write_data(&bool_result, sizeof(bool_result),sts);
    msg.close_write(sts); 
}

void handle_get_comments(IPC_MSG &msg)
{
    STS sts;
    int comment;
    char *comment_string = NULL;

    sts.clear();
    msg.read(comment,sts);
    if (!sts.ok())
	fprintf(stderr, "Error reading comment type: %s\n",sts.msg());

    msg.close_read(sts);

    //reply to the socket connection
    sts.clear();
    msg.reply(STS_OK,sts);
    if (!sts.ok())
	fprintf(stderr, "Error replying to GET COMMENTS command: %s\n",sts.msg());

    //Call EAL function, get the comment_string.
    //Need to cast because msg.read and msg.write_lstr require int and char *, not enum and const char *
    comment_string = (char *)EAL_get_comments((EVX_COMMENT_TYPE)comment, sts);

    sts.clear();
    msg.write_lstr(comment_string, sts);
    if (!sts.ok())
	fprintf(stderr, "Error writing comment string: %s\n",sts.msg());

    msg.close_write(sts);
}

void handle_set_comments(IPC_MSG &msg)
{
    STS sts;
    int comment = 0;
    char *comment_string = NULL;
    BOOL read_ok;

    sts.clear();
    msg.read(comment,sts);
    if (!sts.ok())
	fprintf(stderr, "Error reading comment type: %s\n",sts.msg());

    //read the comments
    sts.clear();
    msg.read_lstr((TEXT *&)comment_string,sts);
    read_ok = sts.ok();
    if (!read_ok)
	fprintf(stderr, "Error reading the comments: %s\n",sts.msg());

    msg.close_read(sts);

    //reply to the socket connection
    sts.clear();
    msg.reply(STS_OK,sts);
    if (!sts.ok())
	fprintf(stderr, "Error replying to SET COMMENTS command: %s\n",sts.msg());

    if (read_ok)
    {
        EAL_set_comments((EVX_COMMENT_TYPE)comment, comment_string, sts);
    }

    if (comment_string) delete[] comment_string;
    msg.close_write(sts); 

}

void handle_get_number_counters(IPC_MSG &msg)
{
    STS sts;
    int number_counters = 0;

    //close read, no data to read
    msg.close_read(sts);

    //reply to the socket connection
    sts.clear();
    msg.reply(STS_OK,sts);
    if (!sts.ok())
      fprintf(stderr, "Error replying to get override command: %s\n",sts.msg());

    //call EAL, get result
    number_counters = EAL_get_number_counters(sts);
    msg.write(number_counters,sts);
    if (!sts.ok())
	fprintf(stderr, "Error writing number of counters: %s\n",sts.msg());
    msg.close_write(sts);
}


void handle_get_counter_value(IPC_MSG &msg)
{
    STS sts;
    int counter_number = 0;
    int counter_value = 0;

    sts.clear();
    msg.read(counter_number,sts);
    if (!sts.ok())
	fprintf(stderr, "Error reading counter number: %s\n",sts.msg());

    msg.close_read(sts);

    //reply to the socket connection
    sts.clear();
    msg.reply(STS_OK,sts);
    if (!sts.ok())
	fprintf(stderr, "Error replying to GET COUNTER VALUE command: %s\n",sts.msg());

    counter_value = EAL_get_counter_value(counter_number, sts);

    msg.write(counter_value,sts);
    if (!sts.ok())
	fprintf(stderr, "Error writing counter value: %s\n",sts.msg());
    msg.close_write(sts);
}

void handle_set_counter_value(IPC_MSG &msg)
{
    STS sts;
    int counter_number = 0;
    int counter_value = 0;

    sts.clear();
    msg.read(counter_number,sts);
    if (!sts.ok())
	fprintf(stderr, "Error reading counter number: %s\n",sts.msg());

    sts.clear();
    msg.read(counter_value,sts);
    if (!sts.ok())
	fprintf(stderr, "Error reading counter number: %s\n",sts.msg());

    msg.close_read(sts);

    sts.clear();
    msg.reply(STS_OK,sts);
    if (!sts.ok())
	fprintf(stderr, "Error replying to SET COUNTER VALUE command: %s\n",sts.msg());

    EAL_set_counter_value(counter_number, counter_value, sts);

    msg.close_write(sts);
}

void handle_reset_counters(IPC_MSG &msg)
{
    STS sts;

    sts.clear();
    msg.reply(STS_OK,sts);
    if (!sts.ok())
	fprintf(stderr, "Error replying to RESET COUNTERS command: %s\n",sts.msg());

    EAL_reset_all_counters(sts);

    msg.close_write(sts);
}

void handle_get_lot_info(IPC_MSG &msg)
{
    STS sts;
    int lot_info_type = 0;
    char *the_lot_info = NULL;

    sts.clear();
    msg.read(lot_info_type,sts);
    if (!sts.ok())
	fprintf(stderr, "Error reading comment type: %s\n",sts.msg());

    msg.close_read(sts);

    sts.clear();
    msg.reply(STS_OK,sts);
    if (!sts.ok())
	fprintf(stderr, "Error replying to GET LOT INFO command: %s\n",sts.msg());

    //Call EAL function, get the comment_string.
    //Need to cast because msg.read and msg.write_lstr require int and char *, not enum and const char *
    the_lot_info = (char *)EAL_get_lot_information((EVX_LOTINFO_TYPE)lot_info_type, sts);

    sts.clear();
    msg.write_lstr(the_lot_info, sts);
    if (!sts.ok())
	fprintf(stderr, "Error writing comment string: %s\n",sts.msg());

    msg.close_write(sts);
}

void handle_set_lot_info(IPC_MSG &msg)
{
    STS sts;
    int lot_info_type = 0;
    char the_lot_info[BUFSIZ] = "";

    sts.clear();
    msg.read(lot_info_type,sts);
    if (!sts.ok())
	fprintf(stderr, "Error reading lot info type: %s\n",sts.msg());

    //read the tool name
    sts.clear();
    msg.read_lstr_buff(the_lot_info,BUFSIZ,sts);
    if (!sts.ok())
	fprintf(stderr, "Error reading the lot info string: %s\n",sts.msg());

    msg.close_read(sts);

    //reply to the socket connection
    sts.clear();
    msg.reply(STS_OK,sts);
    if (!sts.ok())
	fprintf(stderr, "Error replying to SET LOT INFO command: %s\n",sts.msg());


    EAL_set_lot_information((EVX_LOTINFO_TYPE)lot_info_type, the_lot_info, sts);

    msg.close_write(sts); 

}

void handle_set_lot_retest(IPC_MSG& msg)
{
    STS sts;
    // get the array type
    int arr_type = 0;
    sts.clear();
    msg.read(arr_type, sts);
    if (!sts.ok())
        fprintf(stderr, "Error SET_LOT_RETEST getting array type (%d): %s\n",arr_type, sts.msg());

    // get the retest flag
    int flag;
    sts.clear();
    msg.read(flag, sts);
    if (!sts.ok())
        fprintf(stderr, "Error SET_LOT_RETEST getting is_lot_retest (%d): %s\n",flag, sts.msg());
    bool is_lot_retest = flag == 0 ? false : true;

    // get number of bins
    int num_bins = 0;
    sts.clear();
    msg.read(num_bins, sts);
    if (!sts.ok())
        fprintf(stderr, "Error SET_LOT_RETEST getting num_bins (%d): %s\n",num_bins, sts.msg());

    std::vector<int> retest_hwbins;
    std::vector<std::string> retest_binnames;
    // get the list of bins
    if (arr_type == 0) {
       int binnum = 0;
       for (int ii=0; ii<num_bins; ii++) {
           sts.clear();
           msg.read(binnum, sts);
           if (!sts.ok())
               fprintf(stderr, "Error SET_LOT_RETEST getting bins (%d): %s\n",binnum, sts.msg());
           retest_hwbins.push_back(binnum);
       }
    }
    else if (arr_type == 1) {
        char *name = NULL;
        for (int ii=0; ii<num_bins; ii++) {
            sts.clear();
            msg.read_lstr((TEXT *&)name, sts);
            if (!sts.ok())
                fprintf(stderr, "Error SET_LOT_RETEST getting bin names (%s): %s\n",name, sts.msg());
            retest_binnames.push_back(name);
            delete []name;
        }
    }
    else
        fprintf(stderr, "Error SET_LOT_RETEST array type unknown (%d). Expect 0 or 1: %s\n", arr_type, sts.msg());
    
    sts.clear();
    msg.close_read(sts);
    if (!sts.ok())
        fprintf(stderr, "Error SET_LOT_RETEST close_read: %s\n",sts.msg());
    
    //reply to the socket connection
    sts.clear();
    msg.reply(STS_OK,sts);
    if (!sts.ok())
        fprintf(stderr, "Error replying to SET_LOT_RETEST command: %s\n",sts.msg());

    if (arr_type == 0)
        EAL_SetLotRetest(is_lot_retest, retest_hwbins, sts);
    else if (arr_type == 1)
        EAL_SetLotRetest(is_lot_retest, retest_binnames, sts);

    // send the sync
    sts.clear();
    int result = 0;
    msg.write(result, sts);
    if (!sts.ok())
        fprintf(stderr, "Error SET_LOT_RETEST gettting result: %s\n",sts.msg());

    sts.clear();
    msg.close_write(sts);
    if (!sts.ok())
        fprintf(stderr, "Error replying to SET_LOT_RETEST close_write command: %s\n",sts.msg());    
}

void handle_get_lot_retest(IPC_MSG& msg)
{
    STS sts;
    sts.clear();

    // get the array type
    int arr_type = 1;
    sts.clear();
    msg.read(arr_type, sts);
    if (!sts.ok())
        fprintf(stderr, "Error GET_LOT_RETEST getting array type (%d): %s\n",arr_type, sts.msg());

    msg.close_read(sts);
    if (!sts.ok())
        fprintf(stderr, "Error GET_LOT_RETEST close_read: %s\n",sts.msg());
    
    //reply to the socket connection
    sts.clear();
    msg.reply(STS_OK,sts);
    if (!sts.ok())
        fprintf(stderr, "Error replying to GET_LOT_RETEST command: %s\n",sts.msg());

    bool is_lot_retest = false;
    std::vector<int> retest_hwbins;
    std::vector<std::string> retest_binnames;
    int num_bins = 0;
    if (arr_type == 0) {
        EAL_GetLotRetest(is_lot_retest, retest_hwbins, sts);
        num_bins = retest_hwbins.size();
    }
    else if (arr_type == 1) {
        EAL_GetLotRetest(is_lot_retest, retest_binnames, sts);
        num_bins = retest_binnames.size();
    }

    sts.clear();
    msg.write(is_lot_retest, sts);
    if (!sts.ok())
        fprintf(stderr, "Error replying to GET_LOT_RETEST sending is_lot_retest: %s\n",sts.msg());

    sts.clear();
    msg.write(num_bins, sts);
    if (!sts.ok())
        fprintf(stderr, "Error replying to GET_LOT_RETEST sending num_bins: %s\n",sts.msg());

    if (arr_type == 0) {
        sts.clear();
        for (int ii=0; ii<num_bins; ii++) {
            msg.write(retest_hwbins[ii], sts);
        }
    }
    else if (arr_type == 1) {
        sts.clear();
        for (int ii=0; ii<num_bins; ii++) {
            msg.write_lstr((TEXT *)retest_binnames[ii].c_str(), sts);
        }
    }
   
    sts.clear();
    msg.close_write(sts);
    if (!sts.ok())
        fprintf(stderr, "Error replying to GET_LOT_RETEST close_write command: %s\n",sts.msg());    
}

void handle_get_perf_state(IPC_MSG &msg)
{
    STS sts;
    int performance_type = 0;
    int performance_value = 0;

    sts.clear();
    msg.read(performance_type,sts);
    if (!sts.ok())
	fprintf(stderr, "Error reading performance type: %s\n",sts.msg());

    msg.close_read(sts);

    sts.clear();
    msg.reply(STS_OK,sts);
    if (!sts.ok())
	fprintf(stderr, "Error replying to GET LOT INFO command: %s\n",sts.msg());

    performance_value = EAL_get_performance_state((EVX_PERFORMANCE_STATE)performance_type, sts);

    msg.write(performance_value,sts);
    if (!sts.ok())
	fprintf(stderr, "Error writing counter value: %s\n",sts.msg());
    msg.close_write(sts);
}

void handle_set_perf_state(IPC_MSG &msg)
{
    STS sts;
    int performance_type = 0;
    int performance_state = 0;

    sts.clear();
    msg.read(performance_type,sts);
    if (!sts.ok())
	fprintf(stderr, "Error reading performance type: %s\n",sts.msg());

    sts.clear();
    msg.read(performance_state,sts);
    if (!sts.ok())
	fprintf(stderr, "Error reading performance type: %s\n",sts.msg());

    msg.close_read(sts);

    sts.clear();
    msg.reply(STS_OK,sts);
    if (!sts.ok())
	fprintf(stderr, "Error replying to SET LOT INFO command: %s\n",sts.msg());

    EAL_set_performance_state((EVX_PERFORMANCE_STATE)performance_type, performance_state, sts);

    msg.close_write(sts);
}

void handle_get_perf_string(IPC_MSG &msg)
{
    STS sts;
    int perf_type = 0;
    char *perf_string = NULL;

    sts.clear();
    msg.read(perf_type,sts);
    if (!sts.ok())
	fprintf(stderr, "Error reading performance type: %s\n",sts.msg());

    msg.close_read(sts);

    sts.clear();
    msg.reply(STS_OK,sts);
    if (!sts.ok())
	fprintf(stderr, "Error replying to GET PERF STRING command: %s\n",sts.msg());

    //Call EAL function.
    //Need to cast because msg.read and msg.write_lstr require int and char *, not enum and const char *
    perf_string = (char *)EAL_get_performance_string((EVX_PERFORMANCE_TYPE)perf_type, sts);

    sts.clear();
    msg.write_lstr(perf_string, sts);
    if (!sts.ok())
	fprintf(stderr, "Error writing performance string: %s\n",sts.msg());

    msg.close_write(sts);
}

void handle_profiler_start(IPC_MSG &msg)
{
    STS sts;
    int do_tc = 0;
    int do_tpa = 0;

    sts.clear();
    msg.read(do_tpa,sts);
    if (!sts.ok())
	fprintf(stderr, "Error reading tpa number: %s\n",sts.msg());

    sts.clear();
    msg.read(do_tc,sts);
    if (!sts.ok())
	fprintf(stderr, "Error reading tc number: %s\n",sts.msg());

    msg.close_read(sts);

    sts.clear();
    msg.reply(STS_OK,sts);
    if (!sts.ok())
	fprintf(stderr, "Error replying to PROFILER START command: %s\n",sts.msg());

    EAL_profiler_start( do_tpa, do_tc, sts );

    msg.close_write(sts);
}

void handle_profiler_stop(IPC_MSG &msg)
{
    STS sts;

    sts.clear();
    msg.reply(STS_OK,sts);
    if (!sts.ok())
	fprintf(stderr, "Error replying to PROFILER STOP command: %s\n",sts.msg());

    EAL_profiler_stop(sts);

    msg.close_write(sts);
}

void handle_profiler_transfer(IPC_MSG &msg)
{
    STS sts;
    char profile_name[BUFSIZ] = "";
    
    //read the program name
    sts.clear();
    msg.read_lstr_buff(profile_name,BUFSIZ,sts);
    if (!sts.ok())
	fprintf(stderr, "Error reading the profile name: %s\n",sts.msg());
	        
    msg.close_read(sts);

    //reply to the socket communication
    sts.clear();
    msg.reply(STS_OK,sts);
    if (!sts.ok())
	fprintf(stderr, "Error replying to PROFILE TRANSFER command:%s\n",sts.msg());

    //call EAL library here
    EAL_profiler_transfer(profile_name, sts);

    msg.close_write(sts);
}

void handle_profiler_reset(IPC_MSG &msg)
{
    STS sts;

    sts.clear();
    msg.reply(STS_OK,sts);
    if (!sts.ok())
	fprintf(stderr, "Error replying to PROFILER RESET command: %s\n",sts.msg());

    EAL_profiler_reset(sts);

    msg.close_write(sts);
}

void handle_get_num_active_obj(IPC_MSG &msg)
{
    STS sts;
    int which_active_object = 0;
    int num_active_objects = 0;

    sts.clear();
    msg.read(which_active_object,sts);
    if (!sts.ok())
	fprintf(stderr, "Error reading active object type: %s\n",sts.msg());

    msg.close_read(sts);

    //reply to the socket connection
    sts.clear();
    msg.reply(STS_OK,sts);
    if (!sts.ok())
	fprintf(stderr, "Error replying to GET NUM ACTIVE OBJ command: %s\n",sts.msg());

    num_active_objects = EAL_get_num_active_objects((EVX_ACTIVEOBJECT_TYPE)which_active_object, sts);

    msg.write(num_active_objects,sts);
    if (!sts.ok())
	fprintf(stderr, "Error writing number of active objects: %s\n",sts.msg());
    msg.close_write(sts);
}

void handle_return_active_obj(IPC_MSG &msg)
{
    STS sts;
    int active_object_type = 0;
    int which_active_object = 0;
    char *active_obj_name = NULL;

    sts.clear();
    msg.read(active_object_type,sts);
    if (!sts.ok())
	fprintf(stderr, "Error reading active object type: %s\n",sts.msg());

    sts.clear();
    msg.read(which_active_object,sts);
    if (!sts.ok())
	fprintf(stderr, "Error reading which active object: %s\n",sts.msg());

    msg.close_read(sts);

    sts.clear();
    msg.reply(STS_OK,sts);
    if (!sts.ok())
	fprintf(stderr, "Error replying to RETURN ACTIVE OBJECT command: %s\n",sts.msg());

    //Call EAL function.
    //Need to cast because msg.read and msg.write_lstr require int and char *, not enum and const char *
    active_obj_name = (char *)EAL_return_active_objects((EVX_ACTIVEOBJECT_TYPE)active_object_type, which_active_object, sts);

    sts.clear();
    msg.write_lstr(active_obj_name, sts);
    if (!sts.ok())
	fprintf(stderr, "Error writing Active object name: %s\n",sts.msg());

    msg.close_write(sts);
}

void handle_get_active_obj(IPC_MSG &msg)
{
    STS sts;
    int active_object_type = 0;
    char *active_obj_name = NULL;

    sts.clear();
    msg.read(active_object_type,sts);
    if (!sts.ok())
	fprintf(stderr, "Error reading active object type: %s\n",sts.msg());

    msg.close_read(sts);

    sts.clear();
    msg.reply(STS_OK,sts);
    if (!sts.ok())
	fprintf(stderr, "Error replying to GET ACTIVE OBJECT command: %s\n",sts.msg());

    //Call EAL function.
    //Need to cast because msg.read and msg.write_lstr require int and char *, not enum and const char *
    active_obj_name = (char *)EAL_get_active_object((EVX_ACTIVEOBJECT_TYPE)active_object_type, sts);

    sts.clear();
    msg.write_lstr(active_obj_name, sts);
    if (!sts.ok())
	fprintf(stderr, "Error writing Active object name: %s\n",sts.msg());

    msg.close_write(sts);
}

void handle_set_active_obj(IPC_MSG &msg)
{
    STS sts;
    int active_object_type = 0;
    char active_obj_name[BUFSIZ] = "";

    sts.clear();
    msg.read(active_object_type,sts);
    if (!sts.ok())
	fprintf(stderr, "Error reading active object type: %s\n",sts.msg());

    //read the tool name
    sts.clear();
    msg.read_lstr_buff(active_obj_name,BUFSIZ,sts);
    if (!sts.ok())
	fprintf(stderr, "Error reading the active object string: %s\n",sts.msg());

    msg.close_read(sts);

    //reply to the socket connection
    sts.clear();
    msg.reply(STS_OK,sts);
    if (!sts.ok())
	fprintf(stderr, "Error replying to SET ACTIVE OBJ command: %s\n",sts.msg());

    EAL_set_active_object((EVX_ACTIVEOBJECT_TYPE)active_object_type, active_obj_name, sts);

    msg.close_write(sts); 
}

void handle_set_sample_freq(IPC_MSG &msg)
{
    STS sts;
    char sample_freq_value[BUFSIZ] = "";

    //read the samle value
    sts.clear();
    msg.read_lstr_buff(sample_freq_value,BUFSIZ,sts);
    if (!sts.ok())
	fprintf(stderr, "Error reading the sample freq value string: %s\n",sts.msg());

    msg.close_read(sts);

    sts.clear();
    msg.reply(STS_OK,sts);
    if (!sts.ok())
	fprintf(stderr, "Error replying to SET SAMPLE FREQ command: %s\n",sts.msg());

    EAL_set_sample_freq(sample_freq_value, sts);

    msg.close_write(sts); 
}

void handle_get_sample_freq(IPC_MSG &msg)
{
    STS sts;
    char *get_sample_freq = NULL;

    sts.clear();
    msg.reply(STS_OK,sts);
    if (!sts.ok())
	fprintf(stderr, "Error replying to GET SAMPLE FREQ command: %s\n",sts.msg());

    //Call EAL function.
    //Need to cast because msg.read and msg.write_lstr require int and char *, not enum and const char *
    get_sample_freq = (char *)EAL_get_sample_freq(sts);

    sts.clear();
    msg.write_lstr(get_sample_freq, sts);
    if (!sts.ok())
	fprintf(stderr, "Error writing Sample Frequency: %s\n",sts.msg());

    msg.close_write(sts);
}

void handle_set_sample_freq_for_dlog(IPC_MSG &msg)
{
    STS sts;
    char sample_freq_value[BUFSIZ] = "";
    int DlogIndex;

    // read dlog stream index
    sts.clear();
    msg.read(DlogIndex, sts);
    if (!sts.ok())
	fprintf(stderr,"Error reading DlogIndex: %s\n",sts.msg()); 

    //read the sample value
    sts.clear();
    msg.read_lstr_buff(sample_freq_value,BUFSIZ,sts);
    if (!sts.ok())
       fprintf(stderr, "Error reading the sample freq _stream_ value string: %s\n",sts.msg());

    msg.close_read(sts);

    sts.clear();
    msg.reply(STS_OK,sts);
    if (!sts.ok())
       fprintf(stderr, "Error replying to SET SAMPLE FREQ DLOG command: %s\n",sts.msg());

    EAL_set_sample_freq_for_dlog(DlogIndex, sample_freq_value, sts);

    msg.close_write(sts); 
}

void handle_get_sample_freq_for_dlog(IPC_MSG &msg)
{
    STS sts;
    char *get_sample_freq = NULL;
    int DlogIndex;

    // read dlog stream index
    sts.clear();
    msg.read(DlogIndex, sts);
    if (!sts.ok())
	fprintf(stderr,"Error reading DlogIndex: %s\n",sts.msg()); 

    msg.close_read(sts);

    sts.clear();
    msg.reply(STS_OK,sts);
    if (!sts.ok())
	fprintf(stderr, "Error replying to GET SAMPLE FREQ DLOG command: %s\n",sts.msg());


    //Call EAL function.
    //Need to cast because msg.read and msg.write_lstr require int and char *, not enum and const char *
    get_sample_freq = (char *)EAL_get_sample_freq_for_dlog(DlogIndex, sts);

    sts.clear();
    msg.write_lstr(get_sample_freq, sts);
    if (!sts.ok())
	fprintf(stderr, "Error writing Sample Frequency: %s\n",sts.msg());

    msg.close_write(sts);
}

void handle_set_testid_for_dlog(IPC_MSG &msg)
{
    STS sts;
    char test_id_value[BUFSIZ] = "";
    int DlogIndex;

    // read dlog stream index
    sts.clear();
    msg.read(DlogIndex, sts);
    if (!sts.ok())
	fprintf(stderr,"Error reading DlogIndex: %s\n",sts.msg()); 

    //read the testid value
    sts.clear();
    msg.read_lstr_buff(test_id_value,BUFSIZ,sts);
    if (!sts.ok())
       fprintf(stderr, "Error reading the  test_id value string: %s\n",sts.msg());

    msg.close_read(sts);

    sts.clear();
    msg.reply(STS_OK,sts);
    if (!sts.ok())
       fprintf(stderr, "Error replying to SET TESTID DLOG command: %s\n",sts.msg());

    EAL_set_testid_filter(DlogIndex, test_id_value, sts);

    msg.close_write(sts); 
}

void handle_get_testid_for_dlog(IPC_MSG &msg)
{
    STS sts;
    char *get_testid = NULL;
    int DlogIndex;
    int displayMode;

    // read dlog stream index
    sts.clear();
    msg.read(DlogIndex, sts);
    if (!sts.ok())
	fprintf(stderr,"Error reading DlogIndex: %s\n",sts.msg()); 

    // read displayMode 
    sts.clear();
    msg.read(displayMode, sts);
    if (!sts.ok())
	fprintf(stderr,"Error reading DisplayMode: %s\n",sts.msg()); 

    msg.close_read(sts);

    sts.clear();
    msg.reply(STS_OK,sts);
    if (!sts.ok())
	fprintf(stderr, "Error replying to GET TESTID DLOG command: %s\n",sts.msg());


    //Call EAL function.
    //Need to cast because msg.read and msg.write_lstr require int and char *, not enum and const char *
    get_testid = (char *)EAL_get_testid_filter(DlogIndex, displayMode, sts);


    sts.clear();
    msg.write_lstr(get_testid, sts);
    if (!sts.ok())
	fprintf(stderr, "Error writing testid: %s\n",sts.msg());

    msg.close_write(sts);
}


void handle_set_file_freq_for_dlog(IPC_MSG &msg)
{
    STS sts;
    char ff_value[BUFSIZ] = "";
    int DlogIndex;

    // read dlog stream index
    sts.clear();
    msg.read(DlogIndex, sts);
    if (!sts.ok())
	fprintf(stderr,"Error reading DlogIndex: %s\n",sts.msg()); 

    //read the file frequency value
    sts.clear();
    msg.read_lstr_buff(ff_value,BUFSIZ,sts);
    if (!sts.ok())
       fprintf(stderr, "Error reading the  file_freq value string: %s\n",sts.msg());

    msg.close_read(sts);

    sts.clear();
    msg.reply(STS_OK,sts);
    if (!sts.ok())
       fprintf(stderr, "Error replying to SET FILE FREQ DLOG command: %s\n",sts.msg());


    EAL_set_dlg_file_frequency(DlogIndex, ff_value, sts);

    msg.close_write(sts); 
}

void handle_get_file_freq_for_dlog(IPC_MSG &msg)
{
    STS sts;
    char *get_file_freq = NULL;
    int DlogIndex;
    int displayMode;

    // read dlog stream index
    sts.clear();
    msg.read(DlogIndex, sts);
    if (!sts.ok())
	fprintf(stderr,"Error reading DlogIndex: %s\n",sts.msg()); 

    // read displayMode
    sts.clear();
    msg.read(displayMode, sts);
    if (!sts.ok())
	fprintf(stderr,"Error reading displayMode: %s\n",sts.msg()); 

    msg.close_read(sts);

    sts.clear();
    msg.reply(STS_OK,sts);
    if (!sts.ok())
	fprintf(stderr, "Error replying to GET FILE FREQ DLOG command: %s\n",sts.msg());

    //Call EAL function.
    //Need to cast because msg.read and msg.write_lstr require int and char *, not enum and const char *
    get_file_freq = (char *)EAL_get_dlg_file_frequency(DlogIndex, displayMode, sts);

    sts.clear();
    msg.write_lstr(get_file_freq, sts);
    if (!sts.ok())
	fprintf(stderr, "Error writing file_frequency: %s\n",sts.msg());

    msg.close_write(sts);
}

void handle_get_file_dest_for_dlog(IPC_MSG &msg)
{
    STS sts;
    char *get_file_dest = NULL;
    int DlogIndex;
    int displayMode; 

    // read dlog stream index
    sts.clear();
    msg.read(DlogIndex, sts);
    if (!sts.ok())
	fprintf(stderr,"Error reading DlogIndex: %s\n",sts.msg()); 

    // read  display mode
    sts.clear();
    msg.read(displayMode, sts);
    if (!sts.ok())
	fprintf(stderr,"Error reading displayMode: %s\n",sts.msg()); 

    msg.close_read(sts);

    sts.clear();
    msg.reply(STS_OK,sts);
    if (!sts.ok())
	fprintf(stderr, "Error replying to GET FILE DEST DLOG command: %s\n",sts.msg());

    //Call EAL function.
    //Need to cast because msg.read and msg.write_lstr require int and char *, not enum and const char *
    get_file_dest = (char *)EAL_get_dlg_file_destination(DlogIndex, displayMode, sts);


    sts.clear();
    msg.write_lstr(get_file_dest, sts);
    if (!sts.ok())
	fprintf(stderr, "Error writing file_destination: %s\n",sts.msg());

    msg.close_write(sts);
}

void handle_set_file_dest_for_dlog(IPC_MSG &msg)
{
    STS sts;
    char fd_value[BUFSIZ] = "";
    int DlogIndex;

    // read dlog stream index
    sts.clear();
    msg.read(DlogIndex, sts);
    if (!sts.ok())
	fprintf(stderr,"Error reading DlogIndex: %s\n",sts.msg()); 

    //read the file destination value
    sts.clear();
    msg.read_lstr_buff(fd_value,BUFSIZ,sts);
    if (!sts.ok())
       fprintf(stderr, "Error reading the  file_dest value string: %s\n",sts.msg());

    msg.close_read(sts);

    sts.clear();
    msg.reply(STS_OK,sts);
    if (!sts.ok())
       fprintf(stderr, "Error replying to SET FILE DEST DLOG command: %s\n",sts.msg());

    EAL_set_dlg_file_destination(DlogIndex, fd_value, sts);
    msg.close_write(sts); 
}

void handle_get_type_for_dlog(IPC_MSG &msg)
{
    STS sts;
    int DlogIndex;

    // read dlog stream index
    sts.clear();
    msg.read(DlogIndex, sts);
    if (!sts.ok())
	fprintf(stderr,"Error reading DlogIndex: %s\n",sts.msg()); 

    msg.close_read(sts);

    sts.clear();
    msg.reply(STS_OK,sts);
    if (!sts.ok())
	fprintf(stderr, "Error replying to GET TYPE DLOG command: %s\n",sts.msg());

    // Call EAL function.
    char *type = (char *)EAL_get_dlg_type(DlogIndex, sts);


    sts.clear();
    msg.write_lstr(type, sts);
    if (!sts.ok())
	fprintf(stderr, "Error writing type: %s\n",sts.msg());

    msg.close_write(sts);
}

void handle_set_type_for_dlog(IPC_MSG &msg)
{
    STS sts;
    int DlogIndex;

    // read dlog stream index
    sts.clear();
    msg.read(DlogIndex, sts);
    if (!sts.ok())
	fprintf(stderr,"Error reading DlogIndex: %s\n",sts.msg()); 

    // read the type value
    sts.clear();
    char type[BUFSIZ] = "";
    msg.read_lstr_buff(type, BUFSIZ, sts);
    if (!sts.ok())
       fprintf(stderr, "Error reading the type value string: %s\n",sts.msg());

    msg.close_read(sts);

    sts.clear();
    msg.reply(STS_OK,sts);
    if (!sts.ok())
       fprintf(stderr, "Error replying to SET TYPE DLOG command: %s\n",sts.msg());


    EAL_set_dlg_type(DlogIndex, type, sts);
    msg.close_write(sts); 
}


void handle_set_func_failcount(IPC_MSG &msg)
{
    STS sts;
    char func_failcount_value[BUFSIZ] = "";

    //read the samle value
    sts.clear();
    msg.read_lstr_buff(func_failcount_value,BUFSIZ,sts);
    if (!sts.ok())
	fprintf(stderr, "Error reading the function failcount value string: %s\n",sts.msg());

    msg.close_read(sts);

    sts.clear();
    msg.reply(STS_OK,sts);
    if (!sts.ok())
	fprintf(stderr, "Error replying to SET FUNC FAILCOUNT command: %s\n",sts.msg());


    EAL_set_function_failcount(func_failcount_value, sts);

    msg.close_write(sts); 
}

void handle_get_func_failcount(IPC_MSG &msg)
{
    STS sts;
    char *get_func_failcount = NULL;

    sts.clear();
    msg.reply(STS_OK,sts);
    if (!sts.ok())
	fprintf(stderr, "Error replying to GET FUNC FAILCOUNT command: %s\n",sts.msg());

    //Call EAL function.
    //Need to cast because msg.read and msg.write_lstr require int and char *, not enum and const char *
    get_func_failcount = (char *)EAL_get_function_failcount(sts);

    sts.clear();
    msg.write_lstr(get_func_failcount, sts);
    if (!sts.ok())
	fprintf(stderr, "Error writing Function Failcount: %s\n",sts.msg());

    msg.close_write(sts);
}

void handle_set_scan_failcount(IPC_MSG &msg)
{
    STS sts;
    char scan_failcount_value[BUFSIZ] = "";

    //read the samle value
    sts.clear();
    msg.read_lstr_buff(scan_failcount_value,BUFSIZ,sts);
    if (!sts.ok())
	fprintf(stderr, "Error reading the scan failcount value string: %s\n",sts.msg());

    msg.close_read(sts);

    sts.clear();
    msg.reply(STS_OK,sts);
    if (!sts.ok())
	fprintf(stderr, "Error replying to SET SCAN FAILCOUNT command: %s\n",sts.msg());


    EAL_set_scan_failcount(scan_failcount_value, sts);

    msg.close_write(sts); 
}

void handle_get_scan_failcount(IPC_MSG &msg)
{
    STS sts;
    char *get_scan_failcount = NULL;

    sts.clear();
    msg.reply(STS_OK,sts);
    if (!sts.ok())
	fprintf(stderr, "Error replying to GET FUNC FAILCOUNT command: %s\n",sts.msg());

    //Call EAL function.
    //Need to cast because msg.read and msg.write_lstr require int and char *, not enum and const char *
    get_scan_failcount = (char *)EAL_get_scan_failcount(sts);

    sts.clear();
    msg.write_lstr(get_scan_failcount, sts);
    if (!sts.ok())
	fprintf(stderr, "Error writing Scan Failcount: %s\n",sts.msg());

    msg.close_write(sts);
}

void handle_set_before_failcount(IPC_MSG &msg)
{
    STS sts;
    char before_failcount_value[BUFSIZ] = "";

    //read the samle value
    sts.clear();
    msg.read_lstr_buff(before_failcount_value,BUFSIZ,sts);
    if (!sts.ok())
	fprintf(stderr, "Error reading the before failcount value string: %s\n",sts.msg());

    msg.close_read(sts);

    sts.clear();
    msg.reply(STS_OK,sts);
    if (!sts.ok())
	fprintf(stderr, "Error replying to SET BEFORE FAILCOUNT command: %s\n",sts.msg());


    EAL_set_before_failcount(before_failcount_value, sts);

    msg.close_write(sts); 
}

void handle_get_before_failcount(IPC_MSG &msg)
{
    STS sts;
    char *get_before_failcount = NULL;

    sts.clear();
    msg.reply(STS_OK,sts);
    if (!sts.ok())
	fprintf(stderr, "Error replying to GET BEFORE FAILCOUNT command: %s\n",sts.msg());

    //Call EAL function.
    //Need to cast because msg.read and msg.write_lstr require int and char *, not enum and const char *
    get_before_failcount = (char *)EAL_get_before_failcount(sts);

    sts.clear();
    msg.write_lstr(get_before_failcount, sts);
    if (!sts.ok())
	fprintf(stderr, "Error writing Function Failcount: %s\n",sts.msg());

    msg.close_write(sts);
}

void handle_set_after_failcount(IPC_MSG &msg)
{
    STS sts;
    char after_failcount_value[BUFSIZ] = "";

    //read the samle value
    sts.clear();
    msg.read_lstr_buff(after_failcount_value,BUFSIZ,sts);
    if (!sts.ok())
	fprintf(stderr, "Error reading the after failcount value string: %s\n",sts.msg());

    msg.close_read(sts);

    sts.clear();
    msg.reply(STS_OK,sts);
    if (!sts.ok())
	fprintf(stderr, "Error replying to SET AFTER FAILCOUNT command: %s\n",sts.msg());

    EAL_set_after_failcount(after_failcount_value, sts);

    msg.close_write(sts); 
}

void handle_get_after_failcount(IPC_MSG &msg)
{
    STS sts;
    char *get_after_failcount = NULL;

    sts.clear();
    msg.reply(STS_OK,sts);
    if (!sts.ok())
	fprintf(stderr, "Error replying to GET AFTER FAILCOUNT command: %s\n",sts.msg());

    //Call EAL function.
    //Need to cast because msg.read and msg.write_lstr require int and char *, not enum and const char *
    get_after_failcount = (char *)EAL_get_after_failcount(sts);

    sts.clear();
    msg.write_lstr(get_after_failcount, sts);
    if (!sts.ok())
	fprintf(stderr, "Error writing Function Failcount: %s\n",sts.msg());

    msg.close_write(sts);
}

void handle_set_default_datalog(IPC_MSG &msg)
{
    STS sts;
    int on_off = 0;
    int imm_buff = 0;

    sts.clear();
    msg.read(on_off,sts);
    if (!sts.ok())
	fprintf(stderr, "Error reading on_off state: %s\n",sts.msg());

    sts.clear();
    msg.read(imm_buff,sts);
    if (!sts.ok())
	fprintf(stderr, "Error reading imm_buff state: %s\n",sts.msg());

    msg.close_read(sts);

    sts.clear();
    msg.reply(STS_OK,sts);
    if (!sts.ok())
	fprintf(stderr, "Error replying to SET DEFAULT DATALOG command: %s\n",sts.msg());

    EAL_set_default_datalog(on_off, imm_buff, sts);

    msg.close_write(sts);
}

void handle_get_default_datalog(IPC_MSG &msg)
{
    STS sts;
    int datalog_state = 0;

    //close read, no data to read
    msg.close_read(sts);

    //reply to the socket connection
    sts.clear();
    msg.reply(STS_OK,sts);
    if (!sts.ok())
      fprintf(stderr, "Error replying to get default datalog: %s\n",sts.msg());

    //call EAL, get result
    datalog_state = EAL_get_default_datalog(sts);
    msg.write(datalog_state,sts);
    if (!sts.ok())
	fprintf(stderr, "Error writing datalog state: %s\n",sts.msg());
    msg.close_write(sts);
}

void handle_get_dflt_datalog_before(IPC_MSG &msg)
{
    STS sts;
    int datalog_state = 0;

    //close read, no data to read
    msg.close_read(sts);

    //reply to the socket connection
    sts.clear();
    msg.reply(STS_OK,sts);
    if (!sts.ok())
      fprintf(stderr, "Error replying to get default datalog before: %s\n",sts.msg());

    //call EAL, get result
    datalog_state = EAL_get_default_datalog_before(sts);
    msg.write(datalog_state,sts);
    if (!sts.ok())
	fprintf(stderr, "Error writing datalog state: %s\n",sts.msg());
    msg.close_write(sts);
}

void handle_set_datalog_string(IPC_MSG &msg)
{
    STS sts;
    int dlog_row = 0;
    int dlog_col = 0;
    char dlog_string[BUFSIZ] = "";

    sts.clear();
    msg.read(dlog_row,sts);
    if (!sts.ok())
	fprintf(stderr, "Error reading datalog row: %s\n",sts.msg());

    sts.clear();
    msg.read(dlog_col,sts);
    if (!sts.ok())
	fprintf(stderr, "Error reading datalog column: %s\n",sts.msg());

    sts.clear();
    msg.read_lstr_buff(dlog_string,BUFSIZ,sts);
    if (!sts.ok())
	fprintf(stderr, "Error reading the datalog string: %s\n",sts.msg());

    msg.close_read(sts);

    sts.clear();
    msg.reply(STS_OK,sts);
    if (!sts.ok())
	fprintf(stderr, "Error replying to SET DATALOG STRING command: %s\n",sts.msg());


    EAL_set_datalog_string(dlog_row, dlog_col, dlog_string, sts);

    msg.close_write(sts); 
}

void handle_get_datalog_string(IPC_MSG &msg)
{
    STS sts;
    int dlog_row = 0;
    int dlog_col = 0;
    int displayMode = 0;
    char *datalog_string = NULL;

    sts.clear();
    msg.read(dlog_row,sts);
    if (!sts.ok())
	fprintf(stderr, "Error reading datalog row: %s\n",sts.msg());

    sts.clear();
    msg.read(dlog_col,sts);
    if (!sts.ok())
	fprintf(stderr, "Error reading datalog column: %s\n",sts.msg());

    sts.clear();
    msg.read(displayMode,sts);
    if (!sts.ok())
	fprintf(stderr, "Error reading datalog column: %s\n",sts.msg());

    msg.close_read(sts);

    sts.clear();
    msg.reply(STS_OK,sts);
    if (!sts.ok())
	fprintf(stderr, "Error replying to GET DATALOG STRING command: %s\n",sts.msg());

    //Call EAL function.
    //Need to cast because msg.read and msg.write_lstr require int and char *, not enum and const char *
    datalog_string = (char *)EAL_get_datalog_string(dlog_row, dlog_col, displayMode, sts);

    sts.clear();
    msg.write_lstr(datalog_string, sts);
    if (!sts.ok())
	fprintf(stderr, "Error writing Datalog String: %s\n",sts.msg());

    msg.close_write(sts);
}

void handle_get_num_datalogs(IPC_MSG &msg)
{
    STS sts;
    int num_datalogs = 0;

    //close read, no data to read
    msg.close_read(sts);

    //reply to the socket connection
    sts.clear();
    msg.reply(STS_OK,sts);
    if (!sts.ok())
      fprintf(stderr, "Error replying to get num datalogs: %s\n",sts.msg());

    //call EAL, get result
    num_datalogs = EAL_get_num_datalogs(sts);
    msg.write(num_datalogs,sts);
    if (!sts.ok())
	fprintf(stderr, "Error writing number of datalogs: %s\n",sts.msg());
    msg.close_write(sts);
}

void handle_delete_EIM(IPC_MSG& msg)
{
    STS sts;
    char current_EIM[BUFSIZ] = "";
    char delete_EIM[BUFSIZ] = "";
    BOOL bool_result = FALSE;

    //read the current EIM
    sts.clear();
    msg.read_lstr_buff(current_EIM,BUFSIZ,sts);
    if (!sts.ok())
	fprintf(stderr, "Error reading the current EIM: %s\n",sts.msg());

    //read the EIM to delete
    sts.clear();
    msg.read_lstr_buff(delete_EIM,BUFSIZ,sts);
    if (!sts.ok())
	fprintf(stderr, "Error reading the EIM to delete: %s\n",sts.msg());

    msg.close_read(sts);

    //reply to the socket connection
    sts.clear();
    msg.reply(STS_OK,sts);
    if (!sts.ok())
	fprintf(stderr, "Error replying to DELETE EIM command: %s\n",sts.msg());

    //save the program using EAL lib, get bool_result or set it to NO
    EAL_delete_EIM(current_EIM, delete_EIM, sts);
    bool_result = FALSE;
    msg.write_data(&bool_result, sizeof(bool_result),sts);
    msg.close_write(sts);   
}

void handle_get_num_EIM_methods(IPC_MSG& msg)
{
    STS sts;
    int num_methods = 0;

    //close read, no data to read
    msg.close_read(sts);

    //reply to the socket connection
    sts.clear();
    msg.reply(STS_OK,sts);
    if (!sts.ok())
      fprintf(stderr, "Error replying to get num EIM methods: %s\n",sts.msg());

    //call EAL, get result
    num_methods = EAL_get_num_EIM_methods(sts);
    msg.write(num_methods,sts);
    if (!sts.ok())
	fprintf(stderr, "Error writing number of methods: %s\n",sts.msg());
    msg.close_write(sts);
}

void handle_get_EIM_method(IPC_MSG& msg)
{
    STS sts;
    int number = 0;
    char *the_method = NULL;

    sts.clear();
    msg.read(number,sts);
    if (!sts.ok())
	fprintf(stderr, "Error reading number: %s\n",sts.msg());

    msg.close_read(sts);

    sts.clear();
    msg.reply(STS_OK,sts);
    if (!sts.ok())
	fprintf(stderr, "Error replying to GET EIM METHOD command: %s\n",sts.msg());

    //Call EAL function.
    //Need to cast because msg.read and msg.write_lstr require int and char *, not enum and const char *
    the_method = (char *)EAL_get_EIM_method(number, sts);

    sts.clear();
    msg.write_lstr(the_method, sts);
    if (!sts.ok())
	fprintf(stderr, "Error writing Method String: %s\n",sts.msg());

    msg.close_write(sts);
}

void handle_get_num_EIM_objects(IPC_MSG& msg)
{
    STS sts;
    int num_objects = 0;

    //close read, no data to read
    msg.close_read(sts);

    //reply to the socket connection
    sts.clear();
    msg.reply(STS_OK,sts);
    if (!sts.ok())
      fprintf(stderr, "Error replying to get num EIM objects: %s\n",sts.msg());

    //call EAL, get result
    num_objects = EAL_get_num_EIM_objects(sts);
    msg.write(num_objects,sts);
    if (!sts.ok())
	fprintf(stderr, "Error writing number of objects: %s\n",sts.msg());
    msg.close_write(sts);
}

void handle_get_EIM_object(IPC_MSG& msg)
{
    STS sts;
    int number = 0;
    char *the_object = NULL;

    sts.clear();
    msg.read(number,sts);
    if (!sts.ok())
	fprintf(stderr, "Error reading number: %s\n",sts.msg());

    msg.close_read(sts);

    sts.clear();
    msg.reply(STS_OK,sts);
    if (!sts.ok())
	fprintf(stderr, "Error replying to GET EIM OBJECT command: %s\n",sts.msg());

    //Call EAL function.
    //Need to cast because msg.read and msg.write_lstr require int and char *, not enum and const char *
    the_object = (char *)EAL_get_EIM_object(number, sts);

    sts.clear();
    msg.write_lstr(the_object, sts);
    if (!sts.ok())
	fprintf(stderr, "Error writing Object String: %s\n",sts.msg());

    msg.close_write(sts);
}

void handle_get_num_current_EIM_methods(IPC_MSG& msg)
{
    STS sts;
    int num_selected = 0;
    char current_EIM_object_name[BUFSIZ] = "";

    sts.clear();
    msg.read_lstr_buff(current_EIM_object_name,BUFSIZ,sts);
    if (!sts.ok())
	fprintf(stderr, "Error reading the current EIM: %s\n",sts.msg());
    msg.close_read(sts);

    //reply to the socket connection
    sts.clear();
    msg.reply(STS_OK,sts);
    if (!sts.ok())
      fprintf(stderr, "Error replying to get num current EIM methods: %s\n",sts.msg());

    //call EAL, get result
    num_selected = EAL_get_num_current_EIM_methods( current_EIM_object_name, sts );
    msg.write(num_selected,sts);
    if (!sts.ok())
	fprintf(stderr, "Error writing number of selected: %s\n",sts.msg());
    msg.close_write(sts);
}

void handle_get_EIM_selected(IPC_MSG& msg)
{
    STS sts;
    int number = 0;
    char current_EIM_object_name[BUFSIZ] = "";
    char *the_selected = NULL;

    sts.clear();
    msg.read_lstr_buff(current_EIM_object_name,BUFSIZ,sts);
    if (!sts.ok())
	fprintf(stderr, "Error reading the current EIM: %s\n",sts.msg());

    sts.clear();
    msg.read(number,sts);
    if (!sts.ok())
	fprintf(stderr, "Error reading number: %s\n",sts.msg());

    msg.close_read(sts);

    sts.clear();
    msg.reply(STS_OK,sts);
    if (!sts.ok())
	fprintf(stderr, "Error replying to GET EIM SELECTED command: %s\n",sts.msg());

    //Call EAL function.
    //Need to cast because msg.read and msg.write_lstr require int and char *, not enum and const char *
    the_selected = (char *)EAL_get_EIM_selected(current_EIM_object_name, number, sts);

    sts.clear();
    msg.write_lstr(the_selected, sts);
    if (!sts.ok())
	fprintf(stderr, "Error writing Selected String: %s\n",sts.msg());

    msg.close_write(sts);
}

void handle_insert_EIM(IPC_MSG& msg)
{
    STS sts;
    char current_EIM[BUFSIZ] = "";
    char insert_EIM[BUFSIZ] = "";
    BOOL bool_result = FALSE;

    //read the current EIM
    sts.clear();
    msg.read_lstr_buff(current_EIM,BUFSIZ,sts);
    if (!sts.ok())
	fprintf(stderr, "Error reading the current EIM: %s\n",sts.msg());

    //read the EIM to insert
    sts.clear();
    msg.read_lstr_buff(insert_EIM,BUFSIZ,sts);
    if (!sts.ok())
	fprintf(stderr, "Error reading the EIM to insert: %s\n",sts.msg());

    msg.close_read(sts);

    //reply to the socket connection
    sts.clear();
    msg.reply(STS_OK,sts);
    if (!sts.ok())
	fprintf(stderr, "Error replying to INSERT EIM command: %s\n",sts.msg());

    //save the program using EAL lib, get bool_result or set it to NO
    EAL_insert_EIM(current_EIM, insert_EIM, sts);
    bool_result = FALSE;
    msg.write_data(&bool_result, sizeof(bool_result),sts);
    msg.close_write(sts);   
}


void handle_set_EIM_current_object(IPC_MSG& msg)
{
  STS sts;
  char current_EIM_object_name[BUFSIZ] = "";

  sts.clear();
  msg.read_lstr_buff(current_EIM_object_name, BUFSIZ, sts);
  if(!sts.ok())
    fprintf(stderr, "Error in SET_CURRENT_EIM reading the current EIM: %s\n",sts.msg());
  
  sts.clear();
  msg.close_read(sts);
  if(!sts.ok())
    fprintf(stderr, "Error SET_CURRENT_EIM close read: %s\n", sts.msg());

  //reply to socket connection
  sts.clear();
  msg.reply(STS_OK, sts);
  if(!sts.ok())
    fprintf(stderr, "Error SET_CURRENT_EIM reply: %s\n", sts.msg());

  //close socket
  sts.clear();
  msg.close_write(sts);
  if(!sts.ok())
    fprintf(stderr, "Error SET_CURENT_EIM close_write: %s\n", sts.msg());

  //Call EAL to set current EIM object
  sts.clear();
  EAL_set_EIM_current_object(current_EIM_object_name, sts );
  if(!sts.ok())
    fprintf(stderr, "Error in SET_CURREENT_EIM calling EAL: %s\n", sts.msg());
}


void handle_get_EIM_current_object(IPC_MSG& msg)
{
  STS sts;
  
  //close socket read
  sts.clear();
  msg.close_read(sts);
  if(!sts.ok())
    fprintf(stderr, "Error in GET_CURRENT_EIM close read: %s\n", sts.msg());

  //send reply down same socket.
  sts.clear();
  msg.reply(STS_OK, sts);
  if(!sts.ok())
    fprintf(stderr, "Error replying to GET_CURRENT_EIM: %s\n", sts.msg());

  //Call EAL to get current EIM object Name
  sts.clear();
  char * the_object = (char *) EAL_get_EIM_current_object(sts);
  if(!sts.ok())
    fprintf(stderr, "Error in GET_CURRENT_EIM calling EAL: %s\n", sts.msg());

  //send reply data
  sts.clear();
  msg.write_lstr(the_object, sts);
  if(!sts.ok())
    fprintf(stderr, "Error GET_CURRENT_EIM writing object string: %s\n", sts.msg());

  sts.clear();
  msg.close_write(sts);
  if(!sts.ok())
    fprintf(stderr, "Error GET_CURRENT_EIM close write: %s\n", sts.msg());
  
}


void handle_get_EIM_current_methods(IPC_MSG& msg)
{
  STS sts;
  int numberOfMethods = 0;
  int ii, jj;

  //read the number of methods from the socket.
  sts.clear();
  msg.read(numberOfMethods, sts);
  if(!sts.ok())
    fprintf(stderr, "Error in GET_CURRENT_METHODS reading number: %s\n", sts.msg());

  //close read
  sts.clear();
  msg.close_read(sts);
  if(!sts.ok())
    fprintf(stderr, "Error in GET_CURRENT_METHODS close read: %s\n", sts.msg());

  //get ready to reply
  sts.clear();
  msg.reply(STS_OK, sts);
  if(!sts.ok())
    fprintf(stderr, "Error in GET_CURRENT_METHODS reply: %s\n", sts.msg());

  char **method_list = NULL;
  if (numberOfMethods > 0) {	// Protect calling EAL_get_EIM_current_methods, when numberOfMethods == 0
    //create memory to hold array of method names
    method_list = new char *[numberOfMethods];
    for(jj=0; jj<numberOfMethods; jj++)
      method_list[jj] = new char[BUFSIZ];
 
    //Call EAL
    sts.clear();
    EAL_get_EIM_current_methods(method_list, sts);
    if(!sts.ok())
      fprintf(stderr, "Error in GET_CURRENT_METHODS EAL call: %s\n", sts.msg());
  }

  //send reply data
  for(ii=0; ii<numberOfMethods; ii++) {
    sts.clear();
    msg.write_lstr(method_list[ii], sts);
    if(!sts.ok())
      fprintf(stderr, "Error in GET_CURRENT_METHODS write data: %s\n", sts.msg());
  }

  //close write 
  sts.clear();
  msg.close_write(sts);
  if(!sts.ok())
    fprintf(stderr, "Error in GET_CURRENT_METHODS close write: %s\n", sts.msg());

  //delete memory
  if (method_list != NULL) {
    for(jj=0; jj<numberOfMethods; jj++)
      delete []method_list[jj];
    delete []method_list;
  }
}


void handle_delete_EIM_object(IPC_MSG &msg)
{
  STS sts;
  char current_EIM_object_name[BUFSIZ] = "";
  
  sts.clear();
  msg.read_lstr_buff(current_EIM_object_name,BUFSIZ,sts);
  if (!sts.ok())
    fprintf(stderr, "Error handle_delete_EIM_object read_lstr_buff: %s\n",sts.msg());
  
  //close read
  sts.clear();
  msg.close_read(sts);
  if(!sts.ok())
    fprintf(stderr, "Error handle_delete_EIM_object close_read: %s\n", sts.msg());
  
  //reply to socket
  sts.clear();
  msg.reply(STS_OK, sts);
  if(!sts.ok())
    fprintf(stderr, "Error handle_delete_EIM_object reply: %s\n", sts.msg());

  //call EAL
  EAL_delete_EIM_object(current_EIM_object_name, sts);
  if(!sts.ok())
    fprintf(stderr, "Error handle_delete_EIM_object calling EAL: %s\n", sts.msg());
  
  //close write
  sts.clear();
  msg.close_write(sts);
  if(!sts.ok())
    fprintf(stderr, "Error handle_delete_EIM_object close_write: %s\n", sts.msg());
}
  
void handle_set_expression(IPC_MSG &msg)
{
    STS sts;
    char expr_name[BUFSIZ] = "";
    char expr_value[BUFSIZ] = "";
    boolean another_status;

    //read the value
    sts.clear();
    msg.read_lstr_buff(expr_name,BUFSIZ,sts);
    if (!sts.ok())
        fprintf(stderr, "Error reading the expr_name string: %s\n",sts.msg());

    //read the value
    sts.clear();
    msg.read_lstr_buff(expr_value,BUFSIZ,sts);
    if (!sts.ok())
        fprintf(stderr, "Error reading the expr_value string: %s\n",sts.msg());

    msg.close_read(sts);

    sts.clear();
    msg.reply(STS_OK,sts);
    if (!sts.ok())
        fprintf(stderr, "Error replying to SET EXPRESSION command: %s\n",sts.msg());


    another_status = EAL_set_expression( expr_name, expr_value, sts);

    sts.clear();
    msg.write(another_status,sts);
    if (!sts.ok())
        fprintf(stderr, "Error writing status value: %s\n",sts.msg());

    msg.close_write(sts); 
}

void handle_get_expression(IPC_MSG &msg)
{
    STS sts;
    char expr_name[BUFSIZ] = "";
    //char expr_value[BUFSIZ] = "";
    char *expr_value = NULL;
    int display_type = 0;
    boolean another_status;

    //read the value
    sts.clear();
    msg.read_lstr_buff(expr_name,BUFSIZ,sts);
    if (!sts.ok())
        fprintf(stderr, "Error reading the expr_name string: %s\n",sts.msg());

    sts.clear();
    msg.read(display_type,sts);
    if (!sts.ok())
        fprintf(stderr, "Error reading display type: %s\n",sts.msg());

    msg.close_read(sts);

    sts.clear();
    msg.reply(STS_OK,sts);
    if (!sts.ok())
        fprintf(stderr, "Error replying to SET EXPRESSION command: %s\n",sts.msg());

    
    another_status = EAL_get_expression( expr_name, (ev_ExprDisplayMode)display_type, (const char *&)expr_value, sts);

    sts.clear();
    msg.write_lstr(expr_value, sts);
    if (!sts.ok())
        fprintf(stderr, "Error writing expr_value: %s\n",sts.msg());

    msg.write(another_status,sts);
    if (!sts.ok())
        fprintf(stderr, "Error writing status value: %s\n",sts.msg());

    msg.close_write(sts); 
}

  

void handle_get_summary(IPC_MSG &msg)
{
    STS sts;
    int summary_type = 0;
    boolean state;

    sts.clear();
    msg.read(summary_type,sts);
    if (!sts.ok())
	fprintf(stderr, "Error reading summary type: %s\n",sts.msg());

    msg.close_read(sts);

    sts.clear();
    msg.reply(STS_OK,sts);
    if (!sts.ok())
	fprintf(stderr, "Error replying to GET SUMMARY command: %s\n",sts.msg());


    state = EAL_get_summary(( EVX_SUMMARY_TYPE)summary_type, sts );

    msg.write(state,sts);
    if (!sts.ok())
	fprintf(stderr, "Error writing state value: %s\n",sts.msg());

    msg.close_write(sts); 
}

void handle_set_summary(IPC_MSG &msg)
{
    STS sts;
    int summary_type = 0;
    boolean state;

    sts.clear();
    msg.read(summary_type,sts);
    if (!sts.ok())
	fprintf(stderr, "Error reading summary type: %s\n",sts.msg());

    sts.clear();
    msg.read(state,sts);
    if (!sts.ok())
	fprintf(stderr, "Error reading state: %s\n",sts.msg());

    msg.close_read(sts); //shah

    sts.clear(); //shah
    msg.reply(STS_OK,sts);  //shah
    if (!sts.ok())   //shah
      fprintf(stderr, "Error replying to GET SUMMARY command: %s\n",sts.msg()); //shah

    EAL_set_summary(( EVX_SUMMARY_TYPE)summary_type, state, sts );
    //close write 
    sts.clear();
    msg.close_write(sts);
    // if(!sts.ok())
    //  fprintf(stderr, "Error in SET SUMMARY close write: %s\n", sts.msg());
}

void handle_set_summary_type(IPC_MSG &msg)
{
    STS sts;
    int summary_type = 0;
    boolean state;

    sts.clear();
    msg.read(summary_type,sts);
    if (!sts.ok())
	fprintf(stderr, "Error reading summary qa type: %s\n",sts.msg());


    msg.close_read(sts); //shah

    sts.clear();
    msg.reply(STS_OK,sts);
    if (!sts.ok())
        fprintf(stderr, "Error replying to set summary qa type: %s\n",sts.msg());

    EAL_set_summary_type(( EVX_SUMMARY_QA_PROD )summary_type, sts );

    sts.clear();
    msg.close_write(sts);
}

void handle_get_num_dlog_format(IPC_MSG &msg)
{
    STS sts;
    int num_dlogs = 0;

    //close read, no data to read
    msg.close_read(sts);

    //reply to the socket connection
    sts.clear();
    msg.reply(STS_OK,sts);
    if (!sts.ok())
      fprintf(stderr, "Error replying to get num dlog format: %s\n",sts.msg());

    //call EAL, get result
    num_dlogs = EAL_get_num_dlog_format(sts);
    msg.write(num_dlogs,sts);
    if (!sts.ok())
	fprintf(stderr, "Error writing number of datalogs: %s\n",sts.msg());
    msg.close_write(sts);
}

void handle_get_dlog_format(IPC_MSG &msg)
{
    STS sts;
    int num_dlogs = 0;
    char *datalog_format = NULL;

    sts.clear();
    msg.read(num_dlogs,sts);
    if (!sts.ok())
	fprintf(stderr, "Error reading number of dlogs: %s\n",sts.msg());

    msg.close_read(sts);

    sts.clear();
    msg.reply(STS_OK,sts);
    if (!sts.ok())
	fprintf(stderr, "Error replying to GET DLOG FORMAT command: %s\n",sts.msg());

    //Call EAL function.
    //Need to cast because msg.read and msg.write_lstr require int and char *, not enum and const char *
    datalog_format = (char *)EAL_get_dlog_format(num_dlogs, sts);

    sts.clear();
    msg.write_lstr(datalog_format, sts);
    if (!sts.ok())
	fprintf(stderr, "Error writing Dlog Format: %s\n",sts.msg());

    msg.close_write(sts);
}

void handle_get_num_dlog_attributes(IPC_MSG &msg)
{
    STS sts;
    int column = 0;
    int num_dlog_attributes = 0;

    sts.clear();
    msg.read(column,sts);
    if (!sts.ok())
        fprintf(stderr, "Error reading row: %s\n",sts.msg());

    msg.close_read(sts);

    sts.clear();
    msg.reply(STS_OK,sts);
    if (!sts.ok())
	fprintf(stderr, "Error replying to GET NUM DLOG ATTRIBUTES command: %s\n",sts.msg());

    //Call EAL function.
    num_dlog_attributes = EAL_get_num_dlog_attributes(column, sts);

    sts.clear();
    msg.write(num_dlog_attributes, sts);
    if (!sts.ok())
	fprintf(stderr, "Error writing num dlog attributes: %s\n",sts.msg());

    msg.close_write(sts);
}

void handle_get_dlog_attribute_string ( IPC_MSG &msg )
{
    STS sts;
    int column = 0, attribute = 0;

    sts.clear();
    msg.read(column,sts);
    if (!sts.ok())
        fprintf(stderr, "Error reading row: %s\n",sts.msg());

    sts.clear();
    msg.read(attribute,sts);
    if (!sts.ok())
        fprintf(stderr, "Error reading attribute: %s\n",sts.msg());

    msg.close_read(sts);

    sts.clear();
    msg.reply(STS_OK,sts);
    if (!sts.ok())
        fprintf(stderr, "Error replying to get dlog attribute command: %s\n",sts.msg());

    TEXT *rstring = (TEXT *)EAL_get_dlog_attribute_string(column, attribute, sts);

    sts.clear();
    msg.write_lstr(rstring, sts);
    if (!sts.ok())
        fprintf(stderr, "Error writing Dlog attribute string: %s\n",sts.msg());

    msg.close_write(sts);

}

void handle_set_dlog_attribute ( IPC_MSG &msg )
{
    STS sts;
    int column = 0, attribute = 0;
    boolean Value = FALSE;

    sts.clear();
    msg.read(column,sts);
    if (!sts.ok())
        fprintf(stderr, "Error reading row: %s\n",sts.msg());

    sts.clear();
    msg.read(attribute,sts);
    if (!sts.ok())
        fprintf(stderr, "Error reading attribute: %s\n",sts.msg());

    sts.clear();
    msg.read(Value,sts);
    if (!sts.ok())
        fprintf(stderr, "Error reading attribute: %s\n",sts.msg());

    msg.close_read(sts);

    sts.clear();
    msg.reply(STS_OK,sts);
    if (!sts.ok())
        fprintf(stderr, "Error replying to get dlog attribute command: %s\n",sts.msg());

    bool value = (Value == TRUE) ? true : false;
    EAL_set_dlog_attribute(column, attribute, value, sts);

    msg.close_write(sts);
}

void handle_output_partial_summary(IPC_MSG &msg)
{
    STS sts;

    sts.clear();
    msg.reply(STS_OK,sts);
    if (!sts.ok())
	fprintf(stderr, "Error replying to OUTPUT PARTIAL SUMMARY command: %s\n",sts.msg());

    EAL_output_partial_summary(sts);

    msg.close_write(sts);
}

void handle_output_final_summary(IPC_MSG &msg)
{
    STS sts;

    sts.clear();
    msg.reply(STS_OK,sts);
    if (!sts.ok())
	fprintf(stderr, "Error replying to OUTPUT FINAL SUMMARY command: %s\n",sts.msg());

    EAL_output_final_summary(false, sts);

    msg.close_write(sts);
}

void handle_clear_partial_summary(IPC_MSG &msg)
{
    STS sts;

    sts.clear();
    msg.reply(STS_OK,sts);
    if (!sts.ok())
	fprintf(stderr, "Error replying to CLEAR PARTIAL SUMMARY command: %s\n",sts.msg());

    EAL_clear_partial_summary(sts);

    msg.close_write(sts);
}
void handle_clear_final_summary(IPC_MSG &msg)
{
    STS sts;

    sts.clear();
    msg.reply(STS_OK,sts);
    if (!sts.ok())
	fprintf(stderr, "Error replying to CLEAR FINAL SUMMARY command: %s\n",sts.msg());

    EAL_clear_final_summary(sts);

    msg.close_write(sts);
}

void handle_setLotTypeSummary( IPC_MSG& msg )
{
   STS sts;
   sts.clear();
   int lotType = ( int )EVX_LOT_SUMMARY;
   msg.read( lotType, sts );
   if( !sts.ok() ) fprintf( stderr, "Error reading lot type: %s\n", sts.msg() );

   msg.close_read( sts );

   sts.clear();
   msg.reply( STS_OK, sts );
   if( !sts.ok() )
      fprintf( stderr, "Error replying to SET LOT TYPE SUMMARY command: %s\n", sts.msg() );
   EAL_setLotTypeSummary(( EVX_LOT_TYPE_SUMMARY )lotType, sts );

   msg.close_write( sts );
}

void handle_getLotTypeSummary( IPC_MSG& msg )
{
   STS sts;
   msg.close_read( sts );
   sts.clear();
   msg.reply( STS_OK, sts );
   if( !sts.ok() )
      fprintf( stderr, "Error replying to GET LOT TYPE SUMMARY command: %s\n", sts.msg() );

   EVX_LOT_TYPE_SUMMARY lotType = EAL_getLotTypeSummary( sts );
   msg.write( lotType, sts );
   if( !sts.ok() ) fprintf( stderr, "Error writting TC state: %s\n", sts.msg() );
   msg.close_write( sts );
}

void handle_get_testID(IPC_MSG &msg)
{
    STS sts;
    int testID_type = 0;
    char *the_testID = NULL;

    sts.clear();
    msg.read(testID_type,sts);
    if (!sts.ok())
	fprintf(stderr, "Error reading testID type: %s\n",sts.msg());

    msg.close_read(sts);

    sts.clear();
    msg.reply(STS_OK,sts);
    if (!sts.ok())
	fprintf(stderr, "Error replying to GET_TESTID command: %s\n",sts.msg());

    //Call EAL function.
    //Need to cast because msg.read and msg.write_lstr require int and char *, not enum and const char *
    the_testID = (char *)EAL_get_testID((EVX_TESTID_TYPE)testID_type, sts);

    sts.clear();
    msg.write_lstr(the_testID, sts);
    if (!sts.ok())
	fprintf(stderr, "Error writing Active object name: %s\n",sts.msg());

    msg.close_write(sts);
}

void handle_set_testID(IPC_MSG &msg)
{
    STS sts;
    int testID_type = 0;
    char the_testID[BUFSIZ] = "";

    sts.clear();
    msg.read(testID_type,sts);
    if (!sts.ok())
	fprintf(stderr, "Error reading testID type: %s\n",sts.msg());

    //read the tool name
    sts.clear();
    msg.read_lstr_buff(the_testID,BUFSIZ,sts);
    if (!sts.ok())
	fprintf(stderr, "Error reading the testID string: %s\n",sts.msg());

    msg.close_read(sts);

    //reply to the socket connection
    sts.clear();
    msg.reply(STS_OK,sts);
    if (!sts.ok())
	fprintf(stderr, "Error replying to SET TESTID command: %s\n",sts.msg());

    EAL_set_testID((EVX_TESTID_TYPE)testID_type, the_testID, sts);

    msg.close_write(sts); 
}

void handle_get_testID_int(IPC_MSG &msg)
{
    STS sts;
    int testID_int_type = 0;
    int the_int_testID = 0;

    sts.clear();
    msg.read(testID_int_type,sts);
    if (!sts.ok())
	fprintf(stderr, "Error reading testID type: %s\n",sts.msg());

    msg.close_read(sts);

    //reply to the socket connection
    sts.clear();
    msg.reply(STS_OK,sts);
    if (!sts.ok())
	fprintf(stderr, "Error replying to GET TESTID INT command: %s\n",sts.msg());

    the_int_testID = EAL_get_testID_int((EVX_TESTID_INT_TYPE)testID_int_type, sts);

    msg.write(the_int_testID,sts);
    if (!sts.ok())
	fprintf(stderr, "Error writing integer testID: %s\n",sts.msg());
    msg.close_write(sts);
}


void handle_set_testID_int(IPC_MSG &msg)
{
    STS sts;
    int testID_int_type = 0;
    int the_int_testID = 0;

    sts.clear();
    msg.read(testID_int_type,sts);
    if (!sts.ok())
	fprintf(stderr, "Error reading testID integer type: %s\n",sts.msg());

    sts.clear();
    msg.read(the_int_testID,sts);
    if (!sts.ok())
	fprintf(stderr, "Error reading which integer testID: %s\n",sts.msg());

    msg.close_read(sts);

    sts.clear();
    msg.reply(STS_OK,sts);
    if (!sts.ok())
	fprintf(stderr, "Error replying to SET TESTID INT command: %s\n",sts.msg());

    //Call EAL function.
    EAL_set_testID_int((EVX_TESTID_INT_TYPE)testID_int_type, the_int_testID, sts);

    msg.close_write(sts);
}

void handle_format_next_major_ID_default(IPC_MSG &msg)
{
    STS sts;
    int buffer_len = 0;
    char buffer[BUFSIZ] = "";

    sts.clear();
    msg.read_lstr_buff(buffer,BUFSIZ,sts);
    if (!sts.ok())
	fprintf(stderr, "Error reading the buffer: %s\n",sts.msg());

    sts.clear();
    msg.read(buffer_len,sts);
    if (!sts.ok())
	fprintf(stderr, "Error reading buffer length: %s\n",sts.msg());

    msg.close_read(sts);

    sts.clear();
    msg.reply(STS_OK,sts);
    if (!sts.ok())
	fprintf(stderr, "Error replying to FORMAT NEXT MAJORID DEFAULT command: %s\n",sts.msg());

    //Call EAL function.
    //Need to cast because msg.read and msg.write_lstr require int and char *, not enum and const char *
    EAL_format_next_major_ID_default(buffer, buffer_len, sts);

    msg.close_write(sts);
}

void handle_get_major_ID_type(IPC_MSG &msg)
{
    STS sts;
    EVX_TESTID_DATATYPE data_type;

    //close read, no data to read
    msg.close_read(sts);

    //reply to the socket connection
    sts.clear();
    msg.reply(STS_OK,sts);
    if (!sts.ok())
      fprintf(stderr, "Error replying to get majorID type command: %s\n",sts.msg());

    //call EAL, get result
    data_type = EAL_get_major_ID_type(sts);
    msg.write(data_type,sts);
    msg.close_write(sts);
}

void handle_get_minor_ID_type(IPC_MSG &msg)
{
    STS sts;
    EVX_TESTID_DATATYPE data_type;

    //close read, no data to read
    msg.close_read(sts);

    //reply to the socket connection
    sts.clear();
    msg.reply(STS_OK,sts);
    if (!sts.ok())
      fprintf(stderr, "Error replying to get minorID type command: %s\n",sts.msg());

    //call EAL, get result
    data_type = EAL_get_minor_ID_type(sts);
    msg.write(data_type,sts);
    msg.close_write(sts);
}

void handle_get_testID_mode(IPC_MSG &msg)
{
    STS sts;
    EVX_TESTID_INTEGERMODE int_mode;

    //close read, no data to read
    msg.close_read(sts);

    //reply to the socket connection
    sts.clear();
    msg.reply(STS_OK,sts);
    if (!sts.ok())
      fprintf(stderr, "Error replying to get testID mode command: %s\n",sts.msg());

    //call EAL, get result
    int_mode = EAL_get_testID_mode(sts);
    msg.write(int_mode,sts);
    msg.close_write(sts);
}

void handle_set_testID_mode(IPC_MSG &msg)
{
    STS sts;
    int int_mode = 0;

    //read the incoming value
    sts.clear();
    msg.read(int_mode,sts);
    if (!sts.ok())
	fprintf(stderr, "Error reading int_mode: %s\n",sts.msg());

    msg.close_read(sts);

    //reply to the socket connection
    sts.clear();
    msg.reply(STS_OK,sts);
    if (!sts.ok())
	fprintf(stderr, "Error replying to SET TESTID MODE command: %s\n",sts.msg());

    //call EAL, get bool_result or set it to NO
    EAL_set_testID_mode( (EVX_TESTID_INTEGERMODE)int_mode, sts );

    msg.close_write(sts); 
}

void handle_insert_OpVar(IPC_MSG &msg)
{
    STS sts;
    char opvar_name[BUFSIZ] = "";

    //read the samle value
    sts.clear();
    msg.read_lstr_buff(opvar_name,BUFSIZ,sts);
    if (!sts.ok())
	fprintf(stderr, "Error reading the opvar name string: %s\n",sts.msg());

    msg.close_read(sts);

    sts.clear();
    msg.reply(STS_OK,sts);
    if (!sts.ok())
	fprintf(stderr, "Error replying to INSERT OPVAR command: %s\n",sts.msg());


    EAL_insert_OpVar(opvar_name, sts);

    msg.close_write(sts); 
}

void handle_insert_OpVar_int(IPC_MSG &msg)
{
    STS sts;
    int rowID = 0;

    //read the samle value
    sts.clear();
    msg.read(rowID,sts);
    if (!sts.ok())
	fprintf(stderr, "Error reading the rowID: %s\n",sts.msg());

    msg.close_read(sts);

    sts.clear();
    msg.reply(STS_OK,sts);
    if (!sts.ok())
	fprintf(stderr, "Error replying to INSERT OPVAR INT command: %s\n",sts.msg());


    EAL_insert_OpVar_int(rowID, sts);

    msg.close_write(sts); 
}

void handle_delete_OpVar(IPC_MSG &msg)
{
    STS sts;
    char opvar_name[BUFSIZ] = "";

    //read the samle value
    sts.clear();
    msg.read_lstr_buff(opvar_name,BUFSIZ,sts);
    if (!sts.ok())
	fprintf(stderr, "Error reading the opvar name string: %s\n",sts.msg());

    msg.close_read(sts);

    sts.clear();
    msg.reply(STS_OK,sts);
    if (!sts.ok())
	fprintf(stderr, "Error replying to DELETE OPVAR command: %s\n",sts.msg());


    EAL_delete_OpVar(opvar_name, sts);

    msg.close_write(sts); 
}

void handle_delete_OpVar_int(IPC_MSG &msg)
{
    STS sts;
    int rowID = 0;

    //read the samle value
    sts.clear();
    msg.read(rowID,sts);
    if (!sts.ok())
	fprintf(stderr, "Error reading the rowID: %s\n",sts.msg());

    msg.close_read(sts);

    sts.clear();
    msg.reply(STS_OK,sts);
    if (!sts.ok())
	fprintf(stderr, "Error replying to DELETE OPVAR INT command: %s\n",sts.msg());


    EAL_delete_OpVar_int(rowID, sts);

    msg.close_write(sts); 
}

void handle_num_OpVar(IPC_MSG &msg)
{
    STS sts;
    int num_opvars = 0;

    //close read, no data to read
    msg.close_read(sts);

    //reply to the socket connection
    sts.clear();
    msg.reply(STS_OK,sts);
    if (!sts.ok())
      fprintf(stderr, "Error replying to num OpVar: %s\n",sts.msg());

    //call EAL, get result
    num_opvars = EAL_num_OpVar(sts);
    msg.write(num_opvars,sts);
    if (!sts.ok())
	fprintf(stderr, "Error writing number of OpVars: %s\n",sts.msg());
    msg.close_write(sts);
}

void handle_get_OpVar_Name(IPC_MSG &msg)
{
  STS sts;
  char name[BUFSIZ] = "";
  OpVarStruct *local_opvar_struct;

  sts.clear();
  msg.read_lstr_buff(name, BUFSIZ, sts);
  if(!sts.ok())
    fprintf(stderr, "Error in GET OPVAR reading the name: %s\n",sts.msg());
  
  sts.clear();
  msg.close_read(sts);
  if(!sts.ok())
    fprintf(stderr, "Error GET OPVAR close read: %s\n", sts.msg());

  //reply to the socket connection
  sts.clear();
  msg.reply(STS_OK,sts);
  if (!sts.ok())
    fprintf(stderr, "Error replying to get OpVar: %s\n",sts.msg());

  //Call EAL to set current EIM object
  sts.clear();
  local_opvar_struct = EAL_get_OpVar_Name(name, sts );
  if(!sts.ok())
    fprintf(stderr, "Error in GET OPVAR calling EAL_get_OpVar_Name(): %s\n", sts.msg());

  //put writes here...
  sts.clear();
  msg.write_lstr(local_opvar_struct->name,sts);
  if(!sts.ok())
    return;

  sts.clear();
  msg.write_lstr(local_opvar_struct->value_expression,sts);
  if(!sts.ok())
    return;

  sts.clear();
  msg.write_lstr(local_opvar_struct->value_value,sts);
  if(!sts.ok())
    return;

  sts.clear();
  msg.write_lstr(local_opvar_struct->value_multivalue,sts);
  if(!sts.ok())
    return;

  sts.clear();
  msg.write_lstr(local_opvar_struct->value_multirange,sts);
  if(!sts.ok())
    return;

  sts.clear();
  msg.write_lstr(local_opvar_struct->comment,sts);
  if(!sts.ok())
    return;

  sts.clear();
  msg.write(&local_opvar_struct->direction,sizeof(local_opvar_struct->direction),sts);
  if(!sts.ok())
    return;

  sts.clear();
  msg.write(&local_opvar_struct->mode,sizeof(local_opvar_struct->mode),sts);
  if(!sts.ok())
    return;

  sts.clear();
  msg.write(&local_opvar_struct->internal,sizeof(local_opvar_struct->internal),sts);
  if(!sts.ok())
    return;

  msg.close_write(sts);

  freeOpVarStruct(*local_opvar_struct);
  delete local_opvar_struct;

}

void handle_get_OpVar_Row(IPC_MSG &msg)
{
  STS sts;
  int rowID = 0;
  OpVarStruct *local_opvar_struct;

  sts.clear();
  msg.read(rowID, sts);
  if(!sts.ok())
    fprintf(stderr, "Error in GET OPVAR INT reading the rowID: %s\n",sts.msg());
  
  sts.clear();
  msg.close_read(sts);
  if(!sts.ok())
    fprintf(stderr, "Error GET OPVAR INT close read: %s\n", sts.msg());

  sts.clear();
  msg.reply(STS_OK,sts);
  if (!sts.ok())
    fprintf(stderr, "Error replying to get OpVar int: %s\n",sts.msg());

  //Call EAL to set current EIM object
  sts.clear();
  local_opvar_struct = EAL_get_OpVar_Row(rowID, sts );
  if(!sts.ok())
    fprintf(stderr, "Error in GET OPVAR INT calling EAL_get_OpVar(): %s\n", sts.msg());

  msg.write_lstr(local_opvar_struct->name,sts);
  if(!sts.ok())
    return;

  msg.write_lstr(local_opvar_struct->value_expression,sts);
  if(!sts.ok())
    return;

  msg.write_lstr(local_opvar_struct->value_value,sts);
  if(!sts.ok())
    return;

  msg.write_lstr(local_opvar_struct->value_multivalue,sts);
  if(!sts.ok())
    return;

  msg.write_lstr(local_opvar_struct->value_multirange,sts);
  if(!sts.ok())
    return;

  msg.write_lstr(local_opvar_struct->comment,sts);
  if(!sts.ok())
    return;

  msg.write(&local_opvar_struct->direction,sizeof(local_opvar_struct->direction),sts);
  if(!sts.ok())
    return;

  msg.write(&local_opvar_struct->mode,sizeof(local_opvar_struct->mode),sts);
  if(!sts.ok())
    return;

  msg.write(&local_opvar_struct->internal,sizeof(local_opvar_struct->internal),sts);
  if(!sts.ok())
    return;

  msg.close_write(sts);

  freeOpVarStruct(*local_opvar_struct);
  delete local_opvar_struct;

}

void handle_set_OpVar_Name(IPC_MSG &msg)
{
  STS sts;
  char name[BUFSIZ] = "";
  OpVarStruct *local_opvar_struct = new OpVarStruct;

  sts.clear();
  msg.read_lstr_buff(name, BUFSIZ, sts);
  if(!sts.ok())
    fprintf(stderr, "Error in SET OPVAR reading the OpVar name: %s\n",sts.msg());
  
    sts.clear();
    msg.read_lstr((TEXT *&)local_opvar_struct->name,sts);
    if(!sts.ok())
      return;

    sts.clear();
    msg.read_lstr((TEXT *&)local_opvar_struct->value_expression,sts);
    if(!sts.ok())
      return;

    sts.clear();
    msg.read_lstr((TEXT *&)local_opvar_struct->value_value,sts);
    if(!sts.ok())
      return;

    sts.clear();
    msg.read_lstr((TEXT *&)local_opvar_struct->value_multivalue,sts);
    if(!sts.ok())
      return;

    sts.clear();
    msg.read_lstr((TEXT *&)local_opvar_struct->value_multirange,sts);
    if(!sts.ok())
      return;

    sts.clear();
    msg.read_lstr((TEXT *&)local_opvar_struct->comment,sts);
    if(!sts.ok())
      return;

     sts.clear();
     msg.read_data(&local_opvar_struct->direction,sizeof(local_opvar_struct->direction),sts);
     if (!sts.ok())
        return;

     sts.clear();
     msg.read_data(&local_opvar_struct->mode,sizeof(local_opvar_struct->mode),sts);
     if (!sts.ok())
        return;

     sts.clear();
     msg.read_data(&local_opvar_struct->internal,sizeof(local_opvar_struct->internal),sts);
     if (!sts.ok())
        return;

  sts.clear();
  msg.close_read(sts);
  if(!sts.ok())
    fprintf(stderr, "Error SET OPVAR close read: %s\n", sts.msg());

  sts.clear();
  msg.reply(STS_OK,sts);
  if (!sts.ok())
    fprintf(stderr, "Error replying to set OpVar: %s\n",sts.msg());

  //Call EAL to set current EIM object
  sts.clear();
  EAL_set_OpVar_Name(name, local_opvar_struct, sts );
  if(!sts.ok())
    fprintf(stderr, "Error in SET_OPVAR calling EAL: %s\n", sts.msg());

  msg.close_write(sts); 

  // 
  delete []local_opvar_struct->name;
  delete []local_opvar_struct->value_expression;
  delete []local_opvar_struct->value_value;
  delete []local_opvar_struct->value_multivalue;
  delete []local_opvar_struct->value_multirange;
  delete []local_opvar_struct->comment;

  delete local_opvar_struct;

}

void handle_set_OpVar_Row(IPC_MSG &msg)
{
  STS sts;
  int rowID = 0;
  OpVarStruct *local_opvar_struct = new OpVarStruct;

  sts.clear();
  msg.read(rowID, sts);
  if(!sts.ok())
    fprintf(stderr, "Error in SET OPVAR INT reading the OpVar rowID: %s\n",sts.msg());
  
    sts.clear();
    msg.read_lstr((TEXT *&)local_opvar_struct->name,sts);
    if(!sts.ok())
      return;

    sts.clear();
    msg.read_lstr((TEXT *&)local_opvar_struct->value_expression,sts);
    if(!sts.ok())
      return;

    sts.clear();
    msg.read_lstr((TEXT *&)local_opvar_struct->value_value,sts);
    if(!sts.ok())
      return;

    sts.clear();
    msg.read_lstr((TEXT *&)local_opvar_struct->value_multivalue,sts);
    if(!sts.ok())
      return;

    sts.clear();
    msg.read_lstr((TEXT *&)local_opvar_struct->value_multirange,sts);
    if(!sts.ok())
      return;

    sts.clear();
    msg.read_lstr((TEXT *&)local_opvar_struct->comment,sts);
    if(!sts.ok())
      return;

     sts.clear();
     msg.read_data(&local_opvar_struct->direction,sizeof(local_opvar_struct->direction),sts);
     if (!sts.ok())
        return;

     sts.clear();
     msg.read_data(&local_opvar_struct->mode,sizeof(local_opvar_struct->mode),sts);
     if (!sts.ok())
        return;

     sts.clear();
     msg.read_data(&local_opvar_struct->internal,sizeof(local_opvar_struct->internal),sts);
     if (!sts.ok())
        return;

  sts.clear();
  msg.close_read(sts);
  if(!sts.ok())
    fprintf(stderr, "Error SET OPVAR INT close read: %s\n", sts.msg());

  sts.clear();
  msg.reply(STS_OK,sts);
  if (!sts.ok())
    fprintf(stderr, "Error replying to set OpVar int: %s\n",sts.msg());

  //Call EAL to set current EIM object
  sts.clear();
  EAL_set_OpVar_Row(rowID, local_opvar_struct, sts );
  if(!sts.ok())
    fprintf(stderr, "Error in SET_OPVAR_INT calling EAL: %s\n", sts.msg());

  msg.close_write(sts);

  delete []local_opvar_struct->name;
  delete []local_opvar_struct->value_expression;
  delete []local_opvar_struct->value_value;
  delete []local_opvar_struct->value_multivalue;
  delete []local_opvar_struct->value_multirange;
  delete []local_opvar_struct->comment;
  delete local_opvar_struct;
}

void handle_get_OpVar_list(IPC_MSG &msg)
{
  STS sts;
  int length = 0;
  OpVarStruct *local_opvar_struct;


  
  sts.clear();
  msg.close_read(sts);
  if(!sts.ok())
    fprintf(stderr, "Error GET OPVAR LIST close read: %s\n", sts.msg());

  //reply to the socket connection
  sts.clear();
  msg.reply(STS_OK,sts);
  if (!sts.ok())
    fprintf(stderr, "Error replying to get OpVar list: %s\n",sts.msg());

  local_opvar_struct = EAL_get_OpVar_list(length, sts);



  msg.write(length,sts);
      if(!sts.ok())
	return;

  for(int index = 0; index < length; index++)
  {
      msg.write_lstr(local_opvar_struct[index].name,sts);
      if(!sts.ok())
	return;

      msg.write_lstr(local_opvar_struct[index].value_expression,sts);
      if(!sts.ok())
	return;

      msg.write_lstr(local_opvar_struct[index].value_value,sts);
      if(!sts.ok())
	return;

      msg.write_lstr(local_opvar_struct[index].value_multivalue,sts);
      if(!sts.ok())
	return;

      msg.write_lstr(local_opvar_struct[index].value_multirange,sts);
      if(!sts.ok())
	return;

      msg.write_lstr(local_opvar_struct[index].comment,sts);
      if(!sts.ok())
	return;

      msg.write(&local_opvar_struct[index].direction,sizeof(local_opvar_struct[index].direction),sts);
      if(!sts.ok())
	return;

      msg.write(&local_opvar_struct[index].mode,sizeof(local_opvar_struct[index].mode),sts);
      if(!sts.ok())
	return;

      msg.write(&local_opvar_struct[index].internal,sizeof(local_opvar_struct[index].internal),sts);
      if(!sts.ok())
	return;
  }
  msg.close_write(sts); 

  for(int index2 = 0; index2 < length; index2++)
    freeOpVarStruct(local_opvar_struct[index2]);
  delete [] local_opvar_struct;
}

void handle_set_OpVar_list(IPC_MSG &msg)
{
  STS sts;
  int length = 0;

  sts.clear();
  msg.read(length, sts);
  if(!sts.ok())
    fprintf(stderr, "Error in SET OPVAR LIST reading the length: %s\n",sts.msg());

  OpVarStruct *local_opvar_struct = new OpVarStruct[length];

  for(int index = 0; index < length; index++)
  {
    sts.clear();
    msg.read_lstr((TEXT *&)local_opvar_struct[index].name,sts);
    if(!sts.ok())
      return;

    sts.clear();
    msg.read_lstr((TEXT *&)local_opvar_struct[index].value_expression,sts);
    if(!sts.ok())
      return;

    sts.clear();
    msg.read_lstr((TEXT *&)local_opvar_struct[index].value_value,sts);
    if(!sts.ok())
      return;

    sts.clear();
    msg.read_lstr((TEXT *&)local_opvar_struct[index].value_multivalue,sts);
    if(!sts.ok())
      return;

    sts.clear();
    msg.read_lstr((TEXT *&)local_opvar_struct[index].value_multirange,sts);
    if(!sts.ok())
      return;

    sts.clear();
    msg.read_lstr((TEXT *&)local_opvar_struct[index].comment,sts);
    if(!sts.ok())
      return;

     sts.clear();
     msg.read_data(&local_opvar_struct[index].direction,sizeof(local_opvar_struct[index].direction),sts);
     if (!sts.ok())
        return;

     sts.clear();
     msg.read_data(&local_opvar_struct[index].mode,sizeof(local_opvar_struct[index].mode),sts);
     if (!sts.ok())
        return;

     sts.clear();
     msg.read_data(&local_opvar_struct[index].internal,sizeof(local_opvar_struct[index].internal),sts);
     if (!sts.ok())
        return;
  }

  sts.clear();
  msg.close_read(sts);
  if(!sts.ok())
    fprintf(stderr, "Error SET OPVAR LIST close read: %s\n", sts.msg());

  sts.clear();
  msg.reply(STS_OK,sts);
  if (!sts.ok())
    fprintf(stderr, "Error replying to set OpVar list: %s\n",sts.msg());

  sts.clear();
  msg.close_write(sts);
  if(!sts.ok())
    fprintf(stderr, "Error close_write to set OpVar list: %s\n", sts.msg());

  sts.clear();
  EAL_set_OpVar_list(local_opvar_struct, length, sts);
  if(!sts.ok())
    fprintf(stderr, "Error in SET_OPVAR_LIST calling EAL: %s\n", sts.msg());

  for(int index2 = 0; index2 < length; index2++)
  {
    delete []local_opvar_struct[index2].name;
    delete []local_opvar_struct[index2].value_expression;
    delete []local_opvar_struct[index2].value_value;
    delete []local_opvar_struct[index2].value_multivalue;
    delete []local_opvar_struct[index2].value_multirange;
    delete []local_opvar_struct[index2].comment;
  }

  delete []local_opvar_struct;
}


void handle_start_of_wafer(IPC_MSG &msg)
{
  STS sts;
  char wafer_id[BUFSIZ] = "";
  
  sts.clear();
  msg.read_lstr_buff(wafer_id, BUFSIZ, sts);
  if(!sts.ok())
    fprintf(stderr, "Error handle_start_of_wafer reading wafer_id: %s\n", sts.msg());

  sts.clear();
  msg.close_read(sts);
  if(!sts.ok())
    fprintf(stderr, "Error handle_start_of_wafer close_read: %s\n", sts.msg());

  //reply to socket
  sts.clear();
  msg.reply(STS_OK,sts);
  if(!sts.ok())
    fprintf(stderr, "Error handle_start_of_wafer reply: %s\n", sts.msg());

  //close socket
  sts.clear();
  msg.close_write(sts);
  if(!sts.ok())
    fprintf(stderr, "Error handle_start_of_wafer close_write: %s\n", sts.msg());
  
  //Call EAL to set start of wafer
  sts.clear();
  EAL_StartOfWafer(wafer_id, false, sts);
  if(!sts.ok())
    fprintf(stderr, "Error handle_start_of_wafer calling EAL_StartOfWafer: %s\n", sts.msg());

}
	    

void handle_end_of_wafer(IPC_MSG &msg)
{
  STS sts;

  //close read, no data to read
  sts.clear();
  msg.close_read(sts);
  if(!sts.ok())
    fprintf(stderr, "Error handle_end_of_wafer close_read: %s\n", sts.msg());
  
  //reply to socket
  sts.clear();
  msg.reply(STS_OK, sts);
  if(!sts.ok())
    fprintf(stderr, "Error handle_end_of_wafer reply: %s\n", sts.msg());

  //close socket
  sts.clear();
  msg.close_write(sts);
  if(!sts.ok())
    fprintf(stderr, "Error handle_end_of_wafer close_write: %s\n", sts.msg());

  //Call EAL to set end of wafer
  sts.clear();
  EAL_EndOfWafer(false, sts);
  if(!sts.ok())
    fprintf(stderr, "Error handle_end_of_wafer calling EAL_EndOfWafer: %s\n", sts.msg());
}


void handle_start_of_lot(IPC_MSG &msg)
{
  STS sts;
  char lot_id[BUFSIZ] = "";
  
  sts.clear();
  msg.read_lstr_buff(lot_id, BUFSIZ, sts);
  if(!sts.ok())
    fprintf(stderr, "Error handle_start_of_lot reading lot_id: %s\n", sts.msg());

  sts.clear();
  msg.close_read(sts);
  if(!sts.ok())
    fprintf(stderr, "Error handle_start_of_lot close_read: %s\n", sts.msg());

  //reply to socket
  sts.clear();
  msg.reply(STS_OK,sts);
  if(!sts.ok())
    fprintf(stderr, "Error handle_start_of_lot reply: %s\n", sts.msg());

  //close socket
  sts.clear();
  msg.close_write(sts);
  if(!sts.ok())
    fprintf(stderr, "Error handle_start_of_lot close_write: %s\n", sts.msg());
  
  //Call EAL to set start of lot
  sts.clear();
  EAL_StartOfLot(lot_id, false, sts);
  if(!sts.ok())
    fprintf(stderr, "Error handle_start_of_lot calling EAL_StartOfLot: %s\n", sts.msg());
}


void handle_end_of_lot(IPC_MSG &msg)
{
  STS sts;
  boolean do_final_summary;
  
  // read data
  sts.clear();
  msg.read(do_final_summary, sts);
  if(!sts.ok())
    fprintf(stderr, "Error handle_end_of_lot read: %s\n", sts.msg());

  // done reading
  sts.clear();
  msg.close_read(sts);
  if(!sts.ok())
    fprintf(stderr, "Error handle_end_of_lot close_read: %s\n", sts.msg());
  
  //reply to socket
  sts.clear();
  msg.reply(STS_OK, sts);
  if(!sts.ok())
    fprintf(stderr, "Error handle_end_of_lot reply: %s\n", sts.msg());

  //close socket
  sts.clear();
  msg.close_write(sts);
  if(!sts.ok())
    fprintf(stderr, "Error handle_end_of_lot close_write: %s\n", sts.msg());

  //Call EAL to set end of lot
  sts.clear();
  EAL_EndOfLot(do_final_summary, false, sts);
  if(!sts.ok())
    fprintf(stderr, "Error handle_end_of_lot calling EAL_EndOfLot: %s\n", sts.msg());
}


void handle_set_selected_sites(IPC_MSG &msg)
{
  STS sts;
  int array_size = 0;
  
  //read array size
  sts.clear();
  msg.read(array_size, sts);
  if(!sts.ok())
    fprintf(stderr, "Error handle_set_selected_sites read array_size: %s\n", sts.msg());

  //create array for sites
  int *site_array = new int[array_size];

  //read site_array
  sts.clear();
  msg.read_data(site_array, array_size*sizeof(int), sts);
  if(!sts.ok())
    fprintf(stderr, "Error handle_set_selected_sites read site_array: %s\n", sts.msg());

  //close read
  sts.clear();
  msg.close_read(sts);
  if(!sts.ok())
    fprintf(stderr, "Error handle_set_selected_sites close_read: %s\n", sts.msg());

  //reply to socket connection
  sts.clear();
  msg.reply(STS_OK, sts);
  if(!sts.ok())
    fprintf(stderr, "Error handle_set_selected_sites reply: %s\n", sts.msg());

  //close socket
  sts.clear();
  msg.close_write(sts);
  if(!sts.ok())
    fprintf(stderr, "Error Handle_set_selected_sites close_write: %s\n", sts.msg());
  

  //Send to EAL
  EAL_SetSelectedSites(array_size, site_array, sts);
  if(!sts.ok())
    fprintf(stderr, "Error handle_set_selected_sites calling EAL_SetSelectedSites: %s\n", sts.msg());

  //delete site array
  delete []site_array;
  site_array = NULL;
}
  
  

void handle_set_loaded_sites(IPC_MSG &msg)
{
  STS sts;
  int array_size = 0;
  
  //read array size
  sts.clear();
  msg.read(array_size, sts);
  if(!sts.ok())
    fprintf(stderr, "Error handle_set_loaded_sites read array_size: %s\n", sts.msg());

  //create array for sites
  int *site_array = new int[array_size];

  //read site_array
  sts.clear();
  msg.read_data(site_array, array_size*sizeof(int), sts);
  if(!sts.ok())
    fprintf(stderr, "Error handle_set_loaded_sites read site_array: %s\n", sts.msg());

  //close read
  sts.clear();
  msg.close_read(sts);
  if(!sts.ok())
    fprintf(stderr, "Error handle_set_loaded_sites close_read: %s\n", sts.msg());

  //reply to socket connection
  sts.clear();
  msg.reply(STS_OK, sts);
  if(!sts.ok())
    fprintf(stderr, "Error handle_set_loaded_sites reply: %s\n", sts.msg());

  //close socket
  sts.clear();
  msg.close_write(sts);
  if(!sts.ok())
    fprintf(stderr, "Error Handle_set_loaded_sites close_write: %s\n", sts.msg());

  //Send to EAL
  EAL_SetLoadedSites(array_size, site_array, sts);
  if(!sts.ok())
    fprintf(stderr, "Error handle_set_loaded_sites calling EAL_SetSelectedSites: %s\n", sts.msg());

  //delete site_array
  delete []site_array;
  site_array = NULL;
}
  

void handle_get_number_selected_sites(IPC_MSG &msg)
{
  STS sts;
  int numOfSites = 0;

  // close read.
  sts.clear();
  msg.close_read(sts);
  if(!sts.ok())
    fprintf(stderr, "Error handle_get_number_selected_sites close_read: %s\n", sts.msg());

  //reply to the socket connection
  sts.clear();
  msg.reply(STS_OK, sts);
  if(!sts.ok())
    fprintf(stderr, "Error handle_get_number_selected_sites reply: %s\n", sts.msg());

  //Call EAL
  sts.clear();
  numOfSites = EAL_GetNumberOfSelectedSites(sts);
  if(!sts.ok())
    fprintf(stderr, "Error handle_get_number_selected_sites calling EAL_GetNumberOfSelectedSites: %s\n", sts.msg());

  //send reply
  sts.clear();
  msg.write(numOfSites, sts);
  if(!sts.ok())
    fprintf(stderr, "Error handle_get_number_selected_sites write: %s\n", sts.msg());

  //close reply
  sts.clear();
  msg.close_write(sts);
  if(!sts.ok())
    fprintf(stderr, "Error handle_get_number_selected_sites close_write: %s\n", sts.msg());
 
}



void handle_get_number_loaded_sites(IPC_MSG &msg)
{
  STS sts;
  int numOfSites = 0;

  // close read.
  sts.clear();
  msg.close_read(sts);
  if(!sts.ok())
    fprintf(stderr, "Error handle_get_number_loaded_sites close_read: %s\n", sts.msg());

  //reply to the socket connection
  sts.clear();
  msg.reply(STS_OK, sts);
  if(!sts.ok())
    fprintf(stderr, "Error handle_get_number_loaded_sites reply: %s\n", sts.msg());

  //Call EAL
  sts.clear();
  numOfSites = EAL_GetNumberOfLoadedSites(sts);
  if(!sts.ok())
    fprintf(stderr, "Error handle_get_number_loaded_sites calling EAL_GetNumberOfSelectedSites: %s\n", sts.msg());

  //send reply
  sts.clear();
  msg.write(numOfSites, sts);
  if(!sts.ok())
    fprintf(stderr, "Error handle_get_number_loaded_sites write: %s\n", sts.msg());

  //close reply
  sts.clear();
  msg.close_write(sts);
  if(!sts.ok())
    fprintf(stderr, "Error handle_get_number_loaded_sites close_write: %s\n", sts.msg());
 
}



void handle_get_selected_sites(IPC_MSG &msg)
{
  STS sts;
  int array_size = 0;

  //read array_size
  sts.clear();
  msg.read(array_size, sts);
  if(!sts.ok())
    fprintf(stderr, "Error handle_get_selected_sites read array_size: %s\n", sts.msg());

  //close read
  sts.clear();
  msg.close_read(sts);
  if(!sts.ok())
    fprintf(stderr, "Error handle_get_selected_sites close_read: %s\n", sts.msg());

  //create array for sites
  int *site_array = new int[array_size];
  
  //Call EAL to get selected sites
  sts.clear();
  EAL_GetSelectedSites(array_size, site_array, sts);
  if(!sts.ok())
    fprintf(stderr, "Error handle_get_selected_sites calling EAL_GetSelectedSites: %s\n", sts.msg());

  //reply to socket connection.
  sts.clear();
  msg.reply(STS_OK, sts);
  if(!sts.ok())
    fprintf(stderr, "Error handle_get_selected_sites reply: %s\n", sts.msg());

  //send site array 
  sts.clear();
  msg.write_data((int *)site_array, array_size*sizeof(int), sts);
  if(!sts.ok())
    fprintf(stderr, "Error handle_get_selected_sites write_data: %s\n", sts.msg());

  //close reply
  sts.clear();
  msg.close_write(sts);
  if(!sts.ok())
    fprintf(stderr, "Error handle_get_selected_sites close_write: %s\n", sts.msg());

  //delete site_array
  delete []site_array;
  site_array = NULL;
}
    
  

void handle_get_loaded_sites(IPC_MSG &msg)
{
  STS sts;
  int array_size = 0;

  //read array_size
  sts.clear();
  msg.read(array_size, sts);
  if(!sts.ok())
    fprintf(stderr, "Error handle_get_loaded_sites read array_size: %s\n", sts.msg());

  //close read
  sts.clear();
  msg.close_read(sts);
  if(!sts.ok())
    fprintf(stderr, "Error handle_get_loaded_sites close_read: %s\n", sts.msg());

  //create array for sites
  int *site_array = new int[array_size];
  
  //Call EAL to get loaded sites
  sts.clear();
  EAL_GetLoadedSites(array_size, site_array, sts);
  if(!sts.ok())
    fprintf(stderr, "Error handle_get_loaded_sites calling EAL_GetSelectedSites: %s\n", sts.msg());

  //reply to socket connection.
  sts.clear();
  msg.reply(STS_OK, sts);
  if(!sts.ok())
    fprintf(stderr, "Error handle_get_loaded_sites reply: %s\n", sts.msg());

  //send site array 
  sts.clear();
  msg.write_data((int *)site_array, array_size*sizeof(int), sts);
  if(!sts.ok())
    fprintf(stderr, "Error handle_get_loaded_sites write_data: %s\n", sts.msg());

  //close reply
  sts.clear();
  msg.close_write(sts);
  if(!sts.ok())
    fprintf(stderr, "Error handle_get_loaded_sites close_write: %s\n", sts.msg());

  //delete site_array
  delete []site_array;
  site_array = NULL;
}


void handle_get_number_selected_sites_module(IPC_MSG &msg)
{
  STS sts;
  int numOfSites = 0;

  // close read.
  sts.clear();
  msg.close_read(sts);
  if(!sts.ok())
    fprintf(stderr, "Error handle_get_number_selected_sites_module close_read: %s\n", sts.msg());

  //reply to the socket connection
  sts.clear();
  msg.reply(STS_OK, sts);
  if(!sts.ok())
    fprintf(stderr, "Error handle_get_number_selected_sites_module reply: %s\n", sts.msg());

  //Call EAL
  sts.clear();
  numOfSites = EAL_GetNumberOfSelectedSitesModule(sts);
  if(!sts.ok())
    fprintf(stderr, "Error handle_get_number_selected_sites_module calling EAL_GetNumberOfSelectedSites: %s\n", sts.msg());

  //send reply
  sts.clear();
  msg.write(numOfSites, sts);
  if(!sts.ok())
    fprintf(stderr, "Error handle_get_number_selected_sites_module write: %s\n", sts.msg());

  //close reply
  sts.clear();
  msg.close_write(sts);
  if(!sts.ok())
    fprintf(stderr, "Error handle_get_number_selected_sites_module close_write: %s\n", sts.msg());
 
}


void handle_get_number_loaded_sites_module(IPC_MSG &msg)
{
  STS sts;
  int numOfSites = 0;

  // close read.
  sts.clear();
  msg.close_read(sts);
  if(!sts.ok())
    fprintf(stderr, "Error handle_get_number_loaded_sites_module close_read: %s\n", sts.msg());

  //reply to the socket connection
  sts.clear();
  msg.reply(STS_OK, sts);
  if(!sts.ok())
    fprintf(stderr, "Error handle_get_number_loaded_sites_module reply: %s\n", sts.msg());

  //Call EAL
  sts.clear();
  numOfSites = EAL_GetNumberOfLoadedSitesModule(sts);
  if(!sts.ok())
    fprintf(stderr, "Error handle_get_number_loaded_sites_module calling EAL_GetNumberOfSelectedSites: %s\n", sts.msg());

  //send reply
  sts.clear();
  msg.write(numOfSites, sts);
  if(!sts.ok())
    fprintf(stderr, "Error handle_get_number_loaded_sites_module write: %s\n", sts.msg());

  //close reply
  sts.clear();
  msg.close_write(sts);
  if(!sts.ok())
    fprintf(stderr, "Error handle_get_number_loaded_sites_module close_write: %s\n", sts.msg());
 
}


void handle_get_selected_sites_module(IPC_MSG &msg)
{
  STS sts;
  int array_size = 0;

  //read array_size
  sts.clear();
  msg.read(array_size, sts);
  if(!sts.ok())
    fprintf(stderr, "Error handle_get_selected_sites_module read array_size: %s\n", sts.msg());

  //close read
  sts.clear();
  msg.close_read(sts);
  if(!sts.ok())
    fprintf(stderr, "Error handle_get_selected_sites_module close_read: %s\n", sts.msg());

  //create array for sites
  int *site_array = new int[array_size];
  
  //Call EAL to get selected sites
  sts.clear();
  EAL_GetSelectedSitesModule(array_size, site_array, sts);
  if(!sts.ok())
    fprintf(stderr, "Error handle_get_selected_sites_module calling EAL_GetSelectedSites: %s\n", sts.msg());

  //reply to socket connection.
  sts.clear();
  msg.reply(STS_OK, sts);
  if(!sts.ok())
    fprintf(stderr, "Error handle_get_selected_sites_module reply: %s\n", sts.msg());

  //send site array 
  sts.clear();
  msg.write_data((int *)site_array, array_size*sizeof(int), sts);
  if(!sts.ok())
    fprintf(stderr, "Error handle_get_selected_sites_module write_data: %s\n", sts.msg());

  //close reply
  sts.clear();
  msg.close_write(sts);
  if(!sts.ok())
    fprintf(stderr, "Error handle_get_selected_sites_module close_write: %s\n", sts.msg());

  //delete site_array
  delete []site_array;
  site_array = NULL;
}
    

void handle_get_loaded_sites_module(IPC_MSG &msg)
{
  STS sts;
  int array_size = 0;

  //read array_size
  sts.clear();
  msg.read(array_size, sts);
  if(!sts.ok())
    fprintf(stderr, "Error handle_get_loaded_sites_module read array_size: %s\n", sts.msg());

  //close read
  sts.clear();
  msg.close_read(sts);
  if(!sts.ok())
    fprintf(stderr, "Error handle_get_loaded_sites_module close_read: %s\n", sts.msg());

  //create array for sites
  int *site_array = new int[array_size];
  
  //Call EAL to get loaded sites
  sts.clear();
  EAL_GetLoadedSitesModule(array_size, site_array, sts);
  if(!sts.ok())
    fprintf(stderr, "Error handle_get_loaded_sites_module calling EAL_GetSelectedSites: %s\n", sts.msg());

  //reply to socket connection.
  sts.clear();
  msg.reply(STS_OK, sts);
  if(!sts.ok())
    fprintf(stderr, "Error handle_get_loaded_sites_module reply: %s\n", sts.msg());

  //send site array 
  sts.clear();
  msg.write_data((int *)site_array, array_size*sizeof(int), sts);
  if(!sts.ok())
    fprintf(stderr, "Error handle_get_loaded_sites_module write_data: %s\n", sts.msg());

  //close reply
  sts.clear();
  msg.close_write(sts);
  if(!sts.ok())
    fprintf(stderr, "Error handle_get_loaded_sites_module close_write: %s\n", sts.msg());

  //delete site_array
  delete []site_array;
  site_array = NULL;
}


void handle_set_wafer_coords(IPC_MSG &msg)
{
  STS sts;
  int array_size = 0;

  //read array size
  sts.clear();
  msg.read(array_size, sts);
  if(!sts.ok())
    fprintf(stderr, "Error handle_set_wafer_coords read: %s \n", sts.msg());

  //create arrays for sites and coords
  int *site_array = new int[array_size];
  int *x_coord_array = new int[array_size];
  int *y_coord_array = new int[array_size];

  //read site_array
  sts.clear();
  msg.read_data(site_array, array_size*sizeof(int), sts);
  if(!sts.ok())
    fprintf(stderr, "Error handle_set_wafer_coords site_array: %s\n", sts.msg());

  //read x coords
  sts.clear();
  msg.read_data(x_coord_array, array_size*sizeof(int), sts);
  if(!sts.ok())
    fprintf(stderr, "Error handle_set_wafer_coords x_coord_array: %s\n", sts.msg());

  sts.clear();
  msg.read_data(y_coord_array, array_size*sizeof(int), sts);
  if(!sts.ok())
    fprintf(stderr, "Error handle_set_wafer_coords y_coord_array: %s\n", sts.msg());

  //close read
  sts.clear();
  msg.close_read(sts);
  if(!sts.ok())
    fprintf(stderr, "Error handle_set_wafer_coords close_read: %s\n", sts.msg());

  //reply to socket
  sts.clear();
  msg.reply(STS_OK, sts);
  if(!sts.ok())
    fprintf(stderr, "Error handle_set_wafer_coords reply: %s\n", sts.msg());

  //close socket
  sts.clear();
  msg.close_write(sts);
  if(!sts.ok())
    fprintf(stderr, "Error handle_set_wafer_coords close_write: %s\n", sts.msg());
  
  //Send to EAL
  sts.clear();
  EAL_SetWaferCoords(array_size, site_array, x_coord_array, y_coord_array, sts);
  if(!sts.ok())
    fprintf(stderr, "Error handle_set_wafer_coords calling EAL_SetWaferCoords: %s\n", sts.msg());

  //delete arrays
  delete []site_array;
  site_array = NULL;
  delete []x_coord_array;
  x_coord_array = NULL;
  delete []y_coord_array;
  y_coord_array = NULL;
}


void handle_get_wafer_coords(IPC_MSG &msg)
{
  STS sts;
  int array_size = 0;

  //read array size
  sts.clear();
  msg.read(array_size, sts);
  if(!sts.ok())
    fprintf(stderr, "Error handle_get_wafer_coords read: %s \n", sts.msg());

  //close read
  sts.clear();
  msg.close_read(sts);
  if(!sts.ok())
    fprintf(stderr, "Error handle_get_wafer_coords close_read: %s \n", sts.msg());

  //create arrays for sites and coords
  int *site_array = new int[array_size];
  int *x_coord_array = new int[array_size];
  int *y_coord_array = new int[array_size];

  //Send to EAL
  sts.clear();
  EAL_GetWaferCoords(array_size, site_array, x_coord_array, y_coord_array, sts);
  if(!sts.ok())
    fprintf(stderr, "Error handle_get_wafer_coords calling EAL_SetWaferCoords: %s\n", sts.msg());

  //reply to socket
  sts.clear();
  msg.reply(STS_OK, sts);
  if(!sts.ok())
    fprintf(stderr, "Error handle_get_wafer_coords reply: %s\n", sts.msg());

  //send site_array
  sts.clear();
  msg.write_data(site_array, array_size*sizeof(int), sts);
  if(!sts.ok())
    fprintf(stderr, "Error handle_get_wafer_coords site_array: %s\n", sts.msg());

  //send x coords
  sts.clear();
  msg.write_data(x_coord_array, array_size*sizeof(int), sts);
  if(!sts.ok())
    fprintf(stderr, "Error handle_get_wafer_coords x_coord_array: %s\n", sts.msg());

  //send y coords
  sts.clear();
  msg.write_data(y_coord_array, array_size*sizeof(int), sts);
  if(!sts.ok())
    fprintf(stderr, "Error handle_get_wafer_coords y_coord_array: %s\n", sts.msg());

  //close write
  sts.clear();
  msg.close_write(sts);
  if(!sts.ok())
    fprintf(stderr, "Error handle_get_wafer_coords close_read: %s\n", sts.msg());

  //delete arrays
  delete []site_array;
  site_array = NULL;
  delete []x_coord_array;
  x_coord_array = NULL;
  delete []y_coord_array;
  y_coord_array = NULL;
}


void handle_get_profiler_TPA_state(IPC_MSG &msg)
{
    STS sts;
    int tpa_state = 0;

    //close read, no data to read
    msg.close_read(sts);

    //reply to the socket connection
    sts.clear();
    msg.reply(STS_OK,sts);
    if (!sts.ok())
      fprintf(stderr, "Error replying to get profiler TPA state command: %s\n",sts.msg());

    //call EAL, get result
    tpa_state = EAL_get_profiler_TPA_state(sts);
    msg.write(tpa_state,sts);
    if (!sts.ok())
	fprintf(stderr, "Error writing TPA state: %s\n",sts.msg());
    msg.close_write(sts);
}

void handle_get_profiler_TC_state(IPC_MSG &msg)
{
    STS sts;
    int tc_state = 0;

    //close read, no data to read
    msg.close_read(sts);

    //reply to the socket connection
    sts.clear();
    msg.reply(STS_OK,sts);
    if (!sts.ok())
      fprintf(stderr, "Error replying to get profiler TC state command: %s\n",sts.msg());

    //call EAL, get result
    tc_state = EAL_get_profiler_TC_state(sts);
    msg.write(tc_state,sts);
    if (!sts.ok())
	fprintf(stderr, "Error writing TC state: %s\n",sts.msg());
    msg.close_write(sts);
}

void handle_get_profiler_mode(IPC_MSG &msg)
{
    STS sts;
    EVX_PROFILER_MODE profiler_mode = EVX_PROFILER_OFF;

    //close read, no data to read
    msg.close_read(sts);

    //reply to the socket connection
    sts.clear();
    msg.reply(STS_OK,sts);
    if (!sts.ok())
      fprintf(stderr, "Error replying to get profiler TC state command: %s\n",sts.msg());

    //call EAL, get result
    profiler_mode = EAL_get_profiler_mode(sts);
    msg.write(profiler_mode,sts);
    if (!sts.ok())
	fprintf(stderr, "Error writing TC state: %s\n",sts.msg());
    msg.close_write(sts);
}

void handle_get_profiler_level(IPC_MSG &msg)
{
    STS sts;
    boolean value = FALSE;

    //close read, no data to read
    msg.close_read(sts);

    //reply to the socket connection
    sts.clear();
    msg.reply(STS_OK,sts);
    if (!sts.ok())
      fprintf(stderr, "Error replying to get profiler level command: %s\n",sts.msg());

    //call EAL, get result
    value = EAL_get_profiler_level(sts);
    msg.write(value,sts);
    if (!sts.ok())
	fprintf(stderr, "Error writing level: %s\n",sts.msg());
    msg.close_write(sts);
}

void handle_get_profiler_makecsv(IPC_MSG &msg)
{
    STS sts;
    boolean value = FALSE;

    //close read, no data to read
    msg.close_read(sts);

    //reply to the socket connection
    sts.clear();
    msg.reply(STS_OK,sts);
    if (!sts.ok())
      fprintf(stderr, "Error replying to get profiler makecsv command: %s\n",sts.msg());

    //call EAL, get result
    value = EAL_get_profiler_makecsv(sts);
    msg.write(value,sts);
    if (!sts.ok())
	fprintf(stderr, "Error writing makecsv: %s\n",sts.msg());
    msg.close_write(sts);
}

void handle_get_profiler_wfc(IPC_MSG &msg)
{
    STS sts;
    boolean value = FALSE;

    //close read, no data to read
    msg.close_read(sts);

    //reply to the socket connection
    sts.clear();
    msg.reply(STS_OK,sts);
    if (!sts.ok())
      fprintf(stderr, "Error replying to get profiler wfc command: %s\n",sts.msg());

    //call EAL, get result
    value = EAL_get_profiler_wfc(sts);
    msg.write(value,sts);
    if (!sts.ok())
	fprintf(stderr, "Error writing wfc: %s\n",sts.msg());
    msg.close_write(sts);
}

void handle_get_profiler_html(IPC_MSG &msg)
{
    STS sts;
    boolean value = FALSE;

    //close read, no data to read
    msg.close_read(sts);

    //reply to the socket connection
    sts.clear();
    msg.reply(STS_OK,sts);
    if (!sts.ok())
      fprintf(stderr, "Error replying to get profiler html command: %s\n",sts.msg());

    //call EAL, get result
    value = EAL_get_profiler_html(sts);
    msg.write(value,sts);
    if (!sts.ok())
	fprintf(stderr, "Error writing html: %s\n",sts.msg());
    msg.close_write(sts);
}

void handle_get_profiler_name(IPC_MSG &msg)
{
    STS sts;
    char *profiler_name = NULL;

    sts.clear();
    msg.reply(STS_OK,sts);
    if (!sts.ok())
	fprintf(stderr, "Error replying to GET PROFILER NAME command: %s\n",sts.msg());

    //Call EAL function.
    //Need to cast because msg.read and msg.write_lstr require int and char *, not enum and const char *
    profiler_name = (char *)EAL_get_profiler_name(sts);

    sts.clear();
    msg.write_lstr(profiler_name, sts);
    if (!sts.ok())
	fprintf(stderr, "Error writing Profiler Name: %s\n",sts.msg());

    msg.close_write(sts);
}

void handle_get_profiler_path(IPC_MSG &msg)
{
    STS sts;
    char *profiler_path = NULL;
    char default_path[]  = ""; 

    sts.clear();
    msg.reply(STS_OK,sts);
    if (!sts.ok())
	fprintf(stderr, "Error replying to GET PROFILER PATH command: %s\n",sts.msg());

    //Call EAL function.
    //Need to cast because msg.read and msg.write_lstr require int and char *, not enum and const char *
    profiler_path = (char *)EAL_get_profiler_path(sts);
    if (!profiler_path)
        profiler_path = default_path; 

    sts.clear();
    msg.write_lstr(profiler_path, sts);
    if (!sts.ok())
	fprintf(stderr, "Error writing Profiler Path: %s\n",sts.msg());

    msg.close_write(sts);
}

void handle_get_profiler_enable_stats(IPC_MSG &msg)
{
    STS sts;
    bool value = false;

    //close read, no data to read
    msg.close_read(sts);

    //reply to the socket connection
    sts.clear();
    msg.reply(STS_OK,sts);
    if (!sts.ok())
      fprintf(stderr, "Error replying to get profiler makecsv command: %s\n",sts.msg());

    //call EAL, get result
    value = EAL_get_profiler_enable_stats(sts);
    msg.write_data(&value,sizeof(value),sts);
    if (!sts.ok())
	fprintf(stderr, "Error writing enable stats: %s\n",sts.msg());
    msg.close_write(sts);
}

void handle_get_profiler_presentation(IPC_MSG &msg)
{
    STS sts;
    unsigned int value = false;

    //close read, no data to read
    msg.close_read(sts);

    //reply to the socket connection
    sts.clear();
    msg.reply(STS_OK,sts);
    if (!sts.ok())
      fprintf(stderr, "Error replying to get profiler presentation command: %s\n",sts.msg());

    //call EAL, get result
    value = EAL_get_profiler_presentation(sts);
    msg.write_data(&value,sizeof(value),sts);
    if (!sts.ok())
	fprintf(stderr, "Error writing enable stats: %s\n",sts.msg());
    msg.close_write(sts);
}

void handle_get_profiler_sample_size(IPC_MSG &msg)
{
    STS sts;
    int value = FALSE;

    //close read, no data to read
    msg.close_read(sts);

    //reply to the socket connection
    sts.clear();
    msg.reply(STS_OK,sts);
    if (!sts.ok())
      fprintf(stderr, "Error replying to get profiler makecsv command: %s\n",sts.msg());

    //call EAL, get result
    value = EAL_get_profiler_sample_size(sts);
    msg.write(value,sts);
    if (!sts.ok())
	fprintf(stderr, "Error writing sample_size: %s\n",sts.msg());
    msg.close_write(sts);
}

void handle_set_TPA_TC(IPC_MSG &msg)
{
    STS sts;
    int tpa = 0;
    int tc = 0;

    sts.clear();
    msg.read(tpa,sts);
    if (!sts.ok())
	fprintf(stderr, "Error reading tpa state: %s\n",sts.msg());

    sts.clear();
    msg.read(tc,sts);
    if (!sts.ok())
	fprintf(stderr, "Error reading tc state: %s\n",sts.msg());

    msg.close_read(sts);

    sts.clear();
    msg.reply(STS_OK,sts);
    if (!sts.ok())
	fprintf(stderr, "Error replying to SET TPA TC command: %s\n",sts.msg());

    EAL_profiler_start( tpa, tc, sts );

    msg.close_write(sts);
}

void handle_set_profiler_name(IPC_MSG &msg)
{
    STS sts;
    char profiler_name[BUFSIZ] = "";
    
    //read the program name
    sts.clear();
    msg.read_lstr_buff(profiler_name,BUFSIZ,sts);
    if (!sts.ok())
	fprintf(stderr, "Error reading the profiler name: %s\n",sts.msg());
	        
    msg.close_read(sts);

    //reply to the socket communication
    sts.clear();
    msg.reply(STS_OK,sts);
    if (!sts.ok())
	fprintf(stderr, "Error replying to PROFILER NAME command:%s\n",sts.msg());

    //call EAL library here
    EAL_set_profiler_name(profiler_name, sts);

    msg.close_write(sts);
}

void handle_set_profiler_path(IPC_MSG &msg)
{
    STS sts;
    char profiler_path[BUFSIZ] = "";
    
    //read the program path
    sts.clear();
    msg.read_lstr_buff(profiler_path,BUFSIZ,sts);
    if (!sts.ok())
	fprintf(stderr, "Error reading the profiler path: %s\n",sts.msg());
	        
    msg.close_read(sts);

    //reply to the socket communication
    sts.clear();
    msg.reply(STS_OK,sts);
    if (!sts.ok())
	fprintf(stderr, "Error replying to PROFILER PATH command:%s\n",sts.msg());

    //call EAL library here
    EAL_set_profiler_path(profiler_path, sts);

    msg.close_write(sts);
}

void handle_set_profiler_mode(IPC_MSG &msg)
{
    STS sts;
    int profiler_mode = 0;

    sts.clear();
    msg.read(profiler_mode,sts);
    if (!sts.ok())
	fprintf(stderr, "Error reading profiler_mode state: %s\n",sts.msg());

    msg.close_read(sts);

    sts.clear();
    msg.reply(STS_OK,sts);
    if (!sts.ok())
	fprintf(stderr, "Error replying to SET PROFILER MODE command: %s\n",sts.msg());

    EAL_set_profiler_mode((EVX_PROFILER_MODE) profiler_mode, sts );

    msg.close_write(sts);
}

void handle_set_profiler_level(IPC_MSG &msg)
{
    STS sts;
    boolean value = FALSE;

    sts.clear();
    msg.read(value,sts);
    if (!sts.ok())
	fprintf(stderr, "Error reading profiler_level state: %s\n",sts.msg());

    msg.close_read(sts);

    sts.clear();
    msg.reply(STS_OK,sts);
    if (!sts.ok())
	fprintf(stderr, "Error replying to SET PROFILER LEVEL command: %s\n",sts.msg());

    EAL_set_profiler_level(value, sts );

    msg.close_write(sts);
}

void handle_set_profiler_makecsv(IPC_MSG &msg)
{
    STS sts;
    boolean value = FALSE;

    sts.clear();
    msg.read(value,sts);
    if (!sts.ok())
	fprintf(stderr, "Error reading profiler_makecsv state: %s\n",sts.msg());

    msg.close_read(sts);

    sts.clear();
    msg.reply(STS_OK,sts);
    if (!sts.ok())
	fprintf(stderr, "Error replying to SET PROFILER MAKECSV command: %s\n",sts.msg());

    EAL_set_profiler_makecsv(value, sts );

    msg.close_write(sts);
}

void handle_set_profiler_wfc(IPC_MSG &msg)
{
    STS sts;
    boolean value = FALSE;

    sts.clear();
    msg.read(value,sts);
    if (!sts.ok())
	fprintf(stderr, "Error reading profiler_wfc state: %s\n",sts.msg());

    msg.close_read(sts);

    sts.clear();
    msg.reply(STS_OK,sts);
    if (!sts.ok())
	fprintf(stderr, "Error replying to SET PROFILER WFC command: %s\n",sts.msg());

    EAL_set_profiler_wfc(value, sts );

    msg.close_write(sts);
}

void handle_set_profiler_html(IPC_MSG &msg)
{
    STS sts;
    boolean value = FALSE;

    sts.clear();
    msg.read(value,sts);
    if (!sts.ok())
	fprintf(stderr, "Error reading profiler_html state: %s\n",sts.msg());

    msg.close_read(sts);

    sts.clear();
    msg.reply(STS_OK,sts);
    if (!sts.ok())
	fprintf(stderr, "Error replying to SET PROFILER HTML command: %s\n",sts.msg());

    EAL_set_profiler_html(value, sts );

    msg.close_write(sts);
}

void handle_set_profiler_enable_stats(IPC_MSG &msg)
{
    STS sts;
    boolean value = false;

    sts.clear();
    msg.read(value,sts);
    if (!sts.ok())
	fprintf(stderr, "Error reading profiler enable stats state: %s\n",sts.msg());

    msg.close_read(sts);

    sts.clear();
    msg.reply(STS_OK,sts);
    if (!sts.ok())
	fprintf(stderr, "Error replying to SET PROFILER ENABLE_STATS command: %s\n",sts.msg());

    EAL_set_profiler_enable_stats(value, sts );

    msg.close_write(sts);
}

void handle_set_profiler_presentation(IPC_MSG &msg)
{
    STS sts;
    LWORD value = 0;

    sts.clear();
    msg.read(value,sts);
    if (!sts.ok())
	fprintf(stderr, "Error reading profiler presentation state: %s\n",sts.msg());

    msg.close_read(sts);

    sts.clear();
    msg.reply(STS_OK,sts);
    if (!sts.ok())
	fprintf(stderr, "Error replying to SET PROFILER PRESENTATION command: %s\n",sts.msg());

    EAL_set_profiler_presentation((unsigned int)value, sts );

    msg.close_write(sts);
}

void handle_set_profiler_sample_size(IPC_MSG &msg)
{
    STS sts;
    int value = 0;

    sts.clear();
    msg.read(value,sts);
    if (!sts.ok())
	fprintf(stderr, "Error reading profiler sample size: %s\n",sts.msg());

    msg.close_read(sts);

    sts.clear();
    msg.reply(STS_OK,sts);
    if (!sts.ok())
	fprintf(stderr, "Error replying to SET PROFILER SAMPLE_SIZE command: %s\n",sts.msg());

    EAL_set_profiler_sample_size(value, sts );

    msg.close_write(sts);
}

void handle_set_ShowAllExecTime(IPC_MSG &msg)
{
    STS sts;
    BOOL value = FALSE;

    sts.clear();
    msg.read( value, sts );
    if( !sts.ok() )
       fprintf( stderr, "Error reading ShowAllExecTime state: %s\n", sts.msg() );

    msg.close_read( sts );

    sts.clear();
    msg.reply( STS_OK, sts );
    if( !sts.ok() )
       fprintf( stderr, "Error replying to SET ShowAllExecTime command: %s\n", sts.msg() );

    EAL_set_ShowAllExecTime( value, sts );

    msg.close_write( sts );
}

void handle_get_ShowAllExecTime(IPC_MSG &msg)
{
    STS sts;

    //close read, no data to read
    msg.close_read( sts );

    //reply to the socket connection
    sts.clear();
    msg.reply( STS_OK, sts );
    if( !sts.ok() )
       fprintf( stderr, "Error replying to get ShowAllExecTime command: %s\n", sts.msg() );

    //call EAL, get result
    bool value = EAL_get_ShowAllExecTime( sts );
    msg.write( value ? TRUE : FALSE, sts );
    if( !sts.ok() )
       fprintf( stderr, "Error getting ShowAllExecTime: %s\n", sts.msg() );
    msg.close_write( sts );
}

// BSB 150549 11-20-2013 TransientDetect support
void handle_set_TransientDetect( IPC_MSG& msg )
{
   STS sts;
   char paramName[ BUFSIZ ] = "";
   BOOL value = FALSE;

   // read the ParamName
   sts.clear();
   msg.read_lstr_buff( paramName, BUFSIZ, sts );

   if( !sts.ok() )
       fprintf( stderr, "Error reading Set TransientDetect ParamName: %s\n", sts.msg() );

   sts.clear();
   msg.read( value, sts );
   if( !sts.ok() )
       fprintf( stderr, "Error reading Set TransientDetect state: %s\n", sts.msg() );

   msg.close_read( sts );

   sts.clear();
   msg.reply( STS_OK, sts );
   if( !sts.ok() )
       fprintf( stderr, "Error replying to Set TransientDetect command: %s\n", sts.msg() );

   EAL_set_TransientDetect( paramName, value, sts );

   msg.close_write( sts );
}

// BSB 150549 11-20-2013 TransientDetect support
void handle_get_TransientDetect( IPC_MSG& msg )
{
    STS sts;
    char paramName[ BUFSIZ ] = "";

    // read the ParamName
   sts.clear();
   msg.read_lstr_buff( paramName, BUFSIZ, sts );

   if( !sts.ok() )
       fprintf( stderr, "Error reading Get TransientDetect ParamName: %s\n", paramName);

    msg.close_read( sts );

    //reply to the socket connection
    sts.clear();
    msg.reply( STS_OK, sts );
    if( !sts.ok() )
       fprintf( stderr, "Error replying to Get TransientDetect command: %s\n", sts.msg() );

    //call EAL, get result
    bool value = EAL_get_TransientDetect( paramName, sts );
    msg.write( value ? TRUE : FALSE, sts );
    if( !sts.ok() )
       fprintf( stderr, "Error getting TransientDetect: %s\n", sts.msg() );
    msg.close_write( sts );
}

void handle_recalibrate_tester(IPC_MSG &msg)
{
    STS sts;

    sts.clear();
    msg.reply(STS_OK,sts);
    if (!sts.ok())
	fprintf(stderr, "Error replying to RECLAIBRATE TESTER command: %s\n",sts.msg());

    EAL_recalibrate_tester(sts);

    msg.close_write(sts);
}

void handle_reset_digital_system(IPC_MSG &msg)
{
    STS sts;
    unsigned int reset_flags = 0;

    sts.clear();
    msg.read(reset_flags, sts);
    if (!sts.ok())
        fprintf(stderr, "Error reading digital reset flags: %s\n", sts.msg());

    msg.close_read(sts);

    sts.clear();
    msg.reply(STS_OK, sts);
    if (!sts.ok())
        fprintf(stderr, "Error replying to MTP_RESET_SYSTEM_HARDWARE command: %s\n", sts.msg());

    EAL_reset_digital_system(reset_flags);

    msg.close_write(sts);
}


void handle_addClient( IPC_MSG& msg )
{
   STS sts;
   char clientName[ BUFSIZ ] = "";

   sts.clear();
   msg.read_lstr_buff( clientName, BUFSIZ, sts );
   if( !sts.ok() )
      fprintf( stderr, "Error: addClient() - reading client name: %s\n", sts.msg() );

   int iotype = 0;
   sts.clear();
   msg.read( iotype, sts );
   if( !sts.ok() )
      fprintf( stderr, "Error: addClient() - reading iotype: %s\n", sts.msg() );

   msg.close_read( sts );

   sts.clear();
   msg.reply( STS_OK, sts );
   if( !sts.ok() )
      fprintf( stderr, "Error: addClient() - replying: %s\n", sts.msg() );

   EAL_addClient( clientName, iotype);

   sts.clear();
   msg.close_write( sts );
}

void handle_delClient( IPC_MSG& msg )
{
   STS sts;
   char clientName[ BUFSIZ ] = "";

   sts.clear();
   msg.read_lstr_buff( clientName, BUFSIZ, sts );
   if( !sts.ok() )
      fprintf( stderr, "Error: delClient() - reading client name: %s\n", sts.msg() );

   int iotype = 0;
   sts.clear();
   msg.read( iotype, sts );
   if( !sts.ok() )
      fprintf( stderr, "Error: delClient() - reading iotype: %s\n", sts.msg() );

   msg.close_read( sts );

   sts.clear();
   msg.reply( STS_OK, sts );
   if( !sts.ok() )
      fprintf( stderr, "Error: delClient() - replying: %s\n", sts.msg() );

   EAL_delClient( clientName, iotype);

   sts.clear();
   msg.close_write( sts );
}


void handle_set_fault_check(IPC_MSG &msg)
{
  STS sts;
  boolean state;

  sts.clear();
  msg.read(state, sts);
  if(!sts.ok())
    fprintf(stderr, "Error handle_set_fault_check reading state: %s\n", sts.msg());

  sts.clear();
  msg.close_read(sts);
  if(!sts.ok())
    fprintf(stderr, "Error handle_set_fault_check close read: %s\n", sts.msg());

  //reply to socket
  sts.clear();
  msg.reply(STS_OK, sts);
  if(!sts.ok())
    fprintf(stderr, "Error handle_set_fault_check reply: %s\n", sts.msg());

  //close socket
  sts.clear();
  msg.close_write(sts);
  if(!sts.ok())
    fprintf(stderr, "Error handle_set_fault_check close write: %s\n", sts.msg());

  //Call EAL SetFaultCheck
  sts.clear();
  EAL_SetFaultCheck(state, sts);
  if(!sts.ok())
    fprintf(stderr, "Error handle_set_fault_check calling EAL_SetFaultCheck: %s\n", sts.msg());
}


void handle_get_fault_check(IPC_MSG &msg)
{
  STS sts;
  
  sts.clear();
  msg.close_read(sts);
  if(!sts.ok())
    fprintf(stderr, "Error handle_get_fault_check close read: %s\n", sts.msg());

  sts.clear();
  msg.reply(STS_OK, sts);
  if(!sts.ok())
    fprintf(stderr, "Error handle_get_fault_check reply: %s\n", sts.msg());
  
  sts.clear();
  boolean state = EAL_GetFaultCheck(sts);
  if(!sts.ok())
    fprintf(stderr, "Error handle_get_fault_check calling EAL_GetFaultCheck: %s\n", sts.msg());

  sts.clear();
  msg.write(state, sts);
  if(!sts.ok())
    fprintf(stderr, "Error handle_get_fault_check write: %s\n", sts.msg());

  sts.clear();
  msg.close_write(sts);
  if(!sts.ok())
    fprintf(stderr, "Error handle_get_fault_check close write: %s\n", sts.msg());
}

void handle_prepend_ltxpath(IPC_MSG& msg)
{
   STS sts;
   char path[ BUFSIZ ] = "";

   sts.clear();
   msg.read_lstr_buff( path, BUFSIZ, sts );
   if( !sts.ok() )
      fprintf( stderr, "Error: prepend_ltxpath() - reading path: %s\n", sts.msg() );

   msg.close_read( sts );

   sts.clear();
   msg.reply( STS_OK, sts );
   if( !sts.ok() )
      fprintf( stderr, "Error: prepend_ltxpath() - replying: %s\n", sts.msg() );

   EAL_prepend_LTXPATH( path);

   sts.clear();
   msg.close_write( sts );
} 

void handle_execute_test_flow(IPC_MSG& msg)
{
  STS sts;
  evo_flow_entry_point entry_point = EVOF_NOT_ENTRY_POINT;

  sts.clear();
  msg.read_data(&entry_point, sizeof(entry_point), sts);
  if(!sts.ok())
    fprintf(stderr, "Error handle_execute_test_flow reading flow entry point: %s\n", 
            sts.msg());
  
  sts.clear();
  msg.close_read(sts);

  //reply to socket connection
  sts.clear();
  msg.reply(STS_OK, sts);
  if(!sts.ok())
    fprintf(stderr, "Error handle_execute_test_flow reply: %s\n", sts.msg());

  //call EAL
  EAL_execute_test_flow((evo_flow_entry_point)entry_point, false, sts);
  
  //close socket
  sts.clear();
  msg.close_write(sts);
}

void handle_execute_flow(IPC_MSG& msg)
{
  STS sts;
  evo_flow_entry_point entry_point = EVOF_NOT_ENTRY_POINT;

  sts.clear();
  msg.read_data(&entry_point, sizeof(entry_point), sts);
  if(!sts.ok())
    fprintf(stderr, "Error handle_execute_flow reading flow entry point: %s\n", sts.msg());
  
  sts.clear();
  msg.close_read(sts);

  //reply to socket connection
  sts.clear();
  msg.reply(STS_OK, sts);
  if(!sts.ok())
    fprintf(stderr, "Error handle_execute_flow reply: %s\n", sts.msg());

  //call EAL
  EAL_execute_flow((evo_flow_entry_point)entry_point, false, sts);
  
  //close socket
  sts.clear();
  msg.close_write(sts);
}

void handle_execute_flow_with_reset(IPC_MSG& msg)
{
  STS sts;
  evo_flow_entry_point entry_point = EVOF_NOT_ENTRY_POINT;

  sts.clear();
  msg.read_data(&entry_point, sizeof(entry_point), sts);
  if(!sts.ok())
    fprintf(stderr, "Error handle_execute_flow_with_reset reading flow entry point: %s\n", sts.msg());
  
  sts.clear();
  msg.close_read(sts);

  //reply to socket connection
  sts.clear();
  msg.reply(STS_OK, sts);
  if(!sts.ok())
    fprintf(stderr, "Error handle_execute_flow_with_reset reply: %s\n", sts.msg());

  //call EAL
  EAL_execute_flow_with_reset((evo_flow_entry_point)entry_point, sts);
  
  //close socket
  sts.clear();
  msg.close_write(sts);
}

void handle_SetForcePatternReload( IPC_MSG& msg )
{
   STS sts;

   boolean new_value = TRUE;
   sts.clear();
   msg.read_data( &new_value, sizeof( new_value ), sts );
   if( !sts.ok() )
      fprintf( stderr, "Error: SetForcePatternReload() -- reading new "
               "value: %s\n", sts.msg() );

   boolean flow_level_scope = TRUE;
   sts.clear();
   msg.read_data( &flow_level_scope, sizeof( flow_level_scope ), sts );
   if( !sts.ok() )
      fprintf( stderr, "Error: SetForcePatternReload() -- reading flow "
               "level scope: %s\n", sts.msg() );

   msg.close_read( sts );

   sts.clear();
   msg.reply( STS_OK, sts );
   if( !sts.ok() )
      fprintf( stderr, "Error: SetForcePatternReload() -- replying: %s\n",
               sts.msg() );

   EAL_SetForcePatternReload( new_value, flow_level_scope );
   sts.clear();
   msg.close_write( sts );
}

void handle_GetForcePatternReload( IPC_MSG& msg )
{
   STS sts;
   boolean flow_level_scope = TRUE;
   sts.clear();
   msg.read_data( &flow_level_scope, sizeof( flow_level_scope ), sts );
   if( !sts.ok() )
      fprintf( stderr, "Error: GetForcePatternReload() -- reading flow "
               "level scope: %s\n", sts.msg() );

   msg.close_read( sts );

   sts.clear();
   msg.reply( STS_OK, sts );
   if( !sts.ok() )
      fprintf( stderr, "Error: GetForcePatternReload() -- replying: %s\n",
               sts.msg() );

   EVP_OverrideMode result = EAL_GetForcePatternReload( flow_level_scope );
   msg.write( result, sts );
   if( !sts.ok() )
      fprintf( stderr, "Error: GetForcePatternReload() -- writing mode"
               " %d: %s\n", result, sts.msg() );

   sts.clear();
   msg.close_write( sts );
}

void handle_SetSkipPatternLoad( IPC_MSG& msg )
{
   STS sts;

   boolean new_value = TRUE;
   sts.clear();
   msg.read_data( &new_value, sizeof( new_value ), sts );
   if( !sts.ok() )
      fprintf( stderr, "Error: SetSkipPatternLoad() -- reading new "
               "value: %s\n", sts.msg() );

   msg.close_read( sts );

   sts.clear();
   msg.reply( STS_OK, sts );
   if( !sts.ok() )
      fprintf( stderr, "Error: SetSkipPatternLoad() -- replying: %s\n",
               sts.msg() );

   EAL_SetSkipPatternLoad( new_value );
   sts.clear();
   msg.close_write( sts );
}

void handle_GetSkipPatternLoad( IPC_MSG& msg )
{
   STS sts;
   msg.close_read( sts );

   sts.clear();
   msg.reply( STS_OK, sts );
   if( !sts.ok() )
      fprintf( stderr, "Error: GetSkipPatternLoad() -- replying: %s\n",
               sts.msg() );

   boolean new_value = EAL_GetSkipPatternLoad();
   msg.write( new_value, sts );
   if( !sts.ok() )
      fprintf( stderr, "Error: GetSkipPatternLoad() -- writing flag"
               " %s: %s\n", ( new_value ? "TRUE" : "FALSE" ), sts.msg() );

   sts.clear();
   msg.close_write( sts );
}


//-h- void handle_check_program_changed(IPC_MSG &msg)
//   This function handles the check_program_changed command and calls the EAL command
//
void handle_check_program_changed(IPC_MSG &msg)
    {
    STS sts;
    BOOL bool_result = FALSE;

    //reply to the socket communication
    sts.clear();
    msg.reply(STS_OK,sts);
    if (!sts.ok())
	fprintf(stderr, "Error handle_check_program_changed reply:%s\n",sts.msg());

    //call EAL library here
    EAL_check_program_changed(bool_result,sts);
    if (!sts.ok())
	fprintf(stderr, "Error from EAL_check_program_changed:%s\n",sts.msg());
   
    //send the result of the reset
    sts.clear();
    msg.write(bool_result,sts);
    if(!sts.ok())
	fprintf(stderr, "Error handle_check_program_changed write: %s\n",sts.msg());

    sts.clear();
    msg.close_write(sts);
    if(!sts.ok())
      fprintf(stderr, "Error handle_check_program_changed close_write: %s\n", sts.msg());
    }


void handle_objmanAbort( IPC_MSG& msg )
{
  STS sts;
  BOOL bool_result = FALSE;
  int obj_action = 0;

  //read the action type
  sts.clear();
  msg.read(obj_action, sts);
  if(!sts.ok())
    fprintf(stderr, "Error handle_objmanAbort read: %s\n", sts.msg());

  //close read
  sts.clear();
  msg.close_read(sts);
  if(!sts.ok())
    fprintf(stderr, "Error handle_objmanAbort close_read: %s\n", sts.msg());

  //reply to socket
  sts.clear();
  msg.reply(STS_OK, sts);
  if(!sts.ok())
    fprintf(stderr, "Error handle_objmanAbort reply: %s\n", sts.msg());

  
  //call EAL
  EAL_objman_abort(bool_result, (EVX_OBJMAN_ABORT_TYPE)obj_action);
  
  //send result of abort
  sts.clear();
  msg.write(bool_result, sts);
  if(!sts.ok())
    fprintf(stderr, "Error handle_objmanAbort write: %s\n", sts.msg());

  //close write
  sts.clear();
  msg.close_write(sts);
  if(!sts.ok())
    fprintf(stderr, "Error handle_objmanAbort close_write: %s\n", sts.msg());

}


void handle_get_bin_name (IPC_MSG& msg) 
{
  STS sts;
  char bin_name[BUFSIZ];    
  int bin_num = 0;

  // read the bin number
  sts.clear();
  msg.read_data(&bin_num, sizeof(bin_num), sts);
  if(!sts.ok())
    fprintf(stderr, "Error in handle_get_bin_name read_data: %s\n", sts.msg());

  // close read
  sts.clear();
  msg.close_read(sts);
  if(!sts.ok())
    fprintf(stderr, "Error in handle_get_bin_name close_read: %s\n", sts.msg());

  // send reply
  sts.clear();
  msg.reply(STS_OK, sts);
  if(!sts.ok())
    fprintf(stderr, "Error in handle_get_bin_name reply: %s\n", sts.msg());

  // Call EAL to get bin name
  sts.clear();
  EAL_get_bin_name(bin_name, bin_num, sts);
  if(!sts.ok())
    fprintf(stderr, "Error in handle_get_bin_name EAL_get_bin_name: %s\n", sts.msg());

  // send reply data
  sts.clear();
  msg.write_lstr(bin_name, sts);
  if(!sts.ok())
    fprintf(stderr, "Error in handle_get_bin_name write_lstr: %s\n", sts.msg());

  // close
  sts.clear();
  msg.close_write(sts);
  if(!sts.ok())
    fprintf(stderr, "Error in handle_get_bin_name close_write: %s\n", sts.msg());
  
}



//-h- void handle_get_max_bin_objects(IPC_MSG& msg) 
//This function gets the max bin information from the Envision Access Library.
//The purpose of this function is to get the maximum bin count which is used to get the bin information to the client.

void handle_get_max_bin_objects (IPC_MSG& msg) 
{
    STS sts;
    int bin_objects = 0;

    //reply to the socket communication
    sts.clear();
    msg.reply(STS_OK,sts);
    if (!sts.ok())
	fprintf(stderr, "Error handle_get_max_bin_objects reply:%s\n",sts.msg());

    //call EAL library here
    EAL_get_max_bin_objects(bin_objects,sts);
    if (!sts.ok())
	fprintf(stderr, "Error from EAL_get_max_bin_objects:%s\n",sts.msg());
   
    //send the result of the reset
    sts.clear();
    msg.write(bin_objects,sts);
    if(!sts.ok())
	fprintf(stderr, "Error handle_get_max_bin_objects write: %s\n",sts.msg());

    sts.clear();
    msg.close_write(sts);
    if(!sts.ok())
      fprintf(stderr, "Error handle_get_max_bin_objects close_write: %s\n", sts.msg());
    }

//-h- void handle_get_num_loaded_patterns(IPC_MSG& msg) 
//This function gets the total number of loaded patterns 

void handle_get_num_loaded_patterns (IPC_MSG& msg) 
{
  STS sts;
  int num_loaded_pats  = 0;
  
  //reply to the socket communication
  sts.clear();
  msg.reply(STS_OK,sts);
  if (!sts.ok())
    fprintf(stderr, "Error in GET_NUM_LOADED_PATTERNS reading number: %s\n", sts.msg());
  
  //call EAL library here
  EAL_get_num_loaded_patterns(num_loaded_pats , sts);
  if(!sts.ok())
    fprintf(stderr, "Error in GET_NUM_LOADED_PATTERNS  call: %s\n", sts.msg());
  
  //send the number of patterns loaded
  sts.clear();
  msg.write(num_loaded_pats,sts);
  if(!sts.ok())
    fprintf(stderr, "Error in handle_get_num_loaded_patterns write_data: %s\n", sts.msg());
  
  // close write
  sts.clear();
  msg.close_write(sts);
  if(!sts.ok())
    fprintf(stderr, "Error in handle_get_num_loaded_patterns close_write: %s\n", sts.msg());
}


//-h- void handle_get_loaded_patterns(IPC_MSG& msg) 
//This function gets the list of loaded patterns 

void handle_get_loaded_patterns (IPC_MSG& msg) 
{
  STS sts;
  int num_loaded_pats = 0;
  
  //read the array size from the socket
  sts.clear();
  msg.read(num_loaded_pats, sts);
  if(!sts.ok())
    fprintf(stderr, "Error in GET_LOADED_PATTERNS reading number: %s\n", sts.msg());
    
  //close read
  sts.clear();
  msg.close_read(sts);
  if(!sts.ok())
    fprintf(stderr, "Error in GET_LOADED_PATTERNS close read: %s\n", sts.msg());
    
  //get ready to reply
  sts.clear();
  msg.reply(STS_OK, sts);
  if(!sts.ok())
    fprintf(stderr,"Error in GET_LOADED_PATTERNS reply: %s\n", sts.msg());

  char **loaded_pats = new char*[num_loaded_pats];
  for(int j = 0 ; j < num_loaded_pats ; j++)
  {
    loaded_pats[j] = new char[BUFSIZ];
  }

  //call EAL
  sts.clear();
  EAL_get_loaded_patterns(num_loaded_pats ,loaded_pats , sts);
  if(!sts.ok())
    fprintf(stderr, "Error in GET_LOADED_PATTERNS  call: %s\n", sts.msg());
  
  //send reply data
  for(int kk=0; kk < num_loaded_pats  ;kk ++)
  {
    sts.clear();
    msg.write_lstr(loaded_pats[kk], sts);
    if(!sts.ok())
      fprintf(stderr, "Error in handle_get_loaded_patterns write_data: %s\n", sts.msg());
  }
	
  // close write
    sts.clear();
    msg.close_write(sts);
    if(!sts.ok())
	fprintf(stderr, "Error in handle_get_loaded_patterns close_write: %s\n", sts.msg());

    for(int jj=0;jj < num_loaded_pats ;jj++){
       delete[] loaded_pats[jj];
     }
    delete []loaded_pats;

}

//-h- void handle_get_bin_info(IPC_MSG& msg) 
//This function gets the information from the Envision Access Library.
//The purpose of this function is to deliver the bin information to the client.

void handle_get_bin_info (IPC_MSG& msg) 
{
    STS sts;
    int array_size =0;
    char **bin_name= NULL;
    int *bin_count= NULL;
    int *hwbin = NULL;
    int *swbin = NULL;
    char **bin_type = NULL;

    //read the array size from the socket
    sts.clear();
    msg.read(array_size, sts);
    if(!sts.ok())
	fprintf(stderr, "Error in GET_BIN_INFO reading number: %s\n", sts.msg());
    
    //close read
    sts.clear();
    msg.close_read(sts);
    if(!sts.ok())
	fprintf(stderr, "Error in GET_BIN_INFO close read: %s\n", sts.msg());
    
    //get ready to reply
    sts.clear();
    msg.reply(STS_OK, sts);
    if(!sts.ok())
	fprintf(stderr,"Error in GET_BIN_INFO reply: %s\n", sts.msg());
    
    //create memory to hold arrays
    bin_name  = new char*[array_size];
    bin_count = new int[array_size ];
    hwbin     = new int[array_size];
    swbin     = new int[array_size];
    bin_type  = new char*[array_size];

    for (int ii=0; ii < (array_size );ii++)
    {
       bin_name[ii] = new char[BUFSIZ];
       bin_type[ii] = new char[BUFSIZ];
    }
    
    //call EAL
     sts.clear();
     EAL_get_bin_info(array_size,bin_name,bin_count,hwbin,swbin ,bin_type,sts);
     if(!sts.ok())
	 fprintf(stderr, "Error in GET_BIN_INFO EAL call: %s\n", sts.msg());

  //send reply data
    for(int kk=0; kk < array_size  ;kk ++)
    {
	sts.clear();
	msg.write_lstr(bin_name[kk], sts);
	if(!sts.ok())
	   fprintf(stderr, "Error in handle_get_bin_info read_data: %s\n", sts.msg());
    }
	
    sts.clear();
    msg.write_data((int *)bin_count, array_size*sizeof(int), sts);
    if(!sts.ok())
	fprintf(stderr, "Error in handle_get_bin_info write_data: %s\n", sts.msg());
    
    sts.clear();
    msg.write_data((int *)hwbin, array_size*sizeof(int), sts);
    if(!sts.ok())
	fprintf(stderr, "Error in handle_get_bin_info write_data: %s\n", sts.msg());

    sts.clear();
    msg.write_data((int *)swbin, array_size*sizeof(int), sts);
    if(!sts.ok())
	fprintf(stderr, "Error in handle_get_bin_info write_data: %s\n", sts.msg());
    
    for(int j=0; j < array_size  ;j ++)
    {
	sts.clear();
	msg.write_lstr(bin_type[j], sts);
	if(!sts.ok())
	   fprintf(stderr, "Error in handle_get_bin_info read_data: %s\n", sts.msg());
    }
   

    // close write
    sts.clear();
    msg.close_write(sts);
    if(!sts.ok())
	fprintf(stderr, "Error in handle_get_bin_info close_write: %s\n", sts.msg());

    for(int jj=0;jj< array_size ;jj++){
	delete [] bin_name[jj];
     }
    delete []bin_name;

    delete [] bin_count;
    bin_count = NULL;
    
    delete []hwbin;
    hwbin = NULL;

    delete []swbin;
    swbin = NULL;
    
    for(int i=0;i< array_size ;i++){
       delete [] bin_type[i];
    }
    delete []bin_type;
}

//-h- void handle_get_bin_counts( IPC_MSG& msg);
//
void handle_get_bin_counts( IPC_MSG& msg)
{
    STS sts;
    char bin_name[BUFSIZ] = "";    
    unsigned int site = 0;

    // read the bin name
    sts.clear();
    msg.read_lstr_buff(bin_name, BUFSIZ, sts);
    if(!sts.ok())
	fprintf(stderr, "Error in handle_get_bin_counts read_data: %s\n", sts.msg());

    // read the site
    sts.clear();
    msg.read(site);
    if(!sts.ok())
	fprintf(stderr, "Error in handle_get_bin_counts read_data: %s\n", sts.msg());

    // close read
    sts.clear();
    msg.close_read(sts);
    if(!sts.ok())
	fprintf(stderr, "Error in handle_get_bin_counts close_read: %s\n", sts.msg());

    // send reply
    sts.clear();
    msg.reply(STS_OK, sts);
    if(!sts.ok())
	fprintf(stderr, "Error in handle_get_bin_counts reply: %s\n", sts.msg());

    // Call EAL to get bin counts
    sts.clear();
    unsigned int count = 0;
    unsigned int totalCount = 0;
    bool status = EAL_get_bin_counts(bin_name, site, count, totalCount, sts);
    if(!sts.ok())
	fprintf(stderr, "Error in handle_get_bin_counts EAL_get_bin_counts: %s\n", 
		sts.msg());

    // send reply data
    sts.clear();
    msg.write(count, sts);
    if(!sts.ok())
	fprintf(stderr, "Error in handle_get_bin_counts write: %s\n", sts.msg());

    sts.clear();
    msg.write(totalCount, sts);
    if(!sts.ok())
	fprintf(stderr, "Error in handle_get_bin_counts write: %s\n", sts.msg());

    sts.clear();
    msg.write(status, sts);
    if(!sts.ok())
	fprintf(stderr, "Error in handle_get_bin_counts write: %s\n", sts.msg());

    // close
    sts.clear();
    msg.close_write(sts);
    if(!sts.ok())
	fprintf(stderr, "Error in handle_get_bin_counts close_write: %s\n", sts.msg());
}


// -h- void handle_verify_pattern(IPC_MSG& msg) 
// This function verifies the status of pattern,from the Envision Access Library.
// The purpose of this function is to deliver the status of  the pattern name passed in the external function.

void handle_verify_pattern( IPC_MSG& msg)
{
   STS sts;
   char *pat_name = new char[BUFSIZ];
   //char pat_name[BUFSIZ] = "";
   boolean bool_status = FALSE;

   //read the name of the pattern to be verified
    sts.clear();
    msg.read_lstr_buff(pat_name,BUFSIZ,sts);
    if (!sts.ok())
	fprintf(stderr, "Error reading the pattern name to be verified: %s\n",sts.msg());
    
    boolean enable_log = FALSE;
    sts.clear();
    msg.read( enable_log, sts );
    if( !sts.ok() )
      fprintf( stderr, "Error: Verify_Pattern()-- reading enable_log: %s\n", sts.msg() );

    sts.clear();
    msg.close_read(sts);

    //reply to the socket communication
    sts.clear();
    msg.reply(STS_OK,sts);
    if (!sts.ok())
	fprintf(stderr, "Error handle_verify_pattern reply:%s\n",sts.msg());

    // close write before call to EAL so we don't timeout.
    sts.clear();
    msg.close_write(sts);
    if(!sts.ok())
      fprintf(stderr, "Error handle_verify_pattern close_write: %s\n", sts.msg());
   

    //call EAL library here
    EAL_verify_pattern(pat_name, enable_log,sts);
    if (!sts.ok())
	fprintf(stderr, "Error from EAL_verify_pattern:%s\n",sts.msg());
  
    delete [] pat_name;
}

//-h- void handle_verify_patterns(IPC_MSG& msg) 
//This function runs a pattern verify on all the patterns.
//
void handle_verify_patterns( IPC_MSG& msg)
{
   STS sts;
   char pat_name[BUFSIZ] = "";
   boolean bool_status = FALSE;

   boolean enable_log = FALSE;
   sts.clear();
   msg.read( enable_log, sts );
   if( !sts.ok() )
     fprintf( stderr, "Error: Verify_Pattern() -- reading enable_log: %s\n", sts.msg() );

   sts.clear();
   msg.close_read(sts);

   //reply to the socket communication
    sts.clear();
    msg.reply(STS_OK,sts);
    if (!sts.ok())
	fprintf(stderr, "Error handle_verify_patterns reply: %s\n",sts.msg());

    // cloese the socket before calling EAL so we don't timeout.
    sts.clear();
    msg.close_write(sts);
    if(!sts.ok())
      fprintf(stderr, "Error handle_verify_patterns close_write: %s\n", sts.msg());

    //call EAL library here
    EAL_verify_patterns(enable_log, sts);
    if (!sts.ok())
	fprintf(stderr, "Error from EAL_verify_patterns:%s\n",sts.msg());
  
}
 
//------------------------------------------------------------------------------
void handle_getMainBackgroundResults( IPC_MSG& msg )
{
   STS sts;
   sts.clear();
   msg.close_read( sts );

   sts.clear();
   msg.reply( STS_OK, sts );
   if( !sts.ok() )
      fprintf( stderr, "Error replying to get main background results command: %s\n", sts.msg() );

   bool flag = EAL_getMainBackgroundResults( sts );
   msg.write( flag ? TRUE : FALSE, sts );

   if( !sts.ok() ) fprintf( stderr, "Error writting main background results: %s\n", sts.msg() );
   msg.close_write( sts );
}

//------------------------------------------------------------------------------
void handle_enableMainBackgroundResults( IPC_MSG& msg )
{
   STS sts;
   sts.clear();
   msg.reply( STS_OK, sts );
   if( !sts.ok() )
      fprintf( stderr, "Error replying to enable main background results command: %s\n", sts.msg() );

   bool success = EAL_enableMainBackgroundResults( sts );

   sts.clear();
   msg.write( int( success ), sts );
   if( !sts.ok() )
      fprintf( stderr, "Error writing status value: %s\n", sts.msg() );

   msg.close_write( sts );
}

//------------------------------------------------------------------------------
void handle_disableMainBackgroundResults( IPC_MSG& msg )
{
   STS sts;
   sts.clear();
   msg.reply( STS_OK, sts );
   if( !sts.ok() )
      fprintf( stderr, "Error replying to disable main background results command: %s\n", sts.msg() );

   bool success = EAL_disableMainBackgroundResults( sts );

   sts.clear();
   msg.write( int( success ), sts );
   if( !sts.ok() )
      fprintf( stderr, "Error writing status value: %s\n", sts.msg() );

   msg.close_write( sts );
}

//------------------------------------------------------------------------------

void handle_is_log_defined( IPC_MSG& msg )
{
   const char* func_name = "isLogDefined()";
   STS sts;

   sts.clear();
   char name[ BUFSIZ ] = "";
   msg.read_lstr_buff( name, BUFSIZ, sts );

   if( !sts.ok() )
      fprintf( stderr, "Error: %s - reading name: %s\n", func_name, sts.msg() );

   sts.clear();
   msg.close_read( sts );

   sts.clear();
   msg.reply( STS_OK, sts );
   if( !sts.ok() )
      fprintf( stderr, "Error: %s - replying: %s\n", func_name, sts.msg() );

   int ans = EAL_isLogDefined( name );
   if( !sts.ok() )
      fprintf( stderr, "Error: %s - calling EAL_%s: %s\n", func_name, func_name, sts.msg() );

   sts.clear();
   msg.write( ans, sts );

   if( !sts.ok() )
      fprintf( stderr, "Error: %s - write: %s\n", func_name, sts.msg() );

   sts.clear();
   msg.close_write( sts );
}

void handle_log_num_columns( IPC_MSG& msg )
{
   const char* func_name = "LogNumColumns()";
   STS sts;

   sts.clear();
   char name[ BUFSIZ ] = "";
   msg.read_lstr_buff( name, BUFSIZ, sts );

   if( !sts.ok() )
      fprintf( stderr, "Error: %s - reading name: %s\n", func_name, sts.msg() );

   sts.clear();
   msg.close_read( sts );

   sts.clear();
   msg.reply( STS_OK, sts );
   if( !sts.ok() )
      fprintf( stderr, "Error: %s - replying: %s\n", func_name, sts.msg() );

   int ans = EAL_LogNumColumns( name );
   if( !sts.ok() )
      fprintf( stderr, "Error: %s - calling EAL_%s: %s\n", func_name, func_name, sts.msg() );

   sts.clear();
   msg.write( ans, sts );

   if( !sts.ok() )
      fprintf( stderr, "Error: %s - write: %s\n", func_name, sts.msg() );

   sts.clear();
   msg.close_write( sts );
}

void handle_log_num_rows( IPC_MSG& msg )
{
   const char* func_name = "LogNumRows()";
   STS sts;

   sts.clear();
   char name[ BUFSIZ ] = "";
   msg.read_lstr_buff( name, BUFSIZ, sts );

   if( !sts.ok() )
      fprintf( stderr, "Error: %s - reading name: %s\n", func_name, sts.msg() );

   sts.clear();
   int col = 0;
   msg.read( col, sts );

   if( !sts.ok() )
      fprintf( stderr, "Error: %s - reading column: %s\n", func_name, sts.msg() );

   sts.clear();
   msg.close_read( sts );

   sts.clear();
   msg.reply( STS_OK, sts );
   if( !sts.ok() )
      fprintf( stderr, "Error: %s - replying: %s\n", func_name, sts.msg() );

   int ans = EAL_LogNumRows( name, col );
   if( !sts.ok() )
      fprintf( stderr, "Error: %s - calling EAL_%s: %s\n", func_name, func_name, sts.msg() );

   sts.clear();
   msg.write( ans, sts );

   if( !sts.ok() )
      fprintf( stderr, "Error: %s - write: %s\n", func_name, sts.msg() );

   sts.clear();
   msg.close_write( sts );
}

void handle_log_get_data_int( IPC_MSG& msg )
{
   const char* func_name = "LogGetIntData()";
   STS sts;

   sts.clear();
   char name[ BUFSIZ ] = "";
   msg.read_lstr_buff( name, BUFSIZ, sts );

   if( !sts.ok() )
      fprintf( stderr, "Error: %s - reading name: %s\n", func_name, sts.msg() );

   sts.clear();
   int col = 0;
   msg.read( col, sts );

   if( !sts.ok() )
      fprintf( stderr, "Error: %s - reading column: %s\n", func_name, sts.msg() );

   sts.clear();
   int row = 0;
   msg.read( row, sts );

   if( !sts.ok() )
      fprintf( stderr, "Error: %s - reading row: %s\n", func_name, sts.msg() );

   sts.clear();
   int site = 0;
   msg.read( site, sts );

   if( !sts.ok() )
      fprintf( stderr, "Error: %s - reading site: %s\n", func_name, sts.msg() );

   sts.clear();
   msg.close_read( sts );

   sts.clear();
   msg.reply( STS_OK, sts );
   if( !sts.ok() )
      fprintf( stderr, "Error: %s - replying: %s\n", func_name, sts.msg() );

   int ans = EAL_LogGetIntData( name, col, row, site );
   if( !sts.ok() )
      fprintf( stderr, "Error: %s - calling EAL_%s: %s\n", func_name, func_name, sts.msg() );

   sts.clear();
   msg.write( ans, sts );

   if( !sts.ok() )
      fprintf( stderr, "Error: %s - write: %s\n", func_name, sts.msg() );

   sts.clear();
   msg.close_write( sts );
}

void handle_log_get_data_double( IPC_MSG& msg )
{
   const char* func_name = "LogGetDoubleData()";
   STS sts;

   sts.clear();
   char name[ BUFSIZ ] = "";
   msg.read_lstr_buff( name, BUFSIZ, sts );

   if( !sts.ok() )
      fprintf( stderr, "Error: %s - reading name: %s\n", func_name, sts.msg() );

   sts.clear();
   int col = 0;
   msg.read( col, sts );

   if( !sts.ok() )
      fprintf( stderr, "Error: %s - reading column: %s\n", func_name, sts.msg() );

   sts.clear();
   int row = 0;
   msg.read( row, sts );

   if( !sts.ok() )
      fprintf( stderr, "Error: %s - reading row: %s\n", func_name, sts.msg() );

   sts.clear();
   int site = 0;
   msg.read( site, sts );

   if( !sts.ok() )
      fprintf( stderr, "Error: %s - reading site: %s\n", func_name, sts.msg() );

   sts.clear();
   msg.close_read( sts );

   sts.clear();
   msg.reply( STS_OK, sts );
   if( !sts.ok() )
      fprintf( stderr, "Error: %s - replying: %s\n", func_name, sts.msg() );

   double ans = EAL_LogGetDoubleData( name, col, row, site );
   if( !sts.ok() )
      fprintf( stderr, "Error: %s - calling EAL_%s: %s\n", func_name, func_name, sts.msg() );

   sts.clear();
   msg.write_data( &ans, sizeof( double ), sts );

   if( !sts.ok() )
      fprintf( stderr, "Error: %s - write: %s\n", func_name, sts.msg() );

   sts.clear();
   msg.close_write( sts );
}

void handle_log_get_data_char( IPC_MSG& msg )
{
   const char* func_name = "LogGetStringData()";
   STS sts;

   sts.clear();
   char name[ BUFSIZ ] = "";
   msg.read_lstr_buff( name, BUFSIZ, sts );

   if( !sts.ok() )
      fprintf( stderr, "Error: %s - reading name: %s\n", func_name, sts.msg() );

   sts.clear();
   int col = 0;
   msg.read( col, sts );

   if( !sts.ok() )
      fprintf( stderr, "Error: %s - reading column: %s\n", func_name, sts.msg() );

   sts.clear();
   int row = 0;
   msg.read( row, sts );

   if( !sts.ok() )
      fprintf( stderr, "Error: %s - reading row: %s\n", func_name, sts.msg() );

   sts.clear();
   int site = 0;
   msg.read( site, sts );

   if( !sts.ok() )
      fprintf( stderr, "Error: %s - reading site: %s\n", func_name, sts.msg() );

   sts.clear();
   msg.close_read( sts );

   sts.clear();
   msg.reply( STS_OK, sts );
   if( !sts.ok() )
      fprintf( stderr, "Error: %s - replying: %s\n", func_name, sts.msg() );

   char* ans = EAL_LogGetStringData( name, col, row, site );
   if( !sts.ok() )
      fprintf( stderr, "Error: %s - calling EAL_%s: %s\n", func_name, func_name, sts.msg() );

   sts.clear();
   msg.write_lstr(( ans ? ans : (char*)"" ), sts );

   if( !sts.ok() )
      fprintf( stderr, "Error: %s - write: %s\n", func_name, sts.msg() );

   sts.clear();
   msg.close_write( sts );
}

void handle_log_get_storage_int( IPC_MSG& msg )
{
   const char* func_name = "LogGetData(IntStorage)";
   STS sts;

   sts.clear();
   char name[ BUFSIZ ] = "";
   msg.read_lstr_buff( name, BUFSIZ, sts );

   if( !sts.ok() )
      fprintf( stderr, "Error: %s - reading name: %s\n", func_name, sts.msg() );

   sts.clear();
   int col = 0;
   msg.read( col, sts );

   if( !sts.ok() )
      fprintf( stderr, "Error: %s - reading column: %s\n", func_name, sts.msg() );

   sts.clear();
   int site = 0;
   msg.read( site, sts );

   if( !sts.ok() )
      fprintf( stderr, "Error: %s - reading site: %s\n", func_name, sts.msg() );

   sts.clear();
   int size = 0;
   msg.read( size, sts );

   if( !sts.ok() )
      fprintf( stderr, "Error: %s - reading row: %s\n", func_name, sts.msg() );

   sts.clear();
   msg.close_read( sts );

   sts.clear();
   msg.reply( STS_OK, sts );
   if( !sts.ok() )
      fprintf( stderr, "Error: %s - replying: %s\n", func_name, sts.msg() );

   int* storage = new int[size];  memset( storage, 0, sizeof( int ) * size );
   int ans = EAL_LogGetData( name, col, storage, size, site );
   if( !sts.ok() )
      fprintf( stderr, "Error: %s - calling EAL_%s: %s\n", func_name, func_name, sts.msg() );

   sts.clear();
   msg.write_data(( int* )storage, size * sizeof( int ), sts );

   if( !sts.ok() )
      fprintf( stderr, "Error: %s - write: %s\n", func_name, sts.msg() );

   sts.clear();
   msg.close_write( sts );
   if( storage ) delete[] storage;
}

void handle_log_get_storage_double( IPC_MSG& msg )
{
   const char* func_name = "LogGetData(DoubleStorage)";
   STS sts;

   sts.clear();
   char name[ BUFSIZ ] = "";
   msg.read_lstr_buff( name, BUFSIZ, sts );

   if( !sts.ok() )
      fprintf( stderr, "Error: %s - reading name: %s\n", func_name, sts.msg() );

   sts.clear();
   int col = 0;
   msg.read( col, sts );

   if( !sts.ok() )
      fprintf( stderr, "Error: %s - reading column: %s\n", func_name, sts.msg() );

   sts.clear();
   int site = 0;
   msg.read( site, sts );

   if( !sts.ok() )
      fprintf( stderr, "Error: %s - reading site: %s\n", func_name, sts.msg() );

   sts.clear();
   int size = 0;
   msg.read( size, sts );

   if( !sts.ok() )
      fprintf( stderr, "Error: %s - reading row: %s\n", func_name, sts.msg() );

   sts.clear();
   msg.close_read( sts );

   sts.clear();
   msg.reply( STS_OK, sts );
   if( !sts.ok() )
      fprintf( stderr, "Error: %s - replying: %s\n", func_name, sts.msg() );

   double* storage = new double[size];  memset( storage, 0, sizeof( double ) * size );
   int ans = EAL_LogGetData( name, col, storage, size, site );
   if( !sts.ok() )
      fprintf( stderr, "Error: %s - calling EAL_%s: %s\n", func_name, func_name, sts.msg() );

   sts.clear();
   msg.write_data( storage, size * sizeof( double ), sts );

   if( !sts.ok() )
      fprintf( stderr, "Error: %s - write: %s\n", func_name, sts.msg() );

   sts.clear();
   msg.close_write( sts );
   if( storage ) delete[] storage;
}

void handle_log_get_storage_char( IPC_MSG& msg )
{
   const char* func_name = "LogGetData(CharStorage)";
   STS sts;

   sts.clear();
   char name[ BUFSIZ ] = "";
   msg.read_lstr_buff( name, BUFSIZ, sts );

   if( !sts.ok() )
      fprintf( stderr, "Error: %s - reading name: %s\n", func_name, sts.msg() );

   sts.clear();
   int col = 0;
   msg.read( col, sts );

   if( !sts.ok() )
      fprintf( stderr, "Error: %s - reading column: %s\n", func_name, sts.msg() );

   sts.clear();
   int site = 0;
   msg.read( site, sts );

   if( !sts.ok() )
      fprintf( stderr, "Error: %s - reading site: %s\n", func_name, sts.msg() );

   sts.clear();
   int size = 0;
   msg.read( size, sts );

   if( !sts.ok() )
      fprintf( stderr, "Error: %s - reading row: %s\n", func_name, sts.msg() );

   sts.clear();
   msg.close_read( sts );

   sts.clear();
   msg.reply( STS_OK, sts );
   if( !sts.ok() )
      fprintf( stderr, "Error: %s - replying: %s\n", func_name, sts.msg() );

   char** storage = new char*[size];   memset( storage, 0, sizeof( char* ) * size );

   int ans = EAL_LogGetData( name, col,( const char** )storage, size, site );
   if( !sts.ok() )
      fprintf( stderr, "Error: %s - calling EAL_%s: %s\n", func_name, func_name, sts.msg() );

   sts.clear();
   for( int jj = 0; jj < size; jj++ )
   {
      sts.clear();
      msg.write_lstr(( storage[jj] ? storage[jj] : (char*)"" ), sts );

      if( !sts.ok() )
	 fprintf( stderr, "Error: %s - write[%d]: %s\n", func_name, jj ,
		  sts.msg() );
   }

   sts.clear();
   msg.close_write( sts );
   if( storage ) delete[] storage;
}

void handle_log_set_data_int( IPC_MSG& msg )
{
   const char* func_name = "LogSetData(Int)";
   STS sts;

   sts.clear();
   char name[ BUFSIZ ] = "";
   msg.read_lstr_buff( name, BUFSIZ, sts );

   if( !sts.ok() )
      fprintf( stderr, "Error: %s - reading name: %s\n", func_name, sts.msg() );

   sts.clear();
   int col = 0;
   msg.read( col, sts );

   if( !sts.ok() )
      fprintf( stderr, "Error: %s - reading column: %s\n", func_name, sts.msg() );

   sts.clear();
   int row = 0;
   msg.read( row, sts );

   if( !sts.ok() )
      fprintf( stderr, "Error: %s - reading row: %s\n", func_name, sts.msg() );

   sts.clear();
   int site = 0;
   msg.read( site, sts );

   if( !sts.ok() )
      fprintf( stderr, "Error: %s - reading site: %s\n", func_name, sts.msg() );

   sts.clear();
   int data = 0;
   msg.read( data, sts );

   if( !sts.ok() )
      fprintf( stderr, "Error: %s - reading data: %s\n", func_name, sts.msg() );

   sts.clear();
   msg.close_read( sts );

   sts.clear();
   msg.reply( STS_OK, sts );
   if( !sts.ok() )
      fprintf( stderr, "Error: %s - replying: %s\n", func_name, sts.msg() );

   int ans = EAL_LogSetData( name, col, row, data, site );

   sts.clear();
   msg.close_write( sts );
}

void handle_log_set_data_double( IPC_MSG& msg )
{
   const char* func_name = "LogSetData(Double)";
   STS sts;

   sts.clear();
   char name[ BUFSIZ ] = "";
   msg.read_lstr_buff( name, BUFSIZ, sts );

   if( !sts.ok() )
      fprintf( stderr, "Error: %s - reading name: %s\n", func_name, sts.msg() );

   sts.clear();
   int col = 0;
   msg.read( col, sts );

   if( !sts.ok() )
      fprintf( stderr, "Error: %s - reading column: %s\n", func_name, sts.msg() );

   sts.clear();
   int row = 0;
   msg.read( row, sts );

   if( !sts.ok() )
      fprintf( stderr, "Error: %s - reading row: %s\n", func_name, sts.msg() );

   sts.clear();
   int site = 0;
   msg.read( site, sts );

   if( !sts.ok() )
      fprintf( stderr, "Error: %s - reading site: %s\n", func_name, sts.msg() );

   sts.clear();
   double data = 0;
   msg.read_data( &data, sizeof( data ), sts );

   if( !sts.ok() )
      fprintf( stderr, "Error: %s - reading data: %s\n", func_name, sts.msg() );

   sts.clear();
   msg.close_read( sts );

   sts.clear();
   msg.reply( STS_OK, sts );
   if( !sts.ok() )
      fprintf( stderr, "Error: %s - replying: %s\n", func_name, sts.msg() );

   int ans = EAL_LogSetData( name, col, row, data, site );

   sts.clear();
   msg.close_write( sts );
}

void handle_log_set_data_char( IPC_MSG& msg )
{
   const char* func_name = "LogSetData(Char)";
   STS sts;

   sts.clear();
   char name[ BUFSIZ ] = "";
   msg.read_lstr_buff( name, BUFSIZ, sts );

   if( !sts.ok() )
      fprintf( stderr, "Error: %s - reading name: %s\n", func_name, sts.msg() );

   sts.clear();
   int col = 0;
   msg.read( col, sts );

   if( !sts.ok() )
      fprintf( stderr, "Error: %s - reading column: %s\n", func_name, sts.msg() );

   sts.clear();
   int row = 0;
   msg.read( row, sts );

   if( !sts.ok() )
      fprintf( stderr, "Error: %s - reading row: %s\n", func_name, sts.msg() );

   sts.clear();
   int site = 0;
   msg.read( site, sts );

   if( !sts.ok() )
      fprintf( stderr, "Error: %s - reading site: %s\n", func_name, sts.msg() );

   sts.clear();
   char data[ BUFSIZ ] = "";
   msg.read_lstr_buff( data, BUFSIZ, sts );

   if( !sts.ok() )
      fprintf( stderr, "Error: %s - reading data: %s\n", func_name, sts.msg() );

   sts.clear();
   msg.close_read( sts );

   sts.clear();
   msg.reply( STS_OK, sts );
   if( !sts.ok() )
      fprintf( stderr, "Error: %s - replying: %s\n", func_name, sts.msg() );

   int ans = EAL_LogSetData( name, col, row, data, site );

   sts.clear();
   msg.close_write( sts );
}

void handle_log_reset_data( IPC_MSG& msg )
{
   const char* func_name = "LogResetData()";
   STS sts;

   sts.clear();
   char name[ BUFSIZ ] = "";
   msg.read_lstr_buff( name, BUFSIZ, sts );

   if( !sts.ok() )
      fprintf( stderr, "Error: %s - reading name: %s\n", func_name, sts.msg() );

   sts.clear();
   msg.close_read( sts );

   msg.reply( STS_OK, sts );
   if( !sts.ok() )
      fprintf( stderr, "Error: %s - replying: %s\n", func_name, sts.msg() );

   sts.clear();
   EAL_LogResetData( name );
   if( !sts.ok() )
      fprintf( stderr, "Error: %s - calling EAL_%s: %s\n", func_name, func_name, sts.msg() );

   sts.clear();
   msg.close_write( sts );
}    

void handle_get_int_data (IPC_MSG& msg)
{
  const char *func_name = "get_int_data()";
  STS sts;
  int data_id = 0;
  int result = 0;

  sts.clear();
  msg.read (data_id, sts);
  if (!sts.ok())
    fprintf (stderr, "Error: %s - reading data_id: %s\n", func_name, sts.msg());

  sts.clear();
  msg.close_read(sts);

  //reply to the socket communication
  sts.clear();
  msg.reply(STS_OK,sts);
  if (!sts.ok())
    fprintf(stderr, "Error %s - reply:%s\n",func_name, sts.msg());

  // call EAL library
  EAL_get_int_data(data_id, result,sts);
  if (!sts.ok())
    fprintf(stderr, "Error EAL_%s :%s\n", func_name, sts.msg());
    
  sts.clear();
  msg.write (result, sts);
  if (!sts.ok())
    fprintf(stderr, "Error %s - write result: %s\n", func_name, sts.msg());

  sts.clear();
  msg.close_write(sts);
  if(!sts.ok())
      fprintf(stderr, "Error %s close_write: %s\n", func_name, sts.msg());
}


// -h- void handle_convert_to_autobase (IPC_MSG& msg) 
// This function does the conversion of BasePeriodMode to AutoConfig, from the Envision Access Library.
// The purpose of this function is to deliver the convert_user_mode passed in the external function.

void handle_convert_to_autobase (IPC_MSG& msg)
{
    STS sts;
    
    int temp_value;
    EVX_CONVERT_USER_MODE convert_user_mode = EVX_CONVERT_PERIOD_ADDERS;

    sts.clear();
    msg.read( temp_value, sts );
    if( !sts.ok() )
	fprintf( stderr, "Error: ConvertToAutobase()-- reading convert_user_mode: %s\n", sts.msg() );
    convert_user_mode = (EVX_CONVERT_USER_MODE) temp_value;

    sts.clear();
    msg.close_read(sts);

    //reply to the socket communication
    sts.clear();
    msg.reply(STS_OK,sts);
    if (!sts.ok())
	fprintf(stderr, "Error handle_convert_to_autobase reply:%s\n",sts.msg());

    // close write before call to EAL so we don't timeout.
    sts.clear();
    msg.close_write(sts);
    if(!sts.ok())
	fprintf(stderr, "Error handle_convert_to_autobase close_write: %s\n", sts.msg());
   
    //call EAL library here
    EAL_convert_to_autobase (convert_user_mode,sts);
    if (!sts.ok())
	fprintf(stderr, "Error from EAL_convert_to_autobase:%s\n",sts.msg());
}

// -h- void handle_program_validate (IPC_MSG& msg) 
// This function does the ProgramValidation, from the Envision Access Library.
// The purpose of this function is to deliver the validate, header_type and abort_mode passed in the external function.

void handle_program_validate (IPC_MSG& msg)
{
    STS sts;

    int temp_value;
    EVC_ProgramValidation validate = EVC_ALL_VALIDATION;
    EVC_HeaderType header_type = EVC_HEADER_OFF;
    EVC_AbortMode abort_mode = EVC_ABORT_ON_ERROR;

    sts.clear();
    msg.read( temp_value, sts );
    if( !sts.ok() )
	fprintf( stderr, "Error: ProgramValidate()-- reading validate: %s\n", sts.msg() );
    validate = (EVC_ProgramValidation) temp_value;

    sts.clear();
    msg.read( temp_value, sts );
    if( !sts.ok() )
	fprintf( stderr, "Error: ProgramValidate()-- reading header_type: %s\n", sts.msg() );
    header_type = (EVC_HeaderType) temp_value;

    sts.clear();
    msg.read( temp_value, sts );
    if( !sts.ok() )
	fprintf( stderr, "Error: ProgramValidate()-- reading abort_mode: %s\n", sts.msg() );
    abort_mode = (EVC_AbortMode) temp_value;

    sts.clear();
    msg.close_read(sts);

    //reply to the socket communication
    sts.clear();
    msg.reply(STS_OK,sts);
    if (!sts.ok())
	fprintf(stderr, "Error handle_program_validate reply:%s\n",sts.msg());

    // close write before call to EAL so we don't timeout.
    sts.clear();
    msg.close_write(sts);
    if(!sts.ok())
	fprintf(stderr, "Error handle_program_validate close_write: %s\n", sts.msg());
   
    //call EAL library here
    EAL_program_validate (validate, header_type, abort_mode, sts);
    if (!sts.ok())
	fprintf(stderr, "Error from EAL_program_validate:%s\n",sts.msg());
}

void handle_envdebug_option( IPC_MSG& msg )
{
   STS sts;

   BOOL syntax = FALSE;
   sts.clear();
   msg.read( syntax, sts );
   if( !sts.ok() )
      fprintf( stderr, "Error reading the ENVDebugOption: %s\n", sts.msg() );

   int num = 0;
   sts.clear();
   msg.read( num, sts );
   if( !sts.ok() )
      fprintf( stderr, "Error reading the ENVDebugOption: %s\n", sts.msg() );

   char** option = new char*[num+1];
   memset( option, 0, sizeof( char* ) * ( num+1 ));
   for( int ii = 0; ii < num; ii++ )
   {
      option[ii] = new char[BUFSIZ+1];
      memset( option[ii], 0, sizeof( char ) * ( BUFSIZ+1 ));
      sts.clear();
      msg.read_lstr_buff( option[ii], BUFSIZ, sts );
   }
	        
   msg.close_read( sts );
   sts.clear();
   msg.reply( STS_OK, sts );
   if( !sts.ok() )
      fprintf( stderr, "Error replying to ENVDebugOption command: %s\n",
               sts.msg() );

   const envDbgData& data = EAL_ENVDebugOption( num, ( const char** )option,
                                                syntax ? true : false, sts );
   sts.clear();
   msg.write_lstr(( char* )data.ReportSafeString(), sts );
   if( !sts.ok() )
      fprintf( stderr, "Error writing the report of ENVDebugOption: %s\n", sts.msg() );

   msg.write_lstr(( char* )data.ErrorMsgSafeString(), sts );
   if( !sts.ok() )
      fprintf( stderr, "Error writing the error message of ENVDebugOption: %s\n", sts.msg() );

   msg.write_lstr(( char* )data.UnknownArgsSafeString(), sts );
   if( !sts.ok() )
      fprintf( stderr, "Error writing the unknown arguments of ENVDebugOption: %s\n", sts.msg() );

   msg.write_lstr(( char* )data.HelpSafeString(), sts );
   if( !sts.ok() )
      fprintf( stderr, "Error writing the help of ENVDebugOption: %s\n", sts.msg() );

   msg.close_write( sts );
   for( int jj =0; jj < num; jj++ )
      if( option[jj] ) delete[] option[jj];
   if( option ) delete[] option;
}

void handle_get_breakpoint_list( IPC_MSG& msg ) {
    STS sts;

    sts.clear();
    msg.close_read(sts);

    //reply to the socket communication
    sts.clear();
    msg.reply(STS_OK,sts);
    if (!sts.ok())
    fprintf(stderr, "Error replying to getBreakpointList: %s\n",sts.msg());

    EVX_BREAKPOINT_LIST blist;
    EAL_getBreakpointList( blist );

    int num = blist.size();
    msg.write( num, sts );
    if( !sts.ok() )
       fprintf( stderr, "Error writing length for getBreakpointList: %s\n", sts.msg() );

    for( EVX_BREAKPOINT_LIST::const_iterator iter = blist.begin(); iter != blist.end(); iter++ ) {

        msg.write_lstr( (TEXT*) iter->name.c_str(), sts );
        if( !sts.ok() )
           fprintf( stderr, "Error writing the name in getBreakpointList: %s\n", sts.msg() );

        msg.write( iter->selected, sts );
        if( !sts.ok() )
           fprintf( stderr, "Error writing the enabled status in getBreakpointList: %s\n", sts.msg() );
    }

    msg.close_write( sts );
}

void handle_get_breakpoint_status( IPC_MSG& msg ) {
    STS sts;
    char *name = NULL;
    BOOL selected;

    sts.clear();
    msg.read_lstr( (TEXT *&) name, sts );
    if( !sts.ok() )
         fprintf( stderr, "Error reading name for getBreakpointStatus: %s\n", sts.msg() );

    sts.clear();
    msg.close_read(sts);

    //reply to the socket communication
    sts.clear();
    msg.reply(STS_OK,sts);
    if (!sts.ok())
        fprintf(stderr, "Error replying to getBreakpointStatus: %s\n",sts.msg());

    EAL_getBreakpointStatus( name, selected );

    sts.clear();
    msg.write( selected, sts );
    if( !sts.ok() )
        fprintf( stderr, "Error writing the flags in getBreakpointStatus: %s\n", sts.msg() );

    msg.close_write( sts );

    delete [] name;
}

void handle_set_breakpoint_status( IPC_MSG& msg ) {
    STS sts;
    char *name = NULL;
    BOOL selected;

    sts.clear();
    msg.read_lstr( (TEXT *&) name, sts );
    if( !sts.ok() )
         fprintf( stderr, "Error reading name for setBreakpointStatus: %s\n", sts.msg() );

    sts.clear();
    msg.read( selected, sts );
    if( !sts.ok() )
        fprintf( stderr, "Error writing the flags in setBreakpointStatus: %s\n", sts.msg() );

    sts.clear();
    msg.close_read(sts);

    //reply to the socket communication
    sts.clear();
    msg.reply(STS_OK,sts);
    if (!sts.ok())
        fprintf(stderr, "Error replying to setBreakpointStatus: %s\n",sts.msg());

    EAL_setBreakpointStatus( name, selected );

    msg.close_write( sts );

    delete [] name;
}

void handle_get_breakpoint_state(IPC_MSG& msg)
{
    STS sts;
    sts.clear();
    msg.close_read(sts);

    // reply to the socket communication
    sts.clear();
    msg.reply(STS_OK, sts);
    if (!sts.ok())
        fprintf(stderr, "Error replying to getBreakpointState: %s\n", sts.msg());

    std::string state;
    EAL_getBreakpointState(state);

    sts.clear();
    msg.write_lstr((TEXT *)state.c_str(), sts);
    if (!sts.ok())
        fprintf( stderr, "Error writing the state in getBreakpointState: %s\n", sts.msg() );

    msg.close_write( sts );
}

void handle_set_curi_equip_list(IPC_MSG& msg)
{
    // get the number of equip
    int num_equip = 0;
    STS sts;
    sts.clear();
    msg.read(num_equip, sts);
    if (!sts.ok())
	fprintf(stderr, "Error reading curi num_equip: %s\n",sts.msg());

    // get the equipment list
    char *name = NULL;
    std::vector<std::string> equipList;
    for (int ii=0; ii<num_equip; ii++) {
        sts.clear();
	msg.read_lstr((TEXT *&)name, sts);
	if (!sts.ok())
	    fprintf(stderr, "Error reading curi equip name: %s\n",sts.msg());
	equipList.push_back(name);
	delete []name;
    }

    sts.clear();
    msg.close_read(sts);
    if (!sts.ok())
	fprintf(stderr, "Error SET_EQUIP_LIST close_read: %s\n",sts.msg());
    
    //reply to the socket connection
    sts.clear();
    msg.reply(STS_OK,sts);
    if (!sts.ok())
	fprintf(stderr, "Error replying to SET_CURI_EQUIP command: %s\n",sts.msg());

    EAL_SetCuriEquipList(equipList, sts);

    //send sync
    int result = 0;
    msg.write(result, sts);
    if (!sts.ok())
	fprintf(stderr, "Error replying to SET_CURI_EQUIP close_write command: %s\n",sts.msg());
   
    sts.clear();
    msg.close_write (sts);
    if (!sts.ok())
	fprintf(stderr, "Error replying to SET_CURI_EQUIP close_write command: %s\n",sts.msg());  
}


void handle_get_num_robot_names(IPC_MSG& msg)
{
    STS sts;
    sts.clear();
    msg.close_read(sts);
    if (!sts.ok())
	fprintf(stderr, "Error GET_NUM_ROBOTS close_read: %s\n",sts.msg());
    
    //reply to the socket connection
    sts.clear();
    msg.reply(STS_OK,sts);
    if (!sts.ok())
	fprintf(stderr, "Error replying to GET_NUM_ROBOTS command: %s\n",sts.msg());

    int numRobots = 0;
    EAL_GetNumberOfRobots(numRobots, sts);

    sts.clear();
    msg.write(numRobots, sts);
    if (!sts.ok())
	fprintf(stderr, "Error GET_NUM_ROBOTS getting numRobots: %s\n",sts.msg());

    sts.clear();
    msg.close_write(sts);
    if (!sts.ok())
	fprintf(stderr, "Error replying to GET_NUM_ROBOTS close_write command: %s\n",sts.msg());    
}


void handle_get_robot_names(IPC_MSG& msg)
{
    STS sts;
    sts.clear();
    msg.close_read(sts);
    if (!sts.ok())
	fprintf(stderr, "Error GET_ROBOT_NAMES close_read: %s\n",sts.msg());
    
    //reply to the socket connection
    sts.clear();
    msg.reply(STS_OK,sts);
    if (!sts.ok())
	fprintf(stderr, "Error replying to GET_ROBOT_NAMES command: %s\n",sts.msg());

    std::vector<std::string> robotNames;
    EAL_GetRobotNames(robotNames, sts);

    int num_robots = robotNames.size();
    sts.clear();
    msg.write(num_robots, sts);
    if (!sts.ok())
	fprintf(stderr, "Error replying to GET_ROBOT_NAMES sending num_robots: %s\n",sts.msg());	

    sts.clear();
    for (int ii=0; ii<num_robots; ii++) {
	msg.write_lstr((TEXT *)robotNames[ii].c_str(), sts);
    }
   
    sts.clear();
    msg.close_write(sts);
    if (!sts.ok())
	fprintf(stderr, "Error replying to GET_ROBOT_NAMES close_write command: %s\n",sts.msg());    
}


void handle_get_robot_name(IPC_MSG& msg)
{
    // get the index of the robot name
    int index = 0;
    STS sts;
    sts.clear();
    msg.read(index, sts);
    if (!sts.ok())
	fprintf(stderr, "Error GET_ROBOT_NAME getting index (%d): %s\n",index, sts.msg());

    sts.clear();
    msg.close_read(sts);
    if (!sts.ok())
	fprintf(stderr, "Error GET_ROBOT_NAME close_read: %s\n",sts.msg());
    
    //reply to the socket connection
    sts.clear();
    msg.reply(STS_OK,sts);
    if (!sts.ok())
	fprintf(stderr, "Error replying to GET_ROBOT_NAME command: %s\n",sts.msg());

    std::string robotName("");
    EAL_GetRobotName(index, robotName, sts);

    // send the robot name
    sts.clear();
    msg.write_lstr((TEXT *)robotName.c_str());
    if (!sts.ok())
	fprintf(stderr, "Error GET_ROBOT_NAME sending robotName): %s\n",sts.msg());

    sts.clear();
    msg.close_write(sts);
    if (!sts.ok())
	fprintf(stderr, "Error replying to GET_ROBOT_NAME close_write command: %s\n",sts.msg());    
} 	

void handle_delete_curi_equip(IPC_MSG& msg)
{
    // get the container name
    char *name = NULL;
    STS sts;
    sts.clear();
    msg.read_lstr((TEXT *&)name, sts);
    if (!sts.ok())
	fprintf(stderr, "Error DELETE_CURI_EQUIP getting container (%s): %s\n",name, sts.msg());
    std::string objectName(name);
    delete []name;

    // get the robot name
    sts.clear();
    msg.read_lstr((TEXT *&)name, sts);
    if (!sts.ok())
	fprintf(stderr, "Error DELETE_CURI_EQUIP getting robot (%s): %s\n",name, sts.msg());
    std::string robotName(name);
    delete []name;
    
    sts.clear();
    msg.close_read(sts);
    if (!sts.ok())
	fprintf(stderr, "Error DELETE_CURI_EQUIP close_read: %s\n",sts.msg());
    
    //reply to the socket connection
    sts.clear();
    msg.reply(STS_OK,sts);
    if (!sts.ok())
	fprintf(stderr, "Error replying to DELETE_CURI_EQUIP command: %s\n",sts.msg());

    EAL_DeleteCuriEquip(objectName, robotName, sts);

    // send the sync
    sts.clear();
    int result = 0;
    msg.write(result, sts);
    if (!sts.ok())
	fprintf(stderr, "Error DELETE_CURI_EQUIP gettting result: %s\n",sts.msg());
	
    sts.clear();
    msg.close_write(sts);
    if (!sts.ok())
	fprintf(stderr, "Error replying to DELETE_CURI_EQUIP close_write command: %s\n",sts.msg());    
}

void handle_insert_curi_equip(IPC_MSG& msg)
{
    // get the container name
    char *name = NULL;
    STS sts;
    sts.clear();
    msg.read_lstr((TEXT *&)name, sts);
    if (!sts.ok())
	fprintf(stderr, "Error INSERT_CURI_EQUIP getting container (%s): %s\n",name, sts.msg());
    std::string objectName(name);
    delete []name;

    // get the robot name
    sts.clear();
    msg.read_lstr((TEXT *&)name, sts);
    if (!sts.ok())
	fprintf(stderr, "Error INSERT_CURI_EQUIP getting robot (%s): %s\n",name, sts.msg());
    std::string robotName(name);
    delete []name;
    
    sts.clear();
    msg.close_read(sts);
    if (!sts.ok())
	fprintf(stderr, "Error INSERT_CURI_EQUIP close_read: %s\n",sts.msg());
    
    //reply to the socket connection
    sts.clear();
    msg.reply(STS_OK,sts);
    if (!sts.ok())
	fprintf(stderr, "Error replying to INSERT_CURI_EQUIP command: %s\n",sts.msg());

    EAL_InsertCuriEquip(objectName, robotName, sts);

    // send the sync
    sts.clear();
    int result = 0;
    msg.write(result, sts);
    if (!sts.ok())
	fprintf(stderr, "Error INSERT_CURI_EQUIP gettting result: %s\n",sts.msg());
	
    sts.clear();
    msg.close_write(sts);
    if (!sts.ok())
	fprintf(stderr, "Error replying to INSERT_CURI_EQUIP close_write command: %s\n",sts.msg());    
}

void handle_delete_robot_options(IPC_MSG& msg)
{
    // get the container name
    char *name = NULL;
    STS sts;
    sts.clear();
    msg.read_lstr((TEXT *&)name, sts);
    if (!sts.ok())
	fprintf(stderr, "Error DELETE_ROBOT_OPTIONS getting container (%s): %s\n",name, sts.msg());
    std::string objectName(name);
    delete []name;

    // get number of options
    int num_options = 0;
    sts.clear();
    msg.read(num_options, sts);
    if (!sts.ok())
	fprintf(stderr, "Error DELETE_ROBOT_OPTIONS getting num_options (%s): %s\n",name, sts.msg());
   

    // get the list of option names
    std::vector<std::string> optionNames;
    for (int ii=0; ii<num_options; ii++) {
	sts.clear();
	msg.read_lstr((TEXT *&)name, sts);
	if (!sts.ok())
	    fprintf(stderr, "Error DELETE_ROBOT_OPTIONS getting options (%s): %s\n",name, sts.msg());
	optionNames.push_back(name);
	delete []name;
    }
    
    sts.clear();
    msg.close_read(sts);
    if (!sts.ok())
	fprintf(stderr, "Error DELETE_ROBOT_OPTIONS close_read: %s\n",sts.msg());
    
    //reply to the socket connection
    sts.clear();
    msg.reply(STS_OK,sts);
    if (!sts.ok())
	fprintf(stderr, "Error replying to DELETE_ROBOT_OPITONS command: %s\n",sts.msg());

    EAL_DeleteRobotOptions(objectName, optionNames, sts);

    // send the sync
    sts.clear();
    int result = 0;
    msg.write(result, sts);
    if (!sts.ok())
	fprintf(stderr, "Error DELETE_ROBOT_OPTIONS gettting result: %s\n",sts.msg());
	
    sts.clear();
    msg.close_write(sts);
    if (!sts.ok())
	fprintf(stderr, "Error replying to DELETE_ROBOT_OPTIONS close_write command: %s\n",sts.msg());    
}


void handle_set_robot_options(IPC_MSG& msg)
{
    // get the container name
    char *name = NULL;
    STS sts;
    sts.clear();
    msg.read_lstr((TEXT *&)name, sts);
    if (!sts.ok())
	fprintf(stderr, "Error SET_ROBOT_OPTIONS getting container (%s): %s\n",name, sts.msg());
    std::string objectName(name);
    delete []name;

    // get number of options
    int num_options = 0;
    sts.clear();
    msg.read(num_options, sts);
    if (!sts.ok())
	fprintf(stderr, "Error SET_ROBOT_OPTIONS getting num_options (%d): %s\n",num_options, sts.msg());
   

    // get the list of option names
    std::vector<std::string> optionNames;
    for (int ii=0; ii<num_options; ii++) {
	sts.clear();
	msg.read_lstr((TEXT *&)name, sts);
	if (!sts.ok())
	    fprintf(stderr, "Error SET_ROBOT_OPTIONS getting options (%s): %s\n",name, sts.msg());
	optionNames.push_back(name);
	delete []name;
    }
    
    // get the list of option values
    std::vector<std::string> optionValues;
    for (int ii=0; ii<num_options; ii++) {
	sts.clear();
	msg.read_lstr((TEXT *&)name, sts);
	if (!sts.ok())
	    fprintf(stderr, "Error SET_ROBOT_OPTIONS getting optionvalues (%s): %s\n",name, sts.msg());
	optionValues.push_back(name);
	delete []name;
    }
    sts.clear();
    msg.close_read(sts);
    if (!sts.ok())
	fprintf(stderr, "Error SET_ROBOT_OPTIONS close_read: %s\n",sts.msg());
    
    //reply to the socket connection
    sts.clear();
    msg.reply(STS_OK,sts);
    if (!sts.ok())
	fprintf(stderr, "Error replying to SET_ROBOT_OPITONS command: %s\n",sts.msg());

    EAL_SetRobotOptions(objectName, optionNames, optionValues, sts);

    // send the sync
    sts.clear();
    int result = 0;
    msg.write(result, sts);
    if (!sts.ok())
	fprintf(stderr, "Error SET_ROBOT_OPTIONS gettting result: %s\n",sts.msg());
	
    sts.clear();
    msg.close_write(sts);
    if (!sts.ok())
	fprintf(stderr, "Error replying to SET_ROBOT_OPTIONS close_write command: %s\n",sts.msg());    
}

void handle_get_robot_equip_from_object(IPC_MSG& msg)
{
    // get the index of the robot name
    char *name = NULL;
    STS sts;
    sts.clear();
    msg.read_lstr((TEXT *&)name, sts);
    if (!sts.ok())
	fprintf(stderr, "Error GET_EQUIP_FROM_OBJECT getting objectName: %s\n",sts.msg());
    std::string objectName(name);
    delete []name;

    sts.clear();
    msg.close_read(sts);
    if (!sts.ok())
	fprintf(stderr, "Error GET_EQUIP_FROM_OBJECT close_read: %s\n",sts.msg());
    
    //reply to the socket connection
    sts.clear();
    msg.reply(STS_OK,sts);
    if (!sts.ok())
	fprintf(stderr, "Error replying to GET_EQUIP_FROM_OBJECT command: %s\n",sts.msg());

    std::string robotName("");
    EAL_GetRobotEquipFromObject(objectName, robotName, sts);

    // send the robot name
    sts.clear();
    msg.write_lstr((TEXT *)robotName.c_str(), sts);
    if (!sts.ok())
	fprintf(stderr, "Error GET_EQUIP_FROM_OBJECT sending robotName: %s\n",sts.msg());

    sts.clear();
    msg.close_write(sts);
    if (!sts.ok())
	fprintf(stderr, "Error replying to GET_EQUIP_FROM_OBJECT close_write command: %s\n",sts.msg());    
}

void handle_get_robot_options_from_object(IPC_MSG& msg)
{
    // get the index of the robot name
    char *name = NULL;
    STS sts;
    sts.clear();
    msg.read_lstr((TEXT *&)name, sts);
    if (!sts.ok())
	fprintf(stderr, "Error GET_OPTIONS_FROM_OBJECT getting objectName: %s\n",sts.msg());
    std::string objectName(name);
    delete []name;

    sts.clear();
    msg.close_read(sts);
    if (!sts.ok())
	fprintf(stderr, "Error GET_OPTIONS_FROM_OBJECT close_read: %s\n",sts.msg());
    
    //reply to the socket connection
    sts.clear();
    msg.reply(STS_OK,sts);
    if (!sts.ok())
	fprintf(stderr, "Error replying to GET_OPTIONS_FROM_OBJECT command: %s\n",sts.msg());

    std::vector<std::string> optionNames;
    std::vector<std::string> optionValues;
    EAL_GetRobotOptionsFromObject(objectName, optionNames, optionValues, sts);

    // send the number of options
    int num_options = optionNames.size();
    
    sts.clear();
    msg.write(num_options, sts);
    if (!sts.ok())
	fprintf(stderr, "Error GET_OPTIONS_FROM_OBJECT num_options: %s\n",sts.msg());
   

    for (int ii=0; ii<num_options; ii++) {
	sts.clear();
	msg.write_lstr((TEXT *)optionNames[ii].c_str(), sts);
	if (!sts.ok())
	    fprintf(stderr, "Error GET_OPTIONS_FROM_OBJECT sending optionNames: %s\n",sts.msg());
    }

    for (int ii=0; ii<num_options; ii++) {
	sts.clear();
	msg.write_lstr((TEXT *)optionValues[ii].c_str(), sts);
	if (!sts.ok())
	    fprintf(stderr, "Error GET_OPTIONS_FROM_OBJECT sending optionValues: %s\n",sts.msg());
    }

    sts.clear();
    msg.close_write(sts);
    if (!sts.ok())
	fprintf(stderr, "Error replying to GET_OPTIONS_FROM_OBJECT close_write command: %s\n",sts.msg());    
}


void handle_set_active_extintf_object(IPC_MSG& msg)
{
    // get the container name
    char *name = NULL;
    STS sts;
    sts.clear();
    msg.read_lstr((TEXT *&)name, sts);
    if (!sts.ok())
	fprintf(stderr, "Error SET_ACT_EXTINTF_OBJECT getting container (%s): %s\n",name, sts.msg());
    std::string objectName(name);
    delete []name;

    sts.clear();
    msg.close_read(sts);
    if (!sts.ok())
	fprintf(stderr, "Error SET_ACT_EXTINTF_OBJECT close_read: %s\n",sts.msg());
    
    //reply to the socket connection
    sts.clear();
    msg.reply(STS_OK,sts);
    if (!sts.ok())
	fprintf(stderr, "Error replying to SET_ACT_EXTINTF_OBJECT command: %s\n",sts.msg());

    EAL_SetActiveExtInterfaceObject(objectName, sts);

    // send the sync
    sts.clear();
    int result = 0;
    msg.write(result, sts);
    if (!sts.ok())
	fprintf(stderr, "Error SET_ACT_EXTINTF_OBJECT gettting result: %s\n",sts.msg());
	
    sts.clear();
    msg.close_write(sts);
    if (!sts.ok())
	fprintf(stderr, "Error replying to SET_ACT_EXTINTF_OBJECT close_write command: %s\n",sts.msg());    
}


void handle_get_active_extintf_object(IPC_MSG& msg)
{
    // close read
    STS sts;
    sts.clear();
    msg.close_read(sts);
    if (!sts.ok())
	fprintf(stderr, "Error GET_ACT_EXTINTF_OBJECT close_read: %s\n",sts.msg());
    
    //reply to the socket connection
    sts.clear();
    msg.reply(STS_OK,sts);
    if (!sts.ok())
	fprintf(stderr, "Error replying to GET_ACT_EXTINTF_OBJECT command: %s\n",sts.msg());

    std::string objectName("");
    EAL_GetActiveExtInterfaceObject(objectName, sts);

    // send the objectName
    sts.clear();
    msg.write_lstr((TEXT *)objectName.c_str(), sts);
    if (!sts.ok())
	fprintf(stderr, "Error GET_ACT_EXTINTF_OBJECT getting objectName: %s\n",sts.msg());
	
    sts.clear();
    msg.close_write(sts);
    if (!sts.ok())
	fprintf(stderr, "Error replying to GET_ACT_EXTINTF_OBJECT close_write command: %s\n",sts.msg());    
}


void handle_delete_extintf_object(IPC_MSG& msg)
{
    // get the container name
    char *name = NULL;
    STS sts;
    sts.clear();
    msg.read_lstr((TEXT *&)name, sts);
    if (!sts.ok())
	fprintf(stderr, "Error DELETE_EXTINTF_OBJECT getting container (%s): %s\n",name, sts.msg());
    std::string objectName(name);
    delete []name;

    sts.clear();
    msg.close_read(sts);
    if (!sts.ok())
	fprintf(stderr, "Error DELETE_EXTINTF_OBJECT close_read: %s\n",sts.msg());
    
    //reply to the socket connection
    sts.clear();
    msg.reply(STS_OK,sts);
    if (!sts.ok())
	fprintf(stderr, "Error replying to DELETE_EXTINTF_OBJECT command: %s\n",sts.msg());

    EAL_DeleteEquipObject(objectName, sts);

    // send the sync
    sts.clear();
    int result = 0;
    msg.write(result, sts);
    if (!sts.ok())
	fprintf(stderr, "Error DELETE_EXTINTF_OBJECT gettting result: %s\n",sts.msg());
	
    sts.clear();
    msg.close_write(sts);
    if (!sts.ok())
	fprintf(stderr, "Error replying to DELETE_EXTINTF_OBJECT close_write command: %s\n",sts.msg());    
}


void handle_insert_extintf_object(IPC_MSG& msg)
{
    // get the container name
    char *name = NULL;
    STS sts;
    sts.clear();
    msg.read_lstr((TEXT *&)name, sts);
    if (!sts.ok())
	fprintf(stderr, "Error INSERT_EXTINTF_OBJECT getting container (%s): %s\n",name, sts.msg());
    std::string objectName(name);
    delete []name;

    sts.clear();
    msg.close_read(sts);
    if (!sts.ok())
	fprintf(stderr, "Error INSERT_EXTINTF_OBJECT close_read: %s\n",sts.msg());
    
    //reply to the socket connection
    sts.clear();
    msg.reply(STS_OK,sts);
    if (!sts.ok())
	fprintf(stderr, "Error replying to INSERT_EXTINTF_OBJECT command: %s\n",sts.msg());

    EAL_InsertEquipObject(objectName, sts);

    // send the sync
    sts.clear();
    int result = 0;
    msg.write(result, sts);
    if (!sts.ok())
	fprintf(stderr, "Error INSERT_EXTINTF_OBJECT gettting result: %s\n",sts.msg());
	
    sts.clear();
    msg.close_write(sts);
    if (!sts.ok())
	fprintf(stderr, "Error replying to INSERT_EXTINTF_OBJECT close_write command: %s\n",sts.msg());    
}


void handle_get_num_extintf_objects(IPC_MSG& msg)
{
    STS sts;
    sts.clear();
    msg.close_read(sts);
    if (!sts.ok())
	fprintf(stderr, "Error GET_NUM_EXTINTF_OBJECTS close_read: %s\n",sts.msg());
    
    //reply to the socket connection
    sts.clear();
    msg.reply(STS_OK,sts);
    if (!sts.ok())
	fprintf(stderr, "Error replying to GET_NUM_EXTINTF_OBJECTS command: %s\n",sts.msg());

    int numObjects = 0;
    EAL_GetNumExtInterfaceObjects(numObjects, sts);

    sts.clear();
    msg.write(numObjects, sts);
    if (!sts.ok())
	fprintf(stderr, "Error GET_NUM_EXTINTF_OBJECTS getting numRobots: %s\n",sts.msg());

    sts.clear();
    msg.close_write(sts);
    if (!sts.ok())
	fprintf(stderr, "Error replying to GET_NUM_EXTINTF_OBJECTS close_write command: %s\n",sts.msg());    
}

void handle_get_extintf_name(IPC_MSG& msg)
{
    // get the index of the robot name
    int index = 0;
    STS sts;
    sts.clear();
    msg.read(index, sts);
    if (!sts.ok())
	fprintf(stderr, "Error GET_EXTINTF_NAME getting index (%d): %s\n",index, sts.msg());

    sts.clear();
    msg.close_read(sts);
    if (!sts.ok())
	fprintf(stderr, "Error GET_EXTINTF_NAME close_read: %s\n",sts.msg());
    
    //reply to the socket connection
    sts.clear();
    msg.reply(STS_OK,sts);
    if (!sts.ok())
	fprintf(stderr, "Error replying to GET_EXTINTF_NAME command: %s\n",sts.msg());

    std::string objectName("");
    EAL_GetExtInterfaceName(index, objectName, sts);

    // send the robot name
    sts.clear();
    msg.write_lstr((TEXT *)objectName.c_str(), sts);
    if (!sts.ok())
	fprintf(stderr, "Error GET_EXTINTF_NAME sending robotName): %s\n",sts.msg());

    sts.clear();
    msg.close_write(sts);
    if (!sts.ok())
	fprintf(stderr, "Error replying to GET_EXTINTF_NAME close_write command: %s\n",sts.msg());    
} 	

void handle_get_extintf_names(IPC_MSG& msg)
{
    STS sts;
    sts.clear();
    msg.close_read(sts);
    if (!sts.ok())
	fprintf(stderr, "Error GET_EXTINTF_NAMES close_read: %s\n",sts.msg());
    
    //reply to the socket connection
    sts.clear();
    msg.reply(STS_OK,sts);
    if (!sts.ok())
	fprintf(stderr, "Error replying to GET_EXTINTF_NAMES command: %s\n",sts.msg());

    std::vector<std::string> objectNames;
    EAL_GetExtInterfaceNames(objectNames, sts);

    int num_objects = objectNames.size();
    sts.clear();
    msg.write(num_objects, sts);
    if (!sts.ok())
	fprintf(stderr, "Error replying to GET_EXTINTF_NAMES write num_objects: %s\n",sts.msg());

    sts.clear();
    for (int ii=0; ii<num_objects; ii++) {
	msg.write_lstr((TEXT *)objectNames[ii].c_str(), sts);
    }
   
    sts.clear();
    msg.close_write(sts);
    if (!sts.ok())
	fprintf(stderr, "Error replying to GET_EXTINTF_NAMES close_write command: %s\n",sts.msg());    
}

void handle_set_wafer_information(IPC_MSG& msg)
{
    int temp_value;
    STS sts;
    sts.clear();
    msg.read(temp_value, sts);
    if (!sts.ok())
	fprintf(stderr, "ERROR SET_WAFER_INORMATION read temp_value: %s\n", sts.msg());
    EVX_WAFER_UNIT unit = (EVX_WAFER_UNIT)temp_value;

    double wafer_size = 0;
    sts.clear();
    msg.read_data(&wafer_size, sizeof(wafer_size), sts);
    if (!sts.ok())
	fprintf(stderr, "ERROR SET_WAFER_INORMATION read_data wafer_size: %s\n", sts.msg());
	
    double die_height = 0;
    sts.clear();
    msg.read_data(&die_height, sizeof(die_height), sts);
    if (!sts.ok())
	fprintf(stderr, "ERROR SET_WAFER_INORMATION read_data die_height: %s\n", sts.msg());

    double die_width = 0;
    sts.clear();
    msg.read_data(&die_width, sizeof(die_width), sts);
    if (!sts.ok())
	fprintf(stderr, "ERROR SET_WAFER_INORMATION read_data die_width: %s\n", sts.msg());

    double flat = 0;
    sts.clear();
    msg.read_data(&flat, sizeof(flat), sts);
    if (!sts.ok())
	fprintf(stderr, "ERROR SET_WAFER_INORMATION read_data flat: %s\n", sts.msg());

    unsigned int num_die = 0;
    sts.clear();
    msg.read_data(&num_die, sizeof(num_die), sts);
    if (!sts.ok())
	fprintf(stderr, "ERROR SET_WAFER_INORMATION read num_die: %s\n", sts.msg());

    sts.clear();
    msg.close_read(sts);
    if (!sts.ok())
	fprintf(stderr, "Error SET_WAFER_INFORMATION close_read: %s\n",sts.msg());
    
    //reply to the socket connection
    sts.clear();
    msg.reply(STS_OK,sts);
    if (!sts.ok())
	fprintf(stderr, "Error replying to SET_WAFER_INFORMATION command: %s\n",sts.msg());

    EAL_setWaferInformation(unit, wafer_size, die_height, die_width, flat, num_die, sts);
    
    // send the sync
    sts.clear();
    int result = 0;
    msg.write(result, sts);
    if (!sts.ok())
	fprintf(stderr, "Error SET_WAFER_INFORMATION gettting result: %s\n",sts.msg());
	
    sts.clear();
    msg.close_write(sts);
    if (!sts.ok())
	fprintf(stderr, "Error replying to SET_WAFER_INFORMATION close_write command: %s\n",sts.msg());    
}

void handle_set_substrate_information(IPC_MSG& msg)
{
    STS sts;
    char *name = NULL;
    sts.clear();
    msg.read_lstr((TEXT *&)name, sts);
    if (!sts.ok())
        fprintf(stderr, "Error SET_SUBSTRATE_INORMATION read_data substrate_type: %s\n", sts.msg());
    std::string substrate_type(name);
    delete []name;

    int temp_value;
    sts.clear();
    msg.read(temp_value, sts);
    if (!sts.ok())
	fprintf(stderr, "ERROR SET_SUBSTRATE_INORMATION read unit: %s\n", sts.msg());
    EVX_SUBSTRATE_UNIT unit = (EVX_SUBSTRATE_UNIT)temp_value;

    double wafer_size = 0;
    sts.clear();
    msg.read_data(&wafer_size, sizeof(wafer_size), sts);
    if (!sts.ok())
	fprintf(stderr, "ERROR SET_SUBSTRATE_INORMATION read_data wafer_size: %s\n", sts.msg());
	
    double die_height = 0;
    sts.clear();
    msg.read_data(&die_height, sizeof(die_height), sts);
    if (!sts.ok())
	fprintf(stderr, "ERROR SET_SUBSTRATE_INORMATION read_data die_height: %s\n", sts.msg());

    double die_width = 0;
    sts.clear();
    msg.read_data(&die_width, sizeof(die_width), sts);
    if (!sts.ok())
	fprintf(stderr, "ERROR SET_SUBSTRATE_INORMATION read_data die_width: %s\n", sts.msg());

    unsigned int num_x_die = 0;
    sts.clear();
    msg.read_data(&num_x_die, sizeof(num_x_die), sts);
    if (!sts.ok())
	fprintf(stderr, "ERROR SET_SUBSTRATE_INORMATION read_data num_x_die: %s\n", sts.msg());

    unsigned int num_y_die = 0;
    sts.clear();
    msg.read_data(&num_y_die, sizeof(num_y_die), sts);
    if (!sts.ok())
	fprintf(stderr, "ERROR SET_SUBSTRATE_INORMATION read_data num_y_die: %s\n", sts.msg());

    double flat = 0;
    sts.clear();
    msg.read_data(&flat, sizeof(flat), sts);
    if (!sts.ok())
	fprintf(stderr, "ERROR SET_SUBSTRATE_INORMATION read_data flat: %s\n", sts.msg());

    unsigned int num_die = 0;
    sts.clear();
    msg.read_data(&num_die, sizeof(num_die), sts);
    if (!sts.ok())
	fprintf(stderr, "ERROR SET_SUBSTRATE_INORMATION read num_die: %s\n", sts.msg());

    sts.clear();
    msg.read(temp_value, sts);
    if (!sts.ok())
	fprintf(stderr, "ERROR SET_SUBSTRATE_INORMATION read origin: %s\n", sts.msg());
    EVX_SUBSTRATE_ORIGIN origin = (EVX_SUBSTRATE_ORIGIN)temp_value;

    sts.clear();
    msg.close_read(sts);
    if (!sts.ok())
	fprintf(stderr, "Error SET_SUBSTRATE_INFORMATION close_read: %s\n",sts.msg());
    
    //reply to the socket connection
    sts.clear();
    msg.reply(STS_OK,sts);
    if (!sts.ok())
	fprintf(stderr, "Error replying to SET_SUBSTRATE_INFORMATION command: %s\n",sts.msg());

    EAL_setSubstrateInformation(substrate_type, unit, wafer_size, die_height, die_width, num_x_die, num_y_die, flat, num_die, origin, sts);
    
    // send the sync
    sts.clear();
    int result = 0;
    msg.write(result, sts);
    if (!sts.ok())
	fprintf(stderr, "Error SET_SUBSTRATE_INFORMATION gettting result: %s\n",sts.msg());
	
    sts.clear();
    msg.close_write(sts);
    if (!sts.ok())
	fprintf(stderr, "Error replying to SET_SUBSTRATE_INFORMATION close_write command: %s\n",sts.msg());    
}

void handle_set_wafer_center_die(IPC_MSG& msg)
{
    int x = 0;
    STS sts;
    sts.clear();
    msg.read(x, sts);
    if (!sts.ok())
	fprintf(stderr, "ERROR SET_WAFER_CENTER_DIE read x: %s\n", sts.msg());

    int y = 0;
    sts.clear();
    msg.read(y, sts);
    if (!sts.ok())
	fprintf(stderr, "ERROR SET_WAFER_CENTER_DIE read y: %s\n", sts.msg());

    sts.clear();
    msg.close_read(sts);
    if (!sts.ok())
	fprintf(stderr, "Error SET_WAFER_CENTER_DIE close_read: %s\n",sts.msg());
    
    //reply to the socket connection
    sts.clear();
    msg.reply(STS_OK,sts);
    if (!sts.ok())
	fprintf(stderr, "Error replying to SET_WAFER_CENTER_DIE command: %s\n",sts.msg());

    EAL_setWaferCenterDie(x, y, sts);
    
    // send the sync
    sts.clear();
    int result = 0;
    msg.write(result, sts);
    if (!sts.ok())
	fprintf(stderr, "Error SET_WAFER_CENTER_DIE gettting result: %s\n",sts.msg());
	
    sts.clear();
    msg.close_write(sts);
    if (!sts.ok())
	fprintf(stderr, "Error replying to SET_WAFER_CENTER_DIE close_write command: %s\n",sts.msg());    
}

void handle_set_wafer_coord_direction(IPC_MSG& msg)
{
    bool left = false;
    STS sts;
    sts.clear();
    msg.read_data(&left, sizeof(left), sts);
    if (!sts.ok())
	fprintf(stderr, "ERROR SET_WAFER_COORD_DIRECTION read left: %s\n", sts.msg());

    bool up = false;
    sts.clear();
    msg.read_data(&up, sizeof(up), sts);
    if (!sts.ok())
	fprintf(stderr, "ERROR SET_WAFER_COORD_DIRECTION read up: %s\n", sts.msg());

    sts.clear();
    msg.close_read(sts);
    if (!sts.ok())
	fprintf(stderr, "Error SET_WAFER_COORD_DIRECTION close_read: %s\n",sts.msg());
    
    //reply to the socket connection
    sts.clear();
    msg.reply(STS_OK,sts);
    if (!sts.ok())
	fprintf(stderr, "Error replying to SET_WAFER_COORD_DIRECTION command: %s\n",sts.msg());

    EAL_setWaferCoordDirection(left, up, sts);
    
    // send the sync
    sts.clear();
    int result = 0;
    msg.write(result, sts);
    if (!sts.ok())
	fprintf(stderr, "Error SET_WAFER_CENTER_DIE gettting result: %s\n",sts.msg());
	
    sts.clear();
    msg.close_write(sts);
    if (!sts.ok())
	fprintf(stderr, "Error replying to SET_WAFER_CENTER_DIE close_write command: %s\n",sts.msg());    
}

void handle_set_wafer_first_die(IPC_MSG& msg)
{
    int x = 0;
    STS sts;
    sts.clear();
    msg.read(x, sts);
    if (!sts.ok())
	fprintf(stderr, "ERROR SET_WAFER_FIRST_DIE read x: %s\n", sts.msg());

    int y = 0;
    sts.clear();
    msg.read(y, sts);
    if (!sts.ok())
	fprintf(stderr, "ERROR SET_WAFER_FIRST_DIE read y: %s\n", sts.msg());

    sts.clear();
    msg.close_read(sts);
    if (!sts.ok())
	fprintf(stderr, "Error SET_WAFER_FIRST_DIE close_read: %s\n",sts.msg());
    
    //reply to the socket connection
    sts.clear();
    msg.reply(STS_OK,sts);
    if (!sts.ok())
	fprintf(stderr, "Error replying to SET_WAFER_FIRST_DIE command: %s\n",sts.msg());

    EAL_setWaferFirstDie(x, y, sts);
    
    // send the sync
    sts.clear();
    int result = 0;
    msg.write(result, sts);
    if (!sts.ok())
	fprintf(stderr, "Error SET_WAFER_FIRST_DIE gettting result: %s\n",sts.msg());
	
    sts.clear();
    msg.close_write(sts);
    if (!sts.ok())
	fprintf(stderr, "Error replying to SET_WAFER_FIRST_DIE close_write command: %s\n",sts.msg());    
}

void handle_set_wafer_reference_die(IPC_MSG& msg)
{
    int x = 0;
    STS sts;
    sts.clear();
    msg.read(x, sts);
    if (!sts.ok())
	fprintf(stderr, "ERROR SET_WAFER_REFERENCE_DIE read x: %s\n", sts.msg());

    int y = 0;
    sts.clear();
    msg.read(y, sts);
    if (!sts.ok())
	fprintf(stderr, "ERROR SET_WAFER_REFERENCE_DIE read y: %s\n", sts.msg());

    sts.clear();
    msg.close_read(sts);
    if (!sts.ok())
	fprintf(stderr, "Error SET_WAFER_REFERENCE_DIE close_read: %s\n",sts.msg());
    
    //reply to the socket connection
    sts.clear();
    msg.reply(STS_OK,sts);
    if (!sts.ok())
	fprintf(stderr, "Error replying to SET_WAFER_REFERENCE_DIE command: %s\n",sts.msg());

    EAL_setWaferReferenceDie(x, y, sts);
    
    // send the sync
    sts.clear();
    int result = 0;
    msg.write(result, sts);
    if (!sts.ok())
	fprintf(stderr, "Error SET_WAFER_REFERENCE_DIE gettting result: %s\n",sts.msg());
	
    sts.clear();
    msg.close_write(sts);
    if (!sts.ok())
	fprintf(stderr, "Error replying to SET_WAFER_REFERENCE_DIE close_write command: %s\n",sts.msg());    
}

void handle_getPluginList(IPC_MSG &msg)
{
    STS sts;
    sts.clear();
    msg.close_read(sts);
    if (!sts.ok())
        fprintf(stderr, "Error GET_PLUGIN_LIST close_read: %s\n",sts.msg());

    sts.clear();
    msg.reply(STS_OK,sts);
    if (!sts.ok())
        fprintf(stderr, "Error replying to GET_PLUGIN_LIST command: %s\n",sts.msg());

    std::vector<std::string> pluginList;
    EAL_getPluginList(pluginList, sts);

    int num_plugins = pluginList.size();
    sts.clear();
    msg.write(num_plugins, sts);
    if (!sts.ok())
        fprintf(stderr, "Error replying to GET_PLUGIN_LIST sending num_plugins: %s\n",sts.msg());

    sts.clear();
    for (int ii=0; ii<num_plugins; ii++)
    {
        msg.write_lstr((TEXT *)pluginList[ii].c_str(), sts);
    }

    sts.clear();
    msg.close_write(sts);
    if (!sts.ok())
        fprintf(stderr, "Error replying to GET_PLUGINS_LIST close_write command: %s\n",sts.msg());
}

void handle_setQAMode(IPC_MSG &msg)
{
    STS sts;
    int value = EVX_QA_INLINE;

    sts.clear();
    msg.read(value, sts);
    if (!sts.ok())
       fprintf(stderr, "Error reading QAMode state: %s\n", sts.msg());

    msg.close_read(sts);

    sts.clear();
    msg.reply(STS_OK, sts);
    if (!sts.ok())
       fprintf(stderr, "Error replying to SET QAMode command: %s\n", sts.msg());

    EAL_setQAMode((EVX_QA_MODE)value, sts);

    msg.close_write(sts);
}

void handle_getQAMode(IPC_MSG &msg)
{
    STS sts;

    // close read, no data to read
    msg.close_read(sts);

    // reply to the socket connection
    sts.clear();
    msg.reply(STS_OK, sts);
    if (!sts.ok())
       fprintf(stderr, "Error replying to get QAMode command: %s\n", sts.msg());


    // call EAL, get result
    EVX_QA_MODE value = EAL_getQAMode(sts);
    msg.write(value, sts);
    if (!sts.ok())
       fprintf(stderr, "Error getting QAMode: %s\n", sts.msg());
    msg.close_write(sts);
}

void handle_setQARetestCount(IPC_MSG &msg)
{
    STS sts;
    LWORD value = 0;

    sts.clear();
    msg.read(value, sts);
    if (!sts.ok())
       fprintf(stderr, "Error reading QARetestCount state: %s\n", sts.msg());

    msg.close_read(sts);

    sts.clear();
    msg.reply(STS_OK, sts);
    if (!sts.ok())
       fprintf(stderr, "Error replying to SET QARetestCount command: %s\n", sts.msg());

    EAL_setQARetestCount(value, sts);

    msg.close_write(sts);
}

void handle_getQARetestCount(IPC_MSG &msg)
{
    STS sts;

    // close read, no data to read
    msg.close_read(sts);

    // reply to the socket connection
    sts.clear();
    msg.reply(STS_OK, sts);
    if (!sts.ok())
       fprintf(stderr, "Error replying to get QARetestCount command: %s\n", sts.msg());


    // call EAL, get result
    LWORD value = EAL_getQARetestCount(sts);
    msg.write(value, sts);
    if (!sts.ok())
       fprintf(stderr, "Error getting QARetestCount: %s\n", sts.msg());
    msg.close_write(sts);
}

void handle_setSamplingEnable(IPC_MSG &msg)
{
    STS sts;
    BOOL value = TRUE;

    sts.clear();
    msg.read(value, sts);
    if (!sts.ok())
       fprintf(stderr, "Error reading SamplingEnable state: %s\n", sts.msg());

    msg.close_read(sts);

    sts.clear();
    msg.reply(STS_OK, sts);
    if (!sts.ok())
       fprintf(stderr, "Error replying to SET SamplingEnable command: %s\n", sts.msg());

    EAL_setSamplingEnable(value, sts);

    msg.close_write(sts);
}

void handle_setSamplingEnablePerTest(IPC_MSG &msg)
{
    STS sts;
    int test_number = 0;
    BOOL enable = TRUE;
    int start_after  = 0;
    int interval = 1;
    
    sts.clear();
    msg.read(test_number, sts);
    if (!sts.ok())
       fprintf(stderr, "Error reading test_number for SamplingEnable: %s\n", sts.msg());

    sts.clear();
    msg.read(enable, sts);
    if (!sts.ok())
       fprintf(stderr, "Error reading enable SamplingEnable: %s\n", sts.msg());

    sts.clear();
    msg.read(start_after, sts);
    if (!sts.ok())
       fprintf(stderr, "Error reading start_after for SamplingEnable: %s\n", sts.msg());

    sts.clear();
    msg.read(interval, sts);
    if (!sts.ok())
       fprintf(stderr, "Error reading interval for SamplingEnable: %s\n", sts.msg());
              
    msg.close_read(sts);

    sts.clear();
    msg.reply(STS_OK, sts);
    if (!sts.ok())
       fprintf(stderr, "Error replying to SET SamplingEnable command: %s\n", sts.msg());

    EAL_setSamplingEnable(test_number, enable, start_after, interval, sts);

    msg.close_write(sts);
}

void handle_getSamplingEnable(IPC_MSG &msg)
{
    STS sts;

    // close read, no data to read
    msg.close_read(sts);

    // reply to the socket connection
    sts.clear();
    msg.reply(STS_OK, sts);
    if (!sts.ok())
       fprintf(stderr, "Error replying to get SamplingEnable command: %s\n", sts.msg());

    // call EAL, get result
    BOOL value = EAL_getSamplingEnable(sts);
    msg.write(value, sts);
    if (!sts.ok())
       fprintf(stderr, "Error getting SamplingEnable: %s\n", sts.msg());
    msg.close_write(sts);
}

void handle_getSamplingEnablePerTest(IPC_MSG &msg)
{
    STS sts;
    int test_number = 0;
    
   sts.clear();
    msg.read(test_number, sts);
    if (!sts.ok())
       fprintf(stderr, "Error reading test_number for GetSamplingEnable: %s\n", sts.msg());
       
    msg.close_read(sts);

    // reply to the socket connection
    sts.clear();
    msg.reply(STS_OK, sts);
    if (!sts.ok())
       fprintf(stderr, "Error replying to GetSamplingEnable command: %s\n", sts.msg());

    // call EAL, get result
    BOOL enable = EAL_getSamplingEnable(test_number, sts);
    msg.write(enable, sts);
    if (!sts.ok())
       fprintf(stderr, "Error getting SamplingEnable: %s\n", sts.msg());
    msg.close_write(sts);
}

void handle_getSamplingStartAfter(IPC_MSG &msg)
{
    STS sts;
    int test_number = 0;
    
   sts.clear();
    msg.read(test_number, sts);
    if (!sts.ok())
       fprintf(stderr, "Error reading test_number for GetSamplingStartAfter: %s\n", sts.msg());
       
    msg.close_read(sts);

    // reply to the socket connection
    sts.clear();
    msg.reply(STS_OK, sts);
    if (!sts.ok())
       fprintf(stderr, "Error replying to GetSamplingStartAfter command: %s\n", sts.msg());


    // call EAL, get result
    int start_after = EAL_getSamplingStartAfter(test_number, sts);
    msg.write(start_after, sts);
    if (!sts.ok())
       fprintf(stderr, "Error getting SamplingStartAfter: %s\n", sts.msg());
    msg.close_write(sts);
}

void handle_getSamplingInterval(IPC_MSG &msg)
{
    STS sts;
    int test_number = 0;
    
   sts.clear();
    msg.read(test_number, sts);
    if (!sts.ok())
       fprintf(stderr, "Error reading test_number for GetSamplingStartAfter: %s\n", sts.msg());
       
    msg.close_read(sts);

    // reply to the socket connection
    sts.clear();
    msg.reply(STS_OK, sts);
    if (!sts.ok())
       fprintf(stderr, "Error replying to GetSamplingInterval command: %s\n", sts.msg());

    // call EAL, get result
    int interval = EAL_getSamplingInterval(test_number, sts);
    msg.write(interval, sts);
    if (!sts.ok())
       fprintf(stderr, "Error getting SamplingInterval: %s\n", sts.msg());
    msg.close_write(sts);
}

void handle_setSkippingEnable(IPC_MSG &msg)
{
    STS sts;
    BOOL value = TRUE;

    sts.clear();
    msg.read(value, sts);
    if (!sts.ok())
       fprintf(stderr, "Error reading SkippingEnable state: %s\n", sts.msg());

    msg.close_read(sts);

    sts.clear();
    msg.reply(STS_OK, sts);
    if (!sts.ok())
       fprintf(stderr, "Error replying to SET SkippingEnable command: %s\n", sts.msg());

    EAL_setSkippingEnable(value, sts);

    msg.close_write(sts);
}


void handle_setSkipping(IPC_MSG &msg)
{
    STS sts;
    BOOL enable = TRUE;
    int test_number = 0;
    
   sts.clear();
    msg.read(test_number, sts);
    if (!sts.ok())
       fprintf(stderr, "Error reading test_number for Skipping: %s\n", sts.msg());

    sts.clear();
    msg.read(enable, sts);
    if (!sts.ok())
       fprintf(stderr, "Error reading Skipping state: %s\n", sts.msg());

    msg.close_read(sts);

    sts.clear();
    msg.reply(STS_OK, sts);
    if (!sts.ok())
       fprintf(stderr, "Error replying to SET Skipping command: %s\n", sts.msg());

    EAL_setSkipping(test_number, enable, sts);

    msg.close_write(sts);
}


void handle_getSkippingEnable(IPC_MSG &msg)
{
    STS sts;

    // close read, no data to read
    msg.close_read(sts);

    // reply to the socket connection
    sts.clear();
    msg.reply(STS_OK, sts);
    if (!sts.ok())
       fprintf(stderr, "Error replying to get SkippingEnable command: %s\n", sts.msg());


    // call EAL, get result
    BOOL value = EAL_getSkippingEnable(sts);
    msg.write(value, sts);
    if (!sts.ok())
       fprintf(stderr, "Error getting SkippingEnable: %s\n", sts.msg());
    msg.close_write(sts);
}

void handle_getSkipping(IPC_MSG &msg)
{
    STS sts;
    int test_number = 0;
    
   sts.clear();
    msg.read(test_number, sts);
    if (!sts.ok())
       fprintf(stderr, "Error reading test_number for Skipping: %s\n", sts.msg());

    // close read, no data to read
    msg.close_read(sts);

    // reply to the socket connection
    sts.clear();
    msg.reply(STS_OK, sts);
    if (!sts.ok())
       fprintf(stderr, "Error replying to get Skipping command: %s\n", sts.msg());

    // call EAL, get result
    BOOL enable = EAL_getSkipping(test_number, sts);
    msg.write(enable, sts);
    if (!sts.ok())
       fprintf(stderr, "Error getting Skipping: %s\n", sts.msg());
    msg.close_write(sts);
}

void handle_getTestNumbers(IPC_MSG& msg)
{
    STS sts;
    msg.close_read(sts);
    
    // reply to the socket connection
    sts.clear();
    msg.reply(STS_OK, sts);
    if (!sts.ok())
        fprintf(stderr, "Error replying to get TestNumbers command: %s\n", sts.msg());

    std::vector<int> testNumbers;
    EAL_getTestNumbers(testNumbers, sts);

    int num = testNumbers.size();
    sts.clear();
    msg.write(num, sts);
    if (!sts.ok())
        fprintf(stderr, "Error replying to TestNumbers sending size of array: %s\n",
                sts.msg());        

    sts.clear();
    for (int idx = 0; idx < num; ++idx)
        msg.write(testNumbers[idx], sts);
   
    sts.clear();
    msg.close_write(sts);
    if (!sts.ok())
        fprintf(stderr, "Error replying to TestNumbers close_write command: %s\n",sts.msg());    
}

void handle_multisite_set_expression(IPC_MSG &msg)
{
    STS sts;
    char *name = NULL;
    boolean another_status;

    //read the value
    sts.clear();
    msg.read_lstr((char *&)name,sts);
    if (!sts.ok())
        fprintf(stderr, "Error reading the multisite expr_name string: %s\n",sts.msg());
    std::string exprName(name);
    delete []name;

    // get number of values
    int numVals = 0;
    sts.clear();
    msg.read(numVals, sts);
    if (!sts.ok())
	fprintf(stderr, "Error  reading multisite expression number of values (%d): %s\n",numVals, sts.msg());
   
    //read the values
    std::vector<std::string> exprValues;
    for (int ii=0; ii<numVals; ii++) 
    {
	sts.clear();
	msg.read_lstr((char *&)name,sts);
	if (!sts.ok())
	    fprintf(stderr, "Error reading the multisite expr_value (%s): %s\n",name, sts.msg());
	exprValues.push_back(name);
	delete []name;
    }

    msg.close_read(sts);

    sts.clear();
    msg.reply(STS_OK,sts);
    if (!sts.ok())
        fprintf(stderr, "Error replying to MULTISITE_SET EXPRESSION command: %s\n",sts.msg());

    if(envifDebug)
    {
	fprintf(stderr, "In CMD_ENVIF_MULTISITE_SET_EXPRESSION.  Calling EAL_set_expression().\n");
	fprintf(stderr, "exprName string is: %s\n",exprName.c_str());
	for (int ii= 0; ii < numVals; ii++)
	    fprintf(stderr, "exprValues[%d] : %s\n",ii, exprValues[ii].c_str());
    }

    another_status = EAL_set_expression( exprName, exprValues, sts);

    sts.clear();
    msg.write(another_status,sts);
    if (!sts.ok())
        fprintf(stderr, "Error writing status value: %s\n",sts.msg());

    msg.close_write(sts); 
}


void handle_getProtectedProgram(IPC_MSG &msg)
{
    STS sts;

    // close read, no data to read
    msg.close_read(sts);

    // reply to the socket connection
    sts.clear();
    msg.reply(STS_OK, sts);
    if (!sts.ok())
       fprintf(stderr, "Error replying to get ProtectedProgram command: %s\n", sts.msg());


    // call EAL, get result
    BOOL value = EAL_getProtectedProgram(sts);
    msg.write(value, sts);
    if (!sts.ok())
       fprintf(stderr, "Error getting ProtectedProgram: %s\n", sts.msg());
    msg.close_write(sts);
}

// -h- int rpc_handler_eal(IPC_MSG& msg)
//  This is the  server RPC handler for Envision Access Library.
//  The function rpc_handler_eal() can be called after the application
//  has processed any other commands outside of the eal.
int rpc_handler_eal(IPC_MSG& msg)
{

    DSP_HDR *hdr = msg.rhdr();

    switch (hdr->cmd)
	{
	case CMD_ENVIF_TEST :
	    {
	    handle_test(msg);
	    }
	    break;
	case CMD_ENVIF_RETEST :
	    {
	    handle_retest(msg);
	    }
	    break;
        case CMD_ENVIF_EXEC_PAUSE:
	    {
	    handle_pause(msg);
	    }
	    break;
	case CMD_ENVIF_EXEC_RESUME:
	    {
	    handle_resume(msg);
	    }
	    break;
	case CMD_ENVIF_IS_EXEC_PAUSED:
	    {
	    handle_is_exec_paused(msg);
	    }
	    break;
	case CMD_ENVIF_RESET :
	    {
	    handle_reset(msg);
	    }
	    break;    
	case CMD_ENVIF_CHECK_RESET :
	    {
	    handle_check_reset(msg);
	    }
	    break;    
	case CMD_ENVIF_LOAD :
	    {
	    handle_load(msg);
	    }
	    break;
	case CMD_ENVIF_SAVE :
	    {	   	    
	    handle_save(msg); 
	    }
	    break;
	case CMD_ENVIF_SAVE_AS :
	    {	   	    
	    handle_save_as(msg);
	    }
	    break;
	case CMD_ENVIF_OVERLAY :
	    {
	    handle_overlay(msg);  
	    }
	    break;
	case CMD_ENVIF_KILL_ENG_MODE_TOOLS :
	    {
            handle_Kill_eng_mode_tools(msg);
	    }
	    break;
	case CMD_ENVIF_DEL_CACHE_FILE :
	    {
   	    handle_delete_release_cache_file(msg);  
	    }
	    break;
	case CMD_ENVIF_TERM_PROC :
	    {
	    handle_term_proc(msg);
	    }
	    break;
	case CMD_ENVIF_TERM_POWER_PROC :
	    {
	    handle_term_power_proc(msg);	     
	    }    
	    break;
	case CMD_ENVIF_SET_BREAK :
	    {
	    handle_set_break(msg);	     
	    }    
	    break;
	case CMD_ENVIF_SET_TRACE :
	    {
	    handle_set_trace(msg);	     
	    }    
	    break;
	case CMD_ENVIF_SET_DATALOG :
	    {
	    handle_set_datalog(msg);	     
	    }    
	    break;
	case CMD_ENVIF_SET_OVERRIDE :
	    {
	    handle_set_override(msg);	     
	    }    
	    break;
	case CMD_ENVIF_GET_BREAK :
	    {
	    handle_get_break(msg);	     
	    }    
	    break;
	case CMD_ENVIF_GET_TRACE :
	    {
	    handle_get_trace(msg);	     
	    }    
	    break;
	case CMD_ENVIF_GET_DATALOG :
	    {
	    handle_get_datalog(msg);	     
	    }    
	    break;
	case CMD_ENVIF_GET_OVERRIDE :
	    {
	    handle_get_override(msg);	     
	    }    
	    break;
    case CMD_ENVIF_GET_BREAKPOINT_LIST:
        {
        handle_get_breakpoint_list( msg );
        }    
        break;
    case CMD_ENVIF_GET_BREAKPOINT_STATUS:
        {
        handle_get_breakpoint_status( msg );
        }    
        break;
    case CMD_ENVIF_SET_BREAKPOINT_STATUS:
        {
        handle_set_breakpoint_status( msg );
        }    
        break;
	case CMD_ENVIF_GET_BREAKPOINT_STATE:
	    {
	    handle_get_breakpoint_state(msg);
	    }
	    break;
	case CMD_ENVIF_SPAWN_TOOL :
	    {
	    handle_spawn_tool(msg);	     
	    }    
	    break;
	case CMD_ENVIF_GET_COMMENTS :
	    {
	    handle_get_comments(msg);	     
	    }    
	    break;
	case CMD_ENVIF_SET_COMMENTS :
	    {
	    handle_set_comments(msg);	     
	    }    
	    break;
	case CMD_ENVIF_GET_NUMBER_COUNTERS :
	    {
	    handle_get_number_counters(msg);	     
	    }    
	    break;
 	case CMD_ENVIF_GET_COUNTER_VALUE :
 	    {
 	    handle_get_counter_value(msg);	     
 	    }    
 	    break;
 	case CMD_ENVIF_SET_COUNTER_VALUE :
 	    {
 	    handle_set_counter_value(msg);	     
 	    }    
 	    break;
 	case CMD_ENVIF_RESET_COUNTERS :
 	    {
 	    handle_reset_counters(msg);	     
 	    }    
 	    break;
 	case CMD_ENVIF_GET_LOT_INFO :
 	    {
 	    handle_get_lot_info(msg);	     
 	    }    
 	    break;
 	case CMD_ENVIF_SET_LOT_INFO :
 	    {
 	    handle_set_lot_info(msg);	     
 	    }    
 	    break;
 	case CMD_ENVIF_SET_LOT_RETEST :
 	    {
 	    handle_set_lot_retest(msg);	     
 	    }
 	    break;
 	case CMD_ENVIF_GET_LOT_RETEST :
 	    {
 	    handle_get_lot_retest(msg);	     
 	    }
 	    break;
 	case CMD_ENVIF_GET_PERF_STATE :
 	    {
 	    handle_get_perf_state(msg);	     
 	    }    
 	    break;
 	case CMD_ENVIF_SET_PERF_STATE :
 	    {
 	    handle_set_perf_state(msg);	     
 	    }    
 	    break;
 	case CMD_ENVIF_GET_PERF_STRING :
 	    {
 	    handle_get_perf_string(msg);	     
 	    }    
 	    break;
 	case CMD_ENVIF_PROFILER_START :
 	    {
 	    handle_profiler_start(msg);	     
 	    }    
 	    break;
 	case CMD_ENVIF_PROFILER_STOP :
 	    {
 	    handle_profiler_stop(msg);	     
 	    }    
 	    break;
 	case CMD_ENVIF_PROFILER_TRANSFER :
 	    {
 	    handle_profiler_transfer(msg);	     
 	    }    
 	    break;
 	case CMD_ENVIF_PROFILER_RESET :
 	    {
 	    handle_profiler_reset(msg);	     
 	    }    
 	    break;
 	case CMD_ENVIF_GET_NUM_ACTIVE_OBJ :
 	    {
 	    handle_get_num_active_obj(msg);	     
 	    }    
 	    break;
 	case CMD_ENVIF_RETURN_ACTIVE_OBJ :
 	    {
 	    handle_return_active_obj(msg);	     
 	    }    
 	    break;
 	case CMD_ENVIF_GET_ACTIVE_OBJ :
 	    {
 	    handle_get_active_obj(msg);	     
 	    }    
 	    break;
 	case CMD_ENVIF_SET_ACTIVE_OBJ :
 	    {
 	    handle_set_active_obj(msg);	     
 	    }    
 	    break;
 	case CMD_ENVIF_SET_SAMPLE_FREQ :
 	    {
 	    handle_set_sample_freq(msg);	     
 	    }    
 	    break;
 	case CMD_ENVIF_GET_SAMPLE_FREQ :
 	    {
 	    handle_get_sample_freq(msg);	     
 	    }    
 	    break;

 	case CMD_ENVIF_SET_SAMPLE_FREQ_DLOG :
 	    {
 	    handle_set_sample_freq_for_dlog(msg);	     
 	    }    
 	    break;
 	case CMD_ENVIF_GET_SAMPLE_FREQ_DLOG :
 	    {
 	    handle_get_sample_freq_for_dlog(msg);	     
 	    }    
 	    break;
 	case CMD_ENVIF_GET_TESTID_DLOG :
 	    {
 	    handle_get_testid_for_dlog(msg);	     
 	    }    
 	    break;
 	case CMD_ENVIF_SET_TESTID_DLOG :
 	    {
 	    handle_set_testid_for_dlog(msg);	     
 	    }    
 	    break;
 	case CMD_ENVIF_GET_FILEFREQ_DLOG :
 	    {
 	    handle_get_file_freq_for_dlog(msg);	     
 	    }    
 	    break;
 	case CMD_ENVIF_SET_FILEFREQ_DLOG :
 	    {
 	    handle_set_file_freq_for_dlog(msg);	     
 	    }    
 	    break;
 	case CMD_ENVIF_GET_FILEDEST_DLOG :
 	    {
 	    handle_get_file_dest_for_dlog(msg);	     
 	    }    
 	    break;
 	case CMD_ENVIF_SET_FILEDEST_DLOG :
 	    {
 	    handle_set_file_dest_for_dlog(msg);	     
 	    }    
 	    break;
 	case CMD_ENVIF_GET_TYPE_DLOG :
 	    {
 	    handle_get_type_for_dlog(msg);	     
 	    }    
 	    break;
 	case CMD_ENVIF_SET_TYPE_DLOG :
 	    {
 	    handle_set_type_for_dlog(msg);	     
 	    }    
 	    break;
 	case CMD_ENVIF_SET_FUNC_FAILCOUNT :
 	    {
 	    handle_set_func_failcount(msg);	     
 	    }    
 	    break;
 	case CMD_ENVIF_GET_FUNC_FAILCOUNT :
 	    {
 	    handle_get_func_failcount(msg);	     
 	    }    
 	    break;
 	case CMD_ENVIF_SET_SCAN_FAILCOUNT :
 	    {
 	    handle_set_scan_failcount(msg);	     
 	    }    
 	    break;
 	case CMD_ENVIF_GET_SCAN_FAILCOUNT :
 	    {
 	    handle_get_scan_failcount(msg);	     
 	    }    
 	    break;
 	case CMD_ENVIF_SET_BEFORE_FAILCOUNT :
 	    {
 	    handle_set_before_failcount(msg);	     
 	    }    
 	    break;
 	case CMD_ENVIF_GET_BEFORE_FAILCOUNT :
 	    {
 	    handle_get_before_failcount(msg);	     
 	    }    
 	    break;
 	case CMD_ENVIF_SET_AFTER_FAILCOUNT :
 	    {
 	    handle_set_after_failcount(msg);	     
 	    }    
 	    break;
 	case CMD_ENVIF_GET_AFTER_FAILCOUNT :
 	    {
 	    handle_get_after_failcount(msg);	     
 	    }    
 	    break;
 	case CMD_ENVIF_SET_DEFAULT_DATALOG :
 	    {
 	    handle_set_default_datalog(msg);	     
 	    }    
 	    break;
 	case CMD_ENVIF_GET_DEFAULT_DATALOG :
 	    {
 	    handle_get_default_datalog(msg);	     
 	    }    
 	    break;
 	case CMD_ENVIF_GET_DFLT_DLOG_BEFORE :
 	    {
 	    handle_get_dflt_datalog_before(msg);	     
 	    }    
 	    break;
 	case CMD_ENVIF_GET_DATALOG_STRING :
 	    {
 	    handle_get_datalog_string(msg);	     
 	    }    
 	    break;
 	case CMD_ENVIF_SET_DATALOG_STRING :
 	    {
 	    handle_set_datalog_string(msg);	     
 	    }    
 	    break;
 	case CMD_ENVIF_GET_NUM_DATALOGS :
 	    {
 	    handle_get_num_datalogs(msg);	     
 	    }    
 	    break;
 	case CMD_ENVIF_DELETE_EIM :
 	    {
 	    handle_delete_EIM(msg);	     
 	    }    
 	    break;
 	case CMD_ENVIF_GET_NUM_EIM_METHODS :
 	    {
 	    handle_get_num_EIM_methods(msg);	     
 	    }    
 	    break;
 	case CMD_ENVIF_GET_EIM_METHOD :
 	    {
 	    handle_get_EIM_method(msg);	     
 	    }    
 	    break;
 	case CMD_ENVIF_GET_NUM_EIM_OBJECTS :
 	    {
 	    handle_get_num_EIM_objects(msg);	     
 	    }    
 	    break;
 	case CMD_ENVIF_GET_EIM_OBJECT :
 	    {
 	    handle_get_EIM_object(msg);	     
 	    }    
 	    break;
 	case CMD_ENVIF_GET_NUM_CUR_EIM_METHODS :
 	    {
 	    handle_get_num_current_EIM_methods(msg);	     
 	    }    
 	    break;
 	case CMD_ENVIF_GET_EIM_SELECTED :
 	    {
 	    handle_get_EIM_selected(msg);	     
 	    }    
 	    break;
 	case CMD_ENVIF_INSERT_EIM :
 	    {
 	    handle_insert_EIM(msg);	     
 	    }    
 	    break;
	case CMD_ENVIF_SET_CUR_EIM_OBJECT :
	  {
	    handle_set_EIM_current_object(msg);
	  }
	break;
	case CMD_ENVIF_GET_CUR_EIM_OBJECT :
	  {
	    handle_get_EIM_current_object(msg);
	  }
	break;
	case CMD_ENVIF_GET_CUR_EIM_METHODS :
	  {
	    handle_get_EIM_current_methods(msg);
	  }
	break;
	case CMD_ENVIF_DELETE_EIM_OBJECT:
	  {
	    handle_delete_EIM_object(msg);
	  }
	break;
 	case CMD_ENVIF_SET_EXPRESSION :
 	    {
 	    handle_set_expression(msg);	     
 	    }    
 	    break;
 	case CMD_ENVIF_MULTISITE_SET_EXPRESSION :
 	    {
 	    handle_multisite_set_expression(msg);	     
 	    }    
 	    break;
        case CMD_ENVIF_GET_EXPRESSION :
            {
            handle_get_expression(msg);      
            }    
            break;

	case CMD_ENVIF_GET_SUMMARY :
	  {
	    handle_get_summary(msg);
	  }
	  break;
	case CMD_ENVIF_SET_SUMMARY :
	  {
	    handle_set_summary(msg);
	  }
	  break;
    case CMD_ENVIF_SET_SUMMARY_QA :
      {
        handle_set_summary_type(msg);
      }
      break;
	case CMD_ENVIF_GET_NUM_DLOG_FORMAT :
	  {
	    handle_get_num_dlog_format(msg);
	  }
	  break;
	case CMD_ENVIF_GET_DLOG_FORMAT :
	  {
	    handle_get_dlog_format(msg);
	  }
	  break;
        case CMD_ENVIF_GET_NUM_DLOG_ATTRIBUTES :
          {
            handle_get_num_dlog_attributes(msg);
          }
          break;
        case CMD_ENVIF_GET_DLOG_ATTRIBUTE_STRING :
          {
            handle_get_dlog_attribute_string(msg);
          }
          break;
        case CMD_ENVIF_SET_DLOG_ATTRIBUTE :
          {
            handle_set_dlog_attribute(msg);
          }
          break;
	case CMD_ENVIF_OUTPUT_PARTIAL_SUMMARY :
	  {
	    handle_output_partial_summary(msg);
	  }
	  break;
	case CMD_ENVIF_OUTPUT_FINAL_SUMMARY :
	  {
	    handle_output_final_summary(msg);
	  }
	  break;
	case CMD_ENVIF_CLEAR_PARTIAL_SUMMARY :
	  {
	    handle_clear_partial_summary(msg);
	  }
	  break;
	case CMD_ENVIF_CLEAR_FINAL_SUMMARY :
	  {
	    handle_clear_final_summary(msg);
	  }
	  break;
      case CMD_ENVIF_SET_LOT_TYPE_SUMMARY:
         handle_setLotTypeSummary( msg );
         break;
      case CMD_ENVIF_GET_LOT_TYPE_SUMMARY:
         handle_getLotTypeSummary( msg );
         break;
	case CMD_ENVIF_GET_TESTID :
	  {
	    handle_get_testID(msg);
	  }
	  break;
	case CMD_ENVIF_SET_TESTID :
	  {
	    handle_set_testID(msg);
	  }
	  break;
	case CMD_ENVIF_GET_TESTID_INT :
	  {
	    handle_get_testID_int(msg);
	  }
	  break;
	case CMD_ENVIF_SET_TESTID_INT :
	  {
	    handle_set_testID_int(msg);
	  }
	  break;
	case CMD_ENVIF_FORMAT_NEXT_MAJORID_DEFAULT :
	  {
	    handle_format_next_major_ID_default(msg);
	  }
	  break;
	case CMD_ENVIF_GET_MAJORID_TYPE :
	  {
	    handle_get_major_ID_type(msg);
	  }
	  break;
	case CMD_ENVIF_GET_MINORID_TYPE :
	  {
	    handle_get_minor_ID_type(msg);
	  }
	  break;
	case CMD_ENVIF_GET_TESTID_MODE :
	  {
	    handle_get_testID_mode(msg);
	  }
	  break;
	case CMD_ENVIF_SET_TESTID_MODE :
	  {
	    handle_set_testID_mode(msg);
	  }
	  break;
	case CMD_ENVIF_INSERT_OPVAR :
	  {
	    handle_insert_OpVar(msg);
	  }
	  break;
	case CMD_ENVIF_INSERT_OPVAR_INT :
	  {
	    handle_insert_OpVar_int(msg);
	  }
	  break;
	case CMD_ENVIF_DELETE_OPVAR :
	  {
	    handle_delete_OpVar(msg);
	  }
	  break;
	case CMD_ENVIF_DELETE_OPVAR_INT :
	  {
	    handle_delete_OpVar_int(msg);
	  }
	  break;
	case CMD_ENVIF_NUM_OPVAR :
	  {
	    handle_num_OpVar(msg);
	  }
	  break;
	case CMD_ENVIF_GET_OPVAR_NAME :
	  {
	    handle_get_OpVar_Name(msg);
	  }
	  break;
	case CMD_ENVIF_GET_OPVAR_ROW :
	  {
	    handle_get_OpVar_Row(msg);
	  }
	  break;
	case CMD_ENVIF_SET_OPVAR_NAME :
	  {
	    handle_set_OpVar_Name(msg);
	  }
	  break;
	case CMD_ENVIF_SET_OPVAR_ROW :
	  {
	    handle_set_OpVar_Row(msg);
	  }
	  break;
	case CMD_ENVIF_GET_OPVAR_LIST :
	  {
	    handle_get_OpVar_list(msg);
	  }
	  break;
	case CMD_ENVIF_SET_OPVAR_LIST :
	  {
	    handle_set_OpVar_list(msg);
	  }
	  break;
	case CMD_ENVIF_START_OF_WAFER :
	  {
	    handle_start_of_wafer(msg);
	  }
          break;
	case CMD_ENVIF_END_OF_WAFER :
	  {
	    handle_end_of_wafer(msg);
	  }
          break;
        case CMD_ENVIF_START_OF_LOT :
          {
            handle_start_of_lot(msg);
          }
          break;
        case CMD_ENVIF_END_OF_LOT :
          {
            handle_end_of_lot(msg);
          }
          break;
	case CMD_ENVIF_SET_SELECTED_SITES :
	  {
	    handle_set_selected_sites(msg);
	  }
          break;
	case CMD_ENVIF_SET_LOADED_SITES :
	  {
	    handle_set_loaded_sites(msg);
	  }
          break;
	case CMD_ENVIF_GET_NUM_SELECT_SITES :
	  {
	    handle_get_number_selected_sites(msg);
	  }
          break;
	case CMD_ENVIF_GET_NUM_LOAD_SITES :
	  {
	    handle_get_number_loaded_sites(msg);
	  }
          break;
	case CMD_ENVIF_GET_SELECTED_SITES :
	  {
	    handle_get_selected_sites(msg);
	  }
          break;
	case CMD_ENVIF_GET_LOADED_SITES :
	  {
	    handle_get_loaded_sites(msg);
	  }
	  break;
	case CMD_ENVIF_GET_NUM_SELECT_SITES_MODULE :
	  {
	    handle_get_number_selected_sites_module(msg);
	  }
          break;
	case CMD_ENVIF_GET_NUM_LOAD_SITES_MODULE :
	  {
	    handle_get_number_loaded_sites_module(msg);
	  }
          break;
	case CMD_ENVIF_GET_SELECTED_SITES_MODULE :
	  {
	    handle_get_selected_sites_module(msg);
	  }
          break;
	case CMD_ENVIF_GET_LOADED_SITES_MODULE :
	  {
	    handle_get_loaded_sites_module(msg);
	  }
	  break;
	case CMD_ENVIF_SET_WAFER_COORDS :
	  {
	    handle_set_wafer_coords(msg);
	  }
	  break;
	case CMD_ENVIF_GET_WAFER_COORDS :
	  {
	    handle_get_wafer_coords(msg);
	  }
	break;
	case CMD_ENVIF_GET_PROFILER_TPA_STATE :
	  {
	    handle_get_profiler_TPA_state(msg);
	  }
	  break;
	case CMD_ENVIF_GET_PROFILER_TC_STATE :
	  {
	    handle_get_profiler_TC_state(msg);
	  }
	  break;
	case CMD_ENVIF_GET_PROFILER_MODE :
	  {
	    handle_get_profiler_mode(msg);
	  }
	  break;
	case CMD_ENVIF_GET_PROFILER_LEVEL :
	  {
	    handle_get_profiler_level(msg);
	  }
	  break;
        case CMD_ENVIF_GET_PROFILER_MAKECSV :
          {
            handle_get_profiler_makecsv(msg);
          }
          break;
	case CMD_ENVIF_GET_PROFILER_WFC :
	  {
	    handle_get_profiler_wfc(msg);
	  }
	  break;
	case CMD_ENVIF_GET_PROFILER_HTML :
	  {
	    handle_get_profiler_html(msg);
	  }
	  break;
        case CMD_ENVIF_GET_PROFILER_PRESENTATION :
          {
            handle_get_profiler_presentation(msg);
          }
          break;
	case CMD_ENVIF_GET_PROFILER_NAME :
	  {
	    handle_get_profiler_name(msg);
	  }
	  break;
	case CMD_ENVIF_GET_PROFILER_PATH :
	  {
	    handle_get_profiler_path(msg);
	  }
	  break;
        case CMD_ENVIF_GET_PROFILER_ENABLE_STATS:
          {
            handle_get_profiler_enable_stats(msg);
          }
          break;
        case CMD_ENVIF_GET_PROFILER_SAMPLE_SIZE:
          {
            handle_get_profiler_sample_size(msg);
          }
          break;
	case CMD_ENVIF_SET_TPA_TC :
	  {
	    handle_set_TPA_TC(msg);
	  }
	  break;
	case CMD_ENVIF_SET_PROFILER_NAME :
	  {
	    handle_set_profiler_name(msg);
	  }
	  break;
	case CMD_ENVIF_SET_PROFILER_PATH :
	  {
	    handle_set_profiler_path(msg);
	  }
	  break;
	case CMD_ENVIF_SET_PROFILER_MODE :
	  {
	    handle_set_profiler_mode(msg);
	  }
	  break;
	case CMD_ENVIF_SET_PROFILER_LEVEL :
	  {
	    handle_set_profiler_level(msg);
	  }
	  break;
        case CMD_ENVIF_SET_PROFILER_MAKECSV :
          {
            handle_set_profiler_makecsv(msg);
	  }
	  break;
	case CMD_ENVIF_SET_PROFILER_WFC :
	  {
	    handle_set_profiler_wfc(msg);
	  }
	  break;
	case CMD_ENVIF_SET_PROFILER_HTML :
	  {
	    handle_set_profiler_html(msg);
	  }
	  break;
        case CMD_ENVIF_SET_PROFILER_PRESENTATION :
          {
            handle_set_profiler_presentation(msg);
	  }
	  break;
        case CMD_ENVIF_SET_PROFILER_ENABLE_STATS:
          {
            handle_set_profiler_enable_stats(msg);
          }
          break;
        case CMD_ENVIF_SET_PROFILER_SAMPLE_SIZE:
          {
            handle_set_profiler_sample_size(msg);
          }
          break;
   case CMD_ENVIF_SET_SHOW_ALL_EXEC_TIME:
      handle_set_ShowAllExecTime(msg);
      break;
   case CMD_ENVIF_GET_SHOW_ALL_EXEC_TIME:
      handle_get_ShowAllExecTime(msg);
      break;

   // BSB 150549 11-20-2013 TransientDetect support
   case CMD_ENVIF_SET_TRANSIENT_DETECT:
      handle_set_TransientDetect(msg);
      break;
   case CMD_ENVIF_GET_TRANSIENT_DETECT:
      handle_get_TransientDetect(msg);
      break;

	case CMD_ENVIF_RECALIBRATE_TESTER :
	  {
	    handle_recalibrate_tester(msg);
	  }
	  break;
        case MTP_RESET_SYSTEM_HARDWARE :
          {
            handle_reset_digital_system(msg);
          }
          break;
	case CMD_ENVIF_ADD_CLIENT:
          {
   	    handle_addClient( msg );
          }
          break;
	case CMD_ENVIF_DEL_CLIENT:
          {
   	    handle_delClient( msg );
          }
          break;
        case CMD_ENVIF_SET_FAULT_CHECK:
          {
            handle_set_fault_check(msg);
          }
          break;
        case CMD_ENVIF_GET_FAULT_CHECK:
          {
            handle_get_fault_check(msg);
          }
          break;
	case CMD_ENVIF_PREPEND_LTXPATH:
          {
   	    handle_prepend_ltxpath( msg );
          }
          break;
	case CMD_ENVIF_EXECUTE_FLOW:
	  {
	    handle_execute_flow( msg );
	  }
          break;
	case CMD_ENVIF_EXECUTE_FLOW_WITH_RESET:
	  {
	    handle_execute_flow_with_reset( msg );
	  }
          break;
	case CMD_ENVIF_EXECUTE_TEST_FLOW:
	  {
	    handle_execute_test_flow( msg );
	  }
	break;
           case CMD_ENVIF_SET_FORCE_PATTERN_RELOAD:
           {
              handle_SetForcePatternReload( msg );
           }
           break;
           case CMD_ENVIF_GET_FORCE_PATTERN_RELOAD:
           {
              handle_GetForcePatternReload( msg );
           }
           break;
           case CMD_ENVIF_SET_SKIP_PATTERN_LOAD:
           {
              handle_SetSkipPatternLoad( msg );
           }
           break;
           case CMD_ENVIF_GET_SKIP_PATTERN_LOAD:
           {
              handle_GetSkipPatternLoad( msg );
           }
           break;
	   case CMD_ENVIF_CHECK_PROGRAM_CHANGE:
	  {
	    handle_check_program_changed( msg );
	  }
	  break;
	case CMD_ENVIF_OBJMAN_ABORT:
	  {
	    handle_objmanAbort( msg) ;
	  }
	break;
	case CMD_ENVIF_GET_BIN_NAME:
	  {
	    handle_get_bin_name( msg);
	  }
        break;
	case CMD_ENVIF_GET_MAX_BIN_OBJECTS:
	  {
	    handle_get_max_bin_objects( msg);
	  }
	break;
	case CMD_ENVIF_GET_BIN_INFO:
	  {
	    handle_get_bin_info( msg);
	  }
	break;
	case CMD_ENVIF_GET_BIN_COUNTS:
	  {
	    handle_get_bin_counts( msg);
	  }
	  break;
        case CMD_ENVIF_GET_MAIN_BGC_RESULT:
           handle_getMainBackgroundResults( msg );
           break;
        case CMD_ENVIF_ENABLE_MAIN_BGC_RESULT:
           handle_enableMainBackgroundResults( msg );
           break;
        case CMD_ENVIF_DISABLE_MAIN_BGC_RESULT:
           handle_disableMainBackgroundResults( msg );
           break;

	case CMD_ENVIF_IS_LOG_DEFINED:
	   handle_is_log_defined( msg );
	   break;

	case CMD_ENVIF_LOG_NUM_COLUMNS:
	   handle_log_num_columns( msg );
	   break;

	case CMD_ENVIF_LOG_NUM_ROWS:
	   handle_log_num_rows( msg );
	   break;

	case CMD_ENVIF_LOG_GET_DATA_INT:
	   handle_log_get_data_int( msg );
	   break;

	case CMD_ENVIF_LOG_GET_DATA_DOUBLE:
	   handle_log_get_data_double( msg );
	   break;

	case CMD_ENVIF_LOG_GET_DATA_CHAR:
	   handle_log_get_data_char( msg );
	   break;

	case CMD_ENVIF_LOG_GET_STORAGE_INT:
	   handle_log_get_storage_int( msg );
	   break;

	case CMD_ENVIF_LOG_GET_STORAGE_DOUBLE:
	   handle_log_get_storage_double( msg );
	   break;

	case CMD_ENVIF_LOG_GET_STORAGE_CHAR:
	   handle_log_get_storage_char( msg );
	   break;

	case CMD_ENVIF_LOG_SET_DATA_INT:
	   handle_log_set_data_int( msg );
	   break;

	case CMD_ENVIF_LOG_SET_DATA_DOUBLE:
	   handle_log_set_data_double( msg );
	   break;

	case CMD_ENVIF_LOG_SET_DATA_CHAR:
	   handle_log_set_data_char( msg );
	   break;

	case CMD_ENVIF_LOG_RESET_DATA:
	   handle_log_reset_data( msg );
	   break;

	case CMD_ENVIF_VERIFY_PATTERN:
	    handle_verify_pattern(msg);
	    break;
	
	case CMD_ENVIF_VERIFY_PATTERNS:
	    handle_verify_patterns(msg);
	    break;
	    
	case CMD_ENVIF_GET_LOADED_PATTERNS:
	    handle_get_loaded_patterns( msg);
	    break;
	    
	case CMD_ENVIF_GET_NUM_LOADED_PATTERNS:
	    handle_get_num_loaded_patterns( msg);
	    break;

	case CMD_ENVIF_GET_INT_DATA:
	    handle_get_int_data (msg);
	    break;
	
	case CMD_ENVIF_CONVERT_TO_AUTOBASE:
	    handle_convert_to_autobase(msg);
	    break;
	
	case CMD_ENVIF_PROGRAM_VALIDATE:
	    handle_program_validate(msg);
	    break;

	case CMD_ENVIF_SET_CURI_EQUIP_LIST:
	    handle_set_curi_equip_list(msg);
	    break;
	case CMD_ENVIF_GET_NUM_ROBOTS:
	    handle_get_num_robot_names(msg);
	    break;
	case CMD_ENVIF_GET_ROBOT_NAMES:
	    handle_get_robot_names(msg);
	    break;
	case CMD_ENVIF_GET_ROBOT_NAME:
	    handle_get_robot_name(msg);
	    break;
	case CMD_ENVIF_DELETE_CURI_EQUIP:
	    handle_delete_curi_equip(msg);
	    break;
	case CMD_ENVIF_INSERT_CURI_EQUIP:
	    handle_insert_curi_equip(msg);
	    break;
	case CMD_ENVIF_DELETE_ROBOT_OPTIONS:
	    handle_delete_robot_options(msg);
	    break;
	case CMD_ENVIF_SET_ROBOT_OPTIONS:
	    handle_set_robot_options(msg);
	    break;
	case CMD_ENVIF_GET_ROBOT_EQUIP_OBJECT:
	    handle_get_robot_equip_from_object(msg);
	    break;
	case CMD_ENVIF_GET_ROBOT_OPTION_OBJECT:
	    handle_get_robot_options_from_object(msg);
	    break;
	case CMD_ENVIF_SET_ACT_EXTINTF_OBJECT:
	    handle_set_active_extintf_object(msg);
	    break;
	case CMD_ENVIF_GET_ACT_EXTINTF_OBJECT:
	    handle_get_active_extintf_object(msg);
	    break;
	case CMD_ENVIF_DELETE_EXTINTF_OBJECT:
	    handle_delete_extintf_object(msg);
	    break;
	case CMD_ENVIF_INSERT_EXTINTF_OBJECT:
	    handle_insert_extintf_object(msg);
	    break;
	case CMD_ENVIF_GET_NUM_EXTINTF_OBJECTS:
	    handle_get_num_extintf_objects(msg);
	    break;
	case CMD_ENVIF_GET_EXTINTF_NAMES:
	    handle_get_extintf_names(msg);
	    break;
	case CMD_ENVIF_GET_EXTINTF_NAME:
	    handle_get_extintf_name(msg);
	    break;
	case CMD_ENVIF_SET_WAFER_INFORMATION:
	    handle_set_wafer_information(msg);
	    break;
	case CMD_ENVIF_SET_SUBSTRATE_INFORMATION:
	    handle_set_substrate_information(msg);
	    break;
	case CMD_ENVIF_SET_WAFER_CENTER_DIE:
	    handle_set_wafer_center_die(msg);
	    break;
	case CMD_ENVIF_SET_WAFER_COORD_DIRECTION:
	    handle_set_wafer_coord_direction(msg);
	    break;
	case CMD_ENVIF_SET_WAFER_FIRST_DIE:
	    handle_set_wafer_first_die(msg);
	    break;
	case CMD_ENVIF_SET_WAFER_REFERENCE_DIE:
	    handle_set_wafer_reference_die(msg);
	    break;
    case CMD_ENVIF_GET_PLUGIN_LIST:
        handle_getPluginList(msg);
        break;
        case CMD_ENVIF_SET_QA_MODE:
           handle_setQAMode(msg);
           break;
        case CMD_ENVIF_GET_QA_MODE:
           handle_getQAMode(msg);
           break;
        case CMD_ENVIF_SET_QA_RETEST_COUNT:
           handle_setQARetestCount(msg);
           break;
        case CMD_ENVIF_GET_QA_RETEST_COUNT:
           handle_getQARetestCount(msg);
           break;	   
        case CMD_ENVIF_SET_SAMPLING_ENABLE:
           handle_setSamplingEnable(msg);
           break;  
        case CMD_ENVIF_SET_SAMPLING_ENABLE_PER_TEST:
           handle_setSamplingEnablePerTest(msg);
           break;	   
        case CMD_ENVIF_GET_SAMPLING_ENABLE:
          handle_getSamplingEnable(msg);
           break; 	
         case CMD_ENVIF_GET_SAMPLING_ENABLE_PER_TEST:
          handle_getSamplingEnablePerTest(msg);
           break;   	  
        case CMD_ENVIF_GET_SAMPLING_START_AFTER:
           handle_getSamplingStartAfter(msg);
           break;   
        case CMD_ENVIF_GET_SAMPLING_INTERVAL:
           handle_getSamplingInterval(msg);
           break;   	   	   	    
        case CMD_ENVIF_SET_SKIPPING_ENABLE:
           handle_setSkippingEnable(msg);
           break;
	case CMD_ENVIF_GET_SKIPPING:
	   handle_getSkipping(msg);
	   break;
        case CMD_ENVIF_GET_SKIPPING_ENABLE:
	   handle_getSkippingEnable(msg);
           break;  
        case CMD_ENVIF_SET_SKIPPING:
           handle_setSkipping(msg);
           break;   
        case CMD_ENVIF_GET_TEST_NUMBERS:
           handle_getTestNumbers(msg);
           break;   
        case CMD_ENVIF_GET_PROTECTED_PROGRAM:
	   handle_getProtectedProgram(msg);
           break;  
	   
   case CMD_ENVIF_ENVDEBUG_OPTION:
      handle_envdebug_option( msg );
      break;

	default :
	    return 1;
	}
    
    return 0;
    }



//-h- void handle_pause(IPC_MSG &msg)
//   This function handles the PAUSE command.
//   This will put the tester in the PAUSE state, which prohibits
//   most of the tester's processing activities like test, retest etc.
//   Note: Before calling this routine, the client must make sure that
//         the tester is not already in PAUSE state.
void handle_pause(IPC_MSG& msg)
{
    STS sts;
    BOOL bool_result = FALSE;

    // Calling the eal library method to perform the actual work
    EAL_pause(sts);
    if (!sts.ok())
        bool_result = TRUE;
    
    //reply to the socket communication
    sts.clear();
    msg.reply(STS_OK,sts);
    if (!sts.ok())
	fprintf(stderr, "Error replying to PAUSE command:%s\n",sts.msg());

    //send the result of the test
    sts.clear();
    msg.write(bool_result,sts);
    if(!sts.ok())
	fprintf(stderr, "Error writing the result of PAUSE command: %s\n",sts.msg());

    msg.close_write(sts);
}


//-h- void handle_resume(IPC_MSG &msg)
//   This function removes the tester's PAUSE state.
//   Note: Before calling this routine, the client must make sure that
//         the tester is in PAUSE state.
void handle_resume(IPC_MSG& msg)
{
    STS sts;
    BOOL bool_result = FALSE;

    // Calling the eal library method to perform the actual work
    EAL_resume(sts);
    if (!sts.ok())
        bool_result = TRUE;
    
    //reply to the socket communication
    sts.clear();
    msg.reply(STS_OK,sts);
    if (!sts.ok())
	fprintf(stderr, "Error replying to RESUME command:%s\n",sts.msg());

    //send the result of the test
    sts.clear();
    msg.write(bool_result,sts);
    if(!sts.ok())
	fprintf(stderr, "Error writing the result of RESUME command: %s\n",sts.msg());

    msg.close_write(sts);
}


//-h- void handle_is_exec_paused(IPC_MSG &msg)
//   This function checks the current status of the tester's pause state.
//
void handle_is_exec_paused(IPC_MSG& msg)
{
    STS sts;
    BOOL bool_result = FALSE;

    // Calling the eal library method to perform the actual work
    EAL_check_pause(bool_result, sts);
    if (!sts.ok())
        fprintf(stderr, "Error calling EAL_check_pause():%s\n", sts.msg());
    
    //reply to the socket communication
    sts.clear();
    msg.reply(STS_OK,sts);
    if (!sts.ok())
	fprintf(stderr, "Error replying to IS_EXEC_PAUSED command:%s\n",sts.msg());

    //send the result
    sts.clear();
    msg.write(bool_result,sts);
    if(!sts.ok())
	fprintf(stderr, "Error writing the result of IS_EXEC_PAUSED command: %s\n",sts.msg());

    msg.close_write(sts);
}
