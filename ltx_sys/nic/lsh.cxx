////////////////////////////////////////////////////////////////////////////////
///// LSH.C   // This program will forn and exec a Korn shell.  It sets the shell's
///////////////  environment to NULL except for a default PATH.  Other arguments
//               passed in are shoveled off to the shell.
//
// Revision History:
// ~~~~~~~~~~~~~~~~~
//   96-11-04     tomb   Correctly access command-line arguments passed to an
//                       "lsh" script from an aegis shell (/com/sh) (SPR 8501).
//   95-11-02     shm    Removed environment settings. However, "ENV" is set to NULL.
//   15-Mar-95    dano   Ides of March and Made parent wait for child.
//                          (Request of Mr. T).
//   14-Mar-95    dano   Added HOST_OS and SYSTYPE to environments.
//   13-Mar-95    dano   Changed to lsh for script running.
//   11-Jan-95    dano   Created (actually, this is the date I added the
//                           revision history).
////////////////////////////////////////////////////////////////////////////////

////////// To Do:
// Nothing.

////////// Includes:
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

////////// Defines:
#define ENVSTRINGLEN 32 // Shound be sufficient
#define ENVSTRINGROOM 27  // Length - 5




////////// Prototypes: 

////////// Global Vars:  

////////// Functions:
////////////////////////////////////////////////////////////////////////////////
int main(int, char *argv[])
    {
    static char kshName[4]="ksh";   // if needed, but I wanted it to be FAST.

    const char *variable = "_";
    char *value;

    //if a shell start up file is given
    char env[ENVSTRINGLEN];
    if (strcmp(argv[1], "NO_LSHRC"))
        sprintf(env,"ENV=%s",argv[1]);    
    else
        sprintf(env, "ENV=");
    putenv(env);

    if ((value = (char *)malloc (BUFSIZ)) == NULL)
            {
            fprintf(stderr, "lsh: Cannot allocate required memory.\n");
            exit (1);
            }
    if (((value = getenv (variable)) != NULL) && (strcmp (value, "/com/sh")))
            {
            argv[1]=kshName; // Make argv[1] point to name of ksh.
            argv++; // Effectively ignore the current argv[0].
            }
        else
	    argv[0]=kshName; // Make argv[0] point to name of ksh.

    if(execv("/bin/ksh", argv) != 0)
            fprintf(stderr, "lsh: Error 'exec'ing new process.\n");
            
    exit(1);
    return(0);
    }
