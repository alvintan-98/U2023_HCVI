////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) Trillium A Division of LTX 1997
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Shirley Techasaratoole (rajanee)
// Module:      Symbol_Region_Info.hxx
// Created:     Jun 19, 1997
//
// Description: Region information for storing base symbol object.  This class
//              is derived from Region_Info.
//
// History:     Date        Comments
//              --------    ----------------------------------------------------
//              06/19/97    Initial implementation by rajanee
//______________________________________________________________________________
//
// Definition for member functions for class:
//    contructor       creates a Symbol_Region_Info object.
//
//    class_name       returns the name of the class as a string
//
//    show_as_list     prints the information as
//                       "description  start_time  event_type 
//                        instance_number  linenumber  filename"
//
//    show_as_level    prints the information as
//                       "description  RT_TIMER  linenumber  filename"
//
////////////////////////////////////////////////////////////////////////////////
//
// Source: /vobs/src/include/Profiler/Symbol_Region_Info.cxx
//
////////////////////////////////////////////////////////////////////////////////

#ifndef SYMBOL_REGION_INFO_HXX
#define SYMBOL_REGION_INFO_HXX

// IMPORT -- STANDARD LIBRARIES ************************************************

// IMPORT -- LOCAL LIBRARIES ***************************************************

#include <Profiler/Region_Info.hxx>

// CONSTANT DECLARATION ********************************************************

// CLASS DECLARATION ***********************************************************

class BaseSymbol;
class Symbol_Region_Info : public Region_Info
{
   public:
      Symbol_Region_Info( const char*       the_description,
                          const char*       the_filename,
                          int               the_linenumber,
                          event_enum        the_event_type,
                          const BaseSymbol* the_object,
                          unsigned int     the_instance_number,
                          const char*       the_comment,
                          ProfilerWho       the_end_user );           // region described

      Symbol_Region_Info( const char*         the_description,
                          const char*         the_filename,
                          int                 the_linenumber,
                          event_enum          the_event_type,
                          const BaseSymbol*   the_object,
                          unsigned int       the_instance_number,
                          const EV_RefString& the_comment,
                          ProfilerWho         the_end_user )
         : Region_Info( the_description,
                        the_filename,
                        the_linenumber,
                        the_event_type,
                        the_object,
                        the_instance_number,
                        the_comment,
                        the_end_user ) 
      {}

      const char* class_name( void ) const;

   private:
      void set_nameNid( void );
}; // class Symbol_Region_Info */

// FUNCTION & PROCEUDRE DECLARATION ********************************************

std::ostream& operator<<( std::ostream& os, const Symbol_Region_Info& the_info );
std::ostream& operator<<( std::ostream& os, const Symbol_Region_Info* the_info );

// INLINE DEFINITIONS **********************************************************

inline Symbol_Region_Info::Symbol_Region_Info( const char*       the_description,
                                               const char*       the_filename,
                                               int               the_linenumber,
                                               event_enum        the_event_type,
                                               const BaseSymbol* the_object,
                                               unsigned int     the_instance_number,
                                               const char*       the_comment,
                                               ProfilerWho       the_end_user )
   : Region_Info( the_description,
                  the_filename,
                  the_linenumber,
                  the_event_type,
                  the_object,
                  the_instance_number,
                  the_comment,
                  the_end_user )
{} // Symbol_Region_Info::Symbol_Region_Info */

//------------------------------------------------------------------------------
inline const char* Symbol_Region_Info::class_name( void ) const
{
   return "Symbol_Region_Info";
} // Symbol_Region_Info::class_name */

//------------------------------------------------------------------------------

#endif // SYMBOL_REGION_INFO_HXX
