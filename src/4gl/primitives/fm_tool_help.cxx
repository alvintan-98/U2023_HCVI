#include <stdio.h>
#include <limits.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <unistd.h>

#include <primitives.h>

#ifndef FM_TOOL_HELP_H
#include <fm_tool_help.h>
#endif
#ifndef _Xm_h
#include <Xm/Xm.h>
#endif

static int DebugMHelp = 0;  // 130006 -- used to debug the moz stuff

// #define MSG_FLAG "-message"
// #define TITLE_FLAG "-title"

static const char* FindMessageDisplay()
{
   char *path = getenv("PATH");
   const char *msg_cmd = tr_find_file( path, "powerToolMessage" );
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
   char *msg_cmd = NULL;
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
      const char *msg_cmd_1 = tr_find_file( path , "acroread" );
      if ( msg_cmd_1 != NULL )
      {
	 return msg_cmd_1;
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
  TR_DEBUG1 ( UI_SUPPORT, BIT_7, 0, "spawn_pdf_doc(%s)", doc?doc :"NULL" );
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
  TR_DEBUG1 ( UI_SUPPORT, BIT_7, 0, "spawn_html_doc(%s)", doc?doc :"NULL" );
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
  memset( execCmd, 0, sizeof(execCmd));  //clear it
  char pingCmd[1024]; //command string
  memset( pingCmd , 0, sizeof(pingCmd));  //clear it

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
  TR_DEBUG1 ( UI_SUPPORT, BIT_7, 0, "openDoc(%s)", doc?doc :"NULL" );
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


// function to do the actual damage repair caused by the
// local event loop taking the tools expose event and
// not proccessing them :( 12-14-10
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

// use a timer to clean up the moz menu display mess
void xpose_update_delay ( Widget ww, XmTraversalDirection )
{
  XtAppAddTimeOut(XtWidgetToApplicationContext(ww), FIX_UI_DELAY, xpose_update_tool, ww);
}

