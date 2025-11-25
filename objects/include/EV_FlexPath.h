/*************************************************************************\
* (c) Copyright 2002-2012, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

#pragma once

// This is a protected API for the Unison 3rd party interface. Do not change
// the API without explicit authorization.
#include <stdio.h>
#include <fstream>
#include <EV_FlexSection.h>

class EVf_Path
{
    public:
                EVf_Path();
               ~EVf_Path();
    void        SetPath(const char* path_string); 
    void        SetLockFileMode();
    void        ClearLockFileMode();
    std::shared_ptr<std::iostream> OpenFile(int open_mode, const char* file_name, const char* suffix = 0); 
    void        CloseFile();
    void        DebugDump(FILE* fp=stderr, int indent=0) const;

                /*  inline data retrival methods  */

    // FILE*       GetFILE() const;
    char*       GetPathName() const;
    char*       GetFileName() const;
    char*       GetFullPathName() const;
    const char* Id() const;

    private:

    char*       path_name;    /*  directory path.     e.g. "/net/source/stuff/zzz"   */
    char*       file_name;    /*  file name and suffix.  */
    char*       full_path_name; /*  path_name/file_name.suffix  */
    char*       lock_file_cmd;/*  rm command to remove lock file.  */
    int         open_mode;    /*  EVf_OpenMode   { EVf_NotOpened, EVf_Create, EVf_Update, EVf_ReadOnly }; */
    int         lock_flag;    /*  true if a .LCK file is made.  */
    std::shared_ptr<std::iostream> fp;           /*  File Pointer handle.  */

    //                EVf_Path(EVf_Path&);      // intensionally not implemented.
    // EVf_Path&   operator=(EVf_Path&);     // intensionally not implemented.
};
inline char*       EVf_Path::GetPathName() const     { return path_name; };
inline char*       EVf_Path::GetFullPathName() const { return full_path_name; };
inline char*       EVf_Path::GetFileName() const     { return file_name; };
inline const char* EVf_Path::Id() const              { return "EVf_Path"; };
inline void        EVf_Path::ClearLockFileMode()     { lock_flag = 0; }

