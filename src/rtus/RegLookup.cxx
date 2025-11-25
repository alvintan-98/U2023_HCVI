/* ***************************************************************************** */
/* *****************************************************************************
	File:		RegLookup.cxx
	Created:	9-14-92		Mark Deome

	Purpose:	Class to generate reverse lookup table to translate
			absolute address to register / pin pairs.

	History:
   ***************************************************************************** */
/* ***************************************************************************** */

#include <rtus_stubs.h>
/* ***************************************************************************** */

#define EVr_FMT_TYPES_MASK	0x3C
#define EVr_FMT_TYPES_SHIFT	2
#define EVr_PINS_PLUS_REGS	1024
#define EVr_TPA_BUS_MASK	0xFE000000

/* ***************************************************************************** */

evR_reg_lookup::
evR_reg_lookup ():
Inited (FALSE)
{
    for (int bus = 0; bus < EVr_NUM_BUSSES; bus++)
	for (int ii = 0; ii < EVr_MAX_FMT_TYPES; ii++)
	    fmts[bus][ii] = NULL;
}

/* ***************************************************************************** */

evR_reg_lookup::
~evR_reg_lookup ()
{
    if (Inited == TRUE) {
	for (int bus = 0; bus < EVr_NUM_BUSSES; bus++) {
	    if (fmts[bus][0] != NULL) {
		delete fmts[bus][0] -> regs;
		fmts[bus][0] -> regs = NULL;
		delete fmts[bus][0];
	    }
	    int ii = 0;
	    for ( ii = 0; ii < EVr_MAX_FMT_TYPES; ii += 2)
		fmts[bus][ii] = NULL;
	    for (ii = 1; ii < EVr_MAX_FMT_TYPES; ii += 2) {
		if (fmts[bus][ii] != NULL) {
		    if (fmts[bus][ii] -> regs != NULL)
			delete fmts[bus][ii] -> regs;
		    fmts[bus][ii] -> regs = NULL;
		    delete fmts[bus][ii];
		    fmts[bus][ii] = NULL;
		}
	    }
	}
    }
}
