// VarFileGenerator.cpp : Defines the entry point for the console application.
//

#include "stdafx.h"
#include "VarFileGenerator.h"

#include "DeviceTestObject.h"
#include "StiException.h"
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

static void CheckAndFixDirectory(const CString& directory)
{
//------------------------------------------------------------------------------
// Check for directory required to run.  The install should already have created 
// them.  If it does do not exist, create it.
//------------------------------------------------------------------------------
    if (GetFileAttributes(directory) == 0xFFFFFFFF)
        CreateDirectory(directory, NULL);
}

static BOOL OpenTestObject(const CString& fileSpec, StiDeviceTestObject& testObject)
{
//------------------------------------------------------------------------------
// Open the test object from the specified file.
//------------------------------------------------------------------------------
    BOOL success = FALSE;
    TRY
    {
        if (GetFileAttributes(fileSpec) != 0xFFFFFFFF)
        {
    	    CFile testFile(fileSpec, CFile::modeRead | CFile::typeBinary);
            CArchive ar(&testFile, CArchive::load);
            try
            {
                success = TRUE;
            	testObject.Serialize(ar);
                testObject.MoveModeVariablesToGlobalParameters();
            }
            catch (StiFileVersionException x)
            {
                CString msg;
                msg.Format(IDS_FORMATCHANGE, fileSpec);
                AfxMessageBox (msg);
                success = FALSE;
            }
            ar.Close();
        }
    }
    CATCH (CException, x)
    {
        CString msg;
        msg.Format(IDS_FORMATCHANGE, fileSpec);
        AfxMessageBox (msg);
        success = FALSE;
    }
    END_CATCH
	return success;
}

static int ConvertTestProgramDirectory(const CString& source, const CString& target, TEST_PROGRAM_TYPE testType) 
{
//------------------------------------------------------------------------------
// List sti files for the given directory.
//------------------------------------------------------------------------------
    StiDeviceTestObject testObject;
    struct  _WIN32_FIND_DATAA fileInfo;
    HANDLE	searchHandle;
    CString search = source;
    CString extension;
    extension.LoadString(IDS_TYPEEXT + testType);
    search += '*';
    search += extension;
    LVFINDINFO findInfo;
    findInfo.flags = LVFI_STRING;
    BOOL success;
    int  total = 0;


    if ((searchHandle = FindFirstFile (search, &fileInfo )) != INVALID_HANDLE_VALUE)
        do
        {
            CString fileName = fileInfo.cFileName;
            success = OpenTestObject(source + fileName, testObject);
            fileName = fileName.Left(fileName.Find('.'));
            findInfo.psz = fileName;
            fileName += ".var";
            if (success)
            {
                testObject.SaveAsText(target + fileName);
                total++;
            }
        }
        while (FindNextFile (searchHandle, &fileInfo) == TRUE);
	FindClose (searchHandle);
    return total;
}                          

static int ConvertTestProgramTree(const CString& source, const CString& target, TEST_PROGRAM_TYPE testType) 
{
//------------------------------------------------------------------------------
// Load test programs from given directory, search subdirectories.  Recursive.
//------------------------------------------------------------------------------
    struct  _WIN32_FIND_DATAA fileInfo;
    HANDLE  searchHandle;
    CString nextPath;
    CString nextSourcePath;

    int total = ConvertTestProgramDirectory (source, target, testType);
    nextPath = source;
    nextPath += "*.*";
    if ((searchHandle = FindFirstFile (nextPath, &fileInfo)) == INVALID_HANDLE_VALUE)
        return total;
    if (FindNextFile (searchHandle, &fileInfo) != TRUE)
        return total;

    while (FindNextFile (searchHandle, &fileInfo) == TRUE)
        if (fileInfo.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY)
        {
            nextSourcePath = source;
            nextSourcePath += fileInfo.cFileName;
            nextSourcePath += "\\";
            total += ConvertTestProgramTree(nextSourcePath, target, testType);
        }
    FindClose (searchHandle);

    return total;
}

static int ConvertFileTypes (const char* startDirectory, const char* targetDirectory)
{
    int total = 0;
    total += ConvertTestProgramTree(startDirectory, targetDirectory, TEST_TYPE_SIMPLE);
    total += ConvertTestProgramTree(startDirectory, targetDirectory, TEST_TYPE_CALIBRATION);
    total += ConvertTestProgramTree(startDirectory, targetDirectory, TEST_TYPE_CHECKER);
    return total;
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
        CString sourcePath = "\\TestScape\\Maintenance\\";
        CString targetPath = "\\TestScape\\Temp\\";
        CheckAndFixDirectory(targetPath);
        int filesFound = ConvertFileTypes (sourcePath, targetPath);
		CString strHello;
		strHello.Format(IDS_HELLO, filesFound);
		cout << (LPCTSTR)strHello << endl;
	}

	return nRetCode;
}


