
/********************************************************************************

	File:		ev_StoredState.cxx
		
	Created:	Mei-Mei Su
	Date:		

	Execute an already created Stored State in the TPA.
	
 ********************************************************************************/

#include <rtts_stubs.h>
#include <tpa_context.h>


int32 evR_SS_Execute_driver (int32 param, int32 instance, tr_float_t value, float64, int32 range)
{
	TR_DEBUG5(OINT,BIT_6,0,"evR_SS_Execute_driver(%d,%d,%08x,%d)==> SSID == %d",
		param,instance,value,range,instance);

	EV_ASSERT0 (cxt != NULL, "evR_SS_Execute_driver: No context!");
	EV_ASSERT0 (cxt->ValidSSID(),"evR_SS_Execute_driver:: no valid SSID yet!");

	ev_ss_execute(range);

	TR_DEBUG0(OINT,BIT_6,0,"evR_SS_Execute_driver Exits");
   return 0; /* Added for C++3.0 compatability   Neela */
}
