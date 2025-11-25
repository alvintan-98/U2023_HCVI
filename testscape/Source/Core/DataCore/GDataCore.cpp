//
// Copyright (c) 2000 StepTech Inc.
// All Rights Reserved
//
//---------------------------------------------------------------------------
// Class that holds the the DLL specific - globle Datacore stuff.
//
//---------------------------------------------------------------------------

#include "stdafx.h"

#include "StiException.h"

#include "DataCore.h"
#include "GDataCore.h"

HINSTANCE g_datacoreHInst = NULL;

//StiGDataCore::StiGDataCore ()
//{
//}
StiGDataCore::~StiGDataCore ()
{
}
const HINSTANCE& StiGDataCore::GetHInst (void) 
{
//---------------------------------------------------------------------------
// Convient handle access.
//---------------------------------------------------------------------------
    return g_datacoreHInst;
}
#define MAX_STRINGTABLE_LENGTH ( 4098 * sizeof( TCHAR ) )
CString StiGDataCore::LoadCString (UINT resourceId)
{
    CString userString;
    char string [MAX_STRINGTABLE_LENGTH];
    if (::LoadString (g_datacoreHInst, resourceId, string, MAX_STRINGTABLE_LENGTH))
        userString = string;
    return userString;
}

void StiGDataCore::MakeFileError(const CString& component, 
                                 int programVersion, int fileVersion)
{
    CString errorMessage;
    errorMessage.Format (StiGDataCore::LoadCString (IDS_FILEVERSIONERROR),
                         component, DATACORE_VERSION >> 16, 
                         programVersion & 0x0000FFFF);
    StiFileVersionException x;
    x.SetFileFileVersion (fileVersion);
    x.SetProgramFileVersion (programVersion);
    x.SetMessage (errorMessage);
    throw x;
}

CString StiGDataCore::GetHostByName()
{
    char computerName [128];
    DWORD characterCount = 128;
    GetComputerName(computerName, &characterCount);
    return CString (computerName);
}

//---------------------------------------------------------------------------
// DLL entry point
// Used to stash the DLL handle.
//---------------------------------------------------------------------------
DATACORE_API BOOL APIENTRY DllMain( HANDLE hModule, 
                       DWORD  ul_reason_for_call, 
                       LPVOID lpReserved
					 )
{
    switch (ul_reason_for_call)
	{
		case DLL_PROCESS_ATTACH:
            g_datacoreHInst = (HINSTANCE) hModule;
            break;
		case DLL_THREAD_ATTACH:
		case DLL_THREAD_DETACH:
		case DLL_PROCESS_DETACH:
			break;
    }
    return TRUE;
}





