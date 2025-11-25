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

#if !defined(DriverGeneration_H)
#define DriverGeneration_H

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#ifndef __AFXWIN_H__
	#error include 'stdafx.h' before including this file for PCH
#endif

class DriverGeneration 
{
public:
	DriverGeneration();

// Implementation
    static void GenerateDriverLib  (const CString&, const CString&);
    static CString GetDriverPath   (void);
private:
    static void CopyUnalteredFiles (const CString& sourceDirectory, const CString& targetDirectory);
    static void CopyAlteredFiles   (const CString& sourceDirectory, const CString& targetDirectory,
                                    const CString& sourceName,      const CString& targetName,
                                    const CString& sourcePrefix,    const CString& targetPrefix);
    static void AlterFile          (const CString& sourceFile,   const CString& targetFile, 
                                    const CString& sourceName,   const CString& targetName,
                                    const CString& sourcePrefix, const CString& targetPrefix);
    static void Substitute         (      CString& line,
                                    const CString& sourceName, const CString& targetName);
};

#endif // !defined(DriverGeneration_H)
