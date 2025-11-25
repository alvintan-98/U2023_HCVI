/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */
//------------------------------------------------------------------------------
// Win32 file version class.
// 
// The WIN32 version class instanciates a representation of an MFC version
// resource.  The version numbers and standard version strings are made available.
//
// Version numbers in the resource are defined in the FILEVERSION as
//              Major, Minor, Engineering, Other.
//                |      |        |          |
//                |      |        +----------+----> Extra Version.
//                +------+-> Full Version
//
// Each of the 4 numbers are 16 bits.  StiWin32FileVersion provides access as 2 32 bit
// numbers for convenience.
//
// The PRODUCTVERSION is available, but has no special meaning to the StiWin32FileVersion
// class.  All of the product version strings are available with the
// GetVersionString(string) function.  The standard version strings are available
// via accessors.
//
// This class is not setup for multiple languages, this could easily be accomplished
// by searching for the correct translation.
//------------------------------------------------------------------------------

#include "stdafx.h"
#include "Win32FileVersion.h"

static char *verStringNames[] =
{                               // Standard microsoft version strings.
	"Comments",
	"CompanyName",
	"FileDescription",
	"FileVersion",
	"InternalName",
	"LegalCopyright",
	"LegalTrademarks",
	"OriginalFilename",
	"PrivateBuild",
	"ProductName",
	"ProductVersion",
	"SpecialBuild"
};

StiWin32FileVersion::StiWin32FileVersion (const CString& fileSpec)
{
//------------------------------------------------------------------------------
// Create version object by getting file's version resource information, extracting
// the version numbers and query string.
//------------------------------------------------------------------------------
	VS_FIXEDFILEINFO FAR *lpVS_FixedFileInfo;
    unsigned long dwHandle = 0;
	DWORD FAR *lpdwTranslation;
    UINT   length;
    char szBuf [256];

    m_versionStringNames = verStringNames;
    m_majorVersionNumber = 0;
    m_minorVersionNumber = 0;
    m_enginVersionNumber = 0;
    m_otherVersionNumber = 0;
    strcpy (szBuf, fileSpec);
    strcpy (m_queryString, "");
    m_versionSize = GetFileVersionInfoSize (szBuf, &dwHandle);
    if (m_versionSize)
    {
        m_versionInfo = new char [m_versionSize];
        if (GetFileVersionInfo (szBuf, 0, m_versionSize, m_versionInfo))
        {
        	VerQueryValue (m_versionInfo, "\\", 
                (VOID FAR * FAR *) &lpVS_FixedFileInfo, &length);
            m_majorVersionNumber = lpVS_FixedFileInfo -> dwFileVersionMS >> 16;
            m_minorVersionNumber = lpVS_FixedFileInfo -> dwFileVersionMS & 0x0000FFFF;
            m_enginVersionNumber = lpVS_FixedFileInfo -> dwFileVersionLS >> 16;
            m_otherVersionNumber = lpVS_FixedFileInfo -> dwFileVersionLS & 0x0000FFFF;
        	VerQueryValue (m_versionInfo, "\\VarFileInfo\\Translation",         // Multi language stuff here.
                (VOID FAR * FAR *) &lpdwTranslation, &length);
    		wsprintf(m_queryString, "\\StringFileInfo\\%04x%04x\\",
	    		LOWORD(*lpdwTranslation), HIWORD(*lpdwTranslation));
        }
    }
}
StiWin32FileVersion::~StiWin32FileVersion ()
{
//------------------------------------------------------------------------------
//------------------------------------------------------------------------------
    if (m_versionSize)
        delete[] m_versionInfo;
}
const CString& StiWin32FileVersion::GetVersionString (const CString& string)
{
//------------------------------------------------------------------------------
// Use language query string and given version string name to create resulting 
// version string.
//------------------------------------------------------------------------------
    UINT   length;
	LPSTR  stringData;
	char stringInfo[256];

    m_queryResult = "";
    if (m_versionSize)
    {
        strcpy (stringInfo, m_queryString);
        strcat (stringInfo, string);
        VerQueryValue (m_versionInfo, stringInfo, (VOID FAR * FAR *) &stringData, &length);
        if (length)
            m_queryResult = stringData;
    }
    return m_queryResult;
}
