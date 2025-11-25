////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) Trillium A Division of LTX 2002
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Shirley Techasaratoole (rajanee)
// Module:      ProfilerSummary.cxx
// Created:     Mar 18, 2002
//
// Description:
//
// History:     Date           Comments
//              --------  ---  ------------------------------------------------
//              03/18/02  rst  Initial implementation by rajanee
//
////////////////////////////////////////////////////////////////////////////////

// IMPORT -- STANDARD LIBRARIES ************************************************

// IMPORT -- LOCAL LIBRARIES ***************************************************

#include <Profiler/ProfilerSummary.hxx>

// CONSTANT DECLARATION ********************************************************

// GLOBAL VARIABLE DECLARATION *************************************************

// CLASS IMPLEMENTATION ********************************************************

ProfilerInfo::ProfilerInfo( const Function_Info& the_info )
   : my_info( NULL ),
     my_time( 0.0 )
{
   my_info = &the_info.get_info();

   append( the_info );
} // ProfilerInfo::ProfilerInfo */

//------------------------------------------------------------------------------
ProfilerInfo::~ProfilerInfo( void )
{
   my_info = NULL;
   my_time = 0.0;
} // ProfilerInfo::~ProfilerInfo */

//------------------------------------------------------------------------------
int ProfilerInfo::append( const Function_Info& the_info )
{
   if( my_info->is_empty() ) return 0;
   if( !the_info.get_info().is_sameInfoOnly( get_info() )) return 0;

   my_timestamp.push_back ( the_info.time() );
   my_time += the_info.time().elapsed();
   return 1;
} // ProfilerInfo::append */

//------------------------------------------------------------------------------
const Region_Info& ProfilerInfo::get_info( void ) const
{
   static Region_Info item;
   return ( my_info ? *my_info : item );
} // ProfilerInfo::get_info */

//------------------------------------------------------------------------------
ProfilerHow::HowType ProfilerList::HowValue( SortedENUM the_sort )
{
   switch( the_sort )
   {
      case NAMES: return ProfilerHow::DO_NAMES;
      case TIMES: return ProfilerHow::DO_TIMES;
      case CALLS: return ProfilerHow::DO_CALLS;
      default:    break;
   }

   return ProfilerHow::NoOut;
}

//------------------------------------------------------------------------------
void ProfilerList::summarize( const Function_Level& the_list,
                              SortedENUM            the_sorted_by,
                              int                   the_ascending )
{
   if( the_list.is_empty() ) return;

   Iterator_Ptr it( the_list.create_iterator() );
   for( it->beginning(); !it->at_end(); it->forward() )
   {
      const Level_Info* info = ( const Level_Info* )it->current_item();
      if( info && info->get_function() ) summarize( info->get_function() );
   }

   if(( NONE < the_sorted_by ) && ( the_sorted_by < LAST_SORTED ))
      sorting( the_sorted_by, the_ascending );
} // ProfilerList::summarize */

//------------------------------------------------------------------------------
int ProfilerList::total_functions( void ) const
{
   int total = 0;
   for( int ii = 0; ii < total_nodes(); ii++ ) total += total_functions( ii );
   return total;
} // ProfilerList::total_functions */

//------------------------------------------------------------------------------
void ProfilerList::summarize( const Function_List& the_list )
{
   if( the_list.is_empty() ) return;

   Iterator_Ptr it( the_list.create_iterator() );
   for( it->beginning(); !it->at_end(); it->forward() )
      append(( const Function_Info* )it->current_item() );
} // ProfilerList::summarize */

//------------------------------------------------------------------------------
int ProfilerList::append( const Function_Info& the_info )
{
   if( the_info.is_empty() ) return 0;

   static int prev_pos = -1;
   static int prev_idx = -1;

   EV_RefString dscp = the_info.dscp();
   int          pos  = 0;
   if( !dscp.isEmpty() )
   {
      if(( 'A' <= dscp[0] ) && ( dscp[0] <= 'Z' ))
         pos = ( dscp[0] - 'A' ) + 1;
      else if(( 'a' <= dscp[0] ) && ( dscp[0] <= 'z' ))
         pos = ( dscp[0] - 'a' ) + 1;
   }

   if( prev_pos != pos ) prev_idx = -1;

   if( my_list == NULL )
   {
      my_nodes = ( 'z' - 'a' ) + 2;
      my_list  = new PointerKeeper<ProfilerInfo>[my_nodes];
      if( !dscp.isEmpty() && ( dscp[0] == 'E' || dscp[0] == 'e' ))
      {
         int ee = ( 'e' - 'a' ) + 1;
         (( pointer_base* )my_list[ee].ptr_keeper() )->set_grow_size( 100 );
      }
   }

   int found = 0;
   if(( prev_idx >= 0 ) && my_list[pos][prev_idx] )
      if( my_list[pos][prev_idx]->append( the_info )) found = 1;

   for( int ii = 0; !found && ( ii < total_functions( pos ) ); ii++ )
      if( my_list[pos][ii] && my_list[pos][ii]->append( the_info ))
      {
         found = 1;
         prev_idx = ii;
      }

   if( !found ) prev_idx = my_list[pos].add_pointer_address(  new ProfilerInfo( the_info ));
   my_time += the_info.time().elapsed();
   prev_pos = pos;

   return 1;
} // ProfilerList::append */

//------------------------------------------------------------------------------
void ProfilerList::sorting( SortedENUM the_sorted_by, int the_ascending )
{
   my_sort.remove_all_pointers();
   (( pointer_base* )my_sort.ptr_keeper() )->set_grow_size( total_functions() );
   double total_time = get_time();

   for( int ii = 0; ii < total_nodes(); ii++ )
      for( int jj = 0; jj < total_functions( ii ); jj++ )
      {
         const ProfilerInfo* info = my_list[ii][jj];
         if( info && !info->is_empty() )
         {
            ProfilerSummary* ps = new ProfilerSummary( info, total_time );
            int index = lookup_list( info, the_sorted_by, the_ascending );
            if( index >= 0 )
               my_sort.addto_pointer_address( index, ps );
            else
               my_sort.add_pointer_address( ps );
         } // if info
      } // for jj
} // ProfilerList::sorting */

//------------------------------------------------------------------------------
int ProfilerList::lookup_list( const ProfilerInfo* the_info,
                               SortedENUM          the_sorted,
                               int                 the_ascending )
{
   double       info_time = 0.0;
   int          info_call = 0;
   EV_RefString info_dscp;

   switch( the_sorted )
   {
      case NAMES: info_dscp = the_info->dscp(); break;
      case TIMES: info_time = the_info->total_time();    break;
      case CALLS: info_call = the_info->total_called();  break;
      default:    break;
   }

   for( int ii = 0; ii <= my_sort.get_last(); ii++ )
   {
      const ProfilerInfo* sort = get_sort( ii );
      double         sort_time = 0.0;
      int            sort_call = 0;
      EV_RefString   sort_dscp;

      if( sort && !sort->is_empty() )
      {
         switch( the_sorted )
         {
            case NAMES: sort_dscp = sort->dscp(); break;
            case TIMES: sort_time = sort->total_time();    break;
            case CALLS: sort_call = sort->total_called();  break;
            default:    break;
         }

         if( the_ascending )
            switch( the_sorted )
            {
               case NAMES:
                  if( info_dscp < sort_dscp ) return ii;
                  break;
               case TIMES:
                  if( info_time < sort_time ) return ii;
                  break;
               case CALLS:
                  if( info_call < sort_call ) return ii;
                  break;
               default:    break;
            }
         else
            switch( the_sorted )
            {
               case NAMES:
                  if( info_dscp > sort_dscp ) return ii;
                  break;
               case TIMES:
                  if( info_time > sort_time ) return ii;
                  break;
               case CALLS:
                  if( info_call > sort_call ) return ii;
                  break;
               default:    break;
            }
      } // if
   } // for ii

   return -1;
} // ProfilerList::lookup_list */

//==============================================================================
#if defined(AUTOPROFILER_TEST)
void ShowingStuff( const char* the_str, int the_index )
{
   EV_RefString idx;
   idx.sprintf( "idx<%d>", the_index );
   Region_Timer rt( the_str, __FILE__, __LINE__, idx );
   static int ii = 1;
   ii++;
}

int main( int argc, const char* argv[] )
{
   ProfilerControl::toEnable( ProfilerWhere::Everywhere() );
//   ProfilerControl::argumentEnable( argc, argv );
   {
      Region_Timer rt( "MyMain", __FILE__, __LINE__, 0, 0xFFFFFFFF );
      { for( int ii = 0; ii < 10; ii++ )   ShowingStuff( "FirstLoop", ii );  }
      { for( int ii = 0; ii < 100; ii++ )  ShowingStuff( "AnotherOne", ii ); }
   }
   {
      Region_Timer rt( "Second", __FILE__, __LINE__, 0 );
      for( int ii = 0; ii < 20; ii++ ) ShowingStuff( "OutsideLoop", ii );
   }
   { for( int ii = 0; ii < 20; ii++ ) ShowingStuff( "NotSure", ii ); }
   ProfilerControl::toDisable();

//   ProfilerControl::argumentTransfer( "PS", false, false );
   void profiler_setup_test( int argc, const char* argv[] );
   profiler_setup_test( argc, argv );

//   RT_Timer time( 0.0006, 0.0008 );
   
//   ProfilerControl::toPresent( ProfilerWhere::Everywhere(),
//                               ProfilerHow::DO_ALL,
//                               "",
//                               "myResult",
//                               "",
//                               false );

//   ProfilerControl::toPresent( ProfilerWhere::Everywhere(),
//                               ProfilerHow::DO_ALL,
//                               "",
//                               "myResultwTime",
//                                "",
//                                true,
//                                time );



   return 0;
}
#endif
