/***************************************************************************
	Copyright (C) Trillium A Division of LTX 1989. All rights reserved.

	Module: car_dispatch.c - Reads the Car Array and dispatches to
			the appropriate RTTS. This is the bottom end
			of the HW Object Interpretters.

	Created: Don Organ - April 22, 1990

	History:
	8-2-91	.MED.	Converted from car_dispatch.c

 ***************************************************************************/

#include <stdio.h>
#include <unistd.h>
#include <tpa_context.h>
#include <car.h>
#include <sched.h>



bool CarDispatchContext::in_car_dispatch = FALSE;

CarDispatchContext::
CarDispatchContext () 
{
    current_car_dispatch_status = in_car_dispatch;
    in_car_dispatch = TRUE;
}

CarDispatchContext::
~CarDispatchContext ()
{
    in_car_dispatch = current_car_dispatch_status;
}
extern int fifo_server();

static boolean evDo_OINT_SS = FALSE;

/* ********************************************************************** */

int32 execute_car_function (int32 param, int32 instance, tr_float_t fvalue, float64 dvalue, int32 range)
{
    int32 return_value = 0;
    if ((param > FIRST_REG) && (param < EVp_PARAM_END)) {
	return_value = car_functions[param](param, instance, fvalue, dvalue, range);
    }
    return (return_value);
}

/* ********************************************************************** */
