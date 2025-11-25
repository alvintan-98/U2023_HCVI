/*************************************************************************\
* (c) Copyright 2020-2020, Cohu Inc.                                      *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu. Unless otherwise agreed to in writing  *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.                                     *
*   All Rights Reserved.                                                  *
\*************************************************************************/
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// rfLicenseSupport.h 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// INCLUDES
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

// local
#include "rfLicenseSupport.h"


// unison
#include "dev/UTL_ModelSupport.h"

// Eternal variables
extern bool LtxSoftwareUnitTest;


using namespace LTXC;
using namespace RFS;

LicenseSupport::LicenseSupport(std::string const &licenseKey) : 
  totalLicenseAcquired(0),
  totalMaxLicenseRequested(0),
  licenseKey(licenseKey)
{
}

LicenseSupport::~LicenseSupport() 
{
}

unsigned LicenseSupport::CheckAndAcquireLicenses(unsigned totalLicenseRequested, bool forceCheck)
{
  // if licenses are not found then don't check again during program execution for additional licenses.
  // We don't change while the same program is loaded.
  // The caller can set forceCheck=true to check for licenses additional times.
       
  if ((forceCheck == false) && ((totalLicenseAcquired >= totalLicenseRequested) || 
                                ((totalMaxLicenseRequested >= totalLicenseRequested)  && !LtxSoftwareUnitTest))) {
    return totalLicenseAcquired;
  }

  // Update Max Requested so it has the most licenses it tried to acquire.
  if (totalMaxLicenseRequested < totalLicenseRequested) {
    totalMaxLicenseRequested = totalLicenseRequested;
  }

  // Try to get as many licenses as requested
  for(unsigned ii(totalLicenseRequested); ii >= 0; --ii) {
    if (ii == 0) {
      totalLicenseAcquired = ii;
      break;
    }
    if (UTLRuntimeSupport::TestAndCheckoutLicense(licenseKey, ii)) {
      totalLicenseAcquired = ii;
      break;
    }       
  }
  return totalLicenseAcquired;
}
