// pathname.cxx -   source for a pathname analyzer object
//
//    Copyright (unpublished) 1991, LTX Corporation, Westwood, MA.
//          All rights reserved.
//          
//          
// Revision History         
// 
// 96-11-15 shm     Added parenthesis to fix compiler warning.
// 05-20-93 wendy   pathname.hxx is now a local include file.
//		    Fixed instances of the delete command it didn't 
// 		    handle the whole array.
//		    Also removed ( & ~1) when allocating strings.
// 10/25/91 jfs     CHanged all allocations to be even length.
// 05/07/91 jfs     Created.
// 
#include "pathname.hxx"

//-h- PATHNAME::PATHNAME (TEXT *pn)
//      Constructs a PATHNAME from pn
//
PATHNAME::PATHNAME (TEXT *pn)
    {
    fp = dirp = extp = leafp = rootp = (TEXT *)NULL;

    if (!pn) return;

    //first, fullpath
    INT l = strlen (pn) + 1;
    fp = (TEXT *)new TEXT [(l+1)];
    strcpy (fp, pn);

    //allocate one string to hold dir, root and ext
    dirp = (TEXT *)new TEXT[(l+1)];
    strcpy (dirp, pn);
    TEXT *p;

     //  scan the string backward, first finding the dot for ext and then
    //  the last '/' for separating dir and root
    // Added parenthesis to enclose the assignment
    if ((p = strrchr(dirp, '.')))
        {
        extp = p+1;    
        *p = EOS;
        }
    //scan backwards for the first '/'; If we find it mid string, null it.
    p = strrchr (dirp, '/');
    if (!p || (p == dirp))   // no slashes or only initial slash ("/foo")
        rootp = dirp;
    else
        {
        *p = EOS;            // there is at least one embedded slash.
        rootp = p+1;         // point past it
        }
    
    //finally, construct the leafname
    l = strlen (rootp) + 1;             // room for EOS
    if (extp) 
        l += (strlen (extp) + 1);       // room for "."
    leafp =  (TEXT *) new TEXT[(l+1)];
    strcpy (leafp, rootp);    
    if (extp)
        {
        strcat (leafp, ".");
        strcat (leafp, extp);
        }
    }

//-h- VOID PATHNAME::~PATHNAME ()
//      Frees all allocated space.
//
PATHNAME:: ~PATHNAME ()
    {
    if (fp) delete [] fp;
    if (dirp) delete [] dirp;
    if (leafp) delete [] leafp;
    }
