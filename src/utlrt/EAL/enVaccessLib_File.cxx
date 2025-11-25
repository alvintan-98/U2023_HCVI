// *********************************************************************************
// *  Confidential and Proprietary.  Copyright (C) 1998 by LTX, San Jose, CA.      *
// *  Unpublished - All Rights Reserved Under Copyright Laws Of The United States. *
// *                        All Rights Reserved.                                   *
// *                                                                               *
// *  LTX reserves all rights, title and interest with respect to copying,         *
// *  modification or the distribution of such software programs and associated    *
// *  documentation.                                                               *
// *                                                                               *
// *  Module:   enVaccessLib.cxx                                                   *
// *                                                                               *
// *  Created:  01/08/98 for enVision OS                                           *
// *                                                                               *
// *  Purpose:  This file contains the enVision Access Library API.                *
// *                                                                               *
// *  History:  Rev   Date      Intls  Comments                                    *
// *            ----  --------  -----  ------------------------------------------- *
// *            R6.0  01/08/98  CEA    LTXtr14394 - Create an API with Operator    *
// *                                   Tool functionality to work with enVision    *
// *                                   and to support devolopment of enVision++ OS.*
// *                                                                               *
// *            R6.0  03/29/98  CEA    Added EAL_save_as_filename(char, char, int) *
// *                                                                               *
// *            R10   04/03/98  CEA    LTXsj20300 - Moved to R10.0.X baseline for  *
// *                                   EVX development.  Added "static" to         *
// *                                   EAL_evaluate_filename()                     *
// *                                   EAL_get_dir_path()                          *
// *                                   EAL_evaluate_filename_suffix()              *
// *                                   relocate_external_refs ()                   *
// *                                                                               *
// *            R10   04/14/98  CEA    Modified:                                   *
// *                                   EAL_load_filename()                         *
// *                                   EAL_save_filename()                         *
// *                                   EAL_overlay_filename()                      *
// *                                   See respective comment blocks.              *
// *                                   Removed EAL_get_dir_path().                 *
// *                                                                               *
// *            R10   04/15/98  CEA    Modified:                                   *
// *                                   EAL_release_resources()                     *
// *                                   See respective comment block.               *
// *********************************************************************************

#include <unistd.h>
#include <signal.h>
#include <enVaccessLib.hxx>
#include <mtplib/enVaccessLib_Client.hxx>
#include "include/wnid.hxx"
#include "include/ev_signal.hxx"
#include "include/GhostExec.hxx"
#include <stdlib.h>
#include <errno.h>


//These functions are declared static so the prototypes are declared here, not in enVaccessLib.hxx
static const char *EAL_evaluate_filename(const char *);



// =================================================================================
// =                                                                               =
// =                                     Help                                      =
// =                                                                               =
// =================================================================================

// *********************************************************************************
// *  Function:    void EAL_get_version(char *, char *)                            *
// *                                                                               *
// *  Created:     01/08/98 for enVision++ OS by Clifford Audinet                  *
// *                                                                               *
// *  Purpose:     This function gets the version of the current release.          *
// *                                                                               *
// *  Arguements:  Pointers to incoming version text and program name.             *
// *                                                                               *
// *  Returns:     void                                                            *
// *                                                                               *
// *  History:     Rev   Date      Intls  Comments                                 *
// *               ----  --------  -----  ---------------------------------------- *
// *               R6.0  01/08/98  CEA    Created.                                 *
// *********************************************************************************



// =================================================================================
// =                                                                               =
// =                           Load/Save/SaveAs/Overlay                            =
// =                                                                               =
// =================================================================================

// *********************************************************************************
// *  Function:    char *EAL_evaluate_filename_suffix(char *, char *, int)         *
// *                                                                               *
// *  Created:     01/16/98 for enVision++ OS by Clifford Audinet                  *
// *                                                                               *
// *  Purpose:     This function checks for the suffix of the filename to determine*
// *               the type of file (.eva or .evc), and whether or not to translate*
// *               from EVA to EVC or EVC to EVA.                                  *
// *                                                                               *
// *  Arguements:  Pointers to the filename to be evaluated and the copy mode.  An *
// *               integer for the translator status ( EVA or EVC ).               *
// *                                                                               *
// *  Returns:     Pointer to the evaluated filename.                              *
// *                                                                               *
// *  History:     Rev   Date      Intls  Comments                                 *
// *               ----  --------  -----  ---------------------------------------- *
// *               R6.0  01/16/98  CEA    Created.                                 *
// *                                                                               *
// *               R6.0  03/29/98  CEA    Changed interface.  Added integer for    *
// *                                      translator status ( EVA or EVC ).        *
// *                                                                               *
// *               R10   04/03/98  CEA    LTXsj20300 - Moved to R10.0.X baseline   *
// *                                      for EVX development.  Added "static"     *
// *                                      keyword.  Used by saveas function.       *
// *********************************************************************************

#ifdef FRED
static char *EAL_evaluate_filename_suffix(char *filename_to_evaluate, char *copy_mode, int translator)
{
  char *dot_ptr = NULL;
  const char *evc_str = ".evc";
  const char *eva_str = ".eva";
  char *slash_ptr = NULL;

  static char new_filename[PATH_MAX];
  
  int filename_length = 0;
  
  for(int index = 0; index < PATH_MAX; index++)
    new_filename[index] = '\0';

  if(filename_to_evaluate != NULL)
    EAL_evaluate_filename(filename_to_evaluate);

  filename_length = strlen(filename_to_evaluate);

 if ( translator == /*OT_SAVE_EVA*/ 1 ) // if ( button_set )// Added 03/26/98
    {
	EV_CURTP->ResetChangeFlags(EVG_SAVE_TO_CACHE); // Reset flag to indicate save to EVA mode.(Ascii)
        TR_DEBUG0(OPERATOR_TOOL,BIT_2,0,"ev_save_file_cb(), EVA button is set..." );
    }
    else if ( translator == /* OT_SAVE_EVC */ 2  )// if ( button_set )
    {
	EV_CURTP->SetChangeFlags(EVG_SAVE_TO_CACHE); // Set flag to indicate save to EVC mode.(Cache)
        TR_DEBUG0(OPERATOR_TOOL,BIT_2,0,"ev_save_file_cb(), EVC button is set..." );
    }
    else  /// Do the translator thing 2-5-96 VG
    {
        TR_DEBUG1(OPERATOR_TOOL,BIT_2,0,"ev_save_file_cb(), A translator %d is set ...", translator );
        return NULL; // get out of this function, we dont need to process eva or evc files.
    }

 if (!EV_CURTP->TestChangeFlags(EVG_SAVE_TO_CACHE))	// check for evc flag set
    {                                                   // Were in ASCII ( eva ) mode now....
      if( strcmp( copy_mode, "-s" ) == 0 )
	relocate_external_refs ();
    }

  TR_DEBUG1(OPERATOR_TOOL,BIT_2,0,"ot:Enter EAL_evaluate_filename_suffix(filename_to_evaluate=%s)", filename_to_evaluate ? filename_to_evaluate : "NULL");

  if( slash_ptr = strrchr( filename_to_evaluate, '/')) // has an "/" in it, its a pathname
  {
     dot_ptr = strrchr ( filename_to_evaluate, '.' );
     if (dot_ptr)
     {
        if ( dot_ptr < slash_ptr ) // check to see if the dot is BEFORE the slash ( hence the basename has no suffix )
        {
           TR_DEBUG2(OPERATOR_TOOL,BIT_2,0, "ev_save_file_cb(%s), copy_mode = %s, path detected, dot is less than slash, assume base name has no suffix, adding .eva", filename_to_evaluate, copy_mode );
           sprintf(new_filename,"%s %s.eva", EV_NS(copy_mode), EV_NS(filename_to_evaluate)); 
        }

        else
        {
             TR_DEBUG4(OPERATOR_TOOL,BIT_2,0,"ev_save_file_cb(%s), copy_mode = %s, path detected, slash is %s, dot is %s, no processing needed", filename_to_evaluate, copy_mode, slash_ptr, dot_ptr );
        // Check to see if the file extension is correct if not correct then append the correct
        // extension on the file.
         
        if (strcmp(dot_ptr,eva_str) == 0)
          // The extension is correct and does not need to be appended 
         sprintf(new_filename,"%s %s", EV_NS(copy_mode), EV_NS(filename_to_evaluate));
        else 
           // The file extension is incorrect and needs to be appended.
           sprintf(new_filename,"%s %s.eva", EV_NS(copy_mode), EV_NS(filename_to_evaluate));
        }
     }

     else
     {
        TR_DEBUG3(OPERATOR_TOOL,BIT_2,0,"ev_save_file_cb(%s), copy_mode = %s, path detected, slash is %s, dot is NULL, adding .eva", filename_to_evaluate, copy_mode, slash_ptr );
        sprintf(new_filename,"%s %s.eva", EV_NS(copy_mode), EV_NS(filename_to_evaluate)); 
     }
  }

  else  // its a simple name, relative to the startup directory (?)
  {
     if ( strrchr ( filename_to_evaluate, '.' ) == NULL ) // has no suffix, add .eva to it
     {
        TR_DEBUG2(OPERATOR_TOOL,BIT_2,0,"ev_save_file_cb(%s), copy_mode = %s, simple file detected, no suffix, adding .eva", filename_to_evaluate, copy_mode );
        sprintf(new_filename,"%s %s.eva", EV_NS(copy_mode), EV_NS(filename_to_evaluate));
     }

     else // already has a suffix, dont need to add one.
     {
        TR_DEBUG2(OPERATOR_TOOL,BIT_2,0,"ev_save_file_cb(%s), copy_mode = %s, simple file detected, has suffix", filename_to_evaluate, copy_mode );
        // Check to see if the file extension is correct if not correct then append the correct
        // extension on the file.
         
        if (strcmp(dot_ptr,eva_str) == 0)
          // The extension is correct and does not need to be appended 
         sprintf(new_filename,"%s %s", EV_NS(copy_mode), EV_NS(filename_to_evaluate));
        else 
           // The file extension is incorrect and needs to be appended.
           sprintf(new_filename,"%s %s.evc", EV_NS(copy_mode), EV_NS(filename_to_evaluate));
     }
  }

  if (((filename_length > 4) && (strcmp(&filename_to_evaluate[filename_length-4],evc_str) != 0)) || (strlen(filename_to_evaluate) <= 4)  )
  {
     sprintf(new_filename, "-s %s.evc", EV_NS(filename_to_evaluate)); 
  }
  else 
  {
     sprintf(new_filename, "-s %s", EV_NS(filename_to_evaluate)); 
  }

  return new_filename;

  // TR_DEBUG0(OPERATOR_TOOL,BIT_2,0,"ot: Exiting EAL_evaluate_filename_suffix()");  //this code is unreachable
}



static void relocate_external_refs () // 5-12-94 VG...static
{
   TR_DEBUG0(OPERATOR_TOOL,BIT_2,0,"relocate_external_refs() enter");

   BaseSymbol *obj_list[MAX_EV_OBJECTS];
   ExternalFinderAgent james;
   PerformRelocate bond;   
   int num, objects;
    
   // steal objectmanagertool code, we'll give it back later 5-12-94 VG
   for ( num = 0; num<MAX_EV_OBJECTS; num++ ) obj_list[num] = NULL;  // zip list 7-29-93 VG
   objects = EV_GetObjectPtrList( obj_list, MAX_EV_OBJECTS, EV_NOTHING,  NULL, (boolean)FALSE );
   TR_DEBUG1(OPERATOR_TOOL,BIT_2,0,"relocate_external_refs() found %d objects", objects );
   for ( num = 0; num<objects; num++ ) 
   {
      if ( james.MarkObject ( (BaseSymbol *)obj_list[num] ) )
      {
         bond.DoIt ( (BaseSymbol *)obj_list[num], ".", ".", NULL );
         TR_DEBUG2(OPERATOR_TOOL,BIT_2,0,"relocate_external_refs() matched %d %s, modifying",
            num, obj_list[num]->GetFullName() );
      }
   }
   TR_DEBUG0(OPERATOR_TOOL,BIT_2,0,"relocate_external_refs() enter");
}
#endif // FRED


// *********************************************************************************
// *  Function:    char *EAL_evaluate_filename(char *)                             *
// *                                                                               *
// *  Created:     01/12/98 for enVision++ OS by Clifford Audinet                  *
// *                                                                               *
// *  Purpose:     This function passes the filename for evaluation/expansion and  *
// *               returns the new filename for loading or saving.                 *
// *                                                                               *
// *  Arguements:  Pointer to incoming file.                                       *
// *                                                                               *
// *  Returns:     Pointer to new filename.                                        *
// *                                                                               *
// *  History:     Rev   Date      Intls  Comments                                 *
// *               ----  --------  -----  ---------------------------------------- *
// *               R6.0  01/12/98  CEA    Created.                                 *
// *                                                                               *
// *               R10   04/03/98  CEA    LTXsj20300 - Moved to R10.0.X baseline   *
// *                                      for EVX development.  Added "static"     *
// *                                      keyword.  Used by load/save functions.   *
// *********************************************************************************

static const char *EAL_evaluate_filename(const char *filename_to_evaluate)
{
  TR_DEBUG1(OPERATOR_TOOL,BIT_2,0,"ot: Enter EAL_evaluate_filename().  Current string: %s.", filename_to_evaluate);

  const char *new_filename = NULL;

  if(evm_need_to_evaluate(filename_to_evaluate))
     new_filename = ( const char* )evm_evaluate(filename_to_evaluate);
  else
    new_filename = filename_to_evaluate;

  return new_filename;

//  TR_DEBUG1(OPERATOR_TOOL,BIT_2,0,"ot: Exiting EAL_evaluate_filename().  Current string: %s.", new_filename); //this code is unreachable
}



// *********************************************************************************
// *  Function:    void EAL_load_filename(char *)                                  *
// *                                                                               *
// *  Created:     01/13/98 for enVision++ OS by Clifford Audinet                  *
// *                                                                               *
// *  Purpose:     This function passes the evaluated/expanded filename to         *
// *               envif_load_tp for loading.                                      *
// *                                                                               *
// *  Arguements:  Pointer to incoming file.                                       *
// *                                                                               *
// *  Returns:     void.                                                           *
// *                                                                               *
// *  History:     Rev   Date      Intls  Comments                                 *
// *               ----  --------  -----  ---------------------------------------- *
// *               R6.0  01/13/98  CEA    Created.                                 *
// *                                                                               *
// *               R10   04/03/98  CEA    LTXsj20300 - Moved to R10.0.X baseline   *
// *                                      for EVX development.                     *
// *                                                                               *
// *               R10   04/14/98  CEA    Removed semaphore, replaced              *
// *                                      EV_CentralCommand() with envif_load_tp().*
// *********************************************************************************

void EAL_load_filename( char* file_to_load, int autocompile )
{
  const int auto_bins = 1;  // Auto_bins is only on overlays but defaults to on
  const int extref = 0;
 
  TR_DEBUG1(OPERATOR_TOOL,BIT_2,0,"ot: Enter EAL_load_filename(). Loading file %s.", file_to_load );

  static char command_arg[PATH_MAX];

  memset(command_arg,0,sizeof(command_arg));

  if(file_to_load != NULL)
  {
    EAL_evaluate_filename(file_to_load);
  }

  sprintf(command_arg,"-i %s", EV_NS(file_to_load));

  TR_DEBUG1(OPERATOR_TOOL,BIT_2,0,"ot: EAL_load_filename() sending %s to enVif", command_arg );

  envif_load_tp( command_arg, autocompile, auto_bins, extref );

  TR_DEBUG0(OPERATOR_TOOL,BIT_2,0,"ot: Exiting EAL_load_filename()");
}


// *********************************************************************************
// *  Function:    void EAL_save_filename(char *, int)                             *
// *                                                                               *
// *  Created:     01/15/98 for enVision++ OS by Clifford Audinet                  *
// *                                                                               *
// *  Purpose:     This function passes the filename to envif_save_tp for          *
// *               saving.  If only the filename is passed in, EAL_save_filename   *
// *               automatically makes a backup copy.  If zero is passed in after  *
// *               the filename, then no backup copy is made.                      *
// *               Example:  EAL_save_filename(your_file) - backup is made.        *
// *                         EAL_save_filename(your_file, 0) - no backup is made.  *
// *                                                                               *
// *  Arguements:  Pointer to incoming file, int defining backup state.            *
// *                                                                               *
// *  Returns:     void.                                                           *
// *                                                                               *
// *  History:     Rev   Date      Intls  Comments                                 *
// *               ----  --------  -----  ---------------------------------------- *
// *               R6.0  01/15/98  CEA    Created.                                 *
// *                                                                               *
// *               R10   04/03/98  CEA    LTXsj20300 - Moved to R10.0.X baseline   *
// *                                      for EVX development.                     *
// *                                                                               *
// *               R10   04/14/98  CEA    Removed semaphore, replaced              *
// *                                      EV_CentralCommand() with envif_save_tp().*
// *********************************************************************************

void EAL_save_filename(char *file_to_save, int )//default_to_backup)
{
  //  SharedMemory::lock shmLock;

  TR_DEBUG1(OPERATOR_TOOL,BIT_2,0,"ot: Enter EAL_save_filename(). Loading file %s.", file_to_save );

#if defined(NEVER)
  if(default_to_backup == 1)
  {
    char backup_filename[PATH_MAX];
    memset(backup_filename, 0, sizeof(backup_filename));
    sprintf(backup_filename, "%s.bak", EV_NS(file_to_save));

    TR_DEBUG1(OPERATOR_TOOL,BIT_2,0,"EAL_save_filename() making backup: %s", backup_filename);

    rename(file_to_save, backup_filename);
  }
#endif
  char save_filename[PATH_MAX];
  memset(save_filename, 0, sizeof(save_filename));
  sprintf(save_filename,"-s %s", EV_NS(file_to_save));

  TR_DEBUG1(OPERATOR_TOOL,BIT_2,0,"EAL_save_filename() sending %s to enVif", save_filename);

  envif_save_tp( save_filename );

  TR_DEBUG0(OPERATOR_TOOL,BIT_2,0,"ot: Exiting EAL_save_filename()");
}



// *********************************************************************************
// *  Function:    void EAL_save_as_filename                                       *
// *                    (char *, char, int default_translator_to_EVA = 1)          *
// *                                                                               *
// *  Created:     03/29/98 for enVision++ OS by Clifford Audinet                  *
// *                                                                               *
// *  Purpose:     This function passes the filename to envif_save_tp for          *
// *               saving.  It does this by calling EAL_evaluate_filename_suffix   *
// *               and EAL_save_filename.                                          *
// *                                                                               *
// *  Arguements:  Pointer to incoming file, pointer for copy mode, an integer for *
// *               the translator option ( EVA or EVC ).                           *
// *                                                                               *
// *  Returns:     void.                                                           *
// *                                                                               *
// *  History:     Rev   Date      Intls  Comments                                 *
// *               ----  --------  -----  ---------------------------------------- *
// *               R6.0  03/29/98  CEA    Created.                                 *
// *                                                                               *
// *               R10   04/03/98  CEA    LTXsj20300 - Moved to R10.0.X baseline   *
// *                                      for EVX development.                     *
// *********************************************************************************

#ifdef FRED
void EAL_save_as_filename(char *filename_to_evaluate, char *copy_mode, int translator)
{
  TR_DEBUG3(OPERATOR_TOOL,BIT_2,0,"ot: Enter EAL_save_as_filename(). Saving file %s, copy mode is: %s, translator is: %d.", filename_to_evaluate, copy_mode, translator );

  TR_DEBUG1(OPERATOR_TOOL,BIT_2,0,"ot: Enter EAL_save_as_filename(). Saving file %s.", filename_to_evaluate );

  EAL_save_filename( EAL_evaluate_filename_suffix(filename_to_evaluate, copy_mode, translator ));
}
#endif // FRED



// *********************************************************************************
// *  Function:    void EAL_overlay_filename(char *)                               *
// *                                                                               *
// *  Created:     01/19/98 for enVision++ OS by Clifford Audinet                  *
// *                                                                               *
// *  Purpose:     This function passes the evaluated/expanded filename to         *
// *               envif_load_tp for overlay (loading).                            *
// *                                                                               *
// *  Arguements:  Pointer to incoming file.                                       *
// *                                                                               *
// *  Returns:     void.                                                           *
// *                                                                               *
// *  History:     Rev   Date      Intls  Comments                                 *
// *               ----  --------  -----  ---------------------------------------- *
// *               R6.0  01/19/98  CEA    Created.                                 *
// *                                                                               *
// *               R10   04/03/98  CEA    LTXsj20300 - Moved to R10.0.X baseline   *
// *                                      for EVX development.                     *
// *                                                                               *
// *               R10   04/14/98  CEA    Removed semaphore, replaced              *
// *                                      EV_CentralCommand() with envif_load_tp().*
// *********************************************************************************

void EAL_overlay_filename( char* file_to_overlay, int autocompile, int auto_bins, int extref )
{
  TR_DEBUG1(OPERATOR_TOOL,BIT_2,0,"ot: Enter EAL_overlay_filename(). Loading file %s for overlay.", file_to_overlay );

  char command_arg[PATH_MAX];

  memset(command_arg,0,PATH_MAX);

  if(file_to_overlay != NULL)
  {
    EAL_evaluate_filename(file_to_overlay);
  }

  sprintf(command_arg,"-o %s", EV_NS(file_to_overlay));  // Difference from EAL_load_filename is -o option. 1-19-98 CEA

  TR_DEBUG1(OPERATOR_TOOL,BIT_2,0,"ot: EAL_overlay_filename() sending %s to enVif.", command_arg );

  envif_load_tp( command_arg, autocompile, auto_bins, extref );

  TR_DEBUG0(OPERATOR_TOOL,BIT_2,0,"ot: Exiting EAL_overlay_filename()");
}


// =================================================================================
// =                                                                               =
// =                                   Exit                                        =
// =                                                                               =
// =================================================================================

// *********************************************************************************
// *  Function:    void EAL_delete_release_cache_file(char *)                      *
// *                                                                               *
// *  Created:     01/21/98 for enVision++ OS by Clifford Audinet                  *
// *                                                                               *
// *  Purpose:     This function passes the filename name of a temporary cache file*
// *               to be deleted(?).                                               *
// *                                                                               *
// *  Arguements:  Pointer to incoming temporary file.                             *
// *                                                                               *
// *  Returns:     void.                                                           *
// *                                                                               *
// *  History:     Rev   Date      Intls  Comments                                 *
// *               ----  --------  -----  ---------------------------------------- *
// *               R6.0  01/21/98  CEA    Created.                                 *
// *                                                                               *
// *               R10   04/03/98  CEA    LTXsj20300 - Moved to R10.0.X baseline   *
// *                                      for EVX development.                     *
// *********************************************************************************
void EAL_delete_release_cache_file(char *filename)
{
  // (EV_ReleaseCacheName[0] != '\0') Do we still need???
    {
	TR_DEBUG1(OPERATOR_TOOL,BIT_24,0,"ot: Enter EAL_release_cache_file(). Releaseing cache file %s.", filename );

        char buffer[PATH_MAX];

        sprintf(buffer, "rm -f %s", EV_NS(filename));

        boolean rval = system( buffer ) == 0 ; // run command
        
        if (!rval)
        {
            TR_DEBUG1(OPERATOR_TOOL, BIT_24, 0, "EAL_release_cache_file() failed, returned %d",
                      rval );
        }
    }

    TR_DEBUG0(OPERATOR_TOOL,BIT_24,0,"ot: Exiting EAL_release_cache_file()");

}



// *********************************************************************************
// *  Function:    void EAL_terminate_processes(pid_t, pid_t)                      *
// *                                                                               *
// *  Created:     01/23/98 for enVision++ OS by Clifford Audinet                  *
// *                                                                               *
// *  Purpose:     This function closes all enVision processes and objects except  *
// *               the powerTool processes.  It uses the pid of the powerTool      *
// *               server and daemon to determine which version of                 *
// *               EAL_terminate_power_processes() to call.                        *
// *                                                                               *
// *  Arguements:  Two instances of pid_t of which one is the powerTool server pid *
// *               and the other is the powerTool daemon pid.                      *
// *                                                                               *
// *  Returns:     void.                                                           *
// *                                                                               *
// *  History:     Rev   Date      Intls  Comments                                 *
// *               ----  --------  -----  ---------------------------------------- *
// *               R6.0  01/23/98  CEA    Created.                                 *
// *                                                                               *
// *               R10   04/03/98  CEA    LTXsj20300 - Moved to R10.0.X baseline   *
// *                                      for EVX development.                     *
// *********************************************************************************

void EAL_terminate_processes(pid_t powerTool_server_pid, pid_t powerTool_daemon_pid)
{
  TR_DEBUG0(OPERATOR_TOOL,BIT_24,0,"ot: Enter EAL_terminate_processes()");

  FILE *file_ptr = NULL;
  char buffer[PATH_MAX];
  char filename[PATH_MAX];
  int process_id = 0;
  int count = 0;
  int counter = 0;
  int kill_counter = 0;

 unlink("/tmp/ev_panel_tcid");

    {
        SharedMemory::lock shmLock;
        ControlNotify(EV_DISCONNECT);
        TR_DEBUG0(OPERATOR_TOOL, BIT_24, 0, "EAL_terminate_processes() done with ControlNotify(EV_DISCONNECT)" );
    }
    //    have to tell all the ghost to delete their test programs
    {
        count = EV_NumOfTestProgs();
        TR_DEBUG1(OPERATOR_TOOL, BIT_24, 0, "Total of %d test programs to delete!", count);
        while(count-- > 0)
        {
            if (EV_GetTestProgPtr(count) != NULL)
            {
                TR_DEBUG1(OPERATOR_TOOL, BIT_24, 0, "telling %d to delete!", count);
                {
                    SharedMemory::lock shmLock;
                    TR_SwitchTestProgram(count);  // switch to that test program
                }
                EV_Command(EXEC_DELETE_TPO); // delete the test program object
                sleep(2);                       // wait for the Ghost to get the message
                TR_DEBUG1(OPERATOR_TOOL, BIT_24, 0, "Deleted %d!", count);
            }
        }
    }

    sprintf(buffer,"%s.%d", EV_NS(tr_sp->PidFileName), tr_sp->tcid );
    file_ptr = fopen(buffer,"r");
    if (file_ptr != NULL)
      {
	while (fscanf(file_ptr,"%d %4095s",&process_id,filename) != EOF)
	  {
	    if (strcmp( filename, tr_program_name) != 0 )
	      {
		/* MMC 3/2/94 - ingnore signal for sending process if process_id=0.  cast pid_t. */
#ifdef mmcsysv
		if ( process_id <= 0 )
		  signal(SIGINT, SIG_IGN);
		kill((pid_t)process_id,SIGINT);
#else
		if ( kill ( process_id, CHECK_PROCESS ) == PROCESS_IS_TOAST ) //Check to see if the process still exists
		  {
		    TR_DEBUG3(OPERATOR_TOOL, BIT_24, 0, "EAL_terminate_processes() Process %d is %s(%d), process is GONE ", 
			      counter, filename, process_id );
		  }
		else
		  {
		    TR_DEBUG3(OPERATOR_TOOL, BIT_24, 0, "EAL_terminate_processes() Process %d is %s(%d), sending SIGINT", 
			      counter, filename, process_id  );
		    kill(process_id,SIGINT);
		    
		    // give it a chance to die before continuing....
		    
		    while ( kill ( process_id, CHECK_PROCESS ) != PROCESS_IS_TOAST )
		      {
			TR_DEBUG4(OPERATOR_TOOL, BIT_24, 0, "EAL_terminate_processes() %s(%d) count %d - %d", 
				  filename, process_id, counter,  kill_counter  );
			if ( kill_counter > 5 ) //its not dying quickly....
			  {
			    sleep(1);// Let the tool have a chance to get the semaphore and die a dignified death.
			  }
			kill_counter++;
			if ( kill_counter > 10 ) break; // weve had enough, this thing aint dying
		      }
		  }
#endif
		/* MMC */
	      }
	    counter++;// how many programs had been spawned in the session.
	  }
	fclose(file_ptr); 
      }
    else
      fprintf(stderr,"%s: Can't open %s, Error: %s.\n", EV_NS(tr_program_name),EV_NS(buffer), strerror(errno));
    
    // Call EAL_terminate_power_processes() here.  1-27-98 CEA
    TR_DEBUG0(OPERATOR_TOOL, BIT_24, 0, "Calling EAL_terminate_power_processes()...Default - SIGQUIT");
    
    EAL_terminate_power_processes(powerTool_server_pid, powerTool_daemon_pid);
    
    // Do we need to cast to pid_t???
    if((kill(powerTool_server_pid, CHECK_PROCESS) != PROCESS_IS_TOAST) || (kill(powerTool_daemon_pid, CHECK_PROCESS) != PROCESS_IS_TOAST))
      {
	TR_DEBUG0(OPERATOR_TOOL, BIT_24, 0, "Gee, I quess we're not dead yet!  Time to bring in reinforcements!");
	TR_DEBUG0(OPERATOR_TOOL, BIT_24, 0, "Calling EAL_terminate_power_processes(0)...SIGKILL");
	
	EAL_terminate_power_processes(powerTool_server_pid, powerTool_daemon_pid, 0);
	
	TR_DEBUG0(OPERATOR_TOOL, BIT_24, 0, "Done with EAL_terminate_power_processes(0)...SIGKILL.  We're Dead Now!!");
      }
    
    TR_DEBUG1(OPERATOR_TOOL, BIT_24, 0, "ot: Exiting EAL_terminate_processes() Done with %s", buffer );
}



// *********************************************************************************
// *  Function:    void EAL_terminate_power_processes(pid_t, pid_t, int)           *
// *                                                                               *
// *  Created:     01/28/98 for enVision++ OS by Clifford Audinet                  *
// *                                                                               *
// *  Purpose:     This function terminates the powerTool server and daemon        *
// *               processes.  The default call is uses SIGQUIT to terminate the   *
// *               processes.  The optional call with an arguement of 0 uses       *
// *               SIGKILL to terminate the processes.                             *
// *                                                                               *
// *  Arguements:  Two instances of pid_t of which one is the powerTool server pid *
// *               and the other is the powerTool daemon pid.                      *
// *                                                                               *
// *               An int defining the default kill state (-3 or -9).              *
// *                                                                               *
// *  Returns:     void.                                                           *
// *                                                                               *
// *  History:     Rev   Date      Intls  Comments                                 *
// *               ----  --------  -----  ---------------------------------------- *
// *               R6.0  01/28/98  CEA    Created.                                 *
// *                                                                               *
// *               R10   04/03/98  CEA    LTXsj20300 - Moved to R10.0.X baseline   *
// *                                      for EVX development.                     *
// *********************************************************************************

void EAL_terminate_power_processes(pid_t powerTool_server_pid, pid_t powerTool_daemon_pid, int default_to_SIGQUIT)
{
  TR_DEBUG0(OPERATOR_TOOL,BIT_24,0,"ot: Enter EAL_terminate_power_processes()");

  if(default_to_SIGQUIT == 1)  // allows for proper termination of processes
    {
       //   Shut down PowerTool server

       if (powerTool_server_pid != 0)
       {
	  if ( powerTool_server_pid <= 0 )
	    ev_signal(SIGINT, SIG_IGN);
	  if (kill((pid_t)powerTool_server_pid,SIGQUIT) == 0)
	    sleep(4);  // need this delay so the daemon can clean up and
                         // be ready for its own SIGQUIT (if spawned from this OT).
       }
       //  Shut down power control daemon

       if (powerTool_daemon_pid != 0)
       {
          sleep(1); //   allow just a bit more time for API to shut down.

          if ( powerTool_daemon_pid <= 0 )
            ev_signal(SIGINT, SIG_IGN);

          if (kill((pid_t)powerTool_daemon_pid,SIGQUIT) == 0)
          
	 sleep(6); // The daemon needs time to set the power board in a good operating state
       }
    }
    // DeleteReleaseCacheFile();//maked new one.

  else if(default_to_SIGQUIT == 0)  // kills all processes NOW!!!
    {

       if (powerTool_server_pid != 0)
       {
          if ( kill( powerTool_server_pid, CHECK_PROCESS ) != PROCESS_IS_TOAST )
          {
             TR_DEBUG1(OPERATOR_TOOL, BIT_24, 0, "EAL_terminate_power_processes() powerTool_server_pid %d STILL active ", powerTool_server_pid  );

#ifdef mmcsysv
             if ( powerTool_server_pid <= 0 )
               signal(SIGINT, SIG_IGN);

             if (kill((pid_t)powerTool_server_pid,SIGKILL) == 0)

#else
             if (kill(powerTool_server_pid,SIGKILL) == 0)
#endif
               sleep(1);
               TR_DEBUG1(OPERATOR_TOOL, BIT_24, 0, "EAL_terminate_power_processes() powerTool_server_pid %d KILL message sent ", powerTool_server_pid );
            }
        }
	//Shut down power control daemon

       	if (powerTool_daemon_pid != 0)
        {
           if ( kill( powerTool_daemon_pid, CHECK_PROCESS ) != PROCESS_IS_TOAST )
           {
              TR_DEBUG1(OPERATOR_TOOL, BIT_24, 0, "EAL_terminate_power_processes() powerTool_daemon_pid %d STILL active ", powerTool_daemon_pid );

#ifdef mmcsysv
              if ( powerTool_daemon_pid <= 0 )
                signal(SIGINT, SIG_IGN);

              if (kill((pid_t)powerTool_daemon_pid,SIGKILL) == 0)

#else
              if (kill(powerTool_daemon_pid,SIGKILL) == 0)
#endif
                sleep(1);
                TR_DEBUG1(OPERATOR_TOOL, BIT_24, 0, "EAL_terminate_power_processes() powerTool_daemon_pid %d KILL message sent ", powerTool_daemon_pid );
            }
        }

    }
	tr_sp->OperatorToolWinID = 0; // added 10-25-90 VG for EVO_Icon class
	tr_cleanup();           //  this line will do exit

        TR_DEBUG1 ( OPERATOR_TOOL, BIT_10, 0,  "tr_sp->OperatorToolWinID = %X", tr_sp->OperatorToolWinID );

    TR_DEBUG0(OPERATOR_TOOL, BIT_24, 0, "ot: Exiting EAL_terminate_power_processes()");
}


// *********************************************************************************
// *  Function:    void EAL_objman_abort(EVX_OBJMAN_ABORT_TYPE obj_action)         *
// *                                                                               *
// *  Created:     01815/99 for enVision++ OS by Jim Panopulos                     *
// *                                                                               *
// *  Purpose:     This function aborts an ObjectProcessor action.  If the action  *
// *               is to save a program the save is aborted.  There is also an     *
// *               action defined for TIME CAL.                                    *
// *                                                                               *
// *  Arguements:  obj_action - enum describing action to be taken.                *
// *                                                                               *
// *  Returns:     void.                                                           *
// *                                                                               *
// *  History:     Rev   Date      Intls  Comments                                 *
// *               ----  --------  -----  ---------------------------------------- *
// *                                                                               *
// *********************************************************************************

void EAL_objman_abort(BOOL &result, EVX_OBJMAN_ABORT_TYPE obj_action)
{
  if((obj_action >= EVX_OBJMAN_ABORT_MAX) || (obj_action < 0)) {
    fprintf(stderr, "ERROR EAL_objman_abort unknown action %d\n", obj_action);
    result = TRUE; //error occured
    return;
  }

  switch (obj_action) {
    
  case EVX_OBJMAN_ABORT_SAVE:
    tr_sp->reset_flag = EVs_SOFT_RESET;
    break;

  case EVX_OBJMAN_ABORT_TIMECAL:
    tr_sp->timecal_reset_flag = EVs_SOFT_RESET;
    break;
  }
  result = FALSE; //all is ok
}

