////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) Trillium A Division of LTX 1997
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Shirley Techasaratoole (rajanee)
// Module:      Etic_Region_Info.hxx
// Created:     Jun 23, 1997
//
// Description: Region information for storing base etic object.  This class is
//              derived from Region_Info.
//
// History:     Date        Comments
//              --------    ----------------------------------------------------
//              06/23/97    Initial implementation by rajanee
//______________________________________________________________________________
//
// Definition for member functions for class:
//    contructor       creates a Etic_Region_Info object.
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
// Source: /vobs/src/include/Profiler/Etic_Region_Info.cxx
//
////////////////////////////////////////////////////////////////////////////////

#ifndef ETIC_REGION_INFO_HXX
#define ETIC_REGION_INFO_HXX

// IMPORT -- STANDARD LIBRARIES ************************************************

// IMPORT -- LOCAL LIBRARIES ***************************************************

#include <Profiler/Region_Info.hxx>

// CONSTANT DECLARATION ********************************************************

// CLASS DECLARATION ***********************************************************

class EVe_BaseEtic;
class Etic_Region_Info : public Region_Info
{
   public:
      Etic_Region_Info( const char*         the_description,
                        const char*         the_filename,
                        int                 the_linenumber,
                        event_enum          the_event_type,
                        const EVe_BaseEtic* the_object,
                        unsigned int       the_instance_number,
                        const char*         the_comment,
                        ProfilerWho         the_end_user );   // region decribed

      Etic_Region_Info( const char*         the_description,
                        const char*         the_filename,
                        int                 the_linenumber,
                        event_enum          the_event_type,
                        const EVe_BaseEtic* the_object,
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
}; // class Etic_Region_Info */

// FUNCTION & PROCEUDRE DECLARATION ********************************************

std::ostream& operator<<( std::ostream& os, const Etic_Region_Info& the_info );
std::ostream& operator<<( std::ostream& os, const Etic_Region_Info* the_info );

// INLINE DEFINITIONS **********************************************************
inline Etic_Region_Info::Etic_Region_Info( const char*         the_description,
                                           const char*         the_filename,
                                           int                 the_linenumber,
                                           event_enum          the_event_type,
                                           const EVe_BaseEtic* the_object,
                                           unsigned int       the_instance_number,
                                           const char*         the_comment,
                                           ProfilerWho         the_end_user )
   : Region_Info( the_description,
                  the_filename,
                  the_linenumber,
                  the_event_type,
                  the_object,
                  the_instance_number,
                  the_comment,
                  the_end_user )
{} // Etic_Region_Info::Etic_Region_Info */

//------------------------------------------------------------------------------
inline const char* Etic_Region_Info::class_name( void ) const
{
   return "Etic_Region_Info";
} // Etic_Region_Info::class_name */

//------------------------------------------------------------------------------

#endif // ETIC_REGION_INFO_HXX
