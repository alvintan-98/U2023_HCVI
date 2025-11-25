/*  dlog_cmds.h - header file which contains all dsp_msg commands and their
 *              corresponding data structures used by the network dlog system.
 *
 *             Copyright 1986 - 1994, LTX Corporation, Westwood, MA
 *
 * Assumes:
 *
 *  "include/cmds.h"
 *  "include/dlog.h"
 *
 *  Revision History: 
 *
 *  02-04-22    phud     Removed ALIGN_WORD/ALIGN_BYTE from struct defs.
 *  95-11-09    sherryl - SPR 6988 - changed size of DLOG_SUMMARY_T while purifying CEX
 *  10-10-94    bkd     - Added ALIGN_BYTE and ALIGN_WORD macros to structures to 
 *                          enable correct struct alignment on SUNs.
 *  16-Jul-92   Sherryl - Added DLOG_MC_SORT and DLOG_INQ_MC_SORT.
 *  28-Apr-92   Sherryl - Added DLOG_PGM_UNLOAD so can differentiate between an
 *                          asynchronous close and program unload.
 *                        Added DLOG_DUMP_DATA so tcif can tell dlog server to dump data.
 *  17-Jan-92   Sherryl - Added DLOG_DBG_TIMING
 *  02-Dec-91   Sherryl - Added DLOG_FAIL_ALARM_FLTR, DLOG_SKIP_N, DLOG_TEST_NAME_FILTER
 *  27-Aug-91   Sherryl - Added #ifndef DLOG_CMDS_H to prevent double inclusion.
 *  10-08-90    JHP     - Added DLOG_NEW_FILE
 *  09-25-90    Alla    - added commands DLOG_INQ_PRINTER_ON  and DLOG_INQ_FORMAT_ON
 *  09-14-90    Alla    - added command DLOG_DLIST_FLTR_TEST_NAME
 *  04-16-90    Alla    - added command support for immediate mode dlist
 *                          to a printer: DLOG_DLIST_IO, DLOG_DLIST_PRINTER,
 *                          DLOG_SELECT_PRINTER,DLOG_DLIST_PRT_FMT,DLOG_DLIST_MAX_QUEUE,
 *                          DLOG_DLIST_ABRT_PRINTER,DLOG_DLIST_NEW_STATE,
 *                          DLOG_DLIST_FAIL_ALARM_FLTR,DLOG_DLIST_SKIP_N,
 *                          DLOG_QFILTER_OFF,DLOG_CMD_PRINTER_READY,DLOG_CMD_PRINTER_UID
 *                      - changed DLOG_TCM_CONNECTED 
 *  03-13-90    Alla    - added DLOG_ASYNCH_CLOSE
 *  12-21-89    Dick    - added command support for immediate mode filters
 *  02-25-89    Dick    - added DLOG_INQ_DLIST_IN, DLOG_DLIST_TCM CONNECTED
 *  01-21-88    Dale    - added DLOG_R_SUMMARY_T
 *  12-06-88    Alex    - added DLOG_SET_MAX_DEVS, DLOG_INQ_MAX_DEVS and
 *                          DLOG_MAX_DEVS_T.
 *  10-27-88    Dale    - added DLOG_NEW_KEYS
 *  10-27-88    Dale    - removed DLOG_REPORTING_OFF, DLOG_REPORTING_ON, 
 *                          and DLOG_REPORT_HEADERS
 *  09-10-88    Dick    - added DLOG_R_INQ_ON_T
 */

#ifndef DLOG_CMDS_H

/* ignore */

#define DLOG_CMDS_H
#include "ltx_std.h"

/* Summary constant args */

#define DLOG_LOT_TYPE       1
#define DLOG_SUBLOT_TYPE    2
#define DLOG_FINAL_TYPE     3
#define DLOG_PARTIAL_TYPE   4

#define SUMMARY_DST_FV          1
#define SUMMARY_DST_DEF_PR      2
#define SUMMARY_DST_FILE_NAME   3
#define SUMMARY_DST_PR_NAME     4

/* end_ignore */

#define DLOG_CLOSE          (DLOG_CMDS + 0x001)
#define DLOG_R_CLOSE        (DLOG_CMDS + 0x002)

#define DLOG_OPEN           (DLOG_CMDS + 0x003)
#define DLOG_R_OPEN         (DLOG_CMDS + 0x004)

#define DLOG_WRITE          (DLOG_CMDS + 0x005 + NO_REPLY_NEEDED) 

#define DLOG_FLUSH          (DLOG_CMDS + 0x007)
#define DLOG_R_FLUSH        (DLOG_CMDS + 0x008)

#define DLOG_CLEAR          (DLOG_CMDS + 0x009)
#define DLOG_R_CLEAR        (DLOG_CMDS + 0x00A)

#define DLOG_STATIC_INFO    (DLOG_CMDS + 0x00B)
#define DLOG_R_STATIC_INFO  (DLOG_CMDS + 0x00C)

#define DLOG_ASYNCH_CLOSE   (DLOG_CMDS + 0x00D + NO_REPLY_NEEDED)

#define DLOG_PGM_UNLOAD     (DLOG_CMDS + 0x00F + NO_REPLY_NEEDED)


/*   DLOG_FLUSH, DLOG_R_FLUSH */

typedef struct
    {  
    LCOUNT  seek ;               /* seek position before write           */
    BYTE    data[2] ;            /* data to write                        */
    } DLOG_FLUSH_T;



/*   DLOG_OPEN */

typedef struct
    {
    TEXT    pname[2] ;           /* Null Terminated Pathname             */
    } DLOG_OPEN_T;




typedef struct
    {  
    BYTE    data[2] ;            /* data to write                        */
    } DLOG_WRITE_T;      


/*-h-   VOID    DLOG_ASYNCH_INFO (info)                                     
 * 
 *      DLOG_KEY_REC...DLOG_FMT_REC...      info        - dlog header info 
 * 
 *      Dlog_asynch_info specifies additional dlog header information. 
 *      It differs from DLOG_INFO in that it does not require a 
 *      reply and that it is only sent from the dspif to network 
 *      programs that request information.  It is not accepted 
 *      as a command by the dspif. 
 */ 
 
#define DLOG_ASYNCH_INFO        (DLOG_CMDS + 0x013 + NO_REPLY_NEEDED)

/*-h-   VOID    DLOG_JOIN ()
 *
 *      Dlog_join provides a means of syncronizing dlog with the tc after
 *      an entire program of writes
 */

#define DLOG_JOIN           (DLOG_CMDS + 0x015)
#define DLOG_R_JOIN         (DLOG_CMDS + 0x016)

/*-h-   VOID    DLOG_ON ()                                          
 *
 *      Dlog_on requests the DLOG process to write DLOG DATA to
 *      current open dlog file.
 */

#define DLOG_ON             (DLOG_CMDS + 0x017)
#define DLOG_R_ON           (DLOG_CMDS + 0x018)

/*-h-   VOID    DLOG_OFF ()
 *
 *      Dlog_off requests the DLOG process not to write DLOG DATA to
 *      current open dlog file. 
 */

#define DLOG_OFF            (DLOG_CMDS + 0x019)
#define DLOG_R_OFF          (DLOG_CMDS + 0x01A)    

/*-h-   VOID    DLOG_DLIST_ON ()
 *
 *      Dlog_dlist_on requests the DLOG process to display DLOG DATA to
 *      dlog I/O pad.
 */

#define DLOG_DLIST_ON       (DLOG_CMDS + 0x01B)
#define DLOG_R_DLIST_ON     (DLOG_CMDS + 0x01C)

/*-h-   VOID    DLOG_DLIST_OFF ()
 *
 *      Dlog_dlist_off requests the DLOG process not to display DLOG DATA to
 *      dlog I/O pad.
 */

#define DLOG_DLIST_OFF      (DLOG_CMDS + 0x01D)
#define DLOG_R_DLIST_OFF    (DLOG_CMDS + 0x01E)

/*-h-   DLOG_R_INQ_ON_T DLOG_INQ_ON ()
 *
 *      Dlog_inq_on returns whether or not dlogging is on in the DLOG process.
 */

#define DLOG_INQ_ON         (DLOG_CMDS + 0x1F)
#define DLOG_R_INQ_ON       (DLOG_CMDS + 0x20)
              

typedef struct
    {
    BOOL    on ;     /* YES if on, NO if not */
    } DLOG_R_INQ_ON_T;


/*-h-   VOID    DLOG_DGET_REWIND ()
 *                                                                    
 *      Dlog_dget_rewind asks the DGET process to rewind the DGET file
 */

#define DLOG_DGET_REWIND    (DLOG_CMDS + 0x21)
#define DLOG_R_DGET_REWIND  (DLOG_CMDS + 0x22)

/*-h-   VOID    DLOG_DGET_SEARCH (key, value [, ...])
 *
 *      WORD        key
 *      LTX2_VALUE  value
 *      ...
 *
 *      Dlog_dget_search asks the DGET process to find the next record
 *      matching all of the keys called out in the message
 */

#define DLOG_DGET_SEARCH    (DLOG_CMDS + 0x23)
#define DLOG_R_DGET_SEARCH  (DLOG_CMDS + 0x24)

/*-h-   values  DLOG_DGET (keys)
 *
 *      WORD...     keys    = key1, key2, ...      numbers of keys for desired data
 *      LTX2_VALUE  values  = value1, value2, ...  values of corresponding data
 *
 *      Dlog_dget returns the values associated with the given keys,
 *      in order, from the next DLOG record which contains all the
 *      given keys.
 */

#define DLOG_DGET           (DLOG_CMDS + 0x25)
#define DLOG_R_DGET         (DLOG_CMDS + 0x26)

/*-h-   keys    DLOG_INQ_KEYS ()
 *
 *      LTX2_VALUE  key  = key_size, key_num, key_name, key_num, key_name ...
 *     
 *      Dlog_inq_keys returns the key table.
 */

#define DLOG_INQ_KEYS       (DLOG_CMDS + 0x27)
#define DLOG_R_INQ_KEYS     (DLOG_CMDS + 0x28)


typedef struct
    {     
    WORD        key_size ;   /* Key table size followed by key table which    */
                                       /* is (key_size * sizeof (DL_KEY_REC)) in length */
    } DLOG_R_INQ_KEYS_T;

 
/*-h-   VOID   DLOG_SUMMARY ()
 *
 *      DLOG_SUMMARY_T  summary  = lot_type, summary_type, file_name...
 *
 *      NOTE: the length of pname has +1 because MAX_PNAME is 1025.  Adding
 *      one causes the structure to be an even size.
 */

#define DLOG_SUMMARY        (DLOG_CMDS + 0x29)
#define DLOG_R_SUMMARY      (DLOG_CMDS + 0x2A)


typedef struct
    {     
    WORD    lot_type ; 
    WORD    summary_type ;
    WORD    dst_type ;
 
    union /* no endian issue */
        {
        WORD    dst_id ;
        TEXT    pname [MAX_PNAME+1] ;
        } dst ; 


    } DLOG_SUMMARY_T;


typedef struct
    {     
    BOOL    reset_dnum ; 

    } DLOG_R_SUMMARY_T;



/*-h-   VOID DLOG_NEW_KEYS ()
 *
 *      Dlog_new_key informs when a new keys table is received from the TC
 */

#define DLOG_NEW_KEYS       (DLOG_CMDS + 0x2B)                                         
#define DLOG_R_NEW_KEYS     (DLOG_CMDS + 0x2C)

/*-h-   DLOG_SET_MAX_DEVS, DLOG_INQ_MAX_DEVS and DLOG_R_INQ_MAX_DEVS
 *
 *      DLOG_SET_MAX_DEVS sets the sublot_max_devices field in the SUMMARY_
 *      INFO structure in order to print the report.
 *      DLOG_INQ_MAX_DEVS asks for the current sublot_max_devices value.
 *      DLOG_R_INQ_MAX_DEVS is the reply from dsp80/90.
 */

#define DLOG_MAX_DEVS   (DLOG_CMDS + 0x2D)                                           
#define DLOG_R_MAX_DEVS (DLOG_CMDS + 0x2E)

#define DLOG_INQ_MAX_DEVS   (DLOG_CMDS + 0x2F)
#define DLOG_R_INQ_MAX_DEVS (DLOG_CMDS + 0x30)


typedef struct
    {
    LWORD   max_devs ;      /* Max # of good devices in a sublot supplied   */
                                      /* by the operator.                             */
    } DLOG_MAX_DEVS_T ; 

   
/*-h- DLOG_R_INQ_ON_T DLOG_INQ_DLIST_ON ()
 *
 *      Dlog_inq_dlist_on returns whether or not immediated mode dlist is on 
 *      in the DLOG process.
 */

#define DLOG_INQ_DLIST_ON       (DLOG_CMDS + 0x31)
#define DLOG_R_INQ_DLIST_ON     (DLOG_CMDS + 0x32)


/*-h- VOID DLOG_DLIST_CONNECTED ()
 *
 *      Dlog_dlist_connected notifies dlog of the existance of a dlist_server
 *      connected to the tester.  This allows dlog to keep the dlist_server up 
 *      to date regarding environmental changes (dlist on/off etc).
 */

#define DLOG_DLIST_CONNECTED    (DLOG_CMDS + 0x33)
#define DLOG_R_DLIST_CONNECTED  (DLOG_CMDS + 0x34)

/*-f- VOID DLOG_DLIST_DISCONNECTED ()
 *
 *      Dlog_dlist_disconnected notifies dlog that an attached dlist_server has
 *      disconnected from the tester.
 */

#define DLOG_DLIST_DISCONNECTED (DLOG_CMDS + 0x35 + NO_REPLY_NEEDED)

/*-h- VOID DLOG_TCM_CONNECTED ()
 *
 *      Dlog_tcm_connected notifies dlog of the existance of a tcm which is
 *      connected to the tester.  This allows dlog to keep tcm up to date
 *      regarding environmental changes (dlog on/off etc).
 */

#define DLOG_TCM_CONNECTED      (DLOG_CMDS + 0x37)
#define DLOG_R_TCM_CONNECTED    (DLOG_CMDS + 0x38)

/*-f- VOID DLOG_TCM_DISCONNECTED ()
 *
 *      Dlog_tcm_disconnected notifies dlog that an attached tcm has
 *      disconnected from the tester.
 */

#define DLOG_TCM_DISCONNECTED   (DLOG_CMDS + 0x39 + NO_REPLY_NEEDED)

/*-h- VOID DLOG_SET_QFILTER (dst, qfilter)
 *
 *      WORD        dst     - DQF_DLIST, DQF_DLOG
 *      DQF_FILTER  qfilter - filter parameters
 *
 *      DLOG_SET_QFILTER sends new filter parameters to dlog for either dlist 
 *      or the dlog file filters.
 */

#define DLOG_SET_QFILTER        (DLOG_CMDS + 0x3B)
#define DLOG_R_SET_QFILTER      (DLOG_CMDS + 0x3C)
              
/*-f- DQF_FILTER DLOG_GET_QFILTER (dst)
 *
 *      WORD        dst     - DQF_DLIST, DQF_DLOG
 *
 *      DLOG_SET_QFILTER gets the current filter parameters from dlog for either
 *      dlist or the dlog file filters.
 */

#define DLOG_GET_QFILTER        (DLOG_CMDS + 0x3D)
#define DLOG_R_GET_QFILTER      (DLOG_CMDS + 0x3E)


typedef struct
    {
    WORD        dst ;        /* DQF_DLIST or DQF_DLOG    */
    } DLOG_GET_QFILTER_T;

      
/*-h- VOID DLOG_FILTERS_CHANGED ()
 *
 *      DLOG_FILTERS_CHANGED is notification from the dlog process that the
 *      filter values have changes, and the new ones should be retrieved.
 */

#define DLOG_FILTERS_CHANGED    (DLOG_CMDS + 0x3F)
#define DLOG_R_FILTERS_CHANGED  (DLOG_CMDS + 0x40)   

/*-h-  VOID  DLOG_DLIST_PRT_FMT (print_format) 
 *
 *     BOOL   print_format  - the page format for dlist printer output
 *                                 (part/page or continuous)
 *     
 *  DLOG_DLIST_PRT_FMT specifies the print format for dlist. The default format is   
 *  continuous.   
 *     
 */

#define DLOG_DLIST_PRT_FMT       (DLOG_CMDS + 0x41)
#define DLOG_R_DLIST_PRT_FMT     (DLOG_CMDS + 0x42) 
  
     
        
/*-h-  VOID  DLOG_DLIST_MAX_QUEUE (size) 
 *
 *    LWORD  size  -  maximum size of the output queue in bytes.
 *                    The default size is 100K            
 *     
 *  DLOG_DLIST_MAX_QUEUE sets the maximum amount of disk space to be used for
 *  queueing up files for printing.It is not enforced to the exact byte. The
 *  actual limit will be somewhere between size and 2 * size, depending upon
 *  the exact printing circumstances.
 *     
 */

#define DLOG_DLIST_MAX_QUEUE       (DLOG_CMDS + 0x43)
#define DLOG_R_DLIST_MAX_QUEUE     (DLOG_CMDS + 0x44) 
  
     

/*-h-  VOID  DLOG_DLIST_ABRT_PRINTER () 
 *
 *  DLOG_DLIST_ABRT_PRINTER aborts any dlist data currently in the queue for
 *  the printer. It doesn't turn dlist to the printer off,so any data generated
 *  in the future will still be printed.
 * 
 *     
 */

#define DLOG_DLIST_ABRT_PRINTER       (DLOG_CMDS + 0x45)
#define DLOG_R_DLIST_ABRT_PRINTER     (DLOG_CMDS + 0x46)    

/*-h-  VOID  DLOG_DLIST_NEW_STATE (DL_STATE) 
 *
 *  DLOG_DLIST_NEW_STATE is sent to each object on the tcm list (see 
 *  dlog_tcm_connected) whenever the dlog/dlist state changes(e.g,dlist 
 *  to the printer is turned on,the queue size is changed,etc).It doesn't
 *  expect a reply.
 *     
 */

#define DLOG_DLIST_NEW_STATE       (DLOG_CMDS + 0x47 + NO_REPLY_NEEDED)

/*-h- VOID DLOG_DLIST_FAIL_ALARM_FLTR (filter_on) 
 *
 *     
 *      BOOL   filter_on  - TRUE turns on the fail and alarm filter, 
 *                          FALSE turns it off
 *     
 *     DLOG_DLIST_FAIL_ALARM_FLTR sets the fail_alarm filter. This filter will only
 *     dlist records that fail or alarm when turned on. It has its own command 
 *     (rather than using the quick filter commmand),because it is set specifically
 *     from the OCS menu and from Cadence.
 *
 *     NOTE:  the Cadence command is:   dlist_fails_or_alarms_filter ( boolean )
 */

#define  DLOG_DLIST_FAIL_ALARM_FLTR     (DLOG_CMDS + 0x49)
#define  DLOG_R_DLIST_FAIL_ALARM_FLTR   (DLOG_CMDS + 0x4A)   


/*-h- VOID DLOG_DLIST_SKIP_N (count) 
 *
 *    
 *      WORD   count      - skip count between parts, 0 indicates no skips
 *                         
 *     
 *     DLOG_DLIST_SKIP_N sets the skip filter value. When non-zero it causes
 *     dlist information to be printed only for every "count" parts 
 *
 *     NOTE:  the Cadence command is:   dlist_skip_n_filter ( int )
 *
 */

#define  DLOG_DLIST_SKIP_N     (DLOG_CMDS + 0x4B)
#define  DLOG_R_DLIST_SKIP_N    (DLOG_CMDS + 0x4C)  

/*-h- VOID DLOG_QFILTER_OFF (dst) 
 *
 *      WORD   dst        - DQF dlist or DQF dlog
 *     
 *    DLOG_QFILTER_OFF turns off the quick filter for the specified 
 *    destination
 *
 */

#define  DLOG_QFILTER_OFF     (DLOG_CMDS + 0x4D)
#define  DLOG_R_QFILTER_OFF   (DLOG_CMDS + 0x4E)  


/*-h- VOID DLOG_CMD_PRINTER_READY (dst) 
 *
 *      WORD   dst        -  dlist or dlog
 *     
 *    DLOG_CMD_PRINTER_READY sends message that printer is free to  the specified 
 *    destination
 *
 */

#define  DLOG_CMD_PRINTER_READY     (DLOG_CMDS + 0x4F)
#define  DLOG_CMD_R_PRINTER_READY   (DLOG_CMDS + 0x50)   

/*-h- VOID DLOG_CMD_PRINTER_UID (dst,uid) 
 *
 *      WORD   dst        -   dlog
 *      UID    uid        -   uid of the process signaling if printer is ready
 *    DLOG_CMD_PRINTER_UID sends  uid of the process signaling if printer is ready 
 *   
 *
 */

#define  DLOG_CMD_PRINTER_UID     (DLOG_CMDS + 0x51 + NO_REPLY_NEEDED)   

/*-h-   VOID    DLOG_DLIST_IO (io_on)   
 *
 *      BOOL   io_on    - TRUE if dlist to the dnif should be turned on,
 *                        FALSE if it should be turned off
 *
 *      DLOG_DLIST_IO turns dlist on or off to the DNIF.
 *     
 */

#define DLOG_DLIST_IO       (DLOG_CMDS + 0x053)
#define DLOG_R_DLIST_IO     (DLOG_CMDS + 0x054)  

/*-h-     DL_STATE  DLOG_DLIST_PRINTER (printer_on)  
 *
 *      BOOL   printer_on    - TRUE if dlist to the printer should be turned on,
 *                             FALSE if it should be turned off
 *
 *
 *      DLOG_DLIST_PRINTER turns dlist on or off to the printer.
 *      
 */

#define DLOG_DLIST_PRINTER      (DLOG_CMDS + 0x055)
#define DLOG_R_DLIST_PRINTER    (DLOG_CMDS + 0x056)  

/*-h-  VOID  DLOG_SELECT_PRINTER (printer) 
 *
 *      TEXT  printer  - printer name (null terminated ) from /ltx/printers
 *
 *      DLOG_SELECT_PRINTER selects the printer for dlist printer output.
 *      The default is the default printer for the tester or the site.
 *      See the search rules for the default printer in *names_default_printer(tester)
 *      (/util/names.c).
 */

#define DLOG_SELECT_PRINTER       (DLOG_CMDS + 0x57)
#define DLOG_R_SELECT_PRINTER     (DLOG_CMDS + 0x58)   


/*-h- VOID DLOG_DLIST_FLTR_TEST_NAME (string) 
 *
 *     
 *      TEXT   *string  -  DQF test name expression
 *                         
 *     
 *     DLOG_DLIST_FLTR_TEST_NAME sets the test name expression. This filter will only
 *     dlist records that match the specified string. It has its own command 
 *     (rather than using the quick filter commmand),because it is set specifically
 *     from Cadence.
 *
 *     NOTE:  the Cadence command is:    dlist_test_name_filter ( string )
 *
 */

#define  DLOG_DLIST_FLTR_TEST_NAME     (DLOG_CMDS + 0x59)
#define  DLOG_R_DLIST_FLTR_TEST_NAME   (DLOG_CMDS + 0x5A)  

/*-h- DLOG_R_INQ_ON_T DLOG_INQ_PRINTER_ON ()
 *
 *      Dlog_inq_printer_on returns whether or not immediate mode dlist to printer
 *      is on  in the DLOG process.
 *
 */

#define DLOG_INQ_PRINTER_ON       (DLOG_CMDS + 0x5B)
#define DLOG_R_INQ_PRINTER_ON     (DLOG_CMDS + 0x5C)

/*-h- DLOG_R_INQ_ON_T DLOG_INQ_FORMAT_ON ()
 *
 *      Dlog_inq_format_on returns whether the format of immediate mode dlist to printer
 *      is part per page or continuous.
 *
 */

#define DLOG_INQ_FORMAT_ON       (DLOG_CMDS + 0x5D)
#define DLOG_R_INQ_FORMAT_ON     (DLOG_CMDS + 0x5E)
 
/*-h-   VOID DLOG_NEW_FILE (fname)
 *
 *      TEXT    fname[]     - new file to open
 *
 *      DLOG_NEW_FILE closes the current dlog file (if any) and opens the new
 *      file.  The only major difference between it and DLOG_OPEN is that it
 *      does not perform a final lot summary.
 */

#define DLOG_NEW_FILE       (DLOG_CMDS + 0x5F)
#define DLOG_R_NEW_FILE     (DLOG_CMDS + 0x60)

/*-h- VOID DLOG_FAIL_ALARM_FLTR (filter_on) 
 *
 *     
 *      BOOL   filter_on  - TRUE turns on the fail and alarm filter, 
 *                          FALSE turns it off
 *     
 *     DLOG_FAIL_ALARM_FLTR sets the fail_alarm filter. This filter will only
 *     dlog records that fail or alarm when turned on. It has its own command 
 *     (rather than using the quick filter commmand),because it is set specifically
 *     from the OCS menu and from Cadence.
 *
 *     NOTE:  the Cadence command is:   dlog_fails_or_alarms_filter ( filter_on )
 */

#define  DLOG_FAIL_ALARM_FLTR     (DLOG_CMDS + 0x61)
#define  DLOG_R_FAIL_ALARM_FLTR   (DLOG_CMDS + 0x62)   


/*-h- VOID DLOG_SKIP_N (count) 
 *
 *    
 *      WORD   count      - skip count between parts, 0 indicates no skips
 *                         
 *     
 *     DLOG_SKIP_N sets the skip filter value. When non-zero it causes
 *     dlog records to be written to the file only for every "count" parts 
 *
 *     NOTE:  the Cadence command is:   dlog_skip_n_filter ( count )
 *
 */

#define  DLOG_SKIP_N     (DLOG_CMDS + 0x63)
#define  DLOG_R_SKIP_N    (DLOG_CMDS + 0x64)  

/*-h- VOID DLOG_FLTR_TEST_NAME (string) 
 *
 *     
 *      TEXT   *string  -  DQF test name expression
 *                         
 *     
 *     DLOG_FLTR_TEST_NAME sets the test name expression. This filter will only
 *     dlog records that match the specified string. It has its own command 
 *     (rather than using the quick filter commmand),because it is set specifically
 *     from Cadence.
 *
 *     NOTE:  the Cadence command is:    dlist_test_name_filter ( string )
 *
 */

#define  DLOG_FLTR_TEST_NAME     (DLOG_CMDS + 0x65)
#define  DLOG_R_FLTR_TEST_NAME   (DLOG_CMDS + 0x66)  

/*-h- VOID DLOG_DLIST_FLTR_CLEAR () 
 *
 *     DLOG_DLIST_FLTR_CLEAR clears all the settings in the dlist immediate
 *     mode quick filter.
 *
 *     NOTE:  the Cadence command is:    dlist_clear_filter ( )
 *
 */

#define DLOG_DLIST_FLTR_CLEAR    (DLOG_CMDS + 0x67)
#define DLOG_DLIST_R_FLTR_CLEAR  (DLOG_CMDS + 0x68)

/*-h- VOID DLOG_FLTR_CLEAR () 
 *
 *     DLOG_FLTR_CLEAR clears all the settings in the dlog quick filter.
 *
 *     NOTE:  the Cadence command is:    dlog_clear_filter ( )
 *
 */

#define DLOG_FLTR_CLEAR          (DLOG_CMDS + 0x69)
#define DLOG_R_FLTR_CLEAR        (DLOG_CMDS + 0x6a)

/*-h- VOID DLOG_DBG_TIMING () 
 *
 *     TEXT   *string  -  string representing hexadecimal number to set timing level to
 *
 *     DLOG_DBG_TIMING sets the level of timing done.
 *
 *     See the file include/dlog_server.hxx for a list of hex codes and their meanings.
 *     NOTE:  There is no Cadence command
 *            Use minibug: (here's an example of a csh script fragment)
 *                         ($1 is the first parameter you gave the script)
minibug << over
    sc 16 '9323' sts_ok -data
    lcount $1
    done
over
 */

#define DLOG_DBG_TIMING          (DLOG_CMDS + 0x6b)
#define DLOG_R_DBG_TIMING        (DLOG_CMDS + 0x6c)

/*-h- DLOG_DUMP_DATA
 *
 *  This will be sent by the TCIF when the TC crashes to tell the dlog server to dump
 *  and data that have not been saved.  This data should aid us in determining where
 *  in a test program the TC crashed/hung.
 */
#define DLOG_DUMP_DATA           (DLOG_CMDS + 0x6d + NO_REPLY_NEEDED)


/*-h- VOID DLOG_MC_SORT ( BOOL on )
 *
 *      on      - true if the data records extracted from a dlog mc record should
 *                be sorted by channel map order, false if they should be sorted
 *                in numerical order
 *
 *  Allows Cadence programs to determine the method of sorting the data records
 *  extracted fro dlog mc data records.  Numerical sorting is faster while
 *  channel map sorting ensures that data records from multichannel tests always
 *  appear in the same order for all DUTs.
 */
#define DLOG_MC_SORT             (DLOG_CMDS + 0x6f)
#define DLOG_R_MC_SORT           (DLOG_CMDS + 0x70)

/*-h- BOOL DLOG_INQ_MC_SORT
 *
 *  Returns a boolean value for the value of dlog mc sorting.
 */
#define DLOG_INQ_MC_SORT         (DLOG_CMDS + 0x71)
#define DLOG_R_INQ_MC_SORT       (DLOG_CMDS + 0x72)
#endif

