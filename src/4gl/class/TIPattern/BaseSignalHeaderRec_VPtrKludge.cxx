#include <SignalHeader.hxx>
#define VPTR_KLUDGE_CXX
#include <BaseSignalHeaderRec_VPtrKludge.hxx>


void BaseSignalHeaderRec::SetVPtr() const
{
/* Part of the migration to WorkShop6 is the add a "virtual Dummy()" in BaseSharedObject,
   which caused virtual-talbe pointers points at the right location. Recalculating address
   is no longer needed.   */

  *(void **)((char *)this ) = BaseSignalHeaderRec_DerivedVtbls[signal_type];
}

