////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) Trillium A Division of LTX 1996
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Shirley Techasaratoole (rajanee)
// Module:      Region_Info.cxx
// Created:     Oct 29, 1996
//
// Description: Information for measuring region performance which includes
//              1. description of what is measuring, i.e. main procedure
//              2. file name of the region being measured, i.e. Region_Info.cxx
//              3. line number of the region being measured, i.e. 15
//              4. time when the event is being measured, i.e. 2:35 PM
//              6. object,
//              7. instance number from Region Timer
//
// History:     Date        Comments
//              --------    ----------------------------------------------------
//              10/29/96    Initial implementation by rajanee
//              03/22/02    Adding ProfilerInfo's overlaod operator<< because
//                          of the width
//______________________________________________________________________________
//
// Notes:       The class, Region_Info, never copies the string.  Just do the
//              pointer copier.  A caution must be taken in implementing this
//              class.
//
////////////////////////////////////////////////////////////////////////////////

// IMPORT -- STANDARD LIBRARIES ************************************************

#include <numeric>
#include <vector>
#include <algorithm>
#include <cmath>

// IMPORT -- LOCAL LIBRARIES ***************************************************

#include "ProfilerNested.hxx"
#include "AutomateProfiler.hxx"
#include "Profiler/ProfilerTimer.hxx"

using namespace std;

// CONSTANT DECLARATION ********************************************************

const unsigned DSCP_WIDTH = 40;       // description field in region timer
const unsigned LINE_WIDTH =  5;       // line number field in region timer
const unsigned TYPE_WIDTH = 10;       // event type field in region timer
const unsigned PRECISION  =  4;       // precision for the time
const unsigned TIME_WIDTH =  7;       // width of the time
      unsigned MAX_DSCP   = DSCP_WIDTH;
      unsigned MAX_TIME   = TIME_WIDTH;
      unsigned MAX_PREC   = PRECISION;
      unsigned DSCP_NEST  = DSCP_WIDTH;

const EV_RefString AllUnits( "ALL" );
const char* ProfilerShowLine = getenv( "ProfilerShowLine" );

// GLOBAL VARIABLE DECLARATION *************************************************

EV_RefString UNIT( AllUnits );
std::string Delim ("");
EV_RefString TIME_FORMAT;

std::stack<EV_RefString> Region_Info::my_globalContext; // static class member

// CLASS IMPLEMENTATION ********************************************************
Region_Info::Region_Info( void )
   : my_description(),
     my_context(),
     my_filename( 0 ),
     my_linenumber( 0 ),
     my_event_time( RT_Timer() ),
     my_event_type( UNKNOWN ),
     my_instance_number( 0 ),
     my_object( 0 ),
     my_full_dscp(),
     my_comment(),
     my_end_user( false ),
     my_object_name(),
     my_object_id(),
     my_updateFullDscp( false ),
     my_node(),
     my_node_pos(),
     stats()
{} // Region_Info::Region_Info */

//------------------------------------------------------------------------------
Region_Info::Region_Info(  const char*       the_description,
                           const char*       the_filename,
                           int               the_linenumber,
                           event_enum        the_event_type,
                           const void*       the_object,
                           unsigned int     the_instance_number,
                           const char*       the_comment,
                           ProfilerWho       the_end_user )
   : my_description( the_description ),
     my_context( getGlobalContext() ),
     my_instrument(),
     my_filename( the_filename ),
     my_linenumber( the_linenumber ),
     my_event_time(),
     my_event_type( the_event_type ),
     my_instance_number( the_instance_number ),
     my_object( the_object ),
     my_full_dscp( the_description ),
     my_comment( the_comment ),
     my_end_user( the_end_user ),
     my_object_name(),
     my_object_id(),
     my_updateFullDscp( false ),
     my_node(),
     my_node_pos(),
     stats()
{
    set_instrument();
} // Region_Info::Region_Info */

//------------------------------------------------------------------------------
Region_Info::Region_Info(  const char*         the_description,
                           const char*         the_filename,
                           int                 the_linenumber,
                           event_enum          the_event_type,
                           const void*         the_object,
                           unsigned int       the_instance_number,
                           const EV_RefString& the_comment,
                           ProfilerWho         the_end_user )
   : my_description( the_description ),
     my_context( getGlobalContext() ),
     my_instrument(),
     my_filename( the_filename ),
     my_linenumber( the_linenumber ),
     my_event_time(),
     my_event_type( the_event_type ),
     my_instance_number( the_instance_number ),
     my_object( the_object ),
     my_full_dscp( the_description ),
     my_comment( the_comment ),
     my_end_user( the_end_user ),
     my_object_name(),
     my_object_id(),
     my_updateFullDscp( false ),
     my_node(),
     my_node_pos(),
     stats()
{ 
    set_instrument();
} // Region_Info::Region_Info */

//------------------------------------------------------------------------------
Region_Info::Region_Info(  const char*         the_description,
                           const char*         the_filename,
                           int                 the_linenumber,
                           event_enum          the_event_type,
                           const EV_RefString& the_object,
                           unsigned int       the_instance_number,
                           ProfilerWho         the_end_user )
   : my_description( the_description ),
     my_context( getGlobalContext() ),
     my_instrument(),
     my_filename( the_filename ),
     my_linenumber( the_linenumber ),
     my_event_time(),
     my_event_type( the_event_type ),
     my_instance_number( the_instance_number ),
     my_object( NULL ),
     my_full_dscp( the_description ),
     my_comment( the_object ),
     my_end_user( the_end_user ),
     my_object_name(),
     my_object_id(),
     my_updateFullDscp( false ),
     my_node(),
     my_node_pos(),
     stats()
{
    set_instrument();
} // Region_Info::Region_Info */

//------------------------------------------------------------------------------
void Region_Info::destroy( void )
{
//    my_description      = 0;
   my_context          = 0;
   my_instrument       = NULL;
   my_filename         = 0;
   my_linenumber       = 0;
   my_event_time       = RT_Timer();
   my_event_type       = UNKNOWN;
   my_instance_number  = 0;
   my_object           = 0;
   my_end_user         = 0;
   my_updateFullDscp   = false;
} // Region_Info::destroy */

//------------------------------------------------------------------------------
const char* Region_Info::type( void ) const
// RETURNS: the string corresponding to the event_type
{
   switch( my_event_type )
   {
      case ENTER:   return "ENTRANCE";
      case EVENT:   return "EVENT";
      case EXIT:    return "EXIT";
      case UNKNOWN: return "UNKNOWN";
   } // switch
   return "UNKNOWN";
} // Region_Info::type */

//------------------------------------------------------------------------------
Region_Info& Region_Info::operator=( const Region_Info& the_info )
{
   TR_DEBUG7( PROFILER, BIT_3, FALSE, "Region_Info::operator= - Before\n"
              " ==> %20s %20s %4d %12.5f %10s %5d 0x%x", dscp(), file(), line(),
              time().get_stamp(), type(), instance_number(), object() );
   if( this != &the_info )
   {
      TR_DEBUG6( PROFILER, BIT_3, FALSE, "Region_Info::operator= - Info given\n"
                 " ==> %20s %20s %4d %12.5f %10s 0x%x",
                 the_info.dscp(), the_info.file(), the_info.line(),
                 the_info.time().get_stamp(), the_info.type(),
                 the_info.object() );
      my_description      = the_info.my_description;
      my_context          = the_info.my_context;
      my_instrument           = the_info.my_instrument;
      my_filename         = the_info.my_filename;
      my_linenumber       = the_info.my_linenumber;
      my_event_time       = the_info.my_event_time;
      my_event_type       = the_info.my_event_type;
      my_instance_number  = the_info.my_instance_number;
      my_object           = the_info.my_object;
      my_full_dscp        = the_info.my_full_dscp;
      my_comment          = the_info.my_comment;
      my_end_user         = the_info.my_end_user;
      my_object_name      = the_info.my_object_name;
      my_object_id        = the_info.my_object_id;
      my_updateFullDscp   = the_info.my_updateFullDscp;
      stats               = the_info.stats;
   } // else if this and the_info is not pointed to same location

   TR_DEBUG7( PROFILER, BIT_3, FALSE, "Region_Info::operator= - After\n"
              " ==> %20s %20s %4d %12.5f %10s %5d 0x%x", dscp(), file(), line(),
              time().get_stamp(), type(), instance_number(), object() );
   return *this;
} // Region_Info::operator= */

//------------------------------------------------------------------------------
bool Region_Info::operator==( const Region_Info& the_info ) const
// RETURNS: TRUE if and only if the info given is the same as *this.  This check
//          for description, filename, linenumber, instance number, and object.
//          For description and filename, it checks the address pointer.  If not
//          the same, a string check is used.
// RECEIVE: the_info - info to be checked against.
{
   if( is_sameInfoOnly( the_info ))
   {
      if( my_comment.hasString() )
         return ( bool(   ( my_instance_number == the_info.my_instance_number )
                       && ( my_comment         == the_info.my_comment )));
      else
         return ( bool(   ( my_instance_number == the_info.my_instance_number )
                       && ( my_object          == the_info.my_object )));
   }
   return false;
} // Region_Info::operator== */

//------------------------------------------------------------------------------
void Region_Info::set_nameNid( void )
{}

//------------------------------------------------------------------------------
void Region_Info::set_full_dscp( void )
{
   if( my_updateFullDscp ) return;

   if( my_comment.hasString() && ( get_my_object() == NULL ))
   {
      my_full_dscp = my_description;
      my_full_dscp += " [" + my_comment + "]";
   }
   else
   {
      my_full_dscp = my_object_id;
      int empty = isObjectNameEmpty() && isObjectIdEmpty();
      if( !empty ) my_full_dscp += ": ";
      my_full_dscp += my_object_name;
      if( !empty ) my_full_dscp += " [";
      my_full_dscp += my_description;
      if( my_comment.hasString() ) my_full_dscp += ": " + my_comment;
      if( !empty ) my_full_dscp += "]";
   }

   my_updateFullDscp = true;
   if( my_full_dscp.length() > MAX_DSCP ) MAX_DSCP = my_full_dscp.length();
}

//------------------------------------------------------------------------------
// Two Region_Info entries are the same if description, context, instrument, filename and linenumber match
bool Region_Info::is_sameInfoOnly( const Region_Info& the_info ) const
{
   bool same = true;

   if (my_description.isNull() != the_info.my_description.isNull())
       same = false;
   else if (!my_description.isNull() && !the_info.my_description.isNull() && my_description != the_info.my_description) 
       same = false;
   else if (my_context.isNull() != the_info.my_context.isNull())
       same = false;
   else if (!my_context.isNull() && !the_info.my_context.isNull() && my_context != the_info.my_context) 
       same = false;
   else if ((my_filename != NULL) != (the_info.my_filename != NULL))
       same = false;
   else if (my_filename != NULL && the_info.my_filename != NULL && strcmp( my_filename, the_info.my_filename ) != 0)
       same = false;
   else if (my_linenumber != the_info.my_linenumber)
       same = false;

   return same;
} // Region_Info::is_sameInfoOnly */

//------------------------------------------------------------------------------
void* Region_Info::operator new( size_t, void* the_buf )
// PURPOSE: placement new
// RECEIVE: the_buf - buffer for placement
{
   return the_buf;
} // Region_Info::operator new */

//------------------------------------------------------------------------------
void display_description( ostream& os, unsigned the_max, const char* the_dscp )
{
    //
    // replace any instances of ',' that might be in the description with space
    string dscp = (the_dscp) ? the_dscp : "";
    if (Delim == ",")
    {
        for (size_t pos = dscp.find_first_of (','); pos != std::string::npos; pos = dscp.find_first_of (','))
            dscp[pos] = ' ';
    }
   os << " " << dscp << Delim;

   unsigned len = dscp.size();
   if( ProfilerWho::isMe( ProfilerWho::InternalUsed ) && ( len < the_max ))
      os << EV_String( the_max - len, ' ' ) << "  ";
}

//------------------------------------------------------------------------------
bool toDisplayLineNFile( void )
{
   if( ProfilerWho::isMe( ProfilerWho::InternalUsed ))
   {
      if(( ProfilerShowLine == NULL ) || strcmp( ProfilerShowLine, "no" ))
         return true;
      return false;
   }

   if( ProfilerShowLine && strcmp( ProfilerShowLine, "no" )) return true;
   return false;
}

//------------------------------------------------------------------------------
void display_lineNfile( ostream& os, unsigned the_line, const char* the_file )
{
   if( toDisplayLineNFile() )
   {
      os << setw( LINE_WIDTH ) << the_line << Delim;
      if( the_file ) os << the_file << Delim;
   }
   os << endl;
}

//------------------------------------------------------------------------------
void Region_Info::show_as_list( ostream&   os,
                                const char the_description[] ) const
// PURPOSE: To show region information as follows:
//           description  start_time  event_type  instance_number  linenumber
//           filename
// RECEIVE: os              - output stream
//          the_description - the description to be printed
{
   if( is_empty() || ( the_description == 0 ) || ( the_description[0] == 0 ))
      return;
   if( !ProfilerControl::withinTimeFrame( time() )) return;

   time().displayTime( os, RT_Timer::ELAPSED_START );

   os.setf( ios::left );
   os << "   " << setw( TYPE_WIDTH ) << type();
   os.unsetf( ios::left );

   os << setw( LINE_WIDTH + 2 ) << instance_number();
   display_description( os, MAX_DSCP, the_description );
   display_lineNfile( os, line(), file() );
} // Region_Info::show_as_list */

//------------------------------------------------------------------------------
void Region_Info::show_as_level( ostream& os ) const
{
   show_as_level( os, time(), get_full_dscp() );
} // Region_Info::show_as_level */

//------------------------------------------------------------------------------
ostream& operator<<( ostream& os, const Region_Info::PerformanceStats & stats );

void Region_Info::show_as_level( ostream&        os,
                                 const RT_Timer& the_time,
                                 const char      the_description[] ) const
// PURPOSE: To show region information as follows:
//           description  RT_Timer  linenumber  filename
// RECEIVE: os              - output stream
//          the_time        - the time to be printed   
//          the_description - the description to be printed
{
   if( is_empty() || ( the_description == 0 ) || ( the_description[0] == 0 ))
      return;
   if( !ProfilerControl::withinTimeFrame( the_time )) return;

   if( !ProfilerControl::PUTControl::enabled() )
      os << the_time;
   else
      os << stats;

   display_description( os, MAX_DSCP, the_description );
   display_lineNfile( os, line(), file() );
} // Region_Info::show_as_level */

//------------------------------------------------------------------------------
void header_for_lineNfilename( ostream& os )
{
   if( toDisplayLineNFile() )
   {
      os.setf( ios::right );
       os << setw( LINE_WIDTH ) << "LINE" << setw(0) << Delim
          << setw( LINE_WIDTH ) << "  FILE NAME" << setw(0)  << Delim;
      os.unsetf( ios::right );
   }
   os << endl;
}

//------------------------------------------------------------------------------
void header_for_sequence( ostream& os )
// PURPOSE: prints the header for Region_Info::show_as_list
// RECEIVE: os - the output stream
{
   RT_Timer::displayHeader( os, RT_Timer::ELAPSED_START );

   os << "  " << setw( TYPE_WIDTH ) << "EVENT TYPE" << setw(0) << Delim
      << setw( LINE_WIDTH + 3 ) << "NUMBER" << setw(0) << Delim;

   display_description( os, MAX_DSCP, "DESCRIPTIONS" );
   header_for_lineNfilename( os );
} // header_for_sequence */

//------------------------------------------------------------------------------
void header_for_level( ostream& os )
// PURPOSE: prints the header for Region_Info::show_as_level
// RECEIVE: os - the output stream
{
   RT_Timer::displayHeader( os, RT_Timer::ELAPSED_ALL );
   display_description( os, MAX_DSCP, "DESCRIPTIONS" );
   header_for_lineNfilename( os );
} // header_for_level */

//------------------------------------------------------------------------------
void header_for_summary( ostream& os )
// PURPOSE: prints the header for ProfilerInfo
// RECEIVE: os - the output stream
{
   os << "PERCENT" << Delim << " #CALLS" << Delim;

   RT_Timer::displayHeader( os, RT_Timer::TOTAL_TIME );
   display_description( os, MAX_DSCP, "DESCRIPTIONS" );
   header_for_lineNfilename( os );
} // header_for_summary */

//------------------------------------------------------------------------------
void header_for_functime( ostream& os, bool the_from )
{
   if( the_from ) os << " FROM" << Delim;

   RT_Timer::displayHeader( os, RT_Timer::ELAPSED_TIME );
   display_description( os, MAX_DSCP, "DESCRIPTIONS" );
   header_for_lineNfilename( os );
}

//------------------------------------------------------------------------------
void header_for_nestlevl( ostream& os, unsigned the_maxLevel, bool the_from )
{
   if( MAX_DSCP > DSCP_WIDTH ) DSCP_NEST = MAX_DSCP + the_maxLevel;

   if( the_from ) os << " FROM " << Delim;
   
   RT_Timer::displayHeader( os, RT_Timer::ELAPSED_ALL );

   os << " LEVEL" << Delim;
   display_description( os, DSCP_NEST, "DESCRIPTIONS" );
   header_for_lineNfilename( os );
}

//------------------------------------------------------------------------------
void header_for_nestcount( ostream& os )
{
   os << " COUNT" << Delim;
}

//------------------------------------------------------------------------------
ostream& operator<<( ostream& os, const RT_Timer& the_time )
// PURPOSE: prints out the RT_Timer information.  If start time exists, t prints
//          start time, stop time and elapsed time.  The stop time and elapsed
//          time are printed if both start time and stop time exist.  If no
//          start time exists, time stamp is printed.
// RECEIVE: os   - output stream where the region timer time is to be shown.
//          time - a region timer timer information.
// OUTPUT:       xx.xxxxx    xx.xxxxx    xx.xxxxx     OR   xxxxxx.xxxxx
{
   return the_time.displayTime( os );
} // overload operator<< for RT_Timer */

//------------------------------------------------------------------------------
ostream& operator<<( ostream& os, const Region_Info& the_info )
// PURPOSE: prints out the Region_Info information.  It prints the description,
//          filename, line number, time stamp, type of event, and level nested.
// RECEIVE: os       - output stream where the region timer information is to be
//                     shown.
//          the_info - region timer information.
// OUTPUT:  description  start_time  EVENT_TYPE  instance_number linenumber
//          filename.
{
   if( the_info.is_empty() ) return os;
   if( !ProfilerControl::withinTimeFrame( the_info.time() )) return os;

   the_info.time().displayTime( os, RT_Timer::ELAPSED_START );

   os.setf( ios::left );
   os << "   " << setw( TYPE_WIDTH ) << the_info.type() << Delim;
   os.unsetf( ios::left );

   os << setw( LINE_WIDTH + 1 ) << the_info.instance_number() << Delim << " ";

   display_description( os, MAX_DSCP, the_info.full_dscp() );
   display_lineNfile( os, the_info.line(), the_info.file() );
   return os;
} // overload operator<< for Region_Info */

//------------------------------------------------------------------------------
ostream& operator<<( ostream& os, const Region_Info* the_info )
// PURPOSE: prints out the Region_Info information.  It prints the description,
//          filename, line number, time stamp, type of event, and level nested.
// RECEIVE: os       - output stream where the region timer information is to be
//                     shown.
//          the_info - region timer information.
// OUTPUT:  description  start_time  EVENT_TYPE  instance_number linenumber
//          filename.
{
   if( the_info == 0 ) return os;
   return operator<<( os, *the_info );
} // overload operator<< for Region_Info */

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
ostream& operator<<( ostream& os, const ProfilerInfo& the_info )
{
   os.setf( ios::right );
   os << setw( LINE_WIDTH ) << the_info.total_called() << Delim << " ";
   os.unsetf( ios::right );

   os << RT_Timer::engFormat( the_info.total_time() ) << Delim;
   display_description( os, MAX_DSCP, the_info.dscp() );
   display_lineNfile( os, the_info.line(), the_info.file() );

   return os;
} // overloaded operator<< for ProfilerInfo */

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
ostream& operator<<( ostream& os, const ProfilerList& the_list )
{
   if( !the_list.sorted() ) return os;

   header_for_summary( os );
   for( int ii = 0; ii < the_list.total_functions(); ii++ )
   {
      os.setf( ios::fixed );
      os.precision( 2 );
      os << setw( LINE_WIDTH+1 ) << the_list.get_percent( ii ) << "%" << Delim << " ";
      os.unsetf( ios::fixed );

      os << the_list.get_sort( ii );
   }
   
   return os;
} // overloaded operator<< for ProfilerList */

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
void AutoProfilerTestSummary::display_result( ostream&    os,
                                              const char* the_program )
{
   if( the_program && the_program[0] ) os << the_program << endl << endl;

   unsigned length = (( my_max_length > ( MAX_DSCP / 2 ))
                      ? ( my_max_length + 5 ) : ( MAX_DSCP / 2 ));
   for( int ii = 0; ii <= my_sort.get_last(); ii++ )
      if( my_sort[ii] )
      {
          std::string name = (my_sort[ii]->my_name) ? my_sort[ii]->my_name : "";
          name += Delim;
          os.setf( ios::left );
          os << setw( length ) << name;
          os.unsetf( ios::left );

          os << RT_Timer::engFormat( my_sort[ii]->my_time ) << Delim
            << endl;
      }

   os.unsetf( ios::fixed | ios::left );
} // AutoProfilerTestSummary::display_result */

//------------------------------------------------------------------------------
void AutoProfilerTestSummary::display_html( ostream&           os,
                                            const char*        the_program,
                                            const ProfilerHow& the_how )
{
   os << "<html>" << endl
      << "<head>" << endl
      << "   <meta http-equiv=\"Content-Type\" content=\"text/html; charset=iso-8859-1\">" << endl
      << "   <meta name=\"GENERATOR\">" << endl
      << "</head>" << endl
      << "<body>" << endl;

   if( the_program && the_program[0] )
      os << "<p><tt>" << the_program << " <a href=\"info\">[Info]</a></tt>"
         << endl << "<br>" << endl;

   unsigned max = ( DSCP_WIDTH - 10 ) + MAX_TIME;
   if( my_max_length > max ) max = my_max_length + 5 + MAX_TIME;

   for( int ii = 0; ii <= my_sort.get_last(); ii++ )
      if( my_sort[ii] )
      {
         EV_RefString ttStr( RT_Timer::engFormat( my_sort[ii]->my_time, true ));
         unsigned len = strlen( my_sort[ii]->my_name ) + ttStr.length();
         EV_RefString space(( max > len ? max - len : 0 ), "&nbsp;" );

         os << "<br><tt>" << my_sort[ii]->my_name << space << " " << ttStr;

         for( int jj = 0; ProfilerHow::Ary[jj] != ProfilerHow::DO_HTML; jj++ )
            if( the_how.isSet( ProfilerHow::Ary[jj] ))
            {
               const char* ext = ProfilerHow::extension( ProfilerHow::Ary[jj] );
               os << " <a href=\"" << my_sort[ii]->my_name
                  << ext << "\">[" << ( ext+1 ) << "]</a>";
            }

         os << "</tt>" << endl;
      }
   
   os << "</body>" << endl << "</html>" << endl;
} // AutoProfilerTestSummary::display_html */

//==============================================================================
bool ProfilerPresent::showPSInfo( ostream& os ) const
{
   if( my_pl == NULL ) return false;
   if( my_name.hasString() ) os << "Profiler summary for " << my_name << endl;

   os << "Total Run Times: "
      << RT_Timer::engFormat( ProfilerControl::getLastElapsedTime(), true )
      << "               Total Accumulated Times: "
      << RT_Timer::engFormat( my_pl->get_time(), true )
      << endl << endl
      << my_pl << endl;

   return true;
}

//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
bool ProfilerNested::showFuncTimed( ostream& os, bool the_from ) const
{
   if(( my_info == NULL ) || my_info->is_empty() ) return false;

   const char* name = my_name ? my_name : " ";

   os.setf( ios::left );
   if( the_from ) os << " " << setw( 4 ) << name << Delim;
   os.unsetf( ios::left );

   my_info->time().displayTime( os, RT_Timer::ELAPSED_TIME );
   display_description( os, MAX_DSCP, my_info->full_dscp() );
   display_lineNfile( os, my_info->line(), my_info->file() );
   return true;
}

//------------------------------------------------------------------------------
bool ProfilerNested::nestedDisplay( ostream& os, bool  the_from,
                                    const RT_Timer&    the_time,
                                    const Region_Info& the_info ) const
{
   if( the_info.is_empty() ) return false;

   const char* name = my_name ? my_name : " ";
   if( the_from ) os << " " << setw( 4 ) << name << Delim << " ";

   if( !ProfilerControl::PUTControl::enabled() )
      the_time.displayTime( os, RT_Timer::ELAPSED_ALL );
   else
      os << the_info.get_stats();

   os << " " << setw( LINE_WIDTH - 2 ) << my_level << Delim << "  ";
   EV_RefString dscp( EV_RefString( my_level, ' ' ) + the_info.get_full_dscp() );
   display_description( os, DSCP_NEST, dscp );
   display_lineNfile( os, the_info.line(), the_info.file() );
   return true;
}

//==============================================================================
void ProfilerControl::resetMaxCharDscp( void )
{
   MAX_DSCP  = DSCP_WIDTH;
   DSCP_NEST = DSCP_WIDTH;
   MAX_TIME  = TIME_WIDTH;
}

//------------------------------------------------------------------------------
void ProfilerControl::updateMaxChar4Time( void )
{
   // the time field is the precicion + 1 char for the '.' + 1 char for the ' '
   // + either 5 digits to the left of the decimal point or 3 digits and a 2 char unit
   int time_format_width = MAX_PREC + 7;
   int header_width = TIME_WIDTH; // header width is 7, which is the width of "ELAPSED"

   if ( !UNIT.isEmpty() && UNIT != AllUnits)
       header_width += 4; // adds (mS) to the header, so we need 4 more digits

   MAX_TIME = std::max (header_width, time_format_width);
   // make room for units if they will be displayed in the time field
   int time_field_width = (UNIT == AllUnits) ? (MAX_TIME-2) : MAX_TIME;
   TIME_FORMAT.sprintf( "%%%d.%df", time_field_width, MAX_PREC );
}

//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
unsigned RT_Timer::getPrecision()
{
    return MAX_PREC;
}

void RT_Timer::updatePrecision( unsigned the_value )
{
   MAX_PREC = the_value;
}

//------------------------------------------------------------------------------
const EV_RefString & RT_Timer::getUnit()
{
    return UNIT;
}

void RT_Timer::updateUnit( const char* the_unit )
{
   UNIT.destroy();
   if( the_unit == NULL ) return;

   UNIT = AllUnits;
   switch( the_unit[0] )
   {
      case 'a':
      case 'f':
      case 'p':
      case 'n':
      case 'u':
      case 'm':
      case 'K':
      case 'M':
      case 'G':
      case 'T':
      case 'P':
      case 'E':
         UNIT = the_unit;
         break;

      default: break;
   }
}

void RT_Timer::updateDelim( const char *delim )
{
    Delim = delim;
}

unsigned savePrecision = 0;
EV_RefString saveUnit = "";

void RT_Timer::enterCsvMode()
{
    savePrecision = RT_Timer::getPrecision();
    saveUnit = RT_Timer::getUnit();
    RT_Timer::updateDelim (",");
    RT_Timer::updateUnit ("m");
    // PUT mode needs more precision in the csv files than 2 digits
    if( !ProfilerControl::PUTControl::enabled() )
       RT_Timer::updatePrecision (2);
    else
       RT_Timer::updatePrecision (6);
}
void RT_Timer::exitCsvMode()
{
    RT_Timer::updateDelim ("");
    RT_Timer::updateUnit (saveUnit);
    RT_Timer::updatePrecision (savePrecision);
}

//------------------------------------------------------------------------------
EV_RefString RT_Timer::engFmtHelper( double      the_time,
                                     bool        the_unitShown,
                                     const char* the_unitGiven )
{
   EV_RefString time;
   time.sprintf( TIME_FORMAT.getSafeString(),
                 timeEngNotion( the_time,
                                ( the_unitGiven ? the_unitGiven : UNIT.getSafeString() )));

   if( the_unitShown )
   {
      if( the_unitGiven && the_unitGiven[0] )
         time += the_unitGiven;
      else if( UNIT.hasString() && ( UNIT != AllUnits ))
         time += UNIT + "s";
   }

   return time;
}

//------------------------------------------------------------------------------
EV_RefString RT_Timer::engFormat( double      the_time,
                                  bool        the_unitShown )
{
   if( UNIT != AllUnits )  return engFmtHelper( the_time, the_unitShown );
   if( the_time >= 1e18  ) return engFmtHelper( the_time, true, "Es" );
   if( the_time >= 1e15  ) return engFmtHelper( the_time, true, "Ps" );
   if( the_time >= 1e12  ) return engFmtHelper( the_time, true, "Ts" );
   if( the_time >= 1e9   ) return engFmtHelper( the_time, true, "Gs" );
   if( the_time >= 1e6   ) return engFmtHelper( the_time, true, "Ms" );
   if( the_time >= 1e3   ) return engFmtHelper( the_time, true, "Ks" );
   if( the_time >= 1e0   ) return engFmtHelper( the_time, true, " s" );
   if( the_time >= 1e-3  ) return engFmtHelper( the_time, true, "ms" );
   if( the_time >= 1e-6  ) return engFmtHelper( the_time, true, "us" );
   if( the_time >= 1e-9  ) return engFmtHelper( the_time, true, "ns" );
   if( the_time >= 1e-12 ) return engFmtHelper( the_time, true, "ps" );
   if( the_time >= 1e-15 ) return engFmtHelper( the_time, true, "fs" );
   if( the_time >= 1e-18 ) return engFmtHelper( the_time, true, "as" );
   if( UNIT.hasString() )  return engFmtHelper( the_time, true, " s" );

   return engFmtHelper( the_time, the_unitShown );
}

//------------------------------------------------------------------------------
EV_RefString RT_Timer::HeaderString( RT_Timer::TimeType the_type )
{
   std::string after;
   std::string unit;

   unsigned max = MAX_TIME;

   if( UNIT.hasString() && ( UNIT != AllUnits )) unit = "(" + UNIT + "s)";
   if( UNIT == AllUnits ) after = "  ";

   std::string label;
   switch( the_type )
   {
      case SHOW_START:
      case ELAPSED_START:    label = "START"; break;
      case SHOW_STOP:
      case ELAPSED_STOP:     label = "STOP"; break;
      case ELAPSED_TIME:  label = "ELAPSED"; break;
      case TOTAL_TIME:    label = "TOTAL"; break;
      case TOTAL_MINIMUM_TIME:   label = "ALL MIN"; break;
      case TOTAL_MEAN_TIME:      label = "ALL MEAN"; break;
      case TOTAL_STDDEV:         label = "ALL STDDEV"; break;
      case MINIMUM_TIME:  label = "MIN"; break;
      case MEAN_TIME:     label = "MEAN"; break;
      case STDDEV:        label = "STDDEV"; break;
      default:
         break;
   }
   if (!label.empty())
   {
       label += unit;
       label += Delim;
       label += after;
       return EV_RefString (RIGHT, max + Delim.size(), label.c_str());
   }
   return Delim.c_str();
}

//------------------------------------------------------------------------------
EV_RefString RT_Timer::getTimeString( RT_Timer::TimeType the_type ) const
{
   EV_RefString str( engFormat( get_time( the_type )));

   EV_RefString space( MAX_TIME, ' ' );
   if( UNIT.hasString() ) space += "  ";
   switch( the_type )
   {
      case SHOW_START:
      case ELAPSED_START:
         if( get_start() <= 0.0 ) str = space;
         break;

      case SHOW_STOP:
      case ELAPSED_STOP:
      case ELAPSED_TIME:
         if( get_stop() <= 0.0 ) str = space;
         break;

      default:
         str = space;
   }
   str += Delim.c_str();

   return str;
}

//------------------------------------------------------------------------------

struct stddev_inner
{
   stddev_inner(double & sum, double & sq_sum) : sum(sum), sq_sum(sq_sum) {}
   void operator()(const double val)
   {
      sum += val;
      sq_sum += val * val;
   }
   double & sum, & sq_sum;
};

double calc_stddev(const std::vector<double> & vec, double & mean)
{
    double sum = 0;
    double sq_sum = 0;
    stddev_inner func(sum, sq_sum);
    std::for_each(vec.begin(), vec.end(), func);
    
    mean = sum / vec.size();
    double variance = sq_sum / (vec.size() - 1) - mean*mean;
    return std::sqrt(variance);
}

void Region_Info::calculate_stats (const Region_Info & other)
{
   const RT_Node * startNode = get_node(), *endNode = other.get_node();
   if( !startNode || !endNode )
      return;

   const std::vector<double> & startTimes = startNode -> times();
   const std::vector<double> & endTimes = endNode -> times();

   int startPos = get_node_position();
   int endPos = other.get_node_position();

   size_t runs = ProfilerControl::PUTControl::num_runs();

   size_t startEventCount = startNode -> total_usage();
   size_t endEventCount = endNode -> total_usage();

   std::vector<double> values, diff;
   values.reserve(runs);

   // values stores the elapsed time for each run
   // Store first run from normal profiler timer data
   values.push_back(other.time().get_start() - time().get_start());

   // The rest of the runs are in the vectors in the RT_Node's:
   for( size_t it = 0; it < runs - 1; ++it )
   {
      double start = startTimes[it * startEventCount + startPos];
      double end = endTimes[it * endEventCount + endPos];

      // Calculate elapsed
      values.push_back(end - start);
   }

   // Calculate the stddev and mean for the full set
   stats.mean = 0.0;
   double mean = 0.0;
   double stddev = calc_stddev(values, mean);

   std::vector<double> newValues; // values without outliers
   newValues.reserve(values.size());
   {
      // Ignore any values outside of the mean +/- the stddev
      double min = mean - stddev;
      double max = mean + stddev;
      bool initMin = false;
      std::vector<double>::iterator it = values.begin(), end = values.end();
      for(; it != end; ++it )
      {
         if( *it >= min && *it <= max )
         {
            double val = *it;
            newValues.push_back(val);
            if( !initMin || stats.min > val )
            {
               initMin = true;
               stats.min = val;
            }
         }
      }
   }
   stats.filteredCount = newValues.size();
   // Recalculate the stddev and mean from this new list of values
   stats.stddev = calc_stddev(newValues, stats.mean);
   // Same the samples
   stats.samples.swap(values);
}

void Region_Info::set_instrument(const char *instrument)
{
    if (instrument)
    {
        my_instrument = instrument;
    }
    else
    {
        my_instrument = ProfilerTimer::getGlobalInstrumentList(); 
        // we want to make sure that the instrument gets used for only one
        // profiler entry. So clear it after getting it
        ProfilerTimer::clearGlobalInstrumentList ();
    }
}

//------------------------------------------------------------------------------
ostream& operator<<( ostream& os, const Region_Info::PerformanceStats & stats )
// PURPOSE: prints out the Region_Info::stats information.
{
   os << RT_Timer::engFormat( stats.min, true )             << Delim
      << RT_Timer::engFormat( stats.mean, true )            << Delim
      << RT_Timer::engFormat( stats.stddev, true )          << Delim
      << " " << setw( LINE_WIDTH - 2 ) << stats.filteredCount << Delim;
   
   return os;
} // overload operator<< for Region_Info::PerformanceStats /

//------------------------------------------------------------------------------
