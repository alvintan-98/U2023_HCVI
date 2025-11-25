/* *****************************************************************************

    File:      VX6_physical_config.cxx

    Created:   Dinesh Kumar

    Purpose: 

    Limitations and Side Effects:

    Coding and Maintenance Information:

    History:

************************************************************************************/#include <sys/stat.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <tr_typedefs.h>
#include <rtus_bit_codes.h>
#include <tester_config.h>
#include <rtus_stubs.h>
#include <tr_error_codes.h>
#include <shmem_struct.h>
#include <tr_error_handler.h>
#include <rtts_stubs.h>
#include <primitives.h>
#include <tester_struct.h>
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

evC_board_types_t 
evC_get_board_id (unsigned32 board_id, reg_names reg)
{
    evC_board_types_t bd_type = EVb_BD_NOT_INSTALLED;
      switch (reg) {
#if 0 || defined (VX6_TEMPNT)

      case PEXBID:
	bd_type = get_fusion_board_type (evC_pecvx_types, (evC_board_types_t)(board_id >> 27));
	break;
      case VXBDID:
	bd_type = get_fusion_board_type (evC_vxbuf_types, (evC_board_types_t)(board_id >> 27));
	break;
      case FACBID:
	bd_type = get_fusion_board_type (evC_facb_types, (evC_board_types_t)(board_id >> 27));
	break;
      case TMBBID:
	bd_type = get_fusion_board_type (evC_tmbd_types, (evC_board_types_t)(board_id >> 27));
	break;
      case TLBBID:
	bd_type = get_fusion_board_type (evC_tlbd3_types, (evC_board_types_t)(board_id >> 27));
	break;
	
#else
    /* Fusion HF boards are grouped by the board ID register name */
    /* Fusion HF PEC and CTMUX board ID field is bits 31-26 */
    /* all other Fusion HF board ID fields are bits 31-27 */

    /* Check the array of valid board types for this board ID register name */
    /* and get the actual board type.                                       */
   
      case PEBDID:
	  bd_type = get_fusion_board_type (evC_pe_types, (evC_board_types_t)(board_id  >> 26));
	  break;

#ifdef CTMUX_UNCANCELLED
      case CXBID:
	  bd_type = get_fusion_board_type( evC_ctmux_types, (evC_board_types_t)(board_id >> 26));
	  break;
#endif //#ifdef CTMUX_UNCANCELLED

      case CBBDID:
	  bd_type = get_fusion_board_type (evC_cbif_types, (evC_board_types_t)(board_id >> 27));
	  break;

      case FABID:
	  bd_type = get_fusion_board_type (evC_farm_types, (evC_board_types_t)(board_id >> 27));
	  break;

      case DWBBID:
	  bd_type = get_fusion_board_type (evC_dwbf_types, (evC_board_types_t)(board_id >> 27));
	  break;

      case TSBDID:
	  bd_type = get_fusion_board_type (evC_tsint_types, (evC_board_types_t)(board_id >> 27));
	  break;

      case TTBID:
	  bd_type = get_fusion_board_type (evC_tpat_types, (evC_board_types_t)(board_id >> 27));
	  break;

      case TLBBID:
	  bd_type = get_fusion_board_type (evC_tlbd_types, (evC_board_types_t)(board_id >> 27));
	  break;

      case FLBID:
	  bd_type = get_fusion_board_type( evC_flbd_types, (evC_board_types_t)(board_id >> 27));
	  break;
      case TRBDID:
	  bd_type = get_fusion_board_type( evC_trignt_types, (evC_board_types_t)(board_id >> 27));  
	  break;
#endif // if defined (VX4) || defined (VX6_TEMPNT)

      default:
	  bd_type = EVb_BD_NOT_INSTALLED;
      }

      return bd_type;

}


/* ***************************************************************************** */
int32 evC_get_board_bibb_rev(evC_board_types_t bd_type, int32 instance){

    int32 bibb_rev, error_flg;

    if(bd_type == EVb_PECFX)
	bibb_rev = tr_read_int (TPA_0, _PEREV, instance, &error_flg);
    if(bd_type == EVb_FACB)
	bibb_rev = tr_read_int (TPA_0, _FCREV, instance, &error_flg);
    if(bd_type == EVb_TMBD)
	bibb_rev = tr_read_int (TPA_0, _TMREV, instance, &error_flg);
    return bibb_rev;
}
/* ***************************************************************************** */
