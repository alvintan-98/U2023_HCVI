////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) Trillium A Division of LTX 2000
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Shirley Techasaratoole (rajanee)
// Module:      BaseSymbolGenerate.cxx
// Created:     Oct 16, 2000
//
// Description:
//
// History:     Date           Comments
//              --------  ---  ------------------------------------------------
//              10/13/00  rst  Initial implementation by rajanee
//              08/31/06   JT  Rename Decision Table to Limit Table
//
////////////////////////////////////////////////////////////////////////////////

// IMPORT -- STANDARD LIBRARIES ************************************************

// IMPORT -- LOCAL LIBRARIES ***************************************************

#include <EVO_ExternalRef.hxx>
#include <Levels.hxx>
#include <EVO_ExtIntf.hxx>
#include <PinState.hxx>
#include <WaferDescriptor.hxx>
#include <HWT_Support.hxx>
#include <EVO_Icon.hxx>
#include <Log.hxx>
#include <MemoryBitMap.hxx>
#include <EVO_ExprObject.hxx>
#include <PatternDebug.hxx>
#include <EVO_GDT.hxx>
#include <EVO_CTest.hxx>
#include <UTL_UTest.h>
#include <UTL_ApplicationLibrary.h>
#include <UTL_Breakpoint.h>
#include <UTL_LimitTable.h>
#include <UTL_LimitStructBaseSymbol.h>
#include <UTL_SerMapBaseSymbol.h>
#include <UNO_WaveformTable.h>
#include <UTL_ImmediateMode.h>
#include <UNO_Shmoo.h>
#include <UNO_DeviceSetup.h>
#ifndef EVO_SYNCREFERENCE_HXX
#endif

// CONSTANT DECLARATION ********************************************************

// GLOBAL VARIABLE DECLARATION *************************************************

// CLASS IMPLEMENTATION ********************************************************
// PURPOSE: For those that requires special handling when creating a default
//          constructor.  Look into ev_type.info
BaseSymbol* special_handling( ev_type the_type, const ev_ShmDebugInfo& the_info )
{
   switch( the_type )
   {
      // Because of class name is not given in the ev_type.info
      case EV_ICON: return( new( the_info ) EVO_Icon() );

      default:   // Here for CreateEnVIsionScript when adding case by the script
         break;
   } // switch

   return NULL;
} // special_handling */

//------------------------------------------------------------------------------
// This is a generated header file from ev_type.info
#include "BaseSymbolGenerate.hxx"

//------------------------------------------------------------------------------
// PURPOSE: This function is a kludge used to set up the pointer to the virtual
//          table correctly.  This needs to be called before any virtual
//          functions can be called on a BaseSymbol.
void BaseStatusObj_SetVPtr( void* object, int , ev_type type )
{
  if(object != NULL && BaseStatusObj_DerivedVtbls != NULL )
   *( void** )(( char* )object) = ((char * )BaseStatusObj_DerivedVtbls[type-1]);
}

//==============================================================================
