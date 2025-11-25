/*******************************************************************************
 *             Copyright 2000, LTX Corporation, Westwood, MA
 *
 * Author: Bob Nardi
 * extm_stmts.c  --  
 * 
 *******************************************************************************
 */

#include <stdlib.h>
#include <string.h>
#include <dlfcn.h>
#include <dirent.h>
#include <errno.h>
#include <sys/types.h>
#include "include/ltx_std.h"
#include "include/ltx2.h"
#include "include/tsc_form_subs.h"
#include "include/tsc_subs.h"
#include "include/subs.h" 
#include "include/lex.h"
#include "include/globals.h"
#include "include/ltx2_error.h"
#include "include/statement.h"
#include "include/t_stmts_util.h"
#include "include/saps.h"
#include "include/extm_opcodes.h"
#include "include/extm_stmts.h"
#include "include/tm_types.h"
#include "include/extm.h"

/* Don't want to open up new syntax def files TM_EXTM > 10 */
#define NUM_EXTM_ORIG_DRIVERS  10

EXPORT EXTM_LIBRARY extm_lib[NUM_EXTM_DRIVERS];


PRIVATE int extm_engine(EXTM_SYNTAX * , STMT *);
PRIVATE LWORD get_type(E_LIST *);
PRIVATE LWORD get_size(E_LIST *);
PRIVATE LWORD get_read_type(BASE_TYP typ);
EXPORT int extm_tm_id;
EXPORT int extm_dev;
EXPORT int extm_first_pass = 1;

PRIVATE int using_pins;

PRIVATE char tbl_name[NUM_EXTM_TABLES][30] ={
    "extm_abort",
    "extm_begin",
    "extm_clear",
    "extm_clock",
    "extm_connect",
    "extm_define",
    "extm_disable",
    "extm_disconnect",
    "extm_discard",
    "extm_downgrade",
    "extm_end",
    "extm_execute",
    "extm_mask",
    "extm_move",
    "extm_pass",
    "extm_prescale",
    "extm_pulse",
    "extm_reset",
    "extm_send",
    "extm_store",
    "extm_unload",
    "extm_unmask",
    "extm_write",
    "extm_set",
    "extm_measure",
    "extm_gate",
    "extm_open",
    "extm_close",
    "extm_read",
    "extm_initialize",
    "extm_generate",
    "extm_load",
    "extm_start",
    "extm_stop",
    "extm_wait",
    "extm_enable",
    "extm_talk",
    "extm_listen",
    "extm_poll",
    "extm_select"};

PRIVATE char stmt_name[NUM_EXTM_TABLES][30] ={
    "abort",
    "begin",
    "clear",
    "clock",
    "connect",
    "define",
    "disable",
    "disconnect",
    "discard",
    "downgrade",
    "end",
    "execute",
    "mask",
    "move",
    "pass",
    "prescale",
    "pulse",
    "reset",
    "send",
    "store",
    "unload",
    "unmask",
    "write",
    "set",
    "measure",
    "gate",
    "open",
    "close",
    "read",
    "initialize",
    "generate",
    "load",
    "start",
    "stop",
    "wait",
    "enable",
    "talk",
    "listen",
    "poll",
    "select"};

PRIVATE char lib_name[NUM_EXTM_ORIG_DRIVERS][MAX_PNAME];

PRIVATE const char *libs[NUM_EXTM_ORIG_DRIVERS]        ={LIB1_DIR,
                                              LIB2_DIR,
                                              LIB3_DIR,
                                              LIB4_DIR,
                                              LIB5_DIR,
                                              LIB6_DIR,
                                              LIB7_DIR,
                                              LIB8_DIR,
                                              LIB9_DIR,
                                              LIB10_DIR,
          
						};

PRIVATE int first_time =1; 
PRIVATE float extm_engine_version =2.1;
//Version 1.0 initial release
//Version 1.1 added get_array & get_scalar &
//         support for  EXTMOP_IFTYPE
//Version 1.11 Fixed: get_scalar
//                    Create error if opcode ==0
//                    add EXTM_SET to get_scalar
//Version 2.0 works with new EXTM_SYNTAX structure
//            that supports found_id2 and need_id2.
//Version 2.1 supports ver 2.1 compiler additions.

EXPORT VOID extm_open_libs(VOID)
{
    int i,j;
    DIR * dir;
#ifdef LINUX_TARGET
	typedef dirent dirent_t;
#endif 
    dirent_t *dirp;
    TEXT * temp;
    TEXT f_name[MAX_PNAME];
    float *version;
    char *libvar;
    BOOL using_envvar = FALSE;

    if (first_time)
    {
        /*
         * Build the library names
         */
 
        /* For testing purposes only, allows engineer to use different extm directory */
        libvar =  getenv("LTX_EXTMLIB");       
        if (libvar)
            using_envvar = TRUE;
        else
            libvar = (char *)ltxhome();
        
        for(i = 0; i < NUM_EXTM_ORIG_DRIVERS; i++)
        {
            if(strlen(libs[i]))
            {
                strcpy(lib_name[i], libvar);
                
                if (!using_envvar)
                    strcat(lib_name[i], "/extm/");
                else
                    strcat(lib_name[i], "/");
                
                strcat(lib_name[i], libs[i]);
                strcat(lib_name[i], "/lib/");
            }
        first_time = 0;
        }
    }
    
    for(i=0; i<NUM_EXTM_ORIG_DRIVERS; i++)
    {
        extm_lib[i].handle =NULL;
        dir=opendir(lib_name[i]);
        if(dir !=NULL)
        {   /* Find any file name that ends in _syntax.o*/
            struct dirent entry_;
            while(true)
            {
                errno = readdir_r(dir, &entry_, &dirp);
                if (dirp == NULL || errno != 0)
                    break;
                if(strlen(dirp->d_name)>strlen("_syntax.o"))
                {
                    if( (temp=strstr(dirp->d_name,"_syntax.o")) != NULL)
                    {
                        if(strlen(temp)==strlen("_syntax.o"))
                        {
                            strcpy(f_name,lib_name[i]);
                            strcat(f_name,dirp->d_name);
                            extm_lib[i].handle = dlopen(f_name, RTLD_NOW);
                            if(extm_lib[i].handle)
                            {
                                version =(float *) dlsym(extm_lib[i].handle,"extm_version");
                                printf("Opened Extm syntax definition file: %s\n",f_name);
                                if(version !=NULL)
                                {
                                    printf("    Compiler Version: %4.1f",*version);
                                    printf("  Extm_engine Version: %4.1f\n",extm_engine_version);
                                    if(*version != extm_engine_version)
                                    {
                                        dlclose(extm_lib[i].handle);
                                        printf("*****Extm syntax file has been closed ");
                                        printf("due to mismatch between Extm compiler");
                                        printf(" and led version\n");
                                        extm_lib[i].handle =NULL; 
                                    }
                                }
                            } else {
								printf("dlopen failed for %s\n",f_name);
								printf ("%s\n",dlerror());
							}
                            continue;
                        }
                    }
                }
            }
/*			if (errno != 0)
			{
				char szError[1024];
				strerror_r(errno, szError, 1024);
				fprintf(stderr, "extm_open_libs() : readdir_r error: errno #%d, %s\n", errno, szError);
            }
*/ 
        }
        
        if(extm_lib[i].handle !=NULL)
        {
            extm_lib[i].dev_tab_ptr = (EXTM_TAB *) dlsym (extm_lib[i].handle, "extm_tab");
            if (extm_lib[i].dev_tab_ptr == NULL)
                printf("Error getting extm_tab in lib%d dlsym: %s\n", i+1,dlerror());
            else
            {
                extm_lib[i].dev_tab_size = (int *) dlsym (extm_lib[i].handle, "extm_tab_size");
                if (extm_lib[i].dev_tab_size == NULL)
                    printf("Error getting extm_tab_size in lib%d dlsym: %s\n", i+1,dlerror());
                else
                {
                    for(j=0; j<NUM_EXTM_TABLES; j++)
                    {
                        extm_lib[i].syn_tab_ptrs[j].tab_ptr = (EXTM_SYNTAX *) dlsym(extm_lib[i].handle, tbl_name[j]);
                        if(extm_lib[i].syn_tab_ptrs[j].tab_ptr !=NULL)
                            extm_lib[i].syn_tab_ptrs[j].tab_size_ptr = (int *)
                                                                       dlsym(extm_lib[i].handle, tbl_name[j]);                                                       
                    }
                }
            }
        }
    }
    extm_first_pass =0;
}

EXPORT VOID extm_close_libs(VOID)
{
    int i;

    for(i=0; i<NUM_EXTM_ORIG_DRIVERS; i++)
    {
        if (extm_lib[i].handle !=NULL)
        {
            dlclose(extm_lib[i].handle);
            extm_lib[i].handle =NULL;
        }
    }
}
                    
EXPORT VOID extm_stmts (STMT *s, TBL_NAME tbl,LEX_VAL dev)
{
    int err =0; 
    
    if(extm_lib[(int)dev-EXTM_FIRST_TM].handle==NULL)
        err =1;
    else
    {
        if(extm_lib[(int)dev-EXTM_FIRST_TM].syn_tab_ptrs[tbl].tab_ptr==NULL)
            err =1;
        else
        {
            if(extm_lib[(int)dev-EXTM_FIRST_TM].syn_tab_ptrs[tbl].tab_size_ptr==NULL)
                err =1;
        }
    }
    if(err)
        p_error_2str (BAD_DEVICE, curval.vals.id, stmt_name[tbl]);
    else
    {
        if(extm_engine(extm_lib[(int)dev-EXTM_FIRST_TM].syn_tab_ptrs[tbl].tab_ptr,s))
            p_error_2str (BAD_DEVICE, curval.vals.id, stmt_name[tbl]);
    }
        
}
        

int extm_engine(EXTM_SYNTAX * table, STMT *s)
{
    int index = 0;
    LEX_VAL tok;
    int done = 0;
    int match;
    unsigned long flag;
    unsigned short opcode;
    int var[10]            = {0,0,0,0,0,0,0,0,0,0}; 
    E_LIST  *el_flag       = NULL;
    FP_LIST  *fp_op_code   = (FP_LIST *)NULL;
    FP_LIST  *fp_chans1    = (FP_LIST *)NULL;
    FP_LIST  *fp_chans2    = (FP_LIST *)NULL;
    E_LIST  *el_parameters = NULL;
    E_LIST  *el_writes[10] = {NULL,NULL,NULL,NULL,NULL,NULL,NULL,NULL,NULL,NULL};
    int el_writes_index    = 0; 
    LVAL   el_reads[10];
    int el_reads_index     =0; 
    LVAL flv, wlv ;
    LWORD type     = EXTM_NO_TYPE;
    LWORD size=EXTM_NO_SIZE;
    BOOL skip;
    char needid2_buf[150];
    
    opcode   = 0;
    flag     = 0;

    using_pins = 0;
    
    while(!done)
    {
        /*    printf("index=%d opcode=%d text=%s value1=%d value2=%d next_op=%d end_op=%d\n",
               index, table[index].opcode,table[index].text,table[index].value1,
               table[index].value2,table[index].next_op,table[index].end_op);*/
        switch(table[index].opcode)
        {
          case EXTMOP_NOP:
            index =table[index].next_op; 
            break;

          case EXTMOP_IF_FOUNDID:
          case EXTMOP_ELSEIF_FOUNDID:

            if( (tok=key_tok(table[index].text)) )
            {
                if(found(tok))
                    index = table[index].next_op;
                else
                    index = table[index].end_op;
            }
            else
            {
                if(found_id(table[index].text))
                    index = table[index].next_op;
                else
                    index = table[index].end_op;
            }                
            break;

          case EXTMOP_IF_FOUNDID2:
          case EXTMOP_ELSEIF_FOUNDID2:
            match =0; 
            if(strlen(table[index].text2)>strlen(table[index].text))
            {
                if( (tok=key_tok(table[index].text2)) )
                {
                    if(found(tok))
                    {
                        index = table[index].next_op;
                        match =1;
                    }
                }
                else if(found_id(table[index].text2))
                {
                    index = table[index].next_op;
                    match =1;
                }
            }
            if( (!match) && (tok=key_tok(table[index].text)) )
            {
                if(found(tok))
                {
                    index = table[index].next_op;
                    match  =1;
                }
            }
            else if(found_id(table[index].text))
            {
                index = table[index].next_op;
                match  =1;
            }

            if(!match)
            {
                if( (tok=key_tok(table[index].text2)) )
                {
                    if(found(tok))
                    {
                        index = table[index].next_op;
                        match =1;
                    }
                }
                else if(found_id(table[index].text2))
                {
                    index = table[index].next_op;
                    match =1;
                }
            }

            if(!match)
                index = table[index].end_op;
                
            break;

          case EXTMOP_IF_TYPE:
          case EXTMOP_ELSEIF_TYPE:
            if(table[index].value1 == type)
                index = table[index].next_op;
            else
                index = table[index].end_op;
            break;
            
          case EXTMOP_IF_SIZE:
          case EXTMOP_ELSEIF_SIZE:
            if(table[index].value1 == size)
                index = table[index].next_op;
            else
                index = table[index].end_op;
            break;
            
          case EXTMOP_IF_FOUND:
          case EXTMOP_ELSEIF_FOUND:
            if(table[index].value1 ==EXTM_TOK_EOL)
            {
                if(found(L_EOL))
                    index = table[index].next_op;
                else
                    index = table[index].end_op;
            }
            else if(table[index].value1 ==EXTM_TOK_PLUS)
            {
                if(found(O_PLUS))
                    index = table[index].next_op;
                else
                    index = table[index].end_op;
            }
            else if(table[index].value1 ==EXTM_TOK_MINUS)
            {
                if(found(O_MINUS))
                    index = table[index].next_op;
                else
                    index = table[index].end_op;
            }
            else if(table[index].value1 ==EXTM_TOK_COMMA)
            {
                if(found(O_COMMA))
                    index = table[index].next_op;
                else
                    index = table[index].end_op;
            }
            else /* only supported tokens*/
                return (-1);
            break;
            
          case EXTMOP_IF_VAR:
          case EXTMOP_ELSEIF_VAR:
            if(table[index].value1>9)
                return(-1);
            if(var[table[index].value1]==table[index].value2)
                index = table[index].next_op;
            else
                index =table[index].end_op; 
            break;
            
          case EXTMOP_IF_TMID:
          case EXTMOP_ELSEIF_TMID:
            if(table[index].value1==extm_tm_id)
                index = table[index].next_op;
            else
                index =table[index].end_op; 
            break;
          case EXTMOP_NEEDID:
            if( (tok=key_tok(table[index].text)) )
                need(tok);
            else
                need_id(table[index].text);
            index = table[index].next_op;
            break;
          case EXTMOP_NEEDID2:
            match =0;
            /* Test the largest one first*/
            if(strlen(table[index].text2)>strlen(table[index].text))
            {
                if( (tok=key_tok(table[index].text2)) )
                {
                    if(found(tok))
                        match =1;
                }
                else if(found_id(table[index].text2))
                    match =1;
            }
            if(!match)
            {
                if((tok=key_tok(table[index].text) ))
                {
                    if(found(tok))
                        match  =1;
                }
                else if(found_id(table[index].text))
                    match  =1;
            }

            if(!match)
            {
                if( (tok=key_tok(table[index].text2)) )
                {
                    if(found(tok))
                        match =1;
                }
                else if(found_id(table[index].text2))
                    match =1;
            }

            if(!match)
            {
                strcpy(needid2_buf,table[index].text);
                strcat(needid2_buf," or ");
                strcat(needid2_buf,table[index].text2);
                p_error (MISSING_TOK, cur_lex_txt (get_tok ()), needid2_buf);
            }
                
            index = table[index].next_op;
            break;
          case EXTMOP_NEED:
            if(table[index].value1 ==EXTM_TOK_EOL)
                need(L_EOL);
            else if(table[index].value1 ==EXTM_TOK_PLUS)
                need(O_PLUS);
            else if(table[index].value1 ==EXTM_TOK_MINUS)
                need(O_MINUS);
            else if(table[index].value1 ==EXTM_TOK_COMMA)
                need(O_COMMA);
            else /* only supported tokens*/
                return (-1);
            index = table[index].next_op;
            break;
          case EXTMOP_GETSET:
            el_writes[el_writes_index] = get_elist(set_typ);
            el_writes[el_writes_index]->size = table[index].value1;
            tsc_append_el ( &el_parameters, el_writes[el_writes_index++]);
            index =table[index].next_op; 
            break;
          case EXTMOP_GETCHANS1:
            fp_chans1 = tsc_parse_ch_pin_expr(set_list_word_pin_typ,table[index].value1,
                                         EXTM_CHAN_WORD, EXTM_CHAN_SET, EXTM_CHAN_LIST_C,
                                         EXTM_CHAN_LIST_V, EXTM_PIN, EXTM_PIN_LIST_C, EXTM_PIN_LIST_V);
            if ((fp_chans1->opcode == EXTM_PIN) || (fp_chans1->opcode == EXTM_PIN_LIST_C) || (fp_chans1->opcode == EXTM_PIN_LIST_V))
                using_pins = 1;

            index =table[index].next_op; 
            break;
          case EXTMOP_GETCHANS2:
            fp_chans2 = tsc_parse_ch_pin_expr(set_list_word_pin_typ,table[index].value1,
                                         EXTM_CHAN_WORD_TWO, EXTM_CHAN_SET_TWO, EXTM_CHAN_LIST_C_TWO,
                                          EXTM_CHAN_LIST_V_TWO, EXTM_PIN_TWO, EXTM_PIN_LIST_C_TWO, EXTM_PIN_LIST_V_TWO);
            index =table[index].next_op; 
            break;
          case EXTMOP_OPCODE:
            opcode =table[index].value1;
            index  =table[index].next_op; 
            break;
          case EXTMOP_FLAGS:
            flag   =table[index].flag;
            index  =table[index].next_op; 
            break;
          case EXTMOP_FLAGS_OR:
            flag   |=table[index].flag;
            index  =table[index].next_op; 
            break;
          case EXTMOP_ADDFLAG_VAR:
            tsc_fill_and_append_int_el( &el_parameters, ST_LWORD,
                                        var[table[index].flag] );
            index = table[index].next_op; 
            break;
          case EXTMOP_ADDFLAG_CONST:
            tsc_fill_and_append_int_el( &el_parameters, ST_LWORD,
                                        table[index].flag );
            index = table[index].next_op; 
            break;
          case EXTMOP_ADDWORD_CONST:
            tsc_fill_and_append_int_el( &el_parameters, ST_WORD,
                                        table[index].flag );
            index = table[index].next_op; 
            break;
          case EXTMOP_VAR:
            if(table[index].value1>9)
                return(-1);
            var[table[index].value1] = table[index].value2;
            index                    =table[index].next_op; 
            break;
          case EXTMOP_VAR_OR:
            if(table[index].value1>9)
                return(-1);
            var[table[index].value1] |= table[index].value2;
            index                    =table[index].next_op; 
            break;
          case EXTMOP_VAR_AND:
            if(table[index].value1>9)
                return(-1);
            var[table[index].value1] &= table[index].value2;
            index                    =table[index].next_op; 
            break;
          case EXTMOP_VAR_EQ_VAR:
            if(table[index].value1>9)
                return(-1);
            if(table[index].value2>9)
                return(-1);
            var[table[index].value1] = var[table[index].value2];
            index                    =table[index].next_op; 
            break;
          case EXTMOP_ERROR:
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()), table[index].text);
            break;
          case EXTMOP_GETFLOAT:
            tsc_get_and_append_el ( &el_parameters, float_typ, DEFAULT_TC);
            index =table[index].next_op; 
            break;
          case EXTMOP_GETARRAY:
            skip =FALSE; 
            switch(table[index].value1)
            {
              case EXTM_FLT:
                el_writes[el_writes_index]        = get_elist(flt_array_typ);
              break;
              case EXTM_WD:
                el_writes[el_writes_index] = get_elist(wd_array_typ);
              break;
              case EXTM_LWD:
                el_writes[el_writes_index] = get_elist(lwd_array_typ);
              break;
              case EXTM_DBL:
                el_writes[el_writes_index] = get_elist(dbl_array_typ);
              break;
              case EXTM_INT:
                el_writes[el_writes_index] = get_elist(integer_array_typ);
              break;
              case EXTM_LONG:
                el_writes[el_writes_index] = get_elist(long_array_typ);
              break;
              case EXTM_STRING:
                el_writes[el_writes_index] = get_elist(string_array_typ);
              break;
              case EXTM_BOOL:
                el_writes[el_writes_index] = get_elist(bool_array_typ);
              break;
              case EXTM_INT_LWD_WD:
                el_writes[el_writes_index] = get_elist(int_lwrd_wrd_array_typ);
              break;
              case EXTM_INT_WD:
                el_writes[el_writes_index] = get_elist(int_wrd_array_typ);
              break;
              case EXTM_WD_LWD:
                el_writes[el_writes_index] = get_elist(wd_lwd_array_typ);
              break;
              case EXTM_INT_FLT:
                el_writes[el_writes_index] = get_elist(integer_flt_array_typ);
              break;
              case EXTM_WD_FLT:
                el_writes[el_writes_index] = get_elist(wd_flt_array_typ);
                break;
              case EXTM_LWD_FLT:
                el_writes[el_writes_index] = get_elist(lwrd_flt_array_typ);
                break;
                
              default:
                type = EXTM_NO_TYPE;
                skip =TRUE; 
                break;
            }
            if(skip==FALSE)
            {
                type     =get_type(el_writes[el_writes_index]);/* save so it can be
                                                              tested */
                // FAST_ADDR_RB requires the argument be an identifier
                if (el_writes[el_writes_index]->expr->e_type == L_IDENT)
                    {
                    el_writes[el_writes_index]->flags = FAST_ADDR_RB;
                    tsc_append_el ( &el_parameters, el_writes[el_writes_index++]);
                    index =table[index].next_op; 
                    }
                else
                    p_error (GENERIC, "Must be an identifier (not expression) at this point in the statement" );
                }
            break;
          case EXTMOP_GETTYPE:
            skip =FALSE; 
            switch(table[index].value1)
            {
              case EXTM_FLT:
                el_writes[el_writes_index] = get_elist_flg(flt_array_typ,SCALAR+ANY_ARRAY);
              break;
              case EXTM_WD:
                el_writes[el_writes_index] = get_elist_flg(wd_array_typ,SCALAR+ANY_ARRAY);
              break;
              case EXTM_LWD:
                el_writes[el_writes_index] = get_elist_flg(lwd_array_typ,SCALAR+ANY_ARRAY);
              break;
              case EXTM_DBL:
                el_writes[el_writes_index] = get_elist_flg(dbl_array_typ,SCALAR+ANY_ARRAY);
              break;
              case EXTM_INT:
                el_writes[el_writes_index] = get_elist_flg(integer_array_typ,SCALAR+ANY_ARRAY);
              break;
              case EXTM_LONG:
                el_writes[el_writes_index] = get_elist_flg(long_array_typ,SCALAR+ANY_ARRAY);
              break;
              case EXTM_STRING:
                /* If string is a variable, a pointer to the string is put
                 * in the AP. The first 16 bits of the string contains the
                 * length of the variable in the upper byte and the current
                 * valid length of the string in the low byte.
                 *
                 * If string is a constant, need to stick dummy lword with all
                 * zeros to tell the wrapper that it is a constant. The
                 * string is placed in the ap. The first 16 bits contain the
                 * number of valid characters in both bytes.
                 */
                 
                el_writes[el_writes_index] = get_elist_flg(string_array_typ,SCALAR+ANY_ARRAY);
                if(el_writes[el_writes_index]->expr->e_type != L_SCON)
                    el_writes[el_writes_index]->flags = VD_DATA; 
                else
                {
                    el_writes[el_writes_index+1] = el_writes[el_writes_index];
                    el_writes[el_writes_index]   =NULL; 
                    el_writes[el_writes_index]   = fill_int_elist(ST_LWORD,0); 
                    tsc_append_el ( &el_parameters,
                                    el_writes[el_writes_index++]);
                }

              break;
              case EXTM_BOOL:
                el_writes[el_writes_index] = get_elist_flg(bool_array_typ,SCALAR+ANY_ARRAY);
              break;
              case EXTM_INT_LWD_WD:
                el_writes[el_writes_index] = get_elist_flg(int_lwrd_wrd_array_typ,SCALAR+ANY_ARRAY);
              break;
              case EXTM_INT_WD:
                el_writes[el_writes_index] = get_elist_flg(int_wrd_array_typ,SCALAR+ANY_ARRAY);
              break;
              case EXTM_WD_LWD:
                el_writes[el_writes_index] = get_elist_flg(wd_lwd_array_typ,SCALAR+ANY_ARRAY);
              break;
              case EXTM_INT_FLT:
                el_writes[el_writes_index] = get_elist_flg(int_flt_array_typ,SCALAR+ANY_ARRAY);
              break;
              case EXTM_WD_FLT:
                el_writes[el_writes_index] = get_elist_flg(wd_flt_array_typ,SCALAR+ANY_ARRAY);
              break;
              case EXTM_LWD_FLT:
                el_writes[el_writes_index] = get_elist_flg(lwrd_flt_array_typ,SCALAR+ANY_ARRAY);
              break;

              default:
                type = EXTM_NO_TYPE;
                skip =TRUE; 
                break;
            }
            if(skip==FALSE)
            {
                size=get_size(el_writes[el_writes_index]);
                type     =get_type(el_writes[el_writes_index]);/* save so it can be
                                                                              tested */
                printf("TYPE=%ld size=%ld\n",type,size);
                
                // FAST_ADDR_RB requires the argument be an identifier
                if (el_writes[el_writes_index]->expr->e_type == L_IDENT)
                    {
                    if(el_writes[el_writes_index]->expr->typ.dim)
                        el_writes[el_writes_index]->flags = FAST_ADDR_RB;
                    tsc_append_el ( &el_parameters, el_writes[el_writes_index++]);
                    }
                else
                    p_error (GENERIC, "Must be an identifier (not expression) at this point in the statement" );
            }
            index =table[index].next_op; 
            break;
          case EXTMOP_GETSCALAR:
            skip =FALSE; 
            switch(table[index].value1)
            {
              case EXTM_FLT:
                el_writes[el_writes_index] = get_elist(float_typ);
              break;
              case EXTM_WD:
                el_writes[el_writes_index] = get_elist(word_typ);
              break;
              case EXTM_LWD:
                el_writes[el_writes_index] = get_elist(lword_typ);
              break;
              case EXTM_DBL:
                el_writes[el_writes_index] = get_elist(double_typ);
              break;
              case EXTM_INT:
                el_writes[el_writes_index] = get_elist(integer_typ);
              break;
              case EXTM_LONG:
                el_writes[el_writes_index] = get_elist(long_typ);
              break;
	      case EXTM_SET:
                el_writes[el_writes_index] = get_elist(set_typ);
              break;
	      case EXTM_LIST:
                el_writes[el_writes_index] = get_elist(list_typ);
              break;

              case EXTM_STRING:
                /* If string is a variable, a pointer to the string is put
                 * in the AP. The first 16 bits of the string contains the
                 * length of the variable in the upper byte and the current
                 * valid length of the string in the low byte.
                 *
                 * If string is a constant, need to stick dummy lword with all
                 * zeros to tell the wrapper that it is a constant. The
                 * string is placed in the ap. The first 16 bits contain the
                 * number of valid characters in both bytes.
                 */
                 
                el_writes[el_writes_index] = get_elist(string_typ);
                if(el_writes[el_writes_index]->expr->e_type != L_SCON)
                    el_writes[el_writes_index]->flags = VD_DATA; 
                else
                {
                    el_writes[el_writes_index+1] = el_writes[el_writes_index];
                    el_writes[el_writes_index]   =NULL; 
                    el_writes[el_writes_index]   = fill_int_elist(ST_LWORD,0); 
                    tsc_append_el ( &el_parameters,
                                    el_writes[el_writes_index++]);
                }

              break;
              case EXTM_BOOL:
                el_writes[el_writes_index] = get_elist(bool_typ);
              break;
              case EXTM_INT_LWD_WD:
                el_writes[el_writes_index] = get_elist(int_lwrd_wrd_typ);
              break;
              case EXTM_INT_WD:
                el_writes[el_writes_index] = get_elist(int_wrd_typ);
              break;
              case EXTM_WD_LWD:
                el_writes[el_writes_index] = get_elist(uns_typ);
              break;
              case EXTM_INT_FLT:
                el_writes[el_writes_index] = get_elist(flt_int_typ);
              break;
              case EXTM_WD_FLT:
                el_writes[el_writes_index] = get_elist(flt_word_typ);
              break;
              case EXTM_LWD_FLT:
                el_writes[el_writes_index] = get_elist(flt_lword_typ);                
              break;
              case EXTM_SET_LIST:
                el_writes[el_writes_index] = get_elist(set_list_typ);                
              break;

              default:
                type = EXTM_NO_TYPE;
                skip =TRUE; 
                break;
            }
            if(skip==FALSE)
            {
                type     =get_type(el_writes[el_writes_index]);/* save so it can be
                                                              tested */
                tsc_append_el ( &el_parameters, el_writes[el_writes_index++]);
            }
            index =table[index].next_op; 
            break;
          case EXTMOP_GETWORD:
            tsc_get_and_append_el ( &el_parameters, word_typ, DEFAULT_TC);
            index =table[index].next_op; 
            break;
          case EXTMOP_READFLOAT:
            if (!using_pins)                
                get_lval(&flt_array_typ, &flv, SCALAR);
            else
                get_lval(&flt_array_typ, &flv, ANY_ARRAY);
            
            type =get_read_type(flv.typ.base_typ);
            
            if(using_pins)
                tsc_build_and_append_read_ap(s,RD_EXTM_SPARSE_ARRAY,&flv);
            else
                tsc_build_and_append_read_ap(s,RD_PACKED_ARRAY, &flv);
            
            index =table[index].next_op; 
            break;
          case EXTMOP_READWORD:
            if (!using_pins)     
                get_lval(&word_typ, &wlv, DEFAULT_TC);
            else
                 get_lval(&wd_array_typ, &wlv, ANY_ARRAY);

            type =get_read_type(wlv.typ.base_typ);

            if(using_pins)
                tsc_build_and_append_read_ap(s,RD_EXTM_SPARSE_ARRAY,&wlv);
            else
                tsc_build_and_append_read_ap(s,RD_SINGLE_VAL, &wlv);
            index =table[index].next_op; 
            break;
          case EXTMOP_READSCALAR:
            switch(table[index].value1)
            {
              case EXTM_FLT:
                if (!using_pins)
                    get_lval(&float_typ, &el_reads[el_reads_index], DEFAULT_TC);
                else
                    get_lval(&flt_array_typ, &el_reads[el_reads_index], ANY_ARRAY);
                break;
              case EXTM_WD:
                if (!using_pins)
                    get_lval(&word_typ, &el_reads[el_reads_index], DEFAULT_TC);
                else
                    get_lval(&wd_array_typ, &el_reads[el_reads_index], ANY_ARRAY);
                break;
              case EXTM_LWD:
                if (!using_pins)
                    get_lval(&lword_typ, &el_reads[el_reads_index], DEFAULT_TC);
                else
                    get_lval(&lwd_array_typ, &el_reads[el_reads_index], ANY_ARRAY);
                break;
              case EXTM_DBL:
                if (!using_pins)
                    get_lval(&double_typ, &el_reads[el_reads_index], DEFAULT_TC);
                else
                    get_lval(&dbl_array_typ, &el_reads[el_reads_index], ANY_ARRAY);
                break;
              case EXTM_INT:
                if (!using_pins)
                    get_lval(&integer_typ, &el_reads[el_reads_index], DEFAULT_TC);
                else
                    get_lval(&int_array_typ, &el_reads[el_reads_index], ANY_ARRAY);
                break;
              case EXTM_LONG:
                if (!using_pins)
                    get_lval(&long_typ, &el_reads[el_reads_index], DEFAULT_TC);
                else
                    get_lval(&lwd_array_typ, &el_reads[el_reads_index], ANY_ARRAY);
                break;
              case EXTM_STRING:
                if (!using_pins)
                    get_lval(&string_typ, &el_reads[el_reads_index], DEFAULT_TC);
                else
                    get_lval(&string_array_typ, &el_reads[el_reads_index], ANY_ARRAY);
                break;
              case EXTM_BOOL:
                if (!using_pins)
                    get_lval(&bool_typ, &el_reads[el_reads_index], DEFAULT_TC);
                else
                    get_lval(&bool_array_typ, &el_reads[el_reads_index], DEFAULT_TC);
                break;
              case EXTM_INT_LWD_WD:
                if (!using_pins)
                    get_lval(&int_lwrd_wrd_typ, &el_reads[el_reads_index], DEFAULT_TC);
                else
                    get_lval(&int_lwrd_wrd_array_typ, &el_reads[el_reads_index], ANY_ARRAY);
                break;
              case EXTM_INT_WD:
                if (!using_pins)
                    get_lval(&int_wrd_typ, &el_reads[el_reads_index], DEFAULT_TC);
                else
                    get_lval(&int_wrd_array_typ, &el_reads[el_reads_index], ANY_ARRAY);
                break;
              case EXTM_INT_FLT:
                if (!using_pins)
                    get_lval(&flt_int_typ, &el_reads[el_reads_index], DEFAULT_TC);
                else
                    get_lval(&int_flt_array_typ, &el_reads[el_reads_index], ANY_ARRAY);
                break;
              case EXTM_WD_FLT:
                if (!using_pins)
                    get_lval(&flt_word_typ, &el_reads[el_reads_index], DEFAULT_TC);
                else
                    get_lval(&wd_flt_array_typ, &el_reads[el_reads_index], ANY_ARRAY);
                break;
              default:
                p_error (GENERIC, "Illegal type for read_scalar()  in extm syntax table" );
                break;
            }
            type =get_read_type(el_reads[el_reads_index].typ.base_typ);

            if(using_pins)
                tsc_build_and_append_read_ap(s,RD_EXTM_SPARSE_ARRAY,&el_reads[el_reads_index++]);
            else
                tsc_build_and_append_read_ap(s,RD_SINGLE_VAL,&el_reads[el_reads_index++]);

            index =table[index].next_op; 
            break;
            
          case EXTMOP_READARRAY:
            switch(table[index].value1)
            {
              case EXTM_FLT:
                if (!using_pins)
                    get_lval(&flt_array_typ, &el_reads[el_reads_index], DEFAULT_TC);
                else
                    get_lval(&flt_array_typ, &el_reads[el_reads_index], ANY_ARRAY);
                break;
              case EXTM_WD:
                if (!using_pins)
                    get_lval(&wd_array_typ, &el_reads[el_reads_index], DEFAULT_TC);
                else
                    get_lval(&wd_array_typ, &el_reads[el_reads_index], ANY_ARRAY);
                break;
              case EXTM_LWD:
                if (!using_pins)
                    get_lval(&lwd_array_typ, &el_reads[el_reads_index], DEFAULT_TC);
                else
                    get_lval(&lwd_array_typ, &el_reads[el_reads_index], ANY_ARRAY);
                break;
              case EXTM_DBL:
                if (!using_pins)
                    get_lval(&dbl_array_typ, &el_reads[el_reads_index], DEFAULT_TC);
                else
                    get_lval(&dbl_array_typ, &el_reads[el_reads_index], ANY_ARRAY);
                break;
              case EXTM_INT:
                if (!using_pins)
                    get_lval(&integer_array_typ, &el_reads[el_reads_index], DEFAULT_TC);
                else
                    get_lval(&integer_array_typ, &el_reads[el_reads_index], ANY_ARRAY);
                break;
              case EXTM_LONG:
                if (!using_pins)
                    get_lval(&long_array_typ, &el_reads[el_reads_index], DEFAULT_TC);
                else
                    get_lval(&long_array_typ, &el_reads[el_reads_index], ANY_ARRAY);
                break;
              case EXTM_STRING:
                if (!using_pins)
                    get_lval(&string_array_typ, &el_reads[el_reads_index], DEFAULT_TC);
                else
                    get_lval(&string_array_typ, &el_reads[el_reads_index], ANY_ARRAY);
                break;
              case EXTM_BOOL:
                if (!using_pins)
                    get_lval(&bool_array_typ, &el_reads[el_reads_index], DEFAULT_TC);
                else
                    get_lval(&bool_array_typ, &el_reads[el_reads_index], ANY_ARRAY);
                break;
              case EXTM_INT_LWD_WD:
                if (!using_pins)
                    get_lval(&int_lwrd_wrd_array_typ, &el_reads[el_reads_index], DEFAULT_TC);
                else
                    get_lval(&int_lwrd_wrd_array_typ, &el_reads[el_reads_index], ANY_ARRAY);
                break;
              case EXTM_INT_WD:
                if (!using_pins)
                    get_lval(&int_wrd_array_typ, &el_reads[el_reads_index], DEFAULT_TC);
                else
                    get_lval(&int_wrd_array_typ, &el_reads[el_reads_index], ANY_ARRAY);
                break;
              case EXTM_INT_FLT:
                if (!using_pins)
                    get_lval(&integer_flt_array_typ, &el_reads[el_reads_index], DEFAULT_TC);
                else
                    get_lval(&integer_flt_array_typ, &el_reads[el_reads_index], ANY_ARRAY);
                break;
              case EXTM_WD_FLT:
                if (!using_pins)
                    get_lval(&wd_flt_array_typ, &el_reads[el_reads_index], DEFAULT_TC);
                else
                    get_lval(&wd_flt_array_typ, &el_reads[el_reads_index], ANY_ARRAY);
                break;
              default:
                p_error (GENERIC, "Illegal type for read_array() (int_flt) in extm syntax table" );
                break;
            }
            type =get_read_type(el_reads[el_reads_index].typ.base_typ);

            if(using_pins)
                tsc_build_and_append_read_ap(s,RD_EXTM_SPARSE_ARRAY,&el_reads[el_reads_index++]);
            else
                tsc_build_and_append_read_ap(s,RD_PACKED_ARRAY,&el_reads[el_reads_index++]);
            
            index =table[index].next_op;
            break;
          case EXTMOP_MEAS:
            break;
          case EXTMOP_END:
            if(!opcode)
                return(1);
            tsc_fill_and_append_int_el( &el_flag, ST_LWORD, flag );
            if(el_parameters != NULL)
                tsc_append_el(&el_flag, el_parameters);
            fp_op_code = tsc_build_fp(opcode,el_flag);
            if(fp_chans1==NULL)
                tsc_build_write_ap(s,NULL,fp_dev,fp_op_code,fp_end);
            else if(fp_chans2==NULL)
                tsc_build_write_ap(s,NULL,fp_dev,fp_chans1,fp_op_code,fp_end);
            else
                tsc_build_write_ap(s,NULL,fp_dev,fp_chans1,fp_chans2,fp_op_code,fp_end);
            done =1; 
            break;
          case EXTMOP_ELSE:
            index++; 
            break;

            
          default:
            printf("Undefined opcode in extm table\n");
            done =1; 
            break;
        }
    }
    return(0);
}

LWORD get_type(E_LIST * el)
{

    switch(el->expr->typ.base_typ&~ST_MULTISITE)
    {
      case ST_BOOLEAN:
        return(EXTM_BOOL); 
      case ST_INTEGER:
        return(EXTM_INT); 
      case ST_WORD:
        return(EXTM_WD); 
      case ST_LWORD:
        return(EXTM_LWD); 
      case ST_FLOAT:
        return(EXTM_FLT); 
      case ST_DOUBLE:
        return(EXTM_DBL); 
      case ST_STRING:
        return(EXTM_STRING); 
      case ST_SET:
        return(EXTM_SET); 
      case ST_LIST:
        return(EXTM_LIST); 
      default:
        return( EXTM_NO_TYPE);
    }
}
LWORD get_size(E_LIST * el)
{
    if(!el->expr->typ.dim)
        return(EXTM_SIZE_SCALAR);
    else if(is_multisite_type(el->expr->typ.base_typ))
    {
        if(!el->expr->typ.dim->next)
            return(EXTM_SIZE_MS_SCALAR);
        else if(!el->expr->typ.dim->next->next)
            return(EXTM_SIZE_MS_ARRAY);
        else if(!el->expr->typ.dim->next->next->next)
            return(EXTM_SIZE_MS_2D_ARRAY);
        else if(!el->expr->typ.dim->next->next->next->next)
            return(EXTM_SIZE_MS_3D_ARRAY);
        else if(!el->expr->typ.dim->next->next->next->next->next)
            return(EXTM_SIZE_MS_4D_ARRAY);
        else
            return(EXTM_NO_SIZE);
    } 
    else
    {
        if(!el->expr->typ.dim->next)
            return(EXTM_SIZE_ARRAY);
        else if(!el->expr->typ.dim->next->next)
            return(EXTM_SIZE_2D_ARRAY);
        else if(!el->expr->typ.dim->next->next->next)
            return(EXTM_SIZE_3D_ARRAY);
        else if(!el->expr->typ.dim->next->next->next->next)
            return(EXTM_SIZE_4D_ARRAY);
        else
            return(EXTM_NO_SIZE);
    } 

}
LWORD get_read_type(BASE_TYP typ)
{
    if (using_pins)
        typ = typ ^ ST_MULTISITE;
    
    switch(typ)
    {
      case ST_BOOLEAN:
        return(EXTM_BOOL); 
      case ST_INTEGER:
        return(EXTM_INT); 
      case ST_WORD:
        return(EXTM_WD); 
      case ST_LWORD:
        return(EXTM_LWD); 
      case ST_FLOAT:
        return(EXTM_FLT); 
      case ST_DOUBLE:
        return(EXTM_DBL); 
      case ST_STRING:
        return(EXTM_STRING); 
      default:
        return( EXTM_NO_TYPE);

    }
}
