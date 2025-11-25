#include <stdio.h>
#define VPTR_KLUDGE_CXX
#include <HWT_Support.hxx>
#include <HWT_vptr_kludge.hxx>


void EVH_SetVPtr(void *object, int , int type)
{
/* Part of the migration to WorkShop6 is the add a "virtual Dummy()" in BaseSharedObject,
   which caused virtual-talbe pointers points at the right location. Recalculating address
   is no longer needed.   */

	*(void **)((char *)object)= HWTool_DerivedVtbls[type];
}
