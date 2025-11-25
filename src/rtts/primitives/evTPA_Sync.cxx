
#include <evTPA_Sync.hxx>
#include "include/tpa.h"

evTPA_Sync::
evTPA_Sync() : Flag(TPA_SYNC_CLEAR)
{
	TR_DEBUG1(HWP_SOFTWARE, BIT_8, 0, "evTPA_Sync() constructed %08X", this);
}

evTPA_Sync::
~evTPA_Sync()
{
	Flag = TPA_SYNC_CLEAR;
	TR_DEBUG1(HWP_SOFTWARE, BIT_8, 0, "evTPA_Sync() destructed %08X", this);
}

