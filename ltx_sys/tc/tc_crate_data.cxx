/*
**             Copyright 1985, 1988-1994 LTX Corporation, Westwood, MA
**
** tc_crate_data.c  -   declaration of structure containing all data pertinent to 
**                          current state of all hardware in all crates
**
**  Revision History:
**
**  02-12-04    son     ALIGNMENT: removed TCOS-related codes
**  02-07-22    ming    ALIGNMENT: Changed to use tc_msg.
**  99-04-23    aday    Cadence / Envision speedup project - sun based TC
**  06-16-94    bkd     Removed conditional test that was always false from
**                          sense_pm_bidir() routine.
**  09-23-91    FLB     Converted code to be ANSI compliant.
**  06-20-90    FLB     Added routine crate_configured so that bif's can determine
**                          if a particular crate has been configured as part of the
**                          system.
**  03-19-90    FLB     Added routines drive_pm_bidir, clear_pm_bidir and 
**                          sense_pm_bidir to handle maintaining the directional state 
**                          of the bidirectional lines in all crates.
**                      Changed routine init_crate_data to set all Crate Controllers 
**                          to listen on the PM Clock Bus as a proper initial state
**                          to match that which is in the tc_crate_data_table.
**                      Added static array crate_driving_pm_bidir_line and modified
**                          routine init_tc_crate_data to initialize it also.
**  09-27-89    FLB     Changed routine crate_slot_ptr to validate the crate number
**                          so that it will not over-index the tc_crate_data table.
**  09-20-89    FLB     Added knowledge of the new field crate_config_ptr 
**                          to routine init_tc_crate_data.
**                      Changed the declaration of the tc_crate_data_table from
**                          [MAX_CRATE_NUM+1] to [TH_Crate_Data_Index(MAX_HEAD_NUM)+1]
**                          so that the Test Head crates can be included without
**                          excessive space being wasted.
**                      Added routine configure_crates to accept the
**                          crate_config table for a set of crates from the TCIF.
**                      Added routines get_tm_enable and get_eeprom_enable along 
**                          with private routine crate_slot_ptr to 
**                          perform the search of a crate's config_table and 
**                          return an appropriate value and status
**                          for the given crate and slot.
**  07-13-89    FLB     Added routine init_crate_data so that the crate data table
**                          can be automatically initialized without without having to
**                          alter this file when the value of MAX_CRATE_NUM changes.
**                      Deleted aggregate initialization of table tc_crate_data since this
**                          will now be done by the new init_crate_data routine rather
**                          than by compile-time aggregate.
**                      Added code to routine init_crate_data to initialize the new
**                          tm_tab field of the crate data table records.
**                      Added routine cctm_to_tmid so that the nmi interrupt handler
**                          has a means of determining which TM is causing the interrupt.
**  06-06-89    FLB     Added includes of files head_util.h, tm_types.h, and cctm_conv.h
**                          since they are now needed.
**                      Changed from using MAX_CRATE to using MAX_CRATE_NUM.
**  10-24-88    Dean    Add entries for test heads,
**                          clear all ACTIVE fields,
**                          add crate_data_ct
*/                

#include "include/tc_crate_data.h"
#include "include/tc_sts.h"
#include "include/ee_sts.h"
#include "include/tc_mm.h"


#include "include/tester_board_database.hxx"
#include <sys/types.h>

/* 
** The structure of the tc_crate_data table should be kept private to this
** 'package of routines.  Although the shadow registers and base addresses kept 
** here are known to other routines in the system, new fields should remain as
** private as possible.  Particularly the complex fields.
*/
CRATE_DATA_TC   tc_crate_data[TH_Crate_Data_Index+1] 
			= { 0, NULL, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
			          0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 } ;

COUNT    crate_data_ct = sizeof(tc_crate_data) / sizeof (CRATE_DATA_TC);


/* 
** Since the state of the crate controllers is maintained here, the knowledge of which
** crate is driving which PM bidirectional clock line must also be kept here.  This
** will allow the routine which causes a crate to drive a line to also stop any other
** crate from driving it also.
** Although there are 4 bidirectional clock lines, the array is of size 5 so that
** it can be indexed by the clock number.  Crate number 0 will be used to indicate that
** the line is not being driven by any crate controller.
*/
static WORD    crate_driving_pm_bidir_line[5] ;

static CRATE_CONFIG_ENTRY *crate_slot_ptr 
    (
    COUNT   crate,
    COUNT   slot,
    LWORD  *status
    );


extern BOOL using_sim;


/*-h- COUNT cctm_to_tmid (cctm)
**
**      WORD    cctm ;
**
*/
COUNT cctm_to_tmid(WORD cctm)
    {
    return (tc_crate_data[CCTM_To_CC(cctm)].tm_tab[CCTM_To_TM_EN(cctm)]) ;
    }


/*-h- static CRATE_CONFIG_ENTRY *crate_slot_ptr (crate, slot, status)
**
**  COUNT   crate ;
**  COUNT   slot ;
**  LWORD  *status ;
*/
static CRATE_CONFIG_ENTRY *crate_slot_ptr(COUNT crate, COUNT slot, LWORD *status)
    {
    COUNT               table_index ;
    CRATE_CONFIG_ENTRY *slot_ptr ;
    COUNT               slots_left_to_check ;

    //change to include digital/extm crates
    if (Not_Fusion_Pseudo_Crate(crate))//Is_Legal_Crate (crate))
        {
        table_index = Crate_Data_Table_Index (crate) ;
        slot_ptr    = tc_crate_data[table_index].crate_config_ptr ;
    
        if (slot_ptr == NULL)
            {
            *status = EE_CRATE_NOT_PRESENT ;
            }
        else
            {
            slots_left_to_check = slot_ptr->header.slot_count ;
            slot_ptr++ ;
    
            while ( (slots_left_to_check > 0) && (slot_ptr->slot_entry.slot != slot) )
                {
                slot_ptr++ ;
                slots_left_to_check-- ;
                }
            if (slot_ptr->slot_entry.slot != slot)
                {
                *status = EE_UNKNOWN_SLOT ;
                slot_ptr = NULL ;
                }
            else
                {
                *status = STS_OK ;
                }
            }
        }
    else
        {
        *status  = EE_BAD_CRATE_NUM ;
        slot_ptr = NULL ;
        }
    return (slot_ptr) ;
    }


/*-h- VOID get_eeprom_enable (crate, slot, ee_en, status)
**
**  COUNT   crate ;
**  COUNT   slot ;
**  WORD   *ee_en ;
**  LWORD  *status ;
*/
VOID get_eeprom_enable(COUNT crate, COUNT slot, WORD *ee_en, LWORD *status)
    {
    CRATE_CONFIG_ENTRY *slot_ptr ;

    slot_ptr = crate_slot_ptr (crate, slot, status) ;

    if (slot_ptr == NULL)
        {
        *ee_en = (WORD)NO_EN ;
        }
    else
        {
        *ee_en = slot_ptr->slot_entry.eeprom_en ;
        }
    }


/*-h- VOID configure_crates ()
**
** Direct call version of the above function
*/
LWORD configure_crates (CRATE_TYPE_INFO_TYPE   *cinfo_ptr)
    {
    CRATE_CONFIG_ENTRY     *slot_table = NULL ;
    COUNT                   i = 0;
    COUNT                   table_index = 0;
    LWORD                   status = STS_OK;

    if (cinfo_ptr && cinfo_ptr->crate_list_size > 0)
        {
        for (i = 0 ; i < cinfo_ptr->crate_list_size ; i++)
            {
            table_index = Crate_Data_Table_Index(cinfo_ptr->crate_list[i]) ;
            slot_table  = tc_crate_data[table_index].crate_config_ptr ;
            if (slot_table != NULL)
                {
                tc_crate_data[table_index].crate_config_ptr = NULL ;

                    /* decrement number of crates using this table */
                slot_table->header.linkage_count -- ; 

                    /* free the table if there are no more users */
                if (slot_table->header.linkage_count <= 0)
                    {
                    tcfree (slot_table) ;
                    slot_table = NULL;
                    }
                }
            }
        if (cinfo_ptr->slot_table_size > 0)
            {
            /* 
            ** allocate the new slot config table
            ** (remember an entry for the header)
            */
            slot_table = (CRATE_CONFIG_ENTRY *)
                            tcalloc (sizeof(CRATE_CONFIG_ENTRY), cinfo_ptr->slot_table_size+1) ;
            if (slot_table == NULL)
                {
                status = TC_OUT_OF_MEMORY ;
                }
            else
                {
                status = STS_OK ;
                
                /* fill in the table header record */
                //first array element record the header, all others only the data - this design is so bizare!
                slot_table->header.linkage_count = cinfo_ptr->crate_list_size;
                slot_table->header.slot_count    = cinfo_ptr->slot_table_size;

                //data starts at 1 - get all data
                for (i = 1; i <= cinfo_ptr->slot_table_size; i++)
                    {
                    slot_table[i].slot_entry.slot = cinfo_ptr->slot_info_ptr[i-1].slot;
                    slot_table[i].slot_entry.tm_en = cinfo_ptr->slot_info_ptr[i-1].addr.tm_en;
                    slot_table[i].slot_entry.eeprom_en = cinfo_ptr->slot_info_ptr[i-1].eeprom;
                    }
                    /* fill in the tc_crate_data table pointers */
                for (i = 0 ; i < cinfo_ptr->crate_list_size ; i++)
                    {
                    table_index = Crate_Data_Table_Index(cinfo_ptr->crate_list[i]) ;
                    tc_crate_data[table_index].crate_config_ptr = slot_table ;
                    }
                }
            }
        }
    return status;
    }       
