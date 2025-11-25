////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//          Confidential and Proprietary.  Copyright 2004 by LTX,                 //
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
// Author: Michael P. Bruno
// Module: par_search_data.cxx
// Created: October 19, 2004
// Description:
//          Code for ev_ParSearchData class.
//
// History:
//            041019  -mpb- SPR  83058 - Moved code from file RegHandler.cxx to here.
//
////////////////////////////////////////////////////////////////////////////////////


#if !defined(PAR_SEARCH_DATA_HXX)
#include <par_search_data.hxx>
#endif

#if !defined(PRIMITIVES_H)
#endif

#if !defined(__HWP_H__)
#include <hwp.h>
#endif

#if !defined(TPA_H)
#endif

#if !defined(EVITERATOR_HXX)
#endif

#if !defined(CAR_HXX)
#endif

/* ***************************************************************************** */
/* Array for TPA storage class for search */

ev_ParSearchArray::
ev_ParSearchArray () : VIntPtrArray (BASE_SHMINFO, 0, 8)
{
}

ev_ParSearchArray::
~ev_ParSearchArray ()
{
    Zap ();
}

ev_ParSearchData &ev_ParSearchArray::
operator[] (int ii)
{
    tr_assert (ii >= 0);
    ev_ParSearchData *data = reinterpret_cast<ev_ParSearchData *>(VIntPtrArray::operator[] (ii));
    if (data == NULL) {
	data = new ev_ParSearchData (ii);
	VIntPtrArray::operator[] (ii) = reinterpret_cast<uintptr_t>(data);  // 32_to_64_porting
    }
    return *data;
}

void ev_ParSearchArray::
Zap (int ii)
{
    if ((ii >= 0) && (ii < GetSize ())) {
	ev_ParSearchData *data = reinterpret_cast<ev_ParSearchData *>(VIntPtrArray::operator[] (ii));
	if (data != NULL) {
	    delete data;
	    VIntPtrArray::operator[] (ii) = 0;
	}
    }
}

void ev_ParSearchArray::
Zap ()
{
    int num = LargestDefined () + 1;
    for (int ii = 0; ii < num; ii++)
	Zap (ii);
}

/* ***************************************************************************** */
/* TPA storage class for search */

ev_ParSearchData::
ev_ParSearchData (int handle) : Handle (handle), NumPoints (0), StepNum (0),
	Delta (0), BasePer (0xFFFFFFF), StartCar (), StopCar (), TPins (BASE_SHMINFO, -1, 64),
	Point (), LastPass (), Pointer (BASE_SHMINFO, 0,-10), Info (BASE_SHMINFO, 0,-10), Start (BASE_SHMINFO, 0,-10), Stop (BASE_SHMINFO, 0,-10),
	LargestPin (-1), CurrentIndex (0), PassNum (0), NumTPins (0), NumRecs (0)
{
}

ev_ParSearchData::
~ev_ParSearchData ()
{
}

static int evp_EXtoHFi_EX2Adapter[] = {
    14,		/*   0 -  15 goes to 224 - 239 */
    29,		/*  16 -  31 goes to 464 - 479 */
    30,		/*  32 -  47 goes to 480 - 495 */
    13,		/*  48 -  63 goes to 208 - 223 */
    15,		/*  64 -  79 goes to 240 - 255 */
    28,		/*  80 -  95 goes to 448 - 463 */
    31,		/*  96 - 111 goes to 496 - 511 */
    12,		/* 112 - 127 goes to 192 - 207 */
    6,		/* 128 - 143 goes to  96 - 111 */
    21,		/* 144 - 159 goes to 336 - 351 */
    22,		/* 160 - 175 goes to 352 - 367 */
    5,		/* 176 - 191 goes to  80 -  95 */
    7,		/* 192 - 207 goes to 112 - 127 */
    20,		/* 208 - 223 goes to 320 - 335 */
    23,		/* 224 - 239 goes to 368 - 383 */
    4,		/* 240 - 255 goes to  64 -  79 */
    2,		/* 256 - 271 goes to  32 -  47 */
    17,		/* 272 - 287 goes to 272 - 287 */
    18,		/* 288 - 303 goes to 288 - 303 */
    1,		/* 304 - 319 goes to  16 -  31 */
    3,		/* 320 - 335 goes to  48 -  63 */
    16,		/* 336 - 351 goes to 256 - 271 */
    19,		/* 352 - 367 goes to 304 - 319 */
    0,		/* 368 - 383 goes to   0 -  15 */
    10,		/* 384 - 399 goes to 160 - 175 */
    25,		/* 400 - 415 goes to 400 - 415 */
    26,		/* 416 - 431 goes to 416 - 431 */
    9,		/* 432 - 447 goes to 144 - 159 */
    11,		/* 448 - 463 goes to 176 - 191 */
    24,		/* 464 - 479 goes to 384 - 399 */
    27,		/* 480 - 495 goes to 432 - 447 */
    8		/* 496 - 511 goes to 128 - 143 */
};

static int evp_EXtoHFi_Adapter2EX[] = {
    23,         /*   0 -  15 goes to 368 - 383 */
    19,         /*  16 -  31 goes to 304 - 319 */
    16,         /*  32 -  47 goes to 256 - 271 */
    20,         /*  48 -  63 goes to 320 - 335 */
    15,         /*  64 -  79 goes to 240 - 255 */
    11,         /*  80 -  95 goes to 176 - 191 */
    8,          /*  96 - 111 goes to 128 - 143 */
    12,         /* 112 - 127 goes to 192 - 207 */
    31,         /* 128 - 143 goes to 496 - 511 */
    27,         /* 144 - 159 goes to 432 - 447 */
    24,         /* 160 - 175 goes to 384 - 399 */
    28,         /* 176 - 191 goes to 448 - 463 */
    7,          /* 192 - 207 goes to 112 - 127 */
    3,          /* 208 - 223 goes to  48 -  63 */
    0,          /* 224 - 239 goes to   0 -  15 */
    4,          /* 240 - 255 goes to  64 -  79 */
    21,         /* 256 - 271 goes to 336 - 351 */
    17,         /* 272 - 287 goes to 272 - 287 */
    18,         /* 288 - 303 goes to 288 - 303 */
    22,         /* 304 - 319 goes to 352 - 367 */
    13,         /* 320 - 335 goes to 208 - 223 */
    9,          /* 336 - 351 goes to 144 - 159 */
    10,         /* 352 - 367 goes to 160 - 175 */
    14,         /* 368 - 383 goes to 224 - 239 */
    29,         /* 384 - 399 goes to 464 - 479 */
    25,         /* 400 - 415 goes to 400 - 415 */
    26,         /* 416 - 431 goes to 416 - 431 */
    30,         /* 432 - 447 goes to 480 - 495 */
    5,          /* 448 - 463 goes to  80 -  95 */
    1,          /* 464 - 479 goes to  16 -  31 */
    2,          /* 480 - 495 goes to  32 -  47 */
    6           /* 496 - 511 goes to  96 - 111 */
};

static ev_ParSearchData *CurrentSearch = NULL;

static int PointZero = 0;
