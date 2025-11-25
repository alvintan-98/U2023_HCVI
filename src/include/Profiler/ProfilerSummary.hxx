////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) Trillium A Division of LTX 2002
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Shirley Techasaratoole (rajanee)
// Module:      ProfilerSummary.hxx
// Created:     Mar 18, 2002
//
// Description:
//
// History:     Date           Comments
//              --------  ---  ------------------------------------------------
//              03/18/02  rst  Initial implementation by rajanee
//______________________________________________________________________________
//
// Definition for member functions for class:
//
////////////////////////////////////////////////////////////////////////////////
//
// Source: /net/khanom1/rajanee/Working/TEST_AREA/AutoProfiler/ProfilerSummary.cxx
//
////////////////////////////////////////////////////////////////////////////////

#if !defined(PROFILERSUMMARY_HXX)
#define PROFILERSUMMARY_HXX

// IMPORT -- STANDARD LIBRARIES ************************************************

// IMPORT -- LOCAL LIBRARIES ***************************************************

#include <Profiler/Function_Level.hxx>
#include <vector>
// CONSTANT DECLARATION ********************************************************

// CLASS DECLARATION ***********************************************************

class ProfilerInfo
{
   public:
      ProfilerInfo( void );
      ProfilerInfo( const Function_Info& the_info );
      ~ProfilerInfo( void );

      int is_empty( void ) const;
      int append( const Function_Info& the_info );

      const Region_Info& get_info( void ) const;

      const char*   dscp( void ) const;
      const char*   file( void ) const;
      int           line( void ) const;
      unsigned int instance_number( void ) const;
      const void*   object( void ) const;

      const EV_RefString& get_full_dscp( void ) const
      {
         static EV_RefString item;
         return( my_info ? my_info->get_full_dscp() : item );
      }

      double          total_time( void ) const;
      int             total_called( void ) const;
      const RT_Timer& time( int the_index ) const;

   private:
      const Region_Info* my_info;  // for storing function information
      double             my_time;  // total time from the list

      std::vector<RT_Timer>  my_timestamp;
}; // class ProfilerInfo */

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
class ProfilerList
{
   public:
      // When NONE, dont do anything to sorting
      enum SortedENUM { NONE, NAMES, TIMES, CALLS, LAST_SORTED };
      static ProfilerHow::HowType HowValue( SortedENUM the_sort );

      ProfilerList( const Function_Level* the_list      = NULL,
                    SortedENUM            the_sorted_by = TIMES,
                    int                   the_ascending = 0 );
      ProfilerList( const Function_Level& the_list,
                    SortedENUM            the_sorted_by = TIMES,
                    int                   the_ascending = 0 );

      ProfilerList( const RT_List* the_list,
                    SortedENUM     the_sorted_by = TIMES,
                    int            the_ascending = 0 );
      ProfilerList( const RT_List& the_list,
                    SortedENUM     the_sorted_by = TIMES,
                    int            the_ascending = 0 );

      ProfilerList( const PointerKeeper<Region_Info>* the_list,
                    SortedENUM                        the_sorted_by = TIMES,
                    int                               the_ascending = 0 );
      ProfilerList( const PointerKeeper<Region_Info>& the_list,
                    SortedENUM                        the_sorted_by = TIMES,
                    int                               the_ascending = 0 );

      ~ProfilerList( void );

      void summarize( const Function_Level* the_list,
                      SortedENUM            the_sorted_by = TIMES,
                      int                   the_ascending = 0 );
      void summarize( const Function_Level& the_list,
                      SortedENUM            the_sorted_by = TIMES,
                      int                   the_ascending = 0 );

      void summarize( const RT_List* the_list,
                      SortedENUM     the_sorted_by = TIMES,
                      int            the_ascending = 0 );

      void summarize( const PointerKeeper<Region_Info>* the_list,
                      SortedENUM                        the_sorted_by = TIMES,
                      int                               the_ascending = 0 );

      int                 total_functions( void ) const;
      double              get_time( void ) const;

      int                 sorted( void ) const;
      const ProfilerInfo* get_sort( int the_index ) const;
      double              get_percent( int the_index ) const;

      void sorting( SortedENUM the_sorted_by = TIMES, int the_ascending = 0 );

   private:
      void summarize( const Function_List* the_list );
      void summarize( const Function_List& the_list );

      int append( const Function_Info* the_info );
      int append( const Function_Info& the_info );

      int lookup_list( const ProfilerInfo* the_info,
                       SortedENUM          the_sort      = TIMES,
                       int                 the_ascending = 0 );
//      int lookup_list( double the_time, int the_ascending = 0 );
//      int lookup_list( int    the_call, int the_ascending = 0 );

      int total_functions( int the_index ) const;
      int total_nodes( void ) const;

      struct ProfilerSummary
      {
            const ProfilerInfo*   my_info;
            double                my_percent;

            ProfilerSummary( const ProfilerInfo* the_info = NULL,
                             double              the_time = 0.0 );
            ~ProfilerSummary( void );
      };

      PointerKeeper<ProfilerInfo>*    my_list;
      int                             my_nodes;
      PointerKeeper<ProfilerSummary>  my_sort;
      double                          my_time;
}; // class ProflierList */

// FUNCTION & PROCEUDRE DECLARATION ********************************************

// Implementation of operator<< is in /vobs/src/primitives/Profiler/Region_Info.cxx
std::ostream& operator<<( std::ostream& os, const ProfilerInfo& the_info );
inline std::ostream& operator<<( std::ostream& os, const ProfilerInfo* the_info )
{ return ( the_info ? operator<<( os, *the_info ) : os ); }

std::ostream& operator<<( std::ostream& os, const ProfilerList& the_list );
inline std::ostream& operator<<( std::ostream& os, const ProfilerList* the_list )
{ return ( the_list ? operator<<( os, *the_list ) : os ); }

// INLINE DEFINITIONS **********************************************************
inline ProfilerInfo::ProfilerInfo( void )
   : my_info( NULL ),
     my_time( 0.0 )
//     my_timestamp( PointerKeeper<RT_Timer>::NO_DELETE )
{} // ProfilerInfo::ProfilerInfo */

//------------------------------------------------------------------------------
inline int ProfilerInfo::is_empty( void ) const
{
   return ( my_info ? my_info->is_empty() : 1 );
} // ProfilerInfo::is_empty */

//------------------------------------------------------------------------------
inline const char* ProfilerInfo::dscp( void ) const
{
   return ( my_info ? my_info->dscp() : "" );
} // ProfilerInfo::dscp */

//------------------------------------------------------------------------------
inline const char* ProfilerInfo::file( void ) const
{
   return ( my_info ? my_info->file() : "" );
} // ProfilerInfo::file */

//------------------------------------------------------------------------------
inline int ProfilerInfo::line( void ) const
{
   return ( my_info ? my_info->line() : 0 );
} // ProfilerInfo::line */

//------------------------------------------------------------------------------
inline double ProfilerInfo::total_time( void ) const
{
   return ( my_time );
} // ProfilerInfo::total_time */

//------------------------------------------------------------------------------
inline int ProfilerInfo::total_called( void ) const
{
   return ( my_timestamp.size() );
} // PorfilerInfo::total_called */

//------------------------------------------------------------------------------
inline const RT_Timer &ProfilerInfo::time( int the_index ) const
{
   return ( my_timestamp[the_index] );
} // ProfilerInfo::time */

//------------------------------------------------------------------------------
inline unsigned int ProfilerInfo::instance_number( void ) const
{
   return ( my_info ? my_info->instance_number() : 0 );
} // ProfilerInfo::instance_number */

//------------------------------------------------------------------------------
inline const void* ProfilerInfo::object( void ) const
{
   return ( my_info ? my_info->object() : 0 );
} // ProfilerInfo::object */

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
inline ProfilerList::ProfilerList( const Function_Level* the_list,
                                   SortedENUM            the_sorted_by,
                                   int                   the_ascending )
   : my_list( NULL ),
     my_nodes( 0 ),
     my_sort(),
     my_time( 0.0 )
{
   summarize( the_list, the_sorted_by, the_ascending );
} // ProfilerList::ProfilerList */

//------------------------------------------------------------------------------
inline ProfilerList::ProfilerList( const Function_Level& the_list,
                                   SortedENUM            the_sorted_by,
                                   int                   the_ascending )
   : my_list( NULL ),
     my_nodes( 0 ),
     my_sort(),
     my_time( 0.0 )
{
   summarize( the_list, the_sorted_by, the_ascending );
} // ProfilerList::ProfilerList */

//------------------------------------------------------------------------------
inline ProfilerList::ProfilerList( const RT_List* the_list,
                                   SortedENUM     the_sorted_by,
                                   int            the_ascending )
   : my_list( NULL ),
     my_nodes( 0 ),
     my_sort(),
     my_time( 0.0 )
{
   summarize( the_list, the_sorted_by, the_ascending );
} // ProfilerList::ProfilerList */

//------------------------------------------------------------------------------
inline ProfilerList::ProfilerList( const RT_List& the_list,
                                   SortedENUM     the_sorted_by,
                                   int            the_ascending )
   : my_list( NULL ),
     my_nodes( 0 ),
     my_sort(),
     my_time( 0.0 )
{
   summarize( the_list, the_sorted_by, the_ascending );
} // ProfilerList::ProfilerList */

//------------------------------------------------------------------------------
inline ProfilerList::ProfilerList( const PointerKeeper<Region_Info>* the_list,
                                   SortedENUM                        the_sorted_by,
                                   int                               the_ascending )
   : my_list( NULL ),
     my_nodes( 0 ),
     my_sort(),
     my_time( 0.0 )
{
   summarize( the_list, the_sorted_by, the_ascending );
} // ProfilerList::ProfilerList */

//------------------------------------------------------------------------------
inline ProfilerList::ProfilerList( const PointerKeeper<Region_Info>& the_list,
                                   SortedENUM                        the_sorted_by,
                                   int                               the_ascending )
   : my_list( NULL ),
     my_nodes( 0 ),
     my_sort(),
     my_time( 0.0 )
{
   summarize( the_list, the_sorted_by, the_ascending );
} // ProfilerList::ProfilerList */

//------------------------------------------------------------------------------
inline ProfilerList::~ProfilerList( void )
{
   if( my_list ) { delete[] my_list;    my_list  = NULL; }
} // ProfilerList::~ProfilerList */

//------------------------------------------------------------------------------
inline void ProfilerList::summarize( const Function_Level* the_list,
                                     SortedENUM            the_sorted_by,
                                     int                   the_ascending )
{
   if( the_list ) summarize( *the_list, the_sorted_by, the_ascending );
} // ProfilerList::summarize */

//------------------------------------------------------------------------------
inline void ProfilerList::summarize( const RT_List* the_list,
                                     SortedENUM     the_sorted_by,
                                     int            the_ascending )
{
   if( the_list ) summarize( *the_list, the_sorted_by, the_ascending );
} // ProfilerList::summarize */

//------------------------------------------------------------------------------
inline void ProfilerList::summarize( const PointerKeeper<Region_Info>* the_list,
                                     SortedENUM                        the_sorted_by,
                                     int                               the_ascending )
{
   if( the_list ) summarize( *the_list, the_sorted_by, the_ascending );
} // ProfilerList::summarize */

//------------------------------------------------------------------------------
inline double ProfilerList::get_time( void ) const
{
   return ( my_time );
} // ProfilerList::get_time */

//------------------------------------------------------------------------------
inline const ProfilerInfo* ProfilerList::get_sort( int the_index ) const
{
   return ( my_sort[the_index] ? ( my_sort[the_index]->my_info ) : NULL );
} // ProfilerList::get_info */

//------------------------------------------------------------------------------
inline double ProfilerList::get_percent( int the_index ) const
{
   return ( my_sort[the_index] ? my_sort[the_index]->my_percent : 0.0 );
} // ProfilerList::get_percent */

//------------------------------------------------------------------------------
inline int ProfilerList::sorted( void ) const
{
   return ( my_sort.get_last() >= 0 );
} // ProfilerList::sorted */

//------------------------------------------------------------------------------
inline void ProfilerList::summarize( const Function_List* the_list )
{
   if( the_list ) summarize( *the_list );
} // ProfilerList::summarize */

//------------------------------------------------------------------------------
inline int ProfilerList::append( const Function_Info* the_info )
{
   return ( the_info ? append( *the_info ) : 0 );
} // ProfilerList::append */

//------------------------------------------------------------------------------
inline int ProfilerList::total_nodes( void ) const
{
   return ( my_nodes );
} // ProfilerList::total_nodes */

//------------------------------------------------------------------------------
inline int ProfilerList::total_functions( int the_index ) const
{
   return (( 0 <= the_index ) && ( the_index < total_nodes() )
           ? ( my_list[the_index].get_last() + 1 )
           : 0 );
} // ProfilerList::total_functions */

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
inline ProfilerList::ProfilerSummary::ProfilerSummary( const ProfilerInfo* the_info,
                                                       double              the_time )
   : my_info( the_info ),
     my_percent( 0.0 )
{
   if( the_info && ( the_time > 0.0 ))
      my_percent = (( the_info->total_time() / the_time ) * 100 );
} // ProfilerList::ProfilerSummary::ProfilerSummary */

//------------------------------------------------------------------------------
inline ProfilerList::ProfilerSummary::~ProfilerSummary( void )
{
   my_info    = NULL;
   my_percent = 0.0;
} // ProfilerList::ProfilerSummary::~ProfilerSummary */

//==============================================================================
#endif // PROFILERSUMMARY_HXX
