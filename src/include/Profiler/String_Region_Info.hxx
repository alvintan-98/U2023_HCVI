////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) Trillium A Division of LTX 2007
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Shirley Techasaratoole (rajanee)
// Module:      String_Region_Info.hxx
// Created:     Jan 26, 2007
//
// Description:
//
// History:     Date           Comments
//              --------  ---  ------------------------------------------------
//              01/26/07  rst  Initial implementation by rajanee
//______________________________________________________________________________
//
// Definition for member functions for class:
//
////////////////////////////////////////////////////////////////////////////////
//
// Source: /net/khanom1/rajanee/Working/TEST_AREA/AutoProfiler/Profiler/String_Region_Info.cxx
//
////////////////////////////////////////////////////////////////////////////////

#if !defined(STRING_REGION_INFO_HXX)
#define STRING_REGION_INFO_HXX

// IMPORT -- STANDARD LIBRARIES ************************************************

// IMPORT -- LOCAL LIBRARIES ***************************************************

#include <Profiler/Region_Info.hxx>

// CONSTANT DECLARATION ********************************************************

// CLASS DECLARATION ***********************************************************

class String_Region_Info : public Region_Info
{
   public:
      String_Region_Info( const char*         the_description,
                          const char*         the_filename,
                          int                 the_linenumber,
                          event_enum          the_event_type,
                          const EV_RefString& the_object,
                          unsigned int       the_instance_number,
                          ProfilerWho         the_end_user );   // region decribed
      const char* class_name( void ) const;

   private:
      void set_nameNid( void ) { set_full_dscp(); }
};

// FUNCTION & PROCEUDRE DECLARATION ********************************************

std::ostream& operator<<( std::ostream& os, const String_Region_Info& the_info );
std::ostream& operator<<( std::ostream& os, const String_Region_Info* the_info );

// INLINE DEFINITIONS **********************************************************

inline String_Region_Info::String_Region_Info( const char*         the_description,
                                               const char*         the_filename,
                                               int                 the_linenumber,
                                               event_enum          the_event_type,
                                               const EV_RefString& the_object,
                                               unsigned int       the_instance_number,
                                               ProfilerWho         the_end_user )
   : Region_Info( the_description,
                  the_filename,
                  the_linenumber,
                  the_event_type,
                  the_object,
                  the_instance_number,
                  the_end_user )
{} // String_Region_Info::String_Region_Info */

//------------------------------------------------------------------------------
inline const char* String_Region_Info::class_name( void ) const
{
   return "String_Region_Info";
} // String_Region_Info::class_name */

//------------------------------------------------------------------------------

#endif // STRING_REGION_INFO_HXX
