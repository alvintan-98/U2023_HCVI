/********************************************************************************

	File:		ev_SetBFT_oint.cxx
		
	Created:	Mei-Mei Su
	Date:		Aug 26, 1991

	Sets the current working BFT to the ID number in value.

 ********************************************************************************/

#include <tpa_context.h>
#include <ev_stored_state.h>

int32 evR_SetBFT_driver (int32 param, int32 instance, tr_float_t value, float64, int32 range)
{
	TR_DEBUG4(OINT,BIT_5,0,"evR_SetBFT_driver(%d,%d,%08x,%d)",
		param,instance,value,range);

	int CalID = (int) (value != TR_NO_FLOAT ? value : 0); /* defaults to 0 */

	EV_ASSERT0 (cxt != NULL, "evR_SetBFT_driver: no context!");
	if ((CalID < cxt->FocusCal.Size()) && (cxt->FocusCal.GetBFT(CalID) != NULL)) {             /* Verify that the BFT exists for CalID */
	    cxt->FocusCal.SetCal(CalID);
	}
	else {
	    /* since the bft object doesn't exist for the CalID, set the CalID to standard cal */
	    cxt->FocusCal.SetCal(0);
	}

	TR_DEBUG0(OINT,BIT_5,0,"evR_SetBFT_driver Exits");
   return 0;  /* Added for C++3.0 compatability   Neela */
}

int32 evR_SetFNId_driver (int32 param, int32 instance, tr_float_t value, float64, int32 range)
{
	TR_DEBUG4(OINT,BIT_5,0,"evR_SetFNId_driver(%d,%d,%08x,%d)",
		param,instance,value,range);
	if (range == -1) {
	    // reset SEGEN
	    evReg.Write (SEGEN, 0, 0x1FFFF);
	    TR_DEBUG0(OINT,BIT_5,0,"  Resetting SEGEN to FFFF.\nevR_SetFNId_driver Exits");
	    return 0;
	}
	if ((range > 0) && (Current_SS_Open != NULL) && (evInStoredState() == TRUE))
	    Current_SS_Open -> SetFlowNodeID (range);

	ev_conf.SetCurrentFlowNodeId (range);

	TR_DEBUG0(OINT,BIT_5,0,"evR_SetFNId_driver Exits");
   	return 0;
}

int32 evR_exec_mode_driver (int32 param, int32 instance, tr_float_t value, float64, int32 range)
{
	TR_DEBUG4(OINT,BIT_5,0,"evR_exec_mode_driver(%d,%d,%08x,%d)",
		param,instance,value,range);
	int exec_mode =  (int) (value != TR_NO_FLOAT ? value : 0); /* defaults to 0 */

	if (range > 0) {	// VSegmentId passed down though "range"
	    evReg.Write (VSEGEN, 0, range);
	    evReg.Write (EXECMODE, 0, EVr_EXECMD_WP | exec_mode);
	    evReg.Write (VSEGEN, 0, -1);
	}
	else {
	    evReg.Write (EXECMODE, 0, EVr_EXECMD_WP | exec_mode);
	}
	return 0;
}
