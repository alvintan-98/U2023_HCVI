////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation 2012
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////

#pragma once

#include "UnisonVars.h"

namespace UTL
{
    /** @file
    @brief Defines @ref SITESContext "SitesContext" object */
    /** @defgroup SITESContext Sites Context
    @{
    @ingroup Sites
    @par Description
    
    The SitesContext object provides the ability to initialize
    instruments for all sites even when called from a test with reduced
    sites enabled. It provides a mechanism for temporarily setting the
    sites to be equal to loaded sites.

    @note The capability to traverse all loaded sites is dangerous if
    used incorrectly in a multisite traversal.
            
    When an instance of this class is defined it reads the current
    setting of the ActiveSites and stores it, then sets the ActiveSites
    to either #LoadedSites or #SelectedSites. The destructor restores the
    ActiveSites.

    */
            
  // ENUM DECLARATIONS *******************************************************
    /** @brief @ref SITESContext "SitesContext" site choices */
  enum SiteContextType {
    LOADED_SITES_TYPE,      ///< #LoadedSites
    SELECTED_SITES_TYPE,    ///< #SelectedSites
    ACTIVE_SITES_TYPE       ///< #ActiveSites
  };
  typedef EnumS<SiteContextType> SiteContextTypeS;

  // CLASS DECLARATION *******************************************************
  /** @brief %Object used for @ref SITESContext "SitesContext" */
  class SitesContext
  {
  public:
    /**
    Constructor
    @par Synopsis
    
    - SitesContext myContext(Type);
    
    @starttable
      @startrow
         @header{ Argument }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Type }
         @cell{ One of:
                - #LOADED_SITES_TYPE - sets sites to #LoadedSites
                - #SELECTED_SITES_TYPE - sets sites to #SelectedSites
                - #ACTIVE_SITES_TYPE - saves sites to #ActiveSites }
      @endrow
    @endtable
    
    @par Description
              
    When an instance of this class is defined it reads the current
    setting of the ActiveSites and stores it, then sets the ActiveSites
    to either #LoadedSites or #SelectedSites.
    The ACTIVE_STIES_TYPE simply stores the current ActiveSites for restoring.
                    
    @par Examples

    @code
if (firstRun) {
  SitesContext cxt(LOADED_SITES_TYPE);
  RF.DefineSetup  ( RFSetup1, IN850,  RF_SOURCE_CW, RF_GEN_SPLIT );
   ...
  RF.ResolveSetup ( RFSetup5 );
  firstRun = false;
} // ~ctx() is run here
    @endcode

    @par See also
                    
    - ~SitesContext() - destructor restores the correct sites
    */
    SitesContext(SiteContextType type = LOADED_SITES_TYPE);
    /**
    Destructor
    @par Synopsis
    
    - ~SitesContext();
    
    @par Description
              
    The ~SitesContext() destructor restores the
    ActiveSites when the SitesContext() object goes out of scope.
                    
    @par Examples

    @code
if (firstRun) {
  SitesContext cxt(LOADED_SITES_TYPE);
  RF.DefineSetup  ( RFSetup1, IN850,  RF_SOURCE_CW, RF_GEN_SPLIT );
   ...
  RF.ResolveSetup ( RFSetup5 );
  firstRun = false;
} // ~ctx() is run here
    @endcode

    @par See also
                    
    - SitesContext() - constructor temporarily sets the sites
    */
    ~SitesContext();

  private:
    SitesContext(const SitesContext &);
    SitesContext &operator=(const SitesContext &);

    SiteContextType Type;
    Sites           RestoreSites;
  };
  /** @} */
}
//------------------------------------------------------------------------------

