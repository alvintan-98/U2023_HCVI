////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX Corporation  2008
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:  Shirley Techasaratoole (rajanee)
// Module:  Search.cpp
// Created: Wednesday January 23, 2008
//
// History: Date             Comments
//          ----------  ---  ------------------------------------------------
//          2008/01/23       Initial implementation, rajanee_UTL_117790
//
////////////////////////////////////////////////////////////////////////////////

// IMPORT -- STANDARD LIBRARIES ************************************************

// IMPORT -- ENVISION LIBRARIES ************************************************
#include <UTLErrorHandler.hxx>

// IMPORT -- UNISON LIBRARIES **************************************************
// enVision header files must be included before Unison.h
#include "Unison.h"
#include "BaseObjSupport.h"
#include "UTL_ParSearch.h"
#include "include/user/UnisonInclude.h"
#include <UTL_TracerExtensions.h>

// UTL namespace
namespace UTL
{
   // CONSTANT DECLARATION ****************************************************


   // GLOBAL VARIABLE DECLARATION *********************************************

   // CLASS IMPLEMENTATION ****************************************************

   Search::Search()
      : Object( OBJ_SEARCH, 0 )
   { UTL_TRACE_OBJECTS_NONCONST();
      utl_ParSearch *ptr = new utl_ParSearch();
      HD = ptr -> GetHandle(OBJ_SEARCH);
   }

   //--------------------------------------------------------------------------
   Search::Search( const Object& ot )
      : Object( OBJ_SEARCH, 0 )
   { UTL_TRACE_OBJECTS_NONCONST();
      utl_ObjHdr &ohd = utl_ObjHdr::GetHdr(((Search &)ot).HD);
      utl_ParSearch *ptr = NULL;
      if (ohd.LO.IsLocal && (ohd.LO.Ptr != NULL) && (ohd.LO.Ptr -> GetType() == UTL::OBJ_SEARCH)) {
         const char *name = ohd.LO.Ptr -> GetVMName();
         utl_ParSearch *optr = (utl_ParSearch *)ohd.LO.Ptr;
         if ((name != NULL) && (strlen(name) > 0)) {
            ptr = optr;
            ptr -> IncRefs();
         }
         else
            ptr = new utl_ParSearch(*optr);
      }
      else
      {
         utl_ObjHdr &hd = utl_ObjHdr::GetHdr(HD);
         utl_BasicObj *ptr = NULL;
         hd = utl_StdHdr(OBJ_SEARCH, ptr);
         hd.EO.MType  = UTL_MAGIC_VOID; // ohd.EO.MType;
         hd.EO.TypeUL = false;
      }
   }

   //--------------------------------------------------------------------------
   Search::Search( const Search& ot )
      : Object( OBJ_SEARCH, 0 )
   { UTL_TRACE_OBJECTS_NONCONST();
      utl_ObjHdr &ohd = utl_ObjHdr::GetHdr(((Search &)ot).HD);
      utl_ParSearch *ptr = NULL;
      if (ohd.LO.IsLocal && (ohd.LO.Ptr != NULL) && (ohd.LO.Ptr -> GetType() == UTL::OBJ_SEARCH)) {
         const char *name = ohd.LO.Ptr -> GetVMName();
         utl_ParSearch *optr = (utl_ParSearch *)ohd.LO.Ptr;
         if ((name != NULL) && (strlen(name) > 0)) {
            ptr = optr;
            ptr -> IncRefs();
         }
         else
            ptr = new utl_ParSearch(*optr);
      }
      else
      {
         utl_ObjHdr &hd = utl_ObjHdr::GetHdr(HD);
         utl_BasicObj *ptr = NULL;
         hd = utl_StdHdr(OBJ_SEARCH, ptr);
         hd.EO.MType  = UTL_MAGIC_VOID; // ohd.EO.MType;
         hd.EO.TypeUL = false;
      }
   }

    //--------------------------------------------------------------------------
    Search::Search(const MagicVar & ot)
        : Object(OBJ_SEARCH,0)
    { UTL_TRACE_OBJECTS_NONCONST();
	    utl_ObjHdr &ohd = utl_ObjHdr::GetHdr(((Search &)ot).HD);
        utl_ObjHdr &hd = utl_ObjHdr::GetHdr(HD);
	    utl_BasicObj *ptr = NULL;
	    hd = utl_StdHdr(OBJ_SEARCH, ptr);
        hd.EO.MType  = UTL_MAGIC_VOID; // ohd.EO.MType;
        hd.EO.TypeUL = false;
    }

   //--------------------------------------------------------------------------
   Search::Search( const StringS& the_name )
      : Object( OBJ_SEARCH, 0 )
   { UTL_TRACE_OBJECTS_NONCONST();
      utl_ParSearch *ptr = utl_ParSearch::FindSearch((const char *)the_name);
      if ((ptr == NULL) || (the_name == NULL) || (strlen(the_name) < 1)) {
          ptr = new utl_ParSearch((const char *)the_name);
      }
      else {
          ptr -> IncRefs();
      }
      HD = ptr -> GetHandle(OBJ_SEARCH);
   }

   //--------------------------------------------------------------------------
   Search::Search( const char* the_name )
      : Object( OBJ_SEARCH, 0 )
   { UTL_TRACE_OBJECTS_NONCONST();
      utl_ParSearch *ptr = utl_ParSearch::FindSearch(the_name);
      if ((ptr == NULL) || (the_name == NULL) || (strlen(the_name) < 1)) {
          ptr = new utl_ParSearch(the_name);
      }
      else {
          ptr -> IncRefs();
      }
      HD = ptr -> GetHandle(OBJ_SEARCH);
   }

   //--------------------------------------------------------------------------
   Search::~Search()
   { UTL_TRACE_OBJECTS_NONCONST();
   }

   //--------------------------------------------------------------------------
   Search& Search::operator=( const Object& ot )
   { UTL_TRACE_OBJECTS_NONCONST();
      utl_ObjHdr &ohd = utl_ObjHdr::GetHdr(((Search &)ot).HD);
      utl_ParSearch *ptr = (utl_ParSearch *)(utl_ObjHdr::GetHdr(HD).LO.Ptr);
      if (ohd.LO.IsLocal && (ohd.LO.Ptr != NULL) && (ohd.LO.Ptr -> GetType() == UTL::OBJ_SEARCH)) {
          utl_ParSearch *optr = (utl_ParSearch *)ohd.LO.Ptr;
          const char *name = optr -> GetVMName();
          if ((name != NULL) && (strlen(name) > 0)) {		// named objects work like object references
              if (ptr != NULL) {
                 ptr -> DecRefs();
                 if (ptr -> GetNumRefs() < 1)
                     delete ptr;
              }
              utl_ObjHdr &hd = utl_ObjHdr::GetHdr(HD);
              hd = utl_StdHdr(OBJ_SEARCH, optr);
              optr -> IncRefs();
          }
          else {
             if (ptr == NULL) {
                ptr = new utl_ParSearch();
                HD = ptr -> GetHandle(OBJ_SEARCH);
             }
             (*ptr) = (*optr);
          }
      }
      return( *this );
   }

   //--------------------------------------------------------------------------
   Search& Search::operator=( const Search& ot )
   { UTL_TRACE_OBJECTS_NONCONST();
      utl_ObjHdr &ohd = utl_ObjHdr::GetHdr(((Search &)ot).HD);
      utl_ParSearch *ptr = (utl_ParSearch *)(utl_ObjHdr::GetHdr(HD).LO.Ptr);
      if (ohd.LO.IsLocal && (ohd.LO.Ptr != NULL) && (ohd.LO.Ptr -> GetType() == UTL::OBJ_SEARCH)) {
          utl_ParSearch *optr = (utl_ParSearch *)ohd.LO.Ptr;
          const char *name = optr -> GetName();
          if ((name != NULL) && (strlen(name) > 0)) {		// smart copy named objects
              if (ptr != NULL) {
                 ptr -> DecRefs();
                 if (ptr -> GetNumRefs() < 1)
                     delete ptr;
              }
              utl_ObjHdr &hd = utl_ObjHdr::GetHdr(HD);
              hd = utl_StdHdr(OBJ_SEARCH, optr);
              optr -> IncRefs();
          }
          else {
             if (ptr == NULL) {
                ptr = new utl_ParSearch();
                HD = ptr -> GetHandle(OBJ_SEARCH);
             }
             (*ptr) = (*optr);
          }
      }
      return( *this );
   }

   //--------------------------------------------------------------------------
   Search Search::Find( const StringS& the_name )
   { UTL_TRACE_OBJECTS_NONCONST();
      utl_ParSearch *ptr = utl_ParSearch::FindSearch((const char *)the_name);
      if (ptr != NULL)
          return Search(the_name);
      return UTL_VOID;
   }

   //--------------------------------------------------------------------------
   Search Search::Find( const char* the_name )
   { UTL_TRACE_OBJECTS_NONCONST();
      utl_ParSearch *ptr = utl_ParSearch::FindSearch((const char *)the_name);
      if (ptr != NULL)
          return Search(the_name);
      return UTL_VOID;
   }

   //--------------------------------------------------------------------------
   Search Search::Create( void )
   { UTL_TRACE_OBJECTS_NONCONST();
      Search temp;
      return temp;
   }

   //--------------------------------------------------------------------------
   Search Search::Create( const StringS& the_name )
   { UTL_TRACE_OBJECTS_NONCONST();
      Search temp(the_name);
      if (the_name.Length() > 0) {
         utl_ParSearch *ptr = (utl_ParSearch *)(utl_ObjHdr::GetHdr(temp.HD).LO.Ptr);
         if (ptr != NULL)
            ptr -> IncRefs();                 // need to do this so the named object doesn't get deleted
      }
      return temp;
   }

   //--------------------------------------------------------------------------
   Search Search::Create( const char* the_name )
   { UTL_TRACE_OBJECTS_NONCONST();
      Search temp(the_name);
      if ((the_name != NULL) && (strlen(the_name) > 0)) {
         utl_ParSearch *ptr = (utl_ParSearch *)(utl_ObjHdr::GetHdr(temp.HD).LO.Ptr);
         if (ptr != NULL)
            ptr -> IncRefs();                 // need to do this so the named object doesn't get deleted
      }
      return temp;
   }

   //~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
   Search CreateSearch( void )
   {
      return Search::Create();
   }

   //--------------------------------------------------------------------------
   Search CreateSearch( const StringS& the_name )
   {
      return Search::Create(the_name);
   }

   //--------------------------------------------------------------------------
   Search CreateSearch( const char* the_name )
   {
      return Search::Create(the_name);
   }

   //--------------------------------------------------------------------------
   Axis Search::GetAxis( void ) const
   { UTL_TRACE_OBJECTS_CONST();
      UTL_ErrorTrace trace( "Search::GetAxis()" );
      const utl_ParSearch *ptr = (const utl_ParSearch *)(utl_ObjHdr::GetHdr(HD).LO.Ptr);
      if( ptr == NULL )
      {
         UTL_ReportError( UTL_ERR_INVALID_OBJECT, "No Object", NULL, __FILE__, __LINE__ );
         return UTL_VOID;
      }
      return ptr -> GetAxis();
   }

   //--------------------------------------------------------------------------
   void Search::SetAxis( const Axis& the_axis )
   { UTL_TRACE_OBJECTS_NONCONST();
      UTL_ErrorTrace trace( "Search::SetAxis( const Axis& )" );
      utl_ParSearch *ptr = (utl_ParSearch *)(utl_ObjHdr::GetHdr(HD).LO.Ptr);
      if( ptr == NULL )
      {
         UTL_ReportError( UTL_ERR_INVALID_OBJECT, "No Object", NULL, __FILE__, __LINE__ );
         return;
      }

      if( !the_axis.Valid() )
      {
         UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "Invalid Axis Object",
                          NULL, __FILE__, __LINE__ );
         return;
      }
      ptr -> SetAxis(the_axis);
   }

   //--------------------------------------------------------------------------
   void Search::Restore( bool the_axisOnly )
   { UTL_TRACE_OBJECTS_NONCONST();
      UTL_ErrorTrace trace( "Search::Restore( bool )" );
      utl_ParSearch *ptr = (utl_ParSearch *)(utl_ObjHdr::GetHdr(HD).LO.Ptr);
      if( ptr == NULL )
      {
         UTL_ReportError( UTL_ERR_INVALID_OBJECT, "No Object", NULL,
                          __FILE__, __LINE__ );
         return;
      }

      ptr->Restore( the_axisOnly );
   }

   //--------------------------------------------------------------------------
   StringS Search::GetErrorString( const SearchErrorsS& the_err ) const
   { UTL_TRACE_OBJECTS_CONST();
      UTL_ErrorTrace trace( "Search::GetErrorString( const SearchErrorS& )" );
      const utl_ParSearch *ptr = (const utl_ParSearch *)(utl_ObjHdr::GetHdr(HD).LO.Ptr);
      if( ptr == NULL )
      {
         UTL_ReportError( UTL_ERR_INVALID_OBJECT, "No Object", NULL,
                          __FILE__, __LINE__ );
         return NULL;
      }

      const char* err_str = NULL;
      switch( SEARCH_ERRORS( the_err ))
      {
         case SEARCH_NO_ERRORS:   err_str = "No errors."; break;
         case SEARCH_NO_EXEC:     err_str = "This site was not executed."; break;
         case SEARCH_NO_FAIL:     err_str = "No failing transition found."; break;
         case SEARCH_NO_PASS:     err_str = "No passing transition found."; break;
         case SEARCH_MULTIPLE:    err_str = "Multiple transitions found."; break;
         case SEARCH_BAD_INPUT:   err_str = "Bad input parameters."; break;
         case SEARCH_BAD_AXIS:    err_str = "Axis incomplete or undefined."; break;
         case SEARCH_BAD_MEASURE: err_str = "Bad measure callback."; break;
         case SEARCH_NO_HARDWARE: err_str = "No affected hardware."; break;
         default:
            break;
      }
      if( err_str )
         return StringS( err_str );
      return NULL;
   }

   //--------------------------------------------------------------------------
   int Search::GetNumberOfDependants( void ) const
   { UTL_TRACE_OBJECTS_CONST();
      UTL_ErrorTrace trace( "Search::GetNumberOfDependants()" );
      const utl_ParSearch *ptr = (const utl_ParSearch *)(utl_ObjHdr::GetHdr(HD).LO.Ptr);
      if( ptr == NULL )
      {
         UTL_ReportError( UTL_ERR_INVALID_OBJECT, "No Object", NULL,
                          __FILE__, __LINE__ );
         return 0;
      }

      return ptr->GetNumDependents();
   }

   //--------------------------------------------------------------------------
   int Search::GetNumberOfSteps( void ) const
   { UTL_TRACE_OBJECTS_CONST();
      UTL_ErrorTrace trace( "Search::GetNumberOfSteps()" );
      const utl_ParSearch *ptr = (const utl_ParSearch *)(utl_ObjHdr::GetHdr(HD).LO.Ptr);
      if( ptr == NULL )
      {
         UTL_ReportError( UTL_ERR_INVALID_OBJECT, "No Object", NULL,
                          __FILE__, __LINE__ );
         return 0;
      }

      return ptr->GetNumSteps();
   }

   //--------------------------------------------------------------------------
   SearchErrorsM Search::Execute( const SearchAlgorithmS& the_alg )
   { UTL_TRACE_OBJECTS_NONCONST();
      UTL_ErrorTrace trace( "Search::Execute( const SearchAlgorithmS&, const SearchModeS& )" );
      utl_ParSearch *ptr = (utl_ParSearch *)(utl_ObjHdr::GetHdr(HD).LO.Ptr);
      if( ptr == NULL )
      {
         UTL_ReportError( UTL_ERR_INVALID_OBJECT, "No Object", NULL,
                          __FILE__, __LINE__ );
         return SearchErrorsM( SEARCH_NO_EXEC );
      }

      return ptr->Execute( the_alg );
   }

   //--------------------------------------------------------------------------
   SearchErrorsS Search::ExecuteStep( int the_step )
   { UTL_TRACE_OBJECTS_NONCONST();
      UTL_ErrorTrace trace( "Search::ExecuteStep( int )" );
      utl_ParSearch *ptr = (utl_ParSearch *)(utl_ObjHdr::GetHdr(HD).LO.Ptr);
      if( ptr == NULL )
      {
         UTL_ReportError( UTL_ERR_INVALID_OBJECT, "No Object", NULL,
                          __FILE__, __LINE__ );
         return SearchErrorsS( SEARCH_NO_EXEC );
      }

      int num = ptr->GetNumSteps();
      if(( the_step < 0 ) || ( num < the_step ))
      {
         char temp[256] = "";
         sprintf( temp, "Invalid parameter: The given step, %d, isn't in "
                  "range.  It should be between 0 and %d",
                  the_step, num );
         UTL_ReportError( UTL_ERR_INVALID_PARAMETER, temp, NULL, __FILE__,
                          __LINE__ );
      }

      return ptr->ExecuteStep( the_step );
   }

   //--------------------------------------------------------------------------
   SearchErrorsM Search::ExecuteStep( const IntM &steps )
   {
      UTL_ErrorTrace trace( "Search::ExecuteStep( IntM )" );
      utl_ParSearch *ptr = (utl_ParSearch *)(utl_ObjHdr::GetHdr(HD).LO.Ptr);
      if( ptr == NULL )
      {
         UTL_ReportError( UTL_ERR_INVALID_OBJECT, "No Object", NULL,
                          __FILE__, __LINE__ );
         return SearchErrorsS( SEARCH_NO_EXEC );
      }

      return ptr->ExecuteStep( steps );
   }

   //--------------------------------------------------------------------------
   int Search::GetPresentStep( SITE the_site ) const
   { UTL_TRACE_OBJECTS_CONST();
      UTL_ErrorTrace trace( "Search::GetPresentStep()" );
      utl_ParSearch *ptr = (utl_ParSearch *)(utl_ObjHdr::GetHdr(HD).LO.Ptr);
      if( ptr == NULL )
      {
         UTL_ReportError( UTL_ERR_INVALID_OBJECT, "No Object", NULL,
                          __FILE__, __LINE__ );
         return -1;
      }

      return ptr -> GetPresentStep()[the_site];
   }

   //--------------------------------------------------------------------------
   FloatM Search::GetValue( void ) const
   { UTL_TRACE_OBJECTS_CONST();
      UTL_ErrorTrace trace( "Search::GetValue()" );
      const utl_ParSearch *ptr = (const utl_ParSearch *)(utl_ObjHdr::GetHdr(HD).LO.Ptr);
      if( ptr == NULL )
      {
         UTL_ReportError( UTL_ERR_INVALID_OBJECT, "No Object", NULL,
                          __FILE__, __LINE__ );
         return UTL_VOID;
      }
      return ptr -> GetValue();
   }
   //--------------------------------------------------------------------------
   FloatM Search::GetLastPass( void ) const
   { UTL_TRACE_OBJECTS_CONST();
      UTL_ErrorTrace trace( "Search::GetLastPass()" );
      const utl_ParSearch *ptr = (const utl_ParSearch *)(utl_ObjHdr::GetHdr(HD).LO.Ptr);
      if( ptr == NULL )
      {
         UTL_ReportError( UTL_ERR_INVALID_OBJECT, "No Object", NULL,
                          __FILE__, __LINE__ );
         return UTL_VOID;
      }
      return ptr -> GetLastPass();
   }
   //--------------------------------------------------------------------------
   FloatM Search::GetLastFail( void ) const
   { UTL_TRACE_OBJECTS_CONST();
      UTL_ErrorTrace trace( "Search::GetLastFail()" );
      const utl_ParSearch *ptr = (const utl_ParSearch *)(utl_ObjHdr::GetHdr(HD).LO.Ptr);
      if( ptr == NULL )
      {
         UTL_ReportError( UTL_ERR_INVALID_OBJECT, "No Object", NULL,
                          __FILE__, __LINE__ );
         return UTL_VOID;
      }
      return ptr -> GetLastFail();
   }

   //--------------------------------------------------------------------------
   IntM Search::GetPresentStep( void ) const
   {
      UTL_ErrorTrace trace( "Search::GetPresentStep()" );
      const utl_ParSearch *ptr = (const utl_ParSearch *)(utl_ObjHdr::GetHdr(HD).LO.Ptr);
      if( ptr == NULL )
      {
         UTL_ReportError( UTL_ERR_INVALID_OBJECT, "No Object", NULL,
                          __FILE__, __LINE__ );
         return UTL_VOID;
      }
      return ptr -> GetPresentStep();
   }

   //--------------------------------------------------------------------------
   IntM Search::GetLastPassStep( void ) const
   { UTL_TRACE_OBJECTS_CONST();
      UTL_ErrorTrace trace( "Search::GetLastPassStep()" );
      const utl_ParSearch *ptr = (const utl_ParSearch *)(utl_ObjHdr::GetHdr(HD).LO.Ptr);
      if( ptr == NULL )
      {
         UTL_ReportError( UTL_ERR_INVALID_OBJECT, "No Object", NULL,
                          __FILE__, __LINE__ );
         return UTL_VOID;
      }
      return ptr -> GetLastPassStep();
   }

   //--------------------------------------------------------------------------
   IntM Search::GetLastFailStep( void ) const
   { UTL_TRACE_OBJECTS_CONST();
      UTL_ErrorTrace trace( "Search::GetLastFailStep()" );
      const utl_ParSearch *ptr = (const utl_ParSearch *)(utl_ObjHdr::GetHdr(HD).LO.Ptr);
      if( ptr == NULL )
      {
         UTL_ReportError( UTL_ERR_INVALID_OBJECT, "No Object", NULL,
                          __FILE__, __LINE__ );
         return UTL_VOID;
      }
      return ptr -> GetLastFailStep();
   }

} // namespace UTL
//==============================================================================
