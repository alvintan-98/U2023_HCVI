/*  io_cmds.h - header file which contains all dsp_msg commands and their
 *              corresponding data structures used by the network file system.
 *
 *             Copyright 1986, LTX Corporation, Westwood, MA
 * 
 *  Revision History: 
 *  ~~~~~~~~~~~~~~~~~ 
 *
 *  09/18/90    JHP     Added IOMD_MBOX
 */

/* Assumes:
 *
 *  "include/cmds.h"
 */

#ifndef IO_CMDS_H
/* ignore */
#define IO_CMDS_H
/* end_ignore */

#include "ltx_std.h"

#define IO_CLOSE            (IO_CMDS + 0x001)
#define IO_R_CLOSE          (IO_CMDS + 0x002)
#define IO_CREATE           (IO_CMDS + 0x003)
#define IO_R_CREATE         (IO_CMDS + 0x004)
#define IO_DELETE           (IO_CMDS + 0x005)
#define IO_R_DELETE         (IO_CMDS + 0x006)
#define IO_EXIST            (IO_CMDS + 0x007)
#define IO_R_EXIST          (IO_CMDS + 0x008)
#define IO_OPEN             (IO_CMDS + 0x009)
#define IO_R_OPEN           (IO_CMDS + 0x00a)
#define IO_READ             (IO_CMDS + 0x00b)
#define IO_R_READ           (IO_CMDS + 0x00c)
#define IO_SEEK             (IO_CMDS + 0x00d)
#define IO_R_SEEK           (IO_CMDS + 0x00e)
#define IO_TRUNCATE         (IO_CMDS + 0x00f)
#define IO_R_TRUNCATE       (IO_CMDS + 0x010)
#define IO_WRITE            (IO_CMDS + 0x011 + NO_REPLY_NEEDED) 
#define IO_FFLUSH           (IO_CMDS + 0x013)
#define IO_R_FFLUSH         (IO_CMDS + 0x014)

#define IO_REPLY_STDIN      (IO_CMDS + 0x019 + NO_REPLY_NEEDED) 

/* special file system commands */

#define IO_CLOSE_TC_FILES   (IO_CMDS + 0x015)   /* needed when tc crashes   */
#define IO_R_CLOSE_TC_FILES (IO_CMDS + 0x016)   

#define IO_INIT_DLOG        (IO_CMDS + 0x017)   /* Associates file w/ DLOG  */
#define IO_R_INIT_DLOG      (IO_CMDS + 0x018)
/* IO_REPLY_STDIN is the currently the last one; SEE ABOVE */


/* Access types */

#define IOMD_READ       1
#define IOMD_WRITE      2 
#define IOMD_READ_WRITE 3
#define IOMD_UPDATE     4 
#define IOMD_APPEND     5
#define IOMD_MBOX       10      /* attach to an existing mailbox. set to 10 rather 
                                   than 6 on the off chance that they device types 
                                   start at 6 for a reason */
    
/* Device types */

#define IO_TYPE_FILE    6
#define IO_TYPE_PAD     7
#define IO_TYPE_SIO     8  
#define IO_TYPE_MBOX    9

/*   IO_CLOSE, IO_R_CLOSE */                                   

/*  02-22-91 JFS changed delete to dlt; */
typedef struct
    {
/*    BOOL delete;               *  Is file to be deleted also   */
    BOOL dlt ;                   /* Is file to be deleted also   */
    BOOL hard_copy ;             /* print file after closing     */
    } IO_CLOSE_T;

/*   IO_CREATE, IO_R_CREATE */
  
typedef struct
    {
    WORD access;                /* FLMD_?* (see above)                  */
    TEXT pname[2];              /* Null Terminated Pathname             */
    } IO_CREATE_T;

typedef struct
    {
    WORD    obj_num; 
    WORD    type;               /* IO_TYPE_?* (see above)               */
    } IO_R_CREATE_T;


/*   IO_DELETE, IO_R_DELETE */

typedef struct
    {
    TEXT pname[2];
    } IO_DELETE_T;


/*   IO_EXIST, IO_R_EXIST */

typedef struct
    {
    TEXT pname[2];
    } IO_EXIST_T;  

typedef struct
    {
    BOOL exist ;
    } IO_R_EXIST_T;


/*   IO_FLUSH, IO_R_FLUSH */

typedef struct
    {  
    LCOUNT  seek ;               /* seek position before write           */
    } IO_FLUSH_HDR;

typedef struct
    {  
    LCOUNT  seek ;               /* seek position before write           */
    BYTE    data[2] ;            /* data to write                        */
    } IO_FLUSH_T;


/*   IO_OPEN, IO_R_OPEN */

typedef struct
    {
    WORD    access;             /* IOMD_?*                              */
    TEXT    pname[2];           /* Null Terminated Pathname             */
    } IO_OPEN_T;

typedef struct
    {
    WORD    obj_num;
    WORD    type;               /* IO_TYPE_?* (see above)               */
    WORD    st_mode;            /* st_mode from fstat() call            */
    LCOUNT  len;                /* current length                       */
    } IO_R_OPEN_T;


/*   IO_READ, IO_R_READ */
                          
typedef struct
    {  
    LCOUNT  seek ;               /* seek position before read            */
    LWORD   bytes ;              /* bytes to read                        */
    } IO_READ_T;


/*   IO_SEEK, IO_R_SEEK */

typedef struct
    {
    LCOUNT  offset ;             /* offset is byte offset                */
    } IO_SEEK_T;


/*   IO_TRUNCATE, IO_R_TRUNCATE */

typedef struct
    {
    LCOUNT  seek ;               /* seek position before truncate       */
    } IO_TRUNCATE_T;


/*   IO_WRITE */
                
typedef struct
    {  
    LCOUNT  seek ;               /* seek position before write           */
    } IO_WRITE_HDR;

typedef struct
    {  
    LCOUNT  seek ;               /* seek position before write           */
    BYTE    data[2] ;            /* data to write                        */
    } IO_WRITE_T;  
       

/*  IO_INIT_DLOG    */

typedef struct
    {
    COUNT   object ;             /* Object containing opened file        */
    } IO_INIT_DLOG_T;

#endif /* IO_CMDS_H */

