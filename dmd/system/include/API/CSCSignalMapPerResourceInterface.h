#pragma once
#ifndef CSC_SIGNALMAPPERRESOURCEINTERFACE_H_HEADER_INCLUDED
#define CSC_SIGNALMAPPERRESOURCEINTERFACE_H_HEADER_INCLUDED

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
//  $Workfile:   CSCSignalMapPerResourceInterface.h $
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
//  Description:    CSCSignalMapPerResourceInterface class defines an abstract 
//                  interface that enables the user to get signal map information for a particular resource.
//                  This interface is a part of user API.
//
//--------------------------------------------------------------

#include <vector>                            //    STL vector class
#include <string>                            //    STL string class

//##ModelId=3F0C5BD80316
/**
 Description:
 \n CSCSignalMapPerResourceInterface is the abstract class with which the user can 
 access the Per Resource Signal Map information represented in the test program.
 This class documents the contract between the user and the system for
 signal map information for a specific resource.
*/
class CSCSignalMapPerResourceInterface
{
  public:
      virtual ~CSCSignalMapPerResourceInterface() {}

    //##ModelId=3F0C5BDD0057
    /**
    Returns the instrument type name of the specified resource. 
    \par Synopsis cscTester->SignalMap()->Resource()->getInstrumentType()
    \return std::string - Instrument type name 
    \par Example 
    \code
    std::string sInstrType = cscTester->SignalMap()->Resource("DIG01")->getInstrumentType();
    std::cout << "Instrument type for DIG01 is " << sInstrType << std::endl;
    \endcode
    Output: Instrument type for DIG01 is DPIN96
    */
    virtual std::string getInstrumentType() = 0;

    //##ModelId=3F0C5BDD0063
    /**
    Returns the slot number where the specified resource is installed.
    \par Synopsis cscTester->SignalMap()->Resource()->getSlotNumber()
    \return unsigned int -   Slot number 
    \par Example 
    \code
    // Assume that resource DIG01 which is located in slot 5.
    unsigned int ulSlot = cscTester->SignalMap()->Resource("DIG01")->getSlotNumber();
    std::cout << "Resource DIG01 is installed in slot " << ulSlot << std::endl;
    \endcode
    Output: Resource DIG01 is installed in slot 5
    */
    virtual unsigned int getSlotNumber() = 0;

    //##ModelId=3F0C5BDD006C
    /**
    Returns a list of the signal and signal group names associated with a given resource, site, and channel. 
    \n
    \n Note: If the specified list contains elements, before it is passed to the function those elements will be removed. 
    \par Synopsis cscTester->SignalMap()->Resource()->getSignalNames(unsigned int siteNum, unsigned int channelNum, std::vector<std::string>& nameList)
    \param[in] siteNum: Site number of interest
    \param[in] channelNum: Channel number of interest
    \param[out] nameList: Signal names associated with the specified resource, site and channel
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
    cscTester->SignalMap()->Resource("DIG01")->getSignalNames(0, 0, nameList);
    std::vector<std::string>::const_iterator iter;
    std::cout << "Channel 0/Site 0/Resource DIG01 associated with signals:  ";
    for(iter = nameList.begin();iter != nameList.end(); ++iter)
    {
        std::cout *iter << " "; 
    } 
    std::cout *iter << std::endl; 
    \endcode
    //  Output: Channel 0/Site 0/Resource DIG01 associated with signals: Signal1 Group1
    */
    virtual void getSignalNames(unsigned int siteNum, 
        unsigned int channelNum, std::vector<std::string>& nameList) = 0;
};


#endif /* CSC_SIGNALMAPPERRESOURCEINTERFACE_H_HEADER_INCLUDED */


