////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) Trillium A Division of LTX 1997
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Shirley Techasaratoole (rajanee)
// Module:      Expr_Region_Info.hxx
// Created:     Jun 24, 1997
//
// Description: Region information for storing expression object.  This class is
//              derived from Region_Info.
//
// History:     Date        Comments
//              --------    ----------------------------------------------------
//              06/24/97    Initial implementation by rajanee
//______________________________________________________________________________
//
// Definition for member functions for class:
//    contructor       creates a Expr_Region_Info object.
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
// Source: /vobs/src/include/Profiler/Expr_Region_Info.cxx
//
////////////////////////////////////////////////////////////////////////////////

#ifndef EXPR_REGION_INFO_HXX
#define EXPR_REGION_INFO_HXX

// IMPORT -- STANDARD LIBRARIES ************************************************

// IMPORT -- LOCAL LIBRARIES ***************************************************

#include <Profiler/Region_Info.hxx>

// CONSTANT DECLARATION ********************************************************

// CLASS DECLARATION ***********************************************************

class Expr;
class Expr_Region_Info : public Region_Info
{
   public:
      Expr_Region_Info( const char*     the_description,
                        const char*     the_filename,
                        int             the_linenumber,
                        event_enum      the_event_type,
                        const Expr*     the_object,
                        unsigned int   the_instance_number,
                        const char*     the_comment,
                        ProfilerWho     the_end_user ); // region description

      Expr_Region_Info( const char*         the_description,
                        const char*         the_filename,
                        int                 the_linenumber,
                        event_enum          the_event_type,
                        const Expr*         the_object,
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
}; // class Expr_Region_Info */

// FUNCTION & PROCEUDRE DECLARATION ********************************************

std::ostream& operator<<( std::ostream& os, const Expr_Region_Info& the_info );
std::ostream& operator<<( std::ostream& os, const Expr_Region_Info* the_info );

// INLINE DEFINITIONS **********************************************************
inline Expr_Region_Info::Expr_Region_Info( const char*     the_description,
                                           const char*     the_filename,
                                           int             the_linenumber,
                                           event_enum      the_event_type,
                                           const Expr*     the_object,
                                           unsigned int   the_instance_number,
                                           const char*     the_comment,
                                           ProfilerWho     the_end_user )
   : Region_Info( the_description,
                  the_filename,
                  the_linenumber,
                  the_event_type,
                  the_object,
                  the_instance_number,
                  the_comment,
                  the_end_user )
{
   set_nameNid();
} // Expr_Region_Info::Expr_Region_Info */

//------------------------------------------------------------------------------
inline const char* Expr_Region_Info::class_name( void ) const
{
   return "Expr_Region_Info";
} // Expr_Region_Info::class_name */

//------------------------------------------------------------------------------

#endif // EXPR_REGION_INFO_HXX
