// mtp_proc_info.cxx -- manages procedure information 

// Revision History
// Date      Who     What
// 03-30-02  phud    Change VOID* proc_id to LWORD proc_id in writeProc().
//

#include "mtp_proc_info.hxx"
#include <alloca.h>
#include <sys/types.h>

#define RETURN_DIM_SHIFT  9



ARG_INFO::ARG_INFO(const char *name)
    {
    if (name)
	arg_name = strdup(name);
    else
	arg_name = NULL;
    s_type = 0;
    bsize = 0;
    memset(&typ, 0, sizeof(TDEF));
    default_double = 0.0;
    default_int = 0;
    default_text = strdup("");
    default_value_string = strdup("");

    // Version 1 additions
    info_flags = 0;
    env_type_modifier = NULL;
    object_type = EV_NOTHING;
    default_type = 0;
    display_expr = NULL;
    arg_comment = NULL;
    struct_num = STRUCT_NO_NUM;
    }

ARG_INFO::~ARG_INFO()
    {
    if (arg_name)
	free(arg_name);
    if (default_value_string)
	free(default_value_string);
    if (default_text)
	free(default_text);
    if (display_expr)
	free(display_expr);
    if (env_type_modifier)
	free(env_type_modifier);
    if (arg_comment)
	free(arg_comment);
    }

MTP_PROC_INFO::MTP_PROC_INFO(const char *name)
    {
    if (name)
	proc_name = strdup(name);
    else
	proc_name = NULL;
    num_in = 0;
    num_in_out = 0;
    num_out = 0;
    num_arg = 0;
    phases = 0;   
    memset(&return_type, 0, sizeof(TDEF));
    sig_stamp = strdup(",");

    // Version 1 additions
#ifdef UNUSED_CADENCE
    proc_info_type = CADENCE_PROCEDURE_INFO;  // Default needed for reading version 0 
#endif // UNUSED_CADENCE
    info_flags = 0;
    method_path = strdup("./");
    return_env_type_modifier = NULL;
    memset(method_info, 0, sizeof(method_info));
    }

MTP_PROC_INFO::~MTP_PROC_INFO()
    {
    //printf("destructor ~MTP_PROC_INFO gets called!\n");
    if (proc_name)
	free(proc_name);
    if (method_path)
	free(method_path);
    if (return_env_type_modifier)
	free(return_env_type_modifier);
    deleteArgList();
    if (sig_stamp)
	free(sig_stamp);
    }


VOID MTP_PROC_INFO::deleteArgList(void )
    {
    //deletes proc linked list
    ARG_INFO *arg = NULL; 
    DIM_LIST *n_dl= NULL;

    //delete passing in arguments
    while ((arg = argDelHead()))
 	{
 	for (DIM_LIST *dl = arg->getArgType().dim; dl; dl = n_dl)
	    {
	    n_dl = dl->next;
 	    free(dl);
	    }
 	delete (arg);
 	}

    //delete return variable
    for (DIM_LIST *dl = getReturnType().dim; dl; dl = n_dl)
	{
	n_dl = dl->next;
 	free(dl);
	}
     }


/*-h- MTP_PROC_INFO::compare (TEXT *str)
 *
 *   compare function is used to make the comparison in LL_ENTRY class.
 */
INT MTP_PROC_INFO::compare (const char *str)
    {
    const char* s1 = "";
    if (str != NULL)
        s1 = str;
    const char* s2 = "";
    if (proc_name != NULL)
        s2 = proc_name;
    return strcmp(s1,s2);
    }

/*-h- CADENCE_PROC_NAME::compare (VOID *val, WORD num)
 *
 *   compare function is used to make the comparison in LL_ENTRY class.
 */
INT MTP_PROC_INFO::compare (VOID *val, WORD num)
    {
    WORD        index;
    BYTE        *p, *v;

    for (p = (BYTE *)val, v = (BYTE *)(&proc_id), index = num; index-- ;)
        {
        if (*p++ != *v++) 
            return (-1);
        }
    return (0);
    }

