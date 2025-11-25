//
// Copyright (C) Trillium A Division of LTX 1996
//               ALL RIGHTS RESERVED
//
// Author: Ivy Chow
// Module: tr_erro_handler.cxx
// Created: Sept. 19, 1989
// Description:
//   This routine handles all error reports from Trillium software or
//   application software.  It receives arguments from the caller, forms the
//   error message string, and sends the message string to the error processor,
//   which is a separated process responsible X window display of all the error
//   messages sent to it.   
// Example: 
//         if (tr_error_handler(SEVERE,RTM,TR,"BADLINE",0,__FILE__,__LINE__,"some string")
//              == -1)  tr_cleanup();
//
// History:
// - ic 2/15/90 version 2: A major revision, software is not compatable with
//   version 1. Message length has been enlarged.	 
// - ic 4/15/93 version3: Change the program from c to c++ and added
//   ev_error.hxx and its supporting implementation 
// - 09/16/93 Modified to build under C++ -Neela
// R5.6  06/25/96 DHJ    LTXtr06412:  Display RevisionData and
//                       remove TARGET_NAME in help revision.
//   09-24-96  vas  'Purify' code cleanup (SPR LTXtr07960)
//   07-23-98  rst  ERR_SILENT_FATAL is being added (SPR LTXsj22078). It is
//                  being added because the caller (using system call) doesn't
//                  get a non-zero.  But the process wants to return a non-zero
//                  to the caller without displaying the messages to the user.
//   07-30-98  rst  C_SILENT_FATAL -- same as ERR_SILENT_FATAL.
//   04-28-00  pal  Removed the mail_fatal_error_info(...) call from the
//                  tr_error_handler_va(...)  The error mailing is now done
//                  through the reportProblemTool. Anything handled by the
//                  mail_fatal_error_info(...) will now be handled by the rpt.
//   07/25/03  phu  Added the ability to generate an RUNTIME_ERROR alarm notification
//                  in tr_error_handler_va().  Only certain errors that requires
//                  the operator's intervention will generate this alarm (production stops!)
//
// This file is not Posix conformant (posix does not support the 
//   Unix IPC stuff).

#include <tr_error_handler.h>
#include <stdio.h>
#include <stdarg.h>
#include <stdlib.h>
#include <pwd.h>
#include <sys/types.h>
#include <strings.h>
#include <sys/mman.h>
#include <thread_common.hxx>
#include <errno.h>
#include "UTLErrorHandlerSA.hxx"
#include <stdexcept>

#ifdef PRIVATE
#undef PRIVATE
#endif

#include <sys/stat.h>
#include <sys/ipc.h>
#include <sys/msg.h>
#include <sys/time.h>
#include <unistd.h>
#include <string.h>
#include <fcntl.h>
#include <time.h>
#include <signal.h>
#include <primitives.h>
#include "stdlib.h"
#include "EV_StrBase.hxx"
#include <evx_commands.hxx>

#if !defined (STAND_ALONE)
  #include <tr_sw_test.h>
  #include <TestProg.hxx>
  #include <mtplib/mtp_client.hxx>
  
  //only in EXEC
  #if defined(PHASE_EXEC_LIB)
  #endif
#include <mtplib/generate_notification.hxx>


#endif // end !defined(STAND_ALONE)

#include <AOAErrConversion.hxx>

// MMC 4/4/94 - add include for sysinfo call
// MMC

#include "cosmlib/thread_support/Mutex.h"
#include "cosmlib/file/FileUtil.h"


#if !defined (STAND_ALONE)
/******************************************
External Functions
*****************************************/
extern int ev_i_am_evtc; //special flag to handle evtc fatal error
extern int ev_i_am_evrt;
extern int ev_i_am_utlrt;
//extern EVX_OPERATION_MODE led_op_mode;
#else


int ev_i_am_evtc = FALSE;
int ev_i_am_evrt = FALSE;
int ev_i_am_utlrt = FALSE;
// defined in sw_test_var in LTX_COM
extern int tr_sw_test_program;
#endif // end !defined(STAND_ALONE)

map<int, int> trErrorCnts;

enum ERR_TXT_STATUS {
    ERR_TXT_NOT_OPENED,
    CANNOT_FIND_ERR_TXT,
    ERR_TXT_MAPPED
};

enum ERR_DISPLAY_HINT {
    NOT_OUT,
    OUT_STDIO,
    OUT_TOOL
};
    

static struct local_status  {
    ERR_TXT_STATUS err_txt;
    char *errfile;              // tr_err_msg.txt file name     
    int errfilelen;            // file size of errfile
    boolean unknown_type;  
    boolean unknown_severity;
    boolean unknown_string;
    boolean low_level;
    boolean not_sever;
    boolean fatal_once;
    ERR_DISPLAY_HINT msg_display;  
    char *filbuf;               // pointer of tr_err_msg.txt mapped buffer
} local_status =  
{ ERR_TXT_NOT_OPENED,NULL,0,FALSE,FALSE,FALSE,FALSE,FALSE,FALSE,OUT_TOOL,NULL };


static struct local_buf {
    const char *s_str;
    const char *m_str;
    const char *t_str;
    const char *e_str;
    char errno_buf[TOOLBUF];
    const char *f_str;
    char line_buf[TOOLBUF];
    char head[MSGBUF];
    char txt[MSGBUF];
    char body[MSGBUF];
    char pure_str[MSGBUF];    // 115735 2007-09-17 MEM for gdt support
} local_buf;


typedef void (*FUNC_PTR)(int);
static FUNC_PTR cleaner = NULL;   // process specific cleanup function  

#if !defined (STAND_ALONE)
extern shmem_struct *tr_sp;
#endif // end !defined(STAND_ALONE)
extern char *tr_program_name;   // used as a tool name 

// EXTERN_FUNCTION( char *tr_gettime, ()); // return 26 time charactors

const char* tr_gettime ();
void tr_cleanup ();       // Trillium exit call 

// Following two variables are for ART only
#if !defined (STAND_ALONE)
extern int tr_error_count;	// # of times error processor was called. 
extern boolean tr_suppress_errors; //  don't generate message if set.
#else
boolean tr_suppress_errors = FALSE; //  don't generate message if set.
#endif // end !defined(STAND_ALONE)


// Local Functions

static inline char* skipWhiteSpace(char* p, char* end) 
{
  for (; p < end && *p == ' '; p++)
    continue;
  return p;
}




// Following routine create a EV_ErrorData object and links it with
// every EV_ErrorStatus object on the global list ev_error_list.
// The owner of EV_ErrorStatus then checks its object to find out
// what error has occurred.

EV_ErrorData *ev_error_status_log (int tpa, const char *message,
             EV_ErrorData::SEVERITY, const char *, EV_ErrorData::TYPE,
             const char *,int,const char *,int,boolean);

// This routine walk through the ev_error_list to determine whether to output
// a error message.
EV_ErrorStatus::HINT hint = ev_get_error_hint();

static FILE* stack_trace_file = stderr;

//be careful when use MTP_Client::GetSocket, this function not only create a socket connection
//it also register the client socket with the service so the sid of the socket will be used in
//MTP_ServerLoop, in the multi-threaded application (e.g. evtc), if two threads are listening
//to the same socket, the behavior is not defined.

/////////////////////////////////////////////////////////////////////////////
// When a fatal error has occurred, func() will be called to exit.
// Func is provided by the program. It is a program's specific cleanup call.
/////////////////////////////////////////////////////////////////////////////

void ev_set_cleanup(void *func)
{
    cleaner =  (__sighandler_t)func;
}

/////////////////////////////////////////////////////////////////////////////
// Only try to open the txt file once.
/////////////////////////////////////////////////////////////////////////////

static void
get_err_txt_file()
{

    if (local_status.err_txt == ERR_TXT_NOT_OPENED)  {

        const char *errtxtfile;  // tmp tr_err_msg.txt full path name pointer 
 
        errtxtfile = tr_find_file ((LTXC::Cosmos::FileUtil::getArchPath() + "/bin").c_str(), "tr_err_msg.txt");
        if (errtxtfile == NULL) {  
            local_status.err_txt = CANNOT_FIND_ERR_TXT;
            TR_DEBUG0(ERROR_PROCESSOR,BIT_3,0,
                       "tr_find_file(tr_err_msg.txt) failed");
            return;              
        }
        else local_status.err_txt = ERR_TXT_MAPPED; 

        local_status.errfile = (char*)new char [strlen(errtxtfile) + 1];
        if (local_status.errfile == NULL) {
            TR_DEBUG2(ERROR_PROCESSOR,BIT_3,0,"new failed, file %s, line %d",
                      __FILE__,__LINE__);
            perror("new");
            if (!tr_sw_test_program)  {
                if (cleaner != 0)  {
                   if (local_status.fatal_once == FALSE)  {
                       local_status.fatal_once = TRUE;
                       cleaner(0);
                   }
                   else tr_cleanup();
                }
                tr_cleanup ();
            }
            else 
	      return;
        }
        strcpy(local_status.errfile,errtxtfile);
    
        // open tr_err_msg.txt file to map it 
        int fd = open (local_status.errfile, O_RDONLY);  
        if (fd == -1)  {
            TR_DEBUG2(ERROR_PROCESSOR,BIT_3,0,"open failed, file %s, line %d",
                      __FILE__,__LINE__);
            perror("open tr_err_msg.txt");
            local_status.err_txt = CANNOT_FIND_ERR_TXT; 
            return;
        }

        struct stat fstatrec;
        fstat (fd, &fstatrec);      /* need to know the size of the file */
        local_status.errfilelen = (int)fstatrec.st_size;
        if ((local_status.filbuf = (char *)mmap (0, local_status.errfilelen, 
                        PROT_READ, MAP_PRIVATE, fd, 0)) == (char *) -1) {
            TR_DEBUG2(ERROR_PROCESSOR,BIT_3,0,"mmap failed, file %s, line %d",
                      __FILE__,__LINE__);
            perror("mmap");
            local_status.err_txt = CANNOT_FIND_ERR_TXT; 
        }
        close( fd );
    }   /* else don't do anything */
    TR_DEBUG0(ERROR_PROCESSOR,BIT_3,0, "End get_err_txt_file().");
}

/////////////////////////////////////////////////////////////////////////////
// Initialize non static variables 
/////////////////////////////////////////////////////////////////////////////
void
init_local_err()
{
    local_status.unknown_severity = FALSE;
    local_status.unknown_type = FALSE;
    local_status.unknown_string = FALSE;
    local_status.low_level = FALSE;
    local_status.not_sever = TRUE;
    memset( &local_buf, 0, sizeof( local_buf ));
}

/////////////////////////////////////////////////////////////////////////////
// A strstr() searching from begining to the length l of the first str 
/////////////////////////////////////////////////////////////////////////////
char *
local_strstr (char *str, char *sub, int l)
{
    char *sbase, *spt, *bpt;
    int i;

    i = 0;
    for (sbase = str; (i < l) && (*sbase != '\0'); sbase++, i++) {

       for (spt = sbase, bpt = sub; (i < l) && (*bpt != '\0') && (*spt == *bpt); spt++, bpt++);

       if (*bpt == '\0')
          return ((char *) sbase);
       if (*spt == '\0')
          return (NULL);
    };
    return (NULL);
}

/////////////////////////////////////////////////////////////////////////////
// It copies str1, str2 into str0 with at most len of charactors.
/////////////////////////////////////////////////////////////////////////////
void
local_strcat(char *str0,char *str1, char *str2, int len)
{
    int len1 = strlen(str1);
    int len2 = strlen(str2);

    memset(str0,0,len);
    if (len1 > (len -2))  {
       strncpy(str0,str1,len-1);
       str0[len-1] = '\0';
    } 
    else if ((len1+len2) > (len - 2)) {
       strcpy(str0,str1);
       strncat(str0,str2,len-len1-1);
       str0[len-1] = '\0';
    }
    else {
       strcpy(str0,str1);
       strcat(str0,str2);
    }
}

static void
load_txtbuf()
{
    EV_String lbuf;
    local_status.unknown_string = !tr_error_lookup( local_buf.e_str, lbuf, MSGBUF - 50 );
    strcpy( local_buf.txt, lbuf.getSafeString() );
}


/////////////////////////////////////////////////////////////////////////////
// Read mapped tr_err_msg.txt text, search err_string, load the messages
// into local_buf.txt buffer. 
/////////////////////////////////////////////////////////////////////////////
int
tr_error_lookup( const EV_String &err_key, EV_String &err_str, int max_len )
{
    int ret_val = FALSE;

    get_err_txt_file();

    if (local_status.err_txt == ERR_TXT_MAPPED) {
        int str_len = err_key.length() + 5;
        char *str_buf = new char[str_len];

        if (str_buf == NULL) {
	    err_str.sprintf( "new() failed in file=%s, line=%d.", __FILE__, __LINE__ );
	    delete [] str_buf;
            return FALSE;
        }

        memset (str_buf,0,str_len);    
        if (err_key[0] != '!')
            sprintf (str_buf, "!%s", err_key.getSafeString() );
        else strcpy (str_buf, err_key.getSafeString() );

        // p is a pointer pointing the correct line in filbuf 
        // search str_buf in filbuf which is of errfilelen length bytes 
        int len = local_status.errfilelen;
        char *p = local_strstr (local_status.filbuf, str_buf,len); 
        char *file = local_status.filbuf;
#if !defined (STAND_ALONE)
        int level;
#endif
        if (p != NULL)  {
            p = p + strlen (str_buf) + 1;  /* skip the str token */
            while (((p - file) < len) && (*p == ' '))
                p++;     /* skip spaces */

            /* check for level */
            if (local_status.not_sever == TRUE)  {
                if ((*p == '@') && (*(p+2) == '@'))  {
#if !defined (STAND_ALONE)
                   level = *(p+1) - '0';

                   if( tr_sp && (level < tr_sp->err_level))  { /* no need to display */
                      TR_DEBUG2(ERROR_PROCESSOR,BIT_3,0,
                      "End load_body().level %d,tr_sp->err_level %d",
                           level,tr_sp->err_level);
                       local_status.low_level = TRUE;
		       delete [] str_buf;
                       return TRUE;  /* do not process this message */
                   }
#endif // end !defined(STAND_ALONE)

                   p = p + 3;      /* skip level */
                   while (((p - file) < len) && (*p == ' '))
                       p++;     /* skip spaces */
                }
            }

	    // NOTE: Hrm... need to make this string class compliant

            char *start = p;
            int i = 0;
            /* copy the error msg, constant 50 means save some spaces
               for header buffer */
            while ((i < max_len ) && ((*p != '\n') || ((*p == '\n')
                && (*(p + 1) != '!'))) && ((p - file) < len)) {
                 p++;
                 i++;
            };

	    err_str.copy( start, i );
	    err_str.concat( "\n" );

	    ret_val = TRUE;
        }
        else  {
            err_str.sprintf( "Can't find the error message %s in file %s.\n",
                     err_key.getSafeString(), EV_NS(local_status.errfile) );
            ret_val = FALSE;
        }
     delete [] str_buf;
    }
    else  {          /* if there is no tr_err_msg.txt */
       err_str.sprintf( "Can't find tr_err_msg.txt, error message is %s.\n",
		err_key.getSafeString() );
       ret_val = FALSE;
    }

    return ret_val;
}


#if !defined (STAND_ALONE)
/////////////////////////////////////////////////////////////////////////////
// Load error messages according to different error types. 
/////////////////////////////////////////////////////////////////////////////
static void
ev_load_txtbuf(EV_ErrorData::TYPE error_type, int uxerrno)
{

    switch (error_type)  {
       case EV_ErrorData::UNIX_INTERNAL:
           char szError[1024];
           sprintf (local_buf.txt, "%s: %s\n",
                                           EV_NS(local_buf.e_str),
                                           EV_NS(strerror_r(uxerrno, szError, 1024)));
           break;
       case EV_ErrorData::X_INTERNAL:
           sprintf (local_buf.txt, "X error : %s\n",EV_NS(local_buf.e_str));
           break;
       case EV_ErrorData::RPC_INTERNAL:
           sprintf (local_buf.txt, "RPC error : %s\n", EV_NS(local_buf.e_str));
           break;
       case EV_ErrorData::EV_INTERNAL:
           if (local_buf.e_str != NULL)
               load_txtbuf();
           else sprintf(local_buf.txt,"Null Error String");
           break;	
       default:
           sprintf (local_buf.txt, 
                   "UNKNOWN error type %s: error string %s, errno %s\n",
                   EV_NS(local_buf.t_str),
		   EV_NS(local_buf.e_str),
		   EV_NS(local_buf.errno_buf));
           // if the message type is not expressed correctly,
           // we can't ask user for a proper response
           local_status.unknown_type = TRUE;
           break;
    }
}
#endif


/////////////////////////////////////////////////////////////////////////////
// 
/////////////////////////////////////////////////////////////////////////////
static void
tr_load_txtbuf(err_type error_type,int uxerrno)
{

    switch (error_type)  {
       case ERR_UNIX:
           char szError[1024];
           sprintf (local_buf.txt, "%s: %s\n",
                                           EV_NS(local_buf.e_str),
                                           EV_NS(strerror_r(uxerrno, szError, 1024)));
           break;
       case ERR_X:
           sprintf (local_buf.txt, "X error : %s\n",EV_NS(local_buf.e_str));
           break;
       case ERR_RPC:
           sprintf (local_buf.txt, "RPC error : %s\n", EV_NS(local_buf.e_str));
           break;
       case ERR_TR:
           if (local_buf.e_str != NULL)
               load_txtbuf();
           else sprintf(local_buf.txt,"Null Error String");
           break;	
       default:
           sprintf (local_buf.txt, 
               "UNKNOWN error type %s: error string %s, errno %s\n",
               EV_NS(local_buf.t_str),
	       EV_NS(local_buf.e_str),
	       EV_NS(local_buf.errno_buf));
           // if the message type is not expressed correctly,
           // we can't ask user for a proper response
           local_status.unknown_type = TRUE;
           break;
    }
}

/////////////////////////////////////////////////////////////////////////////
// 
/////////////////////////////////////////////////////////////////////////////
static void
load_head()
{
    char host[40] = "";
    char preamble[500] = "";
/* MMC 4/4/94 - replace gethostname with sysinfo */
    gethostname( host, sizeof(host) );
/* MMC */
    host[sizeof(host)-1] = '\0';
    char buf_passw[1024];
    int rc;
    struct passwd password;
    struct passwd *pw = NULL;

    rc = getpwuid_r(getuid(), &password, buf_passw, 1024, &pw);

    if (pw == NULL)
    {
        if (rc != 0)
            errno = rc;
    }

#if !defined (STAND_ALONE)
    sprintf( preamble, "%s\t%9s\t%s\t%s\t%s\t", 
		EV_NS(ev_GetTargetName()),
		EV_NS(host),
		EV_NS(pw && pw->pw_name ? pw->pw_name : "USER"),
		EV_NS(tr_program_name),
		EV_NS(tr_gettime()));
#else
    sprintf( preamble, "%s\t%9s\t%s\t%s\t", 
		EV_NS(ev_GetTargetName()),
		EV_NS(host),
		EV_NS(pw && pw->pw_name ? pw->pw_name : "USER"),
		EV_NS(tr_gettime()));
    
#endif // end !defined(STAND_ALONE)

//Deleted this bogus free statement - frees unallocated memory!!!!!
//-mpb- 08/19/98
//    free( (char *)pw );
    
    sprintf(local_buf.head,"%s %s: %s: %s, %s:\n",
		EV_NS(preamble),
		EV_NS(local_buf.s_str),
		EV_NS(local_buf.m_str),
		EV_NS(local_buf.f_str),
		EV_NS(local_buf.line_buf));

}     /* end of load_head */

/////////////////////////////////////////////////////////////////////////////
// When a fatal error occurrs, this routine is called to do exiting. 
/////////////////////////////////////////////////////////////////////////////
static void
call_cleaner()
{
    // evtc process is handled differently than everything else. All FATAL
    // errors are considered run time faults and thus recoverable.

    if (!tr_sw_test_program)  {
#if !defined(STAND_ALONE)
    	if (ev_i_am_utlrt)
	    throw LTXC::Exception::ResetExecution();
    	else if (ev_i_am_evtc || ev_i_am_evrt) {
	    ev_RuntimeFault(0, "");
	    return;
    	}
#endif
       if (cleaner != 0)  {
           if (local_status.fatal_once == FALSE)  {
                local_status.fatal_once = TRUE;
#if defined (PHASE_EV_LIB) || defined (PHASE_EXEC_LIB)
		ev_mtbfErrorLog(0, "crash", tr_program_name, NULL, local_status.fatal_once );
#endif
		cleaner(0);
           }           
           else tr_cleanup();
       } 
       else tr_cleanup ();
    }
}

#if !defined (STAND_ALONE)

//------------------------------------------------------------------------------
// A conversion from legacy EV_ErrorData severity to the new UTL severity
UTL_ERR_CODE GetUTLErrorCodeFromLegacyEvSeverity( EV_ErrorData::SEVERITY severity )
{
   switch( severity )
   {
      case EV_ErrorData::C_NO_LOG:
      case EV_ErrorData::C_ADVISORY: return UTL_ERR_GENERIC_ADVISORY;
      case EV_ErrorData::C_EVERROR: return UTL_ERR_GENERIC_WARNING;
      case EV_ErrorData::C_CONTINUE: return UTL_ERR_GENERIC_OK_DIALOG;
      case EV_ErrorData::C_YES_NO:   return UTL_ERR_GENERIC_YES_NO_DIALOG;
      case EV_ErrorData::C_SEVERE:
      case EV_ErrorData::C_XSEVERE:  return UTL_ERR_GENERIC_CRITICAL;
      case EV_ErrorData::C_FATAL:
      case EV_ErrorData::C_SILENT_FATAL:
      case EV_ErrorData::C_FORCED_FATAL: return UTL_ERR_INTERNAL;
      default:
         break;
   }
   return UTL_ERR_GENERIC_ADVISORY;
}

/////////////////////////////////////////////////////////////////////////////
// This routine is called by user programs. 
/////////////////////////////////////////////////////////////////////////////

int
ev_error_handler(EV_ErrorData::SEVERITY severity, const char *module,
             EV_ErrorData::TYPE error_type, const char *err_string,int uxerrno,
             const char *sccs,int lineno, ...)
{
   if( severity == EV_ErrorData::C_SILENT_FATAL )
   {
      call_cleaner();
      return 1;
   }

   extern LTXC::Cosmos::Mutex utl_error_nestable_key;
   LTXC::Cosmos::Mutex::Lock mutex_lock( utl_error_nestable_key );

 tr_error_count++;    // trillium regressional test variable

 get_err_txt_file();  // open tr_err_msg.txt file

 init_local_err();

 if (severity <= EV_ErrorData::START_SEVERITY || 
                      severity >= EV_ErrorData::END_SEVERITY)
     local_status.unknown_severity = TRUE;
 if (error_type <=  EV_ErrorData::START_TYPE || 
                      error_type >= EV_ErrorData::END_TYPE)
     local_status.unknown_type = TRUE;
 else if (error_type == EV_ErrorData::EV_INTERNAL && err_string == NULL)
     local_status.unknown_string = TRUE;
 if ((severity != EV_ErrorData::C_EVERROR) && (severity != EV_ErrorData::C_SEVERE)
          && (severity != EV_ErrorData::C_XSEVERE) && 
     ( severity != EV_ErrorData::C_SILENT_FATAL ) &&
          (severity != EV_ErrorData::C_FATAL) && (severity != EV_ErrorData::C_FORCED_FATAL)) 
     local_status.not_sever = TRUE;
 else local_status.not_sever = FALSE;

   ERR_DISPLAY_HINT display_backup = local_status.msg_display;
   if( severity == EV_ErrorData::C_SILENT_FATAL ) local_status.msg_display = NOT_OUT;

 local_buf.s_str = aoaSeverityName(severity);
 local_buf.m_str = module;
 local_buf.t_str = aoaErrTypeName(error_type);
 local_buf.e_str = err_string;
 sprintf(local_buf.errno_buf, "%d",uxerrno);
 local_buf.f_str = sccs;
 sprintf(local_buf.line_buf,"%d",lineno );

 load_head();
 ev_load_txtbuf(error_type,uxerrno);

 // following line might cause core dump if message in tr_err_msg.txt
 // does not match with the parameters passed in
 va_list ap;
 va_start(ap,lineno /*local_buf.txt*/);
 vsprintf ( local_buf.body, local_buf.txt, ap); 
 va_end(ap);

 char msg[MSGBUF];
 local_strcat(msg,local_buf.head,local_buf.body,MSGBUF);

 // Determine caller's intention of outputing the error status.
 EV_ErrorStatus::HINT hint1 = ev_get_error_hint();
 // if the caller decided to let the user response the error
 if (local_status.low_level == TRUE)  {
       ev_error_status_log (-1, msg,severity,
           local_buf.m_str, error_type,
           err_string,uxerrno,sccs,lineno,
           FALSE);
     return 1;  // return YES or CONTINUE
 }

 if (hint1 != EV_ErrorStatus::FORCE_RETURN 
     && hint1 != EV_ErrorStatus::SUGGEST_RETURN &&
     !(hint1 == EV_ErrorStatus::SEVER_ONLY && 
       local_status.not_sever == FALSE))  {

       ev_error_status_log (-1, msg,severity,
           local_buf.m_str, error_type, err_string,uxerrno,
           sccs,lineno,TRUE);


       UTL_ERR_CODE error_code = GetUTLErrorCodeFromLegacyEvSeverity( severity );
       char message[MSGBUF] = "";
       if( local_buf.body )
       {
          int len = strlen( local_buf.body );
          strncpy( message, local_buf.body, MSGBUF );
          message[len] = '\0';
       }
       int result = UTL_ReportError( error_code, message, module, sccs, lineno );
       UTL_ProcessErrorLog( UTL_ERR_PROCESS_CONTEXT_NONE );

       if( severity == EV_ErrorData::C_SILENT_FATAL )
          local_status.msg_display = display_backup;
       return result;
 }
 else

 { // if the caller don't want the user handle the error
       ev_error_status_log (-1, msg,severity,
           local_buf.m_str, error_type,
           err_string,uxerrno,sccs,lineno,
           FALSE);
     return 1;  // return YES or CONTINUE
 }
}

#endif // end !defined(STAND_ALONE)



/////////////////////////////////////////////////////////////////////////////
// A enVision internal software error reporting call.
/////////////////////////////////////////////////////////////////////////////

UTL_ERR_CODE GetUTLErrorCodeFromLegacySeverity( Severity severity );

int tr_error_handler(Severity severity, statement_id module, err_type error_type,
                     const char *err_string, int uxerrno, const char *sccs, int lineno,
                     ...) {
  auto err_code = GetUTLErrorCodeFromLegacySeverity(severity);
  auto utl_severity = UTL_ErrorInfoBase::ObtainSeverity(err_code);
  
  auto it = trErrorCnts.find(utl_severity);
  if (it != trErrorCnts.end())
    it->second += 1;
  else
    trErrorCnts[utl_severity] = 1;
    
  if (InUipcUseExceptions())
  {
    switch(utl_severity)
    {
      // Other than advisory and warning, everything else should be handled
      // by the default error handler as they would be critical, fatal,
      // or require a dialog.
      // Note that the OK dialog is put here as we don't need an OK when
      // the error came from another tool.
      case UTL_ERR_ADVISORY:
      case UTL_ERR_WARNING:
      case UTL_ERR_DIALOG_OK:
      {
        UipcErrorHasOccurred() = true;
        return 0;
      }
      default:
        break;
    }
  }
va_list ap;

  va_start(ap,lineno);

  // Now output the error message
    int result = tr_error_handler_va(severity, module, error_type, err_string, uxerrno, sccs, lineno, ap);

    return result;
  }


// The purpose of this class is to limit recursion in tr_error_handler_va.  There is a case
// where tr_error_handler will infinitely recurse, crash on stack overflow and never give a
// clue to the user.  On the other hand there are cases where tr_error_handler recurses
// because some basic machinery it uses is hosed and it tells the user just before it 
// crashes.  The value of 10 for the number of allowed recursive calls is somewhat 
// arbitrary.

class LimitRecursion {
static boolean inError;
static int     count;

public:

  LimitRecursion() {                         if (!count) inError = FALSE;  count++;}
 ~LimitRecursion() {if (count > 0) count--;  else        inError = FALSE;}

  boolean isInError() {return inError;}

  void    inErrorNow() {if (count >= 2) inError = TRUE;}
  };


boolean LimitRecursion::inError = FALSE;
int     LimitRecursion::count   = 0;

//------------------------------------------------------------------------------
// A conversion from legacy severity to the new UTL severity
UTL_ERR_CODE GetUTLErrorCodeFromLegacySeverity( Severity severity )
{
   switch( severity )
   {
      case ERR_NO_LOG:
      case ERR_ADVISORY: return UTL_ERR_GENERIC_ADVISORY;
#if !defined (STAND_ALONE)
      case ERR_EVERROR:  return UTL_ERR_GENERIC_WARNING;
#else // EVERROR in standalone generates a critical error that outputs as 'Error' but does not throw an exception
      case ERR_EVERROR:  return UTL_ERR_GENERIC_CRITICAL;
#endif
      case ERR_CONTINUE: return UTL_ERR_GENERIC_OK_DIALOG;
      case ERR_YES_NO:   return UTL_ERR_GENERIC_YES_NO_DIALOG;
      case ERR_SEVERE:
      case ERR_XSEVERE:  return UTL_ERR_GENERIC_CRITICAL;
      case ERR_FATAL:
      case ERR_SILENT_FATAL:
      case ERR_FORCED_FATAL: return UTL_ERR_INTERNAL;
      default:
         break;
   }
   return UTL_ERR_GENERIC_ADVISORY;
}

/////////////////////////////////////////////////////////////////////////////
// A enVision internal software error reporting call.

int tr_error_handler_va(Severity severity, statement_id module, err_type error_type,
                        const char *err_string, int uxerrno, const char *sccs, int lineno,
                        va_list VAlist) {

   if( severity == ERR_SILENT_FATAL )
   {
      call_cleaner();
      return 1;
   }

   extern LTXC::Cosmos::Mutex utl_error_nestable_key;
   LTXC::Cosmos::Mutex::Lock mutex_lock( utl_error_nestable_key );

ERR_DISPLAY_HINT     display_backup;
int                  result;
char*                body = local_buf.body;
char*                p    = body;
char                 msg[MSGBUF];
LimitRecursion       limitRecursion;                // Used to control boolean that prevents 
                                                    // entering this function recursively!
  if (limitRecursion.isInError()) return TRUE;      // And this is the way out if we are

  limitRecursion.inErrorNow();                      // Here we set the flag so we won't

  #if !defined (STAND_ALONE)
    tr_error_count++;                               // trillium regressional test variable
  #endif

  get_err_txt_file(); init_local_err();             // open tr_err_msg.txt file

  if (severity <= FIRST_SEVERITY || severity >= UNKNOWN_SEVERITY) 
                                                       local_status.unknown_severity=  TRUE;
  if (error_type <=  FIRST_ERR_TYPE || error_type >= UNKNOWN_ERR_TYPE)
                                                       local_status.unknown_type    =  TRUE;
  else if (error_type == ERR_TR && err_string == NULL) local_status.unknown_string  =  TRUE;
  
  if (severity != ERR_EVERROR && severity != ERR_SEVERE && severity != ERR_XSEVERE && 
      severity != ERR_FATAL   && severity != ERR_SILENT_FATAL && severity != ERR_FORCED_FATAL) 
                                                       local_status.not_sever       =  TRUE;
  else                                                 local_status.not_sever       = FALSE;
  
  display_backup = local_status.msg_display;
  
  if (severity == ERR_SILENT_FATAL)                    local_status.msg_display   = NOT_OUT;

  local_buf.s_str = errSeverityName(severity);
  local_buf.m_str = statement_id_to_name(module);
  local_buf.t_str = ErrTypeName(error_type);
  local_buf.e_str = err_string;
#if !defined (STAND_ALONE)
  sprintf(local_buf.errno_buf, "%d",uxerrno);
  local_buf.f_str = sccs;
  sprintf(local_buf.line_buf,"%d",lineno );
#endif

  load_head(); tr_load_txtbuf(error_type,uxerrno);

  // following line might cause core dump if message in tr_err_msg.txt does not match with 
  // the parameters passed in

  vsprintf(p, local_buf.txt, VAlist); va_end(VAlist);
  strncpy( local_buf.pure_str, p, MSGBUF-1); // 115735 2007-09-17 MEM for gdt support

  // log error msg to the status list, so that the caller can check later what had happened

  local_strcat(msg, local_buf.head, body, MSGBUF);

  EV_ErrorStatus::HINT hint1 = ev_get_error_hint();

  // if the caller decided to let the user response the error 

  if (local_status.low_level == TRUE) {

    ev_error_status_log(-1, msg, err2aoaSeverity(severity), local_buf.m_str,
                        (EV_ErrorData::TYPE)error_type, err_string, uxerrno, sccs, lineno,
                        FALSE
                        );
    return 1;                                                    // return YES or CONTINUE
    }

  if (hint1 != EV_ErrorStatus::FORCE_RETURN && hint1 != EV_ErrorStatus::SUGGEST_RETURN && 
    !(hint1 == EV_ErrorStatus::SEVER_ONLY   && local_status.not_sever == FALSE)) {

    ev_error_status_log(-1, msg,err2aoaSeverity(severity), 
                        local_buf.m_str, err2aoaTYPE(error_type), err_string, uxerrno, 
                        sccs, lineno, TRUE
                        );

#if !defined(STAND_ALONE)
    if( !tr_sp )
    {
       fprintf( stderr, "tr_sp is null.  Can't report to error tool.  "
                "The following message is reported.\n" );
       fprintf( stderr, "Severity:%s, StatementId: %s, File: %s, Line: %d\n"
                "ERROR: %s\n",
                EV_NS( local_buf.s_str ), EV_NS( local_buf.m_str ),
                EV_NS( sccs ), lineno, EV_NS( err_string ));
       return 0;
    }

      // If get here, we're about to bring up the error tool.
      // This means the production will be halted.
      // Send the alarmSet notifiation to registered clients
      STS sts;
      struct timeval tp;
      GenerateStateNotification *notify = NULL;
      char errDesc[128] = "";
      // Create a new connection to nicif every time this happens
      // This ensures we have the correct socket connection.
      SOCK_IPC* the_socket = MTP_Client::GetSocket(eNicif, sts);
      if((the_socket != NULL) && ( sts.ok() == YES ))
          notify = new GenerateStateNotification(the_socket, tr_sp->test_head+1, sts);
      else
          notify = NULL; 

      sprintf(errDesc, "%s (Type=%s, level=%s)", local_buf.m_str, ErrTypeName(error_type), errSeverityName(severity));
      
      if (notify)
      {
          gettimeofday(&tp, NULL);
          sts.clear();
          notify->alarmChange(EVX_ALARM_SET, RUNTIME_ERROR, tp.tv_sec, errDesc, sts);
          if (sts.ok() != YES)
              fprintf(stderr, "tr_error_handler_va(): failed to send alarmSet notification: %s\n", sts.msg());
      }
#endif // end !defined(STAND_ALONE)

      UTL_ERR_CODE error_code = GetUTLErrorCodeFromLegacySeverity( severity );
#if !defined (STAND_ALONE)
      result = UTL_ReportError( error_code, body ?: "", module, sccs, lineno );
#else
      result = UTL_ReportError( error_code, body ?: "", NULL, NULL, 0 );
#endif      
      UTL_ProcessErrorLog( UTL_ERR_PROCESS_CONTEXT_NONE );
   
#if !defined(STAND_ALONE)
      // Read the user's respond from the error tool
      // Send the alarmCleared notification to registered clients
      if (notify)
      {
          gettimeofday(&tp, NULL);
          sts.clear();
          notify->alarmChange(EVX_ALARM_CLEAR, RUNTIME_ERROR, tp.tv_sec, errDesc, sts);
          if (sts.ok() != YES)
              fprintf(stderr, "tr_error_handler_va(): failed to send alarmCleared notification: %s\n", sts.msg());
      }

      
      // Done. Delete the notify object
      if (notify)
          delete notify;
#endif // end !defined(STAND_ALONE)

    if (severity == ERR_SILENT_FATAL) local_status.msg_display = display_backup;

    return result;
    }

  else {                              // if the caller don't want the user handle the error

    ev_error_status_log(-1, msg, err2aoaSeverity(severity), local_buf.m_str, 
                        err2aoaTYPE(error_type), err_string, uxerrno, sccs, lineno, FALSE);

    return 1;                                                    // return YES or CONTINUE
    }
  }


#if !defined(STAND_ALONE)

enum {ContextLineLng = 80};


ErrorBody::ErrorBody(char* b, int noBody) {body = p = endEol = b; end = body + noBody;}



void ErrorBody::add(ev_type type, const char* name) {
const char* typeStg;

  typeStg = ev_GetTypeStr(type); add(typeStg ? typeStg : "Unknown Type", name);
  }


void ErrorBody::add(const char* label, const char* desc) {
int lng;

  if (label && desc && *desc) {

    lng = strlen(label) + strlen(desc) + 4;
    if (p + lng >= end)
       return;

    if( p > body )
       p += sprintf( p, ", " );
    
    p += sprintf(p, "%s: %s", label, desc);
    }
  }


#endif

