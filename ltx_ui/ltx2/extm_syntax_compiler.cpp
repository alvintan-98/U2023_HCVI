/* 
 *  extm_syntax_compiler.c -- Compiler to compile C "like" version of Cadence
 *   syntax into table for extm_engine in extm_stmts.c
 *
 *
 *  Revision History:
 *  2001-02-95  RJN     Created
 */

#include <stdio.h>
#include <fcntl.h>
#include <string.h>
#include "include/extm_opcodes.h"
#include "include/extm_states.h"
#include "include/extm_keys.h"      
#include <stdlib.h>
/* Function Prototypes*/
static int fill_in_buf(void);

static int get_token(void);
static char * get_token_text(void);
static void return_last_token(void);
static int goToNextToken(void);

static int do_assign(int);
static int get_if_condition(int);

static void link_to_nextop(int, int);
static void link_to_endop(int, int );

static int push(int);
static int pop(void);
static int push_if(void);
static void pop_if(void);

static void fill_in_next_op(const char *, char *, char *, const char * , const char*, const char* ,int );
static void link_to_stack(int);
static int do_var(int token);

#define NEED_NEXT 1
#define NEED_END  2
#define NEED_BOTH NEED_NEXT+NEED_END

char raw_in_table[10000][100];
int raw_in_index;



typedef struct OP OPERATION;
struct OP
{
    int flag;
    int print_level;
    int next_index;
    int end_index;
    char op[150];
    char buf[150];
    char buf2[150];
    char val1[50];
    char val2[50];
    char ap_flg[50];
};

/* If you need to add a new token, add it in extm_opcodes.h and
 * then put the text of the token into token_text below.
 * The compiler uses this array to determine if the user has entered a valid
 * token.
 *
 * The number below should cover most cases. If you define
 * a token that requires more than 30 characters in token_text below,
 * change EXTM_MAX_TOKEN_TEXT_SIZE to whatever you need
 */

#define EXTM_MAX_TOKEN_TEXT_SIZE 30 

char cadence_token_text[EXTM_NUM_TOKENS-1][EXTM_MAX_TOKEN_TEXT_SIZE] ={
    {"EXTM_TOK_EOL"},
    {"EXTM_TOK_PLUS"},
    {"EXTM_TOK_MINUS"},
    {"EXTM_TOK_COMMA"}};

char type_text[EXTM_LAST_SINGLE_TYPE][EXTM_MAX_TOKEN_TEXT_SIZE] ={
    {"EXTM_FLT"},
    {"EXTM_WD"},
    {"EXTM_LWD"},
    {"EXTM_DBL"},
    {"EXTM_INT"},
    {"EXTM_LONG"},
    {"EXTM_STRING"},
    {"EXTM_BOOL"},
    {"EXTM_SET"},
    {"EXTM_LIST"}};
    
char size_text[EXTM_LAST_SIZE-EXTM_SIZE_SCALAR][EXTM_MAX_TOKEN_TEXT_SIZE] ={
    {"EXTM_SIZE_SCALAR"},
    {"EXTM_SIZE_ARRAY"},
    {"EXTM_SIZE_2D_ARRAY"},
    {"EXTM_SIZE_3D_ARRAY"},
    {"EXTM_SIZE_4D_ARRAY"},
    {"EXTM_SIZE_MS_SCALAR"},
    {"EXTM_SIZE_MS_ARRAY"},
    {"EXTM_SIZE_MS_2D_ARRAY"},
    {"EXTM_SIZE_MS_3D_ARRAY"},
    {"EXTM_SIZE_MS_4D_ARRAY"}};
    

/* Will be built at end*/
/* internal synatx array*/
OPERATION operation[10000];
int opIndex;

/*****Stuff for input file******/
#define MAX_FNAME   1025
char inFileName[MAX_FNAME] ={"extm_syntax.def"}; 
char outFileName[MAX_FNAME] ={"extm_syntax.c"}; 
FILE *inFile, *outFile;
int eof;
int line;

char inbuf[1000];
int inbuf_index;
int inbuf_size;

#define NUM_INLINES 200
struct INLINE
{
    FILE * file;
    char name[100];
}in_line[NUM_INLINES];
int next_inline_avail = 0;
int active_inline     = -1;
int inline_line       = 0; 
/**********************************/
int nested_level;

int previous_index;

char micro_buf[100];

#define DOING_ELSE 1
#define DOING_ELSE_IF 2;
int state;
int current_if_stmt;
int need_endifs_on_stack = 0;
int first_pass           = 0;
int ifs_on_stack         =0;
int kind_of_else;
   
float version =2.1;

int main(int argc, char *argv[])
{
    int token,i,j;
    int this_index;
    int done  = 0;
    int error =0; 
    char table_name[100];
    char * buf;
    int temp;
    state        = STATE_TOP;
    raw_in_index = 0;

    for(i=0; i<NUM_INLINES; i++)
        in_line[i].file =NULL;
    
    for(i=1; i<argc; i++)
    {
        /* Accept input file name as first arg */
        if( (i==1) && strncmp(argv[i],"-",1) )
        {
            if(i <argc)
            {
                strcpy(inFileName,argv[i]);
                strcpy(outFileName,inFileName);
                buf =strrchr(outFileName,'.');
                if(buf!=NULL)
                    *buf ='\0';
                strncat(outFileName,".c", MAX_FNAME);
            }
        }
        /* or can use -fi switch to specify input file*/
        else if(!strcmp(argv[i],"-fi"))
        {
            if((i+1) <argc)
            {
                strcpy(inFileName,argv[i+1]);
                i++;
                /*Assume output will be input name with .c */
                strcpy(outFileName,inFileName);
                buf =strrchr(outFileName,'.');
                if(buf!=NULL)
                    *buf ='\0';
                strncat(outFileName,".c", MAX_FNAME);
            }
        }
        else if(!strcmp(argv[i],"-fo"))
        {
            if((i+1) <argc)
            {
                strcpy(outFileName,argv[i+1]);
                i++;
            }
        }
        else if(!strcmp(argv[i],"-h") || !strcmp(argv[i],"-help") )
        {
            printf("-fi input file\n");
            printf("-fo output file\n");
            printf("-h this message\n");
            printf("-help this message\n");
            printf("-v Version number\n");
            return(0);
        }
        else if(!strcmp(argv[i],"-v"))
        {
            printf("EXTM Syntax Compiler version = %4.1f\n",version);
            printf("    Release Date: 4/4/01\n");
            printf("        Supports: get_scalar(), get_array(),\n");
            printf("                  read_scalar(), read_array()\n");
            printf("                  C++ comments (//)\n");
            printf("                  -v switch (this switch)\n");
            printf("                  1st arg can be file name without -fi switch\n");
            printf("                  Adds extm_version to .c file\n");
            printf("        Fixes:  Problem with else{ if()} syntax\n");
            printf("    Version 1.1 - 4/16/01\n");
            printf("        Works with Version 1.0 of extm_engine\n");
            printf("        Supports:get_xxx() & read_xxx() return data type found\n");
            printf("                 to new hidden variable 'type'\n");
            printf("                 Can now do if(type==EXTM_FLT) after get_array()\n");
            printf("                 to determine type of array found.\n");
            printf("        Fixes: Problem with K_COMMA not working.\n");
            printf("    Version 2.0 - 5/24/01\n");
            printf("        Only works with version 2.0 of extm_engine\n");
            printf("        Supports: EXTM_SET\n");
            printf("                  found_id2/need_id2\n");
            printf("    Version 2.1 - 06/25/01\n");
            printf("        Supports: add_flag_var()\n");
            printf("                  add_flag_const()\n");
            printf("                  add_word_const()\n");
            printf("                  varx = vary\n");
            printf("                  varx |= 0x10\n");
            printf("                  varx &= 0x10\n");
            return(0);
        }
        else 
        {
            printf("Unknown input arguments\n");
            return(-1);
        }
    }
    
    eof    =0; 
    inFile = fopen(inFileName,"r");
    if(!inFile)
    {
        printf("Error attempting to open inFile=%s\n",inFileName);
        return(-1);
    }
    outFile = fopen(outFileName,"w");
    if(!outFile)
    {
        printf("Error attempting to open outFile=%s\n",outFileName);
        return(-1);
    }
    line           = 0;
    nested_level   = 0;
    previous_index = -1; 
    

    do
    {
        switch(state)
        {
            
          case STATE_TOP:
            token    = get_token();
            switch(token)
            {
              case K_EOF:
                done =1; 
                break;
              case K_TABLE:
                buf   = get_token_text();
                if(!buf)
                {
                    printf("Processing table declaration on line=%d no data\n",line);
                    error = 1;
                }
                else
                {
                    strcpy(table_name,buf);
                    temp = strlen(table_name);
                    if( strcmp(&table_name[temp-2],"[]") !=0)
                    {
                        printf("Processing table declaration on line=%d missing []\n",line);
                        error = 1;
                    }
                    table_name[temp-2] = 0;/* array size filled in later*/
                    state = STATE_WAIT_TABLE_START;
                }
                break;
              case K_INLINE_START:
                if(next_inline_avail>=NUM_INLINES)
                {
                    printf("Error processing Inline definition on line %d. \n",line);
                    printf("    Exceeded maximum number of inline definitions\n");
                    error =1; 
                    break;
                }
                buf   = get_token_text();
                if(!buf)
                {
                    printf("Error processing Inline definition on line=%d.\n",line);
                    printf("     No function name specified.\n");
                    error =1;
                    break;
                }
                strcpy(in_line[next_inline_avail].name, buf);
                in_line[next_inline_avail].file =tmpfile();
                if(!in_line[next_inline_avail].file)
                {
                    printf("Error processing Inline definition on line=%d.\n",line);
                    printf("     Unable to open temporary file.\n");
                    error = 1;
                    break;
                }
                do
                {
                    if(fill_in_buf())
                    {
                        printf("Processing Inline definition on line=%d.\n",line);
                        error        =1;
                        break;
                    }
                    if(eof)
                    {
                        printf("Processing Inline definition on line=%d.\n",line);
                        printf("     End of input file reached\n");
                        error        =1;
                        break;
                    }
                    if(inbuf_size>=sizeof("inline_end"))
                    {
                        token =get_token();
                        if(token==K_INLINE_END)
                        {
                            next_inline_avail++;
                            break;
                        }
                    }
                    if(EOF==fputs(inbuf, in_line[next_inline_avail].file))
                    {
                        printf("Error processing Inline definition on line=%d.\n",line);
                        printf("     Writing temp file\n");
                        error        =1;
                        break;
                    }
                }
                while(1);
  
//                rewind(in_line[next_inline_avail-1].file);
//                printf("****INLINE*** %s\n",in_line[next_inline_avail-1].name);
//                while(fgets(inbuf, 999,in_line[next_inline_avail-1].file))
//                    printf("%s\n",inbuf);
                break;
                    
              default:
                strcpy(raw_in_table[raw_in_index++],inbuf);
                inbuf_size =0; 
                break;
            }
            break;

          case STATE_NORMAL:
            token    = get_token();
            switch(token)
            {
              case K_OPEN_BRACE:
                printf("{ found where unexpected on line=%d\n",line);
                error =1; 
                break;
              case K_IF:
                this_index = get_if_condition(0);
                if(this_index==-1)
                    error = 1;
                else
                {
                    link_to_nextop(previous_index,this_index);
                    link_to_endop(previous_index, -1);
                    previous_index = this_index;
                    current_if_stmt=this_index;
                    state = STATE_WAIT_IF_STMT;
                    nested_level++;
                }
                break;
                
              case K_EOF:
                printf("EOF found before closing } on line=%d\n",line);
                error =1; 
                break;

              case K_CLOSE_BRACE:
                fill_in_next_op("EXTMOP_END",NULL,NULL,"0","0","0",0);
                link_to_stack(opIndex);
                /* finish off last element*/
                link_to_nextop(previous_index,opIndex);
                link_to_endop(previous_index, opIndex);
                state =STATE_PRINT_TABLE;
                opIndex++;
                break;

              default:
                this_index = do_assign(token);
                if(this_index==-1)
                    error =1;
                else
                {
                    link_to_nextop(previous_index,this_index);
                    link_to_endop(previous_index, -1);
                    previous_index =this_index; 
                }
                break;
            }
            break;
            
          case STATE_PRINT_TABLE:
            for(i=0; i<raw_in_index; i++)
                fprintf(outFile,"%s",raw_in_table[i]);
            raw_in_index =0; 

            fprintf(outFile,"\n\nEXTM_SYNTAX %s[%d]={\n",table_name,opIndex);
            for(i=0; i<opIndex; i++)
            {
                fprintf(outFile,"/*%4d*/  ",i);
                for(j=0; j<operation[i].print_level-1; j++)
                    fprintf(outFile,"    ");
                fprintf(outFile,"{%s,%s,%s,%s,%s,%s,",operation[i].op,operation[i].buf,operation[i].buf2,operation[i].ap_flg,operation[i].val1,operation[i].val2);
                fprintf(outFile,"%d,%d}",operation[i].next_index,operation[i].end_index);
                if((i+1)==opIndex)
                    fprintf(outFile,"};\n");
                else
                    fprintf(outFile,",\n");
            }
            fprintf(outFile,"int %s_size=( sizeof(%s) / sizeof(EXTM_SYNTAX));\n",table_name,table_name);
            nested_level         = 0;
            opIndex              = 0;
            previous_index       = -1; 
            need_endifs_on_stack = 0;
            state                =STATE_TOP; 
            break;
            
          case STATE_WAIT_TABLE_START:
            token = get_token();
            if(token!=K_OPEN_BRACE)
            {
                printf("Processing table declaration on line%d missing{\n",line);
                error = 1;
            }
            else
            {
                state = STATE_NORMAL;
                nested_level++;
            }
            break;
            
             case STATE_WAIT_IF_STMT:
            token = get_token();
            switch(token)
            {
              case K_OPEN_BRACE:
                state          = STATE_PROCESS_IF_STMT;
                first_pass     = 1;
                previous_index =-1; 
                break;
              case K_IF:
                printf("Cannot have if followed by if on line=%d\n",line);
                error =1; 
              default:
                this_index = do_assign(token);
                if(this_index==-1)
                    error =1;
                else
                {
                    link_to_nextop(current_if_stmt,this_index);
                    push(this_index);
                    need_endifs_on_stack++;
                    state = STATE_WAIT_ELSE;
                    nested_level--;
                }
                break;
            }
            break;
            
          case STATE_PROCESS_IF_STMT:
            token = get_token();
            switch(token)
            {
              case K_IF:
                this_index = get_if_condition(0);
                if(this_index==-1)
                    error = 1;
                else
                {
                    if(previous_index==-1)
                    {
                        link_to_nextop(current_if_stmt,this_index);
                        first_pass     = 0;
                    }
                    else
                    {
                        link_to_nextop(previous_index,this_index);
                        previous_index = this_index;
                    }
                    if(push_if()==-1)
                        error = 1;
                    else
                    {
                        current_if_stmt=this_index;
                        state = STATE_WAIT_IF_STMT;
                        nested_level++;
                    }
                }
                break;
              case K_CLOSE_BRACE:
                if(operation[current_if_stmt].flag & NEED_NEXT)
                {               /*Dummy if() {} */
                    fill_in_next_op("EXTMOP_NOP",NULL,NULL,"0","0","0",NEED_NEXT);
                    link_to_nextop(current_if_stmt, opIndex);
                    push(opIndex);
                    need_endifs_on_stack++;
                    opIndex++;
                }
                else
                {
                    push(previous_index);
                    need_endifs_on_stack++;
                }
                state = STATE_WAIT_ELSE;
                nested_level--;
                break;
              default:
                this_index = do_assign(token);
                if(this_index==-1)
                    error =1;
                else
                {
                    if(previous_index==-1)
                    {
                        link_to_nextop(current_if_stmt,this_index);
                        first_pass=0;
                    }
                    else
                        link_to_nextop(previous_index,this_index);
                    previous_index =this_index; 
                }
                break;
            }
            break;
            
          case STATE_WAIT_ELSE:
            token = get_token();
            switch(token)
            {
              case K_ELSE:
                state      = STATE_WAIT_ELSE_STMT;
                first_pass =1; 
                break;
              case K_IF:
                this_index = get_if_condition(0);
                if(this_index==-1)
                    error = 1;
                else
                {
                    link_to_endop(current_if_stmt,this_index);
                    link_to_stack(this_index);
                    current_if_stmt=this_index;
                    state = STATE_WAIT_IF_STMT;
                    nested_level++;
                }
                break;
              case K_CLOSE_BRACE:
                return_last_token();

                if(operation[current_if_stmt].flag)
                {
                    push(current_if_stmt);
                    need_endifs_on_stack++;
                }
                if(ifs_on_stack)
                {
                    temp =need_endifs_on_stack;
                    pop_if();
                    need_endifs_on_stack +=temp;
                }
                else
                    state =STATE_NORMAL; 
                break;
              default:
                this_index = do_assign(token);
                if(this_index==-1)
                    error =1;
                else
                {
                    link_to_endop(current_if_stmt,this_index);
                    link_to_stack(this_index);
                    /*                    previous_index = this_index;*/
                    if(ifs_on_stack)
                        pop_if();
                    else
                        state =STATE_NORMAL; 
                    previous_index = this_index;
                }
                break;
            }
            break;
            
          case STATE_WAIT_ELSE_STMT:
            token = get_token();
            switch(token)
            {
              case K_OPEN_BRACE:
                if(first_pass)
                {
                    fill_in_next_op("EXTMOP_ELSE",NULL,NULL,"0","0","0",0);
                    opIndex++;
                    nested_level++;
                    kind_of_else =DOING_ELSE; 
                }
                state      = STATE_PROCESS_ELSE_STMT;
                first_pass =1; 
                break;
              case K_IF:
                if(!first_pass)
                {
                    printf("Cannot have if followed by if in line=%d\n",line);
                    error   = 1;
                }
                else
                {
                    this_index = get_if_condition(1);
                    if(this_index==-1)
                        error = 1;
                    else
                    {
                        link_to_endop(current_if_stmt, this_index);
                        current_if_stmt=this_index;
                        nested_level++;
                        first_pass   = 0;
                        kind_of_else =DOING_ELSE_IF 
                    }
                }
                
                break;
              default:
                if(first_pass)
                {
                    fill_in_next_op("EXTMOP_ELSE",NULL,NULL,"0","0","0",0);
                    opIndex++;
                    nested_level++;
                }
                this_index = do_assign(token);
                if(this_index==-1)
                    error =1;
                else
                {
                    if(first_pass)
                    {
                        link_to_endop(current_if_stmt,this_index);
                        push(this_index);
                        need_endifs_on_stack++;
                        state          =STATE_CLEAN_UP_ELSES ;
                        nested_level--;
                    }
                    else
                    {
                        link_to_nextop(current_if_stmt,this_index);
                        push(this_index);
                        need_endifs_on_stack++;
                        previous_index = this_index;
                        state          =STATE_WAIT_ELSE ;
                        nested_level--;

                    }
                }
                break;
            }
            break;

          case STATE_CLEAN_UP_ELSES:
            token = get_token();
            switch(token)
            {
              case K_IF:
                this_index = get_if_condition(0);
                if(this_index==-1)
                    error = 1;
                else
                {
                    if(current_if_stmt !=-1)
                        link_to_endop(current_if_stmt, this_index);
                    current_if_stmt=this_index;
                    link_to_stack(this_index);
                    state =STATE_WAIT_IF_STMT; 
                    previous_index = this_index;
                    nested_level++;
                }
                break;
              case K_CLOSE_BRACE:
                return_last_token();

                if(current_if_stmt!=-1)
                {
                    push(current_if_stmt);
                    need_endifs_on_stack++;
                    current_if_stmt=-1;
                }
                if(ifs_on_stack)
                {
                    temp =need_endifs_on_stack;
                    pop_if();
                    need_endifs_on_stack +=temp;
                }
                else
                    state =STATE_NORMAL; 
                break;
                
                
              default:
                this_index = do_assign(token);
                if(this_index==-1)
                    error =1;
                else
                {
                    link_to_endop(current_if_stmt,this_index);
                    link_to_stack(this_index);
                    previous_index = this_index;
                    if(ifs_on_stack)
                    {
                        pop_if();
                        previous_index = this_index;
                    }
                    else
                        state=STATE_NORMAL;
                }
                break;
            }
            break;
            
          case STATE_PROCESS_ELSE_STMT:
            token = get_token();
            switch(token)
            {
              case K_IF:
                this_index = get_if_condition(0);
                if(this_index==-1)
                    error = 1;
                else
                {
                    if(first_pass)
                    {
                        if(current_if_stmt != -1)
                        {
                            if(kind_of_else==DOING_ELSE)
                                link_to_endop(current_if_stmt, this_index);
                            else
                                link_to_nextop(current_if_stmt,this_index);
                        }
                        first_pass =0; 
                    }
                    else
                    {
                        link_to_nextop(previous_index,this_index);
                        link_to_endop(previous_index, -1);
                    }
                    previous_index = this_index;
                    if(push_if()==-1)
                        error = 1;
                    else
                    {
                        current_if_stmt=this_index;
                        state = STATE_WAIT_IF_STMT;
                        nested_level++;
                    }
                }
                break;
              case K_CLOSE_BRACE:
                push(previous_index);
                need_endifs_on_stack++;
                state = STATE_WAIT_ELSE;
                nested_level--;
                break;

              default:
                this_index = do_assign(token);
                if(this_index==-1)
                    error =1;
                else
                {
                    if(first_pass)
                    {
                        if(current_if_stmt != -1)
                        {
                            if(kind_of_else==DOING_ELSE)
                                link_to_endop(current_if_stmt, this_index);
                            else
                                link_to_nextop(current_if_stmt,this_index);
                        }
                        first_pass =0; 
                    }
                    else
                    {
                        link_to_nextop(previous_index,this_index);
                        link_to_endop(previous_index, -1);
                    }
                    previous_index =this_index; 
                }
                break;
            }
             break;
            break;
          default:
            printf("Undefined state at line=%d\n",line);
            error =1;
            break;
        }
    }
    while( (!done) && (!error) );

    if(active_inline !=-1)
    {
        printf("    Processing inline function --%s-- on line %d of function\n",in_line[active_inline].name,inline_line);
    }

    if(error)
    {
        printf("   *****Processing Terminated due to above error*****\n");
        return(1);
    }
//    for(i=0; i<raw_in_index; i++)
//        printf("%s",raw_in_table[i]);
    fprintf(outFile,"float extm_version = %5.2f;\n",version);
    fclose(outFile);
    printf("Extm complete: input file=%s output file=%s\n",inFileName, outFileName);
    return(0);
}
int see_if_inline(void)
{
    int skip, i;
    char inline_name[100];
    char *ptr;
    
    /*Skip over leading spaces and see if inline_call.
      If so, we need to switch to inline buffer*/
    skip = strspn(&inbuf[0]," ");
    if(!strncmp(&inbuf[skip],"inline_call",sizeof("inline_call")-1))
    {
        skip +=sizeof("inline_call");
        /* Skip over spaces after inline_call and
           get the function name*/
        skip += strspn(&inbuf[skip]," ");
        strncpy(inline_name,&inbuf[skip],100);
        /* put null terminator after function name*/
        if( (ptr=strpbrk(inline_name," ")))
            *ptr ='\0'; 
        else if( (ptr=strpbrk(inline_name,"'\n'")) )
            *ptr = '\0';

        /*If zero, means we never got inline_start and
          there are no inline functions defined*/
        if(!next_inline_avail)
        {
            printf("Error Processing inline_call on line=%d.\n",line);
            printf("    No inline functions have been defined.\n");
            return(1);
        }

        /* go through in_line array to see if we can match up inline_call
           function name to one in the array*/
        for(i=0; i<next_inline_avail; i++)
        {
            if(strlen(inline_name)==strlen(in_line[i].name))
            {
                if(!strcmp(inline_name, in_line[i].name))
                {
                    active_inline =i;
                    rewind(in_line[i].file);
                    inline_line = 0;
                    i = next_inline_avail; 
                }
            }
        }

        /*If we did not find a match inline_call line is in error*/
        if(active_inline==-1)
        {
            printf("Error processing inline_call on line%d.\n",line);
            printf("   Inline function name invalid\n");
            return(1);
        }
        inline_line++;
        inbuf[0]    = 0;
        inbuf_index =0; 
        if(!fgets(inbuf,999,in_line[active_inline].file))
        {
            printf("inline function has been defined with nothing inside it\n");
            return(1);
        }
        inbuf_size = strlen(inbuf);
    }
    return(0);
}
int fill_in_buf(void)
{
    int err, skip, i;
    int sts      = 0;
    char * ptr;
    char inline_name[100];

    /* If we are not doing inline*/
    if(active_inline==-1)
    {
        line++;
        inbuf[0]    = 0;
        inbuf_index =0; 
        if(!fgets(inbuf,999,inFile))
        {
            if(feof(inFile))
                eof  = 1;
            else
            {
                err = ferror(inFile);
                printf("Error during read. Code=%d\n",err);
                sts  = 1 ;
            }
        }
        inbuf_size = strlen(inbuf);
        if(see_if_inline())
            return(1);
    }
    else 
    {
        inline_line++;
        inbuf[0]    = 0;
        inbuf_index =0; 
        if(!fgets(inbuf,999,in_line[active_inline].file))
        {
            if(feof(in_line[active_inline].file))
            {
                active_inline =-1; 
                line++;
                inbuf[0]    = 0;
                inbuf_index =0; 
                if(!fgets(inbuf,999,inFile))
                {
                    if(feof(inFile))
                        eof  = 1;
                    else
                    {
                        err = ferror(inFile);
                        printf("Error during read. Code=%d\n",err);
                        sts  = 1 ;
                    }
                }
                /*See if there were two inline_call functions in a row
                  in the input buffer*/
                if(see_if_inline())
                    return(1);
            }
        }
        inbuf_size = strlen(inbuf);
    }
    return(sts);
}
typedef struct
{
    int size;
    const char * name;
    int  token;
}TK_TABLE;


TK_TABLE tokens[] = {
    {1,"\"",K_QUOTE},
    {1,"{",K_OPEN_BRACE},
    {1,"}",K_CLOSE_BRACE},
    {1,"(",K_OPEN_PAREN},
    {1,")",K_CLOSE_PAREN},
    {1,"=",K_EQ},
    {1,";",K_SEMI},
    {1,",",K_COMMA},
    {2,"if",K_IF},
    {2,"|=",K_OR_EQ},
    {2,"&=",K_AND_EQ},
    {3,"nop",K_NOP},
    {4,"else",K_ELSE},
    {8,"need_id2",K_NEED_ID2},
    {7,"need_id",K_NEED_ID},
    {4,"need",K_NEED},
    {4,"tmid",K_TMID},
    {4,"var0",K_VAR0},
    {4,"var1",K_VAR1},
    {4,"var2",K_VAR2},
    {4,"var3",K_VAR3},
    {4,"var4",K_VAR4},
    {4,"var5",K_VAR5},
    {4,"var6",K_VAR6},
    {4,"var7",K_VAR7},
    {4,"var8",K_VAR8},
    {4,"var9",K_VAR9},
    {4,"type",K_TYPE},
    {4,"flag",K_FLAG},
    {5,"error",K_ERROR},
    {9,"found_id2",K_FOUND_ID2},/* founds need to be in this order*/
    {8,"found_id",K_FOUND_ID}, /*or we will always get K_FOUND*/
    {5,"found",K_FOUND},
    {6,"opcode",K_OPCODE},
    {7,"#define",K_DEFINE},
    {7,"el_size",K_SIZE},
    {7,"get_set",K_GETSET},
    {8,"get_type",K_GETTYPE},
    {8,"get_word",K_GETWORD},
    {9,"get_float",K_GETFLOAT},
    {9,"get_array",K_GETARRAY},
    {9,"read_word",K_READWORD},
    {10,"get_scalar",K_GETSCALAR},
    {10,"read_float",K_READFLOAT},
    {10,"read_array",K_READARRAY},
    {10,"inline_end",K_INLINE_END},
    {11,"read_scalar",K_READSCALAR},
    {11,"EXTM_SYNTAX",K_TABLE},
    {12,"inline_start",K_INLINE_START},
    {12,"add_flag_var",K_ADD_FLAG_VAR},
    {13,"get_chan_set2",K_GETCHANS2},
    {13,"get_chan_set1",K_GETCHANS1},
    {14,"add_flag_const",K_ADD_FLAG_CONST},
    {14,"add_word_const",K_ADD_WORD_CONST},
    {16,"microinstruction",K_MICROINSTRUCTION},
    {0," ",0}
};

int save_inbuf_size;
int save_inbuf_index;

void return_last_token(void)
{
    inbuf_size  = save_inbuf_size;
    inbuf_index = save_inbuf_index;
}
int get_token(void)
{
    char thischar;
    int skip, i;
    int save_token;

    if((save_token=goToNextToken()) !=K_OK)
        return(save_token);


    for(i=0; i<100; i++)
    {
        if(tokens[i].size)
        {
                if(!strncmp(tokens[i].name, &inbuf[inbuf_index], tokens[i].size))
                {
                    save_inbuf_size  = inbuf_size;
                    save_inbuf_index =inbuf_index; 
                    inbuf_size   -= tokens[i].size;
                    inbuf_index  += tokens[i].size;
                    return(tokens[i].token);
                }
        }
        else
            return(K_NOTOKEN);
    }
    return(K_NOTOKEN);       
}
char token_text[150];

 
char * get_token_text(void)
{
    char thischar;
    int len, i;
    int save_token;

    if((save_token=goToNextToken()) !=K_OK)
        return(NULL);

    strcpy(token_text,&inbuf[inbuf_index]);
    len          = strlen(token_text);
    if(!len)
        return(NULL);
    for(i=0; i<len; i++)
    {
        thischar = token_text[i];
        if((thischar=='\n')|| (thischar=='\f') || (thischar=='\b')||
           (thischar=='\r') || (thischar=='\t') || (thischar=='\v')||
           (thischar ==' ') || (thischar=='{') || (thischar=='}') ||
           (thischar=='(') || (thischar==')') ||(thischar==';') ||
           (thischar=='=')|| (thischar=='|') ||(thischar=='"'))
        {
            token_text[i] = 0;
            inbuf_index  += i;
            inbuf_size   -= i;
            i             =len; 
        }
    }
    return(token_text);
}

char * get_quoted_text(void)
{
    char thischar;
    int len, i;

    if(goToNextToken() !=K_OK)
        return(NULL);

    for(i=0; i<sizeof(token_text); i++)
    {
        if(inbuf[inbuf_index+i] != '"')
            token_text[i] =inbuf[inbuf_index+i];
        else
        {
            len          = strlen(token_text);
            if(!len)
                return(NULL);
            token_text[i] = 0;
            inbuf_index  += (i+1);
            inbuf_size   -= (i+1);
            i             = sizeof(token_text); 
        }
    }
    return(token_text);
}

int goToNextToken(void)
{
    int done           =0; 
    int skip;
    char thischar;
    
    if(!inbuf_size)
    {
        if(fill_in_buf())
            return(K_FILE_ERR);
    }
    while(inbuf_size && !done)
    {
        skip         = strspn(&inbuf[inbuf_index]," ");
        inbuf_size  -= skip;
        inbuf_index += skip;

        if(inbuf_size)
        {
            thischar = inbuf[inbuf_index];
            if((thischar=='\n')|| (thischar=='\f') || (thischar=='\b')||
               (thischar=='\r') || (thischar=='\t') || (thischar=='\v'))
            {
                inbuf_size--;
                inbuf_index++;
                if(!inbuf_size)
                {
                    if(fill_in_buf())
                        return(K_FILE_ERR);
                }
            }
            else
            {
                if((thischar=='/') && (inbuf_size>1) &&
                   (inbuf[inbuf_index+1]=='/'))
                {
                    if(fill_in_buf())
                        return(K_FILE_ERR);
                }
                else
                    done = 1;
            }
        }
        else
        {
            if(fill_in_buf())
                return(K_FILE_ERR);
        }
    }
    if(!done)
        return(K_EOF);
    else
        return(K_OK);
}
static int get_func_call_noargs(const char * buf)
{
    if(get_token() != K_OPEN_PAREN)
    {
        printf("SYNTAX ERROR: looking for open paren on line=%d\n",line);
        return(-1);
    }
    if(get_token() != K_CLOSE_PAREN)
    {
        printf("SYNTAX ERROR: looking for open paren on line=%d\n",line);
        return(-1);
    }
    if(get_token() != K_SEMI)
    {
        printf("SYNTAX ERROR: looking for semicolon on line=%d\n",line);
        return(-1);
    }
    fill_in_next_op(buf,NULL,NULL,"0","0","0",NEED_NEXT);
    return(0);
}

static int get_func_call_wargs(const char * op_buf)
{
    char * buf;
    
    if(get_token() != K_OPEN_PAREN)
    {
        printf("SYNTAX ERROR: looking for open paren on line=%d\n",line);
        return(-1);
    }
    buf = get_token_text();
    if(buf==NULL)
    {
        printf("SYNTAX ERROR: No input parameters in func call on line=%d\n",line);
        return(-1);
    }
    if(get_token() != K_CLOSE_PAREN)
    {
        printf("SYNTAX ERROR: looking for open paren on line=%d\n",line);
        return(-1);
    }
    if(get_token() != K_SEMI)
    {
        printf("SYNTAX ERROR: looking for semicolon on line=%d\n",line);
        return(-1);
    }
    fill_in_next_op(op_buf,NULL,NULL,"0",buf,"0",NEED_NEXT);
    return(0);
}

int do_assign(int token)
{
    int sts;
    int temp, i;
    int save_token;
    char * buf, * buf2;
    char save_buf[100];
    char  * var =NULL;
    char var_buf[10];
    
    switch(token)
    {
      case K_NOP:
        if(!get_func_call_noargs("EXTMOP_NOP"))
            return(opIndex++);
        else
            return(-1);
        break;
        
      case K_GETFLOAT:
        if(!get_func_call_noargs("EXTMOP_GETFLOAT"))
            return(opIndex++);
        else
            return(-1);
        break;
      case K_GETWORD:
        if(!get_func_call_noargs("EXTMOP_GETWORD"))
            return(opIndex++);
        else
            return(-1);
        break;
        
      case K_GETTYPE:
        if(!get_func_call_wargs("EXTMOP_GETTYPE"))
            return(opIndex++);
        else
            return(-1);
        break;
        
      case K_GETSCALAR:
        if(!get_func_call_wargs("EXTMOP_GETSCALAR"))
            return(opIndex++);
        else
            return(-1);
        break;
      case K_GETSET:
        if(!get_func_call_wargs("EXTMOP_GETSET"))
            return(opIndex++);
        else
            return(-1);
        break;
      case K_GETARRAY:
        if(!get_func_call_wargs("EXTMOP_GETARRAY"))
            return(opIndex++);
        else
            return(-1);
        break;
         
      case K_READFLOAT:
        if(!get_func_call_noargs("EXTMOP_READFLOAT"))
            return(opIndex++);
        else
            return(-1);
        return(opIndex++);
        break;
         
      case K_READWORD:
        if(!get_func_call_noargs("EXTMOP_READWORD"))
            return(opIndex++);
        else
            return(-1);
        return(opIndex++);
        break;
         
      case K_READSCALAR:
        if(!get_func_call_wargs("EXTMOP_READSCALAR"))
            return(opIndex++);
        else
            return(-1);
        break;
         
      case K_READARRAY:
        if(!get_func_call_wargs("EXTMOP_READARRAY"))
            return(opIndex++);
        else
            return(-1);
        break;
         
      case K_OPCODE:
        if(get_token() != K_EQ)
        {
            printf("opcode not followed by equal sign on line=%d\n",line);
            return(-1);
        }
        buf = get_token_text();
        if(buf==NULL)
        {
            printf("Error in assignment on line=%d\n",line);
            return(-1);
        }
        if(get_token() != K_SEMI)
        {
            printf("opcode statement not terminated with ; on line= %d\n",line);
            return(-1);
        }
        fill_in_next_op("EXTMOP_OPCODE",NULL,NULL,"0",buf,"0",NEED_NEXT);
        return(opIndex++);
        break;
      case K_FLAG:
        temp =get_token(); 
        if((temp!= K_EQ)&&(temp !=K_OR_EQ))
        {
            printf("flag not followed by |= or = on line=%d\n",line);
            return(-1);
        }
        buf = get_token_text();
        if(buf==NULL)
        {
            printf("Error in assignment on line=%d\n",line);
            return(-1);
        }
        if(get_token() != K_SEMI)
        {
            printf("flag statement not terminated with ; on line= %d\n",line);
            return(-1);
        }
        if(temp==K_EQ)
            fill_in_next_op("EXTMOP_FLAGS",NULL,NULL,buf,"0","0",NEED_NEXT);
        else
            fill_in_next_op("EXTMOP_FLAGS_OR",NULL,NULL,buf,"0","0",NEED_NEXT);
        return(opIndex++);
        break;
      case K_ADD_FLAG_VAR:
        if(get_token() != K_OPEN_PAREN)
        {
            printf("syntax error on add_flag_var() on line=%d\n",line);
            return(-1);
        }
        token = get_token();

        switch(token)
        {
          case K_VAR0:
            sprintf(var_buf,"%d",0);
            break;
          case K_VAR1:
            sprintf(var_buf,"%d",1);
            break;
          case K_VAR2:
            sprintf(var_buf,"%d",2);
            break;
          case K_VAR3:
            sprintf(var_buf,"%d",3);
            break;
          case K_VAR4:
            sprintf(var_buf,"%d",4);
            break;
          case K_VAR5:
            sprintf(var_buf,"%d",5);
            break;
          case K_VAR6:
            sprintf(var_buf,"%d",6);
            break;
          case K_VAR7:
            sprintf(var_buf,"%d",7);
            break;
          case K_VAR8:
            sprintf(var_buf,"%d",8);
            break;
          case K_VAR9:
            sprintf(var_buf,"%d",9);
            break;
          default:
            printf("var not specified in add_flag_var() on line=%d\n",line);
            return(-1);
            break;
        }

        if(get_token()!= K_CLOSE_PAREN)
        {
            printf("Error in add_flag_var() on line=%d\n",line);
            return(-1);
        }
        if(get_token() != K_SEMI)
        {
            printf("syntax error on add_flag_var() on line=%d\n",line);
            return(-1);
        }
        fill_in_next_op("EXTMOP_ADDFLAG_VAR",NULL,NULL,var_buf,"0","0",NEED_NEXT);
        return(opIndex++); 
      case K_ADD_FLAG_CONST:
        if(get_token() != K_OPEN_PAREN)
        {
            printf("syntax error on add_flag_var() on line=%d\n",line);
            return(-1);
        }
        get_token();
        buf = get_token_text();
        if(buf==NULL)
        {
            printf("Error in add_flag_const() on line=%d\n",line);
            return(-1);
        }

        if(get_token()!= K_CLOSE_PAREN)
        {
            printf("Error in add_flag_const() on line=%d\n",line);
            return(-1);
        }
        if(get_token() != K_SEMI)
        {
            printf("syntax error on add_flag_const() on line=%d\n",line);
            return(-1);
        }
        fill_in_next_op("EXTMOP_ADDFLAG_CONST",NULL,NULL,buf,"0","0",NEED_NEXT);
        return(opIndex++); 
        break;
      case K_ADD_WORD_CONST:
        if(get_token() != K_OPEN_PAREN)
        {
            printf("syntax error on add_word_const() on line=%d\n",line);
            return(-1);
        }
        get_token();
        buf = get_token_text();
        if(buf==NULL)
        {
            printf("Error in add_word_const() on line=%d\n",line);
            return(-1);
        }

        if(get_token()!= K_CLOSE_PAREN)
        {
            printf("Error in add_word_const() on line=%d\n",line);
            return(-1);
        }
        if(get_token() != K_SEMI)
        {
            printf("syntax error on add_word_const() on line=%d\n",line);
            return(-1);
        }
        fill_in_next_op("EXTMOP_ADDWORD_CONST",NULL,NULL,buf,"0","0",NEED_NEXT);
        return(opIndex++); 
        break;
      case K_NEED_ID:
        if(get_token() != K_OPEN_PAREN)
        {
            printf("syntax error on need() on line=%d\n",line);
            return(-1);
        }
        if(get_token() != K_QUOTE)
        {
            printf("syntax error on need() on line=%d\n",line);
            return(-1);
        }
     
        buf = get_quoted_text();
       if(buf==NULL)
        {
            printf("syntax error on need() on line=%d\n",line);
            return(-1);
        }
        if(get_token() != K_CLOSE_PAREN)
        {
            printf("syntax error on need() on line=%d\n",line);
            return(-1);
        }
        if(get_token() != K_SEMI)
        {
            printf("syntax error on need() on line=%d\n",line);
            return(-1);
        }
        fill_in_next_op("EXTMOP_NEEDID",buf,NULL,"0","0","0",NEED_NEXT);
        return(opIndex++);
        break;
      case K_NEED_ID2:
        if(get_token() != K_OPEN_PAREN)
        {
            printf("syntax error on need_id2() on line=%d\n",line);
            return(-1);
        }
        if(get_token() != K_QUOTE)
        {
            printf("syntax error on need_id2() on line=%d\n",line);
            return(-1);
        }
        buf = get_quoted_text();
       if(buf==NULL)
        {
            printf("syntax error on need_id2() on line=%d\n",line);
            return(-1);
        }
        if(get_token() != K_COMMA)
        {
            printf("syntax error on need_id2() on line=%d\n",line);
            return(-1);
        }
        if(get_token() != K_QUOTE)
        {
            printf("syntax error on need_id2() on line=%d\n",line);
            return(-1);
        }
        strcpy(save_buf,buf);/* gets overwritten by next call*/
        buf2 = get_quoted_text();
        if(buf2==NULL)
        {
            printf("Error processing need_id2 on line=%d\n",line);
            return(-1);
        }
        if(get_token() != K_CLOSE_PAREN)
        {
            printf("syntax error on need() on line=%d\n",line);
            return(-1);
        }
        if(get_token() != K_SEMI)
        {
            printf("syntax error on need() on line=%d\n",line);
            return(-1);
        }
        fill_in_next_op("EXTMOP_NEEDID2",save_buf,buf2,"0","0","0",NEED_NEXT);
        return(opIndex++);
        break;
      case K_NEED:
        if(get_token() != K_OPEN_PAREN)
        {
            printf("syntax error on need() on line=%d\n",line);
            return(-1);
        }
        get_token(); 
        buf = get_token_text();
        if(buf==NULL)
        {
            printf("syntax error on need() on line=%d\n",line);
            return(-1);
        }
        for(i=0; i<EXTM_NUM_TOKENS-1; i++)
        {
            if( (strcmp(buf,cadence_token_text[i]) ==0) )
                i = EXTM_NUM_TOKENS-1;
            else if(i==EXTM_NUM_TOKENS-2)/* Last token*/
            {
                printf("incorrect need() token on line=%d\n",line);
                return(-1);
            }
        }
        if(get_token() != K_CLOSE_PAREN)
        {
            printf("syntax error on need() on line=%d\n",line);
            return(-1);
        }
        if(get_token() != K_SEMI)
        {
            printf("syntax error on need() on line=%d\n",line);
            return(-1);
        }
        fill_in_next_op("EXTMOP_NEED",NULL,NULL,"0",buf,"0",NEED_NEXT);
        return(opIndex++);
        break;
      case K_ERROR:
        if(get_token() != K_OPEN_PAREN)
        {
            printf("syntax error on error(1) on line=%d\n",line);
            return(-1);
        }
        if(get_token() != K_QUOTE)
        {
            printf("syntax error on error(2) on line=%d\n",line);
            return(-1);
        }
        buf = get_quoted_text();
        if(buf==NULL)
        {
            printf("syntax error on error(3) on line=%d\n",line);
            return(-1);
        }
        if(get_token() != K_CLOSE_PAREN)
        {
            printf("syntax error on error(5) on line=%d\n",line);
            return(-1);
        }
        if(get_token() != K_SEMI)
        {
            printf("syntax error on error(6) on line=%d\n",line);
            return(-1);
        }
        fill_in_next_op("EXTMOP_ERROR",buf,NULL,"0","0","0",NEED_NEXT);
        return(opIndex++);
        break;
      case K_GETCHANS1:
        if(!get_func_call_wargs("EXTMOP_GETCHANS1"))
            return(opIndex++);
        else
            return(-1);
        break;
      case K_GETCHANS2:
        if(!get_func_call_wargs("EXTMOP_GETCHANS2"))
            return(opIndex++);
        else
            return(-1);
        break;
#ifdef BOB
      case K_VAR0:
        sprintf(var_buf,"%d",0);
        var =var_buf; 
      case K_VAR1:
        if(var==NULL)
        {
            sprintf(var_buf,"%d",1);
            var =var_buf; 
        }
      case K_VAR2:
        if(var==NULL)
        {
            sprintf(var_buf,"%d",2);
            var =var_buf; 
        }
      case K_VAR3:
        if(var==NULL)
        {
            sprintf(var_buf,"%d",3);
            var =var_buf; 
        }
      case K_VAR4:
        if(var==NULL)
        {
            sprintf(var_buf,"%d",4);
            var =var_buf; 
        }
      case K_VAR5:
        if(var==NULL)
        {
            sprintf(var_buf,"%d",5);
            var =var_buf; 
        }
      case K_VAR6:
        if(var==NULL)
        {
            sprintf(var_buf,"%d",6);
            var =var_buf; 
        }
      case K_VAR7:
        if(var==NULL)
        {
            sprintf(var_buf,"%d",7);
            var =var_buf; 
        }
      case K_VAR8:
        if(var==NULL)
        {
            sprintf(var_buf,"%d",8);
            var =var_buf; 
        }
      case K_VAR9:
        if(var==NULL)
        {
            sprintf(var_buf,"%d",9);
            var =var_buf; 
        }

        save_token =get_token(); 
        if( (save_token!= K_EQ) && (save_token!=K_OR_EQ) &&
            (save_token!=K_AND_EQ) )
        {
            printf("Bad assignment on line=%d\n",line);
            return(-1);
        }
        get_token();
        buf = get_token_text();
        if(buf==NULL)
        {
            printf("Error in assignment on line=%d\n",line);
            return(-1);
        }
        if(get_token() != K_SEMI)
        {
            printf("flag statement not terminated with ; on line= %d\n",line);
            return(-1);
        }
        if(save_token==K_EQ)
            fill_in_next_op("EXTMOP_VAR",NULL,NULL,"0",var_buf,buf,NEED_NEXT);
        if(save_token==K_OR_EQ)
            fill_in_next_op("EXTMOP_VAR_OR",NULL,NULL,"0",var_buf,buf,NEED_NEXT);
        else
            fill_in_next_op("EXTMOP_VAR_AND",NULL,NULL,"0",var_buf,buf,NEED_NEXT);
        return(opIndex++);
        break;
#endif
      case K_VAR0:
      case K_VAR1:
      case K_VAR2:
      case K_VAR3:
      case K_VAR4:
      case K_VAR5:
      case K_VAR6:
      case K_VAR7:
      case K_VAR8:
      case K_VAR9:
        return(do_var(token));
        break;
        
      default:
        printf("Bad assignment on line%d\n",line);
        sts =-1;
        break;
    }
    return(sts);        
}

int get_if_condition(int if_or_else)
{
    int token, i;
    char * buf, * buf2;
    char save_buf[100];
    char var_buf[10];
    char  * var =NULL;

    token = get_token();
    if(token!=K_OPEN_PAREN)
    {
        printf("Error processing if statement on line=%d\n",line);
        return(-1);
    }
    token = get_token();

    if( (token>= K_VAR0) && (token<=K_VAR9))
    {
        switch(token)
        {
          case K_VAR0:
            sprintf(var_buf,"%d",0);
            break;
          case K_VAR1:
            sprintf(var_buf,"%d",1);
            break;
          case K_VAR2:
            sprintf(var_buf,"%d",2);
            break;
          case K_VAR3:
            sprintf(var_buf,"%d",3);
            break;
          case K_VAR4:
            sprintf(var_buf,"%d",4);
            break;
          case K_VAR5:
            sprintf(var_buf,"%d",5);
            break;
          case K_VAR6:
            sprintf(var_buf,"%d",6);
            break;
          case K_VAR7:
            sprintf(var_buf,"%d",7);
            break;
          case K_VAR8:
            sprintf(var_buf,"%d",8);
            break;
          case K_VAR9:
            sprintf(var_buf,"%d",9);
            break;
        }

        if(get_token()!= K_EQ)
        {
            printf("Bad condition on if var on line=%d\n",line);
            return(-1);
        }
        if(get_token()!= K_EQ)
        {
            printf("Bad condition on if var on line=%d\n",line);
            return(-1);
        }
        get_token();
        buf = get_token_text();
        if(buf==NULL)
        {
            printf("Error in condition on line=%d\n",line);
            return(-1);
        }
        if(get_token()!= K_CLOSE_PAREN)
        {
            printf("Bad condition on if var on line=%d\n",line);
            return(-1);
        }
        if(if_or_else==0)
            fill_in_next_op("EXTMOP_IF_VAR",NULL,NULL,"0",var_buf,buf,NEED_BOTH);
        else
            fill_in_next_op("EXTMOP_ELSEIF_VAR",NULL,NULL,"0",var_buf,buf,NEED_BOTH);
        return(opIndex++);
            
    }
    else if(token == K_TYPE)
    {
        if(get_token()!= K_EQ)
        {
            printf("Bad condition on if type on line=%d\n",line);
            return(-1);
        }
        if(get_token()!= K_EQ)
        {
            printf("Bad condition on if type on line=%d\n",line);
            return(-1);
        }
        get_token();
        buf = get_token_text();
        if(buf==NULL)
        {
            printf("Error in condition on line=%d\n",line);
            return(-1);
        }
        for(i=0; i<EXTM_LAST_SINGLE_TYPE; i++)
        {
            if( (strcmp(buf,type_text[i]) ==0) )
                i = EXTM_LAST_SINGLE_TYPE;
            else if(i==EXTM_LAST_SINGLE_TYPE-1)/* Last type*/
            {
                printf("incorrect type on line=%d\n",line);
                return(-1);
            }
        }
         if(get_token()!= K_CLOSE_PAREN)
        {
            printf("Bad condition on if type on line=%d\n",line);
            return(-1);
        }
        if(if_or_else==0)
            fill_in_next_op("EXTMOP_IF_TYPE",NULL,NULL,"0",buf,"0",NEED_BOTH);
        else
            fill_in_next_op("EXTMOP_ELSEIF_TYPE",NULL,NULL,"0",buf,"0",NEED_BOTH);
        return(opIndex++);
            
    }
    else if(token == K_SIZE)
    {
        if(get_token()!= K_EQ)
        {
            printf("Bad condition on if type on line=%d\n",line);
            return(-1);
        }
        if(get_token()!= K_EQ)
        {
            printf("Bad condition on if type on line=%d\n",line);
            return(-1);
        }
        get_token();
        buf = get_token_text();
        if(buf==NULL)
        {
            printf("Error in condition on line=%d\n",line);
            return(-1);
        }
        for(i=0; i<EXTM_LAST_SIZE-EXTM_SIZE_SCALAR; i++)
        {
            if( (strcmp(buf,size_text[i]) ==0) )
                i = EXTM_LAST_SIZE;
            else if(i==EXTM_LAST_SIZE-1)/* Last type*/
            {
                printf("incorrect type on line=%d\n",line);
                return(-1);
            }
        }
         if(get_token()!= K_CLOSE_PAREN)
        {
            printf("Bad condition on if type on line=%d\n",line);
            return(-1);
        }
        if(if_or_else==0)
            fill_in_next_op("EXTMOP_IF_SIZE",NULL,NULL,"0",buf,"0",NEED_BOTH);
        else
            fill_in_next_op("EXTMOP_ELSEIF_SIZE",NULL,NULL,"0",buf,"0",NEED_BOTH);
        return(opIndex++);
            
    }
    else if(token==K_FOUND_ID)
    {
        if(get_token()!=K_OPEN_PAREN)
        {
            printf("Error processing if statement on line=%d\n",line);
            return(-1);
        }
        if(get_token()!=K_QUOTE)
        {
            printf("Error processing if statement on line=%d\n",line);
            return(-1);
        }
        buf = get_quoted_text();
        if(buf==NULL)
        {
            printf("Error processing if statement on line=%d\n",line);
            return(-1);
        }
        if(get_token()!=K_CLOSE_PAREN)
        {
            printf("Error processing if statement on line=%d\n",line);
            return(-1);
        }
        if(get_token()!=K_CLOSE_PAREN)
        {
            printf("Error processing if statement on line=%d\n",line);
            return(-1);
        }
        if(if_or_else==0)
            fill_in_next_op("EXTMOP_IF_FOUNDID",buf,NULL,"0","0","0",NEED_BOTH);
        else
            fill_in_next_op("EXTMOP_ELSEIF_FOUNDID",buf,NULL,"0","0","0",NEED_BOTH);
        return(opIndex++);
        
    }
    else if(token==K_FOUND_ID2)
    {
        if(get_token()!=K_OPEN_PAREN)
        {
            printf("Error processing if statement on line=%d\n",line);
            return(-1);
        }
        if(get_token()!=K_QUOTE)
        {
            printf("Error processing if statement on line=%d\n",line);
            return(-1);
        }
        buf = get_quoted_text();
        if(buf==NULL)
        {
            printf("Error processing if statement on line=%d\n",line);
            return(-1);
        }
        if(get_token()!=K_COMMA)
        {
            printf("Error processing if statement on line=%d\n",line);
            return(-1);
        }
       if(get_token()!=K_QUOTE)
        {
            printf("Error processing if statement on line=%d\n",line);
            return(-1);
        }
       strcpy(save_buf,buf);/*Gets overwritten by next call */
       buf2 = get_quoted_text();
        if(buf2==NULL)
        {
            printf("Error processing if statement on line=%d\n",line);
            return(-1);
        }
        if(get_token()!=K_CLOSE_PAREN)
        {
            printf("Error processing if statement on line=%d\n",line);
            return(-1);
        }
        if(get_token()!=K_CLOSE_PAREN)
        {
            printf("Error processing if statement on line=%d\n",line);
            return(-1);
        }
        if(if_or_else==0)
            fill_in_next_op("EXTMOP_IF_FOUNDID2",save_buf,buf2,"0","0","0",NEED_BOTH);
        else
            fill_in_next_op("EXTMOP_ELSEIF_FOUNDID2",save_buf,buf2,"0","0","0",NEED_BOTH);
        return(opIndex++);
        
    }

    else if(token==K_TMID)
    {
        if(get_token()!=K_OPEN_PAREN)
        {
            printf("Error processing if statement on line=%d\n",line);
            return(-1);
        }
        buf = get_token_text();
        if(buf==NULL)
        {
            printf("Error processing if statement on line=%d\n",line);
            return(-1);
        }
        if(get_token()!=K_CLOSE_PAREN)
        {
            printf("Error processing if statement on line=%d\n",line);
            return(-1);
        }
        if(get_token()!=K_CLOSE_PAREN)
        {
            printf("Error processing if statement on line=%d\n",line);
            return(-1);
        }
        if(if_or_else==0)
            fill_in_next_op("EXTMOP_IF_TMID",NULL,NULL,"0",buf,"0",NEED_BOTH);
        else
            fill_in_next_op("EXTMOP_ELSEIF_TMID",NULL,NULL,"0",buf,"0",NEED_BOTH);
        return(opIndex++);
        
     }
    else if(token==K_FOUND)
    {
        if(get_token()!=K_OPEN_PAREN)
        {
            printf("Error processing if statement on line=%d\n",line);
            return(-1);
        }
        buf = get_token_text();
        if(buf==NULL)
        {
            printf("Error processing if statement on line=%d\n",line);
            return(-1);
        }
        for(i=0; i<EXTM_NUM_TOKENS-1; i++)
        {
            if( (strcmp(buf,cadence_token_text[i]) ==0) )
                i = EXTM_NUM_TOKENS-1;
            else if(i==EXTM_NUM_TOKENS-2)/* Last token*/
            {
                printf("incorrect need() token on line=%d\n",line);
                return(-1);
            }
        }
        if(get_token()!=K_CLOSE_PAREN)
        {
            printf("Error processing if statement on line=%d\n",line);
            return(-1);
        }
        if(get_token()!=K_CLOSE_PAREN)
        {
            printf("Error processing if statement on line=%d\n",line);
            return(-1);
        }
        if(if_or_else==0)
            fill_in_next_op("EXTMOP_IF_FOUND",NULL,NULL,"0",buf,"0",NEED_BOTH);
        else
            fill_in_next_op("EXTMOP_ELSEIF_FOUND",NULL,NULL,"0",buf,"0",NEED_BOTH);
        return(opIndex++);
    }
    else
    {
        printf("Error processing if statement on line=%d\n",line);
        return(-1);
    }
        
}

#define STACK_SIZE 200
int stack[STACK_SIZE];
int stack_index = 0;
int push(int in)
{
    stack[stack_index++] = in;
    if(stack_index==STACK_SIZE)
    {
        printf("Stack exceeded\n");
        return(-1);
    }
    else
        return(0);
}
int pop(void)
{
    if(stack_index==0)
        return(0);
    else
        return(stack[--stack_index]);
}

int if_stack[STACK_SIZE];
int if_stack_index=0;

int push_if(void)
{
    if_stack[if_stack_index++]=need_endifs_on_stack;
    need_endifs_on_stack = 0;
    if_stack[if_stack_index++]=state;
    if_stack[if_stack_index++]=current_if_stmt;
    if_stack[if_stack_index++]=first_pass;
    current_if_stmt=-1;
    if_stack[if_stack_index++]=previous_index;
    ifs_on_stack++;
    return(0);
}
void pop_if(void)
{
    previous_index       =  if_stack[--if_stack_index];
    first_pass =if_stack[--if_stack_index];
    current_if_stmt       = if_stack[--if_stack_index];
    state                = if_stack[--if_stack_index];
    need_endifs_on_stack = if_stack[--if_stack_index];
    ifs_on_stack--;
}

void link_to_nextop(int link_to, int this_index)
{
    if(link_to >= 0 && operation[link_to].flag&NEED_NEXT)
    {
        operation[link_to].next_index = this_index;
        operation[link_to].flag      &=~NEED_NEXT;
    }
}
void link_to_endop(int link_to, int this_index)
{
    if(link_to >= 0 && operation[link_to].flag&NEED_END)
    {
        operation[link_to].end_index =this_index;
        operation[link_to].flag      &=~NEED_END;
    }
}
    
void fill_in_next_op(const char * op, char * buf, char * buf2, const char* ap_flg, const char* var1, const char* var2,int flags)
{
    strcpy(operation[opIndex].op,op);
    if(buf==NULL)
        strcpy(operation[opIndex].buf,"\"" "\"");
    else
    {
        strcpy(operation[opIndex].buf,"\"");
        strcat(operation[opIndex].buf,buf);
        strcat(operation[opIndex].buf,"\"");
    }
    if(buf2==NULL)
        strcpy(operation[opIndex].buf2,"\"" "\"");
    else
    {
        strcpy(operation[opIndex].buf2,"\"");
        strcat(operation[opIndex].buf2,buf2);
        strcat(operation[opIndex].buf2,"\"");
    }
    strcpy(operation[opIndex].ap_flg,ap_flg);
    strcpy(operation[opIndex].val1,var1);
    strcpy(operation[opIndex].val2,var2);
    operation[opIndex].flag        = flags;
    operation[opIndex].next_index  =-1; 
    operation[opIndex].end_index  =-1; 
    operation[opIndex].print_level = nested_level;
}

void link_to_stack(int next)
{
    int temp;

    while(need_endifs_on_stack)
    {
        temp =pop();
        if (temp >= 0)
        {
            link_to_nextop(temp,next);
            link_to_endop(temp, next);
        }
        need_endifs_on_stack--;
    }
}

int do_var(int token)
{
    char var_buf[10], var_buf2[10];
    char * buf =NULL; 
    int save_token, save_token2;
    bool var_eq_var_flag =1; 

    switch(token)
    {
      case K_VAR0:
        sprintf(var_buf,"%d",0);
        break;
      case K_VAR1:
        sprintf(var_buf,"%d",1);
        break;
      case K_VAR2:
        sprintf(var_buf,"%d",2);
        break;
      case K_VAR3:
        sprintf(var_buf,"%d",3);
        break;
      case K_VAR4:
        sprintf(var_buf,"%d",4);
        break;
      case K_VAR5:
        sprintf(var_buf,"%d",5);
        break;
      case K_VAR6:
        sprintf(var_buf,"%d",6);
        break;
      case K_VAR7:
        sprintf(var_buf,"%d",7);
        break;
      case K_VAR8:
        sprintf(var_buf,"%d",8);
        break;
      case K_VAR9:
        sprintf(var_buf,"%d",9);
        break;
    }

    save_token =get_token();
    
    if( (save_token!= K_EQ) && (save_token!=K_OR_EQ) &&
        (save_token!=K_AND_EQ) )
    {
        printf("Bad assignment on line=%d\n",line);
        return(-1);
    }
    save_token2 =get_token();

    switch(save_token2)
    {
      case K_VAR0:
        sprintf(var_buf2,"%d",0);
        break;
      case K_VAR1:
        sprintf(var_buf2,"%d",1);
        break;
      case K_VAR2:
        sprintf(var_buf2,"%d",2);
        break;
      case K_VAR3:
        sprintf(var_buf2,"%d",3);
        break;
      case K_VAR4:
        sprintf(var_buf2,"%d",4);
        break;
      case K_VAR5:
        sprintf(var_buf2,"%d",5);
        break;
      case K_VAR6:
        sprintf(var_buf2,"%d",6);
        break;
      case K_VAR7:
        sprintf(var_buf2,"%d",7);
        break;
      case K_VAR8:
        sprintf(var_buf2,"%d",8);
        break;
      case K_VAR9:
        sprintf(var_buf2,"%d",9); 
        break;
      default:
        var_eq_var_flag =0;
        break;
    }

    if(!var_eq_var_flag)
    {
        buf     = get_token_text();
        if(buf==NULL)
        {
            printf("Error in assignment on line=%d\n",line);
            return(-1);
        }
        if(get_token() != K_SEMI)
        {
            printf("flag statement not terminated with ; on line= %d\n",line);
            return(-1);
        }
        if(save_token==K_EQ)
            fill_in_next_op("EXTMOP_VAR",NULL,NULL,"0",var_buf,buf,NEED_NEXT);
        else if(save_token==K_OR_EQ)
            fill_in_next_op("EXTMOP_VAR_OR",NULL,NULL,"0",var_buf,buf,NEED_NEXT);
        else
            fill_in_next_op("EXTMOP_VAR_AND",NULL,NULL,"0",var_buf,buf,NEED_NEXT);
        return(opIndex++);
    }
    else
    {
        if(save_token !=K_EQ)
        {
            printf("Error in assignment on line=%d\n",line);
            return(-1);
        }
        if(get_token() != K_SEMI)
        {
            printf("var statement not terminated with ; on line= %d\n",line);
            return(-1);
        }
        fill_in_next_op("EXTMOP_VAR_EQ_VAR",NULL,NULL,"0",var_buf,var_buf2,NEED_NEXT);
        return(opIndex++);
    }    
}
