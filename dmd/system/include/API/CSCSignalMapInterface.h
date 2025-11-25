#pragma once
#ifndef CSC_SIGNALMAPINTERFACE_H_HEADER_INCLUDED
#define CSC_SIGNALMAPINTERFACE_H_HEADER_INCLUDED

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
//  $Workfile:   CSCSignalMapInterface.h $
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
//  Description:    The CSCSignalMapInterface class defines an abstract interface
//                  to give access to signal map information. 
//                  This interface is a part of the user API.
//
//--------------------------------------------------------------

#include <string>                            //    STL string class
#include <vector>                            //    STL vector class
#include "CSCSignalMapPerSignalInterface.h"  //    CSCSignalMapPerSignalInterface interface class
#include "CSCSignalMapPerResourceInterface.h"//    CSCSignalMapPerResourceInterface interface class
#include "CSCSignalMapPerScanChainInterface.h" //   CSCSignalMapPerScanChainInterface class

/**
 The SignalMap interface class defines the interfaces allowing users to access the signal map information.
 It is a pure abstract interface class which gets exposed and included in the end
 user's test program to enable access to the SignalMap API's.
*/
class CSCSignalMapInterface
{
  public:
      virtual ~CSCSignalMapInterface() {}

    /**
       Returns the list of signals and signal groups defined in the loaded test program.
       \n
       \n Note: If the specified list contains elements before it is passed to the 
       function those elements will be removed before adding the defined signals and signal groups.
       \par Synopsis cscTester->SignalMap()->getSignalNames(std::vector<std::string> & nameList)
       \param[out] nameList: Signal names
       \return void
       \par Example 
       \code
       //  Assumes that Signal1, Signal2 and Group1 are defined in the STIL file(s) and a signal map file.
       std::vector<std::string> nameList; 
       std::vector<std::string>::const_iterator iter;
       cscTester->SignalMap()->getSignalNames(nameList); 
       std::cout << "Signals and Groups: ";
       for(iter = nameList.begin(); iter != nameList.end(); ++iter)
       {
           std::cout << *iter << " ";
       }
       std::cout << std::endl;
       \endcode
        Output: Signals and Groups: Signal1 Signal2 Group1
    */
    virtual void getSignalNames(std::vector<std::string> & nameList) = 0;


    /**
       Returns the number of signals and signal groups defined in the loaded test program.
       The returned value is the sum of the signal count and the signal group count.
       \par Synopsis cscTester->SignalMap()->getSignalCount()
       \return unsigned int -  Number of signals and signal groups
       \par Example 
       \code
       // Assumes that signals Signal1 and Signal2 and group Group1 groups 
       // are defined in the STIL file(s) and the signal map file
       unsigned int ulSignalCount = cscTester->SignalMap()->getSignalCount();
       std::cout << ulSignalCount << " signals and signal groups are defined. " << std::endl;
       \endcode
       Output: 3 signals and signal groups are defined.
    */
   virtual unsigned int getSignalCount() = 0;

    /**
    Returns a list of the elemental signal names (excluding signal groups) defined in the loaded test program for the
    specified signal type(s).
    \n
    \n Note: If the specified list contains elements before it is passed to the 
    function those elements will be removed before adding the defined signals.
    \par Synopsis cscTester->SignalMap()->getElementalSignalNames(const unsigned int signalType, std::vector<std::string> & nameList)
    \param[in] signalType: Types of the signals to retreive. Combinations of the enumerated values can be specified using '|' (OR operation).
    \arg SIGTYPE_IN Input signals
    \arg SIGTYPE_OUT Output signals
    \arg SIGTYPE_INOUT Bidirectional signals
    \arg SIGTYPE_SUPPLY Sypply signals
    \arg SIGTYPE_PSEUDO Pseudo signals
    \arg SIGTYPE_ALL All types of signals
    \param[out] nameList Elemental signal names
    \return void
    \par Example 
    \code
    // Assume that Signal1 = In, Signal2 = Out and Group1 = Signal1, Signal2
    // groups are defined in the STIL file(s) and the signal map file.
    std::vector<std::string> nameList;
    cscTester->SignalMap()->getElementalSignalNames (SIGTYPE_IN | SIGTYPE_OUT, nameList);
    std::vector<std::string>::const_iterator iter;
    std::cout << "In only and Out only Signals: ";
    for(iter = nameList.begin();iter != nameList.end(); ++iter)
    { 
        std::cout << *iter << " ";
    } 
    std::cout << std::endl;
    \endcode
    Output: In only and Out only Signals: Signal1 Signal2
    */
   virtual void getElementalSignalNames(const unsigned int signalType, std::vector<std::string> & nameList) = 0;

    /**
    Returns the number of elemental signals (signal groups not included) defined in a test program. 
    \par Synopsis cscTester->SignalMap()->getElementalSignalCount(const unsigned int signalType)
    \param[in] signalType: Types of the signals to retreive. Combinations of the enumerated values can be specified using '|' (OR operation).
    \arg SIGTYPE_IN Input signals
    \arg SIGTYPE_OUT Output signals
    \arg SIGTYPE_INOUT Bidirectional signals
    \arg SIGTYPE_SUPPLY Sypply signals
    \arg SIGTYPE_PSEUDO Pseudo signals
    \arg SIGTYPE_ALL All types of signals
    \return unsigned int - Number of elemental signals 
    \par Example 
    \code
    // Assume that Signal1=In, Signal2=Out and Group1 = Signal1, Signal2 are defined in the STIL file(s) and the signal map file.
    unsigned int ulSignalCount = cscTester->SignalMap()->getElementalSignalCount(SIGTYPE_IN);
    std::cout << ulSignalCount << " Input signals are defined." << std::endl;
    \endcode
    Output: 1 Input signals are defined.
    */
    virtual unsigned int getElementalSignalCount(const unsigned int signalType) = 0;

    /**
    Returns the maximum possible number of signals that can be in loaded test program using the configuration 
    defined in the resource definition file. It is calculated as a sum of the maximum possible numbers of 
    signals for each instrument specified in the configuration. 
    \par Synopsis cscTester->SignalMap()->getConfigMaxSignalCount()
    \return unsigned int - Maximum number of possible signals in the defined resource file
    \par Example 
    \code
    // Assume that two instruments are defined in the resource definition file: DPIN96 and DPS16.
    // The DPIN96 may have at most 96 signals and the DPS16 may have at most 16
    unsigned int ulMaxSignalCount = cscTester->SignalMap()->getConfigMaxSignalCount();
    std::cout << "Max number of signals in the configuration is: " << ulMaxSignalCount << std::endl;
    \endcode
    Output: Max number possible of signals in the configuration is: 112
    */
   virtual unsigned int getConfigMaxSignalCount() = 0;

    /**
    Returns a list of resource names defined in the resource definition file used by the loaded test program.
    \n 
    \n Note: If the specified list contains elements before it is passed to the 
    function those elements will be removed before adding the defined signals.
    \par Synopsis cscTester->SignalMap()->getResourceNames(std::vector<std::string> & nameList)
    \param[out] nameList: Resource names
    \par Example 
    \code
    //  Assume that DIG01, DIG02 and DPS01 are resources defined in the current job.
    std::vector<std::string> nameList;
    cscTester->SignalMap()->getResourceNames(nameList);
    std::vector<std::string>::const_iterator iter;
    std::cout << "Defined Resources: ";
    for (iter = nameList.begin();iter != nameList.end(); ++iter)
    {
        std::cout << *iter << " ";

    } 
    std::cout << std::endl;
    \endcode
    Output: Defined Resources: DIG01 DIG02 DPS01
    */
   virtual void getResourceNames(std::vector<std::string> & nameList) = 0;

    /**
    Returns the number of resources defined in the resource definition file used by the loaded test program.
    \par Synopsis cscTester->SignalMap()->getResourceCount()
    \return unsigned int -   Number of resources 
    \par Example 
    \code
    //  Assume that DIG01, DIG02 and DPS01 are resources defined in the current job.
    unsigned int ulResourceCount = cscTester->SignalMap()->getResourceCount();
    std::cout << ulResourceCount << " resources are defined." << std::endl;
    \endcode
    Output: 3 resources are defined.
    */
   virtual unsigned int getResourceCount() = 0;

    /**
    Returns the maximum possible number of resources that can be placed into the test system.
    For a tester with 4 chassis and 10 slots in each chassis, the returned value would be 40. 
    \par Synopsis cscTester->SignalMap()->getSystemMaxResourceCount()
    \return unsigned int -   Max number of possible resources in the test system 
    \par Example 
    \code
    //  Assume that the test system is a D-10
    unsigned int ulMaxResCount = cscTester->SignalMap()->getSystemMaxResourceCount();
    std::cout << "System may contain at most " << ulMaxResCount << " resources." << std::endl;
    \endcode
    Output: System may contain at most 10 resources
    \see getConfigMaxSiteCount()
    */
    virtual unsigned int getSystemMaxResourceCount() = 0;

#ifndef DOXYGEN_SHOULD_SKIP_THIS
/** Not public.
*/   
// This API is concealed
   // \par Conceal
   // The function returns Master Board Information such as slot and resource name.
   // \par Synopsis cscTester->SignalMap()->getSystemMasterBoard(unsigned int &slot, std::string &resName)
   // \param[out] slot: Slot number
   // \param[out] resName: Resource name
   // \return void -   N/A 
   // \pre   Default Conditions: N/A 
   // \par Example 
   //  Descrition: This example shows how the function could be used in a test program with the assumption 
   // that the master board resides in slot 7, and the resource name is DIG01.
   // <pre>
   // user_main()
   // {
   //     unsigned int slot;
   //     std::string> resName;
   //     cscTester->SignalMap()->getSystemMasterBoard(slot, resName);
   //     std::cout << "Master board is resource << " << resName.c_str() << " [" << slot << "]" << std::endl;
   // } 
   //  Output: Master board is resource DIG01 [1,7]
   // </pre>
   //
    virtual void getSystemMasterBoard(unsigned int &slot, std::string &resName) = 0;
#endif /* DOXYGEN_SHOULD_SKIP_THIS */
    
    /**
    Returns the number of sites that are defined in the loaded test program's signal map file. 
    \par Synopsis cscTester->SignalMap()->getSiteCount()
    \return unsigned int -   Number of sites 
    */
    virtual unsigned int getSiteCount() = 0;

    /**
    Returns the maximum possible number of sites that can be defined in the current tester configuration.
    \par Synopsis cscTester->SignalMap()->getConfigMaxSiteCount()
    \return unsigned int - Max number of sites for current job
    \par Example 
    \code
    // Assume that only DPIN96 and DPS16 are used in the current job.
    unsigned int ulSiteCount;
    ulSiteCount = cscTester->SignalMap()->getConfigMaxSiteCount();
    std::cout << ulSiteCount << " sites can be used in this job." << std::endl;
    \endcode
    Output: 256 sites can be used in this job.
    \see getSystemMaxResourceCount()
    */
    virtual unsigned int getConfigMaxSiteCount() = 0;

    /**
    Returns the maximum possible number of sites that can be defined regardless of the current tester configuration. 
    \par Synopsis cscTester->SignalMap()->getSystemMaxSiteCount()
    \return unsigned int - Maximium number of sites in a job that uses all supported instruments
    \par Example
    \code
    unsigned int ulSiteCount = cscTester->SignalMap()->getSystemMaxSiteCount();
    std::cout << ulSiteCount << " sites can be used." << std::endl;
    \endcode
    Output: 256 sites can be used.
    */
    virtual unsigned int getSystemMaxSiteCount() = 0;

    /**
    Returns the names of the groups/signals used to define the first vector 
    of the specified pattern. The names returned will be in the same order as they are listed 
    in the STIL source file.
    \n 
    \n Note: If the specified list contains elements before it is passed to the 
    function those elements will be removed before adding the defined signals.
    \par Synopsis cscTester->SignalMap()->getFirstVectorSignalNames(const std::string& patternName, std::vector<std::string>& nameList)
    \param[in] patternName: Pattern name in which to find the first vector signal names
    \param[out] nameList: List of signal/group names used in the first vector
    \return void
    \par Example 
    \code
    // Assume that the first vector of patter "pattern1" is defined as follows:
    // V { IN = 1111 0000; OUT = HHHH LLLL; }
    vector<string> signalNames;
    // Get signal names used in the first vector of pattern pattern1
    cscTester->SignalMap()->getFirstVectorSignalNames("pattern1", signalNames);
    vector<string>::iterator iter;
    std::cout << "First vector in pattern1 uses signal(group): ";
    for (iter = signalNames.begin(); iter != signalNames.end(); ++iter)
    {
        std::cout << *iter << " ";
    }
    std::cout << std::endl;
    \endcode
    Output: First vector in pattern1 uses signal(group): IN OUT
    */
    virtual	void getFirstVectorSignalNames(const std::string& patternName, std::vector<std::string>& nameList) = 0;

    /**
    Returns the names of all the elemental signals that are defined in the specified pattern.
    \n 
    \n Note: If the specified list contains elements before it is passed to the 
    function those elements will be removed before adding the defined signals.
    \par Synopsis cscTester->SignalMap()->getUsedElementalSignalNames(const std::string& patternName, std::vector<std::string>& nameList)
    \param[in] patternName: Pattern name in which to find the defined signal names
    \param[out] nameList: List of elemental signal names used in the pattern
    \return void
    \par Example 
    \code
    // Assume that pattern1 uses SIG00, SIG01 ... SIG07 elemental signals defined as follows:
    // V { Evens = 1111; Odds = LLLL; }
    vector<string> signalNames;
    // Get signal names used in the pattern pattern1
    cscTester->SignalMap()->getUsedElementalSignalNames("pattern1", signalNames);
    vector<string>::iterator iter;
    cout << "pattern1 defines signals: ";
    for (iter = signalNames.begin(); iter != signalNames.end(); ++iter)
    {
        cout << *iter << " ";
    }
    cout << endl;
    \endcode
    Output: pattern1 defines signals: SIG00 SIG02 SIG04 SIG06 SIG01 SIG03 SIG05 SIG07
    */
    virtual	void getUsedElementalSignalNames(const std::string& patternName, std::vector<std::string>& nameList) = 0;

    /**
    Retrieves the per-signal signal map object for a signal or signal group. 
    \par Synopsis cscTester->SignalMap()->Signal(const std::string & name)
    \param[in] name - specified signal name
    \return CSCSignalMapPerSignalInterface* - the pointer of the per signal Signal Map object.
    \par Example
    \code
    CSCSignalMapPerSignalInterface* pSignal = cscTester->SignalMap()->Signal("Signal1");
    unsigned int ulID = pSignal->getID();

    // Or it can be used in combination as follows:
    unsigned int ulID = cscTester->SignalMap()->Signal("Signal1")->getID();
    \endcode
    */
   virtual CSCSignalMapPerSignalInterface* Signal(const std::string & name) = 0;
    
    /**
    Returns an object that provides access to the signal map information for the specified resource.
    \par Synopsis cscTester->SignalMap()->Resource(const std::string & name)
    \param[in] name: Resource name
    \return CSCSignalMapPerResourceInterface* - the pointer of the per signal Signal Map object for the specified resource 
    \par Example 
    \code
    //  Assume there is a DPIN96 resource named DIG01.
    CSCSignalMapPerResourceInterface* pResource = cscTester->SignalMap()->Resource("DIG01");
    std::string sInstrType = pResource->getInstrumentType(); 
    std::cout << "Instrument type name for DIG01 is " << sInstrType << std::endl; 
    \endcode
    Output: Instrument type name for DIG01 is DPIN96
    */
   virtual CSCSignalMapPerResourceInterface* Resource(const std::string & name)= 0;

    /**
    Returns an object that provides access to the signal map information for
    the specified scan chain. 
    \par Synopsis cscTester->SignalMap()->ScanChain(const std::string& name)
    \param[in] name: Scan chain name
    \return CSCSignalMapPerScanChainInterface* - the pointer of the per signal Signal Map object for the specified scan chain
    \par Example 
    \code
    // Assume that ScanChain0 is a scan chain with scan length 5, 
    // The scan-in signal name is ScanIn0, the scan-out signal name is ScanOut0, 
    // the scan master-clock is ScanClock0, the scan inversion is not set (0),
    // and that the scan cells are cell0, cell1, cell2, cell3, cell4.
    CSCSignalMapPerScanChainInterface* pScanChain = cscTester->SignalMap()->ScanChain("ScanChain0");
    std::cout << "Scan length = " << pScanChain->getScanLength() << std::endl;
    std::cout << "Scan-in signal = " << pScanChain->getScanIn()<< std::endl;
    std::cout << "Scan-out signal = " << pScanChain->getScanOut()<< std::endl;
    std::cout << "Scan master-clock = " << pScanChain->getScanMasterClock()<< std::endl;
    std::cout << "Scan inversion = " << pScanChain->getScanInversion()<< std::endl;
    vector<string> cellList;
    pScanChain->getScanCells(cellList);
    vector<string>::iterator iter;
    std::cout << "ScanChain0 contains scan cells: ";
    for (iter = cellList.begin(); iter != cellList.end(); ++iter)
    {
        std::cout << *iter << " ";
    }
    std::cout << std::endl;
    \endcode
    Output:
    \n Scan length = 5
    \n Scan-in signal = ScanIn0
    \n Scan out signal = ScanOut0
    \n Scan master clock = ScanClock0
    \n Scan inversion = 0
    \n ScanChain0 contains cell0 cell1 cell2 cell3 cell4
    */
   virtual CSCSignalMapPerScanChainInterface* ScanChain(const std::string& name) = 0;
};


#endif /* CSC_SIGNALMAPINTERFACE_H_HEADER_INCLUDED */

