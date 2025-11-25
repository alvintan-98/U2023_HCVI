#ifndef EXTM_SYNTAX_PARSER_H
#define EXTM_SYNTAX_PARSER_H

#include "include/symbol_defs.h"


#define MAX_FP_IN_A_STMT 100
#define MAX_GLOBAL_CLAUSE 1000
#define GLOBAL_CLAUSE_START 10000

// #define NO 0  // already defined in mtplib/mtp_boolean.h
// #define YES 1

#define K_EOF           1
#define K_FILE_ERR      -1
#define K_OK            0

#define IS_PIN 0
#define NORMAL 1

typedef struct {
//    char action_name[MAX_NAME_STRING];
    int total_nodes;
    int total_clauses;
    int num_non_pin_clauses;
//    int num_fp;
//    FP **fp_pp;
} ROOT;

typedef struct {
    char name[MAX_NAME_STRING];
    char str[MAX_NAME_STRING];
} STATUS_CODE;

typedef struct {
    int line1;
    int line2;
} LINE_TP;

/* following keywords cannot be used as clause name */

#define NUM_CPLUS_KEYWORD 52

char *cplus_keyword[NUM_CPLUS_KEYWORD] =
{
    "bool",
    "break",
    "case",
    "catch",
    "char",
    "class",
    "const",
    "continue",
    "default",
    "delete",
    "do",
    "double",
    "else",
    "enum",
    "false",
    "float",
    "for",
    "friend",
    "goto",
    "if",
    "inline",
    "int",
    "long",
    "mutable",
    "new",
    "operator",
    "private",
    "protected",
    "public",
    "register",
    "return",
    "short",
    "signed",
    "sizeof",
    "static",
    "struct",
    "switch",
    "template",
    "this",
    "throw",
    "true",
    "try",
    "typedef",
    "typeid",
    "typename",
    "union",
    "unsigned",
    "using",
    "virtual",
    "void",
    "volatile",
    "while"
};

/* following keywords cannot be used as clause string */

#define NUM_STMT_KEYWORD 1

char *stmt_keyword [ NUM_STMT_KEYWORD ] =
{
    "on site"
};

/* following macroes are used to print debug information */

#define PRINT_SCALAR_S() \
fprintf(wfc, "#ifdef EXTM_DEBUG\n");\
if(clause->data_type[k] == ST_FLOAT || clause->data_type[k] == ST_DOUBLE) \
    fprintf(wfc, "printf(\"fp_%s.%s = %s\\n\",fp_%s.%s);\n",act_inst_fp,tmp_clause_name,WF,act_inst_fp,tmp_clause_name); \
else if(clause->data_type[k] == ST_STRING) \
    fprintf(wfc, "printf(\"fp_%s.%s = %s\\n\",fp_%s.%s);\n",act_inst_fp,tmp_clause_name,WS,act_inst_fp,tmp_clause_name); \
else if(clause->data_type[k] == ST_SET || clause->data_type[k] == ST_LIST) \
{ \
    fprintf(wfc, "for(i=0; i<fp_%s.%s_len; i++)\n",act_inst_fp,tmp_clause_name); \
    fprintf(wfc, "\tprintf(\"fp_%s.%s[%s] = %s\\n\",i,fp_%s.%s[i]);\n",act_inst_fp,tmp_clause_name,WI,WI,act_inst_fp,tmp_clause_name); \
} \
else \
    fprintf(wfc, "printf(\"fp_%s.%s = %s\\n\",fp_%s.%s);\n",act_inst_fp,tmp_clause_name,WI,act_inst_fp,tmp_clause_name); \
fprintf(wfc, "#endif\n");

#define PRINT_SCALAR_S_SQA() \
fprintf(wfc, "#ifdef SQA_TEST\n");\
if(clause->data_type[k] == ST_FLOAT || clause->data_type[k] == ST_DOUBLE) \
    fprintf(wfc, "fprintf(sqa_output, \"fp_%s.%s = %s\\n\",fp_%s.%s);\n",act_inst_fp,tmp_clause_name,WF,act_inst_fp,tmp_clause_name); \
else if(clause->data_type[k] == ST_STRING) \
    fprintf(wfc, "fprintf(sqa_output, \"fp_%s.%s = %s\\n\",fp_%s.%s);\n",act_inst_fp,tmp_clause_name,WS,act_inst_fp,tmp_clause_name); \
else if(clause->data_type[k] == ST_SET || clause->data_type[k] == ST_LIST) \
{ \
    fprintf(wfc, "for(i=0; i<fp_%s.%s_len; i++)\n",act_inst_fp,tmp_clause_name); \
    fprintf(wfc, "fprintf(sqa_output, \"fp_%s.%s[%s] = %s\\n\",i,fp_%s.%s[i]);\n",act_inst_fp,tmp_clause_name,WI,WI,act_inst_fp,tmp_clause_name); \
} \
else \
    fprintf(wfc, "fprintf(sqa_output, \"fp_%s.%s = %s\\n\",fp_%s.%s);\n",act_inst_fp,tmp_clause_name,WI,act_inst_fp,tmp_clause_name); \
fprintf(wfc, "#endif\n");

#define PRINT_SCALAR_M() \
fprintf(wfc, "#ifdef EXTM_DEBUG\n"); \
if(clause->data_type[k] == ST_FLOAT || clause->data_type[k] == ST_DOUBLE) \
    fprintf(wfc, "printf(\"fp_%s_m[%s].%s = %s\\n\",count_chan-1,fp_%s_m[count_chan-1].%s);\n", \
        act_inst_fp,WI,tmp_clause_name,WF,act_inst_fp,tmp_clause_name); \
else if(clause->data_type[k] == ST_STRING) \
    fprintf(wfc, "printf(\"fp_%s_m[%s].%s = %s\\n\",count_chan-1,fp_%s_m[count_chan-1].%s);\n", \
	act_inst_fp,WI,tmp_clause_name,WS,act_inst_fp,tmp_clause_name); \
else \
    fprintf(wfc, "printf(\"fp_%s_m[%s].%s = %s\\n\",count_chan-1,fp_%s_m[count_chan-1].%s);\n", \
        act_inst_fp,WI,tmp_clause_name,WI,act_inst_fp,tmp_clause_name); \
fprintf(wfc, "#endif\n");

#define PRINT_SCALAR_M_SQA() \
fprintf(wfc, "#ifdef SQA_TEST\n"); \
if(clause->data_type[k] == ST_FLOAT || clause->data_type[k] == ST_DOUBLE) \
    fprintf(wfc, "fprintf(sqa_output, \"fp_%s_m[%s].%s = %s\\n\",count_chan-1,fp_%s_m[count_chan-1].%s);\n", \
        act_inst_fp,WI,tmp_clause_name,WF,act_inst_fp,tmp_clause_name); \
else if(clause->data_type[k] == ST_STRING) \
    fprintf(wfc, "fprintf(sqa_output, \"fp_%s_m[%s].%s = %s\\n\",count_chan-1,fp_%s_m[count_chan-1].%s);\n", \
	act_inst_fp,WI,tmp_clause_name,WS,act_inst_fp,tmp_clause_name); \
else \
    fprintf(wfc, "fprintf(sqa_output, \"fp_%s_m[%s].%s = %s\\n\",count_chan-1,fp_%s_m[count_chan-1].%s);\n", \
        act_inst_fp,WI,tmp_clause_name,WI,act_inst_fp,tmp_clause_name); \
fprintf(wfc, "#endif\n");

#define PRINT_SCALAR_M_0() \
fprintf(wfc, "#ifdef EXTM_DEBUG\n"); \
if(clause->data_type[k] == ST_FLOAT || clause->data_type[k] == ST_DOUBLE) \
    fprintf(wfc, "printf(\"fp_%s_m[0].%s = %s\\n\",fp_%s_m[0].%s);\n", \
	act_inst_fp,tmp_clause_name,WF,act_inst_fp,tmp_clause_name); \
else if(clause->data_type[k] == ST_STRING) \
    fprintf(wfc, "printf(\"fp_%s_m[0].%s = %s\\n\",fp_%s_m[0].%s);\n", \
	act_inst_fp,tmp_clause_name,WS,act_inst_fp,tmp_clause_name); \
else if(clause->data_type[k] == ST_SET || clause->data_type[k] == ST_LIST) \
{ \
    fprintf(wfc, "for(i=0; i<fp_%s_m[0].%s_len; i++)\n",act_inst_fp,tmp_clause_name); \
    fprintf(wfc, "\tprintf(\"fp_%s_m[0].%s[%s] = %s\\n\",i,fp_%s_m[0].%s[i]);\n",act_inst_fp,tmp_clause_name,WI,WI,act_inst_fp,tmp_clause_name); \
} \
else \
    fprintf(wfc, "printf(\"fp_%s_m[0].%s = %s\\n\",fp_%s_m[0].%s);\n", \
	act_inst_fp,tmp_clause_name,WI,act_inst_fp,tmp_clause_name); \
fprintf(wfc, "#endif\n");


#define PRINT_SCALAR_M_0_SQA() \
fprintf(wfc, "#ifdef SQA_TEST\n"); \
if(clause->data_type[k] == ST_FLOAT || clause->data_type[k] == ST_DOUBLE) \
    fprintf(wfc, "fprintf(sqa_output, \"fp_%s_m[0].%s = %s\\n\",fp_%s_m[0].%s);\n", \
	act_inst_fp,tmp_clause_name,WF,act_inst_fp,tmp_clause_name); \
else if(clause->data_type[k] == ST_STRING) \
    fprintf(wfc, "fprintf(sqa_output, \"fp_%s_m[0].%s = %s\\n\",fp_%s_m[0].%s);\n", \
	act_inst_fp,tmp_clause_name,WS,act_inst_fp,tmp_clause_name); \
else if(clause->data_type[k] == ST_SET || clause->data_type[k] == ST_LIST) \
{ \
    fprintf(wfc, "for(i=0; i<fp_%s_m[0].%s_len; i++)\n",act_inst_fp,tmp_clause_name); \
    fprintf(wfc, "\tfprintf(sqa_output, \"fp_%s_m[0].%s[%s] = %s\\n\",i,fp_%s_m[0].%s[i]);\n",act_inst_fp,tmp_clause_name,WI,WI,act_inst_fp,tmp_clause_name); \
} \
else \
    fprintf(wfc, "fprintf(sqa_output, \"fp_%s_m[0].%s = %s\\n\",fp_%s_m[0].%s);\n", \
	act_inst_fp,tmp_clause_name,WI,act_inst_fp,tmp_clause_name); \
fprintf(wfc, "#endif\n");



#define PRINT_ARRAY_S() \
fprintf(wfc, "#ifdef EXTM_DEBUG\n"); \
fprintf(wfc, "for(j=0; j<fp_%s.%s_len; j++)\n", act_inst_fp,tmp_clause_name); \
fprintf(wfc, "{\n"); \
if(clause->data_type[k] == ST_FLOAT || clause->data_type[k] == ST_DOUBLE) \
    fprintf(wfc, "\tprintf(\"fp_%s.%s[%s] = %s\\n\",j,fp_%s.%s[j]);\n",  \
	act_inst_fp,tmp_clause_name,WI,WF,act_inst_fp,tmp_clause_name); \
else if(clause->data_type[k] == ST_STRING) \
    fprintf(wfc, "\tprintf(\"fp_%s.%s[%s] = %s\\n\",j,fp_%s.%s[j]);\n",  \
	act_inst_fp,tmp_clause_name,WI,WS,act_inst_fp,tmp_clause_name); \
else \
    fprintf(wfc, "\tprintf(\"fp_%s.%s[%s] = %s\\n\",j,fp_%s.%s[j]);\n",  \
    	act_inst_fp,tmp_clause_name,WI,WI,act_inst_fp,tmp_clause_name); \
fprintf(wfc, "}\n"); \
fprintf(wfc, "#endif\n");

#define PRINT_ARRAY_S_SQA() \
fprintf(wfc, "#ifdef SQA_TEST\n"); \
fprintf(wfc, "for(j=0; j<fp_%s.%s_len; j++)\n", act_inst_fp,tmp_clause_name); \
fprintf(wfc, "{\n"); \
if(clause->data_type[k] == ST_FLOAT || clause->data_type[k] == ST_DOUBLE) \
    fprintf(wfc, "\tfprintf(sqa_output, \"fp_%s.%s[%s] = %s\\n\",j,fp_%s.%s[j]);\n",  \
	act_inst_fp,tmp_clause_name,WI,WF,act_inst_fp,tmp_clause_name); \
else if(clause->data_type[k] == ST_STRING) \
    fprintf(wfc, "\tfprintf(sqa_output, \"fp_%s.%s[%s] = %s\\n\",j,fp_%s.%s[j]);\n",  \
	act_inst_fp,tmp_clause_name,WI,WS,act_inst_fp,tmp_clause_name); \
else \
    fprintf(wfc, "\tfprintf(sqa_output, \"fp_%s.%s[%s] = %s\\n\",j,fp_%s.%s[j]);\n",  \
    	act_inst_fp,tmp_clause_name,WI,WI,act_inst_fp,tmp_clause_name); \
fprintf(wfc, "}\n"); \
fprintf(wfc, "#endif\n");

#define PRINT_ARRAY_PIN_CHAN(_INDEX) \
fprintf(wfc, "#ifdef EXTM_DEBUG\n"); \
fprintf(wfc, "printf(\"fp_%s%s.%s_len_per_site = %s\\n\",fp_%s%s.%s_len_per_site);\n",  \
    act_inst_fp,_INDEX,tmp_clause_name,WI,act_inst_fp,_INDEX,tmp_clause_name); \
fprintf(wfc, "for(j=0; j<fp_%s%s.%s_len; j++)\n", act_inst_fp,_INDEX,tmp_clause_name); \
    fprintf(wfc, "\tprintf(\"fp_%s%s.%s[%s] = %s\\n\",j,fp_%s%s.%s[j]);\n",  \
        act_inst_fp,_INDEX,tmp_clause_name,WI,WI,act_inst_fp,_INDEX,tmp_clause_name); \
fprintf(wfc, "#endif\n");

#define PRINT_ARRAY_PIN_CHAN_SQA(_INDEX) \
fprintf(wfc, "#ifdef SQA_TEST\n"); \
fprintf(wfc, "fprintf(sqa_output, \"fp_%s%s.%s_len_per_site = %s\\n\",fp_%s%s.%s_len_per_site);\n", \
    act_inst_fp,_INDEX,tmp_clause_name,WI,act_inst_fp,_INDEX,tmp_clause_name); \
fprintf(wfc, "for(j=0; j<fp_%s%s.%s_len; j++)\n", act_inst_fp,_INDEX,tmp_clause_name); \
    fprintf(wfc, "\tfprintf(sqa_output, \"fp_%s%s.%s[%s] = %s\\n\",j,fp_%s%s.%s[j]);\n",  \
        act_inst_fp,_INDEX,tmp_clause_name,WI,WI,act_inst_fp,_INDEX,tmp_clause_name); \
fprintf(wfc, "#endif\n");

#define PRINT_ARRAY_M() \
fprintf(wfc, "#ifdef EXTM_DEBUG\n"); \
fprintf(wfc, "for(j=0; j<num_elem_right; j++)\n"); \
fprintf(wfc, "{\n"); \
if(clause->data_type[k] == ST_FLOAT || clause->data_type[k] == ST_DOUBLE) \
    fprintf(wfc, "\tprintf(\"fp_%s_m[%s].%s[%s] = %s\\n\",count_chan-1,j,fp_%s_m[count_chan-1].%s[j]);\n", \
	act_inst_fp,WI,tmp_clause_name,WI,WF,act_inst_fp,tmp_clause_name); \
else if(clause->data_type[k] == ST_STRING) \
    fprintf(wfc, "\tprintf(\"fp_%s_m[%s].%s[%s] = %s\\n\",count_chan-1,j,fp_%s_m[count_chan-1].%s[j]);\n", \
 	act_inst_fp,WI,tmp_clause_name,WI,WS,act_inst_fp,tmp_clause_name); \
else \
    fprintf(wfc, "\tprintf(\"fp_%s_m[%s].%s[%s] = %s\\n\",count_chan-1,j,fp_%s_m[count_chan-1].%s[j]);\n", \
	act_inst_fp,WI,tmp_clause_name,WI,WI,act_inst_fp,tmp_clause_name); \
fprintf(wfc, "}\n"); \
fprintf(wfc, "#endif\n");

#define PRINT_ARRAY_M_SQA() \
fprintf(wfc, "#ifdef SQA_TEST\n"); \
fprintf(wfc, "for(j=0; j<num_elem_right; j++)\n"); \
fprintf(wfc, "{\n"); \
if(clause->data_type[k] == ST_FLOAT || clause->data_type[k] == ST_DOUBLE) \
    fprintf(wfc, "\tfprintf(sqa_output, \"fp_%s_m[%s].%s[%s] = %s\\n\",count_chan-1,j,fp_%s_m[count_chan-1].%s[j]);\n", \
	act_inst_fp,WI,tmp_clause_name,WI,WF,act_inst_fp,tmp_clause_name); \
else if(clause->data_type[k] == ST_STRING) \
    fprintf(wfc, "\tfprintf(sqa_output, \"fp_%s_m[%s].%s[%s] = %s\\n\",count_chan-1,j,fp_%s_m[count_chan-1].%s[j]);\n", \
 	act_inst_fp,WI,tmp_clause_name,WI,WS,act_inst_fp,tmp_clause_name); \
else \
    fprintf(wfc, "\tfprintf(sqa_output, \"fp_%s_m[%s].%s[%s] = %s\\n\",count_chan-1,j,fp_%s_m[count_chan-1].%s[j]);\n", \
	act_inst_fp,WI,tmp_clause_name,WI,WI,act_inst_fp,tmp_clause_name); \
fprintf(wfc, "}\n"); \
fprintf(wfc, "#endif\n");


#define PRINT_ARRAY_M_0() \
fprintf(wfc, "#ifdef EXTM_DEBUG\n"); \
fprintf(wfc, "for(j=0; j<fp_%s_m[0].%s_len; j++)\n",act_inst_fp,tmp_clause_name); \
fprintf(wfc, "{\n"); \
if(clause->data_type[k] == ST_FLOAT || clause->data_type[k] == ST_DOUBLE) \
    fprintf(wfc, "\tprintf(\"fp_%s_m[0].%s[%s] = %s\\n\",j,fp_%s_m[0].%s[j]);\n", \
	act_inst_fp,tmp_clause_name,WI,WF,act_inst_fp,tmp_clause_name); \
else if(clause->data_type[k] == ST_STRING) \
    fprintf(wfc, "\tprintf(\"fp_%s_m[0].%s[%s] = %s\\n\",j,fp_%s_m[0].%s[j]);\n", \
 	act_inst_fp,tmp_clause_name,WI,WS,act_inst_fp,tmp_clause_name); \
else \
    fprintf(wfc, "\tprintf(\"fp_%s_m[0].%s[%s] = %s\\n\",j,fp_%s_m[0].%s[j]);\n", \
	act_inst_fp,tmp_clause_name,WI,WI,act_inst_fp,tmp_clause_name); \
fprintf(wfc, "}\n"); \
fprintf(wfc, "#endif\n");

#define PRINT_ARRAY_M_0_SQA() \
fprintf(wfc, "#ifdef SQA_TEST\n"); \
fprintf(wfc, "for(j=0; j<fp_%s_m[0].%s_len; j++)\n",act_inst_fp,tmp_clause_name); \
fprintf(wfc, "{\n"); \
if(clause->data_type[k] == ST_FLOAT || clause->data_type[k] == ST_DOUBLE) \
    fprintf(wfc, "\tfprintf(sqa_output, \"fp_%s_m[0].%s[%s] = %s\\n\",j,fp_%s_m[0].%s[j]);\n", \
	act_inst_fp,tmp_clause_name,WI,WF,act_inst_fp,tmp_clause_name); \
else if(clause->data_type[k] == ST_STRING) \
    fprintf(wfc, "\tfprintf(sqa_output, \"fp_%s_m[0].%s[%s] = %s\\n\",j,fp_%s_m[0].%s[j]);\n", \
 	act_inst_fp,tmp_clause_name,WI,WS,act_inst_fp,tmp_clause_name); \
else \
    fprintf(wfc, "\tfprintf(sqa_output, \"fp_%s_m[0].%s[%s] = %s\\n\",j,fp_%s_m[0].%s[j]);\n", \
	act_inst_fp,tmp_clause_name,WI,WI,act_inst_fp,tmp_clause_name); \
fprintf(wfc, "}\n"); \
fprintf(wfc, "#endif\n");



#define PRINT_TYP_SITE() \
fprintf(wfc, "#ifdef EXTM_DEBUG\n"); \
fprintf(wfc, "printf(\"typ=%s,num_site=%s,len=%s,num_elem_right=%s,num_pins=%s\\n\",typ,num_site,len,num_elem_right,num_pins);\n", \
    WI,WI,WL,WL,WI); \
fprintf(wfc, "#endif\n");

#define PRINT_TYP_SITE_SQA() \
fprintf(wfc, "#ifdef SQA_TEST\n"); \
fprintf(wfc, "fprintf(sqa_output, \"typ=%s,num_site=%s,len=%s,num_elem_right=%s,num_pins=%s\\n\", \
    typ,num_site,len,num_elem_right,num_pins);\n",WI,WI,WL,WL,WI); \
fprintf(wfc, "#endif\n");


#define PRINT_ENUM() \
if(clause->clause_data_type == ENUM_TYPE) \
{ \
    for(enum_i=0; enum_i<num_enum_found; enum_i++) \
    { \
 	if(strcmp(enum_var[enum_i]->enum_name,clause->enum_string) == 0) \
	    break; \
    } \
    enum_index = enum_i; \
    fprintf(wfc, "%sif(fb.w[0] != ",tab); \
    for(enum_i=0; enum_i<enum_var[enum_index]->num_element; enum_i++) \
    { \
	fprintf(wfc, "%s", enum_var[enum_index]->enum_element[enum_i]->name); \
	if(enum_i < enum_var[enum_index]->num_element-1) \
	{ \
	    if( (enum_i > 0) && (enum_i % 2) == 0 ) \
		fprintf(wfc, "\n%s\t", tab); \
	    fprintf(wfc, " && fb.w[0] != "); \
	} \
	else \
	    fprintf(wfc, ")\n"); \
    } \
    fprintf(wfc, "%s\treturn %s_ENUM_STS;\n",tab,char_tmp); \
}

#define LIMIT_STRUCT_TYPE (ST_BOOLEAN_TEST | ST_INTEGER_TEST | ST_FLOAT_TEST)

#endif
