/* 
 *  extm_opcodes.h -- Opcodes for extm compiler and extm_engine
 *
 *  Revision History:
 *  2001-02-95  RJN     Created
 */
#ifndef EXTM_STMTS_H
#define EXTM_STMTS_H

#include "include/extm_opcodes.h"
#include "include/tm_types.h"

extern VOID extm_open_libs(VOID);
extern int extm_tm_id;
extern int extm_dev;
extern int extm_first_pass;
extern VOID * extm_handle[];
extern int *extm_tab_size[];
extern VOID extm_open_libs(VOID);
extern VOID extm_close_libs(VOID);


typedef struct
{
    EXTM_SYNTAX * tab_ptr;
    int * tab_size_ptr;
}EXTM_TABLE_INFO;

enum TBL_NAME
{
    ABORT =0,
    BEGIN,
    CLEAR,
    CLOCK,
    CONN,
    DEFINE,
    DISABLE,
    DISCONN,
    DISCARD,
    DOWNGRADE,
    END,
    EXECUTE,
    MASK,
    MOVE,
    PASS,
    PRESCALE,
    PULSE,
    RESET,
    SEND,
    STORE,
    UNLOAD,
    UNMASK,
    WRITE,
    SET,
    MEASURE,
    GATE,
    OPEN,
    CLOSE,
    READ,
    INITIALIZE,
    GENERATE,
    LOAD,
    START,
    STOP,
    WAIT,
    ENABLE,
    TALK,
    LISTEN,
    POLL,
    SELECT,
    NUM_EXTM_TABLES
};

extern VOID extm_stmts (STMT *s, TBL_NAME, LEX_VAL);


typedef struct
{
    void * handle;
    EXTM_TAB *dev_tab_ptr;
    int * dev_tab_size;
    EXTM_TABLE_INFO syn_tab_ptrs[NUM_EXTM_TABLES];
}EXTM_LIBRARY;

extern EXTM_LIBRARY extm_lib[NUM_EXTM_DRIVERS];


#endif
