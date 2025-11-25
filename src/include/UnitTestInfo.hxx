////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX Corporation  2007
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Julie Techasaratoole (juliet)
// Module:      UTSOExtRef.hxx
// Created:     Jul 11, 2007
//
// Description:
//
// History:     Date           Comments
//              --------  ---  ------------------------------------------------
//              07/11/07       Initial implementation by juliet
//______________________________________________________________________________
//
// Definition for member functions for class:
//
////////////////////////////////////////////////////////////////////////////////
//
// Source: /vobs/src/4gl/class/ExternalRef/UTSOExtRef.cxx
//
////////////////////////////////////////////////////////////////////////////////

#if !defined(UTSOEXTREF_HXX)
#define UTSOEXTREF_HXX

// IMPORT -- STANDARD LIBRARIES ************************************************

// IMPORT -- LOCAL LIBRARIES ***************************************************
#include <ShmptrNamePool.hxx>
#include <BaseSharedObject.hxx>
#include <PrimitiveArrays.hxx>

// CONSTANT DECLARATION ********************************************************

// CLASS DECLARATION ***********************************************************

class UnitTestInfo : public BaseSharedObject
{
   public:
      UnitTestInfo( const char* the_utso_fullname = 0 );
      UnitTestInfo( const char* the_utso_fullname[] );
      ~UnitTestInfo();

      void addUtso( const char* the_fullname );
      // Check whether to run unit test.  If should run, run and return false
      bool runUnitTest( BaseSymbol* the_symbol );
      bool shouldRunUnitTest( BaseSymbol* the_symbol ) const;
      bool containsUtso() const;

      static void closeAllLibs(); // close all utso

   private:
      void addRreload( const char* the_fullname );

      ShmptrNamePool my_files;  // utso full file name array
      ByteArray      my_reload; // reload flag
};
   
// FUNCTION & PROCEUDRE DECLARATION ********************************************

// INLINE DEFINITIONS **********************************************************

//------------------------------------------------------------------------------

#endif // UTSOEXTREF_HXX
