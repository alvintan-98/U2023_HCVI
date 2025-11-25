// *********************************************************************************
// *  Confidential and Proprietary.  Copyright (C) 1998 by LTX, San Jose, CA.      *
// *  Unpublished - All Rights Reserved Under Copyright Laws Of The United States. *
// *                        All Rights Reserved.                                   *
// *                                                                               *
// *  LTX reserves all rights, title and interest with respect to copying,         *
// *  modification or the distribution of such software programs and associated    *
// *  documentation.                                                               *
// *                                                                               *
// *  Module:   enVaccessLib.hxx                                                   *
// *                                                                               *
// *  Created:  01/08/98 for enVision OS                                           *
// *                                                                               *
// *  Purpose:  This file contains the enVision Access Library prototypes.         *
// *                                                                               *
// *  History:  Rev   Date      Intls  Comments                                    *
// *            ----  --------  -----  ------------------------------------------- *
// *            R6.0  01/08/98  CEA    LTXtr14394 - Create an API with Operator    *
// *                                   Tool functionality to work with enVision    *
// *                                   and to support devolopment of enVision++ OS.*
// *                                                                               *
// *            R10   04/03/98  CEA    LTXsj20300 - Moved to R10.0.X baseline      *
// *                                   for EVX development.                        *
// *                                                                               *
// *            R10   04/09/98  CEA    Added "const char *" as arguement to        *
// *                                   int EAL_get_num_current_EIM_methods( ).     *
// *                                   Added "const char *" as arguement to        *
// *                                   EAL_get_EIM_selected( int number ).         *
// *                                                                               *
// *            R10   07/11/98  CEA    Added extern struct EV_LOTSTATUS LotStatus  *
// *                                   for EAL_convert_setlot_test_status()and     *
// *                                   EAL_convert_setlot_burn_status().           *
// *********************************************************************************

#ifndef ENVACCESSLIB_HXX
#define ENVACCESSLIB_HXX


#include <optional>
#include <string_view>
#include <strings.h>
#include <sys/types.h>
#include <ev_motif_common.hxx>
#include <central_msg.hxx>

#define CHECK_PROCESS 0
#define PROCESS_IS_TOAST -1
#define MAX_EV_OBJECTS 32000

extern char *tr_program_name;
extern int PowerTool_pid_server;
extern int PowerTool_pid_daemon;
extern struct EV_LOTSTATUS LotStatus;

extern struct EV_LOTSTATUS LotStatus;

void EAL_test_cases();

void EAL_EIM_test_case();

const char* ev_GetLibraryRevision(); // not in any header files 4-23-94 VG

// =================================================================================
// =                                                                               =
// =                            Help Menu Operations                               =
// =                                                                               =
// =================================================================================

void EAL_get_version(char *, char *);

// =================================================================================
// =                                                                               =
// =                            enVif Prototypes                                   =
// =                                                                               =
// =================================================================================

// Called from enVaccessLib_File.cxx to perform load
void envif_load_tp( char* the_filename, int autocompile = 0, int auto_bins = 0, int extref = 0 );

void envif_save_tp(char *);              // Called from enVaccessLib_File.cxx to perform save

                                         // Called from enVaccessLib_Test.cxx to execute test routine
std::optional<std::string_view> envif_do_test( EV_MsgHeader, bool instanceExecution, evo_flow_entry_point entry=EVOF_NOT_ENTRY_POINT);

void envif_do_retest( EV_MsgHeader, bool instanceExecution);    // Called from enVaccessLib_Test.cxx to execute retest routine

void envif_do_reset( EV_MsgHeader);     // Called from enVaccessLib_Test.cxx to execute reset routine

// load un.so and .unl files in the default search paths for the new test program
void envifLoadSearchPaths();

//****************************************************************************************
//*                           enVision++ (EVX) prototypes                                *
//****************************************************************************************

/// Edit Menu : Function Keys :

//         int EAL_GetNumFunctionKeys();
//         const char* EAL_GetFunctionKeyString ( int row, int col );
//         void EAL_SetFunctionKeyString ( int row, int col, const char * );
//         void EAL_ResetAllFunctionKeys();

/// Setup menu : active panels ?

//        void ProductionPanel();
//        void DiagnosticPanel();
          void kill_engineer_mode_tools();

/// Setup menu : Datalog 
      
//        int EAL_GetDatalogDisplayMode(); 
//        void EAL_SetDatalogDisplayMode( int displayMode ); 

/// Setup menu : Mode Variables ( aka Test Options ? )

        int EAL_GetNumModeVariables();
        int EAL_GetModeVariableDisplayMode(); 
        void EAL_SetModeVariableDisplayMode( int displayMode ); 
        const char* EAL_GetModeVariable( int row, int col, int displayMode );
        void EAL_SetModeVariable ( int row, int col, const char * );
        void EAL_ResetAllModeVariables ();

/// Setup menu : Output 

        int EAL_GetNumOutputRows();
        int EAL_GetNumOutputColumns();
        const char* EAL_GetOutput ( int row, int col  );
        void EAL_SetOutput ( int row, int col, const char * );

/// Setup menu : Summary

        EVX_LOT_TYPE_SUMMARY EAL_getLotTypeSummary( void );
        void EVAL_setLotTypeSummary( EVX_LOT_TYPE_SUMMARY the_type );
  
/// Setup menu : TestID 

        const char * EAL_GetCurrentTestID();
        void EAL_SetCurrentTestID( const char *);
        const char * EAL_GetTestIDFormat();
        void EAL_SetTestIDFormat( const char *);
        const char * EAL_GetNextTestID();
        void EAL_SetNextTestID( const char *);
        const char * EAL_GetTestIDConcat();
        void EAL_SetTestIDConcat( const char *);
        const char * EAL_GetTestIDComboMode();
        void EAL_SetTestIDComboMode( const char *);
#endif
