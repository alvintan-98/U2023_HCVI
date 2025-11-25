#include <PatternGroupSupport.hxx>
#define VPTR_KLUDGE_CXX
#include "EVP_TimsetLookup_VPtrKludge.hxx"


void EVP_TimsetLookup::SetVPtr() const
{
/* Part of the migration to WorkShop6 is the add a "virtual Dummy()" in BaseSharedObject,
   which caused virtual-talbe pointers points at the right location. Recalculating address
   is no longer needed.   */

  *(void **)((char *)this ) = EVP_TimsetLookup_DerivedVtbls[type];
}

