#ifndef CSCADDRCYCLECONV_H_HEADER_INCLUDED
#define CSCADDRCYCLECONV_H_HEADER_INCLUDED

//**************************************************************
//
//  Revision Information:
//
//  $Revision: 19 $
//  $Date:  08/04/03 2:15p $
//  $Author:    sbaghdas $
//
//**************************************************************
//
//  $Workfile:   CSCAddrCycleConv.h $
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
//  Description:    Address to Cycle and backwards converter interface
//
//--------------------------------------------------------------

#include "CException.h"                      //    CSCException class
#include "CSCBasicTypes.h"
#include <vector>                            //    STL vector class


//##Documentation
//## Address to Cycle and backwards converter interface.
class CSCAddrCycleConv
{
    public:
        virtual ~CSCAddrCycleConv() {}

    //##Documentation
    //## Returns loop context at specified vector memory address.
   virtual bool getLoopContext(const csc::VecMemAddr addr, 
       csc::VecMemAddr& startAddr, csc::VecMemAddr& endAddr, csc::UINT32& level) = 0;

    //##Documentation
    //## Returns vector memory address associated with the cycle count.
    //##ModelId=3FA2A9FD028C
   virtual csc::VecMemAddr getVMemAddr(csc::CycleCount cycleOffs, std::vector<csc::UINT32>& listIteration) const = 0;

    //##Documentation
    //## Returns cycle counts associated with the vector memory address.
    //##ModelId=3FA2A9FD0296
   virtual void getCycleCount(csc::CycleCount startOffs, csc::VecMemAddr vmemOffs, 
       std::vector<csc::CycleCount>& listCycles, const unsigned long listLengthLimit) const = 0;

    //##Documentation
    //## Returns first cycle count associated with the vector memory address.
   virtual bool getFirstCycleCount(csc::CycleCount startOffs, csc::VecMemAddr vmemOffs,
       csc::CycleCount& cycleCount) const = 0;
};

#endif /* CSCADDRCYCLECONV_H_HEADER_INCLUDED */

