////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) Trillium A Division of LTX 2002
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Shirley Techasaratoole (rajanee)
// Module:      AutomateProfiler.hxx
// Created:     Apr 19, 2002
//
// Description:
//
// History:     Date           Comments
//              --------  ---  ------------------------------------------------
//              04/19/02  rst  Initial implementation by rajanee
//______________________________________________________________________________
//
// Definition for member functions for class:
//
////////////////////////////////////////////////////////////////////////////////
//
// Source: /vobs/src/primitives/Profiler/AutomateProfiler.cxx
//
////////////////////////////////////////////////////////////////////////////////

#if !defined(AUTOMATEPROFILER_HXX)
#define AUTOMATEPROFILER_HXX

// IMPORT -- STANDARD LIBRARIES ************************************************

// IMPORT -- LOCAL LIBRARIES ***************************************************

#include <Profiler/ProfilerSummary.hxx>
#include "Profiler/PUTSpecifications.h"
#include <stdint.h>

// CONSTANT DECLARATION ********************************************************

// CLASS DECLARATION ***********************************************************

class AutoProfilerTestSummary
{
   public:
      static AutoProfilerTestSummary* instance( void ) { return my_summary; }
      static AutoProfilerTestSummary* instance( const EV_RefString& the_path )
      {
         if( my_summary == NULL )
            my_summary = new AutoProfilerTestSummary( the_path );
         return my_summary;
      }

      ~AutoProfilerTestSummary( void )
      {
         my_max_length = 0;
      }

      static int chkNadd_test( const char* the_name );
      static int set_time( int the_pos, double the_time );
      static const char* get_name( int the_pos );
      static void reset( void )
      {
         if( my_summary ) { delete my_summary;   my_summary = NULL; }
      }

      static void show_summarize( const char*              the_file      = NULL,
                                  ProfilerList::SortedENUM the_sort      = ProfilerList::NONE,
                                  bool                     the_ascending = false,
                                  const char*              the_program   = NULL,
                                  const ProfilerHow&       the_how       = ProfilerHow::NoOut );

   protected:
      AutoProfilerTestSummary( const EV_RefString& the_path = "" );

   private:
      int lookupNadd( const char* the_name );
      int sorting( ProfilerList::SortedENUM the_sort,
                   bool                     the_ascending = false );
      void pretty_print( const char*              the_file,
                         ProfilerList::SortedENUM the_sort,
                         bool                     the_ascending,
                         const char*              the_program,
                         const ProfilerHow&       the_how,
                         bool                     generate_csv );
      void display_result( std::ostream& os, const char* the_program );
      void display_html( std::ostream&           os,
                         const char*        the_program,
                         const ProfilerHow& the_how );

      struct TestResult
      {
            char*  my_name;
            double my_time;

            TestResult( const char* the_name = NULL )
               : my_name(( the_name && the_name[0] ) ? strdup( the_name ) : NULL ),
                 my_time( 0.0 )
            {}

            ~TestResult( void )
            { if( my_name ) free( my_name );    my_name = NULL; }
      }; // struct TestResult

      struct NameInstance
      {
            const char* my_name;
            int         my_instance;
            NameInstance( const char* the_name = NULL )
               : my_name( the_name ),
                 my_instance(( the_name && the_name[0] ) ? 1 : 0 )
            {}
            ~NameInstance( void ) {}
      }; // struct NameInstance

      int lookup_list( const TestResult*        the_info,
                       ProfilerList::SortedENUM the_sort,
                       bool                     the_ascending = false );

      EV_RefString                 my_path;
      unsigned                     my_max_length; // length of maximum string
      PointerKeeper<TestResult>    my_list;
      PointerKeeper<TestResult>    my_sort;
      PointerKeeper<NameInstance>  my_names;

      static AutoProfilerTestSummary*  my_summary;
}; // class AutoProfilerTestSummary

// FUNCTION & PROCEUDRE DECLARATION ********************************************

// INLINE DEFINITIONS **********************************************************

//------------------------------------------------------------------------------

#endif // AUTOMATEPROFILER_HXX
