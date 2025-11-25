#ifndef EXTM_COMMON_H
#define EXTM_COMMON_H

#include "include/extm_syntax.h"


#define MAX_CHAR_A_LINE_1 100
#define MAX_CHAR_A_LINE_2 256
#define MAX_DATA_TYPE 20

#define IS_SCALAR 0
#define IS_ARRAY 1

#define NORMAL_TYPE 0
#define PC_TYPE 1
#define READ_TYPE 2
#define ENUM_TYPE 3
#define PS_TYPE 4
#define READ_S_TYPE 5
#define READ_M_TYPE 6

// for limit structure
#define ST_FLOAT_TEST 0x00008000
#define ST_INTEGER_TEST 0x00010000
#define ST_BOOLEAN_TEST 0x00020000

char action_name[NUM_EXTM_ACTIONS][MAX_NAME_STRING] = {
    "abort",
    "clear",
    "close",
    "connect",
    "define",
    "disable",
    "disconnect",
    "enable",
    "end",
    "execute",
    "gate",
    "generate",
    "initialize",
    "listen",
    "load",
    "measure",
    "open",
    "poll",
    "prescale",
    "read",
    "reset",
    "select",
    "send",
    "set",
    "start",
    "stop",
    "store",
    "talk",
    "unload",
    "wait"
};

//      define EXTM opcodes

// #define TM_MAX_GLOBAL_OP 63	// defined in global_opcodes.h

// to distinguish with the opcodes in extm_opcodes.h, here NEW added

#define EXTM_NEW_FIRST_OPCODE                 TM_MAX_GLOBAL_OP+1
#define EXTM_NEW_STATUS                       EXTM_NEW_FIRST_OPCODE
#define EXTM_NEW_CHAN_WORD                    EXTM_NEW_STATUS+1
#define EXTM_NEW_CHAN_SET                     EXTM_NEW_CHAN_WORD+1
#define EXTM_NEW_CHAN_LIST_C                  EXTM_NEW_CHAN_SET+1
#define EXTM_NEW_CHAN_LIST_V                  EXTM_NEW_CHAN_LIST_C+1
#define EXTM_NEW_CHAN_WORD_TWO                    EXTM_NEW_CHAN_LIST_V+1
#define EXTM_NEW_CHAN_SET_TWO                     EXTM_NEW_CHAN_WORD_TWO+1
#define EXTM_NEW_CHAN_LIST_C_TWO                  EXTM_NEW_CHAN_SET_TWO+1
#define EXTM_NEW_CHAN_LIST_V_TWO                  EXTM_NEW_CHAN_LIST_C_TWO+1
#define EXTM_NEW_PIN                          EXTM_NEW_CHAN_LIST_V_TWO+1
#define EXTM_NEW_PIN_LIST_C                   EXTM_NEW_PIN+1
#define EXTM_NEW_PIN_LIST_V                   EXTM_NEW_PIN_LIST_C+1
#define EXTM_NEW_PIN_TWO                          EXTM_NEW_PIN_LIST_V+1
#define EXTM_NEW_PIN_LIST_C_TWO                   EXTM_NEW_PIN_TWO+1
#define EXTM_NEW_PIN_LIST_V_TWO                   EXTM_NEW_PIN_LIST_C_TWO+1
#define EXTM_NEW_SWITCHES                     EXTM_NEW_PIN_LIST_V_TWO+1
#define EXTM_NEW_GET_INVENTORY                EXTM_NEW_SWITCHES + 1
#define EXTM_NEW_SEND_USER_CONFIG             EXTM_NEW_GET_INVENTORY + 1
#define EXTM_NEW_PIN_PGID             EXTM_NEW_SEND_USER_CONFIG + 1
#define EXTM_NEW_PIN_LIST_C_PGID             EXTM_NEW_PIN_PGID + 1
#define EXTM_NEW_PIN_LIST_V_PGID             EXTM_NEW_PIN_LIST_C_PGID + 1
#define EXTM_NEW_LAST_OPCODE                  EXTM_NEW_PIN_LIST_V_PGID+1

//Do not change this, it is the bases for developers opcodes
#define EXTM_NEW_FIRST_API_OPCODE             150 /* allows for adding 75 more */

#endif
