////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) Trillium A Division of LTX 2007
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Shirley Techasaratoole (rajanee)
// Module:      ProfilerNested.hxx
// Created:     Feb 22, 2007
//
// Description:
//
// History:     Date           Comments
//              --------  ---  ------------------------------------------------
//              02/22/07  rst  Initial implementation by rajanee
//______________________________________________________________________________
//
// Definition for member functions for class:
//
////////////////////////////////////////////////////////////////////////////////
//
// Source: /vobs/src/primitives/Profiler/ProfilerNested.cxx
//
////////////////////////////////////////////////////////////////////////////////

#if !defined(PROFILERNESTED_HXX)
#define PROFILERNESTED_HXX

#include <ostream>
#include "Profiler/Function_List.hxx"

// IMPORT -- STANDARD LIBRARIES ************************************************

// IMPORT -- LOCAL LIBRARIES ***************************************************

// CONSTANT DECLARATION ********************************************************

// CLASS DECLARATION ***********************************************************

class ProfilerNested
{
   public:
      ProfilerNested( const Function_Info* the_info  = NULL,
                      const char*          the_name  = NULL,
                      unsigned             the_level = 0 );
      ~ProfilerNested( void );

      bool showFuncTimed( std::ostream& os, bool the_from = false ) const;
      bool showNestedLvl( std::ostream& os, bool the_from = false ) const;

      const Function_Info* info( void ) const { return my_info; }
      const char*          name( void ) const { return my_name; }
      unsigned             level( void ) const { return my_level; }

   private:
      unsigned                       my_level;
      const char*                    my_name;
      const Function_Info*           my_info;

      bool nestedDisplay( std::ostream& os, bool  the_from,
                          const RT_Timer&    the_time,
                          const Region_Info& the_info ) const;
public:
      bool operator< (const ProfilerNested &other) const
      {
          return (my_info && other.my_info && my_info->time().get_start() < other.my_info->time().get_start());
      }
      bool start_less_than (const ProfilerNested &other) const
      {
          return (my_info && other.my_info && my_info->time().get_start() < other.my_info->time().get_start());
      }
      bool stop_less_than (const ProfilerNested &other) const
       {
           return (my_info && other.my_info && my_info->time().get_stop() < other.my_info->time().get_stop());
       }
      bool elapsed_less_than (const ProfilerNested &other) const
      {
          return (my_info && other.my_info && my_info->time().elapsed() < other.my_info->time().elapsed());
      }

};

// FUNCTION & PROCEUDRE DECLARATION ********************************************

// INLINE DEFINITIONS **********************************************************

//------------------------------------------------------------------------------

#endif // PROFILERNESTED_HXX
