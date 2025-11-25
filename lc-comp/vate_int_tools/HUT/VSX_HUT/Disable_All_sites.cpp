//==============================================================================
// Disable_All_sites.cpp (User function)
//
//	void Disable_All_sites_user_init(test_function& func)
//	void Disable_All_sites(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "Disable_All_sites.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

void Disable_All_sites_user_init(test_function& func)
{
	Disable_All_sites_params *ours;
	ours = (Disable_All_sites_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************

void Disable_All_sites(test_function& func)
{
	// The two lines below must be the first two in the function.
	Disable_All_sites_params *ours;
	ours = (Disable_All_sites_params *)func.params;
	if(ours->disableAllSites)
	{
		UF.Site.DisableAllSites();
		disableSites = true;
	}
	else
		disableSites = false;
}
