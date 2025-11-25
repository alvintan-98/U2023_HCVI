#pragma once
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
#include <string>

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// NAMESPACE RFS
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
namespace RFS
{

  //--------------------------------------------------------------------------
  // The class LicenseSupport has no references to rf or reddragon.  It's here just because
  // it's used for reddragon but is generic enough to be put anywhere.

  // NOTE: This class functionality should really be part of UTLRuntimeSupport::TestAndCheckoutLicense
  // The caller should not have to deal with caching if we have a license or not to prevent going to the server.

  class LicenseSupport
  {
  public:
    LicenseSupport(std::string const &licenseKey);
    ~LicenseSupport();

    // if licenses are not found then don't check again during program execution for additional licenses.
    // We don't change while the same program is loaded.
    // The caller can set forceCheck=true to check for licenses additional times.
  
    unsigned CheckAndAcquireLicenses(unsigned totalLicenseRequested, bool forceCheck = false);
    
  private:

      unsigned totalLicenseAcquired;
      unsigned totalMaxLicenseRequested;
      std::string licenseKey;

      // Disallow copies of any kind.
      LicenseSupport(LicenseSupport const &)=delete;
      LicenseSupport &operator=(LicenseSupport const &)=delete;
  };

}
