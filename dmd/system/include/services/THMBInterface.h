//*******************************************************************
//
//	$Workfile: THMBInterface.h $
//
//-------------------------------------------------------------------
//
// Copyright (C) 2006 Credence Systems Corporation
//
//-------------------------------------------------------------------

#pragma once
#include "CSCBasicTypes.h"

#define NOT !

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
namespace CSC 
{
   namespace Services
   {
      namespace THMB 
      {
         class THMBInterface
         {
            public:
               THMBInterface( ) { }
               virtual ~THMBInterface ( ) { }
               virtual void init ( csc::UINT32 module ) = 0;
            private:
         }; // class THMBInterface
      } // namespace Dibu
   } // namespace Services
} // namespace CSC


