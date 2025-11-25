/*******************************************************************************
 *             Copyright 2000, LTX Corporation, Westwood, MA
 *
 * extm_parse_stmts.c -- Standard compiler for EXTMs
 *
 * Revision History:
 *
 * 01-08-10    duan    initial implementation
 *******************************************************************************
 */


#include <stdio.h>
#include <stdlib.h>
#include <dirent.h>
#include <dlfcn.h>
#include <setjmp.h>

#include "include/t_stmts_util.h"
#include "include/panic.h"
#include "include/heap.h"
#include "include/util.h"
#include "include/ltx2_error.h"
#include "include/tm_data_types.h"
#include "include/gpib_cmds.h"
#include "include/global_opcodes.h"
#include "include/globals.h"
#include "include/tc_opcodes.h"
#include "include/tc_bif_structs.h"
#include "include/ipcm.h"
#include "include/saps.h"
#include "include/bif.h"
#include "include/statement.h"
#include "include/expr.h"
#include "include/symbol.h"
#include "include/iostmt.h"
#include "include/io.h"
#include "include/tsc_form_subs.h"
#include "include/tsc_subs.h"
#include "include/cedsubs.h"
#include "include/subs.h"
#include "include/decs.h"
#include "include/func_tab.h"
#include "include/gen_fct.h"
#include <util/ltx_trans_path.h>
#include "include/extm_parse_stmts.h"
#include "include/extm_common.h"
#include "include/gsym.hxx"
#include "include/ltx_names.h"
//#include "include/pin_stmts.h"
#include "mtplib/mtp_endian.hxx"

LEX_VAL in_an_array(LEX_VAL index);
LEX_VAL get_opcode(LEX_VAL lib_index, LEX_VAL sub_index, LEX_VAL action_index, LEX_VAL *pp);

int (*get_max_channel)();
int (*get_num_sub)();
char **(*get_sub_name)();

ENUM_STRUCT *(*get_enum_list)();
NODE_ACTION *(*get_syntax_tree)();
EXTM_NEW_LIBRARY extm_new_lib[NUM_EXTM_DRIVERS];
ENUM_STRUCT *enum_struct[NUM_EXTM_DRIVERS];

int status_lib[NUM_EXTM_DRIVERS];
// int max_channel[NUM_EXTM_DRIVERS];
TEXT error_buf[1025];
BOOL extm_first_call = YES;

extern LEX_VAL extm_curly_case;
jmp_buf extm_parse_jmp ; // REMOVED 0 initialized, by default linked intializes globals to 0's anyway, and this avoids a compiler warning
LEX_VAL extm_longjmp_case;


/*-h- LEX_VAL extm_open_lib(const char *dev_name, LEX_VAL index)
 *
 *	*dev_name - instrument name
 *	index - index of the instrument
 *
 * Open the library of given instrument.  The library file must be in specified directory
 * and with specified name.
 */

LEX_VAL extm_open_lib(const char *dev_name, LEX_VAL index)
{
    TEXT lib_path[1000];
    TEXT error_message[1000];

    int i,j,k;
    char *libvar;
    char fun_name[100];
    BOOL using_envvar = FALSE;
    char **sub_name;
    int count = 1; // be default only check $LTXHOME/extm/


// if LTX_EXTMLIB specified, check LTX_EXTMLIB, and then LTXHOME for library; otherwise only LTXHOME
    libvar =  getenv("LTX_EXTMLIB");
    if (libvar)
	count = 2;
//    libvar = (char *)ltxhome();

    for(k=0; k<count; k++)
    {
        extm_new_lib[index].handle =NULL;
        if (count == 2 && k == 0)	// LTX_EXTMLIB is set, check LTX_EXTMLIB first
            sprintf(lib_path, "%s/%s/lib/extm_syntax_lib.so", libvar,dev_name);
        else
	    sprintf(lib_path, "%s/extm/%s/lib/extm_syntax_lib.so", (char *)ltxhome(),dev_name);
        extm_new_lib[index].handle = dlopen(lib_path, RTLD_NOW);
        if(extm_new_lib[index].handle != NULL)
	  {
	    get_max_channel = (int (*) () ) dlsym(extm_new_lib[index].handle, "get_MAX_CHANNEL");
	    if(get_max_channel)
	      extm_new_lib[index].max_channel = (*get_max_channel)();

	    get_num_sub = (int (*) () ) dlsym(extm_new_lib[index].handle, "get_num_sub");
	    if(get_num_sub)
	      extm_new_lib[index].num_sub = (*get_num_sub)();

	    get_sub_name = (char **(*) () ) dlsym(extm_new_lib[index].handle, "get_sub_name");
	    if(get_sub_name)
	      sub_name = (*get_sub_name)();

	    if(get_max_channel == NULL || get_num_sub == NULL || get_sub_name == NULL)
	      {
		sprintf(error_message, "Error in library '%s'", lib_path);
		p_error(GENERIC, error_message);
	      }
	    for(i=0; i<extm_new_lib[index].num_sub; i++)
	      {
		extm_new_lib[index].syn_tab_ptrs[i] = (SUB_NODE_ACTION *) calloc(1, sizeof(SUB_NODE_ACTION));
		strcpy(extm_new_lib[index].syn_tab_ptrs[i]->sub_name, sub_name[i]);
	      }

	    get_enum_list = (ENUM_STRUCT * (*) () ) dlsym(extm_new_lib[index].handle, "get_enum");
	    if(get_enum_list)
	      enum_struct[index] = (*get_enum_list)();

	    for(j=0; j<extm_new_lib[index].num_sub; j++)
	      {
                for(i=0; i<NUM_EXTM_ACTIONS; i++)
		  {
	            if(strcmp(extm_new_lib[index].syn_tab_ptrs[j]->sub_name, ""))
		      {
                        sprintf(fun_name, "get_%s_%s_%s", action_name[i], dev_name, 
			    	extm_new_lib[index].syn_tab_ptrs[j]->sub_name);
		      }
	            else
		      sprintf(fun_name, "get_%s_%s", action_name[i], dev_name);

                    get_syntax_tree = (NODE_ACTION * (*) () ) dlsym(extm_new_lib[index].handle, fun_name);
		    if(get_syntax_tree)
		      extm_new_lib[index].syn_tab_ptrs[j]->root_action[i] = (*get_syntax_tree)();
		    else
		      extm_new_lib[index].syn_tab_ptrs[j]->root_action[i] = NULL;
		  }
	      }
            return YES;
        }
	else
	{
	    if(count == 2 && k == 0)
		continue;
	    else
	    {
            // now all extm libraries will be opened, so cannot p_error
            // sprintf(error_message, "Syntax library '%s' not found", lib_path);
            // p_error(GENERIC, error_message);
	    }
	}
    }
    return NO;
}

/*-h- VOID extm_open_all_lib()
 *
 * Open the library of all new extm instruments.  The library file must be in specified directory
 * and with specified name.
 */

VOID extm_open_all_lib()
{
    for(int i=0; i<NUM_NEW_EXTM_DRIVERS; i++)
        {
        int index = EXTM_FIRST_NEW_TM - EXTM_FIRST_TM + i;
        if(status_lib[index] == 0)	// first time, lib not opened yet
            {
            if(extm_open_lib(EXTM_LIBS[index], index) == YES)
                status_lib[index] = 1;
            else	// error during opening lib
                status_lib[index] = -1;
            }        
        }
   extm_first_call = NO; 
}

/*-h- LEX_VAL get_extm_tmid(char *sub_name, int &sub_index)
 *
 *  sub_name   -  sub-instrument name
 *  sub_index  -  index of sub-instrument
 *
 * Find extm TMID by sub-instrument name; used when instrument name is not in the statement.
 * Also find the index of sub-instrument.
 *
 */

LEX_VAL get_extm_tmid(char *sub_name, int &sub_index)
    {
    if(extm_first_call)
        extm_open_all_lib();
    
    for(int i=0; i<NUM_NEW_EXTM_DRIVERS; i++)
        {
        int index = EXTM_FIRST_NEW_TM - EXTM_FIRST_TM + i;
        if(status_lib[index] == 1)	
            {
            for(int j=0; j<extm_new_lib[index].num_sub; j++)
                {
                if(strcmp(extm_new_lib[index].syn_tab_ptrs[j]->sub_name, sub_name) == 0)
                    {
                    sub_index = j;
                    return index + EXTM_FIRST_TM;
                    }
                }
            }
        }
    return 0;
    }

/*-h- int get_enum_index(char *name, LEX_VAL index)
 *
 *	name	-	enum variable name
 *	index	-	index of the instrument
 *
 * Get enum variable index in the enum list by name.  Return -1 if not found.
 *
 */

int get_enum_index(char *name, LEX_VAL index)
{
    int i;

    if(enum_struct[index] == NULL)
	return -1;
    for(i=0; i<enum_struct[index]->num_enum; i++)
    {
	if(strcmp(enum_struct[index]->enum_list[i]->enum_name, name) == 0)
	    return i;
    }
    return -1;
}

/*-h- LEX_VAL verify_enum_by_val(LEX_VAL index, LEX_VAL enum_index, LEX_VAL val)
 *
 *	index   -       index of the instrument
 *	enum_index   -       index of enum
 *	val	-	found enum value to be verified
 *
 */

LEX_VAL verify_enum_by_val(LEX_VAL index, LEX_VAL enum_index, LEX_VAL val)
{
    int i;
    for(i=0; i<enum_struct[index]->enum_list[enum_index]->num_element; i++)
    {
	if(enum_struct[index]->enum_list[enum_index]->enum_element[i]->val == val)
	    return YES;
    }
    return NO;
}
    
/* due to make issue, extern used here */
extern int all_data[MAX_DATA_TYPE];   // declared in expr.cxx
extern LEX_VAL count_all_data;	// declared in expr.cxx

#define MAX_MSG_LENGTH 256

int data_size[MAX_DATA_TYPE];
TEXT expected_types[MAX_MSG_LENGTH];

/*-h- char *get_data_type_name(int typ)
 *
 *      typ      - the data type
 *
 * Return the name of the given data type
 *
 */

const char *get_data_type_name(int typ)
{
    switch (typ)
    {
      case ST_BOOLEAN:
	return "boolean";
      case ST_INTEGER:
	return "integer";
      case ST_SHORT:
	return "short";
      case ST_WORD:
//      case ST_UNSIGNED:
	return "word";
      case ST_LWORD:
	return "lword";
      case ST_FLOAT:
	return "float";
      case ST_DOUBLE:
	return "double";
      case ST_STRING:
	return "string";
      case ST_SET:
	return "set";
      case ST_LIST:
	return "list";
      case ST_BOOLEAN_TEST:
	return "boolean_test";
      case ST_FLOAT_TEST:
	return "float_test";
      case ST_INTEGER_TEST:
	return "integer_test";
    }
    return "";
}

/*-h- VOID get_data_type(int num, int *data_typ)
 *
 *      num - number of data types
 *      data_typ - data types
 *
 * By given data types, fill in the array all_data.  Used by parser to extract data types from the syntax tree.
 *
 */

VOID get_data_type(int num, int *data_typ)
{
    LEX_VAL i = 0;

    strcpy(expected_types, "data of");
    count_all_data = num;
    for(i=0; i<num; i++)
    {
	all_data[i] = data_typ[i];
// data_size used for all data types except set/list, since no array for set/list
        if(data_typ[i] == ST_BOOLEAN)
	    data_size[i] = sizeof(unsigned short);
	else if(data_typ[i] == ST_INTEGER)
	    data_size[i] = sizeof(int);
        else if(data_typ[i] == ST_SHORT)
	    data_size[i] = sizeof(short);
        else if(data_typ[i] == ST_WORD)
            data_size[i] = sizeof(unsigned short);
        else if(data_typ[i] == ST_LWORD)
            data_size[i] = sizeof(unsigned long);
        else if(data_typ[i] == ST_FLOAT)
            data_size[i] = sizeof(float);
        else if(data_typ[i] == ST_DOUBLE)
	    data_size[i] = sizeof(double);
        else if(data_typ[i] == ST_STRING)
            data_size[i] = sizeof(char); /* correct string size later */

        if(i == 0)
            sprintf(expected_types, "%s %s", expected_types, get_data_type_name(data_typ[i]));
        else if(i != num-1)
            sprintf(expected_types, "%s, %s", expected_types, get_data_type_name(data_typ[i]));
        else
            sprintf(expected_types, "%s, or %s", expected_types, get_data_type_name(data_typ[i]));
    }
}

/*-h- VOID get_message(TEXT *msg, int data_typ, int dim, int type, boolean flag)
 *
 *      msg - text message
 *      data_typ - data types
 *      dim - number of dimensions
 *      type - the pin/chan related type:
 *             0 - normal, same type as defined for the clause
 *             1 - chan set or list
 *             2 - pin
 *             3 - pin list
 *      flag - indicate whether multiple types are accepted for cases where type is 1, 2, or 3
 *
 * By given data types, fill in the array all_data.  Used by parser to extract data types from the syntax tree.
 *
 */

VOID get_message(TEXT *msg, int data_typ, int dim, int type, boolean flag)
    {
    TEXT data[20], data1[20];

    strcpy(msg, "data of");
    
    if(dim > 0) /* array */
        {
        sprintf(data, "%dd %s array", dim, get_data_type_name(data_typ));
        sprintf(data1, "%dd %s array", dim+1, get_data_type_name(data_typ));
        }
    else
        {
        strcpy(data, get_data_type_name(data_typ));
        sprintf(data1, "1d %s array", get_data_type_name(data_typ));
        }

    switch (type)
        {
        case 0: /* dim */
            sprintf(msg, "%s %s", msg, data);
            break;
        case 1: /* dim+1 */
            if(flag)
                sprintf(msg, "%s %s, or %s", msg, data, data1);
            else
                sprintf(msg, "%s %s", msg, data1);
            break;
        case 2: /* multiste */
            if(flag)
                sprintf(msg, "%s %s, or multisite %s", msg, data, data);
            else
                sprintf(msg, "%s multisite %s", msg, data);
            break;
        case 3: /* dim+1 and multisite */
            if(flag)
                sprintf(msg, "%s %s, multisite %s, %s, or multisite %s", msg, data, data, data1, data1);
            else
                sprintf(msg, "%s %s, or multisite %s", msg, data1, data1);
            break;
        default:
            break;
        }
    }

/*-h- int check_data_type(int typ)
 *
 *	typ - data type
 *
 * Get the index of given data type in all_data array.
 *
 */
    
int check_data_type(int typ)
{
    LEX_VAL i;

    for(i=0; i<count_all_data; i++)
    {
	if(typ & all_data[i])
	    return i;
    }
    return -1;
}


FP_LIST *fp_chan[MAX_PIN_CHAN] = {(FP_LIST *)NULL, (FP_LIST *)NULL};
LEX_VAL num_pin_chan_found;
FP_LIST *fp_data = (FP_LIST *)NULL;
E_LIST  *el_flag = (E_LIST *)NULL;
E_LIST  *el_on_site = (E_LIST *)NULL;
E_LIST  *el_on_site_head = (E_LIST *)NULL;
E_LIST  *el_on_site_fp_chan = (E_LIST *)NULL;
E_LIST  *parameter[MAX_CLAUSE];	// maximum clauses in a fp, should be large enough
LEX_VAL num_clause_found;
LEX_VAL index_clause_found[MAX_CLAUSE];
LEX_VAL ordered_index[MAX_CLAUSE];
E_LIST  *tmp = (E_LIST *)NULL;
unsigned long long flag_1, flag_2;
LVAL *flv[MAX_READ];
LEX_VAL read_status_type[MAX_READ];
LEX_VAL read_is_array[MAX_READ];
LWORD read_data_type[MAX_READ];
LWORD read_clause_type[MAX_READ];
LEX_VAL num_read_found;
LEX_VAL num_parsed[MAX_LEVELS];
LEX_VAL num_expected_clause;
int num_msg_level;
EXTM_MSG expected_clause[MAX_MSG_LEVEL+1];	// maximum number of error clauses
TEXT found_ids[MAX_STR_LEN+1];
TEXT prev_found_ids[MAX_STR_LEN+1];
LEX_VAL no_in_optional = NO;
int tree_level;

EXTM_TOK_BACK extm_tok_oneof[MAX_LEVELS];
LEX_VAL num_clause_found_oneof[MAX_LEVELS], num_pin_chan_found_oneof[MAX_LEVELS];
unsigned long long num_clause_flag_1[MAX_LEVELS], num_clause_flag_2[MAX_LEVELS];
extern EXTM_TOK_BACK extm_tok;
EXTM_TOK_BACK extm_enum_tok;
LEX_VAL curr_tok_pos;

EXTM_BRANCH extm_branch[MAX_LEVELS][MAX_BRANCH];

/*-h- VOID clear_extm_branch(int l, int n)
 *
 * l  -  level of syntax tree
 * n  -  number of branches
 *
 * Clear extm_branch structure for ONEOF case
 *
 */

VOID clear_extm_branch(int l, int n)
{
    for(int i=0; i<n; i++)
    {
        extm_branch[l][i].num = 0;
        extm_branch[l][i].status = NO;
    }
}

/*-h- VOID backup_extm_branch(int l, int b, int s, int n, int pc)
 *
 * l  -  level of syntax tree
 * b  -  branch index
 * s  -  start number of previouly found clauses
 * n  -  number of found clauses for the branch
 * pc -  number of found pin/chan clauuses for the branch
 *
 * Store information into extm_branch structure for the given branch of ONEOF node
 *
 */

VOID backup_extm_branch(int l, int b, int s, int n, int pc)
{
    extm_branch[l][b].num = n;
    extm_branch[l][b].num_pin_chan = pc;
    extm_branch[l][b].status = YES;
    extm_branch[l][b].flag1 = flag_1 - num_clause_flag_1[l];
    extm_branch[l][b].flag2 = flag_2 - num_clause_flag_2[l];
    for(int j=0; j<n; j++)
    {
        extm_branch[l][b].p[j] = parameter[s + j];
        extm_branch[l][b].ind[j] = index_clause_found[s + j];
    }
    set_tok_extm(extm_branch[l][b].curr_tok);
}

/*-h- int restore_extm_branch(int l, int n)
 *
 * l  -  level of syntax tree
 * n  -  number of branches
 *
 * Find the ONEOF branch with more clauses parsed; if number of clauses parsed is the same, choose the first one
 *
 */

int restore_extm_branch(int l, int n)
{
    int max = 0;
    int index = -1;
    int status = NO;
    int max_pc = 0;  // maximum pin/chan found

    for(int i=0; i<n; i++)
    {
        if(extm_branch[l][i].status == YES)
        {
            status = YES;
            if(extm_branch[l][i].num > max)
            {
                max = extm_branch[l][i].num;
                index = i;
            }
            else if(index == -1)
                index = i;
            if(extm_branch[l][i].num_pin_chan > max_pc)
                max_pc = extm_branch[l][i].num_pin_chan;
        }
    }

    if(index != -1)
    {
        for(int j=0; j<extm_branch[l][index].num; j++)
        {
            parameter[num_clause_found_oneof[l] + j] = extm_branch[l][index].p[j];
            index_clause_found[num_clause_found_oneof[l] + j] = extm_branch[l][index].ind[j];
        }
        num_clause_found = num_clause_found_oneof[l] + max;
        num_pin_chan_found = num_pin_chan_found_oneof[l] + max_pc;
        back_tok_extm(extm_branch[l][index].curr_tok);
        if(get_tok_extm(found_ids) == NO)
            strcpy(found_ids, "end of line");
        num_expected_clause = 0;  // status = YES
        flag_1 = extm_branch[l][index].flag1 + num_clause_flag_1[l];
        flag_2 = extm_branch[l][index].flag2 + num_clause_flag_2[l];
    }
    return status;
}

/*-h- int check_new_found_id()
 *
 * Check if a new entry is found
 *
 */

int check_new_found_id()
{
    for(int i=0; i<=num_msg_level; i++)
    {
        if(strcmp(found_ids, "") == 0 && strcmp(expected_clause[i].found_text, "end of line") == 0)
            return i;
        if(strcmp(expected_clause[i].found_text, found_ids) == 0)
            return i;
    }
    return -1;
}

/*-h- VOID add_an_expected_clause(const char *str)
 *
 * Add a new entry of found text and expected text
 *
 */

VOID add_an_expected_clause(const char *str)
{
    int ind, index;
    int i = 0;

    ind = check_new_found_id();
    if(num_msg_level == -1 || ind == -1)
    {
        num_msg_level++;
        if(num_msg_level > MAX_MSG_LEVEL)
            p_error(GENERIC, "Too many errors for this statement");
        expected_clause[num_msg_level].n = 0;
        expected_clause[num_msg_level].pos = curr_tok_pos;
        if(strcmp(found_ids, "") == 0)
            strcpy(expected_clause[num_msg_level].found_text, "end of line");
        else
            strcpy(expected_clause[num_msg_level].found_text, found_ids);
        index = num_msg_level;
    }
    else
        index = ind;
    num_expected_clause++;
    for(i=0; i<expected_clause[index].n; i++)
        {
        if(strcmp(expected_clause[index].expected_text[i], str) == 0)
            break;
        }
    if(i == expected_clause[index].n)
        strcpy(expected_clause[index].expected_text[expected_clause[index].n++], str);
    strcpy(prev_found_ids, found_ids);
}

/*-h- VOID clear_found_id()
 *
 * Add a new entry of found text and expected text
 *
 */

VOID clear_found_id()
{
    for(int i=0; i<MAX_MSG_LEVEL; i++)
        expected_clause[i].n = 0;
    num_msg_level = -1;
}

/*-h- LEX_VAL check_undefined_variable()
 *
 * Check if the next token is an undeclared identifier or a keyword
 *
 */

LEX_VAL check_undefined_variable()
{
    LEX_VAL tok;
    SYMBOL *sym;

    tok = get_tok();
    back_tok(tok);

    /* return YES, let the compiler to choose the correct error message */
    if(tok == L_EOL)
    {
        strcpy(found_ids, "end of line");
        curr_tok_pos = get_tok_pos_extm();
	return YES;
    }
	
    if(tok == L_IDENT)
    {
	sym = lookup (curval.vals.id);
        
        strcpy(found_ids, curval.vals.id);
	if(!(sym->flags & ST_DEFINED))
        {
            curr_tok_pos = get_tok_pos_extm();
	    return YES;
        }
    }
    else
        get_tok_extm(found_ids);
    curr_tok_pos = get_tok_pos_extm();
    return NO;
}
    
/*-h- VOID check_pin_chan(BASE_TYP data_typ)
 *
 *	data_typ	-	pin/chan data type
 *
 * Check with following rules:
 *	If any <pin_chan : TM_NAME> found, then other regular built-in pin_chan must be
 *		a single pin for pins; or a single chan for channels.
 *
 */

VOID check_pin_chan(BASE_TYP data_typ)
{
    LEX_VAL i;

    for(i=0; i<num_pin_chan_found; i++)
        {
        if( (data_typ & ST_PIN || data_typ & ST_PIN_LIST) &&
            !(fp_chan[i]->elist->expr->typ.base_typ & ST_PIN) )
            p_error(GENERIC, "Regular pin/chan must be a single pin with pins used in <pin_chan:TM_NAME> clause");
        
        if( !(data_typ & ST_PIN || data_typ & ST_PIN_LIST) &&
            !(fp_chan[i]->elist->expr->typ.base_typ & ST_WORD) )
            p_error(GENERIC, "Regular pin/chan must be a single channel with channels used in <pin_chan:TM_NAME> clause");
        }
}

/*-h- int is_new_clause(int ind)
 *
 *      ind	-	index of clause
 *
 * Check if the new clause is already in the found set
 *
 */

int is_new_clause(int ind)
{
    int i;
    for(i=0; i<num_clause_found; i++)
    {
	if(index_clause_found[i] == ind)
	    return NO;
    }
    return YES;
}

/*-h- E_LIST *get_limit_struct(E_TERM *e, LWORD typ, LEX_VAL is_array)
 *
 *      e	-	expression
 *      typ	-	limit structure type
 *
 * Create expression of limit structure; must be a variable.
 *
 */

E_LIST *get_limit_struct(E_TERM *e, LWORD typ, LEX_VAL is_array)
{
    E_LIST *el;
    ARG_LIST    *arg;
    E_TERM *t;
    COUNT   pos;
    PROC        *func;
    LVAL    *lval_ptr         = NULL;
    E_TERM *num_elem = NULL;
    ARG_LIST *walk_list;

    if(e->e_type != L_IDENT)
        p_error(GENERIC, "limit structure must be a variable");

    arg = walk_list = (ARG_LIST *) calloc (1, sizeof (ARG_LIST));
    walk_list->is_xpr = YES;
    walk_list->arg.xpr = e;
    walk_list->next = (ARG_LIST *) calloc (1, sizeof (ARG_LIST));
    walk_list = walk_list->next;
    walk_list->is_xpr = YES;
    walk_list->arg.xpr = fill_int_expr (ST_LWORD, typ);
    /* find the node for number of element */
    if(is_array > 0)
        {
        lval_ptr = &e->value.vals.lval;
        walk_list->next = (ARG_LIST *) calloc (1, sizeof (ARG_LIST));
        walk_list = walk_list->next;
        walk_list->is_xpr = YES;
        if(lval_ptr->size) /* slice array */
            {
            num_elem = lval_ptr->size->right;  /* MULTIPLY_OP for size */
            if(!num_elem)
                p_error(GENERIC, "unrecognized array of limit structure");
            walk_list->arg.xpr = num_elem;
            }
        else
            {
	    walk_list->arg.xpr = fill_int_expr (ST_LWORD, 0);  /* 0 - regular array */
            }
        }
    walk_list->next = (ARG_LIST *) calloc (1, sizeof (ARG_LIST));
    walk_list = walk_list->next;
    walk_list->is_xpr = YES;
    walk_list->arg.xpr = fill_int_expr (ST_WORD, is_array);

    pos = next_pos();
    t = tree (FUNC_CALL, pos, (E_TERM *)NULL, (E_TERM *)NULL);
    t->value.vals.func = func = (PROC *) calloc (1, sizeof(PROC));
    func->proc_no = F_EXTM_LIMIT_STRUCT;
    func->args = arg;
    t->typ = struct_anydim_typ;

    el = (E_LIST *) calloc (1, sizeof(E_LIST));
    el->expr = t;
    el->flags       = VD_DATA;

    return el;
}

/*-h- LEX_VAL parse_extm_stmt(NODE *t, int max_ch, int index)
 *
 *	t	-	root node of the syntax tree
 *	max_ch	-	maximum number of channels
 *	index	-	index of the instrument
 *
 * Parse the statement in led by going through the syntax tree.
 * Some assumption about the statement:
 *	at most two pin/chan clauses
 *
 */

LEX_VAL parse_extm_stmt(NODE *t, int max_ch, int index)
{
    LEX_VAL i, status = NO, j;
    BOOL is_multisite;
    int status_typ, enum_index, ii;
    LEX_VAL array_dim, dim_array, typ, number_site = 0;
    int match_data_type;
    COUNT   pos;
    TEXT error_message[1000], clause_text[MAX_STRING];
    LVAL    *lval_ptr         = NULL;
    E_TERM   *size_expr    = NULL;
    E_TERM   *num_elem_right_most    = NULL;
    E_TERM   *num_elem_left_most    = NULL;
    DIM_LIST *dim;
    LEX_VAL tok;
    LEX_VAL size_of_data_type;
    LWORD total_len;
    LWORD limit_struct_type;
    StructNum strNum;
    LVAL *lval_struct;
    LWORD mul_dim;
    LEX_VAL flag_at_least_one[MAX_BRANCH], found_new;


/*
* moved as a fix for SPR_104985
*/
  // set longjmp
  if (setjmp(extm_parse_jmp)) {
    //sprintf(error_message, "data of clause '%s'", clause_text);
    add_an_expected_clause(expected_types);
    num_parsed[tree_level--] = 0;
    back_tok_extm(extm_tok);
    return NO;
  }

    tree_level++;
    if(t->typ == A_CLAUSE)
    {
        strcpy(prev_found_ids, found_ids);
	strcpy(found_ids, "");

        if(strcmp(t->clause->name, "pin_chan") == 0 || strcmp(t->clause->name, "pin") == 0
		|| strcmp(t->clause->name, "chan") == 0)
	{
	    if(num_pin_chan_found >= MAX_PIN_CHAN)
	    {
	        sprintf(error_message, "At most %d pin/chans allowed in a statement", MAX_PIN_CHAN);
	        p_error(GENERIC, error_message);
	    }
	
//    check if the next token is an undeclared identifer; if so, assume it is next clause
//    pin or chan is a clause without clause_string
            //            set_tok_extm();
	    if(check_undefined_variable())
	    {
                add_an_expected_clause("data of 'pin/chan'");
                num_parsed[tree_level--] = 0;
		return NO;
	    }
		
            // set longjmp
            if (setjmp(extm_parse_jmp))
                {
                add_an_expected_clause("data of 'pin/chan'");
                num_parsed[tree_level--] = 0;
                return NO;
                }
        
	    if(strcmp(t->clause->name, "pin_chan") == 0)
	    {
                fp_chan[num_pin_chan_found++] = tsc_parse_ch_pin_expr(set_list_word_pin_typ, max_ch,
                    EXTM_NEW_CHAN_WORD, EXTM_NEW_CHAN_SET, EXTM_NEW_CHAN_LIST_C, EXTM_NEW_CHAN_LIST_V,
                    EXTM_NEW_PIN, EXTM_NEW_PIN_LIST_C, EXTM_NEW_PIN_LIST_V);
	    }
	    else if(strcmp(t->clause->name, "pin") == 0)
	    {
                fp_chan[num_pin_chan_found++] = tsc_parse_ch_pin_expr(list_pin_typ, max_ch,
                    EXTM_NEW_CHAN_WORD, EXTM_NEW_CHAN_SET, EXTM_NEW_CHAN_LIST_C, EXTM_NEW_CHAN_LIST_V,
                    EXTM_NEW_PIN, EXTM_NEW_PIN_LIST_C, EXTM_NEW_PIN_LIST_V);
                // only allow "on site <wsl>" for pin, not chan or pin_chan
                if(num_pin_chan_found == 1)  // only allowed for the first pin
                    {
                    if( found_mul_id("on site", 2, found_ids, curr_tok_pos))
                        {
                        // for this case, use standard error checking
                        extm_longjmp_case = 0;
                        el_on_site = tsc_get_el (set_list_word_pin_typ, DEFAULT_TC);
                        extm_longjmp_case = 1;
                        el_on_site_head = NULL;
                        switch (el_on_site->expr->typ.base_typ)
                            {
                            // if "on site <wsl>" is found, then add following into the function packet:
                            //      0xffffffff - ST_WORD, 0xfffffffe - ST_SET, 0xfffffffd - ST_LIST_C,
                            //                            0xfffffffc - ST_LIST_V
                            //      el_on_site
                        
                            // flag indicating on site is found; use lword so that it won't conflict
                            // with opcode which is a word
                            case ST_WORD:
                                tsc_fill_and_append_int_el(&el_on_site_head, ST_LWORD, 0xffffffff);
                                break;
                            case ST_SET:
                                tsc_fill_and_append_int_el(&el_on_site_head, ST_LWORD, 0xfffffffe);
                                el_on_site->size = MAX_SITES;
                                break;
                            case ST_LIST:
                                if (el_on_site->expr->e_type == X_LISTCON)
                                    {
                                    tsc_fill_and_append_int_el(&el_on_site_head, ST_LWORD, 0xfffffffd);
                                    }
                                else
                                    {
									el_on_site->flags |= VD_DATA;
                                    tsc_fill_and_append_int_el(&el_on_site_head, ST_LWORD, 0xfffffffc);
                                    }
                                break;
                            }
                        tsc_append_el (&el_on_site_head, el_on_site);
                        tsc_append_el (&el_on_site_head, fp_chan[0]->elist);
                        el_on_site_fp_chan = fp_chan[0]->elist;  // determine if on site is used
                        }
                    }
	    }
            else if(strcmp(t->clause->name, "chan") == 0)
            {
                fp_chan[num_pin_chan_found++] = tsc_parse_ch_pin_expr(set_list_word_typ, max_ch,
                    EXTM_NEW_CHAN_WORD, EXTM_NEW_CHAN_SET, EXTM_NEW_CHAN_LIST_C, EXTM_NEW_CHAN_LIST_V,
                    EXTM_NEW_CHAN_WORD, EXTM_NEW_CHAN_LIST_C, EXTM_NEW_CHAN_LIST_V);
	    }
            num_parsed[tree_level--]++;
            num_expected_clause = 0;
            return YES;
	}
	else
	{
	    if( found_mul_id(t->clause->clause_string, t->clause->num_tokens, found_ids, curr_tok_pos) ||
		(t->clause->num_tokens_1 > 0 && 
		found_mul_id(t->clause->clause_string_1, t->clause->num_tokens_1, found_ids, curr_tok_pos)) )
	    {
		if(is_new_clause(t->clause->index) == NO)
		{
		    sprintf(error_message,"two same clause '%s' cannot be used", found_ids);
		    p_error(GENERIC, error_message);
		}
		if(t->clause->num_data == 0)	//no data
		{
		    if(strcmp(found_ids, "") == 0)	// empty clause means no clause in STMT
		    {
			num_parsed[tree_level--]++;	// in case of multiply branches under ONEOF
			num_expected_clause = 0;
			return YES;
		    }
		    flag_1 |= t->clause->flag[0];
		    num_parsed[tree_level--]++;
		    num_expected_clause = 0;
                    parameter[num_clause_found] = NULL; // without data
                    index_clause_found[num_clause_found] = t->clause->index;
                    num_clause_found++;

		    return YES;
		}

	        // clause_text is used for reporting error message
	        if(strcmp(found_ids, ""))
		    strcpy(clause_text, found_ids);
	        else
		    strcpy(clause_text, t->clause->name);
//	check data type

		get_data_type(t->clause->num_data, t->clause->data_type);	
		    // has to be called before get_elist_flg for {} case
//    handle non clause_string clause with data here
	        if(t->clause->num_tokens == 0 && t->clause->clause_data_type != ENUM_TYPE
                   && check_undefined_variable())
	        {
                //sprintf(error_message, "data of clause '%s'", t->clause->name);
                    add_an_expected_clause(expected_types);
		    num_parsed[tree_level--] = 0;
	            return NO;
	        }
		if(t->clause->clause_data_type == ENUM_TYPE)
		{
		    if( (enum_index = get_enum_index(t->clause->enum_string, index)) == -1)
		    {
			sprintf(error_message,"enum '%s' not defined for clause '%s'",
			    t->clause->enum_string,clause_text);
			p_error(GENERIC, error_message);
		    }
		    flag_1 |= t->clause->flag[0];
		    if(found(O_GETS))
		    {
			tmp = get_elist ( word_typ );
			if(tmp->expr->e_type == L_WCON || tmp->expr->e_type == L_UCON || 
			    tmp->expr->e_type == L_ICON)
			{
			    if(verify_enum_by_val(index,enum_index,tmp->expr->value.vals.val) == NO)
			    {
				sprintf(error_message,"unexpected enum element for clause '%s'",
				    clause_text);
				p_error(GENERIC, error_message);
			    }
		 	}
		        parameter[num_clause_found] = tmp;
		        index_clause_found[num_clause_found] = t->clause->index;
		        num_clause_found++;
		        num_parsed[tree_level--]++;
		        num_expected_clause = 0;
		        return YES;
		    }
		    else
		    {
                        // back up the clause
                        extm_enum_tok.extm_oldpos = extm_tok.extm_oldpos;
                        extm_enum_tok.extm_back_b_tok_tok = extm_tok.extm_back_b_tok_tok;
                        strcpy(extm_enum_tok.extm_back_id, extm_tok.extm_back_id);
			for(j=0; j<enum_struct[index]->enum_list[enum_index]->num_element; j++)
			{
//			    strcpy(expected_clause[num_expected_clause++],
//				enum_struct[index]->enum_list[enum_index]->enum_element[j]->name);
			    if(found_mul_id(enum_struct[index]->enum_list[enum_index]->enum_element[j]->name,1,found_ids,curr_tok_pos))
			    {
			        parameter[num_clause_found] = (E_LIST *) calloc (1, sizeof (E_LIST));
			        parameter[num_clause_found]->expr = fill_int_expr (ST_WORD,
				    enum_struct[index]->enum_list[enum_index]->enum_element[j]->val);
				index_clause_found[num_clause_found] = t->clause->index;
				num_clause_found++;
				num_parsed[tree_level--]++;
				num_expected_clause = 0;
				return YES;
			    }
			}
                        back_tok_extm(extm_enum_tok);
			sprintf(error_message, "enum element of '%s'", t->clause->enum_string);
                        add_an_expected_clause(error_message);
			num_parsed[tree_level--] = 0;
			return NO;
		    }
		}
				    			
		extm_curly_case = 0;
                if((tok = get_tok()) == O_LCURLY_BRACE)
                {
                    if(t->clause->clause_data_type != READ_TYPE &&
			t->clause->clause_data_type != READ_S_TYPE &&
			t->clause->clause_data_type != READ_M_TYPE)
                        extm_curly_case = 1;
                    else
                        p_error(GENERIC, "'{' only used for 1d array for write");
                }
                back_tok(tok);

                if(check_undefined_variable()) // if undefined variable found, then it may be another clause string token
                {
                //sprintf(error_message, "data of clause '%s'", t->clause->name);
                    add_an_expected_clause(expected_types);
		    num_parsed[tree_level--] = 0;
	            return NO;
                }
        
		tmp = get_elist_flg (all_typ_arrays, NO_CHECK);   // array type already checked

    		array_dim = t->clause->is_array;

                tmp->expr->typ.base_typ = (tmp->expr->typ.base_typ & (~ST_ARRAY_OF)); // for array of limit structure
                if(tmp->expr->typ.base_typ == ST_STRUCT)
                {
                    lval_struct = &tmp->expr->value.vals.lval;
                    //if(lval_struct->offset)
                    //p_error(GENERIC, "no indexing allowed to a limit struct array");
                    strNum = lval_struct->sym->gsym->get_struct_num();
                    if(strNum == STRUCT_PARAM_TEST_INT)
                        limit_struct_type = ST_INTEGER_TEST;
                    else if(strNum == STRUCT_PARAM_TEST_FLOAT)
                        limit_struct_type = ST_FLOAT_TEST;
                    else if(strNum == STRUCT_FUNC_TEST)
                        limit_struct_type = ST_BOOLEAN_TEST;
                }
		if((match_data_type =
                    check_data_type((tmp->expr->typ.base_typ == ST_STRUCT) ? limit_struct_type:tmp->expr->typ.base_typ)) == -1)
		{
                //                    sprintf(error_message, "Wrong data type for clause '%s'", clause_text);
                    //                    p_error(GENERIC, error_message);
                // sprintf(error_message, "Correct data of clause '%s'", clause_text);
                    add_an_expected_clause(expected_types);
                    num_parsed[tree_level--] = 0;
                    back_tok_extm(extm_tok);
                    return NO;
		}

		if(t->clause->tm_id > 0)
		    check_pin_chan(tmp->expr->typ.base_typ);

//  Based on status_typ, different function packet will be created.  The meaning of various status_typ:
//	-1	-	invalid data; error, no function packet created
//	0	-	scalar data; Function packet:  ... + scalar
//	1	-	1d array and the clause is array type;  Function packet:  ...size + array ptr
//	2	-	the clause is scalar type, while the actual data is one of:
//			1d array, multisite scalar, or multisite 1d array
//			Function packet:  ... + type + num of sites + array length + array ptr
//	3	-	the clause is array type, while the actual data is one of:
//                      2d array, multisite 1d array, or multisite 2d array
//			Function packet:  ... + type + num of sites + num of elements + array length + array ptr

		status_typ = -1;
		is_multisite = is_multisite_type(tmp->expr->typ.base_typ);
		dim_array = num_dims(tmp->expr->typ);
		if(t->clause->clause_data_type == NORMAL_TYPE || 
		   (num_pin_chan_found == 0 && t->clause->clause_data_type != READ_M_TYPE &&
                   t->clause->clause_data_type != PS_TYPE))
				// if no pin/chan found before, treated as NORMAL_TYPE
		{
		    if( !is_multisite && dim_array == array_dim) 
		        status_typ = (array_dim>0) ? 1:0;	// 0 or 1
                    else
                        get_message(error_message, all_data[match_data_type], array_dim, 0, FALSE);
		}
		else if(t->clause->clause_data_type == PC_TYPE)
		{

		    if(fp_chan[0]->elist->expr->typ.base_typ == ST_WORD)
		    {
		        if( !is_multisite && dim_array == array_dim )       
		            status_typ = (array_dim>0) ? 1:0;
                        else
                            get_message(error_message, all_data[match_data_type], array_dim, 0, FALSE);
		    }
		    else if(fp_chan[0]->elist->expr->typ.base_typ == ST_SET ||
			fp_chan[0]->elist->expr->typ.base_typ == ST_LIST)
                                        // accept scalar + (array_dim+1) array
		    {
			if( array_dim == 0)
			{
		            if( !is_multisite && dim_array == array_dim )
                                status_typ = 0;
			    else if( !is_multisite && dim_array == array_dim+1 )
				status_typ = 2;
                            else
                                get_message(error_message, all_data[match_data_type], array_dim, 1, TRUE);
			}
			else
			{
		            if( !is_multisite && dim_array == array_dim )
                                status_typ = 1;
			    else if( !is_multisite && dim_array == array_dim+1 )
				status_typ = 3;
                            else
                                get_message(error_message, all_data[match_data_type], array_dim, 1, TRUE);
			}
                    }
                    else if(fp_chan[0]->elist->expr->typ.base_typ == ST_PIN)
					// accept scalar + multisite scalar
		    {
                        if( array_dim == 0)
                        {
		            if( dim_array == array_dim )
                                status_typ = 0;
			    else if( dim_array == array_dim+1 && is_multisite)
				status_typ = 2;
                            else
                                get_message(error_message, all_data[match_data_type], array_dim, 2, TRUE);
			}
			else
                        {
                            if( dim_array == array_dim && !is_multisite )
                                status_typ = 1;
                            else if( dim_array == array_dim+1 && is_multisite)
                                status_typ = 3;
                            else
                                get_message(error_message, all_data[match_data_type], array_dim, 2, TRUE);
                        }   
                    }
                    else if(fp_chan[0]->elist->expr->typ.base_typ == ST_PIN_LIST)
		    {
                        if( array_dim == 0)
                        {
			    if( dim_array == array_dim )
                                status_typ = 0;
                            else if( ( !is_multisite && dim_array == array_dim+1 ) ||
				( is_multisite && (dim_array == array_dim+1 || dim_array == array_dim+2 ) ) )
				status_typ = 2;
                            else
                                get_message(error_message, all_data[match_data_type], array_dim, 3, TRUE);
			}
			else
                        {
                            if( dim_array == array_dim && !is_multisite )
                                status_typ = 1;
                            else if( ( !is_multisite && dim_array == array_dim+1 ) ||
                                ( is_multisite && (dim_array == array_dim+1 || dim_array == array_dim+2 ) ) )
                                status_typ = 3;
                            else
                                get_message(error_message, all_data[match_data_type], array_dim, 3, TRUE);
                        }
                    }
		}
		else if(t->clause->clause_data_type == READ_TYPE)
		{
		    if(fp_chan[0]->elist->expr->typ.base_typ == ST_WORD)
		    {
			if( !is_multisite && dim_array == array_dim )
			    status_typ = (array_dim>0) ? 1:0;	// 0 or 1
                        else
                            get_message(error_message, all_data[match_data_type], array_dim, 0, FALSE);
		    }
		    else if(fp_chan[0]->elist->expr->typ.base_typ == ST_SET ||
                        fp_chan[0]->elist->expr->typ.base_typ == ST_LIST)
		    {
			if( !is_multisite && dim_array == array_dim+1 )	// only array_dim+1
			    status_typ = ((array_dim>0) ? 1:0)+2;	// 2 or 3
                        else
                            get_message(error_message, all_data[match_data_type], array_dim, 1, FALSE);
		    }
		    else if(fp_chan[0]->elist->expr->typ.base_typ == ST_PIN)
		    {
			if( dim_array == array_dim+1 && is_multisite)
			    status_typ = ((array_dim>0) ? 1:0)+2;   // 2 or 3
                        else
                            get_message(error_message, all_data[match_data_type], array_dim, 2, FALSE);
		    }
		    else if(fp_chan[0]->elist->expr->typ.base_typ == ST_PIN_LIST)
		    {
			if(is_multisite && dim_array == array_dim+2)
			    status_typ = ((array_dim>0) ? 1:0)+2;	// 2 or 3
                        else
                            get_message(error_message, all_data[match_data_type], array_dim, 3, FALSE);
		    }
		}
                else if(t->clause->clause_data_type == READ_S_TYPE)
                {
		    if( !is_multisite && dim_array == array_dim )
			status_typ = (array_dim>0) ? 1:0;   // 0 or 1
                    else
                        get_message(error_message, all_data[match_data_type], array_dim, 0, FALSE);
                }
                else if(t->clause->clause_data_type == READ_M_TYPE)
                {
                    if( is_multisite && dim_array == array_dim+1 )
                        status_typ = ((array_dim>0) ? 1:0)+2;   // 2 or 3
                    else
                        get_message(error_message, all_data[match_data_type], array_dim, 2, FALSE);
                }
		else if(t->clause->clause_data_type == PS_TYPE)
		    {
                    if(num_pin_chan_found == 0)
                        {
                        if( array_dim == 0)
                            {
                            if( dim_array == array_dim )
                                status_typ = 0;
                            else if( is_multisite && (dim_array == array_dim+1) )
                                status_typ = 2;
                            else
                                get_message(error_message, all_data[match_data_type], array_dim, 2, TRUE);
                            }
                        else
                            {
                            if( dim_array == array_dim && !is_multisite )
                                status_typ = 1;
                            else if( is_multisite && (dim_array == array_dim+1) )
                                status_typ = 3;
                            else
                                get_message(error_message, all_data[match_data_type], array_dim, 2, TRUE);
                            }
                        }
                    else
                        {
                        if(fp_chan[0]->elist->expr->typ.base_typ == ST_WORD ||
                           fp_chan[0]->elist->expr->typ.base_typ == ST_SET ||
                           fp_chan[0]->elist->expr->typ.base_typ == ST_LIST)
                            {
                            if( !is_multisite && dim_array == array_dim )
                                status_typ = (array_dim>0) ? 1:0;
                            else
                                get_message(error_message, all_data[match_data_type], array_dim, 0, FALSE);
                            }
                        else if(fp_chan[0]->elist->expr->typ.base_typ == ST_PIN ||
                                fp_chan[0]->elist->expr->typ.base_typ == ST_PIN_LIST)
                            {
                            if( array_dim == 0)
                                {
                                if( dim_array == array_dim )
                                    status_typ = 0;
                                else if( is_multisite && (dim_array == array_dim+1) )
                                    status_typ = 2;
                                else
                                    get_message(error_message, all_data[match_data_type], array_dim, 2, TRUE);
                                }
                            else
                                {
                                if( dim_array == array_dim && !is_multisite )
                                    status_typ = 1;
                                else if( is_multisite && (dim_array == array_dim+1) )
                                    status_typ = 3;
                                else
                                    get_message(error_message, all_data[match_data_type], array_dim, 2, TRUE);
                                }
                            }
                        }
		    }		
 
		if( status_typ == -1 )
		{
                //                    sprintf(error_message, "Wrong data type for clause '%s'", clause_text);
                //                    p_error(GENERIC, error_message);
                //sprintf(error_message, "Correct data of clause '%s'", clause_text);
                    add_an_expected_clause(error_message);
                    num_parsed[tree_level--] = 0;
                    back_tok_extm(extm_tok);
                    return NO;  // not reached
		}

//	flag must not be 0
		if(t->clause->flag[match_data_type] == 0)
                {   
                    sprintf(error_message,"flag 0 for clause '%s'",clause_text);
                    p_error(GENERIC, error_message);
                }

                // limit structure
                if(tmp->expr->typ.base_typ == ST_STRUCT)
                {
		    flag_1 |= t->clause->flag[match_data_type];
                    parameter[num_clause_found] = get_limit_struct(tmp->expr, (LWORD) strNum, (LEX_VAL) t->clause->is_array);
		    index_clause_found[num_clause_found] = t->clause->index;
		    num_clause_found++;
		    num_parsed[tree_level--]++;
		    num_expected_clause = 0;
                    extm_curly_case = 0;        // reset so that never misused by others

                    // set up for read test_results in the limit structure
		    read_data_type[num_read_found] = tmp->expr->typ.base_typ;
		    read_status_type[num_read_found] = (t->clause->is_array ? 1:0) + 2;  // always multisite as read_m	
		    read_is_array[num_read_found] = t->clause->is_array;	
		    read_clause_type[num_read_found] = strNum;  // used as structure type
		    flv[num_read_found] = (LVAL *) calloc (1, sizeof (LVAL));
                    *flv[num_read_found] = *lval_struct;
                    flv[num_read_found]->typ = struct_anydim_typ;
		    num_read_found++;
		    return YES;
                }
                
		if(t->clause->tm_id == 0)
		    tmp->expr->typ.base_typ = all_data[match_data_type]; // in case there are multiple types in base_typ

		typ = 0;
		if(is_multisite )
		{
		    number_site = tmp->expr->typ.dim->hi;	// 0 for conf/slice
		    if(dim_array == array_dim + 1)
		        typ = 1;	// multisite
		    else if(dim_array == array_dim + 2)
                        typ = 3;    // multisite
		}
		else if(dim_array == array_dim + 1)
		{
		    number_site = 1;
		    typ = 2;
		}

//	check array size
		if(array_dim > 0)
		{
                    dim = tmp->expr->typ.dim;
		    total_len = 1;
		    for(ii=0; ii<dim_array-array_dim; ii++)
		    {
			if(dim->hi > ANY_HI)        // non conf/slice
			    total_len *= dim->hi;
			dim = dim->next;
		    }
		    mul_dim = 1;
		    for(ii=0; ii<array_dim; ii++)
		    {
			// only the left most dimension, size may be 0
			if(t->clause->array_size[match_data_type][ii] > 0 && dim->hi
> 0 &&
			    dim->hi != t->clause->array_size[match_data_type][ii])
			{
			    sprintf(error_message, 
			    "array size must be %d for %dd for clause '%s'",
			    t->clause->array_size[match_data_type][ii], array_dim-ii,
			    clause_text);
		            p_error(GENERIC, error_message);
		            return NO;  // not reached
		        }
		        if(dim->hi > ANY_HI)	// non conf/slice
			    mul_dim *= dim->hi;
			dim = dim->next;
		    }
		    total_len *= mul_dim;
		}

		if(t->clause->clause_data_type == READ_TYPE || 
		    t->clause->clause_data_type == READ_S_TYPE ||
		    t->clause->clause_data_type == READ_M_TYPE)
		{
		    flag_1 |= t->clause->flag[match_data_type];
		    read_data_type[num_read_found] = tmp->expr->typ.base_typ;
		    read_status_type[num_read_found] = status_typ;	
		    read_is_array[num_read_found] = t->clause->is_array;	
		    read_clause_type[num_read_found] = t->clause->clause_data_type;
		    pos = next_pos();
		    if (!lval_expr (tmp->expr))
		        p_error_pos (LVAL_ONLY, pos);
		    flv[num_read_found] = (LVAL *) calloc (1, sizeof (LVAL));
		    expr_to_lval (tmp->expr, flv[num_read_found]);
		    num_read_found++;
//		    get_lval(&all_typ_arrays, &flv[num_read_found], NO_CHECK);

		    num_parsed[tree_level--]++;
		    num_expected_clause = 0;
		    parameter[num_clause_found] = NULL;	// read handled separately
		    index_clause_found[num_clause_found] = t->clause->index;
		    num_clause_found++;
		    return YES;
		}
		else
		{
		    flag_1 |= t->clause->flag[match_data_type];

//  	flag_2 is set to 1 for type 2 and 3

		    if( status_typ == 2 || status_typ == 3)
			flag_2 |= t->clause->flag[match_data_type];

//	lval_ptr will be NULL for scalar expression

                    lval_ptr = NULL;
                    if(extm_curly_case == 0)
                        lval_ptr = find_arr_lval(tmp->expr );

//	if string size is odd, LED adds 1 automatically; if size >= 255, then size is 255, but in AP, the total length for a single
//	string is 255+1+2; there are 2 bytes for declared size and actual size.  For string array, the whole declared length plus
//	extra 2 bytes are sent.
		    size_of_data_type = data_size[match_data_type];
		    if(t->clause->data_type[match_data_type] == ST_STRING &&
			status_typ > 0)
		    {
			if(extm_curly_case == 0)
			{
			    size_of_data_type = get_decl_size(lval_ptr->sym);
			    size_of_data_type += 2 + (size_of_data_type%2);
                        }
                        else
                            size_of_data_type = tmp->expr->typ.dim->size + 2;
		    }

//	for non conf/slice arrays, size_expr will be NULL

		    if(lval_ptr && is_conf_arr(lval_ptr->typ.dim))
		    {
    		        size_expr = lval_ptr->size;
    		        if(size_expr && dim_array == 1)
    		        {
    		        /* one dimension - right subtree of the size contains the number of elements */
			    if(is_multisite && number_site <= ANY_HI)	// must be multisite scalar
				num_elem_left_most = size_expr->right;
    		        }
    		        else
    		        {
			    if( !size_expr || lval_ptr->sym->flags & ST_CONF_ARR )
			    {
				/* dims related to num_elem_right_most not slice */
				dim = lval_ptr->typ.dim;
				for(i=0; i<dim_array-array_dim; i++)
				    dim = dim->next;

				if ( dim == NULL )
				{
					sprintf(error_message, "missing dimension for argument" );
		            p_error(GENERIC, error_message);
		            return NO;  // not reached
				}
				/* leftmost dim of array_dim */
				if( dim && (dim->hi > ANY_HI) )
				    num_elem_right_most = fill_int_expr(ST_INTEGER,dim->hi);
				else
                                    num_elem_right_most = fill_func_call( F_GET_DIM_SIZE, p_get_dim_size, ST_INTEGER, 0, 2, 
				    (E_TERM *)lval_ptr, fill_int_expr( ST_INTEGER, dim_array-array_dim+1 ) );
				for(i=0; i<array_dim-1; i++)
				{
				    dim = dim->next;
				    if(dim->hi > ANY_HI)
                                        num_elem_right_most=tree_typ(MULTIPLY_OP,ST_INTEGER,
				        0,num_elem_right_most,fill_int_expr(ST_INTEGER,dim->hi));
				    else
					num_elem_right_most=tree_typ(MULTIPLY_OP,ST_INTEGER,
					0,num_elem_right_most,
					fill_func_call( F_GET_DIM_SIZE,p_get_dim_size,ST_INTEGER,0,2,
					(E_TERM *)lval_ptr,fill_int_expr( ST_INTEGER,
					dim_array-array_dim+1+i+1 )));
				}

			        if(dim_array == 1) /* size_expr must be NULL */
			        {
				    /* need to get number of sites for multisite variable */
				    if(is_multisite)
				        num_elem_left_most = num_elem_right_most;
                                    /* multiply by size of the data type */
                                    size_expr = tree_typ( MULTIPLY_OP, ST_INTEGER, 0,num_elem_right_most,
			                fill_int_expr( ST_INTEGER, size_of_data_type));
			        }
			        else
			        {
			            if(is_multisite && number_site <= ANY_HI)
				    {
				        num_elem_left_most = fill_func_call( F_GET_DIM_SIZE, p_get_dim_size, ST_INTEGER, 0, 2,
					    (E_TERM *)lval_ptr, fill_int_expr( ST_INTEGER, 1 ) ); // multisite is the first dim
				    }
				    if( !size_expr )
				    {
                                        /* multiply by all dimensions except first */
				        size_expr = num_elem_right_most;
                                        for( i=dim_array-array_dim; i>0; i-- )
                                        {
                                            size_expr = tree_typ( MULTIPLY_OP, ST_INTEGER, 0, size_expr,
                                            fill_func_call( F_GET_DIM_SIZE, p_get_dim_size, ST_INTEGER, 0, 2, (E_TERM *)lval_ptr,
				            fill_int_expr( ST_INTEGER, i )) );
                                        }
                                        /* multiply by size of the data type */
                                        size_expr = tree_typ( MULTIPLY_OP, ST_INTEGER, 0,size_expr,
					fill_int_expr( ST_INTEGER, size_of_data_type));
				    }
      		                }
      		            }
			}
		    }

		    switch ( status_typ )
		    {
			case 0:
//	check MAX/MIN for constants if given in the syntax definition

			    if(t->clause->MAX != 0 || t->clause->MIN !=0)
			    {
			        if(tmp->expr->e_type == L_ICON || tmp->expr->e_type == L_UCON ||
				    tmp->expr->e_type == L_WCON)
				{
				    if( (tmp->expr->typ.base_typ == ST_LWORD && ((unsigned long) tmp->expr->value.vals.val > t->clause->MAX || 
					(unsigned long) tmp->expr->value.vals.val < t->clause->MIN))
                                        || (tmp->expr->typ.base_typ == ST_WORD && ((unsigned short) tmp->expr->value.vals.val > t->clause->MAX || 
					(unsigned short) tmp->expr->value.vals.val < t->clause->MIN))
                                        || (tmp->expr->typ.base_typ != ST_LWORD && tmp->expr->typ.base_typ != ST_WORD &&
                                        (tmp->expr->value.vals.val > t->clause->MAX || tmp->expr->value.vals.val < t->clause->MIN)) )
				    {
				        sprintf(error_message,"Data out of range (%e - %e) for clause '%s'",  
					    t->clause->MIN, t->clause->MAX, clause_text);
				        p_error(GENERIC, error_message);
				    }
				}
				else if(tmp->expr->e_type == L_FCON || tmp->expr->e_type == L_DCON)
                                {
                                    if(tmp->expr->value.vals.dn > t->clause->MAX || 
                                        tmp->expr->value.vals.dn < t->clause->MIN)
                                    {
                                        sprintf(error_message, "Data out of range (%e - %e) for clause '%s'", 
					    t->clause->MIN, t->clause->MAX, clause_text);
                                        p_error(GENERIC, error_message);
                                    }
                                }
			    }
//	for STRING type, an extra word used to indicate whether it is constant (0) or variable (1)
			    if(t->clause->data_type[match_data_type] == ST_STRING) 
			    {
				parameter[num_clause_found] = (E_LIST *) calloc (1, sizeof (E_LIST));
				if(tmp->expr->e_type==L_SCON)
				    parameter[num_clause_found]->expr = fill_int_expr (ST_WORD,0);
			        else
				{
				    tmp->flags       = VD_DATA;
                                    parameter[num_clause_found]->expr = fill_int_expr (ST_WORD,1);
				}
				parameter[num_clause_found]->next = tmp;
			    }
			    else if(t->clause->tm_id != 0)
			    {
				parameter[num_clause_found] = (E_LIST *) calloc (1, sizeof(E_LIST));
				switch (tmp->expr->typ.base_typ)
				{
				case ST_WORD:
				    parameter[num_clause_found]->expr = fill_int_expr(ST_WORD,0);
				    break;
				case ST_SET:
				    tmp->size = max_ch;
				    parameter[num_clause_found]->expr = fill_int_expr(ST_WORD,1);
				    break;
				case ST_LIST:
				    if(tmp->expr->e_type==X_LISTCON)
					parameter[num_clause_found]->expr = fill_int_expr(ST_WORD,2);
				    else
				    {
					tmp->flags       = VD_DATA;
					parameter[num_clause_found]->expr = fill_int_expr(ST_WORD,3);
				    }
				    break;
				case ST_PIN:
				    parameter[num_clause_found]->expr = fill_int_expr(ST_WORD,4);
				    break;
				case ST_PIN_LIST:
				    if(tmp->expr->e_type==X_LISTCON)
					parameter[num_clause_found]->expr = fill_int_expr(ST_WORD,5);
				    else
				    {
					tmp->flags       = VD_DATA;
					parameter[num_clause_found]->expr = fill_int_expr(ST_WORD,6);
				    }
				    break;
				default:  // for contstant chan
				    parameter[num_clause_found]->expr = fill_int_expr(ST_WORD,0);
				    tmp->expr->typ.base_typ = ST_WORD;
				    break;
				}
				parameter[num_clause_found]->next = tmp;
			    }
			    else if(tmp->expr->typ.base_typ == ST_LIST)
			    {
				parameter[num_clause_found] = (E_LIST *) calloc (1, sizeof(E_LIST));
				if(tmp->expr->e_type==X_LISTCON)
				    parameter[num_clause_found]->expr = fill_int_expr(ST_WORD,0);
				else
				{
				    tmp->flags       = VD_DATA;
				    parameter[num_clause_found]->expr = fill_int_expr(ST_WORD,1);
				}
				parameter[num_clause_found]->next = tmp;
			    }
			    else if(tmp->expr->typ.base_typ == ST_SET)
			    {
				tmp->size = max_ch;
				parameter[num_clause_found] = tmp;
			    }
			    else
			        parameter[num_clause_found] = tmp;
			    break;
			case 1:
//	check array size if given in the syntax definition
/*
			    if(t->clause->is_array == 1 &&
				t->clause->array_size[match_data_type][0] != 0 && 
				t->clause->array_size[match_data_type][0] != num_elements (tmp->expr->typ.dim))
			    {
			        sprintf(error_message, "Array size must be '%d' for clause '%s'",
				    t->clause->array_size[0][0], clause_text);
			        p_error(GENERIC, error_message);
			    }
*/

			    parameter[num_clause_found] = (E_LIST *) calloc (1, sizeof (E_LIST));
			    if(size_expr)
			        parameter[num_clause_found]->expr = size_expr;
			    else
				parameter[num_clause_found]->expr = fill_int_expr(ST_LWORD,
				    size_of_data_type*mul_dim);
//	if STRING type, an extra word used to indicate STRING size
                            if(t->clause->data_type[match_data_type] == ST_STRING)
                            {
				parameter[num_clause_found]->next = (E_LIST *) calloc (1, sizeof (E_LIST));
				parameter[num_clause_found]->next->expr = fill_int_expr (ST_WORD,size_of_data_type);
				parameter[num_clause_found]->next->next = tmp;
			    }
			    else
			        parameter[num_clause_found]->next     = tmp;
			    tmp->flags       = VD_DATA;
			    break;
                        case 2:
			    parameter[num_clause_found] = (E_LIST *) calloc (1, sizeof (E_LIST));
			    parameter[num_clause_found]->expr = fill_int_expr (ST_WORD, typ);
			    parameter[num_clause_found]->next = (E_LIST *) calloc (1, sizeof (E_LIST));
			    if(number_site > ANY_HI)
			        parameter[num_clause_found]->next->expr = fill_int_expr (ST_WORD, number_site);
			    else
				parameter[num_clause_found]->next->expr = num_elem_left_most;
			    parameter[num_clause_found]->next->next = (E_LIST *) calloc (1, sizeof (E_LIST));
			    if(size_expr)
                                parameter[num_clause_found]->next->next->expr = size_expr;
			    else
			        parameter[num_clause_found]->next->next->expr = fill_int_expr (ST_LWORD,
			            size_of_data_type*num_elements (tmp->expr->typ.dim));
			    if(t->clause->data_type[match_data_type] == ST_STRING)
			    {
				parameter[num_clause_found]->next->next->next = (E_LIST *) calloc (1, sizeof (E_LIST));
				parameter[num_clause_found]->next->next->next->expr=fill_int_expr(ST_WORD,size_of_data_type);
			        parameter[num_clause_found]->next->next->next->next = tmp;
			    }
			    else
				parameter[num_clause_found]->next->next->next = tmp;
			    tmp->flags       = VD_DATA;
			    break;
                        case 3:
			    parameter[num_clause_found] = (E_LIST *) calloc (1, sizeof (E_LIST));
			    parameter[num_clause_found]->expr = fill_int_expr (ST_WORD, typ);
			    parameter[num_clause_found]->next = (E_LIST *) calloc (1, sizeof (E_LIST));
			    if(number_site > ANY_HI)
			        parameter[num_clause_found]->next->expr = fill_int_expr (ST_WORD, number_site);
                            else
                                parameter[num_clause_found]->next->expr = num_elem_left_most;
			    parameter[num_clause_found]->next->next = (E_LIST *) calloc (1, sizeof (E_LIST));
			    if(num_elem_right_most)
				parameter[num_clause_found]->next->next->expr = num_elem_right_most;
			    else
			    {
				/* find the number element of right most dimension */
/*
				dim = tmp->expr->typ.dim;
				while(dim->next)
				    dim = dim->next;
*/
			        parameter[num_clause_found]->next->next->expr = fill_int_expr (ST_LWORD, mul_dim);
			    }
			    parameter[num_clause_found]->next->next->next = (E_LIST *) calloc (1, sizeof (E_LIST));
			    if(size_expr)
				parameter[num_clause_found]->next->next->next->expr = size_expr;
			    else
			        parameter[num_clause_found]->next->next->next->expr = fill_int_expr (ST_LWORD,
			            size_of_data_type*total_len);
			    if(t->clause->data_type[match_data_type] == ST_STRING)
			    {
				parameter[num_clause_found]->next->next->next->next = (E_LIST *) calloc (1, sizeof (E_LIST));
				parameter[num_clause_found]->next->next->next->next->expr = fill_int_expr (ST_WORD, size_of_data_type);
				parameter[num_clause_found]->next->next->next->next->next = tmp;
			    }
			    else
			        parameter[num_clause_found]->next->next->next->next = tmp;
			    tmp->flags       = VD_DATA;
			    break;
		    }
		    index_clause_found[num_clause_found] = t->clause->index;
		    num_clause_found++;
		    num_parsed[tree_level--]++;
		    num_expected_clause = 0;
                    extm_curly_case = 0;        // reset so that never misused by others
		    return YES;
		}
	    }
	    else
	    {
            //                if(strcmp(found_ids, prev_found_ids))
            //                    num_expected_clause = 0;
            //    strcpy(prev_found_ids, found_ids);
                add_an_expected_clause(t->clause->clause_string);
                if(strcmp(t->clause->clause_string_1, ""))
                    add_an_expected_clause(t->clause->clause_string_1);
		num_parsed[tree_level--] = 0;
	        return NO;
	    }
	}
    }

    if(t->typ == AT_LEAST_ONE)
        {
        for(i=0; i<t->num_branch; i++)
            flag_at_least_one[i] = NO;
        while (1)
            {
            found_new = NO;
            for(i=0; i<t->num_branch; i++)
                {
                if(flag_at_least_one[i] == NO)
                    {
                    status = parse_extm_stmt(t->next_node[i], max_ch, index);
                    if(status == YES)
                        {
                        flag_at_least_one[i] = YES;
                        found_new = YES;
                        }
                    }
                }
            if(found_new == NO)
                {
                status = NO;
                for(i=0; i<t->num_branch; i++)
                    {
                    if(flag_at_least_one[i] == YES)
                        {
                        status = YES;
                        break;
                        }
                    }
                num_parsed[tree_level+1] = 0;
                tree_level--;
                return status;
                }
            }
        }
    
    for(i=0; i<t->num_branch; i++)
    {
        if(status == YES && no_in_optional == NO)  // initially status = NO, so not called for i=0 case
	    num_parsed[tree_level]++;
	if(t->typ != ONEOF)	// ONEOF needs no_in_optional
            no_in_optional = NO;	// used in case of NO for OPTIONAL node
	if(i == 0)
	{
            if(t->typ == ONEOF)
            {
                clear_extm_branch(tree_level, t->num_branch);
                num_clause_found_oneof[tree_level] = num_clause_found;
                num_pin_chan_found_oneof[tree_level] = num_pin_chan_found;
                set_tok_extm(extm_tok_oneof[tree_level]);
                num_clause_flag_1[tree_level] = flag_1;
                num_clause_flag_2[tree_level] = flag_2;
            }
	    status = parse_extm_stmt(t->next_node[i], max_ch, index);
	    if(t->typ == OPTIONAL)
	    {
		if(status == NO)
		{
		    if(num_parsed[tree_level+1] == 0)
		    {
			no_in_optional = YES;
			status = YES;
		    }
		}
		else
		    num_parsed[tree_level]++;
		num_parsed[tree_level+1] = 0;
                //		status = YES;
		tree_level--;
		return status;
	    }
            else if(t->typ == ONEOF)
                {
                if(status == YES)
                    backup_extm_branch(tree_level, i, num_clause_found_oneof[tree_level], num_clause_found-num_clause_found_oneof[tree_level],
                        num_pin_chan_found-num_pin_chan_found_oneof[tree_level]);
                // reset flags
                flag_1 = num_clause_flag_1[tree_level];
                flag_2 = num_clause_flag_2[tree_level];
                }
	    continue;
	}

        //        if(t->typ == ONEOF)
        //            strcpy(prev_found_ids, found_ids);
	if(status == YES)
	{
//	    num_parsed[tree_level]++;
	    num_parsed[tree_level+1] = 0;
	    if(t->typ == SERIAL)
	    {
		status = parse_extm_stmt(t->next_node[i], max_ch, index);
	    }
	    else if(t->typ == ONEOF)
	    {
                num_clause_found = num_clause_found_oneof[tree_level];
                num_pin_chan_found = num_pin_chan_found_oneof[tree_level];
                back_tok_extm(extm_tok_oneof[tree_level]);
		status = parse_extm_stmt(t->next_node[i], max_ch, index);
                if(status == YES)
                    backup_extm_branch(tree_level, i, num_clause_found_oneof[tree_level], num_clause_found-num_clause_found_oneof[tree_level],
                        num_pin_chan_found-num_pin_chan_found_oneof[tree_level]);
                // reset flags
                flag_1 = num_clause_flag_1[tree_level];
                flag_2 = num_clause_flag_2[tree_level];
	    }
	    else if(t->typ == OPTIONAL)
	    {
		tree_level--;
		return YES;
	    }
	}
	else
	{
	    if(num_parsed[tree_level+1] > 0)	// status = NO case
		num_parsed[tree_level]++;
	    num_parsed[tree_level+1] = 0;
            if(t->typ == SERIAL)
            {
		tree_level--;
		return NO;
	    }
            else if(t->typ == ONEOF)
            {
                num_clause_found = num_clause_found_oneof[tree_level];
                num_pin_chan_found = num_pin_chan_found_oneof[tree_level];
                back_tok_extm(extm_tok_oneof[tree_level]);
		//if(num_parsed[tree_level] > 0)	// assume first clause under ONE branches must be different
		//{
		//    tree_level--;
		//    return NO;
		//}
                status = parse_extm_stmt(t->next_node[i], max_ch, index);
                if(status == YES)
                    backup_extm_branch(tree_level, i, num_clause_found_oneof[tree_level], num_clause_found-num_clause_found_oneof[tree_level],
                        num_pin_chan_found-num_pin_chan_found_oneof[tree_level]);
                // reset flags
                flag_1 = num_clause_flag_1[tree_level];
                flag_2 = num_clause_flag_2[tree_level];
                //                if(status == NO && strcmp(found_ids, prev_found_ids))
                //                    num_expected_clause = 0;
            }
            else if(t->typ == OPTIONAL)	// this case should never be reached
            {
		tree_level--;
                return YES;
            }   
	}
    }

    if(t->typ == ONEOF)
        status = restore_extm_branch(tree_level, t->num_branch);
    
    if(strcmp(found_ids, "") && no_in_optional == YES)
    {
        add_an_expected_clause("end of line");
	no_in_optional = NO;	// reset
    }
    num_parsed[tree_level+1] = 0;
    tree_level--;
    return status;
}

/*-h- LEX_VAL index_from_stype(LEX_VAL s)
 *
 *      s - type of action
 *
 * Transfer the type in Led to the type in EXTM for an action.
 *
 */

LEX_VAL index_from_stype(LEX_VAL s)
{
    if( s == K_ABORT ) return EXTM_ABORT;
    else if( s == K_CLEAR ) return EXTM_CLEAR;
    else if( s == K_CLOSE ) return EXTM_CLOSE;
    else if( s == K_CONNECT ) return EXTM_CONN;
    else if( s == K_DEFINE ) return EXTM_DEFINE;
    else if( s == K_DISABLE ) return EXTM_DISABLE;
    else if( s == K_DISCONNECT ) return EXTM_DISCONN;
    else if( s == K_ENABLE ) return EXTM_ENABLE;
    else if( s == K_END ) return EXTM_END;
    else if( s == K_EXECUTE ) return EXTM_EXECUTE;
    else if( s == K_GATE ) return EXTM_GATE;
    else if( s == K_GENERATE ) return EXTM_GENERATE;
    else if( s == K_INITIALIZE ) return EXTM_INITIALIZE;
    else if( s == K_LISTEN ) return EXTM_LISTEN;
    else if( s == K_LOAD ) return EXTM_LOAD;
    else if( s == K_MEASURE ) return EXTM_MEASURE;
    else if( s == K_OPEN ) return EXTM_OPEN;
    else if( s == K_POLL ) return EXTM_POLL;
    else if( s == K_PRESCALE ) return EXTM_PRESCALE;
    else if( s == K_READ ) return EXTM_READ;
    else if( s == K_RESET ) return EXTM_RESET;
    else if( s == K_SELECT ) return EXTM_SELECT;
    else if( s == K_SEND ) return EXTM_SEND;
    else if( s == K_SET ) return EXTM_SET;
    else if( s == K_START ) return EXTM_START;
    else if( s == K_STOP ) return EXTM_STOP;
    else if( s == K_STORE ) return EXTM_STORE;
    else if( s == K_TALK ) return EXTM_TALK;
    else if( s == K_UNLOAD ) return EXTM_UNLOAD;
    else if( s == K_WAIT ) return EXTM_WAIT;
    else
	return NUM_EXTM_ACTIONS;	// not supported
}

/*-h- LEX_VAL in_an_array(LEX_VAL index)
 *
 *	index - clause index
 *
 * Check if a given clause index is in the array.
 *
 */

LEX_VAL in_an_array(LEX_VAL index)
{
    LEX_VAL i;

    for(i=0; i<num_clause_found; i++)
    {
	if(index == index_clause_found[i])
	    return i;
    }
    return i;
}

/*-h- LEX_VAL get_opcode(LEX_VAL lib_index, LEX_VAL sub_index, LEX_VAL action_index, LEX_VAL *pp)
 *
 *	lib_index - index of the EXTM
 *	sub_index - index of the sub-instrument
 *	action_index - the index of an action
 *	pp - flag of PASS_PIN
 *
 * Get the opcode from the syntax tree.  Each STMT may contain multiple function packet definitions.
 *
 */


LEX_VAL get_opcode(LEX_VAL lib_index, LEX_VAL sub_index, LEX_VAL action_index, LEX_VAL *pp)
{
    LEX_VAL i, j, opcode=0;
    LEX_VAL count, lcl_tmp;

    for(i=0; i<extm_new_lib[lib_index].syn_tab_ptrs[sub_index]->root_action[action_index]->num_fp; i++)
    {
	count = 0;
	for(j=0; j<extm_new_lib[lib_index].syn_tab_ptrs[sub_index]->root_action[action_index]->fp[i]->num_clauses; j++)
	{
	    lcl_tmp = in_an_array(extm_new_lib[lib_index].syn_tab_ptrs[sub_index]->root_action[action_index]->fp[i]->clause_index[j]);
	    if(lcl_tmp == num_clause_found)	// not found
	    {
//		if(extm_new_lib[lib_index].syn_tab_ptrs[action_index]->fp[i]->optional[j] == 0)	// not optional
//		    break;	// not match
//		else
		    continue;	// still OK since optional
	    }
	    else
	        ordered_index[count++] = lcl_tmp;
	}

	if(j == extm_new_lib[lib_index].syn_tab_ptrs[sub_index]->root_action[action_index]->fp[i]->num_clauses &&
	    num_clause_found == count)
	{
	    opcode = extm_new_lib[lib_index].syn_tab_ptrs[sub_index]->root_action[action_index]->fp[i]->opcode;
	    *pp = extm_new_lib[lib_index].syn_tab_ptrs[sub_index]->root_action[action_index]->fp[i]->pin_chan_flag;
	    return opcode;
	}
    }
    return 0;	// not match
}

/*-h- PRIVATE WORD get_typ_const(BASE_TYP ltx2_type)
 *
 *       ltx2_type - ST_WORD, ST_SET, ST_LIST
 *
 *  This function returns the extm constant corresponding to the ltx2 parsing
 *  function.  This prevents the ltx2 constants from being used in other
 *  directories.
 *
 */

PRIVATE WORD get_typ_const(BASE_TYP ltx2_type)
{
    WORD result;

    switch (ltx2_type)
    {
        case ST_BOOLEAN:
            result = TM_BOOLEAN;
            break;
        case ST_SHORT:
            result = TM_SHORT;
            break;
        case ST_WORD:
            result = TM_WORD;
            break;
        case ST_LWORD:
            result = TM_LWORD;
            break;
        case ST_INTEGER:
            result = TM_INTEGER;
            break;
        case ST_FLOAT:
            result = TM_FLOAT;
            break;
        case ST_DOUBLE:
            result = TM_DOUBLE;
            break;
        case ST_SET:
            result = TM_SET;
            break;
        case ST_LIST:
            result = TM_LIST;
            break;
        case ST_PIN:
            result = TM_PIN;
            break;
        case ST_PIN_LIST:
            result = TM_PIN_LIST;
            break;
        case ST_STRING:
            result = TM_STRING;
            break;
        default:
            result = 0;   /* Error condition */
            break;
    }
    return result;
}

/*-h- VOID extm_array_read(STMT *s, LEX_VAL tmid, LEX_VAL read_m, E_TERM *e_chan, LVAL *lval, LEX_VAL baseType, LVAL is_array)
 *
 *	*s		-	the statement that is parsed
 *	tmid		-	tm id
 *	read_m		-	flag, 1 - READ_M_TYPE; 0 otherwise
 *	*e_chan		-	the channel number e_term
 *	*lval		-	lval of read expression
 *	baseType	-	data type of array
 *	is_array	-	number of dimensions
 *
 *  This routine creates a BIF call for array read.
 *
 */

VOID extm_array_read(STMT *s, LEX_VAL tmid, LEX_VAL read_m, E_TERM *e_chan, LVAL *lval_ptr, LEX_VAL baseType, LEX_VAL is_array)
{
    ARG_LIST *arg_list;
    ARG_LIST *walk_list;
    LWORD dim_count;
    LCOUNT desc_off;
    STMT    *s_ptr;
    LWORD is_conf;
    DIM_LIST *dim;

    arg_list = (ARG_LIST *) calloc (1, sizeof (ARG_LIST));
    arg_list->is_xpr = NO;
    arg_list->arg.lval = lval_ptr;

    /* get all the array dimensions and push them one by one */
    dim_count = 0;
    walk_list = tsc_push_all_lval_array_dims (arg_list, arg_list->arg.lval->typ.dim, &dim_count);

    /* Push the number of array dimensions */
    walk_list->next = fill_expr_arg (tsc_fill_int_expr (ST_LWORD, dim_count));

    /* Push on the IMMED flag so this can be read as a list at the TC */
    walk_list->next->next = fill_expr_arg (tsc_fill_int_expr (ST_LWORD, LWORD (IMMED)));

    /* advance walk_list pointer */
    walk_list = walk_list->next->next;

    /* if we deal with a conformant array - push the offset of the conformant array descriptor */
    /* and a zero flag (to help bif recognize that conformant array has been passed to the syntax */

    /* if any dimemsion is slice/conformant, then conformant/slice for the whole array */
    dim = lval_ptr->typ.dim;
    is_conf = 0;
    while( dim )
    {
	if(dim->hi <= ANY_HI)
	{
	    is_conf = 1;
	    break;
	}
	dim = dim->next;
    }
    if (is_conf)
    {
        /* calculate the array descriptor's offset */
        desc_off = lval_ptr->sym->offset - conf_descriptor_size (lval_ptr->sym->typ.dim);

        /* conformant array descriptor */
        walk_list->next  = fill_expr_arg (tsc_fill_int_expr (ST_LWORD, LWORD (desc_off)));

        /* push zero flag - in case of regular array there'd be IMMED flag after channel data */
        walk_list->next->next = fill_expr_arg (tsc_fill_int_expr (ST_LWORD, LWORD (0)));

        /* advance pointer */
        walk_list = walk_list->next->next;
    }

    /* Push the data type on the TC stack */
    walk_list->next = fill_expr_arg (tsc_fill_int_expr (ST_LWORD, (LWORD) get_typ_const(baseType)));

    /* for READ_M_TYPE, no pin/chan needed */
    if(read_m == 1)
    {
	walk_list->next->next = fill_expr_arg(tsc_fill_int_expr(ST_WORD,0));
  	/* advance walk_list pointer */
	walk_list = walk_list->next->next;
    }
    else
    {
        /* Push the channel set or word on the TC stack */
        walk_list->next->next = fill_expr_arg (e_chan);

        /* Push the channel data type on the TC stack */
        walk_list->next->next->next = fill_expr_arg(tsc_fill_int_expr(ST_WORD,(LCOUNT)get_typ_const(e_chan->typ.base_typ)));
        /* advance walk_list pointer */
        walk_list = walk_list->next->next->next;
    }

    if(is_array > 1)
    {
        /* Push number of dimension on the TC stack */
	walk_list->next  = fill_expr_arg (tsc_fill_int_expr (ST_WORD,is_array));
	walk_list = walk_list->next;
    }
	
    /* Push the tmid on the TC stack */
    walk_list->next = fill_expr_arg(tsc_fill_int_expr(ST_WORD,tmid));

    for (s_ptr = s; s_ptr->cont; s_ptr = s_ptr->cont)
	;

    /* Create and set up a statement */
    s_ptr->cont = new_stmt();
    s_ptr->cont->s_type = PROC_CALL;

    /* Ship it! */
    if(is_array > 1)
        fill_proc_call (s_ptr->cont, F_EXTM_READ_ARRAY_M, no_typ, arg_list);
    else
        fill_proc_call (s_ptr->cont, F_EXTM_READ_ARRAY, no_typ, arg_list);
}

/*-h- VOID extm_string_read(STMT *s, LEX_VAL tmid, LEX_VAL read_m, E_TERM *e_chan, LVAL *lval_ptr, LEX_VAL typ, LEX_VAL is_array)
 *
 *	*s		-	the statement that is parsed
 *	tmid		-	tm id
 *	read_m		-	flag, 1 - READ_M_TYPE; 0 otherwise
 *	*lval_ptr	-	lval of read expression
 *	typ		-	type, 1, 2, or 3 for read
 *	is_array	-	0 - string; 1 - string array
 *
 *  This routine creates a BIF call for string read.
 *
 *  Multi-dimension array is not allowed for STRING type by the syntax parser.
 *
 */

VOID extm_string_read(STMT *s, LEX_VAL tmid, LEX_VAL read_m, E_TERM *e_chan, LVAL *lval_ptr, LEX_VAL typ, LEX_VAL is_array)
{
    ARG_LIST *arg_list;
    ARG_LIST *walk_list;
    LWORD dim_count;
    LCOUNT desc_off;
    STMT    *s_ptr;
    LWORD is_conf;
    DIM_LIST *dim;

    arg_list = (ARG_LIST *) calloc (1, sizeof (ARG_LIST));
    arg_list->is_xpr = NO;
    arg_list->arg.lval = lval_ptr;

    /* get all the array dimensions and push them one by one */
    dim_count = 0;
    walk_list = tsc_push_all_lval_array_dims (arg_list, arg_list->arg.lval->typ.dim, &dim_count);

    /* Push the number of array dimensions */
    walk_list->next = fill_expr_arg (tsc_fill_int_expr (ST_LWORD, dim_count));

    /* Push on the IMMED flag so this can be read as a list at the TC */
    walk_list->next->next = fill_expr_arg (tsc_fill_int_expr (ST_LWORD, LWORD (IMMED)));

    /* advance walk_list pointer */
    walk_list = walk_list->next->next;

    /* if we deal with a conformant array - push the offset of the conformant array descriptor */
    /* and a zero flag (to help bif recognize that conformant array has been passed to the syntax */

    /* if any dimemsion is slice/conformant, then conformant/slice for the whole array */
    dim = lval_ptr->typ.dim;
    is_conf = 0;
    while( dim )
    {
	if(dim->hi <= ANY_HI)
	{
	    is_conf = 1;
	    break;
	}
	dim = dim->next;
    }
    if (is_conf)
    {
        /* calculate the array descriptor's offset */
        desc_off = lval_ptr->sym->offset - conf_descriptor_size (lval_ptr->sym->typ.dim);

        /* conformant array descriptor */
        walk_list->next  = fill_expr_arg (tsc_fill_int_expr (ST_LWORD, LWORD (desc_off)));

        /* push zero flag - in case of regular array there'd be IMMED flag after channel data */
        walk_list->next->next = fill_expr_arg (tsc_fill_int_expr (ST_LWORD, LWORD (0)));

        /* advance pointer */
        walk_list = walk_list->next->next;
    }

    /* Push the string size on the TC stack */
    walk_list->next = fill_expr_arg (tsc_fill_int_expr (ST_WORD, (WORD) get_decl_size(lval_ptr->sym)));
    walk_list = walk_list->next;

    if(read_m == 0 && (is_array == 0 || (is_array == 1 && (typ == 2 || typ == 3))))
    {
	/* Push the channel set or word on the TC stack */
	walk_list->next = fill_expr_arg (e_chan);
	/* Push the channel data type on the TC stack */
	walk_list->next->next=fill_expr_arg(tsc_fill_int_expr(ST_WORD,(LCOUNT)get_typ_const(e_chan->typ.base_typ)));
	walk_list = walk_list->next->next;
    }
    if(read_m == 0 && is_array == 1 && (typ == 2 || typ == 3))
    {
	walk_list->next = fill_expr_arg(tsc_fill_int_expr(ST_WORD,1));
	walk_list = walk_list->next;
    }
    else if(read_m == 0 && is_array == 1 && (typ == 1))
    {
	walk_list->next = fill_expr_arg(tsc_fill_int_expr(ST_WORD,0));
	walk_list = walk_list->next;
    }
	
    /* Push READ_M_TYPE flag on the TC stack */
    walk_list->next = fill_expr_arg(tsc_fill_int_expr(ST_WORD,read_m));
    walk_list = walk_list->next;

    /* Push the tmid on the TC stack */
    walk_list->next = fill_expr_arg(tsc_fill_int_expr(ST_WORD,tmid));

    for (s_ptr = s; s_ptr->cont; s_ptr = s_ptr->cont)
	;

    /* Create and set up a statement */
    s_ptr->cont = new_stmt();
    s_ptr->cont->s_type = PROC_CALL;

    /* Ship it! */
    if(is_array == 0)
        fill_proc_call (s_ptr->cont, F_EXTM_READ_STRING_S, no_typ, arg_list);
    else
	fill_proc_call (s_ptr->cont, F_EXTM_READ_STRING_M, no_typ, arg_list);
}

/*-h- VOID extm_limit_struct_read(STMT *s, LEX_VAL tmid)
 *
 *	*s		-	the statement that is parsed
 *	tmid		-	tm id
 *
 *  This routine creates a BIF call for test_result in the limit structure, treated as
 *  read_m type - always multisite regardless of the type of test_pins.  
 *
 */

VOID extm_limit_struct_read(STMT *s, LEX_VAL tmid)
{
    ARG_LIST    *arg_list;
    STMT    *s_ptr;

    /* only need tmid, all other limit struct related information already in by write action packet */
    /* Push the tmid on the TC stack */
    arg_list = fill_expr_arg(tsc_fill_int_expr (ST_WORD, tmid));

    for (s_ptr = s; s_ptr->cont; s_ptr = s_ptr->cont)
	;

    /* Create and set up a statement */
    s_ptr->cont = new_stmt();
    s_ptr->cont->s_type = PROC_CALL;

    fill_proc_call (s_ptr->cont, F_EXTM_READ_LIMIT_STRUCT, no_typ, arg_list);
}

/*-h- VOID extm_parse_stmts(STMT *s, LEX_VAL stype, LEX_VAL dev, TEXT *dev_name, int sub_index)
 *
 *	*s - STMT statement
 *	stype - action type
 *	dev - device
 *	*dev_name - device name
 *      sub_index - index of sub-instrument
 *
 * Main entry to EXTM compiler, called by Led.
 *
 */


VOID extm_parse_stmts(STMT *s, LEX_VAL stype, LEX_VAL dev, TEXT *dev_name, int sub_index)
{
    LEX_VAL index, status, action_index;
    LEX_VAL i, j;
    TEXT error_message[1000], buffer[1000];

    int opcode;
    LEX_VAL pp_flag, eol_flag = 0;
    int max_pos, max_level;

    index = dev - TM_EXTM_01;

    if(index >= NUM_EXTM_DRIVERS)
	p_error(GENERIC, "instrument ID out of range");

    if(sub_index == -1) // instrument found
        {
        if(status_lib[index] == 0)	// first time, lib not opened yet
            {
            if(extm_open_lib(dev_name, index) == YES)
                status_lib[index] = 1;
            else	// error during opening lib
                status_lib[index] = -1;
            }

        if(status_lib[index] == -1)
            {
            sprintf(error_message, "library not found for this instrument '%s'", dev_name);
            p_error(GENERIC, error_message);
            }

//	check sub-instrument if required in the syntax

        if(extm_new_lib[index].num_sub > 1 || strcmp(extm_new_lib[index].syn_tab_ptrs[0]->sub_name, ""))
            {
            strcpy(buffer, "'");
            for(j=0; j<extm_new_lib[index].num_sub; j++)
                {
                strcat(buffer, extm_new_lib[index].syn_tab_ptrs[j]->sub_name);
                if(j != extm_new_lib[index].num_sub-1)
                    strcat(buffer, "' or '");
                strcpy(found_ids, "");
                if(found_mul_id(extm_new_lib[index].syn_tab_ptrs[j]->sub_name, 1, found_ids, curr_tok_pos))
                    {
                    sub_index = j;
                    break;
                    }
                }
            strcat(buffer, "'");
            if(j == extm_new_lib[index].num_sub)
                {
                if(strcmp(found_ids, ""))
                    sprintf(error_message, "'%s' found where sub-instrument %s expected", found_ids, buffer);
                else
                    sprintf(error_message, "'end of line' found where sub-instrument %s expected", buffer);
                p_error(GENERIC, error_message);
                }
            }
        else
            sub_index = 0;
        }

//	get action index from stype

    action_index = index_from_stype(stype);

    if( action_index == NUM_EXTM_ACTIONS || extm_new_lib[index].syn_tab_ptrs[sub_index]->root_action[action_index] == NULL)
        {
        if(strcmp(extm_new_lib[index].syn_tab_ptrs[sub_index]->sub_name, ""))  // sub-instrument
            sprintf(error_message, "action '%s' not supported by sub-instrument '%s' of instrument '%s'; use instrument name as well if needed",
                action_name[action_index], extm_new_lib[index].syn_tab_ptrs[sub_index]->sub_name, EXTM_LIBS[index]);
        else
            sprintf(error_message, "action '%s' not supported by instrument '%s'",
                action_name[action_index], EXTM_LIBS[index]);
        p_error(GENERIC, error_message);
        }

    flag_1 = 0;
    flag_2 = 0;

/*
//	get the maximum number of clauses in FPs of the statement

    max_clause = 0;
    for(j=0; j<extm_new_lib[index].syn_tab_ptrs[action_index]->num_fp; j++)
    {
	if(extm_new_lib[index].syn_tab_ptrs[action_index]->fp[j]->num_clauses > max_clause)
	    max_clause = extm_new_lib[index].syn_tab_ptrs[action_index]->fp[j]->num_clauses;
    }
*/


    el_flag = (E_LIST *)NULL;
    fp_data = (FP_LIST *)NULL;
    fp_chan[0] = (FP_LIST *)NULL;
    fp_chan[1] = (FP_LIST *)NULL;
    tmp = (E_LIST *)NULL;

    for(j=0; j<MAX_LEVELS; j++)
        num_parsed[j] = 0;
    tree_level = -1;
    clear_found_id();
    num_expected_clause = 0;
    num_pin_chan_found = 0;
    num_clause_found = 0;
    num_read_found = 0;

    no_in_optional = NO;
    strcpy(prev_found_ids, "");

    el_on_site_fp_chan = el_on_site_head = NULL;
    
    extm_longjmp_case = 1;
    status = parse_extm_stmt(extm_new_lib[index].syn_tab_ptrs[sub_index]->root_action[action_index]->root, extm_new_lib[index].max_channel, index); 
    extm_longjmp_case = 0;

//  for some special cases (optional and non clause_string clause at the end of syntax tree)
//  make sure all line is processed

    if(status == YES && get_tok_extm(found_ids))
        {
	status = NO;    // still token in the line although syntax tree is pasrsed successfully
        eol_flag = 1;  // there may be syntax error in previous clauses
        }

    if(status == YES &&
       (strcmp(found_ids, "") == 0 || strcmp(found_ids, "end of line") == 0 || num_expected_clause == 0))
    {
	pp_flag = NO_FLAG;
	opcode = get_opcode(index, sub_index, action_index, &pp_flag);
	if(opcode == 0)
	    p_error(GENERIC, "Error to get opcode, clauses do not match function packets in STMT");

// create read action packet if any

	for(j=0; j<num_read_found; j++)
	{
	    if( read_status_type[j] == 2 || read_status_type[j] == 3)
	    {
		if(read_data_type[j] == ST_STRING )
		    if(read_clause_type[j] == READ_M_TYPE)
			extm_string_read(s,dev,1,NULL,flv[j],read_status_type[j],read_is_array[j]);
		    else
		        extm_string_read(s,dev,0,fp_chan[0]->elist->expr,flv[j],read_status_type[j],read_is_array[j]);
		else if(read_data_type[j] == ST_STRUCT)
                    extm_limit_struct_read(s, dev);  // for limit struct, read_clause_type is type of limit struct
                else
                    if(read_clause_type[j] == READ_M_TYPE)
                        extm_array_read(s, dev, 1, NULL, flv[j], read_data_type[j], read_is_array[j]);
		    else
		        extm_array_read(s, dev, 0, fp_chan[0]->elist->expr, flv[j], read_data_type[j], read_is_array[j]);
	    }
	    else
	    {
		if(read_data_type[j] == ST_STRING )
		    if(read_status_type[j] == 0)	// string 
			tsc_build_and_append_read_ap(s,RD_STRING, flv[j]);
		    else	// string array
		        extm_string_read(s, dev, 0, NULL, flv[j], read_status_type[j], read_is_array[j]);
		else
	            tsc_build_and_append_read_ap(s,RD_SINGLE_VAL, flv[j]);
	    }
	}

// create write action packet if any
        DOUBLE dval;
        memcpy(&dval, &flag_1, sizeof(dval)); // better use memcpy to assign unsigned long long to double
        tsc_fill_and_append_flt_el( &el_flag, ST_DOUBLE, dval );
        memcpy(&dval, &flag_2, sizeof(dval)); // better use memcpy to assign unsigned long long to double
        tsc_fill_and_append_flt_el( &el_flag, ST_DOUBLE, dval );

	for(j=0; j<num_clause_found; j++)
	{
            if(parameter[ordered_index[j]])
                tsc_append_el(&el_flag, parameter[ordered_index[j]]);
	}

        fp_data = tsc_build_fp(opcode,el_flag);

 	if(num_pin_chan_found == 0)
	    fill_ap_vd_wrt ( s, 3, fp_dev, fp_data, fp_end);
	else if(num_pin_chan_found == 1)
	{
	    if(pp_flag == PASS_PIN)
	    {
		if(fp_chan[0]->opcode == EXTM_NEW_PIN)	
		    fp_chan[0]->opcode = EXTM_NEW_PIN_PGID;
		else if(fp_chan[0]->opcode == EXTM_NEW_PIN_LIST_C) 
		    fp_chan[0]->opcode = EXTM_NEW_PIN_LIST_C_PGID;
		else if(fp_chan[0]->opcode == EXTM_NEW_PIN_LIST_V) 
		    fp_chan[0]->opcode = EXTM_NEW_PIN_LIST_V_PGID;
	    }
            // in case pin is an optional clause
            if(el_on_site_head && el_on_site_fp_chan == fp_chan[0]->elist)  // on site
                fp_chan[0]->elist = el_on_site_head;
            fill_ap_vd_wrt ( s, 4, fp_dev, fp_chan[0], fp_data, fp_end);
	}
	else if(num_pin_chan_found == 2)
        {
            if(pp_flag == PASS_PIN)
            {
                if(fp_chan[0]->opcode == EXTM_NEW_PIN)  
		    fp_chan[0]->opcode = EXTM_NEW_PIN_PGID;
                else if(fp_chan[0]->opcode == EXTM_NEW_PIN_LIST_C) 
		    fp_chan[0]->opcode = EXTM_NEW_PIN_LIST_C_PGID;
                else if(fp_chan[0]->opcode == EXTM_NEW_PIN_LIST_V) 
		    fp_chan[0]->opcode = EXTM_NEW_PIN_LIST_V_PGID;
                if(fp_chan[1]->opcode == EXTM_NEW_PIN)  
		    fp_chan[1]->opcode = EXTM_NEW_PIN_PGID;
                else if(fp_chan[1]->opcode == EXTM_NEW_PIN_LIST_C) 
		    fp_chan[1]->opcode = EXTM_NEW_PIN_LIST_C_PGID;
                else if(fp_chan[1]->opcode == EXTM_NEW_PIN_LIST_V) 
		    fp_chan[1]->opcode = EXTM_NEW_PIN_LIST_V_PGID;
	    }
            if(el_on_site_head && el_on_site_fp_chan == fp_chan[0]->elist)  // only for the first pin
                fp_chan[0]->elist = el_on_site_head;
	    fill_ap_vd_wrt ( s, 5, fp_dev, fp_chan[0], fp_chan[1], fp_data, fp_end);
	}
	else
	    p_error(GENERIC, "At most 2 pin/chans allowed in a statement");
    }
    else
    {
	if(num_expected_clause > 0 || eol_flag)
	{
	    strcpy(error_buf, "'");
            max_pos = expected_clause[0].pos;
            max_level = 0;
            for(i=1; i<=num_msg_level; i++)
            {
                if(expected_clause[i].pos >= max_pos)
                {
                    max_pos = expected_clause[i].pos;
                    max_level = i;
                }
            }
            if( !(eol_flag && get_tok_pos_extm() > max_pos) )
            {
                for(i=0; i<=num_msg_level; i++)
                    {
                    if(expected_clause[i].pos < max_pos)
                        continue;
                    strcat(error_buf, expected_clause[i].found_text);
                    strcat(error_buf, "' found where '");
                    for(j=0; j<expected_clause[i].n; j++)
                        {
                        if(strlen(error_buf) < MAX_MSG_LENGTH)
                            {
                            strcat(error_buf, expected_clause[i].expected_text[j]);
                            if(j != expected_clause[i].n-1)
                                strcat(error_buf, "' or '");
                            }
                        else
                            {
                            strcat(error_buf, "...");
                            break;
                            }
                        }
                    if(i != max_level)
                        strcat(error_buf, "' expected, OR '");
                    }
                strcat(error_buf, "' expected");
                p_error_extm_str(error_buf);
            }
	}

        if(strcmp(found_ids, ""))
	{
	    sprintf(error_message, "'%s' found where 'end of line' expected", found_ids);
            p_error(GENERIC, error_message);
	}
	else
	    p_error(GENERIC, "command not supported");
    }
}

