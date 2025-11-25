//==============================================================================
// AWG_DIG_SyncBus.cpp (User function)
//
//	void AWG_DIG_SyncBus_user_init(test_function& func)
//	void AWG_DIG_SyncBus(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "AWG_DIG_SyncBus.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

void AWG_DIG_SyncBus_user_init(test_function& func)
{
	AWG_DIG_SyncBus_params *ours;
	ours = (AWG_DIG_SyncBus_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************

void AWG_DIG_SyncBus(test_function& func)
{
	// The two lines below must be the first two in the function.
	AWG_DIG_SyncBus_params *ours;
	ours = (AWG_DIG_SyncBus_params *)func.params;

}
