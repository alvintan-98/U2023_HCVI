#include <stdio.h>
#define VPTR_KLUDGE_CXX

#include <Vx6_PatternLV.hxx>
#include <PatternLV_VPtrKludge.hxx>

/* This function is a kludge used to set up the pointer to the virtual table correctly.
This needs to be called before any virtual functions can be called on a BaseSymbol. */
void EVP_PatternLV_SetVPtr (void *object, int , int type)
{
/* Part of the migration to WorkShop6 is the add a "virtual Dummy()" in BaseSharedObject,
   which caused virtual-talbe pointers points at the right location. Recalculating address
   is no longer needed.   */

    *(void **)((char *)object ) = EVP_PatternLV_DerivedVtbls[type];
}





