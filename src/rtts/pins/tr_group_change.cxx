

/*******************************************************************************
 *  Copyright (C) LTX 1989.  All rights reserved.
 *
 *  Routine	: tr_grp_change
 *
 *  Created	: Mei-Mei Su
 *  Date   	: Feb. 22, 1990
 *
 *  Purpose	: 
 *		Change the value of item number (index) in the group (grp_index) 
 *		to (pin_number) and return (index).  If index == TR_NO_INT append
 *
 ******************************************************************************/

#include <stdio.h>
#include <stdlib.h>
#include <hwp.h>
#include <rtts_stubs.h>

/*
 *  Routine to run on the TPA or in simulation.
 */
int32 tr_grp_change(tr_tpa_number /*tpa_number*/,int32 grp_index, int32 index, int32 pin_number)
{

	TR_DEBUG3(TR_GRP_CHANGE, BIT_0 , 0, "enter tr_grp_change(): index = %d item = %d pin = %d",grp_index,index, pin_number);

	EV_ASSERT0 (working_grps != NULL, "tr_grp_change: No working groups set!");

	ev_pin_grp &Tmp = EV_GetGroup(grp_index);
	if (index == TR_NO_INT)	{ /* if index == TR_NO_INT then append */
		Tmp.Set(pin_number);
	} else Tmp.Set(pin_number, index);
	
	TR_DEBUG1(TR_GRP_CHANGE, BIT_0 , 0, "return from tr_grp_change() with: %d",index);
	return(index);
}
