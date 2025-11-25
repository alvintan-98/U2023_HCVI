/* 
 *  This header file is the property of LTX Corporation.
 *
 *          Copyright 2001 LTX Corporation
 *
 *
 *  dpro_status.h -- 
 *
 * Revision History:
 *
 *  01-07-06	aday	Initial creation.
 *
 */  


#ifndef DPRO_STATUS_H
#define DPRO_STATUS_H
#include "ltx_std.h"

/*  Required for C++ V2.0  */
#ifdef  _LTX_CXX
    extern "C" {
#endif

      /*-----------------------------------------*/
      /** add following constant in sms.h LATER **/
      /** sms.h is currently checked out by gjr **/
      /*******************************************/
#define DPRO_TAG_SIZE            (33)
#define DPRO_MAX_NAME_LEN        (80)
#define DPRO_MAX_MSG_LEN         (2048)
#define DPRO_MSG_LINE_LEN        (256)


/*----------------------------------------------------------*/
/*----------    DPRO Compiler Message Structure   -----------*/
/*----------------------------------------------------------*/

       typedef struct
           {
/* 2 */    WORD  msgLength;
/* 1 */    TEXT  messages[2048];
/* 2 */    } DPRO_COMPILER_MSGS_BUF; /* size is 2050 bytes */


/*-----------------------------------------------------------*/
/*----------    DPRO Pattern (Compiled) Messages   -----------*/
/*-----------------------------------------------------------*/

       typedef struct
           {
/* 2 */    WORD  msgLength;
/* 1 */    TEXT  messages[2048 * 8];
/* 2 */    } DPRO_PATTERN_STATUS_BUF; /* size is 2048 * 8 + 2 bytes */


/*******************/
/*** Status Type ***/
/*******************/
 
#define DPRO_MAIN_STATUS                 (1)
#define DPRO_PATTERN_STATUS              (2)
#define DPRO_COMPILER_MSGS               (3)

/********************************/
/*** Action Packet Structures ***/
/********************************/

       typedef struct 
           {
/* 2 */    WORD    status_type;     /* requested status messages */
/* 2 */    WORD    status_size;     /* requested status size     */
/* 2 */    } DPRO_APK_STRUCT; /* size is 4 bytes */


/*  Required for C++ V2.0  */
#ifdef  _LTX_CXX
    }
#endif

    
#endif /* DPRO_STATUS_H */
