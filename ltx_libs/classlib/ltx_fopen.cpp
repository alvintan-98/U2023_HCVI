//
// Revision History
// ~~~~~~~~~~~~~~~~ 
// 18-Sep-94   alb      changed ltx_fopen to use filename expand_tilde_name
// 06-06-94    alski    D-Day's 50th and created.
//

#include <stdlib.h>
#include <stdio.h>
#include <sys/types.h>
#include <sys/param.h>
#include <unistd.h>
#include <errno.h>

#include "include/filename.hxx"

//
// ltx_fopen - works like fopen but does more processing.
//
FILE *ltx_fopen (TEXT *szFilePath, const char *szMode, STS &sts)
    {
    TEXT   szFullFilePath [MAXPATHLEN];
    FILE  *fOpenFile;

    // Expand ~ in the name
    if (szFilePath [0] == '~')
        {  
        strcpy (szFullFilePath, expand_tilde_name (szFilePath));
        }
    else
        {
        strcpy (szFullFilePath, szFilePath);
        }

    // Attempt to open the file.
    if ((fOpenFile = ltxhome_fopen (szFullFilePath, szMode)) == NULL)
        {
        sts.error (UNIX_STS, "Failure to open file:");
        return (NULL);
        }
    else
        {
        return (fOpenFile);
        }
    }

//
// ltx_getHomeDir - returns the home directory of the user.
//
TEXT *ltx_getHomeDir (passwd& password)
    {
        uid_t     uid         = getuid();

        char buf_passw [1024];
        int rc;
        struct passwd *passwdEntry = NULL;

        rc = getpwuid_r(uid, &password, buf_passw, 1024, &passwdEntry);
        if (passwdEntry == NULL)
        {
            if (rc != 0)
                errno = rc;
            return NULL;
        }
        return (passwdEntry->pw_dir);
    }


