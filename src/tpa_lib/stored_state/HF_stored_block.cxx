/* ***************************************************************************** */
/* HF_stored_block.cxx */
/* Separated out from D50_stored_block.cxx as hardware specific functions for
   HF and HFi testers. The X series specific code can be found in the sub
   directories such as FX1. */

#include <stdio.h>
#include <reg_arrays.h>
#include <hwp.h>
#include <ev_id.h>
#include <d_list.h>
#include <ev_stored_block.h>
#include <ev_stored_state.h>
#include <tpat1_malloc.hxx>
#include <D50_stored_block.h>

/********************************************************************************/
/* Basic Address/Data Pair Class						*/
/********************************************************************************/

boolean evSS_AddrDataPair::
Execute()
{
	unsigned32 *ptr = Data;
	register int32 FinalSize = Size(); /* This saves one load from memory per loop */

	for(int cnt = 0; cnt < FinalSize; cnt++) {

/* commented out because it takes over 1 uSecond
		RTTS_TRACE2 ( EV_STORED_BLOCK, "evSS_AddrDataPair:: (%08x , %08x)",
			*ptr, *(ptr + 1));
*/

#if defined(PHASE_TPA)	/* only for real TPA stuff */
#if !defined(NO_TPAT)
		*((unsigned32 *) (*ptr) ) = *(ptr + 1);	/* do the write */
#endif
#elif defined(PHASE_TPA_SIM)
		if(Type() == CatchUpdate)
		    *((unsigned32 *) (*ptr) ) = *(ptr + 1);	/* do the write */
#endif
		ptr += Units;
	}
	return TRUE;	/* always TRUE for executing address/data pairs */
}

/********************************************************************************/
/* LTX_AddrDataPair_BLK:        Address/Data Pairs over the LTX bus             */
/********************************************************************************/

boolean LTX_AddrDataPair_BLK::
Execute()
{
        unsigned32 *ptr = Data;
        register int32 FinalSize = Size(); /* This saves one load from memory per loop */
        for(int cnt = 0; cnt < FinalSize; cnt++) {

/* commented out because it takes over 1 uSecond
                RTTS_TRACE2 ( EV_STORED_BLOCK, "evSS_AddrDataPair:: (%08x , %08x)",
                        *ptr, *(ptr + 1));
*/

#if defined(PHASE_TPA)  /* only for real TPA stuff */
#if !defined(NO_TPAT)
                *((unsigned32 *) (*ptr) ) = *(ptr + 1); /* do the write */
#endif
#endif
                ptr += Units;
        }
        return TRUE;    /* always TRUE for executing address/data pairs */
}

