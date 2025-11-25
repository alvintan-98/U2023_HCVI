/*
 *  This source file is the property of LTX Corporation.
 *          Copyright 1986 - 1989, LTX Corporation.
 */

/*
 *  inv_gpib.h - The GPIB inventory header file
 *
 *  Revision History:                                                   
 *
 *  02-07-24    tyf     Created
 */


#ifndef INV_GPIB_H
#define INV_GPIB_H

#include "pwrup_structs.h"
#include "sysgpib.h"

#define MAX_GPIB_STRING  (64)   /* Arbitrary max string length for a gpib response   */
#define MAX_GPIB_STR_CMD (256)  /* Arbitrary max string length for a gpib command    */

 
/******************************************************************************
 * GPIB INVENTORY TABLES
 * ----------------------
 * The following struct contains the inventory information
 * for sys and user gpib mounted hardware. 
 * The GPIB_QUERY_ENTRY struct gets sent to the TC, which
 * subsequently fills in the response substring.  
 * The GPIB_COMPARE_ENTRY struct compares the response string
 * with the response that is expected for each piece of hardware.
 ******************************************************************************/


/******************************************************************************
 * The GPIB_QUERY_ENTRY table is meant to carry all the information
 * necessary to query the specified gpib address for id information
 * and store the response.  Optimizations are performed to minimize the 
 * chances of making a query to an empty address, since then we have to 
 * wait for a gpib timeout.  The optimizations involve the head_set, tm_reqd, 
 * and tm_present fields.  tm_present is a flag that is set if the driver
 * for the ph_control for head set 'head_set' is loaded, and if the 'tm_reqd'
 * on the specified head is loaded.
 ******************************************************************************/
typedef struct
    {
    LWORD timeout                           ;    /* The timeout for no response on this device                     */  
    LWORD dev_clear                         ;    /* The time it takes for the device to finish after               */
                                                           /*     a device clear is sent                                     */
    TEXT  dev_clear_follow_char             ;    /* The AWS requires an additional char to follow a device         */
                                                           /*     clear after 5 ms to avoid a full memory test, which        */
                                                           /*     would take an additional 45 seconds                        */
    LWORD talk_delay                        ;    /* The delay between sending consecutive parts of the query       */
    COUNT          slot                     ;    /* The gpib address, or pseudo-slot number                        */
    HEAD_ID_TYPE   head_set                 ;    /* The head set that is required to perform the query             */
    WORD           tm_reqd                  ;    /* The driver that is required for the inventory call to work     */
    BOOL           tm_present               ;    /* A bool which describes if the tm_reqd is present               */
    BOOL           device_cleared           ;    /* A bool which records if the device clear time has been reached */
    BOOL           device_queried           ;    /* A bool which records if the device has been queried yet        */
    WORD           talk_handshake           ;    /* The end of identity handshake flag                             */
    TEXT  id_cmd_string[MAX_GPIB_STR_CMD]   ;    /* The string which is sent to the gpib device which sets it      */
                                                           /*     up to send back it's id.  The '|' character denotes that   */
                                                           /*     the string is to be broken and sent as separate strings    */
    TEXT  hdw_id_string[MAX_GPIB_STR_CMD]   ;    /* The string which is sent to the output window during powerup   */
                                                           /*     to inform the user what is being looked for on the gpib.   */
    TEXT  response_string[MAX_GPIB_STRING]  ;    /* An empty buffer which holds the response that is sent back     */
                                                           /*     after an id command is sent                                */
    } GPIB_QUERY_ENTRY;          
              
/******************************************************************************
 * The GPIB_COMPARE_ENTRY table is meant to carry all the information
 * necessary to match up against the id response that comes back from the 
 * gpib.  It also carries the part/rev/var/snum information to add to the 
 * inventory board database.  The serial number function is parsed out of
 * the return string, where possible, by functions specialized to do so.
 ******************************************************************************/
typedef struct                   
    {                            
    COUNT slot                    ;    /* The slot number to match up to the GPIB_QUERY_ENTRY slot    */
    COUNT pfx                     ;    /* The part number to add to the board database                */
    WORD  part                    ;    /* The part number to add to the inventory board database      */
    VOID ( *var_rev_snum )( BOARD_DATA *eeprom, TEXT *resp_string)  ;    
                                                 /* The parsing function that gets var, rev, and snum from the   
                                                  * instrument response string */
    TEXT  response_substring[MAX_GPIB_STRING] ;    /* The substring to match up against the GPIB_QUERY_ENTRY      */
                                                 /* response string.  A match on this and on slot constitute an */
                                                 /* identified piece of gpib hardware .                         */
    TEXT  found_string[MAX_GPIB_STRING]       ;    /* The string which is sent to the output window during powerup*/
                                                 /*     to inform the user what hardware was found              */
    }  GPIB_COMPARE_ENTRY;


/******************************************************************************
 * The GPIB_INVENTORY_TABLE table is meant to be a blank form which
 * is filled in to be specific to either the system gpib or the user
 * gpib.  This allows all the routines that deal with the gpib's to be
 * generic and purely table-driven.  Should we add more gpib's, the 
 * architecture should not change, only the data.
 ******************************************************************************/
typedef struct
    {
    HEAD_ID_TYPE        head_set              ;   /* The head set that we are on                                     */
    WORD                num_query_entries     ;   /* The number of line entries in the GPIB_QUERY_ENTRY table        */
    GPIB_QUERY_ENTRY    *query_table          ;   /* The address of the GPIB_QUERY_ENTRY table                       */
    WORD                num_compare_entries   ;   /* The number of line entries in the GPIB_COMPARE_ENTRY table      */
    GPIB_COMPARE_ENTRY  *compare_table        ;   /* The address of the GPIB_COMPARE_ENTRY table                     */
    WORD                device_type           ;   /* The tmid number of the specified gpib bus                       */
    WORD                ren_opcode            ;   /* The opcode to turn on the remote enable                         */
    WORD                init_opcode           ;   /* The opcode to initialize the specified gpib bus                 */
    WORD                talk_opcode           ;   /* The opcode to talk to an address on the specified gpib bus      */
    WORD                listen_opcode         ;   /* The opcode to listen on an address on the specified gpib bus    */
    WORD                timeout_opcode        ;   /* The opcode to specify a bus timeout for an address on the       */
                                                            /*     specified gpib bus                                          */
    WORD                dev_clear_opcode      ;   /* The opcode to clear a device for an address on the specified    */
                                                            /*     gpib bus                                                    */
    WORD                glbl_clear_opcode     ;   /* The opcode to clear all the addresses on the specified gpib bus */
    WORD                max_glbl_clear_index  ;   /* This is the index number of the entry in the GPIB_QUERY_ENTRY   */
                                                            /*     table that has the maximum device clear time.  This is the  */
                                                            /*     time we have to wait for all the devices to clear if we     */
                                                            /*     send all the devices a device clear.                        */
    BOOL  slot_answered[MAX_GPIB_DEVICES]     ;   /* This is the array of slots that have been queried and answered  */       
    } GPIB_INVENTORY_TABLE;

#define GPIB_INVENTORY_TABLE_NULL_INIT  { 0, 0, NULL, 0, NULL, 0, 0, 0, 0, 0, 0, 0, 0, 0, FALSE }

extern BOOL virtual_gpib_read;

extern VOID  inventory_GPIB_portable ( VOID **err_queue );
extern BOOL  get_user_gpib_crate ( GPIB_INVENTORY_TABLE *user_gpib_inv_table );
extern BOOL  get_sys_gpib_crate ( GPIB_INVENTORY_TABLE *sys_gpib_inv_table );
extern BOOL  gpib_board_manager ( COUNT crate, GPIB_INVENTORY_TABLE *gpib_inv_tab);
extern BOOL  op_gpib_fill_in_crate_info (void);

#endif /* INV_GPIB_H */
