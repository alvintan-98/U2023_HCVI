/*************************************************************************\
* (c) Copyright 2002-2012, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

#pragma once

// This is a protected API for the Unison 3rd party interface. Do not change
// the API without explicit authorization.

#include "dev/UnisonErrors.h"

/// @file
/// @brief Defines @ref SiteAPIs "UTL_SiteInfo" object APIs 
/// @defgroup SiteAPIs Site Information
/// @par 
/// The UTL_SiteInfo API is provided for fast access to the current state of
/// the Site controls. This API is an extension of the Sites classes that is
/// defined in the user documentation.
///
/// The system software mainatains a set of Sites instances:
/// @par Loaded Sites
/// The "Loaded" site APIs represent the LoadedSites global object. The loaded sites
/// represent the set of sites that are currently loaded into the test program. This
/// is typically defined by the Active Adapterboard object but can be reduced upon
/// load of the program due to availabilty of instrument resources.
/// @par Selected Sites
/// The "Selected" site APIs represent the SelectedSites global object. The selected
/// sites represent the set of sites that were selected before the current execution
/// of the test program. The SelectedSites will always be a subset or equal to the
/// LoadedSites.
/// @par Enabled Sites
/// The "Enabled" site APIs represent the EnabledSites global object. The enabled
/// sites represent the set of sites selected by the Flow interpretter as the valid
/// sites for execution of the current Flow node.
/// @par Active Sites
/// The "Active" site APIs represent the ActiveSites global object. The active sites
/// represent the set of sites that are currently active. Upon entry into the code
/// from the Flow and Test executives, the active sites will be set equal to the
/// EnabledSites. The user can then manipluate the active sites using the SetActiveSites
/// method on the RunTime object.
/// @{
/// @ingroup ModelSupport

/// @brief %Object used for fast access to Site usage
class UTL_SiteInfo {
    public:

        // ActiveSites
/// @par 
///     The GetActiveSites method will return an array of SITE values representing
///     the set of currently active sites. The method will also return the number
///     of SITE values in the array in the num_sites parameter.
/// @par Example
/// @code
/// int nsites;
/// const SITE *sites = UTL_SiteInfo::GetActiveSites(nsites);
/// for (int ii = 0; ii < nsites; ii++) {
///     if (Data[sites[ii]] != UTL_VOID) ...
/// }
/// @endcode
        static const UTL::SITE *GetActiveSites(int &nsites)
        { 
            nsites = NumActiveSites;
            return ActiveArr;
        }
/// @par 
///     The GetFirstActiveSite method will return the first SITE available in the
///     set of currently active sites. This is provided as a fast way to get one
///     one a valid active site.
	static UTL::SITE GetFirstActiveSite()
	{ 
	    return ActiveArr[0]; 
 	}
/// @par 
///     The ValidActiveSite method is a fast access for testing if a specified
///     SITE value is enabled in the set of currently active sites.
        static bool ValidActiveSite(UTL::SITE site);

        // EnabledSites
/// @par 
///     The GetEnabledSites method will return an array of SITE values representing
///     the set of currently active sites. The method will also return the number
///     of SITE values in the array in the num_sites parameter.
/// @par Example
/// @code
/// int nsites;
/// const SITE *sites = UTL_SiteInfo::GetEnabledSites(nsites);
/// for (int ii = 0; ii < nsites; ii++) {
///     if (Data[sites[ii]] != UTL_VOID) ...
/// }
/// @endcode

        static const UTL::SITE *GetEnabledSites(int &nsites)
        { 
            nsites = NumEnabledSites;
            return EnabledArr;
        }
/// @par 
///     The GetFirstEnabledSite method will return the first SITE available in the
///     set of currently active sites. This is provided as a fast way to get one
///     one a valid active site.
	static UTL::SITE GetFirstEnabledSite()  
	{ 
	    return EnabledArr[0]; 
	}
/// @par 
///     The ValidEnabledSite method is a fast access for testing if a specified
///     SITE value is enabled in the set of currently active sites.
        static bool ValidEnabledSite(UTL::SITE site);

        // SelectedSites
/// @par 
///     The GetSelectedSites method will return an array of SITE values representing
///     the set of currently active sites. The method will also return the number
///     of SITE values in the array in the num_sites parameter.
/// @par Example
/// @code
/// int nsites;
/// const SITE *sites = UTL_SiteInfo::GetSelectedSites(nsites);
/// for (int ii = 0; ii < nsites; ii++) {
///     if (Data[sites[ii]] != UTL_VOID) ...
/// }
/// @endcode

        static const UTL::SITE *GetSelectedSites(int &nsites)
        { 
            nsites = NumSelectedSites;
            return SelectedArr;
        }
/// @par 
///     The GetFirstSelectedSite method will return the first SITE available in the
///     set of currently active sites. This is provided as a fast way to get one
///     one a valid active site.
	static UTL::SITE GetFirstSelectedSite()  
	{ 
	    return SelectedArr[0]; 
	}
/// @par 
///     The ValidSelectedSite method is a fast access for testing if a specified
///     SITE value is enabled in the set of currently active sites.
        static bool ValidSelectedSite(UTL::SITE site);

        // LoadedSites
/// @par 
///     The GetLoadedSites method will return an array of SITE values representing
///     the set of currently active sites. The method will also return the number
///     of SITE values in the array in the num_sites parameter.
/// @par Example
/// @code
/// int nsites;
/// const SITE *sites = UTL_SiteInfo::GetLoadedSites(nsites);
/// for (int ii = 0; ii < nsites; ii++) {
///     if (Data[sites[ii]] != UTL_VOID) ...
/// }
/// @endcode

        static const UTL::SITE *GetLoadedSites(int &nsites)
        { 
            nsites = NumLoadedSites;
            return LoadedArr;
        }
/// @par 
///     The GetFirstLoadedSite method will return the first SITE available in the
///     set of currently active sites. This is provided as a fast way to get one
///     one a valid active site.
	static UTL::SITE GetFirstLoadedSite()  
	{ 
	    return LoadedArr[0]; 
	}
/// @par 
///     The ValidLoadedSite method is a fast access for testing if a specified
///     SITE value is enabled in the set of currently active sites.
        static bool ValidLoadedSite(UTL::SITE site);

	friend class utl_Sites;
    private:
        static int NumActiveSites;
        static UTL::SITE ActiveArr[UTL::MAX_SUPPORTED_SITES];
        static int NumEnabledSites;
        static UTL::SITE EnabledArr[UTL::MAX_SUPPORTED_SITES];
        static int NumSelectedSites;
        static UTL::SITE SelectedArr[UTL::MAX_SUPPORTED_SITES];
        static int NumLoadedSites;
        static UTL::SITE LoadedArr[UTL::MAX_SUPPORTED_SITES];
};

/// @}
