#pragma once
/*************************************************************************\
* (c) Copyright 2013-2013, LTX-Credence Corporation
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in
*   writing by LTX-Credence, you have no license to use or exploit this
*   program, and all use, disclosure, and/or reproduction is prohibited
*   unless authorized in writing by an officer of LTX-Credence.
*   All Rights Reserved.
\*************************************************************************/

//////////////////////////////////////////////////////////////////////////
//
// Module: DcvUtils.h
//
// Purpose: Utility functions for use by DCV diags.
//
// History:
//          04/22/2013 Ming Fu.  Created
//          06/13/2013 Sam Kirk w/ Lew Mullen
//                     Added RegWriteVector() and tagged delays to RegWrite()
//
//////////////////////////////////////////////////////////////////////////

#include <map>                                                  // for std::map

class utl_IPinML;
namespace UTL {
    class UnsignedS1D;
};

// isSim() has been removed.
// Replace it with:
//   LTXC::Core::TesterBusIf().isSimMode();
// or:
//   hwc.isSimMode();

//------------------------------------------------------------------------
// Print debug info
//------------------------------------------------------------------------
#define DCV_DEBUG(verbose, x, y)                                \
do {                                                            \
	if (verbose) {                                              	\
		std::cout << left << setw(30) << (x) << ": " << (y) << std::endl; 		\
	}                                                           	\
} while(false)

#define DCV_INFO(verbose, x)                                    \
do {                                                            \
	if (verbose) {                                              	\
		std::cout << (x) << std::endl;                              \
	}                                                           	\
} while(false)

// Space where to store register read results from the HW;
typedef std::map <int, unsigned> RdDataMap; // pin, status

//*************************************************************************
// DCV Utility class:
//*************************************************************************
class DcvUtils
{
  public:
	// Read one register for multiple pins in multiple segments, using DMA
	// The rdArray will be adjusted to be the same length as iPins.
    static void DmaRead (const utl_IPinML& iPins, int addr, UTL::UnsignedS1D &rdData);
    static void DmaRead (const utl_IPinML& iPins, int addr, RdDataMap &rdData,
                  int verbose);
    static void RegRead (const utl_IPinML& iPins, int addr, RdDataMap &rdData,
                  int verbose);
    static void RegRead (const utl_IPinML& iPins, int addr, UTL::UnsignedS1D &value,
                  int verbose);
                  
    // RegWrite - Use CPU to writes via broadcasting a single value
    //   to all instances of the register in the PinML.
    //   No error is returned.
    static void RegWrite(const utl_IPinML& iPins, int addr, unsigned int wrData,
        bool verbose, unsigned int segDelayUsecs = 0);

    // RegWriteVector(): Use CPU to write a value in the given array
    //  to the corresponding instance of the register in the PinML.
    //  If the size of the pinML is not the same as the value array an error is returned.
    static bool RegWriteVector(const utl_IPinML iPins, unsigned int regAddr, UTL::UnsignedS1D &values,
        unsigned int segDelayUsecs = 0);

    /*
    After the invocation of any number of instances of RegWrite() and RegWriteVector() caller must perform:
        // Get hdw context from the thread.
        Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
        // Wait for all segments to complete before return.
        hwc.usDelay().wait();
    to assure that completion of the delays at the FPGA or board device has taken place.

    WARNING!  This must be done even if the tagged delay value is zero (the default)
    in order to factor out chaotic delay in bus traffic up to the interface
    between the CPI and the FPGA or board device.

    An alternative to hwc.usDelay().wait():
        hwc.usDelay().isDone()  // True if the tagged timeout occurred
    Also useful:
        hwc.usDelay() = 0; // Clear remaining timeout.

    See comments in DcvUtils.cpp for further discussion.
    */

    virtual ~DcvUtils();
	// No need for an instance since all methods are static.
	// Best to call the methods directly as DcvUtils::RegRead().
	// but a NULL pointer works fine as ptr->RegRead()
    static DcvUtils *getInstance() { return 0; };

  protected:
    // Disallow any objects of this type (no copies, and no constructor)
    // The singleton instance is also NULL;
    DcvUtils() {};
    DcvUtils(const DcvUtils&);
    DcvUtils & operator=(const DcvUtils&);
};
