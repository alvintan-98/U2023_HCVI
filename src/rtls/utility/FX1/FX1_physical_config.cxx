/* *****************************************************************************

    File:      FX1_physical_config.cxx

    Created:   Dinesh Kumar

    Purpose: 

    Limitations and Side Effects:

    Coding and Maintenance Information:

    History:

************************************************************************************/
#include <sys/stat.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <rtus_bit_codes.h>
#include <unistd.h>

static evC_board_types_t get_fusion_board_type (board_names_struct *fusion_bds, evC_board_types_t bd_id)
{
    /* search the Fusion board ID to board type array for a match */
    int32 ii = 0;

    while (fusion_bds[ii].bd_type != EVb_LAST_BOARD) {
	if ((int)fusion_bds[ii].bd_id ==(int) bd_id)	/* found our board */
	    return (fusion_bds[ii].bd_type);
	ii++;
    }
    return bd_id;
}
/* ***************************************************************************** */
evC_board_types_t 
evC_get_board_id (unsigned32 board_id, reg_names reg)
{
    evC_board_types_t bd_type = EVb_BD_NOT_INSTALLED;
      switch (reg) {
      case PEXBID:
	bd_type = get_fusion_board_type (evC_pecvx_types, (evC_board_types_t)(board_id >> 27));
	break;
      case FACBID:
	bd_type = get_fusion_board_type (evC_facb_types, (evC_board_types_t)(board_id >> 27));
	break;
      case TMBBID:
	bd_type = get_fusion_board_type (evC_tmbd_types, (evC_board_types_t)(board_id >> 27));
	break;
      default:
	  bd_type = EVb_BD_NOT_INSTALLED;
      }
      return bd_type;
}

/* ***************************************************************************** */

/* ***************************************************************************** */

/* ***************************************************************************** */
