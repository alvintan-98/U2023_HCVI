//////////////////////////////////////////////////////////////////////
//             Copyright 2004, LTX Corporation, Westwood, MA
//
// Author: Yufeng Xiong
// iu_utils.cxx  --  
//
// Inventory related util files
//////////////////////////////////////////////////////////////////////

#include "include/tc_dbg_macros.h"
#include "include/inv_bif_funct.h"
#include "include/cadence_set.h"
#include "include/tc_inventory_iudb.h"
#include "include/ps.ph"
#include "include/tc_main.ph"
#include "include/tc_pr.h"

/*-h- BOOL evxa_does_scm_support_iu (TEXT *iu_name)
 *
 * This procedure is called from EVXA optool as:
 *
 *       get_evxa_scm_chans ( <string_iu_name> [,<word_head> ] ] )
 *
 *
 * This function calls scm_inv_chans and passes in the iu_name and check_connect 
 * and head.  
 *
 * Returns TRUE if any channels of the IU are supported by the SCM  
 */
BOOL evxa_does_scm_support_iu(TEXT *iu_name)
    {
    BOOL check_connect=FALSE;
    LWORD  status  = STS_OK;
    INV_SET scm_channels = { 0, NULL };       
    WORD  scm_eeprom[EE_WORDS] = {0};
    WORD  sa_eeprom[EE_WORDS] = {0};
    BOOL  scm_installed = FALSE;
    BOOL  sa_installed = FALSE;
    INV_SET *channels_present = NULL;
	
    DEBUG_CODE  (TEXT chan_str[60];)

    DEBUG_CODE( if ( debug_msg ) pr (P_LOG, "Entering %s\n", "get_evxa_scm_chans" ); )
     
    if(using_sim)
    {
        sa_eeprom[EE_PART_IND] = 2821; /*dscm_ck_dut */
        sa_eeprom[EE_VAR_IND] = 01;
        scm_eeprom[EE_PART_IND] = 4353; /*dscm*/
        scm_eeprom[EE_VAR_IND] = 00; 
        sa_installed = TRUE;
        scm_installed = TRUE;
    }
    else
    {
        id_eeprom_tc ( TH_CC_HEAD_1, SLOT_SA, scm_eeprom );
        id_eeprom_tc ( TH_CC_HEAD_1, SLOT_SB, sa_eeprom );   
    
        if ( sa_eeprom[EE_PART_IND])
            {
            sa_installed = TRUE;
            sa_eeprom[EE_VAR_IND] = ((sa_eeprom[EE_VAR_IND] >> BITS ( BYTE )) & 0xff) ;
            }
     
        if ( scm_eeprom[EE_PART_IND])  /* Get scm channel support */
            { 
            scm_installed = TRUE;
            scm_eeprom[EE_VAR_IND] = ((scm_eeprom[EE_VAR_IND] >> BITS ( BYTE )) & 0xff) ;
            }
    }
    if (scm_installed && sa_installed && !strcmp ( iu_name, "scm" ))
    {
        check_connect = TRUE;
        scm_inv_chans ( check_connect, iu_name, &scm_channels, scm_eeprom[EE_PART_IND],
    								   scm_eeprom[EE_VAR_IND], sa_eeprom[EE_PART_IND], sa_eeprom[EE_VAR_IND] , &status);
    }
    else if (scm_installed && !sa_installed && !strcmp ( iu_name, "quick") )
    {
        /* If any scm is installed, and no SA quick_ck is supported */
        return TRUE;
    }
    else if (scm_installed)  /* get SCM supported channels for IU */
        {
		/* First Check if this IU is supported for any channels */
		channels_present = tc_inv_iu_all_chans ( iu_name, &status ); 
		if ( (channels_present) && ! (ltx_set_is_empty(*channels_present)) )
			{
			scm_inv_chans ( check_connect, iu_name, &scm_channels, scm_eeprom[EE_PART_IND],
										  scm_eeprom[EE_VAR_IND], sa_eeprom[EE_PART_IND], sa_eeprom[EE_VAR_IND] , &status);
		
			if ((!scm_channels.set_size) > 0) /* Try support from any_scm */
				{
				scm_inv_chans ( check_connect, iu_name, &scm_channels, 9999,0, 0, 0 , &status);
				}
	    	}
	    else
			{
	    	return FALSE; /* IU not present */
			}
        }

    else
        {
        /* Nothing to do, so we will just return FALSE */
        return FALSE;
        }              
   
    
	DEBUG_CODE ( if ( debug_msg ) { )
    DEBUG_CODE ( pr (P_LOG, "Returned from get_exva_scm_inventory().  Values are:\n"); )
    DEBUG_CODE ( pr (P_LOG, "    IU name = %s\n",iu_name ); )
    DEBUG_CODE ( pr (P_LOG, "    head  = %u\n", 1 ); )
    DEBUG_CODE ( pr (P_LOG," scm_eeprom = %4d-%02d\n",scm_eeprom[EE_PART_IND],scm_eeprom[EE_VAR_IND]);  )
    DEBUG_CODE ( pr (P_LOG," sa_eeprom = %4d-%02d\n",sa_eeprom[EE_PART_IND],sa_eeprom[EE_VAR_IND]);  )
    DEBUG_CODE ( pr (P_LOG, "    status = %lu\n", status  ); )   
	DEBUG_CODE ( } )
    
    if ( NULL == scm_channels.set_data || !scm_installed )
        {
        /* If we have no scm channels supported for this IU return FALSE */
        return FALSE;
        }
    
    if (scm_channels.set_size > 0)
        {
        /* If we have any scm channels supported for this IU return TRUE */     
		DEBUG_CODE ( if ( debug_msg ) )
             DEBUG_CODE (pr (P_LOG,"scm_channels.set_size = %d\n",scm_channels.set_size );)
           
        return TRUE;
        }

    return FALSE;
                
    }


//
// Local Variables:
// c-file-style: "envision"
// End:
//

