//
// Copyright (C) Trillium A Division of LTX 1996
//               ALL RIGHTS RESERVED
//
// Author: Don Organ
// Module: BuildId.cxx
// Created: June 21, 1994
// Description:
//   This module provides a (crude) way to check the consistency of a given
//   process with the build it is running in. At compile time, the file
//   BuildId.hxx is generated which contains a unique identifier for each
//   build. When enVision starts up, the value of this is stored in shared
//   memory. When each process starts up, it calls the ev_ValidateBuild()
//   function (below) to compare this string against the one that the process
//   was built agains.
// History:
//   08-04-98  rst  Adding validateORbypass_BuildId_Check -- to validate the
//                  build id.  If the build id is not valid, ask the user if
//                  he/she wants to continue to use it.  If yes, any subsequent
//                  check will be bypass.
//

#include <string.h>
#include <target_name.h>
#include <primitives.h>

const char *
ev_GetBuildId()
{
   return BUILD_ID;
}


int validating_build_id( const char* the_id )
{
	if ((tr_sp == NULL) || (the_id == NULL))
		return 0;

	// Do both strings match exactly?

	return (strcmp(tr_sp->build_string, the_id) == 0);
} // validating_build_id */

// Shirley -- I modify this for recheck, since when this function calls once, it
// will set the 'already_called' to TRUE which from then on, don't do the check.
// However, sometimes, you still need to check it -- for example, in the case of
// loading dynamic-linked file.  Instead of duplicating code, I will use this
// function with extra arugument, the_force_check.  The default is zero.
boolean ev_ValidateBuild( const char* build_id, int the_force_check )
{
   static boolean already_called = FALSE;
   static boolean rval           = TRUE;  // store up the previous results.
    
   // Doesn't care the previous value, want to make sure on the given build_id.
   // However, if already_called is FALSE, this is the first time in here, use
   // the below code to do the check, we want to store the result.
   if( the_force_check && already_called )
      return(( boolean ) validating_build_id( build_id ));

   // If we haven't been called yet in this process then check to make sure that
   // we're running in the right build. Otherwise, just return the previous
   // results.
   if( already_called == FALSE )
   {
      already_called = TRUE;
      rval = (( boolean )validating_build_id( build_id ));
   }

   return rval;
}

//------------------------------------------------------------------------------
#if defined(PHASE_EXEC_LIB) || defined(PHASE_EV_LIB) 
void validateORbypass_BuildId_Check( const char* the_build_id,
                                     const char* the_file,
                                     int         the_line,
                                     int         the_force_check)
{
   static boolean bypassing_build_id = FALSE;

   if( ev_ValidateBuild( the_build_id, the_force_check )) return;   // successful
   if( bypassing_build_id ) return;                // want to bypass the check

   if( tr_error_handler( ERR_YES_NO, RTM, TR, "BUILD_CONSISTENCY_ERROR", 0,
                         the_file, the_line, EV_NS(tr_sp->build_string), EV_NS(the_build_id )))
      bypassing_build_id = TRUE;        // decides to run the process

   // doesn't want to run the process, so silently exit the process.
   if( bypassing_build_id == FALSE )
      tr_error_handler( ERR_SILENT_FATAL, RTM, TR,
                        "BUILD_CONSISTENCY_ERROR_EXIT", 0, the_file, the_line,
                        EV_NS(tr_sp->build_string), EV_NS(the_build_id ));
}
#endif // defined(PHASE_EXEC_LIB) || defined(PHASE_EV_LIB)

//------------------------------------------------------------------------------
#if defined(PHASE_EXEC_LIB) || defined(PHASE_EV_LIB) 
void validate_patch_lib( const char* the_patch_id,
                         const char* the_patch_library,
                         const char* the_file,
                         int         the_line,
                         int         the_ghost_process )
{
   if( ev_ValidateBuild( the_patch_id, 1 )) return;
   if( tr_error_handler( ERR_YES_NO, RTM, TR, "BUILD_CONSISTENCY_PATCH_ERROR",
                         0, the_file, the_line, EV_NS(the_patch_library),
                         EV_NS(tr_sp->build_string), EV_NS(the_patch_id ))) return;

   if( the_ghost_process )
      tr_sp->change_keys[ EVg_BUILDID_MATCH ] = FALSE;

   tr_error_handler( ERR_SILENT_FATAL, RTM, TR,
                     "BUILD_CONSISTENCY_PATCH_ERROR_EXIT", 0, the_file,
                     the_line, EV_NS(tr_sp->build_string), EV_NS(the_patch_id),
                     EV_NS(the_patch_library ));
#else
void validate_patch_lib( const char* ,
                         const char* ,
                         const char* ,
                         int         ,
                         int         )
{
#endif
} // validate_patch_lib */

// Local Variables:
// mode: c++
// c-file-style: "Ellemtel"
// End:
