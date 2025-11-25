////////////////////////////////////////////////////////////////////////////////
// Copyright (C) Trillium A Division of LTX 2012
//               ALL RIGHTS RESERVED
//
// Authors: Gary Tellgren
//
// Module:  PDXrefSUT.cpp
//
// Created: Mar 24, 2030
//
// Description:  Software unit test for the xref objects used in the PD_PatternLV object.
//
//
////////////////////////////////////////////////////////////////////////////////

#include <iostream>
#include <unit_test/LtxSutMacros.h>
#include <primitives.h>
#include <TS_PatternSupport.h>

using namespace std;
using namespace TSPatternSupportUtils;

/* The following data structures are used to test the PDXref objects used to store the
   xrefs for PatternCompression and PD2xSourceToTS locations. The following example
   contains data which will be added to both the xrefs.

  a simple pattern example for PD pattern object

  original pattern             compressed PD3x pattern          PD2x Data
 
   0  X                         0  X                              0 H  (orig 1)
   1  H                         1  H                              1 L  (orig 5)
   2  X                         2  X rpt 3                        2 L  (orig 9)
   3  X                         3  L                              3 H  (orig 10)
   4  X                         4  X rpt 9                        4 L  (orig 11)
   5  L                         5  L                              5 L  (orig 14)           
   6  X rpt 3                   6  H                              6 H  (orig 20)
   7  X                         7  L                           
   8  X rpt 5                   8  X rpt 8                           
   9  L                         9  L                            
  10  H                        10  X rpt 5  
  11  L                        11  H                        
  12  X rpt 3                                         
  13  X rpt 5                                              
  14  L                        CompressedXref                   PD2xMap[0] = 1
  15  X                      Orig    Addr    New                PD2xMap[1] = 5
  16  X                      (src)  (comp)   (exp)              PD2xMap[2] = 9
  17  X                        4      2       2                 PD2xMap[3] = `0 
  18  X                        8      4       4                 PD2xMap[4] = 11 
  19  X                       13      8       8                 PD2xMap[5] = 14
  20  H                       19     10      10                 PD2xMap[6] = 20
              




*/


struct XrefContents {
  int origSrcEnd;
  int compressAddr;
  int expAddr;
};

struct XrefContents Pd3xXref[] = {
  { 4,  2, 2 },
  { 8,  4, 4 },
  { 13, 8, 8 },
  { 19, 10, 10 }
};


struct lookupData {
    int  srcAddress;
    bool expanded;
    int  destStart;
    int  destEnd;
};

struct lookupData SrcToCompressed[] = {
    { 0, false, 0, -1 },
    { 1, false, 1, -1 },
    { 2, false, 2, -1 },
    { 3, false, 2, -1 },
    { 4, false, 2, -1 },
    { 5, false, 3, -1 },
    { 6, false, 4, -1 },
    { 7, false, 4, -1 },
    { 8, false, 4, -1 },
    { 9, false, 5, -1 },
    { 10, false, 6, -1 },
    { 11, false, 7, -1 },
    { 12, false, 8, -1 },
    { 13, false, 8, -1 },
    { 14, false, 9, -1 },
    { 15, false, 10, -1 },
    { 16, false, 10, -1 },
    { 17, false, 10, -1 },
    { 18, false, 10, -1 },
    { 19, false, 10, -1 },
    { 20, false, 11, -1 },
};

struct lookupData CompressedToSrc[] = {
    { 0, false,  0, -1},
    { 1, false,  1, -1},
    { 2, true,   2,  4},
    { 3, false,  5, -1},
    { 4, true,   6,  8},
    { 5, false,  9, -1},
    { 6, false,  10, -1},
    { 7, false,  11, -1},
    { 8, true,   12, 13},
    { 9, false,  14, -1},
    { 10, true,  15, 19},
    { 11, false,  20, -1},
};

bool CHECK_INT_VECTOR_EQUAL(IntVector expect, IntVector actual)
{
    bool status = true;

    if (expect.size() != actual.size())
    {
        std::cout << "Expect and Actual IntVectors are not the same size" << std::endl;
        return false;
    }

    for (int ii = 0; ii < expect.size(); ii++)
    {
        if (expect[ii] != actual[ii])
        {
            std::cout << "expect[" << ii << "] = " << expect[ii] << " but actual = " << actual[ii] << std::endl;
            status = false;
        }
    }

    return status;
}
//-----------------------------------------------------------------------------
//
//  TEST: XS_GENERIC_PATTERN_XREF_TEST
//
//  Description:
//
//  Test the operation of the XSGenericPatXref object.
//
//-----------------------------------------------------------------------------

TEST(XS_GENERIC_PATTERN_XREF_TEST)
{
    TSPatternAddrXref xref(true);
    
    cout << "XS_GENERIC_PATTERN_XREF_TEST" << endl;
    
    // fill in the GenericExp xref data
    for (int index = 0; index < EV_DIM(Pd3xXref); index++)  {
        xref.AddEntry(Pd3xXref[index].compressAddr, Pd3xXref[index].origSrcEnd, Pd3xXref[index].expAddr);
    }
    
    
    // test the CompressedData xref Gerneric -> Compressed
    
    for (int gindex = 0; gindex < EV_DIM(SrcToCompressed); gindex++) {
        bool cpm = false;
        bool single_loc = false;
        int dest_start, dest_end = 0;
        single_loc = xref.GetDestAddr(SrcToCompressed[gindex].srcAddress, dest_start, dest_end);
        CHECK(dest_start == SrcToCompressed[gindex].destStart);
        if (SrcToCompressed[gindex].expanded == true) {
            CHECK(dest_end == SrcToCompressed[gindex].destEnd);
            CHECK(single_loc == false);
        }
        else
            CHECK(single_loc == true);
    }
    
    // test the xref convert compressed address to generic location
    for (int eindex = 0; eindex < EV_DIM(CompressedToSrc); eindex++) {
        int origStart = 0;
        int origEnd = 0;
        bool singleLoc = false;
        singleLoc = xref.GetOrigAddr(CompressedToSrc[eindex].srcAddress, origStart, origEnd);
        CHECK(origStart == CompressedToSrc[eindex].destStart);
        if (CompressedToSrc[eindex].expanded == true) {
            CHECK(origEnd == CompressedToSrc[eindex].destEnd);
            CHECK(singleLoc == false);
        }
        else
            CHECK(singleLoc == true);
    }
    
}


//-----------------------------------------------------------------------------
//
//  TEST: TSPatternAddrXref SERIALIZE_DESERIALIZE_TEST
//
//  Description:
//
//  Test Serialization and Deserialization for the XSGenericPatXref object.
//
//-----------------------------------------------------------------------------

TEST(XREF_SERIALIZE_DESERIALIZE_TEST)
{
    cout << "XREF_SERIALIZE_DESERIALIZE_TEST" << endl;

    // fill the TSPatternAddrXref with GenericExp xref data

    TSPatternAddrXref xref(true);

    // fill in the GenericExp xref data
    for (int index = 0; index < EV_DIM(Pd3xXref); index++)  {
        xref.AddEntry(Pd3xXref[index].compressAddr, Pd3xXref[index].origSrcEnd, Pd3xXref[index].expAddr);
    }

    // Test Serialize/DeSerialize

    IntVector patXrefDataSerData;
    xref.Serialize(patXrefDataSerData);
    CHECK_EQUAL(patXrefDataSerData.size(), xref.GetSerializedSize());
    int type = patXrefDataSerData[0];
    CHECK_EQUAL(type, XREF_TYPE_TS_PATTERN_ADDR_XREF);
    int size = patXrefDataSerData[1];
    CHECK_EQUAL(size, xref.GetSerializedSize());

    TSPatternAddrXref patAddrXrefPrime(true);
    CHECK(patAddrXrefPrime.Deserialize(patXrefDataSerData) != 0);

    IntVector patAddrXrefPrimeVector;
    patAddrXrefPrime.Serialize(patAddrXrefPrimeVector);

    CHECK(patXrefDataSerData ==  patAddrXrefPrimeVector);
    CHECK_INT_VECTOR_EQUAL(patXrefDataSerData, patAddrXrefPrimeVector);
}


SIMPLE_RUN_ALL();


