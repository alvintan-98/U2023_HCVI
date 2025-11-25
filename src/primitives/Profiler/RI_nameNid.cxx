////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) Trillium A Division of LTX 2003
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Shirley Techasaratoole (rajanee)
// Module:      RI_nameNid.cxx
// Created:     Nov 14, 2003
//
// Description:
//
// History:     Date           Comments
//              --------  ---  ------------------------------------------------
//              11/14/03  rst  Initial implementation by rajanee
//
////////////////////////////////////////////////////////////////////////////////

// IMPORT -- STANDARD LIBRARIES ************************************************

// IMPORT -- LOCAL LIBRARIES ***************************************************

#include <Profiler/Symbol_Region_Info.hxx>
#include <Profiler/Expr_Region_Info.hxx>
#include <symtab.hxx>

// CONSTANT DECLARATION ********************************************************

// GLOBAL VARIABLE DECLARATION *************************************************

// CLASS IMPLEMENTATION ********************************************************
void Expr_Region_Info::set_nameNid( void )
{
   SharedMemory::lock shmLock;
   const Expr* expr = ( const Expr* )get_my_object();

   if( expr )
   {
      const char* shmaddr = expr->to_cmd_line();
      if(( shmaddr == 0 ) || ( shmaddr[0] == 0 ) || strstr( shmaddr, "shm:0:0" ))
         return;

      my_object_name = expr->GetString();
      my_object_id   = expr->GetName();
      set_full_dscp();
   }
}

//------------------------------------------------------------------------------
void Symbol_Region_Info::set_nameNid( void )
{
   SharedMemory::lock shmLock;
   const BaseSymbol* object = ( const BaseSymbol* )get_my_object();
   if( object )
   {
      switch (object->GetType()) {
         case EV_UTEST:
         case EV_CTEST:
         case EV_DEVICE_SETUP:
            my_object_name = object->GetDisplayName();
            break;

         default:
            my_object_name = object->GetName();
            break;
      }

      my_object_id   = ev_GetTypeStr( object->GetType() );
      set_full_dscp();
   }
}

//------------------------------------------------------------------------------
#if defined(NEVER)  // Not doing anything with Etic
void Etic_Region_Info::set_nameNid( const EVe_BaseEtic* the_object )
{
   SharedMemory::lock shmLock;
   if( the_object )
   {
      my_object_name = the_object->GetEticName();
      my_object_id.sprintf( "%d", (( EVe_BaseEtic* )the_object )->GetEticId() );
      set_full_dscp();
   }
}
#endif

//==============================================================================
