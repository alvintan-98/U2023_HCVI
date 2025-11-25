/*
  History:
*/

#include <stdio.h>
#include <ev_stored_block.h>
#include <FX1_RegHandler.hxx>

/********************************************************************************/
/* Basic Address/Data Pair Class						*/
/********************************************************************************/

extern int evH_reghandler_get_sim();

boolean evSS_AddrDataPair::
Execute()
{
	int32 FinalSize = Size(); /* This saves one load from memory per loop */
	bool HssValid = (evH_reghandler_get_sim() ? false : true);

	for(int cnt = 0; cnt < FinalSize; cnt++) {
	    if (tr_sp->hwp_to_hw) {
		if(APtr[cnt] & ~0x00FFFFFF) {	/* Check whether its valid register address or cache update address */
			*((unsigned32 *)APtr[cnt]) = Data[cnt];	/* do the write */
		}
		else {
			if (HssValid)
				ev_HssBox->poke(APtr[cnt], Data[cnt]);
		}
	    }
	    else {
		if(Type() == CatchUpdate)
		    *((unsigned32 *)APtr[cnt]) = Data[cnt];	/* do the write */
	    }
	}
	return TRUE;	/* always TRUE for executing address/data pairs */
}

/********************************************************************************/
/* LTX_AddrDataPair_BLK:	Address/Data Pairs over the LTX bus 		*/
/********************************************************************************/

boolean LTX_AddrDataPair_BLK::
Execute()
{
	int32 FinalSize = Size(); /* This saves one load from memory per loop */
	bool HssValid = (evH_reghandler_get_sim() ? false : true);
	for(int cnt = 0; cnt < FinalSize; cnt++) {
#if 1	/* only for real TPA stuff */
#if !defined(NO_TPAT)
		if(APtr[cnt] & ~0x00FFFFFF) {	/* Check whether its valid register address or cache update address */
			*((unsigned32 *)APtr[cnt]) = Data[cnt];	/* do the write */
		}
		else {
			if (HssValid)
				ev_HssBox->poke(APtr[cnt], Data[cnt]);		
		}
#endif
#endif
	}
	return TRUE;	/* always TRUE for executing address/data pairs */
}

