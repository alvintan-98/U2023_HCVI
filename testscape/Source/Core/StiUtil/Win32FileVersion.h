/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */
//------------------------------------------------------------------------------
// Resource Version class
// 
// The resource version class instanciates a representation of an MFC version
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
#ifndef StiWin32FileVersion_H
#define StiWin32FileVersion_H

class StiWin32FileVersion
{
public:
    //-------------------- 'get' or 'set' functions--------------
    const CString& GetComments          (void) {return GetVersionString (m_versionStringNames[ 0]);}
    const CString& GetCompanyName       (void) {return GetVersionString (m_versionStringNames[ 1]);}
    const CString& GetFileDescription   (void) {return GetVersionString (m_versionStringNames[ 2]);}
    const CString& GetFileVersion       (void) {return GetVersionString (m_versionStringNames[ 3]);}
    const CString& GetInternalName      (void) {return GetVersionString (m_versionStringNames[ 4]);}
    const CString& GetLegalCopyright    (void) {return GetVersionString (m_versionStringNames[ 5]);}
    const CString& GetLegalTrademarks   (void) {return GetVersionString (m_versionStringNames[ 6]);}
    const CString& GetOriginalFilename  (void) {return GetVersionString (m_versionStringNames[ 7]);}
    const CString& GetPrivateBuild      (void) {return GetVersionString (m_versionStringNames[ 8]);}
    const CString& GetProductName       (void) {return GetVersionString (m_versionStringNames[ 9]);}
    const CString& GetProductVersion    (void) {return GetVersionString (m_versionStringNames[10]);}
    const CString& GetSpecialBuild      (void) {return GetVersionString (m_versionStringNames[11]);}
    const int GetMajorVersionNumber         (void) {return m_majorVersionNumber;}
    const int GetMinorVersionNumber         (void) {return m_minorVersionNumber;}
    const int GetEngVersionNumber           (void) {return m_enginVersionNumber;}
    const int GetOtherVersionNumber         (void) {return m_otherVersionNumber;}
    const int GetFullVersionNumber  (void) {return (m_majorVersionNumber << 16) + m_minorVersionNumber;}
    const int GetExtraVersionNumber (void) {return (m_enginVersionNumber << 16) + m_otherVersionNumber;}
    //-----------------------------------------------------------
    StiWin32FileVersion (const CString&);
    ~StiWin32FileVersion ();
    const CString& GetVersionString (const CString&);
private:
    char* m_versionInfo;
    char  m_queryString[128]; 
    CString m_queryResult;              // From last GetVersionString().
    int   m_versionSize;
    char** m_versionStringNames;            // MFC standard strings.
    int   m_majorVersionNumber;
    int   m_minorVersionNumber;
    int   m_enginVersionNumber;
    int   m_otherVersionNumber;
};

#endif
