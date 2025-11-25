/* files.c  - utilities for files, directories and links
 */
/*
 *           Copyright 1985 - 1988, LTX Corporation
 */
/*
 *  Revision History:
 *  
 *  09-09-94    bkd     Fixed find_file() to use va_list for vari-length arg lists.
 *  07-19-94    sherryl Added back is_file(), change_fname().
 *  05-31-94    JEC     Added back find_file().
 *  02-11-94    alski   Added back in is_pathname.
 *  02-08-94    alski   Converted over some tools. Removed others.
 *  07-14-92    judd    SPR 2874: Took out use of 'lower_case' in 'wd_name'.  We must 
 *                          always maintain the correct case now; we can't arbitrarily
 *                          change it to lower.
 *  11-04-91    sherryl Changed calls to stream_$inquire to pass addresses of returned
 *                          variables
 *  09-25-91    FLB     Changed a number of system calls to pass pointers, or not,
 *                          as required, when ANSI is defined.
 *                      Deleted code in get_unique_filename obsoleted by NDG 04-05-90.
 *  09-09-91    FLB     Converted code to be ANSI compliant when ANSI is defined.
 *  10-09-90    JHP     - changed internal buffers link_text and dir to  
 *                        MAX_PNAME
 *  04-05-90    NDG     - changed get_unique_filename to use cal_$decode_local_time
 *                        since time_$clock doesnot seem to work in sr10.2
 *  01-12-90    Ken     - changed get_unique_filename to return lower case name
 *  09-25-89    Ken     - added get_unique_filename and delete_dir
 *  07-27-88    Dick    - added is_leafname ()
 *  07-26-88    Dick    - added "include-ltx_std.h"
 *  04-20-88    Dick    - added '`' to is_pathname case stmt
 *  02-17-87    DB      - add get_pathname_stat ()
 *  10-19-87    Dick    - added make_flist, free_flist, changed add_flist
 *                        to use make_flist
 */
#include "ltx_trans_path.h"
#include <errno.h>
#include <stdio.h>
#include <stdarg.h>
#include <sys/types.h> 
#include <sys/stat.h>
#include <unistd.h>

#include "include/files.h"
#include "include/strlib.h"




/*-h- BOOL is_pathname (name)
 *
 *      TEXT    *name       - name to check
 *
 *      Is_pathname returns yes if name starts with / . or ~, otherwise
 *      returns NO.
 */
BOOL is_pathname(const char *name)
    {
    BOOL rval = NO;
    switch (*name)
        {
        case '/':
        case '~':
        case '.':
        case '`':
            rval = YES;
            break;
        default:
            break;
        }
    return rval;
    }
 

/*-h- BOOL file_exist (pathname) 
 * 
 *      TEXT    *pathname       - name of file 
 * 
 *      File_exist determines whether or not the specified file 
 *      exists and returns YES or NO accordingly 
 */ 
BOOL file_exist (TEXT *pathname)
    { 
    if (access (pathname, 0) == -1) 
        return (NO); 
    else 
        return (YES); 
    } 


/*-h- TEXT *find_file (dst, len, filename, dir1, ..., NULL)
**
**      TEXT    *dst        - where to put resulting pathname
**      COUNT   len         - length of dst
**      TEXT    *filename   - filename to look for
**      TEXT    *dirs       - where to look for filename if filename is not
**                            a full pathname             
**
**  NOTE: The LAST argument MUST be NULL!!!
**
**      Find_file looks for filename.  
**          1) If filename is a full pathname (starts with / . ~)
**              a) copies filename to dst
**              b) if dst exists, returns a pointer to dst.
**              c) if dst does not exist, returns NULL.
**
**          2) If filename is not a full pathname, builds pathnames out of
**              (dirn + "/" + filename) in dst
**              a) if resulting dst exists, returns a pointer to it
**              b) if resulting dst does not exist, tries next dir
**              c) if strlen of (dir) is zero, tries next dir (ignores it)
**              d) if dir pointer is null, returns NULL (out of dirs)
*/
TEXT *find_file(TEXT *dst, COUNT len, const char *filename, TEXT *dir1, ...)
    {        
    va_list params;
    TEXT *dir;

    /* 
    ** if filename is a pathname, check to see if it exists and return pointer 
    ** accordingly
    */
    if (is_pathname (filename))
        {
        strcpy (dst, filename);
        if (file_exist (dst))
            return (dst);
        else
            return (NULL);
        }

    va_start(params, dir1);

    dir = dir1;
    
    /* 
    ** if is not a pathname, build pathnames out of (dir + "/" + filename) and 
    ** check for its existance.  Ignore 0 length dirs
    */        
    while (dir != (TEXT *)NULL)
        {
        if (strlen(dir) == 0)
            continue;

        cpy_str (dst, len, dir, "/", filename, NULL);

        if (file_exist (dst))
            {
            va_end(params);
            return (dst);  
            }

        dir = va_arg(params, TEXT *);
        }

    va_end(params);
    return (NULL);
    } 

