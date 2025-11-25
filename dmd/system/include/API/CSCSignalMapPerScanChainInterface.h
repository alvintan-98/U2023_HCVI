#ifndef CSC_SIGNALMAPPERSCANCHAININTERFACE_H_HEADER_INCLUDED
#define CSC_SIGNALMAPPERSCANCHAININTERFACE_H_HEADER_INCLUDED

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
//  $Workfile:   CSCSignalMapPerScanChainInterface.h $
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
//  Description:    CSCSignalMapPerScanChainInterface class defines the interface that 
//                  enables the user to get signal map information for a particular scan chain.
//
//--------------------------------------------------------------

#include <vector>                            //    STL vector class
#include <string>                            //    STL string class

/**
 Description:
 \n CSCSignalMapPerScanChainInterface is the abstract class with which the user can 
 access the Per Scan Chain Signal Map information represented in the test program.
 This class documents the contract between the user and the system for
 signal map information for a specific scan chain.
*/
class CSCSignalMapPerScanChainInterface
{
  public:
      virtual ~CSCSignalMapPerScanChainInterface() {}

    /**
    Returns length of a scan chain.
    \par Synopsis cscTester->SignalMap()->ScanChain()->getScanLength()
    \return unsigned int - Scan length
    \par Example 
    \code
    // Assume the following: Chain0 is a scan chain with scan length 5. 
    // The scan-in signal name is ScanIn0.
    // The scan-out signal name is ScanOut0. 
    // The scan master-clock is ScanClock0.
    // The scan slave-clock is ScanClock1.
    // The scan inversion is not set (0).
    // The scan cells are cell0, cell1, cell2
    // Get scan chain object
    CSCSignalMapPerScanChainInterface* pScanChain = cscTester->SignalMap()->ScanChain("ScanChain0");
    std::cout << "Scan length = " << pScanChain->getScanLength() << std::endl;
    std::cout << "Scan in signal = " << pScanChain->getScanIn()<< std::endl;
    std::cout << "Scan out signal = " << pScanChain->getScanOut()<< std::endl;
    std::cout << "Scan master clock = " << pScanChain->getScanMasterClock()<< std::endl;
    std::cout << "Scan slave clock = " << pScanChain->getScanSlaveClock()<< std::endl;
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
    \n Scan in signal = ScanIn0
    \n Scan out signal = ScanOut0
    \n Scan master clock = ScanClock0
    \n Scan slave clock = ScanClock1
    \n Scan inversion = 0
    \n ScanChain0 contains scan cells: cell0 cell1 cell2
    */
   virtual unsigned int getScanLength() = 0;

    /**
    Returns the ScanIn signal name.
    \par Synopsis cscTester->SignalMap()->ScanChain()->getScanIn()
    \return std::string - ScanIn signal name
    \see Detailed example in getScanLength()
    */
   virtual std::string getScanIn() = 0;

    /**
    Returns the ScanOut signal name.
    \par Synopsis cscTester->SignalMap()->ScanChain()->getScanOut()
    \return std::string - ScanOut signal name
    \see Detailed example in getScanLength()
    */
    virtual std::string getScanOut() = 0;

    /**
    Returns the ScanMasterClock signal name.
    \par Synopsis cscTester->SignalMap()->ScanChain()->getScanMasterClock()
    \return std::string - ScanMasterClock signal name
    \see Detailed example in getScanLength()
    */
    virtual std::string getScanMasterClock() = 0;

    /**
    Returns the ScanSlaveClock signal name.
    \par Synopsis cscTester->SignalMap()->ScanChain()->getScanSlaveClock()
    \return std::string - ScanSlaveClock signal name
    \see Detailed example in getScanLength()
    */
    virtual std::string getScanSlaveClock() = 0;

    /**
    Returns the scan inversion value.
    \par Synopsis cscTester->SignalMap()->ScanChain()->getScanInversion()
    \return unsigned int -  Scan inversion value
    \arg 0 - Scan inversion is not set
    \arg 1 - Scan inversion is set 
    \see Detailed example in getScanLength()
    */
    virtual unsigned int getScanInversion() = 0;

    /**
    Returns a list of the scan cell names.
    \par Synopsis cscTester->SignalMap()->ScanChain()->getScanCells(std::vector<std::string>& cellList)
    \param[out] cellList: List of the scan chain cell names
    \return void
    \see Detailed example in getScanLength()
    */
    virtual void getScanCells(std::vector<std::string>& cellList) = 0;
};


#endif /* CSC_SIGNALMAPPERSCANCHAININTERFACE_H_HEADER_INCLUDED */

