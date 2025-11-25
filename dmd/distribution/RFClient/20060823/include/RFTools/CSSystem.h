#ifndef CSSystem_H
#define CSSystem_H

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
 | Purpose: Various system calls
 *=======================================================*/

#include "RFToolsLibrary.h"    // MUST be first header in source file!

#include "CSTypes.h"
#include "CSString.h"

#ifdef CS_OS_LINUX
 #include <sys/types.h>
 #include <sys/stat.h>
#endif

INTERNAL_USE_FILE

enum OSVersions
{
    NonCompatibleOS,    // Doesn't conform to requirements for ASL3000RF
    WindowsNT4x,
    Windows2000,
    WindowsXP
};



/*============================================================*
    Create a directory, including any parent paths
    returns 1 if no error
 *============================================================*/
int RFTOOLS_LINKSPEC CSCreateDirectory
(
    const CSChar* path
);



/*============================================================*
    Sleep for the specified number of ms
    0 = give up the CPU
 *============================================================*/
extern RFTOOLS_LINKSPEC void CSSleepMs
(
    CSUInt32 CSlliseconds
);




/*============================================================*
    Copy the array of data byte swapped
 *============================================================*/
extern RFTOOLS_LINKSPEC void CopyUInt32Swapped
(
    CSUInt32* dest, 
    const CSUInt32* source,
    CSUInt32 nElements
);



/*============================================================*
    Copy the array of data byte swapped
 *============================================================*/
extern RFTOOLS_LINKSPEC inline void CopyInt32Swapped
(
    CSInt32* dest, 
    const CSInt32* source,
    CSUInt32 nElements
)
{
    CopyUInt32Swapped((CSUInt32*) dest, (CSUInt32*) source, nElements);
}



/*============================================================*
    Copy the array of data byte swapped
 *============================================================*/
extern RFTOOLS_LINKSPEC inline void CopyFloat32Swapped
(
    CSFloat32* dest, 
    const CSFloat32* source,
    CSUInt32 nElements
)
{
    CopyUInt32Swapped((CSUInt32*) dest, (CSUInt32*) source, nElements);
}



/*============================================================*
    Copy the array of data byte swapped
 *============================================================*/
extern RFTOOLS_LINKSPEC inline void CopyFloat64Swapped
(
    CSFloat64* dest, 
    const CSFloat64* source,
    CSUInt32 nElements
)
{
    CopyUInt32Swapped((CSUInt32*) dest, (CSUInt32*) source, nElements*2);
}



/*============================================================*
    Get a piece of memory the is properly aligned for cache
 *============================================================*/
extern RFTOOLS_LINKSPEC void AllocateCacheAligned
(
    CSUInt32    requestedBytes,         // (Input) how many bytes you want
    void**      realPointer,            // (Output) address of true allocation (delete[] (char*) realPointer to get rid of it)
    void**      alignedPointer          // (Output) aligned address
);



/*======================================================================*
    Returns an enum representing the OS version
 *======================================================================*/
enum OSVersions CSGetOSVersion();



/*======================================================================*
    Validates path to host folder specified in CSROOT (true if valid)
 *======================================================================*/
extern RFTOOLS_LINKSPEC CSBoolean CSValidateCSROOT
(
    const CSChar* pCSROOT
);



/*======================================================================*
    Gets user name of currently logged in user (LINUX and Windows)
 *======================================================================*/
extern RFTOOLS_LINKSPEC const CSChar* GetLoggedInUser();



/*======================================================================*
    Gets host computer name
 *======================================================================*/
extern RFTOOLS_LINKSPEC CSString GetHostComputerName();



/*======================================================================*
    Shutdown (and optionally reboot) a computer
 *======================================================================*/
extern RFTOOLS_LINKSPEC void ShutdownComputer
(
    const CSChar* pComputerName,    // [in] name of computer to shutdown
    CSUInt32      waitTime,         // [in] number of seconds before shutting down
    CSBoolean     rebootComputer    // [in] true to reboot instead of shutdown
);



/*======================================================================*
    Fix wrong slashes and double slashes in a directory name string
 *======================================================================*/
extern RFTOOLS_LINKSPEC void FixDirectoryName
(
    CSString& directory             // [in] directory name to be corrected
);

#endif //CSSystem_H

