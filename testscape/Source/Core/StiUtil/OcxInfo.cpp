//

#include "stdafx.h"
#include "OcxInfo.h"
#include "Registry.h"
#include "ProcessLaunch.h"
#include "StiException.h"
#include "CAccount.h"
#include "AccountRegistry.h"

#ifdef DEBUG
#define new DEBUG_NEW
#endif

static OcxRef controlReference[] =
{
    0x00000001, "IDrivers",         "IDRIVERS.DLL", "",
    0x00000002, "BinSetup",         "BINSETUP.OCX", "{7EA059E6-3889-11D4-9260-0050DA7B2038}",
    0x00000004, "DataLog",          "DATALOG.OCX" , "{BA9DD026-E380-11D3-9260-0050DA7B2038}",
    0x00000008, "HardwareStatus",   "HARDSTAT.OCX", "{0F7D1186-905D-11D4-9260-00C0F04D9D4F}",
    0x00000010, "PeekPoke",         "PEEKPOKE.OCX", "{A5934CE6-24BD-11D4-9260-0050DA7B2038}",
    0x00000020, "PinMap",           "PINMAP.OCX"  , "{D32698F8-782C-11D4-BB8F-00D0B71CA8E6}",
    0x00000040, "ProbHand",         "PROBHAND.OCX", "{02A0B066-3096-11D4-9260-0050DA7B2038}",
    0x00000080, "RunTestProgram",   "RUNTPROG.OCX", "{88C25E06-CF5B-11D4-9260-00C0F04D9D4F}",
    0x00000100, "Sequence",         "SEQUENCE.OCX", "{BEFEEA86-F9E2-11D5-9260-00C0F04D9D4F}",
    0x00000200, "SignalView",      "SIGNALVIEW.OCX","{04B72226-5EE8-11D2-BE9A-0000C0545CC6}",
    0x00000400, "TesterConfig",     "TESTERCF.OCX", "{E8EA0E66-065F-11D4-9260-0050DA7B2038}",
    0x00000800, "TesterStatus",     "TESTERST.OCX", "{8563D426-5E25-11D4-9260-0050DA7B2038}",
    0x00001000, "TestExec",         "TESTEXEC.OCX", "{00FB3F5C-E2B5-11D3-9260-0050DA7B2038}",
    0x00002000, "TPEdit",           "TPEDIT.OCX",   "{BD22A2BA-5A19-400A-9B26-A179EC7B61D6}",
    0x00004000, "TraceLog",         "TRACELOG.OCX", "{C90878F8-EBD3-11D3-BB83-00D0B71CA8E6}",
    0x00008000, "UnitSelect",       "UNITSLCT.OCX", "{625169C9-2236-11D7-9260-00C0F04D9D4F}",
    0x00010000, "TabularDeviceTool","TDT.OCX",      "{006E93C4-D90A-4909-B255-A0FFA225DB8D}",
    0         , ""                  "",             
};


typedef int (*REGPROC) (void);

CString StiTestScapeOcxInfo::CreateControlMessage(UINT regMask, const CString& path)
{
    CString regMsg;
    UINT mask = 0x00000001;
    UINT count = 0;
    for (int i = 0 ; i < 32 ; i++)
    {
        if (mask & regMask)
            count++;
        mask <<= 1;
    }
    regMsg.Format("%d ActiveX controls in %s failed to register.", count, path);
    return regMsg;
}

CString StiTestScapeOcxInfo::OcxPath (const char* controlName, const char* guid)
{
    long lRet;
    CString path;
    CString key;
    CString pathKey;
    key.Format ("CLSID\\%s\\InprocServer32", guid);
    StiRegistry ocxReg (key, HKEY_CLASSES_ROOT);
	if((lRet = ocxReg.OpenKey()) == ERROR_SUCCESS)
    	lRet = ocxReg.GetValue (pathKey, path);
    return path;
}

UINT StiTestScapeOcxInfo::CheckControls (const char* ocxFilePath, UINT registrationMask)
{
        int index = 1;
        CString regSpec;
        CString regPath;
        UINT mask = 0x00000002;
        UINT missingMask = 0;
	    char shortPath[MAX_PATH];
		CString ocxPath;
		int errorCode;
        ocxPath = CString (ocxFilePath);
       
	/*	if (ocxFilePath[0] =='C' || ocxFilePath[0] =='c')
		{ // C drive is stored away with 8.3 short file name
            // also mapped drives (nightly builds) is stored away with 8.3 short file name
			BOOL success = GetShortPathName( ocxFilePath, shortPath, MAX_PATH );
			if (!success)
			{
				errorCode = GetLastError ();
			}
			else
			{
				ocxPath.Format("%s",shortPath);				
			}
		}
	*/
        if (registrationMask & 0x00000001)
        {
            if (GetFileAttributes (CString (ocxPath) + controlReference[0].dllName) == 0xFFFFFFFF)
                missingMask |= 0x00000001;
        }
		
        while (strlen (controlReference[index].controlName))
        {
            if (registrationMask & mask)
            {
                regSpec = OcxPath (controlReference[index].controlName, controlReference[index].guid);
		        if (regSpec.Find('~') >= 0) //short file name in registry (C Drive or Mapped Drive)
                { // have to change ocxPath to Short file name
                    BOOL success = GetShortPathName( ocxPath, shortPath, MAX_PATH );
			        if (!success)
			        {
				        errorCode = GetLastError ();
			        }
			        else
			        {
				        ocxPath.Format("%s",shortPath);				
			        }
                }

				int x = regSpec.Find('\\');
                if (regSpec.Find('\\') >= 0)
                {
                    regPath = regSpec.Left(regSpec.ReverseFind('\\') + 1);
                    if (regPath.CompareNoCase(ocxPath))
                        missingMask |= mask;
                    else if (GetFileAttributes(regSpec) == 0xFFFFFFFF)
                        missingMask |= mask;
                }
                else
                    missingMask |= mask;
            }
            index++;
            mask <<= 1;
        }
    return missingMask;
}

int StiTestScapeOcxInfo::GetNumberOfOcxRefs ()
{
    return 17;
}

OcxRef& StiTestScapeOcxInfo::GetOcxRef  (int index)
{
    if (index < GetNumberOfOcxRefs())
        return controlReference[index];
    else
        return controlReference[GetNumberOfOcxRefs()];
}


/* Jack's Version
BOOL StiTestScapeOcxInfo::RegisterOCXControls (const CString& codePath, UINT registrationMask, BOOL check)
{
//------------------------------------------------------------------------------
// Self Register all of the controls used by this program.
// Caller must catch StiException.
//------------------------------------------------------------------------------
    UINT checkedRegistrationMask = registrationMask;
    if (check)
        checkedRegistrationMask = StiTestScapeOcxInfo::CheckControls (codePath, registrationMask);
    if (checkedRegistrationMask)
    {
        checkedRegistrationMask |= (registrationMask & 0x00000001);
        CString processExe = codePath + "ReReg.exe";
        CString commandLine;
        commandLine.Format("\"%s\" \"%s 0x%08X", processExe, codePath, checkedRegistrationMask);
        DWORD regProcessExitCode = LaunchSecureProcess(processExe, TRUE, commandLine);
        if (regProcessExitCode)
        {
            CString emsg = StiTestScapeOcxInfo::CreateControlMessage (regProcessExitCode, codePath);
            throw StiException (emsg);
        }
    }
    return TRUE;
}
*/

BOOL StiTestScapeOcxInfo::RegisterOCXControls (const CString& codePath, UINT registrationMask, BOOL check ,CString* errorMessages, CListBox* listBox)
{
	BOOL success = FALSE;
	BOOL allOcxSuccess = TRUE;
	HANDLE phToken;
	int errorCode=0;
	BOOL isAdmin = FALSE;
	BOOL impersonate = false;
	StiAccount secure;
	UINT reloadOCXs;
	CString m_errorMessages;
	CString emsg;
	StiAccountsRegistry AccReg;

	AccReg.SetupFromRegistry ();
	CString driveLabel;

	DirTreeSystem drives;
	drives.LoadDrives();

	int count = drives.GetNumberOfDrives();
	CString ocxPath = codePath;
	CString ocxDrive = ocxPath.Left(3);
	ocxDrive = ocxDrive.MakeUpper();
	if (ocxDrive.Compare("C:\\"))
	{// not on the local C drive get the UNC drive label
		for ( int i = 0; i < drives.GetNumberOfDrives (); i++)
		{
			CString driveName = drives.GetDriveName (i);

			if (!ocxDrive.Compare(driveName))
			{
				driveLabel = drives.GetDriveLabel(i);
				ocxPath = driveLabel + ocxPath.Mid(2);
				break;
			}
		} 
	}

	reloadOCXs = registrationMask;  // reload all passed in OCX

	if (check) // if check is false force load of OCXs
		reloadOCXs = StiTestScapeOcxInfo::CheckControls (ocxPath, registrationMask);

	if (reloadOCXs)
	{
		isAdmin = IsUserAdmin();

		if (!isAdmin)
		{
			if (secure.LoadAccounts (AccReg.GetAccountsFileName (), AccReg.GetLocalAccountsKey ()))
			{
				// Admin tool specified an admin account to use for registering OCXs.
				CString uncName = secure.SProcessName ();
				int i = uncName.Find("@");
				CString userName = uncName.Left(i);
				int l = uncName.GetLength();
				CString domain = uncName.Right(l-i-1);
				CString passwrd = secure.SProcessPass ();

				if ( uncName != "" && passwrd != "" )
				{
					success = LogonUser(userName,domain,passwrd,LOGON32_LOGON_INTERACTIVE
						,LOGON32_PROVIDER_DEFAULT, &phToken);
					if (!success)
					{
						errorCode = GetLastError ();
						LPVOID lpMsgBuf;
						FormatMessage( FORMAT_MESSAGE_ALLOCATE_BUFFER | FORMAT_MESSAGE_FROM_SYSTEM | FORMAT_MESSAGE_IGNORE_INSERTS,
							NULL, errorCode, MAKELANGID(LANG_NEUTRAL, SUBLANG_DEFAULT),
							(LPTSTR) &lpMsgBuf, 0, NULL );

						emsg.Format("%s %s","TestScape Manager OCX Admin Account",(LPCTSTR)lpMsgBuf);
						if (errorMessages)
							*errorMessages += emsg;
						LocalFree( lpMsgBuf );
						addListBoxLine (listBox, "Re-Registering  OCXs... FAILED!");
						addListBoxLine (listBox, emsg);
						return false;
					}
					success = ImpersonateLoggedOnUser(phToken);

					if (success)
					{
						impersonate = true;
						isAdmin = true;
					}
					else
					{
						errorCode = GetLastError ();
					}
				}
			}
		}
		addListBoxLine (listBox, "Re-Registering  OCXs...");
		addListBoxLine (listBox, "   From: " + ocxPath);
		CString ocxName;
		if (isAdmin)
		{

			if (SetCurrentDirectory(ocxPath)) 
			{
				success = TRUE;
				allOcxSuccess = TRUE;
				int numberOfOcxes = StiTestScapeOcxInfo::GetNumberOfOcxRefs();
				OcxRef ocxRef = StiTestScapeOcxInfo::GetOcxRef(0);

				if ((registrationMask & 0x1) && reloadOCXs)
				{  // re-verify IDrivers if we have to reLoad any OCX's????
					
					ocxName = ocxRef.dllName;
					addListBoxLine (listBox, "Registering  " + ocxName + "...");
					success = VerifyDllFile (ocxPath + ocxRef.dllName);
 
					if (success)
					{
						addListBoxLine (listBox, "Registering  " + ocxName + "... Success", 1);
					}
					else
					{   

						emsg.Format ("%s, system file not properly installed.\n", ocxPath + ocxRef.dllName);
						if (errorMessages)
							*errorMessages += emsg; 
						addListBoxLine (listBox, "Registering  " + ocxName + "... ERROR!", 1);					
					}
					allOcxSuccess &= success;
				}

				
				for (int i = 1 ; i < numberOfOcxes ; i++)
				{
					ocxRef = StiTestScapeOcxInfo::GetOcxRef(i);
					if (registrationMask & ocxRef.maskId & reloadOCXs)
					{ // only reload OCX if it is not the same one already registered...
						ocxName = ocxRef.dllName;
						addListBoxLine (listBox, "Registering  " + ocxName + "...");
						success = RegisterOcxServer (ocxPath + ocxRef.dllName);
						if (success)
						{
							addListBoxLine (listBox, "Registering  " + ocxName + "... Success",1);
						}
						else
						{
							emsg.Format ("%s is not properly installed.\n", ocxPath + ocxRef.dllName);
							if (errorMessages)
								*errorMessages += emsg;    
							addListBoxLine (listBox, "Registering  " + ocxName + "... ERROR!",1);
						}
                        if (i < 16)
						    allOcxSuccess &= success;
					}
				}
			}
			else 
			{

				CString emsg;
				emsg.Format("Specified path '%s' does not exist.\n", ocxPath);
				if (errorMessages)
					*errorMessages += emsg; 
				success = false;

			}
			if (impersonate)
				RevertToSelf();
		}
		else
		{			
			addListBoxLine (listBox, "Re-Registering  OCXs... FAILED!",1);
			addListBoxLine (listBox, "  Need Administrator Rights!");
			#ifdef NDEBUG
				emsg = "Administrator Rights Required Change Versions.\nUse TestScape Administrator to setup OCX Login Account.";
			#else
        		emsg = "Administrator Rights Required to Re-Register Debug OCXs.\nUse TestScape Administrator to setup OCX Login Account.";
			#endif
			if (errorMessages)
				*errorMessages += emsg;
			allOcxSuccess = false;
		}
	}
	
	return allOcxSuccess;
}


BOOL StiTestScapeOcxInfo::IsUserAdmin(VOID)
/*++ 
Routine Description: This routine returns TRUE if the caller's process is a member of the Administrators local group. Caller is NOT expected to be impersonating anyone and is expected to be able to open its own process and process token. 
Arguments: None. 
Return Value: 
   TRUE - Caller has Administrators local group. 
   FALSE - Caller does not have Administrators local group. --
*/ 
{
BOOL b;
SID_IDENTIFIER_AUTHORITY NtAuthority = SECURITY_NT_AUTHORITY;
PSID AdministratorsGroup; 
b = AllocateAndInitializeSid(
    &NtAuthority,
    2,
    SECURITY_BUILTIN_DOMAIN_RID,
    DOMAIN_ALIAS_RID_ADMINS,
    0, 0, 0, 0, 0, 0,
    &AdministratorsGroup); 
if(b) 
{
    if (!CheckTokenMembership( NULL, AdministratorsGroup, &b)) 
    {
         b = FALSE;
    } 
    FreeSid(AdministratorsGroup); 
}
else
{
	unsigned long errMessage = GetLastError();
}

return(b);
}

BOOL StiTestScapeOcxInfo::VerifyDllFile(const char* fileName)
{
    HINSTANCE ocxHInst = LoadLibrary (fileName);
    if (ocxHInst < (HINSTANCE)HINSTANCE_ERROR)
    {
        CString emsg;
		DWORD e = GetLastError();   
        return FALSE;
    }
    FreeLibrary (ocxHInst);
    return TRUE;
}

BOOL StiTestScapeOcxInfo::RegisterOcxServer (const char* fileName)
{
    CString emsg;
    HINSTANCE ocxHInst = LoadLibrary (fileName);
    if (ocxHInst < (HINSTANCE)HINSTANCE_ERROR)
    {   
        return FALSE;
    }

    REGPROC dllEntryPoint = (REGPROC) GetProcAddress (ocxHInst, _T ("DllRegisterServer"));
    if (dllEntryPoint != NULL)
    {
        int status = (*dllEntryPoint) ();
        if (status != S_OK)
        {
            CString extension;
            return FALSE;
        }
    }
    else
    { 
        return FALSE;
    }
    FreeLibrary (ocxHInst);
    return TRUE;
}

#define LIST_BOX_LINES 17

void StiTestScapeOcxInfo::addListBoxLine(CListBox* listBox, CString line,BOOL deleteCurrent)
{
	if (listBox != NULL)
	{
		int	count = listBox->GetCount();
		
		if 	(deleteCurrent == 1)
			listBox->DeleteString(count-1);

		listBox->InsertString (-1, line);
		listBox->Invalidate ();
		listBox->SetTopIndex(((count-LIST_BOX_LINES)< 0)?0:count-LIST_BOX_LINES);
		listBox->UpdateWindow ();
	}

}