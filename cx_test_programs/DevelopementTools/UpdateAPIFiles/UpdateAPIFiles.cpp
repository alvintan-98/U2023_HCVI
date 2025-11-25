// UpdateAPIFiles.cpp : Defines the entry point for the console application.
//

#include "stdafx.h"
#include "UpdateAPIFiles.h"
#include "OemRegistry.h"

#ifdef DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// The one and only application object

CWinApp theApp;

using namespace std;

static void UpdateApiFilesDirectory(const CString& sourceDirectory, const CString& targetDirectory)
{
//------------------------------------------------------------------------------
// List sti files for the given directory.
//------------------------------------------------------------------------------
    CString fileName;
    int stringId = IDS_FILE_LIST;
    for (int i = 0 ; i < 2 ; i++)
    {
        fileName.LoadString(stringId++);
        if (fileName.GetLength())
        {
            DWORD attr = GetFileAttributes(targetDirectory + fileName);
            if (attr != 0xFFFFFFFF)
            {
                CopyFile (sourceDirectory + fileName, targetDirectory + fileName, FALSE);
                attr &= ~ FILE_ATTRIBUTE_READONLY;
                SetFileAttributes(targetDirectory + fileName, attr);
            }
        }
    }
}                          

static void UpdateApiFilesTree(const CString& source, const CString& target) 
{
//------------------------------------------------------------------------------
// Load test programs from given directory, search subdirectories.  Recursive.
//------------------------------------------------------------------------------
    struct  _WIN32_FIND_DATAA fileInfo;
    HANDLE  searchHandle;
    CString nextPath;
    CString nextTargetPath;

    UpdateApiFilesDirectory (source, target);
    nextPath = target;
    nextPath += "*.*";
    if ((searchHandle = FindFirstFile (nextPath, &fileInfo)) == INVALID_HANDLE_VALUE)
        return;
    if (FindNextFile (searchHandle, &fileInfo) != TRUE)
        return;

    while (FindNextFile (searchHandle, &fileInfo) == TRUE)
        if (fileInfo.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY)
        {
            nextTargetPath = target;
            nextTargetPath += fileInfo.cFileName;
            nextTargetPath += "\\";
            UpdateApiFilesTree(source, nextTargetPath);
        }
    FindClose (searchHandle);

    return;
}

int _tmain(int argc, TCHAR* argv[], TCHAR* envp[])
{
	int nRetCode = 0;

	// initialize MFC and print and error on failure
	if (!AfxWinInit(::GetModuleHandle(NULL), NULL, ::GetCommandLine(), 0))
	{
		// TODO: change error code to suit your needs
		cerr << _T("Fatal Error: MFC initialization failed") << endl;
		nRetCode = 1;
	}
	else
	{
        StiOemRegistry::UpdateRegistryData("Current");
        CString sourcePath;
        sourcePath.LoadString(IDS_TYPESOURCE);
        sourcePath = StiOemRegistry::GetStarterProgramPath() + sourcePath;
        sourcePath += "\\";
        UpdateApiFilesTree (sourcePath, StiOemRegistry::GetMaintenancePath());
	}

	return nRetCode;
}


