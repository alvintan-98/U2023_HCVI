#include <stdlib.h>


/* ******************************************************************
   File: generate_code.c

   Purpose: To generate the code to make wrappers and handlers for
	    TPA Remote Processor Communications.

   History:
	3-19-90 .MED.	Change tr_send_array_size (and read) to tr_send_block_size to
			better document usage of type.
	3-22-90 .MED.	Fixed handling of arrays to allow multiple arrays.
	2-24-93   vas   Revised for Delta Series
	3-12-93   vas   Modified MM wrapper code generation to use enum ev_tpa_num
	 4-5-93   vas   Added custom merge code capability
	5-28-93   vas   Improved multiple TPA return data code
	                Removed code insert hack from "rtts_stubs.h" and added calling of
                          external routines
	 6-9-93   vas   Corrected external function prototype declarations in "tpa_rtts.h"
	3-20-94   vas   Corrected async wrapper error when TPA number is used with single TPA
	6-21-96   vas   Converted to C++ code
	7-29-97   MWS   Removed M_TPA code.
	1-18-00   vas   Separated INT_ARRAY and FLOAT_ARRAY code generation to fix compiler warnings
	                  about unused local variables.

   ****************************************************************** */

#include <stdio.h>
#include <string.h>
#include <malloc.h>
#include <ctype.h>
#include <primitives.h>
#include <rpc_compiler.h>

char ext_func_buf[8192];               /* buffer for function prototypes */
char *ext_func_ptr;
char *existing_structs[200];		/* array of pointers to strings identifying existing structs */
#define SEND_OR_RECEIVE 1025
extern char program_name[];


typedef enum {
  NO_ERROR,
  ARRAY_STRUCT,
  MULTI_STRUCT,
  NO_TPA_NUMBER,
  MIXED_MERGE,
  MERGE_STRUCT,
  INVALID_MERGE
} error_types;

typedef enum {
  MERGE_NOT,
  MERGE,
  RETURN_DATA,
  MERGE_ERROR
} merge_control;

  

/* *********************************************************************************** */

void insert_border(FILE *x_file)
{
  fprintf(x_file,"/* ----------------------------------------------------------------------------- */\n\n");
}

/* *********************************************************************************** */

EXTERN_FUNCTION( rpc_data_merge_types get_merge_type , (char *identifier));

rpc_data_merge_types get_merge_type (char *identifier)
{
  if (strcmp (identifier, "NO_MERGE") == 0) return (NO_MERGE);
  if (strcmp (identifier, "RETURN_ALL") == 0) return (RETURN_ALL);
  if (strcmp (identifier, "EXTERNAL") == 0) return (EXTERNAL);
  if (strcmp (identifier, "MERGE_OR") == 0) return (MERGE_OR);
  if (strcmp (identifier, "MERGE_AND") == 0) return (MERGE_AND);
  if (strcmp (identifier, "MERGE_COMPARE") == 0) return (MERGE_COMPARE);
  if (strcmp (identifier, "MERGE_ADD") == 0) return (MERGE_ADD);
  return (NO_MERGE);
}

#if defined (STAND_ALONE)
void tr_cleanup() {}
#endif // defined (STAND_ALONE)

/* *********************************************************************************** */

merge_control check_for_merge (rpc_compiler_struct *params)
{
  merge_control return_value;

  /* set merge control flag and check for merge parameter errors */
  if ((params->ret_data_merge == NO_MERGE) && (params->ret_param_merge == NO_MERGE))
      return_value = MERGE_NOT;
  else
    if ((params->ret_data_merge == EXTERNAL) && (params->ret_param_merge == EXTERNAL))
      return_value = MERGE_NOT;
    else
      if ((params->ret_data_merge == RETURN_ALL) && (params->ret_param_merge == RETURN_ALL))
        return_value = RETURN_DATA;
      else
            /* possible merge of some sort */
        if (((params->ret_data_merge == EXTERNAL) && (params->ret_param_merge != EXTERNAL)) ||
            ((params->ret_data_merge != EXTERNAL) && (params->ret_param_merge == EXTERNAL)))
          return_value = MERGE_ERROR;
        else
          if (((params->ret_data_merge == RETURN_ALL) && (params->ret_param_merge != RETURN_ALL)) ||
              ((params->ret_data_merge != RETURN_ALL) && (params->ret_param_merge == RETURN_ALL)))
            return_value = MERGE_ERROR;
          else
            return_value = MERGE;

  return (return_value);
}

/* *********************************************************************************** */

char *get_return_type(char *buff, rpc_data_types data_type)
{
  switch(data_type)
    {
      case VOID:      strcpy(buff,"void ");
                      return(buff);
      case VOID_PTR:  strcpy(buff,"void *");
                      return(buff);
      case INTEGER:   strcpy(buff,"int32 ");
                      return(buff);
      case INT_PTR:   strcpy(buff,"int32 *");
                      return(buff);
      case FLOATING:  strcpy(buff,"tr_float_t ");
                      return(buff);
      case FLOAT_PTR: strcpy(buff,"tr_float_t *");
                      return(buff);
      case INT_ARRAY: strcpy(buff,"tr_int_array ");
                      return(buff);
      case FLOAT_ARRAY: strcpy(buff,"tr_float_array ");
                        return(buff);
      case S_ARRAY_SIZE: strcpy(buff,"tr_send_block_size ");
                       return(buff);
      case R_ARRAY_SIZE: strcpy(buff,"tr_read_block_size ");
                       return(buff);
      case TPA_NUMBER: strcpy(buff,"tr_tpa_number ");
                       return(buff);
      default:        strcpy(buff,"void ");
                      return(buff);
    }
}

/* *********************************************************************************** */

char *get_ptr_variable(char *buff, rpc_data_types data_type)
{
  char *local_buff;
  
  local_buff = get_return_type(buff,data_type);		/* get normal string value */
  switch(data_type)
    {
      case INT_PTR:
      case FLOAT_PTR:
      case VOID_PTR: *(local_buff + strlen(local_buff) - 1) = '\0';	/* remove "*" from string */ 
                     break;
      default:       break;
    }
  return(local_buff);					/* return pointer to string */
}

/* *********************************************************************************** */

int get_statement_id(char *statement)
{
  int temp = name_to_statement_id(statement);

  if (temp == 0)						/* statement not found */
    fprintf(stderr,"Statement ID for %s not found! Defaulting to FIRST_REG.\n", EV_NS(statement));
  return(temp);
}

/* *********************************************************************************** */

int pointer_type(rpc_data_types data_type)
{
  switch(data_type)
    {
      case INT_PTR:
/*
      case VOID_PTR:
*/
      case FLOAT_PTR: return(1); 	/* is a pointer */
      default:        return(0);	/* is not a pointer */
    }
}

/* *********************************************************************************** */

int array_type(rpc_compiler_struct *params, int index, rpc_data_types data_type)
{
  if ((params->param[index]->data_type == FLOAT_ARRAY) || (params->param[index]->data_type == INT_ARRAY))
    {
      if (params->param[index+1]->data_type == data_type)	/* if it matches array type */
        return(1);
      else
        return(0);
    }
  else
    return(0);
}

/* *********************************************************************************** */

int which_array_type(rpc_compiler_struct *params, int index, rpc_data_types data_type)
{
  if (params->param[index]->data_type == data_type)	/* if it matches array type */
    return(1);
  else
    return(0);
}

/* *********************************************************************************** */

int either_array_type(rpc_compiler_struct *params, int index)
{
  if ((array_type(params,index,S_ARRAY_SIZE)) || (array_type(params,index,R_ARRAY_SIZE)))
    return(1);
  else
    return(0);
}

/* ***************************************************************************** */

int structure_ptr(rpc_compiler_struct *params, int index, int token)
{
  if (params->param[index]->data_type != VOID_PTR)
    return(0);
  if (token == SEND_OR_RECEIVE)
    if ((params->param[index+1]->data_type == S_ARRAY_SIZE) || (params->param[index+1]->data_type == R_ARRAY_SIZE)) 
      return(1);
  if (params->param[index+1]->data_type == token)
      return(1);
  return(0);
}

/* *********************************************************************************** */

int check_for_return_parameters(rpc_compiler_struct *params)
{
  int ii;

  for (ii = 0; ii < params->number_of_params; ii++) {
    if (params->param[ii]->data_type == VOID_PTR)
      return(structure_ptr(params,ii,R_ARRAY_SIZE));

    if (pointer_type(params->param[ii]->data_type) || array_type(params,ii,R_ARRAY_SIZE)) 		/* if it's a pointer */
      return(1);			/* must be sync */
  }
  return(0);				/* no return parameters */
}

/* *********************************************************************************** */

int check_for_synchronous(rpc_compiler_struct *params)
{
  if (params->return_type != VOID)	/* if not void then must be sync */
    return(1);

  return(check_for_return_parameters(params));
}

/* *********************************************************************************** */

void process_array_size(rpc_compiler_struct *params, FILE *x_file, rpc_data_types key)
{
  int ii;

  for (ii = 0; ii < params->number_of_params; ii++)		/* for each parameter */
    if (params->param[ii]->data_type == key)			/* if array size variable */
      {
        if (params->param[ii-1]->data_type == VOID_PTR)		/* structure pointer */
          {
            if (key == R_ARRAY_SIZE)
              fprintf(x_file," + ptr->%s", EV_NS(params->param[ii]->name));
            else
              fprintf(x_file," + %s", EV_NS(params->param[ii]->name));
          }
        else
          {
            fprintf(x_file," + (sizeof(");
            if (params->param[ii-1]->data_type == FLOAT_ARRAY)	/* if array of floats */
              fprintf(x_file,"tr_float_t");
            else
              fprintf(x_file,"int32");				/* array of integers */
            if (key == R_ARRAY_SIZE)
              fprintf(x_file,") * ptr->%s)", EV_NS(params->param[ii]->name));
            else
              fprintf(x_file,") * %s)", EV_NS(params->param[ii]->name));
          }
      }
}

/* *********************************************************************************** */

int no_struct_exists(char *struct_name)
{
  int ii = 0;

  while (existing_structs[ii] != NULL)
    {
      if (strcmp(struct_name,existing_structs[ii]) == 0)	/* struct exists */
        return(0);
      ii++;
    }
  existing_structs[ii] = (char *)malloc(strlen(struct_name)+1);	/* allocate memory */
  strcpy(existing_structs[ii],struct_name);			/* copy name into saved array */
  return(1);
}

/* *********************************************************************************** */

int find_arrays(rpc_compiler_struct *params, int token)
{
  int result = 0;
  int ii;

  for (ii = 0; ii < params->number_of_params; ii++)
     if ((array_type(params,ii,(rpc_data_types)token)) || (structure_ptr(params,ii,token)))
       result++;
  return(result);
}

/* ***************************************************************************** */

void error(rpc_compiler_struct *params, error_types e_type)
{
  char char_buff[80];
  int ii;

  if (e_type == NO_ERROR)
    return;
  fprintf(stderr,"%s%s(", EV_NS(get_return_type(char_buff,params->return_type)),EV_NS(params->name));
  for (ii = 0; ii < params->number_of_params; ii++)
    {
      fprintf(stderr," %s%s", EV_NS(get_return_type(char_buff,params->param[ii]->data_type)),EV_NS(params->param[ii]->name));
      if (ii < (params->number_of_params - 1))	/* if not last parameter */
        fprintf(stderr,",");
    }
  fprintf(stderr,")\n\n");
  switch(e_type) {
    case ARRAY_STRUCT:
      fprintf(stderr," ** ERROR! ** Structure pointer used with arrays. Cannot process this code.\n");
      break;
    case MULTI_STRUCT:
      fprintf(stderr," ** ERROR! ** Multiple structure pointers used. Cannot process this code.\n");
      break;
    case NO_TPA_NUMBER:
      fprintf(stderr," ** ERROR! ** No tpa_number parameter on synchronous call. Cannot process this code.\n");
      break;
    case MIXED_MERGE:
      fprintf(stderr," ** ERROR! ** Mixed merge conditions. Cannot process this code.\n");
      break;
    case MERGE_STRUCT:
      fprintf(stderr," ** ERROR! ** Merge of received structures is illegal. Cannot process this code.\n");
      break;
    case INVALID_MERGE:
      fprintf(stderr," ** ERROR! ** Merge operation is illegal for this parameter. Cannot process this code.\n");
      break;
    case NO_ERROR:
    default:
      fprintf(stderr," ** ERROR! ** Cannot process this code for unknown reason.\n");
      break;
  }

  fprintf(stderr," exiting program!\n");
  exit(0);
}


/* ***************************************************************************** */


int create_handler(rpc_compiler_struct *params, FILE *h_file)
{
  int ii,zz,synchronous;
  char char_buff[80];
  char *buff = char_buff;

  insert_border(h_file);				/* put in a boundary */
  synchronous = check_for_synchronous(params);		/* find out if it's synchronous or not */

		/* do routine declaration */

  fprintf(h_file,"#if defined(__STDC__)\n");
  if (synchronous) {						/* synchronous routine */
     fprintf(h_file,"int32 %s(void *parameter_ptr, fifo_ptr tpa_to_tc_fifo)\n", EV_NS(params->handler_name));
  }   
  else  {
     fprintf(h_file,"int32 %s(void *parameter_ptr, fifo_ptr)\n", EV_NS(params->handler_name));        
  }   
  fprintf(h_file,"#else\nint32 %s(parameter_ptr, tpa_to_tc_fifo)\n", EV_NS(params->handler_name));
  fprintf(h_file,"char *parameter_ptr;\nfifo_ptr tpa_to_tc_fifo;\n#endif\n{\n");

		/* typecast parameters and declare variables */

  fprintf(h_file,"  struct %s *ptr = (struct %s *)parameter_ptr;\n", EV_NS(params->send_struct_name),EV_NS(params->send_struct_name));
  if (synchronous)						/* synchronous routine */
    {
      fprintf(h_file,"  struct packet_t *packet_ptr;\n");
      fprintf(h_file,"  struct %s *return_ptr;\n", EV_NS(params->receive_struct_name));
      fprintf(h_file,"  int32 trans_num;\n");
      for (ii = 0; ii < params->number_of_params; ii++)		/* for each parameter */
        if ((pointer_type(params->param[ii]->data_type)) || (array_type(params,ii,R_ARRAY_SIZE)))	/* if it's a pointer */
          {
            buff = get_return_type(buff,params->param[ii]->data_type);	/* get name description of type */
            fprintf(h_file,"  %s%s;\n", EV_NS(buff),EV_NS(params->param[ii]->name));	/* define local pointer */
          }
      fprintf(h_file,"\n");
		/* allocate return packet */

      fprintf(h_file,"  packet_ptr = tr_allocate_packet(tpa_to_tc_fifo,(statement_id)%d,sizeof(struct %s)", 
              get_statement_id(params->name),EV_NS(params->receive_struct_name));
      process_array_size(params,h_file,R_ARRAY_SIZE);		/* get array size additions */
      fprintf(h_file," ,&trans_num,NULL);\n");
      fprintf(h_file,"  return_ptr = (struct %s *)packet_ptr->parameter_area;\n", EV_NS(params->receive_struct_name));

		/* link local pointers to return area */

      for (ii = 0; ii < params->number_of_params; ii++)		/* for each parameter */
        if (pointer_type(params->param[ii]->data_type))		/* if it's a pointer */
          fprintf(h_file,"  if (ptr->%s == NULL) %s = NULL; else %s = &return_ptr->%s;\n", 
                  EV_NS(params->param[ii]->name),EV_NS(params->param[ii]->name),EV_NS(params->param[ii]->name),EV_NS(params->param[ii]->name));
      for (ii = 0; ii < params->number_of_params; ii++)		/* for each parameter */
        if (array_type(params,ii,R_ARRAY_SIZE))			/* if it's a receive array */
          {
            fprintf(h_file,"  %s = (%s)&return_ptr->array_buf", EV_NS(params->param[ii]->name),EV_NS(get_return_type(char_buff,params->param[ii]->data_type)));
            for (zz = 0; zz < ii; zz++)
              if (params->param[zz]->data_type == R_ARRAY_SIZE)
                fprintf(h_file,"+ptr->%s", EV_NS(params->param[zz]->name));
            fprintf(h_file,";\n");
          }
    }
  else
    fprintf(h_file,"\n");
  if (params->return_type != VOID)		/* if expecting a returned value */
    fprintf(h_file,"  return_ptr->returned =");
  fprintf(h_file,"  %s(", EV_NS(params->name));				/* RTTS call */
  for (ii = 0; ii < params->number_of_params; ii++)		/* for each parameter */ 
    {
      if (structure_ptr(params,ii,R_ARRAY_SIZE))		/* if receive structure */
        fprintf(h_file,"&return_ptr->");
      else
      if (structure_ptr(params,ii,S_ARRAY_SIZE))		/* if send structure */
        fprintf(h_file,"&ptr->");
      else
        if (array_type(params,ii,S_ARRAY_SIZE))			/* if send array */
          fprintf(h_file,"(int32 *)&ptr->");
      else
        if ((pointer_type(params->param[ii]->data_type) == 0) && (array_type(params,ii,R_ARRAY_SIZE) == 0))/* if it's not a pointer */
          fprintf(h_file,"ptr->");
      if (array_type(params,ii,S_ARRAY_SIZE))			/* if send array */
        {
          fprintf(h_file,"array_buf");
          for (zz = 0; zz < ii; zz++)
            if (params->param[zz]->data_type == S_ARRAY_SIZE)
              fprintf(h_file,"+ptr->%s", EV_NS(params->param[zz]->name));
        }
      else
        fprintf(h_file,"%s", EV_NS(params->param[ii]->name));		/* add variable name */
      if (ii < (params->number_of_params - 1))	/* if not last parameter */
        fprintf(h_file,",");
    }
  fprintf(h_file,");\n");			/* terminate call */

  if (synchronous == 0)				/* non synchronous routine */
    {
      fprintf(h_file,"  return(0);\n}\n\n");	/* close up handler routine */
      return(1);				/* return success to calling routine */
    }
  else
    {
      fprintf(h_file,"  tr_send_packet(tpa_to_tc_fifo,packet_ptr);\n  return(1);\n}\n\n");
      return(1);				/* return success to calling routine */
    }
}

/* *********************************************************************************** */

void create_wrapper(rpc_compiler_struct *params, FILE *w_file)
{
  char char_buff[80];
  char *buff = char_buff;
  int ii,synchronous,tpa_number_index;
  int sending_array,receiving_array,return_parameters;
  merge_control merge;
  error_types array_found = NO_ERROR;

  insert_border(w_file);				/* put in a boundary */
  return_parameters = check_for_return_parameters(params); /* find out if any return data parameters */
  synchronous = check_for_synchronous(params);		/* find out if it's synchronous or not */
  sending_array = find_arrays(params,S_ARRAY_SIZE);	/* see if sending arrays */
  receiving_array = find_arrays(params,R_ARRAY_SIZE);	/* see if receiving arrays */
  merge = check_for_merge(params);                      /* check for merge selection */
  if (merge == MERGE_ERROR) error(params,MIXED_MERGE);  /* report the merge selection error */

                /****************************/
		/* process calling sequence */
                /****************************/
  fprintf(w_file,"%s%s(", EV_NS(get_return_type(char_buff,params->return_type)),EV_NS(params->name));
  for (ii = 0; ii < params->number_of_params; ii++)
  {
    //BQ fprintf(w_file,"%s",params->param[ii]->name);
    fprintf(w_file,"  %s%s", EV_NS(get_return_type(char_buff,params->param[ii]->data_type)),EV_NS(params->param[ii]->name));
    if (ii < (params->number_of_params - 1))	/* if not last parameter */
      fprintf(w_file,",");
  }
  fprintf(w_file,")\n");

/* BQ
  for (ii = 0; ii < params->number_of_params; ii++)
    fprintf(w_file,"  %s%s;\n",get_return_type(char_buff,params->param[ii]->data_type),params->param[ii]->name);
*/

                /****************************/
		/* process local variables */
                /****************************/
  fprintf(w_file,"{\n  int32 trans_num;\n  struct packet_t *w_packet_ptr;\n");
  if (sending_array | receiving_array)                /* sending or receiving an array or structure */
    fprintf(w_file,"  int32 ii;\n");

  /* only one variable definition of each to be output */
  boolean int_arr_done = FALSE;
  boolean float_arr_done = FALSE;
  for (ii = 0; ii < params->number_of_params; ii++)
    if (which_array_type(params,ii,INT_ARRAY)) {
      if (!int_arr_done) {
	int_arr_done = TRUE;
	if (float_arr_done)
	  fprintf(w_file,"  int32 *int_arr;\n");
	else
	  fprintf(w_file,"  int32 zz;\n  int32 *int_arr;\n");
      }
    }
    else if (which_array_type(params,ii,FLOAT_ARRAY)) {
      if (!float_arr_done) {
	float_arr_done = TRUE;
	if (int_arr_done)
	  fprintf(w_file,"  tr_float_t *float_arr;\n");
	else
	  fprintf(w_file,"  int32 zz;\n  tr_float_t *float_arr;\n");
      }
    }

  for (ii = 0; ii < params->number_of_params; ii++)
    if (structure_ptr(params,ii,SEND_OR_RECEIVE))
    {
      fprintf(w_file,"  int32 *int_buff;\n");
      fprintf(w_file,"  int32 *rec_buff;\n");
      break;
    }

  fprintf(w_file,"  struct %s *param_ptr;\n", EV_NS(params->send_struct_name));
	
  if((params->ret_param_merge == EXTERNAL) && !synchronous)	/* if external routine */
    fprintf(w_file,"  struct %s param;\n", EV_NS(params->send_struct_name));

  if (synchronous)
  {
    fprintf(w_file,"  struct packet_t *r_packet_ptr;\n");
    fprintf(w_file,"  struct %s *receive_ptr;\n", EV_NS(params->receive_struct_name));
    if (params->return_type != VOID)
      fprintf(w_file,"  %sreturn_value;\n", EV_NS(get_ptr_variable(char_buff,params->return_type)));
  }

                /************************************/
		/* process any TPA number parameter */
                /************************************/
  tpa_number_index = -1;					/* use as flag */
  for (ii = 0; ii < params->number_of_params; ii++)
    if (params->param[ii]->data_type == TPA_NUMBER)		/* if it's a TPA number */
      break;
  if (ii < params->number_of_params)
    tpa_number_index = ii;
  if ((synchronous) && (tpa_number_index < 0))
    error(params,NO_TPA_NUMBER);

  if ((synchronous) || (tpa_number_index >= 0))
  {
    fprintf(w_file,"  int32 tpa_id;\n");
/*  fprintf(w_file,"  int32 bit;\n");    */
  }

  fprintf(w_file,"\n");

                /****************************************************/
		/* store input parameters for external routine call */
                /****************************************************/

		/* if external routine */
  if((params->ret_param_merge == EXTERNAL) && !synchronous) {
    for (ii = 0; ii < params->number_of_params; ii++)
      fprintf(w_file,"  param.%s = %s;\n", EV_NS(params->param[ii]->name),EV_NS(params->param[ii]->name));
    fprintf(w_file,"\n");
  }

  if (tpa_number_index >= 0) {				/* good TPA number */

/*  the following code is consistent with Multiple TPA and looks impressive but does nothing more that set tpa_id = 0, so why bother? */
/*    fprintf(w_file,"  for (tpa_id=0, bit=1; tpa_id<MAX_TPA; tpa_id++, bit<<=1)\n");                              */
/*    fprintf(w_file,"   if ((tr_sp->s_tpa & bit) && (%s & bit)) break;\n",params->param[tpa_number_index]->name); */

    fprintf(w_file,"      tpa_id = 0;\n");      /* always TPA 0 for single TPA systems */
    fprintf(w_file,"\n");
  }
                /*****************************/
		/* process packet allocation */
                /*****************************/
  fprintf(w_file,"      w_packet_ptr = tr_allocate_packet (");
  fprintf(w_file,"global_tc_to_tpa_fifo");            /* asynchronous wrapper */
  fprintf(w_file,",(statement_id)%d,sizeof(struct %s)", get_statement_id(params->name),EV_NS(params->send_struct_name));
  process_array_size(params,w_file,S_ARRAY_SIZE);		/* get array size additions */
  fprintf(w_file,",&trans_num,");
  if (synchronous)
    fprintf(w_file,"tr_tpa[tpa_id].tpa_to_tc_fifo);\n");
  else
    fprintf(w_file,"NULL);\n");

  fprintf(w_file,"      param_ptr = (struct %s *)w_packet_ptr->parameter_area;\n", EV_NS(params->send_struct_name));

                /********************************************************/
		/* stuff the parameters into the fifo: single variables */
                /* followed by send arrays or a send structure          */
                /********************************************************/
  if ((params->ret_data_merge == EXTERNAL) && !synchronous) {
    if (params->number_of_params > 4)
      fprintf(w_file,"      memcpy((char *)param_ptr,(char *)&param,sizeof(struct %s));\n", EV_NS(params->send_struct_name));
    else
      fprintf(w_file,"      *param_ptr = param;\n");

    for (ii = 0; ii < params->number_of_params; ii++)
      if (params->param[ii]->data_type == TPA_NUMBER)		/* if it's a TPA number use 'tpa_id' variable */
        fprintf(w_file,"      param_ptr->%s = tpa_id;\n", EV_NS(params->param[ii]->name));
  }
  else
  {
    for (ii = 0; ii < params->number_of_params; ii++)
      if ((array_type(params,ii,S_ARRAY_SIZE) == 0) && (structure_ptr(params,ii,S_ARRAY_SIZE) == 0))	/* if it's not a send array or structure */
          fprintf(w_file,"      param_ptr->%s = %s;\n", EV_NS(params->param[ii]->name),EV_NS(params->param[ii]->name));
  }

  for (ii = 0; ii < params->number_of_params; ii++)
    if (array_type(params,ii,S_ARRAY_SIZE)) {		/* if sending any array */
      fprintf(w_file,"      ii = 0;\n");                /* initialize the packet data block index */
      break;
    }

  for (ii = 0; ii < params->number_of_params; ii++)
    if (array_type(params,ii,S_ARRAY_SIZE))		/* if it's a send array */
    {
      array_found = ARRAY_STRUCT;
      if (params->param[ii]->data_type == INT_ARRAY)
      {
        fprintf(w_file,"      int_arr = (int32 *)&param_ptr->array_buf;\n");
        fprintf(w_file,"      for (zz=ii; ii<%s+zz; ii++)\n", EV_NS(params->param[ii+1]->name));
        fprintf(w_file,"        int_arr[ii] = %s[ii-zz];\n", EV_NS(params->param[ii]->name));
      }
      else
      {
        fprintf(w_file,"      float_arr = (tr_float_t *)&param_ptr->array_buf;\n");
        fprintf(w_file,"      for (zz=ii; ii<%s+zz; ii++)\n", EV_NS(params->param[ii+1]->name));
        fprintf(w_file,"        float_arr[ii] = %s[ii-zz];\n", EV_NS(params->param[ii]->name));
      }
    }

  for (ii = 0; ii < params->number_of_params; ii++)
    if (structure_ptr(params,ii,S_ARRAY_SIZE))		/* if it's a structure pointer */
    {
      if (array_found) error(params,array_found);
      array_found = MULTI_STRUCT;
      fprintf(w_file,"      int_buff = (int32 *)%s;\n", EV_NS(params->param[ii]->name));
      fprintf(w_file,"      rec_buff = (int32 *)&param_ptr->%s;\n", EV_NS(params->param[ii]->name));
      fprintf(w_file,"      for (ii=0; ii<%s/sizeof(int32); ii++)\n", EV_NS(params->param[ii+1]->name));
      fprintf(w_file,"        *(rec_buff++) = *(int_buff++);\n");
    }

                /*******************/
		/* send the packet */
                /*******************/
  fprintf(w_file,"      tr_send_packet(");
  fprintf(w_file,"global_tc_to_tpa_fifo,w_packet_ptr);\n");

                /*******************************************/
                /* process synchronous wrapper return data */
                /*******************************************/
  if (synchronous)
  {
    fprintf(w_file,"\n");
    fprintf(w_file,"      r_packet_ptr = tr_get_packet(tr_tpa[tpa_id].tpa_to_tc_fifo);\n");
    fprintf(w_file,"      receive_ptr = (struct %s *)r_packet_ptr->parameter_area;\n", EV_NS(params->receive_struct_name));

    for (ii = 0; ii < params->number_of_params; ii++)
      if (pointer_type(params->param[ii]->data_type))		/* if it's a pointer */
        fprintf(w_file,"      if (%s != NULL) *%s = receive_ptr->%s;\n", EV_NS(params->param[ii]->name),EV_NS(params->param[ii]->name),EV_NS(params->param[ii]->name));

    for (ii = 0; ii < params->number_of_params; ii++)
      if (array_type(params,ii,R_ARRAY_SIZE)) {		/* if receiving any array */
        fprintf(w_file,"      ii = 0;\n");                /* initialize the packet data block index */
        break;
      }

    for (ii = 0; ii < params->number_of_params; ii++)
      if (array_type(params,ii,R_ARRAY_SIZE)) {		/* if it's a receive array */
        array_found = ARRAY_STRUCT;
        if (params->param[ii]->data_type == INT_ARRAY)
        {
          fprintf(w_file,"      int_arr = (int32 *)&receive_ptr->array_buf;\n");
          fprintf(w_file,"      for (zz=ii; ii<%s+zz; ii++)\n", EV_NS(params->param[ii+1]->name));
          fprintf(w_file,"        %s[ii-zz] = int_arr[ii];\n", EV_NS(params->param[ii]->name));
        }
        else
        {
          fprintf(w_file,"      float_arr = (tr_float_t *)&receive_ptr->array_buf;\n");
          fprintf(w_file,"      for (zz=ii; ii<%s+zz; ii++)\n", EV_NS(params->param[ii+1]->name));
           fprintf(w_file,"        %s[ii-zz] = float_arr[ii];\n", EV_NS(params->param[ii]->name));
        }
      }

    for (ii = 0; ii < params->number_of_params; ii++)
      if (structure_ptr(params,ii,R_ARRAY_SIZE))		/* if it's a receive structure */
      {
        if (array_found) error(params,array_found);
        array_found = MULTI_STRUCT;
        fprintf(w_file,"      int_buff = (int32 *)%s;\n", EV_NS(params->param[ii]->name));
        fprintf(w_file,"      rec_buff = (int32 *)&receive_ptr->%s;\n", EV_NS(params->param[ii]->name));
        fprintf(w_file,"      if (%s != NULL)\n", EV_NS(params->param[ii]->name));
        fprintf(w_file,"        for (ii=0; ii<%s/sizeof(int32); ii++)\n", EV_NS(params->param[ii+1]->name));
        fprintf(w_file,"          *(int_buff++) = *(rec_buff++);\n");
      }

    if (params->return_type != VOID)				/* if it's returning something */
      fprintf(w_file,"      return_value = receive_ptr->returned;\n");

    fprintf(w_file,"      remove_packet(tr_tpa[tpa_id].tpa_to_tc_fifo,r_packet_ptr);\n");

  } /* end of synchronous wrapper merge return data code generation */

  /* call an external function */
  if ((params->ret_data_merge == EXTERNAL) && !synchronous) {
    fprintf(w_file,"\n");
    fprintf(w_file,"  evX_%s(", EV_NS(params->name));
    if (params->number_of_params > 0)
      fprintf(w_file,"&param);\n");
    else
      fprintf(w_file,");\n");
  }

            /*************************************************/
            /* finish up synchronous wrapper code generation */
            /*************************************************/
  if (params->return_type != VOID) {
    fprintf(w_file,"\n");
    fprintf(w_file,"  return(return_value);\n");
  }
  fprintf(w_file,"}\n\n");
}

/* *********************************************************************************** */

char *copy_ext_func(char *ext_func_ptr_local, char *ext_func_strg)
{
  int num_chars;
  char *local_ptr;

    num_chars = strlen(ext_func_strg);
    local_ptr = (char *)strncpy (ext_func_ptr_local, ext_func_strg, num_chars);
    local_ptr += num_chars;
    return(local_ptr);
}

/* *********************************************************************************** */

void create_header(rpc_compiler_struct *params, FILE *z_file)
{
  char char_buff[80];
  int ii;
  int not_found = 1;
  char ext_func_strg[256];
  int synchronous;

  synchronous = check_for_synchronous(params);		/* find out if it's synchronous or not */
  insert_border(z_file);				/* put in a boundary */
		/* process send struct */
  if (strcmp(params->send_struct_name,"NO_STRUCT") != 0)	/* if struct required */
    if (no_struct_exists(params->send_struct_name))		/* if this struct hasn't been done before */
      {
        fprintf(z_file,"struct %s {\n", EV_NS(params->send_struct_name));

        if (params->return_type == VOID)			/* these 4 lines are required for GPurpose use */
          fprintf(z_file,"  int32 returned;          /* this allows use by get functions */\n");
        else
          fprintf(z_file,"  %sreturned;\n", EV_NS(get_return_type(char_buff,params->return_type)));

        for (ii = 0; ii < params->number_of_params; ii++)
          if (!structure_ptr(params,ii,SEND_OR_RECEIVE))
            fprintf(z_file,"  %s%s;\n", EV_NS(get_return_type(char_buff,params->param[ii]->data_type)),EV_NS(params->param[ii]->name));

        for (ii = 0; ii < params->number_of_params; ii++)
          if (either_array_type(params,ii) & not_found)		/* if it's an array */
            {
              not_found = 0;
              fprintf(z_file,"  %sarray_buf;\n", EV_NS(get_return_type(char_buff,params->param[ii]->data_type)));
            }

        if (not_found)
          for (ii = 0; ii < params->number_of_params; ii++)
            if (structure_ptr(params,ii,SEND_OR_RECEIVE))
              fprintf(z_file,"  %s%s;\n", EV_NS(get_return_type(char_buff,params->param[ii]->data_type)),EV_NS(params->param[ii]->name));
          
        fprintf(z_file,"};\n\n");
      }

		/* process receive struct */
  if (strcmp(params->receive_struct_name,"NO_STRUCT") != 0)	/* if struct required */
    if (no_struct_exists(params->receive_struct_name))		/* if this struct hasn't been done before */
      {
        not_found = 1;
        fprintf(z_file,"struct %s {\n", EV_NS(params->receive_struct_name));
        if (params->return_type == VOID)
          fprintf(z_file,"  int32 returned;\n");
        else
          fprintf(z_file,"  %sreturned;\n", EV_NS(get_return_type(char_buff,params->return_type)));
        for (ii = 0; ii < params->number_of_params; ii++)
          if ((!structure_ptr(params,ii,SEND_OR_RECEIVE)) && (pointer_type(params->param[ii]->data_type)))	/* if it's a pointer */
            fprintf(z_file,"  %s%s;\n", EV_NS(get_ptr_variable(char_buff,params->param[ii]->data_type)),EV_NS(params->param[ii]->name));
        for (ii = 0; ii < params->number_of_params; ii++)
          if (array_type(params,ii,R_ARRAY_SIZE) & not_found)		/* if it's an array */
            {
              not_found = 0;
              fprintf(z_file,"  %sarray_buf;\n", EV_NS(get_return_type(char_buff,params->param[ii]->data_type)));
            }
        if (not_found)
          for (ii = 0; ii < params->number_of_params; ii++)
            if (structure_ptr(params,ii,R_ARRAY_SIZE))
              fprintf(z_file,"  %s%s;\n", EV_NS(get_return_type(char_buff,params->param[ii]->data_type)),EV_NS(params->param[ii]->name));
        fprintf(z_file,"};\n\n");
      }

		/* generate any external function prototype */
  if((params->ret_param_merge == EXTERNAL) && !synchronous) {
    sprintf(ext_func_strg,"EXTERN_FUNCTION( %s evX_%s, (", EV_NS(get_return_type(char_buff,params->return_type)),EV_NS(params->name));
    ext_func_ptr = copy_ext_func(ext_func_ptr,ext_func_strg);

    if (params->number_of_params != 0) {
      sprintf(ext_func_strg,"struct %s *param", EV_NS(params->send_struct_name));
      ext_func_ptr = copy_ext_func(ext_func_ptr,ext_func_strg);
    }

    sprintf(ext_func_strg,"));\n");
    ext_func_ptr = copy_ext_func(ext_func_ptr,ext_func_strg);
  }
}

/* *********************************************************************************** */

EXTERN_FUNCTION( int generate_code , (rpc_compiler_struct *params, FILE *h_file, FILE *w_file, FILE *z_file));

int generate_code(rpc_compiler_struct *params, FILE *h_file, FILE *w_file, FILE *z_file)
{
  create_header (params,z_file);		/* call header  generator */
  create_handler(params,h_file);		/* call handler generator */
  create_wrapper(params,w_file); 		/* call wrapper generator */

  return 0;
}

/* *********************************************************************************** */

#define PC "%"
void standard_header(FILE *x_file, int, char *)
{

  fprintf(x_file,"/* ----------------------------------------------------------------------------- */\n");
  fprintf(x_file,"/* WARNING - This file is generated by the %16s!                     */\n", EV_NS(program_name));
  fprintf(x_file,"/*           Do not write any code in this file as it will be over written the   */\n");
  fprintf(x_file,"/*           next time the system software is built.                             */\n");
  fprintf(x_file,"/* ----------------------------------------------------------------------------- */\n");
  fprintf(x_file,"\n#include <stdio.h>\n#include <tr_typedefs.h>\n");
}

/* *********************************************************************************** */

void init_files(FILE *h_file, FILE *w_file, FILE *z_file, char *wr_include, char *base_name)
{
  standard_header(h_file,0,base_name);			/* put in standard header */
  standard_header(w_file,0,base_name);			/* put in standard header */
  standard_header(z_file,1,base_name);			/* put in standard header */

  fprintf(h_file,"#include <tr_magic.h>\n#include <tpa.h>\n#include <packet.h>\n");
  fprintf(h_file,"#include <fifo.h>\n#include \"%s\"\n", EV_NS(wr_include));
  fprintf(h_file,"#include <%s.hxx>\n\n#if defined(TPA)\n", EV_NS(base_name));

  fprintf(w_file,"#include <tr_magic.h>\n#include <tpa.h>\n#include <packet.h>\n");
  fprintf(w_file,"#include <tester_config.h>\n#include <tpa_struct.h>\n");
  fprintf(w_file,"#include <fifo.h>\n#include \"%s\"\n", EV_NS(wr_include));
  fprintf(w_file,"#include <%s.hxx>\n\n#if defined(ENVISION_TC)\n", EV_NS(base_name));
  fprintf(z_file,"\n");

  ext_func_ptr = ext_func_buf;    /* initialize pointer to beginning of ext function prototype declaration buffer */
  *ext_func_ptr = '\0';
}

/* *********************************************************************************** */

void finish_files(FILE *h_file, FILE *w_file, FILE *z_file)
{

  insert_border(z_file);
  fprintf(z_file,"%s", EV_NS(ext_func_buf));
  insert_border(h_file);
  insert_border(h_file);
  insert_border(w_file);
  fprintf(h_file,"#endif        /* if defined(TPA) */\n");
  fprintf(w_file,"#endif        /* if defined(ENVISION_TC) */\n");
}

#if defined(TEST)
main(int argc, char* argv)
{
  int ii;
  struct rpc_compiler_struct *params = (struct rpc_compiler_struct *)malloc(sizeof(struct rpc_compiler_struct));
  FILE *h_file;
  FILE *i_file;
  FILE *w_file;
  program_name = argv[0];
  
  if ((i_file = fopen("rtts_rpc_types.h","w")) == NULL)
    {
      printf ("error opening file\n");
      exit (0);
    }
  if ((w_file = fopen("wrapper.c","w")) == NULL)
    {
      printf ("error opening file\n");
      exit (0);
    }
  if ((h_file = fopen("handler.c","w")) == NULL)
    {
      printf ("error opening file\n");
      exit (0);
    }
  for (ii = 0; ii < 5; ii++)
    params->param[ii] = (struct rpc_params_struct *)malloc(sizeof(struct rpc_params_struct));
  strcpy (params->name,"tr_voltage_ps");
  strcpy (params->handler_name,"hndlr_gv_ps");
  strcpy (params->send_struct_name,"voltage_ps_struct");
  strcpy (params->receive_struct_name,"NO_STRUCT");
  params->number_of_params = 5;
  params->return_type = VOID;
  strcpy (params->param[0]->name,"ps_name");
  params->param[0]->data_type = INTEGER;
  strcpy (params->param[1]->name,"voltage");
  params->param[1]->data_type = FLOATING;
  strcpy (params->param[2]->name,"m_range");
  params->param[2]->data_type = FLOATING;
  strcpy (params->param[3]->name,"i_clamp");
  params->param[3]->data_type = FLOATING;
  strcpy (params->param[4]->name,"unit_control");
  params->param[4]->data_type = INTEGER;

  create_include(params,i_file);
  create_wrapper(params,w_file);
  create_handler(params,h_file);

  strcpy (params->name,"tr_get_voltage_ps");
  strcpy (params->send_struct_name,"get_voltage_ps_struct");
  strcpy (params->receive_struct_name,"voltage_ps_struct");
  params->return_type = INTEGER;
  strcpy (params->param[0]->name,"tpa_num");
  params->param[0]->data_type = TPA_NUMBER;
  params->param[1]->data_type = FLOAT_PTR;
  params->param[2]->data_type = FLOAT_PTR;
  params->param[3]->data_type = FLOAT_PTR;
  params->param[4]->data_type = INT_PTR;

  create_include(params,i_file);
  create_wrapper(params,w_file);
  create_handler(params,h_file);

  strcpy (params->receive_struct_name,"sub_get_struct");
  create_include(params,i_file);
 
  fclose(i_file);
  fclose(w_file);
  fclose(h_file);
}
#endif
