/*
 *             Copyright 1987, LTX Corporation, Westwood, MA
 *
 *   This file contains all definitions used by the spec file 
 *
 *  Revision:   
 *              95-06-01    rtp ansified and moved to dev_tools
 *              10-Aug-87   Ross Created
 */

#define TO_BE_RESOLVED  1000000

#define FIRST_USER_CLASS    EXPR + 1                      

#define NEXT_INST_SPACE	'@'

#define NEXT_RULE_VAL   'N'


#define MAXLEN_RULE_NAME 12
#define MAXLEN_RULE_LIST 30 
#define MAXLEN_GEN_LIST  15    /* Max number of rules for 1 source line */
#define MAX_SYN_RULES    150
#define MAX_GEN_RULES    MAX_SYN_RULES 
#define MAXLEN_EQN       128

#define CLASS_TABLE_SIZE 101 /* size of class table */

typedef struct
       {
       BOOL size;
       BOOL classes;
       BOOL com;
       BOOL major;
       BOOL minor;
       BOOL gen;
       BOOL defaults;
       BOOL rule_problem;
       }  FLGS;         

typedef struct
    {    
    TEXT   name[MAXLEN_RULE_NAME];
    COUNT  size;
    COUNT  largest_index;  
    LCOUNT list[MAXLEN_RULE_LIST];
    TEXT   equation[MAXLEN_EQN];
    TEXT   default_eq[MAXLEN_EQN/2];
    TEXT   *resolve[MAXLEN_RULE_LIST];
    }   RULE, *RULE_PTR;


typedef struct
    {
    TEXT  name[MAXLEN_RULE_NAME];
	TEXT  *equation;
    COUNT size;
    } GEN_RULE, *GEN_PTR;

