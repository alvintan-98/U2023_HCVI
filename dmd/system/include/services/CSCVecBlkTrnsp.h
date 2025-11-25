#if defined (_MSC_VER) && (_MSC_VER >= 1000)
#pragma once
#endif
#ifndef CSC_PT_VECTOR_INCLUDE_H
#define CSC_PT_VECTOR_INCLUDE_H

                                                             
#include <vector>
#include "CSCBasicTypes.h"
#include <fstream> // For printf, scanf definitions, many files are dependent on

// This is abstract base class for vector memory class.
//##ModelId=3F7A081500C0
class CSCVecBlkTrnsp {

public:
    virtual ~CSCVecBlkTrnsp() {}

       

   // ------------------------------------------------------------------
   // NAME
   //      loadVector
   // 
   // SYNOPSIS
   //     virtual void loadVector(csc::UINT32 startAddr,
   //                   std::vector<csc:UINT64>   
   //                   &dataVec, int vecType )
   //                   throw (CSCException);
   //      
   // 
   // RETURN VALUE
   //     void
   // 
   // ARGUMENTS
   //     IN csc::UINT32 startAddr                          //starting address
   //     IN std::vector<csc::UINT64>  &dataVec   //vector input data
   //     IN int  vector Type
   //         
   // 
   // 
   // DESCRIPTIONS:
   //     This method loads the 64 bits data into hardware memory by caller
   // given address and memory type
   // -------------------------------------------------------------------
   //##ModelId=3F7A081703AE
    virtual void loadVector(csc::UINT32 startaddr, std::vector<csc::UINT64>& dataVec,
                            int vecType) = 0;

   // ------------------------------------------------------------------
   // NAME
   //      readVector
   // 
   // SYNOPSIS
   //     virtual void readVector(csc::UINT32 startAddr, csc::UINT32 depth,
   //                              std::vector<csc::UINT64>  &dataVec,
   //                              int vecType )
   //                               throw (CSCException);     
   // 
   // RETURN VALUE
   //     void
   // 
   // ARGUMENTS:
   // 
   //     IN     csc::UINT32 startAddr                         //start address
   //     IN     csc::UINT32 depth                             //depth of data
   //     OUT std::vector<csc::UINT64>  &dataVec //data vector 
   //     IN     int vecType   
   //     
   // 
   // 
   // DESCRIPTIONS:
   //      This method reads vector memroy by caller given startAddr, depth and
   // memory type.
   // 
   // 
   // 
   // -------------------------------------------------------------------
   //##ModelId=3F7A081703BE
    virtual void readVector(csc::UINT32 startAddr, csc::UINT32 depth,
                            std::vector<csc::UINT64> &dataVec, int vecType ) = 0;
    

private:



};



#endif
