//////////////////////////////////////////////////////////////////////
//             Copyright 2004, LTX Corporation, Westwood, MA
//
// Author: Yufeng Xiong
// crate_utils.cxx  --  
// 
//////////////////////////////////////////////////////////////////////

#include "include/inv_bif_funct.h"
#include <byteswap.h>


#ifdef UNUSED_CADENCE
/*-h- void get_eeprom_by_crate_slot ( DSP_HDR *msg )
 *
 *  Read the entire id eeprom on the specified board.  Boards are
 *  specified by crate number and slot number.  Slot number 0 is
 *  considered to be the backplane.  Crate 0 is the TC.
 *
 */
void get_eeprom_by_crate_slot ( DSP_HDR *msg )
    {
    COUNT       slot ;
    COUNT       crate;
    LWORD       status = STS_OK;
    WORD        mask ;
    BOOL        ok = TRUE;
    ID_EEPROM   eeprom;
    STS         sts;

    WORD  *data;
    WORD  n;
    LWORD crate_slot;

    WORD               *sim_eeprom;
    SIM_EEPROM_DATA    *sim_eeprom_ptr;

    /* initialize response buffer and eeprom record */
    memset( &eeprom, 0, sizeof(ID_EEPROM) );

    /* read crate number */
    if( tc_msg.read_data ( &crate, sizeof(COUNT), sts ) == FALSE)
        ok = FALSE;

    /* read slot number */
    if( ok )
        if( tc_msg.read_data ( &slot, sizeof(COUNT), sts  ) == FALSE)
            ok = FALSE;
    
    if( !ok )
        {
        status = TC_INTERNAL_ERROR;
        tc_msg.reply_nodata_cmd ( msg->cmd+1, status );
        return;
        }

    /* check the crate number */ //change to include digital/extm crates
    if( !Not_Fusion_Pseudo_Crate (crate)) //!Is_Legal_Crate( crate ) )
        {
        status = EE_BAD_CRATE_NUM;
        tc_msg.reply_nodata_cmd ( msg->cmd+1, status );
        return;
        }
 
    
    crate = head_crate_kluge (crate) ;

    if(1)   /* do standard inventory */
        {

/* Determine the eeprom mask.
 */
        get_eeprom_enable (crate,slot,&mask,&status);
    
        if (status)
            {
            tc_msg.reply_nodata_cmd ( msg->cmd+1, status ) ;
            return ;
            }

/* Allocate room on the stack for the data then read the eeprom.
 */
        if(using_sim)
        {
            if ( sim_eeprom_data )
            {
                crate_slot = ( crate << 16 ) + slot;
                sim_eeprom_ptr = sim_eeprom_data;
                sim_eeprom = NULL;
                for ( n = 0 ; n < sim_eeprom_number_of_slots; n++ )
                    {
                    if ( sim_eeprom_ptr->crate_slot == crate_slot )
                        {
                        sim_eeprom = (WORD *)sim_eeprom_ptr;
                        break;
                        }
                    sim_eeprom_ptr++;
                    }
                if ( sim_eeprom )
                    {
                    for ( data = (WORD *)(&eeprom), n = 0 ; n < 16 ; n++ )
                        data [ n ] = sim_eeprom [ n ];
                    }
            }
        }
    }


    tc_msg.write_data_close (msg->source, msg->cmd+1, 1,
                             &eeprom, sizeof(ID_EEPROM), status);
    
    }
#endif // UNUSED_CADENCE


#ifdef UNUSED_CADENCE
/*-h- void call_get_socket_adapter ( DSP_HDR *msg )
 * msg - the message which triggered that function
 *
 * this is the server function for TC_GET_SOCKET_ADAPTER DSP message
 * it takes the level number from the message,
 * calls inv_get_socket_adapter with that parameter
 * and sends response with returned parameters
 */
void call_get_socket_adapter ( DSP_HDR *msg )
{
    WORD level;
    WORD part;
    WORD var;
    STRING rev;
    WORD word_rev;
    LWORD status=STS_OK;
    STRING serial_num;
    STS sts;
    
    /* first of all read the level number */
    tc_msg.read_data ( &level, sizeof(WORD), sts  );

    /* call the function */
    inv_get_socket_adapter( level, &part, &var, &rev, &status, &serial_num );

    /* if error (given leven doesn't exist) */
    if( status != STS_OK )
    {
        /* send the reply and quit */
        tc_msg.reply_nodata_cmd ( msg->cmd+1, status );
        return;
    }

    /* convert revision back to word */
    strncpy( (TEXT*)(&word_rev), rev.txt, sizeof(WORD) );
    
    /* send back the requested information */
    tc_msg.write_cmd ( msg->source, msg->cmd+1, 1, status, NO);
    
    /* write part number */
    tc_msg.write_data (&part, sizeof(WORD), sts );
    
    /* write variation */
    tc_msg.write_data (&var, sizeof(WORD), sts );
    
    /* write revision and send the message */
    tc_msg.write_data (&word_rev, sizeof(WORD), sts );
    tc_msg.close_write (sts);
    
    return;
}
#endif // UNUSED_CADENCE


//
// Local Variables:
// c-file-style: "envision"
// End:
//

