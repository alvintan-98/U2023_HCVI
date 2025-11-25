/*******************************************************************************
 *                   Copyright 1997, LTX Corporation, Westwood, MA             *
 * Author : Amit Vaswani                                                       *
 *******************************************************************************/

/* Revision History:
 *
 * 99-08-09   yux    Modified function ltx_transform_path(see detail below) to
 *                   prevent memory leak(but before we set the standard, just
 *                   leave it alone.
 * 97-27-08   amit   Created
 * 97-03-11   amit   Changed declaration of del_ltx in ltx_transform_path from
 *                   char to const char.
 * 97-20-11   amit   Changed value of check_ltx & check_usr_ltx to "/ltx" &
 *                   "/usr/ltx/ltx_os" respec. from "/ltx/" & "/usr/ltx/ltx_os"
 * 97-22-11   amit   Added subroutine ltx_embed_transform_path to deal with
 *                   embedded paths.
 * 98-05-01   amit   Modifed the code to remove "/usr/ltx/ltx_os" based on new
 *                   directory structure.
 * 98-18-02   amit   Added on function ltxhome
 * 98-06-02   amit   Added routines ltx_split_transform_path & ltx_remove
 * 98-06-04   amit   Added on ability to deal with "/opt/ltx/ltx_os"
 */

#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include <sys/types.h>
#include <sys/stat.h>
#include "include/string.hxx"
#include "ltx_trans_path.h"
#include <string>

using namespace std;


/*-h-   const char *ltxhome(void)
 *        Patched to use the DNT path if /VX250 is in the value of LTXHOME.  This patch
 *        should be removed once the real VX250 path is set up.
 *
 *      Returns : The value of environment variable LTXHOME, if it is set.
 *                If LTXHOME is not set, it returns :
 *                a): /opt/ltx/ltx_os, if the link is set.
 *                b): /ltx, if the /opt/ltx/ltx_os link is not set.
 *                
 */
 
const char *ltxhome(void) 
{
    static char* envpath = 0;
    static char real_home[PATH_MAX+1] = "";
    char*        p = NULL;
    
    if (envpath) return envpath;

    envpath = getenv("LTXHOME");
    
    if (envpath)
        {
	p = strstr(envpath, "/VX250");      
	if (p) 
	    strcpy(p, "/DNT");       
	return envpath;
	}

    //if LTXHOME not set, return default
    if (access("/opt/ltx/ltx_os",F_OK) == 0) 
        {
	int ct = 0;
        //added check for full path link, we don't care for relative path link (i.e. link to a
        //file under the same directory, e.g. VX500->DNT under /opt/ltx/ltx_os)
	if (((ct = readlink("/opt/ltx/ltx_os", real_home, PATH_MAX)) > 0) && (*real_home == '/'))
	    {
	    real_home[ct] = '\0'; //null terminate it to be portable
	    return real_home; //prefer to use real path in case OS is changed after
	    }
	else
	    return "/opt/ltx/ltx_os";
	}
    
	return "/ltx"; //don't care for this, this should never happen or it has to be a real path (i.e. not link to /opt/ltx/ltx_os)
    }


/*-h-   char *ltx_transform_path(char *current_name)
 *      current_name - pointer to the string which contains the path to be changed
 *
 *      
 *                            ! ALWAYS RETURNS NEW MEMORY LOCATION. !
 *      IT IS THE USERS RESPONSIBILITY TO USE A TEMPORARY VARIABLE AND DELETE IT USING ' [] '.
 *      EXAMPLE:
 *                Instead of this:
 *
 *		         strcpy(new,ltx_transform_path(name);
 *
 *		  DO THIS:
 *
 *		        const char *temp = ltx_transform_path(name);
 *		        strcpy(new,temp);
 *		        delete [] temp;
 *
 *
 *
 *      Returns : 1): The string unchanged if it does not begin with /ltx or /opt/ltx/ltx_os.
 *                2): If the string begins with /ltx or /opt/ltx/ltx_os, it returns :
 *                    a): Pointer to the string which contains the transformed path if
 *                        LTXHOME is set & length of current_name is <= PATH_MAX.
 *                    b): If LTXHOME is unset it returns:
 *                        i): the string transformed to begin with
 *                            /opt/ltx/ltx_os, if the link is set.
 *                       ii): the string transformed to begin with /ltx, if
 *                            link /opt/ltx/ltx_os is not set.
 *                3): If length of current_name >= PATH_MAX an empty string is returned.
 *
 *     Revision history:
 *     99-08-09    yux    The current implementation of this function has serious problem.
 *                        It either returns a plain char string or a pointer to allocated 
 *                        memory(through str_make), and the caller has no way to tell which 
 *                        case it is, this cuases memory leak since the caller does not know
 *                        if it should free memory; and since this function is used alot, we
 *                        rewrote this function to fix the MLK problem.
 *                        In order to bypass the problem of MLK, which is caused by 
 *                        using str_make on the static char string(note however we can't just
 *                        return the static string, otherwise the return value will overwrite
 *                        the previous value each time this function is called due to the static
 *                        nature), so here we(actually Mike Carney's idea) make an array of 
 *                        static char strings(we think 10 should be safe enough), and a static
 *                        index to determine which string in the array to return, so we can 
 *                        ensure to call this function in a stack frame up to 10 times without
 *                        string over-writing and memory leak.
 *
 *                        ***NOTE*** Call this function at most 10 times within a stack frame,
 *                        otherwise the extra function call will overwrite the previous results.
 *                        If 10 is not enough, make it bigger, but make sure to change all 
 *                        occurances of 10 in this function.
 */
const char *ltx_transform_path(const char *current_name)
{
	const char *ltx = "/ltx/";
	const char *opt_ltx = "/opt/ltx/ltx_os/";

	string result = current_name;	// Default

	if (strncmp(current_name, ltx, strlen(ltx)) == 0)
	{
		result = ltxhome();
		result += '/';
		result += &current_name[strlen(ltx)];
	}
	else if (strncmp(current_name, opt_ltx, strlen(opt_ltx)) == 0)
	{
		result = ltxhome();
		result += '/';
		result += &current_name[strlen(opt_ltx)];
	}

	return str_make(result.c_str());

}


/*-h-  const char *ltx_split_transform_path(const char *current_name)
 *     current_name - Pointer to string which contains the ebedded path to be
 *                    transformed.
 *
 *     Returns: Pointer to the string which contains the transformed path.
 *
 *     This routine splits current_name into strings with space (" ") as the
 *     delimiter. Then it passes each string to ltx_transform_path to perform the
 *     reqd. operation & joins them back again to give the reqd. string.
 *
 *     NOTE : 1) This Function is essentially identical to ltx_embed_transform_path,
 *               except that space is used as a delimiter instead of ":".
 *            2) The Function was created to deal with Cadence Commands :
 *               nic_shell_command, wait_for_nic_shell_command & apollo_cmd
 *
 *     NOTE : Pal - Added checks to allow for whitespaces to be kept in the original
 *            string if the string needs /ltx to be transformed. Also checks for
 *            /ltx in the string, and if not there, returns without running through
 *            the procedure needlessly.
 */
const char *ltx_split_transform_path(const char *current_name)
    {
    char *dup_name;
    char *transform_split_path;
    static char transform_name[PATH_MAX + 1];
    char *split_path;
    char *null_string = NULL;
    char *whitespace_string;       // Copy of original string so we can keep track of whitespaces.
    char *startpos;                // Keeps track of where we currently are in coping whitespaces.
    char *nextpos;                 // Tells startpos where to stop. (when startpos=nextpos)
    int toksize;                   // Size of the current token, so we can increment nextpos and startpos
                                   //   correctly.

    if ( strstr( current_name, "/ltx") == NULL )    // If there is no /ltx, return because we don't want
	return(current_name);                       // this string.

    transform_split_path = (char *) malloc(PATH_MAX + 1);
    strcpy (transform_name, "");
    dup_name = (char *) malloc(strlen(current_name) + 1);
    strcpy(dup_name, current_name);
    whitespace_string = strdup(current_name);       // Initialize whitespace_string to a copy of the real string.

    char* l;
    split_path = strtok_r(dup_name, " ", &l);
    
    const char *temp = ltx_transform_path(split_path);
    strcat(transform_name,temp);
    delete [] (char *)temp;

    startpos = (char *)strstr (current_name, split_path);   // Startpos is set to the beginning of the first token.
    toksize = strlen (split_path);                  // Get the size of the token.
    whitespace_string = (char *) &current_name[toksize];
    
    startpos += toksize+1;                          // Move startpos to the end of the token (start of whitespace)

    strcpy(split_path,"");

    while(split_path)
        {
        if ((split_path = strtok_r(null_string," ", &l)))
	    {
	    if (( nextpos = strstr (whitespace_string, split_path)) != NULL )  // Check to make sure there are more tokens.
		{	    
		toksize = strlen (split_path);  
	    
		// Move the string pointer so there will be no duplicates.
		// I.e. If the string was "This is" and we were finding the token
		// "is", it would find it at the end of th"is".  So we chop the str.
		whitespace_string += toksize;   
		for ( ; startpos <= nextpos; startpos++)  // Loop til startpos=nextpos (have all whitespaces)
		    {
		    strcat (transform_name, " ");         // Each time add a whitespace to transform_name
		    if ( startpos == nextpos)           
			{
			startpos += toksize;              // Move startpos to the end of the next token.
			whitespace_string = startpos;     // Cut the string again.
			}
		    }
		}
        
            const char *temp1 = ltx_transform_path(split_path);
            sprintf(transform_split_path,"%s",temp1);
            strcat(transform_name, transform_split_path);
            delete [] (char *)temp1;
            strcpy(split_path,"");
            }
        }

    if (transform_split_path)
	free(transform_split_path);
    if (dup_name)
	free(dup_name);
    
    return(str_make(transform_name));
    }

/*-h- int ltx_access(const char *pathname, int mode)
 *    pathname - contains the path of the file
 *    mode     - contains the mode for which the file is to be tested for
 *               accessibility
 *
 * This function takes in the path name of a file & the mode in which it is to
 * be tested. It transforms the path of the file using the ltx_transform_path
 * routine & then calls the "access" system call to perform the required
 * function.
 */
int ltx_access(const char *pathname, int mode)
    {
    const char *temp = ltx_transform_path(pathname);
    int tempInt = access(temp, mode);
    delete [] (char *)temp;
    return(tempInt);
    }

/*-h- FILE *ltxhome_fopen(const char *filename, const char *type)
 *     filename points to a character string that contains the name
 *    of the file to be opened.
 *
 * This routine takes the filename , transforms its path using the
 * ltx_transform_path routine & then calls the fopen system call to perform the
 * required function.
 */
FILE *ltxhome_fopen(const char *filename, const char *type)
    {
    const char *temp = ltx_transform_path(filename);
    FILE *tempFile = fopen(temp, type);
    delete [] (char *)temp;
    return (tempFile);
    }


/*-h- int ltx_chmod(const char *pathname, mode_t mode)
 *    pathname points to a character string that contains the name of a file
 *    whose mode is to be changed
 *    mode, the mode constants are defined in the file sys/stat.h
 *
 *    chmod function operates on the specified file & changes it's
 *    permissions. To change the permission, the effective user ID of the process
 *    must equal the owner of the file, or have superuser permissions.
 *
 *    ltx_chmod routine takes the pathname & then changes it's path using the
 *    ltx_transform_path routine, it then calls chmod to perform the reqd. function
 */
int ltx_chmod(const char *pathname, mode_t mode)
    {
    const char *temp = ltx_transform_path(pathname);
    int tempInt = chmod(temp, mode);
    delete [] (char *)temp;
    return (tempInt);
    }

/*-h- int ltx_unlink(const char *pathname)
 *    pathname  points to a character string that contains the file name to be
 *    unlinked.
 *
 *    unlink removes the directory entry & decrements the link count of a file
 *    if there are no links in the file the data is accessible through other
 *    links. The file is not changed if an error occurs.
 *
 *    ltx_unlink changes the path of pathname using the ltx_transform_path &
 *    then calls unlink to perform the reqd. function.
 */
int ltx_unlink(const char *pathname)
    {
    const char *temp = ltx_transform_path(pathname);
    int tempInt = unlink(temp);
    delete [] (char *)temp;
    return (tempInt);
    }

/*-h- int ltx_stat(const char *pathname, struct stat *buf)
 *    stat obtains information about the file pointed to by
 *    pathname. Read. write or execute permission of the named file is not reqd., but
 *    all directories listed in the pathname must be searchable.
 *
 *    ltx_stat changes the path of pathname using ltx_transform_path function &
 *    then calls stat to perform the reqd. function.
 */
int ltx_stat(const char *pathname, struct stat *buf)
    {
    const char *temp = ltx_transform_path(pathname);
    int tempInt = stat(temp, buf);
    delete [] (char *)temp;
    return (tempInt);
    }


/*-h- int ltx_rename(const char *oldName, const char *newName)
 *    Parameters identical to those of rename(2)
 *
 *    Transforms oldName and newName path names using ltx_transform_path and then
 *    invokes the standard Unix rename function on them, returning rename's
 *    return value.
 */
int ltx_rename(const char *oldName, const char *newName)
    {
    const char *tempOld = ltx_transform_path(oldName);
    const char *tempNew = ltx_transform_path(newName);
    int tempInt = rename(tempOld, tempNew);
    delete [] (char *)tempOld;
    delete [] (char *)tempNew;
    return (tempInt);
    }









