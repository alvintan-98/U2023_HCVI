////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//          Confidential and Proprietary.  Copyright 1993 by LTX,                 //
//                         San Jose, California.                                  //
//  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                         All Rights Reserved.                                   //
//                                                                                //
//    LTX reserves all rights, title and interest with respect to copying,        //
//    modification or the distribution of such software programs and associated   //
//    documentation.                                                              //
//                                                                                //
////////////////////////////////////////////////////////////////////////////////////
//
// tseq_init.hxx
//
// History:
//   9/05/93 -mpb- Created.
//   9/14/93 -mpb- Made latest corrections.
//  10/01/93 -mpb- More corrections for Mike D.
//   2/08/94 -mpb- Moved TGEN and FAILEN signals back one cycle in shutdown sequence
//                 per Tim A.
//   2/10/94 -mpb- Added D50 specific code.
//   2/28/94 -mpb- Changed around the D50 arrays to more closely match the D100.
//   3/03/94 -mpb- More D50 adjustments.
//  03-03-94 -JNN- D50 Change: Moved EnableA up two vectors.
//   3/07/94 -mpb- D50 Change: Moved startup EnableG down two.
//   3/09/94 -mpb- D50 Changes: Moved startup EnableG from 0x57 to 0x58.
//                              Moved shutdown EnableG from 0x2E to 0x2F. 
//   3/11/94 -mpb- D50 Change: Moved startup WCAEnable from 0x38 to 0x3A.
//   3/15/94 -mpb- D50 Change: Moved startup WCAEnable back from 0x3A to 0x38.
//   3/17/94 -mpb- D100 Changes: Added more vectors to end of startup and shutdown.
//                 Both: Corrected some vector comments.
//   3/22/94 -mpb- D100 Change: Moved shutdown EnableD forward to match with EnableA.
//   3/25/94 -mpb- D50 Changes: Moved startup EnableG from 0x58 to 0x59
//                              Moved shutdown TGEN from 0xE to 0xD and FAILEN from
//                              0x1D to 0x1C.
//   4/05/94 -mpb- D50 Change: Moved startup WCAEnable from 0x38 to 0x39.
//   4/27/94 -mpb- D50 Changes: Moved startup WCAEnable from 0x39 to 0x3A.
//                              Moved shutdown WCAEnable from 0x10 to 0x11.
//  07-19-94 -JNN- Added Tim Alton change request for the D100.
//  07-19-96 -BS-  Updated for Delta STE
//  08-19-97 -MED- Updated Delta STE for CASET, left old code for transition from CABB.
//
////////////////////////////////////////////////////////////////////////////////////
#ifndef TSEQ_INIT_HXX
#define TSEQ_INIT_HXX

#include "mtplib/evx_typedefs.hxx"

//********************************************************
//  NOTICE:
//    If you modify this file, PLEASE update the comments!
//********************************************************

//                        EEEE TBEF TDWC BRSI              
//                        NNNN CUNA GPCP UUTN               
//                        AAAA TSAI EAAA SNRI               
//                        BBBB EYBL NEEE YPET               
//                        LLLL NMLE  NNN  EN             
//                        EEEE  7EN  BBB   D
//                        GFED   A   LLL

static uint32_t start_array[] =  {
			 0x0000FFF8, //0x0 RUNPE, STREND, INIT > LO
			 0x0000FFF9, //0x1 INIT > HI
			 0x0000FFF0, //0x2 BUSY > LO, INIT > LO
			 0x0000FFF8, //0x3 BUSY > HIGH
			 0x0000FFF8,
			 0x0000FFF8,
			 0x0000FFF8,
			 0x0000FFF8,
			 0x0000FFF8,
			 0x0000FFF8,
			 0x0000FFF8,
			 0x0000FFF8,
			 0x0000FFF8,
			 0x0000FFF8,
			 0x0000FFF8,
			 0x0000FFF8, //0xF
			 0x0000FFF8, //0x10
			 0x0000FFF8,
			 0x0000FFF8,
			 0x0000FFF8,
			 0x0000FFF8,
			 0x0000FFF8,
			 0x0000FFF8,
			 0x0000FFF8,
			 0x0000FFF8,
			 0x0000FFF8,
			 0x0000FFF8,
			 0x0000FFF8,
			 0x0000FFF8,
			 0x0000FFF8,
			 0x0000FFF8,
			 0x0000FFF8, //0x1F
			 0x0000FFF8, //0x20
			 0x0000FFFC, //0x21 RUNPE > HI
			 0x0000FBF8, //0x22 BUSYMEA > LO, RUNPE > LO
			 0x0000FFA8, //0x23 BUSYMEA > HI, DPAENBL, CPAENBL > LO
			 0x0000F7F8, //0x24 DPAENBL, CPAENBL > HI, TCTEN7 > LO
			 0x0000FFF8, //0x25 TCTEN7 > HI
			 0x0000CFF8, //0x26 ENABLEE, EBABLED > LO
			 0x0000FFF8, //0x27 ENABLEE, EBABLED > HI
			 0x0000FFF8,
			 0x0000FFF8,
			 0x0000FFF8,
			 0x0000FFF8,
			 0x0000FFF8,
			 0x0000FFF8,
			 0x0000FFF8,
			 0x0000FFF8, //0x2F
			 0x0000FFF8, //0x30
			 0x0000FFF8,
			 0x0000FFF8,
			 0x0000FFF8,
			 0x0000FFF8,
			 0x0000FFF8,
			 0x0000FF78, //0x36 TGEN > LO 
			 0x0000FFF8, //0x37 TGEN > HI
			 0x0000FFF8,
			 0x0000FFF8,
			 0x0000FFD8, //0x3A WCAENBL > LO
			 0x0000FFF8, //0x3B WCAENBL > HI
			 0x0000FFF8,
			 0x0000FFF8,
			 0x0000FFF8,
			 0x0000FFF8, //0x3F
			 0x0000FFF8, //0x40
			 0x0000FFF8,
			 0x0000FFF8,
			 0x0000FFF8,
			 0x0000FFF8,
			 0x0000FEF8, //0x45 FAILEN > LO
			 0x0000FFF8, //0x46 FAILEN > HI
			 0x0000FFF8,
			 0x0000FFF8,
			 0x0000FFF8,
			 0x0000FFF8,
			 0x0000FFF8,
			 0x0000FFF8,
			 0x0000BFF8, //0x4D ENABLEE > LO
			 0x0000FFF8, //0x4E ENABLEE > HI
			 0x0000FFF8, //0x4F
			 0x0000FFF8, //0x50
			 0x0000FFF8,
			 0x0000FFF8,
			 0x0000FFF8,
			 0x0000FFF8,
			 0x0000FFF8,
			 0x0000FFF8,
			 0x0000FFF8,
			 0x0000FFF8,
			 0x0000FFF8, //Old 0x59 ENABLEG > L0
			 0x0000FFF8, //0x5A ENABLEG > HI
			 0x0000FFF8,
			 0x0000FFF8,
			 0x0000FFF8,
			 0x0000FFF8,
			 0x00007DF8, //0x5F ENABLEG, ENABLEA = LO
			 0x0000FFF8, //0x60 ENABLEA = HI
			 0x0000FFF8, 
			 0x0000FFFA, //0x62 STREND > HI
			 0x0000FFFA,
			 0x0000FFFA,
			 0x0000FFFA}; //0x65

//                        EEEE TBEF TDWC BRSI              
//                        NNNN CUNA GPCP UUTN               
//                        AAAA TSAI EAAA SNRI               
//                        BBBB EYBL NEEE YPET               
//                        LLLL NMLE  NNN  EN             
//                        EEEE  7EN  BBB   D
//                        GFED   A   LLL

static uint32_t stop_array[] =  { 0xFFFE0000, //0x0 INIT > LO
		        0xF3AE0000, //0x1 TCTEN, BUSYM7, DPAENBL, CPAENBL > LO
			0xFFFE0000, //0x2 TCTEN, BUSYM7, DPAENBL, CPAENBL > HI
			0xFFFE0000,
			0xFFFE0000,
			0xFFFE0000,
			0xFFFE0000,
			0xFFFE0000,
			0xFFFE0000,
			0xFFFE0000,
			0xFFFE0000,
			0xFFFE0000,
			0xFFFE0000,
			0xFF7E0000, //0xD  TGEN > LO
			0xFFFE0000, //0xE  TGEN > HI
			0xFFFE0000,
			0xFFFE0000,
			0xFFDE0000, //0x11 WCAENABL > LO
			0xFFFE0000, //0x12 WCAENABL > HI
			0xFFFE0000,
			0xFFFE0000,
			0xFFFE0000,
			0xFFFE0000,
			0xFFFE0000,
			0xFFFE0000,
			0xFFFE0000,
			0xFFFE0000,
			0xFFFE0000,
			0xFFFE0000, //0x1C
			0xFEFE0000, //0x1D RENTG FAILEN - LO
			0xFFFE0000,
			0xFFFE0000, //0x1F
			0xFFFE0000, //0x20
			0xFFFE0000,
			0xFFFE0000,
			0xFFFE0000,
			0xBFFE0000, //0X24 ENABLEF > LO
			0xDFFE0000, //0x25 ENABLEE > LO, ENABLEF > HI
			0xFFFE0000, //0x26 ENABLEE > HI
			0xFFFE0000,
			0xFFFE0000,
			0xFFFE0000,
			0xFFFE0000,
			0xFFFE0000,
			0xFFFE0000,
			0xFFFE0000,
			0xFFFE0000,
			0xFFFE0000, //0x2F 
			0xFFFE0000, //0x30 
			0xFFFE0000,
			0xFFFE0000,
			0xFFFE0000,
			0xFFFE0000,
			0xFFFE0000,
			0xFDFE0000, //0x36 ENABLEA > LO
			0x7FFE0000, //0x37 ENABLEG, ENABLEA > HI
			0xEFFE0000, //0x38 ENABLED > LO
			0xFFFE0000, //0x39 ENABLED > HI  
			0xFFFE0000,
			0xFFFE0000,
			0xFFFE0000,
			0xFFFE0000,
			0xFFFE0000,
			0xFFFE0000, //0x3F
			0xFFFE0000, //0x40
			0xFFFE0000,
			0xFFFE0000,
			0xFFFE0000,
			0xFFFE0000,
			0xFFFE0000,
			0xFFFE0000,
			0xFFFE0000,
			0xFFFE0000,
			0xFFFE0000,
			0xFFFE0000,
			0xFFFE0000,
			0xFFFE0000,
			0xFFF60000, //0x4D BUSY > LO
			0xFFFF0000, //0x4E BUSY, INIT > HI
			0xFFFF0000, //0x4F
			0xFFFF0000, //0x50
			0xFFFF0000,
			0xFFFF0000,
			0xFFFF0000,
			0xFFFF0000,
			0xFFFF0000,
			0xFFFF0000,
			0xFFFF0000,
			0xFFFF0000,
			0xFFFF0000,
			0xFFFF0000,
			0xFFFF0000,
			0xFFFF0000,
			0xFFFF0000,
			0xFFFF0000,
			0xFFFF0000, //0x5F
			0xFFFF0000, //0x60
			0xFFFF0000,
			0xFFFF0000,
			0xFFFF0000,
			0xFFFF0000,
			0xFFFF0000}; //0x65

// Data for Delta STE
//                        EEEE TBEF TDWC BRSI              
//                        NNNN CUNA GPCP UUTN               
//                        AAAA TSAI EAAA SNRI               
//                        BBBB EYBL NEEE YPET               
//                        LLLL NMLE  NNN  EN             
//                        EEEE  7EN  BBB   D
//                        GFED   A   LLL
static uint32_t start_arraySTE[] =  { 0x0000FFF8, //0x0 RUNPE, STREND, INIT > LO
			 0x0000FFF9, //0x1 INIT > HI
			 0x0000FFF0, //0x2 BUSY > LO, INIT > LO
			 0x0000FFF8, //0x3 BUSY > HIGH
			 0x0000FFF8,
			 0x0000FFF8,
			 0x0000FFF8,
			 0x0000FFF8,
			 0x0000FFF8,
			 0x0000FFF8,
			 0x0000FFF8,
			 0x0000FFF8,
			 0x0000FFF8,
			 0x0000FFF8,
			 0x0000FFF8,
			 0x0000FFF8, //0xF
			 0x0000FFF8, //0x10
			 0x0000FFF8,
			 0x0000FFF8,
			 0x0000FFF8,
			 0x0000FFF8,
			 0x0000FFF8,
			 0x0000FFF8,
			 0x0000FFF8,
			 0x0000FFF8,
			 0x0000FFF8,
			 0x0000FFF8,
			 0x0000FFF8,
			 0x0000FFF8,
			 0x0000FFF8,
			 0x0000FFF8,
			 0x0000FFF8, //0x1F
			 0x0000FFF8, //0x20
			 0x0000FFFC, //0x21 RUNPE > HI
			 0x0000FBF8, //0x22 BUSYMEA > LO, RUNPE > LO
			 0x0000FFA8, //0x23 BUSYMEA > HI, DPAENBL, CPAENBL > LO
			 0x0000F7F8, //0x24 DPAENBL, CPAENBL > HI, TCTEN7 > LO
			 0x0000FFF8, //0x25 TCTEN7 > HI
			 0x0000CFF8, //0x26 ENABLEE, EBABLED > LO
			 0x0000FFF8, //0x27 ENABLEE, EBABLED > HI
			 0x0000FFF8,
			 0x0000FFF8,
			 0x0000FFF8,
			 0x0000FFF8,
			 0x0000FFF8,
			 0x0000FFF8,
			 0x0000FFF8,
			 0x0000FFF8, //0x2F
			 0x0000FFF8, //0x30
			 0x0000FFF8,
			 0x0000FFF8,
			 0x0000FF78, //0x33 TGEN > LO
			 0x0000FFF8, //0x34 TGEN > HI
			 0x0000FFF8,
			 0x0000FFF8,
			 0x0000FFF8,
			 0x0000FFD8, //0x37 WCAENBL > LO 
			 0x0000FFF8, //0x38 WCAENBL > HI
			 0x0000FFF8, //0x3A
			 0x0000FFF8, //0x3B
			 0x0000FFF8,
			 0x0000FFF8,
			 0x0000FFF8,
			 0x0000FFF8, //0x3F
			 0x0000FFF8, //0x40
			 0x0000FFF8,
			 0x0000FEF8, //0x42 FAILEN > LO
			 0x0000FFF8, //0x43 FAILEN > HI
			 0x0000FFF8,
			 0x0000FFF8, //0x45
			 0x0000FFF8, //0x46
			 0x0000FFF8,
			 0x0000FFF8,
			 0x0000FFF8,
			 0x0000BFF8, //0x4A ENABLEE > LO
			 0x0000FFF8, //0x4B ENABLEE > HI
			 0x0000FFF8,
			 0x0000FFF8, //0x4D
			 0x0000FFF8, //0x4E
			 0x0000FFF8, //0x4F
			 0x0000FFF8, //0x50
			 0x0000FFF8,
			 0x0000FFF8,
			 0x0000FFF8,
			 0x0000FFF8,
			 0x0000FFF8,
			 0x0000FFF8,
			 0x0000FFF8,
			 0x0000FFF8,
			 0x0000FFF8, //Old 0x59 ENABLEG > L0
			 0x0000FFF8, //0x5A ENABLEG > HI
			 0x0000FFF8,
			 0x0000FFF8,
			 0x0000FFF8,
			 0x0000FFF8,
			 0x00007DF8, //0x5F ENABLEG, ENABLEA = LO
			 0x0000FFF8, //0x60 ENABLEA = HI
			 0x0000FFF8, 
			 0x0000FFFA, //0x62 STREND > HI
			 0x0000FFFA,
			 0x0000FFFA,
			 0x0000FFFA}; //0x65

//                        EEEE TBEF TDWC BRSI              
//                        NNNN CUNA GPCP UUTN               
//                        AAAA TSAI EAAA SNRI               
//                        BBBB EYBL NEEE YPET               
//                        LLLL NMLE  NNN  EN             
//                        EEEE  7EN  BBB   D
//                        GFED   A   LLL

static uint32_t stop_arraySTE[] =  { 
			0xFFFE0000, //0x0 INIT > LO
		        0xF3AE0000, //0x1 TCTEN, BUSYM7, DPAENBL, CPAENBL > LO
			0xFFFE0000, //0x2 TCTEN, BUSYM7, DPAENBL, CPAENBL > HI
			0xFFFE0000,
			0xFFFE0000,
			0xFFFE0000,
			0xFFFE0000,
			0xFFFE0000,
			0xFFFE0000,
			0xFFFE0000,
			0xFF7E0000, //0xA  TGEN > LO
			0xFFFE0000, //0xB  TGEN > HI
			0xFFFE0000,
			0xFFFE0000, //0xD
			0xFFFE0000, //0xE
			0xFFDE0000, //0xF  WCAENABL > LO
			0xFFFE0000, //0x10 WCAENABL > HI
			0xFFFE0000, //0x11 
			0xFFFE0000, //0x12
			0xFFFE0000,
			0xFFFE0000,
			0xFFFE0000,
			0xFFFE0000,
			0xFFFE0000,
			0xFFFE0000,
			0xFFFE0000,
			0xFEFE0000, //0x1A RENTG FAILEN - LO
			0xFFFE0000,
			0xFFFE0000, //0x1C
			0xFFFE0000, //0x1D 
			0xFFFE0000,
			0xFFFE0000, //0x1F
			0xFFFE0000, //0x20
			0xBFFE0000, //0x21 ENABLEF > LO
			0xDFFE0000, //0x22 ENABLEE > LO, ENABLEF > HI
			0xFFFE0000, //0x23 ENABLEE > HI
			0xFFFE0000, //0X24 
			0xFFFE0000, //0x25
			0xFFFE0000, //0x26 
			0xFFFE0000,
			0xFFFE0000,
			0xFFFE0000,
			0xFFFE0000,
			0xFFFE0000,
			0xFFFE0000,
			0xFFFE0000,
			0xFFFE0000,
			0xFFFE0000, //0x2F 
			0xFFFE0000, //0x30 
			0xFFFE0000,
			0xFFFE0000,
			0xFFFE0000,
			0xFFFE0000,
			0xFFFE0000,
			0xFDFE0000, //0x36 ENABLEA > LO
			0x7FFE0000, //0x37 ENABLEG, ENABLEA > HI
			0xEFFE0000, //0x38 ENABLED > LO
			0xFFFE0000, //0x39 ENABLED > HI  
			0xFFFE0000,
			0xFFFE0000,
			0xFFFE0000,
			0xFFFE0000,
			0xFFFE0000,
			0xFFFE0000, //0x3F
			0xFFFE0000, //0x40
			0xFFFE0000,
			0xFFFE0000,
			0xFFFE0000,
			0xFFFE0000,
			0xFFFE0000,
			0xFFFE0000,
			0xFFFE0000,
			0xFFFE0000,
			0xFFFE0000,
			0xFFFE0000,
			0xFFFE0000,
			0xFFFE0000,
			0xFFF60000, //0x4D BUSY > LO
			0xFFFF0000, //0x4E BUSY, INIT > HI
			0xFFFF0000, //0x4F
			0xFFFF0000, //0x50
			0xFFFF0000,
			0xFFFF0000,
			0xFFFF0000,
			0xFFFF0000,
			0xFFFF0000,
			0xFFFF0000,
			0xFFFF0000,
			0xFFFF0000,
			0xFFFF0000,
			0xFFFF0000,
			0xFFFF0000,
			0xFFFF0000,
			0xFFFF0000,
			0xFFFF0000,
			0xFFFF0000, //0x5F
			0xFFFF0000, //0x60
			0xFFFF0000,
			0xFFFF0000,
			0xFFFF0000,
			0xFFFF0000,
			0xFFFF0000}; //0x65

// Data for Delta STE with CABB
//                        EEEE TBEF TDWC BRSI              
//                        NNNN CUNA GPCP UUTN               
//                        AAAA TSAI EAAA SNRI               
//                        BBBB EYBL NEEE YPET               
//                        LLLL NMLE  NNN  EN             
//                        EEEE  7EN  BBB   D
//                        GFED   A   LLL
static uint32_t start_arraySTE_CABB[] =  { 
			 0x0000FFF8, //0x0 RUNPE, STREND, INIT > LO
			 0x0000FFF9, //0x1 INIT > HI
			 0x0000FFF0, //0x2 BUSY > LO, INIT > LO
			 0x0000FFF8, //0x3 BUSY > HIGH
			 0x0000FFF8,
			 0x0000FFF8,
			 0x0000FFF8,
			 0x0000FFF8,
			 0x0000FFF8,
			 0x0000FFF8,
			 0x0000FFF8,
			 0x0000FFF8,
			 0x0000FFF8,
			 0x0000FFF8,
			 0x0000FFF8,
			 0x0000FFF8, //0xF
			 0x0000FFF8, //0x10
			 0x0000FFF8,
			 0x0000FFF8,
			 0x0000FFF8,
			 0x0000FFF8,
			 0x0000FFF8,
			 0x0000FFF8,
			 0x0000FFF8,
			 0x0000FFF8,
			 0x0000FFF8,
			 0x0000FFF8,
			 0x0000FFF8,
			 0x0000FFF8,
			 0x0000FFF8,
			 0x0000FFF8,
			 0x0000FFF8, //0x1F
			 0x0000FFF8, //0x20
			 0x0000FFFC, //0x21 RUNPE > HI
			 0x0000FBF8, //0x22 BUSYMEA > LO, RUNPE > LO
			 0x0000FFA8, //0x23 BUSYMEA > HI, DPAENBL, CPAENBL > LO
			 0x0000F7F8, //0x24 DPAENBL, CPAENBL > HI, TCTEN7 > LO
			 0x0000FFF8, //0x25 TCTEN7 > HI
			 0x0000CFF8, //0x26 ENABLEE, EBABLED > LO
			 0x0000FFF8, //0x27 ENABLEE, EBABLED > HI
			 0x0000FFF8,
			 0x0000FFF8,
			 0x0000FFF8,
			 0x0000FFF8,
			 0x0000FFF8,
			 0x0000FFF8,
			 0x0000FFF8,
			 0x0000FFF8, //0x2F
			 0x0000FFF8, //0x30
			 0x0000FFF8,
			 0x0000FFF8,
			 0x0000FF78, //0x33 TGEN > LO
			 0x0000FFF8, //0x34 TGEN > HI
			 0x0000FFF8,
			 0x0000FFF8,
			 0x0000FFD8, //0x37 WCAENBL > LO
			 0x0000FFF8, //0x38 WCAENBL > HI
			 0x0000FFF8,
			 0x0000FFF8, //0x3A
			 0x0000FFF8, //0x3B
			 0x0000FFF8,
			 0x0000FFF8,
			 0x0000FFF8,
			 0x0000FFF8, //0x3F
			 0x0000FFF8, //0x40
			 0x0000FFF8,
			 0x0000FEF8, //0x42 FAILEN > LO
			 0x0000FFF8, //0x43 FAILEN > HI
			 0x0000FFF8,
			 0x0000FFF8, //0x45
			 0x0000FFF8, //0x46
			 0x0000FFF8,
			 0x0000FFF8,
			 0x0000FFF8,
			 0x0000BFF8, //0x4A ENABLEE > LO
			 0x0000FFF8, //0x4B ENABLEE > HI
			 0x0000FFF8,
			 0x0000FFF8, //0x4D
			 0x0000FFF8, //0x4E
			 0x0000FFF8, //0x4F
			 0x0000FFF8, //0x50
			 0x0000FFF8,
			 0x0000FFF8,
			 0x0000FFF8,
			 0x0000FFF8,
			 0x0000FFF8,
			 0x0000FFF8,
			 0x0000FFF8,
			 0x0000FFF8,
			 0x0000FFF8, //Old 0x59 ENABLEG > L0
			 0x0000FFF8, //0x5A ENABLEG > HI
			 0x0000FFF8,
			 0x0000FFF8,
			 0x0000FFF8,
			 0x0000FFF8,
			 0x00007DF8, //0x5F ENABLEG, ENABLEA = LO
			 0x0000FFF8, //0x60 ENABLEA = HI
			 0x0000FFF8, 
			 0x0000FFFA, //0x62 STREND > HI
			 0x0000FFFA,
			 0x0000FFFA,
			 0x0000FFFA}; //0x65

//                        EEEE TBEF TDWC BRSI              
//                        NNNN CUNA GPCP UUTN               
//                        AAAA TSAI EAAA SNRI               
//                        BBBB EYBL NEEE YPET               
//                        LLLL NMLE  NNN  EN             
//                        EEEE  7EN  BBB   D
//                        GFED   A   LLL

static uint32_t stop_arraySTE_CABB[] =  { 
			0xFFFE0000, //0x0 INIT > LO
		        0xF3AE0000, //0x1 TCTEN, BUSYM7, DPAENBL, CPAENBL > LO
			0xFFFE0000, //0x2 TCTEN, BUSYM7, DPAENBL, CPAENBL > HI
			0xFFFE0000,
			0xFFFE0000,
			0xFFFE0000,
			0xFFFE0000,
			0xFFFE0000,
			0xFFFE0000,
			0xFFFE0000,
			0xFF7E0000, //0xA  TGEN > LO
			0xFFFE0000, //0xB  TGEN > HI
			0xFFFE0000,
			0xFFFE0000, //0xD
			0xFFDE0000, //0xE WCAENABL > LO
			0xFFFE0000, //0xF WCAENABL > HI
			0xFFFE0000,
			0xFFFE0000, //0x11 
			0xFFFE0000, //0x12
			0xFFFE0000,
			0xFFFE0000,
			0xFFFE0000,
			0xFFFE0000,
			0xFFFE0000,
			0xFFFE0000,
			0xFFFE0000,
			0xFEFE0000, //0x1A RENTG FAILEN - LO
			0xFFFE0000,
			0xFFFE0000, //0x1C
			0xFFFE0000, //0x1D 
			0xFFFE0000,
			0xFFFE0000, //0x1F
			0xFFFE0000, //0x20
			0xBFFE0000, //0x21 ENABLEF > LO
			0xDFFE0000, //0x22 ENABLEE > LO, ENABLEF > HI
			0xFFFE0000, //0x23 ENABLEE > HI
			0xFFFE0000, //0X24 
			0xFFFE0000, //0x25
			0xFFFE0000, //0x26 
			0xFFFE0000,
			0xFFFE0000,
			0xFFFE0000,
			0xFFFE0000,
			0xFFFE0000,
			0xFFFE0000,
			0xFFFE0000,
			0xFFFE0000,
			0xFFFE0000, //0x2F 
			0xFFFE0000, //0x30 
			0xFFFE0000,
			0xFFFE0000,
			0xFFFE0000,
			0xFFFE0000,
			0xFFFE0000,
			0xFDFE0000, //0x36 ENABLEA > LO
			0x7FFE0000, //0x37 ENABLEG, ENABLEA > HI
			0xEFFE0000, //0x38 ENABLED > LO
			0xFFFE0000, //0x39 ENABLED > HI  
			0xFFFE0000,
			0xFFFE0000,
			0xFFFE0000,
			0xFFFE0000,
			0xFFFE0000,
			0xFFFE0000, //0x3F
			0xFFFE0000, //0x40
			0xFFFE0000,
			0xFFFE0000,
			0xFFFE0000,
			0xFFFE0000,
			0xFFFE0000,
			0xFFFE0000,
			0xFFFE0000,
			0xFFFE0000,
			0xFFFE0000,
			0xFFFE0000,
			0xFFFE0000,
			0xFFFE0000,
			0xFFF60000, //0x4D BUSY > LO
			0xFFFF0000, //0x4E BUSY, INIT > HI
			0xFFFF0000, //0x4F
			0xFFFF0000, //0x50
			0xFFFF0000,
			0xFFFF0000,
			0xFFFF0000,
			0xFFFF0000,
			0xFFFF0000,
			0xFFFF0000,
			0xFFFF0000,
			0xFFFF0000,
			0xFFFF0000,
			0xFFFF0000,
			0xFFFF0000,
			0xFFFF0000,
			0xFFFF0000,
			0xFFFF0000,
			0xFFFF0000, //0x5F
			0xFFFF0000, //0x60
			0xFFFF0000,
			0xFFFF0000,
			0xFFFF0000,
			0xFFFF0000,
			0xFFFF0000}; //0x65


#endif
