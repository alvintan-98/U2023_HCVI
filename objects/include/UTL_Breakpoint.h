////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX Corporation   2009
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Jim Panopulos (jpanopul)
// Module:      UTL_Breakpoint.h
// Created:     Tuesday June 30, 2009
//
// Description:
//
// History:     Date           Comments
//              --------  ---  ------------------------------------------------
//              06/30/09       Initial implementation, jpanopul_UTL_125949
//______________________________________________________________________________
//
// Definition for member functions for class:
//
////////////////////////////////////////////////////////////////////////////////
//
// Source: /vobs/objects/breakpoint/UTL_Breakpoint.cpp
//
////////////////////////////////////////////////////////////////////////////////

#if !defined(UTL_BREAKPOINT_H)
#define UTL_BREAKPOINT_H

// IMPORT -- STANDARD LIBRARIES ************************************************

// IMPORT -- LOCAL LIBRARIES ***************************************************

#include <symtab.hxx>
#include <Chrptr1dArray.hxx>

// CONSTANT DECLARATION ********************************************************

// CLASS DECLARATION ***********************************************************

class UTL_Breakpoint : public BaseSymbol
{
   public:
      UTL_Breakpoint( void );
      UTL_Breakpoint( const char* the_name );
      UTL_Breakpoint (const UTL_Breakpoint &other);

      bool AddBreakpoint(const char* bp_name);  	// return TRUE if name successfully added.
      bool InsertBreakpoint (const char* bp_name, int index); // return TRUE if name added in correct location.
      const char* GetBPName(int index)const;			// return the name at given index.
      bool SetBPName(const char* bp_name, int index); // returns true if able to set the breakpoint name at the given index.
      int NumBPNames()const;				// returns the number of breakpoints in this object.
      bool DeleteBreakpoint(int index);		// deletes the breakpoint from this object

   protected:
      ~UTL_Breakpoint( void );
      virtual boolean ParseAndLoad__vtl( void );
      virtual void    SetAncChange__vtl( BaseStatusObj*    the_obj,
                                         const EVO_Status& the_status,
                                         EVO_StatusData*   the_data );
      virtual void    DebugDump__vtl( FILE*        the_file   = stderr,
                                      unsigned int the_indent = 0,
                                      const char*  the_select = NULL ) const;
      virtual boolean Execute__vtl();
      virtual boolean ValidForSessionType__vtl(EVX_SESSION_TYPE sessionType);

   private:
      Chrptr1dArray BPNameList;	// list of breakpoint names for this Breakpoint object.

      // Make sure these funtions don't get auto-generated
      UTL_Breakpoint &operator=(const UTL_Breakpoint &);

}; // UTL_Breakpoint */

// FUNCTION & PROCEUDRE DECLARATION ********************************************

// INLINE DEFINITIONS **********************************************************

//------------------------------------------------------------------------------

#endif // UTL_BREAKPOINT_H
