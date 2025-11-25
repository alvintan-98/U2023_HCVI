#ifdef CLASS_DOC

NAME
    FILENAME - file name manipulation; file search, characterization

BASE CLASS
    None

SYNOPSIS
            FILENAME ()
            FILENAME (const char*)
            FILENAME (FILENAME &)
            ~FILENAME (VOID)
    BOOL                null (VOID)
    TEXT                *dir (TEXT *, BOOL = NO)
    TEXT                *node (TEXT *, BOOL = NO)
    TEXT                *extension (TEXT *, BOOL = NO)
    VOID                components (TEXT *, TEXT *, TEXT *, BOOL = NO)
    TEXT                *leaf (TEXT *)
    TEXT                *path (TEXT *)
    TEXT                *extend (TEXT *buff, TEXT *extension, BOOL replace = YES)
    TEXT                *new_path (TEXT *buff, const char *path)
    BOOL                exists ()
    TEXT               *search (char *, const char * = NULL))
    VOID                scan_dir(HString &szOutput, LWORD type,
                                 const HString &szSeparator,
                                 BOOL bExcludeDotFiles = FALSE, STS &sts)
    BOOL                extension_exists (TEXT *extension)
    BOOL                has_extension (VOID)
    BOOL                new_path_exists (TEXT *path)
    BOOL                is_link ()
    BOOL                is_link_exists ()
    BOOL                is_leaf ()
    BOOL                is_dir ()
    BOOL                is_reg ()
    BOOL                is_pathname ()
    BOOL                is_type (LWORD)
    LWORD               mod_time()
    BOOL                newer_than (FILENAME &f)
    BOOL                newer_than (TEXT *)
    TEXT               *name () const
    FILENAME           &operator= (TEXT *);
    friend   FILENAME  &operator= (FILENAME &, FILENAME &)
    BOOL                operator == (TEXT *)
    friend   BOOL       operator == (FILENAME &, FILENAME &)
    BOOL                operator != (TEXT *)
    friend   BOOL       operator != (FILENAME &, FILENAME &)
    friend   BOOL       eq (FILENAME &, FILENAME &)
    VOID                print (STRM & = strm_stdout)
    VOID                print_n (STRM & = strm_stdout)
    VOID                println (STRM & = strm_stdout))
    TEXT               *full_path (TEXT *, STS &)
    VOID                make_link (TEXT *, STS &)
    VOID                del (STS &)
    VOID                delf (STS &)
    BOOL                readable (VOID)
    BOOL                writeable (VOID)
    VOID                copy (TEXT *, STS &)
    VOID                move (TEXT *, STS &)
    VOID                rename (TEXT *, STS &)
    VOID                backup (STS &)
(non-member functions)
    BOOL                is_file_type (TEXT *, LWORD)
    VOID                expand_name (TEXT *, TEXT *, STS &)
    VOID                sys_call (TEXT *, STS &)
    const char          *remove_extension (char *, const char * = NULL)
    BOOL                is_absolute_path ()

DESCRIPTION
    FILENAME provides file name storage; manipulation of file name strings;
    file search, characterization, and pathname conversion.  The UNIX-compatible
    method full_path(), which expands pathnames,  replaces the DOMAIN-dependent
    util function get_pathname_stat.  Methods for opening, closing, writing, and
    reading files are provided by the STRM and F_STRM classes.  FILENAME provides
    methods for creating and deleting symbolic links; and for copying, moving,
    and renaming files.  Non-member function sys_call() replaces the non-POSIX
    function system().

METHODS
    FILENAME ()

        Creates an empty FILENAME.

    FILENAME (TEXT *)

        Creates a FILENAME from the argument string which is the name of a
        file

    FILENAME (FILENAME &)

        Copy constructor.

    BOOL null (VOID)

        Returns YES if the file name string is uninitialized.

    TEXT *dir (TEXT *buf, BOOL slash = NO)

        Copies the file name without its leaf name into a buffer provided
        by the caller.  Returns the address of the buffer. If slash is YES,
        the pathname contains a trailing slash. If there is a node name,
        it is omitted in the copy as well.  Returns the address of buf.

    TEXT *node (TEXT *buf, BOOL colon = NO)

        Copies the node name into a buffer provided by the caller.  Recognizes
        both "//node" and "node:".  Returns the address of the buffer.
        If colon is YES and the node name is followed by a colon, the colon
        follows the node name in the buffer.

    TEXT *extension (TEXT *buf, BOOL dot = NO)

        Copies into buf the extension of the file name.  If the file has
        no extension, buf contains "".  If 'dot' is YES, the extension
        in buf begins with '.'.  Returns the address of buf.

    BOOL has_extension (VOID)

        Returns YES if the filename has an extension.  YES does not imply
        that the file exists.

    VOID components (TEXT *nodename, TEXT *directory, TEXT *leafname,
                     BOOL punct = NO)

        Copies the components of the file name into buffers provided by
        the caller. If punct is YES, the node name is followed by a colon
        (where applicable) and the directory name is followed by a slash.
        If the file name is a directory, the final component appears in
        'leafname' and the directory prefix appears in 'directory'.

    TEXT *path (TEXT *buf, BOOL slash = NO)

        Copies into buf, the file name without its leaf name.  If there is
        a node name, it is included in the copy.  If slash is YES, the
        name in buf terminates in a '/' character.  Returns the address of
        buf.

    TEXT *leaf (TEXT *)

        Copies the leaf name into a buffer provided by the caller.  Returns
        the address of the buffer. If there is no leaf, the buffer contains
        "".  This is true for filenames of the following types:
        "//xxx", "//xxx/yyy", "xxx:yyy".  It is not true for filenames
        of the following types (with which the buffer will not contain ""):
        "xxx" and "xxx/yyy" (even if "yyy" is the name of a directory.

    TEXT *extend (TEXT *buf, TEXT *extension, BOOL replace = YES)

        Copies into buff the file name with extension equal to 'extension'.
        If there is already an extension, it is replaced in the copy unless
        'replace' is NO in which case the extension is appended to the end
        of the original filename without replacement.
        The original file name is not altered. Returns the address of buf.
        The altered copy of the filename does not necessarily correspond
        to an existing file.

    TEXT *new_path (TEXT *buf, TEXT *path)

        Copies into buff the file name with the same leaf but with
        the directory name replaced by 'path'.  The original file name
        is not altered.  Returns the address of buf. The altered name
        does not necessarily correspond to an existing file.

    BOOL exists (VOID)

        Returns YES if the file name corresponds to an existing file. Returns
        NO if the file is a link and its link target does not exist.

    TEXT *search (char *buf, const char *path = NULL)

          Searches for the file in the search path 'path' or in the search path
        obtained from the PATH environment variable if 'path' is NULL.  The first
        directory in the path containing the file is copied into buf along with the
        filename itself.  The 'path' argument is expected to be the address of a null-
        terminated string consisting of directory names separated by colons or blanks.
        Returns the address of buf.
          If the file is nowhere in the search path, buf contains "" and NULL
        is returned.  If the PATH variable is unset and 'path' is NULL, search looks
        in the current working directory.
          If the stored file name is not a leafname, and the corresponding file exists,
        the filename is copied to buf without examining the search path;  but if the
        corresponding file does not exist, search uses the leafname ignoring the directory
        component when conducting its search.

    VOID scan_dir(HString &szOutput, LWORD type,
                  const HString &szSeparator,
                  BOOL bExcludeDotFiles = FALSE, STS &sts)

        scan_dir() will scan the directory referenced by 'this' for files of
        type 'type' (see <sys/stat.h> for allowed types and corresponding
        symbols).  'szOutput' is loaded with the full path(s) to any matching
        files, each separated by the 'szSeparator' string.

    BOOL extension_exists (TEXT *extension)

        Returns YES if the file name with extension replaced by 'extension'
        exists.  The original file name is not altered.

    BOOL new_path_exists (TEXT *path)

        Returns YES if the file name with directory path replaced with
        'path' exists.  The original file name is not altered.

    BOOL is_link (VOID)

        Returns YES if the file name corresponds to a symbolic link.  Returns
        NO if the link does not exist or if the file is anything but a
        symbolic link.  YES does not imply that the link target exists.
        If the filename is a link to a directory which exists,
        both is_link and is_dir (see below) return YES.

    BOOL is_link_exists (VOID)

        Returns YES if the file is a symbolic link and the link target exists.
        May traverse a link chain in order to answer.

    BOOL is_leaf (VOID)

        Returns YES if the file name is a leaf name with no directory
        component.  YES does not imply that the file exists.

    BOOL is_dir (VOID)

        Returns YES if the file is a directory in the file system.
        Also returns YES if the filename is a link to a directory and
        that directory exists.

    BOOL is_reg (VOID)

        Returns YES if the file is a regular file. Returns NO if the
        file does not exist or is anything but a regular file.

    BOOL is_pathname (VOID)

        Returns YES if the file name is not a leaf name.  YES does not
        imply that the file exists.  To answer YES, the filename must
        must be a complete pathname and not for example, a node name
        by itself or a directory name by itself.  Answers NO for
        "//xxx/yyy", "xxx:yyy", "//xxx".  Answers YES for "xxx//yyy" which
        is accepted by UNIX as a path name.

    BOOL is_type (LWORD)

        Returns YES if the file is the type passed as argument.  The argument
        must be one of the values defined in <sys/stat.h>:
   	        S_IFDIR		        directory
    		S_IFCHR	            character special
    		S_IFBLK	            block special
   	        S_IFREG	            regular
   	        S_IFLNK	            symbolic link
   	        S_IFSOCK            socket
   	        S_IFIFO             socket (sys5.3)

    LWORD mod_time (VOID)

        Returns the modification time of the file.  Returns 0 if the
        file does not exist or cannot be accessed.

    const TEXT *name ()

        Returns the file name string.  The name does not necessarily
        correspond to an existing file.

    VOID print (STRM &strm = strm_stdout)

        Prints the file name to the indicated stream.  Does not
        print a carriage return.

    VOID print_n (STRM &strm = strm_stdout)

        Prints the file name to the indicated stream followed by a
        carriage return.

    VOID println (STRM &strm = strm_stdout)

        An alias for print_n().

   FILENAME &operator= (TEXT *)

        Replaces the file name with the string passed as argument.

   friend FILENAME &operator= (FILENAME &, FILENAME &)

        Replaces one file name with another.

   BOOL operator == (TEXT *)

        Returns YES if the file name is identical to a string.

   friend BOOL operator == (FILENAME &, FILENAME &)

        Returns YES if two file names are identical in the sense of
        strcmp.

   BOOL operator != (TEXT *)

        Returns YES if the file name is not identical to a string.

   friend BOOL operator != (FILENAME &, FILENAME &)

        Returns YES if two file names are not identical in the sense
        of strcmp.

   friend BOOL  eq (FILENAME &, FILENAME &)

        Returns YES if two filenames correspond to the same physical file.
        The file name strings are not necessarily identical.  Returns
        NO if the filenames refer to different physical files or if
        either file does not exist.

    BOOL newer_than (FILENAME &f)

        Returns YES if the file is newer than the filename passed as
        argument.

    BOOL newer_than (TEXT *)

        Returns YES if the file is newer than the file whose name is
        passed as argument.

    TEXT *full_path (TEXT *buff, STS &)

        Converts the file name to a fully expanded pathname while
        resolving any links.  If  buff is NULL, the pathname
        is converted in place.  Otherwise, the expanded pathname is
        copied to buff, and the original name is unchanged. Calls
        nnn-member function expand_name (see comment below).

    VOID make_link (TEXT *target, STS &)

        Creates a symbolic link to the file named 'target'.  The stored
        filename is the name of the link.  Uses symlink which has
        only POSIX trial status.  Will not override an existing link.


    VOID del (STS &)

        Deletes a file with the same name as the stored
        path name.  The file must not be a directory and must not
        be write protected. Will always delete a symbolic link.

    VOID delf (STS &)

        Deletes a file corresponding to the stored file name.  The file
        need not offer write access (regardless of owner) but must not
        be a directory.  Will always delete a symbolic link.

    BOOL readable (VOID)

        Returns YES if the file is accessible for reading.  Works for
        directory names as well.

    BOOL writeable (VOID)

        Returns YES if the file is accessible for writing.  Works for
        directory names as well.

    VOID copy (TEXT *path, STS & sts)

        Copies the file to 'path' which is a directory name or a pathname.
        Will report an error in sts if path is not writeable.

    VOID move (TEXT *path, STS &sts)

        Moves a file to path.  If path is a full pathname, the method
        renames the file.  Reports an error in sts if the path is not
        writeable.  Even after a rename action, the file name  stored in
        the FILENAME object is not changed.  To get this behavior, use rename().

    VOID rename (TEXT *path, STS &sts)

        Moves a file to path and changes the file name stored in the object
        to 'path' as well.  If 'path' is the name of a directory, then the
        stored file name must be the name of a directory as well.

    VOID backup (STS &sts)

        Creates a backup copy of the file (if it exists) with the added
        extension ".bak"

    LCOUNT size (VOID)

        Returns the size in bytes of the file.  Returns 0 if the file
        does not exist or cannot be accessed.  The file must be closed.

    BOOL is_absolute_path

        Determines is the pathname begins with a '/'

NON-MEMBER FUNCTIONS

    BOOL is_file_type (TEXT *file, LWORD type)

        Returns YES if 'file' is the name of a file of type 'type'.
        See is_type() above for legal values for 'type'.

    VOID expand_name (TEXT *buf, TEXT *file, STS &sts)

        Copies into buf the full pathname of the file name 'file' while
        resolving links.  Designed to replace the util function
        get_pathname_stat. Calls link_target which uses readlink which
        is non-POSIX.

    VOID sys_call (TEXT *cmd, STS &sts)

        Forks a child process and execs 'cmd' in the child.  The parent
        waits for the child to exit.  Uses execv.  Designed to replace
        system().

    LCOUNT osize (FILE *)

        Returns the size in bytes of an open file. Returns 0 if the file
        cannot be accessed or if the argument refers to one of the standard
        streams.

    const char *remove_extension (char *, const char * = NULL)

        Removes the specified extension from the pathname 'buf' including the '.'.
        If 'specify' is not null, it will only remove the extension if
        it matches the string in 'specify' exactly, and is at the end of the
        pathname.  If specify is NULL [default], it will remove any extension
        found.


EXAMPLES AND NOTES

    Use of External Buffers -

    With the exceptions of full_path() and rename(), no method changes the
    pathname stored by a FILENAME object.  All constructed names are placed in a
    buffer provided by the caller.  The caller should declare the size
    of this buffer as MAXPATHLEN (<sys/param.h>) which is guaranteed to
    be large enough for the host system.  To change the stored filename
    use the following kind of code:

        TEXT buf[MAXPATHLEN];
        FILENAME tmp("<a path name>");
        tmp = tmp.dir(buf);

    This example replaces a stored pathname in tmp with the directory
    component of the name.

    This behavior makes the move() method a bit deceptive.  Move() can be
    used to rename a file, but the FILENAME object does not reflect the
    change.  This must be done explicitly as follows:

        tmp.move ("new_file_name", sts);
        if (sts.ok())
            tmp = "new_file_name";

    For this reason, a separate rename() method is provided.  Rename() calls
    move(), and then changes the stored file name string to the new name.

    Two Categories of Methods -

    It is important to understand that FILENAME methods fall into two
    categories.  Category I methods manipulate and examine the stored
    filename string but do not access or alter the file system.
    Category II methods access and alter the filesystem but do not always
    examine the filename string.

    An example of a Category I method is is_leaf(), while is_dir() is
    an example of a Category II method.  Is_leaf() simply answers YES
    if the file name string does not contain a '/' character, but does
    not ask if the string is the name of an existing file.  Is_dir(),
    on the other hand, asks if the string is the name of a directory
    that exists in the file system, but does not examine the string.
    As a consequence, is_leaf() can answer YES with the name of a
    directory, and is_dir() can answer YES for a string that does
    not contain a '/' character.  Failure to understand the distinction
    between the two categories can lead to confusion.  The methods are
    listed by category as follows:

    Category I - work on strings without accessing the file system
        components
        dir
        extend
        extension
        has_extension
        is_leaf
        is_pathname
        leaf
        name
        new_path
        node
        null
        operator=
        operator==
        operator!=
        path
        print
        print_n
        println
        remove_extension

    Category II - access and alter the file system
        backup
        copy
        del
        delf
        eq
        exists
        extension_exists
        full_path
        is_dir
        is_link
        is_link_exists
        is_reg
        is_type
        make_link
        mod_time
        move
        newer_than
        readable
        rename
        search
        scan_dir
        size
        writeable



REVISION HISTORY
    02-07-95    Ken         - Added remove_extension
    18-Sep-94   alb         - made operator=, operator==, operator!= not inlines,
                              added prototype for expand_tilde_name
    02-16-94    alski       - uninlined BOOL operator== (FILENAME &, FILENAME &)
	                          and BOOL operator!= (FILENAME &, FILENAME &)
	                          and moved their code into the .cxx file. This is
	                          due to the fact that GNU can not handle it.
    02-04094    judd        - Fixed unterminated strings.
    01-17-94    judd        - Added APOLLO_TEMP stuff for sys5.3 world.
    01-14-94    alski       - Removed the Apollo stuff and used the POSIX
                              <unistd.h> only.
    12-21-93    alski       - Added check for apollo for the headers. It uses
		                      a POSIX header that does not exist in apollo 6.7.
    06-18-93    alb         - Added replace argument to extend()
    10-26-92    alb         - Created

#endif //CLASS_DOC

#ifndef FILENAME_HXX
#define FILENAME_HXX

#include <util/ltx_trans_path.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#include <string.h>
#include <sys/param.h>
#include <sys/types.h>

#include <sys/stat.h>
#include <pwd.h>

//#include <sys/file.h>
#include <sys/wait.h>
#include "include/f_strm.hxx"
#include <string>

#ifdef APOLLO_TEMP
/* This is found in /bsd4.3/usr/include/sys/param.h but not in sys5.3. */
#define MAXPATHLEN 1024
#define MAXSYMLINKS	50
#endif /* APOLLO_TEMP */

extern "C"
{
extern  BOOL is_file_type (TEXT *, LWORD);
extern  VOID expand_name (TEXT *, TEXT *, STS &);
extern  VOID uicFile (const char* , char* , STS &);
extern  TEXT *expand_tilde_name(const char *);
}


class FILENAME
    {
    TEXT *str;       // the stored pathname

    TEXT *skip_node (VOID);

    struct passwd password;
    public:

    /* */ FILENAME (VOID);
    /* */ FILENAME (const char* );
    /* */ FILENAME (FILENAME &);
    /*  */ ~FILENAME (VOID);
    TEXT             *dir (TEXT *, BOOL = NO);
    TEXT             *node (TEXT *, BOOL = NO);
    VOID              components (TEXT *, TEXT *, TEXT *, BOOL = NO);
    TEXT             *path (TEXT *, BOOL = NO);
    TEXT             *leaf (TEXT *);
    TEXT             *new_path (TEXT *, const char *);
    BOOL              exists (VOID);

    std::string       owner(VOID); /*return owner name */
    TEXT             *search (char*, const char* = NULL);
    BOOL              new_path_exists (const char *);
    BOOL              is_link (VOID);
    BOOL              is_leaf (VOID);
    BOOL              is_dir (VOID);
    BOOL              is_reg (VOID);
    VOID              delf (STS &);
    VOID              rename (TEXT *, STS &);
    VOID              delf () { STS sts(STS_DIE); delf(sts); }
    BOOL              is_pathname (VOID);



     BOOL null (VOID)
        { return !str; }

     TEXT *name (VOID) const
        { return str; }

    VOID print (STRM &strm = strm_stdout)
      { strm.printf ((TEXT*)"%s ", (TEXT *)str);}

    VOID print_n (STRM &strm = strm_stdout)
        { strm.printf ((TEXT*)"%s\n", (TEXT *)str);}

    VOID println (STRM &strm = strm_stdout)
        { print_n (strm); }

    FILENAME &operator= (const char* file);

    FILENAME &operator= (FILENAME &f)
        {
        	if (this==&f) return *this;
        	return this->operator= (f.name());}

    BOOL operator== (TEXT *s);

    friend BOOL operator== (FILENAME &f1, FILENAME &f2);

    BOOL operator!= (TEXT *s);

    friend BOOL operator!= (FILENAME &f1, FILENAME &f2);


    BOOL readable (VOID)
        { return ltx_access (str, R_OK) == 0; }

    BOOL writeable (VOID)
        { return ltx_access (str, W_OK) == 0; }

    BOOL is_absolute_path ()
        { return (*str == '/' ? YES : NO ); }

    };

#endif // FILENAME_HXX
