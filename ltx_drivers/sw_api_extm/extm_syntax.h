/*
 *      This source file is the property of LTX Corporation.
 *          Copyright 2001-2011, LTX Corporation, Westwood, MA.
 *
 *  Revision History:
 *
 *
 *  2001-08-10	duan	created
 *
 *      extm_syntax.h	-	used for EXTM syntax definition
 */

#ifndef EXTM_SYNTAX_H
#define EXTM_SYNTAX_H

#ifdef __cplusplus
extern "C" {
#endif

#define MAX_DIMENSION 5
#define MAX_TYPE_A_CLAUSE 10

#define MAX_SUB_INSTRUMENT 50
#define MAX_STRING 256
#define MAX_NAME_STRING 200
#define MAX_CLAUSE 1000
#define MAX_ENUM_DATA 100
#define MAX_ENUM_ELEMENT 200
#define NONE 0
#define SERIAL 1
#define OPTIONAL 2
#define ONEOF 3
#define A_CLAUSE 4
#define AT_LEAST_ONE 5

#define NO_FLAG 0       // used for PASS PIN flag for digital drivers
#define PASS_PIN 1

#define EXTM_ABORT	0
#define EXTM_CLEAR 	(EXTM_ABORT+1)
#define EXTM_CLOSE 	(EXTM_CLEAR+1)
#define EXTM_CONN 	(EXTM_CLOSE+1)
#define EXTM_DEFINE 	(EXTM_CONN+1)
#define EXTM_DISABLE 	(EXTM_DEFINE+1)
#define EXTM_DISCONN 	(EXTM_DISABLE+1)
#define EXTM_ENABLE 	(EXTM_DISCONN+1)
#define EXTM_END	(EXTM_ENABLE+1)
#define EXTM_EXECUTE 	(EXTM_END+1)
#define EXTM_GATE 	(EXTM_EXECUTE+1)
#define EXTM_GENERATE	(EXTM_GATE+1)
#define EXTM_INITIALIZE (EXTM_GENERATE+1)
#define EXTM_LISTEN	(EXTM_INITIALIZE+1)
#define EXTM_LOAD 	(EXTM_LISTEN+1)
#define EXTM_MEASURE 	(EXTM_LOAD+1)
#define EXTM_OPEN 	(EXTM_MEASURE+1)
#define EXTM_POLL	(EXTM_OPEN+1)
#define EXTM_PRESCALE 	(EXTM_POLL+1)
#define EXTM_READ 	(EXTM_PRESCALE+1)
#define EXTM_RESET 	(EXTM_READ+1)
#define EXTM_SELECT 	(EXTM_RESET+1)
#define EXTM_SEND	(EXTM_SELECT+1)
#define EXTM_SET 	(EXTM_SEND+1)
#define EXTM_START 	(EXTM_SET+1)
#define EXTM_STOP 	(EXTM_START+1)
#define EXTM_STORE 	(EXTM_STOP+1)
#define EXTM_TALK	(EXTM_STORE+1)
#define EXTM_UNLOAD 	(EXTM_TALK+1)
#define EXTM_WAIT 	(EXTM_UNLOAD+1)
#define NUM_EXTM_ACTIONS (EXTM_WAIT+1)

typedef struct {
        char name[MAX_NAME_STRING];
        int val;
} ENUM_ELEMENT;

typedef struct {
        char enum_name[MAX_NAME_STRING];
        ENUM_ELEMENT **enum_element;
        int num_element;
} ENUM_VAR;

typedef struct
{
    ENUM_VAR **enum_list;
    unsigned short num_enum;
} ENUM_STRUCT;

typedef struct {
        char name[MAX_NAME_STRING];
        char clause_string[MAX_STRING];
        char clause_string_1[MAX_STRING];
        char clause_name[MAX_STRING];
        int num_tokens;
        int num_tokens_1;
        int index;
        int data_type[MAX_TYPE_A_CLAUSE];
	int num_data;
        char enum_string[MAX_NAME_STRING];
        int is_array;
        int array_size[MAX_TYPE_A_CLAUSE][MAX_DIMENSION];
        int tm_id;
        int clause_data_type;
        double MAX;
        double MIN;
        unsigned long long flag[MAX_TYPE_A_CLAUSE];
} CLAUSE;

typedef struct node NODE;
struct node {
        int typ;
        CLAUSE *clause;
        NODE **next_node;
        int num_branch;
};

typedef struct {
        int clause_index[MAX_CLAUSE];
        int clause_type[MAX_CLAUSE];
        int optional[MAX_CLAUSE];
        int num_clauses;
        int num_pin_chan;
        int opcode;
        char name[MAX_NAME_STRING];
	int pin_chan_flag;
} FP;

typedef struct {
        NODE *root;
        int num_fp;
        FP **fp;
} NODE_ACTION;

typedef struct {
	NODE_ACTION *root_action[NUM_EXTM_ACTIONS];
	char sub_name[MAX_NAME_STRING];
} SUB_NODE_ACTION;

#ifdef __cplusplus
}
#endif


#endif
