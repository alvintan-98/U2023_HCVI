////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX Corporation   2009
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Jim Panopulos (jpanopul)
// Module:      UTL_Breakpoint.cpp
// Created:     Tuesday June 30, 2009
//
// Description:
//
// History:     Date           Comments
//              --------  ---  ------------------------------------------------
//              06/30/09       Initial implementation, jpanopul_UTL_125949
//
////////////////////////////////////////////////////////////////////////////////

// IMPORT -- STANDARD LIBRARIES ************************************************

// IMPORT -- LOCAL LIBRARIES ***************************************************

#include <UTL_Breakpoint.h>
#include "include/Breakpoint.h"
#include <TestProg.hxx>

// CONSTANT DECLARATION ********************************************************

// CLASS DECLARATION ***********************************************************

UTL_Breakpoint::UTL_Breakpoint( void )
    : BaseSymbol( EV_BREAKPOINT ),
      BPNameList(BASE_SYMBOL_SHMINFO)
{} // UTL_Breakpoint::UTL_Breakpoint */

//------------------------------------------------------------------------------
UTL_Breakpoint::UTL_Breakpoint( const char* the_name )
   : BaseSymbol( the_name, EV_BREAKPOINT ),
     BPNameList(BASE_SYMBOL_SHMINFO)
{} // UTL_Breakpoint::UTL_Breakpoint */

//------------------------------------------------------------------------------
UTL_Breakpoint::UTL_Breakpoint( const UTL_Breakpoint &other )
   : BaseSymbol( other ),
     BPNameList(BASE_SYMBOL_SHMINFO, 1, other.NumBPNames())
{
    int num_bp = other.NumBPNames();
    for (int ii=0; ii<num_bp; ii++) {
	BPNameList[ii].strcpy (other.GetBPName(ii),BASE_SYMBOL_SHMINFO);
    }
} // UTL_Breakpoint::UTL_Breakpoint */

//------------------------------------------------------------------------------
UTL_Breakpoint::~UTL_Breakpoint( void )
{
    for (int ii = 0; ii < BPNameList.GetSize(); ii++)
    if (!BPNameList[ii].IsNull()) 
      BPNameList[ii].free();

} // UTL_Breakpoint::~UTL_Breakpoint */

//------------------------------------------------------------------------------
// PURPOSE: If the_obj is being removed/overlay, need to modify the member data
void UTL_Breakpoint::SetAncChange__vtl( BaseStatusObj*    the_obj,
                                        const EVO_Status& the_status,
                                        EVO_StatusData*   the_data  )
{
   if(( the_status.IsChangeBitSet( EVO_Status::DeletedSubObj )) ||
      ( the_status.IsChangeBitSet( EVO_Status::ChangedSubObj )))
   {
      // When doing a destruct (not overlay), the_obj is the
      // object being deleted.  However, for overlay, the_obj
      // is a_NullSymbol replacing old object.
      const BaseSymbol* oldobj = ( const BaseSymbol* )the_obj;
      //const BaseSymbol* newobj = NULL;
      if( the_data && ( the_data->GetType() == EVO_StatusData::SubObjChange ))
      {
         EVO_SubObjChangeData* data = ( EVO_SubObjChangeData* )the_data;
         oldobj = data->GetOldSymbol();
         /*newobj =*/ data->GetNewSymbol();
      }

      bool found = false;
      ev_type atype = ( oldobj ? oldobj->GetType() : EV_NOTHING );
      if( atype == EV_NULL_SYMBOL )
         atype = (( EVO_NullSymbol* )oldobj )->GetOldType();
      // Here, implement your member data changes

   } // if overlay or remove
} // UTL_Breakpoint::SetAncChange__vtl */


// --------------------------------------------------------------------
// Validate if Breakpoint is valid for the given sessionType
boolean 
UTL_Breakpoint::ValidForSessionType__vtl(EVX_SESSION_TYPE sessionType)
{
   return ((sessionType == EVX_UNISON_SESSION_TYPE) ? true : false);
}


//------------------------------------------------------------------------------
void UTL_Breakpoint::DebugDump__vtl( FILE*        the_file,
                                     unsigned int the_indent,
                                     const char*  ) const
{
   fprintf( the_file, "%sDebugDump of %s, %s:\n",
            EV_NS( Indent( the_indent )),
            EV_NS( ev_GetTypeStr( GetType() )),
            EV_NS( GetName() ));

   BaseSymbol::DebugDump__vtl( the_file, the_indent + 1 );

   // Implement debug dump of every member data here
   int num_bp = NumBPNames();
   fprintf ( the_file, "%s NumBPNames=%d\n", 
	     EV_NS( Indent( the_indent+1 )),
	     num_bp );
   for (int ii=0; ii<num_bp; ii++) {
       fprintf ( the_file, "%s%s\n",
		 EV_NS( Indent( the_indent+1 )),
		 EV_NS( (char *)BPNameList[ii] ));
   }

   fprintf( the_file, "%sEnd of DebugDump of %s, %s\n",
            EV_NS( Indent( the_indent )),
            EV_NS( ev_GetTypeStr( GetType() )),
            EV_NS( GetName() ));
} // UTL_Breakpoint::DebugDump__vtl */

//------------------------------------------------------------------------------
boolean UTL_Breakpoint::ParseAndLoad__vtl( void )
{
   // Is here just in case, wrapper is not used.
   return FALSE;
} // UTL_Breakpoint::ParseAndLoad__vtl */


//------------------------------------------------------------------------------
bool UTL_Breakpoint::AddBreakpoint(const char* bp_name)
{
    if (bp_name == NULL) return false;
    int at_index = NumBPNames();
    BPNameList[at_index].strcpy (bp_name,BASE_SYMBOL_SHMINFO);
    return true;
}

//------------------------------------------------------------------------------
bool UTL_Breakpoint::InsertBreakpoint(const char* bp_name,int index)
{
    int result = false;
    if (bp_name == NULL) return result;
    int max_index =  NumBPNames();
    int new_index = index;
    if (new_index >= 0) {
	if (new_index < max_index) {
	    BPNameList.Skootch(new_index);
	}
	else {
	    new_index = max_index;
	}
	BPNameList[new_index].strcpy (bp_name,BASE_SYMBOL_SHMINFO);
	result = true;
    }
    
    return result;
}

//------------------------------------------------------------------------------
const char* UTL_Breakpoint::GetBPName(int index)const
{
    if ((index >= 0) && (index <= NumBPNames())) {
	return (const char *)BPNameList[index];
    }
    return NULL;
}


//------------------------------------------------------------------------------
bool UTL_Breakpoint::SetBPName(const char* bp_name, int index)
{
    bool result = false;
    if ((index >= 0) && (index <= NumBPNames())) {
	BPNameList[index].strcpy(bp_name, BASE_SYMBOL_SHMINFO);
	result = true;
    }
    return result;
}


//------------------------------------------------------------------------------
int UTL_Breakpoint::NumBPNames()const
{
    return BPNameList.LargestDefined()+1;
}


//------------------------------------------------------------------------------
bool UTL_Breakpoint::DeleteBreakpoint(int index)
{
    bool result = false;
    if ((index >= 0) && (index < BPNameList.GetSize())) {
	if (!BPNameList[index].IsNull()) 
	    BPNameList[index].free();
	BPNameList.Squeeze(index);
	result = true;
    }
    return result;
}

//------------------------------------------------------------------------------
boolean UTL_Breakpoint::Execute__vtl()
{
    UTL_BreakpointCore *bcore = EV_CURTP->GetBreakpointCore();
    if (bcore == NULL) return FALSE;

    bcore->DeselectAll(false);
    int ii =0;
    for (ii=0; ii<NumBPNames()-1; ii++) {
	bcore->Select((const char *)BPNameList[ii], false);
    }
    // send notification on the last breakpoint to be set.
    bcore->Select((const char *)BPNameList[ii], true);
    return TRUE;

}

//==============================================================================


