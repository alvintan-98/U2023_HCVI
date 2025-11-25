//
// Copyright (C) Trillium A Division of LTX 1995
//               ALL RIGHTS RESERVED
//
// Author: Michael D. Carney 
// Module: EVO_VarianceVptr.cxx
// Created: May 04, 1995
// Description:
//     This file implements the virtual table switching mechanism for the
//     EVO_Variance classes. Note that this implementation is *extremely*
//     compiler dependent, and will need to be rethought if the compiler
//     mechanism for naming of symbols ever changes.
//

#include <EVO_Variance.hxx>
#include "PatSetup.hxx"
#define VPTR_KLUDGE_CXX
#include <EVO_VarianceVptr.hxx>


void EVO_Variance::
SetVptr() const
{
/* Part of the migration to WorkShop6 is the add a "virtual Dummy()" in BaseSharedObject,
   which caused virtual-talbe pointers points at the right location. Recalculating address
   is no longer needed.   */

   EV_ASSERT1((Type >= PARAMETER) && (Type <= RELATIVE),
              "Illegal type for vtbl conversion %d",
              Type);
   char** v_ptr = (char**)(((char*)this) );
   *v_ptr = (char*) variance_vtbl[Type];
}


