/*
**  Copyright 1985-1994, LTX Corporation, Westwood, MA
**
**  tc_crate_data.h -  header defining structure used to represent
**                      the state of a crate
**
**  Assumes:
**          include/head_util.h -- for HEAD_SET_TYPE
**          include/cctm_conv.h -- for MAX_CRATE_NUM
**          include/busses.h    -- for CRATE_MAX_TM_CNT
**
** Revision History:
**
**  02-05-16    phu     Disabled ALIGN_WORD and ALIGN_BYTE from struct defs
**  95-07-25    rjn     Fixed TBOOL to align on BYTE, not WORD
**  10-10-94    bkd     Added ALIGN_BYTE and ALIGN_WORD macros to structures to 
**                          enable correct struct alignment on SUNs.
**  11-14-91    FLB     Added multiple inclusion protection.
**                      Added needed inclusion of busses.h
**  08-20-89    FLB     Added field crate_config_ptr to struct CRATE_DATA_TC so that the 
**                          eeprom and tmen masks are now known to the TC rather than
**                          having to ask the TCIF whenever the info is needed.
**                          This also required the addition of struct's
**                          CRATE_CONFIG_HDR, SLOT_CONFIG_TYPE and 
**                          CRATE_CONFIG_TABLE_HDR as well as union CRATE_CONFIG_ENTRY 
**                          so that the crate configuration tables can be down-loaded 
**                          from TCIF.
**                          NOTE that the EEPROM BIFs can now use this data rather than
**                          requesting EEPROM masks from the TCIF.
**                      Added macros TH_Crate_Data_Index and Crate_Data_Table_Index 
**                          so that crate data can also be kept for Test Head crates.
**  07-13-89    FLB     Added field tm_tab to struct CRATE_DATA_TC so that the TMIDs
**                          for the crate's contents can be listed.
**  10-24-88    Dean    Change name CRATE_DATA to CRATE_DATA_TC
**                          to eliminate conflict with CRATE_DATA
**                          (TC_CRATE_DATA is a tc_cmd)
**                          as defined in include/pwrup_structs.h
*/
#ifndef TC_CRATE_DATA_H
#define TC_CRATE_DATA_H

#include "include/busses.h"
#include "include/proc_pwrup.hxx"
    /* Note that although the following macros require the inclusion of 
     * head_util.h and cctm_conv.h, this is purposely not done automatically
     * in order to eliminate the need for the many modules which need these data types
     * from depending upon cctm_conv.h which they do not need.
     */
#define TH_Crate_Data_Index     TH_Ctab_Index

//redefine this so the crate number and index are the same, I don't see any reason to make the
//test head special
#define Crate_Data_Table_Index(cr)  cr

/*                                                                      09-20-89 FLB
 *  The TM enable and EEPROM enable masks for all slots in a crate are now
 *  to be downloaded from the TCIF to the TC during powerup.  The data will
 *  be transferred using the following two structures as follows:
 *  
 *      CRATE_CONFIG_HDR    indicating the number of entries to be sent in the lists.
 *      WORD[]              list of crate numbers being configured.
 *                              The size of this list will be indicated by the 
 *                              'crate_id_count'.  Only one configuration table
 *                              will be created and all the indicated crates will 
 *                              point to the same table.
 *      SLOT_CONFIG_TYPE[] list of slots.
 *                              The size of this list will be indicated by the 
 *                              'crate_slot_count'.  The configuration table
 *                              will be created and all the data sent will be
 *                              directly loaded into this table.
 */

typedef struct
    {
    COUNT   crate_id_count ;
    COUNT   crate_slot_count ;
    } CRATE_CONFIG_HDR ;



typedef struct
    {
    COUNT  slot ;
    COUNT  tm_en ;      /*  4bits; TH<=6bits */
    WORD   eeprom_en ;  /* 16bits; TH<=7bits */
    } SLOT_CONFIG_TYPE ;



typedef struct
    {
    COUNT   linkage_count ; /* number of crates linked to this table */
    COUNT   slot_count ;    /* number of slots in this table */
    } CRATE_CONFIG_TABLE_HDR ;



typedef union
    {
    CRATE_CONFIG_TABLE_HDR  header ;
    SLOT_CONFIG_TYPE        slot_entry ;
    } CRATE_CONFIG_ENTRY ;



typedef struct
    {
    LWORD               base_addr ;
    CRATE_CONFIG_ENTRY *crate_config_ptr ;      /* pointer to slot config table */
    WORD                relay_reg ;
    WORD                sleep_reg ;         /* shadow register for sleeping TMs */
    WORD                mcast_reg ;         /* shadow for TM multicast register */
    WORD                pmclk_reg ;
    WORD                nmi_tm_mask ;
    TBOOL               powerup_ok ;
    TBOOL               active ;
    COUNT               tm_tab[CRATE_MAX_TM_CNT] ;
    } CRATE_DATA_TC ;

//data type defines
typedef struct
    {
    SLOT_INFO  *slot_info_ptr ;
    COUNT       slot_table_size ;
    COUNT       crate_list_size ;
    COUNT       crate_list[CRATE_DATA_TBL_SIZE] ;
    } CRATE_TYPE_INFO_TYPE ;
                 
#define ALL_TMS 0xFFFF

extern    LWORD configure_crates (CRATE_TYPE_INFO_TYPE   *cinfo_ptr);

#endif /* TC_CRATE_DATA_H */

