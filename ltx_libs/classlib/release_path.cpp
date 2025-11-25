#include <sys/param.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include "include/paths.h"
#include "include/util.h"

char* DefaultSWReleasePath;                 // default is /opt/ltx/ltx_os
char DefaultSWReleaseName[MAXNAMELEN];

static char* release_name(const char* path);
static int valid_release_path(const char* ltx_path);


//-h- static char* releaseName(const char* path)
//
//       path - release link to be tested
// When the specified path is a link, returns the name of the release; else,
// returns NULL.
static char* release_name(const char* path)
{
    static char release[MAXPATHLEN];
    const char releases_subdir[] = "/releases/";
    char* p;

    int len = readlink(path, release, MAXPATHLEN);
    if (len > 0)
    {
        release[len] = '\0';
        p = strstr(release, releases_subdir);
        if (p)
        {
            p += strlen(releases_subdir);
            char* t = strchr(p, '/');
            if (t)
                *t = '\0';
        }
        else
            p = NULL;
    }
    else
        p = NULL;

    return p;
}

void resolve_release_path()
{
    const char var_ltx_path[] = "LTX";
    const char user_ltx_path[] = "~/.ltx";
    const char default_ltx_path[] = "/opt/ltx";
    const char last_chance[] = "/ltx";
    char* p;
    char user_ltx[MAXPATHLEN];

    if ((p = getenv("LTXHOME")))
    {
    	char* pbuild = short_build_info();
        if (pbuild)
        {
        	strcpy(DefaultSWReleaseName, pbuild);
	    	static char path[MAXPATHLEN];
        	strcpy(path, "/opt/ltx/ltx_os");
        	DefaultSWReleasePath = path;
			return;
        }    
    }

    if ((p = getenv("LTX")))
    {
        if (valid_release_path(p))
            return;
    }

    resolve_tilde((char *)user_ltx_path, user_ltx);
    if (valid_release_path(user_ltx))
        return;

    if (valid_release_path(default_ltx_path))
        return;

    if (valid_release_path(last_chance))
        return;

    fprintf(stderr,
            "evx: Can not find an installation of the LTX evx software, \n"
            "     because:\n"
            "       1) the %s environment variable is not properly set, and\n"
            "       2) %s does not exist, and\n"
            "       3) %s does not exist, and\n"
            "       4) %s does not exist\n"
            "     or one or more of the above exist but do not contain the \n"
            "     the ltx_os link to an accessible installation of the LTX"
            "     evx software\n",
            var_ltx_path, user_ltx_path, default_ltx_path, last_chance);
    exit(1);
}

//-h- static Boolean valid_release_path(const char* test_path)
//
//       test_path - pathname of a directory that should contain a link to an
//       ltx software release (example: /opt/ltx)
// When the specified path appears to be valid:
//    1) copies test_path to valueLTX
//    2) copies the name of the release to DefaultSWReleaseName
//    3) stores a pointer to the release pathname in DefaultSWReleasePath
//    3) returns True
// else, return False;
static int valid_release_path(const char* test_path)
{
    const char RELEASE_LINK[] = "/ltx_os";
    static char path[MAXPATHLEN];
    struct stat buf;

    sprintf(path, "%s%s", test_path, RELEASE_LINK);
    if (stat(path, &buf) || !S_ISDIR(buf.st_mode))
        return 0;

    char* p = release_name(path);

    if (!p)
        return 0;

    strcpy(DefaultSWReleaseName, p);
    DefaultSWReleasePath = path;
    return 1;
}


//
// Local Variables:
// c-file-style: "envision"
// End:
//

