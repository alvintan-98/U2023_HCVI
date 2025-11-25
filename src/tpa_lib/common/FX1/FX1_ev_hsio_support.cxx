//------------------------------------------------------------------------------
//
// Copyright (C) LTX-Credence 2010.  All rights reserved.
//
// File: FX1_ev_hsio_support.cxx
//
// Created:  cko,  May, 2010
//
// Purpose: support function for HSIO
//
// History:
//
//
//------------------------------------------------------------------------------

#include "stdio.h"
#include "bitset"
#include "vector"
#include "utl_PinML.h"
#include <reg_exceptions.h>



#include <math.h>

// Temp. Hack, Niraj : DCV / Calibration group needs to identify what they needs to do
extern int UTL_GetFirstHsioResource ();
#define HSIOTX1P (UTL_GetFirstHsioResource ())

static bool Channel_Cache[EV_NUM_HSIO_PINS];


int32 Ev_HSIO_Fmt_Read(reg_names reg_name, const EV_Pgid &Pgid, int fmt ){
    
    int value = TR_NO_INT;
    TPAPinIterator pin_iter (Pgid);    
    int Pin, ii;
    evPin TempPin;
    int32 firstVal   = TR_NO_INT;
    memset( Channel_Cache, 0, sizeof(Channel_Cache) );
    ii = 0;

    while((Pin = pin_iter.Next ()) != TR_NULL_PIN) {
	TempPin.Set (Pin);
	ev_SiteIterator site_iter (cxt ->ActiveSites );
	for(ev_SiteNumber site = site_iter.Start(); site_iter.Done() == FALSE; site = site_iter.Next() ) {
	    int32 tChan = TempPin.MapToTestCh(site);
	    int   tIdx  = (tChan - HSIOTX1P) /fmt;
	    if( (tIdx >= 0 ) && (tIdx <= (EV_NUM_HSIO_PINS/fmt)) && (Channel_Cache[tIdx] == false) ) {
		evTestCh evChan(tChan);
		evRead( reg_name, evChan, value );
		Channel_Cache[tIdx] =  true;
		if( ii == 0 )
		    firstVal = value;
		else {
		    if( firstVal != value ) {
			value = TR_MULTI_INT;
			return value;
		    }
		}
		ii++;
	    }
	}
    }
    return value;
}


