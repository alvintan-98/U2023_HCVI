//
// Copyright (C) Trillium A Division of LTX 1999
//               ALL RIGHTS RESERVED
//
// Author: Jim Panopulos
// Module: errorLib.cxx
// Created: Jun 04, 1999
// Description:
//  This file contains code that is in libexec so errorTool can be 
//  built stad alone.
//


#include <pwd.h>
#include <unistd.h>
#include <stdlib.h>
#include <Xm/FileSB.h>
#include <Xm/SelectioB.h>
#include <primitives.h>
#include <tr_error_handler.h>
#include <signal.h>
#include <errno.h>


// ********************************************************************
// expand_tilde  ( formerly process_mask_string() )                        
// Purpose: process the mask string for ~                 
// ********************************************************************
char *expand_tilde ( char *name )
{
    TR_DEBUG1 ( UI_SUPPORT, BIT_2, 0, "ENTER expand_tilde(%s)", name);
    static char tmpbuf [PATH_MAX];   // BB 8/96 -made this static since we're returning it
    tmpbuf [0] = '\0';
    
    if ( name != NULL )
    {
        //char buf [PATH_MAX];    
        //char filename [PATH_MAX]; 
        FILE *expand = NULL;
        char *end_string = NULL;
        char *rval = NULL;
        //buf [0] = '\0';
        //filename [0] = '\0';
       
        // expand ~/
        if ( ( (strlen(name) > 1) && (name[0] == '~') && (name[1] == '/') ) ||
             ( (strlen(name) == 1) && (name[0] == '~') ) )
        {
            char *tmpchar = NULL;
            /* MMC 2/28/94 - cast from uid_t to int */
            char buf_passw[1024];
            int rc;
            struct passwd password;
            struct passwd *wd = NULL;

            rc = getpwuid_r(getuid(), &password, buf_passw, 1024, &wd);

            if (wd == NULL)
            {
                if (rc != 0)
                    errno = rc;
                strcpy (tmpbuf, name);
                return (tmpbuf ); // return input on failure...
            }
            if (strlen(name) > 1)
            {
                tmpchar = &name[1];
                if ((strlen(wd->pw_dir) + strlen(tmpchar)) > PATH_MAX)
                {
                    strcpy (tmpbuf, name);
                    return (tmpbuf ); // return input on failure...
                }
                sprintf (tmpbuf, "%s%s", EV_NS(wd->pw_dir), EV_NS(tmpchar));
            }
            else strcpy (tmpbuf, wd->pw_dir);
            TR_DEBUG1 ( UI_SUPPORT, BIT_2, 0, 
                        "expand_tilde(): tmpbuf = %s", tmpbuf);
            return ( tmpbuf );
        }
        else if (name[0] == '~')   // expand ~
        {
            char username[PATH_MAX];
            int ii = 1;
            memset(username,0,sizeof(username));
            while ((name[ii] != '/') && (ii < strlen(name)))
            {
                username[ii-1] = name[ii];
                ii++;
            }
            char buf_passw[1024];
            //int rc;
            struct passwd password;
            struct passwd *wd;

            /*rc =*/ getpwnam_r(username, &password, buf_passw, 1024, &wd);
            if (wd != NULL)
            {
                char *tmpchar = NULL;
                tmpchar = &name[ii];
                if ( (strlen(wd->pw_dir) + strlen (tmpchar) ) > PATH_MAX )
                {
                    strcpy (tmpbuf, name);
                    return (tmpbuf ); // return input on failure...
                }
                sprintf(tmpbuf, "%s%s", EV_NS(wd->pw_dir), EV_NS(tmpchar));
            }
            else
            {
                strcpy (tmpbuf, name);
                return (tmpbuf ); // return input on failure...
            }
            TR_DEBUG1 ( UI_SUPPORT, BIT_2, 0, 
                        "expand_tilde(): tmpbuf = %s", tmpbuf);
            return ( tmpbuf );
        }
        else // no tildes are present, return same string
        {
            strcpy (tmpbuf, name);
            return ( tmpbuf );
        }
    }
    else // input was NULL, return the same thing
        return ( NULL );
    // expand $ support removed, bob has a better way...
}


char *
evm_parse_fullname(const char *str)
{
    int cnt = 0;
    char *tmp = NULL;
    char *env = NULL;
    static char fullname[PATH_MAX+1];
    
    TR_DEBUG1 ( UI_SUPPORT, BIT_2, 0,  "evm_parse_fullname (%s)", str );
    if ( str != (char *) NULL)
    {
        for(cnt = 0; cnt < PATH_MAX && (*str != '\0') ; )
        {
            switch(*str)
            {
              case '$':
                str++;
                tmp = parse_nxtword(&str);
                if ((env = getenv(tmp)) != (char *) NULL)
                {
                    strncpy(&(fullname[cnt]),env, PATH_MAX - cnt - 1);
                    cnt = cnt + strlen(env);
                }
                else
                {
                    strcpy(&(fullname[cnt]),"$");
                    cnt += 1;
                    strcpy(&(fullname[cnt]),tmp);
                    cnt = cnt + strlen(tmp);
                }
                break;
              default:
                fullname[cnt++] = *(str++);
                break;
            }
        }
    }
    fullname[cnt] = '\0';
    return(&(fullname[0]));   
}



// this function will open a pipe to the shell and pass the string with
// the environment variable in it for evaluation.  Trailing '*'s are
// removed and trailing '/' are added to the expression if missing.
// The expression is checked for valid characters before passing onto
// the shell for evaluation. Now automatically expands '~' if present.
// (LTXtr05170 3-13-96 VG)
char *
evm_evaluate( char *name )
{
    char value[1024];
    static char evm_evaluate_buf[1024];

    TR_DEBUG1 ( UI_SUPPORT, BIT_2, 0,  "evm_evaluate(%s)", name);
    if ( name == NULL )
    {
        evm_evaluate_buf[0] = '\0';
        return( evm_evaluate_buf );
    }
    sprintf( value, "%s", EV_NS(expand_tilde ( name )) );  // added expand_tilde 3-13-96 VG
    if ( value[strlen(value)-1] == '*')
    {
        value[strlen(value)-1] = '\0';
    }
    sprintf( evm_evaluate_buf, "%s", EV_NS(evm_parse_fullname(value)) );
    if ( strlen( evm_evaluate_buf ) < 2 )
    {
        sprintf( evm_evaluate_buf, value );  // changed from 'name' to 'value'
    }
    return( evm_evaluate_buf );
}


// this function will check to see if the filter argument has a
// '$' in it. Now it checks for '~' also (LTXtr05170 3-13-96 VG)
int
evm_need_to_evaluate(const char *name)
{
    int i;
    int found=0;
    TR_DEBUG1 ( UI_SUPPORT, BIT_2, 0,  "evm_need_to_evaluate(%s)", name);
    
    if ( name == NULL ) return(found);
    
    for (i=0; i<strlen(name); i++)
    {
        if (name[i] == '$' || name[i] == '~' )
        {
            found = 1;
            break;
        }
    }
    return(found);
}



static void (*evm_search_proc)( Widget fs,
                                XmFileSelectionBoxCallbackStruct *cbs,
                                XmFileSelectionBoxCallbackStruct *cbs1 );



// this function checks to see if the filter has a '$' in it and
// if so passes it off to a function for evaluation.  The evaluated
// expression is then passed off to the default file selection box
// directory procedure.
void
evm_do_dirsearch(Widget fs, XmFileSelectionBoxCallbackStruct *cbs, 
                 XmFileSelectionBoxCallbackStruct *cbs1)
{
    char *name = NULL;
    char *new_name = NULL;
    XmString val = NULL;
    char buf[1024];
    Boolean string_OK;
    int mode = 0;

    if ( cbs->dir_length == 0 ) {
       string_OK = XmStringGetLtoR(cbs->mask, XmSTRING_DEFAULT_CHARSET, &name);
       mode = 0;
    }
    else {
       string_OK = XmStringGetLtoR(cbs->dir, XmSTRING_DEFAULT_CHARSET, &name);
       mode = 1;
    }
    
    if ( string_OK )
    {
        TR_DEBUG1 ( UI_SUPPORT, BIT_2, 0,  "evm_do_dirsearch (%s)", name);
        if ( evm_need_to_evaluate(name) )
        {
            new_name = evm_evaluate(name);
            sprintf( buf, new_name );
            if (buf[strlen(buf)-1] != '/')
            {
                strcat(buf,"/");
            }
            val = XmStringCreateSimple(buf); // this xmstring is not freed.
            cbs->dir = val;
            cbs->dir_length = strlen(buf);
            if ( mode == 0 ) {
               cbs->mask = val;
               cbs->mask_length = strlen(buf);
            }
        }
        XtFree( name );
    }
    (evm_search_proc)(fs, cbs, cbs1);
}



// this is the top level function that application programs should
// call to create a file selection box.  The added features are
// environment variable expansion.
Widget
enVision_FileSelectionDialog(Widget parent, char *program_name)
{
    Widget fsbDialog = NULL;
    Arg args[1];
    XmString xmstr[1];
    char buf[128];
    sprintf(buf,"%s File Selector",EV_NS(program_name));
    TR_DEBUG1 ( UI_SUPPORT, BIT_2, 0, "enVision_FileSelectionDialog (%s)", program_name );
    
    XtSetArg( args[0], XmNdialogTitle, ( xmstr[0]=XmStringCreateLtoR(
        buf, XmSTRING_DEFAULT_CHARSET ) ) );
    fsbDialog = XmCreateFileSelectionDialog(parent, (String)"enVisionFileDialog", args, 1);
    XtVaGetValues(fsbDialog, XmNqualifySearchDataProc, &evm_search_proc, NULL);
    XtVaSetValues(fsbDialog, XmNqualifySearchDataProc, evm_do_dirsearch, NULL);
    XtUnmanageChild(XmSelectionBoxGetChild(fsbDialog, XmDIALOG_HELP_BUTTON));
    XmStringFree( xmstr[0] );
    return(fsbDialog);
}


int
tr_error_handler(
    Severity /* severity */,
    statement_id /* module */,
    err_type /* error_type */,
    const char * /* err_string */,
    int /* uxerrno */,
    const char * /* sccs */,
    int /* lineno */,...)
{
 return 0;
}


///  /vobs/src/4gl/primitives/fm_tool_help.cxx contents
//   for LTXun07867 errorTool is helpless. 12-1-99 VG
#include <sys/types.h>
#include <sys/stat.h>

static const char* FindMessageDisplay()
{
   char *path = getenv("PATH");
   const char *msg_cmd = tr_find_file( path , "powerToolMessage" );
   if ( msg_cmd == NULL )
   {
      printf( "*****************************************\n" );
      printf( "Unable to Find powerToolMessage, you have\n" );
      printf( "a environment or enVision is not properly\n" );
      printf( "installed.\n" );
      printf( "*****************************************\n" );
   }
   return msg_cmd;
}

static const char* AcroReaderInstalled()
{
   const char *msg_cmd = NULL;
   {  // Check the default enVision install of acrobat reader
      struct stat buf;
      static const char *reader = "/usr/local/Adobe/Acrobat7.0/bin/acroread";
      if ( ! stat( reader , &buf ) )
      {
	 return reader;
      }
   }
   {  // Check the default path
      char *path = getenv("PATH");
      msg_cmd = tr_find_file( path , "acroread" );
      if ( msg_cmd != NULL )
      {
	 return msg_cmd;
      }
   }
   return NULL;
}

static void AcrobatNotInstalled()
{
   const char *msg_cmd = FindMessageDisplay();
   if ( msg_cmd == NULL )
      return;
   if ( ! fork() )
   {
      execlp( msg_cmd , msg_cmd, "-message"  , "Adobe Acrobat Not Installed"  , "-title" , "Help System Error", (char *)NULL);
   }
}

static void DocumentNotFound( const char *name )
{
   const char *msg_cmd = FindMessageDisplay();
   const char *msg_header = "The Help Document You Requested\n";
   const char *msg_tail = "\nwas not found. Please submit an SPR against the Help System.";
   int len = strlen( name ) + strlen( msg_header ) + strlen( msg_tail ) + 5;
   char *cmd = new char [ len ];
   memset( cmd , 0 , len );
   strcpy( cmd , msg_header );
   strcat( cmd , name );
   strcat( cmd , msg_tail );
   if ( ! fork() )
   {
      execlp( msg_cmd , msg_cmd, "-message"  , cmd , "-title" , "Help System Error", (char *)NULL);
   }
   delete [] cmd;
}

void InitFMHelpServer( signed int )
{
}


int spawn_pdf_doc ( const char *doc ) // 130006
{
  const char *AcroReader = AcroReaderInstalled();

  if ( AcroReader == NULL ) // installation error, abort.
    {
      AcrobatNotInstalled();
      return 0;
    }

  // We have the document now display it.
  if ( ! fork() )
    {
      execlp( AcroReader, 
	      AcroReader,
	      "-openInNewWindow",
	      doc, 
	      (char *)NULL);
    }

  return 1; // 1= success
}

int spawn_html_doc ( const char *doc ) // 130006
{
  int useExistingWindow = true;

  const char *mypath = getenv("PATH");
  const char *myviewer = NULL;
   
  myviewer = tr_find_file ( mypath, "firefox");
  if ( myviewer == NULL) 
    myviewer = tr_find_file ( mypath, "mozilla");  //search for installed html viewer
  if ( myviewer == NULL) 
    myviewer = tr_find_file ( mypath, "seamonkey");
  if ( myviewer == NULL) 
    return 0;  //no viewers installed
  
  char execCmd[1024]; //command string
  memset(execCmd, 0, sizeof(execCmd));  //clear it
  char pingCmd[1024]; //command string
  memset(pingCmd , 0, sizeof(pingCmd));  //clear it

  if ( useExistingWindow )
    {
      // check for existing instance of mozilla variants
      int pstatus = 0;  //status yes/no
      FILE *pfp = NULL; //command exec pointer
      sprintf ( pingCmd, "%s -remote \"ping()\"", myviewer ); //set it
      pfp = popen( pingCmd, "r");  //open a channel
      if ( pfp ) { pstatus = pclose(pfp); } // and talk to moz.

      if (pstatus == 0) // mozilla is already running, use existing instance
	sprintf ( execCmd,"%s -remote \"openurl(%s,new-tab)\" &", myviewer, doc);
      else // mozilla not running, start a new instance
	sprintf ( execCmd,"%s %s &", myviewer, doc);
      
      //127448 this command is sometimes failing, even though it does its job...
      int pid = system (execCmd);
      if (pid < 0)
	return 0; // error
    }
  else // invoke a new process to display file
    {
      sprintf ( execCmd,"%s %s &", myviewer, doc); //just do it
      
      //127448 this command is sometimes failing, even though it does its job...
      int pid = system (execCmd);
      if (pid < 0)
	return 0; // error
    }

  return 1; // 1= success
}



int openDoc(const char *doc)
{
  if (doc == NULL) return 0; // it failed! nice error recovery. 

  int is_pdf = true; // we'll qualify pdfs and htmls/other files.
  int did_spawn = false; // and see if our viewers worked
  char *string = new char [ strlen( doc ) + 4 ];
  memset( string, 0, strlen( doc ) + 4 );
  strcpy ( string, doc );

  if ( strstr(string,".pdf") != NULL ) // we found an pdf   
    {
    }
  else // not a pdf, could be html, or other file, 
    {
      is_pdf = false; 
    }

  // does the file exist ?
  struct stat buf;
  if ( stat( string, &buf ) )
    {
      DocumentNotFound( string );
      delete[] string;
      return 0; // failed.
    }

  if ( is_pdf )  // its a pdf, spawn it in acrobat
    did_spawn = spawn_pdf_doc ( string );
  else // its html or other, let mozilla sort it out
    did_spawn = spawn_html_doc ( string ); 

  delete[] string;
  return did_spawn;
}
 

// 91794  Add errorTool MTBF logging to tester_log.h1 and tester_log_detail.h1.xml
// 8-27-04 VG

#include <time.h>
#include <sys/times.h>
#include <mtplib/mtbf_log.hxx>
  
#define MAX_EPNAME              1024
#define MAX_LOG_FILE_SIZE       120000
#define LOG_FILE_REV      	"1.1"
#define LOG_REV_SIZE      	3
#define TESTER_LOG_FILE   	"tester_log"
#define TESTER_LOG_DETAIL_FILE  "tester_log_detail"
#define LOG_DEFAULTS_FILE       ".utl_log_defaults"
#define LTX_TESTERS_FILE        "/opt/ltx/testers"
#define MAXHOSTNAMELEN          1024
//extern Boolean production_mode;
Boolean production_mode;
extern int errorHead;
extern char errorTesterName[1024];


// stand-alone version of ev_popen
// original code in /vobs/src/rtm/rtm.cxx and
// in /vobs/src/primitives/ev_signal.cxx 
//  ev_popen() : Same as popen except installing signal of child to be default.
//     Because pclose needs child exit signal to break its blocking.
//     Default child signal has to be installed before popen is called.
FILE *SA_popen(const char *command, const char *type)
{
  struct sigaction act, oact;
  
  act.sa_handler = (SIG_PF)SIG_DFL;
  oact.sa_handler = NULL;
  sigemptyset(&act.sa_mask);
  sigemptyset(&oact.sa_mask);
  act.sa_flags = SA_RESTART;
  oact.sa_flags = SA_RESTART;
  
  if ( sigaction( SIGCLD, &act, &oact) < 0 ) {
    perror("signal:");
    return(NULL); // SIG_ERR);
  }
  
  return popen(command,type);
}

// Stand-alone version of ltx_transform_path, since 
// errorTool does not have access to its native lib.
// original code in /vobs/ltx_ui/util/ltx_trans_path.c
const char *SA_ltx_transform_path(const char *current_name)
{
  const char *del_ltx = NULL;
  static char trans_name[PATH_MAX + 1];
  
  /* ltxhome points to the value of envt. variable LTXHOME if it 
   *  is set, else it is a NULL pointer
   */
  static char *ltxhome = NULL;
  static int ltxhome_query = 0;
  if(!ltxhome_query)
    {
      ltxhome = getenv("LTXHOME");
      ltxhome_query = 1;
    }

  /* Return the string unchanged if ltxhome is unset
   * else perform the reqd. transformation
   */
  if(!ltxhome)
    {
      
      if( strlen(current_name) <= (PATH_MAX + 1) )
	  return(current_name);
      else
	  return("");
    }
  else
    {
      const char *ltx = "/ltx";
      int ltx_len = strlen(ltx);
      
      /* check if current_name begins with "/ltx" */
      int check_ltx = strncmp(current_name, ltx, (size_t)ltx_len); 
      
      /* If current_name begins with "/ltx" remove them from the string. */                         
      if ( !check_ltx)
	{
	  del_ltx = &current_name[ltx_len];
	  /* trans_name points to the transformed string if the string length
	   * is less than PATH_MAX, else it returns an empty string.
	   */
	  if( (strlen(ltxhome) + strlen(del_ltx)) <= PATH_MAX )
	    sprintf(trans_name,"%s%s", ltxhome, del_ltx);
	  else
	    strcpy(trans_name,"");
	  
	  return(trans_name);
	}
      else // If none of the conditions are satisfied 
	{  //  return the string unchanged 
	  if(strlen(current_name) <= (PATH_MAX + 1))
	      return(current_name);
	  else
	      return("");
	}
    }
}

 
// Stand-alone version of backupFile. 
// errorTool does not have access to its native lib.
// original code in /vobs/ltx_mtp/mtplib/mtbf_log.cxx
void SA_backupFile(char *fileName)
{
  char fullPath[MAX_EPNAME+1]; 
  char backupPath[MAX_EPNAME+5];
  char errorText[MAX_EPNAME+50]; // holds error text and pathname
  
  memset( fullPath, 0, sizeof(fullPath));
  memset( backupPath, 0, sizeof(backupPath));
  memset( errorText, 0, sizeof(errorText));
  
  strncpy( fullPath, SA_ltx_transform_path(fileName), MAX_EPNAME );
  sprintf(backupPath, "%s.bak", fullPath );

  if (unlink(backupPath)) {
    // If the backup file did not exist, that's not an error
    // but other errors are not good (permissions and the like).
    if (errno != ENOENT) {
      sprintf(errorText, "Cannot unlink backup file %s", backupPath);
      perror(errorText);
    }    
  }
  
  if ( rename( fullPath, backupPath)) {
    sprintf(errorText, "Cannot rename current file to backup file %s",
	   fullPath );
    perror(errorText);
  }  
}


// Stand-alone version of openLog. 
// errorTool does not have access to its native lib.
// original code in ???
FILE *SA_openLog(char *logFileName)
{
  struct stat buf;
  char access[3]="a";
  char fullPath[MAX_EPNAME+1]; 
  FILE *fp=NULL;

  memset( fullPath, 0, sizeof(fullPath));
  
  if ( logFileName == NULL ) // go ahead, pass in a NULL.
    {
      fprintf(stderr, "Error opening log file for write.\n" );
      return (fp);
    }

  strncpy( fullPath, SA_ltx_transform_path(logFileName), MAX_EPNAME );

  if (!stat( fullPath, &buf) && (buf.st_size>MAX_LOG_FILE_SIZE)) {
    SA_backupFile(logFileName);   
    // Even if we couldn't rename the current log we will overwrite it
    // so that it does not grow without bound.
    strcpy(access, "w");
  }
  
  if ((fp=fopen(fullPath, access))==NULL)
    fprintf(stderr, "Error opening log file %s for write.  Continuing.\n",
	    logFileName ?logFileName : "NULL" );
  
  //for session process, different user can write to the same file; for
  // tester process, if run as user, has to allow it too
  if (fp) //doesn't matter what, change mode to allow globally writable
    fchmod (fileno(fp), 0666);

  return(fp);
}


// Stand-alone version of write_log_line. 
// errorTool does not have access to its native lib.
// original code in /vobs/ltx_mtp/mtplib/mtbf_log.cxx
// Writes the actual line to the open file
void SA_write_log_line(FILE *tester_log, char *event, char *type, char *object_name, char *object_path )
{
  int  object_path_sz = 0;                  
  char object_real_path[MAX_EPNAME];
  char holdBuffer[LOG_LINE_MAX_SIZE+1];
  char finalBuffer[LOG_LINE_MAX_SIZE+1];
  char formatString[50]; // temporarily holds strings like "%-11.11s"
  char time_str[128];
  time_t currentTime = 0L;

  memset( object_real_path, 0, sizeof(object_real_path));
  memset( holdBuffer, 0, sizeof(holdBuffer));
  memset( finalBuffer, 0, sizeof(finalBuffer));
  memset( formatString, 0, sizeof(formatString));
  memset( time_str, 0, sizeof(time_str));

  time (&currentTime);
  
  //Find the "real" directory /ltx is pointing to
  object_path_sz = readlink(object_path, object_real_path, MAX_EPNAME);  
  if (object_path_sz == -1)                                 
    strcpy(object_real_path, object_path);                      
  else                                                  
    object_real_path[object_path_sz] = 0;                           
  
  // Make sure we're using the correct "real" directory info we want
  // (VX500, VX4, etc point to DNT (with the readlink above), but we want to log the true tester type)
  if( (strcmp(event, "restart") == 0) 
     || (strcmp(event, "crash") == 0)
     || (strcmp(event, "stop") == 0)) 
    {
      if(strcmp(object_real_path, "DNT") == 0)
	sprintf(object_real_path, "%s-->DNT", object_path );
    }
  
  struct tm tmp_;
  struct tm *tmp = &tmp_;

  //Write date  
  strftime( finalBuffer, sizeof (finalBuffer), "%Y-%m-%d  ", gmtime_r(&currentTime, tmp));
  //sprintf(finalBuffer, "%s  ", cal.get_gmt_string("%Y-%m-%d"));
  
  //Write time, event and type  
  sprintf(formatString, "%%s  %%-%d.%ds  %%-%d.%ds  ", 
	  LOG_EVENT_MAX_SIZE, LOG_EVENT_MAX_SIZE, LOG_TYPE_MAX_SIZE, LOG_TYPE_MAX_SIZE);
  
  strftime( time_str, sizeof(time_str), "%H:%M:%S", gmtime_r(&currentTime, tmp));

  snprintf(holdBuffer, sizeof(holdBuffer), formatString, time_str, event, type); 
  
  strncat(finalBuffer, holdBuffer, sizeof(finalBuffer) - strlen(finalBuffer) - 1);
  
  //Write object name and object path  
  //LTXun21937 If this is one of the events listed below use the node qualified path .
  //Note that for those events we use the object_path and not the object_real_path
  //because the call to readlink above gave us the text of the link, which was not
  //always resolved to the right place.
  //LTXun22536 Handle cal/checker events: pass, fail, halt, execute.
  //  Note that event unknown seen in /vobs/ltx_libs/sys_diag/checker_std.mod
  //  is not being handled. "unknown" may be used by other systems that do
  //  not send a path name in that position.
  sprintf(formatString, "%%-%d.%ds %%s\n", LOG_OBJECT_MAX_SIZE, LOG_OBJECT_MAX_SIZE);
  
  if ((strcmp(event, "load") == 0) || (strcmp(event, "restart") == 0)
      || (strcmp(event, "unload") == 0) || (strcmp(event, "stop") == 0)
      || (strcmp(event, "repower") == 0) || (strcmp(event, "reboot") == 0)
      || (strcmp(event, "overlay") == 0) || (strcmp(event, "crash") == 0)
      || (strcmp(event, "pass") == 0) || (strcmp(event, "fail") == 0)
      || (strcmp(event, "halt") == 0) || (strcmp(event, "execute") == 0))
    {
      // weve made a concession here, because the code for node_relative_path
      // isnt in errorTool accessable libs, so were not going to fish it 
      // out for so little gain...
      snprintf(holdBuffer, sizeof(holdBuffer), formatString, object_name, object_real_path); // node_relative_path(object_path)); 
    }
  else {
    snprintf(holdBuffer,sizeof(holdBuffer),  formatString, object_name, object_real_path);                        
  }
  strncat(finalBuffer, holdBuffer, sizeof(finalBuffer) - strlen(finalBuffer) - 1);
  
  // Now that the string is complete write it to the log file.
  fprintf(tester_log, "%s", finalBuffer);
}


// Stand-alone version of write_to_the_log. 
// errorTool does not have access to its native lib.
// original code in /vobs/ltx_mtp/mtplib/mtbf_log.cxx
void SA_write_to_the_log(const char *tester_name, 
			 INT num_events, 
			 char event_array[][LOG_EVENT_MAX_SIZE+1], 
			 char type_array[][LOG_TYPE_MAX_SIZE+1], 
			 char object_name_array[][LOG_OBJECT_MAX_SIZE+1], 
			 char object_path_array[][LOG_PATH_MAX_SIZE+1], 
			 int header_needed,
			 int default_needed,
			 int active_head)
{
  char tester_log_file[MAX_EPNAME];
  char fullPath[MAX_EPNAME+1]; 
  FILE *tester_log = NULL;
  int eventNum = 0;
  struct stat buffer1; 

  memset( tester_log_file, 0, sizeof(tester_log_file));
  memset( fullPath, 0, sizeof(fullPath));
    
  //Build complete file name                          
  sprintf(tester_log_file,                           
	  "%s/%s/user_data/%s.h%d",          
	  LTX_TESTERS_FILE, //ltx_testers,
	  tester_name,
	  TESTER_LOG_FILE,
	  active_head);
  
  strncpy( fullPath, SA_ltx_transform_path(tester_log_file), MAX_EPNAME );

  //Try to open tester_log file for reading          
  tester_log = fopen( fullPath, "r"); 
  
  //Check if the file exists                          
  if (tester_log == NULL)
    {
      //No. We will have to create a new one  
      header_needed = TRUE;
    }
  else                                               
    {                                               
      //It is there already  
      header_needed = FALSE;
      //Close log file for now... We'll reopen it later  
      fclose(tester_log);
      
      // SPR 76837 If we're not going to be able to append to the current log,
      // force it to become the back up and open a new log
      if (access( fullPath, W_OK) != 0 ) {
	SA_backupFile(tester_log_file);
	header_needed = TRUE;
      } else if (!stat(fullPath, &buffer1) 
		  && (buffer1.st_size>MAX_LOG_FILE_SIZE)) {
	// the file is too large, 
	tester_log=SA_openLog(fullPath);
	header_needed = TRUE;
      }
    }                                               
  
  //Now open the file for appending                      
  //(it doesn't matter if the file exists or not)     
  tester_log = fopen(fullPath, "a");
  
  if (!tester_log)
    {
      fprintf ( stderr, "Error: Could not write to tester log file: [%s].\n",
		tester_log_file);
      return;
    }
  
  if (header_needed || default_needed)                             
    {                                               
      fprintf(tester_log, "--\n");                    
      fprintf(tester_log, "-- Tester Log File (Rev. %s) - Tester   : %s\n",
	      LOG_FILE_REV,
	      tester_name);                    
      fprintf(tester_log,"-- Head : %d                   - TC Crate : %s\n",
	      active_head,
	      "???"); // if errorTool has to make this header, it
      //has NO idea what the crate serial number is. really.
      fprintf(tester_log, "--\n");
      
    }                                  
  
  // Write each of the lines
  for (eventNum = 0; eventNum < num_events; eventNum++) {
    SA_write_log_line( tester_log, event_array[eventNum], type_array[eventNum], 
		   object_name_array[eventNum], object_path_array[eventNum] );
  }
  
  //All finished with the tester_log file                    
  fclose(tester_log);
  
  //make the file read/writable by others
  chmod(fullPath, S_IRWXU | S_IRWXG | S_IRWXO);
}


// Stand-alone version of log_event_array. 
// errorTool does not have access to its native lib.
// original code in /vobs/ltx_mtp/mtplib/mtbf_log.cxx
void SA_log_event_array(const char *tester_name, INT num_events, 
			char event_array[][LOG_EVENT_MAX_SIZE+1], 
			char type_array[][LOG_TYPE_MAX_SIZE+1], 
			char object_name_array[][LOG_OBJECT_MAX_SIZE+1], 
			char object_path_array[][LOG_PATH_MAX_SIZE+1], 
			int active_head)
{
  int  head = 0;                        
  int  header_needed = FALSE;            
  int  default_needed = FALSE;
  FILE *log_defaults = NULL;
  char log_defaults_file[MAX_EPNAME+1];
  char default_log_rev[LOG_REV_SIZE+1];
  char default_tester[MAX_PNAME+1];
  char default_tc_snum[SERIAL_NO_LEN+1];
  char fullPath[MAX_EPNAME+1]; 
  
  memset( log_defaults_file, 0, sizeof(log_defaults_file));
  memset( default_log_rev, 0, sizeof(default_log_rev) );
  memset( default_tester, 0, sizeof(default_tester) );
  memset( default_tc_snum, 0, sizeof(default_tc_snum) );
  memset( fullPath, 0, sizeof(fullPath));

  // SPR 77281 - If these aren't initialized, and the log_defaults file is missing 
  // the tc_snum field, than we'll always get a header because these fields contain 
  // garbage right now. Initialize them here...
  strcpy(default_log_rev, "");
  strcpy(default_tester, "");
  strcpy(default_tc_snum, "");
  
  header_needed = FALSE;
  default_needed = FALSE;
    
  //Build complete file name for log defaults file  
  sprintf(log_defaults_file,                           
	  "%s/%s/user_data/%s",          
	  LTX_TESTERS_FILE, // ltx_testers,
	  tester_name,
	  LOG_DEFAULTS_FILE);                                                                
  
  strncpy( fullPath, SA_ltx_transform_path(log_defaults_file), MAX_EPNAME );

  //Open the log defaults file and check if          
  //revision, tester name or TC crate serial number  
  //have changed                                     
  log_defaults = fopen(fullPath, "r");
  if (log_defaults == NULL)
    {
      //Log defaults does not exist       
      //We will have to recreate it       
      //and add a header to the log file  
      default_needed = TRUE;
    }
  else
    {
      //Read info from defaults file  
      fscanf(log_defaults,
	     "%2s %1024s %9s",
	     default_log_rev,
	     default_tester,
	     default_tc_snum);         
      fclose(log_defaults);
      
      //Check if nothing changed since last time  
      if (strcmp(default_log_rev, LOG_FILE_REV) ||
	  //             strcmp(default_tester, tester_name)    ||
	  //             strcmp(default_tc_snum, config_struct->tc_snum))
	  strcmp(default_tester, tester_name) )
	{
	  //Something has changed. Create header and  
	  //new log defaults file                     
	  default_needed = TRUE;
	}
    }
  
  // If we need to write, but can't, unlink the current file (we should be
  // able to because user_data should be drwxrwxrwx) and then try to create.
  WORD try_to_write = 2;
  while (default_needed && (try_to_write > 0)) {
    if ((log_defaults = fopen(fullPath, "w")) != NULL)
      {
	fprintf(log_defaults,
		"%s %s %s\n",
		LOG_FILE_REV,
		tester_name,
		"???" ); // config_struct->tc_snum);
	fclose(log_defaults);
	try_to_write = 0;
      }
    else {
      char errorText[1025];
      snprintf(errorText, sizeof(errorText), "Cannot open log defaults file %s for writing",
	      log_defaults_file);
      perror(errorText);
      
      if ( unlink(fullPath) ) {
	//If can't unlink try to move to .bak
	snprintf(errorText, sizeof(errorText), "Cannot unlink log defaults file %s",
		log_defaults_file);
	perror(errorText);
	SA_backupFile (log_defaults_file);
      }
      try_to_write--;
    }
  }
  
  //make the file read/writable by others
  chmod(fullPath, S_IRWXU | S_IRWXG | S_IRWXO);
  
  // Check if we will be doing a head specific log, or a global log
  // Only need to check the first element of the array because all other lines
  // belong with it.
  if(   !strcmp(event_array[0],"load") 
     || !strcmp(event_array[0],"unload") 
     || !strcmp(event_array[0],"user")
     || !strcmp(event_array[0],"perform")
     || !strcmp(event_array[0],"pass")
     || !strcmp(event_array[0],"fail")
     || !strcmp(event_array[0],"halt")
     || !strcmp(event_array[0],"margina")
     || !strcmp(event_array[0],"execute") 
     || !strcmp(event_array[0],"overlay") )
    {
      SA_write_to_the_log(tester_name, num_events, event_array, 
			  type_array, object_name_array, 
			  object_path_array, 
			  header_needed, default_needed,
			  active_head);
    }
  
  // This is not a head specific logging 
  else
    {
      //Create/update each one of the tester_log files  
      for (head = 1; head <= errorHead; head++)   // get head from errorTool command line     
	{ 
	  SA_write_to_the_log(tester_name, num_events, event_array, 
			      type_array, object_name_array, 
			      object_path_array,
			      header_needed, default_needed,
			      head);
	}
    }  
}

// Stand-alone version of log_event. 
// errorTool does not have access to its native lib.
// original code in /vobs/ltx_mtp/mtplib/mtbf_log.cxx
void SA_log_event( const char *tester_name,
		   const char *event, 
		   const char *type, 
		   const char *object_name, 
		   const char *object_path, 
		   int active_head)
{
  char event_array      [1][LOG_EVENT_MAX_SIZE+1];
  char type_array       [1][LOG_TYPE_MAX_SIZE+1];
  char object_name_array[1][LOG_OBJECT_MAX_SIZE+1];
  char object_path_array[1][LOG_PATH_MAX_SIZE+1];
  
  strncpy(event_array[0], event, LOG_EVENT_MAX_SIZE);
  event_array[0][LOG_EVENT_MAX_SIZE] = '\0';
  
  strncpy(type_array[0], type, LOG_TYPE_MAX_SIZE);
  type_array[0][LOG_TYPE_MAX_SIZE] =  '\0';
  
  strncpy(object_name_array[0], object_name, LOG_OBJECT_MAX_SIZE) ;
  object_name_array[0][LOG_OBJECT_MAX_SIZE] =  '\0';
  
  strncpy(object_path_array[0], object_path, LOG_PATH_MAX_SIZE) ;
  object_path_array[0][LOG_PATH_MAX_SIZE] =  '\0';
  
  SA_log_event_array(tester_name, 1, event_array, type_array, 
		     object_name_array, object_path_array, active_head);
}

// Stand-alone version of log_event_detail. 
// errorTool does not have access to its native lib.
// original code in /vobs/ltx_mtp/mtplib/mtbf_log.cxx
//   Logs a detail  event to the tester_log_detail.h* file.  This routine creates
//   the files if necessary.
void SA_log_event_detail( const char *tester_name, 
			  const char *executable, 
			  const char *revision_name,
			  const char *detail_str,
			  const char *comment, 
			  const char *logname, 
			  int is_tester_health_event ) /// LogEventType detail_type)
{
  int header_needed = FALSE;
  FILE *tester_log_detail = NULL;
  char tester_log_detail_file[MAX_EPNAME]; 
  char tmp_file[MAX_EPNAME];
  char usage[MAX_EPNAME];
  char user_name[MAX_EPNAME];
  char location[MAX_EPNAME];
  char cmd[MAX_EPNAME * 2];
  char fullPath[MAX_EPNAME+1]; 
  
  memset( fullPath, 0, sizeof(fullPath));
  memset( tester_log_detail_file, 0, sizeof(tester_log_detail_file));
  memset( tmp_file, 0, sizeof(tmp_file));
  memset( usage, 0, sizeof(usage));
  memset( user_name, 0, sizeof(user_name));
  memset( location, 0, sizeof(location));
  memset( cmd, 0, sizeof(cmd));

  strcpy ( usage,"engineering");
  strcpy ( user_name,"unknown" );
  strcpy ( location, "unknown");
  
  struct stat buffer2;
    
  //Build complete file name                          
  sprintf(tester_log_detail_file,                           
	  "%s/%s/user_data/%s.h%d.xml",          
	  LTX_TESTERS_FILE, ///ltx_testers,
	  tester_name,
	  TESTER_LOG_DETAIL_FILE,
	  errorHead );            

  strncpy( fullPath, SA_ltx_transform_path(tester_log_detail_file), MAX_EPNAME );

  //Check if the file exists                         
  if ( access(fullPath, F_OK) != 0 )  // file does not exist
    {
      //No. We will have to create a new one  
      header_needed = TRUE;
      //no need for additional tmp files
      strcpy(tmp_file,tester_log_detail_file);
    }
  else   // file already exists                                              
    {                                               
      //Attempt to allow full access permission
      chmod(fullPath, S_IRWXU | S_IRWXG | S_IRWXO);
      
      //If the buffer is too large, back it up, make a new one, and write the header into it
      if (!stat( fullPath, &buffer2) && (buffer2.st_size>MAX_LOG_FILE_SIZE))
	{
	  SA_openLog(tester_log_detail_file);	  
	  sprintf(cmd,"/bin/rm %s",tester_log_detail_file);
	  

      system( cmd ); // run command

	  strcpy(tmp_file, tester_log_detail_file);
	  header_needed = TRUE;
	  printf("\nBacking up and removing detailed log file to conserve disk space: \nLocation of backed up file:\n%s.bak.\n\n",tester_log_detail_file);
 	}     
      else
	{ 	     
	  //Check if the file is readable.  This is needed for /bin/grep
	  if ( access(fullPath, R_OK) != 0 )
	    {                   
	      fprintf ( stderr, "Could not read tester detail log file: [%s].\n",  
			tester_log_detail_file);
	      return;
	    }
	  
	  header_needed = FALSE;
	  //need a tmp file to handle the top level end tag
	  strcpy( tmp_file, "/tmp/ev_log_detail_XXXXXX" );
	  ev_mktemp_name( tmp_file );
	  snprintf( cmd, sizeof(cmd), "/bin/grep -v \"</ltx_log_detail>\" %s >> %s",tester_log_detail_file,tmp_file);
      system( cmd ); // run command

	}	                                                   
    } 
  
  //Now open file for appending                      
  //(it doesn't matter if the file exists or not)     
  tester_log_detail = fopen(SA_ltx_transform_path(tmp_file), "a");

  if (!tester_log_detail)
    {
      fprintf ( stderr, "Could not write to tester detail log file: [%s].\n",
		tmp_file);
      if (!header_needed)
	remove(tmp_file);
      return;
    }

  //write the header if needed
  if (header_needed)                             
    {
      fprintf(tester_log_detail, "<?xml version=\"1.0\"?>\n");
      //write DTD
      fprintf(tester_log_detail, "<!DOCTYPE ltx_log_detail \n");
      fprintf(tester_log_detail, "[<!ELEMENT ltx_log_detail (log_detail)*>\n");
      fprintf(tester_log_detail, "<!ELEMENT log_detail (tester_name,date,executable,usage,user_name,trace_back,tester_health,comment)>\n");
      fprintf(tester_log_detail, "<!ELEMENT tester_name (#PCDATA)>\n");
      fprintf(tester_log_detail, "<!ATTLIST tester_name head CDATA #REQUIRED revision CDATA #REQUIRED>\n");
      fprintf(tester_log_detail, "<!ELEMENT date (#PCDATA)>\n");
      fprintf(tester_log_detail, "<!ATTLIST date time CDATA #REQUIRED>\n");
      fprintf(tester_log_detail, "<!ELEMENT executable (#PCDATA)>\n");
      fprintf(tester_log_detail, "<!ELEMENT usage (#PCDATA)>\n");
      fprintf(tester_log_detail, "<!ELEMENT user_name (#PCDATA)>\n");
      fprintf(tester_log_detail, "<!ATTLIST user_name location CDATA #REQUIRED>\n");
      fprintf(tester_log_detail, "<!ELEMENT trace_back (CDATA)>\n");
      fprintf(tester_log_detail, "<!ELEMENT tester_health (CDATA)>\n");
      fprintf(tester_log_detail, "<!ELEMENT comment (#PCDATA)>]>\n");
      fprintf(tester_log_detail, "<!-- Author: Shah Alam, LTX Corporation -->\n");
      //write the start of top level tag
      fprintf(tester_log_detail, "<ltx_log_detail>\n");
    }
      
  //write the start tag
  fprintf(tester_log_detail, "\n<log_detail>\n");
      
  //Write tester name
  fprintf(tester_log_detail, "    <tester_name head=\"%d\" revision=\"%s\"> ", errorHead,revision_name);
  fprintf(tester_log_detail, "%s",tester_name);
  fprintf(tester_log_detail, " </tester_name>\n");
      
  //Write date
  char time_str[128];
  memset( time_str, 0, sizeof(time_str));

  time_t currentTime = 0L;
  time (&currentTime);
      
  struct tm tmp_;
  struct tm *tmp = &tmp_;
      
  strftime( time_str, sizeof (time_str), "%H:%M:%S GMT", gmtime_r(&currentTime, tmp));
  fprintf(tester_log_detail, "    <date time=\"%s\"> ", time_str );
      
  strftime( time_str, sizeof (time_str), "%Y-%m-%d", gmtime_r(&currentTime, tmp));
  fprintf(tester_log_detail, "%s", time_str );
  fprintf(tester_log_detail, " </date>\n");
      
  //Write executable  
  fprintf(tester_log_detail, "    <executable> ");
  fprintf(tester_log_detail, "%s",executable);
  fprintf(tester_log_detail, " </executable>\n");	 
      
  //get the usage info
  if ( production_mode )
    strcpy(usage,"production");
  else
    strcpy(usage,"engineering");
      
      //Write usage 
  fprintf(tester_log_detail, "    <usage> ");
  fprintf(tester_log_detail, "%s",usage);
  fprintf(tester_log_detail, " </usage>\n");
      
  //get the user name            // Now this is passed via restart_tester
  if (logname == NULL)
    {
      char buf_passw[1024];
      int rc;
      struct passwd password;
      struct passwd *passwd_info;

      rc = getpwuid_r(getuid(), &password, buf_passw, 1024, &passwd_info);

      if (passwd_info == NULL)
      {
          if (rc != 0)
              errno = rc;
          return;
      }
      if (passwd_info)
	strcpy(user_name, passwd_info->pw_name);
    }
  else
    {
      sprintf (user_name,"%s", logname);
    }
      
  //get the location
  gethostname(location, sizeof(location) - 1);
      
  //Write user_name  and location
  fprintf(tester_log_detail, "    <user_name location=\"%s\"> ",location);
  fprintf(tester_log_detail, "%s",user_name);
  fprintf(tester_log_detail, " </user_name>\n");
      
  if ( is_tester_health_event )  /// detail_type == LOG_EVENT_TESTER_HEALTH)
    {
      fprintf(tester_log_detail, "    <tester_health>\n   <![CDATA[\n");
      if (detail_str) fprintf(tester_log_detail, "%s", detail_str);
      fprintf(tester_log_detail, "   ]]>\n    </tester_health>\n");
    }
    else
     {
      //Generate and Write trace_back
      fprintf(tester_log_detail, "    <trace_back>\n   <![CDATA[\n");
	  
      if (!detail_str)
	{
	  sprintf(cmd,"/usr/bin/pstack %d", getpid());
	      
	  //removed the use of c++filt because it depends on compiler, user, workstation
	  //which makes it unuseful, only keep the raw mangled data, it's upto whoever
	  //use this traceback to figure out how to demangle the data - yux 11/04/2003
	  char trace_back_local[MAX_EPNAME];

	  FILE *fp = SA_popen(cmd,(char*)"r");
	  if (fp == NULL)
	    fprintf(tester_log_detail, "        Trace Back Not Available\n");
	  else
	    {
	      while (fgets(trace_back_local, MAX_EPNAME, fp) != NULL)
		{
		  fprintf(tester_log_detail, "        %s",trace_back_local);
		}
	      pclose ( fp ); //// WTF
	    }
	}
      else
	fprintf(tester_log_detail, "        %s",detail_str);

      fprintf(tester_log_detail, "   ]]>\n    </trace_back>\n");
    }

  //Write comment
  fprintf(tester_log_detail, "    <comment> ");
  fprintf(tester_log_detail, "%s",comment);
  fprintf(tester_log_detail, " </comment>\n");
      
  //write the end tag
  fprintf(tester_log_detail, "</log_detail>\n");
      
  //write the end of top level tag
  fprintf(tester_log_detail, "\n</ltx_log_detail>\n");
      
  //All finished with the tester_log file                    
  fclose(tester_log_detail);

  //move the tmp file to the correct location
  if (!header_needed)
    {
      if (strcmp(tmp_file, tester_log_detail_file) != 0)
	{
 	  snprintf( cmd, sizeof(cmd), "/bin/mv %s %s",tmp_file,tester_log_detail_file);
      system( cmd ); // run command

	}
    }
      
  //make the file read/writable by others
  chmod(SA_ltx_transform_path(tester_log_detail_file), S_IRWXU | S_IRWXG | S_IRWXO);    
}


// Stand-alone version of mtbfErrorLog. 
// errorTool does not have access to its native lib.
// original code in /vobs/src/rtm/evx_commands.cxx
void SA_mtbfErrorLog( int sig, const char *event, const char *object_name, const char *comment, int fatal )
{
  if ( fatal == FALSE && sig == 0 ) return; // LTXun05067 tools reported as crashing with signal 0
  if ( sig == SIGINT ) return;  // ignore processing these signals too, they  
  if ( sig == SIGTERM ) return; // indicate normal tool exits.
  if ( sig == SIGCONT ) return; // LTXun06163 tools reporting crashing with SIGCONT
     
  char *tester_name = getenv("LTX_TESTER");
  if ( tester_name == NULL ) // if there is no env tester name, get it from errorTool command line
    tester_name = (char *)errorTesterName;
  
  if (!tester_name) //make sure no crash
      return;

  const char *sig_buf = NULL;
  if(sig == 0)
      sig_buf = "ASSERT";
  else
      sig_buf = evx_signal_name(sig);

  char target_name[PATH_MAX] = "";
  char ltx_path[PATH_MAX] = "";

//   memset( target_name, 0, sizeof(target_name));
//   memset( ltx_path, 0, sizeof(ltx_path));

  // SPR 79150: 
  // NOTE: The environment variables used here are not set until after a program load.
  // evtc gets the environment from envif. If the variables are not found, we should log
  // the info in the same way as envif sets the info...

  char *tname = getenv("TARGET_NAME"); 
  if(tname != NULL)
    strncpy(target_name, tname, PATH_MAX);
  /// else strcpy(target_name, shortBuildInfo());
  else strcpy(target_name, "TARGET_NAME"); // dont have a good fallback here...

  char *troot = getenv("TESTER_ROOT");
  char *tester = getenv("TESTER");
  if((troot != NULL) && (tester != NULL))
    {
      snprintf(ltx_path, sizeof(ltx_path), "%s/", troot);
      strncat(ltx_path, tester, sizeof(ltx_path) - strlen(ltx_path) - 1);
    }
  else // Will be translated by log_event to actual OS
    strcpy(ltx_path, "/opt/ltx/ltx_os");

  char *new_event = NULL;
  if(event == NULL) {
    new_event = new char[10];
    strcpy(new_event, "None");
  }
  else {
    new_event = new char[strlen(event)+1];
    strcpy(new_event, event);
  }

  char *new_object = NULL;
  if(object_name == NULL) {
    new_object = new char[10];
    strcpy(new_object, "None");
  }
  else {
    new_object = new char[strlen(object_name)+1];
    strcpy(new_object, object_name);
  }

  char *new_comment = NULL;
  if(comment == NULL) {
    new_comment = new char[100];
    sprintf(new_comment, "%s Abnormal Exit %s (%d)", new_object, sig_buf, sig );
  }
  else {
    new_comment = new char[strlen(comment)+1];
    strcpy(new_comment, comment);
  }

  SA_log_event(tester_name, new_event, sig_buf, new_object, ltx_path, errorHead );
  
  //  This function calls some things that CrashMailer used to call.  But now that reportCrashTool is
  //  around, we no longer use Crashmailer.  The log file thta gets created is gathered by RCT.
  //  tester_log_trace_dump(tester_name);
  SA_log_event_detail(tester_name, object_name, target_name, NULL, new_comment, NULL, False );
  
    delete []new_event;
    delete []new_object; 
    delete []new_comment;

}
	    

#define FIX_UI_DELAY 3000


// function to do the actual damage repair caused by the
// local event loop taking the tools expose event and
// not proccessing them :( 12-14-10 132821
static void xpose_update_tool(void *data, XtIntervalId *) 
{
  if (data)
    { 
      XtUnmanageChild ( (Widget) data );
      XtManageChild ( (Widget) data );
      XmUpdateDisplay( (Widget) data );
#ifdef DEBUG_PROPS
      fprintf ( stderr, "xpose_update_tool (%X)\n", data );
#endif
    }
}

// use a timer to clean up the moz menu display mess 132821
void xpose_update_delay ( Widget ww, XmTraversalDirection )
{
  XtAppAddTimeOut(XtWidgetToApplicationContext(ww), FIX_UI_DELAY, xpose_update_tool, ww);
}





// Local Variables:
// c-file-style: "Ellemtel"
// mode: c++
// End:
