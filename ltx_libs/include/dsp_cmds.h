/*  dsp_cmds.h  - header file which defines of all the dspif commands
**                and their corresponding data structures.
** 
**             Copyright 1986, LTX Corporation, Westwood, MA
**
** Assumes:
** 
**  "include/cmds.h"
**
** Revision History:
**
**  02-05-15  phu       Disabled ALIGN_WORD/ALIGN_BYTE macros from struct defs.
**  98-06-09  pal       Added get_nic_ltxhome
**  98-04-18  alam      Added nicif RPC commands
**  97-04-01  gjr       Aligned DSP_TRANSPORT_PROTOCOL structs
**  96-11-18  tbuswell  Removed DSP_ prefix from #define's that aren't actual
**                       DSP_MSG cmd's  (this file is processed and the
**                       DSP_ prefix was causing confusion).
**  96-11-15  tbuswell  Added DSP_TRANSPORT_PROTOCOL stuff.
**  96-10-25    sherryl SPR 4422 - Added DSP_ALLOW_CONNECT command and structure.
**  96-10-10    sherryl SPR 4422 - Added DSP_INQ_BUILD_VERSION command and structure.
**  96-05-13    bkd     Added DSP_WAIT_PGM_DONE, DSP_CLR_WAIT_PGM
**  94-07-22    dano    Changed ALIGN_WORD to ALIGN_BYTE for 8-bit types.
**  94-03-29    alski   Added ALIGN_WORD to structs.
**  94-02-02    sherryl Changed DSP_R_INQ_STATUS for 5.0.
**  91-12-12    FLB     Added 'ignore' 'end ignore' comments to remove those defines
**                          from the case and table building extractions.
**  91-12-11    FLB     Added multiple inclusion protection and special TCOS processing.
*/
#ifndef DSP_CMDS_H

/* ignore */

#define DSP_CMDS_H

#ifdef TCOS
#undef apollo
#define redef_apollo
#else

#include "include/util.h"
#endif

/* end_ignore */

/* Special 'C++' define not needed */
/* #ifdef _LTX_CXX
 * extern "C"
 *     {
 * #endif
 */
 
/*-h- DSP_R_INQ_STATUS_T dsp_inq_status (obj_id)
 *   
 *      WORD    obj_id;
 *
 *      Dsp_inq_status returns the status about one of the dspif objects.
 *      Obj_id is the id used for DSP_MSG source and destinations.
 */

#define DSP_INQ_STATUS      (DSP_CMDS + 0x001)
#define DSP_R_INQ_STATUS    (DSP_CMDS + 0x002)


typedef struct
    {
    WORD    obj_id ;     /* id byte of object number (tag ingored) */
    } DSP_INQ_STATUS_T;

           

/* this structure below is no longer used in the system */
#ifdef apollo

    typedef struct
        {
        COUNT   dst ;   
        WORD    flags ;
        WORD    obj_num ;      
        BOOL    attached ;    

//        FILE_T  fv; // FILE_T is in util.h and is a stream_$id_t, stream_$id_T is in
                      // /usr/apollo/include/base.h and is a short
        short   fv ;

//        MBOX_T  *mbox; // MBOX_T is in util.h and is TEXT
        TEXT *mbox ;

        COUNT   channel ;     
        } DSP_R_INQ_STATUS_T;

#endif
       
                     
/*-h- VOID dsp_inv_pgm (program)
 *                           
 *      TEXT    *program    - program to invoke
 *
 *      Dsp_inv_pgm invokes a Shell to run program.  Returns the
 *      the status of the program in reply->status.
 */

#define DSP_INV_PGM         (DSP_CMDS + 0x003)
#define DSP_R_INV_PGM       (DSP_CMDS + 0x004)


typedef struct
    {  
    TEXT    pgm[2] ;         /* len of walign (strlen + 1) */
    } DSP_INV_PGM_T;

                    

/*-h- VOID dsp_summary (args)
 *
 *      TEXT    *args   - arguments to summary sheet program
 *
 *      Dsp_summary invodes the summary sheet program with the  args
 *      appended to tester name argument.
 */

#define DSP_SUMMARY         (DSP_CMDS + 0x005)
#define DSP_R_SUMMARY       (DSP_CMDS + 0x006)


typedef struct
    {
    TEXT    args[2] ;        /* len of walign (strlen + 1)   */
    } DSP_SUMMARY_T;

             

/*-h- DSP_R_INQ_TESTER_T inq_tester ()
 * 
 *    Inq_tester returns the name of the tester where the dspif is running.
 */

#define DSP_INQ_TESTER      (DSP_CMDS + 0x007)
#define DSP_R_INQ_TESTER    (DSP_CMDS + 0x008) 
                 

typedef struct
    {
    COUNT   len ;                    /* walign (strlen(tester) + 1) */
    TEXT    tester[2] ;
    } DSP_R_INQ_TESTER_T;


/*-h- VOID wait_for_nic_shell_command (program)
**                           
**      TEXT    *program    - program to invoke
**
**      wait_for_nic_shell_command invokes a Shell to run a program.  Returns the
**      the status of the program in reply->status.
*/

#define DSP_INV_PGM_WAIT     (DSP_CMDS + 0x009)
#define DSP_R_INV_PGM_WAIT   (DSP_CMDS + 0x00a)

#define DSP_INV_PGM_APOLLO   (DSP_CMDS + 0x00b)
#define DSP_R_INV_PGM_APOLLO (DSP_CMDS + 0x00c)

/*
** This next command doesn't get a reply because it is sent from
** the fork()'d nicif back to the main one, and the sender is gone
** by the time a reply could be sent.
*/
#define DSP_WAIT_PGM_DONE    (DSP_CMDS + 0x00d + NO_REPLY_NEEDED)
#define DSP_R_WAIT_PGM_DONE  (DSP_CMDS + 0x00e)   // unused, but keep placeholder

#define DSP_CLR_WAIT_PGM     (DSP_CMDS + 0x00f + NO_REPLY_NEEDED)
#define DSP_R_CLR_WAIT_PGM   (DSP_CMDS + 0x010)   // unused, but keep placeholder

/*-h- DSP_R_INQ_BUILD_VERSION_T inq_build_version ()
 * 
 *    Inq_build_version returns the text from the build_version command obtained when
 *    the nicif first came up.
 */

#define DSP_INQ_BUILD_VERSION      (DSP_CMDS + 0x011)
#define DSP_R_INQ_BUILD_VERSION    (DSP_CMDS + 0x012) 
                 

typedef struct
    {
    COUNT   len ;              /* walign (strlen(build_version) + 1) */
    TEXT    build_version[2] ;
    } DSP_R_INQ_BUILD_VERSION_T;


#define DSP_ALLOW_CONNECT      (DSP_CMDS + 0x013)
#define DSP_R_ALLOW_CONNECT    (DSP_CMDS + 0x014) 

/* Version number to use for comparison, see do_allow_connect() in nic/dsp_cmds.c 
 * and ta_connect() in cex/access.cxx to see how this number is used to determine
 * whether or not a connection is allowed.
 */
#define ALLOW_CONNECT_VERSION 1
                 

typedef struct
    {
    BOOL  connection_allowed ;/* nicif sets to nonzero if connection allowed        */
    COUNT nicif_version      ;/* version of nicif, set by nicif when replying       */
    COUNT requestor_version  ;/* version of requestor, set by requestor when asking */
    } DSP_R_ALLOW_CONNECT_T;


/***************************************************************************
 *
 * The following is for a transport mechanism that rides on top of DSP_MSG's.
 *
 ***************************************************************************
 */
/* this struct below does not seem to be used in the system */
#define TRANSPORT_PROTOCOL_VERSION 1

typedef struct _dsp_transport_protocol
    {
    LWORD last_packet        ; /* BOOL is an int and cannot be made portable */
    VOID *data               ;
    WORD data_size           ;
    WORD head                ;
    WORD protocol_version    ;
    WORD source_address      ;
    WORD destination_address ;
    WORD target_service_id   ;
    WORD packet_id           ;
    } DSP_TRANSPORT_PROTOCOL_PACKET;


#define INVENTORY_DATABASE_INTERFACE 0x0001
#define TARGET_SERVICE_ID_MAX 0x0002
    
#define DSP_TRANSPORT_PROTOCOL        (DSP_CMDS + 0x015 + NO_REPLY_NEEDED)

/* nicif RPC */
#define DSP_IS_PGM_LOADED		(DSP_CMDS + 0x017)
#define DSP_R_IS_PGM_LOADED		(DSP_CMDS + 0x018)
#define DSP_SET_PGM_LOADED		(DSP_CMDS + 0x019)
#define DSP_R_SET_PGM_LOADED		(DSP_CMDS + 0x01a)
#define DSP_SET_PGM_NAME		(DSP_CMDS + 0x01b)
#define DSP_R_SET_PGM_NAME		(DSP_CMDS + 0x01c)
#define DSP_GET_PGM_NAME		(DSP_CMDS + 0x01d)
#define DSP_R_GET_PGM_NAME		(DSP_CMDS + 0x01e)
#define DSP_SET_USER_INFO		(DSP_CMDS + 0x01f)
#define DSP_R_SET_USER_INFO		(DSP_CMDS + 0x020)
#define DSP_GET_USER_INFO		(DSP_CMDS + 0x021)
#define DSP_R_GET_USER_INFO		(DSP_CMDS + 0x022)
#define DSP_SET_USER_ID			(DSP_CMDS + 0x023)
#define DSP_R_SET_USER_ID		(DSP_CMDS + 0x024)
#define DSP_GET_USER_ID			(DSP_CMDS + 0x025)
#define DSP_R_GET_USER_ID		(DSP_CMDS + 0x026)
#define DSP_SET_START_TIME		(DSP_CMDS + 0x027)
#define DSP_R_SET_START_TIME		(DSP_CMDS + 0x028)
#define DSP_GET_START_TIME		(DSP_CMDS + 0x029)
#define DSP_R_GET_START_TIME		(DSP_CMDS + 0x02a)
#define DSP_SET_DISPLAY			(DSP_CMDS + 0x02b)
#define DSP_R_SET_DISPLAY		(DSP_CMDS + 0x02c)
#define DSP_GET_DISPLAY 		(DSP_CMDS + 0x02d)
#define DSP_R_GET_DISPLAY		(DSP_CMDS + 0x02e)
#define DSP_SET_OPERATION_MODE		(DSP_CMDS + 0x02f)
#define DSP_R_SET_OPERATION_MODE	(DSP_CMDS + 0x030)
#define DSP_GET_OPERATION_MODE		(DSP_CMDS + 0x031)
#define DSP_R_GET_OPERATION_MODE	(DSP_CMDS + 0x032)
#define DSP_SET_TESTER_MODE		(DSP_CMDS + 0x033)
#define DSP_R_SET_TESTER_MODE		(DSP_CMDS + 0x034)
#define DSP_GET_TESTER_MODE		(DSP_CMDS + 0x035)
#define DSP_R_GET_TESTER_MODE		(DSP_CMDS + 0x036)
#define DSP_SET_PGM_PATH		(DSP_CMDS + 0x037)
#define DSP_R_SET_PGM_PATH		(DSP_CMDS + 0x038)
#define DSP_GET_PGM_PATH		(DSP_CMDS + 0x039)
#define DSP_R_GET_PGM_PATH		(DSP_CMDS + 0x03a)
#define DSP_SET_PGM_LOAD_STATUS         (DSP_CMDS + 0x03f)
#define DSP_R_SET_PGM_LOAD_STATUS       (DSP_CMDS + 0x040)
#define DSP_GET_PGM_LOAD_STATUS         (DSP_CMDS + 0x041)
#define DSP_R_GET_PGM_LOAD_STATUS       (DSP_CMDS + 0x042)
#define DSP_SET_USER_NAME               (DSP_CMDS + 0x043)
#define DSP_R_SET_USER_NAME             (DSP_CMDS + 0x044)
#define DSP_GET_USER_NAME               (DSP_CMDS + 0x045)
#define DSP_R_GET_USER_NAME             (DSP_CMDS + 0x046)
#define DSP_GET_NIC_LTXHOME 		(DSP_CMDS + 0x047)
#define DSP_R_GET_NIC_LTXHOME		(DSP_CMDS + 0x048)
#define DSP_IS_ENVISION_LOADED		(DSP_CMDS + 0x04d)
#define DSP_R_IS_ENVISION_LOADED	(DSP_CMDS + 0x04e)
#define DSP_SET_ENVISION_LOADED		(DSP_CMDS + 0x04f)
#define DSP_R_SET_ENVISION_LOADED	(DSP_CMDS + 0x050)
#define DSP_IS_TESTER_READY		(DSP_CMDS + 0x051)
#define DSP_R_IS_TESTER_READY   	(DSP_CMDS + 0x052)
#define DSP_SET_PGM_RUNNING             (DSP_CMDS + 0x053)
#define DSP_R_SET_PGM_RUNNING           (DSP_CMDS + 0x054)
#define DSP_IS_PGM_RUNNING              (DSP_CMDS + 0x055)
#define DSP_R_IS_PGM_RUNNING            (DSP_CMDS + 0x056)
#define DSP_SET_ENVIF_PID               (DSP_CMDS + 0x057)
#define DSP_R_SET_ENVIF_PID             (DSP_CMDS + 0x058)
#define DSP_GET_ENVIF_PID               (DSP_CMDS + 0x059)
#define DSP_R_GET_ENVIF_PID             (DSP_CMDS + 0x05a)
#define DSP_GET_TESTER_TCID             (DSP_CMDS + 0x05b)
#define DSP_R_GET_TESTER_TCID           (DSP_CMDS + 0x05c)
#define DSP_SET_TESTER_TCID             (DSP_CMDS + 0x05d)
#define DSP_R_SET_TESTER_TCID           (DSP_CMDS + 0x05e)
#define DSP_GET_TESTER_HOSTID           (DSP_CMDS + 0x05f)
#define DSP_R_GET_TESTER_HOSTID         (DSP_CMDS + 0x060)
#define DSP_IS_TESTER_LOADED            (DSP_CMDS + 0x061)
#define DSP_R_IS_TESTER_LOADED          (DSP_CMDS + 0x062)
#define DSP_SET_EIMPROC_RUNNING		(DSP_CMDS + 0x063)
#define DSP_R_SET_EIMPROC_RUNNING	(DSP_CMDS + 0x064)
#define DSP_IS_EIMPROC_RUNNING		(DSP_CMDS + 0x065)
#define DSP_R_IS_EIMPROC_RUNNING	(DSP_CMDS + 0x066)
#define DSP_IS_GEM_RUNNING              (DSP_CMDS + 0x067)
#define DSP_R_IS_GEM_RUNNING            (DSP_CMDS + 0x068)
#define DSP_GET_SESSION_TYPE            (DSP_CMDS + 0x069)
#define DSP_R_GET_SESSION_TYPE          (DSP_CMDS + 0x06a)
#define DSP_GET_DEFAULT_FILE_FILTER     (DSP_CMDS + 0x06b)
#define DSP_R_GET_DEFAULT_FILE_FILTER   (DSP_CMDS + 0x06c)
#define DSP_REGISTER_RECIPE_EXTENSION   (DSP_CMDS + 0x06d) // Depricated Not Used
#define DSP_R_REGISTER_RECIPE_EXTENSION	(DSP_CMDS + 0x06e) // Depricated Not Used
#define DSP_UNREGISTER_RECIPE_EXTENSION (DSP_CMDS + 0x06f) // Depricated Not Used
#define DSP_R_UNREGISTER_RECIPE_EXTENSION (DSP_CMDS + 0x070) // Depricated Not Used
#define DSP_VALIDATE_RECIPE_EXTENSION  	(DSP_CMDS + 0x071) // Depricated Not Used
#define DSP_R_VALIDATE_RECIPE_EXTENSION	(DSP_CMDS + 0x072) // Depricated Not Used


/* nicif RPC */

    
/* Special 'C++' define not needed */
/* #ifdef _LTX_CXX
 *     }
 * #endif
 */
 
#ifdef redef_apollo
#define apollo
#undef redef_apollo
#endif

#endif /* DSP_CMDS_H */

