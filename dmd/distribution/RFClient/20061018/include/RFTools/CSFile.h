
/*=======================================================*
 |                                                       |
 |  Copyright (C) 2000, Modulation Instruments, Inc.     |
 |  7606 N Union Blvd                                    |
 |  Colorado Springs, CO 80920                           |
 |                                                       |
 |  All rights reserved.                                 |
 |  The source code contained in this file is a          |
 |  proprietary trade secret of Modulation Instruments   |
 |  No part of this program may be copied,               |
 |  transmitted, or duplicated by any means without      |
 |  prior written approval of Modulation Instruments     |
 |                                                       |
 *=======================================================*/

/*=======================================================*
 | Purpose: CSFile is a collection of static function to
 |          support a managed way of opening files in a 
 |          set of paths.
 | 
 | Usage:   Typically, at startup, the paths are setup:
 |
 |      AddDirectoryTail("/somewhere/Directory1");
 |      AddDirectoryTail("/elsewhere/Directory2");
 |      AddDirectoryTail("/somewhere/Directory3");
 |
 |  then, when a file is opened using CSFile:
 |
 |      FILE* fp = CSFile::Open("file.dat", "r");
 |
 |  CSFile will attempt to open files in the following order:
 |
 |      ./file.dat
 |      /somewhere/Directory1/file.dat
 |      /elsewhere/Directory2/file.dat
 |      /somewhere/Directory3/file.dat
 |
 |  The first file which is succesfully opened will be returned
 |
 *=======================================================*/

#ifndef CSFile_H
#define CSFile_H

#include "RFToolsLibrary.h"     // Place before all other Credence header files!
#include <stdio.h>
#include "CSTypes.h"

INTERNAL_USE_FILE

class CSDataTree;

class RFTOOLS_LINKSPEC CSFile  
{

public:

    typedef enum {
        OPEN_LOCALLY_FIRST = 0,     // try to open locally first (before any of the paths)
        OPEN_LOCALLY_LAST,          // try to open locally last  (after all of the paths)
        NO_LOCAL                    // never attempt to open locally (./filename) - use only the paths
    } OpenFlags;

/*============================================================*
    Find a file using the current search path (does not open it)
    For example, if there were three items in the path list,
    this would attempt to look in:
        ./filename
        path1/filename
        path2/filename
        path3/filename
    Returns: true if a file was found
 *============================================================*/
    static bool Find
    (
        const char* filename,       // [in] name of file to find
        char*       nameBuffer,     // [out] the full path and name will be put here
        CSUInt32    bufferSize,     // [in] length of buffer
        OpenFlags openFlags = OPEN_LOCALLY_FIRST
    );

/*============================================================*
    Open a file using the current search path
    For example, if there were three items in the path list,
    this would attempt to open:
        ./filename
        path1/filename
        path2/filename
        path3/filename
 *============================================================*/
    static FILE* Open
    (
        const char* filename,       // [in] name of file to open
        const char* mode,           // [in] mode "r", "w", etc
        OpenFlags openFlags = OPEN_LOCALLY_FIRST
    );

/*============================================================*
    Open a file for write - this writes in the current directory
    This will through an exception on failure
 *============================================================*/
    static FILE* OpenForWrite
    (
        const char* filename, 
        const char* mode="w"
    );

/*============================================================*
    Add a directory to the head of the search path
 *============================================================*/
    static void AddDirectoryHead
    (
        const char* directory       // [in] directory to add to search list
    );

/*============================================================*
    Add a directory to the tail of the search path
 *============================================================*/
    static void AddDirectoryTail
    (
        const char* directory       // [in] directory to add to search list
    );

/*============================================================*
   Remove a directory from the front of the search path
 *============================================================*/
    static void RemoveDirectory
    (
        const char* directory       // [in] directory to remove from search list
    );

/*============================================================*
   Remove all directories from the search path
 *============================================================*/
    static void RemoveAll();

/*============================================================*
    get the number of directories in the list
 *============================================================*/
    static CSUInt32 GetNDirectories();

/*============================================================*
   get the nth directory in the path (zero based)
   Returns: NULL for bad index
 *============================================================*/
    static const CSChar* GetDirectory
    (
        CSUInt32 index
    );

/*============================================================*
   public data
 *============================================================*/
    static bool         logOpens;   // writes all open messages to LOG
    static CSDataTree*  pDataTree;  // if not null, writes all open files to datatree
    static bool         debug;      // display messages on all open attempts

private:

};

#endif
