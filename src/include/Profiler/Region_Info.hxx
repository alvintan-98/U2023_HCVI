////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) Trillium A Division of LTX 1996
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Shirley Techasaratoole (rajanee)
// Module:      Region_Info.hxx
// Created:     Oct 29, 1996
//
// Description: Information for measuring region performance which includes
//              1. description of what is measuring, i.e. main procedure
//              2. file name of the region being measured, i.e. Region_Info.cxx
//              3. line number of the region being measured, i.e. 15
//              4. time when the event is being measured, i.e. 2:35 PM
//              5. event type being measured, i.e. ENTER
//              6. object,
//              7. instance number from Region Timer
//
// History:     Date        Comments
//              --------    ----------------------------------------------------
//              10/29/96    Initial implementation by rajanee
//______________________________________________________________________________
//
// Notes:       The class, Region_Info, never copies the string.  Just do the
//              pointer copier.  A caution must be taken in implementing this
//              class.
//______________________________________________________________________________
//
// Definition for member functions for Region_Info class:
//    constructor      creates a Region_Info object.  If no argument is given,
//                     the constructor creates an empty object.  If you wants to
//                     supply arguments, the list of arguments are as follows:
//                        description
//                        filename
//                        linenumber
//                        type of event
//                        object of type void
//                        instance number
//                     The constructor will create an info from those arguments.
//                     The description must not be a null pointer nor an empty
//                     string.
//
//    destructor       sets all the pointer to zero.
//
//    operator =       does the assignment, that is, pointer copier.
//
//    operator ==      checks for equality.  The equality check is for the
//                     description, filename, line number, instnace number and
//                     object.  If the pointer address of description and
//                     filename is not the same, a string check is used.
//
//    operator !=      checks for inequality.
//
//    entrance         returns TRUE if and only if region information is an
//                     ENTER event.
//
//    event            returns TRUE if and only if region information is an
//                     EVENT event.
//
//    exit             returns TRUE if and only if region information is an
//                     EXIT event.
//
//    unknown          returns TRUE if and only if region information is an
//                     UNKNOWN event.
//
//    is_empty         returns TRUE if and only if region information is an
//                     empty event, i.e. description pointer is null.
//
//    dscp             returns the description of the region information.
//
//    file             returns the filename of the region informaiton.
//
//    line             returns the line number.
//
//    time             returns the time.
//
//    type             retruns the event type as a string.
//
//    instance_number  retruns the instance number
//
//    object           returns the object.
//
//    start            sets the start time.
//
//    stop             sets the stop time.
//
//    set              sets all member variables.  The arguments are as follows:
//                        description, filename, line number, type of event,
//                        BaseSymbol object, and time start of the region.
//
//    operator new     This is a placement new.
//
//    class_name       returns the name of the class as a string
//
//    show_as_list     shows region info as follows:
//                       "description  start_time  event_type 
//                        instance_number  linenumber  filename"
//
//    show_as_level    shows region info as follows:
//                       "description  RT_TIMER  linenumber  filename"
//
//    operator <<      prints out the Region_Info information.
//______________________________________________________________________________
//
// Other functions and procedures:
//    to_event_enum    returns the Region_Info event enumeration corresponding
//                     to the string given.  The string is one of the type from
//                     Region Info's member function type -- UNKNOWN, ENTRANCE,
//                     EVENT, or EXIT.
//
//    header_for_sequence  prints header when show_as_list is called.
//
//    header_for_level     prints header when show_as_level is called.
//
////////////////////////////////////////////////////////////////////////////////
//
// Source: /vobs/src/primitives/Profiler/Region_Info.cxx
//
////////////////////////////////////////////////////////////////////////////////

#ifndef REGION_INFO_HXX
#define REGION_INFO_HXX

// IMPORT -- STANDARD LIBRARIES ************************************************

// IMPORT -- LOCAL LIBRARIES ***************************************************

#include <Profiler/ProfilerControl.hxx>
#include <vector>
#include <stack>

class RT_Node;

// CONSTANT DECLARATION ********************************************************

// CLASS DECLARATION ***********************************************************
class Region_Info
// Information of the region being measured by region timer.
// Never used string copy.  This is a pointer copy.  So many are pointed to the
// same location.
{
   public:
      enum event_enum { UNKNOWN, ENTER, EVENT, EXIT };
      // PUT data: Minimum, stddev, and mean of all runs
      struct PerformanceStats
      {
         double min, stddev, mean;
         unsigned filteredCount;
         std::vector<double> samples;
      };

      Region_Info( void );          // empty info
      Region_Info( const char*     the_description,
                   const char*     the_filename,
                   int             the_linenumber,
                   event_enum      the_event_type,
                   const void*     the_object,
                   unsigned int   the_instance_number,
                   const char*     the_comment,
                   ProfilerWho     the_end_suer
                 );                                 // region described

      Region_Info( const char*         the_description,
                   const char*         the_filename,
                   int                 the_linenumber,
                   event_enum          the_event_type,
                   const void*         the_object,
                   unsigned int       the_instance_number,
                   const EV_RefString& the_comment,
                   ProfilerWho         the_end_suer
                 );                                 // region described

      Region_Info( const char*         the_description,
                   const char*         the_filename,
                   int                 the_linenumber,
                   event_enum          the_event_type,
                   const EV_RefString& the_object,
                   unsigned int       the_instance_number,
                   ProfilerWho         the_end_user
                 );                                 // region described

      Region_Info( const Region_Info& the_info );   // region described
      virtual ~Region_Info( void );

      Region_Info& operator=( const Region_Info& the_info );     // assignment

      bool    operator==( const Region_Info& the_info ) const;   // equality
      bool    operator!=( const Region_Info& the_info ) const;   // inequality
      bool    is_sameInfoOnly( const Region_Info& the_info ) const;

      bool    entrance( void ) const;        // check for entrance info
      bool    event( void ) const;           // check for event info
      bool    exit( void ) const;            // check for exit info
      bool    unknown( void ) const;         // check for unknown info
      bool    is_empty( void ) const;        // check for empty info

      const char*       dscp( void ) const;             // get description
      const char*       context( void ) const;          // get context
      void              set_context();
      const char*       instrument( void ) const;
      void              set_instrument(const char *instrument = NULL);
      const char*       file( void ) const;             // get filename
      int               line( void ) const;             // get line number
      const RT_Timer&   time( void ) const;             // get time
      const char*       type( void ) const;             // get the event type
      unsigned int     instance_number( void ) const;  // get instance number
      const void*       object( void ) const;           // get object
      event_enum        enum_type( void ) const;
      ProfilerWho       end_user( void ) const;

      const char*       object_name( void ) const;
      const char*       object_id( void ) const;
      const char*       full_dscp( void ) const;

      const EV_RefString& get_object_name( void ) const;
      const EV_RefString& get_object_id( void ) const;
      const EV_RefString& get_full_dscp( void ) const;

      int isObjectNameEmpty( void ) const { return my_object_name.isEmpty(); }
      int isObjectIdEmpty( void ) const   { return my_object_id.isEmpty(); }

      void start( double the_time );                    // set start time
      void stop( double the_time );                     // set stop time
      void setTime( const RT_Timer& the_time );

      static void pushGlobalContext (const char *the_context);
      static void popGlobalContext ();
      static EV_RefString& getGlobalContext();

      void* operator new( size_t, void* the_buf );  // placement new

      virtual const char* class_name( void ) const;
      virtual void show_as_list( std::ostream&   os,
                                 const char the_description[] ) const;

      virtual void show_as_level( std::ostream& os ) const;
      virtual void show_as_level( std::ostream& os, const RT_Timer& the_time ) const;
      virtual void show_as_level( std::ostream&        os,
                                  const RT_Timer& the_time,
                                  const char      the_description[] ) const;
      virtual void set_nameNid( );

      const RT_Node * get_node() const { return my_node; }
      int get_node_position() const { return my_node_pos; }
      void calculate_stats(const Region_Info & other);
      const PerformanceStats & get_stats() const { return stats; }
   private:
      void destroy( void );                    // clean up the pointer

      EV_RefString    my_description;// description of the region
      EV_RefString    my_context;    // optional context string
      EV_RefString    my_instrument;     // optional instrument list
      static std::stack<EV_RefString> my_globalContext; // this is a static string that will be copied into my_context for each region timer
      const char*     my_filename;   // filename where region is being described
      int             my_linenumber; // linenumber where region is being described
      RT_Timer        my_event_time; // time when region is being described
      event_enum      my_event_type; // type of event region is being described
      unsigned int   my_instance_number;  // instance number of the object
      const void*     my_object;     // object where the region is being timed
      EV_RefString    my_full_dscp;  // Full description
      EV_RefString    my_comment;
      ProfilerWho     my_end_user;
      // PUT Support:
      // These are only filled in when PUT is enabled and only at the end of the first run
      // This data is used later to associate a Region_Info object with the array of doubles in the RT_Node
      RT_Node*        my_node;       // The RT_Node this Region_Info lives in
      int             my_node_pos;   // The position in the RT_Node this Region_Info lives in
      PerformanceStats stats;

      void set_put_data(RT_Node * node, int pos)
      {
          my_node = node;
          my_node_pos = pos;
      }
      friend class ProfilerControl;
   protected:
      // This needs to be in protected so the derived class can fill in the info
      EV_RefString  my_object_name;
      EV_RefString  my_object_id;
      bool          my_updateFullDscp;

      void set_full_dscp( void );
      const void* get_my_object ( void ) { return my_object; }
}; // class Region_Info

// FUNCTION & PROCEUDRE DECLARATION ********************************************

void header_for_sequence( std::ostream& os );
void header_for_level( std::ostream& os );
void header_for_functime( std::ostream& os, bool the_from = false );
void header_for_nestlevl( std::ostream& os, unsigned the_maxLevel = 0, bool the_from = false );
void header_for_nestcount( std::ostream& os);
std::ostream& operator<<( std::ostream& os, const Region_Info& the_info );
std::ostream& operator<<( std::ostream& os, const Region_Info* the_info );

// INLINE DEFINITIONS **********************************************************

inline Region_Info::Region_Info( const Region_Info& the_info )
   : my_description( the_info.my_description ),
     my_context( the_info.my_context ),
     my_instrument( the_info.my_instrument ),
     my_filename( the_info.my_filename ),
     my_linenumber( the_info.my_linenumber ),
     my_event_time( the_info.my_event_time ),
     my_event_type( the_info.my_event_type ),
     my_instance_number( the_info.my_instance_number ),
     my_object( the_info.my_object ),
     my_full_dscp( the_info.my_full_dscp ),
     my_end_user( the_info.my_end_user ),
     my_object_name( the_info.my_object_name ),
     my_object_id( the_info.my_object_id ),
     my_node( the_info.my_node ),
     my_node_pos( the_info.my_node_pos ),
     stats( the_info.stats )
{} // Region_Info::Region_Info */

//------------------------------------------------------------------------------

inline Region_Info::~Region_Info( void )
{
   destroy();
} // Region_Info::~Region_Info */

//------------------------------------------------------------------------------

inline const char* Region_Info::dscp( void ) const
{
   return my_description.getSafeString();
} // Region_Info::dscp */

inline const char* Region_Info::context( void ) const
{
   return my_context.getSafeString();
} // Region_Info::dscp */

inline void Region_Info::set_context()
{
    my_context = getGlobalContext();
}

inline void Region_Info::pushGlobalContext (const char *the_context)
{
    my_globalContext.push(the_context);
}

inline void Region_Info::popGlobalContext ()
{
    my_globalContext.pop();
}

inline EV_RefString& Region_Info::getGlobalContext()
{
    static EV_RefString noContext;
    if (!my_globalContext.empty())
        return my_globalContext.top();
    else
        return noContext;
} 

inline const char *Region_Info::instrument( void ) const
{
   return my_instrument.getSafeString();
} // Region_Info::dscp */

//------------------------------------------------------------------------------

inline const char* Region_Info::file( void ) const
{
   return ( my_filename ? my_filename : "" );
} // Region_Info::file */

//------------------------------------------------------------------------------

inline int Region_Info::line( void ) const
{
   return my_linenumber;
} // Region_Info::line */

//------------------------------------------------------------------------------

inline const RT_Timer& Region_Info::time( void ) const
{
   return my_event_time;
} // Region_Info::time */

//------------------------------------------------------------------------------

inline unsigned int Region_Info::instance_number( void ) const
{
   return my_instance_number;
} // Region_Info::instance_number */

//------------------------------------------------------------------------------

inline const void* Region_Info::object( void ) const
{
   return my_object;
} // Region_Info::object */

//------------------------------------------------------------------------------
inline Region_Info::event_enum Region_Info::enum_type( void ) const
{
   return my_event_type;
} // Region_Info::enum_type */

//------------------------------------------------------------------------------
inline ProfilerWho Region_Info::end_user( void ) const
{
   return my_end_user;
} // Region_Info::end_user */

//------------------------------------------------------------------------------
inline const char* Region_Info::object_name( void ) const
{
   return my_object_name.getSafeString();
} // Region_Info::object_name */

//------------------------------------------------------------------------------
inline const char* Region_Info::object_id( void ) const
{
   return my_object_id.getSafeString();
} // Region_Info::object_id */

//------------------------------------------------------------------------------
inline const char* Region_Info::full_dscp( void ) const
{
   return my_full_dscp.getSafeString();
} // Region_Info::full_dscp */

//------------------------------------------------------------------------------
inline const EV_RefString& Region_Info::get_object_name( void ) const
{
   return my_object_name;
} // Region_Info::get_object_name */

//------------------------------------------------------------------------------
inline const EV_RefString& Region_Info::get_object_id( void ) const
{
   return my_object_id;
} // Region_Info::get_object_id */

//------------------------------------------------------------------------------
inline const EV_RefString& Region_Info::get_full_dscp( void ) const
{
   return my_full_dscp;
} // Region_Info::get_full_dscp */

//------------------------------------------------------------------------------

inline bool Region_Info::operator!=( const Region_Info& the_info ) const
{
   return( !( operator==( the_info )));
} // Region_Info::operator!= */

//------------------------------------------------------------------------------

inline bool Region_Info::entrance( void ) const
{
   return ( bool( my_event_type == ENTER ));
} // Region_Info::entrance */

//------------------------------------------------------------------------------

inline bool Region_Info::event( void ) const
{
   return ( bool( my_event_type == EVENT ));
} // Region_Info::event */

//------------------------------------------------------------------------------

inline bool Region_Info::exit( void ) const
{
   return ( bool( my_event_type == EXIT ));
} // Region_Info::exit */

//------------------------------------------------------------------------------

inline bool Region_Info::unknown( void ) const
{
   return ( bool( my_event_type == UNKNOWN ));
} // Region_Info::unknown */

//------------------------------------------------------------------------------

inline bool Region_Info::is_empty( void ) const
{
   return my_description.isEmpty();
} // Region_Info::is_empty */

//------------------------------------------------------------------------------

inline void Region_Info::start( double the_time )
{
   my_event_time.start( the_time );
} // Region_Info::start */

//------------------------------------------------------------------------------

inline void Region_Info::stop( double the_time )
{
   my_event_time.stop( the_time );
} // Region_Info::stop */

//------------------------------------------------------------------------------
inline void Region_Info::setTime( const RT_Timer& the_time )
{
   my_event_time = the_time;
}

//------------------------------------------------------------------------------

inline const char* Region_Info::class_name( void ) const
{
   return "Region_Info";
} // Region_Info::class_name */

//------------------------------------------------------------------------------

inline void Region_Info::show_as_level( std::ostream&        os,
                                        const RT_Timer& the_time ) const
{
   show_as_level( os, the_time, get_full_dscp() );
} // Region_Info::show_as_level */

//------------------------------------------------------------------------------

#endif // REGION_INFO_HXX
