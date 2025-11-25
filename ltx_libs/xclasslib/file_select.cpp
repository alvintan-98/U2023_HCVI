#include <sys/param.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>
#include <sys/stat.h>
#include <Xm/Xm.h>
#include <Xm/FileSBP.h>


#include <Xm/Text.h>

#include <file_select.hxx>
#include <Xm/SelectioB.h>

#define BUFSZ 2048
#define CMD_SZ 	      256	

static char *  getCommandString(char *pattern) ;
static int getFileNames(char *);
static void constructCommand();
static void my_search_proc(Widget widget , XtPointer *search_data);
static void (*default_file_search_proc)(Widget fs,XmFileSelectionBoxCallbackStruct* input) = NULL;
static int createListCommand(char * input);
static int removePathFromFileName(char *buf);


static void (*motif_qualify_data_proc)(Widget fs,
                                       XmFileSelectionBoxCallbackStruct* input,
                                       XmFileSelectionBoxCallbackStruct* output);


static char file_name_buf[BUFSZ];
static char cmd_prefix[CMD_SZ];
static char cmd_str[BUFSZ];

static XmString * file_names;
static int num_of_files = 0;

static char   list_command[CMD_SZ][CMD_SZ];
static int num_commands = 0;

static char *list_tokens[BUFSZ];
static int num_tokens = 0;



static void qualify_data_proc(Widget fs, XmFileSelectionBoxCallbackStruct* input, 
                              XmFileSelectionBoxCallbackStruct* output)
{
    char* dir;

    if (!XmStringGetLtoR((input->dir)? input->dir : input->mask,
                         XmSTRING_DEFAULT_CHARSET, &dir))
    {
        motif_qualify_data_proc(fs, input, output);
        return;
    }
    
    if (*dir == '$')
    {
        char buf[MAXPATHLEN];
        char* env;

        char* slash = strchr(dir, '/');
        if (slash)
        {
            strncpy(buf, dir, sizeof(buf));
            buf[slash-dir] = '\0';
            env = getenv(buf+1);
        }
        else
            env = getenv(dir+1);

        if (env)
        {
            strncpy(buf, env, MAXPATHLEN);
            if (slash)
                strcat(buf, slash);

            if (buf[strlen(buf)-1] != '/')
            {
                strcat(buf,"/");
            }

            XmString dir_string = XmStringCreateSimple(buf);
            int len = XmStringLength(dir_string);
            
            if (!input->dir)
            {
                if (input->mask)
                    XmStringFree(input->mask);
                input->mask = XmStringCopy(dir_string);
                input->mask_length = len;
            }
            if (input->dir)
                XmStringFree(input->dir);
            input->dir = dir_string;
            input->dir_length = len;
        }
    }

    XtFree(dir);
    motif_qualify_data_proc(fs, input, output);
}

extern void dummy_cb (Widget w, XtPointer client_data, XtPointer call_data);

Widget CreateFileSelectionDialog(Widget parent, const char* classname,
                                 XtCallbackProc cb_proc,
                                 XtPointer client_data,
                                 Boolean use_new_search_proc,
                                 Boolean auto_resize)  //LTXun18146 -phu
{
    Widget w = XmCreateFileSelectionDialog(parent, const_cast<char*>(classname), NULL, 0);
    XtUnmanageChild(XmSelectionBoxGetChild(w, XmDIALOG_HELP_BUTTON));

    //LTXun18146
    if(auto_resize) 
        XtVaSetValues(w, XmNresizePolicy, XmRESIZE_GROW, NULL);  
    else
        XtVaSetValues(w, XmNresizePolicy, XmRESIZE_NONE, NULL);
        
    //This is a work-around fix for Xmotif bug as reported in LTXun18146
    Widget fileSelector = XmFileSelectionBoxGetChild(w, XmDIALOG_LIST);
    XtVaSetValues(fileSelector, XmNscrollBarDisplayPolicy, XmSTATIC, NULL);
    
    XtAddCallback(w, XmNokCallback, cb_proc, client_data);
    XtAddCallback(w, XmNcancelCallback, cb_proc, client_data);
    setFileSelectOkSensitive(w, True);

    if (!motif_qualify_data_proc)
        XtVaGetValues(w, XmNqualifySearchDataProc, &motif_qualify_data_proc, NULL);

    XtVaSetValues(w, XmNqualifySearchDataProc, qualify_data_proc, NULL);

    if(use_new_search_proc)   //LTXun18146 -phu
    {
        if(!default_file_search_proc)
            XtVaGetValues(w,XmNfileSearchProc,&default_file_search_proc,NULL);
        
        XtVaSetValues(w,XmNfileSearchProc,my_search_proc,NULL);
    }
    
	// We need to register this callback so that the GUI recorder can capture
    // the user edits to the filter and dir mask:
    XtAddCallback (FS_FilterText(w), XmNvalueChangedCallback, dummy_cb, NULL);   
    XtAddCallback (FS_DirText(w), XmNvalueChangedCallback, dummy_cb, NULL);   
    
    return w;
}

static void file_select_ok_sensitive(Widget w, XtPointer ok, XtPointer)
{
    XtSetSensitive((Widget) ok,
                   (Boolean) ((XmTextGetLastPosition(w) > 0)));
}

void setFileSelectOkSensitive(Widget fs, Boolean init)
{
    Widget text = XmFileSelectionBoxGetChild(fs, XmDIALOG_TEXT);
    Widget ok = XmFileSelectionBoxGetChild(fs, XmDIALOG_OK_BUTTON);
    if (init)
        XtAddCallback(text, XmNvalueChangedCallback,
                      (XtCallbackProc) file_select_ok_sensitive,
                      (XtPointer) ok);
    file_select_ok_sensitive(text, (XtPointer) ok, NULL);
}



static void my_search_proc(Widget widget , XtPointer *search_data)
{
	char *mask ;
	char *ptr_cmd_str = NULL;

	int num =0 ;
	int ret = 0;

	XmFileSelectionBoxCallbackStruct *cbs = (XmFileSelectionBoxCallbackStruct *) search_data;
	
	XmStringGetLtoR(cbs->mask,XmFONTLIST_DEFAULT_TAG , &mask);
	
	ptr_cmd_str = getCommandString(mask);


	if(ptr_cmd_str == NULL) {
		default_file_search_proc(widget , (XmFileSelectionBoxCallbackStruct *)search_data);
		return ;
	
	}

	ret = getFileNames(ptr_cmd_str);

	if(ret == 0) {
		default_file_search_proc(widget , (XmFileSelectionBoxCallbackStruct *)search_data);
		return ;
	} 
	

	num = num_of_files;
	if(num) {

		XtVaSetValues(widget , 
			XmNfileListItems , file_names , 
                        XmNfileListItemCount , num ,  
			XmNlistUpdated  , True ,
			NULL) ;

		while(num > 0)
			XmStringFree (file_names[--num]);


		free(file_names);
	
	}else  {
		XtVaSetValues(widget ,
				XmNfileListItems , NULL,
				XmNfileListItemCount , 0 ,
				XmNlistUpdated  , True ,
				NULL) ;
	}


	XtFree(mask);

}

static char *  getCommandString(char *pattern) {

        char buf_str[BUFSZ];
        int i = 0;
	//int ret = 0;

        memset(buf_str,0,sizeof(buf_str));
        memset(cmd_str,0,sizeof(cmd_str));

        if(pattern == NULL)
                return NULL ; // fail

        if(createListCommand(pattern)) {

                // succ

                for (i = 0 ; i <num_commands ; i++ ) {
                        size_t neededSpace = strlen(cmd_prefix) + strlen(list_command[i]) + 1;
                        if ((sizeof(buf_str) - strlen(buf_str)) > neededSpace)
                        {
                            strcat(buf_str,cmd_prefix);
                            strcat(buf_str,list_command[i]);
                            strcat(buf_str," ");
                        }

                }

                snprintf(cmd_str, sizeof(cmd_str), "/bin/ls -Lpd %s 2>/dev/null", buf_str);

                return cmd_str ;

        } else {
                // fail
                return NULL;

        }

}



static int getFileNames(char *str) {

        FILE *pp ;
        char buf[BUFSZ];
        char *p = NULL;
        int i = 0;

        if(str == NULL)  {

		printf("getFileNames:str = NULL  failed\n");
                return 0;  // Fail , invalid string for pipe command.
	}

        if(!(pp = popen(str,"r")))  {
		printf("getFileNames:popen  failed\n");
                return 0;   // failed to open pipe .
	}

	//Get the number of files to allocate memory 

	while(fgets(buf , sizeof buf,pp))
		i++;

        num_of_files = i; 
	pclose(pp) ;

	if(NULL == (file_names =  (XmString *) malloc(num_of_files * sizeof(XmString)))) {
		printf("getFilenames : malloc Failed\n");
		return 0;
	}



        if(!(pp = popen(str,"r")))  {
		printf("getFileNames:popen  failed\n");
                return 0;   // failed to open pipe .
	}

	i =0 ;
        while(fgets(buf , sizeof buf,pp)) {
                if((p = (char *)index(buf,'\n')))
                        *p = 0;


		
		if( 0== removePathFromFileName(buf)) {
			return 0;
		}
                if (strlen(file_name_buf) > 0) {
                        file_names[i] = XmStringCreateLocalized(file_name_buf);
                        i++;
                }
        }
        		       
        num_of_files = i; 
	pclose(pp);
	 
	return 1;      // Success

}




static int createListCommand(char *input) {

        const char *delimiters = "(|)" ;
        char *token = NULL;
        //char *beg = NULL;
        char *ptr = NULL;
        char *ptr1 = NULL;

        int i = 0;
        int pos = 0;
        int pfix = 0;



        if((ptr= strchr(input,'(')) == NULL || (ptr1 = strchr(input,')')) ==NULL ) {
                // not a expression  , failure .
                return 0;

        }

        //beg = input;
        pos = ptr - input;

        char* l;
        token = strtok_r(input , delimiters, &l);

        if(pos > 0) {
                strncpy(cmd_prefix , token, sizeof(cmd_prefix));
                pfix = 1;
        }
        else  {
                strncpy(cmd_prefix,"", sizeof(cmd_prefix));
                pfix = 0;

        }


        while (1) {

                if( i == 0 && pfix == 1) {
                        pfix = 0 ;
                        token = strtok_r(NULL , delimiters, &l);
                        continue;
                }

                if(token !=NULL)  {
                        list_tokens[i] = token ;
                        i++ ;

                } else {

                        break;
                }

                token = strtok_r(NULL , delimiters, &l);

        }

        num_tokens = i ;

        constructCommand();

        return 1;   //Sucess

}


static void constructCommand() {

        char sub_command[CMD_SZ];
        char tokbuf[CMD_SZ];
        char prefix[CMD_SZ];

        char *ptr = NULL;
        //char *beg = NULL;

        int i = 0;
        int j = 0;
        int k = 0;
        int pos = 0;
        int tok_len = 0;
        int prefix_len = 0;

        // Process each token  to look for subcommand .
        // applicable for  ev[ac]  type of filters .

        for (i = 0 ; i < num_tokens ; i++ ) {

                strncpy(tokbuf , list_tokens[i], sizeof(tokbuf));


                if((ptr= strchr(tokbuf,'[')) == NULL) {
                        strncpy(list_command[j],tokbuf, sizeof(list_command[j]));
                        j++ ;

                }else {

                        //beg = tokbuf ;
                        pos = ptr - tokbuf;

                        strncpy(prefix,tokbuf , pos);
                        prefix_len = pos;
                        prefix[pos] = '\0';

                        tok_len = strlen(tokbuf);

                        for (k = pos+1 ; k < tok_len-1 ; k++ ) {

                                strncpy(sub_command , prefix, sizeof(sub_command));
                                sub_command[prefix_len] = tokbuf[k];
                                sub_command[prefix_len+1] = '\0';

                                strncpy(list_command[j] , sub_command, sizeof(list_command[j]));
                                j++ ;

                        }

                }
        }
        num_commands = j;

}


static int removePathFromFileName(char *buf) {

	char *ptr = NULL;
	if(NULL ==(ptr = strrchr(buf , '/'))) {
		return 0;
	}
	++ptr ;

	strncpy(file_name_buf,ptr, sizeof(file_name_buf));
	return 1;
}

//
// Local Variables:
// c-file-style: "envision"
// End:
//

