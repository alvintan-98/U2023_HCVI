//////////////////////////////////////////////////////////////////////
//             Copyright 2002, LTX Corporation, Westwood, MA
//
// Author: Yufeng Xiong
// bd_utils.cxx  --  
//
// this file provides some board utility functions
//////////////////////////////////////////////////////////////////////
#include <ctype.h>
#include <stdio.h>

#include "include/pwrup.h"  //for some constants definition

#include "include/inv_comm_defs.h"
#include "include/tc_bif_structs.h"

/*-h- WORD  major_rev_id (WORD rev_lvl)
 *  
 *  Determine major rev level from the character rev field
 *....................................................................
 */
WORD major_rev_id (WORD rev_lvl)  
    {
    TEXT    id ;  

    id = (TEXT)(rev_lvl >> 8) ; /* get the high order byte as major rev letter */

    if ( (id >= '0') && (id <= '9') )
        {
        return (rev_lvl & NUM_REV_MASK) ;
        }
    else    /* non-numeric is assumed to be alpha */
        {
        return (rev_lvl & ALPHA_REV_MASK) ;
        }
    }

static TEXT serial_text[SERIAL_NO_LEN];

//this function convert the serial number from numeric format to text format
//the caller of this function must make a local copy of the return to use it
TEXT* get_serial_num_text(LWORD snum)
    {
    LWORD snum_num  = (LWORD) ( snum &  SERIAL_MASK  );
    if ( SERIAL_MASK == snum_num )  snum_num = 0L;

    char snum_char = (char) ( snum >> SERIAL_SHIFT );
    if ( ! isalpha ( snum_char ) )    snum_char = ' ';

    sprintf ( serial_text, "%1c%-8.8ld", snum_char, snum_num );
    return serial_text;
    }

//
// Local Variables:
// c-file-style: "ltx"
// End:
//

