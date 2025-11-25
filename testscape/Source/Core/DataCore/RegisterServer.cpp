/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */
//---------------------------------------------------------------------------
// Register and OCX server utility function. 
//---------------------------------------------------------------------------

#include "StdAfx.h"
#include "StiException.h"
#include "DataCore.h"
#include "GDataCore.h"

typedef int (*REGPROC) (void);

DATACORE_API void RegisterOcxServer (const CString& fileName)
{
    CString emsg;
    HINSTANCE ocxHInst = LoadLibrary (fileName);
    if (ocxHInst < (HINSTANCE)HINSTANCE_ERROR)
    {
        emsg.Format (StiGDataCore::LoadCString(IDS_OCXREGERROR1), fileName);
        throw StiException (emsg);
    }

    REGPROC dllEntryPoint = (REGPROC) GetProcAddress (ocxHInst, _T ("DllRegisterServer"));
    if (dllEntryPoint != NULL)
    {
        int status = (*dllEntryPoint) ();
        if (status != S_OK)
        {
            emsg.Format (StiGDataCore::LoadCString(IDS_OCXREGERROR3), fileName, status);
            if (status == SELFREG_E_TYPELIB)
                emsg += StiGDataCore::LoadCString (IDS_OCXREGERROR4);
            if (status == SELFREG_E_CLASS)
                emsg += StiGDataCore::LoadCString (IDS_OCXREGERROR5);
            throw StiException (emsg);
        }
    }
    else
    {
        emsg.Format (StiGDataCore::LoadCString(IDS_OCXREGERROR2), fileName);
        throw StiException (emsg);
    }
    FreeLibrary (ocxHInst);
}

DATACORE_API CString GetOemRegistryKey (void)
{
    return StiGDataCore::LoadCString (IDS_REGISTRY_KEY);
}
