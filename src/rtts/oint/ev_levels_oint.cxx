/*
 * *****************************************************************************
 *
 *
 *
 * Copyright (C) LTX 1989.  All rights reserved.
 *
 * File: ev_levels_oint.cxx
 *
 * Created:  Mark Deome,  Date 4-3-90
 *
 * Purpose: RTTS routines for levels portion of Object Interpreter.
 *
 * Example:
 *
 * Performance:
 *
 * Bugs:
 *
 * Limitations and Side Effects:
 *
 * Coding and Maintenance Information:
 *
 * History: 8-2-91	.MED.	Converted from evLevelsOint.c
 *	    8-19-93  vas        Revised for Delta Series
 *	    1-02-97  vas        Revised for Delta NT (SPR LTXtr08407)
 *         06-17-97  vas  Revised for improved register R/W handling (SPR LTXtr11584)
 *         6-12-98  jmd  Replaced PS1 with DPS1 for DNT
 *         01-15-01  vas        Revised pin loop channel variable from unsigned16 to
 *                              unsigned32 (SPR LTXun14997)
 *
*************************************************************************
 *
 *
 *
 */
#include <tpa_context.h>
#include <unistd.h>

#if !defined(EVX_TYPES_HXX)
#endif

/* ***************************************************************************** */
/* RTTS */
/* ***************************************************************************** */


/* ***************************************************************************** */
/* Voltage Level driver */
/* ***************************************************************************** */


/* ***************************************************************************** */
/* Level Relay driver */
/* ***************************************************************************** */

int32
evR_level_relay_driver (int32 /*param*/, int32 instance, tr_float_t value, float64, int32 range)
{
    int32 pin;

    TR_DEBUG4 (OINT, BIT_3, 0, "evR_level_relay_driver(%s, %d, %f %d)", "RELAYS", instance, value, range);

    if (value != TR_NO_FLOAT) {

	/* The following routine is more like the tr_write_b HWP than an RTTS. It is done this way
	   for performance reasons. Take care when modifying this code. */


	TPAChannelIterator Loop(instance);
	while ((pin = Loop.Next() ) != TR_NULL_PIN) {	/* connect relays */

	    if (evReg.Read (PEPINFUN, pin) & EVr_DUT_RELAY_MASK)	/* relay off */
		evReg.Write (PEPINFUN, pin, EVr_DUT_RELAY_ON);	/* turn on relay */
	}
	ev_set_delay (EVr_PIN_RELAY_DELAY);	/* queue relay delay */
    }
    else
	TR_DEBUG0 (OINT, BIT_3, 0, "evR_level_relay_driver() No action due to value = TR_NO_FLOAT");

    TR_DEBUG0 (OINT, BIT_3, 0, "evR_level_relay_driver complete");
   return 0; /* Added for C++3.0 compatability    Neela */
}

/* ***************************************************************************** */



/* ***************************************************************************** */
/* Level Delay driver */
/* ***************************************************************************** */

int32
evR_level_delay_driver (int32 /*param*/, int32 instance, tr_float_t value, float64, int32 range)
{
    TR_DEBUG4 (OINT, BIT_3, 0, "evR_level_delay_driver(%s, %d, %f %d)", "DLY", instance, value, range);
    if (value != TR_NO_FLOAT && (value != BAD_FLOAT_NUMBER)) {
	ev_delay (value);
    }
    else
	TR_DEBUG0 (OINT, BIT_3, 0, "evR_level_delay_driver() No action due to value = TR_NO_FLOAT");
    TR_DEBUG0 (OINT, BIT_3, 0, "evR_level_delay_driver complete");
   return 0;
}

/* ***************************************************************************** */

int32
evR_dctest_driver (int32 param, int32 instance, tr_float_t value, float64, int32 range)
{
    TR_DEBUG4 (OINT, BIT_3, 0, "evR_dctest_driver (%s, %d, %f %d)", reg_info[param].name, instance, value, range);
    reg_names reg_name = (reg_names) param;

    if ((value != TR_NO_FLOAT) || (reg_name == SWCLRCACHE)) {
	int32 channel;

	// directly convert floating point to integer as they are of same size
	ev_dctest_converter converter;
	converter.floating_value = value;
	int32 binary_value = converter.integer_value;	// = *((int32 *)(&value));
	TPAChannelIterator Loop(instance, TRUE);
	while ((channel = Loop.Next()) != TR_NULL_PIN) {
	    evReg.Write (reg_name, channel, binary_value);
	}
    }
    return 0;
}

/* ***************************************************************************** */



