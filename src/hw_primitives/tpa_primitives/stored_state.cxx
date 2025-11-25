
/*

  History:
    06-17-97  vas  Revised for improved register R/W handling (SPR LTXtr11584)

*/

#include <hwp.h>
#include <ev_stored_state.h>

boolean InStoredStateMode = FALSE;	

/****************************************************************/
/* Switch reg_info to Stored State capture mode 		*/
/****************************************************************/
void ev_SwitchToSS()
{
	TR_DEBUG1(EV_STORED_STATE, BIT_7, 0, 
		"ev_SwitchToSS(): Entering... InStoredStateMode = %s",
		(InStoredStateMode ? "TRUE" : "FALSE"));
	evReg.UpdateControl(EVr_StoredStatedOn);  /* switch register write to SS */
	InStoredStateMode = TRUE;
	TR_DEBUG0(EV_STORED_STATE, BIT_7, 0, "ev_SwitchToSS(): Done");
}


/****************************************************************/
/* Switch reg_info to Back to normal Tester I/O mode.		*/
/****************************************************************/
void ev_SwitchToNormal()
{
	TR_DEBUG1(EV_STORED_STATE, BIT_7, 0, 
		"ev_SwitchToNormal(): Entering... InStoredStateMode = %s",
		(InStoredStateMode ? "TRUE" : "FALSE"));
	evReg.UpdateControl(EVr_StoredStatedOff);  /* switch register write back to normal */
	InStoredStateMode = FALSE;
	TR_DEBUG0(EV_STORED_STATE, BIT_7, 0, "ev_SwitchToNormal(): Done");
}


/****************************************************************/
/* return current state of Stored State.                        */
/****************************************************************/
boolean evInStoredState()
{
    return InStoredStateMode;
}


/****************************************************************/
/* encode the write request in to a catch all exception routine */
/****************************************************************/
void ev_SS_Exception(reg_names reg_name, int32 instance, int32 value)
{
	TR_DEBUG3(EV_STORED_STATE, BIT_8, 0, 
		"ev_SS_Exception(reg_name = %d, instance = %d, value = %d",
		reg_name, instance, value);
	evReg.UpdateControl(EVr_StoredStatedOff);  /* switch register write back to normal */
	evReg.Write(reg_name, instance, value);
	evReg.UpdateControl(EVr_StoredStatedOn);  /* switch register write to SS */
	unsigned32 Addr = ev_ss_RMW_encode(reg_name, instance);
	Current_SS_Open->Write(ev_sb_blk::RMW_Catch, Addr, value);
}

