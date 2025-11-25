#ifndef INCLUDE_CSCST_SITECTRLINTERFACE_H_HEADER_INCLUDED_C1240241
#define INCLUDE_CSCST_SITECTRLINTERFACE_H_HEADER_INCLUDED_C1240241

#include "CscDmdApi.h"
#include <vector>

//##ModelId=3ED532B203C9
/**
   This is an abstract class that serves as an interface class for the Sites
   API. It provides the following functions to enable the user to control the multi-site status.
   \n Here are the characteristics for each possible site status:
    <table>
    <tr><td>Status    </td><td>  Enabled  </td><td>  Active  </td><td>  Activatable  </td></tr>
    <tr><td>Disabled  </td><td>   No      </td><td>   No     </td><td>   No          </td></tr>
    <tr><td>Active    </td><td>   Yes     </td><td>   Yes    </td><td>   Yes         </td></tr>
    <tr><td>InActive  </td><td>   Yes     </td><td>   No     </td><td>   Yes         </td></tr>
    <tr><td>EOS       </td><td>   Yes     </td><td>   No     </td><td>   No          </td></tr>
    </table>
    \n A site must first be enabled before it can be set to be active/inactive.
    The operations for setting the active/inactive state will automatically be taken care of during
    the test run.    
*/ 
class CSCSiteCtrlInterface
{
  public:

#ifndef DOXYGEN_SHOULD_SKIP_THIS
   virtual ~CSCSiteCtrlInterface() {}

/** Not public.
*/
   // This API is concealed
   //
   // This API enables a given site to be operational. The site has to be
   // enabled first in order to set active/inactive. Once the site is enabled,
   // the site is active unless it is set to inactive. The setting of
   // active/inactive operations will be taken care during the test run
   // automatically. The hardware is only work on the active sites. 
   //  At the loading time, the site count is determined according to the
   // signal map file. The site number 0 to site count minus 1 will be enabled
   // at the loading time. If for some reasons, the site is disabled, users can
   // use this function to enable the site back on line again. The valid site
   // number is from 0 to site count minus 1. For example, if the site count is
   // 4, only 0, 1, 2, and 3 are valid site number to be enabled. If the site
   // is enabled already, it will not update the hardware again. 
   // \par Synopsis cscExec->Sites()->setEnable(const std::vector<unsigned int>& siteList)
   // \param[in] siteList: A vector of site number
   // \return void - 
   // \pre 
   // \par Example 
   // \n std::vector<unsigned int> siteList;
   // \n int siteCount = cscTester->SignalMap()->getSiteCount();
   // \n // Enable all sites
   // \n for (int i = 0; i < siteCount; ++i) {
   // \n siteList.push_back(i);
   // \n }
   // \n cscExec->Sites()->setEnable(siteList); 
   //  
   //##ModelId=3EE53D740338
    virtual  void setEnable(
      // Description: A vector of site number
      // Direction: Pass In
      const std::vector<unsigned int>& siteList) = 0;

   //##ModelId=3EE53D740343
/** Not public.
*/
   // This API is concealed
   //
   //  This API enables a given site to be operational. The site has to be
   // enabled first in order to set active/inactive. Once the site is enabled,
   // the site is active unless it is set to inactive. The setting of
   // active/inactive operations will be taken care during the test run
   // automatically. The hardware is only work on the active sites. 
   //  At the loading time, the site count is determined according to the
   // signal map file. The site number 0 to site count minus 1 will be enabled
   // at the loading time. If for some reasons, the site is disabled, users can
   // use this function to enable the site back on line again. The valid site
   // number is from 0 to site count minus 1. For example, if the site count is
   // 4, only 0, 1, 2, and 3 are valid site number to be enabled. If the site
   // is enabled already, it will not update the hardware again. 
   // \par Synopsis cscExec->Sites()->setEnable(const unsigned int siteNum)
   // \param[in] siteNum: A site number
   // \return void -   The return is void. 
   // \pre 
   // \par Example 
   // \n //Enable all sites
   // \n int siteCount = cscTester->SignalMap()->getSiteCount(); 
   // \n for (unsigned int siteNum = 0; i<siteCount; ++siteNum) { 
   // \n cscTester->Sites()->setEnable(siteNum);
   // \n }
   // 
   virtual  void setEnable(
      // Description: A site number
      // Direction: Pass-In
      // Unit: N/A
      const unsigned int siteNum) = 0;
#endif /* DOXYGEN_SHOULD_SKIP_THIS */

   //##ModelId=3EE53D74034E
   /**
      Returns a list of enabled site numbers. If no sites are enabled, 
      the returned vector will be empty. 
      \par Synopsis cscExec->Sites()->getEnable(std::vector<unsigned int>& siteList)
      \param[out] siteList  enabled site numbers
      \return void
      \par Example 
      \code
      std::vector<unsigned int> siteList;
      std::vector<unsigned int>::iterator site;
      cscExec->Sites()->getEnable(siteList);
      std::cout << "Enabled Sites: ";
      for (site = siteList.begin(); site != siteList.end(); ++site)
          std::cout << *site << " ";
      std::cout << std::endl;
      \endcode
   */ 
   virtual void getEnable(
      // Description: A vector of site number
      // Direction: Pass-Out
      // Unit: N/A
      std::vector<unsigned int>& siteList) = 0 ;

#ifndef DOXYGEN_SHOULD_SKIP_THIS
    //##ModelId=3EE53D740358
/** Not public.
*/    // This API is concealed
    //
    // This API disables the given sites to be non-operational. 
    // The operator may disable the sites due to the status of
    // prober/handler if the sockets for the particular sites are
    // broken, or the pin channels do not exist on a particular
    // tester or some other reasons. The valid site number is 
    // from 0 up to site count minus 1. If the site is disabled
    // already, it will not change the hardware qualified site
    // register again.
    // \par Synopsis cscExec->Sites()->setDisable(const std::vector<unsigned int>& siteList)
    // \param[in] siteList: a vector of site number
    // \return void - 
    // \pre 
    // \par Example 
    // \n std::vector<unsigned int> siteList;
    // \n int siteCount = cscTester->SignalMap()->getSiteCount();
    // \n // Disable all sites
    // \n for (int i = 0; i < siteCount; ++i) {
    // \n siteList.push_back(i);
    // \n }
    //
    // cscExec->Sites()->setDisable(siteList); 
    // 
    virtual void setDisable(
      // Description: a vector of site number
      // Direction: Pass In
      const std::vector<unsigned int>& siteList) = 0;

   //##ModelId=3EE53D74036A
/** Not public.
*/
    // This API is concealed
   //
   //  This API disables the given sites to be non-operational. The operator
   // may disable the sites due to the status of prober/handler if the sockets
   // for the particular sites are broken, or the pin channels do not exist on
   // a particular tester or some other reasons. The valid site number is from
   // 0 up to site count minus 1. If the site is disabled already, it will not
   // change the hardware qualified sites again. 
   // \par Synopsis cscExec->Sites()->setDisable(const unsigned int siteNum)
   // \param[in] siteNum: A site number
   // \return void -   The return is void. 
   // \pre   Default Conditions: N/A 
   // \par Example 
   // \n //Disable all sites
   // \n int siteCount = cscTester->SignalMap()->getSiteCount(); 
   // \n for (unsigned int siteNum = 0; i<siteCount; ++siteNum) { 
   // \n cscTester->Sites()->setDisable(siteNum);
   // \n }
   //  
   virtual void setDisable(
      // Description: A site number
      // Direction: Pass-In
      // Unit: N/A
      const unsigned int siteNum) = 0;
#endif // DOXYGEN_SHOULD_SKIP_THIS

   //##ModelId=3EE53D740374
   /**
      Returns a list of disabled site numbers. If no sites are enabled, 
      the returned vector will be empty. 
      \par Synopsis cscExec->Sites()->getDisable(std::vector<unsigned int>& siteList)
      \param[out] siteList  disabled site numbers
      \return void
      \par Example 
      \code
      std::vector<unsigned int> siteList;
      std::vector<unsigned int>::iterator site;
      cscExec->Sites()->getDisable(siteList);
      std::cout << "Disabled Sites: ";
      for (site = siteList.begin(); site != siteList.end(); ++site)
          std::cout << *site << " ";
      std::cout << std::endl;
      \endcode
    */ 
   virtual void getDisable(
      // Description: A vector of site number
      // Direction: Pass-Out
      // Unit: N/A
      std::vector<unsigned int>& siteList) = 0;

   //##ModelId=3EE53D740380
   /**
      Returns the site status for the specified site number. 
      \par Synopsis cscExec->Sites()->getStatus(const unsigned int siteNum)
      \param[in] siteNum site number of interest
      \return CSCSiteStatus - Enum:
      \arg DISABLED: site is disabled
      \arg ACTIVE: site is enabled and active
      \arg INACTIVE: site is enabled but inactive
      \arg EOS_INACTIVE: site is binned out (End Of Site)
      \arg INVALID: site number is out of range 
   */ 
   virtual CSC::DMD::CSCSiteStatus getStatus(
      // Description: The site number
      // Direction: Pass-In
      // Unit: N/A
      const unsigned int siteNum) = 0;

   /**
      Activates the specified sites if they are not disabled or EOS. Only
      a site that has been deactivated using setInactive() can be
      activated using this API.
      \n Valid site numbers range from zero to the site count minus 1. 
      Sites on the list that are disabled or EOS, cannot be activated.
      This API has no affect on sites in the list that are already active.
      \par Synopsis cscExec->Sites()->setActive(std::vector<unsigned int>& siteList)
      \param[in] siteList: list of site numbers to activate
      \return void
      \par Example
      \code
      // Re-activate all enabled sites
      std::vector<unsigned int> siteList;
      int siteCount = cscTester->SignalMap()->getSiteCount();
      for (int i = 0; i < siteCount; ++i) {
          if cscExec->Sites()->getStatus(i) != DISABLED)
              siteList.push_back(i);
      }
      cscExec->Sites()->setActive(siteList);
      \endcode
   */ 
   virtual void setActive(const std::vector<unsigned int>& siteList) = 0;

   /**
      Activates the specified site if it is not disabled or EOS. Only
      a site that has been deactivated using setInactive() can be
      activated using this API.
      \n Valid site numbers range from zero to the site count minus 1. 
      If the site is disabled or EOS, it cannot be activated. If the specified site
      is already active, this API has no affect.
      \par Synopsis cscExec->Sites()->setActive(const unsigned int siteNum)
      \param[in] siteNum site number of interest
      \return void
      \par Example 
      \code
      // Activate all sites
      int siteCount = cscTester->SignalMap()->getSiteCount();
      for (int i = 0; i < siteCount; ++i) {
          if cscExec->Sites()->getStatus(i) != DISABLED)
              cscExec->Sites()->setActive(i);
      }
      \endcode
   */ 
   virtual void setActive(const unsigned int siteNum) = 0;


   //##ModelId=3EE53D74038A
   /**  
      Returns a list of active site numbers. If no sites are active,
      the returned vector will be empty.
      \par Synopsis cscExec->Sites()->getActive(std::vector<unsigned int>& siteList)
      \param[out] siteList  active site numbers
      \return void
      \par Example 
      \code
      std::vector<unsigned int> siteList;
      std::vector<unsigned int>::iterator site;
      cscExec->Sites()->getActive(siteList);
      std::cout << "Active Sites: ";
      for (site = siteList.begin(); site != siteList.end(); ++site)
          std::cout << *site << " ";
      std::cout << std::endl;
      \endcode
   */ 
   virtual void getActive(
      // Description: A vector of site numbers
      // Direction: Pass-Out
      // Unit: N/A
      std::vector<unsigned int>& siteList) = 0;

   /**
      Deactivates the specified sites if they are not disabled or EOS.
      This API forces the sites to be deactivated. After being
      deactivated subsequent tests for the sites in the list will be 
      skipped until the site is activated again using the setActive() API.
      \n Valid site numbers range from zero to the site count minus 1. 
      Sites on the list that are disabled or EOS, cannot be deactivated.
      This API has no affect on sites in the list that are already inactive.
      \par Synopsis cscExec->Sites()->setInactive(std::vector<unsigned int>& siteList)
      \param[in] siteList: list of site numbers to deactivate
      \return void
      \par Example 
      \code
      // Deactivate all sites
      std::vector<unsigned int> siteList;
      int siteCount = cscTester->SignalMap()->getSiteCount();
      for (int i = 0; i < siteCount; ++i) {
          if cscExec->Sites()->getStatus(i) == ACTIVE)
              siteList.push_back(i);
      }
      cscExec->Sites()->setInactive(siteList);
      \endcode
    */ 
    virtual void setInactive(const std::vector<unsigned int>& siteList) = 0;

    /**
      Deactivates the specified site if it is not disabled or EOS.
      This API forces the site to be deactivated. If the site is not
      activated again using the setActive() API, it will be binned in 
      the soft bin that is set when setInactive() is called. After being
      deactivated subsequent tests for the site will be skipped
      until the site is activated again using the setActive() API.
      \n Valid site numbers range from zero to the site count minus 1. 
      If the site is disabled or EOS, it cannot be deactivated. 
      This API has no affect if the site is already inactive.
      \par Synopsis cscExec->Sites()->setInactive(const unsigned int siteNum)
      \param[in] siteNum site number of interest
      \return void
      \par Example 
      \code
      // Deactivate all sites
      int siteCount = cscTester->SignalMap()->getSiteCount();
      for (int i = 0; i < siteCount; ++i) {
          if cscExec->Sites()->getStatus(i) == ACTIVE)
              cscExec->Sites()->setInactive(i);
      }
      \endcode
    */ 
    virtual void setInactive(const unsigned int siteNum) = 0;

   //##ModelId=3EE53D74039C
   /** 
      Returns a list of inactive site numbers. If no sites are inactive, 
      the returned vector will be empty. 
      \n
      \n Note: The returned list of sites excludes those that are EOS_INACTIVE. 
      \par Synopsis cscExec->Sites()->getInactive(std::vector<unsigned int>& siteList)
      \param[out] siteList  inactive site numbers
      \return void
      \par Example 
      \code
      std::vector<unsigned int> siteList;
      std::vector<unsigned int>::iterator site;
      cscExec->Sites()->getInactive(siteList);
      std::cout << "Inactive Sites: ";
      for (site = siteList.begin(); site != siteList.end(); ++site)
          std::cout << *site << " ";
      std::cout << std::endl;
      \endcode
    */ 
   virtual void getInactive(
      // Description: A vector of site number
      // Direction: Pass-Out
      // Unit: N/A
      std::vector<unsigned int>& siteList) = 0;

#ifndef DOXYGEN_SHOULD_SKIP_THIS
   /**
      Designates the specified site to be the qualified site. "Qualified site"
      means that it is enabled and active on the hardware. This function is used to
      serialize an operation, especially when there are central resources that can
      only be connected on one site at a time. Use this API to temporarily
      disqualify all other active sites and select only one active site at a time.
      After the serial operations complete, use restoreQualifed() to restore all the
      active sites to the qualified state.
      \par Synopsis cscExec->Sites()->selectQualified(unsigned int siteNum)
      \param[in] siteNum site number to be qualified
      \return void
      \see Detailed example in restoreQualified()
   */ 
   //##ModelId=3FBD707D03E5
   virtual void selectQualified(
      // Description: a site number
      // Direction: Pass In
      unsigned int siteNum) = 0;

   /**
      Restores all active sites to the qualified state. "Qualified"
      means that the sites are enabled and active on the hardware.
      \par Synopsis cscExec->Sites()->restoreQualified()
      \return void
      \par Example 
      \code
      unsigned int siteNum;
      std::vector<unsigned int> activeSites;
      std::vector<unsigned int>::iterator site;
      cscExec->Sites()->getActive(activeSites);
      for (site = activeSites.begin(); site != activeSites.end(); ++site) { 
         cscExec->Sites()->selectQualified(*site);
	 // do some serial operation one site at a time
	 ...
      } 
      // now restore all active sites to be qualified again
      cscExec->Sites()->restoreQualified(); 
      \endcode
    */ 
   //##ModelId=3FBD707E0061
   virtual void restoreQualified() = 0;

   /**
    Returns the list of qualififed sites. The returned list should be
    the same as calling cscExec->Sites()->getActive(). 
    \par Synopsis cscExec->Sites()->getQualified(std::vector<unsigned int>& siteList)
    \param[out] siteList: A vector of site number
    \return void
    \par Example 
    \code
    std::vector<unsigned int> siteList;
    cscExec->Sites()->getQualified(siteList);
    \endcode
    */ 
   virtual void getQualified(std::vector<unsigned int> &siteList) = 0;
#endif /* DOXYGEN_SHOULD_SKIP_THIS */

   /**
      Returns a list of End-Of-Site (EOS) site numbers. If no sites are EOS, 
      the returned vector will be empty. 
      \n At Start of Test, all enabled sites are activated. Assuming
      that failure Override for the associated test type is not enabled,
      if a device fails a test on a site and the site is binned to a FAIL bin,
      the site status will be set to End-Of-Site and subsequent tests for 
      the site will be skipped.
      \par Synopsis cscExec->Sites()->getEOSInactive(std::vector<unsigned int>& siteList)
      \param[out] siteList: list of EOS site numbers
      \return void
      \par Example 
      \code
      std::vector<unsigned int> siteList;
      std::vector<unsigned int>::iterator site;
      cscExec->Sites()->getEOSInactive(siteList);
      std::cout << "EOS Sites: ";
      for (site = siteList.begin(); site != siteList.end(); ++site)
          std::cout << *site << " ";
      std::cout << std::endl;
      \endcode
   */ 
   virtual void getEOSInactive(
      // Description: A vector of site number
      // Direction: Pass-Out
      // Unit: N/A
      std::vector<unsigned int>& siteList) = 0;

   /**  
	Returns the list of sites that can be activated. This includes all sites
	that are active or inactive, excluding the EOS_INACTIVE sites.
	If no sites are activatable, the returned vector will be empty. 
	\par Synopsis cscExec->Sites()->getActive(std::vector<unsigned int>& siteList)
	\param[out] siteList activatable site numbers
	\return void
	\par Example 
	\code
	std::vector<unsigned int> siteList;
	std::vector<unsigned int>::iterator site;
	cscExec->Sites()->getActivatable(siteList);
	std::cout << "Activatable Sites: ";
	for (site = siteList.begin(); site != siteList.end(); ++site)
            std::cout << *site << " ";
	std::cout << std::endl;
	\endcode
    */ 
   virtual void getActivatable(std::vector<unsigned int>& siteList) = 0;


   /**  
    Select only the given site to be active. All the other enabled sites will be set to inactive.
    \par Synopsis cscExec->Sites()->SelectActive(const unsigned int siteNum)
    \param[in] siteNum an enabled site number
    \return void
    \par Example 
    \code
    // Loop through all active sites, and select one site to be active at a time.
    std::vector<unsigned int> activeSiteList;
    std::vector<unsigned int>::iterator site;
    cscExec->Sites()->getActive(activeSiteList);
    for (site = activeSiteList.begin(); site != activeSiteList.end(); ++site) {
        cscExec->Sites()->selectActive(*site);
        // do some function on the active site.
        ....................
    } 
    \endcode
    */ 
   virtual void selectActive(const unsigned int siteNum) = 0;

};


#endif /* INCLUDE_CSCST_SITECTRLINTERFACE_H_HEADER_INCLUDED_C1240241 */
