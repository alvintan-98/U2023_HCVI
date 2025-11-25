////////////////////////////////////////////////////////////////////////////////
// Copyright (C) Trillium A Division of LTX 2012
//               ALL RIGHTS RESERVED
//
// Authors: Gary Tellgren & Jim Mosley
//
// Module:  DMDPatternLVSupportSUT.cpp
//
// Created: Nov 20, 2012
//
// Description:  Software unit test for the Dpin96 instrument specific cross reference objects.
//
//
////////////////////////////////////////////////////////////////////////////////

#include <iostream>
#include <unit_test/LtxSutMacros.h>
#include <primitives.h>
#include <DMD_Translator.h>

using namespace std;
using namespace TSPatternSupportUtils;

struct Main_xref_contents {
  int Addrs;
  int RecurseType;
  int NumVecs;
  int NewEnd;
  int TableIndex;
};

struct Lookup_data {
  int  start;
  int  end;
};

/* The following data structures are used to test the DMDGenericPatXref for
   MATCH_VECTORS

                       
Source      ------>          ExpSource

0   S00                      0  S00
1   S01                      1  S01
2   S02                      2  S02
3   S03 <MATCH_VECTOR RPT>   3  S03 <MATCH_VECTOR RPT 1>
4   S04                      4  S03 <MATCH_VECTOR RPT 2>
5   S05 <MATCH_VECTOR RPT>   5  S03 <MATCH_VECTOR RPT 3>
6   S06                      6  S03 <MATCH_VECTOR RPT 4>
7   S07 <MATCH_VECTOR RPT>   7  S04
8   S08                      8  S05 <MATCH_VECTOR RPT 1>
9   S09 <MATCH_VECTOR RPT>   9  S05 <MATCH_VECTOR RPT 2>
10  S10                     10  S05 <MATCH_VECTOR RPT 3>
11  S11 <MATCH_VECTOR RPT>  11  S05 <MATCH_VECTOR RPT 4>
12  S12                     12  S06
13  S13                     13  S07 <MATCH_VECTOR RPT 1>
14  S14                     14  S07 <MATCH_VECTOR RPT 2>
15  S15 <MATCH_VECTOR RPT>  15  S07 <MATCH_VECTOR RPT 3>
16  S16 STOP                16  S07 <MATCH_VECTOR RPT 4>
                            17  S08
                            18  S09 <MATCH_VECTOR RPT 1>
                            19  S09 <MATCH_VECTOR RPT 2>
                            20  S09 <MATCH_VECTOR RPT 3>
                            21  S09 <MATCH_VECTOR RPT 4>
                            22  S10
                            23  S11 <MATCH_VECTOR RPT 1>
                            24  S11 <MATCH_VECTOR RPT 2>
                            25  S11 <MATCH_VECTOR RPT 3>
                            26  S11 <MATCH_VECTOR RPT 4>
                            27  S12
                            28  S13
                            29  S14
                            30  S15 <MATCH_VECTOR RPT 1>
                            31  S15 <MATCH_VECTOR RPT 2>
                            32  S15 <MATCH_VECTOR RPT 3>
                            33  S15 <MATCH_VECTOR RPT 4>
                            34  S16 <STOP>
                                                                                                                                   .
             
   MainXref

  Addr  RecurseType  NumVecs  NewEnd  TableIndex

*   3   MATCH        4         6      0
*   5   MATCH        4        11      0
*   7   MATCH        4        16      0
*   9   MATCH        4        21      0
*  11   MATCH        4        26      0
*  15   MATCH        4        33      0
*  16   MAIN         35       34      0

*/


//   Addrs  RecurseType  NumVecs  NewEnd TableIndex
Main_xref_contents match_main_vector_xref [] = {
  {  3, Match_Recurse,  4,   6, 0 },   // 3 - 6
  {  5, Match_Recurse,  4,  11, 0 },   // 8 - 11
  {  7, Match_Recurse,  4,  16, 0 },   // 13 - 16
  {  9, Match_Recurse,  4,  21, 0 },   // 18 - 21
  { 11, Match_Recurse,  4,  26, 0 },   // 23 - 26
  { 15, Match_Recurse,  4,  33, 0 },   // 30 - 33
  { 16, Main_Recurse,  35,  34, 0 }    // 0 - 34
};

int match_expanded_to_source_lookup[] = {
  0, 1, 2,         // 0 - 2 MAIN
  3, 3, 3, 3,      // 3 - 6 MATCH
  4,               // 7 MAIN
  5, 5, 5, 5,      // 8 - 11 MATch
  6,               // 12 MAIN
  7, 7, 7, 7,      // 13 - 16 MATCH
  8,               // 17 MAIN
  9, 9, 9, 9,      // 18 - 21 MATCH
  10,              // 22 MAIN
  11, 11, 11, 11,  // 23 - 26 MATCH
  12, 13, 14,      // 27 - 29 MAIN
  15, 15, 15, 15,  // 30 - 33 MATCH
  16               // 34  MAIN
};

int source_to_match_expanded_lookup[] = {
  0, 1, 2,         // S0 -S2  -> D0-D2
  3,               // S3 - D3- D6 MATCH      
  7,               // S04 - 7 DEST 
  8,               // S05 -> D8-D11 MATCH 
  12,              // S06 -> D12
  13,              // S07 -> D13-D16 MATCH
  17,              // S8 -> D17
  18,              // S9 -> D18-D21 MATCH
  22,              // S10 - D22
  23,              // S11 -> D23-D26 MATCH
  27,              // S12 -> D27
  28,              // S13 -> D28
  29,              // S14 -> D29
  30,              // S15 -> D30-D33
  34               // S16 -> D34
};



/* The following data structures are used to test the DMDGenericPatXref for
   LOOP instructions

Source      ------>          ExpSource

0   S00                      0  S00
1   S01                      1  S01
2   S02                      2  S02
3   S03 <LOOP A 4>           3  S03 <LOOP A 4>
4   S04                      4  S04
5   S05   <LOOP B 5>         5  S05   <LOOP B 5>
6   S06                      6  S06
7   S07     <LOOP X 3>       7  S07     <LOOP X 3 i1>
8   S08                      8  S08
9   S09       <LOOP Y 2>     9  S09       <LOOP Y 2 i1>
10  S10                     10  S10
11  S11       <ENDLOOP Y>   11  S11       <ENDLOOP Y i1>
12  S12                     12  S09       <LOOP Y 2 i2>
13  S13     <ENDLOOP X>     13  S10
14  S14                     14  S11       <ENDLOOP Y i2>
15  S15   <ENDLOOP B>       15  S12
16  S16                     16  S13     <END LOOP X i1>
17  S17 <ENDLOOP A>         17  S07     <LOOP X 3 i2>
18  S18                     18  S08
19  S19 STOP                19  S09       <LOOP Y 2 i3>
                            20  S10
                            21  S11       <ENDLOOP Y i3>
                            22  S09       <LOOP Y 2 i4>
                            23  S10
                            24  S11       <ENDLOOP Y i4>
                            25  S12
                            26  S13     <END LOOP X i2>
                            27  S07     <LOOP X 3 i3>
                            28  S08
                            29  S09       <LOOP Y 2 i5>
                            30  S10
                            31  S11       <ENDLOOP Y i5>
                            32  S09       <LOOP Y 2 i2>
                            33  S10
                            34  S11       <ENDLOOP Y i2>
                            35  S12
                            36  S13     <ENDLOOP X i3>
                            37  S14
                            38  S15   <ENDLOOP B>
                            39  S16
                            40  S17 <ENDLOOP A>
                            41  S18
                            42  S19 <STOP>
                                                                                                                                   .

   MainXref

  Addr  RecurseType  NumVecs  NewEnd   TableIndex

*   7   LOOP          2         8      0
*   9   LOOP          3        11      0
*   9   LOOP          3        14      0
*  12   LOOP          2        16      0
*   7   LOOP          2        18      0
*   9   LOOP          3        21      0
*   9   LOOP          3        24      0
*  12   LOOP          2        26      0
*   7   LOOP          2        28      0
*   9   LOOP          3        31      0
*   9   LOOP          3        34      0
*  12   LOOP          2        36      0
*  19   MAIN         43        42      0


*/


//   Addrs  RecurseType  NumVecs  NewEnd TableIndex
Main_xref_contents loop_main_vector_xref [] = {
  {  7, Loop_Recurse,   2,   8, 0 },
  {  9, Loop_Recurse,   3,  11, 0 },
  {  9, Loop_Recurse,   3,  14, 0 },
  { 12, Loop_Recurse,   2,  16, 0 },
  {  7, Loop_Recurse,   2,  18, 0 },
  {  9, Loop_Recurse,   3,  21, 0 },
  {  9, Loop_Recurse,   3,  24, 0 },
  { 12, Loop_Recurse,   2,  26, 0 },
  {  7, Loop_Recurse,   2,  28, 0 },
  {  9, Loop_Recurse,   3,  31, 0 },
  {  9, Loop_Recurse,   3,  34, 0 },
  { 12, Loop_Recurse,   2,  36, 0 },
  { 19, Main_Recurse,  43,  42, 0 }
};



int loop_expanded_to_source_lookup[] = {
   0,  1,  2,  3,  4,  5,  6,  //  0 -  6 MAIN
   7,  8,                      //  7 -  8 LOOP X, i0
   9, 10, 11,                  //  9 - 11 LOOP Y, i0
   9, 10, 11,                  // 12 - 14 LOOP Y, i1
  12, 13,                      // 15 - 16 LOOP X, i0
   7,  8,                      // 17 - 18 LOOP X  i1
   9, 10, 11,                  // 19 - 21 LOOP Y, i2
   9, 10, 11,                  // 22 - 24 LOOP Y, i3
  12, 13,                      // 25 - 26 LOOP X, i1
   7,  8,                      // 27 - 28 LOOP X, i2
   9, 10, 11,                  // 29 - 34 LOOP Y, i4
   9, 10, 11,                  // 29 - 34 LOOP Y, i5
  12, 13,                      // 35 - 36 LOOP X, i2
  14, 15, 16, 17, 18, 19       // 37 - 42 MAIN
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
//  TEST: DMD_XREF_MATCH_TEST
//
//  Description:
//
//  Test the operation of the DMDGenericPatXref object on a pattern with match
//  vector instructions.
//
//-----------------------------------------------------------------------------

TEST(DMD_XREF_MATCH_TEST)
{
  DMDGenericPatXref genericXref;
  Main_xref_contents* xrefEntry = 0;

  cout << "DMD_XREF_MATCH_TEST" << endl;

  // fill in the DMDGenericPatXref data

  for (int index = 0; index < EV_DIM(match_main_vector_xref); index++)
  {
      xrefEntry = &match_main_vector_xref[index];
      genericXref.AddMainEntry(xrefEntry->Addrs, xrefEntry->RecurseType, xrefEntry->NumVecs, xrefEntry->NewEnd, xrefEntry->TableIndex);
  }

  // Get source vectors given the address in the expanded pattern

  for (int expAddr = 0; expAddr < EV_DIM(match_expanded_to_source_lookup);  expAddr++)
  {
      int srcAddr = -1;
      genericXref.GetOrigAddr(expAddr, srcAddr);
      // Given an expanded vector address, ensure that the source vector address matched the expected value.
      CHECK_EQUAL(match_expanded_to_source_lookup[expAddr], srcAddr);
  }


  // Get Dest vectors given the soruce vector.
  for (int srcAddr = 0; srcAddr < EV_DIM(source_to_match_expanded_lookup);  srcAddr++) {
      int dest_begin_addr, dest_end_addr;
      genericXref.GetDestAddr (srcAddr, dest_begin_addr, dest_end_addr);
      CHECK_EQUAL(source_to_match_expanded_lookup[srcAddr], dest_begin_addr);
  }

}

//-----------------------------------------------------------------------------
//
//  TEST: DMD_XREF_LOOP_TEST
//
//  Description:
//
//  Test the operation of the XSGenericPatXref object on a pattern with loop
//  instructions.
//
//-----------------------------------------------------------------------------

TEST(DMD_XREF_LOOP_TEST)
{
  DMDGenericPatXref genericXref;
  Main_xref_contents* xrefEntry = 0;

  cout << "DMD_XREF_LOOP_TEST" << endl;

  // fill in the DMDGenericPatXref data

  for (int index = 0; index < EV_DIM(loop_main_vector_xref); index++)
  {
      xrefEntry = &loop_main_vector_xref[index];
      genericXref.AddMainEntry(xrefEntry->Addrs, xrefEntry->RecurseType, xrefEntry->NumVecs, xrefEntry->NewEnd, xrefEntry->TableIndex);
  }

  // Get source vectors given the address in the expanded pattern

  for (int expAddr = 0; expAddr < EV_DIM(loop_expanded_to_source_lookup);  expAddr++)
  {
      int srcAddr = -1;
      genericXref.GetOrigAddr(expAddr, srcAddr);
      // Given an expanded vector address, ensure that the source vector address matched the expected value.
      CHECK_EQUAL(loop_expanded_to_source_lookup[expAddr], srcAddr);
  }
}


//-----------------------------------------------------------------------------
//
//  TEST: DMD_XREF_MATCH_SERIALIZE_DESERIALIZE_TEST
//
//  Description:
//
//  Test Serialization and Deserialization for a MATCH VECTOR example.
//
//-----------------------------------------------------------------------------

TEST(DMD_XREF_MATCH_SERIALIZE_DESERIALIZE_TEST)
{
    cout << "DMD_XREF_MATCH_SERIALIZE_DESERIALIZE_TEST" << endl;

    // Fill the TSPatternAddrXref for MATCH

    TSPatternAddrXref matchPatAddrXref(true);
    Main_xref_contents* xrefEntry;

    for (int exp_index = 0; exp_index < EV_DIM(match_main_vector_xref); exp_index++)
    {
        xrefEntry = &match_main_vector_xref[exp_index];
        matchPatAddrXref.AddEntry(xrefEntry->Addrs, 0, xrefEntry->NewEnd);
    }

    // Test TSPatternAddrXref object for MATCH

    IntVector matchPatAddrXrefVector;
    matchPatAddrXref.Serialize(matchPatAddrXrefVector);
    CHECK_EQUAL(matchPatAddrXrefVector.size(), matchPatAddrXref.GetSerializedSize());
    int type = matchPatAddrXrefVector[0];
    CHECK_EQUAL(type, XREF_TYPE_TS_PATTERN_ADDR_XREF);
    int size = matchPatAddrXrefVector[1];
    CHECK_EQUAL(size, matchPatAddrXref.GetSerializedSize());

    TSPatternAddrXref matchPatAddrXrefPrime(true);
    CHECK(matchPatAddrXrefPrime.Deserialize(matchPatAddrXrefVector) != 0);

    IntVector matchPatAddrXrefPrimeVector;
    matchPatAddrXrefPrime.Serialize(matchPatAddrXrefPrimeVector);

    CHECK(matchPatAddrXrefVector == matchPatAddrXrefPrimeVector);
    CHECK_INT_VECTOR_EQUAL(matchPatAddrXrefVector, matchPatAddrXrefPrimeVector);


    // Fill the DMDMainAddrXref for MATCH

    DMDMainAddrXref matchMainAddrXref;

    for (int exp_index = 0; exp_index < EV_DIM(match_main_vector_xref); exp_index++)
    {
        xrefEntry = &match_main_vector_xref[exp_index];
        matchMainAddrXref.AddMainEntry(xrefEntry->Addrs, xrefEntry->RecurseType, xrefEntry->NumVecs, xrefEntry->NewEnd, xrefEntry->TableIndex);
    }

    // Test DMDMainAddrXref object for MATCH

    IntVector matchMainAddrXrefVector;
    matchMainAddrXref.Serialize(matchMainAddrXrefVector);
    CHECK_EQUAL(matchMainAddrXrefVector.size(), matchMainAddrXref.GetSerializedSize());
    type = matchMainAddrXrefVector[0];
    CHECK_EQUAL(type, XREF_TYPE_DMD_MAIN_ADDR_XREF);
    size = matchMainAddrXrefVector[1];
    CHECK_EQUAL(size, matchMainAddrXref.GetSerializedSize());

    DMDMainAddrXref matchMainAddrXrefPrime;
    CHECK(matchMainAddrXrefPrime.Deserialize(matchMainAddrXrefVector) != 0);

    IntVector matchMainAddrXrefPrimeVector;
    matchMainAddrXrefPrime.Serialize(matchMainAddrXrefPrimeVector);

    CHECK(matchMainAddrXrefVector == matchMainAddrXrefPrimeVector);
    CHECK_INT_VECTOR_EQUAL(matchMainAddrXrefVector, matchMainAddrXrefPrimeVector);


    // Fill the DMDGenericPatXref object for MATCH

    DMDGenericPatXref matchGenericXref;

    for (int exp_index = 0; exp_index < EV_DIM(match_main_vector_xref); exp_index++)
    {
        xrefEntry = &match_main_vector_xref[exp_index];
        matchGenericXref.AddMainEntry(xrefEntry->Addrs, xrefEntry->RecurseType, xrefEntry->NumVecs, xrefEntry->NewEnd, xrefEntry->TableIndex);
    }

    // Test DMDGenericPatXref object for MATCH.

    IntVector matchGenericXrefVector;
    matchGenericXref.Serialize(matchGenericXrefVector);
    CHECK_EQUAL(matchGenericXrefVector.size(), matchGenericXref.GetSerializedSize());
    type = matchGenericXrefVector[0];
    CHECK_EQUAL(XREF_TYPE_DMD_GENERIC_PAT_XREF, type);
    size = matchGenericXrefVector[1];
    CHECK_EQUAL(size, matchGenericXref.GetSerializedSize());

    DMDGenericPatXref matchGenericXrefPrime;
    CHECK(matchGenericXrefPrime.Deserialize(matchGenericXrefVector) != 0);

    IntVector matchGenericXrefPrimeVector;
    matchGenericXrefPrime.Serialize(matchGenericXrefPrimeVector);

    CHECK(matchGenericXrefVector == matchGenericXrefPrimeVector);
    CHECK_INT_VECTOR_EQUAL(matchGenericXrefVector, matchGenericXrefPrimeVector);
}

//-----------------------------------------------------------------------------
//
//  TEST: DMD_XREF_LOOP_SERIALIZE_DESERIALIZE_TEST
//
//  Description:
//
//  Test Serialization and Deserialization for a LOOP example.
//
//-----------------------------------------------------------------------------

TEST(DMD_XREF_LOOP_SERIALIZE_DESERIALIZE_TEST)
{
    cout << "DMD_XREF_LOOP_SERIALIZE_DESERIALIZE_TEST" << endl;

    // Fill the TSPatternAddrXref for LOOP

    TSPatternAddrXref loopPatAddrXref;
    Main_xref_contents* xrefEntry;

    for (int exp_index = 0; exp_index < EV_DIM(loop_main_vector_xref); exp_index++)
    {
        xrefEntry = &loop_main_vector_xref[exp_index];
        loopPatAddrXref.AddEntry(xrefEntry->Addrs, 0, xrefEntry->NewEnd);
    }

    // Test TSPatternAddrXref object for LOOP

    IntVector loopPatAddrXrefVector;
    loopPatAddrXref.Serialize(loopPatAddrXrefVector);
    CHECK_EQUAL(loopPatAddrXrefVector.size(), loopPatAddrXref.GetSerializedSize());
    int type = loopPatAddrXrefVector[0];
    CHECK_EQUAL(type, XREF_TYPE_TS_PATTERN_ADDR_XREF);
    int size = loopPatAddrXrefVector[1];
    CHECK_EQUAL(size, loopPatAddrXref.GetSerializedSize());

    TSPatternAddrXref loopPatAddrXrefPrime;
    CHECK(loopPatAddrXrefPrime.Deserialize(loopPatAddrXrefVector) != 0);

    IntVector loopPatAddrXrefPrimeVector;
    loopPatAddrXrefPrime.Serialize(loopPatAddrXrefPrimeVector);

    CHECK(loopPatAddrXrefVector == loopPatAddrXrefPrimeVector);
    CHECK_INT_VECTOR_EQUAL(loopPatAddrXrefVector, loopPatAddrXrefPrimeVector);


    // Fill the DMDMainAddrXref for LOOP

    DMDMainAddrXref loopMainAddrXref;

    for (int exp_index = 0; exp_index < EV_DIM(loop_main_vector_xref); exp_index++)
    {
        xrefEntry = &loop_main_vector_xref[exp_index];
        loopMainAddrXref.AddMainEntry(xrefEntry->Addrs, xrefEntry->RecurseType, xrefEntry->NumVecs, xrefEntry->NewEnd, xrefEntry->TableIndex);
    }

    // Test DMDMainAddrXref object for LOOP

    IntVector loopMainAddrXrefVector;
    loopMainAddrXref.Serialize(loopMainAddrXrefVector);
    CHECK_EQUAL(loopMainAddrXrefVector.size(), loopMainAddrXref.GetSerializedSize());
    type = loopMainAddrXrefVector[0];
    CHECK_EQUAL(type, XREF_TYPE_DMD_MAIN_ADDR_XREF);
    size = loopMainAddrXrefVector[1];
    CHECK_EQUAL(size, loopMainAddrXref.GetSerializedSize());

    DMDMainAddrXref loopMainAddrXrefPrime;
    CHECK(loopMainAddrXrefPrime.Deserialize(loopMainAddrXrefVector) != 0);

    IntVector loopMainAddrXrefPrimeVector;
    loopMainAddrXrefPrime.Serialize(loopMainAddrXrefPrimeVector);

    CHECK(loopMainAddrXrefVector == loopMainAddrXrefPrimeVector);
    CHECK_INT_VECTOR_EQUAL(loopMainAddrXrefVector, loopMainAddrXrefPrimeVector);


    // Fill the DMDGenericPatXref object for LOOP

    DMDGenericPatXref loopGenericXref;

    for (int exp_index = 0; exp_index < EV_DIM(loop_main_vector_xref); exp_index++)
    {
        xrefEntry = &loop_main_vector_xref[exp_index];
        loopGenericXref.AddMainEntry(xrefEntry->Addrs, xrefEntry->RecurseType, xrefEntry->NumVecs, xrefEntry->NewEnd, xrefEntry->TableIndex);
    }

    // Test DMDGenericPatXref object for LOOP.

    IntVector loopGenericXrefVector;
    loopGenericXref.Serialize(loopGenericXrefVector);
    CHECK_EQUAL(loopGenericXrefVector.size(), loopGenericXref.GetSerializedSize());
    type = loopGenericXrefVector[0];
    CHECK_EQUAL(XREF_TYPE_DMD_GENERIC_PAT_XREF, type);
    size = loopGenericXrefVector[1];
    CHECK_EQUAL(size, loopGenericXref.GetSerializedSize());

    DMDGenericPatXref loopGenericXrefPrime;
    CHECK(loopGenericXrefPrime.Deserialize(loopGenericXrefVector) != 0);

    IntVector loopGenericXrefPrimeVector;
    loopGenericXrefPrime.Serialize(loopGenericXrefPrimeVector);

    CHECK(loopGenericXrefVector == loopGenericXrefPrimeVector);
    CHECK_INT_VECTOR_EQUAL(loopGenericXrefVector, loopGenericXrefPrimeVector);
}


SIMPLE_RUN_ALL();


