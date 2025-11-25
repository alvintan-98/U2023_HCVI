//
// Copyright (C) Trillium A Division of LTX 1998
//               ALL RIGHTS RESERVED
//
// Author: Diana Snitily - Contractor
// Module: TypeConverterVPtrKludge.cxx
// Created: Feb 18, 1998
// Description:
//

#include <ExprTypeConverter.hxx>
#define VPTR_KLUDGE_CXX
#include <TypeConverterVPtrKludge.hxx>



// This function is a kludge used to set up the virtual table pointer correctly. It
// needs to be called before any virtual functions can be called on a UnitTypeConverter.
void UnitTypeConverter::SetVPtr (const UnitTypeConverter *object, ConverterType type)
{

/* Part of the migration to WorkShop6 is the add a "virtual Dummy()" in BaseSharedObject,
   which caused virtual-talbe pointers points at the right location. Recalculating address
   is no longer needed.   */

    
    *(void **)((char *)object ) = UnitTypeConverter_DerivedVtbls[type];
}
