#ifndef OCXINFO_H
#define OCXINFO_H

#include "DirSystem.h"

struct OcxRef 
{
    UINT  maskId;
    char* controlName;
    char* dllName;
    char* guid;
};

class StiTestScapeOcxInfo
{
public:
    static OcxRef& GetOcxRef  (int index);
    static int GetNumberOfOcxRefs (void);
    static UINT CheckControls (const char* ocxFilePath, UINT registrationMask);
    static CString CreateControlMessage(UINT regMask, const CString& path);
	static BOOL RegisterOCXControls (const CString& codePath, UINT registrationMask, BOOL check,CString *errorMessages = NULL, CListBox* listBox = NULL);
	static BOOL StiTestScapeOcxInfo::IsUserAdmin(VOID);
	static BOOL StiTestScapeOcxInfo::VerifyDllFile(const char* fileName);
	static BOOL StiTestScapeOcxInfo::RegisterOcxServer (const char* fileName);
	static void StiTestScapeOcxInfo::addListBoxLine(CListBox* listBox, CString line,BOOL deleteCurrent = 0);
    static CString OcxPath (const char* controlName, const char* guid);
};

#endif