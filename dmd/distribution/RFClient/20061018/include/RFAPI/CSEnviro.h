
#ifndef CSEnviro_H
#define CSEnviro_H

/*======================================================*
 |                                                      |
 | Copyright (C) 2001, Credence Systems Corp.           |
 | 7899 Lexington Drive, Suite 201                      |
 | Colorado Springs, CO 80920                           |
 |                                                      |
 | All rights reserved.                                 |
 | The source code contained in this file is a          |
 | proprietary trade secret of Credence Systems Corp.   |
 | No part of this program may be copied,               |
 | transmitted, or duplicated by any means without      |
 | prior written approval of Credence Systems Corp.     |
 |                                                      |
 *======================================================*/

/*=======================================================*
 | Purpose: Setup the file search paths, and other setup
 |          Requires that you have two environment vars set
 |              CSROOT : base directory for all MVNA stuff 
 |                       typically C:/MVNA
 |              CPUMHZ : CPU speed in MHz (used for timing)
 *=======================================================*/

#include "RFAPILibrary.h"     // Place before all other Credence header files!
#include "RFTools/CSTypes.h"
#include "RFTools/CSString.h"

INTERNAL_USE_FILE

class CSStatus;

class RFAPI_LINKSPEC CSEnviro
{

public:

/*============================================================*
    Load all values
    Throws: CSStatus*
 *============================================================*/
    static void Load();

/*============================================================*
    Get the bin directory name
 *============================================================*/
    static const CSChar* GetBinDirectory();

/*============================================================*
    Get the cal input directory
 *============================================================*/
    static const CSChar* GetCalInputDirectory();

/*============================================================*
    Get the cal output directory
 *============================================================*/
    static const CSChar* GetCalOutputDirectory();

/*============================================================*
    Get the code directory name
 *============================================================*/
    static const CSChar* GetCodeDirectory();

/*============================================================*
    Get the factory defaults directory name
 *============================================================*/
    static const CSChar* GetFactoryDefaults();

/*============================================================*
    Get the home directory name
 *============================================================*/
    static const CSChar* GetHomeDirectory();

/*============================================================*
    Get the local defaults directory name
 *============================================================*/
    static const CSChar* GetLocalDefaults();

/*============================================================*
    Get the log directory
 *============================================================*/
    static const CSChar* GetLogDirectory();

/*============================================================*
    Get the RFVT directory name
 *============================================================*/
    static const CSChar* GetRFVTDirectory();

/*============================================================*
    Get the root directory name
 *============================================================*/
    static const CSChar* GetRootDirectory();

/*============================================================*
    Get the SpecAn directory
 *============================================================*/
    static const CSChar* GetSpecAnDirectory();

/*============================================================*
    Get the Standard cal input directory
 *============================================================*/
    static const CSChar* GetStdCalInputDirectory();

/*============================================================*
    Get the system diagnostics output directory name
 *============================================================*/
    static const CSChar* GetSysDiagsDirectory();

/*============================================================*
    Get the system test output directory name
 *============================================================*/
    static const CSChar* GetSysTestDirectory();

/*============================================================*
    Get the waveform directory name
 *============================================================*/
    static const CSChar* GetWaveformDirectory();

/*============================================================*
    Get the username
 *============================================================*/
    static const CSChar* GetUsername();

/*============================================================*
    Get the nth directory to search for files
    Returns: null if not valid
 *============================================================*/
    static const CSChar* GetSearchDir
    (
        CSUInt32 index
    );

/*============================================================*
    Adds path (prepends) to the list of directories to search
    This also adds all the standard subdirectories, and
    revectors all the GetXXX to look in these subdirectories
 *============================================================*/
    static void PrependPath
    (
        const CSChar* path
    );

/*============================================================*
    Get the Standard cal input directory
 *============================================================*/
    static const CSChar* StdCalInputDirectory();

};

#endif
