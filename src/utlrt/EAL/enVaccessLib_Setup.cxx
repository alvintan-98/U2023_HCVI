// *********************************************************************************
// *  Confidential and Proprietary.  Copyright (C) 1998 by LTX, San Jose, CA.      *
// *  Unpublished - All Rights Reserved Under Copyright Laws Of The United States. *
// *                        All Rights Reserved.                                   *
// *                                                                               *
// *  LTX reserves all rights, title and interest with respect to copying,         *
// *  modification or the distribution of such software programs and associated    *
// *  documentation.                                                               *
// *                                                                               *
// *  Module:   enVaccessLib_Setup.cxx                                             *
// *                                                                               *
// *  Created:  02/18/98 for enVision OS                                           *
// *                                                                               *
// *  Purpose:  This file contains the enVision Access Library SETUP menu API.     *
// *                                                                               *
// *  History:  Rev   Date      Intls  Comments                                    *
// *            ----  --------  -----  ------------------------------------------- *
// *            R6.0  02/18/98  CEA    LTXtr14394 - Create an API with Operator    *
// *                                   Tool functionality to work with enVision    *
// *                                   and to support devolopment of enVision++ OS.*
// *                                                                               *
// *            R10   04/03/98  CEA    LTXsj20300 - Moved to R10.0.X baseline      *
// *                                   for EVX development.                        *
// *                                                                               *
// *            R10   05/01/98  CEA    Modified descriptions for clarity.          *
// *                                                                               *
// *            R10   08/05/98  RST    LTXsj22390 - active object is not null      *
// *                                   but GetName() is null.                      *
// *********************************************************************************

#include <string>
#include <vector>
#include <sstream>
#include "enVaccessLib.hxx"
#include "include/GhostExec.hxx"
#include "include/EVO_ExtIntf.hxx"
#include <mtplib/mtp_client.hxx>
#include <UTL_BaseMid.h>
#include "vector"
#include "UTLErrorHandlerSA.hxx"
#include "mtplib/ev_iostream.hxx"
#include "include/UTLErrorHandlerEnum.hxx"
#include "include/statement_id.h"
#include <WaferDescriptor.hxx>
#include "UTL_UTest.h"
#include "UTL_LimitTable.h"
#include "4gl/privacy_wrappers/IsDisplayAccessAllowed.h"
#include "4gl/privacy_wrappers/Wrap_EVO_Option.h"
#include "4gl/privacy_wrappers/Wrap_UTL_LimitTable.h"
#include "4gl/privacy_wrappers/Wrap_UTL_LimitStruct.h"

#define MAXTEXTSTRING 256

std::vector<std::string> EnvifRobotList;

/***********************************************************************************
External Variables
***********************************************************************************/


// =================================================================================
// =                                                                               =
// =            Active Objects - Adapter, bin, flow, trigger, wafer, pattern map               =
// =                                                                               =
// =================================================================================

// *********************************************************************************
// *  Function:    void EAL_set_active_object( EVX_ACTIVEOBJECT_TYPE, const char*) *
// *                                                                               *
// *  Created:     02/19/98 for enVision++ OS by Clifford Audinet                  *
// *                                                                               *
// *  Purpose:     This function sets the active object into the current test      *
// *               program.                                                        *
// *                                                                               *
// *  Arguements:  An EVX_ACTIVEOBJECT_TYPE representing the type of object to set *
// *               and a const char * representing what to set the object to.      *
// *                                                                               *
// *  Returns:     void.                                                           *
// *                                                                               *
// *  History:     Rev   Date      Intls  Comments                                 *
// *               ----  --------  -----  ---------------------------------------- *
// *               R6.0  02/19/98  CEA    Created.                                 *
// *                                                                               *
// *               R10   04/03/98  CEA    LTXsj20300 - Moved to R10.0.X baseline   *
// *                                      for EVX development.                     *
// *********************************************************************************

void EAL_set_active_object ( EVX_ACTIVEOBJECT_TYPE set_active_object, const char* object_to_set, STS &sts )
{
  TR_DEBUG2(OPERATOR_TOOL,BIT_2,0,"ot: Enter EAL_set_active_object(). Type is %d, object is: %s.", 
	    set_active_object, EV_NS(object_to_set));

  SharedMemory::lock shmLock;

  BaseSymbol *active_object = NULL;

  switch(set_active_object)
  {
    case EVX_ActiveAdapter :
    {
      active_object = TR_FindSymbol (object_to_set, EV_LOADBOARD);

      if ( active_object != NULL)
        EV_CURTP->SetActiveLoadboard(active_object);
      else
	EV_CURTP->SetActiveLoadboard(NULL);
    }
      break;

    case EVX_ActiveBinmap :
    {
      active_object = TR_FindSymbol ( object_to_set, EV_BIN_MAP);

      if ( active_object != NULL)
        EV_CURTP->SetActiveBinMap(active_object);
      else
	EV_CURTP->SetActiveBinMap(NULL);
    }
      break;

    case EVX_ActiveFlow :
    {
      active_object = TR_FindSymbol (object_to_set,EV_NEW_FLOW);

      if ( active_object != NULL)
        EV_CURTP->SetActiveNewFlow(active_object);
      else
	EV_CURTP->SetActiveNewFlow(NULL);
    }
      break;

    case EVX_ActiveTrigger :
    {
      if(object_to_set != NULL)
      {
  	 EVO_Trigger *trig = (EVO_Trigger *)TR_FindSymbol( object_to_set, EV_TRIGGER);
	   if ( trig != NULL )
	     EV_CURTP->SetActiveTrigger(trig);
      }
      else
	EV_CURTP->SetActiveTrigger(NULL);
    }
      break;

    case EVX_ActiveWafer :
    {
      active_object = TR_FindSymbol ( object_to_set, EV_WAFER_DESCRIPTOR);

      if ( active_object != NULL)
        EV_CURTP->SetActiveWaferMap(active_object);
      else
	EV_CURTP->SetActiveWaferMap(NULL);
    }
      break;

    case EVX_ActivePatternMap :
    {
      active_object = TR_FindSymbol ( object_to_set, EV_PATTERN_MAP);

      if ( active_object != NULL)
        EV_CURTP->SetActivePatternMap(active_object);
      else
	EV_CURTP->SetActivePatternMap(NULL);
    }
      break;

    case EVX_ActiveLimitTable :
      active_object = TR_FindSymbol(object_to_set, EV_LIMIT_TABLE);
      EV_CURTP->SetActiveLimitTable(active_object);
      break;

    default :
      sts.error(STS_ERROR,"An unknown or incompatible type was used.  Please use a type compatible with EVX_ACTIVEOBJECT_TYPE.");
      break;
  }
}



// *********************************************************************************
// *  Function:    const char *EAL_get_active_object( EVX_ACTIVEOBJECT_TYPE )      *
// *                                                                               *
// *  Created:     02/20/98 for enVision++ OS by Clifford Audinet                  *
// *                                                                               *
// *  Purpose:     This function gets the active object from the current test      *
// *               program.                                                        *
// *                                                                               *
// *  Arguements:  An EVX_ACTIVEOBJECT_TYPE representing the type of object to get.*
// *                                                                               *
// *  Returns:     A const char * representing the what the active object is       *
// *               currently set to.                                               *
// *                                                                               *
// *  History:     Rev   Date      Intls  Comments                                 *
// *               ----  --------  -----  ---------------------------------------- *
// *               R6.0  02/20/98  CEA    Created.                                 *
// *                                                                               *
// *               R10   04/03/98  CEA    LTXsj20300 - Moved to R10.0.X baseline   *
// *                                      for EVX development.                     *
// *                                                                               *
// *               R10   08/05/98  RST    LTXsj22390 - active object is not null
// *                                      but GetName() is null.
// *********************************************************************************

const char *EAL_get_active_object ( EVX_ACTIVEOBJECT_TYPE get_active_object, STS &sts)
{
  TR_DEBUG1(OPERATOR_TOOL,BIT_2,0,"ot: Enter EAL_get_active_object(). Type to get is: %d.", get_active_object);

  SharedMemory::lock shmLock;

  BaseSymbol *active_object = NULL;

  switch(get_active_object)
  {
    case EVX_ActiveAdapter :
      active_object = EV_CURTP->GetActiveLoadboard();
      break;

    case EVX_ActiveBinmap :
      active_object = EV_CURTP->GetActiveBinMap ();
      break;

    case EVX_ActiveFlow :
      active_object = EV_CURTP->GetActiveNewFlow();
      break;

    case EVX_ActiveTrigger : 
      active_object = EV_CURTP->GetActiveTrigger ();
      break;

    case EVX_ActiveWafer :
      active_object = EV_CURTP->GetActiveWaferMap();
      break;

    case EVX_ActivePatternMap :
      active_object = EV_CURTP->GetActivePatternMap();
      break;

    case EVX_ActiveLimitTable :
      active_object = EV_CURTP->GetActiveLimitTable();
      break;

    default :
      sts.error(STS_ERROR,"An unknown or incompatible type was used.  Please use a type compatible with EVX_ACTIVEOBJECT_TYPE.");
      break;
  }
  return( active_object
          ? ( active_object->GetName() ? active_object->GetName() : "" )
          : "" );
}



// *********************************************************************************
// *  Function:    const char *EAL_get_num_active_objects( EVX_ACTIVEOBJECT_TYPE ) *
// *                                                                               *
// *  Created:     02/24/98 for enVision++ OS by Clifford Audinet                  *
// *                                                                               *
// *  Purpose:     This function returns the number of objects that exist of type  *
// *               EVX_ACTIVEOBJECT_TYPE from the current test program.            *
// *                                                                               *
// *  Arguements:  An EVX_ACTIVEOBJECT_TYPE representing the type of the number of *
// *               objects to return.                                              *
// *                                                                               *
// *  Returns:     An integer representing the number of active objects of type    *
// *               EVX_ACTIVEOBJECT_TYPE that exist.                               *
// *                                                                               *
// *  History:     Rev   Date      Intls  Comments                                 *
// *               ----  --------  -----  ---------------------------------------- *
// *               R6.0  02/24/98  CEA    Created.                                 *
// *                                                                               *
// *               R10   04/03/98  CEA    LTXsj20300 - Moved to R10.0.X baseline   *
// *                                      for EVX development.                     *
// *********************************************************************************

int EAL_get_num_active_objects ( EVX_ACTIVEOBJECT_TYPE which_active_object, STS &sts)
{
  TR_DEBUG1(OPERATOR_TOOL,BIT_2,0,"ot: Enter EAL_get_num_active_objects(). Type to get is: %d.", which_active_object);

  SharedMemory::lock shmLock;

  switch( which_active_object )
  {
    case EVX_ActiveAdapter :
      return TR_GetNumOfNames( EV_LOADBOARD );

    case EVX_ActiveBinmap :
      return TR_GetNumOfNames( EV_BIN_MAP );

    case EVX_ActiveFlow :
      return TR_GetNumOfNames( EV_NEW_FLOW );

    case EVX_ActiveTrigger :
      return TR_GetNumOfNames( EV_TRIGGER );

    case EVX_ActiveWafer :
      return TR_GetNumOfNames( EV_WAFER_DESCRIPTOR );

    case EVX_ActivePatternMap :
      return TR_GetNumOfNames( EV_PATTERN_MAP );

    case EVX_ActiveLimitTable :
      return TR_GetNumOfNames( EV_LIMIT_TABLE );
      
    default :
      sts.error(STS_ERROR,"An unknown or incompatible type was used.  Please use a type compatible with EVX_ACTIVEOBJECT_TYPE.");
      break;
  }
  return 0;     //Added for Insure++
}



// *********************************************************************************
// *  Function:    const char *EAL_return_active_object( EVX_ACTIVEOBJECT_TYPE,int)*
// *                                                                               *
// *  Created:     02/24/98 for enVision++ OS by Clifford Audinet                  *
// *                                                                               *
// *  Purpose:     This function returns the name of an object of type             *
// *               EVX_ACTIVEOBJECT_TYPE specified by the array index number for   *
// *               the current test program.                                       *
// *                                                                               *
// *  Arguements:  An EVX_ACTIVEOBJECT_TYPE representing the type of object to get.*
// *               An integer representing the index position of a particular type *
// *               of EVX_ACTIVEOBJECT_TYPE.                                       *
// *                                                                               *
// *  Returns:     A const char * representing what the active object is           *
// *               currently set to.                                               *
// *                                                                               *
// *  History:     Rev   Date      Intls  Comments                                 *
// *               ----  --------  -----  ---------------------------------------- *
// *               R6.0  02/24/98  CEA    Created.                                 *
// *                                                                               *
// *               R10   04/03/98  CEA    LTXsj20300 - Moved to R10.0.X baseline   *
// *                                      for EVX development.                     *
// *                                                                               *
// *               R10   08/05/98  RST    LTXsj22390 - active object is not null
// *                                      but GetName() is null.
// *********************************************************************************

const char *EAL_return_active_objects ( EVX_ACTIVEOBJECT_TYPE which_active_object, int which_type, STS &sts)
{
  TR_DEBUG2(OPERATOR_TOOL,BIT_2,0,"ot: Enter EAL_return_active_objects(). Active object: %d, type: %d", which_active_object, which_type);

  SharedMemory::lock shmLock;

  //int number_of_objects = 0;
  int index = 0;
  BaseSymbol *active_object_list[MAX_EV_OBJECTS];

  for( index = 0; index < MAX_EV_OBJECTS; index++ )
    active_object_list[index] = NULL;

  switch( which_active_object )
  {
    case EVX_ActiveAdapter :
      /*number_of_objects =*/ EV_GetObjectPtrList( active_object_list, MAX_EV_OBJECTS, EV_LOADBOARD, NULL, (boolean)FALSE );
      break;

    case EVX_ActiveBinmap :
      /*number_of_objects =*/ EV_GetObjectPtrList( active_object_list, MAX_EV_OBJECTS, EV_BIN_MAP, NULL, (boolean)FALSE );
      break;

    case EVX_ActiveFlow :
      /*number_of_objects =*/ EV_GetObjectPtrList( active_object_list, MAX_EV_OBJECTS, EV_NEW_FLOW, NULL, (boolean)FALSE );
      break;

    case EVX_ActiveTrigger :
      /*number_of_objects =*/ EV_GetObjectPtrList( active_object_list, MAX_EV_OBJECTS, EV_TRIGGER, NULL, (boolean)FALSE );
      break;

    case EVX_ActiveWafer :
      /*number_of_objects =*/ EV_GetObjectPtrList( active_object_list, MAX_EV_OBJECTS, EV_WAFER_DESCRIPTOR, NULL, (boolean)FALSE );
      break;

    case EVX_ActivePatternMap :
      /*number_of_objects =*/ EV_GetObjectPtrList( active_object_list, MAX_EV_OBJECTS, EV_PATTERN_MAP, NULL, (boolean)FALSE );
      break;

    case EVX_ActiveLimitTable :
      /*number_of_objects =*/ EV_GetObjectPtrList( active_object_list, MAX_EV_OBJECTS, EV_LIMIT_TABLE, NULL, (boolean)FALSE );
      break;
      
    default :
      sts.error(STS_ERROR,"An unknown or incompatible type was used.  Please use a type compatible with EVX_ACTIVEOBJECT_TYPE.");
      break;
  }
  if( active_object_list[which_type] != NULL )
     return ( active_object_list[which_type]->GetName()
              ? active_object_list[ which_type ]->GetName()
              : "" );
  else
    return "";
}



// =================================================================================
// =                                                                               =
// =                              Datalog Setup                                    =
// =                                                                               =
// =================================================================================

// *********************************************************************************
// *  Function:    void EAL_set_sample_freq ( const char *)                        *
// *                                                                               *
// *  Created:     03/04/98 for enVision++ OS by Clifford Audinet                  *
// *                                                                               *
// *  Purpose:     This function sets the sample frequency in the current test     *
// *               program.                                                        *
// *                                                                               *
// *  Arguements:  A const char * representing the value to be set in the form of  *
// *               a string.                                                       *
// *                                                                               *
// *  Returns:     void.                                                           *
// *                                                                               *
// *  History:     Rev   Date      Intls  Comments                                 *
// *               ----  --------  -----  ---------------------------------------- *
// *               R6.0  03/04/98  CEA    Created.                                 *
// *                                                                               *
// *               R10   04/03/98  CEA    LTXsj20300 - Moved to R10.0.X baseline   *
// *                                      for EVX development.                     *
// *********************************************************************************

void EAL_set_sample_freq ( const char *sample_value_to_set, STS & )
{
   TR_DEBUG1(OPERATOR_TOOL,BIT_2,0,"ot: Enter EAL_set_sample_freq(). Frequency to set is: %s.", 
	     EV_NS(sample_value_to_set));

   SharedMemory::lock shmLock;

   int sample_size = 1;

   if (sample_value_to_set != NULL) 
   {
      sample_size = atoi(sample_value_to_set);

      if (sample_size < 1)
        sample_size = 1;
   }
   else
     sample_size = 1;

   EV_CURTP->SetDlgSamplingSize(sample_size);
}



// *********************************************************************************
// *  Function:    const char *EAL_get_sample_freq ()                              *
// *                                                                               *
// *  Created:     03/04/98 for enVision++ OS by Clifford Audinet                  *
// *                                                                               *
// *  Purpose:     This function gets the sample frequency in the current test     *
// *               program.                                                        *
// *                                                                               *
// *  Arguements:  None.                                                           *
// *                                                                               *
// *  Returns:     A const char * representing the sample frequency value in the   *
// *               current test program.                                           *
// *                                                                               *
// *  History:     Rev   Date      Intls  Comments                                 *
// *               ----  --------  -----  ---------------------------------------- *
// *               R6.0  03/04/98  CEA    Created.                                 *
// *                                                                               *
// *               R10   04/03/98  CEA    LTXsj20300 - Moved to R10.0.X baseline   *
// *                                      for EVX development.                     *
// *********************************************************************************

const char *EAL_get_sample_freq ( STS &)
{
   TR_DEBUG0(OPERATOR_TOOL,BIT_2,0,"ot: Enter EAL_get_sample_freq().");

   SharedMemory::lock shmLock;

   static char buffer[MAXTEXTSTRING];

   for(int index = 0; index < MAXTEXTSTRING; index++)
     buffer[index] = '\0';

   sprintf (buffer,"%d", EV_CURTP->GetDlgSamplingSize());

   TR_DEBUG1(OPERATOR_TOOL,BIT_2,0,"ot: In EAL_get_sample_freq().  Frequency returned is: %s.", buffer);

   return buffer;
}


// *********************************************************************************
// *  Function:    const char *EAL_get_sample_freq_for_dlog ()                   *
// *                                                                               *
// *  Created:     12/18/00 for enVision++ OS by Shery Ittoop                      *
// *                                                                               *
// *  Purpose:     This function gets the sample frequency in the current test     *
// *               program for the specified datalog stream.                       *
// *                                                                               *
// *  Arguements:  DlogIndex.                                                      *
// *                                                                               *
// *  Returns:     A const char * representing the sample frequency value in the   *
// *               current test program.                                           *
// *                                                                               *
// *  History:     Rev   Date      Intls  Comments                                 *
// *               ----  --------  -----  ---------------------------------------- *
// *              R10.8  12/18/00  stp    Created.                                 *
// *                                                                               *
// *                                                                               *
// *********************************************************************************

const char *EAL_get_sample_freq_for_dlog (int DlogIndex, STS &)
{
   TR_DEBUG0(OPERATOR_TOOL,BIT_2,0,"ot: Enter EAL_get_sample_freq_for_dlog().");

   SharedMemory::lock shmLock;

   static char buffer[MAXTEXTSTRING];
   char* exp = NULL;
   char* val = NULL;

   for(int index = 0; index < MAXTEXTSTRING; index++)
     buffer[index] = '\0';

   sprintf (buffer,"%d", EV_CURTP->GetDlgSamplingSize(DlogIndex));

   TR_DEBUG1(OPERATOR_TOOL,BIT_2,0,"ot: In EAL_get_sample_freq().  Frequency returned is: %s.", buffer);

   return buffer;

}

// *********************************************************************************
// *  Function:    void EAL_set_sample_freq_for_dlog ( int ,const char *)          *
// *                                                                               *
// *  Created:     12/18/00 for enVision++ OS by Shery Ittoop                      *
// *                                                                               *
// *  Purpose:     This function sets the sample frequency in the current test     *
// *               program for a specified stream.                                 *
// *                                                                               *
// *  Arguements:  A const char * representing the value to be set in the form of  *
// *               a string for the integer DlogIndex.                             *
// *                                                                               *
// *  Returns:     void.                                                           *
// *                                                                               *
// *  History:     Rev   Date      Intls  Comments                                 *
// *               ----  --------  -----  ---------------------------------------- *
// *               R10.8 12/18/00  stp    Created.                                 *
// *                                                                               *
// *                                                                               *
// *********************************************************************************

void EAL_set_sample_freq_for_dlog ( int DlogIndex, const char *sample_value_to_set, STS & )
{
   TR_DEBUG1(OPERATOR_TOOL,BIT_2,0,"ot: Enter EAL_set_sample_freq_for_steram(). Frequency to set is: %s.", EV_NS(sample_value_to_set));

   SharedMemory::lock shmLock;

   int sample_size = 1;

   if (sample_value_to_set != NULL) 
   {
      sample_size = atoi(sample_value_to_set);

      if (sample_size < 1)
        sample_size = 1;
   }
   else
     sample_size = 1;

   EV_CURTP->SetDlgSamplingSize(sample_size, DlogIndex); 
}


// *********************************************************************************
// *  Function:    void EAL_set_testid_filter ( int ,const char *)                 *
// *                                                                               *
// *  Created:     12/18/00 for enVision++ OS by Shery Ittoop                      *
// *                                                                               *
// *  Purpose:     This function sets the sample frequency in the current test     *
// *               program for a specified stream.                                 *
// *                                                                               *
// *  Arguements:  A const char * representing the value to be set in the form of  *
// *               a string for the integer DlogIndex.                             *
// *                                                                               *
// *  Returns:     void.                                                           *
// *                                                                               *
// *  History:     Rev   Date      Intls  Comments                                 *
// *               ----  --------  -----  ---------------------------------------- *
// *               R10.8 12/18/00  stp    Created.                                 *
// *                                                                               *
// *                                                                               *
// *********************************************************************************

void EAL_set_testid_filter ( int DlogIndex, const char *testid_value_to_set, STS & )
{
   TR_DEBUG1(OPERATOR_TOOL,BIT_2,0,"ot: Enter EAL_set_testid_filter(). TestId to set is: %s.", EV_NS(testid_value_to_set));

   SharedMemory::lock shmLock;

   if (testid_value_to_set != NULL) 
      EV_CURTP->SetTestIdFilter(DlogIndex, testid_value_to_set);
}

// *********************************************************************************
// *  Function:    const char *EAL_get_testid_filter ()                            *
// *                                                                               *
// *  Created:     12/18/00 for enVision++ OS by Shery Ittoop                      *
// *                                                                               *
// *  Purpose:     This function gets the test ID  in the current test             *
// *               program for a   specified datalog stream.                       *
// *                                                                               *
// *  Arguements:  DlogIndex.                                                      *
// *                                                                               *
// *  Returns:     A const char * representing the sample frequency value in the   *
// *               current test program.                                           *
// *                                                                               *
// *  History:     Rev   Date      Intls  Comments                                 *
// *               ----  --------  -----  ---------------------------------------- *
// *              R10.8  12/18/00  stp    Created.                                 *
// *                                                                               *
// *                                                                               *
// *********************************************************************************

const char *EAL_get_testid_filter (int DlogIndex, int displayMode, STS &)
{
   TR_DEBUG0(OPERATOR_TOOL,BIT_2,0,"ot: Enter EAL_get_testid_filter().");

   SharedMemory::lock shmLock;

   static char buffer[MAXTEXTSTRING];
   const char* exp = NULL;
   const char* val = NULL;

   for(int index = 0; index < MAXTEXTSTRING; index++)
     buffer[index] = '\0';

   Expr *ObjPtr =  EV_CURTP->GetTestIdFilter(DlogIndex); 

   if (ObjPtr)
   {
     if (displayMode == 0)
     {
        exp = ObjPtr->DisplayCell(ev_ShowExpr);
        if (!exp) exp = "";
           sprintf(buffer,"%s",exp);
     }
     else if (displayMode == 1)
     {
        val = ObjPtr->DisplayCell(ev_ShowValue);
        if (!val) val = "";
           sprintf(buffer,"%s",val);
     }
     else
        return "";
     return buffer;
   }
   return "";
}


// *********************************************************************************
// *  Function:    void EAL_set_dlg_file_frequency ( int ,const char *)            *
// *                                                                               *
// *  Created:     12/18/00 for enVision++ OS by Shery Ittoop                      *
// *                                                                               *
// *  Purpose:     This function sets the file frequency in the current test       *
// *               program for a specified stream.                                 *
// *                                                                               *
// *  Arguements:  A const char * representing the value to be set in the form of  *
// *               a string for the integer DlogIndex.                             *
// *                                                                               *
// *  Returns:     void.                                                           *
// *                                                                               *
// *  History:     Rev   Date      Intls  Comments                                 *
// *               ----  --------  -----  ---------------------------------------- *
// *               R10.8 12/18/00  stp    Created.                                 *
// *                                                                               *
// *                                                                               *
// *********************************************************************************


void EAL_set_dlg_file_frequency ( int DlogIndex, const char *file_freq_to_set, STS & )
{
   TR_DEBUG1(OPERATOR_TOOL,BIT_2,0,"ot: Enter EAL_set_dlg_file_frequency(). FileFrequency to set is: %s.", EV_NS(file_freq_to_set));

   SharedMemory::lock shmLock;

   if (file_freq_to_set != NULL) 
      EV_CURTP->SetDlgFileFreq(DlogIndex, file_freq_to_set);
}

// *********************************************************************************
// *  Function:    const char *EAL_get_dlg_file_frequency()                        *
// *                                                                               *
// *  Created:     12/18/00 for enVision++ OS by Shery Ittoop                      *
// *                                                                               *
// *  Purpose:     This function gets the file freq In the current test            *
// *               program for a   specified datalog stream.                       *
// *                                                                               *
// *  Arguements:  DlogIndex.                                                      *
// *                                                                               *
// *  Returns:     A const char * representing the file  frequency value in the    *
// *               current test program.                                           *
// *                                                                               *
// *  History:     Rev   Date      Intls  Comments                                 *
// *               ----  --------  -----  ---------------------------------------- *
// *              R10.8  12/18/00  stp    Created.                                 *
// *                                                                               *
// *                                                                               *
// *********************************************************************************


const char *EAL_get_dlg_file_frequency (int DlogIndex, int displayMode, STS &)
{
   TR_DEBUG0(OPERATOR_TOOL,BIT_2,0,"ot: Enter EAL_get_dlg_file_frequency().");

   SharedMemory::lock shmLock;

   static char buffer[MAXTEXTSTRING];
   const char *exp = NULL;
   const char *val = NULL;

   for(int index = 0; index < MAXTEXTSTRING; index++)
     buffer[index] = '\0';

   const Expr *ObjPtr =  EV_CURTP->GetDlgFileFreq(DlogIndex); 
   if (ObjPtr)
   {
     if (displayMode == 0)
     {
        exp = ObjPtr->DisplayCell(ev_ShowExpr);
        if (!exp) exp = "";
           sprintf(buffer,"%s",exp);
     }
     else if (displayMode == 1)
     {
        val = ObjPtr->DisplayCell(ev_ShowValue);
        if (!val) val = "";
           sprintf(buffer,"%s",val);
     }
     else
        return "";
     return buffer;
   }
   return "";
}

// *********************************************************************************
// *  Function:    void EAL_set_dlg_file_destionation ( int ,const char *)         *
// *                                                                               *
// *  Created:     12/18/00 for enVision++ OS by Shery Ittoop                      *
// *                                                                               *
// *  Purpose:     This function sets the file destination in the current test     *
// *               program for a specified stream.                                 *
// *                                                                               *
// *  Arguements:  A const char * representing the value to be set in the form of  *
// *               a string for the integer DlogIndex.                             *
// *                                                                               *
// *  Returns:     void.                                                           *
// *                                                                               *
// *  History:     Rev   Date      Intls  Comments                                 *
// *               ----  --------  -----  ---------------------------------------- *
// *               R10.8 12/18/00  stp    Created.                                 *
// *                                                                               *
// *                                                                               *
// *********************************************************************************

void EAL_set_dlg_file_destination ( int DlogIndex, const char *file_dest_to_set, STS & )
{
   TR_DEBUG1(OPERATOR_TOOL,BIT_2,0,"ot: Enter EAL_set_dlg_file_destination(). FileDestination to set is: %s.", EV_NS(file_dest_to_set));

   SharedMemory::lock shmLock;

   if (file_dest_to_set != NULL) 
      EV_CURTP->SetFileDestination(DlogIndex, file_dest_to_set);
}


// *********************************************************************************
// *  Function:    const char *EAL_get_dlg_file_destination()                      *
// *                                                                               *
// *  Created:     12/18/00 for enVision++ OS by Shery Ittoop                      *
// *                                                                               *
// *  Purpose:     This function gets the file dest In the current test            *
// *               program for a   specified datalog stream.                       *
// *                                                                               *
// *  Arguements:  DlogIndex.                                                      *
// *                                                                               *
// *  Returns:     A const char * representing the file  destination value in the  *
// *               current test program.                                           *
// *                                                                               *
// *  History:     Rev   Date      Intls  Comments                                 *
// *               ----  --------  -----  ---------------------------------------- *
// *              R10.8  12/18/00  stp    Created.                                 *
// *                                                                               *
// *                                                                               *
// *********************************************************************************

const char *EAL_get_dlg_file_destination (int DlogIndex, int displayMode, STS &)

{

   TR_DEBUG0(OPERATOR_TOOL,BIT_2,0,"ot: Enter EAL_get_dlg_file_destination().");

   SharedMemory::lock shmLock;

   static char buffer[MAXTEXTSTRING];
   const char *exp = NULL;
   const char *val = NULL;

   for(int index = 0; index < MAXTEXTSTRING; index++)
     buffer[index] = '\0';

    const Expr *ObjPtr = EV_CURTP->GetFileDestinationExpr (DlogIndex);

    if (ObjPtr)
    {
     if (displayMode == 0)
     {
        exp = ObjPtr->DisplayCell(ev_ShowExpr);
        if (!exp) exp = "";
           sprintf(buffer,"%s",exp);
     }
     else if (displayMode == 1)
     {
        val = ObjPtr->DisplayCell(ev_ShowValue);
        if (!val) val = "";
           sprintf(buffer,"%s",val);
     }
     else
        return "";
     return buffer;
   }
   return "";
}

// *********************************************************************************
void EAL_set_dlg_type(int DlogIndex, const char *type, STS &)
{
   TR_DEBUG1(OPERATOR_TOOL,BIT_2,0,"ot: Enter EAL_set_dlg_type(). DlogType to set is: %s.", EV_NS(type));

   SharedMemory::lock shmLock;

   if (type)
      EV_CURTP->SetDlogType(DlogIndex, type);
}

// *********************************************************************************
const char *EAL_get_dlg_type(int DlogIndex, STS &)
{
   TR_DEBUG0(OPERATOR_TOOL,BIT_2,0,"ot: Enter EAL_get_dlg_type().");
   SharedMemory::lock shmLock;

   static char buffer[MAXTEXTSTRING] = "";

   Expr *expr = EV_CURTP->GetDlogType(DlogIndex);
   if (expr) {
     strcpy(buffer, expr->GetValue(NATURAL_FORMAT));
     return buffer;
   }

   return "";
}

// *********************************************************************************


// *********************************************************************************
// *  Function:    void EAL_set_function_failcount ( const char *)                 *
// *                                                                               *
// *  Created:     03/04/98 for enVision++ OS by Clifford Audinet                  *
// *                                                                               *
// *  Purpose:     This function sets the functional failcount in the current test *
// *               program.                                                        *
// *                                                                               *
// *  Arguements:  A const char * representing the value to be set in the form of  *
// *               a string.                                                       *
// *                                                                               *
// *  Returns:     void.                                                           *
// *                                                                               *
// *  History:     Rev   Date      Intls  Comments                                 *
// *               ----  --------  -----  ---------------------------------------- *
// *               R6.0  03/04/98  CEA    Created.                                 *
// *********************************************************************************

void EAL_set_function_failcount ( const char *fail_value_to_set, STS & )
{
   TR_DEBUG1(OPERATOR_TOOL,BIT_2,0,"ot: Enter EAL_set_function_failcount(). Fail to set is: %s.",
	    EV_NS( fail_value_to_set));

   SharedMemory::lock shmLock;

   int fail_value = 1;

   if ( fail_value_to_set != NULL ) 
   {
      fail_value = atoi( fail_value_to_set );

      if ( fail_value < 1)
	fail_value = 1;
   }
   else
     fail_value = 1;

   EV_CURTP->SetDlgFuncFails( fail_value );
}

void EAL_set_scan_failcount ( const char *fail_value_to_set, STS & )
{
   TR_DEBUG1(OPERATOR_TOOL,BIT_2,0,"ot: Enter EAL_set_scan_failcount(). Fail to set is: %s.",
	    EV_NS( fail_value_to_set));

   SharedMemory::lock shmLock; 

   int fail_value = 1;

   if ( fail_value_to_set != NULL ) 
   {
      fail_value = atoi( fail_value_to_set );

      if ( fail_value < 1)
	fail_value = 1;
   }
   else
     fail_value = 1;

   EV_CURTP->SetDlgScanFails( fail_value );
}

// *********************************************************************************
// *  Function:    const char *EAL_get_function_failcount ()                       *
// *                                                                               *
// *  Created:     03/04/98 for enVision++ OS by Clifford Audinet                  *
// *                                                                               *
// *  Purpose:     This function gets the functional failcount in the current test *
// *               program.                                                        *
// *                                                                               *
// *  Arguements:  None.                                                           *
// *                                                                               *
// *  Returns:     A const char * representing the functional failcount value in   *
// *               the current test program.                                       *
// *                                                                               *
// *  History:     Rev   Date      Intls  Comments                                 *
// *               ----  --------  -----  ---------------------------------------- *
// *               R6.0  03/04/98  CEA    Created.                                 *
// *                                                                               *
// *               R10   04/03/98  CEA    LTXsj20300 - Moved to R10.0.X baseline   *
// *                                      for EVX development.                     *
// *********************************************************************************

const char* EAL_get_function_failcount ( STS &)
{
   TR_DEBUG0(OPERATOR_TOOL,BIT_2,0,"ot: Enter EAL_set_active_object().");

   SharedMemory::lock shmLock;

   static char buffer[MAXTEXTSTRING];

   for(int index = 0; index < MAXTEXTSTRING; index++)
     buffer[index] = '\0';

   sprintf (buffer,"%d", EV_CURTP->GetDlgFuncFails());

   TR_DEBUG1(OPERATOR_TOOL,BIT_2,0,"ot: In EAL_get_function_failcount().  Failcount returned: %s.", buffer);

   return buffer;
}

const char* EAL_get_scan_failcount ( STS &)
{
   TR_DEBUG0(OPERATOR_TOOL,BIT_2,0,"ot: Enter EAL_set_active_object().");

   SharedMemory::lock shmLock;

   static char buffer[MAXTEXTSTRING];

   for(int index = 0; index < MAXTEXTSTRING; index++)
     buffer[index] = '\0';

   sprintf (buffer,"%d", EV_CURTP->GetDlgScanFails());

   TR_DEBUG1(OPERATOR_TOOL,BIT_2,0,"ot: In EAL_get_scan_failcount().  Failcount returned: %s.", buffer);

   return buffer;
}


// *********************************************************************************
// *  Function:    void EAL_set_before_failcount ( const char *)                   *
// *                                                                               *
// *  Created:     03/04/98 for enVision++ OS by Clifford Audinet                  *
// *                                                                               *
// *  Purpose:     This function sets the before failcount value in the current    *
// *               test program.                                                   *
// *                                                                               *
// *  Arguements:  A const char * representing the value to be set in the form of  *
// *               a string.                                                       *
// *                                                                               *
// *  Returns:     void.                                                           *
// *                                                                               *
// *  History:     Rev   Date      Intls  Comments                                 *
// *               ----  --------  -----  ---------------------------------------- *
// *               R6.0  03/04/98  CEA    Created.                                 *
// *                                                                               *
// *               R10   04/03/98  CEA    LTXsj20300 - Moved to R10.0.X baseline   *
// *                                      for EVX development.                     *
// *********************************************************************************

void EAL_set_before_failcount ( const char *before_fail_to_set, STS & )
{
   TR_DEBUG1(OPERATOR_TOOL,BIT_2,0,"ot: Enter EAL_set_before_failcount(). Before Fail Value is: %s.",
	    EV_NS( before_fail_to_set));

   SharedMemory::lock shmLock;

   int before_fail_value = 1;

   if (before_fail_to_set != NULL)
   {
      before_fail_value = atoi(before_fail_to_set);

      if (before_fail_value < 1)
	before_fail_value = 1;
   }
   else
     before_fail_value = 1;

   EV_CURTP->SetBeforeFailCount(before_fail_value);
}



// *********************************************************************************
// *  Function:    const char *EAL_get_before_failcount ()                         *
// *                                                                               *
// *  Created:     03/04/98 for enVision++ OS by Clifford Audinet                  *
// *                                                                               *
// *  Purpose:     This function gets the before failcount value in the current    *
// *               test program.                                                   *
// *                                                                               *
// *  Arguements:  None.                                                           *
// *                                                                               *
// *  Returns:     A const char * representing the before failcount value in the   *
// *               current test program.                                           *
// *                                                                               *
// *  History:     Rev   Date      Intls  Comments                                 *
// *               ----  --------  -----  ---------------------------------------- *
// *               R6.0  03/04/98  CEA    Created.                                 *
// *                                                                               *
// *               R10   04/03/98  CEA    LTXsj20300 - Moved to R10.0.X baseline   *
// *                                      for EVX development.                     *
// *********************************************************************************

const char* EAL_get_before_failcount ( STS &)
{
   TR_DEBUG0(OPERATOR_TOOL,BIT_2,0,"ot: Enter EAL_get_before_failcount().");

   SharedMemory::lock shmLock;

   static char buffer[MAXTEXTSTRING];

   for(int index = 0; index < MAXTEXTSTRING; index++)
     buffer[index] = '\0';

   sprintf (buffer,"%d", EV_CURTP->GetBeforeFailCount());

   TR_DEBUG1(OPERATOR_TOOL,BIT_2,0,"ot: In EAL_get_before_failcount(). Before Fail Value returned: %s.", buffer);

   return buffer;
}



// *********************************************************************************
// *  Function:    void EAL_set_after_failcount ( const char *)                    *
// *                                                                               *
// *  Created:     03/04/98 for enVision++ OS by Clifford Audinet                  *
// *                                                                               *
// *  Purpose:     This function sets the after failcount value in the current     *
// *               test program.                                                   *
// *                                                                               *
// *  Arguements:  A const char * representing the value to be set in the form of  *
// *               a string.                                                       *
// *                                                                               *
// *  Returns:     void.                                                           *
// *                                                                               *
// *  History:     Rev   Date      Intls  Comments                                 *
// *               ----  --------  -----  ---------------------------------------- *
// *               R6.0  03/04/98  CEA    Created.                                 *
// *                                                                               *
// *               R10   04/03/98  CEA    LTXsj20300 - Moved to R10.0.X baseline   *
// *                                      for EVX development.                     *
// *********************************************************************************

void EAL_set_after_failcount ( const char *after_fail_to_set, STS & )
{
   TR_DEBUG1(OPERATOR_TOOL,BIT_2,0,"ot: Enter EAL_set_after_failcount(). After Fail Value is: %s.", 
	    EV_NS( after_fail_to_set));

   SharedMemory::lock shmLock;

   int after_fail_value = 1;

   if (after_fail_to_set != NULL)
   {
      after_fail_value = atoi(after_fail_to_set);

      if (after_fail_value < 1)
	after_fail_value = 1;
   }
   else
     after_fail_value = 1;

   EV_CURTP->SetAfterFailCount(after_fail_value);
}



// *********************************************************************************
// *  Function:    const char *EAL_get_after_failcount ()                          *
// *                                                                               *
// *  Created:     03/04/98 for enVision++ OS by Clifford Audinet                  *
// *                                                                               *
// *  Purpose:     This function gets the after failcount value in the current     *
// *               test program.                                                   *
// *                                                                               *
// *  Arguements:  None.                                                           *
// *                                                                               *
// *  Returns:     A const char * representing the after failcount value in the    *
// *               current test program.                                           *
// *                                                                               *
// *  History:     Rev   Date      Intls  Comments                                 *
// *               ----  --------  -----  ---------------------------------------- *
// *               R6.0  03/04/98  CEA    Created.                                 *
// *                                                                               *
// *               R10   04/03/98  CEA    LTXsj20300 - Moved to R10.0.X baseline   *
// *                                      for EVX development.                     *
// *********************************************************************************

const char* EAL_get_after_failcount ( STS &)
{
   TR_DEBUG0(OPERATOR_TOOL,BIT_2,0,"ot: Enter EAL_get_after_failcount().");

   SharedMemory::lock shmLock;

   static char buffer[MAXTEXTSTRING];

   for(int index = 0; index < MAXTEXTSTRING; index++)
     buffer[index] = '\0';

   sprintf (buffer,"%d", EV_CURTP->GetAfterFailCount());

   TR_DEBUG1(OPERATOR_TOOL,BIT_2,0,"ot: In EAL_get_after_failcount(). After Fail Value returned: %s.", buffer);

   return buffer;
}



// *********************************************************************************
// *  Function:    void EAL_set_default_datalog ( int, int )                       *
// *                                                                               *
// *  Created:     03/04/98 for enVision++ OS by Clifford Audinet                  *
// *                                                                               *
// *  Purpose:     This function sets the default datalog to on or off, and sets   *
// *               the output state to immediate or buffered for the current test  *
// *               program.                                                        *
// *                                                                               *
// *  Arguements:  Two integers ( 0 or 1 ) representing the desired state.         *
// *                                                                               *
// *  Returns:     void.                                                           *
// *                                                                               *
// *  History:     Rev   Date      Intls  Comments                                 *
// *               ----  --------  -----  ---------------------------------------- *
// *               R6.0  03/04/98  CEA    Created.                                 *
// *                                                                               *
// *               R10   04/03/98  CEA    LTXsj20300 - Moved to R10.0.X baseline   *
// *                                      for EVX development.                     *
// *********************************************************************************

void EAL_set_default_datalog ( int on_off, int imm_buffer, STS & )
{
   TR_DEBUG2(OPERATOR_TOOL,BIT_2,0,"ot: Enter EAL_set_default_datalog(). on_off is: %d, imm_buffer is: %d.", on_off, imm_buffer);

   SharedMemory::lock shmLock;

   EV_CURTP->SetDefaultDlogMode( imm_buffer );
   EV_CURTP->SetDefaultDlogBefore( on_off );
}



// *********************************************************************************
// *  Function:    int EAL_get_default_datalog ()                                  *
// *                                                                               *
// *  Created:     03/04/98 for enVision++ OS by Clifford Audinet                  *
// *                                                                               *
// *  Purpose:     This function gets the default datalog output state of the      *
// *               current test program ( immediate or buffered ).                 *
// *                                                                               *
// *  Arguements:  None.                                                           *
// *                                                                               *
// *  Returns:     An integer ( 0 or 1 ) representing the current state.           *
// *                                                                               *
// *  History:     Rev   Date      Intls  Comments                                 *
// *               ----  --------  -----  ---------------------------------------- *
// *               R6.0  03/04/98  CEA    Created.                                 *
// *                                                                               *
// *               R10   04/03/98  CEA    LTXsj20300 - Moved to R10.0.X baseline   *
// *                                      for EVX development.                     *
// *********************************************************************************

int EAL_get_default_datalog ( STS &)
{
   TR_DEBUG0(OPERATOR_TOOL,BIT_2,0,"ot: Enter EAL_get_default_datalog().");

   return EV_CURTP->GetDefaultDlogMode();
}



// *********************************************************************************
// *  Function:    int EAL_get_default_datalog_before ()                           *
// *                                                                               *
// *  Created:     03/04/98 for enVision++ OS by Clifford Audinet                  *
// *                                                                               *
// *  Purpose:     This function gets the default datalog before state of the      *
// *               current test program ( on or off ).                             *
// *                                                                               *
// *  Arguements:  None.                                                           *
// *                                                                               *
// *  Returns:     An integer ( 0 or 1 ) representing the current state.           *
// *                                                                               *
// *  History:     Rev   Date      Intls  Comments                                 *
// *               ----  --------  -----  ---------------------------------------- *
// *               R6.0  03/04/98  CEA    Created.                                 *
// *                                                                               *
// *               R10   04/03/98  CEA    LTXsj20300 - Moved to R10.0.X baseline   *
// *                                      for EVX development.                     *
// *********************************************************************************

int EAL_get_default_datalog_before( STS &)
{
   TR_DEBUG0(OPERATOR_TOOL,BIT_2,0,"ot: Enter EAL_get_default_datalog_before().");

   return EV_CURTP->GetDefaultDlogBefore();
}



// *********************************************************************************
// *  Function:     void EAL_set_datalog_string ( int row, int col, const char * ) *
// *                                                                               *
// *  Created:     03/11/98 for enVision++ OS by Clifford Audinet                  *
// *                                                                               *
// *  Purpose:     This function sets a string into the specified row and column.  *
// *               If the string is not of type EV_MID_DLOG_FORMAT, NULL is used.  *
// *                                                                               *
// *  Arguements:  Two integers representing row and column and a const char *     *
// *               representing the string of type EV_MID_DLOG_FORMAT to be used.  *
// *                                                                               *
// *  Returns:     void                                                            *
// *                                                                               *
// *  History:     Rev   Date      Intls  Comments                                 *
// *               ----  --------  -----  ---------------------------------------- *
// *               R6.0  03/11/98  CEA    Created.                                 *
// *                                                                               *
// *               R10   04/03/98  CEA    LTXsj20300 - Moved to R10.0.X baseline   *
// *                                      for EVX development.                     *
// *********************************************************************************

static std::pair<std::string, std::string> parse_unison_datalog_name(const char *str)
{
    std::pair<std::string, std::string> ret;
    if ((str != NULL) && (*str != '\0')) {
        char buff[8192];
        strcpy(buff, str);
        char *fmt = strrchr(buff, ':');
        if (fmt != NULL) {
            *fmt = '\0';
            fmt++;
            ret.second = fmt;
            ret.first = buff;
            if (ret.first == "LTXC_Datalog")
                ret.first = "UnisonDatalog";
            else if (ret.first == "LTXC_Summary") {
                ret.first = "UnisonDatalog";
                ret.second = "LTXC_Summary";         // tells routine below to update ASCIISummaryOnly Attribute
            }
        }
    }
    return ret;
}

void EAL_set_datalog_string ( int row, int col, const char *datalog_string, STS & )
{
    TR_DEBUG3(OPERATOR_TOOL,BIT_2,0,"ot: Enter EAL_set_datalog_string(). Row is: %d, Col is: %d, String is: %s.", row, col, EV_NS(datalog_string));

    SharedMemory::lock shmLock;
    if ( row < 0 && col < 0 ) // LTXsj22779 Dlog control not consistent ( B1) task 6362
    {                         // 8-26-98 VG
	TR_DEBUG0 (OPERATOR_TOOL,BIT_2,0,"EAL_set_datalog_string() call EV_Command(EXEC_OUTPUT_CHANGE) ");
	EV_Command(EXEC_DLMID_CHANGE ); // try this too.
	EV_Command(EXEC_OUTPUT_CHANGE); // this tells evexec that new datalog things
	return;                            // have been selected, and to open new sockets.
    }

    switch(col)
    {
     case 0 :
       if ( row > -1 )
         EV_CURTP->SetDLogFilterExpr (row, datalog_string);  
         break;

     case 1 :
     {
       if (EV_CURTP -> getSessionType() == EVX_UNISON_SESSION_TYPE) 
       {
	   bool do_clear = true;
	   if (datalog_string != NULL) {
                std::pair<std::string, std::string> info = parse_unison_datalog_name(datalog_string);
                if ((info.first.size() > 0) && (info.second.size() > 0)) {
  	   	    UTL_DatalogMethod *mid = (UTL_DatalogMethod *)TR_FindSymbol( info.first.c_str(), EV_MID_DATALOG_METHOD );
           	    if (mid != NULL) {
               		(EV_CURTP->GetUTLDlogImmediate())[row] = *mid;
                        if (info.second == "LTXC_Summary") {     // indicates LTXC_Summary:ASCII was requested,  need to enable ASCIISummaryOnly Attribute
                            int num_attributes = mid -> GetNumAttributes();
                            for (int ii = 0; ii < num_attributes; ++ii) {
                                const char *name = mid -> GetAttributeName(ii);
                                if ((name != NULL) && (strcmp(name, "ASCIISummaryOnly") == 0)) {
                                    EV_CURTP -> SetUTLDlogAttribute (row, ii, true);
                                    break;
                                }
                            }
                            info.second = "ASCII";
                        }
		    	(EV_CURTP -> GetUTLDlogFormatNames())[row].strcpy(info.second.c_str(), BASE_SHMINFO);
			do_clear = false;
		    }
		}
	    }
	   if (do_clear) 
	   {
	    	(EV_CURTP->GetUTLDlogImmediate())[row].Zap();
		EV_Command(EXEC_REMOVE_DATALOG,BaseSharedObjectPtr::SHMNULL(),row,0,0,0);
	   }
       }
       else
       {
         EVO_DLMid1d *immed = EV_CURTP->GetImmediateArray();
         if( immed != NULL )
         {
  	   EVO_DLMid *mid = (EVO_DLMid *)TR_FindSymbol( datalog_string, EV_MID_DLOG_FORMAT );
           if (mid != NULL)
  	     (*immed)[row] = *mid;
         }
       }
       break;
     }

     case 2 :
     {
       if (EV_CURTP -> getSessionType() == EVX_UNISON_SESSION_TYPE) 
       {
	   bool do_clear = true;
	   if (datalog_string != NULL) {
                std::pair<std::string, std::string> info = parse_unison_datalog_name(datalog_string);
                if ((info.first.size() > 0) && (info.second.size() > 0)) {
  	   	    UTL_DatalogMethod *mid = (UTL_DatalogMethod *)TR_FindSymbol( info.first.c_str(), EV_MID_DATALOG_METHOD );
           	    if (mid != NULL) {
               		(EV_CURTP->GetUTLDlogBuffered())[row] = *mid;
                        if (info.second == "LTXC_Summary") {     // indicates LTXC_Summary:ASCII was requested,  need to enable SummaryOnly Attribute
                            int num_attributes = mid -> GetNumAttributes();
                            for (int ii = 0; ii < num_attributes; ++ii) {
                                const char *name = mid -> GetAttributeName(ii);
                                if ((name != NULL) && (strcmp(name, "ASCIISummaryOnly") == 0)) {
                                    EV_CURTP -> SetUTLDlogAttribute (row, ii, true);
                                    break;
                                }
                            }
                            info.second = "ASCII";
                        }
		    	(EV_CURTP -> GetUTLDlogFormatNames())[row].strcpy(info.second.c_str(), BASE_SHMINFO);
			do_clear = false;
		    }
		}
	    }
	    if (do_clear)
	    {
	   	(EV_CURTP->GetUTLDlogBuffered())[row].Zap();
		EV_Command(EXEC_REMOVE_DATALOG,BaseSharedObjectPtr::SHMNULL(),row,0,0,0);
	    }
       }
       else
       {
         EVO_DLMid1d *buff = EV_CURTP->GetBufferedArray();
         if ( buff != NULL )
         {
  	   EVO_DLMid *mid = (EVO_DLMid *)TR_FindSymbol( datalog_string, EV_MID_DLOG_FORMAT );
           if (mid != NULL)
  	     (*buff)[row] = *mid;
         }
       }
       break;
     }

     default:
         TR_DEBUG0(OPERATOR_TOOL,BIT_2,0, "Oops, you picked a non-existant column.");
       break;
  }
}



// *********************************************************************************
// *  Function:    const char *EAL_get_datalog_string ( int row, int col, int )    *
// *                                                                               *
// *  Created:     03/11/98 for enVision++ OS by Clifford Audinet                  *
// *                                                                               *
// *  Purpose:     This function gets a string from the specified row and column.  *
// *                                                                               *
// *  Arguements:  Two integers representing row and column and a integer          *
// *               representing the current display mode.                          *
// *                                                                               *
// *  Returns:     A const char * representing the string of type                  *
// *               EV_MID_DLOG_FORMAT                                              *
// *                                                                               *
// *  History:     Rev   Date      Intls  Comments                                 *
// *               ----  --------  -----  ---------------------------------------- *
// *               R6.0  03/11/98  CEA    Created.                                 *
// *                                                                               *
// *               R10   04/03/98  CEA    LTXsj20300 - Moved to R10.0.X baseline   *
// *                                      for EVX development.                     *
// *********************************************************************************

const char *EAL_get_datalog_string ( int row, int col, int displayMode, STS & )
{
   TR_DEBUG3(OPERATOR_TOOL,BIT_2,0,"ot: Enter EAL_get_datalog_string(). Row is: %d, Col is: %d, Display Mode is: %d.", row, col, displayMode);

  SharedMemory::lock shmLock;

  switch(col)
  {
     case 0 :
        if ( row > -1 )
            {
                const Expr *what = EV_CURTP->GetDLogFilterExpr (row); /* for ExprTool, etc. */
                if ( what )
                    return what->DisplayCell( (ev_ExprDisplayMode)displayMode )?what->DisplayCell( (ev_ExprDisplayMode)displayMode ):"";                    
            }
	break;

     case 1 :
     {
       if (EV_CURTP -> getSessionType() == EVX_UNISON_SESSION_TYPE) {
           UTL_DatalogMethod *dlmid = (EV_CURTP->GetUTLDlogImmediate())[row].dref();
           if (dlmid != NULL) {
		const char *fmt_name = (EV_CURTP -> GetUTLDlogFormatNames())[row].dref();
		if ((fmt_name != NULL) && (dlmid -> GetName() != NULL)) {
		    static char Ibuff[8192];
		    sprintf(Ibuff, "%s:%s", dlmid -> GetName(), fmt_name);
		    return Ibuff;
		}
           }
       }
      else {
           EVO_DLMid1d *immed = EV_CURTP->GetImmediateArray();
           if( immed != NULL ) {
        	   if (!(*immed)[row].IsNull()) {
        	       TR_DEBUG1(OPERATOR_TOOL,BIT_2,0,"ot: In EAL_get_datalog_string(). String returned for column 1: %s.", EV_NS((*immed)[row].dref()->GetName()));
        	       return ((*immed)[row].dref()->GetName() )?((*immed)[row].dref()->GetName() ):"";
        	   }
           }
      }
     }
     break;

     case 2 :
     {
       if (EV_CURTP -> getSessionType() == EVX_UNISON_SESSION_TYPE) {
           UTL_DatalogMethod *dlmid = (EV_CURTP->GetUTLDlogBuffered())[row].dref();
           if (dlmid != NULL) {
		const char *fmt_name = (EV_CURTP -> GetUTLDlogFormatNames())[row].dref();
		if ((fmt_name != NULL) && (dlmid -> GetName() != NULL)) {
		    static char Bbuff[8192];
		    sprintf(Bbuff, "%s:%s", dlmid -> GetName(), fmt_name);
		    return Bbuff;
		}
           }
      }
      else {
           EVO_DLMid1d *buff = EV_CURTP->GetBufferedArray();
           if ( buff != NULL ) {
        	   if (!(*buff)[row].IsNull()) {
        	       TR_DEBUG1(OPERATOR_TOOL,BIT_2,0,"ot: In EAL_get_datalog_string(). String returned for column 2: %s.", EV_NS((*buff)[row].dref()->GetName()));
        	       return((*buff)[row].dref()->GetName() )?((*buff)[row].dref()->GetName() ):"";
        	   }
           }
       }
     }
     break;
     case 100 : // File Destination
     case 101 : // Printer Destination
     case 102 : // Dataviewer Destination
     case 103 : // Socket Destination
     {
         if (EV_CURTP -> getSessionType() == EVX_UNISON_SESSION_TYPE) {
             UTL_DatalogMethod *dlmid = (EV_CURTP->GetUTLDlogImmediate())[row].dref();
             if (dlmid == NULL)
                 dlmid = (EV_CURTP->GetUTLDlogBuffered())[row].dref();
             if (dlmid != NULL)  {
                 const char *fmt_name = (EV_CURTP -> GetUTLDlogFormatNames())[row].dref();
                 if ((fmt_name != NULL) && (dlmid -> GetDestinationDisable(fmt_name, col-100)))
                     return "disabled";     // We only return disabled when the Method explictly returns the condition
             }
         }
         return "enabled";
     }
     break;

     default:
       TR_DEBUG0(OPERATOR_TOOL,BIT_2,0,"Oops, you picked a non-existant column.");
       break;
  }
  return "";
}



// *********************************************************************************
// *  Function:    int EAL_get_num_datalogs()                                      *
// *                                                                               *
// *  Created:     03/11/98 for enVision++ OS by Clifford Audinet                  *
// *                                                                               *
// *  Purpose:     This function returns the number of datalogs currently          *
// *               available.  The default is 20 ( 0-19 ).                         *
// *                                                                               *
// *  Arguements:  None.                                                           *
// *                                                                               *
// *  Returns:     An integer representing the number of datalogs currently        *
// *               available.                                                      *
// *                                                                               *
// *  History:     Rev   Date      Intls  Comments                                 *
// *               ----  --------  -----  ---------------------------------------- *
// *               R6.0  03/11/98  CEA    Created.                                 *
// *                                                                               *
// *               R10   04/03/98  CEA    LTXsj20300 - Moved to R10.0.X baseline   *
// *                                      for EVX development.                     *
// *********************************************************************************

int EAL_get_num_datalogs( STS &)
{
  TR_DEBUG0(OPERATOR_TOOL,BIT_2,0,"ot: Enter EAL_get_num_datalogs().");

  int number_of_datalogs = 10;

  if( EV_MAX_DLOG_FUNC > 20 )
    number_of_datalogs = EV_MAX_DLOG_FUNC;
  
  TR_DEBUG1(OPERATOR_TOOL,BIT_2,0,"ot: In EAL_get_num_datalogs(). Number of Datalogs is: %d", number_of_datalogs);

  return number_of_datalogs;
}



int EAL_get_num_dlog_format ( STS & )
{
    TR_DEBUG0(OPERATOR_TOOL,BIT_2,0,"ot: EAL_get_num_dlog_format");
    SharedMemory::lock shmLock;
    if (EV_CURTP -> getSessionType() == EVX_UNISON_SESSION_TYPE) {
    	int number_of_objects = 0,index = 0;
    	BaseSymbol *active_object_list[MAX_EV_OBJECTS];
    	number_of_objects = EV_GetObjectPtrList( active_object_list, MAX_EV_OBJECTS, EV_MID_DATALOG_METHOD, NULL, (boolean)FALSE );
	int nformats = 0;
	for (int ii = 0; ii < number_of_objects; ii++) {
	    UTL_DatalogMethod *dlm = (UTL_DatalogMethod *)active_object_list[ii];
	    if (dlm != NULL)
	    	nformats += dlm -> GetNumFormats();
	}
	return nformats;
    }
    return TR_GetNumOfNames( EV_MID_DLOG_FORMAT );
}



const char *EAL_get_dlog_format( int number, STS & )
{
    int number_of_objects = 0,index = 0;
    BaseSymbol *active_object_list[MAX_EV_OBJECTS];

    SharedMemory::lock shmLock;
    ev_type SearchType = (EV_CURTP -> getSessionType() == EVX_UNISON_SESSION_TYPE) ? EV_MID_DATALOG_METHOD : EV_MID_DLOG_FORMAT;
    number_of_objects = EV_GetObjectPtrList( active_object_list, MAX_EV_OBJECTS, 
        SearchType, NULL, (boolean)FALSE );
    if (EV_CURTP -> getSessionType() == EVX_UNISON_SESSION_TYPE) {
						// fluff the list up to match the number of formatters
	int act_index = 0;
	for (int ii = 0; ii < number_of_objects; ii++) {
	    UTL_DatalogMethod *dlm = (UTL_DatalogMethod *)active_object_list[ii];
	    if ((dlm != NULL) && (dlm -> GetName() != NULL)) {
	    	int nformats = dlm -> GetNumFormats();
		int offs = number - act_index;
		if ((offs >= 0) && (offs < nformats)) {
		    const char *fmt_name = dlm -> GetFormatName(offs);
		    if (fmt_name != NULL) {
		    	char buff[8192];
		    	sprintf(buff, "%s:%s", dlm -> GetName(), fmt_name);
			return EV_Buffer::Submit(buff);
		    }
		    return "";
		}
		act_index += nformats;
	    }
	}
	return "";
    }

    if ((number >= 0) && (number < number_of_objects) && (active_object_list[number] != NULL) && (active_object_list[number]->GetName() != NULL))
      return active_object_list[number]->GetName();

    return "";
}

int EAL_get_num_dlog_attributes ( int column, STS & )
{
    UTL_DatalogMethod *dlmid = NULL;
    SharedMemory::lock shmLock;
    if (!(EV_CURTP->GetUTLDlogImmediate())[column].IsNull())
        dlmid = (EV_CURTP->GetUTLDlogImmediate())[column].dref();
    else if (!(EV_CURTP->GetUTLDlogBuffered())[column].IsNull())
        dlmid = (EV_CURTP->GetUTLDlogBuffered())[column].dref();
    
    if (dlmid)
        return dlmid -> GetNumAttributes();
    return 0;
}

const char *EAL_get_dlog_attribute_string ( int column, int attribute, STS & )
{
    UTL_DatalogMethod *dlmid = NULL;
    SharedMemory::lock shmLock;
    if (!(EV_CURTP->GetUTLDlogImmediate())[column].IsNull())
        dlmid = (EV_CURTP->GetUTLDlogImmediate())[column].dref();
    else if (!(EV_CURTP->GetUTLDlogBuffered())[column].IsNull())
        dlmid = (EV_CURTP->GetUTLDlogBuffered())[column].dref();

    TR_DEBUG3(OPERATOR_TOOL,BIT_2,0,"EAL_get_dlog_attribute_string (%d,%d) %X", 
	      column, attribute, dlmid );
    
    if (dlmid)
    {
        const char *name = dlmid -> GetAttributeName(attribute);
        bool value = EV_CURTP -> GetUTLDlogAttribute (column, attribute);
        char buffer[256];
        if (name)
            sprintf (buffer, "%s:%s", name, (value ? "Enabled" : "Disabled"));
        else 
            *buffer = '\0';
        return EV_Buffer::Submit(buffer);
    }
    return "";  //148615 return a value when dlmid is NULL
}

extern void EAL_set_dlog_attribute ( int column, int attribute, bool value, STS & )
{
     UTL_DatalogMethod *dlmid = NULL;
     SharedMemory::lock shmLock;
     EV_CURTP -> SetUTLDlogAttribute (column, attribute, value);
}

// =================================================================================
// =                                                                               =
// =                         External Interface Method Setup                       =
// =                                                                               =
// =================================================================================

// *********************************************************************************
// *  Function:    void EAL_delete_EIM ( const char *, const char * )              *
// *                                                                               *
// *  Created:     03/16/98 for enVision++ OS by Clifford Audinet                  *
// *                                                                               *
// *  Purpose:     This function deletes the selected EIM from the current External*
// *               Interface object.                                               *
// *                                                                               *
// *  Arguements:  A const char * representing the current EIM object and a const  *
// *               char * representing the EIM to delete from the current object.  *
// *                                                                               *
// *  Returns:     void.                                                           *
// *                                                                               *
// *  History:     Rev   Date      Intls  Comments                                 *
// *               ----  --------  -----  ---------------------------------------- *
// *               R6.0  03/16/98  CEA    Created.                                 *
// *                                                                               *
// *               R10   04/03/98  CEA    LTXsj20300 - Moved to R10.0.X baseline   *
// *                                      for EVX development.                     *
// *********************************************************************************

void EAL_delete_EIM ( const char *current_externalInterface_babe, const char *delete_this_externalInterface_babe, STS & )
{
  SharedMemory::lock shmLock;

  EVO_ExtIntf *externalInterface_babe_obj = ( EVO_ExtIntf* )TR_FindSymbol( current_externalInterface_babe, EV_EXTINTF );
    
  if ( externalInterface_babe_obj != NULL && ( delete_this_externalInterface_babe != NULL || delete_this_externalInterface_babe[0] != '\0')) {
    externalInterface_babe_obj->DeleteName ( delete_this_externalInterface_babe );
  }
}



// *********************************************************************************
// *  Function:    int EAL_get_num_EIM_objects()                                   *
// *                                                                               *
// *  Created:     03/16/98 for enVision++ OS by Clifford Audinet                  *
// *                                                                               *
// *  Purpose:     This function gets the number of available EIM objects from the *
// *               current test program.                                           *
// *                                                                               *
// *  Arguements:  None.                                                           *
// *                                                                               *
// *  Returns:     An integer representing the number of EIM objects currently     *
// *               available.                                                      *
// *                                                                               *
// *  History:     Rev   Date      Intls  Comments                                 *
// *               ----  --------  -----  ---------------------------------------- *
// *               R6.0  03/16/98  CEA    Created.                                 *
// *                                                                               *
// *               R10   04/03/98  CEA    LTXsj20300 - Moved to R10.0.X baseline   *
// *                                      for EVX development.                     *
// *********************************************************************************

int EAL_get_num_EIM_objects( STS & )
{
  SharedMemory::lock shmLock;

  return TR_GetNumOfNames( EV_EXTINTF );
}



// *********************************************************************************
// *  Function:    const char *EAL_get_EIM_object( int )                           *
// *                                                                               *
// *  Created:     03/16/98 for enVision++ OS by Clifford Audinet                  *
// *                                                                               *
// *  Purpose:     This function gets the EIM object specified by the array index  *
// *               returned by EAL_get_num_objects().                              *
// *                                                                               *
// *  Arguements:  An integer representing the array index of the current EIM      *
// *               object to get.                                                  *
// *                                                                               *
// *  Returns:     A const char * representing the name of the EIM object to be    *
// *               returned.                                                       *
// *                                                                               *
// *  History:     Rev   Date      Intls  Comments                                 *
// *               ----  --------  -----  ---------------------------------------- *
// *               R6.0  03/16/98  CEA    Created.                                 *
// *                                                                               *
// *               R10   04/03/98  CEA    LTXsj20300 - Moved to R10.0.X baseline   *
// *                                      for EVX development.                     *
// *********************************************************************************

const char *EAL_get_EIM_object( int number, STS & )
{
  SharedMemory::lock shmLock;

  //int number_of_objects = 0;
  int index = 0;
  BaseSymbol *active_object_list[MAX_EV_OBJECTS];

  for( index = 0; index < MAX_EV_OBJECTS; index++ )
    active_object_list[index] = NULL;

  /*number_of_objects =*/ EV_GetObjectPtrList( active_object_list, MAX_EV_OBJECTS, EV_EXTINTF, NULL, (boolean)FALSE );

  if( active_object_list[number] != NULL )
    return active_object_list[number]->GetName()?active_object_list[number]->GetName():"";
  else
    return "";

}



// *********************************************************************************
// *  Function:    int EAL_get_num_EIM_methods()                                   *
// *                                                                               *
// *  Created:     03/16/98 for enVision++ OS by Clifford Audinet                  *
// *                                                                               *
// *  Purpose:     This function gets the number of EIM methods available to the   *
// *               current test program.  These methods can be added to the        *
// *               current EIM object.                                             *
// *                                                                               *
// *  Arguements:  None                                                            *
// *                                                                               *
// *  Returns:     An integer representing the number of EIM methods availabe to   *
// *               the current test program.                                       *
// *                                                                               *
// *  History:     Rev   Date      Intls  Comments                                 *
// *               ----  --------  -----  ---------------------------------------- *
// *               R6.0  03/16/98  CEA    Created.                                 *
// *                                                                               *
// *               R10   04/03/98  CEA    LTXsj20300 - Moved to R10.0.X baseline   *
// *                                      for EVX development.                     *
// *********************************************************************************

int EAL_get_num_EIM_methods( STS & )
{
  SharedMemory::lock shmLock;

  return TR_GetNumOfNames( EV_MID_EXT_INTF );
}



// *********************************************************************************
// *  Function:    const char *EAL_get_EIM_method( int )                           *
// *                                                                               *
// *  Created:     03/16/98 for enVision++ OS by Clifford Audinet                  *
// *                                                                               *
// *  Purpose:     This function gets the EIM method specified by the array index  *
// *               returned by EAL_get_num_EIM_methods().                          *
// *                                                                               *
// *  Arguements:  An integer representing the array index of the current EIM      *
// *               method to get.                                                  *
// *                                                                               *
// *  Returns:     A const char * representing the name of the current EIM method  *
// *               to be returned.                                                 *
// *                                                                               *
// *  History:     Rev   Date      Intls  Comments                                 *
// *               ----  --------  -----  ---------------------------------------- *
// *               R6.0  03/16/98  CEA    Created.                                 *
// *                                                                               *
// *               R10   04/03/98  CEA    LTXsj20300 - Moved to R10.0.X baseline   *
// *                                      for EVX development.                     *
// *********************************************************************************

const char *EAL_get_EIM_method( int number, STS & )
{
  SharedMemory::lock shmLock;

  //int number_of_objects = 0;
  int index = 0;
  BaseSymbol *active_object_list[MAX_EV_OBJECTS];

  for( index = 0; index < MAX_EV_OBJECTS; index++ )
    active_object_list[index] = NULL;

  /*number_of_objects =*/ EV_GetObjectPtrList( active_object_list, MAX_EV_OBJECTS, EV_MID_EXT_INTF, NULL, (boolean)FALSE );

  if( active_object_list[number] != NULL )
    return active_object_list[number]->GetName()?active_object_list[number]->GetName():"";
  else
    return "";
}



// *********************************************************************************
// *  Function:    void EAL_insert_EIM ( const char *, const char * )              *
// *                                                                               *
// *  Created:     03/16/98 for enVision++ OS by Clifford Audinet                  *
// *                                                                               *
// *  Purpose:     This function inserts the selected EIM method.                  *
// *                                                                               *
// *  Arguements:  A const char * representing the current EIM object in which to     *
// *               insert the method.  A const char * representing the EIM method  *
// *               to be inserted.                                                 *
// *                                                                               *
// *  Returns:     void.                                                           *
// *                                                                               *
// *  History:     Rev   Date      Intls  Comments                                 *
// *               ----  --------  -----  ---------------------------------------- *
// *               R6.0  03/16/98  CEA    Created.                                 *
// *                                                                               *
// *               R10   04/03/98  CEA    LTXsj20300 - Moved to R10.0.X baseline   *
// *                                      for EVX development.                     *
// *********************************************************************************

void EAL_insert_EIM ( const char *current_externalInterface_babe, const char *insert_this_externalInterface_babe, STS & )
{
  SharedMemory::lock shmLock;
  boolean name_exist= ev_False;
  int number_of_methods = 0;

  EVO_ExtIntf *externalInterface_babe_obj = ( EVO_ExtIntf* )TR_FindSymbol( current_externalInterface_babe, EV_EXTINTF );

  if ( externalInterface_babe_obj )
  {
      Chrptr1dArray* extIntf_list = externalInterface_babe_obj->GetNameList();
      if (extIntf_list != NULL)
      {
	  number_of_methods = extIntf_list->LargestDefined();
	  number_of_methods++;
	  for (int i=0; i < number_of_methods; i++)
	  {
	      if (!strcmp ( ( char* )(*extIntf_list)[i].GetString(), insert_this_externalInterface_babe))
	      {
		  name_exist = ev_True;
		  break;
	      }
	  }
	  if (name_exist == FALSE)
	      externalInterface_babe_obj->InsertName (( const char* )insert_this_externalInterface_babe );
      }
  }
}



// *********************************************************************************
// *  Function:    int EAL_get_num_current_EIM_methods( const char *)              *
// *                                                                               *
// *  Created:     03/16/98 for enVision++ OS by Clifford Audinet                  *
// *                                                                               *
// *  Purpose:     This function gets the number of EIM methods associated with    *
// *               current EIM object.                                             *
// *                                                                               *
// *  Arguements:  A const char * resenting the current EIM object.                *
// *                                                                               *
// *  Returns:     An integer representing the number of EIM methods availble in   *
// *               the current EIM object.                                         *
// *                                                                               *
// *  History:     Rev   Date      Intls  Comments                                 *
// *               ----  --------  -----  ---------------------------------------- *
// *               R6.0  03/16/98  CEA    Created.                                 *
// *                                                                               *
// *               R10   04/03/98  CEA    LTXsj20300 - Moved to R10.0.X baseline   *
// *                                      for EVX development.                     *
// *********************************************************************************

int EAL_get_num_current_EIM_methods( const char *current_EIM_object_name, STS & )
{
  EVO_ExtIntf *current_external_intf_object = NULL;
  Chrptr1dArray *external_intf_list = NULL;
  int number_of_methods = 0;

  SharedMemory::lock shmLock;

  if ( current_EIM_object_name != NULL )
  {
     if ( TR_SymbolExists ( ( char * )current_EIM_object_name )) // name exist
       current_external_intf_object = (EVO_ExtIntf*) TR_FindSymbol( current_EIM_object_name, EV_EXTINTF );
     else
       current_external_intf_object = new(BASE_SHMINFO) EVO_ExtIntf( ( const char * )current_EIM_object_name );
  }
  else if ( current_external_intf_object == NULL )
     current_external_intf_object = new(BASE_SHMINFO) EVO_ExtIntf ();

  external_intf_list = current_external_intf_object->GetNameList(); // Populate method names into list
  if (external_intf_list != NULL)
  {
      number_of_methods = external_intf_list->LargestDefined(); // Returns the last index occupied...we hope
      number_of_methods++; // Add one to index returned for proper number of methods, i.e., n + 1 = number of methods

      return number_of_methods;
  }
  else
      return 0;
}



// *********************************************************************************
// *  Function:    const char *EAL_get_EIM_selected( const char *, int )           *
// *                                                                               *
// *  Created:     03/16/98 for enVision++ OS by Clifford Audinet                  *
// *                                                                               *
// *  Purpose:     This function gets the selected EIM method from the current EIM *
// *               object.                                                         *
// *                                                                               *
// *  Arguements:  A const char * resenting the current EIM object and an integer  *
// *               representing the EIM method selected.                           *
// *                                                                               *
// *  Returns:     A const char * representing the name of the selected EIM method.*
// *                                                                               *
// *  History:     Rev   Date      Intls  Comments                                 *
// *               ----  --------  -----  ---------------------------------------- *
// *               R6.0  03/16/98  CEA    Created.                                 *
// *                                                                               *
// *               R10   04/03/98  CEA    LTXsj20300 - Moved to R10.0.X baseline   *
// *                                      for EVX development.                     *
// *********************************************************************************

const char *EAL_get_EIM_selected( const char *current_EIM_object_name , int number, STS & )
{
  EVO_ExtIntf *current_external_intf_object = NULL;
  Chrptr1dArray *external_intf_list = NULL;
  int number_of_methods = 0;

  SharedMemory::lock shmLock;

  if ( current_EIM_object_name != NULL )
  {
     if ( TR_SymbolExists ( ( char * )current_EIM_object_name )) // name exist
       current_external_intf_object = (EVO_ExtIntf*) TR_FindSymbol( current_EIM_object_name, EV_EXTINTF );
     else
       current_external_intf_object = new(BASE_SHMINFO) EVO_ExtIntf( ( const char * )current_EIM_object_name );
  }
  else if ( current_external_intf_object == NULL )
     current_external_intf_object = new(BASE_SHMINFO) EVO_ExtIntf ();

  external_intf_list = current_external_intf_object->GetNameList(); // Populate method names into list
  if (external_intf_list != NULL)
  {
      number_of_methods = external_intf_list->LargestDefined(); // Returns the last index occupied...we hope
      number_of_methods++; // Add one to index returned for proper number of methods, i.e., n + 1 = number of methods

      if( number_of_methods > 0 )
      {
	  return ( const char* )(*external_intf_list)[number].GetString()?( const char* )(*external_intf_list)[number].GetString():"";
      }
      else
	  return "";
  }
  else
      return "";
}


// *********************************************************************************
// *  Function:    void EAL_set_EIM_current_object ( const char * )                *
// *                                                                               *
// *  Created:     07/07/98 for enVision++ OS by Jim Panopulos                     *
// *                                                                               *
// *  Purpose:     This function sets the selected EIM object to the current       *
// *               object.                                      .                  *
// *                                                                               *
// *  Arguements:  A const char * representing the EIM object to be set as current *
// *               EIM object.                                                     +
// *               STS object for error status.                                    *
// *                                                                               *
// *  Returns:     void.                                                           *
// *                                                                               *
// *  History:     Rev   Date      Intls  Comments                                 *
// *               ----  --------  -----  ---------------------------------------- *
// *               R10   07/73/98  JCP     Created.                                *
// *                                                                               *
// *********************************************************************************

void EAL_set_EIM_current_object ( const char *current_EIM_object_name, STS &sts )
{
  EVO_ExtIntf *current_external_intf_object = NULL;
  SharedMemory::lock shmLock;


  if ( current_EIM_object_name != NULL && current_EIM_object_name[0] != '\0') {
    if ( TR_SymbolExists ((char *)current_EIM_object_name)) // name exist
      current_external_intf_object = (EVO_ExtIntf*) TR_FindSymbol( current_EIM_object_name, EV_EXTINTF );
    else {
      sts.error(STS_ERROR,"%s is not a valid EIM Object.", EV_NS(current_EIM_object_name));
      return;
    }
     
    if(current_external_intf_object != NULL) {
      EV_CURTP->SetActiveExtIntf ((BaseSymbol*) current_external_intf_object);
      EV_CURTP->EVXStateNotification(EVX_PROGRAM_EIM_CHANGE,current_EIM_object_name);
   }
    else 
        return;
  }
  else {
    sts.error(STS_ERROR,"EIM Object Name cannot be NULL");
    return;
  }
}


// *********************************************************************************
// *  Function:   const char* EAL_get_EIM_current_object( )                        *
// *                                                                               *
// *  Created:     07/07/98 for enVision++ OS by Jim Panopulos                     *
// *                                                                               *
// *  Purpose:     This function returns the name of  the Active EIM Object.       *
// *                                                                               *
// *  Arguements:  STS object for error status.                                    *
// *                                                                               *
// *  Returns:     The name of the Active EIM object.                              *
// *                                                                               *
// *  History:     Rev   Date      Intls  Comments                                 *
// *               ----  --------  -----  ---------------------------------------- *
// *               R10   07/73/98  JCP     Created.                                *
// *                                                                               *
// *********************************************************************************

const char * EAL_get_EIM_current_object(STS &sts )
{
  SharedMemory::lock shmLock;    // get semaphore
  EVO_ExtIntf *active_object = (EVO_ExtIntf *)EV_CURTP->GetActiveExtIntf();
  
  if(active_object != NULL)
    return active_object->GetName()?active_object->GetName():"";
  else {
    sts.error(STS_ERROR,"ActiveExtIntf is NULL");
    return "";
  }
}

// *********************************************************************************
// *  Function:  void EAL_get_EIM_current_methods()                                *
// *                                                                               *
// *  Created:     07/07/98 for enVision++ OS by Jim Panopulos                     *
// *                                                                               *
// *  Purpose:     This function returns an array of the names of the current      *
// *               EIM object methods.                                     .       *
// *                                                                               *
// *  Arguements:  char ** to hold then method names.                              *
// *               STS object for error status.                                    *
// *                                                                               *
// *  Returns:     The name of the Active EIM object.                              *
// *                                                                               *
// *  History:     Rev   Date      Intls  Comments                                 *
// *               ----  --------  -----  ---------------------------------------- *
// *               R10   07/73/98  JCP     Created.                                *
// *                                                                               *
// *********************************************************************************

void EAL_get_EIM_current_methods(char ** method_names, STS &sts)
{
  // fprintf(stderr, "EAL_get_current_EIM_methods at beginning\n");  // jp
  SharedMemory::lock shmLock;    // get semaphore
  EVO_ExtIntf *active_eims = (EVO_ExtIntf *)EV_CURTP->GetActiveExtIntf();
  if(active_eims == NULL) {
    sts.error(STS_ERROR,"ActiveExtIntf is NULL");
    return;
  }

  Chrptr1dArray* extIntf_list = NULL;
  extIntf_list = active_eims->GetNameList();
  if(extIntf_list == NULL) {
    sts.error(STS_ERROR,"ExtIntfList is NULL");
    return;
  }

  int len = extIntf_list->LargestDefined() + 1;
  // fprintf(stderr, "Num of EIM methods is %d\n", len);  // jp
  for (int ii=0; ii<len; ii++) {
    strcpy(method_names[ii], EV_NS((char *)(*extIntf_list)[ii].GetString()));
    // fprintf(stderr, "method_names[%d] = %s\n", ii, method_names[ii]);
  }
}



// *********************************************************************************
// *  Function:  void EAL_delete_eim_object( const char *current_EIM_object_name,  *
// *                                         STS &sts)                             *
// *                                                                               *
// *  Created:     08/13/99 for enVision++ OS by Jim Panopulos                     *
// *                                                                               *
// *  Purpose:     This function deletes the given EIM object from shared memory.  *
// *                                                                               *
// *  Arguements:  char * the object name to be deleted.                           *
// *               STS object for error status.                                    *
// *                                                                               *
// *  Returns:     The name of the Active EIM object.                              *
// *                                                                               *
// *  History:     Rev   Date      Intls  Comments                                 *
// *               ----  --------  -----  ---------------------------------------- *
// *               R10   08/13/99  JCP     Created.                                *
// *                                                                               *
// *********************************************************************************

void EAL_delete_EIM_object( const char *current_EIM_object_name, STS &sts)
{
  int number_of_methods = EAL_get_num_current_EIM_methods(current_EIM_object_name, sts);

  if(number_of_methods > 0) { //delete all methods inside the object
    for(int index=0; index<number_of_methods; index++) {
      //This will delete the method in location 0.  All other merthods move in to fill.
      //So keep deleting the method in location 0 until all methods are deleted.
      char * method_name = (char *) EAL_get_EIM_selected(current_EIM_object_name, 0, sts);
      if((method_name != NULL) && (*method_name != '\0')) {
	EAL_delete_EIM(current_EIM_object_name, method_name, sts);
      }
    }
  }
  // delete the EIM object
  {
    SharedMemory::lock shmLock;
    if ( TR_SymbolExists ( ( char * )current_EIM_object_name )) { // name exist
      EVO_ExtIntf *current_external_intf_object = (EVO_ExtIntf*) TR_FindSymbol( current_EIM_object_name, EV_EXTINTF );
      
      //set ActiveExtIntf to NULL if it is the current_ext_intf_object (highlighted in Window)
      if(EV_CURTP ->GetActiveExtIntf() == (BaseSymbol *) current_external_intf_object) 
          EV_CURTP -> SetActiveExtIntf(NULL);

      current_external_intf_object->Destruct();
    }
  }
}


// =================================================================================
// =                                                                               =
// =                                  Summary                                      =
// =                                                                               =
// =================================================================================

// *********************************************************************************
// *  Function:    boolean EAL_get_summary( EVX_SUMMARY_TYPE, STS )                *
// *                                                                               *
// *  Created:     07/21/98 for enVision++ OS by Clifford Audinet                  *
// *                                                                               *
// *  Purpose:     This function get the current state of the Summary settings.    *
// *                                                                               *
// *  Arguements:  An enum of type EVX_SUMMARY_TYPE and a reference to STS.        *
// *                                                                               *
// *  Returns:     Returns the state of the settings via a boolean variable.       *
// *                                                                               *
// *  History:     Rev   Date      Intls  Comments                                 *
// *               ----  --------  -----  ---------------------------------------- *
// *               R10   07/21/98  CEA    LTXsj22145 - Created.                    *
// *                                                                               *
// *********************************************************************************

boolean EAL_get_summary( EVX_SUMMARY_TYPE summary_type, STS &sts )
{
  SharedMemory::lock shmLock;

  switch( summary_type )
  {
    case EVX_UpdateFinal :
      return EV_CURTP->GetUpdateFinal();

    case EVX_UpdateBreakout :
      return EV_CURTP->GetUpdateBreakout();

    case EVX_ClearPartial :
      return EV_CURTP->GetClearPartial();

    case EVX_ClearFinal :
      return EV_CURTP->GetClearFinal();

    default :
      sts.error(STS_ERROR,"An unknown or incompatible type was used.  Please use a type compatible with EVX_SUMMARY_TYPE.");
      break;
  }
  return False;   //Added for Insure++
}


// *********************************************************************************
// *  Function:    boolean EAL_set_summary( EVX_SUMMARY_TYPE, boolean, STS )       *
// *                                                                               *
// *  Created:     07/21/98 for enVision++ OS by Clifford Audinet                  *
// *                                                                               *
// *  Purpose:     This function get the current state of the Summary settings.    *
// *                                                                               *
// *  Arguements:  An enum of type EVX_SUMMARY_TYPE, a boolean representing the    *
// *               state to set, and a reference to STS.                           *
// *                                                                               *
// *  Returns:     void.                                                           *
// *                                                                               *
// *  History:     Rev   Date      Intls  Comments                                 *
// *               ----  --------  -----  ---------------------------------------- *
// *               R10   07/21/98  CEA    LTXsj22145 - Created.                    *
// *                                                                               *
// *********************************************************************************

void EAL_set_summary( EVX_SUMMARY_TYPE summary_type, boolean state, STS &sts )
{
  SharedMemory::lock shmLock;

  switch( summary_type )
  {
    case EVX_UpdateFinal :
      EV_CURTP->SetUpdateFinal( state );
      break;

    case EVX_UpdateBreakout :
      EV_CURTP->SetUpdateBreakout( state );
      break;

    case EVX_ClearPartial :
      EV_CURTP->SetClearPartial( state );
      break;

    case EVX_ClearFinal :
      EV_CURTP->SetClearFinal( state );
      break;

    default :
      sts.error(STS_ERROR,"An unknown or incompatible type was used.  Please use a type compatible with EVX_SUMMARY_TYPE.");
      break;
  }
}

void EAL_set_summary_type( EVX_SUMMARY_QA_PROD summary_type, STS &sts )
{
   SharedMemory::lock shmLock; 

  switch( summary_type )
  {
  case EVX_ILQA_SUMMARY :
      EV_CURTP->setSummaryType(ILQA_TYPE);
      break;

    case EVX_PROD_SUMMARY :
      EV_CURTP->setSummaryType(PRODUCTION_TYPE);
      break;

    case EVX_COMPLETE_SUMMARY :
      EV_CURTP->setSummaryType(COMBINED_TYPE);
      break;

    default :
      sts.error(STS_ERROR,"An unknown or incompatible type was used.  Please use a type compatible with EVX_SUMMARY_QA_PROD.");
      break;
  }
}


void EAL_output_partial_summary(STS &)
{
  SharedMemory::lock shmLock;

  EV_Command(EXEC_SUMMARY,BaseSharedObjectPtr::SHMNULL(),EV_OUTPUT_PARTIAL,0,0,0);
}

void EAL_output_final_summary(bool instanceExecution, STS &)
{
  SharedMemory::lock shmLock;

  EV_Command(EXEC_SUMMARY,BaseSharedObjectPtr::SHMNULL(),EV_OUTPUT_FINAL,0,0,(instanceExecution)?1:0);
}

void EAL_clear_partial_summary(STS &)
{
  SharedMemory::lock shmLock;

  EV_Command(EXEC_SUMMARY,BaseSharedObjectPtr::SHMNULL(),EV_CLEAR_PARTIAL,0,0,0);
}

void EAL_clear_final_summary(STS &)
{
  SharedMemory::lock shmLock;

  EV_Command(EXEC_SUMMARY,BaseSharedObjectPtr::SHMNULL(),EV_CLEAR_FINAL,0,0,0);
}

void EAL_setLotTypeSummary( EVX_LOT_TYPE_SUMMARY the_type, STS& )
{
   SharedMemory::lock shmLock;
   EV_CURTP->setLotTypeSummary( the_type );
}

EVX_LOT_TYPE_SUMMARY EAL_getLotTypeSummary( STS& )
{
   SharedMemory::lock shmLock;
   return EV_CURTP->getLotTypeSummary();
}

// =================================================================================
// =                                                                               =
// =                                  TestID Setup                                 =
// =                                                                               =
// =================================================================================


const char *EAL_get_testID(EVX_TESTID_TYPE testID, STS &sts)
{
  SharedMemory::lock shmLock;

  switch(testID)
  {
    case EVX_CurrentTestID :
      return EV_CURTP->GetTestId();

    case EVX_MajorID :
      return EV_CURTP->GetMajorId();

    case EVX_MinorID :
      return EV_CURTP->GetMinorId();

    case EVX_TestIDConcatStr :
      return EV_CURTP->GetConcatString();

    case EVX_GeneratorStr :
      return EV_CURTP->GetGeneratorString();

    default :
      sts.error(STS_ERROR,"An unknown or incompatible type was used.  Please use a type compatible with EVX_TESTID_TYPE.");
      break;
  }
  return "";     //Added for Insure++
}



void EAL_set_testID(EVX_TESTID_TYPE testID, const char *set_testID, STS &sts)
{
  SharedMemory::lock shmLock;

  switch(testID)
  {
    case EVX_MajorID :
      EV_CURTP->SetMajorId(set_testID);
      break;

    case EVX_MinorID :
      EV_CURTP->SetMinorId(set_testID);
      break;

    case EVX_TestIDConcatStr :
      EV_CURTP->SetConcatString(set_testID);
      break;

    case EVX_GeneratorStr :
      EV_CURTP->SetGeneratorString(set_testID);
      break;

    default :
      sts.error(STS_ERROR,"An unknown or incompatible type was used.  Please use a type compatible with EVX_TESTID_TYPE.");
      break;
  }
}


int EAL_get_testID_int(EVX_TESTID_INT_TYPE testID, STS &sts)
{
  SharedMemory::lock shmLock;

  switch(testID)
  {
    case EVX_CurrentIntTestID :
      return EV_CURTP->GetTestIdInt();

    case EVX_IntMajorID :
      return EV_CURTP->GetMajorIdInt();

    case EVX_IntMinorID :
      return EV_CURTP->GetMinorIdInt();

    case EVX_NextMajorIDdefault :
      return EV_CURTP->GetNextMajorIdDefault();

    case EVX_GetMajorIDdefault :
      return EV_CURTP->GetMajorIdDefault();

    default :
      sts.error(STS_ERROR,"An unknown or incompatible type was used.  Please use a type compatible with EVX_TESTID_INT_TYPE.");
      break;
  }
  return -1;    //Added for Insure++
}


void EAL_set_testID_int(EVX_TESTID_INT_TYPE testID, int set_int_testID, STS &sts)
{
  SharedMemory::lock shmLock;

  switch(testID)
  {
    case EVX_IntMajorID :
      EV_CURTP->SetMajorId(set_int_testID);
      break;

    case EVX_IntMinorID :
      EV_CURTP->SetMinorId(set_int_testID);

    case EVX_NextMajorIDdefault :
      EV_CURTP->SetNextMajorIdDefault(set_int_testID);

    default :
      sts.error(STS_ERROR,"An unknown or incompatible type was used.  Please use a type compatible with EVX_TESTID_INT_TYPE.");
      break;
  }
}


void EAL_format_next_major_ID_default(char *buffer, int buffer_len, STS &)
{
  SharedMemory::lock shmLock;

  EV_CURTP->FormatNextMajorIdDefault(buffer, buffer_len);
}


EVX_TESTID_DATATYPE EAL_get_major_ID_type(STS &sts)
{
  SharedMemory::lock shmLock;

  EVX_TESTID_DATATYPE data_type;
  ev_TestId::DataType testID_localDataType = EV_CURTP->GetMajorIdType();

  switch(testID_localDataType)
  {
    case ev_TestId::IsInteger :
      data_type = EVX_Integer;
      break;

    case ev_TestId::IsString :
      data_type = EVX_String;
      break;

    case ev_TestId::IllegalDataType :
      data_type = EVX_IllegalType;
      break;

    default :
      sts.error(STS_ERROR,"An unknown or incompatible type was used.  Please use a type compatible with EVX_TESTID_DATATYPE.");
      break;
  }
  return data_type;
}


EVX_TESTID_DATATYPE EAL_get_minor_ID_type(STS &sts)
{
  SharedMemory::lock shmLock;

  EVX_TESTID_DATATYPE data_type;
  ev_TestId::DataType testID_localDataType = EV_CURTP->GetMinorIdType();

  switch(testID_localDataType)
  {
    case ev_TestId::IsInteger :
      data_type = EVX_Integer;
      break;

    case ev_TestId::IsString :
      data_type = EVX_String;
      break;

    case ev_TestId::IllegalDataType :
      data_type = EVX_IllegalType;
      break;

    default :
      sts.error(STS_ERROR,"An unknown or incompatible type was used.  Please use a type compatible with ev_TestId::DataType.");
      break;
  }
  return data_type;
}


EVX_TESTID_INTEGERMODE EAL_get_testID_mode(STS &sts)
{
  SharedMemory::lock shmLock;

  EVX_TESTID_INTEGERMODE integer_mode;
  ev_TestId::IntegerMode testID_localmode = EV_CURTP->GetMode();

  switch(testID_localmode)
  {
    case ev_TestId::Concat :
      integer_mode = EVX_Concat;
      break;

    case ev_TestId::Add :
       integer_mode = EVX_Add;
       break;

    case ev_TestId::IllegalIntegerMode :
      integer_mode = EVX_IllegalMode;
      break;

    default :
      sts.error(STS_ERROR,"An unknown or incompatible type was used.  Please use a type compatible with ev_TestId::IntegerMode.");
      break;
  }
  return integer_mode;
}


void EAL_set_testID_mode(EVX_TESTID_INTEGERMODE testID_mode, STS &sts)
{
  SharedMemory::lock shmLock;

  ev_TestId::IntegerMode testID_localmode;

  switch(testID_mode)
  {
    case EVX_Concat :
      testID_localmode = ev_TestId::Concat;
      break;

    case EVX_Add :
      testID_localmode = ev_TestId::Add;
      break;

    case EVX_IllegalMode :
      testID_localmode = ev_TestId::IllegalIntegerMode;
      break;

    default :
      sts.error(STS_ERROR,"An unknown or incompatible type was used.  Please use a type compatible with EVX_TESTID_INTEGERMODE.");
      break;
  }
  EV_CURTP->SetMode(testID_localmode); 
}



// =================================================================================
// =                                                                               =
// =                                  Operator Variables                           =
// =                                                                               =
// =================================================================================

#define EMPTY_ROW "EMPTY_OPVAR_EXPR_ROW"

static void initOpVarStruct(OpVarStruct *op_var)
{
  op_var->name = strdup( EMPTY_ROW );  // used to be ""
  op_var->value_expression = strdup("");
  op_var->value_value = strdup("");
  op_var->value_multivalue = strdup("");
  op_var->value_multirange = strdup("");
  op_var->comment = strdup("");
  op_var->direction = 0;
  op_var->mode = 0;
  op_var->internal = 0;
}

void nullOpVarStruct(OpVarStruct *op_var)
{
    op_var->name = NULL;
    op_var->value_expression = NULL;
    op_var->value_value = NULL;
    op_var->value_multivalue = NULL;
    op_var->value_multirange = NULL;
    op_var->comment = NULL;
    op_var->direction = 0;
    op_var->mode = 0;
    op_var->internal = 0;
}

// free dynamically allocated memory in OpVarStruct
// Caller is still responsible for deleting the struct itself
void freeOpVarStruct(OpVarStruct& op_var)
{
    if (op_var.name)
        free(op_var.name);
    op_var.name = nullptr;
    if (op_var.value_expression)
        free(op_var.value_expression);
    op_var.value_expression = nullptr;
    if (op_var.value_value)
        free(op_var.value_value);
    op_var.value_value = nullptr;
    if (op_var.value_multivalue)
        free(op_var.value_multivalue);
    op_var.value_multivalue = nullptr;
    if (op_var.value_multirange)
        free(op_var.value_multirange);
    op_var.value_multirange = nullptr;
    if (op_var.comment)
        free(op_var.comment);
    op_var.comment = nullptr;
    op_var.direction = 0;
    op_var.mode = 0;
    op_var.internal = 0;
}

// insert a row before opvar "name" or row rowID.
void EAL_insert_OpVar(const char *name, STS &)
{
  SharedMemory::lock shmLock;
  TR_DEBUG1(ENVIF, BIT_8, 0, "EAL_insert_OpVar(%s) ", EV_NS(name));
  int nn = 0, ovs;
  EVO_Option *option = NULL;
  EVO_OptionArray *option_array = EV_CURTP->GetOptionArray();  //Get a pointer to the Test Option array
  if ( option_array )
    {
      nn = option_array->GetSize(); // Get all the rows from Option Array
      for ( ovs = 0; ovs < nn; ovs++ ) // seach for the one named...
	{
	  if (!(*option_array )[ovs].IsNull())
	    {
	      option = (*option_array)[ovs].dref();    // cast to TO
	      if (option != NULL)                      // this should more-or-less ALWAYS work.
		{
		  if ( strcmp ( EV_NS(name), EV_NS(option->GetName()) ) == 0 )  // matching ov found
		    {
		      (*option_array).Skootch(ovs); // move it on over
		      return;
		    }
		}
	    }
	}
    }
}

void EAL_insert_OpVar_int(int rowID, STS &)
{
  SharedMemory::lock shmLock;
  TR_DEBUG1(ENVIF, BIT_8, 0, "EAL_insert_OpVar_int(%d)", rowID);
  EVO_OptionArray *option_array = EV_CURTP->GetOptionArray();  //Get a pointer to the Test Option array
  if ( option_array )
    {
      (*option_array).Skootch( rowID ); // move it on over
    }
}

// remove opvar "name" or opvar at row rowID.
void EAL_delete_OpVar(const char *name, STS &)
{
  TR_DEBUG1(ENVIF, BIT_8, 0, "EAL_delete_OpVar( %s) ", EV_NS(name)); 
  int nn = 0, ovs;
  EVO_Option *option = NULL;
  SharedMemory::lock shmLock;
  EVO_OptionArray *option_array = EV_CURTP->GetOptionArray();  //Get a pointer to the Test Option array
  if ( option_array )
    {
      nn = option_array->GetSize(); // Get all the rows from Option Array
      for ( ovs = 0; ovs < nn; ovs++ ) // seach for the one named...
	{
	  if (!(*option_array )[ovs].IsNull())
	    {
	      option = (*option_array)[ovs].dref();    // cast to TO
	      if (option != NULL)                      // this should more-or-less ALWAYS work.
		{
		  if ( strcmp ( EV_NS(name), EV_NS(option->GetName()) ) == 0 )  // matching ov found
		    {
                      if (!stgcore::PrivacyWrappers::IsDisplayAccessAllowed(option))
                          return;

		      option->Destruct();
		      (*option_array )[ovs].SetNull(); 
		      (*option_array).Zap(ovs);
		      (*option_array).Squeeze(ovs);	
		      return;
		    }
		}
	    }
	}
    }
}

void EAL_delete_OpVar_int(int rowID, STS &)
{
  SharedMemory::lock shmLock;
  TR_DEBUG1(ENVIF, BIT_8, 0, "EAL_delete_OpVar_int (%d)", rowID);

  EVO_OptionArray *option_array = EV_CURTP->GetOptionArray();  //Get a pointer to the Test Option array
  if ( option_array )
    {
      if ( rowID < option_array->GetSize() ) // simp check
	{
	  if (!(*option_array )[rowID].IsNull()) // is there somethin there ??
	    {
	      EVO_Option* option = (*option_array)[rowID].dref();
              if (!stgcore::PrivacyWrappers::IsDisplayAccessAllowed(option))
                return;

	      (*option_array)[rowID]->Destruct();
	      (*option_array)[rowID].SetNull(); 
	    }
	  (*option_array).Zap(rowID);  // remove, even if empty
	  (*option_array).Squeeze(rowID);	
	}
    }
}

// returns the last opvar row index, keeping in mind
//  that it may not be the number of opvars, since
//  there can be empty rows.
int EAL_num_OpVar(STS &)
{
  int nn = 0;
  SharedMemory::lock shmLock;
  EVO_OptionArray *option_array = EV_CURTP->GetOptionArray();  //Get a pointer to the Test Option array
  if ( option_array )
    nn = option_array->LargestDefined() + 1; // Get all the rows from Option Array
  TR_DEBUG1(ENVIF, BIT_8, 0, "EAL_num_OpVar() = %d", nn );
  return nn; 
}

// returns a pointer to a filled OpVarStruct for 
//  opvar "name" or opvar at row rowID. If not
//  found, it should pass back an empty structure.
OpVarStruct *EAL_get_OpVar_Name(const char *name, STS &)
{
  EVO_Option *option = NULL;
  OpVarStruct *op_var = NULL;
  SharedMemory::lock shmLock;
  TR_DEBUG1(ENVIF, BIT_8, 0, "EAL_get_OpVar_Name(%s) ", EV_NS(name));

  option = (EVO_Option *)TR_FindSymbol(name, EV_TEST_OPTIONS); /// this should really operate on GetOptionArray

  op_var = new OpVarStruct;
  initOpVarStruct(op_var);

  if (!option)
    return op_var;

  PrivacyWrapper<EVO_Option>(option)->packOpVarStruct(op_var);

  return op_var;
}

OpVarStruct *EAL_get_OpVar_Row(int rowID, STS &)
{
  SharedMemory::lock shmLock;
  EVO_OptionArray *op_list = EV_CURTP->GetOptionArray();
  EVO_Option *option = NULL;
  OpVarStruct *op_var = NULL;
  TR_DEBUG1(ENVIF, BIT_8, 0, "EAL_get_OpVar_Row (%d)", rowID);

  op_var = new OpVarStruct;
  initOpVarStruct(op_var);

  if ((*op_list)[rowID].IsNull())
    return op_var;

  option = (*op_list)[rowID].dref();
  if (option != NULL)
    {
        PrivacyWrapper<EVO_Option>(option)->packOpVarStruct(op_var);
    }
  return op_var;
}


// sets the contents of opvar "name" or opvar at row rowID
//  It is unknown if the name form should need to pass the name,
//  since it is encoded in the structure. If the name doesn't
//  exist, it should get created, either inster @ rowID, or at
//  the bottom ?
void EAL_set_OpVar_Name(char *name, OpVarStruct *ov, STS &)
{
  EVO_Option *option = NULL;
  SharedMemory::lock shmLock;
  TR_DEBUG2 (ENVIF, BIT_8, 0, "EAL_set_OpVar_Name(%s,0x%X) ", EV_NS(name), ov );

  if ((!name) || (!strcmp(name, "")))
    return;

  option = (EVO_Option *)TR_FindSymbol(name, EV_TEST_OPTIONS);

  if (!option)
    {
      option = new(BASE_SHMINFO) EVO_Option(name);
    }

  PrivacyWrapper<EVO_Option>(option)->Update(ov);
}

void EAL_set_OpVar_Row(int rowID, OpVarStruct *ov, STS &)
{
  SharedMemory::lock shmLock;
  EVO_OptionArray *op_list = EV_CURTP->GetOptionArray();
  EVO_Option *option = NULL;
  TR_DEBUG2 (ENVIF, BIT_8, 0, "EAL_set_OpVar_Row (%d,0x%X)",  rowID, ov );

  if (!(*op_list)[rowID].IsNull())
  {
    option = (*op_list)[rowID].dref();
    if (option && !stgcore::PrivacyWrappers::IsDisplayAccessAllowed(option))
        return;
  }

  if ((!ov->name) || (!strcmp(ov->name, "")))
    {
      if (!(*op_list)[rowID].IsNull())
	(*op_list)[rowID].dref()->Destruct();
      
      (*op_list)[rowID].SetNull(); 
      return;
    }

  if ((*op_list)[rowID].IsNull())
    {
      option = (EVO_Option *)TR_FindSymbol(ov->name, EV_TEST_OPTIONS);

      if (!option)
	{
	  option = new(BASE_SHMINFO) EVO_Option(ov->name);
      (*op_list)[rowID] = option;
	}
    }
  else
    option = (*op_list)[rowID].dref();

  if (option)
    {
      PrivacyWrapper<EVO_Option>(option)->Update(ov);
    }
}

#define EV_OPTION_MAX_OBJ_COUNT 1024

// *********************************************************************************
// *  Function:    void EAL_get_OpVar_list()                                       *
// *                                                                               *
// *  Created:     09/98 for enVision++ OS by Ravindra Sahasrabudhe                *
// *                                                                               *
// *  Purpose:     Gets the entire list of opvars, if there are none, should       *
// *                   pass back 1 empty structure, ideally.                        *
// *                                                                               *
// *  Arguments:   stuff...                                                        *
// *                                                                               *
// *  Returns:     None                                                            *
// *                                                                               *
// *  History:     Rev   Date      Intls  Comments                                 *
// *               ----  --------  -----  ---------------------------------------- *
// *               R10.0  9/98     RS      Created.                                *
// *               R10.0  10/98    VG      opvar integration                       *
// *                                                                               *
// *********************************************************************************
OpVarStruct *EAL_get_OpVar_list(int &length, STS &)
{
  SharedMemory::lock shmLock;
  //int no_of_elements;
  int i, index = 0;
  EVO_OptionArray *option_array = EV_CURTP->GetOptionArray();  //Get a pointer to the Test Option array
  //BaseSymbol *op_list[EV_OPTION_MAX_OBJ_COUNT];
  EVO_Option *option = NULL;
  OpVarStruct *ov_list = NULL;
  TR_DEBUG0(ENVIF, BIT_8, 0, "EAL_get_OpVar_list()");
  
  int total_options = option_array->LargestDefined() + 1; // Get all the rows from Option Array

  if ( total_options <= 0) // if there are none, return
    {
      length = 0;
      return ov_list;
    }
  
  ov_list = new OpVarStruct[total_options];// no_of_elements];

  for (i = 0; i < total_options; i++)   // do all of the things in the option_array
    {
      nullOpVarStruct(&ov_list[i]);      // NULL, initialize opvar structs
      if ((*option_array)[i].IsNull()) // if the entry is nada,
	{                                // do a default init.
	  initOpVarStruct(&ov_list[i]); 
	  continue;
	}

      option = (*option_array)[i].dref();  // otherwise,
      if (option != NULL)                  // get info out of the test option....
	{
	  char realname[132];
	  if ( option->GetType() != EV_TEST_OPTIONS ) // LTXun05908, 8-13-99 VG 
	    { // bad eva load.
	      TR_DEBUG1(ENVIF, BIT_8, 0, 
			"EAL_get_OpVar_list() Bad opvar %s found in testprog list. recreating.",
			EV_NS(option->GetName()) );
	      // remove alleged NULL_OBJECT
	      sprintf ( realname, "%s", EV_NS(option->GetName()) ); // copy name, well need it later
	      option->Destruct(); // take it out
	      option = NULL;      // you've been erased
	      // create new test_option object by same name
	      option = new(BASE_SHMINFO) EVO_Option( realname );
	      // insert in testprog list.
	      (*option_array)[i] = option;
              PrivacyWrapper<EVO_Option>(option)->packOpVarStruct(&ov_list[i]); // pack it up.
	    }
	  else
	    PrivacyWrapper<EVO_Option>(option)->packOpVarStruct(&ov_list[i]);
	}
      else
          initOpVarStruct(&ov_list[i]);
    }

#ifdef I_DONT_UNDERSTAND_THIS
  BaseSymbol *op_list[EV_OPTION_MAX_OBJ_COUNT];
  int no_of_elements;
  no_of_elements = EV_GetObjectPtrList(op_list, EV_OPTION_MAX_OBJ_COUNT, // get testoptions...
				       EV_TEST_OPTIONS, NULL, (boolean)FALSE ); // why ??
  
  // Add options in the shared memory but not in test prog
  int j found = 0
    for (i = 0; i < no_of_elements; i++) // look at list of total TOs
      {
	option = (EVO_Option *)op_list[i];  // get a test option
	if (option != NULL)
	  {
	    found = 0;
	    // Check of this option is already added in the ov_list
	    for (j = 0; j < index; j++)
	      if (!strcmp(ov_list[j].name, option->GetName()))
		{
		  found = 1;
		  break;
		}
	    if (!found)
	      option->packOpVarStruct(&ov_list[index++]);
	  }
      }
  
  length = index;
  for ( int row = 0; row< total_options; row++ )
    {
      fprintf ( stderr, " eal [%d] name = %s \n",row,  ov_list[row].name );  
      fprintf ( stderr, " eal [%d] direction = %d\n",row,  ov_list[row].direction );  
      fprintf ( stderr, " eal [%d] dmode = %d\n",row,  ov_list[row].mode );  
      fprintf ( stderr, " eal [%d] comment = %s \n",row,  ov_list[row].comment );  
      fprintf ( stderr, " eal [%d] value_expression = %s \n",row,  ov_list[row].value_expression );  
      fprintf ( stderr, " eal [%d] value_value = %s \n",row, ov_list [row].value_value );  
      fprintf ( stderr, " eal [%d] value_multivalue = %s \n",row,  ov_list[row].value_multivalue );  
      fprintf ( stderr, " eal [%d] value_multirange = %s \n\n",row,  ov_list[row].value_multirange );
    }
#endif

  length = total_options;
  return ov_list;
}

// *********************************************************************************
// *  Function:    void EAL_set_OpVar_list ()                                      *
// *                                                                               *
// *  Created:     09/98 for enVision++ OS by Ravindra Sahasrabudhe                *
// *                                                                               *
// *  Purpose:     This function sets the entire list of opvars, dont pass a NULL, *
// *                    please.                                                    *
// *                                                                               *
// *  Arguments:   stuff...                                                        *
// *                                                                               *
// *  Returns:     None                                                            *
// *                                                                               *
// *  History:     Rev   Date      Intls  Comments                                 *
// *               ----  --------  -----  ---------------------------------------- *
// *               R10.0  9/98     RS      Created.                                *
// *               R10.0  10/98    VG      opvar integration                       *
// *                                                                               *
// *********************************************************************************
void EAL_set_OpVar_list( OpVarStruct *ovlist, int ovlist_length, STS &)
{
  SharedMemory::lock shmLock;
  EVO_OptionArray *option_array = EV_CURTP->GetOptionArray();  //Get a pointer to the Test Option array
  BaseSymbol *op_list[EV_OPTION_MAX_OBJ_COUNT];
  EVO_Option *option = NULL, *opt = NULL;
  
  TR_DEBUG2(ENVIF, BIT_8, 0, "EAL_set_OpVar_list(0x%X, %d)", ovlist, ovlist_length );
  
  option_array->Zap(); // wipe the array!!!! Were going to re-create it...
  
  for(int index = 0; index < ovlist_length; index++)  // Compose list as received from optool
    {
      if ((ovlist[index].name) && (strcmp(ovlist[index].name, ""))  // does it have a name ???
	  && (strcmp(ovlist[index].name,EMPTY_ROW )) ) // or not an empty tag name
	{                                                           // yes, it do.
          //wait a second, we have to make sure the name is valid before trying
          //to screw up envision - Yux SPR LTXun10899
          if (EV_CheckNameSyntax(ovlist[index].name, NULL))
          {
              opt = (EVO_Option *)TR_FindSymbol(ovlist[index].name, EV_TEST_OPTIONS);
              if (opt == NULL)   // it's a new test option, since we didnt find it....
              {                // lets create it...
                  opt = new(BASE_SHMINFO) EVO_Option(ovlist[index].name);
              }
              PrivacyWrapper<EVO_Option>(opt)->Update(&ovlist[index]); // transfer contents from optool list.
              (*option_array)[index] = *opt;  // assign it to this index.
          }
          else
          {
              //the errorTool has given the user warning
              (*option_array)[index].SetNull(); 
          }          
	}
      else  // its got no name, this means it is blank/empty-ish.
	{
	  (*option_array)[index].SetNull(); 
	}
    } // End for
  
  
  //   for (index = ovlist_length; index < total_options; index++)  // clear the rest of the
  //     (*option_array)[index].SetNull();                          // list if necessary
  
  
  int no_of_elements = EV_GetObjectPtrList(op_list, EV_OPTION_MAX_OBJ_COUNT,
					   EV_TEST_OPTIONS, NULL,
					   (boolean)FALSE );
  
  // Delete all the options in shared memory which are not attached to TestProg Array
  int i,j,found = 0;
  for ( i = 0; i < no_of_elements; i++) // walk found TO's down current list.
    {
      option = (EVO_Option *)op_list[i];    // cast to TO
      if (option != NULL)                   // this should more-or-less ALWAYS work.
	{
	  found = 0; // Check of this option is in TestProg list
	  for ( j = 0; j < option_array->GetSize(); j++)
	    {
	      opt = (*option_array)[j].dref();
	      //if ((opt) && (!strcmp(opt->GetName(), option->GetName())))
	      if ( opt && opt == option ) // pointer compares should work here...
		{
		  found = 1;
		  break;
		}
	    }
	  if (!found)  // Option not in TestProg list so delete it.
	    {
	      // fprintf ( stderr, "Deleting %s, its not in our fave list.\n", EV_NS ( option->GetName() ) );
	      option->Destruct();
	      option = NULL;
	      op_list[i] = NULL;
	    }
	}
    }
  // send notifaction that setting opvars is done.
  EV_CURTP -> EVXStateNotification (EVX_PROGRAM_SET_OPVAR_DONE, "Set OpVar Done");
}

// *********************************************************************************
// *  Function:    void EAL_StartOfWafer(const char *wafer_id)                         *
// *                                                                               *
// *  Created:     08/18/98 for enVision++ OS by Jim Panopulos                     *
// *                                                                               *
// *  Purpose:     This function tells enVision that a new wafer has been loaded.  *
// *                                                                               *
// *  Arguements:  wafer_id is a string containing the wafer id.                   *
// *                                                                               *
// *  Returns:     None                                                            *
// *                                                                               *
// *  History:     Rev   Date      Intls  Comments                                 *
// *               ----  --------  -----  ---------------------------------------- *
// *               R10.0  08/18/98  JCP    Created.                                *
// *                                                                               *
// *********************************************************************************

void EAL_StartOfWafer(const char *wafer_id, bool instanceExecution, STS &)
{
  TR_DEBUG1(EV_CENTRAL,BIT_3,0,"EAL_StartOfWafer(): wafer_id=%s",wafer_id);

  BaseSharedString *shared_wafer_id = NULL;
  if ((wafer_id != NULL) && (wafer_id[0] != '\0'))
    {
      SharedMemory::lock shmLock;
      shared_wafer_id = new(BASE_SHMINFO) BaseSharedString(wafer_id);
    }
  EV_Command(EXEC_START_OF_WAFER,BaseSharedObjectPtr(shared_wafer_id),0,0,0,(instanceExecution)?1:0);
}



// *********************************************************************************
// *  Function:    void EAL_EndOfWafer()                                           *
// *                                                                               *
// *  Created:     08/18/98 for enVision++ OS by Jim Panopulos                     *
// *                                                                               *
// *  Purpose:     This function tells enVision that the end of wafer has been     *
// *               reached.                                                        *
// *                                                                               *
// *  Arguements:  None                                                            *
// *                                                                               *
// *  Returns:     None                                                            *
// *                                                                               *
// *  History:     Rev   Date      Intls  Comments                                 *
// *               ----  --------  -----  ---------------------------------------- *
// *               R10.0  08/18/98  JCP    Created.                                *
// *                                                                               *
// *********************************************************************************

void EAL_EndOfWafer(bool instanceExecution, STS &)
{
  SharedMemory::lock shmLock;
  TR_DEBUG0(EV_CENTRAL, BIT_3,0, "EAL_EndOfWafer()");
  EV_Command(EXEC_END_OF_WAFER,BaseSharedObjectPtr::SHMNULL(),0,0,0,(instanceExecution)?1:0);
}


// *********************************************************************************
// *  Function:    void EAL_StartOfLot(const char *lot_id)                         *
// *                                                                               *
// *  Created:     10/25/04 for enVision++ OS by Jim Panopulos                     *
// *                                                                               *
// *  Purpose:     This function tells enVision that a new lot has been loaded.    *
// *                                                                               *
// *  Arguements:  lot_id is a string containing the lot id.                       *
// *                                                                               *
// *  Returns:     None                                                            *
// *                                                                               *
// *  History:     Rev   Date      Intls  Comments                                 *
// *               ----  --------  -----  ---------------------------------------- *
// *               R11.5 10/25/04  DQP    Created.                                 *
// *                                                                               *
// *********************************************************************************

void EAL_StartOfLot(const char *lot_id, bool instanceExecution, STS &)
{
  TR_DEBUG1(EV_CENTRAL,BIT_3,0,"EAL_StartOfLot(): lot_id=%s",lot_id);

  BaseSharedString *shared_lot_id = NULL;
  if ((lot_id != NULL) && (lot_id[0] != '\0'))
    {
      SharedMemory::lock shmLock;
     shared_lot_id = new(BASE_SHMINFO) BaseSharedString(lot_id);
    }

  // Send this command to EV_EXEC/evtc now.
  EV_Command(EXEC_START_OF_LOT,BaseSharedObjectPtr(shared_lot_id),0,0,0,(instanceExecution)?1:0);
}


// *********************************************************************************
// *  Function:    void EAL_EndOfLot()                                             *
// *                                                                               *
// *                                                                               *
// *  Purpose:     This function tells enVision that the end of lot has been       *
// *               reached.                                                        *
// *                                                                               *
// *  Arguements:  None                                                            *
// *                                                                               *
// *  Returns:     None                                                            *
// *                                                                               *
// *  History:     Rev   Date      Intls  Comments                                 *
// *               ----  --------  -----  ---------------------------------------- *
// *               R11.5  10/21/04  DQP   Created.                                 *
// *                                                                               *
// *********************************************************************************

void EAL_EndOfLot(boolean do_final_summary, bool instanceExecution, STS &)
{
  SharedMemory::lock shmLock;
  TR_DEBUG0(EV_CENTRAL, BIT_3,0, "EAL_EndOfLot()");

  // Send EXEC_END_OF_LOT cmd to evtc with the do_final_summary argument
  EV_Command(EXEC_END_OF_LOT,BaseSharedObjectPtr::SHMNULL(),do_final_summary,0,0,(instanceExecution)?1:0);
}



// *********************************************************************************
// *  Function:    void EAL_SetSelectedSites(const int size, const int [])         *
// *                                                                               *
// *  Created:     08/18/98 for enVision++ OS by Jim Panopulos                     *
// *                                                                               *
// *  Purpose:     This function tells enVision what sites are selected for        *
// *               testing from an external interface.                             *
// *                                                                               *
// *  Arguements:  size is the size of the array.  The array starts at 1.          *
// *               The size of a 4 site array is 5 with index 0 not used.          *
// *                                                                               *
// *               site_array is an int array that has which sites are set.        *
// *               if 1 then site is set.  0 is site not set.                      *
// *                                                                               *
// *  Returns:     None                                                            *
// *                                                                               *
// *  History:     Rev   Date      Intls  Comments                                 *
// *               ----  --------  -----  ---------------------------------------- *
// *               R10.0  08/18/98  JCP    Created.                                *
// *               UIMA   06-15-2010  JCP  Updated for UIMA and TesterSites        *
// *                                                                               *
// *********************************************************************************

void EAL_SetSelectedSites(const int array_size, const int site_array[], STS &)
{
    SharedMemory::lock shmLock;

    if (TR_DEBUG (ENVIF, BIT_8, 0)) {
	TR_DEBUG1(ENVIF, BIT_8, 0, "EAL_SetSelectedSites: array_size=%d\n",array_size);
	for(int jj=1; jj<array_size; jj++)
	    TR_DEBUG2(ENVIF, BIT_8, 0, "EAL_SetSelectedSites: site_array[%d]=%d", jj, site_array[jj]);
    }

    bool site_change = false;
    bool new_sites[ev_MaxSite+1];
    memset(new_sites, bool (FALSE), sizeof(new_sites));

    //check which sites are passed in.
    for(int index=1; index<array_size; index++) { 
	if(site_array[index] == 1)
	    new_sites[index] = true;
    }

    //remove site from selected site if not a new site.
    ev_SiteIterator Iter (&EV_CURTP -> GetOverallSelectedSites ());
    for (ev_SiteNumber site = Iter.Start (); !Iter.Done (); site = Iter.Next ()) {
	if (new_sites[site] == true)
	    new_sites[site] = false;
	else 
	{
	    EV_CURTP -> RemoveOverallSelectedSite (site);
	    site_change = true;
	}
    }

    //check if a new site needs to be added to selected sites.
    for (int ii = 1; ii <array_size; ii++) {
	if (new_sites[ii] == true)
	{
	    EV_CURTP -> AddOverallSelectedSite (ev_SiteNumber (ii));
	    site_change = true;
	}
    }
    
    // send state notification if sites have changed
    if (site_change == true) {
	EV_CURTP -> EVXStateNotification(EVX_SELECTED_SITES_CHANGE);
    }
}




// *********************************************************************************
// *  Function:    void EAL_SetLoadedSites(const int size, const int [])           *
// *                                                                               *
// *  Created:     08/18/98 for enVision++ OS by Jim Panopulos                     *
// *                                                                               *
// *  Purpose:     This function tells enVision what sites are selected for        *
// *               testing from an external interface.                             *
// *                                                                               *
// *  Arguements:  size is the size of the array.  The array starts at 1.          *
// *               The size of a 4 site array is 5 with index 0 not used.          *
// *                                                                               *
// *               site_array is an int array that has which sites are set.        *
// *               if 1 then site is set.  0 is site not set.                      *
// *                                                                               *
// *  Returns:     None                                                            *
// *                                                                               *
// *  History:     Rev   Date      Intls  Comments                                 *
// *               ----  --------  -----  ---------------------------------------- *
// *               R10.0  08/18/98  JCP    Created.                                *
// *               UIMA   06-15-2010  JCP  Updated for UIMA and TesterSites        *
// *                                                                               *
// *********************************************************************************

void EAL_SetLoadedSites(const int array_size, const int site_array[], STS &)
{
    SharedMemory::lock shmLock;

    if (TR_DEBUG (ENVIF, BIT_8, 0)) {
	TR_DEBUG1 (ENVIF, BIT_8, 0, "EAL_SetLoadedSites: array_size=%d\n",array_size);
	for(int jj=1; jj<array_size; jj++)
	    TR_DEBUG2(ENVIF, BIT_8, 0, "EAL_SetLoadedSites: site_array[%d]=%d", jj, site_array[jj]);
    }

    bool new_sites[ev_MaxSite+1];
    memset(new_sites, bool (FALSE), sizeof(new_sites));

    //check which sites are passed in.
    for(int index=1; index<array_size; index++) { 
	if(site_array[index] == 1)
	    new_sites[index] = true;
    }

    //remove site from loaded site if not a new site.
    ev_SiteInfo &overallLoadedSites = EV_CURTP -> GetOverallLoadedSites();
    ev_SiteIterator Iter (overallLoadedSites);
    for (ev_SiteNumber site = Iter.Start (); !Iter.Done (); site = Iter.Next ()) {
	if (new_sites[site] == true)
	    new_sites[site] = false;
	else
	    overallLoadedSites.RemoveSiteCheck (site);
    }

    //check if a new site needs to be added to loaded sites.
    for (int ii = 1; ii <array_size; ii++) {
	if (new_sites[ii] == true)
	{
	    overallLoadedSites.AddSite (ev_SiteNumber (ii));
	}
    }
}


// *********************************************************************************
// *  Function:    int EAL_GetNumberOfSelectedSites()                              *
// *                                                                               *
// *  Created:     08/18/98 for enVision++ OS by Jim Panopulos                     *
// *                                                                               *
// *  Purpose:     This function tells the client what sites are selected from     *
// *               enVision.                                                       *
// *                                                                               *
// *  Arguements:  None                                                            *
// *                                                                               *
// *  Returns:     The max site number that is selected + 1.                       *
// *                                                                               *
// *  History:     Rev   Date      Intls  Comments                                 *
// *               ----  --------  -----  ---------------------------------------- *
// *               R10.0  08/18/98  JCP    Created.                                *
// *               UIMA   06-15-2010  JCP  Updated for UIMA and TesterSites        *
// *                                                                               *
// *********************************************************************************

int EAL_GetNumberOfSelectedSites(STS &)
{
  SharedMemory::lock shmLock;
  //Get selected sites from enVision
  ev_SiteInfo &OverallSelectedSites = EV_CURTP -> GetOverallSelectedSites ();
  ev_SiteNumber LastSite = OverallSelectedSites.GetMaxSite ();
  if (LastSite == ev_NoSite)
      LastSite = 0;
  TR_DEBUG1(ENVIF, BIT_8, 0, "EAL_GetNumberOfSelectedSites LastSite=%d", LastSite);
  return (LastSite+1);
}



// ***********************************************************************************
// *  Function:    void EAL_GetSelectedSites(const int array_size, int * site_array) *
// *                                                                                 *
// *  Created:     08/18/98 for enVision++ OS by Jim Panopulos                       *
// *                                                                                 *
// *  Purpose:     This function tells the client what sites are selected from       *
// *               enVision.                                                         *
// *                                                                                 *
// *  Arguements:  size is the size of the array.  The array starts at 1.            *
// *               The size of a 4 site array is 5 with index 0 not used.            *
// *                                                                                 *
// *               site_array is an int array that has which sites are set.          *
// *               if 1 then site is set.  0 is site not set.                        *
// *                                                                                 *
// *  Returns:     None                                                              *
// *                                                                                 *
// *  History:     Rev   Date      Intls  Comments                                   *
// *               ----  --------  -----  ------------------------------------------ *
// *               R10.0  08/18/98  JCP    Created.                                  *
// *               UIMA   06-15-2010  JCP  Updated for UIMA and TesterSites          *
// *                                                                                 *
// ***********************************************************************************

void EAL_GetSelectedSites(const int array_size, int * site_array, STS &sts)
{
    SharedMemory::lock shmLock;

    //Get selected sites from enVision
    ev_SiteInfo &OverallSelectedSites = EV_CURTP -> GetOverallSelectedSites ();
    ev_SiteIterator Iter (OverallSelectedSites);
    ev_SiteNumber LastSite = OverallSelectedSites.GetMaxSite ();
    
    if(array_size > LastSite+1) {
	//error, the array size is not correct.
	sts.error(STS_ERROR,"EAL_GetSelectedSites array_size=%d LastSite+1=%d", array_size, LastSite+1);
	return;
    } 
    TR_DEBUG2(ENVIF, BIT_8, 0, "EAL_GetSelectedSites LastSite=%d array_size=%d", LastSite, array_size);
  

    //put selected sites into an array to pass back to client.
    for(int index = 1; index<array_size; index++) {
	if(OverallSelectedSites.IsSiteSet(index)) 
	    site_array[index] = 1;
	else
	    site_array[index] = 0;
	TR_DEBUG2(ENVIF, BIT_8, 0, "EAL_GetSelectedSites site_array[%d]=%d",index, site_array[index]);
    }
}



// *********************************************************************************
// *  Function:    int EAL_GetNumberOfSelectedSitesModule()                        *
// *                                                                               *
// *  Created:     08/18/98 for enVision++ OS by Jim Panopulos                     *
// *                                                                               *
// *  Purpose:     This function tells the client what sites are selected from     *
// *               enVision. Used for IMA system only.                             *
// *                                                                               *
// *  Arguements:  None                                                            *
// *                                                                               *
// *  Returns:     The max site number that is selected + 1.                       *
// *                                                                               *
// *  History:     Rev   Date      Intls  Comments                                 *
// *               ----  --------  -----  ---------------------------------------- *
// *               R10.0  08/18/98  JCP    Created.                                *
// *               UIMA   06-15-2010  JCP  Updated for UIMA and TesterSites        *
// *                                                                               *
// *********************************************************************************

int EAL_GetNumberOfSelectedSitesModule(STS &)
{
  SharedMemory::lock shmLock;
  //Get selected sites from enVision
  ev_SiteInfo &SelectedSites = EV_CURTP -> GetSelectedSites ();
  ev_SiteNumber LastSite =SelectedSites.GetMaxSite ();
  if (LastSite == ev_NoSite)
      LastSite = 0;
  TR_DEBUG1(ENVIF, BIT_8, 0, "EAL_GetNumberOfSelectedSitesModule LastSite=%d", LastSite);
  return (LastSite+1);
}



// ***********************************************************************************
// *  Function:    void EAL_GetSelectedSitesModule(const int array_size, int * site_array) *
// *                                                                                 *
// *  Created:     08/18/98 for enVision++ OS by Jim Panopulos                       *
// *                                                                                 *
// *  Purpose:     This function tells the client what sites are selected from       *
// *               enVision. Used for IMA system only.                               *
// *                                                                                 *
// *  Arguements:  size is the size of the array.  The array starts at 1.            *
// *               The size of a 4 site array is 5 with index 0 not used.            *
// *                                                                                 *
// *               site_array is an int array that has which sites are set.          *
// *               if 1 then site is set.  0 is site not set.                        *
// *                                                                                 *
// *  Returns:     None                                                              *
// *                                                                                 *
// *  History:     Rev   Date      Intls  Comments                                   *
// *               ----  --------  -----  ------------------------------------------ *
// *               R10.0  08/18/98  JCP    Created.                                  *
// *               UIMA   06-15-2010  JCP  Updated for UIMA and TesterSites          *
// *                                                                                 *
// ***********************************************************************************

void EAL_GetSelectedSitesModule(const int array_size, int * site_array, STS &sts)
{
    SharedMemory::lock shmLock;

    //Get selected sites from enVision
    ev_SiteInfo &SelectedSites = EV_CURTP -> GetSelectedSites ();
    ev_SiteIterator Iter (SelectedSites);
    ev_SiteNumber LastSite = SelectedSites.GetMaxSite ();
    
    if(array_size > LastSite+1) {
	//error, the array size is not correct.
	sts.error(STS_ERROR,"EAL_GetSelectedSitesModule array_size=%d LastSite+1=%d", array_size, LastSite+1);
	return;
    } 
    TR_DEBUG2(ENVIF, BIT_8, 0, "EAL_GetSelectedSitesModule LastSite=%d array_size=%d", LastSite, array_size);
  

    //put selected sites into an array to pass back to client.
    for(int index = 1; index<array_size; index++) {
	if(SelectedSites.IsSiteSet(index)) 
	    site_array[index] = 1;
	else
	    site_array[index] = 0;
	TR_DEBUG2(ENVIF, BIT_8, 0, "EAL_GetSelectedSitesModule site_array[%d]=%d",index, site_array[index]);
    }
}



// *********************************************************************************
// *  Function:    int EAL_GetNumberOfLoadedSites()                                *
// *                                                                               *
// *  Created:     08/18/98 for enVision++ OS by Jim Panopulos                     *
// *                                                                               *
// *  Purpose:     This function tells the client what sites are loaded from       *
// *               enVision.                                                       *
// *                                                                               *
// *  Arguements:  None                                                            *
// *                                                                               *
// *  Returns:     The max site number that is loaded + 1.                         *
// *                                                                               *
// *  History:     Rev   Date      Intls  Comments                                 *
// *               ----  --------  -----  ---------------------------------------- *
// *               R10.0  08/18/98  JCP    Created.                                *
// *               UIMA   06-15-2010  JCP  Updated for UIMA and TesterSites        *
// *                                                                               *
// *********************************************************************************

int EAL_GetNumberOfLoadedSites(STS &)
{
    SharedMemory::lock shmLock;

    //Get selected sites from enVision
    ev_SiteInfo &OverallLoadedSites = EV_CURTP -> GetOverallLoadedSites ();
    ev_SiteNumber LastSite = OverallLoadedSites.GetMaxSite ();
    if (LastSite == ev_NoSite)
	LastSite = 0;
    TR_DEBUG1(ENVIF, BIT_8, 0, "EAL_GetNumberOfLoadedSites LastSite=%d", LastSite);
    return (LastSite+1);
}



// ***********************************************************************************
// *  Function:    void EAL_GetLoadedSites(const int array_size, int * site_array) *
// *                                                                                 *
// *  Created:     08/18/98 for enVision++ OS by Jim Panopulos                       *
// *                                                                                 *
// *  Purpose:     This function tells the client what sites are selected from       *
// *               enVision.                                                         *
// *                                                                                 *
// *  Arguements:  size is the size of the array.  The array starts at 1.            *
// *               The size of a 4 site array is 5 with index 0 not used.            *
// *                                                                                 *
// *               site_array is an int array that has which sites are set.          *
// *               if 1 then site is set.  0 is site not set.                        *
// *                                                                                 *
// *  Returns:     None                                                              *
// *                                                                                 *
// *  History:     Rev   Date      Intls  Comments                                   *
// *               ----  --------  -----  ------------------------------------------ *
// *               R10.0  08/18/98  JCP    Created.                                  *
// *               UIMA   06-15-2010  JCP  Updated for UIMA and TesterSites          *
// *                                                                                 *
// ***********************************************************************************

void EAL_GetLoadedSites(const int array_size, int * site_array, STS &sts)
{
    SharedMemory::lock shmLock;

    //Get selected sites from enVision
    ev_SiteInfo &OverallLoadedSites = EV_CURTP -> GetOverallLoadedSites ();
    ev_SiteIterator Iter (OverallLoadedSites);
    ev_SiteNumber LastSite = OverallLoadedSites.GetMaxSite ();
 
    if(array_size > LastSite+1) {
	//error, the array size is not correct.
	sts.error(STS_ERROR,"EAL_GetLoadedSites array_size=%d LastSite+1=%d", array_size, LastSite+1);
	return;
    } 
    TR_DEBUG2(ENVIF, BIT_8, 0, "EAL_GetLoadedSites LastSite=%d array_size=%d", LastSite, array_size);
  

    //put selected sites into an array to pass back to client.
    for(int index = 1; index<array_size; index++) {
	if(OverallLoadedSites.IsSiteSet(index)) 
	    site_array[index] = 1;
	else
	    site_array[index] = 0;
	TR_DEBUG2(ENVIF, BIT_8, 0, "EAL_GetLoadedSites site_array[%d]=%d",index, site_array[index]);
    }
}


// *********************************************************************************
// *  Function:    int EAL_GetNumberOfLoadedSitesModule()                          *
// *                                                                               *
// *  Created:     08/18/98 for enVision++ OS by Jim Panopulos                     *
// *                                                                               *
// *  Purpose:     This function tells the client what sites are loaded from       *
// *               enVision for this module.  Only used for IMA system.            *
// *                                                                               *
// *  Arguements:  None                                                            *
// *                                                                               *
// *  Returns:     The max site number that is loaded + 1.                         *
// *                                                                               *
// *  History:     Rev   Date      Intls  Comments                                 *
// *               ----  --------  -----  ---------------------------------------- *
// *               R10.0  08/18/98  JCP    Created.                                *
// *               UIMA   06-15-2010  JCP  Updated for UIMA and TesterSites        *
// *               UIMA   04-06-2011  JCP  Updated for UIMA and TesterSites        *
// *                                                                               *
// *********************************************************************************

int EAL_GetNumberOfLoadedSitesModule(STS &)
{
    SharedMemory::lock shmLock;

    //Get selected sites from enVision
    ev_SiteInfo &LoadedSites = EV_CURTP -> GetLoadedSites ();
    ev_SiteNumber LastSite = LoadedSites.GetMaxSite ();
    if (LastSite == ev_NoSite)
	LastSite = 0;
    TR_DEBUG1(ENVIF, BIT_8, 0, "EAL_GetNumberOfLoadedSitesModule LastSite=%d", LastSite);
    return (LastSite+1);
}



// ***********************************************************************************
// *  Function:    void EAL_GetLoadedSitesModule(const int array_size, int * site_array) *
// *                                                                                 *
// *  Created:     08/18/98 for enVision++ OS by Jim Panopulos                       *
// *                                                                                 *
// *  Purpose:     This function tells the client what sites are selected from       *
// *               enVision. Only used for IMA system.                               *
// *                                                                                 *
// *  Arguements:  size is the size of the array.  The array starts at 1.            *
// *               The size of a 4 site array is 5 with index 0 not used.            *
// *                                                                                 *
// *               site_array is an int array that has which sites are set.          *
// *               if 1 then site is set.  0 is site not set.                        *
// *                                                                                 *
// *  Returns:     None                                                              *
// *                                                                                 *
// *  History:     Rev   Date      Intls  Comments                                   *
// *               ----  --------  -----  ------------------------------------------ *
// *               R10.0  08/18/98  JCP    Created.                                  *
// *               UIMA   06-15-2010  JCP  Updated for UIMA and TesterSites          *
// *                                                                                 *
// ***********************************************************************************

void EAL_GetLoadedSitesModule(const int array_size, int * site_array, STS &sts)
{
    SharedMemory::lock shmLock;

    //Get selected sites from enVision
    ev_SiteInfo &LoadedSites = EV_CURTP -> GetLoadedSites ();
    ev_SiteIterator Iter (LoadedSites);
    ev_SiteNumber LastSite = LoadedSites.GetMaxSite ();
 
    if(array_size > LastSite+1) {
	//error, the array size is not correct.
	sts.error(STS_ERROR,"EAL_GetLoadedSitesModule array_size=%d LastSite+1=%d", array_size, LastSite+1);
	return;
    } 
    TR_DEBUG2(ENVIF, BIT_8, 0, "EAL_GetLoadedSitesModule LastSite=%d array_size=%d", LastSite, array_size);
  

    //put selected sites into an array to pass back to client.
    for(int index = 1; index<array_size; index++) {
	if(LoadedSites.IsSiteSet(index)) 
	    site_array[index] = 1;
	else
	    site_array[index] = 0;
	TR_DEBUG2(ENVIF, BIT_8, 0, "EAL_GetLoadedSitesModule site_array[%d]=%d",index, site_array[index]);
    }
}


// *********************************************************************************
// *  Function:    void EAL_SetWaferCoords(const int array_size,                   *
// *               const int site_array[]), const int x_coord_array[],             *
// *               const int y_coord_array[]                                       *
// *                                                                               *
// *  Created:     08/18/98 for enVision++ OS by Jim Panopulos                     *
// *                                                                               *
// *  Purpose:     This function tells enVision what sites are selected for        *
// *               testing from an external interface and the wafer coordinates    *
// *               for those sites.                                                *
// *                                                                               *
// *  Arguements:  size is the size of the array.  The array starts at 1.          *
// *               The size of a 4 site array is 5 with index 0 not used.          *
// *                                                                               *
// *               site_array is an int array that has which sites are set.        *
// *               if 1 then site is set.  0 is site not set.                      *
// *                                                                               *
// *  Returns:     None                                                            *
// *                                                                               *
// *  History:     Rev   Date      Intls  Comments                                 *
// *               ----  --------  -----  ---------------------------------------- *
// *               R10.0  08/18/98  JCP    Created.                                *
// *               UIMA   06-15-2010  JCP  Updated for UIMA and TesterSites        *
// *                                                                               *
// *********************************************************************************

void EAL_SetWaferCoords(const int array_size, const int site_array[], const int x_coord_array[], const int y_coord_array[], STS &sts)
{
    SharedMemory::lock shmLock;

    // set selected sites
    EAL_SetSelectedSites(array_size, site_array, sts);

    TR_DEBUG1(ENVIF, BIT_8, 0, "EAL_SetWaferCoords: array_size=%d\n",array_size);


    for(int site=1; site<array_size; site++) {
	if(site_array[site] == 1) {
	    TR_DEBUG4(ENVIF, BIT_8, 0, "EAL_SetWaferCoords: x_coord_array[%d]=%d y_coord_array[%d]=%d", site, x_coord_array[site], site, y_coord_array[site]);
	    EV_CURTP->SetOverallWaferCoords(x_coord_array[site], y_coord_array[site], site);
	}
    }
}


// *********************************************************************************
// *  Function:    void EAL_GetWaferCoords(int &array_size,                        *
// *               int *site_array), int *x_coord_array,                           *
// *               int *y_coord_array                                              *
// *                                                                               *
// *  Created:     08/18/98 for enVision++ OS by Jim Panopulos                     *
// *                                                                               *
// *  Purpose:     This function returns the sites and wafer coordinates for the   *
// *               sites.                                                          *
// *                                                                               *
// *  Arguements:  size is the size of the array.  The array starts at 1.          *
// *               The size of a 4 site array is 5 with index 0 not used.          *
// *                                                                               *
// *               site_array is an int array that has which sites are set.        *
// *               if 1 then site is set.  0 is site not set.                      *
// *                                                                               *
// *  Returns:     None                                                            *
// *                                                                               *
// *  History:     Rev   Date      Intls  Comments                                 *
// *               ----  --------  -----  ---------------------------------------- *
// *               R10.0  08/18/98  JCP    Created.                                *
// *               UIMA   06-15-2010  JCP  Updated for UIMA and TesterSites        *
// *                                                                               *
// *********************************************************************************

void EAL_GetWaferCoords(const int array_size, int *site_array, int *x_coord_array, int *y_coord_array, STS &sts)
{
    SharedMemory::lock shmLock;

    ev_SiteInfo &OverallSelectedSites = EV_CURTP -> GetOverallSelectedSites();
    ev_SiteIterator Iter(OverallSelectedSites);
    ev_SiteNumber LastSite = OverallSelectedSites.GetMaxSite();

    if(array_size < LastSite+1) { // the arrays need to be large enough to hold the data
	sts.error(STS_ERROR, "EAL_GetWaferCoords array_size=%d LastSite+1=%d\n", array_size, LastSite+1);
	return;
    }

    TR_DEBUG2(ENVIF, BIT_8, 0, "EAL_GetWaferCoords LastSite=%d array_size=%d", LastSite, array_size);

    //set all arrays to 0 for initialization
    for(int ii=0; ii<array_size; ii++) {
	site_array[ii] = 0;
	x_coord_array[ii] = 0;
	y_coord_array[ii] = 0;
    }

    //set the arrays for wafer coords
    for(int index=1; index<=LastSite; index++) {
	if(OverallSelectedSites.IsSiteSet(index)) { // get the wafer coords for this site
	    site_array[index] = 1;
	    x_coord_array[index] = EV_CURTP->GetOverallWaferXCoord(index);
	    y_coord_array[index] = EV_CURTP->GetOverallWaferYCoord(index);
	}
	TR_DEBUG4(ENVIF, BIT_8, 0, "EAL_GetWaferCoords site=%d site_array=%d x_coord=%d y_coord=%d", index, site_array[index], x_coord_array[index], y_coord_array[index]);
    }
}



// *********************************************************************************
// *  Function:    void EAL_SetFaultCheck(boolean state)                           *
// *                                                                               *
// *  Created:     11/10/98 for enVision++ OS by Jim Panopulos                     *
// *                                                                               *
// *  Purpose:     This function tells enVision if fault check is selected         *
// *               from the optool or other client.                                *
// *                                                                               *
// *  Arguements:  state is a boolean which sets fault check if TRUE.              *
// *               and unsets fault check if FALSE.                                *
// *                                                                               *
// *                                                                               *
// *  Returns:     None                                                            *
// *                                                                               *
// *  History:     Rev   Date      Intls  Comments                                 *
// *               ----  --------  -----  ---------------------------------------- *
// *               R10.0  1/10/98  JCP    Created.                                *
// *                                                                               *
// *********************************************************************************

void EAL_SetFaultCheck(boolean state, STS &sts)
{
  {
    SharedMemory::lock shmLock;
    TR_DEBUG1(ENVIF, BIT_8, 0, "EAL_SetFaultCheck: state=%d\n", state);
    EV_CURTP->SetFaultCheck(state);
  }

#ifdef UNUSED_CADENCE
  //send the state to the TC
  IPC_MSG msg;

  SOCK_IPC *the_socket = MTP_Client::GetSocket(eNicif, sts);
  int head_no = EV_CURTP->GetHead()+1;
  if(the_socket != NULL) {
    if(state == TRUE)
      msg.write_msg (the_socket, DEV_TC, TC_SET_JOIN_CHK, head_no, STS_OK, sts);
    else
      msg.write_msg (the_socket, DEV_TC, TC_CLR_JOIN_CHK, head_no, STS_OK, sts);
    msg.close_write (sts);
  }
  else
    sts.error(STS_ERROR, "Error: EAL_SetFaultCheck: GetSocket(eNicif) failed");
#endif // UNUSED_CADENCE
}


// *********************************************************************************
// *  Function:    boolean EAL_GetFaultCheck()                                     *
// *                                                                               *
// *  Created:     11/10/98 for enVision++ OS by Jim Panopulos                     *
// *                                                                               *
// *  Purpose:     This function asks enVision if fault check is set               *
// *                                                                               *
// *  Arguements:  none                                                 .          *
// *                                                                               *
// *                                                                               *
// *  Returns:     TRUE if fault check is set.  FALSE otherwise.                   *
// *                                                                               *
// *  History:     Rev   Date      Intls  Comments                                 *
// *               ----  --------  -----  ---------------------------------------- *
// *               R10.0  1/10/98  JCP    Created.                                *
// *                                                                               *
// *********************************************************************************

boolean EAL_GetFaultCheck(STS &)
{
  SharedMemory::lock shmLock;
  TR_DEBUG0(ENVIF, BIT_8, 0, "EAL_GetFaultCheck\n");

  boolean result = EV_CURTP->GetFaultCheck();
  return result;
}

// =================================================================================
// =                                                                               =
// =                                  Production Mode                              =
// =                                                                               =
// =================================================================================



// *********************************************************************************
// *  Function:    boolean EAL_KillEngineerModeTools()                             *
// *                                                                               *
// *  Created:     11/04/99 for enVision++ OS by Shery Ittoop                      *
// *                                                                               *
// *  Purpose:     This function terminates all the tools spawned by an engineer   * 
// *               when he changes his mode from Engr to Prod.                     *
// *                                                                               *
// *  Arguements:  none                                                 .          *
// *                                                                               *
// *                                                                               *
// *  Returns:     none                                                            *
// *                                                                               *
// *  History:     Rev   Date      Intls  Comments                                 *
// *               ----  --------  -----  ---------------------------------------- *
// *               R10.4 11/04/99  stp    Created. LTXun04060                      *
// *                                                                               *
// *********************************************************************************

void EAL_Kill_Engineer_Mode_Tools(STS &)
{

   kill_engineer_mode_tools();  //  LTXun04060 

}


// *********************************************************************************
// *  Function:    void EAL_SetCuriEquipList(std::vector<std::string> curiList)    *    
// *                                                                               *
// *  Created:     04/07/2019 for unison OS by Jim Panopulos                       *
// *                                                                               *
// *  Purpose:     This function tells enVision which robots are available         *
// *               from faproc.                                                    *
// *                                                                               *
// *  Arguements:   curiList is the list of robots as a vector of strings.         *
// *                                                                               *
// *                                                                               *
// *                                                                               *
// *  Returns:     None                                                            *
// *                                                                               *
// *  History:     Rev   Date      Intls  Comments                                 *
// *               ----  --------  -----  ---------------------------------------- *
// *               U1.0  04/07/2010  JCP    Created.                               *
// *                                                                               *
// *********************************************************************************

void EAL_SetCuriEquipList(const std::vector<std::string> curiList, STS &)
{
    if (!EnvifRobotList.empty()) {
	EnvifRobotList.erase( EnvifRobotList.begin(), EnvifRobotList.end());
    }
    int size = curiList.size();
    for (int ii = 0; ii < size; ii++) {
	EnvifRobotList.push_back(curiList[ii]);
    }
}


// *********************************************************************************
// *  Function:    void EAL_GetRobotNames(std::vector<std::string> robotList)      *    
// *                                                                               *
// *  Created:     04/07/2010 for unison OS by Jim Panopulos                       *
// *                                                                               *
// *  Purpose:     This function sends back to caller list of robot names.         *
// *                                                                               *
// *  Arguements:  robotList is the list of robots as a vector of strings.         *
// *                                                                               *
// *                                                                               *
// *                                                                               *
// *  Returns:     None                                                            *
// *                                                                               *
// *  History:     Rev   Date      Intls  Comments                                 *
// *               ----  --------  -----  ---------------------------------------- *
// *               U1.0  04/07/2010  JCP    Created.                               *
// *                                                                               *
// *********************************************************************************

void EAL_GetRobotNames(std::vector<std::string> &robotList, STS &)
{
    if (!robotList.empty()) {
	robotList.erase( robotList.begin(), robotList.end());
    }
    int size = EnvifRobotList.size();
    for (int ii = 0; ii < size; ii++) {
	robotList.push_back(EnvifRobotList[ii]);
    }
}

// *********************************************************************************
// *  Function:    void EAL_GetNumRobotNames(int &numRobots)                       *    
// *                                                                               *
// *  Created:     04/07/2010 for unsion OS by Jim Panopulos                       *
// *                                                                               *
// *  Purpose:     This function sends back to caller the number of robot names.   *
// *                                                                               *
// *  Arguements:  numRobots is the number of robot names.                         *
// *                                                                               *
// *                                                                               *
// *                                                                               *
// *  Returns:     None                                                            *
// *                                                                               *
// *  History:     Rev   Date      Intls  Comments                                 *
// *               ----  --------  -----  ---------------------------------------- *
// *               U1.0  04/07/2010  JCP    Created.                               *
// *                                                                               *
// *********************************************************************************

void EAL_GetNumberOfRobots(int &numRobots, STS &)
{
    numRobots = EnvifRobotList.size();
}

// *********************************************************************************
// *  Function:    void EAL_GetRobotName(std::string &robotName, int index)        *    
// *                                                                               *
// *  Created:     04/07/2010 for unison OS by Jim Panopulos                       *
// *                                                                               *
// *  Purpose:     This function sends back to caller the robot name at given index.*
// *                                                                               *
// *  Arguements:  robotName is the robot name returned to the caller    .         *
// *               index is which robot from the List to retrieve.                 *
// *                                                                               *
// *                                                                               *
// *  Returns:     None                                                            *
// *                                                                               *
// *  History:     Rev   Date      Intls  Comments                                 *
// *               ----  --------  -----  ---------------------------------------- *
// *               U1.0  04/07/2010  JCP    Created.                               *
// *                                                                               *
// *********************************************************************************

void EAL_GetRobotName(int index, std::string &robotName, STS &sts)
{
    robotName = "";
    if (index > EnvifRobotList.size()) {
	sts.error(STS_ERROR, "Error: EAL_GetRobotName: index out of range");
	return;
    }
    robotName = EnvifRobotList[index];
}


// *********************************************************************************
// *  Function:    void EAL_DeleteCuriEquip()        			   *    
// *                                                                               *
// *  Created:     04/19/2010 for unison OS by Jim Panopulos                       *
// *                                                                               *
// *  Purpose:     This function deletes the given equipment from the given       .*
// *	        container.					   *
// *                                                                               *
// *  Arguements:  equipObjectName is the container name.                .         *
// *               equipName is the equipment object removed from the container.   *
// *                                                                               *
// *                                                                               *
// *  Returns:     None                                                            *
// *                                                                               *
// *  History:     Rev   Date      Intls  Comments                                 *
// *               ----  --------  -----  ---------------------------------------- *
// *               U1.0  04/07/2010  JCP    Created.                               *
// *                                                                               *
// *********************************************************************************

void EAL_DeleteCuriEquip(const std::string equipObjectName, const std::string equipName, STS &sts)
{      
    //equipName;  // not used just delete the robot and options in the object.
    SharedMemory::lock shmLock;
    if (equipObjectName.compare("") != 0) {
	EVO_ExtIntf *ExtIntfObj = ( EVO_ExtIntf* )TR_FindSymbol( equipObjectName.c_str(), EV_EXTINTF );
	if (ExtIntfObj != NULL) {
	    ExtIntfObj->DeleteRobot();
	    ExtIntfObj->DeleteOptions();
	}
	else {
	    char buff[BUFSIZ];
	    sprintf(buff, "Error: EAL_DeleteCuriEquip EVO_ExtIntf (%s) does not exist", EV_NS(equipObjectName.c_str()));
	    sts.error(STS_ERROR, buff);
	}
    }
    else {
	char buff[BUFSIZ];
	strcpy(buff, "External Interface Objects must be named for the equipment to be deleted");
	UTL_ReportError(UTL_ERR_GENERIC_ADVISORY, buff, "ExtInterface", __FILE__, __LINE__); 
    }
}

// *********************************************************************************
// *  Function:    void EAL_InsertCuriEquip()        			   *    
// *                                                                               *
// *  Created:     04/19/2010 for unison OS by Jim Panopulos                       *
// *                                                                               *
// *  Purpose:     This function inserts the given equipment into the given       .*
// *	        container.  If the container doesn't exist it is created.       *
// *                                                                               *
// *  Arguements:  equipObjectName is the container name.                .         *
// *               equipName is the equipment object inserted into the container.  *
// *                                                                               *
// *                                                                               *
// *  Returns:     None                                                            *
// *                                                                               *
// *  History:     Rev   Date      Intls  Comments                                 *
// *               ----  --------  -----  ---------------------------------------- *
// *               U1.0  04/07/2010  JCP    Created.                               *
// *                                                                               *
// *********************************************************************************

void EAL_InsertCuriEquip(const std::string equipObjectName, const std::string equipName, STS &sts)
{
    //sts;	// not used.
    SharedMemory::lock shmLock;
    EVO_ExtIntf *ExtIntfObj = NULL;

    if ( equipObjectName.compare("") != 0 ) {
	if ( TR_SymbolExists ( equipObjectName.c_str() )) { // name exist
	    ExtIntfObj = (EVO_ExtIntf*) TR_FindSymbol( equipObjectName.c_str(), EV_EXTINTF );
	}
	else {
	    ExtIntfObj = new(BASE_SHMINFO) EVO_ExtIntf( equipObjectName.c_str() );
	}
	if (equipName.length() > 0) {
	    bool result = ExtIntfObj->InsertRobot(equipName.c_str());
	    if (result == false) {
		char buff[BUFSIZ];
		sprintf(buff, "Container %s already has robot %s. Need to delete existing robot.", equipObjectName.c_str(), ExtIntfObj->GetRobot());
		UTL_ReportError(UTL_ERR_GENERIC_ADVISORY, buff, "ExtInterface", __FILE__, __LINE__); 
	    }
	}	
    }
    else {
	char buff[BUFSIZ];
	strcpy(buff, "External Interface Objects must be named for the equipment to be inserted");
	UTL_ReportError(UTL_ERR_GENERIC_ADVISORY, buff, "ExtInterface", __FILE__, __LINE__); 
    }
}

// *********************************************************************************
// *  Function:    void EAL_DeleteRobotOptions()        		       *    
// *                                                                               *
// *  Created:     04/19/2010 for unison OS by Jim Panopulos                       *
// *                                                                               *
// *  Purpose:     This function deletes the given options from the given         .*
// *	        container.					      *
// *                                                                               *
// *  Arguements:  equipObjectName is the container name.                .         *
// *               optionNames is the list of options to be removed.               *
// *                                                                               *
// *                                                                               *
// *  Returns:     None                                                            *
// *                                                                               *
// *  History:     Rev   Date      Intls  Comments                                 *
// *               ----  --------  -----  ---------------------------------------- *
// *               U1.0  04/07/2010  JCP    Created.                               *
// *                                                                               *
// *********************************************************************************

void EAL_DeleteRobotOptions(const std::string equipObjectName, const std::vector<std::string> optionNames, STS &sts)
{
    SharedMemory::lock shmLock;
   
    if ( equipObjectName.compare("") != 0 ) {
	EVO_ExtIntf *ExtIntfObj = ( EVO_ExtIntf* )TR_FindSymbol( equipObjectName.c_str(), EV_EXTINTF );
	if (ExtIntfObj != NULL) {
	    int num_options = ExtIntfObj->NumOptions();
	    int num_options_to_delete = optionNames.size();
	    for(int ii=0; ii<num_options; ii++) {
		char *name;
		char *value;
		ExtIntfObj->GetOption(ii, name, value);
		for (int jj=0; jj<num_options_to_delete; jj++) {
		    if (optionNames[jj].compare(name) == 0) {
			ExtIntfObj->DeleteOption(ii);
			break;
		    }
		}
	    }	    
	}
	else {
	    char buff[BUFSIZ];
	    sprintf(buff, "Error: EAL_DeleteRobotOptions EVO_ExtIntf (%s) does not exist", EV_NS(equipObjectName.c_str()));
	    sts.error(STS_ERROR, buff);
	}
    }
    else {
	char buff[BUFSIZ];
	sprintf(buff, "External Interface Objects must be named for the robot to be deleted");
	UTL_ReportError(UTL_ERR_GENERIC_ADVISORY, buff, "ExtInterface", __FILE__, __LINE__); 
    }

}

// *********************************************************************************
// *  Function:    void EAL_SetRobotOptions()        		       *    
// *                                                                               *
// *  Created:     04/19/2010 for unison OS by Jim Panopulos                       *
// *                                                                               *
// *  Purpose:     This function inserts the given options from the given         .*
// *	        container. It replaces what is in the container.                   *					      *
// *                                                                               *
// *  Arguements:  equipObjectName is the container name.                .         *
// *               optionNames is the list of options to be inserted.               *
// *	        optionValues is the list of option values to be inserted.      *
// *                                                                               *
// *                                                                               *
// *  Returns:     None                                                            *
// *                                                                               *
// *  History:     Rev   Date      Intls  Comments                                 *
// *               ----  --------  -----  ---------------------------------------- *
// *               U1.0  04/07/2010  JCP    Created.                               *
// *                                                                               *
// *********************************************************************************

void EAL_SetRobotOptions(const std::string equipObjectName, const std::vector<std::string> optionNames, const std::vector<std::string> optionValues, STS &sts)
{
    SharedMemory::lock shmLock;
    if ( equipObjectName.compare("") != 0 ) {
	EVO_ExtIntf *ExtIntfObj = ( EVO_ExtIntf* )TR_FindSymbol( equipObjectName.c_str(), EV_EXTINTF );
	if (ExtIntfObj != NULL) {
	    // clear existing options because this list will take their place.
	    ExtIntfObj->DeleteOptions();
	    int num_options = optionNames.size();
	    for(int ii=0; ii<num_options; ii++) {
		ExtIntfObj->InsertOption(optionNames[ii].c_str(), optionValues[ii].c_str());
	    }	    
	}
	else {
	    char buff[BUFSIZ];
	    sprintf(buff, "Error: EAL_InsertRobotOptions EVO_ExtIntf (%s) does not exist", EV_NS(equipObjectName.c_str()));
	    sts.error(STS_ERROR, buff);
	}
    }
    else {
	char buff[BUFSIZ];
	sprintf(buff, "External Interface Objects must be named for the options to be inserted");
	UTL_ReportError(UTL_ERR_GENERIC_ADVISORY, buff, "ExtInterface", __FILE__, __LINE__); 
    }
}

// *********************************************************************************
// *  Function:    void EAL_GetRobotEquipFromObject()        		   *
// *                                                                               *
// *  Created:     04/19/2010 for unison OS by Jim Panopulos                       *
// *                                                                               *
// *  Purpose:     This function returns the robot from the given         .        *
// *	        container.                                                     * 
// *                                                                               *
// *  Arguements:  equipObjectName is the container name.                .         *
// *               robotName is the robot returned to the user.    .               *
// *                                                                               *
// *                                                                               *
// *  Returns:     None                                                            *
// *                                                                               *
// *  History:     Rev   Date      Intls  Comments                                 *
// *               ----  --------  -----  ---------------------------------------- *
// *               U1.0  04/07/2010  JCP    Created.                               *
// *                                                                               *
// *********************************************************************************

void EAL_GetRobotEquipFromObject(const std::string equipObjectName, std::string &robotName, STS &sts)
{
    SharedMemory::lock shmLock;
   
    if ( equipObjectName.compare("") != 0 ) {
	EVO_ExtIntf *ExtIntfObj = ( EVO_ExtIntf* )TR_FindSymbol( equipObjectName.c_str(), EV_EXTINTF );
	if (ExtIntfObj != NULL) {
	    robotName = ExtIntfObj->GetRobot();
	}
	else {
	    char buff[BUFSIZ];
	    sprintf(buff, "Error: EAL_GetRobotEquipFromObject  EVO_ExtIntf (%s) does not exist", EV_NS(equipObjectName.c_str()));
	    sts.error(STS_ERROR, buff);
	}
    }
    else {
	char buff[BUFSIZ];
	sprintf(buff, "External Interface Objects must be named for the robot to be returned");
	UTL_ReportError(UTL_ERR_GENERIC_ADVISORY, buff, "ExtInterface", __FILE__, __LINE__); 
    }
}

// *********************************************************************************
// *  Function:    void EAL_GetRobotOptionsFromObject()        		   *
// *                                                                               *
// *  Created:     04/19/2010 for unison OS by Jim Panopulos                       *
// *                                                                               *
// *  Purpose:     This function returns the options from the given         .      *
// *	        container.                                                     * 
// *                                                                               *
// *  Arguements:  equipObjectName is the container name.                .         *
// *               optionNames is the option names returned to the user.    .      *
// *               optionVaules is the option values returned to the user.    .    *
// *                                                                               *
// *                                                                               *
// *  Returns:     None                                                            *
// *                                                                               *
// *  History:     Rev   Date      Intls  Comments                                 *
// *               ----  --------  -----  ---------------------------------------- *
// *               U1.0  04/07/2010  JCP    Created.                               *
// *                                                                               *
// *********************************************************************************

void EAL_GetRobotOptionsFromObject(const std::string equipObjectName, std::vector<std::string> &optionNames, std::vector<std::string> &optionValues, STS &sts)
{
    SharedMemory::lock shmLock;
   
    if ( equipObjectName.compare("") != 0 ) {
	EVO_ExtIntf *ExtIntfObj = ( EVO_ExtIntf* )TR_FindSymbol( equipObjectName.c_str(), EV_EXTINTF );
	if (ExtIntfObj != NULL) {
	    // clear existing options because this list will take their place.
	    int num_options = ExtIntfObj->NumOptions();
	    char *name;
	    char *value;
	    // clear the option variables
	    optionNames.erase(optionNames.begin(), optionNames.end());
	    optionValues.erase(optionValues.begin(), optionValues.end());
	    for(int ii=0; ii<num_options; ii++) {
		ExtIntfObj->GetOption(ii, name, value);
		optionNames.push_back(name);
		optionValues.push_back(value);
	    }
	}
	else {
	    char buff[BUFSIZ];
	    sprintf(buff, "Error: EAL_GetRobotOptionsFromObject EVO_ExtIntf (%s) does not exist", EV_NS(equipObjectName.c_str()));
	    sts.error(STS_ERROR, buff);
	}
    }
    else {
	char buff[BUFSIZ];
	sprintf(buff, "External Interface Objects must be named for the options to be returned");
	UTL_ReportError(UTL_ERR_GENERIC_ADVISORY, buff, "ExtInterface", __FILE__, __LINE__); 
    }

}

// *********************************************************************************
// *  Function:    void EAL_SetActiveExtInterfaceObject()        		   *
// *                                                                               *
// *  Created:     04/19/2010 for unison OS by Jim Panopulos                       *
// *                                                                               *
// *  Purpose:     This function sets the Active Object to the given name   .      *
// *	                                                                       * 
// *                                                                               *
// *  Arguements:  equipObjectName is the container name.                .         *
// *                                                                               *
// *                                                                               *
// *  Returns:     None                                                            *
// *                                                                               *
// *  History:     Rev   Date      Intls  Comments                                 *
// *               ----  --------  -----  ---------------------------------------- *
// *               U1.0  04/07/2010  JCP    Created.                               *
// *                                                                               *
// *********************************************************************************

void EAL_SetActiveExtInterfaceObject(const std::string equipObjectName, STS &sts)
{
    SharedMemory::lock shmLock;
   
    if ( equipObjectName.compare("") != 0 ) {
	EVO_ExtIntf *ExtIntfObj = ( EVO_ExtIntf* )TR_FindSymbol( equipObjectName.c_str(), EV_EXTINTF );
	if (ExtIntfObj != NULL) {
	    EV_CURTP->SetActiveExtIntf ((BaseSymbol*) ExtIntfObj);	    
	    EV_CURTP->EVXStateNotification(EVX_PROGRAM_ROBOT_CHANGE, equipObjectName.c_str());
	}
	else {
	    char buff[BUFSIZ];
	    sprintf(buff, "Error: EAL_SetActiveExtInterfaceObject EVO_ExtIntf (%s) does not exist", EV_NS(equipObjectName.c_str()));
	    sts.error(STS_ERROR, buff);
	}
    }
    else {
	char buff[BUFSIZ];
	sprintf(buff, "External Interface Objects must be named for the Active ExtInterface to be set");
	UTL_ReportError(UTL_ERR_GENERIC_ADVISORY, buff, "ExtInterface", __FILE__, __LINE__); 
    }
}

// *********************************************************************************
// *  Function:    void EAL_GetActiveExtInterfaceObject()        		   *
// *                                                                               *
// *  Created:     04/19/2010 for unison OS by Jim Panopulos                       *
// *                                                                               *
// *  Purpose:     This function returns the Active Object name   .      	*
// *	                                                                       * 
// *                                                                               *
// *  Arguements:  equipObjectName is the container name.                .         *
// *                                                                               *
// *                                                                               *
// *  Returns:     None                                                            *
// *                                                                               *
// *  History:     Rev   Date      Intls  Comments                                 *
// *               ----  --------  -----  ---------------------------------------- *
// *               U1.0  04/07/2010  JCP    Created.                               *
// *                                                                               *
// *********************************************************************************

void EAL_GetActiveExtInterfaceObject(std::string &equipObjectName, STS &sts)
{
    SharedMemory::lock shmLock;    // get semaphore
    EVO_ExtIntf *ExtIntfObj = (EVO_ExtIntf *)EV_CURTP->GetActiveExtIntf();
  
    if(ExtIntfObj != NULL)
	equipObjectName = ExtIntfObj->GetName()?ExtIntfObj->GetName():"";
    else {
	char buff[BUFSIZ];
	sprintf(buff, "Error: EAL_GetActiveExtInterfaceObject ActiveExtIntf is NULL");
	sts.error(STS_ERROR, buff);
    }
}


// *********************************************************************************
// *  Function:    void EAL_DeleteEquipObjectObject()        		   *
// *                                                                               *
// *  Created:     04/19/2010 for unison OS by Jim Panopulos                       *
// *                                                                               *
// *  Purpose:     This function deletes the ExtInterface object   .      	       *
// *	                                                                       * 
// *                                                                               *
// *  Arguements:  equipObjectName is the container name.                .         *
// *                                                                               *
// *                                                                               *
// *  Returns:     None                                                            *
// *                                                                               *
// *  History:     Rev   Date      Intls  Comments                                 *
// *               ----  --------  -----  ---------------------------------------- *
// *               U1.0  04/07/2010  JCP    Created.                               *
// *                                                                               *
// *********************************************************************************

void EAL_DeleteEquipObject(std::string equipObjectName, STS &sts)
{
    SharedMemory::lock shmLock;
    if (equipObjectName.compare("") != 0) {
	EVO_ExtIntf *ExtIntfObj = ( EVO_ExtIntf* )TR_FindSymbol( equipObjectName.c_str(), EV_EXTINTF );
	if (ExtIntfObj != NULL) {
	    if (ExtIntfObj->GetIntfType() != ExtIntf_NONE) {
		if (ExtIntfObj->GetIntfType() == ExtIntf_CURI) {
		    //set ActiveExtIntf to NULL if it is this object (highlighted in Window)
		    if(EV_CURTP ->GetActiveExtIntf() == (BaseSymbol *) ExtIntfObj) {
			EV_CURTP -> SetActiveExtIntf(NULL);
		    }
		    ExtIntfObj->DeleteRobot();
		    ExtIntfObj->DeleteOptions();
		    ExtIntfObj->Destruct();
		}
		else {  // legacy EIM object to delete
		    EAL_delete_EIM_object(equipObjectName.c_str(), sts);	
		}
	    }
	}
	else {
	    char buff[BUFSIZ];
	    sprintf(buff, "Error: EAL_DeleteEquipObject EVO_ExtIntf (%s) does not exist", EV_NS(equipObjectName.c_str()));
	    sts.error(STS_ERROR, buff);
	}
    }
    else {
	char buff[BUFSIZ];
	sprintf(buff, "External Interface Objects must be named for the object to be deleted");
	UTL_ReportError(UTL_ERR_GENERIC_ADVISORY, buff, "ExtInterface", __FILE__, __LINE__); 
    }
}


// *********************************************************************************
// *  Function:    void EAL_InsertEquipObject()        		   *
// *                                                                               *
// *  Created:     04/19/2010 for unison OS by Jim Panopulos                       *
// *                                                                               *
// *  Purpose:     This function inserts the extintf object name        .          *
// *	                                                                       * 
// *                                                                               *
// *  Arguements:  equipObjectName is the container name.                .         *
// *                                                                               *
// *                                                                               *
// *  Returns:     None                                                            *
// *                                                                               *
// *  History:     Rev   Date      Intls  Comments                                 *
// *               ----  --------  -----  ---------------------------------------- *
// *               U1.0  04/07/2010  JCP    Created.                               *
// *                                                                               *
// *********************************************************************************

void EAL_InsertEquipObject(std::string equipObjectName, STS &sts)
{
    //sts;	// not used.
    SharedMemory::lock shmLock;
    //EVO_ExtIntf *ExtIntfObj = NULL;

    if ( equipObjectName.compare("") != 0 ) {
	if ( TR_SymbolExists ( equipObjectName.c_str() )) { // name exist
	    char buff[BUFSIZ];
	    sprintf(buff, "External Interface Object %s already exists. Will not create the same object", equipObjectName.c_str());
	    UTL_ReportError(UTL_ERR_GENERIC_ADVISORY, buff, "ExtInterface", __FILE__, __LINE__); 
	}	
	else {
	    /*ExtIntfObj =*/ new(BASE_SHMINFO) EVO_ExtIntf( equipObjectName.c_str() );
	}
    }
    else {
	char buff[BUFSIZ];
	strcpy(buff, "External Interface Objects must be named for the equipment to be deleted");
	UTL_ReportError(UTL_ERR_GENERIC_ADVISORY, buff, "ExtInterface", __FILE__, __LINE__); 
    }
}


// *********************************************************************************
// *  Function:    void EAL_GetNumExtInteraceObjects()        		   *
// *                                                                               *
// *  Created:     04/19/2010 for unison OS by Jim Panopulos                       *
// *                                                                               *
// *  Purpose:     This function returns the number of ExtInterface   .      	      *
// *               container objects.
// *	                                                                       * 
// *                                                                               *
// *  Arguements:  num_objects is the number of objects.                .         *
// *                                                                               *
// *                                                                               *
// *  Returns:     None                                                            *
// *                                                                               *
// *  History:     Rev   Date      Intls  Comments                                 *
// *               ----  --------  -----  ---------------------------------------- *
// *               U1.0  04/07/2010  JCP    Created.                               *
// *                                                                               *
// *********************************************************************************

void EAL_GetNumExtInterfaceObjects(int &num_objects, STS &sts)
{
    SharedMemory::lock shmLock;
    num_objects = TR_GetNumOfNames( EV_EXTINTF );
}


// *********************************************************************************
// *  Function:    void EAL_GetExtInteraceName()        		   *
// *                                                                               *
// *  Created:     04/19/2010 for unison OS by Jim Panopulos                       *
// *                                                                               *
// *  Purpose:     This function returns the number of ExtInterface   .      	      *
// *               container objects.
// *	                                                                       * 
// *                                                                               *
// *  Arguements:  index is the index of teh container to get the name of.         *
//*                objectName will hold the name of the given container           *
// *                                                                               *
// *                                                                               *
// *  Returns:     None                                                            *
// *                                                                               *
// *  History:     Rev   Date      Intls  Comments                                 *
// *               ----  --------  -----  ---------------------------------------- *
// *               U1.0  04/07/2010  JCP    Created.                               *
// *                                                                               *
// *********************************************************************************

void EAL_GetExtInterfaceName(int number, std::string &objectName, STS &sts)
{
    SharedMemory::lock shmLock;

    //int number_of_objects = 0;
    int index = 0;
    BaseSymbol *active_object_list[MAX_EV_OBJECTS];
  
    if (number < MAX_EV_OBJECTS) {      
	for( index = 0; index < MAX_EV_OBJECTS; index++ )
	    active_object_list[index] = NULL;

	/*number_of_objects =*/ EV_GetObjectPtrList( active_object_list, MAX_EV_OBJECTS, EV_EXTINTF, NULL, (boolean)FALSE );

	if( active_object_list[number] != NULL )
	    objectName = active_object_list[number]->GetName()?active_object_list[number]->GetName():"";
	else
	    objectName = "";
    }
    else {
	char buff[BUFSIZ];
	sprintf(buff, "Error: EAL_GetExtInterfaceName number %d is out of range %d",number, MAX_EV_OBJECTS);
	sts.error(STS_ERROR, buff);
    }
}


// *********************************************************************************
// *  Function:    void EAL_GetExtInteraceNames()        		   *
// *                                                                               *
// *  Created:     04/19/2010 for unison OS by Jim Panopulos                       *
// *                                                                               *
// *  Purpose:     This function returns the number of ExtInterface   .      	      *
// *               container objects.
// *	                                                                       * 
// *                                                                               *
// *  Arguements:  objectList is a vector of names of the containers.             *
// *                                                                               *
// *                                                                               *
// *  Returns:     None                                                            *
// *                                                                               *
// *  History:     Rev   Date      Intls  Comments                                 *
// *               ----  --------  -----  ---------------------------------------- *
// *               U1.0  04/07/2010  JCP    Created.                               *
// *                                                                               *
// *********************************************************************************

void EAL_GetExtInterfaceNames(std::vector<std::string> &objectList, STS &sts)
{
    SharedMemory::lock shmLock;

    int number_of_objects = 0;
    int index = 0;
    BaseSymbol *active_object_list[MAX_EV_OBJECTS];

    objectList.erase(objectList.begin(), objectList.end());
    for( index = 0; index < MAX_EV_OBJECTS; index++ )
	active_object_list[index] = NULL;

    number_of_objects = EV_GetObjectPtrList( active_object_list, MAX_EV_OBJECTS, EV_EXTINTF, NULL, (boolean)FALSE );

    for( index = 0; index < number_of_objects; index++ ) {
	if( active_object_list[index] != NULL ) {
	    objectList.push_back(active_object_list[index]->GetName()?active_object_list[index]->GetName():"");
	}
	else {
	    objectList.push_back("");
	}
	
    }
}

static const char *PROBWAFERDESC = "AutoGenWaferDesc";

// *********************************************************************************
// *  Function:    void EAL_setWaferInformation()        		   *
// *                                                                               *
// *  Created:     04/19/2010 for unison OS by Jim Panopulos                       *
// *                                                                               *
// *  Purpose:     This function sets the wafer information into the wafer          *
// *               descriptor object.                                              *.
// *	                                                                       * 
// *                                                                               *
// *  Arguements:  unit is an enum for the units being used         .              *
// *               wafer_size is the size of the wafer                             *
// *               die_height is the die height on the wafer                       *
// *               die_width is the die width on the wafer                         *
// *               flat is the orientation of the wafer                            *
// *                                                                               *
// *                                                                               *
// *  Returns:     None                                                            *
// *                                                                               *
// *  History:     Rev   Date      Intls  Comments                                 *
// *               ----  --------  -----  ---------------------------------------- *
// *               U1.0  07/16/2013  JCP    Created.                               *
// *                                                                               *
// *********************************************************************************

void EAL_setWaferInformation(EVX_WAFER_UNIT unit, double wafer_size, double die_height, double die_width, double flat, unsigned int num_die, STS &sts)
{
    SharedMemory::lock shmLock;
    EVO_WaferDescriptor *current_map = (EVO_WaferDescriptor *) EV_CURTP -> GetActiveWaferMap();

    if (current_map == NULL) {
	 current_map = new(BASE_SHMINFO) EVO_WaferDescriptor(PROBWAFERDESC);
	 EV_CURTP -> SetActiveWaferMap(current_map);
    }

    Expr *expr = NULL;
    std::ostringstream sstream;
    std::string varAsString("");
    std::string unitstr("");
    double temp_size = 0;
    double multiplier = 1;
	
    // Translate units to a string to add to the sizes.
    switch (unit) {
    case EVX_UnknownUnits:
	break;
    case EVX_InchUnits:
	unitstr.assign("Inch");
	break;
    case EVX_CentimeterUnits:
	unitstr.assign("mMeter");
	multiplier = 10;
	break;
     case EVX_MillimeterUnits:
	unitstr.assign("mMeter");
	break;
    case EVX_MilUnits:
	unitstr.assign("Inch");
	multiplier = .001;
	break;
    };

    // take the wafer size and put it in the correct expression
    // taken from object accessor WaferMap.
    sstream.str("");
    temp_size = wafer_size * multiplier;
    sstream << temp_size;
    varAsString = sstream.str();
    varAsString.append(unitstr);
    expr = current_map->GetDiamterExpr();
    if (expr != NULL) expr->Change(varAsString.c_str());

    // take the die height and put it in the correct expression
    // taken from object accessor WaferMap.
    sstream.str("");
    temp_size = die_height * multiplier;
    sstream << temp_size;
    varAsString = sstream.str();
    varAsString.append(unitstr);
    expr = current_map->GetDieYExpr();
    if (expr != NULL) expr->Change(varAsString.c_str());

    // take the die width and put it in the correct expression
    // taken from object accessor WaferMap.
    sstream.str("");
    temp_size = die_width * multiplier;
    sstream << temp_size;
    varAsString = sstream.str();
    varAsString.append(unitstr);
    expr = current_map->GetDieXExpr();
    if (expr != NULL) expr->Change(varAsString.c_str());

    // take the flat and put it in Orientation
    // 0deg = top, 90deg = right, 180deg = bottom, 270deg = left
    if ((flat >= 315) || (flat < 45))  // 0deg
 	current_map->Orientation(Top);
    else if ((flat >= 45) && (flat < 135)) // 90deg
	current_map->Orientation(Right);
    else if ((flat >= 135) && (flat < 225)) // 180deg
	current_map->Orientation(Bottom);
    else if ((flat >= 225) && (flat < 315)) // 270deg
	current_map->Orientation(Left);

    // set the number of die 
    current_map->NumberOfDie(num_die);
}

// *********************************************************************************
// *  Function:    void EAL_setSubstrateInformation()        		   *
// *********************************************************************************

void EAL_setSubstrateInformation(const std::string substrate_type, EVX_SUBSTRATE_UNIT unit, double wafer_size, double die_height, double die_width, unsigned num_x_die, unsigned num_y_die, double flat, unsigned num_die, EVX_SUBSTRATE_ORIGIN origin, STS &sts)
{
    SharedMemory::lock shmLock;
    EVO_WaferDescriptor *current_map = (EVO_WaferDescriptor *) EV_CURTP -> GetActiveWaferMap();

    if (current_map == NULL) {
	 current_map = new(BASE_SHMINFO) EVO_WaferDescriptor(PROBWAFERDESC);
	 EV_CURTP -> SetActiveWaferMap(current_map);
    }

    Expr *expr = NULL;
    if (substrate_type.size() > 0)
        current_map->SetSubstrateType(substrate_type.c_str());
	
    std::ostringstream sstream;
    std::string varAsString("");
    std::string unitstr("");
    double temp_size = 0;
    double multiplier = 1;
	
    // Translate units to a string to add to the sizes.
    switch (unit) {
    case EVX_UnknownUnits:
	break;
    case EVX_InchUnits:
	unitstr.assign("Inch");
	break;
    case EVX_CentimeterUnits:
	unitstr.assign("mMeter");
	multiplier = 10;
	break;
     case EVX_MillimeterUnits:
	unitstr.assign("mMeter");
	break;
    case EVX_MilUnits:
	unitstr.assign("Inch");
	multiplier = .001;
	break;
    };

    // take the wafer size and put it in the correct expression
    // taken from object accessor WaferMap.
    sstream.str("");
    temp_size = wafer_size * multiplier;
    sstream << temp_size;
    varAsString = sstream.str();
    varAsString.append(unitstr);
    expr = current_map->GetDiamterExpr();
    if (expr != NULL) expr->Change(varAsString.c_str());

    // take the die height and put it in the correct expression
    // taken from object accessor WaferMap.
    sstream.str("");
    temp_size = die_height * multiplier;
    sstream << temp_size;
    varAsString = sstream.str();
    varAsString.append(unitstr);
    expr = current_map->GetDieYExpr();
    if (expr != NULL) expr->Change(varAsString.c_str());

    // take the die width and put it in the correct expression
    // taken from object accessor WaferMap.
    sstream.str("");
    temp_size = die_width * multiplier;
    sstream << temp_size;
    varAsString = sstream.str();
    varAsString.append(unitstr);
    expr = current_map->GetDieXExpr();
    if (expr != NULL) expr->Change(varAsString.c_str());

    // take the flat and put it in Orientation
    // 0deg = top, 90deg = right, 180deg = bottom, 270deg = left
    if ((flat >= 315) || (flat < 45))  // 0deg
 	current_map->Orientation(Top);
    else if ((flat >= 45) && (flat < 135)) // 90deg
	current_map->Orientation(Right);
    else if ((flat >= 135) && (flat < 225)) // 180deg
	current_map->Orientation(Bottom);
    else if ((flat >= 225) && (flat < 315)) // 270deg
	current_map->Orientation(Left);
    // take the x die size and put it in the correct expression
    // taken from object accessor WaferMap.

    sstream.str("");
    sstream << num_x_die;
    varAsString = sstream.str();
    expr = current_map->GetNumXDieExpr();
    if (expr != NULL) expr->Change(varAsString.c_str());

    // take the y die size and put it in the correct expression
    // taken from object accessor WaferMap.
    sstream.str("");
    sstream << num_y_die;
    varAsString = sstream.str();
    expr = current_map->GetNumYDieExpr();
    if (expr != NULL) expr->Change(varAsString.c_str());

    // set the number of die 
    current_map->NumberOfDie(num_die);

    varAsString = "LowerLeft";
    switch(origin) {
        case EVX_UpperRight:
            varAsString = "UpperRight";
            break;
        case EVX_UpperLeft:
            varAsString = "UpperLeft";
            break;
        case EVX_LowerRight:
            varAsString = "LowerRight";
            break;
        case EVX_Center:
            varAsString = "Center";
            break;
        case EVX_LowerLeft:
        default:
            break;
    }
    current_map->SetOriginLocation(varAsString.c_str());
}

// *********************************************************************************
// *  Function:    void EAL_setWaferCenterDie                                      *
// *  Created:     04/19/2010 for unison OS by Jim Panopulos                       *
// *                                                                               *
// *  Purpose:     This function sets the wafer center die into the wafer          *
// *               descriptor object.                                              *.
// *	                                                                        * 
// *                                                                               *
// *  Arguements:  x is the x position on the wafer                 .              *
// *               Y is the y position on the wafer                                *
// *                                                                               *
// *                                                                               *
// *  Returns:     None                                                            *
// *                                                                               *
// *  History:     Rev   Date      Intls  Comments                                 *
// *               ----  --------  -----  ---------------------------------------- *
// *               U1.0  07/16/2013  JCP    Created.                               *
// *                                                                               *
// *********************************************************************************

void EAL_setWaferCenterDie(int x, int y, STS &sts)
{
    //From WaferMap the CENTER_DIE is taken from Coord1stDie.
    
    SharedMemory::lock shmLock;
    EVO_WaferDescriptor *current_map = (EVO_WaferDescriptor *) EV_CURTP -> GetActiveWaferMap();

    if (current_map == NULL) {
	 current_map = new(BASE_SHMINFO) EVO_WaferDescriptor(PROBWAFERDESC);
	 EV_CURTP -> SetActiveWaferMap(current_map);
    }

    current_map->Coord1stDie(x, y);
}

// *********************************************************************************
// *  Function:    void EAL_setWaferCoordDirection                                 *
// *  Created:     07/16/2113 for unison OS by Jim Panopulos                       *
// *                                                                               *
// *  Purpose:     This function sets the increasing direction of the wafer        *
// *               descriptor object.                                              *.
// *                                                                               * 
// *                                                                               *
// *  Arguements:  left being true is increasing value to the left  .              *
// *               up being true is increasing value up                            *
// *                                                                               *
// *                                                                               *
// *  Returns:     None                                                            *
// *                                                                               *
// *  History:     Rev   Date      Intls  Comments                                 *
// *               ----  --------  -----  ---------------------------------------- *
// *               U1.0  07/16/2013  JCP    Created.                               *
// *                                                                               *
// *********************************************************************************

void EAL_setWaferCoordDirection(bool left, bool up, STS &sts)  
{
    // true is going left or up.

    SharedMemory::lock shmLock;
    EVO_WaferDescriptor *current_map = (EVO_WaferDescriptor *) EV_CURTP -> GetActiveWaferMap();

    if (current_map == NULL) {
	 current_map = new(BASE_SHMINFO) EVO_WaferDescriptor(PROBWAFERDESC);
	 EV_CURTP -> SetActiveWaferMap(current_map);
    }

    ev_wfr_Direction x_dir = (left == true) ? Left : Right;
    ev_wfr_Direction y_dir = (up == true) ? Top : Bottom;
    current_map->IncreasingXDirection(x_dir);
    current_map->IncreasingYDirection(y_dir);
}

// *********************************************************************************
// *  Function:    void EAL_setWaferFirstDie                                       *
// *  Created:     07/16/2113 for unison OS by Jim Panopulos                       *
// *                                                                               *
// *  Purpose:     This function sets the 1st die coordinates of the wafer         *
// *               descriptor object.                                              *.
// *                                                                               * 
// *                                                                               *
// *  Arguements:  x is the x coord                                 .              *
// *              y is the y coord                                                 *
// *                                                                               *
// *                                                                               *
// *  Returns:     None                                                            *
// *                                                                               *
// *  History:     Rev   Date      Intls  Comments                                 *
// *               ----  --------  -----  ---------------------------------------- *
// *               U1.0  07/16/2013  JCP    Created.                               *
// *                                                                               *
// *********************************************************************************

void EAL_setWaferFirstDie(int x, int y, STS &sts)
{
    //x;
    //y;
    //sts;

    // Currently there isn't a laceholder in the WaferDescriptor for these values.
    // The center die is what goes in the 1st die coord of the wafer map.
}

// *********************************************************************************
// *  Function:    void EAL_setWaferReferenceDie                                   *
// *  Created:     07/16/2113 for unison OS by Jim Panopulos                       *
// *                                                                               *
// *  Purpose:     This function sets the reference die coordinates of the wafer   *
// *               descriptor object.                                              *.
// *                                                                               * 
// *                                                                               *
// *  Arguements:  x is the x coord                                 .              *
// *              y is the y coord                                                 *
// *                                                                               *
// *                                                                               *
// *  Returns:     None                                                            *
// *                                                                               *
// *  History:     Rev   Date      Intls  Comments                                 *
// *               ----  --------  -----  ---------------------------------------- *
// *               U1.0  07/16/2013  JCP    Created.                               *
// *                                                                               *
// *********************************************************************************

void EAL_setWaferReferenceDie(int x, int y, STS &sts)
{
    // Use the reference coords to fill in the 1stDie Position of the wafer map.
    
    SharedMemory::lock shmLock;
    EVO_WaferDescriptor *current_map = (EVO_WaferDescriptor *) EV_CURTP -> GetActiveWaferMap();

    if (current_map == NULL) {
	 current_map = new(BASE_SHMINFO) EVO_WaferDescriptor(PROBWAFERDESC);
	 EV_CURTP -> SetActiveWaferMap(current_map);
    }

    current_map->Position1stDie(x, y);
}

void EAL_getPluginList(std::vector<std::string> &pluginList,STS &)
{
   SharedMemory::lock shmLock;
   pluginList =  EV_CURTP->GetLoadedAddonVersionPaths();
}

void EAL_setQAMode(EVX_QA_MODE mode, STS &)
{
   SharedMemory::lock shmLock;
   EV_CURTP->SetQAMode(mode);
}

EVX_QA_MODE EAL_getQAMode(STS &)
{
   SharedMemory::lock shmLock;
   return EV_CURTP->GetQAMode();
}

void EAL_setSamplingEnable(bool enable, STS &)
{
   SharedMemory::lock shmLock;
   EV_CURTP->SetSamplingEnable(enable);
}

void EAL_setSamplingEnable(int test_number, bool enable, int start_after, int interval, STS &)
{
     SharedMemory::lock shmLock;
     UTL_LimitTable *active_limittable = static_cast<UTL_LimitTable *>(EV_CURTP -> GetActiveLimitTable());

    if (active_limittable != NULL) {
    	UTL_LimitStruct * limit = active_limittable->GetLimit(test_number);
	if (limit && stgcore::PrivacyWrappers::IsDisplayAccessAllowed(limit->GetDerivedPrivacy()))
	{
	 	limit ->SetSamplingEnable(enable);
		limit->SetSamplingStartAfter(start_after);
		limit->SetSamplingInterval(interval);
	}		
    }
}

bool EAL_getSamplingEnable(STS &)
{
   SharedMemory::lock shmLock;
   return EV_CURTP->GetSamplingEnable();
}

bool EAL_getSamplingEnable(int test_number, STS&)
{
   SharedMemory::lock shmLock;
   UTL_LimitTable *active_limittable = static_cast<UTL_LimitTable *>(EV_CURTP -> GetActiveLimitTable());
   
   if (active_limittable != NULL) {
   	UTL_LimitStruct * limit = active_limittable->GetLimit(test_number);
   	 if (limit)
    	{
		return PrivacyWrapper<UTL_LimitStruct>(limit)->GetSamplingEnable();
	}		
    }
    return false;
}


int EAL_getSamplingStartAfter(int test_number, STS&)
{
   SharedMemory::lock shmLock;
   
    UTL_LimitTable *active_limittable = static_cast<UTL_LimitTable *>(EV_CURTP -> GetActiveLimitTable());
   
   if (active_limittable != NULL) {
   	UTL_LimitStruct * limit = active_limittable->GetLimit(test_number);
   	 if (limit)
    	{
		return PrivacyWrapper<UTL_LimitStruct>(limit)->GetSamplingStartAfter();
	}		
    }
    return 0;
}

int EAL_getSamplingInterval(int test_number, STS&)
{
   SharedMemory::lock shmLock;
   UTL_LimitTable *active_limittable = static_cast<UTL_LimitTable *>(EV_CURTP -> GetActiveLimitTable());
   if (active_limittable != NULL) {
   	UTL_LimitStruct * limit = active_limittable->GetLimit(test_number);
   	 if (limit)
    	{
		return PrivacyWrapper<UTL_LimitStruct>(limit)->GetSamplingInterval();
	}		
    }
    return 1;
}
void EAL_setSkippingEnable(bool enable, STS &)
{
   SharedMemory::lock shmLock;
   EV_CURTP->SetSkippingEnable(enable);
}

void EAL_setSkipping(int test_number, bool enable, STS &)
{
   SharedMemory::lock shmLock;

   UTL_LimitTable *active_limittable = static_cast<UTL_LimitTable *>(EV_CURTP -> GetActiveLimitTable());
   if (active_limittable != NULL) {
   	UTL_LimitStruct * limit = active_limittable->GetLimit(test_number);
   	 if (limit)
    	{
		PrivacyWrapper<UTL_LimitStruct>(limit)->SetSkipping(enable);
	}		
    }
}

bool EAL_getSkippingEnable(STS &)
{
   SharedMemory::lock shmLock;
   return EV_CURTP->GetSkippingEnable();
}

bool EAL_getSkipping(int test_number, STS &)
{
   SharedMemory::lock shmLock;
   UTL_LimitTable *active_limittable = static_cast<UTL_LimitTable *>(EV_CURTP -> GetActiveLimitTable());
   if (active_limittable != NULL) {
   	UTL_LimitStruct * limit = active_limittable->GetLimit(test_number);
   	 if (limit)
    	{
		return PrivacyWrapper<UTL_LimitStruct>(limit)->GetSkipping();
	}		
    }
    return false;
}

void EAL_getTestNumbers(std::vector<int> &testNumbers, STS &)
{
   SharedMemory::lock shmLock;

   testNumbers.clear();
   int max = TR_GetNumOfNames(EV_UTEST, 0, 0, TRUE);
   if (max < 1)
      return;

   // get all utest
   BaseSymbol *objects[max];
   int numTests = EV_GetObjectPtrList(objects, max, EV_UTEST, 0, TRUE);

   // add test numbers of each utest
   std::set<int> uniqueNumbers;
   for (int idx = 0; idx < numTests; ++idx) {
     const UTL_UTest *test = static_cast<UTL_UTest *>(objects[idx]);
     if (test) {
       const IntArray &numbers = test->GetShmTestNumbers();
       int num = numbers.LargestDefined() + 1;
       for (int nIdx = 0; nIdx < num; ++nIdx)
         uniqueNumbers.insert(numbers[nIdx]);
     }
   }

   // add limit table's test numbers
   BaseSymbol *limitTable = EV_CURTP->GetActiveLimitTable();
   if (limitTable) {
     std::set<int> num;
     static_cast<UTL_LimitTable *>(limitTable)->GetUniqueTestNumbers(num);
     uniqueNumbers.insert(num.begin(), num.end());
   }

   // copy to the vector
   testNumbers.assign(uniqueNumbers.begin(), uniqueNumbers.end());
}

void EAL_setQARetestCount(unsigned retest_count, STS &)
{
       
    SharedMemory::lock shmLock;
    UTL_LimitTable *active_limittable = static_cast<UTL_LimitTable *>(EV_CURTP -> GetActiveLimitTable());

    if (active_limittable != NULL) {
	 PrivacyWrapper<UTL_LimitTable>(active_limittable)->SetQARetestCount(retest_count);
    }
}

unsigned EAL_getQARetestCount(STS &)
{
       
    SharedMemory::lock shmLock;
    UTL_LimitTable *active_limittable = static_cast<UTL_LimitTable *>(EV_CURTP -> GetActiveLimitTable());

    if (active_limittable != NULL) {
	 return PrivacyWrapper<UTL_LimitTable>(active_limittable)->GetQARetestCount();
    }
    return 0;
}

bool EAL_getProtectedProgram(STS &)
{
   SharedMemory::lock shmLock;
   return EV_CURTP->GetProtectedProgram();
}
