////////////////////////////////////////////////////////////////////////////////
// Copyright (C) Trillium A Division of LTX 2012
//               ALL RIGHTS RESERVED
//
// Authors: Gary Tellgren & Jim Mosley
//
// Module:  XSPatternLVSupportSUT.cpp
//
// Created: Nov 6, 2012
//
// Description:  Software unit test for the X-Series instrument specific cross reference objects.
//
//
////////////////////////////////////////////////////////////////////////////////

#include <iostream>
#include <unit_test/LtxSutMacros.h>
#include <primitives.h>
#include <xs/XS_PatternLVSupport.h>

using namespace std;
using namespace TSPatternSupportUtils;

/* The following data structures are used to test the GenericToCpmDpm Xref for
   the following pattern example:

       ExpSource  ---------->  CPM                          DPM               

        0  S00                  0 S00  LDA dpm0             dpm0 0 S02             
        1  S00 rpt 29           1 S00  rpt 29                    1 S03 rpt 100000  
        2  S01 rpt 44           2 S01  rpt 44                    2 S04 rpt 100     
        3  S02                  3 DDD  rpt 101502, sdp           3 S05 rpt 400     
        4  S03 rpt 100000       4 S08  LC1 100                   4 S06             
        5  S04 rpt 100          5 S09  rpt 25, sdp               5 S07 rpt 1000    
        6  S05 rpt 400          6 S10  COND                      6 S09 rpt 25      
        7  S06                  $loop                       dpm1 7 S12 rpt 20      
        8  S07 rpt 1000         7 S11  LDA dpm1                  8 S13 rpt 50      
        9  S08 LC1 100          8 S11  rpt 99                    9 S14             
       10  S09 rpt 25           9 DDD  rpt 102571, sdp          10 S15 rpt 100000  
       11  S10 COND            10 S18  endl loop                11 S16 rpt 2000    
       $loop                   11 DDD  rpt 103500, sdp          12 S17 rpt 500     
       12  S11                                                  13 S19 rpt 100000  
       13  S11 rpt 99                                           14 S20 rpt 2000    
       14  S12 rpt 20                                           15 S21 rpt 500     
       15  S13 rpt 50                                           16 S22 rpt 500     
       16  S14                                                  17 S23 rpt 500     
       17  S15 rpt 100000                                                                 .
       18  S16 rpt 2000             SourceToCpmDpmXref                                                      .
       19  S17 rpt 500                                                                  
       20  S18 endl1 loop           (Addr) (Orig) (New)                                                                     
       21  S19 rpt 100000           Source  Dpm    Cpm                                                      
       22  S20 rpt 2000           *    3     0      3                                                       
       23  S21 rpt 500            *   10     6      5                                                       
       24  S22 rpt 500            *   14     7      9                                                       
       25  S23 rpt 500            *   21    13     11                                                       

*/


struct generic_xref_contents {
  int generic_addr;
  int dpm_addr;
  int cpm_addr;
};

struct generic_xref_contents generic_xref[] = {
  { 3,  0, 3 },
  { 10, 6, 5 },
  { 14, 7, 9 },
  { 21, 13, 11 }
};


struct generic_to_dest {
  bool cpm_address;
  int  address;
};

struct generic_to_dest generic_to_dest_lookup[] = {
/* 0  */   { true, 0 },
/* 1  */   { true, 1 },
/* 2  */   { true, 2 },
/* 3  */   { false, 0 },
/* 4  */   { false, 1 },
/* 5  */   { false, 2 },
/* 6  */   { false, 3 },
/* 7  */   { false, 4 },
/* 8  */   { false, 5 },
/* 9  */   { true, 4 },
/* 10 */   { false, 6 },
/* 11 */   { true, 6 },
/* 12 */   { true, 7 },
/* 13 */   { true, 8 },
/* 14 */   { false, 7 },
/* 15 */   { false, 8 },
/* 16 */   { false, 9 },
/* 17 */   { false, 10},
/* 18 */   { false, 11},
/* 19 */   { false, 12},
/* 20 */   { true, 10 },
/* 21 */   { false, 13},
/* 22 */   { false, 14},
/* 23 */   { false, 15},
/* 24 */   { false, 16},
/* 25 */   { false, 17}
};

struct full_lookup_data {
  bool cpm_address;
  int  start;
  int  end;
};

struct full_lookup_data dpm_to_generic[] = {
/* 0  */   { false, 3, 3 },
/* 1  */   { false, 4, 4 },
/* 2  */   { false, 5, 5 },
/* 3  */   { false, 6, 6 },
/* 4  */   { false, 7, 7 },
/* 5  */   { false, 8, 8 },
/* 6  */   { false, 10, 10 },
/* 7  */   { false, 14, 14 },
/* 8  */   { false, 15, 15 },
/* 9  */   { false, 16, 16 },
/* 10 */   { false, 17, 17 },
/* 11 */   { false, 18, 18 },
/* 12 */   { false, 19, 19 },
/* 13 */   { false, 21, 21 },
/* 14 */   { false, 22, 22 },
/* 15 */   { false, 23, 23 },
/* 16 */   { false, 24, 24 },
/* 17 */   { false, 25, 25 },
};

struct full_lookup_data cpm_to_generic[] = {

/* 0  */   { true, 0, 0 },
/* 1  */   { true, 1, 1 },
/* 2  */   { true, 2, 2 },
/* 3  */   { true, 3, 8 },
/* 4  */   { true, 9, 9 },
/* 5  */   { true, 10, 10 },
/* 6  */   { true, 11, 11 },
/* 7  */   { true, 12, 12 },
/* 8  */   { true, 13, 13 },
/* 9  */   { true, 14, 19 },
/* 10 */   { true, 20, 20 },
/* 11 */   { true, 21, 25 },

};


/* The following data structures are used to test the GenericPatXref Xref for
   the following pattern example:  The generic pattern includes virtual repeats
   and Rpts which need to be expanded to create LDA locations. 

                                      /---------------------------------------------------------------\
                                     /                                                                 v     
Source      ------>       ExpSource  ---------->  CPM                         CPM Exp                  DPM                DPM Exp

0   C  S00 rpt 30          0  S00                  0 S00  LDA dpm0             0 S00  LDA dpm0         dpm0 0 S02               0 S02
1   C  S01 rpt 44          1  S00 rpt 29           1 S00  rpt 29               1 S00  rpt 29                1 S03 rpt 100000    1 S03 rpt 2047
2   D  S02                 2  S01 rpt 44           2 S01  rpt 44               2 S01  rpt 44                2 S04 rpt 100       2 S03 rpt 2047
3   D  S03 rpt 100000      3  S02                  3 DDD  rpt 101502, sdp      3 DDD  rpt 65535, sdp        3 S05 rpt 400              .
4   D  S04 rpt 100         4  S03 rpt 100000       4 S08  LC1 100              4 DDD  rpt 35967, sdp        4 S06                      .        
5   D  S05 rpt 400         5  S04 rpt 100          5 S09  rpt 25 sdp          5 S08  lc1 100               5 S07 rpt 1000             .      
6   D  S06                 6  S05 rpt 400          6 S10  COND                 6 S09  rpt 25 sdp           6 S09 rpt 25       48 S03 rpt 2047
7   D  S07 rpt 1000        7  S06                  $loop                       7 S10  cond             dpm1 7 S12 rpt 20       49 S03 rpt 1744
8   C  S08 LC1 100         8  S07 rpt 1000         7 S11  LDA dpm2             $loop                        8 S13 rpt 50       50 S04 rpt 100  
9   D  S09 rpt 25          9  S08 LC1 100          8 S11  rpt 99               8 S11  LDA dpm2              9 S14              51 S05 rpt 400
10  C  S10 COND           10  S09 rpt 25           9 DDD  rpt 102571, sdp      9 S11  rpt 99               10 S15 rpt 100000   52 S06 
$loop                     11  S10 COND            10 S18  endl loop           10 DDD  rpt 65535, sdp       11 S16 rpt 2000     53 S07 rpt 1000 
11  C  S11 rpt 100        $loop                   11 DDD  rpt 103500, sdp     11 DDD  rpt 37036, sdp       12 S17 rpt 500      54 S09 rpt 25  
12  D  S12 rpt 20         12  S11                                             12 S18  endl1 loop           13 S19 rpt 100000   55 S12 rpt 20 
13  D  S13 rpt 50         13  S11 rpt 99                                      13 DDD  rpt 65535            14 S20 rpt 2000     56 S13 rpt 50 
14  D  S14                14  S12 rpt 20                                      14 DDD  rpt 37965            15 S21 rpt 500      57 S14
15  D  S15 rpt 100000     15  S13 rpt 50                                                                   16 S22 rpt 500      58 S15 rpt 2047
16  D  S16 rpt 2000       16  S14                                                                          17 S23 rpt 500          .
17  D  S17 rpt 500        17  S15 rpt 100000                                                                                       .
18  C  S18 endl1 loop     18  S16 rpt 2000                                                                                         .
19  D  S19 rpt 100000     19  S17 rpt 500                                                                                     105 S15 rpt 2047
20  D  S20 rpt 2000       20  S18 endl1 loop                                                                                  106 S15 rpt 1744
21  D  S21 rpt 500        21  S19 rpt 100000                                                                                  107 S16 rpt 2000
22  D  S22 rpt 500        22  S20 rpt 2000                                                                                    108 S17 rpt 500
23  D  S23 rpt 500        23  S21 rpt 500                                                                                     109 S19 rpt 2047
                          24  S22 rpt 500                                                                                          .
                          25  S23 rpt 500                                                                                          .
                                                                                                                                   .
                                                                                                                              156 S19 rpt 2047
                                                                                                                            157 S19 rpt 1744
   GExpXref                 SourceToCpmDpmXref                 CpmExpXref              DpmExpXref                             158 S20 rpt 2000 
                                                                                                                              159 S21 rpt 500
  Orig NewEnd               Source  Dpm  Cpm                  Orig   NewEnd            Orig   NewEnd                          160 S22 rpt 500
*   0    1                *    3     0    3                  *  3       4           *    1      49                            161 S23 rpt 500
*  11   13                *   10     6    5                  *  9      11           *   10     106
                          *   14     7    9                  * 11      14           *   13     157
                          *   21    13   11                                                            


*/

struct exp_xref_contents {
  int orig_addr;
  int new_end_addr;
};

struct exp_xref_contents generic_exp_xref [] = {
  { 0, 1 },
  { 11, 13 }
};

struct exp_xref_contents cpm_vrpt_xref [] = {
  { 3, 4 },
  { 9, 11 },
  { 11, 14 }
};

struct exp_xref_contents dpm_vrpt_xref [] = {
  { 1, 49},
  { 10, 106},
  { 13, 157 }
};

 
// lookup data for converting from generic to cpm vtl rpt expand or
// dpm rpt expand locations.

struct full_lookup_data generic_to_cpmdpm_lookup[] = {
/* 0  */   { true,  0,   1 },
/* 1  */   { true,  2,   2 },
/* 2  */   { false, 0,   0 },
/* 3  */   { false, 1,  49 },
/* 4  */   { false, 50, 50 },
/* 5  */   { false, 51, 51 },
/* 6  */   { false, 52, 52 },
/* 7  */   { false, 53, 53 },
/* 8  */   { true,   5,  5 },
/* 9  */   { false, 54, 54 },
/* 10 */   { true,   7,  7 },
/* 11 */   { true,   8,  9 },
/* 12 */   { false,  55, 55 },
/* 13 */   { false,  56, 56 },
/* 14 */   { false,  57, 57 },
/* 15 */   { false,  58, 106 },
/* 16 */   { false, 107, 107 },
/* 17 */   { false, 108, 108 },
/* 18 */   { true,  12,  12 },
/* 19 */   { false, 109, 157 },
/* 20 */   { false, 158, 158 },
/* 21 */   { false, 159, 159 },
/* 22 */   { false, 160, 160 },
/* 23 */   { false, 161, 161 }
};

// lookup to go from cpm vtl rpt expand locations to generic locations

struct full_lookup_data cpm_vtlrpt_to_generic []  = {

/* 0  */   { true, 0, 0 },
/* 1  */   { true, 0, 0 },
/* 2  */   { true, 1, 1 },
/* 3  */   { true, 2, 7 },
/* 4  */   { true, 2, 7 },
/* 5  */   { true, 8, 8 },
/* 6  */   { true, 9, 9 },
/* 7  */   { true, 10, 10 },
/* 8  */   { true, 11, 11 },
/* 9  */   { true, 11, 11 },
/* 10 */   { true, 12, 17 },
/* 11 */   { true, 12, 17 },
/* 12 */   { true, 18, 18 },
/* 13 */   { true, 19, 23 },
/* 14 */   { true, 19, 23 }
};

// lookup to go from dpm vtl rpt expand locations to generic locations
struct full_lookup_data dpm_vtlrpt_to_generic []  = {

/* 0  */   { false, 2, 2 },
/* 1  */   { false, 3, 3 },
/* 2  */   { false, 3, 3 },
/* 3  */   { false, 3, 3 },
/* 4  */   { false, 3, 3 },
/* 5  */   { false, 3, 3 },
/* 6  */   { false, 3, 3 },
/* 7  */   { false, 3, 3 },
/* 8  */   { false, 3, 3 },
/* 9  */   { false, 3, 3 },

/* 10  */   { false, 3, 3 },
/* 11  */   { false, 3, 3 },
/* 12  */   { false, 3, 3 },
/* 13  */   { false, 3, 3 },
/* 14  */   { false, 3, 3 },
/* 15  */   { false, 3, 3 },
/* 16  */   { false, 3, 3 },
/* 17  */   { false, 3, 3 },
/* 18  */   { false, 3, 3 },
/* 19  */   { false, 3, 3 },

/* 20  */   { false, 3, 3 },
/* 21  */   { false, 3, 3 },
/* 22  */   { false, 3, 3 },
/* 23  */   { false, 3, 3 },
/* 24  */   { false, 3, 3 },
/* 25  */   { false, 3, 3 },
/* 26  */   { false, 3, 3 },
/* 27  */   { false, 3, 3 },
/* 28  */   { false, 3, 3 },
/* 29  */   { false, 3, 3 },

/* 30  */   { false, 3, 3 },
/* 31  */   { false, 3, 3 },
/* 32  */   { false, 3, 3 },
/* 33  */   { false, 3, 3 },
/* 34  */   { false, 3, 3 },
/* 35  */   { false, 3, 3 },
/* 36  */   { false, 3, 3 },
/* 37  */   { false, 3, 3 },
/* 38  */   { false, 3, 3 },
/* 39  */   { false, 3, 3 },

/* 40  */   { false, 3, 3 },
/* 41  */   { false, 3, 3 },
/* 42  */   { false, 3, 3 },
/* 43  */   { false, 3, 3 },
/* 44  */   { false, 3, 3 },
/* 45  */   { false, 3, 3 },
/* 46  */   { false, 3, 3 },
/* 47  */   { false, 3, 3 },
/* 48  */   { false, 3, 3 },
/* 49  */   { false, 3, 3 },

/* 50  */   { false, 4, 4 },
/* 51  */   { false, 5, 5 },
/* 52  */   { false, 6, 6 },
/* 53  */   { false, 7, 7 },
/* 54  */   { false, 9, 9 },
/* 55  */   { false, 12, 12 },
/* 56  */   { false, 13, 13 },
/* 57  */   { false, 14, 14 },
/* 58  */   { false, 15, 15 },
/* 59  */   { false, 15, 15 },

/* 60  */   { false, 15, 15 },
/* 61  */   { false, 15, 15 },
/* 62  */   { false, 15, 15 },
/* 63  */   { false, 15, 15 },
/* 64  */   { false, 15, 15 },
/* 65  */   { false, 15, 15 },
/* 66  */   { false, 15, 15 },
/* 67  */   { false, 15, 15 },
/* 68  */   { false, 15, 15 },
/* 69  */   { false, 15, 15 },

/* 70  */   { false, 15, 15 },
/* 71  */   { false, 15, 15 },
/* 72  */   { false, 15, 15 },
/* 73  */   { false, 15, 15 },
/* 74  */   { false, 15, 15 },
/* 75  */   { false, 15, 15 },
/* 76  */   { false, 15, 15 },
/* 77  */   { false, 15, 15 },
/* 78  */   { false, 15, 15 },
/* 79  */   { false, 15, 15 },

/* 80  */   { false, 15, 15 },
/* 81  */   { false, 15, 15 },
/* 82  */   { false, 15, 15 },
/* 83  */   { false, 15, 15 },
/* 84  */   { false, 15, 15 },
/* 85  */   { false, 15, 15 },
/* 86  */   { false, 15, 15 },
/* 87  */   { false, 15, 15 },
/* 88  */   { false, 15, 15 },
/* 89  */   { false, 15, 15 },


/* 90 */   { false, 15, 15 },
/* 91 */   { false, 15, 15 },
/* 92 */   { false, 15, 15 },
/* 93 */   { false, 15, 15 },
/* 94 */   { false, 15, 15 },
/* 95 */   { false, 15, 15 },
/* 96 */   { false, 15, 15 },
/* 97 */   { false, 15, 15 },
/* 98  */  { false, 15, 15 },
/* 99  */  { false, 15, 15 },

/* 100  */   { false, 15, 15 },
/* 101  */   { false, 15, 15 },
/* 102  */   { false, 15, 15 },
/* 103  */   { false, 15, 15 },
/* 104  */   { false, 15, 15 },
/* 105  */   { false, 15, 15 },
/* 106  */   { false, 15, 15 },
/* 107  */   { false, 16, 16 },
/* 108  */   { false, 17, 17 },
/* 109  */   { false, 19, 19 },

/* 110  */   { false, 19, 19 },
/* 111  */   { false, 19, 19 },
/* 112  */   { false, 19, 19 },
/* 113  */   { false, 19, 19 },
/* 114  */   { false, 19, 19 },
/* 115  */   { false, 19, 19 },
/* 116  */   { false, 19, 19 },
/* 117  */   { false, 19, 19 },
/* 118  */   { false, 19, 19 },
/* 119  */   { false, 19, 19 },

/* 120  */   { false, 19, 19 },
/* 121  */   { false, 19, 19 },
/* 122  */   { false, 19, 19 },
/* 123  */   { false, 19, 19 },
/* 124  */   { false, 19, 19 },
/* 125  */   { false, 19, 19 },
/* 126  */   { false, 19, 19 },
/* 127  */   { false, 19, 19 },
/* 128  */   { false, 19, 19 },
/* 129  */   { false, 19, 19 },

/* 130  */   { false, 19, 19 },
/* 131  */   { false, 19, 19 },
/* 132  */   { false, 19, 19 },
/* 133  */   { false, 19, 19 },
/* 134  */   { false, 19, 19 },
/* 135  */   { false, 19, 19 },
/* 136  */   { false, 19, 19 },
/* 137  */   { false, 19, 19 },
/* 138  */   { false, 19, 19 },
/* 139  */   { false, 19, 19 },

/* 140  */   { false, 19, 19 },
/* 141  */   { false, 19, 19 },
/* 142  */   { false, 19, 19 },
/* 143  */   { false, 19, 19 },
/* 144  */   { false, 19, 19 },
/* 145  */   { false, 19, 19 },
/* 146  */   { false, 19, 19 },
/* 147  */   { false, 19, 19 },
/* 148  */   { false, 19, 19 },
/* 149  */   { false, 19, 19 },

/* 150  */   { false, 19, 19 },
/* 151  */   { false, 19, 19 },
/* 152  */   { false, 19, 19 },
/* 153  */   { false, 19, 19 },
/* 154  */   { false, 19, 19 },
/* 155  */   { false, 19, 19 },
/* 156  */   { false, 19, 19 },
/* 157  */   { false, 19, 19 },
/* 158  */   { false, 20, 20 },
/* 159  */   { false, 21, 21 },

/* 160  */   { false, 22, 22 },
/* 161  */   { false, 23, 23 },

};


/*

The following example uses the XREF for a evX4 pattern, an extra paramaeter is passed to the
xref which is the GroupSize.

 
                           ExpSource  --------->  CPM                       CPM Exp                         DPM                 DPM Exp	 
                                                                                                                                                
  0  C  S00 rpt 30         0  S00                 0 S00  LDA dpm0           0 S00  LDA dpm0           $dpm0 0 S02                0 S02	       	 
  1  C  S00            	   1  S00                 1 S00                     1 S00                           1 S02                1 S02	       	 
  2  C  S00            	   2  S00                 2 S00                     2 S00                           2 S02                2 S02	       	 
  3  C  S00            	   3  S00                 3 S00                     3 S00                           3 S02                3 S02	       	 
  4  C  S01 rpt 44     	   4  S00 rpt 29          4 S00  rpt 29             4 S00  rpt 29                   4 S03 rpt 100000     4 S03 rpt 2047 
  5  C  S01            	   5  S00                 5 S00                     5 S00                           5 S03                5 S03          
  6  C  S01            	   6  S00                 6 S00                     6 S00                           6 S03                6 S03          
  7  C  S01            	   7  S00                 7 S00                     7 S00                           7 S03                7 S03          
  8  D  S02            	   8  S01 rpt 44          8 S01  rpt 44             8 S01  rpt 44                   8 S04 rpt 100        8 S03 rpt 2047 
  9  D  S02            	   9  S01                 9 S01                     9 S01                           9 S04                9 S03          
 10  D  S02            	  10  S01                 0 S01                    10 S01                          10 S04               10 S03          
 11  D  S02            	  11  S01                11 S01                    11 S01                          11 S04               11 S03          
 12  D  S03 rpt 100000 	  12  S02                12 DDD  rpt 101502, sdp   12 DDD  rpt 65535, sdp          12 S05 rpt 400               .       
 13  D  S03            	  13  S02                13 DDD                    13 DDD                          13 S05                       .       
 14  D  S03            	  14  S02                14 DDD                    14 DDD                          14 S05                       .       
 15  D  S03            	  15  S02                15 DDD                    15 DDD                          15 S05                       .       
 16  D  S04 rpt 100    	  16  S03 rpt 100000     16 S08  LC1 100           16 DDD  rpt 35966, sdp          16 S06                       .       
 17  D  S04            	  17  S03                17 S08                    17 DDD                          17 S06                       .       
 18  D  S04            	  18  S03                18 S08                    18 DDD                          18 S06              192 S03 rpt 2047 
 19  D  S04            	  19  S03                19 S08                    19 DDD                          19 S06              193 S03          
 20  D  S05 rpt 400    	  20  S04 rpt 100        20 S09  COND              20 S08  lc1 100                 20 S07 rpt 1000     194 S03          
 21  D  S05            	  21  S04                21 S09                    21 S08                          21 S07              195 S03          
 22  D  S05            	  22  S04                22 S09                    22 S08                          22 S07              196 S03 rpt 1744 
 23  D  S05            	  23  S04                23 S09                    23 S08                          23 S07              197 S03          
 24  D  S06            	  24  S05 rpt 400         $loop                    24 S09  cond              $dpm2 24 S11 rpt 20       199 S03          
 25  D  S06            	  25  S05                24 S10  LDA dpm2          25 S09                          25 S11              199 S03          
 26  D  S06            	  26  S05                25 S10                    26 S09                          26 S11              200 S04 rpt 100  
 27  D  S06            	  27  S05                26 S10                    27 S09                          27 S11              201 S04          
 28  D  S07 rpt 1000   	  28  S06                27 S10                     $loop                          28 S12 rpt 50       202 S04          
 29  D  S07            	  29  S06                28 S10  rpt 99            28 S10  LDA dpm2                29 S12              203 S04          
 30  D  S07            	  30  S06                29 S10                    29 S10                          30 S12              204 S05 rpt 400  
 31  D  S07            	  31  S06                30 S10                    30 S10                          31 S12              205 S05          
 32  C  S08 LC1 100    	  32  S07 rpt 1000       31 S10                    31 S10                          32 S13              206 S05          
 33  C  S08            	  33  S07                32 DDD  rpt 102571, sdp   32 S10  rpt 99                  33 S13              207 S05          
 34  C  S08            	  34  S07                33 DDD                    33 S10                          34 S13              208 S06          
 35  C  S08            	  35  S07                34 DDD                    34 S10                          35 S13              209 S06          
 36  C  S09 COND       	  36  S08 LC1 100        35 DDD                    35 S10                          36 S14 rpt 100000   210 S06          
 37  C  S09            	  37  S08                36 S17  endl loop         36 DDD  rpt 65535, sdp          37 S14              211 S06          
 38  C  S09            	  38  S08                37 S17                    37 DDD                          38 S14              212 S07 rpt 1000 
 39  C  S09            	  39  S08                38 S17                    38 DDD                          39 S14              213 S07          
  $loop                	  40  S09 COND           39 S17                    39 DDD                          40 S15 rpt 2000     214 S07          
 40 C  S10 rpt 100    	  41  S09                40 DDD  rpt 103500, sdp   40  DDD rpt 37036, sdp          41 S15              215 S07          
 41 C  S10            	  42  S09                41 DDD                    41  DDD                         42 S15              216 S11 rpt 20   
 42 C  S10            	  43  S09                42 DDD                    42  DDD                         43 S15              217 S11          
 43 C  S10            	  $loop                  43 DDD                    43  DDD                         44 S16 rpt 500      218 S11          
 44 D  S11 rpt 20     	  44  S10              				   44  S17  endl1 loop             45 S16              219 S11          
 45 D  S11            	  45  S10              				   45  S17                         46 S16              220 S12 rpt 50   
 46 D  S11            	  46  S10              				   46  S17                         47 S16              221 S12          
 47 D  S11            	  47  S10              				   47  S17                         48 S17 rpt 100000   222 S12          
 48 D  S12 rpt 50     	  48  S10 rpt 99       				   48  DDD  rpt 65535              49 S17              223 S12          
 49 D  S12            	  49  S10              				   49  DDD                         50 S17              224 S13	       	 
 50 D  S12            	  50  S10              				   50  DDD                         51 S17              225 S13	       	 
 51 D  S12            	  51  S10              				   51  DDD                         52 S18 rpt 2000     226 S13	       	 
 52 D  S13            	  52  S11 rpt 20       				   52  DDD  rpt 37965              53 S18              227 S13	       	 
 53 D  S13            	  53  S11              				   53  DDD                         54 S18              228 S14 rpt 2047 
 54 D  S13            	  54  S11              				   54  DDD                         55 S18              229 S14          
 55 D  S13            	  55  S11              				   55  DDD                         56 S19 rpt 500      230 S14          
 56 D  S14 rpt 100000 	  56  S12 rpt 50       							           57 S19              231 S14          
 57 D  S14            	  57  S12              							           58 S19                   .	       	 
 58 D  S14            	  58  S12              							           59 S19                   .	       	 
 59 D  S14            	  59  S12              							           60 S20 rpt 500           	       	 
 60 D  S15 rpt 2000   	  60  S13              							           61 S20                   .	       	 
 61 D  S15            	  61  S13              							           62 S20                   .	       	 
 62 D  S15            	  62  S13              							           63 S20                   .	       	 
 63 D  S15            	  63  S13              							           64 S21 rpt 500      416 S14 rpt 2047 
 64 D  S16 rpt 500    	  64  S14 rpt 100000   							           65 S21              417 S14          
 65 D  S16            	  65  S14              							           66 S21              418 S14          
 66 D  S16            	  66  S14              							           67 S21              419 S14          
 67 D  S16            	  67  S14              										       420 S14 rpt 1744 
 68 C  S17 endl1 loop 	  68  S15 rpt 2000     										       421 S14          
 69 C  S17            	  69  S15              										       422 S14          
 70 C  S17            	  70  S15              										       423 S14          
 71 C  S17            	  71  S15              										       424 S15 rpt 2000 
 72 D  S18 rpt 100000 	  72  S16 rpt 500      										       425 S15          
 73 D  S18            	  73  S16              										       426 S15          
 74 D  S18            	  74  S16              										       427 S15          
 75 D  S18            	  75  S16              										       428 S16 rpt 500  
 76 D  S19 rpt 2000   	  76  S17 endl1 loop   										       429 S16          
 77 D  S19            	  77  S17              										       430 S16          
 78 D  S19            	  78  S17              										       431 S16          
 79 D  S19            	  79  S17              										       432 S18 rpt 2047 
 80 D  S20 rpt 500    	  80  S18 rpt 100000   										       433 S18          
 81 D  S20            	  81  S18              										       434 S18          
 82 D  S20            	  82  S18              										       435 S18          
 83 D  S20            	  83  S18              										            .	       	 
 84 D  S21 rpt 500    	  84  S19 rpt 2000     										            .	       	 
 85 D  S21            	  85  S19              										            .	       	 
 86 D  S21            	  86  S19              										            .	       	 
 87 D  S21            	  87  S19              										            .	       	 
 88 D  S22 rpt 500        88  S20 rpt 500      										       620 S18 rpt 2047 
 89 D  S22           	  89  S20              										       621 S18          
 90 D  S22           	  90  S20              										       622 S18          
 91 D  S22           	  91  S20              										       623 S18          
 			  92  S21 rpt 500                                                                                      624 S18 rpt 1744
  			  93  S21                                                                                              625 S18           
  			  94  S21                                                                                              626 S18               
  			  95  S21                                                                                              627 S18               
  			  96  S22 rpt 500                                                                                      628 S19 rpt 2000    
  			  97  S22                                                                                              629 S19               
  			  98  S22                                                                                              630 S19              
  			  99  S22                                                                                              631 S19               
                                                                                                                               632 S20 rpt 500                                                              
                                                                                                                               633 S20   
                                                                                                                               634 S20   
                                                                                                                               635 S20   
                                                                                                                               636 S20 rpt 500
                                                                                                                               637 S20   
                                                                                                                               638 S20   
                                                                                                                               639 S20   
                                                                                                                               640 S20 rpt 500
                                                                                                                               641 S20   
                                                                                                                               642 S20   
                                                                                                                               643 S20   


   GExpXref                 SourceToCpmDpmXref                 CpmExpXref              DpmExpXref      
                                                                                                       
  Orig NewEnd               Source  Dpm  Cpm                  Orig   NewEnd            Orig   NewEnd   
*   0    1                *    3     0    3                  *  3       4           *    1      49     
*  10   12                *   13     6    8                  *  8      10           *    9     105     
                          *   20    12   10                  * 10      13           *   12     156     

*/

struct exp_xref_contents generic_evX4_exp_xref [] = {
  { 0, 1 },
  { 10, 12 }
};

struct generic_xref_contents generic_evX4_xref[] = {
  { 3,  0, 3 },
  { 13, 6, 8 },
  { 20, 12, 10 }
};

struct exp_xref_contents cpm_evX4_vrpt_xref [] = {
  { 3, 4 },
  { 8,10 },
  { 10, 13 }
};

struct exp_xref_contents dpm_evX4_vrpt_xref [] = {
  { 1, 49  },
  { 9, 105 },
  { 12, 156 }
};

 
// lookup data for converting from generic to cpm vtl rpt expand or
// dpm rpt expand locations.

struct full_lookup_data generic_evX4_to_cpmdpm_lookup[] = {

/* 0  */   { true,  0,  4  },
/* 1  */   { true,  1,  5 },
/* 2  */   { true,  2,  6 },
/* 3  */   { true,  3,  7 },
/* 4  */   { true,  8,  8 },
/* 5  */   { true,  9,  9 },
/* 6  */   { true, 10, 10 },
/* 7  */   { true, 11, 11 },
/* 8  */   { false, 0,  0 },
/* 9  */   { false, 1,  1 },

/* 10  */   { false,  2, 2 },
/* 11  */   { false,  3, 3 },
/* 12  */   { false,  4, 196 },
/* 13  */   { false,  5, 197 },
/* 14  */   { false,  6, 198 },
/* 15  */   { false,  7, 199 },
/* 16  */   { false,  200, 200 },
/* 17  */   { false,  201, 201 },
/* 18  */   { false,  202, 202 },
/* 19  */   { false,  203, 203 },

/* 20  */   { false,  204, 204 },
/* 21  */   { false,  205, 205 },
/* 22  */   { false,  206, 206 },
/* 23  */   { false,  207, 207 },
/* 24  */   { false,  208, 208 },
/* 25  */   { false,  209, 209 },
/* 26  */   { false,  210, 210 },
/* 27  */   { false,  211, 211 },
/* 28  */   { false,  212, 212 },
/* 29  */   { false,  213, 213 },

/* 30  */   { false,  214, 214 },
/* 31  */   { false,  215, 215 },
/* 32  */   { true,   20, 20 },
/* 33  */   { true,   21, 21 },
/* 34  */   { true,   22, 22 },
/* 35  */   { true,   23, 23 },
/* 36  */   { true,   24, 24 },
/* 37  */   { true,   25, 25 },
/* 38  */   { true,   26, 26 },
/* 39  */   { true,   27, 27 },

/* 40  */   { true, 28, 32 },
/* 41  */   { true, 29, 33 },
/* 42  */   { true, 30, 34 },
/* 43  */   { true, 31, 35 },
/* 44  */   { false, 216, 216 },
/* 45  */   { false, 217, 217 },
/* 46  */   { false, 218, 218 },
/* 47  */   { false, 219, 219 },
/* 48  */   { false, 220, 220 },
/* 49  */   { false, 221, 221 },

/* 50  */   { false, 222, 222 },
/* 51  */   { false, 223, 223 },
/* 52  */   { false, 224, 224 },
/* 53  */   { false, 225, 225 },
/* 54  */   { false, 226, 226 },
/* 55  */   { false, 227, 227 },
/* 56  */   { false, 228, 420 },
/* 57  */   { false, 229, 421 },
/* 58  */   { false, 230, 422 },
/* 59  */   { false, 231, 423 },

/* 60  */   { false, 424, 424 },
/* 61  */   { false, 425, 425 },
/* 62  */   { false, 426, 426 },
/* 63  */   { false, 427, 427 },
/* 64  */   { false, 428, 428 },
/* 65  */   { false, 429, 429 },
/* 66  */   { false, 430, 430 },
/* 67  */   { false, 431, 431 },
/* 68  */   { true,  44, 44 },
/* 69  */   { true, 45, 45 },

/* 70  */   { true, 46, 46 },
/* 71  */   { true, 47, 47 },
/* 72  */   { false, 432, 624 },
/* 73  */   { false, 433, 625 },
/* 74  */   { false, 434, 626 },
/* 75  */   { false, 435, 627 },
/* 76  */   { false, 628, 628 },
/* 77  */   { false, 629, 629 },
/* 78  */   { false, 630, 630 },
/* 79  */   { false, 631, 631 },

/* 80  */   { false, 632, 632 },
/* 81  */   { false, 633, 633 },
/* 82  */   { false, 634, 634 },
/* 83  */   { false, 635, 635 },
/* 84  */   { false, 636, 636 },
/* 85  */   { false, 637, 637 },
/* 86  */   { false, 638, 638 },
/* 87  */   { false, 639, 639 },
/* 88  */   { false, 640, 640 },
/* 89  */   { false, 641, 641 },

/* 90  */   { false, 642, 642 },
/* 91  */   { false, 643, 643 }
};


struct full_lookup_data cpm_evX4_vtlrpt_to_generic []  = {

/* 0  */   { true,  0,  0  },
/* 1  */   { true,  1,  1 },
/* 2  */   { true,  2,  2 },
/* 3  */   { true,  3,  3 },
/* 4  */   { true,  0,  0 },
/* 5  */   { true,  1,  1 },
/* 6  */   { true,  2,  2 },
/* 7  */   { true,  3,  3 },
/* 8  */   { true, 4,  4 },
/* 9  */   { true, 5,  5 },

/* 10  */   { true,  6, 6 },
/* 11  */   { true,  7, 7 },
/* 12  */   { true,  8, 28  },
/* 13  */   { true,  9, 29  },
/* 14  */   { true, 10, 30  },
/* 15  */   { true, 11, 31  },
/* 16  */   { true,  8, 28  },
/* 17  */   { true,  9, 29  },
/* 18  */   { true, 10, 30  },
/* 19  */   { true, 11, 31  },

/* 20  */   { true,  32, 32 },
/* 21  */   { true,  33, 33 },
/* 22  */   { true,  34, 34 },
/* 23  */   { true,  35, 35 },
/* 24  */   { true,  36, 36 },
/* 25  */   { true,  37, 37 },
/* 26  */   { true,  38, 38 },
/* 27  */   { true,  39, 39 },
/* 28  */   { true,  40, 40 },
/* 29  */   { true,  41, 41 },

/* 30  */   { true,  42, 42 },
/* 31  */   { true,  43, 43 },
/* 32  */   { true,   40, 40 },
/* 33  */   { true,   41, 41 },
/* 34  */   { true,   42, 42 },
/* 35  */   { true,   43, 43 },
/* 36  */   { true,   44, 64 },
/* 37  */   { true,   45, 65 },
/* 38  */   { true,   46, 66 },
/* 39  */   { true,   47, 67 },

/* 40  */   { true, 44, 64 },
/* 41  */   { true, 45, 65 },
/* 42  */   { true, 46, 66 },
/* 43  */   { true, 47, 67 },
/* 44  */   { true, 68, 68 },
/* 45  */   { true, 69, 69 },
/* 46  */   { true, 70, 70 },
/* 47  */   { true, 71, 71 },
/* 48  */   { true, 72, 88 },
/* 49  */   { true, 73, 89 },

/* 50  */   { true, 74, 90 },
/* 51  */   { true, 75, 91 },
/* 52  */   { true, 72, 88 },
/* 53  */   { true, 73, 89 },
/* 54  */   { true, 74, 90 },
/* 55  */   { true, 75, 91 }
};


struct full_lookup_data dpm_evX4_vtlrpt_to_generic []  = {

/* 0  */    { false, 8, 8 },
/* 1  */    { false, 9, 9 },
/* 2  */    { false, 10, 10 },
/* 3  */    { false, 11, 11 },
/* 4  */    { false, 12, 12 },
/* 5  */    { false, 13, 13 },
/* 6  */    { false, 14, 14 },
/* 7  */    { false, 15, 15 },
/* 8  */    { false, 12, 12 },
/* 9  */    { false, 13, 13 },
/* 10  */   { false, 14, 14 },
/* 11  */   { false, 15, 15 },
/* 12  */   { false, 12, 12 },
/* 13  */   { false, 13, 13 },
/* 14  */   { false, 14, 14 },
/* 15  */   { false, 15, 15 },
/* 16  */   { false, 12, 12 },
/* 17  */   { false, 13, 13 },
/* 18  */   { false, 14, 14 },
/* 19  */   { false, 15, 15 },
/* 20  */   { false, 12, 12 },
/* 21  */   { false, 13, 13 },
/* 22  */   { false, 14, 14 },
/* 23  */   { false, 15, 15 },
/* 24  */   { false, 12, 12 },
/* 25  */   { false, 13, 13 },
/* 26  */   { false, 14, 14 },
/* 27  */   { false, 15, 15 },
/* 28  */   { false, 12, 12 },
/* 29  */   { false, 13, 13 },
/* 30  */   { false, 14, 14 },
/* 31  */   { false, 15, 15 },
/* 32  */   { false, 12, 12 },
/* 33  */   { false, 13, 13 },
/* 34  */   { false, 14, 14 },
/* 35  */   { false, 15, 15 },
/* 36  */   { false, 12, 12 },
/* 37  */   { false, 13, 13 },
/* 38  */   { false, 14, 14 },
/* 39  */   { false, 15, 15 },
/* 40  */   { false, 12, 12 },
/* 41  */   { false, 13, 13 },
/* 42  */   { false, 14, 14 },
/* 43  */   { false, 15, 15 },
/* 44  */   { false, 12, 12 },
/* 45  */   { false, 13, 13 },
/* 46  */   { false, 14, 14 },
/* 47  */   { false, 15, 15 },
/* 48  */   { false, 12, 12 },
/* 49  */   { false, 13, 13 },
/* 50  */   { false, 14, 14 },
/* 51  */   { false, 15, 15 },
/* 52  */   { false, 12, 12 },
/* 53  */   { false, 13, 13 },
/* 54  */   { false, 14, 14 },
/* 55  */   { false, 15, 15 },
/* 56  */   { false, 12, 12 },
/* 57  */   { false, 13, 13 },
/* 58  */   { false, 14, 14 },
/* 59  */   { false, 15, 15 },
/* 60  */   { false, 12, 12 },
/* 61  */   { false, 13, 13 },
/* 62  */   { false, 14, 14 },
/* 63  */   { false, 15, 15 },
/* 64  */   { false, 12, 12 },
/* 65  */   { false, 13, 13 },
/* 66  */   { false, 14, 14 },
/* 67  */   { false, 15, 15 },
/* 68  */   { false, 12, 12 },
/* 69  */   { false, 13, 13 },
/* 70  */   { false, 14, 14 },
/* 71  */   { false, 15, 15 },
/* 72  */   { false, 12, 12 },
/* 73  */   { false, 13, 13 },
/* 74  */   { false, 14, 14 },
/* 75  */   { false, 15, 15 },
/* 76  */   { false, 12, 12 },
/* 77  */   { false, 13, 13 },
/* 78  */   { false, 14, 14 },
/* 79  */   { false, 15, 15 },
/* 80  */   { false, 12, 12 },
/* 81  */   { false, 13, 13 },
/* 82  */   { false, 14, 14 },
/* 83  */   { false, 15, 15 },
/* 84  */   { false, 12, 12 },
/* 85  */   { false, 13, 13 },
/* 86  */   { false, 14, 14 },
/* 87  */   { false, 15, 15 },
/* 88  */   { false, 12, 12 },
/* 89  */   { false, 13, 13 },
/* 90 */    { false, 14, 14 },
/* 91 */    { false, 15, 15 },
/* 92 */    { false, 12, 12 },
/* 93 */    { false, 13, 13 },
/* 94 */    { false, 14, 14 },
/* 95 */    { false, 15, 15 },
/* 96 */    { false, 12, 12 },
/* 97 */    { false, 13, 13 },
/* 98  */   { false, 14, 14 },
/* 99  */   { false, 15, 15 },
/* 100  */  { false, 12, 12 },
/* 101  */  { false, 13, 13 },
/* 102  */  { false, 14, 14 },
/* 103  */  { false, 15, 15 },
/* 104  */  { false, 12, 12 },
/* 105  */  { false, 13, 13 },
/* 106  */  { false, 14, 14 },
/* 107  */  { false, 15, 15 },
/* 108  */  { false, 12, 12 },
/* 109  */  { false, 13, 13 },
/* 110  */  { false, 14, 14 },
/* 111  */  { false, 15, 15 },
/* 112  */  { false, 12, 12 },
/* 113  */  { false, 13, 13 },
/* 114  */  { false, 14, 14 },
/* 115  */  { false, 15, 15 },
/* 116  */  { false, 12, 12 },
/* 117  */  { false, 13, 13 },
/* 118  */  { false, 14, 14 },
/* 119  */  { false, 15, 15 },
/* 120  */  { false, 12, 12 },
/* 121  */  { false, 13, 13 },
/* 122  */  { false, 14, 14 },
/* 123  */  { false, 15, 15 },
/* 124  */  { false, 12, 12 },
/* 125  */  { false, 13, 13 },
/* 126  */  { false, 14, 14 },
/* 127  */  { false, 15, 15 },
/* 128  */  { false, 12, 12 },
/* 129  */  { false, 13, 13 },
/* 130  */  { false, 14, 14 },
/* 131  */  { false, 15, 15 },
/* 132  */  { false, 12, 12 },
/* 133  */  { false, 13, 13 },
/* 134  */  { false, 14, 14 },
/* 135  */  { false, 15, 15 },
/* 136  */  { false, 12, 12 },
/* 137  */  { false, 13, 13 },
/* 138  */  { false, 14, 14 },
/* 139  */  { false, 15, 15 },
/* 140  */  { false, 12, 12 },
/* 141  */  { false, 13, 13 },
/* 142  */  { false, 14, 14 },
/* 143  */  { false, 15, 15 },
/* 144  */  { false, 12, 12 },
/* 145  */  { false, 13, 13 },
/* 146  */  { false, 14, 14 },
/* 147  */  { false, 15, 15 },
/* 148  */  { false, 12, 12 },
/* 149  */  { false, 13, 13 },
/* 150  */  { false, 14, 14 },
/* 151  */  { false, 15, 15 },
/* 152  */  { false, 12, 12 },
/* 153  */  { false, 13, 13 },
/* 154  */  { false, 14, 14 },
/* 155  */  { false, 15, 15 },
/* 156  */  { false, 12, 12 },
/* 157  */  { false, 13, 13 },
/* 158  */  { false, 14, 14 },
/* 159  */  { false, 15, 15 },
/* 160  */  { false, 12, 12 },
/* 161  */  { false, 13, 13 },
/* 162  */  { false, 14, 14 },
/* 163  */  { false, 15, 15 },
/* 164  */  { false, 12, 12 },
/* 165  */  { false, 13, 13 },
/* 166  */  { false, 14, 14 },
/* 167  */  { false, 15, 15 },
/* 168  */  { false, 12, 12 },
/* 169  */  { false, 13, 13 },
/* 170  */  { false, 14, 14 },
/* 171  */  { false, 15, 15 },
/* 172  */  { false, 12, 12 },
/* 173  */  { false, 13, 13 },
/* 174  */  { false, 14, 14 },
/* 175  */  { false, 15, 15 },
/* 176  */  { false, 12, 12 },
/* 177  */  { false, 13, 13 },
/* 178  */  { false, 14, 14 },
/* 179  */  { false, 15, 15 },
/* 180  */  { false, 12, 12 },
/* 181  */  { false, 13, 13 },
/* 182  */  { false, 14, 14 },
/* 183  */  { false, 15, 15 },
/* 184  */  { false, 12, 12 },
/* 185  */  { false, 13, 13 },
/* 186  */  { false, 14, 14 },
/* 187  */  { false, 15, 15 },
/* 188  */  { false, 12, 12 },
/* 189  */  { false, 13, 13 },
/* 190 */   { false, 14, 14 },
/* 191 */   { false, 15, 15 },
/* 192 */   { false, 12, 12 },
/* 193 */   { false, 13, 13 },
/* 194 */   { false, 14, 14 },
/* 195 */   { false, 15, 15 },
/* 196 */   { false, 12, 12 },
/* 197 */   { false, 13, 13 },
/* 198  */  { false, 14, 14 },
/* 199  */  { false, 15, 15 },

/* 200  */   { false, 16, 16 },
/* 201  */   { false, 17, 17 },
/* 202  */   { false, 18, 18 },
/* 203  */   { false, 19, 19 },
/* 204  */   { false, 20, 20 },
/* 205  */   { false, 21, 21 },
/* 206  */   { false, 22, 22 },
/* 207  */   { false, 23, 23 },
/* 208  */   { false, 24, 24 },
/* 209  */   { false, 25, 25 },

/* 210  */   { false, 26, 26 },
/* 211  */   { false, 27, 27 },
/* 212  */   { false, 28, 28 },
/* 213  */   { false, 29, 29 },
/* 214  */   { false, 30, 30 },
/* 215  */   { false, 31, 31 },
/* 216  */   { false, 44, 44 },
/* 217  */   { false, 45, 45 },
/* 218  */   { false, 46, 46 },
/* 219  */   { false, 47, 47 },

/* 220  */   { false, 48, 48 },
/* 221  */   { false, 49, 49 },
/* 222  */   { false, 50, 50 },
/* 223  */   { false, 51, 51 },
/* 224  */   { false, 52, 52 },
/* 225  */   { false, 53, 53 },
/* 226  */   { false, 54, 54 },
/* 227  */   { false, 55, 55 },
/* 228  */   { false, 56, 56 },
/* 229  */   { false, 57, 57 },
/* 230  */   { false, 58, 58 },
/* 231  */   { false, 59, 59 },
/* 232  */   { false, 56, 56 },
/* 233  */   { false, 57, 57 },
/* 234  */   { false, 58, 58 },
/* 235  */   { false, 59, 59 },
/* 236  */   { false, 56, 56 },
/* 237  */   { false, 57, 57 },
/* 238  */   { false, 58, 58 },
/* 239  */   { false, 59, 59 },
/* 240  */   { false, 56, 56 },
/* 241  */   { false, 57, 57 },
/* 242  */   { false, 58, 58 },
/* 243  */   { false, 59, 59 },
/* 244  */   { false, 56, 56 },
/* 245  */   { false, 57, 57 },
/* 246  */   { false, 58, 58 },
/* 247  */   { false, 59, 59 },
/* 248  */   { false, 56, 56 },
/* 249  */   { false, 57, 57 },
/* 250  */   { false, 58, 58 },
/* 251  */   { false, 59, 59 },
/* 252  */   { false, 56, 56 },
/* 253  */   { false, 57, 57 },
/* 254  */   { false, 58, 58 },
/* 255  */   { false, 59, 59 },
/* 256  */   { false, 56, 56 },
/* 257  */   { false, 57, 57 },
/* 258  */   { false, 58, 58 },
/* 259  */   { false, 59, 59 },
/* 260  */   { false, 56, 56 },
/* 261  */   { false, 57, 57 },
/* 262  */   { false, 58, 58 },
/* 263  */   { false, 59, 59 },
/* 264  */   { false, 56, 56 },
/* 265  */   { false, 57, 57 },
/* 266  */   { false, 58, 58 },
/* 267  */   { false, 59, 59 },
/* 268  */   { false, 56, 56 },
/* 269  */   { false, 57, 57 },
/* 270  */   { false, 58, 58 },
/* 271  */   { false, 59, 59 },
/* 272  */   { false, 56, 56 },
/* 273  */   { false, 57, 57 },
/* 274  */   { false, 58, 58 },
/* 275  */   { false, 59, 59 },
/* 276  */   { false, 56, 56 },
/* 277  */   { false, 57, 57 },
/* 278  */   { false, 58, 58 },
/* 279  */   { false, 59, 59 },
/* 280  */   { false, 56, 56 },
/* 281  */   { false, 57, 57 },
/* 282  */   { false, 58, 58 },
/* 283  */   { false, 59, 59 },
/* 284  */   { false, 56, 56 },
/* 285  */   { false, 57, 57 },
/* 286  */   { false, 58, 58 },
/* 287  */   { false, 59, 59 },
/* 288  */   { false, 56, 56 },
/* 289  */   { false, 57, 57 },
/* 290 */    { false, 58, 58 },
/* 291 */    { false, 59, 59 },
/* 292 */    { false, 56, 56 },
/* 293 */    { false, 57, 57 },
/* 294 */    { false, 58, 58 },
/* 295 */    { false, 59, 59 },
/* 296 */    { false, 56, 56 },
/* 297 */    { false, 57, 57 },
/* 298  */   { false, 58, 58 },
/* 299  */   { false, 59, 59 },
/* 300  */   { false, 56, 56 },
/* 301  */   { false, 57, 57 },
/* 302  */   { false, 58, 58 },
/* 303  */   { false, 59, 59 },
/* 304  */   { false, 56, 56 },
/* 305  */   { false, 57, 57 },
/* 306  */   { false, 58, 58 },
/* 307  */   { false, 59, 59 },
/* 308  */   { false, 56, 56 },
/* 309  */   { false, 57, 57 },
/* 310  */   { false, 58, 58 },
/* 311  */   { false, 59, 59 },
/* 312  */   { false, 56, 56 },
/* 313  */   { false, 57, 57 },
/* 314  */   { false, 58, 58 },
/* 315  */   { false, 59, 59 },
/* 316  */   { false, 56, 56 },
/* 317  */   { false, 57, 57 },
/* 318  */   { false, 58, 58 },
/* 319  */   { false, 59, 59 },
/* 320  */   { false, 56, 56 },
/* 321  */   { false, 57, 57 },
/* 322  */   { false, 58, 58 },
/* 323  */   { false, 59, 59 },
/* 324  */   { false, 56, 56 },
/* 325  */   { false, 57, 57 },
/* 326  */   { false, 58, 58 },
/* 327  */   { false, 59, 59 },
/* 328  */   { false, 56, 56 },
/* 329  */   { false, 57, 57 },
/* 330  */   { false, 58, 58 },
/* 331  */   { false, 59, 59 },
/* 332  */   { false, 56, 56 },
/* 333  */   { false, 57, 57 },
/* 334  */   { false, 58, 58 },
/* 335  */   { false, 59, 59 },
/* 336  */   { false, 56, 56 },
/* 337  */   { false, 57, 57 },
/* 338  */   { false, 58, 58 },
/* 339  */   { false, 59, 59 },
/* 340  */   { false, 56, 56 },
/* 341  */   { false, 57, 57 },
/* 342  */   { false, 58, 58 },
/* 343  */   { false, 59, 59 },
/* 344  */   { false, 56, 56 },
/* 345  */   { false, 57, 57 },
/* 346  */   { false, 58, 58 },
/* 347  */   { false, 59, 59 },
/* 348  */   { false, 56, 56 },
/* 349  */   { false, 57, 57 },
/* 350  */   { false, 58, 58 },
/* 351  */   { false, 59, 59 },
/* 352  */   { false, 56, 56 },
/* 353  */   { false, 57, 57 },
/* 354  */   { false, 58, 58 },
/* 355  */   { false, 59, 59 },
/* 356  */   { false, 56, 56 },
/* 357  */   { false, 57, 57 },
/* 358  */   { false, 58, 58 },
/* 359  */   { false, 59, 59 },
/* 360  */   { false, 56, 56 },
/* 361  */   { false, 57, 57 },
/* 362  */   { false, 58, 58 },
/* 363  */   { false, 59, 59 },
/* 364  */   { false, 56, 56 },
/* 365  */   { false, 57, 57 },
/* 366  */   { false, 58, 58 },
/* 367  */   { false, 59, 59 },
/* 368  */   { false, 56, 56 },
/* 369  */   { false, 57, 57 },
/* 370  */   { false, 58, 58 },
/* 371  */   { false, 59, 59 },
/* 372  */   { false, 56, 56 },
/* 373  */   { false, 57, 57 },
/* 374  */   { false, 58, 58 },
/* 375  */   { false, 59, 59 },
/* 376  */   { false, 56, 56 },
/* 377  */   { false, 57, 57 },
/* 378  */   { false, 58, 58 },
/* 379  */   { false, 59, 59 },
/* 380  */   { false, 56, 56 },
/* 381  */   { false, 57, 57 },
/* 382  */   { false, 58, 58 },
/* 383  */   { false, 59, 59 },
/* 384  */   { false, 56, 56 },
/* 385  */   { false, 57, 57 },
/* 386  */   { false, 58, 58 },
/* 387  */   { false, 59, 59 },
/* 388  */   { false, 56, 56 },
/* 389  */   { false, 57, 57 },
/* 390 */    { false, 58, 58 },
/* 391 */    { false, 59, 59 },
/* 392 */    { false, 56, 56 },
/* 393 */    { false, 57, 57 },
/* 394 */    { false, 58, 58 },
/* 395 */    { false, 59, 59 },
/* 396 */    { false, 56, 56 },
/* 397 */    { false, 57, 57 },
/* 398  */   { false, 58, 58 },
/* 399  */   { false, 59, 59 },
/* 400  */   { false, 56, 56 },
/* 401  */   { false, 57, 57 },
/* 402  */   { false, 58, 58 },
/* 403  */   { false, 59, 59 },
/* 404  */   { false, 56, 56 },
/* 405  */   { false, 57, 57 },
/* 406  */   { false, 58, 58 },
/* 407  */   { false, 59, 59 },
/* 408  */   { false, 56, 56 },
/* 409  */   { false, 57, 57 },
/* 410  */   { false, 58, 58 },
/* 411  */   { false, 59, 59 },
/* 412  */   { false, 56, 56 },
/* 413  */   { false, 57, 57 },
/* 414  */   { false, 58, 58 },
/* 415  */   { false, 59, 59 },
/* 416  */   { false, 56, 56 },
/* 417  */   { false, 57, 57 },
/* 418  */   { false, 58, 58 },
/* 419  */   { false, 59, 59 },
/* 420  */   { false, 56, 56 },
/* 421  */   { false, 57, 57 },
/* 422  */   { false, 58, 58 },
/* 423  */   { false, 59, 59 },
/* 424  */   { false, 60, 60 },
/* 425  */   { false, 61, 61 },
/* 426  */   { false, 62, 62 },
/* 427  */   { false, 63, 63 },
/* 428  */   { false, 64, 64 },
/* 429  */   { false, 65, 65 },

/* 430  */   { false, 66, 66 },
/* 431  */   { false, 67, 67 },
/* 432  */   { false, 72, 72 },
/* 433  */   { false, 73, 73 },
/* 434  */   { false, 74, 74 },
/* 435  */   { false, 75, 75 },
/* 436  */   { false, 72, 72 },
/* 437  */   { false, 73, 73 },
/* 438  */   { false, 74, 74 },
/* 439  */   { false, 75, 75 },
/* 440  */   { false, 72, 72 },
/* 441  */   { false, 73, 73 },
/* 442  */   { false, 74, 74 },
/* 443  */   { false, 75, 75 },
/* 444  */   { false, 72, 72 },
/* 445  */   { false, 73, 73 },
/* 446  */   { false, 74, 74 },
/* 447  */   { false, 75, 75 },
/* 448  */   { false, 72, 72 },
/* 449  */   { false, 73, 73 },
/* 450  */   { false, 74, 74 },
/* 451  */   { false, 75, 75 },
/* 452  */   { false, 72, 72 },
/* 453  */   { false, 73, 73 },
/* 454  */   { false, 74, 74 },
/* 455  */   { false, 75, 75 },
/* 456  */   { false, 72, 72 },
/* 457  */   { false, 73, 73 },
/* 458  */   { false, 74, 74 },
/* 459  */   { false, 75, 75 },
/* 460  */   { false, 72, 72 },
/* 461  */   { false, 73, 73 },
/* 462  */   { false, 74, 74 },
/* 463  */   { false, 75, 75 },
/* 464  */   { false, 72, 72 },
/* 465  */   { false, 73, 73 },
/* 466  */   { false, 74, 74 },
/* 467  */   { false, 75, 75 },
/* 468  */   { false, 72, 72 },
/* 469  */   { false, 73, 73 },
/* 470  */   { false, 74, 74 },
/* 471  */   { false, 75, 75 },
/* 472  */   { false, 72, 72 },
/* 473  */   { false, 73, 73 },
/* 474  */   { false, 74, 74 },
/* 475  */   { false, 75, 75 },
/* 476  */   { false, 72, 72 },
/* 477  */   { false, 73, 73 },
/* 478  */   { false, 74, 74 },
/* 479  */   { false, 75, 75 },
/* 480  */   { false, 72, 72 },
/* 481  */   { false, 73, 73 },
/* 482  */   { false, 74, 74 },
/* 483  */   { false, 75, 75 },
/* 484  */   { false, 72, 72 },
/* 485  */   { false, 73, 73 },
/* 486  */   { false, 74, 74 },
/* 487  */   { false, 75, 75 },
/* 488  */   { false, 72, 72 },
/* 489  */   { false, 73, 73 },
/* 490 */    { false, 74, 74 },
/* 491 */    { false, 75, 75 },
/* 492 */    { false, 72, 72 },
/* 493 */    { false, 73, 73 },
/* 494 */    { false, 74, 74 },
/* 495 */    { false, 75, 75 },
/* 496 */    { false, 72, 72 },
/* 497 */    { false, 73, 73 },
/* 498  */   { false, 74, 74 },
/* 499  */   { false, 75, 75 },
/* 500  */   { false, 72, 72 },
/* 501  */   { false, 73, 73 },
/* 502  */   { false, 74, 74 },
/* 503  */   { false, 75, 75 },
/* 504  */   { false, 72, 72 },
/* 505  */   { false, 73, 73 },
/* 506  */   { false, 74, 74 },
/* 507  */   { false, 75, 75 },
/* 508  */   { false, 72, 72 },
/* 509  */   { false, 73, 73 },
/* 510  */   { false, 74, 74 },
/* 511  */   { false, 75, 75 },
/* 512  */   { false, 72, 72 },
/* 513  */   { false, 73, 73 },
/* 514  */   { false, 74, 74 },
/* 515  */   { false, 75, 75 },
/* 516  */   { false, 72, 72 },
/* 517  */   { false, 73, 73 },
/* 518  */   { false, 74, 74 },
/* 519  */   { false, 75, 75 },
/* 520  */   { false, 72, 72 },
/* 521  */   { false, 73, 73 },
/* 522  */   { false, 74, 74 },
/* 523  */   { false, 75, 75 },
/* 524  */   { false, 72, 72 },
/* 525  */   { false, 73, 73 },
/* 526  */   { false, 74, 74 },
/* 527  */   { false, 75, 75 },
/* 528  */   { false, 72, 72 },
/* 529  */   { false, 73, 73 },
/* 530  */   { false, 74, 74 },
/* 531  */   { false, 75, 75 },
/* 532  */   { false, 72, 72 },
/* 533  */   { false, 73, 73 },
/* 534  */   { false, 74, 74 },
/* 535  */   { false, 75, 75 },
/* 536  */   { false, 72, 72 },
/* 537  */   { false, 73, 73 },
/* 538  */   { false, 74, 74 },
/* 539  */   { false, 75, 75 },
/* 540  */   { false, 72, 72 },
/* 541  */   { false, 73, 73 },
/* 542  */   { false, 74, 74 },
/* 543  */   { false, 75, 75 },
/* 544  */   { false, 72, 72 },
/* 545  */   { false, 73, 73 },
/* 546  */   { false, 74, 74 },
/* 547  */   { false, 75, 75 },
/* 548  */   { false, 72, 72 },
/* 549  */   { false, 73, 73 },
/* 550  */   { false, 74, 74 },
/* 551  */   { false, 75, 75 },
/* 552  */   { false, 72, 72 },
/* 553  */   { false, 73, 73 },
/* 554  */   { false, 74, 74 },
/* 555  */   { false, 75, 75 },
/* 556  */   { false, 72, 72 },
/* 557  */   { false, 73, 73 },
/* 558  */   { false, 74, 74 },
/* 559  */   { false, 75, 75 },
/* 560  */   { false, 72, 72 },
/* 561  */   { false, 73, 73 },
/* 562  */   { false, 74, 74 },
/* 563  */   { false, 75, 75 },
/* 564  */   { false, 72, 72 },
/* 565  */   { false, 73, 73 },
/* 566  */   { false, 74, 74 },
/* 567  */   { false, 75, 75 },
/* 568  */   { false, 72, 72 },
/* 569  */   { false, 73, 73 },
/* 570  */   { false, 74, 74 },
/* 571  */   { false, 75, 75 },
/* 572  */   { false, 72, 72 },
/* 573  */   { false, 73, 73 },
/* 574  */   { false, 74, 74 },
/* 575  */   { false, 75, 75 },
/* 576  */   { false, 72, 72 },
/* 577  */   { false, 73, 73 },
/* 578  */   { false, 74, 74 },
/* 579  */   { false, 75, 75 },
/* 580  */   { false, 72, 72 },
/* 581  */   { false, 73, 73 },
/* 582  */   { false, 74, 74 },
/* 583  */   { false, 75, 75 },
/* 584  */   { false, 72, 72 },
/* 585  */   { false, 73, 73 },
/* 586  */   { false, 74, 74 },
/* 587  */   { false, 75, 75 },
/* 588  */   { false, 72, 72 },
/* 589  */   { false, 73, 73 },
/* 590 */    { false, 74, 74 },
/* 591 */    { false, 75, 75 },
/* 592 */    { false, 72, 72 },
/* 593 */    { false, 73, 73 },
/* 594 */    { false, 74, 74 },
/* 595 */    { false, 75, 75 },
/* 596 */    { false, 72, 72 },
/* 597 */    { false, 73, 73 },
/* 598  */   { false, 74, 74 },
/* 599  */   { false, 75, 75 },
/* 600  */   { false, 72, 72 },
/* 601  */   { false, 73, 73 },
/* 602  */   { false, 74, 74 },
/* 603  */   { false, 75, 75 },
/* 604  */   { false, 72, 72 },
/* 605  */   { false, 73, 73 },
/* 606  */   { false, 74, 74 },
/* 607  */   { false, 75, 75 },
/* 608  */   { false, 72, 72 },
/* 609  */   { false, 73, 73 },
/* 610  */   { false, 74, 74 },
/* 611  */   { false, 75, 75 },
/* 612  */   { false, 72, 72 },
/* 613  */   { false, 73, 73 },
/* 614  */   { false, 74, 74 },
/* 615  */   { false, 75, 75 },
/* 616  */   { false, 72, 72 },
/* 617  */   { false, 73, 73 },
/* 618  */   { false, 74, 74 },
/* 619  */   { false, 75, 75 },
/* 620  */   { false, 72, 72 },
/* 621  */   { false, 73, 73 },
/* 622  */   { false, 74, 74 },
/* 623  */   { false, 75, 75 },
/* 624  */   { false, 72, 72 },
/* 625  */   { false, 73, 73 },
/* 626  */   { false, 74, 74 },
/* 627  */   { false, 75, 75 },
/* 628  */   { false, 76, 76 },
/* 629  */   { false, 77, 77 },
/* 630  */   { false, 78, 78 },
/* 631  */   { false, 79, 79 },
/* 632  */   { false, 80, 80 },
/* 633  */   { false, 81, 81 },
/* 634  */   { false, 82, 82 },
/* 635  */   { false, 83, 83 },
/* 636  */   { false, 84, 84 },
/* 637  */   { false, 85, 85 },
/* 638  */   { false, 86, 86 },
/* 639  */   { false, 87, 87 },
/* 640  */   { false, 88, 88 },
/* 641  */   { false, 89, 89 },
/* 642  */   { false, 90, 90 },
/* 643  */   { false, 91, 91 },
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
  XSGenericPatXref xref;

  cout << "XS_GENERIC_PATTERN_XREF_TEST" << endl;

  // fill in the GenericExp xref data

  for (int gexp_index = 0; gexp_index < EV_DIM(generic_exp_xref); gexp_index++)
  {
    xref.AddGenericExpEntry(generic_exp_xref[gexp_index].orig_addr, generic_exp_xref[gexp_index].new_end_addr);
  }

  // fill the Xref with the Generic/CPM/DPM entries

  for (int xindex = 0; xindex < EV_DIM(generic_xref); xindex++)
  {
    xref.AddGenericCpmDpmEntry(generic_xref[xindex].generic_addr, generic_xref[xindex].dpm_addr, generic_xref[xindex].cpm_addr);
  }

  xref.SetNumDpmVectors(18);

  // fill in the CpmVirtRpt xref data

  for (int cvrt_index = 0; cvrt_index < EV_DIM(cpm_vrpt_xref); cvrt_index++)
  {
    xref.AddCpmVRptEntry(cpm_vrpt_xref[cvrt_index].orig_addr, cpm_vrpt_xref[cvrt_index].new_end_addr);
  }

  // fill in the DpmVirtRpt xref data

  for (int dvrt_index = 0; dvrt_index < EV_DIM(dpm_vrpt_xref); dvrt_index++)
  {
    xref.AddDpmVRptEntry(dpm_vrpt_xref[dvrt_index].orig_addr, dpm_vrpt_xref[dvrt_index].new_end_addr);
  }

  // test the xref Gerneric ->Cpm/Dpm

  for (int gindex = 0; gindex < EV_DIM(generic_to_cpmdpm_lookup); gindex++)
    {
      bool cpm = false;
      bool single_loc = false;
      int dest_start, dest_end = 0;
      single_loc = xref.GetDestAddr(gindex, cpm, dest_start, dest_end);
      CHECK(cpm == generic_to_cpmdpm_lookup[gindex].cpm_address);
      CHECK(dest_start == generic_to_cpmdpm_lookup[gindex].start);
      CHECK(dest_end == generic_to_cpmdpm_lookup[gindex].end);
      CHECK(single_loc == (generic_to_cpmdpm_lookup[gindex].start == generic_to_cpmdpm_lookup[gindex].end));
    }

  // test the xref convert DPM address to generic location
  for (int dpm_index = 0; dpm_index < EV_DIM(dpm_vtlrpt_to_generic); dpm_index++)
    {
      int orig_start_addr = 0;
      int orig_end_addr = 0;
      bool single_loc = false;
      single_loc = xref.GetOrigAddr(dpm_index, false, orig_start_addr, orig_end_addr);
      CHECK(single_loc == (dpm_vtlrpt_to_generic[dpm_index].start == dpm_vtlrpt_to_generic[dpm_index].end));
      CHECK(orig_start_addr == dpm_vtlrpt_to_generic[dpm_index].start);
      CHECK(orig_end_addr == dpm_vtlrpt_to_generic[dpm_index].end);
    }

  // test the xref convert CPM address to generic location
  for (int cindex = 0; cindex < EV_DIM(cpm_vtlrpt_to_generic); cindex++)
    {
      int orig_start_addr = 0;
      int orig_end_addr = 0;
      bool single_loc = false;
      single_loc = xref.GetOrigAddr(cindex, true, orig_start_addr, orig_end_addr);
      CHECK(single_loc == (cpm_vtlrpt_to_generic[cindex].start == cpm_vtlrpt_to_generic[cindex].end));
      CHECK(orig_start_addr == cpm_vtlrpt_to_generic[cindex].start);
      CHECK(orig_end_addr == cpm_vtlrpt_to_generic[cindex].end);
    }
}


//-----------------------------------------------------------------------------
//
//  TEST: XS_GENERIC_PATTERN_XREF_TEST_X4
//
//  Description:
//
//  Test the operation of the XSGenericPatXref object in by 4 mode.
//
//-----------------------------------------------------------------------------

TEST(XS_GENERIC_PATTERN_XREF_TEST_X4)
{
  XSGenericPatXref xref(4);

  cout << "XS_GENERIC_PATTERN_XREF_TEST_X4" << endl;

  // fill in the GenericExp xref data
  for (int gexp_index = 0; gexp_index < EV_DIM(generic_evX4_exp_xref); gexp_index++)
    xref.AddGenericExpEntry(generic_evX4_exp_xref[gexp_index].orig_addr, generic_evX4_exp_xref[gexp_index].new_end_addr);

  // fill the Xref with the Generic/CPM/DPM entries
  for (int xindex = 0; xindex < EV_DIM(generic_evX4_xref); xindex++)
    xref.AddGenericCpmDpmEntry(generic_evX4_xref[xindex].generic_addr, generic_evX4_xref[xindex].dpm_addr, generic_evX4_xref[xindex].cpm_addr);
  xref.SetNumDpmVectors(17);

  // fill in the CpmVirtRpt xref data
  for (int cvrt_index = 0; cvrt_index < EV_DIM(cpm_evX4_vrpt_xref); cvrt_index++)
    xref.AddCpmVRptEntry(cpm_evX4_vrpt_xref[cvrt_index].orig_addr, cpm_evX4_vrpt_xref[cvrt_index].new_end_addr);

  // fill in the DpmVirtRpt xref data
  for (int dvrt_index = 0; dvrt_index < EV_DIM(dpm_evX4_vrpt_xref); dvrt_index++)
    xref.AddDpmVRptEntry(dpm_evX4_vrpt_xref[dvrt_index].orig_addr, dpm_evX4_vrpt_xref[dvrt_index].new_end_addr);

  // test the xref Gerneric ->Cpm/Dpm
  for (int gindex = 0; gindex < EV_DIM(generic_evX4_to_cpmdpm_lookup); gindex++)
    {
      bool cpm = false;
      bool single_loc = false;
      int dest_start, dest_end = 0;
      single_loc = xref.GetDestAddr(gindex, cpm, dest_start, dest_end);
      CHECK(cpm == generic_evX4_to_cpmdpm_lookup[gindex].cpm_address);
      CHECK(dest_start == generic_evX4_to_cpmdpm_lookup[gindex].start);
      CHECK(dest_end == generic_evX4_to_cpmdpm_lookup[gindex].end);
      CHECK(single_loc == (generic_evX4_to_cpmdpm_lookup[gindex].start == generic_evX4_to_cpmdpm_lookup[gindex].end));
    }


  // test the xref convert CPM address to generic location
  for (int cindex = 0; cindex < EV_DIM(cpm_evX4_vtlrpt_to_generic); cindex++)
    {
      int orig_start_addr = 0;
      int orig_end_addr = 0;
      bool single_loc = false;
      single_loc = xref.GetOrigAddr(cindex, true, orig_start_addr, orig_end_addr);
      CHECK(single_loc == (cpm_evX4_vtlrpt_to_generic[cindex].start == cpm_evX4_vtlrpt_to_generic[cindex].end));
      CHECK(orig_start_addr == cpm_evX4_vtlrpt_to_generic[cindex].start);
      CHECK(orig_end_addr == cpm_evX4_vtlrpt_to_generic[cindex].end);
    }

  // test the xref convert CPM address to generic location
  for (int dindex = 0; dindex < EV_DIM(dpm_evX4_vtlrpt_to_generic); dindex++)
    {
      int orig_start_addr = 0;
      int orig_end_addr = 0;
      bool single_loc = false;
      single_loc = xref.GetOrigAddr(dindex, false, orig_start_addr, orig_end_addr);
      CHECK(single_loc == (dpm_evX4_vtlrpt_to_generic[dindex].start == dpm_evX4_vtlrpt_to_generic[dindex].end));
      CHECK(orig_start_addr == dpm_evX4_vtlrpt_to_generic[dindex].start);
      CHECK(orig_end_addr == dpm_evX4_vtlrpt_to_generic[dindex].end);
    }
}


//-----------------------------------------------------------------------------
//
//  TEST: XS_GENERIC_TO_CPM_DPM_XREF_TEST
//
//  Description:
//
//  Test the operation of the XSGenericToCpmDpmXref object.
//
//-----------------------------------------------------------------------------

TEST(XS_GENERIC_TO_CPM_DPM_XREF_TEST)
{
  XSGenericToCpmDpmXref xref;

  cout << "XS_GENERIC_TO_CPM_DPM_XREF_TEST" << endl;

  // fill the Xref with the Generic/CPM/DPM entries
  for (int xindex = 0; xindex < EV_DIM(generic_xref); xindex++)
    xref.AddGenericEntry(generic_xref[xindex].generic_addr, generic_xref[xindex].dpm_addr, generic_xref[xindex].cpm_addr);

  xref.SetNumDpmVectors(18);

  // test the xref Gerneric ->Cpm/Dpm
  for (int gindex = 0; gindex < EV_DIM(generic_to_dest_lookup); gindex++)
    {
      bool cpm = false;
      bool single_loc = false;
      int dest_start, dest_end = 0;
      single_loc = xref.GetDestAddr(gindex, cpm, dest_start, dest_end);
      CHECK(cpm == generic_to_dest_lookup[gindex].cpm_address);
      CHECK(dest_start == generic_to_dest_lookup[gindex].address);
      CHECK(dest_end == generic_to_dest_lookup[gindex].address);
      CHECK(single_loc == true);
    }

  // test the xref convert DPM address to generic location
  for (int dpm_index = 0; dpm_index < EV_DIM(dpm_to_generic); dpm_index++)
    {
      int orig_start_addr = 0;
      int orig_end_addr = 0;
      bool single_loc = false;
      single_loc = xref.GetOrigAddr(dpm_index, false, orig_start_addr, orig_end_addr);
      CHECK(single_loc == (dpm_to_generic[dpm_index].start == dpm_to_generic[dpm_index].end));
      CHECK(orig_start_addr == dpm_to_generic[dpm_index].start);
      CHECK(orig_end_addr == dpm_to_generic[dpm_index].end);
    }

  // test the xref convert CPM address to generic location
  for (int cindex = 0; cindex < EV_DIM(cpm_to_generic); cindex++)
    {
      int orig_start_addr = 0;
      int orig_end_addr = 0;
      bool single_loc = false;
      single_loc = xref.GetOrigAddr(cindex, true, orig_start_addr, orig_end_addr);
      CHECK(single_loc == (cpm_to_generic[cindex].start == cpm_to_generic[cindex].end));
      CHECK(orig_start_addr == cpm_to_generic[cindex].start);
      CHECK(orig_end_addr == cpm_to_generic[cindex].end);
    }
}

//-----------------------------------------------------------------------------
//
//  TEST: XS_GENERIC_PAT_XREF_SERIALIZE_DESERIALIZE_TEST
//
//  Description:
//
//  Test Serialization and Deserialization for the XSGenericPatXref object.
//
//-----------------------------------------------------------------------------

TEST(XS_XREF_SERIALIZE_DESERIALIZE_TEST)
{
    cout << "XS_XREF_SERIALIZE_DESERIALIZE_TEST" << endl;

    // fill the TSPatternAddrXref with GenericExp xref data

    TSPatternAddrXref patAddrXref(true);

    for (int gexp_index = 0; gexp_index < EV_DIM(generic_exp_xref); gexp_index++)
    {
      patAddrXref.AddEntry(generic_exp_xref[gexp_index].orig_addr, 0, generic_exp_xref[gexp_index].new_end_addr);
    }

    // Test XSGenericToCpmDpmXref

    IntVector patAddrXrefVector;
    patAddrXref.Serialize(patAddrXrefVector);
    CHECK_EQUAL(patAddrXrefVector.size(), patAddrXref.GetSerializedSize());
    int type = patAddrXrefVector[0];
    CHECK_EQUAL(type, XREF_TYPE_TS_PATTERN_ADDR_XREF);
    int size = patAddrXrefVector[1];
    CHECK_EQUAL(size, patAddrXref.GetSerializedSize());

    TSPatternAddrXref patAddrXrefPrime(true);
    CHECK(patAddrXrefPrime.Deserialize(patAddrXrefVector) != 0);

    IntVector patAddrXrefPrimeVector;
    patAddrXrefPrime.Serialize(patAddrXrefPrimeVector);

    CHECK(patAddrXrefVector ==  patAddrXrefPrimeVector);
    CHECK_INT_VECTOR_EQUAL(patAddrXrefVector, patAddrXrefPrimeVector);

    // fill the XSGenericToCpmDpmXref with the Generic/CPM/DPM entries

    XSGenericToCpmDpmXref cpmToDpmXref;

    for (int xindex = 0; xindex < EV_DIM(generic_xref); xindex++)
    {
      cpmToDpmXref.AddGenericEntry(generic_xref[xindex].generic_addr, generic_xref[xindex].dpm_addr, generic_xref[xindex].cpm_addr);
    }

    cpmToDpmXref.SetNumDpmVectors(18);

    // Test XSGenericToCpmDpmXref

    IntVector cpmToDpmXrefVector;
    cpmToDpmXref.Serialize(cpmToDpmXrefVector);
    CHECK_EQUAL(cpmToDpmXrefVector.size(), cpmToDpmXref.GetSerializedSize());
    type = cpmToDpmXrefVector[0];
    CHECK_EQUAL(type, XREF_TYPE_XS_GENERIC_TO_CPM_DPM_XREF);
    size = cpmToDpmXrefVector[1];
    CHECK_EQUAL(size, cpmToDpmXref.GetSerializedSize());

    XSGenericToCpmDpmXref cpmToDpmXrefPrime;
    CHECK(cpmToDpmXrefPrime.Deserialize(cpmToDpmXrefVector) != 0);

    IntVector cpmToDpmXrefPrimeVector;
    cpmToDpmXrefPrime.Serialize(cpmToDpmXrefPrimeVector);

    CHECK(cpmToDpmXrefVector == cpmToDpmXrefPrimeVector);
    CHECK_INT_VECTOR_EQUAL(cpmToDpmXrefVector, cpmToDpmXrefPrimeVector);


    // Fill the XSGenericPatXref

    XSGenericPatXref genericXref;

    // fill in the GenericExp xref data

    for (int gexp_index = 0; gexp_index < EV_DIM(generic_exp_xref); gexp_index++)
    {
      genericXref.AddGenericExpEntry(generic_exp_xref[gexp_index].orig_addr, generic_exp_xref[gexp_index].new_end_addr);
    }

    // fill the Xref with the Generic/CPM/DPM entries

    for (int xindex = 0; xindex < EV_DIM(generic_xref); xindex++)
    {
      genericXref.AddGenericCpmDpmEntry(generic_xref[xindex].generic_addr, generic_xref[xindex].dpm_addr, generic_xref[xindex].cpm_addr);
    }

    genericXref.SetNumDpmVectors(18);

    // fill in the CpmVirtRpt xref data

    for (int cvrt_index = 0; cvrt_index < EV_DIM(cpm_vrpt_xref); cvrt_index++)
    {
      genericXref.AddCpmVRptEntry(cpm_vrpt_xref[cvrt_index].orig_addr, cpm_vrpt_xref[cvrt_index].new_end_addr);
    }

    // fill in the DpmVirtRpt xref data

    for (int dvrt_index = 0; dvrt_index < EV_DIM(dpm_vrpt_xref); dvrt_index++)
    {
      genericXref.AddDpmVRptEntry(dpm_vrpt_xref[dvrt_index].orig_addr, dpm_vrpt_xref[dvrt_index].new_end_addr);
    }

    // Test XSGenericPatXref object

    IntVector genericXrefVector;
    genericXref.Serialize(genericXrefVector);
    CHECK_EQUAL(genericXrefVector.size(), genericXref.GetSerializedSize());
    type = genericXrefVector[0];
    CHECK_EQUAL(type, XREF_TYPE_XS_GENERIC_PAT_XREF);
    size = genericXrefVector[1];
    CHECK_EQUAL(size, genericXref.GetSerializedSize());

    XSGenericPatXref genericXrefPrime(1);
    CHECK(genericXrefPrime.Deserialize(genericXrefVector) != 0);

    IntVector genericXrefPrimeVector;
    genericXrefPrime.Serialize(genericXrefPrimeVector);

    CHECK(genericXrefVector == genericXrefPrimeVector);
    CHECK_INT_VECTOR_EQUAL(genericXrefVector, genericXrefPrimeVector);
}

SIMPLE_RUN_ALL();


