
/* Copyright (c) 2000, Credence Memory Systems -*- C -*-
 *
 * dlogex_types.h -- datatypes used with KWriteDatalogEx(), KReadDatalogEx()
 *
 * REMARKS:
 * 1. Every user-defined datatypes must have the 1st two fields: int size, int type.
 *    See PROGRAM_VERSION_MSG for an example.
 */

#ifndef _DLOGEX_TYPES_H_
#define _DLOGEX_TYPES_H_

#ifndef MAX_DLOG_STRING_LEN
#define MAX_DLOG_STRING_LEN 512
#endif

#ifndef MAX_USER_STRING
#define MAX_USER_STRING 128
#endif

#ifndef TRANS_BUFFER_SIZE
#define TRANS_BUFFER_SIZE 256
#define MAX_TRANS_SIZE 255
#endif



/* ****************************************************************************
 * USER MESSAGE TYPES
 */
typedef enum _user_msg_ {
  UMSG_FIRST = 5000,
  UMSG_PROGRAM_VERSION,
  UMSG_LOT_DONE,
  UMSG_SUB_LOT,
  /* add new user message here */
  UMSG_AUTO_DECREMENT,

  UMSG_RESERVED1,

  UMSG_STATIC_LOOKUP,

  UMSG_SETTINGS_FILE,

  UMSG_SITE_MAP,
  UMSG_XY_MAP_SITE_OFFSET,

  UMSG_LAST   /* keep last */
} USER_MSG;

typedef enum _trans_flag_ {
    TRANS_COMPLETE = 0,
    TRANS_FIRST,
    TRANS_CONTINUE
} TRANS_FLAG;


/* ****************************************************************************
 * USER-DEFINED DATATYPES
 */

/*
 * sample user message to send program version info to dlogclient
 * Usage:
 *  {
 *    PROGRAM_VERSION_UMSG msg;
 *    msg.size = sizeof(msg);
 *    msg.type = UMSG_PROGRAM_VERSION;
 *    //...
 *    if (KWriteDatalogEx(&msg, sizeof(msg) != K_OKAY)
 *    {
 *      // error
 *    };
 *  }
 */
typedef struct _um_program_version_ {
  int size;                       /* size of this struct - required field for every user datatype */
  int type;                       /* UMSG_PROGRAM_VERSION - required field for every user datatype */
  char author[SYMBOL_LEN];
  char comments[COMMENT_STR_LEN];
  int version;
} PROGRAM_VERSION_UMSG;


/*
 * user message to send 'lot done' information to dlogclient
 * Usage: see PROGRAM_VERSION_UMSG's usage
 */
typedef struct _um_lot_done_ {
  int size;                       /* size of this struct - required field for every user datatype */
  int type;                       /* UMSG_LOT_DONE - required field for every user datatype */
} LOT_DONE_UMSG;


/*
 * user message to send 'sub lot' information to dlogclient
 * Usage: see PROGRAM_VERSION_UMSG's usage
 */
typedef struct _um_sub_lot_ {
  int size;                       /* size of this struct - required field for every user datatype */
  int type;                       /* UMSG_SUB_LOT - required field for every user datatype */
} SUB_LOT_UMSG;


typedef struct _um_auto_dec_ {
  int size;                       /* size of this struct - required field for every user datatype */
  int type;                       /* UMSG_AUTO_DECREMENT - required field for every user datatype */

  int autoDec;
} AUTO_DECREMENT_UMSG;


typedef struct  _settings_file_umsg_ {
  int size;               /* size of this struct */
  int type;               /* UMSG_KPJ_FILE */
  TRANS_FLAG flag;
  char settings_file[TRANS_BUFFER_SIZE];
} SETTINGS_FILE_UMSG;

typedef struct  _site_map_umsg_ {
  int size;               /* size of this struct */
  int type;               /* UMSG_SITE_MAP */
  int module;
  int dut;
  int site;
} SITE_MAP_UMSG;

typedef struct  _xy_map_site_offset_umsg_ {
  int size;               /* size of this struct */
  int type;               /* UMSG_SITE_MAP */
  int site;
  int xOffset;
  int yOffset;
} XY_MAP_SITE_OFFSET_UMSG;


typedef struct static_lookup_umsg_ {
  int size;               /* size of this struct */
  int type;               /* UMSG_STATIC_LOOKUP */
  char key[32];
  char value[256];
} STATIC_LOOKUP_UMSG;



/*
 * END USER DATATYPES
 * ****************************************************************************/
 
#endif /* do not add anything below this line */
