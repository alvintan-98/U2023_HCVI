// pathname.hxx - object contains a pathname and has members which give
//                      the various parts of a path.
//
//          Copyright 1991, LTX Corporation, Westwood, MA
//                      All rights reserved.
//
#ifdef CLASS_DOC
 NAME
    PATHNAME    -   pathname object for use in obtaining pieces of a
                    file path.

 BASE CLASS

 SYNOPSIS
    PATHNAME  PATHNAME (TEXT *pn = NULL);
    TEXT    *fullpath ();
    TEXT    *dir ();
    TEXT    *ext ();
    TEXT    *leaf ();
    TEXT    *root ();

 DATA TYPES

 DESCRIPTION
    PATHNAME provides a simple tool for extracting the various parts of a
    UNIX pathname, namely, full pathname, directory, leafname, root, and
    extension.  For example, if the full pathname is

            /ltx/diagnostics/ap_ck.vti
    then
            fullpath = "/ltx/diagnostics/ap_ck.vti"
            dir      = "/ltx/diagnostics"
            ext      = "vti"
            leaf     = "ap_ck.vti"
            root     = "ap_ck"

    Links are not resolved at this implementation.

 METHODS

    PATHNAME  PATHNAME (TEXT *pn = NULL);
        The constructor analyzes pn into its parts and allocates enough room
        to hold them.

    PATHNAME  ~PATHNAME ()
        The destructor frees all space allocated to the object.

    TEXT *fullpath ()
        Returns the address of the full pathname.

    TEXT *dir ()
        Returns the address of the directory pathname.

    TEXT *ext ()
        Returns the address of the extension text.

    TEXT *leaf ()
        Returns the address of the directory-local name.

    TEXT *root ()
        Returns the address of the root part of pathname.

 REVISION HISTORY

        04-23-91    jfs     Created.

#endif // CLASS_DOC


#ifndef PATHNAME_HXX
#define PATHNAME_HXX

#include "include/ltx_std.h"
#include <X11/Intrinsic.h>
#include <Xm/Xm.h>

class PATHNAME
    {
    private:
        TEXT *fp;
        TEXT *dirp;
        TEXT *extp;
        TEXT *leafp;
        TEXT *rootp;
    public:
        PATHNAME (TEXT *pn = NULL);
       ~PATHNAME ();
    TEXT         *fullpath  () {return fp;};
    TEXT         *dir       () {return dirp;};
    TEXT         *ext       () {return extp;};
    TEXT         *leaf      () {return leafp;};
    TEXT         *root      () {return rootp;};
    };


#endif /* PATHNAME_HXX */
