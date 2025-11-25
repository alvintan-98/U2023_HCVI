#ifndef EV_STORED_STATE_H
#include <ev_stored_state.h>
#endif

/* ***************************************************************************** */

void ev_StoredState::
WriteDigSS (reg_names reg, int32 instance, unsigned32 data)
{
    if (DigSS == NULL){
	DigSS = new ev_DPM_SS;
    }
    DigSS->Write (reg, instance, data);
}

/* ***************************************************************************** */
