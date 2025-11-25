////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) Trillium A Division of LTX 2007
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Shirley Techasaratoole (rajanee)
// Module:      ImportExport.cxx
// Created:     Jan 08, 2007
//
// Description:
//
// History:     Date           Comments
//              --------  ---  ------------------------------------------------
//              01/08/07  rst  Initial implementation by rajanee
//
////////////////////////////////////////////////////////////////////////////////

// IMPORT -- STANDARD LIBRARIES ************************************************

// IMPORT -- LOCAL LIBRARIES ***************************************************

#include <object_load.hxx>
#include "symtab.hxx"

// CONSTANT DECLARATION ********************************************************

// GLOBAL VARIABLE DECLARATION *************************************************

// CLASS IMPLEMENTATION ********************************************************
boolean ObjectProcess::import_object( const char* the_object )
{
   if( the_object == NULL ) return FALSE;

   BaseSymbol* obj = TR_FindSymbol( the_object );
   if( obj == NULL ) return FALSE;

   return obj->ImportCSVFile();
}

//------------------------------------------------------------------------------
boolean ObjectProcess::export_object( const char* the_object )
{
   if( the_object == NULL ) return FALSE;

   BaseSymbol* obj = TR_FindSymbol( the_object );
   if( obj == NULL ) return FALSE;

   return obj->ExportCSVFile();
}

//==============================================================================
