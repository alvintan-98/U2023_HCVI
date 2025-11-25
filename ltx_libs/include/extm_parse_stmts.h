
#ifndef EXTM_PARSE_STMTS_H
#define EXTM_PARSE_STMTS_H

#include "include/ltx2.h"
#include "include/lex.h"
#include "include/extm_syntax.h"
#include "include/tm_types.h"

#define MAX_PIN_CHAN 2	// if more than 2, the code creating FP for pin/chan needs to be modified
#define MAX_READ 20
#define MAX_LEVELS 100
#define MAX_EXPECTED_CLAUSE 100
#define MAX_MSG_PER_LEVEL 100
#define MAX_MSG_LEVEL 100
#define MAX_BRANCH 50
#define MAX_SITES 16  // if changed, should change the same macro in wrapper code

typedef struct
{
    int n;
    int pos;
    char found_text[MAX_STR_LEN+1];
    char expected_text[MAX_MSG_PER_LEVEL][MAX_STR_LEN+1];
}EXTM_MSG;

typedef struct
{
    E_LIST *p[MAX_EXPECTED_CLAUSE];
    int ind[MAX_EXPECTED_CLAUSE];
    int num;
    int num_pin_chan;
    int status;
    EXTM_TOK_BACK curr_tok;
    unsigned long long flag1;
    unsigned long long flag2;
} EXTM_BRANCH;

typedef struct
{
    void * handle;
    SUB_NODE_ACTION *syn_tab_ptrs[MAX_SUB_INSTRUMENT];
    int max_channel;
    int num_sub;
}EXTM_NEW_LIBRARY;

extern    VOID      extm_parse_stmts(STMT *s, LEX_VAL stype, LEX_VAL dev, TEXT *dev_name, int sub_index);
extern    LEX_VAL   get_extm_tmid(char *sub_name, int &sub_index);

#endif
