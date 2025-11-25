/*******************************************************************************
 *             Copyright 1997, LTX Corporation, Westwood, MA
 *
 * Author: Amit Vaswani
 * ltx_trans_path.h  --  header file for ltx_trans_path.c
 * 
 *******************************************************************************
 */

/* Revision History:
 *
 * 01-03-09    pssm   SPR LTXun14139 - replaced referece to PPC603_TARGET by PPC_TARGET
 * 97-27-08    amit   Created
 * 97-22-11    amit   Added routine ltx_embed_transform_path
 * 98-02-18    amit   Added routine ltxhome()
 * 98-06-02    amit   Added routines ltx_split_transform_path & ltx_remove
 *
 */

#ifndef LTX_TRANS_PATH_H
#define LTX_TRANS_PATH_H

/* My script (replace occurences of "/ltx" with utility routines in C/C++
 * files), inserted #include <util/ltx_trans_path.h> in places where it was not
 * required, this was causing compilation errors while building the Tester
 * Target. Having to identify the files where this happened, would prove messy &
 * time consuming, hence the short cut below.
 */
#ifndef TESTER_TARGET
#ifndef PPC_TARGET

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>


/*-h-   const char *ltxhome(void)
 *
 *      USAGE   : ltxhome()
 *
 *      EXAMPLE : sprintf(ltx_testers,"%s/testers", ltxhome());
 *
 *                     DESCRIPTION :
 *      Returns : The value of environment variable LTXHOME, if it is set.
 *                If LTXHOME is not set, it returns :
 *                a): /opt/ltx/ltx_os, if the link is set.
 *                b): /ltx, if the /opt/ltx/ltx_os link is not set.
 *                
 */
const char *ltxhome(void);

/*-h-   char *ltx_transform_path(char *current_name)
 *
 *      USAGE   : ltx_transform_path(<pathname>)
 *
 *      EXAMPLE : char *ltx_testers = (char *) ltx_transform_path("/ltx/testers");
 *      NOTE    : In most cases we may have to typecast (char *) or (TEXT *)
 *
 *                      DESCRIPTION:
 *      current_name - pointer to the string which contains the path to be changed 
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
 */
const char *ltx_transform_path(const char *current_name);


/*-h-  const char *ltx_split_transform_path(const char *current_name)
 *
 *     USAGE   : ltx_split_transform_path(<pathname>)
 *
 *     EXAMPLE : char *default_pathname = (char *) ltx_embed_transform_path(".:/ltx/com:/ltx/cmd");
 *     NOTE    : 1) In most cases we may have to typecast (char *) or (TEXT *)
 *               2) This Function is essentially identical to ltx_embed_transform_path,
 *                  except that space is used as a delimiter instead of ":".
 *               3) The Function was created to deal with Cadence Commands :
 *                  nic_shell_command, wait_for_nic_shell_command & apollo_cmd
 *
 *                      DESCRIPTION:
 *     current_name - Pointer to string which contains the ebedded path to be
 *                    transformed.
 *
 *     Returns : Pointer to the string which contains the transformed path.
 *
 *     This routine splits current_name into strings with : as the
 *     delimiter. Then it passes each string to ltx_transform_path to perform the
 *     reqd. operation & joins them back again to give the reqd. string.
 */
const char *ltx_split_transform_path(const char *current_name);

/*-h- int ltx_access(const char *pathname, int mode)
 *     USAGE : Same as "access" System Call.
 *
 *                   DESCRIPTION:
 *    pathname - contains the path of the file
 *    mode     - contains the mode for which the file is to be tested for
 *               accessibility
 *
 * This function takes in the path name of a file & the mode in which it is to
 * be tested. It transforms the path of the file using the ltx_transform_path
 * routine & then calls the "access" system call to perform the required
 * function.
 */
int ltx_access(const char *pathname, int mode);

/*-h- FILE *ltxhome_fopen(const char *filename, const char *type)
 *
 *     USAGE : Same as "fopen" I/O Function.
 *
 *                   DESCRIPTION:
 *     filename points to a character string that contains the name
 *    of the file to be opened.
 *
 * This routine takes the filename , transforms its path using the
 * ltx_transform_path routine & then calls the fopen system call to perform the
 * required function.
 */
FILE *ltxhome_fopen(const char *filename, const char *type);


/*-h- int ltx_chmod(const char *pathname, mode_t mode)
 *
 *    USAGE : Same as "chmod" Function.
 *
 *                   DESCRIPTION :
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
int ltx_chmod(const char *pathname, mode_t mode);

/*-h- int ltx_unlink(const char *pathname)
 *
 *    USAGE : Same as "unlink" Function.
 *
 *                   DESCRIPTION :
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
int ltx_unlink(const char *pathname);

/*-h- int ltx_stat(const char *pathname, struct stat *buf)
 *
 *    USAGE : Same as "stat" Function.
 *
 *                   DESCRIPTION :
 *    stat obtains information about the file pointed to by
 *    pathname. Read. write or execute permission of the named file is not reqd., but
 *    all directories listed in the pathname must be searchable.
 *
 *    ltx_stat changes the path of pathname using ltx_transform_path function &
 *    then calls stat to perform the reqd. function.
 */
int ltx_stat(const char *pathname, struct stat *buf);


/*-h- ltx_rename(const char *oldName, const char *newName)
 *    USAGE: same as rename(2)
 *
 *    Transforms oldName and newName path names using ltx_transform_path and then
 *    invokes the standard Unix rename function on them, returning rename's
 *    return value.
 */
int ltx_rename(const char *oldName, const char *newName);

#endif /* PPC_TARGET */

#endif /* TESTER_TARGET */

#endif /* LTX_TRANS_PATH_H */


