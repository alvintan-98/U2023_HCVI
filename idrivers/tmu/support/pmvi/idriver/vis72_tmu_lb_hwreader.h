/*******************************************************************\
* (c) Copyright 2012-2014, LTX-Credence Corporation                *
*   This computer program includes Confidential, Proprietary       *
*   Information and is a trade secret of LTX-Credence.             *
*   LTX-Credence grants you a license to modify, copy, and use the *
*   code for your internal purposes only.  All other use,          *
*   exploitation, disclosure, and/or reproduction is prohibited    *
*   unless authorized in writing by an officer of LTX-Credence.    *
*   All Rights Reserved.                                           *
*   LTX-Credence Corporation provides no warranty and assumes no   *
*   liability for any defects that may be included in this code,   *
*   your use of the code, or the results of your use of this code, *
*   either direct or indirect.  In no event will LTX-Credence be   *
*   liable to you for any loss, claim, or damages arising out of   *
*   or relating in any way to your use of the code.                *
\*******************************************************************/

#pragma once
#include "UnisonDriver.h"

//Forward Declaration
class VIS72_TMU_PR_TIMEOUT_BOOL;

namespace VIS72_TMU_LB
{
class HardwareReader
{
public:
    static bool IsSim();
    static void RegWrite(const utl_IPinML& pins, const UTL::IntS& address, const UTL::IntS& data);
    static void RegWrite(const LTXC::Core::Resource& resources, const UTL::IntS& address, const UTL::IntS& data);
    
    static void ReadDMA(const utl_IPinML& pins, const unsigned int address, std::map<int,unsigned int>& resultmap);
    static void ReadDMA(const LTXC::Core::Resource& resources, unsigned int address, std::map<int,unsigned int>& resultmap);
    
    // DMA read for reading multiple values from DDR
    // assumes the start address from where to read is already set
    static void ReadDMA_Hydrant(
        const utl_IPinML& pins,                         // pin selection
        const unsigned int read_address,                // address to read from
        const unsigned int elements,                    // number of values to read
        std::map<int,LTXC::Cosmos::ArrayOfInt>& map);   // results map
    static void ReadDMA_Hydrant(
        const LTXC::Core::Resource& resources,          // resource selection
        const unsigned int read_address,                // address to read from
        const unsigned int elements,                    // number of values to read
        std::map<int,LTXC::Cosmos::ArrayOfInt>& map);   // results map

    static void ReadCmpStatus(const utl_IPinML& pins, TMUCMPStateM1D& status);
    static void ReadCmpStatus(const utl_IPinML& pins, UTL::TMU_CMP_STATE requiredState, TMResultM1D& result);
    
    static void WaitAndClear(const LTXC::Core::Resource& resources, VIS72_TMU_PR_TIMEOUT_BOOL* PrVis72TmuTimeOutBool);
};
}
