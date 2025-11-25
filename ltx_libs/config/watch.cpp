/////////////////////////////////////////////////////////////////////////////
// watch.c // This program will tail a file into a label widget.  The filename
////////////  must be passed in as an argument to the program.
// In order to make the file tail nicely into a single line, watch removes any
// blank lines it encounters.  It also removes trailing newlines
// and prints them at the beginning of the next message.
/////////////////////////////////////////////////////////////////////////////
//
//   Revision History:
//   ~~~~~~~~~~~~~~~~~
//   10-02-99      alam    Added command line arguments to support
//                         CDE and other files
//   05-Apr-95     dano    Made sense if errorlog file mv'ed.  Now it should
//                             handle multiple simultaneous logins properly.
//                         Now watches errorlog, errorlog.old, & errorlog.older.
//   09-Jan-95     wendy   fixed so that no warning on compile
//   28-Nov-94     dano    ltxhome_fopen()'s with "a+" 'stead of "w" so if the file 
//                             is not there, it will create one.
//   07-Nov-94     dano    Created.

#include <util/ltx_trans_path.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <unistd.h>

#include <Xm/Label.h>

#include "include/ltx_std.h"

#define NUMFILES 4     

static FILE *fp[NUMFILES];
static XtAppContext app;
static char count=0;
static ino_t previous_ino;
static char statFile[MAX_PNAME];
static char customFile[MAX_PNAME] = "";

void openFiles(void)
    {
    const char *fileName[NUMFILES]={ "errorlog", "errorlog.old", "errorlog.older","" };
    int j,num_files;
    char temp[MAX_PNAME], name[255];
    struct stat buf;

    strncpy(name, getenv("HOME"), 255); // HOME is setup by login.

    if (!strcmp(customFile,""))
 	num_files = NUMFILES - 1;
    else
	num_files = NUMFILES;
    
    for (j=0; j<num_files; j++)
	{
	if (j == (NUMFILES - 1))      //customFile is defined
	    strcpy(temp,customFile);
	else
	    sprintf(temp, "%s/.dt/%s", name, fileName[j]);
	
	if ((fp[j]=ltxhome_fopen(temp, "a+")) == NULL) // Open so if there is no file,
	    {                                 // one will be created.
	    perror("watch.fopen");
	    exit(1);
	    }
        
	ltx_chmod(temp, S_IRWXU | S_IRWXG | S_IRWXO); // Open file up.
	fseek(fp[j], 0, SEEK_END);  // Go to end of file.
	}
	
    // This is the file we monitor for a change in inode.
    if (!strcmp(customFile,""))
	snprintf(statFile, MAX_PNAME, "%s/.dt/%s", name, fileName[0]);
    else
	strcpy(statFile,customFile);  
    //}
   
	
    // Store inode number for 'errorlog' file.  This number appears to change
    // only when the file is mv'ed.  In that case, we want to reopen the files
    // so we get the most current errorlog file.
    
    ltx_stat(statFile, &buf);
    previous_ino=buf.st_ino;
    }

void checkFile(XtPointer cli_data, XtIntervalId *)
    {
    char string[1024];
    Widget *label2=(Widget *)cli_data;
    XmString Xstr;
    struct stat buf;
    int j,num_files;

    if (!strcmp(customFile,""))
 	num_files = NUMFILES - 1;
    else
	num_files = NUMFILES;
    
    for (j=0; j<num_files; j++)
        while(1)
            {
            if (fgets(string, 1024, fp[j]) != NULL)  // If something new in a file.
                {
                if (string[0] != '\n')  // If it's not just a blank line.
                    {
                    string[strlen(string)-1]='\0'; // Set trailing newline to NULL.
                    
                    Xstr=XmStringCreateSimple(string);  // Change label text.
                    XtVaSetValues(*label2,
                                  XmNlabelString, Xstr,
                                  NULL);
                    XmStringFree(Xstr);
                    // Check again in 100mS, so the max update rate is
                    // <10 lines/second; This is visually pleasing.
                    XtAppAddTimeOut(app, 100, checkFile, (XtPointer)label2); 
                    return;
                    }
                }
            else
                break;
            }
    
    // Check again in 1 sec.
    XtAppAddTimeOut(app, 1000, checkFile, (XtPointer)label2);
    if (++count == 5)
        {
        if (ltx_stat(statFile, &buf) == 0) // stat 'errorlog'
            if (buf.st_ino != previous_ino) // Assume file name changed!
                {                              // Change label text.
                Xstr=XmStringCreateSimple(const_cast<char *>("watch: Errorlog file has been moved. Resyncing"));
                    XtVaSetValues(*label2,
                                  XmNlabelString, Xstr,
                                  NULL);
                    XmStringFree(Xstr);
                for (j=0; j<NUMFILES; j++)
                    fclose(fp[j]);
                openFiles();  // Re-open files.
                }
        count=0;
        }
    return;
    }


void getArgs(int argc, char *argv[])
    {
    for (int i=1;i<argc;i++)
	{
	if (!strcmp(argv[i],"-f"))
	    {
	    if (++i >= argc)
		{
		perror("Missing argument for -f");
		exit(1);
		}
	    else
		strcpy(customFile,argv[i]);

	    }

	}   
    
    }

int main(int argc, char *argv[])
    {
    Widget toplevel, label;
    XmString Xstr;
    const char *fallbacks[] = { "Watch.geometry: 700x15", NULL };

    //get the command line arguments
    getArgs(argc,argv);
    
    openFiles();
        
    toplevel = XtVaAppInitialize (&app, "Watch", NULL, 0,
        &argc, argv, const_cast<char **>(fallbacks), NULL);

    Xstr=XmStringCreateSimple(const_cast<char *>(" LTX Status Window")); // Opening string.

    label=XtVaCreateManagedWidget("label", xmLabelWidgetClass, toplevel,
                                  XmNlabelString, Xstr,
                                  XmNalignment, XmALIGNMENT_BEGINNING,
                                  NULL);
    XmStringFree(Xstr);

    XtAppAddTimeOut(app, 1000, checkFile, (XtPointer)&label);
    
    XtRealizeWidget (toplevel);

    XtAppMainLoop (app);
    
    exit(0);    
    }
