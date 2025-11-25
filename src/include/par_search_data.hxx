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
// Module: par_search_data.hxx
// Created: October 19, 2004
// Description:
//          Class definition for ev_ParSearchData.
//
// History:
//            041019  -mpb- SPR  83058 - Moved code from file RegHandler.hxx to here.
//
////////////////////////////////////////////////////////////////////////////////////

/* ***************************************************************************** */
/* TPA storage class for search */

#if !defined(PAR_SEARCH_DATA_HXX)

#define PAR_SEARCH_DATA_HXX

#if TPA

#if !defined(VIRTARRAY_HXX)
#include <dev/VirtArray.h>
#endif

#ifndef MTP_ENDIAN
#include <mtplib/mtp_endian.hxx>
#include <byteswap.h>
#endif

union ev_ParPinInfo {
    struct {
	BITFIELD3(
	    unsigned int Spare   	: 4,
	    unsigned int TC		: 12,		/* tester channel */
	    unsigned int Reg		: 16		/* register to update */
	)
    } bits;
    int Word;
};

struct ev_ParTPins {
    BITFIELD2(
	unsigned int Set		: 16,
	unsigned int Test		: 16
    )
};

class ev_ParSearchData {
    public:
	ev_ParSearchData (int handle);
	~ev_ParSearchData ();

	void SetNumPoints (int num)	{ NumPoints = num; };

	ev_ParTPins *GetTPins () const		{ return (ev_ParTPins *) TPins.GetArray (); };
	int *GetLastPass () const	{ return LastPass.GetArray (); };

	int GetLargestPin () const	{ return LargestPin; };

    private:
	int Handle;
	int NumPoints;			/* total number of points */
	int StepNum;			/* present step */
	int Delta;			/* present delta */
	int BasePer;			/* base period at last setting */
	VIntArray StartCar;		/* ev_Car for starting condition */
	VIntArray StopCar;		/* ev_Car for ending condition */
	VIntArray TPins;		/* array of tester channels to search */
	short NumTPins;
	short LargestPin;
			/* First level, info sorted by tester channel */
	VIntArray Point;		/* what search index it represents */
	VIntArray LastPass;		/* last passing point */
	VIntArray FirstStat;		/* status at first execution */
			/* Second level, info that needs to be updated in tester */
	int NumRecs;
	VIntArray Pointer;		/* pointer to ExecInfo index fields */
	VIntArray Info;			/* tester pin and register to update */
	VIntArray Start;		/* register setting for start condition times 16 */
	VIntArray Stop;			/* register setting for stop condition times 16 */

	int CurrentIndex;
	int PassNum;


	ev_ParSearchData ();
	ev_ParSearchData (const ev_ParSearchData &);
	ev_ParSearchData &operator = (const ev_ParSearchData &);
};

class ev_ParSearchArray : public VIntPtrArray {
    public:
	ev_ParSearchArray ();
	~ev_ParSearchArray ();

	ev_ParSearchData &operator[] (int ii);
	ev_ParSearchData **GetArray () const;

	void Zap ();
	void Zap (int ii);
    private:
	ev_ParSearchArray (const ev_ParSearchArray &);
	ev_ParSearchArray &operator = (const ev_ParSearchArray &);
};

#endif		/* #if TPA */
#endif		/* !defined PAR_SEARCH_DATA_HXX */
