
/* 
 * This class provides a GTOM driver wrapper on top of tc_driver_comm
 *
 * 1/2005 Brune
 *
 */


#include <stdio.h>
#include <tpa_stage3.h>


#if  !defined(PHASE_TPA_SIM)


#else


int
tc_driver_GTOM::tc_driver_GTOM_action_execute( Action action, int num_channels, int* channels )
{
	int ret = 0;
	int dummy = 0;
	int *ret_ptr = &ret;
	commReady(TPA_2_TC,GTOM);
	writeData(TPA_2_TC, 1, sizeof(Action), (int *)&action);
	TR_DEBUG1(TC_DRIVERS,BIT_1,0," tc_driver_GTOM_action_execute: Action: %d: \n",action);
	switch( action )
	{
		case RESET:
			return ret;
		case CONNECT_PPMU:
		case CONNECT_CPMU:
		case DISCONNECT_PPMU:
		case DISCONNECT_CPMU:
			//tc_driver_GTOM_Dump(num_channels,channels);
			writeData(TPA_2_TC, num_channels, sizeof(int), channels);
			readData(TC_2_TPA, dummy, ret_ptr );
			return ret;

	}

}

#endif

// thise routines map our class into global space






