/* *****************************************************************************
**                                                                               **
**  Confidential and Proprietary.  Copyright (C) 1996 by LTX, San Jose, CA.      **
**  Unpublished - All Rights Reserved Under Copyright Laws Of The United States. **
**                         All Rights Reserved.                                  **
**                                                                               **
**  LTX reserves all rights, title and interest with respect to copying,         **
**  modification or the distribution of such software programs and associated    **
**  documentation.                                                               **
**                                                                               **
   *****************************************************************************
**                                                                               **
**  Module: DNT_bus_timing.cxx                                                   **
**                                                                               **
**  Created:                                                                     **
**                                                                               **
**  Purpose:                                                                     **
**                                                                               **
**  History:  Rev   Date     Intls  Comments                                     **
**            ---   ------   -----  -------------------------------------------- **
**    06-17-97  vas  Revised for improved register R/W handling (SPR LTXtr11584) **
**    07-21-97  vas  Revised for Delta NT (SPR LTXtr12059)                       **
**    10-15-97  vas  Revised to use internal clock only (SPR LTXtr12096)         **
**    02-24-99  vas  Revised for TPATHF (SPR LTXun02771)                         **
**                                                                               **
***************************************************************************** */

/* Loads TGEN and TLUT memories of TPAT for Delta NT testers */

#include <stdio.h>
#include <primitives.h>
#include <tpa_bus.h>
#include <rtus_stubs.h>
#include <rtts_stubs.h>
#include <utility_macros.h>


/* DNT timing : Internal clock */
static const int32 INT_DigitalBusPeriod	= 50; // fusion is always internal bus
static const int32 INT_AnalogBusPeriod	= 50;	/* (ns) 20 MHz clock */
static const int32 INT_SerialBusPeriod	= 100;	/* (ns) 10 MHz clock */


#include <evR_TpatTimeset.hxx>
#include <rtus_bit_codes.h>


static const int evTimingSize = 6;

evR_TpatTimeset ev_INT_TpatTiming[evTimingSize] = {

	evR_TpatTimeset(evR_TpatTimeset::DigitalType, evR_TpatTimeset::ReadType, evR_TpatTimeset::DigitalDefault_Read, 
			/* Period             cycle  RW Offset and width TCLK Offset and width */
			INT_DigitalBusPeriod, 1825  , 50, 1725, 350, 1268), //because of byte bus reqmts, TCLK must end 2 cycles before end of read
	evR_TpatTimeset(evR_TpatTimeset::DigitalType, evR_TpatTimeset::WriteType, evR_TpatTimeset::DigitalDefault_Write, 
			INT_DigitalBusPeriod, 1225  , 50, 1125, 350, 200),

	evR_TpatTimeset(evR_TpatTimeset::AnalogType, evR_TpatTimeset::ReadType, evR_TpatTimeset::AnalogDefault_Read, 
			INT_AnalogBusPeriod,  1300, 200, 1100, 800, 300),

	evR_TpatTimeset(evR_TpatTimeset::AnalogType, evR_TpatTimeset::WriteType, evR_TpatTimeset::AnalogDefault_Write, 
			INT_AnalogBusPeriod,  1000, 200, 750 , 500, 300),

	evR_TpatTimeset(evR_TpatTimeset::AnalogType, evR_TpatTimeset::ReadType, evR_TpatTimeset::TestHead_Read, 
			INT_AnalogBusPeriod,  5000, 100, 4800, 4500, 250),

	evR_TpatTimeset(evR_TpatTimeset::AnalogType, evR_TpatTimeset::WriteType, evR_TpatTimeset::TestHead_Write, 
			INT_AnalogBusPeriod,  INT_SerialBusPeriod*(32+6), 100, INT_SerialBusPeriod*(32+4), 3200, 250)
};


#if defined(PHASE_TPA_SIM) 
static evR_TpatOverlay ev_TpatOverlay; 
#else
evR_TpatOverlay ev_TpatOverlay;
//  evR_TpatOverlay ev_TpatOverlay; // this causes a core
//                                     dump LTXtr05986
//                                     make it  extern
//                                     or static.
//                                     auto cause stack overlow
#endif

static void
LoadTimeset(evR_TpatTimeset Timesets[], int instance)
{
	TR_DEBUG1(TR_DWN_TPAT_TIM,  BIT_31, 0,"Enter LoadTimeset() %x", &(Timesets[0]));

	for(int cnt = 0; cnt < evTimingSize; cnt++ ) {
		Timesets[cnt].LoadToTPAT(instance);
	}

	TR_DEBUG0(TR_DWN_TPAT_TIM,  BIT_31, 0,"Exit LoadTimeset()");
}

void
evR_GenTPATiming (const evC_board_types_t tpat_type, const int instance)
{
	TR_DEBUG2(TR_DWN_TPAT_TIM,  BIT_31, 0,"Entering evR_GenTPATiming() tpat=%08x instance = %d", tpat_type, instance);

#if !defined(PHASE_TPA_SIM)
	if ((tpat_type != EVb_TPATHF) && (tpat_type != EVb_TPAT2A)) {       
        	if (ev_conf.GetBusType () != EVc_glink_bus_b)
			fprintf(stderr,"Wrong TPAT type detected 0x%08X\n", tpat_type);
		return;
	}
#endif

	evR_TpatTimeset::ClearTPAT(instance);
	LoadTimeset(ev_INT_TpatTiming, instance);	/* Default internal clock */
	ev_TpatOverlay.LoadToTPAT(instance);
	evReg.Write(TTMODE, instance, 0x28000000); /* internal 20MHz */

	TR_DEBUG0(TR_DWN_TPAT_TIM,  BIT_31, 0,"Exit evR_GenTPATiming()");
}
