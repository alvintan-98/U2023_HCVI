#ifndef CSC_SIGNALMAPPERSIGNALINTERFACE_H_HEADER_INCLUDED
#define CSC_SIGNALMAPPERSIGNALINTERFACE_H_HEADER_INCLUDED

//**************************************************************
//
//  Revision Information:
//
//  $Revision: 19 $
//  $Date:  06/02/03 2:15p $
//  $Author:    sbaghdas $
//
//**************************************************************
//
//  $Workfile:   CSCSignalMapPerSignalInterface.h $
//
//--------------------------------------------------------------
//
//  Copyright(c) Credence Systems Inc., 2003
//
//  Version:    1.0
//
//  Date:       06/02/03
//
//  Author:     Suren Baghdasaryan
//
//  Description:    CSCSignalMapPerSignalInterface class defines an abstract 
//                  interface that enables users to get signal map information for a particular signal.
//                  This interface is a part of user API.
//
//--------------------------------------------------------------

#include <vector>                            //    STL vector class
#include <string>                            //    STL string class
#include "CscDmdApi.h"                       //    API types and constants

//##ModelId=3F0C5BD80370
/**
 CSCSignalMapPerSignalInterface is the abstract class with which the user can 
 access the Per Signal Signal Map information represented in the test program.
 This class documents the contract between the user and the system for
 signal map information for a specific signal or signal group.
*/
class CSCSignalMapPerSignalInterface
{
  public:
      virtual ~CSCSignalMapPerSignalInterface() {}

    //##ModelId=3F0C5BDD009D
    /**
    Returns a list of the signals and signal groups that are contained in the specified signal group. 
    Returns only the names as they are defined in the signal block of the STIL file meaning that
    no recursion for subgroups is done, however the returned list will contain the subgroup names.
    \n
    \n Note: If the specified list contains elements before it is passed to the function those elements will 
    be removed. 
    \n
    \n Note: If the specified name is an elemental signal instead of a group, the returned list will be empty.
    \par Synopsis cscTester->SignalMap()->Signal()->getMemberNames(std::vector<std::string> & nameList)
    \param[out] nameList: Signal group member names
    \return void
    \par Example 
    \code
    // Assume that Signal1, Signal2, Signal3, Group1 and Group2 are signals and signal groups. 
    // Group1 contains Signal1 and Group2; Group2 contains Signal2 and Signal3.
    std::vector<std::string> nameList;
    cscTester->SignalMap()->Signal("Group1")->getMemberNames(nameList);
    std::vector<std::string>::const_iterator iter;
    std::cout << "Group1 contains: ";
    for(iter = nameList.begin();iter != nameList.end(); ++iter)
    {
        std::cout << *iter << " ";
    } 
    std::cout << std::endl;
    \endcode
    Output: Group1 contains: Signal1 Group2
    */
    virtual void getMemberNames(std::vector<std::string> & nameList) = 0;

    //##ModelId=3F0C5BDD00A7
    /**
    Returns the number of signals and signal groups that are contained in the specified signal group. 
    Returns only the count of the signals as they are defined in the signal block of the STIL file, meaning that
    no recursion for subgroups is done, however the returned count will include the subgroups.
    \par Synopsis cscTester->SignalMap()->Signal()->getMemberCount()
    \return unsigned int -   Number of signals and signal groups
    \par Example 
    \code
    // Assume that Signal1, Signal2, Signal3 are signals, and Group1 and AllSigs are signal groups.
    // Group1 contains Signal1 and Group2; AllSigs contains Group1 and Signal3.
    unsigned int ulMemberCount = cscTester->SignalMap()->Signal("AllSigs")->getMemberCount(); 
    std::cout << "AllSigs contains " << ulMemberCount << " members" << std::endl;
    \endcode
    Output: AllSigs contains 2 members.
    */
    virtual unsigned int getMemberCount() = 0;

    /**
    Returns a list of the elemental signal names that are contained in the specified signal group. 
    If the specified group contains subgroups, they are expanded into elemental signals so the returned list 
    will not contain any subgroup names. The returned list may contain duplicate elemental 
    signal names if any of its subgroups contain the same elemental signals.
    \n
    \n Note: If the specified list contains elements before it is passed to the function those elements will 
    be removed. 
    \n
    \n Note: If the specified name is an elemental signal instead of a group, the returned list will be empty.
    \par Synopsis cscTester->SignalMap()->Signal()->getElementalMemberNames(std::vector<std::string> & nameList)
    \param[out] nameList: Signal group elemental member names
    \return void
    \par Example 
    \code
    // Assume that Signal1, Signal2, Signal3 are signals, and Group1 and AllSigs are signal groups.
    // Group1 contains Signal1 and Group2; AllSigs contains Group1 and Signal3.
    std::vector<std::string> nameList;
    cscTester->SignalMap()->Signal("AllSigs")->getElementalMemberNames(nameList);
    std::vector<std::string>::const_iterator iter;
    std::cout << "AllSigs contains: ";
    for(iter = nameList.begin();iter != nameList.end(); ++iter)
    {
        std::cout << *iter << " ";
    } 
    std::cout << std::endl;
    \endcode
    Output: AllSigs contains Signal1 Signal2 Signal3
    */
    virtual void getElementalMemberNames(std::vector<std::string> & nameList) = 0;

    /**
    Returns the number of elemental signals that are contained in the specified signal group.
    If the specified group contains subgroups, the subgroups are expanded and the count includes
    the sum of all the elemental signals in each subgroup and will not include the subgroup names.
    The returned list may contain duplicate elemental signal names if any of its subgroups contain
    the same elemental signals. Such signals are included more than once in the calculation as if
    each instance were another signal.
    \n
    \n Note: If the specified name is an elemental signal instead of a group, the returned list will be empty.
    \par Synopsis cscTester->SignalMap()->Signal()->getElementalMemberCount()
    \return unsigned int -   Number of elemental signals
    \par Example 
    \code
    // Assumption that Signal1, Signal2, and Signal3 are signals and that Group1 and Group2 are signal groups.
    // Group1 contains Signal1 and Group2; Group2 contains Signal1 and Signal3.
    unsigned int ulMemberCount; 
    ulMemberCount = cscTester->SignalMap()->Signal("Group1")->getElementalMemberCount(); 
    std::cout << "Group1 contains " << ulMemberCount << " elemental signals" << std::endl;
    \endcode
    Output: Group1 contains 3 elemental signals
    */
    virtual unsigned int getElementalMemberCount() = 0;

    //##ModelId=3F0C5BDD00B2
    /**
    Returns the names of the signal groups that contain the specified signal or signal group. 
    Returns only the names as they are defined in the signal group block of the STIL file meaning that
    no recursion for subgroups is done.
    \n
    \n Note: If the specified list contains elements before it is passed to the function those elements will 
    be removed. 
    \n
    \n Note: If the specified name is not contained in any signal group, the returned list will be empty.
    \par Synopsis cscTester->SignalMap()->Signal()->getContainingGroupNames(std::vector<std::string> & nameList)
    \param[out] nameList: Signal group names
    \return void
    \par Example 
    \code
    // Assume that Signal1, Signal2, and Signal3 are signals and that Group1, Group2 and Group3 are signal groups. 
    // Group1 contains Signal1 and Group2; Group2 contains Signal2 and Signal3; Group3 contains Signal2.
    std::vector<std::string> nameList;
    cscTester->SignalMap()->Signal("Signal2")->getContainingGroupNames(nameList);
    std::vector<std::string>::const_iterator iter;
    std::cout << "Groups: ";
    for(iter = nameList.begin(); iter != nameList.end(); ++iter)
    {
        std::cout << "*iter << " ";
    } 
    std::cout << " contain Signal2" << std::endl;
    \endcode
    Output: Groups: Group2 Group3 contain Signal2
    */
    virtual void getContainingGroupNames(std::vector<std::string> & nameList) = 0;

    //##ModelId=3F0C5BDD00BD
    /**
    Returns the number of signal groups that contain the specified signal or signal group. 
    Returns only the count of the signal groups as they are defined in the signal block of the STIL file, 
    meaning that no recursion for subgroups is done.
    \n
    \n Note: If the specified name is not contained in any group, the returned value is 0.
    \par Synopsis cscTester->SignalMap()->Signal()->getContainingGroupCount()
    \return unsigned int -   The number of signal groups that contain the specified signal or signal group. 
    \par Example 
    \code
    // Assume that Signal1, Signal2, and Signal3 are signals and that Group1, Group2 and Group3 are signal groups.
    // Group1 contains Signal1 and Group2; Group2 contains Signal2 and Signal3; Group3 contain Signal2.
    unsigned int ulGroupCount = cscTester->SignalMap()->Signal("Signal2")->getContainingGroupCount();
    std::cout << "Signal2 is contained in " << ulGroupCount << " groups" << std::endl;
    \endcode
    Output: Signal2 is contained in 2 groups
    */
    virtual unsigned int getContainingGroupCount() = 0;

    //##ModelId=3F0C5BDD00C6
    /**
    Returns the list of the resource names associated with the specified signal or signal group and site. 
    If a signal group is specified, the list may contain more than one element, otherwise it will 
    contain only one element.
    \n
    \n Note: If the specified list contains elements before it is passed to the function those elements will 
    be removed. 
    \par Synopsis cscTester->SignalMap()->Signal()->getResourceNames(const unsigned int siteNum, std::vector<std::string>& nameList)
    \param[in] siteNum: Site number of interest
    \param[out] nameList: Resource names associated with the given signal and site
    \return void
    \par Example 
    \code
    // Assume that there are two sites and two signals: Signal1 and Signal2 as follows:
    // Group1 contains Signal1 and Signal2
    // Site 0: Signal1 DIG01 Channel 0
    // Site 1: Signal1 DIG01 Channel 2
    // Site 0: Signal2 DIG01 Channel 1
    // Site 1: Signal2 DIG02 Channel 2
    std::vector<std::string> nameList;
    cscTester->SignalMap()->Signal("Group1")->getResourceNames(1, nameList);
    std::vector<std::string>::const_iterator iter;
    std::cout << "Group1/Site 1 associated with: ";
    for(iter = nameList.begin();iter != nameList.end(); ++iter)
    {
        std::cout << *iter << " ";
    }
    std::cout << " resources." << std::endl;
    \endcode
    Output: Group1/Site 0 is associated with: DIG01 DIG02 resources.
    */
    virtual void getResourceNames(const unsigned int siteNum, std::vector<std::string>& nameList) = 0;

    //##ModelId=3F0C5BDD00D9
    /**
    Returns the channel numbers for the specified signal or signal group with the specified
    resource and site number.
    If a signal group is specified, the list may contain more than one element, otherwise it will 
    contain only one element.
    \n
    \n Note: If the specified list contains elements before it is passed to the function those elements will 
    be removed. 
    \par Synopsis cscTester->SignalMap()->Signal()->getChannelNumbers(const unsigned int siteNum, const std::string& resourceName, std::vector<unsigned int>& channelList)
    \param[in] siteNum: Site number of interest
    \param[in] resourceName: Resource name
    \param[out] channelList: Channel numbers associated with the given resource and site
    \return void
    \par Example 
    \code
    // Assume that there are two sites and two signals: Signal1 and Signal2 as follows:
    // Group1 contains Signal1 and Signal2
    // Site 0: Signal1 DIG01 Channel 0
    // Site 1: Signal1 DIG01 Channel 2
    // Site 0: Signal2 DIG01 Channel 1
    // Site 1: Signal2 DIG02 Channel 2
    std::vector<unsigned int> channelList;
    cscTester->SignalMap()->Signal("Group1")->getChannelNumbers(1, "DIG01", channelList);
    std::vector<unsigned int>::const_iterator iter;
    std::cout << Group1/Site 0/Resource DIG01 associated with channels: ";
    for(iter = channelList.begin();iter != channelList.end(); ++iter)
    {
        std::cout << *iter << " ";
    } 
    std::cout << std::endl;
    \endcode
    Output: Group1/Site 0/Resource DIG01 associated with: channels 2
    */
    virtual void getChannelNumbers(const unsigned int siteNum, 
      const std::string& resourceName, std::vector<unsigned int>& channelList) = 0;

    //##ModelId=3FB5463E02C3
    /**
    Returns the internal ID number of a signal or signal group. 
    \par Synopsis cscTester->SignalMap()->Signal()->getID()
    \return unsigned int -   A unique ID number representing the signal or signal group.
    \par Example 
    \code
    unsigned int ulID = cscTester->SignalMap()->Signal("Signal1")->getID();
    std::cout << "Signal1 ID is: " << ulID << std::endl;
    \endcode
    Output: Signal1 ID is: 4101
    */
    virtual unsigned int getID() = 0;

    //##ModelId=3FB5463E02EB
    /**
    Provides a way to determine if the specified name is an elemetal signal or a signal group. 
    \par Synopsis cscTester->SignalMap()->Signal()->isElemental()
    \return bool
    \arg true the specified name is assigned to an elemental signal
    \arg false the specified name is assigned to a signal group 
    \par Example 
    \code
    if (cscTester->SignalMap()->Signal("Signal1")-> isElemental ())
        std::cout << "Signal1 is an elemental signal" << std::endl;
    else
        std::cout << "Signal1 is a signal group" << std::endl;
    \endcode
    Output: Signal1 is an elemental
    */
    virtual bool isElemental() = 0;

    //##ModelId=3FB5463E0313
    /**
    Returns the signal type of the specified elemental signal. 
    \n
    \n Note: Use the isElemental() function to determine if the signal is an elemental or a group before
    calling this function.
    \par Synopsis cscTester->SignalMap()->Signal()->getType()
    \return CSCSignalType -   Type of the elemental signal. 
    \arg SIGTYPE_IN Signal type is Input 
    \arg SIGTYPE_OUT Signal type is Output 
    \arg SIGTYPE_INOUT Signal type is Bidirectional 
    \arg SIGTYPE_SUPPLY Signal type is Supply 
    \arg SIGTYPE_PSEUDO Signal type is Pseudo 
    \par Exceptions:
    \n If a signal group is specified, an exception is thrown.
    \par Example 
    \code
    if(cscTester->SignalMap()->Signal("Signal1")->isElemental())
    {
        switch(cscTester->SignalMap()->Signal("Signal1")->getType())
        {
          case (SIGTYPE_IN): 
	      std::cout << "Signal1: Input" << std::endl; 
	      break; 
          case (SIGTYPE_OUT):
	      std::cout << "Signal1: Output" << std::endl;
	      break;
	  case (SIGTYPE_INOUT):
              std::cout << "Signal1: Bidir" << std::endl;
	      break;
	  case (SIGTYPE_SUPPLY):
	      std::cout << "Signal1: Supply" << std::endl; 
	      break; 
	  case (SIGTYPE_PSEUDO): 
	      std::cout << "Signal1: Pseudo" << std::endl; 
	      break; 
        }
    } else std::cout << "Signal1 is a Group" << std::endl; 
    \endcode
    Output: Signal1: Output
    */
    virtual CSC::DMD::CSCSignalType getType() = 0;

    //##ModelId=4182D0AA00D1
    /**
    Returns the names of any scan chains associated with the specified signal.
    \n
    \n Note: Use the isElemental() function to determine if the signal is an elemental or a group before
    calling this function.
    \n
    \n Note: If the specified signal is not connected to any scan chain, the returned list is empty.
    \par Synopsis cscTester->SignalMap()->Signal()->getScanChains(std::vector<std::string>& nameList)
    \param[out] nameList: List of the scan chain names associated with the signal
    \return void
    \par Example 
    \code
    //  Assume that ScanIn0 is a scan signal and is connected to scan chains ScanChain0 and ScanChain1
    if(cscTester->SignalMap()->Signal("ScanIn0")->isElemental())
    {
        vector<string> nameList;
	cscTester->SignalMap()->Signal("ScanIn0")->getScanChains(nameList);
	vector<string>::iterator iter;
	std::cout << " ScanIn0 is connected to scan chain: ";
	for (iter = nameList.begin(); iter != nameList.end(); ++iter)
	{
            std::cout << *iter << " ";
	}
	std::cout << std::endl;
    }
    \endcode
    Output: ScanIn0 is connected to scan chain ScanChain0 ScanChain1
    */
    virtual void getScanChains(std::vector<std::string>& nameList) = 0;

   //##ModelId=4182D0AA0149
   /**
   Returns the scan type of the specified elemental signal.
   \n
   \n Note: If the specified signal is not a scan signal or if it is a signal group SCANUSE_NONE will be returned.
   \par Synopsis cscTester->SignalMap()->Signal()->getScanUse()
   \return CSCSignalScanType Scan type of the signal: Enum.
   \arg SCANUSE_NONE Not a scan signal
   \arg SCANUSE_IN Input scan signal
   \arg SCANUSE_OUT Output scan signal
   \arg SCANUSE_MCLOCK Master scan clock 
   \arg SCANUSE_SCLOCK Slave scan clock 
   \par Example 
   \code
   // Assume that ScanIn0 is a scan signal with ScanIn attribute
   switch(cscTester->SignalMap()->Signal("ScanIn0")->getScanUse())
   {
       case (SCANUSE_NONE): 
           std::cout << "ScanIn0 is not a scan signal" << std::endl; 
	   break; 
       case (SCANUSE_IN):
           std::cout << "ScanIn0 is an Input scan signal" << std::endl;
	   break;
       case (SCANUSE_OUT):
           std::cout << "ScanIn0 is an Output scan signal" << std::endl;
	   break;
       case (SCANUSE_MCLOCK):
           std::cout << "ScanIn0 is a Master scan clock" << std::endl; 
	   break; 
       case (SCANUSE_SCLOCK): 
           std::cout << "ScanIn0 is a Slave scan clock" << std::endl; 
	   break; 
   } 
   \endcode
   Output: ScanIn0 is an Input scan signal
   */
    virtual CSC::DMD::CSCSignalScanType getScanUse() = 0;
};


#endif /* CSC_SIGNALMAPPERSIGNALINTERFACE_H_HEADER_INCLUDED */



