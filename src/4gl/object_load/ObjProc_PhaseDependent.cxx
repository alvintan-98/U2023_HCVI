////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) Trillium A Division of LTX 2007
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Shirley Techasaratoole (rajanee)
// Module:      ObjProc_PhaseDependent.cxx
// Created:     Jan 09, 2007
//
// Description:
//
// History:     Date           Comments
//              --------  ---  ------------------------------------------------
//              01/09/07  rst  Initial implementation by rajanee
//
////////////////////////////////////////////////////////////////////////////////

// IMPORT -- STANDARD LIBRARIES ************************************************

// IMPORT -- LOCAL LIBRARIES ***************************************************

#include <object_load.hxx>
#include <PatternExtRef.hxx>

// CONSTANT DECLARATION ********************************************************

// GLOBAL VARIABLE DECLARATION *************************************************

// CLASS IMPLEMENTATION ********************************************************

boolean ObjectProcess::processObjectsHelper( HP_ObjectList* the_ObjectStorage )
{
   boolean status = TRUE;
   my_list = the_ObjectStorage;

#if defined(PHASE_EV_LIB)
   RemakeObject(); // Need to recheck which object is not created during handparse
   DebugListObjects( my_log, my_list, "      Finishing remaking any necessary "
                     "objects with a total of " );

   // Just parsing the EV_PATTERN_GROUP so we can checked the pattern compilation
   my_log << endl << "    Checking patterns for compilation" << endl;
   LoadObjects( EV_PATTERN_GROUP, TRUE );
   PatternExtRef::chk_patterns();
   DebugListObjects( my_log, my_list, "      Total objects in the file: " );

   status = LoadObjectInList() && status;
   my_current_node = NULL;  // All has been loaded
#endif

   my_list = NULL;
   return status;
}

//==============================================================================
BaseSymbol* ObjectProcess::chk_N_make_object(const char*    the_names,
                                             int            the_num_names,
                                             ev_type        the_type,
                                             int            the_line,
                                             HP_ObjectNode* the_node,
                                             int&           the_overlay,
                                             const char*    the_filename )
{
   BaseSymbol* obj = Lookup4DupObject( the_names, the_num_names, the_type,
                                       the_line, the_overlay, the_filename );

   if( obj == NULL )
   {
#if defined(PHASE_EV_LIB)
      obj = MakingObject( the_names, the_num_names, the_type, the_node );
#else
      if( the_type == EV_EXTERNAL_REF )
	 obj = MakingObject( the_names, the_num_names, the_type, the_node );
#endif
      if( obj ) obj->PutAioLoadFromFile( get_fullname() );
   }
   else if(( obj->GetType() == EV_NULL_SYMBOL ) && my_process &&
	   my_process->get_obj_load() )
      my_process->AddingForRemake( the_node, obj, the_type,
				   the_num_names, the_names );
   return obj;
} // ObjectProcess::chk_N_make_object */

//==============================================================================
