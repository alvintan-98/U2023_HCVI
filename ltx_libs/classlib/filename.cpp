// filename.cxx

/* Revision History
 *
 *  97-06-02        bobg    SPR 10363: In backup(): If copy fails, unlink file.
 *                            In move(): Added -f flag to prevent hangs.
 *  97-05-01        tomb    Resolve Insure++ run-time messages.
 *  96-04-17        Ken     SPR 8653: Compiler warning message
 *  96-04-16        inna    SPR 8653: fixed compiler's warning message.
 *  96-03-25        shm     Fixed 95q4 compiler on solaris 2.4 warning.
 *                           search for "95q4 warning".
 *  95-02-05        dpt     - Changed expand_tilde_name to use resolve_tilde from
 *                            paths.c - SPR 8081
 *  95-01-23        dano    - Fixed potential UMR in get_wd.  SPR 7784.
 *  95-09-12        sherryl - spr 7335 in copy() and move() changed call to sys_call() to
 *                            a call to system() because the vfork()/execv() combination
 *                            behaved erratically and there was no way to track errors.
 *  02-09-95        Ken     - Added remove extension: removes specified or any
 *                              existing extension.
 *  07-Feb-95       alb     - expand_tilde_name: handle special case where
 *                            home is /
 *  14-Dec-94       alb     - sys_call: call vfork() rather than fork()
 *  03-Oct-94       alb     - copy: call path() rather than dir()
 *  24-Sep-94       alb     - changed use of UNIX_STS to STS_ERROR
 *  18_Sep-94       alb     - added expand_tilde_name and calls
 *                          - added operator= and operator== which were formerly
 *                            inlines.
 *  08-03-94    Ken     Fixed Sun compiler problems removed prototype for fileno
 *  24-May-94       alb     - fixed gnu warning: added prototype for fileno
 *  02-16-94        alski   - moved the two inlined friend functions (== and !-)
 *                            here since the GNU compiler apparently doesn't
 *                            know how to handle them.
 *  01-21-94        alski   - changed the MAXPATHLENs to MAX_PNAME and cleaned
 *                            up the usage of link counts
 *  12-28-93        alski   - made get_wd() use the POSIX getcwd() instead of
 *                            the BSD getwd(). Changed INT to pid_t in
 *                            sys_call() since it uses the POSIX fork().
 *                            Made use of the POSIX wait() function (not BSD).
 *  10-06-93        alb     - dir, leaf: fixed problem with //node/leaf type names
 *  07-29-93        alb     - expand_name: switch cwd back on error before exit
 *  06-18-93        alb     - fixed some errors in extend() and added replace
 *                            argument
 *  04-02-93        alb     - another fix to expand_name -- wasn't handling
 *                            link inside local directory such as
 *                            "modules/ltx_std" with ltx_std a link to
 *                             parent_dir/ltx_std, etc.
 *  03-09-93        alb     - spr 3896: fixed error in expand_name
 *  01-09-03        alb     - Fixed expand_name: wasn't handling already-
 *                            expanded names properly.
 *  10-26-92        alb     - Created
 *
 */


#include <pwd.h>
#include <dirent.h>
#include <signal.h>
#include <stdlib.h>
#include <errno.h>

#include "include/paths.h"
#include "include/filename.hxx"
#include "include/ltx_names.h"
#include "include/string.hxx"


/*-h- TEXT *expand_tilde_name (name)
 *    TEXT *name   -- a file name
 *
 *  Replaces ~ in pathname to value of HOME
 */

TEXT *expand_tilde_name(const char *name)
    {
    static TEXT buffer[MAX_PNAME];

    if (!name)
        return NULL;
    resolve_tilde(name, buffer);
    return buffer;
    }


/*-h-   COUNT link_target (file, target)
 *      TEXT *file      -- file name
 *      TEXT *target    -- link target name
 *      COUNT tsize     -- size of buffer 'target'
 *
 *  Copies into 'target' the name that 'file' is linked to.
 *  Assumes that 'file' is a link. The target may or may not exist in the file
 *  system and itself may be a link. Returns 0 on success and -1 on failure in
 *  which case 'target' contains "".  Uses readlink which is non-POSIX.
 */

static COUNT link_target (TEXT *file, TEXT *target, COUNT tsize = MAX_PNAME)
    {
     int res;
     *target = '\0';
     res =  readlink (file, target, tsize);

     // readlink does not null-terminate, returns no. of chars in buffer
     if (res > 0)
        {
        target[res] = '\0';
        return 0;
        }

     return -1;
    }

/*-h-   BOOL get_wd (buf, sts)
 *      TEXT *buf
 *      STS &sts
 *
 *  Copies the current working directory into buf and returns TRUE if
 *  successful.  Copies an error message into buf and returns FALSE
 *  if unsuccessful.
 */


static BOOL get_wd (TEXT *buf, STS &sts)
    {
    if (getcwd (buf, MAX_PNAME) == NULL)
        {
        sts.error (STS_ERROR, "getwd failed");
        return NO;
        }
    return YES;
    }



/*-h-   BOOL ch_dir (buf, sts)
 *      TEXT *buf
 *      STS &sts
 *
 *  Changes the working directory to the one specified in buf.  Returns
 *  YES if successful and NO on failure.
 */

static BOOL ch_dir (TEXT *buf, STS &sts)
    {
    if (chdir (buf)) // returns -1 on failure, uses errno mechanism
        {
        sts.error (STS_ERROR, "ch_dir (%s) chdir failed:", buf);
        return NO;
        }
    return YES;
    }


/*-h-   VOID expand_name (buf, file, sts)
 *      TEXT *buf
 *      TEXT *file
 *      STS &sts        -- error object
 *
 *  Copies into buf the absolute pathname of the file name 'file'.
 *  Can fail in a number of ways: link without existing link target, inability
 *  to change to a directory in the link path, too many links
 *  to resolve (as for example, when a circular link).  This routine
 *  replaces the util routine get_pathname_stat which is DOMAIN dependent.
 */

VOID expand_name (TEXT *buf, TEXT *file, STS &sts)
    {
    TEXT bpath[MAX_PNAME];  // stores directory component
    TEXT bleaf[MAX_PNAME];  // stores leafname component or final component
                             // of directory name
    TEXT bnode[MAX_PNAME];  // stores node component
    TEXT bdir[MAX_PNAME];   // stores directory component
    TEXT btarg[MAX_PNAME];  // stores link target name
    TEXT cwd[MAX_PNAME];    // current working directory
    FILENAME fn (file);
    COUNT res;
    LWORD links = 0;
	LWORD max_links;

    bnode[0] = '\0';
    bdir[0]  = '\0';
    bleaf[0] = '\0';

    // NOTE:    Before any return statement, make sure to call chdir(cwd)
    //          To leave current working directory correct.

    if (!get_wd (cwd, sts))
        return;

    fn.path (bpath);
    fn.leaf (bleaf);

    if (!ch_dir (bpath, sts))
        {
        chdir (cwd);
        return;
        }

    fn = bleaf;

    // Get the POSIX maximum number of links for ".".
	max_links = pathconf (".", _PC_LINK_MAX);

    if (fn.is_link())
    FOREVER
        {
        if(++links > max_links)
            {
            sts.error (STS_ERROR, "expand_name: too many links");
            chdir (cwd);
            return;
            }

        if (!fn.exists())
            {
            sts.error (STS_ERROR, "expand_name: no link target for %s",
                       fn.name());
            chdir (cwd);
            return;
            }
        res = link_target (fn.name(), btarg);
        if (res)
            {
            sts.error (STS_ERROR, "FILENAME::full_path: link target failed");
            chdir (cwd);
            return;
            }

        fn = btarg;
        if (!fn.is_link())
            break;
        fn.path (bpath);
        fn.leaf (bleaf);

        if (!ch_dir (bpath, sts))
            {
            chdir (cwd);
            return;
            }

        fn = bleaf;
        }

    fn.components (bnode, bdir, bleaf);

    if (fn.is_dir())
        {
        strcat (bdir, "/");
        strcat (bdir, bleaf);
        *bleaf = '\0';
        }

    if (fn.is_pathname() && *bnode) // already full pathname
        {
        strcpy (buf, file);
        chdir (cwd);
        return;
        }

    if (!ch_dir (bdir, sts))     // directory name
        {
        chdir (cwd);
        return;
        }

    if (!get_wd (bdir, sts))     // full directory name
        {
        chdir (cwd);
        return;
        }

    strcpy (buf, bdir);
    if (*bleaf)
        {
        strcat (buf, "/");
        strcat (buf, bleaf);    // leafname
        }

    ch_dir (cwd, sts);

    }



/*-h-   BOOL is_file_type (filename, type)
 *      TEXT *filename;
 *      COUNT type;
 *
 *  Returns YES if 'filename' refers to a file that exists and is of type 'type'.
 *  See <sys/stat.h> for allowed types and corresponding symbols.
 */

BOOL is_file_type (TEXT *filename, LWORD type)
    {
    TEXT *exfile = expand_tilde_name (filename);
    if (!exfile)
        return NO;
    struct stat st;
    LCOUNT res;
    if (type == S_IFLNK)
        res = lstat (exfile, &st);
    else
        res = stat (exfile, &st);
    if (res == -1) return NO;
    return (BOOL) ((st.st_mode & S_IFMT) == type);
    }

/*-h-     FILENAME (VOID)
 *
 *  Creates an empty filename.
 */

FILENAME::FILENAME (VOID)
    {
    str = NULL;
    }

/*-h-    FILENAME (s)
 *      TEXT *s         - string serving as a filename
 *
 *      Creates a filename from s.
 */

FILENAME::FILENAME (const char* s)
    {
    str = str_make (expand_tilde_name(s));
    }

/*-h-   COPY  FILENAME (f)
 *      FILENAME &f
 */

FILENAME::FILENAME (FILENAME &f)
    {
    str = str_make (f.name());
    }

/*-h-  ~FILENAME (VOID)
 */

FILENAME::~FILENAME (VOID)
    {
    if (str)
        delete [] str;
    }

/*-h-   TEXT  *dir (buf, slash)
 *      TEXT *buf;
 *      BOOL slash (default NO)
 *
 *  Copies into buf the file name without its leaf.  If the file name is
 *  already a leaf, buf will contain ".".  The trailing '/' is omitted
 *  unless 'slash' is YES.
 *        If the filename begins with '/'  and there
 *  is no other '/', the slash is retained.
 *  Returns the address of buf.
 */

/*-h- static METHOD TEXT *skip_node (VOID)
 *
 *  Returns the address of the beginning of the directory path name in the
 *  file name.  If there is no directory name, returns NULL.   Works with
 *  both DOMAIN and NFS names.
 */

TEXT *FILENAME::skip_node (VOID)
    {
    TEXT *p;
    if (*str == '/' && *(str+1) == '/')
        {
        p = str + 2;
        return strchr (p, '/');
        }
    p = strchr (str, ':');
    if (p)
        return (p+1);
    return NULL;
    }
/*-h-   TEXT *dir (buf, slash)
 *      TEXT *buf
 *      BOOL slash
 *
 *  Copies into buf the directory component of the file name.  If slash is YES,
 *  the name in buf ends in '/'.  If the file name is the name of directory,
 *  its final component is omitted from buf.  If the filename begins with a
 *  node name (either DOMAIN or NFS style), the node name is omitted in buf.
 *  To include the node name, use FILENAME::path().
 */

TEXT *FILENAME::dir (TEXT *buf, BOOL slash)
    {
    TEXT *p;
    if (!buf)
        return NULL;
    *buf = '\0';
    if (!str)
        return buf;
    p = skip_node ();
    if (!p)
        p = str;
    strcpy (buf, p);
    p = strrchr (buf, '/');
    if (p && !(p == (buf+1) && *(p-1) == '/'))  // dir of "//xxx" is '.'
        {
        if (p == buf)
            {
            *(buf+1) = '\0';
            return buf;
            }
        if (!slash)
            *p = '\0';
        else
            *(p+1) = '\0';
        }
    else
        {
        if (slash)
            strcpy (buf, "./");
        else
            strcpy (buf, ".");
        }
    return buf;
    }


/*-h-   VOID leaf (buf)
 *      TEXT *buf;
 *
 *  Copies into buf the leafname of the file name. If there is no leaf,
 *  buf will contain "".  If the file name is only a leaf, the whole name
 *  appears in buf. With the name "x/y", y appears in buf even if y is
 *  a directory. With the names "//x/y" or "x:y", "y" appears in buf.
 *  Returns the address of buf.
 */

TEXT *FILENAME::leaf (TEXT *buf)
    {
    TEXT *p;

    if (!buf)
        return NULL;
    *buf = '\0';
    if (!str)
        return buf;

    p = strrchr (str, '/');
    if (p)
        {
        if (! *(p+1)                                /* "xxx/" */
            ||  ((*(p-1) == '/') && (p-1 == str)))  /* "//xxx" */
            return buf;
        strcpy (buf, p + 1);   /* leaf: "xxx//yyy" accepted - UNIX does */
        }
    else   /* filename contains no '/' */
        {
        p = strrchr (str, ':');
        if (p)                                      /* "xxx:yyy" */
            strcpy (buf, p + 1);
        else
            strcpy (buf, str);
        }

    return buf;
    }


/*-h-   TEXT *node (buf, colon)
 *      TEXT *buf
 *      BOOL colon (default NO)
 *
 *  Copies the node name into buf.  Both both NFS and DOMAIN names are recognized
 *  as node names.  In the second case, if 'colon' is YES, the string
 *  in the buffer is followed by ':'.  If there is no node name, buf contains
 *  "".  Returns the address of buf.
 */

TEXT *FILENAME::node (TEXT *buf, BOOL colon)
    {
    TEXT *p;
    if (!buf)
        return NULL;
    *buf = '\0';
    if (!str)
        return buf;

    strcpy (buf, str);

    if (*buf == '/' && *(buf+1) == '/')
        {
        p = buf + 2;
        p = strchr (p ,'/');
        if (p)
            *p = '\0';
        return buf;
        }

    p = strchr (buf, ':');
    if (p)
        {
        if (!colon)
            *p = '\0';
        else
            *(p+1) = '\0';
        return buf;
        }

    *buf = '\0';
    return buf;
    }

/*-h-   VOID components (nodename, directory, leafname, punct)
 *      TEXT *nodename
 *      TEXT *directory
 *      TEXT *leafname
 *      BOOL punct (default NO)
 *
 *  Copies the components of the file name into the indicated buffers.
 *  If punct is YES, the node name is followed by ':' (for NFS),
 *  and the directory name is followed by '/'.  Where components are missing
 *  the corresponding buffers will contain "".
 */

VOID FILENAME::components (TEXT *nodename, TEXT *directory, TEXT *leafname,
                           BOOL punct)
    {
    node (nodename, punct);
    dir (directory, punct);
    leaf (leafname);
    }

/*-h-   TEXT *path (buf, slash)
 *      TEXT *buf
 *      BOOL slash (default NO)
 *
 *  Copies into buf, the file name without its leaf name while including
 *  the node name if any.  If slash is YES, the name in buf is terminates
 *  in '/'.  Returns the address of buf.
 *
 */

TEXT *FILENAME::path (TEXT *buf, BOOL slash)
    {
    if (!buf)
        return NULL;
    *buf = '\0';
    if (!str)
        return buf;
    TEXT n[MAX_PNAME], d[MAX_PNAME], l[MAX_PNAME];
    TEXT c;
    LCOUNT len;
    *n = *d = '\0';


    components (n, d, l, YES);
    if (*n)
        {
        strcpy (buf, n);
        len = strlen(buf) - 1;
        c = buf[len];
        if (c != '/' && c != ':' && *d != '/')   /* "//xxx" */
            return buf;
        if (c == ':' && *d == '.')               /* "xxx:"  */
            {
            if (!slash)
                buf[len] = '\0';
            return buf;
            }
        }

    if (*d)
        strcat (buf, d);
    if (!slash && *d)
        buf[strlen(buf) - 1] = '\0';
    return buf;
    }

/*-h-   BOOL is_pathname (VOID)
 *
 *  Returns YES if the stored filename is a pathname: that is, it has both
 *  a directory name and a leafname, and optionally, a node name.  YES does
 *  not imply that the file exists.
 */

BOOL FILENAME::is_pathname (VOID)
    {
    TEXT n[MAX_PNAME];
    TEXT d[MAX_PNAME];
    TEXT l[MAX_PNAME];

    if (!str)
        return NO;

    *n = *d = *l = '\0';

    components (n, d, l);
    if (! *l)
        return NO;

    // if no directory name, d buffer stores '.'
    // in this case, the filename is a pathname only if its name
    // begins with . (followed by "/" , "./", etc.)
    return (*d != '.'  || *str == '.');
    }

/*-h-   TEXT  *new_path (buf, path)
 *      TEXT *buf
 *      TEXT *path
 *
 *  Copies into buf the leaf name preceded by the directory name given
 *  by 'path'.  The trailing '/' on 'path' is optional.  Returns
 *  the address of buf.
 */

TEXT *FILENAME::new_path (TEXT *buf, const char *path)
    {
    if (!buf)
        return NULL;
    *buf = '\0';
    if (!str)
        return buf;
    strcpy (buf, path);
    if (buf[strlen (buf) - 1] != '/')
        strcat (buf, "/");
    leaf (&buf[strlen (buf)]);
    return buf;
    }

/*-h-   BOOL exists (VOID)
 *
 *  Returns YES if the file exists.  YES does not guarantee that the file
 *  is accessible.  If the file is a link, exists refers to the final target
 *  of the link.
 */

BOOL FILENAME::exists (VOID)
    {
    struct stat st;
    if (!str) return NO;
    return stat (str, &st) != -1;
    }

/*-h-   TEXT *owner (VOID)
 *
 *  Returns the owner name of the file this object refers to
 */
std::string FILENAME::owner(VOID)
    {
    struct stat st;
    if (!str) return "";

    //if it's a link, check what it links to
    if (stat(str, &st) != 0)
        return "";

    char buf_passw[1024];
    int rc;
    struct passwd *opw;

    rc = getpwuid_r(st.st_uid, &password, buf_passw, 1024, &opw);

    if (opw == NULL)
    {
        if (rc != 0)
            errno = rc;
    }
    return opw? opw->pw_name : "";
    }


/*-h-   BOOL new_path_exists (path)
 *      TEXT *path
 *
 *  Returns YES if there exists a file corresponding to the file name with
 *  its directory path replaced by 'path'.
 */

BOOL FILENAME::new_path_exists (const char *path)
    {
    TEXT buf[MAX_PNAME];
    if (!str)
        return NO;
    new_path (buf, path);
    FILENAME tmp (buf);
    return tmp.exists();
    }

/*-h-   BOOL is_link (VOID)
 *
 *  Returns YES if the file name is a link. Returns NO if the file is not
 *  a link or the link does not exist.  YES does not imply that the link
 *  target exists.
 */

BOOL FILENAME::is_link (VOID)
    {
    if (!str)
        return NO;
    return is_file_type (str, S_IFLNK);
    }


/*-h-   BOOL is_leaf (VOID)
 *
 *  Returns YES if the filename is a leaf name with no directory component.
 *  YES does not imply that the file exists.
 */

BOOL FILENAME::is_leaf (VOID)
    {
    if (!str)
        return NO;
    return !strchr (str, '/');
    }

/*-h-   BOOL is_dir (VOID)
 *
 *  Returns YES if the file is a directory in the file system.
 */

BOOL FILENAME::is_dir (VOID)
    {
    if (!str)
        return NO;
    return is_file_type (str, S_IFDIR);
    }

/*-h-   BOOL is_reg (VOID)
 *
 *  Returns YES if the file is a regular file (not a link, directory,
 *  character special, block special, or socket).  Returns NO if the
 *  file does not exist.
 */

BOOL FILENAME::is_reg (VOID)
    {
    if (!str)
        return NO;
    return is_file_type (str, S_IFREG);
    }


/*-h- BOOL operator== (f1, f2)
 *    FILENAME &f1
 *    FILENAME &f2
 *
 *  Returns YES if the two file names in the two objects match.
 */
BOOL operator== (FILENAME &f1, FILENAME &f2)
	{
	return strcmp (f1.str, f2.str) == 0;
	}

/*-h- BOOL operator!= (f1, f2)
 *    FILENAME &f1
 *    FILENAME &f2
 *
 *  Returns YES if the two file names in the two objects don't match.
 */
BOOL operator!= (FILENAME &f1, FILENAME &f2)
	{
	return strcmp (f1.str, f2.str) != 0;
	}


/*-h-   VOID delf (sts)
 *      STS &sts
 *
 *  Deletes a file corresponding to the file name.  The needn't offer write
 *  access (regardless of owner) but must not be a directory.  Will always
 *  delete a symbolic link.
 */

VOID FILENAME::delf (STS &sts)
    {
    if (!str)
        return;
    if (is_dir() && !is_link())
        {
        sts.error (STS_ERROR, "FILENAME::del: %s is a directory", str);
        return;
        }

    LCOUNT res = unlink (str);
    if (res)
        sts.error (STS_ERROR, "FILENAME::delf(%s) unlink failed", str);
    }


/*-h-   TEXT *search (buf, path)
 *      TEXT *buf
 *      TEXT *path
 *
 *  Searches for the file in the search path obtained from 'path' or
 *  from the environment variable PATH if 'path' is NULL.  'Path' is
 *  a null-terminated string consisting of directory names separated by
 *  colons or blanks.
 *       Copies into buf the pathname consisting of the name
 *  of the first directory in which the file is found followed by the
 *  filename itself.  Returns the address of buf.  If the file is not found,
 *  search returns NULL and buf contains "".  For further details, see
 *  filename.hxx.
 */

TEXT *FILENAME::search (char* buf, const char* path)
    {
    if (!buf)
        return NULL;
    *buf = '\0';
    if (!str)
        return buf;
    FILENAME tmp;
    TEXT *p;
    const TEXT *env;
    TEXT *bpath;
    TEXT buffer[MAX_PNAME];

    if (is_dir())
        return NULL;

    if (!is_leaf())
        {
        if (exists())
            {
            strcpy (buf, str);
            return buf;
            }
        else
            tmp = leaf(buffer);
        }
    else
        tmp = str;

    if (path)
        env = path;
    else
        env = getenv ("PATH");

    if (!env)
        {
        if (tmp.new_path_exists ("."))
            {
            tmp.new_path (buf, ".");
            return buf;
            }
        else
            return NULL;
        }

    bpath = str_make (env);
    char* l;

    for (p = strtok_r (bpath, ": ", &l); p; p = strtok_r (NULL, ": ", &l))
        {
	char *temp = (char *)ltx_transform_path(p);
	tmp = tmp.new_path (buffer, (TEXT *) temp);
        if (tmp.exists())
            {
            strcpy (buf, tmp.name());
	    delete [] temp;
            delete [] bpath;
            return buf;
            }
	delete [] temp;
        }
    delete [] bpath;
    return NULL;

    }


/*-h-   VOID  uicFile (leaf, fullname, sts )
 *      TEXT *leaf       -- leafname of file
 *      TEXT *fullname   -- full path name of file
 *      STS  &sts        -- error object
 *
 *  When passed the leaf name of a user config file (eg. tif.uic) in 'leaf',
 *  returns in 'fullname' the full pathname of the user config file.
 *  If the environment variable LTX_UICPATH is set, this string is used as
 *  the search path.  If unset, the string LTX_DEFAULT_UICPATH (defined in
 *  ltx_names.h).  If the file is not found in the searchpath, an error
 *  is returned in 'sts'.
 */

VOID uicFile (const char* leaf, char* fullname, STS &sts)
    {
    TEXT *envpath = getenv (UIC_PATH_ENV);
    TEXT *fpath = NULL;
    FILENAME fn (leaf);

    if (envpath)
           fpath = fn.search (fullname, envpath);

    if (!fpath)
        fpath = fn.search (fullname, LTX_DEFAULT_UICPATH);

    if (! fpath)
        sts.error (STS_ERROR, "user config file %s not found", leaf);
    }

/*-h-  FILENAME &operator= (file)
 *     TEXT *file
 *
 *  Assign a string to a FILENAME object.
 */

FILENAME &FILENAME::operator= (const char* file)
    {
    if (str)
        delete [] str;
    str = str_make (expand_tilde_name(file));
    return *this;
    }

/*-h-BOOL operator== (s)
 *   TEXT *s
 *
 *  Returns YES if s is the same string (in the sense of strcmp) as the name
 *  stored in a FILENAME object.  Does the comparison after tilde expansion.
 */

BOOL FILENAME::operator== (TEXT *s)
    {
    if (!s && !str)
        return YES;
    if (!s || !str)
        return NO;
    return strcmp (str, expand_tilde_name(s)) == 0;
    }


/*-h-BOOL operator!= (s)
 *   TEXT *s
 *
 *  Returns YES if s is a different string (in the sense of strcmp) from the name
 *  stored in a FILENAME object.  Does the comparison after tilde expansion.
 */

BOOL FILENAME::operator!= (TEXT *s)
    {
    if (!s && !str)
        return NO;
    if (!s || !str)
        return YES;
    return strcmp (str, expand_tilde_name(s)) != 0;
    }






