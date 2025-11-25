// awt.cpp : Defines the entry point for the application.
//

#include "stdafx.h"
#include <direct.h>
#include <io.h>
#include "awt.h"

#define MAX_LOADSTRING 256

//
// This is the redirector for AWT. Once built, thsi program resides in the xTOS bin
// directory and is named awt.exe. It is hard-coded to call ..\awt\AWT.jar. This hard-
// coded approach is for Phase I of awt for xTOS only.
//
// The assumed directory structure is as such:
//  1. awt.exe resides in <xTOS-Install-Dir>\bin
//  2. AWT.jar resides in <xTOS-Install-Dir>\awt
//
// Note that the bin and awt directories are at the same level. If this changes, then the code 
// herein must change to reflect the new directory structure.
//
// Return Code:
//  0 = Success
//  1 = Failure (tool does not exist where expected)
//

#define thisFilePath "bin\\awt.exe"  // based of xTOS installation structure
#define toolDirectory "awt\\"
#define javaInvoke "javaw -jar" 
#define launchTool "awt.jar"
#define classArgs  "com.credence.tool.awt.AnalogWavetool" 

int APIENTRY _tWinMain(HINSTANCE hInstance,
                       HINSTANCE hPrevInstance,
                       LPTSTR    lpCmdLine,
                       int       nCmdShow)
{
    STARTUPINFO si;
    PROCESS_INFORMATION pi;

    struct _finddata_t toolFile;
    long hFile;

    char fileName[MAX_LOADSTRING];
    char rootDirectoryName[MAX_LOADSTRING];
    char targetDirectory[MAX_LOADSTRING];
    char thisTool[MAX_LOADSTRING];

	int copyLength;

    //
    // Establish where we are in the directory structure.
    // We assume that the actual binary to be launched is
    // in the awt directory at the same level as the bin 
    // directory. If this changes, then this code must change.
    // To change the code, you just need to modify the #defines
    // at the top of this file.
    //
    // The following code establishes where we are and then sets
    // the root directory to one directory up where both the awt
    // and bin directory live.
    //
    GetModuleFileName(NULL, fileName, MAX_LOADSTRING);
    strncpy(rootDirectoryName, fileName, copyLength = (int) (strlen(fileName) - strlen(thisFilePath)));
	rootDirectoryName[copyLength] = NULL;


    // Build up the launch string and any commands passed in
    char loadString[MAX_LOADSTRING] = javaInvoke;
    strcat (loadString, " ");
    strcat (loadString, rootDirectoryName);
    strcat (loadString, toolDirectory);
    strcat (loadString, launchTool);

    //
    // Establish the name of the tool and the full
    // path to it to determine, later on, if it exists.
    //
    strncpy(thisTool, fileName, (int) strlen(fileName));
    thisTool[(int) strlen(fileName)] = NULL;

    // Finish build of the launch string with any commands passed in
    strcat (loadString, " ");
    strcat (loadString, classArgs);
    strcat (loadString, " ");
    strcat (loadString, lpCmdLine);

    // Make sure the tool exists where we expect it.
    if ((hFile = (long) _findfirst(thisTool, &toolFile)) == -1L)
    {
        return(1);      // Tool does not exist. Return failure.
    } else
    {
        _findclose(hFile);
    }

    ZeroMemory( &si, sizeof(si) );
    si.cb = sizeof(si);
    ZeroMemory( &pi, sizeof(pi) );

    //
    // We need to change to the directory before we actually
    // launch the tool.
    //
    strncpy (targetDirectory, rootDirectoryName, (int) sizeof(rootDirectoryName));
    targetDirectory[(int) strlen(rootDirectoryName)] = NULL;
    strcat (targetDirectory, toolDirectory);

    if (_chdir(targetDirectory) != 0) {
        return (1);
    }

    // Launch the tool
    if (!CreateProcess(NULL, 
                       loadString, 
                       NULL, 
                       NULL, 
                       FALSE, 
                       0, 
                       NULL, 
                       NULL, 
                       &si, 
                       &pi)
       )
    {
        return(1);      // Tool launch failed. Return failure.
    }

    return (0);
}
