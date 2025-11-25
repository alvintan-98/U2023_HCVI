// ****************************** Unison ***************************************
// UODXrefTest.cpp
// Unit test code for GenericUODPatXref objects for backward tracaebility from 
// segment lookup tester address to source address.
// ****************************** Unison ***************************************

#include <TIPattern.hxx>
#include <PatternLV.hxx>
#include <PatternLV_Support.hxx>

#include <unit_test/LtxSutMacros.h>
#include <Unison.h>		// global definitions 
#include <BaseObjSupport.h>
#include <ArrSupport.h>


struct subr_xref_contents {
  int Addrs;
  int RecurseType;
  int NumVecs;
  int NewEnd;
  int OrigBegin;
  int OrigEnd;
  int NestedLevel;
};

struct main_xref_contents {
  int Addrs;
  int RecurseType;
  int NumVecs;
  int NewEnd;
  int TableIndex;
};

/*  Flat Pattern
 Source Addr
 0      vector
 1      vector
 2      vector MatchVector RPT 
 3      vector
 4      vector 
 5      vector MatchVector RPT
 6      vector
 7      vector
 8      vector MatchVector RPT 
 9      vector
 10     vector
 11     vector
 12     vector STOP
*/
   // MainXref
struct main_xref_contents main_0_xref [] = {
   { 2, 3, 4, 5, 0 } ,      // 3 = MatchRecurse
   { 5, 3, 4, 11, 0 } ,     // 3 = MatchRecurse
   { 8, 3, 4, 17, 0 } ,     // 3 = MatchRecurse
   { 12, 2, 13, 21, 0 } };  // 2 = MainRecurse

int main_0_xref_size = 4;

int flat_addr_lookup[] = { 0, 1, 2, 2, 2, 2, 3, 4, 5, 5, 5, 5, 6, 7, 8, 8, 8, 8, 9, 10, 11, 12}; 

int dest_begin_flat_addr_lookup[] = { 0, 1, 2, 6, 7,  8, 12, 13, 14, 18, 19, 20, 21}; 
int dest_end_flat_addr_lookup[] =   { 0, 1, 5, 6, 7, 11, 12, 13, 17, 18, 19, 20, 21}; 

int match_flat_vecs = 21;  // 
int match_flat_source_vecs = 13;  // 


/*  Basic Subr
 Source Addr
 0 - 1  vector
 2      vector LoopA 2
 3 - 8  vector
 9      vector LoopX 2
 10     vector
 11     call Subr 1
 12-17  vector
 18     vector LoopZ 2
 19     vector
 20     vector EndLoopZ
 21     call Subr 2
 22     vector EndLoopX
 23     vector
 24     vector EndLoopA
 25     vector
 26     call Subr 1
 27     STOP
Subr 1
 28-31  vector 
 32     vector End Subr 1
Subr 2
 33-39  vector 
 40     vector End Subr 1

Example of data storage in arrays:
   // SubrXref   
struct subr_xref_contents subr_1_xref [] = {
   {SourceAddr, RecurseType, NumVecs, NewEnd, SubrOrigBegin, SubrOrigEnd, TableIndex }
   { 11, 0, 5, 15, 28, 32, 0 },
   { 21, 0, 8, 32, 33, 40, 0 },
   { 26, 0, 5, 41, 28, 32, 0 } };

   int subr_1_xref_size = 3;

   // MainXref
struct main_xref_contents main_1_xref [] = {
   {SourceAddr, RecurseType, NumVecs, NewEnd, TableIndex }
   {11,  0, 5, 15, 0  },
   {21,  0, 8, 32, 1  },
   {26,  0, 5, 41, 2  },
   {27,  2, 43,42, 0  } };

Looping through all sourceAddr from 0 to 27 yields the destination Addr
seen at the index basic_addr_loopup[sourceAddr].
int basic_addr_lookup[] = { 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 
     28, 29, 30, 31, 32, 
     12, 13, 14, 15, 16, 17, 18, 19, 20, 
     33, 34, 35, 36, 37, 38, 39, 40,
     22, 23, 24, 25, 28, 29, 30, 31, 32, 27 };
*/

   // SubrXref
struct subr_xref_contents subr_1_xref [] = {
   { 11, 0, 5, 15, 28, 32, 0 },
   { 21, 0, 8, 32, 33, 40, 0 },
   { 26, 0, 5, 41, 28, 32, 0 } };

   int subr_1_xref_size = 3;

   // MainXref
struct main_xref_contents main_1_xref [] = {
   {11,  0, 5, 15, 0  },
   {21,  0, 8, 32, 1  },
   {26,  0, 5, 41, 2  },
   {27,  2, 43,42, 0  } };

   int main_1_xref_size = 4;

   int basic_flat_vecs = 43;  // 

int basic_addr_lookup[] = { 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 
     28, 29, 30, 31, 32, 
     12, 13, 14, 15, 16, 17, 18, 19, 20, 
     33, 34, 35, 36, 37, 38, 39, 40,
     22, 23, 24, 25, 28, 29, 30, 31, 32, 27 };


/*  Level1 Subr
 Source Addr
 0 - 3  vector
 4      call Subr 2
 5-6    vector 
 7      call Subr 1
 8-9    vector
 10     STOP
Subr 3
 11-13  vector 
 14     vector End Subr 3
Subr 1
 15-17  vector 
 18     call Subr 3
 19-21  vector 
 22     call Subr 4
 23-24  vector 
 25     vector End Subr 1
Subr 2
 26-31  vector 
 32     vector End Subr 2
Subr 4
 33-34  vector 
 35     vector End Subr 4
*/

   // SubrXref
struct subr_xref_contents subr_2_xref [] = {
   {  4, 0,  7, 10, 26, 32, 0 },
   { 18, 0,  4, 19, 11, 14, 1 },
   { 22, 0,  3, 25, 33, 35, 1 },
   {  7, 0, 16, 28, 15, 25, 0 } };

   int subr_2_xref_size = 4;

   // MainXref
struct main_xref_contents main_2_xref [] = {
   { 4,  0,  7, 10, 0  },
   { 7,  0, 16, 28, 3  },
   { 10, 2, 32,  31, 0  } };

   int main_2_xref_size = 3;

   int level1_flat_vecs = 32;  // 

   int level1_addr_lookup [] = { 0, 1, 2, 3, 
       26, 27, 28, 29, 30, 31, 32,
       5, 6, 
       15, 16, 17,
       11, 12, 13, 14, 
       19, 20, 21, 
       33, 34, 35, 
       23, 24, 25,
        8,  9, 10 };
   

/*  Multi-Cross Referenced Subrs
 Source Addr
 0 - 3  vector
 4      call Subr 2
 5-6    vector 
 7      call Subr 1
 8-9    vector
 10     STOP
Subr 3
 11-13  vector 
 14     vector End Subr 3
Subr 1
 15-17  vector 
 18     call Subr 3
 19-21  vector 
 22     call Subr 2
 23-24  vector 
 25     vector End Subr 1
Subr 2
 26-28  vector 
 29     call Subr 4
 30-31  vector 
 32     vector End Subr 2
Subr 4
 33-34  vector 
 35     vector End Subr 4
*/

   // SubrXref
struct subr_xref_contents subr_3_xref [] = {
   { 29, 0,  3,  9, 33, 35, 1 },
   {  4, 0,  9, 12, 26, 32, 0 },
   { 18, 0,  4, 21, 11, 14, 1 },
   { 29, 0,  3, 30, 33, 35, 2 },
   { 22, 0,  9, 33, 26, 32, 1 },
   {  7, 0, 22, 36, 15, 25, 0 } };

   int subr_3_xref_size = 6;

   // MainXref
struct main_xref_contents main_3_xref [] = {
   { 4,  0, 9,  12, 1  },
   { 7,  0, 22, 36, 5  },
   { 10, 2, 40, 39, 0  } };

   int main_3_xref_size = 3;
   int multi_cross_ref_flat_vecs = 40;

   int multi_cross_ref_addr_lookup [] = { 0, 1, 2, 3, 
        26, 27, 28, 
        33, 34, 35,     
        30, 31, 32, 
         5, 6, 
        15, 16, 17,
        11, 12, 13, 14, 
        19, 20, 21, 
        26, 27, 28,
        33, 34, 35, 
        30, 31, 32, 
        23, 24, 25, 
         8,  9, 10  };     



/*  Reverse Nested Subr
 Source Addr
 0 - 1  vector
 2      LoopA 2     
 3-5    vector 
 6      LoopB 2
 7-10   vector
 11     call Subr2
 12     end LoopB
 13     end LoopA
 14     vector
 15     call Subr1
 16-17  vector
 18     STOP
Subr 2
 19-20  vector 
 21     call Subr1
 22     vector
 23     LoopD 2
 24     vector
 25     endLoopD  
 26     vector
 27     vector End Subr 2
Subr 1
 28-30  vector 
 31     LoopC 3
 32-35  vector 
 36     end LoopC 
 37-39  vector 
 40     vector End Subr 1
*/

   // SubrXref
struct subr_xref_contents subr_4_xref [] = {
   { 21, 0, 13, 25, 28, 40, 1 },
   { 11, 0, 21, 31, 19, 27, 0 },
   { 15, 0, 13, 47, 28, 40, 0 } };

   int subr_4_xref_size = 3;

   // MainXref
struct main_xref_contents main_4_xref [] = {
   { 11, 0, 21, 31, 1  },
   { 15, 0, 13, 47, 2  },
   { 18, 2, 51, 50, 0  } };

   int main_4_xref_size = 3;

   int reverse_flat_vecs = 51;  // 

   int reverse_nested_addr_lookup [] = { 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10,
       19, 20, 28, 29, 30, 31, 32, 33, 34, 35, 36, 37, 38, 39, 40,
       22, 23, 24, 25, 26, 27, 
       12, 13, 14, 
       28, 29, 30, 31, 32, 33, 34, 35, 36, 37, 38, 39, 40, 
       16, 17, 18 };
   
/*  Imbedded Subrs
 Source Addr
 0-3    vector
 4      start Subr2
 5-6    vector 
 7      endsubr2
 8-10   vector
 11     call Subr2
 12     vector
 13     start Subr1
 14     vector
 15     start Subr3
 16     vector
 17     endsubr3
 18     vector
 19     endsubr1
 20-22  vector
 23     call Subr1
 24-26  vector
 27     call Subr3
 28-29  vector
 30     call Subr3
 31-33  vector
 34     call Subr2
 35     vector
 36     STOP
*/

   // SubrXref
struct subr_xref_contents subr_8_xref [] = {
   {  4, 0,  4, 14,  4,  7, 0 },
   { 13, 0,  7, 32, 13, 19, 0 },
   { 15, 0,  3, 38, 15, 17, 0 },
   { 15, 0,  3, 43, 15, 17, 0 },
   {  4, 0,  7, 50,  4,  7, 0 } };

   int subr_8_xref_size = 5;

   // MainXref
struct main_xref_contents main_8_xref [] = {
   { 11, 0,  4, 14, 0  },
   { 23, 0,  7, 32, 1  },
   { 27, 0,  3, 38, 2  },
   { 30, 0,  3, 43, 3  },
   { 34, 0,  4, 50, 4  },
   { 36, 2, 37, 52, 0  } };

   int main_8_xref_size = 6;
   int imbedded_ref_flat_vecs = 37;

   // result for conversion from destination back to source
   int imbedded_ref_addr_lookup [] = { 0, 1, 2, 3, 
        4, 5, 6, 7, 8, 9, 10, 
        4, 5, 6, 7, 
        12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22,  
        13, 14, 15, 16, 17, 18, 19, 
        24, 25, 26, 
        15, 16, 17, 
        28, 29, 
        15, 16, 17, 
        31, 32, 33, 
        4, 5, 6, 7, 
        35, 36 };

   // beginning dest addr for conversion from source to destination
   int imbedded_dest_begin_addr_lookup [] = { 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 
        11, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 
        26, 33, 34, 35, 36, 39, 40, 41, 44, 45, 46, 47, 51, 52 };

   // end dest addr for conversion from source to destination
   int imbedded_dest_end_addr_lookup [] =   { 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 
        14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25,
        32, 33, 34, 35, 38, 39, 40, 43, 44, 45, 46, 50, 51, 52 };


//============================================================================
// Computes the source address given a loop through the destination addresses.
//============================================================================
TEST(TestUODXrefFlat)
{
  GenericUODPatXref xref(1);

  // fill in the MainXref data
  for (int index = 0; index < main_0_xref_size; index++)
    xref.AddMainEntry(main_0_xref[index].Addrs, main_0_xref[index].RecurseType, main_0_xref[index].NumVecs, main_0_xref[index].NewEnd, main_0_xref[index].TableIndex);

  //fprintf(stdout, "\nMain Xref with MatchVector:\n");
  // test the return value for GetOrigAddr
  for (int gindex = 0; gindex < match_flat_vecs;  gindex++)
    {
      int source_addr = 0;
      xref.GetOrigAddr(gindex, source_addr);
      CHECK(source_addr == flat_addr_lookup[gindex]);
      //fprintf(stdout, "DestAddr = %d, SourceAddr = %d\n", gindex, source_addr);
    }

}

//============================================================================
// Computes the source address given a loop through the destination addresses.
//============================================================================
TEST(TestUODXrefBasic)
{
  GenericUODPatXref xref(1);

  // fill in the MainXref data
  for (int index = 0; index < main_1_xref_size; index++)
    xref.AddMainEntry(main_1_xref[index].Addrs, main_1_xref[index].RecurseType, main_1_xref[index].NumVecs, main_1_xref[index].NewEnd,
        main_1_xref[index].TableIndex);

  // fill in the SubrXref data
  int table_index = 0;
  for (int xindex = 0; xindex < subr_1_xref_size; xindex++)
    xref.AddSubrEntry(subr_1_xref[xindex].Addrs, subr_1_xref[xindex].RecurseType, subr_1_xref[xindex].NumVecs, subr_1_xref[xindex].NewEnd, subr_1_xref[xindex].OrigBegin, subr_1_xref[xindex].OrigEnd, subr_1_xref[xindex].NestedLevel, table_index);


  //fprintf(stdout, "\nBasic Subr Xref:\n");
  // test the return value for GetOrigAddr
  for (int gindex = 0; gindex < basic_flat_vecs;  gindex++)
    {
      int source_addr = 0;
      xref.GetOrigAddr(gindex, source_addr);
      CHECK(source_addr == basic_addr_lookup[gindex]);
      //fprintf(stdout, "DestAddr = %d, SourceAddr = %d\n", gindex, source_addr);
    }

}

//============================================================================
// Computes the source address given a loop through the destination addresses.
//============================================================================
TEST(TestUODXrefLevel1)
{
  GenericUODPatXref xref(1);

  // fill in the MainXref data
  for (int index = 0; index < main_2_xref_size; index++)
    xref.AddMainEntry(main_2_xref[index].Addrs, main_2_xref[index].RecurseType, main_2_xref[index].NumVecs, main_2_xref[index].NewEnd,
        main_2_xref[index].TableIndex);

  // fill in the SubrXref data
  int table_index = 0;
  for (int xindex = 0; xindex < subr_2_xref_size; xindex++)
    xref.AddSubrEntry(subr_2_xref[xindex].Addrs, subr_2_xref[xindex].RecurseType, subr_2_xref[xindex].NumVecs, subr_2_xref[xindex].NewEnd, subr_2_xref[xindex].OrigBegin, subr_2_xref[xindex].OrigEnd, subr_2_xref[xindex].NestedLevel, table_index );


  //fprintf(stdout, "\nLevel1 Subr Xref:\n");
  // test the return value for GetOrigAddr
  for (int gindex = 0; gindex < level1_flat_vecs;  gindex++)
    {
      int source_addr = 0;
      xref.GetOrigAddr(gindex, source_addr);
      CHECK(source_addr == level1_addr_lookup[gindex]);
      //fprintf(stdout, "DestAddr = %d, SourceAddr = %d\n", gindex, source_addr);
    }

}

//============================================================================
// Computes the source address given a loop through the destination addresses.
//============================================================================
TEST(TestUODXrefMultiCrossRef)
{
  GenericUODPatXref xref(1);

  // fill in the MainXref data
  for (int index = 0; index < main_3_xref_size; index++)
    xref.AddMainEntry(main_3_xref[index].Addrs, main_3_xref[index].RecurseType, main_3_xref[index].NumVecs, main_3_xref[index].NewEnd, main_3_xref[index].TableIndex);

  // fill in the SubrXref data
  int table_index = 0;
  for (int xindex = 0; xindex < subr_3_xref_size; xindex++)
    xref.AddSubrEntry(subr_3_xref[xindex].Addrs, subr_3_xref[xindex].RecurseType, subr_3_xref[xindex].NumVecs, subr_3_xref[xindex].NewEnd, subr_3_xref[xindex].OrigBegin, subr_3_xref[xindex].OrigEnd, subr_3_xref[xindex].NestedLevel, table_index ); 

  //fprintf(stdout, "\nMulti CrossRef Subr:\n");
  // test the return value for GetOrigAddr
  for (int gindex = 0; gindex < multi_cross_ref_flat_vecs;  gindex++)
    {
      int source_addr = 0;
      xref.GetOrigAddr(gindex, source_addr);
      CHECK(source_addr == multi_cross_ref_addr_lookup[gindex]);
      //fprintf(stdout, "DestAddr = %d, SourceAddr = %d\n", gindex, source_addr);
    }
}

//============================================================================
// Computes the source address given a loop through the destination addresses.
//============================================================================
TEST(TestUODXrefReverseNested)
{
  GenericUODPatXref xref(1);

  // fill in the MainXref data
  for (int index = 0; index < main_4_xref_size; index++)
    xref.AddMainEntry(main_4_xref[index].Addrs, main_4_xref[index].RecurseType, main_4_xref[index].NumVecs, main_4_xref[index].NewEnd, main_4_xref[index].TableIndex);

  // fill in the SubrXref data
  int table_index = 0;
  for (int xindex = 0; xindex < subr_4_xref_size; xindex++)
    xref.AddSubrEntry(subr_4_xref[xindex].Addrs, subr_4_xref[xindex].RecurseType, subr_4_xref[xindex].NumVecs, subr_4_xref[xindex].NewEnd, subr_4_xref[xindex].OrigBegin, subr_4_xref[xindex].OrigEnd, subr_4_xref[xindex].NestedLevel, table_index ); 

  //fprintf(stdout, "\nReverse Nested Subr:\n");
  // test the return value for GetOrigAddr
  for (int gindex = 0; gindex < reverse_flat_vecs;  gindex++)
    {
      int source_addr = 0;
      xref.GetOrigAddr(gindex, source_addr);
      CHECK(source_addr == reverse_nested_addr_lookup[gindex]);
      //fprintf(stdout, "DestAddr = %d, SourceAddr = %d\n", gindex, source_addr);
    }

}
//============================================================================
// Computes the source address given a loop through the destination addresses.
// These subroutines are imbedded in the source code like Envision supports.
//============================================================================
TEST(TestUODXrefImbedded)
{
  GenericUODPatXref xref(1);

  // fill in the MainXref data
  for (int index = 0; index < main_8_xref_size; index++)
    xref.AddMainEntry(main_8_xref[index].Addrs, main_8_xref[index].RecurseType, main_8_xref[index].NumVecs, main_8_xref[index].NewEnd, main_8_xref[index].TableIndex);

  // fill in the SubrXref data
  int table_index = 0;
  for (int xindex = 0; xindex < subr_8_xref_size; xindex++)
    xref.AddSubrEntry(subr_8_xref[xindex].Addrs, subr_8_xref[xindex].RecurseType, subr_8_xref[xindex].NumVecs, subr_8_xref[xindex].NewEnd, subr_8_xref[xindex].OrigBegin, subr_8_xref[xindex].OrigEnd, subr_8_xref[xindex].NestedLevel, table_index ); 

  //fprintf(stdout, "\nImbedded Subr:\n");
  // test the return value for GetOrigAddr
  for (int gindex = 0; gindex < imbedded_ref_flat_vecs;  gindex++)
    {
      int source_addr = 0;
      xref.GetOrigAddr(gindex, source_addr);
      CHECK(source_addr == imbedded_ref_addr_lookup[gindex]);
      //fprintf(stdout, "DestAddr = %d, SourceAddr = %d\n", gindex, source_addr);
    }
}


//============================================================================
// Computes the destination address given a loop through the source addresses.
// These subroutines are imbedded in the source code like Envision supports.
//============================================================================
TEST(TestUODXrefImbeddedDest)
{
  GenericUODPatXref xref(1);

  // fill in the MainXref data
  for (int index = 0; index < main_8_xref_size; index++)
    xref.AddMainEntry(main_8_xref[index].Addrs, main_8_xref[index].RecurseType, main_8_xref[index].NumVecs, main_8_xref[index].NewEnd, main_8_xref[index].TableIndex);

  // fill in the SubrXref data
  int table_index = 0;
  for (int xindex = 0; xindex < subr_8_xref_size; xindex++)
    xref.AddSubrEntry(subr_8_xref[xindex].Addrs, subr_8_xref[xindex].RecurseType, subr_8_xref[xindex].NumVecs, subr_8_xref[xindex].NewEnd, subr_8_xref[xindex].OrigBegin, subr_8_xref[xindex].OrigEnd, subr_8_xref[xindex].NestedLevel, table_index ); 

  //fprintf(stdout, "\nImbedded Subr:\n");
  // test the return value for GetDestAddr
  for (int gindex = 0; gindex < imbedded_ref_flat_vecs;  gindex++)
    {
      int dest_begin_addr = 0;
      int dest_end_addr = 0;
      xref.GetDestAddr(gindex, dest_begin_addr, dest_end_addr);
      CHECK(dest_begin_addr == imbedded_dest_begin_addr_lookup[gindex]);
      CHECK(dest_end_addr  == imbedded_dest_end_addr_lookup[gindex]);
      //fprintf(stdout, "SourceAddr = %d, DestBeginAddr = %d, DestEndAddr = %d\n", gindex, dest_begin_addr, dest_end_addr);
    }
}

//============================================================================
// Computes the destination address given a loop through the source addresses.
//============================================================================
TEST(TestUODXrefMatch)
{
  GenericUODPatXref xref(1);

  // fill in the MainXref data
  for (int index = 0; index < main_0_xref_size; index++)
    xref.AddMainEntry(main_0_xref[index].Addrs, main_0_xref[index].RecurseType, main_0_xref[index].NumVecs, main_0_xref[index].NewEnd, main_0_xref[index].TableIndex);

  //fprintf(stdout, "\nMain Xref with MatchVector:\n");
  // test the return value for GetDestAddr
  for (int gindex = 0; gindex < match_flat_source_vecs;  gindex++)
    {
      int dest_begin_addr = 0;
      int dest_end_addr = 0;
      xref.GetDestAddr(gindex, dest_begin_addr, dest_end_addr);
      CHECK(dest_begin_addr == dest_begin_flat_addr_lookup[gindex]);
      CHECK(dest_end_addr  == dest_end_flat_addr_lookup[gindex]);
      //fprintf(stdout, "SourceAddr = %d, DestBeginAddr = %d, DestEndAddr = %d\n", gindex, dest_begin_addr, dest_end_addr);
    }

}

SIMPLE_RUN_ALL();

