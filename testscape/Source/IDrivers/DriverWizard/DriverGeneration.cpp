/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */
//---------------------------------------------------------------------------
// Generate Instrument Driver Library
// 
// Creates the source code for a instrument driver library.
// 1.   Creates directory
// 2.   Copy unchanged files from "Source" Directory to Target directory.
// 3.   Copy files from "Source" Directory to Target directory, and substitute
//      a every string occurance of a source string with the target string.
//---------------------------------------------------------------------------

#include "stdafx.h"
#include "DriverGeneration.h"
#include "resource.h"		// main symbols

#define PERMIT_DRIVER_REGISTRY

#include "Registry.h"
#include "StiException.h"

#ifdef DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// DriverGeneration construction

DriverGeneration::DriverGeneration()
{
}

void DriverGeneration::CopyUnalteredFiles(const CString& sourceDirectory, const CString& targetDirectory)
{
//---------------------------------------------------------------------------
// Strait file copy.
//---------------------------------------------------------------------------
    CString fileName;
    int stringId = IDS_UNALTERED;
    do
    {
        fileName.Empty();
        fileName.LoadString(stringId++);
        if (fileName.GetLength())
        {
            CopyFile (sourceDirectory + fileName, targetDirectory + fileName, TRUE);
            DWORD attr = GetFileAttributes(targetDirectory + fileName);
            attr &= ~ FILE_ATTRIBUTE_READONLY;
            SetFileAttributes(targetDirectory + fileName, attr);
        }
    } while (fileName.GetLength());

}

void DriverGeneration::Substitute (      CString& line,
                                   const CString& sourceName, const CString& targetName)
{
//---------------------------------------------------------------------------
// Substitute one string for another string within a line of text.
//---------------------------------------------------------------------------
    CString left;
    CString right;
    while (line.Find(sourceName) != -1)
    {
        int pos = line.Find(sourceName);
        left = line.Left(pos);
        right = line.Mid(pos + sourceName.GetLength());
        line = left + targetName + right;
    }
}

void DriverGeneration::AlterFile (const CString& sourceFile,   const CString& targetFile,
                                  const CString& sourceName,   const CString& targetName,
                                  const CString& sourcePrefix, const CString& targetPrefix)
{
//---------------------------------------------------------------------------
// Manually copy a file, substituting strings within every line of text.
//---------------------------------------------------------------------------
    CString upperSourceName = sourceName;
    CString upperTargetName = targetName;
    upperSourceName.MakeUpper();
    upperTargetName.MakeUpper();
    CStdioFile source;
    CStdioFile target;
	if (! source.Open(sourceFile, CFile::modeRead | CFile::typeText))
        return;
	if (! target.Open(targetFile, CFile::modeWrite | CFile::modeCreate | CFile::typeText))
        return;
    CString line;
    while (source.ReadString(line))
    {
        Substitute (line, sourceName, targetName);
        Substitute (line, upperSourceName, upperTargetName);
        Substitute (line, sourcePrefix, targetPrefix);
        target.WriteString(line + '\n');
    }
}

void DriverGeneration::CopyAlteredFiles(const CString& sourceDirectory, const CString& targetDirectory,
                                        const CString& sourceName,      const CString& targetName,
                                        const CString& sourcePrefix,    const CString& targetPrefix)
{                                                                      
//---------------------------------------------------------------------------
// Copy and alter source files.
//---------------------------------------------------------------------------
    CString sourceFileName;
    CString targetFileName;
    int stringId = IDS_ALTERED;
    int namePosition;
    do
    {
        sourceFileName.Empty();
        sourceFileName.LoadString(stringId++);
        if (sourceFileName.GetLength())
        {
            namePosition = sourceFileName.Find(sourceName);
            targetFileName = sourceFileName.Left(namePosition) + targetName;
            targetFileName += sourceFileName.Mid(namePosition + sourceName.GetLength());
            AlterFile (sourceDirectory + sourceFileName, targetDirectory + targetFileName, 
                       sourceName, targetName, sourcePrefix, targetPrefix);
        }
    } while (sourceFileName.GetLength());
}

CString DriverGeneration::GetDriverPath()
{
	LONG lRet;
	StiRegistry Registry ("Software\\Sti\\TestScape", HKEY_LOCAL_MACHINE);
	
	// open registry...
	if( ERROR_SUCCESS != ( lRet = Registry.OpenKey() ) )
	{
        CString error;
        error.LoadString (IDS_OEM_REGISTRY_ERROR);
        throw StiException (error);
	}
	                            
    CString registryValue;
    CString driverPath;
    registryValue.LoadString (IDS_IDRIVER_PATH);
	lRet = Registry.GetValue (registryValue, driverPath);
    StiRegistry::MakePathEndInSlash (driverPath);
    return driverPath;
}

void DriverGeneration::GenerateDriverLib(const CString& testName, const CString& prefix)
{
//---------------------------------------------------------------------------
// Create an Visual C++ application DLL by copying and modifying an existing
// application DLL.
//---------------------------------------------------------------------------
    CString sourceName;
    sourceName.LoadString(IDS_TYPESOURCE);
    CString sourcePrefix;
    sourcePrefix.LoadString(IDS_TYPESOURCE2);
    CString programName = testName;
    CString driverPath = GetDriverPath();
    CString sourceDirectory = driverPath + sourceName;
    if (GetFileAttributes (sourceDirectory) != FILE_ATTRIBUTE_DIRECTORY)
    {
        CString message;
        message.Format(IDS_NOSOURCE, sourceDirectory);
        AfxMessageBox (message);
        return;
    }
    if (driverPath == "")
    {
        AfxMessageBox (IDS_NOTARGET);
        return;
    }
    if (GetFileAttributes (driverPath) == 0xFFFFFFFF)
    {
        AfxMessageBox (IDS_NOTARGET);
        return;
    }
    CString targetDirectory = driverPath + programName;
    if (GetFileAttributes (targetDirectory) == 0xFFFFFFFF)
    {
        CreateDirectory    (targetDirectory, NULL);
        CopyUnalteredFiles (sourceDirectory + '\\', targetDirectory + '\\');
        CopyAlteredFiles   (sourceDirectory + '\\', targetDirectory + '\\', 
                            sourceName, programName, sourcePrefix, prefix);
    }
}

