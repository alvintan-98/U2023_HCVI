#ifndef __CSCPM_PATTERNMEMORYPERSIGNALINTERFACE_H__
#define __CSCPM_PATTERNMEMORYPERSIGNALINTERFACE_H__

//****************************************************************************
//
//   Revision Information:
//
//   $Revision: 3 $
//   $Date: 3/06/03 9:21p $
//   $Author: Sbaghdas $
//
//****************************************************************************
//
//   $Workfile: CSCPatternMemoryPerSignalInterface.h $
//
//-----------------------------------------------------------------------------
//
//   Copyright(c) Credence Systems Inc., 2001
//
//   Version:       1.0
//
//   Date:          Aug, 20, 2003
//
//   Author:        Suren Baghdasaryan
//
//   Description:   CSCPatternMemoryPerSignalInterface class defines the user API that enables
//                  the PatternMemory portion to access per-signal data.
//
//-----------------------------------------------------------------------------
//
//   Change log:
//
//   Date     Rev ID.      Author  Description
//   -------- ----------   ------  --------------------------------------------
//	 04/06/2004		1.1		Suren Baghdasaryan		Created
//
//=============================================================================

//##ModelId=407467F1015C
#include <string>
#include <vector>

/**
This class documents the contract between the user and the system to
access per-signal pattern memory information.
*/
class CSCPatternMemoryPerSignalInterface
{
public:
    virtual ~CSCPatternMemoryPerSignalInterface() {}

    //##ModelId=40929AA900F4
    /**
    Returns the cross-reference name, chain name, and cell number at the specified cycle count relative to the specified starting vector memory address.
    \par Synopsis cscTester->PatternMemory()->Signal()->getEDAFeedback(const unsigned long long startVmemAddress, 
    <b>const unsigned long long cycleCount, std::string& xrefName, std::string& chainName, unsigned int& cell)</b>
    \param[in] startVmemAddress: burst start vector memory address
    \param[in] cycleCount: Cycle count offset relative to the burst start vector memory address
    \param[out] xrefName: Cross-reference name
    \param[out] chainName: Scan chain name
    \param[out] cell: Cell offset
    \return void
    \par Example
    \code
    // Description: Assumes that signal "Sig0" is a scan signal for scan chain "chain1", the cross-reference corresponding 
    // to the scan is "tag1", and the first scan vector corresponds to cycle count 10, with the burst starting
    // at vector memory address 0.

    // obtain object pointer for signal "Sig0"
    CSCPatternMemoryPerSignalInterface* pSignal = cscTester->PatternMemory()->Signal("Sig0");
    // output the cross-reference name, scan chain name and scan
    // cell offset for cycle count 14. Since the start of scan is 
    // assumed to be cycle count 10, the cell offset will be 4.
    string xrefName, chain;
    unsigned int cell;
    pSignal->getEDAFeedback(0, 14, xrefName, chain, cell);
    cout <<  "EDA feedback information is :" << xrefName << ", " chain << ", cell = " << cell << endl;
    \endcode
    Output : EDA feedback information is : tag1, chain1, cell = 4
    */
    virtual void getEDAFeedback(const unsigned long long startVmemAddress, 
        const unsigned long long cycleCount, std::string& xrefName,
        std::string& chainName, unsigned int& cell) const = 0;

#ifndef DOXYGEN_SHOULD_SKIP_THIS
    virtual void dumpDataBySite( const unsigned int siteNum, const unsigned int startAddress,
                  const unsigned int size, std::string fileName ) = 0;
#endif /* DOXYGEN_SHOULD_SKIP_THIS */

};
                                          
#endif  //  __CSCPM_PATTERNMEMORYPERSIGNALINTERFACE_H__


