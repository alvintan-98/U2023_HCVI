#include <stdio.h>
#define VPTR_KLUDGE_CXX
#include "BaseSharedObject.hxx"
#include "symtab.hxx"
#include "array_typedefs.hxx"
#include "Chrptr1dArray.hxx"
#include "SiteSegmentMap.hxx"
#include "set"
#include "iosfwd"
#include "PinType.hxx"
#include <PT_vptr_kludge.hxx>


void EVP_SetVPtr(void *object, int , int type)
{
/* Part of the migration to WorkShop6 is the add a "virtual Dummy()" in BaseSharedObject,
   which caused virtual-talbe pointers points at the right location. Recalculating address
   is no longer needed.   */

	*(void **)((char *)object)= PinType_DerivedVtbls[type];
}
