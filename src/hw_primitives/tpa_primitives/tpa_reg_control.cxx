
/*******************************************************************************
	FILE	: tpa_reg_control.c
	CREATED	: Oct 17, 1990

	AUTHOR	: Mei-Mei Su
	
	Contained routines to handle the on-board registers on the TPA-T and TPA-L

	History:
	  06-17-97  vas  Revised for improved register R/W handling (SPR LTXtr11584)
	  07-17-97  vas  Revised for Delta NT (SPR LTXtr12059)


 *******************************************************************************/

#include "stdio.h"
#include "tpa.h"
#include "tpa_bus.h"

/* 
 * ev_tpa_t_board_id:
 *	return the TPA-T's board ID. if 0, then no board found.
 */


/*
 * ev_tpa_t_set_head:
 *	if head is 0 then set the test head to 1 and unset test head 2, and if head
 * 	is 1 then set the test head to 2 and unset 1.
 */

void ev_tpa_t_set_head(int32 head)
{
	unsigned32 status = TPA_AM_HEAD;

	TR_DEBUG1(HWP_SOFTWARE, BIT_4, 0, "ev_tpa_t_set_head(%d):", head );

	/* create the data with software write protect bits */
	TR_DEBUG1(HWP_SOFTWARE, BIT_4, 0, "ev_tpa_t_set_head(): setting the function to 0x%08x",status);
}



/*
 * ev_tpa_t_set_mux:
 *	if state is TRUE then set the MUX, otherwise unset the MUX.
 */

void ev_tpa_t_set_mux(boolean state)
{
	unsigned32 status = TPA_AM_MUX_BIT;

	TR_DEBUG1(HWP_SOFTWARE, BIT_4, 0, "ev_tpa_t_set_mux(%d):", state);
/*	if (state)
		evReg.Write (TLMODE, 0, 0x2);
	else
		evReg.Write (TLMODE, 0, 0x0); */
	TR_DEBUG1(HWP_SOFTWARE, BIT_4, 0, "ev_tpa_t_set_mux(): setting the function to 0x%08x",status);
}
		
/*
 * ev_tpa_t_set_exec:
 *	if state is TRUE then set the EXECUTE bit , otherwise unset the EXECUTE bit .
 */

void ev_tpa_t_set_exec(boolean state)
{
	unsigned32 status = TPA_AM_EXEC;

	TR_DEBUG1(HWP_SOFTWARE, BIT_4, 0, "ev_tpa_t_set_exec(%d):", state);
	if (state) {
		status |= TPA_A_EXEC;
	} 
	evReg.Write(TTMODE, 0, status);
	TR_DEBUG1(HWP_SOFTWARE, BIT_4, 0, "ev_tpa_t_set_exec(): setting the function to 0x%08x",status);
}
		

/*
 * ev_tpa_t_reset:
 *	resets the trillium bus.
 */
void ev_tpa_t_reset()
{
	TR_DEBUG0(HWP_SOFTWARE, BIT_4, 0, "ev_tpa_t_reset()");
}

